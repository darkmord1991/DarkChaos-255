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
 * Assault on Violet Hold (map 1544): Festerface.
 *
 * Follows boss_festerface.cpp of LegionCore Reforged (GPL-2.0-or-later like its bases).
 *
 *   boss_festerface                    creature 101995
 *   npc_vhl_congealed_goo              creature 102158
 *   npc_vhl_black_bile                 creature 102169
 *
 * DC deltas vs Reforged:
 *   * The goos of a vomit are summoned by the script in the same cone in front of him, three (heroic five). He holds
 *     his direction until it is out; the core would turn him back to the tank at once.
 *   * A goo that is beaten lies still for twelve seconds. When he comes within some yards he eats it; when nobody
 *     brings him there it stands up again, once. For a group of bots it stays down: they would never lead him to it,
 *     and in Reforged a goo could not die at all.
 *   * The puddle of a beaten goo and the aura of the Black Bile are held by the scripts (Legion's areas).
 *   * Heroic: a Black Bile every 50 seconds. Reforged counted his energy up to 100 in the same time.
 *   * The achievement is not ported.
 */

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellInfo.h"
#include "violet_hold_legion_dc.h"

namespace VioletHoldLegion::Festerface
{
enum Texts
{
    SAY_AGGRO                       = 0,
    EMOTE_VOMIT                     = 1,
    SAY_YUM                         = 2,
    SAY_YUM_FIRST                   = 3,
    SAY_DEATH                       = 4,

    EMOTE_GOO_BACK                  = 0,
    EMOTE_BILE_AURA                 = 0
};

enum Spells
{
    SPELL_CONGEALING_VOMIT          = 201598,
    SPELL_YUM                       = 201715,
    SPELL_BLACK_BILE                = 201729,

    SPELL_GREEN_SLIME               = 205156,
    SPELL_FETID_STENCH              = 201476,
    SPELL_RECONGEALING              = 201495,
    SPELL_ICKY_GOO                  = 202266,

    SPELL_NECROTIC_AURA             = 201753
};

enum Events
{
    EVENT_CONGEALING_VOMIT          = 1,
    EVENT_BLACK_BILE,
    EVENT_LOOK_FOR_GOO
};

enum GooData
{
    DATA_IS_DOWN                    = 10,
    ACTION_EATEN                    = 10
};

uint32 const NPC_CONGEALED_GOO      = 102158;

struct boss_festerface : public VHLBossAI
{
    boss_festerface(Creature* creature) : VHLBossAI(creature, DATA_FESTERFACE) { }

    void ResetFight() override
    {
        StopAiming();
    }

    void StartFight(Unit* /*who*/) override
    {
        SayToMap(me, SAY_AGGRO);
        _hasEaten = false;
        events.ScheduleEvent(EVENT_CONGEALING_VOMIT, 4s);
        events.ScheduleEvent(EVENT_LOOK_FOR_GOO, 6s);
        if (IsHeroic())
            events.ScheduleEvent(EVENT_BLACK_BILE, 20s);
    }

    void EndFight() override
    {
        SayToMap(me, SAY_DEATH);
    }

    void OnSpellCast(SpellInfo const* spellInfo) override
    {
        VHLBossAI::OnSpellCast(spellInfo);

        if (spellInfo->Id == SPELL_CONGEALING_VOMIT)
        {
            uint8 const count = IsHeroic() ? 5 : 3;
            for (uint8 i = 0; i < count; ++i)
                me->SummonCreature(NPC_CONGEALED_GOO, me->GetFirstCollisionPosition(
                    frand(8.0f + 4.0f * i, 14.0f + 4.0f * i), frand(-0.35f, 0.35f)));
        }
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_CONGEALING_VOMIT:
                SayToMap(me, EMOTE_VOMIT);
                if (Unit* target = RandomTarget(60.0f))
                {
                    FaceNow(me, me->GetAngle(target));
                    me->SetTarget();
                    me->AddUnitState(UNIT_STATE_ROTATING);
                    _isAiming = true;
                }
                DoCastSelf(SPELL_CONGEALING_VOMIT);
                events.ScheduleEvent(EVENT_CONGEALING_VOMIT, 45s);
                break;
            case EVENT_LOOK_FOR_GOO:
                events.ScheduleEvent(EVENT_LOOK_FOR_GOO, 1s);
                EatGoo();
                break;
            case EVENT_BLACK_BILE:
                DoCastSelf(SPELL_BLACK_BILE);
                events.ScheduleEvent(EVENT_BLACK_BILE, 50s);
                break;
            default:
                break;
        }
    }

    void UpdateAI(uint32 diff) override
    {
        if (!me->HasUnitState(UNIT_STATE_CASTING))
            StopAiming();

        VHLBossAI::UpdateAI(diff);
    }

private:
    void StopAiming()
    {
        if (!_isAiming)
            return;

        _isAiming = false;
        me->ClearUnitState(UNIT_STATE_ROTATING);
        if (Unit* victim = me->GetVictim())
            me->SetTarget(victim->GetGUID());
    }

    void EatGoo()
    {
        for (ObjectGuid const& guid : summons)
        {
            Creature* goo = ObjectAccessor::GetCreature(*me, guid);
            if (!goo || goo->GetEntry() != NPC_CONGEALED_GOO || !goo->IsAlive() || !goo->IsAIEnabled ||
                !goo->AI()->GetData(DATA_IS_DOWN) || !me->IsWithinCombatRange(goo, 4.0f))
                continue;

            SayToMap(me, _hasEaten ? SAY_YUM : SAY_YUM_FIRST);
            _hasEaten = true;
            goo->AI()->DoAction(ACTION_EATEN);
            DoCast(goo, SPELL_YUM);
            return;
        }
    }

    bool _hasEaten = false;
    bool _isAiming = false;
};

struct npc_vhl_congealed_goo : public ScriptedAI
{
    npc_vhl_congealed_goo(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatMovement(false);
    }

    void InitializeAI() override
    {
        ScriptedAI::InitializeAI();
        DoCastSelf(SPELL_GREEN_SLIME, true);
        DoCastSelf(SPELL_FETID_STENCH, true);
    }

    void DoAction(int32 action) override
    {
        // The three seconds of his meal.
        if (action == ACTION_EATEN)
        {
            _isDown = false;
            _down = 0;
            _isEaten = true;
            me->InterruptNonMeleeSpells(true);
            me->DespawnOrUnsummon(3s);
        }
    }

    uint32 GetData(uint32 type) const override
    {
        return type == DATA_IS_DOWN && _isDown ? 1 : 0;
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damagetype*/,
        SpellSchoolMask /*damageSchoolMask*/) override
    {
        if (_isDown || _isEaten)
        {
            damage = 0;
            return;
        }

        if (damage < me->GetHealth() || _hasStoodUp)
            return;

        damage = 0;
        LieDown();
    }

    void UpdateAI(uint32 diff) override
    {
        if (!_isDown)
            return;

        if (_tick <= diff)
        {
            _tick = 500;
            HoldAuraInside(me, 6.0f, SPELL_ICKY_GOO);
        }
        else
            _tick -= diff;

        if (_down > diff)
        {
            _down -= diff;
            return;
        }

        _isDown = false;
        if (IsBotsOnly(me->GetMap()))
        {
            me->DespawnOrUnsummon();
            return;
        }

        _hasStoodUp = true;
        SayToMap(me, EMOTE_GOO_BACK);
        me->RemoveAurasDueToSpell(SPELL_RECONGEALING);
        me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
        me->SetFullHealth();
        DoCastSelf(SPELL_FETID_STENCH, true);
        DoZoneInCombat();
    }

private:
    void LieDown()
    {
        _isDown = true;
        _down = 12000;
        _tick = 0;
        me->RemoveAurasDueToSpell(SPELL_FETID_STENCH);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
        me->CombatStop(true);
        me->SetHealth(1);
        DoCastSelf(SPELL_RECONGEALING, true);
    }

    uint32 _down = 0;
    uint32 _tick = 0;
    bool _isDown = false;
    bool _isEaten = false;
    bool _hasStoodUp = false;
};

// Heroic: nobody near it can be healed while it lives.
struct npc_vhl_black_bile : public ScriptedAI
{
    npc_vhl_black_bile(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatMovement(false);
    }

    void InitializeAI() override
    {
        ScriptedAI::InitializeAI();
        SayToMap(me, EMOTE_BILE_AURA);
    }

    void UpdateAI(uint32 diff) override
    {
        if (_tick > diff)
        {
            _tick -= diff;
            return;
        }

        _tick = 500;
        if (me->IsAlive())
            HoldAuraInside(me, 12.0f, SPELL_NECROTIC_AURA);
    }

private:
    uint32 _tick = 2000;
};
}

void AddSC_boss_festerface_dc()
{
    using namespace VioletHoldLegion;
    using namespace VioletHoldLegion::Festerface;

    RegisterVHLCreatureAI(boss_festerface);
    RegisterVHLCreatureAI(npc_vhl_congealed_goo);
    RegisterVHLCreatureAI(npc_vhl_black_bile);
}
