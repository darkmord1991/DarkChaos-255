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
 * Seat of the Triumvirate (map 1753) instance script: bosses, doors, the void tears before Saprish and the scenes.
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/TheSeatOfTheTriumvirate/instance_the_seat_of_the_
 * triumvirate.cpp, and the scenes in the boss files, at d107da614).
 *
 *   instance_seat_of_the_triumvirate   map 1753
 *
 * DC deltas vs LegionCore:
 *   * The ways open by themselves: Alleria breaks the void wall about half a minute after Zuraal's death without
 *     anybody talking to her, and the gate behind Nezhar opens twenty seconds after his. Both stand open after a
 *     restart.
 *   * Three void tears, one after the other, as in Legion; no place comes twice. How many are closed is saved. While
 *     only playerbots are in the dungeon Saprish shows himself a minute after the last tear that was closed, because
 *     they do not look for tears by themselves.
 *   * The armory opens for whoever has the quest 48231 and stands before its seal; retail wants a click.
 *   * The spoken conversations of Legion do not exist in 3.3.5.
 */

#include "Creature.h"
#include "GameObject.h"
#include "InstanceMapScript.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "Random.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "TaskScheduler.h"
#include "TemporarySummon.h"
#include "seat_of_the_triumvirate_dc.h"
#include <algorithm>

using namespace SeatOfTheTriumvirate;

namespace
{
DoorData const doorData[] =
{
    { GO_LURA_DOOR, DATA_LURA, DOOR_TYPE_ROOM },
    { 0,            0,         DOOR_TYPE_ROOM }
};

ObjectData const creatureData[] =
{
    { NPC_ZURAAL,  DATA_ZURAAL  },
    { NPC_SAPRISH, DATA_SAPRISH },
    { NPC_NEZHAR,  DATA_NEZHAR  },
    { NPC_LURA,    DATA_LURA    },
    { 0,           0            }
};

ObjectData const gameObjectData[] =
{
    { GO_VOID_WALL,   DATA_VOID_WALL   },
    { GO_LURA_GATE,   DATA_LURA_GATE   },
    { GO_ARMORY_SEAL, DATA_ARMORY_SEAL },
    { GO_ARMORY_WALL, DATA_ARMORY_WALL },
    { 0,              0                }
};

enum Texts
{
    SAY_ALLERIA_CHAMPIONS           = 0,
    SAY_ALLERIA_FOLLOW              = 1
};

enum Spells
{
    SPELL_DESTROY_WALL              = 249952,
    SPELL_OPEN_GATE                 = 248460
};

enum Misc
{
    NPC_GATE_STALKER                = 125104,
    QUEST_ARMOR_OF_THE_TRIUMVIRATE  = 48231
};

uint32 const SceneTime = 70 * IN_MILLISECONDS;
uint32 const BotPatience = 60;                  // seconds

// After Zuraal
Position const AlleriaCourt = { 5570.56f, 10786.76f, 19.15f, 3.02f };
Position const LocusWalkerCourt = { 5569.80f, 10783.51f, 19.38f, 3.02f };
Position const AlleriaWall = { 5693.70f, 10762.00f, 23.30f, 5.97f };
Position const LocusWalkerWall = { 5688.60f, 10748.60f, 23.30f, 5.97f };

// After Nezhar
Position const AlleriaHall = { 6114.09f, 10367.71f, 19.89f, 3.99f };
Position const LocusWalkerHall = { 6120.97f, 10359.79f, 19.89f, 3.90f };
Position const HallPortal = { 6122.06f, 10366.60f, 19.92f, 3.95f };
Position const AlleriaGate = { 6096.06f, 10350.91f, 19.29f, 3.99f };
Position const LocusWalkerGate = { 6105.29f, 10342.85f, 19.29f, 3.90f };
Position const GateStalker = { 6076.19f, 10319.40f, 34.11f, 0.87f };

Position const ArmorySeal = { 5728.26f, 10852.90f, 14.74f, 0.0f };

// A void tear, and the line of 124276 that names the place.
struct VoidTear
{
    Position place;
    uint8 text;
};

VoidTear const VoidTears[] =
{
    { { 5762.47f, 10691.43f,  5.26f, 3.85f }, 0 },
    { { 5647.66f, 10678.40f,  5.02f, 1.69f }, 0 },
    { { 6023.37f, 10580.29f, 21.00f, 4.90f }, 2 },
    { { 5570.29f, 10590.59f,  5.79f, 0.74f }, 1 }
};

float const FirstTearDistance = 60.0f;
}

class instance_seat_of_the_triumvirate : public InstanceMapScript
{
public:
    instance_seat_of_the_triumvirate() : InstanceMapScript(SOTTScriptName, MapSeatOfTheTriumvirate) { }

    struct instance_seat_of_the_triumvirate_InstanceMapScript : public InstanceScript
    {
        instance_seat_of_the_triumvirate_InstanceMapScript(Map* map) : InstanceScript(map)
        {
            SetHeaders(DataHeader);
            SetBossNumber(EncounterCount);
            SetPersistentDataCount(PERSISTENT_COUNT);
            LoadDoorData(doorData);
            LoadObjectData(creatureData, gameObjectData);

            scheduler.Schedule(5s, [this](TaskContext context)
            {
                WatchTears();
                WatchArmory();
                context.Repeat(1s);
            });
        }

        void OnGameObjectCreate(GameObject* go) override
        {
            InstanceScript::OnGameObjectCreate(go);

            // The object is not in the map's store yet, so it is handed over instead of looked up.
            switch (go->GetEntry())
            {
                case GO_VOID_WALL:
                    HandleGameObject(ObjectGuid::Empty, IsBossDone(DATA_ZURAAL), go);
                    break;
                case GO_LURA_GATE:
                    HandleGameObject(ObjectGuid::Empty, IsBossDone(DATA_NEZHAR), go);
                    break;
                case GO_ARMORY_SEAL:
                case GO_ARMORY_WALL:
                    if (GetPersistentData(PERSISTENT_ARMORY))
                        go->DespawnOrUnsummon(1s, 24h);
                    break;
                default:
                    break;
            }
        }

        bool SetBossState(uint32 type, EncounterState state) override
        {
            if (!InstanceScript::SetBossState(type, state))
                return false;

            if (state == DONE)
            {
                if (type == DATA_ZURAAL)
                    WallScene();
                else if (type == DATA_NEZHAR)
                    GateScene();
            }

            return true;
        }

        void SetData(uint32 type, uint32 data) override
        {
            switch (type)
            {
                case DATA_PORTALS_CLOSED:
                    _tear.Clear();
                    StorePersistentData(PERSISTENT_PORTALS, std::min(GetPersistentData(PERSISTENT_PORTALS) + data,
                        PortalCount));
                    ShowSaprish();
                    break;
                case DATA_LURA_WARDENS:
                    StorePersistentData(PERSISTENT_LURA_WARDENS, GetPersistentData(PERSISTENT_LURA_WARDENS) | data);
                    break;
                default:
                    break;
            }
        }

        uint32 GetData(uint32 type) const override
        {
            switch (type)
            {
                case DATA_PORTALS_CLOSED:
                    return GetPersistentData(PERSISTENT_PORTALS) >= PortalCount;
                case DATA_LURA_WARDENS:
                    return GetPersistentData(PERSISTENT_LURA_WARDENS);
                default:
                    return 0;
            }
        }

    private:
        Creature* SummonPicture(uint32 entry, Position const& place, uint32 time = SceneTime)
        {
            Creature* creature = instance->SummonCreature(entry, place, nullptr, time);
            if (creature)
                MakePicture(creature);

            return creature;
        }

        // Alleria and the Locus-Walker run ahead to the void wall, and she breaks it.
        void WallScene()
        {
            scheduler.Schedule(4s, [this](TaskContext const& /*context*/)
            {
                Creature* alleria = SummonPicture(NPC_ALLERIA_WALL, AlleriaCourt);
                Creature* walker = SummonPicture(NPC_LOCUS_WALKER_WALL, LocusWalkerCourt);
                if (!alleria || !walker)
                    return;

                _alleria = alleria->GetGUID();
                _walker = walker->GetGUID();
                DCLegionFight::SayIfText(alleria, SAY_ALLERIA_CHAMPIONS);
                DCLegionFight::SayIfText(alleria, SAY_ALLERIA_FOLLOW, nullptr, 3s);
            });

            scheduler.Schedule(9s, [this](TaskContext const& /*context*/)
            {
                Run(_alleria, AlleriaWall);
                Run(_walker, LocusWalkerWall);
            });

            scheduler.Schedule(29s, [this](TaskContext const& /*context*/)
            {
                Creature* alleria = instance->GetCreature(_alleria);
                if (!alleria)
                    return;

                if (GameObject* wall = GetGameObject(DATA_VOID_WALL))
                    DCLegionFight::FaceNow(alleria, wall);
                alleria->CastSpell(alleria, SPELL_DESTROY_WALL, false);
            });

            scheduler.Schedule(33s, [this](TaskContext const& /*context*/)
            {
                HandleGameObject(DATA_VOID_WALL, true);
            });
        }

        // They step out of a gate of the abyss and open the way to L'ura.
        void GateScene()
        {
            scheduler.Schedule(3s, [this](TaskContext const& /*context*/)
            {
                SummonPicture(NPC_GATE_OF_THE_ABYSS, HallPortal);
                Creature* alleria = SummonPicture(NPC_ALLERIA_LURA, AlleriaHall);
                Creature* walker = SummonPicture(NPC_LOCUS_WALKER_LURA, LocusWalkerHall);
                _alleria = alleria ? alleria->GetGUID() : ObjectGuid::Empty;
                _walker = walker ? walker->GetGUID() : ObjectGuid::Empty;
            });

            scheduler.Schedule(5s, [this](TaskContext const& /*context*/)
            {
                Run(_alleria, AlleriaGate);
                Run(_walker, LocusWalkerGate);
            });

            scheduler.Schedule(10s, [this](TaskContext const& /*context*/)
            {
                Creature* stalker = SummonPicture(NPC_GATE_STALKER, GateStalker, 12 * IN_MILLISECONDS);
                for (ObjectGuid const& guid : { _alleria, _walker })
                    if (Creature* friendly = instance->GetCreature(guid))
                        if (stalker)
                        {
                            DCLegionFight::FaceNow(friendly, stalker);
                            friendly->CastSpell(stalker, SPELL_OPEN_GATE, false);
                        }
            });

            scheduler.Schedule(20s, [this](TaskContext const& /*context*/)
            {
                HandleGameObject(DATA_LURA_GATE, true);
                for (ObjectGuid const& guid : { _alleria, _walker })
                    if (Creature* friendly = instance->GetCreature(guid))
                        friendly->InterruptNonMeleeSpells(true);
            });
        }

        void Run(ObjectGuid const& guid, Position const& place)
        {
            if (Creature* creature = instance->GetCreature(guid))
                creature->GetMotionMaster()->MovePoint(0, place, FORCED_MOVEMENT_RUN);
        }

        // The first tear opens when somebody comes near its place, each other one after the one before it.
        void WatchTears()
        {
            if (!IsBossDone(DATA_ZURAAL) || GetData(DATA_PORTALS_CLOSED))
                return;

            std::vector<Player*> const players = DCLegionFight::LivingPlayers(instance);
            if (players.empty())
                return;

            if (HasHuman(instance))
                _idleSeconds = 0;
            else if (++_idleSeconds >= BotPatience)
            {
                if (Creature* tear = instance->GetCreature(_tear))
                    tear->DespawnOrUnsummon();
                SetData(DATA_PORTALS_CLOSED, PortalCount);
                return;
            }

            if (_tear && instance->GetCreature(_tear))
                return;

            uint32 const closed = GetPersistentData(PERSISTENT_PORTALS);
            VoidTear const& next = VoidTears[closed < 2 ? closed : urand(2, 3)];
            if (!closed && std::none_of(players.begin(), players.end(), [&next](Player const* player)
            {
                return player->IsWithinDist2d(&next.place, FirstTearDistance);
            }))
                return;

            if (Creature* tear = instance->SummonCreature(NPC_VOID_TEAR_PORTAL, next.place))
            {
                _tear = tear->GetGUID();
                _idleSeconds = 0;
                DCLegionFight::SayIfText(tear, next.text);
            }
        }

        void ShowSaprish()
        {
            if (GetData(DATA_PORTALS_CLOSED))
                DCLegionFight::SendAction(GetCreature(DATA_SAPRISH), ACTION_APPEAR);
        }

        void WatchArmory()
        {
            if (GetPersistentData(PERSISTENT_ARMORY))
                return;

            std::vector<Player*> const players = DCLegionFight::LivingPlayers(instance);
            if (std::none_of(players.begin(), players.end(), [](Player const* player)
            {
                return player->GetQuestStatus(QUEST_ARMOR_OF_THE_TRIUMVIRATE) == QUEST_STATUS_INCOMPLETE
                    && player->GetExactDist(&ArmorySeal) <= 12.0f;
            }))
                return;

            StorePersistentData(PERSISTENT_ARMORY, 1);
            for (uint32 type : { DATA_ARMORY_SEAL, DATA_ARMORY_WALL })
                if (GameObject* go = GetGameObject(type))
                {
                    go->SetGoState(GO_STATE_ACTIVE);
                    go->DespawnOrUnsummon(2s, 24h);
                }

            for (Player* player : players)
                player->KilledMonsterCredit(NPC_ARMORY_CREDIT);
        }

        ObjectGuid _tear;
        ObjectGuid _alleria;
        ObjectGuid _walker;
        uint32 _idleSeconds = 0;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_seat_of_the_triumvirate_InstanceMapScript(map);
    }
};

void AddSC_instance_seat_of_the_triumvirate_dc()
{
    new instance_seat_of_the_triumvirate();
}
