/*
 * Dark Chaos - the guids of the creatures and objects of one map (MapGuidGenerator.h)
 */

#include "MapGuidGenerator.h"
#include "Errors.h"
#include "Log.h"
#include <algorithm>
#include <utility>

MapGuidGenerator::MapGuidGenerator(HighGuid high, ObjectGuid::LowType first, ObjectGuid::LowType last,
    UsedCounters getUsedCounters) : ObjectGuidGeneratorBase(first), _high(high), _first(first), _last(last),
    _getUsedCounters(std::move(getUsedCounters))
{
    ASSERT(first <= last && last < ObjectGuid::GetMaxCounter(high));
}

ObjectGuid::LowType MapGuidGenerator::Generate(uint16 realmId)
{
    ObjectGuid::LowType clusterGuid = 0;
    if (GetClusterGuid(_high, realmId, clusterGuid))
        return clusterGuid;

    // Only the thread of the map gets here, or the world thread while no map is updated.
    ObjectGuid::LowType next = SkipUsed(_nextGuid.load(std::memory_order_relaxed));
    if (next > _last)
    {
        StartOver();
        next = SkipUsed(_first);
        if (next > _last)
            HandleCounterOverflow(_high); // everything is in use
    }

    _nextGuid.store(next + 1, std::memory_order_relaxed);
    return next;
}

ObjectGuid::LowType MapGuidGenerator::SkipUsed(ObjectGuid::LowType next)
{
    for (; _nextUsed < _used.size() && _used[_nextUsed] == next; ++_nextUsed)
        ++next;

    return next;
}

void MapGuidGenerator::StartOver()
{
    ++_rounds;
    _nextUsed = 0;
    _used = _getUsedCounters();
    std::erase_if(_used, [this](ObjectGuid::LowType counter) { return counter < _first || counter > _last; });
    std::ranges::sort(_used);
    _used.erase(std::unique(_used.begin(), _used.end()), _used.end());
    LOG_INFO("dc.layers", "The guids of type {} start again at {}, {} are still in use.",
        ObjectGuid::GetTypeName(_high), _first, _used.size());
}

float MapGuidGenerator::GetUse() const
{
    return float(GetNextAfterMaxUsed() - _first) / (float(_last - _first) + 1.0f);
}
