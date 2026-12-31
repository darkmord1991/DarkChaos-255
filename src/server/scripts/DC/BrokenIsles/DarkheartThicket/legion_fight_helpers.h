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
 * Broken Isles five-mans: small helpers that Darkheart Thicket and Black Rook Hold share. Nothing here belongs to one
 * boss.
 */

#ifndef DEF_BROKENISLES_FIGHT_HELPERS_H
#define DEF_BROKENISLES_FIGHT_HELPERS_H

#include "Creature.h"
#include "CreatureAI.h"
#include "CreatureTextMgr.h"
#include "InstanceScript.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerMovementMgr.h"
#include "Position.h"
#include "WorldSession.h"
#include <cmath>
#include <initializer_list>
#include <vector>

namespace DCLegionFight
{
// True for a playerbot: it neither clicks what it has to click nor walks through a scene it has not been told about.
inline bool IsBot(Unit const* unit)
{
    Player const* player = unit->ToPlayer();
    return player && player->GetSession() && player->GetSession()->IsBot();
}

inline bool IsMythic(Unit const* unit)
{
    return unit->GetMap()->GetDifficulty() == DUNGEON_DIFFICULTY_EPIC;
}

// The living players of the map who are not game masters. A copy: a teleport or a death may change the map's list.
inline std::vector<Player*> LivingPlayers(Map* map)
{
    std::vector<Player*> players;
    for (auto const& ref : map->GetPlayers())
        if (Player* player = ref.GetSource())
            if (player->IsAlive() && !player->IsGameMaster())
                players.push_back(player);

    return players;
}

inline std::vector<Player*> LivingPlayersNear(WorldObject const* center, float radius)
{
    std::vector<Player*> players = LivingPlayers(center->GetMap());
    std::erase_if(players, [center, radius](Player* player) { return player->GetExactDist(center) > radius; });
    return players;
}

// Who stands in the strip ahead of the unit. A charge of the newer client carries an area trigger that hits them.
inline std::vector<Player*> PlayersAhead(Unit const* unit, float length, float halfWidth)
{
    float const cosine = std::cos(unit->GetOrientation());
    float const sine = std::sin(unit->GetOrientation());
    std::vector<Player*> players = LivingPlayers(unit->GetMap());
    std::erase_if(players, [=](Player* player)
    {
        float const x = player->GetPositionX() - unit->GetPositionX();
        float const y = player->GetPositionY() - unit->GetPositionY();
        float const along = x * cosine + y * sine;
        return along < -1.0f || along > length || std::fabs(y * cosine - x * sine) > halfWidth
            || std::fabs(player->GetPositionZ() - unit->GetPositionZ()) > 10.0f;
    });
    return players;
}

// Turns the unit on the client and on the server at once; cones and charges read the server's angle.
inline void FaceNow(Unit* unit, WorldObject const* target)
{
    float const angle = unit->GetAngle(target);
    unit->SetOrientation(angle);
    unit->SetFacingTo(angle);
}

// Bots who are still on their way when the doors shut behind the group are set down beside the boss's room.
inline void GatherBots(Map* map, Position const& center, float radius, float height, Position const& place)
{
    for (Player* player : LivingPlayers(map))
        if (IsBot(player) && !player->GetMovementMgr().IsBeingTeleported() && (!player->IsWithinDist2d(&center, radius)
            || std::fabs(player->GetPositionZ() - center.GetPositionZ()) > height))
            player->NearTeleportTo(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(),
                place.GetOrientation());
}

inline void RemoveAurasFromPlayers(InstanceScript* instance, std::initializer_list<uint32> spells)
{
    if (instance)
        for (uint32 spellId : spells)
            instance->DoRemoveAurasDueToSpellOnPlayers(spellId);
}

// Talk() only when the speaker has a line in that group.
inline void SayIfText(Creature* speaker, uint8 group, WorldObject const* target = nullptr, Milliseconds delay = 0ms)
{
    if (!speaker || !speaker->IsAIEnabled)
        return;

    if (sCreatureTextMgr->GetLocalizedChatString(speaker->GetEntry(), GENDER_MALE, group, 0, DEFAULT_LOCALE).empty())
        return;

    speaker->AI()->Talk(group, target, delay);
}

inline void SendAction(Creature* creature, int32 action)
{
    if (creature && creature->IsAlive() && creature->IsAIEnabled)
        creature->AI()->DoAction(action);
}

// Nobody can fight it and it fights nobody, until the script says otherwise.
inline void SetOutOfReach(Creature* creature, bool apply)
{
    creature->SetImmuneToAll(apply);
    creature->SetReactState(apply ? REACT_PASSIVE : REACT_AGGRESSIVE);
    if (apply)
        creature->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
    else
        creature->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
}

// The same for a helper that hurts players from there: who is immune to players cannot hit them either
// (Unit::_IsValidAttackTarget), so it is only not to be chosen or attacked.
inline void SetUntouchable(Creature* creature)
{
    creature->SetImmuneToAll(false);
    creature->SetReactState(REACT_PASSIVE);
    creature->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
    creature->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
}
}

#endif // DEF_BROKENISLES_FIGHT_HELPERS_H
