/*
 * Antorus, the Burning Throne - Felhounds of Sargeras: F'harg and Shatug
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/AntorusTheBurningThrone/boss_felhounds.cpp at 9fa16d1ff).
 * LegionCore is GPL-2.0-or-later.
 *
 *   boss_antorus_fharg                 creature 122477
 *   boss_antorus_shatug                creature 122135
 *   spell_antorus_felhound_burn        spell 245098, 251445, 244091
 *   spell_antorus_spare_30             spell 254760, 254747
 *
 * Both share their health and die together. Within 40 yards of each other they do twice the damage, so two tanks hold
 * them apart. Each fills a bar of its own: at 33 a sphere (Shatug) or three paths of fire (F'harg), at 66 on heroic
 * the Weight of Darkness or the Molten Touch, at 100 the corruption of the raid goes up: marked players share the blow
 * with those around them (Shatug) or carry it away (F'harg).
 *
 * DC deltas vs LegionCore:
 *   * One pool of health by the script; the core has no Soul Link.
 *   * The Consuming Sphere is a zone that crosses the room through a player. It does not pull.
 *   * Desolate Path, Weight of Darkness and Molten Touch are worked out by the script. Nobody is carried away.
 *   * For a raid that is mostly bots the hounds have to stand closer than 20 yards to grow stronger.
 *   * The Mythic form (touched players, Dark Reconstitution, the detonating sphere) is not ported.
 */

#include "SpellAuraEffects.h"
#include "antorus_dc.h"

using namespace Antorus;
using namespace DCAntorus;

namespace
{
enum FelhoundSpells
{
    SPELL_SARGERAS_BLESSING     = 246057,       // look and size, the script doubles the damage

    // Shatug
    SPELL_CORRUPTING_MAW_AURA   = 251447,
    SPELL_CORRUPTING_MAW        = 254760,
    SPELL_DECAY                 = 245098,
    SPELL_DECAY_DAMAGE          = 254383,
    SPELL_CONSUMING_SPHERE      = 244107,       // look
    SPELL_CONSUMING_SPHERE_HIT  = 254403,
    SPELL_SIPHON_CORRUPTION     = 244056,       // channel, hits everybody with 257484
    SPELL_ERUPTING_SHADOWS      = 257484,
    SPELL_SIPHONED_MARK         = 248819,
    SPELL_SIPHONED              = 244583,
    SPELL_WEIGHT_OF_DARKNESS    = 254429,       // heroic: the mark
    SPELL_WEIGHT_SLOW           = 244679,
    SPELL_WEIGHT_FEAR           = 244071,

    // F'harg
    SPELL_BURNING_MAW_AURA      = 251448,
    SPELL_BURNING_MAW           = 254747,
    SPELL_SMOULDERING           = 251445,
    SPELL_SMOULDERING_DAMAGE    = 254384,
    SPELL_DESOLATE_GAZE         = 244768,
    SPELL_DESOLATE_PATH_CAST    = 244825,
    SPELL_DESOLATE_PATH_CHARGE  = 244833,
    SPELL_DESOLATE_PATH         = 244767,
    SPELL_ENFLAME_CORRUPTION    = 244057,       // channel, hits everybody with 257485
    SPELL_ERUPTING_FLAMES       = 257485,
    SPELL_ENFLAMED_MARK         = 248815,
    SPELL_ENFLAMED              = 244473,
    SPELL_MOLTEN_TOUCH          = 244072,       // heroic
    SPELL_SINGED                = 244091,
    SPELL_MOLTEN_FLARE          = 244162
};

enum FelhoundTexts
{
    SAY_WARN_CORRUPTION         = 0,            // both have their own
    SAY_WARN_DESOLATE_PATH      = 1             // F'harg
};

enum FelhoundEvents
{
    EVENT_MAW                   = 1,
    EVENT_MAW_BITE,
    EVENT_AT_33,
    EVENT_AT_66,
    EVENT_AT_100
};

float const ArenaRadius         = 80.0f;
float const PathLength          = 90.0f;
float const PathHalfWidth       = 5.0f;
float const ShareRadius         = 8.0f;

Position const ArenaCenter      = { -3248.99f, 10396.73f, -155.46f };
}

struct boss_antorus_felhound : public AntorusBossAI
{
    boss_antorus_felhound(Creature* creature, uint32 other) :
        AntorusBossAI(creature, DATA_FELHOUNDS, ArenaCenter, ArenaRadius), _other(other) { }

    void Reset() override
    {
        AntorusBossAI::Reset();
        _second = 0;
        _power = 0;
        _rest = 0;
        _isBlessed = false;
        SetEnergy(me, 0);
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_START && !me->IsInCombat())
            DoZoneInCombat(me, 120.0f);
        else if (action == ACTION_RESET && me->IsInCombat() && !me->IsInEvadeMode())
            EnterEvadeMode(EVADE_REASON_OTHER);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        AntorusBossAI::EnterEvadeMode(why);
        SendAction(Other(), ACTION_RESET);
    }

    void JustDied(Unit* killer) override
    {
        AntorusBossAI::JustDied(killer);
        if (Creature* other = Other())
            KillForPlayers(other, &ArenaCenter, ArenaRadius);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType type, SpellSchoolMask school) override
    {
        AntorusBossAI::DamageTaken(attacker, damage, type, school);
        Creature* other = Other();
        if (other && other->IsAlive() && damage < me->GetHealth())
            ShareDamage(other, damage);
    }

    void DamageDealt(Unit* /*victim*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/) override
    {
        if (_isBlessed)
            damage *= 2;
    }

    void UpdateAI(uint32 diff) override
    {
        if (!RunFight(diff))
            return;

        _second += diff;
        if (_second >= IN_MILLISECONDS)
        {
            _second -= IN_MILLISECONDS;
            EverySecond();
        }

        RunEvents();
        if (!me->HasUnitState(UNIT_STATE_CASTING))
            DoMeleeAttackIfReady();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_MAW:
                DoCastSelf(_maw.look, true);
                events.ScheduleEvent(EVENT_MAW_BITE, 2500ms);
                events.Repeat(11s);
                break;
            case EVENT_MAW_BITE:
                if (Unit* victim = me->GetVictim())
                    if (me->IsWithinMeleeRange(victim))
                    {
                        me->CastSpell(victim, _maw.bite, true);
                        DoCastSelf(_maw.burn, true);
                    }
                break;
            case EVENT_AT_33:
                AtThird();
                break;
            case EVENT_AT_66:
                AtTwoThirds();
                break;
            case EVENT_AT_100:
                DCPandaria::SayIfText(me, SAY_WARN_CORRUPTION);
                Erupt();
                break;
            default:
                break;
        }
    }

protected:
    struct Maw
    {
        uint32 look;
        uint32 bite;
        uint32 burn;
    };

    virtual void AtThird() = 0;
    virtual void AtTwoThirds() = 0;
    virtual void Erupt() = 0;

    void Start(int32 power, Maw const& maw, Milliseconds firstMaw)
    {
        _power = power;
        _rest = 15;
        _maw = maw;
        SetEnergy(me, _power);
        events.ScheduleEvent(EVENT_MAW, firstMaw);
        SendAction(Other(), ACTION_START);
    }

    Creature* Other() const { return FindCreature(instance, _other); }

    // Two players at a time, six times in nine seconds; every mark runs four seconds.
    void MarkCorrupted(uint32 markId, std::function<void(Player*)> const& then)
    {
        for (uint8 i = 1; i <= 6; ++i)
            scheduler.Schedule(Milliseconds(1000 + 1500 * i), [this, markId, then](TaskContext /*context*/)
            {
                for (Player* player : PickVictims(me, ArenaRadius, OnePer(me->GetMap(), 10, 1, 3), markId))
                    MarkThen(player, markId, 4s, std::function<void(Player*)>(then));
            });
    }

private:
    void EverySecond()
    {
        Creature* other = Other();
        float const reach = IsMostlyBots(me->GetMap()) ? 20.0f : 40.0f;
        // From middle to middle: the two are 20 yards wide together.
        bool const isNear = other && other->IsAlive() && me->GetExactDist2d(other) < reach;
        if (isNear != _isBlessed)
        {
            _isBlessed = isNear;
            if (isNear)
                DoCastSelf(SPELL_SARGERAS_BLESSING, true);
            else
                RemoveAuraFor(me, SPELL_SARGERAS_BLESSING);
        }

        // One that is out of the fight while the other fights comes back.
        if (other && !other->IsInCombat() && !other->IsInEvadeMode())
            SendAction(other, ACTION_START);

        // The bar stands still for the first 15 seconds and while the corruption goes up.
        if (_rest)
        {
            --_rest;
            return;
        }

        int32 const before = _power;
        _power = std::min(_power + 1, 100);
        SetEnergy(me, _power);
        if (before < 33 && _power >= 33)
            events.ScheduleEvent(EVENT_AT_33, 500ms);
        if (before < 66 && _power >= 66 && IsHeroic())
            events.ScheduleEvent(EVENT_AT_66, 500ms);
        if (_power >= 100)
        {
            _power = 0;
            _rest = 11;
            SetEnergy(me, 0);
            events.ScheduleEvent(EVENT_AT_100, 500ms);
        }
    }

    uint32 const _other;
    Maw _maw = { };
    uint32 _second = 0;
    int32 _power = 0;
    uint32 _rest = 0;
    bool _isBlessed = false;
};

// 122477 - F'harg
struct boss_antorus_fharg : public boss_antorus_felhound
{
    boss_antorus_fharg(Creature* creature) : boss_antorus_felhound(creature, DATA_SHATUG) { }

    void JustEngagedWith(Unit* who) override
    {
        boss_antorus_felhound::JustEngagedWith(who);
        Start(62, { SPELL_BURNING_MAW_AURA, SPELL_BURNING_MAW, SPELL_SMOULDERING }, 9s);
    }

protected:
    void CleanUp() override
    {
        for (uint32 aura : { SPELL_SMOULDERING, SPELL_DESOLATE_GAZE, SPELL_ENFLAMED_MARK, SPELL_MOLTEN_TOUCH,
            SPELL_SINGED })
            RemoveAuraFromPlayers(me, aura);
    }

    // Desolate Path: he looks at three players and sends fire to where they stand two seconds later.
    void AtThird() override
    {
        DoCastSelf(SPELL_DESOLATE_PATH_CAST);
        for (Player* player : PickVictims(me, ArenaRadius, OnePer(me->GetMap(), 5, 1, 3)))
        {
            DCPandaria::SayIfText(me, SAY_WARN_DESOLATE_PATH, player);
            MarkThen(player, SPELL_DESOLATE_GAZE, 2s, [this](Player* target)
            {
                SendFire(me->GetAngle(target));
            });
        }
    }

    // Molten Touch: some hang in the air for two seconds and throw flames about.
    void AtTwoThirds() override
    {
        for (Player* player : PickVictims(me, ArenaRadius, OnePer(me->GetMap(), 10, 2, 3)))
        {
            if (Aura* aura = me->AddAura(SpellFor(me, SPELL_MOLTEN_TOUCH), player))
                aura->SetDuration(2 * IN_MILLISECONDS);

            ObjectGuid const guid = player->GetGUID();
            for (uint8 i = 1; i <= 6; ++i)
                scheduler.Schedule(Milliseconds(300 * i), [this, guid](TaskContext /*context*/)
                {
                    Player* carrier = ObjectAccessor::GetPlayer(*me, guid);
                    if (!carrier || !carrier->IsAlive())
                        return;

                    me->AddAura(SpellFor(me, SPELL_SINGED), carrier);
                    if (Player* target = PickFighter(me->GetMap(), ArenaCenter, ArenaRadius))
                        me->CastSpell(target, SPELL_MOLTEN_FLARE, true);
                });
        }
    }

    void Erupt() override
    {
        DoCastSelf(SPELL_ENFLAME_CORRUPTION);
        // The carrier and everybody near takes the whole blow.
        MarkCorrupted(SPELL_ENFLAMED_MARK, [this](Player* carrier)
        {
            for (Player* player : GetFighters(me->GetMap(), carrier->GetPosition(), ShareRadius))
                if (player == carrier || !IsBot(carrier))
                    StrikeSparing(me, player, SPELL_ENFLAMED, 15);
        });
    }

private:
    void SendFire(float angle)
    {
        Position const end = PointFrom(me->GetPosition(), PathLength, angle);
        me->CastSpell(end.GetPositionX(), end.GetPositionY(), end.GetPositionZ(), SPELL_DESOLATE_PATH_CHARGE, true);
        Position const start = me->GetPosition();
        for (Player* player : Fighters())
            if (DistanceToRay(start, angle, player->GetPosition()) <= PathHalfWidth && player != me->GetVictim())
            {
                // The data has lost its damage.
                StrikeFor(me, player, SPELL_DESOLATE_PATH, SpareBot(player,
                    FromLegion(IsHeroic() ? 2500000.0f : 1785000.0f), 25));
                PushFrom(start, player, 15.0f, 10.0f);
            }
    }
};

// 122135 - Shatug
struct boss_antorus_shatug : public boss_antorus_felhound
{
    boss_antorus_shatug(Creature* creature) : boss_antorus_felhound(creature, DATA_FELHOUNDS) { }

    void JustEngagedWith(Unit* who) override
    {
        boss_antorus_felhound::JustEngagedWith(who);
        Start(86, { SPELL_CORRUPTING_MAW_AURA, SPELL_CORRUPTING_MAW, SPELL_DECAY }, 11s);
    }

protected:
    void CleanUp() override
    {
        for (uint32 aura : { SPELL_DECAY, SPELL_SIPHONED_MARK, SPELL_WEIGHT_OF_DARKNESS, SPELL_WEIGHT_SLOW,
            SPELL_WEIGHT_FEAR })
            RemoveAuraFromPlayers(me, aura);
    }

    // Consuming Sphere: a ball of shadow rolls through the room, over the place of one player.
    void AtThird() override
    {
        Player* target = PickFarFighter(me, ArenaCenter, ArenaRadius);
        if (!target)
            return;

        float const angle = me->GetAngle(target);
        Creature* sphere = AddZone(PointFrom(me->GetPosition(), 5.0f, angle), 8.0f, 20s, SPELL_CONSUMING_SPHERE,
            SPELL_CONSUMING_SPHERE_HIT, 10);
        if (!sphere)
            return;

        sphere->SetWalk(false);
        sphere->SetSpeed(MOVE_RUN, 0.6f, true);
        sphere->GetMotionMaster()->MovePoint(1, PointFrom(sphere->GetPosition(), 80.0f, angle), FORCED_MOVEMENT_NONE,
            0.0f, 0.0f, false);
    }

    // Weight of Darkness: three or more who stand together take it off each other, alone everybody flees in fear.
    void AtTwoThirds() override
    {
        for (Player* player : PickVictims(me, ArenaRadius, OnePer(me->GetMap(), 5, 2, 5)))
        {
            me->AddAura(SpellFor(me, SPELL_WEIGHT_SLOW), player);
            MarkThen(player, SPELL_WEIGHT_OF_DARKNESS, 5s, [this](Player* carrier)
            {
                std::vector<Player*> const group = GetFighters(me->GetMap(), carrier->GetPosition(), ShareRadius);
                if (group.size() >= 3)
                    return;

                for (Player* player : group)
                    if (Aura* fear = me->AddAura(SpellFor(me, SPELL_WEIGHT_FEAR), player))
                        fear->SetDuration(IsBot(player) ? 3 * IN_MILLISECONDS
                            : 20 * IN_MILLISECONDS / int32(group.size()));
            });
        }
    }

    void Erupt() override
    {
        DoCastSelf(SPELL_SIPHON_CORRUPTION);
        // Shared by all who stand near the carrier.
        MarkCorrupted(SPELL_SIPHONED_MARK, [this](Player* carrier)
        {
            std::vector<Player*> const group = GetFighters(me->GetMap(), carrier->GetPosition(), ShareRadius);
            for (Player* player : group)
                StrikeSparing(me, player, SPELL_SIPHONED, 20, 1.0f / std::max<std::size_t>(group.size(), 1));
        });
    }
};

// 245098 - Decay, 251445 - Smouldering, 244091 - Singed: damage for every layer, the number lies in a dummy effect
class spell_antorus_felhound_burn : public AuraScript
{
    PrepareAuraScript(spell_antorus_felhound_burn);

    void Burn(AuraEffect const* /*effect*/)
    {
        PreventDefaultAction();
        Unit* caster = GetCaster();
        Player* target = GetTarget()->ToPlayer();
        if (!caster || !target)
            return;

        bool const isHeroic = caster->GetMap()->IsHeroic();
        float amount = isHeroic ? 556000.0f : 397000.0f;
        uint32 damageId = SPELL_DECAY_DAMAGE;
        if (GetId() == SpellFor(caster, SPELL_SMOULDERING))
        {
            amount = isHeroic ? 296000.0f : 211000.0f;
            damageId = SPELL_SMOULDERING_DAMAGE;
        }
        else if (GetId() == SpellFor(caster, SPELL_SINGED))
        {
            amount = 93300.0f;
            damageId = SPELL_SMOULDERING_DAMAGE;
        }

        StrikeFor(caster, target, damageId, SpareBot(target, FromLegion(amount * GetStackAmount()),
            IsTank(target) ? 15 : 6));
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_antorus_felhound_burn::Burn, EFFECT_ALL,
            SPELL_AURA_PERIODIC_DUMMY);
    }
};

void AddSC_boss_felhounds_of_sargeras_dc()
{
    RegisterAntorusCreatureAI(boss_antorus_fharg);
    RegisterAntorusCreatureAI(boss_antorus_shatug);
    RegisterSpellScript(spell_antorus_felhound_burn);
}
