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
 * Siege of Niuzao Temple (map 1011) instance script.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/SiegeOfNiuzaoTemple/instance_siege_of_niuzao_temple.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   instance_siege_of_niuzao_temple    map 1011
 *
 * DC deltas vs LoA:
 *   * The fire wall below Vo'jak's platform opens like a door; LoA deleted it, and it stood there again after a reload.
 *   * The temple gate opens with Yang Ironclaw's charges, on a reload with Vo'jak dead, and by itself some time after
 *     Vo'jak's death, so that the way on never depends on a scripted walk.
 *   * The Hardened Resin behind Jin'bak can be attacked once he is dead, as in LoA. It opens by itself when nobody but
 *     playerbots is there to do it, and on a reload.
 *   * The two walls before Ner'onok's bridge (213251, 214548) are not spawned. No challenge mode or scenario code.
 */

#include "Creature.h"
#include "GameObject.h"
#include "InstanceMapScript.h"
#include "InstanceScript.h"
#include "Map.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "TaskScheduler.h"
#include "siege_of_niuzao_temple_dc.h"

using namespace SiegeOfNiuzaoTemple;

namespace
{
DoorData const doorData[] =
{
    { GO_FIRE_WALL, DATA_VOJAK, DOOR_TYPE_PASSAGE },
    { 0,            0,          DOOR_TYPE_ROOM    }
};

ObjectData const creatureData[] =
{
    { NPC_JINBAK,        DATA_JINBAK        },
    { NPC_VOJAK,         DATA_VOJAK         },
    { NPC_PAVALAK,       DATA_PAVALAK       },
    { NPC_NERONOK,       DATA_NERONOK       },
    { NPC_SAP_PUDDLE,    DATA_SAP_PUDDLE    },
    { NPC_YANG_IRONCLAW, DATA_YANG_IRONCLAW },
    { NPC_LI_CHU,        DATA_LI_CHU        },
    { NPC_LO_CHU,        DATA_LO_CHU        },
    { 0,                 0                  }
};

ObjectData const gameObjectData[] =
{
    { GO_FIRE_WALL,      DATA_FIRE_WALL      },
    { GO_TEMPLE_GATE,    DATA_TEMPLE_GATE    },
    { GO_HARDENED_RESIN, DATA_HARDENED_RESIN },
    { 0,                 0                   }
};
}

class instance_siege_of_niuzao_temple : public InstanceMapScript
{
public:
    instance_siege_of_niuzao_temple() : InstanceMapScript(NZTScriptName, MapSiegeOfNiuzaoTemple) { }

    struct instance_siege_of_niuzao_temple_InstanceMapScript : public InstanceScript
    {
        instance_siege_of_niuzao_temple_InstanceMapScript(Map* map) : InstanceScript(map)
        {
            SetHeaders(DataHeader);
            SetBossNumber(EncounterCount);
            LoadDoorData(doorData);
            LoadObjectData(creatureData, gameObjectData);
        }

        void OnGameObjectCreate(GameObject* go) override
        {
            InstanceScript::OnGameObjectCreate(go);

            // The object is not in the map's store yet, so it is handed over instead of looked up.
            if (go->GetEntry() == GO_TEMPLE_GATE)
                HandleGameObject(ObjectGuid::Empty, IsBossDone(DATA_VOJAK), go);
            else if (go->GetEntry() == GO_HARDENED_RESIN)
                HandleGameObject(ObjectGuid::Empty, IsBossDone(DATA_JINBAK), go);
        }

        bool SetBossState(uint32 type, EncounterState state) override
        {
            if (!InstanceScript::SetBossState(type, state))
                return false;

            if (state == DONE)
            {
                if (type == DATA_JINBAK)
                    ReleaseHardenedResin();
                else if (type == DATA_VOJAK)
                    scheduler.Schedule(3min, [this](TaskContext const& /*context*/)
                    {
                        HandleGameObject(DATA_TEMPLE_GATE, true);
                    });
            }

            return true;
        }

        void SetData(uint32 type, uint32 /*data*/) override
        {
            if (type == DATA_BREACH_GATE)
                HandleGameObject(DATA_TEMPLE_GATE, true);
        }

    private:
        void ReleaseHardenedResin()
        {
            GameObject* resin = GetGameObject(DATA_HARDENED_RESIN);
            if (!resin)
                return;

            if (DCPandariaNZT::HasHuman(instance))
                resin->RemoveGameObjectFlag(GO_FLAG_NOT_SELECTABLE);
            else
                resin->SetGoState(GO_STATE_ACTIVE);
        }
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_siege_of_niuzao_temple_InstanceMapScript(map);
    }
};

void AddSC_instance_siege_of_niuzao_temple_dc()
{
    new instance_siege_of_niuzao_temple();
}
