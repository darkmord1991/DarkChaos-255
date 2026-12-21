/*
 * DCGtLevelIndex.h
 *
 * Row index into the per-class GT* tables (gtOCTRegenHP, gtRegenHPPerSpt, gtRegenMPPerSpt, gtChanceToMeleeCrit, ...)
 * for DarkChaos levels above 100.
 *
 * The tables hold one contiguous block of "levels" rows per playable class, ordered by class id
 * 1..(MAX_CLASSES - 1), i.e. CLASS_WARRIOR..CLASS_DRUID. The slot for the unused class id 10 (CLASS_UNK) exists but
 * is zero-filled, so the number of class blocks is (MAX_CLASSES - 1) == 11, NOT MAX_CLASSES (12).
 *
 * The per-class row count comes from the loaded store, so the index is right whether the table still holds retail
 * 100-level data or was extended to GT_MAX_LEVEL (255). The .dbc files never load (GT files have no id column, so
 * DBCFileLoader rejects the "df" format): these stores are filled from the world `gt*_dbc` tables only, and
 * GetNumRows() reflects those. GetNumRows() returns maxId + 1, so dividing by the block count gives the per-class
 * level count for both 0-based and 1-based id layouts (2805/11 == 2806/11 == 255, 1100/11 == 1101/11 == 100).
 *
 * Used by Player (crit, dodge, mana regen) and, since upstream #29073 moved it there, Unit::OCTRegenHPPerSpirit.
 */

#ifndef DC_GT_LEVEL_INDEX_H
#define DC_GT_LEVEL_INDEX_H

#include "DBCStore.h"
#include "DBCStructure.h"
#include "SharedDefines.h"
#include <algorithm>

namespace DarkChaos
{
    template <typename T>
    inline uint32 GetGtClassLevelIndex(DBCStorage<T> const& store, uint32 pclass, uint32 level)
    {
        constexpr uint32 GT_CLASS_BLOCKS = MAX_CLASSES - 1; // class ids 1..11

        if (pclass < 1)
            pclass = 1;
        else if (pclass > GT_CLASS_BLOCKS)
            pclass = GT_CLASS_BLOCKS;

        uint32 rows = store.GetNumRows();
        if (rows >= GT_CLASS_BLOCKS)
        {
            uint32 entriesPerClass = rows / GT_CLASS_BLOCKS;
            if (entriesPerClass > 0)
            {
                uint32 clampedLevel = std::min(level, entriesPerClass);
                uint32 index = (pclass - 1) * entriesPerClass + clampedLevel - 1;
                if (index < rows)
                    return index;
            }
        }

        uint32 fallbackLevel = std::min<uint32>(level, GT_MAX_LEVEL);
        return (pclass - 1) * GT_MAX_LEVEL + fallbackLevel - 1;
    }
}

#endif
