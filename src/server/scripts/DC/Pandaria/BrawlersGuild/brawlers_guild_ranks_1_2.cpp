/*
 * The Brawler's Guild in Brawl'gar Arena (map 1043): the opponents of ranks 1 and 2.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8 (GPL-2.0-or-later, see brawlers_guild.h).
 *
 *   npc_dc_brawl_bruce             creature 67262
 *   npc_dc_brawl_vian              creature 67579
 *   npc_dc_brawl_volatile_flames   creature 68379
 *   npc_dc_brawl_goredome          creature 68257
 *   npc_dc_brawl_vishas            creature 67572
 *   npc_dc_brawl_dippy             creature 68255
 *   npc_dc_brawl_kirrawk           creature 67269
 *   npc_dc_brawl_twister           creature 67270
 *   npc_dc_brawl_riddoh            creature 67524
 *   npc_dc_brawl_fran              creature 67525
 *   npc_dc_brawl_land_mine         creature 67539
 *   npc_dc_brawl_kulaka            creature 68254
 *
 * The fights:
 *   Bruce            Chomp Chomp Chomp: he stops, looks at the brawler and bites three times in front of him.
 *   Vian             Lava Burst, flames that roam through the ring, a line of fire towards the brawler.
 *   Goredome         runs to a place that is marked three seconds before.
 *   Vishas           Heated Pokers make his blows burn, Naughty Secrets make shadow hurt more.
 *   Dippy            pecks hard when he is close, and slips away whenever he is hit.
 *   Kirrawk          a shield of lightning (attacks are answered), Lightning Bolt, twisters.
 *   Fran and Riddoh  the goblin throws dynamite, nets and mines from the raptor's back. When he is down, the raptor
 *                    is furious.
 *   King Kulaka      strikes hard and is fast at times.
 *
 * DC deltas vs LoA:
 *   * Dippy jumps back by himself: the spell for it would take him through the fence.
 *   * A twister carries its victim up instead of around: this client has no such spline for players.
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
    // Bruce
    SPELL_CHOMP_CHOMP_CHOMP         = 135342,

    // Vian the Volatile
    SPELL_VOLATILE_ARMOR            = 133527,
    SPELL_VOLATILE_FLAMES_SUMMON    = 133430,
    SPELL_VOLATILE_FLAMES_AURA      = 133294,
    SPELL_VOLATILE_FLAMES           = 133303,
    SPELL_LAVA_BURST                = 133293,
    SPELL_FIRE_LINE                 = 133607,
    SPELL_FIRE_LINES                = 125404,

    // Goredome
    SPELL_CHARGE_MARK               = 136335,
    SPELL_LUMBERING_CHARGE          = 134526,

    // Dungeon Master Vishas
    SPELL_HEATED_POKERS             = 133286,
    SPELL_NAUGHTY_SECRETS           = 133288,

    // Dippy
    SPELL_PECK                      = 134537,

    // Kirrawk
    SPELL_STORM_CLOUD               = 135234,
    SPELL_LIGHTNING_BOLT            = 136321,
    SPELL_LIGHTNING_FLURRY          = 132673,
    SPELL_TWISTER_AURA              = 132669,
    SPELL_TWISTING_WINDS            = 132668,

    // Fran and Riddoh
    SPELL_THROW_DYNAMITE            = 133213,
    SPELL_THROW_NET                 = 133308,
    SPELL_MINE_EXPLOSION            = 133236,
    SPELL_FRENZIED_RIDDOH           = 133296,

    // King Kulaka
    SPELL_DASH                      = 44531
};

enum Creatures
{
    NPC_VOLATILE_FLAMES             = 68379,
    NPC_FIRE_LINE                   = 67773,
    NPC_CHARGE_TARGET               = 68264,
    NPC_TWISTER                     = 67270,
    NPC_LAND_MINE                   = 67539
};

enum Points
{
    POINT_ROAM                      = 1,
    POINT_CHARGE,
    POINT_SLIP
};

enum Texts
{
    SAY_VISHAS_NAUGHTY_SECRETS      = 3,
    SAY_KIRRAWK_FLY                 = 2
};
}

struct npc_dc_brawl_bruce : public BrawlerAI
{
    npc_dc_brawl_bruce(Creature* creature) : BrawlerAI(creature) { }

    void FightStarted() override
    {
        scheduler.Schedule(5s, 9500ms, [this](TaskContext context)
        {
            // Two seconds to get out of his way, then he bites three times
            HoldStill(3500ms);
            DoCastSelf(SPELL_CHOMP_CHOMP_CHOMP);
            context.Repeat(10s, 15s);
        });
    }
};

struct npc_dc_brawl_vian : public BrawlerAI
{
    npc_dc_brawl_vian(Creature* creature) : BrawlerAI(creature) { }

    void FightStarted() override
    {
        DoCastSelf(SPELL_VOLATILE_ARMOR, true);
        ScheduleSpell(SPELL_VOLATILE_FLAMES_SUMMON, SpellTarget::Self, 1s, 1s, 12s, 17s);
        ScheduleSpell(SPELL_LAVA_BURST, SpellTarget::Brawler, 4s, 4s, 8s, 16s);
        ScheduleSpell(SPELL_FIRE_LINE, SpellTarget::Self, 7s, 9s, 14s, 18s);
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        if (spell->Id == SPELL_VOLATILE_FLAMES_SUMMON)
            Summon(NPC_VOLATILE_FLAMES, GetRandomPoint());
        else if (spell->Id == SPELL_FIRE_LINE)
            if (Player* fighter = GetFighter())
            {
                _lineStart = me->GetPosition();
                _lineAngle = me->GetAngle(fighter);
                background.Schedule(0ms, [this](TaskContext context) { ExtendLine(context); });
            }
    }

private:
    // One fire every half second, seven yards further each time
    void ExtendLine(TaskContext context)
    {
        float const distance = 7.0f * float(context.GetRepeatCounter() + 1);
        Position const point = { _lineStart.GetPositionX() + distance * std::cos(_lineAngle),
            _lineStart.GetPositionY() + distance * std::sin(_lineAngle), ArenaCenter.GetPositionZ() };
        if (!IsOnFloor(point))
            return;

        if (Creature* fire = Summon(NPC_FIRE_LINE, point, 20s))
            fire->CastSpell(fire, SPELL_FIRE_LINES, true);

        context.Repeat(500ms);
    }

    Position _lineStart;
    float _lineAngle = 0.0f;
};

struct npc_dc_brawl_volatile_flames : public HazardAI
{
    npc_dc_brawl_volatile_flames(Creature* creature) : HazardAI(creature, 2.5f) { }

    void Reset() override
    {
        DoCastSelf(SPELL_VOLATILE_FLAMES_AURA, true);
        me->SetWalk(true);
        Roam(1s);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == POINT_ROAM)
            Roam(500ms);
    }

    void Touched(Player* fighter) override
    {
        DoCast(fighter, SPELL_VOLATILE_FLAMES, true);
        Rest(2s);
    }

private:
    void Roam(Milliseconds delay)
    {
        scheduler.Schedule(delay, [this](TaskContext const& /*context*/)
        {
            me->GetMotionMaster()->MovePoint(POINT_ROAM, GetRandomPoint());
        });
    }
};

struct npc_dc_brawl_goredome : public BrawlerAI
{
    npc_dc_brawl_goredome(Creature* creature) : BrawlerAI(creature) { }

    void FightStarted() override
    {
        scheduler.Schedule(6s, 7500ms, [this](TaskContext context)
        {
            MarkPlace();
            context.Repeat(6s, 7500ms);
        });
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE || id != POINT_CHARGE || !_isCharging)
            return;

        _isCharging = false;
        me->CastSpell(_target.GetPositionX(), _target.GetPositionY(), _target.GetPositionZ(), SPELL_LUMBERING_CHARGE,
            true);
        HoldStill(500ms);
    }

private:
    void MarkPlace()
    {
        Player* fighter = GetFighter();
        if (!fighter)
            return;

        _target = ClampToFloor(fighter->GetPositionX(), fighter->GetPositionY());
        if (Creature* mark = Summon(NPC_CHARGE_TARGET, _target, 4s))
            mark->CastSpell(mark, SPELL_CHARGE_MARK, true);

        // The mark burns for a little more than two seconds
        background.Schedule(2500ms, [this](TaskContext const& /*context*/)
        {
            _isCharging = true;
            HoldStill(3s);
            me->GetMotionMaster()->MoveCharge(_target.GetPositionX(), _target.GetPositionY(), _target.GetPositionZ(),
                30.0f, POINT_CHARGE);
        });
    }

    Position _target;
    bool _isCharging = false;
};

struct npc_dc_brawl_vishas : public BrawlerAI
{
    npc_dc_brawl_vishas(Creature* creature) : BrawlerAI(creature) { }

    void FightStarted() override
    {
        ScheduleSpell(SPELL_HEATED_POKERS, SpellTarget::Self, 9s, 9s, 25s, 25s);
        ScheduleSpell(SPELL_NAUGHTY_SECRETS, SpellTarget::Brawler, 23s, 23s, 20s, 24s);
    }

    void OnSpellStart(SpellInfo const* spell) override
    {
        if (spell->Id == SPELL_NAUGHTY_SECRETS)
            SayIfText(me, SAY_VISHAS_NAUGHTY_SECRETS, GetFighter());
    }
};

struct npc_dc_brawl_dippy : public BrawlerAI
{
    npc_dc_brawl_dippy(Creature* creature) : BrawlerAI(creature)
    {
        SetWithoutMelee();
    }

    void FightStarted() override
    {
        scheduler.Schedule(1s, [this](TaskContext context)
        {
            if (Player* fighter = GetFighter())
                if (me->IsWithinMeleeRange(fighter))
                    DoCast(fighter, SPELL_PECK);

            context.Repeat(500ms);
        });
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType type, SpellSchoolMask school) override
    {
        BrawlerAI::DamageTaken(attacker, damage, type, school);
        if (!damage || _isSlipping || (type != DIRECT_DAMAGE && type != SPELL_DIRECT_DAMAGE))
            return;

        _isSlipping = true;
        background.Schedule(1ms, [this](TaskContext const& /*context*/) { Slip(); });
        background.Schedule(1500ms, [this](TaskContext const& /*context*/) { _isSlipping = false; });
    }

private:
    void Slip()
    {
        Player* fighter = GetFighter();
        if (!fighter || me->HasUnitState(UNIT_STATE_ROOT | UNIT_STATE_STUNNED))
            return;

        me->CastStop();
        me->GetMotionMaster()->MoveJump(GetPointAround(me->GetPosition(), fighter->GetAngle(me), 12.0f), 18.0f, 5.0f,
            POINT_SLIP);
    }

    bool _isSlipping = false;
};

struct npc_dc_brawl_kirrawk : public BrawlerAI
{
    npc_dc_brawl_kirrawk(Creature* creature) : BrawlerAI(creature) { }

    void FightStarted() override
    {
        ScheduleSpell(SPELL_STORM_CLOUD, SpellTarget::Self, 1500ms, 1500ms, 15s, 15s);
        ScheduleSpell(SPELL_LIGHTNING_BOLT, SpellTarget::Brawler, 4500ms, 4500ms, 4s, 7s);
        for (Seconds delay : { 10s, 45s })
            background.Schedule(delay, [this](TaskContext const& /*context*/)
            {
                Summon(NPC_TWISTER, GetRandomPoint());
            });
    }

    void DoAction(int32 action) override
    {
        BrawlerAI::DoAction(action);
        if (action != ACTION_TWISTER_CAUGHT)
            return;

        if (Player* fighter = GetFighter())
        {
            SayIfText(me, SAY_KIRRAWK_FLY, fighter);
            me->CastStop();
            DoCast(fighter, SPELL_LIGHTNING_FLURRY);
        }
    }
};

struct npc_dc_brawl_twister : public HazardAI
{
    npc_dc_brawl_twister(Creature* creature) : HazardAI(creature, 3.0f) { }

    void Reset() override
    {
        DoCastSelf(SPELL_TWISTER_AURA, true);
        Rest(1500ms);
        Roam(1s);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == POINT_ROAM)
            Roam(100ms);
    }

    void Touched(Player* fighter) override
    {
        DoCast(fighter, SPELL_TWISTING_WINDS, true);
        Rest(10s);
        if (Creature* kirrawk = GetSummonerOf(me))
            kirrawk->AI()->DoAction(ACTION_TWISTER_CAUGHT);
    }

private:
    void Roam(Milliseconds delay)
    {
        scheduler.Schedule(delay, [this](TaskContext const& /*context*/)
        {
            me->GetMotionMaster()->MovePoint(POINT_ROAM, GetRandomPoint());
        });
    }
};

struct npc_dc_brawl_riddoh : public BrawlerAI
{
    npc_dc_brawl_riddoh(Creature* creature) : BrawlerAI(creature) { }

    void DoAction(int32 action) override
    {
        BrawlerAI::DoAction(action);
        if (action == ACTION_PARTNER_DOWN)
            DoCastSelf(SPELL_FRENZIED_RIDDOH, true);
    }
};

struct npc_dc_brawl_fran : public BrawlerAI
{
    npc_dc_brawl_fran(Creature* creature) : BrawlerAI(creature) { }

    void FightStarted() override
    {
        ScheduleSpell(SPELL_THROW_DYNAMITE, SpellTarget::Brawler, 3s, 5s, 6s, 10s);
        ScheduleSpell(SPELL_THROW_NET, SpellTarget::Brawler, 6s, 10s, 10s, 15s);
    }

    void DoAction(int32 action) override
    {
        BrawlerAI::DoAction(action);
        if (action == ACTION_PARTNER_DOWN)
            me->ExitVehicle();
    }

    // The net is followed by six mines around the brawler
    void OnSpellCast(SpellInfo const* spell) override
    {
        if (spell->Id != SPELL_THROW_NET)
            return;

        background.Schedule(1s, [this](TaskContext const& /*context*/)
        {
            Player* fighter = GetFighter();
            if (!fighter)
                return;

            for (uint8 i = 0; i < 6; ++i)
                Summon(NPC_LAND_MINE, GetPointAround(*fighter, float(i) * float(M_PI) / 3.0f, frand(4.0f, 6.0f)));
        });
    }
};

struct npc_dc_brawl_land_mine : public HazardAI
{
    npc_dc_brawl_land_mine(Creature* creature) : HazardAI(creature, 0.0f) { }

    void Reset() override
    {
        scheduler.Schedule(6s, [this](TaskContext const& /*context*/)
        {
            DoCastSelf(SPELL_MINE_EXPLOSION, true);
            me->DespawnOrUnsummon(500ms);
        });
    }
};

struct npc_dc_brawl_kulaka : public BrawlerAI
{
    npc_dc_brawl_kulaka(Creature* creature) : BrawlerAI(creature) { }

    void FightStarted() override
    {
        ScheduleSpell(SPELL_DASH, SpellTarget::Self, 6s, 11s, 12s, 20s);
    }
};
}

void AddSC_dc_brawlers_guild_ranks_1_2()
{
    using namespace DCPandaria::BrawlersGuild;

    RegisterCreatureAI(npc_dc_brawl_bruce);
    RegisterCreatureAI(npc_dc_brawl_vian);
    RegisterCreatureAI(npc_dc_brawl_volatile_flames);
    RegisterCreatureAI(npc_dc_brawl_goredome);
    RegisterCreatureAI(npc_dc_brawl_vishas);
    RegisterCreatureAI(npc_dc_brawl_dippy);
    RegisterCreatureAI(npc_dc_brawl_kirrawk);
    RegisterCreatureAI(npc_dc_brawl_twister);
    RegisterCreatureAI(npc_dc_brawl_riddoh);
    RegisterCreatureAI(npc_dc_brawl_fran);
    RegisterCreatureAI(npc_dc_brawl_land_mine);
    RegisterCreatureAI(npc_dc_brawl_kulaka);
}
