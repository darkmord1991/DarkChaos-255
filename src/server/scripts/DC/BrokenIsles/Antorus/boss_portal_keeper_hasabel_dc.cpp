/*
 * Antorus, the Burning Throne - Portal Keeper Hasabel
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/AntorusTheBurningThrone/boss_hasabel.cpp at 9fa16d1ff).
 * LegionCore is GPL-2.0-or-later.
 *
 *   boss_antorus_hasabel               creature 122104
 *   npc_antorus_gateway                creature 122494, 122533, 122543, 122555, 122558, 122559
 *   npc_antorus_hasabel_guard          creature 122211, 122212, 122213
 *   npc_antorus_felsilk_web            creature 122897
 *   npc_antorus_portal_demon           creature 122783, 123223, 123702
 *   spell_antorus_reality_tear         spell 244016
 *   spell_antorus_poison_essence       spell 246316
 *   spell_antorus_look                 spell 243984, 244001, 244601, 246075, 255805
 *
 * She stands on the middle platform. At 90, 60 and 30 percent of her health a gateway opens to a side platform, where a
 * guard feeds it: until the guard is dead it burns everybody in the middle, harder and harder. Every half minute a
 * world collapses in the middle of the platform, and a barrage crosses it.
 *
 * DC deltas vs LegionCore:
 *   * The gateways are places: whoever steps into one stands on the other side at once. Nobody flies.
 *   * Bots do not go through gateways. In a raid that is mostly bots the guard comes to the middle after ten seconds.
 *   * The side platforms keep their fire (Xoroth) and acid (Rancora). The darkness of Xoroth, the fog and the shadows
 *     of Nathreza are not there.
 *   * Whoever falls off a platform is brought back (instance script).
 *   * The Mythic form (Aegis of Flames, Leech Essence, unrelenting demons) is not ported.
 */

#include "SpellAuraEffects.h"
#include "antorus_dc.h"

using namespace Antorus;
using namespace DCAntorus;

namespace
{
enum HasabelSpells
{
    SPELL_BERSERK               = 26662,        // stock
    SPELL_REALITY_TEAR          = 244016,
    SPELL_BURSTING_DARKNESS     = 244021,
    SPELL_COLLAPSING_WORLD_CAST = 243983,
    SPELL_COLLAPSING_WORLD      = 243984,
    SPELL_FELSTORM_CAST         = 244000,
    SPELL_FELSTORM_BARRAGE      = 244001,
    SPELL_TRANSPORT_CAST        = 244689,
    SPELL_TRANSPORT_PORTAL      = 244687,       // look
    SPELL_IMPLOSION             = 246075,

    // The gateways
    SPELL_ACTIVATE_XOROTH       = 257939,
    SPELL_ACTIVATE_RANCORA      = 257941,
    SPELL_ACTIVATE_NATHREZA     = 257942,
    SPELL_XOROTH_EMPOWERED      = 244318,
    SPELL_XOROTH_FLAMES         = 244320,
    SPELL_RANCORA_EMPOWERED     = 246082,
    SPELL_RANCORA_MAGIC         = 246084,
    SPELL_NATHREZA_EMPOWERED    = 246157,
    SPELL_NATHREZA_SHADOWS      = 246159,

    // The demons from the transport portal
    SPELL_FIERY_DETONATION      = 244709,       // heroic
    SPELL_ACIDIC_WEB            = 246208,
    SPELL_HOWLING_SHADOWS       = 245504,

    // The guards
    SPELL_UNSTABLE_PORTAL       = 255805,
    SPELL_FLAMES_OF_XOROTH      = 244607,
    SPELL_SUPERNOVA             = 244601,
    SPELL_FELSILK_WRAP          = 244926,
    SPELL_FELSILK_WRAP_VISUAL   = 244948,
    SPELL_FELSILK_WRAP_STUN     = 244949,
    SPELL_FELSILK_WRAP_DAMAGE   = 244952,
    SPELL_POISON_ESSENCE        = 246316,
    SPELL_DELUSIONS             = 245050,
    SPELL_CORRUPT               = 245040,

    // The side platforms
    SPELL_EVERBURNING_LOOK      = 244664,
    SPELL_EVERBURNING_FLAMES    = 244613,
    SPELL_ACID_CLOUD            = 244742,
    SPELL_CAUSTIC_SLIME         = 244849
};

enum HasabelTexts
{
    SAY_AGGRO                   = 0,
    SAY_COLLAPSING_WORLD        = 1,
    SAY_FELSTORM_BARRAGE        = 2,
    SAY_GATE_XOROTH             = 3,            // the warning is the next number
    SAY_TRANSPORT_PORTAL        = 5,
    SAY_GATE_RANCORA            = 6,
    SAY_GATE_NATHREZA           = 8,
    SAY_DEATH                   = 10,

    SAY_GUARD_AGGRO             = 0,
    SAY_GUARD_DEATH             = 1
};

enum HasabelEvents
{
    EVENT_SECOND                = 1,
    EVENT_REALITY_TEAR,
    EVENT_FELSTORM_BARRAGE,
    EVENT_TRANSPORT_PORTAL,
    EVENT_CHECK_GATES,

    // The guards and the demons
    EVENT_FLAMES                = 1,
    EVENT_SUPERNOVA,
    EVENT_FELSILK_WRAP,
    EVENT_POISON,
    EVENT_DELUSIONS,
    EVENT_CORRUPT,
    EVENT_UNSTABLE_PORTAL,
    EVENT_CHECK_GROUND,
    EVENT_DETONATION,
    EVENT_WEB,
    EVENT_HOWL
};

enum HasabelActions
{
    // To a gateway
    ACTION_EMPOWER              = ACTION_1,
    ACTION_STREAM               = ACTION_2
};

uint32 const NPC_TRANSPORT_PORTAL = 122761;

float const RaidRadius          = 150.0f;       // the middle and the side platforms
float const NexusRadius         = 42.0f;
float const PlatformRadius      = 45.0f;
float const BarrageHalfWidth    = 10.0f;

Position const NexusCenter      = { -3703.84f, -1351.38f, 624.50f, 0.0f };

struct GateInfo
{
    uint32 entry;
    uint32 backEntry;
    uint32 guard;
    Position place;
    Position backPlace;
    Position guardPlace;
    uint32 activate;
    uint8 text;
    uint32 empowered;
    uint32 stream;
    uint32 interval;            // of the empowered one, in seconds
    uint32 streamInterval;
};

GateInfo const Gates[3] =
{
    { NPC_GATEWAY_XOROTH, NPC_GATEWAY_XOROTH_BACK, NPC_VULCANAR,
        { -3732.36f, -1368.00f, 624.50f, 0.53f }, { -3764.25f, -1395.18f, 645.54f, 3.71f },
        { -3795.23f, -1417.64f, 645.33f, 0.51f }, SPELL_ACTIVATE_XOROTH, SAY_GATE_XOROTH,
        SPELL_XOROTH_EMPOWERED, SPELL_XOROTH_FLAMES, 2, 4 },
    { NPC_GATEWAY_RANCORA, NPC_GATEWAY_RANCORA_BACK, NPC_LADY_DACIDION,
        { -3704.29f, -1317.82f, 624.49f, 4.70f }, { -3704.62f, -1287.44f, 650.19f, 1.75f },
        { -3704.32f, -1251.28f, 649.89f, 4.72f }, SPELL_ACTIVATE_RANCORA, SAY_GATE_RANCORA,
        SPELL_RANCORA_EMPOWERED, SPELL_RANCORA_MAGIC, 2, 4 },
    { NPC_GATEWAY_NATHREZA, NPC_GATEWAY_NATHREZA_BACK, NPC_LORD_EILGAR,
        { -3676.23f, -1367.07f, 624.50f, 2.63f }, { -3641.39f, -1393.46f, 645.58f, 5.64f },
        { -3612.81f, -1413.21f, 645.33f, 2.46f }, SPELL_ACTIVATE_NATHREZA, SAY_GATE_NATHREZA,
        SPELL_NATHREZA_EMPOWERED, SPELL_NATHREZA_SHADOWS, 3, 3 }
};

// Pairs of places that face each other across the middle platform.
Position const FelcrushPlaces[3][2] =
{
    { { -3738.13f, -1388.33f, 624.49f, 0.88f }, { -3666.90f, -1312.99f, 624.49f, 4.09f } },
    { { -3653.38f, -1359.35f, 624.49f, 2.85f }, { -3753.77f, -1341.14f, 624.48f, 5.94f } },
    { { -3725.36f, -1307.77f, 624.49f, 5.30f }, { -3688.55f, -1396.82f, 624.49f, 2.04f } }
};

Position const FlamePlaces[] =
{
    { -3782.79f, -1435.94f, 645.18f }, { -3775.45f, -1426.95f, 645.18f }, { -3788.28f, -1421.96f, 645.22f },
    { -3806.18f, -1413.43f, 645.21f }, { -3800.01f, -1400.48f, 645.19f }, { -3813.14f, -1402.55f, 645.18f },
    { -3809.17f, -1392.95f, 645.18f }
};

Position const AcidPlaces[] =
{
    { -3734.01f, -1254.98f, 649.75f }, { -3722.53f, -1246.23f, 649.75f }, { -3688.10f, -1243.51f, 649.75f },
    { -3674.33f, -1250.97f, 649.75f }
};

std::vector<Player*> OnNexus(Map* map)
{
    std::vector<Player*> players = GetFighters(map, NexusCenter, NexusRadius);
    std::erase_if(players,
        [](Player* player) { return std::abs(player->GetPositionZ() - NexusCenter.GetPositionZ()) > 15.0f; });
    return players;
}
}

// 122104 - Portal Keeper Hasabel
struct boss_antorus_hasabel : public AntorusBossAI
{
    boss_antorus_hasabel(Creature* creature) : AntorusBossAI(creature, DATA_HASABEL, NexusCenter, RaidRadius) { }

    void Reset() override
    {
        AntorusBossAI::Reset();
        _nextGate = 0;
        _energy = 67;
        _isEmpty = false;
        _isBerserk = false;
        _lastBarrage = 0;
        SetEnergy(me, _energy);
        for (GateInfo const& gate : Gates)
        {
            me->SummonCreature(gate.entry, gate.place);
            me->SummonCreature(gate.backEntry, gate.backPlace);
            me->SummonCreature(gate.guard, gate.guardPlace);
        }
    }

    void JustEngagedWith(Unit* who) override
    {
        AntorusBossAI::JustEngagedWith(who);
        DCPandaria::SayIfText(me, SAY_AGGRO);
        events.ScheduleEvent(EVENT_SECOND, 1s);
        events.ScheduleEvent(EVENT_REALITY_TEAR, 7s);
        events.ScheduleEvent(EVENT_FELSTORM_BARRAGE, 26s);
        for (Position const& place : AcidPlaces)
            if (Creature* cloud = AddZone(place, 6.0f, 20min, SPELL_ACID_CLOUD, SPELL_CAUSTIC_SLIME))
                cloud->SetObjectScale(6.0f / 4.2f);     // the picture is 4.2 yards wide
    }

    void JustDied(Unit* killer) override
    {
        AntorusBossAI::JustDied(killer);
        DCPandaria::SayIfText(me, SAY_DEATH);
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        for (GateInfo const& gate : Gates)
            if (summon->GetEntry() == gate.guard)
                ForEachSummon(gate.entry, [](Creature* gateway) { SendAction(gateway, ACTION_STREAM); });
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType type, SpellSchoolMask school) override
    {
        AntorusBossAI::DamageTaken(attacker, damage, type, school);
        if (_nextGate < 3 && me->HealthBelowPctDamaged(90 - 30 * _nextGate, damage))
            events.RescheduleEvent(EVENT_CHECK_GATES, 1ms);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!RunFight(diff))
            return;

        // Nobody is in the middle: she waits, and the portals fall in on everybody.
        if (_isEmpty)
        {
            while (uint32 eventId = events.ExecuteEvent())
            {
                if (eventId == EVENT_SECOND)
                    ExecuteEvent(eventId);
                else
                    events.Repeat(3s);
            }
            return;
        }

        RunEvents();
        if (!me->HasUnitState(UNIT_STATE_CASTING))
            DoMeleeAttackIfReady();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_SECOND:
                events.Repeat(1s);
                EverySecond();
                break;
            case EVENT_REALITY_TEAR:
                DoCastVictim(SPELL_REALITY_TEAR);
                events.Repeat(12s);
                break;
            case EVENT_FELSTORM_BARRAGE:
                DCPandaria::SayIfText(me, SAY_FELSTORM_BARRAGE);
                DoCastSelf(SPELL_FELSTORM_CAST);
                _lastBarrage = _fightTime;
                Barrage();
                events.Repeat(32s);
                break;
            case EVENT_TRANSPORT_PORTAL:
                if (roll_chance_i(50))
                    DCPandaria::SayIfText(me, SAY_TRANSPORT_PORTAL);
                OpenTransport();
                events.Repeat(40s);
                break;
            case EVENT_CHECK_GATES:
                if (_nextGate < 3 && me->HealthBelowPct(90 - 30 * _nextGate + 1))
                    OpenGate(Gates[_nextGate++]);
                break;
            default:
                break;
        }
    }

protected:
    void CleanUp() override
    {
        for (uint32 aura : { SPELL_REALITY_TEAR, SPELL_FELSILK_WRAP_STUN, SPELL_DELUSIONS, SPELL_CORRUPT,
            SPELL_POISON_ESSENCE,
            SPELL_EVERBURNING_FLAMES, SPELL_CAUSTIC_SLIME, SPELL_NATHREZA_EMPOWERED })
            RemoveAuraFromPlayers(me, aura);

        // Whoever is on a side platform is brought back: the gateways are gone.
        for (auto const& ref : me->GetMap()->GetPlayers())
            if (Player* player = ref.GetSource())
                for (GateInfo const& gate : Gates)
                    if (player->GetExactDist2d(&gate.guardPlace) < PlatformRadius && player->GetPositionZ() > 635.0f)
                    {
                        BringTo(player, PointFrom(NexusCenter, 22.0f, -float(M_PI_2)));
                        break;
                    }
    }

private:
    void EverySecond()
    {
        RelieveTank(me, SPELL_REALITY_TEAR, 2, NexusRadius);

        bool const isEmpty = OnNexus(me->GetMap()).empty();
        if (isEmpty != _isEmpty)
        {
            _isEmpty = isEmpty;
            _emptySeconds = 0;
            if (isEmpty)
            {
                me->AttackStop();
                me->GetMotionMaster()->MovePoint(0, me->GetHomePosition());
                me->SetReactState(REACT_PASSIVE);
            }
            else
                me->SetReactState(REACT_AGGRESSIVE);
        }

        if (_isEmpty)
        {
            if (++_emptySeconds % 5 == 0)
            {
                DoCastSelf(SPELL_IMPLOSION, true);
                for (Player* player : Fighters())
                    StrikeSparing(me, player, SPELL_IMPLOSION, 30);
            }
            return;
        }

        // Somebody on a side platform holds her attention: she takes the next one.
        if (Unit* victim = me->GetVictim())
            if (victim->GetExactDist2d(&NexusCenter) > NexusRadius)
                me->GetThreatMgr().ModifyThreatByPercent(victim, -100);

        _energy = std::min<uint32>(_energy + (_fightTime / 1000 % 2 ? 3 : 4), 100);
        SetEnergy(me, _energy);
        if (_energy >= 100 && !me->HasUnitState(UNIT_STATE_CASTING) && _fightTime > _lastBarrage + 10000)
        {
            _energy = 0;
            SetEnergy(me, 0);
            CollapseWorld();
        }

        if (!_isBerserk && IsTimeUp(12 * MINUTE * IN_MILLISECONDS))
        {
            _isBerserk = true;
            DoCastSelf(SPELL_BERSERK, true);
        }
    }

    // Two seconds later a world begins to fall in where she stood, eight seconds later it bursts.
    void CollapseWorld()
    {
        DCPandaria::SayIfText(me, SAY_COLLAPSING_WORLD);
        DoCastSelf(SPELL_COLLAPSING_WORLD_CAST);
        Position const place = me->GetPosition();
        scheduler.Schedule(2s, [this, place](TaskContext /*context*/)
        {
            if (Creature* world = PlaceMark(me, place, 10s, 0))
            {
                world->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
                world->CastSpell(world, SPELL_COLLAPSING_WORLD, false);
            }
        });
        scheduler.Schedule(10s, [this, place](TaskContext /*context*/)
        {
            for (Player* player : OnNexus(me->GetMap()))
            {
                bool const isNear = player->GetExactDist2d(&place) < 28.0f;
                int32 const amount = ValueOf(me, SPELL_COLLAPSING_WORLD, EFFECT_2)
                    + (isNear ? ValueOf(me, SPELL_COLLAPSING_WORLD, EFFECT_0) : 0);
                StrikeFor(me, player, SPELL_COLLAPSING_WORLD, SpareBot(player, amount, isNear ? 35 : 20));
                if (isNear)
                    PushFrom(place, player, 8.0f, 8.0f);
            }
        });

        events.RescheduleEvent(EVENT_FELSTORM_BARRAGE, 12s);
    }

    // One beam across the platform, three on heroic. Four seconds to step out of the line.
    void Barrage()
    {
        uint8 const beams = IsHeroic() ? 3 : 1;
        uint8 const first = urand(0, 2);
        for (uint8 i = 0; i < beams; ++i)
        {
            Position const place = FelcrushPlaces[(first + i) % 3][urand(0, 1)];
            scheduler.Schedule(Milliseconds(2000 + 2000 * i), [this, place](TaskContext /*context*/)
            {
                Creature* portal = PlaceMark(me, place, 7s, 0);
                if (!portal)
                    return;

                FaceNow(portal, place.GetOrientation());
                portal->CastSpell(portal, SPELL_FELSTORM_BARRAGE, false);
            });
            scheduler.Schedule(Milliseconds(6000 + 2000 * i), [this, place](TaskContext /*context*/)
            {
                for (Player* player : OnNexus(me->GetMap()))
                    if (DistanceToRay(place, place.GetOrientation(), player->GetPosition()) <= BarrageHalfWidth)
                    {
                        StrikeSparing(me, player, SPELL_FELSTORM_BARRAGE, 30);
                        PushFrom(place, player, 10.0f, 6.0f);
                    }
            });
        }
    }

    // Demons step out of a rift for ten seconds.
    void OpenTransport()
    {
        Position const place = PointFrom(NexusCenter, frand(10.0f, 20.0f), RandomAngle());
        me->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), SPELL_TRANSPORT_CAST, true);

        std::vector<uint32> demons(RaidSize(me->GetMap()) > 14 ? 8 : 5, uint32(NPC_BLAZING_IMP));
        if (me->HealthBelowPct(30))
            demons.front() = NPC_HUNGERING_STALKER;
        else if (me->HealthBelowPct(60))
            demons.front() = NPC_FELTOUCHED_SKITTERER;
        if (me->HealthBelowPct(60))
            demons.back() = NPC_FELTOUCHED_SKITTERER;

        scheduler.Schedule(2s, [this, place](TaskContext /*context*/)
        {
            if (Creature* rift = me->SummonCreature(NPC_TRANSPORT_PORTAL, place, TEMPSUMMON_TIMED_DESPAWN, 12000))
            {
                MakeProp(rift);
                rift->CastSpell(rift, SPELL_TRANSPORT_PORTAL, true);
            }
        });
        for (std::size_t i = 0; i < demons.size(); ++i)
            scheduler.Schedule(Milliseconds(3000 + 9000 * i / demons.size()), [this, place, entry
                = demons[i]](TaskContext /*context*/)
            {
                me->SummonCreature(entry, PointFrom(place, 3.0f, RandomAngle()), TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5000);
            });
    }

    void OpenGate(GateInfo const& gate)
    {
        DCPandaria::SayIfText(me, gate.text);
        DCPandaria::SayIfText(me, gate.text + 1);
        ForEachSummon(gate.entry, [this, &gate](Creature* gateway)
        {
            me->CastSpell(gateway, gate.activate, true);
            SendAction(gateway, ACTION_EMPOWER);
        });
        ForEachSummon(gate.guard, [](Creature* guard) { SendAction(guard, ACTION_START); });

        if (gate.guard == NPC_VULCANAR)
        {
            events.ScheduleEvent(EVENT_TRANSPORT_PORTAL, 4s);
            for (Position const& place : FlamePlaces)
                AddZone(place, 3.0f, 20min, SPELL_EVERBURNING_LOOK, SPELL_EVERBURNING_FLAMES);
        }
    }

    uint8 _nextGate = 0;
    uint32 _energy = 0;
    uint32 _emptySeconds = 0;
    uint32 _lastBarrage = 0;
    bool _isEmpty = false;
    bool _isBerserk = false;
};

// 122494, 122533, 122543, 122555, 122558, 122559 - the ends of the three gateways
struct npc_antorus_gateway : public NullCreatureAI
{
    npc_antorus_gateway(Creature* creature) : NullCreatureAI(creature), instance(creature->GetInstanceScript())
    {
        for (GateInfo const& gate : Gates)
            if (gate.entry == me->GetEntry() || gate.backEntry == me->GetEntry())
                _gate = &gate;
    }

    void InitializeAI() override
    {
        MakeProp(me);
        if (_gate && me->GetEntry() == _gate->backEntry)
            ShowWay();
    }

    void DoAction(int32 action) override
    {
        if (_state == State::Closed)
            ShowWay();
        if (action == ACTION_EMPOWER)
            _state = State::Empowered;
        else if (action == ACTION_STREAM)
            _state = State::Stream;
        _seconds = 0;
    }

    void UpdateAI(uint32 diff) override
    {
        _tick += diff;
        if (_tick < 500 || !_gate || instance->GetBossState(DATA_HASABEL) != IN_PROGRESS)
            return;

        _tick = 0;
        bool const isBack = me->GetEntry() == _gate->backEntry;
        if (isBack || _state != State::Closed)
            Transport(isBack);

        _isSecond = !_isSecond;
        if (isBack || !_isSecond || _state == State::Closed)
            return;

        ++_seconds;
        bool const isEmpowered = _state == State::Empowered;
        if (_seconds % (isEmpowered ? _gate->interval : _gate->streamInterval))
            return;

        TempSummon* self = me->ToTempSummon();
        Creature* hasabel = self ? self->GetSummonerCreatureBase() : nullptr;
        if (!hasabel || !hasabel->IsAlive())
            return;

        // Two percent more every three seconds, three on heroic. Bots heal less than players: after the guard's death
        // they take half.
        uint32 const spellId = isEmpowered ? _gate->empowered : _gate->stream;
        float const step = me->GetMap()->IsHeroic() ? 0.03f : 0.02f;
        float const factor = isEmpowered ? 1.0f + step * (_seconds / 3) : (IsMostlyBots(me->GetMap()) ? 0.5f : 1.0f);
        for (Player* player : OnNexus(me->GetMap()))
        {
            StrikeSparing(hasabel, player, spellId, 8, factor);
            if (spellId == SPELL_NATHREZA_EMPOWERED)
                hasabel->AddAura(SpellFor(hasabel, spellId), player);
        }
    }

private:
    enum class State : uint8
    {
        Closed,
        Empowered,
        Stream
    };

    // An open way looks like the rift her demons come through. Legion's gateways have no look the tables know.
    void ShowWay()
    {
        if (Aura* look = me->AddAura(SPELL_TRANSPORT_PORTAL, me))
        {
            look->SetMaxDuration(-1);
            look->SetDuration(-1);
        }
    }

    // Whoever stands in it comes out of the other end, eight yards towards the middle of the platform there.
    void Transport(bool isBack)
    {
        Position const& end = isBack ? _gate->place : _gate->backPlace;
        Position const& middle = isBack ? NexusCenter : _gate->guardPlace;
        for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), 3.0f))
        {
            if (IsBot(player) || std::abs(player->GetPositionZ() - me->GetPositionZ()) > 6.0f)
                continue;

            Position goal = PointFrom(end, 8.0f, end.GetAngle(&middle));
            goal.SetOrientation(end.GetAngle(&middle));
            BringTo(player, goal, 1.0f);
        }
    }

    InstanceScript* const instance;
    GateInfo const* _gate = nullptr;
    State _state = State::Closed;
    uint32 _tick = 0;
    uint32 _seconds = 0;
    bool _isSecond = false;
};

// 122211 - Vulcanar, 122212 - Lady Dacidion, 122213 - Lord Eilgar
struct npc_antorus_hasabel_guard : public AntorusAddAI
{
    npc_antorus_hasabel_guard(Creature* creature) : AntorusAddAI(creature), _ground(creature->GetPosition()) { }

    void InitializeAI() override
    {
        AntorusAddAI::InitializeAI();
        me->SetReactState(REACT_PASSIVE);
        me->SetImmuneToAll(true);
        SetShown(me, false);
    }

    // Its gateway is open.
    void DoAction(int32 action) override
    {
        if (action != ACTION_START)
            return;

        SetShown(me, true);
        me->SetImmuneToAll(false);
        me->SetReactState(REACT_AGGRESSIVE);
        if (IsMostlyBots(me->GetMap()))
            Pulse(me, 10s, [](Unit* unit)
            {
                Creature* guard = unit->ToCreature();
                if (!guard->IsInCombat())
                    CAST_AI(npc_antorus_hasabel_guard, guard->AI())->GoToNexus();
                return false;
            });
        else
            Pulse(me, IsHeroicMap() ? 30s : 45s, [](Unit* unit)
            {
                Creature* guard = unit->ToCreature();
                CAST_AI(npc_antorus_hasabel_guard, guard->AI())->BreakPortal();
                return guard->IsAlive();
            });
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        DCPandaria::SayIfText(me, SAY_GUARD_AGGRO);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        events.Reset();
        events.ScheduleEvent(EVENT_CHECK_GROUND, 1s);
        switch (me->GetEntry())
        {
            case NPC_VULCANAR:
                events.ScheduleEvent(EVENT_FLAMES, 5s);
                events.ScheduleEvent(EVENT_SUPERNOVA, 10s);
                break;
            case NPC_LADY_DACIDION:
                events.ScheduleEvent(EVENT_POISON, 7s);
                events.ScheduleEvent(EVENT_FELSILK_WRAP, 13s);
                break;
            default:
                events.ScheduleEvent(EVENT_CORRUPT, 6s);
                events.ScheduleEvent(EVENT_DELUSIONS, 11s);
                break;
        }
    }

    void JustDied(Unit* /*killer*/) override
    {
        DCPandaria::SayIfText(me, SAY_GUARD_DEATH);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_CHECK_GROUND:
                // It fights on its own platform only.
                if (Unit* victim = me->GetVictim())
                    if (!IsOnGround(victim))
                        me->GetThreatMgr().ClearThreat(victim);
                events.Repeat(1s);
                break;
            case EVENT_FLAMES:
                // Can be interrupted; if not, those near it burn for five seconds.
                DoCastSelf(SPELL_FLAMES_OF_XOROTH);
                events.Repeat(IsMostlyBots(me->GetMap()) ? 12s : 7s);
                break;
            case EVENT_SUPERNOVA:
                if (Player* target = PickOnGround())
                    StrikeAt(me, target->GetPosition(), 2s, 6.0f, VISUAL_DARK_ZONE, SPELL_SUPERNOVA, 25);
                events.Repeat(5s, 7s);
                break;
            case EVENT_FELSILK_WRAP:
                if (Player* target = PickOnGround())
                {
                    DoCast(target, SPELL_FELSILK_WRAP);
                    if (Creature* web = me->SummonCreature(NPC_FELSILK_WEB, target->GetPosition(),
                        TEMPSUMMON_TIMED_OR_CORPSE_DESPAWN, IsMostlyBots(me->GetMap()) ? 8000 : 40000))
                        web->AI()->SetGUID(target->GetGUID());
                }
                events.Repeat(17s);
                break;
            case EVENT_POISON:
                DoCastSelf(SPELL_POISON_ESSENCE);
                events.Repeat(12s);
                break;
            case EVENT_DELUSIONS:
                DoCastSelf(SPELL_DELUSIONS);
                Pulse(me, 2s, [](Unit* unit)
                {
                    // Ten minutes in Legion, for everybody's healers. Here twenty seconds, and six for bots.
                    for (Player* player : GetFighters(unit->GetMap(), unit->GetPosition(), PlatformRadius))
                        if (Aura* aura = GetAuraFor(player, SPELL_DELUSIONS))
                            aura->SetDuration(std::min(aura->GetDuration(), IsBot(player) ? 6000 : 20000));
                    return false;
                });
                events.Repeat(16s);
                break;
            case EVENT_CORRUPT:
                DoCastSelf(SPELL_CORRUPT);
                events.Repeat(IsMostlyBots(me->GetMap()) ? 9s : 6s);
                break;
            default:
                break;
        }
    }

private:
    static bool IsHeroicMap(Map const* map) { return map->IsHeroic(); }
    bool IsHeroicMap() const { return IsHeroicMap(me->GetMap()); }

    bool IsOnGround(Unit const* unit) const
    {
        return unit->GetExactDist2d(&_ground) < PlatformRadius
            && std::abs(unit->GetPositionZ() - _ground.GetPositionZ()) < 15.0f;
    }

    Player* PickOnGround() const
    {
        Unit const* tank = me->GetVictim();
        Player* player = PickFighter(me->GetMap(), _ground, PlatformRadius, [this, tank](Player* fighter)
        {
            return fighter != tank && IsOnGround(fighter) && !HasAuraFor(fighter, SPELL_FELSILK_WRAP_STUN);
        });
        return player ? player : PickFighter(me->GetMap(), _ground, PlatformRadius);
    }

    // Nobody comes: the guard goes through its gateway to the raid.
    void GoToNexus()
    {
        for (GateInfo const& gate : Gates)
            if (gate.guard == me->GetEntry())
            {
                Position goal = PointFrom(gate.place, 8.0f, gate.place.GetAngle(&NexusCenter));
                _ground = NexusCenter;
                me->SetHomePosition(goal);
                me->NearTeleportTo(goal);
                DoZoneInCombat(me, NexusRadius);
            }
    }

    // It breaks its portal down: a blow for the whole raid, harder every time.
    void BreakPortal()
    {
        if (!me->IsAlive() || instance->GetBossState(DATA_HASABEL) != IN_PROGRESS)
            return;

        DoCastSelf(SPELL_UNSTABLE_PORTAL, true);
        float const factor = 1.0f + 0.25f * _breaks++;
        for (Player* player : GetFighters(me->GetMap(), NexusCenter, RaidRadius))
            StrikeSparing(me, player, SPELL_UNSTABLE_PORTAL, 30, factor);
    }

    Position _ground;
    uint32 _breaks = 0;
};

// 122897 - Felsilk Web: holds one player until it is torn
struct npc_antorus_felsilk_web : public NullCreatureAI
{
    npc_antorus_felsilk_web(Creature* creature) : NullCreatureAI(creature) { }

    void InitializeAI() override
    {
        MakeSteadfast(me);
        me->SetReactState(REACT_PASSIVE);
        DoCastSelf(SPELL_FELSILK_WRAP_VISUAL, true);
    }

    void SetGUID(ObjectGuid const& guid, int32 /*index*/) override
    {
        _prey = guid;
        if (Player* player = ObjectAccessor::GetPlayer(*me, _prey))
            me->AddAura(SpellFor(me, SPELL_FELSILK_WRAP_STUN), player);
    }

    void JustDied(Unit* /*killer*/) override { Free(); }

    void UpdateAI(uint32 diff) override
    {
        _tick += diff;
        _age += diff;
        if (_tick < 2000)
            return;

        _tick -= 2000;
        Player* player = ObjectAccessor::GetPlayer(*me, _prey);
        if (!player || !player->IsAlive() || !HasAuraFor(player, SPELL_FELSILK_WRAP_STUN)
            || _age > (IsMostlyBots(me->GetMap()) ? 7000u : 38000u))
        {
            Free();
            me->DespawnOrUnsummon();
            return;
        }

        StrikeSparing(me, player, SPELL_FELSILK_WRAP_DAMAGE, 5);
    }

private:
    void Free()
    {
        if (Player* player = ObjectAccessor::GetPlayer(*me, _prey))
            RemoveAuraFor(player, SPELL_FELSILK_WRAP_STUN);
    }

    ObjectGuid _prey;
    uint32 _tick = 0;
    uint32 _age = 0;
};

// 122783 - Blazing Imp, 123223 - Hungering Stalker, 123702 - Feltouched Skitterer
struct npc_antorus_portal_demon : public AntorusAddAI
{
    npc_antorus_portal_demon(Creature* creature) : AntorusAddAI(creature) { }

    void InitializeAI() override
    {
        AntorusAddAI::InitializeAI();
        DoZoneInCombat(me, 60.0f);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        if (me->GetEntry() == NPC_BLAZING_IMP)
        {
            if (IsHeroic())
                events.ScheduleEvent(EVENT_DETONATION, 1s);
        }
        else if (me->GetEntry() == NPC_HUNGERING_STALKER)
            events.ScheduleEvent(EVENT_HOWL, 2s);
        else
            events.ScheduleEvent(EVENT_WEB, 6s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_DETONATION:
                // Eight seconds; then it is gone and everybody burns.
                DoCastSelf(SPELL_FIERY_DETONATION);
                events.Repeat(9s);
                break;
            case EVENT_WEB:
                DoCastVictim(SPELL_ACIDIC_WEB);
                events.Repeat(9s);
                break;
            case EVENT_HOWL:
                DoCastSelf(SPELL_HOWLING_SHADOWS);
                events.Repeat(12s);
                break;
            default:
                break;
        }
    }
};

// 244016 - Reality Tear: when it runs out, everybody is hit once for every layer
class spell_antorus_reality_tear : public AuraScript
{
    PrepareAuraScript(spell_antorus_reality_tear);

    void Burst(AuraEffect const* /*effect*/, AuraEffectHandleModes /*mode*/)
    {
        Unit* caster = GetCaster();
        if (!caster || GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_EXPIRE)
            return;

        for (Player* player : GetFighters(caster->GetMap(), NexusCenter, RaidRadius))
            StrikeSparing(caster, player, SPELL_BURSTING_DARKNESS, 15, float(GetStackAmount()));
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_antorus_reality_tear::Burst, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE,
            AURA_EFFECT_HANDLE_REAL);
    }
};

// 246316 - Poison Essence: a tenth of the health that is left, every second
class spell_antorus_poison_essence : public AuraScript
{
    PrepareAuraScript(spell_antorus_poison_essence);

    void Burn(AuraEffect const* /*effect*/)
    {
        PreventDefaultAction();
        Unit* target = GetTarget();
        if (Unit* caster = GetCaster())
            StrikeFor(caster, target, SPELL_POISON_ESSENCE, int32(target->CountPctFromCurHealth(IsBot(target) ? 4
                : 10)));
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_antorus_poison_essence::Burn, EFFECT_0,
            SPELL_AURA_PERIODIC_DAMAGE);
    }
};

void AddSC_boss_portal_keeper_hasabel_dc()
{
    RegisterAntorusCreatureAI(boss_antorus_hasabel);
    RegisterAntorusCreatureAI(npc_antorus_gateway);
    RegisterAntorusCreatureAI(npc_antorus_hasabel_guard);
    RegisterAntorusCreatureAI(npc_antorus_felsilk_web);
    RegisterAntorusCreatureAI(npc_antorus_portal_demon);
    RegisterSpellScript(spell_antorus_reality_tear);
    RegisterSpellScript(spell_antorus_poison_essence);
}
