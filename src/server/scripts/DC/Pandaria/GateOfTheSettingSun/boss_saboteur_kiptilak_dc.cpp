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
 * Gate of the Setting Sun (map 962): Saboteur Kip'tilak and the mantid munitions.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/GateOfTheSettingSun/boss_saboteur_kiptilak.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   boss_saboteur_kiptilak             creature 56906
 *   npc_munition_explosion_bunny       creatures 56911, 56918-56920 and 59205-59208
 *   spell_kiptilak_sabotage            107268
 *   at_first_door                      area trigger 8359
 *
 * The fight: he plants stable munitions. Whatever explodes sends four fire balls to the four sides, and a fire ball
 * sets off every munition it touches. Sabotage makes a player explode after five seconds. At 70 and at 30 % he plants
 * five more munitions and all of them go off.
 *
 * DC deltas vs LoA:
 *   * He walks his round with single moves and starts it again by himself after a wipe.
 *   * The fire balls follow the ground (LoA: fixed heights for two directions of one corridor).
 *   * The blast of Sabotage comes from the boss, so that it counts as his.
 *   * Playerbots that are still outside when the walls close are put into the room.
 */

#include "AreaTriggerScript.h"
#include "MotionMaster.h"
#include "Random.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "TemporarySummon.h"
#include "../pandaria_script_helpers.h"
#include "gate_of_the_setting_sun_dc.h"
#include <cmath>
#include <list>

namespace GateOfTheSettingSun::Kiptilak
{
enum Texts
{
    SAY_INTRO                       = 0,
    SAY_AGGRO                       = 1,
    SAY_SLAY                        = 2,
    SAY_DEATH                       = 3,
    SAY_WORLD_IN_FLAMES             = 4
};

enum Spells
{
    SPELL_PLANT_EXPLOSIVE           = 107187,
    SPELL_SABOTAGE                  = 107268,
    SPELL_PLAYER_EXPLOSION          = 113654,       // the four fire balls of a sabotaged player

    SPELL_STABLE_MUNITION           = 109987,
    SPELL_FIRE_BALL                 = 107216,
    SPELL_FIRE_BALL_HIT             = 107215
};

enum Points
{
    POINT_PATROL                    = 1
};

Position const RoomCenter = { 721.7f, 2304.6f, 388.0f, 0.0f };
Position const InsidePos = { 721.7f, 2290.0f, 388.1f, 1.57f };
float const RoomRadius = 45.0f;

Position const PatrolPoints[] =
{
    { 721.697f, 2329.171f, 388.002f, 0.0f },
    { 697.205f, 2304.709f, 388.034f, 0.0f },
    { 746.597f, 2304.626f, 387.947f, 0.0f }
};

// Every munition goes off through the same door: once, and never twice in a chain.
void SetOffMunition(Creature* munition)
{
    if (!munition->HasAura(SPELL_STABLE_MUNITION))
        return;

    munition->RemoveAurasDueToSpell(SPELL_STABLE_MUNITION);
    munition->CastSpell(munition, SPELL_MUNITION_EXPLOSION, true);
    munition->DespawnOrUnsummon(2s);
}

// 56906 - Saboteur Kip'tilak
struct boss_saboteur_kiptilak : public BossAI
{
    enum Events
    {
        EVENT_EXPLOSIVES            = 1,
        EVENT_SABOTAGE,
        EVENT_WORLD_IN_FLAMES,
        EVENT_WIPE_CHECK
    };

    boss_saboteur_kiptilak(Creature* creature) : BossAI(creature, DATA_KIPTILAK) { }

    void Reset() override
    {
        _flames = 0;
        _flamesPlanted = false;
        _patrolTimer = 2 * IN_MILLISECONDS;
        _Reset();
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_INTRO || _introDone)
            return;

        _introDone = true;
        DCPandaria::SayIfText(me, SAY_INTRO);
    }

    void JustEngagedWith(Unit* who) override
    {
        _JustEngagedWith(who);
        DCPandaria::SayIfText(me, SAY_AGGRO);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        DCPandariaGSS::PullBotsInside(me->GetMap(), RoomCenter, 26.0f, 80.0f, InsidePos);

        events.ScheduleEvent(EVENT_EXPLOSIVES, 7500ms, 10s);
        events.ScheduleEvent(EVENT_SABOTAGE, 22500ms, 30s);
        events.ScheduleEvent(EVENT_WIPE_CHECK, 5s);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        BossAI::EnterEvadeMode(why);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            DCPandaria::SayIfText(me, SAY_SLAY);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        DCPandaria::SayIfText(me, SAY_DEATH);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/,
        SpellSchoolMask /*school*/) override
    {
        if (_flames >= 2 || !me->IsInCombat() || !me->HealthBelowPctDamaged(_flames ? 30 : 70, damage))
            return;

        ++_flames;
        events.ScheduleEvent(EVENT_WORLD_IN_FLAMES, 1ms);
    }

    void JustSummoned(Creature* summon) override
    {
        // The munitions are no fighters: no call into the fight for them.
        summons.Summon(summon);
        if (summon->GetEntry() != NPC_STABLE_MUNITION)
            return;

        summon->SetReactState(REACT_PASSIVE);
        summon->AddAura(SPELL_STABLE_MUNITION, summon);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == POINT_PATROL && !me->IsInCombat())
            _patrolTimer = 100;
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
        {
            Patrol(diff);
            return;
        }

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 const eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_EXPLOSIVES:
                    PlantExplosives(3);
                    events.ScheduleEvent(EVENT_EXPLOSIVES, 10s, 11s);
                    break;
                case EVENT_SABOTAGE:
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 40.0f, true))
                        DoCast(target, SPELL_SABOTAGE);
                    events.ScheduleEvent(EVENT_SABOTAGE, 22500ms, 30s);
                    break;
                case EVENT_WORLD_IN_FLAMES:
                    WorldInFlames();
                    break;
                case EVENT_WIPE_CHECK:
                    if (!me->IsWithinDist2d(&RoomCenter, RoomRadius)
                        || DCPandariaGSS::IsWipe(me->GetMap(), RoomCenter, RoomRadius))
                    {
                        EnterEvadeMode(EVADE_REASON_BOUNDARY);
                        return;
                    }
                    events.ScheduleEvent(EVENT_WIPE_CHECK, 3s);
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
    void Patrol(uint32 diff)
    {
        if (me->IsInEvadeMode() || !me->IsAlive())
            return;

        if (_patrolTimer > diff)
        {
            _patrolTimer -= diff;
            return;
        }

        // The long timer starts him again if something has stopped him on the way.
        _patrolTimer = 30 * IN_MILLISECONDS;
        _patrolPoint = (_patrolPoint + 1) % std::size(PatrolPoints);
        me->GetMotionMaster()->MovePoint(POINT_PATROL, PatrolPoints[_patrolPoint], FORCED_MOVEMENT_WALK);
    }

    void PlantExplosives(uint32 count)
    {
        for (uint32 i = 0; i < count; ++i)
            me->CastSpell(frand(702.0f, 740.0f), frand(2292.0f, 2320.0f), 388.5f, SPELL_PLANT_EXPLOSIVE, true);
    }

    void WorldInFlames()
    {
        if (!_flamesPlanted)
        {
            _flamesPlanted = true;
            PlantExplosives(5);
            // The missiles need a moment.
            events.ScheduleEvent(EVENT_WORLD_IN_FLAMES, 2500ms);
            return;
        }

        _flamesPlanted = false;
        DCPandaria::SayIfText(me, SAY_WORLD_IN_FLAMES);

        std::list<Creature*> munitions;
        me->GetCreatureListWithEntryInGrid(munitions, NPC_STABLE_MUNITION, 100.0f);
        for (Creature* munition : munitions)
            SetOffMunition(munition);
    }

    std::size_t _patrolPoint = 0;
    uint32 _patrolTimer = 0;
    uint32 _flames = 0;
    bool _flamesPlanted = false;
    bool _introDone = false;
};

// 56911, 56918-56920, 59205-59208 - a fire ball: 40 yards straight on, each entry to its own side
struct npc_munition_explosion_bunny : public ScriptedAI
{
    enum Events
    {
        EVENT_BURN                  = 1
    };

    npc_munition_explosion_bunny(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
    }

    void AttackStart(Unit* /*who*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/,
        SpellSchoolMask /*school*/) override
    {
        damage = 0;
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        // Whoever has set it off, a sabotaged player included: it burns players.
        me->SetFaction(FACTION_MONSTER);
        DoCastSelf(SPELL_FIRE_BALL, true);

        float const angle = GetDirection();
        float x = me->GetPositionX() + 40.0f * std::cos(angle);
        float const y = me->GetPositionY() + 40.0f * std::sin(angle);
        // The corridor before the first door is narrow.
        if (me->GetPositionY() < 2241.0f)
            x = std::max(709.7f, std::min(734.0f, x));

        float z = me->GetMap()->GetHeight(me->GetPhaseMask(), x, y, me->GetPositionZ() + 16.0f, true, 32.0f);
        if (z <= INVALID_HEIGHT || std::fabs(z - me->GetPositionZ()) > 16.0f)
            z = me->GetPositionZ();

        me->GetMotionMaster()->MovePoint(0, x, y, z, FORCED_MOVEMENT_NONE, 10.0f, 0.0f, false);
        me->DespawnOrUnsummon(4s);
        events.ScheduleEvent(EVENT_BURN, 300ms);
    }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);

        if (events.ExecuteEvent() != EVENT_BURN)
            return;

        std::list<Creature*> munitions;
        me->GetCreatureListWithEntryInGrid(munitions, NPC_STABLE_MUNITION, 2.0f);
        for (Creature* munition : munitions)
            SetOffMunition(munition);

        for (auto const& ref : me->GetMap()->GetPlayers())
            if (Player* player = ref.GetSource())
                if (player->IsAlive() && !player->IsGameMaster() && me->IsWithinDist3d(player, 2.0f))
                    DoCast(player, SPELL_FIRE_BALL_HIT, true);

        events.ScheduleEvent(EVENT_BURN, 500ms);
    }

private:
    float GetDirection() const
    {
        switch (me->GetEntry())
        {
            case NPC_BLAST_SOUTH_M:
            case NPC_BLAST_SOUTH_P:
                return float(M_PI);
            case NPC_BLAST_EAST_M:
            case NPC_BLAST_EAST_P:
                return 1.5f * float(M_PI);
            case NPC_BLAST_WEST_M:
            case NPC_BLAST_WEST_P:
                return 0.5f * float(M_PI);
            default:
                return 0.0f;
        }
    }
};

// 107268 - Sabotage
class spell_kiptilak_sabotage : public AuraScript
{
    PrepareAuraScript(spell_kiptilak_sabotage);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_PLAYER_EXPLOSION, SPELL_SABOTAGE_BLAST });
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        // Not when the fight has ended before.
        Unit* target = GetTarget();
        Unit* caster = GetCaster();
        if (!caster || !caster->IsAlive() || !caster->IsInCombat())
            return;

        target->CastSpell(target, SPELL_PLAYER_EXPLOSION, true);
        caster->CastSpell(target, SPELL_SABOTAGE_BLAST, true);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_kiptilak_sabotage::HandleRemove, EFFECT_0, SPELL_AURA_DUMMY,
            AURA_EFFECT_HANDLE_REAL);
    }
};

// 8359 - in the corridor before the first door
class at_first_door : public AreaTriggerScript
{
public:
    at_first_door() : AreaTriggerScript("at_first_door") { }

    bool OnTrigger(Player* player, AreaTrigger const* /*trigger*/) override
    {
        if (InstanceScript* instance = player->GetInstanceScript())
            instance->SetData(DATA_FIRST_DOOR, DONE);

        return false;
    }
};
}

void AddSC_boss_saboteur_kiptilak_dc()
{
    using namespace GateOfTheSettingSun;
    using namespace GateOfTheSettingSun::Kiptilak;
    RegisterGSSCreatureAI(boss_saboteur_kiptilak);
    RegisterGSSCreatureAI(npc_munition_explosion_bunny);
    RegisterSpellScript(spell_kiptilak_sabotage);
    new at_first_door();
}
