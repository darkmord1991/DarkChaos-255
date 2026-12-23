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
 * Throne of Thunder (map 1098): the enemies between the bosses, from Ji-Kun's nest to the Twin Consorts.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/ThroneOfThunder/throne_of_thunder.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   npc_tot_halls_trash                creatures 69382, 69383, 70179, 70206, 70209, 70224, 70227, 70232
 *   npc_tot_halls_roaming_fog          creature 68313
 *   npc_tot_halls_dark_ritualist       creature 69702
 *   npc_tot_halls_qons_master          creatures 70202, 70205
 *   npc_tot_halls_celestial_shaper     creature 70240
 *   spell_tot_halls_ritual_lightning   spells 137994, 137995
 *   spell_tot_halls_triumphant_roar    spell 139815
 *   spell_tot_halls_cosmic_strike      spell 139774
 *   spell_tot_halls_putrify            spell 139316
 *   spell_tot_halls_rot                spell 139315
 *   spell_tot_halls_triumphant_rush    spell 139803
 *   spell_tot_halls_spare_bots         spells 136841, 137998, 139215, 139313, 139771, 139797
 *   spell_tot_halls_spare_bots_aura    spells 122962, 139310, 139314
 *
 * Most of them only cast this and that from time to time; what and when lies in a table. The last roaming fog lets
 * Durumu speak. The ritualists and guards keep the raid from the anima orb, Manchu and Weisheng keep it from Iron Qon.
 *
 * DC deltas vs LoA:
 *   * Roaming fogs do not bite with Gnawed Upon; LoA had that switched off as well.
 *   * Each of the six ritualists picks one of four looks of his own, so no two are alike.
 *   * A malignant ooze heals itself (10 percent a second) only as long as nobody fights it. LoA has no script for it.
 *   * Rot takes at most 15 percent of anybody's health: scavengers come in packs and die together.
 *   * Foul Venom looks for somebody who does not have it yet, and Putrify stops at ten stacks.
 *   * Nothing throws bots around, and what they do not step out of takes a small part of their health.
 */

#include "Creature.h"
#include "EventMap.h"
#include "InstanceScript.h"
#include "Map.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "../pandaria_script_helpers.h"
#include "throne_of_thunder_dc.h"
#include <list>

using namespace ThroneOfThunder;
using namespace DCPandariaToT;

namespace
{
enum HallsSpells
{
    // Durumu's hall and the sewers
    SPELL_MALIGNANT                 = 136840,
    SPELL_OOZE_EXPLOSION            = 136841,
    SPELL_MUCK_SPIT                 = 139309,
    SPELL_FOUL_VENOM                = 139310,
    SPELL_FRENZIED_CONSUMPTION      = 139311,
    SPELL_FRENZIED_CONSUMPTION_HIT  = 139313,
    SPELL_INFECTED_BITE             = 139314,
    SPELL_ROT                       = 139315,
    SPELL_PUTRIFY                   = 139317,

    // Around the anima orb
    SPELL_LONG_RANGE_LIGHTNING      = 137994,
    SPELL_SHORT_RANGE_LIGHTNING     = 137995,
    SPELL_SHADOW_NOVA               = 137998,
    SPELL_FIRE_BLAST                = 138099,
    SPELL_SHOCKWAVE                 = 139215,
    SPELL_INTERRUPT_SHIELD          = 140021,

    // Iron Qon's men
    SPELL_WILD_SMASH                = 139797,
    SPELL_TRIUMPHANT_RUSH           = 139803,
    SPELL_TRIUMPHANT_ROAR           = 139815,
    SPELL_SIT                       = 139814,
    SPELL_CARNIVOROUS_BITE          = 122962,
    SPELL_LEAPING_RUSH              = 121190,

    // On the way to the Twin Consorts
    SPELL_SIPHON_ESSENCE            = 139590,
    SPELL_LIGHTNING_LASH            = 139771,
    SPELL_COSMIC_STRIKE             = 139772
};

enum HallsTexts
{
    // Dark Ritualist
    SAY_RITUALIST_ENGAGED           = 0,
    SAY_RITUALIST_HALF              = 1,
    SAY_RITUALIST_LAST              = 2,

    // Iron Qon, from afar
    SAY_QON_MANCHU                  = 0,
    SAY_QON_MANCHU_DIES             = 1,
    SAY_QON_WEISHENG                = 2,
    SAY_QON_WEISHENG_DIES           = 3
};

enum class Aim : uint8
{
    Victim,
    Self,
    NotTheVictim,
    Untouched,                      // not the victim, and somebody who does not have this aura yet
    Ahead                           // a cone: it turns to its victim once
};

struct HallsSpell
{
    uint32 Entry;
    uint32 Spell;
    Aim Target;
    uint32 FirstMin;                // all times in ms
    uint32 FirstMax;
    uint32 Min;
    uint32 Max;
};

HallsSpell const HallsSpellTable[] =
{
    { NPC_RITUAL_GUARD,       SPELL_SHOCKWAVE,            Aim::Ahead,         5500, 12500,  8500, 15500 },
    { NPC_RITUAL_GUARD,       SPELL_SHADOW_NOVA,          Aim::NotTheVictim, 15000, 35000, 13000, 25000 },
    { NPC_DARK_RITUALIST,     SPELL_SHADOW_NOVA,          Aim::NotTheVictim, 15000, 35000, 15000, 35000 },
    { NPC_DARK_RITUALIST,     SPELL_FIRE_BLAST,           Aim::NotTheVictim, 15000, 40000, 15000, 40000 },

    { NPC_MUCKBAT,            SPELL_MUCK_SPIT,            Aim::NotTheVictim,  3500, 12500,  6000, 15000 },
    { NPC_SPIDERLING,         SPELL_FOUL_VENOM,           Aim::Untouched,     3500, 12500,  6000, 15000 },
    { NPC_ROTTING_SCAVENGER,  SPELL_FRENZIED_CONSUMPTION, Aim::Ahead,         8500, 19000, 12000, 20000 },
    { NPC_ROTTING_SCAVENGER,  SPELL_INFECTED_BITE,        Aim::Victim,        2500,  5000,  6500,  7500 },

    { NPC_MANCHU,             SPELL_WILD_SMASH,           Aim::Ahead,         4500,  8000,  8500, 17500 },
    { NPC_MANCHU,             SPELL_TRIUMPHANT_RUSH,      Aim::Ahead,        12500, 12500, 12500, 12500 },
    { NPC_WEISHEN,            SPELL_TRIUMPHANT_ROAR,      Aim::Self,         10500, 10500, 10500, 10500 },
    { NPC_UNTRAINED_QUILEN,   SPELL_CARNIVOROUS_BITE,     Aim::Victim,        2500, 12000,  8500, 20000 },
    { NPC_UNTRAINED_QUILEN,   SPELL_LEAPING_RUSH,         Aim::NotTheVictim, 12500, 25000, 12500, 25000 },
    { NPC_UNTRAINED_QUILEN_2, SPELL_CARNIVOROUS_BITE,     Aim::Victim,        2500, 12000,  8500, 20000 },
    { NPC_UNTRAINED_QUILEN_2, SPELL_LEAPING_RUSH,         Aim::NotTheVictim, 12500, 25000, 12500, 25000 },

    { NPC_CELESTIAL_SHAPER,   SPELL_LIGHTNING_LASH,       Aim::NotTheVictim,  2500,  6000,  2500,  3000 },
    { NPC_CELESTIAL_SHAPER,   SPELL_COSMIC_STRIKE,        Aim::Self,          8000, 20000,  8500, 20000 }
};

// The looks of the ritualists, four for each of their places around the orb
uint32 const RitualistLooks[6][4] =
{
    { 137618, 137898, 137899, 137900 },
    { 137902, 137903, 137904, 137906 },
    { 137944, 137945, 137946, 137947 },
    { 137948, 137949, 137951, 137952 },
    { 137953, 137954, 137955, 137956 },
    { 137957, 137958, 137959, 137960 }
};

Position const FogCenter            = { 5895.83f, 4512.63f, -6.276f, 0.0f };        // of Durumu's hall
Position const RitualCenter         = { 5730.9f, 4806.7f, 75.36f, 0.0f };

// Too heavy to be thrown around
bool IsHeavy(uint32 entry)
{
    switch (entry)
    {
        case NPC_DARK_RITUALIST:
        case NPC_RITUAL_GUARD:
        case NPC_MANCHU:
        case NPC_WEISHEN:
        case NPC_CELESTIAL_SHAPER:
            return true;
        default:
            return false;
    }
}
}

// Casts what the table has for its entry. The others below add to it.
struct npc_tot_halls_trash : public ScriptedAI
{
    npc_tot_halls_trash(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript())
    {
        if (IsHeavy(me->GetEntry()))
        {
            me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_KNOCK_BACK, true);
            me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_KNOCK_BACK_DEST, true);
        }
    }

    void Reset() override
    {
        _events.Reset();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        static_assert(std::size(HallsSpellTable) < EVENT_OWN, "the events of the table reach those of the scripts");
        for (std::size_t i = 0; i < std::size(HallsSpellTable); ++i)
            if (HallsSpellTable[i].Entry == me->GetEntry())
                _events.ScheduleEvent(uint32(i) + 1, Milliseconds(HallsSpellTable[i].FirstMin),
                    Milliseconds(HallsSpellTable[i].FirstMax));

        // Both come back with the addon when it goes home.
        me->RemoveAurasDueToSpell(SPELL_SIT);
        me->RemoveAurasDueToSpell(SPELL_MALIGNANT);
    }

    void JustDied(Unit* /*killer*/) override
    {
        if (me->GetEntry() == NPC_QUIVERING_BLOB)
            DoCastSelf(SPELL_OOZE_EXPLOSION, true);
        else if (me->GetEntry() == NPC_ROTTING_SCAVENGER)
            DoCastSelf(SPELL_ROT, true);
    }

    void UpdateAI(uint32 diff) override
    {
        if (_aimed.IsRunning(me))
            return;

        if (!UpdateVictim())
            return;

        _events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = _events.ExecuteEvent())
        {
            if (eventId <= std::size(HallsSpellTable))
                CastFromTable(HallsSpellTable[eventId - 1]);
            else
                HandleEvent(eventId);

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

protected:
    // The scripts below number their events from here on; the numbers before belong to the table.
    static uint32 constexpr EVENT_OWN = 100;

    virtual void HandleEvent(uint32 /*eventId*/) { }

    InstanceScript* _instance;
    EventMap _events;

private:
    Unit* PickOther(uint32 withoutSpell = 0)
    {
        Creature* self = me;
        return SelectTarget(SelectTargetMethod::Random, 0, [self, withoutSpell](Unit* target)
        {
            return target->IsPlayer() && target != self->GetVictim() && self->IsWithinDistInMap(target, 40.0f)
                && self->IsWithinLOSInMap(target) && (!withoutSpell || !HasAuraFor(target, withoutSpell));
        });
    }

    void CastFromTable(HallsSpell const& spell)
    {
        _events.Repeat(Milliseconds(spell.Min), Milliseconds(spell.Max));

        Unit* target = me->GetVictim();
        switch (spell.Target)
        {
            case Aim::Victim:
                break;
            case Aim::Self:
                target = me;
                break;
            case Aim::NotTheVictim:
                if (Unit* other = PickOther())
                    target = other;
                break;
            case Aim::Untouched:
                target = PickOther(spell.Spell);
                break;
            case Aim::Ahead:
                if (target && me->IsWithinDistInMap(target, 30.0f))
                    _aimed.Start(me, target, spell.Spell);
                return;
        }

        if (target)
            DoCast(target, spell.Spell);
    }

    AimedCast _aimed;
};

// 68313 - Roaming Fog: wanders through Durumu's hall. He speaks when the last of the three is gone.
struct npc_tot_halls_roaming_fog : public npc_tot_halls_trash
{
    npc_tot_halls_roaming_fog(Creature* creature) : npc_tot_halls_trash(creature) { }

    void Reset() override
    {
        npc_tot_halls_trash::Reset();
        me->SetWalk(true);
        _wait = urand(1000, 4000);
    }

    void JustEngagedWith(Unit* who) override
    {
        npc_tot_halls_trash::JustEngagedWith(who);
        me->SetWalk(false);
    }

    void MovementInform(uint32 type, uint32 /*id*/) override
    {
        if (type == POINT_MOTION_TYPE)
            _wait = urand(1000, 4000);
    }

    void JustDied(Unit* killer) override
    {
        npc_tot_halls_trash::JustDied(killer);
        std::list<Creature*> fogs;
        me->GetCreatureListWithEntryInGrid(fogs, NPC_ROAMING_FOG, 120.0f);
        for (Creature const* fog : fogs)
            if (fog != me && fog->IsAlive())
                return;

        if (_instance)
            SendAction(_instance->GetCreature(DATA_DURUMU), ACTION_START_INTRO);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!me->IsEngaged() && !me->IsInEvadeMode() && _wait)
        {
            _wait -= std::min(_wait, diff);
            if (!_wait)
            {
                // If it does not get there, it tries another way after a while.
                _wait = 30000;
                me->GetMotionMaster()->MovePoint(0, PointFrom(FogCenter, frand(5.0f, 38.0f),
                    frand(0.0f, 2.0f * float(M_PI))));
            }
        }

        npc_tot_halls_trash::UpdateAI(diff);
    }

private:
    uint32 _wait = 3000;
};

// 69702 - Dark Ritualist: six of them around the anima orb
struct npc_tot_halls_dark_ritualist : public npc_tot_halls_trash
{
    npc_tot_halls_dark_ritualist(Creature* creature) : npc_tot_halls_trash(creature)
    {
        // Each has a sixth of the circle for himself.
        float const angle = RitualCenter.GetAngle(me->GetHomePosition().GetPositionX(),
            me->GetHomePosition().GetPositionY());
        _look = RitualistLooks[std::min<uint32>(uint32(angle / (float(M_PI) / 3.0f)), 5)][urand(0, 3)];
    }

    enum Events
    {
        EVENT_RITUAL_LIGHTNING = EVENT_OWN
    };

    void Reset() override
    {
        npc_tot_halls_trash::Reset();
        DoCastSelf(_look, true);
    }

    void JustEngagedWith(Unit* who) override
    {
        npc_tot_halls_trash::JustEngagedWith(who);
        bool isFirst = true;
        for (Creature const* friendly : GetOthers())
            isFirst = isFirst && !friendly->IsInCombat();

        if (isFirst)
            DCPandaria::SayIfText(me, SAY_RITUALIST_ENGAGED);

        me->CallForHelp(30.0f);
        me->RemoveAurasDueToSpell(SPELL_INTERRUPT_SHIELD);
        _events.ScheduleEvent(EVENT_RITUAL_LIGHTNING, 2500ms, 12500ms);
    }

    void JustDied(Unit* killer) override
    {
        npc_tot_halls_trash::JustDied(killer);
        std::size_t const left = GetOthers().size();
        if (left == 3)
            DCPandaria::SayIfText(me, SAY_RITUALIST_HALF);
        else if (!left)
            DCPandaria::SayIfText(me, SAY_RITUALIST_LAST);
    }

    // One strikes everybody who is close, the other everybody who is far away.
    void HandleEvent(uint32 eventId) override
    {
        if (eventId != EVENT_RITUAL_LIGHTNING)
            return;

        DoCastSelf(roll_chance_i(50) ? SPELL_LONG_RANGE_LIGHTNING : SPELL_SHORT_RANGE_LIGHTNING);
        _events.Repeat(5500ms, 19500ms);
    }

private:
    std::list<Creature*> GetOthers() const
    {
        std::list<Creature*> others;
        me->GetCreatureListWithEntryInGrid(others, NPC_DARK_RITUALIST, 60.0f);
        others.remove_if([this](Creature const* other) { return other == me || !other->IsAlive(); });
        return others;
    }

    uint32 _look;
};

// 70202, 70205 - Manchu and Weisheng. Iron Qon watches them.
struct npc_tot_halls_qons_master : public npc_tot_halls_trash
{
    npc_tot_halls_qons_master(Creature* creature) : npc_tot_halls_trash(creature) { }

    void JustEngagedWith(Unit* who) override
    {
        npc_tot_halls_trash::JustEngagedWith(who);
        LetQonSpeak(me->GetEntry() == NPC_MANCHU ? SAY_QON_MANCHU : SAY_QON_WEISHENG);
        me->CallForHelp(35.0f);
    }

    void JustDied(Unit* killer) override
    {
        npc_tot_halls_trash::JustDied(killer);
        LetQonSpeak(me->GetEntry() == NPC_MANCHU ? SAY_QON_MANCHU_DIES : SAY_QON_WEISHENG_DIES);
    }

private:
    void LetQonSpeak(uint8 text)
    {
        Creature* qon = _instance ? _instance->GetCreature(DATA_IRON_QON) : nullptr;
        if (qon && qon->IsAlive() && !qon->IsEngaged())
            DCPandaria::SayIfText(qon, text);
    }
};

// 70240 - Shan'ze Celestial Shaper: draws power out of the floor until somebody comes
struct npc_tot_halls_celestial_shaper : public npc_tot_halls_trash
{
    npc_tot_halls_celestial_shaper(Creature* creature) : npc_tot_halls_trash(creature) { }

    void JustEngagedWith(Unit* who) override
    {
        me->InterruptNonMeleeSpells(true, SPELL_SIPHON_ESSENCE);
        npc_tot_halls_trash::JustEngagedWith(who);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!me->IsEngaged())
        {
            _siphonTimer += diff;
            if (_siphonTimer >= 3000)
            {
                _siphonTimer = 0;
                if (!me->IsInEvadeMode() && !me->HasUnitState(UNIT_STATE_CASTING))
                    if (Creature* spring = me->FindNearestCreature(NPC_CONSORTS_CONTROLLER, 30.0f))
                        DoCast(spring, SPELL_SIPHON_ESSENCE);
            }
        }

        npc_tot_halls_trash::UpdateAI(diff);
    }

private:
    uint32 _siphonTimer = 0;
};

// 137994, 137995 - Long-Range and Short-Range Ritual Lightning: beyond and within 30 yards
class spell_tot_halls_ritual_lightning : public SpellScript
{
    PrepareSpellScript(spell_tot_halls_ritual_lightning);

    void PickTargets(std::list<WorldObject*>& targets)
    {
        Unit* caster = GetCaster();
        bool const isFar = GetSpellInfo()->Id == SPELL_LONG_RANGE_LIGHTNING;
        targets.remove_if([caster, isFar](WorldObject const* target)
        {
            return !target->IsPlayer() || (caster->GetExactDist2d(target) > 30.0f) != isFar;
        });
    }

    void HandleDamage()
    {
        if (Unit* target = GetHitUnit())
            SetHitDamage(SpareBot(target, GetHitDamage(), 10));
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_tot_halls_ritual_lightning::PickTargets,
            EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
        OnHit += SpellHitFn(spell_tot_halls_ritual_lightning::HandleDamage);
    }
};

// 139815 - Triumphant Roar: only the quilen that fight
class spell_tot_halls_triumphant_roar : public SpellScript
{
    PrepareSpellScript(spell_tot_halls_triumphant_roar);

    void PickTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject const* target)
        {
            Creature const* creature = target->ToCreature();
            return !creature || !creature->IsAlive() || !creature->IsInCombat()
                || (creature->GetEntry() != NPC_UNTRAINED_QUILEN && creature->GetEntry() != NPC_UNTRAINED_QUILEN_2);
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_tot_halls_triumphant_roar::PickTargets,
            EFFECT_ALL, TARGET_UNIT_SRC_AREA_ENTRY);
    }
};

// 139774 - Cosmic Strike: the star appears above the shaper
class spell_tot_halls_cosmic_strike : public SpellScript
{
    PrepareSpellScript(spell_tot_halls_cosmic_strike);

    void Raise(SpellDestination& dest)
    {
        dest.RelocateOffset({ 0.0f, 0.0f, frand(7.0f, 9.0f), 0.0f });
    }

    void Register() override
    {
        OnDestinationTargetSelect += SpellDestinationTargetSelectFn(spell_tot_halls_cosmic_strike::Raise, EFFECT_1,
            TARGET_DEST_CASTER);
    }
};

// 139316 - Putrify: whoever strikes a putrid waste rots a little.
class spell_tot_halls_putrify : public AuraScript
{
    PrepareAuraScript(spell_tot_halls_putrify);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_PUTRIFY });
    }

    void HandleProc(ProcEventInfo& eventInfo)
    {
        PreventDefaultAction();
        Unit* waste = GetTarget();
        Unit* attacker = eventInfo.GetActor();
        if (!attacker || attacker == waste || !attacker->IsAlive())
            return;

        Aura* aura = attacker->GetAura(SPELL_PUTRIFY, waste->GetGUID());
        if (aura && aura->GetStackAmount() >= (IsBot(attacker) ? 2 : 10))
            aura->RefreshDuration();
        else
            waste->CastSpell(attacker, SPELL_PUTRIFY, true);
    }

    void Register() override
    {
        OnProc += AuraProcFn(spell_tot_halls_putrify::HandleProc);
    }
};

// 139315 - Rot
class spell_tot_halls_rot : public SpellScript
{
    PrepareSpellScript(spell_tot_halls_rot);

    void HandleDamage()
    {
        if (Unit* target = GetHitUnit())
            SetHitDamage(std::min<int32>(GetHitDamage(), int32(target->CountPctFromMaxHealth(IsBot(target) ? 5 : 15))));
    }

    void Register() override
    {
        OnHit += SpellHitFn(spell_tot_halls_rot::HandleDamage);
    }
};

// 139803 - Triumphant Rush
class spell_tot_halls_triumphant_rush : public SpellScript
{
    PrepareSpellScript(spell_tot_halls_triumphant_rush);

    void HandleDamage()
    {
        if (Unit* target = GetHitUnit())
            SetHitDamage(SpareBot(target, GetHitDamage(), 15));
    }

    void PreventKnock(SpellEffIndex effIndex)
    {
        Unit* target = GetHitUnit();
        if (target && IsBot(target))
            PreventHitDefaultEffect(effIndex);
    }

    void Register() override
    {
        OnHit += SpellHitFn(spell_tot_halls_triumphant_rush::HandleDamage);
        OnEffectHitTarget += SpellEffectFn(spell_tot_halls_triumphant_rush::PreventKnock, EFFECT_1,
            SPELL_EFFECT_KNOCK_BACK);
    }
};

// 136841, 137998, 139215, 139313, 139771, 139797 - what bots do not step out of
class spell_tot_halls_spare_bots : public SpellScript
{
    PrepareSpellScript(spell_tot_halls_spare_bots);

    void HandleDamage()
    {
        int32 healthPct = 15;
        switch (GetSpellInfo()->Id)
        {
            case SPELL_FRENZIED_CONSUMPTION_HIT:        // ten times in five seconds
                healthPct = 3;
                break;
            case SPELL_OOZE_EXPLOSION:
                healthPct = 5;
                break;
            case SPELL_SHADOW_NOVA:
                healthPct = 10;
                break;
            default:
                break;
        }

        if (Unit* target = GetHitUnit())
            SetHitDamage(SpareBot(target, GetHitDamage(), healthPct));
    }

    void Register() override
    {
        OnHit += SpellHitFn(spell_tot_halls_spare_bots::HandleDamage);
    }
};

// 122962, 139310, 139314 - Carnivorous Bite, Foul Venom, Infected Bite: every one of a pack leaves its own.
class spell_tot_halls_spare_bots_aura : public AuraScript
{
    PrepareAuraScript(spell_tot_halls_spare_bots_aura);

    void HandleAmount(AuraEffect const* /*aurEff*/, int32& amount, bool& /*canBeRecalculated*/)
    {
        if (Unit* target = GetUnitOwner())
            amount = SpareBot(target, amount, 2);
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_tot_halls_spare_bots_aura::HandleAmount, EFFECT_ALL,
            SPELL_AURA_PERIODIC_DAMAGE);
    }
};

void AddSC_throne_of_thunder_halls_dc()
{
    RegisterToTCreatureAI(npc_tot_halls_trash);
    RegisterToTCreatureAI(npc_tot_halls_roaming_fog);
    RegisterToTCreatureAI(npc_tot_halls_dark_ritualist);
    RegisterToTCreatureAI(npc_tot_halls_qons_master);
    RegisterToTCreatureAI(npc_tot_halls_celestial_shaper);
    RegisterSpellScript(spell_tot_halls_ritual_lightning);
    RegisterSpellScript(spell_tot_halls_triumphant_roar);
    RegisterSpellScript(spell_tot_halls_cosmic_strike);
    RegisterSpellScript(spell_tot_halls_putrify);
    RegisterSpellScript(spell_tot_halls_rot);
    RegisterSpellScript(spell_tot_halls_triumphant_rush);
    RegisterSpellScript(spell_tot_halls_spare_bots);
    RegisterSpellScript(spell_tot_halls_spare_bots_aura);
}
