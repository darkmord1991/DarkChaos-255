-- HLBG Debug UI checker
local HLBG = _G.HLBG or {}; _G.HLBG = HLBG
-- Add a debug command to check UI state
SLASH_HLBGUI1 = '/hlbgui'
function SlashCmdList.HLBGUI(msg)
    DEFAULT_CHAT_FRAME:AddMessage('|cFF00FF00=== HLBG UI Debug ===|r')
    DEFAULT_CHAT_FRAME:AddMessage('HLBG exists: ' .. (HLBG and 'YES' or 'NO'))
    DEFAULT_CHAT_FRAME:AddMessage('HLBG.UI exists: ' .. (HLBG.UI and 'YES' or 'NO'))
    if HLBG.UI then
        DEFAULT_CHAT_FRAME:AddMessage('HLBG.UI.Frame exists: ' .. (HLBG.UI.Frame and 'YES' or 'NO'))
        if HLBG.UI.Frame then
            DEFAULT_CHAT_FRAME:AddMessage('Frame shown: ' .. (HLBG.UI.Frame:IsShown() and 'YES' or 'NO'))
        end
    end
    DEFAULT_CHAT_FRAME:AddMessage('======================')
end
-- Add a command to force show UI
SLASH_HLBGSHOW1 = '/hlbgshow'
function SlashCmdList.HLBGSHOW(msg)
    if HLBG and HLBG.UI and HLBG.UI.Frame then
        HLBG.UI.Frame:Show()
        HLBG.ShowTab(1)
        DEFAULT_CHAT_FRAME:AddMessage('|cFF00FF00HLBG UI forced to show|r')
    else
        DEFAULT_CHAT_FRAME:AddMessage('|cFFFF0000HLBG UI not available|r')
    end
end
