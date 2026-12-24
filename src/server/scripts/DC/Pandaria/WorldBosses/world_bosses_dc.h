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
 * World bosses of Pandaria (map 870): ids, the common AI of the seven bosses and the small helpers their files share.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8 (src/server/scripts/Pandaria/boss_sha_of_anger.cpp, boss_galion.cpp and
 * TimelessIsle/ at 02665d9f). LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 * What the open world asks for, and where it is done (PandariaBossAI):
 *   - the hooks of our own world bosses (sWorldBossMgr): state for the boss bar, loot once per player and week
 *   - health for 25 players, raised by the number of players near up to 40 (HeadcountHealth)
 *   - loot and credit go to the group that did the most damage, not to whoever has touched the boss first
 *   - a leash, a check for players near, and no pull by somebody who only rides past
 *
 * The map is a continent with hundreds of players: nothing here walks over all players of the map.
 */

#ifndef DC_PANDARIA_WORLD_BOSSES_H
#define DC_PANDARIA_WORLD_BOSSES_H

#include "../pandaria_script_helpers.h"
#include "CellImpl.h"
#include "Chat.h"
#include "Containers.h"
#include "Creature.h"
#include "DC/CrossSystem/CrossSystemWorldBossMgr.h"
#include "EventMap.h"
#include "EventProcessor.h"
#include "GridNotifiers.h"
#include "GridNotifiersImpl.h"
#include "Group.h"
#include "Map.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "Position.h"
#include "ScriptedCreature.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "WorldSession.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <functional>
#include <limits>
#include <list>
#include <unordered_map>
#include <vector>

namespace DCPandariaWB
{
uint32 const MapPandaria = 870;

// MoP ids, but three: 60491 is held by an older custom creature of this server, 60579 by a creature of Kun-Lai, and the
// controller of the court is our own.
enum WorldBossCreatures : uint32
{
    NPC_SHA_OF_ANGER            = 2360491,      // MoP: 60491
    NPC_SHA_CLOUD               = 61523,
    NPC_SHA_IRE                 = 2360579,      // MoP: 60579

    NPC_GALLEON                 = 62346,
    NPC_SALYIN_SKIRMISHER       = 62350,
    NPC_SALYIN_WARMONGER        = 62351,
    NPC_CHIEF_SALYIS            = 62352,
    NPC_GALLEON_CANNON          = 62355,

    NPC_CELESTIAL_COURT         = 2373303,
    NPC_EMPEROR_SHAOHAO         = 73303,        // written by the Timeless Isle's own files
    NPC_CHI_JI                  = 71952,
    NPC_XUEN                    = 71953,
    NPC_NIUZAO                  = 71954,
    NPC_YU_LON                  = 71955,
    NPC_CHI_JI_FIRESTORM        = 71971,
    NPC_CHI_JI_BEACON           = 71978,
    NPC_CHI_JI_CHILD            = 71990,
    NPC_YU_LON_BLAZE            = 72016,
    NPC_YU_LON_WALL             = 72020,

    NPC_ORDOS                   = 72057,
    NPC_ORDOS_ANCIENT_FLAME     = 72059
};

enum WorldBossSharedSpells : uint32
{
    SPELL_BERSERK               = 47008
};

enum WorldBossActions
{
    ACTION_COURT_CALL           = 1             // the controller calls a Celestial into the middle of the court
};

enum WorldBossData
{
    DATA_COURT_CALLED           = 1             // GetData: this Celestial has been called and is not beaten yet
};

// True if dc_world_boss_schedule lets the Celestial fight today; without any row for the four all of them may.
bool IsCelestialScheduledToday(uint32 entry);

// True for a playerbot: it neither walks out of what a player walks out of nor gathers where it should.
inline bool IsBot(Unit const* unit)
{
    Player const* player = unit->ToPlayer();
    return player && player->GetSession() && player->GetSession()->IsBot();
}

// Players who take part: alive, no game master, in the object's phase and within the radius of it. Searches grid cells.
// The list is for the current call only.
inline std::vector<Player*> PlayersNear(WorldObject const* center, float radius)
{
    std::list<Player*> found;
    Acore::AnyPlayerInObjectRangeCheck check(center, radius, true, true);
    Acore::PlayerListSearcher<Acore::AnyPlayerInObjectRangeCheck> searcher(center, found, check);
    Cell::VisitObjects(center, searcher, radius);
    return std::vector<Player*>(found.begin(), found.end());
}

// Whoever only rides or levels past is no part of the fight: such a player is neither picked nor hit by a blow that
// covers the whole place. Everybody who has hit the boss or healed somebody is in combat.
//
// Random players near who are in combat, the boss's victim and those with a tank's talents last.
inline std::vector<Player*> PickVictims(Creature* source, float radius, std::size_t count)
{
    std::vector<Player*> players = PlayersNear(source, radius);
    std::erase_if(players, [](Player* player) { return player->IsCharmed() || !player->IsInCombat(); });
    Acore::Containers::RandomShuffle(players);
    std::stable_partition(players.begin(), players.end(), [source](Player* player)
    {
        return player != source->GetVictim() && !player->HasTankSpec();
    });
    if (players.size() > count)
        players.resize(count);

    return players;
}

inline Player* PickVictim(Creature* source, float radius)
{
    std::vector<Player*> const players = PickVictims(source, radius, 1);
    return players.empty() ? nullptr : players.front();
}

// The targets of a blow over the whole place: players, their pets and so on who are in combat with the boss.
inline void KeepFighters(std::list<WorldObject*>& targets, Unit const* boss)
{
    targets.remove_if([boss](WorldObject* target)
    {
        Unit* unit = target->ToUnit();
        return !unit || !unit->IsControlledByPlayer() || !unit->IsInCombatWith(boss);
    });
}

inline void RemoveAuraNear(WorldObject const* center, float radius, std::initializer_list<uint32> spells)
{
    std::list<Player*> players;
    Acore::AnyPlayerInObjectRangeCheck check(center, radius, false);
    Acore::PlayerListSearcher<Acore::AnyPlayerInObjectRangeCheck> searcher(center, players, check);
    Cell::VisitObjects(center, searcher, radius);
    for (Player* player : players)
        for (uint32 spellId : spells)
            player->RemoveAurasDueToSpell(spellId);
}

// Bots do not step out of a cone or a circle. What a player has to walk out of takes at most a part of a bot's health.
inline int32 SpareBot(Unit const* target, int32 damage, int32 maxHealthPct = 30)
{
    return IsBot(target) ? std::min<int32>(damage, int32(target->CountPctFromMaxHealth(maxHealthPct))) : damage;
}

// The point dist yards from the origin along the angle, on the origin's height.
inline Position PointFrom(Position const& origin, float dist, float angle)
{
    return Position(origin.GetPositionX() + dist * std::cos(angle), origin.GetPositionY() + dist * std::sin(angle),
        origin.GetPositionZ(), angle);
}

// Turns the unit on the client and on the server at once; cones read the server's angle.
inline void FaceNow(Unit* unit, float angle)
{
    unit->SetOrientation(angle);
    unit->SetFacingTo(angle);
}

// A cast straight ahead: the creature turns to its aim once and keeps the direction until the cast is over.
// UpdateVictim would turn it with its victim, so UpdateAI has to return while IsRunning says so.
class AimedCast
{
public:
    bool Start(Creature* caster, WorldObject const* target, uint32 spellId)
    {
        FaceNow(caster, caster->GetAngle(target));
        caster->SetTarget();
        _running = caster->CastSpell(caster, spellId, false) == SPELL_CAST_OK;
        if (!_running)
            Release(caster);

        return _running;
    }

    bool IsRunning(Creature* caster)
    {
        if (_running && !caster->HasUnitState(UNIT_STATE_CASTING))
        {
            _running = false;
            Release(caster);
        }

        return _running;
    }

private:
    static void Release(Creature* caster)
    {
        if (Unit* victim = caster->GetVictim())
            caster->SetTarget(victim->GetGUID());
    }

    bool _running = false;
};

// Keeps an aura on the target for the given time from now on: whoever stands in the area gets it again and again, and
// it runs out by itself once the area is gone.
inline void HoldAura(Unit* caster, Unit* target, uint32 spellId, Milliseconds time)
{
    Aura* aura = target->GetAura(spellId);
    if (!aura)
        aura = caster->AddAura(spellId, target);

    if (aura)
        aura->SetDuration(int32(time.count()));
}

// Calls the function on the unit every interval until it returns false. The event dies with the unit.
class PulseEvent : public BasicEvent
{
public:
    PulseEvent(Unit* owner, Milliseconds interval, std::function<bool(Unit*)>&& pulse) :
        _owner(owner), _interval(interval), _pulse(std::move(pulse)) { }

    bool Execute(uint64 /*time*/, uint32 /*diff*/) override
    {
        if (!_pulse(_owner))
            return true;

        _owner->m_Events.AddEventAtOffset(this, _interval);
        return false;
    }

private:
    Unit* _owner;
    Milliseconds _interval;
    std::function<bool(Unit*)> _pulse;
};

inline void Pulse(Unit* owner, Milliseconds interval, std::function<bool(Unit*)>&& pulse)
{
    owner->m_Events.AddEventAtOffset(new PulseEvent(owner, interval, std::move(pulse)), interval);
}

// A summon that is only a carrier of effects: nobody can pick or fight it, and it does not leave its place by itself.
class PropAI : public ScriptedAI
{
public:
    explicit PropAI(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
    }

    void AttackStart(Unit* /*who*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }
    void UpdateAI(uint32 /*diff*/) override { }
};

// Maximum health by the number of players near, as DCGiantIsles::HeadcountHealth does it for the bosses of the Giant
// Isles, with this tuning's own numbers: the health in creature_template is meant for WorldBossTuning::players (25 in
// Pandaria), more raise it up to 40. Only players in combat count, and in a fight it only goes up. The damage
// players must have done for the loot is scaled with it.
class HeadcountHealth
{
public:
    static constexpr uint32 MaxPlayers = 40;
    static constexpr float Radius = 100.0f;

    explicit HeadcountHealth(uint32 minPlayers) : _minPlayers(minPlayers) { }

    void OnEngage(Creature* me)
    {
        _headcount = 0;
        OnRecount(me);
    }

    void OnRecount(Creature* me)
    {
        std::vector<Player*> const present = PlayersNear(me, Radius);
        uint32 const fighters = uint32(std::count_if(present.begin(), present.end(),
            [](Player const* player) { return player->IsInCombat(); }));
        uint32 const players = std::clamp(fighters, _minPlayers, MaxPlayers);
        if (players <= _headcount)
            return;

        _headcount = players;

        // First pull, or something else has written the base since (respawn): what is there is the boss's own health
        if (!_scaled || !IsStillOurs(me))
        {
            _naturalBase = me->GetFlatModifierValue(UNIT_MOD_HEALTH, BASE_VALUE);
            _naturalCreateHealth = me->GetCreateHealth();
            _scaled = false;
        }

        if (_naturalBase < 1.0f || (!_scaled && players == _minPlayers))
            return;

        double const factor = double(players) / _minPlayers;
        double const cap = double(std::numeric_limits<int32>::max());
        Write(me, float(std::min(_naturalBase * factor, cap)), uint32(std::min(_naturalCreateHealth * factor, cap)));
        _appliedBase = me->GetFlatModifierValue(UNIT_MOD_HEALTH, BASE_VALUE);
        _scaled = true;
    }

    void Restore(Creature* me)
    {
        if (_scaled && IsStillOurs(me))
            Write(me, _naturalBase, _naturalCreateHealth);

        _scaled = false;
        _headcount = 0;
    }

private:
    [[nodiscard]] bool IsStillOurs(Creature* me) const
    {
        return std::fabs(me->GetFlatModifierValue(UNIT_MOD_HEALTH, BASE_VALUE) - _appliedBase)
            <= std::max(1.0f, std::fabs(_appliedBase) * 1e-5f);
    }

    static void Write(Creature* me, float base, uint32 createHealth)
    {
        uint32 const oldMax = me->GetMaxHealth();
        float const pct = oldMax ? me->GetHealthPct() : 100.0f;

        me->SetCreateHealth(createHealth);
        me->SetStatFlatModifier(UNIT_MOD_HEALTH, BASE_VALUE, base);
        me->UpdateMaxHealth();

        uint32 const newMax = me->GetMaxHealth();
        if (me->IsAlive() && newMax)
        {
            // llround, not lround: long is 32 bits on Windows
            long long const health = std::llround(double(newMax) * double(pct) / 100.0);
            me->SetHealth(uint32(std::clamp<long long>(health, 1, newMax)));
        }

        me->ScalePlayerDamageReq(oldMax, newMax);
    }

    uint32 const _minPlayers;
    float _naturalBase = 0.0f;
    uint32 _naturalCreateHealth = 0;
    float _appliedBase = 0.0f;
    uint32 _headcount = 0;
    bool _scaled = false;
};

struct WorldBossTuning
{
    float room;             // nobody alive this near: the fight is over
    float leash;            // from home; further out the boss goes back
    float pull;             // a player (no bot) this near to his body starts the fight; 0 = only an attack does
    uint32 players = 25;    // the health in creature_template is meant for so many; more raise it (HeadcountHealth)
};

// The part all seven bosses share. A boss's file fills in StartFight, RunEvent and, where needed, the other hooks.
class PandariaBossAI : public ScriptedAI
{
public:
    PandariaBossAI(Creature* creature, WorldBossTuning const& tuning) :
        ScriptedAI(creature), summons(creature), _tuning(tuning), _health(tuning.players) { }

    // ---- hooks of the bosses
    virtual void StartFight() { }
    virtual void ResetFight() { }
    virtual void EndFight(bool /*won*/) { }         // before the auras and summons are gone
    virtual void RunEvent(uint32 /*eventId*/) { }
    virtual void HealthBelow(uint8 /*pct*/) { }     // 75, 66, 50, 33 and 25, once per fight each
    virtual bool IsBusy(uint32 /*diff*/) { return false; }      // true: no events, no melee now
    virtual void UpdateIdle(uint32 /*diff*/) { }

    void Reset() override
    {
        events.Reset();
        summons.DespawnAll();
        aimed = AimedCast();
        _damage.clear();
        _belowIndex = 0;
        _checkIn = CheckInterval;
        _checks = 0;
        _health.Restore(me);
        ResetFight();
    }

    void JustRespawned() override
    {
        ScriptedAI::JustRespawned();
        sWorldBossMgr->OnBossSpawned(me);
    }

    void JustEngagedWith(Unit* who) override
    {
        sWorldBossMgr->OnBossEngaged(me, who);
        // After the hook: with DC.WorldBoss.Phase.OnEngage the count must see the phase of the fight
        _health.OnEngage(me);
        StartFight();
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        if (me->IsAlive() && !me->IsInEvadeMode())
            EndFight(false);

        ScriptedAI::EnterEvadeMode(why);
    }

    void JustReachedHome() override
    {
        ScriptedAI::JustReachedHome();
        sWorldBossMgr->RestoreBossPhase(me);
    }

    void JustDied(Unit* /*killer*/) override
    {
        events.Reset();
        EndFight(true);
        summons.DespawnAll();
        sWorldBossMgr->OnBossDied(me);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*mask*/) override
    {
        if (Player* player = attacker ? attacker->GetCharmerOrOwnerPlayerOrPlayerItself() : nullptr)
            _damage[player->GetGUID()] += std::min(damage, me->GetHealth());

        if (damage >= me->GetHealth())
            GiveToStrongestGroup();
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
    }

    void SummonedCreatureDespawn(Creature* summon) override
    {
        summons.Despawn(summon);
    }

    void MoveInLineOfSight(Unit* who) override
    {
        if (_tuning.pull > 0.0f && who->IsPlayer() && !IsBot(who) && me->IsWithinDistInMap(who, _tuning.pull))
            ScriptedAI::MoveInLineOfSight(who);
    }

    // Whoever stands far outside of the leash is no target: a boss cannot be shot from there alone.
    bool CanAIAttack(Unit const* target) const override
    {
        return target->GetExactDist2d(me->GetHomePosition()) <= _tuning.leash + ReachOutsideLeash;
    }

    void UpdateAI(uint32 diff) override
    {
        if (!me->IsInCombat())
            UpdateIdle(diff);

        events.Update(diff);
        if (aimed.IsRunning(me))
            return;

        if (!UpdateVictim() || !CheckFight(diff) || IsBusy(diff) || me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            RunEvent(eventId);
            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

protected:
    EventMap events;
    SummonList summons;
    AimedCast aimed;

private:
    static constexpr int32 CheckInterval = 1000;
    static constexpr uint32 ChecksPerRecount = 10;
    static constexpr float ReachOutsideLeash = 45.0f;

    bool CheckFight(uint32 diff)
    {
        _checkIn -= int32(diff);
        if (_checkIn > 0)
            return true;

        _checkIn = CheckInterval;
        if (me->GetExactDist2d(me->GetHomePosition()) > _tuning.leash)
        {
            EnterEvadeMode(EVADE_REASON_BOUNDARY);
            return false;
        }

        if (PlayersNear(me, _tuning.room).empty())
        {
            EnterEvadeMode(EVADE_REASON_NO_HOSTILES);
            return false;
        }

        if (++_checks % ChecksPerRecount == 0)
            _health.OnRecount(me);

        static constexpr std::array<uint8, 5> Steps = { 75, 66, 50, 33, 25 };
        while (_belowIndex < Steps.size() && me->HealthBelowPct(Steps[_belowIndex]))
        {
            uint8 const step = Steps[_belowIndex++];
            if (step == 75 || step == 50 || step == 25)
                sWorldBossMgr->OnBossHPUpdate(me, uint8(me->GetHealthPct()), step);

            HealthBelow(step);
        }

        return true;
    }

    // The core gives loot and credit to whoever touched the creature first. Several groups fight a world boss, and one
    // hit by somebody who then leaves must not take it from them: the group (or single player) with the most damage
    // gets it. Who is in which group is asked now, so a raid that filled up in the fight counts as one.
    void GiveToStrongestGroup()
    {
        struct Share
        {
            uint64 damage = 0;
            Player* member = nullptr;
        };

        std::unordered_map<ObjectGuid, Share> shares;
        for (auto const& [guid, damage] : _damage)
        {
            Player* player = ObjectAccessor::GetPlayer(*me, guid);
            if (!player)
                continue;

            Group const* group = player->GetGroup();
            Share& share = shares[group ? group->GetGUID() : guid];
            share.damage += damage;
            if (!share.member || (!share.member->IsAtLootRewardDistance(me) && player->IsAtLootRewardDistance(me)))
                share.member = player;
        }

        auto const best = std::max_element(shares.begin(), shares.end(), [](auto const& left, auto const& right)
        {
            return left.second.damage < right.second.damage;
        });

        if (best == shares.end())
            return;

        me->SetLootRecipient(nullptr);
        me->SetLootRecipient(best->second.member);
    }

    WorldBossTuning const _tuning;
    HeadcountHealth _health;
    std::unordered_map<ObjectGuid, uint64> _damage;     // by player
    std::size_t _belowIndex = 0;
    int32 _checkIn = CheckInterval;
    uint32 _checks = 0;
};
}

#endif // DC_PANDARIA_WORLD_BOSSES_H
