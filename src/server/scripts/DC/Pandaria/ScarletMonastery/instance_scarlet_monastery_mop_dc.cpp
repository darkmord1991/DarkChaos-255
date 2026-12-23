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
 * Scarlet Monastery of Pandaria (map 1004) instance script.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/EasternKingdoms/ScarletMonastery/instance_scarlet_monastery.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   instance_scarlet_monastery_mop     map 1004
 *
 * The old Scarlet Monastery (map 189) has the core's own script instance_scarlet_monastery.
 *
 * DC deltas vs LoA:
 *   * Whitemane's door opens when Commander Durand falls, not with a door type: it closes again when the two give up,
 *     and it stays open once one of them is dead for good, so nobody is locked out.
 *   * The Hooded Crusader in her room shows up when Whitemane dies, on a reload too.
 *   * The two drunk judicators at the training dummies are found by their place.
 *   * No Hallow's End, challenge mode or world states.
 */

#include "Creature.h"
#include "GameObject.h"
#include "InstanceMapScript.h"
#include "InstanceScript.h"
#include "Map.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "scarlet_monastery_mop_dc.h"

using namespace ScarletMonasteryMoP;

namespace
{
DoorData const doorData[] =
{
    { GO_THALNOS_DOOR, DATA_THALNOS, DOOR_TYPE_PASSAGE },
    { GO_KORLOFF_DOOR, DATA_KORLOFF, DOOR_TYPE_PASSAGE },
    { 0,               0,            DOOR_TYPE_ROOM    }
};

ObjectData const creatureData[] =
{
    { NPC_THALNOS,        DATA_THALNOS        },
    { NPC_KORLOFF,        DATA_KORLOFF        },
    { NPC_WHITEMANE,      DATA_WHITEMANE      },
    { NPC_DURAND,         DATA_DURAND         },
    { NPC_CRUSADER_OUTRO, DATA_CRUSADER_OUTRO },
    { 0,                  0                   }
};

ObjectData const gameObjectData[] =
{
    { GO_WHITEMANE_DOOR,  DATA_WHITEMANE_DOOR },
    { 0,                  0                   }
};

uint32 const FactionNeutral = 2156;             // hostile only to who attacks
float const DrunkJudicatorX = 1045.0f;          // the two east of this line do not want to fight
}

class instance_scarlet_monastery_mop : public InstanceMapScript
{
public:
    instance_scarlet_monastery_mop() : InstanceMapScript(SCMScriptName, MapScarletMonastery) { }

    struct instance_scarlet_monastery_mop_InstanceMapScript : public InstanceScript
    {
        instance_scarlet_monastery_mop_InstanceMapScript(Map* map) : InstanceScript(map)
        {
            SetHeaders(DataHeader);
            SetBossNumber(EncounterCount);
            LoadDoorData(doorData);
            LoadObjectData(creatureData, gameObjectData);
        }

        void OnCreatureCreate(Creature* creature) override
        {
            InstanceScript::OnCreatureCreate(creature);

            switch (creature->GetEntry())
            {
                case NPC_CRUSADER_OUTRO:
                    creature->SetVisible(IsBossDone(DATA_WHITEMANE));
                    break;
                case NPC_SCARLET_JUDICATOR:
                    if (creature->GetPositionX() > DrunkJudicatorX)
                        creature->SetFaction(FactionNeutral);
                    break;
                default:
                    break;
            }
        }

        void OnGameObjectCreate(GameObject* go) override
        {
            InstanceScript::OnGameObjectCreate(go);

            if (go->GetEntry() == GO_WHITEMANE_DOOR)
                HandleGameObject(ObjectGuid::Empty, IsBossDone(DATA_WHITEMANE) || IsBossDone(DATA_DURAND), go);
        }

        bool SetBossState(uint32 type, EncounterState state) override
        {
            if (!InstanceScript::SetBossState(type, state))
                return false;

            if (type == DATA_WHITEMANE && state == DONE)
                if (Creature* crusader = GetCreature(DATA_CRUSADER_OUTRO))
                    crusader->SetVisible(true);

            return true;
        }

        void SetData(uint32 type, uint32 data) override
        {
            if (type == DATA_WHITEMANE_DOOR)
                HandleGameObject(DATA_WHITEMANE_DOOR,
                    data || IsBossDone(DATA_WHITEMANE) || IsBossDone(DATA_DURAND));
        }
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_scarlet_monastery_mop_InstanceMapScript(map);
    }
};

void AddSC_instance_scarlet_monastery_mop_dc()
{
    new instance_scarlet_monastery_mop();
}
