-- ============================================================
-- DC-QoS: Tooltips Module - temperament, quirks, size and bond of a pet
-- ============================================================
-- Every hunter pet, demon, ghoul and elemental has them, bots' pets too. They are not part of what the client is told
-- about a creature, so the first look at a pet asks the server (AddonExtension/dc_addon_pets.cpp) and the line follows
-- a moment later.

local TT = DCQOS.TooltipsNS

local PET_GUID = "^0[xX][fF]140"
local KEEP_SECONDS = 60             -- a tonic changes them, so an answer does not last forever
local ANSWER_SECONDS = 5
local MAX_UNANSWERED = 3            -- then the server does not know pets with a temperament
local MAX_PETS = 200

local traits = {}                   -- GUID -> { text, bond, at }
local count = 0
local askedGuid, askedAt
local unanswered = 0
local protocol

local function DescribeSize(percent)
    if percent <= 85 then
        return "Runt"
    elseif percent >= 118 then
        return "Giant"
    end
    return percent .. "%"
end

-- "Hardy, Loud (Runt)", or nothing for a pet without a temperament. An Alpha, an Elder or a Runt from the wild has that
-- name in the place of its size.
local function Describe(data)
    local names = {}
    for _, spell in ipairs({ tonumber(data.n) or 0, tonumber(data.q1) or 0, tonumber(data.q2) or 0 }) do
        local name = spell > 0 and GetSpellInfo(spell)
        if name then
            names[#names + 1] = name
        end
    end
    local variant = tonumber(data.v) or 0
    return names[1] and ("%s (%s)"):format(table.concat(names, ", "),
        variant > 0 and GetSpellInfo(variant) or DescribeSize(tonumber(data.s) or 100))
end

local function AddLine(tooltip, guid)
    local known = traits[guid]
    if known and known.text and tooltip._dcqosPetTraitsGuid ~= guid then
        tooltip._dcqosPetTraitsGuid = guid
        tooltip:AddDoubleLine("Temperament:", known.text, 0.5, 0.5, 0.5, 1, 0.82, 0)
        if known.bond > 0 then
            tooltip:AddDoubleLine("Bond:", "Level " .. known.bond, 0.5, 0.5, 0.5, 1, 0.82, 0)
        end
        return true
    end
end

-- { guid, n, q1, q2, s, b, v }
local function OnTraits(data)
    if type(data) ~= "table" or type(data.guid) ~= "string" then
        return
    end
    unanswered = 0
    if not traits[data.guid] then
        count = count + 1
        if count > MAX_PETS then
            wipe(traits)
            count = 1
        end
    end
    traits[data.guid] = { text = Describe(data), bond = tonumber(data.b) or 0, at = GetTime() }

    local unit = GameTooltip:IsShown() and GameTooltip._dcqosRefreshUnit
    if unit and UnitGUID(unit) == data.guid and AddLine(GameTooltip, data.guid) then
        GameTooltip:Show()
    end
end

local function Ask(guid)
    if askedGuid == guid and GetTime() - askedAt < ANSWER_SECONDS or unanswered >= MAX_UNANSWERED then
        return
    end
    if not protocol then
        local dc = rawget(_G, "DCAddonProtocol")
        if not (dc and dc.Opcode and dc.Opcode.Pets and dc.Opcode.Pets.CMSG_GET_TRAITS) then
            return
        end
        protocol = dc
        dc:RegisterHandler(dc.Module.PETS, dc.Opcode.Pets.SMSG_TRAITS, OnTraits)
    end
    askedGuid, askedAt = guid, GetTime()
    unanswered = unanswered + 1
    protocol:Request(protocol.Module.PETS, protocol.Opcode.Pets.CMSG_GET_TRAITS, { guid = guid })
end

function TT.AddPetTraits(tooltip, unit)
    local guid = UnitGUID(unit)
    if not guid or not guid:find(PET_GUID) then
        return
    end
    -- A pet that has just come may get its traits a moment later, so "nothing known" is not kept for long
    local known = traits[guid]
    if known and GetTime() - known.at > (known.text and KEEP_SECONDS or ANSWER_SECONDS) then
        known.text = nil                -- the answer writes the line, so it is the new one
        known = nil
    end
    if not known then
        Ask(guid)
    end
    AddLine(tooltip, guid)
end
