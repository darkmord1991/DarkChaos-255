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
 * Throne of Thunder (map 1098): Council of Elders.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/ThroneOfThunder/boss_council_of_elders.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   boss_council_garajal               creature 69135
 *   boss_council_malakk                creature 69131
 *   boss_council_kazrajin              creature 69134
 *   boss_council_sul                   creature 69078
 *   boss_council_marli                 creature 69132
 *   npc_council_living_sand            creature 69153
 *   npc_council_loa_spirit             creatures 69480, 69548
 *   npc_council_twisted_fate           creatures 69740, 69746 (heroic)
 *   npc_council_charge_marker          creature 69453
 *   spell_council_frigid_assault       spell 136903
 *   spell_council_biting_cold          spell 136917
 *   spell_council_biting_cold_aura     spell 136992
 *   spell_council_frostbite            spell 136990
 *   spell_council_frostbite_aura       spell 136922
 *   spell_council_body_heat            spell 137084 (heroic)
 *   spell_council_soul_fragment        spell 137641 (heroic)
 *   spell_council_soul_fragment_pass   spell 137643 (heroic)
 *
 * The fight: four troll elders at once. The spirit of Gara'jal possesses one after the other. The possessed one gets
 * stronger spells and gathers power; when it is full the whole raid is struck every second, harder each time, until the
 * spirit is driven out. That takes a quarter of the elder's health. He keeps a trace of the spirit: more damage, more
 * power the next time. The elders fall one by one and lie there until the last one is beaten.
 *
 * DC deltas vs LoA:
 *   * Gara'jal (69135) leads the fight and carries it for the instance; his soul (69182) rode on the elders as on a
 *     vehicle and is not needed. The loot and the credit lie on Mar'li, whoever falls last.
 *   * Without a player who is no bot every blow on any elder helps to drive the spirit out.
 *   * Biting Cold, Frostbite, Quicksand, Overload and Discharge strike by script. Bots keep no distance, so they take a
 *     small part of their health at most; a bot with Frostbite has one stack, as if friends stood by.
 *   * Quicksand: at most four (10 players) or six (25) at a time, and it does not root bots.
 *   * The Shadowed Loa Spirit kills whom it catches. When its time is up it leaps at its victim, who loses three
 *     quarters of his health then; LoA killed him.
 *   * Heroic: a Soul Fragment goes on by itself, from a bot after the third bite, from a player after the sixth. A
 *     player can hand it on with the extra button before that.
 */

#include "Creature.h"
#include "EventMap.h"
#include "InstanceScript.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "TemporarySummon.h"
#include "../pandaria_script_helpers.h"
#include "throne_of_thunder_dc.h"
#include <array>
#include <cmath>
#include <list>
#include <unordered_map>
#include <unordered_set>

using namespace ThroneOfThunder;
using namespace DCPandariaToT;

namespace
{
enum CouncilSpells
{
    // Gara'jal
    SPELL_POSSESSED                 = 136442,
    SPELL_LINGERING_PRESENCE        = 136467,
    SPELL_DARK_POWER                = 136507,
    SPELL_SOUL_FRAGMENT             = 137641,       // heroic
    SPELL_SHADOWED_SOUL             = 137650,       // heroic

    // Malakk
    SPELL_FRIGID_ASSAULT            = 136904,
    SPELL_FRIGID_ASSAULT_STACK      = 136903,
    SPELL_FRIGID_ASSAULT_STUN       = 136910,
    SPELL_BITING_COLD               = 136917,
    SPELL_BITING_COLD_AURA          = 136992,
    SPELL_BITING_COLD_NEAR          = 136991,
    SPELL_BITING_COLD_VISUAL        = 137579,
    SPELL_FROSTBITE                 = 136990,
    SPELL_FROSTBITE_AURA            = 136922,
    SPELL_FROSTBITE_NEAR            = 136937,
    SPELL_FROSTBITE_SCREEN          = 136926,
    SPELL_BODY_HEAT                 = 137084,       // heroic
    SPELL_CHILLED_TO_THE_BONE       = 137085,       // heroic

    // Kazra'jin
    SPELL_RECKLESS_CHARGE           = 137117,
    SPELL_RECKLESS_CHARGE_HIT       = 137133,
    SPELL_RECKLESS_CHARGE_LANDING   = 137122,
    SPELL_OVERLOAD                  = 137149,
    SPELL_OVERLOAD_DAMAGE           = 137151,
    SPELL_DISCHARGE                 = 137166,       // heroic
    SPELL_DISCHARGE_DAMAGE          = 136935,

    // Sul
    SPELL_SAND_BOLT                 = 136189,
    SPELL_QUICKSAND_FIRST_VISUAL    = 136851,
    SPELL_QUICKSAND_VISUAL          = 137572,
    SPELL_QUICKSAND_DAMAGE          = 136860,
    SPELL_ENSNARED                  = 136878,
    SPELL_ENTRAPPED                 = 136857,
    SPELL_SANDSTORM                 = 136894,
    SPELL_FORTIFIED                 = 136864,

    // Mar'li
    SPELL_WRATH_OF_THE_LOA          = 137344,
    SPELL_WRATH_OF_THE_LOA_DARK     = 137347,
    SPELL_BLESSED_LOA_SPIRIT        = 137203,
    SPELL_BLESSED_VISUAL            = 137181,
    SPELL_BLESSED_GIFT              = 137303,
    SPELL_SHADOWED_LOA_SPIRIT       = 137350,
    SPELL_SHADOWED_VISUAL           = 137271,
    SPELL_SHADOWED_GIFT             = 137390,
    SPELL_MARKED_SOUL               = 137359,
    SPELL_TWISTED_FATE              = 137891,       // heroic
    SPELL_TWISTED_FATE_CLONE_1      = 137950,
    SPELL_TWISTED_FATE_CLONE_2      = 137965,
    SPELL_TWISTED_FATE_DAMAGE       = 137972
};

enum CouncilTexts
{
    TALK_AGGRO                      = 0,
    TALK_POSSESSED                  = 1,
    TALK_SPECIAL                    = 2,

    TALK_MALAKK_SLAY                = 3,
    TALK_MALAKK_DEATH               = 4,
    TALK_MARLI_SLAY                 = 3,
    TALK_MARLI_DEATH                = 4,
    TALK_SUL_QUICKSAND              = 3,
    TALK_SUL_SLAY                   = 4,
    TALK_SUL_DEATH                  = 5,
    TALK_KAZRAJIN_CHARGE            = 3,
    TALK_KAZRAJIN_SLAY              = 4,
    TALK_KAZRAJIN_DEATH             = 5,

    TALK_GARAJAL_INTRO_1            = 1,
    TALK_GARAJAL_INTRO_2            = 2
};

enum CouncilActions
{
    ACTION_ELDER_FALLS              = 50,           // to Gara'jal
    ACTION_POSSESS,                                 // to an elder
    ACTION_RELEASE,
    ACTION_FINISH,
    ACTION_SANDSTORM                                // to the sands
};

enum CouncilData
{
    DATA_IS_FALLEN                  = 1,            // GetData of an elder
    DATA_POWER                      = 2,            // SetData of an elder: his gathered power
    ID_SPIRIT_TARGET                = 1,            // SetGUID of a loa spirit
    ID_OTHER_FATE                   = 2,            // SetGUID of a twisted fate
    ID_CHOSEN_TARGET                = 3             // GetGUID of an elder: whom his spell is meant for
};

enum CouncilMisc
{
    POINT_CHARGE_END                = 5000,
    POINT_SPIRIT_LEAP               = 5050,
    FULL_POWER                      = 100,
    POWER_PER_TICK                  = 3
};

Position const RingCenter           = { 6046.01f, 5403.13f, 136.08f, 1.57f };
float const RingRadius              = 62.0f;
float const TwistedFateAlone        = 100000.0f;    // MoP's scale, each time

// The first round goes in this order.
std::array<uint32, 4> const Elders  = {{ DATA_MALAKK, DATA_MARLI, DATA_KAZRAJIN, DATA_SUL }};

bool IsFightOn(WorldObject const* object)
{
    InstanceScript* instance = object->GetInstanceScript();
    return instance && instance->GetBossState(DATA_COUNCIL_OF_ELDERS) == IN_PROGRESS;
}

Creature* GetGarajal(WorldObject const* object)
{
    InstanceScript* instance = object->GetInstanceScript();
    return instance ? instance->GetCreature(DATA_COUNCIL_OF_ELDERS) : nullptr;
}

// An elder who still fights.
Creature* GetElder(InstanceScript* instance, uint32 type)
{
    Creature* elder = instance->GetCreature(type);
    return elder && elder->IsAlive() && elder->IsAIEnabled && !elder->AI()->GetData(DATA_IS_FALLEN) ? elder : nullptr;
}

Player* PickInRing(Creature* creature, std::function<bool(Player*)> const& condition = nullptr)
{
    return PickFighter(creature->GetMap(), RingCenter, RingRadius, condition);
}
}

struct boss_council_garajal : public BossAI
{
    boss_council_garajal(Creature* creature) : BossAI(creature, DATA_COUNCIL_OF_ELDERS) { }

    void Reset() override
    {
        _events.Reset();
        _running = false;
        _possessed = 0;
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatMovement(false);
        me->SetImmuneToAll(true);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        if (instance->IsBossDone(DATA_COUNCIL_OF_ELDERS))
        {
            // The raid has beaten his council before the instance was loaded again.
            me->SetVisible(false);
            return;
        }

        _Reset();
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_START_INTRO:
                if (instance->GetData(DATA_COUNCIL_INTRO) != DONE)
                {
                    instance->SetData(DATA_COUNCIL_INTRO, DONE);
                    DCPandaria::SayIfText(me, TALK_GARAJAL_INTRO_1);
                    DCPandaria::SayIfText(me, TALK_GARAJAL_INTRO_2, nullptr, 8200ms);
                }
                break;
            case ACTION_ENCOUNTER_START:
                Start();
                break;
            case ACTION_ENCOUNTER_RESET:
                Fail();
                break;
            case ACTION_ELDER_FALLS:
                if (_running)
                    _events.RescheduleEvent(EVENT_COUNT_FALLEN, 1ms);
                break;
            default:
                break;
        }
    }

    // An elder has taken damage.
    void SetData(uint32 type, uint32 damage) override
    {
        if (!_running || !_possessed || (type != _possessed && _hasHuman))
            return;

        _damage += damage;
        Creature* elder = GetElder(instance, _possessed);
        if (elder && _damage >= elder->GetMaxHealth() / 4 && CountStanding() > 1)
        {
            _damage = 0;
            _events.RescheduleEvent(EVENT_LEAVE, 1ms);
        }
    }

    void UpdateAI(uint32 diff) override
    {
        if (!_running)
            return;

        _events.Update(diff);
        while (uint32 eventId = _events.ExecuteEvent())
        {
            ExecuteCouncilEvent(eventId);
            if (!_running)
                return;
        }
    }

private:
    enum Events
    {
        EVENT_CHECK_RING            = 1,
        EVENT_COUNT_FALLEN,
        EVENT_POSSESS,
        EVENT_LEAVE,
        EVENT_GATHER,
        EVENT_DARK_POWER
    };

    void ExecuteCouncilEvent(uint32 eventId)
    {
        switch (eventId)
        {
            case EVENT_CHECK_RING:
                if (IsWipe(me->GetMap(), RingCenter, RingRadius))
                {
                    Fail();
                    return;
                }

                _hasHuman = HasHuman(me->GetMap(), RingCenter, RingRadius);
                _events.Repeat(2s);
                break;
            case EVENT_COUNT_FALLEN:
                if (!CountStanding())
                    Win();
                else if (_possessed && !GetElder(instance, _possessed))
                {
                    // The spirit goes on without leaving a trace.
                    _possessed = 0;
                    _events.CancelEvent(EVENT_GATHER);
                    _events.CancelEvent(EVENT_DARK_POWER);
                    _events.CancelEvent(EVENT_LEAVE);
                    _events.RescheduleEvent(EVENT_POSSESS, 500ms);
                }
                break;
            case EVENT_POSSESS:
                Possess();
                break;
            case EVENT_LEAVE:
                Leave();
                break;
            case EVENT_GATHER:
                Gather();
                break;
            case EVENT_DARK_POWER:
                StrikeAll();
                _events.Repeat(1s);
                break;
            default:
                break;
        }
    }

    uint32 CountStanding() const
    {
        uint32 count = 0;
        for (uint32 type : Elders)
            if (GetElder(instance, type))
                ++count;

        return count;
    }

    void Start()
    {
        if (_running || instance->IsBossDone(DATA_COUNCIL_OF_ELDERS))
            return;

        if (!instance->CheckRequiredBosses(DATA_COUNCIL_OF_ELDERS))
        {
            _running = true;
            Fail();
            return;
        }

        _running = true;
        _possessed = 0;
        _last = 0;
        _round = 0;
        _fragments = 0;
        _damage = 0;
        _hasHuman = HasHuman(me->GetMap(), RingCenter, RingRadius);
        _events.Reset();
        _events.ScheduleEvent(EVENT_CHECK_RING, 2s);
        _events.ScheduleEvent(EVENT_POSSESS, 3s);
        me->setActive(true);
        instance->SetBossState(DATA_COUNCIL_OF_ELDERS, IN_PROGRESS);
        for (uint32 type : Elders)
            if (Creature* elder = GetElder(instance, type))
                if (!elder->IsEngaged())
                    DoZoneInCombat(elder);
    }

    void Fail()
    {
        if (!_running)
            return;

        // First, because every elder who evades reports back here.
        _running = false;
        _possessed = 0;
        _events.Reset();
        instance->SetBossState(DATA_COUNCIL_OF_ELDERS, NOT_STARTED);
        ClearPlayers();
        for (uint32 type : Elders)
            if (Creature* elder = instance->GetCreature(type))
            {
                if (!elder->IsAlive())
                    elder->Respawn(true);
                else if (elder->IsAIEnabled)
                    elder->AI()->EnterEvadeMode();
            }

        summons.DespawnAll();
        me->setActive(false);
    }

    void Win()
    {
        _running = false;
        _possessed = 0;
        _events.Reset();
        summons.DespawnAll();
        ClearPlayers();
        for (uint32 type : Elders)
            if (Creature* elder = instance->GetCreature(type))
                if (elder->IsAlive())
                {
                    elder->AI()->DoAction(ACTION_FINISH);
                    KillForPlayers(elder, &RingCenter, RingRadius);
                }

        instance->SetBossState(DATA_COUNCIL_OF_ELDERS, DONE);
        me->setActive(false);
        me->SetVisible(false);
    }

    // The first round in a fixed order, then anybody but the last one.
    void Possess()
    {
        std::vector<uint32> standing;
        for (uint32 type : Elders)
            if (GetElder(instance, type))
                standing.push_back(type);

        if (standing.empty())
            return;

        uint32 next = 0;
        while (_round < Elders.size() && !next)
        {
            uint32 const type = Elders[_round++];
            if (GetElder(instance, type))
                next = type;
        }

        if (!next)
        {
            if (standing.size() > 1)
                standing.erase(std::remove(standing.begin(), standing.end(), _last), standing.end());

            next = standing[urand(0, uint32(standing.size()) - 1)];
        }

        Creature* elder = GetElder(instance, next);
        _possessed = next;
        _last = next;
        _damage = 0;
        _strikes = 0;
        me->CastSpell(elder, SPELL_POSSESSED, true);
        elder->AI()->DoAction(ACTION_POSSESS);
        _events.RescheduleEvent(EVENT_GATHER, PowerInterval(elder));
    }

    void Leave()
    {
        Creature* elder = GetElder(instance, _possessed);
        if (!elder)
            return;

        _events.CancelEvent(EVENT_GATHER);
        _events.CancelEvent(EVENT_DARK_POWER);
        _possessed = 0;
        RemoveAuraFor(elder, SPELL_POSSESSED);
        me->AddAura(SpellFor(me, SPELL_LINGERING_PRESENCE), elder);
        elder->AI()->DoAction(ACTION_RELEASE);

        // Heroic: every time with 25 players, every second time with 10.
        if (IsHeroic() && (Is25ManRaid() || _fragments++ % 2 == 0))
            LeaveFragment();

        _events.RescheduleEvent(EVENT_POSSESS, 500ms);
    }

    void LeaveFragment()
    {
        uint32 carried = 0;
        for (Player* player : GetFighters(me->GetMap(), RingCenter, RingRadius))
            if (HasAuraFor(player, SPELL_SOUL_FRAGMENT))
                ++carried;

        if (carried >= (Is25ManRaid() ? 5u : 2u))
            return;

        if (Player* target = PickInRing(me, [](Player* player)
            { return !IsTank(player) && !HasAuraFor(player, SPELL_SOUL_FRAGMENT); }))
            target->CastSpell(target, SPELL_SOUL_FRAGMENT, true);
    }

    static Milliseconds PowerInterval(Creature* elder)
    {
        Aura* trace = GetAuraFor(elder, SPELL_LINGERING_PRESENCE);
        uint32 const traces = trace ? std::min<uint32>(trace->GetStackAmount(), 5) : 0;
        return Milliseconds(2000 - 200 * traces);
    }

    void Gather()
    {
        Creature* elder = GetElder(instance, _possessed);
        if (!elder)
            return;

        uint32 const power = elder->GetPower(POWER_ENERGY) + POWER_PER_TICK;
        elder->AI()->SetData(DATA_POWER, power);
        if (power < FULL_POWER)
            _events.Repeat(PowerInterval(elder));
        else
            _events.RescheduleEvent(EVENT_DARK_POWER, 1s);
    }

    void StrikeAll()
    {
        if (Creature* elder = GetElder(instance, _possessed))
        {
            int32 const damage = int32(ValueOf(elder, SPELL_DARK_POWER) * std::pow(1.1f, float(_strikes++)));
            elder->CastCustomSpell(SPELL_DARK_POWER, SPELLVALUE_BASE_POINT0, damage, elder, true);
        }
    }

    void ClearPlayers()
    {
        for (uint32 spellId : { SPELL_SOUL_FRAGMENT, SPELL_SHADOWED_SOUL, SPELL_FRIGID_ASSAULT_STACK,
            SPELL_FRIGID_ASSAULT_STUN, SPELL_BITING_COLD_AURA, SPELL_BITING_COLD_VISUAL, SPELL_FROSTBITE_AURA,
            SPELL_FROSTBITE_SCREEN, SPELL_BODY_HEAT, SPELL_CHILLED_TO_THE_BONE, SPELL_ENSNARED, SPELL_ENTRAPPED,
            SPELL_MARKED_SOUL })
            RemoveAuraFromPlayers(me, spellId);
    }

    EventMap _events;
    bool _running = false;
    bool _hasHuman = true;
    uint32 _possessed = 0;                  // DATA_ number of the elder
    uint32 _last = 0;
    uint32 _damage = 0;                     // done to him since the spirit has come
    uint32 _strikes = 0;                    // of the Dark Power
    uint32 _fragments = 0;
    std::size_t _round = 0;
};

// What the four elders have in common. They fall, but do not die before all four are beaten.
struct CouncilElderAI : public ScriptedAI
{
    CouncilElderAI(Creature* creature, uint32 type, uint8 slayText, uint8 deathText) : ScriptedAI(creature),
        _instance(creature->GetInstanceScript()), _type(type), _slayText(slayText), _deathText(deathText) { }

    bool CanRespawn() override
    {
        return !_instance || !_instance->IsBossDone(DATA_COUNCIL_OF_ELDERS);
    }

    void Reset() override
    {
        events.Reset();
        _falls = false;
        _fallen = false;
        _isPossessed = false;
        _chosenGuid.Clear();
        me->SetReactState(REACT_AGGRESSIVE);
        me->SetStandState(UNIT_STAND_STATE_STAND);
        me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
        me->SetRegeneratingHealth(true);
        me->SetFullHealth();
        me->SetRegeneratingPower(false);
        me->setPowerType(POWER_ENERGY);
        me->SetMaxPower(POWER_ENERGY, FULL_POWER);
        me->SetPower(POWER_ENERGY, 0);
        if (_instance)
            _instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        SendAction(GetGarajal(me), ACTION_ENCOUNTER_START);
        if (!me->IsEngaged() || !IsFightOn(me))
            return;

        _instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        DCPandaria::SayIfText(me, TALK_AGGRO);
        events.Reset();
        ScheduleFight();
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        // Gara'jal ends the fight for all of them; until then nobody goes home alone.
        if (IsFightOn(me))
        {
            if (_fallen)
                return;

            if (Player* target = PickInRing(me))
            {
                DoZoneInCombat();
                AttackStart(target);
                return;
            }

            SendAction(GetGarajal(me), ACTION_ENCOUNTER_RESET);
            return;
        }

        me->SetRegeneratingHealth(true);
        ScriptedAI::EnterEvadeMode(why);
    }

    void JustSummoned(Creature* summon) override
    {
        if (Creature* garajal = GetGarajal(me))
            garajal->AI()->JustSummoned(summon);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/) override
    {
        if (_finished)
            return;

        if (_falls || _fallen)
        {
            damage = 0;
            return;
        }

        if (!IsFightOn(me))
            return;

        if (Creature* garajal = GetGarajal(me))
            garajal->AI()->SetData(_type, damage);

        if (damage >= me->GetHealth())
        {
            // The rest in UpdateAI: the blow may come from an aura that would be taken off here.
            damage = me->GetHealth() - 1;
            _falls = true;
        }
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_POSSESS:
                _isPossessed = true;
                DCPandaria::SayIfText(me, TALK_POSSESSED);
                events.Reset();
                ScheduleFight();
                break;
            case ACTION_RELEASE:
                _isPossessed = false;
                me->SetPower(POWER_ENERGY, 0);
                events.Reset();
                ScheduleFight();
                break;
            case ACTION_FINISH:
                _finished = true;
                me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                break;
            default:
                break;
        }
    }

    uint32 GetData(uint32 type) const override
    {
        return type == DATA_IS_FALLEN && (_falls || _fallen) ? 1 : 0;
    }

    void SetData(uint32 type, uint32 data) override
    {
        if (type == DATA_POWER)
            me->SetPower(POWER_ENERGY, std::min<uint32>(data, FULL_POWER));
    }

    ObjectGuid GetGUID(int32 id) const override
    {
        return id == ID_CHOSEN_TARGET ? _chosenGuid : ObjectGuid::Empty;
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            DCPandaria::SayIfText(me, _slayText);
    }

    void UpdateAI(uint32 diff) override
    {
        if (_falls && !_fallen)
        {
            Fall();
            return;
        }

        if (_fallen || !UpdateVictim())
            return;

        events.Update(diff);
        UpdateAlways(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            ExecuteElderEvent(eventId);
            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

protected:
    // Called at the start and whenever the spirit comes or goes; the events are empty then.
    virtual void ScheduleFight() = 0;
    virtual void ExecuteElderEvent(uint32 eventId) = 0;
    virtual void UpdateAlways(uint32 /*diff*/) { }
    virtual void HasFallen() { }

    void Fall()
    {
        _fallen = true;
        _isPossessed = false;
        events.Reset();
        DCPandaria::SayIfText(me, _deathText);
        me->InterruptNonMeleeSpells(true);
        me->RemoveAllAuras();
        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        me->CombatStop(true);
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MoveIdle();
        me->SetRegeneratingHealth(false);
        me->SetHealth(1);
        me->SetPower(POWER_ENERGY, 0);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
        me->SetStandState(UNIT_STAND_STATE_DEAD);
        HasFallen();
        if (_instance)
            _instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);

        SendAction(GetGarajal(me), ACTION_ELDER_FALLS);
    }

    InstanceScript* _instance;
    ObjectGuid _chosenGuid;
    bool _isPossessed = false;

private:
    uint32 _type;
    uint8 _slayText;
    uint8 _deathText;
    bool _falls = false;
    bool _fallen = false;
    bool _finished = false;
};

struct boss_council_malakk : public CouncilElderAI
{
    boss_council_malakk(Creature* creature) :
        CouncilElderAI(creature, DATA_MALAKK, TALK_MALAKK_SLAY, TALK_MALAKK_DEATH) { }

protected:
    enum Events
    {
        EVENT_FRIGID_ASSAULT        = 1,
        EVENT_COLD
    };

    void ScheduleFight() override
    {
        events.ScheduleEvent(EVENT_FRIGID_ASSAULT, 10s);
        events.ScheduleEvent(EVENT_COLD, 15s);
    }

    void ExecuteElderEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_FRIGID_ASSAULT:
                DoCastSelf(SPELL_FRIGID_ASSAULT);
                events.Repeat(30s);
                break;
            case EVENT_COLD:
                CastCold();
                events.Repeat(Is25ManRaid() ? 25s : 45s);
                break;
            default:
                break;
        }
    }

private:
    // Biting Cold on anybody; Frostbite, while the spirit is in him, on somebody who stands off.
    void CastCold()
    {
        Player* target = nullptr;
        if (_isPossessed)
            target = PickInRing(me, [this](Player* player)
                { return !IsTank(player) && player->GetExactDist2d(me) > 10.0f; });

        if (!target)
            target = PickFarFighter(me, RingCenter, RingRadius);

        if (!target)
            return;

        _chosenGuid = target->GetGUID();
        if (_isPossessed)
            DCPandaria::SayIfText(me, TALK_SPECIAL);

        DoCastSelf(_isPossessed ? SPELL_FROSTBITE : SPELL_BITING_COLD);
    }
};

struct boss_council_kazrajin : public CouncilElderAI
{
    boss_council_kazrajin(Creature* creature) :
        CouncilElderAI(creature, DATA_KAZRAJIN, TALK_KAZRAJIN_SLAY, TALK_KAZRAJIN_DEATH)
    {
        // He stands still and only moves in his charges.
        me->SetCombatMovement(false);
    }

    void Reset() override
    {
        CouncilElderAI::Reset();
        StopCharge();
        _payBack.clear();
        _taken = 0;
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType type, SpellSchoolMask school) override
    {
        CouncilElderAI::DamageTaken(attacker, damage, type, school);
        if (!damage || !attacker || !me->HasUnitState(UNIT_STATE_CASTING))
            return;

        _taken += damage;
        if (Player* player = attacker->GetCharmerOrOwnerPlayerOrPlayerItself())
            _payBack[player->GetGUID()] += damage;
    }

    void MovementInform(uint32 /*type*/, uint32 pointId) override
    {
        if (pointId == POINT_CHARGE_END && _charging)
            events.RescheduleEvent(EVENT_LAND, 1ms);
    }

protected:
    enum Events
    {
        EVENT_AIM                   = 1,
        EVENT_CHARGE,
        EVENT_LAND,
        EVENT_LIGHTNING
    };

    void ScheduleFight() override
    {
        // A charge that is on its way comes to its end.
        if (_charging)
            events.ScheduleEvent(EVENT_LAND, 3s);
        else
            events.ScheduleEvent(EVENT_AIM, 3s, 4s);
    }

    void UpdateAlways(uint32 diff) override
    {
        _pulse += diff;
        if (_charging && _pulse >= 200)
        {
            _pulse = 0;
            StrikeOnTheWay();
        }
        else if (!_charging && _pulse >= 1000)
        {
            _pulse = 0;
            PayBack();
        }
    }

    void ExecuteElderEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_AIM:
                Aim();
                break;
            case EVENT_CHARGE:
                Charge();
                break;
            case EVENT_LAND:
                StopCharge();
                me->RemoveAurasDueToSpell(SPELL_RECKLESS_CHARGE);
                DoCastSelf(SPELL_RECKLESS_CHARGE_LANDING, true);
                if (_isPossessed)
                    events.ScheduleEvent(EVENT_LIGHTNING, 500ms);

                events.ScheduleEvent(EVENT_AIM, 2s, 4s);
                break;
            case EVENT_LIGHTNING:
                DCPandaria::SayIfText(me, TALK_SPECIAL);
                _payBack.clear();
                _taken = 0;
                DoCastSelf(IsHeroic() ? SPELL_DISCHARGE : SPELL_OVERLOAD);
                break;
            default:
                break;
        }
    }

    void HasFallen() override
    {
        StopCharge();
    }

private:
    void Aim()
    {
        // The one farthest away, if possible no tank.
        Player* goal = nullptr;
        float farthest = 0.0f;
        for (Player* player : GetFighters(me->GetMap(), RingCenter, RingRadius))
        {
            float const dist = me->GetExactDist2d(player) * (IsTank(player) ? 0.1f : 1.0f);
            if (!goal || dist > farthest)
            {
                goal = player;
                farthest = dist;
            }
        }

        if (!goal)
        {
            events.RescheduleEvent(EVENT_AIM, 2s);
            return;
        }

        float const dist = std::max(1.0f, me->GetExactDist2d(goal) - 3.0f);
        _goal = PointFrom(me->GetPosition(), dist, me->GetAngle(goal));
        _goal.m_positionZ = goal->GetPositionZ();
        FaceNow(me, _goal.GetOrientation());
        me->SummonCreature(NPC_RECKLESS_CHARGE, _goal, TEMPSUMMON_TIMED_DESPAWN, 4000);
        events.ScheduleEvent(EVENT_CHARGE, 2s);
    }

    void Charge()
    {
        _charging = true;
        _pulse = 0;
        _struck.clear();
        if (roll_chance_i(50))
            DCPandaria::SayIfText(me, TALK_KAZRAJIN_CHARGE);

        DoCastSelf(SPELL_RECKLESS_CHARGE, true);
        me->GetMotionMaster()->MoveCharge(_goal.GetPositionX(), _goal.GetPositionY(), _goal.GetPositionZ(), 42.0f,
            POINT_CHARGE_END);
        events.ScheduleEvent(EVENT_LAND, 4s);
    }

    void StopCharge()
    {
        _charging = false;
        _pulse = 0;
        _struck.clear();
        events.CancelEvent(EVENT_LAND);
    }

    void StrikeOnTheWay()
    {
        for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), 4.0f))
            if (_struck.insert(player->GetGUID()).second)
                StrikeSparing(me, player, SPELL_RECKLESS_CHARGE_HIT);
    }

    void PayBack()
    {
        bool const overload = HasAuraFor(me, SPELL_OVERLOAD);
        bool const discharge = HasAuraFor(me, SPELL_DISCHARGE);
        if (overload)
        {
            // To each what he has done himself.
            for (auto const& [guid, damage] : _payBack)
                if (Player* player = ObjectAccessor::GetPlayer(*me, guid))
                    if (player->IsAlive())
                        StrikeFor(me, player, SPELL_OVERLOAD_DAMAGE, SpareBot(player,
                            int32(std::min<uint64>(CalculatePct(damage, 40), 10000000)), 5));
        }
        else if (discharge && _taken)
        {
            // To everybody a part of all of it.
            int32 const damage = int32(std::min<uint64>(CalculatePct(_taken, Is25ManRaid() ? 3 : 8), 10000000));
            for (Player* player : GetFighters(me->GetMap(), RingCenter, RingRadius))
                StrikeFor(me, player, SPELL_DISCHARGE_DAMAGE, SpareBot(player, damage, 10));
        }

        _payBack.clear();
        _taken = 0;
    }

    Position _goal;
    GuidUnorderedSet _struck;
    std::unordered_map<ObjectGuid, uint64> _payBack;
    uint64 _taken = 0;
    uint32 _pulse = 0;
    bool _charging = false;
};

struct boss_council_sul : public CouncilElderAI
{
    boss_council_sul(Creature* creature) : CouncilElderAI(creature, DATA_SUL, TALK_SUL_SLAY, TALK_SUL_DEATH) { }

    void AttackStart(Unit* target) override
    {
        AttackStartCaster(target, 40.0f);
    }

protected:
    enum Events
    {
        EVENT_SAND_BOLT             = 1,
        EVENT_QUICKSAND,
        EVENT_SANDSTORM
    };

    void ScheduleFight() override
    {
        events.ScheduleEvent(EVENT_SAND_BOLT, 5s);
        events.ScheduleEvent(EVENT_QUICKSAND, _isPossessed ? 7s : 10s);
        if (_isPossessed)
            events.ScheduleEvent(EVENT_SANDSTORM, 10s);
    }

    void ExecuteElderEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_SAND_BOLT:
                if (Player* target = PickFarFighter(me, RingCenter, RingRadius))
                    DoCast(target, SPELL_SAND_BOLT);

                events.Repeat(2500ms);
                break;
            case EVENT_QUICKSAND:
                CallQuicksand();
                events.Repeat(20s, 25s);
                break;
            case EVENT_SANDSTORM:
                DCPandaria::SayIfText(me, TALK_SPECIAL);
                DoCastSelf(SPELL_SANDSTORM);
                events.Repeat(40s);
                break;
            default:
                break;
        }
    }

    void UpdateAlways(uint32 /*diff*/) override
    {
        // The storm is a channel; the sands rise as soon as it blows.
        bool const storm = HasAuraFor(me, SPELL_SANDSTORM);
        if (storm && !_storm)
            for (Creature* sand : GetSands())
                SendAction(sand, ACTION_SANDSTORM);

        _storm = storm;
    }

private:
    std::list<Creature*> GetSands() const
    {
        std::list<Creature*> sands;
        me->GetCreatureListWithEntryInGrid(sands, NPC_LIVING_SAND, 150.0f);
        return sands;
    }

    void CallQuicksand()
    {
        if (GetSands().size() >= (Is25ManRaid() ? 6u : 4u))
            return;

        Player* target = PickInRing(me, [this](Player* player) { return player->GetExactDist2d(me) >= 15.0f; });
        if (!target)
            target = PickInRing(me);

        if (!target)
            return;

        DCPandaria::SayIfText(me, TALK_SUL_QUICKSAND);
        me->SummonCreature(NPC_LIVING_SAND, target->GetPosition());
    }

    bool _storm = false;
};

struct boss_council_marli : public CouncilElderAI
{
    boss_council_marli(Creature* creature) :
        CouncilElderAI(creature, DATA_MARLI, TALK_MARLI_SLAY, TALK_MARLI_DEATH) { }

    void AttackStart(Unit* target) override
    {
        AttackStartCaster(target, 40.0f);
    }

protected:
    enum Events
    {
        EVENT_WRATH                 = 1,
        EVENT_BLESSED_SPIRIT,
        EVENT_SHADOWED_SPIRIT,
        EVENT_TWISTED_FATE,
        EVENT_SPIRIT_COMES,
        EVENT_FATES_COME
    };

    void ScheduleFight() override
    {
        events.ScheduleEvent(EVENT_WRATH, 5s);
        if (!_isPossessed)
            events.ScheduleEvent(EVENT_BLESSED_SPIRIT, 25s);
        else if (IsHeroic())
            events.ScheduleEvent(EVENT_TWISTED_FATE, 25s);
        else
            events.ScheduleEvent(EVENT_SHADOWED_SPIRIT, 20s);
    }

    void ExecuteElderEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_WRATH:
                DoCastVictim(_isPossessed ? SPELL_WRATH_OF_THE_LOA_DARK : SPELL_WRATH_OF_THE_LOA);
                events.Repeat(2500ms);
                break;
            case EVENT_BLESSED_SPIRIT:
                // Only while there is another elder it could heal.
                if (!HasCompany())
                    break;

                DoCastSelf(SPELL_BLESSED_LOA_SPIRIT);
                events.ScheduleEvent(EVENT_SPIRIT_COMES, 2100ms);
                events.Repeat(20s, 28s);
                break;
            case EVENT_SHADOWED_SPIRIT:
                DCPandaria::SayIfText(me, TALK_SPECIAL);
                DoCastSelf(SPELL_SHADOWED_LOA_SPIRIT);
                events.ScheduleEvent(EVENT_SPIRIT_COMES, 2100ms);
                events.Repeat(20s, 25s);
                break;
            case EVENT_TWISTED_FATE:
                DCPandaria::SayIfText(me, TALK_SPECIAL);
                DoCastSelf(SPELL_TWISTED_FATE);
                events.ScheduleEvent(EVENT_FATES_COME, 2100ms);
                events.Repeat(30s);
                break;
            case EVENT_SPIRIT_COMES:
                CallSpirit();
                break;
            case EVENT_FATES_COME:
                CallFates();
                break;
            default:
                break;
        }
    }

private:
    bool HasCompany() const
    {
        for (uint32 type : { DATA_MALAKK, DATA_KAZRAJIN, DATA_SUL })
            if (GetElder(_instance, type))
                return true;

        return false;
    }

    void CallSpirit()
    {
        ObjectGuid targetGuid;
        if (_isPossessed)
        {
            if (Player* target = PickFarFighter(me, RingCenter, RingRadius))
                targetGuid = target->GetGUID();
        }
        else
        {
            // The one who is worst off
            float lowest = 101.0f;
            for (uint32 type : { DATA_MALAKK, DATA_KAZRAJIN, DATA_SUL })
                if (Creature* elder = GetElder(_instance, type))
                    if (elder->GetHealthPct() < lowest)
                    {
                        lowest = elder->GetHealthPct();
                        targetGuid = elder->GetGUID();
                    }
        }

        if (!targetGuid)
            return;

        Position const place = PointFrom(me->GetPosition(), 5.0f, me->GetOrientation());
        if (Creature* spirit = me->SummonCreature(_isPossessed ? NPC_SHADOWED_LOA_SPIRIT : NPC_BLESSED_LOA_SPIRIT,
            place, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 3000))
            spirit->AI()->SetGUID(targetGuid, ID_SPIRIT_TARGET);
    }

    // Two likenesses, of two players who stand far from each other.
    void CallFates()
    {
        if (me->FindNearestCreature(NPC_TWISTED_FATE_1, 150.0f) || me->FindNearestCreature(NPC_TWISTED_FATE_2, 150.0f))
            return;

        Player* first = PickFarFighter(me, RingCenter, RingRadius);
        if (!first)
            return;

        Player* second = nullptr;
        for (Player* player : GetFighters(me->GetMap(), RingCenter, RingRadius))
            if (player != first && (!second || first->GetExactDist2d(player) > first->GetExactDist2d(second)))
                second = player;

        if (!second)
            return;

        Creature* fate = me->SummonCreature(NPC_TWISTED_FATE_1, first->GetPosition(), TEMPSUMMON_CORPSE_TIMED_DESPAWN,
            3000);
        Creature* other = me->SummonCreature(NPC_TWISTED_FATE_2, second->GetPosition(),
            TEMPSUMMON_CORPSE_TIMED_DESPAWN, 3000);
        if (!fate || !other)
            return;

        first->CastSpell(fate, SPELL_TWISTED_FATE_CLONE_1, true);
        second->CastSpell(other, SPELL_TWISTED_FATE_CLONE_2, true);
        fate->AI()->SetGUID(other->GetGUID(), ID_OTHER_FATE);
        other->AI()->SetGUID(fate->GetGUID(), ID_OTHER_FATE);
    }
};

// Quicksand, until a sandstorm makes a creature of it. Beaten it turns into quicksand again.
struct npc_council_living_sand : public ScriptedAI
{
    npc_council_living_sand(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        BecomeQuicksand(SPELL_QUICKSAND_FIRST_VISUAL);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override
    {
        if (_isSand)
            return;

        if (IsFightOn(me))
            if (Player* target = PickInRing(me))
            {
                AttackStart(target);
                return;
            }

        me->DespawnOrUnsummon(1s);
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_SANDSTORM)
            return;

        if (!_isSand)
            DoCastSelf(SPELL_FORTIFIED, true);
        else if (!_events.HasTimeUntilEvent(EVENT_RISE))
            _events.ScheduleEvent(EVENT_RISE, 4s);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/) override
    {
        if (_isSand || _sinks)
            damage = 0;
        else if (damage >= me->GetHealth())
        {
            damage = me->GetHealth() - 1;
            _sinks = true;
        }
    }

    void UpdateAI(uint32 diff) override
    {
        if (_sinks)
            BecomeQuicksand(SPELL_QUICKSAND_VISUAL);

        _events.Update(diff);
        switch (_events.ExecuteEvent())
        {
            case EVENT_SUCK_IN:
                SuckIn();
                _events.Repeat(1s);
                break;
            case EVENT_RISE:
                Rise();
                break;
            default:
                break;
        }

        if (_isSand || !UpdateVictim())
            return;

        DoMeleeAttackIfReady();
    }

private:
    enum Events
    {
        EVENT_SUCK_IN = 1,
        EVENT_RISE
    };

    void BecomeQuicksand(uint32 visual)
    {
        _isSand = true;
        _sinks = false;
        me->RemoveAllAuras();
        me->CombatStop(true);
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MoveIdle();
        me->SetFullHealth();
        DoCastSelf(visual, true);
        _events.Reset();
        _events.ScheduleEvent(EVENT_SUCK_IN, 1500ms);
    }

    void Rise()
    {
        _isSand = false;
        _events.Reset();
        me->RemoveAurasDueToSpell(SPELL_QUICKSAND_FIRST_VISUAL);
        me->RemoveAurasDueToSpell(SPELL_QUICKSAND_VISUAL);
        me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
        me->SetReactState(REACT_AGGRESSIVE);
        DoZoneInCombat();
        if (Player* target = PickInRing(me))
            AttackStart(target);
    }

    void SuckIn()
    {
        if (!IsFightOn(me))
        {
            me->DespawnOrUnsummon();
            return;
        }

        for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), 7.4f))
        {
            StrikeSparing(me, player, SPELL_QUICKSAND_DAMAGE, 3);
            if (IsBot(player) || !player->IsAlive() || HasAuraFor(player, SPELL_ENTRAPPED))
                continue;

            Aura* ensnared = me->AddAura(SPELL_ENSNARED, player);
            if (ensnared && ensnared->GetStackAmount() >= 5)
            {
                ensnared->Remove();
                me->AddAura(SPELL_ENTRAPPED, player);
            }
        }
    }

    EventMap _events;
    bool _isSand = true;
    bool _sinks = false;
};

// 69480 - Blessed Loa Spirit goes to the weakest elder, 69548 - Shadowed Loa Spirit to a player
struct npc_council_loa_spirit : public ScriptedAI
{
    npc_council_loa_spirit(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatMovement(false);
        for (uint32 mechanic : { MECHANIC_ROOT, MECHANIC_FREEZE, MECHANIC_POLYMORPH, MECHANIC_HORROR, MECHANIC_SAPPED,
            MECHANIC_CHARM, MECHANIC_DISORIENTED })
            me->ApplySpellImmune(0, IMMUNITY_MECHANIC, mechanic, true);

        me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_KNOCK_BACK, true);
    }

    void SetGUID(ObjectGuid const& guid, int32 id) override
    {
        if (id != ID_SPIRIT_TARGET)
            return;

        _targetGuid = guid;
        _isShadow = me->GetEntry() == NPC_SHADOWED_LOA_SPIRIT;
        me->SetSpeed(MOVE_RUN, 0.85f);
        DoCastSelf(_isShadow ? SPELL_SHADOWED_VISUAL : SPELL_BLESSED_VISUAL, true);
        if (Player* target = ObjectAccessor::GetPlayer(*me, guid))
            me->AddAura(SPELL_MARKED_SOUL, target);

        DoZoneInCombat();
        _events.ScheduleEvent(EVENT_FOLLOW, 500ms);
        _events.ScheduleEvent(EVENT_LEAP, 20s);
        _events.ScheduleEvent(EVENT_TOO_LATE, 26s);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void MovementInform(uint32 type, uint32 pointId) override
    {
        if (type == EFFECT_MOTION_TYPE && pointId == POINT_SPIRIT_LEAP)
            _events.RescheduleEvent(EVENT_TOO_LATE, 1ms);
    }

    void JustDied(Unit* /*killer*/) override
    {
        Unmark();
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);
        uint32 const eventId = _events.ExecuteEvent();
        if (!eventId || !_targetGuid)
            return;

        Unit* target = ObjectAccessor::GetUnit(*me, _targetGuid);
        if (!IsFightOn(me) || !target || !target->IsAlive()
            || (target->IsCreature() && target->ToCreature()->AI()->GetData(DATA_IS_FALLEN)))
        {
            Unmark();
            me->DespawnOrUnsummon();
            return;
        }

        switch (eventId)
        {
            case EVENT_FOLLOW:
                if (me->GetExactDist2d(target) <= 5.0f)
                {
                    Give(target, false);
                    return;
                }

                me->GetMotionMaster()->MovePoint(0, target->GetPosition());
                _events.Repeat(500ms);
                break;
            case EVENT_LEAP:
                _events.CancelEvent(EVENT_FOLLOW);
                me->GetMotionMaster()->Clear();
                me->GetMotionMaster()->MoveJump(target->GetPosition(), 30.0f, 15.0f, POINT_SPIRIT_LEAP);
                break;
            case EVENT_TOO_LATE:
                Give(target, true);
                break;
            default:
                break;
        }
    }

private:
    enum Events
    {
        EVENT_FOLLOW = 1,
        EVENT_LEAP,
        EVENT_TOO_LATE
    };

    void Give(Unit* target, bool byLeap)
    {
        if (_isShadow)
        {
            int32 damage = SpareBot(target, ValueOf(me, SPELL_SHADOWED_GIFT), 60);
            if (byLeap)
                damage = std::min<int32>(damage, int32(target->CountPctFromMaxHealth(75)));

            StrikeFor(me, target, SPELL_SHADOWED_GIFT, damage);
        }
        else
            DoCast(target, SPELL_BLESSED_GIFT, true);

        Unmark();
        _targetGuid.Clear();
        me->DespawnOrUnsummon(500ms);
    }

    void Unmark()
    {
        if (Player* player = ObjectAccessor::GetPlayer(*me, _targetGuid))
            player->RemoveAurasDueToSpell(SPELL_MARKED_SOUL, me->GetGUID());
    }

    EventMap _events;
    ObjectGuid _targetGuid;
    bool _isShadow = false;
};

// Heroic: two likenesses walk towards each other. The closer they are the more it hurts; so does one alone.
struct npc_council_twisted_fate : public ScriptedAI
{
    npc_council_twisted_fate(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatMovement(false);
    }

    void SetGUID(ObjectGuid const& guid, int32 id) override
    {
        if (id != ID_OTHER_FATE)
            return;

        _otherGuid = guid;
        me->SetWalk(true);
        DoZoneInCombat();
        if (Creature* other = ObjectAccessor::GetCreature(*me, guid))
            me->GetMotionMaster()->MoveFollow(other, 0.5f, 0.0f);

        _events.ScheduleEvent(1, 3s);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);
        if (!_events.ExecuteEvent())
            return;

        if (!IsFightOn(me))
        {
            me->DespawnOrUnsummon();
            return;
        }

        int32 damage = Scaled(TwistedFateAlone);
        Creature* other = ObjectAccessor::GetCreature(*me, _otherGuid);
        if (other && other->IsAlive())
        {
            // A fifth is left from 30 yards on.
            float const lost = std::min(0.8f, me->GetExactDist2d(other) * 0.025f);
            damage = int32(ValueOf(me, SPELL_TWISTED_FATE_DAMAGE) * (1.0f - lost));
        }

        for (Player* player : GetFighters(me->GetMap(), RingCenter, RingRadius))
            StrikeFor(me, player, SPELL_TWISTED_FATE_DAMAGE, SpareBot(player, damage, 8));

        _events.Repeat(3s);
    }

private:
    EventMap _events;
    ObjectGuid _otherGuid;
};

// Shows where Kazra'jin will land.
struct npc_council_charge_marker : public ScriptedAI
{
    npc_council_charge_marker(Creature* creature) : ScriptedAI(creature)
    {
        MakeProp(me);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }
    void UpdateAI(uint32 /*diff*/) override { }
};

// 136903 - Frigid Assault: the fifteenth stack stuns
class spell_council_frigid_assault : public AuraScript
{
    PrepareAuraScript(spell_council_frigid_assault);

    void HandleStack(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Unit* target = GetTarget();
        if (GetStackAmount() < 15)
            return;

        Remove();
        target->CastSpell(target, SPELL_FRIGID_ASSAULT_STUN, true);
        // A second tank who is a bot takes nothing over by himself.
        if (IsBot(target))
            if (Aura* stun = target->GetAura(SPELL_FRIGID_ASSAULT_STUN))
                stun->SetDuration(4000);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_council_frigid_assault::HandleStack, EFFECT_0,
            SPELL_AURA_PERIODIC_DUMMY, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
    }
};

// 136917 - Biting Cold
class spell_council_biting_cold : public SpellScript
{
    PrepareSpellScript(spell_council_biting_cold);

    void PickTarget(std::list<WorldObject*>& targets)
    {
        targets.clear();
        if (Creature* malakk = GetCaster()->ToCreature())
            if (Player* target = ObjectAccessor::GetPlayer(*malakk, malakk->AI()->GetGUID(ID_CHOSEN_TARGET)))
                if (target->IsAlive())
                    targets.push_back(target);
    }

    void HandleHit(SpellEffIndex /*effIndex*/)
    {
        GetCaster()->CastSpell(GetHitUnit(), SPELL_BITING_COLD_AURA, true);
        GetCaster()->CastSpell(GetHitUnit(), SPELL_BITING_COLD_VISUAL, true);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_council_biting_cold::PickTarget, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENEMY);
        OnEffectHitTarget += SpellEffectFn(spell_council_biting_cold::HandleHit, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

// 136992 - Biting Cold: strikes who stands by, not its holder
class spell_council_biting_cold_aura : public AuraScript
{
    PrepareAuraScript(spell_council_biting_cold_aura);

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        PreventDefaultAction();
        Unit* malakk = GetCaster();
        Unit* holder = GetTarget();
        if (!malakk)
            return;

        for (Player* player : GetFighters(holder->GetMap(), holder->GetPosition(), 4.0f))
            if (player != holder)
                StrikeSparing(malakk, player, SPELL_BITING_COLD_NEAR, 5);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_council_biting_cold_aura::HandlePeriodic, EFFECT_0,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};

// 136990 - Frostbite
class spell_council_frostbite : public SpellScript
{
    PrepareSpellScript(spell_council_frostbite);

    void PickTarget(std::list<WorldObject*>& targets)
    {
        targets.clear();
        if (Creature* malakk = GetCaster()->ToCreature())
            if (Player* target = ObjectAccessor::GetPlayer(*malakk, malakk->AI()->GetGUID(ID_CHOSEN_TARGET)))
                if (target->IsAlive())
                    targets.push_back(target);
    }

    void HandleHit(SpellEffIndex /*effIndex*/)
    {
        Unit* target = GetHitUnit();
        target->CastSpell(target, SPELL_FROSTBITE_SCREEN, true);
        if (Aura* cold = GetCaster()->AddAura(SpellFor(GetCaster(), SPELL_FROSTBITE_AURA), target))
            cold->SetStackAmount(IsBot(target) ? 1 : 5);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_council_frostbite::PickTarget, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENTRY);
        OnEffectHitTarget += SpellEffectFn(spell_council_frostbite::HandleHit, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

// 136922 - Frostbite: strikes its holder and who stands by; the more there are the less it does
class spell_council_frostbite_aura : public AuraScript
{
    PrepareAuraScript(spell_council_frostbite_aura);

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        PreventDefaultAction();
        Unit* malakk = GetCaster();
        Unit* holder = GetTarget();
        if (!malakk)
            return;

        bool const heroic = holder->GetMap()->IsHeroic();
        int32 warmth = 0;
        std::vector<Player*> const around = GetFighters(holder->GetMap(), holder->GetPosition(), 4.0f);
        for (Player* player : around)
        {
            if (player == holder || player->HasAura(SPELL_CHILLED_TO_THE_BONE))
                continue;

            ++warmth;
            if (heroic && !player->HasAura(SPELL_BODY_HEAT))
                malakk->AddAura(SPELL_BODY_HEAT, player);
        }

        if (!holder->GetMap()->Is25ManRaid())
            warmth *= 2;

        int32 const stacks = IsBot(holder) ? 1 : 5 - std::min(warmth, 4);
        int32 const damage = ValueOf(malakk, SPELL_FROSTBITE_AURA) * stacks;
        SetStackAmount(uint8(stacks));
        for (Player* player : around)
            StrikeFor(malakk, player, SPELL_FROSTBITE_NEAR, SpareBot(player, damage, 5));
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_council_frostbite_aura::HandlePeriodic, EFFECT_0,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL_WITH_VALUE);
    }
};

// 137084 - Body Heat: who has warmed somebody cannot do it again for a while
class spell_council_body_heat : public AuraScript
{
    PrepareAuraScript(spell_council_body_heat);

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (GetTargetApplication()->GetRemoveMode() == AURA_REMOVE_BY_EXPIRE)
            GetTarget()->CastSpell(GetTarget(), SPELL_CHILLED_TO_THE_BONE, true);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_council_body_heat::HandleRemove, EFFECT_0, SPELL_AURA_DUMMY,
            AURA_EFFECT_HANDLE_REAL);
    }
};

// 137641 - Soul Fragment: goes on by itself, because no bot knows the button
class spell_council_soul_fragment : public AuraScript
{
    PrepareAuraScript(spell_council_soul_fragment);

    void HandlePeriodic(AuraEffect const* aurEff)
    {
        Player* holder = GetTarget()->ToPlayer();
        if (!holder || !IsFightOn(holder))
        {
            Remove();
            return;
        }

        if (aurEff->GetTickNumber() < (IsBot(holder) ? 3u : 6u))
            return;

        Player* next = PickFighter(holder->GetMap(), RingCenter, RingRadius, [holder](Player* player)
            { return player != holder && !IsTank(player) && !player->HasAura(SPELL_SOUL_FRAGMENT); });
        if (!next)
            return;

        next->CastSpell(next, SPELL_SOUL_FRAGMENT, true);
        Remove();
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_council_soul_fragment::HandlePeriodic, EFFECT_1,
            SPELL_AURA_PERIODIC_DAMAGE);
    }
};

// 137643 - Soul Fragment: the button of the one who has it
class spell_council_soul_fragment_pass : public SpellScript
{
    PrepareSpellScript(spell_council_soul_fragment_pass);

    SpellCastResult CheckTarget()
    {
        Unit* target = GetExplTargetUnit();
        if (!target || !target->IsPlayer() || target == GetCaster() || target->HasAura(SPELL_SOUL_FRAGMENT))
            return SPELL_FAILED_BAD_TARGETS;

        return GetCaster()->HasAura(SPELL_SOUL_FRAGMENT) ? SPELL_CAST_OK : SPELL_FAILED_CANT_DO_THAT_RIGHT_NOW;
    }

    void HandleHit(SpellEffIndex /*effIndex*/)
    {
        GetCaster()->RemoveAurasDueToSpell(SPELL_SOUL_FRAGMENT);
    }

    void Register() override
    {
        OnCheckCast += SpellCheckCastFn(spell_council_soul_fragment_pass::CheckTarget);
        OnEffectHitTarget += SpellEffectFn(spell_council_soul_fragment_pass::HandleHit, EFFECT_0,
            SPELL_EFFECT_FORCE_CAST);
    }
};

void AddSC_boss_council_of_elders_dc()
{
    RegisterToTCreatureAI(boss_council_garajal);
    RegisterToTCreatureAI(boss_council_malakk);
    RegisterToTCreatureAI(boss_council_kazrajin);
    RegisterToTCreatureAI(boss_council_sul);
    RegisterToTCreatureAI(boss_council_marli);
    RegisterToTCreatureAI(npc_council_living_sand);
    RegisterToTCreatureAI(npc_council_loa_spirit);
    RegisterToTCreatureAI(npc_council_twisted_fate);
    RegisterToTCreatureAI(npc_council_charge_marker);
    RegisterSpellScript(spell_council_frigid_assault);
    RegisterSpellScript(spell_council_biting_cold);
    RegisterSpellScript(spell_council_biting_cold_aura);
    RegisterSpellScript(spell_council_frostbite);
    RegisterSpellScript(spell_council_frostbite_aura);
    RegisterSpellScript(spell_council_body_heat);
    RegisterSpellScript(spell_council_soul_fragment);
    RegisterSpellScript(spell_council_soul_fragment_pass);
}
