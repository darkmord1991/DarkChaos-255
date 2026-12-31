/*
 * Antorus, the Burning Throne - The Defense of Eonar
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/AntorusTheBurningThrone/boss_eonar.cpp at 9fa16d1ff).
 * LegionCore is GPL-2.0-or-later.
 *
 *   boss_antorus_eonar                 creature 122500
 *   npc_antorus_invader                creature 123191, 123451, 123452, 123726, 123760, 124207, 124227
 *   npc_antorus_jump_pad               creature 124962
 *   spell_antorus_look                 spell 248329
 *
 * The raid protects the Essence of Eonar. Waves of demons land on three paths and in the air and walk to her; whoever
 * reaches her drains her life. Every dead demon gives her energy. At 100 she strikes the ship above (the Paraxis) and
 * all demons with her Life Force. The fourth strike destroys the ship.
 *
 * DC deltas vs LegionCore:
 *   * The jump pads throw a player to the end of the jump. There are no gliders and no gusts of wind.
 *   * All paths end beside her on one floor. A raid that is mostly bots waits there: the destructors come up to her
 *     instead of shelling her from the landing, and each demon drains a fifth of what it takes from a raid of players.
 *   * A line on the screen says where the next wave lands (Legion marks it on the map).
 *   * Whoever falls is brought back (instance script) and does not die.
 *   * After the eighth wave the last one comes again and again, until the raid has won or lost.
 *   * A raid of bots alone starts the fight by itself: nobody would speak to her.
 *   * The Mythic form (Final Doom, the way into the Paraxis, Purge) is not ported.
 */

#include "ScriptedGossip.h"
#include "antorus_dc.h"
#include "MoveSpline.h"

using namespace Antorus;
using namespace DCAntorus;

namespace
{
enum EonarSpells
{
    SPELL_LIFE_FORCE            = 250048,
    SPELL_LIFE_FORCE_RAY        = 250043,       // look
    SPELL_LIFE_FORCE_DAMAGE     = 254269,
    SPELL_PARAXIS_EXPLOSION     = 250361,       // look
    SPELL_PARAXIS_ARTILLERY     = 246315,
    SPELL_RAIN_OF_FEL_MARK      = 248332,
    SPELL_RAIN_OF_FEL           = 248329,
    SPELL_SPEAR_OF_DOOM         = 248789,       // look
    SPELL_FEL_WAKE              = 248365,       // look
    SPELL_FEL_WAKE_DAMAGE       = 248795,
    SPELL_JUMP_PAD              = 248222,       // look
    SPELL_SWIFT_FEET            = 246330,

    SPELL_SHIP_SMALL            = 246896,
    SPELL_SHIP_BIG              = 246888,
    SPELL_DEMONIC_PORTAL        = 247189,

    // The demons
    SPELL_LANDING               = 246951,
    SPELL_LANDING_FLYER         = 246959,       // look
    SPELL_CLOAK_FIELD           = 246753,       // look
    SPELL_CLOAK                 = 246748,       // look
    SPELL_HIGH_ALERT            = 254769,       // look
    SPELL_ARTILLERY_STRIKE      = 246305,
    SPELL_FEL_SHIELDING         = 250555,
    SPELL_PURIFICATION          = 250073,       // look
    SPELL_FEL_SWIPE_RIGHT       = 250701,
    SPELL_FEL_SWIPE_LEFT        = 250703
};

enum EonarTexts
{
    SAY_PULL                    = 0,
    SAY_LIFE_FORCE              = 2,            // four of them
    SAY_WIPE                    = 6
};

enum EonarEvents
{
    EVENT_SECOND                = 1,
    EVENT_WAVE,
    EVENT_FLYERS,
    EVENT_ARTILLERY,
    EVENT_RAIN_OF_FEL,
    EVENT_SPEAR_OF_DOOM,

    // The demons
    EVENT_FEL_SWIPE             = 1,
    EVENT_SHOT
};

enum EonarData
{
    // To a demon: its path
    TYPE_LANE                   = 1,
    // To the Essence: a demon drains her, in hundredths of a percent
    TYPE_DRAIN                  = 2
};

enum Lanes : uint8
{
    LANE_MIDDLE                 = 0,
    LANE_LOWER                  = 1,
    LANE_UPPER                  = 2,
    LANE_AIR                    = 3
};

float const ArenaRadius         = 330.0f;
int32 const LifeForcePct        = 26;           // of the Paraxis: it needs four
int32 const LifeForceDemonPct   = 45;           // of a demon's health
uint32 const FullLife           = 10000;
uint8 const LastWave            = 8;

Position const ArenaCenter      = { -3965.00f, -10780.00f, 700.00f, 0.0f };
Position const ParaxisPlace     = { -4112.00f, -10700.00f, 742.00f, 0.0f };
Position const ParaxisBlast     = { -4207.28f, -10700.00f, 642.89f, 1.45f };
Position const RayGoals[4] =
{
    { -4111.94f, -10677.20f, 736.00f }, { -4105.15f, -10689.87f, 729.02f }, { -4105.33f, -10728.01f, 736.00f },
    { -4132.49f, -10723.22f, 749.58f }
};

Position const LandingPlaces[4] =
{
    { -3993.10f, -10939.00f, 721.80f, 0.8f }, { -3880.10f, -10927.40f, 685.90f, 2.4f },
    { -3927.60f, -10668.00f, 751.60f, 4.0f }, { -4003.00f, -10650.10f, 760.00f, 4.6f }
};

Position const SmallShips[3] =
{
    { -3982.94f, -10864.40f, 755.08f, 0.09f }, { -3906.69f, -10938.60f, 755.08f, 0.04f },
    { -3908.35f, -10699.50f, 783.14f, 0.06f }
};

Position const BigShips[3] =
{
    { -3995.78f, -10879.90f, 755.08f, 0.09f }, { -3875.13f, -10908.00f, 755.08f, 0.04f },
    { -3961.00f, -10653.30f, 785.81f, 0.06f }
};

Position const DestructorPosts[3] =
{
    { -3995.67f, -10905.17f, 721.60f, 1.12f }, { -3896.17f, -10900.24f, 685.96f, 1.88f },
    { -3948.66f, -10689.98f, 751.36f, 3.74f }
};

char const* const LaneNames[4] =
{
    "The Legion lands on the middle path.", "The Legion lands on the lower path.",
    "The Legion lands on the upper path.", "Volant Kerapterons come from the air."
};

std::vector<Position> const Paths[4] =
{
    {
        { -3976.34f, -10919.7f, 721.603f }, { -3967.83f, -10910.2f, 721.926f }, { -3955.69f, -10895.7f, 712.528f },
        { -3946.00f, -10884.8f, 706.560f }, { -3933.46f, -10870.5f, 706.563f }, { -3916.38f, -10851.3f, 706.563f },
        { -3909.82f, -10843.0f, 706.563f }, { -3917.03f, -10829.8f, 706.563f }, { -3917.16f, -10816.4f, 706.563f },
        { -3911.59f, -10804.1f, 706.563f }, { -3922.52f, -10794.7f, 706.564f }, { -3939.76f, -10779.2f, 701.680f },
        { -3966.16f, -10756.8f, 696.664f }
    },
    {
        { -3890.64f, -10919.1f, 685.968f }, { -3901.80f, -10909.7f, 686.260f }, { -3918.98f, -10915.6f, 686.189f },
        { -3936.66f, -10909.9f, 684.750f }, { -3948.66f, -10899.2f, 686.256f }, { -3963.21f, -10886.2f, 686.259f },
        { -3949.42f, -10867.9f, 684.840f }, { -3943.31f, -10847.4f, 684.748f }, { -3958.13f, -10828.7f, 684.748f },
        { -3974.28f, -10823.1f, 684.748f }, { -3989.12f, -10830.2f, 684.748f }, { -3997.27f, -10839.3f, 685.958f },
        { -4010.79f, -10837.1f, 685.958f }, { -4029.49f, -10828.0f, 684.749f }, { -4040.69f, -10814.2f, 684.749f },
        { -4039.73f, -10801.0f, 684.749f }, { -4026.40f, -10782.3f, 690.882f }, { -4011.83f, -10766.2f, 696.664f },
        { -4005.58f, -10758.9f, 696.663f }
    },
    {
        { -3948.40f, -10692.9f, 751.362f }, { -3949.88f, -10717.9f, 751.362f }, { -3932.74f, -10734.2f, 745.104f },
        { -3915.70f, -10748.1f, 738.596f }, { -3893.51f, -10748.3f, 738.595f }, { -3877.45f, -10731.2f, 732.626f },
        { -3861.99f, -10712.6f, 725.831f }, { -3860.43f, -10697.5f, 725.831f }, { -3867.29f, -10686.5f, 726.005f },
        { -3877.11f, -10677.6f, 721.095f }, { -3893.91f, -10663.3f, 713.101f }, { -3911.43f, -10658.2f, 713.064f },
        { -3929.73f, -10670.9f, 713.064f }, { -3937.64f, -10680.1f, 713.064f }, { -3948.20f, -10692.2f, 706.090f },
        { -3962.05f, -10708.0f, 696.664f }, { -3970.79f, -10717.7f, 696.664f }
    },
    {
        { -4010.63f, -10679.4f, 753.042f }, { -4018.21f, -10708.7f, 746.000f }, { -4042.19f, -10778.1f, 742.000f },
        { -4024.56f, -10849.7f, 734.000f }, { -3962.12f, -10880.2f, 724.000f }, { -3907.36f, -10873.2f, 718.000f },
        { -3871.70f, -10843.8f, 711.000f }, { -3866.97f, -10815.5f, 710.000f }, { -3887.35f, -10796.2f, 708.000f },
        { -3959.23f, -10797.8f, 710.000f }, { -4011.49f, -10754.0f, 707.000f }, { -4006.82f, -10720.5f, 704.000f },
        { -3980.06f, -10711.6f, 702.000f }, { -3961.00f, -10725.7f, 700.000f }, { -3959.04f, -10741.7f, 698.000f }
    }
};

struct JumpPad
{
    Position from;
    Position to;
};

JumpPad const JumpPads[8] =
{
    { { -3949.94f, -10726.6f, 698.53f, 0.30f }, { -3864.28f, -10700.9f, 725.91f } },
    { { -3902.17f, -10763.4f, 740.50f, 4.78f }, { -3899.03f, -10798.6f, 706.64f } },
    { { -3893.94f, -10782.5f, 708.43f, 1.63f }, { -3891.10f, -10753.8f, 745.75f } },
    { { -3985.33f, -10778.0f, 698.52f, 4.76f }, { -3980.48f, -10820.6f, 684.83f } },
    { { -3930.96f, -10824.8f, 708.43f, 3.20f }, { -3956.93f, -10829.2f, 684.83f } },
    { { -3974.74f, -10810.3f, 686.57f, 1.62f }, { -3978.94f, -10769.4f, 700.83f } },
    { { -3896.99f, -10861.5f, 708.43f, 4.56f }, { -3907.98f, -10891.9f, 686.33f } },
    { { -3898.79f, -10886.8f, 687.78f, 1.45f }, { -3885.33f, -10853.1f, 710.86f } }
};

// Who lands in a wave: count creatures from the start on, two at a time.
struct WaveGroup
{
    uint8 wave;
    Lanes lane;
    uint32 entry;
    uint8 count;
    Seconds start;
    Seconds every;
    bool isHeroic;
};

WaveGroup const WaveGroups[] =
{
    { 1, LANE_MIDDLE, NPC_EONAR_FELGUARD,         6,  1s, 1s, false },
    { 1, LANE_MIDDLE, NPC_FEL_INFUSED_DESTRUCTOR, 1,  3s, 0s, false },
    { 2, LANE_LOWER,  NPC_FEL_HOUND,             12, 20s, 2s, false },
    { 2, LANE_LOWER,  NPC_FEL_INFUSED_DESTRUCTOR, 1, 28s, 0s, false },
    { 3, LANE_UPPER,  NPC_FEL_LORD,               1, 10s, 0s, false },
    { 3, LANE_UPPER,  NPC_FEL_LORD,               1, 15s, 0s, false },
    { 3, LANE_UPPER,  NPC_FEL_CHARGED_OBFUSCATOR, 1, 20s, 0s, false },
    { 3, LANE_UPPER,  NPC_FEL_INFUSED_DESTRUCTOR, 1, 25s, 0s, false },
    { 4, LANE_MIDDLE, NPC_EONAR_FELGUARD,         6, 20s, 1s, false },
    { 4, LANE_MIDDLE, NPC_FEL_POWERED_PURIFIER,   1, 23s, 0s, true  },
    { 5, LANE_UPPER,  NPC_EONAR_FELGUARD,         6, 25s, 1s, false },
    { 5, LANE_LOWER,  NPC_FEL_INFUSED_DESTRUCTOR, 1, 20s, 0s, false },
    { 5, LANE_LOWER,  NPC_FEL_POWERED_PURIFIER,   1, 20s, 0s, true  },
    { 5, LANE_LOWER,  NPC_EONAR_FELGUARD,         5, 25s, 1s, false },
    { 6, LANE_MIDDLE, NPC_FEL_POWERED_PURIFIER,   1, 20s, 0s, true  },
    { 6, LANE_MIDDLE, NPC_FEL_LORD,               1, 25s, 0s, false },
    { 6, LANE_MIDDLE, NPC_FEL_HOUND,              6, 27s, 2s, false },
    { 6, LANE_MIDDLE, NPC_FEL_CHARGED_OBFUSCATOR, 1, 30s, 0s, false },
    { 6, LANE_MIDDLE, NPC_FEL_LORD,               1, 35s, 0s, false },
    { 7, LANE_MIDDLE, NPC_FEL_LORD,               1, 20s, 0s, false },
    { 7, LANE_LOWER,  NPC_FEL_LORD,               1, 20s, 0s, false },
    { 7, LANE_UPPER,  NPC_FEL_LORD,               1, 20s, 0s, false },
    { 7, LANE_MIDDLE, NPC_FEL_INFUSED_DESTRUCTOR, 1, 25s, 0s, false },
    { 7, LANE_LOWER,  NPC_FEL_CHARGED_OBFUSCATOR, 1, 25s, 0s, false },
    { 7, LANE_UPPER,  NPC_FEL_INFUSED_DESTRUCTOR, 1, 25s, 0s, false }
};

// From the start of a wave to the next one, and how long its ships are there. The eighth is the seventh once more.
struct WaveTime
{
    Seconds next;
    Seconds ships;
};

WaveTime const WaveTimes[7] =
{
    { 5s, 18s }, { 44s, 33s }, { 35s, 27s }, { 71s, 28s }, { 30s, 32s }, { 100s, 42s }, { 100s, 48s }
};

uint32 EnergyOf(uint32 entry, bool isHeroic)
{
    switch (entry)
    {
        case NPC_EONAR_FELGUARD:
            return 4;
        case NPC_FEL_HOUND:
            return isHeroic ? 5 : 7;
        case NPC_VOLANT_KERAPTERON:
            return isHeroic ? 7 : 8;
        case NPC_FEL_LORD:
            return 9;
        case NPC_FEL_INFUSED_DESTRUCTOR:
        case NPC_FEL_CHARGED_OBFUSCATOR:
        case NPC_FEL_POWERED_PURIFIER:
            return 10;
        default:
            return 0;
    }
}
}

// 122500 - Essence of Eonar. She is no enemy: the fight runs in the frame of a council without members.
struct boss_antorus_eonar : public AntorusCouncilAI
{
    boss_antorus_eonar(Creature* creature) :
        AntorusCouncilAI(creature, DATA_EONAR, ArenaCenter, ArenaRadius, {}) { }

    void InitializeAI() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetRegeneratingHealth(false);
        AntorusBossAI::InitializeAI();
    }

    void Reset() override
    {
        AntorusCouncilAI::Reset();
        _life = FullLife;
        _drained = 0;
        _energy = 0;
        _wave = 0;
        _flight = 0;
        _strikes = 0;
        _waitForBots = 0;
        ShowLife();
        SetEnergy(me, 0);
        PlacePads();
        me->SetNpcFlag(UNIT_NPC_FLAG_GOSSIP);
    }

    void sGossipHello(Player* player) override
    {
        if (instance->GetBossState(DATA_EONAR) == DONE)
            AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Bring me back to the Exhaust.", GOSSIP_SENDER_MAIN, 1);
        else if (!IsRunning())
            AddGossipItemFor(player, GOSSIP_ICON_CHAT, "We are ready to defend you, Life-Binder.",
                GOSSIP_SENDER_MAIN, 1);

        SendGossipMenuFor(player, player->GetGossipTextId(me), me->GetGUID());
    }

    void sGossipSelect(Player* player, uint32 /*sender*/, uint32 /*action*/) override
    {
        CloseGossipMenuFor(player);
        if (instance->GetBossState(DATA_EONAR) == DONE)
            BringTo(player, HasabelPos);
        else
            DoAction(ACTION_START);
    }

    // Nobody but the demons' draining takes her life, and nobody gives it back.
    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/) override
    {
        damage = 0;
    }

    void SetData(uint32 type, uint32 value) override
    {
        if (type == TYPE_DRAIN && IsRunning())
            _drained += value;
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        uint32 const energy = EnergyOf(summon->GetEntry(), IsHeroic());
        if (!energy || !IsRunning() || _isStriking)
            return;

        _energy = std::min<uint32>(_energy + energy, 100);
        SetEnergy(me, _energy);
        if (_energy >= 100)
            LifeForce();
    }

    void UpdateAI(uint32 diff) override
    {
        AntorusCouncilAI::UpdateAI(diff);
        if (IsRunning() || instance->GetBossState(DATA_EONAR) == DONE)
            return;

        // Bots alone: they begin once most of them have gathered around her.
        _waitForBots += diff;
        if (_waitForBots < 20 * IN_MILLISECONDS)
            return;

        _waitForBots = 0;
        if (IsRaidOfBots(me->GetMap())
            && GetFighters(me->GetMap(), me->GetPosition(), 50.0f).size() * 4 > RaidSize(me->GetMap()) * 3)
            DoAction(ACTION_START);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_SECOND:
                events.Repeat(1s);
                EverySecond();
                break;
            case EVENT_WAVE:
            {
                _wave = std::min<uint8>(_wave + 1, LastWave);
                uint8 const kind = std::min<uint8>(_wave, uint8(std::size(WaveTimes)));
                SendWave(kind);
                events.Repeat(WaveTimes[kind - 1].next);
                break;
            }
            case EVENT_FLYERS:
                SendFlyers();
                break;
            case EVENT_ARTILLERY:
                events.Repeat(2s);
                Artillery();
                break;
            case EVENT_RAIN_OF_FEL:
                RainOfFel();
                events.Repeat(20s, 45s);
                break;
            case EVENT_SPEAR_OF_DOOM:
                SpearOfDoom();
                events.Repeat(1min);
                break;
            default:
                break;
        }
    }

protected:
    void HasBegun() override
    {
        me->RemoveNpcFlag(UNIT_NPC_FLAG_GOSSIP);
        _isStriking = false;
        _isEasy = IsMostlyBots(me->GetMap());
        DCPandaria::SayIfText(me, SAY_PULL);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);

        if (Creature* paraxis = me->SummonCreature(NPC_THE_PARAXIS, ParaxisPlace))
        {
            MakeProp(paraxis);
            paraxis->SetDisableGravity(true);
            paraxis->SetRegeneratingHealth(false);
            paraxis->SetUnitFlag(UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
            _paraxis = paraxis->GetGUID();
            instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, paraxis);
        }

        events.ScheduleEvent(EVENT_SECOND, 1s);
        events.ScheduleEvent(EVENT_WAVE, 10s);
        events.ScheduleEvent(EVENT_ARTILLERY, 12s);
        events.ScheduleEvent(EVENT_RAIN_OF_FEL, 15s);
        events.ScheduleEvent(EVENT_FLYERS, 146s);
        if (IsHeroic())
            events.ScheduleEvent(EVENT_SPEAR_OF_DOOM, 35s);
    }

    void HasWon() override
    {
        _life = FullLife;
        ShowLife();
        SetEnergy(me, 0);
        me->SetNpcFlag(UNIT_NPC_FLAG_GOSSIP);
        PlacePads();
        if (Creature* blast = PlaceMark(me, ParaxisBlast, 15s, 0))
            blast->CastSpell(blast, SPELL_PARAXIS_EXPLOSION, true);
        CreditEncounter(me, NPC_ESSENCE_OF_EONAR);
        ReportKill(me);
    }

    void CleanUp() override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        if (Creature* paraxis = Paraxis())
            instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, paraxis);
        RemoveAuraFromPlayers(me, SPELL_FEL_WAKE_DAMAGE);
    }

private:
    Creature* Paraxis() const { return me->GetMap()->GetCreature(_paraxis); }

    void ShowLife()
    {
        me->SetHealth(std::max<uint32>(uint32(CalculatePct(double(me->GetMaxHealth()), _life / 100.0)), 1));
    }

    void PlacePads()
    {
        for (JumpPad const& pad : JumpPads)
            me->SummonCreature(NPC_JUMP_PAD, pad.from);
    }

    void EverySecond()
    {
        // However many stand around her: the raid has the time to come back to her.
        uint32 const drained = std::min<uint32>(_drained, _isEasy ? 50 : 200);
        _drained = 0;
        if (drained >= _life)
        {
            DCPandaria::SayIfText(me, SAY_WIPE);
            Lose();
            return;
        }

        _life -= drained;
        ShowLife();
    }

    void Land(uint32 entry, Lanes lane, Milliseconds when)
    {
        scheduler.Schedule(when, [this, entry, lane](TaskContext /*context*/)
        {
            Position place = LandingPlaces[lane];
            place.m_positionX += frand(-3.0f, 3.0f);
            place.m_positionY += frand(-3.0f, 3.0f);
            if (Creature* demon = me->SummonCreature(entry, place, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5000))
                demon->AI()->SetData(TYPE_LANE, lane);
        });
    }

    void Announce(Lanes lane)
    {
        me->TextEmote(LaneNames[lane], nullptr, true);
    }

    void SendWave(uint8 kind)
    {
        bool lanes[3] = { };
        for (WaveGroup const& group : WaveGroups)
        {
            if (group.wave != kind || (group.isHeroic && !IsHeroic()))
                continue;

            lanes[group.lane] = true;
            for (uint8 i = 0; i < group.count; ++i)
                Land(group.entry, group.lane, group.start + group.every * (i / 2));
        }

        uint32 const shipTime = uint32(Milliseconds(WaveTimes[kind - 1].ships).count());
        for (uint8 lane = LANE_MIDDLE; lane <= LANE_UPPER; ++lane)
        {
            if (!lanes[lane])
                continue;

            Announce(Lanes(lane));
            if (Creature* ship = me->SummonCreature(NPC_LEGION_SHIP_SMALL, SmallShips[lane], TEMPSUMMON_TIMED_DESPAWN,
                shipTime))
                Park(ship, SPELL_SHIP_SMALL);
            if (Creature* ship = me->SummonCreature(NPC_LEGION_SHIP_BIG, BigShips[lane], TEMPSUMMON_TIMED_DESPAWN,
                shipTime))
                Park(ship, SPELL_SHIP_BIG);
        }
    }

    void Park(Creature* ship, uint32 look)
    {
        MakeProp(ship);
        ship->SetDisableGravity(true);
        ship->CastSpell(ship, look, true);
    }

    void SendFlyers()
    {
        ++_flight;
        Seconds const first = _flight == 1 ? 9s : (_flight == 2 ? 21s : 18s);
        uint8 const count = _flight == 1 ? 5 : 8;
        Announce(LANE_AIR);
        if (Creature* portal = me->SummonCreature(NPC_DEMONIC_PORTAL, LandingPlaces[LANE_AIR],
            TEMPSUMMON_TIMED_DESPAWN, uint32(Milliseconds(first + 9s).count())))
            Park(portal, SPELL_DEMONIC_PORTAL);
        for (uint8 i = 0; i < count; ++i)
            Land(NPC_VOLANT_KERAPTERON, LANE_AIR, first + Seconds(i));

        events.ScheduleEvent(EVENT_FLYERS, _flight == 1 ? 114s : (_flight == 2 ? 81s : 100s));
    }

    // Every two seconds a bolt on a third of the raid.
    void Artillery()
    {
        Creature* paraxis = Paraxis();
        if (!paraxis)
            return;

        std::vector<Player*> targets = Fighters();
        Acore::Containers::RandomResize(targets, (targets.size() + 2) / 3);
        for (Player* player : targets)
            if (paraxis->CastSpell(player, SpellFor(me, SPELL_PARAXIS_ARTILLERY), true) != SPELL_CAST_OK)
                StrikeWith(paraxis, player, SPELL_PARAXIS_ARTILLERY);
    }

    // Up to three marked players; five seconds later everybody within eight yards of them burns.
    void RainOfFel()
    {
        std::vector<Player*> targets = Fighters();
        Acore::Containers::RandomResize(targets, 3);
        for (Player* player : targets)
            MarkThen(player, SPELL_RAIN_OF_FEL_MARK, 5s, [this](Player* target)
            {
                Position const place = target->GetPosition();
                // The picture; the damage is the script's (spell_antorus_look).
                me->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(),
                    SpellFor(me, SPELL_RAIN_OF_FEL), true);
                for (Player* victim : GetFighters(me->GetMap(), place, 8.0f))
                    if (std::abs(victim->GetPositionZ() - place.GetPositionZ()) < 8.0f)
                        StrikeSparing(Paraxis() ? Paraxis() : me, victim, SPELL_RAIN_OF_FEL, 20);
            });
    }

    // Heroic: a beam follows one player for eight seconds and leaves burning ground behind.
    void SpearOfDoom()
    {
        std::vector<Player*> targets = Fighters();
        if (targets.empty())
            return;

        Acore::Containers::RandomShuffle(targets);
        std::stable_partition(targets.begin(), targets.end(), [](Player* player) { return !IsTank(player); });
        ObjectGuid const target = targets.front()->GetGUID();
        Position const start = PointFrom(targets.front()->GetPosition(), 9.0f, RandomAngle());
        Creature* spear = PlaceMark(me, start, 10s, SPELL_SPEAR_OF_DOOM);
        if (!spear)
            return;

        spear->SetSpeed(MOVE_RUN, 0.7f);
        ObjectGuid const guid = spear->GetGUID();
        for (uint8 i = 1; i <= 8; ++i)
            scheduler.Schedule(Seconds(i), [this, guid, target](TaskContext /*context*/)
            {
                Creature* spear = me->GetMap()->GetCreature(guid);
                if (!spear)
                    return;

                AddZone(spear->GetPosition(), 4.0f, _isEasy ? 20s : 60s, SPELL_FEL_WAKE, SPELL_FEL_WAKE_DAMAGE);
                if (Player* player = ObjectAccessor::GetPlayer(*me, target))
                    if (player->IsAlive() && player->GetExactDist(spear) < 60.0f)
                        spear->GetMotionMaster()->MovePoint(0, player->GetPosition());
            });
    }

    void LifeForce()
    {
        _isStriking = true;
        DCPandaria::SayIfText(me, SAY_LIFE_FORCE + _strikes);
        DoCastSelf(SPELL_LIFE_FORCE);
        scheduler.Schedule(3500ms, [this](TaskContext /*context*/)
        {
            _isStriking = false;
            _energy = 0;
            SetEnergy(me, 0);
            for (Position const& goal : RayGoals)
                me->CastSpell(goal.GetPositionX(), goal.GetPositionY(), goal.GetPositionZ(), SPELL_LIFE_FORCE_RAY,
                    true);

            GuidVector const all(summons.begin(), summons.end());
            for (ObjectGuid const& guid : all)
                if (EnergyOf(guid.GetEntry(), false))
                    if (Creature* demon = me->GetMap()->GetCreature(guid))
                        StrikeFor(me, demon, SPELL_LIFE_FORCE_DAMAGE,
                            demon->CountPctFromMaxHealth(LifeForceDemonPct));

            ++_strikes;
            if (Creature* paraxis = Paraxis())
                paraxis->SetHealth(std::max<int32>(paraxis->CountPctFromMaxHealth(100 - LifeForcePct * _strikes), 1));
            if (LifeForcePct * _strikes >= 100)
                Win();
        });
    }

    ObjectGuid _paraxis;
    uint32 _life = FullLife;
    uint32 _drained = 0;
    uint32 _energy = 0;
    uint32 _waitForBots = 0;
    uint8 _wave = 0;
    uint8 _flight = 0;
    uint8 _strikes = 0;
    bool _isStriking = false;
    bool _isEasy = false;
};

// The demons. All of them walk to Eonar and look at nobody; destructors and purifiers fight back.
struct npc_antorus_invader : public AntorusAddAI
{
    npc_antorus_invader(Creature* creature) : AntorusAddAI(creature) { }

    void InitializeAI() override
    {
        AntorusAddAI::InitializeAI();
        me->SetReactState(REACT_PASSIVE);
        me->SetRegeneratingHealth(false);
        MakeSteadfast(me);
        if (IsSpecial() || me->GetEntry() == NPC_VOLANT_KERAPTERON)
            for (Mechanics mechanic : { MECHANIC_ROOT, MECHANIC_SNARE, MECHANIC_STUN, MECHANIC_KNOCKOUT })
                me->ApplySpellImmune(0, IMMUNITY_MECHANIC, mechanic, true);
    }

    // The boss says where it has landed.
    void SetData(uint32 type, uint32 value) override
    {
        if (type != TYPE_LANE || value > LANE_AIR)
            return;

        _isEasy = IsMostlyBots(me->GetMap());
        if (me->GetEntry() == NPC_FEL_INFUSED_DESTRUCTOR && !_isEasy && value != LANE_AIR)
            _path = { DestructorPosts[value] };
        else
            _path = Paths[value];

        if (value == LANE_AIR)
        {
            me->SetDisableGravity(true);
            me->SetCanFly(true);
        }

        // Not all of them on one line, and beside her instead of in each other.
        float const x = frand(-2.0f, 2.0f);
        float const y = frand(-2.0f, 2.0f);
        for (Position& point : _path)
        {
            point.m_positionX += x;
            point.m_positionY += y;
        }

        DoCastSelf(value == LANE_AIR ? SPELL_LANDING_FLYER : SPELL_LANDING, true);
        switch (me->GetEntry())
        {
            case NPC_FEL_CHARGED_OBFUSCATOR:
                DoCastSelf(SPELL_CLOAK_FIELD, true);
                break;
            case NPC_FEL_POWERED_PURIFIER:
                DoCastSelf(SPELL_PURIFICATION, true);
                DoCastSelf(SPELL_FEL_SHIELDING, true);
                break;
            default:
                break;
        }
    }

    // Out of reach of everybody who fought it: on to Eonar.
    void EnterEvadeMode(EvadeReason why) override
    {
        AntorusAddAI::EnterEvadeMode(why);
        me->SetReactState(REACT_PASSIVE);
        _isFighting = false;
        events.Reset();
    }

    void JustDied(Unit* /*killer*/) override { me->SetLootRecipient(nullptr); }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/) override
    {
        if (HasAuraFor(me, SPELL_CLOAK))
            damage = CalculatePct(damage, _isEasy ? 50 : 10);

        if (_isFighting || !attacker || !attacker->GetCharmerOrOwnerPlayerOrPlayerItself())
            return;

        // The destructor only once it stands at its post.
        bool const canFight = me->GetEntry() == NPC_FEL_POWERED_PURIFIER
            || (me->GetEntry() == NPC_FEL_INFUSED_DESTRUCTOR && _hasArrived);
        if (canFight && me->IsWithinDist(attacker, 40.0f))
            Fight(attacker);
    }

    void UpdateAI(uint32 diff) override
    {
        _second += diff;
        if (_second >= IN_MILLISECONDS)
        {
            _second -= IN_MILLISECONDS;
            EverySecond();
        }

        if (_isFighting)
            AntorusAddAI::UpdateAI(diff);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_FEL_SWIPE:
                DoCastVictim(urand(0, 1) ? SPELL_FEL_SWIPE_RIGHT : SPELL_FEL_SWIPE_LEFT);
                events.Repeat(9s);
                break;
            case EVENT_SHOT:
                Shoot(4);
                events.Repeat(8s);
                break;
            default:
                break;
        }
    }

private:
    bool IsSpecial() const
    {
        return me->GetEntry() == NPC_FEL_INFUSED_DESTRUCTOR || me->GetEntry() == NPC_FEL_CHARGED_OBFUSCATOR
            || me->GetEntry() == NPC_FEL_POWERED_PURIFIER;
    }

    void Fight(Unit* attacker)
    {
        _isFighting = true;
        RemoveAuraFor(me, SPELL_FEL_SHIELDING);
        me->SetReactState(REACT_AGGRESSIVE);
        me->GetMotionMaster()->Clear();
        AttackStart(attacker);
        if (me->GetEntry() == NPC_FEL_POWERED_PURIFIER)
            events.ScheduleEvent(EVENT_FEL_SWIPE, 5s);
        else
            events.ScheduleEvent(EVENT_SHOT, 6s);
    }

    void EverySecond()
    {
        if (_path.empty() || !me->IsAlive())
            return;

        if (++_age < 3)
            return;

        // It is an enemy for everybody around, also for bots, which only see what is in combat with them.
        for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), 40.0f))
            if (!me->GetThreatMgr().IsThreatenedBy(player)
                && std::abs(player->GetPositionZ() - me->GetPositionZ()) < 20.0f)
                me->GetThreatMgr().AddThreat(player, 1.0f, nullptr, true, true);

        if (me->GetEntry() == NPC_FEL_CHARGED_OBFUSCATOR)
            HideOthers();

        if (_isFighting || me->HasUnitState(UNIT_STATE_STUNNED | UNIT_STATE_ROOT | UNIT_STATE_CONFUSED))
            return;

        if (_hasArrived)
        {
            Drain();
            return;
        }

        while (_next < _path.size() && me->GetExactDist2d(&_path[_next]) < 6.0f)
            ++_next;

        if (_next >= _path.size())
            Arrive();
        else if (me->movespline->Finalized())
            Walk();
    }

    void Walk()
    {
        me->SetWalk(false);
        Movement::PointsArray points;
        points.emplace_back(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ());
        for (std::size_t i = _next; i < _path.size(); ++i)
            points.emplace_back(_path[i].GetPositionX(), _path[i].GetPositionY(), _path[i].GetPositionZ());

        me->GetMotionMaster()->MoveSplinePath(&points);
    }

    void Arrive()
    {
        _hasArrived = true;
        if (me->GetEntry() == NPC_FEL_INFUSED_DESTRUCTOR)
            DoCastSelf(SPELL_HIGH_ALERT, true);
        if (Creature* eonar = FindCreature(instance, DATA_EONAR))
            me->SetFacingToObject(eonar);
    }

    void Drain()
    {
        if (me->GetEntry() == NPC_FEL_INFUSED_DESTRUCTOR)
        {
            if (++_shot % 4 == 0)
                Shoot(4);
            return;
        }

        if (_age % 2)
            me->HandleEmoteCommand(EMOTE_ONESHOT_ATTACK_UNARMED);
        Hurt(IsHeroic() ? 70 : 50);
    }

    // A destructor takes a fifth of a percent a second, from wherever it stands.
    void Shoot(uint32 seconds)
    {
        if (Creature* eonar = FindCreature(instance, DATA_EONAR))
            me->CastSpell(eonar, SPELL_ARTILLERY_STRIKE, true);
        Hurt((IsHeroic() ? 28 : 20) * seconds);
    }

    void Hurt(uint32 amount)
    {
        if (Creature* eonar = FindCreature(instance, DATA_EONAR))
            eonar->AI()->SetData(TYPE_DRAIN, _isEasy ? std::max<uint32>(amount / 5, 1) : amount);
    }

    // The field of an obfuscator covers the others within 20 yards, not itself.
    void HideOthers()
    {
        std::list<Creature*> others;
        me->GetCreatureListWithEntryInGrid(others, { NPC_EONAR_FELGUARD, NPC_FEL_HOUND, NPC_FEL_LORD,
            NPC_VOLANT_KERAPTERON, NPC_FEL_INFUSED_DESTRUCTOR, NPC_FEL_POWERED_PURIFIER }, 20.0f);
        for (Creature* other : others)
            if (other->IsAlive())
                HoldAura(me, other, SPELL_CLOAK, 1500ms);
    }

    std::vector<Position> _path;
    std::size_t _next = 0;
    uint32 _second = 0;
    uint32 _age = 0;
    uint32 _shot = 0;
    bool _hasArrived = false;
    bool _isFighting = false;
    bool _isEasy = false;
};

// 124962 - Jump Pad: whoever steps on it flies to the other end.
struct npc_antorus_jump_pad : public NullCreatureAI
{
    npc_antorus_jump_pad(Creature* creature) : NullCreatureAI(creature) { }

    void InitializeAI() override
    {
        MakeProp(me);
        ShowLook(me, SPELL_JUMP_PAD);
    }

    void UpdateAI(uint32 diff) override
    {
        _timer += diff;
        if (_timer < 500)
            return;

        _timer = 0;
        JumpPad const* here = nullptr;
        for (JumpPad const& pad : JumpPads)
            if (me->GetExactDist(&pad.from) < 5.0f)
                here = &pad;
        if (!here)
            return;

        for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), 2.5f))
        {
            if (IsBot(player) || std::abs(player->GetPositionZ() - me->GetPositionZ()) > 3.0f
                || !player->movespline->Finalized())
                continue;

            player->GetMotionMaster()->MoveJump(here->to, 26.0f, 18.0f);
            if (Aura* aura = player->AddAura(SPELL_SWIFT_FEET, player))
            {
                aura->SetStackAmount(3);
                aura->SetMaxDuration(8000);
                aura->SetDuration(8000);
            }
        }
    }

private:
    uint32 _timer = 0;
};

void AddSC_boss_eonar_dc()
{
    RegisterAntorusCreatureAI(boss_antorus_eonar);
    RegisterAntorusCreatureAI(npc_antorus_invader);
    RegisterAntorusCreatureAI(npc_antorus_jump_pad);
}
