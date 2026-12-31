-- ServerStats.lua - the numbers for the charts of the Server tab (Frames/Frames_ServerCharts.lua).
--
-- One sample every few seconds while the tab is open; nothing is saved. The load comes from Commands/ServerLoad.lua.
-- The median and the longest update are only in ".server info", which the tab asks for now and then. Its answer goes
-- into the tab and not into the chat. On a server without the load module it is the only source.

local Locale = LibStub("AceLocale-3.0"):GetLocale("AzerothAdmin")
local ServerLoad = AzerothAdmin.ServerLoad

local SAMPLE_INTERVAL = 5
local MAX_SAMPLES = ServerLoad.CHART_TIME / SAMPLE_INTERVAL
local SHORTEST_CHART = 60

local DEFAULT_INFO_INTERVAL = 60
local MIN_INFO_INTERVAL, MAX_INFO_INTERVAL = 10, 3600
local INFO_ANSWER_TIME = 3      -- so long the lines of the answer stay out of the chat

local MAP_LINES = 4

-- The lines of ".server info" (cs_server.cpp, HandleServerInfoCommand)
local INFO_LINES = {
  "^AzerothCore rev%. ", "^Connected players: ", "^Characters in world: ", "^Minimum account security level to log in: ",
  "^Server uptime: ", "^Update time diff: ", "^|%- Mean: ", "^|%- Median: ", "^|%- Percentiles %(",
  "^Time left until shutdown/restart: ", "^Previous session ", "^|%- Reason: ",
}

local ServerStats = { samples = {} }
AzerothAdmin.ServerStats = ServerStats

-- ============================================================
-- .server info
-- ============================================================

-- The setting used to count frames (50000 for about 14 minutes). Such a number is the default now.
function ServerStats:GetInfoInterval()
  local seconds = tonumber(AzerothAdmin.db.profile.style.delayparam)
  if not seconds or seconds > MAX_INFO_INTERVAL then
    return DEFAULT_INFO_INTERVAL
  end
  return math.max(math.floor(seconds), MIN_INFO_INTERVAL)
end

-- Returns what is used from now on
function ServerStats:SetInfoInterval(text)
  AzerothAdmin.db.profile.style.delayparam = text
  local seconds = self:GetInfoInterval()
  AzerothAdmin.db.profile.style.delayparam = tostring(seconds)
  self.infoWait = 0
  return seconds
end

local hideUntil = 0

local function IsAnswer(text)
  for _, pattern in ipairs(INFO_LINES) do
    if text:find(pattern) then
      return true
    end
  end
  return false
end

local function HideAnswer(self, event, text)
  return GetTime() < hideUntil and type(text) == "string" and IsAnswer(text)
end

local function AskForInfo()
  hideUntil = GetTime() + INFO_ANSWER_TIME
  AzerothAdmin:ChatMsg(".server info")
end

-- A line of the answer, for the tab and for the corner below it. Returns whether it is one.
function ServerStats:ReadInfoLine(text)
  if type(text) ~= "string" or not IsAnswer(text) then
    return false
  end

  local players, peak = text:match("^Connected players: (%d+) %(peak: (%d+)%)")
  local online = text:match("^Characters in world: (%d+)")
  local uptime = text:match("^Server uptime: (.+)")
  if players then
    self.players = players
    ma_infoonlinetext:SetText(Locale["info_online"] .. players)
    ma_infomaxonlinetext:SetText(Locale["info_maxonline"] .. peak)
  elseif online then
    self.online = tonumber(online)
    ma_infoonlinetext:SetText(string.format("%s%s, with bots %s", Locale["info_online"], self.players or 0, online))
  elseif uptime then
    ma_infouptimetext:SetText(Locale["info_uptime"] .. uptime)
  end

  local diff = text:match("^Update time diff: (%d+)")
  local mean = text:match("^|%- Mean: (%d+)")
  local median = text:match("^|%- Median: (%d+)")
  local p95, p99, longest = text:match("^|%- Percentiles %b(): (%d+)ms, (%d+)ms, (%d+)ms")
  if diff then
    ma_difftext:SetText(diff .. "ms")
  elseif mean then
    self.mean = tonumber(mean)
    ma_meantextoutput:SetText(mean .. "ms")
  elseif median then
    ma_mediantextoutput:SetText(median .. "ms")
  elseif p95 then
    ma_percentilestextoutput:SetText(string.format("%sms, %sms, %sms", p95, p99, longest))
    self.info = { time = GetTime(), mean = self.mean, p95 = tonumber(p95), online = self.online }
  end
  return true
end

-- ============================================================
-- Samples
-- ============================================================

local function TakeSample()
  local now = GetTime()
  local samples = ServerStats.samples
  local last = samples[#samples]
  -- After a pause the charts would show a line that nobody measured.
  if last and now - last.time > 3 * SAMPLE_INTERVAL then
    samples = {}
    ServerStats.samples = samples
  end

  local _, _, latency = GetNetStats()
  local sample = { time = now, latency = latency, fps = GetFramerate() }
  local record, info = ServerLoad.record, ServerStats.info
  if record and not ServerLoad:GetProblem() then
    sample.mean, sample.p95 = record.w, record.w95
    sample.players, sample.bots, sample.online = record.p, record.b, record.p + record.b
  elseif info and now - info.time < 2 * ServerStats:GetInfoInterval() then
    sample.mean, sample.p95, sample.online = info.mean, info.p95, info.online
  end

  table.insert(samples, sample)
  while #samples > MAX_SAMPLES or samples[1].time < now - ServerLoad.CHART_TIME do
    table.remove(samples, 1)
  end
end

local frame = CreateFrame("Frame")
frame:Hide()
frame:SetScript("OnEvent", function(self, event, text) ServerStats:ReadInfoLine(text) end)
frame:SetScript("OnUpdate", function(self, elapsed)
  ServerStats.infoWait = ServerStats.infoWait - elapsed
  if ServerStats.infoWait <= 0 then
    ServerStats.infoWait = ServerStats:GetInfoInterval()
    AskForInfo()
  end

  self.sampleWait = self.sampleWait - elapsed
  if self.sampleWait <= 0 then
    self.sampleWait = SAMPLE_INTERVAL
    TakeSample()
    ServerStats.onChanged()
  end
end)

-- The load of the server is new: the first sample does not wait.
local function OnLoadChanged()
  local samples = ServerStats.samples
  local last = samples[#samples]
  if not last or not last.mean then
    frame.sampleWait = 0
  end
end

-- The tab is open. onChanged runs after every sample.
function ServerStats:Start(onChanged)
  if not self.hasFilter then
    self.hasFilter = true
    ChatFrame_AddMessageEventFilter("CHAT_MSG_SYSTEM", HideAnswer)
  end

  self.onChanged = onChanged
  self.infoWait = 0
  frame.sampleWait = 1
  frame:RegisterEvent("CHAT_MSG_SYSTEM")
  frame:Show()
  ServerLoad:Start(OnLoadChanged)
end

function ServerStats:Stop()
  frame:Hide()
  frame:UnregisterEvent("CHAT_MSG_SYSTEM")
  ServerLoad:Stop(OnLoadChanged)
end

-- ============================================================
-- Charts
-- ============================================================

local function GetPoints(samples, key)
  local points = {}
  for _, sample in ipairs(samples) do
    if sample[key] then
      table.insert(points, { sample.time - samples[#samples].time, sample[key] })
    end
  end
  return points
end

local function GetText(kind, value)
  return string.format("%s%d ms|r", ServerLoad:GetColor(kind, value), value)
end

-- chart: "world", "online", "latency" or "maps". The lines for Charts:Draw
function ServerStats:GetSeries(chart)
  local samples = self.samples
  local newest = samples[#samples]
  if chart == "maps" then
    local series = ServerLoad:GetMapSeries("tick", MAP_LINES)
    for _, line in ipairs(series) do
      line.text = string.format("%s|r %s%.1f", line.name, ServerLoad:GetColor("tick", line.value), line.value)
    end
    return series
  elseif not newest then
    return {}
  elseif chart == "latency" then
    return { { points = GetPoints(samples, "latency"), text = string.format("%d ms|r  %d fps", newest.latency,
      newest.fps) } }
  elseif chart == "online" and newest.online then
    local text = newest.bots and string.format("%d bots|r  %d player%s", newest.bots, newest.players,
      newest.players == 1 and "" or "s") or string.format("%d characters", newest.online)
    return { { points = GetPoints(samples, "online"), text = text } }
  elseif chart == "world" and newest.mean then
    return {
      { points = GetPoints(samples, "mean"), text = "mean|r " .. GetText("world", newest.mean) },
      { points = GetPoints(samples, "p95"), text = "95%|r " .. GetText("world", newest.p95) },
    }
  end
  return {}
end

-- The time all charts show: from the oldest sample on, in whole minutes
function ServerStats:GetChartTime()
  local oldest = 0
  for _, samples in ipairs({ self.samples, ServerLoad.samples }) do
    if samples[1] then
      oldest = math.max(oldest, samples[#samples].time - samples[1].time)
    end
  end
  return math.min(math.max(math.ceil(oldest / 60) * 60, SHORTEST_CHART), ServerLoad.CHART_TIME)
end

-- What a chart says while it has no line
function ServerStats:GetHint(chart)
  if chart ~= "latency" then
    local problem = ServerLoad:GetProblem()
    if problem and (chart == "maps" or not self.info) then
      return problem
    end
  end
  return "The line starts in a few seconds."
end
