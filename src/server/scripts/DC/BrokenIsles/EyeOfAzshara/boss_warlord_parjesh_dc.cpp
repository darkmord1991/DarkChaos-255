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
 * Eye of Azshara: Warlord Parjesh (map 1456).
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/EyeofAzshara/boss_warlord_parjesh.cpp), timers from ArgusCore
 * 7.3.5 (src/server/scripts/BrokenIsles/EyeOfAzshara/boss_warlord_parjesh.cpp). Both are GPL-2.0-or-later.
 *
 *   boss_warlord_parjesh_dc      creature 91784
 *
 * DC deltas vs LegionCore:
 *   * Crashing Wave is a cast every 26 seconds, as in the live game; LegionCore casts it again and again. The script
 *     runs the 25 yards itself, hits who stands in the way and, on Heroic and Mythic, leaves the quicksand behind.
 *   * The reinforcements come out of the ground 25 yards from the middle, never outside the terrace.
 *   * Whom the Impaling Spear strikes is reckoned from the places of all in the line when the cast ends. A bot does not
 *     know that it should run behind an enemy: for it the line is wider, so that an enemy near it catches the spear,
 *     and if none does the bot is pinned for six seconds instead of twelve.
 *
 * What a bot has to do: leave the quicksand, kill the reinforcements.
 */

#include "SpellAuras.h"
#include "SpellInfo.h"
#include "eye_of_azshara_dc.h"

using namespace EyeOfAzshara;
using namespace DCLegionFight;

namespace
{
enum ParjeshTexts
{
    SAY_INTRO_RITUAL                = 0,
    SAY_INTRO_INTRUDERS             = 1,
    SAY_AGGRO                       = 2,
    SAY_CALL                        = 3,
    SAY_SPEAR_ENEMY                 = 4,
    EMOTE_SPEAR                     = 5,
    SAY_SPEAR_PLAYER                = 6,
    EMOTE_ENRAGE                    = 7,
    SAY_DEATH                       = 8,
    SAY_CRUSH_THEM                  = 9,
    SAY_NOWHERE_TO_HIDE             = 10
};

enum ParjeshSpells
{
    SPELL_CALL_SHELLBREAKER         = 192072,
    SPELL_CALL_CRESTRIDER           = 192073,
    SPELL_CALL_REINFORCEMENTS       = 196563,       // Heroic and Mythic: both
    SPELL_THROW_SPEAR               = 192131,
    SPELL_CRASHING_WAVE             = 191900,
    SPELL_CRASHING_WAVE_HIT         = 191919,
    SPELL_QUICKSAND                 = 192041,
    SPELL_IMPALING_SPEAR            = 191946,
    SPELL_IMPALING_SPEAR_MARK       = 192094,
    SPELL_IMPALING_SPEAR_ENEMY      = 191975,
    SPELL_IMPALING_SPEAR_PLAYER     = 191977,
    SPELL_IMPALING_SPEAR_KNOCK      = 193183,
    SPELL_ENRAGE                    = 197064
};

float const WaveLength = 25.0f;
float const WaveHalfWidth = 5.0f;
float const LineHalfWidth = 3.0f;
float const LineHalfWidthForBots = 8.0f;
float const CallDistance = 25.0f;
int32 const SpearTimeForBots = 6000;

// How far the unit stands from the straight line between the two, or a negative number when it is not between them.
float DistanceFromLine(Unit const* from, Unit const* to, Unit const* between)
{
    float const x = to->GetPositionX() - from->GetPositionX();
    float const y = to->GetPositionY() - from->GetPositionY();
    float const length = std::sqrt(x * x + y * y);
    if (length < 1.0f)
        return -1.0f;

    float const dx = between->GetPositionX() - from->GetPositionX();
    float const dy = between->GetPositionY() - from->GetPositionY();
    float const along = (dx * x + dy * y) / length;
    if (along <= 0.0f || along >= length)
        return -1.0f;

    return std::fabs(dy * x - dx * y) / length;
}
}

struct boss_warlord_parjesh_dc : public EOABossAI
{
    boss_warlord_parjesh_dc(Creature* creature) : EOABossAI(creature, DATA_PARJESH)
    {
        _idle.Schedule(1s, [this](TaskContext context)
        {
            if (!Greet())
                context.Repeat(1s);
        });
    }

    void Reset() override
    {
        EOABossAI::Reset();
        _shellbreakerNext = true;
        _marked.Clear();
        me->RemoveAurasDueToSpell(SPELL_ENRAGE);
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        Talk(SAY_AGGRO);
    }

    void ScheduleTasks() override
    {
        ScheduleTimedEvent(3s, [this]
        {
            if (IsHeroic())
                DoCastSelf(SPELL_CALL_REINFORCEMENTS);
            else
            {
                DoCastSelf(_shellbreakerNext ? SPELL_CALL_SHELLBREAKER : SPELL_CALL_CRESTRIDER);
                _shellbreakerNext = !_shellbreakerNext;
            }

            Talk(roll_chance_i(50) ? SAY_CALL : SAY_CRUSH_THEM);
        }, 28s);
        ScheduleTimedEvent(8s, [this] { DoCastRandomTarget(SPELL_THROW_SPEAR, 0, 60.0f, true); }, 12s);
        ScheduleTimedEvent(12s, [this]
        {
            if (Unit* victim = me->GetVictim())
                FaceNow(me, victim);

            DoCastSelf(SPELL_CRASHING_WAVE);
        }, 26s);
        ScheduleHealthCheckEvent(30, [this]
        {
            DoCastSelf(SPELL_ENRAGE, true);
            Talk(EMOTE_ENRAGE);
        });
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        BossAI::OnSpellCast(spell);
        switch (spell->Id)
        {
            case SPELL_CALL_SHELLBREAKER:
                Call(NPC_HATECOIL_SHELLBREAKER);
                break;
            case SPELL_CALL_CRESTRIDER:
                Call(NPC_HATECOIL_CRESTRIDER);
                break;
            case SPELL_CALL_REINFORCEMENTS:
                Call(NPC_HATECOIL_SHELLBREAKER);
                Call(NPC_HATECOIL_CRESTRIDER);
                break;
            case SPELL_CRASHING_WAVE:
                RideWave();
                break;
            case SPELL_IMPALING_SPEAR:
                StrikeWithSpear();
                break;
            default:
                break;
        }
    }

    void JustDied(Unit* killer) override
    {
        EOABossAI::JustDied(killer);
        RemoveAurasFromPlayers(instance, { SPELL_IMPALING_SPEAR_MARK });
        Talk(SAY_DEATH);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!me->IsEngaged() && me->IsAlive())
            _idle.Update(diff);

        EOABossAI::UpdateAI(diff);
    }

private:
    // Two lines while they come up the hill. True when both are said.
    bool Greet()
    {
        if (!instance || instance->GetBossState(DATA_PARJESH) == DONE)
            return true;

        if (!_saidRitual && !LivingPlayersNear(me, 190.0f).empty())
        {
            _saidRitual = true;
            Talk(SAY_INTRO_RITUAL);
            return false;
        }

        if (LivingPlayersNear(me, 80.0f).empty())
            return false;

        Talk(SAY_INTRO_INTRUDERS);
        return true;
    }

    void Call(uint32 entry)
    {
        Position const place = OnGround(me, ParjeshCenter, CallDistance, frand(0.0f, 2.0f * float(M_PI)));
        if (Creature* helper = me->SummonCreature(entry, place, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5000))
            helper->SetFacingToObject(me);
    }

    void RideWave()
    {
        Position const from = me->GetPosition();
        Position const to = me->GetFirstCollisionPosition(WaveLength, 0.0f);
        for (Player* player : PlayersAhead(me, WaveLength, WaveHalfWidth))
            me->CastSpell(player, SPELL_CRASHING_WAVE_HIT, true);

        if (IsHeroic())
            for (uint8 pool = 1; pool <= 5; ++pool)
            {
                float const part = pool / 5.0f;
                Position const place = OnGround(me,
                    from.GetPositionX() + part * (to.GetPositionX() - from.GetPositionX()),
                    from.GetPositionY() + part * (to.GetPositionY() - from.GetPositionY()),
                    from.GetPositionZ() + part * (to.GetPositionZ() - from.GetPositionZ()));
                me->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), SPELL_QUICKSAND, true);
            }

        me->GetMotionMaster()->MoveCharge(to.GetPositionX(), to.GetPositionY(), to.GetPositionZ(), 40.0f);

        // At the end of every wave he takes aim at somebody.
        beside.Schedule(5s, [this](TaskContext context)
        {
            if (me->HasUnitState(UNIT_STATE_CASTING))
            {
                context.Repeat(500ms);
                return;
            }

            // The spear stuns for twelve seconds. A bot does not hide behind an enemy, so the bot who heals is spared
            // while there is anybody else.
            Unit* target = AnybodyButTheTank();
            for (uint8 more = 0; more < 4 && target && IsBot(target) && target->ToPlayer()->HasHealSpec(); ++more)
                target = AnybodyButTheTank();
            if (!target)
                return;

            _marked = target->GetGUID();
            me->CastSpell(target, SPELL_IMPALING_SPEAR_MARK, true);
            Talk(EMOTE_SPEAR, target);
            Talk(SAY_NOWHERE_TO_HIDE);
            DoCast(target, SPELL_IMPALING_SPEAR);
        });
    }

    // The first in the line between him and the marked player gets the spear: an enemy, another player, or the marked.
    void StrikeWithSpear()
    {
        Player* marked = ObjectAccessor::GetPlayer(*me, _marked);
        _marked.Clear();
        if (!marked || !marked->IsAlive())
            return;

        float const width = IsBot(marked) ? LineHalfWidthForBots : LineHalfWidth;
        Unit* struck = marked;
        float nearest = me->GetExactDist2d(marked);
        auto look = [&](Unit* unit, float halfWidth)
        {
            float const away = DistanceFromLine(me, marked, unit);
            float const distance = me->GetExactDist2d(unit);
            if (away >= 0.0f && away <= halfWidth && distance < nearest)
            {
                struck = unit;
                nearest = distance;
            }
        };

        for (uint32 entry : { NPC_HATECOIL_SHELLBREAKER, NPC_HATECOIL_CRESTRIDER })
            for (Creature* helper : Called(entry))
                look(helper, width);

        // Who tanks him stands in front of him all the time: the spear flies past that player.
        for (Player* player : LivingPlayers(me->GetMap()))
            if (player != marked && player != me->GetVictim())
                look(player, LineHalfWidth);

        if (struck->IsPlayer())
        {
            me->CastSpell(struck, SPELL_IMPALING_SPEAR_PLAYER, true);
            if (IsBot(struck))
                if (Aura* aura = struck->GetAura(SPELL_IMPALING_SPEAR_PLAYER))
                    aura->SetDuration(SpearTimeForBots);

            me->CastSpell(struck, SPELL_IMPALING_SPEAR_KNOCK, true);
            Talk(SAY_SPEAR_PLAYER);
        }
        else
        {
            me->CastSpell(struck, SPELL_IMPALING_SPEAR_ENEMY, true);
            Talk(SAY_SPEAR_ENEMY);
        }
    }

    TaskScheduler _idle;                            // runs without a fight
    ObjectGuid _marked;
    bool _saidRitual = false;
    bool _shellbreakerNext = true;
};

void AddSC_boss_warlord_parjesh_dc()
{
    RegisterEOACreatureAI(boss_warlord_parjesh_dc);
}
