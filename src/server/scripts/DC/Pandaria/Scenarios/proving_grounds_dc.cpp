/*
 * Proving Grounds (map 1148): Trial Master Rotun, his illusions and those who fight at the player's side.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/Scenarios/ProvingGrounds/proving_grounds.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   npc_pvg_rotun                      creature 61636
 *
 *   Trial of damage (large and small)
 *   npc_pvg_illusion                   creatures 71062, 71080 (Slayer), 71067, 71078 (Varmint)
 *   npc_pvg_guardian                   creatures 71064, 71079
 *   npc_pvg_amber_weaver               creatures 71068, 71077
 *   npc_pvg_amber_globule              creature 873100
 *   npc_pvg_mystic                     creatures 71069, 71076
 *   npc_pvg_banana_tosser              creatures 71414, 71415
 *   npc_pvg_banshee                    creatures 71070, 71075
 *   npc_pvg_sha                        creatures 71072, 71074
 *   npc_pvg_berserking                 creature 73333
 *
 *   Trials of protection and of healing
 *   npc_pvg_ripper                     creatures 71829, 71830, 72336, 72337
 *   npc_pvg_forager                    creatures 71831, 71832
 *   npc_pvg_flamecaller                creatures 71835, 71836, 72338, 72339
 *   npc_pvg_wind_guard                 creatures 71833, 71834
 *   npc_pvg_ambusher                   creatures 71838, 71839
 *   npc_pvg_conqueror                  creatures 71841, 71842, 72340, 72341
 *   npc_pvg_hive_singer                creatures 72342, 72343
 *   npc_pvg_aqualyte                   creatures 72344, 72346
 *   npc_pvg_tunneler                   creatures 72386, 72387
 *   npc_pvg_sikari                     creature 71828
 *   npc_pvg_companion                  creatures 72218 (Oto), 72219 (Ki), 72220 (Sooli), 72221 (Kavan)
 *
 * DC deltas vs LoA:
 *   * Area triggers (amber globule, lava, the rune of Berserking) are done by the creatures' scripts.
 *   * A flamecaller throws four pools of lava, two of them near his victim. Lava burns the other illusions.
 *   * The Guardian lets nothing through from the front while he defends, whatever the attacker's expertise.
 *   * Nobody gives up a fight: whoever has no enemy looks for the next one.
 */

#include "Containers.h"
#include "Creature.h"
#include "CreatureScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "Random.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "Spell.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "TaskScheduler.h"
#include "TemporarySummon.h"
#include "../pandaria_script_helpers.h"
#include "pandaria_scenario.h"
#include "proving_grounds_dc.h"
#include <algorithm>
#include <cmath>
#include <utility>
#include <vector>

namespace ProvingGrounds
{
// 61636 - Trial Master Rotun
class npc_pvg_rotun : public CreatureScript
{
public:
    npc_pvg_rotun() : CreatureScript("npc_pvg_rotun") { }

    struct npc_pvg_rotunAI : public ScriptedAI
    {
        npc_pvg_rotunAI(Creature* creature) : ScriptedAI(creature)
        {
            me->SetReactState(REACT_PASSIVE);
            me->setActive(true);
        }

        void EnterEvadeMode(EvadeReason /*why*/) override { }
        void UpdateAI(uint32 /*diff*/) override { }
    };

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        player->PrepareGossipMenu(creature, creature->GetGossipMenuId(), true);

        TrialMaster const* trial = GetTrialMaster(creature);
        if (trial && trial->IsTrialRunning())
            AddGossipItemFor(player, GOSSIP_ICON_CHAT, "I give up this trial.", GOSSIP_SENDER_MAIN, ActionGiveUp);
        else if (trial)
            for (uint8 discipline = 0; discipline < DISCIPLINE_COUNT; ++discipline)
                AddGossipItemFor(player, GOSSIP_ICON_BATTLE, DisciplineOptions[discipline], GOSSIP_SENDER_MAIN,
                    ActionDiscipline + discipline);

        AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Take me back.", GOSSIP_SENDER_MAIN, ActionLeave);
        DCPandaria::SendGossipMenuWithQuests(player, creature);
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
    {
        ClearGossipMenuFor(player);

        TrialMaster* trial = GetTrialMaster(creature);
        if (action >= ActionDiscipline && action < ActionDiscipline + DISCIPLINE_COUNT)
        {
            uint32 const firstMedal = ActionTrial + (action - ActionDiscipline) * MEDAL_COUNT;
            for (uint8 medal = 0; medal < MEDAL_COUNT; ++medal)
                AddGossipItemFor(player, GOSSIP_ICON_BATTLE, MedalOptions[medal], GOSSIP_SENDER_MAIN,
                    firstMedal + medal);

            SendGossipMenuFor(player, player->GetGossipTextId(creature->GetGossipMenuId(), creature),
                creature->GetGUID());
            return true;
        }

        CloseGossipMenuFor(player);
        if (action == ActionLeave)
            DCPandaria::LeaveScenario(player);
        else if (action == ActionGiveUp && trial && (trial->GetFighter() == player || player->IsGameMaster()))
            trial->LoseTrial();
        else if (action >= ActionTrial && action < ActionTrial + TrialCount && trial)
        {
            uint32 const index = action - ActionTrial;
            if (!trial->StartTrial(player, uint8(index / MEDAL_COUNT), uint8(index % MEDAL_COUNT)))
                DCPandaria::SayIfText(creature, SAY_GUESTS, player);
        }

        return true;
    }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetPVGAI<npc_pvg_rotunAI>(creature);
    }

private:
    static uint8 const SAY_GUESTS = 13;

    static uint32 const TrialCount = uint32(DISCIPLINE_COUNT) * MEDAL_COUNT;

    static uint32 const ActionLeave = GOSSIP_ACTION_INFO_DEF + 1;
    static uint32 const ActionGiveUp = GOSSIP_ACTION_INFO_DEF + 2;
    static uint32 const ActionDiscipline = GOSSIP_ACTION_INFO_DEF + 10;     // + the discipline
    static uint32 const ActionTrial = GOSSIP_ACTION_INFO_DEF + 20;          // + discipline * MEDAL_COUNT + medal

    static constexpr char const* DisciplineOptions[DISCIPLINE_COUNT] =
    {
        "I want to take the trial of damage.",
        "I want to take the trial of protection. (You guard Sikari the Mistweaver.)",
        "I want to take the trial of healing. (You keep four fighters alive.)"
    };

    static constexpr char const* MedalOptions[MEDAL_COUNT] =
    {
        "Bronze: 5 waves.",
        "Silver: 8 waves.",
        "Gold: 10 waves.",
        "Endless: the waves of gold, again and again, a little stronger each time."
    };
};

// What everybody in the arena shares: nobody gives up a fight and goes home.
struct TrialAI : public ScriptedAI
{
    TrialAI(Creature* creature) : ScriptedAI(creature), _trial(GetTrialMaster(creature)) { }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

protected:
    // The timers go on during a cast, and what is due comes after it. They stand still during a stun.
    // True if he is free to strike.
    bool RunTimers(uint32 diff)
    {
        if (me->HasUnitState(UNIT_STATE_STUNNED))
            return false;

        _waited += diff;
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return false;

        scheduler.Update(std::exchange(_waited, 0));
        return !me->HasUnitState(UNIT_STATE_CASTING);
    }

    // What did not work, because something else was due as well, comes a little later.
    static Milliseconds NextTime(SpellCastResult result, Milliseconds time)
    {
        return result == SPELL_CAST_OK ? time : 500ms;
    }

    TrialMaster* _trial;

private:
    uint32 _waited = 0;
};

// What all illusions share
struct IllusionAI : public TrialAI
{
    IllusionAI(Creature* creature) : TrialAI(creature)
    {
        me->SetRegeneratingHealth(false);
        me->SetCorpseDelay(5);

        // They can be stunned, rooted, silenced and interrupted, but nobody takes them out of the trial.
        for (Mechanics mechanic : { MECHANIC_CHARM, MECHANIC_DISORIENTED, MECHANIC_FEAR, MECHANIC_FREEZE,
            MECHANIC_POLYMORPH, MECHANIC_HORROR, MECHANIC_SAPPED })
            me->ApplySpellImmune(0, IMMUNITY_MECHANIC, mechanic, true);
    }
};

// The trial of damage: they do not strike back.
struct PracticeIllusionAI : public IllusionAI
{
    PracticeIllusionAI(Creature* creature) : IllusionAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void UpdateAI(uint32 diff) override
    {
        RunTimers(diff);
    }

protected:
    void FaceFighter()
    {
        if (Player* fighter = _trial->GetFighter())
            me->SetFacingToObject(fighter);
    }

    // Runs from place to place around the middle of the arena
    void Roam(float range)
    {
        scheduler.Schedule(500ms, [this, range](TaskContext context)
        {
            if (!me->isMoving())
            {
                float const angle = frand(0.0f, 2.0f * float(M_PI));
                float const distance = range * std::sqrt(frand(0.05f, 1.0f));
                me->GetMotionMaster()->MovePoint(0, ArenaCenter.GetPositionX() + distance * std::cos(angle),
                    ArenaCenter.GetPositionY() + distance * std::sin(angle), ArenaCenter.GetPositionZ());
            }

            context.Repeat(500ms);
        });
    }
};

// 71062, 71080 - Illusionary Slayer
// 71067, 71078 - Illusionary Varmint
struct npc_pvg_illusion : public PracticeIllusionAI
{
    npc_pvg_illusion(Creature* creature) : PracticeIllusionAI(creature) { }
};

// 71064, 71079 - Illusionary Guardian
struct npc_pvg_guardian : public PracticeIllusionAI
{
    static constexpr uint32 SPELL_DEFEND = 142174;

    npc_pvg_guardian(Creature* creature) : PracticeIllusionAI(creature)
    {
        scheduler.Schedule(1s, [this](TaskContext context)
        {
            FaceFighter();
            context.Repeat(NextTime(DoCastSelf(SPELL_DEFEND), 15s));
        });
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType type, SpellSchoolMask /*school*/) override
    {
        if (attacker && attacker != me && (type == DIRECT_DAMAGE || type == SPELL_DIRECT_DAMAGE)
            && me->HasAura(SPELL_DEFEND) && me->HasInArc(float(M_PI), attacker))
            damage = 0;
    }
};

// 71068, 71077 - Illusionary Amber-Weaver
struct npc_pvg_amber_weaver : public PracticeIllusionAI
{
    static constexpr uint32 SPELL_AMBER_GLOBULE = 949100;

    npc_pvg_amber_weaver(Creature* creature) : PracticeIllusionAI(creature)
    {
        scheduler.Schedule(2s, [this](TaskContext context)
        {
            FaceFighter();
            context.Repeat(NextTime(DoCastSelf(SPELL_AMBER_GLOBULE), 11s));
        });
    }

    void SpellHit(Unit* /*caster*/, SpellInfo const* spell) override
    {
        if (spell->Id == SPELL_AMBER_GLOBULE)
            me->SummonCreature(NPC_AMBER_GLOBULE, me->GetNearPosition(2.0f, 0.0f), TEMPSUMMON_TIMED_DESPAWN,
                12 * IN_MILLISECONDS);
    }
};

// 873100 - Volatile Amber Globule: floats after the player and bursts at whatever it touches
struct npc_pvg_amber_globule : public TrialAI
{
    static constexpr uint32 SPELL_DETONATION = 949101;

    npc_pvg_amber_globule(Creature* creature) : TrialAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetSpeed(MOVE_RUN, 0.55f);          // a player walks away from it, but must not stand still
    }

    void UpdateAI(uint32 diff) override
    {
        uint32 const step = 250;
        uint32 const armTime = 1500;            // away from the one who made it

        _age += diff;
        _stepTime += diff;
        if (_stepTime < step || _hasBurst)
            return;

        _stepTime = 0;
        Player* fighter = _trial->GetFighter();
        if (!fighter)
        {
            _hasBurst = true;
            me->DespawnOrUnsummon();
            return;
        }

        std::vector<Unit*> around;
        for (Creature* illusion : _trial->GetIllusions())
            around.push_back(illusion);
        around.push_back(fighter);

        if (_age >= armTime && std::any_of(around.begin(), around.end(),
            [this](Unit const* unit) { return me->GetExactDist2d(unit) < 2.5f; }))
        {
            Burst(around);
            return;
        }

        if (_target.GetExactDist2d(fighter) > 1.0f)
        {
            _target.Relocate(fighter);
            me->GetMotionMaster()->MovePoint(0, _target);
        }
    }

private:
    // Everybody casts it on himself: friend and foe are the same to amber.
    void Burst(std::vector<Unit*> const& around)
    {
        _hasBurst = true;
        for (Unit* unit : around)
            if (me->GetExactDist2d(unit) < 5.0f)
                unit->CastSpell(unit, SPELL_DETONATION, true);

        me->DespawnOrUnsummon(200ms);
    }

    Position _target;
    uint32 _age = 0;
    uint32 _stepTime = 0;
    bool _hasBurst = false;
};

// 71069, 71076 - Illusionary Mystic
struct npc_pvg_mystic : public PracticeIllusionAI
{
    static constexpr uint32 SPELL_HEAL_ILLUSION = 142238;

    npc_pvg_mystic(Creature* creature) : PracticeIllusionAI(creature)
    {
        scheduler.Schedule(7s, [this](TaskContext context)
        {
            Creature* wounded = nullptr;
            for (Creature* illusion : _trial->GetIllusions())
                if (illusion->GetHealthPct() < (wounded ? wounded->GetHealthPct() : 90.0f))
                    wounded = illusion;

            if (wounded)
                context.Repeat(NextTime(DoCast(wounded, SPELL_HEAL_ILLUSION), 14s));
            else
                context.Repeat(2s);
        });
    }
};

// 71414, 71415 - Illusionary Banana-Tosser
struct npc_pvg_banana_tosser : public PracticeIllusionAI
{
    static constexpr uint32 SPELL_BANANA_TOSS = 142628;

    npc_pvg_banana_tosser(Creature* creature) : PracticeIllusionAI(creature)
    {
        Roam(22.0f);
        scheduler.Schedule(2s, [this](TaskContext context)
        {
            Player const* fighter = _trial->GetFighter();
            if (fighter && !me->IsWithinDistInMap(fighter, 8.0f))
                me->CastSpell(fighter->GetPositionX(), fighter->GetPositionY(), fighter->GetPositionZ(),
                    SPELL_BANANA_TOSS, true);

            context.Repeat(1s);
        });
    }
};

// 71070, 71075 - Illusionary Banshee: whoever does not kill her in time loses the trial
struct npc_pvg_banshee : public PracticeIllusionAI
{
    npc_pvg_banshee(Creature* creature) : PracticeIllusionAI(creature),
        _fuse(me->GetEntry() == NPC_LARGE_BANSHEE ? SPELL_FUSE_20 : SPELL_FUSE_10), _isLit(false)
    {
        Roam(10.0f);
    }

    void SetData(uint32 type, uint32 data) override
    {
        if (type == DATA_FUSE)
            _fuse = data;
    }

    void UpdateAI(uint32 diff) override
    {
        if (!_isLit)
        {
            _isLit = true;
            DoCastSelf(_fuse, true);
        }
        else if (!me->HasAura(_fuse))
        {
            _trial->LoseTrial();
            return;
        }

        PracticeIllusionAI::UpdateAI(diff);
    }

private:
    uint32 _fuse;
    bool _isLit;
};

// 71072, 71074 - Illusionary Sha
struct npc_pvg_sha : public PracticeIllusionAI
{
    static constexpr uint32 SPELL_SHA_BARRIER = 142427;
    static constexpr uint32 SPELL_EXPOSED = 142489;

    npc_pvg_sha(Creature* creature) : PracticeIllusionAI(creature), _isExposed(true), _time(0) { }

    // Not the scheduler: being exposed is a stun.
    void UpdateAI(uint32 diff) override
    {
        if (_time > diff)
        {
            _time -= diff;
            return;
        }

        _isExposed = !_isExposed;
        me->RemoveAurasDueToSpell(_isExposed ? SPELL_SHA_BARRIER : SPELL_EXPOSED);
        DoCastSelf(_isExposed ? SPELL_EXPOSED : SPELL_SHA_BARRIER, true);
        _time = (_isExposed ? 20 : 40) * IN_MILLISECONDS;
    }

private:
    bool _isExposed;
    uint32 _time;
};

// 73333 - Berserking: a rune on the ground
struct npc_pvg_berserking : public TrialAI
{
    static constexpr uint32 SPELL_BERSERKING = 147293;

    npc_pvg_berserking(Creature* creature) : TrialAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        scheduler.Schedule(100ms, [this](TaskContext /*context*/)
        {
            // Goes with the creature
            me->SummonGameObject(GO_BERSERKING_RUNE, me->GetPositionX(), me->GetPositionY(), me->GetPositionZ(),
                me->GetOrientation(), 0.0f, 0.0f, 0.0f, 0.0f, 0);
        });
        scheduler.Schedule(500ms, [this](TaskContext context)
        {
            Player* fighter = _trial->GetFighter();
            if (!fighter || me->GetExactDist2d(fighter) > 3.0f)
            {
                context.Repeat(250ms);
                return;
            }

            fighter->CastSpell(fighter, SPELL_BERSERKING, true);
            me->DespawnOrUnsummon();
        });
    }

    void UpdateAI(uint32 diff) override
    {
        RunTimers(diff);
    }
};

// The trials of protection and of healing: they go for Sikari, or for Oto.
struct AttackingIllusionAI : public IllusionAI
{
    AttackingIllusionAI(Creature* creature) : IllusionAI(creature) { }

    // The healer is left alone.
    bool CanAIAttack(Unit const* target) const override
    {
        return _trial->GetDiscipline() != DISCIPLINE_HEALING || !target->GetCharmerOrOwnerPlayerOrPlayerItself();
    }

    void UpdateAI(uint32 diff) override
    {
        UpdateAlways(diff);
        if (!UpdateVictim())
        {
            if (_seekTime > diff)
                _seekTime -= diff;
            else
            {
                _seekTime = 1 * IN_MILLISECONDS;
                SeekEnemy();
            }

            return;
        }

        if (RunTimers(diff) && !IsRangedUnit())
            DoMeleeAttackIfReady();
    }

protected:
    // Also without an enemy, stunned or casting
    virtual void UpdateAlways(uint32 /*diff*/) { }

    bool IsVictimInReach() const
    {
        return me->GetVictim() && me->IsWithinMeleeRange(me->GetVictim());
    }

    // Repeats a strike; what needs an enemy in reach waits for him.
    void ScheduleStrike(Milliseconds first, uint32 spell, Milliseconds min, Milliseconds max)
    {
        scheduler.Schedule(first, [this, spell, min, max](TaskContext context)
        {
            if (!IsVictimInReach())
            {
                context.Repeat(500ms);
                return;
            }

            context.Repeat(NextTime(DoCastVictim(spell), randtime(min, max)));
        });
    }

    // One of those the healer keeps alive, not Oto
    Creature* SelectCompanion() const
    {
        std::vector<Creature*> companions = _trial->GetCompanions();
        std::erase_if(companions, [](Creature const* companion) { return companion->GetEntry() == NPC_OTO; });
        return companions.empty() ? nullptr : Acore::Containers::SelectRandomContainerElement(companions);
    }

private:
    void SeekEnemy()
    {
        std::vector<Creature*> const companions = _trial->GetCompanions();
        if (companions.empty())
            return;

        // The player takes them from Sikari; from Oto nobody shall.
        bool const isHealing = _trial->GetDiscipline() == DISCIPLINE_HEALING;
        DoAddThreat(companions.front(), isHealing ? 10000000.0f : 100.0f);
        if (!isHealing)
            if (Player* fighter = _trial->GetFighter())
                DoAddThreat(fighter, 0.0f);

        AttackStart(companions.front());
    }

    uint32 _seekTime = 0;
};

// 71829, 71830, 72336, 72337 - Illusionary Ripper
struct npc_pvg_ripper : public AttackingIllusionAI
{
    npc_pvg_ripper(Creature* creature) : AttackingIllusionAI(creature) { }
};

// 71831, 71832 - Illusionary Forager
struct npc_pvg_forager : public AttackingIllusionAI
{
    static constexpr uint32 SPELL_STING = 144113;

    npc_pvg_forager(Creature* creature) : AttackingIllusionAI(creature)
    {
        ScheduleStrike(Milliseconds(urand(3000, 7000)), SPELL_STING, 6s, 12s);
    }
};

// 71835, 71836, 72338, 72339 - Illusionary Flamecaller
struct npc_pvg_flamecaller : public AttackingIllusionAI
{
    static constexpr uint32 SPELL_FIREBALL = 147601;
    static constexpr uint32 SPELL_INVOKE_LAVA = 144374;
    static constexpr uint32 SPELL_THROW_LAVA = 144376;
    static constexpr uint32 SPELL_LAVA_BURNS = 144383;

    npc_pvg_flamecaller(Creature* creature) : AttackingIllusionAI(creature)
    {
        scheduler.Schedule(1s, [this](TaskContext context)
        {
            context.Repeat(NextTime(DoCastVictim(SPELL_FIREBALL), 2500ms));
        });
        scheduler.Schedule(5s, [this](TaskContext context)
        {
            context.Repeat(NextTime(DoCastSelf(SPELL_INVOKE_LAVA), 20s));
        });
    }

    bool IsRangedUnit() const override { return true; }

    void AttackStart(Unit* target) override
    {
        AttackStartCaster(target, 30.0f);
    }

    void SpellHit(Unit* /*caster*/, SpellInfo const* spell) override
    {
        if (spell->Id != SPELL_INVOKE_LAVA)
            return;

        if (Unit const* victim = me->GetVictim())
            for (uint32 i = 0; i < 2; ++i)
                ThrowLava(*victim, 2.0f, 7.0f);

        for (uint32 i = 0; i < 2; ++i)
            ThrowLava(ArenaCenter, 3.0f, 18.0f);
    }

protected:
    void UpdateAlways(uint32 diff) override
    {
        _clock += diff;
        _burnTime += diff;
        if (_burnTime < IN_MILLISECONDS)
            return;

        _burnTime = 0;
        std::erase_if(_pools, [this](Pool const& pool) { return _clock >= pool.Until; });
        if (_pools.empty())
            return;

        for (Creature* illusion : _trial->GetIllusions())
            if (illusion != me && std::any_of(_pools.begin(), _pools.end(), [this, illusion](Pool const& pool)
                { return _clock >= pool.From && pool.Where.GetExactDist2d(illusion) < 4.0f; }))
                illusion->CastCustomSpell(SPELL_LAVA_BURNS, SPELLVALUE_BASE_POINT0,
                    int32(illusion->CountPctFromMaxHealth(4)), illusion, true);
    }

private:
    struct Pool
    {
        Position Where;
        uint32 From;
        uint32 Until;
    };

    void ThrowLava(Position const& around, float minDistance, float maxDistance)
    {
        uint32 const flightTime = 1500;
        uint32 const poolTime = 30 * IN_MILLISECONDS;

        float const angle = frand(0.0f, 2.0f * float(M_PI));
        float const distance = frand(minDistance, maxDistance);
        Position const where = { around.GetPositionX() + distance * std::cos(angle),
            around.GetPositionY() + distance * std::sin(angle), ArenaCenter.GetPositionZ() };

        me->CastSpell(where.GetPositionX(), where.GetPositionY(), where.GetPositionZ(), SPELL_THROW_LAVA, true);
        _pools.push_back({ where, _clock + flightTime, _clock + flightTime + poolTime });
    }

    std::vector<Pool> _pools;
    uint32 _clock = 0;
    uint32 _burnTime = 0;
};

// 71833, 71834 - Illusionary Wind-Guard
struct npc_pvg_wind_guard : public AttackingIllusionAI
{
    static constexpr uint32 SPELL_WING_BLAST = 144106;

    npc_pvg_wind_guard(Creature* creature) : AttackingIllusionAI(creature)
    {
        ScheduleStrike(6s, SPELL_WING_BLAST, 8s, 12s);
    }

    // Whom he has blown away he forgets.
    void SpellHitTarget(Unit* target, SpellInfo const* spell) override
    {
        if (spell->Id == SPELL_WING_BLAST && target->IsPlayer())
            DoModifyThreatByPercent(target, -100);
    }
};

// 71838, 71839 - Illusionary Ambusher
struct npc_pvg_ambusher : public AttackingIllusionAI
{
    static constexpr uint32 SPELL_FAN_OF_BANANAS = 144398;

    npc_pvg_ambusher(Creature* creature) : AttackingIllusionAI(creature)
    {
        ScheduleStrike(2s, SPELL_FAN_OF_BANANAS, 2s, 4s);
    }
};

// 71841, 71842, 72340, 72341 - Illusionary Conqueror
struct npc_pvg_conqueror : public AttackingIllusionAI
{
    static constexpr uint32 SPELL_POWERFUL_SLAM = 144401;
    static constexpr uint32 SPELL_ENRAGE = 144404;
    static constexpr uint32 SPELL_ENRAGE_H = 145411;

    npc_pvg_conqueror(Creature* creature) : AttackingIllusionAI(creature)
    {
        if (me->GetEntry() == NPC_LARGE_CONQUEROR_H || me->GetEntry() == NPC_SMALL_CONQUEROR_H)
        {
            ScheduleStrike(8s, SPELL_ENRAGE_H, 15s, 25s);
            return;
        }

        ScheduleStrike(5s, SPELL_POWERFUL_SLAM, 10s, 10s);
        ScheduleStrike(11s, SPELL_ENRAGE, 50s, 50s);
    }
};

// 72342, 72343 - Illusionary Hive-Singer
struct npc_pvg_hive_singer : public AttackingIllusionAI
{
    static constexpr uint32 SPELL_SONIC_BLAST = 145200;

    npc_pvg_hive_singer(Creature* creature) : AttackingIllusionAI(creature)
    {
        scheduler.Schedule(4s, [this](TaskContext context)
        {
            context.Repeat(NextTime(DoCastSelf(SPELL_SONIC_BLAST), randtime(6s, 10s)));
        });
    }

    bool IsRangedUnit() const override { return true; }

    void AttackStart(Unit* target) override
    {
        AttackStartCaster(target, 20.0f);
    }
};

// 72344, 72346 - Illusionary Aqualyte
struct npc_pvg_aqualyte : public AttackingIllusionAI
{
    static constexpr uint32 SPELL_AQUA_BOMB = 145206;
    static constexpr uint32 SPELL_AQUA_BOMB_BURST = 145208;

    npc_pvg_aqualyte(Creature* creature) : AttackingIllusionAI(creature)
    {
        scheduler.Schedule(5s, [this](TaskContext context)
        {
            if (Creature* target = SelectCompanion())
            {
                DoCast(target, SPELL_AQUA_BOMB);
                _bombed = target->GetGUID();
                _burstTime = 5800;
            }

            context.Repeat(10s, 14s);
        });
    }

protected:
    // The bomb bursts if nobody has dispelled it.
    void UpdateAlways(uint32 diff) override
    {
        if (!_burstTime)
            return;

        if (_burstTime > diff)
        {
            _burstTime -= diff;
            return;
        }

        _burstTime = 0;
        Unit* target = ObjectAccessor::GetUnit(*me, _bombed);
        if (!target || !target->HasAura(SPELL_AQUA_BOMB))
            return;

        target->RemoveAurasDueToSpell(SPELL_AQUA_BOMB);
        me->CastSpell(target, SPELL_AQUA_BOMB_BURST, true);
    }

private:
    ObjectGuid _bombed;
    uint32 _burstTime = 0;
};

// 72386, 72387 - Illusionary Tunneler
struct npc_pvg_tunneler : public AttackingIllusionAI
{
    static constexpr uint32 SPELL_BURROW = 145260;
    static constexpr uint32 SPELL_CHOMP = 145263;

    npc_pvg_tunneler(Creature* creature) : AttackingIllusionAI(creature)
    {
        scheduler.Schedule(6s, [this](TaskContext context)
        {
            context.Repeat(NextTime(DoCastSelf(SPELL_BURROW), randtime(12s, 16s)));
        });
    }

    // Pops up under somebody else and bites
    void SpellHit(Unit* /*caster*/, SpellInfo const* spell) override
    {
        if (spell->Id != SPELL_BURROW)
            return;

        Creature* target = SelectCompanion();
        if (!target)
            return;

        Position const where = target->GetNearPosition(1.5f, float(M_PI));
        me->NearTeleportTo(where.GetPositionX(), where.GetPositionY(), where.GetPositionZ(),
            where.GetAngle(target));
        me->CastSpell(target, SPELL_CHOMP, true);
    }
};

// Who fights at the player's side
struct AllyAI : public TrialAI
{
    AllyAI(Creature* creature) : TrialAI(creature)
    {
        me->SetRegeneratingHealth(false);
        me->SetReactState(REACT_DEFENSIVE);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!_trial->GetFighter())
            return;

        UpdateAlways(diff);
        Unit const* victim = me->GetVictim();
        if (!victim || !victim->IsAlive())
        {
            Creature* next = SelectNearestIllusion(100.0f);
            if (!next)
                return;

            AttackStart(next);
        }

        if (RunTimers(diff) && !IsRangedUnit())
            DoMeleeAttackIfReady();
    }

protected:
    // Also without an enemy, stunned or casting
    virtual void UpdateAlways(uint32 /*diff*/) { }

    Creature* SelectNearestIllusion(float range) const
    {
        Creature* nearest = nullptr;
        for (Creature* illusion : _trial->GetIllusions())
        {
            float const distance = me->GetExactDist(illusion);
            if (distance < range)
            {
                range = distance;
                nearest = illusion;
            }
        }

        return nearest;
    }

    uint32 CountIllusionsWithin(WorldObject const* center, float range) const
    {
        std::vector<Creature*> const illusions = _trial->GetIllusions();
        return uint32(std::count_if(illusions.begin(), illusions.end(),
            [center, range](Creature const* illusion) { return center->IsWithinDistInMap(illusion, range); }));
    }
};

// 71828 - Sikari the Mistweaver
struct npc_pvg_sikari : public AllyAI
{
    static constexpr uint32 SPELL_JOIN_PARTY = 144416;
    static constexpr uint32 SPELL_CHI_BURST = 144103;
    static constexpr uint32 SPELL_JADE_LIGHTNING = 144076;
    static constexpr uint32 SPELL_RENEWING_MIST = 144080;

    npc_pvg_sikari(Creature* creature) : AllyAI(creature)
    {
        scheduler.Schedule(1s, [this](TaskContext context)
        {
            if (!me->HasAura(SPELL_JOIN_PARTY))
                DoCastSelf(SPELL_JOIN_PARTY, true);

            context.Repeat(NextTime(DoCastVictim(SPELL_CHI_BURST), 2s));
        });
        scheduler.Schedule(3s, [this](TaskContext context)
        {
            if (Player* fighter = _trial->GetFighter())
                me->CastSpell(fighter, SPELL_RENEWING_MIST, true);

            me->CastSpell(me, SPELL_RENEWING_MIST, true);
            context.Repeat(16s);
        });
        scheduler.Schedule(6s, [this](TaskContext context)
        {
            if (CountIllusionsWithin(me, 40.0f) > 3)
                context.Repeat(NextTime(DoCastSelf(SPELL_JADE_LIGHTNING), 12s));
            else
                context.Repeat(2s);
        });
    }

    bool IsRangedUnit() const override { return true; }

    void AttackStart(Unit* target) override
    {
        AttackStartNoMove(target);
    }
};

// 72218 - Oto the Protector
// 72219 - Ki the Assassin
// 72220 - Sooli the Survivalist
// 72221 - Kavan the Arcanist
struct npc_pvg_companion : public AllyAI
{
    enum Spells
    {
        // Oto
        SPELL_OTO_STRIKE            = 145060,
        SPELL_OTO_THUNDER_CLAP      = 145046,
        SPELL_OTO_SHIELD_WALL       = 145057,

        // Ki
        SPELL_KI_STRIKE             = 145414,
        SPELL_KI_FAN_OF_KNIVES      = 145422,
        SPELL_KI_KICK               = 145427,

        // Kavan
        SPELL_KAVAN_BOLT            = 145434,
        SPELL_KAVAN_BARRAGE         = 145437,
        SPELL_KAVAN_COUNTERSPELL    = 145530,
        SPELL_KAVAN_TIME_WARP       = 145534,

        // Sooli
        SPELL_SOOLI_SHOT            = 145654,
        SPELL_SOOLI_EXPLOSIVE_SHOT  = 145661,
        SPELL_SOOLI_MULTI_SHOT      = 145667,
        SPELL_SOOLI_SILENCING_SHOT  = 147362,

        SPELL_CHOMP                 = 145263
    };

    static constexpr uint8 SAY_OTO_SHIELD_WALL = 2;

    npc_pvg_companion(Creature* creature) : AllyAI(creature)
    {
        switch (me->GetEntry())
        {
            case NPC_OTO:
                ScheduleMelee(1500ms, SPELL_OTO_STRIKE);
                ScheduleMelee(7500ms, SPELL_OTO_THUNDER_CLAP);
                scheduler.Schedule(1s, [this](TaskContext context)
                {
                    bool const isWeak = me->HealthBelowPct(50);
                    if (isWeak)
                    {
                        DoCastSelf(SPELL_OTO_SHIELD_WALL, true);
                        DCPandaria::SayIfText(me, SAY_OTO_SHIELD_WALL);
                    }

                    context.Repeat(isWeak ? 30s : 1s);
                });
                break;
            case NPC_KI:
                SetKick(SPELL_KI_KICK, 8.0f, 7s);
                ScheduleMelee(3500ms, SPELL_KI_STRIKE);
                ScheduleForMany(SPELL_KI_FAN_OF_KNIVES, 10.0f, 6s);
                break;
            case NPC_KAVAN:
                SetKick(SPELL_KAVAN_COUNTERSPELL, 40.0f, 12s);
                ScheduleRanged(2100ms, SPELL_KAVAN_BOLT);
                ScheduleRanged(8s, SPELL_KAVAN_BARRAGE);
                break;
            case NPC_SOOLI:
                SetKick(SPELL_SOOLI_SILENCING_SHOT, 40.0f, 17s);
                ScheduleRanged(2500ms, SPELL_SOOLI_SHOT);
                ScheduleRanged(8s, SPELL_SOOLI_EXPLOSIVE_SHOT);
                ScheduleForMany(SPELL_SOOLI_MULTI_SHOT, 8.0f, 10s);
                break;
            default:
                break;
        }
    }

    bool IsRangedUnit() const override
    {
        return me->GetEntry() == NPC_KAVAN || me->GetEntry() == NPC_SOOLI;
    }

    void AttackStart(Unit* target) override
    {
        if (IsRangedUnit())
            AttackStartCaster(target, 30.0f);
        else
            AllyAI::AttackStart(target);
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_TIME_WARP && me->GetEntry() == NPC_KAVAN)
            DoCastSelf(SPELL_KAVAN_TIME_WARP, true);
    }

protected:
    void UpdateAlways(uint32 diff) override
    {
        _kickTime = _kickTime > diff ? _kickTime - diff : 0;
        _checkTime += diff;
        if (_checkTime < 500)
            return;

        _checkTime = 0;

        // Who is healed up shakes the tunneler off, but not before the bite has hurt.
        if (Aura const* bite = me->GetAura(SPELL_CHOMP))
            if (bite->GetMaxDuration() - bite->GetDuration() >= 3 * IN_MILLISECONDS && me->GetHealthPct() > 90.0f)
                me->RemoveAurasDueToSpell(SPELL_CHOMP);

        if (_kick && !_kickTime)
            Kick();
    }

private:
    void ScheduleMelee(Milliseconds every, uint32 spell)
    {
        scheduler.Schedule(every, [this, every, spell](TaskContext context)
        {
            if (me->GetVictim() && me->IsWithinMeleeRange(me->GetVictim()))
                DoCastVictim(spell);

            context.Repeat(every);
        });
    }

    void ScheduleRanged(Milliseconds every, uint32 spell)
    {
        scheduler.Schedule(every, [this, every, spell](TaskContext context)
        {
            context.Repeat(NextTime(DoCastVictim(spell), every));
        });
    }

    void ScheduleForMany(uint32 spell, float range, Milliseconds every)
    {
        scheduler.Schedule(5s, [this, spell, range, every](TaskContext context)
        {
            Unit const* victim = me->GetVictim();
            if (victim && CountIllusionsWithin(IsRangedUnit() ? victim : me, range) > 2)
                context.Repeat(NextTime(DoCastVictim(spell), every));
            else
                context.Repeat(2s);
        });
    }

    // The first one is late, and each has his own: the healer has to live with some of the spells.
    void SetKick(uint32 spell, float range, Milliseconds first)
    {
        _kick = spell;
        _kickRange = range;
        _kickTime = uint32(first.count());
    }

    void Kick()
    {
        for (Creature* illusion : _trial->GetIllusions())
        {
            Spell const* spell = illusion->GetCurrentSpell(CURRENT_GENERIC_SPELL);
            if (!spell || spell->getState() != SPELL_STATE_PREPARING
                || spell->GetSpellInfo()->PreventionType != SPELL_PREVENTION_TYPE_SILENCE
                || !me->IsWithinDistInMap(illusion, _kickRange))
                continue;

            me->CastSpell(illusion, _kick, true);
            _kickTime = 15 * IN_MILLISECONDS;
            return;
        }
    }

    uint32 _kick = 0;
    float _kickRange = 0.0f;
    uint32 _kickTime = 0;
    uint32 _checkTime = 0;
};
}

void AddSC_proving_grounds()
{
    using namespace ProvingGrounds;

    new npc_pvg_rotun();
    RegisterPVGCreatureAI(npc_pvg_illusion);
    RegisterPVGCreatureAI(npc_pvg_guardian);
    RegisterPVGCreatureAI(npc_pvg_amber_weaver);
    RegisterPVGCreatureAI(npc_pvg_amber_globule);
    RegisterPVGCreatureAI(npc_pvg_mystic);
    RegisterPVGCreatureAI(npc_pvg_banana_tosser);
    RegisterPVGCreatureAI(npc_pvg_banshee);
    RegisterPVGCreatureAI(npc_pvg_sha);
    RegisterPVGCreatureAI(npc_pvg_berserking);
    RegisterPVGCreatureAI(npc_pvg_ripper);
    RegisterPVGCreatureAI(npc_pvg_forager);
    RegisterPVGCreatureAI(npc_pvg_flamecaller);
    RegisterPVGCreatureAI(npc_pvg_wind_guard);
    RegisterPVGCreatureAI(npc_pvg_ambusher);
    RegisterPVGCreatureAI(npc_pvg_conqueror);
    RegisterPVGCreatureAI(npc_pvg_hive_singer);
    RegisterPVGCreatureAI(npc_pvg_aqualyte);
    RegisterPVGCreatureAI(npc_pvg_tunneler);
    RegisterPVGCreatureAI(npc_pvg_sikari);
    RegisterPVGCreatureAI(npc_pvg_companion);
}
