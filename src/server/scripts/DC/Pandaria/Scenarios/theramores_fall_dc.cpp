/*
 * Theramore's Fall: the fighters both sides of the scenario share (maps 999 and 1000).
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8 (fall_of_theramore_alliance.cpp and fall_of_theramore_horde.cpp of
 * src/server/scripts/Pandaria/Scenarios at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   FighterAI, EncounterAI         what every fighter of both sides does; its spells are rows of a table
 *   FallInstance                   what the instance scripts of both sides need
 *   npc_tf_storm_caller            creatures 64900 (Gash'nul) and 58777 (Baldruc)
 *   npc_tf_storm_totem             creature 59604
 *   npc_tf_war_engine              creatures 64479 (Gatecrusher) and 58787 (Big Bessa)
 *   npc_tf_cannon_target           creature 59566
 *
 * DC deltas vs LoA:
 *   * One table instead of a script for every kind of soldier. The spells are LoA's; the amounts are this server's.
 *   * Marksmen and casters stand back.
 *   * The storm totem drops where a player stands, not where its caster stands, and lives for 12 seconds.
 *   * The war engine goes for one player after the other and shoots at a mark on the ground. MoP turns the whole
 *     engine, and whoever stands in front of it is hit.
 *   * Not here: fel armor, earth shield, earthbind totem, arcane haste, the captain's water elemental.
 */

#include "theramores_fall_dc.h"
#include "../pandaria_script_helpers.h"
#include "Creature.h"
#include "GameObject.h"
#include "InstanceScript.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellInfo.h"
#include "TemporarySummon.h"
#include <algorithm>
#include <cmath>

namespace TheramoresFall
{
namespace
{
float const CastRange = 30.0f;
float const NextToIt = 8.0f;
}

// ------------------------------------------------------------------------------------------------ what they share

Fighter const* FindFighter(std::vector<Fighter> const& fighters, Creature const* creature)
{
    auto const itr = std::ranges::find(fighters, creature->GetEntry(), &Fighter::Entry);
    return itr != fighters.end() ? &*itr : nullptr;
}

FighterAI::FighterAI(Creature* creature, Fighter const* fighter) : ScriptedAI(creature), _fighter(fighter) { }

void FighterAI::Reset()
{
    _events.Reset();
}

void FighterAI::JustEngagedWith(Unit* /*who*/)
{
    if (!_fighter)
        return;

    for (uint32 i = 0; i < _fighter->Spells.size(); ++i)
        _events.ScheduleEvent(i + 1, _fighter->Spells[i].First, _fighter->Spells[i].First + 2s);
}

void FighterAI::AttackStart(Unit* who)
{
    if (_fighter && _fighter->Range > 0.0f)
        AttackStartCaster(who, _fighter->Range);
    else
        ScriptedAI::AttackStart(who);
}

void FighterAI::UpdateAI(uint32 diff)
{
    if (!UpdateVictim())
        return;

    _events.Update(diff);
    if (me->HasUnitState(UNIT_STATE_CASTING))
        return;

    while (uint32 const eventId = _events.ExecuteEvent())
    {
        if (eventId < FIRST_OWN_EVENT)
            CastNext(eventId - 1);
        else
            ExecuteEvent(eventId);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;
    }

    DoMeleeAttackIfReady();
}

Unit* FighterAI::SomebodyElse(float range)
{
    Unit* target = SelectTarget(SelectTargetMethod::Random, 0, range, true, false);
    return target ? target : me->GetVictim();
}

void FighterAI::CastNext(uint32 index)
{
    FighterSpell const& next = _fighter->Spells[index];
    if (Unit* target = FindTarget(next.Target))
        DoCast(target, next.Spell);

    _events.ScheduleEvent(index + 1, next.MinPause, next.MaxPause);
}

Unit* FighterAI::FindTarget(Aim aim)
{
    switch (aim)
    {
        case Aim::Victim:
            return me->GetVictim();
        case Aim::Somebody:
            return SomebodyElse(CastRange);
        case Aim::Around:
            return SelectTarget(SelectTargetMethod::Random, 0, NextToIt) ? me : nullptr;
        case Aim::Itself:
            return me;
        case Aim::Wounded:
            return DoSelectLowestHpFriendly(CastRange, me->GetMaxHealth() / 5);
        case Aim::Friend:
        {
            Unit* wounded = DoSelectLowestHpFriendly(CastRange);
            return wounded ? wounded : me;
        }
        default:
            return nullptr;
    }
}

EncounterAI::EncounterAI(Creature* creature, uint32 encounter, Fighter const* fighter) : FighterAI(creature, fighter),
    _instance(creature->GetInstanceScript()), _summons(creature), _encounter(encounter) { }

void EncounterAI::JustEngagedWith(Unit* who)
{
    FighterAI::JustEngagedWith(who);
    me->setActive(true);
    SetState(IN_PROGRESS);
    if (_instance)
        _instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
}

void EncounterAI::EnterEvadeMode(EvadeReason why)
{
    FighterAI::EnterEvadeMode(why);
    if (!me->IsAlive())
        return;

    _summons.DespawnAll();
    SetState(NOT_STARTED);
    if (_instance)
        _instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
}

void EncounterAI::JustDied(Unit* /*killer*/)
{
    _events.Reset();
    _summons.DespawnAll();
    SetState(DONE);
    if (_instance)
        _instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
}

void EncounterAI::JustSummoned(Creature* summon)
{
    _summons.Summon(summon);
}

void EncounterAI::SetState(EncounterState state)
{
    if (_instance && _instance->GetBossState(_encounter) != DONE)
        _instance->SetBossState(_encounter, state);
}

// ------------------------------------------------------------------------------------------------ the instance scripts

bool FallInstance::IsAlive(ObjectGuid const& guid) const
{
    Creature const* creature = instance->GetCreature(guid);
    return creature && creature->IsAlive();
}

bool FallInstance::IsAnyAlive(GuidVector const& creatures) const
{
    return std::ranges::any_of(creatures, [this](ObjectGuid const& guid) { return IsAlive(guid); });
}

std::vector<Position> FallInstance::GetPlacesOfLiving(GuidVector const& creatures) const
{
    std::vector<Position> places;
    for (ObjectGuid const& guid : creatures)
        if (Creature const* creature = instance->GetCreature(guid))
            if (creature->IsAlive())
                places.push_back(creature->GetPosition());

    return places;
}

Creature* FallInstance::FindNear(GuidVector const& creatures, Position const& where, float range) const
{
    for (ObjectGuid const& guid : creatures)
        if (Creature* creature = instance->GetCreature(guid))
            if (creature->GetExactDist2d(&where) < range)
                return creature;

    return nullptr;
}

Player* FallInstance::FindNearestPlayer(Position const& where, float range) const
{
    Player* nearest = nullptr;
    for (auto const& ref : instance->GetPlayers())
        if (Player* player = ref.GetSource())
            if (player->IsAlive() && !player->IsGameMaster() && player->GetExactDist(&where) < range)
            {
                nearest = player;
                range = player->GetExactDist(&where);
            }

    return nearest;
}

void FallInstance::Say(uint32 dataType, uint8 text, Milliseconds delay)
{
    DCPandaria::SayIfText(GetCreature(dataType), text, nullptr, delay);
}

void FallInstance::SendAtPlayers(Creature* creature)
{
    if (!creature || !creature->IsAlive() || creature->IsInCombat() || creature->IsInEvadeMode())
        return;

    if (Player* player = FindNearestPlayer(creature->GetPosition(), MAX_VISIBILITY_DISTANCE))
    {
        creature->AI()->AttackStart(player);
        creature->AI()->DoZoneInCombat(nullptr, MAX_VISIBILITY_DISTANCE);
    }
}

void FallInstance::PlaceObject(uint32 entry, Position const& where)
{
    instance->SummonGameObject(entry, where, 0.0f, 0.0f, std::sin(where.GetOrientation() / 2.0f),
        std::cos(where.GetOrientation() / 2.0f), 0);
}

bool FallInstance::HasBit(uint32 persistent, uint32 bit) const
{
    return (GetPersistentData(persistent) & (1 << bit)) != 0;
}

uint32 FallInstance::CountBits(uint32 persistent, uint32 count) const
{
    uint32 set = 0;
    for (uint32 bit = 0; bit < count; ++bit)
        if (HasBit(persistent, bit))
            ++set;

    return set;
}

void FallInstance::SetBit(uint32 persistent, uint32 bit)
{
    StorePersistentData(persistent, GetPersistentData(persistent) | (1 << bit));
}

// ------------------------------------------------------------------------------------------------ the storm caller

struct npc_tf_storm_caller : public EncounterAI
{
    enum Texts
    {
        EMOTE_TOTEMS                = 0,
        EMOTE_BALDRUCS_TOTEMS       = 1
    };

    enum Events
    {
        EVENT_SHIELD                = FIRST_OWN_EVENT,
        EVENT_TOTEM
    };

    npc_tf_storm_caller(Creature* creature) : EncounterAI(creature, DATA_STORM_CALLER) { }

    void JustEngagedWith(Unit* who) override
    {
        EncounterAI::JustEngagedWith(who);
        me->Dismount();
        DCPandaria::SayIfText(me, me->GetEntry() == NPC_BALDRUC ? EMOTE_BALDRUCS_TOTEMS : EMOTE_TOTEMS);
        _events.ScheduleEvent(EVENT_SHIELD, 1s);
        _events.ScheduleEvent(EVENT_TOTEM, 6s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_SHIELD:
                DoCastSelf(SPELL_LIGHTNING_SHIELD);
                _events.ScheduleEvent(EVENT_SHIELD, 25s, 30s);
                break;
            case EVENT_TOTEM:
                if (Unit* target = SomebodyElse(40.0f))
                    me->SummonCreature(NPC_STORM_TOTEM, target->GetPosition(), TEMPSUMMON_TIMED_DESPAWN,
                        12 * IN_MILLISECONDS);
                _events.ScheduleEvent(EVENT_TOTEM, 15s, 18s);
                break;
            default:
                break;
        }
    }
};

// Strikes every two seconds (the aura) until somebody breaks it.
struct npc_tf_storm_totem : public ScriptedAI
{
    npc_tf_storm_totem(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_STORM_TOTEM, true);
    }

    void AttackStart(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }
    void UpdateAI(uint32 /*diff*/) override { }
};

// ------------------------------------------------------------------------------------------------ the war engine

struct npc_tf_war_engine : public EncounterAI
{
    enum Texts
    {
        EMOTE_SIGHTS                = 0
    };

    enum Events
    {
        EVENT_GO_FOR_SOMEBODY       = FIRST_OWN_EVENT,
        EVENT_AIM,
        EVENT_SHOOT
    };

    npc_tf_war_engine(Creature* creature) : EncounterAI(creature, DATA_WAR_ENGINE) { }

    void JustEngagedWith(Unit* who) override
    {
        EncounterAI::JustEngagedWith(who);
        DCPandaria::SayIfText(me, EMOTE_SIGHTS);
        _events.ScheduleEvent(EVENT_GO_FOR_SOMEBODY, 5s);
        _events.ScheduleEvent(EVENT_AIM, 6s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_GO_FOR_SOMEBODY:
                me->GetThreatMgr().FixateTarget(SelectTarget(SelectTargetMethod::Random, 0, 50.0f, true));
                _events.ScheduleEvent(EVENT_GO_FOR_SOMEBODY, 10s, 12s);
                break;
            case EVENT_AIM:
            {
                Unit* target = SelectTarget(SelectTargetMethod::MaxDistance, 0, 45.0f, true);
                Creature* mark = target ? me->SummonCreature(NPC_CANNON_TARGET, target->GetPosition(),
                    TEMPSUMMON_TIMED_DESPAWN, 8 * IN_MILLISECONDS) : nullptr;
                _mark = mark ? mark->GetGUID() : ObjectGuid::Empty;
                _events.ScheduleEvent(EVENT_SHOOT, 3s);
                _events.ScheduleEvent(EVENT_AIM, 9s, 11s);
                break;
            }
            case EVENT_SHOOT:
                if (Creature* mark = ObjectAccessor::GetCreature(*me, _mark))
                    DoCast(mark, SPELL_CANNON);
                break;
            default:
                break;
        }
    }

private:
    ObjectGuid _mark;
};

// Where the shell comes down
struct npc_tf_cannon_target : public ScriptedAI
{
    npc_tf_cannon_target(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_CANNON_MARK, true);
    }

    void SpellHit(Unit* /*caster*/, SpellInfo const* spell) override
    {
        if (spell->Id != SPELL_CANNON)
            return;

        DoCastSelf(SPELL_CANNON_EXPLOSION, true);
        me->DespawnOrUnsummon(1s);
    }

    void AttackStart(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }
    void UpdateAI(uint32 /*diff*/) override { }
};
}

void AddSC_theramores_fall_dc()
{
    using namespace TheramoresFall;
    RegisterCreatureAI(npc_tf_storm_caller);
    RegisterCreatureAI(npc_tf_storm_totem);
    RegisterCreatureAI(npc_tf_war_engine);
    RegisterCreatureAI(npc_tf_cannon_target);
}
