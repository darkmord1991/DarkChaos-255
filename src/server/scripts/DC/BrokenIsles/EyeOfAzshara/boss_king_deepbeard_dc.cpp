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
 * Eye of Azshara: King Deepbeard (map 1456).
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/EyeofAzshara/boss_king_deepbeard.cpp), timers from ArgusCore
 * 7.3.5 (src/server/scripts/BrokenIsles/EyeOfAzshara/boss_king_deepbeard.cpp). Both are GPL-2.0-or-later.
 *
 *   boss_king_deepbeard_dc             creature 91797
 *   npc_eoa_marker                     creature 97916
 *   npc_eoa_call_the_seas              creature 97844
 *   spell_eoa_gaseous_bubbles          spell 193018
 *
 * DC deltas vs LegionCore:
 *   * Quake marks the place of every player; it strikes there at once and again four seconds later (Aftershock).
 *     LegionCore has the second blow only on Mythic, ArgusCore and the spell's own text have it always.
 *   * One Quake hurts a person at most twice and a bot once, however many marks lie on one spot: bots stand close
 *     together and do not spread.
 *   * Call the Seas is fourteen patches of water that wander through his hall, not thirty-five.
 *   * His cap for the winter feast is left out.
 *
 * What a bot has to do: leave the water that wanders, heal through the bubbles.
 */

#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "eye_of_azshara_dc.h"

using namespace EyeOfAzshara;
using namespace DCLegionFight;

namespace
{
enum DeepbeardTexts
{
    SAY_AGGRO                       = 0,
    EMOTE_CALL_THE_SEAS             = 1,
    SAY_CALL_THE_SEAS               = 2,
    EMOTE_FRENZY                    = 3,
    SAY_GASEOUS_BUBBLES             = 4,
    SAY_QUAKE                       = 5,
    SAY_DEATH                       = 6
};

enum DeepbeardSpells
{
    SPELL_GROUND_SLAM               = 193093,
    SPELL_GROUND_SLAM_HIT           = 193088,
    SPELL_GASEOUS_BUBBLES           = 193018,
    SPELL_GASEOUS_EXPLOSION         = 193047,
    SPELL_QUAKE                     = 193152,
    SPELL_QUAKE_LOOK                = 193175,
    SPELL_QUAKE_HIT                 = 193159,
    SPELL_AFTERSHOCK_LOOK           = 193167,
    SPELL_AFTERSHOCK_HIT            = 193171,
    SPELL_CALL_THE_SEAS             = 193051,
    SPELL_CALL_THE_SEAS_AREA        = 193054,
    SPELL_CALL_THE_SEAS_WATER       = 193055,
    SPELL_FRENZY                    = 197550
};

float const SlamDistance = 14.0f;
float const QuakeRadius = 5.0f;
float const SeasRadius = 3.0f;
float const SeasSpeed = 4.0f;
float const HallRadius = 45.0f;
uint32 const SeasCount = 14;
uint32 const SeasLife = 20000;
}

struct boss_king_deepbeard_dc : public EOABossAI
{
    boss_king_deepbeard_dc(Creature* creature) : EOABossAI(creature, DATA_DEEPBEARD) { }

    void Reset() override
    {
        EOABossAI::Reset();
        me->RemoveAurasDueToSpell(SPELL_FRENZY);
        RemoveAurasFromPlayers(instance, { SPELL_GASEOUS_BUBBLES, SPELL_CALL_THE_SEAS_WATER });
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        Talk(SAY_AGGRO);
    }

    void ScheduleTasks() override
    {
        ScheduleTimedEvent(6s, [this]
        {
            if (Unit* victim = me->GetVictim())
                FaceNow(me, victim);

            DoCastSelf(SPELL_GROUND_SLAM);
        }, 18s);
        ScheduleTimedEvent(10s, [this]
        {
            Talk(SAY_GASEOUS_BUBBLES);
            DoCastSelf(SPELL_GASEOUS_BUBBLES);
        }, 32s);
        ScheduleTimedEvent(15s, [this]
        {
            Talk(SAY_QUAKE);
            DoCastSelf(SPELL_QUAKE);
        }, 21800ms);
        ScheduleTimedEvent(19s, [this]
        {
            Talk(EMOTE_CALL_THE_SEAS);
            Talk(SAY_CALL_THE_SEAS);
            DoCastSelf(SPELL_CALL_THE_SEAS);
        }, 30s);
        ScheduleHealthCheckEvent(30, [this]
        {
            DoCastSelf(SPELL_FRENZY, true);
            Talk(EMOTE_FRENZY);
        });
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        BossAI::OnSpellCast(spell);
        switch (spell->Id)
        {
            case SPELL_GROUND_SLAM:
            {
                Position const place = OnGround(me, me->GetPosition(), SlamDistance, me->GetOrientation());
                me->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), SPELL_GROUND_SLAM_HIT,
                    true);
                break;
            }
            case SPELL_QUAKE:
                Quake();
                break;
            case SPELL_CALL_THE_SEAS:
                CallTheSeas();
                break;
            default:
                break;
        }
    }

    void JustDied(Unit* killer) override
    {
        EOABossAI::JustDied(killer);
        RemoveAurasFromPlayers(instance, { SPELL_GASEOUS_BUBBLES, SPELL_CALL_THE_SEAS_WATER });
        Talk(SAY_DEATH);
    }

private:
    void Quake()
    {
        std::vector<Position> places;
        for (Player* player : LivingPlayersNear(me, 100.0f))
        {
            places.push_back(OnGround(player, player->GetPositionX(), player->GetPositionY(), player->GetPositionZ()));
            if (Creature* mark = me->SummonCreature(NPC_QUAKE, places.back(), TEMPSUMMON_TIMED_DESPAWN, 6000))
            {
                mark->CastSpell(mark, SPELL_QUAKE_LOOK, true);
                mark->CastSpell(mark, SPELL_AFTERSHOCK_LOOK, true);
            }
        }

        StrikeAt(places, SPELL_QUAKE_HIT);
        beside.Schedule(4s, [this, places](TaskContext /*context*/) { StrikeAt(places, SPELL_AFTERSHOCK_HIT); });
    }

    void StrikeAt(std::vector<Position> const& places, uint32 spellId)
    {
        for (Player* player : LivingPlayersNear(me, 150.0f))
        {
            uint8 blows = IsBot(player) ? 1 : 2;
            for (Position const& place : places)
                if (blows && player->GetExactDist2d(&place) <= QuakeRadius)
                {
                    --blows;
                    me->CastSpell(player, spellId, true);
                }
        }
    }

    void CallTheSeas()
    {
        for (uint32 n = 0; n < SeasCount; ++n)
        {
            // Even over the hall, not heaped in its middle.
            float const distance = HallRadius * std::sqrt(frand(0.0f, 1.0f));
            me->SummonCreature(NPC_CALL_THE_SEAS, OnGround(me, DeepbeardCenter, distance,
                frand(0.0f, 2.0f * float(M_PI))), TEMPSUMMON_TIMED_DESPAWN, SeasLife);
        }
    }
};

// 97916 - Quake: an invisible body that wears the look of a place and does nothing else.
struct npc_eoa_marker : public AreaHelperAI
{
    npc_eoa_marker(Creature* creature) : AreaHelperAI(creature, 0.0f, 1h) { }
};

// 97844 - Call the Seas: a patch of water that wanders. It hurts as long as somebody stands in it.
struct npc_eoa_call_the_seas : public AreaHelperAI
{
    npc_eoa_call_the_seas(Creature* creature) : AreaHelperAI(creature, SeasRadius) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        _home = me->GetPosition();
        DoCastSelf(SPELL_CALL_THE_SEAS_AREA, true);
        scheduler.Schedule(1s, [this](TaskContext context)
        {
            Position const place = OnGround(me, _home, frand(5.0f, 20.0f), frand(0.0f, 2.0f * float(M_PI)));
            if (place.GetExactDist2d(&DeepbeardCenter) < HallRadius)
                me->GetMotionMaster()->MovePoint(1, place, FORCED_MOVEMENT_RUN, SeasSpeed);

            context.Repeat(3s, 4s);
        });
    }

    // Not only when they step in: two patches may lie over each other, and leaving one takes the aura off.
    void OnStay(Player* player) override
    {
        if (player->HasAura(SPELL_CALL_THE_SEAS_WATER))
            return;

        InstanceScript* instance = me->GetInstanceScript();
        Creature* king = instance ? instance->GetCreature(DATA_DEEPBEARD) : nullptr;
        if (king && king->IsAlive() && king->IsInCombat())
            king->CastSpell(player, SPELL_CALL_THE_SEAS_WATER, true);
    }

    void OnLeave(Player* player) override
    {
        player->RemoveAurasDueToSpell(SPELL_CALL_THE_SEAS_WATER);
    }

private:
    Position _home;
};

// 193018 - Gaseous Bubbles: a bubble that is not used up when its time ends bursts over the whole group. On Heroic and
// Mythic it bursts with what is left of it.
class spell_eoa_gaseous_bubbles : public AuraScript
{
    PrepareAuraScript(spell_eoa_gaseous_bubbles);

    void HandleRemove(AuraEffect const* aurEff, AuraEffectHandleModes /*mode*/)
    {
        if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_EXPIRE || aurEff->GetAmount() <= 0)
            return;

        InstanceScript* instance = GetTarget()->GetInstanceScript();
        Creature* king = instance ? instance->GetCreature(DATA_DEEPBEARD) : nullptr;
        if (!king || !king->IsAlive() || !king->IsInCombat())
            return;

        for (Player* player : LivingPlayersNear(king, 100.0f))
        {
            if (king->GetMap()->IsHeroic())
                king->CastCustomSpell(SPELL_GASEOUS_EXPLOSION, SPELLVALUE_BASE_POINT0, aurEff->GetAmount(), player,
                    true);
            else
                king->CastSpell(player, SPELL_GASEOUS_EXPLOSION, true);
        }
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_eoa_gaseous_bubbles::HandleRemove, EFFECT_0,
            SPELL_AURA_SCHOOL_ABSORB, AURA_EFFECT_HANDLE_REAL);
    }
};

void AddSC_boss_king_deepbeard_dc()
{
    RegisterEOACreatureAI(boss_king_deepbeard_dc);
    RegisterEOACreatureAI(npc_eoa_marker);
    RegisterEOACreatureAI(npc_eoa_call_the_seas);
    RegisterSpellScript(spell_eoa_gaseous_bubbles);
}
