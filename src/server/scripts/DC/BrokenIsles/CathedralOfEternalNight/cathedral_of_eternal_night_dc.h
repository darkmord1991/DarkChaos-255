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
 * Cathedral of Eternal Night (map 1677): ids, the instance AI factory and the small helpers the seven files share.
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/CathedralEternalNight/ at d107da614).
 * DCCathedral holds what 3.3.5 or our playerbots need besides.
 */

#ifndef DEF_CATHEDRAL_OF_ETERNAL_NIGHT_DC_H
#define DEF_CATHEDRAL_OF_ETERNAL_NIGHT_DC_H

#include "Creature.h"
#include "CreatureAIImpl.h"
#include "GameObject.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "MoveSplineInitArgs.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "Position.h"
#include "WorldSession.h"
#include <vector>

namespace CathedralOfEternalNight
{
#define CENScriptName "instance_cathedral_of_eternal_night"
constexpr char const* DataHeader = "CEN";

uint32 const EncounterCount = 4;
uint32 const MapCathedralOfEternalNight = 1677;

enum CENDataTypes
{
    // Encounters (instance_encounters 2055, 2057, 2053, 2039). Also the ObjectData types of the four bosses.
    DATA_AGRONOX                = 0,
    DATA_THRASHBITE             = 1,
    DATA_DOMATRAX               = 2,
    DATA_MEPHISTROTH            = 3,

    // SetData
    DATA_NALASHA                = 4,            // an EncounterState: her two barriers
    DATA_START_DOMATRAX         = 5,            // somebody took the Aegis
    DATA_DOMATRAX_GONE          = 6,            // he gave up: the Aegis waits again
    DATA_ILLIDAN_OVERHEAD       = 7,            // 1 = Illidan fights in the sky above Mephistroth

    // GetData
    DATA_THRASHBITE_READY       = 8,
    DATA_MEPHISTROTH_READY      = 9,

    // Creatures
    DATA_AEGIS_OF_DOMATRAX      = 10,
    DATA_AEGIS_OF_MEPHISTROTH   = 11,

    // Gameobjects
    DATA_BARRIER_WEST           = 20,
    DATA_BARRIER_EAST           = 21,
    DATA_LAST_AEGIS             = 22
};

enum CENPersistentData
{
    PERSISTENT_ENTRANCE         = 0,            // the scene behind the entrance is over
    PERSISTENT_GAZERAX          = 1,            // Gazerax is dead, Thrashbite is there
    PERSISTENT_NALASHA          = 2,
    PERSISTENT_DREADWINGS       = 3,            // the four Dreadwings before Mephistroth are dead

    PERSISTENT_COUNT
};

enum CENCreatures
{
    // Agronox
    NPC_AGRONOX                 = 117193,
    NPC_FULMINATING_LASHER      = 119169,
    NPC_CHOKING_VINES           = 120014,
    NPC_SUCCULENT_LASHER        = 119144,

    // Thrashbite the Scornful
    NPC_THRASHBITE              = 117194,
    NPC_GAZERAX                 = 118723,
    NPC_CUDGEL                  = 121710,
    NPC_BOOK_FICTION            = 121384,
    NPC_BOOK_SATIRE             = 121364,
    NPC_BOOK_BIOGRAPHY          = 121392,

    // Domatrax
    NPC_DOMATRAX                = 118804,
    NPC_AEGIS_OF_DOMATRAX       = 118884,
    NPC_FEL_PORTAL              = 118834,
    NPC_PORTAL_IMP              = 118801,
    NPC_PORTAL_FELGUARD         = 119157,
    NPC_PORTAL_SHIVARRA         = 118802,
    NPC_PORTAL_OVERFIEND        = 121167,

    // Mephistroth
    NPC_MEPHISTROTH             = 116944,
    NPC_AEGIS_OF_MEPHISTROTH    = 118418,
    NPC_DREADWING_GUARD         = 120405,
    NPC_FEL_SPIKE               = 117124,
    NPC_SHADOW_OF_MEPHISTROTH   = 117590,
    NPC_ILLIDAN_FIGHT           = 117855,
    NPC_ILLIDAN_OVERHEAD        = 121982,
    NPC_SHADOW_BLAST            = 121102,       // an invisible helper: the orb a Shadow sends at Illidan

    // Scenes
    NPC_MEPHISTROTH_ENTRANCE    = 120793,
    NPC_ILLIDAN                 = 120792,
    NPC_MAIEV                   = 119147,
    NPC_MAIEV_LIBRARY           = 120312,
    NPC_KHADGAR_IMAGE           = 118797,
    NPC_AEGWYNN                 = 121234,
    NPC_AEGIS_AFTERWARDS        = 119146,
    NPC_FELGUARD_ENTRANCE       = 119952,
    NPC_WRATHGUARD_ENTRANCE     = 120550,
    NPC_SOLDIER                 = 119768,
    NPC_DREADWING_HUNTER        = 119930,

    // Trash
    NPC_NALASHA                 = 118705,
    NPC_WEB_SPIDER              = 120016,
    NPC_FELBLAZE_ORB            = 120110,
    NPC_HELBLAZE_IMP            = 118717,
    NPC_HELBLAZE_IMP_LIBRARY    = 120371,
    NPC_WYRMTONGUE_SCAVENGER    = 118719
};

enum CENGameObjects
{
    GO_AGRONOX_DOOR             = 269221,       // garden: the way to the stairs
    GO_THRASHBITE_ENTRANCE      = 268709,
    GO_THRASHBITE_EXIT          = 268710,
    GO_SUMMIT_ENTRANCE          = 268680,       // Domatrax and Mephistroth
    GO_NALASHA_BARRIER_WEST     = 269121,
    GO_NALASHA_BARRIER_EAST     = 269122,
    GO_LAST_AEGIS               = 269173,

    GO_BOOKCASE_FIRST           = 268372,       // four in a row
    GO_BOOKCASE_LAST            = 268375
};

enum CENActions
{
    ACTION_APPEAR               = 1,            // a boss steps out of nowhere
    ACTION_AEGIS_TAKEN          = 2,
    ACTION_AEGIS_WAITS          = 3,
    ACTION_AEGIS_PROTECTS       = 4,            // Domatrax fights
    ACTION_AEGIS_CLEAVED        = 5,            // his cleave hit it
    ACTION_AEGIS_STOLEN         = 6             // Domatrax is dead
};

// The middle of the round place on top of the tower; Domatrax and Mephistroth are fought here.
Position const SummitCenter = { -541.9f, 2526.3f, 533.94f, 0.0f };
float const SummitRadius = 45.0f;

template <class AI, class T>
inline AI* GetCENAI(T* obj)
{
    return GetInstanceAI<AI>(obj, CENScriptName);
}

#define RegisterCENCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetCENAI)
}

namespace DCCathedral
{
// True for a playerbot: it neither clicks what it has to click nor runs where it should.
inline bool IsBot(Unit const* unit)
{
    Player const* player = unit->ToPlayer();
    return player && player->GetSession() && player->GetSession()->IsBot();
}

inline bool IsFighter(Player const* player)
{
    return player && player->IsAlive() && !player->IsGameMaster();
}

// True while a living player who is neither a bot nor a game master is on the map.
inline bool HasHuman(Map* map)
{
    for (auto const& ref : map->GetPlayers())
        if (Player* player = ref.GetSource())
            if (IsFighter(player) && !IsBot(player))
                return true;

    return false;
}

// True while nobody is left who could go on: every player around the place is dead, a game master or gone.
inline bool IsWipe(Map* map, Position const& center, float radius)
{
    for (auto const& ref : map->GetPlayers())
        if (IsFighter(ref.GetSource()) && ref.GetSource()->IsWithinDist2d(&center, radius))
            return false;

    return true;
}

// Turns the unit on the client and on the server at once; cones and front destinations read the server's angle.
inline void FaceNow(Unit* unit, WorldObject const* target)
{
    float const angle = unit->GetAngle(target);
    unit->SetOrientation(angle);
    unit->SetFacingTo(angle);
}

// DoAction of a creature, if it is there and has its AI.
inline void SendAction(Creature* creature, int32 action)
{
    if (creature && creature->IsAlive() && creature->IsAIEnabled)
        creature->AI()->DoAction(action);
}

// Takes a creature out of the game without despawning it, and brings it back.
inline void Conceal(Creature* creature)
{
    creature->SetReactState(REACT_PASSIVE);
    creature->SetImmuneToAll(true);
    creature->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
    creature->SetVisible(false);
}

inline void Reveal(Creature* creature)
{
    creature->SetVisible(true);
    creature->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
    creature->SetImmuneToAll(false);
    creature->SetReactState(REACT_AGGRESSIVE);
}

// Sends the creature along the points. The spline wants its own position as the first point.
inline void FollowPoints(Creature* creature, std::vector<Position> const& points, ForcedMovement forcedMovement,
    float offsetX = 0.0f, float offsetY = 0.0f)
{
    Movement::PointsArray path;
    path.reserve(points.size() + 1);
    path.emplace_back(creature->GetPositionX(), creature->GetPositionY(), creature->GetPositionZ());
    for (Position const& point : points)
        path.emplace_back(point.GetPositionX() + offsetX, point.GetPositionY() + offsetY, point.GetPositionZ());

    creature->GetMotionMaster()->MoveSplinePath(&path, forcedMovement);
}
}

#endif // DEF_CATHEDRAL_OF_ETERNAL_NIGHT_DC_H
