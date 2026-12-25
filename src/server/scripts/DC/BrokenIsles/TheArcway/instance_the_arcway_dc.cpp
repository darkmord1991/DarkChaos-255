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
 * The Arcway (map 1516) instance script.
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/TheArcway/instance_the_arcway.cpp).
 * LegionCore is GPL-2.0-or-later.
 *
 *   instance_the_arcway                map 1516
 *
 * DC deltas vs LegionCore:
 *   * Two ways through the Arcway, one of them drawn for every instance and saved: "south first" leads to Nal'tira and
 *     Xakal, "north first" to Ivanyr and Corstilax. Every door has its own list of what opens it, so that nobody is
 *     ever shut out, in whatever order the four bosses die (checked on the walking map for all 32 cases). LegionCore
 *     opened its doors with bosses who stand behind them.
 *   * Nothing shuts when a boss is dead, and a restart gives the same doors again.
 *   * A group of bots alone finds every door open: its leader takes the shortest way and stops at a shut door.
 *   * Vandros' two lines are said once per instance.
 */

#include "GameObject.h"
#include "Group.h"
#include "InstanceMapScript.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "TaskScheduler.h"
#include "the_arcway_dc.h"
#include <array>

using namespace TheArcway;

namespace
{
ObjectData const creatureData[] =
{
    { NPC_CORSTILAX,     DATA_CORSTILAX     },
    { NPC_NALTIRA,       DATA_NALTIRA       },
    { NPC_IVANYR,        DATA_IVANYR        },
    { NPC_XAKAL,         DATA_XAKAL         },
    { NPC_VANDROS,       DATA_VANDROS       },
    { NPC_NIGHT_CRYSTAL, DATA_NIGHT_CRYSTAL },
    { 0,                 0                  }
};

ObjectData const gameObjectData[] =
{
    { 0, 0 }
};

enum Layouts : uint32
{
    LAYOUT_SOUTH_FIRST  = 1,
    LAYOUT_NORTH_FIRST  = 2
};

uint32 constexpr MaskOf(uint32 encounter)
{
    return 1u << encounter;
}

struct LayoutDoor
{
    uint32 Entry;
    uint32 ShutIn;      // the layouts in which it is shut at the start
    uint32 OpenedBy;    // whichever of these dies first opens it; the grate waits for all four
};

uint32 constexpr BothLayouts = LAYOUT_SOUTH_FIRST | LAYOUT_NORTH_FIRST;

std::array<LayoutDoor, 8> const Doors =
{{
    { GO_DOOR_A,        LAYOUT_NORTH_FIRST, MaskOf(DATA_NALTIRA)                     },
    { GO_DOOR_B,        LAYOUT_SOUTH_FIRST, MaskOf(DATA_NALTIRA) | MaskOf(DATA_XAKAL) },
    { GO_DOOR_C,        LAYOUT_SOUTH_FIRST, 0                                        },
    { GO_DOOR_D_BOTTOM, BothLayouts,        MaskOf(DATA_IVANYR)                      },
    { GO_DOOR_D_TOP,    BothLayouts,        MaskOf(DATA_IVANYR)                      },
    { GO_DOOR_G,        BothLayouts,        MaskOf(DATA_IVANYR)                      },
    { GO_DOOR_K,        BothLayouts,        MaskOf(DATA_NALTIRA)                     },
    { GO_DOOR_GRATE,    BothLayouts,        0                                        }
}};

Position const VandrosPlace = { 3369.45f, 4805.58f, 587.88f, 3.14f };
}

class instance_the_arcway : public InstanceMapScript
{
public:
    instance_the_arcway() : InstanceMapScript(ArcwayScriptName, MapTheArcway) { }

    struct instance_the_arcway_InstanceMapScript : public InstanceScript
    {
        instance_the_arcway_InstanceMapScript(Map* map) : InstanceScript(map)
        {
            SetHeaders(DataHeader);
            SetBossNumber(EncounterCount);
            SetPersistentDataCount(PERSISTENT_DATA_COUNT);
            LoadObjectData(creatureData, gameObjectData);
        }

        void OnPlayerEnter(Player* player) override
        {
            InstanceScript::OnPlayerEnter(player);
            if (_allOpen || !IsBot(player))
                return;

            bool hasPerson = false;
            if (Group* group = player->GetGroup())
                group->DoForAllMembers([&hasPerson](Player* member) { hasPerson |= !IsBot(member); });

            if (hasPerson)
                return;

            _allOpen = true;
            for (ObjectGuid const& door : _doors)
                if (door)
                    HandleGameObject(door, true);
        }

        void OnGameObjectCreate(GameObject* go) override
        {
            InstanceScript::OnGameObjectCreate(go);

            for (std::size_t i = 0; i < Doors.size(); ++i)
                if (Doors[i].Entry == go->GetEntry())
                {
                    _doors[i] = go->GetGUID();
                    HandleGameObject(ObjectGuid::Empty, IsOpen(Doors[i]), go);
                }
        }

        bool SetBossState(uint32 type, EncounterState state) override
        {
            if (!InstanceScript::SetBossState(type, state))
                return false;

            if (state != DONE)
                return true;

            for (std::size_t i = 0; i < Doors.size(); ++i)
                if (IsOpen(Doors[i]))
                    HandleGameObject(_doors[i], true);

            if (type != DATA_VANDROS && AreFourDead())
                LetVandrosCome();

            return true;
        }

        uint32 GetData(uint32 type) const override
        {
            return type == DATA_FOUR_ARE_DEAD && AreFourDead() ? 1 : 0;
        }

    private:
        bool AreFourDead() const
        {
            return IsBossDone(DATA_IVANYR) && IsBossDone(DATA_CORSTILAX) && IsBossDone(DATA_XAKAL)
                && IsBossDone(DATA_NALTIRA);
        }

        // Drawn when the first door needs it: the saved data is loaded before any object.
        uint32 GetLayout()
        {
            uint32 layout = GetPersistentData(PERSISTENT_LAYOUT);
            if (!layout)
            {
                layout = urand(LAYOUT_SOUTH_FIRST, LAYOUT_NORTH_FIRST);
                StorePersistentData(PERSISTENT_LAYOUT, layout);
            }

            return layout;
        }

        bool IsOpen(LayoutDoor const& door)
        {
            if (_allOpen || !(door.ShutIn & GetLayout()) || AreFourDead())
                return true;

            for (uint32 encounter = 0; encounter < EncounterCount; ++encounter)
                if ((door.OpenedBy & MaskOf(encounter)) && IsBossDone(encounter))
                    return true;

            return false;
        }

        void LetVandrosCome()
        {
            // The last of the four may have died far away from his hall.
            instance->LoadGrid(VandrosPlace.GetPositionX(), VandrosPlace.GetPositionY());
            Creature* vandros = GetCreature(DATA_VANDROS);
            if (!vandros || !vandros->IsAIEnabled)
                return;

            vandros->AI()->Reset();
            if (GetPersistentData(PERSISTENT_VANDROS_INTRO))
                return;

            StorePersistentData(PERSISTENT_VANDROS_INTRO, 1);
            scheduler.Schedule(4s, [this](TaskContext /*context*/) { VandrosSays(0); });
            scheduler.Schedule(24s, [this](TaskContext /*context*/) { VandrosSays(1); });
        }

        // By the instance's clock: his own stands still while nobody is near him.
        void VandrosSays(uint8 text)
        {
            if (Creature* vandros = GetCreature(DATA_VANDROS))
                if (vandros->IsAIEnabled && vandros->IsAlive() && !vandros->IsInCombat())
                    vandros->AI()->Talk(text);
        }

        std::array<ObjectGuid, 8> _doors;
        bool _allOpen = false;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_the_arcway_InstanceMapScript(map);
    }
};

void AddSC_instance_the_arcway_dc()
{
    new instance_the_arcway();
}
