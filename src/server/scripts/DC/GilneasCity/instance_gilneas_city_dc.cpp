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

// Gilneas City (map 815): encounter states, the chest of the Harlows and the rain.

#include "Creature.h"
#include "GameObject.h"
#include "InstanceMapScript.h"
#include "InstanceScript.h"
#include "Map.h"
#include "ScriptMgr.h"
#include "Weather.h"
#include "gilneas_city_dc.h"

namespace GilneasCityDC
{
ObjectData const creatureData[] =
{
    { NPC_CELIA,    DATA_CELIA    },
    { NPC_MORTIMER, DATA_MORTIMER },
    { NPC_GENN,     DATA_GENN     },
    { 0,            0             }
};

ObjectData const gameObjectData[] =
{
    { GO_HARLOW_FAMILY_CHEST, DATA_CHEST },
    { 0,                      0          }
};

float const RainGrade = 0.6f;
}

class instance_gilneas_city_dc : public InstanceMapScript
{
public:
    instance_gilneas_city_dc() : InstanceMapScript(GilneasCityDCScriptName, GilneasCityDC::MapGilneasCity) { }

    struct instance_gilneas_city_dc_InstanceMapScript : public InstanceScript
    {
        instance_gilneas_city_dc_InstanceMapScript(Map* map) : InstanceScript(map)
        {
            SetHeaders(GilneasCityDC::SaveHeader);
            SetBossNumber(GilneasCityDC::EncounterCount);
            LoadObjectData(GilneasCityDC::creatureData, GilneasCityDC::gameObjectData);

            // The five side bosses have no BossAI that would take their state out of "to be decided",
            // and the first change from there is not saved. Done late, so that a saved instance is
            // loaded before anything is written.
            scheduler.Schedule(1s, [this](TaskContext /*context*/)
            {
                for (uint32 id = GilneasCityDC::DATA_HOLTZ; id <= GilneasCityDC::DATA_GREYSTONE; ++id)
                    if (GetBossState(id) == TO_BE_DECIDED)
                        InstanceScript::SetBossState(id, NOT_STARTED);

                instance->SetZoneWeather(GilneasCityDC::ZoneGilneasCity, WEATHER_STATE_MEDIUM_RAIN,
                    GilneasCityDC::RainGrade);
            });
        }

        void OnGameObjectCreate(GameObject* go) override
        {
            InstanceScript::OnGameObjectCreate(go);

            if (go->GetEntry() == GilneasCityDC::GO_HARLOW_FAMILY_CHEST)
                UpdateChest(go);
        }

        void OnUnitDeath(Unit* unit) override
        {
            InstanceScript::OnUnitDeath(unit);

            Creature* creature = unit ? unit->ToCreature() : nullptr;
            if (!creature)
                return;

            switch (creature->GetEntry())
            {
                case GilneasCityDC::NPC_HOLTZ:
                    SetBossState(GilneasCityDC::DATA_HOLTZ, DONE);
                    break;
                case GilneasCityDC::NPC_RAGETOOTH:
                    SetBossState(GilneasCityDC::DATA_RAGETOOTH, DONE);
                    break;
                case GilneasCityDC::NPC_SUTHERLAND:
                    SetBossState(GilneasCityDC::DATA_SUTHERLAND, DONE);
                    break;
                case GilneasCityDC::NPC_BLACKCOWL:
                    SetBossState(GilneasCityDC::DATA_BLACKCOWL, DONE);
                    break;
                case GilneasCityDC::NPC_GREYSTONE:
                    SetBossState(GilneasCityDC::DATA_GREYSTONE, DONE);
                    break;
                default:
                    break;
            }
        }

        bool SetBossState(uint32 id, EncounterState state) override
        {
            if (!InstanceScript::SetBossState(id, state))
                return false;

            if (state == DONE && (id == GilneasCityDC::DATA_CELIA || id == GilneasCityDC::DATA_MORTIMER))
                if (GameObject* chest = GetGameObject(GilneasCityDC::DATA_CHEST))
                    UpdateChest(chest);

            return true;
        }

    private:
        // The chest is spawned locked. It opens when both Harlows are dead.
        void UpdateChest(GameObject* chest)
        {
            if (GetBossState(GilneasCityDC::DATA_CELIA) == DONE && GetBossState(GilneasCityDC::DATA_MORTIMER) == DONE)
                chest->RemoveGameObjectFlag(GO_FLAG_NOT_SELECTABLE);
            else
                chest->SetGameObjectFlag(GO_FLAG_NOT_SELECTABLE);
        }
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_gilneas_city_dc_InstanceMapScript(map);
    }
};

void AddSC_instance_gilneas_city_dc()
{
    new instance_gilneas_city_dc();
}
