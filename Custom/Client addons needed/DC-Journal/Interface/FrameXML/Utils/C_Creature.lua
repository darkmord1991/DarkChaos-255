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
-- a display id, another creature) unless the client has that entry cached; the client DLL's
-- SetCreatureDisplay takes the display id itself. Returns true when a model was asked for.
function C_CreatureMixin:ShowDisplay(model, displayId, creatureEntry)
    if model.ClearModel then
        pcall(model.ClearModel, model)
    end

    displayId, creatureEntry = tonumber(displayId) or 0, tonumber(creatureEntry) or 0
    if displayId > 0 then
        if type(SetCreatureDisplay) == "function" then
            local ok, shown = pcall(SetCreatureDisplay, model, displayId)
            if ok and (shown == true or shown == 1) then
                return true
            end
        end
        if type(model.SetDisplayInfo) == "function" and pcall(model.SetDisplayInfo, model, displayId) then
            return true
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
