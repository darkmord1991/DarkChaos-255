--[[
    DC-Progression Widgets.lua
    ==========================

    The look every page shares, dressed as the other DC windows are: DC-Leaderboards' leather,
    tint and dialog border, gold headings, fel green for what is selected or done.

    The client ignores CreateTexture's sublevel and the texture created last wins within a layer,
    so draw order on these pages is layers and creation order alone.
]]

local P = DCProgression
local UI = {}
P.UI = UI

UI.ICON_PATH = "Interface\\Icons\\"
UI.FALLBACK_ICON = "INV_Misc_QuestionMark"
UI.BAR_TEXTURE = "Interface\\TargetingFrame\\UI-StatusBar"
UI.READY_TEXTURE = "Interface\\RaidFrame\\ReadyCheck-Ready"
UI.BADGE_TEXTURE = "Interface\\GossipFrame\\AvailableQuestIcon"
UI.BG_FELLEATHER = "Interface\\DC\\Shared\\FelLeather_512.tga"
UI.BG_TINT_ALPHA = 0.60

UI.GOLD = { 1, 0.82, 0 }
UI.WHITE = { 1, 1, 1 }
UI.GREY = { 0.6, 0.6, 0.6 }
UI.FEL_GREEN = { 0.2, 0.7, 0.2 }

-- A FontString with both a width and a height cuts long text instead of wrapping it. These are
-- the heights of one line of GameFontNormal and of the small fonts.
UI.NAME_HEIGHT = 16
UI.SMALL_LINE_HEIGHT = 14

-- A bare icon name ("INV_Misc_Coin_16") or a full path, as the server and the client APIs hand
-- them out.
function UI.IconPath(icon)
    if type(icon) ~= "string" or icon == "" then
        return UI.ICON_PATH .. UI.FALLBACK_ICON
    end
    if icon:find("\\", 1, true) then
        return icon
    end
    return UI.ICON_PATH .. icon
end

function UI.SetColor(region, color)
    region:SetTextColor(color[1], color[2], color[3])
end

-- 3.3.5 has neither Region:SetShown nor Button:SetEnabled.
function UI.ShowIf(region, shown)
    if shown then
        region:Show()
    else
        region:Hide()
    end
end

function UI.EnableIf(button, enabled)
    if enabled then
        button:Enable()
    else
        button:Disable()
    end
end

-- 1234567 -> 1,234,567
function UI.FormatNumber(value)
    local text = tostring(math.floor(tonumber(value) or 0))
    local formatted = text:reverse():gsub("(%d%d%d)", "%1,"):reverse()
    return (formatted:gsub("^,", ""):gsub("^%-,", "-"))
end

function UI.FormatMoney(copper)
    if not copper or copper <= 0 then
        return "free"
    end
    local gold = math.floor(copper / 10000)
    local silver = math.floor((copper % 10000) / 100)
    local cop = copper % 100
    local parts = {}
    if gold > 0 then
        parts[#parts + 1] = gold .. "g"
    end
    if silver > 0 then
        parts[#parts + 1] = silver .. "s"
    end
    if cop > 0 then
        parts[#parts + 1] = cop .. "c"
    end
    return table.concat(parts, " ")
end

-- The leather, tint and border every DC window shares. The border is its own frame so that the
-- leather, which fills the whole window, cannot draw over it.
function UI.ApplyLeatherStyle(window)
    window.bg = window:CreateTexture(nil, "BACKGROUND")
    window.bg:SetAllPoints()
    window.bg:SetTexture(UI.BG_FELLEATHER)

    window.bgTint = window:CreateTexture(nil, "BACKGROUND")
    window.bgTint:SetAllPoints()
    window.bgTint:SetTexture(0, 0, 0, UI.BG_TINT_ALPHA)

    window.border = CreateFrame("Frame", nil, window)
    window.border:SetAllPoints()
    window.border:SetBackdrop({
        edgeFile = "Interface\\DialogFrame\\UI-DialogBox-Border",
        edgeSize = 32,
        insets = { left = 11, right = 12, top = 12, bottom = 11 },
    })
end

-- An icon without the bevel stock icons carry, on a black edge. Returns the edge to anchor by.
function UI.CreateIcon(parent, size)
    local edge = parent:CreateTexture(nil, "BORDER")
    edge:SetSize(size + 2, size + 2)
    edge:SetTexture(0, 0, 0, 1)

    local icon = parent:CreateTexture(nil, "ARTWORK")
    icon:SetSize(size, size)
    icon:SetPoint("CENTER", edge, "CENTER", 0, 0)
    icon:SetTexCoord(0.08, 0.92, 0.08, 0.92)

    return icon, edge
end

function UI.CreateProgressBar(parent)
    local bar = CreateFrame("StatusBar", nil, parent)
    bar:SetStatusBarTexture(UI.BAR_TEXTURE)
    bar:SetMinMaxValues(0, 1)
    bar:SetValue(0)

    bar.background = bar:CreateTexture(nil, "BACKGROUND")
    bar.background:SetAllPoints()
    bar.background:SetTexture(0, 0, 0, 0.6)

    bar.text = bar:CreateFontString(nil, "OVERLAY", "GameFontHighlightSmall")
    bar.text:SetPoint("CENTER", bar, "CENTER", 0, 0)

    return bar
end

-- The tooltip-edged panel the prestige pages are laid out in.
function UI.CreatePanel(parent, bgAlpha)
    local frame = CreateFrame("Frame", nil, parent)
    frame:SetBackdrop({
        bgFile = "Interface\\Tooltips\\UI-Tooltip-Background",
        edgeFile = "Interface\\Tooltips\\UI-Tooltip-Border",
        tile = true, tileSize = 16, edgeSize = 16,
        insets = { left = 4, right = 4, top = 4, bottom = 4 },
    })
    frame:SetBackdropColor(0, 0, 0, bgAlpha or 0.55)
    frame:SetBackdropBorderColor(0.5, 0.5, 0.5, 0.9)
    return frame
end
