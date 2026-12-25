--[[
    DC-WorldQuests - retail's world quest interface for the 3.3.5a client.

    The server module WQST (dc_addon_world_quests.cpp) says which world quests there are and what happens to them;
    this addon shows them the way retail does. Its texts, sizes and pictures follow retail 11.2.7:

        MapData.lua   the maps of the Broken Isles and Pandaria: from world positions to map positions
        Data.lua      the protocol and the quests of the day
        Tooltip.lua   what a quest, its goals and its rewards look like in a tooltip
        MapPins.lua   pins on the world map and the filter button (WorldQuestDataProvider)
        Board.lua     the weekly quest and the Legion Assault in the corner of the map (WorldMapBountyBoard)
        MapBanner.lua the zone under attack, at the top of the map (BannerDataProvider, AreaLabelDataProvider)
        Tracker.lua   the "World Quests" block under the quest list (WorldQuestObjectiveTracker)
        Banner.lua    the banner on entering a field (ObjectiveTrackerTopBannerFrame)
        Toast.lua     "World Quest Complete!" (WorldQuestCompleteAlertFrame)
        Choice.lua    the choice of a reward (ours: on retail the reward is never a choice)
        Demo.lua      /dcwq demo: all of it with made-up data

    Runs in the stock 3.3.5a client and in the 64-bit one. Everything that only DC-QOS or the 64-bit client has is
    asked for first. Nothing runs per frame while the map is closed, no banner or toast is up and nothing is tracked.
]]

local ADDON, WQ = ...
DCWorldQuests = WQ

WQ.TEXTURES = "Interface\\AddOns\\" .. ADDON .. "\\Textures\\"
WQ.SOUNDS = "Interface\\AddOns\\" .. ADDON .. "\\Sounds\\"

local floor, max = math.floor, math.max

-- ----------------------------------------------------------------------------
-- Texts: retail's GlobalStrings (enUS). Not published as globals: other addons test for some of these names.
-- ----------------------------------------------------------------------------

WQ.L = {
    HEADER = "World Quests",                                    -- TRACKER_HEADER_WORLD_QUESTS
    BANNER = "World Quest",                                     -- WORLD_QUEST_BANNER
    COMPLETE = "World Quest Complete!",                         -- WORLD_QUEST_COMPLETE
    WEEKLY_COMPLETE = "Quest Complete!",                        -- QUEST_WATCH_POPUP_QUEST_COMPLETE
    TIME_LEFT = "Time Left: %s",                                -- MAP_TOOLTIP_TIME_LEFT, BONUS_OBJECTIVE_TIME_LEFT
    LESS_THAN_ONE_MINUTE = "< 1 minute",                        -- LESS_THAN_ONE_MINUTE
    REWARDS = "Rewards",                                        -- QUEST_REWARDS
    REWARD_TOOLTIP = "Completing this world quest will reward you with:", -- WORLD_QUEST_TOOLTIP_DESCRIPTION
    REPUTATION = "+%d %s",                                      -- REWARD_REPUTATION_WITH_AMOUNT
    CHOOSE = "Choose 1 Reward",                                 -- CHOOSE_ONE_REWARD
    COMPLETE_QUEST = "Complete Quest",                          -- COMPLETE_QUEST
    YOU_RECEIVED = "You Received:",                             -- YOU_RECEIVED
    FILTER_TITLE = "Show:",                                     -- WORLD_MAP_FILTER_TITLE
    FILTER_DESCRIPTION = "Open world activities that give varying rewards", -- WORLD_QUESTS_FILTER_DESCRIPTION
    FILTER_BOARDS = "Emissary Quests",                          -- the same
    BOARD_TITLE = "Emissary Quests",                            -- BOUNTY_BOARD_LOCKED_TITLE
    BOARD_DESCRIPTION = "Finish %d world quests on the Broken Isles.",
    BOARD_GOAL = "World quests finished",
    ASSAULT = "Legion Assault",
    ASSAULT_DESCRIPTION = "Finish %d world quests of the Legion Assault.",
    ASSAULT_GOAL = "Legion Assault world quests finished",
    ASSAULT_NEXT = "Next: %s in %s",
    ASSAULT_NEXT_DESCRIPTION = "The Burning Legion attacks one zone of the Broken Isles after the other.",
    GROUP = "Suggested Players [%d]",                           -- QUEST_SUGGESTED_GROUP_NUM
    LEVEL = "Requires Level %d",                                -- ITEM_MIN_LEVEL
    DONE = "Complete",                                          -- COMPLETE
    READY = "Click to choose your reward",
    LOG_FULL = "Your quest log is full.",                       -- ERR_QUEST_LOG_FULL
    RETRIEVING = "Retrieving item information",                 -- RETRIEVING_ITEM_INFO
    SHIFT_HIDE = "Shift-click to stop showing this quest",
}

-- Field, WANTED, DANGER, then a Legion Assault's fields, elites and closing battle: the name such a quest has in its
-- tag, and the colour of its title. portal: a bigger pin without the disc.
WQ.KINDS = {
    [0] = { name = "World Quest", icon = "icon", color = { 1, 1, 1 } },
    [1] = { name = "Rare World Quest", icon = "icon-boss", color = { 0, 0.44, 0.87 } },
    [2] = { name = "Epic Elite World Quest", icon = "icon-boss", color = { 0.64, 0.21, 0.93 }, elite = true },
    [3] = { name = "Legion Assault World Quest", icon = "icon-legion", color = { 1, 1, 1 } },
    [4] = { name = "Legion Assault Elite World Quest", icon = "icon-legion", color = { 0, 0.44, 0.87 }, elite = true },
    [5] = { name = "Legion Assault Battle", icon = "icon-legion", color = { 0.64, 0.21, 0.93 }, portal = true },
}

-- The profession that a quest asks for (quest.sk, a skill line): retail's sign and the name in the tag
WQ.PROFESSIONS = {
    [129] = { name = "First Aid World Quest", icon = "icon-firstaid" },
    [164] = { name = "Blacksmithing World Quest", icon = "icon-blacksmithing" },
    [165] = { name = "Leatherworking World Quest", icon = "icon-leatherworking" },
    [171] = { name = "Alchemy World Quest", icon = "icon-alchemy" },
    [182] = { name = "Herbalism World Quest", icon = "icon-herbalism" },
    [185] = { name = "Cooking World Quest", icon = "icon-cooking" },
    [186] = { name = "Mining World Quest", icon = "icon-mining" },
    [197] = { name = "Tailoring World Quest", icon = "icon-tailoring" },
    [202] = { name = "Engineering World Quest", icon = "icon-engineering" },
    [333] = { name = "Enchanting World Quest", icon = "icon-enchanting" },
    [356] = { name = "Fishing World Quest", icon = "icon-fishing" },
    [393] = { name = "Skinning World Quest", icon = "icon-skinning" },
    [755] = { name = "Jewelcrafting World Quest", icon = "icon-jewelcrafting" },
    [773] = { name = "Inscription World Quest", icon = "icon-inscription" },
}

WQ.FACTIONS = {
    [1090] = "Kirin Tor",
    [1269] = "Golden Lotus",
    [1270] = "Shado-Pan",
    [1271] = "Order of the Cloud Serpent",
    [1272] = "The Tillers",
    [1302] = "The Anglers",
    [1337] = "The Klaxxi",
    [1341] = "The August Celestials",
    [1828] = "Highmountain Tribe",
    [1859] = "The Nightfallen",
    [1883] = "Dreamweavers",
    [1894] = "The Wardens",
    [1900] = "Court of Farondis",
    [1948] = "Valarjar",
}

WQ.TIME_LOW = 75 * 60       -- WORLD_QUESTS_TIME_LOW_MINUTES: the clock on the pin
WQ.TIME_CRITICAL = 15 * 60  -- WORLD_QUESTS_TIME_CRITICAL_MINUTES: red

-- ----------------------------------------------------------------------------
-- Small helpers
-- ----------------------------------------------------------------------------

function WQ.Print(text)
    DEFAULT_CHAT_FRAME:AddMessage("|cffffcc00World Quests:|r " .. tostring(text))
end

-- The message in the middle of the screen, in the client's own red.
function WQ.ShowError(text)
    UIErrorsFrame:AddMessage(text, 1, 0.1, 0.1, 1)
end

-- Put a retail picture on a texture. width false: keep the size.
function WQ.SetAtlas(texture, name, width, height)
    local atlas = WQ.Atlas[name]
    texture:SetTexture(WQ.TEXTURES .. atlas[1])
    texture:SetTexCoord(atlas[4], atlas[5], atlas[6], atlas[7])
    if width ~= false then
        texture:SetWidth(width or atlas[2])
        texture:SetHeight(height or atlas[3])
    end
end

function WQ.NewTexture(frame, layer, name, width, height)
    local texture = frame:CreateTexture(nil, layer)
    WQ.SetAtlas(texture, name, width, height)
    return texture
end

-- The little picture in a quest's round pin, on the map and in the tracker.
function WQ.SetKindIcon(texture, quest)
    if WQ.GetState(quest) == WQ.READY then
        WQ.SetAtlas(texture, "icon-turnin", 16, 16)
    else
        WQ.SetAtlas(texture, (WQ.PROFESSIONS[quest.sk] or WQ.KINDS[quest.k]).icon)
    end
end

function WQ.SetShown(region, shown)
    if shown then
        region:Show()
    else
        region:Hide()
    end
end

-- WorldQuestsSecondsFormatter: two units above a day, one below, minutes the smallest.
function WQ.FormatTime(seconds)
    seconds = max(floor(seconds or 0), 0)
    if seconds < 60 then
        return WQ.L.LESS_THAN_ONE_MINUTE
    end

    local days, hours = floor(seconds / 86400), floor(seconds % 86400 / 3600)
    if days > 0 then
        local text = D_DAYS:format(days)
        return hours > 0 and (text .. " " .. D_HOURS:format(hours)) or text
    elseif hours > 0 then
        return D_HOURS:format(hours)
    end
    return D_MINUTES:format(floor(seconds / 60))
end

-- 38 gold 80 silver with the client's coins
function WQ.FormatMoney(copper, size)
    copper = max(floor(copper or 0), 0)
    size = size or 12
    local parts = {}
    local gold, silver, rest = floor(copper / 10000), floor(copper % 10000 / 100), copper % 100
    if gold > 0 then
        parts[#parts + 1] = GOLD_AMOUNT_TEXTURE:format(gold, size, size)
    end
    if silver > 0 then
        parts[#parts + 1] = SILVER_AMOUNT_TEXTURE:format(silver, size, size)
    end
    if rest > 0 or #parts == 0 then
        parts[#parts + 1] = COPPER_AMOUNT_TEXTURE:format(rest, size, size)
    end
    return table.concat(parts, " ")
end

function WQ.FactionName(factionId)
    return WQ.FACTIONS[factionId] or REPUTATION
end

function WQ.PlayFile(name)
    if WQ.db and WQ.db.sounds ~= false then
        PlaySoundFile(WQ.SOUNDS .. name .. ".ogg")
    end
end

-- ----------------------------------------------------------------------------
-- Timers: one frame, hidden while nothing waits. (The stock client has no C_Timer.)
-- ----------------------------------------------------------------------------

local timers = {}
local timerFrame = CreateFrame("Frame")
timerFrame:Hide()
timerFrame:SetScript("OnUpdate", function(self)
    local now = GetTime()
    local due
    for index = #timers, 1, -1 do
        if now >= timers[index].at then
            due = due or {}
            table.insert(due, 1, table.remove(timers, index))
        end
    end
    if #timers == 0 then
        self:Hide()
    end
    if due then
        table.sort(due, function(a, b)
            return a.at < b.at
        end)
        for _, timer in ipairs(due) do
            timer.call()
        end
    end
end)

function WQ.After(delay, call)
    local timer = { at = GetTime() + delay, call = call }
    timers[#timers + 1] = timer
    timerFrame:Show()
    return timer
end

function WQ.CancelTimer(timer)
    for index = #timers, 1, -1 do
        if timers[index] == timer then
            table.remove(timers, index)
        end
    end
end

-- ----------------------------------------------------------------------------
-- Messages between the parts, and the client's events
-- ----------------------------------------------------------------------------

local listeners = {}

-- QUESTS the list or a state changed, PROGRESS a goal moved, TRACKED another quest is tracked,
-- WEEKLY the weekly quest, ASSAULT the Legion Assault, ENTER / DONE / CHOOSE / ERROR what the server said,
-- OPTIONS a setting
function WQ:Listen(message, call)
    listeners[message] = listeners[message] or {}
    table.insert(listeners[message], call)
end

function WQ:Fire(message, ...)
    for _, call in ipairs(listeners[message] or {}) do
        call(...)
    end
end

local eventCalls = {}
local eventFrame = CreateFrame("Frame")
eventFrame:SetScript("OnEvent", function(_, event, ...)
    for _, call in ipairs(eventCalls[event]) do
        call(...)
    end
end)

function WQ:OnEvent(event, call)
    if not eventCalls[event] then
        eventCalls[event] = {}
        eventFrame:RegisterEvent(event)
    end
    table.insert(eventCalls[event], call)
end

-- ----------------------------------------------------------------------------
-- Settings
-- ----------------------------------------------------------------------------

local DEFAULTS = {
    showPins = true,
    showBoard = true,
    collapsed = false,
    sounds = true,
}

-- Settings for the account, the tracked and the hidden quests for the character.
WQ:OnEvent("ADDON_LOADED", function(name)
    if name ~= ADDON then
        return
    end

    if type(DCWorldQuestsDB) ~= "table" then
        DCWorldQuestsDB = {}
    end
    WQ.db = DCWorldQuestsDB
    for key, value in pairs(DEFAULTS) do
        if WQ.db[key] == nil then
            WQ.db[key] = value
        end
    end

    WQ.db.characters = WQ.db.characters or {}
    local character = (UnitName("player") or "?") .. "-" .. (GetRealmName() or "?")
    WQ.db.characters[character] = WQ.db.characters[character] or {}
    WQ.character = WQ.db.characters[character]
    WQ.character.hidden = WQ.character.hidden or {}
    WQ:Fire("READY")
end)

function WQ:SetOption(key, value)
    self.db[key] = value
    self:Fire("OPTIONS", key)
end

-- DC-QOS, when it is there and has the part that is asked for.
function WQ.GetQosModule(name)
    local qos = rawget(_G, "DCQOS")
    if type(qos) ~= "table" or type(qos.GetModule) ~= "function" then
        return nil
    end
    local ok, module = pcall(qos.GetModule, qos, name)
    return ok and type(module) == "table" and module or nil
end
