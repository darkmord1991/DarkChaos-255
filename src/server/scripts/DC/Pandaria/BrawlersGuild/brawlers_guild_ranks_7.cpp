/*
 * The Brawler's Guild in Brawl'gar Arena (map 1043): the opponents of rank 7.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8 (GPL-2.0-or-later, see brawlers_guild.h).
 *
 *   npc_dc_brawl_gg_engineering    creatures 67488 Max Megablast, 67487 Bo Bobble
 *   npc_dc_brawl_shield_generator  creature 67500
 *   npc_dc_brawl_dark_summoner     creature 67678
 *   npc_dc_brawl_battletron        creature 67424
 *   npc_dc_brawl_battle_mine       creature 67422
 *   npc_dc_brawl_meatball          creature 67573
 *   npc_dc_brawl_strange_feeling   creature 871201
 *
 * The fights:
 *   GG Engineering   a goblin with rockets and a gnome with a death ray. Neither moves, and what hurts one hurts both.
 *                    Now and then one of them jumps to a generator in a corner of the ring, whose shield protects him
 *                    for ten seconds or until the generator is destroyed.
 *   Dark Summoner    nothing hurts him, except for twenty seconds after one of his ghosts has died.
 *   Battletron       eight mines circle around him, and nothing hurts him while one of them is left. Each one hurts the
 *                    brawler when it dies. Twenty seconds later he makes new ones.
 *   Meatball         a mountain of health. The orbs in the ring make the brawler stronger, more with each. After a
 *                    minute Meatball is mad.
 *
 * DC deltas vs LoA:
 *   * The Guardian's Light, with which MoP makes the ghosts visible, is not here: they can be attacked at once.
 *   * Battletron's mines come at their pace, whether or not he is interrupted, and all of them have to die.
 */

#include "brawlers_guild.h"
#include "../pandaria_script_helpers.h"
#include "MotionMaster.h"
#include "Player.h"
#include "Random.h"
#include "ScriptMgr.h"
#include "SpellInfo.h"
#include <list>
#include <vector>

namespace DCPandaria::BrawlersGuild
{
namespace
{
enum Spells
{
    // GG Engineering
    SPELL_EMERGENCY_TELEPORT        = 133162,
    SPELL_GNOMISH_DEATH_RAY         = 133172,
    SPELL_ROCKET_BARRAGE            = 133212,
    SPELL_ROCKET                    = 133228,
    SPELL_SHIELDED                  = 133249,

    // The Dark Summoner
    SPELL_SUMMON_GHOST              = 133465,
    SPELL_REVENGE_OF_THE_DEPARTED   = 133467,
    SPELL_DARK_PROTECTION           = 133499,
    SPELL_SHADOWBOLT                = 133655,

    // Battletron
    SPELL_CONJURE_MINES             = 133015,
    SPELL_UNSTABLE_MINE             = 133016,
    SPELL_MINE_EXPLODES             = 133017,
    SPELL_PROTECTED_BY_MINES        = 133018,
    SPELL_ZOT                       = 133038,

    // Meatball
    SPELL_MEATBALL_MAD              = 134911
};

enum Creatures
{
    NPC_BO_BOBBLE                   = 67487,
    NPC_MAX_MEGABLAST               = 67488,
    NPC_SHIELD_GENERATOR            = 67500,
    NPC_UNSTABLE_GHOST              = 67664,
    NPC_BATTLE_MINE                 = 67422,
    NPC_STRANGE_FEELING             = 871201
};

enum Texts
{
    SAY_ENGINEER_PARTNER            = 2,
    SAY_SUMMONER_VULNERABLE         = 3,
    SAY_SUMMONER_PROTECTED          = 4,
    SAY_MEATBALL_FIRST              = 2,
    SAY_MEATBALL_LAST               = 4,
    SAY_MEATBALL_MAD                = 5
};

enum Groups
{
    GROUP_PROTECTION                = 1
};

// One in each corner of the ring
std::array<Position, 4> const GeneratorPositions =
{{
    { 2014.96f, -4771.58f, 86.80f, 0.80f },
    { 2049.13f, -4770.80f, 86.80f, 2.35f },
    { 2048.04f, -4733.54f, 86.80f, 3.93f },
    { 2014.25f, -4734.19f, 86.80f, 5.50f }
}};

constexpr Milliseconds VulnerableFor    = 20s;
constexpr Milliseconds ShieldedFor      = 10s;
constexpr uint32 MaxGhosts              = 4;
constexpr uint8 MineCount               = 8;
constexpr float MineCircle              = 4.5f;
}

struct npc_dc_brawl_gg_engineering : public BrawlerAI
{
    npc_dc_brawl_gg_engineering(Creature* creature) : BrawlerAI(creature),
        _isMax(creature->GetEntry() == NPC_MAX_MEGABLAST)
    {
        SetStationary();
    }

    void FightStarted() override
    {
        if (_isMax)
        {
            for (Position const& position : GeneratorPositions)
                Summon(NPC_SHIELD_GENERATOR, position);

            ScheduleSpell(SPELL_ROCKET_BARRAGE, SpellTarget::Self, 1s, 1s, 13500ms, 13500ms);
        }
        else
            ScheduleSpell(SPELL_GNOMISH_DEATH_RAY, SpellTarget::Brawler, 1s, 1s, 3500ms, 3500ms);

        // One after the other
        background.Schedule(_isMax ? 20s : 38s, [this](TaskContext context)
        {
            if (FindGenerator())
            {
                me->CastStop();
                DoCastSelf(SPELL_EMERGENCY_TELEPORT);
            }

            context.Repeat(34s, 38s);
        });
    }

    void DoAction(int32 action) override
    {
        BrawlerAI::DoAction(action);

        // They have the same health: this is for the last point of it
        if (action == ACTION_PARTNER_DOWN)
            background.Schedule(1ms, [this](TaskContext const& /*context*/) { me->KillSelf(); });
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        if (spell->Id == SPELL_ROCKET_BARRAGE)
            background.Schedule(750ms, [this](TaskContext context)
            {
                Player const* fighter = GetFighter();
                if (!fighter || !IsChanneling(SPELL_ROCKET_BARRAGE))
                    return;

                Position const place = GetRandomPointNear(*fighter, 0.0f, 2.0f);
                me->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), SPELL_ROCKET, true);
                context.Repeat(750ms);
            });
        else if (spell->Id == SPELL_EMERGENCY_TELEPORT)
            GoToGenerator();
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType type, SpellSchoolMask school) override
    {
        BrawlerAI::DamageTaken(attacker, damage, type, school);
        if (!damage || _isShared || !attacker || attacker == me)
            return;

        if (!_hasComplained && me->HealthBelowPctDamaged(_isMax ? 25 : 50, damage))
        {
            _hasComplained = true;
            SayIfText(me, SAY_ENGINEER_PARTNER);
        }

        if (npc_dc_brawl_gg_engineering* partner = FindPartner())
            partner->TakeShare(attacker, damage);
    }

private:
    npc_dc_brawl_gg_engineering* FindPartner() const
    {
        std::list<Creature*> creatures;
        me->GetCreatureListWithEntryInGrid(creatures, _isMax ? NPC_BO_BOBBLE : NPC_MAX_MEGABLAST, 100.0f);
        for (Creature* creature : creatures)
            if (creature->IsAlive())
                return CAST_AI(npc_dc_brawl_gg_engineering, creature->AI());

        return nullptr;
    }

    void TakeShare(Unit* attacker, uint32 damage)
    {
        _isShared = true;
        Unit::DealDamage(attacker, me, damage, nullptr, NODAMAGE);
        _isShared = false;
    }

    Creature* FindGenerator() const
    {
        std::list<Creature*> creatures;
        me->GetCreatureListWithEntryInGrid(creatures, NPC_SHIELD_GENERATOR, 100.0f);
        std::vector<Creature*> free;
        for (Creature* creature : creatures)
            if (creature->IsAlive() && creature->GetExactDist2d(me) > 5.0f)
                free.push_back(creature);

        return free.empty() ? nullptr : free[urand(0, uint32(free.size()) - 1)];
    }

    void GoToGenerator()
    {
        Creature* generator = FindGenerator();
        if (!generator)
            return;

        Position const place = GetPointAround(*generator, generator->GetAngle(&ArenaCenter), 3.0f);
        me->NearTeleportTo(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(),
            place.GetAngle(&ArenaCenter));
        DoCastSelf(SPELL_SHIELDED, true);
        background.Schedule(250ms, [this, guid = generator->GetGUID()](TaskContext context)
        {
            constexpr uint32 checks = uint32(ShieldedFor / 250ms);
            Creature const* generator = me->GetMap()->GetCreature(guid);
            if (generator && generator->IsAlive() && context.GetRepeatCounter() + 1 < checks)
                context.Repeat(250ms);
            else
                me->RemoveAurasDueToSpell(SPELL_SHIELDED);
        });
    }

    bool const _isMax;
    bool _isShared = false;
    bool _hasComplained = false;
};

struct npc_dc_brawl_shield_generator : public BrawlerAI
{
    npc_dc_brawl_shield_generator(Creature* creature) : BrawlerAI(creature, true)
    {
        SetStationary();
        SetWithoutMelee();
    }
};

struct npc_dc_brawl_dark_summoner : public BrawlerAI
{
    npc_dc_brawl_dark_summoner(Creature* creature) : BrawlerAI(creature) { }

    void FightStarted() override
    {
        DoCastSelf(SPELL_DARK_PROTECTION, true);
        ScheduleSpell(SPELL_SHADOWBOLT, SpellTarget::Brawler, 3s, 3s, 5s, 9s);
        ScheduleSpell(SPELL_SUMMON_GHOST, SpellTarget::Self, 5500ms, 5500ms, 13s, 18s);
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        if (spell->Id == SPELL_SUMMON_GHOST && CountAlive(NPC_UNSTABLE_GHOST) < MaxGhosts)
            Summon(NPC_UNSTABLE_GHOST, GetRandomPointNear(*me, 5.0f, 12.0f));
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        if (summon->GetEntry() != NPC_UNSTABLE_GHOST || !IsFighting())
            return;

        if (me->HasAura(SPELL_DARK_PROTECTION))
            SayIfText(me, SAY_SUMMONER_VULNERABLE, GetFighter());

        me->RemoveAurasDueToSpell(SPELL_DARK_PROTECTION);
        DoCastSelf(SPELL_REVENGE_OF_THE_DEPARTED, true);
        background.CancelGroup(GROUP_PROTECTION);
        background.Schedule(VulnerableFor, GROUP_PROTECTION, [this](TaskContext const& /*context*/)
        {
            SayIfText(me, SAY_SUMMONER_PROTECTED, GetFighter());
            me->RemoveAurasDueToSpell(SPELL_REVENGE_OF_THE_DEPARTED);
            DoCastSelf(SPELL_DARK_PROTECTION, true);
        });
    }
};

struct npc_dc_brawl_battletron : public BrawlerAI
{
    npc_dc_brawl_battletron(Creature* creature) : BrawlerAI(creature)
    {
        SetStationary();
    }

    void FightStarted() override
    {
        ScheduleSpell(SPELL_ZOT, SpellTarget::Brawler, 5s, 10s, 5s, 5s);
        MakeMines();
    }

    // Nothing gets past the mines
    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType type, SpellSchoolMask school) override
    {
        BrawlerAI::DamageTaken(attacker, damage, type, school);
        if (attacker != me && me->HasAura(SPELL_PROTECTED_BY_MINES))
            damage = 0;
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        if (summon->GetEntry() != NPC_BATTLE_MINE || !IsFighting())
            return;

        ++_minesGone;
        if (_minesGone < MineCount)
            return;

        me->RemoveAurasDueToSpell(SPELL_PROTECTED_BY_MINES);
        background.Schedule(VulnerableFor, [this](TaskContext const& /*context*/) { MakeMines(); });
    }

private:
    void MakeMines()
    {
        _minesGone = 0;
        me->CastStop();
        DoCastSelf(SPELL_PROTECTED_BY_MINES, true);
        DoCastSelf(SPELL_CONJURE_MINES);
        background.Schedule(1250ms, [this](TaskContext context)
        {
            // One that cannot come counts as gone, or he could never be hurt
            if (!Summon(NPC_BATTLE_MINE, GetPointAround(*me, me->GetOrientation(), MineCircle)))
                ++_minesGone;

            if (context.GetRepeatCounter() + 1 < MineCount)
                context.Repeat(1250ms);
        });
    }

    uint8 _minesGone = 0;
};

struct npc_dc_brawl_battle_mine : public BrawlerAI
{
    npc_dc_brawl_battle_mine(Creature* creature) : BrawlerAI(creature, true)
    {
        SetWithoutMelee();
    }

    void AttackStart(Unit* /*target*/) override { }

    void FightStarted() override
    {
        DoCastSelf(SPELL_UNSTABLE_MINE, true);
        if (Creature const* battletron = GetSummonerOf(me))
            me->GetMotionMaster()->MoveCirclePath(battletron->GetPositionX(), battletron->GetPositionY(),
                battletron->GetPositionZ() + 1.0f, MineCircle, true, 12, FORCED_MOVEMENT_FLY, 2.8f);
    }

    void JustDied(Unit* killer) override
    {
        if (Player* fighter = GetFighter())
            DoCast(fighter, SPELL_MINE_EXPLODES, true);

        BrawlerAI::JustDied(killer);
    }
};

struct npc_dc_brawl_meatball : public BrawlerAI
{
    npc_dc_brawl_meatball(Creature* creature) : BrawlerAI(creature) { }

    void FightStarted() override
    {
        background.Schedule(2s, [this](TaskContext context)
        {
            Summon(NPC_STRANGE_FEELING, GetRandomPoint(), 15s);
            context.Repeat(3s);
        });
        background.Schedule(6s, [this](TaskContext context)
        {
            uint8 const group = uint8(SAY_MEATBALL_FIRST + context.GetRepeatCounter());
            SayIfText(me, group);
            if (group < SAY_MEATBALL_LAST)
                context.Repeat(12s);
        });
        background.Schedule(60s, [this](TaskContext const& /*context*/)
        {
            SayIfText(me, SAY_MEATBALL_MAD);
            DoCastSelf(SPELL_MEATBALL_MAD, true);
        });
    }
};

struct npc_dc_brawl_strange_feeling : public HazardAI
{
    npc_dc_brawl_strange_feeling(Creature* creature) : HazardAI(creature, 2.0f) { }

    void Touched(Player* fighter) override
    {
        fighter->CastSpell(fighter, SPELL_STRANGE_FEELING, true);
        me->DespawnOrUnsummon();
        Rest(1min);
    }
};
}

void AddSC_dc_brawlers_guild_ranks_7()
{
    using namespace DCPandaria::BrawlersGuild;

    RegisterCreatureAI(npc_dc_brawl_gg_engineering);
    RegisterCreatureAI(npc_dc_brawl_shield_generator);
    RegisterCreatureAI(npc_dc_brawl_dark_summoner);
    RegisterCreatureAI(npc_dc_brawl_battletron);
    RegisterCreatureAI(npc_dc_brawl_battle_mine);
    RegisterCreatureAI(npc_dc_brawl_meatball);
    RegisterCreatureAI(npc_dc_brawl_strange_feeling);
}
