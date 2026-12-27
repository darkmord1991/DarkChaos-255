/*
 * This file is part of the AzerothCore Project. See AUTHORS file for
 * Copyright information.
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU Affero General Public License as published by the
 * Free Software Foundation; either version 3 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License
 * for more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

// Scarlet Citadel (map 816) -- instance script.
//
// Five encounters. The building has no doors, so nothing keeps a group from walking to the cathedral first. High
// General Abbendis therefore cannot be attacked before Daelus, Ardaeus and Mariella are dead; Darkcaller Rayn is
// optional.

#include "Creature.h"
#include "CreatureAI.h"
#include "InstanceMapScript.h"
#include "InstanceScript.h"
#include "Map.h"
#include "ScriptMgr.h"
#include "scarlet_citadel_dc.h"

using namespace ScarletCitadelDC;

namespace
{
ObjectData const creatureData[] =
{
    { NPC_ABBENDIS, DATA_ABBENDIS },
    { 0,            0             }
};
}

class instance_scarlet_citadel_dc : public InstanceMapScript
{
public:
    instance_scarlet_citadel_dc() : InstanceMapScript(ScarletCitadelScriptName, MapScarletCitadel) { }

    struct instance_scarlet_citadel_dc_InstanceMapScript : public InstanceScript
    {
        instance_scarlet_citadel_dc_InstanceMapScript(Map* map) : InstanceScript(map)
        {
            SetHeaders(ScarletCitadelDataHeader);
            SetBossNumber(EncounterCount);
            LoadObjectData(creatureData, nullptr);
        }

        // False while a saved instance loads: Abbendis then asks GetData herself when she appears.
        bool SetBossState(uint32 type, EncounterState state) override
        {
            if (!InstanceScript::SetBossState(type, state))
                return false;

            bool const isCaptain = type == DATA_DAELUS || type == DATA_ARDAEUS || type == DATA_MARIELLA;
            if (state == DONE && isCaptain && GetData(DATA_CAPTAINS_DOWN))
                if (Creature* abbendis = GetCreature(DATA_ABBENDIS))
                    if (abbendis->IsAlive())
                        abbendis->AI()->DoAction(ACTION_CAPTAINS_DOWN);

            return true;
        }

        uint32 GetData(uint32 type) const override
        {
            if (type == DATA_CAPTAINS_DOWN)
                return IsBossDone(DATA_DAELUS) && IsBossDone(DATA_ARDAEUS) && IsBossDone(DATA_MARIELLA);

            return 0;
        }
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_scarlet_citadel_dc_InstanceMapScript(map);
    }
};

void AddSC_instance_scarlet_citadel_dc()
{
    new instance_scarlet_citadel_dc();
}
