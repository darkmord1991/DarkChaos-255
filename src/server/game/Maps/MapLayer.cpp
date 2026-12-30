/*
 * Dark Chaos - a continent that exists several times (MapLayer.h), and the parts of Map that only layers use
 */

#include "MapLayer.h"
#include "Cell.h"
#include "Corpse.h"
#include "Creature.h"
#include "DynamicObject.h"
#include "GameObject.h"
#include "GridDefines.h"
#include "Map.h"
#include "MapGuidGenerator.h"
#include "MapLayerMgr.h"
#include "ObjectGuid.h"
#include "Optional.h"
#include "StringConvert.h"
#include "StringFormat.h"
#include "Tokenize.h"
#include "TypeContainerVisitor.h"
#include <algorithm>

namespace
{
    std::string_view WithoutSpaces(std::string_view text)
    {
        constexpr std::string_view SPACES = " \t";
        std::size_t const first = text.find_first_not_of(SPACES);
        if (first == std::string_view::npos)
            return {};

        return text.substr(first, text.find_last_not_of(SPACES) - first + 1);
    }

    template<class Action>
    void ForGridsAround(Position const& center, Action&& action)
    {
        CellArea const area = Cell::CalculateCellArea(center.GetPositionX(), center.GetPositionY(),
            MAX_VISIBILITY_DISTANCE);
        uint32 const lastX = area.high_bound.x_coord / MAX_NUMBER_OF_CELLS;
        uint32 const lastY = area.high_bound.y_coord / MAX_NUMBER_OF_CELLS;
        for (uint32 x = area.low_bound.x_coord / MAX_NUMBER_OF_CELLS; x <= lastX; ++x)
            for (uint32 y = area.low_bound.y_coord / MAX_NUMBER_OF_CELLS; y <= lastY; ++y)
                action(GridCoord(x, y));
    }

    // The counters of the objects of one map whose guid comes from the same generator as a guid of this type.
    // Creatures, vehicles and pets are kept in one list; that a counter is left out for the wrong one costs nothing.
    struct UsedCounterCollector
    {
        HighGuid high;
        std::vector<ObjectGuid::LowType> counters;

        void Visit(MapStoredObjectsOf<Creature>& objects)
        {
            Collect(objects, high == HighGuid::Unit || high == HighGuid::Vehicle || high == HighGuid::Pet);
        }

        void Visit(MapStoredObjectsOf<GameObject>& objects)
        {
            Collect(objects, high == HighGuid::GameObject || high == HighGuid::Transport);
        }

        void Visit(MapStoredObjectsOf<DynamicObject>& objects) { Collect(objects, high == HighGuid::DynamicObject); }
        void Visit(MapStoredObjectsOf<Corpse>& objects) { Collect(objects, high == HighGuid::Corpse); }

        template<class T>
        void Collect(MapStoredObjectsOf<T> const& objects, bool isWanted)
        {
            if (!isWanted)
                return;

            counters.reserve(counters.size() + objects.size());
            for (auto const& [guid, object] : objects)
                counters.push_back(guid.GetCounter());
        }
    };
}

std::map<uint32, uint32> DarkChaos::MapLayer::ParseMaps(std::string_view text, std::string& errors)
{
    std::map<uint32, uint32> maps;
    for (std::string_view part : Acore::Tokenize(text, ',', false))
    {
        part = WithoutSpaces(part);
        if (part.empty())
            continue;

        Optional<uint32> mapId;
        Optional<uint32> layers;
        if (std::size_t const colon = part.find(':'); colon != std::string_view::npos)
        {
            mapId = Acore::StringTo<uint32>(WithoutSpaces(part.substr(0, colon)));
            layers = Acore::StringTo<uint32>(WithoutSpaces(part.substr(colon + 1)));
        }

        if (!mapId || !layers || !*layers || *layers > MAX_LAYERS || !maps.emplace(*mapId, *layers).second)
            errors.append(errors.empty() ? "" : ", ").append(part);
    }

    return maps;
}

std::string DarkChaos::MapLayer::Name(uint32 mapId, uint32 instanceId)
{
    if (instanceId && !IsLayerId(instanceId))
        return Acore::StringFormat("{}:{}", mapId, instanceId);

    // A map without layers keeps its plain number
    if (!instanceId && sMapLayerMgr->GetMaxLayers(mapId) == 1)
        return Acore::StringFormat("{}", mapId);

    return Acore::StringFormat("{}#{}", mapId, ToLayer(instanceId) + 1);
}

std::string DarkChaos::MapLayer::Name(Map const* map)
{
    return map ? Name(map->GetId(), map->GetInstanceId()) : "no map";
}

DarkChaos::MapLayer::Population Map::GetPopulation() const
{
    // A real player is counted a moment later than the player list grows.
    uint32 const all = m_mapRefMgr.getSize();
    uint32 const realPlayers = std::min(GetRealPlayerCount(), all);
    return { .realPlayers = realPlayers, .bots = all - realPlayers };
}

void Map::CreateAllGrids()
{
    for (uint32 x = 0; x < MAX_NUMBER_OF_GRIDS; ++x)
        for (uint32 y = 0; y < MAX_NUMBER_OF_GRIDS; ++y)
            EnsureGridCreated(GridCoord(x, y));
}

bool Map::AreGridsLoadedAround(Position const& center) const
{
    bool areLoaded = true;
    ForGridsAround(center, [this, &areLoaded](GridCoord const& grid) { areLoaded = areLoaded && IsGridLoaded(grid); });
    return areLoaded;
}

void Map::RequestGridsAround(Position const& center)
{
    ForGridsAround(center, [this](GridCoord const& grid)
    {
        if (!IsGridLoaded(grid) && std::ranges::find(_requestedGrids, grid) == _requestedGrids.end())
            _requestedGrids.push_back(grid);
    });
}

void Map::LoadRequestedGrids()
{
    std::size_t const count = std::min<std::size_t>(_requestedGrids.size(), sMapLayerMgr->GetMaxNewGridsPerTick());
    bool isAnyLoaded = false;
    for (std::size_t i = 0; i < count; ++i)
    {
        GridCoord const& grid = _requestedGrids[i];
        EnsureGridCreated(grid);
        if (_mapGridManager.LoadGrid(grid.x_coord, grid.y_coord))
            isAnyLoaded = true;
    }

    _requestedGrids.erase(_requestedGrids.begin(), _requestedGrids.begin() + count);
    if (isAnyLoaded)
        Balance();
}

float Map::GetGuidRangeUse() const
{
    float use = 0.0f;
    for (auto const& [high, generator] : _guidGenerators)
        use = std::max(use, generator->GetUse());

    return use;
}

std::vector<ObjectGuid::LowType> Map::GetUsedGuidCounters(HighGuid high) const
{
    UsedCounterCollector collector{ high, {} };
    TypeContainerVisitor<UsedCounterCollector, MapStoredObjectTypesContainer> visitor(collector);
    visitor.Visit(const_cast<MapStoredObjectTypesContainer&>(_objectsStore)); // the visitor has no const form
    return std::move(collector.counters);
}
