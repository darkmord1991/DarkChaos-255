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
 * Shado-Pan Monastery (map 959) instance script.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/ShadopanMonastery/instance_shadopan_monastery.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   instance_shadopan_monastery        map 959
 *
 * DC deltas vs LoA:
 *   * The state of Snowdrift's lesson and of the two archery ranges is persistent data, so a reload keeps the open
 *     fire wall and does not start a finished range again.
 *   * The counts of the defeated students and the places they kneel on live in the referee's script (Snowdrift's
 *     file). LoA kept them here and consumed the places inside GetGuidData().
 *   * The hate of the Taran Zhu fight lives in the boss script; only leaving the dungeon clears it here.
 *   * Snowdrift's quest giver at the exit (64387) stays hidden until Taran Zhu is done, on a reload too.
 *   * The lesson also starts without a game client: only a client sends area trigger 7088, so a group of bots stood in
 *     front of the fire wall for good. The way in shuts some seconds later (LoA: at once, on everybody four yards
 *     behind the first), and bots who are still outside are taken in.
 *   * No challenge mode, scenario, currency or achievement code.
 */

#include "Creature.h"
#include "CreatureAI.h"
#include "GameObject.h"
#include "InstanceMapScript.h"
#include "InstanceScript.h"
#include "Map.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "PlayerMovementMgr.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "../pandaria_script_helpers.h"
#include "shadopan_monastery_dc.h"
#include <vector>

using namespace ShadoPanMonastery;

namespace
{
DoorData const doorData[] =
{
    { GO_CLOUDSTRIKE_ENTRANCE, DATA_GU_CLOUDSTRIKE,   DOOR_TYPE_ROOM    },
    { GO_CLOUDSTRIKE_EXIT,     DATA_GU_CLOUDSTRIKE,   DOOR_TYPE_PASSAGE },
    { GO_SNOWDRIFT_DOJO_DOOR,  DATA_MASTER_SNOWDRIFT, DOOR_TYPE_ROOM    },
    { GO_SNOWDRIFT_EXIT,       DATA_MASTER_SNOWDRIFT, DOOR_TYPE_PASSAGE },
    { GO_SHA_ENTRANCE,         DATA_SHA_OF_VIOLENCE,  DOOR_TYPE_ROOM    },
    { GO_SHA_EXIT,             DATA_SHA_OF_VIOLENCE,  DOOR_TYPE_PASSAGE },
    { 0,                       0,                     DOOR_TYPE_ROOM    }
};

ObjectData const creatureData[] =
{
    { NPC_GU_CLOUDSTRIKE,    DATA_GU_CLOUDSTRIKE    },
    { NPC_MASTER_SNOWDRIFT,  DATA_MASTER_SNOWDRIFT  },
    { NPC_SHA_OF_VIOLENCE,   DATA_SHA_OF_VIOLENCE   },
    { NPC_TARAN_ZHU,         DATA_TARAN_ZHU         },
    { NPC_AZURE_SERPENT,     DATA_AZURE_SERPENT     },
    { NPC_SNOWDRIFT_REFEREE, DATA_SNOWDRIFT_REFEREE },
    { NPC_SNOWDRIFT_OUTRO,   DATA_SNOWDRIFT_OUTRO   },
    { 0,                     0                      }
};

ObjectData const gameObjectData[] =
{
    { GO_SNOWDRIFT_ENTRANCE,    DATA_SNOWDRIFT_ENTRANCE    },
    { GO_SNOWDRIFT_FIRE_WALL,   DATA_SNOWDRIFT_FIRE_WALL   },
    { GO_SNOWDRIFT_POSSESSIONS, DATA_SNOWDRIFT_POSSESSIONS },
    { GO_TARAN_ZHU_CACHE,       DATA_TARAN_ZHU_CACHE       },
    { GO_CONTAINMENT_OVERRIDE,  DATA_CONTAINMENT_OVERRIDE  },
    { GO_SHA_PRISON_1,          DATA_SHA_PRISON_1          },
    { GO_SHA_PRISON_2,          DATA_SHA_PRISON_2          },
    { GO_SHA_PRISON_3,          DATA_SHA_PRISON_3          },
    { 0,                        0                          }
};

std::array<Position, 3> const IceArcherPositions =
{{
    { 3670.379f, 2974.310f, 874.172f, 4.673f },
    { 3657.360f, 2996.389f, 863.440f, 4.952f },
    { 3673.500f, 2998.620f, 863.341f, 4.877f }
}};

std::array<Position, 3> const FireArcherPositions =
{{
    { 3978.959f, 2977.770f, 832.538f, 1.84f },
    { 3984.889f, 2979.379f, 832.414f, 1.84f },
    { 3971.669f, 2976.040f, 832.411f, 1.84f }
}};

uint32 const AREATRIGGER_BEFORE_SNOWDRIFT = 7088;
Position const LessonTerrace = { 3660.67f, 3021.65f, 804.9f, 1.0f };
Milliseconds const LessonDoorDelay = 6s;

enum ArcherTexts
{
    SAY_ARCHERS_BEGIN           = 0,
    SAY_ARCHERS_END             = 1
};
}

class instance_shadopan_monastery : public InstanceMapScript
{
public:
    instance_shadopan_monastery() : InstanceMapScript(SPMScriptName, MapShadoPanMonastery) { }

    struct instance_shadopan_monastery_InstanceMapScript : public InstanceScript
    {
        instance_shadopan_monastery_InstanceMapScript(Map* map) : InstanceScript(map)
        {
            SetHeaders(DataHeader);
            SetBossNumber(EncounterCount);
            SetPersistentDataCount(PERSIST_DATA_COUNT);
            LoadDoorData(doorData);
            LoadObjectData(creatureData, gameObjectData);

            scheduler.Schedule(1s, [this](TaskContext context)
            {
                CheckLessonStart();
                context.Repeat();
            });
        }

        void OnPlayerLeave(Player* player) override
        {
            InstanceScript::OnPlayerLeave(player);
            player->RemoveAurasDueToSpell(SPELL_HATRED);
            player->RemoveAurasDueToSpell(SPELL_HAZE_OF_HATE);
            player->RemoveAurasDueToSpell(SPELL_HAZE_OF_HATE_VISUAL);
        }

        void OnCreatureCreate(Creature* creature) override
        {
            InstanceScript::OnCreatureCreate(creature);

            // The freed Snowdrift waits at the exit once Taran Zhu is himself again; the outro of the fight shows him.
            if (creature->GetEntry() == NPC_SNOWDRIFT_OUTRO && GetBossState(DATA_TARAN_ZHU) != DONE)
            {
                creature->RemoveNpcFlag(UNIT_NPC_FLAG_QUESTGIVER);
                creature->SetVisible(false);
            }
        }

        void OnGameObjectCreate(GameObject* go) override
        {
            InstanceScript::OnGameObjectCreate(go);

            // The object is not in the map's store yet, so it is handed over instead of looked up.
            uint32 const lessonState = GetData(DATA_SNOWDRIFT_EVENT);
            if (go->GetEntry() == GO_SNOWDRIFT_ENTRANCE)
                HandleGameObject(ObjectGuid::Empty, lessonState != IN_PROGRESS, go);
            else if (go->GetEntry() == GO_SNOWDRIFT_FIRE_WALL)
                HandleGameObject(ObjectGuid::Empty, lessonState == DONE, go);
        }

        bool SetBossState(uint32 type, EncounterState state) override
        {
            if (!InstanceScript::SetBossState(type, state))
                return false;

            if (state == DONE)
            {
                if (type == DATA_MASTER_SNOWDRIFT)
                    ShowChest(DATA_SNOWDRIFT_POSSESSIONS);
                else if (type == DATA_TARAN_ZHU)
                    ShowChest(DATA_TARAN_ZHU_CACHE);
            }

            return true;
        }

        void SetData(uint32 type, uint32 data) override
        {
            switch (type)
            {
                case DATA_SNOWDRIFT_EVENT:
                    if (GetData(DATA_SNOWDRIFT_EVENT) == DONE)
                        break;

                    _lessonState = data;
                    if (data == DONE)
                        StorePersistentData(PERSIST_SNOWDRIFT_EVENT_DONE, 1);

                    UpdateLessonDoors();
                    if (data == IN_PROGRESS)
                    {
                        DCPandariaSPM::GatherBots(instance, LessonTerrace, 30.0f, 10.0f);
                        DCPandariaSPM::SendAction(this, DATA_MASTER_SNOWDRIFT, ACTION_SNOWDRIFT_START_LESSON);
                    }
                    break;
                case DATA_ICE_ARCHERY:
                    SetArchery(PERSIST_ICE_ARCHERY_DONE, _iceArchers, NPC_ICE_ARCHER, IceArcherPositions, data);
                    break;
                case DATA_FIRE_ARCHERY:
                    SetArchery(PERSIST_FIRE_ARCHERY_DONE, _fireArchers, NPC_FIRE_ARCHER, FireArcherPositions, data);
                    break;
                default:
                    break;
            }
        }

        uint32 GetData(uint32 type) const override
        {
            switch (type)
            {
                case DATA_SNOWDRIFT_EVENT:
                    return GetPersistentData(PERSIST_SNOWDRIFT_EVENT_DONE) ? uint32(DONE) : _lessonState;
                case DATA_ICE_ARCHERY:
                    return GetArchery(PERSIST_ICE_ARCHERY_DONE, _iceArchers);
                case DATA_FIRE_ARCHERY:
                    return GetArchery(PERSIST_FIRE_ARCHERY_DONE, _fireArchers);
                default:
                    return 0;
            }
        }

    private:
        // The way in is shut while the lesson runs; the fire wall behind it falls when the lesson is over.
        void UpdateLessonDoors()
        {
            uint32 const state = GetData(DATA_SNOWDRIFT_EVENT);
            HandleGameObject(DATA_SNOWDRIFT_FIRE_WALL, state == DONE);
            if (state != IN_PROGRESS)
            {
                HandleGameObject(DATA_SNOWDRIFT_ENTRANCE, true);
                return;
            }

            scheduler.Schedule(LessonDoorDelay, [this](TaskContext /*context*/)
            {
                HandleGameObject(DATA_SNOWDRIFT_ENTRANCE, GetData(DATA_SNOWDRIFT_EVENT) != IN_PROGRESS);
            });
        }

        // What the area trigger does for a player with a game client. After a wipe it waits until everybody is back.
        // Bots start the lesson only when no human is here: the door would shut in front of that player.
        void CheckLessonStart()
        {
            uint32 const state = GetData(DATA_SNOWDRIFT_EVENT);
            if (state == IN_PROGRESS || state == DONE || !GetCreature(DATA_MASTER_SNOWDRIFT))
                return;

            bool hasHuman = false;
            bool isHumanThere = false;
            bool isBotThere = false;
            for (auto const& ref : instance->GetPlayers())
            {
                Player* player = ref.GetSource();
                if (!player || player->IsGameMaster())
                    continue;

                if (state == FAIL && (!player->IsAlive() || player->HealthBelowPct(80)))
                    return;

                bool const isBot = DCPandariaSPM::IsBot(player);
                hasHuman = hasHuman || !isBot;
                if (player->IsAlive() && !player->GetMovementMgr().IsBeingTeleported() &&
                    player->IsInAreaTriggerRadius(sObjectMgr->GetAreaTrigger(AREATRIGGER_BEFORE_SNOWDRIFT)))
                {
                    isHumanThere = isHumanThere || !isBot;
                    isBotThere = isBotThere || isBot;
                }
            }

            if (hasHuman ? isHumanThere : isBotThere)
                SetData(DATA_SNOWDRIFT_EVENT, IN_PROGRESS);
        }

        // The two chests have a negative spawn time: they stand there only for as long as a script shows them.
        void ShowChest(uint32 type)
        {
            if (GameObject* chest = GetGameObject(type))
                DoRespawnGameObject(chest->GetGUID(), DAY);
        }

        uint32 GetArchery(uint32 persistentIndex, std::vector<ObjectGuid> const& archers) const
        {
            if (GetPersistentData(persistentIndex))
                return DONE;

            return archers.empty() ? NOT_STARTED : IN_PROGRESS;
        }

        void SetArchery(uint32 persistentIndex, std::vector<ObjectGuid>& archers, uint32 entry,
            std::array<Position, 3> const& positions, uint32 state)
        {
            if (GetArchery(persistentIndex, archers) == state)
                return;

            if (state == IN_PROGRESS)
            {
                for (Position const& position : positions)
                    if (Creature* archer = instance->SummonCreature(entry, position))
                        archers.push_back(archer->GetGUID());

                if (!archers.empty())
                    DCPandaria::SayIfText(instance->GetCreature(archers.back()), SAY_ARCHERS_BEGIN);
            }
            else if (state == DONE)
            {
                if (!archers.empty())
                    DCPandaria::SayIfText(instance->GetCreature(archers.back()), SAY_ARCHERS_END);

                for (ObjectGuid const& guid : archers)
                    if (Creature* archer = instance->GetCreature(guid))
                        archer->DespawnOrUnsummon();

                archers.clear();
                StorePersistentData(persistentIndex, 1);
            }
        }

        std::vector<ObjectGuid> _iceArchers;
        std::vector<ObjectGuid> _fireArchers;
        uint32 _lessonState = NOT_STARTED;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_shadopan_monastery_InstanceMapScript(map);
    }
};

void AddSC_instance_shadopan_monastery_dc()
{
    new instance_shadopan_monastery();
}
