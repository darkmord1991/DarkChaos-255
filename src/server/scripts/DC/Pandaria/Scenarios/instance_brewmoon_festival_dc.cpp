/*
 * Brewmoon Festival (map 1051) instance script.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (instance_brewmoon_festival.cpp and brewmoon_festival.cpp of
 * src/server/scripts/Pandaria/Scenarios/BrewmoonFestival at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   instance_brewmoon_festival     map 1051
 *
 * Four stages:
 *   The last ingredients       grain, pure water and snapper weed, in any order: virmen and their den mother in the
 *                              silos, water spirits and Li Te on the lake, saurok and Karsar at the river.
 *   Bataari scouts             three parties at the ways into the village, a fourth comes by boat.
 *   Defend Binan Village       three waves, each with a war yeti at the end. After the first one the brew is ready.
 *   Warbringer Qobi            comes down from the steppes.
 *
 * DC deltas vs LoA:
 *   * Nothing is clicked: the helpers take what the enemies have guarded. The sack of grain, the globe of water, the
 *     kites and the balloon are not needed.
 *   * The village's defences (MoP: players set them up with clicks) come by themselves: two more warriors stand at
 *     every post whose scouts are dead.
 *   * The Kun-Lai Kicker is on everybody as soon as it is ready, and gives 15 % more damage as well.
 *   * Raiders who have lost their way are brought to the players after a while.
 *   * The Water Walking of the lake comes from the script and lasts as long as somebody is out there.
 */

#include "Creature.h"
#include "EventMap.h"
#include "InstanceMapScript.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "MoveSplineInit.h"
#include "Player.h"
#include "Random.h"
#include "ScriptMgr.h"
#include "SpellAuras.h"
#include "TemporarySummon.h"
#include "../pandaria_script_helpers.h"
#include "brewmoon_festival_dc.h"
#include "pandaria_scenario.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <iterator>
#include <utility>
#include <vector>

using namespace BrewmoonFestival;

namespace
{
enum Texts
{
    // Brewmaster Boof
    SAY_BOOF_HELLO              = 0,
    SAY_BOOF_LAST_INGREDIENT    = 1,
    SAY_BOOF_TOSS_IN            = 2,
    SAY_BOOF_HARD_PART          = 3,
    SAY_BOOF_YAUNGOL            = 4,
    SAY_BOOF_INVESTIGATE        = 5,
    SAY_BOOF_GET_TO_SAFETY      = 6,
    SAY_BOOF_KICKER_READY       = 7,
    SAY_BOOF_SAVED              = 8,

    // Commander Hsieh
    SAY_HSIEH_SCOUTS            = 0,
    SAY_HSIEH_WARBRINGER        = 1,

    // Mistweaver Nian
    SAY_NIAN_SISTERS            = 0,

    // Assistant Kieu
    SAY_KIEU_HELP               = 0,
    SAY_KIEU_THANKS             = 1,
    SAY_KIEU_MORE               = 2,
    SAY_KIEU_DEN_MOTHER         = 3,
    SAY_KIEU_THAT_WILL_TEACH    = 4,
    SAY_KIEU_GOODBYE            = 5,

    // Assistant Tart
    SAY_TART_HELP               = 0,
    SAY_TART_PURE_WATER         = 1,
    SAY_TART_THANKS             = 2,

    // Assistant Buzaki
    SAY_BUZAKI_THANKS           = 0,
    SAY_BUZAKI_BOAT             = 1,

    // Apothecary Cheng
    SAY_CHENG_UNCONSCIOUS       = 0
};

enum Spells
{
    SPELL_KUN_LAI_KICKER        = 125369,
    SPELL_ROOF_FIRE             = 126857,
    SPELL_WATER_WALKING         = 131861
};

enum WorldStates
{
    WORLD_STATE_STAGE_INGREDIENTS   = 9780,
    WORLD_STATE_STAGE_SCOUTS        = 9781,
    WORLD_STATE_STAGE_WAVES         = 9782,
    WORLD_STATE_STAGE_QOBI          = 9783,
    WORLD_STATE_FINISHED            = 9784,
    WORLD_STATE_INGREDIENTS         = 9785,     // of 3
    WORLD_STATE_FESTIVAL_IN         = 9786,     // seconds
    WORLD_STATE_PARTIES             = 9787,
    WORLD_STATE_WAVE                = 9788,     // of 3
    WORLD_STATE_WAVE_IN             = 9789,     // seconds
    WORLD_STATE_RAIDERS             = 9790,
    WORLD_STATE_QOBI_IN             = 9791      // seconds
};

enum Events
{
    EVENT_BOAT_SETS_OUT         = 1,
    EVENT_BOAT_LANDS,
    EVENT_OUTRUNNERS,
    EVENT_YAUNGOL,
    EVENT_FLAMECALLERS,
    EVENT_WAR_YETI,
    EVENT_VILLAGERS_LEAVE
};

enum Posts
{
    POST_BRIDGE                 = 0,
    POST_PASSAGE,
    POST_STEPPES,
    POST_LANDING,
    POST_COUNT
};

struct Post
{
    Position Where;
    Position From;                              // where a wave comes from
};

Post const PostPlaces[POST_COUNT] =
{
    { { 1799.98f, 314.42f, 478.08f, 4.91f }, { 1812.03f, 210.09f, 478.64f, 1.73f } },
    { { 1669.69f, 285.60f, 476.53f, 3.98f }, { 1599.81f, 244.56f, 476.57f, 0.34f } },
    { { 1819.68f, 420.19f, 487.47f, 0.83f }, { 1880.14f, 547.02f, 489.65f, 4.21f } },
    { { 1735.07f, 293.63f, 475.54f, 1.28f }, { 1734.15f, 286.66f, 475.45f, 1.28f } }
};

struct Wave
{
    Posts From;
    char const* Announcement;
    char const* YetiAnnouncement;
    uint32 Yaungol;
    uint32 Flamecallers;
};

Wave const Waves[] =
{
    {
        POST_STEPPES, "Raiders come down from the steppes!",
        "A Bataari War Yeti approaches from the west!", 2, 1
    },
    {
        POST_BRIDGE, "Raiders come over the bridge!",
        "A Bataari War Yeti approaches from the Bridge!", 3, 1
    },
    {
        POST_PASSAGE, "Raiders come through the passage!",
        "A Bataari War Yeti approaches from the Ancient Passage!", 3, 2
    }
};

uint32 const WaveCount = uint32(std::size(Waves));
uint32 const IngredientCount = 3;

ObjectData const creatureData[] =
{
    { NPC_BOOF,            DATA_BOOF       },
    { NPC_HSIEH,           DATA_HSIEH      },
    { NPC_NIAN,            DATA_NIAN       },
    { NPC_KIEU,            DATA_KIEU       },
    { NPC_TART,            DATA_TART       },
    { NPC_BUZAKI,          DATA_BUZAKI     },
    { NPC_DEN_MOTHER_MOOF, DATA_DEN_MOTHER },
    { NPC_LI_TE,           DATA_LAKE_LORD  },
    { NPC_WARBRINGER_QOBI, DATA_WARBRINGER },
    { 0,                   0               }
};

ObjectGuid::LowType const SpawnChengAtTheRiver = 3746657;       // a second one stands in the village

Position const Arrival = { 1740.5f, 309.0f, 477.0f, 1.14f };
Position const VillageCenter = { 1768.0f, 326.0f, 478.3f, 3.5f };       // where the raiders want to go
Position const BesideNian = { 1779.0f, 335.0f, 479.0f, 3.9f };

Position const BoofAtWork = { 1703.27f, 333.46f, 479.83f, 3.04f };
Position const BoofOnBarrel = { 1696.58f, 333.87f, 483.19f, 2.96f };
Position const KieuAtBarrel = { 1702.0f, 329.0f, 479.9f, 2.6f };
Position const TartAtBarrel = { 1704.0f, 334.5f, 479.9f, 3.1f };
Position const BuzakiAtBarrel = { 1703.0f, 338.0f, 479.9f, 3.6f };

Position const Silos = { 1769.5f, 398.8f, 482.2f, 4.84f };              // the den mother comes up here
Position const LakeShore = { 1925.0f, 330.0f, 475.9f, 0.0f };
Position const RiverCamp = { 1600.0f, 203.0f, 478.5f, 0.0f };
Position const BesideBuzaki = { 1587.5f, 197.5f, 477.5f, 3.9f };

Position const BoatWay[] =
{
    { 1612.54f, 225.31f, 475.39f, 0.60f },
    { 1653.85f, 250.05f, 475.45f, 0.50f },
    { 1692.88f, 271.49f, 475.45f, 0.40f },
    { 1734.15f, 286.66f, 475.45f, 0.40f }
};

float const BoatSpeed = 10.0f;
Milliseconds const BoatTime = 14s;

Position const QobiFrom = { 1921.43f, 533.07f, 483.60f, 4.35f };
Position const QobiArena = { 1827.61f, 372.23f, 481.51f, 3.97f };

// 124556 is the launcher's own one, the others are the big ones in the sky.
uint32 const Fireworks[] = { 124556, 126169, 128313, 128314, 128316, 128317, 128318 };

uint32 const StepInterval = 1 * IN_MILLISECONDS;
uint32 const LostAfter = 150 * IN_MILLISECONDS;         // a wave takes this long before leftovers are brought
uint32 const LostAgain = 30 * IN_MILLISECONDS;
uint32 const LongestMarch = 45 * IN_MILLISECONDS;       // Qobi's way into the village
float const LakeRange = 45.0f;

Seconds const FestivalWait = 18s;
Seconds const FirstWaveWait = 30s;
Seconds const NextWaveWait = 20s;
Seconds const QobiWait = 15s;
}

class instance_brewmoon_festival : public InstanceMapScript
{
public:
    instance_brewmoon_festival() : InstanceMapScript(BMFScriptName, MapBrewmoonFestival) { }

    struct instance_brewmoon_festival_InstanceMapScript : public DCPandaria::ScenarioInstance
    {
        enum FestivalPersistentData
        {
            PERSISTENT_POSTS    = PERSISTENT_SCENARIO_COUNT,    // one bit for each post without scouts
            PERSISTENT_WAVES,                                   // how many are beaten
            PERSISTENT_COUNT
        };

        instance_brewmoon_festival_InstanceMapScript(Map* map) : ScenarioInstance(map,
            {
                { WORLD_STATE_STAGE_INGREDIENTS,
                    "Help Boof's assistants: grain from the silos, pure water from the lake, weed from the river!"  },
                { WORLD_STATE_STAGE_SCOUTS,  "Bataari scouts! Drive them from the ways into the village!"           },
                { WORLD_STATE_STAGE_WAVES,   "Defend Binan Village until the brew is ready!"                        },
                { WORLD_STATE_STAGE_QOBI,    "Warbringer Qobi is coming himself!"                                   },
                { WORLD_STATE_FINISHED,      "The village is saved. Let the Brewmoon Festival begin!"               }
            }, NPC_WARBRINGER_QOBI, Arrival)
        {
            SetHeaders(DataHeader);
            SetBossNumber(ENCOUNTER_COUNT);
            SetPersistentDataCount(PERSISTENT_COUNT);
            LoadObjectData(creatureData, nullptr);
        }

        void OnCreatureCreate(Creature* creature) override
        {
            ScenarioInstance::OnCreatureCreate(creature);

            switch (creature->GetEntry())
            {
                case NPC_HUNGRY_VIRMEN:
                    _virmen.push_back(creature->GetGUID());
                    break;
                case NPC_WATER_SPIRIT:
                    _spirits.push_back(creature->GetGUID());
                    break;
                case NPC_BINAN_VILLAGER:
                case NPC_BINAN_VILLAGER_2:
                case NPC_BINAN_VILLAGER_3:
                    _villagers.push_back(creature->GetGUID());
                    break;
                case NPC_ROOF_FIRE:
                    _roofFires.push_back(creature->GetGUID());
                    break;
                case NPC_FIREWORKS_LAUNCHER:
                    _launchers.push_back(creature->GetGUID());
                    break;
                case NPC_CHENG:
                    if (creature->GetSpawnId() == SpawnChengAtTheRiver)
                        _cheng = creature->GetGUID();
                    break;
                default:
                    break;
            }
        }

        void OnPlayerLeave(Player* player) override
        {
            ScenarioInstance::OnPlayerLeave(player);
            player->RemoveAurasDueToSpell(SPELL_KUN_LAI_KICKER);
            player->RemoveAurasDueToSpell(SPELL_WATER_WALKING);
        }

        uint32 GetData(uint32 type) const override
        {
            if (type == DATA_READY)
                return IsCountdownRunning() ? 1 : 0;

            return ScenarioInstance::GetData(type);
        }

        void SetData(uint32 type, uint32 data) override
        {
            if (type == DATA_READY)
                SkipCountdown();
            else
                ScenarioInstance::SetData(type, data);
        }

        bool SetBossState(uint32 type, EncounterState state) override
        {
            if (!ScenarioInstance::SetBossState(type, state))
                return false;

            if (state != DONE)
                return true;

            switch (type)
            {
                case DATA_MOOF:
                    Say(DATA_KIEU, SAY_KIEU_THAT_WILL_TEACH, 2s);
                    Say(DATA_KIEU, SAY_KIEU_GOODBYE, 7s);
                    SendHome(DATA_KIEU, KieuAtBarrel, 8s);
                    break;
                case DATA_LI_TE:
                    Say(DATA_TART, SAY_TART_THANKS, 2s);
                    SendHome(DATA_TART, TartAtBarrel, 6s);
                    break;
                case DATA_QOBI:
                    if (GetStage() == STAGE_QOBI)       // not while a saved copy is read
                        Celebrate();
                    break;
                default:
                    break;
            }

            return true;
        }

        void Update(uint32 diff) override
        {
            ScenarioInstance::Update(diff);
            if (IsFinished())
                return;

            bool const isAnybodyThere = GetAnyPlayer() != nullptr;
            if (isAnybodyThere)
            {
                _events.Update(diff);
                while (uint32 const eventId = _events.ExecuteEvent())
                    ExecuteEvent(eventId);
            }

            _waveTime += diff;
            if (_stepTimer > diff)
            {
                _stepTimer -= diff;
                return;
            }

            _stepTimer = StepInterval;
            RemoveDead(_raiders);
            if (!isAnybodyThere)
            {
                GiveUpWave();
                SendBossesHome();
                return;
            }

            if (GetStage() != STAGE_INGREDIENTS)
                KeepBoofOnBarrel();

            switch (GetStage())
            {
                case STAGE_INGREDIENTS:
                    UpdateIngredients();
                    break;
                case STAGE_SCOUTS:
                    UpdateScouts();
                    break;
                case STAGE_WAVES:
                    UpdateWaves();
                    break;
                case STAGE_QOBI:
                    UpdateQobi();
                    break;
                default:
                    break;
            }

            UpdateVillage();
        }

    protected:
        // Whoever dies in a wave waits for its end, or until everybody is dead (GiveUpWave).
        bool CanRevive() const override { return ScenarioInstance::CanRevive() && !_isWaveOn; }

    private:
        // ---------------------------------------------------------------------------------- helpers

        void Say(uint32 speaker, uint8 text, Milliseconds delay = 0ms)
        {
            DCPandaria::SayIfText(GetCreature(speaker), text, GetAnyPlayer(), delay);
        }

        bool IsPlayerNear(Position const& where, float range) const
        {
            for (auto const& ref : instance->GetPlayers())
                if (Player const* player = ref.GetSource())
                    if (player->IsAlive() && !player->IsGameMaster() && player->GetExactDist(&where) < range)
                        return true;

            return false;
        }

        bool IsPlayerNear(uint32 dataType, float range)
        {
            Creature const* creature = GetCreature(dataType);
            return creature && IsPlayerNear(creature->GetPosition(), range);
        }

        Player* GetNearestPlayer(Creature const* creature) const
        {
            Player* nearest = nullptr;
            for (auto const& ref : instance->GetPlayers())
                if (Player* player = ref.GetSource())
                    if (player->IsAlive() && !player->IsGameMaster()
                        && (!nearest || creature->GetExactDist(player) < creature->GetExactDist(nearest)))
                        nearest = player;

            return nearest;
        }

        // More threat than the warriors of the village can have made
        static void SetOn(Creature* creature, Player* player)
        {
            creature->AI()->AttackStart(player);
            creature->GetThreatMgr().AddThreat(player, float(creature->GetMaxHealth()), nullptr, true, true);
        }

        void RemoveDead(GuidVector& creatures)
        {
            std::erase_if(creatures, [this](ObjectGuid const& guid)
            {
                Creature const* creature = instance->GetCreature(guid);
                return !creature || !creature->IsAlive();
            });
        }

        uint32 CountLiving(GuidVector const& creatures) const
        {
            return uint32(std::count_if(creatures.begin(), creatures.end(), [this](ObjectGuid const& guid)
            {
                Creature const* creature = instance->GetCreature(guid);
                return creature && creature->IsAlive();
            }));
        }

        static void MoveAtOnce(Creature* creature, Position const& where)
        {
            creature->NearTeleportTo(where.GetPositionX(), where.GetPositionY(), where.GetPositionZ(),
                where.GetOrientation());
        }

        // The helper runs to the barrel with what he has.
        void SendHome(uint32 dataType, Position const& where, Milliseconds delay)
        {
            scheduler.Schedule(delay, [this, dataType, where](TaskContext const& /*context*/)
            {
                Creature* helper = GetCreature(dataType);
                if (!helper)
                    return;

                helper->setActive(true);
                helper->SetWalk(false);
                helper->SetHomePosition(where);
                helper->GetMotionMaster()->MovePoint(0, where);
            });
        }

        // An enemy near the place. With a way to go he runs there and stays, unless he meets somebody.
        Creature* SummonFoe(uint32 entry, Position const& place, Position const* goal = nullptr)
        {
            Position start = place;
            start.m_positionX += frand(-3.0f, 3.0f);
            start.m_positionY += frand(-3.0f, 3.0f);
            start.m_positionZ = instance->GetHeight(start.GetPositionX(), start.GetPositionY(),
                place.GetPositionZ() + 4.0f);
            if (std::fabs(start.GetPositionZ() - place.GetPositionZ()) > 4.0f)
                start = place;

            TempSummon* foe = instance->SummonCreature(entry, start);
            if (!foe || !goal)
                return foe;

            foe->setActive(true);
            foe->SetWalk(false);
            foe->SetHomePosition(*goal);
            foe->GetMotionMaster()->MovePoint(0, *goal);
            return foe;
        }

        // ---------------------------------------------------------------------------------- stage 1

        void UpdateIngredients()
        {
            if (!_boofGreeted && IsPlayerNear(DATA_BOOF, 30.0f))
            {
                _boofGreeted = true;
                Say(DATA_BOOF, SAY_BOOF_HELLO, 2s);
                SendHome(DATA_BOOF, BoofAtWork, 8s);
            }

            std::vector<Position> open;
            uint32 found = 0;
            for (auto const& [state, place] : { std::pair(DATA_MOOF, Silos), std::pair(DATA_LI_TE, LakeShore),
                std::pair(DATA_KARSAR, RiverCamp) })
            {
                if (IsBossDone(state))
                    ++found;
                else
                    open.push_back(place);
            }

            ShowWorldState(WORLD_STATE_INGREDIENTS, found);
            ShowWay(open, "Ingredients for the Kun-Lai Kicker");

            if (!IsBossDone(DATA_MOOF))
                UpdateSilos();
            if (!IsBossDone(DATA_LI_TE))
                UpdateLake();
            if (IsBossDone(DATA_KARSAR))
                WakeBuzaki();

            if (found < IngredientCount || IsCountdownRunning())
                return;

            Say(DATA_BOOF, SAY_BOOF_LAST_INGREDIENT, 2s);
            Say(DATA_BOOF, SAY_BOOF_TOSS_IN, 7s);
            Say(DATA_BOOF, SAY_BOOF_HARD_PART, 12s);
            _isBoofOnBarrel = true;
            if (Creature* boof = GetCreature(DATA_BOOF))
            {
                boof->SetHomePosition(BoofOnBarrel);
                if (boof->GetExactDist(&BoofOnBarrel) < 15.0f)
                    boof->GetMotionMaster()->MoveJump(BoofOnBarrel, 8.0f, 8.0f);
                else
                    MoveAtOnce(boof, BoofOnBarrel);
            }

            StartCountdown(WORLD_STATE_FESTIVAL_IN, FestivalWait, [this] { SightScouts(); });
        }

        void UpdateSilos()
        {
            if (!_kieuCalled && IsPlayerNear(DATA_KIEU, 40.0f))
            {
                _kieuCalled = true;
                Say(DATA_KIEU, SAY_KIEU_HELP);
            }

            if (_virmen.empty())
                return;

            uint32 const left = CountLiving(_virmen);
            if (!_kieuThanked && left && left * 2 <= _virmen.size())
            {
                _kieuThanked = true;
                Say(DATA_KIEU, SAY_KIEU_THANKS);
                Say(DATA_KIEU, SAY_KIEU_MORE, 5s);
            }

            Creature const* denMother = GetCreature(DATA_DEN_MOTHER);
            if (left || (denMother && denMother->IsAlive()) || !IsPlayerNear(Silos, 60.0f))
                return;

            // The first time she lets them wait for a moment.
            if (!_denMotherComes)
            {
                _denMotherComes = true;
                Say(DATA_KIEU, SAY_KIEU_DEN_MOTHER);
                return;
            }

            SummonFoe(NPC_DEN_MOTHER_MOOF, Silos);
        }

        void UpdateLake()
        {
            if (!_tartCalled && IsPlayerNear(DATA_TART, 40.0f))
            {
                _tartCalled = true;
                Say(DATA_TART, SAY_TART_HELP);
            }

            instance->DoForAllPlayers([](Player* player)
            {
                if (!player->IsAlive() || player->IsGameMaster() || player->GetExactDist2d(&LakeCenter) > LakeRange)
                    return;

                Aura const* aura = player->GetAura(SPELL_WATER_WALKING);
                if (!aura || aura->GetDuration() < 30 * IN_MILLISECONDS)
                    player->CastSpell(player, SPELL_WATER_WALKING, true);
            });

            if (_liTeCalled || _spirits.empty() || CountLiving(_spirits))
                return;

            Creature* liTe = GetCreature(DATA_LAKE_LORD);
            if (!liTe)
                return;

            _liTeCalled = true;
            Say(DATA_TART, SAY_TART_PURE_WATER);
            liTe->AI()->DoAction(ACTION_COME_DOWN);
        }

        // Cheng runs to him and finds him alive.
        void WakeBuzaki()
        {
            Creature* cheng = instance->GetCreature(_cheng);
            if (_isBuzakiAwake || !cheng)
                return;

            if (!_chengSent)
            {
                _chengSent = true;
                _chengTime = 0;
                cheng->setActive(true);
                cheng->SetWalk(false);
                cheng->SetHomePosition(BesideBuzaki);
                cheng->GetMotionMaster()->MovePoint(0, BesideBuzaki);
                return;
            }

            if (cheng->GetExactDist(&BesideBuzaki) > 4.0f && ++_chengTime < 30)
                return;

            _isBuzakiAwake = true;
            DCPandaria::SayIfText(cheng, SAY_CHENG_UNCONSCIOUS);
            Say(DATA_BUZAKI, SAY_BUZAKI_THANKS, 7s);
            Say(DATA_BUZAKI, SAY_BUZAKI_BOAT, 12s);
            SendHome(DATA_BUZAKI, BuzakiAtBarrel, 16s);
            scheduler.Schedule(5s, [this](TaskContext const& /*context*/)
            {
                if (Creature* buzaki = GetCreature(DATA_BUZAKI))
                    buzaki->SetStandState(UNIT_STAND_STATE_STAND);
            });
        }

        // ---------------------------------------------------------------------------------- stage 2

        void SightScouts()
        {
            ShowWorldState(WORLD_STATE_INGREDIENTS, 0);
            StartStage(STAGE_SCOUTS);
            Say(DATA_HSIEH, SAY_HSIEH_SCOUTS, 2s);
            Say(DATA_BOOF, SAY_BOOF_YAUNGOL, 7s);
            Say(DATA_BOOF, SAY_BOOF_INVESTIGATE, 10s);
            Say(DATA_BOOF, SAY_BOOF_GET_TO_SAFETY, 18s);
            Say(DATA_NIAN, SAY_NIAN_SISTERS, 24s);
        }

        bool IsPostDone(uint32 post) const
        {
            return (GetPersistentData(PERSISTENT_POSTS) & (1 << post)) != 0;
        }

        void UpdateScouts()
        {
            SetCheckpoint(BesideNian);
            if (!_scoutsSent)
            {
                _scoutsSent = true;
                for (uint32 post = 0; post < POST_LANDING; ++post)
                    if (!IsPostDone(post))
                        SendScouts(post);

                _events.ScheduleEvent(EVENT_VILLAGERS_LEAVE, 22s);
                if (!IsPostDone(POST_LANDING))
                    _events.ScheduleEvent(EVENT_BOAT_SETS_OUT, 30s);
            }

            std::vector<Position> open;
            for (uint32 post = 0; post < POST_COUNT; ++post)
            {
                if (IsPostDone(post))
                    continue;

                RemoveDead(_scouts[post]);
                if (_isPostTaken[post] && _scouts[post].empty())
                {
                    StorePersistentData(PERSISTENT_POSTS, GetPersistentData(PERSISTENT_POSTS) | (1 << post));
                    SendGuards(post);
                    continue;
                }

                if (post != POST_LANDING || _isPostTaken[post])
                    open.push_back(PostPlaces[post].Where);
            }

            uint32 left = 0;
            for (uint32 post = 0; post < POST_COUNT; ++post)
                left += IsPostDone(post) ? 0 : 1;

            ShowWorldState(WORLD_STATE_PARTIES, left);
            ShowWay(open, "Bataari scouts");
            if (left)
                return;

            StartStage(STAGE_WAVES);
        }

        void SendScouts(uint32 post)
        {
            _isPostTaken[post] = true;
            uint32 const outrunners = post == POST_STEPPES ? 2 : 1;
            std::vector<uint32> scouts(outrunners, NPC_BATAARI_OUTRUNNER);
            scouts.push_back(NPC_BATAARI_YAUNGOL);
            scouts.push_back(NPC_BATAARI_YAUNGOL);
            if (post != POST_LANDING)
                scouts.push_back(NPC_BATAARI_FLAMECALLER);

            for (uint32 const entry : scouts)
                if (Creature* scout = SummonFoe(entry, PostPlaces[post].Where))
                    _scouts[post].push_back(scout->GetGUID());
        }

        // MoP: a player sets up the defences with a click.
        void SendGuards(uint32 post)
        {
            for (uint32 i = 0; i < 2; ++i)
                SummonFoe(NPC_BINAN_WARRIOR, PostPlaces[post].Where);
        }

        void SendBoat()
        {
            TempSummon* boat = instance->SummonCreature(NPC_YAUNGOL_BOAT, BoatWay[0]);
            if (!boat)
                return;

            boat->setActive(true);
            boat->SetReactState(REACT_PASSIVE);
            boat->SetDisableGravity(true);
            boat->DespawnOrUnsummon(60s);

            Movement::PointsArray way;
            for (Position const& point : BoatWay)
                way.emplace_back(point.GetPositionX(), point.GetPositionY(), point.GetPositionZ());

            Movement::MoveSplineInit init(boat);
            init.MovebyPath(way);
            init.SetVelocity(BoatSpeed);
            init.Launch();
        }

        // ---------------------------------------------------------------------------------- stage 3

        void UpdateWaves()
        {
            uint32 const beaten = GetPersistentData(PERSISTENT_WAVES);
            ShowWorldState(WORLD_STATE_PARTIES, 0);
            SetCheckpoint(BesideNian);
            if (beaten)
                GiveBrew();

            if (beaten >= WaveCount)
            {
                ShowWorldState(WORLD_STATE_WAVE, 0);
                ShowWorldState(WORLD_STATE_RAIDERS, 0);
                    StartStage(STAGE_QOBI);
                return;
            }

            ShowWorldState(WORLD_STATE_WAVE, beaten + 1);
            ShowWay({ PostPlaces[Waves[beaten].From].Where }, "The next wave");
            if (!_isWaveOn)
            {
                if (!IsCountdownRunning())
                    StartCountdown(WORLD_STATE_WAVE_IN, beaten ? NextWaveWait : FirstWaveWait, [this] { SendWave(); });
                return;
            }

            ShowWorldState(WORLD_STATE_RAIDERS, uint32(_raiders.size()) + _groupsToCome);
            if (!_raiders.empty() || _groupsToCome)
            {
                DriveRaiders();
                return;
            }

            _isWaveOn = false;
            StorePersistentData(PERSISTENT_WAVES, beaten + 1);
            if (!beaten)
                Say(DATA_BOOF, SAY_BOOF_KICKER_READY, 1s);
        }

        void SendWave()
        {
            _isWaveOn = true;
            _waveTime = 0;
            _groupsToCome = 4;
            Announce(GetWave().Announcement);
            _events.ScheduleEvent(EVENT_OUTRUNNERS, 0ms);
            _events.ScheduleEvent(EVENT_YAUNGOL, 8s);
            _events.ScheduleEvent(EVENT_FLAMECALLERS, 14s);
            _events.ScheduleEvent(EVENT_WAR_YETI, 26s);
        }

        Wave const& GetWave() const
        {
            return Waves[std::min(GetPersistentData(PERSISTENT_WAVES), WaveCount - 1)];
        }

        void SendRaiders(uint32 entry, uint32 count)
        {
            if (_groupsToCome)
                --_groupsToCome;

            for (uint32 i = 0; i < count; ++i)
                if (Creature* raider = SummonFoe(entry, PostPlaces[GetWave().From].From, &VillageCenter))
                    _raiders.push_back(raider->GetGUID());
        }

        // Everybody is dead or gone: the wave comes once more.
        void GiveUpWave()
        {
            if (GetStage() != STAGE_WAVES || !_isWaveOn)
                return;

            for (ObjectGuid const& guid : _raiders)
                if (Creature* raider = instance->GetCreature(guid))
                    raider->DespawnOrUnsummon();

            _raiders.clear();
            _groupsToCome = 0;
            _isWaveOn = false;
            _events.Reset();
            ShowWorldState(WORLD_STATE_RAIDERS, 0);
        }

        // Nobody gets up while a boss is in a fight, and he may have found a warrior of the village.
        void SendBossesHome()
        {
            for (uint32 const dataType : { DATA_DEN_MOTHER, DATA_LAKE_LORD, DATA_WARBRINGER })
                if (Creature* boss = GetCreature(dataType))
                    if (boss->IsAlive() && boss->IsInCombat() && !boss->IsInEvadeMode())
                        boss->AI()->EnterEvadeMode(CreatureAI::EVADE_REASON_NO_HOSTILES);
        }

        // Whoever has arrived looks for a player, and whoever is lost is brought to one.
        void DriveRaiders()
        {
            bool const areLost = _waveTime > LostAfter;
            if (areLost)
                _waveTime = LostAfter - LostAgain;

            for (ObjectGuid const& guid : _raiders)
            {
                Creature* raider = instance->GetCreature(guid);
                if (!raider)
                    continue;

                if (raider->IsInEvadeMode())
                {
                    if (areLost)
                        raider->DespawnOrUnsummon();    // he does not find home either
                    continue;
                }

                Player* player = GetNearestPlayer(raider);
                if (!player)
                    continue;

                bool const isAtWork = raider->GetVictim() && raider->GetVictim()->IsPlayer()
                    && raider->IsWithinDistInMap(player, 40.0f);
                if (areLost && !isAtWork)
                    MoveAtOnce(raider, player->GetPosition());
                else if (raider->IsInCombat() || raider->GetExactDist2d(&VillageCenter) > 8.0f)
                    continue;

                if (!isAtWork)
                    SetOn(raider, player);
            }
        }

        void GiveBrew()
        {
            instance->DoForAllPlayers([](Player* player)
            {
                if (!player->IsAlive() || player->IsGameMaster())
                    return;

                Aura const* aura = player->GetAura(SPELL_KUN_LAI_KICKER);
                if (!aura || aura->GetDuration() < 20 * IN_MILLISECONDS)
                    player->CastSpell(player, SPELL_KUN_LAI_KICKER, true);
            });
        }

        // ---------------------------------------------------------------------------------- stage 4

        void UpdateQobi()
        {
            SetCheckpoint(BesideNian);
            GiveBrew();
            if (IsCountdownRunning())
                return;

            Creature* qobi = GetCreature(DATA_WARBRINGER);
            if (!qobi || !qobi->IsAlive())
            {
                Say(DATA_HSIEH, SAY_HSIEH_WARBRINGER, 1s);
                StartCountdown(WORLD_STATE_QOBI_IN, QobiWait, [this]
                {
                    _qobiTime = 0;
                    SummonFoe(NPC_WARBRINGER_QOBI, QobiFrom, &QobiArena);
                });
                return;
            }

            ShowWay({ QobiArena }, "Warbringer Qobi");
            if (qobi->IsInCombat() || qobi->IsInEvadeMode())
            {
                _qobiTime = 0;
                return;
            }

            _qobiTime += StepInterval;
            if (_qobiTime < LongestMarch)
                return;

            // He hangs somewhere, or nobody comes to him.
            _qobiTime = LongestMarch - LostAgain;
            if (qobi->IsImmuneToPC())
            {
                MoveAtOnce(qobi, QobiArena);
                qobi->AI()->MovementInform(POINT_MOTION_TYPE, 0);
            }

            if (Player* player = GetNearestPlayer(qobi))
                SetOn(qobi, player);
        }

        void Celebrate()
        {
            Say(DATA_BOOF, SAY_BOOF_SAVED, 4s);
            FinishScenario();
            SetFires(0);
            SetVillagersHidden(false);
            for (ObjectGuid const& guid : _villagers)
                if (Creature* villager = instance->GetCreature(guid))
                    if (villager->GetEntry() != NPC_BINAN_VILLAGER)
                        villager->SetEmoteState(EMOTE_STATE_DANCE);

            if (_launchers.empty())
                return;

            scheduler.Schedule(3s, [this](TaskContext context)
            {
                if (Creature* launcher = instance->GetCreature(_launchers[urand(0, uint32(_launchers.size()) - 1)]))
                    launcher->CastSpell(launcher, Fireworks[urand(0, uint32(std::size(Fireworks)) - 1)], true);
                if (context.GetRepeatCounter() < 90)
                    context.Repeat(700ms, 1500ms);
            });
        }

        // ---------------------------------------------------------------------------------- the village

        // After a restart of the server he starts at his first place again.
        void KeepBoofOnBarrel()
        {
            Creature* boof = GetCreature(DATA_BOOF);
            if (!boof || _isBoofOnBarrel)
                return;

            _isBoofOnBarrel = true;
            boof->SetHomePosition(BoofOnBarrel);
            MoveAtOnce(boof, BoofOnBarrel);
        }

        void UpdateVillage()
        {
            uint32 const stage = GetStage();
            if (stage == STAGE_WAVES || stage == STAGE_QOBI)
            {
                SetVillagersHidden(true);
                uint32 const third = uint32(_roofFires.size()) / WaveCount;
                SetFires(third * std::min(GetPersistentData(PERSISTENT_WAVES) + (_isWaveOn ? 1 : 0), WaveCount));
            }
        }

        // The first ones of the list burn, the others do not.
        void SetFires(uint32 count)
        {
            for (uint32 i = 0; i < _roofFires.size(); ++i)
            {
                Creature* fire = instance->GetCreature(_roofFires[i]);
                if (!fire || fire->HasAura(SPELL_ROOF_FIRE) == (i < count))
                    continue;

                if (i < count)
                    fire->CastSpell(fire, SPELL_ROOF_FIRE, true);
                else
                    fire->RemoveAurasDueToSpell(SPELL_ROOF_FIRE);
            }
        }

        void SetVillagersHidden(bool isHidden)
        {
            for (ObjectGuid const& guid : _villagers)
                if (Creature* villager = instance->GetCreature(guid))
                    if (villager->IsVisible() == isHidden)
                        villager->SetVisible(!isHidden);
        }

        void ExecuteEvent(uint32 eventId)
        {
            switch (eventId)
            {
                case EVENT_VILLAGERS_LEAVE:
                    SetVillagersHidden(true);
                    break;
                case EVENT_BOAT_SETS_OUT:
                    SendBoat();
                    _events.ScheduleEvent(EVENT_BOAT_LANDS, BoatTime);
                    break;
                case EVENT_BOAT_LANDS:
                    Announce("Bataari have landed in the middle of the village!");
                    SendScouts(POST_LANDING);
                    break;
                case EVENT_OUTRUNNERS:
                    SendRaiders(NPC_BATAARI_OUTRUNNER, 2);
                    break;
                case EVENT_YAUNGOL:
                    SendRaiders(NPC_BATAARI_YAUNGOL, GetWave().Yaungol);
                    break;
                case EVENT_FLAMECALLERS:
                    SendRaiders(NPC_BATAARI_FLAMECALLER, GetWave().Flamecallers);
                    break;
                case EVENT_WAR_YETI:
                    Announce(GetWave().YetiAnnouncement);
                    SendRaiders(NPC_BATAARI_WAR_YETI, 1);
                    break;
                default:
                    break;
            }
        }

        EventMap _events;
        uint32 _stepTimer = StepInterval;

        // Stage 1
        GuidVector _virmen;
        GuidVector _spirits;
        ObjectGuid _cheng;
        uint32 _chengTime = 0;                  // seconds on his way
        bool _boofGreeted = false;
        bool _isBoofOnBarrel = false;
        bool _kieuCalled = false;
        bool _kieuThanked = false;
        bool _denMotherComes = false;
        bool _tartCalled = false;
        bool _liTeCalled = false;
        bool _chengSent = false;
        bool _isBuzakiAwake = false;

        // Stage 2
        bool _scoutsSent = false;
        std::array<bool, POST_COUNT> _isPostTaken = { };
        std::array<GuidVector, POST_COUNT> _scouts;

        // Stage 3 and 4
        GuidVector _raiders;
        uint32 _groupsToCome = 0;
        uint32 _waveTime = 0;
        bool _isWaveOn = false;
        uint32 _qobiTime = 0;                   // without a fight

        // The village
        GuidVector _villagers;
        GuidVector _roofFires;
        GuidVector _launchers;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_brewmoon_festival_InstanceMapScript(map);
    }
};

void AddSC_instance_brewmoon_festival()
{
    new instance_brewmoon_festival();

    // Brewmaster Boof, Binan Village in Kun-Lai. Inside he has another entry.
    DCPandaria::AddScenarioGuide({ 63367, MapBrewmoonFestival, 230,
        "Take us to the festival. (Scenario \"Brewmoon Festival\", 1 to 3 players)",
        { 1736.45f, 302.59f, 475.886f, 1.137f }, WorldLocation(870, 1735.5f, 298.5f, 475.7f, 5.0f) });
}
