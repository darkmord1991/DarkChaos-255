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
 * Court of Stars (map 1571): ids, the instance AI factory and the small helpers the files share.
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/CourtofStars/). LegionCore is GPL-2.0-or-later.
 */

#ifndef DEF_COURT_OF_STARS_DC_H
#define DEF_COURT_OF_STARS_DC_H

#include "Creature.h"
#include "CreatureAIImpl.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "MoveSplineInitArgs.h"
#include "Player.h"
#include "PlayerMovementMgr.h"
#include "Position.h"
#include "SpellInfo.h"
#include "WorldSession.h"
#include <algorithm>
#include <cmath>
#include <iterator>
#include <vector>

namespace CourtOfStars
{
#define COSScriptName "instance_court_of_stars"
constexpr char const* DataHeader = "COS";

uint32 const EncounterCount = 4;
uint32 const MapCourtOfStars = 1571;

enum COSDataTypes
{
    // Encounters: the first three are DungeonEncounter bits, the spy is the instance's own
    DATA_GERDO                  = 0,    // also the ObjectData type of the boss
    DATA_TALIXAE                = 1,    // also the ObjectData type of the boss
    DATA_MELANDRUS              = 2,    // also the ObjectData type of the boss
    DATA_SPY                    = 3,

    // Creatures
    DATA_IMACUTYA               = 10,
    DATA_BAALGAR                = 11,
    DATA_JAZSHARIU              = 12,
    DATA_LYLETH                 = 13,
    DATA_FLASK                  = 14,

    // SetData
    DATA_BEACONS_CALL           = 20,   // Gerdo's signal: every beacon that still works brings a guard

    // GetData
    DATA_SPY_PLACE              = 30,   // which of the SpyPlaces the spy stands at
    DATA_COSTUME_FIRST          = 40    // 40 to 55: the costume of the guest at each of the SpyPlaces
};

enum COSPersistentData
{
    PERSISTENT_SPY_SEED         = 0,    // decides who the spy is and who wears what
    PERSISTENT_BEACONS          = 1,    // one bit per beacon that has been put out
    PERSISTENT_GUARDS_SENT      = 2,    // how many of Talixae's guards have been sent away
    PERSISTENT_GUARD_POSTS      = 3,    // where they went, four bits each
    PERSISTENT_FLASK_POISONED   = 4,
    PERSISTENT_MELANDRUS_INTRO  = 5,
    PERSISTENT_DATA_COUNT       = 6
};

enum COSActions
{
    ACTION_GO_TO_POST           = 10,   // a guard: 10 to 15, the post is ten lower
    ACTION_REVEAL               = 20    // the spy: found out
};

enum COSCreatures
{
    // Patrol Captain Gerdo
    NPC_GERDO                   = 104215,
    NPC_VIGILANT_DUSKWATCH      = 104918,
    NPC_STREETSWEEPER           = 110403,
    NPC_ARCANE_BEACON           = 104245,
    NPC_DUSKWATCH_SENTRY        = 104251,
    NPC_FLASK                   = 105117,

    // Talixae Flamewreath
    NPC_TALIXAE                 = 104217,
    NPC_JAZSHARIU               = 104273,
    NPC_BAALGAR                 = 104274,
    NPC_IMACUTYA                = 104275,
    NPC_FELBOUND_ENFORCER       = 104278,
    NPC_FELFIRE_IMP             = 112668,

    // Advisor Melandrus
    NPC_MELANDRUS               = 104218,
    NPC_IMAGE_OF_MELANDRUS      = 105754,
    NPC_ENVELOPING_WINDS        = 112687,
    NPC_ELISANDE                = 110443,

    // The party
    NPC_LYLETH                  = 106468,
    NPC_SUSPICIOUS_NOBLE        = 107435,
    NPC_RUMORMONGER             = 107486,
    NPC_GERENTH_THE_VILE        = 108151,

    // Things that help
    NPC_GUARDIAN_CONSTRUCT      = 104270,
    NPC_POWER_CONDUIT           = 105157,
    NPC_FEL_ORB                 = 105160,
    NPC_DISCARDED_JUNK          = 105215,
    NPC_REFRESHMENTS            = 105249,
    NPC_MAGICAL_LANTERN         = 106024,
    NPC_WATERLOGGED_SCROLL      = 106110,
    NPC_WOUNDED_CIVILIAN        = 106112,
    NPC_STATUE                  = 106113,

    // The canal
    NPC_NIGHTBORNE_BOAT         = 107141,

    NPC_SURAMAR_CITIZEN         = 104694
};

enum COSGameObjects
{
    GO_MANOR_DOOR               = 251847,
    GO_SKYWARD_TERRACE_DOOR     = 251848,
    GO_WAYPOINT_DOOR            = 251849
};

enum COSSharedSpells
{
    SPELL_MASQUERADE            = 213213,
    SPELL_ARCANE_LOCKDOWN       = 207278,
    SPELL_BEACON_DISABLED       = 210257
};

// Where Talixae's guards look for the noise. The first three are the Enforcers', then the statue's and the civilian's.
Position const GuardPosts[] =
{
    { 1133.87f, 3278.71f, 20.10f, 4.60f },
    { 1156.15f, 3327.12f, 20.90f, 0.60f },
    { 1053.71f, 3357.99f, 19.84f, 2.30f },
    { 1060.40f, 3377.20f, 19.92f, 5.60f },
    { 1053.60f, 3408.50f, 19.92f, 2.40f }
};

// The sixteen guests who may be the spy: three rooms and the terrace above the hall.
Position const SpyPlaces[] =
{
    { 947.34f, 3199.68f, 22.66f }, { 950.41f, 3203.11f, 22.66f }, { 945.25f, 3202.02f, 22.66f },
    { 947.09f, 3204.84f, 22.66f }, { 974.50f, 3169.76f, 22.66f }, { 977.28f, 3169.00f, 22.66f },
    { 968.30f, 3166.59f, 22.66f }, { 971.99f, 3168.02f, 22.66f }, { 933.97f, 3169.99f, 49.66f },
    { 931.00f, 3169.21f, 49.65f }, { 929.47f, 3171.40f, 49.67f }, { 932.81f, 3172.71f, 49.67f },
    { 940.58f, 3147.04f, 52.33f }, { 939.06f, 3144.71f, 52.33f }, { 936.65f, 3146.40f, 52.33f },
    { 938.46f, 3149.06f, 52.33f }
};

uint32 const SpyPlaceCount = uint32(std::size(SpyPlaces));

Position const BeaconPlaces[] =
{
    { 1174.75f, 3557.61f, 19.84f }, { 1121.67f, 3479.85f, 19.97f }, { 1272.98f, 3513.68f, 20.81f },
    { 1303.77f, 3586.33f, 20.11f }, { 1358.96f, 3566.57f, 20.87f }
};

uint32 const PostOfStatue = 3;
uint32 const PostOfCivilian = 4;

// The great hall of the Jeweled Estate behind the Manor Door; the check covers its entrance.
Position const HallEntrance = { 1023.63f, 3247.86f, 25.10f, 3.93f };
Position const HallCenter   = { 960.00f, 3180.00f, 22.60f, 0.78f };
// In front of the Manor Door, beside Ly'leth.
Position const EstateGate   = { 1056.00f, 3292.00f, 24.10f, 3.93f };

template <class AI, class T>
inline AI* GetCOSAI(T* obj)
{
    return GetInstanceAI<AI>(obj, COSScriptName);
}

#define RegisterCOSCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetCOSAI)

// True for a playerbot: it neither clicks what it has to click nor jumps when it should.
inline bool IsBot(Unit const* unit)
{
    Player const* player = unit ? unit->ToPlayer() : nullptr;
    return player && player->GetSession() && player->GetSession()->IsBot();
}

inline bool CanFight(Player const* player)
{
    return player && player->IsAlive() && !player->IsGameMaster() && !player->GetMovementMgr().IsBeingTeleported();
}

// Which of the places a creature was put at; the number of places when it is none of them.
template <std::size_t N>
inline uint32 FindPlace(Position const (&places)[N], Creature const* creature)
{
    Position const home = creature->GetHomePosition();
    uint32 place = 0;
    while (place < N && home.GetExactDist2dSq(&places[place]) > 1.0f)
        ++place;

    return place;
}

// The living players of the map who are no game masters. A copy: a teleport or a death may change the map's list.
inline std::vector<Player*> GetFighters(Map* map)
{
    std::vector<Player*> players;
    for (auto const& ref : map->GetPlayers())
        if (Player* player = ref.GetSource())
            if (CanFight(player))
                players.push_back(player);

    return players;
}

inline std::vector<Player*> GetFighters(Map* map, Position const& center, float radius, float height = 15.0f)
{
    std::vector<Player*> players = GetFighters(map);
    std::erase_if(players, [&](Player* player)
    {
        return !player->IsWithinDist2d(&center, radius)
            || std::fabs(player->GetPositionZ() - center.GetPositionZ()) > height;
    });
    return players;
}

// True while a player who is no bot is on the map, alive or not.
inline bool HasHuman(Map* map)
{
    for (auto const& ref : map->GetPlayers())
        if (Player* player = ref.GetSource())
            if (!IsBot(player))
                return true;

    return false;
}

// Everybody a little apart from the others.
inline void MovePlayers(std::vector<Player*> const& players, Position const& to)
{
    uint8 count = 0;
    for (Player* player : players)
    {
        float const angle = float(count) * 1.2566f;
        float const distance = count ? 1.5f : 0.0f;
        ++count;
        player->NearTeleportTo(to.GetPositionX() + distance * std::cos(angle),
            to.GetPositionY() + distance * std::sin(angle), to.GetPositionZ() + 0.3f, to.GetOrientation());
    }
}

// Turns the unit on the client and on the server at once; cones and front destinations read the server's angle.
inline void FaceNow(Unit* unit, float angle)
{
    unit->SetOrientation(angle);
    unit->SetFacingTo(angle);
}

inline void FaceNow(Unit* unit, WorldObject const* target)
{
    FaceNow(unit, unit->GetAngle(target));
}

// A cast straight ahead (cone, beam): the creature turns to its aim once and keeps the direction until the cast is
// over. UpdateVictim would turn it with its victim on the server, so the state holds its direction; UpdateAI has to ask
// IsRunning in every fight, this is where the state ends.
class AimedCast
{
public:
    bool Start(Creature* caster, WorldObject const* target, uint32 spellId)
    {
        FaceNow(caster, target);
        caster->SetTarget();
        _running = caster->CastSpell(caster, spellId, false) == SPELL_CAST_OK;
        if (_running)
            caster->AddUnitState(UNIT_STATE_ROTATING);
        else
            Release(caster);

        return _running;
    }

    bool IsRunning(Creature* caster)
    {
        if (_running && !caster->HasUnitState(UNIT_STATE_CASTING))
        {
            _running = false;
            caster->ClearUnitState(UNIT_STATE_ROTATING);
            Release(caster);
        }

        return _running;
    }

    void Stop(Creature* caster)
    {
        if (!_running)
            return;

        _running = false;
        caster->ClearUnitState(UNIT_STATE_ROTATING);
    }

private:
    static void Release(Creature* caster)
    {
        if (Unit* victim = caster->GetVictim())
            caster->SetTarget(victim->GetGUID());
    }

    bool _running = false;
};

// Bots do not step out of a cone or a circle: a spell a player walks out of takes at most a part of a bot's health.
inline void SpareBot(Unit const* victim, uint32& damage, DamageEffectType type, uint32 maxHealthPct = 25)
{
    if (type != DIRECT_DAMAGE && IsBot(victim))
        damage = std::min<uint32>(damage, victim->CountPctFromMaxHealth(maxHealthPct));
}

// DoAction of a creature, if it is there and has its AI.
inline void SendAction(Creature* creature, int32 action)
{
    if (creature && creature->IsAlive() && creature->IsAIEnabled)
        creature->AI()->DoAction(action);
}

// Bosses are neither pushed nor pulled away.
inline void MakeSteadfast(Creature* creature)
{
    creature->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_KNOCK_BACK, true);
    creature->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_KNOCK_BACK_DEST, true);
    creature->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_PULL_TOWARDS, true);
    creature->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_PULL_TOWARDS_DEST, true);
}

// Sends the creature along the points. The spline wants its own position as the first point.
// Nothing tells the AI about the end: ask IsFollowingPoints.
inline void FollowPoints(Creature* creature, std::vector<Position> const& points, ForcedMovement forcedMovement)
{
    Movement::PointsArray path;
    path.reserve(points.size() + 1);
    path.emplace_back(creature->GetPositionX(), creature->GetPositionY(), creature->GetPositionZ());
    for (Position const& point : points)
        path.emplace_back(point.GetPositionX(), point.GetPositionY(), point.GetPositionZ());

    creature->GetMotionMaster()->MoveSplinePath(&path, forcedMovement);
}

inline bool IsFollowingPoints(Creature* creature)
{
    return creature->GetMotionMaster()->GetCurrentMovementGeneratorType() == ESCORT_MOTION_TYPE;
}
}

#endif // DEF_COURT_OF_STARS_DC_H
