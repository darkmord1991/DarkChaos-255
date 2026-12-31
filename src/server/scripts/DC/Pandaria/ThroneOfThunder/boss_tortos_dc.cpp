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
 * Throne of Thunder (map 1098): Tortos, Lei Shen at the bridge above him and the waterspouts below it.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8 (src/server/scripts/Pandaria/ThroneOfThunder/boss_tortos.cpp and
 * throne_of_thunder.cpp at 02665d9f). LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   boss_tortos                        creature 67977
 *   npc_tortos_whirl_turtle            creature 67966
 *   npc_tortos_cave_bat                creature 68497
 *   npc_tortos_rockfall                creature 68219
 *   npc_tortos_humming_crystal         creature 69639 (heroic)
 *   npc_tortos_lei_shen                creature 70437
 *   npc_tortos_waterspout              creature 70147
 *   spell_tortos_quake_stomp           spell 134920
 *   spell_tortos_rockfall              spell 134539
 *   spell_tortos_shell_concussion      spell 136431
 *   spell_tortos_knock_away            spell 140688
 *   spell_tortos_waterspout            spell 140809
 *
 * The fight: Tortos stands still and fills up with fury. Full he breathes, and that kills the raid within seconds. He
 * calls turtles who spin through the cave; one that is nearly dead withdraws into its shell, and whoever kicks the
 * shell sends it off straight ahead. If it hits Tortos, he loses his breath and his fury. Meanwhile bats come down
 * from the ceiling, who drink the blood of wounded players, and rocks fall. On heroic the crystals in the cave give a
 * shell that grows by the healing it swallows.
 *
 * DC deltas vs LoA:
 *   * Bots do not press the button for the kick. With bots in the raid a shell flies at Tortos by itself once he
 *     breathes: soon after he begins if there are only bots, after three and a half seconds if a player could do it.
 *     Turtles get dizzy by themselves after a while then, so that there is a shell at hand.
 *   * At most nine turtles and 24 bats at a time.
 *   * Rocks, spinning turtles: bots lose at most a part of their health to them. No knock back for bots.
 *   * The bats' bite, the crystals and the number of Quake Stomp's damage are done by script, not by the procs.
 *   * Heroic: bots do not touch the crystals; they get a small shell before each Quake Stomp instead.
 *   * The bridge: no film. Everybody on it is set down in the cave when it breaks.
 *   * The waterspout under the bridge brings players back up who stand in it out of combat, no bots. The others spray
 *     nobody away.
 */

#include "Creature.h"
#include "EventMap.h"
#include "GameObject.h"
#include "InstanceScript.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerMovementMgr.h"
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
enum TortosSpells
{
    SPELL_CALL_OF_TORTOS            = 136294,
    SPELL_FURIOUS_STONE_BREATH      = 133939,
    SPELL_GROWING_FURY              = 136010,
    SPELL_SNAPPING_BITE             = 135251,
    SPELL_QUAKE_STOMP               = 134920,

    // Turtles
    SPELL_SPINNING_SHELL            = 133974,
    SPELL_SPINNING_SHELL_SPEED      = 140443,
    SPELL_SPINNING_SHELL_DAMAGE     = 134011,
    SPELL_SHELL_BLOCK               = 133971,
    SPELL_KICK_SHELL                = 134031,       // the button; Tortos' aura 134030 gives it
    SPELL_SHELL_CONCUSSION          = 134092,
    SPELL_SHELL_CONCUSSION_DEBUFF   = 136431,

    // Bats
    SPELL_DRAIN_THE_WEAK            = 135103,       // effect 0 = the health below which they drink
    SPELL_DRAIN_THE_WEAK_BITE       = 135101,
    SPELL_DRAIN_THE_WEAK_HEAL       = 135102,

    // Rocks
    SPELL_ROCKFALL                  = 134475,
    SPELL_ROCKFALL_SPLASH           = 134476,

    // Crystals, heroic
    SPELL_CRYSTAL_SHELL             = 137633,       // the absorb
    SPELL_CRYSTAL_SHELL_HUNGER      = 137648,       // swallows healing
    SPELL_CRYSTAL_SHELL_FULL        = 140701,

    // Outside the fight
    SPELL_CALL_LIGHTNING            = 139853,
    SPELL_WATERSPOUT_LIFT           = 139149        // the one spout that carries players up has it
};

enum LeiShenTexts
{
    TALK_WORTHY                     = 0,
    TALK_BRIDGE                     = 1
};

enum TortosActions
{
    ACTION_SHELL_HITS               = 50,           // to Tortos
    ACTION_KICKED_AT_TORTOS                         // to a turtle: nobody has kicked it
};

enum TortosMisc
{
    FULL_FURY                       = 100,
    TURTLES_PER_CALL                = 3,
    MAX_TURTLES                     = 9,
    BATS_PER_CALL                   = 8,
    MAX_BATS                        = 24,
    ROCKS_PER_STOMP                 = 16,
    SHELL_PCT                       = 15,           // of the health of the player who strikes the crystal
    SHELL_FULL_PCT                  = 75,
    BOT_SHELL_PCT                   = 30
};

Position const CaveCenter           = { 6040.13f, 4971.08f, -61.19f, 0.0f };
float const CaveRadius              = 85.0f;

std::array<Position, TURTLES_PER_CALL> const TurtlePlaces =
{{
    { 6055.85f, 4861.87f, -60.40f, 1.57f },
    { 6071.43f, 4866.66f, -60.40f, 1.57f },
    { 6047.93f, 4859.66f, -60.40f, 1.57f }
}};

std::array<Position, 4> const BatPlaces =
{{
    { 6043.39f, 5039.37f, -16.43f, 4.71f },
    { 6040.19f, 4922.61f, -15.34f, 1.57f },
    { 6092.45f, 4958.73f, -14.09f, 3.14f },
    { 5996.11f, 4978.12f, -11.01f, 0.00f }
}};

// The bridge: from the council's door to the end where Lei Shen stands
float const BridgeMinX              = 6028.0f;
float const BridgeMaxX              = 6064.0f;
float const BridgeMinY              = 5035.0f;
float const BridgeMaxY              = 5228.0f;
float const BridgeMinZ              = 135.0f;
Position const UnderTheBridge       = { 6042.37f, 5084.21f, -43.38f, 4.685f };
Position const BeforeTheBridge      = { 6046.00f, 5190.62f, 148.00f, 1.567f };

Creature* GetTortos(WorldObject const* object)
{
    InstanceScript* instance = object->GetInstanceScript();
    return instance ? instance->GetCreature(DATA_TORTOS) : nullptr;
}

bool HasBot(WorldObject const* object)
{
    return PickFighter(object->GetMap(), CaveCenter, CaveRadius, [](Player* player) { return IsBot(player); })
        != nullptr;
}
}

struct boss_tortos : public BossAI
{
    boss_tortos(Creature* creature) : BossAI(creature, DATA_TORTOS)
    {
        me->SetCombatMovement(false);
    }

    enum Events
    {
        EVENT_CALL_OF_TORTOS = 1,
        EVENT_SNAPPING_BITE,
        EVENT_QUAKE_STOMP,
        EVENT_GROWING_FURY,

        // They go on during a cast
        EVENT_CHECK_ROOM,
        EVENT_BERSERK,
        EVENT_FURY,
        EVENT_BATS,
        EVENT_ROCKFALL,
        EVENT_STOMP_ROCK,
        EVENT_KICK_FALLBACK,
        EVENT_CRYSTAL_SHELLS
    };

    void Reset() override
    {
        _Reset();
        _roomEvents.Reset();
        _breathes = false;
        _rocks = 0;
        me->SetRegeneratingPower(false);
        me->setPowerType(POWER_ENERGY);
        me->SetMaxPower(POWER_ENERGY, FULL_FURY);
        me->SetPower(POWER_ENERGY, 0);
        ClearPlayers();
        TellCrystals(ACTION_ENCOUNTER_RESET);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    }

    void JustEngagedWith(Unit* who) override
    {
        _JustEngagedWith(who);
        if (!me->IsEngaged())
            return;

        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        events.ScheduleEvent(EVENT_CALL_OF_TORTOS, 21s);
        events.ScheduleEvent(EVENT_SNAPPING_BITE, IsHeroic() ? 8s : 12s);
        events.ScheduleEvent(EVENT_QUAKE_STOMP, 27s);
        events.ScheduleEvent(EVENT_GROWING_FURY, 8s);
        _roomEvents.ScheduleEvent(EVENT_CHECK_ROOM, 2s);
        _roomEvents.ScheduleEvent(EVENT_BERSERK, IsHeroic() ? 10min : 13min);
        _roomEvents.ScheduleEvent(EVENT_FURY, 900ms);
        _roomEvents.ScheduleEvent(EVENT_BATS, 57s);
        _roomEvents.ScheduleEvent(EVENT_ROCKFALL, 10s);
        if (IsHeroic())
        {
            _roomEvents.ScheduleEvent(EVENT_CRYSTAL_SHELLS, 1s);
            TellCrystals(ACTION_ENCOUNTER_START);
        }
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        _roomEvents.Reset();
        ClearPlayers();
        TellCrystals(ACTION_ENCOUNTER_WON);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_SHELL_HITS || !_breathes)
            return;

        // His immunity to interrupts must not save him from the shell.
        me->InterruptNonMeleeSpells(true);
        EndBreath();
    }

    void UpdateAI(uint32 diff) override
    {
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

        if (_breathes)
            EndBreath();
        else if (me->GetPower(POWER_ENERGY) >= FULL_FURY)
        {
            StartBreath();
            return;
        }

        while (uint32 eventId = events.ExecuteEvent())
        {
            ExecuteEvent(eventId);
            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        Strike();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_CALL_OF_TORTOS:
                DoCastSelf(SPELL_CALL_OF_TORTOS);
                CallTurtles();
                events.Repeat(60500ms);
                break;
            case EVENT_SNAPPING_BITE:
                if (Unit* target = FindInReach())
                    DoCast(target, SPELL_SNAPPING_BITE);

                events.Repeat(IsHeroic() ? 8s : 12s);
                break;
            case EVENT_QUAKE_STOMP:
                if (IsHeroic())
                    GiveBotsAShell();

                if (DoCastSelf(SPELL_QUAKE_STOMP) == SPELL_CAST_OK)
                {
                    _rocks = ROCKS_PER_STOMP;
                    _roomEvents.RescheduleEvent(EVENT_STOMP_ROCK, 2800ms);
                }

                events.Repeat(47s);
                break;
            case EVENT_GROWING_FURY:
                if (!FindInReach())
                    DoCastSelf(SPELL_GROWING_FURY);

                events.Repeat(4s);
                break;
            default:
                break;
        }
    }

private:
    void ExecuteRoomEvent(uint32 eventId)
    {
        switch (eventId)
        {
            case EVENT_CHECK_ROOM:
                if (IsWipe(me->GetMap(), CaveCenter, CaveRadius))
                {
                    EnterEvadeMode(EVADE_REASON_NO_HOSTILES);
                    return;
                }

                _roomEvents.Repeat(2s);
                break;
            case EVENT_BERSERK:
                DoCastSelf(SPELL_BERSERK, true);
                break;
            case EVENT_FURY:
                if (!_breathes)
                    me->SetPower(POWER_ENERGY, std::min<uint32>(me->GetPower(POWER_ENERGY) + 2, FULL_FURY));

                _roomEvents.Repeat(900ms);
                break;
            case EVENT_BATS:
                CallBats();
                _roomEvents.Repeat(50s);
                break;
            case EVENT_ROCKFALL:
                DropRock();
                _roomEvents.Repeat(10s);
                break;
            case EVENT_STOMP_ROCK:
                DropRock();
                if (--_rocks > 0)
                    _roomEvents.Repeat(500ms);
                break;
            case EVENT_KICK_FALLBACK:
                KickShell();
                _roomEvents.Repeat(1500ms);
                break;
            case EVENT_CRYSTAL_SHELLS:
                GrowShells();
                _roomEvents.Repeat(1s);
                break;
            default:
                break;
        }
    }

    // His own strikes

    // The one he fights, or whoever else stands close enough to be hit.
    Unit* FindInReach() const
    {
        if (Unit* victim = me->GetVictim())
            if (me->IsWithinMeleeRange(victim))
                return victim;

        return PickFighter(me->GetMap(), CaveCenter, CaveRadius, [this](Player* player)
        {
            return me->IsWithinMeleeRange(player) && me->IsValidAttackTarget(player);
        });
    }

    void Strike()
    {
        if (!me->isAttackReady())
            return;

        if (Unit* target = FindInReach())
            me->AttackerStateUpdate(target);

        me->resetAttackTimer();
    }

    void StartBreath()
    {
        if (DoCastSelf(SPELL_FURIOUS_STONE_BREATH) != SPELL_CAST_OK)
            return;

        _breathes = true;
        if (HasBot(me))
            _roomEvents.RescheduleEvent(EVENT_KICK_FALLBACK,
                HasHuman(me->GetMap(), CaveCenter, CaveRadius) ? 3500ms : 1500ms);
    }

    // Over, or taken from him by a shell.
    void EndBreath()
    {
        _breathes = false;
        _roomEvents.CancelEvent(EVENT_KICK_FALLBACK);
        me->SetPower(POWER_ENERGY, 0);
    }

    // The turtles

    std::list<Creature*> GetSummons(uint32 entry) const
    {
        std::list<Creature*> found;
        for (ObjectGuid const& guid : summons)
            if (Creature* summon = ObjectAccessor::GetCreature(*me, guid))
                if (summon->GetEntry() == entry && summon->IsAlive())
                    found.push_back(summon);

        return found;
    }

    void CallTurtles()
    {
        std::size_t turtles = GetSummons(NPC_WHIRL_TURTLE).size();
        for (Position const& place : TurtlePlaces)
            if (turtles++ < MAX_TURTLES)
                me->SummonCreature(NPC_WHIRL_TURTLE, place, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10000);
    }

    // The shell that lies next to him, or if there is none, the next turtle.
    void KickShell()
    {
        Creature* chosen = nullptr;
        for (Creature* turtle : GetSummons(NPC_WHIRL_TURTLE))
        {
            if (turtle->HasAura(SPELL_SHELL_CONCUSSION))
                continue;

            if (!chosen || (turtle->HasAura(SPELL_SHELL_BLOCK) && !chosen->HasAura(SPELL_SHELL_BLOCK))
                || (turtle->HasAura(SPELL_SHELL_BLOCK) == chosen->HasAura(SPELL_SHELL_BLOCK)
                    && turtle->GetExactDist2dSq(me) < chosen->GetExactDist2dSq(me)))
                chosen = turtle;
        }

        // One that still spins is left to the players if there are any.
        if (chosen && (chosen->HasAura(SPELL_SHELL_BLOCK) || !HasHuman(me->GetMap(), CaveCenter, CaveRadius)))
            SendAction(chosen, ACTION_KICKED_AT_TORTOS);
    }

    // Bats and rocks

    void CallBats()
    {
        std::size_t bats = GetSummons(NPC_VAMPIRIC_CAVE_BAT).size();
        Position const& place = BatPlaces[urand(0, uint32(BatPlaces.size()) - 1)];
        for (uint8 i = 0; i < BATS_PER_CALL && bats++ < MAX_BATS; ++i)
            me->SummonCreature(NPC_VAMPIRIC_CAVE_BAT,
                PointFrom(place, frand(2.0f, 6.0f), float(M_PI) / 4.0f * i),
                TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10000);
    }

    void DropRock()
    {
        if (Player* target = PickFighter(me->GetMap(), CaveCenter, CaveRadius))
            me->SummonCreature(NPC_ROCKFALL, target->GetPosition(), TEMPSUMMON_TIMED_DESPAWN, 10000);
    }

    // The crystals

    void TellCrystals(int32 action)
    {
        if (!IsHeroic())
            return;

        std::list<Creature*> crystals;
        me->GetCreatureListWithEntryInGrid(crystals, NPC_HUMMING_CRYSTAL, 150.0f);
        for (Creature* crystal : crystals)
            SendAction(crystal, action);
    }

    // What the hunger has swallowed since the last time goes into the shell.
    void GrowShells()
    {
        for (Player* player : GetFighters(me->GetMap(), CaveCenter, CaveRadius))
        {
            AuraEffect* shell = GetFirstEffect(player, SPELL_CRYSTAL_SHELL);
            AuraEffect* hunger = GetFirstEffect(player, SPELL_CRYSTAL_SHELL_HUNGER);
            int32 const full = int32(player->CountPctFromMaxHealth(SHELL_FULL_PCT));
            if (shell && hunger && hunger->GetAmount() < full)
            {
                shell->SetAmount(std::min(full, shell->GetAmount() + full - hunger->GetAmount()));
                hunger->SetAmount(full);
                shell->GetBase()->RefreshDuration();
                hunger->GetBase()->RefreshDuration();
            }

            bool const isFull = shell && shell->GetAmount() >= full;
            if (hunger && (!shell || isFull))
                RemoveAuraFor(player, SPELL_CRYSTAL_SHELL_HUNGER);

            if (!isFull)
                RemoveAuraFor(player, SPELL_CRYSTAL_SHELL_FULL);
            else if (!HasAuraFor(player, SPELL_CRYSTAL_SHELL_FULL))
                me->AddAura(SPELL_CRYSTAL_SHELL_FULL, player);
        }
    }

    static AuraEffect* GetFirstEffect(Player* player, uint32 spellId)
    {
        Aura* aura = GetAuraFor(player, spellId);
        return aura ? aura->GetEffect(EFFECT_0) : nullptr;
    }

    void GiveBotsAShell()
    {
        for (Player* player : GetFighters(me->GetMap(), CaveCenter, CaveRadius))
            if (IsBot(player) && !HasAuraFor(player, SPELL_CRYSTAL_SHELL))
                me->CastCustomSpell(SPELL_CRYSTAL_SHELL, SPELLVALUE_BASE_POINT0,
                    int32(player->CountPctFromMaxHealth(BOT_SHELL_PCT)), player, true);
    }

    void ClearPlayers()
    {
        for (uint32 spellId : { SPELL_CRYSTAL_SHELL_FULL, SPELL_CRYSTAL_SHELL_HUNGER, SPELL_CRYSTAL_SHELL,
            SPELL_SPINNING_SHELL_DAMAGE })
            RemoveAuraFromPlayers(me, spellId);
    }

    EventMap _roomEvents;
    bool _breathes = false;
    int32 _rocks = 0;
};

// 67966
struct npc_tortos_whirl_turtle : public ScriptedAI
{
    npc_tortos_whirl_turtle(Creature* creature) : ScriptedAI(creature) { }

    enum Events
    {
        EVENT_MOVE_ON = 1,
        EVENT_SPIN,
        EVENT_DIZZY,
        EVENT_FLY
    };

    enum Points
    {
        POINT_CAVE = 1,
        POINT_NEXT,
        POINT_KICKED
    };

    enum States
    {
        STATE_SPINS,
        STATE_LIES,
        STATE_KICKED
    };

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatMovement(false);
        me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_KNOCK_BACK, true);
        me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_KNOCK_BACK_DEST, true);
        DoCastSelf(SPELL_SPINNING_SHELL, true);
        DoCastSelf(SPELL_SPINNING_SHELL_SPEED, true);
        me->GetMotionMaster()->MovePoint(POINT_CAVE,
            PointFrom(CaveCenter, frand(0.0f, 8.0f), frand(0.0f, 2.0f * float(M_PI))), FORCED_MOVEMENT_RUN, 30.0f);
        _events.ScheduleEvent(EVENT_SPIN, 500ms);
        _events.ScheduleEvent(EVENT_MOVE_ON, 8s);
        _events.ScheduleEvent(EVENT_DIZZY, 20s);
    }

    // It fights nobody, so it has nothing to come back from; Tortos clears it away.
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void MovementInform(uint32 type, uint32 pointId) override
    {
        if (_state == STATE_SPINS && type == POINT_MOTION_TYPE && (pointId == POINT_CAVE || pointId == POINT_NEXT))
            _events.RescheduleEvent(EVENT_MOVE_ON, 200ms);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/) override
    {
        if (_state != STATE_SPINS)
        {
            damage = 0;
            return;
        }

        if (!me->HealthBelowPctDamaged(5, damage))
            return;

        damage = std::min<uint32>(damage, me->GetHealth() - 1);
        Withdraw();
    }

    void SpellHit(Unit* caster, SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id == SPELL_KICK_SHELL && caster->IsPlayer())
            Fly(caster->GetOrientation(), 80.0f);
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_KICKED_AT_TORTOS)
            return;

        if (_state == STATE_SPINS)
            Withdraw();

        if (Creature* tortos = GetTortos(me))
            Fly(me->GetAngle(tortos), me->GetExactDist2d(tortos) + 5.0f);
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);
        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_MOVE_ON:
                    me->GetMotionMaster()->MovePoint(POINT_NEXT, CaveCenter.GetPositionX() + frand(-34.0f, 34.0f),
                        CaveCenter.GetPositionY() + frand(-27.0f, 27.0f), CaveCenter.GetPositionZ(),
                        FORCED_MOVEMENT_WALK, 4.5f);
                    // In case it gets stuck.
                    _events.RescheduleEvent(EVENT_MOVE_ON, 20s);
                    break;
                case EVENT_SPIN:
                    HitPlayers();
                    _events.Repeat(500ms);
                    break;
                case EVENT_DIZZY:
                    if (ShouldTire())
                        Withdraw();
                    else
                        _events.Repeat(5s);
                    break;
                case EVENT_FLY:
                    if (Creature* tortos = GetTortos(me))
                        if (me->IsWithinDist(tortos, 8.0f))
                        {
                            SendAction(tortos, ACTION_SHELL_HITS);
                            break;
                        }

                    _events.Repeat(200ms);
                    break;
                default:
                    break;
            }
        }
    }

private:
    // Bots seldom fight a turtle down on purpose.
    bool ShouldTire()
    {
        ++_checks;
        if (!HasHuman(me->GetMap(), CaveCenter, CaveRadius))
            return true;

        return _checks > 5 && HasBot(me);
    }

    void HitPlayers()
    {
        for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), 5.0f))
        {
            if (player->GetPositionZ() > me->GetPositionZ() + 1.5f || HasAuraFor(player, SPELL_SPINNING_SHELL_DAMAGE))
                continue;

            StrikeSparing(me, player, SPELL_SPINNING_SHELL_DAMAGE, 10);
            if (!player->IsAlive())
                continue;

            // For the time of the aura no other turtle hits him.
            HoldAura(me, player, SPELL_SPINNING_SHELL_DAMAGE, 3500ms);
            if (!IsBot(player))
                player->KnockbackFrom(me->GetPositionX(), me->GetPositionY(), 10.0f, 10.0f);
        }
    }

    void Withdraw()
    {
        _state = STATE_LIES;
        _events.Reset();
        me->RemoveAurasDueToSpell(SPELL_SPINNING_SHELL);
        me->RemoveAurasDueToSpell(SPELL_SPINNING_SHELL_SPEED);
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MoveIdle();
        me->StopMoving();
        DoCastSelf(SPELL_SHELL_BLOCK, true);
        // Nobody can hurt it any more. Out of the fight when this blow is over, or the bots would go on trying.
        me->m_Events.AddEventAtOffset([turtle = me]() { turtle->CombatStop(); }, 1ms);
    }

    void Fly(float angle, float dist)
    {
        if (_state != STATE_LIES)
            return;

        _state = STATE_KICKED;
        DoCastSelf(SPELL_SHELL_CONCUSSION, true);
        Position const goal = PointFrom(me->GetPosition(), dist, angle);
        me->GetMotionMaster()->MoveCharge(goal.GetPositionX(), goal.GetPositionY(), CaveCenter.GetPositionZ(), 30.0f,
            POINT_KICKED);
        _events.ScheduleEvent(EVENT_FLY, 100ms);
        me->DespawnOrUnsummon(6s);
    }

    EventMap _events;
    States _state = STATE_SPINS;
    uint8 _checks = 0;
};

// 68497
struct npc_tortos_cave_bat : public ScriptedAI
{
    npc_tortos_cave_bat(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->SetCanFly(true);
        me->SetDisableGravity(true);
        _drunk = 0;
        _prey.Clear();
    }

    void DamageDealt(Unit* victim, uint32& damage, DamageEffectType type, SpellSchoolMask /*school*/) override
    {
        if (type != DIRECT_DAMAGE || !victim->IsPlayer()
            || int32(victim->GetHealth()) >= ValueOf(me, SPELL_DRAIN_THE_WEAK))
            return;

        // The bite waits until this blow is over.
        _drunk = damage;
        _prey = victim->GetGUID();
    }

    void UpdateAI(uint32 diff) override
    {
        ScriptedAI::UpdateAI(diff);

        if (!_drunk)
            return;

        if (Player* prey = ObjectAccessor::GetPlayer(*me, _prey))
            if (prey->IsAlive())
                DoCast(prey, SPELL_DRAIN_THE_WEAK_BITE, true);

        me->CastCustomSpell(SPELL_DRAIN_THE_WEAK_HEAL, SPELLVALUE_BASE_POINT0,
            int32(std::min<uint32>(_drunk, me->GetMaxHealth() / 50) * 50), me, true);
        _drunk = 0;
        _prey.Clear();
    }

private:
    uint32 _drunk = 0;
    ObjectGuid _prey;
};

// 68219 - the spell shows the rock and drops it after five seconds (spell_tortos_rockfall)
struct npc_tortos_rockfall : public ScriptedAI
{
    npc_tortos_rockfall(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        MakeProp(me);
        DoCastSelf(SPELL_ROCKFALL, true);
    }

    void UpdateAI(uint32 /*diff*/) override { }
};

// 69639 - heroic. It cannot be destroyed; whoever strikes it gets the shell.
struct npc_tortos_humming_crystal : public ScriptedAI
{
    npc_tortos_humming_crystal(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatMovement(false);
        me->SetImmuneToPC(!_awake);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_ENCOUNTER_START:
                _awake = true;
                break;
            case ACTION_ENCOUNTER_RESET:
            case ACTION_ENCOUNTER_WON:
                _awake = false;
                me->CombatStop();
                break;
            default:
                return;
        }

        me->SetImmuneToPC(!_awake);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/) override
    {
        damage = 0;
        Player* player = attacker ? attacker->GetCharmerOrOwnerPlayerOrPlayerItself() : nullptr;
        if (!_awake || !player || !player->IsAlive() || IsBot(player))
            return;

        if (!HasAuraFor(player, SPELL_CRYSTAL_SHELL))
            me->CastCustomSpell(SPELL_CRYSTAL_SHELL, SPELLVALUE_BASE_POINT0,
                int32(player->CountPctFromMaxHealth(SHELL_PCT)), player, true);

        if (!HasAuraFor(player, SPELL_CRYSTAL_SHELL_HUNGER) && !HasAuraFor(player, SPELL_CRYSTAL_SHELL_FULL))
            me->CastCustomSpell(SPELL_CRYSTAL_SHELL_HUNGER, SPELLVALUE_BASE_POINT0,
                int32(player->CountPctFromMaxHealth(SHELL_FULL_PCT)), player, true);
    }

    void UpdateAI(uint32 diff) override
    {
        // Bots whose blows go astray must not take it for an enemy to beat.
        if (!me->IsInCombat())
            _peaceTimer = 3000;
        else if (_peaceTimer > diff)
            _peaceTimer -= diff;
        else
        {
            _peaceTimer = 3000;
            me->CombatStop();
        }
    }

private:
    bool _awake = false;
    uint32 _peaceTimer = 3000;
};

// 70437 - on the far end of the bridge
struct npc_tortos_lei_shen : public ScriptedAI
{
    npc_tortos_lei_shen(Creature* creature) : ScriptedAI(creature) { }

    enum Events
    {
        EVENT_APPEAR = 1,
        EVENT_THREATEN,
        EVENT_LIGHTNING,
        EVENT_BRIDGE_BREAKS,
        EVENT_LEAVE
    };

    void Reset() override
    {
        MakeProp(me);
        if (!_started)
            me->SetVisible(false);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    // Comes every second while somebody is on the bridge.
    void DoAction(int32 action) override
    {
        if (action != ACTION_START_INTRO || _started)
            return;

        _started = true;
        me->setActive(true);
        _events.ScheduleEvent(EVENT_APPEAR, 1s);
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);
        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_APPEAR:
                    me->SetVisible(true);
                    DCPandaria::SayIfText(me, TALK_WORTHY);
                    me->HandleEmoteCommand(EMOTE_ONESHOT_TALK);
                    _events.ScheduleEvent(EVENT_THREATEN, 8s);
                    break;
                case EVENT_THREATEN:
                    DCPandaria::SayIfText(me, TALK_BRIDGE);
                    me->HandleEmoteCommand(EMOTE_ONESHOT_EXCLAMATION);
                    _events.ScheduleEvent(EVENT_LIGHTNING, 8s);
                    break;
                case EVENT_LIGHTNING:
                    DoCastSelf(SPELL_CALL_LIGHTNING);
                    _events.ScheduleEvent(EVENT_BRIDGE_BREAKS, 4s);
                    break;
                case EVENT_BRIDGE_BREAKS:
                    BreakBridge();
                    _events.ScheduleEvent(EVENT_LEAVE, 3s);
                    break;
                case EVENT_LEAVE:
                    me->SetVisible(false);
                    me->setActive(false);
                    break;
                default:
                    break;
            }
        }
    }

private:
    void BreakBridge()
    {
        InstanceScript* instance = me->GetInstanceScript();
        if (!instance)
            return;

        if (GameObject* bridge = instance->GetGameObject(DATA_TORTOS_BRIDGE))
            bridge->SetDestructibleState(GO_DESTRUCTIBLE_DESTROYED);

        instance->SetData(DATA_TORTOS_EVENT, DONE);

        // Everybody up to the council's door, the dead as well: nobody can walk after the others any more.
        std::list<Player*> onBridge;
        for (auto const& ref : me->GetMap()->GetPlayers())
            if (Player* player = ref.GetSource())
                if (player->IsInWorld() && !player->IsGameMaster() && !player->GetMovementMgr().IsBeingTeleported()
                    && player->GetPositionX() >= BridgeMinX && player->GetPositionX() <= BridgeMaxX
                    && player->GetPositionY() >= BridgeMinY && player->GetPositionY() <= BridgeMaxY
                    && player->GetPositionZ() >= BridgeMinZ)
                    onBridge.push_back(player);

        for (Player* player : onBridge)
        {
            Position const spot = PointFrom(UnderTheBridge, frand(0.0f, 4.0f), frand(0.0f, 2.0f * float(M_PI)));
            player->NearTeleportTo(spot.GetPositionX(), spot.GetPositionY(), UnderTheBridge.GetPositionZ() + 0.5f,
                UnderTheBridge.GetOrientation());
        }
    }

    EventMap _events;
    bool _started = false;
};

// 70147
struct npc_tortos_waterspout : public ScriptedAI
{
    npc_tortos_waterspout(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        MakeProp(me);
        _waiting.Clear();
        _timer = 1000;
        _time = 0;
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        if (_timer > diff)
        {
            _timer -= diff;
            return;
        }

        _timer = 1000;
        if (!me->HasAura(SPELL_WATERSPOUT_LIFT))
            return;

        Player* guest = PickFighter(me->GetMap(), me->GetPosition(), 5.0f, [this](Player* player)
        {
            return !IsBot(player) && !player->IsInCombat() && (!_waiting || player->GetGUID() == _waiting)
                && std::abs(player->GetPositionZ() - me->GetPositionZ()) < 8.0f;
        });

        if (!guest)
        {
            _waiting.Clear();
            _time = 0;
            return;
        }

        _waiting = guest->GetGUID();
        if (++_time < 4)
            return;

        _waiting.Clear();
        _time = 0;
        guest->NearTeleportTo(BeforeTheBridge.GetPositionX(), BeforeTheBridge.GetPositionY(),
            BeforeTheBridge.GetPositionZ() + 0.5f, BeforeTheBridge.GetOrientation());
    }

private:
    ObjectGuid _waiting;
    uint32 _timer = 1000;
    uint32 _time = 0;
};

// 134920 - Quake Stomp: a part of everybody's own health; the rocks are dropped by his script
class spell_tortos_quake_stomp : public SpellScript
{
    PrepareSpellScript(spell_tortos_quake_stomp);

    void HandleDamage(SpellEffIndex /*effIndex*/)
    {
        if (Unit* target = GetHitUnit())
            SetHitDamage(int32(target->CountPctFromMaxHealth(GetEffectValue())));
    }

    void PreventRocks(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_tortos_quake_stomp::HandleDamage, EFFECT_0,
            SPELL_EFFECT_SCHOOL_DAMAGE);
        OnEffectLaunch += SpellEffectFn(spell_tortos_quake_stomp::PreventRocks, EFFECT_2, SPELL_EFFECT_TRIGGER_SPELL);
    }
};

// 134539 - Rockfall: the rock itself, and the splash around it
class spell_tortos_rockfall : public SpellScript
{
    PrepareSpellScript(spell_tortos_rockfall);

    void HandleDamage(SpellEffIndex /*effIndex*/)
    {
        if (Unit* target = GetHitUnit())
            SetHitDamage(SpareBot(target, GetHitDamage(), 20));
    }

    void HandleSplash()
    {
        if (Unit* caster = GetCaster())
            caster->CastSpell(caster, SPELL_ROCKFALL_SPLASH, true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_tortos_rockfall::HandleDamage, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
        AfterCast += SpellCastFn(spell_tortos_rockfall::HandleSplash);
    }
};

// 136431 - Shell Concussion: Tortos, bats and other turtles, and nobody twice
class spell_tortos_shell_concussion : public SpellScript
{
    PrepareSpellScript(spell_tortos_shell_concussion);

    void KeepTargets(std::list<WorldObject*>& targets)
    {
        Unit* caster = GetCaster();
        uint32 const spellId = GetSpellInfo()->Id;
        targets.remove_if([caster, spellId](WorldObject* target)
        {
            if (target == caster || (target->GetEntry() != NPC_TORTOS && target->GetEntry() != NPC_VAMPIRIC_CAVE_BAT
                && target->GetEntry() != NPC_WHIRL_TURTLE))
                return true;

            return !target->IsCreature() || target->ToCreature()->HasAura(spellId);
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_tortos_shell_concussion::KeepTargets, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENTRY);
    }
};

// 140688 - Knock Away: only who has got behind him, and no bots, who would run there again
class spell_tortos_knock_away : public SpellScript
{
    PrepareSpellScript(spell_tortos_knock_away);

    void KeepThoseBehind(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject* target)
        {
            return !target->IsPlayer() || target->GetPositionY() > 4935.0f || IsBot(target->ToPlayer());
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_tortos_knock_away::KeepThoseBehind, EFFECT_0,
            TARGET_UNIT_DEST_AREA_ENEMY);
    }
};

// 140809 - a waterspout: the picture without the spray, which would keep pushing whoever comes near.
class spell_tortos_waterspout : public AuraScript
{
    PrepareAuraScript(spell_tortos_waterspout);

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        PreventDefaultAction();
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_tortos_waterspout::HandlePeriodic, EFFECT_0,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};

void AddSC_boss_tortos_dc()
{
    RegisterToTCreatureAI(boss_tortos);
    RegisterToTCreatureAI(npc_tortos_whirl_turtle);
    RegisterToTCreatureAI(npc_tortos_cave_bat);
    RegisterToTCreatureAI(npc_tortos_rockfall);
    RegisterToTCreatureAI(npc_tortos_humming_crystal);
    RegisterToTCreatureAI(npc_tortos_lei_shen);
    RegisterToTCreatureAI(npc_tortos_waterspout);
    RegisterSpellScript(spell_tortos_quake_stomp);
    RegisterSpellScript(spell_tortos_rockfall);
    RegisterSpellScript(spell_tortos_shell_concussion);
    RegisterSpellScript(spell_tortos_knock_away);
    RegisterSpellScript(spell_tortos_waterspout);
}
