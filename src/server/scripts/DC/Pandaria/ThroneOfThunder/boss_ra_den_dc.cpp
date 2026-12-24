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
 * Throne of Thunder (map 1098): Ra-den, Fallen Keeper of Storms. Heroic only, after Lei Shen.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/ThroneOfThunder/boss_ra_den.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   boss_ra_den                        creature 69473
 *   npc_ra_den_essence                 creatures 69869, 69870
 *   npc_ra_den_corrupted_essence       creatures 69957, 69958
 *   npc_ra_den_crackling_stalker       creature 69872
 *   npc_ra_den_sanguine_horror         creature 69871
 *
 * The fight: every half minute he calls an essence of anima and one of vita, which walk to him from two sides. He takes
 * the one that lives: the raid chooses by killing the other. With anima everybody has twice the health but loses it all
 * the time, and somebody explodes among those who stand near; with vita a spark jumps to whoever is farthest away. Both
 * leave a sensitivity behind: the second time kills. At 40 percent he goes to the middle, corrupts the essences that
 * circle around the room, and calls one after the other. At five percent he is himself again and gives up.
 *
 * DC deltas vs LoA:
 *   * He does not die: loot lies in a chest (218997 for ten, 818997 for 25 players), the kill credit comes from here.
 *     When the instance is loaded again he still kneels there.
 *   * No limit of attempts. LoA has none either: it only counts them for an achievement.
 *   * Unstable Anima takes somebody else every 15 seconds. In LoA it stays on one player and explodes every five, which
 *     kills him the second time no matter what the raid does.
 *   * Fatal Strike takes 80 percent of the health instead of killing everybody without a defence of MoP's tanks.
 *     Murderous Strike takes the health its victim has, in five parts over ten seconds.
 *   * A corrupted essence that reaches him gives him Lingering Energies (139071 / 139072 are not in the data).
 *   * His power is counted by the script and shown as energy.
 *   * Those who share an Unstable Anima share its ten seconds of fire as well. In LoA each of them gets all of it.
 *   * Bots: their second hit does not kill, and they share a Twisted Anima from farther away, because they kill the
 *     essence wherever it is. The wipe by Anima Explosion comes only if the raid has no bots.
 *   * His chains are not drawn (no visuals here).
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
#include "TemporarySummon.h"
#include "../pandaria_script_helpers.h"
#include "throne_of_thunder_dc.h"

using namespace ThroneOfThunder;
using namespace DCPandariaToT;

namespace
{
enum RaDenSpells
{
    SPELL_MATERIALS_OF_CREATION     = 138321,
    SPELL_LINGERING_ENERGIES        = 138450,

    // Anima
    SPELL_UNLEASHED_ANIMA           = 138329,
    SPELL_UNSTABLE_ANIMA            = 138288,
    SPELL_UNSTABLE_ANIMA_VISUAL     = 138294,
    SPELL_UNSTABLE_ANIMA_HIT        = 138295,
    SPELL_ANIMA_SENSITIVITY         = 139318,
    SPELL_MURDEROUS_STRIKE          = 138333,
    SPELL_SANGUINE_VOLLEY           = 138341,

    // Vita
    SPELL_UNLEASHED_VITA            = 138330,
    SPELL_UNSTABLE_VITA             = 138297,
    SPELL_UNSTABLE_VITA_HIT         = 138370,
    SPELL_VITA_SENSITIVITY          = 138372,
    SPELL_FATAL_STRIKE              = 138334,
    SPELL_CRACKLE                   = 138340,
    SPELL_CAUTERIZING_FLARE         = 138337,

    // The end
    SPELL_RUIN                      = 139073,
    SPELL_RUIN_BOLT                 = 139087,
    SPELL_TWISTED_ANIMA             = 139075,
    SPELL_TWISTED_VITA              = 139078,
    SPELL_ANIMA_EXPLOSION           = 140998
};

enum RaDenTexts
{
    TALK_INTRO_1                    = 0,
    TALK_INTRO_2,
    TALK_INTRO_3,
    TALK_AGGRO,
    TALK_MATERIALS_OF_CREATION,
    TALK_RUIN_1,
    TALK_RUIN_2,
    TALK_GIVES_UP_1,
    TALK_GIVES_UP_2,
    TALK_ANIMA,
    TALK_VITA
};

enum RaDenActions
{
    ACTION_ABSORB_ANIMA             = ACTION_SECOND_HALF,
    ACTION_ABSORB_VITA,
    ACTION_EMPOWER,                                 // a corrupted essence has reached him
    ACTION_CALLED                                   // to a corrupted essence
};

enum RaDenMisc
{
    FULL_POWER                      = 100,
    ANIMA_POWER                     = 3,            // per second
    VITA_POWER                      = 10,
    POINT_CENTER                    = 1,
    CORRUPTED_PAIRS                 = 12,
    MAX_GUARDS                      = 4             // of each kind
};

Position const RoomCenter           = { 5448.36f, 4656.12f, -2.476f, 3.175f };
Position const ChestPlace           = { 5430.376f, 4656.079f, -2.476f, 0.0f };
float const RoomRadius              = 76.0f;
float const EssenceDistance         = 56.0f;
float const VitaCircle              = 46.0f;
float const AnimaCircle             = 56.0f;
float const EssenceSpeed            = 0.55f;
Milliseconds const SensitivityTime  = 5min;

bool IsFightOn(WorldObject const* object)
{
    InstanceScript* instance = object->GetInstanceScript();
    return instance && instance->GetBossState(DATA_RA_DEN) == IN_PROGRESS;
}

Creature* GetRaDen(WorldObject const* object)
{
    InstanceScript* instance = object->GetInstanceScript();
    return instance ? instance->GetCreature(DATA_RA_DEN) : nullptr;
}

// Whoever runs away with an essence must not be able to stop it.
void MakeUnstoppable(Creature* creature)
{
    creature->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_KNOCK_BACK, true);
    for (Mechanics mechanic : { MECHANIC_GRIP, MECHANIC_STUN, MECHANIC_SNARE, MECHANIC_FEAR, MECHANIC_ROOT,
        MECHANIC_POLYMORPH, MECHANIC_HORROR, MECHANIC_SAPPED, MECHANIC_CHARM, MECHANIC_DISORIENTED, MECHANIC_SLEEP,
        MECHANIC_FREEZE, MECHANIC_BANISH, MECHANIC_SHACKLE })
        creature->ApplySpellImmune(0, IMMUNITY_MECHANIC, mechanic, true);
}
}

struct boss_ra_den : public BossAI
{
    boss_ra_den(Creature* creature) : BossAI(creature, DATA_RA_DEN) { }

    void Reset() override
    {
        if (instance->IsBossDone(DATA_RA_DEN))
        {
            _isBeaten = true;
            BePeaceful();
            return;
        }

        _Reset();
        _room.Reset();
        _phase = PHASE_NONE;
        _givesUp = false;
        _animaGuid.Clear();
        _vitaGuid.Clear();
        _struckGuid.Clear();
        _strikes = 0;

        me->SetCombatMovement(true);
        me->ApplySpellImmune(0, IMMUNITY_STATE, SPELL_AURA_MOD_TAUNT, false);
        me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_ATTACK_ME, false);
        me->SetRegeneratingPower(false);
        me->setPowerType(POWER_ENERGY);
        me->SetMaxPower(POWER_ENERGY, FULL_POWER);
        me->SetPower(POWER_ENERGY, 0);
        SetFree(instance->GetData(DATA_RA_DEN_EVENT) == DONE);
        ClearPlayers();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        if (!_isBeaten)
            BossAI::EnterEvadeMode(why);
    }

    void JustEngagedWith(Unit* who) override
    {
        _JustEngagedWith(who);
        if (!me->IsEngaged())
            return;

        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        DCPandaria::SayIfText(me, TALK_AGGRO);
        events.ScheduleEvent(EVENT_MATERIALS_OF_CREATION, 10500ms);
        _room.ScheduleEvent(EVENT_CHECK_ROOM, 2s);
        _room.ScheduleEvent(EVENT_EVERY_SECOND, 1s);
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
        switch (summon->GetEntry())
        {
            case NPC_SANGUINE_HORROR:
            case NPC_CRACKLING_STALKER:
            case NPC_ESSENCE_OF_ANIMA:
            case NPC_ESSENCE_OF_VITA:
                DoZoneInCombat(summon);
                break;
            default:
                break;
        }
    }

    void SummonedCreatureDespawn(Creature* summon) override
    {
        summons.Despawn(summon);
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_ABSORB_ANIMA:
            case ACTION_ABSORB_VITA:
                // Later: an essence that dies calls this, and both are taken away. Only the first one counts.
                if (!_room.HasTimeUntilEvent(EVENT_ABSORB) && _phase <= PHASE_VITA)
                {
                    _absorbs = action == ACTION_ABSORB_ANIMA ? PHASE_ANIMA : PHASE_VITA;
                    _room.ScheduleEvent(EVENT_ABSORB, 1ms);
                }
                break;
            case ACTION_EMPOWER:
                DoCastSelf(SPELL_LINGERING_ENERGIES, true);
                break;
            default:
                break;
        }
    }

    // What hits everybody and cannot be avoided: Unleashed Anima, Unleashed Vita (it kills whoever has less than three
    // quarters of his health) and, at the end, Ruin every two seconds.
    void DamageDealt(Unit* victim, uint32& damage, DamageEffectType type, SpellSchoolMask /*school*/) override
    {
        if (type == DOT && _phase == PHASE_ANIMA)
            damage = uint32(SpareBot(victim, int32(damage), 1));
        else if (type == SPELL_DIRECT_DAMAGE && !IsTank(victim))
            damage = uint32(SpareBot(victim, int32(damage), _phase == PHASE_RUIN ? 3 : 40));
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/) override
    {
        if (_isBeaten || _givesUp)
        {
            damage = 0;
            return;
        }

        if (IsFightOn(me) && me->HealthBelowPctDamaged(5, damage))
        {
            // The rest in UpdateAI: the blow may come from an aura that would be taken off here.
            damage = std::min<uint32>(damage, me->GetHealth() - 1);
            _givesUp = true;
        }
    }

    void MovementInform(uint32 type, uint32 pointId) override
    {
        if (type == POINT_MOTION_TYPE && pointId == POINT_CENTER && _phase == PHASE_WALK)
            _room.RescheduleEvent(EVENT_RUIN, 1ms);
    }

    void JustDied(Unit* /*killer*/) override
    {
        // Only by a command of a game master.
        if (!_isBeaten)
            FinishFight();
    }

    void UpdateAI(uint32 diff) override
    {
        if (_isBeaten)
            return;

        UpdateIntro(diff);
        if (_givesUp)
        {
            GiveUp();
            return;
        }

        if (!UpdateVictim())
            return;

        _room.Update(diff);
        while (uint32 eventId = _room.ExecuteEvent())
        {
            ExecuteRoomEvent(eventId);
            if (!me->IsEngaged())
                return;
        }

        if (_phase == PHASE_WALK)
            return;

        events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (_phase <= PHASE_VITA && HealthBelowPct(40))
        {
            WalkToCenter();
            return;
        }

        while (uint32 eventId = events.ExecuteEvent())
        {
            ExecuteBossEvent(eventId);
            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        if (_phase == PHASE_RUIN && me->GetVictim() && me->GetExactDist2d(me->GetVictim()) > 10.0f)
        {
            DoCastVictim(SPELL_RUIN_BOLT);
            return;
        }

        DoMeleeAttackIfReady();
    }

private:
    enum Phases
    {
        PHASE_NONE                  = 0,
        PHASE_ANIMA,
        PHASE_VITA,
        PHASE_WALK,
        PHASE_RUIN
    };

    enum Events
    {
        EVENT_MATERIALS_OF_CREATION = 1,
        EVENT_SANGUINE_HORROR,
        EVENT_CRACKLING_STALKER,
        EVENT_CALL_ESSENCE,

        // What goes on while he casts
        EVENT_CHECK_ROOM,
        EVENT_EVERY_SECOND,
        EVENT_SUMMON_ESSENCES,
        EVENT_ABSORB,
        EVENT_UNSTABLE_ANIMA,
        EVENT_ANIMA_EXPLODES,
        EVENT_VITA_JUMPS,
        EVENT_MURDEROUS_STRIKE,
        EVENT_RUIN,

        // Before the fight
        EVENT_INTRO_2,
        EVENT_INTRO_3,
        EVENT_INTRO_ENDS
    };

    // Before the fight

    void SetFree(bool free)
    {
        if (free)
        {
            me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_IMMUNE_TO_PC);
            me->SetReactState(REACT_AGGRESSIVE);
            return;
        }

        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_IMMUNE_TO_PC);
        me->SetReactState(REACT_PASSIVE);
    }

    // He speaks for a minute when the first ones come in, then he breaks free.
    void UpdateIntro(uint32 diff)
    {
        if (instance->GetData(DATA_RA_DEN_EVENT) == DONE)
            return;

        if (!_introRuns)
        {
            _introTimer += diff;
            if (_introTimer < 1000)
                return;

            _introTimer = 0;
            if (IsWipe(me->GetMap(), RoomCenter, 60.0f) || !instance->CheckRequiredBosses(DATA_RA_DEN))
                return;

            _introRuns = true;
            DCPandaria::SayIfText(me, TALK_INTRO_1);
            _intro.ScheduleEvent(EVENT_INTRO_2, 15s);
            _intro.ScheduleEvent(EVENT_INTRO_3, 41s);
            _intro.ScheduleEvent(EVENT_INTRO_ENDS, 60s);
            return;
        }

        _intro.Update(diff);
        while (uint32 eventId = _intro.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_INTRO_2:
                    DCPandaria::SayIfText(me, TALK_INTRO_2);
                    break;
                case EVENT_INTRO_3:
                    DCPandaria::SayIfText(me, TALK_INTRO_3);
                    break;
                case EVENT_INTRO_ENDS:
                    instance->SetData(DATA_RA_DEN_EVENT, DONE);
                    SetFree(true);
                    break;
                default:
                    break;
            }
        }
    }

    void ExecuteBossEvent(uint32 eventId)
    {
        switch (eventId)
        {
            case EVENT_MATERIALS_OF_CREATION:
                DCPandaria::SayIfText(me, TALK_MATERIALS_OF_CREATION);
                DoCastSelf(SPELL_MATERIALS_OF_CREATION);
                _room.RescheduleEvent(EVENT_SUMMON_ESSENCES, 2100ms);
                events.Repeat(32500ms, 35s);
                break;
            case EVENT_SANGUINE_HORROR:
                CallGuard(NPC_SANGUINE_HORROR);
                events.Repeat(41s);
                break;
            case EVENT_CRACKLING_STALKER:
                CallGuard(NPC_CRACKLING_STALKER);
                events.Repeat(41500ms);
                break;
            case EVENT_CALL_ESSENCE:
                CallCorruptedEssence();
                events.Repeat(15500ms);
                break;
            default:
                break;
        }
    }

    void ExecuteRoomEvent(uint32 eventId)
    {
        switch (eventId)
        {
            case EVENT_CHECK_ROOM:
                if (IsWipe(me->GetMap(), RoomCenter, RoomRadius) || !me->IsWithinDist2d(&RoomCenter, RoomRadius))
                {
                    EnterEvadeMode(EVADE_REASON_BOUNDARY);
                    return;
                }

                _room.Repeat(2s);
                break;
            case EVENT_EVERY_SECOND:
                GainPower();
                if (_phase == PHASE_ANIMA)
                    for (Player* player : GetFighters(me->GetMap(), RoomCenter, RoomRadius))
                        HoldAura(me, player, SPELL_UNLEASHED_ANIMA, 3s);

                _room.Repeat(1s);
                break;
            case EVENT_SUMMON_ESSENCES:
                SummonEssences();
                break;
            case EVENT_ABSORB:
                Absorb();
                break;
            case EVENT_UNSTABLE_ANIMA:
                MarkWithAnima();
                _room.Repeat(15s);
                break;
            case EVENT_ANIMA_EXPLODES:
                ExplodeAnima();
                break;
            case EVENT_VITA_JUMPS:
                JumpVita();
                _room.Repeat(GetVitaTime());
                break;
            case EVENT_MURDEROUS_STRIKE:
                ContinueMurderousStrike();
                break;
            case EVENT_RUIN:
                StartRuin();
                break;
            default:
                break;
        }
    }

    // The essences

    void SummonEssences()
    {
        if (_phase > PHASE_VITA)
            return;

        summons.DespawnEntry(NPC_ESSENCE_OF_ANIMA);
        summons.DespawnEntry(NPC_ESSENCE_OF_VITA);
        float const angle = frand(0.0f, 2.0f * float(M_PI));
        me->SummonCreature(NPC_ESSENCE_OF_ANIMA, PointFrom(RoomCenter, EssenceDistance, angle));
        Position place = PointFrom(RoomCenter, EssenceDistance, angle + float(M_PI));
        place.m_positionZ += 0.5f;
        me->SummonCreature(NPC_ESSENCE_OF_VITA, place);
    }

    void Absorb()
    {
        summons.DespawnEntry(NPC_ESSENCE_OF_ANIMA);
        summons.DespawnEntry(NPC_ESSENCE_OF_VITA);
        if (_phase > PHASE_VITA)
            return;

        DCPandaria::SayIfText(me, _absorbs == PHASE_ANIMA ? TALK_ANIMA : TALK_VITA);
        if (_phase == _absorbs)
            return;

        DoCastSelf(SPELL_LINGERING_ENERGIES, true);
        EndEssence();
        _phase = _absorbs;
        if (_phase == PHASE_ANIMA)
        {
            events.ScheduleEvent(EVENT_SANGUINE_HORROR, 12s);
            _room.ScheduleEvent(EVENT_UNSTABLE_ANIMA, 2s);
            return;
        }

        DoCastSelf(SPELL_UNLEASHED_VITA, true);
        events.ScheduleEvent(EVENT_CRACKLING_STALKER, 12s);
        CarryVita(PickCarrier(SPELL_VITA_SENSITIVITY));
        _room.ScheduleEvent(EVENT_VITA_JUMPS, GetVitaTime());
    }

    // Everything the last essence has brought ends, the sensitivities too.
    void EndEssence()
    {
        me->SetPower(POWER_ENERGY, 0);
        events.CancelEvent(EVENT_SANGUINE_HORROR);
        events.CancelEvent(EVENT_CRACKLING_STALKER);
        _room.CancelEvent(EVENT_UNSTABLE_ANIMA);
        _room.CancelEvent(EVENT_ANIMA_EXPLODES);
        _room.CancelEvent(EVENT_VITA_JUMPS);
        _animaGuid.Clear();
        _vitaGuid.Clear();
        ClearPlayers();
    }

    // No tank, and somebody the next hit does not kill, as long as there is one.
    Player* PickCarrier(uint32 sensitivity)
    {
        if (Player* player = PickFighter(me->GetMap(), RoomCenter, RoomRadius, [sensitivity](Player* fighter)
            { return !IsTank(fighter) && !HasAuraFor(fighter, sensitivity); }))
            return player;

        return PickFarFighter(me, RoomCenter, RoomRadius);
    }

    // The first hit leaves the sensitivity, the second one kills. Bots cannot know that.
    void StrikeOnce(Player* player, uint32 spellId, uint32 sensitivity, float factor)
    {
        bool const isSensitive = HasAuraFor(player, sensitivity) && !IsBot(player);
        HoldAura(me, player, sensitivity, SensitivityTime);
        StrikeSparing(me, player, spellId, 30, factor);
        if (isSensitive && player->IsAlive())
            Unit::Kill(me, player);
    }

    void MarkWithAnima()
    {
        Player* carrier = PickCarrier(SPELL_ANIMA_SENSITIVITY);
        if (!carrier)
            return;

        _animaGuid = carrier->GetGUID();
        HoldAura(me, carrier, SPELL_UNSTABLE_ANIMA, 8s);
        me->AddAura(SpellFor(me, SPELL_UNSTABLE_ANIMA_VISUAL), carrier);
        _room.RescheduleEvent(EVENT_ANIMA_EXPLODES, 8s);
    }

    // Those around the marked player share it.
    void ExplodeAnima()
    {
        Player* carrier = ObjectAccessor::GetPlayer(*me, _animaGuid);
        _animaGuid.Clear();
        if (!carrier || !carrier->IsAlive())
            return;

        std::vector<Player*> const sharers = GetFighters(me->GetMap(), carrier->GetPosition(), 8.0f);
        float const share = 1.0f / float(sharers.size());
        for (Player* player : sharers)
        {
            StrikeOnce(player, SPELL_UNSTABLE_ANIMA_HIT, SPELL_ANIMA_SENSITIVITY, share);
            if (!player->IsAlive() || IsBot(player))
                continue;

            // They share what burns on for ten seconds, too.
            if (Aura* burn = me->AddAura(SpellFor(me, SPELL_UNSTABLE_ANIMA_HIT), player))
                if (AuraEffect* effect = burn->GetEffect(EFFECT_2))
                    effect->SetAmount(int32(effect->GetAmount() * share));
        }
    }

    Milliseconds GetVitaTime() const
    {
        return Is25ManRaid() ? 5s : 12s;
    }

    void CarryVita(Player* player)
    {
        _vitaGuid.Clear();
        if (!player)
            return;

        _vitaGuid = player->GetGUID();
        HoldAura(me, player, SPELL_UNSTABLE_VITA, GetVitaTime());
    }

    // To the player farthest from the last one, and through everybody between them.
    void JumpVita()
    {
        Player* carrier = ObjectAccessor::GetPlayer(*me, _vitaGuid);
        if (!carrier || !carrier->IsAlive())
        {
            CarryVita(PickCarrier(SPELL_VITA_SENSITIVITY));
            return;
        }

        std::vector<Player*> const fighters = GetFighters(me->GetMap(), RoomCenter, RoomRadius);
        Player* farthest = nullptr;
        for (Player* player : fighters)
            if (player != carrier
                && (!farthest || carrier->GetExactDist2d(player) > carrier->GetExactDist2d(farthest)))
                farthest = player;

        if (!farthest)
        {
            CarryVita(carrier);
            return;
        }

        HoldAura(me, carrier, SPELL_VITA_SENSITIVITY, SensitivityTime);
        for (Player* player : fighters)
            if (player == farthest || (player != carrier && player->IsInBetween(carrier, farthest, 2.0f)))
                StrikeOnce(player, SPELL_UNSTABLE_VITA_HIT, SPELL_VITA_SENSITIVITY, 1.0f);

        CarryVita(farthest->IsAlive() ? farthest : PickCarrier(SPELL_VITA_SENSITIVITY));
    }

    void CallGuard(uint32 entry)
    {
        uint32 present = 0;
        summons.DoForAllSummons([&present, entry](WorldObject* summon)
        {
            Creature* guard = summon->ToCreature();
            if (guard && guard->GetEntry() == entry && guard->IsAlive())
                ++present;
        });

        if (present >= MAX_GUARDS)
            return;

        Position const place = PointFrom(RoomCenter, frand(10.0f, 40.0f), frand(0.0f, 2.0f * float(M_PI)));
        me->SummonCreature(entry, place, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5000);
    }

    // His strike

    void GainPower()
    {
        if (_phase != PHASE_ANIMA && _phase != PHASE_VITA)
            return;

        uint32 const power = me->GetPower(POWER_ENERGY) + (_phase == PHASE_ANIMA ? ANIMA_POWER : VITA_POWER);
        if (power < FULL_POWER)
        {
            me->SetPower(POWER_ENERGY, power);
            return;
        }

        // He waits with full power until he reaches somebody.
        me->SetPower(POWER_ENERGY, FULL_POWER);
        Unit* victim = me->GetVictim();
        if (!victim || !me->IsWithinMeleeRange(victim))
            return;

        me->SetPower(POWER_ENERGY, 0);
        if (_phase == PHASE_VITA)
        {
            StrikeFor(me, victim, SPELL_FATAL_STRIKE, int32(victim->CountPctFromMaxHealth(IsBot(victim) ? 50 : 80)));
            return;
        }

        _struckGuid = victim->GetGUID();
        _struckHealth = victim->GetHealth();
        _strikes = 5;
        me->AddAura(SpellFor(me, SPELL_MURDEROUS_STRIKE), victim);
        _room.RescheduleEvent(EVENT_MURDEROUS_STRIKE, 2s);
    }

    void ContinueMurderousStrike()
    {
        Unit* victim = ObjectAccessor::GetUnit(*me, _struckGuid);
        if (!victim || !victim->IsAlive())
            return;

        StrikeFor(me, victim, SPELL_MURDEROUS_STRIKE, int32(_struckHealth / 5));
        if (--_strikes)
            _room.Repeat(2s);
    }

    // The end

    void WalkToCenter()
    {
        _phase = PHASE_WALK;
        events.Reset();
        EndEssence();
        _room.CancelEvent(EVENT_SUMMON_ESSENCES);
        summons.DespawnEntry(NPC_ESSENCE_OF_ANIMA);
        summons.DespawnEntry(NPC_ESSENCE_OF_VITA);
        DCPandaria::SayIfText(me, TALK_RUIN_1);
        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        me->GetMotionMaster()->MovePoint(POINT_CENTER, RoomCenter);
        _room.RescheduleEvent(EVENT_RUIN, 12s);
    }

    void StartRuin()
    {
        if (_phase != PHASE_WALK)
            return;

        _phase = PHASE_RUIN;
        DCPandaria::SayIfText(me, TALK_RUIN_2);
        me->SetCombatMovement(false);
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MoveIdle();
        me->ApplySpellImmune(0, IMMUNITY_STATE, SPELL_AURA_MOD_TAUNT, true);
        me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_ATTACK_ME, true);
        me->SetReactState(REACT_AGGRESSIVE);
        DoZoneInCombat();
        DoCastSelf(SPELL_RUIN, true);

        for (uint8 i = 0; i < CORRUPTED_PAIRS; ++i)
        {
            float const angle = 2.0f * float(M_PI) / float(CORRUPTED_PAIRS) * float(i);
            me->SummonCreature(NPC_CORRUPTED_VITA, PointFrom(RoomCenter, VitaCircle, angle));
            me->SummonCreature(NPC_CORRUPTED_ANIMA,
                PointFrom(RoomCenter, AnimaCircle, angle + float(M_PI) / float(CORRUPTED_PAIRS)));
        }

        events.ScheduleEvent(EVENT_CALL_ESSENCE, 15500ms);
    }

    void CallCorruptedEssence()
    {
        std::vector<Creature*> waiting;
        summons.DoForAllSummons([&waiting](WorldObject* summon)
        {
            Creature* essence = summon->ToCreature();
            if (essence && (essence->GetEntry() == NPC_CORRUPTED_ANIMA || essence->GetEntry() == NPC_CORRUPTED_VITA)
                && essence->IsAlive() && essence->HasUnitFlag(UNIT_FLAG_NOT_SELECTABLE))
                waiting.push_back(essence);
        });

        if (!waiting.empty())
            SendAction(Acore::Containers::SelectRandomContainerElement(waiting), ACTION_CALLED);
    }

    void GiveUp()
    {
        FinishFight();
        me->InterruptNonMeleeSpells(true);
        me->RemoveAllAuras();
        me->AttackStop();
        me->CombatStop(true);
        BePeaceful();
        DCPandaria::SayIfText(me, TALK_GIVES_UP_1);
        DCPandaria::SayIfText(me, TALK_GIVES_UP_2, nullptr, 8s);
    }

    Player* GetVictor() const
    {
        Player* victor = me->GetLootRecipient();
        if (victor && victor->IsInMap(me))
            return victor;

        std::vector<Player*> const fighters = GetFighters(me->GetMap(), me->GetPosition());
        return fighters.empty() ? nullptr : fighters.front();
    }

    // What the core does for a creature that dies: credit, lockout, and the chest instead of a corpse.
    void FinishFight()
    {
        _isBeaten = true;
        // Nobody kills him, so no kill hook runs: the seasonal chest and the other counters hear it from here.
        if (Player* victor = GetVictor())
            sScriptMgr->OnPlayerCreatureKill(victor, me);

        _room.Reset();
        _intro.Reset();
        ClearPlayers();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        _JustDied();

        Map* map = me->GetMap();
        for (auto const& ref : map->GetPlayers())
            if (Player* player = ref.GetSource())
                if (!player->IsGameMaster())
                    player->KilledMonsterCredit(NPC_RA_DEN);

        map->UpdateEncounterState(ENCOUNTER_CREDIT_KILL_CREATURE, NPC_RA_DEN, me);
        if (InstanceMap* raid = map->ToInstanceMap())
            raid->PermBindAllPlayers();

        if (GameObject* chest = me->SummonGameObject(Is25ManRaid() ? GO_RA_DEN_CHEST_25 : GO_RA_DEN_CHEST,
            ChestPlace.GetPositionX(), ChestPlace.GetPositionY(), ChestPlace.GetPositionZ(),
            ChestPlace.GetOrientation(), 0.0f, 0.0f, 0.0f, 0.0f, 0, true, GO_SUMMON_TIMED_DESPAWN))
            chest->SetLootRecipient(map);
    }

    void BePeaceful()
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatMovement(false);
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MoveIdle();
        me->SetFaction(FACTION_FRIENDLY);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
        me->SetRegeneratingHealth(false);
        me->SetStandState(UNIT_STAND_STATE_KNEEL);
    }

    void ClearPlayers()
    {
        for (uint32 spellId : { SPELL_UNLEASHED_ANIMA, SPELL_UNSTABLE_ANIMA, SPELL_UNSTABLE_ANIMA_VISUAL,
            SPELL_UNSTABLE_ANIMA_HIT, SPELL_ANIMA_SENSITIVITY, SPELL_UNSTABLE_VITA, SPELL_VITA_SENSITIVITY,
            SPELL_MURDEROUS_STRIKE })
            RemoveAuraFromPlayers(me, spellId);
    }

    EventMap _room;
    EventMap _intro;
    ObjectGuid _animaGuid;
    ObjectGuid _vitaGuid;
    ObjectGuid _struckGuid;
    uint32 _struckHealth = 0;
    uint32 _introTimer = 0;
    uint8 _strikes = 0;
    uint8 _phase = PHASE_NONE;
    uint8 _absorbs = PHASE_NONE;
    bool _introRuns = false;
    bool _givesUp = false;
    bool _isBeaten = false;
};

// Essence of Anima, Essence of Vita: he takes the one that reaches him, or the other one if this one is killed.
struct npc_ra_den_essence : public ScriptedAI
{
    npc_ra_den_essence(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        MakeUnstoppable(me);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        me->SetWalk(false);
        me->SetSpeed(MOVE_RUN, EssenceSpeed);
        if (Creature* raDen = GetRaDen(me))
            me->GetMotionMaster()->MoveFollow(raDen, 0.0f, 0.0f, MOTION_SLOT_ACTIVE, false, false);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void JustDied(Unit* /*killer*/) override
    {
        SendAction(GetRaDen(me), IsAnima() ? ACTION_ABSORB_VITA : ACTION_ABSORB_ANIMA);
    }

    void UpdateAI(uint32 diff) override
    {
        _timer += diff;
        if (_timer < 250)
            return;

        _timer = 0;
        Creature* raDen = GetRaDen(me);
        if (!raDen || !IsFightOn(me))
        {
            me->DespawnOrUnsummon();
            return;
        }

        if (me->IsWithinCombatRange(raDen, 2.0f))
            SendAction(raDen, IsAnima() ? ACTION_ABSORB_ANIMA : ACTION_ABSORB_VITA);
    }

private:
    bool IsAnima() const
    {
        return me->GetEntry() == NPC_ESSENCE_OF_ANIMA;
    }

    uint32 _timer = 0;
};

// Corrupted Anima, Corrupted Vita: circle around the room until he calls them.
struct npc_ra_den_corrupted_essence : public ScriptedAI
{
    npc_ra_den_corrupted_essence(Creature* creature) : ScriptedAI(creature)
    {
        MakeProp(me);
        MakeUnstoppable(me);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        me->GetMotionMaster()->MoveCirclePath(RoomCenter.GetPositionX(), RoomCenter.GetPositionY(),
            RoomCenter.GetPositionZ() + 1.0f, IsAnima() ? AnimaCircle : VitaCircle, IsAnima(), 24,
            FORCED_MOVEMENT_RUN, IsAnima() ? 7.0f : 3.5f);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void DoAction(int32 action) override
    {
        Creature* raDen = GetRaDen(me);
        if (action != ACTION_CALLED || _isCalled || !raDen)
            return;

        _isCalled = true;
        me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
        me->StopMoving();
        me->GetMotionMaster()->Clear();
        me->SetWalk(false);
        me->SetSpeed(MOVE_RUN, EssenceSpeed);
        me->GetMotionMaster()->MoveFollow(raDen, 0.0f, 0.0f, MOTION_SLOT_ACTIVE, false, false);
        DoZoneInCombat();
    }

    void JustDied(Unit* /*killer*/) override
    {
        Creature* raDen = GetRaDen(me);
        if (raDen && raDen->IsAlive() && IsFightOn(me))
        {
            if (IsAnima())
                TwistAnima(raDen);
            else if (Player* target = PickFarFighter(raDen, RoomCenter, RoomRadius))
                raDen->CastSpell(target, SPELL_TWISTED_VITA, true);
        }

        me->DespawnOrUnsummon(1s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!_isCalled)
            return;

        _timer += diff;
        if (_timer < 250)
            return;

        _timer = 0;
        Creature* raDen = GetRaDen(me);
        if (!raDen || !IsFightOn(me))
        {
            me->DespawnOrUnsummon();
            return;
        }

        if (me->IsWithinCombatRange(raDen, 2.0f))
        {
            SendAction(raDen, ACTION_EMPOWER);
            _isCalled = false;
            me->DespawnOrUnsummon();
        }
    }

private:
    bool IsAnima() const
    {
        return me->GetEntry() == NPC_CORRUPTED_ANIMA;
    }

    // Those who stand there share it. If nobody does, it kills the raid.
    void TwistAnima(Creature* raDen)
    {
        std::vector<Player*> sharers = GetFighters(me->GetMap(), me->GetPosition(), 8.0f);
        if (sharers.empty())
        {
            for (Player* player : GetFighters(me->GetMap(), RoomCenter, RoomRadius))
                if (IsBot(player))
                    sharers.push_back(player);

            if (sharers.empty())
            {
                raDen->CastSpell(raDen, SPELL_ANIMA_EXPLOSION, true);
                return;
            }

            if (sharers.size() > 3)
                Acore::Containers::RandomResize(sharers, 3);
        }

        for (Player* player : sharers)
            StrikeSparing(raDen, player, SPELL_TWISTED_ANIMA, 40, 1.0f / float(sharers.size()));
    }

    uint32 _timer = 0;
    bool _isCalled = false;
};

// What the two that fight have in common: they last as long as the fight does and never run home.
struct RaDenGuardAI : public ScriptedAI
{
    RaDenGuardAI(Creature* creature) : ScriptedAI(creature) { }

    void EnterEvadeMode(EvadeReason /*why*/) override
    {
        Player* target = IsFightOn(me) ? PickFighter(me->GetMap(), RoomCenter, RoomRadius) : nullptr;
        if (!target)
        {
            me->DespawnOrUnsummon();
            return;
        }

        DoZoneInCombat();
        AttackStart(target);
    }

protected:
    EventMap _events;
};

struct npc_ra_den_crackling_stalker : public RaDenGuardAI
{
    npc_ra_den_crackling_stalker(Creature* creature) : RaDenGuardAI(creature)
    {
        _events.ScheduleEvent(EVENT_CRACKLE, 3s);
    }

    // It explodes: those who stand there burn.
    void JustDied(Unit* /*killer*/) override
    {
        Creature* raDen = GetRaDen(me);
        if (!raDen || !raDen->IsAlive() || !IsFightOn(me))
            return;

        for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), 8.0f))
            StrikeSparing(raDen, player, SPELL_CAUTERIZING_FLARE);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (_events.ExecuteEvent() == EVENT_CRACKLE)
        {
            DoCastVictim(SPELL_CRACKLE);
            _events.Repeat(3500ms, 4s);
        }

        DoMeleeAttackIfReady();
    }

private:
    enum Events
    {
        EVENT_CRACKLE               = 1
    };
};

// Sanguine Horror: does not move, but strikes everybody as long as nobody stands before it.
struct npc_ra_den_sanguine_horror : public RaDenGuardAI
{
    npc_ra_den_sanguine_horror(Creature* creature) : RaDenGuardAI(creature)
    {
        me->SetCombatMovement(false);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _age += diff;
        if (_age < 2000 || me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (!me->IsWithinMeleeRange(me->GetVictim()))
        {
            // Somebody else may stand before it.
            if (Player* player = PickFighter(me->GetMap(), me->GetPosition(), 15.0f, [this](Player* fighter)
                { return me->IsWithinMeleeRange(fighter); }))
            {
                me->GetThreatMgr().AddThreat(player, 1.0f);
                me->GetThreatMgr().FixateTarget(player);
                return;
            }

            me->GetThreatMgr().ClearFixate();
            DoCastSelf(SPELL_SANGUINE_VOLLEY);
            return;
        }

        DoMeleeAttackIfReady();
    }

private:
    uint32 _age = 0;
};

void AddSC_boss_ra_den_dc()
{
    RegisterToTCreatureAI(boss_ra_den);
    RegisterToTCreatureAI(npc_ra_den_essence);
    RegisterToTCreatureAI(npc_ra_den_corrupted_essence);
    RegisterToTCreatureAI(npc_ra_den_crackling_stalker);
    RegisterToTCreatureAI(npc_ra_den_sanguine_horror);
}
