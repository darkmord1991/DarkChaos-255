/*
 * Battle on the High Seas (map 1099): the crews of both fleets.
 *
 * LoA has no script for this scenario. Creatures, texts and spells are those of its world database (5.4.8 at 02665d9f),
 * their abilities are written here after MoP's spells.
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   npc_bhs_crew             creatures 71436 (Admiral Hagman), 71445 (Horde Captain), 69211 (Admiral Hodgson) and 69231
 *                            (Alliance Captain): they speak and take the group back
 *   npc_bhs_sailor           creatures 67360, 67361, 67405, 69194, 69196, 69197, 69202, 70775, 71312 and 71367: the
 *                            sailors of both sides. The instance script says who is a friend.
 *   npc_bhs_first_mate       creatures 71326 (Lieutenant Parker) and 67391 (Lieutenant Drak'on)
 *   npc_bhs_demolitionist    creatures 71328, 70762, 71330, 70963, 71329 and 70893: three trades, one for each side
 *   npc_bhs_admiral          creatures 71327 (Admiral Hodgson) and 67426 (Admiral Hagman)
 *   npc_bhs_bomb             creatures 67403, 70754 and 71311: whatever explodes after four seconds
 *   npc_bhs_cannon_exploder  creature 67341: smoke at the sides of the ships
 *
 * DC deltas vs MoP:
 *   * The boarders jump over the rail. MoP lets them hang on ropes (vehicles).
 *   * The group's own sailors keep the boarders busy but do not win the fight: they take an enemy down to 85 % and are
 *     never driven below 60 % themselves. The lieutenants and the admiral do not care about them at all.
 *   * Hodgson's rapier: whoever walks over it has it. MoP wants a click.
 */

#include "Creature.h"
#include "CreatureScript.h"
#include "GameObject.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "Player.h"
#include "Random.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "SpellAuras.h"
#include "TaskScheduler.h"
#include "TemporarySummon.h"
#include "../pandaria_script_helpers.h"
#include "battle_on_the_high_seas_dc.h"
#include "pandaria_scenario.h"
#include <algorithm>
#include <iterator>

namespace BattleOnTheHighSeas
{
inline bool IsPlayersSide(Unit const* unit)
{
    return unit && unit->HasUnitFlag(UNIT_FLAG_PLAYER_CONTROLLED);
}

// 71436 and 69211 - the admirals, 71445 and 69231 - the captains, on the group's side
class npc_bhs_crew : public CreatureScript
{
public:
    npc_bhs_crew() : CreatureScript("npc_bhs_crew") { }

    struct npc_bhs_crewAI : public ScriptedAI
    {
        npc_bhs_crewAI(Creature* creature) : ScriptedAI(creature)
        {
            me->SetReactState(REACT_PASSIVE);
        }

        void EnterEvadeMode(EvadeReason /*why*/) override { }
        void UpdateAI(uint32 /*diff*/) override { }
    };

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        player->PrepareGossipMenu(creature, creature->GetGossipMenuId(), true);

        InstanceScript* instance = creature->GetInstanceScript();
        if (instance && instance->GetData(DATA_READY))
            AddGossipItemFor(player, GOSSIP_ICON_CHAT, "We are ready.", GOSSIP_SENDER_MAIN, ActionReady);

        AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Take me back.", GOSSIP_SENDER_MAIN, ActionLeave);
        DCPandaria::SendGossipMenuWithQuests(player, creature);
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
    {
        CloseGossipMenuFor(player);
        if (action == ActionLeave)
            DCPandaria::LeaveScenario(player);
        else if (action == ActionReady)
            if (InstanceScript* instance = creature->GetInstanceScript())
                instance->SetData(DATA_READY, 0);

        return true;
    }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetBHSAI<npc_bhs_crewAI>(creature);
    }

private:
    static uint32 const ActionReady = GOSSIP_ACTION_INFO_DEF + 1;
    static uint32 const ActionLeave = GOSSIP_ACTION_INFO_DEF + 2;
};

// The way over the rail: a jump to the home position. Nobody can touch the boarder until he stands.
class Boarding
{
public:
    explicit Boarding(Creature* creature) : _me(creature) { }

    void Start()
    {
        _me->SetReactState(REACT_PASSIVE);
        _me->SetImmuneToAll(true);
        _me->GetMotionMaster()->MoveJump(_me->GetHomePosition(), 13.0f, 9.0f);
        _time = 1900;
    }

    void Update(uint32 diff)
    {
        if (!_time)
            return;

        if (_time > diff)
        {
            _time -= diff;
            return;
        }

        _time = 0;
        _me->SetImmuneToAll(false);
        _me->SetReactState(REACT_AGGRESSIVE);
        _me->AI()->DoZoneInCombat();
    }

private:
    Creature* _me;
    uint32 _time = 0;
};

enum SailorSpells
{
    SPELL_SWASHBUCKLING         = 132942,       // ten cuts in five seconds, six yards in front of him
    SPELL_CANNONEERS_TORCH      = 132831,       // his swings burn
    SPELL_SHOOT                 = 132943,
    SPELL_CHAIN_HEAL            = 136462,       // 8 % for three
    SPELL_WATER_BOLT            = 948600        // 32011 without the scaling with the level
};

enum class Aim : uint8
{
    Victim,
    Random,
    Self,
    WoundedFriend
};

struct Ability
{
    Rank Who;
    uint32 Spell;
    Aim Target;
    int32 Amount;                               // of the first effect. 0: what the spell has
    Milliseconds First;
    Milliseconds RepeatMin;
    Milliseconds RepeatMax;
};

// A real player of level 230 has about 202,000 health.
Ability const Abilities[] =
{
    { RANK_SWASHBUCKLER, SPELL_SWASHBUCKLING,    Aim::Self,          1200, 3s,    13s, 18s },
    { RANK_CANNONEER,    SPELL_CANNONEERS_TORCH, Aim::Self,          1000, 100ms, 5min, 5min },
    { RANK_CANNONEER,    SPELL_SHOOT,            Aim::Random,        6000, 2s,    7s, 11s },
    { RANK_OFFICER,      SPELL_SHOOT,            Aim::Random,        8000, 2s,    6s, 9s },
    { RANK_OFFICER,      SPELL_SWASHBUCKLING,    Aim::Self,          1900, 6s,    14s, 18s },
    { RANK_SQUALLSHAPER, SPELL_WATER_BOLT,       Aim::Victim,        6500, 1s,    4s, 6s },
    { RANK_SQUALLSHAPER, SPELL_CHAIN_HEAL,       Aim::WoundedFriend, 0,    4s,    8s, 11s }
};

// 67360, 67361, 67405, 70775 and 71367 - the Horde's sailors, 69194, 69196, 69197, 69202 and 71312 - the Alliance's
struct npc_bhs_sailor : public ScriptedAI
{
    npc_bhs_sailor(Creature* creature) : ScriptedAI(creature), _boarding(creature), _rank(GetRank(creature->GetEntry()))
    { }

    void Reset() override
    {
        _events.Reset();
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_BOARD)
            _boarding.Start();
        else if (action == ACTION_CHARGE)
            DoZoneInCombat();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        for (uint32 i = 0; i < std::size(Abilities); ++i)
            if (Abilities[i].Who == _rank)
                _events.ScheduleEvent(i + 1, Abilities[i].First, Abilities[i].First + 2s);
    }

    // The lieutenants and the admirals are for the players.
    bool CanAIAttack(Unit const* who) const override
    {
        return !IsCrew() || (who->IsCreature() && GetRank(who->GetEntry()) != RANK_NONE);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/) override
    {
        if (!attacker || IsPlayersSide(attacker))
            return;

        uint32 const floor = me->CountPctFromMaxHealth(IsCrew() ? 60 : 85);
        damage = me->GetHealth() > floor ? std::min(damage, me->GetHealth() - floor) : 0;
    }

    void UpdateAI(uint32 diff) override
    {
        _boarding.Update(diff);
        if (IsCrew())
            LookForBoarders(diff);

        if (!UpdateVictim())
            return;

        _events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 const eventId = _events.ExecuteEvent())
        {
            Use(Abilities[eventId - 1]);
            _events.ScheduleEvent(eventId, Abilities[eventId - 1].RepeatMin, Abilities[eventId - 1].RepeatMax);
            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

private:
    bool IsCrew() const { return me->GetFaction() == FACTION_CREW; }

    void LookForBoarders(uint32 diff)
    {
        if (_lookTimer > diff)
        {
            _lookTimer -= diff;
            return;
        }

        _lookTimer = 2 * IN_MILLISECONDS;
        if (me->IsInCombat())
            return;

        Unit* target = me->SelectNearestTarget(25.0f);
        if (target && !target->IsImmuneToNPC() && CanAIAttack(target))
            AttackStart(target);
    }

    void Use(Ability const& ability)
    {
        Unit* target = me;
        if (ability.Target == Aim::Victim)
            target = me->GetVictim();
        else if (ability.Target == Aim::Random)
        {
            target = SelectTarget(SelectTargetMethod::Random, 0, 28.0f, true);
            if (!target)
                target = me->GetVictim();
        }
        else if (ability.Target == Aim::WoundedFriend)
            target = DoSelectLowestHpFriendly(30.0f, me->CountPctFromMaxHealth(10));

        if (!target)
            return;

        if (ability.Amount)
            me->CastCustomSpell(ability.Spell, SPELLVALUE_BASE_POINT0, ability.Amount, target);
        else
            DoCast(target, ability.Spell);
    }

    EventMap _events;
    Boarding _boarding;
    Rank const _rank;
    uint32 _lookTimer = 2 * IN_MILLISECONDS;
};

// What the lieutenants and the admirals have in common
struct ShipBoss : public BossAI
{
    ShipBoss(Creature* creature, uint32 data) : BossAI(creature, data) { }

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

    // Else the crew would keep the fight going after the group has fallen, and nobody would get up again.
    bool CanAIAttack(Unit const* who) const override
    {
        return IsPlayersSide(who);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType type, SpellSchoolMask school) override
    {
        if (attacker && attacker != me && !IsPlayersSide(attacker))
            damage = 0;

        BossAI::DamageTaken(attacker, damage, type, school);
    }

    void JustSummoned(Creature* summon) override
    {
        if (GetRank(summon->GetEntry()) != RANK_NONE)
            BossAI::JustSummoned(summon);
        else
            summons.Summon(summon);             // a bomb: it does not fight
    }

protected:
    void ThrowAt(uint32 entry, Unit* target, float distance = 0.0f)
    {
        if (!target)
            return;

        Position where = target->GetPosition();
        if (distance > 0.0f)
            target->MovePositionToFirstCollision(where, distance, frand(0.0f, 2.0f * float(M_PI)));

        me->SummonCreature(entry, where, TEMPSUMMON_TIMED_DESPAWN, 8 * IN_MILLISECONDS);
    }

    Unit* SelectAnyPlayer()
    {
        return SelectTarget(SelectTargetMethod::Random, 0, 40.0f, true);
    }
};

// 71326 - Lieutenant Parker, 67391 - Lieutenant Drak'on
struct npc_bhs_first_mate : public ShipBoss
{
    enum Events
    {
        EVENT_SWASHBUCKLING         = 1,
        EVENT_BOMBS_AWAY
    };

    npc_bhs_first_mate(Creature* creature) : ShipBoss(creature, DATA_FIRST_MATE), _boarding(creature) { }

    void DoAction(int32 action) override
    {
        if (action == ACTION_BOARD)
            _boarding.Start();
    }

    void ScheduleTasks() override
    {
        events.ScheduleEvent(EVENT_SWASHBUCKLING, 5s, 7s);
        events.ScheduleEvent(EVENT_BOMBS_AWAY, 9s, 11s);
    }

    void UpdateAI(uint32 diff) override
    {
        _boarding.Update(diff);
        BossAI::UpdateAI(diff);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        if (eventId == EVENT_SWASHBUCKLING)
        {
            // 2.2 % for each cut. Behind him it is quiet.
            me->CastCustomSpell(SPELL_SWASHBUCKLING, SPELLVALUE_BASE_POINT0, 4400, me);
            events.ScheduleEvent(EVENT_SWASHBUCKLING, 14s, 17s);
        }
        else if (eventId == EVENT_BOMBS_AWAY)
        {
            ThrowAt(NPC_BOMBS_AWAY, SelectAnyPlayer());
            ThrowAt(NPC_BOMBS_AWAY, SelectAnyPlayer(), 6.0f);
            events.ScheduleEvent(EVENT_BOMBS_AWAY, 13s, 16s);
        }
    }

private:
    Boarding _boarding;
};

// 71328 and 70762 - barrels, 71330 and 70963 - flasks, 71329 and 70893 - a shotgun
struct npc_bhs_demolitionist : public ShipBoss
{
    enum Texts
    {
        SAY_BOMB                    = 0,        // all three

        SAY_FIRE_IN_THE_HOLE        = 1,        // barrels

        WHISPER_STICKY_BOMB         = 1,        // flasks
        EMOTE_CONCOCTION            = 2,
        SAY_CONCOCTION              = 3,

        SAY_OUT_OF_AMMO             = 1,        // shotgun
        EMOTE_RELOADS               = 2
    };

    enum Spells
    {
        SPELL_STICKY_BOMB           = 132998,   // five seconds to get away from the others
        SPELL_STICKY_BOMB_BURSTS    = 132999,
        SPELL_VOLATILE_CONCOCTION   = 141327,   // half more damage, if nobody interrupts it
        SPELL_SHOTGUN               = 141381,
        SPELL_RELOADING             = 141391
    };

    enum Events
    {
        EVENT_BOMB                  = 1,
        EVENT_BARRELS,
        EVENT_STICKY_BOMB,
        EVENT_STICKY_BOMB_BURSTS,
        EVENT_CONCOCTION,
        EVENT_SHOTGUN
    };

    npc_bhs_demolitionist(Creature* creature) : ShipBoss(creature, GetTrade(creature->GetEntry())),
        _trade(GetTrade(creature->GetEntry()))
    { }

    static uint32 GetTrade(uint32 entry)
    {
        switch (entry)
        {
            case NPC_LIEUTENANT_FUSEBLAST:
            case NPC_LIEUTENANT_SPARKLIGHTER:
                return DATA_FUSE;
            case NPC_LIEUTENANT_FIZZBOIL:
            case NPC_LIEUTENANT_FIZZEL:
                return DATA_FLASKS;
            default:
                return DATA_SHOTGUN;
        }
    }

    void ScheduleTasks() override
    {
        _shots = 0;
        events.ScheduleEvent(EVENT_BOMB, 4s, 6s);
        if (_trade == DATA_FUSE)
            events.ScheduleEvent(EVENT_BARRELS, 9s);
        else if (_trade == DATA_FLASKS)
        {
            events.ScheduleEvent(EVENT_STICKY_BOMB, 8s);
            events.ScheduleEvent(EVENT_CONCOCTION, 13s);
        }
        else
            events.ScheduleEvent(EVENT_SHOTGUN, 2s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_BOMB:
                Talk(SAY_BOMB);
                me->HandleEmoteCommand(EMOTE_ONESHOT_ATTACK_THROWN);
                ThrowAt(NPC_BOMB, SelectAnyPlayer());
                events.ScheduleEvent(EVENT_BOMB, 11s, 14s);
                break;
            case EVENT_BARRELS:
                Talk(SAY_FIRE_IN_THE_HOLE);
                for (float const distance : { 0.0f, 6.0f, 6.0f })
                    ThrowAt(NPC_EXPLOSIVE_BARREL, SelectAnyPlayer(), distance);
                events.ScheduleEvent(EVENT_BARRELS, 16s, 19s);
                break;
            case EVENT_STICKY_BOMB:
                if (Unit* target = SelectAnyPlayer())
                {
                    _stickyTarget = target->GetGUID();
                    Talk(WHISPER_STICKY_BOMB, target);
                    DoCast(target, SPELL_STICKY_BOMB, true);
                    events.ScheduleEvent(EVENT_STICKY_BOMB_BURSTS, 5s);
                }
                events.ScheduleEvent(EVENT_STICKY_BOMB, 15s, 18s);
                break;
            case EVENT_STICKY_BOMB_BURSTS:
                if (Unit* target = ObjectAccessor::GetUnit(*me, _stickyTarget))
                    if (target->IsAlive())
                        DoCast(target, SPELL_STICKY_BOMB_BURSTS, true);
                break;
            case EVENT_CONCOCTION:
                Talk(EMOTE_CONCOCTION);
                Talk(SAY_CONCOCTION);
                DoCastSelf(SPELL_VOLATILE_CONCOCTION);
                events.ScheduleEvent(EVENT_CONCOCTION, 21s, 25s);
                break;
            case EVENT_SHOTGUN:
                if (_shots++ < ShotsInTheGun)
                {
                    DoCastVictim(SPELL_SHOTGUN);
                    events.ScheduleEvent(EVENT_SHOTGUN, 3500ms);
                    break;
                }

                _shots = 0;
                Talk(SAY_OUT_OF_AMMO);
                Talk(EMOTE_RELOADS);
                DoCastSelf(SPELL_RELOADING);
                events.ScheduleEvent(EVENT_SHOTGUN, 6s);
                break;
            default:
                break;
        }
    }

private:
    static uint32 const ShotsInTheGun = 6;

    uint32 const _trade;
    uint32 _shots = 0;
    ObjectGuid _stickyTarget;
};

// 71327 - Admiral Hodgson, 67426 - Admiral Hagman
struct npc_bhs_admiral : public ShipBoss
{
    enum Texts
    {
        SAY_DUEL                    = 1,
        SAY_FIRE                    = 2,
        EMOTE_RAPIER                = 3
    };

    enum Spells
    {
        SPELL_VERTICAL_SLASH        = 141187,   // a heavy cut after two seconds
        SPELL_COUNTER_SHOT          = 142699,   // interrupts
        SPELL_BERSERKING            = 24378     // stock: 30 % more damage for whoever has the rapier
    };

    enum Events
    {
        EVENT_VERTICAL_SLASH        = 1,
        EVENT_COUNTER_SHOT,
        EVENT_FIRE,
        EVENT_RAPIER
    };

    npc_bhs_admiral(Creature* creature) : ShipBoss(creature, DATA_ADMIRAL)
    {
        // The instance script lets him go when the deck is empty.
        me->SetReactState(REACT_PASSIVE);
        me->SetImmuneToAll(true);
    }

    void Reset() override
    {
        BossAI::Reset();
        RemoveRapier();
    }

    void ScheduleTasks() override
    {
        events.ScheduleEvent(EVENT_VERTICAL_SLASH, 5s);
        events.ScheduleEvent(EVENT_FIRE, 8s);
        events.ScheduleEvent(EVENT_COUNTER_SHOT, 12s);

        // The base takes them in this order.
        ScheduleHealthCheckEvent(72, [this] { CallDeckhands(); });
        ScheduleHealthCheckEvent(50, [this]
        {
            Talk(SAY_DUEL);
            DropRapier();
        });
        ScheduleHealthCheckEvent(38, [this] { CallDeckhands(); });
    }

    void JustDied(Unit* killer) override
    {
        RemoveRapier();
        ShipBoss::JustDied(killer);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_VERTICAL_SLASH:
                DoCastVictim(SPELL_VERTICAL_SLASH);
                events.ScheduleEvent(EVENT_VERTICAL_SLASH, 11s, 14s);
                break;
            case EVENT_COUNTER_SHOT:
                DoCast(SelectAnyPlayer(), SPELL_COUNTER_SHOT);
                events.ScheduleEvent(EVENT_COUNTER_SHOT, 13s, 17s);
                break;
            case EVENT_FIRE:
                Talk(SAY_FIRE);
                ThrowAt(NPC_BOMBS_AWAY, SelectAnyPlayer());
                ThrowAt(NPC_BOMBS_AWAY, SelectAnyPlayer(), 6.0f);
                ThrowAt(NPC_BOMBS_AWAY, SelectAnyPlayer(), 9.0f);
                events.ScheduleEvent(EVENT_FIRE, 17s, 20s);
                break;
            case EVENT_RAPIER:
                LookForDuellist();
                break;
            default:
                break;
        }
    }

private:
    // They come up from the deck below, four for a group of three.
    void CallDeckhands()
    {
        TeamId const team = me->GetEntry() == NPC_ADMIRAL_HODGSON ? TEAM_ALLIANCE : TEAM_HORDE;
        uint32 const players = me->GetMap()->GetPlayersCountExceptGMs();
        for (uint32 i = 0; i < std::clamp<uint32>(players, 1, 3) + 1; ++i)
            me->SummonCreature(Sailors[team][RANK_DECKHAND], Hatches[team][i], TEMPSUMMON_CORPSE_TIMED_DESPAWN,
                5 * IN_MILLISECONDS);
    }

    void DropRapier()
    {
        Position where = me->GetPosition();
        me->MovePositionToFirstCollision(where, 7.0f, frand(1.5f, 4.7f));
        if (GameObject* rapier = me->SummonGameObject(GO_RAPIER, where.GetPositionX(), where.GetPositionY(),
            where.GetPositionZ() + 0.3f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, RapierTime))
        {
            _rapier = rapier->GetGUID();
            Talk(EMOTE_RAPIER);
            events.ScheduleEvent(EVENT_RAPIER, 500ms);
        }
    }

    void LookForDuellist()
    {
        GameObject* rapier = me->GetMap()->GetGameObject(_rapier);
        if (!rapier)
            return;

        for (auto const& ref : me->GetMap()->GetPlayers())
        {
            Player* player = ref.GetSource();
            if (!player || !player->IsAlive() || player->IsGameMaster() || player->GetExactDist(rapier) > 4.0f)
                continue;

            RemoveRapier();
            if (Aura* aura = player->AddAura(SPELL_BERSERKING, player))
            {
                aura->SetMaxDuration(DuelTime);
                aura->SetDuration(DuelTime);
            }
            return;
        }

        events.ScheduleEvent(EVENT_RAPIER, 500ms);
    }

    void RemoveRapier()
    {
        if (GameObject* rapier = me->GetMap()->GetGameObject(_rapier))
            rapier->Delete();

        _rapier.Clear();
    }

    static uint32 const GO_RAPIER = 219304;
    static uint32 const RapierTime = 20;                        // seconds
    static int32 const DuelTime = 25 * IN_MILLISECONDS;

    // By TeamId
    static inline Position const Hatches[2][4] =
    {
        {
            { 2173.1f, -4227.7f, 8.9f, 3.75f },
            { 2164.3f, -4232.2f, 8.9f, 3.75f },
            { 2171.7f, -4236.8f, 8.9f, 3.75f },
            { 2168.9f, -4225.4f, 8.9f, 3.75f }
        },
        {
            { 2465.0f, -4093.0f, 9.2f, 0.1f },
            { 2452.0f, -4094.0f, 9.2f, 3.2f },
            { 2458.0f, -4087.0f, 9.2f, 1.6f },
            { 2456.0f, -4102.0f, 9.2f, 1.6f }
        }
    };

    ObjectGuid _rapier;
};

// 67403 - Bomb, 70754 - Barrel Fuse Stalker (a cannonball comes down there), 71311 - Explosive Barrel
struct npc_bhs_bomb : public ScriptedAI
{
    enum Spells
    {
        SPELL_BOMBS_AWAY            = 132938,   // five yards
        SPELL_BOMB                  = 132993,   // three yards
        SPELL_BARREL_EXPLOSION      = 141465    // five yards
    };

    npc_bhs_bomb(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    // The instance script marks places with 70754: those have no summoner and do nothing.
    void IsSummonedBy(WorldObject* summoner) override
    {
        Unit* owner = summoner ? summoner->ToUnit() : nullptr;
        if (!owner)
            return;

        me->SetFaction(owner->GetFaction());
        me->SetImmuneToAll(false);              // whoever is immune cannot hurt anybody either
        me->AddAura(SPELL_LANDING_MARK, me);
        _scheduler.Schedule(4s, [this](TaskContext const& /*context*/)
        {
            uint32 const spell = me->GetEntry() == NPC_BOMB ? SPELL_BOMB
                : me->GetEntry() == NPC_EXPLOSIVE_BARREL ? SPELL_BARREL_EXPLOSION : SPELL_BOMBS_AWAY;
            me->RemoveAurasDueToSpell(SPELL_LANDING_MARK);
            me->CastSpell(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ(), spell, true);
            me->DespawnOrUnsummon(700ms);
        });
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
};

// 67341 - Cannon Exploder
struct npc_bhs_cannon_exploder : public ScriptedAI
{
    npc_bhs_cannon_exploder(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        _scheduler.Schedule(3s, 30s, [this](TaskContext context)
        {
            DoCastSelf(SPELL_CANNON_EXPLOSION, true);
            context.Repeat(12s, 40s);
        });
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
};
}

void AddSC_battle_on_the_high_seas()
{
    using namespace BattleOnTheHighSeas;

    new npc_bhs_crew();
    RegisterBHSCreatureAI(npc_bhs_sailor);
    RegisterBHSCreatureAI(npc_bhs_first_mate);
    RegisterBHSCreatureAI(npc_bhs_demolitionist);
    RegisterBHSCreatureAI(npc_bhs_admiral);
    RegisterBHSCreatureAI(npc_bhs_bomb);
    RegisterBHSCreatureAI(npc_bhs_cannon_exploder);
}
