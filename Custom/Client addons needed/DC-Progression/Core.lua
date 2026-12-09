--[[
    DC-Progression Core.lua
    =======================

    One window for the long road through Dark Chaos:

    - Overview: what the account is working on, from DC-Welcome's progress data and the parts below.
    - Path of Chaos: the book of tasks and milestones that pay Shop Points (server module PATH).
    - Prestige talents, the reward track and feats (server module PRES).

    Each part keeps its own server module and its own data file. This addon only puts them behind
    one window; nothing here changes what goes over the wire.

    This file holds the namespace, the page registry the window is built from, the load and login
    hooks, the slash commands and the hand-over from the standalone DC-Path addon this one replaces.
]]

DCProgression = DCProgression or {}
local P = DCProgression

P.VERSION = "1.0.0"
P.ADDON_NAME = "DC-Progression"

-- id -> page definition, and the same definitions in tab order.
P.pages = {}
P.pageOrder = {}

local loadHooks = {}
local openHooks = {}
local changeListeners = {}

local function Print(text)
    DEFAULT_CHAT_FRAME:AddMessage("|cffFFCC00Progression:|r " .. text)
end
P.Print = Print

-- The saved variables arrive after the files have run, just before ADDON_LOADED. Anything kept
-- in them is reached through here, so nothing holds the table the client is about to replace.
function P:GetDB()
    if type(DCProgressionDB) ~= "table" then
        DCProgressionDB = {}
    end
    return DCProgressionDB
end

-- ============================================================================
-- Pages
-- ============================================================================

--[[
    A page definition:
        id          key, used by Open/Toggle and the slash commands
        order       tab position, top to bottom
        title       the window title while the page shows
        tabTooltip  the side tab's tooltip (title when absent)
        icon        tab and portrait icon: a bare icon name or a full path
        create      function(page) builds the page into a frame that covers the window
        refresh     function(page) draws it; called only while it is the page on screen
        badge       function() -> true when the tab should carry the "something new" mark
]]
function P:RegisterPage(def)
    self.pages[def.id] = def
    self.pageOrder[#self.pageOrder + 1] = def
    table.sort(self.pageOrder, function(a, b)
        return a.order < b.order
    end)
end

-- Opening the window runs these: each part asks the server for what it shows.
function P:OnOpen(func)
    openHooks[#openHooks + 1] = func
end

function P:RunOpenHooks()
    for _, func in ipairs(openHooks) do
        func()
    end
end

-- ADDON_LOADED for this addon: the saved variables are in place.
function P:OnLoad(func)
    loadHooks[#loadHooks + 1] = func
end

-- Other addons follow changes through this, DC-Welcome's Progress tab among them. A listener
-- gets the name of the part that changed ("path", "prestige" or "progress").
function P:OnChange(func)
    changeListeners[#changeListeners + 1] = func
end

-- Data changed: redraw what is on screen and tell the listeners. A listener that fails is
-- reported and does not stop the others.
function P:NotifyChanged(source)
    if self.RefreshWindow then
        self:RefreshWindow()
    end
    for _, func in ipairs(changeListeners) do
        local ok, err = pcall(func, source)
        if not ok then
            geterrorhandler()(err)
        end
    end
end

-- ============================================================================
-- The standalone DC-Path addon
-- ============================================================================

--[[
    The Path of Chaos shipped as its own addon before this one. A player who copies the new
    folders over the old ones keeps DC-Path, and the protocol keeps every handler registered for
    an opcode, so both copies would take each message: two toasts, two chat lines.

    DC-Path is an optional dependency, so when it is there it has loaded before this file runs.
    Its handlers come off here, before Path\Data.lua registers this addon's, its global is
    dropped, and it is switched off for the next session.
]]
local PATH_HANDLERS = { "SMSG_CATALOG", "SMSG_CATALOG_CURRENT", "SMSG_STATE", "SMSG_TASK_UPDATE", "SMSG_CLAIM_RESULT" }

local function RetireStandalonePath()
    if not IsAddOnLoaded("DC-Path") and rawget(_G, "DCPath") == nil then
        return
    end

    local protocol = rawget(_G, "DCAddonProtocol")
    if protocol and protocol.UnregisterHandler and protocol.Module and protocol.Opcode and protocol.Opcode.Path then
        for _, name in ipairs(PATH_HANDLERS) do
            protocol:UnregisterHandler(protocol.Module.PATH, protocol.Opcode.Path[name])
        end
    end

    DCPath = nil
    if DisableAddOn then
        DisableAddOn("DC-Path")
    end
    P.retiredStandalonePath = true
end

RetireStandalonePath()

-- ============================================================================
-- Events
-- ============================================================================

local events = CreateFrame("Frame")
events:RegisterEvent("ADDON_LOADED")
events:RegisterEvent("PLAYER_ENTERING_WORLD")
events:SetScript("OnEvent", function(self, event, addonName)
    if event == "ADDON_LOADED" then
        if addonName == P.ADDON_NAME then
            self:UnregisterEvent("ADDON_LOADED")
            for _, func in ipairs(loadHooks) do
                func()
            end
        end
        return
    end

    self:UnregisterEvent("PLAYER_ENTERING_WORLD")
    if P.retiredStandalonePath then
        Print("The Path of Chaos is part of DC-Progression now. The old DC-Path addon has been switched off;"
            .. " its folder can be deleted.")
    end
end)

-- ============================================================================
-- Slash commands
-- ============================================================================

SLASH_DCPROGRESSION1 = "/progression"
SLASH_DCPROGRESSION2 = "/dcprogression"
SlashCmdList["DCPROGRESSION"] = function()
    P:Toggle("overview")
end

SLASH_DCPATH1 = "/path"
SLASH_DCPATH2 = "/dcpath"
SlashCmdList["DCPATH"] = function()
    P:Toggle("path")
end

SLASH_DCPRESTIGETALENTS1 = "/ptalents"
SLASH_DCPRESTIGETALENTS2 = "/prestigetalents"
SlashCmdList["DCPRESTIGETALENTS"] = function()
    P:Toggle("talents")
end
