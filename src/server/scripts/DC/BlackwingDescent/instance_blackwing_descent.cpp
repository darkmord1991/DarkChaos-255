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

// DarkChaos downport of the Cataclysm raid Blackwing Descent (map 669).
// Ported from the TrinityCore-family "CataTC" implementation; adapted to
// AzerothCore 3.3.5a idioms. Notable AC deltas vs the source:
//   * TC InstanceScript::Create()  -> AC InstanceScript::Initialize()
//   * TC Unit::IsAIEnabled()       -> AC bool member Unit::IsAIEnabled
//   * TC RemoveFlag(GAMEOBJECT_FLAGS, ...) -> AC typed RemoveGameObjectFlag(...)
//   * TC GO_STATE_TRANSPORT_ACTIVE  has no 3.3.5 equivalent (see EVENT_RAISE_ELEVATOR TODO)
//   * A raid of bots alone (LeadBots) cannot use the lift, talk to Finkle, ring the bell, touch the orb or walk on
//     Nefarian's platform (no path mesh): the script does these things for them. boss_magmaw.cpp throws the hooks and
//     boss_atramedes.cpp strikes the shields. With a person in the raid nothing changes.

#include "Creature.h"
#include "EventMap.h"
#include "GameObject.h"
#include "GameObjectAI.h"
#include "InstanceScript.h"
#include "Map.h"
#include "Player.h"
#include "PlayerMovementMgr.h"
#include "ScriptMgr.h"
#include "SpellAuras.h"
#include "TemporarySummon.h"
#include "WorldSession.h"
#include "blackwing_descent.h"

namespace BlackwingDescent
{
ObjectData const creatureData[] =
{
    { BOSS_MAGMAW,                              DATA_MAGMAW                             },
    { BOSS_OMNOTRON,                            DATA_OMNOTRON_DEFENSE_SYSTEM            },
    { BOSS_ATRAMEDES,                           DATA_ATRAMEDES                          },
    { BOSS_CHIMAERON,                           DATA_CHIMAERON                          },
    { BOSS_MALORIAK,                            DATA_MALORIAK                           },
    { BOSS_NEFARIAN,                            DATA_NEFARIANS_END                      },
    { NPC_ELECTRON,                             DATA_ELECTRON                           },
    { NPC_MAGMATRON,                            DATA_MAGMATRON                          },
    { NPC_TOXITRON,                             DATA_TOXITRON                           },
    { NPC_ARCANOTRON,                           DATA_ARCANOTRON                         },
    { NPC_NEFARIAN_MAGMAW,                      DATA_NEFARIAN_MAGMAW                    },
    { NPC_LORD_VICTOR_NEFARIUS_OMNOTRON,        DATA_LORD_VICTOR_NEFARIUS_OMNOTRON      },
    { NPC_COLUMN_OF_LIGHT,                      DATA_COLUMN_OF_LIGHT                    },
    { NPC_LORD_VICTOR_NEFARIUS_ATRAMEDES,       DATA_LORD_VICTOR_NEFARIUS_ATRAMEDES     },
    { NPC_BILE_O_TRON_800,                      DATA_BILE_O_TRON_800                    },
    { NPC_FINKLE_EINHORN,                       DATA_FINKLE_EINHORN                     },
    { NPC_CAULDRON_TRIGGER,                     DATA_CAULDRON_TRIGGER                   },
    { NPC_LORD_VICTOR_NEFARIUS_MALORIAK,        DATA_LORD_VICTOR_NEFARIUS_MALORIAK      },
    { NPC_LORD_VICTOR_NEFARIUS_GENERIC,         DATA_LORD_VICTOR_NEFARIUS_GENERIC       },
    { NPC_LORD_VICTOR_NEFARIUS_NEFARIANS_END,   DATA_LORD_VICTOR_NEFARIUS_NEFARIANS_END },
    { NPC_INVISIBLE_STALKER,                    DATA_INVISIBLE_STALKER                  },
    { NPC_NEFARIANS_LIGHTNING_MACHINE,          DATA_NEFARIANS_LIGHTNING_MACHINE        },
    { NPC_ONYXIA,                               DATA_ONYXIA                             },
    { NPC_CONTROLLER_STALKER,                   DATA_CONTROLLER_STALKER                 },
    { 0,                                        0                                       } // END
};

ObjectData const gameobjectData[] =
{
    { GO_ANCIENT_BELL,                              DATA_ANCIENT_BELL               },
    { GO_ATHENAEUM_DOOR,                            DATA_ATHENAEUM_DOOR             },
    { GO_DOODAD_BLACKROCKV2_LABROOM_CAULDRON_01,    DATA_CAULDRON                   },
    { GO_DOODAD_BLACKWINGV2_ELEVATOR_ONYXIA,        DATA_BLACKWING_ELEVATOR_ONYXIA  },
    { 0,                                            0                               }  // END
};

DoorData const doorData[] =
{
    { GO_INNER_CHAMBER_DOOR,        DATA_MAGMAW,                    DOOR_TYPE_PASSAGE   },
    { GO_INNER_CHAMBER_DOOR,        DATA_OMNOTRON_DEFENSE_SYSTEM,   DOOR_TYPE_PASSAGE   },
    { 0,                            0,                              DOOR_TYPE_ROOM      }  // END
};

Position const MassiveCrashRightSpawnPosition   = { -288.59f,  -14.8472f,  211.2573f };
Position const MassiveCrashTargetPositionLeft   = { -304.181f, -90.1806f,  214.1653f };
Position const MassiveCrashTargetPositionRight  = { -337.375f, -43.6615f,  212.0853f };
Position const ColumnOfLightPosition            = { 231.3559f, -224.3038f, 74.95496f, 3.193953f };
Position const AtramedesIntroSummonPosition     = { 288.325f,  -222.438f,  96.61964f, 3.089233f };
Position const AtramedesRespawnPosition         = { 220.0347f, -224.3125f, 74.88777f, 3.141593f };
Position const LordVictorNefariusIntroPosition  = { -290.4809f, -224.5955f, 191.6532f, 3.124139f };
Position const NefarianRespawnPosition          = { -184.12674f, -224.5573f, 97.70717f, 5.217541f };

// A raid of bots alone (LeadBots). The seconds count while everybody is out of combat.
uint32 const BotRestSeconds         = 20;
uint32 const BotRestWithDeadSeconds = 120;  // somebody is dead: time to raise them or to run back
uint32 const BotLootSeconds         = 60;   // on the platform after the last fight
uint32 const OnyxiaAttackSeconds    = 8;    // the raid stands on the platform
uint32 const FinkleGossipMenu       = 11812; // GOSSIP_MENU_ID_RESTRICTIONS in boss_chimaeron.cpp
float const UpperFloorMinZ          = 150.0f;
uint32 const FinkleSeconds          = 2;    // before the leader reaches Chimaeron
uint32 const BellSeconds            = 3;    // the leader finds no Atramedes and walks off to the next pack
uint32 const FinklesMixture         = 82705; // SPELL_FINKLES_MIXTURE in boss_chimaeron.cpp
float const ChimaeronWakeRange      = 90.0f;
float const BellRange               = 60.0f;
float const BotLandingSpread        = 5.0f;
uint32 const BotFlightAura          = 39432; // Gravity Lapse of Tempest Keep: flight and nothing else
int32 const BotFlightAuraMs         = 5000;  // renewed every second, so it ends by itself when a bot leaves
float const NefarianPlatformRadius  = 45.0f; // the three pillars stand 40 yd from the middle
float const NefarianPlatformMinZ    = -1.0f; // it lies at 6.5, and who fights Onyxia stands as deep as 3
float const NefarianPlatformMaxZ    = 25.0f;
Position const LowerFloorLanding        = { -222.0f, -224.6f, 77.5f, 0.0f };        // at the foot of the lift
Position const AthenaeumMiddle          = { 130.0f, -224.4f, 75.6f };               // Atramedes' hall
Position const NefarianPlatformMiddle   = { -107.2f, -224.6f, 6.6f };
Position const NefarianPlatformLanding  = { -79.0f, -224.6f, 7.2f, 3.141593f };
Position const NefarianBalconyLanding   = { -30.5f, -224.5f, 64.0f, 3.141593f };    // beside the orb, on the path mesh

bool IsRaidOfBots(Map* map)
{
    for (auto const& ref : map->GetPlayers())
        if (Player* player = ref.GetSource())
            if (!player->IsGameMaster() && !(player->GetSession() && player->GetSession()->IsBot()))
                return false;

    return true;
}

enum InstanceEvents
{
    EVENT_MAKE_ANCIENT_BELL_SELECTABLE = 1,
    EVENT_RESPAWN_ATRAMEDES,
    EVENT_RESPAWN_NEFARIAN,
    EVENT_RAISE_ELEVATOR,
    EVENT_RESPAWN_LEFT_DWARVEN_GROUP,
    EVENT_RESPAWN_RIGHT_DWARVEN_GROUP,
    EVENT_LEAD_BOTS
};

enum InstanceActions
{
    ACTION_START_ATRAMEDES_INTRO = 0
};

enum SpawnGroupIds
{
    SPAWN_GROUP_ANCIENT_DWARVEN_SHIELDS = 400,
    SPAWN_GROUP_NEFARIANS_END           = 402,
    SPAWN_GROUP_DWARVEN_SPIRITS_LEFT    = 435,
    SPAWN_GROUP_DWARVEN_SPIRITS_RIGHT   = 436
};

enum SummonGroupIds
{
    SUMMON_GROUP_ATRAMEDES_INTRO = 0
};

enum InstanceSpells
{
    SPELL_EMOTE_MAGMA_LAVA_SPLASH = 79461
};

class instance_blackwing_descent : public InstanceMapScript
{
public:
    instance_blackwing_descent() : InstanceMapScript(BWDScriptName, MapBlackwingDescent) { }

    struct instance_blackwing_descent_InstanceMapScript : public InstanceScript
    {
        instance_blackwing_descent_InstanceMapScript(Map* map) : InstanceScript(map)
        {
            SetHeaders(DataHeader);
            SetBossNumber(EncounterCount);
            LoadObjectData(creatureData, gameobjectData);
            LoadDoorData(doorData);
            _deadDwarfSpiritsLeft = 0;
            _deadDwarfSpiritsRight = 0;
            _atramedesIntroState = NOT_STARTED;
            _nefariansEndIntroDone = false;
        }

        // AC calls Initialize() on instance creation (TC used Create()).
        // NOTE: Initialize() runs on load too (before Load()); ReadSaveDataMore()
        // below despawns these baseline groups first to avoid double-spawn.
        void Initialize() override
        {
            _events.ScheduleEvent(EVENT_LEAD_BOTS, 1s);
            instance->SpawnGroupSpawn(SPAWN_GROUP_ANCIENT_DWARVEN_SHIELDS, true);
            instance->SpawnGroupSpawn(SPAWN_GROUP_DWARVEN_SPIRITS_LEFT, true);
            instance->SpawnGroupSpawn(SPAWN_GROUP_DWARVEN_SPIRITS_RIGHT, true);
        }

        void OnCreatureCreate(Creature* creature) override
        {
            InstanceScript::OnCreatureCreate(creature);

            switch (creature->GetEntry())
            {
                case NPC_PILLAR_OF_FLAME:
                case NPC_LAVA_PARASITE_1:
                case NPC_LAVA_PARASITE_2:
                case NPC_BLAZING_BONE_CONSTRUCT:
                case NPC_IGNITION:
                    if (Creature* magmaw = GetCreature(DATA_MAGMAW))
                        magmaw->AI()->JustSummoned(creature);
                    break;
                case NPC_MASSIVE_CRASH:
                    if (creature->GetExactDist2d(MassiveCrashRightSpawnPosition) < 1.0f)
                        _massiveCrashRightDummyGUID = creature->GetGUID();
                    else
                        _massiveCrashLeftDummyGUID = creature->GetGUID();
                    break;
                case NPC_ROOM_STALKER:
                    _roomStalkerGUIDs.push_back(creature->GetGUID());

                    if (creature->GetExactDist2d(MassiveCrashTargetPositionLeft) < 1.0f)
                        _roomStalkerTargetDummyLeftGuid = creature->GetGUID();
                    else if (creature->GetExactDist2d(MassiveCrashTargetPositionRight) < 1.0f)
                        _roomStalkerTargetDummyRightGuid = creature->GetGUID();
                    break;
                case NPC_CHEMICAL_CLOUD:
                case NPC_POISON_BOMB:
                case NPC_POISON_PUDDLE:
                case NPC_POWER_GENERATOR:
                    if (Creature* omnotron = GetCreature(DATA_OMNOTRON_DEFENSE_SYSTEM))
                        omnotron->AI()->JustSummoned(creature);

                    if (Creature* nefarius = GetCreature(DATA_LORD_VICTOR_NEFARIUS_OMNOTRON))
                        nefarius->AI()->JustSummoned(creature);
                    break;
                case NPC_SONAR_PULSE:
                case NPC_TRACKING_FLAMES:
                case NPC_SONAR_PULSE_BOMB:
                case NPC_REVERBERATING_FLAME:
                case NPC_OBNOXIOUS_FIEND:
                    if (Creature* atramedes = GetCreature(DATA_ATRAMEDES))
                        atramedes->AI()->JustSummoned(creature);
                    break;
                case NPC_FLASH_FREEZE:
                case NPC_VILE_SWILL:
                    if (Creature* maloriak = GetCreature(DATA_MALORIAK))
                        maloriak->AI()->JustSummoned(creature);
                    break;
                case NPC_DOMINION_STALKER:
                    if (Creature* nefarian = GetCreature(DATA_NEFARIANS_END))
                        nefarian->AI()->JustSummoned(creature);
                    break;
                case NPC_DRAKONID_DRUDGE:
                    creature->ApplySpellImmune(SPELL_EMOTE_MAGMA_LAVA_SPLASH, IMMUNITY_ID, SPELL_EMOTE_MAGMA_LAVA_SPLASH, true);
                    break;
                default:
                    break;
            }
        }

        void OnGameObjectCreate(GameObject* go) override
        {
            InstanceScript::OnGameObjectCreate(go);

            switch (go->GetEntry())
            {
                case GO_INNER_CHAMBER_DOOR:
                    if (GetBossState(DATA_MAGMAW) == DONE && GetBossState(DATA_OMNOTRON_DEFENSE_SYSTEM) == DONE)
                        go->SetGoState(GO_STATE_ACTIVE);
                    break;
                default:
                    break;
            }
        }

        bool SetBossState(uint32 type, EncounterState state) override
        {
            if (!InstanceScript::SetBossState(type, state))
                return false;

            switch (type)
            {
                case DATA_MAGMAW:
                    if (state == FAIL || state == DONE)
                    {
                        if (Creature* dummy = instance->GetCreature(_massiveCrashRightDummyGUID))
                            dummy->DespawnOrUnsummon(0s, 30s);

                        if (Creature* dummy = instance->GetCreature(_massiveCrashLeftDummyGUID))
                            dummy->DespawnOrUnsummon(0s, 30s);

                        for (ObjectGuid guid : _roomStalkerGUIDs)
                        {
                            if (Creature* stalker = instance->GetCreature(guid))
                                stalker->DespawnOrUnsummon(0s, 30s);
                        }

                        if (state == DONE)
                            if (Creature* nefarius = GetCreature(DATA_LORD_VICTOR_NEFARIUS_GENERIC))
                                if (nefarius->IsAIEnabled)
                                    nefarius->AI()->SetData(DATA_BOSS_DEFEATED, type);

                        _roomStalkerGUIDs.clear();
                    }
                    break;
                case DATA_OMNOTRON_DEFENSE_SYSTEM:
                case DATA_CHIMAERON:
                case DATA_MALORIAK:
                    if (state == DONE)
                        if (Creature* nefarius = GetCreature(DATA_LORD_VICTOR_NEFARIUS_GENERIC))
                            if (nefarius->IsAIEnabled)
                                nefarius->AI()->SetData(DATA_BOSS_DEFEATED, type);
                    break;
                case DATA_ATRAMEDES:
                    if (state == FAIL)
                    {
                        _events.ScheduleEvent(EVENT_RESPAWN_ATRAMEDES, 30s);
                        instance->SpawnGroupDespawn(SPAWN_GROUP_ANCIENT_DWARVEN_SHIELDS, false);
                    }
                    else if (state == DONE)
                    {
                        instance->SpawnGroupDespawn(SPAWN_GROUP_ANCIENT_DWARVEN_SHIELDS, false);
                        if (Creature* nefarius = GetCreature(DATA_LORD_VICTOR_NEFARIUS_GENERIC))
                            if (nefarius->IsAIEnabled)
                                nefarius->AI()->SetData(DATA_BOSS_DEFEATED, type);
                    }
                    break;
                case DATA_NEFARIANS_END:
                    if (state == FAIL)
                    {
                        instance->SpawnGroupDespawn(SPAWN_GROUP_NEFARIANS_END, false);
                        _events.ScheduleEvent(EVENT_RESPAWN_NEFARIAN, 30s);
                    }
                    break;
                default:
                    break;
            }

            if (type != DATA_NEFARIANS_END)
                if (IsNefarianAvailable())
                    instance->SpawnGroupSpawn(SPAWN_GROUP_NEFARIANS_END, true);

            return true;
        }

        void SetData(uint32 type, uint32 data) override
        {
            switch (type)
            {
                case DATA_DWARVEN_SPIRIT_DIED:
                    if (data == DWARVEN_SPIRIT_GROUP_LEFT)
                        ++_deadDwarfSpiritsLeft;
                    else
                        ++_deadDwarfSpiritsRight;

                    if ((_deadDwarfSpiritsLeft + _deadDwarfSpiritsRight) == 8)
                    {
                        _atramedesIntroState = DONE;
                        SaveToDB();

                        std::list<TempSummon*> summoned;
                        instance->SummonCreatureGroup(SUMMON_GROUP_ATRAMEDES_INTRO, &summoned);
                        for (TempSummon* summon : summoned)
                            _atramedesIntroGUIDs.push_back(summon->GetGUID());

                        instance->SummonCreature(NPC_COLUMN_OF_LIGHT, ColumnOfLightPosition);
                        _events.ScheduleEvent(EVENT_MAKE_ANCIENT_BELL_SELECTABLE, 4s + 500ms);
                    }
                    break;
                case DATA_RESET_DWARVEN_SPIRIT_GROUP:
                    if (data == DWARVEN_SPIRIT_GROUP_LEFT)
                    {
                        _deadDwarfSpiritsLeft = 0;
                        _events.RescheduleEvent(EVENT_RESPAWN_LEFT_DWARVEN_GROUP, 30s);
                        instance->SpawnGroupDespawn(SPAWN_GROUP_DWARVEN_SPIRITS_LEFT);
                    }
                    else
                    {
                        _deadDwarfSpiritsRight = 0;
                        _events.RescheduleEvent(EVENT_RESPAWN_RIGHT_DWARVEN_GROUP, 30s);
                        instance->SpawnGroupDespawn(SPAWN_GROUP_DWARVEN_SPIRITS_RIGHT);
                    }
                    break;
                case DATA_ATRAMEDES_INTRO:
                    if (!GetCreature(DATA_ATRAMEDES))
                    {
                        if (Creature* atramedes = instance->SummonCreature(BOSS_ATRAMEDES, AtramedesIntroSummonPosition))
                        {
                            for (ObjectGuid guid : _atramedesIntroGUIDs)
                                if (Creature* intro = instance->GetCreature(guid))
                                    intro->DespawnOrUnsummon();

                            atramedes->SetDisableGravity(true);
                            atramedes->SetReactState(REACT_PASSIVE);

                            if (atramedes->IsAIEnabled)
                                atramedes->AI()->DoAction(ACTION_START_ATRAMEDES_INTRO);
                        }
                    }
                    break;
                case DATA_ENTRANCE_INTRO:
                {
                    Creature* nefarius = nullptr;
                    if (instance->IsHeroic())
                        nefarius = instance->SummonCreature(NPC_LORD_VICTOR_NEFARIUS_GENERIC, LordVictorNefariusIntroPosition);
                    else
                        nefarius = GetCreature(DATA_LORD_VICTOR_NEFARIUS_GENERIC);

                    if (nefarius && nefarius->IsAIEnabled)
                        nefarius->AI()->SetData(DATA_HEROES_ENTERED_HALLS, DONE);
                    break;
                }
                case DATA_NEFARIANS_END_INTRO_DONE:
                    _nefariansEndIntroDone = uint8(data);
                    break;
                case DATA_RESET_ELEVATOR:
                    _events.ScheduleEvent(EVENT_RAISE_ELEVATOR, Milliseconds(data));
                    break;
                default:
                    break;
            }
        }

        uint32 GetData(uint32 type) const override
        {
            switch (type)
            {
                case DATA_ATRAMEDES_INTRO:
                    return _atramedesIntroState;
                case DATA_NEFARIANS_END_INTRO_DONE:
                    return uint8(_nefariansEndIntroDone);
            }
            return 0;
        }

        ObjectGuid GetGuidData(uint32 type) const override
        {
            switch (type)
            {
                case DATA_PREPARE_MASSIVE_CRASH_AND_GET_TARGET_GUID:
                {
                    Creature* massiveCrashStalker = nullptr;
                    uint8 sideIndex = MASSIVE_CRASH_SIDE_LEFT;
                    switch (urand(MASSIVE_CRASH_SIDE_LEFT, MASSIVE_CRASH_SIDE_RIGHT))
                    {
                        case MASSIVE_CRASH_SIDE_LEFT:
                            massiveCrashStalker = instance->GetCreature(_massiveCrashLeftDummyGUID);
                            break;
                        case MASSIVE_CRASH_SIDE_RIGHT:
                            massiveCrashStalker = instance->GetCreature(_massiveCrashRightDummyGUID);
                            sideIndex = MASSIVE_CRASH_SIDE_RIGHT;
                            break;
                        default:
                            break;
                    }

                    if (!massiveCrashStalker)
                        return ObjectGuid::Empty;

                    for (ObjectGuid guid : _roomStalkerGUIDs)
                    {
                        if (Creature* stalker = instance->GetCreature(guid))
                        {
                            if (massiveCrashStalker->HasInArc(float(M_PI / 4.0f), stalker))
                            {
                                stalker->CastSpell(stalker, SPELL_LIGHT_SHOW);
                                stalker->m_Events.AddEventAtOffset([stalker]()
                                {
                                    stalker->RemoveAurasDueToSpell(SPELL_LIGHT_SHOW);
                                }, 7s);
                            }
                        }
                    }

                    massiveCrashStalker->m_Events.AddEventAtOffset([massiveCrashStalker]()
                    {
                        massiveCrashStalker->CastSpell(massiveCrashStalker, SPELL_MASSIVE_CRASH_DAMAGE);
                    }, 6s);

                    if (sideIndex == MASSIVE_CRASH_SIDE_LEFT)
                        return _roomStalkerTargetDummyLeftGuid;
                    else
                        return _roomStalkerTargetDummyRightGuid;
                }
                default:
                    break;
            }

            return ObjectGuid::Empty;
        }

        void Update(uint32 diff) override
        {
            _events.Update(diff);

            while (uint32 eventId = _events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_MAKE_ANCIENT_BELL_SELECTABLE:
                        if (GameObject* bell = GetGameObject(DATA_ANCIENT_BELL))
                            bell->RemoveGameObjectFlag(GO_FLAG_NOT_SELECTABLE);

                        if (Creature* column = GetCreature(DATA_COLUMN_OF_LIGHT))
                            column->CastSpell(column, SPELL_COLUMN_OF_LIGHT);
                        break;
                    case EVENT_RESPAWN_ATRAMEDES:
                        instance->SpawnGroupSpawn(SPAWN_GROUP_ANCIENT_DWARVEN_SHIELDS, true);
                        instance->SummonCreature(BOSS_ATRAMEDES, AtramedesRespawnPosition);
                        break;
                    case EVENT_RESPAWN_NEFARIAN:
                        instance->SummonCreature(BOSS_NEFARIAN, NefarianRespawnPosition);
                        break;
                    case EVENT_RAISE_ELEVATOR:
                        if (GameObject* elevator = GetGameObject(DATA_BLACKWING_ELEVATOR_ONYXIA))
                        {
                            // TODO(BWD): CataTC raised the Onyxia platform via
                            // GO_STATE_TRANSPORT_ACTIVE, which this 3.3.5 fork lacks.
                            // Approximated with GO_STATE_ACTIVE; validate the elevator
                            // animation + Onyxia passenger sync in-game (transport risk).
                            elevator->SetGoState(GO_STATE_ACTIVE);
                        }
                        break;
                    case EVENT_RESPAWN_LEFT_DWARVEN_GROUP:
                        instance->SpawnGroupSpawn(SPAWN_GROUP_DWARVEN_SPIRITS_LEFT, true);
                        break;
                    case EVENT_RESPAWN_RIGHT_DWARVEN_GROUP:
                        instance->SpawnGroupSpawn(SPAWN_GROUP_DWARVEN_SPIRITS_RIGHT, true);
                        break;
                    case EVENT_LEAD_BOTS:
                        LeadBots();
                        _events.Repeat(1s);
                        break;
                    default:
                        break;
                }
            }
        }

        void WriteSaveDataMore(std::ostringstream& data) override
        {
            data << _atramedesIntroState;
        }

        void ReadSaveDataMore(std::istringstream& data) override
        {
            data >> _atramedesIntroState;

            // Initialize() already spawned the baseline groups; clear them so the
            // saved-state logic re-establishes the correct set without duplicates.
            instance->SpawnGroupDespawn(SPAWN_GROUP_ANCIENT_DWARVEN_SHIELDS);
            instance->SpawnGroupDespawn(SPAWN_GROUP_DWARVEN_SPIRITS_LEFT);
            instance->SpawnGroupDespawn(SPAWN_GROUP_DWARVEN_SPIRITS_RIGHT);

            if (GetBossState(DATA_ATRAMEDES) != DONE)
            {
                instance->SpawnGroupSpawn(SPAWN_GROUP_ANCIENT_DWARVEN_SHIELDS, true);

                if (_atramedesIntroState == DONE)
                    instance->SummonCreature(BOSS_ATRAMEDES, AtramedesRespawnPosition);
                else
                {
                    instance->SpawnGroupSpawn(SPAWN_GROUP_DWARVEN_SPIRITS_LEFT, true);
                    instance->SpawnGroupSpawn(SPAWN_GROUP_DWARVEN_SPIRITS_RIGHT, true);
                }
            }

            if (IsNefarianAvailable())
                instance->SpawnGroupSpawn(SPAWN_GROUP_NEFARIANS_END, true);
        }

    private:
        EventMap _events;
        ObjectGuid _massiveCrashLeftDummyGUID;
        ObjectGuid _massiveCrashRightDummyGUID;
        ObjectGuid _roomStalkerTargetDummyLeftGuid;
        ObjectGuid _roomStalkerTargetDummyRightGuid;
        GuidVector _roomStalkerGUIDs;
        GuidVector _atramedesIntroGUIDs;
        uint8 _deadDwarfSpiritsLeft;
        uint8 _deadDwarfSpiritsRight;
        uint8 _atramedesIntroState;
        bool _nefariansEndIntroDone;
        uint32 _botSeconds = 0;     // how long the raid of bots waits for its next step
        uint8 _botStep = 0;         // the step that is waited for (BotStep)
        bool _botsFly = false;

        bool IsNefarianAvailable() const
        {
            if (GetBossState(DATA_NEFARIANS_END) == DONE)
                return false;

            for (BWDDataTypes data : { DATA_MAGMAW, DATA_OMNOTRON_DEFENSE_SYSTEM, DATA_CHIMAERON, DATA_ATRAMEDES, DATA_MALORIAK })
                if (GetBossState(data) != DONE)
                    return false;

            return true;
        }

        enum BotStep : uint8
        {
            BOT_STEP_NONE,
            BOT_STEP_LOWER_FLOOR,
            BOT_STEP_FINKLE,
            BOT_STEP_BELL,
            BOT_STEP_ATRAMEDES,
            BOT_STEP_ORB,
            BOT_STEP_PLATFORM,
            BOT_STEP_ONYXIA,
            BOT_STEP_BALCONY
        };

        // Every second: what a person would click, and the ways bots have no path for.
        void LeadBots()
        {
            if (instance->GetPlayers().IsEmpty())
                return;

            if (!IsRaidOfBots(instance))
            {
                if (_botsFly)
                    LetBotsFly(false);
                _botStep = BOT_STEP_NONE;
                return;
            }

            if (GetBossState(DATA_NEFARIANS_END) == IN_PROGRESS)
            {
                KeepBotsOnPlatform();
                return;
            }

            if (GetBossState(DATA_ATRAMEDES) == IN_PROGRESS)
                if (Creature* atramedes = GetCreature(DATA_ATRAMEDES))
                    if (atramedes->IsAIEnabled)
                        atramedes->AI()->DoAction(ACTION_ATRAMEDES_STRIKE_SHIELD);

            BotStep const step = GetBotStep();
            if (step != _botStep)
            {
                _botStep = step;
                _botSeconds = 0;
            }

            if (step == BOT_STEP_NONE)
                return;

            bool hasDead = false;
            Player* leader = nullptr;
            for (auto const& ref : instance->GetPlayers())
            {
                Player* player = ref.GetSource();
                if (!player || player->IsGameMaster())
                    continue;

                // Without Finkle's mixture the first Massacre kills everybody, so he is asked in the fight as well.
                if (player->GetMovementMgr().IsBeingTeleported() || (player->IsInCombat() && step != BOT_STEP_FINKLE))
                {
                    _botSeconds = 0;
                    return;
                }

                if (!player->IsAlive())
                    hasDead = true;
                else if (!leader)
                    leader = player;
            }

            if (_botsFly)
                LetBotsFly(true);

            uint32 seconds = hasDead ? BotRestWithDeadSeconds : BotRestSeconds;
            if (step == BOT_STEP_FINKLE)
                seconds = FinkleSeconds;
            else if (step == BOT_STEP_BELL && !hasDead)
                seconds = BellSeconds;
            else if (step == BOT_STEP_ONYXIA)
                seconds = OnyxiaAttackSeconds;
            else if (step == BOT_STEP_BALCONY)
                seconds = BotLootSeconds;

            if (!leader || ++_botSeconds < seconds)
                return;

            _botSeconds = 0;
            TakeBotStep(step, leader);
        }

        BotStep GetBotStep()
        {
            if (GetBossState(DATA_NEFARIANS_END) == DONE)
                return IsBotNear(NefarianPlatformMiddle, NefarianPlatformRadius, NefarianPlatformMaxZ) ?
                    BOT_STEP_BALCONY : BOT_STEP_NONE;

            if (IsNefarianAvailable())
            {
                Creature* onyxia = GetCreature(DATA_ONYXIA);
                if (onyxia && onyxia->IsAlive() && !onyxia->HasUnitFlag(UNIT_FLAG_IMMUNE_TO_PC))
                    return IsBotAwayFromPlatform() ? BOT_STEP_PLATFORM : BOT_STEP_ONYXIA;

                // The orb stands there until the first try, afterwards Nefarian comes back by himself.
                if (!onyxia && GetCreature(DATA_LORD_VICTOR_NEFARIUS_NEFARIANS_END))
                    return BOT_STEP_ORB;

                return BOT_STEP_NONE;
            }

            if (GetBossState(DATA_MAGMAW) != DONE || GetBossState(DATA_OMNOTRON_DEFENSE_SYSTEM) != DONE)
                return BOT_STEP_NONE;

            for (auto const& ref : instance->GetPlayers())
                if (Player* player = ref.GetSource())
                    if (player->IsAlive() && !player->IsGameMaster() && player->GetPositionZ() > UpperFloorMinZ)
                        return BOT_STEP_LOWER_FLOOR;

            if (GetBossState(DATA_CHIMAERON) != DONE)
            {
                Creature* finkle = GetCreature(DATA_FINKLE_EINHORN);
                Creature* bileOTron = GetCreature(DATA_BILE_O_TRON_800);
                Creature* chimaeron = GetCreature(DATA_CHIMAERON);
                if (finkle && finkle->IsAlive() && bileOTron && bileOTron->IsAlive() &&
                    !bileOTron->HasAura(FinklesMixture) && chimaeron && chimaeron->IsAlive() &&
                    IsBotNear(chimaeron->GetPosition(), ChimaeronWakeRange, chimaeron->GetPositionZ() + 20.0f))
                    return BOT_STEP_FINKLE;
            }

            // After a wipe he comes back by himself (EVENT_RESPAWN_ATRAMEDES).
            GameObject* bell = GetGameObject(DATA_ANCIENT_BELL);
            if (GetBossState(DATA_ATRAMEDES) != DONE && GetBossState(DATA_ATRAMEDES) != FAIL &&
                _atramedesIntroState == DONE && !GetCreature(DATA_ATRAMEDES) &&
                bell && !bell->HasGameObjectFlag(GO_FLAG_NOT_SELECTABLE) &&
                IsBotNear(AthenaeumMiddle, BellRange, 100.0f))
                return BOT_STEP_BELL;

            // The raid left before he had landed, and its leader has crossed him off: only he is left, back to him.
            if (GetBossState(DATA_CHIMAERON) == DONE && GetBossState(DATA_MALORIAK) == DONE &&
                GetBossState(DATA_ATRAMEDES) != DONE && _atramedesIntroState == DONE)
                return BOT_STEP_ATRAMEDES;

            return BOT_STEP_NONE;
        }

        void TakeBotStep(BotStep step, Player* leader)
        {
            switch (step)
            {
                case BOT_STEP_LOWER_FLOOR:
                    for (auto const& ref : instance->GetPlayers())
                        if (Player* player = ref.GetSource())
                            if (player->IsAlive() && !player->IsGameMaster() && player->GetPositionZ() > UpperFloorMinZ)
                                PutBotAt(player, LowerFloorLanding);
                    break;
                case BOT_STEP_FINKLE:
                    if (Creature* finkle = GetCreature(DATA_FINKLE_EINHORN))
                        if (finkle->IsAIEnabled)
                            finkle->AI()->sGossipSelect(leader, FinkleGossipMenu, 0);
                    break;
                case BOT_STEP_BELL:
                    if (GameObject* bell = GetGameObject(DATA_ANCIENT_BELL))
                        if (bell->AI())
                            bell->AI()->GossipHello(leader, false);
                    break;
                case BOT_STEP_ATRAMEDES:
                    if (!IsBotNear(AthenaeumMiddle, BellRange, 100.0f))
                    {
                        for (auto const& ref : instance->GetPlayers())
                            if (Player* player = ref.GetSource())
                                if (player->IsAlive() && !player->IsGameMaster())
                                    PutBotAt(player, AthenaeumMiddle);
                    }
                    else if (Creature* atramedes = GetCreature(DATA_ATRAMEDES))
                        if (atramedes->IsAIEnabled && atramedes->IsAlive() && !atramedes->HasReactState(REACT_PASSIVE))
                            atramedes->AI()->AttackStart(leader);
                    break;
                case BOT_STEP_ORB:
                    if (Creature* nefarius = GetCreature(DATA_LORD_VICTOR_NEFARIUS_NEFARIANS_END))
                        if (GameObject* orb = nefarius->FindNearestGameObject(GO_ORB_OF_CULMINATION, 200.0f))
                            if (orb->AI())
                                orb->AI()->GossipSelect(leader, 0, 0);
                    break;
                case BOT_STEP_PLATFORM:
                    for (auto const& ref : instance->GetPlayers())
                        if (Player* player = ref.GetSource())
                            if (player->IsAlive() && !player->IsGameMaster() && !IsOnNefarianPlatform(player))
                                PutBotAt(player, NefarianPlatformLanding);
                    LetBotsFly(true);
                    break;
                case BOT_STEP_ONYXIA:
                    if (Creature* onyxia = GetCreature(DATA_ONYXIA))
                        if (onyxia->IsAIEnabled)
                            onyxia->AI()->AttackStart(leader);
                    break;
                case BOT_STEP_BALCONY:
                    LetBotsFly(false);
                    for (auto const& ref : instance->GetPlayers())
                        if (Player* player = ref.GetSource())
                            if (player->IsAlive() && !player->IsGameMaster() && IsOnNefarianPlatform(player))
                                PutBotAt(player, NefarianBalconyLanding);
                    break;
                default:
                    break;
            }
        }

        bool IsBotNear(Position const& place, float range, float maxZ) const
        {
            for (auto const& ref : instance->GetPlayers())
                if (Player* player = ref.GetSource())
                    if (player->IsAlive() && !player->IsGameMaster() && player->GetPositionZ() < maxZ &&
                        player->GetExactDist2d(&place) < range)
                        return true;

            return false;
        }

        // Who has just been put there counts as well: a bot arrives with its next update. Without that LetBotsFly took
        // the flight from everybody who was put back, so he fell through the platform again, second after second.
        bool IsOnNefarianPlatform(Player* player) const
        {
            Position const place = player->GetMovementMgr().IsBeingTeleportedNear()
                ? player->GetMovementMgr().GetTeleportDest() : player->GetPosition();
            return place.GetExactDist2d(&NefarianPlatformMiddle) < NefarianPlatformRadius &&
                place.GetPositionZ() > NefarianPlatformMinZ && place.GetPositionZ() < NefarianPlatformMaxZ;
        }

        bool IsBotAwayFromPlatform() const
        {
            for (auto const& ref : instance->GetPlayers())
                if (Player* player = ref.GetSource())
                    if (player->IsAlive() && !player->IsGameMaster() && !IsOnNefarianPlatform(player))
                        return true;

            return false;
        }

        void PutBotAt(Player* player, Position const& place)
        {
            float const angle = frand(0.0f, 2.0f * float(M_PI));
            float const distance = frand(0.0f, BotLandingSpread);
            player->NearTeleportTo(place.GetPositionX() + distance * std::cos(angle),
                place.GetPositionY() + distance * std::sin(angle), place.GetPositionZ(), place.GetOrientation());
        }

        // The platform is a lift without a path mesh: bots that count as flying move in straight lines there. Without a
        // flight aura their own code takes the flags off again and lets them fall through the platform, every second or
        // so. With this one, of all flight auras, they still cast (PlayerbotAI::CanCastSpell).
        void LetBotsFly(bool apply)
        {
            _botsFly = apply;
            for (auto const& ref : instance->GetPlayers())
            {
                Player* player = ref.GetSource();
                if (!player || player->IsGameMaster() || !(player->GetSession() && player->GetSession()->IsBot()))
                    continue;

                if (apply && player->IsAlive() && IsOnNefarianPlatform(player))
                {
                    Aura* flight = player->GetAura(BotFlightAura);
                    if (!flight)
                        flight = player->AddAura(BotFlightAura, player);

                    if (flight)
                    {
                        flight->SetMaxDuration(BotFlightAuraMs);
                        flight->SetDuration(BotFlightAuraMs);
                    }

                    player->AddUnitMovementFlag(MOVEMENTFLAG_CAN_FLY | MOVEMENTFLAG_FLYING);
                }
                else
                {
                    player->RemoveAurasDueToSpell(BotFlightAura);
                    player->RemoveUnitMovementFlag(
                        MOVEMENTFLAG_CAN_FLY | MOVEMENTFLAG_DISABLE_GRAVITY | MOVEMENTFLAG_FLYING);
                }
            }
        }

        void KeepBotsOnPlatform()
        {
            _botStep = BOT_STEP_NONE;
            for (auto const& ref : instance->GetPlayers())
                if (Player* player = ref.GetSource())
                    if (player->IsAlive() && !player->IsGameMaster() && !player->GetMovementMgr().IsBeingTeleported() &&
                        !IsOnNefarianPlatform(player))
                        PutBotAt(player, NefarianPlatformLanding);

            LetBotsFly(true);
        }
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_blackwing_descent_InstanceMapScript(map);
    }
};
}

void AddSC_instance_blackwing_descent()
{
    using namespace BlackwingDescent;
    new instance_blackwing_descent();
}
