/*
 * This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

// Ported from CataTC 4.3.4 (Kalimdor/Firelands/instance_firelands.cpp); Baleroc's fire wall, the bridge and the order
// of the bosses from ArgusCore (same path); the idea that Shannox comes after enough dead enemies from the
// Legends-of-Azeroth family (same path). AC deltas against CataTC:
//   * InstanceScript::OnUnitDeath does not exist here: once a second the instance looks at the enemies it has seen
//     alive. Dead Druids of the Flame are told to Majordomo Staghelm, dead trash is counted (saved) for Shannox.
//   * An encounter nobody has touched is "to be decided" and its first change would move no door: one second after the
//     start every such state becomes "not started".
//   * Majordomo Staghelm and Shannox are summoned in that same second, not in Create() / Load(). A wipe sends every
//     boss away for 30 s (FirelandsBossAI), so the respawn event of CataTC is gone.
//   * Once the druids are dead Majordomo Staghelm waits below, also after a restart (saved).
//   * Ragnaros' area trigger (at_fl_ragnaros_spawn, 7011 here) is looked at by the instance itself: bots do not report
//     the triggers they walk through. No areatrigger_scripts row is needed.
//   * The druids in front of Majordomo Staghelm cannot be fought before Baleroc is dead (see the header, path mesh).
//   * Summons that Ragnaros has not made himself reach him through LoadSummonData.
//   * Bots on Beth'tilac's web: the web has no path mesh, so they get a flight aura (see KeepBotsOnWeb).

#include "AreaBoundary.h"
#include "Containers.h"
#include "Creature.h"
#include "GameObject.h"
#include "InstanceMapScript.h"
#include "InstanceScript.h"
#include "Map.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "PlayerMovementMgr.h"
#include "ScriptMgr.h"
#include "SpellAuras.h"
#include "SpellMgr.h"
#include "WorldSession.h"
#include "firelands.h"

namespace Firelands
{
ObjectData const creatureData[] =
{
    { BOSS_BETHTILAC,                           DATA_BETHTILAC                          },
    { BOSS_LORD_RHYOLITH,                       DATA_LORD_RHYOLITH                      },
    { BOSS_SHANNOX,                             DATA_SHANNOX                            },
    { BOSS_ALYSRAZOR,                           DATA_ALYSRAZOR                          },
    { BOSS_BALEROC,                             DATA_BALEROC                            },
    { BOSS_MAJORDOMO_STAGHELM,                  DATA_MAJORDOMO_STAGHELM                 },
    { BOSS_RAGNAROS,                            DATA_RAGNAROS                           },
    { NPC_MOVEMENT_CONTROLLER_LORD_RHYOLITH,    DATA_LORD_RHYOLITH_MOVEMENT_CONTROLLER  },
    { NPC_LEFT_FOOT,                            DATA_LEFT_FOOT                          },
    { NPC_RIGHT_FOOT,                           DATA_RIGHT_FOOT                         },
    { NPC_RIPLIMB,                              DATA_RIPLIMB                            },
    { NPC_RAGEFACE,                             DATA_RAGEFACE                           },
    { NPC_KAR_THE_EVERBURNING,                  DATA_KAR_THE_EVERBURNING                },
    { NPC_SULFURAS_SMASH_2,                     DATA_SULFURAS_SMASH                     },
    { NPC_SULFURAS_HAND_OF_RAGNAROS,            DATA_SULFURAS_HAND_OF_RAGNAROS          },
    { NPC_ARCHDRUID_HAMUUL_RUNETOTEM,           DATA_ARCHDRUID_HAMUUL_RUNETOTEM         },
    { NPC_DREADFLAME,                           DATA_DREADFLAME_CONTROLLER              },
    { NPC_CENARIUS,                             DATA_CENARIUS                           },
    { 0,                                        0                                       }
};

ObjectData const gameObjectData[] =
{
    { GO_RAGNAROS_PLATFORM,     DATA_RAGNAROS_PLATFORM  },
    { GO_SULFURON_BRIDGE,       DATA_SULFURON_BRIDGE    },
    { GO_VOLCANO,               DATA_VOLCANO            },
    { GO_LAVA_BRIDGE,           DATA_LAVA_BRIDGE        },
    { GO_MOLTEN_GROUND,         DATA_MOLTEN_GROUND      },
    { 0,                        0                       }
};

// Summons of Ragnaros' stalkers and spells: his AI wants to know of them as well
ObjectData const summonData[] =
{
    { NPC_SULFURAS_SMASH_1,             DATA_RAGNAROS   },
    { NPC_LAVA_WAVE,                    DATA_RAGNAROS   },
    { NPC_SULFURAS_HAND_OF_RAGNAROS,    DATA_RAGNAROS   },
    { NPC_MOLTEN_ELEMENTAL,             DATA_RAGNAROS   },
    { NPC_BLAZING_HEAT,                 DATA_RAGNAROS   },
    { NPC_ENTRAPPING_ROOTS,             DATA_RAGNAROS   },
    { NPC_CLOUDBURST,                   DATA_RAGNAROS   },
    { NPC_BREADTH_OF_FROST,             DATA_RAGNAROS   },
    { 0,                                0               }
};

// A door with several rows is open only if all of them agree: Baleroc's fire wall wants the four outer bosses dead
// and closes again while he fights.
DoorData const doorData[] =
{
    { GO_BETH_TILAC_DOOR,       DATA_BETHTILAC,             DOOR_TYPE_ROOM      },
    { GO_LORD_RHYOLITH_BRIDGE,  DATA_LORD_RHYOLITH,         DOOR_TYPE_ROOM      },
    { GO_BALEROC_FIREWALL,      DATA_BETHTILAC,             DOOR_TYPE_PASSAGE   },
    { GO_BALEROC_FIREWALL,      DATA_LORD_RHYOLITH,         DOOR_TYPE_PASSAGE   },
    { GO_BALEROC_FIREWALL,      DATA_SHANNOX,               DOOR_TYPE_PASSAGE   },
    { GO_BALEROC_FIREWALL,      DATA_ALYSRAZOR,             DOOR_TYPE_PASSAGE   },
    { GO_BALEROC_FIREWALL,      DATA_BALEROC,               DOOR_TYPE_ROOM      },
    { GO_RAID_BRIDGE_FORMING,   DATA_BALEROC,               DOOR_TYPE_PASSAGE   },
    { GO_MAJORDOMO_FIREWALL,    DATA_MAJORDOMO_STAGHELM,    DOOR_TYPE_PASSAGE   },
    { GO_SULFURON_FIREWALL,     DATA_MAJORDOMO_STAGHELM,    DOOR_TYPE_PASSAGE   },
    { GO_RAGNAROS_DOOR,         DATA_RAGNAROS,              DOOR_TYPE_ROOM      },
    { 0,                        0,                          DOOR_TYPE_ROOM      }
};

BossBoundaryData const boundaries =
{
    { DATA_LORD_RHYOLITH, new CircleBoundary(Position(-371.577393f, -318.680725f), 60.0) }
};

enum PersistentData
{
    PERSISTENT_TRASH_KILLED     = 0,
    PERSISTENT_DRUIDS_DEAD      = 1,    // 1: Majordomo Staghelm waits below, without his speech and his druids
    PERSISTENT_COUNT
};

// The balcony he speaks from; MajordomoFightPosition is in the header
Position const MajordomoBalconyPosition = { 570.2274f, -61.82986f, 90.42272f, 3.1415927f };

// Between the entrance and Beth'tilac's lair (bfa_world creature row; ArgusCore's dogs stand left and right of it)
Position const ShannoxPosition          = { -149.515f, 192.755f, 46.2f, 3.73f };

// The Sulfuron bridge is a breakable building whose "destroyed" state is the finished bridge (ArgusCore and
// Legends-of-Azeroth agree on that, and the client shows it so: walked across on 2026-12-31).
GameObjectDestructibleState constexpr BridgeMissing = GO_DESTRUCTIBLE_INTACT;
GameObjectDestructibleState constexpr BridgeFormed  = GO_DESTRUCTIBLE_DESTROYED;

uint32 constexpr BotFlightAura      = 39432;    // Gravity Lapse of Tempest Keep: flight and nothing else
int32 constexpr BotFlightAuraMs     = 5000;     // renewed every second, so it ends by itself when a bot leaves

bool IsBot(Player const* player)
{
    return player->GetSession() && player->GetSession()->IsBot();
}

bool IsRaidOfBots(Map* map)
{
    for (auto const& ref : map->GetPlayers())
        if (Player* player = ref.GetSource())
            if (!player->IsGameMaster() && !IsBot(player))
                return false;

    return true;
}

bool IsOnBethtilacsWeb(Unit const* unit)
{
    Position place = unit->GetPosition();
    if (Player const* player = unit->ToPlayer())
        if (player->GetMovementMgr().IsBeingTeleportedNear())
            place = const_cast<Player*>(player)->GetMovementMgr().GetTeleportDest(); // a getter that is not const

    return place.GetPositionZ() > BethtilacWebHeight && place.GetExactDist2d(BethtilacWebMiddle) < BethtilacWebRadius;
}

void SetBuildingState(GameObject* building, GameObjectDestructibleState state)
{
    // The core asserts on any other type
    if (!building || building->GetGoType() != GAMEOBJECT_TYPE_DESTRUCTIBLE_BUILDING)
        return;

    bool const madeWhole = state == GO_DESTRUCTIBLE_INTACT &&
        building->HasGameObjectFlag(GO_FLAG_DAMAGED | GO_FLAG_DESTROYED);

    building->SetDestructibleState(state);
    building->EnableCollision(true);

    // A client that has seen it break goes on showing it broken (seen with Ragnaros' platform, 2026-12-31). It has to
    // get the building anew.
    if (madeWhole)
    {
        building->DestroyForVisiblePlayers(false);
        building->UpdateObjectVisibility();
    }
}

uint32 GetDifficultySpell(uint32 spellId, WorldObject const* caster)
{
    return sSpellMgr->GetSpellIdForDifficulty(spellId, caster);
}

bool HasDifficultyAura(Unit const* unit, uint32 spellId)
{
    return unit->HasAura(GetDifficultySpell(spellId, unit));
}

uint32 GetDifficultyAuraCount(Unit const* unit, uint32 spellId)
{
    return unit->GetAuraCount(GetDifficultySpell(spellId, unit));
}

void RemoveDifficultyAura(Unit* unit, uint32 spellId)
{
    unit->RemoveAurasDueToSpell(GetDifficultySpell(spellId, unit));
}

bool FirelandsBossAI::StartEncounter(Unit* who)
{
    BossAI::_JustEngagedWith(who);
    if (instance->GetBossState(_encounterId) != IN_PROGRESS)
        return false;

    instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me, 1);
    return true;
}

void FirelandsBossAI::JustDied(Unit* /*killer*/)
{
    _JustDied();
    instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
}

void FirelandsBossAI::EnterEvadeMode(EvadeReason why)
{
    // A dead boss keeps his loot, and one who is already on his way must not be sent away twice
    if (!me->IsAlive() || me->IsInEvadeMode())
        return;

    instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    _EnterEvadeMode(why);
    summons.DespawnAll();
    me->DespawnOnEvade(BossRespawnAfterWipe);
}

class DelayedAttackStartEvent : public BasicEvent
{
public:
    explicit DelayedAttackStartEvent(Creature* owner) : _owner(owner) { }

    bool Execute(uint64 /*eventTime*/, uint32 /*updateTime*/) override
    {
        if (_owner->IsAlive() && _owner->IsAIEnabled)
            _owner->AI()->DoZoneInCombat();
        return true;
    }

private:
    Creature* _owner; // the event lives in the owner's own event queue
};

class instance_firelands : public InstanceMapScript
{
public:
    instance_firelands() : InstanceMapScript(FirelandsScriptName, MapFirelands) { }

    struct instance_firelands_InstanceMapScript : public InstanceScript
    {
        instance_firelands_InstanceMapScript(Map* map) : InstanceScript(map)
        {
            SetHeaders(DataHeader);
            SetBossNumber(EncounterCount);
            SetPersistentDataCount(PERSISTENT_COUNT);
            LoadObjectData(creatureData, gameObjectData);
            LoadSummonData(summonData);
            LoadDoorData(doorData);
            LoadBossBoundaries(boundaries);

            scheduler.Schedule(1s, [this](TaskContext context)
            {
                if (!context.GetRepeatCounter())
                {
                    SettleStates();
                    SummonMajordomo();
                }

                LookForTheDead();
                SummonShannoxIfDue();
                CheckRagnaros();
                KeepBotsOnWeb();
                context.Repeat(1s);
            });
        }

        void OnCreatureCreate(Creature* creature) override
        {
            InstanceScript::OnCreatureCreate(creature);

            switch (creature->GetEntry())
            {
                case NPC_SMOULDERING_HATCHLING:
                    // Cannot start the attack here: the creature is not on the map yet
                    creature->m_Events.AddEvent(new DelayedAttackStartEvent(creature),
                        creature->m_Events.CalculateTime(500));
                    break;
                case NPC_SPLITTING_BLOW:
                    _splittingBlowGUIDs.push_back(creature->GetGUID());
                    break;
                case NPC_MAGMA:
                    _magmaGUIDs.push_back(creature->GetGUID());
                    break;
                default:
                    if (creature->IsAlive() && IsCounted(creature))
                    {
                        _watched.insert(creature->GetGUID());
                        if (creature->GetEntry() == NPC_DRUID_OF_THE_FLAME && !IsBossDone(DATA_BALEROC))
                            creature->SetImmuneToAll(true);
                    }
                    break;
            }
        }

        void OnGameObjectCreate(GameObject* go) override
        {
            InstanceScript::OnGameObjectCreate(go);

            if (go->GetEntry() == GO_SULFURON_BRIDGE)
                UpdateBridge(go);
        }

        bool SetBossState(uint32 type, EncounterState state) override
        {
            if (!InstanceScript::SetBossState(type, state))
                return false;

            switch (type)
            {
                case DATA_BALEROC:
                    UpdateBridge(GetGameObject(DATA_SULFURON_BRIDGE));
                    if (state == DONE)
                    {
                        SetDruidsImmune(false);
                        TellMajordomo(ACTION_BALEROC_DIED);
                    }
                    break;
                case DATA_RAGNAROS:
                    if (state != IN_PROGRESS)
                    {
                        _splittingBlowGUIDs.clear();
                        _magmaGUIDs.clear();
                    }
                    break;
                default:
                    break;
            }

            return true;
        }

        bool CheckRequiredBosses(uint32 bossId, Player const* player = nullptr) const override
        {
            if (_SkipCheckRequiredBosses(player))
                return true;

            switch (bossId)
            {
                case DATA_BALEROC:
                    return AllBossesDone({ DATA_BETHTILAC, DATA_LORD_RHYOLITH, DATA_SHANNOX, DATA_ALYSRAZOR });
                case DATA_MAJORDOMO_STAGHELM:
                    return IsBossDone(DATA_BALEROC);
                case DATA_RAGNAROS:
                    return IsBossDone(DATA_MAJORDOMO_STAGHELM);
                default:
                    return true;
            }
        }

        uint32 GetData(uint32 type) const override
        {
            switch (type)
            {
                case DATA_FIRST_RAGNAROS_SPAWN:
                    return _firstRagnarosSpawn ? 1 : 0;
                case DATA_RHYOLITH_HEALTH_SHARED:
                    return _rhyolithHealth;
                case DATA_MAJORDOMO_ALYSRAZOR:
                    return _majordomoAlysrazor;
                case DATA_TRASH_KILLED:
                    return GetPersistentData(PERSISTENT_TRASH_KILLED);
                default:
                    return 0;
            }
        }

        void SetData(uint32 type, uint32 value) override
        {
            switch (type)
            {
                case DATA_FIRST_RAGNAROS_SPAWN:
                    _firstRagnarosSpawn = value != 0;
                    break;
                case DATA_RHYOLITH_HEALTH_SHARED:
                    _rhyolithHealth = value;
                    break;
                case DATA_MAJORDOMO_ALYSRAZOR:
                    _majordomoAlysrazor = value;
                    break;
                case DATA_TRASH_KILLED:
                    StorePersistentData(PERSISTENT_TRASH_KILLED, value);
                    break;
                case DATA_MAGMA_KNOCKBACK:
                    for (ObjectGuid const& guid : _magmaGUIDs)
                        if (Creature* magma = instance->GetCreature(guid))
                        {
                            magma->CastSpell(magma, SPELL_MAGMA_KNOCKBACK);
                            magma->DespawnOrUnsummon(100ms);
                        }
                    _magmaGUIDs.clear();
                    break;
                default:
                    break;
            }
        }

        ObjectGuid GetGuidData(uint32 type) const override
        {
            if (type != DATA_RANDOM_SPLITTING_BLOW_GUID)
                return InstanceScript::GetGuidData(type);

            return _splittingBlowGUIDs.empty() ? ObjectGuid::Empty :
                Acore::Containers::SelectRandomContainerElement(_splittingBlowGUIDs);
        }

    private:
        void SettleStates()
        {
            for (uint32 id = 0; id < EncounterCount; ++id)
                if (GetBossState(id) == TO_BE_DECIDED)
                    InstanceScript::SetBossState(id, NOT_STARTED);
        }

        // Shannox counts everything that belongs to the raid, may be fought and is no boss, helper or little animal
        static bool IsCounted(Creature const* creature)
        {
            if (!creature->GetSpawnId())
                return false;

            if (creature->GetEntry() == NPC_DRUID_OF_THE_FLAME)
                return true;

            if (creature->isWorldBoss() || creature->IsTrigger() || creature->IsCritter() || creature->IsCivilian())
                return false;

            FactionTemplateEntry const* faction = creature->GetFactionTemplateEntry();
            return faction && faction->IsHostileToPlayers();
        }

        void LookForTheDead()
        {
            uint32 trash = 0;
            for (auto itr = _watched.begin(); itr != _watched.end();)
            {
                Creature* creature = instance->GetCreature(*itr);
                if (creature && creature->IsAlive())
                {
                    ++itr;
                    continue;
                }

                // One that has left the map without dying comes through OnCreatureCreate again
                if (creature)
                {
                    if (creature->GetEntry() == NPC_DRUID_OF_THE_FLAME)
                        TellMajordomo(ACTION_DRUID_OF_THE_FLAME_DIED);
                    else
                        ++trash;
                }
                itr = _watched.erase(itr);
            }

            uint32 const killed = GetPersistentData(PERSISTENT_TRASH_KILLED);
            if (trash && killed < ShannoxTrashKills)
                StorePersistentData(PERSISTENT_TRASH_KILLED, killed + trash);
        }

        void SummonShannoxIfDue()
        {
            // Only once: after a wipe he comes back by himself (FirelandsBossAI)
            if (_shannoxCame || GetPersistentData(PERSISTENT_TRASH_KILLED) < ShannoxTrashKills)
                return;

            _shannoxCame = true;
            if (!IsBossDone(DATA_SHANNOX) && !GetCreature(DATA_SHANNOX))
                instance->SummonCreature(BOSS_SHANNOX, ShannoxPosition);
        }

        void SummonMajordomo()
        {
            if (IsBossDone(DATA_MAJORDOMO_STAGHELM) || GetCreature(DATA_MAJORDOMO_STAGHELM))
                return;

            instance->SummonCreature(BOSS_MAJORDOMO_STAGHELM, GetPersistentData(PERSISTENT_DRUIDS_DEAD) ?
                MajordomoFightPosition : MajordomoBalconyPosition);
        }

        void TellMajordomo(int32 action)
        {
            Creature* majordomo = GetCreature(DATA_MAJORDOMO_STAGHELM);
            if (!majordomo || !majordomo->IsAIEnabled)
                return;

            majordomo->AI()->DoAction(action);

            // His AI counts the druids; GetData says when it was the last one
            if (action == ACTION_DRUID_OF_THE_FLAME_DIED && majordomo->AI()->GetData(DATA_MAJORDOMO_STAGHELM))
                StorePersistentData(PERSISTENT_DRUIDS_DEAD, 1);
        }

        void UpdateBridge(GameObject* bridge)
        {
            if (!bridge)
                return;

            SetBuildingState(bridge, IsBossDone(DATA_BALEROC) ? BridgeFormed : BridgeMissing);
        }

        // Once, as soon as somebody comes to his platform. After a wipe his own AI brings him back.
        void CheckRagnaros()
        {
            if (_ragnarosCame || !IsBossDone(DATA_MAJORDOMO_STAGHELM) || IsBossDone(DATA_RAGNAROS) ||
                GetCreature(DATA_RAGNAROS))
                return;

            AreaTrigger const* trigger = sObjectMgr->GetAreaTrigger(AT_RAGNAROS);
            if (!trigger)
                return;

            for (auto const& ref : instance->GetPlayers())
            {
                Player* player = ref.GetSource();
                if (!player || !player->IsAlive() || !player->IsInAreaTriggerRadius(trigger))
                    continue;

                _ragnarosCame = true;
                instance->SpawnGroupSpawn(SPAWN_GROUP_ID_RAGNAROS);
                return;
            }
        }

        void SetDruidsImmune(bool immune)
        {
            for (ObjectGuid const& guid : _watched)
                if (guid.GetEntry() == NPC_DRUID_OF_THE_FLAME)
                    if (Creature* druid = instance->GetCreature(guid))
                        druid->SetImmuneToAll(immune);
        }

        // Beth'tilac's web is part of the map model, not of the path mesh. Without a mesh a bot falls through the floor
        // it stands on; one that counts as flying moves in straight lines. A living bot on the web gets the flight
        // renewed every second, and loses it when it is down again.
        void KeepBotsOnWeb()
        {
            bool const fighting = GetBossState(DATA_BETHTILAC) == IN_PROGRESS;
            if (!fighting && !_botsOnWeb)
                return;

            _botsOnWeb = false;
            for (auto const& ref : instance->GetPlayers())
            {
                Player* player = ref.GetSource();
                if (!player || player->IsGameMaster() || !IsBot(player))
                    continue;

                if (fighting && player->IsAlive() && IsOnBethtilacsWeb(player))
                {
                    _botsOnWeb = true;
                    Aura* flight = player->GetAura(BotFlightAura);
                    if (!flight)
                        flight = player->AddAura(BotFlightAura, player);

                    if (flight)
                    {
                        flight->SetMaxDuration(BotFlightAuraMs);
                        flight->SetDuration(BotFlightAuraMs);
                    }

                    player->AddUnitMovementFlag(MOVEMENTFLAG_CAN_FLY | MOVEMENTFLAG_FLYING);
                }
                else if (player->HasAura(BotFlightAura))
                {
                    player->RemoveAurasDueToSpell(BotFlightAura);
                    player->RemoveUnitMovementFlag(
                        MOVEMENTFLAG_CAN_FLY | MOVEMENTFLAG_DISABLE_GRAVITY | MOVEMENTFLAG_FLYING);
                }
            }
        }

        GuidUnorderedSet _watched;
        GuidVector _splittingBlowGUIDs;
        GuidVector _magmaGUIDs;
        uint32 _rhyolithHealth = 0;
        uint32 _majordomoAlysrazor = 0;
        bool _firstRagnarosSpawn = true;
        bool _shannoxCame = false;
        bool _ragnarosCame = false;
        bool _botsOnWeb = false;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_firelands_InstanceMapScript(map);
    }
};
}

void AddSC_instance_firelands()
{
    using namespace Firelands;
    new instance_firelands();
}
