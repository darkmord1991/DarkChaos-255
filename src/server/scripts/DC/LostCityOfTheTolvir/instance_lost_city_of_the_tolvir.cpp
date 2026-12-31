/*
 * This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

// DarkChaos downport of the Lost City of the Tol'vir (map 755) instance script, from CataTC 4.3.4.
// AC deltas vs the source:
//   * raw NPC-flag field writes         -> typed SetNpcFlag(...)
//   * GameObject::SetFarVisible         -> SetVisibilityDistanceOverride(VisibilityDistanceType::Large)
//   * Siamat's platform                 -> static map geometry since 2026-12-13: the ADT's MODF flag 0x1
//                                          ("destroyable", skipped by the 3.3.5 client and vmap4_extractor)
//                                          is cleared, so the WMO has collision and navmesh, and GO 205365
//                                          is no longer spawned (it would draw the building twice). The
//                                          OnGameObjectCreate branch for it stays but never runs. It is
//                                          never destroyed: Cata's DestructibleModelData has no 3.3.5
//                                          counterpart.
//   * Load(): weather + wind tunnels     -> done on the first player entering (the map has no grids loaded
//                                          while the save data is read)
//   * Trinity::Containers                -> Acore::Containers
//   * Wind tunnels                       -> also a proximity ride run here (EVENT_CHECK_WIND_TUNNELS): Slipstream
//                                          85016 is a Cata spline ride, so a living player who steps into a usable
//                                          wind tunnel (4 yd 2D / 6 yd height) goes to the platform landing nearer
//                                          that tunnel. Bots never click a spellclick vehicle, so this is also
//                                          their way up. The click ride stays (npc_lct_wind_tunnel), with a fallback.

#include "AreaBoundary.h"
#include "Containers.h"
#include "Creature.h"
#include "CreatureAI.h"
#include "EventMap.h"
#include "GameObject.h"
#include "InstanceMapScript.h"
#include "InstanceScript.h"
#include "Map.h"
#include "Player.h"
#include "PlayerMovementMgr.h"
#include "ScriptMgr.h"
#include "TemporarySummon.h"
#include "Weather.h"
#include "lost_city_of_the_tolvir.h"

namespace LostCityOfTheTolvir
{
enum TimedEvents
{
    EVENT_SPAWN_AUGH = 1,
    EVENT_CHECK_WIND_TUNNELS
};

enum SummonGroups
{
    SUMMON_GROUP_WIND_TUNNEL = 0
};

enum Actions
{
    // Lockmaw and Augh
    ACTION_AUGH_INTRO       = 1,
    ACTION_AUGH_ATTACKABLE  = 2,

    // Siamat
    ACTION_UNLEASHED        = 1
};

// Summon group 0's wind tunnels that stand on reachable ground (navmesh probe 2026-12-17 from Husam's court: each is
// on the mesh with a complete path). The sixth, (-11027.7, -1427.97, 5.69), hangs over a sunken court the walkable
// mesh does not reach (closest reachable ground 22 yd off), so it carries by click only.
Position const WindTunnelWalkable[] =
{
    { -10891.5f, -1379.72f, 15.436f   },
    { -10964.9f, -1481.17f, 6.75973f  },
    { -10930.6f, -1302.74f, 2.20204f  },
    { -10998.4f, -1356.15f, 10.8898f  },
    { -10887.7f, -1447.7f,  2.24816f  }
};

float const WindTunnelUseRange = 4.0f;
float const WindTunnelUseHeight = 6.0f;

Position const AughSpawnPos =   { -11058.91f, -1625.342f, -0.1304993f, 4.782202f };
Position const AughHomePos =    { -11062.5f, -1662.39f, 0.7606202f, 0.8028514f };

ObjectData const creatureData[] =
{
    { BOSS_GENERAL_HUSAM,           DATA_GENERAL_HUSAM          },
    { BOSS_LOCKMAW,                 DATA_LOCKMAW                },
    { BOSS_AUGH,                    DATA_AUGH                   },
    { BOSS_HIGH_PROPHET_BARIM,      DATA_HIGH_PROPHET_BARIM     },
    { BOSS_SIAMAT,                  DATA_SIAMAT                 },
    { NPC_BLAZE_OF_THE_HEAVENS,     DATA_BLAZE_OF_THE_HEAVENS   },
    { NPC_HARBINGER_OF_DARKNESS,    DATA_HARBINGER_OF_DARKNESS  },
    { NPC_SERVANT_OF_SIAMAT_1,      DATA_SERVANT_OF_SIAMAT_1    },
    { NPC_SERVANT_OF_SIAMAT_2,      DATA_SERVANT_OF_SIAMAT_2    },
    { NPC_SERVANT_OF_SIAMAT_3,      DATA_SERVANT_OF_SIAMAT_3    },
    { 0,                            0                           } // End
};

ObjectData const gameObjectData[] =
{
    { GO_SIAMATS_PLATFORM,  DATA_SIAMAT_PLATFORM   },
    { 0,                    0                      } // End
};

BossBoundaryData const boundaries =
{
    { DATA_SIAMAT,          new CircleBoundary(Position(-10948.60f, -1400.09f), 54.0f) },
    { DATA_LOCKMAW,         new CircleBoundary(Position(-11040.49f, -1643.47f), 80.0f) },
    { DATA_AUGH,            new CircleBoundary(Position(-11040.49f, -1643.47f), 80.0f) },
    { DATA_GENERAL_HUSAM,   new CircleBoundary(Position(-10872.05f, -1367.73f), 80.0f) },
};

class instance_lost_city_of_the_tolvir : public InstanceMapScript
{
public:
    instance_lost_city_of_the_tolvir() : InstanceMapScript(LCTScriptName, MapLostCity) { }

    struct instance_lost_city_of_the_tolvir_InstanceMapScript : public InstanceScript
    {
        instance_lost_city_of_the_tolvir_InstanceMapScript(Map* map) : InstanceScript(map)
        {
            SetHeaders(DataHeader);
            SetBossNumber(EncounterCount);
            LoadObjectData(creatureData, gameObjectData);
            LoadBossBoundaries(boundaries);
            _heroicAughSpawned = false;
            _windTunnelsSummoned = false;
        }

        void OnPlayerEnter(Player* /*player*/) override
        {
            if (IsSiamatEnabled() && GetBossState(DATA_SIAMAT) != DONE)
                UnleashSiamatArea();
        }

        void OnCreatureCreate(Creature* creature) override
        {
            InstanceScript::OnCreatureCreate(creature);

            switch (creature->GetEntry())
            {
                case NPC_ADD_STALKER:
                    _addStalkerGUIDs.push_back(creature->GetGUID());
                    break;
                case NPC_WIND_TUNNEL:
                    creature->SetNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
                    break;
                case NPC_REPENTANCE:
                case NPC_SOUL_FRAGMENT:
                    if (Creature* barim = GetCreature(DATA_HIGH_PROPHET_BARIM))
                        if (barim->IsAIEnabled)
                            barim->AI()->JustSummoned(creature);
                    break;
                case NPC_TOLVIR_LAND_MINE:
                    if (Creature* husam = GetCreature(DATA_GENERAL_HUSAM))
                        if (husam->IsAIEnabled)
                            husam->AI()->JustSummoned(creature);
                    break;
                case NPC_MINION_OF_SIAMAT_STORM:
                    if (Creature* siamat = GetCreature(DATA_SIAMAT))
                        if (siamat->IsAIEnabled)
                            siamat->AI()->JustSummoned(creature);
                    break;
                default:
                    break;
            }
        }

        void OnGameObjectCreate(GameObject* go) override
        {
            InstanceScript::OnGameObjectCreate(go);

            if (go->GetEntry() == GO_SIAMATS_PLATFORM)
            {
                go->setActive(true);
                go->SetVisibilityDistanceOverride(VisibilityDistanceType::Large);
                go->EnableCollision(true);
            }
        }

        bool SetBossState(uint32 type, EncounterState state) override
        {
            if (!InstanceScript::SetBossState(type, state))
                return false;

            switch (type)
            {
                case DATA_LOCKMAW:
                    if (!instance->IsHeroic() && state == DONE)
                        SetBossState(DATA_LOCKMAW_AND_AUGH, DONE);
                    else if (instance->IsHeroic() && state == DONE && !_heroicAughSpawned)
                        _events.ScheduleEvent(EVENT_SPAWN_AUGH, 4s);
                    break;
                case DATA_AUGH: // Augh is summoned, so his respawn is handled here
                    if (state == DONE)
                        SetBossState(DATA_LOCKMAW_AND_AUGH, DONE);
                    else if (state == FAIL)
                        _events.ScheduleEvent(EVENT_SPAWN_AUGH, 30s);
                    break;
                case DATA_GENERAL_HUSAM:
                case DATA_LOCKMAW_AND_AUGH:
                case DATA_HIGH_PROPHET_BARIM:
                    if (state == DONE && IsSiamatEnabled())
                    {
                        if (Creature* siamat = GetCreature(DATA_SIAMAT))
                            if (siamat->IsAIEnabled)
                                siamat->AI()->DoAction(ACTION_UNLEASHED);

                        UnleashSiamatArea();
                    }
                    break;
                case DATA_SIAMAT:
                    if (state == DONE)
                        instance->SetZoneWeather(ZONE_ID_LOST_CITY, WEATHER_STATE_FOG, 0.0f);
                    break;
                default:
                    break;
            }
            return true;
        }

        void SetData(uint32 data, uint32 value) override
        {
            if (data != DATA_LOCKMAW_COMBAT_ASSISTANCE || _addStalkerGUIDs.empty())
                return;

            switch (value)
            {
                case ASSISTANCE_SUMMON_AUGH_DART:
                    if (Creature* stalker = GetRandomAddStalker())
                        stalker->CastSpell(stalker, SPELL_SUMMON_AUGH_DART);
                    break;
                case ASSISTANCE_SUMMON_AUGH_WHIRLWIND:
                    if (Creature* stalker = GetRandomAddStalker())
                        stalker->CastSpell(stalker, SPELL_SUMMON_AUGH_WHIRLWIND);
                    break;
                case ASSISTANCE_SUMMON_CROCOLISKS:
                {
                    GuidVector tempList = _addStalkerGUIDs;
                    Acore::Containers::RandomResize(tempList, 4);
                    for (ObjectGuid const& guid : tempList)
                        if (Creature* stalker = instance->GetCreature(guid))
                            stalker->CastSpell(stalker, SPELL_SUMMON_CROCOLISK);
                    break;
                }
                default:
                    break;
            }
        }

        uint32 GetData(uint32 type) const override
        {
            if (type == DATA_SIAMAT_ENABLED)
                return IsSiamatEnabled() ? 1 : 0;

            return 0;
        }

        void Update(uint32 diff) override
        {
            _events.Update(diff);

            while (uint32 eventId = _events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_SPAWN_AUGH:
                        SpawnAugh();
                        break;
                    case EVENT_CHECK_WIND_TUNNELS:
                        CheckWindTunnels();
                        _events.Repeat(500ms);
                        break;
                    default:
                        break;
                }
            }
        }

    private:
        EventMap _events;
        bool _heroicAughSpawned;
        bool _windTunnelsSummoned;
        GuidVector _addStalkerGUIDs;

        bool IsSiamatEnabled() const
        {
            for (uint32 boss : { DATA_GENERAL_HUSAM, DATA_LOCKMAW_AND_AUGH, DATA_HIGH_PROPHET_BARIM })
                if (GetBossState(boss) != DONE)
                    return false;
            return true;
        }

        void SpawnAugh()
        {
            if (!_heroicAughSpawned)
            {
                if (Creature* augh = instance->SummonCreature(BOSS_AUGH, AughSpawnPos))
                    if (augh->IsAIEnabled)
                        augh->AI()->DoAction(ACTION_AUGH_INTRO);
                _heroicAughSpawned = true;
            }
            else if (Creature* augh = instance->SummonCreature(BOSS_AUGH, AughHomePos))
            {
                if (augh->IsAIEnabled)
                    augh->AI()->DoAction(ACTION_AUGH_ATTACKABLE);
            }
        }

        // A living player standing in a walkable wind tunnel rides it to the nearer platform landing. Riders of a
        // vehicle (the click ride) are left to it.
        void CheckWindTunnels()
        {
            for (auto const& ref : instance->GetPlayers())
            {
                Player* player = ref.GetSource();
                if (!player || !player->IsAlive() || player->GetMovementMgr().IsBeingTeleported() ||
                    player->IsGameMaster() ||
                    player->GetVehicle() || player->IsInFlight())
                    continue;

                for (Position const& tunnel : WindTunnelWalkable)
                {
                    if (player->GetExactDist2d(tunnel.GetPositionX(), tunnel.GetPositionY()) > WindTunnelUseRange ||
                        std::fabs(player->GetPositionZ() - tunnel.GetPositionZ()) > WindTunnelUseHeight)
                        continue;

                    Position const& landing = GetNearestSiamatLanding(tunnel.GetPositionX(), tunnel.GetPositionY());
                    player->NearTeleportTo(landing.GetPositionX(), landing.GetPositionY(), landing.GetPositionZ(),
                        landing.GetOrientation());
                    break;
                }
            }
        }

        Creature* GetRandomAddStalker()
        {
            return instance->GetCreature(Acore::Containers::SelectRandomContainerElement(_addStalkerGUIDs));
        }

        // Rain over the city and the six wind tunnels up to Siamat, once.
        void UnleashSiamatArea()
        {
            if (_windTunnelsSummoned)
                return;

            instance->SetZoneWeather(ZONE_ID_LOST_CITY, WEATHER_STATE_HEAVY_RAIN, 1.0f);
            instance->SummonCreatureGroup(SUMMON_GROUP_WIND_TUNNEL);
            _windTunnelsSummoned = true;
            _events.ScheduleEvent(EVENT_CHECK_WIND_TUNNELS, 500ms);
        }
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_lost_city_of_the_tolvir_InstanceMapScript(map);
    }
};
}

void AddSC_instance_lost_city_of_the_tolvir()
{
    using namespace LostCityOfTheTolvir;
    new instance_lost_city_of_the_tolvir();
}
