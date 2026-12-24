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
 * Assault on Violet Hold (map 1544): Fel Lord Betrug.
 *
 * Follows boss_fel_lord_betrug.cpp of LegionCore Reforged (GPL-2.0-or-later like its bases).
 *
 *   boss_fel_lord_betrug               creature 102446
 *   npc_vhl_stasis_crystal             creature 103672
 *
 * DC deltas vs Reforged:
 *   * Mighty Smash throws one player to one of four marks; he lands in front of them. The others stay where they are:
 *     Reforged threw them across the hall.
 *   * The two crystals are enemies the others break. In Legion a player clicks them; bots cannot.
 *   * An execution that is not stopped kills on heroic and Mythic. On normal, and for a group of bots, it takes 80
 *     percent of the player's health.
 *   * The end of an execution comes from his own clock. It cannot leave him passive or a player rooted.
 *   * Heroic: a Seed of Destruction goes off once where its player stands (Reforged: four waves that fly away).
 *   * No dungeon finder call here: his row in instance_encounters ends the finder's run.
 */

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellInfo.h"
#include "violet_hold_legion_dc.h"

namespace VioletHoldLegion::Betrug
{
enum Texts
{
    SAY_ARRIVES                     = 0,
    SAY_AGGRO                       = 1,
    SAY_SMASH                       = 2,
    SAY_EXECUTION                   = 3,
    EMOTE_EXECUTION                 = 4,
    SAY_DEATH                       = 5
};

enum Spells
{
    SPELL_CHAOTIC_ENERGY            = 203619,
    SPELL_FEL_SLASH                 = 203641,
    SPELL_MIGHTY_SMASH              = 202328,
    SPELL_IMPACT                    = 202409,
    SPELL_EXECUTION                 = 202361,
    SPELL_STASIS_CRYSTAL            = 205225,
    SPELL_SEED_OF_DESTRUCTION       = 210879,
    SPELL_WAKE_OF_DESTRUCTION       = 210916
};

enum Events
{
    EVENT_CHAOTIC_ENERGY            = 1,
    EVENT_FEL_SLASH,
    EVENT_MIGHTY_SMASH,
    EVENT_SEED_OF_DESTRUCTION
};

uint32 const NPC_STASIS_CRYSTAL     = 103672;
uint32 const ExecutionTime          = 20000;

struct ExecutionMark
{
    Position Betrug;
    Position Player;
};

std::array<ExecutionMark, 4> const ExecutionMarks =
{{
    { { 4679.24f, 4014.53f, 91.75f, 0.0f  }, { 4684.00f, 4014.80f, 91.75f, 3.14f } },
    { { 4634.82f, 3965.24f, 86.98f, 5.3f  }, { 4638.00f, 3960.50f, 87.00f, 2.16f } },
    { { 4596.65f, 4015.52f, 83.31f, 3.14f }, { 4590.50f, 4015.80f, 83.40f, 0.0f  } },
    { { 4623.35f, 4058.62f, 82.64f, 1.7f  }, { 4622.40f, 4065.50f, 82.64f, 4.85f } }
}};

struct boss_fel_lord_betrug : public VHLBossAI
{
    boss_fel_lord_betrug(Creature* creature) : VHLBossAI(creature, DATA_BETRUG) { }

    // He waits out of sight high above the hall and jumps in.
    void WalkOut() override
    {
        SayToMap(me, SAY_ARRIVES);
        Position const& start = BossPlaces[DATA_BETRUG].Start;
        me->GetMotionMaster()->MoveJump(start, 20.0f, 20.0f, POINT_START_SPOT);
    }

    void ResetFight() override
    {
        FreeVictim();
        if (!IsFree())
            me->SetVisible(false);
    }

    void StartFight(Unit* /*who*/) override
    {
        SayToMap(me, SAY_AGGRO);
        events.ScheduleEvent(EVENT_CHAOTIC_ENERGY, 6s);
        events.ScheduleEvent(EVENT_FEL_SLASH, 12s);
        events.ScheduleEvent(EVENT_MIGHTY_SMASH, 30s);
        if (IsHeroic())
            events.ScheduleEvent(EVENT_SEED_OF_DESTRUCTION, 16s);
    }

    void EndFight() override
    {
        FreeVictim();
        SayToMap(me, SAY_DEATH);
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
        DoZoneInCombat(summon);
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        if (summon->GetEntry() == NPC_STASIS_CRYSTAL && _crystals)
            --_crystals;
    }

    void OnSpellCast(SpellInfo const* spellInfo) override
    {
        VHLBossAI::OnSpellCast(spellInfo);

        if (spellInfo->Id == SPELL_MIGHTY_SMASH)
            Smash();
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id != SPELL_SEED_OF_DESTRUCTION || !target->IsPlayer())
            return;

        ObjectGuid const guid = target->GetGUID();
        scheduler.Schedule(8s, [this, guid](TaskContext /*context*/)
        {
            if (Player* player = ObjectAccessor::GetPlayer(*me, guid))
                if (player->IsAlive())
                    me->CastSpell(player->GetPositionX(), player->GetPositionY(), player->GetPositionZ(),
                        SPELL_WAKE_OF_DESTRUCTION, true);
        });
    }

    void ExecuteEvent(uint32 eventId) override
    {
        // The execution comes first.
        if (_victim)
        {
            events.ScheduleEvent(eventId, 3s);
            return;
        }

        switch (eventId)
        {
            case EVENT_CHAOTIC_ENERGY:
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 60.0f, true))
                    DoCast(target, SPELL_CHAOTIC_ENERGY, true);
                events.ScheduleEvent(EVENT_CHAOTIC_ENERGY, 12s);
                break;
            case EVENT_FEL_SLASH:
                if (Unit* victim = me->GetVictim())
                    FaceNow(me, me->GetAngle(victim));
                DoCastVictim(SPELL_FEL_SLASH);
                events.ScheduleEvent(EVENT_FEL_SLASH, 16s);
                break;
            case EVENT_MIGHTY_SMASH:
                SayToMap(me, SAY_SMASH);
                DoCastSelf(SPELL_MIGHTY_SMASH);
                events.ScheduleEvent(EVENT_MIGHTY_SMASH, 54s);
                break;
            case EVENT_SEED_OF_DESTRUCTION:
                DoCastSelf(SPELL_SEED_OF_DESTRUCTION);
                events.ScheduleEvent(EVENT_SEED_OF_DESTRUCTION, 22s);
                break;
            default:
                break;
        }
    }

    void UpdateAI(uint32 diff) override
    {
        // While he channels neither events nor scheduler run, so the execution has a clock of its own.
        if (_victim && me->IsAlive())
            UpdateExecution(diff);

        VHLBossAI::UpdateAI(diff);
    }

private:
    void Smash()
    {
        Unit* target = RandomTarget(100.0f);
        if (!target)
            return;

        // Not the mark next to him, so that the jump is one.
        uint8 mark = 0;
        do
            mark = urand(0, uint32(ExecutionMarks.size()) - 1);
        while (me->IsWithinDist3d(&ExecutionMarks[mark].Betrug, 15.0f));

        Position const& spot = ExecutionMarks[mark].Player;
        _victim = target->GetGUID();
        _execution = 0;
        _isExecuting = false;
        _crystals = 0;

        target->NearTeleportTo(spot.GetPositionX(), spot.GetPositionY(), spot.GetPositionZ(), spot.GetOrientation());
        if (Aura* root = me->AddAura(SPELL_IMPACT, target))
        {
            root->SetMaxDuration(ExecutionTime + 3000);
            root->SetDuration(ExecutionTime + 3000);
        }

        for (float const side : { -float(M_PI_2), float(M_PI_2) })
        {
            float const angle = spot.GetOrientation() + side;
            if (me->SummonCreature(NPC_STASIS_CRYSTAL, spot.GetPositionX() + 3.5f * std::cos(angle),
                spot.GetPositionY() + 3.5f * std::sin(angle), spot.GetPositionZ() + 0.2f, spot.GetOrientation(),
                TEMPSUMMON_TIMED_DESPAWN, ExecutionTime + 4000))
                ++_crystals;
        }

        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MoveJump(ExecutionMarks[mark].Betrug, 30.0f, 15.0f);
    }

    void UpdateExecution(uint32 diff)
    {
        _execution += diff;
        Player* victim = ObjectAccessor::GetPlayer(*me, _victim);
        if (!victim || !victim->IsAlive() || !me->IsInCombat())
        {
            FreeVictim();
            return;
        }

        if (!_isExecuting)
        {
            if (_execution < 1800)
                return;

            _isExecuting = true;
            SayToMap(me, SAY_EXECUTION);
            SayToMap(me, EMOTE_EXECUTION, victim);
            FaceNow(me, me->GetAngle(victim));
            DoCast(victim, SPELL_EXECUTION);
            return;
        }

        if (!_crystals)
        {
            FreeVictim();
            return;
        }

        if (_execution < ExecutionTime)
            return;

        bool const isDeadly = IsHeroic() && !instance->GetData(DATA_BOTS_ONLY);
        FreeVictim();
        me->HandleEmoteCommand(EMOTE_ONESHOT_ATTACK2HTIGHT);
        if (isDeadly)
            Unit::Kill(me, victim);
        else
            Unit::DealDamage(me, victim, victim->CountPctFromMaxHealth(80), nullptr, SPELL_DIRECT_DAMAGE,
                SPELL_SCHOOL_MASK_SHADOW, nullptr, false);
    }

    void FreeVictim()
    {
        if (!_victim)
            return;

        if (Player* victim = ObjectAccessor::GetPlayer(*me, _victim))
            victim->RemoveAurasDueToSpell(SPELL_IMPACT);

        _victim.Clear();
        _isExecuting = false;
        _crystals = 0;
        summons.DespawnEntry(NPC_STASIS_CRYSTAL);
        me->InterruptNonMeleeSpells(true);
        if (IsFree() && me->IsAlive())
        {
            me->SetReactState(REACT_AGGRESSIVE);
            if (Unit* target = SelectTarget(SelectTargetMethod::MaxThreat, 0, 0.0f, true))
                AttackStart(target);
        }
    }

    ObjectGuid _victim;
    uint32 _execution = 0;
    uint8 _crystals = 0;
    bool _isExecuting = false;
};

struct npc_vhl_stasis_crystal : public ScriptedAI
{
    npc_vhl_stasis_crystal(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatMovement(false);
    }

    void InitializeAI() override
    {
        ScriptedAI::InitializeAI();
        DoCastSelf(SPELL_STASIS_CRYSTAL, true);
    }

    void UpdateAI(uint32 /*diff*/) override { }
};
}

void AddSC_boss_fel_lord_betrug_dc()
{
    using namespace VioletHoldLegion;
    using namespace VioletHoldLegion::Betrug;

    RegisterVHLCreatureAI(boss_fel_lord_betrug);
    RegisterVHLCreatureAI(npc_vhl_stasis_crystal);
}
