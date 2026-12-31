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
 * The Emerald Nightmare: instance script.
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/TheEmeraldNightmare/instance_the_emerald_nightmare.cpp),
 * GPL-2.0-or-later like TrinityCore, on which it is built.
 *
 *   instance_the_emerald_nightmare       map 1520
 *
 * DC deltas vs LegionCore:
 *   * The raid is several places on one map, 13,000 yards apart. Legion joins them with AreaTriggers, which 3.3.5 does
 *     not have. Here the script watches the places of the portals (Gates): whoever walks into an open one is set down
 *     at its goal. The four dreams open with Nythendra's death, the way to Cenarius (the Iris) when the first five are
 *     dead, the Rift of Aln when Cenarius is defeated.
 *   * Bots cannot plan a way through a portal. They go along as soon as the leader of the raid has gone ahead; a raid
 *     of bots alone takes the first gate behind which a boss still lives.
 *   * Which two dragons fight beside Ysondre changes every week, and stays the same for a saved raid.
 *   * Whoever falls out of one of the dreams is set down at its beginning.
 *   * The spoils of Cenarius are one object per difficulty. They appear when he is defeated and not again after a
 *     restart of the server.
 */

#include "DBCEnums.h"
#include "GameTime.h"
#include "Group.h"
#include "InstanceMapScript.h"
#include "PlayerMovementMgr.h"
#include "TaskScheduler.h"
#include "emerald_nightmare_dc.h"
#include <unordered_map>

using namespace EmeraldNightmare;
using namespace DCNightmare;

namespace
{
DoorData const doorData[] =
{
    { GO_NYTHENDRA_ON_1,   DATA_NYTHENDRA, DOOR_TYPE_PASSAGE },
    { GO_NYTHENDRA_ON_2,   DATA_NYTHENDRA, DOOR_TYPE_PASSAGE },
    { GO_NEXUS_ROOTS_1,    DATA_NYTHENDRA, DOOR_TYPE_PASSAGE },
    { GO_NEXUS_ROOTS_2,    DATA_NYTHENDRA, DOOR_TYPE_PASSAGE },
    { GO_NEXUS_ROOTS_3,    DATA_NYTHENDRA, DOOR_TYPE_PASSAGE },
    { GO_NYTHENDRA_IN_1,   DATA_NYTHENDRA, DOOR_TYPE_ROOM    },
    { GO_NYTHENDRA_IN_2,   DATA_NYTHENDRA, DOOR_TYPE_ROOM    },
    { GO_ELERETHE_DOOR,    DATA_ELERETHE,  DOOR_TYPE_ROOM    },
    { GO_ILGYNOTH_DOOR_1,  DATA_ILGYNOTH,  DOOR_TYPE_ROOM    },
    { GO_ILGYNOTH_DOOR_2,  DATA_ILGYNOTH,  DOOR_TYPE_ROOM    },
    { GO_ILGYNOTH_DOOR_3,  DATA_ILGYNOTH,  DOOR_TYPE_ROOM    },
    { GO_URSOC_DOOR_1,     DATA_URSOC,     DOOR_TYPE_ROOM    },
    { GO_URSOC_DOOR_2,     DATA_URSOC,     DOOR_TYPE_ROOM    },
    { 0,                   0,              DOOR_TYPE_ROOM    }
};

ObjectData const creatureData[] =
{
    { NPC_NYTHENDRA,         DATA_NYTHENDRA       },
    { NPC_ELERETHE_RENFERAL, DATA_ELERETHE        },
    { NPC_ILGYNOTH,          DATA_ILGYNOTH        },
    { NPC_EYE_OF_ILGYNOTH,   DATA_EYE_OF_ILGYNOTH },
    { NPC_URSOC,             DATA_URSOC           },
    { NPC_YSONDRE,           DATA_DRAGONS         },
    { NPC_CENARIUS,          DATA_CENARIUS        },
    { NPC_XAVIUS,            DATA_XAVIUS          },
    { 0,                     0                    }
};

ObjectData const gameObjectData[] =
{
    { GO_HEART_MEMBRANE,     DATA_HEART_MEMBRANE  },
    { GO_NIGHTMARE_IRIS,     DATA_NIGHTMARE_IRIS  },
    { 0,                     0                    }
};

enum Conditions : uint8
{
    AFTER_NYTHENDRA,
    AFTER_FIRST_FIVE,
    AFTER_CENARIUS,
    ALWAYS
};

// What stands where: a portal to walk into and the place where it leads. Goals: LegionCore's places
// (WorldSafeLocs 5677-5681, 5692 and the teleports of its portals).
struct Gate
{
    Position Place;             // the orientation is that of the portal's picture
    float Radius;
    Position Goal;
    Conditions Condition;
    uint32 Boss;                // whose place lies behind it, or who lies dead behind the raid on the way back
    bool IsWayBack;
    bool NeedsPicture;          // Legion's own portal does not stand there, so one is put there once the gate is open
};

float const GateHeight          = 12.0f;
float const GateFollowRange     = 90.0f;        // so near to a gate a bot goes along

Gate const Gates[] =
{
    // From the nexus of the nightmare into the four dreams.
    {
        { 1824.6f, 1325.0f, 600.5f, 3.10f }, 4.0f,
        { -13148.0f, 12096.9f, -256.34f, 0.288f },
        AFTER_NYTHENDRA, DATA_ILGYNOTH, false, true
    },
    {
        { 1850.9f, 1273.0f, 601.5f, 4.13f }, 4.0f,
        { 11316.6f, 11054.4f, 8.06f, 1.21f },
        AFTER_NYTHENDRA, DATA_ELERETHE, false, true
    },
    {
        { 1956.0f, 1350.2f, 584.0f, 6.10f }, 4.0f,
        { -12372.2f, -12957.0f, 328.91f, 3.96f },
        AFTER_NYTHENDRA, DATA_URSOC, false, true
    },
    {
        { 1910.3f, 1297.4f, 604.9f, 5.41f }, 4.0f,
        { 454.29f, -12743.7f, 28.24f, 5.25f },
        AFTER_NYTHENDRA, DATA_DRAGONS, false, true
    },
    // The Iris in the middle of the nexus, and the rift behind Cenarius.
    {
        { 1875.8f, 1328.6f, 598.7f, 3.14f }, 3.0f,
        { 11199.8f, -12619.2f, 548.72f, 0.134f },
        AFTER_FIRST_FIVE, DATA_CENARIUS, false, false
    },
    {
        { 11352.0f, -12716.0f, 487.0f, 4.71f }, 3.5f,
        { -2990.4f, -5026.2f, 147.71f, 3.94f },
        AFTER_CENARIUS, DATA_XAVIUS, false, true
    },
    // And back.
    {
        { -13149.7f, 12074.3f, -249.8f, 1.11f }, 5.0f,
        { 1831.6f, 1328.8f, 597.47f, 0.025f },
        ALWAYS, DATA_ILGYNOTH, true, false
    },
    {
        { 11326.4f, 11030.4f, 20.6f, 1.64f }, 5.0f,
        { 1852.9f, 1280.65f, 598.47f, 1.037f },
        ALWAYS, DATA_ELERETHE, true, false
    },
    {
        { -12359.1f, -12956.2f, 336.3f, 3.45f }, 5.0f,
        { 1947.98f, 1350.2f, 581.02f, 3.074f },
        ALWAYS, DATA_URSOC, true, false
    },
    {
        { 454.9f, -12729.9f, 35.0f, 4.90f }, 5.0f,
        { 1905.5f, 1303.79f, 601.91f, 2.268f },
        ALWAYS, DATA_DRAGONS, true, false
    },
    {
        { 11180.7f, -12622.4f, 557.9f, 3.39f }, 5.0f,
        { 1871.01f, 1350.11f, 597.95f, 4.871f },
        ALWAYS, DATA_CENARIUS, true, false
    },
    {
        { -2955.0f, -4992.0f, 147.7f, 3.94f }, 3.5f,
        { 11360.0f, -12690.0f, 487.0f, 1.6f },
        ALWAYS, DATA_XAVIUS, true, true
    }
};

// So long the bots stay with a dead boss: for his loot, and to bring their dead back to life.
Seconds const TimeForTheLoot = 25s;

// Every dream hangs in the air. Whoever falls out of one is set down where its way begins.
struct Dream
{
    float MinX, MaxX, MinY, MaxY, MinZ;
    Position Beginning;
};

Dream const Dreams[] =
{
    { 1000.0f, 2700.0f, 500.0f, 2200.0f, 310.0f,            { 1810.12f, 1424.19f, 355.17f, 5.93f } },
    { -13900.0f, -12300.0f, 11200.0f, 13300.0f, -340.0f,    { -13148.0f, 12096.9f, -256.34f, 0.288f } },
    { 10700.0f, 12200.0f, 10100.0f, 12800.0f, -190.0f,      { 11316.6f, 11054.4f, 8.06f, 1.21f } },
    { -13400.0f, -11700.0f, -14200.0f, -12300.0f, 110.0f,   { -12372.2f, -12957.0f, 328.91f, 3.96f } },
    { -500.0f, 1300.0f, -13900.0f, -12200.0f, -60.0f,       { 454.29f, -12743.7f, 28.24f, 5.25f } },
    { 10700.0f, 12200.0f, -13400.0f, -12000.0f, 420.0f,     { 11199.8f, -12619.2f, 548.72f, 0.134f } },
    { -3700.0f, -2400.0f, -5700.0f, -4400.0f, 90.0f,        { -2990.4f, -5026.2f, 147.71f, 3.94f } }
};

Position const ChestPlace = { 11364.2f, -12743.2f, 488.1f, 1.57f };
uint32 const ChestOffset[MAX_RAID_DIFFICULTY] = { 0, 1400000, 1500000, 1600000 };

// Persistent data: which pair of dragons this raid meets, 1 to 3.
uint32 const DATA_INDEX_DRAGONS = 0;
// 1 once the shadows before Xavius are beaten.
uint32 const DATA_INDEX_SHADOWS = 1;
uint32 const PersistentCount    = 2;

// States of the fights that no player may take out of the raid.
uint32 const RaidStates[] =
{
    // Nythendra, Ursoc
    203096, 204463, 204504, 203045, 203646, 197943, 204859, 198006, 198108,
    // Elerethe Renferal
    215449, 215460, 215300, 215307, 210863, 210850, 213124, 215582,
    // Il'gynoth
    215128, 208929, 212886, 210099, 209469, 210984,
    // The Dragons of Nightmare
    203102, 203121, 203124, 203125, 203110, 203770, 205341, 204078, 204040, 204044, 203787, 204731,
    // Cenarius
    210279, 210315, 211471, 211507, 214529, 211939,
    // Xavius; 37749 is the stock charm of the madness
    189960, 206005, 208431, 207409, 37749, 206651, 209158, 205612, 209034, 205771, 210203, 210204, 211802, 224508,
    // What walks the ways between them
    222719, 225263
};
}

class instance_the_emerald_nightmare : public InstanceMapScript
{
public:
    instance_the_emerald_nightmare() : InstanceMapScript(NightmareScriptName, MapEmeraldNightmare) { }

    struct instance_the_emerald_nightmare_InstanceMapScript : public InstanceScript
    {
        instance_the_emerald_nightmare_InstanceMapScript(Map* map) : InstanceScript(map)
        {
            SetHeaders(DataHeader);
            SetBossNumber(EncounterCount);
            SetPersistentDataCount(PersistentCount);
            LoadDoorData(doorData);
            LoadObjectData(creatureData, gameObjectData);

            scheduler.Schedule(1s, [this](TaskContext context)
            {
                WatchPlayers();
                ShowGates();
                context.Repeat(500ms);
            });
        }

        void OnPlayerEnter(Player* player) override
        {
            InstanceScript::OnPlayerEnter(player);

            // After a crash the states of the last fight are still in the character's save.
            RemoveRaidStates(player);
        }

        void OnPlayerLeave(Player* player) override
        {
            InstanceScript::OnPlayerLeave(player);
            RemoveRaidStates(player);
        }

        void OnGameObjectCreate(GameObject* go) override
        {
            InstanceScript::OnGameObjectCreate(go);

            // No door and no portal of the raid answers to a click.
            if (go->GetGoType() == GAMEOBJECT_TYPE_DOOR || go->GetGoType() == GAMEOBJECT_TYPE_GOOBER)
                go->SetGameObjectFlag(GO_FLAG_NOT_SELECTABLE);

            // Nobody grows the Eye again.
            if (go->GetEntry() == GO_HEART_MEMBRANE && GetBossState(DATA_ILGYNOTH) == DONE)
                go->SetGoState(GO_STATE_ACTIVE);
        }

        bool SetBossState(uint32 type, EncounterState state) override
        {
            // The first call for a boss only loads its state.
            bool const isLoading = GetBossState(type) == TO_BE_DECIDED;
            if (!InstanceScript::SetBossState(type, state))
                return false;

            if (state == DONE && !isLoading)
            {
                _victories[type] = GameTime::GetGameTime();
                if (type == DATA_CENARIUS)
                    instance->SummonGameObject(GO_CENARIUS_CHEST + ChestOffset[instance->GetDifficulty()], ChestPlace,
                        0.0f, 0.0f, 0.0f, 0.0f, WEEK);
            }

            return true;
        }

        uint32 GetData(uint32 type) const override
        {
            switch (type)
            {
                case DATA_FIRST_FIVE:
                    return AreFirstFiveDone() ? DONE : NOT_STARTED;
                case DATA_DRAGONS_OF_THE_WEEK:
                {
                    uint32 const saved = GetPersistentData(DATA_INDEX_DRAGONS);
                    return saved ? saved - 1 : GetPairOfThisWeek();
                }
                case DATA_SHADOWS_OF_THE_RIFT:
                    return GetPersistentData(DATA_INDEX_SHADOWS) ? DONE : NOT_STARTED;
                default:
                    return InstanceScript::GetData(type);
            }
        }

        void SetData(uint32 type, uint32 data) override
        {
            // Ysondre's fight begins: from now on this raid keeps its pair.
            if (type == DATA_DRAGONS_OF_THE_WEEK)
                StorePersistentData(DATA_INDEX_DRAGONS, data + 1);
            else if (type == DATA_SHADOWS_OF_THE_RIFT)
                StorePersistentData(DATA_INDEX_SHADOWS, data == DONE ? 1 : 0);
            else
                InstanceScript::SetData(type, data);
        }

        bool CheckRequiredBosses(uint32 bossId, Player const* player) const override
        {
            if (_SkipCheckRequiredBosses(player))
                return true;

            switch (bossId)
            {
                case DATA_NYTHENDRA:
                    return true;
                case DATA_CENARIUS:
                    return AreFirstFiveDone();
                case DATA_XAVIUS:
                    return GetBossState(DATA_CENARIUS) == DONE;
                default:
                    return GetBossState(DATA_NYTHENDRA) == DONE;
            }
        }

    private:
        static void RemoveRaidStates(Player* player)
        {
            LeaveOwnPhase(player);
            for (uint32 spellId : RaidStates)
                RemoveAuraFor(player, spellId);
        }

        static uint32 GetPairOfThisWeek()
        {
            return uint32(GameTime::GetGameTime().count() / WEEK) % 3;
        }

        static void SetDown(Player* player, Position const& goal)
        {
            // Not all on one spot, or the bots stand in each other.
            Position const spot = PointFrom(goal, frand(0.0f, 2.5f), RandomAngle());
            player->NearTeleportTo(spot.GetPositionX(), spot.GetPositionY(), goal.GetPositionZ() + 0.5f,
                goal.GetOrientation());
            player->GetMovementMgr().SetFallInformation(uint32(GameTime::GetGameTime().count()),
                goal.GetPositionZ() + 0.5f);
        }

        bool AreFirstFiveDone() const
        {
            for (uint32 boss = DATA_NYTHENDRA; boss <= DATA_DRAGONS; ++boss)
                if (GetBossState(boss) != DONE)
                    return false;

            return true;
        }

        bool IsOpen(Gate const& gate) const
        {
            // Nobody walks into the way back by mistake while the fight goes on.
            if (gate.Boss < EncounterCount && GetBossState(gate.Boss) == IN_PROGRESS)
                return false;

            switch (gate.Condition)
            {
                case AFTER_NYTHENDRA:
                    return GetBossState(DATA_NYTHENDRA) == DONE;
                case AFTER_FIRST_FIVE:
                    return AreFirstFiveDone();
                case AFTER_CENARIUS:
                    return GetBossState(DATA_CENARIUS) == DONE;
                default:
                    return true;
            }
        }

        static bool IsNear(Position const& place, Position const& pos, float radius, float height)
        {
            return place.GetExactDist2d(pos.GetPositionX(), pos.GetPositionY()) <= radius
                && std::abs(place.GetPositionZ() - pos.GetPositionZ()) <= height;
        }

        // Puts the picture of a portal where a gate is open and Legion's own does not stand.
        void ShowGates()
        {
            for (std::size_t i = 0; i < std::size(Gates); ++i)
            {
                Gate const& gate = Gates[i];
                if (!gate.NeedsPicture || _shownGates.contains(i) || !IsOpen(gate) || !IsAnybodyNear(gate.Place))
                    continue;

                if (instance->SummonGameObject(GO_PORTAL, gate.Place, 0.0f, 0.0f, 0.0f, 0.0f, WEEK))
                    _shownGates.insert(i);
            }
        }

        // The ground of a dream is only there while somebody is in it.
        bool IsAnybodyNear(Position const& place) const
        {
            for (auto const& ref : instance->GetPlayers())
                if (Player const* player = ref.GetSource())
                    if (player->IsWithinDist2d(&place, 150.0f))
                        return true;

            return false;
        }

        void WatchPlayers()
        {
            for (auto const& ref : instance->GetPlayers())
            {
                Player* player = ref.GetSource();
                if (!player || !player->IsInWorld() || player->GetMovementMgr().IsBeingTeleported())
                    continue;

                // Dead bots go the same way as the living: nobody can walk back to them.
                if ((player->IsAlive() || IsBot(player)) && WatchGates(player))
                    continue;

                // The dead as well: a body nobody can reach cannot be brought back to life.
                if (!player->IsGameMaster())
                    WatchFall(player);
            }
        }

        bool WatchGates(Player* player)
        {
            for (Gate const& gate : Gates)
            {
                if (!IsOpen(gate))
                    continue;

                if (IsNear(gate.Place, player->GetPosition(), gate.Radius, GateHeight)
                    || (IsBot(player) && !player->IsInCombat()
                        && IsNear(gate.Place, player->GetPosition(), GateFollowRange, 60.0f)
                        && IsLootingTimeOver() && GoesAlong(player, gate)))
                {
                    SetDown(player, gate.Goal);
                    return true;
                }
            }

            return false;
        }

        bool IsLootingTimeOver() const
        {
            return std::ranges::all_of(_victories, [](auto const& victory)
            {
                return GameTime::GetGameTime() >= victory.second + TimeForTheLoot;
            });
        }

        // A bot goes where the leader of its raid is. If the leader is no player of flesh and blood: where others are,
        // once none of them is left in its own dream. A raid of bots alone goes where a boss still lives.
        bool GoesAlong(Player* bot, Gate const& gate) const
        {
            Dream const* const here = GetDream(bot->GetPosition());
            Dream const* const goal = GetDream(gate.Goal);
            Group const* group = bot->GetGroup();
            bool isAnybodyInRaid = false;
            bool isAnybodyHere = false;
            bool isAnybodyThere = false;
            for (auto const& ref : instance->GetPlayers())
            {
                Player const* player = ref.GetSource();
                if (!player || IsBot(player) || player->IsGameMaster())
                    continue;

                Dream const* const dream = GetDream(player->GetPosition());
                if (group && group->IsLeader(player->GetGUID()))
                    return dream == goal && dream != here;

                isAnybodyInRaid = true;
                isAnybodyHere |= dream == here;
                isAnybodyThere |= dream == goal;
            }

            if (isAnybodyInRaid)
                return isAnybodyThere && !isAnybodyHere;

            return (GetBossState(gate.Boss) == DONE) == gate.IsWayBack;
        }

        static Dream const* GetDream(Position const& pos)
        {
            for (Dream const& dream : Dreams)
                if (pos.GetPositionX() >= dream.MinX && pos.GetPositionX() <= dream.MaxX
                    && pos.GetPositionY() >= dream.MinY && pos.GetPositionY() <= dream.MaxY)
                    return &dream;

            return nullptr;
        }

        static void WatchFall(Player* player)
        {
            if (Dream const* dream = GetDream(player->GetPosition()))
                if (player->GetPositionZ() < dream->MinZ)
                    SetDown(player, dream->Beginning);
        }

        std::unordered_map<uint32, Seconds> _victories;
        std::set<std::size_t> _shownGates;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_the_emerald_nightmare_InstanceMapScript(map);
    }
};

void AddSC_dc_instance_the_emerald_nightmare()
{
    new instance_the_emerald_nightmare();
}
