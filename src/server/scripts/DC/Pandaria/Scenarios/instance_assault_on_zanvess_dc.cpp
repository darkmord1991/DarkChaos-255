/*
 * Assault on Zan'vess (map 1050) instance script.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (instance_assault_on_zanvess.cpp and assault_on_zanvess.cpp of src/server/scripts/Pandaria/Scenarios/AssaultOnZanvess
 * at 02665d9f). LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   instance_assault_on_zanvess    map 1050
 *
 * Six stages:
 *   Report for duty            on the gunship. A Horde group starts on Zigg's ship, an Alliance group on the Skyfire.
 *   The Kyparite Quarry        three sonic control towers.
 *   The Whispering Stones      three more.
 *   The Venomsting Pits        three of six scorpids that carry towers away.
 *   To the Heart of Zan'vess   from the beach up the road, past the other faction's squad leader.
 *   Commander Tel'vrak
 *
 * DC deltas vs LoA:
 *   * In MoP every player sits on a gunship's gun and shoots the towers out of the air. Here the group lands and fights
 *     the guards of a tower; when the last one is dead, the gunship comes and bombs it. While the guards fight, it also
 *     shoots at the amber bombs beside them once: every guard there loses 30 % of his health.
 *   * The gunship carries the group: after a countdown (or when a player says so to the crew) everybody is on the
 *     island, playerbots included. The same from the pits to the beach. Who comes later is taken from the deck to the
 *     others.
 *   * An Alliance group fights the Horde's soldiers and Squad Leader Bosh (LoA: always the Alliance's). The side is
 *     that of the group's leader when the first player comes in.
 *   * The island's shield is a line of Nalley's, not an effect.
 *   * Whoever is not near the group's way is scenery (see npc_azv_fighter).
 */

#include "Creature.h"
#include "Group.h"
#include "InstanceMapScript.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerMovementMgr.h"
#include "ScriptMgr.h"
#include "TaskScheduler.h"
#include "TemporarySummon.h"
#include "../pandaria_script_helpers.h"
#include "assault_on_zanvess_dc.h"
#include "pandaria_scenario.h"
#include <algorithm>
#include <functional>
#include <iterator>
#include <vector>

using namespace AssaultOnZanvess;

namespace
{
enum Texts
{
    // Zigg and Rogers
    SAY_REPORT                  = 0,

    // Nalley
    SAY_WORK                    = 0,
    SAY_SHIELD_GENERATORS       = 1,
    SAY_OVERRUN                 = 2,
    SAY_AMBER_BOMBS             = 3,
    SAY_GOOD_SHOT               = 4,
    SAY_GOING_IN                = 5,
    SAY_PROTECTING              = 6,
    SAY_FEW_MORE                = 7,
    SAY_SCORPIDS                = 8,
    SAY_SHIELD_DOWN             = 9
};

enum WorldStates
{
    WORLD_STATE_STAGE_REPORT    = 9760,
    WORLD_STATE_STAGE_QUARRY    = 9761,
    WORLD_STATE_STAGE_STONES    = 9762,
    WORLD_STATE_STAGE_PITS      = 9763,
    WORLD_STATE_STAGE_HEART     = 9764,
    WORLD_STATE_STAGE_COMMANDER = 9765,
    WORLD_STATE_FINISHED        = 9766,
    WORLD_STATE_LEAVES_IN       = 9767,         // seconds
    WORLD_STATE_TOWERS          = 9768,         // of 3
    WORLD_STATE_GUARDS          = 9769
};

ObjectData const creatureData[] =
{
    { NPC_COMMANDER_TELVRAK,   DATA_COMMANDER    },
    { NPC_TEAM_LEADER_SCOOTER, DATA_SQUAD_LEADER },
    { NPC_SQUAD_LEADER_BOSH,   DATA_SQUAD_LEADER },
    { 0,                       0                 }
};

// Whom the Alliance meets instead: the spawns are those of the Horde's side of the story.
struct OtherSide
{
    uint32 AllianceSoldier;
    uint32 HordeSoldier;
};

OtherSide const OtherSides[] =
{
    { NPC_ALLIANCE_INFILTRATOR, NPC_HORDE_INFILTRATOR },
    { NPC_ALLIANCE_PRIEST,      NPC_HORDE_PRIEST      },
    { NPC_TEAM_LEADER_SCOOTER,  NPC_SQUAD_LEADER_BOSH }
};

// The scorpids of the pits carry theirs.
struct Tower
{
    uint32 Stage;
    Position Place;
};

Tower const Towers[] =
{
    { STAGE_QUARRY, { -1812.3f, 4494.9f, 36.4f } },
    { STAGE_QUARRY, { -1835.1f, 4574.8f, 39.8f } },
    { STAGE_QUARRY, { -1722.9f, 4551.4f, 36.7f } },
    { STAGE_STONES, { -1661.1f, 4774.9f, 61.3f } },
    { STAGE_STONES, { -1656.1f, 4841.6f, 60.6f } },
    { STAGE_STONES, { -1569.3f, 4885.5f, 56.9f } },
    { STAGE_PITS,   { -1374.0f, 4891.2f, 26.5f } },
    { STAGE_PITS,   { -1302.1f, 4923.0f, 21.6f } },
    { STAGE_PITS,   { -1306.2f, 4973.7f, 26.8f } },
    { STAGE_PITS,   { -1196.0f, 4932.0f, 42.0f } },
    { STAGE_PITS,   { -1173.0f, 4772.0f, 33.6f } },
    { STAGE_PITS,   { -1147.0f, 4884.0f, 44.4f } }
};

uint32 const TowerCount = uint32(std::size(Towers));
uint32 const TowersOfAStage = 3;

Position const HordeDeck = { -1434.61f, 3935.7f, 6.85f, 5.83f };       // where the way in leads to
Position const AllianceDeck = { -690.0f, 4388.0f, 186.8f, 3.14f };
Position const Landing = { -1742.0f, 4402.0f, 45.9f, 2.6f };
Position const Beach = { -985.0f, 4263.0f, 0.8f, 3.14f };
Position const Plaza = { -1236.0f, 4262.0f, 58.9f, 1.4f };             // where the squad leader stood
Position const Heart = { -1258.1f, 4580.5f, 128.2f, 5.81f };
Position const NalleyAtTheEnd = { -1250.0f, 4570.0f, 128.4f, 2.2f };
Position const GunshipAtTheEnd = { -1235.0f, 4556.0f, 143.0f, 2.2f };

float const DeckRange = 60.0f;
float const GuardRange = 45.0f;                 // whoever stands so near a tower guards it
float const TowerRange = 45.0f;                 // a player so near is at the tower
float const BombRange = 15.0f;
uint32 const GuardsMissing = 3;                 // seconds without a living guard until a tower counts as open
float const BombDamage = 30.0f;                 // percent of the health

uint32 const StepInterval = 1 * IN_MILLISECONDS;
Seconds const FirstWait = 45s;
Seconds const SecondWait = 15s;

bool IsTowerCreature(uint32 entry)
{
    return entry == NPC_CONTROL_TOWER_QUARRY || entry == NPC_CONTROL_TOWER_STONES;
}

// The index in Towers, TowerCount if there is none within the range
uint32 FindTower(Creature const* creature, float range, bool carried)
{
    uint32 best = TowerCount;
    for (uint32 i = 0; i < TowerCount; ++i)
    {
        float const distance = creature->GetExactDist(&Towers[i].Place);
        if ((Towers[i].Stage == STAGE_PITS) == carried && distance < range)
        {
            best = i;
            range = distance;
        }
    }

    return best;
}

// The beach, the road and the Heart: the rest of the island is behind the pits.
bool IsInTheSouth(Player const* player)
{
    return player->GetPositionX() > -1330.0f && player->GetPositionY() < 4660.0f;
}
}

class instance_assault_on_zanvess : public InstanceMapScript
{
public:
    instance_assault_on_zanvess() : InstanceMapScript(AZVScriptName, MapZanvess) { }

    struct instance_assault_on_zanvess_InstanceMapScript : public DCPandaria::ScenarioInstance
    {
        instance_assault_on_zanvess_InstanceMapScript(Map* map) : ScenarioInstance(map,
            {
                { WORLD_STATE_STAGE_REPORT,    "Report for duty! The gunship is about to leave."                    },
                { WORLD_STATE_STAGE_QUARRY,
                    "Kill the guards of the sonic control towers in the Kyparite Quarry: the gunship does the rest!" },
                { WORLD_STATE_STAGE_STONES,    "Three more towers protect the island at the Whispering Stones!"     },
                { WORLD_STATE_STAGE_PITS,
                    "Scorpids carry the last towers away. Kill three of them in the Venomsting Pits!"               },
                { WORLD_STATE_STAGE_HEART,     "The shield is down. Fight your way to the Heart of Zan'vess!"       },
                { WORLD_STATE_STAGE_COMMANDER, "Commander Tel'vrak waits in the Heart of Zan'vess!"                 },
                { WORLD_STATE_FINISHED,        "Zan'vess has fallen!"                                               }
            }, NPC_KILL_CREDIT, HordeDeck)
        {
            SetHeaders(DataHeader);
            SetBossNumber(ENCOUNTER_COUNT);
            SetPersistentDataCount(PERSISTENT_AZV_COUNT);
            LoadObjectData(creatureData, nullptr);
        }

        void OnPlayerEnter(Player* player) override
        {
            if (!GetPersistentData(PERSISTENT_TEAM))
                ChooseSide(player);

            ScenarioInstance::OnPlayerEnter(player);
        }

        void OnCreatureCreate(Creature* creature) override
        {
            if (IsAllianceGroup())
                ShowOtherSide(creature);

            ScenarioInstance::OnCreatureCreate(creature);

            uint32 const entry = creature->GetEntry();
            if (IsTowerCreature(entry))
            {
                uint32 const tower = FindTower(creature, 5.0f, false);
                if (tower < TowerCount)
                    _towers[tower] = creature->GetGUID();
            }
            else if (entry == NPC_AMBER_BOMB)
                _bombs.push_back(creature->GetGUID());
            else if (creature->GetSpawnId() && (entry == NPC_NALLEY || entry == NPC_ADMIRAL_ZIGG
                || entry == NPC_ADMIRAL_ROGERS))
            {
                TeamId const team = creature->GetExactDist(&HordeDeck) < DeckRange ? TEAM_HORDE : TEAM_ALLIANCE;
                (entry == NPC_NALLEY ? _nalleys : _admirals)[team] = creature->GetGUID();
            }
            else if (creature->GetSpawnId() && !creature->IsImmuneToPC())
            {
                uint32 const tower = entry == NPC_SCORPID_RELOCATOR ? FindTower(creature, 25.0f, true)
                    : FindTower(creature, GuardRange, false);
                if (tower < TowerCount)
                    _guards[tower].push_back(creature->GetGUID());
            }
        }

        uint32 GetData(uint32 type) const override
        {
            if (type == DATA_READY)
                return GetStage() == STAGE_REPORT && IsCountdownRunning() ? 1 : 0;

            return ScenarioInstance::GetData(type);
        }

        void SetData(uint32 type, uint32 data) override
        {
            if (type != DATA_READY)
                ScenarioInstance::SetData(type, data);
            else if (GetData(DATA_READY))
                SkipCountdown();
        }

        bool SetBossState(uint32 type, EncounterState state) override
        {
            if (!ScenarioInstance::SetBossState(type, state))
                return false;

            if (type == DATA_COMMANDER && state == DONE && !IsFinished())
                Celebrate();

            return true;
        }

        void Update(uint32 diff) override
        {
            ScenarioInstance::Update(diff);

            if (_stepTimer > diff)
            {
                _stepTimer -= diff;
                return;
            }

            _stepTimer = StepInterval;
            if (IsFinished() || !GetAnyPlayer())
                return;

            CollectLatecomers();
            switch (GetStage())
            {
                case STAGE_REPORT:
                    UpdateReport();
                    break;
                case STAGE_QUARRY:
                case STAGE_STONES:
                case STAGE_PITS:
                    UpdateTowers();
                    break;
                case STAGE_HEART:
                    UpdateRoad();
                    break;
                case STAGE_COMMANDER:
                    UpdateCommander();
                    break;
                default:
                    break;
            }
        }

    protected:
        void ReadSaveDataMore(std::istringstream& data) override
        {
            ScenarioInstance::ReadSaveDataMore(data);
            SetCheckpoint(GetCheckpointOfStage());
        }

    private:
        enum AZVPersistentData
        {
            PERSISTENT_FALLEN           = PERSISTENT_SCENARIO_COUNT,    // a bit for each of Towers
            PERSISTENT_TEAM,                                            // TeamId + 1, 0 = nobody has come yet
            PERSISTENT_AZV_COUNT
        };

        bool IsAllianceGroup() const { return GetPersistentData(PERSISTENT_TEAM) == TEAM_ALLIANCE + 1; }
        TeamId GetSide() const { return IsAllianceGroup() ? TEAM_ALLIANCE : TEAM_HORDE; }
        Position const& GetDeck() const { return IsAllianceGroup() ? AllianceDeck : HordeDeck; }
        bool HasFallen(uint32 tower) const { return (GetPersistentData(PERSISTENT_FALLEN) & (1 << tower)) != 0; }

        void ChooseSide(Player* player)
        {
            Player const* leader = player;
            if (Group const* group = player->GetGroup())
                if (Player const* other = ObjectAccessor::FindConnectedPlayer(group->GetLeaderGUID()))
                    leader = other;

            StorePersistentData(PERSISTENT_TEAM, leader->GetTeamId() == TEAM_ALLIANCE ? TEAM_ALLIANCE + 1
                : TEAM_HORDE + 1);
            SetCheckpoint(GetCheckpointOfStage());
            if (!IsAllianceGroup())
                return;

            // Those around the entrance are there already.
            std::vector<Creature*> creatures;
            for (auto const& [spawnId, creature] : instance->GetCreatureBySpawnIdStore())
                creatures.push_back(creature);

            for (Creature* creature : creatures)
                ShowOtherSide(creature);
        }

        // The spawns carry the Alliance's soldiers. UpdateEntry keeps the flags of a spawn that is scenery.
        static void ShowOtherSide(Creature* creature)
        {
            for (OtherSide const& other : OtherSides)
            {
                uint32 const entry = creature->GetEntry() == other.AllianceSoldier ? other.HordeSoldier
                    : creature->GetEntry() == other.HordeSoldier ? other.AllianceSoldier : 0;
                if (!entry || !creature->GetSpawnId())
                    continue;

                creature->UpdateEntry(entry, creature->GetCreatureData(), true, true);
                creature->SetOriginalEntry(entry);
                return;
            }
        }

        void NalleySays(uint8 text, Milliseconds delay = 0ms)
        {
            DCPandaria::SayIfText(instance->GetCreature(_nalleys[GetSide()]), text, GetAnyPlayer(), delay);
        }

        bool IsPlayerNear(Position const& where, float range) const
        {
            for (auto const& ref : instance->GetPlayers())
                if (Player const* player = ref.GetSource())
                    if (player->IsAlive() && !player->IsGameMaster() && player->GetExactDist(&where) < range)
                        return true;

            return false;
        }

        // The dead get up at the checkpoint by themselves.
        template <class Check>
        void MovePlayers(Position const& where, Check&& isMeant)
        {
            instance->DoForAllPlayers([&](Player* player)
            {
                if (player->IsAlive() && !player->IsGameMaster() && !player->GetMovementMgr().IsBeingTeleported()
                    && isMeant(player))
                    player->NearTeleportTo(where.GetPositionX(), where.GetPositionY(), where.GetPositionZ(),
                        where.GetOrientation(), false, false, true);
            });
        }

        Position GetCheckpointOfStage() const
        {
            switch (GetStage())
            {
                case STAGE_REPORT:
                    return GetDeck();
                case STAGE_HEART:
                    return GetBossState(DATA_SQUAD_LEADER) == DONE ? Plaza : Beach;
                case STAGE_COMMANDER:
                    return Plaza;
                default:
                    break;
            }

            // The last tower that has fallen: the group has been there.
            for (uint32 i = TowerCount; i-- > 0;)
                if (HasFallen(i) && Towers[i].Stage <= GetStage())
                    return Towers[i].Place;

            return Landing;
        }

        // Whoever comes later stands on the deck of the Horde's ship.
        void CollectLatecomers()
        {
            Position const where = GetCheckpointOfStage();
            bool const isReport = GetStage() == STAGE_REPORT;
            if (isReport && !IsAllianceGroup())
                return;

            MovePlayers(where, [isReport](Player const* player)
            {
                return player->GetExactDist(&HordeDeck) < DeckRange
                    || (!isReport && player->GetExactDist(&AllianceDeck) < DeckRange);
            });
        }

        // ---------------------------------------------------------------------------------- stage 1

        void UpdateReport()
        {
            if (IsCountdownRunning() || !IsPlayerNear(GetDeck(), DeckRange))
                return;

            SetCheckpoint(GetDeck());
            DCPandaria::SayIfText(instance->GetCreature(_admirals[GetSide()]), SAY_REPORT, GetAnyPlayer(), 2s);
            NalleySays(SAY_WORK, 8s);
            NalleySays(SAY_SHIELD_GENERATORS, 14s);
            NalleySays(SAY_OVERRUN, 23s);
            StartCountdown(WORLD_STATE_LEAVES_IN, FirstWait, [this]
            {
                NalleySays(SAY_GOING_IN);
                StartStage(STAGE_QUARRY);
                SetCheckpoint(Landing);
                MovePlayers(Landing, [](Player const* /*player*/) { return true; });
                NalleySays(SAY_AMBER_BOMBS, 6s);
            });
        }

        // ---------------------------------------------------------------------------------- stages 2 to 4

        uint32 CountGuards(uint32 tower) const
        {
            auto const isAlive = [this](ObjectGuid const& guid)
            {
                Creature const* guard = instance->GetCreature(guid);
                return guard && guard->IsAlive();
            };
            return uint32(std::count_if(_guards[tower].begin(), _guards[tower].end(), isAlive));
        }

        void UpdateTowers()
        {
            uint32 fallen = 0;
            uint32 guardsHere = 0;
            std::vector<Position> open;
            for (uint32 i = 0; i < TowerCount; ++i)
            {
                // Towers of the next stage may fall before their time, their stage counts them.
                if (HasFallen(i))
                {
                    fallen += Towers[i].Stage == GetStage() ? 1 : 0;
                    RemoveOldTower(i);
                    continue;
                }

                uint32 const guards = CountGuards(i);
                bool const isPlayerThere = IsPlayerNear(Towers[i].Place, TowerRange);
                if (guards && isPlayerThere)
                {
                    guardsHere = std::max(guardsHere, guards);
                    ShootBombs(i);
                }

                // After a restart the dead guards are not there at all: then somebody has to go and look, and the grid
                // gets time to load the living.
                _openTime[i] = guards || (_guards[i].empty() && !isPlayerThere) ? 0 : _openTime[i] + 1;
                if (_openTime[i] >= GuardsMissing)
                    Fall(i);
                else if (Towers[i].Stage == GetStage())
                    open.push_back(Towers[i].Place);
            }

            ShowWorldState(WORLD_STATE_TOWERS, std::min(fallen, TowersOfAStage));
            ShowWorldState(WORLD_STATE_GUARDS, GetStage() == STAGE_PITS ? 0 : guardsHere);
            ShowWay(open, GetStage() == STAGE_PITS ? "Scorpid Relocator" : "Sonic Control Tower");
            if (fallen < TowersOfAStage || _strikes)
                return;

            ShowWorldState(WORLD_STATE_TOWERS, 0);
            ShowWorldState(WORLD_STATE_GUARDS, 0);
            StartStage(GetStage() + 1);
            SetCheckpoint(GetCheckpointOfStage());
            if (GetStage() == STAGE_STONES)
                NalleySays(SAY_PROTECTING, 3s);
            else if (GetStage() == STAGE_PITS)
                NalleySays(SAY_SCORPIDS, 3s);
            else
                NalleySays(SAY_SHIELD_DOWN, 1s);
        }

        // Still there after a restart, although it has fallen before
        void RemoveOldTower(uint32 tower)
        {
            if (_strikes || _towers[tower].IsEmpty())
                return;

            if (Creature* old = instance->GetCreature(_towers[tower]))
                old->DespawnOrUnsummon(0ms, Seconds(DAY));

            for (Creature* bomb : GetBombs(tower))
                bomb->DespawnOrUnsummon(0ms, Seconds(DAY));

            _towers[tower].Clear();
        }

        std::vector<Creature*> GetBombs(uint32 tower) const
        {
            std::vector<Creature*> bombs;
            for (ObjectGuid const& guid : _bombs)
                if (Creature* bomb = instance->GetCreature(guid))
                    if (bomb->IsAlive() && bomb->GetExactDist(&Towers[tower].Place) < BombRange)
                        bombs.push_back(bomb);

            return bombs;
        }

        void Fall(uint32 tower)
        {
            StorePersistentData(PERSISTENT_FALLEN, GetPersistentData(PERSISTENT_FALLEN) | (1 << tower));
            SetCheckpoint(Towers[tower].Place);
            if (Towers[tower].Stage == STAGE_PITS)
                return;                         // it lies there with its scorpid

            if (Towers[tower].Stage == STAGE_STONES && GetStage() == STAGE_STONES)
                NalleySays(SAY_FEW_MORE, 6s);

            ++_strikes;
            SendGunship(tower, [this, tower]
            {
                _strikes -= std::min<uint32>(_strikes, 1);
                for (Creature* bomb : GetBombs(tower))
                    Explode(bomb);

                if (Creature* target = instance->GetCreature(_towers[tower]))
                    Explode(target);

                _towers[tower].Clear();
            });
        }

        static void Explode(Creature* target)
        {
            target->CastSpell(target, SPELL_EXPLOSION, true);
            target->DespawnOrUnsummon(700ms, Seconds(DAY));
        }

        // Once at each tower: the bombs beside the guards go up while they fight.
        void ShootBombs(uint32 tower)
        {
            if (_bombsShot & (1 << tower))
                return;

            std::vector<Creature*> const bombs = GetBombs(tower);
            bool const isFighting = std::any_of(_guards[tower].begin(), _guards[tower].end(),
                [this](ObjectGuid const& guid)
                {
                    Creature const* guard = instance->GetCreature(guid);
                    return guard && guard->IsAlive() && guard->IsInCombat();
                });
            if (bombs.empty() || !isFighting)
                return;

            _bombsShot |= 1 << tower;
            SendGunship(tower, [this, tower]
            {
                std::vector<Creature*> const targets = GetBombs(tower);
                for (std::size_t i = 0; i < targets.size() && i < 2; ++i)
                    Explode(targets[i]);

                for (ObjectGuid const& guid : _guards[tower])
                    if (Creature* guard = instance->GetCreature(guid))
                        if (guard->IsAlive() && guard->IsInCombat())
                            guard->SetHealth(std::max<uint32>(1, guard->GetHealth()
                                - std::min(guard->GetHealth(), guard->CountPctFromMaxHealth(BombDamage))));

                NalleySays(SAY_GOOD_SHOT, 1s);
            });
        }

        // It comes from the sea, fires three shells and flies on. The action runs when they have hit.
        void SendGunship(uint32 tower, std::function<void()> action)
        {
            Position const& place = Towers[tower].Place;
            Position const from = { place.GetPositionX() + 10.0f, place.GetPositionY() - 75.0f,
                place.GetPositionZ() + 62.0f, 1.57f };
            Position const over = { place.GetPositionX(), place.GetPositionY() - 14.0f, place.GetPositionZ() + 32.0f,
                1.57f };
            Position const away = { place.GetPositionX() - 20.0f, place.GetPositionY() + 90.0f,
                place.GetPositionZ() + 75.0f, 1.57f };

            ObjectGuid gunshipGuid;
            if (TempSummon* gunship = instance->SummonCreature(
                IsAllianceGroup() ? NPC_SKYFIRE_GYROCOPTER : NPC_KORKRON_GUNSHIP, from))
            {
                gunshipGuid = gunship->GetGUID();
                gunship->setActive(true);
                gunship->GetMotionMaster()->MovePoint(0, over, FORCED_MOVEMENT_NONE, 28.0f, false);
                gunship->DespawnOrUnsummon(11s);
            }

            scheduler.Schedule(2600ms, [this, gunshipGuid, tower](TaskContext context)
            {
                Creature* gunship = instance->GetCreature(gunshipGuid);
                Creature* target = instance->GetCreature(_towers[tower]);
                if (gunship && target)
                    gunship->CastSpell(target, SPELL_BOMBARD, true);
                if (context.GetRepeatCounter() < 2)
                    context.Repeat(500ms);
            }).Schedule(4500ms, [action = std::move(action)](TaskContext const& /*context*/)
            {
                action();
            }).Schedule(5500ms, [this, gunshipGuid, away](TaskContext const& /*context*/)
            {
                if (Creature* gunship = instance->GetCreature(gunshipGuid))
                    gunship->GetMotionMaster()->MovePoint(1, away, FORCED_MOVEMENT_NONE, 28.0f, false);
            });
        }

        // ---------------------------------------------------------------------------------- stages 5 and 6

        // The gunship takes everybody who is still in the north to the beach.
        void UpdateRoad()
        {
            bool isAnybodyLeft = false;
            for (auto const& ref : instance->GetPlayers())
                if (Player* player = ref.GetSource())
                    isAnybodyLeft |= player->IsAlive() && !player->IsGameMaster() && !IsInTheSouth(player)
                        && !player->GetMovementMgr().IsBeingTeleported();

            if (isAnybodyLeft && !IsCountdownRunning())
                StartCountdown(WORLD_STATE_LEAVES_IN, SecondWait, [this]
                {
                    MovePlayers(Beach, [](Player const* player) { return !IsInTheSouth(player); });
                });
            else if (!isAnybodyLeft && IsCountdownRunning())
                StopCountdown();

            if (isAnybodyLeft)
                return;

            if (GetBossState(DATA_SQUAD_LEADER) != DONE)
            {
                ShowWay({ Plaza }, IsAllianceGroup() ? "Squad Leader Bosh" : "Team Leader Scooter");
                return;
            }

            StartStage(STAGE_COMMANDER);
            SetCheckpoint(Plaza);
        }

        void UpdateCommander()
        {
            ShowWay({ Heart }, "Commander Tel'vrak");
            Creature* commander = GetCreature(DATA_COMMANDER);
            if (!commander || !commander->IsAlive() || !commander->IsImmuneToPC())
                return;

            commander->SetImmuneToAll(false);
            commander->SetReactState(REACT_AGGRESSIVE);
        }

        void Celebrate()
        {
            FinishScenario();

            // Somebody has to take the group back.
            instance->SummonCreature(NPC_NALLEY, NalleyAtTheEnd);
            if (TempSummon* gunship = instance->SummonCreature(
                IsAllianceGroup() ? NPC_SKYFIRE_GYROCOPTER : NPC_KORKRON_GUNSHIP, GunshipAtTheEnd))
                gunship->setActive(true);
        }

        uint32 _stepTimer = StepInterval;

        ObjectGuid _nalleys[2];                 // by TeamId: each ship has its crew
        ObjectGuid _admirals[2];
        ObjectGuid _towers[TowerCount];
        GuidVector _guards[TowerCount];         // for a scorpid that carries a tower: itself
        uint32 _openTime[TowerCount] = { };     // seconds without a living guard
        GuidVector _bombs;
        uint32 _bombsShot = 0;                  // a bit for each tower
        uint32 _strikes = 0;                    // towers whose explosion is still to come
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_assault_on_zanvess_InstanceMapScript(map);
    }
};

void AddSC_instance_assault_on_zanvess()
{
    DCPandaria::AddScenarioGuide({ NPC_KLAXXIVA_VOR, MapZanvess, 230,
        "Take us to the ships off Zan'vess. (Scenario \"Assault on Zan'vess\", 1 to 3 players)", HordeDeck,
        WorldLocation(870, 196.6f, 3192.9f, 214.6f, 3.97f) });

    new instance_assault_on_zanvess();
}
