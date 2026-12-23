--[[
    DC-Professions Orders.lua
    =========================

    The crafting orders page: the server's crafting orders board (PROF module, dc_professions_orders.cpp).
    Two views, switched across the top:

    - Orders board: the open orders, newest first, twelve to a page as the server sends them. Filters for
      every order, the ones you can fill (you know the recipe) and your own, and by profession. The
      selected order shows its product, the reagents deposited with it, the tip, who asked and the time
      left. Fill it (a crafter at the board who knows the recipe) or cancel it (your own, from anywhere).
    - New order: the recipes a profession takes orders for (its 80-160 tier: one product and nothing
      else), with search. The selected recipe shows its reagents against your bags, a tip in gold, the
      posting fee and Post. Posting takes the reagents, the tip and the fee from your bags at once.

    Posting and filling happen at the Crafting Orders board in the Jade Forest, whose clerk's gossip
    opens this page; browsing and cancelling work anywhere. The server checks everything again: the page
    only greys out what it would refuse. A filled order comes to its requester by mail, with the
    crafter's name on it and perhaps as a Masterwork; the tip goes to the crafter by mail. An order
    that no player fills within the server's bot delay is filled by a bot, and its tip comes back with
    the product. An order that expires (or is cancelled) mails its reagents and tip back.

    The recipes come once per profession and stay in DCProfessionsDB with the server's revision: later
    sessions only ask whether they are still current. While the page is open the board refreshes every
    30 seconds, and after every post, fill, cancel and notice.
]]

local P = DCProfessions
local UI = P.UI

local HEADER_TOP, HEADER_HEIGHT = -44, 62
local PANEL_TOP = -112
local PANEL_HEIGHT = 412
local LIST_X, LIST_WIDTH = 22, 330
local DETAIL_X, DETAIL_WIDTH = 362, 376
local ORDER_ROWS, ORDER_ROW_HEIGHT, ORDER_ROWS_TOP = 12, 30, -10
local RECIPE_ROWS, RECIPE_ROW_HEIGHT, RECIPE_ROWS_TOP = 21, 16, -36
local MAX_REAGENTS = 8
local REAGENT_WIDTH, REAGENT_HEIGHT = 172, 34
-- Five digits of gold: the most a tip can be (100000 gold) still fits the server's 32-bit copper.
local MAX_TIP_LETTERS = 5
local PAGE_ICON = "Interface\\Icons\\INV_Misc_Note_06"
local UNKNOWN_ICON = "Interface\\Icons\\INV_Misc_QuestionMark"
local RED = { 1, 0.25, 0.25 }

-- The automatic list request (page shown, the 30-second refresh) waits this long after the last one.
local LIST_MIN_INTERVAL = 2
local POLL_INTERVAL = 30
-- A post, fill or cancel without an answer stops holding its buttons after this long.
local BUSY_TIMEOUT = 10

local FILTER_ALL, FILTER_CAN_FILL, FILTER_MINE = 0, 1, 2
local FILTERS = {
    { value = FILTER_ALL, text = "All orders" },
    { value = FILTER_CAN_FILL, text = "Orders I can fill" },
    { value = FILTER_MINE, text = "My orders" },
}
local FLAG_MINE, FLAG_CAN_FILL = 1, 2

-- The item quality colours of the 3.3.5 client.
local QUALITY_COLORS = {
    [0] = { 0.62, 0.62, 0.62 }, [1] = { 1, 1, 1 }, [2] = { 0.12, 1, 0 }, [3] = { 0, 0.44, 0.87 },
    [4] = { 0.64, 0.21, 0.93 }, [5] = { 1, 0.5, 0 }, [6] = { 0.9, 0.8, 0.5 }, [7] = { 0.9, 0.8, 0.5 },
}

-- The board's opcodes, for a DC-AddonProtocol whose DCOpcodes.lua is older than the board.
local OPCODES = {
    CMSG_ORDER_RECIPES = 0x02, CMSG_ORDER_LIST = 0x03, CMSG_ORDER_POST = 0x04, CMSG_ORDER_FILL = 0x05,
    CMSG_ORDER_CANCEL = 0x06, SMSG_ORDER_RECIPES = 0x11, SMSG_ORDER_LIST = 0x12, SMSG_ORDER_RESULT = 0x13,
    SMSG_ORDER_NOTICE = 0x14, SMSG_ORDERS_OPEN = 0x15,
}

local function Opcode(protocol, name)
    return protocol.Opcode.Professions[name] or OPCODES[name]
end

--[[
    P.orders, the page's state:
        mode                "board" or "new"
        filter, skill, page what the board lists (skill 0: every profession)
        list                the last SMSG_ORDER_LIST: { enabled, board, mine, max, fee, maxTip, botFill, page,
                            pages, total, skills, orders, now, at } (at: GetTime() when it came; now: server time
                            then; botFill: minutes after which a bot fills an open order, 0 when bots never do)
                            order = { id, spell, skill, item, tip, expires, flags, requester }
        selected            the order shown on the right (id)
        newSkill            the profession "New order" lists
        search, offset      its search and scroll position
        spell               the recipe shown on the right
        catalogs[skill]     { rev, list, bySpell }: the recipes a profession takes orders for
        names[item]         { name, quality }: item names the catalogs carry, until the item cache has them
        result              { text, ok }: the last answer to a post, fill or cancel, or a notice
        busyAt              GetTime() of a post, fill or cancel still unanswered
        unansweredSince     GetTime() of the first list request still without an answer
        closeGossipUntil    GetTime() until which the clerk's gossip, about to show, is closed as it opens
]]
local O = {
    mode = "board", filter = FILTER_ALL, skill = 0, page = 1, search = "", offset = 0,
    catalogs = {}, names = {}, staging = {}, asked = {}, answered = {}, req = 0,
}
P.orders = O

local function Redraw()
    if P:IsOpen() and P.currentPage == "orders" then
        P:RefreshWindow()
    end
end

-- ============================================================================
-- Reads
-- ============================================================================

local function ItemName(item)
    local name = GetItemInfo and GetItemInfo(item)
    if name then
        return name
    end
    local known = O.names[item]
    return known and known.name or ("item " .. tostring(item))
end

local function ItemColor(item)
    local quality
    if GetItemInfo then
        quality = select(3, GetItemInfo(item))
    end
    if not quality then
        local known = O.names[item]
        quality = known and known.quality
    end
    return QUALITY_COLORS[quality or 1] or QUALITY_COLORS[1]
end

local function ItemIcon(item)
    return GetItemIcon and GetItemIcon(item) or UNKNOWN_ICON
end

local function ProfessionName(skill)
    local def = P.byId[skill]
    return def and def.name or ("Profession " .. tostring(skill))
end

-- "5g 20s", "50s", "0c"
local function MoneyText(copper)
    copper = math.max(0, math.floor(copper or 0))
    local gold, silver, rest = math.floor(copper / 10000), math.floor((copper % 10000) / 100), copper % 100
    local parts = {}
    if gold > 0 then
        parts[#parts + 1] = gold .. "|cffffd700g|r"
    end
    if silver > 0 then
        parts[#parts + 1] = silver .. "|cffc7c7cfs|r"
    end
    if rest > 0 or #parts == 0 then
        parts[#parts + 1] = rest .. "|cffeda55fc|r"
    end
    return table.concat(parts, " ")
end
P.MoneyText = MoneyText

-- "1 day 4 hrs", "3 hrs 20 min", "12 min", "moments": started minutes count as whole ones.
local function TimeLeftText(seconds)
    if seconds <= 0 then
        return "moments"
    end
    local total = math.ceil(seconds / 60)
    local days = math.floor(total / 1440)
    local hours = math.floor((total % 1440) / 60)
    local minutes = total % 60
    if days > 0 then
        return days .. (days == 1 and " day " or " days ") .. hours .. " hrs"
    elseif hours > 0 then
        return hours .. " hrs " .. minutes .. " min"
    end
    return minutes .. " min"
end

-- Seconds an order has left, counted from the server's clock when the list came.
local function SecondsLeft(order)
    local list = O.list
    return math.max(0, order.expires - list.now - (GetTime() - list.at))
end

local function FindOrder(id)
    if not O.list or not id then
        return nil
    end
    for _, order in ipairs(O.list.orders) do
        if order.id == id then
            return order
        end
    end
    return nil
end

local function IsBusy()
    return O.busyAt ~= nil and GetTime() - O.busyAt < BUSY_TIMEOUT
end

local function Money()
    return GetMoney and GetMoney() or 0
end

-- How many orders of a recipe the bags hold the reagents for.
local function ReagentSets(recipe)
    local sets
    for _, reagent in ipairs(recipe.reagents) do
        local have = GetItemCount and GetItemCount(reagent.item) or 0
        local fits = math.floor(have / math.max(1, reagent.count))
        sets = sets and math.min(sets, fits) or fits
    end
    return sets or 0
end

-- ============================================================================
-- Recipes a profession takes orders for
-- ============================================================================

--[[
    From the rows the server sends (and DCProfessionsDB keeps as they came):
        { rev, r = { { spell, item, min, max, { reagent, count, ... } } }, n = { { item, name, quality } } }
    to { rev, list = { recipe, ... } (the server's order: by product name), bySpell }, recipe =
    { spell, item, min, max, reagents = { { item, count } } }.
]]
local function BuildCatalog(raw)
    local catalog = { rev = raw.rev or 0, list = {}, bySpell = {} }
    for _, entry in ipairs(type(raw.n) == "table" and raw.n or {}) do
        if type(entry) == "table" and entry[1] and entry[2] then
            O.names[entry[1]] = { name = entry[2], quality = entry[3] }
        end
    end
    for _, row in ipairs(type(raw.r) == "table" and raw.r or {}) do
        if type(row) == "table" and row[1] and row[2] then
            local recipe = {
                spell = row[1], item = row[2], min = row[3] or 1, max = row[4] or row[3] or 1, reagents = {},
            }
            local reagents = type(row[5]) == "table" and row[5] or {}
            for position = 1, #reagents - 1, 2 do
                recipe.reagents[#recipe.reagents + 1] = { item = reagents[position], count = reagents[position + 1] }
            end
            catalog.list[#catalog.list + 1] = recipe
            catalog.bySpell[recipe.spell] = recipe
        end
    end
    return catalog
end

local function SavedCatalogs()
    local db = P:GetDB()
    if type(db.orderCatalogs) ~= "table" then
        db.orderCatalogs = {}
    end
    return db.orderCatalogs
end

function P:GetOrderCatalog(skill)
    local catalog = O.catalogs[skill]
    if catalog then
        return catalog
    end
    local raw = SavedCatalogs()[skill]
    if type(raw) == "table" then
        catalog = BuildCatalog(raw)
        O.catalogs[skill] = catalog
    end
    return catalog
end

local function StoreCatalog(skill, raw)
    O.answered[skill] = true
    SavedCatalogs()[skill] = raw
    O.catalogs[skill] = BuildCatalog(raw)
end

-- Once a session per profession: the server answers "current" when the one held is. Asked again when the answer
-- (or a page of it) got lost.
local CATALOG_TIMEOUT = 15

local function RequestCatalog(skill)
    local protocol = P.Protocol()
    if not protocol or not skill or skill == 0 or O.answered[skill] then
        return
    end
    local now = GetTime()
    if O.asked[skill] and now - O.asked[skill] < CATALOG_TIMEOUT then
        return
    end
    O.asked[skill] = now
    local held = P:GetOrderCatalog(skill)
    protocol:Request(protocol.Module.PROFESSIONS, Opcode(protocol, "CMSG_ORDER_RECIPES"),
        { skill = skill, rev = held and held.rev or 0 })
end

local function OnRecipes(data)
    if type(data) ~= "table" or not data.skill then
        return
    end
    local skill = data.skill
    if data.current then
        O.answered[skill] = true
        -- The one held is current; with none held (or one of a revision the server no longer has) the
        -- profession takes no orders.
        local held = P:GetOrderCatalog(skill)
        if not held or held.rev ~= (data.rev or 0) then
            StoreCatalog(skill, { rev = data.rev or 0, r = {}, n = {} })
        end
        P:RequestRefresh()
        return
    end

    local page, pages = data.page or 1, data.pages or 1
    local staging = O.staging[skill]
    if page == 1 then
        staging = { rev = data.rev or 0, r = {}, n = {} }
        O.staging[skill] = staging
    elseif not staging or staging.rev ~= data.rev then
        return
    end
    for _, row in ipairs(type(data.r) == "table" and data.r or {}) do
        staging.r[#staging.r + 1] = row
    end
    for _, entry in ipairs(type(data.n) == "table" and data.n or {}) do
        staging.n[#staging.n + 1] = entry
    end
    if page >= pages then
        O.staging[skill] = nil
        StoreCatalog(skill, staging)
        P:RequestRefresh()
    end
end

-- ============================================================================
-- The board
-- ============================================================================

function P:RequestOrders(force)
    local protocol = self.Protocol()
    if not protocol then
        return false
    end
    local now = GetTime()
    if not force and O.listAskedAt and now - O.listAskedAt < LIST_MIN_INTERVAL then
        return false
    end
    O.listAskedAt = now
    O.unansweredSince = O.unansweredSince or now
    protocol:Request(protocol.Module.PROFESSIONS, Opcode(protocol, "CMSG_ORDER_LIST"),
        { f = O.filter, skill = O.skill, page = O.page })
    return true
end

-- The profession "New order" starts on: the last one chosen while the board still takes it, else the first.
local function DefaultNewSkill(skills)
    for _, skill in ipairs(skills) do
        if skill == O.newSkill then
            return skill
        end
    end
    local saved = P:GetDB().orderSkill
    for _, skill in ipairs(skills) do
        if skill == saved then
            return skill
        end
    end
    return skills[1]
end

local function OnList(data)
    if type(data) ~= "table" then
        return
    end
    local list = {
        enabled = data.enabled ~= false, board = data.board == true, mine = data.mine or 0, max = data.max or 0,
        fee = data.fee or 0, maxTip = data.maxTip or 0, botFill = data.botFill or 0, page = data.page or 1,
        pages = data.pages or 1,
        total = data.total or 0, skills = {}, orders = {}, now = data.now or 0, at = GetTime(),
    }
    for _, skill in ipairs(type(data.skills) == "table" and data.skills or {}) do
        list.skills[#list.skills + 1] = skill
    end
    for _, row in ipairs(type(data.o) == "table" and data.o or {}) do
        if type(row) == "table" and row[1] then
            list.orders[#list.orders + 1] = {
                id = row[1], spell = row[2] or 0, skill = row[3] or 0, item = row[4] or 0, tip = row[5] or 0,
                expires = row[6] or 0, flags = row[7] or 0, requester = row[8] or "",
            }
        end
    end
    O.list = list
    O.unansweredSince = nil
    O.page = list.page
    O.newSkill = DefaultNewSkill(list.skills)

    -- The recipes of the professions on the page: the products' names and the reagents deposited.
    for _, order in ipairs(list.orders) do
        RequestCatalog(order.skill)
    end
    if O.mode == "new" then
        RequestCatalog(O.newSkill)
    end
    -- The first order at the start and on another page or filter. An order that went away selects nothing (false):
    -- a click on "Fill order" must not reach another one than the one read.
    if not FindOrder(O.selected) then
        if O.selected == nil or O.newView then
            O.selected = list.orders[1] and list.orders[1].id or nil
        elseif O.selected then
            O.selected, O.gone = false, true
        end
    end
    O.newView = nil
    P:RequestRefresh()
end

local function SendStep(name, payload)
    local protocol = P.Protocol()
    if not protocol or IsBusy() then
        return false
    end
    O.req = O.req + 1
    payload.req = O.req
    O.busyAt = GetTime()
    protocol:Request(protocol.Module.PROFESSIONS, Opcode(protocol, name), payload)
    Redraw()
    return true
end

function P:PostOrder(spell, tip)
    return SendStep("CMSG_ORDER_POST", { spell = spell, tip = math.max(0, math.floor(tip or 0)) })
end

function P:FillOrder(id)
    return SendStep("CMSG_ORDER_FILL", { id = id })
end

function P:CancelOrder(id)
    return SendStep("CMSG_ORDER_CANCEL", { id = id })
end

local function OnResult(data)
    if type(data) ~= "table" then
        return
    end
    O.busyAt = nil
    local ok = data.ok == true
    local text = type(data.msg) == "string" and data.msg ~= "" and data.msg or (ok and "Done." or "The board refused.")
    O.result = { text = text, ok = ok }
    if ok and data.op == "post" then
        O.resetTip = true
    elseif ok then
        O.selected, O.gone = false, false -- filled or cancelled
    end
    P:RequestOrders(true)
    P:RequestRefresh()
end

local NOTICES = {
    filled = "Your order for %s was filled by %s: it waits in your mailbox.",
    expired = "Your order for %s expired: its reagents and tip come back by mail.",
}

local function OnNotice(data)
    if type(data) ~= "table" or not NOTICES[data.what] then
        return
    end
    local item = ItemName(data.item or 0)
    if data.what == "filled" then
        local by = type(data.by) == "string" and data.by ~= "" and data.by or "a crafter"
        O.result = { text = string.format(NOTICES.filled, item, by), ok = true }
    else
        O.result = { text = string.format(NOTICES.expired, item), ok = true }
    end
    if P:IsOpen() and P.currentPage == "orders" then
        P:RequestOrders(true)
    end
    P:RequestRefresh()
end

-- The clerk's gossip: the board opens and the gossip closes. The server sends the open just before the gossip
-- menu (players without this addon still read the clerk's text), so the gossip that shows within
-- GOSSIP_CLOSE_WINDOW seconds is closed as it opens; a gossip already shown is closed here.
local GOSSIP_CLOSE_WINDOW = 2

local function OnOpen()
    if GossipFrame and GossipFrame:IsShown() and CloseGossip then
        CloseGossip()
    else
        O.closeGossipUntil = GetTime() + GOSSIP_CLOSE_WINDOW
    end
    O.mode = "board"
    O.listAskedAt = nil
    P:Open("orders")
    P:RequestOrders(false)
end

do
    local protocol = P.Protocol()
    if protocol and protocol.RegisterHandler then
        local module = protocol.Module.PROFESSIONS
        protocol:RegisterHandler(module, Opcode(protocol, "SMSG_ORDER_RECIPES"), OnRecipes)
        protocol:RegisterHandler(module, Opcode(protocol, "SMSG_ORDER_LIST"), OnList)
        protocol:RegisterHandler(module, Opcode(protocol, "SMSG_ORDER_RESULT"), OnResult)
        protocol:RegisterHandler(module, Opcode(protocol, "SMSG_ORDER_NOTICE"), OnNotice)
        protocol:RegisterHandler(module, Opcode(protocol, "SMSG_ORDERS_OPEN"), OnOpen)
    end

    local gossip = CreateFrame("Frame")
    gossip:RegisterEvent("GOSSIP_SHOW")
    gossip:SetScript("OnEvent", function()
        local untilTime = O.closeGossipUntil
        O.closeGossipUntil = nil
        if untilTime and GetTime() <= untilTime and CloseGossip then
            CloseGossip()
        end
    end)
end

-- ============================================================================
-- Confirmations
-- ============================================================================

StaticPopupDialogs["DC_PROFESSIONS_ORDER_POST"] = {
    text = "Post an order for %s?\n\n%s leave your bags now. The board keeps them until a crafter fills the order;"
        .. " if you cancel it or it expires, they come back by mail.",
    button1 = ACCEPT or "Accept",
    button2 = CANCEL or "Cancel",
    OnAccept = function(self, data)
        if data then
            P:PostOrder(data.spell, data.tip)
        end
    end,
    timeout = 0,
    whileDead = 1,
    hideOnEscape = 1,
}

StaticPopupDialogs["DC_PROFESSIONS_ORDER_CANCEL"] = {
    text = "Cancel your order for %s? Its reagents and tip come back by mail.",
    button1 = YES or "Yes",
    button2 = NO or "No",
    OnAccept = function(self, data)
        if data then
            P:CancelOrder(data)
        end
    end,
    timeout = 0,
    whileDead = 1,
    hideOnEscape = 1,
}

-- ============================================================================
-- Drawing
-- ============================================================================

local function SetItemText(fontString, item)
    local color = ItemColor(item)
    fontString:SetText(ItemName(item))
    fontString:SetTextColor(color[1], color[2], color[3])
end

-- One reagent: its icon, name and a count ("x8" deposited, or "5/8" from the bags; short in red).
local function DrawReagentButtons(buttons, reagents, fromBags)
    local complete = true
    for slot, button in ipairs(buttons) do
        local reagent = reagents and reagents[slot]
        button.item = reagent and reagent.item
        if not reagent then
            button:Hide()
        else
            button.icon:SetTexture(ItemIcon(reagent.item))
            button.name:SetText(ItemName(reagent.item))
            if fromBags then
                local have = GetItemCount and GetItemCount(reagent.item) or 0
                button.count:SetText((have >= 1000 and "*" or have) .. "/" .. reagent.count)
                if have < reagent.count then
                    complete = false
                    button.icon:SetVertexColor(0.5, 0.5, 0.5)
                    UI.SetColor(button.name, UI.GREY)
                    UI.SetColor(button.count, RED)
                else
                    button.icon:SetVertexColor(1, 1, 1)
                    UI.SetColor(button.name, UI.WHITE)
                    UI.SetColor(button.count, UI.WHITE)
                end
            else
                button.count:SetText("x" .. reagent.count)
                button.icon:SetVertexColor(1, 1, 1)
                UI.SetColor(button.name, UI.WHITE)
                UI.SetColor(button.count, UI.WHITE)
            end
            button:Show()
        end
    end
    return complete
end

local function StatusText()
    if not P.Protocol() then
        return "The crafting orders board needs DC-AddonProtocol.", UI.GREY
    end
    local list = O.list
    if not list then
        -- A worldserver without the board never answers.
        if O.unansweredSince and GetTime() - O.unansweredSince >= BUSY_TIMEOUT then
            return "No answer from the board: this realm's server may not run it yet.", UI.GREY
        end
        return "Asking the board...", UI.GREY
    end
    local count = "Your open orders: " .. list.mine .. " of " .. list.max .. "."
    if not list.enabled then
        return "The crafting orders board is closed; you can still cancel your orders. " .. count, RED
    end
    if list.board then
        return "At the Crafting Orders board. " .. count, UI.GREEN
    end
    return "Away from the board: browse and cancel here; post and fill at the board in the Jade Forest. " .. count,
        UI.WHITE
end

local function DrawHeader(page)
    local header = page.header
    local board = O.mode == "board"
    if board then
        header.boardButton:LockHighlight()
        header.newButton:UnlockHighlight()
    else
        header.newButton:LockHighlight()
        header.boardButton:UnlockHighlight()
    end
    UI.ShowIf(header.filter, board)
    UI.ShowIf(header.boardSkill, board)
    UI.ShowIf(header.newSkill, not board)

    for _, filter in ipairs(FILTERS) do
        if filter.value == O.filter then
            UIDropDownMenu_SetText(header.filter, filter.text)
        end
    end
    UIDropDownMenu_SetText(header.boardSkill, O.skill ~= 0 and ProfessionName(O.skill) or "All professions")
    UIDropDownMenu_SetText(header.newSkill, O.newSkill and ProfessionName(O.newSkill) or "Profession")

    local text, color = StatusText()
    header.status:SetText(text)
    UI.SetColor(header.status, color)
end

local function DrawResult(page)
    local result = O.result
    page.result:SetText(result and result.text or "")
    UI.SetColor(page.result, (result and not result.ok) and RED or UI.GREEN)
end

-- Board: the list.

local function DrawOrders(page)
    local list = O.list
    local orders = list and list.orders or {}
    for position, button in ipairs(page.orderButtons) do
        local order = orders[position]
        local shown = button.item
        button.order = order
        button.item = order and order.item
        -- the list changed under the mouse (refresh, page, filter): the tooltip follows the row
        if button.item ~= shown and GameTooltip:IsOwned(button) then
            if order then
                button:GetScript("OnEnter")(button)
            else
                GameTooltip:Hide()
            end
        end
        if not order then
            button:Hide()
        else
            button.icon:SetTexture(ItemIcon(order.item))
            SetItemText(button.name, order.item)
            button.tip:SetText(order.tip > 0 and MoneyText(order.tip) or "")
            local who
            if bit.band(order.flags, FLAG_MINE) ~= 0 then
                who = "|cff40ff40Your order|r"
            elseif bit.band(order.flags, FLAG_CAN_FILL) ~= 0 then
                who = order.requester .. ", |cff40ff40you can fill it|r"
            else
                who = order.requester
            end
            button.info:SetText(ProfessionName(order.skill) .. " - " .. who .. " - "
                .. TimeLeftText(SecondsLeft(order)) .. " left")
            UI.ShowIf(button.selected, order.id == O.selected)
            button:Show()
        end
    end

    local empty = page.boardList.empty
    if not list then
        empty:SetText(P.Protocol() and "Asking the board..." or "")
    elseif #orders == 0 then
        empty:SetText((O.filter ~= FILTER_ALL or O.skill ~= 0) and "No order matches the filters."
            or "No open orders. Post the first one: New order.")
    else
        empty:SetText("")
    end

    local pages = list and list.pages or 1
    UI.ShowIf(page.pager, pages > 1)
    page.pager.text:SetText("Page " .. O.page .. " of " .. pages)
    if O.page > 1 then
        page.pager.prev:Enable()
    else
        page.pager.prev:Disable()
    end
    if O.page < pages then
        page.pager.next:Enable()
    else
        page.pager.next:Disable()
    end
end

-- The product at the top of a detail view; its icon and name show the item's tooltip.
local function SetProduct(view, item)
    view.icon:SetTexture(ItemIcon(item))
    SetItemText(view.name, item)
    view.iconButton.item = item
    view.nameButton.item = item
    view.nameButton:SetWidth(math.max(1, math.min(view.name:GetStringWidth(), DETAIL_WIDTH - 80)))
end

-- Board: the selected order.

local function FillNote(order, list)
    if bit.band(order.flags, FLAG_MINE) ~= 0 then
        return "Your order. Cancel it and its reagents and tip come back by mail.", UI.GREY
    elseif not list.enabled then
        return "The board is closed.", RED
    elseif bit.band(order.flags, FLAG_CAN_FILL) == 0 then
        return "You do not know this recipe.", RED
    elseif not list.board then
        return "Fill it at the Crafting Orders board in the Jade Forest.", UI.GREY
    end
    return "The reagents come with the order; bring the recipe's tools. The product goes to " .. order.requester
        .. " by mail, with your name on it.", UI.WHITE
end

local function DrawOrderDetail(page)
    local view = page.orderView
    local order = FindOrder(O.selected)
    page.recipeView:Hide()
    if not order then
        view:Hide()
        page.none:SetText(O.list and #O.list.orders > 0
            and (O.gone and "That order is gone. Choose another." or "Choose an order.") or "")
        page.none:Show()
        return
    end
    page.none:Hide()
    view:Show()

    SetProduct(view, order.item)
    local catalog = P:GetOrderCatalog(order.skill)
    local recipe = catalog and catalog.bySpell[order.spell]
    local made = recipe and recipe.max > 1 and (recipe.min == recipe.max and recipe.min
        or (recipe.min .. "-" .. recipe.max)) or ""
    view.made:SetText(made)
    view.profession:SetText(ProfessionName(order.skill) .. " order")

    local mine = bit.band(order.flags, FLAG_MINE) ~= 0
    view.requester:SetText(mine and "Your order" or ("Asked by " .. order.requester))
    view.expires:SetText("Expires in " .. TimeLeftText(SecondsLeft(order)) .. ".")
    view.tip:SetText(order.tip > 0 and ("Tip: " .. MoneyText(order.tip)) or "No tip.")

    if recipe then
        view.reagentHeading:SetText("Reagents deposited")
        DrawReagentButtons(view.reagents, recipe.reagents, false)
    else
        view.reagentHeading:SetText(catalog and "This recipe no longer takes orders; its requester may cancel it."
            or "Loading the recipe...")
        DrawReagentButtons(view.reagents, nil, false)
    end

    local list = O.list
    local note, color = FillNote(order, list)
    view.note:SetText(note)
    UI.SetColor(view.note, color)

    local busy = IsBusy()
    UI.ShowIf(view.fill, not mine)
    UI.ShowIf(view.cancel, mine)
    if not mine and list.enabled and list.board and bit.band(order.flags, FLAG_CAN_FILL) ~= 0 and not busy then
        view.fill:Enable()
    else
        view.fill:Disable()
    end
    if mine and not busy then
        view.cancel:Enable()
    else
        view.cancel:Disable()
    end
end

-- New order: the recipe list.

-- The recipes of the chosen profession that match the search.
local function RecipeRows()
    local catalog = O.newSkill and P:GetOrderCatalog(O.newSkill)
    if not catalog then
        return nil
    end
    local search = (O.search or ""):lower()
    local rows = {}
    for _, recipe in ipairs(catalog.list) do
        if search == "" or ItemName(recipe.item):lower():find(search, 1, true) then
            rows[#rows + 1] = recipe
        end
    end
    return rows
end

local function FindRecipe(rows, spell)
    for _, recipe in ipairs(rows or {}) do
        if recipe.spell == spell then
            return recipe
        end
    end
    return nil
end

local function DrawRecipes(page)
    local view = page.recipeList
    local rows = RecipeRows()
    page.rows = rows or {}
    if rows and not FindRecipe(rows, O.spell) then
        O.spell = rows[1] and rows[1].spell or nil
    end

    local maxOffset = math.max(0, #page.rows - RECIPE_ROWS)
    O.offset = math.max(0, math.min(O.offset, maxOffset))
    view.slider.drawing = true
    view.slider:SetMinMaxValues(0, maxOffset)
    view.slider:SetValue(O.offset)
    view.slider.drawing = false
    UI.ShowIf(view.slider, maxOffset > 0)

    for position, button in ipairs(page.recipeButtons) do
        local recipe = page.rows[O.offset + position]
        local shown = button.item
        button.recipe = recipe
        button.item = recipe and recipe.item
        if not recipe then
            button:Hide()
        else
            button:SetWidth(maxOffset > 0 and LIST_WIDTH - 36 or LIST_WIDTH - 20)
            SetItemText(button.text, recipe.item)
            local sets = ReagentSets(recipe)
            button.count:SetText(sets > 0 and ("[" .. sets .. "]") or "")
            UI.ShowIf(button.selected, recipe.spell == O.spell)
            button:Show()
        end
        -- the list moved under the mouse (scroll, search): the tooltip follows the row
        if button.item ~= shown and GameTooltip:IsOwned(button) then
            if recipe then
                button:GetScript("OnEnter")(button)
            else
                GameTooltip:Hide()
            end
        end
    end

    if not P.Protocol() then
        view.empty:SetText("")
    elseif not O.list then
        view.empty:SetText("Asking the board...")
    elseif not O.newSkill then
        view.empty:SetText("The board takes no orders yet.")
    elseif not rows then
        view.empty:SetText("Loading the recipes...")
    elseif #rows == 0 then
        view.empty:SetText(O.search ~= "" and "No recipe matches the search." or "This profession takes no orders.")
    else
        view.empty:SetText("")
    end
end

-- New order: the selected recipe.

local function TipCopper(page)
    local gold = tonumber(page.recipeView.tipBox:GetText()) or 0
    return math.max(0, math.floor(gold)) * 10000
end

local function PostNote(recipe, list, complete, tip)
    if not list.enabled then
        return "The board is closed.", RED
    elseif list.mine >= list.max then
        return "You have " .. list.mine .. " open orders, the most the board takes.", RED
    elseif not complete then
        return "Your bags are short of reagents.", RED
    elseif list.maxTip > 0 and tip > list.maxTip then
        return "The tip may be " .. MoneyText(list.maxTip) .. " at most.", RED
    elseif Money() < tip + list.fee then
        return "The tip and the posting fee come to " .. MoneyText(tip + list.fee) .. ".", RED
    elseif not list.board then
        return "Post it at the Crafting Orders board in the Jade Forest.", UI.GREY
    end
    return "The reagents, the tip and the fee leave your bags when you post.", UI.WHITE
end

local function DrawRecipeDetail(page)
    local view = page.recipeView
    page.orderView:Hide()
    local recipe = FindRecipe(page.rows, O.spell)
    if not recipe then
        view:Hide()
        page.none:SetText(page.rows and #page.rows > 0 and "Choose a recipe." or "")
        page.none:Show()
        return
    end
    page.none:Hide()
    view:Show()

    if O.resetTip then
        O.resetTip = false
        view.tipBox:SetText("0")
    end

    SetProduct(view, recipe.item)
    view.made:SetText(recipe.max > 1 and (recipe.min == recipe.max and recipe.min or (recipe.min .. "-" .. recipe.max))
        or "")
    view.profession:SetText("Crafted by " .. ProfessionName(O.newSkill))
    local complete = DrawReagentButtons(view.reagents, recipe.reagents, true)

    local list = O.list
    local tip = TipCopper(page)
    local feeText = "Posting fee: " .. MoneyText(list.fee) .. ". The tip"
        .. (list.maxTip > 0 and (", up to " .. MoneyText(list.maxTip) .. ",") or "") .. " goes to the crafter."
    if list.botFill > 0 then
        feeText = feeText .. "\nIf no player fills it within " .. list.botFill
            .. " min, a bot does and the tip comes back."
    end
    view.fee:SetText(feeText)
    local note, color = PostNote(recipe, list, complete, tip)
    view.note:SetText(note)
    UI.SetColor(view.note, color)

    local postable = list.enabled and list.board and complete and list.mine < list.max
        and not (list.maxTip > 0 and tip > list.maxTip) and Money() >= tip + list.fee and not IsBusy()
    if postable then
        view.post:Enable()
    else
        view.post:Disable()
    end
end

local function Refresh(page)
    DrawHeader(page)
    local board = O.mode == "board"
    UI.ShowIf(page.boardList, board)
    UI.ShowIf(page.recipeList, not board)
    if board then
        DrawOrders(page)
        if O.list then
            DrawOrderDetail(page)
        else
            page.orderView:Hide()
            page.recipeView:Hide()
            page.none:SetText("")
        end
    else
        DrawRecipes(page)
        if O.list then
            DrawRecipeDetail(page)
        else
            page.orderView:Hide()
            page.recipeView:Hide()
            page.none:SetText("")
        end
    end
    DrawResult(page)
end

-- ============================================================================
-- Actions
-- ============================================================================

function P:SetOrdersMode(mode)
    O.mode = mode == "new" and "new" or "board"
    if O.mode == "new" then
        RequestCatalog(O.newSkill)
    end
    Redraw()
end

local function SetFilter(value)
    O.filter = value
    O.page = 1
    O.newView = true
    P:RequestOrders(true)
    Redraw()
end

local function SetBoardSkill(skill)
    O.skill = skill
    O.page = 1
    O.newView = true
    P:RequestOrders(true)
    Redraw()
end

local function SetNewSkill(skill)
    O.newSkill = skill
    P:GetDB().orderSkill = skill
    O.offset = 0
    O.spell = nil
    RequestCatalog(skill)
    Redraw()
end

local function TurnPage(delta)
    local pages = O.list and O.list.pages or 1
    local target = math.max(1, math.min(pages, O.page + delta))
    if target ~= O.page then
        O.page = target
        O.newView = true
        P:RequestOrders(true)
    end
end

local function ConfirmPost(page)
    local recipe = FindRecipe(page.rows, O.spell)
    local list = O.list
    if not recipe or not list then
        return
    end
    local tip = TipCopper(page)
    local what = "The reagents"
    if tip > 0 and list.fee > 0 then
        what = "The reagents, the tip of " .. MoneyText(tip) .. " and the posting fee of " .. MoneyText(list.fee)
    elseif tip > 0 then
        what = "The reagents and the tip of " .. MoneyText(tip)
    elseif list.fee > 0 then
        what = "The reagents and the posting fee of " .. MoneyText(list.fee)
    end
    StaticPopup_Show("DC_PROFESSIONS_ORDER_POST", ItemName(recipe.item), what, { spell = recipe.spell, tip = tip })
end

local function ConfirmCancel()
    local order = FindOrder(O.selected)
    if order then
        StaticPopup_Show("DC_PROFESSIONS_ORDER_CANCEL", ItemName(order.item), nil, order.id)
    end
end

local function ShowItemTooltip(button)
    if not button.item then
        return
    end
    GameTooltip:SetOwner(button, "ANCHOR_RIGHT")
    GameTooltip:SetHyperlink("item:" .. button.item)
    GameTooltip:Show()
end

local function LinkItem(button)
    if not button.item or not (IsModifiedClick and IsModifiedClick("CHATLINK")) or not ChatEdit_InsertLink then
        return
    end
    local link = GetItemInfo and select(2, GetItemInfo(button.item))
    if link then
        ChatEdit_InsertLink(link)
    end
end

-- ============================================================================
-- Building
-- ============================================================================

local function CreateDropDown(header, name, x, width, menu)
    local dropdown = CreateFrame("Frame", name, header, "UIDropDownMenuTemplate")
    dropdown:SetPoint("TOPLEFT", header, "TOPLEFT", x, -6)
    UIDropDownMenu_SetWidth(dropdown, width)
    UIDropDownMenu_Initialize(dropdown, menu)
    return dropdown
end

local function AddMenuEntry(text, checked, func, level)
    local info = UIDropDownMenu_CreateInfo()
    info.text = text
    info.checked = checked
    info.func = func
    UIDropDownMenu_AddButton(info, level)
end

local function FilterMenu(_, level)
    for _, filter in ipairs(FILTERS) do
        AddMenuEntry(filter.text, O.filter == filter.value, function()
            SetFilter(filter.value)
        end, level)
    end
end

local function BoardSkillMenu(_, level)
    AddMenuEntry("All professions", O.skill == 0, function()
        SetBoardSkill(0)
    end, level)
    for _, skill in ipairs(O.list and O.list.skills or {}) do
        AddMenuEntry(ProfessionName(skill), O.skill == skill, function()
            SetBoardSkill(skill)
        end, level)
    end
end

local function NewSkillMenu(_, level)
    for _, skill in ipairs(O.list and O.list.skills or {}) do
        AddMenuEntry(ProfessionName(skill), O.newSkill == skill, function()
            SetNewSkill(skill)
        end, level)
    end
end

local function CreateHeader(page)
    local header = UI.CreatePanel(page, 0.45)
    header:SetPoint("TOPLEFT", page, "TOPLEFT", LIST_X, HEADER_TOP)
    header:SetSize(DETAIL_X + DETAIL_WIDTH - LIST_X, HEADER_HEIGHT)
    page.header = header

    header.boardButton = CreateFrame("Button", nil, header, "UIPanelButtonTemplate")
    header.boardButton:SetSize(100, 22)
    header.boardButton:SetPoint("TOPLEFT", header, "TOPLEFT", 12, -10)
    header.boardButton:SetText("Orders board")
    header.boardButton:SetScript("OnClick", function()
        P:SetOrdersMode("board")
    end)

    header.newButton = CreateFrame("Button", nil, header, "UIPanelButtonTemplate")
    header.newButton:SetSize(100, 22)
    header.newButton:SetPoint("LEFT", header.boardButton, "RIGHT", 4, 0)
    header.newButton:SetText("New order")
    header.newButton:SetScript("OnClick", function()
        P:SetOrdersMode("new")
    end)

    header.filter = CreateDropDown(header, "DCProfessionsOrdersFilter", 212, 120, FilterMenu)
    header.boardSkill = CreateDropDown(header, "DCProfessionsOrdersSkill", 382, 120, BoardSkillMenu)
    header.newSkill = CreateDropDown(header, "DCProfessionsOrdersNewSkill", 212, 120, NewSkillMenu)

    header.refresh = CreateFrame("Button", nil, header, "UIPanelButtonTemplate")
    header.refresh:SetSize(80, 22)
    header.refresh:SetPoint("TOPRIGHT", header, "TOPRIGHT", -12, -10)
    header.refresh:SetText("Refresh")
    header.refresh:SetScript("OnClick", function()
        P:RequestOrders(true)
    end)

    header.status = header:CreateFontString(nil, "OVERLAY", "GameFontHighlightSmall")
    header.status:SetPoint("TOPLEFT", header, "TOPLEFT", 14, -38)
    header.status:SetSize(DETAIL_X + DETAIL_WIDTH - LIST_X - 28, 18)
    header.status:SetJustifyH("LEFT")
end

local function CreateOrderRow(page, position)
    local list = page.boardList
    local button = CreateFrame("Button", nil, list)
    button:SetSize(LIST_WIDTH - 20, ORDER_ROW_HEIGHT)
    button:SetPoint("TOPLEFT", list, "TOPLEFT", 10, ORDER_ROWS_TOP - (position - 1) * ORDER_ROW_HEIGHT)
    button:SetHighlightTexture("Interface\\QuestFrame\\UI-QuestTitleHighlight", "ADD")

    button.selected = button:CreateTexture(nil, "BACKGROUND")
    button.selected:SetAllPoints()
    button.selected:SetTexture("Interface\\QuestFrame\\UI-QuestLogTitleHighlight")
    button.selected:SetBlendMode("ADD")
    button.selected:SetVertexColor(0.8, 0.8, 0.8)
    button.selected:Hide()

    button.icon, button.iconEdge = UI.CreateIcon(button, 24)
    button.iconEdge:SetPoint("LEFT", button, "LEFT", 2, 0)

    button.name = button:CreateFontString(nil, "OVERLAY", "GameFontNormalSmall")
    button.name:SetPoint("TOPLEFT", button.iconEdge, "TOPRIGHT", 6, 0)
    button.name:SetSize(190, 14)
    button.name:SetJustifyH("LEFT")

    button.tip = button:CreateFontString(nil, "OVERLAY", "GameFontHighlightSmall")
    button.tip:SetPoint("TOPRIGHT", button, "TOPRIGHT", -4, -2)
    button.tip:SetJustifyH("RIGHT")

    button.info = button:CreateFontString(nil, "OVERLAY", "GameFontHighlightSmall")
    button.info:SetPoint("TOPLEFT", button.name, "BOTTOMLEFT", 0, -1)
    button.info:SetSize(LIST_WIDTH - 60, 12)
    button.info:SetJustifyH("LEFT")
    UI.SetColor(button.info, UI.GREY)

    -- the row shows the product's tooltip; shift-click links it, a click selects the order
    button:SetScript("OnEnter", ShowItemTooltip)
    button:SetScript("OnLeave", GameTooltip_Hide)
    button:SetScript("OnClick", function(self)
        if not self.order then
            return
        end
        if IsModifiedClick and IsModifiedClick("CHATLINK") then
            LinkItem(self)
            return
        end
        O.selected = self.order.id
        RequestCatalog(self.order.skill)
        Redraw()
    end)
    button:Hide()
    return button
end

local function CreatePagerButton(parent, texture)
    local button = CreateFrame("Button", nil, parent)
    button:SetSize(23, 22)
    button:SetNormalTexture("Interface\\Buttons\\UI-SpellbookIcon-" .. texture .. "-Up")
    button:SetPushedTexture("Interface\\Buttons\\UI-SpellbookIcon-" .. texture .. "-Down")
    button:SetDisabledTexture("Interface\\Buttons\\UI-SpellbookIcon-" .. texture .. "-Disabled")
    button:SetHighlightTexture("Interface\\Buttons\\UI-Common-MouseHilight", "ADD")
    return button
end

local function CreateBoardList(page)
    local list = UI.CreatePanel(page, 0.45)
    list:SetPoint("TOPLEFT", page, "TOPLEFT", LIST_X, PANEL_TOP)
    list:SetSize(LIST_WIDTH, PANEL_HEIGHT)
    page.boardList = list

    page.orderButtons = {}
    for position = 1, ORDER_ROWS do
        page.orderButtons[position] = CreateOrderRow(page, position)
    end

    list.empty = list:CreateFontString(nil, "OVERLAY", "GameFontHighlightSmall")
    list.empty:SetPoint("TOP", list, "TOP", 0, -40)
    list.empty:SetSize(LIST_WIDTH - 40, 28)
    UI.SetColor(list.empty, UI.GREY)

    local pager = CreateFrame("Frame", nil, list)
    pager:SetSize(LIST_WIDTH - 20, 24)
    pager:SetPoint("BOTTOM", list, "BOTTOM", 0, 8)
    pager.prev = CreatePagerButton(pager, "PrevPage")
    pager.prev:SetPoint("LEFT", pager, "LEFT", 0, 0)
    pager.prev:SetScript("OnClick", function()
        TurnPage(-1)
    end)
    pager.next = CreatePagerButton(pager, "NextPage")
    pager.next:SetPoint("RIGHT", pager, "RIGHT", 0, 0)
    pager.next:SetScript("OnClick", function()
        TurnPage(1)
    end)
    pager.text = pager:CreateFontString(nil, "OVERLAY", "GameFontHighlightSmall")
    pager.text:SetPoint("CENTER", pager, "CENTER", 0, 0)
    page.pager = pager

    list:EnableMouseWheel(true)
    list:SetScript("OnMouseWheel", function(_, delta)
        TurnPage(delta > 0 and -1 or 1)
    end)
end

local function CreateRecipeRow(page, position)
    local list = page.recipeList
    local button = CreateFrame("Button", nil, list)
    button:SetHeight(RECIPE_ROW_HEIGHT)
    button:SetPoint("TOPLEFT", list, "TOPLEFT", 10, RECIPE_ROWS_TOP - (position - 1) * RECIPE_ROW_HEIGHT)
    button:SetHighlightTexture("Interface\\QuestFrame\\UI-QuestTitleHighlight", "ADD")

    button.selected = button:CreateTexture(nil, "BACKGROUND")
    button.selected:SetAllPoints()
    button.selected:SetTexture("Interface\\QuestFrame\\UI-QuestLogTitleHighlight")
    button.selected:SetBlendMode("ADD")
    button.selected:SetVertexColor(0.8, 0.8, 0.8)
    button.selected:Hide()

    button.text = button:CreateFontString(nil, "OVERLAY", "GameFontNormalSmall")
    button.text:SetPoint("LEFT", button, "LEFT", 4, 0)
    button.text:SetSize(240, RECIPE_ROW_HEIGHT)
    button.text:SetJustifyH("LEFT")

    button.count = button:CreateFontString(nil, "OVERLAY", "GameFontHighlightSmall")
    button.count:SetPoint("RIGHT", button, "RIGHT", -4, 0)
    button.count:SetJustifyH("RIGHT")

    -- the row shows the product's tooltip; shift-click links it, a click selects the recipe
    button:SetScript("OnEnter", ShowItemTooltip)
    button:SetScript("OnLeave", GameTooltip_Hide)
    button:SetScript("OnClick", function(self)
        if not self.recipe then
            return
        end
        if IsModifiedClick and IsModifiedClick("CHATLINK") then
            LinkItem(self)
            return
        end
        O.spell = self.recipe.spell
        Redraw()
    end)
    button:Hide()
    return button
end

-- Rows are the list panel's children, never a scroll frame's (a stock FauxScrollFrame hides itself).
local function CreateRecipeList(page)
    local list = UI.CreatePanel(page, 0.45)
    list:SetPoint("TOPLEFT", page, "TOPLEFT", LIST_X, PANEL_TOP)
    list:SetSize(LIST_WIDTH, PANEL_HEIGHT)
    list:Hide()
    page.recipeList = list

    local search = CreateFrame("EditBox", "DCProfessionsOrdersSearch", list, "InputBoxTemplate")
    search:SetSize(200, 20)
    search:SetPoint("TOPLEFT", list, "TOPLEFT", 16, -8)
    search:SetAutoFocus(false)
    search:SetMaxLetters(40)
    search.placeholder = search:CreateFontString(nil, "OVERLAY", "GameFontDisableSmall")
    search.placeholder:SetPoint("LEFT", search, "LEFT", 2, 0)
    search.placeholder:SetText(SEARCH or "Search")
    search:SetScript("OnTextChanged", function(self)
        local text = self:GetText() or ""
        UI.ShowIf(self.placeholder, text == "" and not self:HasFocus())
        if text ~= O.search then
            O.search = text
            O.offset = 0
            Redraw()
        end
    end)
    search:SetScript("OnEditFocusGained", function(self)
        self.placeholder:Hide()
    end)
    search:SetScript("OnEditFocusLost", function(self)
        UI.ShowIf(self.placeholder, (self:GetText() or "") == "")
    end)
    search:SetScript("OnEscapePressed", search.ClearFocus)
    search:SetScript("OnEnterPressed", search.ClearFocus)
    page.search = search

    page.recipeButtons = {}
    for position = 1, RECIPE_ROWS do
        page.recipeButtons[position] = CreateRecipeRow(page, position)
    end

    list.empty = list:CreateFontString(nil, "OVERLAY", "GameFontHighlightSmall")
    list.empty:SetPoint("TOP", list, "TOP", 0, RECIPE_ROWS_TOP - 20)
    list.empty:SetSize(LIST_WIDTH - 40, 28)
    UI.SetColor(list.empty, UI.GREY)

    local slider = CreateFrame("Slider", nil, list)
    slider:SetOrientation("VERTICAL")
    slider:SetSize(16, RECIPE_ROWS * RECIPE_ROW_HEIGHT)
    slider:SetPoint("TOPRIGHT", list, "TOPRIGHT", -8, RECIPE_ROWS_TOP)
    slider:SetThumbTexture("Interface\\Buttons\\UI-ScrollBar-Knob")
    slider:SetValueStep(1)
    slider.background = slider:CreateTexture(nil, "BACKGROUND")
    slider.background:SetAllPoints()
    slider.background:SetTexture(0, 0, 0, 0.4)
    slider:SetScript("OnValueChanged", function(self, value)
        if self.drawing then
            return
        end
        O.offset = math.floor(value + 0.5)
        DrawRecipes(page)
    end)
    list.slider = slider

    list:EnableMouseWheel(true)
    list:SetScript("OnMouseWheel", function(_, delta)
        local low, high = slider:GetMinMaxValues()
        slider:SetValue(math.max(low, math.min(high, slider:GetValue() - delta * 3)))
    end)
end

local function CreateReagent(view, slot, top)
    local column, line = (slot - 1) % 2, math.floor((slot - 1) / 2)
    local button = CreateFrame("Button", nil, view)
    button:SetSize(REAGENT_WIDTH, REAGENT_HEIGHT)
    button:SetPoint("TOPLEFT", view, "TOPLEFT", 12 + column * (REAGENT_WIDTH + 8), top - line * (REAGENT_HEIGHT + 4))

    button.icon, button.iconEdge = UI.CreateIcon(button, 28)
    button.iconEdge:SetPoint("LEFT", button, "LEFT", 0, 0)

    button.count = button:CreateFontString(nil, "OVERLAY", "NumberFontNormal")
    button.count:SetPoint("BOTTOMRIGHT", button.iconEdge, "BOTTOMRIGHT", -1, 1)

    button.name = button:CreateFontString(nil, "OVERLAY", "GameFontHighlightSmall")
    button.name:SetPoint("LEFT", button.iconEdge, "RIGHT", 6, 0)
    button.name:SetSize(REAGENT_WIDTH - 38, REAGENT_HEIGHT)
    button.name:SetJustifyH("LEFT")

    button:SetScript("OnEnter", ShowItemTooltip)
    button:SetScript("OnLeave", GameTooltip_Hide)
    button:SetScript("OnClick", LinkItem)
    button:Hide()
    return button
end

-- The top of a detail view: the product's icon (made count on it), name and a line under it.
local function CreateProduct(view)
    view.iconButton = CreateFrame("Button", nil, view)
    view.iconButton:SetSize(40, 40)
    view.iconButton:SetPoint("TOPLEFT", view, "TOPLEFT", 12, -12)
    view.icon, view.iconEdge = UI.CreateIcon(view.iconButton, 40)
    view.iconEdge:SetPoint("CENTER", view.iconButton, "CENTER", 0, 0)
    view.made = view.iconButton:CreateFontString(nil, "OVERLAY", "NumberFontNormal")
    view.made:SetPoint("BOTTOMRIGHT", view.iconButton, "BOTTOMRIGHT", -2, 2)
    view.iconButton:SetScript("OnEnter", ShowItemTooltip)
    view.iconButton:SetScript("OnLeave", GameTooltip_Hide)
    view.iconButton:SetScript("OnClick", LinkItem)

    view.name = view:CreateFontString(nil, "OVERLAY", "GameFontNormal")
    view.name:SetPoint("TOPLEFT", view.iconButton, "TOPRIGHT", 10, -2)
    view.name:SetSize(DETAIL_WIDTH - 80, 16)
    view.name:SetJustifyH("LEFT")

    -- over the name, as wide as its text (SetProduct)
    view.nameButton = CreateFrame("Button", nil, view)
    view.nameButton:SetPoint("TOPLEFT", view.name, "TOPLEFT", 0, 0)
    view.nameButton:SetHeight(16)
    view.nameButton:SetScript("OnEnter", ShowItemTooltip)
    view.nameButton:SetScript("OnLeave", GameTooltip_Hide)
    view.nameButton:SetScript("OnClick", LinkItem)

    view.profession = view:CreateFontString(nil, "OVERLAY", "GameFontHighlightSmall")
    view.profession:SetPoint("TOPLEFT", view.name, "BOTTOMLEFT", 0, -4)
    view.profession:SetSize(DETAIL_WIDTH - 80, 14)
    view.profession:SetJustifyH("LEFT")
    UI.SetColor(view.profession, UI.GREY)
end

local function CreateLine(view, y, font)
    local line = view:CreateFontString(nil, "OVERLAY", font or "GameFontHighlightSmall")
    line:SetPoint("TOPLEFT", view, "TOPLEFT", 12, y)
    line:SetSize(DETAIL_WIDTH - 24, 14)
    line:SetJustifyH("LEFT")
    return line
end

local function CreateNote(view)
    view.note = view:CreateFontString(nil, "OVERLAY", "GameFontHighlightSmall")
    view.note:SetPoint("BOTTOMLEFT", view, "BOTTOMLEFT", 12, 40)
    view.note:SetSize(DETAIL_WIDTH - 24, 28)
    view.note:SetJustifyH("LEFT")
    view.note:SetJustifyV("BOTTOM")
end

local function CreateOrderView(page, detail)
    local view = CreateFrame("Frame", nil, detail)
    view:SetAllPoints(detail)
    view:Hide()
    page.orderView = view
    CreateProduct(view)

    view.requester = CreateLine(view, -62)
    view.expires = CreateLine(view, -78)
    view.tip = CreateLine(view, -94)

    view.reagentHeading = UI.CreateHeading(view, "Reagents deposited")
    view.reagentHeading:SetPoint("TOPLEFT", view, "TOPLEFT", 12, -118)
    view.reagents = {}
    for slot = 1, MAX_REAGENTS do
        view.reagents[slot] = CreateReagent(view, slot, -136)
    end

    CreateNote(view)

    view.fill = CreateFrame("Button", nil, view, "UIPanelButtonTemplate")
    view.fill:SetSize(120, 22)
    view.fill:SetPoint("BOTTOMRIGHT", view, "BOTTOMRIGHT", -12, 10)
    view.fill:SetText("Fill order")
    view.fill:SetScript("OnClick", function()
        if O.selected then
            P:FillOrder(O.selected)
        end
    end)

    view.cancel = CreateFrame("Button", nil, view, "UIPanelButtonTemplate")
    view.cancel:SetSize(120, 22)
    view.cancel:SetPoint("BOTTOMRIGHT", view, "BOTTOMRIGHT", -12, 10)
    view.cancel:SetText("Cancel order")
    view.cancel:SetScript("OnClick", ConfirmCancel)
end

local function CreateRecipeView(page, detail)
    local view = CreateFrame("Frame", nil, detail)
    view:SetAllPoints(detail)
    view:Hide()
    page.recipeView = view
    CreateProduct(view)

    view.reagentHeading = UI.CreateHeading(view, "Reagents from your bags")
    view.reagentHeading:SetPoint("TOPLEFT", view, "TOPLEFT", 12, -66)
    view.reagents = {}
    for slot = 1, MAX_REAGENTS do
        view.reagents[slot] = CreateReagent(view, slot, -84)
    end

    view.tipLabel = view:CreateFontString(nil, "OVERLAY", "GameFontNormal")
    view.tipLabel:SetPoint("TOPLEFT", view, "TOPLEFT", 12, -262)
    view.tipLabel:SetText("Tip")

    view.tipBox = CreateFrame("EditBox", "DCProfessionsOrdersTip", view, "InputBoxTemplate")
    view.tipBox:SetSize(70, 20)
    view.tipBox:SetPoint("LEFT", view.tipLabel, "RIGHT", 12, 0)
    view.tipBox:SetAutoFocus(false)
    view.tipBox:SetNumeric(true)
    view.tipBox:SetMaxLetters(MAX_TIP_LETTERS)
    view.tipBox:SetJustifyH("RIGHT")
    view.tipBox:SetText("0")
    -- Redrawn on the next frame: SetText from a redraw fires this too.
    view.tipBox:SetScript("OnTextChanged", function()
        P:RequestRefresh()
    end)
    view.tipBox:SetScript("OnEnterPressed", view.tipBox.ClearFocus)
    view.tipBox:SetScript("OnEscapePressed", view.tipBox.ClearFocus)

    view.tipUnit = view:CreateFontString(nil, "OVERLAY", "GameFontHighlightSmall")
    view.tipUnit:SetPoint("LEFT", view.tipBox, "RIGHT", 6, 0)
    view.tipUnit:SetText("gold")

    -- Two lines: the fee and the tip, then what happens when no player fills the order.
    view.fee = CreateLine(view, -288)
    view.fee:SetHeight(28)
    view.fee:SetJustifyV("TOP")
    UI.SetColor(view.fee, UI.GREY)

    CreateNote(view)

    view.post = CreateFrame("Button", nil, view, "UIPanelButtonTemplate")
    view.post:SetSize(120, 22)
    view.post:SetPoint("BOTTOMRIGHT", view, "BOTTOMRIGHT", -12, 10)
    view.post:SetText("Post order")
    view.post:SetScript("OnClick", function()
        ConfirmPost(page)
    end)
end

local function CreateDetail(page)
    local detail = UI.CreatePanel(page, 0.45)
    detail:SetPoint("TOPLEFT", page, "TOPLEFT", DETAIL_X, PANEL_TOP)
    detail:SetSize(DETAIL_WIDTH, PANEL_HEIGHT)
    page.detail = detail

    page.none = detail:CreateFontString(nil, "OVERLAY", "GameFontHighlight")
    page.none:SetPoint("CENTER", detail, "CENTER", 0, 20)
    UI.SetColor(page.none, UI.GREY)

    CreateOrderView(page, detail)
    CreateRecipeView(page, detail)

    page.result = detail:CreateFontString(nil, "OVERLAY", "GameFontHighlightSmall")
    page.result:SetPoint("BOTTOMLEFT", detail, "BOTTOMLEFT", 12, 14)
    page.result:SetSize(DETAIL_WIDTH - 160, 28)
    page.result:SetJustifyH("LEFT")
    page.result:SetJustifyV("MIDDLE")
end

local function Build(page)
    CreateHeader(page)
    CreateBoardList(page)
    CreateRecipeList(page)
    CreateDetail(page)

    -- Shown: the board as it is now; open: again every POLL_INTERVAL seconds (time left, new orders).
    page:SetScript("OnShow", function()
        page.polled = 0
        P:RequestOrders(false)
    end)
    page:SetScript("OnUpdate", function(_, elapsed)
        page.polled = (page.polled or 0) + elapsed
        if page.polled >= POLL_INTERVAL then
            page.polled = 0
            P:RequestOrders(false)
            P:RequestRefresh()
        end
    end)
end

P:RegisterPage({
    id = "orders",
    order = 3,
    title = "Crafting Orders",
    icon = PAGE_ICON,
    create = Build,
    refresh = Refresh,
})

-- Gold decides whether an order can be posted.
local events = CreateFrame("Frame")
events:RegisterEvent("PLAYER_MONEY")
events:SetScript("OnEvent", function()
    if P.currentPage == "orders" then
        P:RequestRefresh()
    end
end)
