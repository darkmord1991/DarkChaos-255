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
 * Neltharion's Lair (map 1458): the instance script.
 *
 * Follows LegionCore Reforged and HavenCore (GPL-2.0-or-later like TrinityCore, on which they rest).
 *
 * DC deltas:
 *   * The lair is five floors joined by falls and by a river (see Gates in the header). Retail moves the players with
 *     scenes, flight paths and a vehicle. Here
 *       - who falls down the waterfall, down to Rokmora or through the floor beside Naraxas lands safely below;
 *       - Ebonhorn (npc_nl_guide) and the barrels (npc_nl_empty_barrel) send a player on;
 *       - bots that are left behind a gate which their human has passed are taken along after some seconds;
 *       - a group of bots alone goes on by itself when it has stood quietly in front of a gate for a while.
 *   * The floor beside Naraxas opens three quarters of a minute after her death: her loot is on her, not in a box.
 *   * The Hammer of Khaz'goroth is there once Dargrul is dead.
 */

#include "Creature.h"
#include "CreatureAI.h"
#include "GameObject.h"
#include "InstanceMapScript.h"
#include "InstanceScript.h"
#include "Map.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "neltharions_lair_dc.h"
#include <algorithm>
#include <unordered_map>

using namespace NeltharionsLair;

namespace
{
DoorData const doorData[] =
{
    { GO_ROKMORA_DOOR,     DATA_ROKMORA, DOOR_TYPE_PASSAGE },
    { GO_ULAROGG_EXIT,     DATA_ULAROGG, DOOR_TYPE_PASSAGE },
    { GO_ULAROGG_ENTRANCE, DATA_ULAROGG, DOOR_TYPE_ROOM    },
    { GO_NARAXAS_ENTRANCE, DATA_NARAXAS, DOOR_TYPE_ROOM    },
    { 0,                   0,            DOOR_TYPE_ROOM    }
};

ObjectData const creatureData[] =
{
    { NPC_ROKMORA, DATA_ROKMORA },
    { NPC_ULAROGG, DATA_ULAROGG },
    { NPC_NARAXAS, DATA_NARAXAS },
    { NPC_DARGRUL, DATA_DARGRUL },
    { 0,           0            }
};

ObjectData const gameObjectData[] =
{
    { GO_NARAXAS_FLOOR,        DATA_NARAXAS_FLOOR },
    { GO_HAMMER_OF_KHAZGOROTH, DATA_HAMMER        },
    { 0,                       0                  }
};

uint32 const PhaseHidden                = 2;        // players are in phase 1
uint32 const FollowSeconds              = 8;
uint32 const BotsWaitSeconds            = 45;
uint32 const BotsWaitAtStart            = 20;

Position const NavarroggEnd             = { 2853.85f, 2037.13f, -209.33f, 2.9f };
Position const EbonhornEnd              = { 2851.77f, 2030.28f, -209.55f, 2.9f };

// Where a fall between two floors is caught: a box and the gate whose far side is the landing.
struct Shaft
{
    float MinX, MaxX, MinY, MaxY, MinZ, MaxZ;
    uint8 Gate;
};

std::array<Shaft, 3> const Shafts =
{{
    { 2850.0f, 3060.0f,  950.0f, 1180.0f,  145.0f, 355.0f, SECTION_LEDGE  },
    { 2880.0f, 3010.0f, 1285.0f, 1430.0f,   20.0f,  78.0f, SECTION_CAVERN },
    { 2930.0f, 3050.0f, 1770.0f, 1910.0f, -145.0f, -78.0f, SECTION_MARKET }
}};

float const UnderTheWorld               = -300.0f;
}

class instance_neltharions_lair_dc : public InstanceMapScript
{
public:
    instance_neltharions_lair_dc() : InstanceMapScript(NLScriptName, MapNeltharionsLair) { }

    struct instance_neltharions_lair_dc_InstanceMapScript : public InstanceScript
    {
        instance_neltharions_lair_dc_InstanceMapScript(Map* map) : InstanceScript(map)
        {
            SetHeaders(DataHeader);
            SetBossNumber(EncounterCount);
            LoadDoorData(doorData);
            LoadObjectData(creatureData, gameObjectData);

            scheduler.Schedule(250ms, [this](TaskContext context)
            {
                CatchTheFalling();
                context.Repeat();
            });

            scheduler.Schedule(1s, [this](TaskContext context)
            {
                Tick();
                context.Repeat();
            });
        }

        void OnGameObjectCreate(GameObject* go) override
        {
            InstanceScript::OnGameObjectCreate(go);

            // The object is not in the map's store yet, so it is handed over instead of looked up.
            if (go->GetEntry() == GO_NARAXAS_FLOOR)
                HandleGameObject(ObjectGuid::Empty, GetBossState(DATA_NARAXAS) == DONE, go);
            else if (go->GetEntry() == GO_HAMMER_OF_KHAZGOROTH && GetBossState(DATA_DARGRUL) != DONE)
                go->SetPhaseMask(PhaseHidden, false);
        }

        bool SetBossState(uint32 type, EncounterState state) override
        {
            // False as well while a save is read: that is no new death.
            if (!InstanceScript::SetBossState(type, state))
                return false;

            if (state != DONE)
                return true;

            switch (type)
            {
                case DATA_NARAXAS:
                    scheduler.Schedule(45s, [this](TaskContext /*context*/)
                    {
                        if (GameObject* floor = GetGameObject(DATA_NARAXAS_FLOOR))
                            HandleGameObject(ObjectGuid::Empty, true, floor);
                    });
                    break;
                case DATA_DARGRUL:
                    if (GameObject* hammer = GetGameObject(DATA_HAMMER))
                        hammer->SetPhaseMask(PHASEMASK_NORMAL, true);
                    scheduler.Schedule(4s, [this](TaskContext /*context*/)
                    {
                        instance->SummonCreature(NPC_NAVARROGG, NavarroggEnd);
                        instance->SummonCreature(NPC_EBONHORN_START, EbonhornEnd);
                    });
                    break;
                default:
                    break;
            }

            return true;
        }

    private:
        void CatchTheFalling()
        {
            for (Player* player : LivingPlayers(instance))
            {
                float const x = player->GetPositionX();
                float const y = player->GetPositionY();
                float const z = player->GetPositionZ();
                if (z < UnderTheWorld)
                {
                    SendTo(player, Gates[SECTION_LEDGE].Before);
                    continue;
                }

                for (Shaft const& shaft : Shafts)
                    if (x > shaft.MinX && x < shaft.MaxX && y > shaft.MinY && y < shaft.MaxY && z > shaft.MinZ &&
                        z < shaft.MaxZ)
                    {
                        // The hole below Naraxas is shut while she lives: whoever is there all the same goes back up.
                        SendTo(player, IsGateOpen(this, shaft.Gate) ? Gates[shaft.Gate].After : NaraxasGuidePlace);
                        break;
                    }
            }
        }

        void Tick()
        {
            SummonGuideAtNaraxas();

            std::vector<Player*> const players = LivingPlayers(instance);
            if (players.empty())
            {
                _behind.clear();
                _waiting = 0;
                return;
            }

            if (IsBotsOnly(instance))
                MoveBotsAlone(players);
            else
                TakeBotsAlong(players);
        }

        // With Naraxas dead the way on is a jump: Ebonhorn offers it, also after a restart of the server.
        void SummonGuideAtNaraxas()
        {
            if (!_guide.IsEmpty() || GetBossState(DATA_NARAXAS) != DONE)
                return;

            if (Creature* guide = instance->SummonCreature(NPC_EBONHORN, NaraxasGuidePlace))
                _guide = guide->GetGUID();
        }

        void TakeBotsAlong(std::vector<Player*> const& players)
        {
            _waiting = 0;

            uint8 front = SECTION_LEDGE;
            for (Player* player : players)
                if (!IsBot(player))
                    front = std::max(front, SectionOf(player));

            for (Player* player : players)
            {
                if (!IsBot(player) || player->IsInCombat() || SectionOf(player) >= front)
                {
                    _behind.erase(player->GetGUID());
                    continue;
                }

                if (++_behind[player->GetGUID()] < FollowSeconds)
                    continue;

                _behind.erase(player->GetGUID());
                SendTo(player, Gates[front - 1].After);
            }
        }

        void MoveBotsAlone(std::vector<Player*> const& players)
        {
            uint8 section = SECTION_UNDERKING;
            for (Player* player : players)
                section = std::min(section, SectionOf(player));

            bool isReady = IsGateOpen(this, section);
            bool isAtGate = false;
            for (Player* player : players)
            {
                if (player->IsInCombat())
                    isReady = false;
                else if (isReady && SectionOf(player) == section &&
                    player->GetDistance(Gates[section].Before) <= Gates[section].Radius)
                    isAtGate = true;
            }

            if (!isReady || !isAtGate)
            {
                _waiting = 0;
                return;
            }

            if (++_waiting < (section == SECTION_LEDGE ? BotsWaitAtStart : BotsWaitSeconds))
                return;

            _waiting = 0;
            for (Player* player : players)
                if (SectionOf(player) == section)
                    SendTo(player, Gates[section].After);
        }

        std::unordered_map<ObjectGuid, uint32> _behind;     // bots behind their human's gate: seconds
        uint32 _waiting = 0;                                // seconds a group of bots stands in front of a gate
        ObjectGuid _guide;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_neltharions_lair_dc_InstanceMapScript(map);
    }
};

void AddSC_instance_neltharions_lair_dc()
{
    new instance_neltharions_lair_dc();
}
