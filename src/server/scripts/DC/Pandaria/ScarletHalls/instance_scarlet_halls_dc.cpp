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
 * Scarlet Halls (map 1001) instance script.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/EasternKingdoms/ScarletHalls/instance_scarlet_halls.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   instance_scarlet_halls             map 1001
 *
 * DC deltas vs LoA:
 *   * The guards behind Houndmaster Braun die with him: his hounds kill them, and when no hound gets there the
 *     instance does it. On a reload with Braun dead they and the hounds are gone.
 *   * Nobody can attack the guards: a playerbot would stand and hit them, and they never fight back.
 *   * The Hooded Crusader in Koegler's room shows up when Koegler dies, on a reload too.
 *   * No challenge mode, scenario or achievement code.
 */

#include "Creature.h"
#include "InstanceMapScript.h"
#include "InstanceScript.h"
#include "Map.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "TaskScheduler.h"
#include "scarlet_halls_dc.h"

using namespace ScarletHalls;

namespace
{
DoorData const doorData[] =
{
    { GO_LINDON_GATE,     DATA_LINDON, DOOR_TYPE_PASSAGE },
    { GO_BRAUN_FIRE_WALL, DATA_BRAUN,  DOOR_TYPE_PASSAGE },
    { GO_HARLAN_DOOR,     DATA_HARLAN, DOOR_TYPE_ROOM    },
    { 0,                  0,           DOOR_TYPE_ROOM    }
};

ObjectData const creatureData[] =
{
    { NPC_BRAUN,            DATA_BRAUN   },
    { NPC_HARLAN,           DATA_HARLAN  },
    { NPC_KOEGLER,          DATA_KOEGLER },
    { NPC_COMMANDER_LINDON, DATA_LINDON  },
    { 0,                    0            }
};

// The dungeon has two Hooded Crusaders: one at the entrance and one in Koegler's room, east of this line.
float const KoeglerRoomX = 1200.0f;
}

class instance_scarlet_halls : public InstanceMapScript
{
public:
    instance_scarlet_halls() : InstanceMapScript(SCHScriptName, MapScarletHalls) { }

    struct instance_scarlet_halls_InstanceMapScript : public InstanceScript
    {
        instance_scarlet_halls_InstanceMapScript(Map* map) : InstanceScript(map)
        {
            SetHeaders(DataHeader);
            SetBossNumber(EncounterCount);
            LoadDoorData(doorData);
            LoadObjectData(creatureData, nullptr);
        }

        void OnCreatureCreate(Creature* creature) override
        {
            InstanceScript::OnCreatureCreate(creature);

            switch (creature->GetEntry())
            {
                case NPC_SCARLET_GUARDIAN:
                case NPC_SERGEANT_VERDONE:
                    creature->SetReactState(REACT_PASSIVE);
                    creature->SetImmuneToAll(true);
                    if (IsBossDone(DATA_BRAUN))
                        creature->DespawnOrUnsummon(1ms);
                    else
                        _guards.push_back(creature->GetGUID());
                    break;
                case NPC_OBEDIENT_HOUND:
                    if (IsBossDone(DATA_BRAUN))
                        creature->DespawnOrUnsummon(1ms);
                    break;
                case NPC_HOODED_CRUSADER:
                    if (creature->GetPositionX() > KoeglerRoomX)
                    {
                        _crusader = creature->GetGUID();
                        creature->SetVisible(IsBossDone(DATA_KOEGLER));
                    }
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
                if (type == DATA_BRAUN)
                    scheduler.Schedule(25s, [this](TaskContext const& /*context*/)
                    {
                        KillGuards();
                    });
                else if (type == DATA_KOEGLER)
                    scheduler.Schedule(3s, [this](TaskContext const& /*context*/)
                    {
                        if (Creature* crusader = instance->GetCreature(_crusader))
                        {
                            crusader->SetVisible(true);
                            DCPandariaSCH::SendAction(crusader, ACTION_CODEX);
                        }
                    });
            }

            return true;
        }

        void SetData(uint32 type, uint32 /*data*/) override
        {
            if (type == DATA_KILL_GUARDS && IsBossDone(DATA_BRAUN))
                KillGuards();
        }

    private:
        void KillGuards()
        {
            for (ObjectGuid const& guid : _guards)
                if (Creature* guard = instance->GetCreature(guid))
                    if (guard->IsAlive())
                        guard->KillSelf();

            _guards.clear();
        }

        GuidVector _guards;
        ObjectGuid _crusader;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_scarlet_halls_InstanceMapScript(map);
    }
};

void AddSC_instance_scarlet_halls_dc()
{
    new instance_scarlet_halls();
}
