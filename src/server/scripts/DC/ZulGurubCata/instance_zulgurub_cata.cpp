/*
 * This file is part of the AzerothCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

// Zul'Gurub (Cataclysm): doors, the ritual at the Cache of Madness, who may be fought when, and what is saved; also
// the helpers that all files of this folder share.
// The course comes from CataTC (GPL version 2 or later), written anew here. Differences on purpose: the four artifacts
// of the ritual need no archaeology, and those that nobody finds come by themselves once the group stands at the altar.

#include "AreaBoundary.h"
#include "Containers.h"
#include "GameObject.h"
#include "InstanceMapScript.h"
#include "Log.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "TemporarySummon.h"
#include "WorldSession.h"
#include "zulgurub_cata.h"
#include <array>

namespace ZulGurubCata
{
namespace
{
enum SchedulerGroups : uint32
{
    GROUP_DOORS             = 1
};

// A door of a boss closes a little after the pull, so that nobody who walks behind the others is shut out
constexpr Milliseconds DOOR_DELAY = 6s;

// Seconds (checks) that somebody stands at the altar without the ritual being complete: then the artifacts that are
// still missing come one after the other
constexpr uint32 RITUAL_PATIENCE_BOTS = 10;
constexpr uint32 RITUAL_PATIENCE_PEOPLE = 45;
constexpr float RITUAL_RANGE = 22.0f;
// The artifacts do not light up by themselves while somebody at the altar fights. Not for ever: a fight nobody can end
// must not hold the boss back
constexpr uint32 RITUAL_HOLD_SECONDS = 120;

// Heights and distances up to this count as "the same floor"
constexpr float SAME_FLOOR = 8.0f;

Position const cacheBossPos     = { -11880.5f, -1881.07f, 64.05f, 1.64f };

// The valley behind the entrance, on the way to every boss: full of poison plants as long as Venoxis lives. People
// take a green cauldron there; bots have it by themselves. However many clouds lie over each other, one player is hurt
// once every three seconds.
constexpr float PLANT_RADIUS = 7.0f;
constexpr uint32 PLANT_SECONDS = 3;
constexpr float PLANT_SHARE = 0.55f;        // of the clouds at Venoxis's altar: 3 % / 5 % of a player's health
constexpr float VALLEY_MIN_X = -11970.0f;
constexpr float VALLEY_MAX_X = -11840.0f;
constexpr float VALLEY_MIN_Y = -1460.0f;
constexpr float VALLEY_MAX_Y = -1310.0f;

// The boss of the Cache of Madness is drawn when somebody enters for the first time
constexpr std::array<uint32, 4> cacheBosses =
    { BOSS_GRILEK, BOSS_HAZZARAH, BOSS_RENATAKI, BOSS_WUSHOOLAY };

// What lies about, and what shines at the altar for it
constexpr std::array<std::pair<uint32, uint32>, 4> artifacts =
{{
    { NPC_ARTIFACT_1, NPC_ACTIVE_ARTIFACT_1 },
    { NPC_ARTIFACT_2, NPC_ACTIVE_ARTIFACT_2 },
    { NPC_ARTIFACT_3, NPC_ACTIVE_ARTIFACT_3 },
    { NPC_ARTIFACT_4, NPC_ACTIVE_ARTIFACT_4 }
}};

constexpr uint32 ALL_ARTIFACTS = (1 << artifacts.size()) - 1;

DoorData const doorData[] =
{
    { 0, 0, DOOR_TYPE_ROOM }
};

ObjectData const creatureData[] =
{
    { BOSS_VENOXIS,             DATA_VENOXIS            },
    { BOSS_MANDOKIR,            DATA_MANDOKIR           },
    { BOSS_GRILEK,              DATA_CACHE_OF_MADNESS   },
    { BOSS_HAZZARAH,            DATA_CACHE_OF_MADNESS   },
    { BOSS_RENATAKI,            DATA_CACHE_OF_MADNESS   },
    { BOSS_WUSHOOLAY,           DATA_CACHE_OF_MADNESS   },
    { BOSS_KILNARA,             DATA_KILNARA            },
    { BOSS_ZANZIL,              DATA_ZANZIL             },
    { BOSS_JINDO,               DATA_JINDO              },
    { 0,                        0                       }
};

ObjectData const gameObjectData[] =
{
    { GO_VENOXIS_COIL,          DATA_VENOXIS_DOOR       },
    { GO_ARENA_DOOR,            DATA_MANDOKIR_DOOR      },
    { GO_CACHE_OF_MADNESS_DOOR, DATA_CACHE_DOOR         },
    { GO_KILNARA_FORCEFIELD,    DATA_KILNARA_DOOR       },
    { GO_ZANZIL_DOOR,           DATA_ZANZIL_DOOR        },
    { 0,                        0                       }
};

// Every door is shut only while its boss fights
struct BossDoor
{
    uint32 entry;
    uint32 door;
    uint32 boss;
};

constexpr BossDoor bossDoors[] =
{
    { GO_VENOXIS_COIL,          DATA_VENOXIS_DOOR,      DATA_VENOXIS            },
    { GO_ARENA_DOOR,            DATA_MANDOKIR_DOOR,     DATA_MANDOKIR           },
    { GO_CACHE_OF_MADNESS_DOOR, DATA_CACHE_DOOR,        DATA_CACHE_OF_MADNESS   },
    { GO_KILNARA_FORCEFIELD,    DATA_KILNARA_DOOR,      DATA_KILNARA            },
    { GO_ZANZIL_DOOR,           DATA_ZANZIL_DOOR,       DATA_ZANZIL             }
};

BossBoundaryData const boundaries =
{
    { DATA_VENOXIS,             new CircleBoundary(Position(-12000.5f, -1695.4f), 46.0)     },
    { DATA_MANDOKIR,            new CircleBoundary(Position(-12362.0f, -1890.0f), 62.0)     },
    { DATA_CACHE_OF_MADNESS,    new CircleBoundary(Position(-11878.0f, -1876.0f), 58.0)     },
    { DATA_KILNARA,             new CircleBoundary(Position(-11513.0f, -1627.0f), 62.0)     },
    { DATA_ZANZIL,              new CircleBoundary(Position(-11576.0f, -1289.0f), 90.0)     }
};
}

// ---------------------------------------------------------------------------------
// Shared helpers
// ---------------------------------------------------------------------------------
uint32 GetDifficultySpell(Unit const* unit, uint32 spellId)
{
    return sSpellMgr->GetSpellIdForDifficulty(spellId, unit);
}

bool HasDifficultyAura(Unit const* unit, uint32 spellId)
{
    return unit->HasAura(GetDifficultySpell(unit, spellId));
}

void RemoveDifficultyAura(Unit* unit, uint32 spellId)
{
    unit->RemoveAurasDueToSpell(GetDifficultySpell(unit, spellId));
}

void RemoveAuraFromPlayers(WorldObject const* center, uint32 spellId)
{
    center->GetMap()->DoForAllPlayers([spellId](Player* player)
    {
        RemoveDifficultyAura(player, spellId);
    });
}

void LimitAura(Unit* unit, uint32 spellId, Milliseconds time)
{
    if (Aura* aura = unit->GetAura(GetDifficultySpell(unit, spellId)))
    {
        aura->SetMaxDuration(int32(time.count()));
        aura->SetDuration(int32(time.count()));
    }
}

void GiveAura(Unit* caster, Unit* target, uint32 spellId, Milliseconds time)
{
    if (!HasDifficultyAura(target, spellId))
        caster->AddAura(GetDifficultySpell(caster, spellId), target);
    LimitAura(target, spellId, time);
}

bool IsBotPlayer(Unit const* unit)
{
    Player const* player = unit ? unit->ToPlayer() : nullptr;
    return player && player->GetSession() && player->GetSession()->IsBot();
}

bool IsGroupOfBots(Map* map)
{
    uint32 bots = 0;
    uint32 humans = 0;
    map->DoForAllPlayers([&](Player* player)
    {
        if (player->IsGameMaster())
            return;

        if (IsBotPlayer(player))
            ++bots;
        else
            ++humans;
    });
    return bots && !humans;
}

GroupCheck CheckGroup(WorldObject const* center, float range)
{
    GroupCheck result;
    center->GetMap()->DoForAllPlayers([&](Player* player)
    {
        if (player->IsGameMaster())
            return;

        if (!IsBotPlayer(player))
            ++result.humans;

        if (!player->IsAlive())
        {
            ++result.dead;
            return;
        }

        ++result.living;
        if (player->IsWithinDist(center, range))
            ++result.close;
    });
    return result;
}

std::vector<Player*> GetPlayers(WorldObject const* center, float range, PlayerCondition const& condition)
{
    std::vector<Player*> found;
    center->GetMap()->DoForAllPlayers([&](Player* player)
    {
        if (player->IsAlive() && !player->IsGameMaster() && player->InSamePhase(center) &&
            player->IsWithinDist(center, range) && (!condition || condition(player)))
            found.push_back(player);
    });
    return found;
}

Player* SelectRandomPlayer(WorldObject const* center, float range)
{
    std::vector<Player*> const found = GetPlayers(center, range);
    return found.empty() ? nullptr : Acore::Containers::SelectRandomContainerElement(found);
}

void HitPlayer(Creature* caster, Player* target, uint32 spellId, float share)
{
    SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(GetDifficultySpell(caster, spellId));
    if (!spellInfo)
        return;

    for (uint8 i = 0; i < MAX_SPELL_EFFECTS; ++i)
    {
        if (spellInfo->Effects[i].Effect != SPELL_EFFECT_SCHOOL_DAMAGE)
            continue;

        int32 const amount = std::max(1, int32(float(spellInfo->Effects[i].CalcValue()) * share));
        caster->CastCustomSpell(spellId, SpellValueMod(SPELLVALUE_BASE_POINT0 + i), amount, target, true);
        return;
    }

    // A row without damage of its own: its look and what else it does
    caster->CastSpell(target, spellId, true);
}

uint32 HitPlayers(Creature* caster, uint32 spellId, PlayerCondition const& condition, float botShare, float share)
{
    std::vector<Player*> const found = GetPlayers(caster, MAX_VISIBILITY_DISTANCE, condition);
    for (Player* player : found)
        if (player->IsAlive())
            HitPlayer(caster, player, spellId, IsBotPlayer(player) ? share * botShare : share);
    return uint32(found.size());
}

bool IsOnSpot(Position const& who, Position const& center, float radius)
{
    return who.GetExactDist2d(center) <= radius &&
        std::fabs(who.GetPositionZ() - center.GetPositionZ()) <= SAME_FLOOR;
}

bool IsInLane(Position const& who, Position const& from, float angle, float length, float halfWidth)
{
    float const dx = who.GetPositionX() - from.GetPositionX();
    float const dy = who.GetPositionY() - from.GetPositionY();
    float const along = dx * std::cos(angle) + dy * std::sin(angle);
    float const beside = std::fabs(dy * std::cos(angle) - dx * std::sin(angle));
    return along >= 0.0f && along <= length && beside <= halfWidth &&
        std::fabs(who.GetPositionZ() - from.GetPositionZ()) <= SAME_FLOOR;
}

bool IsInCone(Position const& who, Position const& from, float angle, float arc, float range)
{
    float const distance = who.GetExactDist2d(from);
    if (distance > range || std::fabs(who.GetPositionZ() - from.GetPositionZ()) > SAME_FLOOR)
        return false;

    // Whoever stands within him is hit in any case
    if (distance < 2.0f)
        return true;

    float const off = Position::NormalizeOrientation(from.GetAbsoluteAngle(who) - angle);
    return std::min(off, 2.0f * float(M_PI) - off) <= arc / 2.0f;
}

Position GetGroundPoint(WorldObject const* object, Position const& from, float angle, float distance)
{
    float const x = from.GetPositionX() + distance * std::cos(angle);
    float const y = from.GetPositionY() + distance * std::sin(angle);
    float z = object->GetMapHeight(x, y, from.GetPositionZ() + 4.0f);
    if (z <= INVALID_HEIGHT || std::fabs(z - from.GetPositionZ()) > SAME_FLOOR)
        z = from.GetPositionZ();
    return { x, y, z, Position::NormalizeOrientation(angle) };
}

Creature* CallDummy(Creature* summoner, Position const& place, Milliseconds time)
{
    if (time == 0ms)
        return summoner->SummonCreature(NPC_ZG_DUMMY, place);

    return summoner->SummonCreature(NPC_ZG_DUMMY, place, TEMPSUMMON_TIMED_DESPAWN, uint32(time.count()));
}

Creature* CallThrower(Creature* summoner, Position const& place, float angle, float distance)
{
    Creature* thrower = CallDummy(summoner, GetGroundPoint(summoner, place, angle, distance), 7s);
    return thrower ? thrower : summoner;
}

void ZgBossAI::Reset()
{
    BossAI::Reset();
    ReleaseFacing();
}

bool ZgBossAI::StartEncounter(Unit* who)
{
    BossAI::_JustEngagedWith(who);
    if (instance->GetBossState(_encounterId) != IN_PROGRESS)
        return false;

    instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me, 1);
    return true;
}

// The reset inside calls all helpers back. What stands around the boss before the fight comes again after it, so
// nothing may be called back here a second time.
void ZgBossAI::EnterEvadeMode(EvadeReason why)
{
    instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    BossAI::EnterEvadeMode(why);
}

void ZgBossAI::JustDied(Unit* killer)
{
    instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    BossAI::JustDied(killer);
    if (_deathText != NO_TEXT)
        Talk(_deathText);
}

void ZgBossAI::KilledUnit(Unit* victim)
{
    if (victim->IsPlayer() && _slayText != NO_TEXT)
        Talk(_slayText);
}

Unit* ZgBossAI::SelectNonTank(float range)
{
    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, range, true, false))
        return target;

    return me->GetVictim();
}

void ZgBossAI::CastAt(Unit* target, uint32 spellId, bool triggered)
{
    if (target)
        DoCast(target, spellId, triggered);
}

void ZgBossAI::HoldFacing(float angle)
{
    me->StopMoving();
    me->SetControlled(true, UNIT_STATE_ROOT);
    me->DisableRotate(true);
    // After the root: that one ends every movement, a turn too. And the orientation at once, because a cast that
    // starts now shows it to the clients again.
    me->SetOrientation(angle);
    me->SetFacingTo(angle);
}

void ZgBossAI::ReleaseFacing()
{
    me->SetControlled(false, UNIT_STATE_ROOT);
    me->DisableRotate(false);
}

void ZgCacheBossAI::JustDied(Unit* killer)
{
    ZgBossAI::JustDied(killer);
    if (me->GetEntry() != BOSS_GRILEK)
        me->GetMap()->UpdateEncounterState(ENCOUNTER_CREDIT_KILL_CREATURE, BOSS_GRILEK, me);
}

void ZgFighterAI::Reset()
{
    events.Reset();
    scheduler.CancelAll();
}

void ZgFighterAI::UpdateAI(uint32 diff)
{
    if (!UpdateVictim())
        return;

    events.Update(diff);
    scheduler.Update(diff);
    if (me->HasUnitState(UNIT_STATE_CASTING))
        return;

    while (uint32 const eventId = events.ExecuteEvent())
    {
        HandleEvent(eventId);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;
    }

    DoMeleeAttackIfReady();
}

Unit* ZgFighterAI::SelectAnybody(float range)
{
    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, range, true))
        return target;

    return me->GetVictim();
}

// ---------------------------------------------------------------------------------
// The instance
// ---------------------------------------------------------------------------------
class instance_zulgurub_cata : public InstanceMapScript
{
public:
    instance_zulgurub_cata() : InstanceMapScript(ZulGurubCataScriptName, MAP_ZULGURUB_CATA) { }

    struct instance_zulgurub_cata_InstanceMapScript : public InstanceScript
    {
        instance_zulgurub_cata_InstanceMapScript(Map* map) : InstanceScript(map) { }

        void Initialize() override
        {
            SetHeaders(DataHeader);
            SetBossNumber(ZG_ENCOUNTER_COUNT);
            SetPersistentDataCount(ZG_PERSISTENT_COUNT);
            LoadObjectData(creatureData, gameObjectData);
            LoadBossBoundaries(boundaries);

            // UpdateDoors() works the doors, because they shut later than the core would do it
            LoadDoorData(doorData);

            scheduler.Schedule(1s, [this](TaskContext context)
            {
                CheckPlaces();
                context.Repeat();
            });
        }

        void OnPlayerEnter(Player* player) override
        {
            InstanceScript::OnPlayerEnter(player);

            if (_prepared)
                return;

            _prepared = true;
            uint32 const chosen = GetPersistentData(PERSIST_CACHE_BOSS);
            if (!chosen || chosen > cacheBosses.size())
                StorePersistentData(PERSIST_CACHE_BOSS, urand(1, uint32(cacheBosses.size())));

            // A saved instance: he had already come, but nobody has beaten him
            if (GetPersistentData(PERSIST_RITUAL) && !IsBossDone(DATA_CACHE_OF_MADNESS))
                CallCacheBoss();

            UpdateDoors();
            OpenJindo();
        }

        void OnCreatureCreate(Creature* creature) override
        {
            InstanceScript::OnCreatureCreate(creature);
            if (creature->GetEntry() == NPC_POISON_PLANT_1 || creature->GetEntry() == NPC_POISON_PLANT_2)
                _plantGUIDs.insert(creature->GetGUID());

            for (std::size_t i = 0; i < artifacts.size(); ++i)
            {
                bool const lit = GetPersistentData(PERSIST_RITUAL) || (_artifacts & (1 << i));
                if (creature->GetEntry() == artifacts[i].first)
                {
                    _artifactGUIDs[i].push_back(creature->GetGUID());
                    if (lit)
                        creature->SetPhaseMask(PHASE_SPIRIT, true);
                }
                else if (creature->GetEntry() == artifacts[i].second)
                {
                    _activeArtifactGUIDs[i] = creature->GetGUID();
                    if (!lit || GetPersistentData(PERSIST_RITUAL))
                        creature->SetPhaseMask(PHASE_SPIRIT, true);
                }
            }
        }

        void OnCreatureRemove(Creature* creature) override
        {
            InstanceScript::OnCreatureRemove(creature);
            _plantGUIDs.erase(creature->GetGUID());
        }

        void OnGameObjectCreate(GameObject* go) override
        {
            InstanceScript::OnGameObjectCreate(go);

            for (BossDoor const& place : bossDoors)
                if (go->GetEntry() == place.entry)
                    HandleGameObject(ObjectGuid::Empty, GetBossState(place.boss) != IN_PROGRESS, go);
        }

        uint32 GetData(uint32 type) const override
        {
            return type == DATA_JINDO_OPEN ? uint32(CheckRequiredBosses(DATA_JINDO)) : 0;
        }

        void SetData(uint32 type, uint32 data) override
        {
            if (type != DATA_ARTIFACT)
                return;

            for (std::size_t i = 0; i < artifacts.size(); ++i)
                if (artifacts[i].first == data)
                    LightArtifact(i);
        }

        // While the instance loads, the states are still "to be decided" and nothing here runs: OnPlayerEnter and the
        // two OnCreate functions set up a saved instance
        bool SetBossState(uint32 type, EncounterState state) override
        {
            if (!InstanceScript::SetBossState(type, state))
                return false;

            scheduler.CancelGroup(GROUP_DOORS);
            if (state == IN_PROGRESS)
                scheduler.Schedule(DOOR_DELAY, GROUP_DOORS, [this](TaskContext /*context*/)
                {
                    UpdateDoors();
                });
            else
                UpdateDoors();

            if (state == DONE)
                OpenJindo();
            return true;
        }

        // Only Jin'do waits for the others, as in Cataclysm
        bool CheckRequiredBosses(uint32 bossId, Player const* player = nullptr) const override
        {
            if (_SkipCheckRequiredBosses(player))
                return true;

            if (bossId != DATA_JINDO)
                return true;

            for (uint32 other = 0; other < DATA_JINDO; ++other)
                if (!IsBossDone(other))
                    return false;
            return true;
        }

    private:
        void UpdateDoors()
        {
            for (BossDoor const& place : bossDoors)
                HandleGameObject(place.door, GetBossState(place.boss) != IN_PROGRESS);
        }

        void OpenJindo()
        {
            if (!CheckRequiredBosses(DATA_JINDO) || IsBossDone(DATA_JINDO))
                return;

            if (Creature* jindo = GetCreature(DATA_JINDO))
                if (jindo->IsAIEnabled)
                    jindo->AI()->DoAction(ACTION_JINDO_OPEN);
        }

        // ----- where the players are: once a second -----
        void CheckPlaces()
        {
            if (!_prepared)
                return;

            bool const poison = !IsBossDone(DATA_VENOXIS);
            bool const ritualOpen = !_ritualRuns && !GetPersistentData(PERSIST_RITUAL) &&
                !IsBossDone(DATA_CACHE_OF_MADNESS) && !IsEncounterInProgress();
            bool atAltar = false;
            bool fightAtAltar = false;
            std::vector<Player*> inValley;
            instance->DoForAllPlayers([&](Player* player)
            {
                if (player->IsGameMaster() || !player->IsAlive())
                    return;

                if (ritualOpen && player->GetExactDist(cacheBossPos) < RITUAL_RANGE)
                {
                    atAltar = true;
                    fightAtAltar = fightAtAltar || player->IsInCombat();
                }

                if (poison && IsInValley(player))
                    inValley.push_back(player);
            });

            for (Player* player : inValley)
                if (IsBotPlayer(player) && !HasDifficultyAura(player, SPELL_TOXIC_TORMENT))
                    GiveAura(player, player, SPELL_TOXIC_TORMENT, 30s);

            if (++_poisonSeconds % PLANT_SECONDS == 0)
                for (Player* player : inValley)
                    if (Creature* plant = FindPlant(player))
                        HitPlayer(plant, player, SPELL_ALTAR_CLOUD_DAMAGE,
                            IsBotPlayer(player) ? PLANT_SHARE * BOT_SHARE : PLANT_SHARE);

            if (!atAltar)
            {
                _ritualPatience = 0;
                _ritualHeld = 0;
                return;
            }

            if (!fightAtAltar)
                _ritualHeld = 0;
            else if (_ritualHeld < RITUAL_HOLD_SECONDS)
            {
                ++_ritualHeld;
                return;
            }

            // Every second second one more, so that everybody sees what happens
            ++_ritualPatience;
            uint32 const patience = IsGroupOfBots(instance) ? RITUAL_PATIENCE_BOTS : RITUAL_PATIENCE_PEOPLE;
            if (_ritualPatience >= patience && (_ritualPatience - patience) % 2 == 0)
                for (std::size_t i = 0; i < artifacts.size(); ++i)
                    if (!(_artifacts & (1 << i)))
                    {
                        LightArtifact(i);
                        break;
                    }
        }

        [[nodiscard]] static bool IsInValley(Position const* pos)
        {
            return pos->GetPositionX() > VALLEY_MIN_X && pos->GetPositionX() < VALLEY_MAX_X &&
                pos->GetPositionY() > VALLEY_MIN_Y && pos->GetPositionY() < VALLEY_MAX_Y;
        }

        Creature* FindPlant(Player const* player) const
        {
            for (ObjectGuid const& guid : _plantGUIDs)
                if (Creature* plant = instance->GetCreature(guid))
                    if (plant->IsAlive() && plant->GetExactDist(player) < PLANT_RADIUS)
                        return plant;
            return nullptr;
        }

        // ----- the ritual at the Cache of Madness -----
        void LightArtifact(std::size_t index)
        {
            if (_ritualRuns || GetPersistentData(PERSIST_RITUAL) || (_artifacts & (1 << index)))
                return;

            _artifacts |= 1 << index;
            for (ObjectGuid const& guid : _artifactGUIDs[index])
                if (Creature* artifact = instance->GetCreature(guid))
                    artifact->SetPhaseMask(PHASE_SPIRIT, true);

            if (Creature* active = instance->GetCreature(_activeArtifactGUIDs[index]))
                active->SetPhaseMask(PHASE_WORLD, true);

            if (_artifacts == ALL_ARTIFACTS)
                StartRitual();
        }

        void StartRitual()
        {
            _ritualRuns = true;
            scheduler.Schedule(3s, [this](TaskContext /*context*/)
            {
                if (Creature* portal = instance->SummonCreature(NPC_ZG_DUMMY, cacheBossPos, nullptr, 14000))
                    portal->CastSpell(portal, SPELL_CURSED_PORTAL, true);
            });
            scheduler.Schedule(8s, [this](TaskContext /*context*/)
            {
                for (ObjectGuid const& guid : _activeArtifactGUIDs)
                    if (Creature* active = instance->GetCreature(guid))
                        active->CastSpell(active, SPELL_SHATTER_ARTIFACT, true);
            });
            scheduler.Schedule(11s, [this](TaskContext /*context*/)
            {
                for (ObjectGuid const& guid : _activeArtifactGUIDs)
                    if (Creature* active = instance->GetCreature(guid))
                        active->SetPhaseMask(PHASE_SPIRIT, true);

                _ritualRuns = false;
                StorePersistentData(PERSIST_RITUAL, 1);
                CallCacheBoss();
            });
        }

        void CallCacheBoss()
        {
            if (GetCreature(DATA_CACHE_OF_MADNESS))
                return;

            uint32 const chosen = GetPersistentData(PERSIST_CACHE_BOSS);
            uint32 const entry = cacheBosses[chosen && chosen <= cacheBosses.size() ? chosen - 1 : 0];
            if (!instance->SummonCreature(entry, cacheBossPos))
                LOG_ERROR("scripts.dc", "Zul'Gurub 859: the boss {} of the Cache of Madness could not come", entry);
        }

        std::array<GuidVector, artifacts.size()> _artifactGUIDs;
        std::array<ObjectGuid, artifacts.size()> _activeArtifactGUIDs;
        GuidSet _plantGUIDs;
        uint32 _artifacts = 0;
        uint32 _ritualPatience = 0;
        uint32 _ritualHeld = 0;
        uint32 _poisonSeconds = 0;
        bool _ritualRuns = false;
        bool _prepared = false;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_zulgurub_cata_InstanceMapScript(map);
    }
};
}

void AddSC_instance_zulgurub_zg859()
{
    new ZulGurubCata::instance_zulgurub_cata();
}
