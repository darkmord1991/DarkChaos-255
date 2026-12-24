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
 * Siege of Orgrimmar - Spoils of Pandaria
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/SiegeOfOrgrimmar/boss_spoils_of_pandaria.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   boss_soo_spoils_of_pandaria        creature 71889
 *   npc_soo_spoils_amber_priest        creature 71397
 *   npc_soo_spoils_wind_wielder        creature 71405
 *   npc_soo_spoils_bombardier          creature 71385
 *   npc_soo_spoils_warcaller           creature 71383
 *   npc_soo_spoils_kunchong            creature 71388
 *   npc_soo_spoils_swarmer             creature 71398
 *   npc_soo_spoils_commander           creatures 73951, 73948, 73949
 *   npc_soo_spoils_golem               creature 71395
 *   npc_soo_spoils_ritualist           creatures 71393, 71392
 *   npc_soo_spoils_stone_mogu          creature 71380
 *   npc_soo_spoils_urn                 creature 71382
 *   npc_soo_spoils_life_spark          creature 71433
 *   npc_soo_spoils_quilen              creature 71378
 *   npc_soo_spoils_warlord             creatures 73723, 71408, 73725, 73724
 *   npc_soo_spoils_statue              creature 72535
 *   npc_soo_spoils_brewmaster          creature 71427
 *   npc_soo_spoils_mistweaver          creature 71428
 *   npc_soo_spoils_windwalker          creature 71430
 *   npc_soo_spoils_gift                creatures 72787, 72810, 72828
 *   npc_soo_spoils_unstable_spark      creature 73104
 *   npc_soo_spoils_lift_hook           creature 72972
 *   go_soo_spoils_stockpile            object 220823
 *   go_soo_spoils_lever                objects 221771, 221772, 221773, 221774
 *   go_soo_spoils_box                  the 104 boxes and 8 crates of SpoilsBoxes
 *   spell_soo_spoils_blow              spells 142759, 142775, 145523, 145706, 145718, 145993, 146182, 146217, 146257
 *   spell_soo_spoils_scramble          spell 145393
 *   spell_soo_spoils_supernova         spell 146815
 *   spell_soo_spoils_torment           spell 142983
 *   spell_soo_spoils_set_to_blow       spell 145987
 *   spell_soo_spoils_throw_bomb        spell 146364
 *   spell_soo_spoils_blade             spell 146068
 *   spell_soo_spoils_staff             spell 146099
 *
 * A raid that gives the stockpile the right password starts its defence system. Two of the four storerooms open, one
 * with mogu and one with mantid relics, and the raid has to split. Whatever comes out of a box gives points when it
 * dies (1, 3 or 14); with 50 points the lever of the room can be pulled. After both levers the other two rooms open.
 * Each pair of rooms has to be done in four and a half minutes, or everybody dies.
 *
 * DC deltas vs LoA:
 *   * MoP's clock and the bar of each side are boss frames here: the health of the stockpile is the time that is left,
 *     the health of a side's frame is how much of the 50 points is missing. The points of the room somebody is in also
 *     stand as a number on the icon of the Unstable Defense Systems.
 *   * A box, a crate and a lever open with the click itself, without MoP's cast of a second.
 *   * Bots do not split, open boxes or pull levers. Bots are spread over the open rooms by their role (players count)
 *     and set down there; in a room where no living player is, the boxes open by themselves, as many as the group can
 *     bear, and the lever is pulled after four seconds. Bots of a finished room help in the other one. A lever a player
 *     forgets is pulled after 25 seconds. A raid of bots only starts the system by itself.
 *   * The foes of a room do not leave it. All their ground effects are marks the scripts watch; a bot is only hurt by
 *     one in its first seconds, because it does not always step out.
 *   * Crimson Reconstitution heals the mogu only for its first seconds in a room without a player: a bot does not lead
 *     them out of it.
 *   * Set to Blow: the button of the carrier is his action bar (OverrideSpellData 476). A bot throws its bombs itself.
 *   * Torment on a bot jumps on after eight seconds even if nobody dispels it.
 *   * The Quilen of a pack, Harden Flesh, Residue and the like work on everybody of the same room.
 *   * The gifts of the pandaren are taken by themselves after eight seconds if no player is in the room.
 *   * The lift hooks throw a player up to the platform instead of carrying him.
 *   * The points of the foes do not depend on who has killed them.
 *   * No achievement.
 */

#include "Containers.h"
#include "GameObjectAI.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "siege_of_orgrimmar_dc.h"
#include "../pandaria_script_helpers.h"

using namespace SiegeOfOrgrimmar;
using namespace DCPandariaSoO;

namespace
{
enum SpoilsSpells
{
    // The defence system
    SPELL_SYSTEM_BLAST          = 145688,       // on the platform
    SPELL_SYSTEM_POINTS         = 148505,
    SPELL_SUPERNOVA             = 146815,       // heroic, Unstable Spark

    // Out of the box
    SPELL_STONE_SHELL           = 142526,
    SPELL_AMBER_SHELL           = 145828,
    SPELL_SPIRIT_ARRIVES        = 145574,

    // Mantid
    SPELL_RESIDUE               = 145786,
    SPELL_RESIDUE_HEAL          = 145790,
    SPELL_MANTID_SWARM          = 142539,
    SPELL_RAGE_OF_THE_EMPRESS   = 145812,
    SPELL_RAGE                  = 145813,
    SPELL_WINDSTORM             = 145286,       // the cast, and as an aura the look of the storm
    SPELL_WINDSTORM_HIT         = 145817,
    SPELL_THROW_EXPLOSIVES      = 145702,
    SPELL_GUSTING_BOMB          = 145712,
    SPELL_GUSTING_FIELD_AREA    = 145714,       // look
    SPELL_GUSTING_FIELD         = 145716,
    SPELL_GUSTING_BURST         = 145718,
    SPELL_ENRAGE                = 145692,
    SPELL_PHEROMONES            = 145748,
    SPELL_PHEROMONES_POOL       = 145285,       // look
    SPELL_PHEROMONE_CLOUD       = 148762,
    SPELL_PHEROMONE_CLOUD_HIT   = 148760,
    SPELL_SET_TO_BLOW           = 145996,
    SPELL_SET_TO_BLOW_BOMBS     = 145987,
    SPELL_SET_TO_BLOW_BOMB      = 146365,       // look
    SPELL_SET_TO_BLOW_BURST     = 145993,

    // Mogu
    SPELL_MATTER_SCRAMBLE       = 145288,
    SPELL_MATTER_SCRAMBLE_MARK  = 145369,       // look
    SPELL_MATTER_SCRAMBLE_HIT   = 145393,
    SPELL_RECONSTITUTION        = 142947,
    SPELL_RECONSTITUTION_POOL   = 145270,       // look
    SPELL_RECONSTITUTION_HEAL   = 145271,
    SPELL_CRIMSON_ACID          = 149280,       // heroic
    SPELL_RUNE_OF_POWER         = 145460,       // look
    SPELL_RUNE_OF_POWER_HASTE   = 145458,
    SPELL_TORMENT               = 142983,
    SPELL_TORMENT_HIT           = 136885,
    SPELL_FORBIDDEN_MAGIC       = 145230,
    SPELL_EARTHEN_SHARD         = 144923,
    SPELL_HARDEN_FLESH          = 144922,
    SPELL_HARDEN_FLESH_HIT      = 145218,
    SPELL_SPARK_PULSE           = 142759,
    SPELL_SPARK_NOVA            = 142775,
    SPELL_CARNIVOROUS_BITE      = 144853,
    SPELL_SHADOW_VOLLEY         = 148515,
    SPELL_SHADOW_VOLLEY_HIT     = 148516,
    SPELL_MOLTEN_FIST           = 148518,
    SPELL_MOLTEN_FIST_HIT       = 148517,
    SPELL_JADE_TEMPEST          = 148582,
    SPELL_JADE_TEMPEST_HIT      = 148583,
    SPELL_FRACTURE              = 148513,
    SPELL_FRACTURE_HIT          = 148514,
    SPELL_RETURN_TO_STONE       = 145514,
    SPELL_ANIMATED_STRIKE       = 145523,
    SPELL_STRENGTH_OF_THE_STONE = 145998,

    // Pandaren
    SPELL_KEG_TOSS              = 146214,
    SPELL_KEG_TOSS_HIT          = 146217,
    SPELL_BREATH_OF_FIRE        = 146222,
    SPELL_BREATH_OF_FIRE_HIT    = 146226,
    SPELL_BREATH_OF_FIRE_BURN   = 146235,
    SPELL_EMINENCE              = 146189,
    SPELL_EMINENCE_HEAL         = 146190,
    SPELL_CRANE_KICK            = 146180,
    SPELL_CRANE_KICK_HIT        = 146182,
    SPELL_PATH_OF_BLOSSOMS      = 146253,
    SPELL_BLOSSOM               = 146255,       // look
    SPELL_BLOSSOM_BURST         = 146257,
    SPELL_MASS_PARALYSIS        = 146289,

    // Their gifts
    SPELL_BLADE_OF_HUNDRED_STEPS = 146068,
    SPELL_BLADE_STRIKE          = 146081,
    SPELL_STAFF_OF_WATER        = 146099,
    SPELL_STAFF_WAVE            = 146679,
    SPELL_STAFF_HEAL            = 146582,
    SPELL_CLAW_OF_ANGER         = 146141
};

enum SpoilsTexts
{
    TEXT_START                  = 0,
    TEXT_TIME_OUT               = 1,
    TEXT_SECOND_PAIR            = 2,
    TEXT_WIN                    = 4,
    TEXT_INTRO_1                = 5,
    TEXT_INTRO_2                = 6,
    TEXT_INTRO_3                = 7
};

enum SpoilsData : uint32
{
    DATA_ROOM                   = 1
};

enum SpoilsActions
{
    ACTION_PASSWORD             = 50
};

enum SpoilsGossip
{
    GOSSIP_MENU_PASSWORD        = 15814,
    GOSSIP_TEXT_PASSWORD        = 22744,
    PASSWORD_NAMES              = 5             // the options 0-4 are names, 5-9 what they would shout
};

// Which shout belongs to which name.
uint32 const PasswordOf[PASSWORD_NAMES] = { 5, 9, 7, 8, 6 };

uint32 const NPC_ZARTHIK_SWARMER = 71398;

// The rooms: two pairs, in each a mogu room and a mantid room.
enum SpoilsRooms : uint8
{
    ROOM_MOGU_1                 = 0,
    ROOM_MANTID_1               = 1,
    ROOM_MOGU_2                 = 2,
    ROOM_MANTID_2               = 3,
    ROOM_COUNT                  = 4,
    ROOM_NONE                   = 0xFF
};

struct RoomRow
{
    Position center;
    Position landing;           // below the gate, far from every box
    uint32 frame;               // the creature whose health shows the points
    uint32 gate;                // from the platform
    uint32 crossGate;           // from a room of the first pair
    uint32 lever;
};

RoomRow const Rooms[ROOM_COUNT] =
{
    { { 1705.4f, -5136.1f, -290.0f }, { 1690.96f, -5133.86f, -289.92f, 5.30f },
        DATA_MOGU_SPOILS_1, DATA_SPOILS_ACCESS_HIGH_LEFT, 0, DATA_SPOILS_LEVER_LOW_RIGHT },
    { { 1564.0f, -5111.7f, -290.0f }, { 1574.28f, -5117.17f, -289.92f, 2.21f },
        DATA_MANTID_SPOILS_1, DATA_SPOILS_ACCESS_LOW_RIGHT, 0, DATA_SPOILS_LEVER_UP_LEFT },
    { { 1614.1f, -5198.3f, -290.0f }, { 1611.09f, -5185.84f, -289.92f, 5.33f },
        DATA_MOGU_SPOILS_2, DATA_SPOILS_ACCESS_HIGH_RIGHT, DATA_SPOILS_CROSS_LEFT, DATA_SPOILS_LEVER_LOW_LEFT },
    { { 1648.8f, -5054.1f, -290.0f }, { 1653.25f, -5068.18f, -289.92f, 2.20f },
        DATA_MANTID_SPOILS_2, DATA_SPOILS_ACCESS_LOW_LEFT, DATA_SPOILS_CROSS_RIGHT, DATA_SPOILS_LEVER_UP_RIGHT }
};

Position const PlatformCenter   = { 1632.0f, -5125.9f, -271.0f, 0.0f };
float const PlatformRadius      = 45.0f;
float const PlatformFloor       = -276.5f;
float const RoomCeiling         = -274.5f;
float const RoomRadius          = 60.0f;
float const HallRadius          = 135.0f;       // the platform with all four rooms
uint32 const PairTime           = 270;          // seconds
uint32 const PointsPerRoom      = 50;
uint32 const ChestTime          = 7 * DAY;

struct BoxRow
{
    uint32 box;
    uint32 first;
    uint32 second;              // 0, or what may be in it instead of the first
};

// What is in the boxes (LoA's invSpoilBoxesType) and in the crates of the pandaren.
BoxRow const SpoilsBoxes[] =
{
    { 221806, NPC_AMBER_ENCASED_KUNCHONG, 0 }, { 221808, NPC_SRITHIK_BOMBARDIER, 0 },
    { 221809, NPC_AMBER_ENCASED_KUNCHONG, 0 }, { 221810, NPC_AMBER_ENCASED_KUNCHONG, 0 },
    { 221812, NPC_KORTHIK_WARCALLER, 0 }, { 221813, NPC_KORTHIK_WARCALLER, 0 },
    { 221814, NPC_SRITHIK_BOMBARDIER, NPC_KORTHIK_WARCALLER }, { 221815, NPC_SRITHIK_BOMBARDIER, 0 },
    { 221818, NPC_KORTHIK_WARCALLER, 0 }, { 221819, NPC_SRITHIK_BOMBARDIER, NPC_KORTHIK_WARCALLER },
    { 221822, NPC_AMBER_ENCASED_KUNCHONG, 0 }, { 221823, NPC_SRITHIK_BOMBARDIER, 0 },
    { 221824, NPC_AMBER_ENCASED_KUNCHONG, 0 }, { 221826, NPC_SRITHIK_BOMBARDIER, 0 },
    { 221827, NPC_KORTHIK_WARCALLER, 0 }, { 221828, NPC_SRITHIK_BOMBARDIER, 0 },
    { 221829, NPC_AMBER_ENCASED_KUNCHONG, 0 }, { 221854, NPC_KORTHIK_WARCALLER, 0 },
    { 221856, NPC_SRITHIK_BOMBARDIER, 0 }, { 221858, NPC_KORTHIK_WARCALLER, NPC_AMBER_ENCASED_KUNCHONG },
    { 221861, NPC_KORTHIK_WARCALLER, 0 }, { 221862, NPC_SRITHIK_BOMBARDIER, NPC_AMBER_ENCASED_KUNCHONG },
    { 221863, NPC_AMBER_ENCASED_KUNCHONG, 0 }, { 221864, NPC_SRITHIK_BOMBARDIER, 0 },
    { 221865, NPC_AMBER_ENCASED_KUNCHONG, 0 }, { 221866, NPC_SRITHIK_BOMBARDIER, NPC_KORTHIK_WARCALLER },
    { 221868, NPC_SRITHIK_BOMBARDIER, NPC_KORTHIK_WARCALLER }, { 221869, NPC_KORTHIK_WARCALLER, 0 },
    { 221870, NPC_SRITHIK_BOMBARDIER, 0 }, { 221871, NPC_SRITHIK_BOMBARDIER, 0 },
    { 221872, NPC_AMBER_ENCASED_KUNCHONG, 0 }, { 221873, NPC_KORTHIK_WARCALLER, 0 },
    { 221876, NPC_SRITHIK_BOMBARDIER, 0 }, { 221877, NPC_AMBER_ENCASED_KUNCHONG, 0 },
    { 223224, NPC_AMBER_ENCASED_KUNCHONG, 0 }, { 223245, NPC_AMBER_ENCASED_KUNCHONG, NPC_SRITHIK_BOMBARDIER },
    { 221802, NPC_SETTHIK_WIELDER, 0 }, { 221811, NPC_ZARTHIK_AMBER_PRIEST, 0 },
    { 221816, NPC_ZARTHIK_AMBER_PRIEST, NPC_SETTHIK_WIELDER }, { 221817, NPC_ZARTHIK_AMBER_PRIEST, 0 },
    { 221820, NPC_SETTHIK_WIELDER, 0 }, { 221821, NPC_ZARTHIK_AMBER_PRIEST, NPC_SETTHIK_WIELDER },
    { 221853, NPC_ZARTHIK_AMBER_PRIEST, 0 }, { 221857, NPC_ZARTHIK_AMBER_PRIEST, 0 },
    { 221860, NPC_SETTHIK_WIELDER, 0 }, { 221867, NPC_SETTHIK_WIELDER, 0 }, { 221874, NPC_ZARTHIK_AMBER_PRIEST, 0 },
    { 221875, NPC_SETTHIK_WIELDER, 0 }, { 221804, NPC_COMMANDER_TIK, NPC_COMMANDER_IKTAL },
    { 221825, NPC_COMMANDER_NAKAZ, NPC_COMMANDER_TIK }, { 221855, NPC_COMMANDER_NAKAZ, NPC_COMMANDER_IKTAL },
    { 221859, NPC_COMMANDER_TIK, NPC_COMMANDER_IKTAL }, { 221807, NPC_BURIAL_URN, 0 },
    { 221832, NPC_ANIMATED_STONE_MOGU, 0 }, { 221833, NPC_QUILEN_GUARDIANS_MAIN, 0 }, { 221835, NPC_BURIAL_URN, 0 },
    { 221836, NPC_ANIMATED_STONE_MOGU, NPC_BURIAL_URN }, { 221837, NPC_ANIMATED_STONE_MOGU, NPC_QUILEN_GUARDIANS_MAIN },
    { 221839, NPC_QUILEN_GUARDIANS_MAIN, NPC_BURIAL_URN }, { 221840, NPC_ANIMATED_STONE_MOGU, 0 },
    { 221841, NPC_ANIMATED_STONE_MOGU, NPC_BURIAL_URN }, { 221842, NPC_BURIAL_URN, 0 },
    { 221843, NPC_ANIMATED_STONE_MOGU, 0 }, { 221844, NPC_QUILEN_GUARDIANS_MAIN, 0 },
    { 221845, NPC_ANIMATED_STONE_MOGU, 0 }, { 221846, NPC_QUILEN_GUARDIANS_MAIN, 0 },
    { 221847, NPC_ANIMATED_STONE_MOGU, 0 }, { 221848, NPC_QUILEN_GUARDIANS_MAIN, NPC_BURIAL_URN },
    { 221851, NPC_ANIMATED_STONE_MOGU, 0 }, { 221852, NPC_ANIMATED_STONE_MOGU, 0 },
    { 221882, NPC_QUILEN_GUARDIANS_MAIN, 0 }, { 221883, NPC_BURIAL_URN, 0 }, { 221884, NPC_ANIMATED_STONE_MOGU, 0 },
    { 221886, NPC_BURIAL_URN, 0 }, { 221894, NPC_ANIMATED_STONE_MOGU, 0 }, { 221896, NPC_BURIAL_URN, 0 },
    { 221898, NPC_QUILEN_GUARDIANS_MAIN, 0 }, { 221900, NPC_BURIAL_URN, 0 }, { 221901, NPC_ANIMATED_STONE_MOGU, 0 },
    { 221902, NPC_QUILEN_GUARDIANS_MAIN, 0 }, { 221903, NPC_ANIMATED_STONE_MOGU, NPC_QUILEN_GUARDIANS_MAIN },
    { 221904, NPC_ANIMATED_STONE_MOGU, 0 }, { 221905, NPC_QUILEN_GUARDIANS_MAIN, 0 }, { 221906, NPC_BURIAL_URN, 0 },
    { 221907, NPC_ANIMATED_STONE_MOGU, 0 }, { 221908, NPC_ANIMATED_STONE_MOGU, 0 }, { 221909, NPC_BURIAL_URN, 0 },
    { 221910, NPC_BURIAL_URN, 0 }, { 221805, NPC_MODIFIED_ANIMA_GOLEM, 0 },
    { 221830, NPC_MODIFIED_ANIMA_GOLEM, NPC_SHADOW_RITUALIST_PHYLACTERY },
    { 221834, NPC_MODIFIED_ANIMA_GOLEM, NPC_SHADOW_RITUALIST_PHYLACTERY },
    { 221838, NPC_MODIFIED_ANIMA_GOLEM, NPC_SHADOW_RITUALIST_PHYLACTERY },
    { 221849, NPC_SHADOW_RITUALIST_PHYLACTERY, 0 }, { 221850, NPC_MODIFIED_ANIMA_GOLEM, 0 },
    { 221887, NPC_SHADOW_RITUALIST_PHYLACTERY, 0 }, { 221888, NPC_MODIFIED_ANIMA_GOLEM, 0 },
    { 221889, NPC_MODIFIED_ANIMA_GOLEM, NPC_SHADOW_RITUALIST_PHYLACTERY },
    { 221890, NPC_MODIFIED_ANIMA_GOLEM, NPC_SHADOW_RITUALIST_PHYLACTERY },
    { 221892, NPC_SHADOW_RITUALIST_PHYLACTERY, 0 }, { 221893, NPC_MODIFIED_ANIMA_GOLEM, 0 },
    { 221803, NPC_JUN_WEI, NPC_KUN_DA }, { 221831, NPC_JUN_WEI, NPC_KUN_DA }, { 221885, NPC_XIANG_LIN, NPC_ZU_YIN },
    { 221891, NPC_XIANG_LIN, NPC_ZU_YIN }, { 222694, NPC_ANCIENT_BREWMASTER_SPIRIT, 0 },
    { 221881, NPC_NAMELESS_WINDWALKER_SPIRIT, 0 }, { 222691, NPC_WISE_MISTWEAVER_SPIRIT, 0 },
    { 221880, NPC_WISE_MISTWEAVER_SPIRIT, 0 }, { 221879, NPC_NAMELESS_WINDWALKER_SPIRIT, 0 },
    { 222693, NPC_WISE_MISTWEAVER_SPIRIT, 0 }, { 222692, NPC_ANCIENT_BREWMASTER_SPIRIT, 0 },
    { 221878, NPC_WISE_MISTWEAVER_SPIRIT, 0 }
};

// Everything of this fight that would stay on a player.
uint32 const FightAuras[] =
{
    SPELL_SYSTEM_POINTS, SPELL_SET_TO_BLOW_BOMBS, SPELL_CARNIVOROUS_BITE, SPELL_TORMENT, SPELL_HARDEN_FLESH_HIT,
    SPELL_BREATH_OF_FIRE_BURN, SPELL_CRIMSON_ACID, SPELL_BLADE_OF_HUNDRED_STEPS, SPELL_STAFF_OF_WATER,
    SPELL_CLAW_OF_ANGER
};

uint8 RoomOf(Position const& place)
{
    if (place.GetPositionZ() > RoomCeiling)
        return ROOM_NONE;

    uint8 nearest = ROOM_NONE;
    float distance = RoomRadius;
    for (uint8 room = 0; room < ROOM_COUNT; ++room)
        if (place.GetExactDist2d(Rooms[room].center) < distance)
        {
            distance = place.GetExactDist2d(Rooms[room].center);
            nearest = room;
        }

    return nearest;
}

bool IsMoguRoom(uint8 room)
{
    return room % 2 == 0;
}

std::vector<Player*> GetRoomFighters(Map* map, uint8 room)
{
    if (room >= ROOM_COUNT)
        return {};

    std::vector<Player*> fighters = GetFighters(map, Rooms[room].center, RoomRadius);
    std::erase_if(fighters, [room](Player* player) { return RoomOf(player->GetPosition()) != room; });
    return fighters;
}

bool HasHumanIn(Map* map, uint8 room)
{
    std::vector<Player*> const fighters = GetRoomFighters(map, room);
    return std::any_of(fighters.begin(), fighters.end(), [](Player* player) { return !IsBot(player); });
}

uint32 PointsOf(uint32 entry)
{
    switch (entry)
    {
        case NPC_JUN_WEI:
        case NPC_KUN_DA:
        case NPC_XIANG_LIN:
        case NPC_ZU_YIN:
        case NPC_COMMANDER_TIK:
        case NPC_COMMANDER_IKTAL:
        case NPC_COMMANDER_NAKAZ:
            return 14;
        case NPC_MODIFIED_ANIMA_GOLEM:
        case NPC_MOGU_SHADOW_RITUALIST:
        case NPC_ZARTHIK_AMBER_PRIEST:
        case NPC_SETTHIK_WIELDER:
            return 3;
        case NPC_ANIMATED_STONE_MOGU:
        case NPC_BURIAL_URN:
        case NPC_SRITHIK_BOMBARDIER:
        case NPC_KORTHIK_WARCALLER:
        case NPC_AMBER_ENCASED_KUNCHONG:
            return 1;
        default:                                // the last quilen of a pack counts, see SummonedCreatureDies
            return 0;
    }
}

// The points of what is in a box, for the order in which boxes open by themselves.
uint32 PointsIn(uint32 entry)
{
    if (entry == NPC_QUILEN_GUARDIANS_MAIN)
        return 1;
    if (entry == NPC_SHADOW_RITUALIST_PHYLACTERY)
        return 3;

    return PointsOf(entry);
}

bool IsPandaren(uint32 entry)
{
    return entry == NPC_ANCIENT_BREWMASTER_SPIRIT || entry == NPC_WISE_MISTWEAVER_SPIRIT
        || entry == NPC_NAMELESS_WINDWALKER_SPIRIT;
}

BoxRow const* FindBox(uint32 entry)
{
    auto const row = std::find_if(std::begin(SpoilsBoxes), std::end(SpoilsBoxes), [entry](BoxRow const& candidate)
    {
        return candidate.box == entry;
    });
    return row == std::end(SpoilsBoxes) ? nullptr : row;
}

void Unlock(GameObject* go, bool isUsable)
{
    if (isUsable)
        go->RemoveGameObjectFlag(GameObjectFlags(GO_FLAG_INTERACT_COND | GO_FLAG_NOT_SELECTABLE));
    else
        go->SetGameObjectFlag(GameObjectFlags(GO_FLAG_INTERACT_COND | GO_FLAG_NOT_SELECTABLE));
}

bool IsRanged(Player* player)
{
    return !player->HasTankSpec() && !player->HasMeleeSpec();
}

// What a ground effect does to the players around it. A bot is hurt while the effect is new.
void HurtAround(Unit* mark, uint32 spellId, float radius, bool isNew, int32 botHealthPct = 5)
{
    for (Player* player : GetFighters(mark->GetMap(), mark->GetPosition(), radius))
        if (!IsBot(player) || isNew)
            StrikeSparing(mark, player, spellId, botHealthPct);
}

// What the foes need from the secured stockpile: it owns everything that is summoned in this fight, so that nothing
// stays when the fight ends.
struct StockpileAI : public SoOBossAI
{
    StockpileAI(Creature* creature) : SoOBossAI(creature, DATA_SPOILS_OF_PANDARIA, PlatformCenter, HallRadius) { }

    static StockpileAI* Find(InstanceScript const* instance)
    {
        Creature* stockpile = instance ? FindCreature(instance, DATA_SPOILS_OF_PANDARIA) : nullptr;
        return stockpile && stockpile->IsAIEnabled ? dynamic_cast<StockpileAI*>(stockpile->AI()) : nullptr;
    }

    Creature* SummonFoe(uint32 entry, Position const& place, uint8 room, Milliseconds time = 0ms)
    {
        Creature* foe = me->SummonCreature(entry, place, time > 0ms ? TEMPSUMMON_TIMED_OR_CORPSE_DESPAWN
            : TEMPSUMMON_CORPSE_TIMED_DESPAWN, time > 0ms ? uint32(time.count()) : 10 * IN_MILLISECONDS);
        if (foe && foe->IsAIEnabled)
            foe->AI()->SetData(DATA_ROOM, room);

        return foe;
    }

    // The living foes of a room, of one kind or all.
    std::vector<Creature*> GetFoes(uint8 room, uint32 entry = 0) const
    {
        std::vector<Creature*> foes;
        for (ObjectGuid const& guid : summons)
            if (guid.GetEntry() != WORLD_TRIGGER && (!entry || guid.GetEntry() == entry))
                if (Creature* foe = me->GetMap()->GetCreature(guid))
                    if (foe->IsAlive() && foe->IsAIEnabled && foe->AI()->GetData(DATA_ROOM) == room)
                        foes.push_back(foe);

        return foes;
    }

    // A ground effect: calls the function for its mark every interval, with true as long as the effect is new.
    void PlaceField(Position const& place, Milliseconds time, uint32 look, Milliseconds interval,
        std::function<void(Unit*, bool)> act)
    {
        Creature* mark = PlaceMark(me, place, time, look);
        if (!mark)
            return;

        Milliseconds age = 0ms;
        Pulse(mark, interval, [act, interval, age](Unit* unit) mutable
        {
            age += interval;
            act(unit, age <= 3s);
            return true;
        });
    }

    // A bomb that waits: it bursts under the first who comes near once it is armed, some of them also at their end.
    void PlaceTrap(Position const& place, uint32 look, Milliseconds armed, float radius, uint32 spellId,
        bool endsWithBurst)
    {
        Creature* mark = PlaceMark(me, place, 31s, look);
        if (!mark)
            return;

        Milliseconds age = 0ms;
        Pulse(mark, 500ms, [armed, radius, spellId, endsWithBurst, age](Unit* trap) mutable
        {
            age += 500ms;
            if (age < armed || (GetFighters(trap->GetMap(), trap->GetPosition(), radius).empty()
                && (!endsWithBurst || age < 30s)))
                return true;

            trap->CastSpell(trap->GetPositionX(), trap->GetPositionY(), trap->GetPositionZ(), spellId, true);
            trap->ToCreature()->DespawnOrUnsummon(1s);
            return false;
        });
    }
};

// Everything that comes out of a box, and what it brings along. It sleeps for a moment, then it fights whoever is in
// its room and never leaves it.
struct SpoilsFoeAI : public ScriptedAI
{
    SpoilsFoeAI(Creature* creature) : ScriptedAI(creature), instance(creature->GetInstanceScript())
    {
        scheduler.ClearValidator();
        me->SetReactState(REACT_PASSIVE);
        me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_KNOCK_BACK, true);
        me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_KNOCK_BACK_DEST, true);
    }

    void SetData(uint32 type, uint32 data) override
    {
        if (type != DATA_ROOM || _room != ROOM_NONE)
            return;

        _room = uint8(data);
        Milliseconds sleep = 500ms;
        if (IsPandaren(me->GetEntry()))
        {
            DoCastSelf(SPELL_SPIRIT_ARRIVES, true);
            sleep = 1500ms;
        }
        else if (me->HasUnitFlag(UNIT_FLAG_NON_ATTACKABLE))
        {
            DoCastSelf(IsMoguRoom(_room) ? SPELL_STONE_SHELL : SPELL_AMBER_SHELL, true);
            sleep = IsMoguRoom(_room) ? 2s : 3s;
        }

        scheduler.Schedule(sleep, [this](TaskContext /*context*/)
        {
            me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_PACIFIED);
            _isAwake = true;
            Begin();
        });
    }

    uint32 GetData(uint32 type) const override { return type == DATA_ROOM ? uint32(_room) : 0; }

    bool CanAIAttack(Unit const* target) const override { return RoomOf(target->GetPosition()) == _room; }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
        if (!_isAwake)
            return;

        if (!UpdateVictim())
        {
            _searchTime += diff;
            if (_searchTime >= IN_MILLISECONDS)
            {
                _searchTime = 0;
                FindSomebody();
            }
            return;
        }

        events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            ExecuteEvent(eventId);
            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

protected:
    // It has woken up.
    virtual void Begin()
    {
        me->SetReactState(REACT_AGGRESSIVE);
        FindSomebody();
    }

    virtual void ExecuteEvent(uint32 /*eventId*/) { }

    bool IsSpell(SpellInfo const* spell, uint32 spellId) const { return spell->Id == SpellFor(me, spellId); }

    std::vector<Player*> GetPlayers() const { return GetRoomFighters(me->GetMap(), _room); }

    // Everybody in the room is an enemy; the nearest is the first victim.
    void FindSomebody()
    {
        Player* nearest = nullptr;
        for (Player* player : GetPlayers())
        {
            if (!me->IsValidAttackTarget(player))
                continue;

            me->EngageWithTarget(player);
            if (!nearest || me->GetExactDist2d(player) < me->GetExactDist2d(nearest))
                nearest = player;
        }

        if (nearest)
            AttackStart(nearest);
    }

    // For what does not fight back: everybody in the room is in combat with it, so that bots see it as a target.
    void StayEngaged()
    {
        scheduler.Schedule(100ms, [this](TaskContext context)
        {
            for (Player* player : GetPlayers())
                if (me->IsValidAttackTarget(player))
                    me->EngageWithTarget(player);
            context.Repeat(3s);
        });
    }

    // Somebody in the room, first those who fight from afar, tanks last.
    Player* PickPlayer(uint32 excludeAura = 0) const
    {
        std::vector<Player*> players = GetPlayers();
        if (excludeAura)
            std::erase_if(players, [excludeAura](Player* player) { return HasAuraFor(player, excludeAura); });
        if (players.empty())
            return nullptr;

        Acore::Containers::RandomShuffle(players);
        std::stable_sort(players.begin(), players.end(), [](Player* left, Player* right)
        {
            auto const rank = [](Player* player) { return IsRanged(player) ? 0 : IsTank(player) ? 2 : 1; };
            return rank(left) < rank(right);
        });
        return players.front();
    }

    // Some spells are only the sign that the script acts.
    void CastAt(Player* target, uint32 spellId)
    {
        if (target)
            DoCast(target, spellId);
    }

    InstanceScript* const instance;
    uint8 _room = ROOM_NONE;

private:
    bool _isAwake = false;
    uint32 _searchTime = 0;
};
}

// ---------------------------------------------------------------------------------------------------------------------
// Mantid
// ---------------------------------------------------------------------------------------------------------------------

// 71397 - Zar'thik Amber Priest
struct npc_soo_spoils_amber_priest : public SpoilsFoeAI
{
    npc_soo_spoils_amber_priest(Creature* creature) : SpoilsFoeAI(creature) { }

    void OnSpellCast(SpellInfo const* spell) override
    {
        StockpileAI* stockpile = StockpileAI::Find(instance);
        if (!stockpile)
            return;

        if (IsSpell(spell, SPELL_RESIDUE))
        {
            for (Creature* foe : stockpile->GetFoes(_room))
                me->CastSpell(foe, SPELL_RESIDUE_HEAL, true);
        }
        else if (IsSpell(spell, SPELL_MANTID_SWARM))
        {
            _swarms = std::min<uint32>(_swarms + 1, 5);
            for (uint32 i = 0; i < _swarms; ++i)
                stockpile->SummonFoe(NPC_ZARTHIK_SWARMER, PointFrom(me->GetPosition(), 6.0f,
                    frand(0.0f, 2.0f * float(M_PI))), _room);
        }
    }

protected:
    void Begin() override
    {
        SpoilsFoeAI::Begin();
        events.ScheduleEvent(EVENT_RESIDUE, 7500ms);
        events.ScheduleEvent(EVENT_SWARM, 3s, 5s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        if (eventId == EVENT_RESIDUE)
        {
            DoCastSelf(SPELL_RESIDUE);
            events.Repeat(9s, 14s);
        }
        else
        {
            DoCastSelf(SPELL_MANTID_SWARM);
            events.Repeat(12s);
        }
    }

private:
    enum Events { EVENT_RESIDUE = 1, EVENT_SWARM };

    uint32 _swarms = 0;
};

// 71405 - Set'thik Wind Wielder
struct npc_soo_spoils_wind_wielder : public SpoilsFoeAI
{
    npc_soo_spoils_wind_wielder(Creature* creature) : SpoilsFoeAI(creature) { }

    void OnSpellCast(SpellInfo const* spell) override
    {
        StockpileAI* stockpile = StockpileAI::Find(instance);
        if (!stockpile)
            return;

        if (IsSpell(spell, SPELL_RAGE_OF_THE_EMPRESS))
        {
            for (Creature* foe : stockpile->GetFoes(_room))
                me->CastSpell(foe, SPELL_RAGE, true);
        }
        else if (IsSpell(spell, SPELL_WINDSTORM))
            SendWindstorm(stockpile);
    }

protected:
    void Begin() override
    {
        SpoilsFoeAI::Begin();
        events.ScheduleEvent(EVENT_RAGE, 6s, 8s);
        events.ScheduleEvent(EVENT_WINDSTORM, 1500ms);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        if (eventId == EVENT_RAGE)
        {
            DoCastSelf(SPELL_RAGE_OF_THE_EMPRESS);
            events.Repeat(10s, 14s);
            return;
        }

        DoCastSelf(SPELL_WINDSTORM);
        _storms = (_storms + 1) % 3;
        events.Repeat(_storms ? 1200ms : 21s);
    }

private:
    enum Events { EVENT_RAGE = 1, EVENT_WINDSTORM };

    // It circles around the place where it was called, wider and wider.
    void SendWindstorm(StockpileAI* stockpile)
    {
        Position const middle = me->GetPosition();
        float angle = me->GetOrientation() + _storms * 2.0f;
        float distance = 0.5f;
        std::unordered_set<ObjectGuid> hit;
        stockpile->PlaceField(PointFrom(middle, distance, angle), 18s, SPELL_WINDSTORM, 500ms,
            [middle, angle, distance, hit](Unit* storm, bool /*isNew*/) mutable
        {
            for (Player* player : GetFighters(storm->GetMap(), storm->GetPosition(), 2.5f))
                if (hit.insert(player->GetGUID()).second)
                    StrikeSparing(storm, player, SPELL_WINDSTORM_HIT, 12);

            distance = std::min(distance + 0.6f, 21.0f);
            angle += std::min(0.5f, 3.5f / distance);
            Position const next = PointFrom(middle, distance, angle);
            storm->GetMotionMaster()->MovePoint(0, next, FORCED_MOVEMENT_RUN, 0.0f, false);
        });
    }

    uint8 _storms = 0;
};

// 71385 - Sri'thik Bombardier
struct npc_soo_spoils_bombardier : public SpoilsFoeAI
{
    npc_soo_spoils_bombardier(Creature* creature) : SpoilsFoeAI(creature) { }

    void OnSpellCast(SpellInfo const* spell) override
    {
        if (!IsSpell(spell, SPELL_GUSTING_BOMB))
            return;

        // It jumps away from him three times and bursts at each landing; where it stays the air whirls.
        StockpileAI* stockpile = StockpileAI::Find(instance);
        Player* target = PickPlayer();
        if (!stockpile || !target)
            return;

        Position const start = me->GetPosition();
        float const angle = me->GetAngle(target);
        for (uint8 jump = 1; jump <= 3; ++jump)
            scheduler.Schedule(Seconds(jump), [this, start, angle, jump](TaskContext /*context*/)
            {
                Position const place = PointFrom(start, 6.0f * jump, angle);
                me->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), SPELL_GUSTING_BURST,
                    true);
                StockpileAI* owner = StockpileAI::Find(instance);
                if (jump == 3 && owner)
                    owner->PlaceField(place, 25s, SPELL_GUSTING_FIELD_AREA, 1s, [](Unit* mark, bool isNew)
                    {
                        HurtAround(mark, SPELL_GUSTING_FIELD, 4.0f, isNew);
                    });
            });
    }

protected:
    void Begin() override
    {
        SpoilsFoeAI::Begin();
        events.ScheduleEvent(EVENT_EXPLOSIVES, 1500ms, 3s);
        events.ScheduleEvent(EVENT_GUSTING_BOMB, 8s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        if (eventId == EVENT_EXPLOSIVES)
        {
            CastAt(PickPlayer(), SPELL_THROW_EXPLOSIVES);
            events.Repeat(2500ms, 3s);
        }
        else
        {
            DoCastSelf(SPELL_GUSTING_BOMB);
            events.Repeat(9500ms);
        }
    }

private:
    enum Events { EVENT_EXPLOSIVES = 1, EVENT_GUSTING_BOMB };
};

// 71383 - Kor'thik Warcaller
struct npc_soo_spoils_warcaller : public SpoilsFoeAI
{
    npc_soo_spoils_warcaller(Creature* creature) : SpoilsFoeAI(creature) { }

protected:
    void Begin() override
    {
        SpoilsFoeAI::Begin();
        events.ScheduleEvent(1, 1500ms, 3s);
    }

    void ExecuteEvent(uint32 /*eventId*/) override
    {
        DoCastSelf(SPELL_ENRAGE);
        events.Repeat(9s);
    }
};

// 71388 - Amber-Encased Kunchong: it does not fight, it only spits pools of pheromones
struct npc_soo_spoils_kunchong : public SpoilsFoeAI
{
    npc_soo_spoils_kunchong(Creature* creature) : SpoilsFoeAI(creature)
    {
        me->SetCombatMovement(false);
    }

    void UpdateAI(uint32 diff) override { scheduler.Update(diff); }

protected:
    void Begin() override
    {
        StayEngaged();
        scheduler.Schedule(1s, [this](TaskContext context)
        {
            StockpileAI* stockpile = StockpileAI::Find(instance);
            Player* target = PickPlayer();
            if (stockpile && target)
                stockpile->PlaceField(target->GetPosition(), 58s, SPELL_PHEROMONES_POOL, 1s, [](Unit* mark, bool isNew)
                {
                    HurtAround(mark, SPELL_PHEROMONES, 3.0f, isNew);
                });
            context.Repeat(4s);
        });
    }
};

// 71398 - Zar'thik Swarmer
struct npc_soo_spoils_swarmer : public SpoilsFoeAI
{
    npc_soo_spoils_swarmer(Creature* creature) : SpoilsFoeAI(creature) { }
};

// 73951 - Commander Tik, 73948 - Commander Ik'tal, 73949 - Commander Na'kaz
struct npc_soo_spoils_commander : public SpoilsFoeAI
{
    npc_soo_spoils_commander(Creature* creature) : SpoilsFoeAI(creature) { }

    void OnSpellCast(SpellInfo const* spell) override
    {
        if (IsSpell(spell, SPELL_SET_TO_BLOW))
        {
            if (Player* target = PickPlayer(SPELL_SET_TO_BLOW_BOMBS))
                me->AddAura(SpellFor(me, SPELL_SET_TO_BLOW_BOMBS), target);
        }
        else if (IsSpell(spell, SPELL_PHEROMONE_CLOUD))
            scheduler.Schedule(1s, [this](TaskContext context)
            {
                for (Player* player : GetPlayers())
                    StrikeSparing(me, player, SPELL_PHEROMONE_CLOUD_HIT, 2);
                context.Repeat(1s);
            });
    }

protected:
    void Begin() override
    {
        SpoilsFoeAI::Begin();
        events.ScheduleEvent(EVENT_CLOUD, 1s);
        events.ScheduleEvent(EVENT_SET_TO_BLOW, 4s, 6s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        if (eventId == EVENT_CLOUD)
        {
            if (DoCastSelf(SPELL_PHEROMONE_CLOUD) != SPELL_CAST_OK)
                events.Repeat(2s);
            return;
        }

        DoCastSelf(SPELL_SET_TO_BLOW);
        events.Repeat(9500ms);
    }

private:
    enum Events { EVENT_CLOUD = 1, EVENT_SET_TO_BLOW };
};

// ---------------------------------------------------------------------------------------------------------------------
// Mogu
// ---------------------------------------------------------------------------------------------------------------------

// 71395 - Modified Anima Golem
struct npc_soo_spoils_golem : public SpoilsFoeAI
{
    npc_soo_spoils_golem(Creature* creature) : SpoilsFoeAI(creature) { }

    void OnSpellCast(SpellInfo const* spell) override
    {
        if (IsSpell(spell, SPELL_MATTER_SCRAMBLE))
            PlaceScrambles();
        else if (IsSpell(spell, SPELL_RECONSTITUTION))
            PlaceReconstitution();
    }

protected:
    void Begin() override
    {
        SpoilsFoeAI::Begin();
        events.ScheduleEvent(EVENT_SCRAMBLE, 4s);
        events.ScheduleEvent(EVENT_RECONSTITUTION, 6s, 7s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        if (eventId == EVENT_SCRAMBLE)
        {
            DoCastSelf(SPELL_MATTER_SCRAMBLE);
            events.Repeat(13s, 17s);
        }
        else
        {
            DoCastSelf(SPELL_RECONSTITUTION);
            events.Repeat(12s);
        }
    }

private:
    enum Events { EVENT_SCRAMBLE = 1, EVENT_RECONSTITUTION };

    // Marks on the ground: after five seconds those who stand in them change places. Each empty one hurts everybody.
    void PlaceScrambles()
    {
        StockpileAI* stockpile = StockpileAI::Find(instance);
        if (!stockpile)
            return;

        std::vector<Position> places;
        for (uint8 i = 0; i < _scrambles; ++i)
        {
            // Not behind a wall: players are set down there.
            places.push_back(me->GetFirstCollisionPosition(4.0f * (i % 4 + 1), frand(0.0f, 2.0f * float(M_PI))));
            MarkTarget(stockpile->me, places.back(), 5s, SPELL_MATTER_SCRAMBLE_MARK);
        }
        _scrambles = std::min<uint8>(_scrambles + 1, 6);

        scheduler.Schedule(5s, [this, places](TaskContext /*context*/)
        {
            Scramble(places);
        });
    }

    void Scramble(std::vector<Position> const& places)
    {
        std::vector<Player*> players = GetPlayers();
        std::vector<Player*> takers(places.size(), nullptr);
        for (std::size_t i = 0; i < places.size(); ++i)
            for (Player* player : players)
                if (!takers[i] && player->IsWithinDist2d(&places[i], 3.0f)
                    && std::find(takers.begin(), takers.end(), player) == takers.end())
                    takers[i] = player;

        // A bot that has nothing else to do counts as standing in one.
        for (std::size_t i = 0; i < places.size(); ++i)
        {
            if (takers[i])
            {
                std::size_t const next = (i + 1) % places.size();
                takers[i]->NearTeleportTo(places[next].GetPositionX(), places[next].GetPositionY(),
                    places[next].GetPositionZ() + 0.5f, takers[i]->GetOrientation());
                continue;
            }

            auto const bot = std::find_if(players.begin(), players.end(), [this, &takers](Player* player)
            {
                return IsBot(player) && player != me->GetVictim() && !IsTank(player)
                    && std::find(takers.begin(), takers.end(), player) == takers.end();
            });
            if (bot == players.end())
                me->CastSpell(places[i].GetPositionX(), places[i].GetPositionY(), places[i].GetPositionZ(),
                    SPELL_MATTER_SCRAMBLE_HIT, true);
            else
            {
                Player* taker = *bot;
                players.erase(bot);
                taker->NearTeleportTo(places[i].GetPositionX(), places[i].GetPositionY(),
                    places[i].GetPositionZ() + 0.5f, taker->GetOrientation());
            }
        }
    }

    // Pools under the mogu that heal every mogu inside; heroic: they burn players.
    void PlaceReconstitution()
    {
        StockpileAI* stockpile = StockpileAI::Find(instance);
        if (!stockpile)
            return;

        for (Creature* foe : stockpile->GetFoes(_room))
        {
            if (!CanUsePool(foe->GetEntry()))
                continue;

            uint8 const room = _room;
            stockpile->PlaceField(foe->GetPosition(), 45s, SPELL_RECONSTITUTION_POOL, 1s, [room](Unit* mark, bool isNew)
            {
                if (StockpileAI* owner = StockpileAI::Find(mark->GetInstanceScript()))
                    if (isNew || HasHumanIn(mark->GetMap(), room))
                        for (Creature* mogu : owner->GetFoes(room))
                            if (CanUsePool(mogu->GetEntry()) && mark->IsWithinDist2d(mogu, 4.0f))
                                HoldAura(mark, mogu, SPELL_RECONSTITUTION_HEAL, 1500ms);

                if (mark->GetMap()->IsHeroic())
                    for (Player* player : GetFighters(mark->GetMap(), mark->GetPosition(), 4.0f))
                        if (!IsBot(player) || isNew)
                            StrikeFor(mark, player, SPELL_CRIMSON_ACID,
                                int32(player->CountPctFromMaxHealth(IsBot(player) ? 5 : 10)));
            });
        }
    }

    static bool CanUsePool(uint32 entry)
    {
        return entry != NPC_SHADOW_RITUALIST_PHYLACTERY && entry != NPC_BURIAL_URN && entry != NPC_STONE_STATUE
            && entry != NPC_SPARK_OF_LIFE && entry != NPC_UNSTABLE_SPARK && !IsPandaren(entry);
    }

    uint8 _scrambles = 2;
};

// 71392 - Shadow Ritualist Phylactery, 71393 - Mogu Shadow Ritualist: one health for both, the mogu fights
struct npc_soo_spoils_ritualist : public SpoilsFoeAI
{
    npc_soo_spoils_ritualist(Creature* creature) : SpoilsFoeAI(creature)
    {
        if (IsPhylactery())
            me->SetCombatMovement(false);
    }

    void SetGUID(ObjectGuid const& guid, int32 /*id*/) override { _partner = guid; }

    void UpdateAI(uint32 diff) override
    {
        if (IsPhylactery())
            scheduler.Update(diff);
        else
            SpoilsFoeAI::UpdateAI(diff);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*mask*/) override
    {
        Creature* partner = me->GetMap()->GetCreature(_partner);
        if (partner && partner->IsAlive() && attacker != partner && attacker != me)
            ShareDamage(partner, damage);
    }

    void JustDied(Unit* /*killer*/) override
    {
        if (Creature* partner = me->GetMap()->GetCreature(_partner))
            KillForPlayers(partner);
    }

    // Whoever stands in it fights faster, on both sides. The mark casts the spell, so that it outlives the ritualist.
    void PlaceRune()
    {
        me->HandleEmoteCommand(EMOTE_ONESHOT_SPELL_CAST);
        if (StockpileAI* stockpile = StockpileAI::Find(instance))
        {
            uint8 const room = _room;
            stockpile->PlaceField(me->GetPosition(), 45s, SPELL_RUNE_OF_POWER, 1s, [room](Unit* mark, bool /*isNew*/)
            {
                if (StockpileAI* owner = StockpileAI::Find(mark->GetInstanceScript()))
                    for (Creature* mogu : owner->GetFoes(room))
                        if (mark->IsWithinDist2d(mogu, 5.0f))
                            HoldAura(mogu, mogu, SPELL_RUNE_OF_POWER_HASTE, 1500ms);
                for (Player* player : GetFighters(mark->GetMap(), mark->GetPosition(), 5.0f))
                    HoldAura(player, player, SPELL_RUNE_OF_POWER_HASTE, 1500ms);
            });
        }
    }

protected:
    void Begin() override
    {
        if (!IsPhylactery())
        {
            SpoilsFoeAI::Begin();
            events.ScheduleEvent(EVENT_RUNE, 2500ms);
            events.ScheduleEvent(EVENT_FORBIDDEN_MAGIC, 3s, 5s);
            events.ScheduleEvent(EVENT_TORMENT, 7500ms);
            return;
        }

        StayEngaged();
        StockpileAI* stockpile = StockpileAI::Find(instance);
        if (!stockpile)
            return;

        if (Creature* ritualist = stockpile->SummonFoe(NPC_MOGU_SHADOW_RITUALIST, PointFrom(me->GetPosition(), 4.0f,
            me->GetAngle(&Rooms[_room < ROOM_COUNT ? _room : 0].center)), _room))
        {
            _partner = ritualist->GetGUID();
            if (ritualist->IsAIEnabled)
                ritualist->AI()->SetGUID(me->GetGUID());
        }
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_RUNE:
                PlaceRune();
                break;
            case EVENT_FORBIDDEN_MAGIC:
                CastAt(PickPlayer(), SPELL_FORBIDDEN_MAGIC);
                events.Repeat(12s);
                break;
            case EVENT_TORMENT:
                CastAt(PickPlayer(SPELL_TORMENT), SPELL_TORMENT);
                events.Repeat(11s, 14s);
                break;
            default:
                break;
        }
    }

private:
    enum Events { EVENT_RUNE = 1, EVENT_FORBIDDEN_MAGIC, EVENT_TORMENT };

    bool IsPhylactery() const { return me->GetEntry() == NPC_SHADOW_RITUALIST_PHYLACTERY; }

    ObjectGuid _partner;
};

// 71380 - Animated Stone Mogu
struct npc_soo_spoils_stone_mogu : public SpoilsFoeAI
{
    npc_soo_spoils_stone_mogu(Creature* creature) : SpoilsFoeAI(creature) { }

    void OnSpellCast(SpellInfo const* spell) override
    {
        if (IsSpell(spell, SPELL_HARDEN_FLESH))
            for (Player* player : GetPlayers())
                me->AddAura(SpellFor(me, SPELL_HARDEN_FLESH_HIT), player);
    }

protected:
    void Begin() override
    {
        SpoilsFoeAI::Begin();
        events.ScheduleEvent(EVENT_EARTHEN_SHARD, 6s, 8s);
        events.ScheduleEvent(EVENT_HARDEN_FLESH, 10s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        if (eventId == EVENT_HARDEN_FLESH)
        {
            DoCastSelf(SPELL_HARDEN_FLESH);
            return;
        }

        CastAt(PickPlayer(), SPELL_EARTHEN_SHARD);
        events.Repeat(6s, 8s);
    }

private:
    enum Events { EVENT_EARTHEN_SHARD = 1, EVENT_HARDEN_FLESH };
};

// 71382 - Burial Urn: sparks fly out of it as long as it stands
struct npc_soo_spoils_urn : public SpoilsFoeAI
{
    npc_soo_spoils_urn(Creature* creature) : SpoilsFoeAI(creature)
    {
        me->SetCombatMovement(false);
    }

    void UpdateAI(uint32 diff) override { scheduler.Update(diff); }

protected:
    void Begin() override
    {
        StayEngaged();
        scheduler.Schedule(2s, [this](TaskContext context)
        {
            StockpileAI* stockpile = StockpileAI::Find(instance);
            if (stockpile && stockpile->GetFoes(_room, NPC_SPARK_OF_LIFE).size() < 10)
                stockpile->SummonFoe(NPC_SPARK_OF_LIFE, PointFrom(me->GetPosition(), 3.0f,
                    frand(0.0f, 2.0f * float(M_PI))), _room);
            context.Repeat(5500ms);
        });
    }
};

// 71433 - Spark of Life: it drifts about, burns who is near and bursts when it dies
struct npc_soo_spoils_life_spark : public SpoilsFoeAI
{
    npc_soo_spoils_life_spark(Creature* creature) : SpoilsFoeAI(creature) { }

    void UpdateAI(uint32 diff) override { scheduler.Update(diff); }

    void JustDied(Unit* /*killer*/) override
    {
        DoCastSelf(SPELL_SPARK_NOVA, true);
    }

protected:
    void Begin() override
    {
        StayEngaged();
        Position const home = me->GetPosition();
        scheduler.Schedule(500ms, [this, home](TaskContext context)
        {
            Position const place = PointFrom(home, frand(2.0f, 12.0f), frand(0.0f, 2.0f * float(M_PI)));
            me->GetMotionMaster()->MovePoint(0, place);
            context.Repeat(4s);
        });
        scheduler.Schedule(3s, [this](TaskContext context)
        {
            DoCastSelf(SPELL_SPARK_PULSE, true);
            context.Repeat(3s);
        });
    }
};

// 71378 - Quilen Guardian, four of them in a box
struct npc_soo_spoils_quilen : public SpoilsFoeAI
{
    npc_soo_spoils_quilen(Creature* creature) : SpoilsFoeAI(creature) { }

    // The bites of four of them add up on one player
    void DamageDealt(Unit* victim, uint32& damage, DamageEffectType type, SpellSchoolMask /*schoolMask*/) override
    {
        if (type == DOT)
            damage = uint32(SpareBot(victim, int32(damage), 6));
    }

protected:
    void Begin() override
    {
        SpoilsFoeAI::Begin();
        events.ScheduleEvent(1, 2500ms, 8s);
    }

    void ExecuteEvent(uint32 /*eventId*/) override
    {
        CastAt(PickPlayer(), SPELL_CARNIVOROUS_BITE);
        events.Repeat(2500ms, 8s);
    }
};

// 73723 - Jun-Wei, 71408 - Kun-Da, 73725 - Xiang-Lin, 73724 - Zu-Yin
struct npc_soo_spoils_warlord : public SpoilsFoeAI
{
    npc_soo_spoils_warlord(Creature* creature) : SpoilsFoeAI(creature) { }

    void OnSpellCast(SpellInfo const* spell) override
    {
        Shout const& shout = GetShout();
        if (!IsSpell(spell, shout.cast))
            return;

        for (Player* player : GetPlayers())
            StrikeFor(me, player, shout.hit, SpareBot(player, ValueOf(me, shout.cast), 25));
    }

    void UpdateAI(uint32 diff) override
    {
        SpoilsFoeAI::UpdateAI(diff);
        _countTime += diff;
        if (_countTime < IN_MILLISECONDS)
            return;

        _countTime = 0;
        CountStatues();
    }

protected:
    void Begin() override
    {
        SpoilsFoeAI::Begin();
        events.ScheduleEvent(EVENT_RETURN_TO_STONE, 3s);
        events.ScheduleEvent(EVENT_SHOUT, 6s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        if (eventId == EVENT_SHOUT)
        {
            DoCastSelf(GetShout().cast);
            events.Repeat(20s);
            return;
        }

        // A statue rises where he has hit.
        StockpileAI* stockpile = StockpileAI::Find(instance);
        for (uint8 i = 0; i < 2; ++i)
            if (Player* target = PickPlayer())
            {
                DoCast(target, SPELL_RETURN_TO_STONE, true);
                if (stockpile && stockpile->GetFoes(_room, NPC_STONE_STATUE).size() < 8)
                    stockpile->SummonFoe(NPC_STONE_STATUE, target->GetPosition(), _room, 45s);
            }
        events.Repeat(11s);
    }

private:
    enum Events { EVENT_RETURN_TO_STONE = 1, EVENT_SHOUT };

    struct Shout
    {
        uint32 entry;
        uint32 cast;
        uint32 hit;
    };

    Shout const& GetShout() const
    {
        static Shout const shouts[] =
        {
            { NPC_JUN_WEI, SPELL_SHADOW_VOLLEY, SPELL_SHADOW_VOLLEY_HIT },
            { NPC_ZU_YIN, SPELL_MOLTEN_FIST, SPELL_MOLTEN_FIST_HIT },
            { NPC_XIANG_LIN, SPELL_JADE_TEMPEST, SPELL_JADE_TEMPEST_HIT },
            { NPC_KUN_DA, SPELL_FRACTURE, SPELL_FRACTURE_HIT }
        };
        for (Shout const& shout : shouts)
            if (shout.entry == me->GetEntry())
                return shout;

        return shouts[0];
    }

    // He hits harder for every statue of the room.
    void CountStatues()
    {
        StockpileAI* stockpile = StockpileAI::Find(instance);
        std::size_t const statues = stockpile && me->IsAlive() ? stockpile->GetFoes(_room, NPC_STONE_STATUE).size() : 0;
        if (statues == _statues)
            return;

        _statues = statues;
        if (!statues)
        {
            RemoveAuraFor(me, SPELL_STRENGTH_OF_THE_STONE);
            return;
        }

        SetCounter(me, SPELL_STRENGTH_OF_THE_STONE, uint32(statues));
        if (Aura* strength = GetAuraFor(me, SPELL_STRENGTH_OF_THE_STONE))
            if (AuraEffect* effect = strength->GetEffect(EFFECT_0))
                effect->ChangeAmount(ValueOf(me, SPELL_STRENGTH_OF_THE_STONE) * int32(statues));
    }

    uint32 _countTime = 0;
    std::size_t _statues = 0;
};

// 72535 - Stone Statue: it stays where it is and strikes at what is in front of it
struct npc_soo_spoils_statue : public SpoilsFoeAI
{
    npc_soo_spoils_statue(Creature* creature) : SpoilsFoeAI(creature)
    {
        me->SetCombatMovement(false);
    }

    void UpdateAI(uint32 diff) override { scheduler.Update(diff); }

protected:
    void Begin() override
    {
        StayEngaged();
        scheduler.Schedule(500ms, [this](TaskContext context)
        {
            Player* nearest = nullptr;
            for (Player* player : GetPlayers())
                if (!nearest || me->GetExactDist2d(player) < me->GetExactDist2d(nearest))
                    nearest = player;
            if (nearest && me->IsWithinDist2d(nearest, 15.0f))
                _strike.Start(me, nearest, SPELL_ANIMATED_STRIKE);
            context.Repeat(3500ms);
        });
    }

private:
    AimedCast _strike;
};

// ---------------------------------------------------------------------------------------------------------------------
// Pandaren out of the crates. They count for nothing, but each leaves a weapon.
// ---------------------------------------------------------------------------------------------------------------------

struct SpoilsPandarenAI : public SpoilsFoeAI
{
    SpoilsPandarenAI(Creature* creature, uint32 gift) : SpoilsFoeAI(creature), _gift(gift) { }

    void JustDied(Unit* /*killer*/) override
    {
        if (StockpileAI* stockpile = StockpileAI::Find(instance))
            stockpile->SummonFoe(_gift, me->GetPosition(), _room, 60s);
    }

private:
    uint32 const _gift;
};

// 71427 - Ancient Brewmaster Spirit
struct npc_soo_spoils_brewmaster : public SpoilsPandarenAI
{
    npc_soo_spoils_brewmaster(Creature* creature) : SpoilsPandarenAI(creature, NPC_BLADE_OF_HUNDRED_STEPS) { }

    void UpdateAI(uint32 diff) override
    {
        // While he breathes he looks where he breathes.
        if (_breath.IsRunning(me))
        {
            scheduler.Update(diff);
            _breathTime += diff;
            if (_breathTime >= 500)
            {
                _breathTime = 0;
                Burn();
            }
            return;
        }

        SpoilsPandarenAI::UpdateAI(diff);
    }

protected:
    void Begin() override
    {
        SpoilsPandarenAI::Begin();
        events.ScheduleEvent(EVENT_KEG_TOSS, 3s);
        events.ScheduleEvent(EVENT_BREATH, 6s, 9s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        if (eventId == EVENT_KEG_TOSS)
        {
            CastAt(PickPlayer(), SPELL_KEG_TOSS);
            events.Repeat(10s);
            return;
        }

        if (Player* target = PickPlayer())
        {
            _burnt.clear();
            // Two seconds of cast before the fire comes.
            _breathTime = -2000;
            _breath.Start(me, target, SPELL_BREATH_OF_FIRE);
        }
        events.Repeat(14500ms);
    }

private:
    enum Events { EVENT_KEG_TOSS = 1, EVENT_BREATH };

    // Everybody in front of him burns once; who is wet of beer loses his senses.
    void Burn()
    {
        for (Player* player : GetPlayers())
        {
            if (!me->IsWithinDist2d(player, 30.0f) || !me->HasInArc(float(M_PI) / 6.0f, player)
                || !_burnt.insert(player->GetGUID()).second)
                continue;

            StrikeSparing(me, player, SPELL_BREATH_OF_FIRE_HIT, 20);
            if (player->IsAlive() && HasAuraFor(player, SPELL_KEG_TOSS_HIT))
                me->CastSpell(player, SPELL_BREATH_OF_FIRE_BURN, true);
        }
    }

    AimedCast _breath;
    GuidUnorderedSet _burnt;
    int32 _breathTime = 0;
};

// 71428 - Wise Mistweaver Spirit: his blows heal him
struct npc_soo_spoils_mistweaver : public SpoilsPandarenAI
{
    npc_soo_spoils_mistweaver(Creature* creature) : SpoilsPandarenAI(creature, NPC_STAFF_OF_RESONATING_WATER) { }

    void DamageDealt(Unit* /*victim*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*mask*/) override
    {
        _dealt += damage;
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        if (!IsSpell(spell, SPELL_CRANE_KICK))
            return;

        for (uint8 second = 1; second <= 4; ++second)
            scheduler.Schedule(Seconds(second), [this](TaskContext /*context*/)
            {
                if (me->HasUnitState(UNIT_STATE_CASTING))
                    DoCastSelf(SPELL_CRANE_KICK_HIT, true);
            });
    }

protected:
    void Begin() override
    {
        SpoilsPandarenAI::Begin();
        DoCastSelf(SPELL_EMINENCE, true);
        events.ScheduleEvent(1, 3s);
        scheduler.Schedule(2s, [this](TaskContext context)
        {
            if (_dealt)
                me->CastCustomSpell(SPELL_EMINENCE_HEAL, SPELLVALUE_BASE_POINT0,
                    CalculatePct(int32(_dealt), ValueOf(me, SPELL_EMINENCE_HEAL)), me, true);
            _dealt = 0;
            context.Repeat(2s);
        });
    }

    void ExecuteEvent(uint32 /*eventId*/) override
    {
        DoCastSelf(SPELL_CRANE_KICK);
        events.Repeat(18500ms);
    }

private:
    uint32 _dealt = 0;
};

// 71430 - Nameless Windwalker Spirit
struct npc_soo_spoils_windwalker : public SpoilsPandarenAI
{
    npc_soo_spoils_windwalker(Creature* creature) : SpoilsPandarenAI(creature, NPC_CLAW_OF_BURNING_ANGER) { }

protected:
    void Begin() override
    {
        SpoilsPandarenAI::Begin();
        events.ScheduleEvent(1, 6500ms);
    }

    // He rushes at somebody, blossoms fall behind him, and those around his victim are paralysed.
    void ExecuteEvent(uint32 /*eventId*/) override
    {
        events.Repeat(20s);
        Player* target = PickPlayer();
        StockpileAI* stockpile = StockpileAI::Find(instance);
        if (!target || !stockpile)
            return;

        Position const from = me->GetPosition();
        float const angle = me->GetAngle(target);
        float const distance = me->GetExactDist2d(target);
        DoCast(target, SPELL_PATH_OF_BLOSSOMS);
        me->GetMotionMaster()->MoveCharge(target->GetPositionX(), target->GetPositionY(), target->GetPositionZ(),
            40.0f);
        for (float step = 2.0f; step < std::min(distance, 40.0f); step += 2.0f)
            stockpile->PlaceTrap(PointFrom(from, step, angle), SPELL_BLOSSOM, 2s, 1.5f, SPELL_BLOSSOM_BURST, false);

        ObjectGuid const guid = target->GetGUID();
        scheduler.Schedule(Milliseconds(500 + uint32(distance * 25.0f)), [this, guid](TaskContext /*context*/)
        {
            if (Player* player = ObjectAccessor::GetPlayer(*me, guid))
                me->CastSpell(player->GetPositionX(), player->GetPositionY(), player->GetPositionZ(),
                    SPELL_MASS_PARALYSIS, true);
        });
    }
};

// 72787 - Blade of the Hundred Steps, 72810 - Staff of Resonating Water, 72828 - Claw of Burning Anger: for the tanks,
// the healers or the others of the room, whoever takes it
struct npc_soo_spoils_gift : public SpoilsFoeAI
{
    npc_soo_spoils_gift(Creature* creature) : SpoilsFoeAI(creature) { }

    void UpdateAI(uint32 diff) override { scheduler.Update(diff); }

    void OnSpellClick(Unit* /*clicker*/, bool& /*result*/) override { Give(); }

protected:
    void Begin() override
    {
        me->SetNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
        scheduler.Schedule(8s, [this](TaskContext context)
        {
            if (!HasHumanIn(me->GetMap(), _room))
                Give();
            else
                context.Repeat(2s);
        });
    }

private:
    void Give()
    {
        if (_isTaken)
            return;

        _isTaken = true;
        me->RemoveNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
        uint32 const entry = me->GetEntry();
        for (Player* player : GetPlayers())
        {
            if (entry == NPC_BLADE_OF_HUNDRED_STEPS && IsTank(player))
                me->AddAura(SpellFor(me, SPELL_BLADE_OF_HUNDRED_STEPS), player);
            else if (entry == NPC_STAFF_OF_RESONATING_WATER && IsHealer(player))
                me->AddAura(SpellFor(me, SPELL_STAFF_OF_WATER), player);
            else if (entry == NPC_CLAW_OF_BURNING_ANGER && !IsTank(player) && !IsHealer(player))
                me->AddAura(SpellFor(me, SPELL_CLAW_OF_ANGER), player);
        }
        me->DespawnOrUnsummon(1s);
    }

    bool _isTaken = false;
};

// 73104 - Unstable Spark (heroic): comes for every point the other side makes
struct npc_soo_spoils_unstable_spark : public SpoilsFoeAI
{
    npc_soo_spoils_unstable_spark(Creature* creature) : SpoilsFoeAI(creature)
    {
        me->SetCombatMovement(false);
    }

    void UpdateAI(uint32 diff) override { scheduler.Update(diff); }

protected:
    void Begin() override
    {
        StayEngaged();
        scheduler.Schedule(500ms, [this](TaskContext context)
        {
            if (_isSpent)
            {
                me->DespawnOrUnsummon();
                return;
            }

            // The Blade of the Hundred Steps stuns it; then it starts again.
            if (!me->HasUnitState(UNIT_STATE_CASTING))
                DoCastSelf(SPELL_SUPERNOVA);
            context.Repeat(500ms);
        });
    }

public:
    void OnSpellCast(SpellInfo const* spell) override
    {
        if (IsSpell(spell, SPELL_SUPERNOVA))
            _isSpent = true;
    }

private:
    bool _isSpent = false;
};

// 72972 - Lift Hook: back up to the platform
struct npc_soo_spoils_lift_hook : public ScriptedAI
{
    npc_soo_spoils_lift_hook(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        MakeProp(me);
        me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        me->SetNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
    }

    void OnSpellClick(Unit* clicker, bool& /*result*/) override
    {
        Position edge = PointFrom(PlatformCenter, 16.0f, PlatformCenter.GetAngle(me));
        edge.m_positionZ += 1.0f;
        clicker->GetMotionMaster()->MoveJump(edge, 18.0f, 15.0f);
    }

    void UpdateAI(uint32 /*diff*/) override { }
};

// ---------------------------------------------------------------------------------------------------------------------
// The fight
// ---------------------------------------------------------------------------------------------------------------------

// 71889 - Secured Stockpile of Pandaren Spoils. It never fights itself.
struct boss_soo_spoils_of_pandaria : public StockpileAI
{
    boss_soo_spoils_of_pandaria(Creature* creature) : StockpileAI(creature)
    {
        scheduler.ClearValidator();
    }

    void Reset() override
    {
        MakeProp(me);
        me->setActive(true);
        me->SetRegeneratingHealth(false);
        _stage = STAGE_WAITING;
        _waitTime = 0;
        _boxes.clear();
        _sides.clear();
        for (RoomState& room : _rooms)
            room = RoomState();

        // The core would set the state back to "not started" for a fight that is won.
        if (instance->GetBossState(DATA_SPOILS_OF_PANDARIA) == DONE)
        {
            _stage = STAGE_OVER;
            HideStockpile();
            return;
        }

        BossAI::Reset();
        me->SetFullHealth();
    }

    void JustEngagedWith(Unit* /*who*/) override { }
    void AttackStart(Unit* /*who*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void JustSummoned(Creature* summon) override { summons.Summon(summon); }

    void DoAction(int32 action) override
    {
        if (action != ACTION_PASSWORD || _stage != STAGE_WAITING)
            return;

        _stage = STAGE_INTRO;
        Milliseconds time = 3s;
        scheduler.Schedule(time, [this](TaskContext /*context*/) { DCPandaria::SayIfText(me, TEXT_INTRO_1); });
        time += 8400ms;
        scheduler.Schedule(time, [this](TaskContext /*context*/) { DCPandaria::SayIfText(me, TEXT_INTRO_2); });
        time += 3700ms;
        scheduler.Schedule(time, [this](TaskContext /*context*/) { DCPandaria::SayIfText(me, TEXT_INTRO_3); });
        time += 6700ms;
        scheduler.Schedule(time, [this](TaskContext /*context*/) { StartFight(); });
    }

    // A player has clicked a box, a crate or a lever.
    void SetGUID(ObjectGuid const& guid, int32 /*id*/) override
    {
        GameObject* go = me->GetMap()->GetGameObject(guid);
        if (!go || _stage != STAGE_RUNNING)
            return;

        uint8 const room = RoomOf(go->GetPosition());
        if (room >= ROOM_COUNT || _rooms[room].stage != ROOM_OPEN)
            return;

        if (FindBox(go->GetEntry()))
            OpenBox(go);
        else if (_rooms[room].points >= PointsPerRoom)
            PullLever(room);
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        uint8 const room = summon->IsAIEnabled ? uint8(summon->AI()->GetData(DATA_ROOM)) : uint8(ROOM_NONE);
        if (_stage != STAGE_RUNNING || room >= ROOM_COUNT)
            return;

        // A pack of four quilen is one point.
        uint32 points = PointsOf(summon->GetEntry());
        if (summon->GetEntry() == NPC_QUILEN_GUARDIANS_MAIN && ++_rooms[room].quilen % 4 == 0)
            points = 1;

        if (!points || _rooms[room].stage != ROOM_OPEN || _rooms[room].points >= PointsPerRoom)
            return;

        _rooms[room].points = std::min(_rooms[room].points + points, PointsPerRoom);
        ShowPoints(room);
        if (_rooms[room].points >= PointsPerRoom)
        {
            if (GameObject* lever = FindObject(instance, Rooms[room].lever))
                Unlock(lever, true);
        }

        // Heroic: what one side has done explodes on the other, unless that one is done.
        if (IsHeroic() && _rooms[room ^ 1].stage == ROOM_OPEN)
        {
            Position place = Rooms[room ^ 1].landing;
            place.m_positionX += frand(-8.0f, 8.0f);
            place.m_positionY += frand(-8.0f, 8.0f);
            SummonFoe(NPC_UNSTABLE_SPARK, place, room ^ 1);
        }
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
        if (_stage == STAGE_OVER)
            return;

        if (_stage == STAGE_RUNNING && IsAbandoned(diff))
        {
            Fail();
            return;
        }

        _secondTime += diff;
        if (_secondTime < IN_MILLISECONDS)
            return;

        _secondTime -= IN_MILLISECONDS;
        if (_stage == STAGE_WAITING)
            WaitForBots();
        else if (_stage == STAGE_RUNNING)
            UpdateSecond();
    }

private:
    enum Stages : uint8 { STAGE_WAITING, STAGE_INTRO, STAGE_RUNNING, STAGE_OVER };
    enum RoomStages : uint8 { ROOM_CLOSED, ROOM_OPEN, ROOM_DONE };

    struct RoomState
    {
        RoomStages stage = ROOM_CLOSED;
        uint32 points = 0;
        uint32 quilen = 0;
        uint32 fullTime = 0;        // seconds since the lever can be pulled
    };

    struct Box
    {
        ObjectGuid guid;
        uint8 room;
        uint32 content;
        uint32 points;
    };

    // Nobody of them would type the password.
    void WaitForBots()
    {
        if (!IsRaidOfBots(me->GetMap()))
            return;

        std::vector<Player*> const fighters = GetFighters(me->GetMap(), PlatformCenter, PlatformRadius);
        bool const isReady = !fighters.empty()
            && instance->CheckRequiredBosses(DATA_SPOILS_OF_PANDARIA, fighters.front());
        _waitTime = isReady ? _waitTime + 1 : 0;
        if (_waitTime >= 20)
            DoAction(ACTION_PASSWORD);
    }

    void StartFight()
    {
        if (GetFighters(me->GetMap(), PlatformCenter, HallRadius).empty())
        {
            _stage = STAGE_WAITING;
            return;
        }

        _stage = STAGE_RUNNING;
        instance->SetBossState(DATA_SPOILS_OF_PANDARIA, IN_PROGRESS);
        DCPandaria::SayIfText(me, TEXT_START);
        FindBoxes();
        // The instance has made boxes and levers usable. A lever has to wait for its 50 points.
        for (RoomRow const& row : Rooms)
            if (GameObject* lever = FindObject(instance, row.lever))
                Unlock(lever, false);

        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        OpenPair(0);
    }

    void FindBoxes()
    {
        _boxes.clear();
        for (auto const& [spawnId, go] : me->GetMap()->GetGameObjectBySpawnIdStore())
            if (BoxRow const* row = FindBox(go->GetEntry()))
            {
                if (IsPandaren(row->first))
                    Unlock(go, true);
                // What is in it is settled when the fight starts.
                uint32 const content = row->second && urand(0, 1) ? row->second : row->first;
                _boxes.push_back({ go->GetGUID(), RoomOf(go->GetPosition()), content, PointsIn(content) });
            }

        std::stable_sort(_boxes.begin(), _boxes.end(), [](Box const& left, Box const& right)
        {
            return left.points > right.points;
        });
    }

    void OpenPair(uint8 pair)
    {
        _pair = pair;
        _pairTime = 0;
        // Worked out once, so that it does not jump when players leave.
        _timeLimit = GetTimeLimit(me->GetMap(), PairTime);
        for (uint8 room : { uint8(2 * pair), uint8(2 * pair + 1) })
        {
            _rooms[room].stage = ROOM_OPEN;
            SetGate(Rooms[room].gate, true);
            SetGate(Rooms[room].crossGate, true);
            if (Creature* frame = FindCreature(instance, Rooms[room].frame))
            {
                frame->SetRegeneratingHealth(false);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, frame);
            }
            ShowPoints(room);
        }
    }

    void SetGate(uint32 gate, bool isOpen)
    {
        if (GameObject* go = gate ? FindObject(instance, gate) : nullptr)
            go->SetGoState(isOpen ? GO_STATE_ACTIVE : GO_STATE_READY);
    }

    // The health of a side's frame is what is still missing.
    void ShowPoints(uint8 room)
    {
        if (Creature* frame = FindCreature(instance, Rooms[room].frame))
            frame->SetHealth(std::max<uint32>(frame->CountPctFromMaxHealth(
                int32((PointsPerRoom - _rooms[room].points) * 100 / PointsPerRoom)), 1));
    }

    void OpenBox(GameObject* go)
    {
        auto const box = std::find_if(_boxes.begin(), _boxes.end(), [go](Box const& candidate)
        {
            return candidate.guid == go->GetGUID();
        });
        if (box == _boxes.end() || go->GetGoState() == GO_STATE_ACTIVE)
            return;

        go->SetGoState(GO_STATE_ACTIVE);
        Unlock(go, false);
        uint8 const room = RoomOf(go->GetPosition());
        // What is inside stands before the box, on the side of the room's middle.
        float const angle = go->GetAngle(&Rooms[room].center);
        Position const place = PointFrom(go->GetPosition(), 2.0f, angle);
        if (box->content != NPC_QUILEN_GUARDIANS_MAIN)
        {
            SummonFoe(box->content, place, room);
            return;
        }

        for (uint8 i = 0; i < 4; ++i)
            SummonFoe(box->content, PointFrom(place, 1.5f, angle + i * float(M_PI) / 2.0f), room);
    }

    void PullLever(uint8 room)
    {
        if (_rooms[room].stage != ROOM_OPEN)
            return;

        _rooms[room].stage = ROOM_DONE;
        if (GameObject* lever = FindObject(instance, Rooms[room].lever))
        {
            Unlock(lever, false);
            lever->SetGoState(GO_STATE_ACTIVE);
        }
        if (Creature* frame = FindCreature(instance, Rooms[room].frame))
            instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, frame);
        for (Creature* spark : GetFoes(room, NPC_UNSTABLE_SPARK))
            spark->DespawnOrUnsummon();

        if (_rooms[room ^ 1].stage != ROOM_DONE)
            return;

        if (_pair)
        {
            Win();
            return;
        }

        DCPandaria::SayIfText(me, TEXT_SECOND_PAIR);
        OpenPair(1);
    }

    void UpdateSecond()
    {
        ++_pairTime;
        if (_pairTime >= _timeLimit)
        {
            DCPandaria::SayIfText(me, TEXT_TIME_OUT);
            for (Player* player : GetFighters(me->GetMap(), PlatformCenter, HallRadius))
                Unit::Kill(me, player);
            Fail();
            return;
        }

        me->SetHealth(std::max<uint32>(
            me->CountPctFromMaxHealth(int32((_timeLimit - _pairTime) * 100 / _timeLimit)), 1));
        GuardThePlatform();
        SplitTheBots();
        for (uint8 room = 2 * _pair; room < 2 * _pair + 2; ++room)
        {
            if (_stage != STAGE_RUNNING)
                return;
            if (_rooms[room].stage == ROOM_OPEN)
                WatchRoom(room);
        }
    }

    // Who stays on the platform is hit harder every second.
    void GuardThePlatform()
    {
        for (Player* player : GetFighters(me->GetMap(), PlatformCenter, HallRadius))
        {
            if (player->GetPositionZ() > PlatformFloor && player->IsWithinDist2d(&PlatformCenter, PlatformRadius))
            {
                if (_pairTime > 5)
                    StrikeWith(me, player, SPELL_SYSTEM_BLAST, IsBot(player) ? 0.5f
                        : std::pow(1.05f, float(std::min<uint32>(++_blasts[player->GetGUID()], 100))));
                RemoveAuraFor(player, SPELL_SYSTEM_POINTS);
                continue;
            }

            _blasts.erase(player->GetGUID());
            uint8 const room = RoomOf(player->GetPosition());
            if (room < ROOM_COUNT && _rooms[room].stage == ROOM_OPEN)
                SetCounter(player, SPELL_SYSTEM_POINTS, _rooms[room].points * 100 / PointsPerRoom);
            else
                RemoveAuraFor(player, SPELL_SYSTEM_POINTS);
        }
    }

    // Every bot gets a room: the one with the fewest of its role, then the one with the fewest at all.
    void SplitTheBots()
    {
        uint32 const start = IsRaidOfBots(me->GetMap()) ? 1 : 6;
        if (_pairTime < start || (_pairTime - start) % 5)
            return;

        struct Side
        {
            uint8 room;
            uint32 roles[3] = { 0, 0, 0 };
            uint32 all = 0;
        };
        std::vector<Side> sides;
        for (uint8 room = 2 * _pair; room < 2 * _pair + 2; ++room)
            if (_rooms[room].stage == ROOM_OPEN)
                sides.push_back({ room });
        if (sides.empty())
            return;

        auto const roleOf = [](Player* player) { return IsTank(player) ? 0 : IsHealer(player) ? 1 : 2; };
        auto const count = [&sides, &roleOf](Player* player, uint8 room)
        {
            for (Side& side : sides)
                if (side.room == room)
                {
                    ++side.roles[roleOf(player)];
                    ++side.all;
                    return true;
                }
            return false;
        };

        std::vector<Player*> homeless;
        for (Player* player : GetFighters(me->GetMap(), PlatformCenter, HallRadius))
        {
            if (!IsBot(player))
            {
                count(player, RoomOf(player->GetPosition()));
                continue;
            }

            auto const side = _sides.find(player->GetGUID());
            if (side == _sides.end() || !count(player, side->second))
                homeless.push_back(player);
        }

        for (Player* bot : homeless)
        {
            int const role = roleOf(bot);
            auto const side = std::min_element(sides.begin(), sides.end(), [role](Side const& left, Side const& right)
            {
                return std::make_pair(left.roles[role], left.all) < std::make_pair(right.roles[role], right.all);
            });
            _sides[bot->GetGUID()] = side->room;
            count(bot, side->room);
        }

        for (Player* bot : GetFighters(me->GetMap(), PlatformCenter, HallRadius))
        {
            auto const side = _sides.find(bot->GetGUID());
            if (IsBot(bot) && side != _sides.end() && RoomOf(bot->GetPosition()) != side->second)
                SetDown(bot, Rooms[side->second].landing);
        }
    }

    void SetDown(Player* player, Position const& place)
    {
        Position const goal = PointFrom(place, frand(0.0f, 2.5f), frand(0.0f, 2.0f * float(M_PI)));
        player->NearTeleportTo(goal.GetPositionX(), goal.GetPositionY(), goal.GetPositionZ() + 0.5f,
            place.GetOrientation());
    }

    // In a room without a player the boxes open by themselves: always as many foes as the group can bear.
    void WatchRoom(uint8 room)
    {
        bool const hasHuman = HasHumanIn(me->GetMap(), room);
        if (_rooms[room].points >= PointsPerRoom)
        {
            if (++_rooms[room].fullTime >= (hasHuman ? 25u : 4u))
                PullLever(room);
            return;
        }

        if (hasHuman || GetRoomFighters(me->GetMap(), room).empty())
            return;

        uint32 awake = 0;
        for (Creature* foe : GetFoes(room))
            awake += foe->GetEntry() == NPC_QUILEN_GUARDIANS_MAIN ? 1 : PointsOf(foe->GetEntry());
        if (awake >= (Is25ManRaid() ? 6u : 4u))
            return;

        for (Box const& box : _boxes)
            if (box.room == room && box.points)
                if (GameObject* go = me->GetMap()->GetGameObject(box.guid))
                    if (go->GetGoState() == GO_STATE_READY)
                    {
                        OpenBox(go);
                        return;
                    }
    }

    void Win()
    {
        _stage = STAGE_OVER;
        DCPandaria::SayIfText(me, TEXT_WIN);
        CleanUp();
        instance->SetBossState(DATA_SPOILS_OF_PANDARIA, DONE);
        ReportKill(me);
        CreditEncounter(me, NPC_SPOILS_OF_PANDARIA);
        instance->DoRespawnGameObject(instance->GetGuidData(DATA_SPOILS_CHEST), ChestTime);
        HideStockpile();
        for (Player* player : GetFighters(me->GetMap(), PlatformCenter, HallRadius))
            if (IsBot(player))
                SetDown(player, PointFrom(PlatformCenter, 14.0f, frand(0.0f, 2.0f * float(M_PI))));
    }

    void Fail()
    {
        CleanUp();
        for (RoomRow const& row : Rooms)
        {
            SetGate(row.gate, false);
            SetGate(row.crossGate, false);
        }
        for (Box const& box : _boxes)
            if (GameObject* go = me->GetMap()->GetGameObject(box.guid))
            {
                go->SetGoState(GO_STATE_READY);
                Unlock(go, false);
            }
        instance->SetBossState(DATA_SPOILS_OF_PANDARIA, FAIL);
        // Who is not dead (a game master, somebody who has just come) must not sit behind the gates.
        for (auto const& ref : me->GetMap()->GetPlayers())
            if (Player* player = ref.GetSource())
                if (player->IsAlive() && RoomOf(player->GetPosition()) < ROOM_COUNT)
                    SetDown(player, PointFrom(PlatformCenter, 14.0f, frand(0.0f, 2.0f * float(M_PI))));
        Reset();
    }

    void CleanUp()
    {
        scheduler.CancelAll();
        summons.DespawnAll();
        _blasts.clear();
        me->CombatStop(true);
        me->GetThreatMgr().ClearAllThreat();
        if (IsEngaged())
            EngagementOver();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        for (RoomRow const& row : Rooms)
            if (Creature* frame = FindCreature(instance, row.frame))
            {
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, frame);
                frame->SetFullHealth();
            }
        for (uint32 aura : FightAuras)
            RemoveAuraFromPlayers(me, aura);
    }

    // The big box is gone once its content stands there.
    void HideStockpile()
    {
        if (GameObject* stockpile = FindObject(instance, DATA_SPOILS_STOCKPILE))
            stockpile->SetPhaseMask(HiddenPhase, true);
    }

    Stages _stage = STAGE_WAITING;
    std::array<RoomState, ROOM_COUNT> _rooms;
    std::vector<Box> _boxes;
    std::unordered_map<ObjectGuid, uint8> _sides;
    std::unordered_map<ObjectGuid, uint32> _blasts;
    uint8 _pair = 0;
    uint32 _pairTime = 0;
    uint32 _timeLimit = PairTime;
    uint32 _secondTime = 0;
    uint32 _waitTime = 0;
};

// ---------------------------------------------------------------------------------------------------------------------
// Objects
// ---------------------------------------------------------------------------------------------------------------------

// 220823 - Secured Stockpile of Pandaren Spoils: a name, then what its owner would shout
struct go_soo_spoils_stockpile : public GameObjectAI
{
    go_soo_spoils_stockpile(GameObject* go) : GameObjectAI(go) { }

    bool GossipHello(Player* player, bool reportUse) override
    {
        if (reportUse)
            return false;

        InstanceScript* instance = me->GetInstanceScript();
        if (!instance || instance->GetBossState(DATA_SPOILS_OF_PANDARIA) == IN_PROGRESS
            || instance->GetBossState(DATA_SPOILS_OF_PANDARIA) == DONE
            || !instance->CheckRequiredBosses(DATA_SPOILS_OF_PANDARIA, player))
            return true;

        std::vector<uint32> names = { 0, 1, 2, 3, 4 };
        Acore::Containers::RandomResize(names, 3);
        Ask(player, names);
        return true;
    }

    bool GossipSelect(Player* player, uint32 /*menuId*/, uint32 listId) override
    {
        uint32 const option = player->PlayerTalkClass->GetGossipOptionAction(listId);
        ClearGossipMenuFor(player);
        if (option < PASSWORD_NAMES)
        {
            _password = PasswordOf[option];
            std::vector<uint32> shouts = { 5, 6, 7, 8, 9 };
            std::erase(shouts, _password);
            Acore::Containers::RandomResize(shouts, 2);
            shouts.push_back(_password);
            Acore::Containers::RandomShuffle(shouts);
            Ask(player, shouts);
            return true;
        }

        CloseGossipMenuFor(player);
        if (InstanceScript* instance = me->GetInstanceScript())
            if (option == _password)
                SendAction(FindCreature(instance, DATA_SPOILS_OF_PANDARIA), ACTION_PASSWORD);
        return true;
    }

private:
    void Ask(Player* player, std::vector<uint32> const& options)
    {
        for (uint32 option : options)
            AddGossipItemFor(player, GOSSIP_MENU_PASSWORD, option, GOSSIP_SENDER_MAIN, option);
        SendGossipMenuFor(player, GOSSIP_TEXT_PASSWORD, me->GetGUID());
    }

    uint32 _password = 0;
};

// The boxes, the crates and the levers tell the stockpile who has clicked them.
struct SpoilsObjectAI : public GameObjectAI
{
    SpoilsObjectAI(GameObject* go) : GameObjectAI(go) { }

    bool GossipHello(Player* /*player*/, bool reportUse) override
    {
        if (reportUse)
            return false;

        if (InstanceScript* instance = me->GetInstanceScript())
            if (Creature* stockpile = FindCreature(instance, DATA_SPOILS_OF_PANDARIA))
                if (stockpile->IsAIEnabled)
                    stockpile->AI()->SetGUID(me->GetGUID());
        return true;
    }
};

// 221771, 221772, 221773, 221774 - Defense System Lever
struct go_soo_spoils_lever : public SpoilsObjectAI
{
    go_soo_spoils_lever(GameObject* go) : SpoilsObjectAI(go) { }
};

// All boxes and crates
struct go_soo_spoils_box : public SpoilsObjectAI
{
    go_soo_spoils_box(GameObject* go) : SpoilsObjectAI(go) { }
};

// ---------------------------------------------------------------------------------------------------------------------
// Spells
// ---------------------------------------------------------------------------------------------------------------------

// 142759 - Pulse, 142775 - Nova, 145523 - Animated Strike, 145706 - Throw Explosives, 145718 - Gusting Bomb,
// 145993 - Set to Blow, 146182 - Gusting Crane Kick, 146217 - Keg Toss, 146257 - Path of Blossoms: only players, and
// bots, which do not step aside, lose at most a part of their health
class spell_soo_spoils_blow : public SpellScript
{
    PrepareSpellScript(spell_soo_spoils_blow);

    void Spare()
    {
        if (Unit* target = GetHitUnit())
            SetHitDamage(target->IsPlayer() ? SpareBot(target, GetHitDamage(), 15) : 0);
    }

    void Register() override
    {
        OnHit += SpellHitFn(spell_soo_spoils_blow::Spare);
    }
};

static void KeepOwnRoom(Unit* caster, std::list<WorldObject*>& targets)
{
    uint8 const room = RoomOf(caster->GetPosition());
    targets.remove_if([room](WorldObject* target)
    {
        return !target->IsPlayer() || RoomOf(target->GetPosition()) != room;
    });
}

// 145393 - Matter Scramble: everybody in the golem's room
class spell_soo_spoils_scramble : public SpellScript
{
    PrepareSpellScript(spell_soo_spoils_scramble);

    void KeepRoom(std::list<WorldObject*>& targets)
    {
        KeepOwnRoom(GetCaster(), targets);
    }

    // Bots cannot stand on all marks, and every empty one is a blow
    void Spare()
    {
        if (Unit* target = GetHitUnit())
            SetHitDamage(SpareBot(target, GetHitDamage(), 15));
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_soo_spoils_scramble::KeepRoom, EFFECT_0,
            TARGET_UNIT_DEST_AREA_ENEMY);
        OnHit += SpellHitFn(spell_soo_spoils_scramble::Spare);
    }
};

// 146815 - Supernova: everybody in the spark's room
class spell_soo_spoils_supernova : public SpellScript
{
    PrepareSpellScript(spell_soo_spoils_supernova);

    void KeepRoom(std::list<WorldObject*>& targets)
    {
        KeepOwnRoom(GetCaster(), targets);
    }

    void Spare()
    {
        if (Unit* target = GetHitUnit())
            SetHitDamage(SpareBot(target, GetHitDamage(), 25));
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_soo_spoils_supernova::KeepRoom, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENEMY);
        OnHit += SpellHitFn(spell_soo_spoils_supernova::Spare);
    }
};

// 142983 - Torment: half as strong again with every tick; when it leaves one it jumps to another
class spell_soo_spoils_torment : public AuraScript
{
    PrepareAuraScript(spell_soo_spoils_torment);

    void Hurt(AuraEffect const* effect)
    {
        Unit* target = GetTarget();
        Unit* caster = GetCaster();
        if (!caster || !caster->IsAlive())
        {
            Remove();
            return;
        }

        StrikeFor(caster, target, SPELL_TORMENT_HIT, SpareBot(target, int32(effect->GetAmount() * _growth), 12));
        _growth = std::min(_growth * 1.5f, 100.0f);
        // Nobody of a group of bots may be able to dispel it.
        if (++_ticks >= 8 && IsBot(target))
            Remove(AURA_REMOVE_BY_EXPIRE);
    }

    void Jump(AuraEffect const* /*effect*/, AuraEffectHandleModes /*mode*/)
    {
        AuraRemoveMode const mode = GetTargetApplication()->GetRemoveMode();
        Unit* caster = GetCaster();
        if (!caster || !caster->IsAlive() || (mode != AURA_REMOVE_BY_EXPIRE && mode != AURA_REMOVE_BY_ENEMY_SPELL
            && mode != AURA_REMOVE_BY_DEATH))
            return;

        std::vector<Player*> players = GetRoomFighters(caster->GetMap(), RoomOf(caster->GetPosition()));
        Unit const* last = GetTarget();
        std::erase_if(players, [last](Player* player) { return player == last || HasAuraFor(player, SPELL_TORMENT); });
        if (!players.empty())
            caster->CastSpell(players[urand(0, uint32(players.size()) - 1)], SPELL_TORMENT, true);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_soo_spoils_torment::Hurt, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
        AfterEffectRemove += AuraEffectRemoveFn(spell_soo_spoils_torment::Jump, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY,
            AURA_EFFECT_HANDLE_REAL);
    }

    float _growth = 1.0f;
    uint32 _ticks = 0;
};

static void DropBomb(Unit* carrier, Position const& place)
{
    if (StockpileAI* stockpile = StockpileAI::Find(carrier->GetInstanceScript()))
        stockpile->PlaceTrap(place, SPELL_SET_TO_BLOW_BOMB, 2500ms, 2.0f, SPELL_SET_TO_BLOW_BURST, true);
}

// One bomb less on the carrier's back.
static void TakeBomb(Unit* carrier)
{
    Aura* bombs = GetAuraFor(carrier, SPELL_SET_TO_BLOW_BOMBS);
    if (!bombs)
        return;

    if (bombs->GetCharges() > 1)
        bombs->SetCharges(bombs->GetCharges() - 1);
    else
        bombs->Remove();
}

// 145987 - Set to Blow: five bombs, each of which has to be thrown away in fifteen seconds
class spell_soo_spoils_set_to_blow : public AuraScript
{
    PrepareAuraScript(spell_soo_spoils_set_to_blow);

    void Load(AuraEffect const* /*effect*/, AuraEffectHandleModes /*mode*/)
    {
        SetCharges(5);
    }

    void ThrowForBots(AuraEffect const* effect)
    {
        Unit* carrier = GetTarget();
        if (!IsBot(carrier) || effect->GetTickNumber() % 2)
            return;

        DropBomb(carrier, PointFrom(carrier->GetPosition(), 12.0f, frand(0.0f, 2.0f * float(M_PI))));
        TakeBomb(carrier);
    }

    // What is left goes off on his back.
    void Burst(AuraEffect const* /*effect*/, AuraEffectHandleModes /*mode*/)
    {
        Unit* carrier = GetTarget();
        Unit* caster = GetCaster();
        if (caster && caster->IsAlive() && GetTargetApplication()->GetRemoveMode() == AURA_REMOVE_BY_EXPIRE)
            for (Player* player : GetFighters(carrier->GetMap(), carrier->GetPosition(), 9.0f))
                StrikeSparing(caster, player, SPELL_SET_TO_BLOW_BURST, 15, float(GetCharges()));
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_soo_spoils_set_to_blow::Load, EFFECT_1, SPELL_AURA_PERIODIC_DUMMY,
            AURA_EFFECT_HANDLE_REAL);
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_soo_spoils_set_to_blow::ThrowForBots, EFFECT_1,
            SPELL_AURA_PERIODIC_DUMMY);
        AfterEffectRemove += AuraEffectRemoveFn(spell_soo_spoils_set_to_blow::Burst, EFFECT_1,
            SPELL_AURA_PERIODIC_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 146364 - Throw Bomb: the button of the carrier
class spell_soo_spoils_throw_bomb : public SpellScript
{
    PrepareSpellScript(spell_soo_spoils_throw_bomb);

    void Throw()
    {
        Unit* carrier = GetCaster();
        if (!HasAuraFor(carrier, SPELL_SET_TO_BLOW_BOMBS))
            return;

        WorldLocation const* place = GetExplTargetDest();
        DropBomb(carrier, place ? place->GetPosition() : carrier->GetPosition());
        TakeBomb(carrier);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_soo_spoils_throw_bomb::Throw);
    }
};

// 146068 - Blade of the Hundred Steps: strikes back at the feet of the attacker
class spell_soo_spoils_blade : public AuraScript
{
    PrepareAuraScript(spell_soo_spoils_blade);

    void Strike(AuraEffect const* /*effect*/, ProcEventInfo& eventInfo)
    {
        PreventDefaultAction();
        Unit* carrier = GetTarget();
        Unit* enemy = eventInfo.GetActor() == carrier ? eventInfo.GetActionTarget() : eventInfo.GetActor();
        if (enemy && enemy != carrier)
            carrier->CastSpell(enemy->GetPositionX(), enemy->GetPositionY(), enemy->GetPositionZ(), SPELL_BLADE_STRIKE,
                true);
    }

    void Register() override
    {
        OnEffectProc += AuraEffectProcFn(spell_soo_spoils_blade::Strike, EFFECT_0, SPELL_AURA_DUMMY);
    }
};

// 146099 - Staff of Resonating Water: a wave ahead of the healer, 35 yards long. It hurts enemies and heals friends
// until its water is used up.
class spell_soo_spoils_staff : public AuraScript
{
    PrepareAuraScript(spell_soo_spoils_staff);

    void SendWave(AuraEffect const* effect, ProcEventInfo& /*eventInfo*/)
    {
        PreventDefaultAction();
        Unit* healer = GetTarget();
        float const angle = healer->GetOrientation();
        auto const isInWave = [healer, angle](Unit* unit)
        {
            return healer->IsWithinDist2d(unit, 35.0f) && DistanceToRay(healer->GetPosition(), angle, *unit) < 4.0f;
        };

        if (StockpileAI* stockpile = StockpileAI::Find(healer->GetInstanceScript()))
            for (Creature* foe : stockpile->GetFoes(RoomOf(healer->GetPosition())))
                if (isInWave(foe) && healer->IsValidAttackTarget(foe))
                    healer->CastSpell(foe, SPELL_STAFF_WAVE, true);

        int32 water = effect->GetAmount();
        for (Player* player : GetFighters(healer->GetMap(), healer->GetPosition(), 35.0f))
        {
            int32 const missing = int32(player->GetMaxHealth() - player->GetHealth());
            if (water <= 0)
                break;
            if (missing <= 0 || (player != healer && !isInWave(player)))
                continue;

            healer->CastCustomSpell(SPELL_STAFF_HEAL, SPELLVALUE_BASE_POINT0, std::min(missing, water), player, true);
            water -= missing;
        }
    }

    void Register() override
    {
        OnEffectProc += AuraEffectProcFn(spell_soo_spoils_staff::SendWave, EFFECT_0, SPELL_AURA_PROC_TRIGGER_SPELL);
    }
};

void AddSC_boss_soo_spoils_of_pandaria_dc()
{
    RegisterSoOCreatureAI(boss_soo_spoils_of_pandaria);
    RegisterSoOCreatureAI(npc_soo_spoils_amber_priest);
    RegisterSoOCreatureAI(npc_soo_spoils_wind_wielder);
    RegisterSoOCreatureAI(npc_soo_spoils_bombardier);
    RegisterSoOCreatureAI(npc_soo_spoils_warcaller);
    RegisterSoOCreatureAI(npc_soo_spoils_kunchong);
    RegisterSoOCreatureAI(npc_soo_spoils_swarmer);
    RegisterSoOCreatureAI(npc_soo_spoils_commander);
    RegisterSoOCreatureAI(npc_soo_spoils_golem);
    RegisterSoOCreatureAI(npc_soo_spoils_ritualist);
    RegisterSoOCreatureAI(npc_soo_spoils_stone_mogu);
    RegisterSoOCreatureAI(npc_soo_spoils_urn);
    RegisterSoOCreatureAI(npc_soo_spoils_life_spark);
    RegisterSoOCreatureAI(npc_soo_spoils_quilen);
    RegisterSoOCreatureAI(npc_soo_spoils_warlord);
    RegisterSoOCreatureAI(npc_soo_spoils_statue);
    RegisterSoOCreatureAI(npc_soo_spoils_brewmaster);
    RegisterSoOCreatureAI(npc_soo_spoils_mistweaver);
    RegisterSoOCreatureAI(npc_soo_spoils_windwalker);
    RegisterSoOCreatureAI(npc_soo_spoils_gift);
    RegisterSoOCreatureAI(npc_soo_spoils_unstable_spark);
    RegisterSoOCreatureAI(npc_soo_spoils_lift_hook);
    RegisterSoOGameObjectAI(go_soo_spoils_stockpile);
    RegisterSoOGameObjectAI(go_soo_spoils_lever);
    RegisterSoOGameObjectAI(go_soo_spoils_box);
    RegisterSpellScript(spell_soo_spoils_blow);
    RegisterSpellScript(spell_soo_spoils_scramble);
    RegisterSpellScript(spell_soo_spoils_supernova);
    RegisterSpellScript(spell_soo_spoils_torment);
    RegisterSpellScript(spell_soo_spoils_set_to_blow);
    RegisterSpellScript(spell_soo_spoils_throw_bomb);
    RegisterSpellScript(spell_soo_spoils_blade);
    RegisterSpellScript(spell_soo_spoils_staff);
}
