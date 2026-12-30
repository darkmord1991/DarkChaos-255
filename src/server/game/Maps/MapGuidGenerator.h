/*
 * Dark Chaos - the guids of the creatures and objects of one map
 *
 * A guid with an entry has only 24 bits for its counter. The stock generator stops the server when they are used up,
 * which takes a map with 1,400 bots about four days, and a layer has only a quarter of them (MapLayer.h). This one
 * starts again at the beginning of its range and leaves out the counters that are still in use.
 */

#ifndef DC_MAP_GUID_GENERATOR_H
#define DC_MAP_GUID_GENERATOR_H

#include "ObjectGuid.h"
#include <cstddef>
#include <functional>
#include <vector>

class AC_GAME_API MapGuidGenerator : public ObjectGuidGeneratorBase
{
public:
    // The counters in use on the map, in any order
    using UsedCounters = std::function<std::vector<ObjectGuid::LowType>()>;

    // Hands out first to last, both included.
    MapGuidGenerator(HighGuid high, ObjectGuid::LowType first, ObjectGuid::LowType last, UsedCounters getUsedCounters);

    ObjectGuid::LowType Generate(uint16 realmId = DEFAULT_NON_CROSSREALM_REALM_ID) override;

    // How often the range was used up
    [[nodiscard]] uint32 GetRounds() const { return _rounds; }

    // The share of the range that this round has used, 0 to 1
    [[nodiscard]] float GetUse() const;

private:
    // The first counter from this one on that is not in use. May lie behind the end of the range.
    ObjectGuid::LowType SkipUsed(ObjectGuid::LowType next);

    void StartOver();

    HighGuid _high;
    ObjectGuid::LowType _first;
    ObjectGuid::LowType _last;
    UsedCounters _getUsedCounters;
    std::vector<ObjectGuid::LowType> _used; // in use when this round began, sorted
    std::size_t _nextUsed = 0;              // the first of them that this round has not passed
    uint32 _rounds = 0;
};

#endif
