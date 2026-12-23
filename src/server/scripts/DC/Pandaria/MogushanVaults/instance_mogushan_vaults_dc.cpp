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
 * Mogu'shan Vaults (map 1008) instance script.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/MogushanVault/instance_mogu_shan_vault.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   instance_mogushan_vaults           map 1008
 *
 * DC deltas vs LoA:
 *   * No Raid Finder halves, Determination or achievement data (LoA read an element of an empty vector for the latter).
 *   * With 10 players one of the four stone guardians is missing. LoA read which one from a table a cron job turned;
 *     here every lockout draws one and keeps it.
 *   * Statues, crystals, consoles and the platform are registered as object data; the fights ask for them.
 *   * The two crystals in Feng's room are there for the fight only, as before (LoA's "spawn hole" doors are goobers and
 *     no doors here): they are hidden and shown with the state of the fight.
 *   * Mysterious Wall and the way to Elegon hang on the kings: the first opens with Cho's story, the second with
 *     their defeat. LoA gave both the same door rule and opened them by hand in three places.
 *   * Whoever enters after the first victories is set down further in, as in LoA, but only at the way in, so that
 *     a login or a summon never moves anyone. The one exception: who logs in while he falls down Elegon's shaft is
 *     put at its edge.
 *   * A player who leaves loses every state of the raid that must not go along: the spirit world, the petrification,
 *     the marks of the crystals, the floor of Elegon and what else the fights put on players (RaidStates).
 */

#include "Creature.h"
#include "GameObject.h"
#include "InstanceMapScript.h"
#include "InstanceScript.h"
#include "Map.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "TaskScheduler.h"
#include "mogushan_vaults_dc.h"
#include <array>

using namespace MogushanVaults;

namespace
{
DoorData const doorData[] =
{
    { GO_STONE_GUARD_ENTRANCE, DATA_STONE_GUARD,     DOOR_TYPE_ROOM    },
    { GO_STONE_GUARD_EXIT,     DATA_STONE_GUARD,     DOOR_TYPE_PASSAGE },
    { GO_FENG_FENCE,           DATA_FENG,            DOOR_TYPE_ROOM    },
    { GO_FENG_EXIT,            DATA_FENG,            DOOR_TYPE_PASSAGE },
    { GO_GARAJAL_FENCE,        DATA_GARAJAL,         DOOR_TYPE_ROOM    },
    { GO_GARAJAL_EXIT,         DATA_GARAJAL,         DOOR_TYPE_PASSAGE },
    { GO_KINGS_WIND_WALL,      DATA_SPIRIT_KINGS,    DOOR_TYPE_ROOM    },
    { GO_ELEGON_APPROACH,      DATA_SPIRIT_KINGS,    DOOR_TYPE_PASSAGE },
    { GO_CELESTIAL_DOOR,       DATA_ELEGON,          DOOR_TYPE_ROOM    },
    { GO_EMPERORS_APPROACH,    DATA_ELEGON,          DOOR_TYPE_PASSAGE },
    { GO_TERRACOTTA_DOOR,      DATA_WILL_OF_EMPEROR, DOOR_TYPE_ROOM    },
    { 0,                       0,                    DOOR_TYPE_ROOM    }
};

ObjectData const creatureData[] =
{
    { NPC_FENG,                    DATA_FENG                   },
    { NPC_GARAJAL,                 DATA_GARAJAL                },
    { NPC_ELEGON,                  DATA_ELEGON                 },
    { NPC_STONE_GUARD_CONTROLLER,  DATA_STONE_GUARD_CONTROLLER },
    { NPC_JASPER_GUARDIAN,         DATA_JASPER_GUARDIAN        },
    { NPC_JADE_GUARDIAN,           DATA_JADE_GUARDIAN          },
    { NPC_AMETHYST_GUARDIAN,       DATA_AMETHYST_GUARDIAN      },
    { NPC_COBALT_GUARDIAN,         DATA_COBALT_GUARDIAN        },
    { NPC_GHOST_ESSENCE,           DATA_GHOST_ESSENCE          },
    { NPC_LOREWALKER_CHO,          DATA_LOREWALKER_CHO         },
    { NPC_SPIRIT_KINGS_CONTROLLER, DATA_SPIRIT_KINGS_CONTROL   },
    { NPC_QIANG,                   DATA_QIANG                  },
    { NPC_SUBETAI,                 DATA_SUBETAI                },
    { NPC_MENG,                    DATA_MENG                   },
    { NPC_ZIAN,                    DATA_ZIAN                   },
    { NPC_INFINITE_ENERGY,         DATA_INFINITE_ENERGY        },
    { NPC_ANCIENT_MOGU_MACHINE,    DATA_ANCIENT_MOGU_MACHINE   },
    { NPC_QIN_XI,                  DATA_QIN_XI                 },
    { NPC_JAN_XI,                  DATA_JAN_XI                 },
    { 0,                           0                           }
};

ObjectData const gameObjectData[] =
{
    { GO_SHROUD_OF_REVERSAL,    DATA_SHROUD_OF_REVERSAL    },
    { GO_NULLIFICATION_BARRIER, DATA_NULLIFICATION_BARRIER },
    { GO_FIST_STATUE,           DATA_FIST_STATUE           },
    { GO_SPEAR_STATUE,          DATA_SPEAR_STATUE          },
    { GO_STAFF_STATUE,          DATA_STAFF_STATUE          },
    { GO_SHIELD_STATUE,         DATA_SHIELD_STATUE         },
    { GO_KINGS_MYSTERIOUS_WALL, DATA_KINGS_WALL            },
    { GO_ENERGY_PLATFORM,       DATA_ENERGY_PLATFORM       },
    { GO_TITAN_DISCS,           DATA_TITAN_DISCS           },
    { GO_CELESTIAL_CONSOLE,     DATA_CELESTIAL_CONSOLE     },
    { GO_ANCIENT_CONSOLE,       DATA_ANCIENT_CONSOLE       },
    { 0,                        0                          }
};

std::array<uint32, 4> const Guardians =
{
    NPC_JASPER_GUARDIAN, NPC_JADE_GUARDIAN, NPC_AMETHYST_GUARDIAN, NPC_COBALT_GUARDIAN
};

// States of the fights nobody may carry out of the raid.
uint32 const RaidStates[] =
{
    125092,     // Petrification of the great quilens
    115861,     // Cobalt Petrification
    116008,     // Jade Petrification
    116038,     // Jasper Petrification
    116060,     // Amethyst Petrification
    115877,     // Fully Petrified
    116541,     // Energized Tiles
    130395,     // Jasper Chains
    115811,     // Nullification Barrier, the holder's mark
    115972,     // Shroud of Reversal, the holder's mark
    115856,     // Nullification Barrier, the shelter
    116784,     // Wildfire Spark
    116417,     // Arcane Resonance
    116161,     // Crossed Over
    116227,     // Fragile Thread
    117723,     // Frail Soul
    116278,     // Soul Sever
    117337,     // Soul Sever, the damage
    116272,     // Banishment
    122151,     // Voodoo Doll
    116000,     // Voodoo Dolls
    117708,     // Maddening Shout
    118135,     // Pinned Down
    118303,     // Fixate of an undying shadow
    117829,     // Cowardice
    130287,     // Touch of the Titans
    117877,     // Overcharged
    117878,     // Overcharged, the stacks
    117949,     // Closed Circuit
    132222,     // Destabilizing Energies
    132226,     // Destabilized
    116782,     // Titan Gas
    116835,     // Devastating Arc
    116818,     // Magnetized, Qin-xi
    117195,     // Magnetized, Jan-xi
    117854,     // Growing Opportunity
    116525,     // Focused Assault
    116778,     // Focused Defense
    116829      // Focused Energy
};

Position const EntranceStart = { 3861.55f, 1045.11f, 490.17f, 0.0f };
Position const EntranceFeng  = { 3963.22f, 1384.11f, 461.95f, 4.72f };
Position const EntranceKings = { 4241.00f, 1483.24f, 423.79f, 1.59f };
// The shaft under Elegon's floor, and its edge on the side of the door.
Position const ShaftCenter   = { 4023.15f, 1907.60f, 358.95f, 0.0f };
Position const ShaftRim      = { 4023.15f, 1861.60f, 359.45f, 1.57f };
float const ShaftTop         = 350.0f;
}

class instance_mogushan_vaults : public InstanceMapScript
{
public:
    instance_mogushan_vaults() : InstanceMapScript(MSVScriptName, MapMogushanVaults) { }

    struct instance_mogushan_vaults_InstanceMapScript : public InstanceScript
    {
        instance_mogushan_vaults_InstanceMapScript(Map* map) : InstanceScript(map)
        {
            SetHeaders(DataHeader);
            SetBossNumber(EncounterCount);
            SetPersistentDataCount(PERSIST_DATA_COUNT);
            LoadDoorData(doorData);
            LoadObjectData(creatureData, gameObjectData);
        }

        void OnPlayerEnter(Player* player) override
        {
            InstanceScript::OnPlayerEnter(player);

            // After a crash the states of the last fight are still in the character's save.
            RemoveRaidStates(player);

            if (player->IsGameMaster())
                return;

            Position const* goal = nullptr;
            if (player->GetPositionZ() < ShaftTop && player->IsWithinDist2d(&ShaftCenter, 60.0f))
                // Logged out on the way down.
                goal = &ShaftRim;
            else if (IsBossDone(DATA_FENG) && player->IsWithinDist3d(&EntranceStart, 40.0f))
                goal = IsBossDone(DATA_SPIRIT_KINGS) ? &EntranceKings : &EntranceFeng;

            if (!goal)
                return;

            // The player is not in the map's lists yet, so the step in waits for the next update.
            ObjectGuid const guid = player->GetGUID();
            scheduler.Schedule(1s, [this, guid, goal](TaskContext const& /*context*/)
            {
                if (Player* entered = ObjectAccessor::GetPlayer(instance, guid))
                    if (goal == &ShaftRim || entered->IsWithinDist3d(&EntranceStart, 40.0f))
                        entered->NearTeleportTo(goal->GetPositionX(), goal->GetPositionY(), goal->GetPositionZ(),
                            goal->GetOrientation());
            });
        }

        void OnPlayerLeave(Player* player) override
        {
            InstanceScript::OnPlayerLeave(player);

            RemoveRaidStates(player);
        }

        void OnGameObjectCreate(GameObject* go) override
        {
            InstanceScript::OnGameObjectCreate(go);

            // The object is not in the map's store yet, so it is handed over instead of looked up.
            switch (go->GetEntry())
            {
                case GO_KINGS_MYSTERIOUS_WALL:
                    HandleGameObject(ObjectGuid::Empty, GetData(DATA_KINGS_STORY) == DONE, go);
                    break;
                case GO_SHROUD_OF_REVERSAL:
                case GO_NULLIFICATION_BARRIER:
                    go->SetPhaseMask(GetBossState(DATA_FENG) == IN_PROGRESS ? PHASEMASK_NORMAL : CrystalHiddenPhase,
                        true);
                    break;
                case GO_SHIELD_STATUE:
                    // The spirit of the shield takes part in heroic mode only.
                    if (!instance->IsHeroic())
                        go->SetPhaseMask(CrystalHiddenPhase, true);
                    break;
                case GO_CELESTIAL_CONSOLE:
                    SetConsoleUsable(go, !IsBossDone(DATA_ELEGON));
                    break;
                case GO_ANCIENT_CONSOLE:
                    SetConsoleUsable(go, !IsBossDone(DATA_WILL_OF_EMPEROR));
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
                case DATA_FENG:
                    ShowCrystals(state == IN_PROGRESS);
                    break;
                case DATA_SPIRIT_KINGS:
                    if (state == DONE)
                        SetData(DATA_KINGS_STORY, DONE);
                    break;
                case DATA_ELEGON:
                    if (GameObject* console = GetGameObject(DATA_CELESTIAL_CONSOLE))
                        SetConsoleUsable(console, state != IN_PROGRESS && state != DONE);
                    break;
                case DATA_WILL_OF_EMPEROR:
                    if (GameObject* console = GetGameObject(DATA_ANCIENT_CONSOLE))
                        SetConsoleUsable(console, state != IN_PROGRESS && state != DONE);
                    break;
                default:
                    break;
            }

            return true;
        }

        bool CheckRequiredBosses(uint32 bossId, Player const* player) const override
        {
            if (_SkipCheckRequiredBosses(player))
                return true;

            // Feng lies behind the Stone Guard's door, everybody after him behind his predecessor's.
            return bossId == DATA_STONE_GUARD || GetBossState(bossId - 1) == DONE;
        }

        void SetData(uint32 type, uint32 data) override
        {
            if (type == DATA_KINGS_STORY && data == DONE)
            {
                if (!GetPersistentData(PERSIST_KINGS_STORY))
                    StorePersistentData(PERSIST_KINGS_STORY, 1);

                HandleGameObject(DATA_KINGS_WALL, true);
            }
        }

        uint32 GetData(uint32 type) const override
        {
            switch (type)
            {
                case DATA_KINGS_STORY:
                    return GetPersistentData(PERSIST_KINGS_STORY) ? DONE : NOT_STARTED;
                case DATA_ABSENT_GUARDIAN:
                {
                    uint32 const drawn = GetPersistentData(PERSIST_ABSENT_GUARDIAN);
                    return drawn && drawn <= Guardians.size() ? Guardians[drawn - 1] : 0;
                }
                default:
                    return 0;
            }
        }

        void OnCreatureCreate(Creature* creature) override
        {
            InstanceScript::OnCreatureCreate(creature);

            // The first of the guardians to appear draws the one that stays away.
            for (uint32 entry : Guardians)
                if (creature->GetEntry() == entry && !instance->Is25ManRaid()
                    && !GetPersistentData(PERSIST_ABSENT_GUARDIAN))
                    StorePersistentData(PERSIST_ABSENT_GUARDIAN, urand(1, uint32(Guardians.size())));
        }

    private:
        static uint32 const CrystalHiddenPhase = 0x8000;

        static void RemoveRaidStates(Player* player)
        {
            for (uint32 spellId : RaidStates)
                DCPandariaMSV::RemoveAuraFor(player, spellId);
        }

        static void SetConsoleUsable(GameObject* console, bool usable)
        {
            if (usable)
            {
                console->SetGoState(GO_STATE_READY);
                console->RemoveGameObjectFlag(GO_FLAG_NOT_SELECTABLE | GO_FLAG_INTERACT_COND | GO_FLAG_IN_USE);
            }
            else
                console->SetGameObjectFlag(GO_FLAG_NOT_SELECTABLE);
        }

        void ShowCrystals(bool show)
        {
            for (uint32 type : { DATA_SHROUD_OF_REVERSAL, DATA_NULLIFICATION_BARRIER })
                if (GameObject* crystal = GetGameObject(type))
                {
                    crystal->SetPhaseMask(show ? PHASEMASK_NORMAL : CrystalHiddenPhase, true);
                    crystal->RemoveGameObjectFlag(GO_FLAG_NOT_SELECTABLE | GO_FLAG_IN_USE);
                }
        }
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_mogushan_vaults_InstanceMapScript(map);
    }
};

void AddSC_instance_mogushan_vaults_dc()
{
    new instance_mogushan_vaults();
}
