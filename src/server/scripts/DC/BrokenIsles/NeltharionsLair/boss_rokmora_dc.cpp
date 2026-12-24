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
 * Neltharion's Lair (map 1458): Rokmora.
 *
 * Follows boss_rokmora.cpp of LegionCore Reforged (GPL-2.0-or-later like TrinityCore, on which it rests).
 *
 *   boss_rokmora_dc                    creature 91003
 *   npc_nl_blightshard_skitter         creature 97720
 *
 * DC deltas vs Reforged:
 *   * Shatter comes by time (after 20 seconds, then every 24) instead of energy, which a creature has not on 3.3.5.
 *   * Shatter crushes the skitters by script: the spell that kills them (200247) finds its targets by conditions that
 *     3.3.5 lacks and would kill the group. On Heroic each one bursts for its share of health, three at most.
 *   * The crystalline ground (Heroic) is an aura on him; the script hurts whoever moves within 45 yards.
 *   * The stones that fly with Razor Shards are left out: only their picture was cast, thirty times.
 *   * No conversations.
 *   * One skitter every five seconds at most: spell_proc (14_script_rows.sql) holds that.
 */

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "neltharions_lair_dc.h"

namespace NeltharionsLair::Rokmora
{
enum Texts
{
    SAY_AGGRO                       = 0,
    EMOTE_RAZOR_SHARDS              = 1,
    SAY_DEATH                       = 2
};

enum Spells
{
    SPELL_BRITTLE                   = 187714,
    SPELL_INTRO_EMERGE              = 209394,
    SPELL_SHATTER                   = 188114,
    SPELL_RAZOR_SHARDS              = 188169,

    // Heroic
    SPELL_CRYSTALLINE_GROUND        = 198024,
    SPELL_CRYSTALLINE_GROUND_DAMAGE = 198028,
    SPELL_RUPTURING_SKITTER         = 215929,

    SPELL_CHOKING_DUST              = 192799
};

enum Events
{
    EVENT_SHATTER                   = 1,
    EVENT_RAZOR_SHARDS,
    EVENT_CRYSTALLINE_GROUND
};

enum Actions
{
    ACTION_CRUSHED                  = 1
};

uint32 const IntroTime              = 21000;        // the twenty seconds of the cast that wakes him, and a little
float const GroundRadius            = 45.0f;
uint8 const MaxBursts               = 3;

Position const NavarroggIntroPlace  = { 2917.32f, 1402.29f, -2.28f, 2.74f };
Position const UlaroggIntroPlace    = { 2900.33f, 1410.06f, -2.32f, 4.05f };

struct boss_rokmora_dc : public NLBossAI
{
    boss_rokmora_dc(Creature* creature) : NLBossAI(creature, DATA_ROKMORA, 70.0f) { }

    void InitializeAI() override
    {
        NLBossAI::InitializeAI();
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        me->SetReactState(REACT_PASSIVE);
    }

    void ResetFight() override
    {
        DoCastSelf(SPELL_BRITTLE, true);
        _pulse = 0;
    }

    void StartFight(Unit* /*who*/) override
    {
        SayToMap(me, SAY_AGGRO);
        events.ScheduleEvent(EVENT_SHATTER, 20s);
        events.ScheduleEvent(EVENT_RAZOR_SHARDS, 26s);
        if (IsHeroic())
            events.ScheduleEvent(EVENT_CRYSTALLINE_GROUND, 5s);
    }

    void EndFight() override
    {
        SayToMap(me, SAY_DEATH);
    }

    void OnSpellCast(SpellInfo const* spellInfo) override
    {
        NLBossAI::OnSpellCast(spellInfo);

        if (spellInfo->Id != SPELL_SHATTER)
            return;

        uint8 bursts = 0;
        for (ObjectGuid const& guid : std::vector<ObjectGuid>(summons.begin(), summons.end()))
        {
            Creature* skitter = ObjectAccessor::GetCreature(*me, guid);
            if (!skitter || !skitter->IsAlive() || skitter->GetEntry() != NPC_BLIGHTSHARD_SKITTER)
                continue;

            if (IsHeroic() && bursts < MaxBursts)
            {
                ++bursts;
                Burst(skitter->GetHealthPct());
            }

            if (skitter->IsAIEnabled)
                skitter->AI()->DoAction(ACTION_CRUSHED);
            skitter->KillSelf();
        }
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_SHATTER:
                DoCastSelf(SPELL_SHATTER);
                events.ScheduleEvent(EVENT_SHATTER, 24s);
                if (IsHeroic())
                    events.RescheduleEvent(EVENT_CRYSTALLINE_GROUND, 5s);
                break;
            case EVENT_RAZOR_SHARDS:
                SayToMap(me, EMOTE_RAZOR_SHARDS);
                if (Unit* victim = me->GetVictim())
                {
                    FaceNow(me, victim);
                    DoCast(victim, SPELL_RAZOR_SHARDS);
                }
                events.ScheduleEvent(EVENT_RAZOR_SHARDS, 28s);
                break;
            case EVENT_CRYSTALLINE_GROUND:
                DoCastSelf(SPELL_CRYSTALLINE_GROUND);
                break;
            default:
                break;
        }
    }

    void UpdateAI(uint32 diff) override
    {
        if (!_isAwake)
        {
            UpdateIntro(diff);
            return;
        }

        if (me->IsInCombat() && me->HasAura(SPELL_CRYSTALLINE_GROUND))
        {
            _pulse += diff;
            if (_pulse >= 500)
            {
                _pulse = 0;
                for (Player* player : LivingPlayers(me->GetMap()))
                    if (player->isMoving() && player->IsWithinDist3d(me, GroundRadius))
                        player->CastSpell(player, SPELL_CRYSTALLINE_GROUND_DAMAGE, true, nullptr, nullptr,
                            me->GetGUID());
            }
        }

        NLBossAI::UpdateAI(diff);
    }

private:
    // Ularogg wakes him when the group comes. Nobody can touch him before, and it happens once.
    void UpdateIntro(uint32 diff)
    {
        if (!_intro)
        {
            for (Player* player : LivingPlayers(me->GetMap()))
                if (player->IsWithinDist3d(me, 60.0f))
                {
                    _intro = IntroTime;
                    me->SummonCreature(NPC_NAVARROGG, NavarroggIntroPlace, TEMPSUMMON_TIMED_DESPAWN, IntroTime + 1000);
                    me->SummonCreature(NPC_ULAROGG_INTRO, UlaroggIntroPlace, TEMPSUMMON_TIMED_DESPAWN,
                        IntroTime + 1000);
                    DoCastSelf(SPELL_INTRO_EMERGE);
                    return;
                }
            return;
        }

        if (_intro > diff)
        {
            _intro -= diff;
            return;
        }

        _isAwake = true;
        me->InterruptNonMeleeSpells(true);
        me->RemoveAurasDueToSpell(SPELL_INTRO_EMERGE);
        me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        me->SetReactState(REACT_AGGRESSIVE);
        if (IsBotsOnly(me->GetMap()))
            DoZoneInCombat();
    }

    void Burst(float healthPct)
    {
        SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(SPELL_RUPTURING_SKITTER);
        if (!spellInfo)
            return;

        int32 const damage = CalculatePct(spellInfo->Effects[EFFECT_0].CalcValue(me), healthPct);
        me->CastCustomSpell(SPELL_RUPTURING_SKITTER, SPELLVALUE_BASE_POINT0, damage, nullptr, true);
    }

    uint32 _intro = 0;
    uint32 _pulse = 0;
    bool _isAwake = false;
};

struct npc_nl_blightshard_skitter : public ScriptedAI
{
    npc_nl_blightshard_skitter(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoZoneInCombat();
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_CRUSHED)
            _isCrushed = true;
    }

    // Killed by the group it leaves a cloud of dust; crushed by Rokmora it does not.
    void JustDied(Unit* /*killer*/) override
    {
        if (!_isCrushed)
            DoCastSelf(SPELL_CHOKING_DUST, true);
        me->DespawnOrUnsummon(31s);
    }

private:
    bool _isCrushed = false;
};
}

void AddSC_boss_rokmora_dc()
{
    using namespace NeltharionsLair;
    using namespace NeltharionsLair::Rokmora;

    RegisterNLCreatureAI(boss_rokmora_dc);
    RegisterNLCreatureAI(npc_nl_blightshard_skitter);
}
