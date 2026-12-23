/*
 * Copyright (C) 2016+ DarkChaos <www.azerothcore.org>, released under AGPL v3.
 *
 * Teleport pads copied onto the downported continents Mount Hyjal (map 750) and
 * Plaguelands (map 751).
 *
 * Both maps keep the coordinates of their stock continent, so the copied pads cast the
 * stock spells. spell_target_position holds one destination per spell, on the stock map,
 * which sent every player and bot who used a copied pad to Kalimdor or Eastern Kingdoms.
 * This script keeps the destination on the caster's map when the caster stands on a copy
 * of the destination map. Stock pads and all other teleports are unchanged; portals on
 * 750/751 that lead to the stock world on purpose are not bound to this script.
 *
 * Bound in spell_script_names:
 *   17159 Port to Haleh, 17160 Port to Mazthoril          (Runes of Mazthoril, map 750)
 *   54744 Teleport to Heart of Acherus, 54746 Teleport to Hall of Command (Acherus, map 751)
 */

#include "GameObject.h"
#include "ScriptMgr.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "Unit.h"

namespace
{
    // A downported map and the stock map whose coordinates it copies.
    struct DownportCopyMap
    {
        uint32 mapId;
        uint32 stockMapId;
    };

    constexpr DownportCopyMap DOWNPORT_COPY_MAPS[] =
    {
        { 750, 1 }, // Mount Hyjal: Hyjal corner of Kalimdor
        { 751, 0 }, // Plaguelands: Eastern Kingdoms
    };

    bool IsCopyOf(uint32 mapId, uint32 stockMapId)
    {
        for (DownportCopyMap const& copy : DOWNPORT_COPY_MAPS)
            if (copy.mapId == mapId && copy.stockMapId == stockMapId)
                return true;

        return false;
    }
}

// 17159, 17160, 54744, 54746 - teleport pads with a spell_target_position destination
class spell_dc_downport_teleport_pad : public SpellScript
{
    PrepareSpellScript(spell_dc_downport_teleport_pad);

    void KeepCopyMap(SpellDestination& dest)
    {
        // The runes are traps: the gameobject itself casts, and GetCaster() is null for it.
        WorldObject const* caster = GetCaster();
        if (!caster)
            caster = GetGObjCaster();

        if (!caster || !IsCopyOf(caster->GetMapId(), dest._position.GetMapId()))
            return;

        dest._position = WorldLocation(caster->GetMapId(), dest._position);
    }

    void Register() override
    {
        OnDestinationTargetSelect += SpellDestinationTargetSelectFn(spell_dc_downport_teleport_pad::KeepCopyMap,
            EFFECT_0, TARGET_DEST_DB);
    }
};

void AddSC_dc_downport_teleport_pads()
{
    RegisterSpellScript(spell_dc_downport_teleport_pad);
}
