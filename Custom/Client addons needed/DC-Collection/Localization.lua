--[[
    DC-Collection Localization
    ==========================
    
    Localization strings for all supported languages.
    
    Author: DarkChaos-255
    Version: 1.0.0
]]

DCCollection = DCCollection or {}
DCCollection.L = DCCollection.L or {}
local L = DCCollection.L

-- Default to English
L.ADDON_NAME = "DC-Collection"
L.ADDON_LOADED = "DC-Collection v%s loaded. Type /dcc for options."

-- Tabs
L.TAB_OVERVIEW = "My Collection"
L.TAB_MOUNTS = "Mounts"
L.TAB_PETS = "Pets"
L.TAB_BEASTMASTER = "Beastmaster"
L.TAB_TOYS = "Toys"
L.TAB_HEIRLOOMS = "Heirlooms"
L.TAB_TRANSMOG = "Wardrobe"
L.TAB_WARDROBE = "Wardrobe"
L.TAB_TITLES = "Titles"
L.TAB_SHOP = "Shop"
L.TAB_WISHLIST = "Wishlist"
L.TAB_ACHIEVEMENTS = "Achievements"
L.TAB_FORMS = "Forms"

-- Shapeshift forms
L.FORM_APPLY = "Apply"
L.FORM_RESET = "Reset to Default"
L.FORM_LOCKED = "That form appearance is not unlocked yet."
L.FORM_EMPTY = "No customizable forms available for this character yet."
L.FORM_PREVIEW_UNAVAILABLE = "Preview unavailable\nThis appearance is not installed on your client yet."

-- Filters
L.FILTER_ALL = "All"
L.FILTER_COLLECTED = "Collected"
L.FILTER_NOT_COLLECTED = "Not Collected"
L.FILTER_FAVORITES = "Favorites"
L.FILTER_USABLE = "Usable"

-- Mount types
L.MOUNT_GROUND = "Ground"
L.MOUNT_FLYING = "Flying"
L.MOUNT_AQUATIC = "Aquatic"
L.MOUNT_ALL = "Ground + Flying"

-- Factions
L.FACTION_ALL = "All Factions"
L.FACTION_ALLIANCE = "Alliance"
L.FACTION_HORDE = "Horde"

-- Sources
L.SOURCE_UNKNOWN = "Unknown source"
L.SOURCE_DROP = "Drops from %s"
L.SOURCE_VENDOR = "Sold by %s"
L.SOURCE_QUEST = "Quest: %s"
L.SOURCE_ACHIEVEMENT = "Achievement: %s"
L.SOURCE_PROFESSION = "Profession: %s"
L.SOURCE_REPUTATION = "Reputation: %s"
L.SOURCE_PVP = "PvP Reward"
L.SOURCE_PROMOTION = "Promotional"
L.SOURCE_DARKCHAOS = "DarkChaos Exclusive"

-- Rarity
L.RARITY_COMMON = "Common"
L.RARITY_UNCOMMON = "Uncommon"
L.RARITY_RARE = "Rare"
L.RARITY_EPIC = "Epic"
L.RARITY_LEGENDARY = "Legendary"

-- Actions
L.ACTION_SUMMON = "Summon"
L.ACTION_DISMISS = "Dismiss"
L.ACTION_FAVORITE = "Favorite"
L.ACTION_UNFAVORITE = "Unfavorite"
L.ACTION_PREVIEW = "Preview"
L.ACTION_SET_TITLE = "Set Title"
L.ACTION_ADD_WISHLIST = "Add to Wishlist"
L.ACTION_REMOVE_WISHLIST = "Remove from Wishlist"
L.ACTION_SUMMON_HEIRLOOM = "Summon to Bag"
L.ACTION_USE_TOY = "Use"

-- Preview animations (mounts / pets)
L.ANIM_IDLE = "Idle"
L.ANIM_WALK = "Walk"
L.ANIM_RUN = "Run"
L.ANIM_FLY = "Fly"
L.ANIM_SWIM = "Swim"
L.ANIM_JUMP = "Jump"
L.ANIM_ATTACK = "Attack"
L.ANIM_SPECIAL = "Special"
L.ANIM_SPECIAL_TIP = "What a mount does when you jump while standing still."

-- Shop
L.SHOP_TITLE = "Collection Shop"
L.SHOP_BUY = "Buy"
L.SHOP_CONFIRM = "Purchase %s for %s?"
L.SHOP_SUCCESS = "Purchased %s!"
L.SHOP_ERROR_CURRENCY = "Not enough currency!"
L.SHOP_ERROR_REQUIREMENT = "Requirements not met: %s"
L.SHOP_ERROR_LIMIT = "Purchase limit reached!"
L.SHOP_ERROR_STOCK = "Out of stock!"
L.SHOP_TOKENS = "Collection Tokens"
L.SHOP_EMBLEMS = "Essence"
L.SHOP_POINTS = "Shop Points"
L.SHOP_BUY_POINTS = "Use Points"
L.SHOP_EARN_POINTS = "Earn"
L.SHOP_OR = "or"
L.SHOP_REQUIRES = "Requires:"
L.SHOP_REQUIRES_MOUNTS = "%d mounts collected"
L.SHOP_REQUIRES_PETS = "%d pets collected"
L.SHOP_REQUIRES_TOTAL = "%d total collectibles"

-- Currency
L.CURRENCY_TOKENS = "Tokens"
L.CURRENCY_EMBLEMS = "Essence"

-- Statistics
L.STATS_TOTAL = "Total: %d"
L.STATS_COLLECTED = "Collected: %d / %d"
L.STATS_PROGRESS = "%.1f%% Complete"

-- Bonuses
L.BONUS_MOUNT_SPEED = "Mount Speed Bonus"
L.BONUS_CURRENT = "Current: +%d%%"
L.BONUS_NEXT = "Next: +%d%% at %d mounts"

-- Wishlist
L.WISHLIST_TITLE = "Wishlist"
L.WISHLIST_EMPTY = "Your wishlist is empty."
L.WISHLIST_ADDED = "Added to wishlist: %s"
L.WISHLIST_REMOVED = "Removed from wishlist: %s"
L.WISHLIST_HINT = "Items on your wishlist will notify you when nearby!"

-- Notifications
L.NOTIFY_MOUNT_COLLECTED = "New mount collected: %s!"
L.NOTIFY_PET_COLLECTED = "New pet collected: %s!"
L.NOTIFY_ACHIEVEMENT = "Collection achievement: %s!"
L.NOTIFY_WISHLIST_NEARBY = "Wishlist item nearby: %s!"

-- Errors
L.ERROR_NOT_LOADED = "Collection data not yet loaded."
L.ERROR_SERVER_OFFLINE = "Unable to reach server."
L.ERROR_ALREADY_OWNED = "You already own this item."
L.ERROR_NOT_OWNED = "You don't own this item."
L.ERROR_BAGS_FULL = "Your bags are full!"

-- Chat links (mounts / pets)
L.LINK_TO_CHAT = "Link to Chat"
L.LINK_CLICK_TO_VIEW = "Click to view in your Collection"
L.LINK_DATA_NOT_LOADED = "Collection data not loaded yet."
L.LINK_NOT_FOUND = "%s is not in your collection list yet - open the %s tab once so its data loads, then click the link again."

-- Heirlooms
L.HEIRLOOM_UPGRADE_LEVEL = "Upgrade Level: %d / %d"
L.HEIRLOOM_ALREADY_HAVE = "You already have this heirloom."
L.HEIRLOOM_SUMMONED = "Heirloom summoned to your bags!"

-- Toys
L.TOY_CLICK_TO_USE = "Click to use"
L.TOY_NONE_AVAILABLE = "No toys available yet."
L.ERR_NO_TOY = "No toy specified"
L.ERR_TOY_NOT_OWNED = "You don't have this toy."
L.ERR_TOY_ON_COOLDOWN = "This toy is on cooldown (%d sec)."
L.ERR_NO_USABLE_TOYS = "No usable toys available"

-- German localization
if GetLocale() == "deDE" then
    L.ADDON_NAME = "DC-Collection"
    L.TAB_OVERVIEW = "Meine Sammlung"
    L.TAB_MOUNTS = "Reittiere"
    L.TAB_PETS = "Haustiere"
    L.TAB_BEASTMASTER = "Tierherr"
    L.TAB_TOYS = "Spielzeuge"
    L.TAB_HEIRLOOMS = "Erbstücke"
    L.TAB_TRANSMOG = "Garderobe"
    L.TAB_WARDROBE = "Garderobe"
    L.TAB_TITLES = "Titel"
    L.TAB_SHOP = "Shop"
    L.TAB_WISHLIST = "Wunschliste"
    L.TAB_ACHIEVEMENTS = "Erfolge"
    
    L.FILTER_ALL = "Alle"
    L.FILTER_COLLECTED = "Gesammelt"
    L.FILTER_NOT_COLLECTED = "Nicht gesammelt"
    L.FILTER_FAVORITES = "Favoriten"
    
    L.MOUNT_GROUND = "Boden"
    L.MOUNT_FLYING = "Fliegend"
    L.MOUNT_AQUATIC = "Wasser"
    L.MOUNT_ALL = "Boden + Fliegend"
    
    L.ACTION_SUMMON = "Beschwören"
    L.ACTION_FAVORITE = "Favorit"
    L.ACTION_PREVIEW = "Vorschau"
    L.ACTION_USE_TOY = "Benutzen"

    L.ANIM_IDLE = "Stehen"
    L.ANIM_WALK = "Gehen"
    L.ANIM_RUN = "Rennen"
    L.ANIM_FLY = "Fliegen"
    L.ANIM_SWIM = "Schwimmen"
    L.ANIM_JUMP = "Springen"
    L.ANIM_ATTACK = "Angriff"
    L.ANIM_SPECIAL = "Spezial"
    L.ANIM_SPECIAL_TIP = "Was ein Reittier tut, wenn du im Stehen springst."
    
    L.SHOP_TITLE = "Sammler-Shop"
    L.SHOP_BUY = "Kaufen"
    L.SHOP_TOKENS = "Sammelmarken"
    L.SHOP_EMBLEMS = "Essenz"
    L.SHOP_POINTS = "Shop-Punkte"
    L.SHOP_BUY_POINTS = "Punkte"
    L.SHOP_EARN_POINTS = "Verdienen"
    L.SHOP_OR = "oder"

    L.STATS_COLLECTED = "Gesammelt: %d / %d"
    L.STATS_PROGRESS = "%.1f%% Abgeschlossen"

    L.LINK_TO_CHAT = "In den Chat verlinken"
    L.LINK_CLICK_TO_VIEW = "Klicken, um es in deiner Sammlung anzuzeigen"
    L.LINK_DATA_NOT_LOADED = "Sammlungsdaten noch nicht geladen."
    L.LINK_NOT_FOUND = "%s ist noch nicht in deiner Sammlungsliste - öffne einmal den Reiter %s, damit die Daten geladen werden, und klicke den Link erneut."
end

L.ADD_TO_WISHLIST = L.ADD_TO_WISHLIST or L.ACTION_ADD_WISHLIST
L.REMOVE_FROM_WISHLIST = L.REMOVE_FROM_WISHLIST or L.ACTION_REMOVE_WISHLIST
L.REMOVE_WISHLIST = L.REMOVE_WISHLIST or L.ACTION_REMOVE_WISHLIST
