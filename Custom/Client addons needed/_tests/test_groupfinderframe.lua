-- DC-MythicPlus Group Finder window (UI/GroupFinderFrame.lua +
-- UI/MatchmakingQueue.lua): builds the retail-style shell against the
-- stubbed 3.3.5 API and drives every view - the Dungeon Finder picker with
-- its expansion headers and tick boxes, the Raid Finder picker, the Premade
-- Groups home and listing rows, the PvP / Mythic+ / Spectate / Hinterland
-- panels, the queue status overlay, the ready-check dialog and the two
-- listing dialogs. wowsim resolves unknown widget methods to no-ops, so this
-- pins logic, data flow and which widgets exist, not the client API surface.
dofile("wowsim.lua")
_G.unpack = _G.unpack or table.unpack   -- 3.3.5 client global; Lua 5.4 moved it
local ROOT = os.getenv("DC_ADDON_ROOT") or [[K:\Dark-Chaos\DarkChaos-255-Master\Custom\Client addons needed\]]
local ADDON = ROOT .. [[DC-MythicPlus\]]
local pass, fail = 0, 0
local function ok(c, m) if c then pass = pass + 1; print("  PASS " .. m) else fail = fail + 1; print("  FAIL " .. m) end end

-- ---------------------------------------------------------------------------
-- Simulator extensions
-- ---------------------------------------------------------------------------
local Methods = getmetatable(CreateFrame("Frame")).__index
local TexMethods = getmetatable(CreateFrame("Frame"):CreateTexture()).__index
function Methods:GetName() return self._name end
function Methods:SetID(id) self._id = id end
function Methods:GetID() return self._id or 0 end
function Methods:SetFrameLevel(l) self._level = l end
function Methods:GetFrameLevel() return self._level or 1 end
function Methods:SetText(t) self._text = t end
function Methods:GetText() return self._text or "" end
function Methods:SetWidth(w) self._w = w end
function Methods:SetHeight(h) self._h = h end
function Methods:SetSize(w, h) self._w, self._h = w, h end
function Methods:GetWidth() return self._w or 300 end
function Methods:GetHeight() return self._h or 100 end
function Methods:SetPoint(...) self._point = { ... } end
function Methods:HookScript(k, fn)
    local prev = self._scripts[k]
    self._scripts[k] = function(...) if prev then prev(...) end; fn(...) end
end
function TexMethods:GetTexture() return self._tex and self._tex[1] end
-- Record each texture's draw layer and owner: the layering tests below need
-- them (3.3.5 has no sublevels, so the layer is the whole draw order).
local simCreateTexture = Methods.CreateTexture
function Methods:CreateTexture(name, layer, ...)
    local tex = simCreateTexture(self, name, layer, ...)
    tex._layer, tex._owner = layer, self
    self._textures = self._textures or {}
    table.insert(self._textures, tex)
    return tex
end

local simCreateFrame = CreateFrame
_G.CreateFrame = function(ftype, name, parent, tmpl)
    local f = simCreateFrame(ftype, name, parent, tmpl)
    f._name = name
    f._tmpl = tmpl
    if name then
        _G[name] = f
        -- Named stock templates expose their label as <name>Text.
        if tmpl == "UICheckButtonTemplate" then
            _G[name .. "Text"] = f:CreateFontString()
        end
    end
    return f
end

-- ---------------------------------------------------------------------------
-- Stock globals
-- ---------------------------------------------------------------------------
_G.UIParent = CreateFrame("Frame", "UIParent")
_G.GameTooltip = CreateFrame("GameTooltip", "GameTooltip")
_G.UISpecialFrames = {}
_G.SlashCmdList = {}
_G.tinsert = table.insert
_G.PlaySound = function() end
_G.UnitLevel = function() return 80 end
_G.UnitClass = function() return "Warrior", "WARRIOR" end
for _, n in ipairs({ "GameFontNormal", "GameFontHighlight", "GameFontNormalSmall", "GameFontHighlightSmall",
                     "GameFontNormalLarge", "GameFontDisable", "GameFontDisableSmall" }) do
    _G[n] = { GetFont = function() return "font", 12, "" end }
end
local menuButtons = {}
_G.UIDropDownMenu_CreateInfo = function() return {} end
_G.UIDropDownMenu_AddButton = function(info, level) table.insert(menuButtons, { info = info, level = level }) end
_G.UIDropDownMenu_Initialize = function(frame, fn) frame._init = fn end
_G.UIDropDownMenu_SetWidth = function() end
_G.UIDropDownMenu_SetText = function(frame, text) frame._ddtext = text end
_G.UIDropDownMenu_JustifyText = function() end
_G.CloseDropDownMenus = function() end
_G.GetItemInfo = function(id)
    if id == 40243 then
        return "Footwraps of Vile Deceit", nil, 4, 200, 80, "Armor", "Cloth", 1, "INVTYPE_FEET",
            "Interface\\Icons\\INV_Boots_Cloth_02"
    end
end
_G.GetCurrencyInfo = function() return nil end

-- Addon namespace + protocol stubs.
local requests = {}
_G.DCMythicPlusHUD = {
    GetMythicPlusDungeonList = function() return { { mapId = 574, name = "Utgarde Keep" } } end,
    ResolveMythicPlusDungeonArtCandidates = function() return nil end,
}
_G.DCAddonProtocol = {
    DecodeJSON = function(_, s) return nil end,
    GroupFinder = {
        GetQueueCatalog = function() table.insert(requests, "catalog") end,
        GetSystemInfo = function() table.insert(requests, "sysinfo") end,
        GetDungeonList = function() table.insert(requests, "dungeons") end,
        JoinQueue = function(...) table.insert(requests, { "join", ... }) end,
        LeaveQueue = function() table.insert(requests, "leave") end,
        RespondToProposal = function(id, accept) table.insert(requests, { "respond", id, accept }) end,
        Search = function(payload) table.insert(requests, { "search", payload }) end,
        GetSpectateList = function() table.insert(requests, "spectate") end,
    },
}
-- HinterlandBG.lua's messages (its own test is test_hinterlandhud.lua).
local hlbgHandlers, hlbgSent = {}, {}
_G.DCAddonProtocol.RegisterHandler = function(_, module, opcode, fn)
    if module == "HLBG" then hlbgHandlers[opcode] = fn end
end
_G.DCAddonProtocol.Send = function(_, module, opcode)
    if module == "HLBG" then table.insert(hlbgSent, opcode) end
end
_G.GetRealZoneText = function() return "Hinterland Battleground" end

dofile(ADDON .. [[HinterlandBG.lua]])
dofile(ADDON .. [[UI\GroupFinderFrame.lua]])
dofile(ADDON .. [[UI\MatchmakingQueue.lua]])
local GF = DCMythicPlusHUD.GroupFinder

local function shownRows()
    local n = 0
    for _, row in ipairs(GF.compactRowPool or {}) do
        if row:IsShown() then n = n + 1 end
    end
    return n
end

local function shownHeaders()
    local n = 0
    for _, header in ipairs(GF.compactHeaderPool or {}) do
        if header:IsShown() then n = n + 1 end
    end
    return n
end

local function rowFor(mapId)
    for _, row in ipairs(GF.compactRowPool or {}) do
        if row:IsShown() and row.entry and tonumber(row.entry.queueMapId) == mapId then
            return row
        end
    end
end

-- ---------------------------------------------------------------------------
print("== shell ==")
-- ---------------------------------------------------------------------------
local frame = GF:CreateMainFrame()
ok(frame ~= nil and GF.mainFrame == frame, "main frame built")
ok(GF.FRAME_WIDTH == 620 and GF.FRAME_HEIGHT == 500, "window is 620x500 (retail PVEFrame proportions, one size up)")
ok(frame.Portrait ~= nil and frame.TitleText ~= nil, "portrait + title present")
ok(GF.navInset ~= nil and GF.contentInset ~= nil and GF.contentPane ~= nil, "nav inset + content inset + pane")
local canvas = GF.navInset.bgTiles[1]._owner
ok(canvas ~= frame and canvas._level == math.max(frame:GetFrameLevel() - 1, 0),
    "background paint sits on a canvas one level under the window")
local canvasLayers, tilesInRange = {}, true
for _, tex in ipairs(canvas._textures or {}) do
    canvasLayers[tex._layer] = (canvasLayers[tex._layer] or 0) + 1
    if tex._layer ~= "ARTWORK" then
        for _, c in ipairs(tex._texcoord or { 2 }) do
            if c < 0 or c > 1 then tilesInRange = false end
        end
    end
end
ok(canvasLayers.BACKGROUND == 6 and canvasLayers.BORDER == 6 and canvasLayers.ARTWORK == 2,
    "canvas: 6 rock tiles, 6 marble tiles, then nav panel + content shade")
ok(tilesInRange, "fill tiles keep texcoords inside 0..1 (no sampler wrap)")
local discLayer
for _, tex in ipairs(frame._textures or {}) do
    if tex._point and tex._point[2] == frame.Portrait then discLayer = tex._layer end
end
ok(frame.Portrait._layer == "OVERLAY" and discLayer == "ARTWORK", "eye draws a layer above its dark disc")
ok(GF.retailNavButtons.dungeon.icon._layer == "ARTWORK" and GF.retailNavButtons.dungeon.ring._layer == "OVERLAY",
    "nav icon sits a layer under its gold ring")
local navCount = 0
for _ in pairs(GF.retailNavButtons or {}) do navCount = navCount + 1 end
ok(navCount == 4, "4 nav buttons (got " .. navCount .. ")")
local roleCount = 0
for _ in pairs(GF.compactRoleButtons or {}) do roleCount = roleCount + 1 end
ok(roleCount == 4, "4 role buttons (got " .. roleCount .. ")")
ok(GF.compactTypeDropdown ~= nil and GF.compactTypeDropdown._tmpl == "UIDropDownMenuTemplate", "Type is a stock dropdown")
ok(GF.compactDiffDropdown ~= nil and GF.compactDiffDropdown._tmpl == "UIDropDownMenuTemplate", "Difficulty is a stock dropdown")
ok(GF.compactPrimaryButton and GF.compactPrimaryButton._tmpl == "UIPanelButtonTemplate", "action button is a stock UIPanelButton")
local tabCount = 0
for _ in pairs(GF.bottomTabs or {}) do tabCount = tabCount + 1 end
ok(tabCount == 4 and GF.bottomTabs.finder._tmpl == "CharacterFrameTabButtonTemplate", "4 stock bottom tabs")
ok(GF.compactTypeMenu == nil and GF.compactTypeMenuCatcher == nil and GF.compactDiffButton == nil,
    "hand-rolled type menu and difficulty cycle button are gone")
ok(GF.COMPACT_OPTIONS.blizzardLFG == nil and GF.COMPACT_OPTIONS.blizzardPVP == nil
    and #GF.TYPE_MENU_BY_CONTEXT.dungeon == 2 and #GF.TYPE_MENU_BY_CONTEXT.premade == 6,
    "stock LFG / PvP entries dropped from the type menus")
ok(GF.bottomTabs.finder._level == math.max(GF.mainFrame:GetFrameLevel() - 1, 0),
    "bottom tabs sit one level under the frame's bottom border")
ok(GF.mainFrame._eyeFrame == 0 and GF.mainFrame._scripts.OnUpdate ~= nil, "portrait eye is the LFG flipbook")
GF.mainFrame._scripts.OnUpdate(GF.mainFrame, 0.3)
ok(GF.mainFrame._eyeFrame == 6, "eye advances one flipbook frame per 0.05s (got " .. tostring(GF.mainFrame._eyeFrame) .. ")")
ok(GF.compactRewardRow ~= nil and not GF.compactRewardRow:IsShown(), "daily reward line exists and starts hidden")
ok(UISpecialFrames[1] == "DCMythicPlusGroupFinderFrame", "closes on Escape")
ok(GF.compactSelectedKind == "dungeons" and GF.compactBrowserFrame:IsShown(), "opens on the Dungeon Finder picker")
ok(GF.retailContentTitle._text == "Dungeon Finder", "attic title names the view")
ok(GF.compactDiffDropdown:IsShown() and GF.compactTypeDropdown:IsShown(), "Specific Dungeons shows Type + Difficulty")
ok(requests[#requests] == "catalog", "picker asked the server for the queue catalog")

-- ---------------------------------------------------------------------------
print("== dungeon picker ==")
-- ---------------------------------------------------------------------------
GF:OnQueueCatalog({
    dungeons = {
        { mapId = 36,  name = "The Deadmines", expansion = 0, reqLevel = { 15, 15, 80 }, maxLevel = { 25, 25, 0 }, mplus = 0 },
        { mapId = 540, name = "Hellfire Ramparts", expansion = 1, reqLevel = { 60, 70, 80 }, maxLevel = { 65, 0, 0 }, mplus = 0 },
        { mapId = 574, name = "Utgarde Keep", expansion = 2, reqLevel = { 68, 80, 80 }, maxLevel = { 74, 0, 0 }, mplus = 1 },
        { mapId = 576, name = "The Nexus", expansion = 2, reqLevel = { 69, 80, 80 }, maxLevel = { 75, 0, 0 }, mplus = 1,
          lock = { "", "", "Not in this season's Mythic+ rotation" } },
    },
    raids = {
        -- Server raid difficulty enum: 0 = 10N, 1 = 25N, 2 = 10H, 3 = 25H.
        { mapId = 533, name = "Naxxramas", expansion = 2, options = { { d = 0, s = 10 }, { d = 3, s = 25 } } },
        { mapId = 409, name = "Molten Core", expansion = 0, options = { { d = 0, s = 40 } } },
    },
})
ok(shownRows() == 5, "Any Dungeon + 4 dungeons rendered (got " .. shownRows() .. ")")
ok(shownHeaders() == 3, "one expansion header per era (got " .. shownHeaders() .. ")")
local uk = rowFor(574)
ok(uk ~= nil and uk.check ~= nil and uk.check:IsShown(), "dungeon rows carry a checkbox")
ok(uk and uk.name._text == "Utgarde Keep", "row shows the plain dungeon name (no expansion tag)")
ok(uk and uk.meta._text == "68-74", "row shows the level bracket, not the difficulty word")
local any = rowFor(0)
ok(any ~= nil and any.check:IsShown(), "Any Dungeon row is a tick row too")
ok(GF.compactPrimaryButton._text == "Find Random Group", "no ticks = random queue label")
GF:CompactSelectRow(uk, uk.entry)
local ticks = GF:GetDungeonTickList()
ok(#ticks == 1 and ticks[1] == 574, "ticking a dungeon records it")
ok(GF.compactPrimaryButton._text == "Find Group (1 dungeon)", "label counts the ticked dungeons")
ok(uk.check._checked == true and any.check._checked == false, "checkbox states follow the tick set")
ok(not GF.compactCreateButton:IsShown(), "no Start a Group in the finder queue view")

GF:SetQueueDungeonDifficulty(1)
ok(GF.compactDiffDropdown._ddtext == "Heroic", "difficulty dropdown text follows the setting")
ok(rowFor(36) and rowFor(36).meta._text == "15-25", "heroic re-render keeps the level column")

GF:UpdateSystemInfo({ rewardEnabled = true, rewardItemId = 40243, rewardItemCount = 2 })
ok(GF.compactRewardRow:IsShown() and GF.compactRewardRow.text._text == "2x Footwraps of Vile Deceit",
    "daily reward line shows under the picker with the item")
ok(GF.mainFrame.StatusText._text ~= "Daily reward available", "reward no longer hijacks the status line")
ok(GF.compactListFrame._point and GF.compactListFrame._point[5] == GF.LIST_BOTTOM + 22,
    "list gives the reward line its room")

-- ---------------------------------------------------------------------------
print("== mythic+ picker ==")
-- ---------------------------------------------------------------------------
GF:SelectCompactType("mythic")
ok(shownRows() == 3, "Mythic+ lists Any + the 2 rotation dungeons (got " .. shownRows() .. ")")
ok(not GF.compactDiffDropdown:IsShown() and GF.compactTypeDropdown:IsShown(), "Mythic+ hides Difficulty, keeps Type")
local nexus = rowFor(576)
ok(nexus ~= nil and nexus.entry.locked == true, "server lock reason greys the row")
ok(GF.compactTypeDropdown._ddtext == "Mythic+", "type dropdown shows the same label as its menu entry")
ok(GF.compactRewardRow:IsShown(), "daily reward line stays on the Mythic+ picker")

-- ---------------------------------------------------------------------------
print("== raid picker ==")
-- ---------------------------------------------------------------------------
GF:SelectCompactType("raid")
ok(shownRows() == 1 and rowFor(533) ~= nil, "opens on 10 Normal: Naxxramas only (got " .. shownRows() .. ")")
ok(not GF.compactTypeDropdown:IsShown(), "Raid Finder has no Type row")
ok(GF.compactDiffDropdown:IsShown() and GF.compactDiffDropdown._ddtext == "10 Normal",
    "Raid Finder shows the Difficulty dropdown")
ok(GF.compactDiffDropdown._point[5] == GF.compactTypeDropdown._point[5],
    "Difficulty takes the place of the hidden Type row")
menuButtons = {}
GF.compactDiffDropdown._init(GF.compactDiffDropdown, 1)
ok(#menuButtons == 3 and menuButtons[1].info.text == "10 Normal" and menuButtons[2].info.text == "40 Normal"
    and menuButtons[3].info.text == "25 Heroic", "menu lists exactly the sizes and tiers the raids offer")
menuButtons[2].info.func()
ok(shownRows() == 1 and rowFor(409) ~= nil and GF.compactDiffDropdown._ddtext == "40 Normal",
    "40 Normal lists Molten Core")
menuButtons[3].info.func()
ok(GF.retailContentTitle._text == "Raid Finder", "attic title switches to Raid Finder")
local naxx25
for _, row in ipairs(GF.compactRowPool) do
    if row:IsShown() and row.entry.queueMapId == 533 and row.entry.queueSize == 25 then naxx25 = row end
end
ok(naxx25 ~= nil and not (naxx25.check and naxx25.check:IsShown()), "raid rows have no checkbox")
ok(naxx25 and naxx25.meta._text == "25 Heroic", "raid row names size + difficulty when the server sends no level")
GF:CompactSelectRow(naxx25, naxx25.entry)
ok(GF.compactSelectedEntry == naxx25.entry and naxx25.bg:IsShown(), "raid row single-selects with the select bar")
ok(GF.compactPrimaryButton._text == "Find Group", "raid picker keeps the plain Find Group label")
GF:SetQueueRaidMode(10)
ok(GF.compactSelectedEntry and GF.compactSelectedEntry.queueMapId == 533 and GF.compactSelectedEntry.queueSize == 10,
    "the picked raid stays picked at the new difficulty")
GF:SetQueueRaidMode(40)
ok(GF.compactSelectedEntry == nil, "a raid the new difficulty does not offer is not selected any more")
local joins = 0
local realJoin = DCAddonProtocol.GroupFinder.JoinQueue
DCAddonProtocol.GroupFinder.JoinQueue = function() joins = joins + 1 end
ok(GF:QueueForCurrent() == false and joins == 0, "Find Group does not queue for a raid that is not on screen")
DCAddonProtocol.GroupFinder.JoinQueue = realJoin

-- ---------------------------------------------------------------------------
print("== premade groups ==")
-- ---------------------------------------------------------------------------
GF:ShowRetailPremadeHome("mythic")
ok(GF.retailHomeFrame:IsShown() and not GF.compactBrowserFrame:IsShown(), "home shows the category list only")
ok(GF.compactPrimaryButton:IsShown() and GF.compactCreateButton:IsShown(), "home offers Find a Group + Start a Group")
ok(GF.compactPrimaryButton._text == "Find a Group", "home primary label")
local catCount = 0
for _ in pairs(GF.premadeCategoryButtons or {}) do catCount = catCount + 1 end
ok(catCount == #GF.PREMADE_CATEGORY_ORDER, "one banner per premade category")

GF:CompactPopulateGroups({
    { id = 11, dungeonName = "Utgarde Keep", leader = "Bob", needTank = 1, needHealer = 0, needDps = 2, level = 7 },
    { id = 12, dungeonName = "The Nexus", leader = "Alice", needTank = 0, needHealer = 1, needDps = 1, note = "chill run" },
}, "mythic")
GF:SelectCompactType("mythic")
ok(GF.retailNavContext == "premade" and GF.compactBrowserFrame:IsShown(), "category click opens the listing browser")
ok(shownRows() == 2 and shownHeaders() == 0, "2 listing rows, no expansion headers")
local first = GF.compactRowPool[1]
ok(first.sub:IsShown() and first.sub._text == "Bob", "listing row shows the leader on line 2")
ok(first.meta._text == "+7", "listing row shows the key level")
ok(first.roles:IsShown(), "listing row shows role counts")
ok(not (first.check and first.check:IsShown()), "listing rows have no checkbox")
ok(GF.retailContentTitle._text == "Premade Groups", "attic title stays Premade Groups in the listing view")
ok(not GF.compactRewardRow:IsShown() and GF.compactListFrame._point[5] == GF.LIST_BOTTOM,
    "no daily reward line on premade listings, list takes the room back")
GF:CompactSelectRow(first, first.entry)
ok(GF.compactPrimaryButton._text == "Apply", "selecting a listing turns the action into Apply")
ok(GF.compactCreateButton:IsShown(), "Start a Group stays available for premade listings")

-- ---------------------------------------------------------------------------
print("== other views ==")
-- ---------------------------------------------------------------------------
GF:ShowPvPPanel()
ok(GF.pvpPanel:IsShown() and not GF.compactBrowserFrame:IsShown(), "PvP panel replaces the browser")
ok(not GF.compactPrimaryButton:IsShown() and not GF.compactCreateButton:IsShown(), "PvP panel hides the action buttons")
ok(GF.retailContentTitle._text == "Player vs Player", "PvP attic title")

GF:ShowMythicPanel()
ok(GF.mythicPanel:IsShown() and not GF.pvpPanel:IsShown(), "Mythic+ panel replaces PvP")
ok(#GF.mythicPanel.runLines == 8, "Mythic+ panel has 8 best-run lines")
ok(not GF.compactPrimaryButton:IsShown(), "Mythic+ panel hides the action buttons")

GF:ShowSpectatePanel()
ok(GF.spectatePanel:IsShown() and not GF.mythicPanel:IsShown(), "Spectate panel replaces Mythic+")
ok(GF.compactPrimaryButton:IsShown() and GF.compactPrimaryButton._text == "Refresh", "Spectate action is Refresh")
local filterCount = 0
for _ in pairs(GF.spectatePanel.filterButtons) do filterCount = filterCount + 1 end
ok(filterCount == 4, "4 spectate filters")

GF:ShowHinterlandPanel()
ok(GF.hlbgPanel:IsShown() and not GF.spectatePanel:IsShown(), "Hinterland panel replaces Spectate")
ok(GF.compactPrimaryButton._text == "Join Queue", "Hinterland action is Join Queue")
do
    local panel, action = GF.hlbgPanel, GF.compactPrimaryButton
    local function has(text, needle) return type(text) == "string" and text:find(needle, 1, true) ~= nil end
    local function status() return panel.status:GetText() end
    local chat, oldChat = {}, _G.DEFAULT_CHAT_FRAME
    _G.DEFAULT_CHAT_FRAME = { AddMessage = function(_, m) table.insert(chat, m) end }
    GF:UpdateHinterlandPanel()
    ok(has(status(), "Asking the server") and has(panel.rules:GetText(), "runs out loses"),
        "before the first answer: a waiting line and the rules")

    hlbgHandlers[0x10]("0", "571", "0")
    hlbgHandlers[0x13]("0", "0", "0", "1", "1", "0", "2", "4")
    ok(has(status(), "Not in queue") and has(status(), "1 more needed to start") and #chat == 0,
        "not queued: how many are missing, nothing announced")
    ok(not has(status(), "State:"), "and no battle state: the server only knows the player's own battle")

    hlbgSent = {}
    GF:CompactPrimaryAction()
    ok(hlbgSent[1] == 0x04, "Join Queue asks for the queue")
    hlbgHandlers[0x13]("1", "0", "0", "2", "1", "1", "2", "4")
    ok(has(status(), "You are in the queue") and has(status(), "Players queued:|r 2") and not has(status(), "0 / 2"),
        "queued: the number of players, no made-up position")
    ok(has(status(), "Not known yet"), "an unknown wait is called unknown  <-- used to read Starting soon!")
    ok(has(chat[#chat], "You have joined") and action._text == "Leave Queue", "the join is announced, the button leaves")
    hlbgHandlers[0x13]("1", "0", "95", "2", "1", "1", "2", "4")
    ok(has(status(), "1 min 35 sec"), "a known wait is shown")

    local lines = #chat
    hlbgHandlers[0x10]("3", "1411", "600")
    hlbgHandlers[0x13]("1", "0", "0", "0", "0", "0", "2", "1")
    ok(has(status(), "You are in the battle") and has(status(), "Battle in progress") and not action:IsShown(),
        "in the match: no queue text and no queue button")
    ok(#chat == lines, "the start of the battle is not announced as leaving the queue")
    hlbgHandlers[0x17]("6", "4", "0", "1")
    GF:UpdateHinterlandPanel()
    ok(has(panel.rules:GetText(), "Fog:|r Creatures") and has(panel.rules:GetText(), "Storm:|r Damage taken"),
        "the rules explain every active affix")

    hlbgHandlers[0x10]("0", "0", "0")
    ok(action:IsShown() and action._text == "Join Queue", "after the match the player can queue again")
    hlbgHandlers[0x13]("1", "0", "0", "1", "1", "0", "2", "4")
    hlbgSent = {}
    GF:CompactPrimaryAction()
    hlbgHandlers[0x13]("0", "0", "0", "0", "0", "0", "2", "4")
    ok(hlbgSent[1] == 0x05 and has(chat[#chat], "no longer in the Hinterland BG queue")
        and has(status(), "Be the first to join"), "Leave Queue leaves and says so")

    GF.mainFrame:Show()
    GF:ToggleHinterland()
    ok(not GF.mainFrame:IsShown(), "the toggle closes the window on this panel")
    GF:ToggleHinterland()
    ok(GF.mainFrame:IsShown() and panel:IsShown(), "and opens it there again")
    _G.DEFAULT_CHAT_FRAME = oldChat
end
ok(GF.bottomTabs.pvp.isActive == true, "Hinterland lights the PvP tab")

GF.retailNavContext = nil
GF:SelectCompactType("dungeons")
ok(GF.compactBrowserFrame:IsShown() and not GF.hlbgPanel:IsShown(), "back to the Dungeon Finder picker")
ok(GF.bottomTabs.finder.isActive == true, "Dungeons & Raids tab active again")

-- ---------------------------------------------------------------------------
print("== queue + ready check ==")
-- ---------------------------------------------------------------------------
GF:OnQueueJoined({ category = 1 })
ok(GF.queueStatusFrame ~= nil and GF.queueStatusFrame:IsShown(), "queue status overlay shown on join")
ok(GF.queueStatusFrame.leaveBtn._tmpl == "UIPanelButtonTemplate", "Leave Queue is a stock button")

GF:OnQueueProposal({ proposalId = 9, category = 1, dungeonId = 574, difficulty = 1, raidSize = 0,
                     role = "Tank", size = 5, accepted = 2, timeout = 40 })
local prop = GF.queueProposalFrame
ok(prop ~= nil and prop:IsShown(), "ready-check dialog shown")
ok(prop.instanceName._text == "Utgarde Keep", "ready check names the dungeon from the catalog")
ok(prop.instanceInfo._text == "Heroic Dungeon", "ready check shows the difficulty")
ok(prop.roleLine._text:find("Tank") ~= nil, "ready check shows the assigned role")
ok(prop.accepted._text == "2 / 5 accepted", "backfilled bots count as accepted")
GF:RespondToQueueProposal(true)
ok(prop.acceptBtn._enabled == false and prop.declineBtn._enabled == false, "accepting locks both buttons")
ok(requests[#requests][1] == "respond" and requests[#requests][2] == 9 and requests[#requests][3] == true,
    "accept reached the server with the proposal id")

GF:OnQueueProposal({ proposalId = 10, category = 2, dungeonId = 533, difficulty = 3, raidSize = 25,
                     role = "Healer", size = 25, accepted = 0, timeout = 40 })
ok(prop.instanceName._text == "Naxxramas" and prop.instanceInfo._text == "25 Heroic", "raid proposal shows size + difficulty")

GF:OnQueueLeft({})
ok(not GF.queueStatusFrame:IsShown(), "leaving hides the overlay")

-- ---------------------------------------------------------------------------
print("== dialogs ==")
-- ---------------------------------------------------------------------------
GF:ShowApplicationDialog(11, "Utgarde Keep")
ok(GF.appDialog ~= nil and GF.appDialog:IsShown(), "apply dialog shown")
ok(GF.appDialog.title._text == "Apply to Utgarde Keep", "apply dialog names the listing")
GF:ShowCompactCreateDialog("mythic")
ok(GF.compactCreateDialog ~= nil and GF.compactCreateDialog:IsShown(), "create dialog shown")
ok(GF.compactCreateDialog.title._text == "Create Mythic+", "create dialog names the category")

-- ---------------------------------------------------------------------------
print("== eras and order ==")
-- ---------------------------------------------------------------------------
-- 3.3.5's Map.dbc knows no expansion above 2, so the server sends every newer map as WotLK and DarkChaos's own
-- as Classic; the finder regroups them (GF.ERAS, GF:InstanceExpansion).
ok(GF:InstanceExpansion(669, 2) == 3 and GF:InstanceExpansion("671", "2") == 3, "Cata map ids regroup to era 3")
ok(GF:InstanceExpansion(1136, 2) == 4 and GF:InstanceExpansion(1712, 2) == 5 and GF:InstanceExpansion(2296, 2) == 6
    and GF:InstanceExpansion(824, 0) == 7 and GF:InstanceExpansion(249, 0) == 2,
    "Pandaria, Legion, Shadowlands, DarkChaos and Onyxia regroup too")
ok(GF:InstanceExpansion(631, 2) == 2 and GF:InstanceExpansion(533, nil) == 2 and GF:InstanceExpansion(409, 0) == 0,
    "other maps keep the server's era (WotLK when missing)")

local function shownHeaderTexts()
    local texts = {}
    for _, header in ipairs(GF.compactHeaderPool or {}) do
        if header:IsShown() then table.insert(texts, header.text._text) end
    end
    return table.concat(texts, ", ")
end
local function shownMaps()
    local maps = {}
    for _, row in ipairs(GF.compactRowPool) do
        if row:IsShown() then table.insert(maps, row.entry.queueMapId) end
    end
    return table.concat(maps, " ")
end
local function raidOptions(level, lock)
    return { { d = 0, s = 10, level = level, lock = lock }, { d = 1, s = 25, level = level, lock = lock },
        { d = 2, s = 10, level = level, lock = lock }, { d = 3, s = 25, level = level, lock = lock } }
end

GF.retailNavContext = nil
GF.queueRaidMode = nil
GF:OnQueueCatalog({
    dungeons = {
        { mapId = 823, name = "Crescent Grove", expansion = 0, reqLevel = { 88, 125, 130 }, maxLevel = { 0, 0, 0 } },
        { mapId = 389, name = "Ragefire Chasm", expansion = 0, reqLevel = { 8, 80, 80 }, maxLevel = { 0, 0, 0 } },
        { mapId = 36, name = "Deadmines", expansion = 0, reqLevel = { 10, 80, 80 }, maxLevel = { 0, 0, 0 } },
        { mapId = 1477, name = "Halls of Valor", expansion = 2, reqLevel = { 244, 255, 255 }, maxLevel = { 0, 0, 0 } },
        { mapId = 1456, name = "Eye of Azshara", expansion = 2, reqLevel = { 230, 255, 255 }, maxLevel = { 0, 0, 0 } },
        { mapId = 960, name = "Temple of the Jade Serpent", expansion = 2, reqLevel = { 190, 230, 230 }, maxLevel = { 0, 0, 0 } },
        { mapId = 725, name = "The Stonecore", expansion = 2, reqLevel = { 126, 130, 230 }, maxLevel = { 0, 0, 0 } },
        { mapId = 574, name = "Utgarde Keep", expansion = 2, reqLevel = { 65, 80, 80 }, maxLevel = { 0, 0, 0 } },
    },
    raids = {
        -- Sizes as a server built before 2026-12-25 sends them: guessed from the difficulty id.
        { mapId = 409, name = "Molten Core", expansion = 0, options = { { d = 0, s = 10 } } },
        { mapId = 580, name = "The Sunwell", expansion = 1, options = { { d = 0, s = 10 } } },
        { mapId = 819, name = "Timbermaw Hold", expansion = 0,
          options = { { d = 0, s = 10 }, { d = 1, s = 25 }, { d = 2, s = 10 } } },
        { mapId = 1712, name = "Antorus, the Burning Throne", expansion = 2,
          options = raidOptions(255, "Requires level 255") },
        { mapId = 1520, name = "The Emerald Nightmare", expansion = 2, options = raidOptions(1, "") },
        { mapId = 1136, name = "Siege of Orgrimmar", expansion = 2, options = raidOptions(1, "") },
        { mapId = 1098, name = "Throne of Thunder", expansion = 2, options = raidOptions(1, "") },
        { mapId = 631, name = "Icecrown Citadel", expansion = 2, options = raidOptions(1, "") },
        { mapId = 249, name = "Onyxia's Lair", expansion = 0, options = { { d = 0, s = 10 }, { d = 1, s = 25 } } },
        { mapId = 533, name = "Naxxramas", expansion = 2, options = { { d = 0, s = 10 }, { d = 1, s = 25 } } },
    },
})
GF.queueDungeonDifficulty = 0
GF:SelectCompactType("dungeons")
ok(shownHeaderTexts() == "Classic, Wrath of the Lich King, DarkChaos, Cataclysm, Mists of Pandaria, Legion",
    "dungeon headers in era order (got " .. shownHeaderTexts() .. ")")
ok(shownMaps() == "0 389 36 574 823 725 960 1456 1477", "dungeons by era, then level (got " .. shownMaps() .. ")")
GF:SetQueueDungeonDifficulty(1)
ok(shownMaps() == "0 389 36 574 823 725 960 1456 1477",
    "Heroic keeps the levelling order where the level is the same (got " .. shownMaps() .. ")")
GF:SetQueueDungeonDifficulty(0)

GF:SelectCompactType("raid")
menuButtons = {}
GF.compactDiffDropdown._init(GF.compactDiffDropdown, 1)
local modeTexts = {}
for _, b in ipairs(menuButtons) do table.insert(modeTexts, b.info.text) end
ok(table.concat(modeTexts, ", ")
    == "10 Normal, 20 Normal, 25 Normal, 40 Normal, 10 Heroic, 20 Heroic, 25 Heroic, 20 Mythic",
    "raid difficulties with the real sizes (got " .. table.concat(modeTexts, ", ") .. ")")
ok(shownHeaderTexts() == "Wrath of the Lich King, Mists of Pandaria, Legion",
    "raid headers in era order (got " .. shownHeaderTexts() .. ")")
ok(shownMaps() == "533 249 631 1098 1136 1520 1712", "raids in release order, one row each (got " .. shownMaps() .. ")")
local antorus = rowFor(1712)
ok(antorus.entry.locked and antorus.meta._text == "255+", "a locked raid is greyed and shows its level")
GF:SetQueueRaidMode(25)
ok(shownMaps() == "580 533 249 631 1098 1136 1520 1712", "25 Normal has the Sunwell (got " .. shownMaps() .. ")")
GF:SetQueueRaidMode(220)
local timbermaw = rowFor(819)
ok(shownRows() == 1 and timbermaw.entry.queueDifficulty == 2 and timbermaw.entry.queueSize == 20
    and timbermaw.entry.difficultyName == "20 Mythic", "20 Mythic queues Timbermaw Hold at difficulty 2")
GF.queueRaidMode = nil

print("== Cataclysm era ==")
GF.retailNavContext = nil
GF:OnQueueCatalog({
    dungeons = {
        { mapId = 574, name = "Utgarde Keep", expansion = 2, reqLevel = { 68, 80, 80 }, maxLevel = { 74, 0, 0 } },
        { mapId = 725, name = "The Stonecore", expansion = 2, reqLevel = { 126, 130, 130 }, maxLevel = { 130, 0, 0 } },
    },
    raids = {
        { mapId = 669, name = "Blackwing Descent", expansion = 2, options = { { d = 0, s = 10 }, { d = 1, s = 25 } } },
        { mapId = 631, name = "Icecrown Citadel", expansion = 2, options = { { d = 0, s = 10 } } },
    },
})
ok(GF.queueCatalog.raids[1].expansion == 3 and GF.queueCatalog.raids[2].expansion == 2
    and GF.queueCatalog.dungeons[2].expansion == 3, "queue catalog entries carry the regrouped era")
GF:SelectCompactType("raid")
ok(shownHeaderTexts() == "Wrath of the Lich King, Cataclysm",
    "raid picker: WotLK header, then Cataclysm (got " .. shownHeaderTexts() .. ")")
ok(shownMaps() == "631 669", "ICC sorts before Blackwing Descent (got " .. shownMaps() .. ")")
local bwdTarget
for _, t in ipairs(GF:GetQueueTargets("raid")) do
    if t.mapId == 669 then bwdTarget = t end
end
ok(bwdTarget and bwdTarget.name:find("[Cata]", 1, true) == 11, "Blackwing Descent carries the [Cata] tag")

-- Raid tab list (SMSG_RAID_LIST, server order = its expansion, then name).
_G.wipe = _G.wipe or function(t) for k in pairs(t) do t[k] = nil end return t end  -- 3.3.5 client global
dofile(ADDON .. [[UI\RaidTab.lua]])
GF:UpdateRaidList({
    { id = 409, name = "Molten Core", mapId = 409, era = 0, minDiff = 0, maxDiff = 0 },
    { id = 669, name = "Blackwing Descent", mapId = 669, era = 2, minDiff = 0, maxDiff = 3 },
    { id = 631, name = "Icecrown Citadel", mapId = 631, era = 2, minDiff = 0, maxDiff = 3 },
    { id = 533, name = "Naxxramas", mapId = 533, era = 2, minDiff = 0, maxDiff = 1 },
    { id = 671, name = "The Bastion of Twilight", mapId = 671, era = 2, minDiff = 0, maxDiff = 3 },
})
local order = {}
for _, r in ipairs(GF:GetRaidCatalog()) do table.insert(order, r.mapId .. ":" .. r.era) end
ok(table.concat(order, " ") == "409:0 533:2 631:2 669:3 671:3",
    "raid list re-sorted so each era is one block (got " .. table.concat(order, " ") .. ")")

GF:ShowCompactCreateDialog("raid")
local drop = GF.compactCreateDialog.targetDrop
menuButtons = {}
drop._init(drop, 1)
ok(#menuButtons == 3 and menuButtons[3].info.text == "Cataclysm" and menuButtons[3].info.value == 3,
    "create dialog: one submenu per era with raids, none for The Burning Crusade")
menuButtons = {}
_G.UIDROPDOWNMENU_MENU_VALUE = 3
drop._init(drop, 2)
ok(#menuButtons == 2 and menuButtons[1].info.text == "Blackwing Descent"
    and menuButtons[2].info.text == "The Bastion of Twilight", "Cataclysm submenu lists the Cata raids")
_G.UIDROPDOWNMENU_MENU_VALUE = 2
menuButtons = {}
drop._init(drop, 2)
ok(#menuButtons == 2, "WotLK submenu keeps only the WotLK raids (got " .. #menuButtons .. ")")

print("")
print(string.format("RESULT: %d passed, %d failed", pass, fail))
os.exit(fail == 0 and 0 or 1)
