-- Frames_ServerLoad.lua - the "Server load" window: head line, four charts, the layers, the warnings and the buttons.
-- What it shows and does is in Commands/ServerLoad.lua. The window is built when it is opened for the first time.

local ServerLoad = AzerothAdmin.ServerLoad

local GROUP = "serverload"
local WIDTH, HEIGHT = 860, 520
local MARGIN = 14

local CHART_WIDTH, CHART_HEIGHT = 410, 116
local GRAPH_WIDTH, GRAPH_HEIGHT = 398, 76

local ROWS = 9
local ROW_HEIGHT = 16

local TICK_LIMIT_COLOR = { 0.9, 0.25, 0.25, 0.8 }

-- Colours that can also be told apart with a colour weakness
local COLORS = {
  { 0.34, 0.71, 0.91 }, { 0.90, 0.62, 0.00 }, { 0.00, 0.75, 0.52 }, { 0.90, 0.55, 0.75 }, { 0.94, 0.89, 0.26 },
  { 0.84, 0.42, 0.10 },
}

local CHARTS = {
  { key = "tick", title = "Tick time in ms", lowest = 22 },
  { key = "players", title = "Players and bots", lowest = 10 },
  { key = "changes", title = "Layer changes per minute", lowest = 4 },
  { key = "cost", title = "Time for layer changes, ms per second", lowest = 1 },
}

-- key: a field of the row, limits: a key of ServerLoad.LIMITS
local COLUMNS = {
  { title = "Map", key = "name", width = 180, justify = "LEFT" },
  { title = "Players", key = "players", width = 52 },
  { title = "Bots", key = "bots", width = 52 },
  { title = "Tick ms", key = "tick", width = 56, limits = "tick", format = "%.1f" },
  { title = "Updates/s", key = "updates", width = 66, format = "%.1f" },
  { title = "Guids %", key = "guids", width = 58, limits = "guids", format = "%.1f" },
  { title = "State", key = "state", width = 56 },
}

local BUTTONS = {
  { "Check now", "Look for players, pets, fights and ships in the wrong layer", "Check" },
  { "Info", "The numbers of the selected map in the chat", "Info" },
  { "Open layer", "One more layer of the selected map", "Open" },
  { "Close layer", "The last layer of the selected map takes no more players", "Close" },
  { "Go to layer", "Go to the selected layer of the map you are on", "Go" },
  { "Move target", "Send your target to the selected layer of the map you are on", "MoveTarget" },
  { "Why", "Where your target (or you) is, and what a change would wait for", "Why" },
  { "Automatic", "Your target (or you) needs no layer by order any more", "Auto" },
}

local window
local dirtyCharts = {}

local function BuildText(parent, width, x, y, object)
  local text = parent:CreateFontString(nil, "ARTWORK", object or "GameFontHighlightSmall")
  text:SetPoint("TOPLEFT", parent, "TOPLEFT", x, y)
  text:SetWidth(width)
  text:SetHeight(12)
  text:SetJustifyH("LEFT")
  return text
end

local function BuildPanel(width, height, x, y)
  local panel = CreateFrame("Frame", nil, window)
  panel:SetPoint("TOPLEFT", window, "TOPLEFT", x, y)
  panel:SetWidth(width)
  panel:SetHeight(height)
  local background = panel:CreateTexture(nil, "BACKGROUND")
  background:SetAllPoints(panel)
  background:SetTexture(0, 0, 0, 0.6)
  return panel
end

-- ============================================================
-- Charts
-- ============================================================

local function BuildChart(index, chart)
  local x = MARGIN + (index - 1) % 2 * (CHART_WIDTH + 12)
  local y = -64 - math.floor((index - 1) / 2) * (CHART_HEIGHT + 6)
  local panel = BuildPanel(CHART_WIDTH, CHART_HEIGHT, x, y)
  BuildText(panel, GRAPH_WIDTH, 6, -5, "GameFontNormalSmall"):SetText(chart.title)
  chart.legend = BuildText(panel, GRAPH_WIDTH, 6, -19)

  local graph = LibStub("Graph-1.0"):CreateGraphLine("ma_serverload_graph_" .. chart.key, panel, "TOPLEFT", "TOPLEFT",
    6, -35, GRAPH_WIDTH, GRAPH_HEIGHT)
  graph:SetXAxis(-ServerLoad.CHART_TIME, 0)
  graph:SetGridColor({ 0.5, 0.5, 0.5, 0.25 })
  graph:SetAxisColor({ 0.7, 0.7, 0.7, 0.5 })
  graph:SetAxisDrawing(false, true)
  graph:SetYLabels(true, false)
  chart.graph = graph
end

local function GetColorCode(color)
  return string.format("|cff%02x%02x%02x", math.floor(color[1] * 255), math.floor(color[2] * 255),
    math.floor(color[3] * 255))
end

local function DrawChart(chart)
  local series = ServerLoad:GetSeries(chart.key)
  local highest = chart.lowest
  local names = {}
  for i, line in ipairs(series) do
    table.insert(names, GetColorCode(COLORS[i]) .. line.name .. "|r")
    for _, point in ipairs(line.points) do
      highest = math.max(highest, point[2])
    end
  end
  chart.legend:SetText(table.concat(names, "   "))

  local graph = chart.graph
  local top, step = ServerLoad:GetAxis(highest)
  graph:ResetData()
  graph:SetYAxis(0, top)
  graph:SetGridSpacing(120, step)
  if chart.key == "tick" then
    local limit = ServerLoad.LIMITS.tick[1]
    graph:AddDataSeries({ { -ServerLoad.CHART_TIME, limit }, { 0, limit } }, TICK_LIMIT_COLOR)
  end
  for i, line in ipairs(series) do
    local color = COLORS[i]
    graph:AddDataSeries(line.points, { color[1], color[2], color[3], 1 })
  end
end

-- ============================================================
-- The layers and the warnings
-- ============================================================

local function BuildCells(parent, object)
  local cells = {}
  local x = 4
  for i, column in ipairs(COLUMNS) do
    cells[i] = BuildText(parent, column.width - 6, x, -2, object)
    cells[i]:SetJustifyH(column.justify or "RIGHT")
    x = x + column.width
  end
  return cells
end

local function UpdateRows()
  local rows = ServerLoad:GetRows()
  FauxScrollFrame_Update(window.scroll, #rows, ROWS, ROW_HEIGHT)
  local offset = FauxScrollFrame_GetOffset(window.scroll)
  local selected = ServerLoad.selected
  for i, button in ipairs(window.rows) do
    local row = rows[i + offset]
    button.row = row
    if row then
      for number, column in ipairs(COLUMNS) do
        local value = row[column.key]
        local text = column.format and string.format(column.format, value) or tostring(value)
        local color = column.limits and ServerLoad:GetColor(column.limits, value) or ""
        button.cells[number]:SetText(color .. text)
      end
      if selected and selected.map == row.map and selected.layer == row.layer then
        button.mark:Show()
      else
        button.mark:Hide()
      end
      button:Show()
    else
      button:Hide()
    end
  end
end

local function BuildTable()
  local width = 8
  for _, column in ipairs(COLUMNS) do
    width = width + column.width
  end

  local panel = BuildPanel(width, (ROWS + 1) * ROW_HEIGHT + 4, MARGIN, -308)
  local header = CreateFrame("Frame", nil, panel)
  header:SetPoint("TOPLEFT", panel, "TOPLEFT", 0, 0)
  header:SetWidth(width)
  header:SetHeight(ROW_HEIGHT)
  for i, cell in ipairs(BuildCells(header, "GameFontNormalSmall")) do
    cell:SetText(COLUMNS[i].title)
  end

  window.rows = {}
  for i = 1, ROWS do
    local button = CreateFrame("Button", "ma_serverload_row" .. i, panel)
    button:SetPoint("TOPLEFT", panel, "TOPLEFT", 0, -i * ROW_HEIGHT)
    button:SetWidth(width)
    button:SetHeight(ROW_HEIGHT)
    button:SetHighlightTexture("Interface\\QuestFrame\\UI-QuestTitleHighlight", "ADD")
    button.mark = button:CreateTexture(nil, "BACKGROUND")
    button.mark:SetAllPoints(button)
    button.mark:SetTexture(0.3, 0.45, 0.7, 0.5)
    button.cells = BuildCells(button)
    button:SetScript("OnClick", function(self)
      local selected = ServerLoad.selected
      local isSelected = selected and selected.map == self.row.map and selected.layer == self.row.layer
      ServerLoad:Select(not isSelected and self.row or nil)
    end)
    window.rows[i] = button
  end

  local scroll = CreateFrame("ScrollFrame", "ma_serverload_scroll", panel, "FauxScrollFrameTemplate")
  scroll:SetPoint("TOPLEFT", panel, "TOPLEFT", 0, -ROW_HEIGHT)
  scroll:SetWidth(width)
  scroll:SetHeight(ROWS * ROW_HEIGHT)
  scroll:SetScript("OnVerticalScroll", function(self, offset)
    FauxScrollFrame_OnVerticalScroll(self, offset, ROW_HEIGHT, UpdateRows)
  end)
  window.scroll = scroll
  return width
end

local function BuildWarnings(x)
  local width = WIDTH - MARGIN - x
  local panel = BuildPanel(width, (ROWS + 1) * ROW_HEIGHT + 4, x, -308)
  BuildText(panel, width - 8, 4, -2, "GameFontNormalSmall"):SetText("Warnings (mouse wheel: older)")

  local list = CreateFrame("ScrollingMessageFrame", "ma_serverload_warnings", panel)
  list:SetPoint("TOPLEFT", panel, "TOPLEFT", 4, -ROW_HEIGHT)
  list:SetPoint("BOTTOMRIGHT", panel, "BOTTOMRIGHT", -4, 4)
  list:SetFontObject(GameFontHighlightSmall)
  list:SetJustifyH("LEFT")
  list:SetFading(false)
  list:SetMaxLines(40)
  list:EnableMouseWheel(true)
  list:SetScript("OnMouseWheel", function(self, delta)
    if delta > 0 then
      self:ScrollUp()
    else
      self:ScrollDown()
    end
  end)
  window.warnings = list
end

local function UpdateWarnings()
  if window.shownWarnings == ServerLoad.warnings then
    return
  end

  window.shownWarnings = ServerLoad.warnings
  window.warnings:Clear()
  for _, warning in ipairs(ServerLoad.warnings) do
    window.warnings:AddMessage("|cffffd200" .. date("%H:%M", warning.time) .. "|r " .. warning.text)
  end
end

-- ============================================================
-- The window
-- ============================================================

local function UpdateText()
  local problem = ServerLoad:GetProblem()
  if ServerLoad.record then
    window.headLine:SetText(ServerLoad:GetHeadLine())
    window.layerLine:SetText(problem and "|cffff5050" .. problem .. "|r" or ServerLoad:GetLayerLine())
  else
    window.headLine:SetText(problem)
    window.layerLine:SetText("")
  end
end

local function Update()
  UpdateText()
  UpdateRows()
  UpdateWarnings()
  for i in ipairs(CHARTS) do
    dirtyCharts[i] = true
  end
end

local function BuildWindow()
  local style = AzerothAdmin.db.account.style
  local background, button = style.color.backgrounds, style.color.buttons
  window = FrameLib:BuildFrame({
    name = "ma_serverload_window",
    group = GROUP,
    parent = UIParent,
    texture = { color = { background.r, background.g, background.b, style.transparency.backgrounds } },
    size = { width = WIDTH, height = HEIGHT },
    setpoint = { pos = "CENTER" },
    frameStrata = "HIGH",
    draggable = true,
    hidden = true,
  })
  window:SetClampedToScreen(true)
  window:SetToplevel(true)
  table.insert(UISpecialFrames, "ma_serverload_window")

  FrameLib:BuildFontString({ name = "ma_serverload_title", group = GROUP, parent = window, text = "Server load",
    setpoint = { pos = "TOP", offY = -8 } })
  window.headLine = BuildText(window, WIDTH - 2 * MARGIN, MARGIN, -28)
  window.layerLine = BuildText(window, WIDTH - 2 * MARGIN, MARGIN, -44)

  local function BuildButton(name, text, tooltip, width, setpoint, OnClick)
    FrameLib:BuildButton({
      name = name,
      group = GROUP,
      parent = window,
      texture = { color = { button.r, button.g, button.b, style.transparency.buttons } },
      size = { width = width, height = 22 },
      setpoint = setpoint,
      text = text,
    })
    AzerothAdmin:PrepareScript(_G[name], tooltip, OnClick)
  end

  BuildButton("ma_serverload_close", "X", "Close", 22, { pos = "TOPRIGHT", offX = -4, offY = -4 }, function()
    window:Hide()
  end)

  for i, chart in ipairs(CHARTS) do
    BuildChart(i, chart)
  end
  local tableWidth = BuildTable()
  BuildWarnings(MARGIN + tableWidth + 28)

  BuildText(window, WIDTH - 2 * MARGIN, MARGIN, -475, "GameFontDisableSmall"):SetText(
    "The charts show the last ten minutes. Click a map for its layers, once more for all maps.")

  local space = (WIDTH - 2 * MARGIN + 6) / #BUTTONS
  for i, entry in ipairs(BUTTONS) do
    local setpoint = { pos = "BOTTOMLEFT", offX = MARGIN + (i - 1) * space, offY = 10 }
    BuildButton("ma_serverload_button" .. i, entry[1], entry[2], space - 6, setpoint, function()
      ServerLoad[entry[3]](ServerLoad)
    end)
  end

  window:SetScript("OnShow", function()
    ServerLoad:Start(Update)
    Update()
  end)
  window:SetScript("OnHide", function() ServerLoad:Stop() end)

  -- One chart per frame, so that nobody feels it
  window:SetScript("OnUpdate", function(self, elapsed)
    for i, chart in ipairs(CHARTS) do
      if dirtyCharts[i] then
        dirtyCharts[i] = nil
        DrawChart(chart)
        return
      end
    end

    self.wait = (self.wait or 0) - elapsed
    if self.wait <= 0 then
      self.wait = 1
      UpdateText()
    end
  end)
end

function AzerothAdmin:OpenServerLoad()
  if not window then
    BuildWindow()
  end
  window:Show()
end
