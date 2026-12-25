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
 * Eye of Azshara: Lady Hatecoil (map 1456).
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/EyeofAzshara/boss_lady_hatecoil.cpp), timers from ArgusCore
 * 7.3.5 (src/server/scripts/BrokenIsles/EyeOfAzshara/boss_lady_hatecoil.cpp). Both are GPL-2.0-or-later.
 *
 *   boss_lady_hatecoil_dc              creature 91789
 *   npc_eoa_monsoon                    creature 99852
 *   spell_eoa_static_nova              spell 193597
 *   spell_eoa_curse_of_the_witch       spell 193698
 *
 * DC deltas vs LegionCore:
 *   * The Arcanists are spawns of the map and stay dead with the instance. When two of the four are dead she comes
 *     down.
 *   * The sand dunes are the objects that lie there. Lightning and Monsoons blow them away; they are back when she has
 *     won.
 *   * The first casts come earlier: a fight lasts about 40 seconds here.
 *   * A bot does not know the dunes. It is sheltered when a dune lies within ten yards, a person has to stand on one. A
 *     bot's curse kills the globules on all sides, a person has to look at them.
 *
 * What a bot has to do: kill the Arcanists first, then stay near the sand dunes; kill the globules.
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
enum HatecoilTexts
{
    SAY_AGGRO                       = 0,
    SAY_NOVA                        = 1,
    EMOTE_NOVA                      = 2,
    EMOTE_STORM                     = 3,
    SAY_STORM                       = 4,
    SAY_FOCUSED                     = 5,
    SAY_DEATH                       = 6
};

enum HatecoilSpells
{
    SPELL_ARCANE_SHIELDING          = 197868,
    SPELL_CRACKLING_THUNDER         = 197326,
    SPELL_STATIC_NOVA               = 193597,
    SPELL_FOCUSED_LIGHTNING         = 193611,
    SPELL_EXCESS_LIGHTNING          = 193624,
    SPELL_CURSE_ONE                 = 193712,
    SPELL_CURSE_THREE               = 193716,
    SPELL_CURSE_FIVE                = 193717,
    SPELL_CURSE_OF_THE_WITCH        = 193698,
    SPELL_CURSE_RELEASE             = 193700,
    SPELL_BECKON_STORM              = 193682,
    SPELL_MONSOON_LOOK              = 196609,
    SPELL_MONSOON_KNOCK_UP          = 196610
};

uint32 const ArcanistsToKill = 2;
float const FlightHeight = 14.0f;
float const ArenaRadius = 45.0f;
float const DuneRadius = 4.0f;
float const DuneRadiusForBots = 10.0f;
float const ExcessRadius = 5.0f;
float const ExcessDuneRadius = 6.0f;
float const MonsoonRadius = 3.0f;
float const MonsoonSpeed = 4.5f;
float const CurseKnockRange = 30.0f;
float const CurseKillRange = 40.0f;
float const CurseArc = float(M_PI) / 6.0f;

// Which curse comes when, as the live game's logs show it.
uint32 const curses[] =
{
    SPELL_CURSE_ONE, SPELL_CURSE_THREE, SPELL_CURSE_ONE, SPELL_CURSE_FIVE, SPELL_CURSE_THREE, SPELL_CURSE_FIVE
};

bool IsOnDune(Player const* player)
{
    return player->FindNearestGameObject(GO_SAND_DUNE, IsBot(player) ? DuneRadiusForBots : DuneRadius, true) != nullptr;
}

void BlowDunesAway(WorldObject const* center, float radius)
{
    std::list<GameObject*> dunes;
    center->GetGameObjectListWithEntryInGrid(dunes, GO_SAND_DUNE, radius);
    for (GameObject* dune : dunes)
        if (dune->isSpawned())
            dune->DespawnOrUnsummon(0ms, 2h);
}

void RestoreDunes(WorldObject const* center)
{
    std::list<GameObject*> dunes;
    center->GetGameObjectListWithEntryInGrid(dunes, GO_SAND_DUNE, 120.0f);
    for (GameObject* dune : dunes)
        if (!dune->isSpawned())
            dune->Respawn();
}
}

struct boss_lady_hatecoil_dc : public EOABossAI
{
    boss_lady_hatecoil_dc(Creature* creature) : EOABossAI(creature, DATA_HATECOIL)
    {
        _idle.Schedule(500ms, [this](TaskContext /*context*/) { TakePlace(); });
    }

    void Reset() override
    {
        EOABossAI::Reset();
        _curse = 0;
        _monsoons = 0;
        RestoreDunes(me);
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        Talk(SAY_AGGRO);
    }

    void ScheduleTasks() override
    {
        ScheduleTimedEvent(5s, [this] { DoCastSelf(curses[_curse++ % std::size(curses)]); }, 24s);
        ScheduleTimedEvent(11s, [this]
        {
            Talk(SAY_NOVA);
            Talk(EMOTE_NOVA);
            DoCastSelf(SPELL_STATIC_NOVA);
        }, 34s);
        ScheduleTimedEvent(17s, [this]
        {
            Talk(EMOTE_STORM);
            Talk(SAY_STORM);
            DoCastSelf(SPELL_BECKON_STORM);
        }, 47s);
        ScheduleTimedEvent(24s, [this]
        {
            Talk(SAY_FOCUSED);
            DoCastSelf(SPELL_FOCUSED_LIGHTNING);
        }, 36s);
        if (IsHeroic())
            ScheduleTimedEvent(14s, [this] { CallMonsoons(); }, 21s);

        beside.Schedule(4s, [this](TaskContext context)
        {
            for (Player* player : LivingPlayersNear(me, 150.0f))
                if (player->IsInCombatWith(me) && player->GetExactDist2d(&HatecoilCenter) > ArenaRadius)
                    me->CastSpell(player, SPELL_CRACKLING_THUNDER, true);

            context.Repeat(4s);
        });
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spell) override
    {
        Player* player = target->ToPlayer();
        if (!player)
            return;

        switch (spell->Id)
        {
            case SPELL_CURSE_ONE:
            case SPELL_CURSE_THREE:
            case SPELL_CURSE_FIVE:
                me->CastSpell(player, SPELL_CURSE_OF_THE_WITCH, true);
                break;
            case SPELL_BECKON_STORM:
                me->SummonCreature(NPC_SALTSEA_GLOBULE, OnGround(player, player->GetPosition(), 4.0f,
                    frand(0.0f, 2.0f * float(M_PI))), TEMPSUMMON_CORPSE_TIMED_DESPAWN, 3000);
                break;
            case SPELL_FOCUSED_LIGHTNING:
                BlowDunesAway(player, ExcessDuneRadius);
                for (Player* other : LivingPlayersNear(player, ExcessRadius))
                    if (other != player)
                        me->CastSpell(other, SPELL_EXCESS_LIGHTNING, true);
                break;
            default:
                break;
        }
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_ARCANIST_DIED || !_shielded)
            return;

        me->RemoveAuraFromStack(SPELL_ARCANE_SHIELDING);
        if (instance->GetData(DATA_ARCANISTS_DEAD) < ArcanistsToKill)
            return;

        _shielded = false;
        me->GetMotionMaster()->MovePoint(1, me->GetHomePosition(), FORCED_MOVEMENT_NONE, FlightHeight / 2.0f, false);
        _idle.Schedule(2500ms, [this](TaskContext /*context*/) { ComeDown(); });
    }

    void JustDied(Unit* killer) override
    {
        EOABossAI::JustDied(killer);
        RestoreDunes(me);
        RemoveAurasFromPlayers(instance, { SPELL_CURSE_OF_THE_WITCH, SPELL_CRACKLING_THUNDER });
        Talk(SAY_DEATH);
    }

    void UpdateAI(uint32 diff) override
    {
        if (me->IsAlive())
            _idle.Update(diff);

        EOABossAI::UpdateAI(diff);
    }

private:
    // While at least three of her Arcanists live she floats out of reach behind their shields.
    void TakePlace()
    {
        uint32 const dead = instance ? instance->GetData(DATA_ARCANISTS_DEAD) : ArcanistsToKill;
        if (dead >= ArcanistsToKill)
        {
            ComeDown();
            return;
        }

        _shielded = true;
        SetOutOfReach(me, true);
        me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        me->SetDisableGravity(true);
        Position const& home = me->GetHomePosition();
        me->NearTeleportTo(home.GetPositionX(), home.GetPositionY(), home.GetPositionZ() + FlightHeight,
            home.GetOrientation());
        for (uint32 shield = dead; shield < ArcanistsToKill; ++shield)
            DoCastSelf(SPELL_ARCANE_SHIELDING, true);
    }

    void ComeDown()
    {
        Position const& home = me->GetHomePosition();
        me->SetDisableGravity(false);
        me->NearTeleportTo(home.GetPositionX(), home.GetPositionY(), home.GetPositionZ(), home.GetOrientation());
        me->RemoveAurasDueToSpell(SPELL_ARCANE_SHIELDING);
        me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        SetOutOfReach(me, false);
    }

    // One each for the first two times, then three, then five.
    void CallMonsoons()
    {
        uint8 const count = _monsoons < 2 ? 1 : _monsoons < 6 ? 3 : 5;
        ++_monsoons;
        std::list<Unit*> targets;
        SelectTargetList(targets, count, SelectTargetMethod::Random, 0, 80.0f, true);
        for (Unit* target : targets)
            me->SummonCreature(NPC_MONSOON, OnGround(target, target->GetPosition(), 12.0f,
                frand(0.0f, 2.0f * float(M_PI))), TEMPSUMMON_TIMED_DESPAWN, 30000);
    }

    TaskScheduler _idle;                            // runs without a fight too
    std::size_t _curse = 0;
    uint8 _monsoons = 0;
    bool _shielded = false;
};

// 99852 - Monsoon: a small whirlwind that goes after the nearest player and throws everybody up once.
struct npc_eoa_monsoon : public AreaHelperAI
{
    npc_eoa_monsoon(Creature* creature) : AreaHelperAI(creature, MonsoonRadius) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_MONSOON_LOOK, true);
        scheduler.Schedule(1500ms, [this](TaskContext context)
        {
            Player* nearest = nullptr;
            for (Player* player : LivingPlayersNear(me, 80.0f))
                if (!nearest || me->GetExactDist2d(player) < me->GetExactDist2d(nearest))
                    nearest = player;

            if (nearest && me->GetExactDist2d(nearest) > 1.0f)
                me->GetMotionMaster()->MovePoint(1, nearest->GetPosition(), FORCED_MOVEMENT_RUN, MonsoonSpeed);

            BlowDunesAway(me, MonsoonRadius);
            context.Repeat(500ms);
        });
    }

    void OnEnter(Player* player) override
    {
        if (_thrown.insert(player->GetGUID()).second)
            me->CastSpell(player, SPELL_MONSOON_KNOCK_UP, true);
    }

private:
    std::set<ObjectGuid> _thrown;
};

// 193597 - Static Nova: whoever stands on a sand dune does not touch the water.
class spell_eoa_static_nova : public SpellScript
{
    PrepareSpellScript(spell_eoa_static_nova);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject* target)
        {
            Player const* player = target->ToPlayer();
            return player && IsOnDune(player);
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_eoa_static_nova::FilterTargets, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENEMY);
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_eoa_static_nova::FilterTargets, EFFECT_1,
            TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

// 193698 - Curse of the Witch: when it ends, its bearer pushes away who stands ahead and bursts the globules there.
class spell_eoa_curse_of_the_witch : public AuraScript
{
    PrepareAuraScript(spell_eoa_curse_of_the_witch);

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Player* bearer = GetTarget()->ToPlayer();
        if (!bearer || !bearer->IsAlive() || !bearer->IsInWorld())
            return;

        bearer->CastSpell(bearer, SPELL_CURSE_RELEASE, true);
        for (Player* player : LivingPlayersNear(bearer, CurseKnockRange))
            if (player != bearer && bearer->HasInArc(CurseArc, player))
                player->KnockbackFrom(bearer->GetPositionX(), bearer->GetPositionY(), 20.0f, 6.5f);

        std::list<Creature*> globules;
        bearer->GetCreatureListWithEntryInGrid(globules, NPC_SALTSEA_GLOBULE, CurseKillRange);
        for (Creature* globule : globules)
            if (globule->IsAlive() && (IsBot(bearer) || bearer->HasInArc(CurseArc, globule)))
                Unit::Kill(bearer, globule);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_eoa_curse_of_the_witch::HandleRemove, EFFECT_0,
            SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

void AddSC_boss_lady_hatecoil_dc()
{
    RegisterEOACreatureAI(boss_lady_hatecoil_dc);
    RegisterEOACreatureAI(npc_eoa_monsoon);
    RegisterSpellScript(spell_eoa_static_nova);
    RegisterSpellScript(spell_eoa_curse_of_the_witch);
}
