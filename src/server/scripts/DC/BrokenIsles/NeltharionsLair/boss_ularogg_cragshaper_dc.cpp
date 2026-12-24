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
 * Neltharion's Lair (map 1458): Ularogg Cragshaper.
 *
 * Follows boss_ularogg_cragshaper.cpp of LegionCore Reforged and, for the places of the idols, HavenCore (both
 * GPL-2.0-or-later like TrinityCore, on which they rest).
 *
 *   boss_ularogg_cragshaper_dc         creature 91004
 *   npc_nl_bellowing_idol              creature 98081
 *   npc_nl_mountain_idol               creature 100818
 *
 * DC deltas vs Reforged:
 *   * Strike of the Mountain: an invisible helper carries the look of the four hands; after a second and a half
 *     whoever still stands there is thrown up, once.
 *   * Stance of the Mountain: the script summons and moves the idols (the spells of Legion find their places by
 *     conditions). Three idols, five on Heroic. When the one he hides in falls, or after forty seconds, he comes out
 *     and the others break. Reforged waited for the right one for ever.
 *   * In the stance nobody can choose or hurt him, but he stays in the fight: with "immune to players" the core would
 *     take the whole group off his list and send him home.
 */

#include "Containers.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellInfo.h"
#include "neltharions_lair_dc.h"

namespace NeltharionsLair::Ularogg
{
enum Texts
{
    SAY_AGGRO                       = 0,
    EMOTE_STANCE                    = 1,
    SAY_DEATH                       = 3
};

enum Spells
{
    SPELL_SUNDER                    = 198496,
    SPELL_STRIKE_OF_THE_MOUNTAIN    = 198428,
    SPELL_STRIKE_HANDS              = 216292,
    SPELL_STRIKE_DAMAGE             = 198475,
    SPELL_BELLOW_OF_THE_DEEPS_1     = 193375,
    SPELL_BELLOW_OF_THE_DEEPS_2     = 193376,
    SPELL_STANCE_OF_THE_MOUNTAIN    = 198510,       // he is an idol himself: look and stun
    SPELL_STANCE_END                = 198631,

    SPELL_FALLING_DEBRIS            = 193271,
    SPELL_IDOL_APPEARS              = 198569
};

enum Events
{
    EVENT_SUNDER                    = 1,
    EVENT_STRIKE,
    EVENT_BELLOW_1,
    EVENT_BELLOW_2,
    EVENT_STANCE,

    // While he is in the stance
    EVENT_STANCE_IDOLS,
    EVENT_STANCE_SHUFFLE,
    EVENT_STANCE_OPEN,
    EVENT_STANCE_LIMIT
};

enum Actions
{
    ACTION_IDOL_MOVES               = 1,            // and DATA_PLACE says where to
    ACTION_IDOL_OPEN,

    DATA_PLACE                      = 1
};

Position const ArenaCentre          = { 2838.71f, 1668.18f, -40.64f, 3.75f };

std::array<Position, 5> const IdolStarts =
{{
    { 2831.75f, 1671.66f, -40.62f, 4.24f },
    { 2843.78f, 1661.65f, -40.74f, 3.49f },
    { 2829.36f, 1667.85f, -40.82f, 0.07f },
    { 2844.95f, 1669.67f, -40.59f, 0.24f },
    { 2838.71f, 1674.00f, -40.70f, 1.57f }
}};

std::array<Position, 18> const IdolPlaces =
{{
    { 2852.46f, 1672.43f, -40.82f }, { 2819.20f, 1668.43f, -40.86f }, { 2847.35f, 1678.25f, -40.82f },
    { 2837.33f, 1650.59f, -40.83f }, { 2849.50f, 1653.10f, -40.83f }, { 2856.76f, 1661.83f, -40.83f },
    { 2846.80f, 1667.82f, -40.82f }, { 2835.32f, 1658.68f, -40.85f }, { 2829.40f, 1681.58f, -40.82f },
    { 2841.80f, 1687.72f, -40.82f }, { 2826.85f, 1672.85f, -40.82f }, { 2836.95f, 1681.39f, -40.82f },
    { 2827.50f, 1652.29f, -40.94f }, { 2823.03f, 1659.98f, -41.03f }, { 2843.11f, 1656.64f, -40.83f },
    { 2849.30f, 1660.84f, -40.83f }, { 2846.74f, 1683.98f, -40.83f }, { 2824.64f, 1666.38f, -40.86f }
}};

struct boss_ularogg_cragshaper_dc : public NLBossAI
{
    // The leash is longer than the arena: he begins the fight on the ledge above it.
    boss_ularogg_cragshaper_dc(Creature* creature) : NLBossAI(creature, DATA_ULAROGG, 75.0f) { }

    void ResetFight() override
    {
        LeaveStance();
        _hands.Clear();
    }

    void StartFight(Unit* /*who*/) override
    {
        SayToMap(me, SAY_AGGRO);
        ScheduleRound(50s);

        if (!_hasJumped)
        {
            _hasJumped = true;
            me->SetHomePosition(ArenaCentre);
            me->GetMotionMaster()->MoveJump(ArenaCentre, 30.0f, 10.0f);
        }
    }

    void EndFight() override
    {
        SayToMap(me, SAY_DEATH);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType damagetype,
        SpellSchoolMask damageSchoolMask) override
    {
        if (_isInStance)
            damage = 0;

        NLBossAI::DamageTaken(attacker, damage, damagetype, damageSchoolMask);
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        if (_isInStance && summon->GetGUID() == _hidesIn)
            LeaveIdol(summon->GetPosition());
    }

    void OnSpellCast(SpellInfo const* spellInfo) override
    {
        NLBossAI::OnSpellCast(spellInfo);

        if (spellInfo->Id != SPELL_STRIKE_OF_THE_MOUNTAIN)
            return;

        if (Unit* target = RandomTarget(60.0f))
            if (Creature* hands = me->SummonCreature(NPC_HELPER, target->GetPosition(), TEMPSUMMON_TIMED_DESPAWN, 4000))
            {
                hands->CastSpell(hands, SPELL_STRIKE_HANDS, true);
                _hands = hands->GetGUID();
                _handsClose = 1500;
            }
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_SUNDER:
                DoCastVictim(SPELL_SUNDER);
                events.ScheduleEvent(EVENT_SUNDER, 10s);
                break;
            case EVENT_STRIKE:
                DoCastSelf(SPELL_STRIKE_OF_THE_MOUNTAIN);
                events.ScheduleEvent(EVENT_STRIKE, 16s);
                break;
            case EVENT_BELLOW_1:
                DoCastSelf(SPELL_BELLOW_OF_THE_DEEPS_1);
                events.ScheduleEvent(EVENT_BELLOW_1, 32s);
                events.ScheduleEvent(EVENT_BELLOW_2, 3s);
                break;
            case EVENT_BELLOW_2:
                DoCastSelf(SPELL_BELLOW_OF_THE_DEEPS_2);
                break;
            case EVENT_STANCE:
                EnterStance();
                break;
            default:
                break;
        }
    }

    void UpdateAI(uint32 diff) override
    {
        UpdateHands(diff);

        if (_isInStance)
        {
            UpdateStance(diff);
            return;
        }

        NLBossAI::UpdateAI(diff);
    }

private:
    void ScheduleRound(Milliseconds stance)
    {
        events.ScheduleEvent(EVENT_SUNDER, 8s);
        events.ScheduleEvent(EVENT_STRIKE, 14s);
        events.ScheduleEvent(EVENT_BELLOW_1, 20s);
        events.ScheduleEvent(EVENT_STANCE, stance);
    }

    void UpdateHands(uint32 diff)
    {
        if (_hands.IsEmpty())
            return;

        if (_handsClose > diff)
        {
            _handsClose -= diff;
            return;
        }

        if (Creature* hands = ObjectAccessor::GetCreature(*me, _hands))
            for (Player* player : LivingPlayers(me->GetMap()))
                if (player->IsWithinDist3d(hands, 4.0f))
                    player->CastSpell(player, SPELL_STRIKE_DAMAGE, true, nullptr, nullptr, me->GetGUID());

        _hands.Clear();
    }

    // ---- Stance of the Mountain -------------------------------------------------------------------------------------

    void EnterStance()
    {
        SayToMap(me, EMOTE_STANCE);
        events.Reset();
        _isInStance = true;
        _idols.clear();
        _hidesIn.Clear();
        me->InterruptNonMeleeSpells(true);
        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MoveJump(ArenaCentre, 30.0f, 10.0f);
        events.ScheduleEvent(EVENT_STANCE_IDOLS, 2500ms);
        events.ScheduleEvent(EVENT_STANCE_LIMIT, 50s);
    }

    void LeaveStance()
    {
        _isInStance = false;
        _hidesIn.Clear();
        me->RemoveAurasDueToSpell(SPELL_STANCE_OF_THE_MOUNTAIN);
        me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        me->SetReactState(REACT_AGGRESSIVE);
    }

    void LeaveIdol(Position const& place)
    {
        for (ObjectGuid const& guid : _idols)
            if (Creature* idol = ObjectAccessor::GetCreature(*me, guid))
                if (idol->IsAlive())
                    idol->DespawnOrUnsummon(500ms);
        _idols.clear();

        LeaveStance();
        me->NearTeleportTo(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), me->GetOrientation());
        DoCastSelf(SPELL_STANCE_END, true);
        events.Reset();
        ScheduleRound(120s);
        if (Unit* victim = SelectTarget(SelectTargetMethod::MaxThreat, 0, 0.0f, true))
            AttackStart(victim);
    }

    void UpdateStance(uint32 diff)
    {
        // He has no victim in the stance, so the end of the group is looked for here.
        bool isAnybodyLeft = false;
        for (Player* player : LivingPlayers(me->GetMap()))
            if (player->IsWithinDist3d(&ArenaCentre, 80.0f))
                isAnybodyLeft = true;

        if (!isAnybodyLeft)
        {
            LeaveStance();
            EnterEvadeMode(EVADE_REASON_NO_HOSTILES);
            return;
        }

        events.Update(diff);
        switch (events.ExecuteEvent())
        {
            case EVENT_STANCE_IDOLS:
            {
                uint8 const count = IsHeroic() ? 5 : 3;
                for (uint8 i = 0; i < count; ++i)
                    if (Creature* idol = me->SummonCreature(NPC_MOUNTAIN_IDOL, IdolStarts[i],
                        TEMPSUMMON_TIMED_OR_CORPSE_DESPAWN, 60000))
                        _idols.push_back(idol->GetGUID());

                me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
                DoCastSelf(SPELL_STANCE_OF_THE_MOUNTAIN, true);
                if (!_idols.empty())
                    _hidesIn = Acore::Containers::SelectRandomContainerElement(_idols);
                events.ScheduleEvent(EVENT_STANCE_SHUFFLE, 2s);
                events.ScheduleEvent(EVENT_STANCE_OPEN, 8s);
                break;
            }
            case EVENT_STANCE_SHUFFLE:
            {
                std::vector<uint8> places(IdolPlaces.size());
                for (uint8 i = 0; i < places.size(); ++i)
                    places[i] = i;
                Acore::Containers::RandomShuffle(places);
                for (std::size_t i = 0; i < _idols.size(); ++i)
                    if (Creature* idol = ObjectAccessor::GetCreature(*me, _idols[i]))
                        if (idol->IsAIEnabled)
                        {
                            idol->AI()->SetData(DATA_PLACE, places[i]);
                            idol->AI()->DoAction(ACTION_IDOL_MOVES);
                        }
                break;
            }
            case EVENT_STANCE_OPEN:
                for (ObjectGuid const& guid : _idols)
                    if (Creature* idol = ObjectAccessor::GetCreature(*me, guid))
                        if (idol->IsAIEnabled)
                            idol->AI()->DoAction(ACTION_IDOL_OPEN);
                break;
            case EVENT_STANCE_LIMIT:
            {
                Creature* idol = ObjectAccessor::GetCreature(*me, _hidesIn);
                LeaveIdol(idol ? idol->GetPosition() : ArenaCentre);
                break;
            }
            default:
                break;
        }
    }

    bool _hasJumped = false;
    bool _isInStance = false;
    std::vector<ObjectGuid> _idols;
    ObjectGuid _hidesIn;
    ObjectGuid _hands;
    uint32 _handsClose = 0;
};

// Both kinds of idol: they stand and scream, and every three seconds a rock comes down on somebody.
struct IdolAI : public ScriptedAI
{
    IdolAI(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatMovement(false);
        me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_KNOCK_BACK, true);
        me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_ATTACK_ME, true);
        me->ApplySpellImmune(0, IMMUNITY_MECHANIC, MECHANIC_GRIP, true);
        me->ApplySpellImmune(0, IMMUNITY_MECHANIC, MECHANIC_STUN, true);
        me->ApplySpellImmune(0, IMMUNITY_MECHANIC, MECHANIC_FEAR, true);
        me->ApplySpellImmune(0, IMMUNITY_MECHANIC, MECHANIC_POLYMORPH, true);
        me->ApplySpellImmune(0, IMMUNITY_MECHANIC, MECHANIC_BANISH, true);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!_isScreaming)
            return;

        if (_scream > diff)
        {
            _scream -= diff;
            return;
        }

        _scream = 3000;
        std::vector<Player*> reached;
        for (Player* player : LivingPlayers(me->GetMap()))
            if (player->IsWithinDist3d(me, 60.0f))
                reached.push_back(player);
        if (!reached.empty())
            DoCast(Acore::Containers::SelectRandomContainerElement(reached), SPELL_FALLING_DEBRIS, true);
    }

protected:
    void Scream()
    {
        _isScreaming = true;
        DoZoneInCombat();
    }

private:
    uint32 _scream = 3000;
    bool _isScreaming = false;
};

struct npc_nl_bellowing_idol : public IdolAI
{
    npc_nl_bellowing_idol(Creature* creature) : IdolAI(creature) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        Scream();
    }
};

struct npc_nl_mountain_idol : public IdolAI
{
    npc_nl_mountain_idol(Creature* creature) : IdolAI(creature)
    {
        me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_IDOL_APPEARS, true);
    }

    void SetData(uint32 type, uint32 data) override
    {
        if (type == DATA_PLACE && data < IdolPlaces.size())
            _place = data;
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_IDOL_MOVES)
            me->GetMotionMaster()->MoveJump(IdolPlaces[_place], 12.0f, 3.0f);
        else if (action == ACTION_IDOL_OPEN)
        {
            me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
            Scream();
        }
    }

private:
    uint32 _place = 0;
};
}

void AddSC_boss_ularogg_cragshaper_dc()
{
    using namespace NeltharionsLair;
    using namespace NeltharionsLair::Ularogg;

    RegisterNLCreatureAI(boss_ularogg_cragshaper_dc);
    RegisterNLCreatureAI(npc_nl_bellowing_idol);
    RegisterNLCreatureAI(npc_nl_mountain_idol);
}
