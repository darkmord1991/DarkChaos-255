/*
 * This file is part of the AzerothCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

// Zul'Gurub (Cataclysm): what stands on the ways between the bosses - poison plants and the cauldrons against them, the
// artifacts of the ritual, berserkers, the boulders on the ramp to Mandokir, the guards of Venoxis, two tiki lords.
// The course comes from CataTC (GPL version 2 or later), written anew here. Differences on purpose: the boulders have
// no vehicle and roll only while somebody is on the ramp, and the cauldrons work with one click and no cast.

#include "GameObject.h"
#include "GameObjectAI.h"
#include "Map.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedGossip.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "TemporarySummon.h"
#include "ThreatManager.h"
#include "zulgurub_cata.h"
#include <algorithm>
#include <array>

namespace ZulGurubCata
{
namespace
{
enum Texts : uint8
{
    SAY_PURSUIT_WHISPER     = 0,
    SAY_PURSUIT_ANNOUNCE    = 1,

    SAY_TKULU_AGGRO         = 0
};

enum Events : uint32
{
    EVENT_PURSUIT           = 1,
    EVENT_THUNDERCLAP,
    EVENT_KNOCK_AWAY,
    EVENT_BREATH,
    EVENT_POOL,
    EVENT_TIKI_TORCH,
    EVENT_BONE_VOLLEY,
    EVENT_POISON_BOLT,
    EVENT_TOXIC_LINK
};

enum Points : uint32
{
    POINT_END_OF_LANE       = 1
};

// ----- numbers to calibrate -----
constexpr Milliseconds POTION_TIME      = 30s;

constexpr Milliseconds PURSUIT_NEXT     = 14s;
constexpr Milliseconds PURSUIT_TIME     = 12s;
constexpr float PURSUIT_SPEED = 0.85f;              // of a player's run: whoever runs away gets away

constexpr Milliseconds BOULDER_NEXT_PEOPLE  = 2500ms;
constexpr Milliseconds BOULDER_NEXT_BOTS    = 6s;   // they do not step out of the way
constexpr float BOULDER_RADIUS = 3.0f;
constexpr float BOULDER_LANE_WIDTH = 6.0f;
constexpr float RAMP_LENGTH = 115.0f;
constexpr float RAMP_HALF_WIDTH = 25.0f;

constexpr float BREATH_RANGE = 15.0f;
constexpr float BREATH_ARC = 1.05f;
constexpr uint32 BREATH_TICKS = 6;
constexpr Milliseconds TRASH_POOL_TIME  = 20s;

// As the Archon's other sigils, whose numbers stand in SmartAI
constexpr float SIGIL_RANGE = 50.0f;
constexpr Milliseconds SIGIL_TIME       = 12s;
constexpr int32 SIGIL_DAMAGE_NORMAL = 5000;         // every 3 s
constexpr int32 SIGIL_DAMAGE_HEROIC = 8000;

// ----- places -----
struct BoulderLane
{
    uint32 entry;
    float side;         // where it starts, seen from the roller: left is positive
    Position end;
};

constexpr uint32 LANES = 3;
BoulderLane const boulderLanes[LANES] =
{
    { NPC_BOULDER_LEFT,     BOULDER_LANE_WIDTH,     { -12128.5f, -1809.7f, 81.73696f }  },
    { NPC_BOULDER_CENTER,   0.0f,                   { -12117.74f, -1818.293f, 80.22f }  },
    { NPC_BOULDER_RIGHT,    -BOULDER_LANE_WIDTH,    { -12126.91f, -1827.861f, 81.262f } }
};

constexpr std::array<uint32, 6> laneOrder = { 2, 1, 0, 2, 0, 1 };
}

// ---------------------------------------------------------------------------------
// Berserkers
// ---------------------------------------------------------------------------------
void ZgBerserkerAI::Reset()
{
    ZgFighterAI::Reset();
    EndPursuit();
}

void ZgBerserkerAI::StartFight()
{
    events.RescheduleEvent(EVENT_PURSUIT, 2s);
}

void ZgBerserkerAI::HandleEvent(uint32 eventId)
{
    switch (eventId)
    {
        case EVENT_PURSUIT:
            Pursue();
            events.RescheduleEvent(EVENT_KNOCK_AWAY, 6s);
            events.RescheduleEvent(EVENT_THUNDERCLAP, 7s);
            events.ScheduleEvent(EVENT_PURSUIT, PURSUIT_NEXT);
            break;
        case EVENT_KNOCK_AWAY:
            if (Unit* victim = me->GetVictim())
                if (me->IsWithinMeleeRange(victim))
                    DoCast(victim, _knockAway);
            break;
        case EVENT_THUNDERCLAP:
            DoCastAOE(_thunderclap);
            break;
        default:
            break;
    }
}

void ZgBerserkerAI::Pursue()
{
    EndPursuit();

    // Only a person runs away. Everybody else is better off if the berserker stays with the tank.
    Unit* const tank = SelectTank();
    Unit* target = SelectTarget(SelectTargetMethod::Random, 0, [this, tank](Unit const* unit)
    {
        return unit->IsPlayer() && !IsBotPlayer(unit) && unit != tank && me->IsWithinDist(unit, 60.0f);
    });
    bool const hunts = target != nullptr;
    if (!target)
        target = tank;
    if (!target || !target->IsAlive())
        return;

    _pursued = target->GetGUID();
    Talk(SAY_PURSUIT_WHISPER, target);
    Talk(SAY_PURSUIT_ANNOUNCE, target);
    DoCast(target, SPELL_ZANZIL_PURSUIT);
    // Only somebody on the list can be held on to
    me->GetThreatMgr().AddThreat(target, 1.0f, nullptr, true, true);
    me->GetThreatMgr().FixateTarget(target);
    if (hunts)
        me->SetSpeed(MOVE_RUN, PURSUIT_SPEED, true);
    scheduler.Schedule(PURSUIT_TIME, [this](TaskContext /*context*/)
    {
        EndPursuit();
    });
}

void ZgBerserkerAI::EndPursuit()
{
    if (!_pursued)
        return;

    if (Unit* target = ObjectAccessor::GetUnit(*me, _pursued))
        RemoveDifficultyAura(target, SPELL_ZANZIL_PURSUIT);
    _pursued.Clear();
    me->GetThreatMgr().ClearFixate();
    me->UpdateSpeed(MOVE_RUN, true);
}

// 52077 - Gurubashi Berserker
struct npc_zg_berserker_zg859 : public ZgBerserkerAI
{
    explicit npc_zg_berserker_zg859(Creature* creature) :
        ZgBerserkerAI(creature, SPELL_BERSERKER_THUNDERCLAP, SPELL_BERSERKER_KNOCK_AWAY) { }

    void JustEngagedWith(Unit* /*who*/) override { StartFight(); }
};

// ---------------------------------------------------------------------------------
// Things that are only there
// ---------------------------------------------------------------------------------
// 859000 and all who show something and do nothing by themselves
struct npc_zg_hazard_zg859 : public ZgHazardAI
{
    explicit npc_zg_hazard_zg859(Creature* creature) : ZgHazardAI(creature) { }
};

// 52331, 52332 - the plants of the valley breathe poison as long as Venoxis lives. Here is only the cloud: whom it
// hurts is decided by the instance, so that clouds over each other do not add up.
struct npc_poison_plant_zg859 : public ZgHazardAI
{
    explicit npc_poison_plant_zg859(Creature* creature) : ZgHazardAI(creature)
    {
        scheduler.Schedule(1s, 3s, [this](TaskContext context)
        {
            InstanceScript const* instance = me->GetInstanceScript();
            if (instance && instance->IsBossDone(DATA_VENOXIS))
            {
                me->RemoveAurasDueToSpell(SPELL_ALTAR_CLOUD_LOOK);
                return;
            }

            if (!me->HasAura(SPELL_ALTAR_CLOUD_LOOK))
                DoCastSelf(SPELL_ALTAR_CLOUD_LOOK, true);
            context.Repeat(2s);
        });
    }
};

// 52529 - Cauldron of Toxic Torment: whoever has drunk from it feels little of the poison
struct npc_toxic_cauldron_zg859 : public ZgHazardAI
{
    explicit npc_toxic_cauldron_zg859(Creature* creature) : ZgHazardAI(creature) { }

    bool BeforeSpellClick(Unit* clicker) override
    {
        if (clicker->IsPlayer() && clicker->IsAlive())
            GiveAura(clicker, clicker, SPELL_TOXIC_TORMENT, POTION_TIME);
        return false;
    }
};

// 52449, 52451, 52453, 52455 - an artifact lies here; one click sets it in its place at the altar
struct npc_cache_artifact_zg859 : public ZgHazardAI
{
    explicit npc_cache_artifact_zg859(Creature* creature) : ZgHazardAI(creature) { }

    void sGossipSelect(Player* player, uint32 /*sender*/, uint32 /*action*/) override
    {
        CloseGossipMenuFor(player);
        if (InstanceScript* instance = me->GetInstanceScript())
            instance->SetData(DATA_ARTIFACT, me->GetEntry());
    }
};

// 208313, 208314, 208315 - Zanzil's cauldrons: one potion at a time, half a minute each
struct go_zanzil_cauldron_zg859 : public GameObjectAI
{
    explicit go_zanzil_cauldron_zg859(GameObject* go) : GameObjectAI(go) { }

    bool GossipHello(Player* player, bool reportUse) override
    {
        if (reportUse)
            return false;

        if (!player->IsAlive() || player->HasAura(SPELL_POTION_SICKNESS))
            return true;

        uint32 potion = 0;
        switch (me->GetEntry())
        {
            case GO_CAULDRON_BURNING_BLOOD:
                potion = SPELL_BURNING_BLOOD;
                break;
            case GO_CAULDRON_FROSTBURN:
                potion = SPELL_FROSTBURN_FORMULA;
                break;
            case GO_CAULDRON_TOXIC_TORMENT:
                potion = SPELL_TOXIC_TORMENT;
                break;
            default:
                return true;
        }

        GiveAura(player, player, potion, POTION_TIME);
        GiveAura(player, player, SPELL_POTION_SICKNESS, POTION_TIME);
        return true;
    }
};

// ---------------------------------------------------------------------------------
// The ramp to Mandokir
// ---------------------------------------------------------------------------------
// 52351, 52353, 52354 - Boulder: rolls down its lane and bursts on the first who stands in it
struct npc_rolling_boulder_zg859 : public ZgHazardAI
{
    explicit npc_rolling_boulder_zg859(Creature* creature) : ZgHazardAI(creature) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        auto const lane = std::find_if(std::begin(boulderLanes), std::end(boulderLanes),
            [this](BoulderLane const& other) { return other.entry == me->GetEntry(); });
        if (lane == std::end(boulderLanes))
            return;

        me->GetMotionMaster()->MovePoint(POINT_END_OF_LANE, lane->end, FORCED_MOVEMENT_RUN);
        scheduler.Schedule(200ms, [this](TaskContext context)
        {
            uint32 const hit = HitPlayers(me, SPELL_EXPLODING_BOULDER, [this](Player const* player)
            {
                return player->GetExactDist(me) <= BOULDER_RADIUS;
            });
            if (hit)
                me->DespawnOrUnsummon(500ms);
            else
                context.Repeat();
        });
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == POINT_END_OF_LANE)
            me->DespawnOrUnsummon(500ms);
    }
};

// 52348 - Berserking Boulder Roller: he stands at the top and rolls until somebody fights him
struct npc_boulder_roller_zg859 : public ZgFighterAI
{
    explicit npc_boulder_roller_zg859(Creature* creature) : ZgFighterAI(creature)
    {
        _rolling.Schedule(BOULDER_NEXT_PEOPLE, [this](TaskContext context)
        {
            bool const rolled = Roll();
            context.Repeat(rolled && IsGroupOfBots(me->GetMap()) ? BOULDER_NEXT_BOTS : BOULDER_NEXT_PEOPLE);
        });
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_THUNDERCLAP, 2s);
        events.ScheduleEvent(EVENT_KNOCK_AWAY, 6s, 7s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!me->IsEngaged() && !me->IsInEvadeMode())
            _rolling.Update(diff);
        ZgFighterAI::UpdateAI(diff);
    }

protected:
    void HandleEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_THUNDERCLAP:
                DoCastAOE(SPELL_BERSERKER_THUNDERCLAP);
                events.ScheduleEvent(EVENT_THUNDERCLAP, 15s, 16s);
                break;
            case EVENT_KNOCK_AWAY:
                DoCastVictim(SPELL_BERSERKER_KNOCK_AWAY);
                events.ScheduleEvent(EVENT_KNOCK_AWAY, 19s, 20s);
                break;
            default:
                break;
        }
    }

private:
    // false: nobody is on the ramp
    bool Roll()
    {
        // The ramp falls by 50 yards, so the height of the players does not count
        Position const top = me->GetHomePosition();
        float const angle = top.GetAbsoluteAngle(&boulderLanes[1].end);
        bool const somebody = !GetPlayers(me, RAMP_LENGTH + 20.0f, [&top, angle](Player const* player)
        {
            Position const flat(player->GetPositionX(), player->GetPositionY(), top.GetPositionZ());
            return IsInLane(flat, top, angle, RAMP_LENGTH, RAMP_HALF_WIDTH);
        }).empty();
        if (!somebody)
            return false;

        BoulderLane const& lane = boulderLanes[laneOrder[_rolled++ % laneOrder.size()]];
        Position start = GetGroundPoint(me, GetGroundPoint(me, top, angle, 4.0f), angle + float(M_PI) / 2.0f,
            lane.side);
        start.SetOrientation(angle);
        me->SummonCreature(lane.entry, start, TEMPSUMMON_TIMED_DESPAWN, 15000);
        me->HandleEmoteCommand(EMOTE_ONESHOT_ATTACK2HTIGHT);
        return true;
    }

    TaskScheduler _rolling;
    std::size_t _rolled = 0;
};

// ---------------------------------------------------------------------------------
// The guards of Venoxis and the two tiki lords
// ---------------------------------------------------------------------------------
// 52311 - Venomguard Destroyer
struct npc_venomguard_destroyer_zg859 : public ZgFighterAI
{
    explicit npc_venomguard_destroyer_zg859(Creature* creature) : ZgFighterAI(creature), _pools(creature) { }

    void Reset() override
    {
        ZgFighterAI::Reset();
        _pools.DespawnAll();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_BREATH, 4s, 5s);
        events.ScheduleEvent(EVENT_POOL, 9s, 10s);
    }

    void JustSummoned(Creature* summon) override { _pools.Summon(summon); }
    void SummonedCreatureDespawn(Creature* summon) override { _pools.Despawn(summon); }
    void JustDied(Unit* /*killer*/) override { _pools.DespawnAll(); }

protected:
    void HandleEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_BREATH:
                DoCastSelf(SPELL_VENOMGUARD_BREATH);
                scheduler.Schedule(1800ms, [this](TaskContext context)
                {
                    // Stunned or silenced: the breath is over
                    if (!me->HasAura(SPELL_VENOMGUARD_BREATH))
                        return;

                    HitPlayers(me, SPELL_VENOMGUARD_BREATH_DAMAGE, [this](Player const* player)
                    {
                        return IsInCone(*player, *me, me->GetOrientation(), BREATH_ARC, BREATH_RANGE);
                    });
                    if (context.GetRepeatCounter() + 1 < BREATH_TICKS)
                        context.Repeat(500ms);
                });
                events.ScheduleEvent(EVENT_BREATH, 14s, 15s);
                break;
            case EVENT_POOL:
                if (Player const* player = SelectRandomPlayer(me, 50.0f))
                {
                    DoCastSelf(SPELL_VENOMGUARD_POOL, true);
                    me->SummonCreature(NPC_VENOMGUARD_POOL, player->GetPosition(), TEMPSUMMON_TIMED_DESPAWN,
                        uint32(TRASH_POOL_TIME.count()));
                }
                events.ScheduleEvent(EVENT_POOL, 20s, 24s);
                break;
            default:
                break;
        }
    }

private:
    SummonList _pools;
};

// 52381 - Venomancer T'Kulu: shows people the link before Venoxis does it
struct npc_venomancer_tkulu_zg859 : public ZgFighterAI
{
    explicit npc_venomancer_tkulu_zg859(Creature* creature) : ZgFighterAI(creature), _link(creature) { }

    void Reset() override
    {
        ZgFighterAI::Reset();
        _link.Break();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        Talk(SAY_TKULU_AGGRO);
        events.ScheduleEvent(EVENT_POISON_BOLT, 1s);
        events.ScheduleEvent(EVENT_TOXIC_LINK, 8s, 10s);
    }

    void JustDied(Unit* /*killer*/) override { _link.Break(); }

protected:
    void HandleEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_POISON_BOLT:
                DoCastVictim(SPELL_TKULU_POISON_BOLT);
                events.ScheduleEvent(EVENT_POISON_BOLT, 3400ms, 4700ms);
                break;
            case EVENT_TOXIC_LINK:
                DoCastSelf(SPELL_TOXIC_LINK);
                scheduler.Schedule(2s, [this](TaskContext /*context*/)
                {
                    _link.Start(scheduler);
                });
                events.ScheduleEvent(EVENT_TOXIC_LINK, 20s, 24s);
                break;
            default:
                break;
        }
    }

private:
    ZgToxicLink _link;
};

// Both lords are poles: they stand where they stand
struct ZgTikiLordAI : public ZgFighterAI
{
    explicit ZgTikiLordAI(Creature* creature) : ZgFighterAI(creature)
    {
        creature->SetCombatMovement(false);
    }
};

// 52340 - Tiki Lord Mu'Loa
struct npc_tiki_lord_mu_loa_zg859 : public ZgTikiLordAI
{
    explicit npc_tiki_lord_mu_loa_zg859(Creature* creature) : ZgTikiLordAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override { events.ScheduleEvent(EVENT_TIKI_TORCH, 1s); }

protected:
    void HandleEvent(uint32 /*eventId*/) override
    {
        if (Unit* target = SelectAnybody())
            DoCast(target, SPELL_TIKI_TORCH);
        events.ScheduleEvent(EVENT_TIKI_TORCH, 10s);
    }
};

// 52362 - Tiki Lord Zim'wae
struct npc_tiki_lord_zim_wae_zg859 : public ZgTikiLordAI
{
    explicit npc_tiki_lord_zim_wae_zg859(Creature* creature) : ZgTikiLordAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override { events.ScheduleEvent(EVENT_BONE_VOLLEY, 1s); }

protected:
    void HandleEvent(uint32 /*eventId*/) override
    {
        DoCastAOE(SPELL_BONE_VOLLEY);
        events.ScheduleEvent(EVENT_BONE_VOLLEY, 2500ms);
    }
};

// 1044064 - Sigil Shatter (Zandalari Archon 52962): everybody without a sigil gets one of the three
class spell_sigil_shatter_zg859 : public SpellScript
{
    PrepareSpellScript(spell_sigil_shatter_zg859);

    static constexpr std::array<uint32, 3> SIGILS =
        { SPELL_SIGIL_OF_FLAME, SPELL_SIGIL_OF_FROST, SPELL_SIGIL_OF_DEATH };

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_SIGIL_OF_FLAME, SPELL_SIGIL_OF_FROST, SPELL_SIGIL_OF_DEATH });
    }

    void HandleAfterCast()
    {
        Unit* caster = GetCaster();
        if (!caster)
            return;

        int32 const damage = caster->GetMap()->IsHeroic() ? SIGIL_DAMAGE_HEROIC : SIGIL_DAMAGE_NORMAL;
        for (Player* player : GetPlayers(caster, SIGIL_RANGE))
        {
            if (std::any_of(SIGILS.begin(), SIGILS.end(), [player](uint32 id) { return player->HasAura(id); }))
                continue;

            uint32 const sigil = SIGILS[urand(0, uint32(SIGILS.size()) - 1)];
            GiveAura(caster, player, sigil, SIGIL_TIME);
            if (AuraEffect* effect = player->GetAuraEffect(sigil, EFFECT_0))
                effect->ChangeAmount(damage);
        }
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_sigil_shatter_zg859::HandleAfterCast);
    }
};
}

void AddSC_zulgurub_trash_zg859()
{
    using namespace ZulGurubCata;
    RegisterZulGurubCataCreatureAI(npc_zg_berserker_zg859);
    RegisterZulGurubCataCreatureAI(npc_zg_hazard_zg859);
    RegisterZulGurubCataCreatureAI(npc_poison_plant_zg859);
    RegisterZulGurubCataCreatureAI(npc_toxic_cauldron_zg859);
    RegisterZulGurubCataCreatureAI(npc_cache_artifact_zg859);
    RegisterZulGurubCataCreatureAI(npc_rolling_boulder_zg859);
    RegisterZulGurubCataCreatureAI(npc_boulder_roller_zg859);
    RegisterZulGurubCataCreatureAI(npc_venomguard_destroyer_zg859);
    RegisterZulGurubCataCreatureAI(npc_venomancer_tkulu_zg859);
    RegisterZulGurubCataCreatureAI(npc_tiki_lord_mu_loa_zg859);
    RegisterZulGurubCataCreatureAI(npc_tiki_lord_zim_wae_zg859);
    RegisterZulGurubCataGameObjectAI(go_zanzil_cauldron_zg859);
    RegisterSpellScript(spell_sigil_shatter_zg859);
}
