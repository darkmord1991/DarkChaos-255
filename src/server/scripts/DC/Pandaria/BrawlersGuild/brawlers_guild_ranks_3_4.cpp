/*
 * The Brawler's Guild in Brawl'gar Arena (map 1043): the opponents of ranks 3 and 4.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8 (GPL-2.0-or-later, see brawlers_guild.h).
 *
 *   npc_dc_brawl_blat              creature 67594
 *   npc_dc_brawl_sanoriak          creature 67268
 *   npc_dc_brawl_flame_wall        creature 871200
 *   npc_dc_brawl_ixx               creature 68253
 *   npc_dc_brawl_mazhareen         creature 68251
 *   npc_dc_brawl_crush             creature 67540
 *   npc_dc_brawl_leona             creature 68377
 *   npc_dc_brawl_earthliving_seed  creature 68382
 *   npc_dc_brawl_dominika          creature 67485
 *   npc_dc_brawl_illusion          creature 67489
 *   npc_dc_brawl_deeken            creature 67451
 *   npc_dc_brawl_shock_field       creature 67459
 *
 * The fights:
 *   Blat        splits again and again. Only the first one counts.
 *   Sanoriak    a mage who does not move: fireballs, a pyroblast, and a wall of fire that closes around the brawler and
 *               has one gap. When a spell is interrupted he comes to blows for four seconds.
 *   Ixx         begins with a fifth of his health. Devastating Thrust takes most of the brawler's: do not stand before
 *               him.
 *   Mazhareen   the less health she has, the harder and faster she strikes.
 *   Crush       jumps back and charges to the other side of the ring. If he hits nobody, the wall stuns him.
 *   Leona       a druid who does not move: Wrath, a beam that silences, and seeds that grow up if they live for eight
 *               seconds.
 *   Dominika    leaves an illusion of herself when she is hurt.
 *   Deeken      walls of electricity cross the ring.
 *
 * DC deltas vs LoA:
 *   * Area triggers do not exist here: the wall of fire is a ring of small fires, a shock field is a creature that
 *     walks, and Crush's charge looks for the brawler himself.
 *   * Deeken's fields come in from the edge, two at a time, instead of standing there from the start.
 */

#include "brawlers_guild.h"
#include "../pandaria_script_helpers.h"
#include "MotionMaster.h"
#include "Player.h"
#include "Random.h"
#include "ScriptMgr.h"
#include "SpellInfo.h"
#include <cmath>

namespace DCPandaria::BrawlersGuild
{
namespace
{
enum Spells
{
    // Blat
    SPELL_SPLIT                     = 133302,

    // Sanoriak
    SPELL_FIREBALL                  = 136333,
    SPELL_PYROBLAST                 = 136334,
    SPELL_FLAME_BUFFET              = 135237,
    SPELL_FIREWALL                  = 132666,
    SPELL_FIREWALL_BURN             = 132661,
    SPELL_FLAMES_AURA               = 133294,

    // Ixx
    SPELL_DEVASTATING_THRUST        = 134777,

    // Mazhareen
    SPELL_RAGEFUL_SPIRIT            = 134534,

    // Crush
    SPELL_CHARGING                  = 133260,
    SPELL_COLLISION_BRAWLER         = 133254,
    SPELL_COLLISION_WALL            = 133255,

    // Leona Earthwind
    SPELL_WRATH                     = 134741,
    SPELL_SOLAR_BEAM                = 129888,
    SPELL_EARTHLIVING_SEED          = 134743,

    // Dominika the Illusionist
    SPELL_ARCANE_BARRAGE            = 133123,

    // Deeken
    SPELL_SHOCK_FIELD_AURA          = 133065,
    SPELL_SHOCK_FIELD               = 133156,
    SPELL_MECHANO_KICK              = 133169
};

enum Creatures
{
    NPC_SPLIT_BLAT                  = 67595,
    NPC_FLAME_WALL                  = 871200,
    NPC_EARTHLIVING_SEED            = 68382,
    NPC_EARTHLIVING_SPROUT          = 68383,
    NPC_ILLUSION                    = 67489,
    NPC_SHOCK_FIELD                 = 67459
};

enum Points
{
    POINT_CROSSED                   = 1,
    POINT_JUMPED_BACK,
    POINT_CHARGE
};

enum Texts
{
    SAY_SANORIAK_NO_ESCAPE          = 2
};

constexpr uint32 MaxSplitBlats      = 10;
constexpr uint32 MaxSprouts         = 12;
constexpr uint32 MaxIllusions       = 8;

// Of the brawler's health
constexpr int32 DevastatingThrustPct = 60;

// What an illusion's Arcane Barrage does; her own does three to four times as much
constexpr int32 IllusionBarrage     = 900;
}

struct npc_dc_brawl_blat : public BrawlerAI
{
    npc_dc_brawl_blat(Creature* creature) : BrawlerAI(creature) { }

    void FightStarted() override
    {
        ScheduleSpell(SPELL_SPLIT, SpellTarget::Self, 4s, 5s, 4s, 5s);
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        if (spell->Id == SPELL_SPLIT && CountAlive(NPC_SPLIT_BLAT) < MaxSplitBlats)
            Summon(NPC_SPLIT_BLAT, GetRandomPointNear(*me, 2.0f, 4.0f));
    }
};

struct npc_dc_brawl_sanoriak : public BrawlerAI
{
    npc_dc_brawl_sanoriak(Creature* creature) : BrawlerAI(creature)
    {
        SetStationary();
    }

    void FightStarted() override
    {
        ScheduleSpell(SPELL_FIREBALL, SpellTarget::Brawler, 1s, 1s, 3500ms, 3500ms);
        ScheduleSpell(SPELL_FIREWALL, SpellTarget::Self, 5s, 5s, 16s, 16s);
        ScheduleSpell(SPELL_FLAME_BUFFET, SpellTarget::Brawler, 8s, 14s, 12s, 16s);
        ScheduleSpell(SPELL_PYROBLAST, SpellTarget::Brawler, 10s, 10s, 10s, 10s);
    }

    void OnSpellStart(SpellInfo const* spell) override
    {
        if (spell->Id == SPELL_FIREWALL)
            SayIfText(me, SAY_SANORIAK_NO_ESCAPE, GetFighter());
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        if (spell->Id == SPELL_FIREWALL)
            CloseTheWall();
    }

    // He has no answer for four seconds and uses his fists
    void OnSpellFailed(SpellInfo const* /*spell*/) override
    {
        Player* fighter = GetFighter();
        if (!IsFighting() || _isChasing || !fighter)
            return;

        _isChasing = true;
        scheduler.DelayAll(4s);
        me->SetCombatMovement(true);
        me->GetMotionMaster()->MoveChase(fighter);
        background.Schedule(4s, [this](TaskContext const& /*context*/)
        {
            _isChasing = false;
            me->SetCombatMovement(false);
            me->GetMotionMaster()->Clear();
            me->GetMotionMaster()->MoveIdle();
            me->StopMoving();
        });
    }

    void DoAction(int32 action) override
    {
        BrawlerAI::DoAction(action);
        if (action != ACTION_FLAME_WALL_TOUCHED || _hasBurned)
            return;

        // One burn for all the fires that touch the brawler at the same time
        if (Player* fighter = GetFighter())
        {
            _hasBurned = true;
            DoCast(fighter, SPELL_FIREWALL_BURN, true);
            background.Schedule(500ms, [this](TaskContext const& /*context*/) { _hasBurned = false; });
        }
    }

private:
    // Fires on three quarters of a circle around the brawler, and they come closer
    void CloseTheWall()
    {
        Player const* fighter = GetFighter();
        if (!fighter)
            return;

        constexpr uint8 fires = 18;
        constexpr float radius = 10.0f;
        constexpr float speed = 2.5f;
        constexpr float gap = float(M_PI) / 2.0f;

        Position const center = ClampToFloor(fighter->GetPositionX(), fighter->GetPositionY());
        float const start = frand(0.0f, 2.0f * float(M_PI));
        for (uint8 i = 0; i < fires; ++i)
        {
            float const angle = start + float(i) * (2.0f * float(M_PI) - gap) / float(fires - 1);
            Position const point = { center.GetPositionX() + radius * std::cos(angle),
                center.GetPositionY() + radius * std::sin(angle), center.GetPositionZ() };
            if (!IsOnFloor(point))
                continue;

            if (Creature* fire = Summon(NPC_FLAME_WALL, point, 6s))
                fire->GetMotionMaster()->MovePoint(POINT_CROSSED, center, FORCED_MOVEMENT_NONE, speed, false);
        }
    }

    bool _isChasing = false;
    bool _hasBurned = false;
};

struct npc_dc_brawl_flame_wall : public HazardAI
{
    npc_dc_brawl_flame_wall(Creature* creature) : HazardAI(creature, 1.5f) { }

    void Reset() override
    {
        DoCastSelf(SPELL_FLAMES_AURA, true);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == POINT_CROSSED)
            me->DespawnOrUnsummon(500ms);
    }

    void Touched(Player* /*fighter*/) override
    {
        if (Creature* sanoriak = GetSummonerOf(me))
            sanoriak->AI()->DoAction(ACTION_FLAME_WALL_TOUCHED);
    }
};

struct npc_dc_brawl_ixx : public BrawlerAI
{
    npc_dc_brawl_ixx(Creature* creature) : BrawlerAI(creature) { }

    void FightStarted() override
    {
        me->SetHealth(me->CountPctFromMaxHealth(20));
        scheduler.Schedule(5s, [this](TaskContext context)
        {
            if (Player const* fighter = GetFighter())
            {
                HoldStill(2500ms);
                me->CastCustomSpell(SPELL_DEVASTATING_THRUST, SPELLVALUE_BASE_POINT0,
                    int32(fighter->CountPctFromMaxHealth(DevastatingThrustPct)), me, TRIGGERED_NONE);
            }

            context.Repeat(7s, 12s);
        });
    }
};

struct npc_dc_brawl_mazhareen : public BrawlerAI
{
    npc_dc_brawl_mazhareen(Creature* creature) : BrawlerAI(creature) { }

    void FightStarted() override
    {
        background.Schedule(500ms, [this](TaskContext context)
        {
            // One and a half per cent more for every per cent of health that is gone, in steps
            int32 const rage = int32((100.0f - me->GetHealthPct()) * 1.5f);
            if (rage >= _rage + 5)
            {
                _rage = rage;
                CustomSpellValues values;
                values.AddSpellMod(SPELLVALUE_BASE_POINT0, rage);
                values.AddSpellMod(SPELLVALUE_BASE_POINT1, rage);
                me->CastCustomSpell(SPELL_RAGEFUL_SPIRIT, values, me, TRIGGERED_FULL_MASK);
            }

            context.Repeat(1s);
        });
    }

private:
    int32 _rage = 0;
};

struct npc_dc_brawl_crush : public BrawlerAI
{
    npc_dc_brawl_crush(Creature* creature) : BrawlerAI(creature) { }

    void FightStarted() override
    {
        scheduler.Schedule(6s, [this](TaskContext context)
        {
            JumpBack();
            context.Repeat(15s, 18s);
        });
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == EFFECT_MOTION_TYPE && id == POINT_JUMPED_BACK && _step == Step::JumpingBack)
            Aim();
        else if (type == POINT_MOTION_TYPE && id == POINT_CHARGE && _step == Step::Charging)
            EndCharge(true);
    }

private:
    enum class Step : uint8
    {
        None,
        JumpingBack,
        Aiming,
        Charging
    };

    void JumpBack()
    {
        _step = Step::JumpingBack;
        HoldStillUntilReleased();
        me->GetMotionMaster()->MoveJump(BossPosition, 20.0f, 15.0f, POINT_JUMPED_BACK);

        // Whatever happens on the way, he is not left standing there
        background.Schedule(10s, [this](TaskContext const& /*context*/)
        {
            if (_step != Step::None)
                EndCharge(false);
        });
    }

    void Aim()
    {
        _step = Step::Aiming;
        if (Player* fighter = GetFighter())
            me->SetFacingToObject(fighter);

        DoCastSelf(SPELL_CHARGING, true);
        background.Schedule(1500ms, [this](TaskContext const& /*context*/) { Charge(); });
    }

    void Charge()
    {
        Player* fighter = GetFighter();
        if (_step != Step::Aiming || !fighter)
            return;

        _step = Step::Charging;
        Position const wall = GetWallPoint(*me, me->GetAngle(fighter));
        me->GetMotionMaster()->MoveCharge(wall.GetPositionX(), wall.GetPositionY(), wall.GetPositionZ(), 35.0f,
            POINT_CHARGE);
        background.Schedule(100ms, [this](TaskContext context)
        {
            Player* fighter = GetFighter();
            if (_step != Step::Charging || !fighter)
                return;

            if (me->GetExactDist2d(fighter) > 3.5f)
            {
                context.Repeat(100ms);
                return;
            }

            DoCast(fighter, SPELL_COLLISION_BRAWLER, true);
            EndCharge(false);
        });
    }

    void EndCharge(bool hasHitTheWall)
    {
        _step = Step::None;
        me->RemoveAurasDueToSpell(SPELL_CHARGING);
        me->GetMotionMaster()->Clear();
        me->StopMoving();
        Release();
        if (hasHitTheWall)
            DoCastSelf(SPELL_COLLISION_WALL, true);
    }

    Step _step = Step::None;
};

struct npc_dc_brawl_leona : public BrawlerAI
{
    npc_dc_brawl_leona(Creature* creature) : BrawlerAI(creature)
    {
        SetStationary();
    }

    void FightStarted() override
    {
        ScheduleSpell(SPELL_WRATH, SpellTarget::Brawler, 1s, 1s, 2500ms, 2500ms);
        ScheduleSpell(SPELL_SOLAR_BEAM, SpellTarget::Brawler, 6500ms, 6500ms, 12500ms, 12500ms);
        ScheduleSpell(SPELL_EARTHLIVING_SEED, SpellTarget::Self, 10500ms, 10500ms, 16s, 16s);
    }

    // A seed for every second she is left alone, three at most
    void OnSpellCast(SpellInfo const* spell) override
    {
        if (spell->Id != SPELL_EARTHLIVING_SEED)
            return;

        background.Schedule(900ms, [this](TaskContext context)
        {
            if (!IsChanneling(SPELL_EARTHLIVING_SEED))
                return;

            Summon(NPC_EARTHLIVING_SEED, GetRandomPointNear(*me, 4.0f, 12.0f));
            if (context.GetRepeatCounter() < 2)
                context.Repeat(900ms);
        });
    }
};

struct npc_dc_brawl_earthliving_seed : public BrawlerAI
{
    npc_dc_brawl_earthliving_seed(Creature* creature) : BrawlerAI(creature, true)
    {
        SetStationary();
        SetWithoutMelee();
    }

    void FightStarted() override
    {
        background.Schedule(8s, [this](TaskContext const& /*context*/)
        {
            if (CountAlive(NPC_EARTHLIVING_SPROUT) < MaxSprouts)
                Summon(NPC_EARTHLIVING_SPROUT, *me);

            me->DespawnOrUnsummon();
        });
    }
};

struct npc_dc_brawl_dominika : public BrawlerAI
{
    npc_dc_brawl_dominika(Creature* creature) : BrawlerAI(creature) { }

    void FightStarted() override
    {
        ScheduleSpell(SPELL_ARCANE_BARRAGE, SpellTarget::Brawler, 3s, 4s, 3s, 4s);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType type, SpellSchoolMask school) override
    {
        BrawlerAI::DamageTaken(attacker, damage, type, school);
        if (!damage || _hasLeftIllusion)
            return;

        _hasLeftIllusion = true;
        background.Schedule(1ms, [this](TaskContext const& /*context*/)
        {
            if (CountAlive(NPC_ILLUSION) < MaxIllusions)
                Summon(NPC_ILLUSION, GetRandomPoint(), 30s);
        });
        background.Schedule(4s, [this](TaskContext const& /*context*/) { _hasLeftIllusion = false; });
    }

private:
    bool _hasLeftIllusion = false;
};

struct npc_dc_brawl_illusion : public BrawlerAI
{
    npc_dc_brawl_illusion(Creature* creature) : BrawlerAI(creature, true)
    {
        SetStationary();
        SetWithoutMelee();
    }

    void FightStarted() override
    {
        ScheduleSpell(SPELL_ARCANE_BARRAGE, SpellTarget::Brawler, 1s, 2s, 3s, 4s, IllusionBarrage);
    }
};

struct npc_dc_brawl_deeken : public BrawlerAI
{
    npc_dc_brawl_deeken(Creature* creature) : BrawlerAI(creature) { }

    void FightStarted() override
    {
        ScheduleSpell(SPELL_MECHANO_KICK, SpellTarget::Brawler, 10s, 15s, 10s, 15s);
        background.Schedule(1500ms, [this](TaskContext context)
        {
            // From one edge to the other: along the brawler's way, and somewhere else
            if (Player const* fighter = GetFighter())
                SendField(*fighter);

            SendField(GetRandomPoint());
            context.Repeat(2500ms);
        });
    }

private:
    void SendField(Position const& lane)
    {
        constexpr float speed = 8.0f;
        float const angle = float(urand(0, 3)) * float(M_PI) / 2.0f;
        Position const middle = ClampToFloor(lane.GetPositionX(), lane.GetPositionY());
        Position const from = GetWallPoint(middle, angle);
        Position const to = GetWallPoint(middle, angle + float(M_PI));
        if (Creature* field = Summon(NPC_SHOCK_FIELD, from, 10s))
            field->GetMotionMaster()->MovePoint(POINT_CROSSED, to, FORCED_MOVEMENT_NONE, speed, false);
    }
};

struct npc_dc_brawl_shock_field : public HazardAI
{
    npc_dc_brawl_shock_field(Creature* creature) : HazardAI(creature, 1.8f) { }

    void Reset() override
    {
        DoCastSelf(SPELL_SHOCK_FIELD_AURA, true);
        Rest(500ms);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == POINT_CROSSED)
            me->DespawnOrUnsummon(500ms);
    }

    void Touched(Player* fighter) override
    {
        DoCast(fighter, SPELL_SHOCK_FIELD, true);
        Rest(2s);
    }
};
}

void AddSC_dc_brawlers_guild_ranks_3_4()
{
    using namespace DCPandaria::BrawlersGuild;

    RegisterCreatureAI(npc_dc_brawl_blat);
    RegisterCreatureAI(npc_dc_brawl_sanoriak);
    RegisterCreatureAI(npc_dc_brawl_flame_wall);
    RegisterCreatureAI(npc_dc_brawl_ixx);
    RegisterCreatureAI(npc_dc_brawl_mazhareen);
    RegisterCreatureAI(npc_dc_brawl_crush);
    RegisterCreatureAI(npc_dc_brawl_leona);
    RegisterCreatureAI(npc_dc_brawl_earthliving_seed);
    RegisterCreatureAI(npc_dc_brawl_dominika);
    RegisterCreatureAI(npc_dc_brawl_illusion);
    RegisterCreatureAI(npc_dc_brawl_deeken);
    RegisterCreatureAI(npc_dc_brawl_shock_field);
}
