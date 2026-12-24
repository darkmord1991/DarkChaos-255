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
 * Mogu'shan Vaults (map 1008): Gara'jal the Spiritbinder.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/MogushanVault/boss_garajal.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   boss_garajal                       creature 60143
 *   npc_garajal_ghost                  creature 61140
 *   npc_spirit_totem                   creature 60240
 *   npc_shadowy_minion                 creatures 60940 (among the living), 60184 (in the spirit world)
 *   npc_soul_cutter                    creature 62003
 *   npc_spirit_totem_intro             creatures 60512, 60513
 *   spell_spiritual_grasp              spell 115982
 *
 * The fight: voodoo dolls share the damage their bearers take, the tank is always one of them. Breaking a spirit
 * totem sends up to three (25 players: five) players beside it into the spirit world, where the shadowy minions can
 * be fought that hurt the living. Every ninety seconds the tank is banished alone with a severer of souls. At 20 % he
 * frenzies and uses neither totems nor banishment any more; after six minutes he ends the fight.
 *
 * DC deltas vs LoA:
 *   * The way back from the spirit world was an extra action button that worked at full health. Here whoever has had
 *     full health for three seconds goes back by himself. After 28 of the 30 seconds everybody goes back; in heroic
 *     mode only playerbots do, a player dies then, as in MoP.
 *   * A totem nobody breaks breaks by itself after 25 seconds. If no player is in the fight, bots cross over, a healer
 *     first. LoA let the totem stand, and the minions could then never be fought.
 *   * At most 8 (25 players: 15) shadowy minions at a time, and no new ones after the frenzy, when nobody can reach
 *     them any more. LoA summoned them without an end.
 *   * A banished playerbot comes back after 20 seconds at the latest, whether its severer is dead or not. When the
 *     banished player dies or leaves, the severers go at once.
 *   * Voodoo Dolls: aura 300 copies damage to the caster of the aura in this core, so every doll gets the aura from
 *     every other doll. The boss is held on the tank by a fixate of his threat list instead of 10,000 threat and an
 *     immunity against taunts, and LoA took the first element of the list of dolls without asking for one.
 *   * He comes down when the Zandalari in his room are dead, by himself: the war wyvern that carried him is scenery and
 *     goes then. LoA waited for the death of everybody within 150 yards.
 *   * No floating body of the ones who crossed over (it needs a copy of the player's looks on a visible creature), and
 *     no Spiritual Innervation: the auras have no values in the client's data, LoA's were empty as well.
 *   * No fixed health for 10 players, no achievement (126022).
 */

#include "Containers.h"
#include "Creature.h"
#include "EventMap.h"
#include "InstanceScript.h"
#include "Map.h"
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
#include <array>
#include <list>
#include <unordered_map>
#include <vector>

using namespace MogushanVaults;

namespace
{
enum GarajalSpells
{
    SPELL_BANISHMENT                = 116272,       // phases 2 and 4
    SPELL_SOUL_SEVER_SUICIDE        = 116278,       // kills after thirty seconds
    SPELL_SOUL_SEVER_DAMAGE         = 117337,
    SPELL_MIGHTY_MOJO               = 115964,
    SPELL_VOODOO_DOLL               = 122151,
    SPELL_VOODOO_DOLL_SHARE         = 116000,
    SPELL_RIGHT_CROSS               = 117215,
    SPELL_LEFT_HOOK                 = 117218,
    SPELL_HAMMER_FIST               = 117219,
    SPELL_SWEEPING_KICK             = 117222,
    SPELL_FRENZY                    = 117752,
    SPELL_FINAL_DESTINATION         = 118469,
    SPELL_FINAL_DESTINATION_KILL    = 118443,

    SPELL_SHADOW_BOLT               = 122118,
    SPELL_SPIRITUAL_GRASP           = 118421,
    SPELL_SPIRITUAL_GRASP_DAMAGE    = 115982,
    SPELL_SOUL_EXPLOSION            = 120639,

    SPELL_CROSSED_OVER              = 116161,       // phase 2, kills after thirty seconds
    SPELL_FRAGILE_THREAD            = 116227,
    SPELL_FRAIL_SOUL                = 117723,       // heroic

    SPELL_GHOST_VISUAL              = 22650,        // stock: Ghost Visual
    SPELL_SPIRIT_HOVER              = 75333,        // stock
    SPELL_TOTEM_BEAM                = 46664         // stock: Cosmetic - Portal Beam
};

enum GarajalEvents
{
    EVENT_SHADOWY_ATTACK            = 1,
    EVENT_SPIRIT_TOTEM,
    EVENT_SHADOWY_MINION_1,
    EVENT_SHADOWY_MINION_2,
    EVENT_VOODOO_DOLLS,
    EVENT_BANISHMENT,

    // They run on while he casts
    EVENT_CHECK_ROOM,
    EVENT_SPIRIT_WORLD,
    EVENT_FINAL_DESTINATION,
    EVENT_FINAL_DESTINATION_KILL
};

enum GarajalActions
{
    ACTION_SEVERER_DIED             = 100
};

enum GarajalTexts
{
    TALK_AGGRO                      = 0,
    TALK_SLAY                       = 1,
    TALK_FRENZY                     = 2,
    TALK_FRENZY_EMOTE               = 3,
    TALK_TOTEM_EMOTE                = 4,
    TALK_DOLLS_EMOTE                = 5,
    TALK_DOLL_WHISPER               = 6,

    TALK_GHOST_DEATH                = 0
};

enum GarajalMisc
{
    NPC_GARAJAL_GHOST               = 61140,
    NPC_TOTEM_SKULL_INTRO           = 60513,
    DISPLAY_INVISIBLE               = 11686,
    PHASE_LIVING                    = 1,
    PHASE_SPIRITS                   = 2,
    PHASE_BANISHED                  = 4,
    POINT_HOME                      = 1
};

Position const GarajalCenter = { 4277.08f, 1341.35f, 454.55f, 0.0f };
Position const GarajalHome = { 4276.72f, 1341.38f, 454.46f, 3.12f };
float const GarajalRoomRadius = 45.0f;

std::array<Position, 3> const SevererPositions =
{{
    { 4253.18f, 1341.66f, 454.154f, 6.265f },
    { 4294.58f, 1357.74f, 454.154f, 4.778f },
    { 4294.58f, 1324.02f, 454.154f, 1.609f }
}};

Creature* GetGarajalInFight(Unit const* unit)
{
    InstanceScript* instance = unit->GetInstanceScript();
    if (!instance || instance->GetBossState(DATA_GARAJAL) != IN_PROGRESS)
        return nullptr;

    Creature* garajal = instance->GetCreature(DATA_GARAJAL);
    return garajal && garajal->IsAlive() ? garajal : nullptr;
}

bool IsAwayFromTheLiving(Player const* player)
{
    return DCPandariaMSV::HasAuraFor(player, SPELL_CROSSED_OVER)
        || DCPandariaMSV::HasAuraFor(player, SPELL_BANISHMENT);
}

Position RandomPlace()
{
    return DCPandariaMSV::PointFrom(GarajalCenter, frand(0.0f, 30.0f), frand(0.0f, 2.0f * float(M_PI)));
}
}

// 60143 - Gara'jal the Spiritbinder
struct boss_garajal : public BossAI
{
    boss_garajal(Creature* creature) : BossAI(creature, DATA_GARAJAL) { }

    void Reset() override
    {
        _Reset();
        _roomEvents.Reset();
        _attacks.clear();
        _fullHealth.clear();
        _banished.Clear();
        _frenzied = false;
        // He is there for the living and for the spirits alike.
        me->SetPhaseMask(PHASE_LIVING | PHASE_SPIRITS, true);
        me->SetHomePosition(GarajalHome);
        if (_down)
            me->SetReactState(REACT_AGGRESSIVE);
        else
        {
            me->SetReactState(REACT_PASSIVE);
            me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        }

        DoCastSelf(SPELL_MIGHTY_MOJO, true);
        ClearPlayers();
        if (instance)
            instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    }

    void JustEngagedWith(Unit* who) override
    {
        _JustEngagedWith(who);
        if (!me->IsEngaged())
            return;

        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        DCPandaria::SayIfText(me, TALK_AGGRO);
        me->RemoveAurasDueToSpell(SPELL_MIGHTY_MOJO);

        events.ScheduleEvent(EVENT_VOODOO_DOLLS, 2500ms);
        events.ScheduleEvent(EVENT_SHADOWY_ATTACK, 8s);
        events.ScheduleEvent(EVENT_SHADOWY_MINION_1, 3s, 8s);
        if (Is25ManRaid())
            events.ScheduleEvent(EVENT_SHADOWY_MINION_2, 3s, 8s);

        events.ScheduleEvent(EVENT_SPIRIT_TOTEM, 36s);
        events.ScheduleEvent(EVENT_BANISHMENT, 90s);

        _roomEvents.ScheduleEvent(EVENT_CHECK_ROOM, 3s);
        _roomEvents.ScheduleEvent(EVENT_SPIRIT_WORLD, 1s);
        _roomEvents.ScheduleEvent(EVENT_FINAL_DESTINATION, 361s);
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
        ClearPlayers();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        me->SummonCreature(NPC_GARAJAL_GHOST, *me, TEMPSUMMON_TIMED_DESPAWN, 20 * IN_MILLISECONDS);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType type, SpellSchoolMask school) override
    {
        BossAI::DamageTaken(attacker, damage, type, school);

        if (!_frenzied && me->IsEngaged() && damage < me->GetHealth() && me->HealthBelowPctDamaged(20, damage))
        {
            _frenzied = true;
            DoCastSelf(SPELL_FRENZY, true);
            DCPandaria::SayIfText(me, TALK_FRENZY_EMOTE);
            events.CancelEvent(EVENT_SPIRIT_TOTEM);
            events.CancelEvent(EVENT_BANISHMENT);
            events.CancelEvent(EVENT_SHADOWY_MINION_1);
            events.CancelEvent(EVENT_SHADOWY_MINION_2);
        }
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_SEVERER_DIED && !summons.IsAnyCreatureWithEntryAlive(NPC_SEVERER_OF_SOULS))
            BringBackBanished();
    }

    void MovementInform(uint32 type, uint32 pointId) override
    {
        if (type == EFFECT_MOTION_TYPE && pointId == POINT_HOME)
            _landed = true;
    }

    void UpdateAI(uint32 diff) override
    {
        if (!_down)
        {
            UpdateArrival(diff);
            return;
        }

        if (!UpdateVictim())
            return;

        _roomEvents.Update(diff);
        while (uint32 eventId = _roomEvents.ExecuteEvent())
        {
            ExecuteRoomEvent(eventId);
            if (!me->IsEngaged())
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

        DoMeleeAttackIfReady();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_SHADOWY_ATTACK:
                if (_attacks.empty())
                {
                    _attacks = { SPELL_RIGHT_CROSS, SPELL_LEFT_HOOK, SPELL_HAMMER_FIST, SPELL_SWEEPING_KICK };
                    Acore::Containers::RandomShuffle(_attacks);
                }

                if (me->IsWithinMeleeRange(me->GetVictim()))
                {
                    DoCastVictim(_attacks.back(), true);
                    _attacks.pop_back();
                }

                events.Repeat(8s);
                break;
            case EVENT_SPIRIT_TOTEM:
                DCPandaria::SayIfText(me, TALK_TOTEM_EMOTE);
                me->SummonCreature(NPC_SPIRIT_TOTEM, RandomPlace(), TEMPSUMMON_CORPSE_DESPAWN);
                events.Repeat(36s);
                break;
            case EVENT_SHADOWY_MINION_1:
            case EVENT_SHADOWY_MINION_2:
                if (summons.GetEntryCount(NPC_SHADOWY_MINION_REAL) < (Is25ManRaid() ? 15u : 8u))
                    me->SummonCreature(NPC_SHADOWY_MINION_REAL, RandomPlace());

                events.Repeat(9s, 12s);
                break;
            case EVENT_VOODOO_DOLLS:
                ChooseDolls();
                break;
            case EVENT_BANISHMENT:
                Banish();
                break;
            default:
                break;
        }
    }

private:
    // He waits at the way out until the Zandalari in his room are dead, then he leaps into its middle.
    void UpdateArrival(uint32 diff)
    {
        if (_landed)
        {
            Arrive();
            return;
        }

        if (_arrivalTimer > diff)
        {
            _arrivalTimer -= diff;
            return;
        }

        _arrivalTimer = 2 * IN_MILLISECONDS;
        if (_leaping)
        {
            // The leap has not reported its end.
            _landed = true;
            return;
        }

        if (instance && !instance->IsBossDone(DATA_FENG))
            return;

        std::list<Creature*> guards;
        me->GetCreatureListWithEntryInGrid(guards, { NPC_ZANDALARI_FIRE_DANCER, NPC_ZANDALARI_INFILTRATOR },
            150.0f);
        if (std::any_of(guards.begin(), guards.end(), [](Creature const* guard)
            {
                return guard->IsAlive() && guard->IsWithinDist2d(&GarajalCenter, GarajalRoomRadius);
            }))
            return;

        // A raid of bots leaves his room before he comes, a minute and a half at most.
        if (_botSeconds < 90 && !DCPandariaMSV::HasHuman(me->GetMap(), GarajalCenter, 150.0f)
            && !DCPandariaMSV::GetFighters(me->GetMap(), GarajalCenter, GarajalRoomRadius).empty())
        {
            _botSeconds += 2;
            return;
        }

        _leaping = true;
        _arrivalTimer = 12 * IN_MILLISECONDS;
        me->GetMotionMaster()->MoveJump(GarajalHome, 18.0f, 20.0f, POINT_HOME);
    }

    void Arrive()
    {
        _down = true;
        if (me->GetExactDist2d(&GarajalHome) > 3.0f)
            me->NearTeleportTo(GarajalHome.GetPositionX(), GarajalHome.GetPositionY(), GarajalHome.GetPositionZ(),
                GarajalHome.GetOrientation());

        me->SetFacingTo(GarajalHome.GetOrientation());
        me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        me->SetReactState(REACT_AGGRESSIVE);

        std::list<Creature*> scenery;
        me->GetCreatureListWithEntryInGrid(scenery, { NPC_ZANDALARI_WAR_WYVERN, NPC_TROLL_EXPLOSIVES }, 150.0f);
        // The riders in the air drop bombs until somebody shoots at them, and no bot does.
        if (!DCPandariaMSV::HasHuman(me->GetMap(), GarajalCenter, 150.0f))
        {
            std::list<Creature*> riders;
            me->GetCreatureListWithEntryInGrid(riders, NPC_ZANDALARI_PTERROR_WING, 150.0f);
            riders.remove_if([](Creature const* rider) { return rider->IsInCombat(); });
            scenery.splice(scenery.end(), riders);
        }

        for (Creature* creature : scenery)
            if (creature->IsAlive())
                creature->DespawnOrUnsummon();
    }

    void ExecuteRoomEvent(uint32 eventId)
    {
        switch (eventId)
        {
            case EVENT_CHECK_ROOM:
                if (!me->IsWithinDist2d(&GarajalCenter, GarajalRoomRadius)
                    || DCPandariaMSV::IsWipe(me->GetMap(), GarajalCenter, GarajalRoomRadius + 15.0f))
                {
                    EnterEvadeMode(EVADE_REASON_BOUNDARY);
                    return;
                }

                _roomEvents.Repeat(2s);
                break;
            case EVENT_SPIRIT_WORLD:
                UpdateSpiritWorld();
                UpdateBanished();
                _roomEvents.Repeat(1s);
                break;
            case EVENT_FINAL_DESTINATION:
                DCPandaria::SayIfText(me, TALK_FRENZY);
                me->InterruptNonMeleeSpells(false);
                DoCastSelf(SPELL_FINAL_DESTINATION);
                _roomEvents.ScheduleEvent(EVENT_FINAL_DESTINATION_KILL, 1s);
                break;
            case EVENT_FINAL_DESTINATION_KILL:
                for (Player* player : DCPandariaMSV::GetFighters(me->GetMap(), GarajalCenter))
                    me->CastSpell(player, SPELL_FINAL_DESTINATION_KILL, true);

                _roomEvents.Repeat(1s);
                break;
            default:
                break;
        }
    }

    void ClearPlayers()
    {
        ClearDolls();
        for (uint32 spellId : { SPELL_CROSSED_OVER, SPELL_FRAGILE_THREAD, SPELL_BANISHMENT, SPELL_SOUL_SEVER_SUICIDE,
            SPELL_SOUL_SEVER_DAMAGE, SPELL_FRAIL_SOUL })
            DCPandariaMSV::RemoveAuraFromPlayers(me, spellId);
    }

    // Voodoo Dolls

    void ClearDolls()
    {
        me->GetThreatMgr().ClearFixate();
        DCPandariaMSV::RemoveAuraFromPlayers(me, SPELL_VOODOO_DOLL);
        DCPandariaMSV::RemoveAuraFromPlayers(me, SPELL_VOODOO_DOLL_SHARE);
    }

    void ChooseDolls()
    {
        ClearDolls();
        Player* tank = me->GetVictim() ? me->GetVictim()->ToPlayer() : nullptr;
        if (!tank || IsAwayFromTheLiving(tank))
        {
            events.ScheduleEvent(EVENT_VOODOO_DOLLS, 2s);
            return;
        }

        std::vector<Player*> dolls;
        for (Player* player : DCPandariaMSV::GetFighters(me->GetMap(), GarajalCenter, GarajalRoomRadius))
            if (player != tank && !player->HasTankSpec() && !IsAwayFromTheLiving(player))
                dolls.push_back(player);

        std::size_t const count = Is25ManRaid() ? 3 : 2;
        if (dolls.size() > count)
            Acore::Containers::RandomResize(dolls, count);

        dolls.push_back(tank);
        DCPandaria::SayIfText(me, TALK_DOLLS_EMOTE);
        uint32 const share = DCPandariaMSV::SpellFor(me, SPELL_VOODOO_DOLL_SHARE);
        for (Player* doll : dolls)
        {
            me->AddAura(DCPandariaMSV::SpellFor(me, SPELL_VOODOO_DOLL), doll);
            DCPandaria::SayIfText(me, TALK_DOLL_WHISPER, doll);
            for (Player* other : dolls)
                if (other != doll)
                    other->AddAura(share, doll);
        }

        me->GetThreatMgr().FixateTarget(tank);
    }

    // Banishment

    void Banish()
    {
        Player* tank = me->GetVictim() ? me->GetVictim()->ToPlayer() : nullptr;
        if (!tank || IsAwayFromTheLiving(tank))
        {
            events.Repeat(3s);
            return;
        }

        events.Repeat(90s);
        events.RescheduleEvent(EVENT_VOODOO_DOLLS, 5s);
        ClearDolls();

        _banished = tank->GetGUID();
        _banishedSeconds = 0;
        for (uint32 spellId : { SPELL_BANISHMENT, SPELL_SOUL_SEVER_SUICIDE, SPELL_SOUL_SEVER_DAMAGE })
            me->AddAura(DCPandariaMSV::SpellFor(me, spellId), tank);

        for (std::size_t i = 0; i < (IsHeroic() ? SevererPositions.size() : 1); ++i)
            if (Creature* severer = me->SummonCreature(NPC_SEVERER_OF_SOULS, SevererPositions[i],
                TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5 * IN_MILLISECONDS))
            {
                // In heroic mode two of the three are for the players in the spirit world as well.
                severer->SetPhaseMask(i ? PHASE_SPIRITS | PHASE_BANISHED : PHASE_BANISHED, true);
                severer->AI()->AttackStart(tank);
                severer->AddThreat(tank, 10000.0f);
            }

        // The others have to take the boss over.
        me->GetThreatMgr().ResetThreat(tank);
    }

    void UpdateBanished()
    {
        if (!_banished)
            return;

        ++_banishedSeconds;
        Player* player = ObjectAccessor::GetPlayer(*me, _banished);
        if (!player || !player->IsAlive() || !DCPandariaMSV::HasAuraFor(player, SPELL_BANISHMENT)
            || (_banishedSeconds >= 20 && DCPandariaMSV::IsBot(player)))
            BringBackBanished();
    }

    void BringBackBanished()
    {
        if (!_banished)
            return;

        if (Player* player = ObjectAccessor::GetPlayer(*me, _banished))
            for (uint32 spellId : { SPELL_BANISHMENT, SPELL_SOUL_SEVER_SUICIDE, SPELL_SOUL_SEVER_DAMAGE })
                DCPandariaMSV::RemoveAuraFor(player, spellId);

        _banished.Clear();
        summons.DespawnEntry(NPC_SEVERER_OF_SOULS);
    }

    // The spirit world

    void UpdateSpiritWorld()
    {
        std::vector<Player*> returning;
        for (Player* player : DCPandariaMSV::GetFighters(me->GetMap(), GarajalCenter))
        {
            Aura* crossed = DCPandariaMSV::GetAuraFor(player, SPELL_CROSSED_OVER);
            if (!crossed)
                continue;

            uint8& full = _fullHealth[player->GetGUID()];
            full = player->HealthAbovePct(99) ? full + 1 : 0;
            bool const lastSeconds = crossed->GetMaxDuration() - crossed->GetDuration() >= 28 * IN_MILLISECONDS;
            if (full >= 3 || (lastSeconds && (!IsHeroic() || DCPandariaMSV::IsBot(player))))
                returning.push_back(player);
        }

        for (Player* player : returning)
        {
            _fullHealth.erase(player->GetGUID());
            DCPandariaMSV::RemoveAuraFor(player, SPELL_CROSSED_OVER);
            DCPandariaMSV::RemoveAuraFor(player, SPELL_FRAGILE_THREAD);
            if (IsHeroic())
                me->AddAura(DCPandariaMSV::SpellFor(me, SPELL_FRAIL_SOUL), player);
        }
    }

    EventMap _roomEvents;
    std::vector<uint32> _attacks;
    std::unordered_map<ObjectGuid, uint8> _fullHealth;
    ObjectGuid _banished;
    uint32 _banishedSeconds = 0;
    uint32 _arrivalTimer = 2 * IN_MILLISECONDS;
    uint32 _botSeconds = 0;
    bool _frenzied = false;
    bool _down = false;
    bool _leaping = false;
    bool _landed = false;
};

// 61140 - Gara'jal the Spiritbinder, his ghost
struct npc_garajal_ghost : public ScriptedAI
{
    npc_garajal_ghost(Creature* creature) : ScriptedAI(creature)
    {
        DCPandariaMSV::MakeProp(me);
    }

    void Reset() override
    {
        DoCastSelf(SPELL_GHOST_VISUAL, true);
        DoCastSelf(SPELL_SPIRIT_HOVER, true);
        DCPandaria::SayIfText(me, TALK_GHOST_DEATH, nullptr, 4s);
        me->DespawnOrUnsummon(13s);
    }

    void UpdateAI(uint32 /*diff*/) override { }
};

// 60240 - Spirit Totem
struct npc_spirit_totem : public ScriptedAI
{
    npc_spirit_totem(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatMovement(false);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!GetGarajalInFight(me))
        {
            me->DespawnOrUnsummon(1ms);
            return;
        }

        if (_timer > diff)
            _timer -= diff;
        else if (me->IsAlive())
            Unit::Kill(me, me);
    }

    void JustDied(Unit* /*killer*/) override
    {
        Creature* garajal = GetGarajalInFight(me);
        if (!garajal || garajal->HasAura(SPELL_FRENZY))
            return;

        std::vector<Player*> players = DCPandariaMSV::GetFighters(me->GetMap(), *me, 6.0f);
        if (!DCPandariaMSV::HasHuman(me->GetMap(), GarajalCenter, GarajalRoomRadius + 15.0f))
        {
            // Bots do not gather around a totem. A healer goes first, so that the others get well again over there.
            players = DCPandariaMSV::GetFighters(me->GetMap(), GarajalCenter, GarajalRoomRadius);
            std::erase_if(players, [](Player* player)
            {
                return player->HasTankSpec() || DCPandariaMSV::HasAuraFor(player, SPELL_FRAIL_SOUL);
            });
            Acore::Containers::RandomShuffle(players);
            auto const healer = std::find_if(players.begin(), players.end(), [](Player* player)
            {
                return player->HasHealSpec();
            });
            if (healer != players.end())
                std::iter_swap(players.begin(), healer);
        }
        else
            Acore::Containers::RandomShuffle(players);

        std::size_t places = me->GetMap()->Is25ManRaid() ? 5 : 3;
        for (Player* player : players)
        {
            if (DCPandariaMSV::HasAuraFor(player, SPELL_FRAIL_SOUL))
            {
                Unit::Kill(garajal, player);
                continue;
            }

            if (!places || DCPandariaMSV::HasAuraFor(player, SPELL_VOODOO_DOLL) || IsAwayFromTheLiving(player))
                continue;

            --places;
            if (player->HealthAbovePct(10))
                player->SetHealth(player->CountPctFromMaxHealth(10));

            garajal->AddAura(DCPandariaMSV::SpellFor(garajal, SPELL_CROSSED_OVER), player);
            garajal->AddAura(DCPandariaMSV::SpellFor(garajal, SPELL_FRAGILE_THREAD), player);
        }
    }

private:
    uint32 _timer = 25 * IN_MILLISECONDS;
};

// 60940 - Shadowy Minion, the unseen half among the living, 60184 - Shadowy Minion, the half in the spirit world
struct npc_shadowy_minion : public ScriptedAI
{
    npc_shadowy_minion(Creature* creature) : ScriptedAI(creature)
    {
        me->SetCombatMovement(false);
        if (IsLivingHalf())
        {
            DCPandariaMSV::MakeProp(me);
            me->SetDisplayId(DISPLAY_INVISIBLE);
            // Its own faction is friendly to everybody: no missile of it would hit.
            me->SetFaction(FACTION_MONSTER);
        }
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        if (IsLivingHalf())
            if (Creature* spirit = me->SummonCreature(NPC_SHADOWY_MINION_SPIRIT, *me, TEMPSUMMON_CORPSE_DESPAWN))
                spirit->SetPhaseMask(PHASE_SPIRITS, true);
    }

    void SummonedCreatureDespawn(Creature* /*summon*/) override
    {
        me->DespawnOrUnsummon(1ms);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!GetGarajalInFight(me))
        {
            me->DespawnOrUnsummon(1ms);
            return;
        }

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (_timer > diff)
        {
            _timer -= diff;
            return;
        }

        uint32 const phase = IsLivingHalf() ? PHASE_LIVING : PHASE_SPIRITS;
        std::vector<Player*> players = DCPandariaMSV::GetFighters(me->GetMap(), GarajalCenter, GarajalRoomRadius);
        std::erase_if(players, [phase](Player const* player)
        {
            return !(player->GetPhaseMask() & phase);
        });

        _timer = IsLivingHalf() ? urand(5, 8) * IN_MILLISECONDS : urand(2, 3) * IN_MILLISECONDS;
        if (!players.empty())
            DoCast(Acore::Containers::SelectRandomContainerElement(players),
                IsLivingHalf() ? SPELL_SPIRITUAL_GRASP : SPELL_SHADOW_BOLT);
    }

private:
    bool IsLivingHalf() const
    {
        return me->GetEntry() == NPC_SHADOWY_MINION_REAL;
    }

    uint32 _timer = urand(2, 5) * IN_MILLISECONDS;
};

// 62003 - Severer of Souls
struct npc_soul_cutter : public ScriptedAI
{
    npc_soul_cutter(Creature* creature) : ScriptedAI(creature)
    {
        // The banished tank has to kill it to come back.
        me->RemoveUnitFlag(UNIT_FLAG_IMMUNE_TO_PC);
    }

    void JustDied(Unit* /*killer*/) override
    {
        DCPandariaMSV::SendAction(GetGarajalInFight(me), ACTION_SEVERER_DIED);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!GetGarajalInFight(me))
        {
            me->DespawnOrUnsummon(1ms);
            return;
        }

        if (!UpdateVictim())
            return;

        if (me->GetMap()->IsHeroic())
        {
            if (_explosionTimer > diff)
                _explosionTimer -= diff;
            else
            {
                _explosionTimer = 30 * IN_MILLISECONDS;
                DoCastVictim(SPELL_SOUL_EXPLOSION, true);
            }
        }

        DoMeleeAttackIfReady();
    }

private:
    uint32 _explosionTimer = 28 * IN_MILLISECONDS;
};

// 60512 - Spirit Totem, 60513 - Spirit Totem (the skull above it): scenery around his room
struct npc_spirit_totem_intro : public ScriptedAI
{
    npc_spirit_totem_intro(Creature* creature) : ScriptedAI(creature)
    {
        DCPandariaMSV::MakeProp(me);
        me->SetDisableGravity(true);
        if (me->GetEntry() == NPC_TOTEM_SKULL_INTRO)
            me->SetDisplayId(DISPLAY_INVISIBLE);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!_timer || me->GetEntry() == NPC_TOTEM_SKULL_INTRO)
            return;

        if (_timer > diff)
        {
            _timer -= diff;
            return;
        }

        _timer = 0;
        if (Creature* skull = me->FindNearestCreature(NPC_TOTEM_SKULL_INTRO, 20.0f))
            me->CastSpell(skull, SPELL_TOTEM_BEAM, true);
    }

private:
    uint32 _timer = 5 * IN_MILLISECONDS;
};

// 115982 - Spiritual Grasp: also everybody within three yards of the one it was meant for
class spell_spiritual_grasp : public SpellScript
{
    PrepareSpellScript(spell_spiritual_grasp);

    void HitTheOthers()
    {
        Unit* caster = GetCaster();
        Unit* target = GetHitUnit();
        if (!caster || !target)
            return;

        for (Player* player : DCPandariaMSV::GetFighters(target->GetMap(), *target, 3.0f))
            if (player != target && player->InSamePhase(target))
                DCPandariaMSV::StrikeWith(caster, player, SPELL_SPIRITUAL_GRASP_DAMAGE);
    }

    void Register() override
    {
        AfterHit += SpellHitFn(spell_spiritual_grasp::HitTheOthers);
    }
};

void AddSC_boss_garajal_dc()
{
    RegisterMSVCreatureAI(boss_garajal);
    RegisterMSVCreatureAI(npc_garajal_ghost);
    RegisterMSVCreatureAI(npc_spirit_totem);
    RegisterMSVCreatureAI(npc_shadowy_minion);
    RegisterMSVCreatureAI(npc_soul_cutter);
    RegisterMSVCreatureAI(npc_spirit_totem_intro);
    RegisterSpellScript(spell_spiritual_grasp);
}
