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
 * Mogu'shan Vaults (map 1008): Elegon.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/MogushanVault/boss_elegon.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   boss_elegon                        creature 60410
 *   npc_empyreal_focus                 creature 60776
 *   npc_celestial_protector            creature 60793
 *   npc_cosmic_spark                   creature 62618
 *   npc_energy_charge                  creature 60913
 *   go_celestial_control_console       gameobject 211650
 *   spell_radiating_energies           spells 118313 (outside the vortex), 122741 (inside)
 *   spell_grasping_energy_tendrils     spell 127362
 *   spell_stability_flux               spell 117912
 *
 * The fight: Elegon stands in the middle of a floor of energy. Whoever is on it hits half again as hard, but takes
 * 5 % more damage every four seconds (heroic: three) until he steps off. At 85 % and at 50 % he draws power: six
 * charges run to the six foci at the edge, faster every time, until one arrives. Then the floor goes out after six
 * seconds, he can not be hurt, and the foci have to be destroyed to bring the floor back. Below 50 % everybody off
 * the floor burns.
 *
 * DC deltas vs LoA:
 *   * The floor (gameobject 213526) is there from the start, and only goes out in the third part of the fight. LoA
 *     took it away until the console was used, over a shaft 260 yards deep.
 *   * Who falls dies by the script: it looks for players below the floor twice a second. LoA hung this on area trigger
 *     8580 (AreaTrigger_under_elegon_platform), which is not needed.
 *   * Playerbots do not walk off the floor: when it goes out they are set down at its edge. A bot with eight stacks of
 *     Overcharged counts as having stepped off for a moment.
 *   * If only bots are in the room, the console works by itself after ten seconds.
 *   * The floor's effect no longer changes how a player looks (117874, a transform), and it is given by a look at the
 *     players around him twice a second, not by everybody's every step.
 *   * Celestial protectors: a blow that would kill one leads to Total Annihilation as well. LoA let it die silently.
 *   * Heroic Total Annihilation is worked out by the script: it hits who is on the same side of the floor's edge as
 *     the protector, kills whoever still carries Destabilized, and wipes the raid if nobody is there. A quarter of
 *     the bots takes part each time, on any side, never one that carries Destabilized. Destabilizing Energies ends at
 *     80 % health as before, or after 15 seconds; LoA's stun had no end.
 *   * Energy Cascade has a mark on the ground for three seconds. At most 10 (25 players: 18) cosmic sparks at a time.
 *   * A spark's Ice Trap slows a player. LoA cast it at one, but the spell aims at its caster, so the spark was slowed.
 *   * If nobody he hates most stands near him for four seconds he pulls everybody in. LoA asked the same every 3.5 to
 *     5.
 *   * The beams between the foci are only a picture. They cross the shaft, where nobody can stand while they burn.
 *   * The six foci find their charge by their place. LoA matched them by the row number of its own database.
 *   * The chest: 214383 (10), 614383 (25), 214384 (10 heroic), 814384 (25 heroic); if the one for 25 players does not
 *     exist, the one for 10. It is for the group that killed him.
 *   * No achievement (Straight Six), no Infinite Energy script: Elegon runs the scene with it.
 */

#include "Containers.h"
#include "Creature.h"
#include "EventMap.h"
#include "GameObject.h"
#include "GameObjectAI.h"
#include "InstanceScript.h"
#include "Map.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "TemporarySummon.h"
#include "ThreatManager.h"
#include "../pandaria_script_helpers.h"
#include "mogushan_vaults_dc.h"
#include <algorithm>
#include <list>
#include <vector>

using namespace MogushanVaults;

namespace
{
enum ElegonSpells
{
    // The floor
    SPELL_TOUCH_OF_THE_TITANS       = 130287,
    SPELL_OVERCHARGED               = 117877,
    SPELL_OVERCHARGED_STACKS        = 117878,

    // The vortex is on
    SPELL_CELESTIAL_BREATH          = 117960,
    SPELL_GRASPING_TENDRILS         = 127362,
    SPELL_RADIATING_ENERGIES        = 118310,
    SPELL_RADIATING_OUTSIDE         = 118313,

    // He draws power
    SPELL_FOCUS_POWER               = 119358,
    SPELL_DRAW_POWER_SHORT          = 119360,
    SPELL_DRAW_POWER_LONG           = 124967,
    SPELL_DRAW_POWER_DEBUFF         = 119387,
    SPELL_CORE_BEAM                 = 118430,       // only the picture
    SPELL_DISCHARGE                 = 118299,

    // The floor is out
    SPELL_UNSTABLE_ENERGY_DAMAGE    = 116997,
    SPELL_PHASE_SHIFTED             = 118921,
    SPELL_OVERLOADED                = 117204,
    SPELL_ENERGY_CASCADE_DAMAGE     = 119722,
    SPELL_ENERGY_CONDUIT_BEAM       = 116598,       // only the picture

    // Cosmic Spark
    SPELL_ICE_TRAP                  = 135382,

    // Celestial Protector
    SPELL_TOTAL_ANNIHILATION        = 129711,
    SPELL_TOTAL_ANNIHILATION_HIT    = 117914,
    SPELL_ARCING_ENERGY             = 117945,
    SPELL_CLOSED_CIRCUIT            = 117949,
    SPELL_STABILITY_FLUX            = 117911,
    SPELL_ECLIPSE                   = 117885,       // outside the floor, down to 25 %: -90 % damage
    SPELL_DESTABILIZING_ENERGIES    = 132222,       // heroic
    SPELL_DESTABILIZED              = 132226,       // heroic
    SPELL_CATASTROPHIC_ANOMALY      = 127341,       // heroic

    SPELL_CATASTROPHIC_ANOMALY_END  = 132256,       // after the berserk

    // Stock pictures
    SPELL_SPAWN_FLASH               = 35426,        // Arcane Explosion Visual
    SPELL_LANDING_MARK              = 64469         // Void Zone Visual (46265 leaves a Dark Fiend behind)
};

enum ElegonEvents
{
    // Before the fight
    EVENT_INTRO_FLASH               = 1,
    EVENT_INTRO_APPEAR,
    EVENT_INTRO_READY,

    // They run on while he casts
    EVENT_CHECK_ROOM,
    EVENT_PLATFORM,
    EVENT_ELEGON_BERSERK,
    EVENT_THE_END,
    EVENT_SPAWN_CHARGES,
    EVENT_DRAW_POWER,
    EVENT_FLOOR_OFF,
    EVENT_FLOOR_ON,
    EVENT_UNSTABLE_ENERGY,
    EVENT_ENERGY_CASCADE,

    EVENT_BREATH,
    EVENT_PROTECTOR,
    EVENT_CHECK_MELEE,
    EVENT_RADIATING_ENERGIES
};

enum ElegonActions
{
    ACTION_FOCUS_ACTIVATE           = 100
};

enum ElegonTexts
{
    TALK_INTRO                      = 0,
    TALK_INTRO_2                    = 1,
    TALK_AGGRO                      = 2,
    TALK_DEATH                      = 3,
    TALK_CONDUITS_OFFLINE           = 4,
    TALK_VORTEX_ON                  = 5,
    TALK_DRAW_POWER                 = 6,
    TALK_VORTEX_DOWN                = 7,
    TALK_FLOOR_OFF                  = 8,
    TALK_CONDUITS_ON                = 9,
    TALK_BERSERK                    = 10,
    TALK_RADIATING                  = 11,
    TALK_SLAY                       = 12
};

enum ElegonMisc
{
    GO_CACHE_10                     = 214383,
    GO_CACHE_10_HEROIC              = 214384,
    GO_CACHE_25                     = 614383,
    GO_CACHE_25_HEROIC              = 814384,
    DISPLAY_INVISIBLE               = 11686,
    POINT_FOCUS                     = 1,
    CHEST_LIFETIME                  = 7 * DAY,
    BOT_OVERCHARGED_STACKS          = 8
};

enum ElegonPhases
{
    PHASE_ASLEEP,
    PHASE_VORTEX,
    PHASE_DRAW_POWER,
    PHASE_OVERLOAD
};

Position const ElegonPlace = { 4023.15f, 1907.60f, 358.95f, 4.71f };
Position const InfiniteEnergyLow = { 4023.45f, 1907.60f, 365.0f, 0.0f };
float const FloorRadius = 42.7f;
float const FloorHeight = 358.9f;
float const DeadlyDepth = 340.0f;
float const RimRadius = 46.0f;
float const InnerVortexRadius = 36.0f;
float const ElegonRoomRadius = 95.0f;
float const ElegonReach = 24.0f;

bool IsOnFloor(Position const& position)
{
    return position.GetExactDist2d(&ElegonPlace) < FloorRadius
        && std::fabs(position.GetPositionZ() - FloorHeight) < 12.0f;
}

Creature* GetElegonInFight(Unit const* unit)
{
    InstanceScript* instance = unit->GetInstanceScript();
    if (!instance || instance->GetBossState(DATA_ELEGON) != IN_PROGRESS)
        return nullptr;

    Creature* elegon = instance->GetCreature(DATA_ELEGON);
    return elegon && elegon->IsAlive() ? elegon : nullptr;
}

std::vector<Player*> GetElegonFighters(Unit const* unit)
{
    return DCPandariaMSV::GetFighters(unit->GetMap(), ElegonPlace, ElegonRoomRadius);
}
}

// 60410 - Elegon
struct boss_elegon : public BossAI
{
    boss_elegon(Creature* creature) : BossAI(creature, DATA_ELEGON)
    {
        me->SetCombatMovement(false);
        me->SetDisableGravity(true);
        me->SetHomePosition(ElegonPlace);
    }

    void Reset() override
    {
        _Reset();
        _roomEvents.Reset();
        _phase = _awake ? PHASE_VORTEX : PHASE_ASLEEP;
        _nextDraw = 85;
        _round = 0;
        _fociDestroyed = 0;
        _nobodyNear = 0;
        _drawsPower = false;
        if (me->GetExactDist(&ElegonPlace) > 1.0f)
            me->NearTeleportTo(ElegonPlace.GetPositionX(), ElegonPlace.GetPositionY(), ElegonPlace.GetPositionZ(),
                ElegonPlace.GetOrientation());

        SetFloor(true);
        TellFoci(ACTION_ENCOUNTER_RESET);
        ClearPlayers();
        if (instance)
            instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);

        if (_awake)
        {
            // He does not go to sleep again after a lost fight.
            if (GameObject* console = instance ? instance->GetGameObject(DATA_CELESTIAL_CONSOLE) : nullptr)
                console->SetGameObjectFlag(GO_FLAG_NOT_SELECTABLE);

            return;
        }

        me->SetVisible(false);
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
    }

    void AttackStart(Unit* target) override
    {
        if (target && me->Attack(target, true))
            DoStartNoMovement(target);
    }

    void JustEngagedWith(Unit* who) override
    {
        _JustEngagedWith(who);
        if (!me->IsEngaged())
            return;

        _phase = PHASE_VORTEX;
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        DCPandaria::SayIfText(me, TALK_AGGRO);

        events.ScheduleEvent(EVENT_BREATH, 8s);
        events.ScheduleEvent(EVENT_PROTECTOR, 13s);
        events.ScheduleEvent(EVENT_CHECK_MELEE, 5s);

        _roomEvents.ScheduleEvent(EVENT_CHECK_ROOM, 3s);
        _roomEvents.ScheduleEvent(EVENT_PLATFORM, 500ms);
        _roomEvents.ScheduleEvent(EVENT_ELEGON_BERSERK, 570s);
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            DCPandaria::SayIfText(me, TALK_SLAY);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        _roomEvents.Reset();
        SetFloor(true);
        TellFoci(ACTION_ENCOUNTER_RESET);
        ClearPlayers();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        DCPandaria::SayIfText(me, TALK_DEATH);
        PlaceChest();
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType type, SpellSchoolMask school) override
    {
        BossAI::DamageTaken(attacker, damage, type, school);

        if (_phase == PHASE_VORTEX && _nextDraw && me->IsEngaged() && me->HealthBelowPctDamaged(_nextDraw, damage))
        {
            _drawsPower = true;
            // Nothing skips a step of his.
            if (damage >= me->GetHealth())
                damage = me->GetHealth() - 1;
        }
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_CONSOLE_USED:
                StartIntro();
                break;
            case ACTION_CHARGE_ARRIVED:
                if (_phase == PHASE_DRAW_POWER)
                    StartOverload();
                break;
            case ACTION_FOCUS_DIED:
                if (_phase != PHASE_OVERLOAD)
                    break;

                me->AddAura(DCPandariaMSV::SpellFor(me, SPELL_OVERLOADED), me);
                if (++_fociDestroyed == 6)
                {
                    DCPandaria::SayIfText(me, TALK_CONDUITS_OFFLINE);
                    _roomEvents.CancelEvent(EVENT_ENERGY_CASCADE);
                    _roomEvents.ScheduleEvent(EVENT_FLOOR_ON, 6s);
                }
                break;
            default:
                break;
        }
    }

    void UpdateAI(uint32 diff) override
    {
        if (_phase == PHASE_ASLEEP)
        {
            UpdateAsleep(diff);
            return;
        }

        if (_aimed.IsRunning(me))
        {
            _roomEvents.Update(diff);
            return;
        }

        if (!UpdateVictim())
        {
            UpdateUnchallenged(diff);
            return;
        }

        _roomEvents.Update(diff);
        while (uint32 eventId = _roomEvents.ExecuteEvent())
        {
            ExecuteRoomEvent(eventId);
            if (!me->IsEngaged())
                return;
        }

        if (_drawsPower)
        {
            _drawsPower = false;
            if (_phase == PHASE_VORTEX)
                StartDrawPower();

            return;
        }

        events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            ExecuteEvent(eventId);
            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        if (_phase == PHASE_VORTEX)
            DoMeleeAttackIfReady();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_BREATH:
                if (Unit* victim = me->GetVictim())
                    _aimed.Start(me, victim, SPELL_CELESTIAL_BREATH);

                events.Repeat(18s);
                break;
            case EVENT_PROTECTOR:
                me->SummonCreature(NPC_CELESTIAL_PROTECTOR,
                    DCPandariaMSV::PointFrom(ElegonPlace, frand(20.0f, 32.0f), frand(0.0f, 2.0f * float(M_PI))),
                    TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5 * IN_MILLISECONDS);
                events.Repeat(30s, 32s);
                break;
            case EVENT_CHECK_MELEE:
                CheckMelee();
                events.Repeat(2s);
                break;
            case EVENT_RADIATING_ENERGIES:
                DCPandaria::SayIfText(me, TALK_RADIATING);
                DoCastSelf(SPELL_RADIATING_ENERGIES, true);
                break;
            default:
                break;
        }
    }

private:
    // Before the fight

    // Awake, and nobody but bots on the rim: none of them comes near enough for him to notice. He begins himself, when
    // everybody is inside of the door, healthy and with mana, or after a minute and a half.
    void UpdateUnchallenged(uint32 diff)
    {
        if (_sleepTimer > diff)
        {
            _sleepTimer -= diff;
            return;
        }

        _sleepTimer = 2 * IN_MILLISECONDS;
        std::vector<Player*> const fighters = DCPandariaMSV::GetFighters(me->GetMap(), ElegonPlace, 60.0f);
        if (fighters.empty() || me->IsEngaged() || me->IsInEvadeMode()
            || DCPandariaMSV::HasHuman(me->GetMap(), ElegonPlace, 150.0f)
            || std::ranges::any_of(fighters, [](Player* player) { return player->IsInCombat(); }))
        {
            _botSeconds = 0;
            return;
        }

        _botSeconds += 2;
        bool const isReady = fighters.size() >= DCPandariaMSV::GetFighters(me->GetMap(), ElegonPlace).size()
            && std::ranges::all_of(fighters, [](Player* player)
            {
                return player->HealthAbovePct(90)
                    && (!player->GetMaxPower(POWER_MANA) || player->GetPowerPct(POWER_MANA) > 90.0f);
            });
        if (_botSeconds < (isReady ? 20u : 90u))
            return;

        _botSeconds = 0;
        auto const tank = std::ranges::find_if(fighters, [](Player* player) { return player->HasTankSpec(); });
        AttackStart(tank != fighters.end() ? *tank : fighters.front());
    }

    void UpdateAsleep(uint32 diff)
    {
        _introEvents.Update(diff);
        while (uint32 eventId = _introEvents.ExecuteEvent())
        {
            Creature* energy = instance ? instance->GetCreature(DATA_INFINITE_ENERGY) : nullptr;
            switch (eventId)
            {
                case EVENT_INTRO_FLASH:
                    if (energy)
                        energy->CastSpell(energy, SPELL_SPAWN_FLASH, true);
                    break;
                case EVENT_INTRO_APPEAR:
                    if (energy)
                        energy->SetDisplayId(DISPLAY_INVISIBLE);

                    me->SetVisible(true);
                    DoCastSelf(SPELL_SPAWN_FLASH, true);
                    DCPandaria::SayIfText(me, TALK_INTRO);
                    DCPandaria::SayIfText(me, TALK_INTRO_2, nullptr, 5s);
                    break;
                case EVENT_INTRO_READY:
                    WakeUp();
                    return;
                default:
                    break;
            }
        }

        if (_introRuns)
            return;

        if (_sleepTimer > diff)
        {
            _sleepTimer -= diff;
            return;
        }

        // Nobody but bots around the console: none of them would touch it.
        _sleepTimer = 2 * IN_MILLISECONDS;
        bool const onlyBots = instance && instance->IsBossDone(DATA_SPIRIT_KINGS)
            && !DCPandariaMSV::GetFighters(me->GetMap(), ElegonPlace, 60.0f).empty()
            && !DCPandariaMSV::HasHuman(me->GetMap(), ElegonPlace, 150.0f);
        _botSeconds = onlyBots ? _botSeconds + 2 : 0;
        if (_botSeconds >= 10)
            StartIntro();
    }

    void StartIntro()
    {
        if (_awake || _introRuns)
            return;

        _introRuns = true;
        if (GameObject* console = instance ? instance->GetGameObject(DATA_CELESTIAL_CONSOLE) : nullptr)
            console->SetGameObjectFlag(GO_FLAG_NOT_SELECTABLE);

        if (GameObject* discs = instance ? instance->GetGameObject(DATA_TITAN_DISCS) : nullptr)
            discs->SetGoState(GO_STATE_READY);

        if (Creature* energy = instance ? instance->GetCreature(DATA_INFINITE_ENERGY) : nullptr)
            energy->GetMotionMaster()->MovePoint(1, InfiniteEnergyLow, FORCED_MOVEMENT_NONE, 0.0f, false);

        _introEvents.ScheduleEvent(EVENT_INTRO_FLASH, 4s);
        _introEvents.ScheduleEvent(EVENT_INTRO_FLASH, 5s);
        _introEvents.ScheduleEvent(EVENT_INTRO_FLASH, 6s);
        _introEvents.ScheduleEvent(EVENT_INTRO_APPEAR, 7s);
        _introEvents.ScheduleEvent(EVENT_INTRO_READY, 15s);
    }

    void WakeUp()
    {
        _awake = true;
        _botSeconds = 0;
        _phase = PHASE_VORTEX;
        me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_IMMUNE_TO_PC);
        me->SetFloatValue(UNIT_FIELD_COMBATREACH, ElegonReach);
        me->SetReactState(REACT_AGGRESSIVE);
    }

    // The parts of the fight

    void StartVortex()
    {
        _phase = PHASE_VORTEX;
        events.Reset();
        events.ScheduleEvent(EVENT_BREATH, 8s);
        events.ScheduleEvent(EVENT_CHECK_MELEE, 5s);
        if (_nextDraw)
            events.ScheduleEvent(EVENT_PROTECTOR, 13s);
        else
            events.ScheduleEvent(EVENT_RADIATING_ENERGIES, 1s);
    }

    void StartDrawPower()
    {
        _phase = PHASE_DRAW_POWER;
        _nextDraw = _nextDraw == 85 ? 50 : 0;
        _round = 0;
        events.Reset();
        me->GetThreatMgr().ClearFixate();
        me->InterruptNonMeleeSpells(true);
        DCPandaria::SayIfText(me, TALK_DRAW_POWER);
        _roomEvents.ScheduleEvent(EVENT_DRAW_POWER, 1s);
    }

    void DrawPower()
    {
        bool const first = !_round++;
        me->InterruptNonMeleeSpells(true);
        DoCastSelf(first ? SPELL_DRAW_POWER_LONG : SPELL_DRAW_POWER_SHORT);
        _roomEvents.ScheduleEvent(EVENT_SPAWN_CHARGES, first ? 15s : 3s);
    }

    void SpawnCharges()
    {
        me->InterruptNonMeleeSpells(true);
        me->AddAura(SPELL_DRAW_POWER_DEBUFF, me);
        for (Creature* focus : GetFoci())
            if (Creature* charge = me->SummonCreature(NPC_ENERGY_CHARGE,
                DCPandariaMSV::PointFrom(ElegonPlace, 9.0f, ElegonPlace.GetAngle(focus)),
                TEMPSUMMON_CORPSE_TIMED_DESPAWN, 2 * IN_MILLISECONDS))
                charge->AI()->SetGUID(focus->GetGUID(), int32(_round));

        DoCastSelf(SPELL_FOCUS_POWER);
        _roomEvents.ScheduleEvent(EVENT_DRAW_POWER, 16500ms);
    }

    void StartOverload()
    {
        _phase = PHASE_OVERLOAD;
        _fociDestroyed = 0;
        events.Reset();
        _roomEvents.CancelEvent(EVENT_DRAW_POWER);
        _roomEvents.CancelEvent(EVENT_SPAWN_CHARGES);
        me->InterruptNonMeleeSpells(true);
        summons.DespawnEntry(NPC_ENERGY_CHARGE);
        DoCastSelf(SPELL_PHASE_SHIFTED, true);
        DCPandaria::SayIfText(me, TALK_VORTEX_DOWN);
        TellFoci(ACTION_FOCUS_ACTIVATE);
        _roomEvents.ScheduleEvent(EVENT_FLOOR_OFF, 6s);
        _roomEvents.ScheduleEvent(EVENT_UNSTABLE_ENERGY, 4s);
        _roomEvents.ScheduleEvent(EVENT_ENERGY_CASCADE, 8s);
    }

    void EndOverload()
    {
        SetFloor(true);
        DCPandaria::SayIfText(me, TALK_VORTEX_ON);
        _roomEvents.CancelEvent(EVENT_UNSTABLE_ENERGY);
        me->RemoveAurasDueToSpell(SPELL_PHASE_SHIFTED);
        me->RemoveAurasDueToSpell(SPELL_DRAW_POWER_DEBUFF);
        DCPandariaMSV::RemoveAuraFor(me, SPELL_OVERLOADED);
        StartVortex();
    }

    void ExecuteRoomEvent(uint32 eventId)
    {
        switch (eventId)
        {
            case EVENT_CHECK_ROOM:
                if (DCPandariaMSV::IsWipe(me->GetMap(), ElegonPlace, ElegonRoomRadius))
                {
                    EnterEvadeMode(EVADE_REASON_NO_HOSTILES);
                    return;
                }

                _roomEvents.Repeat(2s);
                break;
            case EVENT_PLATFORM:
                UpdatePlatform();
                _roomEvents.Repeat(500ms);
                break;
            case EVENT_ELEGON_BERSERK:
                DCPandaria::SayIfText(me, TALK_BERSERK);
                DoCastSelf(SPELL_BERSERK, true);
                _roomEvents.ScheduleEvent(EVENT_THE_END, 5s);
                break;
            case EVENT_THE_END:
                me->InterruptNonMeleeSpells(true);
                DoCastSelf(SPELL_CATASTROPHIC_ANOMALY_END);
                _roomEvents.Repeat(15s);
                break;
            case EVENT_DRAW_POWER:
                DrawPower();
                break;
            case EVENT_SPAWN_CHARGES:
                SpawnCharges();
                break;
            case EVENT_FLOOR_OFF:
                SetFloor(false);
                DCPandaria::SayIfText(me, TALK_FLOOR_OFF);
                DCPandaria::SayIfText(me, TALK_CONDUITS_ON, nullptr, 2s);
                break;
            case EVENT_FLOOR_ON:
                EndOverload();
                break;
            case EVENT_UNSTABLE_ENERGY:
                DoCastSelf(SPELL_UNSTABLE_ENERGY_DAMAGE, true);
                _roomEvents.Repeat(4s);
                break;
            case EVENT_ENERGY_CASCADE:
                LaunchCascade();
                _roomEvents.Repeat(5s);
                break;
            default:
                break;
        }
    }

    // The one he hates most has to stand near him, or another takes his place; if nobody does, he pulls them all in.
    void CheckMelee()
    {
        ThreatManager& threat = me->GetThreatMgr();
        threat.ClearFixate();
        Unit* victim = me->SelectVictim();
        if (victim && me->IsWithinMeleeRange(victim))
        {
            _nobodyNear = 0;
            return;
        }

        for (Player* player : GetElegonFighters(me))
            if (me->IsWithinMeleeRange(player))
            {
                _nobodyNear = 0;
                threat.AddThreat(player, 1.0f);
                threat.FixateTarget(player);
                return;
            }

        if (++_nobodyNear < 2)
            return;

        _nobodyNear = 0;
        DoCastSelf(SPELL_GRASPING_TENDRILS);
    }

    // A mark on the ground; three seconds later the bolt strikes there and leaves a spark.
    void LaunchCascade()
    {
        std::vector<Player*> players = GetElegonFighters(me);
        if (players.empty())
            return;

        Player* target = Acore::Containers::SelectRandomContainerElement(players);
        Creature* mark = me->SummonTrigger(target->GetPositionX(), target->GetPositionY(), target->GetPositionZ(), 0.0f,
            5 * IN_MILLISECONDS, true);
        if (!mark)
            return;

        mark->CastSpell(mark, SPELL_LANDING_MARK, true);
        DCPandariaMSV::Pulse(mark, 3s, [](Unit* self)
        {
            Creature* elegon = GetElegonInFight(self);
            if (!elegon)
                return false;

            for (Player* player : DCPandariaMSV::GetFighters(self->GetMap(), *self, 5.0f))
                DCPandariaMSV::StrikeWith(elegon, player, SPELL_ENERGY_CASCADE_DAMAGE,
                    DCPandariaMSV::IsBot(player) ? 0.5f : 1.0f);

            if (boss_elegon* ai = CAST_AI(boss_elegon, elegon->AI()))
                ai->SummonSpark(*self);

            return false;
        });
    }

    void SummonSpark(Position const& position)
    {
        if (_phase == PHASE_OVERLOAD && summons.GetEntryCount(NPC_COSMIC_SPARK) < (Is25ManRaid() ? 18u : 10u))
            me->SummonCreature(NPC_COSMIC_SPARK, position, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5 * IN_MILLISECONDS);
    }

    // The floor

    void SetFloor(bool on)
    {
        _floorIsOn = on;
        GOState const state = on ? GO_STATE_READY : GO_STATE_ACTIVE;
        if (GameObject* floor = instance ? instance->GetGameObject(DATA_ENERGY_PLATFORM) : nullptr)
            if (floor->GetGoState() != state)
                floor->SetGoState(state);

        std::vector<uint32> scenery = { GO_TITAN_RING_1, GO_TITAN_RING_2, GO_TITAN_RING_3 };
        for (uint32 entry = GO_MOGU_RUNE_FIRST; entry <= GO_MOGU_RUNE_LAST; ++entry)
            scenery.push_back(entry);

        std::list<GameObject*> objects;
        me->GetGameObjectListWithEntryInGrid(objects, scenery, 60.0f);
        for (GameObject* object : objects)
            if (object->GetGoState() != state)
                object->SetGoState(state);
    }

    void UpdatePlatform()
    {
        for (Player* player : GetElegonFighters(me))
        {
            bool const bot = DCPandariaMSV::IsBot(player);
            if (player->GetPositionZ() < DeadlyDepth)
            {
                // Levitation and the like do not help over the shaft.
                if (!bot)
                {
                    player->KillSelf();
                    continue;
                }

                SetDownAtRim(player);
            }
            else if (!_floorIsOn && bot && IsOnFloor(*player))
                SetDownAtRim(player);

            UpdateTouch(player, _floorIsOn && IsOnFloor(*player), bot);
        }
    }

    static void SetDownAtRim(Player* player)
    {
        Position const place = DCPandariaMSV::PointFrom(ElegonPlace, RimRadius, ElegonPlace.GetAngle(player));
        player->NearTeleportTo(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ() + 0.5f,
            player->GetOrientation());
    }

    static void UpdateTouch(Player* player, bool onFloor, bool bot)
    {
        bool const touched = DCPandariaMSV::HasAuraFor(player, SPELL_TOUCH_OF_THE_TITANS);
        if (!onFloor)
        {
            if (touched)
                RemoveTouch(player);

            return;
        }

        if (touched && bot)
            if (Aura* overcharged = DCPandariaMSV::GetAuraFor(player, SPELL_OVERCHARGED_STACKS))
                if (overcharged->GetStackAmount() >= BOT_OVERCHARGED_STACKS)
                    overcharged->Remove();

        if (!touched)
        {
            player->CastSpell(player, SPELL_TOUCH_OF_THE_TITANS, true);
            player->CastSpell(player, SPELL_OVERCHARGED, true);
        }
    }

    static void RemoveTouch(Player* player)
    {
        for (uint32 spellId : { SPELL_TOUCH_OF_THE_TITANS, SPELL_OVERCHARGED, SPELL_OVERCHARGED_STACKS })
            DCPandariaMSV::RemoveAuraFor(player, spellId);
    }

    void ClearPlayers()
    {
        for (uint32 spellId : { SPELL_TOUCH_OF_THE_TITANS, SPELL_OVERCHARGED, SPELL_OVERCHARGED_STACKS,
            SPELL_CLOSED_CIRCUIT, SPELL_DESTABILIZING_ENERGIES, SPELL_DESTABILIZED })
            DCPandariaMSV::RemoveAuraFromPlayers(me, spellId);
    }

    std::list<Creature*> GetFoci() const
    {
        std::list<Creature*> foci;
        me->GetCreatureListWithEntryInGrid(foci, NPC_EMPYREAL_FOCUS, 80.0f);
        return foci;
    }

    void TellFoci(int32 action)
    {
        for (Creature* focus : GetFoci())
            DCPandariaMSV::SendAction(focus, action);
    }

    void PlaceChest()
    {
        uint32 const smallChest = IsHeroic() ? GO_CACHE_10_HEROIC : GO_CACHE_10;
        uint32 chestEntry = smallChest;
        if (Is25ManRaid())
            chestEntry = IsHeroic() ? GO_CACHE_25_HEROIC : GO_CACHE_25;

        if (!sObjectMgr->GetGameObjectTemplate(chestEntry))
            chestEntry = smallChest;

        // On the rim, on the way back to the door. The floor has no path mesh, so bots could not walk to it there.
        Position const place = DCPandariaMSV::PointFrom(ElegonPlace, RimRadius, ElegonPlace.GetOrientation());
        GameObject* chest = me->SummonGameObject(chestEntry, place.GetPositionX(), place.GetPositionY(),
            place.GetPositionZ(), place.GetOrientation(), 0.0f, 0.0f, 0.0f, 0.0f, CHEST_LIFETIME);
        if (!chest)
            return;

        // It outlives the corpse and is for the group that killed him.
        me->RemoveGameObject(chest, false);
        chest->SetSpellId(1);
        chest->SetLootRecipient(me);
    }

    EventMap _roomEvents;
    EventMap _introEvents;
    DCPandariaMSV::AimedCast _aimed;
    ElegonPhases _phase = PHASE_ASLEEP;
    uint32 _sleepTimer = 2 * IN_MILLISECONDS;
    uint32 _botSeconds = 0;
    int32 _nextDraw = 85;                           // health in percent at which he draws power, 0 when he is through
    uint32 _round = 0;
    uint32 _fociDestroyed = 0;
    uint32 _nobodyNear = 0;
    bool _drawsPower = false;
    bool _floorIsOn = true;
    bool _introRuns = false;
    bool _awake = false;
};

// 60776 - Empyreal Focus
struct npc_empyreal_focus : public ScriptedAI
{
    npc_empyreal_focus(Creature* creature) : ScriptedAI(creature)
    {
        me->SetCombatMovement(false);
        me->SetControlled(true, UNIT_STATE_ROOT);
        Close();
    }

    void AttackStart(Unit* /*target*/) override { }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void DoAction(int32 action) override
    {
        if (action == ACTION_ENCOUNTER_RESET)
            Close();
        else if (action == ACTION_FOCUS_ACTIVATE)
            _openTimer = 6 * IN_MILLISECONDS;
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/) override
    {
        // It burns out, it does not vanish.
        if (damage < me->GetHealth())
            return;

        damage = 0;
        _burntOut = _open;
    }

    void UpdateAI(uint32 diff) override
    {
        if (_burntOut)
        {
            Close();
            DCPandariaMSV::SendAction(GetElegonInFight(me), ACTION_FOCUS_DIED);
            return;
        }

        if (!_openTimer)
            return;

        if (_openTimer > diff)
        {
            _openTimer -= diff;
            return;
        }

        _openTimer = 0;
        if (GetElegonInFight(me))
            Open();
    }

private:
    void Open()
    {
        _open = true;
        me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
        me->SetInCombatWithZone();

        // The beam to the focus on the other side.
        std::list<Creature*> foci;
        me->GetCreatureListWithEntryInGrid(foci, NPC_EMPYREAL_FOCUS, 120.0f);
        Creature* opposite = nullptr;
        for (Creature* focus : foci)
            if (focus != me && (!opposite || me->GetExactDist2d(focus) > me->GetExactDist2d(opposite)))
                opposite = focus;

        if (opposite)
        {
            me->SetGuidValue(UNIT_FIELD_CHANNEL_OBJECT, opposite->GetGUID());
            me->SetUInt32Value(UNIT_CHANNEL_SPELL, SPELL_ENERGY_CONDUIT_BEAM);
        }
    }

    void Close()
    {
        _open = false;
        _burntOut = false;
        _openTimer = 0;
        me->SetGuidValue(UNIT_FIELD_CHANNEL_OBJECT, ObjectGuid::Empty);
        me->SetUInt32Value(UNIT_CHANNEL_SPELL, 0);
        me->RemoveAllAuras();
        me->CombatStop(true);
        DCPandariaMSV::MakeProp(me);
        me->SetHealth(me->GetMaxHealth());
    }

    uint32 _openTimer = 0;
    bool _open = false;
    bool _burntOut = false;
};

// 60913 - Energy Charge: runs to its focus
struct npc_energy_charge : public ScriptedAI
{
    npc_energy_charge(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetDisableGravity(true);
    }

    void AttackStart(Unit* /*target*/) override { }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    // Its focus, and the round: every round is a fifth faster.
    void SetGUID(ObjectGuid const& guid, int32 round) override
    {
        Creature* focus = ObjectAccessor::GetCreature(*me, guid);
        if (!focus)
            return;

        me->SetInCombatWithZone();
        me->SetGuidValue(UNIT_FIELD_CHANNEL_OBJECT, guid);
        me->SetUInt32Value(UNIT_CHANNEL_SPELL, SPELL_CORE_BEAM);
        Position goal = focus->GetPosition();
        me->GetMotionMaster()->MovePoint(POINT_FOCUS, goal, FORCED_MOVEMENT_NONE,
            2.5f * (1.0f + 0.2f * float(std::max(0, round - 1))), false);
    }

    void MovementInform(uint32 type, uint32 pointId) override
    {
        if (type == POINT_MOTION_TYPE && pointId == POINT_FOCUS)
            _arrived = true;
    }

    void JustDied(Unit* /*killer*/) override
    {
        Creature* elegon = GetElegonInFight(me);
        if (!elegon)
            return;

        for (Player* player : GetElegonFighters(me))
            DCPandariaMSV::StrikeWith(elegon, player, SPELL_DISCHARGE);
    }

    void UpdateAI(uint32 /*diff*/) override
    {
        if (!_arrived)
            return;

        // Elegon's answer removes all charges, this one too.
        _arrived = false;
        me->DespawnOrUnsummon(1ms);
        DCPandariaMSV::SendAction(GetElegonInFight(me), ACTION_CHARGE_ARRIVED);
    }

private:
    bool _arrived = false;
};

// 60793 - Celestial Protector
struct npc_celestial_protector : public ScriptedAI
{
    npc_celestial_protector(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        me->SetInCombatWithZone();
        if (Player* player = me->SelectNearestPlayer(100.0f))
            AttackStart(player);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/) override
    {
        if (_annihilates)
            damage = 0;
        else if (damage >= me->GetHealth() || me->HealthBelowPctDamaged(2, damage))
        {
            damage = 0;
            _annihilates = true;
        }
    }

    void UpdateAI(uint32 diff) override
    {
        if (!GetElegonInFight(me))
        {
            me->DespawnOrUnsummon(1ms);
            return;
        }

        if (_annihilates)
        {
            UpdateAnnihilation(diff);
            return;
        }

        if (_edgeTimer > diff)
            _edgeTimer -= diff;
        else
        {
            _edgeTimer = 1 * IN_MILLISECONDS;
            CheckEdge();
        }

        if (!UpdateVictim())
            return;

        if (me->HasUnitState(UNIT_STATE_CASTING))
        {
            _arcTimer -= std::min(_arcTimer, diff);
            return;
        }

        if (_arcTimer > diff)
            _arcTimer -= diff;
        else
        {
            _arcTimer = 30 * IN_MILLISECONDS;
            DoCastSelf(SPELL_ARCING_ENERGY);
        }

        DoMeleeAttackIfReady();
    }

private:
    // On the floor it is as strong and as vulnerable as the players; off the floor it is nearly out of reach.
    void CheckEdge()
    {
        bool const onFloor = IsOnFloor(*me);
        bool const weak = me->HealthBelowPct(25);
        if (weak && !_flux)
        {
            _flux = true;
            DoCastSelf(SPELL_STABILITY_FLUX, true);
        }

        bool const eclipsed = !onFloor && !weak;
        if (eclipsed != me->HasAura(SPELL_ECLIPSE))
        {
            if (eclipsed)
                me->AddAura(SPELL_ECLIPSE, me);
            else
                me->RemoveAurasDueToSpell(SPELL_ECLIPSE);
        }

        if (onFloor != me->HasAura(SPELL_TOUCH_OF_THE_TITANS))
        {
            if (onFloor)
                me->AddAura(SPELL_TOUCH_OF_THE_TITANS, me);
            else
                me->RemoveAurasDueToSpell(SPELL_TOUCH_OF_THE_TITANS);
        }
    }

    void UpdateAnnihilation(uint32 diff)
    {
        if (!_annihilationTimer)
        {
            _annihilationTimer = 4300;
            me->InterruptNonMeleeSpells(true);
            me->SetReactState(REACT_PASSIVE);
            me->AttackStop();
            me->GetMotionMaster()->Clear();
            me->StopMoving();
            me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
            DoCastSelf(SPELL_TOTAL_ANNIHILATION);
            return;
        }

        if (_annihilationTimer > diff)
        {
            _annihilationTimer -= diff;
            return;
        }

        // With normal difficulty the spell hits everybody by itself.
        if (me->GetMap()->IsHeroic())
            HitTheSameSide();

        me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        DCPandariaMSV::KillForPlayers(me);
    }

    void HitTheSameSide()
    {
        bool const onFloor = IsOnFloor(*me);
        std::vector<Player*> victims;
        std::vector<Player*> bots;
        std::size_t botCount = 0;
        for (Player* player : GetElegonFighters(me))
        {
            if (!DCPandariaMSV::IsBot(player))
            {
                if (IsOnFloor(*player) == onFloor)
                    victims.push_back(player);

                continue;
            }

            ++botCount;
            if (!player->HasAura(SPELL_DESTABILIZED))
                bots.push_back(player);
        }

        // Bots do not take turns by themselves. A protector comes every 30 seconds, the debuff lasts two minutes.
        std::size_t const quarter = (botCount + 3) / 4;
        if (bots.size() > quarter)
            Acore::Containers::RandomResize(bots, quarter);

        victims.insert(victims.end(), bots.begin(), bots.end());
        if (victims.empty())
        {
            DoCastSelf(SPELL_CATASTROPHIC_ANOMALY, true);
            return;
        }

        for (Player* player : victims)
        {
            if (player->HasAura(SPELL_DESTABILIZED))
            {
                Unit::Kill(me, player);
                continue;
            }

            DCPandariaMSV::StrikeWith(me, player, SPELL_TOTAL_ANNIHILATION_HIT);
            if (!player->IsAlive())
                continue;

            me->AddAura(SPELL_DESTABILIZED, player);
            Aura* energies = me->AddAura(DCPandariaMSV::SpellFor(me, SPELL_DESTABILIZING_ENERGIES), player);
            if (!energies)
                continue;

            energies->SetMaxDuration(15 * IN_MILLISECONDS);
            energies->SetDuration(15 * IN_MILLISECONDS);
            // The protector is gone in a moment; the player looks after it himself.
            DCPandariaMSV::Pulse(player, 500ms, [](Unit* self)
            {
                if (!DCPandariaMSV::HasAuraFor(self, SPELL_DESTABILIZING_ENERGIES))
                    return false;

                if (!self->HealthAbovePct(80))
                    return true;

                DCPandariaMSV::RemoveAuraFor(self, SPELL_DESTABILIZING_ENERGIES);
                return false;
            });
        }
    }

    uint32 _edgeTimer = 1 * IN_MILLISECONDS;
    uint32 _arcTimer = 10 * IN_MILLISECONDS;
    uint32 _annihilationTimer = 0;
    bool _flux = false;
    bool _annihilates = false;
};

// 62618 - Cosmic Spark
struct npc_cosmic_spark : public ScriptedAI
{
    // Without flight it finds no way to a victim on the floor, and then it cannot be hurt.
    npc_cosmic_spark(Creature* creature) : ScriptedAI(creature)
    {
        me->SetCanFly(true);
        me->SetDisableGravity(true);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        me->SetInCombatWithZone();
        if (Player* player = me->SelectNearestPlayer(100.0f))
            AttackStart(player);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        if (!GetElegonInFight(me))
        {
            me->DespawnOrUnsummon(1ms);
            return;
        }

        if (_edgeTimer > diff)
            _edgeTimer -= diff;
        else
        {
            _edgeTimer = 1 * IN_MILLISECONDS;
            if (!IsOnFloor(*me))
                me->RemoveAurasDueToSpell(SPELL_TOUCH_OF_THE_TITANS);
            else if (!me->HasAura(SPELL_TOUCH_OF_THE_TITANS))
                me->AddAura(SPELL_TOUCH_OF_THE_TITANS, me);
        }

        if (!UpdateVictim())
            return;

        if (_trapTimer > diff)
            _trapTimer -= diff;
        else
        {
            _trapTimer = 60 * IN_MILLISECONDS;
            if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 100.0f, true))
                me->AddAura(SPELL_ICE_TRAP, target);
        }

        DoMeleeAttackIfReady();
    }

private:
    uint32 _edgeTimer = 1 * IN_MILLISECONDS;
    uint32 _trapTimer = 10 * IN_MILLISECONDS;
};

// 211650 - Celestial Control Console
struct go_celestial_control_console : public GameObjectAI
{
    go_celestial_control_console(GameObject* go) : GameObjectAI(go) { }

    bool GossipHello(Player* player, bool reportUse) override
    {
        if (reportUse)
            return false;

        InstanceScript* instance = me->GetInstanceScript();
        if (!instance || (!instance->IsBossDone(DATA_SPIRIT_KINGS) && !player->IsGameMaster()))
            return true;

        DCPandariaMSV::SendAction(instance->GetCreature(DATA_ELEGON), ACTION_CONSOLE_USED);
        return true;
    }
};

// 118313, 122741 - Radiating Energies: the players outside, or inside, 36 yards
class spell_radiating_energies : public SpellScript
{
    PrepareSpellScript(spell_radiating_energies);

    void KeepSide(std::list<WorldObject*>& targets)
    {
        Unit* caster = GetCaster();
        bool const outside = GetSpellInfo()->Id == DCPandariaMSV::SpellFor(caster, SPELL_RADIATING_OUTSIDE);
        targets.remove_if([caster, outside](WorldObject const* target)
        {
            return !target->IsPlayer() || (caster->GetExactDist2d(target) >= InnerVortexRadius) != outside;
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_radiating_energies::KeepSide, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENTRY);
    }
};

// 127362 - Grasping Energy Tendrils: hurts and pulls everybody to Elegon
class spell_grasping_energy_tendrils : public SpellScript
{
    PrepareSpellScript(spell_grasping_energy_tendrils);

    void KeepPlayers(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject const* target) { return !target->IsPlayer(); });
    }

    // MoP's force cast (129724) is a pull this client's spell has no form for.
    void Pull(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
        Unit* target = GetHitUnit();
        if (!target || target->GetExactDist2d(&ElegonPlace) < 14.0f)
            return;

        Position const place = DCPandariaMSV::PointFrom(ElegonPlace, 12.0f, ElegonPlace.GetAngle(target));
        target->GetMotionMaster()->MoveJump(place, std::max(12.0f, target->GetExactDist2d(&place)), 10.0f);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_grasping_energy_tendrils::KeepPlayers,
            EFFECT_ALL, TARGET_UNIT_SRC_AREA_ENTRY);
        OnEffectHitTarget += SpellEffectFn(spell_grasping_energy_tendrils::Pull, EFFECT_0, SPELL_EFFECT_FORCE_CAST);
    }
};

// 117912 - Stability Flux: in heroic mode only the players on the protector's side of the edge
class spell_stability_flux : public SpellScript
{
    PrepareSpellScript(spell_stability_flux);

    void KeepSide(std::list<WorldObject*>& targets)
    {
        Unit* caster = GetCaster();
        if (!caster->GetMap()->IsHeroic())
            return;

        bool const onFloor = IsOnFloor(*caster);
        targets.remove_if([onFloor](WorldObject const* target) { return IsOnFloor(*target) != onFloor; });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_stability_flux::KeepSide, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

void AddSC_boss_elegon_dc()
{
    RegisterMSVCreatureAI(boss_elegon);
    RegisterMSVCreatureAI(npc_empyreal_focus);
    RegisterMSVCreatureAI(npc_energy_charge);
    RegisterMSVCreatureAI(npc_celestial_protector);
    RegisterMSVCreatureAI(npc_cosmic_spark);
    RegisterMSVGameObjectAI(go_celestial_control_console);
    RegisterSpellScript(spell_radiating_energies);
    RegisterSpellScript(spell_grasping_energy_tendrils);
    RegisterSpellScript(spell_stability_flux);
}
