-- DCTools.lua - the DarkChaos server commands of the "DC Tools" tab (Frames/Frames_SectionDCTools.lua).
--
-- One entry per button: { caption, command, what it does, ask = true: confirm first, admin = true: for administrators }
-- In a command stand
--   {map id}     the text of the value field; the button does nothing without it
--   {map id?}    the same, but it may be empty
--   {@target}    the name of the targeted player or bot

local DCTools = {}
AzerothAdmin.DCTools = DCTools

DCTools.CATEGORIES = {
  {
    name = "Layers", help = "Copies of a full map. The window with all maps is on the Server tab.",
    { "Layers of a map", ".dca layer info {map id?}", "The layers of your map, or of the map in the value field" },
    { "Why", ".dca layer why", "Where your target (or you) is, and what a change would wait for" },
    { "Check", ".dca layer verify", "Look for players, pets, fights and ships in the wrong layer" },
    { "Go to layer", ".dca layer go {layer}", "Go to this layer of your map and stay there" },
    { "Automatic", ".dca layer auto", "Your target (or you) needs no layer by order any more" },
    { "Move target", ".dca layer move {@target} {layer}", "Send your target to this layer of its map", ask = true,
      admin = true },
    { "Open a layer", ".dca layer open {map id}", "One more layer of this map", ask = true, admin = true },
    { "Close a layer", ".dca layer close {map id}", "The last layer of this map closes: bots leave now, players after a "
      .. "notice", ask = true, admin = true },
    { "Testers: show", ".dca layer testers", "Do characters without a client stay where they are?", admin = true },
    { "Testers: stay", ".dca layer testers on", "Characters without a client are not moved to fill the layers evenly",
      admin = true },
    { "Testers: as bots", ".dca layer testers off", "Characters without a client are moved like bots", admin = true },
  },
  {
    name = "Bots", help = "Target a bot for the first two rows.",
    { "State", ".playerbots inspect {@target} state", "What the bot does now" },
    { "Action", ".playerbots inspect {@target} action", "Its last action" },
    { "Strategies", ".playerbots inspect {@target} strategy", "Its strategies" },
    { "Movement", ".playerbots inspect {@target} movement", "Where it goes, and how" },
    { "Its target", ".playerbots inspect {@target} target", "Whom it fights" },
    { "Travel", ".playerbots inspect {@target} travel", "Its travel target" },
    { "Quests, wandering", ".playerbots inspect {@target} rpg", "What it wants to do in the world" },
    { "Pet", ".playerbots pet {@target}", "Where its pet is, and why it did not come back" },
    { "Ask the bot", ".playerbots inspect {@target} {question}", "Another question: position, tpos, combat, hp, values, "
      .. "budget" },
    { "Order", ".playerbots exec {@target} {command}", "A bot command, as if its master had whispered it" },
    { "All bots", ".playerbots status", "How many bots are online, by faction and level" },
    { "Runs: status", ".playerbots dungeon status", "The dungeon and keystone runs of bots" },
    { "Runs: start one", ".playerbots dungeon start {dungeon or map id, normal/heroic/mythic?}",
      "Five bots play a dungeon; an empty value field takes any" },
    { "Runs: keystone", ".playerbots mplus start {map id, key level?}", "Five bots play a keystone" },
    { "Runs: next one now", ".playerbots dungeon auto now", "The automatic runs do not wait for their time" },
    { "Runs: automatic on", ".playerbots dungeon auto on", "Until the next reload of the settings" },
    { "Runs: automatic off", ".playerbots dungeon auto off", "Until the next reload of the settings", ask = true },
    { "Runs: stop all", ".playerbots dungeon stop", "Every run of bots ends", ask = true },
  },
  {
    name = "Dungeon Clear", help = "Bots clear the dungeon you are in, and test runs without a player.",
    { "On", ".dc on", "Your bots clear the dungeon" },
    { "Off", ".dc off", "They follow you again" },
    { "Pause", ".dc pause", "Wait; again: go on" },
    { "Skip", ".dc skip", "Leave out the next boss" },
    { "Pull to a camp", ".dc pull {on, off or dynamic}", "on: the tank brings enemies to a safe spot" },
    { "Status", ".dc status", "What the run does" },
    { "Bosses", ".dc bosses", "The bosses and their state" },
    { "Go to a boss", ".dc go {boss}", "This boss is next" },
    { "Camera: follow", ".dc spectate follow", "Watch your tank; again: your own eyes" },
    { "Camera: next", ".dc spectate next", "Watch the next bot" },
    { "Camera: free", ".dc spectate", "Fly around; again: your own eyes" },
    { "Test: dungeons", ".dc test list", "The names for a test run" },
    { "Test: start", ".dc test start {dungeon, heroic, size=10, level=80}", "Bots of their own play this dungeon" },
    { "Test: status", ".dc test status", "The test runs" },
    { "Test: watch", ".dc test watch", "Go to a test run and look on" },
    { "Test: watch next", ".dc test watch next", "Look at the next test run" },
    { "Test: watch off", ".dc test watch off", "Back to where you were" },
    { "Test: stop", ".dc test stop {id or all?}", "End test runs", ask = true },
    { "Test plan", ".dc test plan status", "The list of test runs that is worked off" },
    { "Lab: list", ".dc lab list", "The set-ups for single fights" },
    { "Lab: status", ".dc lab status", "The fights that run" },
    { "Dungeon queue", ".dc dungeonqueuefill status", "Bots that fill the dungeon queue" },
    { "Battle queue", ".dc bgqueuefill status", "Bots that fill the battleground queues" },
  },
  {
    name = "Mythic+", help = "Keystones, the vault, and looking on.",
    { "This run", ".mplus info", "The run you are in" },
    { "Season", ".mplus season", "The number of the season" },
    { "Scaling", ".mplus scaling {key level}", "Health and damage at this level" },
    { "Affix", ".mplus affix {number}", "Switch an affix on in your dungeon" },
    { "Give me a key", ".mplus give {key level}", "A keystone of this level for you" },
    { "Set my key", ".mplus keystone {key level}", "Your keystone gets this level" },
    { "Keystone seller", ".mplus ks spawn {key level}", "A keystone creature beside you" },
    { "Vault: fill", ".mplus vault generate", "The choices of your vault for this week" },
    { "Vault: add a run", ".mplus vault addrun {key level}", "Counts as a run of this level for you" },
    { "Vault: empty", ".mplus vault reset", "Your vault of this week", ask = true },
    { "Cancel the run", ".mplus cancel", "Vote to end your run", ask = true },
    { "Runs to watch", ".spectate list", "The runs that can be watched" },
    { "Watch", ".spectate join {number}", "Look on in this run" },
    { "Stop watching", ".spectate leave", "Back to where you were" },
    { "Replays", ".spectate replays", "The recorded runs" },
  },
  {
    name = "World", help = "Hotspots, world bosses, news and chat.",
    { "Hotspots", ".hotspot list", "All that are open" },
    { "Hotspot here?", ".hotspot status", "Whether you stand in one" },
    { "Go to a hotspot", ".hotspot tp {id?}", "The first one of the list, or the one with this number" },
    { "New hotspot", ".hotspot spawn", "Somewhere", ask = true, admin = true },
    { "New hotspot here", ".hotspot spawnhere", "Where you stand", ask = true, admin = true },
    { "Remove hotspots", ".hotspot clear", "All of them", ask = true, admin = true },
    { "Reload hotspots", ".hotspot reload", "Settings and places", ask = true, admin = true },
    { "World boss locks", ".worldboss locks", "Which bosses gave you their loot this week" },
    { "Clear boss locks", ".worldboss clearlock {boss entry?}", "Your target (or you) gets loot again", ask = true },
    { "News: sent to you", ".dcnews status", "How your client got the news of the login screen" },
    { "Reload: news", ".dcnews reload", "The text of the news", ask = true },
    { "Chat: Horde", ".chath {text}", "World chat of the Horde" },
    { "Chat: Alliance", ".chata {text}", "World chat of the Alliance" },
  },
  {
    name = "Progress", help = "Seasons, tokens, prestige and duels.",
    { "Season", ".season info", "The season that runs" },
    { "Season numbers", ".season stats", "Of your target, or yours" },
    { "Season reward", ".season award {@target} {tokens essence}", "Tokens and essence for your target", ask = true,
      admin = true },
    { "Item upgrade", ".upgrade status", "Your tokens and upgrades" },
    { "Tokens of target", ".upgrade token info {@target}", "Its upgrade tokens and essence" },
    { "Give tokens", ".upgrade token add {@target} {number} upgrade_token", "Upgrade tokens for your target", ask = true },
    { "Give essence", ".upgrade token add {@target} {number} artifact_essence", "Artifact essence for your target",
      ask = true },
    { "Path of Chaos", ".path status", "Tasks and shop points of your target, or yours" },
    { "Shop points", ".path points {number}", "For your target, or you", ask = true, admin = true },
    { "Complete a task", ".path complete {task id}", "For your target, or you", ask = true, admin = true },
    { "Account-wide", ".accountwide status", "Mounts, pets, titles and more of the account of your target" },
    { "Prestige", ".prestige info", "Your prestige" },
    { "Duels", ".duel stats", "Yours" },
    { "Best duellists", ".duel top", "The list" },
    { "Experience", ".dca info {player or self}", "Level and experience, and whether the gain is blocked" },
    { "Experience rate", ".dc xp {rate?}", "Yours: 0.5 for half, reset for the rate of the realm" },
    { "Difficulty", ".dc difficulty {normal, heroic, mythic or info}", "Of your group, or yours" },
  },
  {
    name = "Pets", help = "The permanent pet of your target, or yours.",
    { "Pets", ".dcpet info", "All pets with their traits, and what was lost" },
    { "Bring back", ".dcpet restore {number in the log}", "A pet that was dismissed or lost", ask = true },
    { "Nature", ".dcpet set nature {number}", "", ask = true },
    { "First quirk", ".dcpet set quirk1 {number}", "", ask = true },
    { "Second quirk", ".dcpet set quirk2 {number}", "", ask = true },
    { "Size", ".dcpet set size {percent}", "", ask = true },
    { "Bond", ".dcpet set bond {number}", "", ask = true },
    { "Favourite food", ".dcpet set food {number}", "", ask = true },
    { "Look", ".dcpet set variant {number}", "", ask = true },
    { "Looter pet", ".looterpet status", "Settings of your looting pet" },
    { "Area loot", ".aoeloot stats", "What the area loot did for you" },
  },
  {
    name = "Hinterland BG", help = "The open battle in the Hinterlands.",
    { "Status", ".hlbg status", "The match that runs" },
    { "Queue", ".hlbg queue list", "Who waits" },
    { "Bots", ".playerbots hlbg", "What the bots do there" },
    { "Affixes", ".hlbg affix", "Of this match" },
    { "Last matches", ".hlbg history {number?}", "The results" },
    { "Last result", ".hlbg results", "The result window of the last match, for you" },
    { "Watch", ".hlbg spectate", "Look on" },
    { "Points: Alliance", ".hlbg set alliance {points}", "What the Alliance has left", ask = true },
    { "Points: Horde", ".hlbg set horde {points}", "What the Horde has left", ask = true },
    { "Alliance wins", ".hlbg finish alliance", "Ends the match", ask = true },
    { "Horde wins", ".hlbg finish horde", "Ends the match", ask = true },
    { "Draw", ".hlbg finish draw", "Ends the match", ask = true },
    { "Start again", ".hlbg reset", "The match begins from the start", ask = true },
  },
  {
    name = "Tests, reloads", help = "Tools for testing, and tables that can be read again.",
    { "Test: list", ".dca test list", "The game tests", admin = true },
    { "Test: run", ".dca test run {file}", "The test characters play it", ask = true, admin = true },
    { "Test: status", ".dca test status", "The test that runs", admin = true },
    { "Test: stop", ".dca test abort", "Ends the test that runs", ask = true, admin = true },
    { "Map test on", ".dca maptest on {map id}", "Loads the whole map, to find what is broken in it", ask = true,
      admin = true },
    { "Map test off", ".dca maptest off {map id}", "Lets it rest again", admin = true },
    { "Probes", ".dca probe list", "The probes of the lab", admin = true },
    { "Client features", ".dccaps", "What your client told the server it can do" },
    { "Addon errors", ".dccaps errors", "Messages of your addons that the server refused" },
    { "Reload: bosses", ".dca bosskit reload", "The boss fights built from tables", ask = true, admin = true },
    { "Reload: Mythic+", ".dca reload mythic", "The dungeons of Mythic+", ask = true, admin = true },
    { "Reload: teleports", ".dc teleporter reload", "The list of the teleporter", ask = true },
    { "Reload: quests", ".reload dc_dungeon_quests", "The dungeon quests", ask = true },
  },
}

-- The command as it is shown: {map id?} -> <map id>
function DCTools:GetShownCommand(entry)
  return (entry[2]:gsub("{@target}", "<target>"):gsub("{([^}]-)%??}", "<%1>"))
end

function DCTools:GetTooltip(entry)
  local lines = {}
  if entry[3] ~= "" then
    table.insert(lines, entry[3])
  end
  table.insert(lines, "|cffffffff" .. self:GetShownCommand(entry) .. "|r")

  local value, isOptional = entry[2]:match("{([^@}?]+)(%??)}")
  if value then
    table.insert(lines, "|cff80c0ffValue field: " .. value .. (isOptional ~= "" and " (may be empty)" or "") .. "|r")
  end
  if entry[2]:find("{@target}", 1, true) then
    table.insert(lines, "|cff80c0ffNeeds a targeted player or bot|r")
  end
  if entry.admin then
    table.insert(lines, "|cffff8080For administrators|r")
  end
  return table.concat(lines, "\n")
end

-- The command to send, or nil and what is missing. target: the name of the targeted player or nil
function DCTools:BuildCommand(entry, value, target)
  local missing
  local command = entry[2]:gsub("{([^}]-)(%??)}", function(name, isOptional)
    if name == "@target" then
      missing = missing or not target and "Target a player or bot first."
      return target or ""
    end
    if value == "" and isOptional == "" then
      missing = missing or "Write into the value field first: " .. name .. "."
    end
    return value
  end)
  if missing then
    return nil, missing
  end
  return (strtrim(command))
end

function DCTools:Run(entry, value, target)
  local command, missing = self:BuildCommand(entry, strtrim(value or ""), target)
  if not command then
    AzerothAdmin:Print(missing)
  elseif entry.ask then
    -- The dialog reads its text as a format.
    AzerothAdmin:ShowConfirmDialog("Send this command?\n\n" .. command:gsub("%%", "%%%%"), function()
      AzerothAdmin:ChatMsg(command)
    end)
  else
    AzerothAdmin:ChatMsg(command)
  end
end
