--[[
    DC-Collection UI/Wardrobe/WardrobeSets.lua
    =========================================

    Sets tab: set list rendering using the shared grid.
]]

local DC = DCCollection
if not DC then return end

DC.Wardrobe = DC.Wardrobe or {}
local Wardrobe = DC.Wardrobe

function Wardrobe:PreviewSet(set)
    if not set or not self.frame or not self.frame.model then
        return
    end

    local model = self.frame.model
    if model.SetUnit then
        model:SetUnit("player")
    end
    if model.Undress then
        model:Undress()
    end

    if not set.items or type(set.items) ~= "table" then
        return
    end

    if model.TryOn then
        for _, itemId in ipairs(set.items) do
            if itemId then
                local link = "item:" .. tostring(itemId) .. ":0:0:0:0:0:0:0"
                model:TryOn(link)
            end
        end
    end
end

function Wardrobe:ShowSetContextMenu(set)
    if not set then
        return
    end

    local menu = {
        { text = set.name or "Set", isTitle = true, notCheckable = true },
        {
            text = "Preview set",
            notCheckable = true,
            func = function() Wardrobe:PreviewSet(set) end,
        },
        { text = (DC.L and DC.L["CANCEL"]) or "Cancel", notCheckable = true },
    }

    local dropdown = DCWardrobeSetContextMenu or
        CreateFrame("Frame", "DCWardrobeSetContextMenu", UIParent, "UIDropDownMenuTemplate")
    EasyMenu(menu, dropdown, "cursor", 0, 0, "MENU")
end

-- The Items and Sets tabs share the filter bar and the grid buttons: redraw the one that is open.
function Wardrobe:RefreshActiveGrid()
    if self.currentTab == "sets" then
        self:RefreshSetsGrid()
    else
        self:RefreshGrid()
    end
end

function Wardrobe:RefreshSetsGrid()
    if not self.frame then return end

    for _, btn in ipairs(self.frame.gridButtons) do
        btn:Hide()
        -- Leftovers of the Items tab on the shared buttons.
        if btn.previewModel then btn.previewModel:Hide() end
        if btn.previewSelect then btn.previewSelect:Hide() end
        if btn.wishOverlay then btn.wishOverlay:Hide() end
        if btn.favoriteMark then btn.favoriteMark:Hide() end
        if btn.selected then btn.selected:Hide() end
        if btn.icon and btn.icon.Show then btn.icon:Show() end
    end

    local search = string.lower(self.searchText or "")

    local sets = DC.definitions and (DC.definitions.itemsets or DC.definitions.itemSets or DC.definitions.sets) or {}
    local list = {}
    for id, set in pairs(sets) do
        if type(set) == "table" then
            set.id = set.id or id
            if search == "" or string.find(string.lower(tostring(set.name or "")), search, 1, true) then
                table.insert(list, set)
            end
        end
    end
    table.sort(list, function(a, b) return (a.name or "") < (b.name or "") end)

    if DC and DC.Debug and self._lastLoggedSetCount ~= #list then
        self._lastLoggedSetCount = #list
        DC:Debug("Found " .. #list .. " sets.")
    end

    local col = (DC.collections and DC.collections.transmog) or {}

    -- Collections are primarily keyed by displayId (itemId keys are legacy);
    -- check both so complete sets actually light up.
    local function IsSetItemCollected(itemId)
        if col[itemId] ~= nil then
            return true
        end
        local displayId = self.GetAppearanceDisplayIdForItemId and
            self:GetAppearanceDisplayIdForItemId(itemId)
        return displayId ~= nil and col[displayId] ~= nil
    end

    -- Compute progress over ALL sets (not just the visible page) so the
    -- "Sets: X / Y" summary doesn't change while paging.
    local collectedSets = 0
    local totalSets = #list
    local progress = {}
    for _, set in ipairs(list) do
        local collectedCount, totalCount = 0, 0
        if set.items then
            totalCount = #set.items
            for _, itemId in ipairs(set.items) do
                if IsSetItemCollected(itemId) then
                    collectedCount = collectedCount + 1
                end
            end
        end
        progress[set] = { collected = collectedCount, total = totalCount }
        if totalCount > 0 and collectedCount == totalCount then
            collectedSets = collectedSets + 1
        end
    end

    self.currentPage = math.min(self.currentPage or 1, math.max(1, math.ceil(#list / self.ITEMS_PER_PAGE)))
    local startIdx = (self.currentPage - 1) * self.ITEMS_PER_PAGE + 1

    for i, btn in ipairs(self.frame.gridButtons) do
        local idx = startIdx + (i - 1)
        local set = list[idx]

        if set then
            btn:Show()
            btn.itemData = set

            local icon = "Interface\\Icons\\INV_Misc_QuestionMark"
            if set.items and set.items[1] then
                local itemId = set.items[1]
                if GetItemIcon then
                    icon = GetItemIcon(itemId) or icon
                elseif GetItemInfo then
                    icon = select(10, GetItemInfo(itemId)) or icon
                end
            elseif set.icon then
                icon = set.icon
            end

            btn.icon:SetTexture(icon)

            local setProgress = progress[set] or { collected = 0, total = 0 }
            local collectedCount = setProgress.collected
            local totalCount = setProgress.total

            local setComplete = totalCount > 0 and collectedCount == totalCount
            if setComplete then
                btn.icon:SetVertexColor(1, 1, 1)
                btn.notCollected:Hide()
            else
                btn.icon:SetVertexColor(0.4, 0.4, 0.4)
                btn.notCollected:Show()
            end

            btn:RegisterForClicks("LeftButtonUp", "RightButtonUp")
            btn:SetScript("OnClick", function(_, which)
                if which == "LeftButton" then
                    Wardrobe:PreviewSet(set)
                else
                    Wardrobe:ShowSetContextMenu(set)
                end
            end)

            btn:SetScript("OnEnter", function()
                if Wardrobe and Wardrobe.ShowFixedItemTooltip then
                    -- Use a fixed tooltip location so the set list doesn't cover the preview.
                    Wardrobe:ShowFixedItemTooltip(btn, (set.items and set.items[1]) or nil, function(tip)
                        tip:ClearLines()
                        tip:SetText(set.name or "Unknown Set")
                        tip:AddLine(string.format("%d / %d pieces", collectedCount, totalCount), 0.6, 0.8, 1)
                        tip:AddLine(" ")
                        if set.items then
                            for _, itemId in ipairs(set.items) do
                                local name = GetItemInfo(itemId)
                                local isCollected = IsSetItemCollected(itemId)
                                if name then
                                    if isCollected then
                                        tip:AddLine(name, 0.1, 1, 0.1)
                                    else
                                        tip:AddLine(name, 0.5, 0.5, 0.5)
                                    end
                                else
                                    tip:AddLine("Item #" .. itemId, 0.5, 0.5, 0.5)
                                end
                            end
                        end
                    end)
                else
                    GameTooltip:SetOwner(btn, "ANCHOR_RIGHT")
                    GameTooltip:SetText(set.name or "Unknown Set")
                    GameTooltip:AddLine(string.format("%d / %d pieces", collectedCount, totalCount), 0.6, 0.8, 1)
                    GameTooltip:AddLine(" ")
                    if set.items then
                        for _, itemId in ipairs(set.items) do
                            local name = GetItemInfo(itemId)
                            local isCollected = IsSetItemCollected(itemId)
                            if name then
                                if isCollected then
                                    GameTooltip:AddLine(name, 0.1, 1, 0.1)
                                else
                                    GameTooltip:AddLine(name, 0.5, 0.5, 0.5)
                                end
                            else
                                GameTooltip:AddLine("Item #" .. itemId, 0.5, 0.5, 0.5)
                            end
                        end
                    end
                    GameTooltip:Show()
                end
            end)
            btn:SetScript("OnLeave", function() GameTooltip:Hide() end)
        else
            btn:Hide()
        end
    end

    if self.frame.collectedFrame then
        self.frame.collectedFrame.text:SetText(string.format("Sets: %d / %d", collectedSets, totalSets))
        local pct = totalSets > 0 and (collectedSets / totalSets) or 0
        self.frame.collectedFrame.bar:SetValue(pct)
    end

    local totalPages = math.max(1, math.ceil(#list / self.ITEMS_PER_PAGE))
    self.totalPages = totalPages
    if self.frame.pageText then
        self.frame.pageText:SetText(string.format("Page %d / %d", self.currentPage, totalPages))
    end

    if self.frame.prevBtn then
        if self.currentPage > 1 then
            self.frame.prevBtn:Enable()
        else
            self.frame.prevBtn:Disable()
        end
    end
    if self.frame.nextBtn then
        if self.currentPage < totalPages then
            self.frame.nextBtn:Enable()
        else
            self.frame.nextBtn:Disable()
        end
    end

    if #list == 0 then
        if not self.frame.noSetsText then
             self.frame.noSetsText = self.frame.gridContainer:CreateFontString(nil, "OVERLAY", "GameFontDisableLarge")
             self.frame.noSetsText:SetPoint("CENTER", 0, 0)
             self.frame.noSetsText:SetText("No item sets found.")
        end
        self.frame.noSetsText:Show()
    else
        if self.frame.noSetsText then
            self.frame.noSetsText:Hide()
        end
    end
end
