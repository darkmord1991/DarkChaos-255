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
 * The Nighthold (map 1530) - the ways through the raid and the creatures between the bosses
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/TheNighthold/the_nighthold.cpp at 9fa16d1ff).
 * LegionCore is GPL-2.0-or-later.
 *
 * Script list:
 *   npc_nighthold_teleporter        creature 116819, 116820, 116662, 116667, 116670
 *   npc_nighthold_thalyssra         creature 110791
 *   npc_nighthold_image_of_khadgar  creature 110677
 *   npc_nighthold_acolyte           creature 112655
 *   npc_nighthold_jarin             creature 112803
 *   npc_nighthold_warlock           creature 111225, 111226, 111227
 *
 * DC deltas vs LegionCore:
 *   * Thalyssra does not run ahead: she goes on once the raid is there. LegionCore's points, but as a list in here.
 *   * The teleporters go by the bosses of this raid only, no quest opens them. Bots near one follow a player who uses
 *     it. In a raid of bots it takes them to the next boss by itself.
 *   * The three warlocks count as dead when all of them are; there is no failed state.
 *   * The Vantus rune is not ported.
 */

#include "the_nighthold_dc.h"

using namespace Nighthold;
using namespace DCNighthold;

namespace
{
enum WaysSpells
{
    SPELL_OPEN_DOOR             = 230980,

    // Celestial Acolyte
    SPELL_LUMINOUS_BOLT         = 224378,
    SPELL_DECIDE_FATE           = 224229,
    SPELL_ILL_FATED             = 224234,

    // Astrologer Jarin
    SPELL_CELESTIAL_BRAND       = 224560,       // the look on the marked, 10 seconds
    SPELL_CELESTIAL_BRAND_HIT   = 224561,
    SPELL_HEAVENLY_CRASH        = 224632,       // the look on the marked, 5 seconds
    SPELL_HEAVENLY_CRASH_HIT    = 224638,

    // The three warlocks before Krosus
    SPELL_CHAOTIC_ENERGIES      = 221464,
    SPELL_CHAOTIC_ENERGIES_HIT  = 221460,
    SPELL_FELBLAST              = 222156,
    SPELL_INFERNAL_BLADE        = 222078,
    SPELL_SEARING_WOUNDS        = 222079,
    SPELL_EMPOWERING            = 222192
};

enum WaysEvents
{
    EVENT_1 = 1,
    EVENT_2
};

enum ThalyssraTexts
{
    SAY_SKORPYRON               = 0,
    SAY_SKORPYRON_DEAD          = 1,
    SAY_TORM_DEAD               = 2,
    SAY_ANOMALY_1               = 3,
    SAY_ANOMALY_2               = 4,
    SAY_ANOMALY_3               = 5,
    SAY_TRILLIAX_DEAD           = 6
};

enum TeleporterGoals
{
    GOAL_ENTRANCE               = 1,
    GOAL_COURTYARD,
    GOAL_NIGHTSPIRE,
    GOAL_DWELLING,
    GOAL_ELISANDE,
    GOAL_GULDAN,
    GOAL_WALKWAY_TOP
};

struct Goal
{
    uint32 Id;
    char const* Name;
    Position Place;
};

Goal const Goals[] =
{
    { GOAL_ENTRANCE,    "Take me to the way in.",                        EntrancePos    },
    { GOAL_COURTYARD,   "Take me to the courtyard of the Nighthold.",    CourtyardPos   },
    { GOAL_NIGHTSPIRE,  "Take me to the Nightspire.",                    NightspirePos  },
    { GOAL_ELISANDE,    "Take me to the hall of the Grand Magistrix.",   ElisandePos    },
    { GOAL_DWELLING,    "Take me to the dwelling of the Grand Magistrix.", DwellingPos  },
    { GOAL_GULDAN,      "Take me to the Font of Night.",                 GuldanPos      },
    { GOAL_WALKWAY_TOP, "Bring me back up to the courtyard.",            WalkwayTopPos  }
};

Goal const* GetGoal(uint32 id)
{
    for (Goal const& goal : Goals)
        if (goal.Id == id)
            return &goal;

    return nullptr;
}

bool IsGoalOpen(InstanceScript const* instance, uint32 id)
{
    switch (id)
    {
        case GOAL_ENTRANCE:
            return true;
        case GOAL_COURTYARD:
            return instance->IsBossDone(DATA_TRILLIAX);
        case GOAL_NIGHTSPIRE:
            return instance->IsBossDone(DATA_ALURIEL);
        case GOAL_ELISANDE:
        case GOAL_DWELLING:
            for (uint32 boss = DATA_SKORPYRON; boss < DATA_ELISANDE; ++boss)
                if (!instance->IsBossDone(boss))
                    return false;
            return true;
        case GOAL_GULDAN:
            return instance->IsBossDone(DATA_ELISANDE);
        case GOAL_WALKWAY_TOP:
            return instance->IsBossDone(DATA_KROSUS);
        default:
            return false;
    }
}

// The player goes, and with a player who is no bot all the bots who stand near by.
void Travel(Creature* from, Player* player, Goal const& goal)
{
    if (player->IsInCombat() || !player->IsAlive())
        return;

    if (!IsBot(player))
        for (auto const& ref : from->GetMap()->GetPlayers())
            if (Player* bot = ref.GetSource())
                if (IsBot(bot) && !bot->IsInCombat() && bot->IsWithinDist(from, 30.0f))
                    BringTo(bot, goal.Place);

    BringTo(player, goal.Place, 1.0f);
}

// One place of Thalyssra's way. She stands still before a place whose boss or event is not done.
struct WayPoint
{
    Position Place;
    uint32 Boss;                // EncounterCount = none
    uint32 Event;
};

uint32 const NoEvent = 0;

WayPoint const WayIn[] =
{
    { { -101.3f, 3489.5f, -253.9f }, EncounterCount, NoEvent         },
    { {  -83.9f, 3468.9f, -253.0f }, EncounterCount, NoEvent         },
    { {  -69.0f, 3452.2f, -261.5f }, EncounterCount, NoEvent         },
    { {  -50.7f, 3443.8f, -265.8f }, EncounterCount, NoEvent         },
    { {  -46.5f, 3448.3f, -264.9f }, EncounterCount, NoEvent         },
    { {    3.8f, 3500.9f, -250.8f }, EncounterCount, NoEvent         },
    { {   23.9f, 3503.3f, -250.8f }, EncounterCount, NoEvent         },
    { {   42.0f, 3491.0f, -250.8f }, EncounterCount, NoEvent         },
    { {   55.8f, 3485.2f, -250.8f }, EncounterCount, NoEvent         },   // 8, in front of Skorpyron
    { {   72.6f, 3473.5f, -250.1f }, DATA_SKORPYRON, NoEvent         },
    { {   73.2f, 3437.4f, -250.1f }, DATA_SKORPYRON, NoEvent         },
    { {   67.9f, 3414.4f, -250.1f }, DATA_SKORPYRON, NoEvent         },
    { {   46.9f, 3395.3f, -244.5f }, DATA_SKORPYRON, NoEvent         },
    { {   23.4f, 3365.8f, -238.7f }, DATA_SKORPYRON, NoEvent         },
    { {   46.3f, 3341.6f, -228.7f }, DATA_SKORPYRON, NoEvent         },
    { {   79.6f, 3310.6f, -222.8f }, DATA_SKORPYRON, NoEvent         },
    { {  114.2f, 3272.6f, -225.7f }, DATA_SKORPYRON, DATA_TORM_EVENT },
    { {  138.6f, 3246.5f, -225.7f }, DATA_SKORPYRON, DATA_TORM_EVENT },
    { {  164.6f, 3225.8f, -225.3f }, DATA_SKORPYRON, DATA_TORM_EVENT },   // 18, in front of the Anomaly
    { {  191.9f, 3191.8f, -237.0f }, DATA_ANOMALY,   NoEvent         },
    { {  234.4f, 3192.4f, -237.0f }, DATA_ANOMALY,   NoEvent         },
    { {  271.2f, 3188.5f, -237.0f }, DATA_ANOMALY,   NoEvent         },
    { {  308.7f, 3191.2f, -237.0f }, DATA_ANOMALY,   NoEvent         },
    { {  342.2f, 3197.4f, -237.0f }, DATA_ANOMALY,   NoEvent         },
    { {  368.8f, 3219.8f, -225.3f }, DATA_ANOMALY,   NoEvent         },
    { {  425.8f, 3276.9f, -225.6f }, DATA_ANOMALY,   NoEvent         },
    { {  499.9f, 3349.6f, -225.8f }, DATA_TRILLIAX,  NoEvent         },
    { {  502.5f, 3365.4f, -226.8f }, DATA_TRILLIAX,  NoEvent         },
    { {  476.6f, 3380.5f, -222.0f }, DATA_TRILLIAX,  NoEvent         },
    { {  451.1f, 3381.2f, -214.9f }, DATA_TRILLIAX,  NoEvent         },
    { {  424.6f, 3374.0f, -207.0f }, DATA_TRILLIAX,  NoEvent         }
};

std::size_t const PointSkorpyron = 8;
std::size_t const PointAnomaly = 18;

WayPoint const WayUp[] =
{
    { { 457.0f, 3238.6f,  60.6f }, DATA_TRILLIAX, NoEvent         },
    { { 459.5f, 3214.4f,  60.9f }, DATA_TRILLIAX, NoEvent         },
    { { 527.0f, 3208.4f, 101.1f }, DATA_TRILLIAX, DATA_GATE_EVENT },
    { { 553.8f, 3208.2f, 109.4f }, DATA_TRILLIAX, DATA_GATE_EVENT },
    { { 566.4f, 3283.8f, 109.4f }, DATA_TRILLIAX, DATA_GATE_EVENT },
    { { 561.4f, 3367.1f, 109.4f }, DATA_TRILLIAX, DATA_GATE_EVENT },
    { { 550.6f, 3395.5f, 109.6f }, DATA_TRILLIAX, DATA_GATE_EVENT },
    { { 528.0f, 3375.4f, 115.2f }, DATA_TRILLIAX, DATA_GATE_EVENT },
    { { 492.0f, 3342.5f, 134.8f }, DATA_TRILLIAX, DATA_GATE_EVENT }
};
}

// 116819, 116820, 116662, 116667, 116670 - Suramar Portal
struct npc_nighthold_teleporter : public ScriptedAI
{
    npc_nighthold_teleporter(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript())
    {
        me->SetReactState(REACT_PASSIVE);
        me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        me->SetNpcFlag(UNIT_NPC_FLAG_GOSSIP);
    }

    void sGossipHello(Player* player) override
    {
        ClearGossipMenuFor(player);
        for (Goal const& goal : Goals)
            if (goal.Id != GOAL_WALKWAY_TOP && IsGoalOpen(_instance, goal.Id)
                && !me->IsWithinDist3d(&goal.Place, 25.0f))
                AddGossipItemFor(player, GOSSIP_ICON_TAXI, goal.Name, GOSSIP_SENDER_MAIN, goal.Id);
        SendGossipMenuFor(player, DEFAULT_GOSSIP_MESSAGE, me->GetGUID());
    }

    void sGossipSelect(Player* player, uint32 /*menuId*/, uint32 optionId) override
    {
        uint32 const id = player->PlayerTalkClass->GetGossipOptionAction(optionId);
        CloseGossipMenuFor(player);
        if (Goal const* goal = GetGoal(id))
            if (IsGoalOpen(_instance, id))
                Travel(me, player, *goal);
    }

    void UpdateAI(uint32 diff) override
    {
        _time += diff;
        if (_time < 5 * IN_MILLISECONDS)
            return;

        _time = 0;
        // A raid of bots comes here and has nobody who asks: on to the next boss.
        uint32 const id = _instance->IsBossDone(DATA_ELISANDE) ? GOAL_GULDAN : GOAL_ELISANDE;
        Goal const* goal = GetGoal(id);
        if (_instance->IsBossDone(DATA_GULDAN) || !IsGoalOpen(_instance, id) || !IsRaidOfBots(me->GetMap())
            || me->IsWithinDist3d(&goal->Place, 60.0f))
            return;

        for (auto const& ref : me->GetMap()->GetPlayers())
            if (Player* player = ref.GetSource())
                if (player->IsWithinDist(me, 15.0f))
                    Travel(me, player, *goal);
    }

private:
    InstanceScript* const _instance;
    uint32 _time = 0;
};

// 110791 - First Arcanist Thalyssra. One on the way in, one in the catacombs, one on the top.
struct npc_nighthold_thalyssra : public ScriptedAI
{
    npc_nighthold_thalyssra(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript())
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_IMMUNE_TO_PC);
        if (me->GetPositionZ() < 0.0f)
        {
            _way = WayIn;
            _length = std::size(WayIn);
        }
        else if (me->GetPositionZ() < 400.0f)
        {
            _way = WayUp;
            _length = std::size(WayUp);
        }
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_1:
                Say(SAY_SKORPYRON_DEAD, 5s);
                break;
            case ACTION_2:
                Say(SAY_TORM_DEAD, 3s);
                scheduler.Schedule(6500ms, [this](TaskContext /*context*/) { DoCastSelf(SPELL_OPEN_DOOR, true); });
                break;
            case ACTION_4:
                Say(SAY_TRILLIAX_DEAD, 5s);
                break;
            default:
                break;
        }
    }

    void MovementInform(uint32 type, uint32 point) override
    {
        if (type != POINT_MOTION_TYPE || _way != WayIn)
            return;

        if (point == PointSkorpyron)
            Say(SAY_SKORPYRON, 1s);
        else if (point == PointAnomaly)
        {
            Say(SAY_ANOMALY_1, 1s);
            Say(SAY_ANOMALY_2, 14s);
            Say(SAY_ANOMALY_3, 27s);
        }
        else if (point + 1 == _length)
        {
            for (ObjectGuid const& guid : _guards)
                if (Creature* guard = me->GetMap()->GetCreature(guid))
                    guard->DespawnOrUnsummon(3s);
            me->DespawnOrUnsummon(3s);
        }
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
        _time += diff;
        if (_time < IN_MILLISECONDS)
            return;

        _time = 0;
        if (_next < _length && !me->isMoving())
            GoOn();
    }

private:
    void Say(uint8 group, Milliseconds delay)
    {
        scheduler.Schedule(delay, [this, group](TaskContext /*context*/) { DCPandaria::SayIfText(me, group); });
    }

    // To the next place, once the raid is there and does not fight.
    void GoOn()
    {
        WayPoint const& point = _way[_next];
        if ((point.Boss < EncounterCount && !_instance->IsBossDone(point.Boss))
            || (point.Event != NoEvent && _instance->GetData(point.Event) != DONE))
            return;

        bool isThere = false;
        for (Player* player : GetFighters(me->GetMap(), point.Place, 35.0f))
        {
            if (player->IsInCombat())
                return;

            if (std::abs(player->GetPositionZ() - point.Place.GetPositionZ()) < 20.0f)
                isThere = true;
        }

        if (!isThere)
            return;

        if (_guards.empty())
            FindGuards();

        me->GetMotionMaster()->MovePoint(uint32(_next), point.Place);
        me->SetHomePosition(point.Place);
        for (ObjectGuid const& guid : _guards)
            if (Creature* guard = me->GetMap()->GetCreature(guid))
            {
                Position const place = GroundPoint(guard, point.Place, frand(2.0f, 5.0f), RandomAngle());
                guard->GetMotionMaster()->MovePoint(0, place);
                guard->SetHomePosition(place);
            }
        ++_next;
    }

    void FindGuards()
    {
        for (uint32 entry : { NPC_KIRIN_TOR_GUARDIAN_1, NPC_KIRIN_TOR_GUARDIAN_2, NPC_KHADGAR_ESCORT })
        {
            std::list<Creature*> guards;
            GetCreatureListWithEntryInGrid(guards, me, entry, 60.0f);
            for (Creature* guard : guards)
            {
                guard->SetReactState(REACT_PASSIVE);
                guard->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_IMMUNE_TO_PC);
                _guards.push_back(guard->GetGUID());
            }
        }
    }

    InstanceScript* const _instance;
    WayPoint const* _way = nullptr;
    std::size_t _length = 0;
    std::size_t _next = 0;
    GuidVector _guards;
    uint32 _time = 0;
};

// 110677 - Image of Khadgar. Comes when Krosus is dead and brings the raid back up.
struct npc_nighthold_image_of_khadgar : public ScriptedAI
{
    npc_nighthold_image_of_khadgar(Creature* creature) :
        ScriptedAI(creature), _instance(creature->GetInstanceScript())
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetNpcFlag(UNIT_NPC_FLAG_GOSSIP);
    }

    void sGossipHello(Player* player) override
    {
        ClearGossipMenuFor(player);
        AddGossipItemFor(player, GOSSIP_ICON_TAXI, GetGoal(GOAL_WALKWAY_TOP)->Name, GOSSIP_SENDER_MAIN,
            GOAL_WALKWAY_TOP);
        SendGossipMenuFor(player, DEFAULT_GOSSIP_MESSAGE, me->GetGUID());
    }

    void sGossipSelect(Player* player, uint32 /*menuId*/, uint32 /*optionId*/) override
    {
        CloseGossipMenuFor(player);
        if (IsGoalOpen(_instance, GOAL_WALKWAY_TOP))
            Travel(me, player, *GetGoal(GOAL_WALKWAY_TOP));
    }

    void UpdateAI(uint32 diff) override
    {
        _time += diff;
        if (_time < 5 * IN_MILLISECONDS)
            return;

        _time = 0;
        if (!IsShown(me) || !IsRaidOfBots(me->GetMap()))
            return;

        // Time for the chest first.
        _waited += 5;
        if (_waited < 60)
            return;

        for (auto const& ref : me->GetMap()->GetPlayers())
            if (Player* player = ref.GetSource())
                if (player->IsWithinDist(me, 40.0f))
                    Travel(me, player, *GetGoal(GOAL_WALKWAY_TOP));
    }

private:
    InstanceScript* const _instance;
    uint32 _time = 0;
    uint32 _waited = 0;
};

// 112655 - Celestial Acolyte
struct npc_nighthold_acolyte : public NightholdAddAI
{
    npc_nighthold_acolyte(Creature* creature) : NightholdAddAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_1, 1s, 3s);
        events.ScheduleEvent(EVENT_2, 12s, 20s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        if (eventId == EVENT_1)
        {
            DoCastVictim(SPELL_LUMINOUS_BOLT);
            events.Repeat(3s, 4s);
        }
        else
        {
            DoCastSelf(SPELL_DECIDE_FATE);
            events.Repeat(20s, 25s);
        }
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        if (spell->Id == SpellFor(me, SPELL_DECIDE_FATE))
            for (Player* player : PickVictims(me, 60.0f, 2))
                me->AddAura(SpellFor(me, SPELL_ILL_FATED), player);
    }
};

// 112803 - Astrologer Jarin
struct npc_nighthold_jarin : public NightholdAddAI
{
    npc_nighthold_jarin(Creature* creature) : NightholdAddAI(creature) { }

    void Reset() override
    {
        NightholdAddAI::Reset();
        scheduler.CancelAll();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_1, 5s);
        events.ScheduleEvent(EVENT_2, 12s);
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
        NightholdAddAI::UpdateAI(diff);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        if (eventId == EVENT_1)
        {
            // Whoever stands near a marked player burns with him.
            for (Player* player : PickVictims(me, 60.0f, OnePer(me->GetMap(), 8, 1, 3)))
                Mark(player, SPELL_CELESTIAL_BRAND, SPELL_CELESTIAL_BRAND_HIT, 3.0f, 2s, 5);
            events.Repeat(15s);
        }
        else
        {
            for (Player* player : PickVictims(me, 60.0f, 1))
                Mark(player, SPELL_HEAVENLY_CRASH, SPELL_HEAVENLY_CRASH_HIT, 7.0f, 5s, 1);
            events.Repeat(20s);
        }
    }

private:
    void Mark(Player* player, uint32 look, uint32 hit, float radius, Milliseconds interval, uint32 ticks)
    {
        HoldAura(me, player, look, interval * ticks);
        ObjectGuid const guid = player->GetGUID();
        scheduler.Schedule(interval, [this, guid, hit, radius, ticks](TaskContext context)
        {
            Player* marked = ObjectAccessor::GetPlayer(*me, guid);
            if (!marked || !marked->IsAlive() || !me->IsInCombat())
                return;

            std::vector<Player*> const victims = GetFighters(me->GetMap(), marked->GetPosition(), radius);
            // The crash is one blow for all who stand there together.
            float const share = ticks == 1 ? 1.0f / std::max<std::size_t>(victims.size(), 1) : 1.0f;
            for (Player* victim : victims)
                if (ticks == 1 || victim != marked)
                    Strike(me, victim, hit, 25, share);

            if (context.GetRepeatCounter() < ticks)
                context.Repeat();
        });
    }
};

// 111225 - Chaos Mage Beleron, 111226 - Summoner Xiv, 111227 - Felweaver Pharamere
struct npc_nighthold_warlock : public NightholdAddAI
{
    npc_nighthold_warlock(Creature* creature) : NightholdAddAI(creature) { }

    void Reset() override
    {
        NightholdAddAI::Reset();
        scheduler.CancelAll();
    }

    void JustReachedHome() override { Empower(); }

    void InitializeAI() override
    {
        NightholdAddAI::InitializeAI();
        Empower();
    }

    void JustEngagedWith(Unit* who) override
    {
        me->InterruptNonMeleeSpells(false);
        me->RemoveAurasDueToSpell(SPELL_EMPOWERING);
        for (uint32 type : { DATA_BELERON, DATA_XIV, DATA_PHARAMERE })
            if (Creature* other = FindCreature(instance, type))
                if (other != me && other->IsAlive() && !other->IsInCombat())
                    other->AI()->AttackStart(who);

        if (me->GetEntry() == NPC_PHARAMERE)
            DoCastSelf(SPELL_INFERNAL_BLADE, true);
        else
            events.ScheduleEvent(EVENT_1, me->GetEntry() == NPC_XIV ? 3s : 10s);
    }

    void JustDied(Unit* /*killer*/) override
    {
        for (uint32 type : { DATA_BELERON, DATA_XIV, DATA_PHARAMERE })
            if (Creature* other = FindCreature(instance, type))
                if (other != me && other->IsAlive())
                    return;

        instance->SetData(DATA_KROSUS_EVENT, DONE);
    }

    void ExecuteEvent(uint32 /*eventId*/) override
    {
        if (me->GetEntry() == NPC_XIV)
        {
            for (Player* player : PickVictims(me, 80.0f, 1))
                DoCast(player, SPELL_FELBLAST);
            events.Repeat(4s);
        }
        else
        {
            DoCastSelf(SPELL_CHAOTIC_ENERGIES);
            events.Repeat(14s);
            scheduler.Schedule(2s, [this](TaskContext context)
            {
                if (!me->IsInCombat() || !me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                for (Player* player : PickVictims(me, 100.0f, OnePer(me->GetMap(), 5, 2, 5)))
                    me->CastSpell(player, SPELL_CHAOTIC_ENERGIES_HIT, true);
                context.Repeat(750ms);
            });
        }
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
        NightholdAddAI::UpdateAI(diff);
    }

private:
    // They feed the fire in which Krosus shall rise.
    void Empower()
    {
        std::list<Creature*> cores;
        GetCreatureListWithEntryInGrid(cores, me, NPC_FIERY_CORE, 70.0f);
        for (Creature* core : cores)
            if (core->GetPositionZ() > 5.0f)
                me->CastSpell(core, SPELL_EMPOWERING, false);
    }
};

void AddSC_dc_the_nighthold()
{
    RegisterNightholdCreatureAI(npc_nighthold_teleporter);
    RegisterNightholdCreatureAI(npc_nighthold_thalyssra);
    RegisterNightholdCreatureAI(npc_nighthold_image_of_khadgar);
    RegisterNightholdCreatureAI(npc_nighthold_acolyte);
    RegisterNightholdCreatureAI(npc_nighthold_jarin);
    RegisterNightholdCreatureAI(npc_nighthold_warlock);
}
