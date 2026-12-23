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
 * Temple of the Jade Serpent (map 960): Liu Flameheart, Yu'lon and the courtyard.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/TempleOfTheJadeSerpent/boss_liu_flameheart.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   boss_liu_flameheart                      56732
 *   boss_yu_lon_tjs                          56762
 *   npc_wave_trigger_liu_flameheart          56789
 *   npc_minion_of_doubt                      57109
 *   npc_lesser_sha                           58319, 59598
 *   npc_lie_flameheart_trash_base_ai         62171 (Serpent Warrior)
 *   go_tjs_twin_dragons_door                 213544
 *   spell_liu_flameheart_cleansing_breath    132387
 *   spell_yu_lon_tjs_jade_fire               107045
 *
 * DC deltas vs LoA:
 *   * Liu is summoned by the instance when the courtyard is clear; the twin dragons door asks the instance for her
 *     again after a reload. Her texts are empty in our DB, so every line goes through SayIfText.
 *   * Phases use the damage that is about to land (70% and 30%). Below 30% Liu cannot die to blows: Yu'lon's
 *     Cleansing Breath makes her kill herself with Quiet Suicide, the kill and the loot go to her loot recipient
 *     (the nearest player if she has none; LoA left her alive then).
 *   * Jade Soul is added to Yu'lon once (LoA re-cast it every 2.5 s; NEARBY_ENTRY without conditions would pick the
 *     nearest unit). Jade Fire's missiles are cast triggered (LoA's non-triggered casts in a loop failed after the
 *     first). The Serpent Warriors' and Yu'lon's leave paths start at their current position, so the first
 *     waypoint is flown or walked too (a spline replaces its first point with the current position).
 *   * Courtyard shas: a sha that is fighting a Serpent Warrior turns to a player who comes within 15 yards, in
 *     line of sight and on the same level (LoA's check had an operator precedence slip and was then switched off
 *     for the whole temple). Damage from creatures that are not a player's own cannot kill them.
 *   * Talk 9 of the Cleansing Breath script is dropped (Liu has no such text). No challenge mode code.
 */

#include "CreatureScript.h"
#include "GameObject.h"
#include "GameObjectAI.h"
#include "GameObjectScript.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "MoveSplineInit.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "TemporarySummon.h"
#include "../pandaria_script_helpers.h"
#include "temple_of_the_jade_serpent.h"
#include <algorithm>
#include <cmath>

namespace TempleOfTheJadeSerpent::LiuFlameheart
{
enum Texts
{
    SAY_LIU_AGGRO                   = 0,
    SAY_LIU_DEATH                   = 1,
    SAY_LIU_PHASE_2                 = 2,
    SAY_LIU_PHASE_3                 = 3,
    SAY_LIU_KILL                    = 4,
    SAY_LIU_INTRO                   = 5,

    SAY_YULON_LEAVE                 = 0,
    SAY_WARRIOR_MOVE_AWAY           = 0
};

enum Spells
{
    SPELL_DUST_VISUAL               = 110518,
    SPELL_SERPENT_STRIKE            = 106823,
    SPELL_SERPENT_KICK              = 106856,
    SPELL_JADE_SERPENT_STRIKE       = 106841,
    SPELL_JADE_SERPENT_KICK         = 106864,
    SPELL_SUMMON_JADE_SERPENT       = 106895,
    SPELL_JADE_SOUL                 = 106909,
    SPELL_JADE_SERPENT_WAVE_VISUAL  = 107002,
    SPELL_SERPENT_WAVE_VISUAL       = 106939,
    SPELL_SERPENT_WAVE_PERIODIC     = 106959,
    SPELL_JADE_FIRE_SUMMON          = 107103,
    SPELL_JADE_FIRE_MISSILE         = 107098,

    // Yu'lon
    SPELL_CLEANSING_BREATH          = 132387,
    SPELL_JADE_FIRE                 = 107045,

    // Courtyard
    SPELL_SHADOWS_OF_DOUBT          = 110099,
    SPELL_SHATTERED_RESOLVE         = 110125,
    SPELL_SHA_SCREECH               = 122527
};

enum Events
{
    EVENT_SERPENT_STRIKE            = 1,
    EVENT_SERPENT_KICK,
    EVENT_SERPENT_WAVE,
    EVENT_JADE_SERPENT_STRIKE,
    EVENT_JADE_SERPENT_KICK,
    EVENT_JADE_SERPENT_WAVE,
    EVENT_SUMMON_YULON,

    EVENT_JADE_FIRE,
    EVENT_BREATH,
    EVENT_LEAVE,

    EVENT_LAUNCH,
    EVENT_WAVE_JADE_FIRE,

    EVENT_SHADOWS_OF_DOUBT,
    EVENT_SHATTERED_RESOLVE,
    EVENT_SHA_SCREECH
};

enum Phases
{
    PHASE_SERPENT                   = 1,
    PHASE_JADE_SERPENT              = 2,
    PHASE_YULON                     = 3
};

enum LiuActions
{
    ACTION_LIU_CLEANSED             = 22
};

float const WaveBaseAngle = float(M_PI) / 4.0f;
uint8 const WaveCount = 4;

Position const YulonLeavePath[3] =
{
    { 938.1285f, -2542.773f, 226.7539f, 0.0f },
    { 965.3004f, -2489.177f, 256.0829f, 0.0f },
    { 978.6389f, -2419.773f, 299.6773f, 0.0f }
};

Position const WarriorLeavePath[2] =
{
    { 937.553f, -2536.750f, 179.821f, 0.0f },
    { 955.057f, -2483.663f, 180.499f, 0.0f }
};

// Launches a spline from the current position through the given points; returns its duration.
template <std::size_t N>
int32 LaunchPath(Creature* creature, Position const (&points)[N], float velocity, bool fly)
{
    Movement::MoveSplineInit init(creature);
    init.Path().push_back(G3D::Vector3(creature->GetPositionX(), creature->GetPositionY(), creature->GetPositionZ()));
    for (Position const& point : points)
        init.Path().push_back(G3D::Vector3(point.GetPositionX(), point.GetPositionY(), point.GetPositionZ()));

    init.SetSmooth();
    if (fly)
        init.SetFly();
    init.SetVelocity(velocity);
    return init.Launch();
}

// Damage from a creature that is not a player's own: it may land only while the target is at full health.
bool ProtectFromCreatures(Creature* me, Unit* attacker, uint32& damage)
{
    if (!attacker || attacker->GetCharmerOrOwnerPlayerOrPlayerItself())
        return false;

    if (me->GetHealth() < me->GetMaxHealth() || damage >= me->GetHealth())
    {
        damage = 0;
        me->GetThreatMgr().AddThreat(attacker, 0.0f);
    }

    return true;
}

// A courtyard sha fighting a Serpent Warrior turns to a player who comes close.
bool ShouldTurnToPlayer(Creature* me, Unit* who)
{
    if (!who->IsPlayer() || who->ToPlayer()->IsGameMaster() || !who->IsAlive())
        return false;

    if (me->GetVictim() && me->GetVictim()->IsPlayer())
        return false;

    if (!me->IsWithinDistInMap(who, 15.0f) || std::fabs(me->GetPositionZ() - who->GetPositionZ()) > 5.0f)
        return false;

    return me->IsWithinLOSInMap(who) && me->IsValidAttackTarget(who);
}

struct boss_liu_flameheart : public BossAI
{
    boss_liu_flameheart(Creature* creature) : BossAI(creature, DATA_LIU_FLAMEHEART) { }

    void InitializeAI() override
    {
        DCPandaria::SayIfText(me, SAY_LIU_INTRO);
        DoCastSelf(SPELL_DUST_VISUAL, true);
        BossAI::InitializeAI();
    }

    void Reset() override
    {
        _Reset();
        _phase = PHASE_SERPENT;
        _cleansed = false;
        me->SetReactState(REACT_AGGRESSIVE);
        me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
        me->ClearUnitState(UNIT_STATE_ROOT);
        me->RemoveAurasDueToSpell(SPELL_JADE_ESSENCE);
        if (!me->HasAura(SPELL_POSSESSED_BY_SHA))
            DoCastSelf(SPELL_POSSESSED_BY_SHA, true);
    }

    void JustEngagedWith(Unit* who) override
    {
        _JustEngagedWith(who);
        DCPandaria::SayIfText(me, SAY_LIU_AGGRO);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        events.ScheduleEvent(EVENT_SERPENT_STRIKE, 5s);
        events.ScheduleEvent(EVENT_SERPENT_KICK, 5s);
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);

        // Only Yu'lon fights; the wave triggers are not part of the combat.
        if (summon->GetEntry() == NPC_YU_LON)
        {
            _yulonGUID = summon->GetGUID();
            me->AddAura(SPELL_JADE_SOUL, summon);
            if (me->IsEngaged())
                DoZoneInCombat(summon);
        }
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            DCPandaria::SayIfText(me, SAY_LIU_KILL);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType damagetype,
        SpellSchoolMask damageSchoolMask) override
    {
        BossAI::DamageTaken(attacker, damage, damagetype, damageSchoolMask);

        if (_phase == PHASE_YULON)
        {
            if (!_cleansed && damage >= me->GetHealth())
                damage = 0;
            return;
        }

        if (_phase == PHASE_SERPENT && me->HealthBelowPctDamaged(70, damage))
        {
            _phase = PHASE_JADE_SERPENT;
            DCPandaria::SayIfText(me, SAY_LIU_PHASE_2);
            DoCastSelf(SPELL_JADE_ESSENCE, true);
            events.Reset();
            events.ScheduleEvent(EVENT_JADE_SERPENT_STRIKE, 5s);
            events.ScheduleEvent(EVENT_JADE_SERPENT_KICK, 10s);
        }

        if (_phase == PHASE_JADE_SERPENT && me->HealthBelowPctDamaged(30, damage))
        {
            _phase = PHASE_YULON;
            if (damage >= me->GetHealth())
                damage = 0;

            DCPandaria::SayIfText(me, SAY_LIU_PHASE_3);
            instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
            events.Reset();
            events.ScheduleEvent(EVENT_SUMMON_YULON, 500ms);
        }
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_LIU_CLEANSED || _cleansed || !me->IsAlive())
            return;

        // Yu'lon's breath frees Liu from the Sha: she dies by her own spell.
        _cleansed = true;
        if (!me->hasLootRecipient())
            if (Player* player = me->SelectNearestPlayer(100.0f))
                me->SetLootRecipient(player);

        DoCastSelf(SPELL_QUIET_SUICIDE, true);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
        me->ClearUnitState(UNIT_STATE_ROOT);
        BossAI::EnterEvadeMode(why);
    }

    void JustDied(Unit* /*killer*/) override
    {
        // Yu'lon is still flying off: keep her out of the summon despawn.
        if (Creature* yulon = ObjectAccessor::GetCreature(*me, _yulonGUID))
            summons.Despawn(yulon);

        _JustDied();
        DCPandaria::SayIfText(me, SAY_LIU_DEATH);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        me->RemoveAurasDueToSpell(SPELL_JADE_ESSENCE);
        me->RemoveAurasDueToSpell(SPELL_POSSESSED_BY_SHA);
        DoCastSelf(SPELL_TRANSFORM_VISUAL, true);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            ExecuteEvent(eventId);
            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        if (_phase != PHASE_YULON)
            DoMeleeAttackIfReady();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_SERPENT_STRIKE:
                DoCastVictim(SPELL_SERPENT_STRIKE);
                events.ScheduleEvent(EVENT_SERPENT_STRIKE, 10s);
                events.ScheduleEvent(EVENT_SERPENT_WAVE, 4s);
                break;
            case EVENT_SERPENT_KICK:
                DoCastVictim(SPELL_SERPENT_KICK);
                events.ScheduleEvent(EVENT_SERPENT_KICK, 10s);
                break;
            case EVENT_SERPENT_WAVE:
                SummonWaves(ACTION_SERPENT_WAVE);
                break;
            case EVENT_JADE_SERPENT_STRIKE:
                DoCastVictim(SPELL_JADE_SERPENT_STRIKE);
                me->GetMap()->DoForAllPlayers([this](Player* player)
                {
                    if (player->IsAlive() && !player->IsGameMaster() && me->IsWithinDistInMap(player, 10.0f))
                        player->KnockbackFrom(me->GetPositionX(), me->GetPositionY(), 10.0f, 10.0f);
                });
                events.ScheduleEvent(EVENT_JADE_SERPENT_STRIKE, 10s);
                events.ScheduleEvent(EVENT_JADE_SERPENT_WAVE, 4s);
                break;
            case EVENT_JADE_SERPENT_KICK:
                DoCastVictim(SPELL_JADE_SERPENT_KICK);
                events.ScheduleEvent(EVENT_JADE_SERPENT_KICK, 10s);
                break;
            case EVENT_JADE_SERPENT_WAVE:
                SummonWaves(ACTION_JADE_WAVE);
                break;
            case EVENT_SUMMON_YULON:
                me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
                me->SetReactState(REACT_PASSIVE);
                me->AttackStop();
                me->AddUnitState(UNIT_STATE_ROOT);
                DoCastSelf(SPELL_SUMMON_JADE_SERPENT, true);
                break;
            default:
                break;
        }
    }

private:
    // Four waves leave Liu on the diagonals and run outward.
    void SummonWaves(int32 action)
    {
        for (uint8 i = 0; i < WaveCount; ++i)
        {
            float x = 0.0f;
            float y = 0.0f;
            me->GetNearPoint2D(x, y, 7.5f, Position::NormalizeOrientation(WaveBaseAngle + i * float(M_PI) / 2.0f));
            if (Creature* wave = me->SummonCreature(NPC_DRAGON_WAVE, x, y, me->GetPositionZ(), me->GetAngle(x, y)))
                if (wave->IsAIEnabled)
                    wave->AI()->DoAction(action);
        }
    }

    ObjectGuid _yulonGUID;
    uint8 _phase = PHASE_SERPENT;
    bool _cleansed = false;
};

struct boss_yu_lon_tjs : public ScriptedAI
{
    boss_yu_lon_tjs(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()) { }

    void IsSummonedBy(WorldObject* summoner) override
    {
        // Liu's last 30%: Yu'lon arrives at the same share of her health.
        me->SetHealth(me->CountPctFromMaxHealth(30));
        me->SetReactState(REACT_AGGRESSIVE);
        if (summoner)
            _liuGUID = summoner->GetGUID();

        _instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        _events.ScheduleEvent(EVENT_JADE_FIRE, 100ms);
        DoZoneInCombat();
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damagetype*/,
        SpellSchoolMask /*damageSchoolMask*/) override
    {
        if (damage < me->GetHealth())
            return;

        damage = 0;
        if (!_leaving)
            StartLeaving();
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        if (_leaving)
            return;

        _instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        ScriptedAI::EnterEvadeMode(why);
    }

    void UpdateAI(uint32 diff) override
    {
        if (_leaving)
        {
            _events.Update(diff);
            while (uint32 eventId = _events.ExecuteEvent())
                ExecuteLeaveEvent(eventId);
            return;
        }

        if (!UpdateVictim())
            return;

        _events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (_events.ExecuteEvent() == EVENT_JADE_FIRE)
        {
            if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 0.0f, true))
                DoCast(target, SPELL_JADE_FIRE);
            _events.ScheduleEvent(EVENT_JADE_FIRE, 4s, 6s);
        }

        DoMeleeAttackIfReady();
    }

private:
    // Defeated, Yu'lon stops fighting and flies to Liu to breathe on her.
    void StartLeaving()
    {
        _leaving = true;
        _events.Reset();
        _instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        me->InterruptNonMeleeSpells(false);
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        me->AttackStop();
        me->CombatStop(true);
        me->GetThreatMgr().ClearAllThreat();
        me->GetThreatMgr().RemoveMeFromThreatLists();
        EngagementOver();

        Creature* liu = ObjectAccessor::GetCreature(*me, _liuGUID);
        if (!liu || !liu->IsAlive())
        {
            _events.ScheduleEvent(EVENT_LEAVE, 1s);
            return;
        }

        float const x = liu->GetPositionX() + 15.0f * std::cos(liu->GetOrientation());
        float const y = liu->GetPositionY() + 15.0f * std::sin(liu->GetOrientation());
        Movement::MoveSplineInit init(me);
        init.MoveTo(x, y, liu->GetPositionZ());
        init.SetFly();
        init.SetVelocity(9.0f);
        _events.ScheduleEvent(EVENT_BREATH, Milliseconds(std::max<int32>(init.Launch(), 100)));
    }

    void ExecuteLeaveEvent(uint32 eventId)
    {
        switch (eventId)
        {
            case EVENT_BREATH:
                if (Creature* liu = ObjectAccessor::GetCreature(*me, _liuGUID))
                {
                    me->SetFacingToObject(liu);
                    liu->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
                    me->CastSpell(liu, SPELL_CLEANSING_BREATH, true);
                }
                _events.ScheduleEvent(EVENT_LEAVE, 2s);
                break;
            case EVENT_LEAVE:
            {
                // The breath frees Liu; if it found no target (out of range), free her here.
                Creature* liu = ObjectAccessor::GetCreature(*me, _liuGUID);
                if (liu && liu->IsAlive() && liu->IsAIEnabled)
                    liu->AI()->DoAction(ACTION_LIU_CLEANSED);

                Talk(SAY_YULON_LEAVE);
                me->SetFaction(35);
                int32 const duration = LaunchPath(me, YulonLeavePath, 15.0f, true);
                me->DespawnOrUnsummon(Milliseconds(std::max<int32>(duration, 1000)));
                break;
            }
            default:
                break;
        }
    }

    InstanceScript* _instance;
    EventMap _events;
    ObjectGuid _liuGUID;
    bool _leaving = false;
};

// 56789 - Dragon Wave: carries a serpent or jade wave 100 yards out from Liu.
struct npc_wave_trigger_liu_flameheart : public ScriptedAI
{
    npc_wave_trigger_liu_flameheart(Creature* creature) : ScriptedAI(creature) { }

    void DoAction(int32 action) override
    {
        uint32 visual = 0;
        uint32 periodic = 0;
        switch (action)
        {
            case ACTION_SERPENT_WAVE:
                visual = SPELL_SERPENT_WAVE_VISUAL;
                periodic = SPELL_SERPENT_WAVE_PERIODIC;
                break;
            case ACTION_JADE_WAVE:
                visual = SPELL_JADE_SERPENT_WAVE_VISUAL;
                periodic = SPELL_JADE_FIRE_PERIODIC;
                _events.ScheduleEvent(EVENT_WAVE_JADE_FIRE, 2s);
                break;
            default:
                return;
        }

        me->SetReactState(REACT_PASSIVE);
        me->SetDisplayId(11686);
        DoCastSelf(visual, true);
        DoCastSelf(periodic, true);
        _events.ScheduleEvent(EVENT_LAUNCH, 1500ms);
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_LAUNCH:
                {
                    float const x = me->GetPositionX() + 100.0f * std::cos(me->GetOrientation());
                    float const y = me->GetPositionY() + 100.0f * std::sin(me->GetOrientation());
                    Movement::MoveSplineInit init(me);
                    init.MoveTo(x, y, me->GetPositionZ());
                    init.SetVelocity(11.5f);
                    int32 const duration = init.Launch();
                    me->DespawnOrUnsummon(Milliseconds(std::max<int32>(duration, 1000)));
                    break;
                }
                case EVENT_WAVE_JADE_FIRE:
                    DoCastSelf(SPELL_JADE_FIRE_SUMMON, true);
                    _events.ScheduleEvent(EVENT_WAVE_JADE_FIRE, 1s);
                    break;
                default:
                    break;
            }
        }
    }

private:
    EventMap _events;
};

struct npc_minion_of_doubt : public ScriptedAI
{
    npc_minion_of_doubt(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _events.Reset();
        _playerFight = false;
        _turned = false;
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damagetype*/,
        SpellSchoolMask /*damageSchoolMask*/) override
    {
        if (ProtectFromCreatures(me, attacker, damage) || !attacker || _playerFight)
            return;

        _playerFight = true;
        _events.ScheduleEvent(EVENT_SHADOWS_OF_DOUBT, 2500ms, 8s);
        _events.ScheduleEvent(EVENT_SHATTERED_RESOLVE, 4500ms, 12s);
    }

    void OnSpellFailed(SpellInfo const* /*spell*/) override
    {
        if (!_playerFight)
            return;

        _events.RescheduleEvent(EVENT_SHADOWS_OF_DOUBT, 6s, 14500ms);
        _events.RescheduleEvent(EVENT_SHATTERED_RESOLVE, 4500ms, 12s);
    }

    void MoveInLineOfSight(Unit* who) override
    {
        if (!_turned && ShouldTurnToPlayer(me, who))
        {
            _turned = true;
            me->GetThreatMgr().ResetAllThreat();
            me->GetThreatMgr().AddThreat(who, 100.0f);
            AttackStart(who);
            return;
        }

        ScriptedAI::MoveInLineOfSight(who);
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
            switch (eventId)
            {
                case EVENT_SHADOWS_OF_DOUBT:
                    DoCastVictim(SPELL_SHADOWS_OF_DOUBT);
                    _events.ScheduleEvent(EVENT_SHADOWS_OF_DOUBT, 4s, 8s);
                    break;
                case EVENT_SHATTERED_RESOLVE:
                    DoCastVictim(SPELL_SHATTERED_RESOLVE);
                    _events.ScheduleEvent(EVENT_SHATTERED_RESOLVE, 4500ms, 12s);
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
    EventMap _events;
    bool _playerFight = false;
    bool _turned = false;
};

struct npc_lesser_sha : public ScriptedAI
{
    npc_lesser_sha(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _events.Reset();
        _turned = false;
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _events.ScheduleEvent(EVENT_SHA_SCREECH, 2s);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damagetype*/,
        SpellSchoolMask /*damageSchoolMask*/) override
    {
        ProtectFromCreatures(me, attacker, damage);
    }

    void MoveInLineOfSight(Unit* who) override
    {
        if (!_turned && ShouldTurnToPlayer(me, who))
        {
            _turned = true;
            me->GetThreatMgr().ResetAllThreat();
            me->GetThreatMgr().AddThreat(who, 100.0f);
            AttackStart(who);
            return;
        }

        ScriptedAI::MoveInLineOfSight(who);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (_events.ExecuteEvent() == EVENT_SHA_SCREECH)
        {
            DoCastVictim(SPELL_SHA_SCREECH);
            _events.ScheduleEvent(EVENT_SHA_SCREECH, 4s, 7s);
        }

        DoMeleeAttackIfReady();
    }

private:
    EventMap _events;
    bool _turned = false;
};

// 62171 - Serpent Warrior: fights the courtyard shas, cannot be killed by them, and leaves once its fight is over.
struct npc_lie_flameheart_trash_base_ai : public ScriptedAI
{
    npc_lie_flameheart_trash_base_ai(Creature* creature) : ScriptedAI(creature) { }

    void InitializeAI() override
    {
        me->SetReactState(REACT_AGGRESSIVE);
        ScriptedAI::InitializeAI();
    }

    bool CanAIAttack(Unit const* who) const override
    {
        return who->GetEntry() != NPC_LIU_FLAMEHEART && who->GetEntry() != NPC_YU_LON;
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damagetype*/,
        SpellSchoolMask /*damageSchoolMask*/) override
    {
        ProtectFromCreatures(me, attacker, damage);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override
    {
        if (_leaving)
            return;

        // A warrior only evades after a fight (its sha died): it walks off and comes back with its respawn.
        _leaving = true;
        DCPandaria::SayIfText(me, SAY_WARRIOR_MOVE_AWAY);
        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        me->CombatStop(true);
        EngagementOver();
        int32 const duration = LaunchPath(me, WarriorLeavePath, 7.0f, false);
        me->DespawnOrUnsummon(Milliseconds(std::max<int32>(duration, 1000)));
    }

    void UpdateAI(uint32 /*diff*/) override
    {
        if (_leaving || !UpdateVictim())
            return;

        DoMeleeAttackIfReady();
    }

private:
    bool _leaving = false;
};

// 213544 - the twin dragons door: after a reload, Liu is summoned again once the courtyard has been cleared.
struct go_tjs_twin_dragons_door : public GameObjectAI
{
    go_tjs_twin_dragons_door(GameObject* go) : GameObjectAI(go), _instance(go->GetInstanceScript()) { }

    void UpdateAI(uint32 /*diff*/) override
    {
        if (_checked)
            return;

        _checked = true;
        if (_instance)
            _instance->SetData(DATA_LIU_RESTORE, 1);
    }

private:
    InstanceScript* _instance;
    bool _checked = false;
};

// 132387 - Cleansing Breath [Do Not Translate]: Yu'lon frees Liu.
class spell_liu_flameheart_cleansing_breath : public SpellScript
{
    PrepareSpellScript(spell_liu_flameheart_cleansing_breath);

    void SelectLiu(WorldObject*& target)
    {
        if (target && target->GetEntry() == NPC_LIU_FLAMEHEART)
            return;

        Unit* caster = GetCaster();
        if (Creature* liu = caster ? caster->FindNearestCreature(NPC_LIU_FLAMEHEART, 60.0f) : nullptr)
            target = liu;
    }

    void HandleDummy(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);

        Creature* liu = GetHitCreature();
        if (liu && liu->GetEntry() == NPC_LIU_FLAMEHEART && liu->IsAIEnabled)
            liu->AI()->DoAction(ACTION_LIU_CLEANSED);
    }

    void Register() override
    {
        OnObjectTargetSelect += SpellObjectTargetSelectFn(spell_liu_flameheart_cleansing_breath::SelectLiu, EFFECT_0,
            TARGET_UNIT_NEARBY_ENTRY);
        OnEffectHitTarget += SpellEffectFn(spell_liu_flameheart_cleansing_breath::HandleDummy, EFFECT_0,
            SPELL_EFFECT_DUMMY);
    }
};

// 107045 - Jade Fire: a missile at every player Yu'lon can reach.
class spell_yu_lon_tjs_jade_fire : public SpellScript
{
    PrepareSpellScript(spell_yu_lon_tjs_jade_fire);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_JADE_FIRE_MISSILE });
    }

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        Unit* caster = GetCaster();
        Unit* target = GetHitUnit();
        if (caster && target)
            caster->CastSpell(target, SPELL_JADE_FIRE_MISSILE, true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_yu_lon_tjs_jade_fire::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};
}

void AddSC_boss_liu_flameheart()
{
    using namespace TempleOfTheJadeSerpent;
    using namespace TempleOfTheJadeSerpent::LiuFlameheart;
    RegisterTJSCreatureAI(boss_liu_flameheart);
    RegisterTJSCreatureAI(boss_yu_lon_tjs);
    RegisterTJSCreatureAI(npc_wave_trigger_liu_flameheart);
    RegisterTJSCreatureAI(npc_minion_of_doubt);
    RegisterTJSCreatureAI(npc_lesser_sha);
    RegisterTJSCreatureAI(npc_lie_flameheart_trash_base_ai);
    RegisterTJSGameObjectAI(go_tjs_twin_dragons_door);
    RegisterSpellScript(spell_liu_flameheart_cleansing_breath);
    RegisterSpellScript(spell_yu_lon_tjs_jade_fire);
}
