/*
 * Troves of the Thunder King (map 1135): the guards of the treasure and the traps.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8 (thunder_king_citadel.cpp of src/server/scripts/Pandaria at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   npc_tkc_guard                  creatures 70326, 70327, 70328, 70400, 70401: who fights
 *   npc_tkc_stone_sentinel         creature 70324: a statue that strikes whoever stands in front of it
 *   npc_tkc_lightning_pillar       creature 70409: burns the ground of the 70410 around it, again and again
 *   npc_tkc_sentry_totem           creature 70413: its beam walks in a circle and calls the guards
 *   npc_tkc_floor_trap             creatures 70330, 70331, 70405, 70406: runes and tiles one steps on
 *
 * DC deltas vs LoA:
 *   * The pillars go by the clock of the server: first the ground is lit for a moment, then it burns. The two pillars
 *     of a hall take turns, so there is always a way through. MoP's pillars choose places at random.
 *   * A trap that was sprung rests for some seconds. MoP's runes are gone after the first step.
 *   * No trap can be fought, so none of them ever enters combat (creature_template, flags_extra 0x2000).
 */

#include "Creature.h"
#include "CreatureScript.h"
#include "EventMap.h"
#include "GameTime.h"
#include "Map.h"
#include "MotionMaster.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuras.h"
#include "TemporarySummon.h"
#include "../pandaria_script_helpers.h"
#include "troves_of_the_thunder_king_dc.h"
#include <algorithm>
#include <cmath>
#include <iterator>
#include <list>
#include <vector>

namespace ThunderKingTroves
{
namespace
{
enum Spells
{
    // The guards
    SPELL_ETERNAL_SLUMBER       = 140011,       // a watcher that is a statue still
    SPELL_LEAPING_RUSH          = 131942,
    SPELL_CRUSH_ARMOR           = 127157,
    SPELL_IMPALING_PULL         = 82742,
    SPELL_MORTAL_STRIKE         = 13737,
    SPELL_BATTLE_SHOUT          = 949303,
    SPELL_FROST_NOVA            = 949300,
    SPELL_ARCANE_BOLT           = 949301,
    SPELL_ARCANE_EXPLOSION      = 949302,
    SPELL_MIGHTY_STOMP          = 136855,
    SPELL_MIGHTY_CRASH          = 136844,
    SPELL_MIGHTY_CRASH_OF_HULK  = 949304,

    // The traps
    SPELL_FREEZE_ANIM           = 16245,
    SPELL_STONE_SMASH           = 139777,       // three seconds, 20 yards in front
    SPELL_LIGHTNING_GROUND      = 139804,       // a look, on the target of a pillar
    SPELL_LIGHTNING_SURGE       = 140469,       // the strike
    SPELL_SENTRY_BEAM           = 139810,       // a look, between totem and beam
    SPELL_SENTRY_BEAM_HIT       = 949305,
    SPELL_SPOTTED               = 138954,
    SPELL_SPEED                 = 132959,
    SPELL_RUNE_TRAP             = 139798,
    SPELL_CLOUD_TILE            = 139800
};

uint32 const TrapInterval = 250;
float const SameFloor = 4.0f;                   // the halls have balconies

// A living player within range of the place who stands on the same floor
Player* FindPlayer(Creature const* trap, Position const& where, float range)
{
    for (auto const& ref : trap->GetMap()->GetPlayers())
        if (Player* player = ref.GetSource())
            if (player->IsAlive() && !player->IsGameMaster() && player->GetExactDist2d(&where) < range
                && std::fabs(player->GetPositionZ() - where.GetPositionZ()) < SameFloor)
                return player;

    return nullptr;
}
}

// ---------------------------------------------------------------------------------------------------- the guards

namespace
{
enum class Aim : uint8
{
    Victim,
    FarVictim,                                  // too far away to be struck
    Self,
    AroundSelf                                  // when an enemy is near
};

struct GuardSpell
{
    uint32 Entry;
    uint32 Spell;
    Aim Target;
    Milliseconds First;
    Milliseconds Repeat;
};

GuardSpell const GuardSpells[] =
{
    { NPC_STONE_WATCHER,        SPELL_LEAPING_RUSH,         Aim::FarVictim,  500ms, 12s },
    { NPC_STONE_WATCHER,        SPELL_CRUSH_ARMOR,          Aim::Victim,     4s,    7s  },

    { NPC_ZANDALARI_VENOMBLADE, SPELL_IMPALING_PULL,        Aim::FarVictim,  500ms, 12s },
    { NPC_ZANDALARI_VENOMBLADE, SPELL_MORTAL_STRIKE,        Aim::Victim,     4s,    8s  },
    { NPC_ZANDALARI_VENOMBLADE, SPELL_BATTLE_SHOUT,         Aim::Self,       2s,    25s },

    { NPC_ZANDALARI_ARCWEAVER,  SPELL_ARCANE_BOLT,          Aim::Victim,     500ms, 5s  },
    { NPC_ZANDALARI_ARCWEAVER,  SPELL_FROST_NOVA,           Aim::AroundSelf, 4s,    16s },
    { NPC_ZANDALARI_ARCWEAVER,  SPELL_ARCANE_EXPLOSION,     Aim::AroundSelf, 6s,    8s  },

    { NPC_STONE_SENTRY,         SPELL_MIGHTY_STOMP,         Aim::AroundSelf, 5s,    16s },
    { NPC_STONE_SENTRY,         SPELL_MIGHTY_CRASH,         Aim::Victim,     10s,   16s },

    { NPC_GOD_HULK_GULKAN,      SPELL_MIGHTY_CRASH_OF_HULK, Aim::Victim,     5s,    12s },
    { NPC_GOD_HULK_GULKAN,      SPELL_MIGHTY_STOMP,         Aim::AroundSelf, 10s,   12s }
};

float const FarAway = 8.0f;
float const NearRange = 9.0f;
float const FarthestLeap = 30.0f;
float const WatcherWakes = 8.0f;
}

struct npc_tkc_guard : public ScriptedAI
{
    npc_tkc_guard(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _events.Reset();

        if (IsCorpseInTheHall())
            me->SetReactState(REACT_PASSIVE);
        else if (me->GetEntry() == NPC_STONE_WATCHER && !me->IsInEvadeMode())
            FallAsleep();
    }

    void JustReachedHome() override
    {
        if (me->GetEntry() == NPC_STONE_WATCHER)
            FallAsleep();
    }

    void MoveInLineOfSight(Unit* who) override
    {
        if (IsCorpseInTheHall())
            return;

        if (!_isAsleep)
            ScriptedAI::MoveInLineOfSight(who);
        else if (who->IsPlayer() && me->IsWithinDistInMap(who, WatcherWakes) && me->IsValidAttackTarget(who)
            && me->IsWithinLOSInMap(who))
            AttackStart(who);
    }

    void AttackStart(Unit* who) override
    {
        if (IsCorpseInTheHall())
            return;

        WakeUp();
        ScriptedAI::AttackStart(who);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        WakeUp();
        if (me->GetEntry() == NPC_GOD_HULK_GULKAN)
            DCPandaria::SayIfText(me, SAY_GULKAN_AGGRO);

        for (uint32 i = 0; i < std::size(GuardSpells); ++i)
            if (GuardSpells[i].Entry == me->GetEntry())
                _events.ScheduleEvent(i + 1, GuardSpells[i].First);
    }

    void JustDied(Unit* /*killer*/) override
    {
        if (me->GetEntry() == NPC_GOD_HULK_GULKAN)
            DCPandaria::SayIfText(me, SAY_GULKAN_DEATH);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 const eventId = _events.ExecuteEvent())
        {
            GuardSpell const& spell = GuardSpells[eventId - 1];
            bool const isCast = CastGuardSpell(spell);
            _events.ScheduleEvent(eventId, isCast ? spell.Repeat : 1s);
            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

private:
    // Two sentries lie dead between the burial troves.
    bool IsCorpseInTheHall() const { return me->HasUnitFlag(UNIT_FLAG_IMMUNE_TO_PC); }

    void FallAsleep()
    {
        _isAsleep = true;
        me->CastSpell(me, SPELL_ETERNAL_SLUMBER, true);
    }

    void WakeUp()
    {
        if (!_isAsleep)
            return;

        _isAsleep = false;
        me->RemoveAurasDueToSpell(SPELL_ETERNAL_SLUMBER);
    }

    bool CastGuardSpell(GuardSpell const& spell)
    {
        Unit* victim = me->GetVictim();
        if (!victim)
            return false;

        switch (spell.Target)
        {
            case Aim::Victim:
                return me->CastSpell(victim, spell.Spell, false) == SPELL_CAST_OK;
            case Aim::FarVictim:
                return !me->IsWithinDistInMap(victim, FarAway) && me->IsWithinDistInMap(victim, FarthestLeap)
                    && me->IsWithinLOSInMap(victim) && me->CastSpell(victim, spell.Spell, true) == SPELL_CAST_OK;
            case Aim::AroundSelf:
                return me->IsWithinDistInMap(victim, NearRange)
                    && me->CastSpell(me, spell.Spell, false) == SPELL_CAST_OK;
            case Aim::Self:
                return me->CastSpell(me, spell.Spell, false) == SPELL_CAST_OK;
            default:
                return false;
        }
    }

    EventMap _events;
    bool _isAsleep = false;
};

// ---------------------------------------------------------------------------------------------------- the traps

// Does not move, fights nobody and cannot be fought
struct TrapAI : public ScriptedAI
{
    TrapAI(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        _stepTime += diff;
        if (_stepTime < TrapInterval)
            return;

        uint32 const time = _stepTime;
        _stepTime = 0;
        if (_rest > time)
        {
            _rest -= time;
            return;
        }

        _rest = 0;
        UpdateTrap(time);
    }

protected:
    virtual void UpdateTrap(uint32 diff) = 0;

    void RestFor(uint32 time) { _rest = time; }

private:
    uint32 _stepTime = 0;
    uint32 _rest = 0;
};

// 70324 - Stone Sentinel
struct npc_tkc_stone_sentinel : public TrapAI
{
    npc_tkc_stone_sentinel(Creature* creature) : TrapAI(creature)
    {
        me->RemoveUnitFlag(UNIT_FLAG_PACIFIED);         // MoP's statue may not strike
    }

protected:
    void UpdateTrap(uint32 /*diff*/) override
    {
        if (_hasStruck)
        {
            _hasStruck = false;
            me->CastSpell(me, SPELL_FREEZE_ANIM, true);
            RestFor(BetweenStrikes);
            return;
        }

        if (!IsAnyoneInFront())
            return;

        _hasStruck = true;
        me->RemoveAurasDueToSpell(SPELL_FREEZE_ANIM);
        me->CastSpell(me, SPELL_STONE_SMASH, false);
        RestFor(StrikeTime);
    }

private:
    static constexpr float StrikeRange = 17.0f;         // the strike reaches 20
    static constexpr float StrikeArc = float(M_PI) / 2.0f;
    static constexpr uint32 StrikeTime = 4500;          // three seconds of them to step aside
    static constexpr uint32 BetweenStrikes = 4000;

    bool IsAnyoneInFront() const
    {
        for (auto const& ref : me->GetMap()->GetPlayers())
            if (Player* player = ref.GetSource())
                if (player->IsAlive() && !player->IsGameMaster() && me->GetExactDist2d(player) < StrikeRange
                    && std::fabs(player->GetPositionZ() - me->GetPositionZ()) < SameFloor
                    && me->HasInArc(StrikeArc, player))
                    return true;

        return false;
    }

    bool _hasStruck = false;
};

// 70409 - Lightning Pillar Master Bunny
struct npc_tkc_lightning_pillar : public TrapAI
{
    npc_tkc_lightning_pillar(Creature* creature) : TrapAI(creature) { }

protected:
    void UpdateTrap(uint32 diff) override
    {
        if (!FindPlayerNear())
            return;

        if (_ground.empty() && !FindGround())
        {
            RestFor(5 * IN_MILLISECONDS);
            return;
        }

        uint32 const time = uint32((uint64(GameTime::GetGameTimeMS().count()) + (_isSecond ? Cycle / 2 : 0)) % Cycle);
        if (time < Quiet)
        {
            _isLit = false;
            return;
        }

        if (!_isLit)
        {
            _isLit = true;
            _strikeTime = 0;
            Light(Cycle - time);
        }

        if (time < Quiet + Warning)
            return;

        if (_strikeTime > diff)
        {
            _strikeTime -= diff;
            return;
        }

        _strikeTime = IN_MILLISECONDS;
        Strike();
    }

private:
    static constexpr uint32 Quiet = 4500;
    static constexpr uint32 Warning = 1500;             // the ground is lit and does not hurt yet
    static constexpr uint32 Cycle = 10000;
    static constexpr float PlayerRange = 60.0f;
    static constexpr float GroundRange = 40.0f;
    static constexpr float BurnRange = 3.5f;
    static constexpr float PairRange = 60.0f;           // from one side of a hall to the other
    static constexpr float AllPillars = 100.0f;

    // The pillar hangs above the hall.
    bool FindPlayerNear() const
    {
        for (auto const& ref : me->GetMap()->GetPlayers())
            if (Player* player = ref.GetSource())
                if (player->IsAlive() && me->GetExactDist2d(player) < PlayerRange)
                    return true;

        return false;
    }

    // The targets that are nearer to this pillar than to another one
    bool FindGround()
    {
        std::list<Creature*> pillars;
        me->GetCreatureListWithEntryInGrid(pillars, NPC_LIGHTNING_PILLAR, AllPillars);
        _isSecond = std::any_of(pillars.begin(), pillars.end(), [this](Creature* other)
        {
            return other->GetSpawnId() < me->GetSpawnId() && me->GetExactDist2d(other) < PairRange;
        });

        std::list<Creature*> targets;
        me->GetCreatureListWithEntryInGrid(targets, NPC_LIGHTNING_PILLAR_TARGET, GroundRange);
        for (Creature* target : targets)
        {
            float const distance = target->GetExactDist2d(me);
            if (std::none_of(pillars.begin(), pillars.end(),
                [target, distance](Creature* other) { return target->GetExactDist2d(other) < distance; }))
                _ground.push_back(target->GetGUID());
        }

        return !_ground.empty();
    }

    void Light(uint32 time)
    {
        for (ObjectGuid const& guid : _ground)
        {
            Creature* target = me->GetMap()->GetCreature(guid);
            if (!target)
                continue;

            target->CastSpell(target, SPELL_LIGHTNING_GROUND, true);
            if (Aura* aura = target->GetAura(SPELL_LIGHTNING_GROUND))
            {
                aura->SetMaxDuration(int32(time));
                aura->SetDuration(int32(time));
            }
        }
    }

    void Strike()
    {
        for (auto const& ref : me->GetMap()->GetPlayers())
        {
            Player* player = ref.GetSource();
            if (!player || !player->IsAlive() || player->IsGameMaster())
                continue;

            bool const isBurning = std::any_of(_ground.begin(), _ground.end(), [this, player](ObjectGuid const& guid)
            {
                Creature* target = me->GetMap()->GetCreature(guid);
                return target && target->GetExactDist2d(player) < BurnRange
                    && std::fabs(target->GetPositionZ() - player->GetPositionZ()) < SameFloor;
            });
            if (isBurning)
                me->CastSpell(player, SPELL_LIGHTNING_SURGE, true);
        }
    }

    GuidVector _ground;
    bool _isSecond = false;                             // of a pair: burns when the other one rests
    bool _isLit = false;
    uint32 _strikeTime = 0;
};

// 70413 - Sentry Totem
struct npc_tkc_sentry_totem : public TrapAI
{
    npc_tkc_sentry_totem(Creature* creature) : TrapAI(creature) { }

protected:
    void UpdateTrap(uint32 /*diff*/) override
    {
        Creature* beam = me->GetMap()->GetCreature(_beam);
        if (!beam)
        {
            if (!me->SelectNearestPlayer(PlayerRange))
                return;

            SendBeam();
            RestFor(IN_MILLISECONDS);
            return;
        }

        if (Player* player = FindPlayer(me, beam->GetPosition(), BeamRange))
        {
            me->CastSpell(player, SPELL_SPOTTED, true);
            me->CastSpell(player, SPELL_SENTRY_BEAM_HIT, true);
            CallGuards(player);
            RestFor(AfterStrike);
        }
    }

private:
    static constexpr float PlayerRange = 90.0f;
    static constexpr float CircleRange = 8.0f;
    static constexpr float BeamRange = 2.0f;
    static constexpr float BeamSpeed = 4.5f;            // eleven seconds for a circle
    static constexpr float GuardRange = 45.0f;
    static constexpr uint32 AfterStrike = 8000;

    // It flies, so the edge of the floor does not stop it.
    void SendBeam()
    {
        Position start = me->GetPosition();
        start.m_positionX += CircleRange;
        TempSummon* beam = me->SummonCreature(NPC_SENTRY_BEAM, start);
        if (!beam)
            return;

        _beam = beam->GetGUID();
        beam->SetReactState(REACT_PASSIVE);
        beam->GetMotionMaster()->MoveCirclePath(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ(), CircleRange,
            me->GetSpawnId() % 2 == 0, 12, FORCED_MOVEMENT_FLY, BeamSpeed);

        me->SetGuidValue(UNIT_FIELD_CHANNEL_OBJECT, _beam);
        me->SetUInt32Value(UNIT_CHANNEL_SPELL, SPELL_SENTRY_BEAM);
    }

    void CallGuards(Player* player)
    {
        std::list<Creature*> guards;
        me->GetCreatureListWithEntryInGrid(guards, { NPC_STONE_WATCHER, NPC_ZANDALARI_VENOMBLADE,
            NPC_ZANDALARI_ARCWEAVER, NPC_ASHEN_WEAVER }, GuardRange);
        for (Creature* guard : guards)
            if (guard->IsAlive() && guard->IsAIEnabled && !guard->IsInCombat()
                && std::fabs(guard->GetPositionZ() - player->GetPositionZ()) < SameFloor)
                guard->AI()->AttackStart(player);
    }

    ObjectGuid _beam;
};

// 70330, 70331, 70405, 70406 - what lies in the floor
struct npc_tkc_floor_trap : public TrapAI
{
    npc_tkc_floor_trap(Creature* creature) : TrapAI(creature) { }

protected:
    void UpdateTrap(uint32 /*diff*/) override
    {
        switch (me->GetEntry())
        {
            case NPC_SPEED_RUNE:
                if (Player* player = FindPlayer(me, me->GetPosition(), 2.5f))
                {
                    player->CastSpell(player, SPELL_SPEED, true);
                    RestFor(3 * IN_MILLISECONDS);
                }
                break;
            case NPC_STASIS_RUNE:
                if (FindPlayer(me, me->GetPosition(), 2.0f))
                {
                    me->CastSpell(me, SPELL_RUNE_TRAP, true);
                    RestFor(12 * IN_MILLISECONDS);
                }
                break;
            case NPC_CLOUD_TILE:
                if (FindPlayer(me, me->GetPosition(), 3.0f))
                {
                    me->CastSpell(me, SPELL_CLOUD_TILE, true);
                    RestFor(4 * IN_MILLISECONDS);
                }
                break;
            case NPC_LIGHTNING_TILE:
                if (Player* player = FindPlayer(me, me->GetPosition(), 3.0f))
                {
                    me->CastSpell(player, SPELL_LIGHTNING_SURGE, true);
                    RestFor(2 * IN_MILLISECONDS);
                }
                break;
            default:
                break;
        }
    }
};
}

void AddSC_troves_of_the_thunder_king()
{
    using namespace ThunderKingTroves;

    RegisterTKCCreatureAI(npc_tkc_guard);
    RegisterTKCCreatureAI(npc_tkc_stone_sentinel);
    RegisterTKCCreatureAI(npc_tkc_lightning_pillar);
    RegisterTKCCreatureAI(npc_tkc_sentry_totem);
    RegisterTKCCreatureAI(npc_tkc_floor_trap);
}
