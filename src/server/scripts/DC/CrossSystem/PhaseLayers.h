/*
 * Copyright (C) 2025+ DarkChaos-255 Custom Scripts
 */

#ifndef DC_CROSSSYSTEM_PHASE_LAYERS_H
#define DC_CROSSSYSTEM_PHASE_LAYERS_H

#include "Define.h"

// The phase layers DarkChaos systems own on a player (Player::SetPhaseLayer): one id per system, so a
// system takes off only what it put on and never saves or restores another system's mask.
//
// Phase bits the systems hand out, and where. A bit only means something on one map, so two systems
// may share a bit on different maps; Phased Duels keeps clear of every reservation on its map.
//   Phased Duels      bits 1-29, per map instance, never a bit spawned content uses there
//   Training grounds  bits 20-30, map 745 (Jade Forest), one per training session
//   World bosses      bit 30, map 1405 (Giant Isles), anti-grief fights (off by default)
//   Quest phasing     per map, the bits world.dc_quest_phase lists (QuestPhaseLayer.h); map 750 uses 2-32
//   Pandaria          map 870: bits 1-18 quest phasing, bits 19-28 personal phases of the ported zone scripts
//                     (reserved below, so quest rules and duels keep clear of them), bits 29-30 left to Phased
//                     Duels and world boss fights
namespace DarkChaos::PhaseLayers
{
    enum : uint32
    {
        PhasedDuel          = 1,   // exclusive: the duel's bit
        PhasedDuelSpectator = 2,   // exclusive: the watched duel's bit
        TrainingGrounds     = 3,   // additive: the session's personal bit
        WorldBossFight      = 4,   // exclusive: the fight's bit
        QuestPhase          = 5,   // additive: the dc_quest_phase bits the player's quest log earns on this map
        ZoneScript          = 6,   // additive: a personal bit a ported zone script gives (map 870: bits 19-28)
    };

    constexpr uint32 TRAINING_GROUNDS_MAP = 745;
    constexpr uint32 TRAINING_GROUNDS_BITS = 0x7FF00000;   // bits 20-30

    constexpr uint32 PANDARIA_MAP = 870;
    constexpr uint32 PANDARIA_QUEST_BITS = 0x0007FFFE;     // bits 1-18
    constexpr uint32 PANDARIA_SCRIPT_BITS = 0x1FF80000;    // bits 19-28

    // The bits a system reserves on a map, for allocators that must keep clear of them
    inline uint32 ReservedBitsOnMap(uint32 mapId)
    {
        switch (mapId)
        {
            case TRAINING_GROUNDS_MAP:
                return TRAINING_GROUNDS_BITS;
            case PANDARIA_MAP:
                return PANDARIA_SCRIPT_BITS;
            default:
                return 0;
        }
    }
}

#endif
