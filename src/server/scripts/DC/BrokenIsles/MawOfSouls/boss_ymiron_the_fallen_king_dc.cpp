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
 * Maw of Souls (map 1492): Ymiron, the Fallen King.
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/MawofSouls/boss_ymiron_the_fallen_king.cpp).
 * LegionCore is GPL-2.0-or-later.
 *
 *   boss_ymiron_the_fallen_king_dc     creature 96756
 *   npc_mos_essence_of_bane            creature 6800001
 *   npc_mos_risen_warrior              creature 98246
 *
 * What a player has to do: step out of the Screams (12 yards), stand with a wall behind the back for the Winds, touch
 * the essences of Bane one after the other, on heroic all of them before they rise. A bot has to do nothing: the
 * essences lie away from the boss, and what rises from them it kills.
 *
 * DC deltas vs LegionCore:
 *   * The king's entry is shorter (15 seconds instead of 40), and he fights at once when he is attacked in it.
 *   * The essences are helpers of DC's own instead of area triggers. They do not swirl; they lie where they appear.
 *   * Risen Warriors rise where their essence lay instead of flying to a player.
 *   * Dark Slash comes every 16 seconds; Legion has it hang on a power bar that fills in that time.
 */

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellInfo.h"
#include "maw_of_souls_dc.h"

namespace MawOfSouls::Ymiron
{
enum Texts
{
    SAY_DRAIN                       = 0,
    SAY_DRAINED                     = 1,
    SAY_AGGRO                       = 2,
    SAY_SCREAMS                     = 3,
    SAY_WINDS                       = 4,
    SAY_BANE                        = 5,
    SAY_ARISE                       = 6,
    SAY_DEATH                       = 7
};

enum Spells
{
    SPELL_SOUL_SIPHON               = 194665,   // only the look; the script kills the slaves
    SPELL_DARK_SLASH                = 193211,
    SPELL_SCREAMS_OF_THE_DEAD       = 193364,
    SPELL_WINDS_OF_NORTHREND        = 193977,
    SPELL_BANE                      = 193460,
    SPELL_BANE_LOOK                 = 193465,
    SPELL_BANE_TOUCH                = 193513,
    SPELL_BANE_NOVA                 = 200194,
    SPELL_ARISE_FALLEN              = 193566,
    SPELL_ARISE_FALLEN_IMPACT       = 193594,

    // Risen Warrior
    SPELL_VIGOR                     = 203816
};

enum Events
{
    EVENT_CHECK_PLACE               = 1,
    EVENT_DARK_SLASH,
    EVENT_SCREAMS,
    EVENT_WINDS,
    EVENT_BANE,
    EVENT_FIRST_ESSENCES,
    EVENT_ESSENCE,
    EVENT_ARISE,

    // Before the fight
    EVENT_LEAP_DOWN,
    EVENT_DRAIN,
    EVENT_SLAVES_DIE,
    EVENT_INTRO_OVER
};

Position const RoomCenter       = { 7384.99f, 7299.08f, 43.78f };
Position const LeapPos          = { 7406.41f, 7280.58f, 44.26f, 2.30f };
Position const FightPos         = { 7396.58f, 7276.02f, 43.79f, 2.30f };
float const Leash               = 45.0f;
float const Sight               = 60.0f;
float const EssenceRoom         = 38.0f;        // from the middle of the hall: they do not lie in its walls
uint8 const FirstEssences       = 4;
uint8 const LaterEssences       = 6;
uint8 const MaxRisen            = 5;

// 96756 - Ymiron. He sits on his throne until the group comes, drains his slaves and waits on the floor.
struct boss_ymiron_the_fallen_king_dc : public BossAI
{
    boss_ymiron_the_fallen_king_dc(Creature* creature) : BossAI(creature, DATA_YMIRON) { }

    void InitializeAI() override
    {
        BossAI::InitializeAI();
        me->SetReactState(REACT_PASSIVE);
    }

    void Reset() override
    {
        _Reset();
        _essencesToCome = 0;
        if (_isIntroOver)
            me->SetReactState(REACT_AGGRESSIVE);
    }

    void JustEngagedWith(Unit* who) override
    {
        EndIntro();
        SayIfText(me, SAY_AGGRO);
        _JustEngagedWith(who);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        events.ScheduleEvent(EVENT_CHECK_PLACE, 2s);
        events.ScheduleEvent(EVENT_DARK_SLASH, 4s);
        events.ScheduleEvent(EVENT_SCREAMS, 6s);
        events.ScheduleEvent(EVENT_WINDS, 16s);
        events.ScheduleEvent(EVENT_BANE, 22s);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        BossAI::EnterEvadeMode(why);
    }

    void JustDied(Unit* /*killer*/) override
    {
        SayIfText(me, SAY_DEATH);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        _JustDied();
    }

    // The essences fight nobody.
    void JustSummoned(Creature* summon) override
    {
        if (summon->GetEntry() == NPC_ESSENCE_OF_BANE)
            summons.Summon(summon);
        else
            BossAI::JustSummoned(summon);
    }

    void OnSpellCast(SpellInfo const* spellInfo) override
    {
        BossAI::OnSpellCast(spellInfo);
        if (spellInfo->Id == SPELL_ARISE_FALLEN)
            RaiseTheFallen();
    }

    void UpdateAI(uint32 diff) override
    {
        if (!_isIntroOver)
            PlayIntro(diff);

        BossAI::UpdateAI(diff);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_CHECK_PLACE:
                if (me->GetExactDist2d(&RoomCenter) > Leash)
                {
                    EnterEvadeMode(EVADE_REASON_BOUNDARY);
                    return;
                }
                events.Repeat(2s);
                break;
            case EVENT_DARK_SLASH:
                DoCastVictim(SPELL_DARK_SLASH);
                events.Repeat(16s);
                break;
            case EVENT_SCREAMS:
                SayIfText(me, SAY_SCREAMS);
                DoCastSelf(SPELL_SCREAMS_OF_THE_DEAD);
                events.Repeat(23s);
                break;
            case EVENT_WINDS:
                SayIfText(me, SAY_WINDS);
                DoCastSelf(SPELL_WINDS_OF_NORTHREND);
                events.Repeat(24s);
                break;
            case EVENT_BANE:
                SayIfText(me, SAY_BANE);
                DoCastSelf(SPELL_BANE);
                events.ScheduleEvent(EVENT_FIRST_ESSENCES, 3s);
                if (IsHeroic())
                    events.ScheduleEvent(EVENT_ARISE, 19s);
                events.Repeat(50s);
                break;
            case EVENT_FIRST_ESSENCES:
                for (uint8 i = 0; i < FirstEssences; ++i)
                    SummonEssence();
                _essencesToCome = LaterEssences;
                events.ScheduleEvent(EVENT_ESSENCE, 2s);
                break;
            case EVENT_ESSENCE:
                SummonEssence();
                if (--_essencesToCome)
                    events.Repeat(2s);
                break;
            case EVENT_ARISE:
                for (ObjectGuid const& guid : summons)
                    if (Creature* summon = ObjectAccessor::GetCreature(*me, guid))
                        if (summon->GetEntry() == NPC_RISEN_WARRIOR && summon->IsAlive())
                            summon->AI()->DoAction(ACTION_CRUMBLE);
                SayIfText(me, SAY_ARISE);
                DoCastSelf(SPELL_ARISE_FALLEN);
                break;
            default:
                break;
        }
    }

private:
    void PlayIntro(uint32 diff)
    {
        if (!_isIntroRunning)
        {
            _lookTimer += diff;
            if (_lookTimer < IN_MILLISECONDS)
                return;

            _lookTimer = 0;
            for (Player* player : LivingPlayers(me->GetMap()))
                if (player->IsWithinDistInMap(me, Sight))
                {
                    _isIntroRunning = true;
                    _introEvents.ScheduleEvent(EVENT_LEAP_DOWN, 1s);
                    return;
                }
            return;
        }

        _introEvents.Update(diff);
        while (uint32 const eventId = _introEvents.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_LEAP_DOWN:
                    me->GetMotionMaster()->MoveJump(LeapPos, 10.0f, 5.0f);
                    _introEvents.ScheduleEvent(EVENT_DRAIN, 4s);
                    break;
                case EVENT_DRAIN:
                    SayIfText(me, SAY_DRAIN);
                    DoCastSelf(SPELL_SOUL_SIPHON, true);
                    _introEvents.ScheduleEvent(EVENT_SLAVES_DIE, 5s);
                    break;
                case EVENT_SLAVES_DIE:
                    me->InterruptNonMeleeSpells(true);
                    KillTheSlaves();
                    SayIfText(me, SAY_DRAINED);
                    me->SetWalk(true);
                    me->GetMotionMaster()->MovePoint(0, FightPos);
                    _introEvents.ScheduleEvent(EVENT_INTRO_OVER, 5s);
                    break;
                case EVENT_INTRO_OVER:
                    EndIntro();
                    break;
                default:
                    break;
            }
        }
    }

    void EndIntro()
    {
        if (_isIntroOver)
            return;

        _isIntroOver = true;
        _introEvents.Reset();
        me->InterruptNonMeleeSpells(true);
        KillTheSlaves();
        me->SetWalk(false);
        me->SetHomePosition(FightPos);
        me->SetReactState(REACT_AGGRESSIVE);
    }

    void KillTheSlaves()
    {
        std::list<Creature*> slaves;
        me->GetCreatureListWithEntryInGrid(slaves, NPC_RUNECARVER_INTRO, Sight);
        for (Creature* slave : slaves)
            if (slave->IsAlive())
                slave->KillSelf();
    }

    // Twenty to forty yards away from him, but inside the hall.
    void SummonEssence()
    {
        for (uint8 attempt = 0; attempt < 8; ++attempt)
        {
            Position const place = me->GetFirstCollisionPosition(frand(20.0f, 40.0f), frand(0.0f, float(2 * M_PI)));
            if (place.GetExactDist2d(&RoomCenter) > EssenceRoom || me->GetExactDist2d(&place) < 10.0f)
                continue;

            me->SummonCreature(NPC_ESSENCE_OF_BANE, place, TEMPSUMMON_TIMED_DESPAWN, 21 * IN_MILLISECONDS);
            return;
        }
    }

    void RaiseTheFallen()
    {
        std::vector<Creature*> essences;
        for (ObjectGuid const& guid : summons)
            if (Creature* summon = ObjectAccessor::GetCreature(*me, guid))
                if (summon->GetEntry() == NPC_ESSENCE_OF_BANE && essences.size() < MaxRisen)
                    essences.push_back(summon);

        for (Creature* essence : essences)
        {
            Position const place = essence->GetPosition();
            essence->DespawnOrUnsummon(1ms);
            me->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), SPELL_ARISE_FALLEN_IMPACT,
                true);
            me->SummonCreature(NPC_RISEN_WARRIOR, place, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5 * IN_MILLISECONDS);
        }
    }

    EventMap _introEvents;
    uint32 _lookTimer = 0;
    uint8 _essencesToCome = 0;
    bool _isIntroRunning = false;
    bool _isIntroOver = false;
};

// 6800001 - an essence of Bane: who touches it is hurt and thrown up, and everybody feels it a little.
struct npc_mos_essence_of_bane : public ScriptedAI
{
    npc_mos_essence_of_bane(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void IsSummonedBy(WorldObject* summoner) override
    {
        if (summoner)
            _owner = summoner->GetGUID();

        DoCastSelf(SPELL_BANE_LOOK, true);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        _timer += diff;
        if (_timer < TouchInterval || _isGone)
            return;

        _timer = 0;
        for (Player* player : LivingPlayers(me->GetMap()))
        {
            if (player->GetExactDist2d(me) > TouchRadius
                || std::fabs(player->GetPositionZ() - me->GetPositionZ()) > 5.0f)
                continue;

            _isGone = true;
            HurtBySpell(player, SPELL_BANE_TOUCH, _owner);
            if (Creature* owner = ObjectAccessor::GetCreature(*me, _owner))
                owner->CastSpell(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ(), SPELL_BANE_NOVA, true);
            me->DespawnOrUnsummon(1ms);
            return;
        }
    }

private:
    static constexpr float TouchRadius = 2.0f;
    static constexpr uint32 TouchInterval = 200;

    ObjectGuid _owner;
    uint32 _timer = 0;
    bool _isGone = false;
};

// 98246 - Risen Warrior (heroic): stands up in three seconds and grows stronger as long as it stands.
struct npc_mos_risen_warrior : public ScriptedAI
{
    npc_mos_risen_warrior(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_CRUMBLE)
            me->KillSelf();
    }

    void UpdateAI(uint32 diff) override
    {
        _timer += diff;
        if (!_hasRisen)
        {
            if (_timer < 3 * IN_MILLISECONDS)
                return;

            _timer = 0;
            _hasRisen = true;
            me->SetReactState(REACT_AGGRESSIVE);
            DoZoneInCombat(me, 100.0f);
            return;
        }

        if (!UpdateVictim())
            return;

        if (_timer >= 6 * IN_MILLISECONDS)
        {
            _timer = 0;
            DoCastSelf(SPELL_VIGOR, true);
        }

        DoMeleeAttackIfReady();
    }

private:
    uint32 _timer = 0;
    bool _hasRisen = false;
};
}

void AddSC_boss_ymiron_the_fallen_king_dc()
{
    using namespace MawOfSouls;
    using namespace MawOfSouls::Ymiron;

    RegisterMOSCreatureAI(boss_ymiron_the_fallen_king_dc);
    RegisterMOSCreatureAI(npc_mos_essence_of_bane);
    RegisterMOSCreatureAI(npc_mos_risen_warrior);
}
