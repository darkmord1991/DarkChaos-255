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
 * Stormstout Brewery: the talk at the entrance, the hozen party around Ook-Ook's arena and the brewery's trash.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/StormstoutBrewery/stormstout_brewery.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   spell_spicy_explosion      107205 Spicy Explosion
 *   npc_chen_stormstout        59704 Chen Stormstout (entrance)
 *   npc_auntie_stormstout      59822 Auntie Stormstout
 *   npc_aqua_dancer            56865 Aqua Dancer
 *   npc_fiery_trickster        56867 Fiery Trickster
 *   npc_hozen_party_animal     59684, 57097, 56927 Hozen Party Animal
 *   npc_hozen_bouncer          56849 Hozen Bouncer
 *   npc_controlled_hozen       56924 Inflamed Hozen Brawler, 59605 Sodden Hozen Brawler
 *   npc_habanero_brew          56731 Habanero Brew
 *
 * DC deltas vs LoA:
 *   * Spicy Explosion: the kill (effect 1) and the 20000 damage (effect 2; LoA's effect 3 of the 5.4.8 spell) skip
 *     player-controlled units, pets included (LoA: players only). Players and pets are only stunned. The barrel
 *     loses its click flag when it goes off, whether it was hit or clicked.
 *   * A Habanero Brew click needs the clicker within 10 yards (the server does not check spell click range) and
 *     casts the explosion triggered, so a barrel that another explosion stunned still goes off.
 *   * Chen's talk runs once per instance (LoA restarted it whenever someone crossed the entrance trigger). Auntie
 *     Stormstout starts it for a player within 30 yards (LoA: the first player she saw, at any range).
 *   * Aqua Dancers and Fiery Tricksters look for their hozen 0.4-0.8 seconds after they spawn and every 2 seconds
 *     after that (LoA: the dancers once, in InitializeAI, when the hozen may not be loaded yet). Both kinds skip a
 *     hozen another caster already holds (LoA: the tricksters only). Splash is cast as the killing blow lands
 *     (LoA cast it from JustDied, and a dead unit cannot cast it). The half-health hit on the hozen has no attacker.
 *   * The casters leave combat again within 2 seconds when a hit without damage pulled them (LoA: never).
 *   * The controlled hozen evade as AC does, which takes the illusion away (LoA kept proc auras through the
 *     evade). The caster puts it back once the hozen is home.
 *   * Party animals: a pulled hozen pulls its neighbours again after an evade (LoA: once per spawn). One that is
 *     fighting when the party ends evades first: in AC, CombatStop alone leaves it engaged and the next victim
 *     check would send it home mid-walk. One that is sent home after the party walks out again. Hats do not
 *     stack. One that spawns once Ook-Ook is done (an instance reload) leaves at once.
 *   * Auntie, the dancers, the tricksters and the bouncers have no lines in the dungeon's creature_text, so they
 *     go through SayIfText and stay silent. Chen's seven lines are there.
 *   * The bouncers' Doorguard comes from their creature addon. LoA's constructor also added it once Ook-Ook was
 *     done, which the instance's release removes again; not ported.
 *   * A pulled pack attacks the one who pulled it (LoA: DoZoneInCombat, every player and pet of the dungeon).
 *   * Blazing Spark (107071) has no effects in DC's spell data: the trickster's cast is only a visual.
 */

#include "Containers.h"
#include "CreatureScript.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "../pandaria_script_helpers.h"
#include "stormstout_brewery_dc.h"
#include <array>
#include <list>

namespace StormstoutBrewery::Trash
{
enum Spells
{
    SPELL_HABANERO_INFUSED      = 106787,   // procs Spicy Explosion when the barrel is hit
    SPELL_SPLASH                = 107030,
    SPELL_BLAZING_SPARK         = 107071
};

enum Events
{
    EVENT_TALK                  = 1,
    EVENT_TALK_GHOST,
    EVENT_ILLUSION,
    EVENT_BLAZING_SPARK,
    EVENT_PARTY_MOVE,
    EVENT_PARTY_LEAVE,
    EVENT_PARTY_GONE,
    EVENT_FIREWORK,
    EVENT_BOUNCER_TALK
};

enum Texts
{
    // Chen Stormstout says groups 0-6 of 59704; Auntie Stormstout groups 0-5 (none in creature_text).
    TALK_CHEN_GHOST             = 6,

    // Aqua Dancer, Fiery Trickster (none in creature_text)
    TALK_CASTER_DEATH           = 0
};

enum Points
{
    POINT_BOUNCER_AWAY          = 100
};

// Chen's line n comes this long after Auntie's line n (after the start for n = 0); Auntie's line n this long after
// Chen's line n - 1 (after she sees the first player for n = 0). LoA's timings.
std::array<Milliseconds, 6> const ChenTalkDelays = { 8000ms, 6000ms, 7400ms, 7000ms, 13000ms, 4000ms };
std::array<Milliseconds, 6> const AuntieTalkDelays = { 5000ms, 6000ms, 4500ms, 7000ms, 6500ms, 5000ms };
Milliseconds const ChenGhostCookiesDelay = 7000ms;
float const StormstoutTalkRange = 12.0f;        // Chen and Auntie stand 6.8 yards apart
float const AuntieGreetRange = 30.0f;

Milliseconds const IllusionCheckInterval = 2s;

float const PartyPullRange = 15.0f;
float const ControlledHozenPullRange = 60.0f;

// Brings a hozen into the fight against the one who pulled its pack. DoZoneInCombat would engage every player and
// pet within 250 yards, also those far behind in the dungeon.
void PullIntoFight(Creature* hozen, Unit* who)
{
    if (!who || !hozen->IsAlive() || !hozen->IsAIEnabled || hozen->IsInCombat() || hozen->IsInEvadeMode() ||
        hozen->HasReactState(REACT_PASSIVE) || !hozen->IsValidAttackTarget(who))
        return;

    hozen->EngageWithTarget(who);
    hozen->AI()->AttackStart(who);
}

float const BouncerWalkDistance = 18.0f;
float const BouncerFacing = 1.83f;

float const HabaneroClickRange = 10.0f;

std::array<uint32, 4> const PartyEmotes =
{
    EMOTE_ONESHOT_TALK, EMOTE_ONESHOT_CHEER, EMOTE_ONESHOT_EAT, EMOTE_ONESHOT_LAUGH
};

// Out of Ook-Ook's arena, down past the Habanero Brews. The point ids are the indexes.
std::array<Position, 7> const PartyExitPath =
{ {
    { -766.2f,  1390.8f,  146.7f, 1.8f  },
    { -775.55f, 1422.47f, 139.5f, 3.4f  },
    { -801.81f, 1415.04f, 139.7f, 3.38f },
    { -814.9f,  1411.7f,  134.6f, 3.38f },
    { -811.6f,  1399.9f,  132.3f, 4.98f },
    { -804.4f,  1383.6f,  126.7f, 5.9f  },
    { -783.2f,  1383.4f,  126.7f, 4.9f  }
} };

// What an illusion caster holds and how it dies (LoA's npc_aqua_dancer and npc_fiery_trickster).
struct IllusionCasterInfo
{
    uint32 HozenEntry;
    uint32 IllusionSpell;
    float SearchRange;
    SpellSchoolMask School;     // of the half-health hit the hozen takes when the caster dies
    uint32 LethalHitSpell;      // cast as the killing blow lands
    uint32 SparkSpell;          // cast on itself every 6-11 seconds
};

IllusionCasterInfo const AquaDancerInfo =
{
    NPC_SODDEN_HOZEN_BRAWLER, SPELL_AQUATIC_ILLUSION, 30.0f, SPELL_SCHOOL_MASK_FROST, SPELL_SPLASH, 0
};

IllusionCasterInfo const FieryTricksterInfo =
{
    NPC_INFLAMED_HOZEN_BRAWLER, SPELL_FIERY_ILLUSION, 39.0f, SPELL_SCHOOL_MASK_FIRE, 0, SPELL_BLAZING_SPARK
};

// Starts the other Stormstout's next line.
void SendStormstoutAction(Creature* speaker, uint32 otherEntry, int32 action)
{
    if (Creature* other = GetClosestCreatureWithEntry(speaker, otherEntry, StormstoutTalkRange))
        if (other->IsAIEnabled)
            other->AI()->DoAction(action);
}

// Spicy Explosion (Habanero Brew): stuns everything within 10 yards and kills what is not a player's.
class spell_spicy_explosion : public SpellScript
{
    PrepareSpellScript(spell_spicy_explosion);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject const* target)
        {
            Unit const* unit = target->ToUnit();
            return !unit || unit->IsControlledByPlayer();
        });
    }

    void HandleAfterCast()
    {
        if (Creature* brew = GetCaster()->ToCreature())
        {
            brew->RemoveNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
            brew->DespawnOrUnsummon(1s);
        }
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_spicy_explosion::FilterTargets, EFFECT_1,
            TARGET_UNIT_SRC_AREA_ENTRY);
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_spicy_explosion::FilterTargets, EFFECT_2,
            TARGET_UNIT_SRC_AREA_ENTRY);
        AfterCast += SpellCastFn(spell_spicy_explosion::HandleAfterCast);
    }
};

// Chen Stormstout at the entrance talks with Auntie Stormstout: each line starts the other's next one. The entrance
// trigger and Auntie both start the talk; it runs once.
struct npc_chen_stormstout : public ScriptedAI
{
    npc_chen_stormstout(Creature* creature) : ScriptedAI(creature) { }

    void DoAction(int32 action) override
    {
        if (action < 0 || action >= int32(ChenTalkDelays.size()))
            return;

        if (action == ACTION_CHEN_INTRO)
        {
            if (_introStarted)
                return;

            _introStarted = true;
        }

        _talkGroup = uint8(action);
        events.Reset();
        events.ScheduleEvent(EVENT_TALK, ChenTalkDelays[action]);
    }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);

        while (uint32 const eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_TALK:
                    Talk(_talkGroup);
                    if (_talkGroup + 1u < ChenTalkDelays.size())
                        SendStormstoutAction(me, NPC_AUNTIE_STORMSTOUT, _talkGroup + 1);
                    else
                        events.ScheduleEvent(EVENT_TALK_GHOST, ChenGhostCookiesDelay);
                    break;
                case EVENT_TALK_GHOST:
                    Talk(TALK_CHEN_GHOST);
                    break;
                default:
                    break;
            }
        }
    }

private:
    uint8 _talkGroup = 0;
    bool _introStarted = false;
};

// Auntie Stormstout greets the first player that comes near and answers Chen.
struct npc_auntie_stormstout : public ScriptedAI
{
    npc_auntie_stormstout(Creature* creature) : ScriptedAI(creature) { }

    void MoveInLineOfSight(Unit* who) override
    {
        if (_greeted || !who->IsPlayer() || !me->IsWithinDistInMap(who, AuntieGreetRange))
            return;

        _greeted = true;
        ScheduleTalk(0);
    }

    // Chen's lines 0-4 start her lines 1-5. Once the talk runs she does not greet: that would cut her next line.
    void DoAction(int32 action) override
    {
        if (action < 1 || action >= int32(AuntieTalkDelays.size()))
            return;

        _greeted = true;
        ScheduleTalk(uint8(action));
    }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);

        if (events.ExecuteEvent() != EVENT_TALK)
            return;

        DCPandaria::SayIfText(me, _talkGroup);
        SendStormstoutAction(me, NPC_CHEN_STORMSTOUT, _talkGroup);
    }

private:
    void ScheduleTalk(uint8 group)
    {
        _talkGroup = group;
        events.Reset();
        events.ScheduleEvent(EVENT_TALK, AuntieTalkDelays[group]);
    }

    uint8 _talkGroup = 0;
    bool _greeted = false;
};

// An Aqua Dancer or Fiery Trickster floats over a hozen brawler and holds it with an illusion. It dies to any hit;
// the hozen it held then takes half its health in damage and attacks.
struct IllusionCasterAI : public ScriptedAI
{
    IllusionCasterAI(Creature* creature, IllusionCasterInfo const& info) : ScriptedAI(creature), _info(info) { }

    void InitializeAI() override
    {
        me->SetDisableGravity(true);
        me->SetReactState(REACT_PASSIVE);
        ScriptedAI::InitializeAI();
    }

    void Reset() override
    {
        events.Reset();
        events.ScheduleEvent(EVENT_ILLUSION, 400ms, 800ms);

        if (_info.SparkSpell)
            events.ScheduleEvent(EVENT_BLAZING_SPARK, 4s, 9s);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/,
        SpellSchoolMask /*schoolMask*/) override
    {
        damage = me->GetHealth();

        if (!_info.LethalHitSpell || _lethalHitTaken)
            return;

        _lethalHitTaken = true;
        DoCastSelf(_info.LethalHitSpell, true);
    }

    void JustDied(Unit* killer) override
    {
        Creature* hozen = ObjectAccessor::GetCreature(*me, _hozenGuid);
        if (!hozen || !hozen->IsAlive())
            return;

        DCPandaria::SayIfText(me, TALK_CASTER_DEATH);
        Unit::DealDamage(nullptr, hozen, hozen->GetMaxHealth() / 2, nullptr, DIRECT_DAMAGE, _info.School);

        PullIntoFight(hozen, killer);
    }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);

        while (uint32 const eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_ILLUSION:
                    LeaveCombat();
                    HoldHozen();
                    events.Repeat(IllusionCheckInterval);
                    break;
                case EVENT_BLAZING_SPARK:
                    DoCastSelf(_info.SparkSpell, true);
                    events.Repeat(6s, 11s);
                    break;
                default:
                    break;
            }
        }
    }

private:
    // Any damage kills a caster, but a hit without damage (a roar, a taunt) only puts it in combat. It never fights back
    // and never evades, so it held the whole group in combat for as long as it lived.
    void LeaveCombat()
    {
        if (me->IsInCombat())
            me->GetCombatManager().EndAllPvECombat();
    }

    // Casts the illusion on the hozen this caster holds, or on the nearest free one. A hozen that is fighting or on
    // its way home is left alone: the evade took the illusion away, and it comes back once the hozen is home.
    void HoldHozen()
    {
        Creature* hozen = _hozenGuid.IsEmpty() ? FindFreeHozen() : ObjectAccessor::GetCreature(*me, _hozenGuid);
        if (!hozen || !hozen->IsAlive())
            return;

        _hozenGuid = hozen->GetGUID();

        if (hozen->IsInCombat() || hozen->IsInEvadeMode() || me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (!hozen->HasAura(_info.IllusionSpell, me->GetGUID()))
            me->CastSpell(hozen, _info.IllusionSpell, true);
    }

    Creature* FindFreeHozen() const
    {
        std::list<Creature*> candidates;
        me->GetCreatureListWithEntryInGrid(candidates, _info.HozenEntry, _info.SearchRange);

        Creature* nearest = nullptr;
        for (Creature* candidate : candidates)
        {
            if (!candidate->IsAlive() || candidate->HasAura(_info.IllusionSpell))
                continue;

            if (!nearest || me->GetDistance(candidate) < me->GetDistance(nearest))
                nearest = candidate;
        }

        return nearest;
    }

    IllusionCasterInfo const& _info;
    ObjectGuid _hozenGuid;
    bool _lethalHitTaken = false;
};

// Aqua Dancer: holds a Sodden Hozen Brawler with Aquatic Illusion and splashes when it dies.
struct npc_aqua_dancer : public IllusionCasterAI
{
    npc_aqua_dancer(Creature* creature) : IllusionCasterAI(creature, AquaDancerInfo) { }
};

// Fiery Trickster: holds an Inflamed Hozen Brawler with Fiery Illusion and throws sparks.
struct npc_fiery_trickster : public IllusionCasterAI
{
    npc_fiery_trickster(Creature* creature) : IllusionCasterAI(creature, FieryTricksterInfo) { }
};

// Hozen Party Animals party around Ook-Ook's arena with hats and fireworks; a pulled one pulls the others of its kind
// within 15 yards. When the party is over (the instance: 40 hozen slain) they cheer and walk out past the brews.
struct npc_hozen_party_animal : public ScriptedAI
{
    npc_hozen_party_animal(Creature* creature) : ScriptedAI(creature) { }

    void InitializeAI() override
    {
        ScriptedAI::InitializeAI();

        // After a reload with Ook-Ook done, the party is long over.
        if (InstanceScript* instance = me->GetInstanceScript())
            if (instance->GetBossState(DATA_OOK_OOK) == DONE)
                events.ScheduleEvent(EVENT_PARTY_GONE, 1s);
    }

    void Reset() override
    {
        _canAggroMore = true;
        events.Reset();
        events.ScheduleEvent(EVENT_FIREWORK, 2s, 28s);
        PutOnHat();
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_PARTY_OVER)
            LeaveParty();
        else if (action == ACTION_PARTY_NO_MORE_AGGRO)
            _canAggroMore = false;
    }

    void JustEngagedWith(Unit* who) override
    {
        events.CancelEvent(EVENT_FIREWORK);

        if (!_canAggroMore)
            return;

        std::list<Creature*> partners;
        me->GetCreatureListWithEntryInGrid(partners, me->GetEntry(), PartyPullRange);
        for (Creature* partner : partners)
        {
            if (partner == me || !partner->IsAlive() || partner->IsInCombat() || partner->IsInEvadeMode() ||
                !partner->IsAIEnabled)
                continue;

            partner->AI()->DoAction(ACTION_PARTY_NO_MORE_AGGRO);
            PullIntoFight(partner, who);
        }
    }

    // Sent home after the party ended: walk out again. From UpdateAI, not from inside the home movement's end.
    void JustReachedHome() override
    {
        if (_partyOver)
            events.ScheduleEvent(EVENT_PARTY_LEAVE, 100ms);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE || !_partyOver || id != _waypoint)
            return;

        if (++_waypoint >= PartyExitPath.size())
        {
            me->DespawnOrUnsummon();
            return;
        }

        events.ScheduleEvent(EVENT_PARTY_MOVE, 100ms);
    }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);

        while (uint32 const eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_PARTY_MOVE:
                    me->GetMotionMaster()->MovePoint(_waypoint, PartyExitPath[_waypoint]);
                    break;
                case EVENT_PARTY_LEAVE:
                    LeaveParty();
                    break;
                case EVENT_PARTY_GONE:
                    me->DespawnOrUnsummon();
                    return;
                case EVENT_FIREWORK:
                    DoCastSelf(Acore::Containers::SelectRandomContainerElement(HozenFireworks), true);
                    events.Repeat(2s, 28s);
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
    void PutOnHat()
    {
        for (uint32 hat : HozenHats)
            if (me->HasAura(hat))
                return;

        DoCastSelf(Acore::Containers::SelectRandomContainerElement(HozenHats), true);
    }

    // LoA's Initialize: stop, cheer and walk out, starting from the nearer of the first two points.
    void LeaveParty()
    {
        _partyOver = true;

        // CombatStop alone would leave an engaged hozen engaged, and its next victim check would send it home.
        if (me->IsEngaged())
            EnterEvadeMode(EVADE_REASON_OTHER);
        else
            me->CombatStop(true);

        me->SetReactState(REACT_PASSIVE);
        me->HandleEmoteCommand(Acore::Containers::SelectRandomContainerElement(PartyEmotes));
        me->GetMotionMaster()->Clear(false);

        _canAggroMore = true;
        _waypoint = me->GetDistance(PartyExitPath[0]) > me->GetDistance(PartyExitPath[1]) ? 1 : 0;
        events.RescheduleEvent(EVENT_PARTY_MOVE, 100ms);
        events.RescheduleEvent(EVENT_FIREWORK, 2s, 28s);
    }

    uint32 _waypoint = 0;
    bool _canAggroMore = true;
    bool _partyOver = false;
};

// Hozen Bouncers keep players out of the way past Ook-Ook's arena (Doorguard, from their addon). Once Ook-Ook is done
// the instance sends them off: they walk 18 yards and complain (groups 0-3, none in creature_text).
struct npc_hozen_bouncer : public ScriptedAI
{
    npc_hozen_bouncer(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetImmuneToPC(true);
    }

    // The instance numbers the bouncers 0 and 1: bouncer n says groups n and n + 2.
    void DoAction(int32 action) override
    {
        if (_released || action < 0)
            return;

        _released = true;
        _talkGroup = uint8(action);
        me->RemoveAllAuras();

        float x = 0.0f;
        float y = 0.0f;
        DCPandariaSSB::GetPositionWithDistInOrientation(me, BouncerWalkDistance, me->GetOrientation(), x, y);

        float z = me->GetMap()->GetHeight(x, y, me->GetPositionZ() + 2.0f, true, 10.0f);
        if (z <= INVALID_HEIGHT)
            z = me->GetPositionZ();

        me->SetWalk(true);
        me->GetMotionMaster()->MovePoint(POINT_BOUNCER_AWAY, x, y, z);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE || id != POINT_BOUNCER_AWAY)
            return;

        me->SetFacingTo(BouncerFacing);
        events.ScheduleEvent(EVENT_BOUNCER_TALK, Milliseconds(4000 * (_talkGroup + 1)));
    }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);

        if (events.ExecuteEvent() != EVENT_BOUNCER_TALK)
            return;

        DCPandaria::SayIfText(me, _talkGroup);
        if (_talkGroup < 2)
            events.ScheduleEvent(EVENT_BOUNCER_TALK, 5s);

        _talkGroup += 2;
    }

private:
    uint8 _talkGroup = 0;
    bool _released = false;
};

// The Inflamed and Sodden Hozen Brawlers that the tricksters and dancers hold: pulling one pulls the others of its
// kind within 60 yards.
struct npc_controlled_hozen : public ScriptedAI
{
    npc_controlled_hozen(Creature* creature) : ScriptedAI(creature) { }

    void JustEngagedWith(Unit* who) override
    {
        std::list<Creature*> partners;
        me->GetCreatureListWithEntryInGrid(partners, me->GetEntry(), ControlledHozenPullRange);
        for (Creature* partner : partners)
            if (partner != me)
                PullIntoFight(partner, who);
    }
};

// Habanero Brew: a barrel that goes off (spell_spicy_explosion) when it is hit (Habanero-Infused) or clicked.
struct npc_habanero_brew : public ScriptedAI
{
    npc_habanero_brew(Creature* creature) : ScriptedAI(creature) { }

    void InitializeAI() override
    {
        if (!me->HasAura(SPELL_HABANERO_INFUSED))
            me->AddAura(SPELL_HABANERO_INFUSED, me);

        me->SetNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
    }

    void OnSpellClick(Unit* clicker, bool& /*result*/) override
    {
        if (_clicked || !me->IsAlive() || !clicker->IsAlive() || !me->IsWithinDistInMap(clicker, HabaneroClickRange))
            return;

        _clicked = true;
        me->RemoveNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
        me->CastSpell(me, SPELL_SPICY_EXPLOSION, true);
    }

    void JustDied(Unit* /*killer*/) override
    {
        me->DespawnOrUnsummon(1s);
    }

    void UpdateAI(uint32 /*diff*/) override { }

private:
    bool _clicked = false;
};
}

void AddSC_stormstout_brewery_dc()
{
    using namespace StormstoutBrewery;
    using namespace StormstoutBrewery::Trash;
    RegisterSpellScript(spell_spicy_explosion);
    RegisterSSBCreatureAI(npc_chen_stormstout);
    RegisterSSBCreatureAI(npc_auntie_stormstout);
    RegisterSSBCreatureAI(npc_aqua_dancer);
    RegisterSSBCreatureAI(npc_fiery_trickster);
    RegisterSSBCreatureAI(npc_hozen_party_animal);
    RegisterSSBCreatureAI(npc_hozen_bouncer);
    RegisterSSBCreatureAI(npc_controlled_hozen);
    RegisterSSBCreatureAI(npc_habanero_brew);
}
