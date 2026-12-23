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
 * Heart of Fear (map 1009): Grand Empress Shek'zeer.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/HeartOfFear/boss_shekzeer.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   boss_grand_empress_shekzeer        creature 62837
 *   npc_shekzeer_dissonance_field      creature 62847
 *   npc_shekzeer_windblade             creature 64453
 *   npc_shekzeer_reaver                creature 63591
 *   npc_shekzeer_sticky_resin          creature 63730
 *   npc_shekzeer_bubbling_resin        creature 64383
 *   npc_shekzeer_heart_of_fear         creature 63445
 *   npc_shekzeer_sha_of_fear           creature 63942
 *   spell_shekzeer_amassing_darkness   spell 124842
 *   spell_shekzeer_calamity            spell 124845
 *   spell_shekzeer_cry_of_terror       spell 123788
 *   spell_shekzeer_eyes                spell 123707
 *   spell_shekzeer_field_knock         spell 123596
 *   spell_shekzeer_visions_mark        spell 124862
 *   spell_shekzeer_visions             spell 124863
 *
 * The fight: her room has to be cleared first, she waits in her chrysalis meanwhile. Phase one lasts until her 150
 * energy is gone: Eyes of the Empress on her tank (five make the tank her servant), Dread Screech, two Dissonance
 * Fields that lose health and burst when it is gone, and Cry of Terror on a player, which hurts everybody unless the
 * player stands in a field. Phase two: she goes back into the chrysalis and eight royal guards come; Sticky Resin of
 * the windblades can be brought together to a trap for them. When they are dead, or after 2:45, phase one starts again.
 * From 30 % on the Sha of Fear takes hold of her: Calamity, Consuming Terror, Visions of Demise, Amassing Darkness.
 *
 * DC deltas vs LoA:
 *   * Her energy is counted here, one a second, so that phase one lasts two and a half minutes.
 *   * Servant of the Empress ends at half health and after 30 seconds at the latest (12 for a bot or if only bots
 *     fight). LoA kills the servant at a wipe. A bot never gets the fifth Eye, and from the third on she turns to
 *     another tank by herself if one of the two is a bot.
 *   * Cry of Terror goes to a player who is no bot if there is one. A bot counts as standing in a field while there is
 *     one. The damage to the raid comes from her, not from the player.
 *   * The second field loses its health more slowly, so that the two do not burst together.
 *   * Sticky Resin leaves after 30 seconds (6 on a bot). A player with resin also makes a Bubbling Resin with another
 *     puddle, so one player is enough, and three resins make the trap (LoA: six), because bots do not take part.
 *   * Heroic: the corrupted field throws its bolts every three seconds instead of every second.
 *   * Not there: Sha Corruption (area trigger 380, LoA never makes it), Band of Valor (LoA does not use it),
 *     the achievement criteria.
 */

#include "Creature.h"
#include "EventMap.h"
#include "GameObject.h"
#include "InstanceScript.h"
#include "Map.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "TemporarySummon.h"
#include "../pandaria_script_helpers.h"
#include "heart_of_fear_dc.h"
#include <array>
#include <list>
#include <vector>

using namespace HeartOfFear;

namespace
{
enum ShekzeerSpells : uint32
{
    // Phase one
    SPELL_EYES_OF_THE_EMPRESS       = 123707,
    SPELL_SERVANT_OF_THE_EMPRESS    = 123723,
    SPELL_DREAD_SCREECH             = 123735,
    SPELL_CRY_OF_TERROR             = 123788,
    SPELL_CRY_OF_TERROR_DAMAGE      = 123792,
    SPELL_FIELD                     = 123255,       // on the field; only its picture is used
    SPELL_FIELD_CORRUPTED           = 126121,       // the same for the corrupted one
    SPELL_FIELD_KNOCK               = 123596,
    SPELL_SONIC_DISCHARGE           = 123504,
    SPELL_CORRUPTION                = 130756,

    // Phase three
    SPELL_CALAMITY                  = 124845,
    SPELL_CONSUMING_TERROR          = 124849,
    SPELL_SHA_ENERGY                = 125464,
    SPELL_AMASSING_DARKNESS         = 124842,
    SPELL_AMASSING_DARKNESS_DAMAGE  = 124844,
    SPELL_VISIONS_OF_DEMISE_MARK    = 124862,
    SPELL_VISIONS_OF_DEMISE         = 124863,
    SPELL_VISIONS_OF_DEMISE_DAMAGE  = 124868,
    SPELL_ULTIMATE_CORRUPTION       = 125451,
    SPELL_HEART_OF_FEAR             = 123840,       // the cloud it is
    SPELL_HEART_OF_FEAR_MARK        = 123845,
    SPELL_HEART_OF_FEAR_STRIKE      = 125638,

    // The royal guards
    SPELL_DISPATCH                  = 124077,
    SPELL_SONIC_BLADE               = 125886,
    SPELL_FIXATE                    = 125390,
    SPELL_STICKY_RESIN              = 124097,
    SPELL_STICKY_RESIN_PUDDLE       = 124310,       // on the puddle; only its picture is used
    SPELL_BUBBLING_AMBER            = 125719,       // on the bubbling resin
    SPELL_TRAPPED                   = 125823,
    SPELL_AMBER_TRAP                = 125803,       // on the trap that 125823 calls; only its picture is used
    SPELL_POISON_BOMB               = 124777,
    SPELL_TOXIC_SLIME               = 124807,
    SPELL_POISON_DRENCHED_ARMOR     = 124821,

    SPELL_RETREAT                   = 125098,       // the shape of an invisible man
    SPELL_NO_POWER_REGENERATION     = 72242         // stock
};

enum ShekzeerEvents
{
    EVENT_EYES_OF_THE_EMPRESS       = 1,
    EVENT_DISSONANCE_FIELDS,
    EVENT_DREAD_SCREECH,
    EVENT_CRY_OF_TERROR,
    EVENT_CALAMITY,
    EVENT_CONSUMING_TERROR,
    EVENT_SHA_ENERGY,
    EVENT_AMASSING_DARKNESS,
    EVENT_VISIONS_OF_DEMISE,

    // They run on while she casts
    EVENT_SECOND,
    EVENT_CORRUPT_FIELD,
    EVENT_LEAVE_CHRYSALIS,
    EVENT_DARKNESS_FADES,
    EVENT_BERSERK,

    // The guards
    EVENT_DISPATCH,
    EVENT_SONIC_BLADE,
    EVENT_STICKY_RESIN,
    EVENT_FIXATE,
    EVENT_FIXATE_ENDS,
    EVENT_POISON_BOMB,
    EVENT_TOXIC_SLIME,
    EVENT_POISON_DRENCHED_ARMOR,

    // Heart of Fear, Sha of Fear
    EVENT_MARK,
    EVENT_STRIKE,
    EVENT_SECOND_SPEECH,
    EVENT_FLY_AWAY
};

enum ShekzeerTexts
{
    TALK_INTRO                      = 0,
    TALK_AGGRO                      = 1,
    TALK_CRY_OF_TERROR              = 2,
    TALK_SLAY                       = 3,
    TALK_RETREAT                    = 4,
    TALK_RESET                      = 5,
    TALK_RECHARGED                  = 6,
    TALK_DEATH                      = 7,

    TALK_SHA_THREATENS              = 0,
    TALK_SHA_INTRO                  = 1,
    TALK_SHA_DEFEAT_1               = 2,
    TALK_SHA_DEFEAT_2               = 3
};

enum ShekzeerActions
{
    ACTION_FIELD_SOAKS              = 100,          // to a field: it takes a Cry of Terror
    ACTION_FIELD_CORRUPTS,
    ACTION_RESIN_FED,                               // to a Bubbling Resin
    ACTION_GUARD_TRAPPED,
    ACTION_EMPRESS_DEAD                             // to the Sha of Fear
};

enum ShekzeerPhases
{
    // Before the fight
    PHASE_GUARDED                   = 0,
    PHASE_HIDING,                                   // on her way into the chrysalis
    PHASE_HIDDEN,
    PHASE_COMING_BACK,
    PHASE_READY,

    PHASE_DISSONANCE,
    PHASE_RETREAT,
    PHASE_CHRYSALIS,
    PHASE_TERROR
};

enum ShekzeerPoints
{
    POINT_CHRYSALIS                 = 1,
    POINT_THRONE,
    POINT_SKY
};

Position const HeartCenter = { -2478.6f, 1010.0f, 571.1f, 4.71f };
float const HeartRadius = 120.0f;
Position const ChrysalisPlace = { -2478.99f, 1077.61f, 572.82f, 4.83f };
Position const ShaPlace = { -2478.57f, 1077.41f, 579.98f, 4.71f };
Position const ShaFarewell = { -2478.34f, 1013.28f, 571.13f, 4.73f };
Position const ShaSky = { -2478.0f, 1013.0f, 738.67f, 2.8f };

std::array<Position, 2> const FieldPlaces =
{{
    { -2489.33f, 990.29f, 569.63f, 0.0f }, { -2470.39f, 987.59f, 569.62f, 0.0f }
}};

std::array<Position, 2> const GuardPlaces =
{{
    { -2558.73f, 1012.77f, 569.62f, 6.09f }, { -2397.58f, 1014.13f, 569.62f, 3.33f }
}};

uint32 const WindbladesPerGroup = 3;

int32 const FullEnergy = 150;
float const FieldRadius = 7.0f;
uint32 const ResinsForTrap = 3;
uint32 const ResinLimit = 12;
uint32 const EyesToServe = 5;

struct Servant
{
    ObjectGuid Player;
    uint32 Time = 0;
    uint32 Limit = 0;
};
}

// 62837 - Grand Empress Shek'zeer
struct boss_grand_empress_shekzeer : public DCPandariaHOF::HOFBossAI
{
    boss_grand_empress_shekzeer(Creature* creature) :
        HOFBossAI(creature, DATA_SHEKZEER, HeartCenter, HeartRadius) { }

    void Reset() override
    {
        _Reset();
        _roomEvents.Reset();
        _servants.clear();
        _moveTimer = 0;
        me->RemoveAurasDueToSpell(SPELL_BERSERK);
        ClearPlayers();
        ShowFrame(false);
        SetEnergy(FullEnergy);

        if (_phase >= PHASE_READY || (instance && instance->GetData(DATA_SHEKZEER_EVENT) == DONE))
        {
            _phase = PHASE_READY;
            OpenChamber(false);
            SetHidden(false);
        }
        else
        {
            _phase = PHASE_GUARDED;
            me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
            me->SetReactState(REACT_PASSIVE);
        }
    }

    void JustReachedHome() override
    {
        _JustReachedHome();
        DCPandaria::SayIfText(me, TALK_RESET);
    }

    void JustEngagedWith(Unit* who) override
    {
        _JustEngagedWith(who);
        if (!me->IsEngaged())
            return;

        ShowFrame(true);
        DCPandaria::SayIfText(me, TALK_AGGRO);
        me->AddAura(SPELL_NO_POWER_REGENERATION, me);
        StartDissonance();
        _roomEvents.ScheduleEvent(EVENT_SECOND, 1s);
        _roomEvents.ScheduleEvent(EVENT_BERSERK, 12min);
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
        summon->SetFaction(me->GetFaction());
        if (me->IsEngaged() && IsGuard(summon))
            summon->AI()->DoZoneInCombat();
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        if (!IsGuard(summon))
            return;

        // Guards of an earlier time in the chrysalis have to die as well.
        summon->DespawnOrUnsummon(10s);
        if (_phase == PHASE_CHRYSALIS && !HasLivingGuard())
            _roomEvents.RescheduleEvent(EVENT_LEAVE_CHRYSALIS, 1s);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            DCPandaria::SayIfText(me, TALK_SLAY);
    }

    void JustDied(Unit* /*killer*/) override
    {
        DCPandaria::SayIfText(me, TALK_DEATH);
        _JustDied();
        _roomEvents.Reset();
        _servants.clear();
        ClearPlayers();
        ShowFrame(false);
        if (Creature* sha = me->SummonCreature(NPC_SHA_OF_FEAR, ShaFarewell, TEMPSUMMON_TIMED_DESPAWN,
            60 * IN_MILLISECONDS))
            sha->AI()->DoAction(ACTION_EMPRESS_DEAD);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE)
            return;

        if (id == POINT_CHRYSALIS)
            ArriveInChrysalis();
        else if (id == POINT_THRONE && _phase == PHASE_COMING_BACK)
            TakeThrone();
    }

    void UpdateAI(uint32 diff) override
    {
        if (!me->IsEngaged())
        {
            UpdateWaiting(diff);
            return;
        }

        bool const away = _phase == PHASE_RETREAT || _phase == PHASE_CHRYSALIS;
        bool const aiming = _aimed.IsRunning(me);
        if (!aiming && !UpdateVictim() && !away)
            return;

        if (IsAbandoned(diff))
        {
            EndFight();
            return;
        }

        _roomEvents.Update(diff);
        while (uint32 eventId = _roomEvents.ExecuteEvent())
            ExecuteRoomEvent(eventId);

        if (_phase == PHASE_RETREAT)
        {
            _moveTimer += diff;
            if (_moveTimer >= 15 * IN_MILLISECONDS)
                ArriveInChrysalis();
            return;
        }

        if (_phase == PHASE_CHRYSALIS)
            return;

        events.Update(diff);
        if (aiming || me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (_phase == PHASE_DISSONANCE)
        {
            if (me->HealthBelowPct(30))
                StartTerror();
            else if (_energy <= 0)
            {
                Retreat();
                return;
            }
        }

        while (uint32 eventId = events.ExecuteEvent())
        {
            ExecuteEvent(eventId);
            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_EYES_OF_THE_EMPRESS:
                if (Unit* victim = me->GetVictim())
                    DoCast(victim, SPELL_EYES_OF_THE_EMPRESS);
                events.ScheduleEvent(EVENT_EYES_OF_THE_EMPRESS, 10s, 15s);
                break;
            case EVENT_DISSONANCE_FIELDS:
                events.ScheduleEvent(EVENT_DISSONANCE_FIELDS, SummonFields() ? 65s : 5s);
                break;
            case EVENT_DREAD_SCREECH:
                DoCastSelf(SPELL_DREAD_SCREECH);
                events.ScheduleEvent(EVENT_DREAD_SCREECH, 7s);
                break;
            case EVENT_CRY_OF_TERROR:
                CryOfTerror();
                events.ScheduleEvent(EVENT_CRY_OF_TERROR, 19s, 29s);
                break;
            case EVENT_CALAMITY:
                DoCastSelf(SPELL_CALAMITY);
                events.ScheduleEvent(EVENT_CALAMITY, 18s);
                break;
            case EVENT_CONSUMING_TERROR:
                if (Player* target = DCPandariaHOF::PickVictim(me, 70.0f))
                    _aimed.Start(me, target, SPELL_CONSUMING_TERROR);
                events.ScheduleEvent(EVENT_CONSUMING_TERROR, 15s, 25s);
                break;
            case EVENT_SHA_ENERGY:
                DoCastSelf(SPELL_SHA_ENERGY);
                events.ScheduleEvent(EVENT_SHA_ENERGY, 8s, 15s);
                break;
            case EVENT_AMASSING_DARKNESS:
                if (Player* target = DCPandariaHOF::PickVictim(me, HeartRadius))
                    me->AddAura(DCPandariaHOF::SpellFor(me, SPELL_AMASSING_DARKNESS), target);
                events.ScheduleEvent(EVENT_AMASSING_DARKNESS, 85s);
                break;
            case EVENT_VISIONS_OF_DEMISE:
                for (Player* target : DCPandariaHOF::PickVictims(me, HeartRadius, 2, SPELL_VISIONS_OF_DEMISE))
                    me->AddAura(SPELL_VISIONS_OF_DEMISE_MARK, target);
                events.ScheduleEvent(EVENT_VISIONS_OF_DEMISE, 25s, 39s);
                break;
            default:
                break;
        }
    }

    // One Cry of a player who has Cry of Terror
    void Cry(Player* carrier)
    {
        bool const bot = DCPandariaHOF::IsBot(carrier);
        for (Creature* field : Fields())
            if (bot || carrier->IsWithinDist2d(field, FieldRadius))
            {
                field->AI()->DoAction(ACTION_FIELD_SOAKS);
                return;
            }

        for (Player* player : Fighters())
            DCPandariaHOF::StrikeWith(me, player, SPELL_CRY_OF_TERROR_DAMAGE, 1.0f, EFFECT_0, 25);
    }

    // Eyes of the Empress have hit her tank.
    void EyesHit(Player* player, Aura* eyes)
    {
        if (!me->IsEngaged())
            return;

        if (eyes->GetStackAmount() >= EyesToServe)
        {
            // Somebody has to be left, and a bot cannot hand her over in time.
            if (DCPandariaHOF::IsBot(player) || Fighters().size() < 3)
                eyes->SetStackAmount(EyesToServe - 1);
            else
            {
                Enslave(player);
                return;
            }
        }

        if (eyes->GetStackAmount() < 3)
            return;

        for (Player* other : Fighters())
        {
            if (other == player || other->IsCharmed() || !other->HasTankSpec()
                || (!DCPandariaHOF::IsBot(other) && !DCPandariaHOF::IsBot(player)))
                continue;

            Aura const* otherEyes = other->GetAura(SPELL_EYES_OF_THE_EMPRESS);
            if (otherEyes && otherEyes->GetStackAmount() >= eyes->GetStackAmount())
                continue;

            ThreatManager& threat = me->GetThreatMgr();
            threat.AddThreat(other, threat.GetThreat(player) * 1.5f + 1.0f, nullptr, true, true);
            threat.ModifyThreatByPercent(player, -50);
            return;
        }
    }

    // A tick of Amassing Darkness: it hurts, and takes one more until it has all.
    void SpreadDarkness(Player* carrier)
    {
        DCPandariaHOF::StrikeWith(me, carrier, SPELL_AMASSING_DARKNESS_DAMAGE, 1.0f, EFFECT_0, 25);
        if (Player* next = DCPandariaHOF::PickVictim(me, HeartRadius, SPELL_AMASSING_DARKNESS))
            me->AddAura(DCPandariaHOF::SpellFor(me, SPELL_AMASSING_DARKNESS), next);
        else
            _roomEvents.RescheduleEvent(EVENT_DARKNESS_FADES, 1ms);
    }

    // The living fields, for the current call only
    std::vector<Creature*> Fields() const
    {
        std::vector<Creature*> fields;
        for (ObjectGuid const& guid : summons)
            if (guid.GetEntry() == NPC_DISSONANCE_FIELD)
                if (Creature* field = ObjectAccessor::GetCreature(*me, guid))
                    if (field->IsAlive())
                        fields.push_back(field);

        return fields;
    }

    void LayResin(Position const& place)
    {
        if (std::count_if(summons.begin(), summons.end(), [](ObjectGuid const& guid)
            { return guid.GetEntry() == NPC_STICKY_RESIN; }) < std::ptrdiff_t(ResinLimit))
            me->SummonCreature(NPC_STICKY_RESIN, place, TEMPSUMMON_TIMED_DESPAWN, 45 * IN_MILLISECONDS);
    }

    // Two resins have met.
    void MergeResin(Position const& place)
    {
        for (ObjectGuid const& guid : summons)
            if (guid.GetEntry() == NPC_BUBBLING_RESIN)
                if (Creature* bubbling = ObjectAccessor::GetCreature(*me, guid))
                    if (bubbling->IsWithinDist2d(&place, 8.0f))
                    {
                        bubbling->AI()->DoAction(ACTION_RESIN_FED);
                        return;
                    }

        if (Creature* bubbling = me->SummonCreature(NPC_BUBBLING_RESIN, place, TEMPSUMMON_TIMED_DESPAWN,
            3 * MINUTE * IN_MILLISECONDS))
        {
            bubbling->AI()->DoAction(ACTION_RESIN_FED);
            bubbling->AI()->DoAction(ACTION_RESIN_FED);
        }
    }

private:
    static bool IsGuard(Creature const* creature)
    {
        return creature->GetEntry() == NPC_SETTHIK_WINDBLADE || creature->GetEntry() == NPC_KORTHIK_REAVER;
    }

    bool HasLivingGuard() const
    {
        for (ObjectGuid const& guid : summons)
            if (Creature const* guard = ObjectAccessor::GetCreature(*me, guid))
                if (IsGuard(guard) && guard->IsAlive())
                    return true;

        return false;
    }

    // Before the fight

    void UpdateWaiting(uint32 diff)
    {
        if (_phase == PHASE_READY || me->IsInEvadeMode())
            return;

        _moveTimer += diff;
        if (_phase == PHASE_HIDING || _phase == PHASE_COMING_BACK)
        {
            if (_moveTimer < 15 * IN_MILLISECONDS)
                return;

            _phase == PHASE_HIDING ? ArriveInChrysalis() : TakeThrone();
            return;
        }

        if (_moveTimer < 2 * IN_MILLISECONDS)
            return;

        _moveTimer = 0;
        if (instance && instance->GetData(DATA_SHEKZEER_EVENT) == DONE)
        {
            TakeThrone();
            return;
        }

        if (_phase == PHASE_GUARDED)
        {
            if (Fighters(100.0f).empty())
                return;

            DCPandaria::SayIfText(me, TALK_INTRO);
            _phase = PHASE_HIDING;
            OpenChamber(true);
            me->GetMotionMaster()->MovePoint(POINT_CHRYSALIS, ChrysalisPlace);
        }
        else if (!HasRoomGuard())
        {
            _phase = PHASE_COMING_BACK;
            OpenChamber(true);
            me->RemoveAurasDueToSpell(SPELL_RETREAT);
            me->GetMotionMaster()->MovePoint(POINT_THRONE, me->GetHomePosition());
        }
    }

    bool HasRoomGuard()
    {
        std::list<Creature*> guards;
        me->GetCreatureListWithEntryInGrid(guards,
            std::vector<uint32>{ NPC_ZARTHIK_AUGURER, NPC_KORTHIK_WARSINGER, NPC_SETTHIK_WINDBLADE }, 200.0f);
        return std::any_of(guards.begin(), guards.end(), [](Creature const* guard) { return guard->IsAlive(); });
    }

    void TakeThrone()
    {
        _phase = PHASE_READY;
        OpenChamber(false);
        SetHidden(false);
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MoveIdle();
        Position const& home = me->GetHomePosition();
        if (me->GetExactDist2d(&home) > 3.0f)
            me->NearTeleportTo(home.GetPositionX(), home.GetPositionY(), home.GetPositionZ(), home.GetOrientation());
        else
            me->SetFacingTo(home.GetOrientation());

        if (instance)
            instance->SetData(DATA_SHEKZEER_EVENT, DONE);
    }

    void SetHidden(bool hidden)
    {
        if (hidden)
        {
            me->SetReactState(REACT_PASSIVE);
            me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
            if (Aura* aura = me->AddAura(SPELL_RETREAT, me))
            {
                aura->SetMaxDuration(-1);
                aura->SetDuration(-1);
            }
            return;
        }

        me->RemoveAurasDueToSpell(SPELL_RETREAT);
        me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
        me->SetReactState(REACT_AGGRESSIVE);
    }

    void OpenChamber(bool open)
    {
        if (GameObject* chamber = me->FindNearestGameObject(GO_EMPRESS_CHRYSALIS, 150.0f))
            chamber->SetGoState(open ? GO_STATE_ACTIVE : GO_STATE_READY);
    }

    void ArriveInChrysalis()
    {
        if (_phase != PHASE_HIDING && _phase != PHASE_RETREAT)
            return;

        OpenChamber(false);
        SetHidden(true);
        if (_phase == PHASE_HIDING)
        {
            _phase = PHASE_HIDDEN;
            _moveTimer = 0;
            return;
        }

        _phase = PHASE_CHRYSALIS;
        for (Position const& place : GuardPlaces)
        {
            me->SummonCreature(NPC_KORTHIK_REAVER, place, TEMPSUMMON_MANUAL_DESPAWN);
            for (uint32 i = 0; i < WindbladesPerGroup; ++i)
                me->SummonCreature(NPC_SETTHIK_WINDBLADE, place.GetPositionX() + frand(-8.0f, 8.0f),
                    place.GetPositionY() + frand(-5.0f, 5.0f), place.GetPositionZ(), place.GetOrientation(),
                    TEMPSUMMON_MANUAL_DESPAWN);
        }

        _roomEvents.ScheduleEvent(EVENT_LEAVE_CHRYSALIS, 165s);
    }

    // The fight

    void SetEnergy(int32 energy)
    {
        _energy = energy;
        if (me->getPowerType() != POWER_ENERGY)
            me->setPowerType(POWER_ENERGY);
        me->SetMaxPower(POWER_ENERGY, FullEnergy);
        me->SetPower(POWER_ENERGY, std::max<int32>(0, energy));
    }

    void StartDissonance()
    {
        _phase = PHASE_DISSONANCE;
        SetEnergy(FullEnergy);
        events.Reset();
        events.ScheduleEvent(EVENT_EYES_OF_THE_EMPRESS, 10s);
        events.ScheduleEvent(EVENT_DISSONANCE_FIELDS, 23s);
        events.ScheduleEvent(EVENT_DREAD_SCREECH, 7s);
        events.ScheduleEvent(EVENT_CRY_OF_TERROR, 19s, 29s);
    }

    void Retreat()
    {
        _phase = PHASE_RETREAT;
        _moveTimer = 0;
        events.Reset();
        DCPandaria::SayIfText(me, TALK_RETREAT);
        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        OpenChamber(true);
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MovePoint(POINT_CHRYSALIS, ChrysalisPlace);
    }

    void LeaveChrysalis()
    {
        if (_phase != PHASE_CHRYSALIS)
            return;

        OpenChamber(true);
        SetHidden(false);
        DCPandaria::SayIfText(me, TALK_RECHARGED);
        StartDissonance();
        if (Creature* sha = me->SummonCreature(NPC_SHA_OF_FEAR, ShaPlace, TEMPSUMMON_TIMED_DESPAWN,
            7 * IN_MILLISECONDS))
            DCPandaria::SayIfText(sha, TALK_SHA_INTRO);
    }

    void StartTerror()
    {
        _phase = PHASE_TERROR;
        events.Reset();
        events.ScheduleEvent(EVENT_CALAMITY, 18s);
        events.ScheduleEvent(EVENT_CONSUMING_TERROR, 15s, 25s);
        events.ScheduleEvent(EVENT_SHA_ENERGY, 8s, 15s);
        events.ScheduleEvent(EVENT_AMASSING_DARKNESS, 20s, 39s);
        events.ScheduleEvent(EVENT_VISIONS_OF_DEMISE, 25s, 39s);

        if (Creature* sha = me->SummonCreature(NPC_SHA_OF_FEAR, ShaPlace, TEMPSUMMON_MANUAL_DESPAWN))
        {
            DCPandaria::SayIfText(sha, TALK_SHA_THREATENS);
            sha->CastSpell(me, SPELL_ULTIMATE_CORRUPTION, false);
        }

        if (IsHeroic())
        {
            Position place = HeartCenter;
            place.m_positionZ += 17.0f;
            me->SummonCreature(NPC_HEART_OF_FEAR, place, TEMPSUMMON_MANUAL_DESPAWN);
        }
    }

    bool SummonFields()
    {
        if (!Fields().empty())
            return false;

        for (std::size_t i = 0; i < FieldPlaces.size(); ++i)
        {
            Position place = FieldPlaces[i];
            place.m_positionX += frand(-5.0f, 5.0f);
            place.m_positionY += frand(-6.0f, 6.0f);
            if (Creature* field = me->SummonCreature(NPC_DISSONANCE_FIELD, place, TEMPSUMMON_MANUAL_DESPAWN))
                field->AI()->SetData(0, i ? 7 : 10);            // thousandths of its health a second
        }

        if (IsHeroic())
            _roomEvents.ScheduleEvent(EVENT_CORRUPT_FIELD, 10s, 11s);
        return true;
    }

    void CryOfTerror()
    {
        std::vector<Player*> const targets = DCPandariaHOF::PickRunners(me, 100.0f, 1, SPELL_CRY_OF_TERROR);
        if (targets.empty())
            return;

        DCPandaria::SayIfText(me, TALK_CRY_OF_TERROR);
        me->AddAura(SPELL_CRY_OF_TERROR, targets.front());
    }

    void Enslave(Player* player)
    {
        player->RemoveAurasDueToSpell(SPELL_EYES_OF_THE_EMPRESS);
        me->CastSpell(player, SPELL_SERVANT_OF_THE_EMPRESS, true);
        if (!player->HasAura(SPELL_SERVANT_OF_THE_EMPRESS))
            return;

        Servant servant;
        servant.Player = player->GetGUID();
        servant.Limit = DCPandariaHOF::HasHuman(me->GetMap(), HeartCenter, HeartRadius) ? 30 : 12;
        _servants.push_back(servant);
    }

    void UpdateServants()
    {
        std::erase_if(_servants, [this](Servant& servant)
        {
            Player* player = ObjectAccessor::GetPlayer(*me, servant.Player);
            if (!player || !player->HasAura(SPELL_SERVANT_OF_THE_EMPRESS))
                return true;

            ++servant.Time;
            if (player->IsAlive() && !player->HealthBelowPct(51) && servant.Time < servant.Limit)
                return false;

            player->RemoveAurasDueToSpell(SPELL_SERVANT_OF_THE_EMPRESS);
            return true;
        });
    }

    // Two players with resin who meet put it down together.
    void UpdateResin()
    {
        std::vector<Player*> carriers = Fighters();
        std::erase_if(carriers, [](Player* player)
        {
            return DCPandariaHOF::IsBot(player) || !DCPandariaHOF::HasAuraFor(player, SPELL_STICKY_RESIN);
        });

        for (std::size_t i = 1; i < carriers.size(); ++i)
            if (carriers[i]->IsWithinDist2d(carriers[i - 1], 3.0f))
            {
                DCPandariaHOF::RemoveAuraFor(carriers[i], SPELL_STICKY_RESIN);
                DCPandariaHOF::RemoveAuraFor(carriers[i - 1], SPELL_STICKY_RESIN);
                MergeResin(carriers[i]->GetPosition());
                return;
            }
    }

    void ExecuteRoomEvent(uint32 eventId)
    {
        switch (eventId)
        {
            case EVENT_SECOND:
                if (_phase == PHASE_DISSONANCE)
                    SetEnergy(_energy - 1);
                UpdateServants();
                UpdateResin();
                _roomEvents.ScheduleEvent(EVENT_SECOND, 1s);
                break;
            case EVENT_CORRUPT_FIELD:
            {
                std::vector<Creature*> const fields = Fields();
                if (!fields.empty())
                    Acore::Containers::SelectRandomContainerElement(fields)->AI()->DoAction(ACTION_FIELD_CORRUPTS);
                break;
            }
            case EVENT_LEAVE_CHRYSALIS:
                LeaveChrysalis();
                break;
            case EVENT_DARKNESS_FADES:
                DCPandariaHOF::RemoveAuraFromPlayers(me, SPELL_AMASSING_DARKNESS);
                break;
            case EVENT_BERSERK:
                me->CastSpell(me, SPELL_BERSERK, true);
                break;
            default:
                break;
        }
    }

    void ClearPlayers()
    {
        for (uint32 spellId : { SPELL_EYES_OF_THE_EMPRESS, SPELL_SERVANT_OF_THE_EMPRESS, SPELL_CRY_OF_TERROR,
            SPELL_AMASSING_DARKNESS, SPELL_VISIONS_OF_DEMISE_MARK, SPELL_VISIONS_OF_DEMISE, SPELL_FIXATE,
            SPELL_STICKY_RESIN, SPELL_HEART_OF_FEAR_MARK })
            DCPandariaHOF::RemoveAuraFromPlayers(me, spellId);
    }

    EventMap _roomEvents;
    DCPandariaHOF::AimedCast _aimed;
    uint32 _phase = PHASE_GUARDED;
    int32 _energy = FullEnergy;
    uint32 _moveTimer = 0;
    std::vector<Servant> _servants;
};

namespace
{
boss_grand_empress_shekzeer* GetShekzeer(WorldObject const* object)
{
    InstanceScript* instance = object->GetInstanceScript();
    Creature* boss = instance ? instance->GetCreature(DATA_SHEKZEER_BOSS) : nullptr;
    return boss ? dynamic_cast<boss_grand_empress_shekzeer*>(boss->AI()) : nullptr;
}

Creature* GetShekzeerCreature(WorldObject const* object)
{
    InstanceScript* instance = object->GetInstanceScript();
    return instance ? instance->GetCreature(DATA_SHEKZEER_BOSS) : nullptr;
}
}

// 62847 - Dissonance Field: its health is the time it lasts.
struct npc_shekzeer_dissonance_field : public ScriptedAI
{
    npc_shekzeer_dissonance_field(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_DISABLE_MOVE);
        me->SetRegeneratingHealth(false);
    }

    void AttackStart(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DCPandariaHOF::ShowOnly(me, SPELL_FIELD);
    }

    void SetData(uint32 /*type*/, uint32 data) override
    {
        _loss = data;
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_FIELD_SOAKS)
            _soaked += _corrupted ? 40 : 20;
        else if (action == ACTION_FIELD_CORRUPTS && !_corrupted)
        {
            _corrupted = true;
            me->RemoveAurasDueToSpell(SPELL_FIELD);
            DCPandariaHOF::ShowOnly(me, SPELL_FIELD_CORRUPTED);
        }
    }

    void UpdateAI(uint32 diff) override
    {
        _timer += diff;
        if (_burst || _timer < 1 * IN_MILLISECONDS)
            return;

        _timer = 0;
        ++_seconds;
        Creature* boss = GetShekzeerCreature(me);
        if (!boss || !boss->IsEngaged())
        {
            me->DespawnOrUnsummon();
            return;
        }

        uint32 loss = _loss + _soaked;
        _soaked = 0;
        for (Player const* player : DCPandariaHOF::GetFighters(me->GetMap(), *me, FieldRadius))
            if (player->GetCurrentSpell(CURRENT_CHANNELED_SPELL))
                loss += 5;

        uint32 const damage = std::max<uint32>(1, CalculatePct(me->GetMaxHealth(), loss * 0.1f));
        if (me->GetHealth() <= damage)
        {
            _burst = true;
            me->RemoveAurasDueToSpell(SPELL_FIELD);
            me->RemoveAurasDueToSpell(SPELL_FIELD_CORRUPTED);
            me->SetHealth(1);
            DoCastSelf(SPELL_SONIC_DISCHARGE, true);
            me->DespawnOrUnsummon(1s);
            return;
        }

        me->SetHealth(me->GetHealth() - damage);
        DoCastSelf(SPELL_FIELD_KNOCK, true);

        if (_corrupted && _seconds % 3 == 0)
            for (Player* player : DCPandariaHOF::PickVictims(boss, HeartRadius, me->GetMap()->Is25ManRaid() ? 7 : 3))
                DCPandariaHOF::StrikeWith(boss, player, SPELL_CORRUPTION, 1.0f, EFFECT_0, 15);
    }

private:
    uint32 _timer = 0;
    uint32 _seconds = 0;
    uint32 _loss = 10;
    uint32 _soaked = 0;
    bool _corrupted = false;
    bool _burst = false;
};

// What the royal guards share: a trap ends their fight, not their life.
struct ShekzeerGuardAI : public ScriptedAI
{
    ShekzeerGuardAI(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _events.Reset();
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_GUARD_TRAPPED || _trapped)
            return;

        _trapped = true;
        me->InterruptNonMeleeSpells(true);
        me->CastSpell(me, SPELL_TRAPPED, true);
        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        me->SetControlled(true, UNIT_STATE_ROOT);
    }

    bool IsTrapped() const
    {
        return _trapped;
    }

    void JustSummoned(Creature* summon) override
    {
        if (summon->GetEntry() != NPC_AMBER_TRAP)
            return;

        _trap = summon->GetGUID();
        DCPandariaHOF::ShowOnly(summon, SPELL_AMBER_TRAP);
        // A guard that goes with her at a wipe does not take its trap along: it is hers as well.
        if (Creature* boss = GetShekzeerCreature(me))
            boss->AI()->JustSummoned(summon);
    }

    void JustDied(Unit* /*killer*/) override
    {
        if (Creature* trap = ObjectAccessor::GetCreature(*me, _trap))
            trap->DespawnOrUnsummon(5s);
    }

    void CorpseRemoved(uint32& /*respawnDelay*/) override
    {
        if (Creature* trap = ObjectAccessor::GetCreature(*me, _trap))
            trap->DespawnOrUnsummon();
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim() || _trapped)
            return;

        _events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = _events.ExecuteEvent())
        {
            ExecuteEvent(eventId);
            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

protected:
    virtual void ExecuteEvent(uint32 eventId) = 0;

    EventMap _events;

private:
    ObjectGuid _trap;
    bool _trapped = false;
};

// 64453 - Set'thik Windblade: nine of them stand in the room before the fight, six come in phase two.
struct npc_shekzeer_windblade : public ShekzeerGuardAI
{
    npc_shekzeer_windblade(Creature* creature) : ShekzeerGuardAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _events.ScheduleEvent(EVENT_DISPATCH, 9s, 29s);
        _events.ScheduleEvent(EVENT_SONIC_BLADE, 8s, 9500ms);
        if (!me->IsSummon())
            return;

        _events.ScheduleEvent(EVENT_STICKY_RESIN, 12s, 39s);
        _events.ScheduleEvent(EVENT_FIXATE, 4s, 16s);
    }

protected:
    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_DISPATCH:
                DoCastSelf(SPELL_DISPATCH);
                _events.ScheduleEvent(EVENT_DISPATCH, 29s, 49s);
                break;
            case EVENT_SONIC_BLADE:
                DoCastVictim(SPELL_SONIC_BLADE);
                _events.ScheduleEvent(EVENT_SONIC_BLADE, 8s, 9500ms);
                break;
            case EVENT_STICKY_RESIN:
                ThrowResin();
                _events.ScheduleEvent(EVENT_STICKY_RESIN, 12s, 39s);
                break;
            case EVENT_FIXATE:
                if (Player* target = DCPandariaHOF::PickVictim(me, 100.0f))
                {
                    DCPandariaHOF::HoldAura(me, target, SPELL_FIXATE, 15s);
                    me->GetThreatMgr().AddThreat(target, 1.0f);
                    me->GetThreatMgr().FixateTarget(target);
                }
                _events.ScheduleEvent(EVENT_FIXATE_ENDS, 15s);
                break;
            case EVENT_FIXATE_ENDS:
                me->GetThreatMgr().ClearFixate();
                _events.ScheduleEvent(EVENT_FIXATE, 4s, 16s);
                break;
            default:
                break;
        }
    }

private:
    // Without the spell (124092): its missile would fly one yard a second here.
    void ThrowResin()
    {
        boss_grand_empress_shekzeer* empress = GetShekzeer(me);
        Player* target = DCPandariaHOF::PickVictim(me, 75.0f);
        if (empress && target)
            empress->LayResin(target->GetPosition());
    }
};

// 63591 - Kor'thik Reaver
struct npc_shekzeer_reaver : public ShekzeerGuardAI
{
    npc_shekzeer_reaver(Creature* creature) : ShekzeerGuardAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _events.ScheduleEvent(EVENT_POISON_BOMB, 8s);
        _events.ScheduleEvent(EVENT_TOXIC_SLIME, 19s);
        _events.ScheduleEvent(EVENT_POISON_DRENCHED_ARMOR, 12s, 16s);
    }

protected:
    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_POISON_BOMB:
                if (Player* target = DCPandariaHOF::PickVictim(me, 100.0f))
                    DoCast(target, SPELL_POISON_BOMB);
                _events.ScheduleEvent(EVENT_POISON_BOMB, 15s, 25s);
                break;
            case EVENT_TOXIC_SLIME:
                DoCastVictim(SPELL_TOXIC_SLIME);
                _events.ScheduleEvent(EVENT_TOXIC_SLIME, 19s, 29s);
                break;
            case EVENT_POISON_DRENCHED_ARMOR:
                DoCastVictim(SPELL_POISON_DRENCHED_ARMOR);
                _events.ScheduleEvent(EVENT_POISON_DRENCHED_ARMOR, 19s, 29s);
                break;
            default:
                break;
        }
    }
};

// 63730 - Sticky Resin: a puddle that sticks to the first player who steps in.
struct npc_shekzeer_sticky_resin : public ScriptedAI
{
    npc_shekzeer_sticky_resin(Creature* creature) : ScriptedAI(creature)
    {
        DCPandariaHOF::MakeProp(me);
        me->SetControlled(true, UNIT_STATE_ROOT);
    }

    void AttackStart(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DCPandariaHOF::ShowOnly(me, SPELL_STICKY_RESIN_PUDDLE);
    }

    void UpdateAI(uint32 diff) override
    {
        _timer += diff;
        _age += diff;
        if (_timer < 500 || _age < 2 * IN_MILLISECONDS)
            return;

        _timer = 0;
        boss_grand_empress_shekzeer* empress = GetShekzeer(me);
        Creature* boss = GetShekzeerCreature(me);
        if (!empress)
            return;

        for (Player* player : DCPandariaHOF::GetFighters(me->GetMap(), *me, 2.0f))
        {
            // The second resin of a player makes them bubble.
            if (DCPandariaHOF::HasAuraFor(player, SPELL_STICKY_RESIN))
            {
                DCPandariaHOF::RemoveAuraFor(player, SPELL_STICKY_RESIN);
                empress->MergeResin(me->GetPosition());
            }
            else
                DCPandariaHOF::HoldAura(boss, player, SPELL_STICKY_RESIN,
                    DCPandariaHOF::IsBot(player) ? 6s : 30s);

            me->DespawnOrUnsummon();
            return;
        }
    }

private:
    uint32 _timer = 0;
    uint32 _age = 0;
};

// 64383 - Bubbling Resin: grows with every resin a player brings, and then holds a guard.
struct npc_shekzeer_bubbling_resin : public ScriptedAI
{
    npc_shekzeer_bubbling_resin(Creature* creature) : ScriptedAI(creature)
    {
        DCPandariaHOF::MakeProp(me);
        me->SetControlled(true, UNIT_STATE_ROOT);
    }

    void AttackStart(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void DoAction(int32 action) override
    {
        if (action != ACTION_RESIN_FED)
            return;

        ++_resins;
        // The amber reaches 4.2 yards with the first resin, 5.7 with the third.
        me->SetObjectScale(0.75f + 0.15f * _resins);
        if (_resins == 1)
            DoCastSelf(SPELL_BUBBLING_AMBER, true);
    }

    void UpdateAI(uint32 diff) override
    {
        _timer += diff;
        if (_timer < 500)
            return;

        _timer = 0;
        boss_grand_empress_shekzeer* empress = GetShekzeer(me);
        if (!empress)
            return;

        if (_resins < ResinsForTrap)
        {
            for (Player* player : DCPandariaHOF::GetFighters(me->GetMap(), *me, 4.0f))
                if (DCPandariaHOF::HasAuraFor(player, SPELL_STICKY_RESIN))
                {
                    DCPandariaHOF::RemoveAuraFor(player, SPELL_STICKY_RESIN);
                    DoAction(ACTION_RESIN_FED);
                }
            return;
        }

        std::list<Creature*> guards;
        me->GetCreatureListWithEntryInGrid(guards,
            std::vector<uint32>{ NPC_KORTHIK_REAVER, NPC_SETTHIK_WINDBLADE }, 5.0f);
        for (Creature* guard : guards)
        {
            auto* guardAI = guard->IsAlive() ? dynamic_cast<ShekzeerGuardAI*>(guard->AI()) : nullptr;
            if (!guardAI || guardAI->IsTrapped())
                continue;

            guardAI->DoAction(ACTION_GUARD_TRAPPED);
            me->DespawnOrUnsummon();
            return;
        }
    }

private:
    uint32 _timer = 0;
    uint32 _resins = 0;
};

// 63445 - Heart of Fear (heroic): hangs over the room in the last phase and strikes a player it has marked.
struct npc_shekzeer_heart_of_fear : public ScriptedAI
{
    npc_shekzeer_heart_of_fear(Creature* creature) : ScriptedAI(creature)
    {
        DCPandariaHOF::MakeProp(me);
        me->SetCanFly(true);
        me->SetDisableGravity(true);
    }

    void AttackStart(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_HEART_OF_FEAR, true);
        _events.ScheduleEvent(EVENT_MARK, 10s);
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);
        while (uint32 eventId = _events.ExecuteEvent())
        {
            if (eventId == EVENT_MARK)
            {
                _events.ScheduleEvent(EVENT_MARK, 12s);
                Player* target = DCPandariaHOF::PickVictim(me, 80.0f);
                if (!target)
                    continue;

                _target = target->GetGUID();
                DCPandariaHOF::HoldAura(me, target, SPELL_HEART_OF_FEAR_MARK, 6s);
                _events.ScheduleEvent(EVENT_STRIKE, 6s);
            }
            else if (eventId == EVENT_STRIKE)
            {
                Player* target = ObjectAccessor::GetPlayer(*me, _target);
                if (!target || !target->IsAlive())
                    continue;

                DCPandariaHOF::FaceNow(me, target);
                me->CastSpell(target, SPELL_HEART_OF_FEAR_STRIKE, true);
            }
        }
    }

private:
    EventMap _events;
    ObjectGuid _target;
};

// 63942 - Sha of Fear: it only speaks.
struct npc_shekzeer_sha_of_fear : public ScriptedAI
{
    npc_shekzeer_sha_of_fear(Creature* creature) : ScriptedAI(creature)
    {
        DCPandariaHOF::MakeProp(me);
        me->SetCanFly(true);
        me->SetDisableGravity(true);
    }

    void AttackStart(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void DoAction(int32 action) override
    {
        if (action != ACTION_EMPRESS_DEAD)
            return;

        DCPandaria::SayIfText(me, TALK_SHA_DEFEAT_1);
        _events.ScheduleEvent(EVENT_SECOND_SPEECH, 8500ms);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == POINT_SKY)
            me->DespawnOrUnsummon(1ms);
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);
        while (uint32 eventId = _events.ExecuteEvent())
        {
            if (eventId == EVENT_SECOND_SPEECH)
            {
                DCPandaria::SayIfText(me, TALK_SHA_DEFEAT_2);
                _events.ScheduleEvent(EVENT_FLY_AWAY, 6s);
            }
            else if (eventId == EVENT_FLY_AWAY)
            {
                if (GameObject* ceiling = me->FindNearestGameObject(GO_QUEEN_CEILING, 200.0f))
                    ceiling->SetGoState(GO_STATE_ACTIVE);
                me->GetMotionMaster()->MovePoint(POINT_SKY, ShaSky, FORCED_MOVEMENT_NONE, 25.0f, false);
            }
        }
    }

private:
    EventMap _events;
};

// 123707 - Eyes of the Empress
class spell_shekzeer_eyes : public SpellScript
{
    PrepareSpellScript(spell_shekzeer_eyes);

    void HandleAfterHit()
    {
        Player* target = GetHitUnit() ? GetHitUnit()->ToPlayer() : nullptr;
        Aura* eyes = target ? target->GetAura(SPELL_EYES_OF_THE_EMPRESS) : nullptr;
        if (!eyes)
            return;

        if (boss_grand_empress_shekzeer* empress = GetShekzeer(target))
            empress->EyesHit(target, eyes);
    }

    void Register() override
    {
        AfterHit += SpellHitFn(spell_shekzeer_eyes::HandleAfterHit);
    }
};

// 123788 - Cry of Terror. She does the damage of the cries, a player's own spell would fight the raid.
class spell_shekzeer_cry_of_terror : public AuraScript
{
    PrepareAuraScript(spell_shekzeer_cry_of_terror);

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        PreventDefaultAction();
        if (Player* target = GetTarget()->ToPlayer())
            if (boss_grand_empress_shekzeer* empress = GetShekzeer(target))
                empress->Cry(target);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_shekzeer_cry_of_terror::HandlePeriodic, EFFECT_0,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};

// 123596 - Dissonance Field: throws everybody out but a player with Cry of Terror.
class spell_shekzeer_field_knock : public SpellScript
{
    PrepareSpellScript(spell_shekzeer_field_knock);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject const* target)
        {
            Player const* player = target->ToPlayer();
            return !player || !player->IsAlive() || player->HasAura(SPELL_CRY_OF_TERROR);
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_shekzeer_field_knock::FilterTargets,
            EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
    }
};

// 124842 - Amassing Darkness
class spell_shekzeer_amassing_darkness : public AuraScript
{
    PrepareAuraScript(spell_shekzeer_amassing_darkness);

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        PreventDefaultAction();
        if (Player* target = GetTarget()->ToPlayer())
            if (boss_grand_empress_shekzeer* empress = GetShekzeer(target))
                empress->SpreadDarkness(target);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_shekzeer_amassing_darkness::HandlePeriodic, EFFECT_0,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};

// 124845 - Calamity: half of the health everybody has.
class spell_shekzeer_calamity : public SpellScript
{
    PrepareSpellScript(spell_shekzeer_calamity);

    void HandleHit()
    {
        if (Unit* target = GetHitUnit())
            SetHitDamage(int32(target->GetHealth() / 2));
    }

    void Register() override
    {
        OnHit += SpellHitFn(spell_shekzeer_calamity::HandleHit);
    }
};

// 124862 - Visions of Demise: four seconds later they begin.
class spell_shekzeer_visions_mark : public AuraScript
{
    PrepareAuraScript(spell_shekzeer_visions_mark);

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        PreventDefaultAction();
        if (Unit* caster = GetCaster())
            caster->AddAura(SPELL_VISIONS_OF_DEMISE, GetTarget());
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_shekzeer_visions_mark::HandlePeriodic, EFFECT_0,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};

// 124863 - Visions of Demise: the one who has them hurts everybody around.
class spell_shekzeer_visions : public AuraScript
{
    PrepareAuraScript(spell_shekzeer_visions);

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        PreventDefaultAction();
        Unit* target = GetTarget();
        if (Unit* caster = GetCaster())
            for (Player* player : DCPandariaHOF::GetFighters(target->GetMap(), *target, 8.0f))
                DCPandariaHOF::StrikeWith(caster, player, SPELL_VISIONS_OF_DEMISE_DAMAGE, 1.0f, EFFECT_0, 5);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_shekzeer_visions::HandlePeriodic, EFFECT_1,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};

void AddSC_boss_shekzeer_dc()
{
    RegisterHOFCreatureAI(boss_grand_empress_shekzeer);
    RegisterHOFCreatureAI(npc_shekzeer_dissonance_field);
    RegisterHOFCreatureAI(npc_shekzeer_windblade);
    RegisterHOFCreatureAI(npc_shekzeer_reaver);
    RegisterHOFCreatureAI(npc_shekzeer_sticky_resin);
    RegisterHOFCreatureAI(npc_shekzeer_bubbling_resin);
    RegisterHOFCreatureAI(npc_shekzeer_heart_of_fear);
    RegisterHOFCreatureAI(npc_shekzeer_sha_of_fear);
    RegisterSpellScript(spell_shekzeer_eyes);
    RegisterSpellScript(spell_shekzeer_cry_of_terror);
    RegisterSpellScript(spell_shekzeer_field_knock);
    RegisterSpellScript(spell_shekzeer_amassing_darkness);
    RegisterSpellScript(spell_shekzeer_calamity);
    RegisterSpellScript(spell_shekzeer_visions_mark);
    RegisterSpellScript(spell_shekzeer_visions);
}
