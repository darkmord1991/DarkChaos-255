/*
 * DarkChaos Leaderboard Utilities
 *
 * Shared leaderboard helpers to reduce code duplication
 * across dc_addon_leaderboards.cpp, dc_addon_hlbg.cpp, etc.
 *
 * Author: DarkChaos Development Team
 * Date: January 2026
 */

#ifndef DC_LEADERBOARD_UTILS_H
#define DC_LEADERBOARD_UTILS_H

#include "DC/CrossSystem/CrossSystemCommon.h"
#include <string>
#include <vector>
#include <cstdint>

namespace DarkChaos
{
namespace Leaderboard
{

// =============================================================================
// Class Name Helper
// =============================================================================

inline std::string GetClassNameFromId(uint8_t classId)
{
    switch (classId)
    {
        case 1:  return "WARRIOR";
        case 2:  return "PALADIN";
        case 3:  return "HUNTER";
        case 4:  return "ROGUE";
        case 5:  return "PRIEST";
        case 6:  return "DEATHKNIGHT";
        case 7:  return "SHAMAN";
        case 8:  return "MAGE";
        case 9:  return "WARLOCK";
        case 11: return "DRUID";
        default: return "UNKNOWN";
    }
}

// =============================================================================
// JSON Escaping Helper
// =============================================================================

inline std::string JsonEscape(std::string const& input)
{
    return DarkChaos::CrossSystem::Utils::EscapeJson(input);
}

} // namespace Leaderboard
} // namespace DarkChaos

#endif // DC_LEADERBOARD_UTILS_H
