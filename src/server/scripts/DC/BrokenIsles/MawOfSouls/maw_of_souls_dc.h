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
 * Maw of Souls (map 1492): ids, places, the instance AI factory and the small helpers the files of this folder share.
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/MawofSouls/maw_of_souls.h, MawSkjalCrew.h). LegionCore is
 * GPL-2.0-or-later. Numbers of places, areas and spells are Legion's (7.3.5.26972).
 */

#ifndef DEF_MAW_OF_SOULS_DC_H
#define DEF_MAW_OF_SOULS_DC_H

#include "Creature.h"
#include "CreatureAIImpl.h"
#include "CreatureTextMgr.h"
#include "GameObject.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerMovementMgr.h"
#include "Position.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuras.h"
#include "WorldSession.h"
#include <vector>

namespace MawOfSouls
{
#define MOSScriptName "instance_maw_of_souls"
constexpr char const* DataHeader = "MOS";

uint32 const EncounterCount = 4;
uint32 const MapMawOfSouls = 1492;

enum MOSDataTypes
{
    // Encounters. Also the ObjectData types of the bosses. Skjal and his crew are no boss of Legion's journal, but the
    // way to Helya opens with his death, so he is saved like one.
    DATA_YMIRON                 = 0,
    DATA_HARBARON               = 1,
    DATA_HELYA                  = 2,
    DATA_SKJAL                  = 3,

    // Objects
    DATA_HORN                   = 10,
    DATA_HELYA_CHEST            = 11,
    DATA_HELYA_PORTAL           = 12,
    DATA_VALKYR                 = 13,           // the Val'kyr in chains beside Harbaron
    DATA_HATCH                  = 20,           // eleven of them, 20 to 30, in the order of HatchPos

    // SetData
    DATA_BLOW_HORN              = 40            // the Naglfar comes: everybody goes aboard
};

enum MOSPersistentData
{
    PERSISTENT_CREW             = 0,            // bits: who of Skjal's crew is dead, in the order of Crew
    PERSISTENT_HELYA_CHEST      = 1,            // the chest has been emptied
    PERSISTENT_COUNT            = 2
};

enum MOSCreatures
{
    // Ymiron
    NPC_YMIRON                  = 96756,
    NPC_RUNECARVER_INTRO        = 114712,       // the slaves he drains when the group comes
    NPC_RISEN_WARRIOR           = 98246,

    // Harbaron
    NPC_HARBARON                = 96754,
    NPC_COSMIC_SCYTHE           = 98989,
    NPC_SHACKLED_SERVITOR       = 98693,
    NPC_SOUL_FRAGMENT           = 98761,
    NPC_CAPTURED_VALKYR         = 104906,

    // Skjal and his crew
    NPC_SKJAL                   = 99307,
    NPC_HELARJAR_CHAMPION       = 97097,
    NPC_SEACURSED_SWIFTBLADE    = 98919,
    NPC_HELARJAR_MISTCALLER     = 99033,
    NPC_SEACURSED_MISTMENDER    = 97365,
    NPC_SEACURSED_SOULKEEPER    = 97200,
    NPC_SKELETAL_WARRIOR        = 98973,
    NPC_SKELETAL_SORCERER       = 99447,

    // Helya
    NPC_HELYA                   = 96759,
    NPC_DESTRUCTOR_TENTACLE     = 99801,
    NPC_GRASPING_TENTACLE_1     = 98363,
    NPC_GRASPING_TENTACLE_2     = 100354,
    NPC_GRASPING_TENTACLE_3     = 100360,
    NPC_GRASPING_TENTACLE_4     = 100362,
    NPC_PIERCING_TENTACLE       = 100188,
    NPC_SWIRLING_POOL           = 102306,

    // DC's own: an essence of Bane that lies in Ymiron's hall (Legion's area trigger 5016)
    NPC_ESSENCE_OF_BANE         = 6800001
};

enum MOSGameObjects
{
    GO_HORN                     = 247041,
    GO_HARBARON_DOOR            = 246888,
    GO_HARBARON_WALL            = 246947,
    GO_SKJAL_WALL               = 246435,
    GO_SKJAL_FOG_LEFT           = 265476,
    GO_SKJAL_FOG_RIGHT          = 265477,
    GO_HELYA_CHEST              = 246036,
    GO_HELYA_PORTAL             = 267034
};

enum MOSActions
{
    ACTION_TENTACLE_PULLED      = 1,            // Helya: somebody has attacked one of her tentacles
    ACTION_CRUMBLE              = 2             // a Risen Warrior falls apart when the next ones rise
};

enum MOSGuidTypes
{
    GUID_TORN_PLAYER            = 1,            // a Soul Fragment: whose soul it is
    GUID_TAINT_ENDED            = 2             // Helya: on whom her taint has just run out
};

// world_safe_locs of Legion: 5102, 5101, 5508 and 6889
Position const EntrancePos      = { 7184.29f, 7318.97f, 23.27f, 6.05f };
Position const HoldPos          = { 2930.76f, 874.25f, 515.16f, 4.77f };
Position const TopPos           = { 2933.00f, 675.41f, 553.51f, 1.57f };
Position const BowPos           = { 2933.00f, 916.50f, 512.70f, 1.55f };

// The hatches of Helya's deck. The first four, on the middle line, let the Destructor Tentacles through, the others the
// Piercing Tentacles, which leave a pool behind.
Position const HatchPos[] =
{
    { 2933.33f, 960.27f, 512.40f, 4.71f },
    { 2926.73f, 952.15f, 512.40f, 4.71f },
    { 2939.91f, 952.15f, 512.40f, 4.71f },
    { 2933.40f, 941.15f, 512.40f, 4.71f },
    { 2922.20f, 937.07f, 512.40f, 4.71f },
    { 2943.52f, 935.80f, 512.40f, 4.71f },
    { 2927.44f, 928.84f, 512.40f, 4.71f },
    { 2939.53f, 928.46f, 512.40f, 4.71f },
    { 2918.25f, 921.30f, 512.40f, 4.71f },
    { 2933.18f, 920.70f, 512.40f, 4.71f },
    { 2948.52f, 921.45f, 512.40f, 4.71f }
};

uint8 const HatchCount = 11;

// The cliffs of Helheim lie in the north west of the map, the Naglfar far away from them.
float const ShipMaxX = 5000.0f;

enum MOSRegions
{
    REGION_CLIFFS,
    REGION_SHIP,                                // the hold and the upper deck: one way through
    REGION_BOW                                  // Helya's deck: the way there is a leap down
};

template <class AI, class T>
inline AI* GetMOSAI(T* obj)
{
    return GetInstanceAI<AI>(obj, MOSScriptName);
}

#define RegisterMOSCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetMOSAI)

// True for a playerbot: it neither clicks what it has to click nor steps out of what it has to leave.
inline bool IsBot(Unit const* unit)
{
    Player const* player = unit->ToPlayer();
    return player && player->GetSession() && player->GetSession()->IsBot();
}

inline MOSRegions GetRegion(Position const* object)
{
    if (object->GetPositionX() > ShipMaxX)
        return REGION_CLIFFS;

    return object->GetPositionY() > 902.0f && object->GetPositionZ() < 530.0f ? REGION_BOW : REGION_SHIP;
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

// True while a living player who is no bot is on the map.
inline bool HasHuman(Map* map)
{
    for (Player* player : LivingPlayers(map))
        if (!IsBot(player))
            return true;

    return false;
}

// True while a living player stands within the distance of the place and not below the floor.
inline bool IsAnybodyNear(Map* map, Position const& center, float distance, float floor)
{
    for (Player* player : LivingPlayers(map))
        if (player->IsWithinDist2d(&center, distance) && player->GetPositionZ() > floor)
            return true;

    return false;
}

// Bots who are still on their way when a door shuts behind the group are taken in.
inline void PullBotsInside(Map* map, Position const& center, float insideRadius, Position const& place)
{
    for (Player* player : LivingPlayers(map))
        if (IsBot(player) && !player->GetMovementMgr().IsBeingTeleported()
            && !player->IsWithinDist2d(&center, insideRadius)
            && (GetRegion(player) == REGION_CLIFFS) == (GetRegion(&center) == REGION_CLIFFS))
            player->NearTeleportTo(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(),
                place.GetOrientation());
}

// Turns the unit on the client and on the server at once; cones and lines read the server's angle.
inline void FaceNow(Unit* unit, WorldObject const* target)
{
    float const angle = unit->GetAngle(target);
    unit->SetOrientation(angle);
    unit->SetFacingTo(angle);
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

// A player hurts himself with a spell of the boss: Legion's area triggers do it that way ("caster" is the target).
inline void HurtBySpell(Unit* player, uint32 spellId, ObjectGuid casterGuid)
{
    player->CastSpell(player, spellId, TRIGGERED_FULL_MASK, nullptr, nullptr, casterGuid);
}

// Keeps an aura on the target as long as somebody calls this at least every "time": Legion's "while inside the area".
inline void HoldAura(Unit* caster, Unit* target, uint32 spellId, Milliseconds time)
{
    Aura* aura = target->GetAura(spellId, caster->GetGUID());
    if (!aura)
        aura = caster->AddAura(spellId, target);

    if (aura)
    {
        aura->SetMaxDuration(int32(time.count()));
        aura->SetDuration(int32(time.count()));
    }
}

// A bot does not know the areas of these scripts: it is sent out of one, straight away from its middle.
inline void SendBotOut(Player* bot, Position const& center, float distance)
{
    if (!IsBot(bot) || bot->HasUnitState(UNIT_STATE_NOT_MOVE | UNIT_STATE_LOST_CONTROL | UNIT_STATE_CASTING))
        return;

    float const way = distance - bot->GetExactDist2d(&center);
    if (way <= 0.0f)
        return;

    float const angle = center.GetAngle(bot->GetPositionX(), bot->GetPositionY()) - bot->GetOrientation();
    bot->GetMotionMaster()->MovePoint(0, bot->GetFirstCollisionPosition(way, angle));
}

// The end of a fight that nobody dies in (Helya): out of combat for good.
inline void YieldFight(Creature* creature)
{
    creature->InterruptNonMeleeSpells(false);
    creature->RemoveAllAuras();
    creature->SetReactState(REACT_PASSIVE);
    creature->AttackStop();
    // The hit that made it give up counts as an attack once more after this, and so does what is still in the air. That
    // would hold the group in a fight that nobody ends.
    creature->SetIsCombatDisallowed(true);
    creature->CombatStop(true);
    creature->GetThreatMgr().ClearAllThreat();
    creature->GetThreatMgr().RemoveMeFromThreatLists();
    if (creature->IsAIEnabled)
        creature->AI()->EngagementOver();
    creature->GetMotionMaster()->Clear();
    creature->GetMotionMaster()->MoveIdle();
    creature->StopMoving();
    creature->SetImmuneToAll(true);
    creature->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
}

// A boss who gives up is beaten like a dead one: the same credit for the finder, the quests and DC's own systems.
inline void CreditYield(Creature* boss)
{
    boss->GetMap()->UpdateEncounterState(ENCOUNTER_CREDIT_KILL_CREATURE, boss->GetEntry(), boss);
    if (Player* victor = boss->GetLootRecipient())
        if (victor->IsInMap(boss))
            sScriptMgr->OnPlayerCreatureKill(victor, boss);

    // On heroic the group is bound to this copy, as by the death of a boss (Unit::Kill, instance-bind flag).
    if (InstanceMap* instanceMap = boss->GetMap()->ToInstanceMap())
        if (instanceMap->IsRaidOrHeroicDungeon())
            instanceMap->PermBindAllPlayers();
}
}

#endif // DEF_MAW_OF_SOULS_DC_H
