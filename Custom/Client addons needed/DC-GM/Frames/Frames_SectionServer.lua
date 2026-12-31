-------------------------------------------------------------------------------------------------------------
--
-- AzerothAdmin Version 3.x
-- AzerothAdmin is a derivative of TrinityAdmin/MangAdmin.
--
-- Copyright (C) 2007 Free Software Foundation, Inc.
-- License GPLv3+: GNU GPL version 3 or later <https://www.gnu.org/licenses/gpl-3.0.en.html>
-- This is free software: you are free to change and redistribute it.
-- There is NO WARRANTY, to the extent permitted by law.
--
-- You should have received a copy of the GNU General Public License
-- along with this program; if not, write to the Free Software
-- Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA
--
-- Repository: https://github.com/superstyro/AzerothAdmin
--
-------------------------------------------------------------------------------------------------------------

-- Initializing dynamic frames with LUA and FrameLib
-- This script must be listed in the .toc after "Frames_SectionMisc.lua"
-- Also some variables are globally taken from AzerothAdmin.lua

function AzerothAdmin:CreateServerSection()
  local transparency = {
    bg = AzerothAdmin.db.profile.style.transparency.backgrounds,
    btn = AzerothAdmin.db.profile.style.transparency.buttons,
    frm = AzerothAdmin.db.profile.style.transparency.frames
  }
  local color = {
    bg = AzerothAdmin.db.profile.style.color.backgrounds,
    btn = AzerothAdmin.db.profile.style.color.buttons,
    frm = AzerothAdmin.db.profile.style.color.frames
  }

  do
    local eb = CreateFrame("EditBox", "ma_announceeditbox", ma_midframe)
    FrameLib:AddGroupFrame("server", eb)
    eb:SetSize(460, 20)
    eb:SetPoint("TOPLEFT", ma_midframe, "TOPLEFT", 15, -226)
    eb:SetAutoFocus(false)
    eb:SetScript("OnEscapePressed", function(self) self:ClearFocus() end)
    eb:SetFontObject("ChatFontNormal")
    eb:SetTextInsets(4, 4, 2, 2)
    eb:SetBackdrop({
      bgFile   = "Interface\\ChatFrame\\ChatFrameBackground",
      edgeFile = "Interface\\Buttons\\WHITE8X8",
      edgeSize = 2,
      insets   = { left = 2, right = 2, top = 2, bottom = 2 }
    })
    eb:SetBackdropColor(0, 0, 0, 0.6)
    eb:SetBackdropBorderColor(0.35, 0.35, 0.35, 1)
  end

  FrameLib:BuildButton({
    name = "ma_announcebutton",
    group = "server",
    parent = ma_midframe,
    texture = {
      name = "ma_announcebutton_texture",
      color = {color.btn.r, color.btn.g, color.btn.b, transparency.btn}
    },
    size = {
      width = 100,
      height = 20
    },
    setpoint = {
      pos = "TOPLEFT",
      offX = 480,
      offY = -226
    },
    text = Locale["ma_AnnounceButton"]
  })

  FrameLib:BuildButton({
    name = "ma_resetannouncebutton",
    group = "server",
    parent = ma_midframe,
    texture = {
      name = "ma_resetannouncebutton_texture",
      color = {color.btn.r, color.btn.g, color.btn.b, transparency.btn}
    },
    size = {
      width = 80,
      height = 20
    },
    setpoint = {
      pos = "TOPLEFT",
      offX = 585,
      offY = -226
    },
    text = Locale["ma_ResetButton"]
  })

  FrameLib:BuildFrame({
    name = "ma_reloadtabledropdown",
    group = "server",
    parent = ma_midframe,
    size = {
      width = 80,
      height = 20
    },
    setpoint = {
      pos = "TOPRIGHT",
      offX = -135,
      offY = -7
    },
    inherits = "UIDropDownMenuTemplate"
  })

  FrameLib:BuildButton({
    name = "ma_loadtablebutton",
    group = "server",
    parent = ma_midframe,
    texture = {
      name = "ma_loadtablebutton_texture",
      color = {color.btn.r, color.btn.g, color.btn.b, transparency.btn}
    },
    size = {
      width = 100,
      height = 20
    },
    setpoint = {
      pos = "TOPRIGHT",
      offX = -10,
      offY = -10
    },
    text = Locale["ma_ReloadTableButton"]
  })

  FrameLib:BuildButton({
    name = "ma_loadscriptsbutton",
    group = "server",
    parent = ma_midframe,
    texture = {
      name = "ma_loadscriptsbutton_texture",
      color = {color.btn.r, color.btn.g, color.btn.b, transparency.btn}
    },
    size = {
      width = 100,
      height = 20
    },
    setpoint = {
      pos = "TOPRIGHT",
      offX = -10,
      offY = -35
    },
    text = Locale["ma_ReloadScriptsButton"]
  })

  do
    local eb = CreateFrame("EditBox", "ma_shutdowneditbox", ma_midframe)
    FrameLib:AddGroupFrame("server", eb)
    eb:SetSize(45, 20)
    eb:SetPoint("TOPRIGHT", ma_midframe, "TOPRIGHT", -115, -153)
    eb:SetAutoFocus(false)
    eb:SetScript("OnEscapePressed", function(self) self:ClearFocus() end)
    eb:SetFontObject("ChatFontNormal")
    eb:SetTextInsets(4, 4, 2, 2)
    eb:SetMaxLetters(4)
    eb:SetBackdrop({
      bgFile   = "Interface\\ChatFrame\\ChatFrameBackground",
      edgeFile = "Interface\\Buttons\\WHITE8X8",
      edgeSize = 2,
      insets   = { left = 2, right = 2, top = 2, bottom = 2 }
    })
    eb:SetBackdropColor(0, 0, 0, 0.6)
    eb:SetBackdropBorderColor(0.35, 0.35, 0.35, 1)
  end

  FrameLib:BuildButton({
    name = "ma_restartbutton",
    group = "server",
    parent = ma_midframe,
    texture = {
      name = "ma_restartbutton_texture",
      color = {color.btn.r, color.btn.g, color.btn.b, transparency.btn}
    },
    size = {
      width = 100,
      height = 20
    },
    setpoint = {
      pos = "TOPRIGHT",
      offX = -10,
      offY = -140
    },
    text = Locale["ma_RestartButton"]
  })

  FrameLib:BuildButton({
    name = "ma_shutdownbutton",
    group = "server",
    parent = ma_midframe,
    texture = {
      name = "ma_shutdownbutton_texture",
      color = {color.btn.r, color.btn.g, color.btn.b, transparency.btn}
    },
    size = {
      width = 100,
      height = 20
    },
    setpoint = {
      pos = "TOPRIGHT",
      offX = -10,
      offY = -165
    },
    text = Locale["ma_ShutdownButton"]
  })

  FrameLib:BuildButton({
    name = "ma_cancelshutdownbutton",
    group = "server_special",
    parent = ma_midframe,
    texture = {
      name = "ma_cancelshutdownbutton_texture",
      color = {color.btn.r, color.btn.g, color.btn.b, transparency.btn}
    },
    size = {
      width = 100,
      height = 20
    },
    setpoint = {
      pos = "TOPRIGHT",
      offX = -10,
      offY = -190
    },
    text = Locale["ma_CancelShutdownButton"]
  })
  ma_cancelshutdownbutton:Hide()

  -- DarkChaos: the two bar graphs (latency, update diff) are now the charts of Frames_ServerCharts.lua. The answer of
  -- ".server info" is one line under them.
  local function BuildInfoText(name, text, relTo, offX)
    FrameLib:BuildFontString({
      name = name,
      group = "server",
      parent = ma_midframe,
      object = "GameFontNormalSmall",
      text = text,
      setpoint = {
        pos = relTo and "LEFT" or "TOPLEFT",
        relTo = relTo,
        relPos = relTo and "RIGHT",
        offX = offX,
        offY = relTo and 0 or -207
      }
    })
  end

  BuildInfoText("ma_updatedifflabel", Locale["ma_UpdateDiffLabel"], nil, 12)
  BuildInfoText("ma_difftext", "-", ma_updatedifflabel, 4)
  BuildInfoText("ma_meantext", Locale["ma_MeanLabel"], ma_difftext, 12)
  BuildInfoText("ma_meantextoutput", "-", ma_meantext, 4)
  BuildInfoText("ma_mediantext", Locale["ma_MedianLabel"], ma_meantextoutput, 12)
  BuildInfoText("ma_mediantextoutput", "-", ma_mediantext, 4)
  BuildInfoText("ma_percentilestext", Locale["ma_PercentilesLabel"], ma_mediantextoutput, 12)
  BuildInfoText("ma_percentilestextoutput", "-", ma_percentilestext, 4)

  FrameLib:BuildButton({
    name = "ma_serverloadbutton",
    group = "server",
    parent = ma_midframe,
    texture = {
      name = "ma_serverloadbutton_texture",
      color = {color.btn.r, color.btn.g, color.btn.b, transparency.btn}
    },
    size = {
      width = 205,
      height = 20
    },
    setpoint = {
      pos = "TOPRIGHT",
      offX = -10,
      offY = -60
    },
    text = "Server load window"
  })
  AzerothAdmin:PrepareScript(ma_serverloadbutton, "All maps and layers with their charts, warnings and buttons",
    function() AzerothAdmin:OpenServerLoad() end)

  FrameLib:BuildFontString({
    name = "ma_delayparamlabel2",
    group = "server",
    parent = ma_midframe,
    object = "GameFontNormalSmall",
    text = Locale["ma_UpdateFrequencyLabel"],
    setpoint = {
      pos = "TOPLEFT",
      offX = 536,
      offY = -90
    }
  })

  do
    local eb = CreateFrame("EditBox", "ma_delayparam", ma_midframe)
    FrameLib:AddGroupFrame("server", eb)
    eb:SetSize(60, 20)
    eb:SetPoint("TOPLEFT", ma_midframe, "TOPLEFT", 536, -106)
    eb:SetAutoFocus(false)
    eb:SetScript("OnEscapePressed", function(self) self:ClearFocus() end)
    eb:SetFontObject("ChatFontNormal")
    eb:SetTextInsets(4, 4, 2, 2)
    eb:SetBackdrop({
      bgFile   = "Interface\\ChatFrame\\ChatFrameBackground",
      edgeFile = "Interface\\Buttons\\WHITE8X8",
      edgeSize = 2,
      insets   = { left = 2, right = 2, top = 2, bottom = 2 }
    })
    eb:SetBackdropColor(0, 0, 0, 0.6)
    eb:SetBackdropBorderColor(0.35, 0.35, 0.35, 1)
    eb:SetScript("OnEnter", function(self) GameTooltip:SetOwner(self, "ANCHOR_RIGHT"); GameTooltip:SetText(Locale["tt_UpdateFrequency"]); GameTooltip:Show() end)
    eb:SetScript("OnLeave", function(self) GameTooltip:Hide() end)
  end

  FrameLib:BuildButton({
    name = "ma_updatedelaybutton",
    group = "server",
    parent = ma_midframe,
    texture = {
      name = "ma_updatedelaybutton_texture",
      color = {color.btn.r, color.btn.g, color.btn.b, transparency.btn}
    },
    size = {
      width = 60,
      height = 20
    },
    setpoint = {
      pos = "TOPLEFT",
      offX = 601,
      offY = -106
    },
    text = Locale["ma_UpdateButton"]
  })
end
