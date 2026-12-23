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
 * Mogu'shan Palace (map 994): Xin the Weaponmaster, his weapons and traps, and the Quilen Guardians before his throne.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/MogushanPalace/boss_xin_the_weaponmaster.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   boss_xin_the_weaponmaster          creature 61398
 *   npc_animated_staff                 creature 61433
 *   npc_fire_ring_trigger              creature 61499
 *   npc_animated_axe                   creature 61451
 *   npc_mogushan_blade_launcher        creature 994001 (DC), two of the World Triggers 59481 of the dump
 *   npc_mogushan_crossbow              creature 61679
 *   npc_faintly_glowing_gem            creature 63808
 *   npc_mp_quilen_guardian             creature 61387
 *   spell_stream_of_blades             119311
 *   spell_dart                         120142
 *
 * The fight: a staff from the walls every 35 seconds, the axes after some 20 seconds, the blades below two thirds of
 * his health and the crossbows below one third. With the blades and with the crossbows a gem in the wall lights up:
 * whoever presses it turns that trap off for the rest of the fight.
 *
 * DC deltas vs LoA:
 *   * The gems. In LoA both turned the crossbows off, and the blades never stopped. With nobody but bots alive a lit
 *     gem goes out by itself after 20 seconds, and its trap with it.
 *   * A staff goes back to the wall after 30 seconds. In LoA each one stayed, up to six at a time.
 *   * The blades fly along two lanes, x = -4653.5 and x = -4612.5, and hit whoever stands in one. LoA asked for world
 *     triggers in front of each other. The launchers are a creature of our own: the shared 59481 has other scripts.
 *   * A crossbow hits two players a second (LoA: only world triggers, so nobody).
 *   * Both doors close behind the group, and bots who are still outside are taken in.
 */

#include "Containers.h"
#include "Random.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "../pandaria_script_helpers.h"
#include "mogushan_palace_dc.h"
#include <array>
#include <cmath>
#include <list>
#include <vector>

namespace MogushanPalace::Xin
{
enum Texts
{
    SAY_INTRO                       = 0,
    SAY_AGGRO                       = 1,
    SAY_AXES                        = 2,
    EMOTE_AXES                      = 3,
    EMOTE_BLADES                    = 4,
    SAY_BLADES                      = 5,
    SAY_CROSSBOWS                   = 6,
    EMOTE_CROSSBOWS                 = 7,
    SAY_DEATH                       = 8,
    EMOTE_DEATH                     = 9,
    SAY_SLAY                        = 10,
    SAY_RESET                       = 11
};

enum Spells
{
    // Xin the Weaponmaster
    SPELL_GROUND_SLAM               = 119684,
    SPELL_INCITING_ROAR             = 122959,

    // Animated Staff and Ring of Fire
    SPELL_STAFF_FIREBALL            = 119528,
    SPELL_RING_OF_FIRE              = 119541,
    SPELL_RING_OF_FIRE_TRAIL        = 119544,
    SPELL_RING_OF_FIRE_EXPLOSION    = 119590,

    // Animated Axe
    SPELL_WHIRLWIND                 = 119373,

    // Blade launchers
    SPELL_STREAM_OF_BLADES          = 119311,
    SPELL_STREAM_MISSILE_1          = 119314,
    SPELL_STREAM_MISSILE_2          = 119337,
    SPELL_STREAM_MISSILE_3          = 123127,
    SPELL_STREAM_MISSILE_4          = 123128,

    // Crossbow
    SPELL_DART_PERIODIC             = 120143,

    // Faintly Glowing Gem
    SPELL_GLOWING_GEM               = 124524,

    // Quilen Guardian
    SPELL_LEAPING_RUSH              = 121190,
    SPELL_CARNIVOROUS_BITE          = 122962
};

enum Actions
{
    ACTION_WAKE                     = 1,    // to every weapon and trap
    ACTION_REST
};

enum DataTypes
{
    DATA_TRAP                       = 1     // the creature entry a gem or a call to Xin is about
};

Position const RoomCenter = { -4632.8f, -2614.0f, 22.5f, 3.14f };
float const RoomRadius = 74.0f;
float const FightRange = 95.0f;
float const LaneLength = 85.0f;
float const LaneHalfWidth = 1.5f;

// The weapons have no threat list: any living player in the room will do.
inline Player* SelectRandomPlayer(Unit* unit)
{
    std::vector<Player*> players;
    for (auto const& ref : unit->GetMap()->GetPlayers())
    {
        Player* player = ref.GetSource();
        if (DCPandariaMGP::CanFight(player) && player->IsWithinDist2d(&RoomCenter, FightRange))
            players.push_back(player);
    }

    return players.empty() ? nullptr : Acore::Containers::SelectRandomContainerElement(players);
}

inline std::list<Creature*> GetWeapons(Creature* creature, uint32 entry)
{
    std::list<Creature*> weapons;
    creature->GetCreatureListWithEntryInGrid(weapons, entry, 200.0f);
    return weapons;
}

// 61398 - Xin the Weaponmaster
struct boss_xin_the_weaponmaster : public BossAI
{
    enum XinEvents
    {
        EVENT_STAFF                 = 1,
        EVENT_GROUND_SLAM,
        EVENT_INCITING_ROAR,
        EVENT_AXES,
        EVENT_CHECK_TRAPS,
        EVENT_WIPE_CHECK
    };

    boss_xin_the_weaponmaster(Creature* creature) : BossAI(creature, DATA_XIN)
    {
        DCPandariaMGP::MakeSteadfast(me);
    }

    void Reset() override
    {
        _Reset();
        _bladesStarted = false;
        _crossbowsStarted = false;
        RestWeapons();
        me->SetStandState(UNIT_STAND_STATE_SIT_HIGH_CHAIR);
    }

    void MoveInLineOfSight(Unit* who) override
    {
        if (!_introDone && who->IsPlayer() && me->IsWithinDistInMap(who, 90.0f))
        {
            _introDone = true;
            DCPandaria::SayIfText(me, SAY_INTRO);
        }

        BossAI::MoveInLineOfSight(who);
    }

    void JustEngagedWith(Unit* who) override
    {
        me->SetStandState(UNIT_STAND_STATE_STAND);
        _JustEngagedWith(who);
        DCPandaria::SayIfText(me, SAY_AGGRO);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        DCPandariaMGP::GatherBots(me->GetMap(), RoomCenter, RoomRadius, 15.0f);

        events.ScheduleEvent(EVENT_GROUND_SLAM, 10s, 15s);
        events.ScheduleEvent(EVENT_STAFF, 15s);
        events.ScheduleEvent(EVENT_INCITING_ROAR, 15s, 25s);
        events.ScheduleEvent(EVENT_AXES, 15s, 25s);
        events.ScheduleEvent(EVENT_CHECK_TRAPS, 1s);
        events.ScheduleEvent(EVENT_WIPE_CHECK, 5s);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        DCPandaria::SayIfText(me, SAY_RESET);
        BossAI::EnterEvadeMode(why);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            DCPandaria::SayIfText(me, SAY_SLAY);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        RestWeapons();
        DCPandaria::SayIfText(me, SAY_DEATH);
        DCPandaria::SayIfText(me, EMOTE_DEATH);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    }

    // A gem has been pressed: its trap is off for good.
    void SetData(uint32 type, uint32 trap) override
    {
        if (type == DATA_TRAP)
            SendToWeapons(trap, ACTION_REST);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 const eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_STAFF:
                    WakeStaff();
                    events.ScheduleEvent(EVENT_STAFF, 35s);
                    break;
                case EVENT_GROUND_SLAM:
                    if (Unit* victim = me->GetVictim())
                        DCPandariaMGP::FaceNow(me, victim);
                    DoCastSelf(SPELL_GROUND_SLAM);
                    events.ScheduleEvent(EVENT_GROUND_SLAM, 10s, 15s);
                    break;
                case EVENT_INCITING_ROAR:
                    DoCastSelf(SPELL_INCITING_ROAR);
                    events.ScheduleEvent(EVENT_INCITING_ROAR, 30s);
                    break;
                case EVENT_AXES:
                    DCPandaria::SayIfText(me, EMOTE_AXES);
                    DCPandaria::SayIfText(me, SAY_AXES);
                    SendToWeapons(NPC_ANIMATED_AXE, ACTION_WAKE);
                    break;
                case EVENT_CHECK_TRAPS:
                    CheckTraps();
                    break;
                case EVENT_WIPE_CHECK:
                    if (DCPandariaMGP::IsWipe(me->GetMap(), RoomCenter, FightRange))
                    {
                        EnterEvadeMode(EVADE_REASON_NO_HOSTILES);
                        return;
                    }
                    events.ScheduleEvent(EVENT_WIPE_CHECK, 5s);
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
    void CheckTraps()
    {
        if (!_bladesStarted && HealthBelowPct(67))
        {
            _bladesStarted = true;
            DCPandaria::SayIfText(me, EMOTE_BLADES);
            DCPandaria::SayIfText(me, SAY_BLADES);
            StartTrap(NPC_BLADE_LAUNCHER);
        }
        else if (!_crossbowsStarted && HealthBelowPct(34))
        {
            _crossbowsStarted = true;
            DCPandaria::SayIfText(me, EMOTE_CROSSBOWS);
            DCPandaria::SayIfText(me, SAY_CROSSBOWS);
            StartTrap(NPC_CROSSBOW);
        }

        if (!_crossbowsStarted)
            events.ScheduleEvent(EVENT_CHECK_TRAPS, 1s);
    }

    void StartTrap(uint32 trap)
    {
        SendToWeapons(trap, ACTION_WAKE, trap == NPC_CROSSBOW ? 3 : 0);

        // One of the four gems lights up for it.
        std::list<Creature*> gems = GetWeapons(me, NPC_FAINTLY_GLOWING_GEM);
        gems.remove_if([](Creature* gem)
        {
            return !gem->IsAIEnabled || gem->AI()->GetData(DATA_TRAP);
        });

        if (!gems.empty())
            Acore::Containers::SelectRandomContainerElement(gems)->AI()->SetData(DATA_TRAP, trap);
    }

    void WakeStaff()
    {
        std::list<Creature*> const staves = GetWeapons(me, NPC_ANIMATED_STAFF);
        if (!staves.empty())
            DCPandariaMGP::SendAction(Acore::Containers::SelectRandomContainerElement(staves), ACTION_WAKE);
    }

    // To all of them, or to a random few.
    void SendToWeapons(uint32 entry, int32 action, uint32 count = 0)
    {
        std::list<Creature*> weapons = GetWeapons(me, entry);
        if (count)
            Acore::Containers::RandomResize(weapons, count);

        for (Creature* weapon : weapons)
            DCPandariaMGP::SendAction(weapon, action);
    }

    void RestWeapons()
    {
        for (uint32 const entry : { NPC_ANIMATED_STAFF, NPC_ANIMATED_AXE, NPC_BLADE_LAUNCHER, NPC_CROSSBOW,
            NPC_FAINTLY_GLOWING_GEM })
            SendToWeapons(entry, ACTION_REST);
    }

    bool _introDone = false;
    bool _bladesStarted = false;
    bool _crossbowsStarted = false;
};

// What the weapons and traps share: nobody can fight them, and they do nothing until Xin wakes them.
struct WeaponAI : public ScriptedAI
{
    WeaponAI(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
    }

    void AttackStart(Unit* /*who*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*mask*/) override
    {
        damage = 0;
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_WAKE && !_awake)
        {
            _awake = true;
            Wake();
        }
        else if (action == ACTION_REST && _awake)
        {
            _awake = false;
            events.Reset();
            me->InterruptNonMeleeSpells(true);
            Rest();
            me->CombatStop(true);
        }
    }

    void UpdateAI(uint32 diff) override
    {
        if (!_awake)
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (uint32 const eventId = events.ExecuteEvent())
            HandleEvent(eventId);
    }

protected:
    virtual void Wake() = 0;
    virtual void Rest() = 0;
    virtual void HandleEvent(uint32 /*eventId*/) { }

    void GoHome()
    {
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MovePoint(0, me->GetHomePosition());
    }

private:
    bool _awake = false;
};

// 61433 - Animated Staff: comes to the middle of the room, throws fire and goes back to the wall.
struct npc_animated_staff : public WeaponAI
{
    enum StaffEvents
    {
        EVENT_FIREBALL              = 1,
        EVENT_RING_OF_FIRE,
        EVENT_GO_BACK
    };

    npc_animated_staff(Creature* creature) : WeaponAI(creature) { }

protected:
    void Wake() override
    {
        float const angle = frand(0.0f, 2.0f * float(M_PI));
        me->GetMotionMaster()->MovePoint(0, RoomCenter.GetPositionX() + 8.0f * std::cos(angle),
            RoomCenter.GetPositionY() + 8.0f * std::sin(angle), RoomCenter.GetPositionZ());
        events.ScheduleEvent(EVENT_FIREBALL, 5s);
        events.ScheduleEvent(EVENT_RING_OF_FIRE, 9s, 14s);
        events.ScheduleEvent(EVENT_GO_BACK, 30s);
    }

    void Rest() override
    {
        GoHome();
    }

    void HandleEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_FIREBALL:
                if (Player* target = SelectRandomPlayer(me))
                    DoCast(target, SPELL_STAFF_FIREBALL);
                events.ScheduleEvent(EVENT_FIREBALL, 4s, 8s);
                break;
            case EVENT_RING_OF_FIRE:
                if (Player* target = SelectRandomPlayer(me))
                    DoCast(target, SPELL_RING_OF_FIRE);
                events.ScheduleEvent(EVENT_RING_OF_FIRE, 12s, 15s);
                break;
            case EVENT_GO_BACK:
                DoAction(ACTION_REST);
                break;
            default:
                break;
        }
    }
};

// 61499 - Ring of Fire: a flame that draws a circle, runs into its middle and goes off.
struct npc_fire_ring_trigger : public ScriptedAI
{
    enum RingEvents
    {
        EVENT_DRAW                  = 1,
        EVENT_CHECK_WAY
    };

    npc_fire_ring_trigger(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetFaction(FACTION_MONSTER);
        me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        events.Reset();
        events.ScheduleEvent(EVENT_DRAW, 500ms);
    }

    void AttackStart(Unit* /*who*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);

        if (uint32 const eventId = events.ExecuteEvent())
        {
            if (eventId == EVENT_DRAW)
                Draw();
            else if (DCPandariaMGP::IsFollowingPoints(me))
                events.ScheduleEvent(EVENT_CHECK_WAY, 200ms);
            else
            {
                me->RemoveAurasDueToSpell(SPELL_RING_OF_FIRE_TRAIL);
                DoCastSelf(SPELL_RING_OF_FIRE_EXPLOSION);
                me->DespawnOrUnsummon(3s);
            }
        }
    }

private:
    void Draw()
    {
        Position const middle = me->GetPosition();
        float const direction = roll_chance_i(50) ? 1.0f : -1.0f;
        std::vector<Position> way;
        for (uint32 i = 0; i <= 10; ++i)
        {
            float const angle = direction * float(i) * float(M_PI) / 5.0f;
            way.emplace_back(middle.GetPositionX() + 5.0f * std::cos(angle),
                middle.GetPositionY() + 5.0f * std::sin(angle), middle.GetPositionZ());
        }
        way.push_back(middle);

        DoCastSelf(SPELL_RING_OF_FIRE_TRAIL, true);
        DCPandariaMGP::FollowPoints(me, way, FORCED_MOVEMENT_RUN);
        events.ScheduleEvent(EVENT_CHECK_WAY, 1s);
    }
};

// 61451 - Animated Axe: whirls through the room until the end of the fight.
struct npc_animated_axe : public WeaponAI
{
    npc_animated_axe(Creature* creature) : WeaponAI(creature) { }

protected:
    void Wake() override
    {
        DoCastSelf(SPELL_WHIRLWIND, true);
        me->GetMotionMaster()->MoveRandom(40.0f);
    }

    void Rest() override
    {
        me->RemoveAurasDueToSpell(SPELL_WHIRLWIND);
        GoHome();
    }
};

// 994001 - the two launchers of the Stream of Blades, one in the northern and one in the southern wall
struct npc_mogushan_blade_launcher : public WeaponAI
{
    enum LauncherEvents
    {
        EVENT_THROW                 = 1,
        EVENT_CUT
    };

    npc_mogushan_blade_launcher(Creature* creature) : WeaponAI(creature) { }

protected:
    void Wake() override
    {
        events.ScheduleEvent(EVENT_THROW, 500ms);
        events.ScheduleEvent(EVENT_CUT, 3s);
    }

    void Rest() override { }

    void HandleEvent(uint32 eventId) override
    {
        if (eventId == EVENT_THROW)
        {
            static constexpr std::array<uint32, 4> Missiles =
            {
                SPELL_STREAM_MISSILE_1, SPELL_STREAM_MISSILE_2, SPELL_STREAM_MISSILE_3, SPELL_STREAM_MISSILE_4
            };
            me->CastSpell(me->GetPositionX() + LaneLength * std::cos(me->GetOrientation()),
                me->GetPositionY() + LaneLength * std::sin(me->GetOrientation()), me->GetPositionZ() + 1.0f,
                Acore::Containers::SelectRandomContainerElement(Missiles), true);
            events.ScheduleEvent(EVENT_THROW, 500ms);
        }
        else
        {
            DoCastSelf(SPELL_STREAM_OF_BLADES, true);
            events.ScheduleEvent(EVENT_CUT, 1s);
        }
    }
};

// 61679 - Crossbow
struct npc_mogushan_crossbow : public WeaponAI
{
    npc_mogushan_crossbow(Creature* creature) : WeaponAI(creature) { }

protected:
    void Wake() override
    {
        DoCastSelf(SPELL_DART_PERIODIC, true);
    }

    void Rest() override
    {
        me->RemoveAurasDueToSpell(SPELL_DART_PERIODIC);
    }
};

// 63808 - Faintly Glowing Gem: turns the trap off it has been lit for.
struct npc_faintly_glowing_gem : public ScriptedAI
{
    npc_faintly_glowing_gem(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        GoOut();
    }

    void AttackStart(Unit* /*who*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    uint32 GetData(uint32 type) const override
    {
        return type == DATA_TRAP ? _trap : 0;
    }

    void SetData(uint32 type, uint32 trap) override
    {
        if (type != DATA_TRAP)
            return;

        _trap = trap;
        _botPatience = 20 * IN_MILLISECONDS;
        me->AddAura(SPELL_GLOWING_GEM, me);
        me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        me->SetNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_REST)
            GoOut();
    }

    void OnSpellClick(Unit* clicker, bool& result) override
    {
        if (result && clicker->IsPlayer())
            Press();
    }

    void UpdateAI(uint32 diff) override
    {
        if (!_trap)
            return;

        // Bots do not press it.
        if (_botPatience > diff)
        {
            _botPatience -= diff;
            return;
        }

        if (DCPandariaMGP::HasHuman(me->GetMap()))
            _botPatience = 5 * IN_MILLISECONDS;
        else
            Press();
    }

private:
    void Press()
    {
        uint32 const trap = _trap;
        GoOut();

        if (trap && _instance)
            if (Creature* xin = _instance->GetCreature(DATA_XIN))
                xin->AI()->SetData(DATA_TRAP, trap);
    }

    void GoOut()
    {
        _trap = 0;
        me->RemoveAurasDueToSpell(SPELL_GLOWING_GEM);
        me->RemoveNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
        me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
    }

    InstanceScript* _instance;
    uint32 _trap = 0;
    uint32 _botPatience = 0;
};

// 61387 - Quilen Guardian: the four before the throne fight together.
struct npc_mp_quilen_guardian : public ScriptedAI
{
    enum QuilenEvents
    {
        EVENT_CARNIVOROUS_BITE      = 1,
        EVENT_LEAPING_RUSH
    };

    npc_mp_quilen_guardian(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        events.Reset();
    }

    void JustEngagedWith(Unit* who) override
    {
        events.ScheduleEvent(EVENT_CARNIVOROUS_BITE, 3s);
        events.ScheduleEvent(EVENT_LEAPING_RUSH, 7s, 9s);

        std::list<Creature*> pack;
        me->GetCreatureListWithEntryInGrid(pack, NPC_QUILEN_GUARDIAN, 50.0f);
        for (Creature* quilen : pack)
            if (quilen != me && quilen->IsAlive() && quilen->IsAIEnabled && !quilen->IsInCombat())
                quilen->AI()->AttackStart(who);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 const eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_CARNIVOROUS_BITE:
                    DoCastVictim(SPELL_CARNIVOROUS_BITE);
                    events.ScheduleEvent(EVENT_CARNIVOROUS_BITE, 8s, 12s);
                    break;
                case EVENT_LEAPING_RUSH:
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, [this](Unit const* unit)
                    {
                        return unit->IsPlayer() && !me->IsWithinDist(unit, 5.0f) && me->IsWithinDist(unit, 40.0f);
                    }))
                        DoCast(target, SPELL_LEAPING_RUSH);
                    events.ScheduleEvent(EVENT_LEAPING_RUSH, 7s, 9s);
                    break;
                default:
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }
};

// 119311 - Stream of Blades: hits whoever stands in the lane before the launcher.
class spell_stream_of_blades : public SpellScript
{
    PrepareSpellScript(spell_stream_of_blades);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        Unit const* launcher = GetCaster();
        float const cosO = std::cos(launcher->GetOrientation());
        float const sinO = std::sin(launcher->GetOrientation());
        targets.remove_if([launcher, cosO, sinO](WorldObject const* target)
        {
            float const x = target->GetPositionX() - launcher->GetPositionX();
            float const y = target->GetPositionY() - launcher->GetPositionY();
            float const along = x * cosO + y * sinO;
            float const beside = std::fabs(y * cosO - x * sinO);
            return !target->IsPlayer() || along < 0.0f || along > LaneLength || beside > LaneHalfWidth
                || std::fabs(target->GetPositionZ() - launcher->GetPositionZ()) > 5.0f;
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_stream_of_blades::FilterTargets, EFFECT_0,
            TARGET_UNIT_CONE_ENEMY_104);
    }
};

// 120142 - Dart: two players a shot.
class spell_dart : public SpellScript
{
    PrepareSpellScript(spell_dart);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject const* target)
        {
            return !target->IsPlayer();
        });
        Acore::Containers::RandomResize(targets, 2);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_dart::FilterTargets, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENEMY);
    }
};
}

void AddSC_boss_xin_the_weaponmaster_dc()
{
    using namespace MogushanPalace;
    using namespace MogushanPalace::Xin;
    RegisterMGPCreatureAI(boss_xin_the_weaponmaster);
    RegisterMGPCreatureAI(npc_animated_staff);
    RegisterMGPCreatureAI(npc_fire_ring_trigger);
    RegisterMGPCreatureAI(npc_animated_axe);
    RegisterMGPCreatureAI(npc_mogushan_blade_launcher);
    RegisterMGPCreatureAI(npc_mogushan_crossbow);
    RegisterMGPCreatureAI(npc_faintly_glowing_gem);
    RegisterMGPCreatureAI(npc_mp_quilen_guardian);
    RegisterSpellScript(spell_stream_of_blades);
    RegisterSpellScript(spell_dart);
}
