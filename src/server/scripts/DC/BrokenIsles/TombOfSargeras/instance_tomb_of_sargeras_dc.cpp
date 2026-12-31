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
 * Tomb of Sargeras: instance script.
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/TombOfSargeras/instance_tomb_of_sargeras.cpp and
 * tomb_of_sargeras.cpp), GPL-2.0-or-later like TrinityCore, on which it is built.
 *
 *   instance_tomb_of_sargeras_dc       map 1676
 *
 * DC deltas vs LegionCore:
 *   * Goroth comes first, then the five bosses of the three wings in any order, then the Maiden, the Avatar and
 *     Kil'jaeden. LegionCore only shut the altar; here no fight out of this order begins.
 *   * The lift under the Maiden's room is gone: bots cannot use one. Whoever steps into the shaft after her death is
 *     set down at its foot, and the foot of the shaft brings back up.
 *   * Whoever falls where Legion kills is set back on solid ground. A player who falls during a fight dies as in
 *     Legion, a bot does not: it is mostly pushed off.
 *   * The storm behind the Avatar takes players to Kil'jaeden's ship.
 *   * Whoever comes in after the first victories is set down further in, but only at the way in, so that a login or a
 *     summon never moves anyone. Legion had graveyards inside for that.
 *   * Khadgar and the others wait in front of Goroth's hall and stand before the altar once he is dead. Their battle
 *     with the invaders, which only shows until the raid arrives, is left out.
 *   * Kil'jaeden's chest comes with his death and stands on the deck; Legion flew the raid to a chest in Azsuna.
 *   * A player who leaves loses every state of the fights that must not go along (RaidStates).
 */

#include "GameTime.h"
#include "InstanceMapScript.h"
#include "ObjectAccessor.h"
#include "PlayerMovementMgr.h"
#include "TaskScheduler.h"
#include "tomb_of_sargeras_dc.h"
#include <unordered_map>

using namespace TombOfSargeras;
using namespace DCLegionToS;

namespace
{
uint32 const MapTombOfSargeras = 1676;

DoorData const doorData[] =
{
    { GO_GOROTH_FIRE_SOUTH,  DATA_GOROTH,              DOOR_TYPE_ROOM    },
    { GO_GOROTH_FIRE_WEST,   DATA_GOROTH,              DOOR_TYPE_ROOM    },
    { GO_GOROTH_FIRE_EAST,   DATA_GOROTH,              DOOR_TYPE_ROOM    },
    { GO_GOROTH_SOUTH,       DATA_GOROTH,              DOOR_TYPE_PASSAGE },
    { GO_GOROTH_STAIRS,      DATA_GOROTH,              DOOR_TYPE_PASSAGE },
    { GO_DOOR_TO_SISTERS,    DATA_GOROTH,              DOOR_TYPE_PASSAGE },
    { GO_DOOR_TO_HOST,       DATA_GOROTH,              DOOR_TYPE_PASSAGE },
    { GO_INQUISITION_DOOR,   DATA_DEMONIC_INQUISITION, DOOR_TYPE_ROOM    },
    { GO_HARJATAN_DOOR,      DATA_HARJATAN,            DOOR_TYPE_ROOM    },
    { GO_MISTRESS_DOOR,      DATA_HARJATAN,            DOOR_TYPE_PASSAGE },
    { GO_SISTERS_DOOR,       DATA_SISTERS_OF_THE_MOON, DOOR_TYPE_ROOM    },
    { GO_SASSZINE_DOOR,      DATA_MISTRESS_SASSZINE,   DOOR_TYPE_ROOM    },
    { GO_HOST_DOOR_1,        DATA_DESOLATE_HOST,       DOOR_TYPE_ROOM    },
    { GO_HOST_DOOR_2,        DATA_DESOLATE_HOST,       DOOR_TYPE_ROOM    },
    { GO_MAIDEN_DOOR,        DATA_MAIDEN_OF_VIGILANCE, DOOR_TYPE_ROOM    },
    { GO_AVATAR_DOOR,        DATA_FALLEN_AVATAR,       DOOR_TYPE_ROOM    },
    { GO_AVATAR_STORM,       DATA_FALLEN_AVATAR,       DOOR_TYPE_PASSAGE },
    { 0,                     0,                        DOOR_TYPE_ROOM    }
};

ObjectData const creatureData[] =
{
    { NPC_GOROTH,              DATA_GOROTH              },
    { NPC_ATRIGAN,             DATA_ATRIGAN             },
    { NPC_BELAC,               DATA_BELAC               },
    { NPC_HARJATAN,            DATA_HARJATAN            },
    { NPC_KASPARIAN,           DATA_KASPARIAN           },
    { NPC_LUNASPYRE,           DATA_LUNASPYRE           },
    { NPC_YATHAE,              DATA_YATHAE              },
    { NPC_SASSZINE,            DATA_MISTRESS_SASSZINE   },
    { NPC_SASSZINE_BALCONY,    DATA_SASSZINE_BALCONY    },
    { NPC_SWIRLING_SOULS,      DATA_DESOLATE_HOST       },
    { NPC_ENGINE_OF_SOULS,     DATA_ENGINE_OF_SOULS     },
    { NPC_SOUL_QUEEN_DEJAHNA,  DATA_SOUL_QUEEN_DEJAHNA  },
    { NPC_DESOLATE_HOST,       DATA_HOST_BODY           },
    { NPC_MAIDEN_OF_VIGILANCE, DATA_MAIDEN_OF_VIGILANCE },
    { NPC_FALLEN_AVATAR,       DATA_FALLEN_AVATAR       },
    { NPC_KILJAEDEN,           DATA_KILJAEDEN           },
    { 0,                       0                        }
};

ObjectData const gameObjectData[] =
{
    { GO_ALTAR,                DATA_ALTAR               },
    { 0,                       0                        }
};

// Where a raid is set down that comes back: the way in, then behind the victories (WorldSafeLocs 5889, 6015, 6016, 6020
// and 6017). The wings start in Goroth's hall.
enum Entrances : uint8
{
    ENTRANCE_WAY_IN,
    ENTRANCE_GOROTH,
    ENTRANCE_MAIDEN,
    ENTRANCE_AVATAR,
    ENTRANCE_KILJAEDEN,
    ENTRANCE_COUNT
};

Position const EntrancePlaces[ENTRANCE_COUNT] =
{
    { 5859.02f, -795.79f, 2953.09f, 6.25f },
    { 6100.68f, -795.80f, 2971.72f, 0.00f },
    { 6265.35f, -795.89f, 2894.26f, 0.00f },
    { 6378.93f, -795.06f, 1650.39f, 0.00f },
    { 4495.58f, -1097.95f, 5335.97f, 4.76f }
};
float const EntranceRadius = 30.0f;

struct Box
{
    float MinX, MaxX, MinY, MaxY, MinZ, MaxZ;

    [[nodiscard]] bool Contains(Position const& pos) const
    {
        return pos.GetPositionX() >= MinX && pos.GetPositionX() <= MaxX && pos.GetPositionY() >= MinY
            && pos.GetPositionY() <= MaxY && pos.GetPositionZ() >= MinZ && pos.GetPositionZ() <= MaxZ;
    }
};

uint32 const NoBoss = MAX_ENCOUNTER;

// Who falls into the box is set back on the goal; in the fight of the boss a player dies there.
struct FallZone
{
    Box Area;
    Position Goal;
    uint32 Boss;
    bool OnlyBeforeVictory;
};

FallZone const FallZones[] =
{
    // The pit under the bridge and the walls of the Desolate Host's hall.
    { { 6330.0f, 6550.0f, -1200.0f, -980.0f, 2700.0f, 2868.0f }, { 6402.37f, -1064.89f, 2882.0f, 5.6f },
        DATA_DESOLATE_HOST, false },
    // The shaft in the Maiden's room, as long as she lives.
    { { 6320.0f, 6377.0f, -825.0f, -768.0f, 1500.0f, 2872.0f }, { 6314.0f, -796.00f, 2888.5f, 0.0f },
        DATA_MAIDEN_OF_VIGILANCE, true },
    // The sky under Kil'jaeden's ship: the arena, then the landing with the bridges.
    { { 4300.0f, 4700.0f, -1700.0f, -1410.0f, 5000.0f, 5360.0f }, { 4500.18f, -1484.60f, 5386.2f, 4.71f },
        DATA_KILJAEDEN, false },
    { { 4300.0f, 4700.0f, -1410.0f, -950.0f, 5000.0f, 5315.0f }, { 4499.94f, -1097.95f, 5336.5f, 4.71f },
        NoBoss, false }
};

// The way on where nobody can walk. Bots standing anywhere in their box go along once somebody leads the way.
struct Passage
{
    uint32 Boss;                // open once he is dead
    Box Area;
    Position Goal;
    Box Bots;
};
float const PassageGoalRadius = 60.0f;

// So long the bots stay in the hall of a dead boss: for his loot, and to bring their dead back to life.
Seconds const TimeForTheLoot = 25s;

Passage const Passages[] =
{
    // The Maiden's shaft: down to the chamber of the Avatar, and up again from its foot.
    { DATA_MAIDEN_OF_VIGILANCE, { 6327.0f, 6369.0f, -817.0f, -775.0f, 1700.0f, 2884.0f },
        { 6378.93f, -795.06f, 1650.8f, 0.0f },
        { 6290.0f, 6410.0f, -860.0f, -735.0f, 2870.0f, 2910.0f } },
    { DATA_MAIDEN_OF_VIGILANCE, { 6342.0f, 6354.0f, -802.0f, -789.0f, 1640.0f, 1665.0f },
        { 6310.0f, -795.90f, 2888.5f, 3.14f },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } },
    // The storm behind the Avatar: to Kil'jaeden's ship.
    { DATA_FALLEN_AVATAR,       { 6680.0f, 6705.0f, -815.0f, -790.0f, 1500.0f, 1535.0f },
        { 4499.94f, -1097.95f, 5336.5f, 4.71f },
        { 6530.0f, 6720.0f, -880.0f, -710.0f, 1490.0f, 1560.0f } }
};

struct Hero
{
    uint32 Entry;
    Position Before;            // in front of Goroth's hall
    Position After;             // before the altar
};

Hero const Heroes[] =
{
    { NPC_KHADGAR, { 5986.41f, -795.82f, 2978.13f, 6.27f }, { 6203.99f, -794.06f, 2974.48f, 6.14f } },
    { NPC_VELEN,   { 5978.72f, -801.12f, 2978.13f, 0.19f }, { 6205.51f, -803.56f, 2974.48f, 0.45f } },
    { NPC_ILLIDAN, { 5993.80f, -789.94f, 2976.68f, 5.80f }, { 6197.29f, -789.05f, 2974.59f, 6.21f } },
    { NPC_MAIEV,   { 5990.00f, -801.53f, 2977.88f, 0.34f }, { 6197.14f, -799.56f, 2974.59f, 0.14f } },
    { NPC_DURGAN,  { 5980.71f, -790.56f, 2978.13f, 6.06f }, { 6195.20f, -792.40f, 2974.10f, 6.20f } }
};
Position const AegwynnPlace     = { 6209.66f, -795.69f, 2974.36f, 3.18f };
Position const SentryPlace      = { 6088.50f, -1027.06f, 2896.43f, 4.23f };
Position const ArcherRing       = { 6088.19f, -1030.07f, 2896.31f, 0.0f };

// Kil'jaeden's chest, on the deck before the bridges; there is one for each difficulty.
Position const ChestPlace       = { 4500.39f, -1490.00f, 5385.65f, 1.57f };
uint32 const ChestOffset[MAX_RAID_DIFFICULTY] = { 0, 1400000, 1500000, 1600000 };

// Creatures that only show themselves once a boss is dead: the relics of the Pillars.
struct Relic
{
    uint32 Entry;
    uint32 Boss;
};

Relic const Relics[] =
{
    { NPC_HAMMER_1,    DATA_DEMONIC_INQUISITION },
    { NPC_HAMMER_2,    DATA_DEMONIC_INQUISITION },
    { NPC_TEARS_1,     DATA_DESOLATE_HOST       },
    { NPC_TEARS_2,     DATA_DESOLATE_HOST       },
    { NPC_TIDESTONE_1, DATA_MISTRESS_SASSZINE   },
    { NPC_TIDESTONE_2, DATA_MISTRESS_SASSZINE   }
};

// States of the fights that no player may take out of the raid.
uint32 const RaidStates[] =
{
    // Goroth
    231363, 234264, 230345, 232249, 233272, 236329, 233062,
    // Demonic Inquisition
    233104, 233430, 233983, 233431,
    // Harjatan
    231770, 231998, 231729, 234016,
    // Sisters of the Moon
    234664, 234668, 234995, 234996, 236550, 237561, 236519, 236712, 239264, 233263, 236305, 236596,
    // Mistress Sassz'ine
    230201, 230139, 232754, 234332, 232732, 230920, 234621, 232913,
    // The Desolate Host
    235732, 240851, 238018, 236011, 235924, 238442, 236459, 236131, 236515, 236361, 238459, 236241,
    // Maiden of Vigilance
    235213, 235240, 235117, 248812, 235534, 235538, 238028, 238408,
    // Fallen Avatar
    236494, 234059, 237666, 239739, 242017, 239212, 240262,
    // Kil'jaeden
    245509, 234310, 240916, 240908, 238505, 236710, 236378, 236555, 241721, 239216, 239155
};
}

class instance_tomb_of_sargeras_dc : public InstanceMapScript
{
public:
    instance_tomb_of_sargeras_dc() : InstanceMapScript(ToSScriptName, MapTombOfSargeras) { }

    struct instance_tomb_of_sargeras_dc_InstanceMapScript : public InstanceScript
    {
        instance_tomb_of_sargeras_dc_InstanceMapScript(Map* map) : InstanceScript(map)
        {
            SetHeaders(ToSDataHeader);
            SetBossNumber(MAX_ENCOUNTER);
            LoadDoorData(doorData);
            LoadObjectData(creatureData, gameObjectData);

            scheduler.Schedule(1s, [this](TaskContext context)
            {
                WatchPlayers();
                context.Repeat(1s);
            });
        }

        void OnPlayerEnter(Player* player) override
        {
            InstanceScript::OnPlayerEnter(player);

            // After a crash the states of the last fight are still in the character's save.
            RemoveRaidStates(player);

            if (player->IsGameMaster() || !player->IsWithinDist3d(&EntrancePlaces[ENTRANCE_WAY_IN], EntranceRadius))
                return;

            uint8 const entrance = GetEntrance();
            if (entrance == ENTRANCE_WAY_IN)
                return;

            // The player is not in the map's lists yet, so the step in waits for the next update.
            ObjectGuid const guid = player->GetGUID();
            scheduler.Schedule(1s, [this, guid, entrance](TaskContext const& /*context*/)
            {
                if (Player* entered = ObjectAccessor::GetPlayer(instance, guid))
                    if (entered->IsWithinDist3d(&EntrancePlaces[ENTRANCE_WAY_IN], EntranceRadius))
                        SetDown(entered, EntrancePlaces[entrance]);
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

            for (Relic const& relic : Relics)
                if (relic.Entry == creature->GetEntry())
                {
                    _relics.push_back(creature->GetGUID());
                    SetShown(creature, IsBossDone(relic.Boss));
                }

            for (Hero const& hero : Heroes)
                if (hero.Entry == creature->GetEntry())
                {
                    _heroes.push_back(creature->GetGUID());
                    // The creature is not on the map yet.
                    scheduler.Schedule(1s, [this](TaskContext const& /*context*/)
                    {
                        PlaceHeroes(false);
                    });
                }

            switch (creature->GetEntry())
            {
                case NPC_AEGWYNN:
                    _aegwynn = creature->GetGUID();
                    SetShown(creature, IsBossDone(DATA_GOROTH));
                    break;
                case NPC_ATRIGAN_INTRO:
                    _atriganIntro = creature->GetGUID();
                    SetShown(creature, !IsBossDone(DATA_GOROTH));
                    break;
                case NPC_KILJAEDEN_AVATAR:
                    _kiljaedenAtAvatar = creature->GetGUID();
                    SetShown(creature, !IsBossDone(DATA_FALLEN_AVATAR));
                    break;
                case NPC_LUNAR_ARCHER:
                    if (creature->IsWithinDist3d(&ArcherRing, 10.0f))
                        _archers.push_back(creature->GetGUID());
                    break;
                default:
                    break;
            }
        }

        void OnGameObjectCreate(GameObject* go) override
        {
            InstanceScript::OnGameObjectCreate(go);

            // No door of the raid answers to a click.
            if (go->GetGoType() == GAMEOBJECT_TYPE_DOOR || go->GetGoType() == GAMEOBJECT_TYPE_GOOBER)
                go->SetGameObjectFlag(GO_FLAG_NOT_SELECTABLE);

            // The object is not in the map's store yet, so it is handed over instead of looked up.
            switch (go->GetEntry())
            {
                case GO_ALTAR:
                    HandleGameObject(ObjectGuid::Empty, AreWingsDone(), go);
                    break;
                case GO_HAMMER_PLUG:
                    HandlePlug(go, DATA_DEMONIC_INQUISITION);
                    break;
                case GO_TIDESTONE_PLUG:
                    HandlePlug(go, DATA_MISTRESS_SASSZINE);
                    break;
                case GO_TEARS_PLUG:
                    HandlePlug(go, DATA_DESOLATE_HOST);
                    break;
                case GO_KILJAEDEN_BRIDGE_1:
                case GO_KILJAEDEN_BRIDGE_2:
                    _bridges.push_back(go->GetGUID());
                    break;
                default:
                    break;
            }
        }

        void OnUnitDeath(Unit* unit) override
        {
            InstanceScript::OnUnitDeath(unit);

            if (unit->GetEntry() != NPC_LUNAR_ARCHER || !std::erase(_archers, unit->GetGUID()) || !_archers.empty())
                return;

            instance->SummonCreature(NPC_GUARDIAN_SENTRY, SentryPlace);
        }

        bool SetBossState(uint32 type, EncounterState state) override
        {
            // The first call for a boss only loads its state.
            bool const isLoading = GetBossState(type) == TO_BE_DECIDED;
            if (!InstanceScript::SetBossState(type, state))
                return false;

            if (type == DATA_KILJAEDEN)
                for (ObjectGuid const& guid : _bridges)
                    if (GameObject* bridge = instance->GetGameObject(guid))
                        bridge->SetPhaseMask(state == IN_PROGRESS ? HiddenPhase : uint32(PHASEMASK_NORMAL), true);

            if (state != DONE)
                return true;

            _victories[type] = GameTime::GetGameTime();
            for (ObjectGuid const& guid : _relics)
                if (Creature* relic = instance->GetCreature(guid))
                    for (Relic const& row : Relics)
                        if (row.Entry == relic->GetEntry() && row.Boss == type)
                            SetShown(relic, true);

            if (type <= DATA_DESOLATE_HOST && AreWingsDone())
                if (GameObject* altar = FindObject(this, DATA_ALTAR))
                    HandleGameObject(ObjectGuid::Empty, true, altar);

            switch (type)
            {
                case DATA_GOROTH:
                    if (Creature* atrigan = instance->GetCreature(_atriganIntro))
                        SetShown(atrigan, false);
                    if (Creature* aegwynn = instance->GetCreature(_aegwynn))
                        SetShown(aegwynn, true);
                    PlaceHeroes(true);
                    break;
                case DATA_FALLEN_AVATAR:
                    if (Creature* kiljaeden = instance->GetCreature(_kiljaedenAtAvatar))
                        SetShown(kiljaeden, false);
                    break;
                case DATA_KILJAEDEN:
                    if (!isLoading)
                        instance->SummonGameObject(GO_KILJAEDEN_CHEST + ChestOffset[instance->GetDifficulty()],
                            ChestPlace, 0.0f, 0.0f, 0.0f, 0.0f, WEEK);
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
                case DATA_GOROTH:
                    return true;
                case DATA_MAIDEN_OF_VIGILANCE:
                    return AreWingsDone();
                case DATA_FALLEN_AVATAR:
                case DATA_KILJAEDEN:
                    return GetBossState(bossId - 1) == DONE;
                default:
                    return GetBossState(DATA_GOROTH) == DONE;
            }
        }

    private:
        static void RemoveRaidStates(Player* player)
        {
            LeaveOwnPhase(player);
            for (uint32 spellId : RaidStates)
                RemoveAuraFor(player, spellId);
        }

        static void SetDown(Player* player, Position const& goal)
        {
            // Not all on one spot, or the bots stand in each other.
            float const angle = frand(0.0f, 2.0f * float(M_PI));
            Position const spot = PointFrom(goal, frand(0.0f, 2.5f), angle);
            player->NearTeleportTo(spot.GetPositionX(), spot.GetPositionY(), goal.GetPositionZ() + 0.5f,
                goal.GetOrientation());
            player->GetMovementMgr().SetFallInformation(uint32(GameTime::GetGameTime().count()),
                goal.GetPositionZ() + 0.5f);
        }

        // The Hammer, the Tears and the Tidestone lock their pillars; the lids open with the death of the keeper.
        void HandlePlug(GameObject* go, uint32 boss) const
        {
            go->SetGoState(IsBossDone(boss) ? GO_STATE_ACTIVE : GO_STATE_READY);
        }

        bool AreWingsDone() const
        {
            for (uint32 boss = DATA_GOROTH; boss <= DATA_DESOLATE_HOST; ++boss)
                if (GetBossState(boss) != DONE)
                    return false;

            return true;
        }

        uint8 GetEntrance() const
        {
            if (GetBossState(DATA_FALLEN_AVATAR) == DONE)
                return ENTRANCE_KILJAEDEN;
            if (GetBossState(DATA_MAIDEN_OF_VIGILANCE) == DONE)
                return ENTRANCE_AVATAR;
            if (AreWingsDone())
                return ENTRANCE_MAIDEN;

            return GetBossState(DATA_GOROTH) == DONE ? ENTRANCE_GOROTH : ENTRANCE_WAY_IN;
        }

        void PlaceHeroes(bool speak)
        {
            bool const isDone = IsBossDone(DATA_GOROTH);
            for (ObjectGuid const& guid : _heroes)
                if (Creature* creature = instance->GetCreature(guid))
                    for (Hero const& hero : Heroes)
                        if (hero.Entry == creature->GetEntry())
                        {
                            Position const& place = isDone ? hero.After : hero.Before;
                            creature->SetHomePosition(place);
                            SetAt(creature, place);
                        }

            if (Creature* aegwynn = instance->GetCreature(_aegwynn))
            {
                aegwynn->SetHomePosition(AegwynnPlace);
                SetAt(aegwynn, AegwynnPlace);
                if (speak)
                    Say(aegwynn, 0);
            }
        }

        void WatchPlayers()
        {
            for (auto const& ref : instance->GetPlayers())
            {
                Player* player = ref.GetSource();
                if (!player || !player->IsInWorld() || player->IsGameMaster() ||
                    player->GetMovementMgr().IsBeingTeleported())
                    continue;

                // Dead bots go the same way as the living: nobody can walk back to them.
                if ((player->IsAlive() || IsBot(player)) && WatchPassages(player))
                    continue;

                // The dead as well: a body nobody can reach cannot be brought back to life.
                WatchFall(player);
            }
        }

        bool WatchPassages(Player* player)
        {
            for (Passage const& passage : Passages)
            {
                if (!IsBossDone(passage.Boss))
                    continue;

                if (passage.Area.Contains(player->GetPosition())
                    || (IsBot(player) && passage.Bots.Contains(player->GetPosition()) && !player->IsInCombat()
                        && GameTime::GetGameTime() >= _victories[passage.Boss] + TimeForTheLoot
                        && LeadsTheWay(passage.Goal)))
                {
                    SetDown(player, passage.Goal);
                    return true;
                }
            }

            return false;
        }

        // True if a player who is no bot is at the goal, or if there is none in the raid.
        bool LeadsTheWay(Position const& goal) const
        {
            bool isAnybodyHere = false;
            for (auto const& ref : instance->GetPlayers())
            {
                Player const* player = ref.GetSource();
                if (!player || IsBot(player) || player->IsGameMaster())
                    continue;

                isAnybodyHere = true;
                if (player->IsAlive() && player->IsWithinDist3d(&goal, PassageGoalRadius))
                    return true;
            }

            return !isAnybodyHere;
        }

        void WatchFall(Player* player)
        {
            for (FallZone const& zone : FallZones)
            {
                if (!zone.Area.Contains(player->GetPosition())
                    || (zone.OnlyBeforeVictory && IsBossDone(zone.Boss)))
                    continue;

                bool const isFightOn = zone.Boss != NoBoss && GetBossState(zone.Boss) == IN_PROGRESS;
                if (isFightOn && player->IsAlive() && !IsBot(player))
                {
                    // The Maiden's shaft throws everybody out again and takes an unstable soul's burst.
                    Creature* maiden = zone.Boss == DATA_MAIDEN_OF_VIGILANCE ? FindCreature(this, zone.Boss) : nullptr;
                    if (maiden)
                        maiden->AI()->SetGUID(player->GetGUID(), DATA_FELL_INTO_SHAFT);
                    else
                        player->KillSelf();
                }

                SetDown(player, zone.Goal);
                return;
            }
        }

        ObjectGuid _aegwynn;
        ObjectGuid _atriganIntro;
        ObjectGuid _kiljaedenAtAvatar;
        GuidVector _heroes;
        GuidVector _relics;
        GuidVector _archers;
        GuidVector _bridges;
        std::unordered_map<uint32, Seconds> _victories;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_tomb_of_sargeras_dc_InstanceMapScript(map);
    }
};

void AddSC_instance_tomb_of_sargeras_dc()
{
    new instance_tomb_of_sargeras_dc();
}
