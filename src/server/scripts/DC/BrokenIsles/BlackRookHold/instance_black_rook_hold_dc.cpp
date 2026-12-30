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
 * Black Rook Hold (map 1501): the instance script.
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/BlackRookHoldDungeon/instance_black_rook_hold_dungeon.cpp
 * and the scenes in boss_the_amalgam_of_souls.cpp and boss_illysanna_ravencrest.cpp). LegionCore is GPL-2.0-or-later.
 *
 * DC deltas vs LegionCore:
 *   * One of the two wings of the crypts is open, chosen once per instance and saved, as in the live game.
 *   * The scene after the Amalgam runs by a timer and the wall opens whatever happens to the three spirits. After a
 *     restart with the Amalgam dead it is open.
 *   * Illysanna's nine guards are ordinary spawns. The five on the balconies come down when the four in the courtyard
 *     are dead; that all are dead is saved.
 *   * Boulders roll only while somebody is on the stairs, are watched here instead of by area triggers of their own,
 *     hit the same player once in ten seconds and hurt a bot half as much: bots do not step aside on a stair.
 *   * The Dominators before Smashspite call six waves of bats at most, and never more than six bats at a time.
 *   * Bots that are still on their way when the doors shut are taken in.
 *
 * What a bot has to do: kill the courtyard's guards, then the five who jump down; walk the stairs up without a stop.
 */

#include "AreaBoundary.h"
#include "InstanceMapScript.h"
#include "MoveSpline.h"
#include "MoveSplineInit.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "black_rook_hold_dc.h"
#include "GameTime.h"

namespace BlackRookHold
{
DoorData const doorData[] =
{
    { GO_AMALGAM_GATE_1,      DATA_AMALGAM,    DOOR_TYPE_ROOM    },
    { GO_AMALGAM_GATE_2,      DATA_AMALGAM,    DOOR_TYPE_ROOM    },
    { GO_AMALGAM_GATE_3,      DATA_AMALGAM,    DOOR_TYPE_ROOM    },
    { GO_AMALGAM_GATE_4,      DATA_AMALGAM,    DOOR_TYPE_ROOM    },
    { GO_ILLYSANNA_ENTRANCE,  DATA_ILLYSANNA,  DOOR_TYPE_ROOM    },
    { GO_ILLYSANNA_EXIT_1,    DATA_ILLYSANNA,  DOOR_TYPE_PASSAGE },
    { GO_ILLYSANNA_EXIT_2,    DATA_ILLYSANNA,  DOOR_TYPE_PASSAGE },
    { GO_SMASHSPITE_ENTRANCE, DATA_SMASHSPITE, DOOR_TYPE_ROOM    },
    { GO_SMASHSPITE_EXIT_1,   DATA_SMASHSPITE, DOOR_TYPE_PASSAGE },
    { GO_SMASHSPITE_EXIT_2,   DATA_SMASHSPITE, DOOR_TYPE_PASSAGE },
    { GO_KURTALOS_ENTRANCE,   DATA_KURTALOS,   DOOR_TYPE_ROOM    },
    { 0,                      0,               DOOR_TYPE_ROOM    }
};

ObjectData const creatureData[] =
{
    { NPC_AMALGAM_OF_SOULS,   DATA_AMALGAM          },
    { NPC_ILLYSANNA,          DATA_ILLYSANNA        },
    { NPC_SMASHSPITE,         DATA_SMASHSPITE       },
    { NPC_LATOSIUS,           DATA_KURTALOS         },
    { 0,                      0                     }
};

ObjectData const gameObjectData[] =
{
    { GO_AMALGAM_EXIT,        DATA_AMALGAM_EXIT     },
    { GO_COURTYARD_GATE_1,    DATA_COURTYARD_GATE_1 },
    { GO_COURTYARD_GATE_2,    DATA_COURTYARD_GATE_2 },
    { 0,                      0                     }
};

BossBoundaryData const boundaries =
{
    { DATA_AMALGAM,    new CircleBoundary(AmalgamCenter,    42.0) },
    { DATA_ILLYSANNA,  new CircleBoundary(IllysannaCenter,  30.0) },
    { DATA_SMASHSPITE, new CircleBoundary(SmashspiteCenter, 36.0) },
    { DATA_KURTALOS,   new CircleBoundary(KurtalosCenter,   40.0) }
};

// Where a bot is set down that the shut doors would keep out: just behind the way in.
struct Room
{
    uint32 boss;
    Position center;
    float radius;
    Position inside;
};

Room const rooms[] =
{
    { DATA_AMALGAM,    AmalgamCenter,    34.0f, { 3266.0f, 7572.5f, 12.75f,  2.5f } },
    { DATA_ILLYSANNA,  IllysannaCenter,  26.0f, { 3080.5f, 7287.5f, 103.5f,  0.9f } },
    { DATA_SMASHSPITE, SmashspiteCenter, 31.0f, { 3255.5f, 7304.0f, 231.5f,  5.5f } },
    { DATA_KURTALOS,   KurtalosCenter,   30.0f, { 3179.0f, 7397.5f, 270.4f,  1.1f } }
};

// ---- Illysanna's guards ----
struct Guard
{
    uint32 entry;
    Position post;                              // where it is spawned
    Position landing;                           // where the ones above come down; x = 0: stands in the courtyard
};

uint32 const GuardCount = 9;

Guard const guards[GuardCount] =
{
    { NPC_RISEN_ARCHER,          { 3121.1f, 7335.8f, 86.4f,  0.0f }, { 0.0f,    0.0f,    0.0f,  0.0f } },
    { NPC_RISEN_ARCHER,          { 3114.5f, 7340.4f, 86.4f,  0.0f }, { 0.0f,    0.0f,    0.0f,  0.0f } },
    { NPC_RISEN_ARCANIST,        { 3114.9f, 7346.0f, 86.5f,  0.0f }, { 0.0f,    0.0f,    0.0f,  0.0f } },
    { NPC_RISEN_SCOUT,           { 3125.1f, 7336.9f, 86.5f,  0.0f }, { 0.0f,    0.0f,    0.0f,  0.0f } },
    { NPC_COMMANDER_SHEMDAHSOHN, { 3104.3f, 7320.2f, 95.5f,  0.0f }, { 3114.0f, 7333.0f, 86.4f, 0.9f } },
    { NPC_RISEN_ARCHER,          { 3096.0f, 7343.0f, 102.8f, 0.0f }, { 3108.0f, 7343.0f, 86.4f, 0.0f } },
    { NPC_RISEN_ARCHER,          { 3129.6f, 7319.2f, 102.8f, 0.0f }, { 3127.0f, 7332.0f, 86.4f, 1.6f } },
    { NPC_RISEN_SCOUT,           { 3110.8f, 7365.4f, 102.8f, 0.0f }, { 3118.0f, 7355.0f, 86.4f, 5.4f } },
    { NPC_RISEN_SCOUT,           { 3145.1f, 7340.7f, 102.8f, 0.0f }, { 3134.0f, 7344.0f, 86.4f, 2.9f } }
};

// ---- the boulders ----
struct Stair
{
    Position center;
    float radius;
    float bottom;                               // somebody has to be above this height
    float top;                                  // and nobody above this one, or it is over
    Milliseconds interval;
    std::vector<Position> paths[2];
};

Stair const stairs[2] =
{
    {
        { 3163.0f, 7309.0f, 115.0f, 0.0f }, 28.0f, 104.5f, 125.0f, 4000ms,
        {
            {
                { 3174.61f, 7313.83f, 139.81f }, { 3169.97f, 7306.21f, 125.82f }, { 3165.80f, 7303.97f, 122.11f },
                { 3160.73f, 7304.57f, 119.03f }, { 3157.04f, 7307.55f, 115.01f }, { 3154.86f, 7312.13f, 110.30f },
                { 3155.53f, 7316.91f, 105.78f }, { 3158.11f, 7321.12f, 102.68f }
            },
            {
                { 3178.95f, 7312.58f, 129.81f }, { 3173.63f, 7300.84f, 125.60f }, { 3167.10f, 7298.92f, 122.56f },
                { 3158.34f, 7298.08f, 119.08f }, { 3151.37f, 7303.29f, 114.75f }, { 3148.49f, 7311.23f, 110.23f },
                { 3148.49f, 7319.23f, 106.04f }, { 3153.75f, 7326.27f, 102.70f }
            }
        }
    },
    {
        { 3177.0f, 7387.0f, 160.0f, 0.0f }, 28.0f, 131.5f, 190.0f, 5000ms,
        {
            {
                { 3174.89f, 7396.50f, 195.70f }, { 3179.76f, 7396.25f, 193.48f }, { 3184.04f, 7394.24f, 190.33f },
                { 3186.55f, 7390.70f, 186.79f }, { 3187.70f, 7385.19f, 183.48f }, { 3185.57f, 7380.73f, 179.37f },
                { 3181.51f, 7377.89f, 174.99f }, { 3176.27f, 7377.57f, 170.77f }, { 3171.04f, 7379.12f, 167.83f },
                { 3167.75f, 7383.38f, 165.13f }, { 3168.65f, 7389.74f, 161.94f }, { 3170.38f, 7394.52f, 161.55f },
                { 3175.62f, 7396.71f, 161.06f }, { 3181.44f, 7395.48f, 157.37f }, { 3185.26f, 7392.86f, 153.81f },
                { 3187.27f, 7388.34f, 150.86f }, { 3186.99f, 7383.71f, 147.02f }, { 3183.91f, 7379.74f, 142.55f },
                { 3179.19f, 7377.48f, 138.89f }, { 3174.67f, 7377.74f, 137.09f }, { 3170.56f, 7380.25f, 135.41f },
                { 3168.62f, 7384.59f, 133.00f }, { 3168.50f, 7387.51f, 131.47f }, { 3169.05f, 7390.25f, 129.75f }
            },
            {
                { 3174.95f, 7401.97f, 195.67f }, { 3184.84f, 7401.88f, 191.96f }, { 3191.12f, 7397.30f, 188.56f },
                { 3193.91f, 7389.24f, 185.59f }, { 3193.26f, 7382.36f, 182.32f }, { 3187.79f, 7373.91f, 176.79f },
                { 3180.22f, 7371.02f, 172.39f }, { 3171.82f, 7371.11f, 169.31f }, { 3166.38f, 7375.65f, 167.33f },
                { 3161.87f, 7383.07f, 164.48f }, { 3162.69f, 7392.49f, 161.21f }, { 3170.85f, 7401.16f, 161.04f },
                { 3174.80f, 7401.90f, 161.03f }, { 3187.68f, 7399.34f, 155.08f }, { 3190.30f, 7397.27f, 153.76f },
                { 3193.46f, 7389.39f, 150.82f }, { 3192.88f, 7380.79f, 146.56f }, { 3190.05f, 7376.07f, 143.99f },
                { 3181.83f, 7371.79f, 139.97f }, { 3176.19f, 7371.03f, 138.25f }, { 3171.82f, 7372.55f, 137.05f },
                { 3165.58f, 7376.83f, 135.45f }, { 3162.14f, 7382.58f, 133.59f }, { 3161.35f, 7390.89f, 130.75f }
            }
        }
    }
};

float const BoulderRadius = 2.55f;
Seconds const BoulderPause = 10s;

// ---- the bats before Smashspite ----
Position const DominatorsPost = { 3225.5f, 7336.0f, 226.3f, 0.0f };

Position const batStarts[] =
{
    { 3237.47f, 7324.17f, 232.0f, 1.37f },
    { 3240.16f, 7323.82f, 232.0f, 1.48f },
    { 3243.01f, 7323.69f, 232.0f, 1.43f }
};

uint32 const MaxBatWaves = 6;
std::size_t const MaxBats = 6;

// ---- the scene after the Amalgam ----
Position const spiritStarts[] =
{
    { 3245.0f, 7580.5f, 12.9f, 4.3f },          // Lord Etheldrin
    { 3248.5f, 7576.0f, 12.9f, 4.3f },          // Lady Velandras
    { 3253.0f, 7574.5f, 12.9f, 4.3f }           // Staellis
};

Position const spiritEnds[] =
{
    { 3226.46f, 7553.97f, 15.26f, 4.09f },
    { 3228.56f, 7548.91f, 14.85f, 3.90f },
    { 3233.58f, 7548.09f, 15.04f, 3.80f }
};

enum InstanceSpells
{
    SPELL_DOOR_CHANNEL_STAELLIS = 205210,
    SPELL_DOOR_CHANNEL_VELANDRAS = 205211,
    SPELL_DOOR_CHANNEL_ETHELDRIN = 205212,

    SPELL_BOULDER_LOOK          = 222378,
    SPELL_BOULDER_BURST         = 222388,
    SPELL_BOULDER_CRUSH         = 222397,
    SPELL_BOULDER_STUN          = 222417
};

enum InstanceTexts
{
    SAY_COMMANDER_ATTACK        = 0,

    SAY_SPIRIT_FIRST            = 0,
    SAY_SPIRIT_SECOND           = 1
};
}

using namespace BlackRookHold;
using namespace DCLegionFight;

class instance_black_rook_hold : public InstanceMapScript
{
public:
    instance_black_rook_hold() : InstanceMapScript(BRHScriptName, MapBlackRookHold) { }

    struct instance_black_rook_hold_InstanceMapScript : public InstanceScript
    {
        instance_black_rook_hold_InstanceMapScript(Map* map) : InstanceScript(map)
        {
            SetHeaders(DataHeader);
            SetBossNumber(EncounterCount);
            SetPersistentDataCount(PERSISTENT_COUNT);
            LoadBossBoundaries(boundaries);
            LoadDoorData(doorData);
            LoadObjectData(creatureData, gameObjectData);

            scheduler.Schedule(3s, [this](TaskContext context)
            {
                CheckGuards();
                CheckStairs();
                CheckDominators();
                context.Repeat(1s);
            });
        }

        void OnCreatureCreate(Creature* creature) override
        {
            InstanceScript::OnCreatureCreate(creature);

            switch (creature->GetEntry())
            {
                case NPC_ILLYSANNA:
                    _guardsSeen = GameTime::GetGameTimeMS();
                    break;
                case NPC_COMMANDER_SHEMDAHSOHN:
                case NPC_RISEN_ARCHER:
                case NPC_RISEN_ARCANIST:
                case NPC_RISEN_SCOUT:
                    RegisterGuard(creature);
                    break;
                case NPC_FELSPITE_DOMINATOR:
                    if (creature->GetHomePosition().GetExactDist(&DominatorsPost) < 10.0f)
                        _dominators.insert(creature->GetGUID());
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
                case GO_CRYPT_LEFT:
                    go->SetGoState(CryptWing() == 1 ? GO_STATE_ACTIVE : GO_STATE_READY);
                    break;
                case GO_CRYPT_RIGHT:
                    go->SetGoState(CryptWing() == 2 ? GO_STATE_ACTIVE : GO_STATE_READY);
                    break;
                case GO_AMALGAM_EXIT:
                    go->SetGoState(GetBossState(DATA_AMALGAM) == DONE ? GO_STATE_ACTIVE : GO_STATE_READY);
                    break;
                case GO_COURTYARD_GATE_1:
                case GO_COURTYARD_GATE_2:
                    go->SetGoState(GetPersistentData(PERSISTENT_ILLYSANNA_GUARDS) ? GO_STATE_ACTIVE : GO_STATE_READY);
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

            if (state == IN_PROGRESS)
                for (Room const& room : rooms)
                    if (room.boss == type)
                        scheduler.Schedule(2s, [this, &room](TaskContext /*context*/)
                        {
                            if (GetBossState(room.boss) == IN_PROGRESS)
                                GatherBots(instance, room.center, room.radius, 12.0f, room.inside);
                        });

            // Not when the state comes back from the database.
            if (state == DONE && before == IN_PROGRESS && type == DATA_AMALGAM)
                StartFarewell();

            return true;
        }

        uint32 GetData(uint32 type) const override
        {
            return type == DATA_ILLYSANNA_GUARDS ? GetPersistentData(PERSISTENT_ILLYSANNA_GUARDS) : 0;
        }

    private:
        // ---- the crypts ----
        uint32 CryptWing()
        {
            if (!GetPersistentData(PERSISTENT_CRYPT_WING))
                StorePersistentData(PERSISTENT_CRYPT_WING, urand(1, 2));

            return GetPersistentData(PERSISTENT_CRYPT_WING);
        }

        // ---- the three spirits who open the wall ----
        void StartFarewell()
        {
            uint32 const entries[] = { NPC_LORD_ETHELDRIN, NPC_LADY_VELANDRAS, NPC_STAELLIS };
            for (uint32 i = 0; i < 3; ++i)
                if (Creature* spirit = instance->SummonCreature(entries[i], spiritStarts[i]))
                {
                    spirit->SetReactState(REACT_PASSIVE);
                    spirit->DespawnOrUnsummon(40s);
                    _spirits[i] = spirit->GetGUID();
                }

            scheduler.Schedule(2s, [this](TaskContext /*context*/)
            {
                SayIfText(Spirit(2), SAY_SPIRIT_FIRST);
            }).Schedule(6s, [this](TaskContext /*context*/)
            {
                SayIfText(Spirit(1), SAY_SPIRIT_FIRST);
            }).Schedule(10s, [this](TaskContext /*context*/)
            {
                SayIfText(Spirit(0), SAY_SPIRIT_FIRST);
            }).Schedule(16s, [this](TaskContext /*context*/)
            {
                for (uint32 i = 0; i < 3; ++i)
                    if (Creature* spirit = Spirit(i))
                        spirit->GetMotionMaster()->MovePoint(1, spiritEnds[i]);
            }).Schedule(22s, [this](TaskContext /*context*/)
            {
                SayIfText(Spirit(0), SAY_SPIRIT_SECOND);
                uint32 const channels[] = { SPELL_DOOR_CHANNEL_ETHELDRIN, SPELL_DOOR_CHANNEL_VELANDRAS,
                    SPELL_DOOR_CHANNEL_STAELLIS };
                for (uint32 i = 0; i < 3; ++i)
                    if (Creature* spirit = Spirit(i))
                        if (Creature* stalker = spirit->FindNearestCreature(NPC_SECRET_DOOR_STALKER, 40.0f))
                            spirit->CastSpell(stalker, channels[i], true);
            }).Schedule(27s, [this](TaskContext /*context*/)
            {
                HandleGameObject(DATA_AMALGAM_EXIT, true);
                for (uint32 i = 0; i < 3; ++i)
                    if (Creature* spirit = Spirit(i))
                        spirit->InterruptNonMeleeSpells(false);
                SayIfText(Spirit(1), SAY_SPIRIT_SECOND);
            });
        }

        Creature* Spirit(uint32 i)
        {
            return instance->GetCreature(_spirits[i]);
        }

        // ---- Illysanna's guards ----
        void RegisterGuard(Creature* creature)
        {
            if (creature->IsSummon())
                return;

            for (uint32 i = 0; i < GuardCount; ++i)
            {
                if (creature->GetEntry() != guards[i].entry
                    || creature->GetHomePosition().GetExactDist(&guards[i].post) > 3.0f)
                    continue;

                _guards[i] = creature->GetGUID();
                if (guards[i].landing.GetPositionX() && !_guardsCalled
                    && !GetPersistentData(PERSISTENT_ILLYSANNA_GUARDS))
                    SetOutOfReach(creature, true);
                return;
            }
        }

        bool AnyGuardAlive(bool above) const
        {
            for (uint32 i = 0; i < GuardCount; ++i)
                if ((guards[i].landing.GetPositionX() != 0.0f) == above)
                    if (Creature* guard = instance->GetCreature(_guards[i]))
                        if (guard->IsAlive())
                            return true;

            return false;
        }

        void CheckGuards()
        {
            // Only after the courtyard has been loaded: an unloaded guard is no dead one.
            if (_guardsSeen == 0ms || GameTime::GetGameTimeMS() < _guardsSeen + 3s
                || GetPersistentData(PERSISTENT_ILLYSANNA_GUARDS) || AnyGuardAlive(false))
                return;

            if (!_guardsCalled)
            {
                CallGuards();
                return;
            }

            if (AnyGuardAlive(true))
                return;

            StorePersistentData(PERSISTENT_ILLYSANNA_GUARDS, 1);
            HandleGameObject(DATA_COURTYARD_GATE_1, true);
            HandleGameObject(DATA_COURTYARD_GATE_2, true);
            SendAction(GetCreature(DATA_ILLYSANNA), ACTION_GUARDS_DEAD);
        }

        void CallGuards()
        {
            _guardsCalled = true;
            for (uint32 i = 0; i < GuardCount; ++i)
            {
                Creature* guard = guards[i].landing.GetPositionX() ? instance->GetCreature(_guards[i]) : nullptr;
                if (!guard || !guard->IsAlive())
                    continue;

                if (guard->GetEntry() == NPC_COMMANDER_SHEMDAHSOHN)
                    SayIfText(guard, SAY_COMMANDER_ATTACK);
                guard->SetHomePosition(guards[i].landing);
                guard->GetMotionMaster()->MoveJump(guards[i].landing, 15.0f, 10.0f);
            }

            scheduler.Schedule(2500ms, [this](TaskContext /*context*/)
            {
                for (uint32 i = 0; i < GuardCount; ++i)
                {
                    Creature* guard = guards[i].landing.GetPositionX() ? instance->GetCreature(_guards[i]) : nullptr;
                    if (!guard || !guard->IsAlive())
                        continue;

                    SetOutOfReach(guard, false);
                    std::vector<Player*> const players = LivingPlayersNear(guard, 45.0f);
                    if (!players.empty() && guard->IsAIEnabled)
                        guard->AI()->AttackStart(Acore::Containers::SelectRandomContainerElement(players));
                }
            });
        }

        // ---- the boulders ----
        void CheckStairs()
        {
            if (GetBossState(DATA_ILLYSANNA) != DONE || GetBossState(DATA_SMASHSPITE) == DONE)
                return;

            for (uint32 i = 0; i < 2; ++i)
            {
                Stair const& stair = stairs[i];
                if (_stairDone[i])
                    continue;

                bool climbs = false;
                for (Player* player : LivingPlayers(instance))
                {
                    if (player->GetPositionZ() >= stair.top)
                        _stairDone[i] = true;
                    else if (player->GetPositionZ() > stair.bottom
                        && player->IsWithinDist2d(&stair.center, stair.radius))
                        climbs = true;
                }

                if (_stairDone[i] || !climbs || _nextBoulder > GameTime::GetGameTimeMS())
                    continue;

                _nextBoulder = GameTime::GetGameTimeMS() + stair.interval;
                RollBoulder(stair.paths[urand(0, 1)]);
            }
        }

        void RollBoulder(std::vector<Position> const& path)
        {
            Creature* boulder = instance->SummonCreature(NPC_BOULDER, path.front());
            if (!boulder)
                return;

            SetUntouchable(boulder);
            boulder->CastSpell(boulder, SPELL_BOULDER_LOOK, true);

            Movement::PointsArray points;
            for (Position const& point : path)
                points.emplace_back(point.GetPositionX(), point.GetPositionY(), point.GetPositionZ());

            Movement::MoveSplineInit init(boulder);
            init.MovebyPath(points);
            init.SetWalk(false);
            init.SetSmooth();
            init.SetVelocity(instance->GetDifficulty() == DUNGEON_DIFFICULTY_EPIC ? 14.0f : 9.0f);
            init.Launch();

            Milliseconds const time = Milliseconds(std::max(1000, boulder->movespline->Duration()));
            boulder->DespawnOrUnsummon(time + 300ms);
            ObjectGuid const guid = boulder->GetGUID();
            scheduler.Schedule(300ms, [this, guid](TaskContext context)
            {
                if (WatchBoulder(guid))
                    context.Repeat(200ms);
            }).Schedule(time, [this, guid](TaskContext /*context*/)
            {
                if (Creature* arrived = instance->GetCreature(guid))
                    arrived->CastSpell(arrived, SPELL_BOULDER_BURST, true);
            });
        }

        // False once the boulder is gone.
        bool WatchBoulder(ObjectGuid const& guid)
        {
            Creature* boulder = instance->GetCreature(guid);
            if (!boulder)
                return false;

            for (Player* player : LivingPlayersNear(boulder, BoulderRadius + 0.5f))
            {
                Milliseconds& last = _lastHit[player->GetGUID()];
                if (last > 0ms && GameTime::GetGameTimeMS() < last + BoulderPause)
                    continue;

                last = GameTime::GetGameTimeMS();
                CrushPlayer(boulder, player);
            }
            return true;
        }

        void CrushPlayer(Creature* boulder, Player* player)
        {
            SpellInfo const* crush = sSpellMgr->GetSpellInfo(
                sSpellMgr->GetSpellIdForDifficulty(SPELL_BOULDER_CRUSH, boulder));
            if (!crush)
                return;

            if (IsBot(player))
            {
                int32 damage = crush->Effects[EFFECT_2].CalcValue(boulder) / 2;
                boulder->CastCustomSpell(player, SPELL_BOULDER_CRUSH, nullptr, nullptr, &damage, true);
                return;
            }

            boulder->CastSpell(player, SPELL_BOULDER_CRUSH, true);
            boulder->CastSpell(player, SPELL_BOULDER_STUN, true);
        }

        // ---- the bats before Smashspite ----
        void CheckDominators()
        {
            if (_dominators.empty() || _batWaves >= MaxBatWaves || GetBossState(DATA_SMASHSPITE) == DONE
                || _nextBats > GameTime::GetGameTimeMS())
                return;

            Creature* dominator = nullptr;
            for (ObjectGuid const& guid : _dominators)
                if (Creature* creature = instance->GetCreature(guid))
                    if (creature->IsAlive() && creature->IsInCombat())
                        dominator = creature;

            if (!dominator)
                return;

            std::erase_if(_bats, [this](ObjectGuid const& guid)
            {
                Creature* bat = instance->GetCreature(guid);
                return !bat || !bat->IsAlive();
            });
            std::vector<Player*> const players = LivingPlayersNear(dominator, 60.0f);
            if (players.empty() || _bats.size() + std::size(batStarts) > MaxBats)
                return;

            ++_batWaves;
            _nextBats = GameTime::GetGameTimeMS() + 10s;
            for (Position const& start : batStarts)
                if (Creature* bat = instance->SummonCreature(NPC_FEL_BAT_PUP, start))
                {
                    _bats.push_back(bat->GetGUID());
                    if (bat->IsAIEnabled)
                        bat->AI()->AttackStart(Acore::Containers::SelectRandomContainerElement(players));
                }
        }

        ObjectGuid _spirits[3];
        ObjectGuid _guards[GuardCount];
        Milliseconds _guardsSeen = 0ms;
        bool _guardsCalled = false;
        bool _stairDone[2] = { false, false };
        Milliseconds _nextBoulder = 0ms;
        std::unordered_map<ObjectGuid, Milliseconds> _lastHit;
        GuidSet _dominators;
        std::vector<ObjectGuid> _bats;
        uint32 _batWaves = 0;
        Milliseconds _nextBats = 0ms;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_black_rook_hold_InstanceMapScript(map);
    }
};

void AddSC_instance_black_rook_hold_dc()
{
    new instance_black_rook_hold();
}
