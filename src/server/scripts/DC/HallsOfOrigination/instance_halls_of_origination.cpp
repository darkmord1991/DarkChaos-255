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

// DarkChaos downport of the Halls of Origination (map 644) instance script, from CataTC 4.3.4.
// AC deltas vs the source:
//   * Create() / Load() summons          -> done on the first player entering (the map has no grids loaded while the
//                                          save data is read); Anraphet and the four Wardens are not spawned in SQL
//   * SetFarVisible                      -> SetVisibilityDistanceOverride(VisibilityDistanceType::Large)
//   * camel spell click                  -> typed Set/RemoveNpcFlag(UNIT_NPC_FLAG_SPELLCLICK) (Cata wrote the NPC
//                                          flag into the unit flags field)
//   * the Vault of Lights achievement    -> Faster Than the Speed of Light (5296, criteria 63601) is credited here
//                                          when the vault ends less than 5 min after it started (Cata's credit id
//                                          94067, handed out without a spell: no such spell in this client)
//   * the vault state is saved as uint32 (a uint8 streams as a character)
//   * transit devices                    -> always spawned; go_hoo_transit_device (halls_of_origination.cpp) refuses
//                                          to teleport until the boss that opened them in Cata is dead
//   * Trinity::Containers                -> Acore::Containers

#include "Containers.h"
#include "Creature.h"
#include "CreatureAI.h"
#include "CreatureGroups.h"
#include "EventMap.h"
#include "GameObject.h"
#include "InstanceMapScript.h"
#include "InstanceScript.h"
#include "Map.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "TemporarySummon.h"
#include "halls_of_origination.h"
#include <array>

namespace HallsOfOrigination
{
DoorData const doorData[] =
{
    { GO_DOODAD_ULDUM_DOOR_14,         DATA_TEMPLE_GUARDIAN_ANHUUR, DOOR_TYPE_ROOM    },
    { GO_DOODAD_ULDUM_DOOR_15,         DATA_TEMPLE_GUARDIAN_ANHUUR, DOOR_TYPE_PASSAGE },
    { GO_ANHUURS_BRIDGE,               DATA_TEMPLE_GUARDIAN_ANHUUR, DOOR_TYPE_PASSAGE },
    { GO_DOODAD_ULDUM_ELEVATOR_COL01,  DATA_TEMPLE_GUARDIAN_ANHUUR, DOOR_TYPE_PASSAGE },
    { GO_LIFT_GLASS_STAR,              DATA_ANRAPHET,               DOOR_TYPE_PASSAGE },
    { GO_LIFT_GLASS_STAR_2,            DATA_ANRAPHET,               DOOR_TYPE_PASSAGE },
    { 0,                               0,                           DOOR_TYPE_ROOM    }
};

ObjectData const creatureData[] =
{
    { BOSS_TEMPLE_GUARDIAN_ANHUUR,      DATA_TEMPLE_GUARDIAN_ANHUUR },
    { BOSS_EARTHRAGER_PTAH,             DATA_EARTHRAGER_PTAH        },
    { NPC_BRANN_BRONZEBEARD_0,          DATA_BRANN_0                },
    { BOSS_ANRAPHET,                    DATA_ANRAPHET               },
    { BOSS_ISISET,                      DATA_ISISET                 },
    { BOSS_AMMUNAE,                     DATA_AMMUNAE                },
    { BOSS_SETESH,                      DATA_SETESH                 },
    { BOSS_RAJH,                        DATA_RAJH                   },
    { 0,                                0                           } // END
};

ObjectData const gameObjectData[] =
{
    { GO_DOODAD_ULDUM_DOOR_15,          DATA_ANHUUR_DOOR                    },
    { GO_VAULT_OF_LIGHTS_ENTRANCE_DOOR, DATA_VAULT_OF_LIGHTS_ENTRANCE_DOOR  },
    { GO_DOODAD_ULDUM_LIGHTMACHINE_01,  DATA_LIGHT_MACHINE_1                },
    { GO_DOODAD_ULDUM_LIGHTMACHINE_02,  DATA_LIGHT_MACHINE_2                },
    { GO_DOODAD_ULDUM_LIGHTMACHINE_03,  DATA_LIGHT_MACHINE_3                },
    { GO_DOODAD_ULDUM_LIGHTMACHINE_04,  DATA_LIGHT_MACHINE_4                },
    { GO_DOODAD_ULDUM_LASERBEAMS_01,    DATA_LASER_BEAMS_1                  },
    { GO_DOODAD_ULDUM_LASERBEAMS01,     DATA_LASER_BEAMS_2                  },
    { GO_DOODAD_ULDUM_LASERBEAMS_03,    DATA_LASER_BEAMS_3                  },
    { GO_DOODAD_ULDUM_LASERBEAMS_02,    DATA_LASER_BEAMS_4                  },
    { GO_SUN_MIRROR,                    DATA_SUN_MIRROR                     },
    { GO_VAULT_OF_LIGHTS_BOSS_DOOR,     DATA_VAULT_OF_LIGHTS_BOSS_DOOR      },
    { GO_LIFT_OF_THE_MAKERS,            DATA_LIFT_OF_THE_MAKERS             },
    { GO_LIFT_OF_THE_MAKERS_UPPER,      DATA_LIFT_OF_THE_MAKERS_UPPER       },
    { 0,                                0                                   } // END
};

enum Events
{
    EVENT_RESPAWN_ANRAPHET = 1,
    // Sequence is important here. Do NOT change the event order.
    EVENT_ACTIVATE_LASER_BEAMS_1,
    EVENT_ACTIVATE_LASER_BEAMS_2,
    EVENT_ACTIVATE_LASER_BEAMS_3,
    EVENT_ACTIVATE_LASER_BEAMS_4,
    EVENT_OPEN_CONTROL_ROOM,
    EVENT_FAIL_VAULTS_OF_LIGHT_ACHIEVEMENT,
    EVENT_LIFT_UPPER_DESCENT
};

// Faster Than the Speed of Light (achievement 5296): a BE_SPELL_TARGET criterion, no spell carries this id
constexpr uint32 ACHIEVEMENT_CREDIT_FASTER_THAN_THE_SPEED_OF_LIGHT = 94067;

constexpr uint8 MAX_VAULT_OF_LIGHTS_WARDEN = 4;

std::array<Position, MAX_VAULT_OF_LIGHTS_WARDEN> const VaultOfLightsWardenPositions =
{
    Position(-329.96182f, 246.30208f, 89.21011f, 1.5707964f), // Bottom Right
    Position(-329.72745f, 481.14236f, 89.21011f, 4.712389f),  // Bottom Left
    Position(-223.04861f, 243.16145f, 89.21015f, 1.5882496f), // Top Right
    Position(-223.26042f, 488.22223f, 89.21015f, 4.712389f)   // Top Left
};

class instance_halls_of_origination : public InstanceMapScript
{
public:
    instance_halls_of_origination() : InstanceMapScript(HoOScriptName, MapHallsOfOrigination) { }

    struct instance_halls_of_origination_InstanceMapScript : public InstanceScript
    {
        instance_halls_of_origination_InstanceMapScript(Map* map) : InstanceScript(map)
        {
            SetHeaders(DataHeader);
            SetBossNumber(EncounterCount);
            LoadDoorData(doorData);
            LoadObjectData(creatureData, gameObjectData);
            _vaultOfLightState = NOT_STARTED;
            _vaultCreaturesSummoned = false;
            _vaultOfLightsTooSlow = false;
            _liftUpperDescentPending = false;
        }

        void OnPlayerEnter(Player* player) override
        {
            InstanceScript::OnPlayerEnter(player);

            if (_vaultCreaturesSummoned)
                return;

            _vaultCreaturesSummoned = true;
            if (_vaultOfLightState != DONE)
            {
                SummonIdleAnraphet();
                SetupVaultOfLightsWarden();
            }
            else if (GetBossState(DATA_ANRAPHET) != DONE)
                instance->SummonCreature(BOSS_ANRAPHET, AnraphetRespawnPos);
        }

        void OnGameObjectCreate(GameObject* go) override
        {
            InstanceScript::OnGameObjectCreate(go);

            switch (go->GetEntry())
            {
                case GO_VAULT_OF_LIGHTS_ENTRANCE_DOOR:
                    if (_vaultOfLightState != NOT_STARTED)
                        go->SetGoState(GO_STATE_ACTIVE);
                    break;
                case GO_DOODAD_ULDUM_LASERBEAMS01:
                case GO_DOODAD_ULDUM_LASERBEAMS_01:
                case GO_DOODAD_ULDUM_LASERBEAMS_02:
                case GO_DOODAD_ULDUM_LASERBEAMS_03:
                case GO_DOODAD_ULDUM_LIGHTMACHINE_01:
                case GO_DOODAD_ULDUM_LIGHTMACHINE_02:
                case GO_DOODAD_ULDUM_LIGHTMACHINE_03:
                case GO_DOODAD_ULDUM_LIGHTMACHINE_04:
                case GO_SUN_MIRROR:
                case GO_VAULT_OF_LIGHTS_BOSS_DOOR:
                    go->SetVisibilityDistanceOverride(VisibilityDistanceType::Large);
                    if (_vaultOfLightState == DONE)
                        go->SetGoState(GO_STATE_ACTIVE);
                    break;
                case GO_ULDUM_TEMPLE:
                case GO_REORIGINATION_MECHANISM_1:
                case GO_REORIGINATION_MECHANISM_2:
                case GO_REORIGINATION_MECHANISM_3:
                case GO_REORIGINATION_MECHANISM_4:
                case GO_REORIGINATION_MECHANISM_5:
                    go->SetGoState(GO_STATE_ACTIVE);
                    break;
                case GO_BEACON_OF_LIGHT_NORMAL_1:
                case GO_BEACON_OF_LIGHT_NORMAL_2:
                case GO_BEACON_OF_LIGHT_HEROIC_1:
                case GO_BEACON_OF_LIGHT_HEROIC_2:
                    _anhuurEncounterGUIDs.insert(go->GetGUID());
                    break;
                default:
                    break;
            }
        }

        void OnCreatureCreate(Creature* creature) override
        {
            InstanceScript::OnCreatureCreate(creature);

            switch (creature->GetEntry())
            {
                case NPC_HOO_CAMEL:
                    _hooCamelGUIDs.insert(creature->GetGUID());
                    if (GetBossState(DATA_EARTHRAGER_PTAH) == IN_PROGRESS)
                        creature->RemoveNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
                    else
                        creature->SetNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
                    break;
                case NPC_BEETLE_STALKER:
                    _beetleStalkerGUIDs.insert(creature->GetGUID());
                    break;
                case NPC_DUSTBONE_HORROR:
                case NPC_JEWELED_SCARAB:
                    if (Creature* ptah = GetCreature(DATA_EARTHRAGER_PTAH))
                        if (ptah->IsAIEnabled)
                            ptah->AI()->JustSummoned(creature);
                    break;
                case BOSS_ANRAPHET:
                case NPC_BRANN_BRONZEBEARD_0:
                case NPC_FIRE_WARDEN:
                case NPC_EARTH_WARDEN:
                case NPC_WATER_WARDEN:
                case NPC_AIR_WARDEN:
                    creature->SetVisibilityDistanceOverride(VisibilityDistanceType::Large);
                    break;
                case NPC_STONE_TROGG_PILLAGER:
                case NPC_STONE_TROGG_BRUTE:
                case NPC_STONE_TROGG_ROCK_FLINGER:
                    // Delayed: a creature cannot despawn while it is being added to the map
                    if (_vaultOfLightState == DONE)
                        creature->DespawnOrUnsummon(100ms, Seconds(DAY));
                    creature->SetVisibilityDistanceOverride(VisibilityDistanceType::Large);
                    break;
                case NPC_SPATIAL_FLUX_TRASH:
                case NPC_SPATIAL_ANOMALY:
                case NPC_FLUX_ANIMATOR:
                case NPC_STAR_SHARD:
                    // Creature::AddToWorld has already joined the creature to its formation
                    if (creature->GetFormation())
                        _isisetTrashGUIDs.insert(creature->GetGUID());
                    break;
                case NPC_ALPHA_BEAM:
                    if (Creature* anraphet = GetCreature(DATA_ANRAPHET))
                        if (anraphet->IsAIEnabled)
                            anraphet->AI()->JustSummoned(creature);
                    break;
                case NPC_CAVE_IN_STALKER:
                    _anhuurEncounterGUIDs.insert(creature->GetGUID());
                    if (creature->GetPositionZ() <= 70.0f)
                        _caveInStalkerGUIDs.insert(creature->GetGUID());
                    break;
                case NPC_PIT_VIPER:
                    _anhuurEncounterGUIDs.insert(creature->GetGUID());
                    break;
                default:
                    break;
            }
        }

        void SetData(uint32 data, uint32 value) override
        {
            switch (data)
            {
                case DATA_HANDLE_SHIELD_VISUAL:
                    if (value != IN_PROGRESS)
                        break;
                    for (ObjectGuid const& guid : _caveInStalkerGUIDs)
                        if (Creature* stalker = instance->GetCreature(guid))
                            stalker->CastSpell(stalker, stalker->GetPositionX() > -640.0f ? SPELL_SHIELD_VISUAL_LEFT
                                : SPELL_SHIELD_VISUAL_RIGHT, true);
                    break;
                case DATA_HANDLE_BEAM_OF_LIGHT:
                    for (ObjectGuid const& guid : _caveInStalkerGUIDs)
                    {
                        Creature* stalker = instance->GetCreature(guid);
                        if (!stalker)
                            continue;

                        if (value == IN_PROGRESS)
                            stalker->CastSpell(stalker, stalker->GetPositionX() > -640.0f ? SPELL_BEAM_OF_LIGHT_LEFT
                                : SPELL_BEAM_OF_LIGHT_RIGHT, true);
                        else
                            stalker->RemoveAllAuras();
                    }
                    break;
                case DATA_SUMMON_SANDSTORM_ADDS:
                    for (ObjectGuid const& guid : _beetleStalkerGUIDs)
                    {
                        Creature* beetleStalker = instance->GetCreature(guid);
                        if (!beetleStalker)
                            continue;

                        // the two stalkers in the middle summon the Dustbone Horrors
                        if (-400.f < beetleStalker->GetPositionY() && beetleStalker->GetPositionY() < -390.f)
                            beetleStalker->CastSpell(beetleStalker, SPELL_SUMMON_DUSTBONE_HORROR);
                        else
                            beetleStalker->CastSpell(beetleStalker, SPELL_BEETLE_BURROW);
                    }
                    break;
                case DATA_VAULT_OF_LIGHTS:
                {
                    uint32 const previousState = _vaultOfLightState;
                    _vaultOfLightState = value;
                    if (value == IN_PROGRESS)
                    {
                        _vaultOfLightsTooSlow = false;
                        if (GameObject* door = GetGameObject(DATA_VAULT_OF_LIGHTS_ENTRANCE_DOOR))
                            door->SetGoState(GO_STATE_ACTIVE);
                        _events.ScheduleEvent(EVENT_FAIL_VAULTS_OF_LIGHT_ACHIEVEMENT, 5min);
                    }
                    else if (value == DONE)
                    {
                        _events.ScheduleEvent(EVENT_OPEN_CONTROL_ROOM, 8s);
                        _events.CancelEvent(EVENT_FAIL_VAULTS_OF_LIGHT_ACHIEVEMENT);
                        // Only a vault that ran here: a DONE state read back from the save data credits nobody
                        if (previousState == IN_PROGRESS && !_vaultOfLightsTooSlow)
                            DoUpdateAchievementCriteria(ACHIEVEMENT_CRITERIA_TYPE_BE_SPELL_TARGET,
                                ACHIEVEMENT_CREDIT_FASTER_THAN_THE_SPEED_OF_LIGHT);
                        SaveToDB();
                    }
                    break;
                }
                case DATA_LIFT_UPPER_DESCENT:
                    // The lower car has just left the middle stop: the upper car follows after a head start
                    _liftUpperDescentPending = true;
                    _events.ScheduleEvent(EVENT_LIFT_UPPER_DESCENT, Milliseconds(LiftUpperDescentDelayMs));
                    break;
                case DATA_WARDEN_1_DIED:
                case DATA_WARDEN_2_DIED:
                case DATA_WARDEN_3_DIED:
                case DATA_WARDEN_4_DIED:
                    if (value == DONE)
                    {
                        ActivateLightMachine(data - DATA_WARDEN_1_DIED);
                        if (Creature* brann = GetCreature(DATA_BRANN_0))
                            if (brann->IsAIEnabled)
                                brann->AI()->SetData(data, value);
                    }
                    break;
                default:
                    break;
            }
        }

        uint32 GetData(uint32 data) const override
        {
            if (data == DATA_VAULT_OF_LIGHTS)
                return _vaultOfLightState;
            if (data == DATA_LIFT_UPPER_DESCENT)
                return _liftUpperDescentPending ? 1 : 0;

            return 0;
        }

        bool SetBossState(uint32 type, EncounterState state) override
        {
            if (!InstanceScript::SetBossState(type, state))
                return false;

            switch (type)
            {
                case DATA_TEMPLE_GUARDIAN_ANHUUR:
                    if (state == FAIL || state == DONE)
                    {
                        for (ObjectGuid const& guid : _anhuurEncounterGUIDs)
                        {
                            if (guid.IsGameObject())
                            {
                                if (GameObject* go = instance->GetGameObject(guid))
                                    go->DespawnOrUnsummon(0ms, state == FAIL ? 5s : 0s);
                            }
                            else if (Creature* creature = instance->GetCreature(guid))
                                creature->DespawnOrUnsummon(0ms, state == FAIL ? 30s : 0s);
                        }
                        _anhuurEncounterGUIDs.clear();
                    }
                    break;
                case DATA_EARTHRAGER_PTAH:
                    for (ObjectGuid const& guid : _hooCamelGUIDs)
                    {
                        Creature* camel = instance->GetCreature(guid);
                        if (!camel)
                            continue;

                        // Camels cannot be mounted during the boss fight
                        if (state == IN_PROGRESS)
                            camel->RemoveNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
                        else
                            camel->SetNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
                    }

                    if (state != IN_PROGRESS)
                        for (ObjectGuid const& guid : _beetleStalkerGUIDs)
                            if (Creature* beetleStalker = instance->GetCreature(guid))
                                beetleStalker->RemoveAllAuras();
                    break;
                case DATA_ANRAPHET:
                    if (state == FAIL)
                        _events.ScheduleEvent(EVENT_RESPAWN_ANRAPHET, 30s);
                    break;
                default:
                    break;
            }

            return true;
        }

        void OnUnitDeath(Unit* unit) override
        {
            Creature* creature = unit->ToCreature();
            if (!creature)
                return;

            switch (creature->GetEntry())
            {
                case NPC_DUSTBONE_HORROR:
                case NPC_JEWELED_SCARAB:
                    if (Creature* ptah = GetCreature(DATA_EARTHRAGER_PTAH))
                        if (ptah->IsAIEnabled)
                            ptah->AI()->DoAction(ACTION_PTAH_ADD_DIED);
                    break;
                case NPC_SPATIAL_ANOMALY:
                case NPC_FLUX_ANIMATOR:
                case NPC_STAR_SHARD:
                {
                    CreatureGroup* group = creature->GetFormation();
                    if (!group)
                        return;

                    // Once the whole formation is dead, its leader (a Spatial Flux) goes too
                    for (ObjectGuid const& guid : _isisetTrashGUIDs)
                        if (Creature* member = instance->GetCreature(guid))
                            if (member->GetEntry() != NPC_SPATIAL_FLUX_TRASH && member->IsAlive()
                                && member->GetFormation() && member->GetFormation()->GetId() == group->GetId())
                                return;

                    if (Creature* leader = group->GetLeader())
                        leader->DespawnOrUnsummon();
                    break;
                }
                default:
                    break;
            }
        }

        void Update(uint32 diff) override
        {
            _events.Update(diff);

            while (uint32 eventId = _events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_RESPAWN_ANRAPHET:
                        instance->SummonCreature(BOSS_ANRAPHET, AnraphetRespawnPos);
                        break;
                    case EVENT_ACTIVATE_LASER_BEAMS_1:
                    case EVENT_ACTIVATE_LASER_BEAMS_2:
                    case EVENT_ACTIVATE_LASER_BEAMS_3:
                    case EVENT_ACTIVATE_LASER_BEAMS_4:
                    {
                        uint32 const beamsData = DATA_LASER_BEAMS_1 + eventId - EVENT_ACTIVATE_LASER_BEAMS_1;
                        if (GameObject* beams = GetGameObject(beamsData))
                            beams->SetGoState(GO_STATE_ACTIVE);
                        break;
                    }
                    case EVENT_OPEN_CONTROL_ROOM:
                        if (GameObject* bossDoor = GetGameObject(DATA_VAULT_OF_LIGHTS_BOSS_DOOR))
                            bossDoor->SetGoState(GO_STATE_ACTIVE);
                        if (GameObject* sunMirror = GetGameObject(DATA_SUN_MIRROR))
                            sunMirror->SetGoState(GO_STATE_ACTIVE);
                        if (Creature* anraphet = GetCreature(DATA_ANRAPHET))
                            if (anraphet->IsAIEnabled)
                                anraphet->AI()->DoAction(ACTION_ANRAPHET_INTRO);
                        break;
                    case EVENT_FAIL_VAULTS_OF_LIGHT_ACHIEVEMENT:
                        _vaultOfLightsTooSlow = true;
                        DoUpdateWorldState(WORLD_STATE_ID_FASTER_THAN_THE_SPEED_OF_LIGHT, 1);
                        break;
                    case EVENT_LIFT_UPPER_DESCENT:
                        _liftUpperDescentPending = false;
                        if (GameObject* upper = GetGameObject(DATA_LIFT_OF_THE_MAKERS_UPPER))
                            if (upper->IsStaticTransport() && upper->GetGoState() == GO_STATE_ACTIVE)
                                upper->SetGoState(GO_STATE_READY);
                        break;
                    default:
                        break;
                }
            }
        }

        void WriteSaveDataMore(std::ostringstream& data) override
        {
            data << _vaultOfLightState << ' ';
        }

        void ReadSaveDataMore(std::istringstream& data) override
        {
            uint32 state = NOT_STARTED;
            data >> state;
            // an interrupted vault event starts over
            _vaultOfLightState = state == DONE ? DONE : NOT_STARTED;
        }

    private:
        void SummonIdleAnraphet()
        {
            if (Creature* anraphet = instance->SummonCreature(BOSS_ANRAPHET, AnraphetSpawnPos))
            {
                anraphet->SetUnitFlag(UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_NOT_SELECTABLE);
                anraphet->SetReactState(REACT_PASSIVE);
            }
        }

        void SetupVaultOfLightsWarden()
        {
            if (GetBossState(DATA_ANRAPHET) == DONE)
                return;

            std::array<uint32, MAX_VAULT_OF_LIGHTS_WARDEN> wardenEntries =
            {
                NPC_FIRE_WARDEN,
                NPC_EARTH_WARDEN,
                NPC_WATER_WARDEN,
                NPC_AIR_WARDEN
            };

            // Wardens are randomized on each reset
            Acore::Containers::RandomShuffle(wardenEntries);

            for (uint8 i = 0; i < MAX_VAULT_OF_LIGHTS_WARDEN; ++i)
                if (Creature* warden = instance->SummonCreature(wardenEntries[i], VaultOfLightsWardenPositions[i]))
                    if (warden->IsAIEnabled)
                        warden->AI()->SetData(DATA_WARDEN_NUMBER, i);
        }

        void ActivateLightMachine(uint8 number)
        {
            if (GameObject* lightMachine = GetGameObject(DATA_LIGHT_MACHINE_1 + number))
                lightMachine->SetGoState(GO_STATE_ACTIVE);

            _events.ScheduleEvent(EVENT_ACTIVATE_LASER_BEAMS_1 + number, 9s);
        }

        EventMap _events;
        GuidSet _hooCamelGUIDs;
        GuidSet _isisetTrashGUIDs;
        GuidSet _caveInStalkerGUIDs;
        GuidSet _anhuurEncounterGUIDs;
        GuidSet _beetleStalkerGUIDs;
        uint32 _vaultOfLightState;
        bool _vaultCreaturesSummoned;
        bool _vaultOfLightsTooSlow;
        bool _liftUpperDescentPending;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_halls_of_origination_InstanceMapScript(map);
    }
};
}

void AddSC_instance_halls_of_origination()
{
    using namespace HallsOfOrigination;
    new instance_halls_of_origination();
}
