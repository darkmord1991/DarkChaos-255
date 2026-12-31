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
 * Halls of Valor (map 1477): ids, places, the instance AI factory and the small helpers the files of this folder share.
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/HallsofValor/halls_of_valor.h). LegionCore is
 * GPL-2.0-or-later. Numbers of places, areas and spells are Legion's (7.3.5.26972).
 */

#ifndef DEF_HALLS_OF_VALOR_DC_H
#define DEF_HALLS_OF_VALOR_DC_H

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

namespace HallsOfValor
{
#define HOVScriptName "instance_halls_of_valor"
constexpr char const* DataHeader = "HOV";

uint32 const EncounterCount = 5;
uint32 const MapHallsOfValor = 1477;

enum HOVDataTypes
{
    // Encounters. Also the ObjectData types of the five bosses.
    DATA_HYMDALL                = 0,
    DATA_HYRJA                  = 1,
    DATA_FENRYR                 = 2,
    DATA_SKOVALD                = 3,
    DATA_ODYN                   = 4,

    // SetData and GetData, saved: see HOVPersistentData
    DATA_DEFENDER_DONE          = 10,           // SetData: the entry of the defender who gave up
    DATA_FENRYR_MET             = 11,
    DATA_KING_DONE              = 12,           // SetData: the entry of the dead king
    DATA_ALL_KINGS_DONE         = 13,
    DATA_ALL_DEFENDERS_DONE     = 14,
    // SetData: a fight on the bridge or in Odyn's hall begins, nobody runs at triple speed any more
    DATA_END_BLESSING           = 15,

    // Creatures and objects
    DATA_OLMYR                  = 20,
    DATA_SOLSTEN                = 21,
    DATA_KING_HALDOR            = 22,
    DATA_KING_BJORN             = 23,
    DATA_KING_RANULF            = 24,
    DATA_KING_TOR               = 25,
    DATA_HYMDALL_CHEST          = 26,
    DATA_ODYN_CHEST             = 27,
    DATA_RUNE_WHITE             = 30,           // the five runes in the order of their brands 197963 to 197967
    DATA_RUNE_RED               = 31,
    DATA_RUNE_YELLOW            = 32,
    DATA_RUNE_BLUE              = 33,
    DATA_RUNE_GREEN             = 34
};

enum HOVPersistentData
{
    PERSISTENT_DEFENDERS        = 0,            // bits: Olmyr 1, Solsten 2
    PERSISTENT_FENRYR_MET       = 1,            // Fenryr has fled from the first meeting
    PERSISTENT_KINGS            = 2,            // bits: Haldor 1, Bjorn 2, Ranulf 4, Tor 8
    PERSISTENT_HYMDALL_CHEST    = 3,            // the chest has been emptied
    PERSISTENT_ODYN_CHEST       = 4,
    PERSISTENT_COUNT            = 5
};

enum HOVCreatures
{
    // Hymdall
    NPC_HYMDALL                 = 94960,
    NPC_STORM_DRAKE             = 97788,
    NPC_DANCING_BLADE           = 97960,

    // Hyrja
    NPC_HYRJA                   = 95833,
    NPC_OLMYR                   = 97202,
    NPC_SOLSTEN                 = 97219,

    // Fenryr
    NPC_FENRYR                  = 99868,
    NPC_FENRYR_FIRST_MEETING    = 95674,
    NPC_EBONCLAW_WORG           = 99922,

    // The kings and Skovald
    NPC_SKOVALD                 = 95675,
    NPC_KING_HALDOR             = 95843,
    NPC_KING_BJORN              = 97081,
    NPC_KING_RANULF             = 97083,
    NPC_KING_TOR                = 97084,
    NPC_AEGIS                   = 98364,
    NPC_SPIRIT_OF_TOR           = 101326,

    // Odyn
    NPC_ODYN                    = 95676,
    NPC_SPEAR_OF_LIGHT          = 100575,
    NPC_STORMFORGED_OBLITERATOR = 102019,
    NPC_SPOILS_GLOW             = 101459,
    NPC_ODYN_QUEST_CREDIT       = 110425,       // "claim the Aegis" of the quest 40072

    // The ways between the halls and the hunting grounds
    NPC_WAY_TO_THE_HUNT         = 101697,
    NPC_WAY_TO_THE_HALLS        = 101712,

    // DC's own: a ball of light that flies straight on (Legion's moving area triggers 4885 and 5413)
    NPC_SANCTIFY_ORB            = 6650001,
    NPC_GLOWING_FRAGMENT        = 6650002
};

enum HOVGameObjects
{
    GO_HYMDALL_ENTRANCE         = 245700,
    GO_HYMDALL_EXIT             = 245701,
    GO_HYRJA_DOOR               = 245702,
    GO_GATES_OF_GLORY           = 244664,
    GO_ODYNS_HALL_DOOR          = 246145,
    GO_HYMDALL_CHEST            = 258968,
    GO_ODYN_CHEST               = 245847,
    GO_RUNE_WHITE               = 245698,
    GO_RUNE_RED                 = 245697,
    GO_RUNE_YELLOW              = 245695,
    GO_RUNE_BLUE                = 245696,
    GO_RUNE_GREEN               = 245699
};

enum HOVSharedSpells
{
    SPELL_ODYNS_BLESSING        = 202160        // speed for the long way over the bridge
};

enum HOVActions
{
    ACTION_DEFENDER_DONE        = 1,            // Hyrja: one more of her defenders gave up
    ACTION_FENRYR_MET,                          // the Fenryr of the fight shows himself
    ACTION_KING_FALLEN,                         // the kings and Skovald: one more king is dead
    ACTION_KING_START,                          // a king steps forward
    ACTION_SKOVALD_DONE                         // Odyn: his turn
};

// world_safe_locs of Legion: 5098, 5225, 5226, 5289 and 5722
Position const EntrancePos      = { 3801.21f, 529.08f, 603.33f, 3.14f };
Position const CrossroadsPos    = { 3251.58f, 632.07f, 635.40f, 5.46f };
Position const HuntPos          = { 3190.86f, 2914.52f, 639.0f, 2.24f };
Position const BridgePos        = { 3193.57f, 528.92f, 633.18f, 3.14f };
Position const OdynsHallPos     = { 2428.96f, 522.58f, 749.00f, 3.14f };

// The halls lie in the north of the map, the Fields of the Eternal Hunt far in the south of it.
float const HuntMinY = 1700.0f;

template <class AI, class T>
inline AI* GetHOVAI(T* obj)
{
    return GetInstanceAI<AI>(obj, HOVScriptName);
}

#define RegisterHOVCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetHOVAI)

// True for a playerbot: it neither clicks what it has to click nor steps out of what it has to leave.
inline bool IsBot(Unit const* unit)
{
    Player const* player = unit->ToPlayer();
    return player && player->GetSession() && player->GetSession()->IsBot();
}

inline bool IsOnTheHunt(Position const* object)
{
    return object->GetPositionY() > HuntMinY;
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

// Bots who are still on their way when a door shuts behind the group are taken in.
inline void PullBotsInside(Map* map, Position const& center, float insideRadius, Position const& place)
{
    for (Player* player : LivingPlayers(map))
        if (IsBot(player) && !player->GetMovementMgr().IsBeingTeleported()
            && !player->IsWithinDist2d(&center, insideRadius)
            && IsOnTheHunt(player) == IsOnTheHunt(&center))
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

// The end of a fight that nobody dies in (Hymdall, Hyrja's defenders, Odyn): out of combat for good.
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

#endif // DEF_HALLS_OF_VALOR_DC_H
