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
 * Vault of the Wardens (map 1493): the instance.
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/VaultoftheWardens/instance_vault_of_the_wardens.cpp).
 * LegionCore is GPL-2.0-or-later.
 *
 * DC deltas vs LegionCore:
 *   * The two lifts run all the time. Bots do not wait at a lift: they are set down on the floor where the people of
 *     their group are. A group of bots alone goes on when one floor is done and a bot stands at the shaft.
 *     The others follow it from wherever they stand: they keep some distance to their leader.
 *   * Whoever falls off Ash'golm's or Glazer's platform is set back on it (the live game has a wind and a net there).
 *   * Bots that are outside when a platform's bridge is drawn in or a door shuts are taken in.
 *   * The three pairs of pictures over Tirathon's pool take turns until he jumps down.
 *   * Which boss is dead decides where the dead come back. That part is not here: dc_checkpoint_release.cpp does it
 *     for every map in DC.CheckpointRelease.Maps.
 */

#include "AreaBoundary.h"
#include "InstanceMapScript.h"
#include "PlayerMovementMgr.h"
#include "vault_of_the_wardens_dc.h"
#include <array>
#include <map>

namespace VaultOfTheWardens
{
DoorData const doorData[] =
{
    { GO_TIRATHON_ENTRANCE,      DATA_TIRATHON,       DOOR_TYPE_ROOM       },
    { GO_TIRATHON_EXIT_1,        DATA_TIRATHON,       DOOR_TYPE_PASSAGE    },
    { GO_TIRATHON_EXIT_2,        DATA_TIRATHON,       DOOR_TYPE_PASSAGE    },
    { GO_TIRATHON_FIREWALL_1,    DATA_TIRATHON,       DOOR_TYPE_PASSAGE    },
    { GO_TIRATHON_FIREWALL_2,    DATA_TIRATHON,       DOOR_TYPE_PASSAGE    },
    { GO_TORMENTORUM_NORTH_DOOR, DATA_TORMENTORUM,    DOOR_TYPE_PASSAGE    },
    { GO_ASHGOLM_ICICLES,        DATA_ASHGOLM,        DOOR_TYPE_ROOM       },
    { GO_ASHGOLM_BRIDGE,         DATA_ASHGOLM,        DOOR_TYPE_SPAWN_HOLE },
    { GO_GLAZER_BRIDGE,          DATA_GLAZER,         DOOR_TYPE_SPAWN_HOLE },
    { GO_CORDANA_DOOR,           DATA_CORDANA_SPIRIT, DOOR_TYPE_PASSAGE    },
    { 0,                         0,                   DOOR_TYPE_ROOM       }
};

ObjectData const creatureData[] =
{
    { NPC_TIRATHON,       DATA_TIRATHON    },
    { NPC_TORMENTORUM,    DATA_TORMENTORUM },
    { NPC_ASHGOLM,        DATA_ASHGOLM     },
    { NPC_GLAZER,         DATA_GLAZER      },
    { NPC_CORDANA,        DATA_CORDANA     },
    { NPC_DRELANIM,       DATA_DRELANIM    },
    { 0,                  0                }
};

ObjectData const gameObjectData[] =
{
    { GO_ASHGOLM_ICICLES,  DATA_ASHGOLM_ICICLES },
    { GO_CAGE_FIRST,       DATA_CAGE_FIRST      },
    { GO_CAGE_FIRST + 1,   DATA_CAGE_FIRST + 1  },
    { GO_CAGE_FIRST + 2,   DATA_CAGE_FIRST + 2  },
    { GO_CAGE_FIRST + 3,   DATA_CAGE_FIRST + 3  },
    { GO_CAGE_FIRST + 4,   DATA_CAGE_FIRST + 4  },
    { GO_CAGE_FIRST + 5,   DATA_CAGE_FIRST + 5  },
    { GO_CAGE_FIRST + 6,   DATA_CAGE_FIRST + 6  },
    { GO_CAGE_FIRST + 7,   DATA_CAGE_FIRST + 7  },
    { GO_CAGE_FIRST + 8,   DATA_CAGE_FIRST + 8  },
    { GO_CAGE_FIRST + 9,   DATA_CAGE_FIRST + 9  },
    { GO_CAGE_FIRST + 10,  DATA_CAGE_FIRST + 10 },
    { GO_CAGE_FIRST + 11,  DATA_CAGE_FIRST + 11 },
    { 0,                   0                    }
};

BossBoundaryData const boundaries =
{
    { DATA_TIRATHON,    new CircleBoundary(TirathonCenter,    95.0) },
    { DATA_TORMENTORUM, new CircleBoundary(TormentorumCenter, 75.0) },
    { DATA_ASHGOLM,     new CircleBoundary(AshgolmCenter,     40.0) },
    { DATA_GLAZER,      new CircleBoundary(GlazerCenter,      48.0) },
    { DATA_CORDANA,     new CircleBoundary(CordanaCenter,     48.0) }
};

// Where a bot is set down that would stay outside: just behind the way in.
struct Room
{
    uint32 boss;
    Position center;
    float radius;
    Position inside;
};

Room const rooms[] =
{
    { DATA_TIRATHON,    TirathonCenter,    85.0f, { 4245.0f,  -447.0f,   262.4f, 0.0f  } },
    { DATA_TORMENTORUM, TormentorumCenter, 70.0f, { 4450.65f, -440.0f,   119.4f, 1.57f } },
    { DATA_ASHGOLM,     AshgolmCenter,     28.0f, { 4255.0f,  -451.3f,   106.0f, 3.14f } },
    { DATA_GLAZER,      GlazerCenter,      38.0f, { 4451.0f,  -650.0f,   117.3f, 4.71f } },
    { DATA_CORDANA,     CordanaCenter,     42.0f, { 4075.0f,  -297.4f,  -281.3f, 3.14f } }
};

// The three floors. Between them there are only the lifts.
enum Floors : uint8
{
    FLOOR_ENTRANCE,
    FLOOR_MIDDLE,
    FLOOR_LOWEST,
    FLOOR_NONE                                      // in a shaft or a pit
};

struct Lift
{
    Position shaft;
    float shaftLow;                                 // between these two heights a bot is falling
    float shaftHigh;
    Position top;
    Position bottom;
};

// The first goes from the entrance floor to the middle, the second from there to the lowest.
Lift const lifts[] =
{
    {
        { 4450.8f, -451.2f, 0.0f }, 124.0f, 249.0f,
        { 4425.0f, -451.2f, 256.5f, 3.14f }, { 4450.65f, -475.0f, 120.2f, 1.57f }
    },
    {
        { 4451.0f, -321.5f, 0.0f }, -232.0f, 118.0f,
        { 4450.8f, -350.0f, 126.1f, 4.71f }, { 4465.0f, -330.0f, -240.8f, 2.8f }
    }
};

float const ShaftRadius = 13.0f;
uint8 const WaitForPeople = 4;                      // seconds
uint8 const WaitAlone = 6;

// Below these two platforms there is nothing.
struct Pit
{
    Position center;
    float radius;
    float below;
    Position back;
};

Pit const pits[] =
{
    { AshgolmCenter, 90.0f, 96.0f,  { 4255.0f, -451.3f, 106.0f, 3.14f } },
    { GlazerCenter,  95.0f, 108.0f, { 4451.0f, -650.0f, 117.3f, 4.71f } }
};

uint32 const poolImages[] =
{
    NPC_IMAGE_DRELANIM, NPC_IMAGE_TIRATHON, NPC_IMAGE_MALACE, NPC_IMAGE_MINDSLAYER, NPC_IMAGE_MARIN, NPC_IMAGE_OZRUK
};

Position const DoorSpirit = { 4235.0f, -298.0f, -281.0f, 0.0f };

// Before Cordana's platform the light goes out: a new one has to be found in the fight.
float const DarkLowX = 4093.6f;
float const DarkHighX = 4168.7f;

Floors FloorOf(Player const* player)
{
    float const z = player->GetPositionZ();
    return z > 200.0f ? FLOOR_ENTRANCE : z > 60.0f ? FLOOR_MIDDLE : z < -200.0f ? FLOOR_LOWEST : FLOOR_NONE;
}
}

using namespace VaultOfTheWardens;

class instance_vault_of_the_wardens : public InstanceMapScript
{
public:
    instance_vault_of_the_wardens() : InstanceMapScript(VOTWScriptName, MapVaultOfTheWardens) { }

    struct instance_vault_of_the_wardens_InstanceMapScript : public InstanceScript
    {
        instance_vault_of_the_wardens_InstanceMapScript(Map* map) : InstanceScript(map)
        {
            SetHeaders(DataHeader);
            SetBossNumber(EncounterCount);
            LoadBossBoundaries(boundaries);
            LoadDoorData(doorData);
            LoadObjectData(creatureData, gameObjectData);

            scheduler.Schedule(1s, [this](TaskContext context)
            {
                // The spirit is no boss: while its state is "to be decided", its death would open no door.
                if (!context.GetRepeatCounter() && GetBossState(DATA_CORDANA_SPIRIT) == TO_BE_DECIDED)
                    InstanceScript::SetBossState(DATA_CORDANA_SPIRIT, NOT_STARTED);

                CheckLifts();
                CheckFalls();
                DarkenCorridor();
                context.Repeat(1s);
            });
            scheduler.Schedule(2s, [this](TaskContext context)
            {
                ShowNextImages();
                context.Repeat(12s);
            });
        }

        void OnCreatureCreate(Creature* creature) override
        {
            InstanceScript::OnCreatureCreate(creature);

            for (std::size_t slot = 0; slot < _images.size(); ++slot)
                if (creature->GetEntry() == poolImages[slot])
                    _images[slot] = creature->GetGUID();
        }

        void OnPlayerLeave(Player* player) override
        {
            InstanceScript::OnPlayerLeave(player);
            player->RemoveAurasDueToSpell(SPELL_ELUNES_LIGHT);
            _waiting.erase(player->GetGUID());
        }

        void OnUnitDeath(Unit* unit) override
        {
            InstanceScript::OnUnitDeath(unit);

            // Five spirits haunt the lowest floor; one of them holds the door to Cordana.
            Creature* creature = unit->ToCreature();
            if (creature && creature->GetEntry() == NPC_SPIRIT_OF_VENGEANCE &&
                creature->GetHomePosition().GetExactDist(&DoorSpirit) < 6.0f)
                SetBossState(DATA_CORDANA_SPIRIT, DONE);
        }

        bool SetBossState(uint32 type, EncounterState state) override
        {
            if (!InstanceScript::SetBossState(type, state))
                return false;

            if (type == DATA_TORMENTORUM && state == NOT_STARTED)
                for (uint32 cage = 0; cage < 12; ++cage)
                    HandleGameObject(DATA_CAGE_FIRST + cage, false);

            if (state == IN_PROGRESS)
                for (Room const& room : rooms)
                    if (room.boss == type)
                        scheduler.Schedule(2s, [this, &room](TaskContext /*context*/)
                        {
                            if (GetBossState(room.boss) == IN_PROGRESS)
                                DCLegionFight::GatherBots(instance, room.center, room.radius, 25.0f, room.inside);
                        });

            return true;
        }

        void SetData(uint32 type, uint32 data) override
        {
            if (type != DATA_POOL_IMAGES || data)
                return;

            _imagesOver = true;
            ShowNextImages();
        }

    private:
        // ---- the pool ------------------------------------------------------------------------------------------
        void ShowNextImages()
        {
            bool const over = _imagesOver || GetBossState(DATA_TIRATHON) == DONE;
            _imagePair = (_imagePair + 1) % (_images.size() / 2);
            for (std::size_t slot = 0; slot < _images.size(); ++slot)
                if (Creature* image = instance->GetCreature(_images[slot]))
                    image->SetVisible(!over && slot / 2 == _imagePair);
        }

        // ---- the lifts -----------------------------------------------------------------------------------------
        bool IsFloorDone(Floors floor) const
        {
            switch (floor)
            {
                case FLOOR_ENTRANCE:
                    return GetBossState(DATA_TIRATHON) == DONE;
                case FLOOR_MIDDLE:
                    return GetBossState(DATA_TORMENTORUM) == DONE && GetBossState(DATA_ASHGOLM) == DONE &&
                        GetBossState(DATA_GLAZER) == DONE;
                default:
                    return false;
            }
        }

        void TakeTo(Player* bot, Floors from, Floors to)
        {
            Position const& place = to > from ? lifts[to - 1].bottom : lifts[to].top;
            bot->NearTeleportTo(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(),
                place.GetOrientation());
        }

        void CheckLifts()
        {
            std::vector<Player*> const players = DCLegionFight::LivingPlayers(instance);
            std::array<bool, FLOOR_NONE + 1> peopleOn = { };
            std::array<bool, FLOOR_NONE + 1> botsOn = { };
            bool people = false;
            for (Player* player : players)
                if (!DCLegionFight::IsBot(player))
                {
                    people = true;
                    peopleOn[FloorOf(player)] = true;
                }
                else
                    botsOn[FloorOf(player)] = true;

            for (Player* player : players)
            {
                if (!DCLegionFight::IsBot(player))
                    continue;

                Floors const floor = FloorOf(player);
                Floors wanted = floor;
                if (floor != FLOOR_NONE && !player->IsInCombat() && !player->GetMovementMgr().IsBeingTeleported())
                {
                    if (people && !peopleOn[floor])
                    {
                        for (Floors other : { FLOOR_ENTRANCE, FLOOR_MIDDLE, FLOOR_LOWEST })
                            if (peopleOn[other])
                                wanted = other;
                    }
                    else if (!people && floor != FLOOR_LOWEST && IsFloorDone(floor) &&
                        (player->GetExactDist2d(&lifts[floor].shaft) < ShaftRadius + 4.0f || botsOn[floor + 1]))
                        wanted = Floors(floor + 1);
                }

                if (wanted == floor)
                {
                    _waiting.erase(player->GetGUID());
                    continue;
                }

                if (++_waiting[player->GetGUID()] < (people ? WaitForPeople : WaitAlone))
                    continue;

                _waiting.erase(player->GetGUID());
                TakeTo(player, floor, wanted);
            }
        }

        void CheckFalls()
        {
            for (Player* player : DCLegionFight::LivingPlayers(instance))
            {
                if (player->GetMovementMgr().IsBeingTeleported() || player->GetTransport())
                    continue;

                float const z = player->GetPositionZ();
                if (z > 0.0f)
                    for (Pit const& pit : pits)
                        if (z < pit.below && player->GetExactDist2d(&pit.center) < pit.radius)
                            player->NearTeleportTo(pit.back.GetPositionX(), pit.back.GetPositionY(),
                                pit.back.GetPositionZ(), pit.back.GetOrientation());

                // A shaft kills people who jump, as it always has. Bots step into it when the lift is away.
                if (!DCLegionFight::IsBot(player))
                    continue;

                for (Floors floor : { FLOOR_ENTRANCE, FLOOR_MIDDLE })
                    if (Lift const& lift = lifts[floor]; z > lift.shaftLow && z < lift.shaftHigh &&
                        player->GetExactDist2d(&lift.shaft) < ShaftRadius)
                    {
                        Position const& place = IsFloorDone(floor) ? lift.bottom : lift.top;
                        player->NearTeleportTo(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(),
                            place.GetOrientation());
                    }
            }
        }

        // ---- Elune's Light -------------------------------------------------------------------------------------
        void DarkenCorridor()
        {
            if (GetBossState(DATA_CORDANA) == IN_PROGRESS)
                return;

            for (Player* player : DCLegionFight::LivingPlayers(instance))
                if (player->GetPositionZ() < -200.0f && player->GetPositionX() > DarkLowX &&
                    player->GetPositionX() < DarkHighX)
                    player->RemoveAurasDueToSpell(SPELL_ELUNES_LIGHT);
        }

        std::array<ObjectGuid, 6> _images;
        std::size_t _imagePair = 0;
        bool _imagesOver = false;
        std::map<ObjectGuid, uint8> _waiting;       // bot -> seconds it has waited for a lift
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_vault_of_the_wardens_InstanceMapScript(map);
    }
};

void AddSC_instance_vault_of_the_wardens_dc()
{
    new instance_vault_of_the_wardens();
}
