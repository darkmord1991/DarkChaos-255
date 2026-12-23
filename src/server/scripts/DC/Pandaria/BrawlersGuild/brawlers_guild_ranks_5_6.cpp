/*
 * The Brawler's Guild in Brawl'gar Arena (map 1043): the opponents of ranks 5 and 6.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8 (GPL-2.0-or-later, see brawlers_guild.h).
 *
 *   npc_dc_brawl_millie_watt       creature 67591
 *   npc_dc_brawl_fjoll             creature 67596
 *   npc_dc_brawl_proboskus         creature 68252
 *   npc_dc_brawl_leper_gnome       creatures 67511, 67513, 67514, 67515, 67516
 *   npc_dc_brawl_yikkan_izu        creature 68256
 *   npc_dc_brawl_akama             creature 67588
 *   npc_dc_brawl_smash_hoofstomp   creature 68305
 *   npc_dc_brawl_good_luck_goblin  creature 68306
 *   npc_dc_brawl_unguloxx          creature 68250
 *
 * The fights:
 *   Millie Watt      does not move: a ray, electric dynamite on the ground, and a machine that makes the brawler a
 *                    chicken. Whoever stands in the dynamite's field is not changed.
 *   Fjoll            burning ground wherever the brawler stands, a dark zone that weakens, a volley of shadow.
 *   Proboskus        Torrent takes health away as long as it is not interrupted, Rain Dance falls on the brawler. In
 *                    the last half minute he is berserk.
 *   Leper gnomes     five of them, slow; their spew adds up.
 *   Yikkan Izu       four ravens every ten seconds. If five of them die shortly one after the other, he is furious.
 *   Akama            Shadow Strikes, Chain Lightning, wolves, a thunderstorm.
 *   Smash Hoofstomp  hides behind a shield for ten seconds: hit him in the back. Two goblins bring him luck; without
 *                    them he takes half as much damage again for each.
 *   Unguloxx         strikes very hard.
 *
 * DC deltas vs LoA:
 *   * Rain Dance and the burning ground are aimed by the script: the drops fall around the brawler.
 *   * The goblins walk beside Hoofstomp instead of standing on his shoulders: his model has no seats here.
 */

#include "brawlers_guild.h"
#include "../pandaria_script_helpers.h"
#include "MotionMaster.h"
#include "Player.h"
#include "Random.h"
#include "ScriptMgr.h"
#include "SpellInfo.h"

namespace DCPandaria::BrawlersGuild
{
namespace
{
enum Spells
{
    // Millie Watt
    SPELL_BUSTER_RAY                = 133357,
    SPELL_DISCOMBOBUMORPHANATOR     = 133362,
    SPELL_ELECTRIC_DYNAMITE         = 133363,

    // Fjoll
    SPELL_BREATH_OF_FALLEN_GLORY    = 133334,
    SPELL_SHADOWY_BLAST             = 133332,
    SPELL_DARK_BARRAGE              = 133344,
    SPELL_DARKZONE                  = 133346,

    // Proboskus
    SPELL_TORRENT                   = 946203,
    SPELL_RAIN_DANCE                = 946202,
    SPELL_RAIN_DANCE_DROP           = 946201,
    SPELL_BERSERK                   = 47008,

    // Leper gnomes
    SPELL_LEPEROUS_SPEW             = 133157,
    SPELL_DETERMINED_SHUFFLE        = 133171,

    // Yikkan Izu
    SPELL_FALLEN_KIN                = 134789,
    SPELL_FEATHERED_FURY            = 134790,
    SPELL_DISORIENTING_SHRIEK       = 134795,

    // Akama
    SPELL_SHADOW_STRIKES            = 126209,
    SPELL_CHAIN_LIGHTNING           = 139963,
    SPELL_FERAL_SPIRIT              = 136194,
    SPELL_THUNDERSTORM              = 79797,

    // Smash Hoofstomp
    SPELL_HOOF_STOMP                = 134623,
    SPELL_TOUGH_LUCK                = 134624,
    SPELL_SHIELD_WALLER             = 134650
};

enum Creatures
{
    NPC_IZUS_RAVEN                  = 68268,
    NPC_SPIRIT_WOLF                 = 69079,
    NPC_GOOD_LUCK_GOBLIN            = 68306
};

enum Texts
{
    SAY_MILLIE_NOT_CHANGED          = 2,
    SAY_MILLIE_CHANGED              = 3,
    SAY_AKAMA_WOLVES                = 2,
    SAY_HOOFSTOMP_FIRST_GOBLIN      = 2,
    SAY_HOOFSTOMP_SECOND_GOBLIN     = 3
};

// Per cent of the brawler's health that Torrent takes every second for six seconds. MoP's ten kill whoever has no
// interrupt.
constexpr int32 TorrentPct          = 3;

constexpr uint8 RavensPerFlight     = 4;
constexpr uint8 RavensForFury       = 5;
constexpr uint32 MaxRavens          = 16;
constexpr uint32 MaxWolves          = 6;
}

struct npc_dc_brawl_millie_watt : public BrawlerAI
{
    npc_dc_brawl_millie_watt(Creature* creature) : BrawlerAI(creature)
    {
        SetStationary();
    }

    void FightStarted() override
    {
        ScheduleSpell(SPELL_BUSTER_RAY, SpellTarget::Brawler, 1s, 1s, 6s, 6s);
        ScheduleSpell(SPELL_ELECTRIC_DYNAMITE, SpellTarget::Brawler, 7500ms, 7500ms, 7500ms, 7500ms);
        ScheduleSpell(SPELL_DISCOMBOBUMORPHANATOR, SpellTarget::Brawler, 20s, 21s, 20s, 21s);
    }

    // The field of the dynamite keeps the brawler from being changed
    void SpellHitTarget(Unit* target, SpellInfo const* spell) override
    {
        if (spell->Id != SPELL_DISCOMBOBUMORPHANATOR || target != GetFighter())
            return;

        background.Schedule(1ms, [this](TaskContext const& /*context*/)
        {
            Player* fighter = GetFighter();
            if (!fighter)
                return;

            bool const isProtected = fighter->HasAura(SPELL_ELECTRIC_DYNAMITE);
            if (isProtected)
                fighter->RemoveAurasDueToSpell(SPELL_DISCOMBOBUMORPHANATOR);

            SayIfText(me, isProtected ? SAY_MILLIE_NOT_CHANGED : SAY_MILLIE_CHANGED, fighter);
        });
    }
};

struct npc_dc_brawl_fjoll : public BrawlerAI
{
    npc_dc_brawl_fjoll(Creature* creature) : BrawlerAI(creature) { }

    void FightStarted() override
    {
        ScheduleSpell(SPELL_DARK_BARRAGE, SpellTarget::Brawler, 8s, 11s, 8s, 11s);
        ScheduleSpell(SPELL_DARKZONE, SpellTarget::Brawler, 15s, 15s, 15s, 15s);
        ScheduleSpell(SPELL_SHADOWY_BLAST, SpellTarget::Brawler, 19s, 19s, 19s, 19s);
        background.Schedule(3s, [this](TaskContext context)
        {
            if (Player const* fighter = GetFighter())
            {
                Position const place = GetRandomPointNear(*fighter, 0.0f, 3.0f);
                me->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(),
                    SPELL_BREATH_OF_FALLEN_GLORY, true);
            }

            context.Repeat(1500ms);
        });
    }
};

struct npc_dc_brawl_proboskus : public BrawlerAI
{
    npc_dc_brawl_proboskus(Creature* creature) : BrawlerAI(creature) { }

    void FightStarted() override
    {
        ScheduleSpell(SPELL_TORRENT, SpellTarget::Brawler, 5s, 6s, 12s, 18s, TorrentPct);
        ScheduleSpell(SPELL_RAIN_DANCE, SpellTarget::Self, 10s, 10s, 20s, 20s);
        background.Schedule(90s, [this](TaskContext const& /*context*/) { DoCastSelf(SPELL_BERSERK, true); });
    }

    // Three drops every two seconds while he dances
    void OnSpellCast(SpellInfo const* spell) override
    {
        if (spell->Id != SPELL_RAIN_DANCE)
            return;

        background.Schedule(500ms, [this](TaskContext context)
        {
            Player const* fighter = GetFighter();
            if (!fighter || !IsChanneling(SPELL_RAIN_DANCE))
                return;

            for (float const distance : { 0.0f, 4.0f, 8.0f })
            {
                Position const place = GetRandomPointNear(*fighter, distance, distance + 1.0f);
                me->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(),
                    SPELL_RAIN_DANCE_DROP, true);
            }

            context.Repeat(2s);
        });
    }
};

struct npc_dc_brawl_leper_gnome : public BrawlerAI
{
    npc_dc_brawl_leper_gnome(Creature* creature) : BrawlerAI(creature) { }

    void FightStarted() override
    {
        ScheduleSpell(SPELL_LEPEROUS_SPEW, SpellTarget::Brawler, 2s, 6s, 3s, 3500ms);
        ScheduleSpell(SPELL_DETERMINED_SHUFFLE, SpellTarget::Self, 10s, 10s, 10s, 10s);
    }
};

struct npc_dc_brawl_yikkan_izu : public BrawlerAI
{
    npc_dc_brawl_yikkan_izu(Creature* creature) : BrawlerAI(creature) { }

    void FightStarted() override
    {
        ScheduleSpell(SPELL_DISORIENTING_SHRIEK, SpellTarget::Brawler, 7500ms, 7500ms, 16s, 21500ms);
        background.Schedule(1ms, [this](TaskContext context)
        {
            CallRavens();
            context.Repeat(10s, 12500ms);
        });
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        if (summon->GetEntry() != NPC_IZUS_RAVEN || !IsFighting())
            return;

        DoCastSelf(SPELL_FALLEN_KIN, true);
        if (me->GetAuraCount(SPELL_FALLEN_KIN) >= RavensForFury && !me->HasAura(SPELL_FEATHERED_FURY))
            DoCastSelf(SPELL_FEATHERED_FURY, true);
    }

private:
    void CallRavens()
    {
        uint32 const alive = CountAlive(NPC_IZUS_RAVEN);
        for (uint32 i = alive; i < alive + RavensPerFlight && i < MaxRavens; ++i)
            Summon(NPC_IZUS_RAVEN, GetRandomPointNear(*me, 2.0f, 5.0f));
    }
};

struct npc_dc_brawl_akama : public BrawlerAI
{
    npc_dc_brawl_akama(Creature* creature) : BrawlerAI(creature) { }

    void FightStarted() override
    {
        ScheduleSpell(SPELL_SHADOW_STRIKES, SpellTarget::Self, 2500ms, 2500ms, 28s, 35s);
        ScheduleSpell(SPELL_CHAIN_LIGHTNING, SpellTarget::Brawler, 5s, 5s, 7s, 9s);
        ScheduleSpell(SPELL_FERAL_SPIRIT, SpellTarget::Self, 8s, 8s, 19s, 21s);
        ScheduleSpell(SPELL_THUNDERSTORM, SpellTarget::Self, 14s, 39s, 14s, 39s);
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        if (spell->Id != SPELL_FERAL_SPIRIT)
            return;

        SayIfText(me, SAY_AKAMA_WOLVES);
        for (uint8 i = 0; i < 2 && CountAlive(NPC_SPIRIT_WOLF) < MaxWolves; ++i)
            Summon(NPC_SPIRIT_WOLF, GetRandomPointNear(*me, 2.0f, 4.0f));
    }
};

struct npc_dc_brawl_smash_hoofstomp : public BrawlerAI
{
    npc_dc_brawl_smash_hoofstomp(Creature* creature) : BrawlerAI(creature) { }

    void FightStarted() override
    {
        ScheduleSpell(SPELL_HOOF_STOMP, SpellTarget::Self, 6s, 6s, 23s, 23s);
        scheduler.Schedule(9s, [this](TaskContext context)
        {
            HoldStill(10s);
            DoCastSelf(SPELL_SHIELD_WALLER);
            context.Repeat(26s);
        });
        background.Schedule(1ms, [this](TaskContext const& /*context*/)
        {
            Summon(NPC_GOOD_LUCK_GOBLIN, GetPointAround(*me, me->GetOrientation() + float(M_PI) / 2.0f, 4.0f));
            Summon(NPC_GOOD_LUCK_GOBLIN, GetPointAround(*me, me->GetOrientation() - float(M_PI) / 2.0f, 4.0f));
        });
    }

    // Nothing gets through the shield from the front
    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType type, SpellSchoolMask school) override
    {
        BrawlerAI::DamageTaken(attacker, damage, type, school);
        if (attacker && attacker != me && me->HasAura(SPELL_SHIELD_WALLER) && me->HasInArc(float(M_PI), attacker))
            damage = 0;
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        if (summon->GetEntry() != NPC_GOOD_LUCK_GOBLIN || !IsFighting())
            return;

        DoCastSelf(SPELL_TOUGH_LUCK, true);
        SayIfText(me, _hasLostGoblin ? SAY_HOOFSTOMP_SECOND_GOBLIN : SAY_HOOFSTOMP_FIRST_GOBLIN, GetFighter());
        _hasLostGoblin = true;
    }

private:
    bool _hasLostGoblin = false;
};

// Stays at Hoofstomp's side and hurts nobody
struct npc_dc_brawl_good_luck_goblin : public BrawlerAI
{
    npc_dc_brawl_good_luck_goblin(Creature* creature) : BrawlerAI(creature, true)
    {
        SetWithoutMelee();
    }

    void AttackStart(Unit* /*target*/) override { }

    void FightStarted() override
    {
        if (Creature* hoofstomp = GetSummonerOf(me))
            me->GetMotionMaster()->MoveFollow(hoofstomp, 3.0f, hoofstomp->GetRelativeAngle(me));
    }
};

struct npc_dc_brawl_unguloxx : public BrawlerAI
{
    npc_dc_brawl_unguloxx(Creature* creature) : BrawlerAI(creature) { }
};
}

void AddSC_dc_brawlers_guild_ranks_5_6()
{
    using namespace DCPandaria::BrawlersGuild;

    RegisterCreatureAI(npc_dc_brawl_millie_watt);
    RegisterCreatureAI(npc_dc_brawl_fjoll);
    RegisterCreatureAI(npc_dc_brawl_proboskus);
    RegisterCreatureAI(npc_dc_brawl_leper_gnome);
    RegisterCreatureAI(npc_dc_brawl_yikkan_izu);
    RegisterCreatureAI(npc_dc_brawl_akama);
    RegisterCreatureAI(npc_dc_brawl_smash_hoofstomp);
    RegisterCreatureAI(npc_dc_brawl_good_luck_goblin);
    RegisterCreatureAI(npc_dc_brawl_unguloxx);
}
