-- Frames_SectionDCTools.lua - the "DC Tools" tab: groups on the left, the buttons of one group on the right, and one
-- value field for all of them. The commands are in Commands/DCTools.lua.

local DCTools = AzerothAdmin.DCTools
local Charts = AzerothAdmin.Charts

-- The buttons belong to the frame of the tab; this group is only their entry in FrameLib.
local BUTTON_GROUP = "dctools_buttons"
local CATEGORY_WIDTH = 150
local LEFT = 172
local COLUMNS, ROWS = 4, 7
local COLUMN_WIDTH, ROW_HEIGHT = 142, 26
local BUTTON_WIDTH, BUTTON_HEIGHT = 138, 22

local COLOR = { 0.2, 0.2, 0.2, 1 }
local SELECTED_COLOR = { 0.22, 0.34, 0.52, 1 }

local panel
local categoryButtons, commandButtons = {}, {}

local function BuildButton(name, width, x, y, text)
  FrameLib:BuildButton({
    name = name,
    group = BUTTON_GROUP,
    parent = panel,
    texture = { name = name .. "_texture", color = COLOR },
    size = { width = width, height = BUTTON_HEIGHT },
    setpoint = { pos = "TOPLEFT", offX = x, offY = y },
    text = text,
  })
  local button = _G[name]
  button:SetNormalFontObject(GameFontNormalSmall)
  button:SetHighlightFontObject(GameFontHighlightSmall)
  return button
end

local function GetTarget()
  return UnitIsPlayer("target") and UnitName("target") or nil
end

local function UpdateTarget()
  panel.target:SetText("Target: |cffffffff" .. (GetTarget() or "no player") .. "|r")
end

local function ShowCategory(index)
  local category = DCTools.CATEGORIES[index]
  for i in ipairs(DCTools.CATEGORIES) do
    _G[categoryButtons[i]:GetName() .. "_texture"]:SetTexture(unpack(i == index and SELECTED_COLOR or COLOR))
  end

  panel.help:SetText(category.help)
  for i, button in ipairs(commandButtons) do
    local entry = category[i]
    if entry then
      button:SetText(entry[1])
      AzerothAdmin:PrepareScript(button, DCTools:GetTooltip(entry), function()
        panel.value:ClearFocus()
        DCTools:Run(entry, panel.value:GetText(), GetTarget())
      end)
      button:Show()
    else
      button:Hide()
    end
  end
end

local function BuildValueField()
  Charts:BuildText(panel, 40, LEFT, -36, "GameFontNormalSmall"):SetText("Value")
  local box = CreateFrame("EditBox", "ma_dctools_value", panel)
  box:SetWidth(240)
  box:SetHeight(20)
  box:SetPoint("TOPLEFT", panel, "TOPLEFT", LEFT + 42, -32)
  box:SetAutoFocus(false)
  box:SetMaxLetters(200)
  box:SetFontObject("ChatFontNormal")
  box:SetTextInsets(4, 4, 2, 2)
  box:SetBackdrop({
    bgFile = "Interface\\ChatFrame\\ChatFrameBackground",
    edgeFile = "Interface\\Buttons\\WHITE8X8",
    edgeSize = 2,
    insets = { left = 2, right = 2, top = 2, bottom = 2 },
  })
  box:SetBackdropColor(0, 0, 0, 0.6)
  box:SetBackdropBorderColor(0.35, 0.35, 0.35, 1)
  box:SetScript("OnEscapePressed", function(self) self:ClearFocus() end)
  box:SetScript("OnEnterPressed", function(self) self:ClearFocus() end)
  AzerothAdmin:PrepareScript(box, "Some buttons need a number or a name. Their tooltips say which.")
  return box
end

function AzerothAdmin:CreateDCToolsSection()
  panel = CreateFrame("Frame", "ma_dctoolsframe", ma_midframe)
  FrameLib:AddGroupFrame("dctools", panel)
  panel:Hide()
  panel:SetPoint("TOPLEFT", ma_midframe, "TOPLEFT", 0, 0)
  panel:SetWidth(750)
  panel:SetHeight(254)

  for i, category in ipairs(DCTools.CATEGORIES) do
    local button = BuildButton("ma_dctools_category" .. i, CATEGORY_WIDTH, 10, -10 - (i - 1) * ROW_HEIGHT, category.name)
    self:PrepareScript(button, category.help, function() ShowCategory(i) end)
    categoryButtons[i] = button
  end

  panel.help = Charts:BuildText(panel, 560, LEFT, -12)
  panel.value = BuildValueField()
  panel.target = Charts:BuildText(panel, 260, LEFT + 300, -36, "GameFontNormalSmall")

  for i = 1, COLUMNS * ROWS do
    local x = LEFT + (i - 1) % COLUMNS * COLUMN_WIDTH
    local y = -62 - math.floor((i - 1) / COLUMNS) * ROW_HEIGHT
    commandButtons[i] = BuildButton("ma_dctools_command" .. i, BUTTON_WIDTH, x, y, "")
  end

  panel:SetScript("OnShow", function(self)
    self:RegisterEvent("PLAYER_TARGET_CHANGED")
    UpdateTarget()
  end)
  panel:SetScript("OnHide", function(self) self:UnregisterEvent("PLAYER_TARGET_CHANGED") end)
  panel:SetScript("OnEvent", UpdateTarget)
  ShowCategory(1)
end
