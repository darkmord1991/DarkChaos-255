/*
 * The Secrets of Ragefire (map 1131): the enemies.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8 (secrets_of_ragefire.cpp of
 * src/server/scripts/Pandaria/Scenarios/SecretsOfRagefire at 02665d9f). LoA is GPL-2.0-or-later; its copyright holders
 * are listed in its THANKS.md.
 *
 *   npc_sor_korkron                the soldiers and beasts of the Kor'kron
 *   npc_sor_totem                  Glacial Freeze Totem, Poison Bolt Totem
 *   npc_sor_burning_ground         Ruined Earth, Shattered Earth
 *   npc_sor_dark_shaman_xorenth    the end of the second stage
 *   npc_sor_overseer_elaglo        the end of the scenario
 *
 * DC deltas vs LoA:
 *   * The totems and the ground are brought by the scripts; the spells that called them only show the cast.
 *   * The Glacial Freeze Totem freezes once, five seconds after it stands, for three seconds instead of five.
 *   * Demolish Armor: ten percent more damage taken, up to five times (MoP: a hundred percent, for two tanks).
 */

#include "Creature.h"
#include "CreatureScript.h"
#include "InstanceScript.h"
#include "Map.h"
#include "Player.h"
#include "Random.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "TemporarySummon.h"
#include "secrets_of_ragefire_dc.h"
#include <vector>

namespace SecretsOfRagefire
{
// The living players of the map within the range, game masters left out
std::vector<Player*> GetPlayersNear(Creature const* creature, float range)
{
    std::vector<Player*> players;
    for (auto const& ref : creature->GetMap()->GetPlayers())
        if (Player* player = ref.GetSource())
            if (player->IsAlive() && !player->IsGameMaster() && player->IsWithinDist(creature, range))
                players.push_back(player);

    return players;
}

// 70665, 70702, 70798, 71244, 71245 - the Kor'kron of the chamber and of the four attacks
struct npc_sor_korkron : public ScriptedAI
{
    enum Spells
    {
        SPELL_LAVA_BURST            = 948900,       // a copy of 142338, which is here with a small amount
        SPELL_POISON_BOLT_TOTEM     = 142339,
        SPELL_EMBERSTRIKES          = 142406,
        SPELL_SHADOW_STEP           = 948901,       // a copy of 80576, which the client does not have
        SPELL_DIRE_RAGE             = 142760,
        SPELL_FLAME_BREATH          = 142745
    };

    enum Events
    {
        EVENT_LAVA_BURST            = 1,
        EVENT_POISON_BOLT_TOTEM,
        EVENT_EMBERSTRIKES,
        EVENT_SHADOW_STEP,
        EVENT_DIRE_RAGE,
        EVENT_FLAME_BREATH
    };

    npc_sor_korkron(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _events.Reset();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        switch (me->GetEntry())
        {
            case NPC_DARK_SHAMAN:
                _events.ScheduleEvent(EVENT_LAVA_BURST, 500ms, 2s);
                _events.ScheduleEvent(EVENT_POISON_BOLT_TOTEM, 3s, 5s);
                break;
            case NPC_EMBERGUARD:
                _events.ScheduleEvent(EVENT_EMBERSTRIKES, 1s, 2s);
                break;
            case NPC_SHADOWBLADE:
                _events.ScheduleEvent(EVENT_SHADOW_STEP, 1s, 3s);
                break;
            case NPC_DIRE_SOLDIER:
                _events.ScheduleEvent(EVENT_DIRE_RAGE, 3s, 4s);
                break;
            case NPC_FLAME_HOUND:
                _events.ScheduleEvent(EVENT_FLAME_BREATH, 2s, 3s);
                break;
            default:
                break;
        }
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim() || !me->GetVictim())
            return;

        _events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 const eventId = _events.ExecuteEvent())
        {
            ExecuteEvent(eventId);
            if (me->HasUnitState(UNIT_STATE_CASTING) || !me->GetVictim())
                return;
        }

        DoMeleeAttackIfReady();
    }

private:
    void ExecuteEvent(uint32 eventId)
    {
        switch (eventId)
        {
            case EVENT_LAVA_BURST:
                DoCastVictim(SPELL_LAVA_BURST);
                _events.ScheduleEvent(eventId, 4s, 5s);
                break;
            case EVENT_POISON_BOLT_TOTEM:
                DoCastSelf(SPELL_POISON_BOLT_TOTEM);
                me->SummonCreature(NPC_POISON_BOLT_TOTEM, me->GetNearPosition(3.0f, frand(-1.5f, 1.5f)),
                    TEMPSUMMON_TIMED_DESPAWN, 15 * IN_MILLISECONDS);
                _events.ScheduleEvent(eventId, 18s);
                break;
            case EVENT_EMBERSTRIKES:
                DoCastSelf(SPELL_EMBERSTRIKES);
                _events.ScheduleEvent(eventId, 18s);
                break;
            case EVENT_SHADOW_STEP:
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 40.0f, true))
                    DoCast(target, SPELL_SHADOW_STEP);
                _events.ScheduleEvent(eventId, 10s, 14s);
                break;
            case EVENT_DIRE_RAGE:
                DoCastSelf(SPELL_DIRE_RAGE);
                _events.ScheduleEvent(eventId, 10s);
                break;
            case EVENT_FLAME_BREATH:
                DoCastVictim(SPELL_FLAME_BREATH);
                _events.ScheduleEvent(eventId, 9s);
                break;
            default:
                break;
        }
    }

    EventMap _events;
};

// 71323, 71334 - they stand there until somebody breaks them or their time is up
struct npc_sor_totem : public ScriptedAI
{
    enum Spells
    {
        SPELL_GLACIAL_FREEZE        = 142322,
        SPELL_POISON_BOLT           = 142345
    };

    npc_sor_totem(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetControlled(true, UNIT_STATE_ROOT);
        _timer = me->GetEntry() == NPC_GLACIAL_FREEZE_TOTEM ? FreezesAfter : 1 * IN_MILLISECONDS;
    }

    void AttackStart(Unit* /*who*/) override { }

    void UpdateAI(uint32 diff) override
    {
        UpdateVictim();
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (_timer > diff)
        {
            _timer -= diff;
            return;
        }

        _timer = BoltEvery;
        if (me->GetEntry() == NPC_GLACIAL_FREEZE_TOTEM)
        {
            DoCastSelf(SPELL_GLACIAL_FREEZE, true);
            me->DespawnOrUnsummon(500ms);
            return;
        }

        std::vector<Player*> const players = GetPlayersNear(me, BoltRange);
        if (!players.empty())
            DoCast(players[urand(0, players.size() - 1)], SPELL_POISON_BOLT);
    }

private:
    static constexpr uint32 FreezesAfter = 5 * IN_MILLISECONDS;
    static constexpr uint32 BoltEvery = 1500;       // after the end of the last one
    static constexpr float BoltRange = 30.0f;

    uint32 _timer;
};

// 71262, 71446 - ground one has to leave. It shows itself first and burns from then on, once a second.
struct npc_sor_burning_ground : public ScriptedAI
{
    enum Spells
    {
        SPELL_RUINED_EARTH_LOOK     = 142310,
        SPELL_RUINED_EARTH          = 142311,
        SPELL_SHATTERED_EARTH_LOOK  = 142766,
        SPELL_SHATTERED_EARTH       = 142768
    };

    npc_sor_burning_ground(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void AttackStart(Unit* /*who*/) override { }

    void UpdateAI(uint32 diff) override
    {
        bool const isRuined = me->GetEntry() == NPC_RUINED_EARTH;
        if (!_isShown)
        {
            _isShown = true;
            DoCastSelf(isRuined ? SPELL_RUINED_EARTH_LOOK : SPELL_SHATTERED_EARTH_LOOK, true);
        }

        if (_timer > diff)
        {
            _timer -= diff;
            return;
        }

        _timer = 1 * IN_MILLISECONDS;
        DoCastSelf(isRuined ? SPELL_RUINED_EARTH : SPELL_SHATTERED_EARTH, true);
    }

private:
    uint32 _timer = 1500;
    bool _isShown = false;
};

// What the two bosses share: they watch first, and their picture is on the screen while they fight
struct RagefireBossAI : public BossAI
{
    RagefireBossAI(Creature* creature, uint32 bossId) : BossAI(creature, bossId)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetImmuneToAll(true);
        me->setActive(true);
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_FIGHT)
            return;

        me->SetImmuneToAll(false);
        me->SetReactState(REACT_AGGRESSIVE);
        DoZoneInCombat();
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        BossAI::EnterEvadeMode(why);
    }

    void JustDied(Unit* killer) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        BossAI::JustDied(killer);
    }
};

// 70683 - Dark Shaman Xorenth
struct npc_sor_dark_shaman_xorenth : public RagefireBossAI
{
    enum Texts
    {
        EMOTE_FREEZE_TOTEM          = 4,
        EMOTE_RUINED_EARTH          = 5
    };

    enum Spells
    {
        SPELL_TWISTED_ELEMENTS      = 142296,
        SPELL_GLACIAL_FREEZE_TOTEM  = 142320,
        SPELL_RUINED_EARTH          = 142306
    };

    enum Events
    {
        EVENT_TWISTED_ELEMENTS      = 1,
        EVENT_GLACIAL_FREEZE_TOTEM,
        EVENT_RUINED_EARTH,
        EVENT_GROUND_BREAKS
    };

    npc_sor_dark_shaman_xorenth(Creature* creature) : RagefireBossAI(creature, DATA_XORENTH) { }

    void ScheduleTasks() override
    {
        events.ScheduleEvent(EVENT_TWISTED_ELEMENTS, 1500ms);
        events.ScheduleEvent(EVENT_GLACIAL_FREEZE_TOTEM, 6s);
        events.ScheduleEvent(EVENT_RUINED_EARTH, 13s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_TWISTED_ELEMENTS:
                DoCastVictim(SPELL_TWISTED_ELEMENTS);
                events.ScheduleEvent(eventId, 6s);
                break;
            case EVENT_GLACIAL_FREEZE_TOTEM:
                Talk(EMOTE_FREEZE_TOTEM);
                DoCastSelf(SPELL_GLACIAL_FREEZE_TOTEM);
                me->SummonCreature(NPC_GLACIAL_FREEZE_TOTEM, me->GetNearPosition(4.0f, frand(-1.5f, 1.5f)),
                    TEMPSUMMON_TIMED_DESPAWN, 10 * IN_MILLISECONDS);
                events.ScheduleEvent(eventId, 17s);
                break;
            case EVENT_RUINED_EARTH:
                Talk(EMOTE_RUINED_EARTH);
                DoCastSelf(SPELL_RUINED_EARTH);
                _breaksLeft = BreaksOfTheGround;
                events.ScheduleEvent(EVENT_GROUND_BREAKS, 500ms);
                events.ScheduleEvent(eventId, 25s);
                break;
            case EVENT_GROUND_BREAKS:
                BreakGround();
                if (--_breaksLeft)
                    events.ScheduleEvent(eventId, 1250ms);
                break;
            default:
                break;
        }
    }

private:
    static constexpr uint32 BreaksOfTheGround = 7;
    static constexpr uint32 GroundBurns = 8 * IN_MILLISECONDS;

    // Under somebody's feet, and a second time beside him
    void BreakGround()
    {
        std::vector<Player*> const players = GetPlayersNear(me, 60.0f);
        if (players.empty())
            return;

        Player* player = players[urand(0, players.size() - 1)];
        me->SummonCreature(NPC_RUINED_EARTH, player->GetPosition(), TEMPSUMMON_TIMED_DESPAWN, GroundBurns);
        me->SummonCreature(NPC_RUINED_EARTH, player->GetNearPosition(frand(6.0f, 14.0f), frand(0.0f, 6.28f)),
            TEMPSUMMON_TIMED_DESPAWN, GroundBurns);
    }

    uint32 _breaksLeft = 0;
};

// 71030 - Overseer Elaglo
struct npc_sor_overseer_elaglo : public RagefireBossAI
{
    enum Spells
    {
        SPELL_DEMOLISH_ARMOR        = 142764,
        SPELL_SHATTERING_STOMP      = 142771        // two seconds
    };

    enum Events
    {
        EVENT_DEMOLISH_ARMOR        = 1,
        EVENT_SHATTERING_STOMP,
        EVENT_GROUND_BREAKS
    };

    npc_sor_overseer_elaglo(Creature* creature) : RagefireBossAI(creature, DATA_ELAGLO) { }

    void ScheduleTasks() override
    {
        events.ScheduleEvent(EVENT_DEMOLISH_ARMOR, 4s);
        events.ScheduleEvent(EVENT_SHATTERING_STOMP, 7s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_DEMOLISH_ARMOR:
                DoCastVictim(SPELL_DEMOLISH_ARMOR);
                events.ScheduleEvent(eventId, 11s);
                break;
            case EVENT_SHATTERING_STOMP:
                DoCastSelf(SPELL_SHATTERING_STOMP);
                events.ScheduleEvent(EVENT_GROUND_BREAKS, 2200ms);
                events.ScheduleEvent(eventId, 15s);
                break;
            case EVENT_GROUND_BREAKS:
                me->SummonCreature(NPC_SHATTERED_EARTH, me->GetPosition(), TEMPSUMMON_TIMED_DESPAWN, GroundBurns);
                for (Player const* player : GetPlayersNear(me, 60.0f))
                    me->SummonCreature(NPC_SHATTERED_EARTH, player->GetPosition(), TEMPSUMMON_TIMED_DESPAWN,
                        GroundBurns);
                break;
            default:
                break;
        }
    }

private:
    static constexpr uint32 GroundBurns = 10 * IN_MILLISECONDS;
};
}

void AddSC_secrets_of_ragefire()
{
    using namespace SecretsOfRagefire;

    RegisterSORCreatureAI(npc_sor_korkron);
    RegisterSORCreatureAI(npc_sor_totem);
    RegisterSORCreatureAI(npc_sor_burning_ground);
    RegisterSORCreatureAI(npc_sor_dark_shaman_xorenth);
    RegisterSORCreatureAI(npc_sor_overseer_elaglo);
}
