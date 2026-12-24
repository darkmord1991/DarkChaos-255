/*
 * Antorus, the Burning Throne - Garothi Worldbreaker
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/AntorusTheBurningThrone/boss_worldbreaker.cpp at 9fa16d1ff).
 * LegionCore is GPL-2.0-or-later.
 *
 *   boss_garothi_worldbreaker          creature 122450
 *   npc_antorus_worldbreaker_weapon    creature 122773, 122778
 *   npc_antorus_annihilator            creature 123398
 *   spell_antorus_eradication          spell 244969
 *   spell_antorus_look                 spell 244761
 *   spell_antorus_spare_30             spell 244532, 244449, 245810
 *
 * The Fel Reaver does not move. It fires one of its two cannons at a time: Annihilation (missiles that somebody has to
 * catch, or everybody is hit) and Decimation (marked players carry the blast away from the others). At 60 and 20
 * percent (heroic 65 and 35) it powers up its Apocalypse Drive for 30 seconds and cannot be harmed: the raid destroys
 * one of the cannons in that time, or dies. After that it smashes the ground; the further away, the less it hurts.
 *
 * DC deltas vs LegionCore:
 *   * The cannons are not passengers. They wait hidden at its sides and come out for the time of the Apocalypse Drive.
 *   * The missiles of the Annihilation and the lines of Surging Fel are worked out by the script. One free bot for
 *     each missile counts as catching it if no player does.
 *   * Bots lose at most a part of their health to what a player has to walk out of.
 *   * The Mythic form (haywire cannons, Luring Destruction) is not ported.
 */

#include "antorus_dc.h"

using namespace Antorus;
using namespace DCAntorus;

namespace
{
enum GarothiSpells
{
    SPELL_LANDING               = 246256,
    SPELL_HOVER                 = 257955,
    SPELL_CARNAGE               = 244106,

    SPELL_FEL_BOMBARDMENT_MARK  = 246220,
    SPELL_FEL_BOMBARDMENT       = 244533,       // the missile, hits with 244532
    SPELL_FEL_BOMBARDMENT_HIT   = 244532,

    SPELL_ANNIHILATION_CIRCLE   = 244799,       // look
    SPELL_ANNIHILATION_MISSILE  = 244758,
    SPELL_ANNIHILATION          = 244761,
    SPELL_ANNIHILATION_RAID     = 244762,

    SPELL_DECIMATION_MARK       = 244410,
    SPELL_DECIMATION            = 244448,       // the missile, hits with 244449
    SPELL_DECIMATION_HIT        = 244449,

    SPELL_APOCALYPSE_DRIVE      = 244152,
    SPELL_APOCALYPSE_DRIVE_CAST = 240277,
    SPELL_APOCALYPSE_DRIVE_TICK = 253300,
    SPELL_EMPOWERED             = 245237,
    SPELL_ERADICATION           = 244969,
    SPELL_SEARING_BARRAGE       = 244400,
    SPELL_ANNIHILATOR_EJECT     = 245527,
    SPELL_DECIMATOR_EJECT       = 245515,

    SPELL_SURGING_FEL           = 246663,       // heroic
    SPELL_SURGING_FEL_LOOK      = 249970,

    // The Annihilator of Kin'garoth, who comes first
    SPELL_ANNIHILATOR_CAST      = 245807,
    SPELL_ANNIHILATOR_MISSILE   = 245809,       // hits with 245810
    SPELL_ANNIHILATOR_HIT       = 245810
};

enum GarothiTexts
{
    SAY_AGGRO                   = 0,
    SAY_ANNIHILATION            = 1,
    SAY_DECIMATION              = 2,
    SAY_WARN_DECIMATION         = 3,
    SAY_WARN_APOCALYPSE_DRIVE   = 4,
    SAY_APOCALYPSE_DRIVE        = 5,
    SAY_WARN_ERADICATION        = 6,
    SAY_ERADICATION             = 7,
    SAY_DEATH                   = 8
};

enum GarothiEvents
{
    EVENT_FEL_BOMBARDMENT       = 1,
    EVENT_CANNON,
    EVENT_ERADICATION,
    EVENT_CHECK_MELEE,
    EVENT_SEARING_BARRAGE,
    EVENT_SURGING_FEL,
    EVENT_DRIVE_TICK,
    EVENT_ANNIHILATOR
};

uint32 const NPC_ANNIHILATOR_OF_KINGAROTH = 123398;

float const ArenaRadius         = 95.0f;
float const CatchRadius         = 4.0f;
float const LineLength          = 90.0f;
float const LineLookLength      = 124.0f;       // how long the picture of the stripe is
float const LineHalfWidth       = 7.5f;
float const LineAngle           = 4.57f;

Position const ArenaCenter      = { -3300.20f, 9772.24f, -63.35f };
Position const AnnihilatorPos   = { -3299.45f, 9791.80f, -63.48f, 4.55f };
Position const SurgingPos[5]    =
{
    { -3322.0f, 9810.8f, -64.84f, LineAngle }, { -3307.0f, 9810.8f, -63.85f, LineAngle },
    { -3292.0f, 9810.8f, -64.07f, LineAngle }, { -3277.0f, 9810.8f, -63.68f, LineAngle },
    { -3262.0f, 9810.8f, -63.93f, LineAngle }
};
}

// 122450 - Garothi Worldbreaker
struct boss_garothi_worldbreaker : public AntorusBossAI
{
    boss_garothi_worldbreaker(Creature* creature) :
        AntorusBossAI(creature, DATA_GAROTHI_WORLDBREAKER, ArenaCenter, ArenaRadius)
    {
        me->SetCombatMovement(false);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_IMMUNE_TO_PC);
    }

    void Reset() override
    {
        AntorusBossAI::Reset();
        _drives = 0;
        _isDriving = false;
        _isAnnihilatorNext = urand(0, 1) != 0;
        _lostWeapon = 0;
        me->SetReactState(REACT_AGGRESSIVE);
        if (_isAwake)
            me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_IMMUNE_TO_PC);

        if (_isAwake)
            for (uint32 entry : { NPC_WORLDBREAKER_ANNIHILATOR, NPC_WORLDBREAKER_DECIMATOR })
            {
                float const side = entry == NPC_WORLDBREAKER_ANNIHILATOR ? -1.0f : 1.0f;
                Position const& home = me->GetHomePosition();
                if (Creature* weapon = me->SummonCreature(entry, PointFrom(home, 16.0f, home.GetOrientation() + side),
                    TEMPSUMMON_MANUAL_DESPAWN))
                    SetShown(weapon, false);
            }
    }

    // One of Kin'garoth's machines comes down first; the Worldbreaker takes part once it is destroyed.
    void MoveInLineOfSight(Unit* who) override
    {
        if (_isAwake)
        {
            AntorusBossAI::MoveInLineOfSight(who);
            return;
        }

        Player* player = who->ToPlayer();
        if (!player || player->IsGameMaster() || !me->IsWithinDist(player, 80.0f)
            || me->GetMap()->GetCreature(_annihilator))
            return;

        if (Creature* annihilator = me->SummonCreature(NPC_ANNIHILATOR_OF_KINGAROTH, AnnihilatorPos,
            TEMPSUMMON_CORPSE_TIMED_DESPAWN, 30 * IN_MILLISECONDS))
        {
            _annihilator = annihilator->GetGUID();
            annihilator->CastSpell(annihilator, SPELL_HOVER, true);
        }
        else
            Awake();
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        if (summon->GetEntry() == NPC_ANNIHILATOR_OF_KINGAROTH)
            Awake();
    }

    void DoAction(int32 action) override
    {
        // One of the two cannons is destroyed (ACTION_1: the Annihilator, ACTION_2: the Decimator)
        if (!_isDriving || (action != ACTION_1 && action != ACTION_2))
            return;

        // The next one to fall is the other: from here on it fires what it has left.
        _lostWeapon = action == ACTION_1 ? uint32(NPC_WORLDBREAKER_ANNIHILATOR) : uint32(NPC_WORLDBREAKER_DECIMATOR);
        DoCastSelf(action == ACTION_1 ? SPELL_ANNIHILATOR_EJECT : SPELL_DECIMATOR_EJECT, true);
        me->InterruptNonMeleeSpells(false);
        EndDrive();
        events.ScheduleEvent(EVENT_ERADICATION, 4s);
    }

    void JustEngagedWith(Unit* who) override
    {
        AntorusBossAI::JustEngagedWith(who);
        DCPandaria::SayIfText(me, SAY_AGGRO);
        ScheduleAttacks(8500ms, 9500ms);
    }

    void JustDied(Unit* killer) override
    {
        DCPandaria::SayIfText(me, SAY_DEATH);
        AntorusBossAI::JustDied(killer);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType type, SpellSchoolMask school) override
    {
        AntorusBossAI::DamageTaken(attacker, damage, type, school);
        if (_isDriving)
        {
            damage = 0;
            return;
        }

        uint8 const first = IsHeroic() ? 65 : 60;
        uint8 const second = IsHeroic() ? 35 : 20;
        if (_drives < 2 && IsFighting() && me->HealthBelowPctDamaged(_drives ? second : first, damage))
            StartDrive();
    }

    void UpdateAI(uint32 diff) override
    {
        if (!RunFight(diff))
            return;

        // The drive does not stop what happens around it.
        if (_isDriving)
        {
            _driveTime += diff;
            while (uint32 eventId = events.ExecuteEvent())
                ExecuteEvent(eventId);

            // The cast runs 30 seconds; when it is gone without a destroyed cannon it has gone off.
            if (_isDriving && _driveTime >= DriveLength + 500)
                FinishDrive();
            return;
        }

        RunEvents();
        if (!me->HasUnitState(UNIT_STATE_CASTING) && me->IsWithinMeleeRange(me->GetVictim()))
            DoMeleeAttackIfReady();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_FEL_BOMBARDMENT:
                Bombardment();
                events.Repeat(20s);
                break;
            case EVENT_CANNON:
                FireCannon();
                events.Repeat(16s);
                break;
            case EVENT_ERADICATION:
                Empower();
                DCPandaria::SayIfText(me, SAY_WARN_ERADICATION);
                DCPandaria::SayIfText(me, SAY_ERADICATION);
                DoCastSelf(SPELL_ERADICATION);
                ScheduleAttacks(14s, 16s);
                break;
            case EVENT_CHECK_MELEE:
                if (!me->IsWithinMeleeRange(me->GetVictim()) && !TurnToSomebodyInReach(me, me->GetPosition(), 40.0f))
                    DoCastSelf(SPELL_CARNAGE);
                events.Repeat(3s);
                break;
            case EVENT_SEARING_BARRAGE:
                for (Player* player : PickVictims(me, ArenaRadius, OnePer(me->GetMap(), 5)))
                    me->CastSpell(player, SPELL_SEARING_BARRAGE, true);
                events.Repeat(2s);
                break;
            case EVENT_SURGING_FEL:
                SurgeFel();
                events.Repeat(10s);
                break;
            case EVENT_DRIVE_TICK:
                DoCastSelf(SPELL_APOCALYPSE_DRIVE_TICK, true);
                events.Repeat(4s);
                break;
            default:
                break;
        }
    }

protected:
    void CleanUp() override
    {
        _isDriving = false;
        for (uint32 aura : { SPELL_FEL_BOMBARDMENT_MARK, SPELL_DECIMATION_MARK })
            RemoveAuraFromPlayers(me, aura);
    }

private:
    static uint32 constexpr DriveLength = 30 * IN_MILLISECONDS;

    void Awake()
    {
        _isAwake = true;
        DoCastSelf(SPELL_LANDING, true);
        Reset();
        DoZoneInCombat(me, 100.0f);
    }

    void ScheduleAttacks(Milliseconds cannon, Milliseconds bombardment)
    {
        events.ScheduleEvent(EVENT_CANNON, cannon);
        events.ScheduleEvent(EVENT_FEL_BOMBARDMENT, bombardment);
        events.ScheduleEvent(EVENT_CHECK_MELEE, 6s);
        if (_drives)
            events.ScheduleEvent(EVENT_SEARING_BARRAGE, 2s);
    }

    // After 7 seconds five missiles in a row at whoever has the mark, wherever it is by then.
    void Bombardment()
    {
        Unit* victim = me->GetVictim();
        if (!victim)
            return;

        me->CastSpell(victim, SPELL_FEL_BOMBARDMENT_MARK, true);
        ObjectGuid const guid = victim->GetGUID();
        for (uint8 i = 1; i <= 5; ++i)
            scheduler.Schedule(Seconds(7 + i), [this, guid](TaskContext /*context*/)
            {
                if (Player* player = ObjectAccessor::GetPlayer(*me, guid))
                    if (player->IsAlive() && me->IsWithinDist(player, ArenaRadius))
                        me->CastSpell(player, SPELL_FEL_BOMBARDMENT, true);
            });
    }

    void FireCannon()
    {
        bool const isAnnihilation = _lostWeapon ? _lostWeapon == NPC_WORLDBREAKER_DECIMATOR : _isAnnihilatorNext;
        _isAnnihilatorNext = !_isAnnihilatorNext;
        if (isAnnihilation)
            Annihilate();
        else
            Decimate();
    }

    // The cannon that is left alone fires half as much again.
    std::size_t CannonShots() const
    {
        std::size_t const count = OnePer(me->GetMap(), 10, 1, 3) + (IsHeroic() ? 2 : 0);
        return _lostWeapon ? count + (count + 1) / 2 : count;
    }

    void Annihilate()
    {
        DCPandaria::SayIfText(me, SAY_ANNIHILATION);
        std::size_t const count = CannonShots();
        float const first = RandomAngle();
        std::vector<Position> places;
        for (std::size_t i = 0; i < count; ++i)
        {
            Position const place = PointFrom(ArenaCenter, frand(10.0f, 26.0f), first + 2.0f * float(M_PI) * i / count);
            places.push_back(place);
            PlaceMark(me, place, 6s, SPELL_ANNIHILATION_CIRCLE);
        }

        scheduler.Schedule(6s, [this, places](TaskContext /*context*/)
        {
            for (Position const& place : places)
                me->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(),
                    SPELL_ANNIHILATION_MISSILE, true);
            CatchMissiles(me, Fighters(), places, CatchRadius, SPELL_ANNIHILATION, SPELL_ANNIHILATION_RAID, true);
        });
    }

    void Decimate()
    {
        DCPandaria::SayIfText(me, SAY_DECIMATION);
        for (Player* player : PickVictims(me, ArenaRadius, CannonShots()))
        {
            DCPandaria::SayIfText(me, SAY_WARN_DECIMATION, player);
            MarkThen(player, SPELL_DECIMATION_MARK, 5s, [this](Player* target)
            {
                me->CastSpell(target, SPELL_DECIMATION, true);
            });
        }
    }

    void Empower()
    {
        DoCastSelf(SPELL_EMPOWERED, true);
    }

    void StartDrive()
    {
        ++_drives;
        _isDriving = true;
        _driveTime = 0;
        events.Reset();
        scheduler.CancelAll();
        me->InterruptNonMeleeSpells(false);
        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
        FaceNow(me, me->GetHomePosition().GetOrientation());
        DCPandaria::SayIfText(me, SAY_WARN_APOCALYPSE_DRIVE);
        DCPandaria::SayIfText(me, SAY_APOCALYPSE_DRIVE);
        DoCastSelf(SPELL_APOCALYPSE_DRIVE, true);
        DoCastSelf(SPELL_APOCALYPSE_DRIVE_CAST, true);
        for (uint32 entry : { NPC_WORLDBREAKER_ANNIHILATOR, NPC_WORLDBREAKER_DECIMATOR })
            ForEachSummon(entry, [](Creature* weapon) { SendAction(weapon, ACTION_START); });

        events.ScheduleEvent(EVENT_DRIVE_TICK, 4s);
        if (IsHeroic())
            events.ScheduleEvent(EVENT_SURGING_FEL, 5s);
    }

    void EndDrive()
    {
        _isDriving = false;
        events.Reset();
        RemoveAuraFor(me, SPELL_APOCALYPSE_DRIVE);
        me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
        me->SetReactState(REACT_AGGRESSIVE);
        for (uint32 entry : { NPC_WORLDBREAKER_ANNIHILATOR, NPC_WORLDBREAKER_DECIMATOR })
            ForEachSummon(entry, [](Creature* weapon) { SendAction(weapon, ACTION_STOP); });
    }

    // No cannon fell in time: everybody is hit with all it has.
    void FinishDrive()
    {
        EndDrive();
        for (Player* player : Fighters())
            StrikeSparing(me, player, SPELL_APOCALYPSE_DRIVE_CAST, 75);
        Empower();
        ScheduleAttacks(12s, 14s);
    }

    // Heroic: a stripe of fel over the whole field that burns whoever still stands in it four seconds later.
    void SurgeFel()
    {
        uint8 const line = urand(0, 4);
        if (Creature* stripe = PlaceMark(me, SurgingPos[line], 4500ms, SPELL_SURGING_FEL_LOOK))
            stripe->SetObjectScale(LineLength / LineLookLength);

        scheduler.Schedule(4s, [this, line](TaskContext /*context*/)
        {
            for (Player* player : Fighters())
                if (DistanceToRay(SurgingPos[line], LineAngle, player->GetPosition()) <= LineHalfWidth)
                    StrikeSparing(me, player, SPELL_SURGING_FEL, 30);
        });
    }

    ObjectGuid _annihilator;
    uint32 _lostWeapon = 0;
    uint32 _driveTime = 0;
    uint8 _drives = 0;
    bool _isAwake = false;
    bool _isDriving = false;
    bool _isAnnihilatorNext = false;
};

// 122773 - Decimator, 122778 - Annihilator: the cannons of the Worldbreaker, to be hit only during the Apocalypse Drive
struct npc_antorus_worldbreaker_weapon : public ScriptedAI
{
    npc_antorus_worldbreaker_weapon(Creature* creature) : ScriptedAI(creature)
    {
        me->SetCombatMovement(false);
        me->SetReactState(REACT_PASSIVE);
        MakeSteadfast(me);
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_START:
                if (_isDestroyed)
                    return;
                SetShown(me, true);
                me->SetFullHealth();
                me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_IMMUNE_TO_PC);
                DoZoneInCombat(me, 100.0f);
                break;
            case ACTION_STOP:
                me->CombatStop(true);
                me->GetThreatMgr().ClearAllThreat();
                SetShown(me, false);
                break;
            default:
                break;
        }
    }

    // It is not a kill: no corpse, no experience, and the boss goes on without it.
    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/) override
    {
        if (damage < me->GetHealth())
            return;

        damage = 0;
        if (_isDestroyed)
            return;

        _isDestroyed = true;
        bool const isAnnihilator = me->GetEntry() == NPC_WORLDBREAKER_ANNIHILATOR;
        if (TempSummon* summon = me->ToTempSummon())
            if (Unit* boss = summon->GetSummonerUnit())
                SendAction(boss->ToCreature(), isAnnihilator ? ACTION_1 : ACTION_2);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }
    void UpdateAI(uint32 /*diff*/) override { }

private:
    bool _isDestroyed = false;
};

// 123398 - Annihilator of Kin'garoth: comes down in front of the Worldbreaker
struct npc_antorus_annihilator : public ScriptedAI
{
    npc_antorus_annihilator(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UNIT_FLAG_IMMUNE_TO_PC);
    }

    void Reset() override
    {
        _events.Reset();
        _landing = _hasLanded ? 0 : 3000;
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _events.ScheduleEvent(EVENT_ANNIHILATOR, 15s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (_landing)
        {
            if (_landing > diff)
            {
                _landing -= diff;
                return;
            }

            _landing = 0;
            _hasLanded = true;
            me->RemoveAurasDueToSpell(SPELL_HOVER);
            me->RemoveUnitFlag(UNIT_FLAG_IMMUNE_TO_PC);
            me->SetReactState(REACT_AGGRESSIVE);
            DoZoneInCombat(me, 90.0f);
        }

        if (!UpdateVictim())
            return;

        _events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (_events.ExecuteEvent() == EVENT_ANNIHILATOR)
        {
            DoCastSelf(SPELL_ANNIHILATOR_CAST);
            for (Player* player : PickVictims(me, 60.0f, 3))
            {
                Position const place = player->GetPosition();
                PlaceMark(me, place, 5s, SPELL_ANNIHILATION_CIRCLE);
                me->m_Events.AddEventAtOffset([this, place]()
                {
                    if (me->IsAlive())
                        me->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(),
                            SPELL_ANNIHILATOR_MISSILE, true);
                }, 5s);
            }
            _events.ScheduleEvent(EVENT_ANNIHILATOR, 21s);
            return;
        }

        DoMeleeAttackIfReady();
    }

private:
    EventMap _events;
    uint32 _landing = 0;
    bool _hasLanded = false;
};

// 244969 - Eradication: weaker with every yard; next to nothing at the edge of the field
class spell_antorus_eradication : public SpellScript
{
    PrepareSpellScript(spell_antorus_eradication);

    void Weaken()
    {
        Unit* target = GetHitUnit();
        if (!target)
            return;

        float const distance = std::min(GetCaster()->GetExactDist2d(target) * 1.5f, 90.0f);
        SetHitDamage(SpareBot(target, int32(GetHitDamage() * (100.0f - distance) / 100.0f), 40));
    }

    void Register() override
    {
        OnHit += SpellHitFn(spell_antorus_eradication::Weaken);
    }
};

void AddSC_boss_garothi_worldbreaker_dc()
{
    RegisterAntorusCreatureAI(boss_garothi_worldbreaker);
    RegisterAntorusCreatureAI(npc_antorus_worldbreaker_weapon);
    RegisterAntorusCreatureAI(npc_antorus_annihilator);
    RegisterSpellScript(spell_antorus_eradication);
}
