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
 * Shado-Pan Monastery (map 959): Taran Zhu, possessed by the Sha of Hatred.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/ShadopanMonastery/boss_taran_zhu.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   boss_taran_zhu                     creature 56884
 *   npc_gripping_hatred                creature 59804
 *   spell_taran_zhu_hate               107085
 *   spell_taran_zhu_add_hate           107357, 112918, 114999
 *   spell_taran_zhu_meditation         107200
 *   spell_taran_zhu_grip_of_hate       115010
 *   spell_taran_zhu_ring_of_malice     112933, 131522
 *
 * Hate: MoP has a second power bar for it and a button for the meditation. 3.3.5 has neither. The hate of a player is
 * the number of charges of 107085 (0 to 100). At 100 the Haze of Hate comes, and it stays until the hate is gone.
 * The player reads it on the icon of that debuff: DC's Spell.dbc row lacks MoP's attribute that hides the icon.
 *
 * PROVISIONAL (the owner decides): there is no button for the meditation. A player meditates by standing still
 * without casting: from the second such second on, the hate drains. A bot does not know that; its hate drains the
 * same way from the moment the haze is on it, whatever it does, until none is left. The rule is the block
 * "The meditation" below: three numbers and IsMeditating(). A button would call EndMeditation() of 107200, which is
 * still here.
 *
 * DC deltas vs LoA:
 *   * The rule above. The gains are MoP's: 6 for a pulse of Rising Hate, 4 for a hit of Sha Blast, Ring of Malice and
 *     Pool of Shadows. LoA added a point for every 5,000 damage.
 *   * The corruption (131530 changes him into 66920, which no database of ours has) is his normal model 41121; when he
 *     yields he gets the clean one, 41827.
 *   * No currency, challenge mode or achievement code.
 */

#include "Chat.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "../pandaria_script_helpers.h"
#include "shadopan_monastery_dc.h"
#include <algorithm>

namespace ShadoPanMonastery::TaranZhu
{
enum Texts
{
    SAY_INTRO                       = 0,
    SAY_AGGRO                       = 1,
    SAY_YIELD                       = 2,
    SAY_SLAY                        = 3,
    SAY_OUTRO                       = 4
};

enum Spells
{
    SPELL_RISING_HATE               = 107356,
    SPELL_RISING_HATE_PULSE         = 107357,
    SPELL_RING_OF_MALICE            = 131521,
    SPELL_SHA_BLAST                 = 114999,
    SPELL_SUMMON_GRIPPING_HATRED    = 115002,
    SPELL_TARAN_ZHU_CREDIT          = 123095,

    SPELL_GRIP_OF_HATE              = 115010,
    SPELL_POOL_OF_SHADOWS           = 112929
};

enum Events
{
    EVENT_CHECK_HATE                = 1,
    EVENT_CHECK_ROOM,
    EVENT_RISING_HATE,
    EVENT_RING_OF_MALICE,
    EVENT_SHA_BLAST,
    EVENT_GRIPPING_HATRED,

    EVENT_OUTRO,
    EVENT_RISE
};

enum Displays
{
    DISPLAY_TARAN_ZHU_CLEAN         = 41827
};

uint8 const GrippingHatredCount = 3;
float const IntroRange = 51.0f;
float const RoomRange = 90.0f;
float const RingOfMaliceSafeRange = 8.5f;

int32 const HateMax = 100;
int32 const HateOfRisingHate = 6;
int32 const HateOfHit = 4;

Position const SnowdriftOutroPos = { 3855.144f, 2632.581f, 754.541f, 4.964f };

// Adds hate (or takes it away) and brings and ends the haze. Does nothing for units without the hate aura.
void ChangeHate(Unit* target, int32 amount)
{
    Aura* hate = target->GetAura(SPELL_HATRED);
    if (!hate)
        return;

    int32 const value = std::clamp<int32>(int32(hate->GetCharges()) + amount, 0, HateMax);
    hate->SetCharges(uint8(value));

    if (value == HateMax && !target->HasAura(SPELL_HAZE_OF_HATE))
    {
        target->CastSpell(target, SPELL_HAZE_OF_HATE, true);
        target->CastSpell(target, SPELL_HAZE_OF_HATE_VISUAL, true);
        if (Player* player = target->ToPlayer())
            ChatHandler(player->GetSession()).SendNotification(
                "Hatred clouds your mind. Stand still and stop casting to find your peace again.");
    }
    else if (!value)
    {
        target->RemoveAurasDueToSpell(SPELL_HAZE_OF_HATE);
        target->RemoveAurasDueToSpell(SPELL_HAZE_OF_HATE_VISUAL);
    }
}

// The meditation (provisional, see the head of this file) ------------------------------------------------------------
uint8 const MeditationDelay = 2;                // seconds of calm before the hate drains
int32 const MeditationDrain = 10;               // hate per second from then on
float const MeditationStep = 1.0f;              // yards between two seconds that still count as standing still

// Called once a second for every player with the hate aura.
bool IsMeditating(Unit const* unit, Position const& positionBefore)
{
    return !unit->HasUnitState(UNIT_STATE_CASTING) && !DCPandariaSPM::IsUnitMoving(unit) &&
        unit->GetExactDist2d(positionBefore) < MeditationStep;
}

// The whole hate at once: what MoP's Meditate (107200) does at its end.
void EndMeditation(Unit* unit)
{
    ChangeHate(unit, -HateMax);
}
// --------------------------------------------------------------------------------------------------------------------

struct boss_taran_zhu : public BossAI
{
    boss_taran_zhu(Creature* creature) : BossAI(creature, DATA_TARAN_ZHU) { }

    void InitializeAI() override
    {
        me->RemoveNpcFlag(UNIT_NPC_FLAG_QUESTGIVER);

        if (instance->GetBossState(DATA_TARAN_ZHU) == DONE)
        {
            _yielded = true;
            me->SetDisplayId(DISPLAY_TARAN_ZHU_CLEAN);
            me->SetFaction(FACTION_FRIENDLY);
            me->SetReactState(REACT_PASSIVE);
            me->SetNpcFlag(UNIT_NPC_FLAG_QUESTGIVER);
            me->SetStandState(UNIT_STAND_STATE_KNEEL);
            return;
        }

        me->setActive(true);
        BossAI::InitializeAI();
    }

    void Reset() override
    {
        if (_yielded)
            return;

        _Reset();
        _hatredsCalled = 0;
        me->SetReactState(REACT_AGGRESSIVE);
        ClearHate();
    }

    void MoveInLineOfSight(Unit* who) override
    {
        if (!_introDone && !_yielded && who->IsPlayer() && me->IsWithinDistInMap(who, IntroRange))
        {
            _introDone = true;
            DCPandaria::SayIfText(me, SAY_INTRO);
        }

        BossAI::MoveInLineOfSight(who);
    }

    void JustEngagedWith(Unit* who) override
    {
        _JustEngagedWith(who);
        _introDone = true;
        DCPandaria::SayIfText(me, SAY_AGGRO);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        events.ScheduleEvent(EVENT_CHECK_HATE, 1ms);
        events.ScheduleEvent(EVENT_CHECK_ROOM, 2s);
        events.ScheduleEvent(EVENT_SHA_BLAST, 2500ms, 5s);
        events.ScheduleEvent(EVENT_RING_OF_MALICE, 7500ms, 12500ms);
        events.ScheduleEvent(EVENT_GRIPPING_HATRED, 10s, 15s);
        events.ScheduleEvent(EVENT_RISING_HATE, 25s, 35s);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        if (_yielded)
            return;

        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        BossAI::EnterEvadeMode(why);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            DCPandaria::SayIfText(me, SAY_SLAY);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType damagetype,
        SpellSchoolMask damageSchoolMask) override
    {
        if (_yielded)
        {
            damage = 0;
            return;
        }

        BossAI::DamageTaken(attacker, damage, damagetype, damageSchoolMask);

        if (damage >= me->GetHealth())
        {
            damage = 0;
            GiveUp();
        }
    }

    void UpdateAI(uint32 diff) override
    {
        _script.Update(diff);
        if (_script.ExecuteEvent() == EVENT_OUTRO)
        {
            DCPandaria::SayIfText(me, SAY_OUTRO);
            me->SetStandState(UNIT_STAND_STATE_KNEEL);
            me->SetNpcFlag(UNIT_NPC_FLAG_QUESTGIVER);
        }

        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 const eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_CHECK_HATE:
                    BringHate();
                    events.Repeat(2s);
                    break;
                case EVENT_CHECK_ROOM:
                    if (me->GetExactDist2d(me->GetHomePosition()) > RoomRange)
                    {
                        EnterEvadeMode(EVADE_REASON_BOUNDARY);
                        return;
                    }
                    events.Repeat(2s);
                    break;
                case EVENT_RISING_HATE:
                    DoCastSelf(SPELL_RISING_HATE);
                    events.Repeat(10s, 15s);
                    break;
                case EVENT_RING_OF_MALICE:
                    DoCastSelf(SPELL_RING_OF_MALICE, true);
                    events.Repeat(28s, 33s);
                    break;
                case EVENT_SHA_BLAST:
                    DoCastVictim(SPELL_SHA_BLAST);
                    events.Repeat(4s, 6s);
                    break;
                case EVENT_GRIPPING_HATRED:
                    DoCastSelf(SPELL_SUMMON_GRIPPING_HATRED);
                    if (++_hatredsCalled < GrippingHatredCount)
                        events.Repeat(500ms, 1s);
                    else
                    {
                        _hatredsCalled = 0;
                        events.Repeat(20s, 30s);
                    }
                    break;
                default:
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

private:
    // Everybody who fights here has a measure of hate; who died and came back starts again with none.
    void BringHate()
    {
        for (auto const& ref : me->GetMap()->GetPlayers())
            if (Player* player = ref.GetSource())
                if (player->IsAlive() && !player->IsGameMaster() && !player->HasAura(SPELL_HATRED))
                    me->AddAura(SPELL_HATRED, player);
    }

    void ClearHate()
    {
        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_HATRED);
        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_HAZE_OF_HATE);
        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_HAZE_OF_HATE_VISUAL);
    }

    // The sha leaves him. He lives, the encounter is done, and the freed Snowdrift comes in.
    void GiveUp()
    {
        _yielded = true;
        _JustDied();
        ClearHate();
        DCPandaria::SayIfText(me, SAY_YIELD);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        DCPandariaSPM::YieldFight(me);
        me->SetDisplayId(DISPLAY_TARAN_ZHU_CLEAN);
        // The encounter's credit in MoP's data is this spell.
        DoCastSelf(SPELL_TARAN_ZHU_CREDIT, true);
        _script.ScheduleEvent(EVENT_OUTRO, 3s);

        if (Creature* snowdrift = instance->GetCreature(DATA_SNOWDRIFT_OUTRO))
        {
            snowdrift->SetVisible(true);
            snowdrift->SetNpcFlag(UNIT_NPC_FLAG_QUESTGIVER);
            snowdrift->SetHomePosition(SnowdriftOutroPos);
            snowdrift->GetMotionMaster()->MovePoint(0, SnowdriftOutroPos);
        }
    }

    EventMap _script;
    uint8 _hatredsCalled = 0;
    bool _introDone = false;
    bool _yielded = false;
};

// 59804 - Gripping Hatred: stands in its pool and pulls everybody to itself until it is killed.
struct npc_gripping_hatred : public ScriptedAI
{
    npc_gripping_hatred(Creature* creature) : ScriptedAI(creature) { }

    void InitializeAI() override
    {
        me->SetReactState(REACT_PASSIVE);
        events.ScheduleEvent(EVENT_RISE, 1ms);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);

        if (events.ExecuteEvent() == EVENT_RISE)
        {
            // The summon spell finds the ground below the dais in the north of the hall.
            if (me->GetPositionX() > 3850.0f && me->GetPositionX() < 3895.0f && me->GetPositionY() < 2594.0f)
                me->NearTeleportTo(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ() + 5.0f,
                    me->GetOrientation());

            DoCastSelf(SPELL_POOL_OF_SHADOWS, true);
            return;
        }

        if (!me->HasUnitState(UNIT_STATE_CASTING))
            DoCastSelf(SPELL_GRIP_OF_HATE);
    }
};

// 107085 - Hatred: the hate of a player (its charges), looked at once a second.
class spell_taran_zhu_hate : public AuraScript
{
    PrepareAuraScript(spell_taran_zhu_hate);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HAZE_OF_HATE, SPELL_HAZE_OF_HATE_VISUAL });
    }

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        Unit* target = GetTarget();
        if (DCPandariaSPM::IsBot(target))
            _botMeditates = GetCharges() && (_botMeditates || target->HasAura(SPELL_HAZE_OF_HATE));

        bool const calm = _botMeditates || IsMeditating(target, _positionBefore);
        _positionBefore.Relocate(target->GetPositionX(), target->GetPositionY(), target->GetPositionZ());

        if (!calm)
        {
            _calmSeconds = 0;
            return;
        }

        if (_calmSeconds < MeditationDelay)
            ++_calmSeconds;

        if (_calmSeconds >= MeditationDelay && GetCharges())
            ChangeHate(target, -MeditationDrain);
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        GetTarget()->RemoveAurasDueToSpell(SPELL_HAZE_OF_HATE);
        GetTarget()->RemoveAurasDueToSpell(SPELL_HAZE_OF_HATE_VISUAL);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_taran_zhu_hate::HandlePeriodic, EFFECT_1,
            SPELL_AURA_PERIODIC_DUMMY);
        AfterEffectRemove += AuraEffectRemoveFn(spell_taran_zhu_hate::HandleRemove, EFFECT_1,
            SPELL_AURA_PERIODIC_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }

    Position _positionBefore;
    uint8 _calmSeconds = 0;
    bool _botMeditates = false;
};

// 107357, 112918, 114999 - everything that hits feeds the hate.
class spell_taran_zhu_add_hate : public SpellScript
{
    PrepareSpellScript(spell_taran_zhu_add_hate);

    void HandleHit()
    {
        if (Unit* target = GetHitUnit())
            ChangeHate(target, GetSpellInfo()->Id == SPELL_RISING_HATE_PULSE ? HateOfRisingHate : HateOfHit);
    }

    void Register() override
    {
        OnHit += SpellHitFn(spell_taran_zhu_add_hate::HandleHit);
    }
};

// 107200 - Meditate: nobody can cast it yet (see the head of this file).
class spell_taran_zhu_meditation : public AuraScript
{
    PrepareAuraScript(spell_taran_zhu_meditation);

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (GetTargetApplication()->GetRemoveMode() == AURA_REMOVE_BY_EXPIRE)
            EndMeditation(GetTarget());
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_taran_zhu_meditation::HandleRemove, EFFECT_0,
            SPELL_AURA_MOD_STUN, AURA_EFFECT_HANDLE_REAL);
    }
};

// 115010 - Grip of Hate: the hit player jumps to the Gripping Hatred (64431, the effect's value).
class spell_taran_zhu_grip_of_hate : public SpellScript
{
    PrepareSpellScript(spell_taran_zhu_grip_of_hate);

    void HandleScript(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
        if (Unit* target = GetHitUnit())
            target->CastSpell(GetCaster(), uint32(GetEffectValue()), true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_taran_zhu_grip_of_hate::HandleScript, EFFECT_0,
            SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 112933, 131522 - Ring of Malice: harmless close to its caster, and it feeds the hate.
class spell_taran_zhu_ring_of_malice : public SpellScript
{
    PrepareSpellScript(spell_taran_zhu_ring_of_malice);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        Unit* caster = GetCaster();
        targets.remove_if([caster](WorldObject const* target)
        {
            return caster->GetExactDist2d(target) <= RingOfMaliceSafeRange;
        });
    }

    void HandleHit()
    {
        if (Unit* target = GetHitUnit())
            ChangeHate(target, HateOfHit);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_taran_zhu_ring_of_malice::FilterTargets,
            EFFECT_ALL, TARGET_UNIT_SRC_AREA_ENEMY);
        OnHit += SpellHitFn(spell_taran_zhu_ring_of_malice::HandleHit);
    }
};
}

void AddSC_boss_taran_zhu_dc()
{
    using namespace ShadoPanMonastery;
    using namespace ShadoPanMonastery::TaranZhu;
    RegisterSPMCreatureAI(boss_taran_zhu);
    RegisterSPMCreatureAI(npc_gripping_hatred);
    RegisterSpellScript(spell_taran_zhu_hate);
    RegisterSpellScript(spell_taran_zhu_add_hate);
    RegisterSpellScript(spell_taran_zhu_meditation);
    RegisterSpellScript(spell_taran_zhu_grip_of_hate);
    RegisterSpellScript(spell_taran_zhu_ring_of_malice);
}
