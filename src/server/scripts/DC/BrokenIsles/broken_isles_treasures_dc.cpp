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
 * Broken Isles (map 1220): opening a treasure chest gives experience, once per chest and character.
 *
 * In 7.3.5 the chest templates carry the experience themselves (chest.xpLevel, chest.xpDifficulty); 3.3.5 has no such
 * fields. The 208 chests below are those with difficulty 3 (half a normal quest). The amount is that of a quest of
 * the zone's top level. The chests respawn for everybody, so each character's finds are kept in character_settings.
 */

#include "AllGameObjectScript.h"
#include "DBCStores.h"
#include "GameObject.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "World.h"
#include "WorldConfig.h"
#include <algorithm>
#include <array>
#include <unordered_map>

namespace DCBrokenIsles
{
constexpr uint32 MAP_BROKEN_ISLES_TREASURES = 1220;
constexpr uint32 TREASURE_XP_DIFFICULTY = 3;        // column of QuestXP.dbc
constexpr uint32 BITS_PER_SETTING = 32;
constexpr char const* TREASURE_SETTINGS_SOURCE = "dc_broken_isles_treasures";

struct Treasure
{
    uint32 entry;
    uint8 level;
};

// The place in this list is the bit of the character's setting: add new chests at the end, never move or remove one.
constexpr std::array<Treasure, 208> Treasures =
{ {
    // Azsuna: 34 chests
    { 240629, 234 }, { 240630, 234 }, { 240631, 234 }, { 240634, 234 }, { 240635, 234 }, { 240638, 234 },
    { 240639, 234 }, { 240641, 234 }, { 240643, 234 }, { 240644, 234 }, { 240645, 234 }, { 240646, 234 },
    { 240690, 234 }, { 246037, 234 }, { 246205, 234 }, { 246206, 234 }, { 249997, 234 }, { 250080, 234 },
    { 250081, 234 }, { 250083, 234 }, { 250084, 234 }, { 250085, 234 }, { 250087, 234 }, { 250088, 234 },
    { 250090, 234 }, { 250091, 234 }, { 250092, 234 }, { 250097, 234 }, { 250098, 234 }, { 250104, 234 },
    { 251552, 234 }, { 254024, 234 }, { 254025, 234 }, { 254027, 234 },
    // Val'sharah: 40 chests
    { 240519, 238 }, { 240605, 238 }, { 240608, 238 }, { 240612, 238 }, { 240614, 238 }, { 240651, 238 },
    { 240652, 238 }, { 240653, 238 }, { 241128, 238 }, { 241767, 238 }, { 241772, 238 }, { 241773, 238 },
    { 242250, 238 }, { 242328, 238 }, { 242346, 238 }, { 242350, 238 }, { 242446, 238 }, { 242642, 238 },
    { 242643, 238 }, { 242644, 238 }, { 242645, 238 }, { 242646, 238 }, { 242660, 238 }, { 242662, 238 },
    { 242663, 238 }, { 242664, 238 }, { 242665, 238 }, { 242666, 238 }, { 242667, 238 }, { 242668, 238 },
    { 242669, 238 }, { 242670, 238 }, { 242671, 238 }, { 242675, 238 }, { 242678, 238 }, { 242683, 238 },
    { 242959, 238 }, { 254126, 238 }, { 254128, 238 }, { 254141, 238 },
    // Highmountain: 36 chests
    { 243688, 244 }, { 243698, 244 }, { 243773, 244 }, { 244494, 244 }, { 245524, 244 }, { 245525, 244 },
    { 245528, 244 }, { 245529, 244 }, { 245530, 244 }, { 245531, 244 }, { 245532, 244 }, { 245533, 244 },
    { 245534, 244 }, { 245536, 244 }, { 245537, 244 }, { 245538, 244 }, { 245541, 244 }, { 245542, 244 },
    { 245543, 244 }, { 245545, 244 }, { 245547, 244 }, { 245548, 244 }, { 245550, 244 }, { 245551, 244 },
    { 245553, 244 }, { 245555, 244 }, { 245579, 244 }, { 245580, 244 }, { 245581, 244 }, { 245601, 244 },
    { 245602, 244 }, { 245603, 244 }, { 250541, 244 }, { 255828, 244 }, { 257978, 244 }, { 265526, 244 },
    // Stormheim: 53 chests
    { 233107, 248 }, { 241146, 248 }, { 241147, 248 }, { 241148, 248 }, { 241149, 248 }, { 241152, 248 },
    { 241153, 248 }, { 241154, 248 }, { 241155, 248 }, { 241180, 248 }, { 241206, 248 }, { 241207, 248 },
    { 241208, 248 }, { 241212, 248 }, { 241213, 248 }, { 241280, 248 }, { 241518, 248 }, { 241557, 248 },
    { 241558, 248 }, { 241562, 248 }, { 241564, 248 }, { 241665, 248 }, { 241680, 248 }, { 241717, 248 },
    { 244887, 248 }, { 244899, 248 }, { 244901, 248 }, { 244902, 248 }, { 244903, 248 }, { 244909, 248 },
    { 244912, 248 }, { 244913, 248 }, { 250984, 248 }, { 250985, 248 }, { 250987, 248 }, { 251713, 248 },
    { 251714, 248 }, { 251716, 248 }, { 251720, 248 }, { 251723, 248 }, { 251738, 248 }, { 251761, 248 },
    { 251762, 248 }, { 251764, 248 }, { 251772, 248 }, { 251776, 248 }, { 251780, 248 }, { 251782, 248 },
    { 251792, 248 }, { 251820, 248 }, { 251853, 248 }, { 251854, 248 }, { 251856, 248 },
    // Suramar: 45 chests
    { 246254, 255 }, { 251052, 255 }, { 252432, 255 }, { 252446, 255 }, { 252447, 255 }, { 252448, 255 },
    { 252449, 255 }, { 252450, 255 }, { 252803, 255 }, { 252805, 255 }, { 252808, 255 }, { 252809, 255 },
    { 252810, 255 }, { 252819, 255 }, { 252820, 255 }, { 252821, 255 }, { 252822, 255 }, { 252824, 255 },
    { 252828, 255 }, { 252829, 255 }, { 252830, 255 }, { 252831, 255 }, { 252832, 255 }, { 252833, 255 },
    { 252834, 255 }, { 252835, 255 }, { 252836, 255 }, { 252837, 255 }, { 252838, 255 }, { 252839, 255 },
    { 252840, 255 }, { 252841, 255 }, { 252842, 255 }, { 252844, 255 }, { 252850, 255 }, { 252860, 255 },
    { 252876, 255 }, { 252880, 255 }, { 252881, 255 }, { 252882, 255 }, { 252883, 255 }, { 257393, 255 },
    { 257545, 255 }, { 257546, 255 }, { 258034, 255 }
} };

constexpr bool HasDuplicates()
{
    for (std::size_t i = 0; i < Treasures.size(); ++i)
        for (std::size_t j = i + 1; j < Treasures.size(); ++j)
            if (Treasures[i].entry == Treasures[j].entry)
                return true;

    return false;
}

static_assert(!HasDuplicates(), "a treasure chest is listed twice");

// Same curve as Quest::XPValue: full value up to five levels above the chest, then less.
uint32 TreasureExperience(uint8 chestLevel, uint8 playerLevel)
{
    QuestXPEntry const* xpEntry = sQuestXPStore.LookupEntry(chestLevel);
    if (!xpEntry)
        return 0;

    int32 const diffFactor = std::clamp(2 * (int32(chestLevel) - int32(playerLevel)) + 20, 1, 10);
    return 50 * ((uint32(diffFactor) * xpEntry->Exp[TREASURE_XP_DIFFICULTY] / 10 + 25) / 50);
}

void RewardTreasure(Player* player, uint32 slot)
{
    uint32 const index = slot / BITS_PER_SETTING;
    uint32 const bit = 1u << (slot % BITS_PER_SETTING);
    uint32 const found = player->GetPlayerSetting(TREASURE_SETTINGS_SOURCE, index).value;
    if (found & bit)
        return;

    uint8 level = player->GetLevel();
    sScriptMgr->OnPlayerBeforeGetLevelForXPGain(player, level);

    uint32 xp = uint32(TreasureExperience(Treasures[slot].level, level) * player->GetQuestRate(false));
    sScriptMgr->OnPlayerGiveXP(player, xp, nullptr, PlayerXPSource::XPSOURCE_EXPLORE);

    // Nothing gained (level cap, experience switched off): the chest still pays later.
    if (player->GiveXP(xp, nullptr))
        player->UpdatePlayerSetting(TREASURE_SETTINGS_SOURCE, index, found | bit);
}

class dc_broken_isles_treasures : public AllGameObjectScript
{
public:
    dc_broken_isles_treasures() : AllGameObjectScript("dc_broken_isles_treasures")
    {
        for (std::size_t slot = 0; slot < Treasures.size(); ++slot)
            _slots.emplace(Treasures[slot].entry, uint32(slot));
    }

    // GO_ACTIVATED with a player: the chest was just opened and its loot is rolled.
    void OnGameObjectLootStateChanged(GameObject* go, uint32 state, Unit* unit) override
    {
        if (state != GO_ACTIVATED || !unit || go->GetMapId() != MAP_BROKEN_ISLES_TREASURES
            || go->GetGoType() != GAMEOBJECT_TYPE_CHEST)
            return;

        Player* player = unit->ToPlayer();
        if (!player || !sWorld->getBoolConfig(CONFIG_PLAYER_SETTINGS_ENABLED))
            return;

        auto const itr = _slots.find(go->GetEntry());
        if (itr == _slots.end())
            return;

        // The core is still building the loot window here, and experience can mean a new level: one step later.
        uint32 const slot = itr->second;
        player->m_Events.AddEventAtOffset([player, slot]() { RewardTreasure(player, slot); }, 1ms);
    }

private:
    std::unordered_map<uint32, uint32> _slots;
};
}

void AddSC_dc_broken_isles_treasures()
{
    new DCBrokenIsles::dc_broken_isles_treasures();
}
