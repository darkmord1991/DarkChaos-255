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
 * Gate of the Setting Sun (map 962) instance script.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/GateOfTheSettingSun/instance_gate_of_the_setting_sun.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   instance_gate_of_the_setting_sun    map 962
 *
 * DC deltas vs LoA:
 *   * Every place that starts something with an area trigger is also looked after by the instance itself: playerbots
 *     send no area triggers.
 *   * The broken corners of the wall use the "damaged" model, not the "destroyed" one: this core takes the collision
 *     away from a destroyed building, and the corners are the only floor on the way.
 *   * Helpers for playerbots: they are put beside their humans at the lift and below the wall, and a group without a
 *     human lights the signal flame and leaves the wall by itself (HelpBots).
 *   * The lift is moved by its levers through this script. MoP's client events for them do not exist here.
 *   * The state of the doors, corners and the flame is read again when the objects are created, so a reload keeps it.
 *   * Gliders come without a switch: their spawners only tick while somebody is near enough to see them.
 *   * The cinematic of the signal flame (265) is not in this client and is left out.
 */

#include "Creature.h"
#include "GameObject.h"
#include "GameTime.h"
#include "InstanceMapScript.h"
#include "InstanceScript.h"
#include "Map.h"
#include "PlayerMovementMgr.h"
#include "Random.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "TaskScheduler.h"
#include "TemporarySummon.h"
#include "../pandaria_script_helpers.h"
#include "gate_of_the_setting_sun_dc.h"
#include <algorithm>

using namespace GateOfTheSettingSun;

namespace
{
enum PersistentData
{
    PERSISTENT_FIRST_DOOR           = 0,
    PERSISTENT_CORNER_A             = 1,
    PERSISTENT_CORNER_B             = 2,
    PERSISTENT_BRAZIER              = 3,
    PERSISTENT_COUNT                = 4
};

enum Misc
{
    SPELL_GATE_EXPLOSION            = 115456,

    QUEST_LIGHTING_THE_WAY          = 31363,

    SAY_FALL_DEFENDER               = 0,

    // The lift needs 11.7 seconds for one way.
    LIFT_TRAVEL_TIME                = 12000
};

DoorData const doorData[] =
{
    { GO_KIPTILAK_WALLS, DATA_KIPTILAK, DOOR_TYPE_ROOM    },
    { GO_KIPTILAK_EXIT,  DATA_KIPTILAK, DOOR_TYPE_PASSAGE },
    { GO_RIMOK_DOOR,     DATA_RIMOK,    DOOR_TYPE_ROOM    },
    { GO_RAIGONN_DOOR,   DATA_RAIGONN,  DOOR_TYPE_ROOM    },
    { GO_COURTYARD_EXIT, DATA_RAIGONN,  DOOR_TYPE_PASSAGE },
    { 0,                 0,             DOOR_TYPE_ROOM    }
};

ObjectData const creatureData[] =
{
    { NPC_KIPTILAK,         DATA_KIPTILAK       },
    { NPC_GADOK,            DATA_GADOK          },
    { NPC_RIMOK,            DATA_RIMOK          },
    { NPC_RAIGONN,          DATA_RAIGONN        },
    { NPC_WEAK_SPOT,        DATA_WEAK_SPOT      },
    { NPC_SPINE_DEFENDER_A, DATA_DEFENDER_A     },
    { NPC_SPINE_DEFENDER_B, DATA_DEFENDER_B     },
    { NPC_SPINE_TRAINEE,    DATA_TRAINEE        },
    { NPC_BLAST_TARGET_A,   DATA_BLAST_TARGET_A },
    { NPC_BLAST_TARGET_B,   DATA_BLAST_TARGET_B },
    { NPC_BLAST_TARGET_C,   DATA_BLAST_TARGET_C },
    { 0,                    0                   }
};

ObjectData const gameObjectData[] =
{
    { GO_ENTRANCE_DOOR,    DATA_ENTRANCE_DOOR    },
    { GO_WALL_A,           DATA_WALL_A           },
    { GO_WALL_B,           DATA_WALL_B           },
    { GO_WALL_C,           DATA_WALL_C           },
    { GO_GREAT_DOOR_LEFT,  DATA_GREAT_DOOR_LEFT  },
    { GO_GREAT_DOOR_RIGHT, DATA_GREAT_DOOR_RIGHT },
    { GO_SIGNAL_FIRE,      DATA_SIGNAL_FIRE      },
    { GO_SIGNAL_BRAZIER,   DATA_SIGNAL_BRAZIER   },
    { GO_LIFT,             DATA_LIFT_PLATFORM    },
    { 0,                   0                     }
};

struct EventPlace
{
    uint32 Type;
    Position Center;
    float Radius;
    float Height;
};

// The centres of the area triggers 8359, 7332, 7665, 7104 and 8395.
EventPlace const EventPlaces[] =
{
    { DATA_FIRST_DOOR,   { 722.43f,  2183.41f, 389.45f, 0.0f }, 14.0f, 12.0f },
    { DATA_CORNER_A,     { 792.63f,  2304.68f, 381.24f, 0.0f }, 12.0f, 8.0f  },
    { DATA_CORNER_B,     { 1042.69f, 2366.55f, 391.93f, 0.0f }, 9.0f,  8.0f  },
    { DATA_BEFORE_GADOK, { 1163.53f, 2304.0f,  387.95f, 0.0f }, 14.0f, 8.0f  },
    { DATA_GADOK_INTRO,  { 1194.99f, 2304.4f,  430.79f, 0.0f }, 14.0f, 5.0f  }
};

// The defenders that are thrown off the wall at the first corner, and who comes instead.
Position const FallPos = { 848.846f, 2309.806f, 323.225f, 0.0f };

struct WallJumper
{
    uint32 Entry;
    Position From;
    Position To;
};

WallJumper const WallJumpers[] =
{
    { NPC_INFILTRATOR, { 857.320f, 2291.856f, 358.106f, 3.14f }, { 836.12f, 2297.17f,  381.559f, 3.14f } },
    { NPC_INFILTRATOR, { 855.458f, 2301.396f, 358.106f, 3.14f }, { 836.12f, 2304.519f, 381.559f, 3.14f } },
    { NPC_INFILTRATOR, { 854.624f, 2310.943f, 358.106f, 3.14f }, { 836.12f, 2311.398f, 381.559f, 3.14f } },
    { NPC_WIND_SHAPER, { 855.435f, 2320.992f, 358.106f, 3.14f }, { 836.12f, 2317.552f, 381.526f, 3.14f } }
};

struct GuardPlace
{
    uint32 Entry;
    Position Pos;
};

// Before Ri'mok's place, as soon as the signal flame burns
GuardPlace const RimokGuards[] =
{
    { NPC_INFILTRATOR, { 1330.749f, 2306.479f, 394.850f, 5.644f } },
    { NPC_INFILTRATOR, { 1326.307f, 2293.109f, 394.410f, 6.257f } },
    { NPC_INFILTRATOR, { 1298.777f, 2311.440f, 387.603f, 5.894f } },
    { NPC_INFILTRATOR, { 1298.012f, 2297.214f, 387.091f, 0.035f } },
    { NPC_WIND_SHAPER, { 1304.326f, 2304.470f, 388.528f, 5.950f } },
    { NPC_WIND_SHAPER, { 1335.018f, 2299.159f, 395.390f, 5.843f } },
    { NPC_RIMOK_GUARD, { 1328.948f, 2297.317f, 394.766f, 5.784f } },
    { NPC_RIMOK_GUARD, { 1298.430f, 2301.514f, 387.297f, 5.941f } }
};

Position const BrazierPos = { 1376.82f, 2280.45f, 401.59f, 0.0f };
Position const BrazierGroupPos = { 1370.0f, 2283.6f, 402.328f, 2.70f };

// The tower of Striker Ga'dok: the lift shaft and one safe place above and below
Position const LiftShaft = { 1195.28f, 2304.54f, 430.85f, 0.0f };
Position const TowerTopPos = { 1201.89f, 2319.73f, 430.95f, 4.71f };
Position const TowerBottomPos = { 1212.49f, 2300.65f, 388.10f, 3.14f };
float const TowerRadius = 45.0f;
float const TowerTopHeight = 428.0f;
float const TowerBottomHeight = 392.0f;

// Below the ropes, between the wall and the courtyard
Position const CourtyardPos = { 858.0f, 2300.0f, 296.30f, 0.0f };
float const WallHeight = 360.0f;
float const CourtyardHeight = 330.0f;

uint32 const CheckInterval = 2 * IN_MILLISECONDS;
}

class instance_gate_of_the_setting_sun : public InstanceMapScript
{
public:
    instance_gate_of_the_setting_sun() : InstanceMapScript(GSSScriptName, MapGateOfTheSettingSun) { }

    struct instance_gate_of_the_setting_sun_InstanceMapScript : public InstanceScript
    {
        instance_gate_of_the_setting_sun_InstanceMapScript(Map* map) : InstanceScript(map)
        {
            SetHeaders(DataHeader);
            SetBossNumber(EncounterCount);
            SetPersistentDataCount(PERSISTENT_COUNT);
            LoadDoorData(doorData);
            LoadObjectData(creatureData, gameObjectData);
        }

        void OnCreatureCreate(Creature* creature) override
        {
            InstanceScript::OnCreatureCreate(creature);

            switch (creature->GetEntry())
            {
                case NPC_BOMBARDER:
                    _bombarders.push_back(creature->GetGUID());
                    break;
                case NPC_BOMB_STALKER:
                    _bombStalkers.push_back(creature->GetGUID());
                    break;
                case NPC_FALL_DEFENDER:
                    _fallDefenders.push_back(creature->GetGUID());
                    break;
                case NPC_ADD_GENERATOR:
                    _generators.push_back(creature->GetGUID());
                    break;
                case NPC_ROPE:
                    _ropes.push_back(creature->GetGUID());
                    break;
                case NPC_ARTILLERY:
                    _artillery.push_back(creature->GetGUID());
                    ApplyArtillery(creature);
                    break;
                case NPC_ARTILLERY_TO_WALL:
                    _artilleryToWall.push_back(creature->GetGUID());
                    ApplyArtillery(creature);
                    break;
                case NPC_RIMOK:
                    // The flame burned before a restart: his guards are not in the database.
                    if (IsBrazierLit() && !IsBossDone(DATA_RIMOK))
                        scheduler.Schedule(2s, [this](TaskContext const& /*context*/) { SummonRimokGuards(); });
                    break;
                default:
                    break;
            }
        }

        void OnCreatureRemove(Creature* creature) override
        {
            InstanceScript::OnCreatureRemove(creature);

            if (creature->GetEntry() == NPC_BOMBARDER)
                _bombarders.erase(std::remove(_bombarders.begin(), _bombarders.end(), creature->GetGUID()),
                    _bombarders.end());
        }

        void OnGameObjectCreate(GameObject* go) override
        {
            InstanceScript::OnGameObjectCreate(go);

            // The object is not in the map's store yet, so it is handed over instead of looked up.
            switch (go->GetEntry())
            {
                case GO_ENTRANCE_DOOR:
                    HandleGameObject(ObjectGuid::Empty, GetPersistentData(PERSISTENT_FIRST_DOOR) == DONE, go);
                    break;
                case GO_SIGNAL_FIRE:
                    HandleGameObject(ObjectGuid::Empty, IsBrazierLit(), go);
                    break;
                case GO_SIGNAL_BRAZIER:
                    ApplyBrazier(go);
                    break;
                case GO_MANTID_BOMB:
                    _bombs.push_back(go->GetGUID());
                    if (IsBossDone(DATA_KIPTILAK))
                        HideObject(go);
                    break;
                case GO_GREAT_DOOR_LEFT:
                case GO_GREAT_DOOR_RIGHT:
                    if (IsBossDone(DATA_RIMOK))
                        HideObject(go);
                    break;
                case GO_WALL_A:
                case GO_WALL_B:
                case GO_WALL_C:
                    // The other model can only be put in place once the object is in the world.
                    scheduler.Schedule(1s, [this](TaskContext const& /*context*/) { ApplyCorners(); });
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
                case DATA_KIPTILAK:
                    if (state == DONE)
                        for (ObjectGuid const& guid : _bombs)
                            if (GameObject* bomb = instance->GetGameObject(guid))
                                HideObject(bomb);
                    break;
                case DATA_GADOK:
                    if (state == DONE)
                        if (GameObject* brazier = GetGameObject(DATA_SIGNAL_BRAZIER))
                            ApplyBrazier(brazier);
                    break;
                case DATA_RIMOK:
                    if (state == IN_PROGRESS)
                        StartGenerators();
                    else
                        for (ObjectGuid const& guid : _generators)
                            DCPandariaGSS::SendAction(instance->GetCreature(guid), ACTION_STOP_SPAWNING);

                    if (state == DONE)
                        BreakOuterGate();
                    break;
                default:
                    break;
            }

            return true;
        }

        void SetData(uint32 type, uint32 data) override
        {
            switch (type)
            {
                case DATA_FIRST_DOOR:
                    OpenFirstDoor();
                    break;
                case DATA_CORNER_A:
                    if (DestroyCorner(PERSISTENT_CORNER_A, DATA_BLAST_TARGET_A))
                        StormTheWall();
                    break;
                case DATA_CORNER_B:
                    DestroyCorner(PERSISTENT_CORNER_B, DATA_BLAST_TARGET_B);
                    break;
                case DATA_BEFORE_GADOK:
                    EnterTower();
                    break;
                case DATA_GADOK_INTRO:
                    _gadokIntro = true;
                    DCPandariaGSS::SendAction(GetCreature(DATA_GADOK), ACTION_INTRO);
                    break;
                case DATA_BRAZIER:
                    LightBrazier();
                    break;
                case DATA_LIFT:
                    MoveLift();
                    break;
                case DATA_ARTILLERY:
                    _artilleryState = data;
                    for (ObjectGuid const& guid : _artillery)
                        if (Creature* artillery = instance->GetCreature(guid))
                            ApplyArtillery(artillery);
                    for (ObjectGuid const& guid : _artilleryToWall)
                        if (Creature* artillery = instance->GetCreature(guid))
                            ApplyArtillery(artillery);
                    break;
                default:
                    break;
            }
        }

        uint32 GetData(uint32 type) const override
        {
            switch (type)
            {
                case DATA_BRAZIER:
                    return IsBrazierLit() ? DONE : NOT_STARTED;
                case DATA_ARTILLERY:
                    return _artilleryState;
                default:
                    return 0;
            }
        }

        ObjectGuid GetGuidData(uint32 type) const override
        {
            GuidVector const* guids = nullptr;
            if (type == DATA_RANDOM_BOMBARDER)
                guids = &_bombarders;
            else if (type == DATA_RANDOM_BOMB_STALKER)
                guids = &_bombStalkers;

            if (!guids || guids->empty())
                return ObjectGuid::Empty;

            return (*guids)[urand(0, uint32(guids->size()) - 1)];
        }

        void Update(uint32 diff) override
        {
            InstanceScript::Update(diff);

            if (_checkTimer > diff)
            {
                _checkTimer -= diff;
                return;
            }

            _checkTimer = CheckInterval;
            CheckPlaces();
            HelpBots();
        }

    private:
        bool IsBrazierLit() const { return GetPersistentData(PERSISTENT_BRAZIER) == DONE; }

        // Invisible and without collision for everybody, and back again after a reset of the instance.
        static void HideObject(GameObject* go)
        {
            go->SetPhaseMask(2, true);
        }

        bool IsPlaceDone(uint32 type) const
        {
            switch (type)
            {
                case DATA_FIRST_DOOR:
                    return GetPersistentData(PERSISTENT_FIRST_DOOR) == DONE;
                case DATA_CORNER_A:
                    return GetPersistentData(PERSISTENT_CORNER_A) == DONE;
                case DATA_CORNER_B:
                    return GetPersistentData(PERSISTENT_CORNER_B) == DONE;
                case DATA_BEFORE_GADOK:
                    return _towerIntro && (_cornerCBlast || !IsBossDone(DATA_RIMOK));
                case DATA_GADOK_INTRO:
                    return _gadokIntro || IsBossDone(DATA_GADOK);
                default:
                    return true;
            }
        }

        void CheckPlaces()
        {
            for (EventPlace const& place : EventPlaces)
            {
                if (IsPlaceDone(place.Type))
                    continue;

                for (auto const& ref : instance->GetPlayers())
                {
                    Player* player = ref.GetSource();
                    if (!player || !player->IsAlive() || player->IsGameMaster()
                        || !player->IsWithinDist2d(&place.Center, place.Radius)
                        || std::fabs(player->GetPositionZ() - place.Center.GetPositionZ()) > place.Height)
                        continue;

                    SetData(place.Type, DONE);
                    break;
                }
            }
        }

        void OpenFirstDoor()
        {
            if (IsPlaceDone(DATA_FIRST_DOOR))
                return;

            StorePersistentData(PERSISTENT_FIRST_DOOR, DONE);

            if (GameObject* door = GetGameObject(DATA_ENTRANCE_DOOR))
            {
                HandleGameObject(ObjectGuid::Empty, true, door);

                if (Creature* blast = door->SummonTrigger(door->GetPositionX(), door->GetPositionY(),
                    door->GetPositionZ(), 0.0f, 1 * IN_MILLISECONDS))
                {
                    blast->CastSpell(blast, SPELL_GATE_EXPLOSION, true);

                    std::list<Creature*> defenders;
                    blast->GetCreatureListWithEntryInGrid(defenders, NPC_SPINE_DEFENDER, 20.0f);
                    for (Creature* defender : defenders)
                    {
                        if (roll_chance_i(50))
                            defender->KnockbackFrom(814.0f, 2102.0f, 25.0f, 20.0f);
                        else
                            defender->KnockbackFrom(640.0f, 2112.0f, 25.0f, 20.0f);
                        defender->DespawnOrUnsummon(1s);
                    }
                }
            }

            DCPandariaGSS::SendAction(GetCreature(DATA_KIPTILAK), ACTION_INTRO);
        }

        // A boulder flies at the corner. The spell changes the wall when it lands; the timer does it if it does not.
        bool DestroyCorner(uint32 persistent, uint32 target)
        {
            if (GetPersistentData(persistent) == DONE)
                return false;

            StorePersistentData(persistent, DONE);
            DCPandariaGSS::SendAction(GetCreature(target), ACTION_HURL_BOULDER);
            scheduler.Schedule(2600ms, [this](TaskContext const& /*context*/) { ApplyCorners(); });
            return true;
        }

        void ApplyCorners()
        {
            if (GetPersistentData(PERSISTENT_CORNER_A) == DONE)
                BreakWall(GetGameObject(DATA_WALL_A));
            if (GetPersistentData(PERSISTENT_CORNER_B) == DONE)
                BreakWall(GetGameObject(DATA_WALL_B));
            if (IsBossDone(DATA_RIMOK))
                BreakWall(GetGameObject(DATA_WALL_C));
        }

        static void BreakWall(GameObject* wall)
        {
            if (wall && !wall->HasGameObjectFlag(GO_FLAG_DAMAGED))
                wall->SetDestructibleState(GO_DESTRUCTIBLE_DAMAGED);
        }

        void StormTheWall()
        {
            for (ObjectGuid const& guid : _fallDefenders)
                if (Creature* defender = instance->GetCreature(guid))
                    if (defender->IsAlive())
                    {
                        DCPandaria::SayIfText(defender, SAY_FALL_DEFENDER);
                        defender->GetMotionMaster()->MoveJump(FallPos, 20.0f, 25.0f);
                        defender->DespawnOrUnsummon(3s);
                    }

            for (WallJumper const& jumper : WallJumpers)
                if (Creature* mantid = instance->SummonCreature(jumper.Entry, jumper.From))
                {
                    mantid->SetHomePosition(jumper.To);
                    mantid->GetMotionMaster()->MoveJump(jumper.To, 60.0f, 41.0f);
                }
        }

        void EnterTower()
        {
            if (!_towerIntro)
            {
                _towerIntro = true;
                if (!IsBossDone(DATA_GADOK))
                {
                    DCPandariaGSS::SendAction(GetCreature(DATA_DEFENDER_A), ACTION_INTRO);
                    DCPandariaGSS::SendAction(GetCreature(DATA_DEFENDER_B), ACTION_INTRO);
                    DCPandariaGSS::SendAction(GetCreature(DATA_TRAINEE), ACTION_INTRO);
                }
            }

            // On the way back from Ri'mok the last corner is hit as well.
            if (IsBossDone(DATA_RIMOK) && !_cornerCBlast)
            {
                _cornerCBlast = true;
                DCPandariaGSS::SendAction(GetCreature(DATA_BLAST_TARGET_C), ACTION_HURL_BOULDER);
            }
        }

        void ApplyBrazier(GameObject* brazier)
        {
            if (IsBossDone(DATA_GADOK) && !IsBrazierLit())
                brazier->RemoveGameObjectFlag(GO_FLAG_NOT_SELECTABLE);
            else
                brazier->SetGameObjectFlag(GO_FLAG_NOT_SELECTABLE);
        }

        void LightBrazier()
        {
            if (IsBrazierLit() || !IsBossDone(DATA_GADOK))
                return;

            StorePersistentData(PERSISTENT_BRAZIER, DONE);

            if (GameObject* brazier = GetGameObject(DATA_SIGNAL_BRAZIER))
                ApplyBrazier(brazier);
            HandleGameObject(DATA_SIGNAL_FIRE, true);

            // Everybody stands around the flame, whoever lit it.
            for (auto const& ref : instance->GetPlayers())
            {
                Player* player = ref.GetSource();
                if (!player)
                    continue;

                if (player->GetQuestStatus(QUEST_LIGHTING_THE_WAY) == QUEST_STATUS_INCOMPLETE)
                    player->KilledMonsterCredit(NPC_BRAZIER_CREDIT);

                if (player->IsAlive() && !player->GetVehicle() && !player->GetMovementMgr().IsBeingTeleported())
                    player->NearTeleportTo(BrazierGroupPos.GetPositionX(), BrazierGroupPos.GetPositionY(),
                        BrazierGroupPos.GetPositionZ(), BrazierGroupPos.GetOrientation());
            }

            SummonRimokGuards();
            DCPandariaGSS::SendAction(GetCreature(DATA_RIMOK), ACTION_SIGNAL_LIT);
        }

        void SummonRimokGuards()
        {
            if (_rimokGuards)
                return;

            _rimokGuards = true;
            for (GuardPlace const& guard : RimokGuards)
                if (Creature* mantid = instance->SummonCreature(guard.Entry, guard.Pos))
                    mantid->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_READY2H);
        }

        // Seven generators stand in a row behind the wall. The one in the middle sends the saboteurs.
        void StartGenerators()
        {
            std::vector<Creature*> generators;
            for (ObjectGuid const& guid : _generators)
                if (Creature* generator = instance->GetCreature(guid))
                    generators.push_back(generator);

            std::sort(generators.begin(), generators.end(), [](Creature const* left, Creature const* right)
            {
                return left->GetPositionX() < right->GetPositionX();
            });

            for (std::size_t i = 0; i < generators.size(); ++i)
                DCPandariaGSS::SendAction(generators[i],
                    i == generators.size() / 2 ? ACTION_SPAWN_SABOTEURS : ACTION_SPAWN_SWARMERS);
        }

        void BreakOuterGate()
        {
            for (uint32 const door : { DATA_GREAT_DOOR_LEFT, DATA_GREAT_DOOR_RIGHT })
                if (GameObject* greatDoor = GetGameObject(door))
                    HideObject(greatDoor);

            ApplyCorners();

            for (ObjectGuid const& guid : _ropes)
                DCPandariaGSS::SendAction(instance->GetCreature(guid), ACTION_ROPE_DOWN);

            DCPandariaGSS::SendAction(GetCreature(DATA_DEFENDER_A), ACTION_CANNONEERS);
            DCPandariaGSS::SendAction(GetCreature(DATA_RAIGONN), ACTION_GATE_BROKEN);
        }

        void MoveLift()
        {
            uint64 const now = GameTime::GetGameTimeMS().count();
            GameObject* lift = GetGameObject(DATA_LIFT_PLATFORM);
            if (!lift || now < _liftBusyUntil)
                return;

            _liftBusyUntil = now + LIFT_TRAVEL_TIME;
            lift->SetGoState(lift->GetGoState() == GO_STATE_READY ? GO_STATE_ACTIVE : GO_STATE_READY);
        }

        // Only one kind of cannon can be used at a time: those that shoot a player onto Raigonn's back while his shell
        // is whole, and outside of the fight those that shoot him back up to the wall.
        void ApplyArtillery(Creature* artillery)
        {
            if (artillery->GetEntry() == NPC_ARTILLERY)
                DCPandariaGSS::SetClickable(artillery, _artilleryState == IN_PROGRESS);
            else
                DCPandariaGSS::SetClickable(artillery, _artilleryState == NOT_STARTED);
        }

        static bool CanBeMoved(Player* player)
        {
            return player && player->IsAlive() && DCPandariaGSS::IsBot(player) && !player->IsInCombat()
                && !player->GetVehicle() && !player->GetMovementMgr().IsBeingTeleported();
        }

        static void MoveBot(Player* bot, Position const& place)
        {
            bot->NearTeleportTo(place.GetPositionX() + frand(-2.0f, 2.0f), place.GetPositionY() + frand(-2.0f, 2.0f),
                place.GetPositionZ(), place.GetOrientation());
        }

        // Playerbots neither ride the lift nor click the signal flame, the ropes or the cannons.
        void HelpBots()
        {
            bool human = false, humanOnTop = false, humanBelow = false, humanOnWall = false, humanInCourtyard = false;
            bool bots = false;
            for (auto const& ref : instance->GetPlayers())
            {
                Player* player = ref.GetSource();
                if (!player || !player->IsAlive() || player->IsGameMaster())
                    continue;

                if (DCPandariaGSS::IsBot(player))
                {
                    bots = true;
                    continue;
                }

                human = true;
                float const z = player->GetPositionZ();
                if (z > TowerTopHeight && player->IsWithinDist2d(&LiftShaft, TowerRadius))
                    humanOnTop = true;
                else if (z < TowerBottomHeight)
                    humanBelow = true;

                if (z > WallHeight)
                    humanOnWall = true;
                else if (z < CourtyardHeight)
                    humanInCourtyard = true;
            }

            if (!bots)
                return;

            HelpBotsAtLift(human, humanOnTop, humanBelow);
            HelpBotsAtBrazier(human);
            HelpBotsToCourtyard(human, humanOnWall, humanInCourtyard);
        }

        // Up while the group is on top or, without a human, while Ga'dok lives; down when nobody of them is there.
        void HelpBotsAtLift(bool human, bool humanOnTop, bool humanBelow)
        {
            bool const up = human ? humanOnTop : !IsBossDone(DATA_GADOK);
            bool const down = human ? (!humanOnTop && humanBelow) : IsBossDone(DATA_GADOK);
            if (up == down || GetBossState(DATA_RIMOK) == IN_PROGRESS)
                return;

            std::vector<Player*> waiting;
            for (auto const& ref : instance->GetPlayers())
                if (Player* player = ref.GetSource())
                    if (CanBeMoved(player) && player->IsWithinDist2d(&LiftShaft, TowerRadius)
                        && (up ? player->GetPositionZ() < TowerBottomHeight : player->GetPositionZ() > TowerTopHeight))
                        waiting.push_back(player);

            // Not at once: a human may be on the way with the lift, and the rest of the group may still come.
            if (_liftDown != down || waiting.empty())
            {
                _liftDown = down;
                _liftChecks = 0;
            }

            if (waiting.empty() || ++_liftChecks < 3)
                return;

            for (Player* player : waiting)
                MoveBot(player, up ? TowerTopPos : TowerBottomPos);
        }

        // A group of playerbots alone lights the flame when one of them has come up to it.
        void HelpBotsAtBrazier(bool human)
        {
            if (human || !IsBossDone(DATA_GADOK) || IsBrazierLit())
            {
                _brazierChecks = 0;
                return;
            }

            for (auto const& ref : instance->GetPlayers())
                if (Player* player = ref.GetSource())
                    if (player->IsAlive() && player->IsWithinDist2d(&BrazierPos, 40.0f)
                        && player->GetPositionZ() > BrazierPos.GetPositionZ() - 10.0f)
                    {
                        if (++_brazierChecks >= 5)
                            LightBrazier();
                        return;
                    }
        }

        // Down from the wall after Ri'mok: behind a human, or by themselves after a minute.
        void HelpBotsToCourtyard(bool human, bool humanOnWall, bool humanInCourtyard)
        {
            if (!IsBossDone(DATA_RIMOK) || (human && (humanOnWall || !humanInCourtyard)))
            {
                _ropeChecks = 0;
                return;
            }

            if (++_ropeChecks < (human ? 3u : 30u))
                return;

            for (auto const& ref : instance->GetPlayers())
                if (Player* player = ref.GetSource())
                    if (CanBeMoved(player) && player->GetPositionZ() > WallHeight)
                        MoveBot(player, CourtyardPos);
        }

        GuidVector _bombarders;
        GuidVector _bombStalkers;
        GuidVector _fallDefenders;
        GuidVector _generators;
        GuidVector _ropes;
        GuidVector _artillery;
        GuidVector _artilleryToWall;
        GuidVector _bombs;
        uint64 _liftBusyUntil = 0;
        uint32 _artilleryState = NOT_STARTED;
        uint32 _checkTimer = CheckInterval;
        uint32 _liftChecks = 0;
        uint32 _brazierChecks = 0;
        uint32 _ropeChecks = 0;
        bool _liftDown = false;
        bool _towerIntro = false;
        bool _gadokIntro = false;
        bool _cornerCBlast = false;
        bool _rimokGuards = false;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_gate_of_the_setting_sun_InstanceMapScript(map);
    }
};

void AddSC_instance_gate_of_the_setting_sun_dc()
{
    new instance_gate_of_the_setting_sun();
}
