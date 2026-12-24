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
 * World bosses of the Broken Isles (map 1220, level 255): ids and the parts the eleven fights share.
 *
 * The bosses use the AI of Pandaria's world bosses (../../Pandaria/WorldBosses/world_bosses_dc.h): one loot per player
 * and week, health by the number of players, loot for the group with the most damage, a leash. What is added here:
 *   - the bosses stand in zones where players of 230 to 252 level. A boss is neutral until somebody attacks it, and no
 *     blow reaches a player who does not fight it, not even one who fights a creature of the zone next to it;
 *   - its health in creature_template is meant for 10 players, more raise it up to 40;
 *   - Legion's area triggers do not exist here. One that lies still is a persistent area of the spell itself; one that
 *     moves or does something special is an invisible creature that wears the look and watches who stands in it
 *     (AreaAI);
 *   - Legion paints a ring on the ground where something is about to land. Here a helper wears it (MarkAt, StrikeAt).
 *
 * Who stands in the world is decided by game events (world_bosses_broken_isles_dc.cpp): two of the eleven each week.
 */

#ifndef DC_BROKEN_ISLES_WORLD_BOSSES_H
#define DC_BROKEN_ISLES_WORLD_BOSSES_H

#include "../../Pandaria/WorldBosses/world_bosses_dc.h"
#include "SharedDefines.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "TemporarySummon.h"

namespace DCLegionWB
{
using namespace DCPandariaWB;

uint32 const MapBrokenIsles = 1220;

enum LegionBossCreatures : uint32
{
    NPC_GROUND_MARK             = 8600002,      // ours: the ring that shows where a blow will land

    NPC_LEVANTUS                = 108829,
    NPC_LEVANTUS_GUST           = 109211,

    NPC_CALAMIR                 = 109331,
    NPC_CALAMIR_FLAMES          = 109456,
    NPC_CALAMIR_PULSE           = 8600001,      // ours: Legion's pulses are area triggers without a creature

    NPC_WITHERED_JIM            = 102075,
    NPC_WITHERED_JIM_CLONE      = 112350,
    NPC_JIM_RESONANCE           = 112313,
    NPC_JIM_NIGHTSTABLE         = 112342,

    NPC_HUMONGRIS               = 108879,
    NPC_PADAWSEN                = 108880,

    NPC_SHARTHOS                = 108678,
    NPC_SHARTHOS_BURNING_EARTH  = 8600003,      // ours, as the pulses

    NPC_FLOTSAM                 = 99929,
    NPC_FLOTSAM_JETSAM          = 110772,
    NPC_FLOTSAM_MURLOC          = 112128,

    NPC_DRUGON                  = 110378,
    NPC_DRUGON_AVALANCHE        = 110452,

    NPC_NITHOGG                 = 107023,
    NPC_NITHOGG_STORM           = 107338,
    NPC_NITHOGG_ORB             = 107353,

    NPC_CAPTAIN_HRING           = 106981,
    NPC_REAVER_JDORN            = 106982,
    NPC_SOULTRAPPER_MEVRA       = 106984,
    NPC_CURSED_CREWMAN          = 107569,

    NPC_ANA_MOUZ                = 109943,
    NPC_ANA_MOUZ_IMP            = 109948,

    NPC_NAZAK                   = 110321,
    NPC_NAZAK_WEB               = 110578,
    NPC_NAZAK_RUBBLE            = 110417
};

// ---- who fights whom

// The boss a summoned helper belongs to, also through another helper; for the boss itself the boss.
inline Creature* BossOf(Unit* unit)
{
    Creature* creature = unit ? unit->ToCreature() : nullptr;
    while (creature)
    {
        TempSummon const* summon = creature->ToTempSummon();
        Creature* summoner = summon ? summon->GetSummonerCreatureBase() : nullptr;
        if (!summoner)
            break;

        creature = summoner;
    }

    return creature;
}

inline bool Fights(Unit const* unit, Unit const* boss)
{
    return unit->IsControlledByPlayer() && unit->IsInCombatWith(boss);
}

// The players who fight the boss, within the radius of the center. For the current call only.
inline std::vector<Player*> FightersNear(WorldObject const* center, Creature const* boss, float radius)
{
    std::vector<Player*> players = PlayersNear(center, radius);
    std::erase_if(players, [boss](Player* player) { return player->IsCharmed() || !player->IsInCombatWith(boss); });
    return players;
}

// Some of them by chance, the boss's victim and those with a tank's talents last.
inline std::vector<Player*> PickFighters(Creature const* boss, float radius, std::size_t count)
{
    std::vector<Player*> players = FightersNear(boss, boss, radius);
    Acore::Containers::RandomShuffle(players);
    std::stable_partition(players.begin(), players.end(), [boss](Player* player)
    {
        return player != boss->GetVictim() && !player->HasTankSpec();
    });
    if (players.size() > count)
        players.resize(count);

    return players;
}

inline Player* PickFighter(Creature const* boss, float radius)
{
    std::vector<Player*> const players = PickFighters(boss, radius, 1);
    return players.empty() ? nullptr : players.front();
}

// ---- places

// In a straight lane from the origin along the angle, so long and so wide to either side.
inline bool IsInLane(Position const& origin, float angle, Position const& point, float length, float halfWidth)
{
    float const dx = point.GetPositionX() - origin.GetPositionX();
    float const dy = point.GetPositionY() - origin.GetPositionY();
    float const ahead = dx * std::cos(angle) + dy * std::sin(angle);
    float const aside = dy * std::cos(angle) - dx * std::sin(angle);
    return ahead >= 0.0f && ahead <= length && std::fabs(aside) <= halfWidth;
}

// A point on the ground so far from the object, not behind a wall.
inline Position GroundPoint(WorldObject* object, float dist, float angle)
{
    return object->GetFirstCollisionPosition(dist, angle - object->GetOrientation());
}

// Summons a helper that goes by itself after the time, at the latest.
inline Creature* SummonHelper(Creature* boss, uint32 entry, Position const& where, Milliseconds time)
{
    return boss->SummonCreature(entry, where, TEMPSUMMON_TIMED_DESPAWN, uint32(time.count()));
}

// A cast at a place on the ground, without cast time.
inline void CastAt(Unit* caster, Position const& where, uint32 spellId)
{
    caster->CastSpell(where.GetPositionX(), where.GetPositionY(), where.GetPositionZ(), spellId, true);
}

// How long something thrown at that speed (yards in a second) is in the air.
inline Milliseconds FlightTime(WorldObject const* from, Position const& where, float speed)
{
    return Milliseconds(uint32(from->GetExactDist(&where) / speed * IN_MILLISECONDS));
}

// Calls the function once after the time, if the boss still fights then. It dies with the boss.
inline void LaterInFight(Creature* boss, Milliseconds time, std::function<void(Creature*)>&& action)
{
    Pulse(boss, time, [action = std::move(action)](Unit* unit)
    {
        Creature* creature = unit->ToCreature();
        if (creature && creature->IsAlive() && creature->IsInCombat())
            action(creature);

        return false;
    });
}

// The rings are 4.8 yards wide at size 1.
inline void FitRing(Creature* ring, float radius)
{
    ring->SetObjectScale(radius / 4.8f);
}

// The ring of the look on the ground for the time.
inline void MarkAt(Creature* boss, Position const& where, float radius, Milliseconds time, uint32 look)
{
    if (Creature* mark = SummonHelper(boss, NPC_GROUND_MARK, where, time))
    {
        FitRing(mark, radius);
        mark->CastSpell(mark, look, true);
    }
}

// The same, and then the blow on the place.
inline void StrikeAt(Creature* boss, Position const& where, float radius, Milliseconds delay, uint32 look, uint32 spell)
{
    MarkAt(boss, where, radius, delay, look);
    LaterInFight(boss, delay, [where, spell](Creature* caster) { CastAt(caster, where, spell); });
}

// Of a burning a bot loses only a little of its health with each beat.
inline void SpareBotBurning(Player const* player, uint32 spellId, int32 botPct)
{
    if (!IsBot(player))
        return;

    int32 const most = int32(player->CountPctFromMaxHealth(botPct));
    for (uint8 i = 0; i < MAX_SPELL_EFFECTS; ++i)
        if (AuraEffect* effect = player->GetAuraEffect(spellId, i))
            if (effect->GetAuraType() == SPELL_AURA_PERIODIC_DAMAGE && effect->GetAmount() > most)
                effect->SetAmount(most);
}

// Keeps a burning on a player who stands in an area (HoldAura).
inline void HoldBurning(Unit* caster, Player* player, uint32 spellId, Milliseconds time, int32 botPct = 4)
{
    bool const isNew = !player->HasAura(spellId);
    HoldAura(caster, player, spellId, time);
    if (isNew)
        SpareBotBurning(player, spellId, botPct);
}

inline float RandomAngle()
{
    return frand(0.0f, 2.0f * float(M_PI));
}

// ---- the bosses

class LegionBossAI : public PandariaBossAI
{
public:
    static constexpr int32 BerserkTime = 15 * MINUTE * IN_MILLISECONDS;
    static constexpr uint32 Players = 10;

    explicit LegionBossAI(Creature* creature, float leash = 60.0f) :
        PandariaBossAI(creature, { 100.0f, leash, 0.0f, Players }) { }

    virtual void StartBoss() { }
    virtual void ResetBoss() { }

    void StartFight() override
    {
        me->SetFaction(FACTION_MONSTER);
        _berserkIn = BerserkTime;
        StartBoss();
    }

    void ResetFight() override
    {
        me->RestoreFaction();
        _berserkIn = 0;
        ResetBoss();
    }

    void UpdateAI(uint32 diff) override
    {
        if (_berserkIn > 0 && me->IsInCombat())
        {
            _berserkIn -= int32(diff);
            if (_berserkIn <= 0)
                DoCastSelf(SPELL_BERSERK, true);
        }

        PandariaBossAI::UpdateAI(diff);
    }

private:
    int32 _berserkIn = 0;
};

// An area of Legion as an invisible creature: it wears the area's look and asks at every interval who stands in it. It
// ends with its boss's fight.
class AreaAI : public PropAI
{
public:
    AreaAI(Creature* creature, uint32 look, float radius, Milliseconds interval) :
        PropAI(creature), _look(look), _radius(radius), _interval(int32(interval.count())), _next(_interval) { }

    // each player who fights the boss and stands in the area, at every interval
    virtual void Touch(Player* /*player*/, Creature* /*boss*/) { }
    // after the players
    virtual void Tick(Creature* /*boss*/) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        if (_look)
            DoCastSelf(_look, true);
    }

    void UpdateAI(uint32 diff) override
    {
        _next -= int32(diff);
        if (_next > 0)
            return;

        _next = _interval;
        Creature* boss = BossOf(me);
        if (!boss || boss == me || !boss->IsAlive() || !boss->IsInCombat())
        {
            me->DespawnOrUnsummon();
            return;
        }

        for (Player* player : FightersNear(me, boss, _radius))
            if (me->GetExactDist2d(player) <= _radius)
                Touch(player, boss);

        Tick(boss);
    }

protected:
    float Radius() const { return _radius; }
    void SetRadius(float radius) { _radius = radius; }
    void SetInterval(Milliseconds interval) { _interval = _next = int32(interval.count()); }

private:
    uint32 const _look;
    float _radius;
    int32 _interval;
    int32 _next;
};

// A summoned enemy that fights at its boss's side: only against those who fight the boss, and not longer than the boss.
class BossAddAI : public ScriptedAI
{
public:
    static constexpr float SearchRange = 60.0f;

    explicit BossAddAI(Creature* creature) : ScriptedAI(creature) { }

    virtual void StartAdd(Creature* /*boss*/) { }
    virtual void RunEvent(uint32 /*eventId*/, Creature* /*boss*/) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        Creature* boss = BossOf(me);
        if (!boss || boss == me)
            return;

        // one that does not fight itself is an enemy all the same: bots only strike what is in combat with them
        if (!FindVictim())
            for (Player* player : FightersNear(boss, boss, SearchRange))
                me->GetThreatMgr().AddThreat(player, 1.0f);

        StartAdd(boss);
    }

    void MoveInLineOfSight(Unit* /*who*/) override { }

    bool CanAIAttack(Unit const* target) const override
    {
        Creature const* boss = BossOf(me);
        return !boss || boss == me || Fights(target, boss);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override
    {
        if (!FindVictim())
            me->DespawnOrUnsummon();
    }

    void UpdateAI(uint32 diff) override
    {
        Creature* boss = BossOf(me);
        if (!boss || boss == me || !boss->IsAlive() || !boss->IsInCombat())
        {
            me->DespawnOrUnsummon();
            return;
        }

        events.Update(diff);
        if (me->HasReactState(REACT_AGGRESSIVE) && !UpdateVictim())
            return;

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            RunEvent(eventId, boss);
            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

protected:
    EventMap events;

private:
    bool FindVictim()
    {
        Creature* boss = BossOf(me);
        Player* player = boss && boss != me && boss->IsAlive() ? PickFighter(boss, SearchRange) : nullptr;
        if (!player || !me->HasReactState(REACT_AGGRESSIVE))
            return false;

        AttackStart(player);
        return true;
    }
};
}

#endif // DC_BROKEN_ISLES_WORLD_BOSSES_H
