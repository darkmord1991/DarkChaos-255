/*
 * This file is part of the AzerothCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

// Mannoroth: he stands in the portal and never leaves his place. Varo'then fights for him, demons come through, and at
// 25 % of his health he is torn back into the Nether.
// The course comes from ArgusCore and Legends-of-Azeroth (GPL version 2 or later), written anew here. Differences on
// purpose: he dies at 25 %, so loot, credit and everything that counts dead bosses work as for everybody else; the
// Debilitators do not protect him; Varo'then's sword comes by itself when he is dead; Tyrande strikes the demons
// whether somebody helps her or not. So nothing in this fight waits for a click or for the right order.

#include "Map.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "TemporarySummon.h"
#include "well_of_eternity.h"
#include <array>

namespace WellOfEternity
{
namespace
{
enum Texts : uint8
{
    SAY_AGGRO                   = 0,
    SAY_DEATH                   = 1,
    SAY_VAROTHEN_SEE            = 2,
    SAY_SARGERAS                = 3,
    SAY_PAIN                    = 4,
    SAY_YOUR_BLOOD              = 5,
    SAY_BURNING_EYES            = 6,
    SAY_KILL                    = 7,
    SAY_DEMONIC                 = 8
};

enum VarothenTexts : uint8
{
    SAY_VAROTHEN_AGGRO          = 0,
    SAY_VAROTHEN_DEATH          = 1,
    SAY_VAROTHEN_KILL           = 2
};

enum IllidanTexts : uint8
{
    SAY_ILLIDAN_SWORD           = 15,
    SAY_ILLIDAN_STILL_CONNECTED = 19
};

enum Events : uint32
{
    EVENT_FIRESTORM             = 1,
    EVENT_DEVASTATOR,
    EVENT_DEBILITATORS,
    EVENT_SWORD,
    EVENT_FLOOD,
    EVENT_TYRANDE_STRIKES,
    EVENT_INFERNO,
    EVENT_WRATH_OF_ELUNE,
    EVENT_GIFT_OF_SARGERAS
};

// ----- numbers to calibrate: normal, heroic and Mythic -----
constexpr uint32 DRAIN_HEALTH                           = 90;       // he takes Varo'then's life, if he still has it
constexpr uint32 FLOOD_HEALTH                           = 85;
constexpr uint32 HOUNDS_UNTIL                           = 70;       // then felguards, then doomguards
constexpr uint32 FELGUARDS_UNTIL                        = 60;
constexpr uint32 INFERNO_HEALTH                         = 50;
constexpr uint32 END_HEALTH                             = 25;       // the portal tears him away

constexpr std::array<Milliseconds, 2> FIRESTORM_NEXT    = { 28s, 22s };
constexpr std::array<uint32, 2> FIRESTORM_COUNT         = { 4, 6 };
constexpr std::array<Milliseconds, 2> DEVASTATOR_NEXT   = { 20s, 15s };
constexpr std::array<uint32, 2> DEVASTATOR_MOST         = { 2, 3 };
constexpr std::array<Milliseconds, 2> FLOOD_NEXT        = { 8s, 7s };
constexpr std::array<uint32, 2> FLOOD_COUNT             = { 2, 3 };
constexpr std::array<uint32, 2> FLOOD_MOST              = { 5, 7 };
constexpr std::array<uint32, 2> INFERNAL_COUNT          = { 2, 3 };
constexpr Milliseconds DEBILITATORS_FIRST               = 45s;
constexpr Milliseconds DEBILITATORS_STAY                = 45s;
constexpr Milliseconds TYRANDE_NEXT                     = 5s;       // she strikes the weakest demon of the flood
constexpr Milliseconds WRATH_AFTER                      = 9s;       // after the infernals have come

constexpr Milliseconds METEOR_MARK                      = 3s;
constexpr float METEOR_RADIUS                           = 5.0f;
constexpr uint32 GROUND_SECONDS                         = 8;        // heroic and Mythic only
constexpr float FIGHT_RANGE                             = 100.0f;   // who is further away has left the fight

Position const varothenPos      = { 3319.67f, -5716.47f, 16.18f, 2.69f };

// Where the demons come out
Position const portalPos        = { 3338.7f, -5699.78f, 13.0f, 4.7f };

std::array<Position, 2> const debilitatorPos =
{{
    { 3295.44f, -5687.23f, 14.19f, 5.74f },
    { 3324.48f, -5694.27f, 13.97f, 3.18f }
}};
}

// 54969 - Mannoroth. He strikes nobody: what hurts is his storm of fire and those who fight for him.
struct boss_mannoroth_woe : public WoeBossAI
{
    boss_mannoroth_woe(Creature* creature) : WoeBossAI(creature, DATA_MANNOROTH, SAY_DEATH)
    {
        me->SetCombatMovement(false);
    }

    void Reset() override
    {
        WoeBossAI::Reset();
        RemoveDifficultyAura(me, SPELL_EMBEDDED_BLADE);
        RemoveAuraFromPlayers(me, SPELL_GIFT_OF_SARGERAS_PLAYER);
        _ground.Clear();
        _flood = false;
    }

    void UpdateAI(uint32 diff) override
    {
        // After a wipe and in a saved instance: his captain stands there again before the next try
        if (IsReady() && me->IsAlive() && !me->IsEngaged())
        {
            _sinceCall += diff;
            if (_sinceCall >= IN_MILLISECONDS)
            {
                _sinceCall = 0;
                CallVarothen();
            }
        }
        WoeBossAI::UpdateAI(diff);
    }

    [[nodiscard]] bool HidesBefore() const override { return false; }
    [[nodiscard]] float GetShowRange() const override { return 60.0f; }

    void Show() override
    {
        bool const brief = IsGroupOfBots(me->GetMap()) || IsKeystoneRunning(me->GetMap());
        CallVarothen();
        Talk(SAY_DEMONIC);
        if (!brief)
            show.Schedule(5s, [this](TaskContext /*context*/)
            {
                Talk(SAY_VAROTHEN_SEE);
            });
        show.Schedule(brief ? 4s : 10s, [this](TaskContext /*context*/)
        {
            GetReady(FIGHT_RANGE);
        });
    }

    void JustEngagedWith(Unit* who) override
    {
        if (!StartEncounter(who))
            return;

        // He stands there and lets the others fight; as long as somebody is in combat with him, the fight goes on
        me->SetReactState(REACT_PASSIVE);
        Talk(SAY_AGGRO);
        CallVarothen();
        if (Creature* varothen = GetVarothen())
        {
            if (varothen->IsAIEnabled)
                varothen->AI()->DoAction(ACTION_ENGAGE);
            instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, varothen, 2);
        }

        events.ScheduleEvent(EVENT_DEVASTATOR, 12s);
        events.ScheduleEvent(EVENT_FIRESTORM, 18s);
        events.ScheduleEvent(EVENT_DEBILITATORS, DEBILITATORS_FIRST);
        ScheduleHealthCheckEvent(DRAIN_HEALTH, [this]
        {
            TakeVarothen();
        });
        ScheduleHealthCheckEvent(FLOOD_HEALTH, [this]
        {
            BeginFlood();
        });
        ScheduleHealthCheckEvent(INFERNO_HEALTH, [this]
        {
            events.CancelEvent(EVENT_FLOOD);
            events.ScheduleEvent(EVENT_INFERNO, 1ms);
        });
        scheduler.Schedule(1s, [this](TaskContext context)
        {
            Watch();
            if (me->IsEngaged())
                context.Repeat();
        });
    }

    // At a quarter of his health the portal breaks and takes him: he dies there, whatever the blow was worth
    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType type, SpellSchoolMask school) override
    {
        WoeBossAI::DamageTaken(attacker, damage, type, school);
        if (!me->IsEngaged() || !me->IsAlive() || !me->HealthBelowPctDamaged(END_HEALTH, damage))
            return;

        // The group has done it, whoever has struck last
        me->LowerPlayerDamageReq(me->GetMaxHealth());
        damage = me->GetHealth();
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        if (Creature* varothen = GetVarothen())
            instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, varothen);
        WoeBossAI::EnterEvadeMode(why);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            Talk(SAY_KILL);
    }

    void JustDied(Unit* killer) override
    {
        if (Creature* varothen = GetVarothen())
            instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, varothen);
        _ground.Clear();

        // It lasts for five minutes and would go with them out of the dungeon
        RemoveAuraFromPlayers(me, SPELL_GIFT_OF_SARGERAS_PLAYER);
        WoeBossAI::JustDied(killer);
        me->DespawnOrUnsummon(10s);
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        if (summon->GetEntry() == NPC_VAROTHEN)
        {
            instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, summon);
            if (!_drained)
                events.ScheduleEvent(EVENT_SWORD, 4s);
        }
        else if (summon->GetEntry() == NPC_DREADLORD_DEBILITATOR && !CountLiving(NPC_DREADLORD_DEBILITATOR))
            Order(instance, DATA_TYRANDE, ACTION_FREE);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        std::size_t const mode = IsHeroic() ? 1 : 0;
        switch (eventId)
        {
            case EVENT_FIRESTORM:
                DoCastSelf(SPELL_FEL_FIRESTORM);
                for (uint32 i = 0; i < FIRESTORM_COUNT[mode]; ++i)
                    DropMeteor(i);
                events.Repeat(FIRESTORM_NEXT[mode]);
                break;
            case EVENT_DEVASTATOR:
                if (CountLiving(NPC_DOOMGUARD_DEVASTATOR) < DEVASTATOR_MOST[mode])
                    CallInvader(NPC_DOOMGUARD_DEVASTATOR, portalPos);
                events.Repeat(DEVASTATOR_NEXT[mode]);
                break;
            case EVENT_DEBILITATORS:
                CallDebilitators();
                break;
            case EVENT_SWORD:
                Talk(SAY_PAIN);
                DoCastSelf(SPELL_EMBEDDED_BLADE, true);
                SayLater(scheduler, instance, 2s, DATA_ILLIDAN_WELL, SAY_ILLIDAN_SWORD);
                break;
            case EVENT_FLOOD:
                SendFlood();
                events.Repeat(FLOOD_NEXT[mode]);
                break;
            case EVENT_TYRANDE_STRIKES:
                StrikeWeakest();
                events.Repeat(TYRANDE_NEXT);
                break;
            case EVENT_INFERNO:
                Talk(SAY_BURNING_EYES);
                DoCastSelf(SPELL_INFERNO);
                for (uint32 i = 0; i < INFERNAL_COUNT[mode]; ++i)
                    DropMeteor(i, NPC_INFERNAL);
                events.ScheduleEvent(EVENT_WRATH_OF_ELUNE, WRATH_AFTER);
                break;
            case EVENT_WRATH_OF_ELUNE:
                Order(instance, DATA_TYRANDE, ACTION_WRATH_OF_ELUNE);
                events.ScheduleEvent(EVENT_GIFT_OF_SARGERAS, 2s);
                break;
            case EVENT_GIFT_OF_SARGERAS:
                SweepDemons();
                Order(instance, DATA_ILLIDAN_WELL, ACTION_GIFT_OF_SARGERAS);
                break;
            default:
                break;
        }
    }

private:
    [[nodiscard]] Creature* GetVarothen() const { return instance->GetCreature(DATA_VAROTHEN); }

    // He belongs to the fight: there is always one before it, and never two
    void CallVarothen()
    {
        Creature* varothen = GetVarothen();
        if (varothen && varothen->IsAlive())
            return;

        _drained = false;
        if (varothen)
            varothen->DespawnOrUnsummon();
        me->SummonCreature(NPC_VAROTHEN, varothenPos, TEMPSUMMON_CORPSE_TIMED_DESPAWN, MINUTE * IN_MILLISECONDS);
    }

    // Once a second
    void Watch()
    {
        _ground.Hurt(me, SPELL_FEL_FLAMES_GROUND, METEOR_RADIUS);
        if (!me->IsEngaged())
            return;

        if (!CheckGroup(me->GetMap(), *me, FIGHT_RANGE).close)
        {
            EnterEvadeMode(EVADE_REASON_NO_HOSTILES);
            return;
        }

        // Those who have lost their enemy look for the next one
        std::vector<Creature*> idle;
        for (ObjectGuid const& guid : summons)
            if (Creature* summon = ObjectAccessor::GetCreature(*me, guid))
                if (summon->IsAlive() && summon->HasReactState(REACT_AGGRESSIVE) && !summon->IsEngaged())
                    idle.push_back(summon);
        for (Creature* summon : idle)
            SetOnNearestPlayer(summon, FIGHT_RANGE);
    }

    [[nodiscard]] uint32 CountLiving(uint32 entry) const
    {
        uint32 count = 0;
        for (ObjectGuid const& guid : summons)
            if (Creature const* summon = ObjectAccessor::GetCreature(*me, guid))
                if (summon->IsAlive() && summon->GetEntry() == entry)
                    ++count;
        return count;
    }

    [[nodiscard]] static bool IsDemonOfTheFlood(uint32 entry)
    {
        return entry == NPC_DOOMGUARD_DEVASTATOR || entry == NPC_DOOMGUARD_DEVASTATOR_FLOOD ||
            entry == NPC_FELHOUND || entry == NPC_FELGUARD || entry == NPC_INFERNAL;
    }

    [[nodiscard]] std::vector<Creature*> GetDemons() const
    {
        std::vector<Creature*> demons;
        for (ObjectGuid const& guid : summons)
            if (Creature* summon = ObjectAccessor::GetCreature(*me, guid))
                if (summon->IsAlive() && (IsDemonOfTheFlood(summon->GetEntry()) ||
                    summon->GetEntry() == NPC_DREADLORD_DEBILITATOR))
                    demons.push_back(summon);
        return demons;
    }

    void CallInvader(uint32 entry, Position const& place)
    {
        Position const spot = GetGroundPoint(me, place, frand(0.0f, 2.0f * float(M_PI)), 4.0f);
        if (Creature* look = CallDummy(me, spot, 3s))
            look->CastSpell(look, SPELL_NETHER_PORTAL, true);
        me->SummonCreature(entry, spot, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5 * IN_MILLISECONDS);
    }

    // ----- fire from the sky: everybody first, then places around them -----
    void DropMeteor(uint32 index, uint32 infernal = 0)
    {
        Player const* target = SelectRandomPlayer(me, FIGHT_RANGE);
        if (!target)
            return;

        // One of them comes down on somebody, the others anywhere near
        Position const place = GetGroundPoint(me, *target, frand(0.0f, 2.0f * float(M_PI)),
            index ? frand(3.0f, 14.0f) : 0.0f);
        Creature* mark = CallDummy(me, place, METEOR_MARK + 1500ms);
        if (!mark)
            return;

        mark->CastSpell(mark, SPELL_GROUND_MARK, true);
        scheduler.Schedule(METEOR_MARK - 800ms, [this, guid = mark->GetGUID()](TaskContext /*context*/)
        {
            if (Creature* sender = ObjectAccessor::GetCreature(*me, guid))
                sender->CastSpell(sender, SPELL_FEL_METEOR, true);
        });
        scheduler.Schedule(METEOR_MARK, [this, place, infernal](TaskContext /*context*/)
        {
            HitPlayers(me, SPELL_FIRESTORM_FLAMES, [&place](Player const* player)
            {
                return IsOnSpot(*player, place, METEOR_RADIUS);
            });

            // It may have killed the last one, and then nothing is left behind for the next try
            if (!me->IsEngaged())
                return;

            if (infernal)
                me->SummonCreature(infernal, place, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5 * IN_MILLISECONDS);
            else if (IsHeroic())
            {
                _ground.Add(place, GROUND_SECONDS);
                if (Creature* flames = me->SummonCreature(NPC_FIRESTORM_FLAMES, place, TEMPSUMMON_TIMED_DESPAWN,
                    GROUND_SECONDS * IN_MILLISECONDS))
                    flames->CastSpell(flames, SPELL_FIRESTORM_GROUND_LOOK, true);
            }
        });
    }

    // ----- they hold Tyrande: she does not shoot until they are dead or tired -----
    void CallDebilitators()
    {
        if (_flood)
            return;

        for (Position const& pos : debilitatorPos)
            me->SummonCreature(NPC_DREADLORD_DEBILITATOR, pos, TEMPSUMMON_CORPSE_TIMED_DESPAWN,
                5 * IN_MILLISECONDS);
        Order(instance, DATA_TYRANDE, ACTION_BIND);
        scheduler.Schedule(DEBILITATORS_STAY, [this](TaskContext /*context*/)
        {
            SendDebilitatorsAway();
        });
    }

    void SendDebilitatorsAway()
    {
        summons.DespawnEntry(NPC_DREADLORD_DEBILITATOR);
        Order(instance, DATA_TYRANDE, ACTION_FREE);
    }

    // ----- Varo'then has not died in time: his master takes his life, and there is no sword -----
    void TakeVarothen()
    {
        Creature* varothen = GetVarothen();
        if (!varothen || !varothen->IsAlive())
            return;

        _drained = true;
        Talk(SAY_YOUR_BLOOD);
        me->CastStop();
        DoCast(varothen, SPELL_FEL_DRAIN);
        scheduler.Schedule(3s, [this](TaskContext /*context*/)
        {
            Creature* victim = GetVarothen();
            if (victim && victim->IsAlive())
                victim->KillSelf();
        });
    }

    // ----- the portal opens wide -----
    void BeginFlood()
    {
        _flood = true;
        events.CancelEvent(EVENT_DEVASTATOR);
        events.CancelEvent(EVENT_DEBILITATORS);
        SendDebilitatorsAway();
        Talk(SAY_SARGERAS);
        if (Creature* tear = me->SummonCreature(NPC_WOE_DUMMY, portalPos, TEMPSUMMON_MANUAL_DESPAWN))
        {
            tear->CastSpell(tear, SPELL_NETHER_TEAR, true);
            _tearGUID = tear->GetGUID();
        }

        events.ScheduleEvent(EVENT_FLOOD, 3s);
        events.ScheduleEvent(EVENT_TYRANDE_STRIKES, 12s);
        SayLater(scheduler, instance, 5s, DATA_ILLIDAN_WELL, SAY_ILLIDAN_STILL_CONNECTED);
        scheduler.Schedule(10s, [this](TaskContext /*context*/)
        {
            Order(instance, DATA_TYRANDE, ACTION_HAND_OF_ELUNE);
        });
    }

    void SendFlood()
    {
        std::size_t const mode = IsHeroic() ? 1 : 0;
        uint32 const entry = me->HealthAbovePct(HOUNDS_UNTIL) ? NPC_FELHOUND :
            me->HealthAbovePct(FELGUARDS_UNTIL) ? NPC_FELGUARD : NPC_DOOMGUARD_DEVASTATOR_FLOOD;
        std::size_t living = GetDemons().size();
        for (uint32 i = 0; i < FLOOD_COUNT[mode] && living < FLOOD_MOST[mode]; ++i, ++living)
            CallInvader(entry, portalPos);
    }

    void StrikeWeakest()
    {
        Creature* tyrande = instance->GetCreature(DATA_TYRANDE);
        if (!tyrande)
            return;

        Creature* weakest = nullptr;
        for (Creature* demon : GetDemons())
            if (demon->GetEntry() != NPC_INFERNAL && (!weakest || demon->GetHealth() < weakest->GetHealth()))
                weakest = demon;
        if (weakest)
            Strike(tyrande, weakest);
    }

    static void Strike(Creature* tyrande, Creature* demon)
    {
        tyrande->CastSpell(demon, SPELL_WRATH_OF_ELUNE, true);
        demon->m_Events.AddEventAtOffset([demon]
        {
            if (demon->IsAlive())
                demon->KillSelf();
        }, 500ms);
    }

    // Tyrande's last arrow is moonlight: every demon dies, and the portal shuts behind them
    void SweepDemons()
    {
        events.CancelEvent(EVENT_TYRANDE_STRIKES);
        events.CancelEvent(EVENT_FLOOD);
        if (Creature* tear = ObjectAccessor::GetCreature(*me, _tearGUID))
            tear->DespawnOrUnsummon();

        Creature* tyrande = instance->GetCreature(DATA_TYRANDE);
        for (Creature* demon : GetDemons())
        {
            if (tyrande)
                Strike(tyrande, demon);
            else
                demon->KillSelf();
        }
    }

    HarmfulGround _ground;
    ObjectGuid _tearGUID;
    uint32 _sinceCall = 0;
    bool _flood = false;
    bool _drained = false;
};

// 55419 - Captain Varo'then: he waits beside his master until the fight begins
struct npc_woe_varothen : public ScriptedAI
{
    explicit npc_woe_varothen(Creature* creature) : ScriptedAI(creature) { }

    void InitializeAI() override
    {
        SetWaiting(true);
        ScriptedAI::InitializeAI();
    }

    void Reset() override
    {
        scheduler.CancelAll();
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_ENGAGE)
            return;

        SetWaiting(false);
        SetOnNearestPlayer(me, FIGHT_RANGE);
    }

    [[nodiscard]] bool CanAIAttack(Unit const* target) const override
    {
        return !target->IsCreature() || target->GetFaction() != FACTION_COMPANION;
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        if (!_spoken)
            Talk(SAY_VAROTHEN_AGGRO);
        _spoken = true;
        scheduler.CancelAll();
        scheduler.Schedule(3s, 7s, [this](TaskContext context)
        {
            DoCastVictim(SPELL_MAGISTRIKE);
            context.Repeat(10s, 15s);
        });
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            Talk(SAY_VAROTHEN_KILL);
    }

    void JustDied(Unit* /*killer*/) override { Talk(SAY_VAROTHEN_DEATH); }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        scheduler.Update(diff);
        DoMeleeAttackIfReady();
    }

private:
    void SetWaiting(bool waits)
    {
        if (waits)
            me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        else
            me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        me->SetImmuneToAll(waits);
        me->SetReactState(waits ? REACT_PASSIVE : REACT_AGGRESSIVE);
    }

    bool _spoken = false;
};

// 55739, 57410, 56001, 56002, 56036 - demons that come through the portal or fall from the sky
struct npc_woe_invader : public ScriptedAI
{
    explicit npc_woe_invader(Creature* creature) : ScriptedAI(creature) { }

    void InitializeAI() override
    {
        ScriptedAI::InitializeAI();
        scheduler.Schedule(1s, [this](TaskContext /*context*/)
        {
            SetOnNearestPlayer(me, FIGHT_RANGE);
        });
        if (me->GetEntry() == NPC_INFERNAL)
            scheduler.Schedule(4s, [this](TaskContext context)
            {
                if (me->GetVictim() && me->IsWithinMeleeRange(me->GetVictim()))
                    DoCastSelf(SPELL_FEL_FIRE_NOVA);
                context.Repeat(5s);
            });
    }

    [[nodiscard]] bool CanAIAttack(Unit const* target) const override
    {
        return !target->IsCreature() || target->GetFaction() != FACTION_COMPANION;
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
        if (UpdateVictim())
            DoMeleeAttackIfReady();
    }
};

// 55762 - Dreadlord Debilitator: all he does is to hold Tyrande
struct npc_woe_debilitator : public ScriptedAI
{
    explicit npc_woe_debilitator(Creature* creature) : ScriptedAI(creature) { }

    void InitializeAI() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetControlled(true, UNIT_STATE_ROOT);
        scheduler.Schedule(1s, [this](TaskContext context)
        {
            // In combat, so that bots see him as an enemy
            for (Player* player : GetPlayers(me, FIGHT_RANGE))
                me->EngageWithTarget(player);

            InstanceScript* instance = me->GetInstanceScript();
            Creature* tyrande = instance ? instance->GetCreature(DATA_TYRANDE) : nullptr;
            if (tyrande && !me->IsNonMeleeSpellCast(false))
                DoCast(tyrande, SPELL_DEBILITATING_FLAY);
            context.Repeat(3s);
        });
    }

    // The boss sends him away; as long as he is there, he stays at his place
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override { scheduler.Update(diff); }
};
}

void AddSC_boss_mannoroth_woe()
{
    using namespace WellOfEternity;
    RegisterWellOfEternityCreatureAI(boss_mannoroth_woe);
    RegisterWellOfEternityCreatureAI(npc_woe_varothen);
    RegisterWellOfEternityCreatureAI(npc_woe_invader);
    RegisterWellOfEternityCreatureAI(npc_woe_debilitator);
}
