--[[
    DC-GM (the AzerothAdmin fork) loaded whole on the strict 3.3.5a client, in TOC order: Ace3 through
    its .xml includes, every Commands/Core/Frames file, the saved variables and the log-in events.

    First written for the 2026-12-20 merge of upstream AzerothAdmin v24 (search window rework, minimenu
    free move, spell icons): the strict client has only what 3.3.5a has, so an upstream change that
    leans on a later API fails here as it would in game.

    Run from this directory:  lua test_dcgm.lua        (-v prints every check)
    DC_GM_DIR=<folder>/ tests another copy of the addon (the folder that holds DC-GM.toc), for
    example upstream's files under DC-GM's names, or DC-GM from before the merge.
]]

dofile("talents_sim.lua")
dofile("talents_client.lua")
local T = dofile("talents_testlib.lua")
local ok, section, noNewErrors = T.ok, T.section, T.noNewErrors

local ROOT = os.getenv("DC_GM_DIR") or (SIM.ADDONS_DIR .. "DC-GM/")

-- ----------------------------------------------------------------------------
-- Loading: the TOC with its .xml includes (<Script file>, <Include file>); frame XML is not parsed
-- ----------------------------------------------------------------------------

local loaded, skippedXml = {}, {}

local function dirOf(path)
    return path:match("^(.*/)") or ""
end

local function loadLua(path)
    loaded[#loaded + 1] = path
    local okLoad, err = pcall(SIM.LoadFile, path, "DC-GM", {})
    if not okLoad then
        geterrorhandler()(("loading %s: %s"):format(path, tostring(err)))
    end
end

local function loadXml(path)
    local file = io.open(path, "rb")
    if not file then
        geterrorhandler()("loading " .. path .. ": no such file")
        return
    end
    local text = file:read("a")
    file:close()
    text = text:gsub("<!%-%-.-%-%->", "")
    local includes = 0
    for tag, name in text:gmatch("<(%a+)%s+file%s*=%s*\"([^\"]+)\"%s*/>") do
        includes = includes + 1
        local target = dirOf(path) .. name:gsub("\\", "/")
        if tag == "Script" then
            loadLua(target)
        elseif tag == "Include" then
            loadXml(target)
        end
    end
    if includes == 0 or text:find("<Frame") or text:find("<Button") then
        skippedXml[#skippedXml + 1] = path
    end
end

local function loadAddon()
    for _, file in ipairs(SIM.ReadToc(ROOT .. "DC-GM.toc")) do
        if file:lower():match("%.xml$") then
            loadXml(ROOT .. file)
        else
            loadLua(ROOT .. file)
        end
    end
    SIM.client.loadedAddons["DC-GM"] = true
end

-- ----------------------------------------------------------------------------
-- Stock pieces the addon builds on (FrameXML the strict client does not load)
-- ----------------------------------------------------------------------------

SetCVar("realmName", "Test Realm")
NUM_CHAT_WINDOWS = 1

local loggedIn = false
function IsLoggedIn()
    return loggedIn and 1 or nil
end

-- Items the client has cached: id -> { name, quality, icon }
local ITEMS = {
    [19019] = { "Thunderfury, Blessed Blade of the Windseeker", 5, "Interface\\Icons\\INV_Sword_39" },
    [17182] = { "Sulfuras, Hand of Ragnaros", 5, "Interface\\Icons\\INV_Hammer_Unique_Sulfuras" },
    [2589] = { "Linen Cloth", 1, "Interface\\Icons\\INV_Fabric_Linen_01" },
}

function GetItemInfo(item)
    local entry = ITEMS[tonumber(item)]
    if entry then
        return entry[1], "item:" .. item, entry[2], 60, 60, "Weapon", "Sword", 1, "", entry[3], 0
    end
end

function GetItemIcon(item)
    local entry = ITEMS[tonumber(item)]
    return entry and entry[3] or nil
end

local QUALITY_COLORS = { [1] = { 1, 1, 1 }, [5] = { 1, 0.5, 0 } }
function GetItemQualityColor(quality)
    local c = QUALITY_COLORS[quality] or { 1, 1, 1 }
    return c[1], c[2], c[3], ("|cff%02x%02x%02x"):format(c[1] * 255, c[2] * 255, c[3] * 255)
end

-- The mouse: a real click reaches OnClick only for a button the frame registered (LeftButtonUp unless
-- RegisterForClicks said otherwise); Button:Click() from Lua does not ask.
local mouseDown = {}
function IsMouseButtonDown(button)
    return mouseDown[button or "LeftButton"] and 1 or nil
end

local mouseOver
function MouseIsOver(frame)
    return frame == mouseOver
end

local function mouseClick(frame, button)
    button = button or "LeftButton"
    local clicks = SIM.State(frame).clicks or { "LeftButtonUp" }
    for _, kind in ipairs(clicks) do
        if kind == button .. "Up" or kind == button .. "Down" or kind == "AnyUp" or kind == "AnyDown" then
            frame:Click(button)
            return true
        end
    end
    return false
end

-- What the addon sent to the server since the last call
local function sent()
    local out = {}
    for _, message in ipairs(SIM.sentChat or {}) do
        out[#out + 1] = message.text
    end
    SIM.sentChat = {}
    return out
end

-- A SYSTEM line from the server, as ChatFrame_MessageEventHandler hands it to the chat frame
local function serverLine(text)
    SIM.SafeInvoke(ChatFrame1.AddMessage, ChatFrame1, text, 1, 1, 0, 1)
end

local function itemLine(id)
    return ("|cffffffff|Hitem:%d:0:0:0:0:0:0:0|h[%s]|h|r"):format(id, ITEMS[id][1])
end

-- A key typed into an edit box: the new text, as user input
local function typeInto(box, text)
    SIM.userInput = true
    box:SetText(text)
    SIM.userInput = false
end

local function row(line)
    return _G["ma_PopupScrollBarEntry" .. line]
end

local function rowTexts()
    local out = {}
    for line = 1, 7 do
        local button = row(line)
        if button:IsShown() then
            out[#out + 1] = button:GetText()
        end
    end
    return out
end

-- UIPanelTemplates.lua: the faux scroll frame keeps an offset and shows itself only when there is
-- more to show than fits.
function FauxScrollFrame_Update(frame, numItems, numToDisplay, valueStep)
    frame.offset = frame.offset or 0
    local most = math.max(0, numItems - numToDisplay)
    if frame.offset > most then
        frame.offset = most
    end
    if numItems > numToDisplay then
        frame:Show()
    else
        frame:Hide()
    end
    return numItems > numToDisplay
end

function FauxScrollFrame_GetOffset(frame)
    return frame.offset or 0
end

function FauxScrollFrame_SetOffset(frame, offset)
    frame.offset = offset
end

function FauxScrollFrame_OnVerticalScroll(frame, value, itemHeight, updateFunction)
    frame.offset = math.floor(value / itemHeight + 0.5)
    if updateFunction then
        updateFunction(frame)
    end
end

-- UIDropDownMenu.lua: the selected value lives on the dropdown frame
function UIDropDownMenu_SetSelectedValue(frame, value)
    frame.selectedName = nil
    frame.selectedID = nil
    frame.selectedValue = value
end

function UIDropDownMenu_GetSelectedValue(frame)
    return frame.selectedValue
end

function UIDropDownMenu_SetButtonWidth(frame, width)
    frame.buttonWidth = width
end

function UIDropDownMenu_CreateFrames(level, index)
end

-- The server and the frame rate, for the charts of the Server tab
local latency = 42
function GetNetStats()
    return 1.5, 0.4, latency
end
function DCAddonProtocol:IsConnected()
    return true
end
function DCAddonProtocol:RegisterErrorHandler()
end
SIM.LoadFile(SIM.ADDONS_DIR .. "DC-AddonProtocol/DCCompat.lua", "DC-AddonProtocol", {})
SIM.LoadFile(SIM.ADDONS_DIR .. "DC-AddonProtocol/DCOpcodes.lua", "DC-AddonProtocol", {})
local OP = DCAddonProtocol.Opcode.Layers

section("Load")
loadAddon()
noNewErrors("DC-GM loads in TOC order")
ok(type(AzerothAdmin) == "table", "the AzerothAdmin object exists")

section("Log-in")
SIM.FireEvent("ADDON_LOADED", "DC-GM")
SIM.FireEvent("VARIABLES_LOADED")
loggedIn = true
SIM.FireEvent("PLAYER_LOGIN")
SIM.FireEvent("PLAYER_ENTERING_WORLD")
SIM.Run(1)
noNewErrors("the log-in events")
ok(type(ma_bgframe) == "table", "the main window is built")
ok(type(ma_popupframe) == "table", "the search popup is built")

local colors = AzerothAdmin.db.profile.style.color
ok(math.abs(colors.buttons.b - 108 / 255) < 0.001 and math.abs(colors.frames.r - 0.4) < 0.001 and colors.backgrounds.r == 0
    and colors.linkifier.r < 0.9, "the default colours count to 1, as the client does")
local chosen = { r = 1, g = 0.5, b = 0 }
colors.buttons, colors.frames = chosen, { r = 28, g = 32, b = 38 }
AzerothAdmin:ConvertColors()
ok(chosen.r == 1 and chosen.g == 0.5 and math.abs(colors.frames.b - 38 / 255) < 0.001,
    "a chosen colour stays, the dark preset is converted")

sent()

-- ----------------------------------------------------------------------------
section("Item search: live search, results, filter, sort")
-- ----------------------------------------------------------------------------

AzerothAdmin:TogglePopup("search", { type = "item" })
noNewErrors("opening the item search")
ok(ma_popupframe:IsShown(), "the popup shows")
ok(ma_ptabbutton_3:IsShown() and ma_ptabbutton_3:GetText() == "Recent", "the third tab is Recent")
ok(ma_filtereditbox:IsShown() and ma_sorttogglebutton:IsShown(), "filter box and sort button show for items")

typeInto(ma_searcheditbox, "th")
SIM.Run(1)
ok(#sent() == 0, "two letters send no lookup")
typeInto(ma_searcheditbox, "thu")
SIM.Run(0.2)
typeInto(ma_searcheditbox, "thun")
SIM.Run(0.2)
typeInto(ma_searcheditbox, "thunder")
ok(#sent() == 0, "nothing is sent while the player types")
SIM.Run(1)
noNewErrors("typing into the search box (no C_Timer on the 3.3.5a client)")
local lookups = sent()
ok(#lookups == 1 and lookups[1] == ".lookup item thunder", "one lookup, half a second after the last key: "
    .. table.concat(lookups, " | "))
ok(AzerothAdmin.db.char.searchHistory.item[1] == "thunder", "the term is in the search history")

serverLine(itemLine(19019))
serverLine(itemLine(17182))
serverLine(itemLine(2589))
noNewErrors("three result lines")
local texts = rowTexts()
ok(#texts == 3, "three rows: " .. #texts)
ok(texts[1] and texts[1]:find("19019", 1, true) and texts[1]:find("|cffff7f00Thunderfury", 1, true),
    "a row shows the id and the name in the item's quality colour: " .. tostring(texts[1]))
ok(ma_lookupresulttext:GetText():find("3", 1, true), "the result count says 3")

typeInto(ma_filtereditbox, "sulf")
texts = rowTexts()
ok(#texts == 1 and texts[1]:find("17182", 1, true), "the filter keeps the matching row")
ok(#sent() == 0, "filtering asks the server nothing")
typeInto(ma_filtereditbox, "2589")
texts = rowTexts()
ok(#texts == 1 and texts[1]:find("Linen", 1, true), "the filter also matches the id")
typeInto(ma_filtereditbox, "")
ok(#rowTexts() == 3, "an empty filter shows everything again")

ma_sorttogglebutton:Click()
texts = rowTexts()
ok(texts[1]:find("Linen", 1, true) and texts[3]:find("Thunderfury", 1, true), "sort A to Z")
ma_sorttogglebutton:Click()
texts = rowTexts()
ok(texts[1]:find("Thunderfury", 1, true) and texts[3]:find("Linen", 1, true), "sort Z to A")
ma_sorttogglebutton:Click()
texts = rowTexts()
ok(texts[1]:find("2589", 1, true) and texts[3]:find("19019", 1, true), "sort by id")
ma_sorttogglebutton:Click()
texts = rowTexts()
ok(texts[1]:find("19019", 1, true), "back to the server's order")
noNewErrors("filter and sort")

-- ----------------------------------------------------------------------------
section("Item rows: confirmation, context menu, favorites, recent")
-- ----------------------------------------------------------------------------

ok(mouseClick(row(1), "LeftButton"), "a row takes a left click")
ok(#sent() == 0, "a left click on an item sends nothing yet")
ok(StaticPopup_Visible("AZEROTH_ADMIN_ITEM_CONFIRM"), "it asks before adding the item")
SIM.ClickPopup("AZEROTH_ADMIN_ITEM_CONFIRM", 1)
local commands = sent()
ok(#commands == 1 and commands[1] == ".additem 19019", "Yes adds the item: " .. table.concat(commands, " | "))
ok(AzerothAdmin.db.char.recent.item[1] and AzerothAdmin.db.char.recent.item[1].itId == "19019",
    "the item is in the recent list")

ok(mouseClick(row(2), "RightButton"), "a row takes a right click")
ok(ma_popupContextMenu:IsShown() and ma_ctxFavButton:IsShown() and not ma_ctxRemoveFavButton:IsShown(),
    "the context menu offers Add to Favorites")
ok(#sent() == 0 and not StaticPopup_Visible("AZEROTH_ADMIN_ITEM_CONFIRM"), "a right click adds nothing")
ma_ctxFavButton:Click()
local favorites = AzerothAdmin.db.profile.favorites.items
ok(#favorites == 1 and favorites[1].itId == "17182", "Add to Favorites stores the row's item")
ok(not ma_popupContextMenu:IsShown(), "the menu closes")

mouseClick(row(3), "RightButton")
ma_ctxCopyIdButton:Click()
ok(ma_searcheditbox:GetText() == "2589", "Copy ID puts the id into the search box")
SIM.Run(1)
ok(#sent() == 0, "copying an id starts no search (it is not typed)")
noNewErrors("row clicks")

ma_ptabbutton_2:Click()
noNewErrors("the Favorites tab")
texts = rowTexts()
ok(#texts == 1 and texts[1]:find("17182", 1, true), "Favorites lists the stored item")
ok(not ma_filtereditbox:IsShown(), "no filter box on Favorites")
mouseClick(row(1), "RightButton")
ok(ma_ctxRemoveFavButton:IsShown() and not ma_ctxFavButton:IsShown(), "there the menu offers Remove from Favorites")
ma_ctxRemoveFavButton:Click()
ok(#AzerothAdmin.db.profile.favorites.items == 0, "Remove from Favorites removes it")

-- The search box still holds the copied id "2589": the Recent tab filters by it
ma_ptabbutton_3:Click()
noNewErrors("the Recent tab")
ok(row(1):GetText():find("No recently", 1, true) ~= nil, "Recent is filtered by what the search box holds")
typeInto(ma_searcheditbox, "")
SIM.Run(1)
texts = rowTexts()
ok(#texts == 1 and texts[1]:find("19019", 1, true), "with the box empty, Recent lists the item added before")
ok(#sent() == 0, "Recent asks the server nothing")
typeInto(ma_searcheditbox, "zzz")
SIM.Run(1)
ok(#rowTexts() == 1 and row(1):GetText():find("No recently", 1, true) ~= nil, "the search box filters the recent list")
ok(#sent() == 0, "and still asks the server nothing")
noNewErrors("filtering the recent list")
ma_resetsearchbutton:Click()
ok(#AzerothAdmin.db.char.recent.item == 0, "Clear Recent empties the list")

-- ----------------------------------------------------------------------------
section("Search state across closing; other types")
-- ----------------------------------------------------------------------------

ma_ptabbutton_1:Click()
typeInto(ma_searcheditbox, "sulfuras")
SIM.Run(1)
sent()
serverLine(itemLine(17182))
AzerothAdmin:CloseButton("popup")
ok(not ma_popupframe:IsShown(), "the popup closes")
typeInto(ma_searcheditbox, "sulfuras hand")
SIM.Run(1)
ok(#sent() == 0, "a search still pending when the popup closes is dropped")
AzerothAdmin:TogglePopup("search", { type = "item" })
texts = rowTexts()
ok(#texts == 1 and texts[1]:find("17182", 1, true), "reopening the same search shows the results again")

AzerothAdmin:TogglePopup("search", { type = "spell" })
noNewErrors("switching to the spell search")
ok(#rowTexts() <= 1 and #AzerothAdmin.db.profile.buffer.spells == 0, "another type starts empty")
typeInto(ma_searcheditbox, "fireball")
SIM.Run(1)
commands = sent()
ok(#commands == 1 and commands[1] == ".lookup spell fireball", "a spell lookup: " .. table.concat(commands, " | "))
serverLine("|cffffffff|Hspell:133|h[Fireball]|h|r")
noNewErrors("a spell result (the icon comes from GetSpellInfo)")
ok(#rowTexts() == 1 and row(1):GetText():find("133", 1, true), "the spell row shows")

AzerothAdmin:TogglePopup("search", { type = "quest" })
noNewErrors("the quest search")
ok(not ma_ptabbutton_2:IsShown() and not ma_ptabbutton_3:IsShown(), "quests have no Favorites and no Recent tab")
AzerothAdmin:CloseButton("popup")

-- ----------------------------------------------------------------------------
section("Minimenu free move")
-- ----------------------------------------------------------------------------

ok(type(ma_minimenufreemovebutton) == "table", "the Misc tab has the free move box")
ok(not ma_minimenufreemovebutton:GetChecked(), "free move starts off")
ma_minibgframe:ClearAllPoints()
ma_minibgframe:SetPoint("BOTTOMLEFT", UIParent, "BOTTOMLEFT", 400, 300)
SIM.CallScript(ma_minibgframe, "OnDragStop")
local position = AzerothAdmin.db.profile.minimenuPosition
ok(type(position) == "table" and position.side == "LEFT" and not position.free, "off: a drag snaps to the nearer edge")
ok(math.abs(ma_minibgframe:GetLeft()) < 0.01, "the bar stands at the left edge")

ma_minimenufreemovebutton:SetChecked(true)
ma_minimenufreemovebutton:Click()
ok(AzerothAdmin.db.profile.style.minimenuFreeMove == true, "ticking the box saves the setting")
ma_minibgframe:ClearAllPoints()
ma_minibgframe:SetPoint("BOTTOMLEFT", UIParent, "BOTTOMLEFT", 400, 300)
SIM.CallScript(ma_minibgframe, "OnDragStop")
position = AzerothAdmin.db.profile.minimenuPosition
ok(position.free and math.abs(position.x - 400) < 0.01 and math.abs(position.y - 300) < 0.01,
    "on: a drag keeps the place it was dropped at")
ok(math.abs(ma_minibgframe:GetLeft() - 400) < 0.01, "the bar stays there")

ma_minimenufreemovebutton:SetChecked(false)
ma_minimenufreemovebutton:Click()
position = AzerothAdmin.db.profile.minimenuPosition
ok(AzerothAdmin.db.profile.style.minimenuFreeMove == false and position.side == "LEFT" and not position.free,
    "unticking snaps the bar back to an edge")
noNewErrors("minimenu free move")

-- ----------------------------------------------------------------------------
section("Server tab: charts")
-- ----------------------------------------------------------------------------

local function plain(text)
    return (tostring(text):gsub("|c%x%x%x%x%x%x%x%x", ""):gsub("|r", ""))
end

local function count(list, wanted)
    local n = 0
    for _, text in ipairs(list) do
        n = n + (text == wanted and 1 or 0)
    end
    return n
end

-- Returns how many lines came into the chat
local function serverInfo()
    local shown = 0
    for _, text in ipairs({ "AzerothCore rev. 841727e843 2026-12-31 (0.3 branch)", "Connected players: 1 (peak: 3).",
        "Characters in world: 9801 (peak: 9990, lifetime: 9990).", "Server uptime: 2 hours",
        "Update time diff: 27ms. Last 500 diffs summary:", "|- Mean: 26ms", "|- Median: 25ms",
        "|- Percentiles (95, 99, max): 31ms, 44ms, 180ms" }) do
        shown = shown + (SIM.SystemMessage(text) and 1 or 0)
        SIM.FireEvent("CHAT_MSG_SYSTEM", text)
    end
    return shown
end

local function serverLoad()
    SIM.Deliver("LAYR", OP.SMSG_GM_LOAD, {
        m = 1, l = 1, i = 5, dt = 5000, w = 26, w95 = 31, p = 2, b = 9800, e = true, a = true, ct = 0,
        maps = {
            { m = 750, n = "Hyjal", x = 4, o = 2, c = {}, l = { { 1, 900, 14.2, 38, 5, true }, { 1, 890, 9.1, 38, 5, true } } },
            { m = 870, n = "Pandaria", x = 1, o = 1, c = {}, l = { { 0, 1600, 11, 38, 5, true } } },
        },
    })
end

local function chartLines(key)
    return #_G["ma_serverchart_" .. key].Data
end

local ServerStats = AzerothAdmin.ServerStats
AzerothAdmin.db.profile.style.delayparam = "50000"
ok(ServerStats:GetInfoInterval() == 60, "the old setting, a number of frames, is the default now")

ma_bgframe:Show()
sent()
DCAddonProtocol.sent = {}
ma_tabbutton_server:Click()
SIM.Run(0.2)
noNewErrors("the Server tab opens")
ok(ma_servercharts:IsVisible(), "the charts show")
ok(#DCAddonProtocol.sent == 1 and DCAddonProtocol.sent[1].opcode == OP.CMSG_GM_WATCH, "the tab subscribes to the load")
commands = sent()
ok(count(commands, ".server info") == 1, "and asks .server info once: " .. table.concat(commands, " | "))
ok(serverInfo() == 0, "its answer stays out of the chat")
ok(ma_difftext:GetText() == "27ms" and ma_meantextoutput:GetText() == "26ms" and ma_mediantextoutput:GetText() == "25ms"
    and ma_percentilestextoutput:GetText() == "31ms, 44ms, 180ms", "and stands in the tab")
ok(plain(ma_infoonlinetext:GetText()) == "Players Online: 1, with bots 9801"
    and plain(ma_infomaxonlinetext:GetText()) == "Maximum Online: 3" and plain(ma_infouptimetext:GetText()) == "Uptime: 2 hours",
    "and in the corner below: " .. plain(ma_infoonlinetext:GetText()))
SIM.Run(5)
ok(serverInfo() == 8, "a .server info typed by hand is not hidden")

for i = 1, 12 do
    latency = 40 + i
    serverLoad()
    SIM.Run(5)
end
noNewErrors("a minute of records")
ok(chartLines("world") == 2 and chartLines("online") == 1 and chartLines("latency") == 1 and chartLines("maps") == 2,
    ("every chart has its lines: %d, %d, %d, %d"):format(chartLines("world"), chartLines("online"),
        chartLines("latency"), chartLines("maps")))
local newest = ServerStats.samples[#ServerStats.samples]
ok(newest.mean == 26 and newest.online == 9802 and newest.latency == 52, "the newest sample has the numbers of the server")
local maps = ServerStats:GetSeries("maps")
ok(maps[1].name == "Hyjal" and plain(maps[1].text) == "Hyjal 14.2" and maps[2].name == "Pandaria",
    "the slowest maps, each with its slowest layer: " .. plain(maps[1].text))
ok(ServerStats:GetChartTime() == 120, "the charts grow by whole minutes: " .. ServerStats:GetChartTime())
sent()
SIM.Run(60)
ok(count(sent(), ".server info") == 1, ".server info once a minute")

typeInto(ma_delayparam, "5")
ma_updatedelaybutton:Click()
noNewErrors("a new interval")
ok(ServerStats:GetInfoInterval() == 10 and AzerothAdmin.db.profile.style.delayparam == "10", "never more often than every 10 s")

-- A server without the load module: .server info alone feeds two of the charts.
SIM.Run(200, 0.5)
sent()
SIM.Run(12, 0.2)
serverInfo()
SIM.Run(6, 0.2)
serverInfo()
SIM.Run(6, 0.2)
newest = ServerStats.samples[#ServerStats.samples]
ok(newest.online == 9801 and newest.p95 == 31 and not newest.bots, "without the load of the server .server info has to do")
noNewErrors("a server that sends no load")

AzerothAdmin:OpenServerLoad()
DCAddonProtocol.sent = {}
ma_tabbutton_main:Click()
SIM.Run(0.5)
ok(not ma_servercharts:IsVisible(), "another tab hides the charts")
ok(#DCAddonProtocol.sent == 0, "the Server load window still listens")
ma_serverload_window:Hide()
ok(#DCAddonProtocol.sent == 1 and DCAddonProtocol.sent[1].opcode == OP.CMSG_GM_STOP, "with both closed the server stops sending")
sent()
SIM.Run(130, 0.5)
ok(#sent() == 0, "a closed tab asks nothing")
serverLine("Connected players: 4 (peak: 7).")
serverLine("Characters in world: 812 (peak: 9990, lifetime: 9990).")
ok(plain(ma_infoonlinetext:GetText()) == "Players Online: 4, with bots 812"
    and plain(ma_infomaxonlinetext:GetText()) == "Maximum Online: 7", "the Refresh button fills the corner without the tab")
noNewErrors("the tab closes")

ma_tabbutton_server:Click()
ma_serverloadbutton:Click()
ok(ma_serverload_window:IsShown(), "the button of the tab opens the window")
ma_serverload_window:Hide()
noNewErrors("the button to the window")

-- ----------------------------------------------------------------------------
section("DC Tools tab")
-- ----------------------------------------------------------------------------

local DCTools = AzerothAdmin.DCTools
local BUTTONS = 28

local function shownButtons()
    local out = {}
    for i = 1, BUTTONS do
        local button = _G["ma_dctools_command" .. i]
        if button:IsShown() then
            out[#out + 1] = button
        end
    end
    return out
end

local function press(caption)
    sent()
    StaticPopup_Hide("AZEROTHADMIN_CONFIRM_DIALOG")
    for _, button in ipairs(shownButtons()) do
        if button:GetText() == caption then
            button:Click()
            return
        end
    end
    error("no button " .. caption)
end

local target
local stockUnitName, stockUnitIsPlayer = UnitName, UnitIsPlayer
function UnitName(unit)
    if unit == "target" then
        return target
    end
    return stockUnitName(unit)
end
function UnitIsPlayer(unit)
    if unit == "target" then
        return target and 1 or nil
    end
    return stockUnitIsPlayer(unit)
end

ma_tabbutton_dctools:Click()
noNewErrors("the DC Tools tab opens")
ok(ma_dctoolsframe:IsVisible() and not ma_servercharts:IsVisible(), "it shows, and the Server tab does not")
ok(ma_dctoolsframe.target:GetText():find("no player", 1, true), "no target yet")

for index, category in ipairs(DCTools.CATEGORIES) do
    local captions, faults = {}, {}
    for _, entry in ipairs(category) do
        if captions[entry[1]] or #entry[1] > 20 or not entry[2]:find("^%.%l") or type(entry[3]) ~= "string" then
            faults[#faults + 1] = entry[1]
        end
        captions[entry[1]] = true
        local command = DCTools:BuildCommand(entry, "1", "Thrall")
        if not command or command:find("[{}]") then
            faults[#faults + 1] = entry[2]
        end
        if DCTools:GetTooltip(entry):find("[{}]") then
            faults[#faults + 1] = "tooltip of " .. entry[1]
        end
    end
    ok(#category <= BUTTONS and #faults == 0, category.name .. ": " .. #category .. " good entries "
        .. table.concat(faults, ", "))
    _G["ma_dctools_category" .. index]:Click()
    ok(#shownButtons() == #category and shownButtons()[1]:GetText() == category[1][1], category.name .. " fills the buttons")
end
ok(_G["ma_dctools_category" .. (#DCTools.CATEGORIES + 1)] == nil, "a button for every group")

ma_tabbutton_main:Click()
ma_tabbutton_dctools:Click()
ok(#shownButtons() == #DCTools.CATEGORIES[#DCTools.CATEGORIES], "unused buttons stay hidden after another tab")
noNewErrors("the groups")

ma_dctools_category1:Click()
press("Why")
ok(sent()[1] == ".dca layer why", "a command without a value")
press("Layers of a map")
ok(sent()[1] == ".dca layer info", "an optional value may be empty")
press("Go to layer")
ok(#sent() == 0, "a needed value may not")
typeInto(ma_dctools_value, " 750 ")
press("Layers of a map")
ok(sent()[1] == ".dca layer info 750", "the value goes into the command")
press("Open a layer")
ok(#sent() == 0 and StaticPopup_Visible("AZEROTHADMIN_CONFIRM_DIALOG"), "a command that changes something asks first")
ok(StaticPopup1.text:GetText():find(".dca layer open 750", 1, true), "and shows itself: " .. StaticPopup1.text:GetText())
StaticPopupDialogs.AZEROTHADMIN_CONFIRM_DIALOG.OnAccept()
ok(sent()[1] == ".dca layer open 750", "a yes sends it")

typeInto(ma_dctools_value, "2")
press("Move target")
ok(#sent() == 0 and not StaticPopup_Visible("AZEROTHADMIN_CONFIRM_DIALOG"), "without a target nothing is asked")
target = "Thrall"
SIM.FireEvent("PLAYER_TARGET_CHANGED")
ok(plain(ma_dctoolsframe.target:GetText()) == "Target: Thrall", "the tab names the target")
press("Move target")
StaticPopupDialogs.AZEROTHADMIN_CONFIRM_DIALOG.OnAccept()
ok(sent()[1] == ".dca layer move Thrall 2", "target and value")
ma_dctools_category2:Click()
typeInto(ma_dctools_value, "co +dps 100%")
press("Order")
ok(sent()[1] == ".playerbots exec Thrall co +dps 100%", "a percent sign stays")
StaticPopup_Hide("AZEROTHADMIN_CONFIRM_DIALOG")
UnitName, UnitIsPlayer = stockUnitName, stockUnitIsPlayer
noNewErrors("the commands")

-- ---------------------------------------------------------------------------------------------------------------
section("Locale files")
-- The TOC loads enUS only; the other locale files came through the same upstream merge and must at least compile,
-- and carry the keys the merge added, for the day one of them is switched on.
for _, locale in ipairs({ "deDE", "esES", "esMX", "frFR", "itIT", "koKR", "ptBR", "ptPT", "ruRU", "zhCN", "zhTW" }) do
    local file = ROOT .. "Locales/" .. locale .. "/" .. locale .. ".lua"
    local handle = io.open(file, "rb")
    local text = handle and handle:read("*a") or ""
    if handle then handle:close() end
    -- A UTF-8 byte order mark is fine for the client, not for load()
    local chunk, err = load((text:gsub("^\239\187\191", "")), "@" .. file)
    ok(chunk ~= nil, locale .. " compiles" .. (chunk and "" or (": " .. tostring(err))))
    ok(text:find("ma_MinimenuFreeMove", 1, true) ~= nil, locale .. " has the Free Move option's text")
end

T.Finish()
