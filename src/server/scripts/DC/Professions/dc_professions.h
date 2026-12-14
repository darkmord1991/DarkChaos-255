/*
 * DarkChaos professions: what other code may ask of dc_professions.cpp.
 */

#ifndef DC_PROFESSIONS_H
#define DC_PROFESSIONS_H

#include "Define.h"
#include "ObjectGuid.h"

#include <string>
#include <vector>

class Item;
class Player;

// For mod-playerbots, which sets glyphs with Player::SetGlyph and so never meets the cast check that keeps a greater
// glyph and its base glyph apart. The module declares these itself (scripts.lib does not export its include
// directory to modules.lib): keep modules/mod-playerbots/src/Script/DCProfessionsBots.h in step.
// They read only what startup loaded, so any map thread may call them.
namespace DCProfessionsBots
{
    // The two glyphs (GlyphProperties ids) are a greater glyph and the glyph it improves
    // (world table dc_profession_glyph_link). False while DC.Professions.Enable is off, as for players.
    bool GlyphsLinked(uint32 glyph, uint32 other);

    // The glyph's partner sits in a glyph slot of the player's active spec other than slot, so the glyph may go
    // into slot only if slot holds the partner (a replacement). False while DC.Professions.Enable is off.
    bool GlyphConflicts(Player const* player, uint32 glyph, uint8 slot);

    // The greater glyph that improves this one, or 0 (none, or DC.Professions.Enable is off). Says nothing of the
    // level or class its item needs: the caller checks those.
    uint32 GreaterGlyph(uint32 glyph);
}

// For the crafting orders board (dc_professions_orders.cpp). The board runs on the world thread: its addon requests
// arrive as thread-unsafe packets and its expiry runs in the world update, both while no map updates.
namespace DCProfessions
{
    // DC.Professions.Enable.
    bool IsEnabled();

    // A playerbot, but not a gameplay-test actor (the harness logs those in headless, which counts as a bot).
    bool IsBot(Player const* player);

    // The recipes of a profession that a player can learn (the recipe counter's index, built at startup); empty
    // for a skill without any.
    std::vector<uint32> const& LearnableRecipes(uint32 skillId);

    // The skills LearnableRecipes has recipes for, ascending.
    std::vector<uint32> RecipeSkills();

    // A recipe of the 80-160 tier: it turns yellow above Grand Master.
    bool IsNewTierRecipe(uint32 spellId);

    // An order's product was just made for its requester (`owner`): the crafter gets what a craft of the recipe
    // gives (the skill-up chance, first-craft XP, the weekly crafts count) plus the weekly orders count, and gear may
    // come out as a Masterwork, rolled at the crafter's skill and kit tool with the upgrade level written for the
    // owner. The crafting kit's other perks do nothing for an order. The product is in no bag (the caller mails it).
    // True when it became a Masterwork.
    bool CraftForOrder(Player* crafter, uint32 spellId, Item* product, ObjectGuid::LowType owner);
}

// For the gameplay test harness (DC/GameplayTest), world thread only. Nothing else calls these.
namespace DCProfessionsTest
{
    // What the weekly boards would count for a gameplay-test actor since its login: crafts of the 80-160 tier,
    // gathers that are not grey, crafting orders filled. Test actors are counted on the Player only, never in the
    // boards' table, so the harness can check the rules without putting a lab character on a board.
    struct WeekCounts
    {
        uint32 crafts = 0;
        uint32 gathers = 0;
        uint32 orders = 0;
    };
    WeekCounts WeeklyCounts(Player const* player);

    // Masterworks the player made since login (own crafts and orders filled).
    uint32 MasterworkCount(Player const* player);

    // While on, every Masterwork roll of this gameplay-test actor succeeds; refused (false) for anyone else.
    bool ForceMasterwork(Player* player, bool on);

    // While on, every chance roll of this gameplay-test actor's profession kit (gathering and crafting perks)
    // succeeds; the rules that decide whether a piece counts at all are unchanged. Refused (false) for anyone else.
    bool ForceKit(Player* player, bool on);

    // Forgets the counts above and turns ForceMasterwork and ForceKit off.
    void Reset(Player* player);

    // The CharTitles id of the profession's title (skill 750), or 0.
    uint32 ProfessionTitle(uint32 skillId);
}

namespace DCProfessionOrdersTest
{
    struct Result
    {
        bool ok = false;
        std::string code;       // the refusal code the Orders page gets ("reagents", "board", "own", ...)
        std::string message;
        uint32 id = 0;
    };

    // The board's own steps, as the PROF requests run them.
    Result PostOrder(Player* requester, uint32 spellId, uint32 tip);
    Result FillOrder(Player* crafter, uint32 orderId);
    Result CancelOrder(Player* requester, uint32 orderId);

    // The bot fill of one order now, whatever its age ("nobot" when no online bot knows the recipe).
    Result BotFillOrder(uint32 orderId);

    // One order's expiry now: the refund by mail, as after DC.Professions.Orders.Duration.
    Result ExpireOrder(uint32 orderId);

    bool IsOrderOpen(uint32 orderId);
    uint32 OpenOrders(ObjectGuid::LowType requester);

    // Deletes the character's open orders without a refund (cleanup of test actors). Returns how many.
    uint32 DiscardOrders(ObjectGuid::LowType requester);
}

// dc_professions_orders.cpp; AddSC_dc_professions calls it after registering its own scripts, whose startup the
// board's depends on. The script loader must not call it as well.
void AddSC_dc_professions_orders();

// dc_professions_spells.cpp (phase 8.4k gear spell scripts); AddSC_dc_professions calls it, the script loader must not.
void AddSC_dc_professions_spells();

// dc_professions_devices.cpp (phase 8.4m Failure Detection Pylon and Bullet Dispenser AIs); AddSC_dc_professions calls
// it, the script loader must not.
void AddSC_dc_professions_devices();

#endif
