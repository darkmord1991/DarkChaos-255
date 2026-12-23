--[[
    DC-Collection UI/Wardrobe/WardrobeCommunity.lua
    ================================================

    Community Outfits tab: Browse shared outfits and add to personal collection.
]]

local DC = DCCollection
if not DC then return end

DC.Wardrobe = DC.Wardrobe or {}
local Wardrobe = DC.Wardrobe

-- One-time confirmation dialog definition.
-- We stash the selected outfit ID/name on Wardrobe before showing the dialog.
if StaticPopupDialogs and not StaticPopupDialogs["DC_COMMUNITY_DELETE_OUTFIT"] then
    StaticPopupDialogs["DC_COMMUNITY_DELETE_OUTFIT"] = {
        text = "Delete your community outfit \"%s\"?\n\nThis cannot be undone.",
        button1 = "Delete",
        button2 = "Cancel",
        OnAccept = function()
            local outfitId = Wardrobe and Wardrobe._communityDeleteOutfitId
            if outfitId and DC and type(DC.RequestCommunityDelete) == "function" then
                DC:RequestCommunityDelete(outfitId)
            end
        end,
        timeout = 0,
        whileDead = true,
        hideOnEscape = true,
        preferredIndex = 3,
    }
end

-- ============================================================================
-- COMMUNITY OUTFITS SYSTEM
-- ============================================================================

-- Outfit slot values are displayIds (see WardrobeOutfits.ResolvePreviewItemId);
-- DressUpModel:TryOn needs a real item entry. Map through the representative-
-- item index first — a displayId frequently collides with an unrelated itemId,
-- so trying the raw value first renders wrong/invisible pieces.
local function ResolveCommunityPreviewItemId(rawId)
    local n = tonumber(rawId)
    if not n or n <= 0 then
        return nil
    end

    local wardrobe = DC.Wardrobe
    if wardrobe and type(wardrobe.GetRepresentativeItemIdForDisplayId) == "function" then
        local mapped = wardrobe:GetRepresentativeItemIdForDisplayId(n)
        if mapped and mapped > 0 then
            return mapped
        end
    end

    return n
end

-- Try on every slot value from a community outfit payload (JSON-ish string or
-- table), resolving displayIds to item ids. Shared by the card grid and the
-- click-to-preview handler.
local function TryOnOutfitItems(model, items)
    if not model or not items then
        return
    end

    if type(items) == "string" then
        for rawId in items:gmatch(':%s*(%d+)') do
            local numId = ResolveCommunityPreviewItemId(rawId)
            if numId then
                pcall(model.TryOn, model, numId)
            end
        end
    elseif type(items) == "table" then
        for _, rawId in pairs(items) do
            local numId = ResolveCommunityPreviewItemId(rawId)
            if numId then
                pcall(model.TryOn, model, numId)
            end
        end
    end
end

local function NormalizeCommunityOwnerFlag(value)
    if value == nil then
        return nil
    end

    if value == true or value == 1 or value == "1" then
        return true
    end

    if value == false or value == 0 or value == "0" then
        return false
    end

    if type(value) == "string" then
        local lowered = string.lower(value)
        if lowered == "true" then
            return true
        end
        if lowered == "false" then
            return false
        end
    end

    return nil
end

local function GetComparableCommunityAuthorName(name)
    if type(name) ~= "string" or name == "" then
        return nil
    end

    local comparable = string.match(name, "^[^-]+") or name
    comparable = string.lower(comparable)
    if comparable == "" then
        return nil
    end

    return comparable
end

local function IsCommunityOutfitOwnedByPlayer(outfit)
    if type(outfit) ~= "table" then
        return false
    end

    local normalizedFlag = NormalizeCommunityOwnerFlag(outfit.is_owner)
    if normalizedFlag ~= nil then
        return normalizedFlag
    end

    local playerGuid = UnitGUID("player")
    local authorGuid = tonumber(outfit.author_guid)
    if playerGuid and authorGuid then
        local playerGuidCounter = tonumber(string.sub(playerGuid, -8), 16)
        if playerGuidCounter and playerGuidCounter == authorGuid then
            return true
        end
    end

    local playerName = GetComparableCommunityAuthorName(UnitName("player"))
    local authorName = GetComparableCommunityAuthorName(outfit.author or outfit.author_name)
    if playerName and authorName then
        return playerName == authorName
    end

    return false
end

function Wardrobe:ShowCommunityContent()
    if self.frame then
        if self.frame.modelTitle then self.frame.modelTitle:SetText("Community Outfits") end
        
        -- Hide items/sets specific controls
        if self.frame.orderBtn then self.frame.orderBtn:Hide() end
        if self.frame.filterBtn then self.frame.filterBtn:Hide() end
        if self.frame.qualityDropdown then self.frame.qualityDropdown:Hide() end
        if self.frame.expansionDropdown then self.frame.expansionDropdown:Hide() end
        if self.frame.searchBox then self.frame.searchBox:Hide() end
        
        -- Hide slot filters
        for _, btn in ipairs(self.frame.slotFilterButtons or {}) do
            btn:Hide()
        end
        
        -- Hide standard grid container
        if self.frame.gridContainer then self.frame.gridContainer:Hide() end
        if self.frame.gridFrame then self.frame.gridFrame:Hide() end
        
        -- Hide outfit grid
        if self.frame.outfitGridContainer then self.frame.outfitGridContainer:Hide() end

        -- Hide outfits-only pager (Outfits tab)
        if self.frame.outfitsPageFrame then self.frame.outfitsPageFrame:Hide() end

        -- Ensure shared pager (used by Sets) is visible
        if self.frame.pageFrame then self.frame.pageFrame:Show() end

        -- Show community grid container (create if needed)
        if not self.frame.communityGridContainer then
            self:CreateCommunityGrid()
        end
        if self.frame.communityGridContainer then 
            self.frame.communityGridContainer:Show() 
        end
        
        -- Show community filter checkbox
        if self.frame.communityMineCheck then
            self.frame.communityMineCheck:Show()
        end

        -- Hide collected bar
        if self.frame.collectedFrame then self.frame.collectedFrame:Hide() end
        if self.frame.showUncollectedCheck then self.frame.showUncollectedCheck:Hide() end
        
        if self.frame.modelPanel then self.frame.modelPanel:Show() end
        if self.frame.previewModeFrame then self.frame.previewModeFrame:Show() end

        -- Hide Outfit Controls (for personal outfits tab)
        if self.frame.newOutfitBtn then self.frame.newOutfitBtn:Hide() end
        if self.frame.randomOutfitBtn then self.frame.randomOutfitBtn:Hide() end

        -- Request community list from server
        if DC.RequestCommunityList then
            -- Use newest so freshly published outfits show up immediately.
            DC:RequestCommunityList(0, 50, "all", "newest")
        end
    end
    
    -- Reset pagination (shared pager)
    self.currentPage = 1
    self.totalPages = 1
    
    self:RefreshCommunityGrid()
end

-- Called by Protocol.lua after SMSG_COMMUNITY_PUBLISH_RESULT
function Wardrobe:OnPublishResult(success)
    if not success then
        return
    end

    -- If the user is on (or later opens) the community tab, ensure we pull the newest list.
    if DC and DC.RequestCommunityList then
        DC:RequestCommunityList(0, 50, "all", "newest")
    end
end

function Wardrobe:CreateCommunityGrid()
    if not self.frame or not self.frame.rightPanel then return end
    
    -- Leave room above the grid for the tab row (0..-25) and the
    -- "show only mine" checkbox row (-30..-54).
    local container = CreateFrame("Frame", nil, self.frame.rightPanel)
    container:SetPoint("TOPLEFT", self.frame.rightPanel, "TOPLEFT", 10, -58)
    container:SetPoint("BOTTOMRIGHT", self.frame.rightPanel, "BOTTOMRIGHT", -10, 50)
    container:Hide()

    self.frame.communityGridContainer = container

    -- "Show only my published" checkbox: sits in the (empty on this tab)
    -- filter-controls row, below the Items/Sets/Outfits/Community tab row so
    -- it no longer overlaps the tab buttons.
    local mineCheck = CreateFrame("CheckButton", nil, self.frame.rightPanel, "UICheckButtonTemplate")
    mineCheck:SetSize(24, 24)
    mineCheck:SetPoint("TOPLEFT", self.frame.rightPanel, "TOPLEFT", 10, -30)
    mineCheck:SetChecked(false)
    mineCheck.text = mineCheck:CreateFontString(nil, "OVERLAY", "GameFontNormalSmall")
    mineCheck.text:SetPoint("LEFT", mineCheck, "RIGHT", 2, 0)
    mineCheck.text:SetText("Show only my published outfits")
    mineCheck:SetScript("OnClick", function(self)
        Wardrobe.showOnlyMyCommunityOutfits = self:GetChecked()
        Wardrobe.currentPage = 1
        Wardrobe:RefreshCommunityGrid()
    end)
    mineCheck:Hide() -- Hidden by default, shown when community tab is active
    self.frame.communityMineCheck = mineCheck
    
    -- Create grid of 6 outfit cards (3x2)
    local buttons = {}
    local CARD_WIDTH = 140
    local CARD_HEIGHT = 180
    local GAP_X = 10
    local GAP_Y = 10
    local COLS = 3
    
    for i = 1, 6 do
        local row = math.floor((i - 1) / COLS)
        local col = (i - 1) % COLS
        
        local btn = CreateFrame("Button", nil, container)
        btn:SetSize(CARD_WIDTH, CARD_HEIGHT)
        btn:SetPoint("TOPLEFT", col * (CARD_WIDTH + GAP_X), -row * (CARD_HEIGHT + GAP_Y))
        
        -- Background
        btn.bg = btn:CreateTexture(nil, "BACKGROUND")
        btn.bg:SetAllPoints()
        btn.bg:SetTexture(0.1, 0.1, 0.1, 0.8)
        
        -- Border
        btn:SetBackdrop({
            edgeFile = "Interface\\Tooltips\\UI-Tooltip-Border",
            edgeSize = 12,
        })
        btn:SetBackdropBorderColor(0.6, 0.6, 0.6, 1)
        
        -- Model preview
        btn.model = CreateFrame("DressUpModel", nil, btn)
        btn.model:SetSize(120, 100)
        btn.model:SetPoint("TOP", 0, -10)
        btn.model:SetFacing(0)
        btn.model:SetLight(1, 0, 0, 0, -1, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0)

        -- Outfit name
        btn.name = btn:CreateFontString(nil, "OVERLAY", "GameFontNormalSmall")
        btn.name:SetPoint("BOTTOM", btn, "BOTTOM", 0, 45)
        btn.name:SetWidth(CARD_WIDTH - 10)
        btn.name:SetJustifyH("CENTER")
        btn.name:SetWordWrap(false)
        btn.name:SetText("")
        
        -- Author name
        btn.author = btn:CreateFontString(nil, "OVERLAY", "GameFontDisableSmall")
        btn.author:SetPoint("TOP", btn.name, "BOTTOM", 0, -2)
        btn.author:SetWidth(CARD_WIDTH - 10)
        btn.author:SetJustifyH("CENTER")
        btn.author:SetText("")
        
        -- Add to My Outfits button
        btn.addBtn = CreateFrame("Button", nil, btn, "UIPanelButtonTemplate")
        btn.addBtn:SetSize(100, 20)
        btn.addBtn:SetPoint("BOTTOM", 0, 8)
        btn.addBtn:SetText("+ Add to Mine")
        btn.addBtn:SetScript("OnClick", function()
            if btn.outfit and btn.outfit.id then
                if DC.Protocol and DC.Protocol.CopyCommunityOutfitToAccount then
                    DC.Protocol:CopyCommunityOutfitToAccount(btn.outfit.id)
                    DC:Print("Adding outfit '" .. (btn.outfit.name or "Unknown") .. "' to your collection...")
                end
            end
        end)
        
        -- Delete button (only shown for user's own outfits)
        btn.deleteBtn = CreateFrame("Button", nil, btn, "UIPanelButtonTemplate")
        btn.deleteBtn:SetSize(60, 18)
        btn.deleteBtn:SetPoint("TOPRIGHT", btn, "TOPRIGHT", -5, -5)
        btn.deleteBtn:SetText("Delete")
        btn.deleteBtn:GetFontString():SetFont("Fonts\\FRIZQT__.TTF", 9)
        btn.deleteBtn:SetScript("OnClick", function()
            if btn.outfit and btn.outfit.id then
                Wardrobe._communityDeleteOutfitId = btn.outfit.id
                Wardrobe._communityDeleteOutfitName = btn.outfit.name or "Unknown"
                StaticPopup_Show("DC_COMMUNITY_DELETE_OUTFIT", Wardrobe._communityDeleteOutfitName)
            end
        end)
        btn.deleteBtn:Hide() -- Hidden by default, shown only for user's outfits
        
        -- Stats (upvotes/downvotes) with icons
        btn.upIcon = btn:CreateTexture(nil, "OVERLAY")
        btn.upIcon:SetSize(12, 12)
        btn.upIcon:SetPoint("TOPLEFT", btn, "TOPLEFT", 5, -5)
        btn.upIcon:SetTexture("Interface\\Buttons\\UI-PlusButton-Up")
        btn.upIcon:SetVertexColor(0.2, 1.0, 0.2)

        btn.upText = btn:CreateFontString(nil, "OVERLAY", "GameFontDisableSmall")
        btn.upText:SetPoint("LEFT", btn.upIcon, "RIGHT", 2, 0)
        btn.upText:SetText("0")

        btn.downIcon = btn:CreateTexture(nil, "OVERLAY")
        btn.downIcon:SetSize(12, 12)
        btn.downIcon:SetPoint("LEFT", btn.upText, "RIGHT", 8, 0)
        btn.downIcon:SetTexture("Interface\\Buttons\\UI-MinusButton-Up")
        btn.downIcon:SetVertexColor(1.0, 0.2, 0.2)

        btn.downText = btn:CreateFontString(nil, "OVERLAY", "GameFontDisableSmall")
        btn.downText:SetPoint("LEFT", btn.downIcon, "RIGHT", 2, 0)
        btn.downText:SetText("0")

        -- Click targets for vote controls.
        btn.upVoteBtn = CreateFrame("Button", nil, btn)
        btn.upVoteBtn:SetPoint("TOPLEFT", btn.upIcon, "TOPLEFT", -2, 2)
        btn.upVoteBtn:SetPoint("BOTTOMRIGHT", btn.upText, "BOTTOMRIGHT", 2, -2)
        btn.upVoteBtn:SetScript("OnClick", function()
            if not btn.outfit or not btn.outfit.id then
                return
            end
            if not DC or type(DC.RequestCommunityRate) ~= "function" then
                return
            end
            if tonumber(btn.outfit.my_vote) and tonumber(btn.outfit.my_vote) ~= 0 then
                return
            end

            local ok = DC:RequestCommunityRate(btn.outfit.id, 1)
            if ok ~= false then
                btn.outfit.upvotes = (tonumber(btn.outfit.upvotes) or 0) + 1
                btn.outfit.my_vote = 1
                if btn.upText then
                    btn.upText:SetText(tostring(btn.outfit.upvotes))
                end
                if btn.upVoteBtn and type(btn.upVoteBtn.Disable) == "function" then btn.upVoteBtn:Disable() end
                if btn.downVoteBtn and type(btn.downVoteBtn.Disable) == "function" then btn.downVoteBtn:Disable() end
            end
        end)
        btn.upVoteBtn:SetScript("OnEnter", function()
            GameTooltip:SetOwner(btn.upVoteBtn, "ANCHOR_RIGHT")
            GameTooltip:SetText("Upvote", 1, 1, 1)
            GameTooltip:AddLine("Current: " .. tostring((btn.outfit and btn.outfit.upvotes) or 0), 0.2, 1, 0.2)
            GameTooltip:Show()
        end)
        btn.upVoteBtn:SetScript("OnLeave", function() GameTooltip:Hide() end)

        btn.downVoteBtn = CreateFrame("Button", nil, btn)
        btn.downVoteBtn:SetPoint("TOPLEFT", btn.downIcon, "TOPLEFT", -2, 2)
        btn.downVoteBtn:SetPoint("BOTTOMRIGHT", btn.downText, "BOTTOMRIGHT", 2, -2)
        btn.downVoteBtn:SetScript("OnClick", function()
            if not btn.outfit or not btn.outfit.id then
                return
            end
            if not DC or type(DC.RequestCommunityRate) ~= "function" then
                return
            end
            if tonumber(btn.outfit.my_vote) and tonumber(btn.outfit.my_vote) ~= 0 then
                return
            end

            local ok = DC:RequestCommunityRate(btn.outfit.id, -1)
            if ok ~= false then
                btn.outfit.downvotes = (tonumber(btn.outfit.downvotes) or 0) + 1
                btn.outfit.my_vote = -1
                if btn.downText then
                    btn.downText:SetText(tostring(btn.outfit.downvotes))
                end
                if btn.upVoteBtn and type(btn.upVoteBtn.Disable) == "function" then btn.upVoteBtn:Disable() end
                if btn.downVoteBtn and type(btn.downVoteBtn.Disable) == "function" then btn.downVoteBtn:Disable() end
            end
        end)
        btn.downVoteBtn:SetScript("OnEnter", function()
            GameTooltip:SetOwner(btn.downVoteBtn, "ANCHOR_RIGHT")
            GameTooltip:SetText("Downvote", 1, 1, 1)
            GameTooltip:AddLine("Current: " .. tostring((btn.outfit and btn.outfit.downvotes) or 0), 1, 0.2, 0.2)
            GameTooltip:Show()
        end)
        btn.downVoteBtn:SetScript("OnLeave", function() GameTooltip:Hide() end)
        
        btn:Hide()
        table.insert(buttons, btn)
    end
    
    self.frame.communityButtons = buttons
    
    -- No outfits text
    local noOutfitsText = container:CreateFontString(nil, "OVERLAY", "GameFontDisableLarge")
    noOutfitsText:SetPoint("CENTER", 0, 0)
    noOutfitsText:SetText("No community outfits yet.\nBe the first to share yours!")
    noOutfitsText:Hide()
    self.frame.noCommunityText = noOutfitsText
end

function Wardrobe:RefreshCommunityGrid()
    local buttons = self.frame and self.frame.communityButtons
    if not buttons then
        self._pendingCommunityRefresh = true

        -- Keep and reuse ONE retry frame (frames are never garbage-collected;
        -- dropping the reference just orphans it and the next early refresh
        -- would create another).
        local f = self._communityRefreshRetryFrame
        if not f then
            f = CreateFrame("Frame")
            self._communityRefreshRetryFrame = f
            f:SetScript("OnUpdate", function(this, elapsed)
                this.elapsed = (this.elapsed or 0) + (elapsed or 0)
                if this.elapsed < 0.05 then return end
                this.elapsed = 0
                this.tries = (this.tries or 0) + 1

                if this.tries > 40 then
                    this:Hide()
                    return
                end

                if Wardrobe and Wardrobe._pendingCommunityRefresh and type(Wardrobe.RefreshCommunityGrid) == "function" then
                    Wardrobe:RefreshCommunityGrid()
                end
            end)
        end
        f.elapsed = 0
        f.tries = 0
        f:Show()

        return
    end

    self._pendingCommunityRefresh = nil
    if self._communityRefreshRetryFrame then
        self._communityRefreshRetryFrame:Hide()
    end
    
    -- Get community outfits from DC.db.communityOutfits (populated by OnMsg_CommunityList)
    local allOutfits = DC.db and DC.db.communityOutfits or {}
    local ITEMS_PER_PAGE = 6
    
    -- Filter outfits if "show only mine" is checked
    local outfits = {}

    if self.showOnlyMyCommunityOutfits then
        for _, outfit in ipairs(allOutfits) do
            if IsCommunityOutfitOwnedByPlayer(outfit) then
                table.insert(outfits, outfit)
            end
        end
    else
        outfits = allOutfits
    end
    
    local totalOutfits = #outfits
    self.currentPage = self.currentPage or 1
    self.totalPages = math.max(1, math.ceil(totalOutfits / ITEMS_PER_PAGE))
    
    -- Show/hide no outfits message
    if totalOutfits == 0 then
        if self.frame.noCommunityText then
            if self.showOnlyMyCommunityOutfits then
                self.frame.noCommunityText:SetText("You haven't published any outfits yet.\nShare one from the Outfits tab!")
            else
                self.frame.noCommunityText:SetText("No community outfits yet.\nBe the first to share yours!")
            end
            self.frame.noCommunityText:Show()
        end
    else
        if self.frame.noCommunityText then
            self.frame.noCommunityText:Hide()
        end
    end
    
    -- Update shared pager
    if self.frame and self.frame.pageText then
        self.frame.pageText:SetText(string.format("Page %d / %d", self.currentPage, self.totalPages))
    end
    if self.frame and self.frame.prevBtn then
        if self.currentPage > 1 then
            if type(self.frame.prevBtn.Enable) == "function" then self.frame.prevBtn:Enable() end
        else
            if type(self.frame.prevBtn.Disable) == "function" then self.frame.prevBtn:Disable() end
        end
    end
    if self.frame and self.frame.nextBtn then
        if self.currentPage < self.totalPages then
            if type(self.frame.nextBtn.Enable) == "function" then self.frame.nextBtn:Enable() end
        else
            if type(self.frame.nextBtn.Disable) == "function" then self.frame.nextBtn:Disable() end
        end
    end
    
    if self.currentPage > self.totalPages then self.currentPage = self.totalPages end

    local startIdx = (self.currentPage - 1) * ITEMS_PER_PAGE
    
    for i, btn in ipairs(buttons) do
        local idx = startIdx + i
        local outfit = outfits[idx]
        
        if outfit then
            btn:Show()
            btn.outfit = outfit
            btn.name:SetText(outfit.name or ("Outfit #" .. idx))
            btn.author:SetText("by " .. (outfit.author or outfit.author_name or "Unknown"))
            local isOwner = IsCommunityOutfitOwnedByPlayer(outfit)
            
            -- Show/hide delete button based on ownership
            if btn.deleteBtn then
                if isOwner then
                    btn.deleteBtn:Show()
                else
                    btn.deleteBtn:Hide()
                end
            end
            
            -- Stats
            local upvotes = outfit.upvotes or 0
            local downvotes = outfit.downvotes or 0
            local myVote = tonumber(outfit.my_vote) or 0
            if btn.upText then btn.upText:SetText(tostring(upvotes)) end
            if btn.downText then btn.downText:SetText(tostring(downvotes)) end
            if btn.upVoteBtn and btn.downVoteBtn then
                if myVote ~= 0 then
                    if type(btn.upVoteBtn.Disable) == "function" then btn.upVoteBtn:Disable() end
                    if type(btn.downVoteBtn.Disable) == "function" then btn.downVoteBtn:Disable() end
                else
                    if type(btn.upVoteBtn.Enable) == "function" then btn.upVoteBtn:Enable() end
                    if type(btn.downVoteBtn.Enable) == "function" then btn.downVoteBtn:Enable() end
                end
            end
            
            -- Setup Model Preview. SetUnit resets to the fully-dressed player,
            -- so it must come BEFORE Undress (the old order discarded the undress).
            btn.model:Show()
            btn.model:SetUnit("player")
            btn.model:Undress()
            btn.model:SetFacing(0)

            -- Try on items from the outfit
            TryOnOutfitItems(btn.model, outfit.items or outfit.items_string)
            
            -- Tooltip
            btn:SetScript("OnEnter", function(selfBtn)
                GameTooltip:SetOwner(selfBtn, "ANCHOR_RIGHT")
                GameTooltip:SetText(selfBtn.outfit.name or "Outfit")
                GameTooltip:AddLine("by " .. (selfBtn.outfit.author or selfBtn.outfit.author_name or "Unknown"), 0.7, 0.7, 0.7)
                GameTooltip:AddLine(" ")
                GameTooltip:AddLine("+" .. (selfBtn.outfit.upvotes or 0) .. " upvotes", 0.2, 1, 0.2)
                GameTooltip:AddLine("-" .. (selfBtn.outfit.downvotes or 0) .. " downvotes", 1, 0.2, 0.2)
                if tonumber(selfBtn.outfit.my_vote) and tonumber(selfBtn.outfit.my_vote) ~= 0 then
                    local voteText = tonumber(selfBtn.outfit.my_vote) > 0 and "Your vote: +" or "Your vote: -"
                    GameTooltip:AddLine(voteText, 1, 0.82, 0)
                end
                GameTooltip:AddLine((selfBtn.outfit.downloads or 0) .. " downloads", 0.7, 0.7, 1)
                GameTooltip:AddLine((selfBtn.outfit.views or 0) .. " views", 0.7, 0.7, 0.7)
                if selfBtn.outfit.created_at then
                    GameTooltip:AddLine(" ")
                    GameTooltip:AddLine("Created: " .. selfBtn.outfit.created_at, 0.5, 0.5, 0.5)
                end
                GameTooltip:AddLine(" ")
                GameTooltip:AddLine("Click to preview", 1, 1, 0)
                GameTooltip:AddLine("Click '+ Add to Mine' to copy to your collection", 0, 1, 0)
                GameTooltip:Show()
            end)
            
            btn:SetScript("OnLeave", function() GameTooltip:Hide() end)
            
            -- Preview on main model when clicked
            btn:SetScript("OnClick", function(selfBtn)
                if self.frame and self.frame.model and selfBtn.outfit then
                    self.frame.model:Undress()
                    TryOnOutfitItems(self.frame.model,
                        selfBtn.outfit.items or selfBtn.outfit.items_string)
                end
            end)
        else
            btn:Hide()
        end
    end
end

-- Handle community list response from server
function DC:OnMsg_CommunityList(data)
    if not data or not data.outfits then return end
    
    DC.db = DC.db or {}
    DC.db.communityOutfits = {}
    
    for _, outfit in ipairs(data.outfits) do
        table.insert(DC.db.communityOutfits, outfit)
    end
    
    self:Debug("Received " .. #DC.db.communityOutfits .. " community outfits from server.")

    if DC.Wardrobe then
        DC.Wardrobe._pendingCommunityRefresh = true
        if DC.Wardrobe.RefreshCommunityGrid then
            DC.Wardrobe:RefreshCommunityGrid()
        end
    end
end
