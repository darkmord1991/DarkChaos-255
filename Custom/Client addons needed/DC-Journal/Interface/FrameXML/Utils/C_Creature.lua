C_CreatureMixin = {}

enum:E_CREATURE_CACHE {
    "DISPLAY_ID",
    "NAME",
    "ICON",
}

function C_CreatureMixin:GetCreatureDisplayId(creatureEntry)
    if not creatureEntry or not CreaturesCache then
        return
    end

    local row = CreaturesCache[tonumber(creatureEntry) or creatureEntry]
    if not row then
        return
    end

    return row[E_CREATURE_CACHE.DISPLAY_ID]
end

-- Puts a creature on a model frame. SetCreature wants a creature_template entry and shows nothing (or, for
-- a display id, another creature) unless the client has that entry cached. Our own client's SetDisplayInfo
-- takes the display id itself; on a DressUpModel it also dresses an NPC of a player race (a PlayerModel, and
-- SetCreatureDisplay on both, shows that one plain white) and picks the right shape of a creature with several.
-- The old client has only the DLL's SetCreatureDisplay. Returns true when a model was asked for.
function C_CreatureMixin:ShowDisplay(model, displayId, creatureEntry)
    if model.ClearModel then
        pcall(model.ClearModel, model)
    end

    displayId, creatureEntry = tonumber(displayId) or 0, tonumber(creatureEntry) or 0
    if displayId > 0 then
        local ok, shown
        if type(model.SetDisplayInfo) == "function" then
            -- The second argument fits the camera to the body, for creatures its own camera cuts off.
            ok, shown = pcall(model.SetDisplayInfo, model, displayId, DCJournal_FittedModels and DCJournal_FittedModels[displayId])
            if ok and shown then
                return true
            end
        end
        if type(SetCreatureDisplay) == "function" then
            ok, shown = pcall(SetCreatureDisplay, model, displayId)
            if ok and (shown == true or shown == 1) then
                return true
            end
        end
    end
    if creatureEntry > 0 and type(model.SetCreature) == "function" then
        return (pcall(model.SetCreature, model, creatureEntry))
    end
    return false
end

function C_CreatureMixin:SetCreatureModel(model, creatureEntry, displayId)
    if not model or not (creatureEntry or displayId) then
        return
    end

    displayId = tonumber(displayId) or 0
    if displayId <= 0 then
        displayId = self:GetCreatureDisplayId(creatureEntry)
    end
    self:ShowDisplay(model, displayId, creatureEntry)

    if model.SetRotation then
        model:SetRotation(model.rotation or model.defaultRotation or MODELFRAME_DEFAULT_ROTATION or 0.61)
    end

    if model.SetSequence then
        pcall(model.SetSequence, model, 3)
    end
end

C_Creature = CreateFromMixins(C_CreatureMixin)

function EJ_GetCreatureDisplayId(creatureEntry)
    if C_Creature then
        return C_Creature:GetCreatureDisplayId(creatureEntry)
    end
end

function EJ_SetCreatureModel(model, creatureEntry, displayId)
    if C_Creature then
        C_Creature:SetCreatureModel(model, creatureEntry, displayId)
    end
end
