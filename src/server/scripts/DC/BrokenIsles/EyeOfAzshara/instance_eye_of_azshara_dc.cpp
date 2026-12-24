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
 * Eye of Azshara (map 1456): the instance.
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/EyeofAzshara/instance_eye_of_azshara.cpp). LegionCore is
 * GPL-2.0-or-later.
 *
 * DC deltas vs LegionCore:
 *   * The weather grows with every dead boss through the map's own weather (rain, more rain, heavy rain, thunder, and
 *     fine weather when the Wrath is dead). Legion swaps the whole sky, which this client cannot do. Its Violent Winds
 *     and the lightning on the way are left out: LegionCore had switched them off too, and a wind that pushes players
 *     does not exist in 3.3.5.
 *   * Lady Hatecoil's Arcanists and the four nagas of the ritual are spawns of the map. Which of them are dead is saved
 *     with the instance, so a group finds the same state when it comes back.
 *   * Bots that are outside when the water closes round King Deepbeard are taken in.
 */

#include "AreaBoundary.h"
#include "InstanceMapScript.h"
#include "Weather.h"
#include "eye_of_azshara_dc.h"

namespace EyeOfAzshara
{
DoorData const doorData[] =
{
    { GO_DEEPBEARD_WATER_1, DATA_DEEPBEARD, DOOR_TYPE_ROOM },
    { GO_DEEPBEARD_WATER_2, DATA_DEEPBEARD, DOOR_TYPE_ROOM },
    { 0,                    0,              DOOR_TYPE_ROOM }
};

ObjectData const creatureData[] =
{
    { NPC_PARJESH,          DATA_PARJESH          },
    { NPC_LADY_HATECOIL,    DATA_HATECOIL         },
    { NPC_DEEPBEARD,        DATA_DEEPBEARD        },
    { NPC_SERPENTRIX,       DATA_SERPENTRIX       },
    { NPC_WRATH_OF_AZSHARA, DATA_WRATH_OF_AZSHARA },
    { NPC_MYSTIC_SSAVEH,    NPC_MYSTIC_SSAVEH     },
    { NPC_RITUALIST_LESHA,  NPC_RITUALIST_LESHA   },
    { NPC_CHANNELER_VARISZ, NPC_CHANNELER_VARISZ  },
    { NPC_BINDER_ASHIOI,    NPC_BINDER_ASHIOI     },
    { NPC_TIDESTONE,        NPC_TIDESTONE         },
    { 0,                    0                     }
};

ObjectData const gameObjectData[] =
{
    { GO_BUBBLE, GO_BUBBLE },
    { 0,         0         }
};

BossBoundaryData const boundaries =
{
    { DATA_PARJESH,    new CircleBoundary(ParjeshCenter, 60.0)                         },
    { DATA_HATECOIL,   new CircleBoundary(HatecoilCenter, 60.0)                        },
    { DATA_DEEPBEARD,  new RectangleBoundary(-3506.0f, -3394.0f, 4104.0f, 4232.0f)      },
    { DATA_SERPENTRIX, new CircleBoundary(SerpentrixCenter, 110.0)                     }
};

uint32 const nagas[] = { NPC_MYSTIC_SSAVEH, NPC_RITUALIST_LESHA, NPC_CHANNELER_VARISZ, NPC_BINDER_ASHIOI };

enum InstanceTexts
{
    SAY_WRANGLER_LANDWALKERS    = 0,
    SAY_ARCANIST_WEAKENS        = 0,
    SAY_ARCANIST_VULNERABLE     = 1,
    SAY_WRATH_STORM_AWAKENS     = 0
};

float const DeepbeardRoom = 74.0f;
Position const DeepbeardInside = { -3452.0f, 4170.0f, 29.2f, 0.98f };
}

using namespace EyeOfAzshara;

class instance_eye_of_azshara : public InstanceMapScript
{
public:
    instance_eye_of_azshara() : InstanceMapScript(EOAScriptName, MapEyeOfAzshara) { }

    struct instance_eye_of_azshara_InstanceMapScript : public InstanceScript
    {
        instance_eye_of_azshara_InstanceMapScript(Map* map) : InstanceScript(map)
        {
            SetHeaders(DataHeader);
            SetBossNumber(EncounterCount);
            SetPersistentDataCount(PERSISTENT_COUNT);
            LoadBossBoundaries(boundaries);
            LoadDoorData(doorData);
            LoadObjectData(creatureData, gameObjectData);

            scheduler.Schedule(2s, [this](TaskContext context)
            {
                LookAfterPlayers();
                context.Repeat(2s);
            });
        }

        void OnCreatureCreate(Creature* creature) override
        {
            InstanceScript::OnCreatureCreate(creature);

            if (creature->GetEntry() == NPC_TIDESTONE)
                creature->SetVisible(GetBossState(DATA_WRATH_OF_AZSHARA) == DONE);
        }

        uint32 GetData(uint32 type) const override
        {
            switch (type)
            {
                case DATA_STORM_AWAKE:
                    return IsStormAwake() ? 1 : 0;
                case DATA_ARCANISTS_DEAD:
                    return GetPersistentData(PERSISTENT_ARCANISTS);
                case DATA_NAGAS_DEAD:
                {
                    uint32 dead = 0;
                    for (uint32 bits = GetPersistentData(PERSISTENT_NAGAS); bits; bits >>= 1)
                        dead += bits & 1;
                    return dead;
                }
                default:
                    return 0;
            }
        }

        void OnUnitDeath(Unit* unit) override
        {
            InstanceScript::OnUnitDeath(unit);

            Creature* creature = unit->ToCreature();
            if (!creature)
                return;

            if (creature->GetEntry() == NPC_HATECOIL_ARCANIST)
            {
                uint32 const dead = GetPersistentData(PERSISTENT_ARCANISTS) + 1;
                StorePersistentData(PERSISTENT_ARCANISTS, dead);
                if (dead == 1)
                    DCLegionFight::SayIfText(creature, SAY_ARCANIST_WEAKENS);
                else if (dead == 2)
                    DCLegionFight::SayIfText(creature, SAY_ARCANIST_VULNERABLE);

                DCLegionFight::SendAction(GetCreature(DATA_HATECOIL), ACTION_ARCANIST_DIED);
                return;
            }

            for (std::size_t slot = 0; slot < std::size(nagas); ++slot)
                if (creature->GetEntry() == nagas[slot])
                {
                    StorePersistentData(PERSISTENT_NAGAS, GetPersistentData(PERSISTENT_NAGAS) | (1u << slot));
                    DCLegionFight::SendAction(GetCreature(DATA_WRATH_OF_AZSHARA), ACTION_NAGA_DIED);
                }
        }

        bool SetBossState(uint32 type, EncounterState state) override
        {
            if (!InstanceScript::SetBossState(type, state))
                return false;

            if (type == DATA_DEEPBEARD && state == IN_PROGRESS)
                scheduler.Schedule(2s, [this](TaskContext /*context*/)
                {
                    if (GetBossState(DATA_DEEPBEARD) == IN_PROGRESS)
                        DCLegionFight::GatherBots(instance, DeepbeardCenter, DeepbeardRoom, 25.0f, DeepbeardInside);
                });

            if (state != DONE)
                return true;

            if (type == DATA_WRATH_OF_AZSHARA)
            {
                if (Creature* tidestone = GetCreature(NPC_TIDESTONE))
                    tidestone->SetVisible(true);
            }
            else if (IsStormAwake())
            {
                if (Creature* wrath = GetCreature(DATA_WRATH_OF_AZSHARA))
                {
                    DCLegionFight::SendAction(wrath, ACTION_STORM_AWAKES);
                    DCLegionFight::SayIfText(wrath, SAY_WRATH_STORM_AWAKENS);
                }

                for (uint32 naga : nagas)
                    DCLegionFight::SendAction(GetCreature(naga), ACTION_STORM_AWAKES);
            }

            _weather = -1;                          // the next look round sets it
            return true;
        }

    private:
        uint32 BossesDead() const
        {
            uint32 dead = 0;
            for (uint32 boss = 0; boss < EncounterCount; ++boss)
                if (GetBossState(boss) == DONE)
                    ++dead;

            return dead;
        }

        bool IsStormAwake() const
        {
            for (uint32 boss : { DATA_PARJESH, DATA_HATECOIL, DATA_DEEPBEARD, DATA_SERPENTRIX })
                if (GetBossState(boss) != DONE)
                    return false;

            return true;
        }

        void LookAfterPlayers()
        {
            std::vector<Player*> const players = DCLegionFight::LivingPlayers(instance);
            if (players.empty())
                return;

            SetWeather();

            // The great bubble that hides the Wrath bursts when the storm awakes.
            if (IsStormAwake())
                if (GameObject* bubble = GetGameObject(GO_BUBBLE))
                    bubble->Delete();

            for (Player* player : players)
                if (player->GetQuestStatus(QUEST_WRATH_OF_AZSHARA) == QUEST_STATUS_INCOMPLETE &&
                    !player->GetReqKillOrCastCurrentCount(QUEST_WRATH_OF_AZSHARA, NPC_CREDIT_ENTERED))
                    player->KilledMonsterCredit(NPC_CREDIT_ENTERED);

            if (_greeted || BossesDead())
                return;

            for (Player* player : players)
                if (Creature* wrangler = player->FindNearestCreature(NPC_HATECOIL_WRANGLER, 60.0f))
                {
                    _greeted = true;
                    DCLegionFight::SayIfText(wrangler, SAY_WRANGLER_LANDWALKERS);
                    return;
                }
        }

        void SetWeather()
        {
            struct Sky
            {
                WeatherState state;
                float grade;
            };

            static Sky const skies[] =
            {
                { WEATHER_STATE_FINE,        0.0f },
                { WEATHER_STATE_LIGHT_RAIN,  0.4f },
                { WEATHER_STATE_MEDIUM_RAIN, 0.6f },
                { WEATHER_STATE_HEAVY_RAIN,  0.8f },
                { WEATHER_STATE_THUNDERS,    1.0f }
            };

            int32 const now = GetBossState(DATA_WRATH_OF_AZSHARA) == DONE ? 0 : int32(BossesDead());
            if (now == _weather)
                return;

            _weather = now;
            instance->SetZoneWeather(ZoneEyeOfAzshara, skies[now].state, skies[now].grade);
        }

        bool _greeted = false;
        int32 _weather = -1;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_eye_of_azshara_InstanceMapScript(map);
    }
};

void AddSC_instance_eye_of_azshara_dc()
{
    new instance_eye_of_azshara();
}
