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
 * Halls of Valor (map 1477): Fenryr, the great worg of the Fields of the Eternal Hunt.
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/HallsofValor/boss_fenryr.cpp).
 * LegionCore is GPL-2.0-or-later.
 *
 *   npc_fenryr_first_meeting           creature 95674
 *   boss_fenryr_dc                     creature 99868
 *   npc_hov_ebonclaw_worg              creature 99922
 *
 * What a player has to do: spread for the leaps, stand together in front of him for Claw Frenzy, run when he catches
 * the scent of one's blood. A bot does not run: the hunt hurts it a quarter as much.
 *
 * DC deltas vs LegionCore:
 *   * The first meeting is saved. If a group comes to the den without having met him, he shows himself there.
 *   * Ravenous Leap: the script jumps to every player in turn (Legion's chain of trigger spells does it over a spell
 *     effect that 3.3.5 does not know). Its bleeding lasts for ever in Legion, until the healer has filled the player
 *     up; here twelve seconds, four ticks a leap.
 *   * Scent of Blood: 3.3.5 has no aura that fixates and a channel would nail him to the spot. The script marks the
 *     player with the same aura, fixes the threat list on that player and takes both back after six seconds.
 *   * The stealth of the worgs (an aura 3.3.5 lacks) is their slow walk of the first five seconds only.
 */

#include "Containers.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellInfo.h"
#include "halls_of_valor_dc.h"

namespace HallsOfValor::Fenryr
{
enum Texts
{
    SAY_HOWL                        = 0,
    SAY_FLEE                        = 1,        // 95674
    SAY_SCENT                       = 1         // 99868
};

enum Spells
{
    SPELL_UNNERVING_HOWL            = 196543,
    SPELL_RAVENOUS_LEAP             = 197558,
    SPELL_RAVENOUS_LEAP_MARK        = 197556,
    SPELL_RAVENOUS_LEAP_LANDING     = 196496,
    SPELL_RAVENOUS_LEAP_BLEEDING    = 196497,
    SPELL_CLAW_FRENZY               = 196512,
    SPELL_SCENT_OF_BLOOD            = 196838,
    SPELL_SCENT_OF_BLOOD_RAGE       = 196801,   // every two seconds 196828: half as much damage again
    SPELL_SCENT_OF_BLOOD_STACK      = 196828,

    // The first meeting
    SPELL_LICKING_WOUNDS            = 200561,

    // The worgs
    SPELL_STRENGTH_OF_THE_PACK      = 199184,

    // The dead around him
    SPELL_FEIGN_DEATH               = 29266
};

enum Events
{
    EVENT_CHECK_PLACE               = 1,
    EVENT_UNNERVING_HOWL,
    EVENT_RAVENOUS_LEAP,
    EVENT_NEXT_LEAP,
    EVENT_CLAW_FRENZY,
    EVENT_SCENT_OF_BLOOD,
    EVENT_HUNT,
    EVENT_HUNT_OVER,
    EVENT_CALL_WORGS,
    EVENT_FLEE,
    EVENT_GONE
};

enum Points
{
    POINT_LEAP                      = 1,
    POINT_DEN                       = 2
};

uint8 const WoundedHealth = 60;                 // percent: he flees at it and fights on with it
float const LeashFirstMeeting = 50.0f;
float const LeashDen = 60.0f;
float const LeapRange = 80.0f;
float const LeapSpeed = 40.0f;
float const LeapHeight = 10.0f;
int32 const BleedingTime = 12 * IN_MILLISECONDS;
float const DenSight = 45.0f;
uint8 const WorgCount = 3;

Position const WayToTheDen = { 3100.44f, 3216.60f, 593.64f, 1.9f };

// The leaps of both Fenryrs: to every player in turn, each landing hurts and bleeds everybody around it.
class LeapRound
{
public:
    void Clear() { _targets.clear(); }

    void Start(Creature* fenryr)
    {
        _targets.clear();
        for (Player* player : LivingPlayers(fenryr->GetMap()))
            if (player->IsWithinDistInMap(fenryr, LeapRange))
                _targets.push_back(player->GetGUID());

        Acore::Containers::RandomShuffle(_targets);
    }

    // False when nobody is left to leap at.
    bool LeapToNext(Creature* fenryr)
    {
        while (!_targets.empty())
        {
            Player* player = ObjectAccessor::GetPlayer(*fenryr, _targets.back());
            _targets.pop_back();
            if (!player || !player->IsAlive() || !player->IsWithinDistInMap(fenryr, LeapRange))
                continue;

            fenryr->CastSpell(player, SPELL_RAVENOUS_LEAP_MARK, true);
            _marked = player->GetGUID();
            FaceNow(fenryr, player);
            fenryr->GetMotionMaster()->MoveJump(player->GetPosition(), LeapSpeed, LeapHeight, POINT_LEAP);
            return true;
        }

        return false;
    }

    void Land(Creature* fenryr)
    {
        if (Player* player = ObjectAccessor::GetPlayer(*fenryr, _marked))
            player->RemoveAurasDueToSpell(SPELL_RAVENOUS_LEAP_MARK);

        _marked.Clear();
        fenryr->CastSpell(fenryr, SPELL_RAVENOUS_LEAP_LANDING, true);
    }

    static void Bleed(Creature* fenryr, Unit* target)
    {
        fenryr->CastSpell(target, SPELL_RAVENOUS_LEAP_BLEEDING, true);
        if (Aura* bleeding = target->GetAura(SPELL_RAVENOUS_LEAP_BLEEDING, fenryr->GetGUID()))
        {
            bleeding->SetMaxDuration(BleedingTime);
            bleeding->SetDuration(BleedingTime);
        }
    }

    static void ClearPlayers(InstanceScript* instance)
    {
        if (!instance)
            return;

        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_RAVENOUS_LEAP_BLEEDING);
        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_RAVENOUS_LEAP_MARK);
    }

private:
    std::vector<ObjectGuid> _targets;
    ObjectGuid _marked;
};

// 95674 - Fenryr over his prey. At sixty percent he flees to his den and leaves a trail of blood.
struct npc_fenryr_first_meeting : public ScriptedAI
{
    npc_fenryr_first_meeting(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()) { }

    void InitializeAI() override
    {
        if (_instance && _instance->GetData(DATA_FENRYR_MET))
        {
            _flees = true;
            me->SetVisible(false);
            me->DespawnOrUnsummon(1s, Seconds(7 * DAY));
            return;
        }

        ScriptedAI::InitializeAI();
    }

    void Reset() override
    {
        if (_flees)
            return;

        _events.Reset();
        _leaps.Clear();
        LeapRound::ClearPlayers(_instance);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        DoZoneInCombat();
        _events.ScheduleEvent(EVENT_CHECK_PLACE, 2s);
        _events.ScheduleEvent(EVENT_UNNERVING_HOWL, 7s);
        _events.ScheduleEvent(EVENT_RAVENOUS_LEAP, 12s);
        _events.ScheduleEvent(EVENT_CLAW_FRENZY, 20s);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        if (!_flees)
            ScriptedAI::EnterEvadeMode(why);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damagetype*/,
        SpellSchoolMask /*damageSchoolMask*/) override
    {
        if (!_flees && me->IsInCombat() && me->HealthBelowPctDamaged(WoundedHealth, damage))
            Flee();

        if (_flees)
            damage = 0;
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == EFFECT_MOTION_TYPE && id == POINT_LEAP && !_flees)
        {
            _leaps.Land(me);
            _events.ScheduleEvent(EVENT_NEXT_LEAP, 500ms);
        }
        else if (type == POINT_MOTION_TYPE && id == POINT_DEN)
            Vanish();
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id == SPELL_RAVENOUS_LEAP_LANDING && target->IsPlayer())
            LeapRound::Bleed(me, target);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!_isPreyLaidOut)
        {
            _isPreyLaidOut = true;
            LayOutThePrey();
        }

        if (_flees)
        {
            _events.Update(diff);
            while (uint32 const eventId = _events.ExecuteEvent())
            {
                if (eventId == EVENT_FLEE)
                {
                    DoCastSelf(SPELL_LICKING_WOUNDS, true);
                    SayIfText(me, SAY_FLEE);
                    me->InterruptNonMeleeSpells(true);
                    me->GetMotionMaster()->MovePoint(POINT_DEN, WayToTheDen);
                }
                else if (eventId == EVENT_GONE)
                    Vanish();
            }
            return;
        }

        if (!UpdateVictim())
            return;

        _events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 const eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_CHECK_PLACE:
                    if (me->GetExactDist2d(me->GetHomePosition()) > LeashFirstMeeting)
                    {
                        EnterEvadeMode(EVADE_REASON_BOUNDARY);
                        return;
                    }
                    _events.Repeat(2s);
                    break;
                case EVENT_UNNERVING_HOWL:
                    SayIfText(me, SAY_HOWL);
                    DoCastSelf(SPELL_UNNERVING_HOWL);
                    _events.Repeat(32s);
                    break;
                case EVENT_RAVENOUS_LEAP:
                    _leaps.Start(me);
                    DoCastSelf(SPELL_RAVENOUS_LEAP);
                    _events.ScheduleEvent(EVENT_NEXT_LEAP, 3s);
                    _events.Repeat(34s);
                    break;
                case EVENT_NEXT_LEAP:
                    _leaps.LeapToNext(me);
                    break;
                case EVENT_CLAW_FRENZY:
                    DoCastSelf(SPELL_CLAW_FRENZY);
                    _events.Repeat(10s);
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
    // The hunters he has slain lie around him: they feign death and cannot be fought.
    void LayOutThePrey()
    {
        for (uint32 entry : { 96609, 96611, 96640, 96677, 96934, 99804, 103801 })
        {
            std::list<Creature*> prey;
            me->GetCreatureListWithEntryInGrid(prey, entry, 30.0f);
            for (Creature* hunter : prey)
            {
                if (!hunter->IsAlive() || hunter->IsInCombat())
                    continue;

                hunter->SetReactState(REACT_PASSIVE);
                hunter->SetImmuneToAll(true);
                hunter->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                hunter->GetMotionMaster()->MoveIdle();
                hunter->CastSpell(hunter, SPELL_FEIGN_DEATH, true);
            }
        }
    }

    void Flee()
    {
        _flees = true;
        _events.Reset();
        _leaps.Clear();
        LeapRound::ClearPlayers(_instance);
        YieldFight(me);
        if (_instance)
            _instance->SetData(DATA_FENRYR_MET, 1);
        _events.ScheduleEvent(EVENT_FLEE, 500ms);
        _events.ScheduleEvent(EVENT_GONE, 15s);
    }

    void Vanish()
    {
        _events.Reset();
        me->DespawnOrUnsummon(1ms, Seconds(7 * DAY));
    }

    InstanceScript* _instance;
    EventMap _events;
    LeapRound _leaps;
    bool _flees = false;
    bool _isPreyLaidOut = false;
};

// 99868 - Fenryr in his den, still wounded.
struct boss_fenryr_dc : public BossAI
{
    boss_fenryr_dc(Creature* creature) : BossAI(creature, DATA_FENRYR) { }

    void InitializeAI() override
    {
        _isHidden = !instance->GetData(DATA_FENRYR_MET);
        if (_isHidden)
        {
            me->SetVisible(false);
            me->SetImmuneToAll(true);
            me->SetReactState(REACT_PASSIVE);
        }

        BossAI::InitializeAI();
        if (_isHidden)
            me->SetReactState(REACT_PASSIVE);
    }

    void Reset() override
    {
        _Reset();
        _leaps.Clear();
        EndHunt();
        LeapRound::ClearPlayers(instance);
        SetWounded();
    }

    void JustReachedHome() override
    {
        BossAI::JustReachedHome();
        SetWounded();
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_FENRYR_MET || !_isHidden)
            return;

        _isHidden = false;
        me->SetVisible(true);
        me->SetImmuneToAll(false);
        me->SetReactState(REACT_AGGRESSIVE);
    }

    void JustEngagedWith(Unit* who) override
    {
        _JustEngagedWith(who);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        events.ScheduleEvent(EVENT_CHECK_PLACE, 2s);
        events.ScheduleEvent(EVENT_UNNERVING_HOWL, 3s);
        events.ScheduleEvent(EVENT_SCENT_OF_BLOOD, 9s);
        events.ScheduleEvent(EVENT_RAVENOUS_LEAP, 28s);
        events.ScheduleEvent(EVENT_CLAW_FRENZY, 40s);
        if (IsHeroic())
            events.ScheduleEvent(EVENT_CALL_WORGS, 4s);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        if (_isHidden)
            return;

        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        BossAI::EnterEvadeMode(why);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        EndHunt();
        LeapRound::ClearPlayers(instance);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    }

    void DamageDealt(Unit* victim, uint32& damage, DamageEffectType /*damageType*/,
        SpellSchoolMask /*damageSchoolMask*/) override
    {
        if (!_prey.IsEmpty() && victim->GetGUID() == _prey && IsBot(victim))
            damage /= 4;
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != EFFECT_MOTION_TYPE || id != POINT_LEAP)
            return;

        _leaps.Land(me);
        events.ScheduleEvent(EVENT_NEXT_LEAP, 500ms);
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id == SPELL_RAVENOUS_LEAP_LANDING && target->IsPlayer())
            LeapRound::Bleed(me, target);
    }

    void UpdateAI(uint32 diff) override
    {
        if (_isHidden)
        {
            WaitForPlayers(diff);
            return;
        }

        BossAI::UpdateAI(diff);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_CHECK_PLACE:
                if (me->GetExactDist2d(me->GetHomePosition()) > LeashDen)
                {
                    EnterEvadeMode(EVADE_REASON_BOUNDARY);
                    return;
                }
                events.Repeat(2s);
                break;
            case EVENT_UNNERVING_HOWL:
                SayIfText(me, SAY_HOWL);
                DoCastSelf(SPELL_UNNERVING_HOWL);
                events.Repeat(36s);
                break;
            case EVENT_RAVENOUS_LEAP:
                _leaps.Start(me);
                DoCastSelf(SPELL_RAVENOUS_LEAP);
                events.ScheduleEvent(EVENT_NEXT_LEAP, 3s);
                events.Repeat(36s);
                break;
            case EVENT_NEXT_LEAP:
                _leaps.LeapToNext(me);
                break;
            case EVENT_CLAW_FRENZY:
                DoCastSelf(SPELL_CLAW_FRENZY);
                events.Repeat(10s, 20s);
                break;
            case EVENT_SCENT_OF_BLOOD:
                // Not the one he bites already, if there is another
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 1, LeashDen, true, false))
                {
                    _prey = target->GetGUID();
                    SayIfText(me, SAY_SCENT, target);
                    events.ScheduleEvent(EVENT_HUNT, 3s);
                }
                events.Repeat(38s);
                break;
            case EVENT_HUNT:
                if (Player* prey = ObjectAccessor::GetPlayer(*me, _prey))
                    if (prey->IsAlive() && me->IsValidAttackTarget(prey))
                    {
                        me->AddAura(SPELL_SCENT_OF_BLOOD, prey);
                        me->GetThreatMgr().FixateTarget(prey);
                        DoCastSelf(SPELL_SCENT_OF_BLOOD_RAGE, true);
                        events.ScheduleEvent(EVENT_HUNT_OVER, 6s);
                        break;
                    }
                _prey.Clear();
                break;
            case EVENT_HUNT_OVER:
                EndHunt();
                break;
            case EVENT_CALL_WORGS:
                for (uint8 i = 0; i < WorgCount; ++i)
                    me->SummonCreature(NPC_EBONCLAW_WORG, me->GetFirstCollisionPosition(35.0f, frand(0.0f, 6.28f)),
                        TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10 * IN_MILLISECONDS);
                events.Repeat(36s);
                break;
            default:
                break;
        }
    }

private:
    void SetWounded()
    {
        if (!me->IsAlive())
            return;

        me->SetRegeneratingHealth(false);
        me->SetHealth(me->CountPctFromMaxHealth(WoundedHealth));
        me->LowerPlayerDamageReq(me->GetMaxHealth() - me->GetHealth());
    }

    void EndHunt()
    {
        if (Player* prey = ObjectAccessor::GetPlayer(*me, _prey))
            prey->RemoveAurasDueToSpell(SPELL_SCENT_OF_BLOOD);

        _prey.Clear();
        me->GetThreatMgr().ClearFixate();
        me->RemoveAurasDueToSpell(SPELL_SCENT_OF_BLOOD_RAGE);
        me->RemoveAurasDueToSpell(SPELL_SCENT_OF_BLOOD_STACK);
    }

    // Somebody has come to the den past the first meeting: he need not be looked for any more.
    void WaitForPlayers(uint32 diff)
    {
        _lookTimer += diff;
        if (_lookTimer < 2 * IN_MILLISECONDS)
            return;

        _lookTimer = 0;
        for (Player* player : LivingPlayers(me->GetMap()))
            if (!player->IsInCombat() && player->IsWithinDistInMap(me, DenSight))
            {
                if (Creature* first = me->FindNearestCreature(NPC_FENRYR_FIRST_MEETING, 400.0f))
                    if (!first->IsInCombat())
                        first->DespawnOrUnsummon(1ms, Seconds(7 * DAY));
                instance->SetData(DATA_FENRYR_MET, 1);
                return;
            }
    }

    LeapRound _leaps;
    ObjectGuid _prey;
    uint32 _lookTimer = 0;
    bool _isHidden = false;
};

// 99922 - Ebonclaw Worg (heroic): creeps up, and every packmate beside it makes it stronger.
struct npc_hov_ebonclaw_worg : public ScriptedAI
{
    npc_hov_ebonclaw_worg(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        me->SetSpeed(MOVE_RUN, 0.4f);
        DoZoneInCombat(me, 100.0f);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _timer += diff;
        if (_timer >= IN_MILLISECONDS)
        {
            _timer = 0;
            if (_creepSeconds && !--_creepSeconds)
                me->SetSpeed(MOVE_RUN, 1.14f);

            std::list<Creature*> pack;
            me->GetCreatureListWithEntryInGrid(pack, me->GetEntry(), 10.0f);
            for (Creature* worg : pack)
                if (worg != me && worg->IsAlive())
                    DoCastSelf(SPELL_STRENGTH_OF_THE_PACK, true);
        }

        DoMeleeAttackIfReady();
    }

private:
    uint32 _timer = 0;
    uint8 _creepSeconds = 5;
};
}

void AddSC_boss_fenryr_dc()
{
    using namespace HallsOfValor;
    using namespace HallsOfValor::Fenryr;

    RegisterHOVCreatureAI(npc_fenryr_first_meeting);
    RegisterHOVCreatureAI(boss_fenryr_dc);
    RegisterHOVCreatureAI(npc_hov_ebonclaw_worg);
}
