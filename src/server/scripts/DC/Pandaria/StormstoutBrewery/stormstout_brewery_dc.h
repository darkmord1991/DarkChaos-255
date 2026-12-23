/*
 * This file is part of the AzerothCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU Affero General Public License as published by the
 * Free Software Foundation; either version 3 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License for
 * more details.
 *
 * You should have received a copy of the GNU Affero General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

/*
 * Stormstout Brewery (map 961): ids, positions, the instance AI factory and the small helpers the five SSB files
 * share.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8 (src/server/scripts/Pandaria/StormstoutBrewery/stormstout_brewery.h
 * at 02665d9f). LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md. Normal mode only: the
 * challenge mode, scenario and achievement criteria of the source are not ported.
 *
 * DCPandariaSSB holds local equivalents of LoA-only core helpers (GetPositionWithDistInOrientation,
 * GetPlayerListInGrid, Creature::PrepareChanneledCast / RemoveChanneledCast). They are proposed for the shared
 * pandaria_script_helpers.h; until then they live here.
 */

#ifndef DEF_STORMSTOUT_BREWERY_DC_H
#define DEF_STORMSTOUT_BREWERY_DC_H

#include "Creature.h"
#include "CreatureAIImpl.h"
#include "Map.h"
#include "MoveSpline.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "Position.h"
#include <array>
#include <cmath>
#include <list>

namespace StormstoutBrewery
{
#define SSBScriptName "instance_stormstout_brewery"
constexpr char const* DataHeader = "SSB";

uint32 const EncounterCount = 3;
uint32 const MapStormstoutBrewery = 961;
uint32 const HozenToWakeOokOok = 40;            // LoA: the party ends after 40 hozen

enum SSBDataTypes
{
    // Encounters (instance_encounters 1676-1684). Also the ObjectData types of the three bosses.
    DATA_OOK_OOK                = 0,
    DATA_HOPTALLUS              = 1,
    DATA_YAN_ZHU                = 2,

    // GetData / SetData
    DATA_HOZEN_SLAIN            = 3,

    // Other objects the instance tracks (ObjectData)
    DATA_UNCLE_GAO              = 4,
    DATA_CHEN_YANZHU            = 5,
    DATA_NIBBLER                = 6,
    DATA_OOK_DOOR               = 7
};

// DoAction ids sent between the instance and the scripts. The values are LoA's.
enum SSBActions
{
    ACTION_OOK_WAKE_UP          = 0,    // instance -> Ook-Ook: the party is over, jump into the arena
    ACTION_PARTY_OVER           = 0,    // instance -> party animals: stop and leave the arena
    ACTION_PARTY_NO_MORE_AGGRO  = 1,    // party animal: no more pulls of the same entry
    ACTION_HOPTALLUS_PRE_EVENT  = 0,    // instance -> Hoptallus: a wave of hoplings and hoppers runs past
    ACTION_NIBBLER_START        = 0,    // Hoptallus -> Nibbler: eat through the carrot door
    ACTION_CHEN_INTRO           = 0     // at_stormstout_intro / Auntie -> Chen Stormstout
};

enum SSBPersistentData
{
    PERSIST_HOZEN_SLAIN         = 0,
    PERSIST_DATA_COUNT
};

enum SSBCreatures
{
    NPC_OOK_OOK                 = 56637,
    NPC_HOPTALLUS               = 56717,
    NPC_YAN_ZHU                 = 59479,
    NPC_UNCLE_GAO               = 59074,
    NPC_CHEN_YANZHU             = 64361,
    NPC_CHEN_STORMSTOUT         = 59704,
    NPC_AUNTIE_STORMSTOUT       = 59822,
    NPC_NIBBLER                 = 65392,
    NPC_ANCESTRAL_BREWMASTER    = 59075,

    // Ook-Ook
    NPC_HOZEN_HOLLERER          = 56783,
    NPC_ROLLING_BARREL          = 56682,
    NPC_HABANERO_BREW           = 56731,

    // Hoptallus. 59460 (a fifth hopling), 59426 (Hammer Bopper) and 59539 (hammer) have no template in DC: the
    // summon code skips an entry without one.
    NPC_EXPLOSIVE_HOPPER        = 56718,
    NPC_HAMMER_BOPPER           = 59426,
    NPC_HOPLING_1               = 59461,
    NPC_HOPLING_2               = 56631,
    NPC_HOPLING_3               = 59458,
    NPC_HOPLING_4               = 59459,
    NPC_HOPLING_5               = 59460,
    NPC_CARROT_BREATH_STALKER   = 59018,
    NPC_HOZEN_CLINGER           = 60276,

    // Yan-Zhu and his alementals
    NPC_BLOATED_ALEMENTAL       = 59518,
    NPC_STOUT_ALEMENTAL         = 59519,
    NPC_FIZZY_ALEMENTAL         = 59520,
    NPC_BUBBLING_ALEMENTAL      = 59521,
    NPC_YEASTY_ALEMENTAL        = 59494,
    NPC_SUDSY_ALEMENTAL         = 59522,
    NPC_WALL_OF_SUDS            = 59512,
    NPC_FIZZY_BUBBLE            = 59799,
    NPC_BUBBLE_SHIELD           = 65522,
    NPC_BLOATED_STALKER         = 59482,
    NPC_SUDS_TRIGGER            = 56748,
    NPC_CARBONATE_TRIGGER       = 56746,    // no template in DC

    // The hozen that count for Ook-Ook
    NPC_HOZEN_PARTY_ANIMAL      = 59684,
    NPC_HOZEN_PARTY_ANIMAL_2    = 57097,
    NPC_HOZEN_PARTY_ANIMAL_3    = 56927,
    NPC_DRUNKEN_HOZEN_BRAWLER   = 56862,
    NPC_SLEEPY_HOZEN_BRAWLER    = 56863,
    NPC_INFLAMED_HOZEN_BRAWLER  = 56924,
    NPC_SODDEN_HOZEN_BRAWLER    = 59605,
    NPC_HOZEN_BOUNCER           = 56849,

    // Triggers
    NPC_PURPOSE_BUNNY_FLYING    = 54020,
    NPC_PURPOSE_BUNNY_GROUND    = 59394,
    NPC_BARREL_TOSS_BUNNY       = 45979     // General Purpose Bunny JMF
};

enum SSBGlobalSpells
{
    // Yan-Zhu's brews (DUMMY auras): one of each pair decides his abilities and Uncle Gao's adds
    SPELL_BLOATING_BREW         = 114929,
    SPELL_BLACKOUT_BREW         = 114930,
    SPELL_BUBBLING_BREW         = 114931,
    SPELL_YEASTY_BREW           = 114932,
    SPELL_SUDSY_BREW            = 114933,
    SPELL_FIZZY_BREW            = 114934,

    SPELL_GUSHING_BREW          = 114379,
    SPELL_LOOT_SPARKLES         = 128571,
    SPELL_BANANA_BAR            = 107297,   // MoP alternate power; a DUMMY aura in DC (its charges carry the count)
    SPELL_SPICY_EXPLOSION       = 107205,
    SPELL_CARROT_DOOR           = 116005,
    SPELL_FIERY_ILLUSION        = 107175,
    SPELL_AQUATIC_ILLUSION      = 107044,

    // Hozen party
    SPELL_HOZEN_PIRATE_HAT      = 115762,
    SPELL_HOZEN_HAT             = 118916,
    SPELL_HOZU_HAT_1            = 106655,
    SPELL_HOZU_HAT_2            = 127852,
    SPELL_HOZU_HAT_3            = 127853,
    SPELL_HOZU_HAT_4            = 127854,
    SPELL_FIREWORK_1            = 124556,
    SPELL_FIREWORK_2            = 126169,
    SPELL_FIREWORK_3            = 128313,
    SPELL_FIREWORK_4            = 128314,
    SPELL_FIREWORK_5            = 128316,
    SPELL_FIREWORK_6            = 128317,
    SPELL_FIREWORK_7            = 128318
};

enum SSBGameObjects
{
    GO_CARROT_DOOR              = 211126,   // LoA GO_INVIS_DOOR
    GO_OOK_DOOR                 = 211127,   // Barrel Door, summoned by the instance
    GO_OOK_EXIT_DOOR            = 211132,
    GO_HOPTALLUS_ENTRANCE       = 211133,
    GO_SHAKING_KEG              = 211138,
    GO_YANZHU_ENTRANCE          = 211136
};

std::array<uint32, 6> const HozenHats =
{
    SPELL_HOZEN_PIRATE_HAT, SPELL_HOZEN_HAT, SPELL_HOZU_HAT_1, SPELL_HOZU_HAT_2, SPELL_HOZU_HAT_3, SPELL_HOZU_HAT_4
};

std::array<uint32, 7> const HozenFireworks =
{
    SPELL_FIREWORK_1, SPELL_FIREWORK_2, SPELL_FIREWORK_3, SPELL_FIREWORK_4, SPELL_FIREWORK_5, SPELL_FIREWORK_6,
    SPELL_FIREWORK_7
};

Position const BubblingAlementalPath[4] =
{
    { -701.38f, 1176.61f, 139.64f, 6.21f },
    { -689.12f, 1161.46f, 139.64f, 5.39f },
    { -706.69f, 1152.15f, 139.64f, 2.49f },
    { -712.64f, 1169.57f, 139.64f, 1.77f }
};

Position const HoplingPath[11] =
{
    { -704.30f, 1262.68f, 162.78f, 1.42f },
    { -702.49f, 1283.33f, 163.23f, 1.84f },
    { -712.32f, 1315.72f, 162.63f, 1.86f },
    { -771.25f, 1303.55f, 162.78f, 3.42f },
    { -766.27f, 1267.88f, 163.23f, 4.87f },
    { -762.14f, 1247.95f, 162.75f, 4.91f },
    { -773.15f, 1244.15f, 162.79f, 3.39f },
    { -787.02f, 1240.43f, 154.75f, 3.41f },
    { -800.84f, 1246.85f, 154.76f, 2.47f },
    { -804.38f, 1261.61f, 146.71f, 1.80f },
    { -810.98f, 1274.13f, 146.66f, 2.14f }
};

template <class AI, class T>
inline AI* GetSSBAI(T* obj)
{
    return GetInstanceAI<AI>(obj, SSBScriptName);
}

#define RegisterSSBCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetSSBAI)
}

namespace DCPandariaSSB
{
// LoA's GetPositionWithDistInOrientation: the point dist yards from the object along the given orientation.
inline void GetPositionWithDistInOrientation(WorldObject const* object, float dist, float orientation, float& x,
    float& y)
{
    x = object->GetPositionX() + dist * std::cos(orientation);
    y = object->GetPositionY() + dist * std::sin(orientation);
}

// LoA's GetPlayerListInGrid: the players of the map within range of center. The map's player list is walked, not
// the grid, so nothing is loaded and the list is short.
inline void GetPlayersInRange(WorldObject const* center, std::list<Player*>& players, float range)
{
    for (auto const& ref : center->GetMap()->GetPlayers())
        if (Player* player = ref.GetSource())
            if (player->IsInWorld() && center->IsWithinDist(player, range))
                players.push_back(player);
}

// True while the unit moves: a player's own movement or a spline the server drives (bots, charges, knockbacks).
inline bool IsUnitMoving(Unit const* unit)
{
    return unit->isMoving() || !unit->movespline->Finalized() || unit->HasUnitMovementFlag(MOVEMENTFLAG_FALLING);
}

// LoA's Creature::PrepareChanneledCast: stop attacking, face the given angle and channel spellId on itself.
// AttackStop leaves no victim to turn to; the channel's aura script (spell_ground_pound) holds the facing.
inline void PrepareChanneledCast(Creature* creature, float facing, uint32 spellId)
{
    creature->AttackStop();
    creature->SetReactState(REACT_PASSIVE);
    creature->SetOrientation(facing);
    creature->SetFacingTo(facing);

    if (spellId)
        creature->CastSpell(creature, spellId, false);
}

// LoA's Creature::RemoveChanneledCast: back to the fight, on the given target or else the nearest player.
inline void RemoveChanneledCast(Creature* creature, ObjectGuid targetGuid)
{
    creature->SetReactState(REACT_AGGRESSIVE);

    if (!creature->IsAIEnabled || !creature->IsInCombat())
        return;

    Unit* target = ObjectAccessor::GetUnit(*creature, targetGuid);
    if (!target || !target->IsAlive() || !creature->IsValidAttackTarget(target))
        target = creature->SelectNearestPlayer(100.0f);

    if (target)
        creature->AI()->AttackStart(target);
}

// LoA held a creature's facing through a channel with UNIT_STATE_CANNOT_TURN. In AC that state is a mask that
// includes the stun, fear and confuse bits, so the channel scripts use DisableRotate, as AC's own channel scripts do.
inline void HoldFacing(Unit* unit, bool apply)
{
    unit->DisableRotate(apply);
}
}

#endif // DEF_STORMSTOUT_BREWERY_DC_H
