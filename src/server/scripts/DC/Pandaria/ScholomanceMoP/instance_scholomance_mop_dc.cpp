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
 * Scholomance of Pandaria (map 1007) instance script.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/EasternKingdoms/Scholomance/instance_scholomance.cpp at 02665d9f; the lessons come from
 * boss_grandmaster_gandling.cpp beside it). LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   instance_scholomance_mop_dc        map 1007
 *
 * The old Scholomance (map 289) has the core's script instance_scholomance, DC's own version of it (map 822) has
 * instance_scholomance_dc.
 *
 * DC deltas vs LoA:
 *   * The lessons of Darkmaster Gandling are kept here, not in the boss: a player is brought back out of the closed
 *     room when the time is over, when he dies, when the fight ends, and also when he logged out in there and comes
 *     back later. LoA left him behind the door. A bot is brought back earlier, and after a passed lesson too.
 *   * When the fight ends without success, the pupils of all six rooms are alive again and the doors shut.
 *   * Chillheart's upper door opens for whoever comes near it: a bot does not click it.
 *   * A reloaded instance knows how far it was: chest, skull and Lilian Voss are where they belong.
 *   * No challenge mode, scenario or achievement data.
 */

#include "Creature.h"
#include "GameObject.h"
#include "InstanceMapScript.h"
#include "InstanceScript.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "PlayerMovementMgr.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "scholomance_mop_dc.h"
#include <array>
#include <map>
#include <vector>

using namespace ScholomanceMoP;

namespace
{
DoorData const doorData[] =
{
    { GO_CHILLHEART_EXIT_DOOR,  DATA_CHILLHEART, DOOR_TYPE_PASSAGE },
    { GO_JANDICE_DOOR,          DATA_JANDICE,    DOOR_TYPE_ROOM    },
    { GO_RATTLEGORE_DOOR,       DATA_JANDICE,    DOOR_TYPE_PASSAGE },
    { GO_RATTLEGORE_DOOR,       DATA_RATTLEGORE, DOOR_TYPE_ROOM    },
    { GO_RATTLEGORE_EXIT_DOOR,  DATA_RATTLEGORE, DOOR_TYPE_PASSAGE },
    { GO_LILIAN_DOOR,           DATA_LILIAN,     DOOR_TYPE_ROOM    },
    { GO_LILIAN_CHEST_DOOR,     DATA_LILIAN,     DOOR_TYPE_PASSAGE },
    { GO_LILIAN_EXIT_DOOR,      DATA_LILIAN,     DOOR_TYPE_PASSAGE },
    { GO_GANDLING_DOOR_1,       DATA_GANDLING,   DOOR_TYPE_ROOM    },
    { GO_GANDLING_DOOR_2,       DATA_GANDLING,   DOOR_TYPE_ROOM    },
    { 0,                        0,               DOOR_TYPE_ROOM    }
};

ObjectData const creatureData[] =
{
    { NPC_CHILLHEART,           DATA_CHILLHEART      },
    { NPC_PHYLACTERY,           DATA_PHYLACTERY      },
    { NPC_ICE_WALL,             DATA_ICE_WALL        },
    { NPC_JANDICE,              DATA_JANDICE         },
    { NPC_RATTLEGORE,           DATA_RATTLEGORE      },
    { NPC_LILIAN,               DATA_LILIAN          },
    { NPC_GANDLING_INTRO,       DATA_GANDLING_INTRO  },
    { NPC_GANDLING,             DATA_GANDLING        },
    { NPC_TALKING_SKULL,        DATA_TALKING_SKULL   },
    { 0,                        0                    }
};

ObjectData const gameObjectData[] =
{
    { GO_CHILLHEART_INTRO_DOOR, DATA_CHILLHEART_DOOR             },
    { GO_COFFER,                DATA_LILIAN_CHEST                },
    { GO_ROOM_EAST_LOW,         uint32(DATA_ROOM_DOOR) + ROOM_EAST_LOW   },
    { GO_ROOM_NORTH_LOW,        uint32(DATA_ROOM_DOOR) + ROOM_NORTH_LOW  },
    { GO_ROOM_WEST_LOW,         uint32(DATA_ROOM_DOOR) + ROOM_WEST_LOW   },
    { GO_ROOM_EAST_HIGH,        uint32(DATA_ROOM_DOOR) + ROOM_EAST_HIGH  },
    { GO_ROOM_NORTH_HIGH,       uint32(DATA_ROOM_DOOR) + ROOM_NORTH_HIGH },
    { GO_ROOM_WEST_HIGH,        uint32(DATA_ROOM_DOOR) + ROOM_WEST_HIGH  },
    { 0,                        0                                }
};

float const IntroDoorRange = 30.0f;             // a group of bots stops 18 yards before a shut door
Milliseconds const TalkLimit = 150s;            // Rattlegore does not wait longer for the two who talk in his hall

// Lessons, in seconds. A pupil is somewhere else for a moment while the teleport runs.
uint32 const LessonTime = 60;
uint32 const LessonTimeBot = 35;
uint32 const LessonGrace = 4;
int32 const LessonHealthBot = 30;               // percent
}

class instance_scholomance_mop_dc : public InstanceMapScript
{
public:
    instance_scholomance_mop_dc() : InstanceMapScript(SMCScriptName, MapScholomance) { }

    struct instance_scholomance_mop_dc_InstanceMapScript : public InstanceScript
    {
        instance_scholomance_mop_dc_InstanceMapScript(Map* map) : InstanceScript(map)
        {
            SetHeaders(DataHeader);
            SetBossNumber(EncounterCount);
            LoadDoorData(doorData);
            LoadObjectData(creatureData, gameObjectData);

            scheduler.Schedule(1s, [this](TaskContext context)
            {
                CheckIntroDoor();
                CheckRooms();
                context.Repeat(1s);
            });
        }

        void OnCreatureCreate(Creature* creature) override
        {
            InstanceScript::OnCreatureCreate(creature);

            switch (creature->GetEntry())
            {
                case NPC_FRESH_SUBJECT:
                case NPC_EXPIRED_SUBJECT:
                {
                    // They wait for the lesson: nobody shall draw them through a closed door
                    creature->SetReactState(REACT_DEFENSIVE);
                    uint8 const room = DCPandariaSMC::RoomOf(creature->GetHomePosition());
                    if (room != ROOM_NONE && creature->GetSpawnId())
                        _subjects[room][creature->GetSpawnId()] = creature->GetEntry();
                    break;
                }
                default:
                    break;
            }
        }

        void OnGameObjectCreate(GameObject* go) override
        {
            InstanceScript::OnGameObjectCreate(go);

            switch (go->GetEntry())
            {
                case GO_CHILLHEART_INTRO_DOOR:
                    if (IsBossDone(DATA_CHILLHEART))
                        HandleGameObject(ObjectGuid::Empty, true, go);
                    break;
                case GO_COFFER:
                    if (IsBossDone(DATA_LILIAN))
                        go->RemoveGameObjectFlag(GO_FLAG_NOT_SELECTABLE);
                    break;
                default:
                    break;
            }
        }

        bool SetBossState(uint32 type, EncounterState state) override
        {
            EncounterState const before = GetBossState(type);
            if (!InstanceScript::SetBossState(type, state))
                return false;

            if (Creature* skull = GetCreature(DATA_TALKING_SKULL))
                if (skull->IsAIEnabled)
                    skull->AI()->SetData(type, state);

            switch (type)
            {
                case DATA_CHILLHEART:
                    HandleGameObject(DATA_CHILLHEART_DOOR, state != IN_PROGRESS);
                    break;
                case DATA_JANDICE:
                    if (state == DONE)
                        StartTalk();
                    break;
                case DATA_LILIAN:
                    if (state == DONE)
                        if (GameObject* coffer = GetGameObject(DATA_LILIAN_CHEST))
                            coffer->RemoveGameObjectFlag(GO_FLAG_NOT_SELECTABLE);
                    break;
                case DATA_GANDLING:
                    if (before == IN_PROGRESS)
                        EndLessons(state != DONE);
                    break;
                default:
                    break;
            }

            return true;
        }

        uint32 GetData(uint32 type) const override
        {
            switch (type)
            {
                case DATA_HALL_FREE:
                    return IsBossDone(DATA_JANDICE) && !_talkRunning;
                case DATA_LESSON:
                    return uint32(GetFreeRooms().size());
                default:
                    return 0;
            }
        }

        void SetData(uint32 type, uint32 data) override
        {
            if (type == DATA_HALL_FREE && data)
                _talkRunning = false;
        }

        // A player is sent to a lesson. Nothing happens when no room is left.
        void SetGuidData(uint32 type, ObjectGuid guid) override
        {
            if (type != DATA_LESSON)
                return;

            Player* pupil = ObjectAccessor::GetPlayer(instance, guid);
            if (!pupil || !pupil->IsAlive() || pupil->GetMovementMgr().IsBeingTeleported())
                return;

            std::vector<uint8> const rooms = GetFreeRooms();
            if (rooms.empty())
                return;

            uint8 const room = rooms[urand(0, uint32(rooms.size()) - 1)];
            _lessons[room] = { guid, 0 };
            pupil->NearTeleportTo(RoomPos[room].GetPositionX(), RoomPos[room].GetPositionY(),
                RoomPos[room].GetPositionZ(), RoomPos[room].GetOrientation());
        }

    private:
        struct Lesson
        {
            ObjectGuid pupil;
            uint32 seconds = 0;
        };

        void CheckIntroDoor()
        {
            GameObject* door = GetGameObject(DATA_CHILLHEART_DOOR);
            if (!door || door->GetGoState() == GO_STATE_ACTIVE || GetBossState(DATA_CHILLHEART) == IN_PROGRESS)
                return;

            for (auto const& ref : instance->GetPlayers())
                if (Player* player = ref.GetSource())
                    if (DCPandariaSMC::CanFight(player) && player->IsWithinDistInMap(door, IntroDoorRange))
                    {
                        HandleGameObject(ObjectGuid::Empty, true, door);
                        return;
                    }
        }

        void StartTalk()
        {
            Creature* gandling = GetCreature(DATA_GANDLING_INTRO);
            if (!gandling || !gandling->IsAlive())
                return;

            _talkRunning = true;
            DCPandariaSMC::SendAction(gandling, ACTION_TALK);
            scheduler.Schedule(TalkLimit, [this](TaskContext /*context*/)
            {
                _talkRunning = false;
            });
        }

        bool IsRoomOpen(uint8 room) const
        {
            GameObject const* door = instance->GetGameObject(GetObjectGuid(DATA_ROOM_DOOR + room));
            return door && door->GetGoState() == GO_STATE_ACTIVE;
        }

        // Living ones first: a corpse and its successor have the same spawn id for a while
        Creature* GetSubject(ObjectGuid::LowType spawnId) const
        {
            Creature* found = nullptr;
            auto const bounds = instance->GetCreatureBySpawnIdStore().equal_range(spawnId);
            for (auto itr = bounds.first; itr != bounds.second; ++itr)
                if (!found || itr->second->IsAlive())
                    found = itr->second;

            return found;
        }

        std::vector<Creature*> GetLivingSubjects(uint8 room) const
        {
            std::vector<Creature*> living;
            for (auto const& [spawnId, entry] : _subjects[room])
                if (Creature* subject = GetSubject(spawnId))
                    if (subject->IsAlive() && subject->IsAIEnabled)
                        living.push_back(subject);

            return living;
        }

        bool HasExpired(uint8 room) const
        {
            for (auto const& [spawnId, entry] : _subjects[room])
                if (entry == NPC_EXPIRED_SUBJECT)
                    if (Creature const* subject = GetSubject(spawnId))
                        if (subject->IsAlive())
                            return true;

            return false;
        }

        // The rooms that can take a pupil
        std::vector<uint8> GetFreeRooms() const
        {
            std::vector<uint8> rooms;
            for (uint8 room = 0; room < ROOM_COUNT; ++room)
                if (_lessons[room].pupil.IsEmpty() && !IsRoomOpen(room) && HasExpired(room))
                    rooms.push_back(room);

            return rooms;
        }

        void CheckRooms()
        {
            bool const fight = GetBossState(DATA_GANDLING) == IN_PROGRESS;

            for (uint8 room = 0; room < ROOM_COUNT; ++room)
                if (!_lessons[room].pupil.IsEmpty())
                    CheckLesson(room);

            // Nobody else belongs into a closed room: he logged out in there, or the door fell shut behind him
            for (auto const& ref : instance->GetPlayers())
                if (Player* player = ref.GetSource())
                {
                    if (player->IsGameMaster() || player->GetMovementMgr().IsBeingTeleported())
                        continue;

                    uint8 const room = DCPandariaSMC::RoomOf(player->GetPosition());
                    if (room == ROOM_NONE || IsRoomOpen(room) || (fight && _lessons[room].pupil == player->GetGUID()))
                        continue;

                    TakeOut(player);
                }
        }

        void CheckLesson(uint8 room)
        {
            Lesson& lesson = _lessons[room];
            ++lesson.seconds;

            Player* pupil = ObjectAccessor::GetPlayer(instance, lesson.pupil);
            if (!pupil || !pupil->IsAlive())
            {
                if (pupil)
                    TakeOut(pupil);
                EndLesson(room);
                return;
            }

            if (pupil->GetMovementMgr().IsBeingTeleported() || DCPandariaSMC::RoomOf(pupil->GetPosition()) != room)
            {
                if (lesson.seconds > LessonGrace)
                    EndLesson(room);
                return;
            }

            bool const bot = DCPandariaSMC::IsBot(pupil);
            if (!HasExpired(room))
            {
                HandleGameObject(DATA_ROOM_DOOR + room, true);
                if (bot)
                    TakeOut(pupil);
                EndLesson(room);
                return;
            }

            if (lesson.seconds >= (bot ? LessonTimeBot : LessonTime)
                || (bot && pupil->HealthBelowPct(LessonHealthBot)))
            {
                TakeOut(pupil);
                EndLesson(room);
                return;
            }

            for (Creature* subject : GetLivingSubjects(room))
                if (!subject->IsInCombat() && !subject->IsInEvadeMode())
                    subject->AI()->AttackStart(pupil);
        }

        void TakeOut(Player* player)
        {
            player->NearTeleportTo(GandlingHallPos.GetPositionX(), GandlingHallPos.GetPositionY(),
                GandlingHallPos.GetPositionZ(), GandlingHallPos.GetOrientation());
        }

        // The subjects who are left go back to their places
        void EndLesson(uint8 room)
        {
            _lessons[room] = { };
            for (Creature* subject : GetLivingSubjects(room))
                if (subject->IsInCombat())
                    subject->AI()->EnterEvadeMode();
        }

        // The next round of CheckRooms brings the pupils back
        void EndLessons(bool again)
        {
            for (uint8 room = 0; room < ROOM_COUNT; ++room)
            {
                EndLesson(room);
                if (!again)
                    continue;

                HandleGameObject(DATA_ROOM_DOOR + room, false);
                for (auto const& [spawnId, entry] : _subjects[room])
                {
                    Creature* subject = GetSubject(spawnId);
                    if (!subject)
                        instance->ForceCreatureRespawn(spawnId);
                    else if (!subject->IsAlive())
                    {
                        subject->Respawn(true);
                        subject->SetReactState(REACT_DEFENSIVE);
                    }
                }
            }
        }

        std::array<Lesson, ROOM_COUNT> _lessons;
        std::array<std::map<ObjectGuid::LowType, uint32>, ROOM_COUNT> _subjects;     // spawn id, entry
        bool _talkRunning = false;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_scholomance_mop_dc_InstanceMapScript(map);
    }
};

void AddSC_instance_scholomance_mop_dc()
{
    new instance_scholomance_mop_dc();
}
