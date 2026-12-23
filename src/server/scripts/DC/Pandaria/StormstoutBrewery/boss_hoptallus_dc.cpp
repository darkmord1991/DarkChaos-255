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
 * Stormstout Brewery: Hoptallus, his virmen and the Nibbler.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/StormstoutBrewery/boss_hoptallus.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 * Second opinion: SylvaniaCore (2f6ddb61) for the cap on the pre-event waves.
 *
 *   boss_hoptallus                 56717
 *   npc_sb_hopling                 56631, 59458, 59459, 59461 Hopling
 *   npc_explosive_hopper           56718 Hopper
 *   npc_carrot_breath_stalker      59018 Tracking Carrot
 *   npc_nibbler                    65392
 *   spell_hammer_smash             111666 Smash!
 *   spell_carrot_breath            112944 Carrot Breath
 *   spell_furlwind                 112992 Furlwind
 *   spell_sb_explosive_brew        114291 Explosive Brew
 *
 * DC deltas vs LoA:
 *   * Summons of the fight join it when they land (BossAI::JustSummoned); LoA's check meant to keep them off the
 *     ledge run was always true, so its fight summons ran away along the ledge unless something pulled them.
 *     The pre-event waves run the ledge and jump into the water as in LoA; Hoptallus skips a wave while nobody
 *     is within 60 yards or 20 of his summons are out (SylvaniaCore).
 *   * One wave of hoplings and one of hoppers per Screech (LoA's extra waves only came while the intro ran).
 *   * Entries without a template in DC are replaced: the fifth hopling (59460) by 59461, the Hammer Bopper (59426)
 *     by the Hopper. So there is no hammer to pick up; Smash! (111666) is still scripted for its binding, but its
 *     override bar (111662, misc 341) has no 3.3.5 equivalent. npc_hammer, npc_hammer_bopper are not ported.
 *   * The ledge run is one MovePointByPath (MovementInform at its end) instead of a raw spline and a timer.
 *   * Carrot Breath holds his facing with DisableRotate (LoA: UNIT_STATE_CANNOT_TURN); the Tracking Carrot turns
 *     him with SetFacingTo at every step.
 *   * Not cast: the keg scene (114366, no effects in 3.3.5) and the cosmetic earthquake (114928, radius index 28:
 *     every unit in the map). The two achievement spells (116271, 116286) reach the whole map as well: their aura
 *     is added to the players instead. There are no achievement criteria for them in DC.
 *   * The Nibbler carries the carrot pile as its own Carrot Door aura (116005): the bunny cannot ride it (93970
 *     needs a vehicle). The carrot door itself opens with Hoptallus done (instance door table).
 *   * Hoptallus, the brewmaster ghosts (59075) and the Nibbler have no creature_text in the dungeon: SayIfText.
 */

#include "CreatureScript.h"
#include "GameObject.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "MoveSplineInit.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "TemporarySummon.h"
#include "../pandaria_script_helpers.h"
#include "stormstout_brewery_dc.h"
#include <algorithm>
#include <cmath>
#include <iterator>
#include <list>
#include <vector>

namespace StormstoutBrewery::Hoptallus
{
enum Spells
{
    SPELL_HOPPER_ANIM_REPLACEMENT   = 114284,
    SPELL_BLINKING_COSMETIC_AURA    = 114287,
    SPELL_LIT_FUSE                  = 114290,
    SPELL_EXPLOSIVE_BREW            = 114291,
    SPELL_SMASH_AURA                = 111662,
    SPELL_HOPTALLUS_INTRO_SOUND     = 106790,
    SPELL_HOPTALLUS_SCREECH         = 114367,
    SPELL_FURLWIND                  = 112992,
    SPELL_CARROT_BREATH             = 112944,
    SPELL_SUMMON_BREATH_STALKER     = 112956,
    SPELL_SMASH_ACHIEVEMENT         = 116286,
    SPELL_CLINGER_ACHIEVEMENT       = 116271
};

enum Events
{
    // boss
    EVENT_FURLWIND                  = 1,
    EVENT_CARROT_BREATH,
    EVENT_SCREECH,
    EVENT_ENTER_COMBAT,
    EVENT_SUMMON_HOPLINGS,
    EVENT_SUMMON_HOPPERS,

    // hoplings and hoppers
    EVENT_HOP_MOVE_RANDOM,
    EVENT_HOP_JUMP_TO_WATER,
    EVENT_HOP_CHECK_POS,
    EVENT_HOPPER_EXPLODE,

    // Tracking Carrot
    EVENT_CARROT_STEP,

    // Nibbler
    EVENT_NIBBLER_CHECK,
    EVENT_NIBBLER_MOVE,
    EVENT_NIBBLER_JUMP,
    EVENT_NIBBLER_TALK_PANDA
};

enum Texts
{
    TALK_AGGRO                      = 0,    // Oh yeah!
    TALK_FURLWIND                   = 1,    // Gonna spins around!
    TALK_CARROT_BREATH              = 2,    // Urp... eats too many carrots...
    TALK_DEATH                      = 3,    // You have... turnip... for a head...
    TALK_SCREECH                    = 4,    // Hoptallus lets out a loud screech! The virmen are coming!
    TALK_SLAY                       = 5     // You die!
};

enum Points
{
    POINT_HOPTALLUS_JUMP            = 1,
    POINT_HOP_LANDED                = 2,
    POINT_HOP_PATH_END              = 3,
    POINT_HOP_WATER                 = 4,
    POINT_CARROT_STEP               = 5
};

Position const HoptallusHopPos = { -698.62f, 1259.4f, 162.79f, 0.24f };

Position const HoplingSpawns[5] =
{
    { -719.31f, 1248.27f, 166.8f, 0.24f },
    { -719.95f, 1250.89f, 166.8f, 0.24f },
    { -720.66f, 1253.79f, 166.8f, 0.24f },
    { -721.25f, 1256.18f, 166.8f, 0.24f },
    { -721.94f, 1259.02f, 166.8f, 0.24f }
};

Position const HopperSpawns[4] =
{
    { -726.7f,  1257.9f,  166.8f, 0.24f },
    { -720.86f, 1253.44f, 166.8f, 0.24f },
    { -726.86f, 1247.41f, 166.8f, 0.25f },
    { -719.38f, 1255.37f, 166.8f, 0.25f }
};

Position const NibblerWaypoints[12] =
{
    { -704.96f, 1292.42f, 162.7f,  4.95f },
    { -698.4f,  1267.73f, 162.7f,  4.97f },
    { -690.44f, 1254.47f, 162.8f,  5.32f },
    { -683.54f, 1252.15f, 162.82f, 6.0f  },     // picks up the carrots
    { -663.1f,  1256.7f,  154.8f,  5.86f },
    { -653.1f,  1242.9f,  154.8f,  4.91f },
    { -639.69f, 1192.53f, 139.15f, 0.28f },     // jumps from here
    { -601.1f,  1201.59f, 138.5f,  4.85f },
    { -598.2f,  1188.0f,  138.65f, 4.7f  },
    { -598.4f,  1151.8f,  138.3f,  4.86f },
    { -592.1f,  1127.8f,  138.5f,  4.98f },
    { -566.1f,  1102.2f,  142.1f,  5.44f }
};

uint32 const HoplingEntries[5] = { NPC_HOPLING_1, NPC_HOPLING_2, NPC_HOPLING_4, NPC_HOPLING_3, NPC_HOPLING_5 };
uint32 const HopperEntries[2] = { NPC_EXPLOSIVE_HOPPER, NPC_HAMMER_BOPPER };

uint32 const NibblerPickUpPoint = 3;
uint32 const NibblerJumpPoint = 6;
uint32 const NibblerLastPoint = 11;

float const CarrotBreathStepZ = 162.784f;
float const CarrotBreathRadius = 10.0f;
float const HopperWaterZ = 134.28f;
uint32 const MaxHoptallusSummons = 20;

uint32 GetTemplatedEntry(uint32 entry, uint32 fallback)
{
    return sObjectMgr->GetCreatureTemplate(entry) ? entry : fallback;
}

// The achievement spells reach the whole map: their aura goes to the players only.
void AddAuraToPlayersInMap(Unit* source, uint32 spellId)
{
    for (auto const& ref : source->GetMap()->GetPlayers())
        if (Player* player = ref.GetSource())
            if (player->IsAlive() && !player->IsGameMaster())
                player->AddAura(spellId, player);
}

// LoA's InitPathForHopplings: along the ledge to the pool, every point a little off the line.
void MoveAlongHoplingPath(Creature* hopling)
{
    Movement::PointsArray path;
    path.reserve(std::size(HoplingPath) + 1);
    path.emplace_back(hopling->GetPositionX(), hopling->GetPositionY(), hopling->GetPositionZ());

    for (Position const& point : HoplingPath)
    {
        float x = 0.0f;
        float y = 0.0f;
        float z = 0.0f;
        hopling->GetRandomPoint(point, 3.0f, x, y, z);
        path.emplace_back(x, y, z);
    }

    hopling->GetMotionMaster()->MovePointByPath(POINT_HOP_PATH_END, path);
}

void JumpIntoTheWater(Creature* hopling)
{
    float x = 0.0f;
    float y = 0.0f;
    DCPandariaSSB::GetPositionWithDistInOrientation(hopling, frand(80.0f, 95.0f), frand(1.94f, 4.38f), x, y);
    hopling->GetMotionMaster()->MoveJump(x, y, HopperWaterZ, 15.0f, 9.0f, POINT_HOP_WATER);
}

struct boss_hoptallus : public BossAI
{
    boss_hoptallus(Creature* creature) : BossAI(creature, DATA_HOPTALLUS) { }

    void InitializeAI() override
    {
        // Read before Reset(): _Reset() puts the encounter back to NOT_STARTED.
        bool const introRunning = instance && instance->GetBossState(DATA_HOPTALLUS) == SPECIAL;

        BossAI::InitializeAI();
        me->setActive(true);

        if (instance && instance->GetBossState(DATA_HOPTALLUS) != DONE)
            if (Creature* bunny = me->FindNearestCreature(NPC_BARREL_TOSS_BUNNY, 45.0f))
                if (!bunny->HasAura(SPELL_CARROT_DOOR))
                    bunny->AddAura(SPELL_CARROT_DOOR, bunny);

        if (_introStarted)
            return;

        me->SetImmuneToPC(true);
        me->SetUnitFlag(UNIT_FLAG_PACIFIED);

        if (introRunning && me->IsAlive())
            InitJump();
    }

    void Reset() override
    {
        bool const introPending = events.HasTimeUntilEvent(EVENT_ENTER_COMBAT);

        _Reset();
        DCPandariaSSB::HoldFacing(me, false);

        // _Reset() clears the events: the intro still has to end.
        if (introPending)
            events.ScheduleEvent(EVENT_ENTER_COMBAT, 8s);
        else if (_introStarted)
            me->SetReactState(REACT_AGGRESSIVE);
    }

    void MoveInLineOfSight(Unit* who) override
    {
        // The x check keeps him from starting when someone walks by behind the kegs (LoA).
        if (!_introStarted && who->IsPlayer() && who->GetDistance(me) < 20.0f && who->GetPositionX() > -705.0f)
            InitJump();

        BossAI::MoveInLineOfSight(who);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == EFFECT_MOTION_TYPE && id == POINT_HOPTALLUS_JUMP)
            me->HandleEmoteCommand(EMOTE_ONESHOT_ROAR);
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_HOPTALLUS_PRE_EVENT || _introStarted || me->IsEngaged())
            return;

        // SylvaniaCore: no wave while nobody is near or too many are out.
        if (summons.size() >= MaxHoptallusSummons || !me->SelectNearestPlayer(60.0f))
            return;

        SummonHoplings(urand(3, 4));
        SummonHoppers(urand(1, 2));
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);

        if (summon->GetEntry() != NPC_CARROT_BREATH_STALKER && me->IsEngaged())
            DoZoneInCombat(summon);
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        DCPandaria::SayIfText(me, TALK_AGGRO);

        events.ScheduleEvent(EVENT_SCREECH, 30s);
        events.ScheduleEvent(EVENT_FURLWIND, 10s, 16s);
        events.ScheduleEvent(EVENT_CARROT_BREATH, 15s, 30s);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            DCPandaria::SayIfText(me, TALK_SLAY);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        DCPandariaSSB::HoldFacing(me, false);
        BossAI::EnterEvadeMode(why);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        DCPandariaSSB::HoldFacing(me, false);
        DCPandaria::SayIfText(me, TALK_DEATH);

        if (instance)
            if (Creature* nibbler = instance->GetCreature(DATA_NIBBLER))
                if (nibbler->IsAIEnabled)
                    nibbler->AI()->DoAction(ACTION_NIBBLER_START);
    }

    void UpdateAI(uint32 diff) override
    {
        // LoA: nothing happens while he spins, breathes or casts; the intro timer runs out of combat.
        if (me->HasAura(SPELL_FURLWIND) || me->HasAura(SPELL_CARROT_BREATH) || me->HasUnitState(UNIT_STATE_CASTING))
            return;

        events.Update(diff);

        while (uint32 const eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_ENTER_COMBAT:
                    me->SetImmuneToPC(false);
                    me->RemoveUnitFlag(UNIT_FLAG_PACIFIED);
                    me->SetReactState(REACT_AGGRESSIVE);
                    DoZoneInCombat();
                    break;
                case EVENT_FURLWIND:
                    DoCastSelf(SPELL_FURLWIND);
                    DCPandaria::SayIfText(me, TALK_FURLWIND);
                    events.Repeat(40s, 50s);
                    return;
                case EVENT_CARROT_BREATH:
                    DoCastSelf(SPELL_SUMMON_BREATH_STALKER, true);
                    DoCast(SPELL_CARROT_BREATH);
                    DCPandaria::SayIfText(me, TALK_CARROT_BREATH);
                    events.Repeat(25s, 27s);
                    return;
                case EVENT_SCREECH:
                    events.ScheduleEvent(EVENT_SUMMON_HOPLINGS, 2s);
                    events.ScheduleEvent(EVENT_SUMMON_HOPPERS, 4s);
                    DoCastSelf(SPELL_HOPTALLUS_SCREECH, true);
                    DCPandaria::SayIfText(me, TALK_SCREECH);
                    events.Repeat(30s);
                    break;
                case EVENT_SUMMON_HOPLINGS:
                    SummonHoplings(4);
                    break;
                case EVENT_SUMMON_HOPPERS:
                    SummonHoppers(3);
                    break;
                default:
                    break;
            }
        }

        if (!UpdateVictim())
            return;

        DoMeleeAttackIfReady();
    }

private:
    void InitJump()
    {
        if (_introStarted)
            return;

        _introStarted = true;
        me->SetReactState(REACT_PASSIVE);

        if (GameObject* keg = me->FindNearestGameObject(GO_SHAKING_KEG, 50.0f))
            keg->UseDoorOrButton();

        if (instance)
            instance->SetBossState(DATA_HOPTALLUS, SPECIAL);

        DoCastSelf(SPELL_HOPTALLUS_INTRO_SOUND, true);
        me->SetHomePosition(HoptallusHopPos);
        me->GetMotionMaster()->MoveJump(HoptallusHopPos, 10.0f, 10.0f, POINT_HOPTALLUS_JUMP);
        events.ScheduleEvent(EVENT_ENTER_COMBAT, 8s);
    }

    void SummonHoplings(uint32 last)
    {
        for (int32 n = int32(std::min<uint32>(last, std::size(HoplingSpawns) - 1)); n >= 0; --n)
        {
            uint32 const entry = GetTemplatedEntry(HoplingEntries[n], NPC_HOPLING_1);
            if (Creature* hopling = me->SummonCreature(entry, HoplingSpawns[n], TEMPSUMMON_CORPSE_TIMED_DESPAWN,
                urand(2000, 5000)))
            {
                hopling->AddAura(SPELL_HOPPER_ANIM_REPLACEMENT, hopling);
                hopling->GetMotionMaster()->MoveJump(me->GetRandomNearPosition(10.0f), 15.0f, 15.0f, POINT_HOP_LANDED);
            }
        }
    }

    void SummonHoppers(uint32 last)
    {
        for (int32 n = int32(std::min<uint32>(last, std::size(HopperSpawns) - 1)); n >= 0; --n)
        {
            uint32 const entry = GetTemplatedEntry(HopperEntries[urand(0, 1)], NPC_EXPLOSIVE_HOPPER);
            if (Creature* hopper = me->SummonCreature(entry, HopperSpawns[n], TEMPSUMMON_CORPSE_TIMED_DESPAWN,
                urand(4000, 8000)))
                hopper->GetMotionMaster()->MoveJump(me->GetRandomNearPosition(10.0f), 10.0f, 10.0f, POINT_HOP_LANDED);
        }
    }

    bool _introStarted = false;
};

// The run of a pre-event hopling or hopper: down from the kegs, along the ledge, a little wandering, into the
// water. Fight summons are in combat when they land and skip it.
struct HoplingRunAI : public ScriptedAI
{
    HoplingRunAI(Creature* creature, float wanderDistance) : ScriptedAI(creature), _wanderDistance(wanderDistance) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        if (!me->IsInCombat())
            _runEvents.ScheduleEvent(EVENT_HOP_CHECK_POS, 5s);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _runEvents.Reset();
    }

    void EnterEvadeMode(EvadeReason /*why*/) override
    {
        me->DespawnOrUnsummon();
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (me->IsInCombat())
            return;

        if (type == EFFECT_MOTION_TYPE && id == POINT_HOP_LANDED)
            MoveAlongHoplingPath(me);
        else if (type == POINT_MOTION_TYPE && id == POINT_HOP_PATH_END)
            _runEvents.ScheduleEvent(EVENT_HOP_MOVE_RANDOM, 0ms);
        else if (type == EFFECT_MOTION_TYPE && id == POINT_HOP_WATER)
            me->DespawnOrUnsummon(1s);
    }

protected:
    void UpdateRun(uint32 diff)
    {
        _runEvents.Update(diff);

        while (uint32 const eventId = _runEvents.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_HOP_MOVE_RANDOM:
                    me->GetMotionMaster()->MoveRandom(_wanderDistance);
                    _runEvents.ScheduleEvent(EVENT_HOP_JUMP_TO_WATER, 3s, 8s);
                    break;
                case EVENT_HOP_JUMP_TO_WATER:
                    JumpIntoTheWater(me);
                    break;
                case EVENT_HOP_CHECK_POS:
                    // Still up on the kegs: the jump down failed.
                    if (me->GetPositionZ() > 164.0f)
                        me->DespawnOrUnsummon();
                    break;
                default:
                    break;
            }
        }
    }

private:
    EventMap _runEvents;
    float _wanderDistance;
};

struct npc_sb_hopling : public HoplingRunAI
{
    npc_sb_hopling(Creature* creature) : HoplingRunAI(creature, 3.0f) { }

    void UpdateAI(uint32 diff) override
    {
        UpdateRun(diff);

        if (!UpdateVictim())
            return;

        DoMeleeAttackIfReady();
    }
};

struct npc_explosive_hopper : public HoplingRunAI
{
    npc_explosive_hopper(Creature* creature) : HoplingRunAI(creature, 5.0f) { }

    void IsSummonedBy(WorldObject* summoner) override
    {
        me->AddAura(SPELL_HOPPER_ANIM_REPLACEMENT, me);
        HoplingRunAI::IsSummonedBy(summoner);
    }

    void JustEngagedWith(Unit* who) override
    {
        HoplingRunAI::JustEngagedWith(who);
        events.ScheduleEvent(EVENT_HOPPER_EXPLODE, 3s, 5s);
    }

    void UpdateAI(uint32 diff) override
    {
        UpdateRun(diff);

        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (events.ExecuteEvent() == EVENT_HOPPER_EXPLODE)
        {
            DoCastSelf(SPELL_LIT_FUSE, true);
            DoCastSelf(SPELL_BLINKING_COSMETIC_AURA, true);
            DoCastSelf(SPELL_EXPLOSIVE_BREW);
            // LoA: it keeps running at its target while the fuse burns.
            me->ClearUnitState(UNIT_STATE_CASTING);
        }

        DoMeleeAttackIfReady();
    }
};

// 59018 Tracking Carrot: circles around where it was summoned, Hoptallus breathes after it.
struct npc_carrot_breath_stalker : public ScriptedAI
{
    npc_carrot_breath_stalker(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        me->GetMotionMaster()->Clear();
        _centerX = me->GetPositionX();
        _centerY = me->GetPositionY();
        _arcPoint = 0;
        _counterClockwise = urand(0, 1) == 1;

        me->SetCanFly(true);
        me->SetDisableGravity(true);
        me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE);

        TurnHoptallus();
        events.ScheduleEvent(EVENT_CARROT_STEP, 1500ms);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == POINT_CARROT_STEP)
            events.ScheduleEvent(EVENT_CARROT_STEP, 100ms);
    }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);

        if (events.ExecuteEvent() != EVENT_CARROT_STEP)
            return;

        float const angle = _arcPoint * float(M_PI) / 16.0f;
        float const x = _centerX + CarrotBreathRadius * std::cos(angle);
        float const y = _counterClockwise ? _centerY - CarrotBreathRadius * std::sin(angle)
            : _centerY + CarrotBreathRadius * std::sin(angle);
        ++_arcPoint;

        me->GetMotionMaster()->MovePoint(POINT_CARROT_STEP, x, y, CarrotBreathStepZ, FORCED_MOVEMENT_NONE, 0.0f, 0.0f,
            false);
        TurnHoptallus();
    }

private:
    void TurnHoptallus()
    {
        if (!_instance)
            return;

        Creature* hoptallus = _instance->GetCreature(DATA_HOPTALLUS);
        if (!hoptallus || !hoptallus->IsAlive() || !hoptallus->HasAura(SPELL_CARROT_BREATH))
            return;

        hoptallus->SetGuidValue(UNIT_FIELD_CHANNEL_OBJECT, me->GetGUID());
        hoptallus->SetTarget(me->GetGUID());

        float const angle = hoptallus->GetAngle(me);
        hoptallus->SetOrientation(angle);
        hoptallus->SetFacingTo(angle);
    }

    InstanceScript* _instance;
    float _centerX = 0.0f;
    float _centerY = 0.0f;
    uint32 _arcPoint = 0;
    bool _counterClockwise = false;
};

// 65392: after Hoptallus, it eats its way through the carrot door and runs off with the carrots.
struct npc_nibbler : public ScriptedAI
{
    npc_nibbler(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()) { }

    void InitializeAI() override
    {
        me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        me->SetVisible(false);
        ScriptedAI::InitializeAI();
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_NIBBLER_START && !_started)
            events.ScheduleEvent(EVENT_NIBBLER_CHECK, 500ms);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if ((type != POINT_MOTION_TYPE && type != EFFECT_MOTION_TYPE) || id != _waypoint || id > NibblerLastPoint)
            return;

        switch (id)
        {
            case NibblerPickUpPoint:
                PickUpCarrots();
                break;
            case NibblerJumpPoint:
                PrepPandas();
                ++_waypoint;
                events.ScheduleEvent(EVENT_NIBBLER_JUMP, 100ms);
                return;
            case NibblerLastPoint:
                Cleanup();
                return;
            default:
                break;
        }

        ++_waypoint;
        events.ScheduleEvent(EVENT_NIBBLER_MOVE, 100ms);
    }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);

        while (uint32 const eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_NIBBLER_CHECK:
                    if (_instance && _instance->GetBossState(DATA_HOPTALLUS) == DONE)
                    {
                        _started = true;
                        _waypoint = 0;
                        me->SetVisible(true);
                        events.ScheduleEvent(EVENT_NIBBLER_MOVE, 100ms);
                    }
                    break;
                case EVENT_NIBBLER_MOVE:
                {
                    Position const& point = NibblerWaypoints[_waypoint];
                    me->GetMotionMaster()->MovePoint(_waypoint, point.GetPositionX(), point.GetPositionY(),
                        point.GetPositionZ(), FORCED_MOVEMENT_NONE, 0.0f, point.GetOrientation(), false);
                    break;
                }
                case EVENT_NIBBLER_JUMP:
                    me->GetMotionMaster()->MoveJump(NibblerWaypoints[_waypoint], 15.0f, 15.0f, _waypoint);
                    break;
                case EVENT_NIBBLER_TALK_PANDA:
                    if (_pandaIndex < _pandaGuids.size())
                    {
                        if (Creature* panda = ObjectAccessor::GetCreature(*me, _pandaGuids[_pandaIndex]))
                            DCPandaria::SayIfText(panda, uint8(_pandaIndex));

                        ++_pandaIndex;
                        events.Repeat(9500ms);
                    }
                    break;
                default:
                    break;
            }
        }
    }

private:
    void PickUpCarrots()
    {
        if (Creature* bunny = me->FindNearestCreature(NPC_BARREL_TOSS_BUNNY, 10.0f))
            bunny->RemoveAurasDueToSpell(SPELL_CARROT_DOOR);

        me->AddAura(SPELL_CARROT_DOOR, me);
    }

    void PrepPandas()
    {
        std::list<Creature*> pandas;
        me->GetCreatureListWithEntryInGrid(pandas, NPC_ANCESTRAL_BREWMASTER, 20.0f);

        _pandaGuids.clear();
        for (Creature* panda : pandas)
            _pandaGuids.push_back(panda->GetGUID());

        _pandaIndex = 0;
        events.ScheduleEvent(EVENT_NIBBLER_TALK_PANDA, 8s);
    }

    void Cleanup()
    {
        me->RemoveAurasDueToSpell(SPELL_CARROT_DOOR);
        me->SetVisible(false);
    }

    InstanceScript* _instance;
    std::vector<ObjectGuid> _pandaGuids;
    std::size_t _pandaIndex = 0;
    uint32 _waypoint = 0;
    bool _started = false;
};

// 111666 Smash!: knocks the virmen away and kills them (not the hoppers); one charge of the hammer is used.
class spell_hammer_smash : public SpellScript
{
    PrepareSpellScript(spell_hammer_smash);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject* target)
        {
            Unit const* unit = target->ToUnit();
            return unit && !unit->HasAura(SPELL_HOPPER_ANIM_REPLACEMENT);
        });

        if (targets.size() >= 100)
            if (Unit* caster = GetCaster())
                AddAuraToPlayersInMap(caster, SPELL_SMASH_ACHIEVEMENT);
    }

    void HandleKnockBackHit(SpellEffIndex /*effIndex*/)
    {
        if (Unit* target = GetHitUnit())
            if (target->IsAlive() && target->GetEntry() != NPC_EXPLOSIVE_HOPPER)
                target->KillSelf();
    }

    void HandleScriptHit(SpellEffIndex /*effIndex*/)
    {
        if (Unit* caster = GetCaster())
            caster->RemoveAuraFromStack(SPELL_SMASH_AURA);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_hammer_smash::HandleKnockBackHit, EFFECT_0, SPELL_EFFECT_KNOCK_BACK);
        OnEffectHitTarget += SpellEffectFn(spell_hammer_smash::HandleKnockBackHit, EFFECT_1, SPELL_EFFECT_KNOCK_BACK);
        OnEffectHit += SpellEffectFn(spell_hammer_smash::HandleScriptHit, EFFECT_2, SPELL_EFFECT_SCRIPT_EFFECT);
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_hammer_smash::FilterTargets, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENEMY);
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_hammer_smash::FilterTargets, EFFECT_1,
            TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

// 112944 Carrot Breath: Hoptallus stands still and follows the Tracking Carrot until the breath ends.
class spell_carrot_breath : public AuraScript
{
    PrepareAuraScript(spell_carrot_breath);

    void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (Creature* hoptallus = GetTarget()->ToCreature())
        {
            hoptallus->AttackStop();
            hoptallus->SetReactState(REACT_PASSIVE);
            DCPandariaSSB::HoldFacing(hoptallus, true);
        }
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Creature* hoptallus = GetTarget()->ToCreature();
        if (!hoptallus)
            return;

        DCPandariaSSB::HoldFacing(hoptallus, false);
        hoptallus->SetGuidValue(UNIT_FIELD_CHANNEL_OBJECT, ObjectGuid::Empty);
        hoptallus->SetReactState(REACT_AGGRESSIVE);

        std::list<Creature*> stalkers;
        hoptallus->GetCreatureListWithEntryInGrid(stalkers, NPC_CARROT_BREATH_STALKER, 40.0f);
        for (Creature* stalker : stalkers)
            stalker->DespawnOrUnsummon();
    }

    void Register() override
    {
        OnEffectApply += AuraEffectApplyFn(spell_carrot_breath::HandleApply, EFFECT_1,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
        OnEffectRemove += AuraEffectRemoveFn(spell_carrot_breath::HandleRemove, EFFECT_1,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
    }
};

// 112992 Furlwind: a self channel he keeps moving with.
class spell_furlwind : public AuraScript
{
    PrepareAuraScript(spell_furlwind);

    void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (Creature* hoptallus = GetTarget()->ToCreature())
            hoptallus->ClearUnitState(UNIT_STATE_CASTING);
    }

    void Register() override
    {
        OnEffectApply += AuraEffectApplyFn(spell_furlwind::HandleApply, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL,
            AURA_EFFECT_HANDLE_REAL);
    }
};

// 114291 Explosive Brew: a hozen clinger caught in it counts for the achievement.
class spell_sb_explosive_brew : public SpellScript
{
    PrepareSpellScript(spell_sb_explosive_brew);

    void HandleDamageHit(SpellEffIndex /*effIndex*/)
    {
        if (Unit* target = GetHitUnit())
            if (target->GetEntry() == NPC_HOZEN_CLINGER)
                AddAuraToPlayersInMap(target, SPELL_CLINGER_ACHIEVEMENT);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_sb_explosive_brew::HandleDamageHit, EFFECT_0,
            SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};
}

void AddSC_boss_hoptallus_dc()
{
    using namespace StormstoutBrewery;
    using namespace StormstoutBrewery::Hoptallus;
    RegisterSSBCreatureAI(boss_hoptallus);
    RegisterSSBCreatureAI(npc_sb_hopling);
    RegisterSSBCreatureAI(npc_explosive_hopper);
    RegisterSSBCreatureAI(npc_carrot_breath_stalker);
    RegisterSSBCreatureAI(npc_nibbler);
    RegisterSpellScript(spell_hammer_smash);
    RegisterSpellScript(spell_carrot_breath);
    RegisterSpellScript(spell_furlwind);
    RegisterSpellScript(spell_sb_explosive_brew);
}
