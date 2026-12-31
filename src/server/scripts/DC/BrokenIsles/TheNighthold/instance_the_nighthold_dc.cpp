/*
 * This file is part of the AzerothCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU Affero General Public License as published by the
 * Free Software Foundation; either version 3 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License for
 * more details.
 *
 * You should have received a copy of the GNU Affero General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

/*
 * The Nighthold (map 1530) - instance script
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/TheNighthold/instance_the_nighthold.cpp at 9fa16d1ff).
 * LegionCore is GPL-2.0-or-later.
 *
 * Skorpyron, the Chronomatic Anomaly and Trilliax come one after the other. Then Aluriel, Etraeus, Tel'arn, Krosus and
 * Tichondrius in any order, then Elisande, then Gul'dan.
 *
 * DC deltas vs LegionCore:
 *   * No door answers to a click. The door to the Anomaly hangs on Torm's death and is saved.
 *   * Gul'dan needs Elisande dead, a check LegionCore does not have.
 *   * Whoever enters after the first victories is set down further in, but only at the way in, so that a login or a
 *     summon never moves anyone.
 *   * Who falls off the raid's bridges and platforms out of a fight is brought back, the dead and bots always: a body
 *     nobody can reach cannot be brought back to life.
 *   * In a raid of bots the teleporters work by themselves (see npc_nighthold_teleporter).
 *   * A player who leaves loses every state of the fights that must not go along (RaidStates).
 */

#include "Creature.h"
#include "GameObject.h"
#include "GameTime.h"
#include "InstanceMapScript.h"
#include "InstanceScript.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerMovementMgr.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "TaskScheduler.h"
#include "the_nighthold_dc.h"

using namespace Nighthold;

namespace
{
DoorData const doorData[] =
{
    { GO_SKORPYRON_ROOM,      DATA_SKORPYRON,   DOOR_TYPE_ROOM    },
    { GO_SKORPYRON_EXIT,      DATA_SKORPYRON,   DOOR_TYPE_PASSAGE },
    { GO_ANOMALY_ROOM,        DATA_ANOMALY,     DOOR_TYPE_ROOM    },
    { GO_ANOMALY_EXIT,        DATA_ANOMALY,     DOOR_TYPE_PASSAGE },
    { GO_TRILLIAX_ROOM_1,     DATA_TRILLIAX,    DOOR_TYPE_ROOM    },
    { GO_TRILLIAX_ROOM_2,     DATA_TRILLIAX,    DOOR_TYPE_ROOM    },
    { GO_TRILLIAX_EXIT,       DATA_TRILLIAX,    DOOR_TYPE_PASSAGE },
    { GO_SEALED_DOOR,         DATA_ALURIEL,     DOOR_TYPE_PASSAGE },
    { GO_ETRAEUS_ROOM,        DATA_ETRAEUS,     DOOR_TYPE_ROOM    },
    { GO_TELARN_ROOM_LEFT,    DATA_TELARN,      DOOR_TYPE_ROOM    },
    { GO_TELARN_ROOM_RIGHT,   DATA_TELARN,      DOOR_TYPE_ROOM    },
    { GO_TICHONDRIUS_BALCONY, DATA_TICHONDRIUS, DOOR_TYPE_ROOM    },
    { GO_TICHONDRIUS_ROOM_1,  DATA_TICHONDRIUS, DOOR_TYPE_ROOM    },
    { GO_TICHONDRIUS_ROOM_2,  DATA_TICHONDRIUS, DOOR_TYPE_ROOM    },
    { GO_TICHONDRIUS_ROOM_3,  DATA_TICHONDRIUS, DOOR_TYPE_ROOM    },
    { GO_TICHONDRIUS_ROOM_4,  DATA_TICHONDRIUS, DOOR_TYPE_ROOM    },
    { GO_ELISANDE_ROOM_1,     DATA_ELISANDE,    DOOR_TYPE_ROOM    },
    { GO_ELISANDE_ROOM_2,     DATA_ELISANDE,    DOOR_TYPE_ROOM    },
    { GO_ELISANDE_ROOM_3,     DATA_ELISANDE,    DOOR_TYPE_ROOM    },
    { 0,                      0,                DOOR_TYPE_ROOM    }
};

ObjectData const creatureData[] =
{
    { NPC_SKORPYRON,           DATA_SKORPYRON        },
    { NPC_CHRONOMATIC_ANOMALY, DATA_ANOMALY          },
    { NPC_TRILLIAX,            DATA_TRILLIAX         },
    { NPC_ALURIEL,             DATA_ALURIEL          },
    { NPC_ETRAEUS,             DATA_ETRAEUS          },
    { NPC_TELARN,              DATA_TELARN           },
    { NPC_KROSUS,              DATA_KROSUS           },
    { NPC_TICHONDRIUS,         DATA_TICHONDRIUS      },
    { NPC_ELISANDE,            DATA_ELISANDE         },
    { NPC_GULDAN,              DATA_GULDAN           },
    { NPC_TORM,                DATA_TORM             },
    { NPC_SLUDGERAX,           DATA_SLUDGERAX        },
    { NPC_BELERON,             DATA_BELERON          },
    { NPC_XIV,                 DATA_XIV              },
    { NPC_PHARAMERE,           DATA_PHARAMERE        },
    { NPC_IMAGE_OF_KHADGAR,    DATA_IMAGE_OF_KHADGAR },
    { 0,                       0                     }
};

ObjectData const gameObjectData[] =
{
    { GO_WALKWAY_1,        DATA_WALKWAY_1       },
    { GO_WALKWAY_2,        DATA_WALKWAY_2       },
    { GO_WALKWAY_3,        DATA_WALKWAY_3       },
    { GO_WALKWAY_4,        DATA_WALKWAY_4       },
    { GO_ETRAEUS_DOME,     DATA_DOME            },
    { GO_GULDAN_PLATFORM,  DATA_GULDAN_PLATFORM },
    { GO_EYE_OF_AMANTHUL,  DATA_EYE_OF_AMANTHUL },
    { GO_STATUE_1,         DATA_STATUE_1        },
    { GO_STATUE_2,         DATA_STATUE_2        },
    { GO_STATUE_3,         DATA_STATUE_3        },
    { GO_STATUE_4,         DATA_STATUE_4        },
    { 0,                   0                    }
};

float const EntranceRadius = 45.0f;

struct Box
{
    float MinX, MaxX, MinY, MaxY, MinZ, MaxZ;

    bool Contains(Position const& pos) const
    {
        return pos.GetPositionX() >= MinX && pos.GetPositionX() <= MaxX
            && pos.GetPositionY() >= MinY && pos.GetPositionY() <= MaxY
            && pos.GetPositionZ() >= MinZ && pos.GetPositionZ() <= MaxZ;
    }
};

// Who falls below a way without solid ground under it is set down at the goal. In the fight of the boss that is a death
// for the living; bots lose a part of their health.
struct FallZone
{
    Box Area;
    Position Goal;
    uint32 Boss;
    uint32 RequiredBoss;        // only once this one is dead, EncounterCount = always
};

FallZone const FallZones[] =
{
    // The sea under the Shattered Walkway
    { { -330.0f, 60.0f, 2630.0f, 2960.0f, -200.0f, -2.0f }, WalkwayPos, DATA_KROSUS, EncounterCount },
    // Under the platform on the top
    { { 170.0f, 400.0f, 3020.0f, 3250.0f, 385.0f, 455.0f }, GuldanPos, DATA_GULDAN, DATA_ELISANDE }
};

// Where the way is a jump or a stream of light in Legion. Bots go through once a player who is no bot is at the goal,
// or at once if there is none in the raid.
struct Passage
{
    uint32 RequiredBoss;        // only once this one is dead
    uint32 LastBoss;            // the bots have no reason to go once this one is dead
    Box Area;
    Box Bots;
    Position Goal;
};

float const PassageGoalRadius = 60.0f;

Passage const Passages[] =
{
    // The end of the way behind Trilliax: up to the catacombs
    { DATA_TRILLIAX, EncounterCount, { 418.0f, 430.0f, 3366.0f, 3381.0f, -213.0f, -200.0f },
        { 395.0f, 500.0f, 3350.0f, 3395.0f, -228.0f, -200.0f }, CatacombsPos },
    // Down from the courtyard to the Shattered Walkway: players jump, bots do not
    { DATA_TRILLIAX, DATA_KROSUS, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
        { 20.0f, 125.0f, 2870.0f, 2985.0f, 60.0f, 125.0f }, WalkwayPos }
};

// Whoever jumps down there lands softly.
Box const WalkwayJump = { -60.0f, 90.0f, 2800.0f, 2950.0f, 0.0f, 112.0f };

// Krosus' loot lies in a chest, one kind for each difficulty.
Position const ChestPlace = { -18.8f, 2839.5f, 3.2f, 3.67f };
uint32 const ChestOffset[MAX_RAID_DIFFICULTY] = { 0, 1400000, 1500000, 1600000 };

// Up from the catacombs through the gate into the courtyard
Box const GateBox = { 535.0f, 575.0f, 3195.0f, 3222.0f, 100.0f, 125.0f };
Position const GatePos = { 549.4f, 3208.2f, 109.4f, 0.0f };

// The raid's allies stand on the stairs once Aluriel is dead, and round the Eye of Aman'thul once Gul'dan is.
float const TopHeight = 460.0f;

// States of the fights nobody may carry out of the raid.
uint32 const RaidStates[] =
{
    // Skorpyron
    204284, 204483, 204531, 204766,
    // Between the bosses
    222079, 223539, 224234, 224560, 224632,
    // Chronomatic Anomaly
    206607, 206609, 206617, 207011, 207012, 207013, 212099,
    // Trilliax
    206488, 206641, 206798, 206838, 208499, 208910, 211615, 214573,
    // Spellblade Aluriel
    212531, 212587, 212647, 213148, 213166, 213504, 213621, 213622, 215458,
    // Star Augur Etraeus
    205429, 205445, 205649, 205984, 206388, 206398, 206464, 206585, 206589, 206603, 206936, 206965,
    207143, 207831, 216344, 216345,
    // High Botanist Tel'arn
    218304, 218342, 218503, 218780, 218809, 218821, 219235, 219340,
    // Krosus
    205344, 206677,
    // Tichondrius
    206311, 206466, 206480, 208230, 212794, 213534, 215413, 215879, 215988, 216024, 216027, 216040,
    216726,
    // Grand Magistrix Elisande
    209030, 209136, 209165, 209166, 209244, 209598, 209615, 209973, 211261, 211887,
    // Gul'dan
    206384, 206896, 208671, 208802, 209011, 212568, 221603, 221606, 221728, 221891, 229951
};
}

class instance_the_nighthold : public InstanceMapScript
{
public:
    instance_the_nighthold() : InstanceMapScript(NightholdScriptName, MapNighthold) { }

    struct instance_the_nighthold_InstanceMapScript : public InstanceScript
    {
        instance_the_nighthold_InstanceMapScript(Map* map) : InstanceScript(map)
        {
            SetHeaders(DataHeader);
            SetBossNumber(EncounterCount);
            SetPersistentDataCount(PERSIST_DATA_COUNT);
            LoadDoorData(doorData);
            LoadObjectData(creatureData, gameObjectData);

            scheduler.Schedule(1s, [this](TaskContext context)
            {
                WatchPlayers();
                context.Repeat(1s);
            });
        }

        void Update(uint32 diff) override
        {
            InstanceScript::Update(diff);

            for (auto const& ref : instance->GetPlayers())
                if (Player* player = ref.GetSource())
                    if (player->IsInWorld() && player->IsFalling() && WalkwayJump.Contains(player->GetPosition()))
                        player->GetMovementMgr().SetFallInformation(uint32(GameTime::GetGameTime().count()),
                            player->GetPositionZ());
        }

        void OnPlayerEnter(Player* player) override
        {
            InstanceScript::OnPlayerEnter(player);

            // After a crash the states of the last fight are still in the character's save.
            RemoveRaidStates(player);

            if (player->IsGameMaster() || !player->IsWithinDist3d(&EntrancePos, EntranceRadius))
                return;

            Position const goal = GetEntrance();
            if (goal.GetExactDist(EntrancePos) < 1.0f)
                return;

            // The player is not in the map's lists yet, so the step in waits for the next update.
            ObjectGuid const guid = player->GetGUID();
            scheduler.Schedule(1s, [this, guid, goal](TaskContext const& /*context*/)
            {
                if (Player* entered = ObjectAccessor::GetPlayer(instance, guid))
                    if (entered->IsWithinDist3d(&EntrancePos, EntranceRadius))
                        DCNighthold::BringTo(entered, goal);
            });
        }

        void OnPlayerLeave(Player* player) override
        {
            InstanceScript::OnPlayerLeave(player);
            RemoveRaidStates(player);
        }

        void OnCreatureCreate(Creature* creature) override
        {
            InstanceScript::OnCreatureCreate(creature);

            switch (creature->GetEntry())
            {
                case NPC_THALYSSRA:
                    // Three of them: on the way in, in the catacombs and on the top.
                    if (creature->GetPositionZ() < 0.0f)
                        _thalyssra = creature->GetGUID();
                    else if (creature->GetPositionZ() < TopHeight)
                        _thalyssraCatacombs = creature->GetGUID();
                    break;
                case NPC_NIGHTHOLD_CITIZEN:
                    if (creature->IsWithinDist2d(&GatePos, 20.0f))
                        _citizensAtTheGate.push_back(creature->GetGUID());
                    break;
                case NPC_IMAGE_OF_KHADGAR:
                    DCNighthold::SetShown(creature, IsBossDone(DATA_KROSUS));
                    break;
                case NPC_KROSUS:
                    DCNighthold::SetShown(creature, GetData(DATA_KROSUS_EVENT) == DONE);
                    break;
                default:
                    break;
            }

            // Khadgar and Thalyssra stand elsewhere as well.
            bool const isOnTop = creature->GetPositionZ() >= TopHeight;
            if (!creature->IsSummon() && (IsAlly(creature->GetEntry())
                || (isOnTop && (creature->GetEntry() == NPC_THALYSSRA || creature->GetEntry() == NPC_KHADGAR))))
            {
                (isOnTop ? _alliesOnTop : _alliesOnStairs).push_back(creature->GetGUID());
                DCNighthold::SetShown(creature, IsBossDone(isOnTop ? DATA_GULDAN : DATA_ALURIEL));
            }
        }

        void OnGameObjectCreate(GameObject* go) override
        {
            InstanceScript::OnGameObjectCreate(go);

            // No door of the raid answers to a click.
            if (go->GetGoType() == GAMEOBJECT_TYPE_DOOR)
                go->SetGameObjectFlag(GO_FLAG_NOT_SELECTABLE);

            // The object is not in the map's store yet, so it is handed over instead of looked up.
            switch (go->GetEntry())
            {
                case GO_NIGHTWELL_DOOR:
                    _nightwellDoor = go->GetGUID();
                    HandleGameObject(ObjectGuid::Empty, GetData(DATA_TORM_EVENT) == DONE, go);
                    break;
                case GO_WALKWAY_1:
                case GO_WALKWAY_2:
                case GO_WALKWAY_3:
                case GO_WALKWAY_4:
                    go->SetDestructibleBuildingModifyState(true);
                    break;
                case GO_NIGHTWELL_LIGHT:
                    go->SetGameObjectFlag(GO_FLAG_NOT_SELECTABLE);
                    break;
                default:
                    break;
            }
        }

        void OnUnitDeath(Unit* unit) override
        {
            if (unit->GetEntry() == NPC_TORM)
                SetData(DATA_TORM_EVENT, DONE);
        }

        bool SetBossState(uint32 type, EncounterState state) override
        {
            if (!InstanceScript::SetBossState(type, state))
                return false;

            if (state != DONE)
                return true;

            switch (type)
            {
                case DATA_SKORPYRON:
                    SendThalyssra(ACTION_1);
                    break;
                case DATA_ANOMALY:
                    SendThalyssra(ACTION_3);
                    break;
                case DATA_TRILLIAX:
                    SendThalyssra(ACTION_4);
                    break;
                case DATA_ALURIEL:
                    ShowAllies(_alliesOnStairs);
                    break;
                case DATA_KROSUS:
                    instance->SummonGameObject(GO_KROSUS_CHEST + ChestOffset[instance->GetDifficulty()], ChestPlace,
                        0.0f, 0.0f, 0.0f, 0.0f, WEEK);
                    if (Creature* khadgar = GetCreature(DATA_IMAGE_OF_KHADGAR))
                        DCNighthold::SetShown(khadgar, true);
                    break;
                case DATA_GULDAN:
                    ShowAllies(_alliesOnTop);
                    break;
                default:
                    break;
            }

            return true;
        }

        bool CheckRequiredBosses(uint32 bossId, Player const* player) const override
        {
            if (_SkipCheckRequiredBosses(player))
                return true;

            switch (bossId)
            {
                case DATA_SKORPYRON:
                    return true;
                case DATA_ANOMALY:
                case DATA_TRILLIAX:
                case DATA_GULDAN:
                    return IsBossDone(bossId - 1);
                case DATA_ELISANDE:
                    return IsWayToElisandeOpen();
                default:
                    return IsBossDone(DATA_TRILLIAX);
            }
        }

        void SetData(uint32 type, uint32 data) override
        {
            if (type < DATA_EVENT_FIRST || type >= DATA_EVENT_END || GetData(type) == data)
                return;

            StorePersistentData(type - DATA_EVENT_FIRST, data);
            if (data != DONE)
                return;

            switch (type)
            {
                case DATA_TORM_EVENT:
                    SendThalyssra(ACTION_2);
                    scheduler.Schedule(6500ms, [this](TaskContext const& /*context*/)
                    {
                        HandleGameObject(_nightwellDoor, true);
                    });
                    break;
                case DATA_KROSUS_EVENT:
                    scheduler.Schedule(5s, [this](TaskContext const& /*context*/)
                    {
                        if (Creature* krosus = GetCreature(DATA_KROSUS))
                        {
                            DCNighthold::SetShown(krosus, true);
                            DCNighthold::SendAction(krosus, ACTION_START);
                        }
                    });
                    break;
                case DATA_GATE_EVENT:
                    ScareCitizens();
                    break;
                default:
                    break;
            }
        }

        uint32 GetData(uint32 type) const override
        {
            if (type >= DATA_EVENT_FIRST && type < DATA_EVENT_END)
                return GetPersistentData(type - DATA_EVENT_FIRST);

            return 0;
        }

        ObjectGuid GetGuidData(uint32 type) const override
        {
            switch (type)
            {
                case DATA_THALYSSRA:
                    return _thalyssra;
                case DATA_THALYSSRA_CATACOMBS:
                    return _thalyssraCatacombs;
                default:
                    return InstanceScript::GetGuidData(type);
            }
        }

    private:
        static void RemoveRaidStates(Player* player)
        {
            for (uint32 spellId : RaidStates)
                DCNighthold::RemoveAuraFor(player, spellId);
        }

        static bool IsAlly(uint32 entry)
        {
            switch (entry)
            {
                case 107997:            // Silgryn
                case 114838:            // Tyrande Whisperwind
                case 114841:            // Lady Liadrin
                case 114883:            // Grand Magister Rommath
                case 115499:            // Silgryn
                case 115772:            // Kal
                case 115840:            // Arcanist Valtrois
                case 116146:            // Illidan Stormrage
                case 116256:            // Victoire
                case 116372:            // Arluelle
                    return true;
                default:
                    return false;
            }
        }

        void ShowAllies(GuidVector const& allies)
        {
            for (ObjectGuid const& guid : allies)
                if (Creature* ally = instance->GetCreature(guid))
                    DCNighthold::SetShown(ally, true);
        }

        void SendThalyssra(int32 action) { DCNighthold::SendAction(instance->GetCreature(_thalyssra), action); }

        // The first people of the palace who see the raid come up run for their lives.
        void ScareCitizens()
        {
            bool hasSpoken = false;
            for (ObjectGuid const& guid : _citizensAtTheGate)
                if (Creature* citizen = instance->GetCreature(guid))
                {
                    if (!citizen->IsAlive())
                        continue;

                    if (!hasSpoken)
                        DCPandaria::SayIfText(citizen, 3);
                    hasSpoken = true;
                    citizen->GetMotionMaster()->MovePoint(0, 568.30f, 3286.02f, 109.36f);
                    citizen->DespawnOrUnsummon(12s);
                }
        }

        bool IsWayToElisandeOpen() const
        {
            for (uint32 boss = DATA_SKORPYRON; boss < DATA_ELISANDE; ++boss)
                if (!IsBossDone(boss))
                    return false;

            return true;
        }

        // Where a raid that comes back starts.
        Position GetEntrance() const
        {
            if (IsBossDone(DATA_ELISANDE))
                return GuldanPos;
            if (IsWayToElisandeOpen())
                return ElisandePos;
            if (IsBossDone(DATA_ALURIEL) || GetData(DATA_GATE_EVENT) == DONE)
                return CourtyardPos;
            if (IsBossDone(DATA_TRILLIAX))
                return CatacombsPos;
            if (IsBossDone(DATA_ANOMALY))
                return AnomalyPos;
            if (IsBossDone(DATA_SKORPYRON))
                return SkorpyronPos;

            return EntrancePos;
        }

        void WatchPlayers()
        {
            for (auto const& ref : instance->GetPlayers())
            {
                Player* player = ref.GetSource();
                if (!player || !player->IsInWorld() || player->IsGameMaster() ||
                    player->GetMovementMgr().IsBeingTeleported())
                    continue;

                if (player->IsAlive() && IsBossDone(DATA_TRILLIAX) && GetData(DATA_GATE_EVENT) != DONE
                    && GateBox.Contains(player->GetPosition()))
                    SetData(DATA_GATE_EVENT, DONE);

                // Dead bots go the same way as the living: nobody can walk back to them.
                if (!((player->IsAlive() || DCNighthold::IsBot(player)) && WatchPassages(player)))
                    WatchFall(player);
            }
        }

        bool WatchPassages(Player* player)
        {
            for (Passage const& passage : Passages)
            {
                if (!IsBossDone(passage.RequiredBoss))
                    continue;

                if (passage.Area.Contains(player->GetPosition())
                    || (DCNighthold::IsBot(player) && passage.Bots.Contains(player->GetPosition())
                        && !player->IsInCombat() && LeadsTheWay(passage)))
                {
                    DCNighthold::BringTo(player, passage.Goal);
                    return true;
                }
            }

            return false;
        }

        // True if a player who is no bot is at the goal, or if there is none in the raid. Never after the last boss.
        bool LeadsTheWay(Passage const& passage) const
        {
            if (passage.LastBoss < EncounterCount && IsBossDone(passage.LastBoss))
                return false;

            bool isAnybodyHere = false;
            for (auto const& ref : instance->GetPlayers())
            {
                Player const* player = ref.GetSource();
                if (!player || DCNighthold::IsBot(player) || player->IsGameMaster())
                    continue;

                isAnybodyHere = true;
                if (player->IsAlive() && player->IsWithinDist3d(&passage.Goal, PassageGoalRadius))
                    return true;
            }

            return !isAnybodyHere;
        }

        // The dead as well: a body nobody can reach cannot be brought back to life.
        void WatchFall(Player* player)
        {
            for (FallZone const& zone : FallZones)
            {
                if (!zone.Area.Contains(player->GetPosition())
                    || (zone.RequiredBoss < EncounterCount && !IsBossDone(zone.RequiredBoss)))
                    continue;

                if (player->IsAlive() && GetBossState(zone.Boss) == IN_PROGRESS)
                {
                    if (DCNighthold::IsBot(player))
                        player->SetHealth(std::max<uint32>(player->GetHealth() / 2, 1));
                    else
                        Unit::DealDamage(player, player, player->GetHealth(), nullptr, SELF_DAMAGE);
                }

                DCNighthold::BringTo(player, zone.Goal);
                return;
            }
        }

        ObjectGuid _thalyssra;
        ObjectGuid _thalyssraCatacombs;
        ObjectGuid _nightwellDoor;
        GuidVector _citizensAtTheGate;
        GuidVector _alliesOnStairs;
        GuidVector _alliesOnTop;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_the_nighthold_InstanceMapScript(map);
    }
};

void AddSC_dc_instance_the_nighthold()
{
    new instance_the_nighthold();
}
