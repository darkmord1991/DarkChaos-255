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
 * Throne of Thunder (map 1098): the way from the Twin Consorts to Lei Shen and on to Ra-den.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/ThroneOfThunder/throne_of_thunder.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   npc_tot_thunder_lord               creature 69821
 *   npc_tot_lightning_guardian         creature 69834
 *   npc_tot_thunder_trap               creature 69825
 *   go_tot_displacement_pad            objects 218417, 218418
 *   go_tot_ra_den_iris                 object 218553
 *   spell_tot_conductive_shield        spell 140296
 *   spell_tot_thunder_trap             spell 138178
 *
 * Behind the Consorts' hall stairs full of thunder traps lead up to a balcony with a displacement pad. It is the only
 * way to Lei Shen's platform. On heroic his death opens the iris in Primordius' hall; Ra-den's prison lies below it.
 *
 * DC deltas vs LoA:
 *   * The traps begin when somebody comes to the stairs, as in LoA, but rest while the raid fights Lei Shen and when he
 *     is dead. All of them follow the server's clock, so they strike together without a common timer.
 *   * The pad sets the player down on the platform at once instead of flying him there. The pad on the platform can be
 *     used as well: back to the balcony, after a victory on heroic to the hall with the iris.
 *   * Bots do not click. They follow through a pad and through the iris as soon as a player who is no bot is on the
 *     other side, or if the raid has none.
 *   * Who falls off Lei Shen's platform dies in his fight, as in LoA, but the body comes back to the platform, where it
 *     can be brought back to life. Bots, and everybody outside the fight, come back alive.
 *   * The conductive shield answers once a second at most. Every hit would be hundreds of bolts with 25 players.
 *   * Bots do not step out of a trap or a storm and lose only a small part of their health in it.
 */

#include "Creature.h"
#include "EventMap.h"
#include "GameObject.h"
#include "GameObjectAI.h"
#include "GameTime.h"
#include "InstanceScript.h"
#include "Map.h"
#include "Player.h"
#include "PlayerMovementMgr.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "throne_of_thunder_dc.h"

using namespace ThroneOfThunder;
using namespace DCPandariaToT;

namespace
{
enum PinnacleSpells
{
    SPELL_CONDUCTIVE_SHIELD         = 140296,
    SPELL_ZAP                       = 140299,
    SPELL_LEI_SHENS_GIFT            = 138201,
    SPELL_LIGHTNING_BURST           = 138196,
    SPELL_LIGHTNING_STORM           = 138187,
    SPELL_LIGHTNING_STORM_HIT       = 138234,
    SPELL_THUNDER_TRAP              = 138172
};

Position const StairsFoot           = { 6051.3f, 4160.6f, 150.4f, 0.0f };
Position const Balcony              = { 5898.53f, 4098.21f, 203.2f, 0.75f };
Position const Platform             = { 5710.45f, 4094.19f, 157.1f, 3.14f };
Position const HallOfTheIris        = { 5592.28f, 4526.03f, 55.76f, 1.57f };
Position const BelowTheIris         = { 5588.0f, 4656.4f, -2.4f, 3.14f };
Position const RaDenPrison          = { 5500.0f, 4656.4f, -2.4f, 3.14f };

EncounterState GetLeiShenState(WorldObject const* object)
{
    InstanceScript* instance = object->GetInstanceScript();
    return instance ? instance->GetBossState(DATA_LEI_SHEN) : NOT_STARTED;
}

// Not all on one spot, or the bots stand in each other.
void SetDown(Player* player, Position const& goal)
{
    Position const spot = PointFrom(goal, frand(0.0f, 3.0f), frand(0.0f, 2.0f * float(M_PI)));
    player->NearTeleportTo(spot.GetPositionX(), spot.GetPositionY(), goal.GetPositionZ() + 0.5f, goal.GetOrientation());
}

// True if a living player who is no bot is in the cylinder.
bool HasLeader(Map* map, Position const& center, float radius, float minZ, float maxZ)
{
    for (Player* player : GetFighters(map, center, radius))
        if (!IsBot(player) && player->GetPositionZ() >= minZ && player->GetPositionZ() <= maxZ)
            return true;

    return false;
}

bool HasOnlyBots(Map* map)
{
    for (auto const& ref : map->GetPlayers())
        if (Player const* player = ref.GetSource())
            if (!IsBot(player) && !player->IsGameMaster())
                return false;

    return true;
}

// The bots around an object go where they cannot walk to. The dead as well: nobody can walk back to them.
void TakeBotsAlong(GameObject* go, float radius, Position const& goal)
{
    for (auto const& ref : go->GetMap()->GetPlayers())
    {
        Player* player = ref.GetSource();
        if (player && player->IsInWorld() && IsBot(player) && !player->IsGameMaster() && !player->IsInCombat()
            && !player->GetMovementMgr().IsBeingTeleported() && player->IsWithinDist2d(go, radius)
            && std::abs(player->GetPositionZ() - go->GetPositionZ()) < 12.0f)
            SetDown(player, goal);
    }
}
}

// Thunder Lord
struct npc_tot_thunder_lord : public ScriptedAI
{
    npc_tot_thunder_lord(Creature* creature) : ScriptedAI(creature)
    {
        me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_KNOCK_BACK, true);
    }

    void Reset() override
    {
        _events.Reset();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _events.ScheduleEvent(EVENT_CONDUCTIVE_SHIELD, 1ms);
        _events.ScheduleEvent(EVENT_LEI_SHENS_GIFT, 8s, 18s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        switch (_events.ExecuteEvent())
        {
            case EVENT_CONDUCTIVE_SHIELD:
                DoCastSelf(SPELL_CONDUCTIVE_SHIELD);
                _events.Repeat(20s);
                break;
            case EVENT_LEI_SHENS_GIFT:
                DoCastSelf(SPELL_LEI_SHENS_GIFT);
                _events.Repeat(18s, 28s);
                break;
            default:
                break;
        }

        DoMeleeAttackIfReady();
    }

private:
    enum Events
    {
        EVENT_CONDUCTIVE_SHIELD     = 1,
        EVENT_LEI_SHENS_GIFT
    };

    EventMap _events;
};

// Lightning Guardian: casts from where it stands.
struct npc_tot_lightning_guardian : public ScriptedAI
{
    npc_tot_lightning_guardian(Creature* creature) : ScriptedAI(creature)
    {
        me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_KNOCK_BACK, true);
        me->SetCombatMovement(false);
    }

    void Reset() override
    {
        _events.Reset();
        _stormTimer = 0;
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _events.ScheduleEvent(EVENT_LIGHTNING_BURST, 1500ms);
        _events.ScheduleEvent(EVENT_CONDUCTIVE_SHIELD, 10s);
        _events.ScheduleEvent(EVENT_LIGHTNING_STORM, 11s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        UpdateStorm(diff);
        _events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        switch (_events.ExecuteEvent())
        {
            case EVENT_LIGHTNING_BURST:
                CastBurst();
                _events.Repeat(2s);
                break;
            case EVENT_CONDUCTIVE_SHIELD:
                DoCastSelf(SPELL_CONDUCTIVE_SHIELD);
                _events.Repeat(20s);
                break;
            case EVENT_LIGHTNING_STORM:
                DoCastSelf(SPELL_LIGHTNING_STORM);
                _events.Repeat(19s);
                break;
            default:
                break;
        }

        DoMeleeAttackIfReady();
    }

private:
    enum Events
    {
        EVENT_LIGHTNING_BURST       = 1,
        EVENT_CONDUCTIVE_SHIELD,
        EVENT_LIGHTNING_STORM
    };

    void CastBurst()
    {
        Player* target = PickFarFighter(me, me->GetPosition(), 60.0f);
        if (target && me->IsWithinLOSInMap(target))
            DoCast(target, SPELL_LIGHTNING_BURST);
        else
            DoCastVictim(SPELL_LIGHTNING_BURST);
    }

    // The storm was an area trigger. It burns who stands in it, about every third of a second in MoP.
    void UpdateStorm(uint32 diff)
    {
        if (!HasAuraFor(me, SPELL_LIGHTNING_STORM))
        {
            _stormTimer = 0;
            return;
        }

        _stormTimer += diff;
        if (_stormTimer < 600)
            return;

        _stormTimer = 0;
        for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), 15.0f))
            if (std::abs(player->GetPositionZ() - me->GetPositionZ()) < 10.0f)
                StrikeSparing(me, player, SPELL_LIGHTNING_STORM_HIT, 3, 2.0f);
    }

    EventMap _events;
    uint32 _stormTimer = 0;
};

// Thunder Trap: a jet of lightning across the stairs, ten seconds of every 27.
struct npc_tot_thunder_trap : public ScriptedAI
{
    npc_tot_thunder_trap(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatMovement(false);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        _timer += diff;
        if (_timer < 500)
            return;

        _timer = 0;
        InstanceScript* instance = me->GetInstanceScript();
        if (!instance)
            return;

        // Nobody can kill it, so nobody must stay in combat with it.
        if (me->IsInCombat() && !HasAuraFor(me, SPELL_THUNDER_TRAP))
            me->CombatStop();

        EncounterState const leiShen = GetLeiShenState(me);
        if (leiShen == IN_PROGRESS || leiShen == DONE)
            return;

        if (instance->GetData(DATA_LEI_SHEN_EVENT) != IN_PROGRESS)
        {
            if (!HasVisitor())
                return;

            instance->SetData(DATA_LEI_SHEN_EVENT, IN_PROGRESS);
        }

        int64 const cycle = GameTime::GetGameTimeMS().count() / CycleTime;
        if (cycle == _cycle)
            return;

        // The first one it sees may be half over.
        if (_cycle)
            DoCastSelf(SPELL_THUNDER_TRAP);

        _cycle = cycle;
    }

private:
    static int64 constexpr CycleTime = 27000;

    bool HasVisitor() const
    {
        for (Player* player : GetFighters(me->GetMap(), StairsFoot, 12.0f))
            if (std::abs(player->GetPositionZ() - StairsFoot.GetPositionZ()) < 6.0f)
                return true;

        return false;
    }

    int64 _cycle = 0;
    uint32 _timer = 0;
};

// Displacement Pad: 218417 on the balcony, 218418 on Lei Shen's platform.
struct go_tot_displacement_pad : public GameObjectAI
{
    go_tot_displacement_pad(GameObject* go) : GameObjectAI(go) { }

    bool GossipHello(Player* player, bool reportUse) override
    {
        if (!reportUse && player->IsAlive() && GetLeiShenState(me) != IN_PROGRESS)
            SetDown(player, GetGoal());

        // The object has no other use.
        return true;
    }

    void UpdateAI(uint32 diff) override
    {
        _timer += diff;
        if (_timer < 500)
            return;

        _timer = 0;
        if (IsOnPlatform())
            CatchTheFallen();

        bool const isFight = GetLeiShenState(me) == IN_PROGRESS;
        if (isFight != me->HasGameObjectFlag(GO_FLAG_NOT_SELECTABLE))
        {
            if (isFight)
                me->SetGameObjectFlag(GO_FLAG_NOT_SELECTABLE);
            else
                me->RemoveGameObjectFlag(GO_FLAG_NOT_SELECTABLE);
        }

        if (!isFight && IsWayForBots())
            TakeBotsAlong(me, IsOnPlatform() ? 100.0f : 50.0f, GetGoal());
    }

private:
    bool IsOnPlatform() const
    {
        return me->GetEntry() == GO_PAD_PLATFORM;
    }

    bool IsWayToRaDen() const
    {
        return me->GetMap()->IsHeroic() && GetLeiShenState(me) == DONE;
    }

    Position const& GetGoal() const
    {
        if (!IsOnPlatform())
            return Platform;

        return IsWayToRaDen() ? HallOfTheIris : Balcony;
    }

    // Up as soon as somebody is there, down only when nobody is there any more: they must not go to and fro.
    bool IsWayForBots() const
    {
        Map* map = me->GetMap();
        bool const isLeaderUp = HasLeader(map, Platform, 100.0f, 150.0f, 180.0f);
        if (!IsOnPlatform())
            return isLeaderUp || (HasOnlyBots(map) && GetLeiShenState(me) != DONE);

        if (isLeaderUp)
            return false;

        if (IsWayToRaDen())
            return HasLeader(map, HallOfTheIris, 170.0f, 45.0f, 80.0f)
                || HasLeader(map, RaDenPrison, 130.0f, -15.0f, 25.0f) || HasOnlyBots(map);

        return HasLeader(map, Balcony, 80.0f, 195.0f, 220.0f);
    }

    // Under the platform is nothing for two hundred yards.
    void CatchTheFallen()
    {
        bool const isFight = GetLeiShenState(me) == IN_PROGRESS;
        std::vector<Player*> fallen;
        for (auto const& ref : me->GetMap()->GetPlayers())
        {
            Player* player = ref.GetSource();
            if (player && player->IsInWorld() && !player->IsGameMaster()
                && !player->GetMovementMgr().IsBeingTeleported()
                && player->GetPositionX() > 5530.0f && player->GetPositionX() < 5890.0f
                && player->GetPositionY() > 3915.0f && player->GetPositionY() < 4275.0f
                && player->GetPositionZ() > -60.0f && player->GetPositionZ() < 125.0f)
                fallen.push_back(player);
        }

        for (Player* player : fallen)
        {
            if (isFight && player->IsAlive() && !IsBot(player))
                player->KillSelf();

            SetDown(player, Platform);
        }
    }

    uint32 _timer = 0;
};

// Ra-Den Secret Entry Door Iris: a hole sixty yards deep.
struct go_tot_ra_den_iris : public GameObjectAI
{
    go_tot_ra_den_iris(GameObject* go) : GameObjectAI(go) { }

    void UpdateAI(uint32 diff) override
    {
        if (me->GetGoState() != GO_STATE_ACTIVE)
            return;

        // In every update: the way down takes two and a half seconds.
        for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), 14.0f))
            if (player->IsFalling() && player->GetPositionZ() < me->GetPositionZ() + 5.0f)
                player->GetMovementMgr().SetFallInformation(uint32(GameTime::GetGameTime().count()),
                    player->GetPositionZ());

        _timer += diff;
        if (_timer < 1000)
            return;

        _timer = 0;
        Map* map = me->GetMap();
        if (HasLeader(map, RaDenPrison, 130.0f, -15.0f, 25.0f) || HasOnlyBots(map))
            TakeBotsAlong(me, 60.0f, BelowTheIris);
    }

private:
    uint32 _timer = 0;
};

// 140296 - Conductive Shield: a bolt at whoever strikes its bearer. The spell names no spell to trigger.
class spell_tot_conductive_shield : public AuraScript
{
    PrepareAuraScript(spell_tot_conductive_shield);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_ZAP });
    }

    void HandleProc(AuraEffect const* /*aurEff*/, ProcEventInfo& eventInfo)
    {
        PreventDefaultAction();

        Unit* bearer = GetTarget();
        Unit* attacker = eventInfo.GetActor();
        Milliseconds const now = GameTime::GetGameTimeMS();
        if (!attacker || attacker == bearer || now < _nextZap)
            return;

        _nextZap = now + 1s;
        bearer->CastSpell(attacker, SPELL_ZAP, true);
    }

    void Register() override
    {
        OnEffectProc += AuraEffectProcFn(spell_tot_conductive_shield::HandleProc, EFFECT_0,
            SPELL_AURA_PROC_TRIGGER_SPELL);
    }

    Milliseconds _nextZap = 0ms;
};

// 138178 - Thunder Trap: twenty hits in ten seconds. A bot stays in them.
class spell_tot_thunder_trap : public SpellScript
{
    PrepareSpellScript(spell_tot_thunder_trap);

    void Spare(SpellEffIndex /*effIndex*/)
    {
        if (Unit* target = GetHitUnit())
            SetHitDamage(SpareBot(target, GetHitDamage(), 1));
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_tot_thunder_trap::Spare, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

void AddSC_throne_of_thunder_pinnacle_dc()
{
    RegisterToTCreatureAI(npc_tot_thunder_lord);
    RegisterToTCreatureAI(npc_tot_lightning_guardian);
    RegisterToTCreatureAI(npc_tot_thunder_trap);
    RegisterToTGameObjectAI(go_tot_displacement_pad);
    RegisterToTGameObjectAI(go_tot_ra_den_iris);
    RegisterSpellScript(spell_tot_conductive_shield);
    RegisterSpellScript(spell_tot_thunder_trap);
}
