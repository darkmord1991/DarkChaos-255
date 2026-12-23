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
 * Scarlet Halls (map 1001): Flameweaver Koegler in the library.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/EasternKingdoms/ScarletHalls/boss_flameweaver_koegler.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   boss_flameweaver_koegler           creature 59150
 *   spell_sch_book_burner              113364
 *   spell_sch_greater_dragons_breath   113653
 *
 * The fight: Pyroblast on the tank, Fireball Volley on everybody, and Quickened Mind for three casts at once. Book
 * Burner throws a cone of fire at a book case, which burns for half a minute after it. After 30 seconds he teleports
 * to the middle of the room and turns once around himself with Greater Dragon's Breath: walk ahead of him.
 *
 * DC deltas vs LoA:
 *   * He turns by himself. LoA let him follow creature 59198, which walked around him; it is not in this port.
 *   * The breath hits a player once per turn, not with every half second in the fire: playerbots do not walk ahead of
 *     it, and three hits kill.
 *   * Quickened Mind counts its three casts in the script; it can be dispelled.
 *   * The burning book cases go out when he gives up.
 */

#include "Containers.h"
#include "MotionMaster.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "../pandaria_script_helpers.h"
#include "scarlet_halls_dc.h"
#include <list>

namespace ScarletHalls::Koegler
{
enum Texts
{
    SAY_INTRO                       = 0,
    SAY_AGGRO                       = 1,
    SAY_DRAGONS_BREATH              = 2,
    EMOTE_BOOK_BURNER               = 3,
    EMOTE_DRAGONS_BREATH            = 4,
    SAY_DEATH                       = 5
};

enum Spells
{
    SPELL_COSMETIC_FLAME            = 126642,
    SPELL_PYROBLAST                 = 113690,
    SPELL_FIREBALL_VOLLEY           = 113691,
    SPELL_QUICKENED_MIND            = 113682,
    SPELL_BOOK_BURNER               = 113364,
    SPELL_BOOK_BURNER_MARK          = 113366,
    SPELL_BURNING_BOOKS             = 113616,
    SPELL_TELEPORT                  = 113626,
    SPELL_GREATER_DRAGONS_BREATH    = 113641
};

float const IntroRange = 40.0f;
float const FightRange = 40.0f;                 // from his place; the door is 35 yards away
float const CaseRange = 60.0f;
uint8 const QuickCasts = 3;
Milliseconds const BreathTime = 10s;
Milliseconds const TurnTime = 250ms;

// 59150 - Flameweaver Koegler
struct boss_flameweaver_koegler : public BossAI
{
    enum Events
    {
        EVENT_PYROBLAST             = 1,
        EVENT_FIREBALL_VOLLEY,
        EVENT_QUICKENED_MIND,
        EVENT_BOOK_BURNER,
        EVENT_TELEPORT,

        EVENT_BREATH,
        EVENT_TURN,
        EVENT_BREATH_END,

        EVENT_FLAME
    };

    boss_flameweaver_koegler(Creature* creature) : BossAI(creature, DATA_KOEGLER) { }

    void Reset() override
    {
        _Reset();
        _quickCasts = 0;
        _breathing = false;
        _step = 0.0f;
        me->SetReactState(REACT_AGGRESSIVE);
        _idle.Reset();
        _idle.ScheduleEvent(EVENT_FLAME, 1s, 2s);

        for (Creature* bookCase : BookCases())
            bookCase->RemoveAurasDueToSpell(SPELL_BURNING_BOOKS);
    }

    void MoveInLineOfSight(Unit* who) override
    {
        if (!_introDone && who->IsPlayer() && me->IsWithinDistInMap(who, IntroRange))
        {
            _introDone = true;
            Talk(SAY_INTRO);
        }

        BossAI::MoveInLineOfSight(who);
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        Talk(SAY_AGGRO);
        _idle.Reset();
        me->InterruptNonMeleeSpells(true);
        ScheduleFight();
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        Talk(SAY_DEATH);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
        {
            _idle.Update(diff);
            if (_idle.ExecuteEvent() == EVENT_FLAME)
            {
                DoCastSelf(SPELL_COSMETIC_FLAME);
                _idle.Repeat(5s);
            }
            return;
        }

        if (me->GetExactDist2d(me->GetHomePosition().GetPositionX(), me->GetHomePosition().GetPositionY()) > FightRange)
        {
            EnterEvadeMode(EVADE_REASON_BOUNDARY);
            return;
        }

        events.Update(diff);

        // The turn goes on while he channels
        if (!_breathing && me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_PYROBLAST:
                    CastQuick(me->GetVictim(), SPELL_PYROBLAST);
                    events.Repeat(4s, 8s);
                    break;
                case EVENT_FIREBALL_VOLLEY:
                    CastQuick(me, SPELL_FIREBALL_VOLLEY);
                    events.Repeat(13500ms);
                    break;
                case EVENT_QUICKENED_MIND:
                    _quickCasts = QuickCasts;
                    DoCastSelf(SPELL_QUICKENED_MIND);
                    break;
                case EVENT_BOOK_BURNER:
                    BurnBooks();
                    events.Repeat(15s);
                    break;
                case EVENT_TELEPORT:
                    Talk(SAY_DRAGONS_BREATH);
                    Talk(EMOTE_DRAGONS_BREATH);
                    events.Reset();
                    _breathing = true;
                    me->SetReactState(REACT_PASSIVE);
                    me->AttackStop();
                    me->GetMotionMaster()->Clear();
                    me->GetMotionMaster()->MoveIdle();
                    DoCastSelf(SPELL_TELEPORT, true);
                    events.ScheduleEvent(EVENT_BREATH, 1500ms);
                    return;
                case EVENT_BREATH:
                    DoCastSelf(SPELL_GREATER_DRAGONS_BREATH);       // two seconds of cast, then ten of channel
                    _step = (roll_chance_i(50) ? 2.0f : -2.0f) * float(M_PI) * float(TurnTime.count())
                        / float(BreathTime.count());
                    events.ScheduleEvent(EVENT_TURN, 2s);
                    events.ScheduleEvent(EVENT_BREATH_END, 2s + BreathTime);
                    break;
                case EVENT_TURN:
                    DCPandariaSCH::FaceNow(me, me->GetOrientation() + _step);
                    events.Repeat(TurnTime);
                    break;
                case EVENT_BREATH_END:
                    events.Reset();
                    _breathing = false;
                    me->InterruptNonMeleeSpells(true);
                    me->SetReactState(REACT_AGGRESSIVE);
                    ScheduleFight();
                    return;
                default:
                    break;
            }

            if (!_breathing && me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        if (!_breathing)
            DoMeleeAttackIfReady();
    }

private:
    void ScheduleFight()
    {
        events.ScheduleEvent(EVENT_PYROBLAST, 4s, 8s);
        events.ScheduleEvent(EVENT_BOOK_BURNER, 7s);
        events.ScheduleEvent(EVENT_QUICKENED_MIND, 10s);
        events.ScheduleEvent(EVENT_FIREBALL_VOLLEY, 13500ms);
        events.ScheduleEvent(EVENT_TELEPORT, 30s);
    }

    void CastQuick(Unit* target, uint32 spellId)
    {
        if (!target)
            return;

        bool const quick = _quickCasts && me->HasAura(SPELL_QUICKENED_MIND);
        me->CastSpell(target, spellId, quick);
        if (!quick)
            return;

        if (!--_quickCasts)
            me->RemoveAurasDueToSpell(SPELL_QUICKENED_MIND);
    }

    std::list<Creature*> BookCases()
    {
        std::list<Creature*> bookCases;
        me->GetCreatureListWithEntryInGrid(bookCases, NPC_BOOK_CASE, CaseRange);
        return bookCases;
    }

    void BurnBooks()
    {
        std::list<Creature*> bookCases = BookCases();
        bookCases.remove_if([](Creature* bookCase) { return bookCase->HasAura(SPELL_BURNING_BOOKS); });
        if (bookCases.empty())
            return;

        Creature* bookCase = Acore::Containers::SelectRandomContainerElement(bookCases);
        Talk(EMOTE_BOOK_BURNER);
        DoCastSelf(SPELL_BOOK_BURNER_MARK, true);
        DCPandariaSCH::FaceNow(me, bookCase);
        DoCast(bookCase, SPELL_BOOK_BURNER);
    }

    EventMap _idle;
    float _step = 0.0f;
    uint8 _quickCasts = 0;
    bool _breathing = false;
    bool _introDone = false;
};

// 113364 - Book Burner: the cone does the damage, the book case it is thrown at catches fire
class spell_sch_book_burner : public SpellScript
{
    PrepareSpellScript(spell_sch_book_burner);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_BURNING_BOOKS });
    }

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        if (Creature* bookCase = GetHitCreature())
            if (bookCase->GetEntry() == NPC_BOOK_CASE)
                bookCase->CastSpell(bookCase, SPELL_BURNING_BOOKS, true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_sch_book_burner::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 113653 - Greater Dragon's Breath: who still burns from it is not hit again
class spell_sch_greater_dragons_breath : public SpellScript
{
    PrepareSpellScript(spell_sch_greater_dragons_breath);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        uint32 const spellId = GetSpellInfo()->Id;
        targets.remove_if([spellId](WorldObject* target)
        {
            return !target->IsUnit() || target->ToUnit()->HasAura(spellId);
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_sch_greater_dragons_breath::FilterTargets,
            EFFECT_ALL, TARGET_UNIT_CONE_ENEMY_24);
    }
};
}

void AddSC_boss_flameweaver_koegler_dc()
{
    using namespace ScarletHalls;
    using namespace ScarletHalls::Koegler;

    RegisterSCHCreatureAI(boss_flameweaver_koegler);
    RegisterSpellScript(spell_sch_book_burner);
    RegisterSpellScript(spell_sch_greater_dragons_breath);
}
