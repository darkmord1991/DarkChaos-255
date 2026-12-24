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
 * Throne of Thunder (map 1098): the Twin Consorts, Lu'lin and Suen.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/ThroneOfThunder/boss_twin_consorts.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   boss_consorts_suen                 creature 68904
 *   boss_consorts_lulin                creature 68905
 *   npc_consorts_celestial_image       creatures 69771, 69774, 69777, 69779
 *   npc_consorts_celestial_star        creature 70124
 *   npc_consorts_lotus_wave            creature 69340
 *   npc_consorts_crashing_star         creatures 69365, 69477
 *   npc_consorts_beast_of_nightmares   creature 69479
 *   npc_consorts_ice_comet             creature 69596
 *   npc_consorts_tidal_force           creature 69629
 *   npc_consorts_lurker                creature 69591 (heroic)
 *   spell_consorts_tears_of_the_sun    spell 137405
 *   spell_consorts_beast_of_nightmares spell 137341
 *   spell_consorts_spare_bots          spells 137129, 137403, 137414, 137419, 137492, 137716
 *
 * The fight: three minutes of night belong to Lu'lin, the moon: falling stars, lotuses whose spores put to sleep, and
 * a beast only the one it hunts can see. Suen hides and comes back for ten seconds now and then to throw fire. The
 * next three minutes are Suen's day: fire on everybody that grows without end, unless she is cooled at the ice
 * Lu'lin throws. After that both fight at once. Each of the four images at the wall helps once
 * if a player draws its constellation on the floor, star by star, and once more at dusk.
 *
 * DC deltas vs LoA:
 *   * Suen runs the whole fight, also when she has fallen first. The first twin at the end of her health lies down
 *     with one point of it, and both die together, so loot and credit come exactly once.
 *   * The constellations: LoA took MoP's area triggers for the stars. Here the image looks where the one who has
 *     clicked it runs. Only he sees the seven stars; the next one is bigger, those he has reached burn. The wrong star
 *     starts the drawing over, but the one in the middle does not, because some of the lines cross it.
 *   * One drawing at a time, 30 seconds, a new try after 40, as in LoA. Bots do not draw.
 *   * MoP's pictures of stars, lotuses, spores and fires do not exist here; looks of this client stand in.
 *   * The Beast of Nightmares is seen and hit by its victim only (CanBeSeen instead of a phase).
 *   * Limits: 24 seconds of life for a spore, eight comets, 3 / 5 hidden lurkers, eight fires for a charge.
 *   * If there are only bots in the raid, a comet cools Suen wherever she stands. Bots do not fall asleep.
 *   * Not ported: sun and moon that wander over the hall (pictures without a visual here).
 */

#include "Containers.h"
#include "Creature.h"
#include "EventMap.h"
#include "GameObject.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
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
#include <list>

using namespace ThroneOfThunder;
using namespace DCPandariaToT;

namespace
{
enum ConsortsSpells
{
    // Suen
    SPELL_AWAY_SUEN                 = 137106,
    SPELL_TEARS_OF_THE_SUN          = 137404,
    SPELL_TEARS_OF_THE_SUN_HIT      = 137405,
    SPELL_LIGHT_OF_DAY              = 137403,
    SPELL_BLAZING_RADIANCE          = 137410,
    SPELL_BLAZING_RADIANCE_STACK    = 139412,
    SPELL_FAN_OF_FLAMES             = 137408,
    SPELL_FLAMES_OF_PASSION         = 137414,
    SPELL_FLAMES_OF_PASSION_FIRE    = 137417,
    SPELL_NUCLEAR_INFERNO           = 137491,
    SPELL_NUCLEAR_INFERNO_HIT       = 137492,

    // Lu'lin
    SPELL_AWAY_LULIN                = 137189,
    SPELL_SLUMBER_SPORES            = 136722,
    SPELL_COSMIC_BARRAGE            = 136752,
    SPELL_CRASHING_STAR             = 137129,
    SPELL_BEAST_OF_NIGHTMARES       = 137341,
    SPELL_CORRUPTED_HEALING         = 137360,
    SPELL_ICE_COMET                 = 137419,
    SPELL_ICY_SHADOWS               = 137440,
    SPELL_TIDAL_FORCE               = 137531,
    SPELL_TIDAL_FORCE_WAVE          = 137716,
    SPELL_DARKNESS                  = 137382,       // heroic, by the lurkers
    SPELL_NIGHT_SKY                 = 137141,

    // The celestials
    SPELL_ASTRAL_PLANE              = 139041,
    SPELL_IMAGE_CLOSED              = 138185,
    SPELL_INVOKE_OX                 = 138254,
    SPELL_INVOKE_CRANE              = 138189,
    SPELL_INVOKE_SERPENT            = 138267,
    SPELL_INVOKE_TIGER              = 138264,
    SPELL_FORTITUDE_OF_THE_OX       = 138300,
    SPELL_CRANE_RUSH                = 138318,
    SPELL_SERPENTS_VITALITY         = 138306,
    SPELL_ALACRITY_SLOW             = 138645,
    SPELL_ALACRITY_HASTE            = 138855
};

enum ConsortsTexts
{
    TALK_FIGHT                      = 0,
    TALK_DAY                        = 1,
    TALK_DUSK                       = 2,
    TALK_LAST                       = 3
};

// Looks of this client for things MoP drew with spell visuals.
enum ConsortsLooks
{
    DISPLAY_STAR                    = 28741,
    DISPLAY_BURNING_STAR            = 28988,
    DISPLAY_LOTUS                   = 23306,
    DISPLAY_SPORES                  = 17054,
    DISPLAY_FIRE                    = 30998
};

enum ConsortsActions
{
    ACTION_DAY_COMES                = ACTION_SECOND_HALF,
    ACTION_DUSK_COMES,
    ACTION_LAST_STAND,
    ACTION_TWIN_FALLS,
    ACTION_COMET_FALLS,                             // to Suen: the next Light of Day comes later
    ACTION_CHILL,                                   // to Suen: a comet cools her
    ACTION_SHATTER,                                 // to a comet
    ACTION_REVEAL,                                  // to a lurker
    ACTION_FINISH                                   // the last kill goes through
};

enum ConsortsMisc
{
    // Invisible, without a script and without the trigger flag, which would keep every other look from the players.
    NPC_SCENERY                     = 69147,

    DATA_IS_FALLEN                  = 1,
    DATA_HAS_HUMAN                  = 2,
    DATA_IS_INFERNO                 = 3,
    POINT_CHARGE_END                = 1948,

    STAR_COUNT                      = 7,
    STARS_IN_LINE                   = 5,
    STAR_MIDDLE                     = 7,
    NO_STAR                         = 0,

    STAR_UNLIT                      = 0,
    STAR_NEXT                       = 1,
    STAR_LIT                        = 2,

    TEARS_THROWS                    = 13,
    INFERNO_TICKS                   = 8,
    CRANE_TICKS                     = 5,
    TIDAL_WAVES                     = 16,
    MAX_COMETS                      = 8,
    MAX_FIRES                       = 8,
    MAX_FAN_ON_BOT                  = 4,
    MAX_CORRUPTION_ON_BOT           = 2
};

Position const HallCenter           = { 6172.70f, 4239.80f, 146.60f, 0.0f };
float const HallRadius              = 78.0f;
float const FloorRadius             = 58.0f;

float const FireRadius              = 3.0f;
Milliseconds const FireTime         = 30s;

// Where the stars of the constellations stand; number = index + 1 (spell_target_position of 138199 to 138227).
std::array<Position, STAR_COUNT> const Stars =
{{
    { 6158.30f, 4225.40f, 146.60f, 0.0f },
    { 6150.20f, 4244.90f, 146.60f, 0.0f },
    { 6168.50f, 4263.00f, 146.60f, 0.0f },
    { 6187.60f, 4254.60f, 146.60f, 0.0f },
    { 6196.10f, 4234.10f, 146.60f, 0.0f },
    { 6178.00f, 4216.40f, 146.60f, 0.0f },
    { 6172.70f, 4239.80f, 146.60f, 0.0f }
}};
float const StarReach               = 3.5f;

struct Constellation
{
    uint32 Image;
    uint32 Invoke;
    std::array<uint8, STARS_IN_LINE> Line;
};

std::array<Constellation, 4> const Constellations =
{{
    { NPC_FADED_IMAGE_NIUZAO, SPELL_INVOKE_OX,      { 5, 7, 2, 3, 6 } },
    { NPC_FADED_IMAGE_CHI_JI, SPELL_INVOKE_CRANE,   { 6, 2, 3, 6, 5 } },
    { NPC_FADED_IMAGE_XUEN,   SPELL_INVOKE_TIGER,   { 2, 6, 3, 5, 2 } },
    { NPC_FADED_IMAGE_YULON,  SPELL_INVOKE_SERPENT, { 4, 3, 7, 2, 1 } }
}};

uint32 const Images[] = { DATA_FADED_XUEN, DATA_FADED_CHI_JI, DATA_FADED_NIUZAO, DATA_FADED_YULON };

bool IsFightOn(WorldObject const* object)
{
    InstanceScript* instance = object->GetInstanceScript();
    return instance && instance->GetBossState(DATA_TWIN_CONSORTS) == IN_PROGRESS;
}

Creature* GetTwin(WorldObject const* object, uint32 type)
{
    InstanceScript* instance = object->GetInstanceScript();
    return instance ? instance->GetCreature(type) : nullptr;
}

// A twin who has not fallen yet.
Creature* GetStandingTwin(WorldObject const* object, uint32 type)
{
    Creature* twin = GetTwin(object, type);
    return twin && twin->IsAlive() && twin->IsAIEnabled && !twin->AI()->GetData(DATA_IS_FALLEN) ? twin : nullptr;
}

// Somebody at range, if there is anybody.
Player* PickAtRange(Creature* creature)
{
    if (Player* player = PickFighter(creature->GetMap(), HallCenter, HallRadius, [](Player* fighter)
        { return !IsTank(fighter) && !fighter->HasMeleeSpec(); }))
        return player;

    return PickFarFighter(creature, HallCenter, HallRadius);
}
}

// What both have in common. The first one at the end of her health lies down; when both do, Suen ends the fight.
struct ConsortAI : public ScriptedAI
{
    ConsortAI(Creature* creature, uint32 awaySpell) : ScriptedAI(creature), summons(creature),
        instance(creature->GetInstanceScript()), _awaySpell(awaySpell) { }

    bool CanRespawn() override
    {
        return !instance->IsBossDone(DATA_TWIN_CONSORTS);
    }

    void Reset() override
    {
        events.Reset();
        summons.DespawnAll();
        _falls = false;
        _fallen = false;
        _away = false;
        me->SetReactState(REACT_AGGRESSIVE);
        me->SetStandState(UNIT_STAND_STATE_STAND);
        me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
        me->RemoveAurasDueToSpell(_awaySpell);
        me->SetRegeneratingHealth(true);
        me->SetFullHealth();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        // Suen ends the fight for both; until then neither goes home alone.
        if (IsFightOn(me))
        {
            if (_fallen)
                return;

            if (Player* target = PickFighter(me->GetMap(), HallCenter, HallRadius))
            {
                DoZoneInCombat();
                if (!_away)
                    AttackStart(target);
                return;
            }

            SendAction(GetTwin(me, DATA_TWIN_CONSORTS), ACTION_ENCOUNTER_RESET);
            return;
        }

        summons.DespawnAll();
        me->SetRegeneratingHealth(true);
        ScriptedAI::EnterEvadeMode(why);
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
    }

    void SummonedCreatureDespawn(Creature* summon) override
    {
        summons.Despawn(summon);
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

        if (IsFightOn(me) && damage >= me->GetHealth())
        {
            // The rest in UpdateAI: the blow may come from an aura that would be taken off here.
            damage = me->GetHealth() - 1;
            _falls = true;
        }
    }

    uint32 GetData(uint32 type) const override
    {
        return type == DATA_IS_FALLEN && (_falls || _fallen) ? 1 : 0;
    }

protected:
    // A twin who is away fights on out of sight: nobody can pick or hit her, but she still casts.
    void SetAway(bool away)
    {
        _away = away;
        if (away)
        {
            me->SetReactState(REACT_PASSIVE);
            me->AttackStop();
            me->GetMotionMaster()->Clear();
            me->GetMotionMaster()->MoveIdle();
            me->AddAura(_awaySpell, me);
            me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
            return;
        }

        me->RemoveAurasDueToSpell(_awaySpell);
        me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
        me->SetReactState(REACT_AGGRESSIVE);
        DoZoneInCombat();
    }

    void Fall()
    {
        _fallen = true;
        _away = false;
        events.Reset();
        me->InterruptNonMeleeSpells(true);
        me->RemoveAllAuras();
        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        me->CombatStop(true);
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MoveIdle();
        me->SetRegeneratingHealth(false);
        me->SetHealth(1);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
        me->SetStandState(UNIT_STAND_STATE_DEAD);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        SendAction(GetTwin(me, DATA_TWIN_CONSORTS), ACTION_TWIN_FALLS);
    }

    // The last kill goes through. Nobody could loot a corpse that cannot be selected.
    void PrepareToDie()
    {
        _finished = true;
        me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
    }

    SummonList summons;
    InstanceScript* instance;
    bool _falls = false;
    bool _fallen = false;
    bool _finished = false;
    bool _away = false;

private:
    uint32 _awaySpell;
};

struct boss_consorts_suen : public ConsortAI
{
    boss_consorts_suen(Creature* creature) : ConsortAI(creature, SPELL_AWAY_SUEN) { }

    void Reset() override
    {
        ConsortAI::Reset();
        _fires.clear();
        _charging = false;
        _chill = 0;
        _tears = 0;
        _inferno = 0;
        if (!_running && !instance->IsBossDone(DATA_TWIN_CONSORTS))
            instance->SetBossState(DATA_TWIN_CONSORTS, NOT_STARTED);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        Start();
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_ENCOUNTER_START:
                Start();
                break;
            case ACTION_ENCOUNTER_RESET:
                Fail();
                break;
            case ACTION_TWIN_FALLS:
                if (_running)
                    _hall.RescheduleEvent(EVENT_TWIN_FALLEN, 1ms);
                break;
            case ACTION_COMET_FALLS:
                if (!_fallen && events.GetTimeUntilEvent(EVENT_LIGHT_OF_DAY) < 5500ms)
                    events.RescheduleEvent(EVENT_LIGHT_OF_DAY, 5500ms);
                break;
            case ACTION_CHILL:
                // One stack less for every comet and second, and no new one while the cold lasts.
                _chill = 2;
                if (Aura* radiance = GetAuraFor(me, SPELL_BLAZING_RADIANCE_STACK))
                    radiance->ModStackAmount(-1);
                break;
            case ACTION_FINISH:
                PrepareToDie();
                break;
            default:
                break;
        }
    }

    uint32 GetData(uint32 type) const override
    {
        switch (type)
        {
            case DATA_HAS_HUMAN:
                return _hasHuman ? 1 : 0;
            case DATA_IS_INFERNO:
                return _inferno ? 1 : 0;
            default:
                return ConsortAI::GetData(type);
        }
    }

    void MovementInform(uint32 /*type*/, uint32 pointId) override
    {
        if (pointId == POINT_CHARGE_END && _charging)
            events.RescheduleEvent(EVENT_CHARGE_LANDS, 1ms);
    }

    void UpdateAI(uint32 diff) override
    {
        if (_falls && !_fallen)
            Fall();

        // The hall goes on while she lies there.
        if (_running)
        {
            _hall.Update(diff);
            while (uint32 eventId = _hall.ExecuteEvent())
            {
                ExecuteHallEvent(eventId);
                if (!_running)
                    return;
            }
        }

        if (_fallen || !UpdateVictim())
            return;

        events.Update(diff);
        if (_charging)
        {
            if (events.GetTimeUntilEvent(EVENT_CHARGE_LANDS) <= 0ms)
                LandCharge();
            return;
        }

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            ExecuteSuenEvent(eventId);
            if (_charging || me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        if (!_away)
            DoMeleeAttackIfReady();
    }

private:
    enum Phases
    {
        PHASE_NIGHT                 = 1,
        PHASE_DAY,
        PHASE_DUSK,
        PHASE_ALONE                                 // one of them has fallen: no more changes of the time of day
    };

    enum Events
    {
        // Her own
        EVENT_TEARS                 = 1,
        EVENT_LIGHT_OF_DAY,
        EVENT_FAN_OF_FLAMES,
        EVENT_FLAMES_OF_PASSION,
        EVENT_CHARGE_LANDS,
        EVENT_NUCLEAR_INFERNO,

        // Of the hall
        EVENT_CHECK_HALL,
        EVENT_BERSERK,
        EVENT_DAY,
        EVENT_DUSK,
        EVENT_TWIN_FALLEN,
        EVENT_TEARS_THROW,
        EVENT_LIGHT_STRIKES,
        EVENT_RADIANCE,
        EVENT_INFERNO_TICK,
        EVENT_FIRES
    };

    struct Fire
    {
        Position Place;
        uint32 Ticks;
    };

    void Start()
    {
        if (_running || instance->IsBossDone(DATA_TWIN_CONSORTS))
            return;

        _running = true;
        if (!instance->CheckRequiredBosses(DATA_TWIN_CONSORTS))
        {
            Fail();
            return;
        }

        _phase = PHASE_NIGHT;
        _hasHuman = HasHuman(me->GetMap(), HallCenter, HallRadius);
        me->setActive(true);
        instance->SetBossState(DATA_TWIN_CONSORTS, IN_PROGRESS);
        for (uint32 type : { DATA_TWIN_CONSORTS, DATA_LULIN })
            if (Creature* twin = GetTwin(me, type))
            {
                twin->SetCombatPulseDelay(5);
                if (!twin->IsEngaged())
                    DoZoneInCombat(twin);

                instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, twin);
            }

        DCPandaria::SayIfText(me, TALK_FIGHT);
        DCPandaria::SayIfText(GetTwin(me, DATA_LULIN), TALK_FIGHT, nullptr, 3s);
        SendToImages(ACTION_ENCOUNTER_START);
        SetNightSky(true);
        SetAway(true);

        _hall.Reset();
        _hall.ScheduleEvent(EVENT_CHECK_HALL, 2s);
        _hall.ScheduleEvent(EVENT_FIRES, 1s);
        _hall.ScheduleEvent(EVENT_BERSERK, GetTimeLimit(me->GetMap(), 10min));
        _hall.ScheduleEvent(EVENT_DAY, 3min);
        _hall.ScheduleEvent(EVENT_DUSK, 6min);
        events.Reset();
        events.ScheduleEvent(EVENT_LIGHT_OF_DAY, 14s);
        events.ScheduleEvent(EVENT_TEARS, 23s);
    }

    void Fail()
    {
        if (!_running)
            return;

        // First, because each twin who evades reports back here.
        _running = false;
        instance->SetBossState(DATA_TWIN_CONSORTS, NOT_STARTED);
        CleanUp();
        for (uint32 type : { DATA_LULIN, DATA_TWIN_CONSORTS })
            if (Creature* twin = GetTwin(me, type))
            {
                if (!twin->IsAlive())
                    twin->Respawn(true);
                else if (twin->IsAIEnabled)
                    twin->AI()->EnterEvadeMode();
            }
    }

    void Win()
    {
        _running = false;
        CleanUp();
        DCPandaria::SayIfText(me, TALK_LAST);
        for (uint32 type : { DATA_LULIN, DATA_TWIN_CONSORTS })
            if (Creature* twin = GetTwin(me, type))
                if (twin->IsAlive())
                {
                    twin->AI()->DoAction(ACTION_FINISH);
                    KillForPlayers(twin, &HallCenter, HallRadius);
                }

        instance->SetBossState(DATA_TWIN_CONSORTS, DONE);
    }

    void CleanUp()
    {
        _hall.Reset();
        events.Reset();
        _fires.clear();
        _inferno = 0;
        summons.DespawnAll();
        SendToImages(ACTION_ENCOUNTER_RESET);
        SetNightSky(false);
        me->setActive(false);
        for (uint32 spellId : { SPELL_FAN_OF_FLAMES, SPELL_BEAST_OF_NIGHTMARES, SPELL_CORRUPTED_HEALING,
            SPELL_ICY_SHADOWS, SPELL_SLUMBER_SPORES, SPELL_DARKNESS, SPELL_ASTRAL_PLANE, SPELL_INVOKE_OX,
            SPELL_INVOKE_CRANE, SPELL_INVOKE_SERPENT, SPELL_INVOKE_TIGER, SPELL_FORTITUDE_OF_THE_OX,
            SPELL_SERPENTS_VITALITY, SPELL_ALACRITY_HASTE })
            RemoveAuraFromPlayers(me, spellId);
    }

    void SendToImages(int32 action)
    {
        for (uint32 type : Images)
            SendAction(instance->GetCreature(type), action);
    }

    void SetNightSky(bool night)
    {
        Creature* sky = me->FindNearestCreature(NPC_WORLD_TRIGGER, 100.0f);
        if (!sky)
            return;

        if (night)
            sky->AddAura(SPELL_NIGHT_SKY, sky);
        else
            sky->RemoveAurasDueToSpell(SPELL_NIGHT_SKY);
    }

    void ExecuteHallEvent(uint32 eventId)
    {
        switch (eventId)
        {
            case EVENT_CHECK_HALL:
                if (IsWipe(me->GetMap(), HallCenter, HallRadius))
                {
                    Fail();
                    return;
                }

                _hasHuman = HasHuman(me->GetMap(), HallCenter, HallRadius);
                _hall.Repeat(2s);
                break;
            case EVENT_BERSERK:
                for (uint32 type : { DATA_LULIN, DATA_TWIN_CONSORTS })
                    if (Creature* twin = GetStandingTwin(me, type))
                        twin->CastSpell(twin, SPELL_BERSERK, true);
                break;
            case EVENT_DAY:
                StartDay();
                break;
            case EVENT_DUSK:
                StartDusk();
                break;
            case EVENT_TWIN_FALLEN:
                CountTwins();
                break;
            case EVENT_TEARS_THROW:
                ThrowTears();
                break;
            case EVENT_LIGHT_STRIKES:
                StrikeWithLight();
                break;
            case EVENT_RADIANCE:
                if (_fallen)
                    return;

                DoCastSelf(SPELL_BLAZING_RADIANCE, true);
                if (_chill)
                    --_chill;
                else
                    DoCastSelf(SPELL_BLAZING_RADIANCE_STACK, true);

                _hall.Repeat(2s);
                break;
            case EVENT_INFERNO_TICK:
                TickInferno();
                break;
            case EVENT_FIRES:
                BurnFires();
                _hall.Repeat(1s);
                break;
            default:
                break;
        }
    }

    void ExecuteSuenEvent(uint32 eventId)
    {
        switch (eventId)
        {
            case EVENT_TEARS:
                // She shows herself for as long as she throws.
                SetAway(false);
                me->SetReactState(REACT_PASSIVE);
                DoCastSelf(SPELL_TEARS_OF_THE_SUN);
                _tears = TEARS_THROWS;
                _hall.RescheduleEvent(EVENT_TEARS_THROW, 750ms);
                events.Repeat(23s);
                break;
            case EVENT_LIGHT_OF_DAY:
                if (Player* target = PickAtRange(me))
                {
                    _lightPlace = target->GetPosition();
                    _hall.RescheduleEvent(EVENT_LIGHT_STRIKES, 1s);
                }

                events.Repeat(6s);
                break;
            case EVENT_FAN_OF_FLAMES:
                if (Unit* victim = me->GetVictim())
                {
                    DoCast(victim, SPELL_FAN_OF_FLAMES);
                    // Bots do not take a boss off each other.
                    if (IsBot(victim))
                        if (Aura* fan = GetAuraFor(victim, SPELL_FAN_OF_FLAMES))
                            if (fan->GetStackAmount() > MAX_FAN_ON_BOT)
                                fan->SetStackAmount(MAX_FAN_ON_BOT);
                }

                events.Repeat(15s);
                break;
            case EVENT_FLAMES_OF_PASSION:
                Charge();
                events.Repeat(20s);
                break;
            case EVENT_NUCLEAR_INFERNO:
                DoCastSelf(SPELL_NUCLEAR_INFERNO);
                _inferno = INFERNO_TICKS;
                _hall.RescheduleEvent(EVENT_INFERNO_TICK, 5s);
                events.RescheduleEvent(EVENT_LIGHT_OF_DAY, 15s);
                events.RescheduleEvent(EVENT_FLAMES_OF_PASSION, 16s);
                events.Repeat(50s);
                break;
            default:
                break;
        }
    }

    // The time of day

    void StartDay()
    {
        _phase = PHASE_DAY;
        SendAction(GetTwin(me, DATA_LULIN), ACTION_DAY_COMES);
        Shine();
        events.ScheduleEvent(EVENT_FAN_OF_FLAMES, 3500ms);
        DCPandaria::SayIfText(me, TALK_DAY, nullptr, 3s);
    }

    void StartDusk()
    {
        _phase = PHASE_DUSK;
        SetNightSky(true);
        events.CancelEvent(EVENT_FAN_OF_FLAMES);
        SendAction(GetTwin(me, DATA_LULIN), ACTION_DUSK_COMES);
        SendToImages(ACTION_DUSK_COMES);
        DCPandaria::SayIfText(me, TALK_DUSK);
    }

    // Suen fights herself from now on.
    void Shine()
    {
        SetNightSky(false);
        StopTears();
        events.Reset();
        _charging = false;
        if (_away || me->HasReactState(REACT_PASSIVE))
            SetAway(false);

        events.ScheduleEvent(EVENT_LIGHT_OF_DAY, 6500ms);
        events.ScheduleEvent(EVENT_FLAMES_OF_PASSION, 7s);
        if (me->GetMap()->IsHeroic())
            events.ScheduleEvent(EVENT_NUCLEAR_INFERNO, 45s);

        _hall.RescheduleEvent(EVENT_RADIANCE, 2s);
    }

    void CountTwins()
    {
        Creature* suen = GetStandingTwin(me, DATA_TWIN_CONSORTS);
        Creature* lulin = GetStandingTwin(me, DATA_LULIN);
        if (!suen && !lulin)
        {
            Win();
            return;
        }

        _hall.CancelEvent(EVENT_DAY);
        _hall.CancelEvent(EVENT_DUSK);
        if (suen)
        {
            if (_phase == PHASE_NIGHT)
                Shine();
            else
                events.CancelEvent(EVENT_FAN_OF_FLAMES);
        }
        else
        {
            _hall.CancelEvent(EVENT_RADIANCE);
            _hall.CancelEvent(EVENT_TEARS_THROW);
            _hall.CancelEvent(EVENT_LIGHT_STRIKES);
            _hall.CancelEvent(EVENT_INFERNO_TICK);
            _tears = 0;
            _inferno = 0;
            _charging = false;
            SendAction(lulin, ACTION_LAST_STAND);
        }

        _phase = PHASE_ALONE;
    }

    // Tears of the Sun

    void ThrowTears()
    {
        if (!_tears || _fallen)
            return;

        // Under Xuen's blessing she throws half as often.
        if (_tears % 2 || !HasAuraFor(me, SPELL_ALACRITY_SLOW))
            DoCastSelf(SPELL_TEARS_OF_THE_SUN_HIT, true);

        // Her light shows who hides in it.
        std::list<Creature*> lurkers;
        me->GetCreatureListWithEntryInGrid(lurkers, NPC_LURKER_IN_THE_NIGHT, 30.0f);
        for (Creature* lurker : lurkers)
            SendAction(lurker, ACTION_REVEAL);

        if (--_tears)
        {
            _hall.Repeat(750ms);
            return;
        }

        StopTears();
        SetAway(true);
    }

    void StopTears()
    {
        _tears = 0;
        _hall.CancelEvent(EVENT_TEARS_THROW);
        me->InterruptNonMeleeSpells(true, SPELL_TEARS_OF_THE_SUN);
        me->RemoveAurasDueToSpell(SPELL_TEARS_OF_THE_SUN);
    }

    void StrikeWithLight()
    {
        if (_fallen)
            return;

        me->CastSpell(_lightPlace.GetPositionX(), _lightPlace.GetPositionY(), _lightPlace.GetPositionZ(),
            SPELL_LIGHT_OF_DAY, true);

        std::list<Creature*> comets;
        me->GetCreatureListWithEntryInGrid(comets, NPC_ICE_COMET, 150.0f);
        for (Creature* comet : comets)
            if (comet->IsWithinDist2d(&_lightPlace, 7.0f))
                SendAction(comet, ACTION_SHATTER);
    }

    // Heroic: everybody burns who does not stand in the shadow of a comet.
    void TickInferno()
    {
        if (!_inferno || _fallen)
            return;

        DoCastSelf(SPELL_NUCLEAR_INFERNO_HIT, true);
        if (--_inferno)
            _hall.Repeat(1s);
    }

    // Flames of Passion

    void Charge()
    {
        Player* target = PickAtRange(me);
        if (!target)
            return;

        _charging = true;
        _chargeStart = me->GetPosition();
        Position const goal = target->GetPosition();
        me->GetMotionMaster()->MoveCharge(goal.GetPositionX(), goal.GetPositionY(), goal.GetPositionZ(), 32.0f,
            POINT_CHARGE_END);
        events.RescheduleEvent(EVENT_CHARGE_LANDS, 4s);
    }

    void LandCharge()
    {
        _charging = false;
        events.CancelEvent(EVENT_CHARGE_LANDS);
        DoCastSelf(SPELL_FLAMES_OF_PASSION, true);

        // A line of fire from where she started, with a gap at her feet.
        float const distance = _chargeStart.GetExactDist2d(me);
        float const angle = _chargeStart.GetAngle(me);
        uint32 const fires = std::min<uint32>(uint32(distance / 3.5f), MAX_FIRES);
        for (uint32 i = 0; i < fires; ++i)
        {
            Position const place = PointFrom(_chargeStart, distance * (float(i) + 0.5f) / float(fires), angle);
            _fires.push_back({ place, uint32(FireTime / 1s) });
            if (Creature* fire = me->SummonCreature(NPC_SCENERY, place, TEMPSUMMON_TIMED_DESPAWN,
                uint32(FireTime.count())))
            {
                MakeProp(fire);
                fire->SetDisplayId(DISPLAY_FIRE);
            }
        }

        if (Unit* victim = me->GetVictim())
            AttackStart(victim);
    }

    void BurnFires()
    {
        if (_fires.empty())
            return;

        // Two fires at one place burn no hotter than one.
        for (Player* player : GetFighters(me->GetMap(), HallCenter, HallRadius))
            for (Fire const& fire : _fires)
                if (player->IsWithinDist2d(&fire.Place, FireRadius))
                {
                    StrikeSparing(me, player, SPELL_FLAMES_OF_PASSION_FIRE, 3);
                    break;
                }

        for (Fire& fire : _fires)
            --fire.Ticks;

        std::erase_if(_fires, [](Fire const& fire) { return !fire.Ticks; });
    }

    EventMap _hall;
    std::vector<Fire> _fires;
    Position _lightPlace;
    Position _chargeStart;
    uint8 _phase = PHASE_NIGHT;
    uint8 _tears = 0;
    uint8 _inferno = 0;
    uint8 _chill = 0;
    bool _running = false;
    bool _hasHuman = true;
    bool _charging = false;
};

struct boss_consorts_lulin : public ConsortAI
{
    boss_consorts_lulin(Creature* creature) : ConsortAI(creature, SPELL_AWAY_LULIN) { }

    void Reset() override
    {
        ConsortAI::Reset();
        CloseLotuses();
        _stars = 0;
        _isDay = false;
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        SendAction(GetTwin(me, DATA_TWIN_CONSORTS), ACTION_ENCOUNTER_START);
        if (!me->IsEngaged() || !IsFightOn(me))
            return;

        events.Reset();
        events.ScheduleEvent(EVENT_COSMIC_BARRAGE, 7s);
        events.ScheduleEvent(EVENT_MOON_LOTUS, 10s);
        events.ScheduleEvent(EVENT_SPORES, 14s);
        events.ScheduleEvent(EVENT_BEAST, 20s);
        if (me->GetMap()->IsHeroic())
            events.ScheduleEvent(EVENT_LURKER, 10s);
    }

    void JustSummoned(Creature* summon) override
    {
        ConsortAI::JustSummoned(summon);
        if (summon->GetEntry() == NPC_ICE_COMET)
            LimitComets();
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_DAY_COMES:
                if (_fallen)
                    return;

                DCPandaria::SayIfText(me, TALK_DAY);
                _isDay = true;
                me->InterruptNonMeleeSpells(true);
                DropStars();
                CloseLotuses();
                summons.DespawnEntry(NPC_MOON_LOTUS_WAVE);
                RevealLurkers();
                SetAway(true);
                events.Reset();
                events.ScheduleEvent(EVENT_ICE_COMET, 16s);
                break;
            case ACTION_DUSK_COMES:
                if (_fallen)
                    return;

                DCPandaria::SayIfText(me, TALK_DUSK);
                SetAway(false);
                events.ScheduleEvent(EVENT_TIDAL_FORCE, 11s);
                break;
            case ACTION_LAST_STAND:
                if (_fallen)
                    return;

                if (_away)
                    SetAway(false);

                // In the night everything goes on as it is.
                if (!_isDay)
                    break;

                events.Reset();
                events.ScheduleEvent(EVENT_COSMIC_BARRAGE, 7s);
                events.ScheduleEvent(EVENT_MOON_LOTUS, 10s);
                events.ScheduleEvent(EVENT_SPORES, 14s);
                events.ScheduleEvent(EVENT_BEAST, 20s);
                if (me->GetMap()->IsHeroic())
                    events.ScheduleEvent(EVENT_LURKER, 10s);
                break;
            case ACTION_FINISH:
                PrepareToDie();
                break;
            default:
                break;
        }
    }

    void UpdateAI(uint32 diff) override
    {
        if (_falls && !_fallen)
        {
            DropStars();
            CloseLotuses();
            summons.DespawnEntry(NPC_MOON_LOTUS_WAVE);
            summons.DespawnEntry(NPC_DEEP_SUBMERGE);
            summons.DespawnEntry(NPC_BEAST_OF_NIGHTMARES);
            RevealLurkers();
            Fall();
            return;
        }

        if (_fallen || !UpdateVictim())
            return;

        events.Update(diff);

        // The stars come while she still channels.
        if (_stars && events.GetTimeUntilEvent(EVENT_STAR) <= 0ms)
            CallStar();

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            ExecuteLulinEvent(eventId);
            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        if (!_away)
            DoMeleeAttackIfReady();
    }

private:
    enum Events
    {
        EVENT_COSMIC_BARRAGE        = 1,
        EVENT_STAR,
        EVENT_LAUNCH_STARS,
        EVENT_MOON_LOTUS,
        EVENT_SPORES,
        EVENT_BEAST,
        EVENT_LURKER,
        EVENT_ICE_COMET,
        EVENT_COMET_LANDS,
        EVENT_TIDAL_FORCE
    };

    void ExecuteLulinEvent(uint32 eventId)
    {
        switch (eventId)
        {
            case EVENT_COSMIC_BARRAGE:
                DoCastSelf(SPELL_COSMIC_BARRAGE);
                _stars = me->GetMap()->Is25ManRaid() ? 12 : 4;
                events.ScheduleEvent(EVENT_STAR, 500ms);
                events.Repeat(23s);
                break;
            case EVENT_LAUNCH_STARS:
                LaunchStars();
                break;
            case EVENT_MOON_LOTUS:
                OpenLotus();
                events.Repeat(15s);
                break;
            case EVENT_SPORES:
                SendSpores();
                events.Repeat(4s);
                break;
            case EVENT_BEAST:
                CallBeast();
                events.Repeat(60s);
                break;
            case EVENT_LURKER:
                CallLurker();
                events.Repeat(10s);
                break;
            case EVENT_ICE_COMET:
                CallComet();
                break;
            case EVENT_COMET_LANDS:
                me->CastSpell(_cometPlace.GetPositionX(), _cometPlace.GetPositionY(), _cometPlace.GetPositionZ(),
                    SPELL_ICE_COMET, true);
                break;
            case EVENT_TIDAL_FORCE:
                // The spell itself calls the creature the waves come from.
                DoCastSelf(SPELL_TIDAL_FORCE);
                events.Repeat(71s);
                break;
            default:
                break;
        }
    }

    // Cosmic Barrage

    void CallStar()
    {
        Position place = PointFrom(me->GetPosition(), frand(2.0f, 7.0f), frand(0.0f, 2.0f * float(M_PI)));
        place.m_positionZ += 3.0f;
        me->SummonCreature(NPC_CRASHING_STAR, place, TEMPSUMMON_TIMED_DESPAWN, 25000);
        if (--_stars)
            events.RescheduleEvent(EVENT_STAR, 500ms);
        else
        {
            events.CancelEvent(EVENT_STAR);
            events.RescheduleEvent(EVENT_LAUNCH_STARS, 2s);
        }
    }

    // Each star takes somebody else, as long as there are enough players; neither tanks nor those beside Lu'lin.
    void LaunchStars()
    {
        std::vector<Player*> targets;
        std::vector<Player*> others;
        for (Player* player : GetFighters(me->GetMap(), HallCenter, HallRadius))
            (IsTank(player) || player->HasMeleeSpec() ? others : targets).push_back(player);

        if (targets.empty())
            targets = others;

        if (targets.empty())
            return;

        Acore::Containers::RandomShuffle(targets);
        std::size_t next = 0;
        summons.DoForAllSummons([&targets, &next](WorldObject* summon)
        {
            Creature* star = summon->ToCreature();
            if (star && star->GetEntry() == NPC_CRASHING_STAR && star->IsAIEnabled)
                star->AI()->SetGUID(targets[next++ % targets.size()]->GetGUID());
        });
    }

    void DropStars()
    {
        _stars = 0;
        events.CancelEvent(EVENT_STAR);
        events.CancelEvent(EVENT_LAUNCH_STARS);
        summons.DespawnEntry(NPC_CRASHING_STAR);
    }

    // Moon Lotus

    void OpenLotus()
    {
        std::list<Creature*> lotuses;
        me->GetCreatureListWithEntryInGrid(lotuses, NPC_MOON_LOTUS, 150.0f);
        std::vector<Creature*> closed;
        for (Creature* lotus : lotuses)
            if (_lotuses.find(lotus->GetGUID()) == _lotuses.end())
                closed.push_back(lotus);

        if (closed.empty())
            return;

        Creature* lotus = closed[urand(0, uint32(closed.size()) - 1)];
        lotus->SetDisplayId(DISPLAY_LOTUS);
        _lotuses.insert(lotus->GetGUID());
    }

    void CloseLotuses()
    {
        for (ObjectGuid const& guid : _lotuses)
            if (Creature* lotus = ObjectAccessor::GetCreature(*me, guid))
                lotus->RestoreDisplayId();

        _lotuses.clear();
    }

    void SendSpores()
    {
        for (ObjectGuid const& guid : _lotuses)
            if (Creature* lotus = ObjectAccessor::GetCreature(*me, guid))
            {
                Position place = lotus->GetPosition();
                place.SetOrientation(frand(0.0f, 2.0f * float(M_PI)));
                me->SummonCreature(NPC_MOON_LOTUS_WAVE, place, TEMPSUMMON_TIMED_DESPAWN, 24000);
            }
    }

    // Beast of Nightmares

    void CallBeast()
    {
        Unit* victim = me->GetVictim();
        if (!victim || !victim->IsPlayer())
            return;

        summons.DespawnEntry(NPC_BEAST_OF_NIGHTMARES);
        Position const place = victim->GetNearPosition(5.0f, 0.0f);
        if (Creature* beast = me->SummonCreature(NPC_BEAST_OF_NIGHTMARES, place))
            beast->AI()->SetGUID(victim->GetGUID());
    }

    // Heroic: they strike everybody from the dark until Suen's light finds them.
    void CallLurker()
    {
        uint32 hidden = 0;
        summons.DoForAllSummons([&hidden](WorldObject* summon)
        {
            Creature* lurker = summon->ToCreature();
            if (lurker && lurker->GetEntry() == NPC_LURKER_IN_THE_NIGHT && lurker->IsAlive())
                ++hidden;
        });

        if (hidden >= (me->GetMap()->Is25ManRaid() ? 5u : 3u))
            return;

        Position const place = PointFrom(HallCenter, frand(10.0f, 50.0f), frand(0.0f, 2.0f * float(M_PI)));
        me->SummonCreature(NPC_LURKER_IN_THE_NIGHT, place);
    }

    void RevealLurkers()
    {
        summons.DoForAllSummons([](WorldObject* summon)
        {
            if (summon->GetEntry() == NPC_LURKER_IN_THE_NIGHT)
                SendAction(summon->ToCreature(), ACTION_REVEAL);
        });
    }

    // Ice Comet

    void CallComet()
    {
        Creature* suen = GetStandingTwin(me, DATA_TWIN_CONSORTS);
        if (suen && suen->AI()->GetData(DATA_IS_INFERNO))
        {
            events.ScheduleEvent(EVENT_ICE_COMET, 2s, 4s);
            return;
        }

        if (Player* target = PickAtRange(me))
        {
            _cometPlace = target->GetPosition();
            events.RescheduleEvent(EVENT_COMET_LANDS, 1s);
            SendAction(suen, ACTION_COMET_FALLS);
        }

        events.ScheduleEvent(EVENT_ICE_COMET, 20s);
    }

    // The oldest one goes if there are too many.
    void LimitComets()
    {
        uint32 count = 0;
        Creature* oldest = nullptr;
        summons.DoForAllSummons([&count, &oldest](WorldObject* summon)
        {
            Creature* comet = summon->ToCreature();
            if (!comet || comet->GetEntry() != NPC_ICE_COMET)
                return;

            ++count;
            if (!oldest || comet->GetGUID().GetCounter() < oldest->GetGUID().GetCounter())
                oldest = comet;
        });

        if (count > MAX_COMETS)
            SendAction(oldest, ACTION_SHATTER);
    }

    GuidUnorderedSet _lotuses;
    Position _cometPlace;
    uint8 _stars = 0;
    bool _isDay = false;
};

// The image of a celestial. Whoever clicks it draws its constellation, and the celestial helps the raid.
struct npc_consorts_celestial_image : public ScriptedAI
{
    npc_consorts_celestial_image(Creature* creature) : ScriptedAI(creature), _summons(creature),
        _constellation(Constellations[0])
    {
        me->SetReactState(REACT_PASSIVE);
        for (Constellation const& constellation : Constellations)
            if (constellation.Image == me->GetEntry())
                _constellation = constellation;
    }

    void Reset() override
    {
        me->RemoveNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void JustSummoned(Creature* summon) override
    {
        _summons.Summon(summon);
    }

    void SummonedCreatureDespawn(Creature* summon) override
    {
        _summons.Despawn(summon);
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_ENCOUNTER_START:
            case ACTION_DUSK_COMES:
                _open = true;
                _used = false;
                me->SetVisible(true);
                _events.RescheduleEvent(EVENT_CHECK_FLAG, 1ms);
                break;
            case ACTION_ENCOUNTER_RESET:
                StopDrawing();
                _events.Reset();
                _open = false;
                _used = false;
                me->RemoveAurasDueToSpell(SPELL_IMAGE_CLOSED);
                me->RemoveNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
                me->SetVisible(true);
                break;
            default:
                break;
        }
    }

    bool BeforeSpellClick(Unit* clicker) override
    {
        return CanDraw() && clicker->IsPlayer() && clicker->IsAlive() && !clicker->HasAura(SPELL_ASTRAL_PLANE);
    }

    void OnSpellClick(Unit* clicker, bool& /*result*/) override
    {
        Player* player = clicker->ToPlayer();
        if (!player || _step != NOT_DRAWING)
            return;

        // The aura closes all four images for 40 seconds; the click's own spell does the same.
        DoCastSelf(SPELL_IMAGE_CLOSED, true);
        me->RemoveNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
        _drawerGuid = player->GetGUID();
        me->AddAura(SPELL_ASTRAL_PLANE, player);
        me->AddAura(_constellation.Invoke, player);

        _stars.fill(ObjectGuid::Empty);
        for (uint8 i = 0; i < STAR_COUNT; ++i)
            if (Creature* star = me->SummonCreature(NPC_CELESTIAL_STAR, Stars[i], TEMPSUMMON_TIMED_DESPAWN, 35000))
            {
                star->AI()->SetGUID(_drawerGuid);
                _stars[i] = star->GetGUID();
            }

        StartOver();
        _touched = NO_STAR;
        _events.RescheduleEvent(EVENT_LOOK, 200ms);
        _events.RescheduleEvent(EVENT_TIME_OVER, 30s);
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);
        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_CHECK_FLAG:
                    if (CanDraw())
                        me->SetNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
                    else
                        me->RemoveNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);

                    _events.Repeat(1s);
                    break;
                case EVENT_LOOK:
                    if (Look())
                        _events.Repeat(200ms);
                    break;
                case EVENT_TIME_OVER:
                    StopDrawing();
                    break;
                case EVENT_CRANE:
                    if (!IsFightOn(me))
                        break;

                    StrikeTwins();
                    if (--_cranes)
                        _events.Repeat(1s);
                    break;
                default:
                    break;
            }
        }
    }

private:
    static uint8 const NOT_DRAWING = 0xFF;

    enum Events
    {
        EVENT_CHECK_FLAG            = 1,
        EVENT_LOOK,
        EVENT_TIME_OVER,
        EVENT_CRANE
    };

    bool CanDraw() const
    {
        return _open && !_used && _step == NOT_DRAWING && !me->HasAura(SPELL_IMAGE_CLOSED);
    }

    // Where the drawing player is. False once the drawing is over.
    bool Look()
    {
        Player* player = ObjectAccessor::GetPlayer(*me, _drawerGuid);
        if (!player || !player->IsAlive() || !player->HasAura(SPELL_ASTRAL_PLANE))
        {
            StopDrawing();
            return false;
        }

        uint8 touched = NO_STAR;
        for (uint8 i = 0; i < STAR_COUNT; ++i)
            if (player->IsWithinDist2d(&Stars[i], StarReach))
                touched = i + 1;

        // Only the step into a star counts, not that he still stands in it.
        if (touched == _touched)
            return true;

        _touched = touched;
        if (touched == NO_STAR)
            return true;

        if (touched == _constellation.Line[_step])
        {
            Mark(touched, STAR_LIT);
            if (++_step == STARS_IN_LINE)
            {
                Finish();
                return false;
            }

            Mark(_constellation.Line[_step], STAR_NEXT);
        }
        else if (_step && touched != STAR_MIDDLE && touched != _constellation.Line[_step - 1])
            StartOver();

        return true;
    }

    void Mark(uint8 number, int32 state)
    {
        Creature* star = ObjectAccessor::GetCreature(*me, _stars[number - 1]);
        if (star && star->IsAIEnabled)
            star->AI()->DoAction(state);
    }

    void StartOver()
    {
        _step = 0;
        for (uint8 number = 1; number <= STAR_COUNT; ++number)
            Mark(number, number == _constellation.Line[0] ? STAR_NEXT : STAR_UNLIT);
    }

    void StopDrawing()
    {
        _step = NOT_DRAWING;
        _events.CancelEvent(EVENT_LOOK);
        _events.CancelEvent(EVENT_TIME_OVER);
        _summons.DespawnAll();
        if (Player* player = ObjectAccessor::GetPlayer(*me, _drawerGuid))
        {
            player->RemoveAurasDueToSpell(SPELL_ASTRAL_PLANE);
            player->RemoveAurasDueToSpell(_constellation.Invoke);
        }

        _drawerGuid.Clear();
    }

    void Finish()
    {
        StopDrawing();
        _used = true;
        Help();
        me->RemoveNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
        me->SetVisible(false);
    }

    void Help()
    {
        if (!IsFightOn(me))
            return;

        std::vector<Player*> const players = GetFighters(me->GetMap(), HallCenter, HallRadius);
        switch (me->GetEntry())
        {
            case NPC_FADED_IMAGE_NIUZAO:
                for (Player* player : players)
                {
                    int32 health = int32(player->CountPctFromMaxHealth(50));
                    me->CastCustomSpell(player, SPELL_FORTITUDE_OF_THE_OX, &health, nullptr, nullptr, true);
                }
                break;
            case NPC_FADED_IMAGE_YULON:
                for (Player* player : players)
                    me->AddAura(SpellFor(me, SPELL_SERPENTS_VITALITY), player);
                break;
            case NPC_FADED_IMAGE_XUEN:
                for (Player* player : players)
                    me->AddAura(SPELL_ALACRITY_HASTE, player);

                for (uint32 type : { DATA_LULIN, DATA_TWIN_CONSORTS })
                    if (Creature* twin = GetStandingTwin(me, type))
                        me->AddAura(SPELL_ALACRITY_SLOW, twin);
                break;
            case NPC_FADED_IMAGE_CHI_JI:
                _cranes = CRANE_TICKS;
                _events.RescheduleEvent(EVENT_CRANE, 1s);
                break;
            default:
                break;
        }
    }

    // The cranes fly through the hall. What they do counts as the players' damage.
    void StrikeTwins()
    {
        for (uint32 type : { DATA_LULIN, DATA_TWIN_CONSORTS })
            if (Creature* twin = GetStandingTwin(me, type))
                if (!twin->HasUnitFlag(UNIT_FLAG_NON_ATTACKABLE))
                {
                    int32 const damage = ValueOf(me, SPELL_CRANE_RUSH);
                    twin->LowerPlayerDamageReq(uint32(damage));
                    StrikeFor(me, twin, SPELL_CRANE_RUSH, damage);
                }
    }

    EventMap _events;
    SummonList _summons;
    Constellation _constellation;
    std::array<ObjectGuid, STAR_COUNT> _stars;
    ObjectGuid _drawerGuid;
    uint8 _step = NOT_DRAWING;
    uint8 _touched = NO_STAR;
    uint8 _cranes = 0;
    bool _open = false;
    bool _used = false;
};

// A star of a constellation. Only the player who draws it sees it.
struct npc_consorts_celestial_star : public ScriptedAI
{
    npc_consorts_celestial_star(Creature* creature) : ScriptedAI(creature)
    {
        MakeProp(me);
        me->SetDisableGravity(true);
        DoAction(STAR_UNLIT);
    }

    void SetGUID(ObjectGuid const& guid, int32 /*id*/) override
    {
        _drawerGuid = guid;
        me->UpdateObjectVisibility(true);
    }

    bool CanBeSeen(Player const* seer) override
    {
        return seer->GetGUID() == _drawerGuid || seer->IsGameMaster();
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void DoAction(int32 state) override
    {
        switch (state)
        {
            case STAR_UNLIT:
                me->SetDisplayId(DISPLAY_STAR);
                me->SetObjectScale(0.3f);
                break;
            case STAR_NEXT:
                me->SetDisplayId(DISPLAY_STAR);
                me->SetObjectScale(0.9f);
                break;
            case STAR_LIT:
                me->SetDisplayId(DISPLAY_BURNING_STAR);
                me->SetObjectScale(0.4f);
                break;
            default:
                break;
        }
    }

    void UpdateAI(uint32 /*diff*/) override { }

private:
    ObjectGuid _drawerGuid;
};

// The spores of a Moon Lotus crawl straight ahead and put to sleep whom they touch.
struct npc_consorts_lotus_wave : public ScriptedAI
{
    npc_consorts_lotus_wave(Creature* creature) : ScriptedAI(creature)
    {
        MakeProp(me);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        me->SetDisplayId(DISPLAY_SPORES);
        me->SetWalk(false);
        me->SetSpeed(MOVE_RUN, 0.35f);
        me->GetMotionMaster()->MovePoint(0, PointFrom(me->GetPosition(), 65.0f, me->GetOrientation()),
            FORCED_MOVEMENT_NONE, 0.0f, false);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        _timer += diff;
        if (_timer < 500)
            return;

        _timer = 0;
        for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), 2.5f))
        {
            if (IsBot(player))
                StrikeSparing(me, player, SPELL_SLUMBER_SPORES, 2, 1.0f);
            else if (!HasAuraFor(player, SPELL_SLUMBER_SPORES))
                DoCast(player, SPELL_SLUMBER_SPORES, true);
        }
    }

private:
    uint32 _timer = 0;
};

// A star of the Cosmic Barrage: hangs in the air until it is sent to somebody (SetGUID). The Celestial Shapers on the
// way to the hall call the same creature; theirs picks its victim itself.
struct npc_consorts_crashing_star : public ScriptedAI
{
    npc_consorts_crashing_star(Creature* creature) : ScriptedAI(creature)
    {
        MakeProp(me);
        me->SetDisableGravity(true);
    }

    void IsSummonedBy(WorldObject* summoner) override
    {
        me->SetDisplayId(DISPLAY_BURNING_STAR);
        me->SetObjectScale(0.3f);
        if (summoner && summoner->GetEntry() == NPC_CELESTIAL_SHAPER)
            _events.ScheduleEvent(EVENT_LAUNCH, 2s);
    }

    void SetGUID(ObjectGuid const& guid, int32 /*id*/) override
    {
        _targetGuid = guid;
        _events.RescheduleEvent(EVENT_LAUNCH, 1ms);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);
        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_LAUNCH:
                    Launch();
                    break;
                case EVENT_BURST:
                    me->CastSpell(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ(), SPELL_CRASHING_STAR,
                        true);
                    me->SetDisplayId(me->GetNativeDisplayId());
                    me->DespawnOrUnsummon(1s);
                    break;
                default:
                    break;
            }
        }
    }

private:
    enum Events
    {
        EVENT_LAUNCH                = 1,
        EVENT_BURST
    };

    void Launch()
    {
        Player* target = ObjectAccessor::GetPlayer(*me, _targetGuid);
        if (!target || !target->IsAlive())
            target = PickFighter(me->GetMap(), me->GetPosition(), 60.0f, [](Player* player)
                { return !IsTank(player); });

        if (!target)
        {
            me->DespawnOrUnsummon();
            return;
        }

        // Under Xuen's blessing one can walk away from it.
        Creature* lulin = GetTwin(me, DATA_LULIN);
        float const speed = lulin && HasAuraFor(lulin, SPELL_ALACRITY_SLOW) ? 15.0f : 45.0f;
        float const distance = std::max(1.0f, me->GetExactDist2d(target));
        me->GetMotionMaster()->MoveJump(target->GetPosition(), speed, 8.0f);
        _events.ScheduleEvent(EVENT_BURST, Milliseconds(uint32(distance / speed * 1000.0f) + 100));
    }

    EventMap _events;
    ObjectGuid _targetGuid;
};

// Beast of Nightmares: hunts one player. Nobody else sees it, and who heals its victim pays for it.
struct npc_consorts_beast_of_nightmares : public ScriptedAI
{
    npc_consorts_beast_of_nightmares(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        // The template says that nobody can choose it.
        me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
    }

    bool CanBeSeen(Player const* seer) override
    {
        return seer->GetGUID() == _victimGuid || seer->IsGameMaster();
    }

    void SetGUID(ObjectGuid const& guid, int32 /*id*/) override
    {
        _victimGuid = guid;
        me->UpdateObjectVisibility(true);
        if (Player* victim = ObjectAccessor::GetPlayer(*me, guid))
        {
            me->AddAura(SPELL_BEAST_OF_NIGHTMARES, victim);
            AttackStart(victim);
        }
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void JustDied(Unit* /*killer*/) override
    {
        Release();
        me->DespawnOrUnsummon(3s);
    }

    void OnDespawn() override
    {
        Release();
    }

    void UpdateAI(uint32 /*diff*/) override
    {
        Player* victim = ObjectAccessor::GetPlayer(*me, _victimGuid);
        if (!victim || !victim->IsAlive() || !IsFightOn(me))
        {
            me->DespawnOrUnsummon();
            return;
        }

        if (me->GetVictim() != victim)
            AttackStart(victim);

        DoMeleeAttackIfReady();
    }

private:
    void Release()
    {
        if (Player* victim = ObjectAccessor::GetPlayer(*me, _victimGuid))
            victim->RemoveAurasDueToSpell(SPELL_BEAST_OF_NIGHTMARES, me->GetGUID());
    }

    ObjectGuid _victimGuid;
};

// Ice Comet: cools Suen when she stands beside it, and whoever stands behind it, seen from her, is safe from her fire.
struct npc_consorts_ice_comet : public ScriptedAI
{
    npc_consorts_ice_comet(Creature* creature) : ScriptedAI(creature)
    {
        MakeProp(me);
        me->SetRegeneratingHealth(false);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        if (GameObject* tomb = me->SummonGameObject(GO_ICE_TOMB, me->GetPositionX(), me->GetPositionY(),
            me->GetPositionZ(), me->GetOrientation(), 0.0f, 0.0f, 0.0f, 0.0f, 0))
            _tombGuid = tomb->GetGUID();

        _events.ScheduleEvent(EVENT_SHADOW, 500ms);
        _events.ScheduleEvent(EVENT_COLD, 1s);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void DoAction(int32 action) override
    {
        if (action == ACTION_SHATTER)
            Shatter();
    }

    void OnDespawn() override
    {
        RemoveTomb();
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);
        while (uint32 eventId = _events.ExecuteEvent())
        {
            Creature* suen = GetStandingTwin(me, DATA_TWIN_CONSORTS);
            switch (eventId)
            {
                case EVENT_SHADOW:
                    if (suen)
                        GiveShadow(suen);

                    _events.Repeat(500ms);
                    break;
                case EVENT_COLD:
                    if (suen && Cool(suen))
                        return;

                    _events.Repeat(1s);
                    break;
                default:
                    break;
            }
        }
    }

private:
    enum Events
    {
        EVENT_SHADOW                = 1,
        EVENT_COLD
    };

    void GiveShadow(Creature* suen)
    {
        float const toComet = suen->GetExactDist2d(me);
        float const angle = suen->GetAngle(me);
        for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), 6.5f))
        {
            float const toPlayer = suen->GetExactDist2d(player);
            float const side = std::abs(std::sin(suen->GetAngle(player) - angle)) * toPlayer;
            if (toPlayer > toComet && side < 2.5f)
                HoldAura(me, player, SPELL_ICY_SHADOWS, 1200ms);
        }
    }

    // True once it has melted.
    bool Cool(Creature* suen)
    {
        // Bots do not pull her to the ice.
        float const reach = suen->AI()->GetData(DATA_HAS_HUMAN) ? 8.0f : HallRadius;
        if (me->GetExactDist2d(suen) > reach)
            return false;

        SendAction(suen, ACTION_CHILL);
        if (--_ice)
            return false;

        Shatter();
        return true;
    }

    void Shatter()
    {
        _events.Reset();
        RemoveTomb();
        me->DespawnOrUnsummon();
    }

    void RemoveTomb()
    {
        if (GameObject* tomb = ObjectAccessor::GetGameObject(*me, _tombGuid))
            tomb->DespawnOrUnsummon();

        _tombGuid.Clear();
    }

    EventMap _events;
    ObjectGuid _tombGuid;
    uint8 _ice = 20;                        // seconds beside her
};

// Tidal Force: waves from Lu'lin's place, each in another direction.
struct npc_consorts_tidal_force : public ScriptedAI
{
    npc_consorts_tidal_force(Creature* creature) : ScriptedAI(creature)
    {
        MakeProp(me);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        _timer += diff;
        if (_timer < 1000 || _waves == TIDAL_WAVES)
            return;

        _timer = 0;
        ++_waves;
        FaceNow(me, frand(0.0f, 2.0f * float(M_PI)));
        DoCastSelf(SPELL_TIDAL_FORCE_WAVE, true);
        if (_waves == TIDAL_WAVES)
            me->DespawnOrUnsummon(1s);
    }

private:
    uint32 _timer = 0;
    uint8 _waves = 0;
};

// Heroic: Lurker in the Night. Unseen it strikes the whole raid; in the light it has to fight.
struct npc_consorts_lurker : public ScriptedAI
{
    npc_consorts_lurker(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
    }

    bool CanBeSeen(Player const* seer) override
    {
        return !_hidden || seer->IsGameMaster();
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void DoAction(int32 action) override
    {
        if (action != ACTION_REVEAL || !_hidden)
            return;

        _hidden = false;
        me->UpdateObjectVisibility(true);
        me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
        me->SetReactState(REACT_AGGRESSIVE);
        if (Player* target = PickFighter(me->GetMap(), HallCenter, HallRadius))
        {
            DoZoneInCombat();
            AttackStart(target);
        }
    }

    void JustDied(Unit* /*killer*/) override
    {
        me->DespawnOrUnsummon(5s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!IsFightOn(me))
        {
            me->DespawnOrUnsummon();
            return;
        }

        if (_hidden)
        {
            _timer += diff;
            if (_timer >= 2500)
            {
                _timer = 0;
                DoCastSelf(SPELL_DARKNESS, true);
            }
            return;
        }

        if (UpdateVictim())
            DoMeleeAttackIfReady();
    }

private:
    uint32 _timer = 0;
    bool _hidden = true;
};

// 137405 - Tears of the Sun: one or two players at a time, three or four of twenty-five, and tanks only if nobody else
// is left
class spell_consorts_tears_of_the_sun : public SpellScript
{
    PrepareSpellScript(spell_consorts_tears_of_the_sun);

    void PickTargets(std::list<WorldObject*>& targets)
    {
        std::size_t const count = GetCaster()->GetMap()->Is25ManRaid() ? urand(3, 4) : urand(1, 2);
        std::list<WorldObject*> others = targets;
        others.remove_if([](WorldObject* target)
        {
            Unit* unit = target->ToUnit();
            return !unit || !unit->IsPlayer() || IsTank(unit);
        });

        if (!others.empty())
            targets = others;

        if (targets.size() > count)
            Acore::Containers::RandomResize(targets, count);
    }

    // Thirteen hits in ten seconds.
    void Spare()
    {
        if (Unit* target = GetHitUnit())
            SetHitDamage(SpareBot(target, GetHitDamage(), 4));
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_consorts_tears_of_the_sun::PickTargets,
            EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
        OnHit += SpellHitFn(spell_consorts_tears_of_the_sun::Spare);
    }
};

// 137341 - Beast of Nightmares: whoever heals its victim is burnt by it (MoP's fourth effect, 137360)
class spell_consorts_beast_of_nightmares : public AuraScript
{
    PrepareAuraScript(spell_consorts_beast_of_nightmares);

    bool CheckProc(ProcEventInfo& eventInfo)
    {
        Unit* healer = eventInfo.GetActor();
        return healer && healer->IsPlayer() && healer != GetTarget() && eventInfo.GetHealInfo()
            && eventInfo.GetHealInfo()->GetHeal();
    }

    void HandleProc(ProcEventInfo& eventInfo)
    {
        PreventDefaultAction();
        Unit* beast = GetCaster();
        Unit* healer = eventInfo.GetActor();
        if (!beast || !healer)
            return;

        // Bots do not stop healing.
        Aura* corruption = GetAuraFor(healer, SPELL_CORRUPTED_HEALING);
        if (IsBot(healer) && corruption && corruption->GetStackAmount() >= MAX_CORRUPTION_ON_BOT)
            return;

        beast->CastSpell(healer, SPELL_CORRUPTED_HEALING, true);
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(spell_consorts_beast_of_nightmares::CheckProc);
        OnProc += AuraProcFn(spell_consorts_beast_of_nightmares::HandleProc);
    }
};

// 137129, 137403, 137414, 137419, 137492, 137716: bots neither step aside nor hide behind the ice
class spell_consorts_spare_bots : public SpellScript
{
    PrepareSpellScript(spell_consorts_spare_bots);

    void Spare(SpellEffIndex /*effIndex*/)
    {
        Unit* target = GetHitUnit();
        if (!target)
            return;

        // The inferno strikes eight times in a row.
        bool const isInferno = GetSpellInfo()->Id == SpellFor(GetCaster(), SPELL_NUCLEAR_INFERNO_HIT);
        SetHitDamage(SpareBot(target, GetHitDamage(), isInferno ? 8 : 30));
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_consorts_spare_bots::Spare, EFFECT_ALL, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

void AddSC_boss_twin_consorts_dc()
{
    RegisterToTCreatureAI(boss_consorts_suen);
    RegisterToTCreatureAI(boss_consorts_lulin);
    RegisterToTCreatureAI(npc_consorts_celestial_image);
    RegisterToTCreatureAI(npc_consorts_celestial_star);
    RegisterToTCreatureAI(npc_consorts_lotus_wave);
    RegisterToTCreatureAI(npc_consorts_crashing_star);
    RegisterToTCreatureAI(npc_consorts_beast_of_nightmares);
    RegisterToTCreatureAI(npc_consorts_ice_comet);
    RegisterToTCreatureAI(npc_consorts_tidal_force);
    RegisterToTCreatureAI(npc_consorts_lurker);
    RegisterSpellScript(spell_consorts_tears_of_the_sun);
    RegisterSpellScript(spell_consorts_beast_of_nightmares);
    RegisterSpellScript(spell_consorts_spare_bots);
}
