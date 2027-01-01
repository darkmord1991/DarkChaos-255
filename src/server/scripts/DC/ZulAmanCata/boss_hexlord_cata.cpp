/*
 * This file is part of the AzerothCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

// Hex Lord Malacrass: he takes the soul of a player and fights with the powers of that class. Two of eight companions
// stand beside him; which ones it is stays the same for one instance.
// Abilities and times follow TrinityCore's master branch (GPL version 2 or later).

#include "CreatureScript.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "PassiveAI.h"
#include "Player.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "TemporarySummon.h"
#include "zulaman_cata.h"

namespace ZulAmanCata::Hexlord
{
enum Texts
{
    SAY_AGGRO               = 0,
    SAY_SLAY                = 1,
    SAY_SPIRIT_BOLTS        = 2,
    SAY_SIPHON_SOUL         = 3,
    SAY_COMPANION_DIES      = 4,
    SAY_DEATH               = 5
};

enum Events
{
    EVENT_SPIRIT_BOLTS      = 1,
    EVENT_SIPHON_SOUL,
    EVENT_SOUL_ENDS,
    EVENT_DRAIN_POWER,
    EVENT_LEAP_LANDS,
    EVENT_FIRE_NOVA,
    EVENT_WORM_MOVES,

    // From here on: this number plus the line of the ability table
    EVENT_ABILITY           = 100
};

enum EventGroups
{
    GROUP_SOUL              = 1
};

enum class Aim : uint8
{
    Self,
    Victim,
    Random,
    RandomClose,        // within ten yards, else the victim
    RandomWithout,      // somebody who does not have it yet
    HurtFriend,
    Friend,             // the Hex Lord or the caster himself
    FarCompanion,
    Leap,
    Totem,
    Worms
};

struct Ability
{
    uint32 owner;       // class of the player, or entry of the companion
    uint32 spell;
    Aim aim;
    Milliseconds firstMin;
    Milliseconds firstMax;
    Milliseconds againMin;
    Milliseconds againMax;
};

Ability const soulAbilities[] =
{
    { CLASS_WARRIOR,        SPELL_ZA_WR_MORTAL_STRIKE,       Aim::Victim,        10s, 15s, 10s, 15s },
    { CLASS_WARRIOR,        SPELL_ZA_WR_HEROIC_LEAP_LAND,    Aim::Leap,           5s, 10s, 15s, 20s },
    { CLASS_WARRIOR,        SPELL_ZA_WR_SPELL_REFLECT,       Aim::Self,          10s, 10s, 12s, 15s },

    { CLASS_PALADIN,        SPELL_ZA_PA_CONSECRATION,        Aim::Self,           5s, 10s, 20s, 25s },
    { CLASS_PALADIN,        SPELL_ZA_PA_AVENGING_WRATH,      Aim::Self,           5s, 10s, 15s, 20s },
    { CLASS_PALADIN,        SPELL_ZA_PA_HOLY_LIGHT,          Aim::HurtFriend,    10s, 15s, 10s, 15s },

    { CLASS_HUNTER,         SPELL_ZA_HU_EXPLOSIVE_TRAP,      Aim::Self,           5s, 15s, 15s, 20s },
    { CLASS_HUNTER,         SPELL_ZA_HU_FREEZING_TRAP,       Aim::Self,          10s, 15s, 10s, 20s },
    { CLASS_HUNTER,         SPELL_ZA_HU_SNAKE_TRAP,          Aim::Self,          10s, 15s, 10s, 20s },

    { CLASS_ROGUE,          SPELL_ZA_RO_SMOKE_BOMB,          Aim::RandomClose,    5s, 10s, 15s, 20s },
    { CLASS_ROGUE,          SPELL_ZA_RO_WOUND_POISON,        Aim::Victim,         1s,  5s,  2s,  5s },
    { CLASS_ROGUE,          SPELL_ZA_RO_SLICE_AND_DICE,      Aim::Self,           1s,  1s, 40s, 40s },

    { CLASS_PRIEST,         SPELL_ZA_PR_FLASH_HEAL,          Aim::Self,          10s, 15s, 10s, 15s },
    { CLASS_PRIEST,         SPELL_ZA_PR_PSYCHIC_SCREAM,      Aim::Self,          10s, 15s, 15s, 20s },
    { CLASS_PRIEST,         SPELL_ZA_PR_LEAP_OF_FAITH,       Aim::FarCompanion,   5s, 20s, 30s, 30s },
    { CLASS_PRIEST,         SPELL_ZA_PR_SHADOW_WORD_PAIN,    Aim::Random,         3s,  4s, 10s, 15s },

    { CLASS_DEATH_KNIGHT,   SPELL_ZA_DK_PLAGUE_STRIKE,       Aim::Victim,         5s, 10s, 10s, 15s },
    { CLASS_DEATH_KNIGHT,   SPELL_ZA_DK_DEATH_AND_DECAY,     Aim::Random,        10s, 15s, 15s, 20s },
    { CLASS_DEATH_KNIGHT,   SPELL_ZA_DK_BLOOD_WORM_BURST,    Aim::Worms,         10s, 15s, 15s, 20s },

    { CLASS_SHAMAN,         SPELL_ZA_SH_CHAIN_LIGHTNING,     Aim::Random,        10s, 15s, 10s, 15s },
    { CLASS_SHAMAN,         SPELL_ZA_SH_FIRE_NOVA,           Aim::Totem,         10s, 15s, 15s, 20s },
    { CLASS_SHAMAN,         SPELL_ZA_SH_HEALING_WAVE,        Aim::Self,          10s, 15s, 10s, 15s },

    { CLASS_MAGE,           SPELL_ZA_MG_FROST_NOVA,          Aim::Self,          10s, 15s, 15s, 20s },
    { CLASS_MAGE,           SPELL_ZA_MG_ICE_LANCE,           Aim::Random,         5s, 10s,  5s, 10s },
    { CLASS_MAGE,           SPELL_ZA_MG_FROSTBOLT,           Aim::Random,         5s, 10s,  5s, 10s },

    { CLASS_WARLOCK,        SPELL_ZA_WL_BANE_OF_DOOM,        Aim::RandomWithout, 10s, 15s, 10s, 15s },
    { CLASS_WARLOCK,        SPELL_ZA_WL_RAIN_OF_FIRE,        Aim::Random,         5s, 10s, 10s, 15s },
    { CLASS_WARLOCK,        SPELL_ZA_WL_UNSTABLE_AFFLICTION, Aim::RandomWithout,  5s, 10s,  5s, 10s },

    { CLASS_DRUID,          SPELL_ZA_DR_TYPHOON,             Aim::Victim,         1s,  1s, 40s, 40s },
    { CLASS_DRUID,          SPELL_ZA_DR_LIFEBLOOM,           Aim::Self,          10s, 15s, 10s, 15s },
    { CLASS_DRUID,          SPELL_ZA_DR_MOONFIRE,            Aim::Random,         3s,  4s,  4s,  6s }
};

Ability const companionAbilities[] =
{
    { NPC_ZA_ALYSON_ANTILLE, SPELL_ZA_FLASH_HEAL,            Aim::HurtFriend,     3s,  5s,  7s, 10s },
    { NPC_ZA_ALYSON_ANTILLE, SPELL_ZA_DISPEL_MAGIC,          Aim::Random,         5s, 10s, 10s, 15s },
    { NPC_ZA_ALYSON_ANTILLE, SPELL_ZA_ARCANE_TORRENT,        Aim::Self,          10s, 20s, 10s, 20s },
    { NPC_ZA_THURG,          SPELL_ZA_CLEAVE,                Aim::Victim,         5s, 10s, 10s, 15s },
    { NPC_ZA_THURG,          SPELL_ZA_BLOODLUST,             Aim::Friend,         8s, 12s, 20s, 25s },
    { NPC_ZA_SLITHER,        SPELL_ZA_VENOM_SPIT,            Aim::Random,         2s,  5s,  5s, 10s },
    { NPC_ZA_LORD_RAADAN,    SPELL_ZA_FLAME_BREATH_RAADAN,   Aim::Victim,         5s, 10s, 10s, 15s },
    { NPC_ZA_LORD_RAADAN,    SPELL_ZA_THUNDERCLAP,           Aim::Self,           2s,  5s, 10s, 15s },
    { NPC_ZA_GAZAKROTH,      SPELL_ZA_FIREBOLT,              Aim::Victim,         1s,  1s,  1200ms, 1200ms },
    { NPC_ZA_FENSTALKER,     SPELL_ZA_VOLATILE_INFECTION,    Aim::RandomWithout,  5s, 10s, 15s, 20s },
    { NPC_ZA_DARKHEART,      SPELL_ZA_PSYCHIC_WAIL,          Aim::Self,           5s, 10s, 15s, 20s },
    { NPC_ZA_KORAGG,         SPELL_ZA_MIGHTY_BLOW,           Aim::Victim,         5s, 10s, 10s, 15s },
    { NPC_ZA_KORAGG,         SPELL_ZA_COLD_STARE,            Aim::Random,        10s, 15s, 15s, 20s }
};

struct CompanionSlot
{
    uint32 persistent;
    uint32 entries[4];
    Position place;
};

CompanionSlot const companionSlots[] =
{
    {
        PERSIST_ZA_COMPANION_A,
        { NPC_ZA_ALYSON_ANTILLE, NPC_ZA_THURG, NPC_ZA_SLITHER, NPC_ZA_LORD_RAADAN },
        { 125.58f, 923.153f, 33.9725f, 1.588f }
    },
    {
        PERSIST_ZA_COMPANION_B,
        { NPC_ZA_GAZAKROTH, NPC_ZA_FENSTALKER, NPC_ZA_DARKHEART, NPC_ZA_KORAGG },
        { 109.309f, 923.05f, 33.9726f, 1.553f }
    }
};

// Plans all abilities of one owner; with a group they can be taken back at once
template <std::size_t N>
void PlanAbilities(EventMap& events, Ability const (&table)[N], uint32 owner, uint32 group)
{
    for (std::size_t line = 0; line < N; ++line)
        if (table[line].owner == owner)
            events.ScheduleEvent(EVENT_ABILITY + uint32(line), table[line].firstMin, table[line].firstMax, group);
}

Unit* FindTarget(ScriptedAI* ai, Ability const& ability)
{
    switch (ability.aim)
    {
        case Aim::Self:
            return ai->me;
        case Aim::Victim:
            return ai->me->GetVictim();
        case Aim::RandomClose:
            if (Unit* target = ai->SelectTarget(SelectTargetMethod::Random, 0, 10.0f, true))
                return target;
            return ai->me->GetVictim();
        case Aim::RandomWithout:
            return ai->SelectTarget(SelectTargetMethod::Random, 0, [ai, &ability](Unit const* unit)
            {
                return unit->IsPlayer() && unit->IsWithinDist(ai->me, 40.0f) && !HasDifficultyAura(unit, ability.spell);
            });
        case Aim::HurtFriend:
            return ai->DoSelectLowestHpFriendly(40.0f);
        case Aim::Random:
        case Aim::Leap:
            return ai->SelectTarget(SelectTargetMethod::Random, 0, 40.0f, true);
        default:
            return nullptr;
    }
}

struct boss_hexlord_za826 : public ZaBossAI
{
    boss_hexlord_za826(Creature* creature) : ZaBossAI(creature, DATA_ZA_HEXLORD, SAY_SLAY, SAY_DEATH)
    {
        _idle.Schedule(1s, [this](TaskContext context)
        {
            CallCompanions();
            context.Repeat(3s);
        });
    }

    void JustEngagedWith(Unit* who) override
    {
        if (!StartEncounter(who))
            return;

        Talk(SAY_AGGRO);
        events.ScheduleEvent(EVENT_SPIRIT_BOLTS, 30s);
        events.ScheduleEvent(EVENT_SIPHON_SOUL, 40s);
        ScheduleHealthCheckEvent(80, [this]
        {
            events.ScheduleEvent(EVENT_DRAIN_POWER, 1ms);
        });

        CallCompanions();
        for (ObjectGuid const& guid : _companionGUIDs)
            if (Creature* companion = ObjectAccessor::GetCreature(*me, guid))
                if (companion->IsAlive() && !companion->IsInCombat())
                    companion->AI()->DoZoneInCombat();
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_ZA_COMPANION_DIED && me->IsAlive() && me->IsEngaged())
            Talk(SAY_COMPANION_DIES);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_SPIRIT_BOLTS:
                Talk(SAY_SPIRIT_BOLTS);
                DoCastSelf(SPELL_ZA_SPIRIT_BOLTS);
                events.Repeat(36s, 40s);
                break;
            case EVENT_SIPHON_SOUL:
                SiphonSoul();
                events.Repeat(60s);
                break;
            case EVENT_SOUL_ENDS:
                events.CancelEventGroup(GROUP_SOUL);
                break;
            case EVENT_DRAIN_POWER:
                DoCastSelf(SPELL_ZA_DRAIN_POWER, true);
                events.Repeat(30s);
                break;
            case EVENT_LEAP_LANDS:
                me->CastSpell(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ(),
                    SPELL_ZA_WR_HEROIC_LEAP_LAND, true);
                break;
            default:
                if (eventId >= EVENT_ABILITY && eventId < EVENT_ABILITY + std::size(soulAbilities))
                {
                    Ability const& ability = soulAbilities[eventId - EVENT_ABILITY];
                    events.Repeat(ability.againMin, ability.againMax);
                    UseSoulAbility(ability);
                }
                break;
        }
    }

    void UpdateAI(uint32 diff) override
    {
        if (!me->IsEngaged() && !me->IsInEvadeMode())
            _idle.Update(diff);

        ZaBossAI::UpdateAI(diff);
    }

private:
    // One of four for each side. The choice is made once and saved, and after a lost fight the dead ones come back.
    void CallCompanions()
    {
        if (!me->IsAlive())
            return;

        for (std::size_t i = 0; i < std::size(companionSlots); ++i)
        {
            CompanionSlot const& slot = companionSlots[i];
            if (Creature* companion = ObjectAccessor::GetCreature(*me, _companionGUIDs[i]))
            {
                if (companion->IsAlive() || me->IsEngaged())
                    continue;

                companion->DespawnOrUnsummon();
            }

            uint32 entry = instance->GetPersistentData(slot.persistent);
            if (std::find(std::begin(slot.entries), std::end(slot.entries), entry) == std::end(slot.entries))
            {
                entry = slot.entries[urand(0, uint32(std::size(slot.entries)) - 1)];
                instance->StorePersistentData(slot.persistent, entry);
            }

            if (Creature* companion = me->SummonCreature(entry, slot.place, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 60000))
                _companionGUIDs[i] = companion->GetGUID();
        }
    }

    // The soul of a random player: for half a minute he fights with the powers of that class
    void SiphonSoul()
    {
        Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 100.0f, true);
        if (!target)
            return;

        Talk(SAY_SIPHON_SOUL);
        DoCast(target, SPELL_ZA_SIPHON_SOUL, true);
        events.CancelEventGroup(GROUP_SOUL);
        PlanAbilities(events, soulAbilities, target->getClass(), GROUP_SOUL);
        events.RescheduleEvent(EVENT_SOUL_ENDS, 30s);
    }

    void UseSoulAbility(Ability const& ability)
    {
        switch (ability.aim)
        {
            case Aim::Leap:
                if (Unit* target = FindTarget(this, ability))
                {
                    me->GetMotionMaster()->MoveJump(target->GetPositionX(), target->GetPositionY(),
                        target->GetPositionZ(), 30.0f, 10.0f);
                    events.ScheduleEvent(EVENT_LEAP_LANDS, 1500ms);
                }
                break;
            case Aim::Totem:
                me->SummonCreature(NPC_ZA_FIRE_NOVA_TOTEM, me->GetNearPosition(4.0f, frand(0.0f, 2.0f * float(M_PI))),
                    TEMPSUMMON_TIMED_OR_DEAD_DESPAWN, 12000);
                break;
            case Aim::Worms:
                CallWorms();
                break;
            case Aim::FarCompanion:
                PullCompanion(ability.spell);
                break;
            default:
                if (Unit* target = FindTarget(this, ability))
                    DoCast(target, ability.spell);
                break;
        }
    }

    // The worms crawl out from under the players and heal him if they reach him
    void CallWorms()
    {
        uint32 const count = DUNGEON_MODE(3u, 5u);
        for (uint32 i = 0; i < count; ++i)
            if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 40.0f, true))
                me->SummonCreature(NPC_ZA_BLOOD_WORM, target->GetRandomNearPosition(4.0f),
                    TEMPSUMMON_TIMED_OR_CORPSE_DESPAWN, 30000);
    }

    // The companion who is farthest away jumps to his side
    void PullCompanion(uint32 spellId)
    {
        Creature* farthest = nullptr;
        for (ObjectGuid const& guid : _companionGUIDs)
            if (Creature* companion = ObjectAccessor::GetCreature(*me, guid))
                if (companion->IsAlive() && companion->GetExactDist(me) > 8.0f &&
                    (!farthest || companion->GetExactDist(me) > farthest->GetExactDist(me)))
                    farthest = companion;

        if (farthest)
            farthest->CastSpell(me, spellId, true);
    }

    TaskScheduler _idle;
    ObjectGuid _companionGUIDs[2];
};

// 7424240 to 7424247 - the eight companions
struct npc_hexlord_companion_za826 : public ScriptedAI
{
    npc_hexlord_companion_za826(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        events.Reset();
        if (me->GetEntry() == NPC_ZA_SLITHER)
            DoCastSelf(SPELL_ZA_DEADLY_POISON, true);
    }

    void JustEngagedWith(Unit* who) override
    {
        PlanAbilities(events, companionAbilities, me->GetEntry(), 0);
        if (Creature* hexlord = GetHexlord())
            if (hexlord->IsAlive() && !hexlord->IsInCombat())
                hexlord->AI()->AttackStart(who);
    }

    void JustDied(Unit* /*killer*/) override
    {
        if (Creature* hexlord = GetHexlord())
            hexlord->AI()->DoAction(ACTION_ZA_COMPANION_DIED);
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
            if (eventId >= EVENT_ABILITY && eventId < EVENT_ABILITY + std::size(companionAbilities))
            {
                Ability const& ability = companionAbilities[eventId - EVENT_ABILITY];
                events.Repeat(ability.againMin, ability.againMax);

                Unit* target = ability.aim == Aim::Friend ? FindFriend(ability.spell) : FindTarget(this, ability);
                if (target)
                    DoCast(target, ability.spell);
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

private:
    [[nodiscard]] Creature* GetHexlord() const
    {
        InstanceScript* instance = me->GetInstanceScript();
        return instance ? instance->GetCreature(DATA_ZA_HEXLORD) : nullptr;
    }

    Unit* FindFriend(uint32 spellId)
    {
        if (Creature* hexlord = GetHexlord())
            if (hexlord->IsAlive() && !hexlord->HasAura(spellId) && hexlord->IsWithinDist(me, 40.0f))
                return hexlord;

        return me;
    }
};

// 7424320 - Fire Nova Totem: whoever does not break it in time burns
struct npc_hexlord_fire_nova_totem_za826 : public ScriptedAI
{
    npc_hexlord_fire_nova_totem_za826(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetControlled(true, UNIT_STATE_ROOT);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoZoneInCombat();
        events.ScheduleEvent(EVENT_FIRE_NOVA, 5s);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);
        if (events.ExecuteEvent() == EVENT_FIRE_NOVA)
        {
            DoCastSelf(SPELL_ZA_SH_FIRE_NOVA, true);
            me->DespawnOrUnsummon(1s);
        }
    }
};

// 7452827 - Blood Worm
struct npc_hexlord_blood_worm_za826 : public ScriptedAI
{
    npc_hexlord_blood_worm_za826(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoZoneInCombat();
        me->SetWalk(true);
        events.ScheduleEvent(EVENT_WORM_MOVES, 1s);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);
        if (events.ExecuteEvent() != EVENT_WORM_MOVES)
            return;

        InstanceScript* instance = me->GetInstanceScript();
        Creature* hexlord = instance ? instance->GetCreature(DATA_ZA_HEXLORD) : nullptr;
        if (!hexlord || !hexlord->IsAlive())
        {
            me->DespawnOrUnsummon();
            return;
        }

        if (me->IsWithinMeleeRange(hexlord))
        {
            me->GetMotionMaster()->Clear();
            DoCastSelf(SPELL_ZA_DK_BLOOD_WORM_BURST, true);
            me->DespawnOrUnsummon(2s);
            return;
        }

        me->GetMotionMaster()->MovePoint(0, hexlord->GetPosition(), FORCED_MOVEMENT_WALK);
        events.ScheduleEvent(EVENT_WORM_MOVES, 1s);
    }
};

// 483421 - Lifebloom: blooms when it ends or is dispelled
class spell_hexlord_lifebloom_za826 : public AuraScript
{
    PrepareAuraScript(spell_hexlord_lifebloom_za826);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_ZA_DR_LIFEBLOOM_HEAL });
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        AuraRemoveMode const mode = GetTargetApplication()->GetRemoveMode();
        if (mode == AURA_REMOVE_BY_EXPIRE || mode == AURA_REMOVE_BY_ENEMY_SPELL)
            GetTarget()->CastSpell(GetTarget(), SPELL_ZA_DR_LIFEBLOOM_HEAL, true);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_hexlord_lifebloom_za826::HandleRemove, EFFECT_0,
            SPELL_AURA_PERIODIC_HEAL, AURA_EFFECT_HANDLE_REAL);
    }
};

// 483522 - Unstable Affliction: hurts and silences the one who dispels it
class spell_hexlord_unstable_affliction_za826 : public AuraScript
{
    PrepareAuraScript(spell_hexlord_unstable_affliction_za826);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_ZA_WL_UNSTABLE_DISPEL });
    }

    void HandleDispel(DispelInfo* dispelInfo)
    {
        if (Unit* caster = GetCaster())
            if (Unit* dispeller = dispelInfo->GetDispeller()->ToUnit())
                caster->CastSpell(dispeller, SPELL_ZA_WL_UNSTABLE_DISPEL, true, nullptr, GetEffect(EFFECT_0));
    }

    void Register() override
    {
        AfterDispel += AuraDispelFn(spell_hexlord_unstable_affliction_za826::HandleDispel);
    }
};
}

void AddSC_boss_hexlord_za826()
{
    using namespace ZulAmanCata;
    using namespace ZulAmanCata::Hexlord;

    RegisterZulAmanCataCreatureAI(boss_hexlord_za826);
    RegisterZulAmanCataCreatureAI(npc_hexlord_companion_za826);
    RegisterZulAmanCataCreatureAI(npc_hexlord_fire_nova_totem_za826);
    RegisterZulAmanCataCreatureAI(npc_hexlord_blood_worm_za826);
    RegisterSpellScript(spell_hexlord_lifebloom_za826);
    RegisterSpellScript(spell_hexlord_unstable_affliction_za826);
}
