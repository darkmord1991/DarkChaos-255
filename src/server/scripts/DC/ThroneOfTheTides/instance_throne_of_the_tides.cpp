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

// Throne of the Tides: doors, the events between the bosses, the way between the two floors, and what is saved.
// The course of the events comes from CataTC (GPL version 2 or later), written anew here. Differences on purpose: the
// events start where players stand and not by area triggers, because bots send none; every event that waits for a click
// starts by itself after a while; a gauntlet that was cut short by a reload starts again.

#include "AreaBoundary.h"
#include "Containers.h"
#include "GameObject.h"
#include "InstanceMapScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "Player.h"
#include "PlayerMovementMgr.h"
#include "SpellAuras.h"
#include "SpellMgr.h"
#include "TemporarySummon.h"
#include "Vehicle.h"
#include "WorldSession.h"
#include "throne_of_the_tides.h"
#include <array>

namespace ThroneOfTheTides
{
namespace
{
enum SchedulerGroups : uint32
{
    GROUP_DOORS         = 1,
    GROUP_DEFENSE       = 2,
    GROUP_ROCKS         = 3
};

enum Seats : int8
{
    SEAT_TENTACLES      = 0,
    SEAT_SHOCKED        = 1,
    SEAT_ESCAPE         = 2
};

constexpr uint32 SOUND_ULTHOK_INTRO = 18546;

// A door of a boss closes a little after the pull, so that nobody who walks behind the others is shut out
constexpr Milliseconds DOOR_DELAY = 6s;

// Nobody has touched the defence system for so long: it starts by itself
constexpr Milliseconds DEFENSE_DELAY = 40s;

// Seconds (checks). Before Neptulon's closed door: then it opens, whatever has become of the sentries. In Lady
// Naz'jar's room after the defence system: then Commander Ulthok comes, even if nobody has left the room.
constexpr uint32 DOOR_PATIENCE = 120;
constexpr uint32 ULTHOK_PATIENCE = 45;

DoorData const doorData[] =
{
    { 0, 0, DOOR_TYPE_ROOM }
};

ObjectData const creatureData[] =
{
    { BOSS_LADY_NAZJAR,             DATA_LADY_NAZJAR            },
    { BOSS_COMMANDER_ULTHOK,        DATA_COMMANDER_ULTHOK       },
    { BOSS_MINDBENDER_GHURSHA,      DATA_MINDBENDER_GHURSHA     },
    { BOSS_OZUMAT,                  DATA_OZUMAT                 },
    { BOSS_ERUNAK_STONESPEAKER,     DATA_ERUNAK                 },
    { NPC_LADY_NAZJAR_GAUNTLET,     DATA_NAZJAR_GAUNTLET        },
    { NPC_NEPTULON,                 DATA_NEPTULON               },
    { NPC_OZUMAT_VEHICLE,           DATA_OZUMAT_VEHICLE         },
    { NPC_OZUMAT_VEHICLE_BIG,       DATA_OZUMAT_VEHICLE_BIG     },
    { NPC_OZUMAT_BIG,               DATA_OZUMAT_BIG             },
    { NPC_TELEPORTER_ENTRANCE,      DATA_TELEPORTER_ENTRANCE    },
    { NPC_TELEPORTER_NEPTULON,      DATA_TELEPORTER_NEPTULON    },
    { 0,                            0                           }
};

ObjectData const gameObjectData[] =
{
    { GO_MAW_DOOR_1,                DATA_MAW_DOOR_1             },
    { GO_MAW_DOOR_2,                DATA_MAW_DOOR_2             },
    { GO_MAW_DOOR_4,                DATA_MAW_DOOR_4             },
    { GO_DEFENSE_SYSTEM,            DATA_DEFENSE_SYSTEM         },
    { GO_INVISIBLE_DOOR_1,          DATA_INVISIBLE_DOOR_1       },
    { GO_INVISIBLE_DOOR_2,          DATA_INVISIBLE_DOOR_2       },
    { GO_LEVIATHAN_TENTACLE_1,      DATA_TENTACLE_1             },
    { GO_LEVIATHAN_TENTACLE_2,      DATA_TENTACLE_2             },
    { GO_ABYSSAL_CORAL_CHUNK,       DATA_CORAL_CHUNK            },
    { 0,                            0                           }
};

BossBoundaryData const boundaries =
{
    { DATA_LADY_NAZJAR,         new RectangleBoundary(104.0f, 290.0f, 710.0f, 895.0f)       },
    { DATA_COMMANDER_ULTHOK,    new RectangleBoundary(-20.0f, 116.0f, 710.0f, 895.0f)       }
};

// ----- places -----
Position const firstInvadersHall    = { -430.0f, 805.0f, 248.4f };
Position const neptulonDoorPos      = { -211.6f, 981.9f, 229.8f };
Position const gauntletNazjarPos    = { -20.191f, 802.061f, 807.537f, 3.1416f };
Position const ulthokCeilingPos     = { 51.9911f, 802.6801f, 888.0374f, 6.1985f };
Position const ulthokHomePos        = { 51.5573f, 802.717f, 805.7309f, 6.2308f };
Position const ozumatShockPos       = { -188.321f, 805.252f, 384.996f };

// The two corridors behind the invisible doors, as long as Ozumat's tentacles lie in them
Position const tentaclePlaces[] =
{
    { -310.1f, 775.8f, 261.3f },
    { -310.4f, 839.9f, 258.6f }
};

struct InvaderWay
{
    uint32 entry;
    Position spawn;
    Position window;
    Position ground;
};

InvaderWay const firstInvaders[] =
{
    { NPC_NAZJAR_ORACLE,        { -409.004f, 839.255f, 262.05f },   { -400.842f, 820.351f, 263.69f },
        { -410.087f, 807.931f, 248.335f, 3.1067f } },
    { NPC_NAZJAR_ORACLE,        { -396.965f, 779.929f, 265.707f },  { -396.74f, 793.269f, 260.422f },
        { -409.13f, 802.774f, 248.357f, 3.1067f } },
    { NPC_NAZJAR_INVADER_FIRST, { -421.604f, 839.788f, 263.389f },  { -418.925f, 819.314f, 261.505f },
        { -414.969f, 810.604f, 248.433f, 3.1067f } },
    { NPC_NAZJAR_INVADER_FIRST, { -411.365f, 778.806f, 262.95f },   { -410.885f, 790.238f, 261.178f },
        { -413.5f, 798.38f, 248.561f, 3.1067f } }
};

InvaderWay const gauntletInvaders[] =
{
    { NPC_NAZJAR_SPIRITMENDER,  { -103.3125f, 775.8559f, 810.9689f }, { -102.865f, 782.165f, 806.063f },
        { -101.747f, 798.698f, 796.926f, 3.159f } },
    { NPC_NAZJAR_SPIRITMENDER,  { -70.2378f, 774.9618f, 810.3751f }, { -71.2622f, 782.167f, 804.698f },
        { -68.9392f, 798.405f, 796.894f, 3.2987f } },
    { NPC_NAZJAR_SPIRITMENDER,  { -72.8646f, 831.441f, 809.7106f }, { -71.4601f, 822.493f, 806.099f },
        { -68.0035f, 805.835f, 796.846f, 3.2114f } },
    { NPC_NAZJAR_INVADER,       { -135.0625f, 772.4739f, 810.089f }, { -134.22f, 785.163f, 809.356f },
        { -136.613f, 799.226f, 796.844f, 3.1765f } },
    { NPC_NAZJAR_INVADER,       { -135.5764f, 831.9948f, 808.1715f }, { -133.75f, 822.464f, 806.963f },
        { -135.474f, 806.198f, 796.912f, 3.1765f } },
    { NPC_NAZJAR_INVADER,       { -103.8837f, 832.8108f, 808.739f }, { -102.62f, 822.491f, 806.619f },
        { -101.955f, 806.373f, 796.964f, 3.0718f } }
};

// Erunak's side of the lower floor: they come down the corridor once the tentacle is gone
struct CorridorGuard
{
    uint32 entry;
    Position spawn;
    Position stand;
};

CorridorGuard const corridorGuards[] =
{
    { NPC_GILGOBLIN_HUNTER,   { -296.076f, 668.83f, 280.887f, 2.189f },  { -308.396f, 736.365f, 274.483f, 1.6f } },
    { NPC_GILGOBLIN_HUNTER,   { -295.146f, 662.971f, 281.359f, 2.203f }, { -311.391f, 736.53f, 274.419f, 1.6f }  },
    { NPC_GILGOBLIN_HUNTER,   { -291.068f, 665.408f, 281.981f, 2.154f }, { -305.401f, 736.2f, 274.547f, 1.6f }   },
    { NPC_GILGOBLIN_HUNTER,   { -296.477f, 661.01f, 281.415f, 2.232f },  { -314.387f, 736.695f, 274.444f, 1.6f } },
    { NPC_GILGOBLIN_HUNTER,   { -297.792f, 671.169f, 280.518f, 2.186f }, { -308.55f, 781.698f, 260.893f, 1.6f }  },
    { NPC_GILGOBLIN_HUNTER,   { -296.523f, 665.198f, 281.058f, 2.255f }, { -312.549f, 781.773f, 261.043f, 1.6f } },
    { NPC_GILGOBLIN_AQUAMAGE, { -288.911f, 667.142f, 282.254f, 2.145f }, { -302.405f, 736.035f, 274.778f, 1.6f } },
    { NPC_GILGOBLIN_AQUAMAGE, { -297.938f, 659.363f, 281.779f, 2.263f }, { -317.382f, 736.859f, 274.122f, 1.6f } },
    { NPC_FACELESS_WATCHER,   { -292.346f, 664.163f, 281.703f, 2.163f }, { -309.234f, 731.38f, 275.026f, 1.6f }  }
};

// ----- the way between the two floors -----
// The lift is a floor that moves: bots neither find it nor stand on it. So they are carried from one of these places to
// its partner, once the group is on its way to the other floor.
struct FloorWay
{
    Position below;
    Position above;
    bool teleporter;        // works after Lady Naz'jar; before that it leads bots who died upstairs to the top of the lift
};

FloorWay const floorWays[] =
{
    { { -240.0f, 806.2f, 260.5f, 0.0f },    { -150.0f, 802.0f, 796.6f, 0.0f },  false   },
    { { -555.0f, 815.0f, 245.4f, 0.0f },    { -20.0f, 799.0f, 807.8f, 0.0f },   true    }
};

constexpr float FLOOR_WAY_RANGE = 55.0f;        // from the place where a group enters to the teleporter it is 46
constexpr uint32 FLOOR_WAY_PATIENCE = 6;        // everybody of this floor stands there
constexpr uint32 FLOOR_WAY_LATECOMERS = 20;     // somebody is missing

[[nodiscard]] bool IsUpstairs(Position const* pos)
{
    return pos->GetPositionZ() > UPPER_FLOOR_Z;
}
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

bool IsBotPlayer(Unit const* unit)
{
    Player const* player = unit ? unit->ToPlayer() : nullptr;
    return player && player->GetSession() && player->GetSession()->IsBot();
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

Player* SelectRandomPlayer(WorldObject const* center, float range)
{
    std::vector<Player*> found;
    center->GetMap()->DoForAllPlayers([&](Player* player)
    {
        if (player->IsAlive() && !player->IsGameMaster() && player->IsWithinDist(center, range))
            found.push_back(player);
    });
    return found.empty() ? nullptr : Acore::Containers::SelectRandomContainerElement(found);
}

void BringToFloor(Unit* unit, Position const& floor)
{
    if (!unit || !unit->IsAlive() || unit->GetVehicle())
        return;

    if (std::fabs(unit->GetPositionZ() - floor.GetPositionZ()) > 4.0f)
        unit->NearTeleportTo(floor.GetPositionX(), floor.GetPositionY(), floor.GetPositionZ() + 0.5f,
            unit->GetOrientation());
}

void JumpIn(Creature* creature, Position const& ground, float speed, float height,
    std::function<void(Creature*)> const& landed)
{
    creature->SetHomePosition(ground);
    Milliseconds const travel = Milliseconds(uint32(creature->GetExactDist(ground) / speed * 1000.0f) + 100);
    creature->GetMotionMaster()->MoveJump(ground, speed, height);
    creature->m_Events.AddEventAtOffset([creature, ground, landed]
    {
        if (!creature->IsAlive())
            return;

        creature->SetDisableGravity(false);
        creature->RemoveAurasDueToSpell(SPELL_WATER_WINDOW_JUMP_VISUAL);
        creature->SetFacingTo(ground.GetOrientation());
        landed(creature);
    }, travel);
}

void SwimIn(Creature* creature, Position const& window, Position const& ground, float speed,
    std::function<void(Creature*)> const& landed)
{
    creature->SetImmuneToAll(true);
    creature->SetReactState(REACT_PASSIVE);
    creature->SetDisableGravity(true);
    creature->SetHomePosition(ground);
    Milliseconds const travel = Milliseconds(uint32(creature->GetExactDist(window) / speed * 1000.0f) + 200);
    creature->GetMotionMaster()->MovePoint(0, window, FORCED_MOVEMENT_RUN, speed, false);
    creature->m_Events.AddEventAtOffset([creature, ground, landed]
    {
        if (!creature->IsAlive())
            return;

        creature->CastSpell(creature, SPELL_WATER_WINDOW_JUMP_VISUAL, true);
        JumpIn(creature, ground, 16.0f, 10.0f, [landed](Creature* jumper)
        {
            jumper->SetImmuneToAll(false);
            jumper->SetReactState(REACT_AGGRESSIVE);
            landed(jumper);
        });
    }, travel);
}

bool TottBossAI::StartEncounter(Unit* who)
{
    BossAI::_JustEngagedWith(who);
    if (instance->GetBossState(_encounterId) != IN_PROGRESS)
        return false;

    instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me, 1);
    return true;
}

void TottBossAI::EnterEvadeMode(EvadeReason why)
{
    instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    BossAI::EnterEvadeMode(why);
    summons.DespawnAll();
}

void TottBossAI::JustDied(Unit* killer)
{
    instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    BossAI::JustDied(killer);
    if (_deathText != NO_TEXT)
        Talk(_deathText);
}

void TottBossAI::KilledUnit(Unit* victim)
{
    if (victim->IsPlayer() && _slayText != NO_TEXT)
        Talk(_slayText);
}

Unit* TottBossAI::SelectNonTank(float range)
{
    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, range, true, false))
        return target;

    return me->GetVictim();
}

void TottFighterAI::Reset()
{
    events.Reset();
    scheduler.CancelAll();
}

void TottFighterAI::AttackStart(Unit* target)
{
    if (_strikes)
        ScriptedAI::AttackStart(target);
    else
        AttackStartCaster(target, 15.0f);
}

void TottFighterAI::UpdateAI(uint32 diff)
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

    if (_strikes)
        DoMeleeAttackIfReady();
}

Unit* TottFighterAI::SelectAnybody(float range)
{
    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, range, true))
        return target;

    return me->GetVictim();
}

// ---------------------------------------------------------------------------------
// The instance
// ---------------------------------------------------------------------------------
class instance_throne_of_the_tides : public InstanceMapScript
{
public:
    instance_throne_of_the_tides() : InstanceMapScript(ThroneOfTheTidesScriptName, MAP_THRONE_OF_THE_TIDES) { }

    struct instance_throne_of_the_tides_InstanceMapScript : public InstanceScript
    {
        instance_throne_of_the_tides_InstanceMapScript(Map* map) : InstanceScript(map) { }

        void Initialize() override
        {
            SetHeaders(DataHeader);
            SetBossNumber(TOTT_ENCOUNTER_COUNT);
            SetPersistentDataCount(TOTT_PERSISTENT_COUNT);
            LoadObjectData(creatureData, gameObjectData);
            LoadBossBoundaries(boundaries);

            // The doors depend on the events as much as on the bosses, so UpdateDoors() works all of them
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
            if (GetProgress() < PROGRESS_DEFENSE_SYSTEM)
            {
                scheduler.Schedule(75s, GROUP_ROCKS, [this](TaskContext context)
                {
                    DropRocks();
                    context.Repeat(85s, 120s);
                });

                // A saved instance: Lady Naz'jar is dead, but nobody has used the defence system
                if (IsBossDone(DATA_LADY_NAZJAR))
                    ScheduleDefenseSystem();
            }
            else if (GetProgress() >= PROGRESS_ULTHOK_ARRIVED && !IsBossDone(DATA_COMMANDER_ULTHOK))
                instance->SummonCreature(BOSS_COMMANDER_ULTHOK, ulthokHomePos);

            UpdateDoors();
        }

        void OnCreatureCreate(Creature* creature) override
        {
            InstanceScript::OnCreatureCreate(creature);

            switch (creature->GetEntry())
            {
                case NPC_OZUMAT_VEHICLE_BIG:
                    MakeFarVisible(creature);
                    // Driven away in an earlier session of this instance
                    if (GetProgress() >= PROGRESS_DEFENSE_SYSTEM)
                        creature->SetPhaseMask(PHASE_HIDDEN, true);
                    else
                        scheduler.Schedule(1s, [this](TaskContext /*context*/)
                        {
                            SeatBigOzumat();
                        });
                    break;
                case BOSS_OZUMAT:
                case NPC_OZUMAT_BIG:
                case NPC_OZUMAT_VEHICLE:
                    MakeFarVisible(creature);
                    break;
                case NPC_WORLD_TRIGGER_INFINITE_AOI:
                    creature->SetIsCombatDisallowed(true);
                    MakeFarVisible(creature);
                    if (creature->GetExactDist(ozumatShockPos) < 2.0f)
                        _ozumatShockGUID = creature->GetGUID();
                    else if (creature->GetExactDist2d(ulthokHomePos) < 5.0f)
                        _ulthokCeilingGUID = creature->GetGUID();
                    _triggerGUIDs.push_back(creature->GetGUID());
                    break;
                case NPC_WORLD_TRIGGER_TENTACLE:
                    creature->SetIsCombatDisallowed(true);
                    _tentacleTriggerGUIDs.push_back(creature->GetGUID());
                    break;
                case NPC_GEYSER_DUMMY:
                    creature->SetIsCombatDisallowed(true);
                    creature->SetReactState(REACT_PASSIVE);
                    _geyserGUIDs.push_back(creature->GetGUID());
                    break;
                case NPC_TELEPORTER_ENTRANCE:
                case NPC_TELEPORTER_NEPTULON:
                    SetUpTeleporter(creature);
                    break;
                case NPC_UNSTABLE_CORRUPTION:
                    if (GetData(DATA_SENTRIES) >= SENTRY_COUNT)
                        creature->SetPhaseMask(PHASE_HIDDEN, true);
                    else
                        _corruptionGUIDs.insert(creature->GetGUID());
                    break;
                case NPC_NEPTULON:
                    // He has left with the end of the fight
                    if (IsBossDone(DATA_OZUMAT))
                        creature->SetPhaseMask(PHASE_HIDDEN, true);
                    break;
                default:
                    break;
            }
        }

        void OnCreatureRemove(Creature* creature) override
        {
            InstanceScript::OnCreatureRemove(creature);

            if (creature->GetEntry() == NPC_UNSTABLE_CORRUPTION)
                _corruptionGUIDs.erase(creature->GetGUID());

            // Not at once: while the map unloads, all six of them go, and the gauntlet would be saved as done. A map
            // that unloads has no next moment.
            if (_gauntletRuns)
                scheduler.Schedule(1ms, [this, guid = creature->GetGUID()](TaskContext /*context*/)
                {
                    LeaveGauntlet(guid);
                });
        }

        void OnGameObjectCreate(GameObject* go) override
        {
            InstanceScript::OnGameObjectCreate(go);

            bool const defended = GetProgress() >= PROGRESS_DEFENSE_SYSTEM;
            switch (go->GetEntry())
            {
                case GO_MAW_DOOR_1:
                    HandleGameObject(ObjectGuid::Empty, IsDoorOpen(DATA_MAW_DOOR_1), go);
                    break;
                case GO_MAW_DOOR_2:
                    HandleGameObject(ObjectGuid::Empty, IsDoorOpen(DATA_MAW_DOOR_2), go);
                    break;
                case GO_MAW_DOOR_4:
                    HandleGameObject(ObjectGuid::Empty, IsDoorOpen(DATA_MAW_DOOR_4), go);
                    break;
                case GO_INVISIBLE_DOOR_1:
                case GO_INVISIBLE_DOOR_2:
                    HandleGameObject(ObjectGuid::Empty, defended, go);
                    break;
                case GO_DEFENSE_SYSTEM:
                    if (defended || !IsBossDone(DATA_LADY_NAZJAR))
                        go->SetGameObjectFlag(GO_FLAG_NOT_SELECTABLE);
                    else
                        go->RemoveGameObjectFlag(GO_FLAG_NOT_SELECTABLE);
                    break;
                case GO_LEVIATHAN_TENTACLE_1:
                case GO_LEVIATHAN_TENTACLE_2:
                    if (defended)
                        go->SetPhaseMask(PHASE_HIDDEN, true);
                    break;
                case GO_ABYSSAL_CORAL_CHUNK:
                    if (GetProgress() >= PROGRESS_ULTHOK_ARRIVED)
                        go->SetPhaseMask(PHASE_HIDDEN, true);
                    break;
                case GO_NEPTULONS_CACHE_NORMAL:
                case GO_NEPTULONS_CACHE_HEROIC:
                {
                    // Only the one of this difficulty should be spawned; if both are, the other one stays hidden
                    bool const heroicCache = go->GetEntry() == GO_NEPTULONS_CACHE_HEROIC;
                    if (heroicCache == instance->IsHeroic())
                        _cacheGUID = go->GetGUID();
                    if (!IsBossDone(DATA_OZUMAT) || heroicCache != instance->IsHeroic())
                        go->SetPhaseMask(PHASE_HIDDEN, true);
                    break;
                }
                default:
                    break;
            }
        }

        uint32 GetData(uint32 type) const override
        {
            switch (type)
            {
                case DATA_PROGRESS:
                    return GetPersistentData(PERSIST_PROGRESS);
                case DATA_SENTRIES:
                    return GetPersistentData(PERSIST_SENTRIES);
                default:
                    return 0;
            }
        }

        void SetData(uint32 type, uint32 data) override
        {
            switch (type)
            {
                case DATA_DEFENSE_SYSTEM:
                    if (data == DONE)
                        StartDefenseSystem();
                    break;
                case DATA_NAZJAR_GEYSERS:
                    SetGeysers(data == IN_PROGRESS);
                    break;
                default:
                    break;
            }
        }

        // While the instance loads, the states are still "to be decided" and nothing here runs: OnPlayerEnter and the
        // two OnCreate functions set up a saved instance
        bool SetBossState(uint32 type, EncounterState state) override
        {
            if (!InstanceScript::SetBossState(type, state))
                return false;

            if (state == DONE)
            {
                if (type == DATA_LADY_NAZJAR)
                    HandleNazjarDied();
                else if (type == DATA_OZUMAT)
                    ShowCache();
            }

            scheduler.CancelGroup(GROUP_DOORS);
            if (state == IN_PROGRESS)
                scheduler.Schedule(DOOR_DELAY, GROUP_DOORS, [this](TaskContext /*context*/)
                {
                    UpdateDoors();
                });
            else
                UpdateDoors();

            return true;
        }

        bool CheckRequiredBosses(uint32 bossId, Player const* player = nullptr) const override
        {
            if (_SkipCheckRequiredBosses(player))
                return true;

            return bossId != DATA_COMMANDER_ULTHOK || IsBossDone(DATA_LADY_NAZJAR);
        }

        void OnUnitDeath(Unit* unit) override
        {
            Creature* creature = unit->ToCreature();
            if (!creature)
                return;

            if (creature->GetEntry() == NPC_TAINTED_SENTRY)
            {
                if (GetData(DATA_SENTRIES) < SENTRY_COUNT)
                    SetSentries(GetData(DATA_SENTRIES) + 1);
            }
            else
                LeaveGauntlet(creature->GetGUID());
        }

    private:
        [[nodiscard]] uint32 GetProgress() const { return GetPersistentData(PERSIST_PROGRESS); }

        static void MakeFarVisible(Creature* creature)
        {
            creature->setActive(true);
            creature->SetVisibilityDistanceOverride(VisibilityDistanceType::Infinite);
        }

        // ----- doors -----
        [[nodiscard]] bool IsDoorOpen(uint32 door) const
        {
            switch (door)
            {
                case DATA_MAW_DOOR_1:
                    return GetProgress() >= PROGRESS_GAUNTLET_DONE &&
                        GetBossState(DATA_COMMANDER_ULTHOK) != IN_PROGRESS;
                case DATA_MAW_DOOR_2:
                    return GetBossState(DATA_LADY_NAZJAR) != IN_PROGRESS &&
                        GetBossState(DATA_COMMANDER_ULTHOK) != IN_PROGRESS;
                case DATA_MAW_DOOR_4:
                    return IsBossDone(DATA_OZUMAT) ||
                        (GetData(DATA_SENTRIES) >= SENTRY_COUNT && GetBossState(DATA_OZUMAT) != IN_PROGRESS);
                default:
                    return true;
            }
        }

        void UpdateDoors()
        {
            for (uint32 door : { DATA_MAW_DOOR_1, DATA_MAW_DOOR_2, DATA_MAW_DOOR_4 })
                HandleGameObject(door, IsDoorOpen(door));

            bool const defended = GetProgress() >= PROGRESS_DEFENSE_SYSTEM;
            HandleGameObject(uint32(DATA_INVISIBLE_DOOR_1), defended);
            HandleGameObject(uint32(DATA_INVISIBLE_DOOR_2), defended);
        }

        void SetProgress(TottProgress progress)
        {
            if (GetProgress() >= uint32(progress))
                return;

            StorePersistentData(PERSIST_PROGRESS, progress);
            UpdateDoors();
        }

        // ----- where the players are: once a second -----
        void CheckPlaces()
        {
            if (!_prepared)
                return;

            CarryBots();
            if (IsEncounterInProgress())
                return;

            bool inFirstHall = false;
            bool atGauntlet = false;
            bool upstairs = false;
            bool leftNazjar = false;
            bool atNeptulon = false;
            bool atClosedDoor = false;
            std::vector<Player*> atTentacle;

            Creature* neptulon = GetCreature(DATA_NEPTULON);
            instance->DoForAllPlayers([&](Player* player)
            {
                if (player->IsGameMaster() || !player->IsAlive())
                    return;

                if (IsUpstairs(player))
                {
                    upstairs = true;
                    atGauntlet = atGauntlet || (player->GetPositionX() > -172.0f && player->GetPositionX() < 0.0f);
                    leftNazjar = leftNazjar || player->GetPositionX() < 104.0f;
                    return;
                }

                inFirstHall = inFirstHall || player->GetExactDist(firstInvadersHall) < 52.0f;
                atNeptulon = atNeptulon || (neptulon && player->IsWithinDist(neptulon, 62.0f));
                if (player->IsInCombat())
                    return;

                atClosedDoor = atClosedDoor || player->GetExactDist(neptulonDoorPos) < 25.0f;
                for (Position const& place : tentaclePlaces)
                    if (player->GetExactDist(place) < 10.0f)
                        atTentacle.push_back(player);
            });

            uint32 const progress = GetProgress();
            if (progress < PROGRESS_FIRST_INVADERS && inFirstHall)
            {
                SetProgress(PROGRESS_FIRST_INVADERS);
                CallFirstInvaders();
            }

            if (progress < PROGRESS_GAUNTLET_DONE && atGauntlet && !_gauntletRuns)
                StartGauntlet();

            if (progress == PROGRESS_DEFENSE_SYSTEM && upstairs &&
                (leftNazjar || ++_ulthokPatience >= ULTHOK_PATIENCE))
                CallUlthok();

            if (progress < PROGRESS_DEFENSE_SYSTEM)
                KnockAway(atTentacle);

            if (atNeptulon && !_neptulonGreeted && !IsBossDone(DATA_OZUMAT) && IsDoorOpen(DATA_MAW_DOOR_4))
            {
                _neptulonGreeted = true;
                neptulon->AI()->DoAction(ACTION_NEPTULON_GREET);
            }

            if (progress >= PROGRESS_DEFENSE_SYSTEM && atClosedDoor && !IsDoorOpen(DATA_MAW_DOOR_4))
            {
                if (++_doorPatience >= DOOR_PATIENCE)
                    SetSentries(SENTRY_COUNT);
            }
            else
                _doorPatience = 0;
        }

        // ----- lift and teleporters -----
        void CarryBots()
        {
            uint32 humansAbove = 0;
            uint32 humansBelow = 0;
            std::vector<Player*> bots;
            instance->DoForAllPlayers([&](Player* player)
            {
                if (player->IsGameMaster() || !player->IsAlive() || player->GetMovementMgr().IsBeingTeleported())
                    return;

                if (IsBotPlayer(player))
                    bots.push_back(player);
                else if (IsUpstairs(player))
                    ++humansAbove;
                else if (player->GetPositionZ() < 300.0f)       // not somebody who still rides the lift
                    ++humansBelow;
            });

            if (bots.empty())
                return;

            // Bots follow the people. Without people they go where the next boss is.
            bool goUp = !IsBossDone(DATA_LADY_NAZJAR) || !IsBossDone(DATA_COMMANDER_ULTHOK);
            if (humansAbove || humansBelow)
                goUp = humansAbove >= humansBelow;

            uint32 onWrongFloor = 0;
            std::vector<std::pair<Player*, Position const*>> waiting;
            for (Player* bot : bots)
            {
                if (IsUpstairs(bot) == goUp)
                    continue;

                ++onWrongFloor;
                if (bot->IsInCombat() || bot->GetVehicle())
                    continue;

                for (FloorWay const& way : floorWays)
                {
                    bool const shut = way.teleporter && !IsBossDone(DATA_LADY_NAZJAR);
                    if (shut && (!goUp || GetProgress() < PROGRESS_FIRST_INVADERS))
                        continue;

                    if (bot->GetExactDist(goUp ? way.below : way.above) > FLOOR_WAY_RANGE)
                        continue;

                    FloorWay const& taken = shut ? floorWays[0] : way;
                    waiting.emplace_back(bot, goUp ? &taken.above : &taken.below);
                    break;
                }
            }

            if (waiting.empty())
            {
                _carryPatience = 0;
                return;
            }

            ++_carryPatience;
            if (_carryPatience < (waiting.size() == onWrongFloor ? FLOOR_WAY_PATIENCE : FLOOR_WAY_LATECOMERS))
                return;

            _carryPatience = 0;
            for (auto const& [bot, target] : waiting)
                bot->NearTeleportTo(target->GetPositionX() + frand(-3.0f, 3.0f),
                    target->GetPositionY() + frand(-3.0f, 3.0f), target->GetPositionZ() + 0.5f,
                    target->GetOrientation());
        }

        void SetUpTeleporter(Creature* teleporter)
        {
            if (!teleporter)
                return;

            if (!IsBossDone(DATA_LADY_NAZJAR))
            {
                teleporter->RemoveNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
                return;
            }

            teleporter->SetNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
            teleporter->CastSpell(teleporter, SPELL_TELEPORTER_ACTIVE_VISUAL, true);
        }

        // ----- naga through the windows -----
        Creature* CallInvader(InvaderWay const& way)
        {
            Creature* invader = instance->SummonCreature(way.entry, way.spawn);
            if (invader)
                SwimIn(invader, way.window, way.ground, 10.0f, [](Creature* landed)
                {
                    landed->SetEmoteState(EMOTE_STATE_READY2H);
                });
            return invader;
        }

        void CallFirstInvaders()
        {
            for (InvaderWay const& way : firstInvaders)
                CallInvader(way);
        }

        void StartGauntlet()
        {
            _gauntletRuns = true;
            _gauntletGUIDs.clear();
            if (Creature* nazjar = instance->SummonCreature(NPC_LADY_NAZJAR_GAUNTLET, gauntletNazjarPos))
                nazjar->AI()->DoAction(ACTION_GAUNTLET_START);

            for (InvaderWay const& way : gauntletInvaders)
                if (Creature* invader = CallInvader(way))
                    _gauntletGUIDs.insert(invader->GetGUID());

            // Nobody came (a template is missing): the way must not stay shut
            if (_gauntletGUIDs.empty())
                EndGauntlet();
        }

        // One of the six is dead or gone, whatever has happened to him
        void LeaveGauntlet(ObjectGuid const& guid)
        {
            if (_gauntletRuns && _gauntletGUIDs.erase(guid) && _gauntletGUIDs.empty())
                EndGauntlet();
        }

        void EndGauntlet()
        {
            _gauntletRuns = false;
            SetProgress(PROGRESS_GAUNTLET_DONE);
            if (Creature* nazjar = GetCreature(DATA_NAZJAR_GAUNTLET))
                nazjar->AI()->DoAction(ACTION_GAUNTLET_RETREAT);
        }

        // ----- defence system -----
        void HandleNazjarDied()
        {
            // Without her nobody holds the first door
            SetProgress(PROGRESS_GAUNTLET_DONE);
            if (GameObject* system = GetGameObject(DATA_DEFENSE_SYSTEM))
                system->RemoveGameObjectFlag(GO_FLAG_NOT_SELECTABLE);

            SetUpTeleporter(GetCreature(DATA_TELEPORTER_ENTRANCE));
            SetUpTeleporter(GetCreature(DATA_TELEPORTER_NEPTULON));
            ScheduleDefenseSystem();
        }

        void ScheduleDefenseSystem()
        {
            scheduler.CancelGroup(GROUP_DEFENSE);
            scheduler.Schedule(DEFENSE_DELAY, GROUP_DEFENSE, [this](TaskContext /*context*/)
            {
                StartDefenseSystem();
            });
        }

        void StartDefenseSystem()
        {
            if (!IsBossDone(DATA_LADY_NAZJAR) || GetProgress() >= PROGRESS_DEFENSE_SYSTEM)
                return;

            SetProgress(PROGRESS_DEFENSE_SYSTEM);
            scheduler.CancelGroup(GROUP_ROCKS);

            if (GameObject* system = GetGameObject(DATA_DEFENSE_SYSTEM))
            {
                system->SetGameObjectFlag(GO_FLAG_NOT_SELECTABLE);
                system->SendCustomAnim(0);
            }

            ShockOzumat();
            scheduler.Schedule(2s, [this](TaskContext /*context*/)
            {
                if (Creature* ozumat = GetCreature(DATA_OZUMAT_BIG))
                    ozumat->ChangeSeat(SEAT_SHOCKED);
            });
            scheduler.Schedule(31s, [this](TaskContext /*context*/)
            {
                if (Creature* ozumat = GetCreature(DATA_OZUMAT_BIG))
                    ozumat->ChangeSeat(SEAT_ESCAPE);
            });
            scheduler.Schedule(37s, [this](TaskContext /*context*/)
            {
                if (Creature* ozumat = GetCreature(DATA_OZUMAT_BIG))
                    ozumat->DespawnOrUnsummon();
                if (Creature* vehicle = GetCreature(DATA_OZUMAT_VEHICLE_BIG))
                    vehicle->SetPhaseMask(PHASE_HIDDEN, true);
            });

            // His arms leave the two corridors
            HandleGameObject(uint32(DATA_TENTACLE_1), true);
            HandleGameObject(uint32(DATA_TENTACLE_2), true);
            scheduler.Schedule(15s, [this](TaskContext /*context*/)
            {
                Hide(DATA_TENTACLE_2);
            });
            scheduler.Schedule(17s, [this](TaskContext /*context*/)
            {
                CallCorridorGuards();
            });
            scheduler.Schedule(20s, [this](TaskContext /*context*/)
            {
                Hide(DATA_TENTACLE_1);
            });
        }

        void Hide(uint32 object)
        {
            if (GameObject* go = GetGameObject(object))
                go->SetPhaseMask(PHASE_HIDDEN, true);
        }

        // Lightning around the building for thirty seconds. Cataclysm lets every trigger cast twelve times a second;
        // six bolts a second look alike.
        void ShockOzumat()
        {
            scheduler.Schedule(500ms, [this](TaskContext context)
            {
                static constexpr std::array<uint32, 3> bolts =
                    { SPELL_SHOCK_DEFENSE_1, SPELL_SHOCK_DEFENSE_2, SPELL_SHOCK_DEFENSE_3 };

                if (!_triggerGUIDs.empty())
                    for (uint32 bolt : bolts)
                        if (Creature* trigger = instance->GetCreature(
                            Acore::Containers::SelectRandomContainerElement(_triggerGUIDs)))
                            trigger->CastSpell(trigger, bolt, true);

                Creature* ozumat = GetCreature(DATA_OZUMAT_BIG);
                Creature* system = instance->GetCreature(_ozumatShockGUID);
                if (ozumat && system)
                    system->CastSpell(ozumat, SPELL_SHOCK_DEFENSE_OZUMAT, true);

                if (context.GetRepeatCounter() < 58)
                    context.Repeat();
            });
        }

        void SeatBigOzumat()
        {
            Creature* vehicle = GetCreature(DATA_OZUMAT_VEHICLE_BIG);
            if (!vehicle || GetCreature(DATA_OZUMAT_BIG) || GetProgress() >= PROGRESS_DEFENSE_SYSTEM)
                return;

            if (Creature* ozumat = instance->SummonCreature(NPC_OZUMAT_BIG, vehicle->GetPosition()))
            {
                ozumat->SetImmuneToAll(true);
                ozumat->SetReactState(REACT_PASSIVE);
                ozumat->SetIsCombatDisallowed(true);
                ozumat->SetDisableGravity(true);
                ozumat->EnterVehicle(vehicle, SEAT_TENTACLES);
            }
        }

        void CallCorridorGuards()
        {
            for (CorridorGuard const& place : corridorGuards)
            {
                if (Creature* guard = instance->SummonCreature(place.entry, place.spawn))
                {
                    guard->SetHomePosition(place.stand);
                    guard->GetMotionMaster()->MovePoint(0, place.stand, FORCED_MOVEMENT_RUN);
                }
            }
        }

        // Nobody passes the tentacles. Once in three seconds is enough.
        void KnockAway(std::vector<Player*> const& players)
        {
            if (players.empty() || ++_knockCount % 3 != 1)
                return;

            for (Player* player : players)
            {
                for (ObjectGuid const& guid : _tentacleTriggerGUIDs)
                {
                    Creature* trigger = instance->GetCreature(guid);
                    if (!trigger || !player->IsWithinDist(trigger, 60.0f))
                        continue;

                    trigger->CastSpell(player, SPELL_TENTACLE_KNOCKBACK, true);
                    break;
                }
            }
        }

        // Ozumat shakes the building: stones fall where somebody sees them. They hurt nobody.
        void DropRocks()
        {
            uint32 dropped = 0;
            Acore::Containers::RandomShuffle(_triggerGUIDs);
            for (ObjectGuid const& guid : _triggerGUIDs)
            {
                Creature* trigger = instance->GetCreature(guid);
                if (!trigger || !SelectRandomPlayer(trigger, 90.0f))
                    continue;

                trigger->CastSpell(trigger, SPELL_FALLING_ROCKS, true);
                if (++dropped >= 4)
                    break;
            }
        }

        // ----- Lady Naz'jar's room -----
        void SetGeysers(bool active)
        {
            for (ObjectGuid const& guid : _geyserGUIDs)
            {
                Creature* geyser = instance->GetCreature(guid);
                if (!geyser)
                    continue;

                geyser->m_Events.KillAllEvents(false);
                geyser->RemoveAurasDueToSpell(SPELL_GEYSER_DUMMY);
                geyser->RemoveAurasDueToSpell(SPELL_GEYSER_DUMMY_KNOCKBACK);
                if (!active)
                    continue;

                geyser->CastSpell(geyser, SPELL_GEYSER_DUMMY, true);
                geyser->m_Events.AddEventAtOffset([geyser]
                {
                    geyser->RemoveAurasDueToSpell(SPELL_GEYSER_DUMMY);
                    geyser->CastSpell(geyser, SPELL_GEYSER_DUMMY_KNOCKBACK, true);
                }, 6s);
            }
        }

        // ----- Commander Ulthok -----
        void CallUlthok()
        {
            SetProgress(PROGRESS_ULTHOK_ARRIVED);
            if (Creature* ceiling = instance->GetCreature(_ulthokCeilingGUID))
                ceiling->CastSpell(ceiling, SPELL_ULTHOK_INTRO_CEILING, true);

            if (Creature* ulthok = instance->SummonCreature(BOSS_COMMANDER_ULTHOK, ulthokCeilingPos))
            {
                ulthok->SetHomePosition(ulthokHomePos);
                ulthok->PlayDirectSound(SOUND_ULTHOK_INTRO);
                ulthok->AI()->DoAction(ACTION_ULTHOK_FALL);
            }

            scheduler.Schedule(2s, [this](TaskContext /*context*/)
            {
                if (GameObject* coral = GetGameObject(DATA_CORAL_CHUNK))
                    coral->SendCustomAnim(0);
            });
            scheduler.Schedule(2800ms, [this](TaskContext /*context*/)
            {
                Hide(DATA_CORAL_CHUNK);
            });
        }

        // ----- Neptulon's side of the lower floor -----
        void SetSentries(uint32 dead)
        {
            StorePersistentData(PERSIST_SENTRIES, dead);
            if (dead < SENTRY_COUNT)
                return;

            UpdateDoors();
            GuidSet const corruptions = _corruptionGUIDs;
            for (ObjectGuid const& guid : corruptions)
                if (Creature* corruption = instance->GetCreature(guid))
                    corruption->AI()->DoAction(ACTION_CORRUPTION_END);
        }

        void ShowCache()
        {
            if (GameObject* cache = instance->GetGameObject(_cacheGUID))
            {
                cache->SetPhaseMask(PHASE_SHOWN, true);
                cache->RemoveGameObjectFlag(GO_FLAG_NOT_SELECTABLE);
            }
        }

        ObjectGuid _ozumatShockGUID;
        ObjectGuid _ulthokCeilingGUID;
        ObjectGuid _cacheGUID;
        GuidVector _triggerGUIDs;
        GuidVector _tentacleTriggerGUIDs;
        GuidVector _geyserGUIDs;
        GuidSet _gauntletGUIDs;
        GuidSet _corruptionGUIDs;
        uint32 _doorPatience = 0;
        uint32 _ulthokPatience = 0;
        uint32 _carryPatience = 0;
        uint32 _knockCount = 0;
        bool _prepared = false;
        bool _gauntletRuns = false;
        bool _neptulonGreeted = false;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_throne_of_the_tides_InstanceMapScript(map);
    }
};
}

void AddSC_instance_throne_of_the_tides()
{
    new ThroneOfTheTides::instance_throne_of_the_tides();
}
