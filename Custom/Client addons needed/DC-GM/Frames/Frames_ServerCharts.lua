-- Frames_ServerCharts.lua - the four charts of the Server tab. Their numbers are in Commands/ServerStats.lua.

local Charts = AzerothAdmin.Charts
local ServerStats = AzerothAdmin.ServerStats

local TOP, GAP = -8, 6
local HEIGHT = 92

local CHARTS = {
  { key = "world", title = "World update, ms", x = 10, width = 162, lowest = 28,
    tooltip = "How long one update of the whole server takes: the mean and the 95% value.\n"
      .. "The server rests until 25 ms are over, so it does not get shorter than that." },
  { key = "online", title = "Bots and players", x = 178, width = 162, lowest = 10,
    tooltip = "All characters in the world. The players are the ones without a bot." },
  { key = "latency", title = "Your latency, ms", x = 346, width = 162, lowest = 10,
    tooltip = "The way to the server and back, as the client measures it every 30 seconds, and your frames per second." },
  { key = "maps", title = "Slowest maps, tick in ms", x = 10, row = 1, width = 498, lowest = 5,
    tooltip = "How long one update of a map takes, for the slowest maps of the last minute.\n"
      .. "All maps, their layers and the buttons for them are in the Server load window." },
}

local panel
local dirtyCharts = {}

local function OnChanged()
  for i in ipairs(CHARTS) do
    dirtyCharts[i] = true
  end
end

local function DrawChart(chart)
  Charts:Draw(chart.view, ServerStats:GetSeries(chart.key), ServerStats:GetChartTime(), ServerStats:GetHint(chart.key))
end

function AzerothAdmin:CreateServerCharts()
  panel = CreateFrame("Frame", "ma_servercharts", ma_midframe)
  FrameLib:AddGroupFrame("server", panel)
  panel:Hide()
  panel:SetPoint("TOPLEFT", ma_midframe, "TOPLEFT", 0, 0)
  panel:SetWidth(515)
  panel:SetHeight(200)

  for _, chart in ipairs(CHARTS) do
    chart.view = Charts:Build({
      name = "ma_serverchart_" .. chart.key, parent = panel, title = chart.title, lowest = chart.lowest, lines = 2,
      x = chart.x, y = TOP - (chart.row or 0) * (HEIGHT + GAP), width = chart.width, height = HEIGHT,
    })
    chart.view.panel:EnableMouse(true)
    self:PrepareScript(chart.view.panel, chart.tooltip)
  end

  panel:SetScript("OnShow", function()
    ServerStats:Start(OnChanged)
    OnChanged()
  end)
  panel:SetScript("OnHide", function() ServerStats:Stop() end)

  -- One chart per frame, so that nobody feels it
  panel:SetScript("OnUpdate", function(self, elapsed)
    for i, chart in ipairs(CHARTS) do
      if dirtyCharts[i] then
        dirtyCharts[i] = nil
        DrawChart(chart)
        return
      end
    end

    -- Until the first numbers are there, the charts say what they wait for.
    self.wait = (self.wait or 0) - elapsed
    if self.wait <= 0 then
      self.wait = 1
      if #ServerStats.samples < 2 or AzerothAdmin.ServerLoad:GetProblem() then
        OnChanged()
      end
    end
  end)
end
