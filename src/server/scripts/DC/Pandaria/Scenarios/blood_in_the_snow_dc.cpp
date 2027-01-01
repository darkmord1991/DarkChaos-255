/*
 * Blood in the Snow (map 1130): the Frostmane, their masters and the Dark Irons.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/Scenarios/BloodInTheSnow/blood_in_the_snow.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   npc_bis_frostmane                  creatures 70463 (Snowstalker), 70464 (Witch Doctor), 70465 (Bonechiller), 70471
 *                                      (Berserker), 70473 (Headhunter), 70595 (Prowler), 70684 (Mauler) and 70746
 *                                      (Flesh-Eater)
 *   npc_bis_banner                     creature 70789 (Zandalari Rage Banner)
 *   npc_bis_shimmerweed                creature 71440 (Shimmerweed Basket)
 *   npc_bis_dark_iron                  creatures 70275 (Forgeguard), 70708 (Doombrow) and 70709 (Flamehearth)
 *   npc_bis_moira                      creature 872801
 *   npc_bis_bonechiller_barafu         creature 70468
 *   npc_bis_farastu                    creature 70474
 *   npc_bis_hekima                     creature 70544
 *
 * DC deltas vs LoA:
 *   * The Dark Irons and the trolls fight each other for show: neither side can kill the other. The players do that.
 *   * A Shimmerweed Basket heals whoever comes near it hurt (MoP: a click).
 *   * The ice around a player breaks by itself after six seconds, after three when he is alone.
 *   * Hekima's Wisdom heals eight percent instead of fifty and takes no achievement away.
 */

#include "Creature.h"
#include "CreatureScript.h"
#include "InstanceScript.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "Random.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuras.h"
#include "TemporarySummon.h"
#include "blood_in_the_snow_dc.h"
#include <map>

namespace BloodInTheSnow
{
// Whether somebody of the players' side did it, a pet for example
bool IsOfPlayers(Unit const* unit)
{
    return unit && unit->GetCharmerOrOwnerPlayerOrPlayerItself();
}

// What every fighter here does: one event after the other, then a swing
struct FighterAI : public ScriptedAI
{
    FighterAI(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _events.Reset();
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim() || !me->GetVictim())
            return;

        _events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 const eventId = _events.ExecuteEvent())
        {
            ExecuteEvent(eventId);
            if (me->HasUnitState(UNIT_STATE_CASTING) || !me->GetVictim())
                return;
        }

        DoMeleeAttackIfReady();
    }

protected:
    virtual void ExecuteEvent(uint32 /*eventId*/) { }

    // Not the one it is fighting, if there is anybody else
    Unit* SomebodyElse(float range)
    {
        Unit* target = SelectTarget(SelectTargetMethod::Random, 0, range, true, false);
        return target ? target : me->GetVictim();
    }

    EventMap _events;
};

// 70463, 70464, 70465, 70471, 70473, 70595, 70684, 70746 - the Frostmane and their beasts
struct npc_bis_frostmane : public FighterAI
{
    enum Spells
    {
        SPELL_SHOOT                 = 948801,       // a copy of 85710, which the client does not have
        SPELL_FROST_SHOCK           = 948800,       // a copy of 46180, which is here with a small amount
        SPELL_HEKIMAS_WISDOM        = 141423,
        SPELL_FROSTBOLT             = 141619,
        SPELL_BLIZZARD              = 141379,
        SPELL_FREEZING_CIRCLE       = 141383,
        SPELL_DEVASTATING_LEAP      = 126903,
        SPELL_LEAP_IMPACT           = 126902,
        SPELL_THROW_AXE             = 132253,
        SPELL_DRAIN_BLOOD           = 112896
    };

    enum Events
    {
        EVENT_SHOOT                 = 1,
        EVENT_FROST_SHOCK,
        EVENT_HEKIMAS_WISDOM,
        EVENT_FROSTBOLT,
        EVENT_BLIZZARD,
        EVENT_FREEZING_CIRCLE,
        EVENT_DEVASTATING_LEAP,
        EVENT_THROW_AXE,
        EVENT_DRAIN_BLOOD
    };

    npc_bis_frostmane(Creature* creature) : FighterAI(creature) { }

    // The core does not cast what a jump triggers: the hit comes when he lands.
    void OnSpellCast(SpellInfo const* spell) override
    {
        if (spell->Id == SPELL_DEVASTATING_LEAP)
            _isLeaping = true;
    }

    void MovementInform(uint32 type, uint32 /*id*/) override
    {
        if (type != EFFECT_MOTION_TYPE || !_isLeaping)
            return;

        _isLeaping = false;
        if (me->IsInWorld() && me->IsAlive())
            DoCastSelf(SPELL_LEAP_IMPACT, true);
    }

    // The Dark Irons do not take the work from the players.
    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/) override
    {
        if (attacker && !IsOfPlayers(attacker) && me->HealthBelowPctDamaged(LowestAgainstDwarves, damage))
            damage = 0;
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        switch (me->GetEntry())
        {
            case NPC_SNOWSTALKER:
                _events.ScheduleEvent(EVENT_SHOOT, 1s, 4s);
                break;
            case NPC_WITCH_DOCTOR:
                _events.ScheduleEvent(EVENT_FROST_SHOCK, 2500ms, 5s);
                _events.ScheduleEvent(EVENT_HEKIMAS_WISDOM, 14s);
                break;
            case NPC_BONECHILLER:
                _events.ScheduleEvent(EVENT_FROSTBOLT, 1s, 2s);
                _events.ScheduleEvent(EVENT_FREEZING_CIRCLE, 4s, 8s);
                _events.ScheduleEvent(EVENT_BLIZZARD, 10s, 14s);
                break;
            case NPC_BERSERKER:
                _events.ScheduleEvent(EVENT_DEVASTATING_LEAP, 4s, 7s);
                break;
            case NPC_HEADHUNTER:
                _events.ScheduleEvent(EVENT_THROW_AXE, 2s, 8s);
                break;
            case NPC_FLESH_EATER:
                _events.ScheduleEvent(EVENT_DRAIN_BLOOD, 3s, 5s);
                break;
            default:
                break;
        }
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_SHOOT:
                DoCast(SomebodyElse(40.0f), SPELL_SHOOT);
                _events.ScheduleEvent(eventId, 5s, 8s);
                break;
            case EVENT_FROST_SHOCK:
                DoCastVictim(SPELL_FROST_SHOCK);
                _events.ScheduleEvent(eventId, 9s);
                break;
            case EVENT_HEKIMAS_WISDOM:
                DoCastSelf(SPELL_HEKIMAS_WISDOM);
                _events.ScheduleEvent(eventId, 20s);
                break;
            case EVENT_FROSTBOLT:
                DoCastVictim(SPELL_FROSTBOLT);
                _events.ScheduleEvent(eventId, 4s, 5s);
                break;
            case EVENT_FREEZING_CIRCLE:
                DoCast(SomebodyElse(40.0f), SPELL_FREEZING_CIRCLE);
                _events.ScheduleEvent(eventId, 12s, 16s);
                break;
            case EVENT_BLIZZARD:
                CastBlizzard(me, SomebodyElse(30.0f));
                _events.ScheduleEvent(eventId, 18s, 24s);
                break;
            case EVENT_DEVASTATING_LEAP:
                DoCast(SomebodyElse(30.0f), SPELL_DEVASTATING_LEAP);
                _events.ScheduleEvent(eventId, 11s, 15s);
                break;
            case EVENT_THROW_AXE:
                DoCast(SomebodyElse(20.0f), SPELL_THROW_AXE);
                _events.ScheduleEvent(eventId, 7s, 11s);
                break;
            case EVENT_DRAIN_BLOOD:
                DoCastVictim(SPELL_DRAIN_BLOOD);
                _events.ScheduleEvent(eventId, 14s);
                break;
            default:
                break;
        }
    }

    static void CastBlizzard(Creature* caster, Unit const* target)
    {
        caster->CastSpell(target->GetPositionX(), target->GetPositionY(), target->GetPositionZ(), SPELL_BLIZZARD,
            false);
    }

private:
    static constexpr int32 LowestAgainstDwarves = 60;

    bool _isLeaping = false;
};

// 70789 - Zandalari Rage Banner: its aura makes the trolls around it stronger
struct npc_bis_banner : public ScriptedAI
{
    npc_bis_banner(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void AttackStart(Unit* /*who*/) override { }

    void UpdateAI(uint32 /*diff*/) override
    {
        // It stands beside the way: whoever grazed it and walked on would stay in combat with it.
        if (UpdateVictim() && !me->SelectNearestPlayer(60.0f))
            EnterEvadeMode(EVADE_REASON_BOUNDARY);
    }
};

// 71440 - Shimmerweed Basket
struct npc_bis_shimmerweed : public ScriptedAI
{
    static constexpr uint32 SPELL_SHIMMERWEED = 142714;

    npc_bis_shimmerweed(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void UpdateAI(uint32 diff) override
    {
        if (_timer > diff)
        {
            _timer -= diff;
            return;
        }

        _timer = 1 * IN_MILLISECONDS;
        if (!IsHurtPlayerNear())
            return;

        for (auto const& ref : me->GetMap()->GetPlayers())
            if (Player* player = ref.GetSource())
                if (player->IsAlive() && !player->IsGameMaster() && me->IsWithinDistInMap(player, 20.0f))
                    me->CastSpell(player, SPELL_SHIMMERWEED, true);

        me->DespawnOrUnsummon(500ms, 120s);
        _timer = 10 * IN_MILLISECONDS;
    }

private:
    // Some of the baskets stand on a shelf.
    bool IsHurtPlayerNear() const
    {
        for (auto const& ref : me->GetMap()->GetPlayers())
            if (Player const* player = ref.GetSource())
                if (player->IsAlive() && !player->IsGameMaster() && player->GetHealthPct() < 80.0f
                    && me->GetExactDist2d(player) < 5.0f && me->GetExactDist(player) < 8.0f)
                    return true;

        return false;
    }

    uint32 _timer = 1 * IN_MILLISECONDS;
};

// 70275, 70708, 70709 - the Dark Irons in the village
struct npc_bis_dark_iron : public FighterAI
{
    enum Spells
    {
        SPELL_SHADOW_BOLT           = 686,          // small ones of a beginner: it is for show
        SPELL_FIREBALL              = 133
    };

    static constexpr uint32 EVENT_BOLT = 1;

    npc_bis_dark_iron(Creature* creature) : FighterAI(creature) { }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/) override
    {
        if (me->HealthBelowPctDamaged(LowestHealth, damage))
            damage = 0;
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        if (me->GetEntry() != NPC_FORGEGUARD)
            _events.ScheduleEvent(EVENT_BOLT, 1s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        DoCastVictim(me->GetEntry() == NPC_DOOMBROW ? SPELL_SHADOW_BOLT : SPELL_FIREBALL);
        _events.ScheduleEvent(eventId, 4s);
    }

    void UpdateAI(uint32 diff) override
    {
        FighterAI::UpdateAI(diff);
        if (me->IsInCombat() || me->IsImmuneToNPC() || me->IsInEvadeMode())
            return;

        // The next one
        if (_searchTimer > diff)
        {
            _searchTimer -= diff;
            return;
        }

        _searchTimer = 2 * IN_MILLISECONDS;
        if (Unit* enemy = me->SelectNearestTarget(SearchRange))
            AttackStart(enemy);
    }

private:
    static constexpr int32 LowestHealth = 40;
    static constexpr float SearchRange = 35.0f;

    uint32 _searchTimer = 2 * IN_MILLISECONDS;
};

// 872801 - Moira Thaurissan: heals whoever of the players needs it most
struct npc_bis_moira : public ScriptedAI
{
    static constexpr uint32 SPELL_HEAL = 120502;

    npc_bis_moira(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->setActive(true);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        if (_timer > diff)
        {
            _timer -= diff;
            return;
        }

        _timer = 1 * IN_MILLISECONDS;
        if (me->HasUnitState(UNIT_STATE_CASTING) || me->isMoving())
            return;

        Player* wounded = nullptr;
        for (auto const& ref : me->GetMap()->GetPlayers())
            if (Player* player = ref.GetSource())
                if (player->IsAlive() && !player->IsGameMaster() && player->GetHealthPct() < 80.0f
                    && me->IsWithinDistInMap(player, 40.0f)
                    && (!wounded || player->GetHealthPct() < wounded->GetHealthPct()))
                    wounded = player;

        if (!wounded)
            return;

        me->SetFacingToObject(wounded);
        DoCast(wounded, SPELL_HEAL);
        _timer = 5 * IN_MILLISECONDS;
    }

private:
    uint32 _timer = 1 * IN_MILLISECONDS;
};

// What the three bosses share: their picture on the screen and somebody to throw at
struct ShimmerRidgeBossAI : public BossAI
{
    ShimmerRidgeBossAI(Creature* creature, uint32 bossId) : BossAI(creature, bossId) { }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        BossAI::EnterEvadeMode(why);
    }

    void JustDied(Unit* killer) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        BossAI::JustDied(killer);
    }

protected:
    Unit* Somebody(float range)
    {
        Unit* target = SelectTarget(SelectTargetMethod::Random, 0, range, true);
        return target ? target : me->GetVictim();
    }

    void CastAtSomebody(uint32 spell, float range)
    {
        if (Unit* target = Somebody(range))
            DoCast(target, spell);
    }

    void CastBlizzard()
    {
        if (Unit const* target = Somebody(30.0f))
            npc_bis_frostmane::CastBlizzard(me, target);
    }
};

// 70468 - Bonechiller Barafu
struct npc_bis_bonechiller_barafu : public ShimmerRidgeBossAI
{
    enum Spells
    {
        SPELL_FROSTBOLT_VOLLEY      = 141620,
        SPELL_FREEZING_CIRCLE       = 141383
    };

    enum Events
    {
        EVENT_FROSTBOLT_VOLLEY      = 1,
        EVENT_FREEZING_CIRCLE,
        EVENT_BLIZZARD
    };

    npc_bis_bonechiller_barafu(Creature* creature) : ShimmerRidgeBossAI(creature, DATA_BARAFU) { }

    void Reset() override
    {
        ShimmerRidgeBossAI::Reset();
        ScheduleHealthCheckEvent(50, [this]
        {
            me->SummonCreature(NPC_WATER_ELEMENTAL, me->GetNearPosition(4.0f, 1.5f), TEMPSUMMON_CORPSE_TIMED_DESPAWN,
                10 * IN_MILLISECONDS);
        });
    }

    void ScheduleTasks() override
    {
        events.ScheduleEvent(EVENT_FREEZING_CIRCLE, 3s);
        events.ScheduleEvent(EVENT_FROSTBOLT_VOLLEY, 7s);
        events.ScheduleEvent(EVENT_BLIZZARD, 12s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_FROSTBOLT_VOLLEY:
                DoCastSelf(SPELL_FROSTBOLT_VOLLEY);
                events.ScheduleEvent(eventId, 14s);
                break;
            case EVENT_FREEZING_CIRCLE:
                CastAtSomebody(SPELL_FREEZING_CIRCLE, 40.0f);
                events.ScheduleEvent(eventId, 9s);
                break;
            case EVENT_BLIZZARD:
                CastBlizzard();
                events.ScheduleEvent(eventId, 16s);
                break;
            default:
                break;
        }
    }
};

// 70474 - Farastu, the elemental of the storm
struct npc_bis_farastu : public ShimmerRidgeBossAI
{
    enum Texts
    {
        SAY_FROZEN                  = 0
    };

    enum Spells
    {
        SPELL_FREEZING_WIND         = 141397,
        SPELL_FREEZE_SOLID          = 141407,       // two seconds, then the ice is there
        SPELL_IN_THE_ICE            = 141410
    };

    enum Events
    {
        EVENT_FREEZING_WIND         = 1,
        EVENT_FREEZE_SOLID,
        EVENT_ENCASE,
        EVENT_BLIZZARD
    };

    npc_bis_farastu(Creature* creature) : ShimmerRidgeBossAI(creature, DATA_FARASTU) { }

    void Reset() override
    {
        ShimmerRidgeBossAI::Reset();
        for (auto const& [ice, prisoner] : _prisoners)
            Free(prisoner);
        _prisoners.clear();
    }

    void ScheduleTasks() override
    {
        events.ScheduleEvent(EVENT_BLIZZARD, 5s);
        events.ScheduleEvent(EVENT_FREEZING_WIND, 9s);
        events.ScheduleEvent(EVENT_FREEZE_SOLID, 14s);
    }

    void JustDied(Unit* killer) override
    {
        for (auto const& [ice, prisoner] : _prisoners)
            Free(prisoner);
        _prisoners.clear();
        ShimmerRidgeBossAI::JustDied(killer);
    }

    void SummonedCreatureDies(Creature* summon, Unit* killer) override
    {
        ShimmerRidgeBossAI::SummonedCreatureDies(summon, killer);
        IceBreaks(summon->GetGUID());
    }

    void SummonedCreatureDespawn(Creature* summon) override
    {
        ShimmerRidgeBossAI::SummonedCreatureDespawn(summon);
        IceBreaks(summon->GetGUID());
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_FREEZING_WIND:
                DoCastVictim(SPELL_FREEZING_WIND);
                events.ScheduleEvent(eventId, 16s);
                break;
            case EVENT_FREEZE_SOLID:
                if (Unit* target = Somebody(40.0f))
                {
                    DoCast(target, SPELL_FREEZE_SOLID, true);
                    Talk(SAY_FROZEN, target);
                    _nextPrisoner = target->GetGUID();
                    events.ScheduleEvent(EVENT_ENCASE, 2s);
                }
                events.ScheduleEvent(eventId, 22s);
                break;
            case EVENT_ENCASE:
                Encase();
                break;
            case EVENT_BLIZZARD:
                CastBlizzard();
                events.ScheduleEvent(eventId, 18s);
                break;
            default:
                break;
        }
    }

private:
    static constexpr uint32 IceLasts = 6 * IN_MILLISECONDS;
    static constexpr uint32 IceLastsAlone = 3 * IN_MILLISECONDS;

    // The others have to break the ice. Whoever is alone waits.
    void Encase()
    {
        Player* prisoner = ObjectAccessor::GetPlayer(*me, _nextPrisoner);
        if (!prisoner || !prisoner->IsAlive())
            return;

        uint32 free = 0;
        for (auto const& ref : me->GetMap()->GetPlayers())
            if (Player const* player = ref.GetSource())
                if (player != prisoner && player->IsAlive() && !player->IsGameMaster())
                    ++free;

        uint32 const time = free ? IceLasts : IceLastsAlone;
        TempSummon* ice = me->SummonCreature(NPC_SOLID_ICE, prisoner->GetPosition(), TEMPSUMMON_TIMED_DESPAWN, time);
        if (!ice)
            return;

        ice->SetReactState(REACT_PASSIVE);
        ice->SetControlled(true, UNIT_STATE_ROOT);
        _prisoners[ice->GetGUID()] = _nextPrisoner;
        DoCast(prisoner, SPELL_IN_THE_ICE, true);
        if (Aura* aura = prisoner->GetAura(SPELL_IN_THE_ICE))
            aura->SetDuration(int32(time));
    }

    void IceBreaks(ObjectGuid ice)
    {
        auto const itr = _prisoners.find(ice);
        if (itr == _prisoners.end())
            return;

        ObjectGuid const prisoner = itr->second;
        _prisoners.erase(itr);
        Free(prisoner);
    }

    void Free(ObjectGuid prisoner)
    {
        if (Player* player = ObjectAccessor::GetPlayer(*me, prisoner))
            player->RemoveAurasDueToSpell(SPELL_IN_THE_ICE);
    }

    ObjectGuid _nextPrisoner;
    std::map<ObjectGuid, ObjectGuid> _prisoners;    // the ice and who is in it
};

// 70544 - Hekima the Wise: watches the battle until the instance script lets him in
struct npc_bis_hekima : public ShimmerRidgeBossAI
{
    enum Texts
    {
        SAY_UNITE                   = 1,
        SAY_WE_CONTROL              = 2,
        SAY_WE_WILL_BURY            = 3,
        SAY_DEATH                   = 4
    };

    enum Spells
    {
        SPELL_HEKIMAS_BRAND         = 139555,
        SPELL_HEKIMAS_WISDOM        = 141423,
        SPELL_HEKIMAS_SCORN         = 142623
    };

    enum Events
    {
        EVENT_BRAND                 = 1,
        EVENT_WISDOM,
        EVENT_SCORN
    };

    npc_bis_hekima(Creature* creature) : ShimmerRidgeBossAI(creature, DATA_HEKIMA)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetImmuneToAll(true);
        me->setActive(true);
    }

    // He stays out of the Dark Irons' reach: he is for the players alone.
    void DoAction(int32 /*action*/) override
    {
        me->SetImmuneToPC(false);
        me->SetReactState(REACT_AGGRESSIVE);
        DoZoneInCombat();
    }

    void Reset() override
    {
        ShimmerRidgeBossAI::Reset();
        ScheduleHealthCheckEvent(60, [this] { CallTrolls(SAY_UNITE); });
        ScheduleHealthCheckEvent(40, [this] { CallTrolls(SAY_WE_CONTROL); });
        ScheduleHealthCheckEvent(20, [this] { CallTrolls(SAY_WE_WILL_BURY); });
    }

    void ScheduleTasks() override
    {
        events.ScheduleEvent(EVENT_BRAND, 5s);
        events.ScheduleEvent(EVENT_SCORN, 8500ms);
        events.ScheduleEvent(EVENT_WISDOM, 20s);
    }

    void JustDied(Unit* killer) override
    {
        Talk(SAY_DEATH);
        ShimmerRidgeBossAI::JustDied(killer);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_BRAND:
                CastAtSomebody(SPELL_HEKIMAS_BRAND, 40.0f);
                events.ScheduleEvent(eventId, 16s);
                break;
            case EVENT_SCORN:
                CastAtSomebody(SPELL_HEKIMAS_SCORN, 60.0f);
                events.ScheduleEvent(eventId, 9s);
                break;
            case EVENT_WISDOM:
                DoCastSelf(SPELL_HEKIMAS_WISDOM);
                events.ScheduleEvent(eventId, 24s);
                break;
            default:
                break;
        }
    }

private:
    static inline Position const TrollsFrom[] =
    {
        { -5160.3f, -244.0f, 435.1f, 3.6f },
        { -5187.4f, -272.0f, 435.2f, 1.0f }
    };

    void CallTrolls(uint8 text)
    {
        Talk(text);
        for (Position const& from : TrollsFrom)
            me->SummonCreature(NPC_HEADHUNTER, from, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10 * IN_MILLISECONDS);
    }
};
}

void AddSC_blood_in_the_snow()
{
    using namespace BloodInTheSnow;

    RegisterBISCreatureAI(npc_bis_frostmane);
    RegisterBISCreatureAI(npc_bis_banner);
    RegisterBISCreatureAI(npc_bis_shimmerweed);
    RegisterBISCreatureAI(npc_bis_dark_iron);
    RegisterBISCreatureAI(npc_bis_moira);
    RegisterBISCreatureAI(npc_bis_bonechiller_barafu);
    RegisterBISCreatureAI(npc_bis_farastu);
    RegisterBISCreatureAI(npc_bis_hekima);
}
