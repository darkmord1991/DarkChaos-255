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
 * Neltharion's Lair (map 1458): the guides, the barrels and the enemies on the way.
 *
 * Follows LegionCore Reforged and HavenCore (GPL-2.0-or-later like TrinityCore, on which they rest).
 *
 *   npc_nl_guide                       creatures 100701, 113526 (Spiritwalker Ebonhorn)
 *   npc_nl_empty_barrel                creature 92473
 *   npc_nl_helper                      creature 105811 (invisible)
 *   npc_nl_tarspitter_lurker           creature 91001       npc_nl_rockbound_pelter       creature 91008
 *   npc_nl_vileshard_hulk              creature 91000       npc_nl_stoneclaw_hunter       creature 91332
 *   npc_nl_vileshard_crawler           creature 96247       npc_nl_blightshard_shaper     creature 90998
 *   npc_nl_embershard_scorpion         creature 98406       npc_nl_stoneclaw_grubmaster   creature 102404
 *   npc_nl_rockback_gnasher            creature 91006       npc_nl_understone_drummer     creature 92610
 *   npc_nl_vileshard_chunk             creature 101438      npc_nl_understone_demolisher  creature 102253
 *   npc_nl_mightstone_breaker          creature 90997       npc_nl_emberhusk_dominator    creature 102287
 *
 * DC deltas:
 *   * The guide and the barrels stand for the scenes, the flight path and the vehicle of retail.
 *   * The Lurker's dive and leap, the falling rocks and the ones the drums call are done by the scripts: the spells of
 *     Legion need targets or a phase that 3.3.5 does not have.
 *   * The Hulk throws his shards once in twenty seconds instead of twice in sixteen: bots do not step out of the cone.
 *   * A Drummer stops drumming once two of the Drudges it called are alive.
 */

#include "GossipDef.h"
#include "PassiveAI.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "SpellInfo.h"
#include "neltharions_lair_dc.h"

namespace NeltharionsLair::Way
{
uint32 const NpcTextDefault             = 907;          // "Greetings, $n."
float const GuideReach                  = 60.0f;

enum GuideGossip
{
    GOSSIP_ON                           = GOSSIP_ACTION_INFO_DEF + 1,
    GOSSIP_TO_RIVER_END,
    GOSSIP_TO_MARKET,
    GOSSIP_TO_BONES
};

enum Spells
{
    SPELL_SUBMERGE                      = 183433,
    SPELL_EMERGE                        = 183438,
    SPELL_VISCID_BILE                   = 183465,
    SPELL_RANCID_OOZE                   = 226385,

    SPELL_FRACTURE                      = 193505,
    SPELL_PIERCING_SHARDS               = 226296,

    SPELL_ACID_SPLATTER                 = 183401,
    SPELL_IMPALING_SHARD                = 193941,
    SPELL_BONE_CHOMP                    = 193639,
    SPELL_STONE_GAZE                    = 202181,
    SPELL_CRUSH                         = 226287,

    SPELL_AVALANCHE                     = 183088,
    SPELL_AVALANCHE_ROCK                = 183095,

    SPELL_JAGGED_DISC                   = 183633,
    SPELL_STONE_SHATTER                 = 226347,
    SPELL_STONE_BOLT                    = 186269,
    SPELL_LEECH                         = 202230,

    SPELL_WAR_DRUMS                     = 183526,
    SPELL_CHARSKIN                      = 188587,

    SPELL_FRENZY                        = 201983,
    SPELL_EMBER_SWIPE                   = 226406,
    SPELL_CRYSTAL_SPIKE                 = 201953
};

enum HunterTexts
{
    SAY_HUNTER_AGGRO                    = 4
};

// ---- the way down ---------------------------------------------------------------------------------------------------

// The one who asks goes, and the bots that stand on the same floor go too; another human decides alone.
void SendPartyTo(Player* player, uint8 section, Position const& place)
{
    for (Player* member : LivingPlayers(player->GetMap()))
        if (member != player && IsBot(member) && !member->IsInCombat() && SectionOf(member) == section)
            SendTo(member, place);

    SendTo(player, place);
}

class npc_nl_guide : public CreatureScript
{
public:
    npc_nl_guide() : CreatureScript("npc_nl_guide") { }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        InstanceScript* instance = creature->GetInstanceScript();
        if (!instance)
            return false;

        ClearGossipMenuFor(player);
        if (creature->IsQuestGiver())
            player->PrepareQuestMenu(creature->GetGUID());

        uint8 const section = SectionOf(creature);
        if (IsAtGate(creature, section) && IsGateOpen(instance, section))
        {
            static std::array<char const*, 4> const Ways =
            {{
                "Send us down the waterfall.",
                "Send us down to Rokmora's hall.",
                "Send us down the river.",
                "Send us down the hole."
            }};
            AddGossipItemFor(player, GOSSIP_ICON_CHAT, Ways[section], GOSSIP_SENDER_MAIN, GOSSIP_ON);
        }

        // Whoever comes back after a defeat does not have to walk it all again.
        if (section == SECTION_LEDGE)
        {
            if (instance->GetBossState(DATA_ROKMORA) == DONE)
                AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Send us to the end of the river.", GOSSIP_SENDER_MAIN,
                    GOSSIP_TO_RIVER_END);
            if (instance->GetBossState(DATA_ULAROGG) == DONE)
                AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Send us to the place where Ularogg fell.",
                    GOSSIP_SENDER_MAIN, GOSSIP_TO_MARKET);
            if (instance->GetBossState(DATA_NARAXAS) == DONE)
                AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Send us to the bones below Naraxas.", GOSSIP_SENDER_MAIN,
                    GOSSIP_TO_BONES);
        }

        SendGossipMenuFor(player, NpcTextDefault, creature->GetGUID());
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
    {
        CloseGossipMenuFor(player);
        InstanceScript* instance = creature->GetInstanceScript();
        if (!instance || player->IsInCombat())
            return true;

        // A menu can stay open for long: what it offered is looked at again.
        uint8 const section = SectionOf(creature);
        if (action == GOSSIP_ON && IsAtGate(creature, section) && IsGateOpen(instance, section))
            SendPartyTo(player, section, Gates[section].After);
        else if (action == GOSSIP_TO_RIVER_END && instance->GetBossState(DATA_ROKMORA) == DONE)
            SendPartyTo(player, section, Gates[SECTION_ROKMORA].After);
        else if (action == GOSSIP_TO_MARKET && instance->GetBossState(DATA_ULAROGG) == DONE)
            SendPartyTo(player, section, MarketStart);
        else if (action == GOSSIP_TO_BONES && instance->GetBossState(DATA_NARAXAS) == DONE)
            SendPartyTo(player, section, Gates[SECTION_MARKET].After);

        return true;
    }

private:
    static bool IsAtGate(Creature const* creature, uint8 section)
    {
        return section < Gates.size() && creature->GetDistance(Gates[section].Before) <= GuideReach;
    }
};

class npc_nl_empty_barrel : public CreatureScript
{
public:
    npc_nl_empty_barrel() : CreatureScript("npc_nl_empty_barrel") { }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        InstanceScript* instance = creature->GetInstanceScript();
        CloseGossipMenuFor(player);
        if (instance && !player->IsInCombat() && IsGateOpen(instance, SECTION_ROKMORA))
            SendPartyTo(player, SECTION_ROKMORA, Gates[SECTION_ROKMORA].After);

        return true;
    }
};

struct npc_nl_helper : public NullCreatureAI
{
    npc_nl_helper(Creature* creature) : NullCreatureAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }
};

// ---- the enemies ----------------------------------------------------------------------------------------------------

enum class Aim : uint8
{
    Self,
    Victim,
    Anybody
};

struct Ability
{
    uint32 SpellId;
    Aim Target;
    Milliseconds First;
    Milliseconds Again;
};

// An enemy with a few abilities in turn. A script that needs more overrides OnAbility or adds events of its own from
// EVENT_OWN on.
struct NLTrashAI : public ScriptedAI
{
    enum { EVENT_OWN = 20 };

    NLTrashAI(Creature* creature, std::vector<Ability> abilities) : ScriptedAI(creature),
        _abilities(std::move(abilities)) { }

    void Reset() override
    {
        events.Reset();
        ResetOwn();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        for (uint32 i = 0; i < _abilities.size(); ++i)
            events.ScheduleEvent(i + 1, _abilities[i].First);
        StartOwn();
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (uint32 const eventId = events.ExecuteEvent())
        {
            if (eventId >= EVENT_OWN)
                OnOwnEvent(eventId);
            else
            {
                Ability const& ability = _abilities[eventId - 1];
                events.ScheduleEvent(eventId, ability.Again);
                UseAbility(ability);
            }
        }

        DoMeleeAttackIfReady();
    }

protected:
    virtual void ResetOwn() { }
    virtual void StartOwn() { }
    virtual void OnOwnEvent(uint32 /*eventId*/) { }

    EventMap events;

private:
    void UseAbility(Ability const& ability)
    {
        switch (ability.Target)
        {
            case Aim::Self:
                DoCastSelf(ability.SpellId);
                break;
            case Aim::Victim:
                DoCastVictim(ability.SpellId);
                break;
            case Aim::Anybody:
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 40.0f, true))
                    DoCast(target, ability.SpellId);
                break;
        }
    }

    std::vector<Ability> const _abilities;
};

struct npc_nl_tarspitter_lurker : public NLTrashAI
{
    enum
    {
        EVENT_DIVE                      = EVENT_OWN,
        EVENT_APPEAR,
        EVENT_BILE
    };

    npc_nl_tarspitter_lurker(Creature* creature) : NLTrashAI(creature, { }) { }

    void ResetOwn() override
    {
        me->SetControlled(false, UNIT_STATE_ROOT);
        me->RemoveAurasDueToSpell(SPELL_SUBMERGE);
    }

    void StartOwn() override
    {
        events.ScheduleEvent(EVENT_DIVE, 6s);
    }

    void OnOwnEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_DIVE:
                me->SetControlled(true, UNIT_STATE_ROOT);
                DoCastSelf(SPELL_SUBMERGE);
                events.ScheduleEvent(EVENT_APPEAR, 2s);
                events.ScheduleEvent(EVENT_DIVE, 25s);
                break;
            case EVENT_APPEAR:
                me->SetControlled(false, UNIT_STATE_ROOT);
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 40.0f, true))
                {
                    Position const spot = FloorSpotNear(target, 2.0f, 4.0f);
                    me->NearTeleportTo(spot.GetPositionX(), spot.GetPositionY(), spot.GetPositionZ(),
                        spot.GetAngle(target));
                }
                me->RemoveAurasDueToSpell(SPELL_SUBMERGE);
                DoCastSelf(SPELL_EMERGE, true);
                events.ScheduleEvent(EVENT_BILE, 1500ms);
                break;
            case EVENT_BILE:
                DoCastSelf(SPELL_VISCID_BILE);
                break;
            default:
                break;
        }
    }

    void JustDied(Unit* /*killer*/) override
    {
        DoCastSelf(SPELL_RANCID_OOZE, true);
    }
};

struct npc_nl_vileshard_hulk : public NLTrashAI
{
    npc_nl_vileshard_hulk(Creature* creature) : NLTrashAI(creature,
        {
            { SPELL_FRACTURE,        Aim::Self, 7s, 16s },
            { SPELL_PIERCING_SHARDS, Aim::Victim, 10s, 20s }
        }) { }
};

struct npc_nl_vileshard_crawler : public NLTrashAI
{
    npc_nl_vileshard_crawler(Creature* creature) : NLTrashAI(creature, { }) { }

    void JustDied(Unit* /*killer*/) override
    {
        DoCastSelf(SPELL_ACID_SPLATTER, true);
    }
};

struct npc_nl_embershard_scorpion : public NLTrashAI
{
    npc_nl_embershard_scorpion(Creature* creature) : NLTrashAI(creature,
        {
            { SPELL_IMPALING_SHARD, Aim::Victim, 3s, 10s }
        }) { }
};

struct npc_nl_rockback_gnasher : public NLTrashAI
{
    npc_nl_rockback_gnasher(Creature* creature) : NLTrashAI(creature,
        {
            { SPELL_BONE_CHOMP, Aim::Victim,  2s, 12s },
            { SPELL_STONE_GAZE, Aim::Anybody, 7s, 20s }
        }) { }
};

struct npc_nl_vileshard_chunk : public NLTrashAI
{
    npc_nl_vileshard_chunk(Creature* creature) : NLTrashAI(creature,
        {
            { SPELL_CRUSH, Aim::Self, 4s, 15s }
        }) { }
};

struct npc_nl_mightstone_breaker : public NLTrashAI
{
    npc_nl_mightstone_breaker(Creature* creature) : NLTrashAI(creature,
        {
            { SPELL_AVALANCHE, Aim::Self, 5s, 15s }
        }) { }

    void OnSpellCast(SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id != SPELL_AVALANCHE)
            return;

        // The blow brings rocks down on two of the group.
        std::list<Unit*> targets;
        SelectTargetList(targets, 2, SelectTargetMethod::Random, 0, 45.0f, true);
        for (Unit* target : targets)
            DoCast(target, SPELL_AVALANCHE_ROCK, true);
    }
};

struct npc_nl_rockbound_pelter : public NLTrashAI
{
    npc_nl_rockbound_pelter(Creature* creature) : NLTrashAI(creature,
        {
            { SPELL_JAGGED_DISC, Aim::Anybody, 3s, 6s }
        }) { }
};

struct npc_nl_stoneclaw_hunter : public NLTrashAI
{
    npc_nl_stoneclaw_hunter(Creature* creature) : NLTrashAI(creature,
        {
            { SPELL_STONE_SHATTER, Aim::Victim, 5s, 12s }
        }) { }

    void StartOwn() override
    {
        if (roll_chance_i(30))
            Talk(SAY_HUNTER_AGGRO);
    }
};

struct npc_nl_blightshard_shaper : public NLTrashAI
{
    npc_nl_blightshard_shaper(Creature* creature) : NLTrashAI(creature,
        {
            { SPELL_STONE_BOLT, Aim::Victim, 1s, 6s }
        }) { }
};

struct npc_nl_stoneclaw_grubmaster : public NLTrashAI
{
    npc_nl_stoneclaw_grubmaster(Creature* creature) : NLTrashAI(creature,
        {
            { SPELL_STONE_SHATTER, Aim::Victim,  3s, 10s },
            { SPELL_LEECH,         Aim::Anybody, 6s, 14s }
        }) { }
};

// It runs to its drums and beats them; every six seconds one more Drudge comes. Whoever interrupts it stops that.
struct npc_nl_understone_drummer : public NLTrashAI
{
    enum
    {
        EVENT_TO_DRUMS                  = EVENT_OWN,
        EVENT_CALL,
        POINT_DRUMS                     = 1
    };

    npc_nl_understone_drummer(Creature* creature) : NLTrashAI(creature, { }), _summons(creature) { }

    void ResetOwn() override
    {
        _summons.DespawnAll();
        me->SetReactState(REACT_AGGRESSIVE);
    }

    void StartOwn() override
    {
        events.ScheduleEvent(EVENT_TO_DRUMS, 1s);
    }

    void JustSummoned(Creature* summon) override
    {
        _summons.Summon(summon);
        DoZoneInCombat(summon);
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        _summons.Despawn(summon);
    }

    void JustDied(Unit* /*killer*/) override
    {
        events.Reset();
    }

    void OnOwnEvent(uint32 eventId) override
    {
        if (eventId != EVENT_TO_DRUMS)
            return;

        events.ScheduleEvent(EVENT_TO_DRUMS, 20s);
        Creature* drums = me->FindNearestCreature(NPC_DRUMS_OF_WAR, 40.0f);
        if (!drums || _summons.size() >= 2)
            return;

        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        me->GetMotionMaster()->MovePoint(POINT_DRUMS, drums->GetNearPosition(3.0f, drums->GetRelativeAngle(me)));
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE || id != POINT_DRUMS || !me->IsInCombat())
            return;

        if (Creature* drums = me->FindNearestCreature(NPC_DRUMS_OF_WAR, 10.0f))
            FaceNow(me, drums);
        DoCastSelf(SPELL_WAR_DRUMS);
        _call = 6000;
        _isDrumming = true;
    }

    void UpdateAI(uint32 diff) override
    {
        if (_isDrumming)
        {
            // The channel is over, broken, or two of them are enough: back to the fight.
            if (!me->IsInCombat() || !me->HasUnitState(UNIT_STATE_CASTING) || _summons.size() >= 2)
            {
                _isDrumming = false;
                me->InterruptNonMeleeSpells(true);
                me->SetReactState(REACT_AGGRESSIVE);
                if (Unit* victim = SelectTarget(SelectTargetMethod::MaxThreat, 0, 0.0f, true))
                    AttackStart(victim);
            }
            else if (_call <= diff)
            {
                _call = 6000;
                me->SummonCreature(NPC_UNDERSTONE_DRUDGE, FloorSpotNear(me, 4.0f, 7.0f),
                    TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 20000);
            }
            else
                _call -= diff;
        }

        // Passive on its way to the drums it has no victim, but it is still in the fight.
        if (me->HasReactState(REACT_PASSIVE) && me->IsInCombat() && !me->GetThreatMgr().IsThreatListEmpty())
        {
            _onTheWay += diff;
            if (_isDrumming || _onTheWay < 8000)
                return;

            // It did not get there.
            me->SetReactState(REACT_AGGRESSIVE);
        }

        _onTheWay = 0;
        NLTrashAI::UpdateAI(diff);
    }

private:
    SummonList _summons;
    uint32 _call = 0;
    uint32 _onTheWay = 0;
    bool _isDrumming = false;
};

// At seven tenths of its health it turns into a Charskin and hunts one player after the other.
struct npc_nl_understone_demolisher : public NLTrashAI
{
    enum
    {
        EVENT_FIXATE                    = EVENT_OWN,
        EVENT_FIXATE_END
    };

    npc_nl_understone_demolisher(Creature* creature) : NLTrashAI(creature, { }) { }

    void ResetOwn() override
    {
        _isCharskin = false;
        me->RemoveAurasDueToSpell(SPELL_CHARSKIN);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damagetype*/,
        SpellSchoolMask /*damageSchoolMask*/) override
    {
        if (_isCharskin || !me->HealthBelowPctDamaged(70, damage))
            return;

        _isCharskin = true;
        DoCastSelf(SPELL_CHARSKIN);
        events.ScheduleEvent(EVENT_FIXATE, 2500ms);
    }

    void OnOwnEvent(uint32 eventId) override
    {
        if (eventId == EVENT_FIXATE_END)
        {
            me->GetThreatMgr().ClearFixate();
            return;
        }

        events.ScheduleEvent(EVENT_FIXATE, 10s);
        Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 60.0f, true);
        if (!target || IsBot(target))           // bots do not run from it: it stays with the one who holds it
            return;

        if (Aura* mark = me->AddAura(SPELL_BURNING_HATRED, target))
        {
            mark->SetMaxDuration(9000);
            mark->SetDuration(9000);
        }
        me->GetThreatMgr().FixateTarget(target);
        events.ScheduleEvent(EVENT_FIXATE_END, 9s);
    }

private:
    bool _isCharskin = false;
};

struct npc_nl_emberhusk_dominator : public NLTrashAI
{
    npc_nl_emberhusk_dominator(Creature* creature) : NLTrashAI(creature,
        {
            { SPELL_EMBER_SWIPE,   Aim::Self,     3s, 12s },
            { SPELL_CRYSTAL_SPIKE, Aim::Anybody,  5s, 9s  },
            { SPELL_FRENZY,        Aim::Self,    10s, 20s }
        }) { }
};
}

void AddSC_neltharions_lair_dc()
{
    using namespace NeltharionsLair;
    using namespace NeltharionsLair::Way;

    new npc_nl_guide();
    new npc_nl_empty_barrel();
    RegisterNLCreatureAI(npc_nl_helper);
    RegisterNLCreatureAI(npc_nl_tarspitter_lurker);
    RegisterNLCreatureAI(npc_nl_vileshard_hulk);
    RegisterNLCreatureAI(npc_nl_vileshard_crawler);
    RegisterNLCreatureAI(npc_nl_embershard_scorpion);
    RegisterNLCreatureAI(npc_nl_rockback_gnasher);
    RegisterNLCreatureAI(npc_nl_vileshard_chunk);
    RegisterNLCreatureAI(npc_nl_mightstone_breaker);
    RegisterNLCreatureAI(npc_nl_rockbound_pelter);
    RegisterNLCreatureAI(npc_nl_stoneclaw_hunter);
    RegisterNLCreatureAI(npc_nl_blightshard_shaper);
    RegisterNLCreatureAI(npc_nl_stoneclaw_grubmaster);
    RegisterNLCreatureAI(npc_nl_understone_drummer);
    RegisterNLCreatureAI(npc_nl_understone_demolisher);
    RegisterNLCreatureAI(npc_nl_emberhusk_dominator);
}
