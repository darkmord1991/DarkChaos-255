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
 * The Emerald Nightmare - Ursoc
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/TheEmeraldNightmare/boss_ursoc.cpp), GPL-2.0-or-later.
 * Timers and the filling of his energy as in ArgusCore's version (from Deadly Boss Mods 7.3.31).
 *
 *   boss_ursoc_dc                      creature 100497
 *   npc_ursoc_nightmare_image_dc       creature 100576
 *
 * Two tanks take turns: Overwhelm makes each following blow and above all Rend Flesh worse. At 100 energy he gazes at
 * a player for six seconds and then charges. Everybody he runs through takes a part of the impact at the end off the
 * raid, but nobody can do that twice in a row. His roar is shared by all within 25 yards. At 30 percent he goes into a
 * frenzy. Heroic: each roar leaves a Nightmare Image that roars with him from then on and fills the ground around it
 * with miasma.
 *
 * DC deltas vs LegionCore:
 *   * Bots do not line up for the charge: as many of them as make up half of the raid count as run over, always those
 *     who were not the last time.
 *   * Bots change their tank before each Rend Flesh, players do that by themselves.
 *   * The images come to life only on Mythic, which is not ported.
 */

#include "emerald_nightmare_dc.h"

using namespace EmeraldNightmare;
using namespace DCNightmare;

namespace
{
enum UrsocSpells
{
    SPELL_OVERWHELM             = 197943,
    SPELL_REND_FLESH            = 197942,       // the cast
    SPELL_REND_FLESH_WOUND      = 204859,
    SPELL_FOCUSED_GAZE          = 198006,       // a mark
    SPELL_MOMENTUM              = 198099,
    SPELL_MOMENTUM_DEBUFF       = 198108,
    SPELL_TRAMPLING_SLAM        = 199237,
    SPELL_BARRELING_IMPACT      = 198109,
    SPELL_ROARING_CACOPHONY     = 197969,       // shared, emerald_nightmare_dc.cpp
    SPELL_BLOOD_FRENZY          = 198388,

    SPELL_NIGHTMARISH_CACOPHONY = 197980,       // shared, emerald_nightmare_dc.cpp
    SPELL_IMAGE_MIASMA          = 197960,       // look
    SPELL_MIASMA                = 212238
};

enum UrsocTexts
{
    SAY_AGGRO                   = 0,
    EMOTE_FOCUSED_GAZE          = 1,
    SAY_FOCUSED_GAZE            = 2,
    SAY_CACOPHONY               = 3,
    SAY_DEATH                   = 4,
    EMOTE_BLOOD_FRENZY          = 5,
    SAY_KILL                    = 7
};

enum UrsocEvents
{
    EVENT_ENERGY                = 1,
    EVENT_OVERWHELM,
    EVENT_CHANGE_TANK,
    EVENT_REND_FLESH,
    EVENT_CACOPHONY
};

uint32 const PointCharge        = 1;

Position const UrsocCenter      = { -12181.30f, -13108.30f, 329.71f, 3.07f };
float const UrsocRadius         = 105.0f;

float const ChargeSpeed         = 40.0f;
float const ChargeWidth         = 10.0f;
float const MiasmaRadius        = 20.0f;
}

struct boss_ursoc_dc : public NightmareBossAI
{
    boss_ursoc_dc(Creature* creature) : NightmareBossAI(creature, DATA_URSOC, UrsocCenter, UrsocRadius) { }

    void Reset() override
    {
        NightmareBossAI::Reset();
        _energy = 0.0f;
        _roars = 0;
        _isCharging = false;
        _isFrenzied = false;
        SetEnergy(me, 0);
    }

    void JustEngagedWith(Unit* who) override
    {
        NightmareBossAI::JustEngagedWith(who);
        Talk(SAY_AGGRO);

        // The bar starts at 55 and fills in 40 seconds: the first gaze comes after 18.
        _energy = 55.0f;
        always.ScheduleEvent(EVENT_ENERGY, 1s);
        events.ScheduleEvent(EVENT_OVERWHELM, 10s);
        events.ScheduleEvent(EVENT_CHANGE_TANK, 12s);
        events.ScheduleEvent(EVENT_REND_FLESH, 13s);
        events.ScheduleEvent(EVENT_CACOPHONY, 40s);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer() && IsFighting())
            Talk(SAY_KILL);
    }

    void JustDied(Unit* killer) override
    {
        NightmareBossAI::JustDied(killer);
        Talk(SAY_DEATH);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType type, SpellSchoolMask schoolMask) override
    {
        NightmareBossAI::DamageTaken(attacker, damage, type, schoolMask);
        if (_isFrenzied || !me->HealthBelowPctDamaged(30, damage) || !IsFighting())
            return;

        _isFrenzied = true;
        Talk(EMOTE_BLOOD_FRENZY);
        me->CastSpell(me, SPELL_BLOOD_FRENZY, true);
    }

    void MovementInform(uint32 type, uint32 pointId) override
    {
        if (type == POINT_MOTION_TYPE && pointId == PointCharge)
            Impact();
    }

    void UpdateAI(uint32 diff) override
    {
        if (!RunFight(diff))
            return;

        CheckBerserk(6 * MINUTE * IN_MILLISECONDS);
        if (_isCharging)
            return;

        RunEvents();
        if (!me->HasUnitState(UNIT_STATE_CASTING))
            DoMeleeAttackIfReady();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_ENERGY:
                always.ScheduleEvent(EVENT_ENERGY, 1s);
                if (_energy >= 100.0f)
                    break;

                _energy = std::min(100.0f, _energy + 2.5f);
                SetEnergy(me, int32(_energy));
                if (_energy >= 100.0f)
                    Gaze();
                break;
            case EVENT_OVERWHELM:
                DoCastVictim(SPELL_OVERWHELM, true);
                events.ScheduleEvent(EVENT_OVERWHELM, 10s);
                break;
            case EVENT_CHANGE_TANK:
                RelieveTank(me, SPELL_OVERWHELM, 1, 60.0f);
                events.ScheduleEvent(EVENT_CHANGE_TANK, 20s);
                break;
            case EVENT_REND_FLESH:
                DoCastSelf(SPELL_REND_FLESH);
                scheduler.Schedule(2s, [this](TaskContext /*context*/)
                {
                    if (Unit* victim = me->GetVictim())
                        if (me->IsWithinCombatRange(victim, 15.0f))
                            me->CastSpell(victim, SPELL_REND_FLESH_WOUND, true);
                });
                events.ScheduleEvent(EVENT_REND_FLESH, 20s);
                break;
            case EVENT_CACOPHONY:
                Roar();
                break;
            default:
                break;
        }
    }

protected:
    void CleanUp() override
    {
        for (uint32 spellId : { SPELL_OVERWHELM, SPELL_REND_FLESH_WOUND, SPELL_FOCUSED_GAZE, SPELL_MOMENTUM_DEBUFF })
            RemoveAuraFromPlayers(me, spellId);
    }

private:
    void Gaze()
    {
        // Not the tank if anybody else is there.
        std::vector<Player*> const targets = PickVictims(me, 90.0f, 1);
        if (targets.empty())
        {
            _energy = 0.0f;
            return;
        }

        Player* target = targets.front();
        _gazeTarget = target->GetGUID();
        me->CastSpell(target, SPELL_FOCUSED_GAZE, true);
        Talk(EMOTE_FOCUSED_GAZE, target);
        Talk(SAY_FOCUSED_GAZE);
        scheduler.Schedule(6s, [this](TaskContext /*context*/)
        {
            if (IsFighting())
                Charge();
        });
    }

    void Charge()
    {
        _energy = 0.0f;
        SetEnergy(me, 0);
        Player* target = ObjectAccessor::GetPlayer(*me, _gazeTarget);
        if (!target || !target->IsAlive() || !target->IsWithinDist2d(&_center, 1.2f * _radius))
            return;

        std::vector<Player*> const fighters = Fighters();
        std::vector<Player*> runOver;
        std::vector<Player*> free;
        for (Player* player : fighters)
        {
            if (player == target)
                continue;

            if (player->IsInBetween(me, target, ChargeWidth))
                runOver.push_back(player);
            else if (IsBot(player) && !HasAuraFor(player, SPELL_MOMENTUM_DEBUFF) && player != me->GetVictim())
                free.push_back(player);
        }

        // What the bots would do if they could.
        while (!free.empty() && runOver.size() * 2 < fighters.size())
        {
            runOver.push_back(free.back());
            free.pop_back();
        }

        _runOver = 0;
        Position const start = me->GetPosition();
        for (Player* player : runOver)
        {
            bool const isMarked = HasAuraFor(player, SPELL_MOMENTUM_DEBUFF);
            StrikeSparing(me, player, SPELL_MOMENTUM, 25, isMarked ? 6.0f : 1.0f);
            if (!player->IsAlive())
                continue;

            ++_runOver;
            me->CastSpell(player, SPELL_MOMENTUM_DEBUFF, true);
            if (!IsBot(player))
                PushFrom(start, player, 6.0f, 9.0f);
        }

        float const distance = me->GetExactDist2d(target);
        StrikeSparing(me, target, SPELL_TRAMPLING_SLAM, 20, std::max(0.1f, 1.0f - distance / 100.0f));
        if (!IsFighting())
            return;

        _isCharging = true;
        me->GetMotionMaster()->MoveCharge(target->GetPositionX(), target->GetPositionY(), target->GetPositionZ(),
            ChargeSpeed, PointCharge);

        // The impact comes even if he does not get there.
        scheduler.Schedule(Milliseconds(uint32(distance / ChargeSpeed * IN_MILLISECONDS) + 1500),
            [this](TaskContext /*context*/)
        {
            Impact();
        });
    }

    void Impact()
    {
        if (!_isCharging)
            return;

        _isCharging = false;
        if (!IsFighting())
            return;

        // Weaker by the part of the raid he has run through, by 90 percent at most.
        std::vector<Player*> const fighters = Fighters();
        float const part = fighters.empty() ? 0.0f : std::min(0.9f, float(_runOver) / float(fighters.size()));
        for (Player* player : fighters)
            StrikeSparing(me, player, SPELL_BARRELING_IMPACT, 30, 1.0f - part);

        if (Unit* victim = me->GetVictim())
            me->GetMotionMaster()->MoveChase(victim);
    }

    void Roar()
    {
        Talk(SAY_CACOPHONY);
        DoCastSelf(SPELL_ROARING_CACOPHONY);
        // Always two roars ten seconds apart, forty from pair to pair.
        events.ScheduleEvent(EVENT_CACOPHONY, ++_roars % 2 ? 10s : 30s);
        if (!IsHeroic())
            return;

        ForEachSummon(NPC_NIGHTMARE_IMAGE, [](Creature* image) { SendAction(image, ACTION_1); });
        Position const place = me->GetPosition();
        if (Creature* image = me->SummonCreature(NPC_NIGHTMARE_IMAGE, place))
            MakeProp(image);
        AddZone(place, MiasmaRadius, 10min, SPELL_IMAGE_MIASMA, SPELL_MIASMA, 2);
    }

    ObjectGuid _gazeTarget;
    float _energy = 0.0f;
    uint32 _roars = 0;
    uint32 _runOver = 0;
    bool _isCharging = false;
    bool _isFrenzied = false;
};

// Only seen while it roars; its miasma shows where it stands.
struct npc_ursoc_nightmare_image_dc : public ScriptedAI
{
    npc_ursoc_nightmare_image_dc(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        _hideTimer = 3000;
    }

    void AttackStart(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void DoAction(int32 action) override
    {
        if (action != ACTION_1)
            return;

        me->SetVisible(true);
        me->CastSpell(me, SPELL_NIGHTMARISH_CACOPHONY, false);
        _hideTimer = 4500;
    }

    void DamageDealt(Unit* victim, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*schoolMask*/) override
    {
        damage = uint32(SpareBot(victim, int32(damage), 15));
    }

    void UpdateAI(uint32 diff) override
    {
        if (!_hideTimer)
            return;

        if (_hideTimer > diff)
        {
            _hideTimer -= diff;
            return;
        }

        _hideTimer = 0;
        me->SetVisible(false);
    }

private:
    uint32 _hideTimer = 0;
};

void AddSC_dc_boss_ursoc()
{
    RegisterNightmareCreatureAI(boss_ursoc_dc);
    RegisterNightmareCreatureAI(npc_ursoc_nightmare_image_dc);
}
