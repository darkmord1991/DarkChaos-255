-- ServerLoad.lua - the load of the maps and their layers, for the window in Frames/Frames_ServerLoad.lua and the charts
-- of the Server tab.
--
-- While one of the two is open the server sends one record per interval, and its warnings as they come (module LAYR,
-- AddonExtension/dc_addon_layers.cpp). Here are the subscription, the last ten minutes for the charts, and what the
-- buttons do. Nothing is saved. A map without layers has one layer here.

local MODULE = "LAYR"
local PERMISSION_DENIED = 1     -- ErrorCode::PERMISSION_DENIED
local MODULE_DISABLED = 2       -- ErrorCode::MODULE_DISABLED

local INTERVAL = 5
local RENEW_INTERVAL = 60       -- the server forgets a window after two minutes
local ANSWER_TIME = 10
local MAX_SAMPLES = 120
local MAX_SERIES = 6
local RANKED_SAMPLES = 12       -- the slowest maps are those of the last minute, so that they do not change all the time
local MAX_WARNINGS = 20

local CHART_TIME = MAX_SAMPLES * INTERVAL

-- In the order of the server (MapLayerMgr::Reason)
local REASONS = { "group", "follow", "place", "order", "closing", "room", "storm" }
local REASON_NAMES = {
  group = "group", follow = "follow", place = "event", order = "game master", closing = "layer closes",
  room = "bots make room", storm = "stress test",
}

local ServerLoad = {
  CHART_TIME = CHART_TIME,
  -- Yellow and red from here on. tick: the server opens one more layer from 20 ms on (DC.Layers.OpenAtTickMs).
  LIMITS = { tick = { 20, 40 }, world = { 50, 100 }, guids = { 60, 80 } },
  samples = {},
  sampleCount = 0,
  warnings = {},
  listeners = {},   -- [function] = true: who shows the numbers
  slots = {},       -- [number of lines] = { [map id] = its place among the colours }
}
AzerothAdmin.ServerLoad = ServerLoad

-- ============================================================
-- What the server sends
-- ============================================================

local function ReadSample(data)
  local seconds = math.max((tonumber(data.dt) or 0) / 1000, 0.001)
  local sample = { time = GetTime(), cost = (tonumber(data.ct) or 0) / seconds, changes = {}, maps = {} }
  for _, map in ipairs(data.maps or {}) do
    local entry = { tick = 0, players = 0, changes = {}, layers = {} }
    for number, row in ipairs(map.l or {}) do
      local layer = { tick = row[3], players = row[1] + row[2] }
      entry.layers[number] = layer
      entry.tick = math.max(entry.tick, layer.tick)
      entry.players = entry.players + layer.players
    end
    for reason, count in pairs(map.c or {}) do
      entry.changes[reason] = count * 60 / seconds
      sample.changes[reason] = (sample.changes[reason] or 0) + entry.changes[reason]
    end
    sample.maps[map.m] = entry
  end
  return sample
end

local function OnLoad(data)
  if type(data) ~= "table" or type(data.maps) ~= "table" then
    return
  end

  -- After a pause the charts would show a line that nobody measured.
  local samples = ServerLoad.samples
  local last = samples[#samples]
  if last and GetTime() - last.time > 3 * INTERVAL then
    samples = {}
    ServerLoad.samples = samples
  end

  local sample = ReadSample(data)
  ServerLoad.sampleCount = ServerLoad.sampleCount + 1
  sample.number = ServerLoad.sampleCount
  table.insert(samples, sample)
  while #samples > MAX_SAMPLES or samples[1].time < sample.time - CHART_TIME do
    table.remove(samples, 1)
  end

  ServerLoad.record = data
  ServerLoad.refusal = nil
  if ServerLoad.selected and not sample.maps[ServerLoad.selected.map] then
    ServerLoad.selected = nil
  end
  ServerLoad:Changed()
end

local function OnWarnings(data)
  if type(data) ~= "table" or type(data.w) ~= "table" then
    return
  end

  -- The same fault again replaces the older line.
  local isNew = {}
  for _, row in ipairs(data.w) do
    isNew[tostring(row[2])] = true
  end

  local warnings = {}
  for _, warning in ipairs(data.all and {} or ServerLoad.warnings) do
    if not isNew[warning.text] then
      table.insert(warnings, warning)
    end
  end
  for _, row in ipairs(data.w) do
    table.insert(warnings, { time = time() - (tonumber(row[1]) or 0), text = tostring(row[2]) })
  end
  while #warnings > MAX_WARNINGS do
    table.remove(warnings, 1)
  end
  ServerLoad.warnings = warnings
  ServerLoad:Changed()
end

local function OnError(code, message)
  ServerLoad:StopAsking()
  if code == PERMISSION_DENIED then
    ServerLoad.refusal = "Only game masters may see the load of the server."
  elseif code == MODULE_DISABLED then
    ServerLoad.refusal = "This server does not send its load."
  else
    ServerLoad.refusal = tostring(message or "The server refused.")
  end
  ServerLoad:Changed()
end

-- The answer to "Check now" is in the chat. Its last line is the result.
local function OnSystemMessage(text)
  local result = type(text) == "string" and text:match("^verify: (.+)$")
  if result then
    ServerLoad.check = { time = GetTime(), text = result, isGood = result == "ok" }
    ServerLoad:Changed()
  end
end

-- ============================================================
-- The subscription
-- ============================================================

local function GetProtocol()
  local DC = rawget(_G, "DCAddonProtocol")
  local opcodes = DC and DC.Opcode and DC.Opcode.Layers
  if opcodes then
    return DC, opcodes
  end
end

local frame = CreateFrame("Frame")
frame:Hide()
frame:SetScript("OnEvent", function(self, event, text) OnSystemMessage(text) end)
frame:SetScript("OnUpdate", function(self, elapsed)
  self.wait = self.wait - elapsed
  if self.wait <= 0 then
    ServerLoad:Ask()
  end
end)

function ServerLoad:StopAsking()
  frame:Hide()
end

function ServerLoad:Ask()
  local DC, opcodes = GetProtocol()
  frame.wait = self.record and RENEW_INTERVAL or INTERVAL
  if DC and DC:IsConnected() then
    DC:Request(MODULE, opcodes.CMSG_GM_WATCH, { i = INTERVAL })
  end
end

-- Somebody shows the numbers. onChanged runs with everything new, until Stop(onChanged).
function ServerLoad:Start(onChanged)
  local isRunning = next(self.listeners) ~= nil
  self.listeners[onChanged] = true
  if isRunning then
    return
  end

  self.record = nil
  self.refusal = nil
  self.startTime = GetTime()

  local DC, opcodes = GetProtocol()
  if DC and not self.isRegistered then
    self.isRegistered = true
    DC:RegisterHandler(MODULE, opcodes.SMSG_GM_LOAD, OnLoad)
    DC:RegisterHandler(MODULE, opcodes.SMSG_GM_WARNINGS, OnWarnings)
    DC:RegisterErrorHandler(MODULE, OnError)
  end

  frame:RegisterEvent("CHAT_MSG_SYSTEM")
  frame:Show()
  self:Ask()
end

function ServerLoad:Stop(onChanged)
  if not self.listeners[onChanged] then
    return
  end
  self.listeners[onChanged] = nil
  if next(self.listeners) then
    return
  end

  frame:UnregisterEvent("CHAT_MSG_SYSTEM")
  self:StopAsking()

  local DC, opcodes = GetProtocol()
  if DC and DC:IsConnected() then
    DC:Request(MODULE, opcodes.CMSG_GM_STOP, {})
  end
end

function ServerLoad:Changed()
  for onChanged in pairs(self.listeners) do
    onChanged()
  end
end

-- Why there are no numbers, or nil
function ServerLoad:GetProblem()
  if not GetProtocol() then
    return "DC-AddonProtocol is missing or too old."
  end
  if self.refusal then
    return self.refusal
  end
  if not self.record then
    return GetTime() - self.startTime > ANSWER_TIME and "The server does not answer." or "Waiting for the server..."
  end

  local age = GetTime() - self.samples[#self.samples].time
  if age > 3 * INTERVAL then
    return string.format("The last numbers are %d seconds old.", math.floor(age))
  end
end

-- ============================================================
-- What the window shows
-- ============================================================

-- kind: a key of LIMITS
function ServerLoad:GetColor(kind, value)
  local limits = self.LIMITS[kind]
  if value >= limits[2] then
    return "|cffff5050"
  elseif value >= limits[1] then
    return "|cffffd200"
  end
  return "|cffffffff"
end

-- One per layer: { map, layer, name, players, bots, tick, updates, guids, state }
function ServerLoad:GetRows()
  local rows = {}
  for _, map in ipairs(self.record and self.record.maps or {}) do
    local hasLayers = map.x > 1
    for number, numbers in ipairs(map.l) do
      local players, bots, tick, updates, guids, isOpen = unpack(numbers)
      local state = ""
      if hasLayers then
        state = isOpen and "open" or players + bots > 0 and "closing" or "closed"
      end
      table.insert(rows, {
        map = map.m, layer = number, mapName = map.n, name = hasLayers and map.n .. " " .. number or map.n,
        players = players, bots = bots, tick = tick, updates = updates, guids = guids, state = state,
      })
    end
  end
  return rows
end

function ServerLoad:GetSelectedRow()
  for _, row in ipairs(self.selected and self:GetRows() or {}) do
    if row.map == self.selected.map and row.layer == self.selected.layer then
      return row
    end
  end
end

function ServerLoad:Select(row)
  self.selected = row and { map = row.map, layer = row.layer }
  self:Changed()
end

function ServerLoad:GetHeadLine()
  local slowest
  for _, row in ipairs(self:GetRows()) do
    if not slowest or row.tick > slowest.tick then
      slowest = row
    end
  end

  local record = self.record
  local text = string.format("World update %s%d ms|r (95%%: %s%d ms|r)    Players %d    Bots %d",
    self:GetColor("world", record.w), record.w, self:GetColor("world", record.w95), record.w95, record.p, record.b)
  if slowest then
    text = text .. string.format("    Slowest: %s, %s%.1f ms|r", slowest.name, self:GetColor("tick", slowest.tick),
      slowest.tick)
  end
  return text
end

function ServerLoad:GetLayerLine()
  local record = self.record
  local text = "Layers: off"
  if record.e then
    text = record.a and "Layers: open and close by themselves" or "Layers: by command only"
    local check = self.check
    if check then
      text = text .. string.format("    Last check: %s%s|r, %d min ago", check.isGood and "|cffffffff" or "|cffff5050",
        check.text, math.floor((GetTime() - check.time) / 60))
    end
  end
  return text
end

-- ============================================================
-- Charts
-- ============================================================

-- GetValue(sample) for every sample, two of them as one point: { { seconds before the last one, value }, ... }
local function GetPoints(samples, GetValue)
  local points = {}
  local last = samples[#samples].time
  local pair, count, x, y
  local function Add()
    if count then
      table.insert(points, { x / count, y / count })
    end
  end

  for _, sample in ipairs(samples) do
    local value = GetValue(sample)
    if value then
      -- By the number of the sample, so that a point keeps its value when new ones come.
      if math.floor(sample.number / 2) ~= pair then
        Add()
        pair, count, x, y = math.floor(sample.number / 2), 0, 0, 0
      end
      count, x, y = count + 1, x + sample.time - last, y + value
    end
  end
  Add()
  return points
end

-- The maps of the newest sample with the longest ticks in the last minute, by map id
local function GetSlowestMaps(samples, count)
  local ticks, maps = {}, {}
  for map in pairs(samples[#samples].maps) do
    ticks[map] = 0
    table.insert(maps, map)
  end
  for i = math.max(1, #samples - RANKED_SAMPLES + 1), #samples do
    for map, entry in pairs(samples[i].maps) do
      if ticks[map] then
        ticks[map] = ticks[map] + entry.tick
      end
    end
  end

  table.sort(maps, function(a, b) return ticks[a] > ticks[b] or ticks[a] == ticks[b] and a < b end)
  while #maps > count do
    table.remove(maps)
  end
  table.sort(maps)
  return maps
end

-- A map keeps its place among the colours for as long as it is shown.
local function UpdateSlots(slots, maps)
  local isShown, isUsed = {}, {}
  for _, map in ipairs(maps) do
    isShown[map] = true
  end
  for map, slot in pairs(slots) do
    if isShown[map] then
      isUsed[slot] = true
    else
      slots[map] = nil
    end
  end

  local free = 1
  for _, map in ipairs(maps) do
    if not slots[map] then
      while isUsed[free] do
        free = free + 1
      end
      slots[map] = free
      isUsed[free] = true
    end
  end
end

-- One line for each of the slowest maps, at most count: { { name, slot, points, value }, ... }
function ServerLoad:GetMapSeries(chart, count)
  local series = {}
  local samples = self.samples
  local newest = samples[#samples]
  if not newest or not self.record then
    return series
  end

  local names = {}
  for _, map in ipairs(self.record.maps) do
    names[map.m] = map.n
  end

  local maps = GetSlowestMaps(samples, count)
  self.slots[count] = self.slots[count] or {}
  UpdateSlots(self.slots[count], maps)
  for _, map in ipairs(maps) do
    table.insert(series, {
      name = names[map], slot = self.slots[count][map], value = newest.maps[map][chart],
      points = GetPoints(samples, function(sample) return sample.maps[map] and sample.maps[map][chart] end),
    })
  end
  return series
end

-- chart: "tick" (ms), "players" (with bots), "changes" (per minute) or "cost" (ms per second of the world thread).
-- The lines are the maps, or the layers of the selected map: { { name, points }, ... }
function ServerLoad:GetSeries(chart)
  local series = {}
  local samples = self.samples
  local newest = samples[#samples]
  if not newest or not self.record then
    return series
  end

  local function Add(name, GetValue)
    table.insert(series, { name = name, points = GetPoints(samples, GetValue) })
  end

  local selected = self.selected and self.selected.map
  if chart == "cost" then
    Add("all changes", function(sample) return sample.cost end)
  elseif chart == "changes" then
    local function GetChanges(sample)
      local source = selected and sample.maps[selected] or not selected and sample
      return source and source.changes
    end
    for _, reason in ipairs(REASONS) do
      local isUsed = false
      for _, sample in ipairs(samples) do
        local changes = GetChanges(sample)
        isUsed = isUsed or changes and changes[reason]
      end
      if isUsed and #series < MAX_SERIES then
        Add(REASON_NAMES[reason], function(sample)
          local changes = GetChanges(sample)
          return changes and (changes[reason] or 0)
        end)
      end
    end
  elseif selected then
    for number in ipairs(newest.maps[selected].layers) do
      Add("Layer " .. number, function(sample)
        local map = sample.maps[selected]
        local layer = map and map.layers[number]
        return layer and layer[chart]
      end)
    end
  else
    series = self:GetMapSeries(chart, MAX_SERIES)
  end
  return series
end

-- ============================================================
-- The buttons
-- ============================================================

local function Command(text)
  AzerothAdmin:ChatMsg(".dca layer " .. text)
end

-- The selected row, or nil after a line that says what is missing
function ServerLoad:NeedRow(isOnOwnMap)
  local row = self:GetSelectedRow()
  if not row then
    AzerothAdmin:Print("Click a map in the list first.")
  elseif isOnOwnMap and row.map ~= self.record.m then
    AzerothAdmin:Print("Click a layer of the map you are on.")
  elseif isOnOwnMap and row.state == "" then
    AzerothAdmin:Print("This map has no layers.")
  else
    return row
  end
end

function ServerLoad:Check()
  Command("verify")
end

function ServerLoad:Info()
  local row = self:NeedRow()
  if row then
    Command("info " .. row.map)
  end
end

function ServerLoad:Open()
  local row = self:NeedRow()
  if row then
    AzerothAdmin:ShowConfirmDialog("Open one more layer of " .. row.mapName .. "?", function()
      Command("open " .. row.map)
    end)
  end
end

function ServerLoad:Close()
  local row = self:NeedRow()
  if row then
    AzerothAdmin:ShowConfirmDialog("Close the last layer of " .. row.mapName
      .. "? Its bots leave now, players after a notice.", function()
      Command("close " .. row.map)
    end)
  end
end

function ServerLoad:Go()
  local row = self:NeedRow(true)
  if row then
    Command("go " .. row.layer)
  end
end

function ServerLoad:MoveTarget()
  local row = self:NeedRow(true)
  if not row then
    return
  end

  local name = UnitName("target")
  if not name or not UnitIsPlayer("target") then
    AzerothAdmin:Print("Target a player first.")
    return
  end

  AzerothAdmin:ShowConfirmDialog("Move " .. name .. " to layer " .. row.layer .. "?", function()
    Command("move " .. name .. " " .. row.layer)
  end)
end

function ServerLoad:Why()
  Command("why")
end

function ServerLoad:Auto()
  Command("auto")
end
