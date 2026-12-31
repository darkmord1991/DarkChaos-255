-- Frames_Charts.lua - line charts, for the "Server load" window and the Server tab.
--
-- A chart is a dark panel with a title, one line of names or numbers and the graph under it. Its lines are a list of
-- { name, points = { { seconds before now, value }, ... }, slot = place among the colours, text = shown in place of
-- the name }.

local Charts = {}
AzerothAdmin.Charts = Charts

local MARGIN = 6
local HEAD_HEIGHT = 35
local FOOT_HEIGHT = 5

local LIMIT_COLOR = { 0.9, 0.25, 0.25, 0.8 }

-- Colours that can also be told apart with a colour weakness
local COLORS = {
  { 0.34, 0.71, 0.91 }, { 0.90, 0.62, 0.00 }, { 0.00, 0.75, 0.52 }, { 0.90, 0.55, 0.75 }, { 0.94, 0.89, 0.26 },
  { 0.84, 0.42, 0.10 },
}

local function GetColorCode(color)
  return string.format("|cff%02x%02x%02x", math.floor(color[1] * 255), math.floor(color[2] * 255),
    math.floor(color[3] * 255))
end

function Charts:BuildText(parent, width, x, y, object)
  local text = parent:CreateFontString(nil, "ARTWORK", object or "GameFontHighlightSmall")
  text:SetPoint("TOPLEFT", parent, "TOPLEFT", x, y)
  text:SetWidth(width)
  text:SetHeight(12)
  text:SetJustifyH("LEFT")
  return text
end

function Charts:BuildPanel(parent, width, height, x, y)
  local panel = CreateFrame("Frame", nil, parent)
  panel:SetPoint("TOPLEFT", parent, "TOPLEFT", x, y)
  panel:SetWidth(width)
  panel:SetHeight(height)
  local background = panel:CreateTexture(nil, "BACKGROUND")
  background:SetAllPoints(panel)
  background:SetTexture(0, 0, 0, 0.6)
  return panel
end

-- lowest: the axis reaches at least up to here. lines: about so many lines across. limit: a red line at this value.
function Charts:Build(options)
  local width = options.width - 2 * MARGIN
  local height = options.height - HEAD_HEIGHT - FOOT_HEIGHT
  local panel = self:BuildPanel(options.parent, options.width, options.height, options.x, options.y)
  local chart = { panel = panel, lowest = options.lowest, lines = options.lines, limit = options.limit }

  self:BuildText(panel, width, MARGIN, -5, "GameFontNormalSmall"):SetText(options.title)
  chart.legend = self:BuildText(panel, width, MARGIN, -19)

  local graph = LibStub("Graph-1.0"):CreateGraphLine(options.name, panel, "TOPLEFT", "TOPLEFT", MARGIN, -HEAD_HEIGHT,
    width, height)
  graph:SetGridColor({ 0.5, 0.5, 0.5, 0.25 })
  graph:SetAxisColor({ 0.7, 0.7, 0.7, 0.5 })
  graph:SetAxisDrawing(false, true)
  graph:SetYLabels(true, false)
  chart.graph = graph

  chart.hint = self:BuildText(panel, width, MARGIN, -HEAD_HEIGHT - height / 2 + 6, "GameFontDisableSmall")
  chart.hint:SetJustifyH("CENTER")
  return chart
end

-- The highest value a chart shows, and the distance of its lines
function Charts:GetAxis(highest, lines)
  for power = -1, 6 do
    for _, factor in ipairs({ 1, 2, 5 }) do
      local step = factor * 10 ^ power
      if step * lines >= highest then
        return math.max(highest * 1.1, step * 2), step
      end
    end
  end
  return highest, highest
end

-- seconds: the time from the left to the right edge. hint: what is said while there is no line yet.
function Charts:Draw(chart, series, seconds, hint)
  local highest = chart.lowest
  local names = {}
  local hasLine = false
  for i, line in ipairs(series) do
    table.insert(names, GetColorCode(COLORS[line.slot or i]) .. (line.text or line.name) .. "|r")
    hasLine = hasLine or #line.points > 1
    for _, point in ipairs(line.points) do
      highest = math.max(highest, point[2])
    end
  end
  chart.legend:SetText(table.concat(names, "   "))
  chart.hint:SetText(not hasLine and hint or "")

  local graph = chart.graph
  local top, step = self:GetAxis(highest, chart.lines)
  graph:ResetData()
  graph:SetXAxis(-seconds, 0)
  graph:SetYAxis(0, top)
  graph:SetGridSpacing(seconds / 5, step)
  if chart.limit and chart.limit < top then
    graph:AddDataSeries({ { -seconds, chart.limit }, { 0, chart.limit } }, LIMIT_COLOR)
  end
  for i, line in ipairs(series) do
    local color = COLORS[line.slot or i]
    graph:AddDataSeries(line.points, { color[1], color[2], color[3], 1 })
  end
end
