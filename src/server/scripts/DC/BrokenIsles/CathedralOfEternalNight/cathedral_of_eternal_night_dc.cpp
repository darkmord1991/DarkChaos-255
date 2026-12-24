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
 * Cathedral of Eternal Night (map 1677): Nal'asha, the orbs of the Orbcasters and the spells of the trash.
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/CathedralEternalNight/cathedral_of_eternal_night.cpp at
 * d107da614). The rest of the trash runs on SmartAI (world database).
 *
 *   npc_cen_nalasha                    118705
 *   npc_cen_felblaze_orb               120110
 *   spell_cen_hits_with_second_spell   233196, 234107, 234817, 237566, 238483, 238489, 238685, 239165, 239236,
 *                                      242022, 242772
 *   spell_cen_animated_books           238480, 238483, 238678
 *   spell_cen_beguiling_biography      238484
 *   spell_cen_fel_strike               236737
 *   spell_cen_shadow_wave              238653
 *   spell_cen_shadow_wall              241598
 *   spell_cen_blinding_glare           239217
 *
 * DC deltas vs LegionCore:
 *   * Nal'asha's spiders are on the floor at once; Legion let them hang from the ceiling for ten seconds.
 *   * Several Legion spells only mark a player; the second spell that hurts him is cast by the server. LegionCore does
 *     that in its core for some of them, here one script does it for all.
 *   * Charm spells of a level 255 creature fail their own level check in 3.3.5, so the aura is put on directly. The
 *     last living player of a group is never charmed.
 */

#include "CellImpl.h"
#include "EventProcessor.h"
#include "GridNotifiers.h"
#include "GridNotifiersImpl.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "TemporarySummon.h"
#include "../../Pandaria/pandaria_script_helpers.h"
#include "cathedral_of_eternal_night_dc.h"
#include <cmath>
#include <list>
#include <unordered_map>

namespace CathedralOfEternalNight::Trash
{
enum Texts
{
    SAY_NALASHA_SPIDERS             = 0
};

enum Spells
{
    // Nal'asha
    SPELL_SPIDER_CALL               = 239052,
    SPELL_VANISH                    = 237394,

    // Felstrider Orbcaster
    SPELL_FELBLAZE_ORB              = 239323,
    SPELL_FELBLAZE_ORB_DAMAGE       = 239326,

    // Marks and the spells behind them
    SPELL_DEMONIC_UPHEAVAL          = 233196,
    SPELL_DEMONIC_UPHEAVAL_MISSILE  = 233201,
    SPELL_CHAOTIC_ENERGY            = 234107,
    SPELL_CHAOTIC_ENERGY_MISSILE    = 236482,
    SPELL_DARK_SOLITUDE             = 234817,
    SPELL_DARK_SOLITUDE_MISSILE     = 234819,
    SPELL_BLISTERING_RAIN           = 237566,
    SPELL_BLISTERING_RAIN_MISSILE   = 237567,
    SPELL_FEL_BLAST                 = 238489,
    SPELL_FEL_BLAST_DAMAGE          = 236566,
    SPELL_CHOKING_VINES             = 238685,
    SPELL_CHOKING_VINES_CHANNEL     = 238688,
    SPELL_CHOOSE_BOOK               = 239165,
    SPELL_THROW_ARCANE_TOME         = 239101,
    SPELL_FOCUSED_DESTRUCTION       = 239236,
    SPELL_FOCUSED_DESTRUCTION_HIT   = 239237,
    SPELL_VILE_ROOTS                = 242772,
    SPELL_VILE_ROOTS_STUN           = 242792,
    SPELL_BEGUILING_BIOGRAPHY       = 238483,
    SPELL_BEGUILING_BIOGRAPHY_CHARM = 238484,
    SPELL_ALLURING_AROMA            = 242022,
    SPELL_ALLURING_AROMA_CHARM      = 237391,

    SPELL_FETTERING_FICTION         = 238480,
    SPELL_STIFLING_SATIRE           = 238678,

    SPELL_FEL_STRIKE_FIRE           = 240276,
    SPELL_SHADOW_WAVE_PUDDLE        = 238654,
    SPELL_SHADOW_WALL_PROTECTION    = 241937
};

enum Events
{
    EVENT_SPIDER_CALL               = 1,
    EVENT_SPIDERS,
    EVENT_VANISH
};

int32 const CharmTime = 8 * IN_MILLISECONDS;

// Charmed for eight seconds, unless nobody else would be left to fight.
void CharmPlayer(Unit* caster, Unit* target, uint32 spellId)
{
    if (!target->IsPlayer() || target->IsCharmed())
        return;

    bool somebodyElse = false;
    for (auto const& ref : target->GetMap()->GetPlayers())
        if (Player const* player = ref.GetSource())
            somebodyElse |= player != target && DCCathedral::IsFighter(player) && !player->IsCharmed()
                && player->IsWithinDistInMap(caster, 60.0f);

    if (!somebodyElse)
        return;

    if (Aura* aura = caster->AddAura(spellId, target))
    {
        aura->SetMaxDuration(CharmTime);
        aura->SetDuration(CharmTime);
    }
}

// 118705 - Nal'asha guards the stairs to the summit; fel barriers hold the group in while she lives.
struct npc_cen_nalasha : public ScriptedAI
{
    npc_cen_nalasha(Creature* creature) : ScriptedAI(creature), _summons(creature),
        _instance(creature->GetInstanceScript())
    {
    }

    void Reset() override
    {
        scheduler.CancelAll();
        _events.Reset();
        _summons.DespawnAll();
        if (_instance)
            _instance->SetData(DATA_NALASHA, NOT_STARTED);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _events.ScheduleEvent(EVENT_SPIDER_CALL, 4s, 5s);
        _events.ScheduleEvent(EVENT_VANISH, 9s, 11s);

        // The barrier behind the group: late enough that everybody is inside.
        scheduler.Schedule(6s, [this](TaskContext const& /*context*/)
        {
            if (_instance)
                _instance->SetData(DATA_NALASHA, IN_PROGRESS);
        });
    }

    void JustSummoned(Creature* summon) override
    {
        _summons.Summon(summon);
        DoZoneInCombat(summon);
    }

    void SummonedCreatureDespawn(Creature* summon) override
    {
        _summons.Despawn(summon);
    }

    void JustDied(Unit* /*killer*/) override
    {
        scheduler.CancelAll();
        _summons.DespawnAll();
        if (_instance)
            _instance->SetData(DATA_NALASHA, DONE);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        scheduler.Update(diff);
        _events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (uint32 const eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_SPIDER_CALL:
                    DCPandaria::SayIfText(me, SAY_NALASHA_SPIDERS);
                    DoCastSelf(SPELL_SPIDER_CALL);
                    _events.ScheduleEvent(EVENT_SPIDERS, 2600ms);
                    _events.Repeat(15s, 16s);
                    break;
                case EVENT_SPIDERS:
                    for (uint8 i = 0; i < 3; ++i)
                    {
                        Position place = me->GetPosition();
                        place.m_positionX += frand(-6.0f, 6.0f);
                        place.m_positionY += frand(-6.0f, 6.0f);
                        me->UpdateAllowedPositionZ(place.m_positionX, place.m_positionY, place.m_positionZ);
                        me->SummonCreature(NPC_WEB_SPIDER, place, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5 * IN_MILLISECONDS);
                    }
                    break;
                case EVENT_VANISH:
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 40.0f, true))
                    {
                        DoCastAOE(SPELL_VANISH, true);
                        float x, y, z;
                        target->GetClosePoint(x, y, z, me->GetObjectSize(), 1.0f, float(M_PI));
                        me->NearTeleportTo(x, y, z, me->GetAngle(target));
                    }
                    _events.Repeat(15s, 16s);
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
    SummonList _summons;
    InstanceScript* _instance;
};

// 120110 - Felblaze Orb: burns whoever comes near, each of them at most once in five seconds.
struct npc_cen_felblaze_orb : public ScriptedAI
{
    npc_cen_felblaze_orb(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetControlled(true, UNIT_STATE_ROOT);
    }

    void AttackStart(Unit* /*who*/) override { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        me->AddAura(SPELL_FELBLAZE_ORB, me);
        me->DespawnOrUnsummon(10s);
        scheduler.Schedule(1500ms, [this](TaskContext context)
        {
            Burn();
            context.Repeat(500ms);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        _time += diff;
        scheduler.Update(diff);
    }

private:
    void Burn()
    {
        for (auto const& ref : me->GetMap()->GetPlayers())
        {
            Player* player = ref.GetSource();
            if (!DCCathedral::IsFighter(player) || !player->IsWithinDist2d(me, 4.0f))
                continue;

            uint32& next = _nextBurn[player->GetGUID()];
            if (_time < next)
                continue;

            next = _time + 5 * IN_MILLISECONDS;
            if (Aura* aura = me->AddAura(SPELL_FELBLAZE_ORB_DAMAGE, player))
            {
                aura->SetMaxDuration(1100);             // one tick
                aura->SetDuration(1100);
            }
        }
    }

    std::unordered_map<ObjectGuid, uint32> _nextBurn;
    uint32 _time = 1;
};

// The first spell only marks its targets, the second one does the work.
class spell_cen_hits_with_second_spell : public SpellScript
{
    PrepareSpellScript(spell_cen_hits_with_second_spell);

    static uint32 GetSecondSpell(uint32 spellId)
    {
        switch (spellId)
        {
            case SPELL_DEMONIC_UPHEAVAL:
                return SPELL_DEMONIC_UPHEAVAL_MISSILE;
            case SPELL_CHAOTIC_ENERGY:
                return SPELL_CHAOTIC_ENERGY_MISSILE;
            case SPELL_DARK_SOLITUDE:
                return SPELL_DARK_SOLITUDE_MISSILE;
            case SPELL_BLISTERING_RAIN:
                return SPELL_BLISTERING_RAIN_MISSILE;
            case SPELL_FEL_BLAST:
                return SPELL_FEL_BLAST_DAMAGE;
            case SPELL_CHOKING_VINES:
                return SPELL_CHOKING_VINES_CHANNEL;
            case SPELL_FOCUSED_DESTRUCTION:
                return SPELL_FOCUSED_DESTRUCTION_HIT;
            case SPELL_VILE_ROOTS:
                return SPELL_VILE_ROOTS_STUN;
            default:
                return 0;
        }
    }

    void HandleHit(SpellEffIndex /*effIndex*/)
    {
        Unit* caster = GetCaster();
        Unit* target = GetHitUnit();
        if (!target)
            return;

        switch (GetSpellInfo()->Id)
        {
            case SPELL_BEGUILING_BIOGRAPHY:
                CharmPlayer(caster, target, SPELL_BEGUILING_BIOGRAPHY_CHARM);
                return;
            case SPELL_ALLURING_AROMA:
                CharmPlayer(caster, target, SPELL_ALLURING_AROMA_CHARM);
                return;
            case SPELL_CHOOSE_BOOK:
                // The caster is its own target here; the book flies when this cast is over.
                caster->m_Events.AddEventAtOffset([caster]
                {
                    if (Unit* victim = caster->GetVictim())
                        caster->CastSpell(victim, SPELL_THROW_ARCANE_TOME, false);
                }, 100ms);
                return;
            default:
                break;
        }

        if (uint32 const second = GetSecondSpell(GetSpellInfo()->Id))
            caster->CastSpell(target, second, true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_cen_hits_with_second_spell::HandleHit, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 238480, 238483, 238678 - the spells of the books: their target type means "everybody in the area" to 3.3.5.
class spell_cen_animated_books : public SpellScript
{
    PrepareSpellScript(spell_cen_animated_books);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject const* object)
        {
            return !object->IsPlayer() || !DCCathedral::IsFighter(object->ToPlayer());
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_cen_animated_books::FilterTargets, EFFECT_ALL,
            TARGET_UNIT_SRC_AREA_ENTRY);
    }
};

// 238484 - Beguiling Biography lets go of whoever is down to 30 percent.
class spell_cen_beguiling_biography : public AuraScript
{
    PrepareAuraScript(spell_cen_beguiling_biography);

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        if (GetTarget()->HealthBelowPct(31))
            Remove();
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_cen_beguiling_biography::HandlePeriodic, EFFECT_2,
            SPELL_AURA_PERIODIC_DUMMY);
    }
};

// Places in a line in front of the caster, on the floor.
template <class F>
void ForLineInFront(Unit* caster, float step, uint8 count, F&& what)
{
    for (uint8 i = 1; i <= count; ++i)
    {
        Position place = caster->GetPosition();
        place.m_positionX += std::cos(caster->GetOrientation()) * step * i;
        place.m_positionY += std::sin(caster->GetOrientation()) * step * i;
        caster->UpdateAllowedPositionZ(place.m_positionX, place.m_positionY, place.m_positionZ);
        what(i, place);
    }
}

// 236737 - Fel Strike: a line of fire runs away from the caster.
class spell_cen_fel_strike : public SpellScript
{
    PrepareSpellScript(spell_cen_fel_strike);

    void HandleAfterCast()
    {
        Unit* caster = GetCaster();
        ForLineInFront(caster, 3.0f, 11, [caster](uint8 number, Position const& place)
        {
            caster->m_Events.AddEventAtOffset([caster, place]
            {
                if (caster->IsAlive())
                    caster->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(),
                        SPELL_FEL_STRIKE_FIRE, true);
            }, Milliseconds(100 * number));
        });
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_cen_fel_strike::HandleAfterCast);
    }
};

// 238653 - Shadow Wave leaves a puddle every five yards.
class spell_cen_shadow_wave : public SpellScript
{
    PrepareSpellScript(spell_cen_shadow_wave);

    void HandleAfterCast()
    {
        Unit* caster = GetCaster();
        ForLineInFront(caster, 5.0f, 6, [caster](uint8 /*number*/, Position const& place)
        {
            caster->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(),
                SPELL_SHADOW_WAVE_PUDDLE, true);
        });
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_cen_shadow_wave::HandleAfterCast);
    }
};

// 241598 - Shadow Wall protects the friends within ten yards for ten seconds, as long as it stands itself.
class spell_cen_shadow_wall : public AuraScript
{
    PrepareAuraScript(spell_cen_shadow_wall);

    void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Unit* target = GetTarget();
        std::list<Unit*> friends;
        Acore::AnyFriendlyUnitInObjectRangeCheck check(target, target, 10.0f);
        Acore::UnitListSearcher<Acore::AnyFriendlyUnitInObjectRangeCheck> searcher(target, friends, check);
        Cell::VisitObjects(target, searcher, 10.0f);
        for (Unit* unit : friends)
            if (unit->IsAlive() && unit->IsInCombat())
                target->AddAura(SPELL_SHADOW_WALL_PROTECTION, unit);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_cen_shadow_wall::HandleApply, EFFECT_0, SPELL_AURA_DUMMY,
            AURA_EFFECT_HANDLE_REAL);
    }
};

// 239217 - Blinding Glare: whoever looks away is spared. A playerbot does so in two of three cases.
class spell_cen_blinding_glare : public SpellScript
{
    PrepareSpellScript(spell_cen_blinding_glare);

    // Every effect asks for its own targets, so the answer is found once.
    bool IsSpared(WorldObject const* object)
    {
        auto const [itr, isNew] = _spared.try_emplace(object->GetGUID(), false);
        if (isNew)
            itr->second = !object->HasInArc(float(M_PI), GetCaster())
                || (object->IsPlayer() && DCCathedral::IsBot(object->ToPlayer()) && urand(0, 2) != 0);

        return itr->second;
    }

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([this](WorldObject const* object)
        {
            return IsSpared(object);
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_cen_blinding_glare::FilterTargets, EFFECT_ALL,
            TARGET_UNIT_SRC_AREA_ENEMY);
    }

    std::unordered_map<ObjectGuid, bool> _spared;
};
}

using namespace CathedralOfEternalNight;
using namespace CathedralOfEternalNight::Trash;

void AddSC_cathedral_of_eternal_night_dc()
{
    RegisterCENCreatureAI(npc_cen_nalasha);
    RegisterCENCreatureAI(npc_cen_felblaze_orb);
    RegisterSpellScript(spell_cen_hits_with_second_spell);
    RegisterSpellScript(spell_cen_animated_books);
    RegisterSpellScript(spell_cen_beguiling_biography);
    RegisterSpellScript(spell_cen_fel_strike);
    RegisterSpellScript(spell_cen_shadow_wave);
    RegisterSpellScript(spell_cen_shadow_wall);
    RegisterSpellScript(spell_cen_blinding_glare);
}
