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
 * Heart of Fear (map 1009): Amber-Shaper Un'sok.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/HeartOfFear/boss_unsok.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   boss_amber_shaper_unsok            creature 62511
 *   npc_unsok_amber_scalpel            creature 62510
 *   npc_unsok_amber_ground             creatures 62512, 62513
 *   npc_unsok_living_amber             creature 62691
 *   npc_unsok_amber_monstrosity        creature 62711
 *   npc_unsok_amber_globule            creature 73332
 *   spell_unsok_amber_explosion        spell 122398
 *   spell_unsok_amber_scalpel          spell 121995
 *   spell_unsok_amber_strike           spell 122389
 *   spell_unsok_break_free             spell 123060
 *   spell_unsok_burst                  spell 122532
 *   spell_unsok_consume_amber          spell 123156
 *   spell_unsok_parasitic_growth       spell 121949
 *   spell_unsok_struggle_for_control   spell 122395
 *
 * The fight: he reshapes players into Mutated Constructs. A construct has the four buttons of an extra action bar and a
 * willpower of 100 that runs out; at 0 the player is lost. Amber Strike makes the target take more damage with every
 * blow and is the only thing that stops the Amber Explosion of his greatest creation. The construct itself wants to
 * explode every 13 seconds as well, which its player has to stop with Struggle for Control. Phase one: the beam of his
 * scalpel leaves molten amber behind, out of which Living Amber rises; a dead one leaves a pool a construct can eat to
 * get willpower back. At 70 % the Amber Monstrosity comes and shields him. When it is dead he draws the power of the
 * pools, reshapes a player every 15 seconds and nobody comes free any more.
 *
 * DC deltas vs LoA:
 *   * Willpower: this client has no alternate power bar. It is the number on the icon of Reshape Life (its charges).
 *   * A construct stays on the side of the raid, here players cannot be made enemies of their own raid without losing
 *     control. So nobody has to beat it down to 20 % before Break Free works: the button works after 20 seconds.
 *     Its damage is the player's own damage, for the threat, the loot and the credit.
 *   * The Mutated Construct (62701) is not summoned; his AI keeps the willpower and the explosions of all constructs.
 *   * A playerbot as a construct strikes, stops its explosions (nine times of ten), eats pools up to 40 yards away and
 *     breaks free by itself, in phase three too, before its will runs out.
 *   * The beam: one puddle a second, not four. At most eight Living Ambers and twelve pools.
 *   * Fling: the victim jumps over to another player, without a vehicle seat. It loses the monstrosity's attention only
 *     if there is another tank.
 *   * Phase three: one Amber Volley every two seconds from the pool next to the target, not one from each pool.
 *   * Amber Globules (heroic) only follow players who are no bots, two at a time, and fall apart after 45 seconds.
 *   * Parasitic Growth grows with every tick on a carrier who was healed, up to twice its damage.
 */

#include "Creature.h"
#include "EventMap.h"
#include "InstanceScript.h"
#include "Map.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "TemporarySummon.h"
#include "../pandaria_script_helpers.h"
#include "heart_of_fear_dc.h"
#include <array>
#include <deque>
#include <list>
#include <vector>

using namespace HeartOfFear;

namespace
{
enum UnsokSpells : uint32
{
    SPELL_AMBER_SCALPEL             = 121994,
    SPELL_PARASITIC_GROWTH          = 121949,
    SPELL_RESHAPE_LIFE_CHANNEL      = 122784,
    SPELL_RESHAPE_LIFE              = 122370,
    SPELL_DESTROY_WILL              = 124824,
    SPELL_AMBER_CARAPACE            = 122540,
    SPELL_DRAW_POWER                = 122547,
    SPELL_DRAW_POWER_POOL           = 122551,
    SPELL_DRAW_POWER_GROW           = 122555,
    SPELL_CONCENTRATED_MUTATION     = 122556,
    SPELL_AMBER_VOLLEY              = 126939,
    SPELL_VOLATILE_AMBER            = 123014,

    // The construct
    SPELL_AMBER_EXPLOSION           = 122398,       // the monstrosity's too
    SPELL_AMBER_STRIKE              = 122389,
    SPELL_DESTABILIZE               = 123059,
    SPELL_STRUGGLE_FOR_CONTROL      = 122395,
    SPELL_CONSUME_AMBER             = 123156,

    // The Amber Monstrosity
    SPELL_MASSIVE_STOMP             = 122408,
    SPELL_ROUGH_LANDING             = 122457,

    // Amber on the ground and what rises from it
    SPELL_MOLTEN_AMBER              = 122004,
    SPELL_BURNING_AMBER             = 122503,
    SPELL_CORROSIVE_AURA            = 122348,
    SPELL_BURST                     = 122532,

    // Heroic
    SPELL_AMBER_GLOBULE             = 125498,
    SPELL_AMBER_BEACON              = 125502,
    SPELL_AMBERGEDDON               = 125508,
    SPELL_AMBER_ENCASED             = 142191
};

enum UnsokEvents
{
    EVENT_AMBER_SCALPEL             = 1,
    EVENT_PARASITIC_GROWTH,
    EVENT_RESHAPE_LIFE,

    // They run on while he casts
    EVENT_LIVING_AMBER,
    EVENT_RESHAPED,
    EVENT_CONSTRUCTS,
    EVENT_VOLLEY,
    EVENT_GLOBULES,

    // The monstrosity
    EVENT_AMBER_EXPLOSION,
    EVENT_MASSIVE_STOMP,
    EVENT_FLING,
    EVENT_LANDING
};

enum UnsokTexts
{
    TALK_INTRO                      = 0,
    TALK_AGGRO                      = 1,
    TALK_AMBER_SCALPEL              = 2,
    TALK_PARASITIC_GROWTH           = 3,
    TALK_RESHAPE_LIFE               = 4,
    TALK_MONSTROSITY                = 5,
    TALK_LAST_PHASE                 = 6,
    TALK_SLAY                       = 7,
    TALK_DEATH                      = 8,

    TALK_MONSTROSITY_DEATH          = 0,
    TALK_MONSTROSITY_EXPLOSION      = 1
};

enum UnsokPhases
{
    PHASE_SCALPEL                   = 1,
    PHASE_MONSTROSITY,
    PHASE_MOVING,                                   // on his way to the middle
    PHASE_LAST
};

Position const SanctumCenter = { -2479.47f, 699.75f, 580.08f, 4.71f };
float const SanctumRadius = 130.0f;
Position const MonstrosityPlace = { -2538.82f, 709.22f, 581.54f, 0.49f };
uint32 const PointMiddle = 1;

std::size_t const LivingAmberLimit = 8;
std::size_t const BurningAmberLimit = 12;
float const PoolRange = 95.0f;                      // the volley reaches 100 yards

// Willpower
uint32 const StartWill = 100;
uint32 const StruggleCost = 8;
uint32 const AmberGain = 20;

uint32 const ConstructStep = 500;                   // ms
uint32 const FirstExplosion = 15000;
uint32 const NextExplosion = 13000;
uint32 const ExplosionCast = 2500;
uint32 const BreakFreeAfter = 20000;
uint32 const BotStrikePause = 6000;

struct Construct
{
    ObjectGuid Player;
    uint32 Age = 0;
    uint32 NextExplosionIn = FirstExplosion;
    uint32 ExplodesIn = 0;                          // it is casting
    uint32 StrikeIn = 3000;                         // bots
    bool BotStops = false;                          // the bot will stop this one
};
}

// 62511 - Amber-Shaper Un'sok
struct boss_amber_shaper_unsok : public DCPandariaHOF::HOFBossAI
{
    boss_amber_shaper_unsok(Creature* creature) : HOFBossAI(creature, DATA_UNSOK, SanctumCenter, SanctumRadius) { }

    void Reset() override
    {
        _Reset();
        _roomEvents.Reset();
        _phase = PHASE_SCALPEL;
        _constructs.clear();
        _burning.clear();
        _pools.clear();
        _molten.clear();
        _reshaped.Clear();
        _monstrosity.Clear();
        for (uint32 spellId : { SPELL_AMBER_CARAPACE, SPELL_DRAW_POWER_GROW, SPELL_CONCENTRATED_MUTATION,
            SPELL_DESTABILIZE })
            DCPandariaHOF::RemoveAuraFor(me, spellId);
        ClearPlayers();
        ShowFrame(false);
        me->SetReactState(REACT_AGGRESSIVE);
    }

    void JustEngagedWith(Unit* who) override
    {
        _JustEngagedWith(who);
        if (!me->IsEngaged())
            return;

        ShowFrame(true);
        DCPandaria::SayIfText(me, TALK_AGGRO);
        events.ScheduleEvent(EVENT_AMBER_SCALPEL, 10s);
        events.ScheduleEvent(EVENT_PARASITIC_GROWTH, 14s, 17s);
        events.ScheduleEvent(EVENT_RESHAPE_LIFE, 20s);
        _roomEvents.ScheduleEvent(EVENT_CONSTRUCTS, Milliseconds(ConstructStep));
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
        summon->SetFaction(me->GetFaction());
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        if (summon->GetEntry() == NPC_LIVING_AMBER)
        {
            if (me->IsEngaged())
                LayBurningAmber(summon->GetPosition());
            summon->DespawnOrUnsummon(3s);
        }
        else if (summon->GetEntry() == NPC_AMBER_MONSTROSITY)
        {
            summon->DespawnOrUnsummon(10s);
            Unleash();
        }
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            DCPandaria::SayIfText(me, TALK_SLAY);
    }

    void JustDied(Unit* /*killer*/) override
    {
        DCPandaria::SayIfText(me, TALK_DEATH);
        _JustDied();
        _roomEvents.Reset();
        _constructs.clear();
        ClearPlayers();
        ShowFrame(false);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == PointMiddle && _phase == PHASE_MOVING)
            DrawPower();
    }

    void UpdateAI(uint32 diff) override
    {
        if (!me->IsEngaged())
        {
            Greet(diff);
            return;
        }

        if (!UpdateVictim() && _phase != PHASE_MOVING)
            return;

        if (IsAbandoned(diff))
        {
            EndFight();
            return;
        }

        _roomEvents.Update(diff);
        while (uint32 eventId = _roomEvents.ExecuteEvent())
            ExecuteRoomEvent(eventId);

        if (_phase == PHASE_MOVING)
        {
            // He may be stopped on his way (a player's root, a step in the floor).
            _moveTimer += diff;
            if (_moveTimer >= 10 * IN_MILLISECONDS)
                DrawPower();
            return;
        }

        events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (_phase == PHASE_SCALPEL && me->HealthBelowPct(70))
            CallMonstrosity();
        else if (_phase == PHASE_MONSTROSITY && !ObjectAccessor::GetCreature(*me, _monstrosity))
        {
            Unleash();
            return;
        }

        while (uint32 eventId = events.ExecuteEvent())
        {
            ExecuteEvent(eventId);
            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        BreakWill(me);
        DoMeleeAttackIfReady();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_AMBER_SCALPEL:
                StartScalpel();
                events.ScheduleEvent(EVENT_AMBER_SCALPEL, 45s);
                break;
            case EVENT_PARASITIC_GROWTH:
                if (Player* target = DCPandariaHOF::PickVictim(me, 100.0f, SPELL_RESHAPE_LIFE))
                {
                    DCPandaria::SayIfText(me, TALK_PARASITIC_GROWTH);
                    DoCast(target, SPELL_PARASITIC_GROWTH);
                }
                events.ScheduleEvent(EVENT_PARASITIC_GROWTH, 35s, 50s);
                break;
            case EVENT_RESHAPE_LIFE:
                Reshape();
                events.ScheduleEvent(EVENT_RESHAPE_LIFE, _phase == PHASE_LAST ? 15s : 50s);
                break;
            default:
                break;
        }
    }

    // The buttons of a construct. False: this player is none.
    bool CanBreakFree(Player const* player) const
    {
        Construct const* construct = Find(player);
        return construct && construct->Age >= BreakFreeAfter && _phase != PHASE_LAST;
    }

    void BreakFree(Player* player)
    {
        player->RemoveAurasDueToSpell(SPELL_RESHAPE_LIFE);
    }

    void StopExplosion(Player* player)
    {
        Construct* construct = Find(player);
        if (!construct || !construct->ExplodesIn)
            return;

        construct->ExplodesIn = 0;
        player->InterruptNonMeleeSpells(false, DCPandariaHOF::SpellFor(player, SPELL_AMBER_EXPLOSION));
        ChangeWill(player, -int32(StruggleCost));
    }

    Creature* FindPool(Player const* player, float radius) const
    {
        Creature* nearest = nullptr;
        for (ObjectGuid const& guid : _burning)
            if (Creature* pool = ObjectAccessor::GetCreature(*me, guid))
                if (player->IsWithinDist2d(pool, radius)
                    && (!nearest || player->GetExactDist2d(pool) < player->GetExactDist2d(nearest)))
                    nearest = pool;

        return nearest;
    }

    void EatPool(Player* player, float radius)
    {
        Creature* pool = Find(player) ? FindPool(player, radius) : nullptr;
        if (!pool)
            return;

        std::erase(_burning, pool->GetGUID());
        pool->DespawnOrUnsummon();
        ChangeWill(player, int32(AmberGain));
    }

    // A creature that hits a construct in melee breaks its will.
    void BreakWill(Creature* attacker)
    {
        Player* victim = attacker->GetVictim() ? attacker->GetVictim()->ToPlayer() : nullptr;
        if (!victim || !attacker->isAttackReady() || !attacker->IsWithinMeleeRange(victim) || !Find(victim))
            return;

        attacker->CastSpell(victim, SPELL_DESTROY_WILL, true);
        ChangeWill(victim, -(DCPandariaHOF::IsBot(victim) ? 10 : 40));
    }

    // Living Amber out of a pool of the fight. Not more than the raid can still kill.
    void RaiseLivingAmber(Position const& place)
    {
        if (!me->IsEngaged() || CountSummons(NPC_LIVING_AMBER) >= LivingAmberLimit)
            return;

        if (Creature* amber = me->SummonCreature(NPC_LIVING_AMBER, place, TEMPSUMMON_MANUAL_DESPAWN))
            amber->AI()->DoZoneInCombat();
    }

    void ForgetPool(ObjectGuid const& guid)
    {
        std::erase(_burning, guid);
    }

private:
    void Greet(uint32 diff)
    {
        _greetTimer += diff;
        if (_greeted || _greetTimer < 1 * IN_MILLISECONDS)
            return;

        _greetTimer = 0;
        if (Fighters(90.0f).empty())
            return;

        _greeted = true;
        DCPandaria::SayIfText(me, TALK_INTRO);
    }

    Construct const* Find(Player const* player) const
    {
        for (Construct const& construct : _constructs)
            if (construct.Player == player->GetGUID())
                return &construct;

        return nullptr;
    }

    Construct* Find(Player const* player)
    {
        return const_cast<Construct*>(std::as_const(*this).Find(player));
    }

    std::size_t CountSummons(uint32 entry) const
    {
        std::size_t count = 0;
        for (ObjectGuid const& guid : summons)
            if (guid.GetEntry() == entry)
                if (Creature const* summon = ObjectAccessor::GetCreature(*me, guid))
                    if (summon->IsAlive())
                        ++count;

        return count;
    }

    void StartScalpel()
    {
        std::vector<Player*> const targets = DCPandariaHOF::PickRunners(me, 100.0f, 1, SPELL_RESHAPE_LIFE);
        if (targets.empty())
            return;

        DCPandaria::SayIfText(me, TALK_AMBER_SCALPEL);
        Creature* scalpel = me->SummonCreature(NPC_AMBER_SCALPEL, *targets.front(), TEMPSUMMON_TIMED_DESPAWN,
            11 * IN_MILLISECONDS);
        if (!scalpel)
            return;

        scalpel->AI()->SetGUID(targets.front()->GetGUID());
        DCPandariaHOF::FaceNow(me, scalpel);
        DoCast(scalpel, SPELL_AMBER_SCALPEL);
        for (Milliseconds delay : { 3000ms, 5500ms, 8000ms })
            _roomEvents.ScheduleEvent(EVENT_LIVING_AMBER, delay);
    }

    void RaiseFromPuddle()
    {
        std::erase_if(_molten, [this](ObjectGuid const& guid) { return !ObjectAccessor::GetCreature(*me, guid); });
        if (_molten.empty())
            return;

        ObjectGuid const guid = Acore::Containers::SelectRandomContainerElement(_molten);
        std::erase(_molten, guid);
        if (Creature* puddle = ObjectAccessor::GetCreature(*me, guid))
        {
            RaiseLivingAmber(puddle->GetPosition());
            puddle->DespawnOrUnsummon();
        }
    }

    void LayBurningAmber(Position const& place)
    {
        Creature* pool = me->SummonCreature(NPC_BURNING_AMBER, place, TEMPSUMMON_MANUAL_DESPAWN);
        if (!pool)
            return;

        _burning.push_back(pool->GetGUID());
        if (_burning.size() <= BurningAmberLimit)
            return;

        if (Creature* oldest = ObjectAccessor::GetCreature(*me, _burning.front()))
            oldest->DespawnOrUnsummon();
        _burning.pop_front();
    }

    // Phase one is about the tanks, as long as there is another one to hold him.
    Player* PickForReshape()
    {
        if (_phase == PHASE_SCALPEL)
            for (Player* player : Fighters())
                if (player != me->GetVictim() && !player->IsCharmed() && player->HasTankSpec()
                    && !player->HasAura(SPELL_RESHAPE_LIFE))
                    return player;

        return DCPandariaHOF::PickVictim(me, 150.0f, SPELL_RESHAPE_LIFE);
    }

    void Reshape()
    {
        // Somebody has to be left to hurt him.
        if (_constructs.size() >= std::max<std::size_t>(1, Fighters().size() / 2))
            return;

        Player* target = PickForReshape();
        if (!target)
            return;

        DCPandaria::SayIfText(me, TALK_RESHAPE_LIFE);
        _reshaped = target->GetGUID();
        DoCast(target, SPELL_RESHAPE_LIFE_CHANNEL);
        _roomEvents.ScheduleEvent(EVENT_RESHAPED, 2600ms);
    }

    void MakeConstruct(Player* player)
    {
        if (!player->IsAlive() || player->HasAura(SPELL_RESHAPE_LIFE))
            return;

        // Without the first effect: its faction is not known here, and the player stays a friend of the raid.
        SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(SPELL_RESHAPE_LIFE);
        Aura* aura = spellInfo ? me->AddAura(spellInfo, (1 << EFFECT_1) | (1 << EFFECT_2), player) : nullptr;
        if (!aura)
            return;

        aura->SetCharges(uint8(StartWill));
        Construct construct;
        construct.Player = player->GetGUID();
        _constructs.push_back(construct);

        me->GetThreatMgr().ModifyThreatByPercent(player, -100);
        if (Creature* monstrosity = ObjectAccessor::GetCreature(*me, _monstrosity))
            monstrosity->GetThreatMgr().ModifyThreatByPercent(player, -100);

        if (!DCPandariaHOF::IsBot(player))
            player->GetSession()->SendAreaTriggerMessage(
                "You are a Mutated Construct. The number on Reshape Life is your willpower: do not let it run out!");
    }

    void ChangeWill(Player* player, int32 change)
    {
        Aura* aura = player->GetAura(SPELL_RESHAPE_LIFE);
        if (!aura)
            return;

        int32 const will = int32(aura->GetCharges()) + change;
        aura->SetCharges(uint8(std::clamp<int32>(will, 0, StartWill)));
    }

    // Twice a second: will runs out, explosions build up, and bots do what a player would do with the four buttons.
    void UpdateConstructs()
    {
        for (std::size_t i = 0; i < _constructs.size();)
        {
            Player* player = ObjectAccessor::GetPlayer(*me, _constructs[i].Player);
            Aura* aura = player && player->IsAlive() ? player->GetAura(SPELL_RESHAPE_LIFE) : nullptr;
            if (!aura)
            {
                if (player)
                    player->RemoveAurasDueToSpell(SPELL_RESHAPE_LIFE);
                _constructs.erase(_constructs.begin() + i);
                continue;
            }

            Construct& construct = _constructs[i];
            construct.Age += ConstructStep;
            if (construct.Age % (1 * IN_MILLISECONDS) == 0)
                ChangeWill(player, -1);

            if (!aura->GetCharges())
            {
                _constructs.erase(_constructs.begin() + i);
                player->RemoveAurasDueToSpell(SPELL_RESHAPE_LIFE);
                Unit::Kill(me, player);
                continue;
            }

            // Nothing below changes the list: an explosion can kill a construct, but it is taken out on the next step.
            UpdateExplosion(player, construct);
            if (player->IsAlive() && DCPandariaHOF::IsBot(player))
                PlayConstruct(player, i);
            ++i;
        }
    }

    void UpdateExplosion(Player* player, Construct& construct)
    {
        construct.NextExplosionIn -= std::min(construct.NextExplosionIn, ConstructStep);
        if (construct.ExplodesIn)
        {
            construct.ExplodesIn -= std::min(construct.ExplodesIn, ConstructStep);
            if (construct.ExplodesIn)
                return;

            for (Player* victim : Fighters())
                DCPandariaHOF::StrikeWith(me, victim, SPELL_AMBER_EXPLOSION, 1.0f, EFFECT_0, 40);
            return;
        }

        if (construct.NextExplosionIn)
            return;

        // The cast is for the eyes. Whether it explodes is decided here, or a step to the side would stop it.
        construct.NextExplosionIn = NextExplosion;
        construct.ExplodesIn = ExplosionCast;
        construct.BotStops = roll_chance_i(90);
        player->InterruptNonMeleeSpells(false);
        player->CastSpell(player, SPELL_AMBER_EXPLOSION, false);
    }

    void PlayConstruct(Player* bot, std::size_t index)
    {
        Construct& construct = _constructs[index];
        Aura const* aura = bot->GetAura(SPELL_RESHAPE_LIFE);
        uint32 const will = aura ? aura->GetCharges() : 0;

        if (construct.ExplodesIn && construct.ExplodesIn <= 1500 && construct.BotStops)
            bot->CastSpell(bot, SPELL_STRUGGLE_FOR_CONTROL, true);

        if (will <= 40)
            EatPool(bot, 40.0f);

        // In phase three the button is dead. A bot that finds no pool would be lost, so it comes free all the same.
        if ((_phase != PHASE_LAST && construct.Age >= BreakFreeAfter) || will <= 10)
        {
            BreakFree(bot);
            return;
        }

        construct.StrikeIn -= std::min(construct.StrikeIn, ConstructStep);
        if (construct.StrikeIn)
            return;

        // The monstrosity first: he is shielded as long as it stands.
        Creature* target = ObjectAccessor::GetCreature(*me, _monstrosity);
        if (!target || !target->IsAlive())
            target = me;
        if (!bot->IsWithinCombatRange(target, 12.0f))
            return;

        construct.StrikeIn = BotStrikePause;
        bot->CastSpell(target, SPELL_AMBER_STRIKE, true);
    }

    void CallMonstrosity()
    {
        _phase = PHASE_MONSTROSITY;
        DCPandaria::SayIfText(me, TALK_MONSTROSITY);
        if (Creature* monstrosity = me->SummonCreature(NPC_AMBER_MONSTROSITY, MonstrosityPlace,
            TEMPSUMMON_MANUAL_DESPAWN))
        {
            _monstrosity = monstrosity->GetGUID();
            me->AddAura(SPELL_AMBER_CARAPACE, me);
            monstrosity->AI()->DoZoneInCombat();
        }
    }

    void Unleash()
    {
        if (!me->IsEngaged() || _phase != PHASE_MONSTROSITY)
            return;

        _phase = PHASE_MOVING;
        _moveTimer = 0;
        _monstrosity.Clear();
        DCPandaria::SayIfText(me, TALK_LAST_PHASE);
        events.CancelEvent(EVENT_AMBER_SCALPEL);
        me->InterruptNonMeleeSpells(true);
        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MovePoint(PointMiddle, SanctumCenter);
    }

    void DrawPower()
    {
        _phase = PHASE_LAST;
        me->SetReactState(REACT_AGGRESSIVE);
        me->RemoveAurasDueToSpell(SPELL_AMBER_CARAPACE);
        DoCastSelf(SPELL_DRAW_POWER);
        me->AddAura(SPELL_CONCENTRATED_MUTATION, me);

        std::list<Creature*> pools;
        me->GetCreatureListWithEntryInGrid(pools, NPC_AMBER_POOL_STALKER, 150.0f);
        _pools.clear();
        for (Creature* pool : pools)
        {
            _pools.push_back(pool->GetGUID());
            pool->CastSpell(me, SPELL_DRAW_POWER_POOL, false);
        }

        events.RescheduleEvent(EVENT_RESHAPE_LIFE, 8s);
        _roomEvents.ScheduleEvent(EVENT_VOLLEY, 6s);
        if (IsHeroic())
            _roomEvents.ScheduleEvent(EVENT_GLOBULES, 12s);
    }

    void Volley()
    {
        std::vector<Player*> const fighters = Fighters();
        if (fighters.empty())
            return;

        Player* target = Acore::Containers::SelectRandomContainerElement(fighters);
        Creature* nearest = nullptr;
        for (ObjectGuid const& guid : _pools)
            if (Creature* pool = ObjectAccessor::GetCreature(*me, guid))
                if (pool->IsWithinDist(target, PoolRange)
                    && (!nearest || pool->GetExactDist2d(target) < nearest->GetExactDist2d(target)))
                    nearest = pool;

        if (!nearest)
            return;

        DCPandariaHOF::FaceNow(nearest, target);
        nearest->CastSpell(target, SPELL_AMBER_VOLLEY, true);
        nearest->CastSpell(nearest, SPELL_VOLATILE_AMBER, true);
    }

    void SendGlobules()
    {
        if (_pools.size() < 2 || CountSummons(NPC_AMBER_GLOBULE))
            return;

        std::vector<Player*> targets = DCPandariaHOF::PickRunners(me, SanctumRadius, 2);
        std::erase_if(targets, [](Player const* player) { return DCPandariaHOF::IsBot(player); });
        if (targets.empty())
            return;

        // Two after one player also meet, if he runs well.
        Acore::Containers::RandomShuffle(_pools);
        for (std::size_t i = 0; i < 2; ++i)
            if (Creature* pool = ObjectAccessor::GetCreature(*me, _pools[i]))
                if (Creature* globule = me->SummonCreature(NPC_AMBER_GLOBULE, *pool, TEMPSUMMON_TIMED_DESPAWN,
                    45 * IN_MILLISECONDS))
                    globule->AI()->SetGUID(targets[i % targets.size()]->GetGUID());
    }

    void ExecuteRoomEvent(uint32 eventId)
    {
        switch (eventId)
        {
            case EVENT_LIVING_AMBER:
                RaiseFromPuddle();
                break;
            case EVENT_RESHAPED:
                if (Player* player = ObjectAccessor::GetPlayer(*me, _reshaped))
                    MakeConstruct(player);
                _reshaped.Clear();
                break;
            case EVENT_CONSTRUCTS:
                UpdateConstructs();
                _roomEvents.ScheduleEvent(EVENT_CONSTRUCTS, Milliseconds(ConstructStep));
                break;
            case EVENT_VOLLEY:
                Volley();
                _roomEvents.ScheduleEvent(EVENT_VOLLEY, 2s);
                break;
            case EVENT_GLOBULES:
                SendGlobules();
                _roomEvents.ScheduleEvent(EVENT_GLOBULES, 16s, 24s);
                break;
            default:
                break;
        }
    }

    void ClearPlayers()
    {
        for (uint32 spellId : { SPELL_RESHAPE_LIFE, SPELL_RESHAPE_LIFE_CHANNEL, SPELL_PARASITIC_GROWTH,
            SPELL_AMBER_BEACON, SPELL_AMBER_ENCASED })
            DCPandariaHOF::RemoveAuraFromPlayers(me, spellId);
    }

public:
    // A puddle under the beam.
    void LayMoltenAmber(Position const& place)
    {
        if (Creature* puddle = me->SummonCreature(NPC_MOLTEN_AMBER, place, TEMPSUMMON_TIMED_DESPAWN,
            20 * IN_MILLISECONDS))
            _molten.push_back(puddle->GetGUID());
    }

private:
    EventMap _roomEvents;
    UnsokPhases _phase = PHASE_SCALPEL;
    std::vector<Construct> _constructs;
    std::deque<ObjectGuid> _burning;
    std::vector<ObjectGuid> _molten;
    std::vector<ObjectGuid> _pools;
    ObjectGuid _reshaped;
    ObjectGuid _monstrosity;
    uint32 _greetTimer = 0;
    uint32 _moveTimer = 0;
    bool _greeted = false;
};

namespace
{
// The boss of the map a unit is on, or of a creature he has summoned.
boss_amber_shaper_unsok* GetUnsok(WorldObject const* object)
{
    InstanceScript* instance = object->GetInstanceScript();
    Creature* boss = instance ? instance->GetCreature(DATA_UNSOK_BOSS) : nullptr;
    return boss ? dynamic_cast<boss_amber_shaper_unsok*>(boss->AI()) : nullptr;
}

bool IsConstruct(Unit const* unit)
{
    return unit && unit->IsPlayer() && unit->HasAura(SPELL_RESHAPE_LIFE);
}
}

// 62510 - Amber Scalpel: the end of the beam. It goes after one player and leaves amber behind.
struct npc_unsok_amber_scalpel : public ScriptedAI
{
    npc_unsok_amber_scalpel(Creature* creature) : ScriptedAI(creature)
    {
        DCPandariaHOF::MakeProp(me);

        // A runner is faster than the beam.
        me->SetSpeed(MOVE_WALK, 0.75f);
        me->SetSpeed(MOVE_RUN, 0.75f);
    }

    void AttackStart(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void SetGUID(ObjectGuid const& guid, int32 /*id*/) override
    {
        Player* target = ObjectAccessor::GetPlayer(*me, guid);
        if (!target)
            return;

        _target = guid;
        _wanders = DCPandariaHOF::IsBot(target);
        if (!_wanders)
            me->GetMotionMaster()->MoveFollow(target, 0.0f, 0.0f);
    }

    void UpdateAI(uint32 diff) override
    {
        _timer += diff;
        if (_timer < 1 * IN_MILLISECONDS)
            return;

        _timer = 0;
        if (boss_amber_shaper_unsok* unsok = GetUnsok(me))
            unsok->LayMoltenAmber(me->GetPosition());

        Player* target = ObjectAccessor::GetPlayer(*me, _target);
        if (!target || !target->IsAlive())
        {
            me->GetMotionMaster()->Clear();
            return;
        }

        // A bot does not run from it: the beam sweeps past.
        if (_wanders)
        {
            Position const place = DCPandariaHOF::PointFrom(target->GetPosition(), 10.0f, DCPandariaHOF::RandomAngle());
            me->GetMotionMaster()->MovePoint(0, place);
        }
    }

private:
    ObjectGuid _target;
    uint32 _timer = 0;
    bool _wanders = false;
};

// 62512 - Burning Amber, 62513 - Molten Amber: amber on the ground.
struct npc_unsok_amber_ground : public ScriptedAI
{
    npc_unsok_amber_ground(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_DISABLE_MOVE);
    }

    void AttackStart(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(me->GetEntry() == NPC_BURNING_AMBER ? SPELL_BURNING_AMBER : SPELL_MOLTEN_AMBER, true);
    }

    void UpdateAI(uint32 diff) override
    {
        // In heroic mode the dead amber gets up again.
        if (!IsHeroic() || me->GetEntry() != NPC_BURNING_AMBER || _risen)
            return;

        _age += diff;
        if (_age < 30 * IN_MILLISECONDS)
            return;

        _risen = true;
        if (boss_amber_shaper_unsok* unsok = GetUnsok(me))
        {
            unsok->ForgetPool(me->GetGUID());
            unsok->RaiseLivingAmber(me->GetPosition());
        }
        me->DespawnOrUnsummon();
    }

private:
    uint32 _age = 0;
    bool _risen = false;
};

// 62691 - Living Amber
struct npc_unsok_living_amber : public ScriptedAI
{
    npc_unsok_living_amber(Creature* creature) : ScriptedAI(creature)
    {
        me->ApplySpellImmune(0, IMMUNITY_STATE, SPELL_AURA_MOD_TAUNT, true);
        me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_ATTACK_ME, true);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_CORROSIVE_AURA, true);
        if (Player* target = DCPandariaHOF::PickVictim(me, 100.0f, SPELL_RESHAPE_LIFE))
        {
            me->GetThreatMgr().AddThreat(target, 10000.0f);
            AttackStart(target);
        }
    }

    void JustDied(Unit* /*killer*/) override
    {
        // The pool it leaves is laid by the boss.
        DoCastSelf(SPELL_BURST, true);
    }

    void UpdateAI(uint32 /*diff*/) override
    {
        if (UpdateVictim())
            DoMeleeAttackIfReady();
    }
};

// 62711 - Amber Monstrosity
struct npc_unsok_amber_monstrosity : public ScriptedAI
{
    npc_unsok_amber_monstrosity(Creature* creature) : ScriptedAI(creature)
    {
        // Only a construct stops its explosion.
        me->ApplySpellImmune(0, IMMUNITY_MECHANIC, MECHANIC_INTERRUPT, true);
        me->ApplySpellImmune(0, IMMUNITY_MECHANIC, MECHANIC_SILENCE, true);
        me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_INTERRUPT_CAST, true);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        _events.ScheduleEvent(EVENT_AMBER_EXPLOSION, 10s);
        _events.ScheduleEvent(EVENT_MASSIVE_STOMP, 18s, 25s);
        _events.ScheduleEvent(EVENT_FLING, 25s, 40s);
    }

    void JustDied(Unit* /*killer*/) override
    {
        DCPandaria::SayIfText(me, TALK_MONSTROSITY_DEATH);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_AMBER_EXPLOSION:
                    DCPandaria::SayIfText(me, TALK_MONSTROSITY_EXPLOSION);
                    DoCastSelf(SPELL_AMBER_EXPLOSION);
                    _events.ScheduleEvent(EVENT_AMBER_EXPLOSION, 46s);
                    break;
                case EVENT_MASSIVE_STOMP:
                    DoCastSelf(SPELL_MASSIVE_STOMP);
                    _events.ScheduleEvent(EVENT_MASSIVE_STOMP, 15s, 29s);
                    break;
                case EVENT_FLING:
                    Fling();
                    _events.ScheduleEvent(EVENT_FLING, 35s);
                    break;
                case EVENT_LANDING:
                    me->CastSpell(_landing.GetPositionX(), _landing.GetPositionY(), _landing.GetPositionZ(),
                        SPELL_ROUGH_LANDING, true);
                    break;
                default:
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        if (boss_amber_shaper_unsok* unsok = GetUnsok(me))
            unsok->BreakWill(me);
        DoMeleeAttackIfReady();
    }

private:
    // Its victim flies over to another player; both and everybody next to them are hurt and stunned.
    void Fling()
    {
        Player* victim = me->GetVictim() ? me->GetVictim()->ToPlayer() : nullptr;
        if (!victim || !me->IsWithinMeleeRange(victim))
            return;

        Player* goal = nullptr;
        bool otherTank = false;
        for (Player* player : DCPandariaHOF::PickVictims(me, 60.0f, MAXRAIDSIZE))
        {
            if (player == victim)
                continue;

            if (!goal)
                goal = player;
            otherTank = otherTank || (player->HasTankSpec() && !IsConstruct(player));
        }

        if (!goal)
            return;

        _landing = goal->GetPosition();
        victim->GetMotionMaster()->MoveJump(_landing, 30.0f, 12.0f);
        if (otherTank)
            me->GetThreatMgr().ModifyThreatByPercent(victim, -100);
        _events.ScheduleEvent(EVENT_LANDING, 1500ms);
    }

    EventMap _events;
    Position _landing;
};

// 73332 - Volatile Amber Globule (heroic): two of them. They destroy each other, or the one they follow.
struct npc_unsok_amber_globule : public ScriptedAI
{
    npc_unsok_amber_globule(Creature* creature) : ScriptedAI(creature)
    {
        DCPandariaHOF::MakeProp(me);
        me->SetSpeed(MOVE_WALK, 0.65f);
        me->SetSpeed(MOVE_RUN, 0.65f);
    }

    void AttackStart(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void SetGUID(ObjectGuid const& guid, int32 /*id*/) override
    {
        Player* target = ObjectAccessor::GetPlayer(*me, guid);
        if (!target)
            return;

        _target = guid;
        DoCastSelf(SPELL_AMBER_GLOBULE, true);
        DCPandariaHOF::HoldAura(me, target, SPELL_AMBER_BEACON, 45s);
        me->GetMotionMaster()->MoveFollow(target, 0.0f, 0.0f);
    }

    void UpdateAI(uint32 diff) override
    {
        _timer += diff;
        if (_gone || _timer < 250)
            return;

        _timer = 0;
        Player* target = ObjectAccessor::GetPlayer(*me, _target);
        if (!target || !target->IsAlive())
        {
            Vanish();
            return;
        }

        // The search finds this globule too.
        std::list<Creature*> globules;
        me->GetCreatureListWithEntryInGrid(globules, NPC_AMBER_GLOBULE, 4.0f);
        for (Creature* other : globules)
        {
            auto* globule = other != me ? dynamic_cast<npc_unsok_amber_globule*>(other->AI()) : nullptr;
            if (!globule)
                continue;

            globule->Vanish();
            Vanish();
            return;
        }

        if (me->GetExactDist2d(target) < 2.0f)
            Explode();
    }

    void Vanish()
    {
        _gone = true;
        if (Player* target = ObjectAccessor::GetPlayer(*me, _target))
            target->RemoveAurasDueToSpell(SPELL_AMBER_BEACON);
        me->DespawnOrUnsummon(500ms);
    }

private:
    void Explode()
    {
        // Not its third effect: that one kills the caster, and nobody should have to answer for it.
        SpellInfo const* encased = sSpellMgr->GetSpellInfo(SPELL_AMBER_ENCASED);
        for (Player* player : DCPandariaHOF::GetFighters(me->GetMap(), *me, 5.0f))
            if (encased)
                me->AddAura(encased, (1 << EFFECT_0) | (1 << EFFECT_1), player);

        DoCastSelf(SPELL_AMBERGEDDON, true);
        Vanish();
    }

    ObjectGuid _target;
    uint32 _timer = 0;
    bool _gone = false;
};

// 122398 - Amber Explosion. A construct's own cast hurts nobody: the boss hurts the raid when it is not stopped.
class spell_unsok_amber_explosion : public SpellScript
{
    PrepareSpellScript(spell_unsok_amber_explosion);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        if (GetCaster()->IsPlayer())
            targets.clear();
    }

    void SpareBots()
    {
        if (Unit* target = GetHitUnit())
            SetHitDamage(DCPandariaHOF::SpareBot(target, GetHitDamage(), 40));
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_unsok_amber_explosion::FilterTargets,
            EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
        OnHit += SpellHitFn(spell_unsok_amber_explosion::SpareBots);
    }
};

// 121995 - Amber Scalpel, four times a second under the beam
class spell_unsok_amber_scalpel : public SpellScript
{
    PrepareSpellScript(spell_unsok_amber_scalpel);

    void SpareBots()
    {
        if (Unit* target = GetHitUnit())
            SetHitDamage(DCPandariaHOF::SpareBot(target, GetHitDamage(), 6));
    }

    void Register() override
    {
        OnHit += SpellHitFn(spell_unsok_amber_scalpel::SpareBots);
    }
};

// 122389 - Amber Strike, the construct's first button
class spell_unsok_amber_strike : public SpellScript
{
    PrepareSpellScript(spell_unsok_amber_strike);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DESTABILIZE, SPELL_AMBER_EXPLOSION });
    }

    SpellCastResult CheckConstruct()
    {
        if (!IsConstruct(GetCaster()))
            return SPELL_FAILED_CASTER_AURASTATE;

        return GetExplTargetUnit() && GetExplTargetUnit()->IsPlayer() ? SPELL_FAILED_TARGET_FRIENDLY : SPELL_CAST_OK;
    }

    void HandleHit()
    {
        Unit* target = GetHitUnit();
        if (!target)
            return;

        GetCaster()->AddAura(SPELL_DESTABILIZE, target);
        Spell const* cast = target->GetCurrentSpell(CURRENT_GENERIC_SPELL);
        if (cast && cast->GetSpellInfo()->Id == DCPandariaHOF::SpellFor(target, SPELL_AMBER_EXPLOSION))
            target->InterruptNonMeleeSpells(false);
    }

    void Register() override
    {
        OnCheckCast += SpellCheckCastFn(spell_unsok_amber_strike::CheckConstruct);
        OnHit += SpellHitFn(spell_unsok_amber_strike::HandleHit);
    }
};

// 122395 - Struggle for Control, the second button
class spell_unsok_struggle_for_control : public SpellScript
{
    PrepareSpellScript(spell_unsok_struggle_for_control);

    SpellCastResult CheckConstruct()
    {
        return IsConstruct(GetCaster()) ? SPELL_CAST_OK : SPELL_FAILED_CASTER_AURASTATE;
    }

    void HandleAfterCast()
    {
        if (Player* player = GetCaster()->ToPlayer())
            if (boss_amber_shaper_unsok* unsok = GetUnsok(player))
                unsok->StopExplosion(player);
    }

    void Register() override
    {
        OnCheckCast += SpellCheckCastFn(spell_unsok_struggle_for_control::CheckConstruct);
        AfterCast += SpellCastFn(spell_unsok_struggle_for_control::HandleAfterCast);
    }
};

// 123156 - Consume Amber, the third button
class spell_unsok_consume_amber : public SpellScript
{
    PrepareSpellScript(spell_unsok_consume_amber);

    SpellCastResult CheckPool()
    {
        Player* player = GetCaster()->ToPlayer();
        boss_amber_shaper_unsok* unsok = player && IsConstruct(player) ? GetUnsok(player) : nullptr;
        return unsok && unsok->FindPool(player, 8.0f) ? SPELL_CAST_OK : SPELL_FAILED_BAD_TARGETS;
    }

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.clear();
    }

    void HandleAfterCast()
    {
        if (Player* player = GetCaster()->ToPlayer())
            if (boss_amber_shaper_unsok* unsok = GetUnsok(player))
                unsok->EatPool(player, 8.0f);
    }

    void Register() override
    {
        OnCheckCast += SpellCheckCastFn(spell_unsok_consume_amber::CheckPool);
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_unsok_consume_amber::FilterTargets,
            EFFECT_0, TARGET_UNIT_DEST_AREA_ENTRY);
        AfterCast += SpellCastFn(spell_unsok_consume_amber::HandleAfterCast);
    }
};

// 123060 - Break Free, the fourth button
class spell_unsok_break_free : public SpellScript
{
    PrepareSpellScript(spell_unsok_break_free);

    SpellCastResult CheckTime()
    {
        Player* player = GetCaster()->ToPlayer();
        boss_amber_shaper_unsok* unsok = player && IsConstruct(player) ? GetUnsok(player) : nullptr;
        return unsok && unsok->CanBreakFree(player) ? SPELL_CAST_OK : SPELL_FAILED_NOT_READY;
    }

    void HandleAfterCast()
    {
        GetCaster()->RemoveAurasDueToSpell(SPELL_RESHAPE_LIFE);
    }

    void Register() override
    {
        OnCheckCast += SpellCheckCastFn(spell_unsok_break_free::CheckTime);
        AfterCast += SpellCastFn(spell_unsok_break_free::HandleAfterCast);
    }
};

// 122532 - Burst: hurts players, heals the other Living Ambers
class spell_unsok_burst : public SpellScript
{
    PrepareSpellScript(spell_unsok_burst);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject const* target)
        {
            Creature const* creature = target->ToCreature();
            return !creature || creature->GetEntry() != NPC_LIVING_AMBER || !creature->IsAlive();
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_unsok_burst::FilterTargets, EFFECT_1,
            TARGET_UNIT_DEST_AREA_ENTRY);
    }
};

// 121949 - Parasitic Growth: every heal feeds it.
class spell_unsok_parasitic_growth : public AuraScript
{
    PrepareAuraScript(spell_unsok_parasitic_growth);

    void HandlePeriodic(AuraEffect const* aurEff)
    {
        uint32 const health = GetTarget()->GetHealth();
        if (_lastHealth && health > _lastHealth && _growth < 8)
        {
            ++_growth;
            if (AuraEffect* effect = GetEffect(aurEff->GetEffIndex()))
            {
                if (!_base)
                    _base = effect->GetAmount();
                effect->ChangeAmount(_base + _base * _growth / 8);
            }
        }

        // The tick comes after this.
        _lastHealth = health > uint32(aurEff->GetAmount()) ? health - uint32(aurEff->GetAmount()) : 1;
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_unsok_parasitic_growth::HandlePeriodic, EFFECT_0,
            SPELL_AURA_PERIODIC_DAMAGE);
    }

    uint32 _lastHealth = 0;
    int32 _base = 0;
    int32 _growth = 0;
};

void AddSC_boss_unsok_dc()
{
    RegisterHOFCreatureAI(boss_amber_shaper_unsok);
    RegisterHOFCreatureAI(npc_unsok_amber_scalpel);
    RegisterHOFCreatureAI(npc_unsok_amber_ground);
    RegisterHOFCreatureAI(npc_unsok_living_amber);
    RegisterHOFCreatureAI(npc_unsok_amber_monstrosity);
    RegisterHOFCreatureAI(npc_unsok_amber_globule);
    RegisterSpellScript(spell_unsok_amber_explosion);
    RegisterSpellScript(spell_unsok_amber_scalpel);
    RegisterSpellScript(spell_unsok_amber_strike);
    RegisterSpellScript(spell_unsok_struggle_for_control);
    RegisterSpellScript(spell_unsok_consume_amber);
    RegisterSpellScript(spell_unsok_break_free);
    RegisterSpellScript(spell_unsok_burst);
    RegisterSpellScript(spell_unsok_parasitic_growth);
}
