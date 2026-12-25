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
 * Trial of Valor (map 1648): Odyn, with Hymdall and Hyrja.
 *
 * Ported from ArgusCore 7.3.5 (src/server/scripts/BrokenIsles/TrialOfValor/boss_odyn.cpp at aba56ec9), compared with
 * LegionCore 7.3.5 (src/server/scripts/Legion/TrialOfValor/boss_tov_odyn.cpp at 9fa16d1ff). Both are GPL-2.0-or-later.
 *
 *   boss_odyn_tov              creature 114263
 *   npc_hymdall_tov            creature 114361
 *   npc_hyrja_tov              creature 114360
 *   npc_valarjar_runebearer_tov creature 114996
 *
 * The fight. Odyn greets the raid from his throne. Stage 1: Hymdall and Hyrja fight; he draws power out of three
 * (heroic: five) runes in the floor and lets go an Unerring Blast after 30 seconds. A runebearer comes for every
 * rune; its shield falls only in the rune of its own colour, and its death puts the rune out. When both lieutenants
 * are down to 25 percent at the same time they leave and Odyn leaps down. Stage 2: spears of light with fragments,
 * all five runes; on heroic one of the lieutenants comes back at a time until 85 percent. Stage 3 at 55 percent:
 * storm bolts that grow, Storm of Justice, Stormforged Spear, Cleansing Flame. At 10 percent he yields.
 *
 * DC deltas vs ArgusCore:
 *   * No Mythic and Raid Finder parts (Runic Brand, Radiant Smite, Protected, the marks of the achievement).
 *   * He is in combat from the first blow on, on his throne and out of reach: the raid has one fight, a wipe is seen by
 *     him, and the health for the size of the raid is set at the pull.
 *   * A reset brings all three back at once instead of a respawn after 30 seconds.
 *   * Every area is a check of the script for players only: 3.3.5 gives such spells every unit around as target. The
 *     fragments, blades, tempests and flames are marks with an end of their own.
 *   * What grows (blast per rune, storm bolts, flames) is worked out in the script; the auras that did it (276, 255) do
 *     nothing in 3.3.5.
 *   * He yields by the way of Immerseus: loot in a chest, credit and lockout by the script.
 *
 * What a bot has to do: hit what is nearest, no more. A runebearer that is after a bot walks into its rune by itself;
 * the bond that makes the lieutenants invulnerable forms only when a player at a keyboard holds one of them; in a raid
 * mostly of bots a lieutenant at 25 percent kneels and waits for the other one instead of healing itself.
 */

#include "Creature.h"
#include "GameObject.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "trial_of_valor_dc.h"
#include <array>

using namespace TrialOfValor;
using namespace DCTrialOfValor;
using DCPandaria::SayIfText;

namespace
{
enum OdynSpells
{
    // Odyn
    SPELL_DRAW_POWER                = 227503,       // 30 seconds, the picture only
    SPELL_UNERRING_BLAST            = 227629,       // the cast
    SPELL_UNERRING_BLAST_MISSILE    = 230989,       // triggers 230990
    SPELL_UNERRING_BLAST_DAMAGE     = 230990,
    SPELL_ODYNS_TEST                = 227626,
    SPELL_SPEAR_OF_LIGHT            = 228870,       // a missile that triggers 227712
    SPELL_SPEAR_OF_LIGHT_LANDS      = 227712,       // damage, and the spear in the floor
    SPELL_FRAGMENT_LOOK             = 227782,
    SPELL_FRAGMENT                  = 227781,
    SPELL_SPEAR_HOLY                = 228734,
    SPELL_SPEAR_THUNDER             = 228740,
    SPELL_ARCING_STORM              = 229254,       // the picture only
    SPELL_ARCING_STORM_BOLT         = 229255,
    SPELL_CLEANSING_FLAME_1         = 227448,
    SPELL_CLEANSING_FLAME_2         = 227455,
    SPELL_CLEANSING_FLAME_3         = 227456,
    SPELL_CLEANSING_FLAME_DAMAGE    = 228683,
    SPELL_CLEANSING_FLAME_STACKS    = 228686,
    SPELL_STORM_OF_JUSTICE          = 227807,       // the mark on the player
    SPELL_STORM_OF_JUSTICE_DAMAGE   = 227808,
    SPELL_RAGING_TEMPEST_LOOK       = 227804,
    SPELL_RAGING_TEMPEST            = 227811,
    SPELL_STORMFORGED_SPEAR         = 228914,       // the missile
    SPELL_STORMFORGED_SPEAR_HIT     = 228932,
    SPELL_STORMFORGED_SPEAR_WAIT    = 228918,
    SPELL_STORMFORGED_SPEAR_BLAST   = 228915,

    // The lieutenants
    SPELL_VALARJARS_BOND            = 228018,
    SPELL_VALARJARS_BOND_ODYN       = 229529,
    SPELL_REVIVIFY                  = 228171,
    SPELL_DANCING_BLADE             = 228003,       // a missile that triggers 228004
    SPELL_DANCING_BLADE_LANDS       = 228004,       // damage, and the blade in the floor
    SPELL_DANCING_BLADE_LOOK        = 228006,
    SPELL_DANCING_BLADE_DAMAGE      = 228007,
    SPELL_HORN_OF_VALOR             = 228012,
    SPELL_HORN_OF_VALOR_ECHO        = 228874,
    SPELL_EXPEL_LIGHT               = 228029,
    SPELL_EXPEL_LIGHT_DAMAGE        = 228030,
    SPELL_SHIELD_OF_LIGHT           = 228162,
    SPELL_SHIELD_OF_LIGHT_MARK      = 228270,

    // The runebearers: shield and mark of the five colours
    SPELL_RUNEBEARER_ARRIVES        = 230415,
    SPELL_RUNIC_SHIELD_GREEN        = 227594,
    SPELL_RUNIC_SHIELD_BLUE         = 227595,
    SPELL_RUNIC_SHIELD_YELLOW       = 227596,
    SPELL_RUNIC_SHIELD_ORANGE       = 227597,
    SPELL_RUNIC_SHIELD_PURPLE       = 227598,
    SPELL_BRANDED_GREEN             = 227500,
    SPELL_BRANDED_BLUE              = 227499,
    SPELL_BRANDED_YELLOW            = 227498,
    SPELL_BRANDED_ORANGE            = 227491,
    SPELL_BRANDED_PURPLE            = 227490
};

enum OdynTexts : uint8
{
    SAY_STAGE_3                     = 5,
    EMOTE_DRAW_POWER                = 7,
    SAY_DRAW_POWER                  = 8,
    SAY_KILL                        = 9,
    SAY_TEST_OF_THE_AGES            = 11,
    SAY_STORM_OF_JUSTICE            = 14,
    SAY_STAGE_2                     = 15,
    SAY_YIELDS                      = 16,
    SAY_WIPE                        = 17,
    EMOTE_STORMFORGED_SPEAR         = 18,
    SAY_UNERRING_BLAST              = 19,
    SAY_GREETING_1                  = 20,
    SAY_GREETING_2                  = 21,
    SAY_GREETING_3                  = 22,

    // Hyrja
    EMOTE_SHIELD_OF_LIGHT           = 5,
    SAY_HYRJA_AGGRO                 = 6,

    // Hymdall
    EMOTE_HORN_OF_VALOR             = 5,
    SAY_HORN_OF_VALOR               = 6,

    // both
    SAY_LIEUTENANT_LEAVES           = 7,
    SAY_LIEUTENANT_KILL             = 8,
    SAY_LIEUTENANT_WIPE             = 9
};

enum OdynEvents
{
    EVENT_DRAW_POWER                = 1,
    EVENT_POWER,
    EVENT_CLEAR_RUNES,
    EVENT_LEAP,
    EVENT_SPEAR_OF_LIGHT,
    EVENT_TEST_OF_THE_AGES,
    EVENT_ARCING_STORM,
    EVENT_CLEANSING_FLAME,
    EVENT_FLAME_BURNS,
    EVENT_STORM_OF_JUSTICE,
    EVENT_STORMFORGED_SPEAR,

    EVENT_BOND,
    EVENT_DANCING_BLADE,
    EVENT_HORN_OF_VALOR,
    EVENT_EXPEL_LIGHT,
    EVENT_SHIELD_OF_LIGHT
};

enum OdynStages : uint8
{
    STAGE_THRONE                    = 0,
    STAGE_LIEUTENANTS               = 1,
    STAGE_ODYN                      = 2,
    STAGE_STORM                     = 3,
    STAGE_YIELDED                   = 4
};

enum OdynMisc
{
    DATA_RUNE_INDEX                 = 1,
    DATA_SUBDUED                    = 2
};

struct Rune
{
    uint32 object;          // the DATA_ number of the rune in the floor
    Position place;
    Position bearer;        // where its runebearer comes in
    uint32 shield;
    uint32 brand;
};

std::size_t const RuneCount = 5;

std::array<Rune, RuneCount> const OdynRunes =
{{
    { DATA_RUNE_GREEN,  { 2461.41f, 528.715f, 749.0f }, { 2465.967f, 484.0451f, 749.0782f, 2.251f },
        SPELL_RUNIC_SHIELD_GREEN,  SPELL_BRANDED_GREEN  },
    { DATA_RUNE_BLUE,   { 2437.73f, 559.928f, 749.0f }, { 2409.139f, 485.3073f, 749.0782f, 1.117f },
        SPELL_RUNIC_SHIELD_BLUE,   SPELL_BRANDED_BLUE   },
    { DATA_RUNE_YELLOW, { 2403.40f, 548.135f, 749.0f }, { 2496.684f, 556.941f, 749.0782f, 3.526f },
        SPELL_RUNIC_SHIELD_YELLOW, SPELL_BRANDED_YELLOW },
    { DATA_RUNE_ORANGE, { 2403.38f, 509.320f, 749.0f }, { 2466.094f, 573.3021f, 749.0782f, 4.014f },
        SPELL_RUNIC_SHIELD_ORANGE, SPELL_BRANDED_ORANGE },
    { DATA_RUNE_PURPLE, { 2437.72f, 497.518f, 749.0f }, { 2496.595f, 501.7517f, 749.0782f, 2.740f },
        SPELL_RUNIC_SHIELD_PURPLE, SPELL_BRANDED_PURPLE }
}};

float const RuneRadius              = 4.5f;
float const LeapSpeed               = 25.0f;
float const LeapHeight              = 10.0f;
float const FlameInnerRadius        = 29.0f;        // inside of it nothing burns
float const FlameGapHalfAngle       = 0.646f;       // nor in the wedge to the west, 37 degrees to both sides
float const FragmentSpeed           = 6.0f;
int32 const SubduedPct              = 25;
int32 const RejoinedLeavesPct       = 85;
int32 const StormPct                = 55;
int32 const YieldPct                = 10;
uint8 const TestStacks              = 10;           // of Odyn's Test: another tank's turn
uint32 const GossipMenuSkyJump      = 20502;

Position const OdynFloorPos         = { 2399.73f, 528.816f, 748.997f, 0.0f };
Position const OdynYieldPos         = { 2399.73f, 528.816f, 748.997f, 5.48697f };
Position const HymdallBalconyPos    = { 2402.68f, 477.41f, 772.893f, 1.57f };
Position const HyrjaBalconyPos      = { 2403.665f, 582.083f, 772.89f, 4.71f };
Position const HymdallRejoinPos     = { 2410.51f, 508.8186f, 748.9946f, 0.913f };
Position const HyrjaRejoinPos       = { 2414.0634f, 552.47f, 748.9953f, 4.821f };

// True where Cleansing Flame burns: everything outside the inner ring but the wedge around the throne's side.
bool IsInFlame(Position const& place)
{
    float const x = place.GetPositionX() - OdynRoomCenter.GetPositionX();
    float const y = place.GetPositionY() - OdynRoomCenter.GetPositionY();
    if (x * x + y * y < FlameInnerRadius * FlameInnerRadius)
        return false;

    return std::abs(std::atan2(y, -x)) > FlameGapHalfAngle;
}
}

// Odyn
struct boss_odyn_tov : public TOVBossAI
{
    boss_odyn_tov(Creature* creature) : TOVBossAI(creature, DATA_ODYN, OdynRoomCenter, OdynRoomRadius) { }

    void Reset() override
    {
        // BossAI would set the state back to "not started", also after his victory.
        if (instance->IsBossDone(DATA_ODYN))
        {
            _stage = STAGE_YIELDED;
            _atHome = false;
            StandYielded();
            return;
        }

        TOVBossAI::Reset();
        _stage = STAGE_THRONE;
        _ended = false;
        _greetingStarted = false;
        _runeActive.fill(false);
        _fragments.clear();
        _tempests.clear();
        _lastMeleeTarget.Clear();
        _energy = 0;
        _bolts = 0;
        _flames = 0;
        _flameTime = 0;
        _justices = 0;
        _spears = 0;
        _hyrjaNext = true;
        me->SetReactState(REACT_PASSIVE);
        me->SetFaction(FACTION_MONSTER_2);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        me->ReplaceAllNpcFlags(UNIT_NPC_FLAG_NONE);
        SetEnergy(me, 0);
    }

    void JustEngagedWith(Unit* who) override
    {
        if (_stage != STAGE_THRONE)
            return;

        _stage = STAGE_LIEUTENANTS;
        TOVBossAI::JustEngagedWith(who);
        instance->SetData(DATA_GREETING, DONE);
        events.ScheduleEvent(EVENT_DRAW_POWER, IsHeroic() ? 40s : 45s);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        if (_stage == STAGE_YIELDED || me->IsInEvadeMode())
            return;

        if (_stage != STAGE_THRONE)
            SayIfText(me, SAY_WIPE);

        // Before the instance forgets the fight: the lieutenants go home with him.
        for (uint32 type : { DATA_HYMDALL, DATA_HYRJA })
            SendAction(instance->GetCreature(type), ACTION_RESET);

        PutTo(me, me->GetHomePosition());
        TOVBossAI::EnterEvadeMode(why);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer() && _stage >= STAGE_ODYN)
            SayIfText(me, SAY_KILL);
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_ENGAGED:
                if (_stage == STAGE_THRONE)
                    DoZoneInCombat();
                break;
            case ACTION_EVADES:
                // A lieutenant has nobody left it could hit. It is a wipe, or somebody has died in its arms.
                if (_stage == STAGE_THRONE || IsWipe(me->GetMap(), OdynRoomCenter, OdynRoomRadius))
                    EnterEvadeMode(EVADE_REASON_NO_HOSTILES);
                break;
            case ACTION_SUBDUED:
                if (_stage == STAGE_LIEUTENANTS && IsSubdued(DATA_HYMDALL) && IsSubdued(DATA_HYRJA))
                    StartStageTwo();
                break;
            default:
                break;
        }
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/) override
    {
        if (_ended || (_stage != STAGE_ODYN && _stage != STAGE_STORM))
        {
            damage = 0;
            return;
        }

        if (me->HealthBelowPctDamaged(YieldPct, damage))
        {
            uint32 const floor = me->CountPctFromMaxHealth(YieldPct);
            damage = me->GetHealth() > floor ? me->GetHealth() - floor : 0;
            _ended = true;          // closed in the next update, not from inside of a blow
        }
    }

    // Odyn's Test: every further blow on the same target makes him faster. A blow on somebody else ends it.
    void DamageDealt(Unit* victim, uint32& /*damage*/, DamageEffectType type, SpellSchoolMask /*school*/) override
    {
        if (type != DIRECT_DAMAGE)
            return;

        if (victim->GetGUID() == _lastMeleeTarget)
        {
            DoCastSelf(SPELL_ODYNS_TEST, true);
            Aura const* test = GetAuraFor(me, SPELL_ODYNS_TEST);
            if (test && test->GetStackAmount() >= TestStacks)
                After(1ms, [this]() { ChangeTank(); });
        }
        else
        {
            RemoveAuraFor(me, SPELL_ODYNS_TEST);
            _lastMeleeTarget = victim->GetGUID();
        }
    }

    void JustSummoned(Creature* summon) override
    {
        TOVBossAI::JustSummoned(summon);

        switch (summon->GetEntry())
        {
            case NPC_SPEAR_OF_LIGHT:
                MakeProp(summon);
                summon->DespawnOrUnsummon(14s);
                ThrowFragments(summon->GetPosition());
                break;
            case NPC_DANCING_BLADE:
                MakeProp(summon);
                summon->DespawnOrUnsummon(30s);
                ShowLook(summon, SPELL_DANCING_BLADE_LOOK);
                AddZone(summon, 6.0f, SPELL_DANCING_BLADE_DAMAGE);
                break;
            case NPC_RAGING_TEMPEST:
                MakeProp(summon);
                ShowLook(summon, SPELL_RAGING_TEMPEST_LOOK);
                _tempests.push_back({ summon->GetGUID(), 0 });
                break;
            default:
                break;
        }
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        if (summon->GetEntry() == NPC_VALARJAR_RUNEBEARER)
            SetRune(summon->AI()->GetData(DATA_RUNE_INDEX), false);
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        if (spell->Id != SpellFor(me, SPELL_UNERRING_BLAST))
            return;

        uint32 const runes = uint32(std::ranges::count(_runeActive, true));
        for (Player* player : Fighters())
        {
            DoCast(player, SPELL_UNERRING_BLAST_MISSILE, true);
            // The missile does the first part. Every rune that still burns adds twice as much, for a bot 15 percent
            // of its health.
            if (runes)
                After(Milliseconds(uint32(me->GetDistance(player) / 45.0f * IN_MILLISECONDS)),
                    [this, runes, guid = player->GetGUID()]()
                {
                    if (Player* victim = ObjectAccessor::GetPlayer(*me, guid))
                        StrikeSparing(me, victim, SPELL_UNERRING_BLAST_DAMAGE, int32(runes) * 15, runes * 2.0f);
                });
        }

        events.ScheduleEvent(EVENT_CLEAR_RUNES, 5s);
        if (_stage == STAGE_LIEUTENANTS || _stage == STAGE_ODYN)
            events.RescheduleEvent(EVENT_DRAW_POWER, IsHeroic() ? 32s : 42s);
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spell) override
    {
        if (spell->Id != SpellFor(me, SPELL_STORMFORGED_SPEAR) || !target->IsPlayer())
            return;

        // The farther he runs the less it hurts: all of it up to 10 yards, a tenth from 60 yards on.
        float factor = std::clamp(1.0f - (me->GetDistance2d(target) - 10.0f) * 0.018f, 0.1f, 1.0f);
        if (HasAuraFor(target, SPELL_STORMFORGED_SPEAR_HIT))
            factor *= 2.0f;

        StrikeSparing(me, target, SPELL_STORMFORGED_SPEAR_HIT, 45, factor);
        if (!target->IsAlive())
            return;

        HoldAura(me, target, SPELL_STORMFORGED_SPEAR_HIT, 15s);
        HoldAura(me, target, SPELL_STORMFORGED_SPEAR_WAIT, 6s);
        RelieveTank(me, SPELL_STORMFORGED_SPEAR_HIT, 1, OdynRoomRadius);
        After(6s, [this, guid = target->GetGUID()]()
        {
            if (Player* carrier = ObjectAccessor::GetPlayer(*me, guid))
                me->CastSpell(carrier, SPELL_STORMFORGED_SPEAR_BLAST, true);    // only its picture (1648.py, SHOWN)
            for (Player* player : Fighters())
                StrikeWith(me, player, SPELL_STORMFORGED_SPEAR_BLAST);
        });
    }

    void sGossipSelect(Player* player, uint32 menuId, uint32 /*option*/) override
    {
        if (_stage != STAGE_YIELDED || menuId != GossipMenuSkyJump)
            return;

        CloseGossipMenuFor(player);
        if (player->IsInCombat())
            return;

        BringBots(player, HelheimPos);
        BringTo(player, HelheimPos);
    }

    void UpdateAI(uint32 diff) override
    {
        if (_stage == STAGE_YIELDED)
        {
            // The core has put him on his throne when the map was loaded.
            if (!_atHome)
            {
                _atHome = true;
                PutTo(me, OdynYieldPos);
            }
            return;
        }

        if (_ended)
        {
            Finish();
            return;
        }

        if (_stage == STAGE_THRONE)
        {
            scheduler.Update(diff);
            Greet(diff);
            return;
        }

        if (!RunFight(diff))
            return;

        if (_stage == STAGE_ODYN && me->HealthBelowPct(StormPct) && !me->HasUnitState(UNIT_STATE_JUMPING))
            StartStageThree();

        UpdateFragments(diff);
        UpdateTempests(diff);
        RunEvents();

        if (!me->HasReactState(REACT_PASSIVE))
            DoMeleeAttackIfReady();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_DRAW_POWER:
                DrawPower();
                break;
            case EVENT_POWER:
                _energy = std::min<uint32>(_energy + 1, 30);
                SetEnergy(me, _energy * 100 / 30);
                if (_energy < 30)
                    events.ScheduleEvent(EVENT_POWER, 1s);
                else
                {
                    SayIfText(me, SAY_UNERRING_BLAST);
                    if (DoCastSelf(SPELL_UNERRING_BLAST) != SPELL_CAST_OK)
                        events.ScheduleEvent(EVENT_POWER, 1s);
                }
                break;
            case EVENT_CLEAR_RUNES:
                ClearRunes();
                break;
            case EVENT_LEAP:
                me->GetMotionMaster()->MoveJump(OdynFloorPos, LeapSpeed, LeapHeight);
                After(LeapTime(OdynFloorPos) + 200ms, [this]() { JoinFight(); });
                break;
            case EVENT_SPEAR_OF_LIGHT:
                for (Player* player : PickApart(me, OdynRoomRadius * 2.0f, 3, 8.0f))
                    me->CastSpell(player->GetPositionX(), player->GetPositionY(), player->GetPositionZ(),
                        SPELL_SPEAR_OF_LIGHT, true);
                events.ScheduleEvent(EVENT_SPEAR_OF_LIGHT, 10s);
                break;
            case EVENT_TEST_OF_THE_AGES:
                SayIfText(me, SAY_TEST_OF_THE_AGES);
                SendAction(instance->GetCreature(_hyrjaNext ? DATA_HYRJA : DATA_HYMDALL), ACTION_REJOIN);
                _hyrjaNext = !_hyrjaNext;
                events.ScheduleEvent(EVENT_TEST_OF_THE_AGES, 69500ms);
                break;
            case EVENT_ARCING_STORM:
                ThrowBolt();
                events.ScheduleEvent(EVENT_ARCING_STORM, 1500ms);
                break;
            case EVENT_CLEANSING_FLAME:
            {
                static std::array<uint32, 3> const looks =
                    { SPELL_CLEANSING_FLAME_1, SPELL_CLEANSING_FLAME_2, SPELL_CLEANSING_FLAME_3 };
                PlaceMark(me, OdynRoomCenter, 35s, looks[_flames++ % looks.size()]);
                _flameTime = 0;
                events.RescheduleEvent(EVENT_FLAME_BURNS, 9s);
                events.ScheduleEvent(EVENT_CLEANSING_FLAME, 35s);
                break;
            }
            case EVENT_FLAME_BURNS:
                Burn();
                if (++_flameTime < 26)
                    events.ScheduleEvent(EVENT_FLAME_BURNS, 1s);
                break;
            case EVENT_STORM_OF_JUSTICE:
                CallStorm();
                events.ScheduleEvent(EVENT_STORM_OF_JUSTICE, (++_justices % 3) ? 11s : 13500ms);
                break;
            case EVENT_STORMFORGED_SPEAR:
                if (Unit* victim = me->GetVictim())
                {
                    SayIfText(me, EMOTE_STORMFORGED_SPEAR, victim);
                    DoCast(victim, SPELL_STORMFORGED_SPEAR);
                }
                events.ScheduleEvent(EVENT_STORMFORGED_SPEAR, (++_spears % 3) ? 11s : 13500ms);
                break;
            default:
                break;
        }
    }

protected:
    void CleanUp() override
    {
        ClearRunes();
        for (uint32 spellId : { SPELL_STORMFORGED_SPEAR_HIT, SPELL_STORMFORGED_SPEAR_WAIT, SPELL_STORM_OF_JUSTICE,
            SPELL_CLEANSING_FLAME_STACKS, SPELL_DANCING_BLADE_DAMAGE, SPELL_FRAGMENT, SPELL_EXPEL_LIGHT,
            SPELL_SHIELD_OF_LIGHT_MARK })
            RemoveAuraFromPlayers(me, spellId);
    }

private:
    struct Tempest
    {
        ObjectGuid guid;
        uint32 rests;           // milliseconds until it strikes again
    };

    Milliseconds LeapTime(Position const& goal) const
    {
        return Milliseconds(uint32(me->GetExactDist2d(&goal) / LeapSpeed * IN_MILLISECONDS));
    }

    // RelieveTank for stacks that are on him instead of the tank. No bot knows that it has to take him then.
    void ChangeTank()
    {
        Player* tank = me->GetVictim() ? me->GetVictim()->ToPlayer() : nullptr;
        if (!tank)
            return;

        for (Player* other : Fighters())
        {
            if (other == tank || other->IsCharmed() || !IsTank(other) || (!IsBot(other) && !IsBot(tank))
                || HasAuraFor(other, SPELL_STORMFORGED_SPEAR_HIT))
                continue;

            ThreatManager& threat = me->GetThreatMgr();
            threat.AddThreat(other, threat.GetThreat(tank) * 1.5f + 1.0f, nullptr, true, true);
            threat.ModifyThreatByPercent(tank, -50);
            return;
        }
    }

    bool IsSubdued(uint32 type) const
    {
        Creature* lieutenant = instance->GetCreature(type);
        return lieutenant && lieutenant->IsAIEnabled && lieutenant->AI()->GetData(DATA_SUBDUED);
    }

    // He speaks once per raid; after a wipe the lieutenants are ready at once.
    void Greet(uint32 diff)
    {
        if (_greetingStarted || instance->GetData(DATA_GREETING) == DONE)
            return;

        _greetTimer += diff;
        if (_greetTimer < IN_MILLISECONDS)
            return;

        _greetTimer = 0;
        if (GetFighters(me->GetMap(), OdynRoomCenter, 75.0f).empty())
            return;

        _greetingStarted = true;
        SayIfText(me, SAY_GREETING_1);
        scheduler.Schedule(14s, [this](TaskContext const& /*context*/) { SayIfText(me, SAY_GREETING_2); });
        scheduler.Schedule(25s, [this](TaskContext const& /*context*/)
        {
            SayIfText(me, SAY_GREETING_3);
            instance->SetData(DATA_GREETING, DONE);
        });
    }

    void SetRune(uint32 index, bool active)
    {
        if (index >= RuneCount)
            return;

        _runeActive[index] = active;
        if (GameObject* rune = instance->GetGameObject(OdynRunes[index].object))
            rune->SetGoState(active ? GO_STATE_ACTIVE : GO_STATE_READY);
    }

    void ClearRunes()
    {
        for (uint32 i = 0; i < RuneCount; ++i)
            SetRune(i, false);

        events.CancelEvent(EVENT_POWER);
        events.CancelEvent(EVENT_CLEAR_RUNES);
        summons.DespawnEntry(NPC_VALARJAR_RUNEBEARER);
        RemoveAuraFor(me, SPELL_DRAW_POWER);
        _energy = 0;
        SetEnergy(me, 0);
    }

    void DrawPower()
    {
        std::vector<Player*> fighters = Fighters();
        if (fighters.empty())
            return;

        // Those who hold somebody are the last ones a runebearer comes for.
        Acore::Containers::RandomShuffle(fighters);
        std::ranges::stable_partition(fighters, [](Player* player) { return !IsTank(player); });

        SayIfText(me, EMOTE_DRAW_POWER);
        SayIfText(me, SAY_DRAW_POWER);

        std::vector<uint32> runes = { 0, 1, 2, 3, 4 };
        if (_stage == STAGE_LIEUTENANTS && !IsHeroic())
            Acore::Containers::RandomResize(runes, 3);

        for (std::size_t i = 0; i < runes.size(); ++i)
        {
            Creature* bearer = me->SummonCreature(NPC_VALARJAR_RUNEBEARER, OdynRunes[runes[i]].bearer,
                TEMPSUMMON_CORPSE_TIMED_DESPAWN, 3000);
            if (!bearer)
                continue;

            SetRune(runes[i], true);
            bearer->AI()->SetData(DATA_RUNE_INDEX, runes[i]);
            bearer->AI()->SetGUID(fighters[i % fighters.size()]->GetGUID(), DATA_RUNE_INDEX);
        }

        DoCastSelf(SPELL_DRAW_POWER, true);
        _energy = 0;
        SetEnergy(me, 0);
        events.RescheduleEvent(EVENT_POWER, 1s);
    }

    void StartStageTwo()
    {
        _stage = STAGE_ODYN;
        SayIfText(me, SAY_STAGE_2);
        events.CancelEvent(EVENT_DRAW_POWER);
        events.ScheduleEvent(EVENT_LEAP, 8s);
        for (uint32 type : { DATA_HYMDALL, DATA_HYRJA })
            SendAction(instance->GetCreature(type), ACTION_WITHDRAW);
    }

    void JoinFight()
    {
        me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        me->SetReactState(REACT_AGGRESSIVE);
        DoCastSelf(SPELL_SPEAR_HOLY, true);
        DoZoneInCombat();
        // The last blast of the first stage may have set one already.
        events.RescheduleEvent(EVENT_DRAW_POWER, 43s);
        events.ScheduleEvent(EVENT_SPEAR_OF_LIGHT, 10s);
        if (IsHeroic())
            events.ScheduleEvent(EVENT_TEST_OF_THE_AGES, 16s);
    }

    void StartStageThree()
    {
        _stage = STAGE_STORM;
        me->InterruptNonMeleeSpells(false);
        SayIfText(me, SAY_STAGE_3);
        events.Reset();
        ClearRunes();
        for (uint32 type : { DATA_HYMDALL, DATA_HYRJA })
            SendAction(instance->GetCreature(type), ACTION_WITHDRAW);

        RemoveAuraFor(me, SPELL_SPEAR_HOLY);
        DoCastSelf(SPELL_SPEAR_THUNDER, true);
        DoCastSelf(SPELL_ARCING_STORM, true);
        events.ScheduleEvent(EVENT_CLEANSING_FLAME, 1s);
        events.ScheduleEvent(EVENT_ARCING_STORM, 1500ms);
        events.ScheduleEvent(EVENT_STORM_OF_JUSTICE, 4s);
        events.ScheduleEvent(EVENT_STORMFORGED_SPEAR, 9s);
    }

    // Five fragments fly outwards from a spear that has struck the floor.
    void ThrowFragments(Position const& spear)
    {
        for (uint32 i = 0; i < 5; ++i)
        {
            float const angle = 2.0f * float(M_PI) * i / 5;
            Creature* fragment = PlaceMark(me, PointFrom(spear, 3.0f, angle), 12s, SPELL_FRAGMENT_LOOK);
            if (!fragment)
                continue;

            fragment->GetMotionMaster()->MovePoint(1, PointFrom(spear, 75.0f, angle), FORCED_MOVEMENT_NONE,
                FragmentSpeed, false);
            _fragments.push_back(fragment->GetGUID());
        }
    }

    // A fragment breaks on the first player it touches.
    void UpdateFragments(uint32 diff)
    {
        _fragmentTimer += diff;
        if (_fragmentTimer < 300)
            return;

        _fragmentTimer = 0;
        std::erase_if(_fragments, [this](ObjectGuid const& guid)
        {
            Creature* fragment = me->GetMap()->GetCreature(guid);
            if (!fragment)
                return true;

            std::vector<Player*> const touched = GetFighters(me->GetMap(), fragment->GetPosition(), 2.0f);
            if (touched.empty())
                return false;

            StrikeWith(me, touched.front(), SPELL_FRAGMENT);
            if (touched.front()->IsAlive())
                me->AddAura(SpellFor(me, SPELL_FRAGMENT), touched.front());
            fragment->DespawnOrUnsummon();
            return true;
        });
    }

    // A tempest throws up whoever steps on it. One that has caught a bot is used up: the bot would stay in it.
    void UpdateTempests(uint32 diff)
    {
        std::erase_if(_tempests, [this, diff](Tempest& tempest)
        {
            if (tempest.rests > diff)
            {
                tempest.rests -= diff;
                return false;
            }

            Creature* storm = me->GetMap()->GetCreature(tempest.guid);
            if (!storm)
                return true;

            tempest.rests = 300;
            bool usedUp = false;
            for (Player* player : GetFighters(me->GetMap(), storm->GetPosition(), 2.0f))
            {
                storm->CastSpell(storm, SPELL_RAGING_TEMPEST, true);
                StrikeWith(me, player, SPELL_RAGING_TEMPEST);
                PushFrom(storm->GetPosition(), player, 4.0f, 22.0f);
                tempest.rests = 3000;
                usedUp |= IsBot(player);
            }

            if (usedUp)
                storm->DespawnOrUnsummon();
            return usedUp;
        });
    }

    void ThrowBolt()
    {
        std::vector<Player*> const victims = PickVictims(me, OdynRoomRadius * 2.0f, 40);
        if (victims.empty())
            return;

        // The bolts grow by 5 percent (heroic 10) each. A bot does not lose more than a fifth of its health to one.
        Player* victim = Acore::Containers::SelectRandomContainerElement(victims);
        float const factor = 1.0f + _bolts++ * (IsHeroic() ? 0.10f : 0.05f);
        int32 const damage = SpareBot(victim, int32(ValueOf(me, SPELL_ARCING_STORM_BOLT) * factor), 20);
        me->CastCustomSpell(SPELL_ARCING_STORM_BOLT, SPELLVALUE_BASE_POINT0, damage, victim, true);
    }

    void Burn()
    {
        for (Player* player : Fighters())
        {
            if (!IsInFlame(player->GetPosition()))
                continue;

            if (IsBot(player))
            {
                StrikeSparing(me, player, SPELL_CLEANSING_FLAME_DAMAGE, 6);
                continue;
            }

            StrikeWith(me, player, SPELL_CLEANSING_FLAME_DAMAGE,
                1.0f + GetCounter(player, SPELL_CLEANSING_FLAME_STACKS));
            if (player->IsAlive())
            {
                HoldAura(me, player, SPELL_CLEANSING_FLAME_STACKS, 2s);
                SetCounter(player, SPELL_CLEANSING_FLAME_STACKS, GetCounter(player, SPELL_CLEANSING_FLAME_STACKS) + 1);
            }
        }
    }

    // Four players carry the storm for five seconds: 8 yards around each of them, and a tempest stays where they were.
    void CallStorm()
    {
        SayIfText(me, SAY_STORM_OF_JUSTICE);
        for (Player* player : PickApart(me, OdynRoomRadius * 2.0f, 4, 8.0f))
        {
            HoldAura(me, player, SPELL_STORM_OF_JUSTICE, 5s);
            After(5s, [this, guid = player->GetGUID()]()
            {
                Player* carrier = ObjectAccessor::GetPlayer(*me, guid);
                if (!carrier || !carrier->IsInMap(me))
                    return;

                RemoveAuraFor(carrier, SPELL_STORM_OF_JUSTICE);
                Position const place = carrier->GetPosition();
                me->CastSpell(carrier, SPELL_STORM_OF_JUSTICE_DAMAGE, true);
                for (Player* victim : GetFighters(me->GetMap(), place, 8.0f))
                    StrikeWith(me, victim, SPELL_STORM_OF_JUSTICE_DAMAGE);

                Position floor = place;
                floor.m_positionZ = OdynRoomCenter.GetPositionZ();
                me->SummonCreature(NPC_RAGING_TEMPEST, floor, TEMPSUMMON_TIMED_DESPAWN, 300 * IN_MILLISECONDS);
            });
        }
    }

    void StandYielded()
    {
        me->SetFaction(FACTION_FRIENDLY);
        me->SetReactState(REACT_PASSIVE);
        me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        me->SetNpcFlag(UNIT_NPC_FLAG_GOSSIP | UNIT_NPC_FLAG_QUESTGIVER);
    }

    void Finish()
    {
        _stage = STAGE_YIELDED;
        _ended = false;
        _atHome = true;
        events.Reset();
        scheduler.CancelAll();
        EndFight();
        summons.DespawnAll();
        _fragments.clear();
        _tempests.clear();
        for (uint32 type : { DATA_HYMDALL, DATA_HYRJA })
            SendAction(instance->GetCreature(type), ACTION_DONE);

        ReportKill(me);
        YieldFight(me);
        StandYielded();
        instance->SetBossState(DATA_ODYN, DONE);
        CreditEncounter(me, NPC_ODYN);
        // Nobody kills him, so his quest gets its credit from here.
        for (auto const& ref : me->GetMap()->GetPlayers())
            if (Player* player = ref.GetSource())
                player->KilledMonsterCredit(NPC_ODYN);

        SayIfText(me, SAY_YIELDS);
        me->setActive(false);
        if (me->GetExactDist2d(&OdynYieldPos) > 3.0f)
            me->GetMotionMaster()->MovePoint(1, OdynYieldPos);
    }

    uint8 _stage = STAGE_THRONE;
    bool _ended = false;
    bool _atHome = true;
    bool _greetingStarted = false;
    bool _hyrjaNext = true;
    uint32 _greetTimer = 0;
    uint32 _energy = 0;                     // seconds of Draw Power
    uint32 _bolts = 0;
    uint32 _flames = 0;
    uint32 _flameTime = 0;                  // seconds the present flame has burnt
    uint32 _justices = 0;
    uint32 _spears = 0;
    uint32 _fragmentTimer = 0;
    std::array<bool, RuneCount> _runeActive = { };
    GuidVector _fragments;
    std::vector<Tempest> _tempests;
    ObjectGuid _lastMeleeTarget;
};

// What Hymdall and Hyrja have in common.
struct OdynLieutenantAI : public ScriptedAI
{
    OdynLieutenantAI(Creature* creature, uint32 partner, Position const& balcony, Position const& rejoin) :
        ScriptedAI(creature), instance(creature->GetInstanceScript()), _partner(partner), _balcony(balcony),
        _rejoin(rejoin) { }

    void Reset() override
    {
        events.Reset();
        scheduler.CancelAll();
        _state = State::Waiting;
        _second = false;
        _subdued = false;
        _kneels = false;
        _pending = false;
        me->SetStandState(UNIT_STAND_STATE_STAND);
        me->SetFullHealth();
        if (instance->IsBossDone(DATA_ODYN))
            Befriend();
        else if (instance->GetData(DATA_GREETING) == DONE)
            BecomeHostile();
        else
            Befriend();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _state = State::Fighting;
        me->setActive(true);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me, 2);
        events.Reset();
        events.ScheduleEvent(EVENT_BOND, 1s);
        ScheduleAbilities();
        if (_second)
            return;

        DoZoneInCombat();
        SendAction(instance->GetCreature(DATA_ODYN), ACTION_ENGAGED);
        if (Creature* partner = instance->GetCreature(_partner))
            if (!partner->IsEngaged())
                DoZoneInCombat(partner);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        if (_resetting)
        {
            ScriptedAI::EnterEvadeMode(why);
            return;
        }

        if (_state != State::Fighting)
            return;

        // Odyn decides whether the raid has wiped. If it has not, the next one in the hall is its enemy.
        SendAction(instance->GetCreature(DATA_ODYN), ACTION_EVADES);
        if (_state == State::Fighting)
            DoZoneInCombat();
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            SayIfText(me, SAY_LIEUTENANT_KILL);
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_FREE:
                if (_state == State::Waiting && !me->IsEngaged())
                    BecomeHostile();
                break;
            case ACTION_WITHDRAW:
                Withdraw();
                break;
            case ACTION_REJOIN:
                if (_state == State::Away)
                    Rejoin();
                break;
            case ACTION_RESET:
                _resetting = true;
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
                me->RemoveAllAuras();
                PutTo(me, me->GetHomePosition());
                if (!me->IsInEvadeMode())
                    EnterEvadeMode(EVADE_REASON_OTHER);
                _resetting = false;
                break;
            case ACTION_DONE:
                Withdraw();
                LeaveCombat();
                Befriend();
                me->setActive(false);
                break;
            default:
                break;
        }
    }

    uint32 GetData(uint32 type) const override
    {
        return type == DATA_SUBDUED ? uint32(_subdued) : 0;
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/) override
    {
        if (_state != State::Fighting || _subdued || _pending)
        {
            damage = 0;
            return;
        }

        int32 const floorPct = _second ? RejoinedLeavesPct : SubduedPct;
        if (!me->HealthBelowPctDamaged(floorPct, damage))
            return;

        uint32 const floor = me->CountPctFromMaxHealth(floorPct);
        damage = me->GetHealth() > floor ? me->GetHealth() - floor : 0;
        _subdued = !_second;
        _pending = true;            // handled in the next update, not from inside of a blow
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        // Revivify has gone through: the other one was not brought down in time.
        if (spell->Id == SpellFor(me, SPELL_REVIVIFY))
            _subdued = false;
        else
            OnAbilityCast(spell);
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
        if (_state != State::Fighting)
            return;

        // The direction of an aimed cast ends here, also when the fight is about to end.
        bool const aims = IsAiming();
        if (!UpdateVictim())
            return;

        if (_pending)
        {
            _pending = false;
            if (_second)
                Withdraw();
            else
                BowDown();
            return;
        }

        if (_kneels)
            return;

        events.Update(diff);
        if (aims || me->HasUnitState(UNIT_STATE_CASTING))
            return;

        // Somebody has interrupted Revivify: it stays at 25 percent and tries again.
        if (_subdued)
        {
            DoCastSelf(SPELL_REVIVIFY);
            return;
        }

        if (uint32 eventId = events.ExecuteEvent())
        {
            if (eventId == EVENT_BOND)
            {
                CheckBond();
                events.ScheduleEvent(EVENT_BOND, 1s);
            }
            else
                ExecuteAbility(eventId);
        }

        if (!me->HasUnitState(UNIT_STATE_CASTING))
            DoMeleeAttackIfReady();
    }

protected:
    enum class State : uint8 { Waiting, Fighting, Away, Rejoining };

    virtual void ScheduleAbilities() = 0;
    virtual void ExecuteAbility(uint32 eventId) = 0;
    virtual void OnAbilityCast(SpellInfo const* spell) = 0;
    virtual bool IsAiming() { return false; }

    // Ability of a lieutenant after a delay; it does not come any more when the lieutenant has left.
    void Later(Milliseconds delay, std::function<void()>&& then)
    {
        scheduler.Schedule(delay, [this, then = std::move(then)](TaskContext const& /*context*/)
        {
            if (_state == State::Fighting && instance->GetBossState(DATA_ODYN) == IN_PROGRESS)
                then();
        });
    }

    InstanceScript* const instance;
    EventMap events;
    bool _second = false;           // back in the hall for the Test of the Ages

private:
    void Befriend()
    {
        me->SetFaction(FACTION_FRIENDLY);
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
    }

    void BecomeHostile()
    {
        me->SetFaction(FACTION_MONSTER_2);
        me->SetReactState(REACT_AGGRESSIVE);
        me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
    }

    void BowDown()
    {
        me->InterruptNonMeleeSpells(false);
        // Bots cannot bring two down in the same ten seconds: it waits on its knees for the other one.
        if (IsMostlyBots(me->GetMap()))
        {
            _kneels = true;
            me->SetReactState(REACT_PASSIVE);
            me->AttackStop();
            me->GetMotionMaster()->Clear();
            me->GetMotionMaster()->MoveIdle();
            me->StopMoving();
            me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
            me->SetStandState(UNIT_STAND_STATE_KNEEL);
        }
        else
            DoCastSelf(SPELL_REVIVIFY);

        SendAction(instance->GetCreature(DATA_ODYN), ACTION_SUBDUED);
    }

    void Withdraw()
    {
        // One that is just coming back turns round as soon as it has landed.
        if (_state == State::Away || _state == State::Waiting)
            return;

        _state = State::Away;
        _kneels = false;
        _pending = false;
        events.Reset();
        scheduler.CancelAll();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        SayIfText(me, SAY_LIEUTENANT_LEAVES);
        me->InterruptNonMeleeSpells(true);
        IsAiming();
        RemoveAuraFor(me, SPELL_VALARJARS_BOND);
        RemoveAuraFor(me, SPELL_VALARJARS_BOND_ODYN);
        me->SetStandState(UNIT_STAND_STATE_STAND);
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        LeaveCombat();
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MoveJump(_balcony, LeapSpeed, LeapHeight);
    }

    void LeaveCombat()
    {
        // What still burns on it would pull the raid back into a fight that nobody ends.
        me->RemoveAppliedAuras([](AuraApplication const* application) { return !application->IsPositive(); });
        me->AttackStop();
        me->CombatStop(true);
        me->GetThreatMgr().ClearAllThreat();
        EngagementOver();
    }

    void Rejoin()
    {
        _state = State::Rejoining;
        _second = true;
        _subdued = false;
        me->SetFullHealth();
        Milliseconds const time(uint32(me->GetExactDist2d(&_rejoin) / LeapSpeed * IN_MILLISECONDS) + 200);
        me->GetMotionMaster()->MoveJump(_rejoin, LeapSpeed, LeapHeight);
        scheduler.Schedule(time, [this](TaskContext const& /*context*/)
        {
            if (_state != State::Rejoining || instance->GetBossState(DATA_ODYN) != IN_PROGRESS)
                return;

            BecomeHostile();
            DoZoneInCombat();
        });
    }

    static bool IsHeldByHuman(Creature const* creature)
    {
        Unit const* victim = creature->GetVictim();
        return victim && victim->IsPlayer() && !IsBot(victim);
    }

    // Within 35 yards of each other they take next to no damage. Two bots cannot hold them apart, so the bond needs a
    // player at a keyboard on one of them.
    void CheckBond()
    {
        Creature* other = instance->GetCreature(_second ? uint32(DATA_ODYN) : _partner);
        bool const bound = other && other->IsAlive() && me->IsWithinDist2d(other, 35.0f)
            && (IsHeldByHuman(me) || IsHeldByHuman(other));
        if (_second)
        {
            if (bound)
            {
                HoldAura(me, me, SPELL_VALARJARS_BOND_ODYN, 1500ms);
                HoldAura(other, other, SPELL_VALARJARS_BOND_ODYN, 1500ms);
            }
            return;
        }

        if (!bound)
            RemoveAuraFor(me, SPELL_VALARJARS_BOND);
        else if (!HasAuraFor(me, SPELL_VALARJARS_BOND))
            DoCastSelf(SPELL_VALARJARS_BOND, true);
    }

    State _state = State::Waiting;
    uint32 const _partner;
    Position const _balcony;
    Position const _rejoin;
    bool _subdued = false;
    bool _kneels = false;
    bool _pending = false;
    bool _resetting = false;
};

// Hymdall
struct npc_hymdall_tov : public OdynLieutenantAI
{
    npc_hymdall_tov(Creature* creature) :
        OdynLieutenantAI(creature, DATA_HYRJA, HymdallBalconyPos, HymdallRejoinPos) { }

    // The blade belongs to Odyn's fight: he keeps the ground effects of all three.
    void JustSummoned(Creature* summon) override
    {
        if (Creature* odyn = instance->GetCreature(DATA_ODYN))
            odyn->AI()->JustSummoned(summon);
    }

protected:
    void ScheduleAbilities() override
    {
        _horns = 0;
        events.ScheduleEvent(EVENT_DANCING_BLADE, 20s);
        events.ScheduleEvent(EVENT_HORN_OF_VALOR, !_second && IsHeroic() ? 8s : 10s);
    }

    void ExecuteAbility(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_DANCING_BLADE:
                for (Player* player : PickVictims(me, 80.0f, 1))
                    me->CastSpell(player->GetPositionX(), player->GetPositionY(), player->GetPositionZ(),
                        SPELL_DANCING_BLADE, false);
                events.ScheduleEvent(EVENT_DANCING_BLADE, 20s);
                break;
            case EVENT_HORN_OF_VALOR:
                SayIfText(me, EMOTE_HORN_OF_VALOR);
                SayIfText(me, SAY_HORN_OF_VALOR);
                DoCastSelf(SPELL_HORN_OF_VALOR);
                events.ScheduleEvent(EVENT_HORN_OF_VALOR, !IsHeroic() ? 75s : (++_horns % 2) ? 27s : 43s);
                break;
            default:
                break;
        }
    }

    void OnAbilityCast(SpellInfo const* spell) override
    {
        if (spell->Id != SpellFor(me, SPELL_HORN_OF_VALOR))
            return;

        // First whoever stands around him, then everybody around everybody else.
        for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), 15.0f))
            StrikeSparing(me, player, SPELL_HORN_OF_VALOR, 30);

        std::vector<Player*> const fighters = GetFighters(me->GetMap(), OdynRoomCenter, OdynRoomRadius);
        for (Player* victim : fighters)
        {
            // Bots stand in a heap. All of them together count as one.
            me->CastSpell(victim, SPELL_HORN_OF_VALOR_ECHO, true);
            uint32 echoes = 0;
            bool botNear = false;
            for (Player* other : fighters)
            {
                if (other == victim || !other->IsWithinDist2d(victim, 5.0f))
                    continue;

                if (IsBot(other))
                    botNear = true;
                else
                    ++echoes;
            }

            if (IsBot(victim))
                echoes = std::min<uint32>(echoes, 1);
            echoes += uint32(botNear);
            if (echoes && victim->IsAlive())
                StrikeWith(me, victim, SPELL_HORN_OF_VALOR_ECHO, float(echoes));
        }
    }

private:
    uint32 _horns = 0;
};

// Hyrja
struct npc_hyrja_tov : public OdynLieutenantAI
{
    npc_hyrja_tov(Creature* creature) :
        OdynLieutenantAI(creature, DATA_HYMDALL, HyrjaBalconyPos, HyrjaRejoinPos) { }

protected:
    void ScheduleAbilities() override
    {
        _expels = 0;
        _shields = 0;
        if (_second)
        {
            events.ScheduleEvent(EVENT_EXPEL_LIGHT, 5s);
            events.ScheduleEvent(EVENT_SHIELD_OF_LIGHT, 9500ms);
            return;
        }

        SayIfText(me, SAY_HYRJA_AGGRO);
        events.ScheduleEvent(EVENT_SHIELD_OF_LIGHT, IsHeroic() ? 24s : 30s);
        events.ScheduleEvent(EVENT_EXPEL_LIGHT, IsHeroic() ? 32s : 40s);
    }

    void ExecuteAbility(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_EXPEL_LIGHT:
                ExpelLight();
                ++_expels;
                if (_second)
                    events.ScheduleEvent(EVENT_EXPEL_LIGHT, 18s);
                else if (IsHeroic())
                    events.ScheduleEvent(EVENT_EXPEL_LIGHT, (_expels % 2) ? 32s : 38s);
                else
                    events.ScheduleEvent(EVENT_EXPEL_LIGHT, (_expels % 2) ? 20s : 55s);
                break;
            case EVENT_SHIELD_OF_LIGHT:
                for (Player* player : PickVictims(me, 150.0f, 1))
                {
                    SayIfText(me, EMOTE_SHIELD_OF_LIGHT, player);
                    HoldAura(me, player, SPELL_SHIELD_OF_LIGHT_MARK, 4s);
                    _shield.Start(me, player, SPELL_SHIELD_OF_LIGHT);
                }
                ++_shields;
                if (_second)
                    events.ScheduleEvent(EVENT_SHIELD_OF_LIGHT, 25500ms);
                else if (IsHeroic())
                    events.ScheduleEvent(EVENT_SHIELD_OF_LIGHT, (_shields % 2) ? 32s : 38s);
                else
                    events.ScheduleEvent(EVENT_SHIELD_OF_LIGHT, 75s);
                break;
            default:
                break;
        }
    }

    bool IsAiming() override { return _shield.IsRunning(me); }

    // The shield flies straight ahead, seven yards wide; everybody it hits takes a part.
    void OnAbilityCast(SpellInfo const* spell) override
    {
        if (spell->Id != SpellFor(me, SPELL_SHIELD_OF_LIGHT))
            return;

        std::vector<Player*> hit = GetFighters(me->GetMap(), OdynRoomCenter, OdynRoomRadius);
        std::erase_if(hit, [this](Player* player)
        {
            return DistanceToRay(me->GetPosition(), me->GetOrientation(), player->GetPosition()) > 3.5f;
        });
        for (Player* player : hit)
        {
            int32 const share = ValueOf(me, SPELL_SHIELD_OF_LIGHT, EFFECT_1) / int32(hit.size());
            StrikeFor(me, player, SPELL_SHIELD_OF_LIGHT, SpareBot(player, share, 30));
            PushFrom(me->GetPosition(), player, 15.0f, 10.0f);
        }
    }

private:
    void ExpelLight()
    {
        for (Player* player : PickVictims(me, 100.0f, 1))
        {
            DoCast(player, SPELL_EXPEL_LIGHT);
            // Three seconds on the player, after the way there.
            Later(Milliseconds(3000 + uint32(me->GetDistance(player) / 20.0f * IN_MILLISECONDS)),
                [this, guid = player->GetGUID()]()
            {
                Player* carrier = ObjectAccessor::GetPlayer(*me, guid);
                if (!carrier || !carrier->IsInMap(me))
                    return;

                me->CastSpell(carrier, SPELL_EXPEL_LIGHT_DAMAGE, true);
                for (Player* victim : GetFighters(me->GetMap(), carrier->GetPosition(), 8.0f))
                    StrikeSparing(me, victim, SPELL_EXPEL_LIGHT_DAMAGE, 15);
            });
        }
    }

    AimedCast _shield;
    uint32 _expels = 0;
    uint32 _shields = 0;
};

// Valarjar Runebearer: goes for one player. Its shield is off only in the rune of its colour.
struct npc_valarjar_runebearer_tov : public ScriptedAI
{
    npc_valarjar_runebearer_tov(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->SetFaction(FACTION_MONSTER_2);
        me->SetReactState(REACT_PASSIVE);
        MakeSteadfast(me);
    }

    void SetData(uint32 type, uint32 value) override
    {
        if (type != DATA_RUNE_INDEX || value >= RuneCount)
            return;

        _rune = value;
        DoCastSelf(SPELL_RUNEBEARER_ARRIVES, true);
        DoCastSelf(OdynRunes[_rune].shield, true);
    }

    uint32 GetData(uint32 type) const override
    {
        return type == DATA_RUNE_INDEX ? _rune : 0;
    }

    void SetGUID(ObjectGuid const& guid, int32 type) override
    {
        if (type != DATA_RUNE_INDEX || _rune >= RuneCount)
            return;

        _target = guid;
        DoZoneInCombat();
        Player* target = ObjectAccessor::GetPlayer(*me, guid);
        if (!target)
            return;

        me->AddAura(OdynRunes[_rune].brand, target);
        SetBeam(me, guid, OdynRunes[_rune].brand);
        if (IsBot(target))
            WalkToRune();
        else
        {
            me->SetReactState(REACT_AGGRESSIVE);
            me->GetThreatMgr().AddThreat(target, 1000000.0f, nullptr, true, true);
            me->GetThreatMgr().FixateTarget(target);
            AttackStart(target);
        }
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }       // Odyn takes it away

    void JustDied(Unit* /*killer*/) override
    {
        SetBeam(me, ObjectGuid::Empty, 0);
        if (Player* target = ObjectAccessor::GetPlayer(*me, _target))
            target->RemoveAurasDueToSpell(OdynRunes[_rune].brand, me->GetGUID());
    }

    void UpdateAI(uint32 diff) override
    {
        if (_rune >= RuneCount)
            return;

        _timer += diff;
        if (_timer >= 500)
        {
            _timer = 0;
            bool const inRune = me->IsWithinDist2d(&OdynRunes[_rune].place, RuneRadius);
            if (inRune)
                me->RemoveAurasDueToSpell(OdynRunes[_rune].shield);
            else if (!me->HasAura(OdynRunes[_rune].shield))
                DoCastSelf(OdynRunes[_rune].shield, true);

            // The one it was after is dead: it goes where it has to go by itself.
            Player* target = ObjectAccessor::GetPlayer(*me, _target);
            if (!_walks && (!target || !target->IsAlive() || !target->IsInMap(me)))
                WalkToRune();
        }

        if (UpdateVictim() && !_walks)
            DoMeleeAttackIfReady();
    }

private:
    void WalkToRune()
    {
        _walks = true;
        me->GetThreatMgr().ClearFixate();
        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MovePoint(1, OdynRunes[_rune].place);
    }

    uint32 _rune = RuneCount;
    uint32 _timer = 0;
    bool _walks = false;
    ObjectGuid _target;
};

void AddSC_boss_odyn_tov_dc()
{
    RegisterTOVCreatureAI(boss_odyn_tov);
    RegisterTOVCreatureAI(npc_hymdall_tov);
    RegisterTOVCreatureAI(npc_hyrja_tov);
    RegisterTOVCreatureAI(npc_valarjar_runebearer_tov);
}
