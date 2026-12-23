/*
 * The Brawler's Guild in Brawl'gar Arena (map 1043): shared declarations.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/World/BrawlersGuild/ at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 * One fight at a time. BrawlArena owns the list of the waiting players and the running fight; BrawlerAI is the base of
 * everybody who fights, HazardAI the base of fires, mines, twisters and orbs. Nothing here keeps a pointer to a player
 * or a creature from one tick to the next.
 */

#ifndef DC_PANDARIA_BRAWLERS_GUILD_H
#define DC_PANDARIA_BRAWLERS_GUILD_H

#include "Creature.h"
#include "Duration.h"
#include "ObjectGuid.h"
#include "Position.h"
#include "ScriptedCreature.h"
#include "TaskScheduler.h"
#include <array>
#include <deque>
#include <mutex>
#include <vector>

class Map;
class Player;

namespace DCPandaria::BrawlersGuild
{
constexpr uint32 MapBrawlgarArena       = 1043;
constexpr uint8 MinimumLevel            = 230;
constexpr uint8 FightsPerRank           = 4;
constexpr uint8 RankCount               = 7;
constexpr uint8 OpponentCount           = FightsPerRank * RankCount;
constexpr uint8 MaxCreaturesPerOpponent = 5;

// The floor of the ring is 86.78 high, 86.38 in its two shallow basins
Position const BossPosition    = { 2030.84f, -4734.90f, 86.80f, 4.72f };
Position const FighterPosition = { 2031.75f, -4763.80f, 86.45f, 1.56f };
Position const ArenaCenter     = { 2031.12f, -4753.29f, 86.80f, 0.00f };

enum BrawlActions
{
    ACTION_START_FIGHT          = 1,
    ACTION_STOP_FIGHT,
    ACTION_PARTNER_DOWN,
    ACTION_TWISTER_CAUGHT,
    ACTION_FLAME_WALL_TOUCHED
};

enum SharedSpells
{
    // The brawler casts it on himself, so it is not found by its caster when the fight is over
    SPELL_STRANGE_FEELING       = 134851
};

enum class SpellTarget : uint8
{
    Self,
    Brawler
};

struct Opponent
{
    char const* name;
    std::array<uint32, MaxCreaturesPerOpponent> creatures;
};

// Places on the floor of the arena
bool IsOnFloor(Position const& position, float margin = 0.0f);
bool IsInDitch(Position const& position);
Position ClampToFloor(float x, float y);
Position GetRandomPoint();
Position GetRandomPointNear(Position const& center, float minDistance, float maxDistance);
Position GetPointAround(Position const& center, float angle, float distance);
Position GetWallPoint(Position const& from, float angle);

// Whoever brought a creature into the ring, if they are still there
Creature* GetSummonerOf(Creature const* creature);

class BrawlArena
{
public:
    static BrawlArena& Instance();

    // The map's update, and players who come and go
    void Update(Map* map, uint32 diff);
    void PlayerEnters(Player* player);
    void PlayerLeaves(Player* player);

    // The list
    bool SignUp(Player const* player, uint8 opponent);
    void SignOff(ObjectGuid player);
    uint32 GetPlace(ObjectGuid player) const;
    bool IsFighter(ObjectGuid player) const;

    // The running fight
    Player* GetFighter(WorldObject const* source) const;
    Creature* Summon(Creature* summoner, uint32 entry, Position const& position, Milliseconds duration = 0ms);
    void CreatureDied(Creature* creature);
    void SetAnnouncer(ObjectGuid announcer);

private:
    enum class Phase : uint8
    {
        Idle,
        Intro,
        Fight,
        Aftermath
    };

    enum class Outcome : uint8
    {
        Won,
        Lost,
        OutOfTime,
        Aborted
    };

    struct Waiting
    {
        ObjectGuid player;
        uint8 opponent = 0;
        Seconds lastSeen = 0s;
    };

    struct Boss
    {
        ObjectGuid guid;
        bool beaten = false;
    };

    void CallNext(Map* map);
    void Begin(Player* fighter, uint8 opponent);
    void UpdateIntro(Map* map, uint32 diff);
    void SpawnOpponent(Map* map);
    void UpdateFight(Map* map, uint32 diff);
    void Finish(Map* map, Player* fighter, Outcome outcome);
    void CleanUp(Map* map);
    void LookAround(Map* map);
    void RemoveFightAuras(Player* player) const;
    void Announce(Map* map, uint8 textGroup, Player const* fighter) const;
    void TellFighter(Map* map, Player* fighter, std::string_view text) const;

    mutable std::recursive_mutex _lock;
    std::deque<Waiting> _list;
    std::vector<Boss> _bosses;
    GuidSet _creatures;                 // all of the fight, the opponents too
    ObjectGuid _fighter;
    ObjectGuid _announcer;
    Milliseconds _timer = 0ms;          // what is left of the phase
    Milliseconds _lookAround = 0ms;
    Phase _phase = Phase::Idle;
    uint8 _opponent = 0;
    bool _opponentAnnounced = false;
};

// Everybody who fights the brawler. The opponents of a fight wait for the arena's word, their helpers begin by
// themselves. Only the brawler and what belongs to the brawler can hurt them or be attacked by them.
class BrawlerAI : public ScriptedAI
{
public:
    explicit BrawlerAI(Creature* creature, bool isHelper = false);

    void DoAction(int32 action) override;
    void AttackStart(Unit* target) override;
    bool CanAIAttack(Unit const* target) const override;
    void MoveInLineOfSight(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }
    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType type, SpellSchoolMask school) override;
    void JustDied(Unit* killer) override;
    void UpdateAI(uint32 diff) override;

protected:
    virtual void FightStarted() { }

    bool IsFighting() const { return _isFighting && me->IsAlive(); }
    bool IsChanneling(uint32 spellId) const;
    Player* GetFighter() const;
    Creature* Summon(uint32 entry, Position const& position, Milliseconds duration = 0ms);

    // How many creatures of this kind are alive in the ring
    uint32 CountAlive(uint32 entry) const;

    // Casts a spell again and again. One that cannot be cast is tried again a second later. `basePoints` takes the
    // place of the number of the spell's first effect.
    void ScheduleSpell(uint32 spellId, SpellTarget target, Milliseconds firstMin, Milliseconds firstMax,
        Milliseconds nextMin, Milliseconds nextMax, int32 basePoints = 0);

    // Looks at the brawler and then neither turns nor walks nor strikes
    void HoldStill(Milliseconds duration);
    void HoldStillUntilReleased();
    void Release();

    // Never leaves the place
    void SetStationary();
    void SetWithoutMelee() { _hasMelee = false; }

    // `scheduler` waits while a spell is cast or the fighter stands still, `background` does not
    TaskScheduler background;

private:
    Milliseconds _hold = 0ms;
    Milliseconds _startsIn = 700ms;     // helpers only
    bool _isHelper;
    bool _isFighting = false;
    bool _hasMelee = true;
};

// Fires, twisters, mines and orbs: nobody can attack them, they do something to the brawler who touches them.
class HazardAI : public ScriptedAI
{
public:
    HazardAI(Creature* creature, float reach);

    void AttackStart(Unit* /*target*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }
    void UpdateAI(uint32 diff) override;

protected:
    virtual void Touched(Player* /*fighter*/) { }

    // Harmless for this time
    void Rest(Milliseconds duration) { _rest = duration; }

    Player* GetFighter() const;

private:
    Milliseconds _rest = 200ms;
    float _reach;
};
}

#endif
