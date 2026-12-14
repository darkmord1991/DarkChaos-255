/*
 * This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

// DarkChaos downport of Sinestra (The Bastion of Twilight, heroic only), from Project-Neltharion 4.3.4 (CataTC has
// no Sinestra script). ScriptNames and spell bindings are Neltharion's (world.sql), so its rows port as-is.
// AC deltas vs the source:
//   * Sinestra is spawned on the heroic difficulties only (spawnMask 12). She stays hidden and passive until Cho'gall
//     is DONE and a player comes within 80 yd (intro + Birth); after a wipe she is visible at once.
//   * Phase 2's Mana Barrier uses an internal pool (her maximum health) instead of her mana, so the template's power
//     type does not matter: damage drains the pool instead of her health; at 25 % the eggs lose Twilight Carapace and
//     become attackable for 30 s, then the pool refills. Killing both eggs starts phase 3.
//   * The beam struggle's moving channel target (Neltharion BeemMovements) is static; Calen still loses 0.83 % of his
//     health per second and fails the phase (Twilight Extinction) at 25 %.
//   * The whelp spawners (48052) are not summoned: the whelps appear at their positions.
//   * Wrack grows linearly (base x tick number; Neltharion x1.5 per tick, which one-shots long before the minute is
//     over) and jumps to two players without Wrack only when dispelled, keeping its remaining duration.
//   * The Cache of the Broodmother (208044 / 208045) is not summoned: the loot is on Sinestra's corpse.
//   * TC / Neltharion API -> AC: CastWithDelay -> the unit's own event queue; SetInCombatWithZone -> DoZoneInCombat;
//     Trinity:: -> Acore::.

#include "Containers.h"
#include "InstanceScript.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "TemporarySummon.h"
#include "bastion_of_twilight.h"
#include <array>
#include <cmath>
#include <list>
#include <vector>

namespace BastionOfTwilight::Sinestra
{
enum SinestraTexts
{
    SAY_INTRO               = 0,
    SAY_SUMMON              = 1,
    SAY_SPECIAL_1           = 2,
    SAY_SPECIAL_3           = 4,
    SAY_PHASE_2_START       = 5,
    SAY_WINNING             = 7,
    SAY_SLAY_1              = 10,
    SAY_SLAY_2              = 11,
    SAY_DEATH               = 12
};

enum CalenTexts
{
    SAY_CALEN_SUMMON        = 0,
    SAY_CALEN_BATTLE_START  = 1,
    SAY_CALEN_WINNING       = 3,
    SAY_CALEN_LOSING        = 4,
    SAY_CALEN_DIE           = 5,
    SAY_CALEN_PHASE_3       = 6
};

enum WhelpTexts
{
    EMOTE_WHELP_REVIVE      = 0
};

enum Spells
{
    // Sinestra
    SPELL_HITTIN_YA                   = 94132,
    SPELL_HITTIN_YA_PLAYER            = 94131,
    SPELL_BIRTH                       = 45464,
    SPELL_DRAINED                     = 89350,
    SPELL_CALL_FLAMES                 = 95855,
    SPELL_TWILIGHT_BLAST              = 89280,
    SPELL_TWILIGHT_EXTINCTION         = 86227,
    SPELL_FLAME_BREATH                = 90125,
    SPELL_TWILIGHT_POWER              = 87220,
    SPELL_WRACK                       = 89421,
    SPELL_WRACK_JUMP                  = 89435,
    SPELL_MANA_BARRIER                = 87299,

    // Calen
    SPELL_FIERY_BARRIER_INITIAL       = 87229,
    SPELL_FIERY_BARRIER_VISUAL        = 95791,
    SPELL_FIERY_BARRIER_GROUND_EFFECT = 96431,
    SPELL_ESSENCE_OF_THE_RED          = 87946,
    SPELL_FIERY_RESOLVE               = 87221,
    SPELL_PYRRHIC_FOCUS               = 87323,

    // Shadow Orbs
    SPELL_TWILIGHT_PULSE_PERIODIC     = 92957,
    SPELL_TWILIGHT_SLICER_BEAM        = 92851,
    SPELL_TWILIGHT_INFUSION           = 95564,

    // Twilight Whelps
    SPELL_TWILIGHT_SPIT               = 89299,
    SPELL_TWILIGHT_ESSENCE            = 89284,
    SPELL_TWILIGHT_ESSENCE_INCREASE   = 89288,
    SPELL_PERMANENT_FEIGN_DEATH       = 29266,

    // Pulsing Twilight Egg
    SPELL_TWILIGHT_CARAPACE           = 87654,
    SPELL_TWILIGHT_FLAMES             = 95823,

    // Twilight Spitecaller
    SPELL_UNLEASH_ESSENCE             = 90028,
    SPELL_INDOMITABLE                 = 90045,
    SPELL_INDOMITABLE_VISUAL          = 90044,

    // Twilight Drake
    SPELL_ABSORB_ESSENCE              = 90107
};

enum Creatures
{
    NPC_TWILIGHT_HATCHLING      = 48049,
    NPC_BEAM_CHANNEL_TARGET     = 46835,
    NPC_SHADOW_ORB_1            = 49862,
    NPC_SHADOW_ORB_2            = 49863,
    NPC_FIERY_BARRIER           = 51608,
    NPC_FIRE_STALKER            = 43781
};

enum Events
{
    EVENT_FLAME_BREATH = 1,
    EVENT_SUMMON_WHELPS,
    EVENT_SUMMON_DRAKE,
    EVENT_SUMMON_SPITECALLER,
    EVENT_WRACK,
    EVENT_SUMMON_SHADOW_ORBS,
    EVENT_TWILIGHT_EXTINCTION,
    EVENT_SUMMON_CALEN,
    EVENT_CHANNEL_START,
    EVENT_RECAST_PROTECTION,
    EVENT_RESET_CHECK,

    // Calen
    EVENT_CALEN_CHANNEL,
    EVENT_HEALTH_DEGENERATE,
    EVENT_ESSENCE_OF_THE_RED,

    // Whelps
    EVENT_SPIT,
    EVENT_ESSENCE_INCREASE,
    EVENT_REVIVE,

    // Spitecaller
    EVENT_UNLEASH_ESSENCE
};

enum Phases
{
    PHASE_ONE       = 1,
    PHASE_TWO_INTRO = 2,
    PHASE_TWO       = 3,
    PHASE_THREE     = 4
};

enum Actions
{
    ACTION_PHASE_2_WIN  = 1,
    ACTION_PHASE_2_FAIL = 2,
    ACTION_WHELP_REVIVE = 3
};

enum MovePoints
{
    POINT_SPITECALLER_LEDGE = 1,
    POINT_SPITECALLER_FLOOR = 2
};

std::array<Position, 2> const TwilightEggPos =
{ {
    { -897.065f, -767.644f, 441.882f, 3.383f },
    { -993.588f, -668.238f, 440.249f, 4.511f }
} };

std::array<Position, 5> const WhelpSpawnPos =
{ {
    {  -892.680f, -803.110f, 459.358f, 3.119f },
    {  -960.062f, -859.287f, 460.877f, 2.099f },
    { -1089.101f, -765.012f, 455.267f, 6.266f },
    { -1024.698f, -701.151f, 459.659f, 5.068f },
    {  -949.012f, -725.393f, 459.659f, 3.990f }
} };

std::array<Position, 6> const FireTriggerPos =
{ {
    { -916.001f, -770.773f, 440.206f, 0.233f },
    { -997.433f, -724.154f, 438.415f, 1.662f },
    { -902.476f, -768.835f, 441.141f, 0.233f },
    { -998.209f, -687.032f, 440.657f, 6.184f },
    { -932.122f, -774.599f, 439.697f, 0.233f },
    { -998.840f, -705.729f, 440.121f, 3.227f }
} };

std::array<Position, 3> const SpitecallerPos =
{ {
    { -1117.1098f, -830.493f, 465.746f, 5.9237f },
    { -1058.2380f, -847.424f, 448.815f, 0.6382f },
    { -1016.9870f, -810.272f, 438.593f, 0.8103f }
} };

Position const CalenPos         = { -1015.425f, -810.174f, 438.593f, 0.886497f };
Position const BeamTargetPos    = {  -992.334f, -786.917f, 443.772f, 3.898f };
Position const DrakeSpawnPos    = { -1024.697f, -701.151f, 459.658f, 5.068f };

float const EncounterRange = 200.0f;

// Wrack and the Shadow Orbs skip the tank (Hittin' Ya marker / current victim) and the Twilight Infusion targets.
Unit* SelectSinestraTarget(Creature* sinestra, ObjectGuid exclude = ObjectGuid::Empty)
{
    std::vector<Player*> candidates;
    std::vector<Player*> fallback;
    for (auto const& ref : sinestra->GetMap()->GetPlayers())
    {
        Player* player = ref.GetSource();
        if (!player || !player->IsAlive() || player->IsGameMaster() || player->GetGUID() == exclude
            || !sinestra->IsWithinDistInMap(player, EncounterRange))
            continue;

        fallback.push_back(player);
        if (player != sinestra->GetVictim() && !player->HasAura(SPELL_HITTIN_YA_PLAYER)
            && !player->HasAura(SPELL_TWILIGHT_INFUSION))
            candidates.push_back(player);
    }

    if (!candidates.empty())
        return Acore::Containers::SelectRandomContainerElement(candidates);
    if (!fallback.empty())
        return Acore::Containers::SelectRandomContainerElement(fallback);
    return nullptr;
}

struct boss_sinestra : public BossAI
{
    boss_sinestra(Creature* creature) : BossAI(creature, DATA_SINESTRA)
    {
        _introDone = false;
        _eggCounter = 0;
        _inEggPhase = false;
        _barrier = 0;
    }

    void Reset() override
    {
        _Reset();
        _eggCounter = 0;
        _inEggPhase = false;
        _barrier = 0;
        me->SetReactState(REACT_PASSIVE);

        bool chogallDone = instance->GetBossState(DATA_CHOGALL) == DONE;
        if (chogallDone)
            _introDone = true;
        me->SetVisible(_introDone);

        me->SetHealth(me->CountPctFromMaxHealth(60));
        DoCastSelf(SPELL_DRAINED, true);

        for (Position const& pos : TwilightEggPos)
            me->SummonCreature(NPC_PULSING_TWILIGHT_EGG, pos, TEMPSUMMON_DEAD_DESPAWN);

        for (Position const& pos : FireTriggerPos)
            me->SummonCreature(NPC_FIRE_STALKER, pos, TEMPSUMMON_MANUAL_DESPAWN);
    }

    void MoveInLineOfSight(Unit* who) override
    {
        if (!_introDone && who->IsPlayer() && !who->ToPlayer()->IsGameMaster() && me->IsWithinDistInMap(who, 80.0f)
            && instance->GetBossState(DATA_CHOGALL) == DONE)
        {
            _introDone = true;
            me->SetVisible(true);
            Talk(SAY_INTRO);
            DoCastSelf(SPELL_BIRTH);
        }
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        me->SetReactState(REACT_AGGRESSIVE);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me, 1);
        DoCastSelf(SPELL_HITTIN_YA, true);
        DoCastSelf(SPELL_CALL_FLAMES);
        ScheduleGroundPhase(PHASE_ONE, 15s);
        events.ScheduleEvent(EVENT_RESET_CHECK, 2s);
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);

        switch (summon->GetEntry())
        {
            case NPC_PULSING_TWILIGHT_EGG:
                summon->SetReactState(REACT_PASSIVE);
                ProtectEgg(summon);
                break;
            case NPC_BEAM_CHANNEL_TARGET:
            case NPC_FIRE_STALKER:
                summon->SetReactState(REACT_PASSIVE);
                break;
            case NPC_TWILIGHT_DRAKE:
                summon->SetSpeed(MOVE_RUN, 4.0f);
                summon->SetSpeed(MOVE_FLIGHT, 4.0f);
                DoZoneInCombat(summon);
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 1, EncounterRange, true))
                    summon->AI()->AttackStart(target);
                break;
            case NPC_SHADOW_ORB_1:
            case NPC_SHADOW_ORB_2:
                summon->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_ATTACK_ME, true);
                summon->ApplySpellImmune(0, IMMUNITY_STATE, SPELL_AURA_MOD_TAUNT, true);
                break;
            default:
                break;
        }
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        if (summon->GetEntry() != NPC_PULSING_TWILIGHT_EGG || ++_eggCounter < 2)
            return;

        if (Creature* calen = instance->GetCreature(DATA_CALEN))
            if (calen->IsAIEnabled)
                calen->AI()->DoAction(ACTION_PHASE_2_WIN);

        me->RemoveAurasDueToSpell(SPELL_DRAINED);
        me->RemoveAurasDueToSpell(SPELL_MANA_BARRIER);
        me->InterruptNonMeleeSpells(false);
        me->RemoveAurasDueToSpell(SPELL_TWILIGHT_POWER);
        summons.DespawnEntry(NPC_BEAM_CHANNEL_TARGET);
        _inEggPhase = false;

        events.CancelEvent(EVENT_RECAST_PROTECTION);
        events.CancelEvent(EVENT_SUMMON_DRAKE);
        events.CancelEvent(EVENT_SUMMON_SPITECALLER);
        ScheduleGroundPhase(PHASE_THREE, 3s);
        me->m_Events.AddEventAtOffset([this]()
        {
            DoCastSelf(SPELL_CALL_FLAMES, true);
        }, 1s);

        if (Unit* target = SelectTarget(SelectTargetMethod::MaxThreat))
            AttackStart(target);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        _EnterEvadeMode(why);
        summons.DespawnAll();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        me->DespawnOnEvade(30s);
    }

    void JustDied(Unit* /*killer*/) override
    {
        Talk(SAY_DEATH);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        _JustDied();
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            Talk(urand(SAY_SLAY_1, SAY_SLAY_2));
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/,
        SpellSchoolMask /*damageSchoolMask*/) override
    {
        if (events.IsInPhase(PHASE_ONE) && me->HealthBelowPctDamaged(31, damage))
        {
            Talk(SAY_PHASE_2_START);
            events.SetPhase(PHASE_TWO_INTRO);
            events.CancelEvent(EVENT_FLAME_BREATH);
            events.CancelEvent(EVENT_SUMMON_WHELPS);
            events.CancelEvent(EVENT_WRACK);
            events.CancelEvent(EVENT_SUMMON_SHADOW_ORBS);
            me->SetReactState(REACT_PASSIVE);
            me->InterruptNonMeleeSpells(false);
            me->AttackStop();
            DoCastSelf(SPELL_MANA_BARRIER, true);
            summons.DespawnEntry(NPC_SHADOW_ORB_1);
            summons.DespawnEntry(NPC_SHADOW_ORB_2);
            _barrier = me->GetMaxHealth();
            events.ScheduleEvent(EVENT_TWILIGHT_EXTINCTION, 8s);
            return;
        }

        if (!events.IsInPhase(PHASE_TWO_INTRO) && !events.IsInPhase(PHASE_TWO))
            return;

        // Mana Barrier: the damage drains the barrier instead of her health.
        uint32 drained = damage;
        damage = 0;
        if (_inEggPhase || !events.IsInPhase(PHASE_TWO))
            return;

        _barrier = _barrier > drained ? _barrier - drained : 0;
        if (_barrier > me->GetMaxHealth() / 4)
            return;

        _inEggPhase = true;
        for (ObjectGuid const& guid : summons)
            if (Creature* egg = ObjectAccessor::GetCreature(*me, guid))
                if (egg->GetEntry() == NPC_PULSING_TWILIGHT_EGG && egg->IsAlive())
                    ExposeEgg(egg);

        Talk(urand(SAY_SPECIAL_1, SAY_SPECIAL_3));
        events.ScheduleEvent(EVENT_RECAST_PROTECTION, 30s);
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_PHASE_2_FAIL)
            return;

        Talk(SAY_WINNING);
        me->InterruptNonMeleeSpells(false);
        DoCastSelf(SPELL_TWILIGHT_EXTINCTION);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING) && !events.IsInPhase(PHASE_TWO))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_WRACK:
                    if (Unit* target = SelectSinestraTarget(me))
                        DoCast(target, SPELL_WRACK);
                    events.Repeat(61s);
                    break;
                case EVENT_SUMMON_WHELPS:
                    Talk(SAY_SUMMON);
                    for (Position const& pos : WhelpSpawnPos)
                        me->SummonCreature(NPC_TWILIGHT_HATCHLING, pos, TEMPSUMMON_MANUAL_DESPAWN);
                    events.Repeat(50s);
                    break;
                case EVENT_FLAME_BREATH:
                    DoCastVictim(SPELL_FLAME_BREATH);
                    events.Repeat(21s);
                    break;
                case EVENT_SUMMON_SHADOW_ORBS:
                    SummonShadowOrbs();
                    events.Repeat(28s);
                    break;
                case EVENT_TWILIGHT_EXTINCTION:
                    for (ObjectGuid const& guid : summons)
                        if (Creature* stalker = ObjectAccessor::GetCreature(*me, guid))
                            if (stalker->GetEntry() == NPC_FIRE_STALKER)
                                stalker->RemoveAllAuras();

                    events.SetPhase(PHASE_TWO);
                    DoCastSelf(SPELL_TWILIGHT_EXTINCTION);
                    events.ScheduleEvent(EVENT_SUMMON_CALEN, 9s);
                    events.ScheduleEvent(EVENT_CHANNEL_START, 19500ms);
                    break;
                case EVENT_SUMMON_CALEN:
                    me->SummonCreature(NPC_CALEN, CalenPos, TEMPSUMMON_MANUAL_DESPAWN);
                    me->SummonCreature(NPC_BEAM_CHANNEL_TARGET, BeamTargetPos, TEMPSUMMON_MANUAL_DESPAWN);
                    break;
                case EVENT_CHANNEL_START:
                    me->SetReactState(REACT_AGGRESSIVE);
                    if (Creature* channelTarget = me->FindNearestCreature(NPC_BEAM_CHANNEL_TARGET, 100.0f))
                        DoCast(channelTarget, SPELL_TWILIGHT_POWER);
                    if (Creature* calen = instance->GetCreature(DATA_CALEN))
                        if (calen->IsAIEnabled)
                            calen->AI()->Talk(SAY_CALEN_BATTLE_START);
                    events.ScheduleEvent(EVENT_SUMMON_DRAKE, 12s, 18s);
                    events.ScheduleEvent(EVENT_SUMMON_SPITECALLER, 12s, 18s);
                    break;
                case EVENT_SUMMON_DRAKE:
                    me->SummonCreature(NPC_TWILIGHT_DRAKE, DrakeSpawnPos, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10000);
                    events.Repeat(30s);
                    break;
                case EVENT_SUMMON_SPITECALLER:
                    me->SummonCreature(NPC_TWILIGHT_SPITECALLER, SpitecallerPos[0], TEMPSUMMON_CORPSE_TIMED_DESPAWN,
                        10000);
                    events.Repeat(30s);
                    break;
                case EVENT_RECAST_PROTECTION:
                    for (ObjectGuid const& guid : summons)
                        if (Creature* egg = ObjectAccessor::GetCreature(*me, guid))
                            if (egg->GetEntry() == NPC_PULSING_TWILIGHT_EGG && egg->IsAlive())
                                ProtectEgg(egg);
                    _barrier = me->GetMaxHealth();
                    _inEggPhase = false;
                    break;
                case EVENT_RESET_CHECK:
                {
                    bool playerFound = false;
                    for (auto const& ref : me->GetMap()->GetPlayers())
                    {
                        Player* player = ref.GetSource();
                        if (player && player->IsAlive() && !player->IsGameMaster()
                            && me->GetDistance2d(player) < 100.0f)
                        {
                            playerFound = true;
                            break;
                        }
                    }

                    if (!playerFound)
                    {
                        EnterEvadeMode(EVADE_REASON_NO_HOSTILES);
                        return;
                    }
                    events.Repeat(2s);
                    break;
                }
                default:
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING) && !events.IsInPhase(PHASE_TWO))
                return;
        }

        if (!events.IsInPhase(PHASE_ONE) && !events.IsInPhase(PHASE_THREE))
            return;

        // Twilight Blast at whoever she cannot reach in melee.
        Unit* victim = me->GetVictim();
        if (victim && !me->IsWithinMeleeRange(victim) && me->isAttackReady() && !me->HasUnitState(UNIT_STATE_CASTING))
        {
            DoCastVictim(SPELL_TWILIGHT_BLAST);
            me->resetAttackTimer();
            return;
        }

        DoMeleeAttackIfReady();
    }

private:
    void ScheduleGroundPhase(Phases phase, Milliseconds firstWrack)
    {
        events.SetPhase(phase);
        events.ScheduleEvent(EVENT_WRACK, firstWrack);
        events.ScheduleEvent(EVENT_SUMMON_WHELPS, 16s);
        events.ScheduleEvent(EVENT_FLAME_BREATH, 21s);
        events.ScheduleEvent(EVENT_SUMMON_SHADOW_ORBS, 29s);
    }

    void ProtectEgg(Creature* egg)
    {
        egg->InterruptNonMeleeSpells(false);
        egg->RemoveAurasDueToSpell(SPELL_TWILIGHT_INFUSION);
        egg->CastSpell(egg, SPELL_TWILIGHT_CARAPACE, true);
        egg->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        egg->SetImmuneToPC(true);
    }

    void ExposeEgg(Creature* egg)
    {
        egg->RemoveAurasDueToSpell(SPELL_TWILIGHT_CARAPACE);
        egg->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        egg->SetImmuneToPC(false);
        DoZoneInCombat(egg);
        egg->CastSpell(me, SPELL_TWILIGHT_INFUSION, true);
    }

    // Two orbs next to two players: they lock on after 2 s, follow them and slice the line between them.
    void SummonShadowOrbs()
    {
        Unit* target1 = SelectSinestraTarget(me);
        Unit* target2 = SelectSinestraTarget(me, target1 ? target1->GetGUID() : ObjectGuid::Empty);
        if (!target1 || !target2)
            return;

        Creature* orb1 = me->SummonCreature(NPC_SHADOW_ORB_1, target1->GetNearPosition(3.0f, 0.0f),
            TEMPSUMMON_TIMED_DESPAWN, 30000);
        Creature* orb2 = me->SummonCreature(NPC_SHADOW_ORB_2, target2->GetNearPosition(3.0f, 0.0f),
            TEMPSUMMON_TIMED_DESPAWN, 30000);
        if (!orb1 || !orb2)
            return;

        StartOrb(orb1, target1->GetGUID());
        StartOrb(orb2, target2->GetGUID());

        ObjectGuid orb2GUID = orb2->GetGUID();
        orb1->m_Events.AddEventAtOffset([orb1, orb2GUID]()
        {
            Creature* other = ObjectAccessor::GetCreature(*orb1, orb2GUID);
            if (!other)
                return;

            orb1->AddAura(SPELL_TWILIGHT_PULSE_PERIODIC, orb1);
            other->AddAura(SPELL_TWILIGHT_PULSE_PERIODIC, other);
            orb1->CastSpell(other, SPELL_TWILIGHT_SLICER_BEAM, true);
            other->CastSpell(orb1, SPELL_TWILIGHT_SLICER_BEAM, true);
            orb1->DespawnOrUnsummon(11500ms);
            other->DespawnOrUnsummon(11500ms);
        }, 3900ms);
    }

    void StartOrb(Creature* orb, ObjectGuid targetGUID)
    {
        orb->SetReactState(REACT_PASSIVE);
        DoZoneInCombat(orb);
        orb->m_Events.AddEventAtOffset([orb, targetGUID]()
        {
            Player* target = ObjectAccessor::GetPlayer(*orb, targetGUID);
            if (!target || !target->IsAlive())
                return;

            orb->CastSpell(target, SPELL_TWILIGHT_INFUSION, true);
            orb->GetMotionMaster()->MoveFollow(target, 0.1f, float(M_PI));
        }, 2s);
    }

    bool _introDone;
    uint8 _eggCounter;
    bool _inEggPhase;
    uint32 _barrier;
};

struct npc_calen : public ScriptedAI
{
    npc_calen(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()) { }

    void Reset() override
    {
        _warned = false;
        _dying = false;
        _healthToRemove = 0;
        me->SetReactState(REACT_PASSIVE);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        Talk(SAY_CALEN_SUMMON);
        DoCastSelf(SPELL_FIERY_BARRIER_INITIAL, true);
        DoCastSelf(SPELL_PYRRHIC_FOCUS, true);
        _healthToRemove = std::max<uint32>(1, uint32(me->GetMaxHealth() * 0.0083f));
        _events.ScheduleEvent(EVENT_CALEN_CHANNEL, 25s);
    }

    void JustSummoned(Creature* summon) override
    {
        if (summon->GetEntry() != NPC_FIERY_BARRIER)
            return;

        summon->SetObjectScale(0.1f);
        summon->m_Events.AddEventAtOffset([summon]() { summon->SetObjectScale(1.0f); }, 1500ms);
        summon->m_Events.AddEventAtOffset([summon]()
        {
            summon->CastSpell(summon, SPELL_FIERY_BARRIER_VISUAL, true);
        }, 2s);
        summon->m_Events.AddEventAtOffset([summon]()
        {
            summon->CastSpell(summon, SPELL_FIERY_BARRIER_GROUND_EFFECT, true);
        }, 4s);
        summon->DespawnOrUnsummon(27s);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_PHASE_2_WIN)
            return;

        _events.CancelEvent(EVENT_HEALTH_DEGENERATE);
        Talk(SAY_CALEN_WINNING);
        _events.ScheduleEvent(EVENT_ESSENCE_OF_THE_RED, 24s);
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_CALEN_CHANNEL:
                    _instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me, 2);
                    if (Creature* channelTarget = me->FindNearestCreature(NPC_BEAM_CHANNEL_TARGET, 100.0f))
                        DoCast(channelTarget, SPELL_FIERY_RESOLVE);
                    me->RemoveAurasDueToSpell(SPELL_FIERY_BARRIER_INITIAL);
                    _events.ScheduleEvent(EVENT_HEALTH_DEGENERATE, 1s);
                    break;
                case EVENT_HEALTH_DEGENERATE:
                    me->SetHealth(me->GetHealth() > _healthToRemove ? me->GetHealth() - _healthToRemove : 1);
                    if (!_warned && HealthBelowPct(50))
                    {
                        _warned = true;
                        Talk(SAY_CALEN_LOSING);
                    }

                    if (!_dying && HealthBelowPct(25))
                    {
                        _dying = true;
                        Talk(SAY_CALEN_DIE);
                        if (Creature* sinestra = _instance->GetCreature(DATA_SINESTRA))
                            if (sinestra->IsAIEnabled)
                                sinestra->AI()->DoAction(ACTION_PHASE_2_FAIL);
                        me->KillSelf();
                        return;
                    }
                    _events.Repeat(1s);
                    break;
                case EVENT_ESSENCE_OF_THE_RED:
                    Talk(SAY_CALEN_PHASE_3);
                    DoCastAOE(SPELL_ESSENCE_OF_THE_RED, true);
                    me->DespawnOrUnsummon(100ms);
                    break;
                default:
                    break;
            }
        }
    }

private:
    InstanceScript* _instance;
    EventMap _events;
    bool _warned = false;
    bool _dying = false;
    uint32 _healthToRemove = 0;
};

struct npc_sinestra_twilight_whelps : public ScriptedAI
{
    npc_sinestra_twilight_whelps(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _reviveInProgress = false;
        me->SetCanFly(true);
        me->SetDisableGravity(true);
    }

    void IsSummonedBy(WorldObject* summoner) override
    {
        me->SetReactState(REACT_AGGRESSIVE);
        DoZoneInCombat();
        if (Creature* sinestra = summoner ? summoner->ToCreature() : nullptr)
            if (sinestra->IsAIEnabled)
                if (Unit* target = sinestra->AI()->SelectTarget(SelectTargetMethod::Random, 0, 100.0f, true))
                    AttackStart(target);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _events.ScheduleEvent(EVENT_SPIT, 5s);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void DoAction(int32 action) override
    {
        if (action != ACTION_WHELP_REVIVE || _reviveInProgress || !me->HasAura(SPELL_PERMANENT_FEIGN_DEATH))
            return;

        _reviveInProgress = true;
        _events.Reset();
        _events.ScheduleEvent(EVENT_REVIVE, 3s);
        Talk(EMOTE_WHELP_REVIVE);
    }

    // The whelps do not die: they collapse into a pool of Twilight Essence that another pool can revive.
    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/,
        SpellSchoolMask /*damageSchoolMask*/) override
    {
        if (damage < me->GetHealth())
            return;

        damage = 0;
        if (me->HasAura(SPELL_PERMANENT_FEIGN_DEATH))
            return;

        _events.Reset();
        me->RemoveAllAuras();
        me->AttackStop();
        me->SetReactState(REACT_PASSIVE);
        me->SetHealth(me->GetMaxHealth());
        me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        me->SetImmuneToPC(true);
        me->SetControlled(true, UNIT_STATE_ROOT);
        me->SetDisplayId(11686);
        DoCastSelf(SPELL_PERMANENT_FEIGN_DEATH, true);
        _events.ScheduleEvent(EVENT_ESSENCE_INCREASE, 30s);
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        if (me->HasAura(SPELL_PERMANENT_FEIGN_DEATH) && !me->HasAura(SPELL_TWILIGHT_ESSENCE))
            me->AddAura(SPELL_TWILIGHT_ESSENCE, me);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_SPIT:
                    DoCastVictim(SPELL_TWILIGHT_SPIT);
                    _events.Repeat(5s);
                    break;
                case EVENT_ESSENCE_INCREASE:
                    me->AddAura(SPELL_TWILIGHT_ESSENCE_INCREASE, me);
                    _events.Repeat(15s);
                    break;
                case EVENT_REVIVE:
                    _reviveInProgress = false;
                    me->SetDisplayId(me->GetNativeDisplayId());
                    me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
                    me->SetImmuneToPC(false);
                    me->SetControlled(false, UNIT_STATE_ROOT);
                    me->RemoveAurasDueToSpell(SPELL_PERMANENT_FEIGN_DEATH);
                    me->RemoveAurasDueToSpell(SPELL_TWILIGHT_ESSENCE);
                    me->RemoveAurasDueToSpell(SPELL_TWILIGHT_ESSENCE_INCREASE);
                    me->SetReactState(REACT_AGGRESSIVE);
                    DoZoneInCombat();
                    _events.ScheduleEvent(EVENT_SPIT, 5s);
                    break;
                default:
                    break;
            }
        }

        if (!me->HasAura(SPELL_PERMANENT_FEIGN_DEATH) && UpdateVictim())
            DoMeleeAttackIfReady();
    }

private:
    EventMap _events;
    bool _reviveInProgress = false;
};

struct npc_spitecaller : public ScriptedAI
{
    npc_spitecaller(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _interruptCount = 0;
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        me->SetImmuneToAll(true);
        DoCastSelf(SPELL_INDOMITABLE_VISUAL, true);
        me->SetSpeed(MOVE_RUN, 3.0f);
        me->SetSpeed(MOVE_WALK, 3.0f);
        me->GetMotionMaster()->MovePoint(POINT_SPITECALLER_LEDGE, SpitecallerPos[1], FORCED_MOVEMENT_NONE, 0.0f, false);
    }

    // Interrupted or crowd-controlled twice (or interrupted once by an interrupt): Indomitable.
    void SpellHit(Unit* /*caster*/, SpellInfo const* spellInfo) override
    {
        uint64 mechanics = spellInfo->GetAllEffectsMechanicMask();
        if (mechanics & (UI64LIT(1) << MECHANIC_INTERRUPT))
        {
            DoCastSelf(SPELL_INDOMITABLE, true);
            return;
        }

        uint64 const control = (UI64LIT(1) << MECHANIC_DISORIENTED) | (UI64LIT(1) << MECHANIC_SILENCE)
            | (UI64LIT(1) << MECHANIC_STUN) | (UI64LIT(1) << MECHANIC_KNOCKOUT) | (UI64LIT(1) << MECHANIC_GRIP)
            | (UI64LIT(1) << MECHANIC_FEAR);
        if (!(mechanics & control))
            return;

        me->InterruptNonMeleeSpells(false);
        if (++_interruptCount > 1)
            DoCastSelf(SPELL_INDOMITABLE, true);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE)
            return;

        if (id == POINT_SPITECALLER_LEDGE)
        {
            me->m_Events.AddEventAtOffset([this]()
            {
                me->GetMotionMaster()->MovePoint(POINT_SPITECALLER_FLOOR, SpitecallerPos[2], FORCED_MOVEMENT_NONE, 0.0f,
                    false);
            }, 100ms);
        }
        else if (id == POINT_SPITECALLER_FLOOR)
        {
            me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
            me->SetImmuneToAll(false);
            me->SetSpeed(MOVE_RUN, 1.1f);
            me->SetSpeed(MOVE_WALK, 1.1f);
            me->SetReactState(REACT_AGGRESSIVE);
            DoZoneInCombat();
            _events.ScheduleEvent(EVENT_UNLEASH_ESSENCE, 8s);
        }
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = _events.ExecuteEvent())
        {
            if (eventId != EVENT_UNLEASH_ESSENCE)
                continue;

            _interruptCount = 0;
            DoCastSelf(SPELL_UNLEASH_ESSENCE);
            _events.Repeat(8s);
        }

        DoMeleeAttackIfReady();
    }

private:
    EventMap _events;
    uint8 _interruptCount = 0;
};

// 89421 / 92955 - Wrack, 89435 / 92956 - Wrack (jump): damage grows each tick; a dispel bounces it to two players.
class spell_sinestra_wrack : public AuraScript
{
    PrepareAuraScript(spell_sinestra_wrack);

    void OnUpdate(AuraEffect* aurEff)
    {
        if (!_tickAmount)
            _tickAmount = aurEff->GetAmount();
        aurEff->SetAmount(_tickAmount * int32(std::max<uint32>(1, aurEff->GetTickNumber())));
    }

    void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_ENEMY_SPELL)
            return;

        Unit* target = GetTarget();
        Unit* caster = GetCaster();
        int32 remaining = GetDuration();
        if (!caster || !caster->IsAlive() || remaining <= 0)
            return;

        uint32 jumpId = sSpellMgr->GetSpellIdForDifficulty(SPELL_WRACK_JUMP, caster);
        uint32 wrackId = sSpellMgr->GetSpellIdForDifficulty(SPELL_WRACK, caster);
        std::list<Player*> players;
        for (auto const& ref : target->GetMap()->GetPlayers())
        {
            Player* player = ref.GetSource();
            if (player && player != target && player->IsAlive() && !player->IsGameMaster()
                && target->IsWithinDistInMap(player, 30.0f) && !player->HasAura(jumpId) && !player->HasAura(wrackId))
                players.push_back(player);
        }

        Acore::Containers::RandomResize(players, 2);
        for (Player* player : players)
        {
            if (Aura* aura = caster->AddAura(jumpId, player))
            {
                aura->SetMaxDuration(remaining);
                aura->SetDuration(remaining);
            }
        }
    }

    void Register() override
    {
        OnEffectUpdatePeriodic += AuraEffectUpdatePeriodicFn(spell_sinestra_wrack::OnUpdate, EFFECT_0,
            SPELL_AURA_PERIODIC_DAMAGE);
        OnEffectRemove += AuraEffectRemoveFn(spell_sinestra_wrack::OnRemove, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE,
            AURA_EFFECT_HANDLE_REAL);
    }

    int32 _tickAmount = 0;
};

// 86227 - Twilight Extinction: the blast (effect 1 base points, 86226) when the cast's aura ends.
class spell_twilight_extinction : public AuraScript
{
    PrepareAuraScript(spell_twilight_extinction);

    void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (Unit* caster = GetCaster())
            if (caster->IsAlive())
                caster->CastSpell(caster, uint32(GetSpellInfo()->Effects[EFFECT_1].CalcValue()), true);
    }

    void Register() override
    {
        OnEffectRemove += AuraEffectRemoveFn(spell_twilight_extinction::OnRemove, EFFECT_0,
            SPELL_AURA_MOD_DAMAGE_PERCENT_TAKEN, AURA_EFFECT_HANDLE_REAL);
    }
};

// 95855 - Call Flames: the fire stalkers light up a second later.
class spell_call_flames : public SpellScript
{
    PrepareSpellScript(spell_call_flames);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject* object) { return object->GetEntry() != NPC_FIRE_STALKER; });
    }

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        Unit* stalker = GetHitUnit();
        if (!stalker)
            return;

        stalker->m_Events.AddEventAtOffset([stalker]()
        {
            stalker->CastSpell(stalker, SPELL_TWILIGHT_FLAMES, true);
        }, 1s);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_call_flames::FilterTargets, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENTRY);
        OnEffectHitTarget += SpellEffectFn(spell_call_flames::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 92852 / 92954 - Twilight Slicer: only the players on the line between the two Shadow Orbs.
class spell_twilight_pulse_selector : public SpellScript
{
    PrepareSpellScript(spell_twilight_pulse_selector);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject* object)
        {
            Unit* unit = object->ToUnit();
            if (!unit)
                return true;

            Creature* orb1 = unit->FindNearestCreature(NPC_SHADOW_ORB_1, 200.0f);
            Creature* orb2 = unit->FindNearestCreature(NPC_SHADOW_ORB_2, 200.0f);
            return !orb1 || !orb2 || !unit->IsInBetween(orb1, orb2, 1.5f);
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(
            spell_twilight_pulse_selector::FilterTargets, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

// 88146 / 92950 - Twilight Essence (pool tick): revives collapsed whelps in the pool, feeds Twilight Drakes, burns
// the players standing in it. The pool's radius follows the whelp's scale.
class spell_twilight_essence_selector : public SpellScript
{
    PrepareSpellScript(spell_twilight_essence_selector);

    float PoolRadius()
    {
        return 5.0f * GetCaster()->GetObjectScale();
    }

    void FilterNpcs(std::list<WorldObject*>& targets)
    {
        Unit* caster = GetCaster();
        float radius = PoolRadius();
        targets.remove_if([caster, radius](WorldObject* object)
        {
            Unit* unit = object->ToUnit();
            if (!unit || unit == caster)
                return true;
            if (unit->GetEntry() == NPC_TWILIGHT_DRAKE)
                return !unit->IsAlive() || caster->GetExactDist2d(unit) >= radius;
            if (unit->GetEntry() == NPC_TWILIGHT_HATCHLING)
                return caster->GetExactDist2d(unit) >= radius;
            return true;
        });
    }

    void FilterDamageTargets(std::list<WorldObject*>& targets)
    {
        Unit* caster = GetCaster();
        float radius = PoolRadius();
        targets.remove_if([caster, radius](WorldObject* object) { return caster->GetExactDist2d(object) > radius; });
    }

    void HandleEffect(SpellEffIndex /*effIndex*/)
    {
        Creature* target = GetHitUnit() ? GetHitUnit()->ToCreature() : nullptr;
        Creature* caster = GetCaster()->ToCreature();
        if (!target || !caster || !target->IsAIEnabled)
            return;

        if (target->GetEntry() == NPC_TWILIGHT_HATCHLING)
            target->AI()->DoAction(ACTION_WHELP_REVIVE);
        else if (target->GetEntry() == NPC_TWILIGHT_DRAKE && target->IsAlive())
        {
            if (Aura* essence = caster->GetAura(SPELL_TWILIGHT_ESSENCE_INCREASE, caster->GetGUID()))
            {
                uint8 stacks = essence->GetStackAmount();
                if (stacks <= 4)
                {
                    caster->DespawnOrUnsummon();
                    return;
                }
                essence->SetStackAmount(stacks - 4);
            }
            target->CastSpell(target, SPELL_ABSORB_ESSENCE, true);
        }
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_twilight_essence_selector::FilterNpcs, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENTRY);
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_twilight_essence_selector::FilterDamageTargets,
            EFFECT_1, TARGET_UNIT_SRC_AREA_ENEMY);
        OnEffectHitTarget += SpellEffectFn(spell_twilight_essence_selector::HandleEffect, EFFECT_0,
            SPELL_EFFECT_APPLY_AURA);
    }
};
}

void AddSC_boss_sinestra()
{
    using namespace BastionOfTwilight;
    using namespace BastionOfTwilight::Sinestra;
    RegisterBastionOfTwilightCreatureAI(boss_sinestra);
    RegisterBastionOfTwilightCreatureAI(npc_calen);
    RegisterBastionOfTwilightCreatureAI(npc_sinestra_twilight_whelps);
    RegisterBastionOfTwilightCreatureAI(npc_spitecaller);
    RegisterSpellScript(spell_sinestra_wrack);
    RegisterSpellScriptWithArgs(spell_sinestra_wrack, "spell_sinestra_wrack_jump");
    RegisterSpellScript(spell_twilight_extinction);
    RegisterSpellScript(spell_call_flames);
    RegisterSpellScript(spell_twilight_pulse_selector);
    RegisterSpellScript(spell_twilight_essence_selector);
}
