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
 * Scarlet Monastery of Pandaria (map 1004): Brother Korloff in the cloister.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/EasternKingdoms/ScarletMonastery/boss_brother_korloff.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   boss_brother_korloff               creature 59223
 *
 * The fight: he flies at a player with a kick and spins there for six seconds (Firestorm Kick: run out of it). Every 20
 * seconds he beats at whatever is in front of him (Blazing Fists: step aside; he does not turn with his target). Each
 * tenth of his health makes his fire stronger, and in the lower half the ground burns where he walks.
 *
 * DC deltas vs LoA:
 *   * The damage of the kick lands with him, on everybody there. LoA dealt it at the jump, to his target only.
 *   * The burning ground: a patch every few yards he moves. LoA laid one twice a second.
 *   * Burning Man, the count for an achievement, is not ported: 3.3.5 has no such achievement.
 */

#include "MotionMaster.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "../pandaria_script_helpers.h"
#include "scarlet_monastery_mop_dc.h"

namespace ScarletMonasteryMoP::Korloff
{
enum Texts
{
    SAY_AGGRO                       = 0,
    SAY_DEATH                       = 1,
    SAY_FIRESTORM_KICK              = 2,
    SAY_BLAZING_FISTS               = 3
};

enum Spells
{
    SPELL_FLYING_KICK               = 114488,
    SPELL_FIRESTORM_KICK            = 113764,
    SPELL_BLAZING_FISTS             = 114807,
    SPELL_RISING_FLAME              = 114410
};

enum Points
{
    POINT_KICK                      = 1
};

float const KickRange = 60.0f;
float const KickMinRange = 5.0f;
float const KickSpeed = 35.0f;
float const KickHitRange = 5.0f;
float const FireStep = 2.5f;                    // a patch burns two yards around it
uint32 const FireTime = 30 * IN_MILLISECONDS;

// 59223 - Brother Korloff
struct boss_brother_korloff : public BossAI
{
    enum Events
    {
        EVENT_FLYING_KICK           = 1,
        EVENT_KICK_LANDED,
        EVENT_BLAZING_FISTS,
        EVENT_FISTS_END,
        EVENT_SCORCHED_EARTH
    };

    boss_brother_korloff(Creature* creature) : BossAI(creature, DATA_KORLOFF) { }

    void Reset() override
    {
        _Reset();
        _kicking = false;
        _burning = false;
        _flames = 0;
        me->SetReactState(REACT_AGGRESSIVE);
        me->RemoveAurasDueToSpell(SPELL_RISING_FLAME);
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        Talk(SAY_AGGRO);
        events.ScheduleEvent(EVENT_FLYING_KICK, 10s);
        events.ScheduleEvent(EVENT_BLAZING_FISTS, 20s);
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
        summon->SetReactState(REACT_PASSIVE);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == POINT_KICK && _kicking)
            events.RescheduleEvent(EVENT_KICK_LANDED, 1ms);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        Talk(SAY_DEATH);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        // One stack for each tenth of his health that is gone
        if (_flames < 9 && me->HealthBelowPct(90 - 10 * _flames))
        {
            ++_flames;
            DoCastSelf(SPELL_RISING_FLAME, true);
        }

        if (!_burning && me->HealthBelowPct(50))
        {
            _burning = true;
            _lastFire = me->GetPosition();
            events.ScheduleEvent(EVENT_SCORCHED_EARTH, 500ms);
        }

        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_FLYING_KICK:
                    StartKick();
                    events.ScheduleEvent(EVENT_KICK_LANDED, 3s);        // in case the way is blocked
                    break;
                case EVENT_KICK_LANDED:
                    _kicking = false;
                    Talk(SAY_FIRESTORM_KICK);
                    for (Player* player : DCPandariaSCM::PlayersInSight(me, KickHitRange))
                        DoCast(player, SPELL_FLYING_KICK, true);
                    DoCastSelf(SPELL_FIRESTORM_KICK);                   // six seconds
                    events.ScheduleEvent(EVENT_FLYING_KICK, 25s);
                    break;
                case EVENT_BLAZING_FISTS:
                    if (_kicking)
                    {
                        events.Repeat(2s);
                        break;
                    }
                    if (Unit* victim = me->GetVictim())
                        DCPandariaSCM::FaceNow(me, victim);
                    Talk(SAY_BLAZING_FISTS);
                    // Without a target he keeps looking the same way
                    me->SetReactState(REACT_PASSIVE);
                    me->AttackStop();
                    DoCastSelf(SPELL_BLAZING_FISTS);
                    events.ScheduleEvent(EVENT_FISTS_END, 6s);
                    events.Repeat(20s);
                    break;
                case EVENT_FISTS_END:
                    me->SetReactState(REACT_AGGRESSIVE);
                    break;
                case EVENT_SCORCHED_EARTH:
                    BurnGround();
                    events.Repeat(500ms);
                    break;
                default:
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        if (!_kicking && me->HasReactState(REACT_AGGRESSIVE))
            DoMeleeAttackIfReady();
    }

private:
    void StartKick()
    {
        _kicking = true;

        std::vector<Player*> targets = DCPandariaSCM::PlayersInSight(me, KickRange);
        std::erase_if(targets, [this](Player* player) { return me->IsWithinDist(player, KickMinRange); });

        // Everybody is close: a short jump past his target
        Position const pos = targets.empty() ? me->GetFirstCollisionPosition(frand(6.0f, 8.0f), 0.0f)
            : targets[urand(0, uint32(targets.size()) - 1)]->GetPosition();
        me->GetMotionMaster()->MoveCharge(pos.GetPositionX(), pos.GetPositionY(), pos.GetPositionZ(), KickSpeed,
            POINT_KICK, nullptr, true);
    }

    void BurnGround()
    {
        if (me->GetExactDist2d(&_lastFire) < FireStep || me->FindNearestCreature(NPC_SCORCHED_EARTH, FireStep))
            return;

        _lastFire = me->GetPosition();
        me->SummonCreature(NPC_SCORCHED_EARTH, _lastFire, TEMPSUMMON_TIMED_DESPAWN, FireTime);
    }

    Position _lastFire;
    uint8 _flames = 0;
    bool _kicking = false;
    bool _burning = false;
};
}

void AddSC_boss_brother_korloff_dc()
{
    using namespace ScarletMonasteryMoP;
    using namespace ScarletMonasteryMoP::Korloff;

    RegisterSCMCreatureAI(boss_brother_korloff);
}
