--[[
	DC-ItemUpgrade - Heirloom Module
	Stat package system for Heirloom Adventurer's Shirt (item 300365)
--]]

local DC = DarkChaos_ItemUpgrade;

--[[=====================================================
	STAT PACKAGES DEFINITION
	12 packages covering all secondary stat combinations
=======================================================]]

DC.STAT_PACKAGES = {
	[1] = {
		name = "Fury",
		stats = { "Crit Rating", "Haste Rating" },
		icon = "Interface\\Icons\\Ability_Warrior_InnerRage",
		description = "Critical Strike and Haste for burst damage.",
		color = { r = 1.0, g = 0.4, b = 0.4 },
	},
	[2] = {
		name = "Precision",
		stats = { "Hit Rating", "Expertise Rating" },
		icon = "Interface\\Icons\\Ability_Hunter_SniperShot",
		description = "Hit and Expertise to never miss your target.",
		color = { r = 0.8, g = 0.8, b = 0.3 },
	},
	[3] = {
		name = "Devastation",
		stats = { "Crit Rating", "Armor Penetration Rating" },
		icon = "Interface\\Icons\\Ability_Warrior_Devastate",
		description = "Critical Strike and Armor Penetration for physical DPS.",
		color = { r = 0.9, g = 0.3, b = 0.1 },
	},
	[4] = {
		name = "Swiftblade",
		stats = { "Haste Rating", "Armor Penetration Rating" },
		icon = "Interface\\Icons\\Ability_Rogue_CutToTheChase",
		description = "Haste and Armor Penetration for sustained damage.",
		color = { r = 0.5, g = 0.8, b = 0.5 },
	},
	[5] = {
		-- SpellItemEnchantment 9005xx applies effectArg 32/36/45 = plain Crit
		-- Rating / Haste Rating / Spell Power. It has never granted "spell crit"
		-- or "spell haste" as distinct stats; those labels were invented here.
		name = "Spellfire",
		stats = { "Crit Rating", "Haste Rating", "Spell Power" },
		icon = "Interface\\Icons\\Spell_Fire_Fireball02",
		description = "Crit, Haste and Spell Power for caster DPS.",
		color = { r = 1.0, g = 0.5, b = 0.0 },
	},
	[6] = {
		-- effectArg 31/36/45 = Hit Rating / Haste Rating / Spell Power.
		name = "Arcane",
		stats = { "Hit Rating", "Haste Rating", "Spell Power" },
		icon = "Interface\\Icons\\Spell_Arcane_Blast",
		description = "Hit, Haste and Spell Power for consistent casting.",
		color = { r = 0.5, g = 0.5, b = 1.0 },
	},
	[7] = {
		name = "Bulwark",
		stats = { "Dodge Rating", "Parry Rating", "Block Rating" },
		icon = "Interface\\Icons\\Ability_Warrior_DefensiveStance",
		description = "Avoidance and Block for active mitigation tanks.",
		color = { r = 0.6, g = 0.6, b = 0.6 },
	},
	[8] = {
		name = "Fortress",
		stats = { "Defense Rating", "Block Rating", "Stamina" },
		icon = "Interface\\Icons\\Ability_Warrior_ShieldWall",
		description = "Defense, Block and Stamina for raid tanking.",
		color = { r = 0.3, g = 0.5, b = 0.8 },
	},
	[9] = {
		name = "Survivor",
		stats = { "Dodge Rating", "Stamina" },
		icon = "Interface\\Icons\\Ability_Druid_Cower",
		description = "Dodge and Stamina for evasion tanks.",
		color = { r = 0.4, g = 0.7, b = 0.4 },
	},
	[10] = {
		name = "Gladiator",
		stats = { "Resilience Rating", "Crit Rating" },
		icon = "Interface\\Icons\\Achievement_Arena_2v2_1",
		description = "Resilience and Crit for aggressive PvP.",
		color = { r = 0.8, g = 0.2, b = 0.8 },
	},
	[11] = {
		name = "Warlord",
		stats = { "Resilience Rating", "Stamina" },
		icon = "Interface\\Icons\\Achievement_Arena_5v5_7",
		description = "Resilience and Stamina for survivability in PvP.",
		color = { r = 0.6, g = 0.2, b = 0.2 },
	},
	[12] = {
		name = "Balanced",
		stats = { "Crit Rating", "Hit Rating", "Haste Rating" },
		icon = "Interface\\Icons\\Spell_Nature_EnchantArmor",
		description = "A balanced mix of Crit, Hit and Haste.",
		color = { r = 0.7, g = 0.7, b = 0.7 },
	},
};

--[[=====================================================
	STAT VALUE SCALING BY LEVEL

	PER-STAT values, transcribed from the SpellItemEnchantment.dbc rows the
	server actually applies (900000/920000 + packageId*100 + level). Every stat
	in a package gets the SAME value there, so there is no split to compute.

	This replaced a TOTAL-budget model plus a floor-divide-and-distribute-the-
	remainder step. That model disagreed with the DBC at standard levels 5, 6, 7,
	9 and 13 (totals 43/55/67/95/157 vs the DBC's 44/56/68/96/156) and handed the
	remainder to the first stats, printing e.g. 14/14/15 where the server applies
	14/14/14. Keep these tables in step with the DBC; do not re-derive them.
=======================================================]]

-- Standard heirlooms, enchant range 900xxx, levels 1-15.
DC.STAT_PACKAGE_PER_STAT_VALUES = {
	[2] = { 3, 7, 11, 16, 22, 28, 34, 40, 48, 55, 63, 71, 78, 84, 84 },
	[3] = { 2, 5,  7, 11, 14, 18, 22, 27, 32, 37, 42, 47, 52, 56, 56 },
};

-- Frontier heirlooms (tier 10), enchant range 920xxx, levels 1-5 only.
DC.FRONTIER_HEIRLOOM_PER_STAT_VALUES = {
	[2] = { 20, 36, 52, 72, 90 },
	[3] = { 14, 24, 35, 48, 60 },
};

-- Item entries that use FRONTIER_HEIRLOOM_PER_STAT_VALUES. Server-side truth is
-- dc_item_upgrade_item_overrides.tier_id = 10; this mirror only needs to cover
-- items the upgrade FRAME previews, so add an entry here whenever a tier-10
-- heirloom is added.
DC.FRONTIER_HEIRLOOM_ENTRIES = { [300412] = true };

-- Currently selected stat package
DC.selectedStatPackage = DC.selectedStatPackage or nil;

-- Pending package selection (before confirmation)
DC.pendingStatPackage = nil;

-- Track if we're in package selection mode
DC.inPackageSelectionMode = false;

--[[=====================================================
	VERTICAL TABLE STAT PACKAGE SELECTOR UI
	Shows packages in a vertical list with stat details
=======================================================]]

function DarkChaos_ItemUpgrade_CreateStatPackageSelector(parent)
	local BG_FELLEATHER = "Interface\\DC\\Shared\\FelLeather_512.tga";
	local BG_TINT_ALPHA = 0.60;

	-- Create full-size container frame that covers the parent completely
	local selector = CreateFrame("Frame", "DarkChaos_StatPackageSelector", parent);
	selector:SetAllPoints(parent);
	selector:SetFrameStrata("DIALOG");
	selector:SetFrameLevel(parent:GetFrameLevel() + 50);  -- Much higher level to cover everything
	selector:EnableMouse(true);  -- Make it intercept mouse clicks
	selector:SetMovable(true);  -- Allow dragging
	selector:RegisterForDrag("LeftButton");
	selector:SetScript("OnDragStart", function(self)
		self:GetParent():StartMoving();
	end);
	selector:SetScript("OnDragStop", function(self)
		self:GetParent():StopMovingOrSizing();
	end);
	selector:Hide();
	
	-- Background to completely hide parent content
	local overlay = selector:CreateTexture(nil, "BACKGROUND", nil, -8);
	overlay:SetAllPoints();
	overlay:SetTexture(BG_FELLEATHER);
	overlay:SetVertexColor(1, 1, 1, 1);

	local overlayTint = selector:CreateTexture(nil, "BACKGROUND", nil, -7);
	overlayTint:SetAllPoints(overlay);
	overlayTint:SetTexture(0, 0, 0, BG_TINT_ALPHA);
	
	-- Title
	local title = selector:CreateFontString(nil, "ARTWORK", "GameFontNormalLarge");
	title:SetPoint("TOP", selector, "TOP", 0, -15);
	title:SetText("|cffFFD700Change Stat Package|r");
	selector.Title = title;
	
	-- Subtitle with warning
	local subtitle = selector:CreateFontString(nil, "ARTWORK", "GameFontHighlightSmall");
	subtitle:SetPoint("TOP", title, "BOTTOM", 0, -4);
	subtitle:SetWidth(560);
	subtitle:SetText("|cffff6600Warning: Changing your package will reset your upgrade level to 1!|r");
	selector.Subtitle = subtitle;
	
	-- Column headers
	local headerFrame = CreateFrame("Frame", nil, selector);
	headerFrame:SetHeight(18);
	headerFrame:SetPoint("TOPLEFT", selector, "TOPLEFT", 25, -42);
	headerFrame:SetPoint("TOPRIGHT", selector, "TOPRIGHT", -50, -42);
	
	local headerBg = headerFrame:CreateTexture(nil, "BACKGROUND");
	headerBg:SetAllPoints();
	headerBg:SetTexture("Interface\\Buttons\\WHITE8X8");
	headerBg:SetVertexColor(0.15, 0.15, 0.2, 0.8);
	
	local headerName = headerFrame:CreateFontString(nil, "ARTWORK", "GameFontHighlightSmall");
	headerName:SetPoint("LEFT", headerFrame, "LEFT", 45, 0);
	headerName:SetText("|cffaaaaaaPackage|r");
	
	local headerStats = headerFrame:CreateFontString(nil, "ARTWORK", "GameFontHighlightSmall");
	headerStats:SetPoint("LEFT", headerFrame, "LEFT", 155, 0);
	headerStats:SetText("|cffaaaaaa+Stats at Max Level (15)|r");
	
	local headerDesc = headerFrame:CreateFontString(nil, "ARTWORK", "GameFontHighlightSmall");
	headerDesc:SetPoint("LEFT", headerFrame, "LEFT", 445, 0);
	headerDesc:SetText("|cffaaaaaaDescription|r");
	
	selector.HeaderFrame = headerFrame;
	
	-- Create scroll frame for package list
	local scrollFrame = CreateFrame("ScrollFrame", "DarkChaos_PackageScrollFrame", selector, "FauxScrollFrameTemplate");
	scrollFrame:SetPoint("TOPLEFT", selector, "TOPLEFT", 25, -60);
	scrollFrame:SetPoint("BOTTOMRIGHT", selector, "BOTTOMRIGHT", -50, 60);
	selector.ScrollFrame = scrollFrame;
	
	-- Scroll frame background
	local scrollBg = selector:CreateTexture(nil, "ARTWORK");
	scrollBg:SetPoint("TOPLEFT", scrollFrame, "TOPLEFT", -5, 5);
	scrollBg:SetPoint("BOTTOMRIGHT", scrollFrame, "BOTTOMRIGHT", 25, -5);
	scrollBg:SetTexture("Interface\\Buttons\\WHITE8X8");
	scrollBg:SetVertexColor(0.05, 0.05, 0.08, 0.9);
	
	-- Package row buttons (visible rows)
	selector.rows = {};
	local rowHeight = 36;
	local numVisibleRows = 12;
	
	for i = 1, numVisibleRows do
		local row = CreateFrame("Button", "DarkChaos_PackageRow" .. i, selector);
		row:SetHeight(rowHeight);
		row:SetPoint("TOPLEFT", scrollFrame, "TOPLEFT", 0, -((i-1) * rowHeight));
		row:SetPoint("TOPRIGHT", scrollFrame, "TOPRIGHT", 0, -((i-1) * rowHeight));
		
		-- Row background
		local rowBg = row:CreateTexture(nil, "BACKGROUND");
		rowBg:SetAllPoints();
		rowBg:SetTexture("Interface\\Buttons\\WHITE8X8");
		rowBg:SetVertexColor(0.12, 0.12, 0.15, 0.95);
		row.Background = rowBg;
		
		-- Alternating row color
		if i % 2 == 0 then
			rowBg:SetVertexColor(0.08, 0.08, 0.12, 0.95);
		end
		
		-- Selected highlight
		local selectedHighlight = row:CreateTexture(nil, "BORDER");
		selectedHighlight:SetAllPoints();
		selectedHighlight:SetTexture("Interface\\Buttons\\WHITE8X8");
		selectedHighlight:SetVertexColor(1, 0.82, 0, 0.3);
		selectedHighlight:Hide();
		row.SelectedHighlight = selectedHighlight;
		
		-- Hover highlight
		local hoverHighlight = row:CreateTexture(nil, "HIGHLIGHT");
		hoverHighlight:SetAllPoints();
		hoverHighlight:SetTexture("Interface\\Buttons\\WHITE8X8");
		hoverHighlight:SetVertexColor(1, 1, 1, 0.1);
		hoverHighlight:SetBlendMode("ADD");
		
		-- Icon
		local icon = row:CreateTexture(nil, "ARTWORK");
		icon:SetWidth(28);
		icon:SetHeight(28);
		icon:SetPoint("LEFT", row, "LEFT", 8, 0);
		row.Icon = icon;
		
		-- Package name
		local name = row:CreateFontString(nil, "ARTWORK", "GameFontNormal");
		name:SetPoint("LEFT", icon, "RIGHT", 8, 0);
		name:SetWidth(100);
		name:SetJustifyH("LEFT");
		row.NameText = name;
		
		-- Stats column
		local stats = row:CreateFontString(nil, "ARTWORK", "GameFontHighlightSmall");
		stats:SetPoint("LEFT", name, "RIGHT", 10, 0);
		stats:SetWidth(280);
		stats:SetJustifyH("LEFT");
		row.StatsText = stats;
		
		-- Description column (truncated)
		local desc = row:CreateFontString(nil, "ARTWORK", "GameFontHighlightSmall");
		desc:SetPoint("LEFT", stats, "RIGHT", 10, 0);
		desc:SetPoint("RIGHT", row, "RIGHT", -10, 0);
		desc:SetJustifyH("LEFT");
		desc:SetTextColor(0.6, 0.6, 0.6);
		row.DescText = desc;
		
		row:SetScript("OnClick", function(self)
			if self.packageId then
				DarkChaos_ItemUpgrade_PreviewStatPackage(self.packageId);
			end
		end);
		
		selector.rows[i] = row;
	end
	
	-- Scroll frame script
	scrollFrame:SetScript("OnVerticalScroll", function(self, offset)
		FauxScrollFrame_OnVerticalScroll(self, offset, rowHeight, DarkChaos_ItemUpgrade_UpdatePackageList);
	end);
	
	-- Bottom buttons frame
	local btnFrame = CreateFrame("Frame", nil, selector);
	btnFrame:SetHeight(40);
	btnFrame:SetPoint("BOTTOMLEFT", selector, "BOTTOMLEFT", 20, 15);
	btnFrame:SetPoint("BOTTOMRIGHT", selector, "BOTTOMRIGHT", -20, 15);
	
	-- Cancel Button
	local cancelBtn = CreateFrame("Button", "DarkChaos_PackageCancelBtn", selector, "UIPanelButtonTemplate");
	cancelBtn:SetWidth(120);
	cancelBtn:SetHeight(24);
	cancelBtn:SetPoint("BOTTOMLEFT", selector, "BOTTOMLEFT", 30, 18);
	cancelBtn:SetText("Cancel");
	cancelBtn:SetScript("OnClick", function(self)
		-- If we have an existing package, go back to upgrade screen
		if DC.selectedStatPackage then
			DarkChaos_ItemUpgrade_ExitPackageSelectionMode();
		else
			-- No package selected, close the whole frame
			DarkChaos_ItemUpgradeFrame:Hide();
		end
	end);
	selector.CancelButton = cancelBtn;
	
	-- Confirm Button
	local confirmBtn = CreateFrame("Button", "DarkChaos_PackageConfirmBtn", selector, "UIPanelButtonTemplate");
	confirmBtn:SetWidth(140);
	confirmBtn:SetHeight(24);
	confirmBtn:SetPoint("BOTTOMRIGHT", selector, "BOTTOMRIGHT", -30, 18);
	confirmBtn:SetText("Confirm Selection");
	confirmBtn:Disable();
	confirmBtn:SetScript("OnClick", function(self)
		DarkChaos_ItemUpgrade_ConfirmPackageSelection();
	end);
	selector.ConfirmButton = confirmBtn;
	
	-- Selected package preview text (between list and buttons)
	local previewText = selector:CreateFontString(nil, "OVERLAY", "GameFontNormal");
	previewText:SetPoint("BOTTOMLEFT", selector, "BOTTOMLEFT", 160, 22);
	previewText:SetPoint("BOTTOMRIGHT", selector, "BOTTOMRIGHT", -180, 22);
	previewText:SetJustifyH("CENTER");
	previewText:SetText("");
	selector.PreviewText = previewText;
	
	-- Store reference
	parent.StatPackageSelector = selector;
	DC.StatPackageSelector = selector;
	
	-- Initial update
	DarkChaos_ItemUpgrade_UpdatePackageList();
end

--[[=====================================================
	PACKAGE LIST UPDATE
=======================================================]]

function DarkChaos_ItemUpgrade_UpdatePackageList()
	local selector = DC.StatPackageSelector;
	if not selector or not selector.rows then return; end
	
	local scrollFrame = selector.ScrollFrame;
	local numPackages = 12;
	local rowHeight = 36;
	local numVisibleRows = #selector.rows;
	
	FauxScrollFrame_Update(scrollFrame, numPackages, numVisibleRows, rowHeight);
	
	local offset = FauxScrollFrame_GetOffset(scrollFrame);
	
	for i = 1, numVisibleRows do
		local row = selector.rows[i];
		local packageIndex = i + offset;
		
		if packageIndex <= numPackages then
			local pkg = DC.STAT_PACKAGES[packageIndex];
			row.packageId = packageIndex;
			
			-- Set icon
			row.Icon:SetTexture(pkg.icon);
			
			-- Set name with color
			local colorHex = string.format("%.2x%.2x%.2x", pkg.color.r*255, pkg.color.g*255, pkg.color.b*255);
			row.NameText:SetText(string.format("|cff%s%s|r", colorHex, pkg.name));
			
			-- Set stats with values at item's max upgrade level
			local statsStr = "";
			local maxLevel = (DC.currentItem and DC.currentItem.maxUpgrade) or 15;
			local lvl15Stats = DarkChaos_ItemUpgrade_GetPackageStatsAtLevel(packageIndex, maxLevel);
			if lvl15Stats then
				local statParts = {};
				for _, stat in ipairs(lvl15Stats) do
					table.insert(statParts, string.format("|cff00ff00+%d|r %s", stat.value, stat.name));
				end
				statsStr = table.concat(statParts, ", ");
			end
			row.StatsText:SetText(statsStr);
			
			-- Set description
			row.DescText:SetText(pkg.description);
			
			-- Highlight if selected/pending
			if packageIndex == DC.pendingStatPackage then
				row.SelectedHighlight:Show();
				row.SelectedHighlight:SetVertexColor(1, 0.82, 0, 0.4);
			elseif packageIndex == DC.selectedStatPackage and not DC.pendingStatPackage then
				row.SelectedHighlight:Show();
				row.SelectedHighlight:SetVertexColor(0.2, 0.8, 0.2, 0.3);
			else
				row.SelectedHighlight:Hide();
			end
			
			-- Restore alternating row colors
			if i % 2 == 0 then
				row.Background:SetVertexColor(0.08, 0.08, 0.12, 0.95);
			else
				row.Background:SetVertexColor(0.12, 0.12, 0.15, 0.95);
			end
			
			row:Show();
		else
			row:Hide();
		end
	end
end

--[[=====================================================
	CHANGE PACKAGE BUTTON (for upgrade screen)
=======================================================]]

function DarkChaos_ItemUpgrade_CreateChangePackageButton(parent)
	if parent.ChangePackageButton then return; end
	
	local btn = CreateFrame("Button", "DarkChaos_ChangePackageBtn", parent, "UIPanelButtonTemplate");
	btn:SetWidth(130);
	btn:SetHeight(22);
	btn:SetPoint("BOTTOMRIGHT", parent, "BOTTOMRIGHT", -20, 40);
	btn:SetText("Change Package");
	btn:Hide();
	
	btn:SetScript("OnClick", function(self)
		DarkChaos_ItemUpgrade_EnterPackageSelectionMode(true);
	end);
	
	btn:SetScript("OnEnter", function(self)
		GameTooltip:SetOwner(self, "ANCHOR_RIGHT");
		GameTooltip:SetText("Change Stat Package", 1, 0.82, 0);
		GameTooltip:AddLine("Select a different stat package.", 1, 1, 1, true);
		GameTooltip:AddLine("Free of charge; the upgrade level stays.", 0.6, 0.6, 0.6, true);
		GameTooltip:Show();
	end);
	
	btn:SetScript("OnLeave", function(self)
		GameTooltip:Hide();
	end);
	
	parent.ChangePackageButton = btn;
end

--[[=====================================================
	PACKAGE SELECTION MODE CONTROL
=======================================================]]

function DarkChaos_ItemUpgrade_EnterPackageSelectionMode(isChanging)
	DC.inPackageSelectionMode = true;
	DC.isChangingPackage = isChanging or false;
	DC.pendingStatPackage = nil;  -- Reset pending selection
	
	local frame = DarkChaos_ItemUpgradeFrame;
	local selector = DC.StatPackageSelector;
	
	if not frame or not selector then
		return;
	end
	
	-- Hide ALL background UI elements to prevent visibility issues
	if frame.ItemSlot then frame.ItemSlot:Hide(); end
	if frame.ItemInfo then frame.ItemInfo:Hide(); end
	if frame.CurrentPanel then frame.CurrentPanel:Hide(); end
	if frame.UpgradePanel then frame.UpgradePanel:Hide(); end
	if frame.ButtonFrame then frame.ButtonFrame:Hide(); end
	if frame.BrowseButton then frame.BrowseButton:Hide(); end
	if frame.TierBrowseButton then frame.TierBrowseButton:Hide(); end
	if frame.CostFrame then frame.CostFrame:Hide(); end
	if frame.UpgradeButton then frame.UpgradeButton:Hide(); end
	if frame.LeftTooltip then frame.LeftTooltip:Hide(); end
	if frame.RightTooltip then frame.RightTooltip:Hide(); end
	if frame.Arrow then frame.Arrow:Hide(); end
	if frame.DropdownContainer then frame.DropdownContainer:Hide(); end
	if frame.ErrorText then frame.ErrorText:Hide(); end
	if frame.MissingDescription then frame.MissingDescription:Hide(); end
	if frame.NoMoreUpgrades then frame.NoMoreUpgrades:Hide(); end
	if frame.PlayerCurrencies then frame.PlayerCurrencies:Hide(); end
	if frame.PackageIndicator then frame.PackageIndicator:Hide(); end
	if frame.ChangePackageButton then frame.ChangePackageButton:Hide(); end
	if frame.UpgradeSelector then frame.UpgradeSelector:Hide(); end
	local dropdown = _G["DarkChaos_ItemUpgradeFrameDropdown"];
	if dropdown then dropdown:Hide(); end
	
	-- Update title based on mode
	if selector.Title then
		if isChanging then
			selector.Title:SetText("|cffFFD700Change Stat Package|r");
		else
			selector.Title:SetText("|cffFFD700Select Stat Package|r");
		end
	end
	
	-- Update subtitle
	if selector.Subtitle then
		if isChanging then
			selector.Subtitle:SetText("|cff888888The change is free and your upgrade level stays.|r");
		else
			selector.Subtitle:SetText("|cff888888Choose a secondary stat package for your heirloom. Stats scale with upgrade level.|r");
		end
	end
	
	-- Show the package selector (it covers everything)
	selector:Show();
	
	-- Update the list
	DarkChaos_ItemUpgrade_UpdatePackageList();
	
	-- Reset confirm button
	if selector.ConfirmButton then
		selector.ConfirmButton:Disable();
	end
	
	-- Clear preview text
	if selector.PreviewText then
		selector.PreviewText:SetText("|cff888888Click a package to preview it|r");
	end
	
	-- Update cancel button text
	if selector.CancelButton then
		if DC.selectedStatPackage then
			selector.CancelButton:SetText("Cancel");
		else
			selector.CancelButton:SetText("Close");
		end
	end
end

function DarkChaos_ItemUpgrade_ExitPackageSelectionMode()
	DC.Debug("ExitPackageSelectionMode: Starting");
	DC.inPackageSelectionMode = false;
	DC.pendingStatPackage = nil;
	
	local frame = DarkChaos_ItemUpgradeFrame;
	local selector = DC.StatPackageSelector;
	
	if not frame then 
		DC.Debug("ExitPackageSelectionMode: No frame found!");
		return; 
	end
	
	-- Hide the package selector
	if selector then
		DC.Debug("ExitPackageSelectionMode: Hiding selector");
		selector:Hide();
	else
		DC.Debug("ExitPackageSelectionMode: No selector found!");
	end
	
	-- Restore title
	if frame.TitleText then
		frame.TitleText:SetText("Heirloom Upgrade");
	end
	
	-- Show background UI elements again
	DC.Debug("ExitPackageSelectionMode: Showing UI elements");
	if frame.ItemSlot then frame.ItemSlot:Show(); end
	if frame.ItemInfo then frame.ItemInfo:Show(); end
	if frame.ButtonFrame then frame.ButtonFrame:Show(); end
	if frame.BrowseButton then frame.BrowseButton:Show(); end
	if frame.TierBrowseButton then frame.TierBrowseButton:Show(); end
	if frame.CostFrame then frame.CostFrame:Hide(); end
	if frame.UpgradeButton then frame.UpgradeButton:Show(); end
	if frame.PlayerCurrencies then frame.PlayerCurrencies:Hide(); end
	-- Note: CurrentPanel, UpgradePanel, tooltips, etc. will be shown/hidden by UpdateUI based on state
	
	-- Refresh the full UI (this will properly show/hide elements based on current item state)
	DC.isChangingPackage = false;
	DC.Debug("ExitPackageSelectionMode: Calling UpdateUI");
	DarkChaos_ItemUpgrade_UpdateUI();
	DC.Debug("ExitPackageSelectionMode: Done");
end

--[[=====================================================
	PACKAGE PREVIEW & CONFIRMATION
=======================================================]]

function DarkChaos_ItemUpgrade_PreviewStatPackage(packageId)
	if not packageId or not DC.STAT_PACKAGES[packageId] then
		return;
	end
	
	DC.pendingStatPackage = packageId;
	
	local selector = DC.StatPackageSelector;
	if not selector then return; end
	
	-- Update row highlights
	DarkChaos_ItemUpgrade_UpdatePackageList();
	
	-- Update preview text
	local pkg = DC.STAT_PACKAGES[packageId];
	local colorHex = string.format("%.2x%.2x%.2x", pkg.color.r*255, pkg.color.g*255, pkg.color.b*255);
	
	local statsPreview = "";
	local maxLevel = (DC.currentItem and DC.currentItem.maxUpgrade) or 15;
	local lvl1Stats = DarkChaos_ItemUpgrade_GetPackageStatsAtLevel(packageId, 1);
	local lvlMaxStats = DarkChaos_ItemUpgrade_GetPackageStatsAtLevel(packageId, maxLevel);
	if lvl1Stats and lvlMaxStats then
		local parts = {};
		for i, stat in ipairs(lvl1Stats) do
			local maxVal = lvlMaxStats[i] and lvlMaxStats[i].value or stat.value;
			table.insert(parts, string.format("%s: %d to %d", stat.name, stat.value, maxVal));
		end
		statsPreview = table.concat(parts, "  |  ");
	end
	
	if selector.PreviewText then
		selector.PreviewText:SetText(string.format("|cff%s%s|r  -  %s", colorHex, pkg.name, statsPreview));
	end
	
	-- Enable confirm button
	if selector.ConfirmButton then
		selector.ConfirmButton:Enable();
	end
	
	-- Play sound
	DC.PlaySound("igMainMenuOptionCheckBoxOn");
end

function DarkChaos_ItemUpgrade_ConfirmPackageSelection()
	local packageId = DC.pendingStatPackage;
	DC.Debug("ConfirmPackageSelection called, pendingStatPackage=" .. tostring(packageId));
	
	if not packageId or not DC.STAT_PACKAGES[packageId] then
		DC.Debug("ConfirmPackageSelection: Invalid packageId, aborting");
		return;
	end
	
	local item = DC.currentItem;
	if item and not (DC.IsHeirloomItem and DC.IsHeirloomItem(item)) then
		item = nil;
	end
	if item and DC.IsItemSyncPending and DC.IsItemSyncPending(item) then
		DEFAULT_CHAT_FRAME:AddMessage("|cffffff00Item data is still syncing. Please wait a moment.|r");
		return;
	end

	local pkg = DC.STAT_PACKAGES[packageId];
	local colorHex = string.format("%.2x%.2x%.2x", pkg.color.r*255, pkg.color.g*255, pkg.color.b*255);
	DC.Debug("ConfirmPackageSelection: Applying package " .. pkg.name);
	
	-- An upgraded heirloom has its package on the item: the server swaps it for free
	-- when it is asked for the level the item already has. Before the first upgrade the
	-- choice only decides what that upgrade puts on.
	local level = item and tonumber(item.currentUpgrade) or 0;
	local isChange = level > 0 and item.heirloomPackageId ~= packageId;
	if isChange then
		if not DarkChaos_ItemUpgrade_SendHeirloomRequest(item, level, packageId) then
			return;
		end
		DEFAULT_CHAT_FRAME:AddMessage(string.format("|cff00ccff[DC-ItemUpgrade]|r Changing the package to |cff%s%s|r.",
			colorHex, pkg.name));
	else
		DEFAULT_CHAT_FRAME:AddMessage(string.format("|cff00ccff[DC-ItemUpgrade]|r Selected |cff%s%s|r package.",
			colorHex, pkg.name));
	end
	
	-- Apply the selection
	DC.selectedStatPackage = packageId;
	DC.pendingStatPackage = nil;
	
	-- Save the selection to per-character settings (a change is saved with the answer)
	if not isChange and DarkChaos_ItemUpgrade_SaveCharSettings then
		DarkChaos_ItemUpgrade_SaveCharSettings();
	end
	
	-- Send to server
	DarkChaos_ItemUpgrade_SendPackageSelection(packageId);
	
	-- Play confirmation sound
	DC.PlaySound("GAMEGENERICBUTTONPRESS");
	
	-- Exit package selection mode and show upgrade UI
	DC.Debug("ConfirmPackageSelection: Calling ExitPackageSelectionMode");
	DarkChaos_ItemUpgrade_ExitPackageSelectionMode();
	DC.Debug("ConfirmPackageSelection: Done, inPackageSelectionMode=" .. tostring(DC.inPackageSelectionMode));
end

function DarkChaos_ItemUpgrade_SendPackageSelection(packageId)
	if not packageId then return end
	
	-- Try DCAddonProtocol first (new C++ backend)
	if DCProtocol and DCProtocol.Upgrade and DCProtocol.Upgrade.SelectPackage then
		DCProtocol.Upgrade.SelectPackage(packageId)
		DC.Debug("Sent package selection via DCAddonProtocol: " .. packageId)
		return
	end

	DEFAULT_CHAT_FRAME:AddMessage("|cffff0000DC-ItemUpgrade:|r DCAddonProtocol not available; cannot send package selection.")
end

function DarkChaos_ItemUpgrade_UpdateStatPackageSelector()
	local frame = DarkChaos_ItemUpgradeFrame;
	if not frame then return end
	
	-- Create Change Package button if not exists
	DarkChaos_ItemUpgrade_CreateChangePackageButton(frame);
	
	-- Check if we're in heirloom mode with item 300365
	local isHeirloomShirt = (DC.IsHeirloomItem and DC.IsHeirloomItem(DC.currentItem)) or false;
	
	-- Only process if we actually have the heirloom shirt selected
	-- Skip this function entirely if no item is selected yet
	if DC.uiMode == "HEIRLOOM" and not DC.currentItem then
		-- No item selected yet, just hide everything and wait
		if DC.StatPackageSelector then DC.StatPackageSelector:Hide(); end
		if frame.ChangePackageButton then frame.ChangePackageButton:Hide(); end
		return;
	end
	
	-- If in package selection mode, keep the selector visible
	if DC.inPackageSelectionMode then
		if DC.StatPackageSelector then
			DC.StatPackageSelector:Show();
		end
		if frame.ChangePackageButton then
			frame.ChangePackageButton:Hide();
		end
		return;
	end
	
	-- If heirloom shirt but no package selected, enter package selection mode
	if isHeirloomShirt and not DC.selectedStatPackage then
		DarkChaos_ItemUpgrade_EnterPackageSelectionMode(false);
		return;
	end
	
	-- Normal upgrade screen - hide selector, show change package button
	if DC.StatPackageSelector then
		DC.StatPackageSelector:Hide();
	end
	
	if isHeirloomShirt and frame.ChangePackageButton then
		frame.ChangePackageButton:Show();
	elseif frame.ChangePackageButton then
		frame.ChangePackageButton:Hide();
	end
end

--[[=====================================================
	STAT CALCULATION
=======================================================]]

-- itemEntry is optional: pass it when the caller knows which item the stats are
-- for. It falls back to DC.currentItem (the item open in the upgrade frame),
-- which is right for the frame's own preview but wrong for anything else -- a
-- tooltip used to inherit the frame's item and pick the wrong budget table.
function DarkChaos_ItemUpgrade_GetPackageStatsAtLevel(packageId, level, itemEntry)
	local pkg = DC.STAT_PACKAGES[packageId];
	if not pkg then return nil end

	local numStats = #pkg.stats;
	if numStats == 0 then return {} end

	itemEntry = tonumber(itemEntry);
	if not itemEntry and DC.currentItem then
		itemEntry = tonumber(DC.currentItem.itemEntry) or tonumber(DC.currentItem.itemID);
	end

	local source;
	if itemEntry and DC.FRONTIER_HEIRLOOM_ENTRIES and DC.FRONTIER_HEIRLOOM_ENTRIES[itemEntry] then
		source = DC.FRONTIER_HEIRLOOM_PER_STAT_VALUES;
	else
		source = DC.STAT_PACKAGE_PER_STAT_VALUES;
	end

	local perStatByLevel = source[numStats] or source[2];
	local value = perStatByLevel and perStatByLevel[level] or 0;

	local result = {};
	for _, statName in ipairs(pkg.stats) do
		table.insert(result, { name = statName, value = value });
	end

	return result;
end

--[[=====================================================
	HEIRLOOM UPGRADE COMMAND
=======================================================]]

-- Asks the server for `packageId` at `targetLevel` on the heirloom. The current level is
-- allowed: that swaps the package and costs nothing. False when nothing was sent.
function DarkChaos_ItemUpgrade_SendHeirloomRequest(item, targetLevel, packageId)
	local DCProtocol = rawget(_G, "DCAddonProtocol");
	if not (DCProtocol and DC.useDCProtocol) then
		-- No chat fallback: the server has no .dcheirloom command, so for a
		-- player the old one went out to /say as plain chat.
		DEFAULT_CHAT_FRAME:AddMessage("|cffff0000DC-ItemUpgrade:|r DCAddonProtocol not available; cannot send the heirloom upgrade.");
		return false;
	end

	local serverBag = item.serverBag or item.bag;
	local serverSlot = item.serverSlot or math.max(0, (item.slot or 1) - 1);
	DCProtocol:Request("UPG", 0x07, {
		bag = serverBag,
		slot = serverSlot,
		targetLevel = targetLevel,
		packageId = packageId,
	}); -- CMSG_HEIRLOOM_UPGRADE
	DC.Debug(string.format("Sending heirloom upgrade: %d|%d|%d|%d", serverBag, serverSlot, targetLevel, packageId));

	DC.pendingUpgrade = {
		target = targetLevel,
		startLevel = item.currentUpgrade or 0,
		bag = serverBag,
		slot = item.slot,
		serverSlot = serverSlot,
		tier = item.tier,
		packageId = packageId,
		isHeirloom = true,
		itemID = item.itemID,
		name = item.name,
		link = item.link,
	};
	return true;
end
