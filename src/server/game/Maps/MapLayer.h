/*
 * Dark Chaos - a continent that exists several times
 *
 * A layer is a whole copy of a continent: a Map of its own with its own creatures, objects, respawn times and thread.
 * The first layer is the map itself (instance id 0). The others share its terrain, collision and path data, like the
 * instances of a dungeon do, and carry their number in the instance id. MapLayerMgr opens them and moves players.
 */

#ifndef DC_MAP_LAYER_H
#define DC_MAP_LAYER_H

#include "Define.h"
#include "Duration.h"
#include <map>
#include <string>
#include <string_view>

class Map;

namespace DarkChaos::MapLayer
{
    // Ids above this belong to layers. MapMgr::GenerateInstanceId stops below, so a layer is never taken for an
    // instance with a save, a battleground or a bind of the dungeon finder.
    inline constexpr uint32 INSTANCE_ID_BASE = 0xFFFF0000;

    // Per map, the first one included. The guids of a map are split into this many ranges.
    inline constexpr uint32 MAX_LAYERS = 4;

    // Player::HoldLayer for the player of an escort. Renewed every second, but not while the escorted creature fights.
    inline constexpr Milliseconds ESCORT_HOLD = 30s;

    // Layers count from 0 in the code and from 1 in everything people read.
    [[nodiscard]] constexpr bool IsLayerId(uint32 instanceId) { return instanceId > INSTANCE_ID_BASE; }
    [[nodiscard]] constexpr uint32 ToInstanceId(uint32 layer) { return layer ? INSTANCE_ID_BASE + layer : 0; }
    [[nodiscard]] constexpr uint32 ToLayer(uint32 instanceId)
    {
        return IsLayerId(instanceId) ? instanceId - INSTANCE_ID_BASE : 0;
    }

    // The instance id for everything that means a dungeon by it: what is saved, sent or compared with a save.
    [[nodiscard]] constexpr uint32 WithoutLayer(uint32 instanceId) { return IsLayerId(instanceId) ? 0 : instanceId; }

    // Each layer counts the guids of its creatures and objects in a range of its own. With the same guid in two layers,
    // a poison or a spell in flight would find a stranger after its caster or target has changed the layer.
    [[nodiscard]] constexpr uint32 GuidRangeSize(uint32 maxCounter) { return maxCounter / MAX_LAYERS; }
    [[nodiscard]] constexpr uint32 FirstGuid(uint32 layer, uint32 maxCounter)
    {
        return layer * GuidRangeSize(maxCounter) + 1;
    }

    // "750:4,752:2" = at most four layers of map 750 and two of map 752. A part that cannot be read is left out and
    // added to errors.
    AC_GAME_API std::map<uint32, uint32> ParseMaps(std::string_view text, std::string& errors);

    // "752#2" for the second layer of map 752, "752" for a map without layers
    AC_GAME_API std::string Name(uint32 mapId, uint32 instanceId);
    AC_GAME_API std::string Name(Map const* map);
}

#endif
