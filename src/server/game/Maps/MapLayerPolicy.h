/*
 * Dark Chaos - the rules for the layers of a continent (MapLayer.h) as functions without a world
 *
 * How many layers a crowd needs, which one a player gets and who makes room. MapLayerMgr counts, waits and moves.
 * Layers count from 0 here.
 */

#ifndef DC_MAP_LAYER_POLICY_H
#define DC_MAP_LAYER_POLICY_H

#include "Define.h"
#include "Duration.h"
#include <map>
#include <string>
#include <string_view>
#include <vector>

namespace DarkChaos::MapLayer
{
    // Who is on a layer. Bots never push a player into another layer, so the two are counted apart.
    struct Population
    {
        uint32 realPlayers = 0;
        uint32 bots = 0;

        [[nodiscard]] constexpr uint32 All() const { return realPlayers + bots; }
    };

    struct Limits
    {
        uint32 openAt = 1300;       // more on each layer for a while: one more layer
        uint32 hardMax = 1500;      // as many on each layer: one more at once
        uint32 realPlayers = 1200;  // so many real players a layer takes before the next one gets some
        uint32 target = 900;        // the last layer closes when this many on each of the others are enough for all
    };

    // The limits of a map that got a layer because it was slow with slowShare players on each: so many are too many,
    // whatever the settings say. 0 changes nothing.
    [[nodiscard]] constexpr Limits LowerTarget(Limits limits, uint32 slowShare)
    {
        uint32 const target = slowShare - slowShare / 5;
        if (target && target < limits.target)
            limits.target = target;

        return limits;
    }

    // Whether a map is slow because of its own players. Gets the mean update times of every minute in ms.
    class AC_GAME_API SlowWatch
    {
    public:
        // tick: the slowest layer of the map, slowest: of all maps, others: of all other maps together
        void AddMinute(float tick, float slowest, float others, float limit);
        void Reset() { _minutes = 0; }

        // In a row
        [[nodiscard]] uint32 GetSlowMinutes() const { return _minutes; }

    private:
        uint32 _minutes = 0;
        float _usualOthers = 0.0f;
    };

    enum class Change : uint8
    {
        None,
        Open,       // when it lasts
        OpenNow,
        Close       // when it lasts
    };

    // What the numbers ask for. layers holds the active ones.
    [[nodiscard]] AC_GAME_API Change GetWantedChange(std::vector<Population> const& layers, uint32 maxLayers,
        Limits const& limits);

    // The emptiest layer, the lower one of two equal ones. except is left out when there is another one.
    [[nodiscard]] AC_GAME_API uint32 ChooseForBot(std::vector<uint32> const& players, uint32 except = uint32(-1));

    // The first layer with room for a real player, or the one with the fewest of them. Real players share a layer up
    // to their limit, but not beyond an even share of all: bots can make room for them, they stay where they are.
    [[nodiscard]] AC_GAME_API uint32 ChooseForRealPlayer(std::vector<Population> const& layers, Limits const& limits);

    // An even share. Bots leave a layer with more, so every one has the same load and the same respawn rates.
    [[nodiscard]] AC_GAME_API uint32 GetGoal(uint32 allPlayers, uint32 activeLayers);

    // Bots begin to leave a layer above this, not at the goal: otherwise every arrival would move somebody.
    [[nodiscard]] constexpr uint32 GetStartOfMoves(uint32 goal) { return goal + (goal > 200 ? goal / 20 : 10); }

    // Whether two layers are more alike after so many players have gone from the fuller one to the other. A large group
    // could go to and fro for ever otherwise.
    [[nodiscard]] constexpr bool MakesEven(uint32 from, uint32 to, uint32 players) { return to + players < from; }

    struct Member
    {
        uint32 layer = 0;
        bool isRealPlayer = false;
        bool isLeader = false;
    };

    // The layer of a group: where most of its real players are, the leader's when two are equal. A group of bots
    // follows its leader. members are those on this map, at least one.
    [[nodiscard]] AC_GAME_API uint32 ChooseGroupLayer(std::vector<Member> const& members);

    // So long a player waits before the next change to a group after hops changes in a row. The steps are minutes.
    [[nodiscard]] AC_GAME_API Minutes GetHopWait(std::vector<uint32> const& steps, uint32 hops);

    // count of candidates picked at even distances: from a list sorted by zone, every zone gives its share.
    [[nodiscard]] AC_GAME_API std::vector<std::size_t> PickEvenly(std::size_t candidates, std::size_t count);

    // "752:150:120" = map 752 opens a layer above 150 players and leaves 120 on a full one. hardMax goes along. A part
    // that cannot be read is left out and added to errors.
    [[nodiscard]] AC_GAME_API std::map<uint32, Limits> ParseLimits(std::string_view text, Limits const& defaults,
        std::string& errors);

    // "1,2,5,10"
    [[nodiscard]] AC_GAME_API std::vector<uint32> ParseNumbers(std::string_view text, std::string& errors);
}

#endif
