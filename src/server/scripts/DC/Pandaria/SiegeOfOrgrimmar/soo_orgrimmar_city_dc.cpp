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
 * Siege of Orgrimmar - Before and in the city: from the beach to General Nazgrim's door
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/SiegeOfOrgrimmar/siege_of_orgrimmar.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   npc_soo_shore_shaman               creature 72367
 *   npc_soo_shore_bonecrusher          creature 72354
 *   npc_soo_shore_grunt                creatures 72350, 72351, 72365
 *   npc_soo_shore_cannon               creature 72358
 *   npc_soo_shore_spike_mine           creature 72656
 *   npc_soo_shore_pressure_mine        creature 72910
 *   npc_soo_city_sniper                creature 72261
 *   npc_soo_city_blademaster           creature 72131
 *   npc_soo_city_shaman                creature 72451
 *   npc_soo_city_wolf                  creature 72452
 *   npc_soo_city_poison_totem          creature 72562
 *   npc_soo_city_grunt                 creature 72412
 *   npc_soo_city_overseer              creatures 72421, 72455, 72490, 72496
 *   npc_soo_city_treasury_guard        creature 72434
 *   npc_soo_city_mokvar                creature 72433
 *   npc_soo_city_shadowmage            creature 72150
 *   npc_soo_city_runthak               creature 72191
 *   npc_soo_city_demolisher            creature 72194
 *   npc_soo_city_doomlord              creature 72564
 *   npc_soo_city_groldar               creature 72145
 *   npc_soo_city_eitrigg               creature 72432
 *   npc_soo_city_aysa                  creature 72438
 *   npc_soo_city_prisoner              creatures 72483, 72484, 72485, 72492, 72493
 *   npc_soo_city_citizen               creature 72498
 *   npc_soo_city_caged                 creatures 72486, 72640
 *   npc_soo_city_resistance_totem      creature 72643
 *   npc_soo_city_gamon                 creature 72192
 *   go_soo_city_cage                   gameobjects 221563, 221564
 *   spell_soo_sniped                   spell 146743
 *
 * The raid lands on the beach and silences seven cannons with the mines of the Dragonmaw. That calls the allies whose
 * leader starts the battle against Galakras. Behind the gates of Orgrimmar it frees prisoners in the Valley of
 * Strength, meets Eitrigg before the Dark Shamans, passes Runthak's demolishers and Gamon in his chains, and goes down
 * through the Cleft of Shadow to the barracks of General Nazgrim.
 *
 * DC deltas vs LoA:
 *   * A spike mine answers to a click (MoP: spell click) and takes the cannon beside it along. If nobody clicks, one
 *     goes off by itself once the Dragonmaw around the cannon are dead: after 8 seconds, with a player there after 30.
 *   * The cannons count themselves (LoA: the instance script). A pressure mine goes off once, a second after somebody
 *     has come near.
 *   * Cannoneers and flagbearers fight like the grunts. LoA gives them no abilities.
 *   * The snipers behind Galakras do not shoot bots, and only those who are still there when the time is over.
 *   * Bribe: only players, never bots. It heals, as in MoP, and ends at the half of the player's health.
 *   * Prisoners go one after the other to their points. In a raid of bots the cages and Gamon's chains open by
 *     themselves. The totem of the freed shaman is there again after a restart.
 *   * Gamon starts no fight on his way and waits for the raid. He goes for Nazgrim when the raid does. If they lose, he
 *     is back in his chains after a minute (LoA: two hours).
 *   * Bots lose only a share of their health to what a player avoids.
 *   * No achievements. The Dancing Flames have no script: their spell has no picture here.
 */

#include "Containers.h"
#include "CreatureScript.h"
#include "GameObjectAI.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "TemporarySummon.h"
#include "Vehicle.h"
#include "siege_of_orgrimmar_dc.h"
#include "../pandaria_script_helpers.h"

using namespace SiegeOfOrgrimmar;
using namespace DCPandariaSoO;

namespace
{
enum CitySpells : uint32
{
    // The beach
    SPELL_HEALING_TIDE_TOTEM        = 146722,       // creature 73086
    SPELL_CHAIN_HEAL                = 146728,
    SPELL_TIDAL_WAVE                = 149187,
    SPELL_TIDAL_WAVE_HIT            = 149188,
    SPELL_TIDAL_WAVE_LOOK           = 148519,
    SPELL_SHATTERING_ROAR           = 146897,
    SPELL_FRACTURE                  = 147202,
    SPELL_FRACTURE_STUN             = 147200,
    SPELL_THROW_AXE                 = 147669,
    SPELL_SPIKE_MINE                = 145740,       // the look of a mine
    SPELL_SPIKE_MINE_DETONATION     = 145752,
    SPELL_SNIPED                    = 146743,

    // The city
    SPELL_BLIND_STRIKE              = 141189,
    SPELL_BLIND_CLEAVE              = 141192,
    SPELL_LAVA_BURST                = 142338,
    SPELL_ELECTRIFIED_GROUND        = 145547,
    SPELL_POISON_BOLT               = 145548,
    SPELL_POISON_BOLT_TOTEM         = 145549,       // creature 72562
    SPELL_REND                      = 140276,
    SPELL_SIT                       = 149278,
    SPELL_CLEAVE                    = 15284,        // stock
    SPELL_CHARGE                    = 22120,        // stock
    SPELL_MORTAL_STRIKE             = 15708,        // stock
    SPELL_THREATENING_SHOUT         = 78710,
    SPELL_SLAVE_CHAINS              = 145744,
    SPELL_ENRAGE                    = 145554,
    SPELL_COIN_TOSS                 = 145552,
    SPELL_BRIBE                     = 145553,
    SPELL_MIND_SPIKE                = 145550,
    SPELL_SHADOWFLAME               = 145551,
    SPELL_BONECRACKER               = 145568,
    SPELL_HURL_BOULDER              = 145569,
    SPELL_CONTROL_DEMON             = 145646,
    SPELL_CRIPPLE                   = 11443,        // stock
    SPELL_CURSE_OF_TONGUES          = 15470,        // stock
    SPELL_SHADOW_BOLT_VOLLEY        = 145658,
    SPELL_RESISTANCE_TOTEM_AURA     = 145730,
    SPELL_GAMON_STATE               = 145662,
    SPELL_GAMON_CHAIN_1             = 145669,
    SPELL_GAMON_CHAIN_2             = 145670,

    // Stock pictures: MoP's cannon just vanishes, and its mines go off without a warning.
    VISUAL_EXPLOSION                = 34602,
    VISUAL_SMOKE                    = 56118
};

enum CityTexts
{
    SAY_FIRST                       = 0,
    SAY_SECOND,
    SAY_THIRD,
    SAY_FOURTH,
    SAY_FIFTH,

    SAY_GAMON_THANKS                = 0,
    SAY_GAMON_HATRED,
    SAY_GAMON_FALLEN,
    SAY_GAMON_NEVER_AGAIN,
    SAY_GAMON_SKULLS,
    SAY_GAMON_ENDS_HERE,
    SAY_GAMON_WILL_SAVE_US,
    SAY_GAMON_AGGRO_FIRST,
    SAY_GAMON_AGGRO_LAST            = 9,
    SAY_GAMON_NAZGRIM,
    SAY_GAMON_LEGACY
};

enum CityEvents
{
    EVENT_ABILITY_1                 = 1,
    EVENT_ABILITY_2,
    EVENT_ABILITY_3
};

enum CityActions
{
    ACTION_LIGHT_FUSE               = 50,
    ACTION_KOMAK_IS_DEAD,
    ACTION_PRISONERS_FIGHT,
    ACTION_PRISONERS_LEAVE,

    // From boss_general_nazgrim_dc.cpp
    ACTION_GAMON_RETREAT            = ACTION_PART_2,
    ACTION_GAMON_OUTRO              = ACTION_PART_2 + 1
};

enum CityPoints
{
    POINT_WAY                       = 100,          // the first point of a way
    POINT_JUMP                      = 200,
    POINT_CORPSE                    = 201
};

uint32 const CannonCount = 7;
uint32 const GamonsAxe = 63252;

// The data brings everybody back after two hours. Who has left the city does not return in this raid.
Seconds const ForGood = Seconds(WEEK);
// Back in his chains after a fight that is lost.
Seconds const GamonsReturn = 1min;

std::vector<uint32> const ShoreGuards =
{
    NPC_DRAGONMAW_TIDAL_SHAMAN, NPC_DRAGONMAW_CANNONEER, NPC_DRAGONMAW_BONECRUSHER, NPC_DRAGONMAW_ELITE_GRUNT,
    NPC_DRAGONMAW_FLAGBEARER
};

std::vector<uint32> const MojkasPrisoners =
{
    NPC_SHIMRA, NPC_TRAK_GEN, NPC_ZAZO, NPC_GOMA, NPC_SAROK
};

std::vector<Position> const AysaWay =
{
    { 1486.87f, -4413.73f, 25.34f, 0.28f },
    { 1494.12f, -4410.41f, 23.91f, 0.10f }
};
Position const AysaJump         = { 1436.42f, -4425.73f, 25.45f, 1.62f };
Position const AysaAtJi         = { 1538.95f, -4406.34f, 18.33f, 0.07f };

// Out of the city.
std::vector<Position> const PrisonersWay =
{
    { 1545.54f, -4402.91f, 18.23f, 0.0f },
    { 1491.09f, -4417.91f, 24.01f, 0.0f }
};

std::vector<Position> const CitizensWay =
{
    { 1567.16f, -4411.70f, 16.01f, 0.0f },
    { 1545.54f, -4402.91f, 18.23f, 0.0f },
    { 1491.09f, -4417.91f, 24.01f, 0.0f }
};

// Where the freed shaman puts his totem, before the arena of the Dark Shamans.
Position const TotemPlace       = { 1573.47f, -4354.36f, 20.96f, 4.03f };

// From the auction house down to Nazgrim.
std::vector<Position> const GamonsWay =
{
    { 1862.99f, -4516.67f,  24.05f, 0.0f },
    { 1894.81f, -4484.95f,  23.67f, 0.0f },
    { 1892.33f, -4466.21f,  21.92f, 0.0f },
    { 1897.02f, -4430.05f,  15.10f, 0.0f },
    { 1882.23f, -4419.87f,  10.90f, 0.0f },
    { 1852.95f, -4418.31f,   5.58f, 0.0f },
    { 1836.98f, -4398.86f,   3.97f, 0.0f },
    { 1806.79f, -4348.62f, -10.62f, 0.0f },
    { 1799.88f, -4354.10f, -10.97f, 0.0f },
    { 1788.70f, -4365.92f, -15.82f, 0.0f },
    { 1796.45f, -4391.32f, -17.46f, 0.0f },
    { 1812.07f, -4410.18f, -18.19f, 0.0f },
    { 1818.53f, -4425.23f, -20.01f, 0.0f },
    { 1828.05f, -4448.19f, -27.50f, 0.0f },
    { 1831.20f, -4471.44f, -27.99f, 0.0f },
    { 1796.26f, -4484.48f, -27.83f, 0.0f },
    { 1779.53f, -4492.05f, -23.97f, 0.0f },
    { 1762.82f, -4502.22f, -28.45f, 0.0f },
    { 1752.63f, -4508.88f, -35.49f, 0.0f },
    { 1715.72f, -4534.44f, -39.75f, 0.0f },
    { 1692.02f, -4542.29f, -47.48f, 0.0f },
    { 1657.00f, -4577.33f, -59.57f, 0.0f },
    { 1630.82f, -4586.34f, -62.64f, 0.0f },
    { 1592.10f, -4616.08f, -66.71f, 0.0f }
};

// The way behind the towers, which the snipers hold until Galakras is dead: 200 by 100 yards (area trigger 9357).
bool IsBeforeSnipers(Position const& place)
{
    float const angle = 0.1834f;
    float const x = place.GetPositionX() - 1387.71f;
    float const y = place.GetPositionY() + 4709.70f;
    return std::abs(x * std::cos(angle) + y * std::sin(angle)) < 100.0f
        && std::abs(y * std::cos(angle) - x * std::sin(angle)) < 50.0f
        && std::abs(place.GetPositionZ() - 30.58f) < 70.0f;
}

bool IsEventDone(Creature* creature, uint32 type)
{
    InstanceScript* instance = creature->GetInstanceScript();
    return instance && instance->GetData(type) == DONE;
}

bool HasPlayerNear(Creature* creature, float radius)
{
    return !GetFighters(creature->GetMap(), creature->GetPosition(), radius).empty();
}

// Tells all living creatures of a kind around the sender.
void SendActionToAll(Creature* sender, std::vector<uint32> const& entries, float radius, int32 action)
{
    std::list<Creature*> creatures;
    sender->GetCreatureListWithEntryInGrid(creatures, entries, radius);
    for (Creature* creature : creatures)
        SendAction(creature, action);
}
}

// The base of those who fight here.
struct SoOCityTrashAI : public ScriptedAI
{
    SoOCityTrashAI(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        events.Reset();
        scheduler.CancelAll();
    }

    void JustEngagedWith(Unit* who) override
    {
        ScheduleAbilities(who);
    }

    // A bot does not step out of what a player avoids.
    void DamageDealt(Unit* victim, uint32& damage, DamageEffectType type, SpellSchoolMask /*schoolMask*/) override
    {
        if (type == SPELL_DIRECT_DAMAGE)
            damage = uint32(SpareBot(victim, int32(damage), _botHealthPct));
        // Runthak's Bonecracker runs for 30 s
        else if (type == DOT)
            damage = uint32(SpareBot(victim, int32(damage), 3));
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
        if (!UpdateVictim() || _aim.IsRunning(me))
            return;

        events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 const eventId = events.ExecuteEvent())
        {
            UseAbility(eventId);
            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        UpdateMelee();
    }

protected:
    virtual void ScheduleAbilities(Unit* /*who*/) { }
    virtual void UseAbility(uint32 /*eventId*/) { }
    virtual void UpdateMelee()
    {
        DoMeleeAttackIfReady();
    }

    // At a player other than the victim, those who are no tanks first.
    Player* PickEnemy(float radius)
    {
        std::vector<Player*> const players = PickVictims(me, radius, 1);
        return players.empty() ? nullptr : players.front();
    }

    void CastAtAnyone(uint32 spellId, float radius)
    {
        if (Player* player = PickEnemy(radius))
            DoCast(player, spellId);
    }

    AimedCast _aim;
    int32 _botHealthPct = 25;
};

// The base of those who walk away or along: from point to point of their way.
struct SoOCityWalkerAI : public ScriptedAI
{
    SoOCityWalkerAI(Creature* creature) : ScriptedAI(creature) { }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE || id != POINT_WAY + _next)
            return;

        ++_next;
        scheduler.Schedule(1ms, [this](TaskContext /*context*/)
        {
            GoOn();
        });
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
        if (UpdateVictim())
            DoMeleeAttackIfReady();
    }

protected:
    virtual void OnWayDone() { }

    void Walk(std::vector<Position> const& way)
    {
        _way = &way;
        _next = 0;
        me->SetWalk(false);
        GoOn();
    }

    void GoOn()
    {
        if (!_way)
            return;

        if (_next < _way->size())
            me->GetMotionMaster()->MovePoint(POINT_WAY + _next, (*_way)[_next]);
        else
        {
            _way = nullptr;
            OnWayDone();
        }
    }

    // The way has to be one of the tables above.
    std::vector<Position> const* _way = nullptr;
    uint32 _next = 0;
};

// ---------------------------------------------------------------------------------------------------------------------
// The beach
// ---------------------------------------------------------------------------------------------------------------------

// 72367 - Dragonmaw Tidal Shaman
struct npc_soo_shore_shaman : public SoOCityTrashAI
{
    npc_soo_shore_shaman(Creature* creature) : SoOCityTrashAI(creature) { }

    void ScheduleAbilities(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_ABILITY_1, 12s);
        events.ScheduleEvent(EVENT_ABILITY_2, 5500ms);
        events.ScheduleEvent(EVENT_ABILITY_3, 9s);
    }

    void UseAbility(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_ABILITY_1:
                if (Player* target = PickEnemy(40.0f))
                    _aim.Start(me, target, SPELL_TIDAL_WAVE);
                events.ScheduleEvent(EVENT_ABILITY_1, 12s);
                break;
            case EVENT_ABILITY_2:
                if (Unit* friendly = DoSelectLowestHpFriendly(40.0f, 1000))
                    DoCast(friendly, SPELL_CHAIN_HEAL);
                events.ScheduleEvent(EVENT_ABILITY_2, 10500ms, 12s);
                break;
            case EVENT_ABILITY_3:
                DoCastSelf(SPELL_HEALING_TIDE_TOTEM);
                events.ScheduleEvent(EVENT_ABILITY_3, 15s);
                break;
            default:
                break;
        }
    }

    // The wave runs 40 yards straight ahead. The effect of its spell has no target the client knows.
    void OnSpellCast(SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id != SPELL_TIDAL_WAVE)
            return;

        Position const end = PointFrom(me->GetPosition(), 40.0f, me->GetOrientation());
        me->CastSpell(end.GetPositionX(), end.GetPositionY(), end.GetPositionZ(), SPELL_TIDAL_WAVE_LOOK, true);

        int32 const damage = Scaled(me->GetMap()->Is25ManRaid() ? 165750.0f : 146250.0f);
        for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), 40.0f))
            if (DistanceToRay(me->GetPosition(), me->GetOrientation(), player->GetPosition()) < 4.0f)
                StrikeFor(me, player, SPELL_TIDAL_WAVE_HIT, SpareBot(player, damage, 20));
    }
};

// 72354 - Dragonmaw Bonecrusher
struct npc_soo_shore_bonecrusher : public SoOCityTrashAI
{
    npc_soo_shore_bonecrusher(Creature* creature) : SoOCityTrashAI(creature) { }

    void ScheduleAbilities(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_ABILITY_1, 6s);
        events.ScheduleEvent(EVENT_ABILITY_2, 8s);
    }

    void UseAbility(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_ABILITY_1:
                _botHealthPct = 25;
                DoCastSelf(SPELL_SHATTERING_ROAR);
                events.ScheduleEvent(EVENT_ABILITY_1, 10s);
                break;
            case EVENT_ABILITY_2:
                // Eight seconds on its victim, which cannot move. It can be interrupted.
                _botHealthPct = 8;
                if (DoCastVictim(SPELL_FRACTURE) == SPELL_CAST_OK)
                    me->CastSpell(me->GetVictim(), SPELL_FRACTURE_STUN, true);
                events.ScheduleEvent(EVENT_ABILITY_2, 9s, 15s);
                break;
            default:
                break;
        }
    }

    void OnChannelFinished(SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id == SpellFor(me, SPELL_FRACTURE))
            FreeVictims();
    }

    void OnSpellFailed(SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id == SpellFor(me, SPELL_FRACTURE))
            FreeVictims();
    }

    void JustDied(Unit* /*killer*/) override
    {
        FreeVictims();
    }

private:
    void FreeVictims()
    {
        uint32 const stun = SpellFor(me, SPELL_FRACTURE_STUN);
        for (auto const& ref : me->GetMap()->GetPlayers())
            if (Player* player = ref.GetSource())
                player->RemoveAurasDueToSpell(stun, me->GetGUID());
    }
};

// 72350, 72351, 72365 - Dragonmaw Elite Grunt, Flagbearer, Cannoneer
struct npc_soo_shore_grunt : public SoOCityTrashAI
{
    npc_soo_shore_grunt(Creature* creature) : SoOCityTrashAI(creature) { }

    void ScheduleAbilities(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_ABILITY_1, 2500ms, 10s);
    }

    void UseAbility(uint32 /*eventId*/) override
    {
        CastAtAnyone(SPELL_THROW_AXE, 45.0f);
        events.ScheduleEvent(EVENT_ABILITY_1, 4s, 10s);
    }
};

// 72358 - Kor'kron Cannon. It stands still until a mine takes it along; the last of the seven calls the allies.
struct npc_soo_shore_cannon : public ScriptedAI
{
    npc_soo_shore_cannon(Creature* creature) : ScriptedAI(creature)
    {
        MakeProp(me);
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_LIGHT_FUSE || !me->IsAlive())
            return;

        me->CastSpell(me, VISUAL_EXPLOSION, true);
        me->KillSelf();
        me->DespawnOrUnsummon(3s);
    }

    void JustDied(Unit* /*killer*/) override
    {
        InstanceScript* instance = me->GetInstanceScript();
        if (!instance)
            return;

        uint32 const count = instance->GetData(DATA_BEACH_CANNONS_COUNT) + 1;
        instance->SetData(DATA_BEACH_CANNONS_COUNT, count);
        if (count >= CannonCount)
            instance->SetData(DATA_GALAKRAS_PRE_EVENT, DONE);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        _checkTime += diff;
        if (_checkTime < CheckMs)
            return;

        _checkTime = 0;
        // Back after the raid is through (its time to respawn is over).
        if (IsEventDone(me, DATA_GALAKRAS_PRE_EVENT))
        {
            me->DespawnOrUnsummon(1ms);
            return;
        }

        if (!HasPlayerNear(me, 40.0f) || IsGuarded())
        {
            _freeTime = 0;
            return;
        }

        _freeTime += CheckMs;
        uint32 const patience = HasHuman(me->GetMap(), me->GetPosition(), 60.0f) ? 30000 : 8000;
        if (_freeTime < patience)
            return;

        // Nobody has clicked one of the mines.
        _freeTime = 0;
        if (Creature* mine = me->FindNearestCreature(NPC_SPIKE_MINE, MineReach))
            SendAction(mine, ACTION_LIGHT_FUSE);
        else
            DoAction(ACTION_LIGHT_FUSE);
    }

    static constexpr float MineReach = 12.0f;

private:
    static constexpr uint32 CheckMs = 2000;

    bool IsGuarded() const
    {
        std::list<Creature*> guards;
        me->GetCreatureListWithEntryInGrid(guards, ShoreGuards, 20.0f);
        return std::any_of(guards.begin(), guards.end(), [](Creature* guard)
        {
            return guard->IsAlive();
        });
    }

    uint32 _checkTime = 0;
    uint32 _freeTime = 0;
};

// 72656 - Spike Mine: a pile beside the cannon. Five seconds after the click it goes off.
struct npc_soo_shore_spike_mine : public ScriptedAI
{
    npc_soo_shore_spike_mine(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatMovement(false);
    }

    void InitializeAI() override
    {
        ScriptedAI::InitializeAI();
        JustRespawned();
    }

    void JustRespawned() override
    {
        _isBurning = false;
        if (!IsEventDone(me, DATA_GALAKRAS_PRE_EVENT))
            me->SetNpcFlag(UNIT_NPC_FLAG_GOSSIP);
    }

    void DamageDealt(Unit* victim, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*schoolMask*/) override
    {
        damage = uint32(SpareBot(victim, int32(damage), 25));
    }

    void sGossipHello(Player* player) override
    {
        CloseGossipMenuFor(player);
        LightFuse();
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_LIGHT_FUSE)
            LightFuse();
    }

    void OnSpellCast(SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id != SPELL_SPIKE_MINE_DETONATION)
            return;

        if (Creature* cannon = FindCannon())
            SendAction(cannon, ACTION_LIGHT_FUSE);
        me->DespawnOrUnsummon(2s);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }
    void UpdateAI(uint32 /*diff*/) override { }

private:
    Creature* FindCannon() const
    {
        return me->FindNearestCreature(NPC_BEACH_CANNON, npc_soo_shore_cannon::MineReach);
    }

    void LightFuse()
    {
        if (_isBurning)
            return;

        me->RemoveNpcFlag(UNIT_NPC_FLAG_GOSSIP);
        _isBurning = FindCannon() && DoCastSelf(SPELL_SPIKE_MINE_DETONATION) == SPELL_CAST_OK;
    }

    bool _isBurning = false;
};

// 72910 - Pressure Mine, along the waterline. The bomb belongs to the look of its spell. It smokes for a second before
// it goes off.
struct npc_soo_shore_pressure_mine : public ScriptedAI
{
    npc_soo_shore_pressure_mine(Creature* creature) : ScriptedAI(creature)
    {
        MakeProp(me);
    }

    void DamageDealt(Unit* victim, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*schoolMask*/) override
    {
        damage = uint32(SpareBot(victim, int32(damage), 20));
    }

    void Reset() override
    {
        ShowLook(me, SPELL_SPIKE_MINE);
    }

    void JustRespawned() override
    {
        _isLit = false;
        _isDone = false;
        Reset();
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        _checkTime += diff;
        if (_isLit)
        {
            if (_checkTime < IN_MILLISECONDS || _isDone)
                return;

            _isDone = true;
            me->CastSpell(me, SPELL_SPIKE_MINE_DETONATION, true);
            me->DespawnOrUnsummon(2s);
            return;
        }

        if (_checkTime < 500)
            return;

        _checkTime = 0;
        if (HasPlayerNear(me, 3.0f))
        {
            _isLit = true;
            me->AddAura(VISUAL_SMOKE, me);
        }
    }

private:
    uint32 _checkTime = 0;
    bool _isLit = false;
    bool _isDone = false;
};

// 72261 - Kor'kron Elite Sniper: they hold the way behind the towers until Galakras is dead.
struct npc_soo_city_sniper : public ScriptedAI
{
    npc_soo_city_sniper(Creature* creature) : ScriptedAI(creature) { }

    void AttackStart(Unit* /*victim*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        _checkTime += diff;
        if (_checkTime < IN_MILLISECONDS)
            return;

        _checkTime = 0;
        InstanceScript* instance = me->GetInstanceScript();
        if (!instance || instance->GetBossState(DATA_GALAKRAS) == DONE)
            return;

        for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), 150.0f))
            if (!IsBot(player) && IsBeforeSnipers(player->GetPosition()) && !HasAuraFor(player, SPELL_SNIPED))
                player->AddAura(SpellFor(me, SPELL_SNIPED), player);
    }

private:
    uint32 _checkTime = 0;
};

// 146743 - Sniped!: who is still there after five seconds is shot.
class spell_soo_sniped : public AuraScript
{
    PrepareAuraScript(spell_soo_sniped);

    void Shoot(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Unit* target = GetTarget();
        if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_EXPIRE || !target->IsAlive()
            || !IsBeforeSnipers(target->GetPosition()))
            return;

        if (Creature* sniper = target->FindNearestCreature(NPC_KORKRON_ELITE_SNIPER, 150.0f))
            sniper->CastSpell(target, SPELL_SNIPED, true);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_soo_sniped::Shoot, EFFECT_1, SPELL_AURA_DUMMY,
            AURA_EFFECT_HANDLE_REAL);
    }
};

// ---------------------------------------------------------------------------------------------------------------------
// The Valley of Strength
// ---------------------------------------------------------------------------------------------------------------------

// 72131 - Blind Blademaster: he does not move and strikes where he hears something, or thinks he does.
struct npc_soo_city_blademaster : public SoOCityTrashAI
{
    npc_soo_city_blademaster(Creature* creature) : SoOCityTrashAI(creature)
    {
        me->SetCombatMovement(false);
        _botHealthPct = 20;
    }

    void ScheduleAbilities(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_ABILITY_1, 1500ms);
        events.ScheduleEvent(EVENT_ABILITY_2, 8s);
        scheduler.Schedule(1s, [this](TaskContext context)
        {
            // Nobody shoots him from afar.
            if (!HasPlayerNear(me, 40.0f))
                EnterEvadeMode(EVADE_REASON_OTHER);
            else
                context.Repeat(1s);
        });
    }

    void UseAbility(uint32 eventId) override
    {
        if (eventId == EVENT_ABILITY_1)
        {
            _aim.Start(me, frand(0.0f, 2.0f * float(M_PI)), SPELL_BLIND_STRIKE);
            events.ScheduleEvent(EVENT_ABILITY_1, 3500ms);
        }
        else
        {
            DoCastSelf(SPELL_BLIND_CLEAVE);
            events.ScheduleEvent(EVENT_ABILITY_2, 8s);
        }
    }

    void UpdateMelee() override { }
};

// 72451 - Kor'kron Dark Shaman. Half of them ride a wolf that stands under them.
struct npc_soo_city_shaman : public SoOCityTrashAI
{
    npc_soo_city_shaman(Creature* creature) : SoOCityTrashAI(creature) { }

    void Reset() override
    {
        SoOCityTrashAI::Reset();
        scheduler.Schedule(1500ms, [this](TaskContext /*context*/)
        {
            if (me->IsEngaged() || me->GetVehicle())
                return;

            Creature* wolf = me->FindNearestCreature(NPC_KORKRON_DIRE_WOLF, 5.0f);
            if (wolf && wolf->GetVehicleKit() && !wolf->GetVehicleKit()->IsVehicleInUse())
                me->CastSpell(wolf, VEHICLE_SPELL_RIDE_HARDCODED, true);
        });
    }

    // A rider gets no way home. Reset puts him back on the wolf.
    void EnterEvadeMode(EvadeReason why) override
    {
        me->ExitVehicle();
        SoOCityTrashAI::EnterEvadeMode(why);
    }

    void ScheduleAbilities(Unit* who) override
    {
        events.ScheduleEvent(EVENT_ABILITY_1, 1500ms);
        events.ScheduleEvent(EVENT_ABILITY_2, 10s);
        events.ScheduleEvent(EVENT_ABILITY_3, 5s);

        if (Creature* wolf = me->GetVehicleCreatureBase())
            if (!wolf->IsEngaged() && wolf->IsAIEnabled && who)
                wolf->AI()->AttackStart(who);
    }

    void JustSummoned(Creature* summon) override
    {
        summon->SetInCombatWithZone();
    }

    void UseAbility(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_ABILITY_1:
                CastAtAnyone(SPELL_LAVA_BURST, 30.0f);
                events.ScheduleEvent(EVENT_ABILITY_1, 2500ms, 4s);
                break;
            case EVENT_ABILITY_2:
                DoCastSelf(SPELL_ELECTRIFIED_GROUND);
                events.ScheduleEvent(EVENT_ABILITY_2, 10s, 12s);
                break;
            case EVENT_ABILITY_3:
                DoCastSelf(SPELL_POISON_BOLT_TOTEM);
                events.ScheduleEvent(EVENT_ABILITY_3, 15s);
                break;
            default:
                break;
        }
    }
};

// 72452 - Kor'kron Dire Wolf
struct npc_soo_city_wolf : public SoOCityTrashAI
{
    npc_soo_city_wolf(Creature* creature) : SoOCityTrashAI(creature) { }

    void ScheduleAbilities(Unit* who) override
    {
        events.ScheduleEvent(EVENT_ABILITY_1, 2500ms);

        if (Vehicle* vehicle = me->GetVehicleKit())
            if (Unit* rider = vehicle->GetPassenger(0))
                if (Creature* shaman = rider->ToCreature())
                    if (!shaman->IsEngaged() && shaman->IsAIEnabled && who)
                        shaman->AI()->AttackStart(who);
    }

    void UseAbility(uint32 /*eventId*/) override
    {
        DoCastVictim(SPELL_REND);
        events.ScheduleEvent(EVENT_ABILITY_1, 6500ms, 10s);
    }
};

// 72562 - Poison Bolt Totem
struct npc_soo_city_poison_totem : public ScriptedAI
{
    npc_soo_city_poison_totem(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatMovement(false);
        MakeSteadfast(me);
        me->SetControlled(true, UNIT_STATE_ROOT);
        scheduler.Schedule(1s, [this](TaskContext context)
        {
            DoCastSelf(SPELL_POISON_BOLT);
            context.Repeat(2600ms);
        });
    }

    void DamageDealt(Unit* victim, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*schoolMask*/) override
    {
        damage = uint32(SpareBot(victim, int32(damage), 30));
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }
};

// 72412 - Kor'kron Grunt
struct npc_soo_city_grunt : public SoOCityTrashAI
{
    npc_soo_city_grunt(Creature* creature) : SoOCityTrashAI(creature) { }

    void ScheduleAbilities(Unit* /*who*/) override
    {
        RemoveAuraFor(me, SPELL_SIT);
        me->SetStandState(UNIT_STAND_STATE_STAND);
        events.ScheduleEvent(EVENT_ABILITY_1, 2500ms, 6s);
    }

    void UseAbility(uint32 /*eventId*/) override
    {
        DoCastVictim(SPELL_CLEAVE);
        events.ScheduleEvent(EVENT_ABILITY_1, 4500ms, 12s);
    }
};

// 72421, 72455, 72490, 72496 - Kor'kron Overseer; Komak, who holds Ji; Mojka and Thathung with their prisoners
struct npc_soo_city_overseer : public SoOCityTrashAI
{
    npc_soo_city_overseer(Creature* creature) : SoOCityTrashAI(creature) { }

    void Reset() override
    {
        SoOCityTrashAI::Reset();
        if (me->GetEntry() == NPC_OVERSEER_THATUNG)
            scheduler.Schedule(1500ms, [this](TaskContext /*context*/)
            {
                DoCastSelf(SPELL_SLAVE_CHAINS);
            });
    }

    // Somebody has come up the way to Komak.
    void DoAction(int32 action) override
    {
        if (action != ACTION_START_INTRO || _hasSpoken || me->GetEntry() != NPC_OVERSEER_KOMAK)
            return;

        _hasSpoken = true;
        Say(500ms, DATA_KOMAK, SAY_FIRST);
        Say(6500ms, DATA_KOMAK, SAY_SECOND);
        Say(17700ms, DATA_AYSA, SAY_SECOND);
        Say(22700ms, DATA_AYSA, SAY_THIRD);
    }

    void ScheduleAbilities(Unit* who) override
    {
        if (who)
            DoCast(who, SPELL_CHARGE);
        events.ScheduleEvent(EVENT_ABILITY_1, 15s);
        events.ScheduleEvent(EVENT_ABILITY_2, 4500ms);
        events.ScheduleEvent(EVENT_ABILITY_3, 11s);

        if (me->GetEntry() == NPC_OVERSEER_MOJKA)
        {
            SetEventDone(DATA_MOJKA_PRISONERS_COMBAT);
            SendActionToAll(me, MojkasPrisoners, 60.0f, ACTION_PRISONERS_FIGHT);
        }
    }

    void JustDied(Unit* /*killer*/) override
    {
        switch (me->GetEntry())
        {
            case NPC_OVERSEER_KOMAK:
                if (InstanceScript* instance = me->GetInstanceScript())
                    SendAction(FindCreature(instance, DATA_AYSA), ACTION_KOMAK_IS_DEAD);
                break;
            case NPC_OVERSEER_MOJKA:
                SetEventDone(DATA_MOJKA_PRISONERS_LEAVE);
                SendActionToAll(me, MojkasPrisoners, 100.0f, ACTION_PRISONERS_LEAVE);
                break;
            case NPC_OVERSEER_THATUNG:
                SetEventDone(DATA_THATUNG_PRISONERS_LEAVE);
                SendActionToAll(me, { NPC_THERAMORE_CITIZEN }, 100.0f, ACTION_PRISONERS_LEAVE);
                break;
            default:
                break;
        }
    }

    void UseAbility(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_ABILITY_1:
                CastAtAnyone(SPELL_CHARGE, 25.0f);
                events.ScheduleEvent(EVENT_ABILITY_1, 15s);
                break;
            case EVENT_ABILITY_2:
                DoCastVictim(SPELL_MORTAL_STRIKE);
                events.ScheduleEvent(EVENT_ABILITY_2, 7s);
                break;
            case EVENT_ABILITY_3:
                DoCastSelf(SPELL_THREATENING_SHOUT);
                events.ScheduleEvent(EVENT_ABILITY_3, 11s);
                break;
            default:
                break;
        }
    }

private:
    void Say(Milliseconds time, uint32 speaker, uint8 group)
    {
        me->m_Events.AddEventAtOffset([this, speaker, group]()
        {
            if (InstanceScript* instance = me->GetInstanceScript())
                if (me->IsAlive())
                    DCPandaria::SayIfText(FindCreature(instance, speaker), group);
        }, time);
    }

    void SetEventDone(uint32 type)
    {
        if (InstanceScript* instance = me->GetInstanceScript())
            instance->SetData(type, DONE);
    }

    bool _hasSpoken = false;
};

// 72434 - Treasury Guard
struct npc_soo_city_treasury_guard : public SoOCityTrashAI
{
    npc_soo_city_treasury_guard(Creature* creature) : SoOCityTrashAI(creature) { }

    void Reset() override
    {
        SoOCityTrashAI::Reset();
        _isEnraged = false;
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/,
        SpellSchoolMask /*schoolMask*/) override
    {
        if (_isEnraged || !me->HealthBelowPctDamaged(60, damage))
            return;

        _isEnraged = true;
        DoCastSelf(SPELL_ENRAGE, true);
    }

private:
    bool _isEnraged = false;
};

// 72433 - Mokvar the Treasurer: he buys a player for half a minute.
struct npc_soo_city_mokvar : public SoOCityTrashAI
{
    npc_soo_city_mokvar(Creature* creature) : SoOCityTrashAI(creature) { }

    void Reset() override
    {
        SoOCityTrashAI::Reset();
        RemoveAuraFromPlayers(me, SPELL_BRIBE);
    }

    void ScheduleAbilities(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_ABILITY_1, 1500ms);
        events.ScheduleEvent(EVENT_ABILITY_2, 12s);
        scheduler.Schedule(500ms, [this](TaskContext context)
        {
            // The bribed come to their senses at the half of their health.
            for (Player* player : GetFighters(me->GetMap(), me->GetPosition()))
                if (HasAuraFor(player, SPELL_BRIBE) && player->HealthBelowPct(50))
                    RemoveAuraFor(player, SPELL_BRIBE);
            context.Repeat(500ms);
        });
    }

    void JustDied(Unit* /*killer*/) override
    {
        RemoveAuraFromPlayers(me, SPELL_BRIBE);
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id == SpellFor(me, SPELL_BRIBE) && target->IsAlive())
            target->SetHealth(target->GetMaxHealth());
    }

    void UseAbility(uint32 eventId) override
    {
        if (eventId == EVENT_ABILITY_1)
        {
            CastAtAnyone(SPELL_COIN_TOSS, 30.0f);
            events.ScheduleEvent(EVENT_ABILITY_1, 2500ms, 3s);
            return;
        }

        // Bots do not spare one of their own, and nobody frees a bot.
        if (Player* player = PickFighter(me->GetMap(), me->GetPosition(), 60.0f, [this](Player* fighter)
            { return !IsBot(fighter) && fighter != me->GetVictim() && !fighter->IsCharmed(); }))
            DoCast(player, SPELL_BRIBE);
        events.ScheduleEvent(EVENT_ABILITY_2, 15s);
    }
};

// 72150 - Kor'kron Shadowmage, in the valley and in the Cleft of Shadow
struct npc_soo_city_shadowmage : public SoOCityTrashAI
{
    npc_soo_city_shadowmage(Creature* creature) : SoOCityTrashAI(creature) { }

    void ScheduleAbilities(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_ABILITY_1, 1500ms);
        events.ScheduleEvent(EVENT_ABILITY_2, 11s);
    }

    // Gamon alone does not get past them.
    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*type*/,
        SpellSchoolMask /*schoolMask*/) override
    {
        if (attacker && !attacker->GetCharmerOrOwnerPlayerOrPlayerItself() && me->HealthBelowPct(70))
            damage = 0;
    }

    void UseAbility(uint32 eventId) override
    {
        if (eventId == EVENT_ABILITY_1)
        {
            CastAtAnyone(SPELL_MIND_SPIKE, 40.0f);
            events.ScheduleEvent(EVENT_ABILITY_1, 2500ms, 3s);
        }
        else
        {
            if (Unit* victim = me->GetVictim())
                _aim.Start(me, victim, SPELL_SHADOWFLAME);
            events.ScheduleEvent(EVENT_ABILITY_2, 12500ms);
        }
    }
};

// ---------------------------------------------------------------------------------------------------------------------
// The people of the valley
// ---------------------------------------------------------------------------------------------------------------------

// 72438 - Aysa: she waits for the raid before the valley and gets Ji out once Komak is dead.
struct npc_soo_city_aysa : public SoOCityWalkerAI
{
    npc_soo_city_aysa(Creature* creature) : SoOCityWalkerAI(creature)
    {
        scheduler.Schedule(1s, [this](TaskContext context)
        {
            if (_hasStarted)
                return;

            if (!HasPlayerNear(me, 20.0f))
            {
                context.Repeat(1s);
                return;
            }

            _hasStarted = true;
            DCPandaria::SayIfText(me, SAY_FIRST);
            me->GetMotionMaster()->MoveJump(AysaJump, 10.0f, 10.0f, POINT_JUMP);
        });
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_KOMAK_IS_DEAD || _isAtJi)
            return;

        _hasStarted = true;
        _isAtJi = true;
        _way = nullptr;
        me->SetWalk(false);
        me->GetMotionMaster()->MovePoint(POINT_JUMP, AysaAtJi);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        SoOCityWalkerAI::MovementInform(type, id);
        if (id != POINT_JUMP)
            return;

        if (type == EFFECT_MOTION_TYPE && !_isAtJi)
            scheduler.Schedule(1ms, [this](TaskContext /*context*/)
            {
                if (!_isAtJi)
                    Walk(AysaWay);
            });
        else if (type == POINT_MOTION_TYPE && _isAtJi)
        {
            DCPandaria::SayIfText(me, SAY_FOURTH);
            scheduler.Schedule(13600ms, [this](TaskContext /*context*/)
            {
                DCPandaria::SayIfText(me, SAY_FIFTH);
            });
            scheduler.Schedule(15600ms, [this](TaskContext /*context*/)
            {
                CarryJi();
            });
        }
    }

protected:
    void OnWayDone() override
    {
        if (!_isAtJi)
            return;

        if (InstanceScript* instance = me->GetInstanceScript())
            if (Creature* ji = FindCreature(instance, DATA_JI))
                ji->DespawnOrUnsummon(1ms, ForGood);
        me->DespawnOrUnsummon(1ms, ForGood);
    }

private:
    void CarryJi()
    {
        if (InstanceScript* instance = me->GetInstanceScript())
            if (Creature* ji = FindCreature(instance, DATA_JI))
                ji->CastSpell(me, VEHICLE_SPELL_RIDE_HARDCODED, true);
        Walk(PrisonersWay);
    }

    bool _hasStarted = false;
    bool _isAtJi = false;
};

// 72483, 72484, 72485, 72492, 72493 - those Mojka has beaten: Sarok, Zazo, Goma, Shimra, Trak'gen
struct npc_soo_city_prisoner : public SoOCityWalkerAI
{
    npc_soo_city_prisoner(Creature* creature) : SoOCityWalkerAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        // Passive and without a way home: a stray blow would keep the raid in combat with them.
        me->SetImmuneToPC(true);
        scheduler.Schedule(1s, 3s, [this](TaskContext context)
        {
            if (IsEventDone(me, DATA_MOJKA_PRISONERS_LEAVE) && !_isFree)
            {
                // Freed before the last restart.
                me->DespawnOrUnsummon(1ms, ForGood);
                return;
            }

            if (_isFree)
                return;

            me->HandleEmoteCommand(EMOTE_ONESHOT_ATTACK_UNARMED);
            context.Repeat(2s, 5s);
        });
    }

    void DoAction(int32 action) override
    {
        if (_isFree)
            return;

        if (action == ACTION_PRISONERS_FIGHT)
            DCPandaria::SayIfText(me, SAY_FIRST);
        else if (action == ACTION_PRISONERS_LEAVE)
        {
            _isFree = true;
            me->SetFaction(FACTION_FRIENDLY);
            DCPandaria::SayIfText(me, SAY_SECOND);
            if (InstanceScript* instance = me->GetInstanceScript())
                instance->SetData(DATA_PRISONERS_COUNT, instance->GetData(DATA_PRISONERS_COUNT) + 1);
            Walk(PrisonersWay);
        }
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

protected:
    void OnWayDone() override
    {
        me->DespawnOrUnsummon(1ms, ForGood);
    }

private:
    bool _isFree = false;
};

// 72498 - Theramore Citizen: one of them lies dead at the way in, two are Thathung's.
struct npc_soo_city_citizen : public SoOCityWalkerAI
{
    npc_soo_city_citizen(Creature* creature) : SoOCityWalkerAI(creature),
        _isAlive(creature->GetPositionX() > 1500.0f)
    {
        me->SetReactState(REACT_PASSIVE);
        if (!_isAlive)
            return;

        me->RemoveUnitFlag(UNIT_FLAG_PREVENT_EMOTES_FROM_CHAT_TEXT);
        me->RemoveUnitFlag2(UNIT_FLAG2_FEIGN_DEATH);
        scheduler.Schedule(1s, [this](TaskContext /*context*/)
        {
            if (IsEventDone(me, DATA_THATUNG_PRISONERS_LEAVE) && !_isFree)
                me->DespawnOrUnsummon(1ms, ForGood);
        });
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_PRISONERS_LEAVE || !_isAlive || _isFree)
            return;

        _isFree = true;
        me->SetFaction(FACTION_FRIENDLY);
        RemoveAuraFor(me, SPELL_SLAVE_CHAINS);
        if (me->GetHomePosition().GetPositionX() > 1599.0f)
            DCPandaria::SayIfText(me, SAY_FIRST);
        if (InstanceScript* instance = me->GetInstanceScript())
            instance->SetData(DATA_PRISONERS_COUNT, instance->GetData(DATA_PRISONERS_COUNT) + 1);
        Walk(CitizensWay);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

protected:
    void OnWayDone() override
    {
        me->DespawnOrUnsummon(1ms, ForGood);
    }

private:
    bool const _isAlive;
    bool _isFree = false;
};

// 72486, 72640 - Doyo'da and the Wildhammer Shaman in their cages. The first one who is free sets up a totem against
// the magic of the Dark Shamans.
struct npc_soo_city_caged : public SoOCityWalkerAI
{
    npc_soo_city_caged(Creature* creature) : SoOCityWalkerAI(creature)
    {
        scheduler.Schedule(2s, [this](TaskContext /*context*/)
        {
            // Freed before the last restart. The totem went with it.
            if (_isFree || !IsEventDone(me, DATA_SHAMANS_PRISON))
                return;

            _isFree = true;
            SetUpTotem();
            me->DespawnOrUnsummon(1ms, ForGood);
        });
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_START_INTRO)
        {
            // Sent once a second by everybody who is near the cages.
            if (_hasSpoken || _isFree)
                return;

            _hasSpoken = true;
            DCPandaria::SayIfText(me, SAY_FIRST);
            scheduler.Schedule(10s, [this](TaskContext context)
            {
                if (_isFree)
                    return;

                if (IsRaidOfBots(me->GetMap()) && HasPlayerNear(me, 40.0f))
                    OpenCages();
                else
                    context.Repeat(10s);
            });
            return;
        }

        if (action != ACTION_PRISONERS_LEAVE || _isFree)
            return;

        _isFree = true;
        DCPandaria::SayIfText(me, me->GetEntry() == NPC_DOYODA ? SAY_SECOND : SAY_FIRST);
        if (InstanceScript* instance = me->GetInstanceScript())
        {
            instance->SetData(DATA_SHAMANS_PRISON, DONE);
            instance->SetData(DATA_PRISONERS_COUNT, instance->GetData(DATA_PRISONERS_COUNT) + 1);
        }
        me->SetWalk(false);
        me->GetMotionMaster()->MovePoint(POINT_JUMP, TotemPlace);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE || id != POINT_JUMP)
            return;

        SetUpTotem();
        me->DespawnOrUnsummon(1s, ForGood);
    }

private:
    void OpenCages()
    {
        for (uint32 entry : { GO_KORKRON_CAGE, GO_KORKRON_CAGE_2 })
            if (GameObject* cage = me->FindNearestGameObject(entry, 40.0f))
                cage->AI()->DoAction(ACTION_LIGHT_FUSE);
    }

    // It is nobody's summon: its shaman leaves, the totem stays.
    void SetUpTotem()
    {
        if (!me->FindNearestCreature(NPC_RESISTANCE_TOTEM, 50.0f))
            me->GetMap()->SummonCreature(NPC_RESISTANCE_TOTEM, TotemPlace);
    }

    bool _isFree = false;
    bool _hasSpoken = false;
};

// 72643 - Resistance Totem: players within 150 yards take ten percent less fire, frost and nature damage.
struct npc_soo_city_resistance_totem : public ScriptedAI
{
    npc_soo_city_resistance_totem(Creature* creature) : ScriptedAI(creature)
    {
        MakeProp(me);
        scheduler.Schedule(1s, [this](TaskContext /*context*/)
        {
            DoCastSelf(SPELL_RESISTANCE_TOTEM_AURA);
        });
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }
};

// 221563, 221564 - Kor'kron Cage
struct go_soo_city_cage : public GameObjectAI
{
    go_soo_city_cage(GameObject* go) : GameObjectAI(go) { }

    void InitializeAI() override
    {
        GameObjectAI::InitializeAI();
        InstanceScript* instance = me->GetInstanceScript();
        if (instance && instance->GetData(DATA_SHAMANS_PRISON) == DONE)
        {
            me->SetGoState(GO_STATE_ACTIVE);
            me->SetGameObjectFlag(GO_FLAG_NOT_SELECTABLE);
        }
    }

    bool GossipHello(Player* /*player*/, bool reportUse) override
    {
        if (reportUse)
            return false;

        Open();
        return true;
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_LIGHT_FUSE)
            Open();
    }

private:
    void Open()
    {
        if (me->GetGoState() == GO_STATE_ACTIVE)
            return;

        me->SetGoState(GO_STATE_ACTIVE);
        me->SetGameObjectFlag(GO_FLAG_NOT_SELECTABLE);
        if (InstanceScript* instance = me->GetInstanceScript())
            SendAction(FindCreature(instance,
                me->GetEntry() == GO_KORKRON_CAGE ? DATA_DOYODA : DATA_WILDHAMMER_SHAMAN), ACTION_PRISONERS_LEAVE);
    }
};

// 72432 - Eitrigg, on the way to the Dark Shamans
struct npc_soo_city_eitrigg : public ScriptedAI
{
    npc_soo_city_eitrigg(Creature* creature) : ScriptedAI(creature) { }

    void DoAction(int32 action) override
    {
        if (action != ACTION_START_INTRO || _hasSpoken)
            return;

        _hasSpoken = true;
        DCPandaria::SayIfText(me, SAY_FIRST);
        DCPandaria::SayIfText(me, SAY_SECOND, nullptr, 9600ms);
        DCPandaria::SayIfText(me, SAY_THIRD, nullptr, 15400ms);
    }

private:
    bool _hasSpoken = false;
};

// ---------------------------------------------------------------------------------------------------------------------
// The Drag and the Cleft of Shadow
// ---------------------------------------------------------------------------------------------------------------------

// 72191 - Overlord Runthak: his demolishers fire as long as somebody is on the place before him.
struct npc_soo_city_runthak : public SoOCityTrashAI
{
    npc_soo_city_runthak(Creature* creature) : SoOCityTrashAI(creature) { }

    void DoAction(int32 action) override
    {
        // Sent once a second by everybody on the place.
        if (action != ACTION_START_INTRO || _callTime)
            return;

        _callTime = 2 * IN_MILLISECONDS;
        if (!_hasSpoken)
        {
            _hasSpoken = true;
            DCPandaria::SayIfText(me, SAY_FIRST);
        }

        std::list<Creature*> demolishers;
        me->GetCreatureListWithEntryInGrid(demolishers, NPC_HELLSCREAM_DEMOLISHER, 50.0f);
        for (Creature* demolisher : demolishers)
            if (demolisher->IsAlive() && !demolisher->IsInCombat())
                demolisher->SetInCombatWithZone();
    }

    void UpdateAI(uint32 diff) override
    {
        _callTime -= std::min(_callTime, diff);
        SoOCityTrashAI::UpdateAI(diff);
    }

    void ScheduleAbilities(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_ABILITY_1, 3s);
    }

    void UseAbility(uint32 /*eventId*/) override
    {
        DoCastSelf(SPELL_BONECRACKER);
        events.ScheduleEvent(EVENT_ABILITY_1, 10s, 15s);
    }

private:
    bool _hasSpoken = false;
    uint32 _callTime = 0;
};

// 72194 - Hellscream Demolisher
struct npc_soo_city_demolisher : public SoOCityTrashAI
{
    npc_soo_city_demolisher(Creature* creature) : SoOCityTrashAI(creature)
    {
        me->SetCombatMovement(false);
        // Four of them fire at a raid that stands close together.
        _botHealthPct = 6;
    }

    void ScheduleAbilities(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_ABILITY_1, 1500ms, 4500ms);
    }

    void UseAbility(uint32 /*eventId*/) override
    {
        CastAtAnyone(SPELL_HURL_BOULDER, 100.0f);
        events.ScheduleEvent(EVENT_ABILITY_1, 2s, 2500ms);
    }

    void UpdateMelee() override { }
};

// 72145 - Grol'dar: he holds the Doomlord until it falls.
struct npc_soo_city_groldar : public ScriptedAI
{
    npc_soo_city_groldar(Creature* creature) : ScriptedAI(creature)
    {
        scheduler.Schedule(1500ms, [this](TaskContext /*context*/)
        {
            DoCastSelf(SPELL_CONTROL_DEMON);
        });
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_START_INTRO || _hasSpoken)
            return;

        _hasSpoken = true;
        DCPandaria::SayIfText(me, SAY_FIRST);
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }

private:
    bool _hasSpoken = false;
};

// 72564 - Doomlord
struct npc_soo_city_doomlord : public SoOCityTrashAI
{
    npc_soo_city_doomlord(Creature* creature) : SoOCityTrashAI(creature) { }

    void ScheduleAbilities(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_ABILITY_1, 1500ms, 4500ms);
        events.ScheduleEvent(EVENT_ABILITY_2, 8500ms);
        events.ScheduleEvent(EVENT_ABILITY_3, 12s);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*type*/,
        SpellSchoolMask /*schoolMask*/) override
    {
        if (attacker && !attacker->GetCharmerOrOwnerPlayerOrPlayerItself() && me->HealthBelowPct(70))
            damage = 0;
    }

    void JustDied(Unit* /*killer*/) override
    {
        if (InstanceScript* instance = me->GetInstanceScript())
            if (Creature* groldar = FindCreature(instance, DATA_GROLDAR))
                if (groldar->IsAlive())
                    groldar->KillSelf();
    }

    void UseAbility(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_ABILITY_1:
                DoCastVictim(SPELL_CRIPPLE);
                events.ScheduleEvent(EVENT_ABILITY_1, 6s, 9s);
                break;
            case EVENT_ABILITY_2:
                DoCastSelf(SPELL_SHADOW_BOLT_VOLLEY);
                events.ScheduleEvent(EVENT_ABILITY_2, 9s);
                break;
            case EVENT_ABILITY_3:
                DoCastSelf(SPELL_CURSE_OF_TONGUES);
                events.ScheduleEvent(EVENT_ABILITY_3, 15s);
                break;
            default:
                break;
        }
    }
};

// 72192 - Gamon. Somebody takes the chains off him; he goes with the raid to Nazgrim and fights there.
struct npc_soo_city_gamon : public SoOCityWalkerAI
{
    npc_soo_city_gamon(Creature* creature) : SoOCityWalkerAI(creature)
    {
        JustRespawned();
    }

    void JustRespawned() override
    {
        _isFree = false;
        _isWalking = false;
        _isUnderWay = false;
        _isAtNazgrim = false;
        _isDone = false;
        _next = 0;
        _visitTime = 0;

        me->RestoreFaction();
        me->SetEmoteState(EMOTE_ONESHOT_NONE);
        me->SetVirtualItem(0, 0);
        me->SetReactState(REACT_PASSIVE);
        me->SetStandState(UNIT_STAND_STATE_KNEEL);
        scheduler.CancelAll();
        scheduler.Schedule(1500ms, [this](TaskContext /*context*/)
        {
            if (!_isFree)
                HangUp();
        });
        scheduler.Schedule(1s, [this](TaskContext context)
        {
            Watch();
            context.Repeat(1s);
        });
    }

    void sGossipHello(Player* player) override
    {
        CloseGossipMenuFor(player);
        SetFree();
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_GAMON_RETREAT:
                if (_isAtNazgrim)
                    me->DespawnOrUnsummon(1ms, GamonsReturn);
                break;
            case ACTION_GAMON_OUTRO:
                if (!_isAtNazgrim || !me->IsAlive())
                    break;

                _isDone = true;
                me->SetReactState(REACT_PASSIVE);
                if (InstanceScript* instance = me->GetInstanceScript())
                    if (Creature* nazgrim = FindCreature(instance, DATA_GENERAL_NAZGRIM))
                        me->GetMotionMaster()->MovePoint(POINT_CORPSE, nazgrim->GetPosition());
                break;
            default:
                break;
        }
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        me->SetHomePosition(me->GetPosition());
        DCPandaria::SayIfText(me, uint8(urand(SAY_GAMON_AGGRO_FIRST, SAY_GAMON_AGGRO_LAST)));
    }

    // The fight on the way is over.
    void JustReachedHome() override
    {
        _isUnderWay = false;
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE)
            return;

        if (id == POINT_CORPSE)
        {
            me->SetEmoteState(EMOTE_STATE_LOOT);
            DCPandaria::SayIfText(me, SAY_GAMON_LEGACY);
        }
        else if (id == POINT_WAY + _next)
        {
            ++_next;
            _isUnderWay = false;
        }
    }

private:
    void HangUp()
    {
        std::list<Creature*> bunnies;
        me->GetCreatureListWithEntryInGrid(bunnies, NPC_GAMON_CHAINS_BUNNY, 25.0f);
        // The client draws the chain from the caster of the aura to who wears it.
        uint32 chain = SPELL_GAMON_CHAIN_1;
        for (Creature* bunny : bunnies)
        {
            bunny->AddAura(chain, me);
            chain = SPELL_GAMON_CHAIN_2;
        }
        me->SetNpcFlag(UNIT_NPC_FLAG_GOSSIP);
    }

    // Once a second.
    void Watch()
    {
        if (!_isFree)
        {
            // Nobody in a raid of bots clicks him.
            if (!HasPlayerNear(me, 20.0f) || !IsRaidOfBots(me->GetMap()) || me->FindNearestCreature(
                NPC_HELLSCREAM_DEMOLISHER, 60.0f) || me->FindNearestCreature(NPC_OVERLORD_RUNTHAK, 60.0f))
                _visitTime = 0;
            else if (++_visitTime >= 10)
                SetFree();
            return;
        }

        if (_isDone || !_isWalking || me->IsInCombat() || !me->IsAlive())
            return;

        if (_isAtNazgrim)
        {
            InstanceScript* instance = me->GetInstanceScript();
            if (instance && instance->GetBossState(DATA_GENERAL_NAZGRIM) == IN_PROGRESS)
                if (Creature* nazgrim = FindCreature(instance, DATA_GENERAL_NAZGRIM))
                    AttackStart(nazgrim);
            return;
        }

        if (_isUnderWay)
            return;

        if (_next >= GamonsWay.size())
        {
            Arrive();
            return;
        }

        // He does not run ahead of the raid.
        if (!HasPlayerNear(me, 30.0f) && GetFighters(me->GetMap(), GamonsWay[_next], 30.0f).empty())
            return;

        _isUnderWay = true;
        me->GetMotionMaster()->MovePoint(POINT_WAY + _next, GamonsWay[_next]);
    }

    void SetFree()
    {
        if (_isFree)
            return;

        _isFree = true;
        me->RemoveNpcFlag(UNIT_NPC_FLAG_GOSSIP);
        me->RemoveAurasDueToSpell(SPELL_GAMON_CHAIN_1);
        me->RemoveAurasDueToSpell(SPELL_GAMON_CHAIN_2);
        RemoveAuraFor(me, SPELL_GAMON_STATE);
        me->SetStandState(UNIT_STAND_STATE_STAND);

        Say(1ms, SAY_GAMON_THANKS);
        Say(4s, SAY_GAMON_HATRED);
        Say(11300ms, SAY_GAMON_FALLEN);
        Say(20300ms, SAY_GAMON_NEVER_AGAIN);
        Say(24100ms, SAY_GAMON_SKULLS);
        Say(32700ms, SAY_GAMON_ENDS_HERE);
        Say(37700ms, SAY_GAMON_WILL_SAVE_US);
        scheduler.Schedule(32700ms, [this](TaskContext /*context*/)
        {
            me->SetVirtualItem(0, GamonsAxe);
        });
        scheduler.Schedule(37700ms, [this](TaskContext /*context*/)
        {
            // On the side of all players against the Kor'kron.
            me->SetFaction(FactionOfHelpers);
            me->SetReactState(REACT_DEFENSIVE);
            me->SetWalk(false);
            _isWalking = true;
        });
    }

    void Say(Milliseconds time, uint8 group)
    {
        scheduler.Schedule(time, [this, group](TaskContext /*context*/)
        {
            DCPandaria::SayIfText(me, group);
        });
    }

    void Arrive()
    {
        _isAtNazgrim = true;
        me->SetHomePosition(me->GetPosition());
        InstanceScript* instance = me->GetInstanceScript();
        Creature* nazgrim = instance ? FindCreature(instance, DATA_GENERAL_NAZGRIM) : nullptr;
        if (!nazgrim || !nazgrim->IsAlive())
            return;

        me->SetFacingToObject(nazgrim);
        DCPandaria::SayIfText(me, SAY_GAMON_NAZGRIM);
    }

    static constexpr uint32 FactionOfHelpers = 1665;

    bool _isFree = false;
    bool _isWalking = false;        // the scene is over
    bool _isUnderWay = false;       // to the next point
    bool _isAtNazgrim = false;
    bool _isDone = false;
    uint32 _visitTime = 0;
};

void AddSC_soo_orgrimmar_city_dc()
{
    RegisterSoOCreatureAI(npc_soo_shore_shaman);
    RegisterSoOCreatureAI(npc_soo_shore_bonecrusher);
    RegisterSoOCreatureAI(npc_soo_shore_grunt);
    RegisterSoOCreatureAI(npc_soo_shore_cannon);
    RegisterSoOCreatureAI(npc_soo_shore_spike_mine);
    RegisterSoOCreatureAI(npc_soo_shore_pressure_mine);
    RegisterSoOCreatureAI(npc_soo_city_sniper);
    RegisterSoOCreatureAI(npc_soo_city_blademaster);
    RegisterSoOCreatureAI(npc_soo_city_shaman);
    RegisterSoOCreatureAI(npc_soo_city_wolf);
    RegisterSoOCreatureAI(npc_soo_city_poison_totem);
    RegisterSoOCreatureAI(npc_soo_city_grunt);
    RegisterSoOCreatureAI(npc_soo_city_overseer);
    RegisterSoOCreatureAI(npc_soo_city_treasury_guard);
    RegisterSoOCreatureAI(npc_soo_city_mokvar);
    RegisterSoOCreatureAI(npc_soo_city_shadowmage);
    RegisterSoOCreatureAI(npc_soo_city_runthak);
    RegisterSoOCreatureAI(npc_soo_city_demolisher);
    RegisterSoOCreatureAI(npc_soo_city_doomlord);
    RegisterSoOCreatureAI(npc_soo_city_groldar);
    RegisterSoOCreatureAI(npc_soo_city_eitrigg);
    RegisterSoOCreatureAI(npc_soo_city_aysa);
    RegisterSoOCreatureAI(npc_soo_city_prisoner);
    RegisterSoOCreatureAI(npc_soo_city_citizen);
    RegisterSoOCreatureAI(npc_soo_city_caged);
    RegisterSoOCreatureAI(npc_soo_city_resistance_totem);
    RegisterSoOCreatureAI(npc_soo_city_gamon);
    RegisterSoOGameObjectAI(go_soo_city_cage);
    RegisterSpellScript(spell_soo_sniped);
}
