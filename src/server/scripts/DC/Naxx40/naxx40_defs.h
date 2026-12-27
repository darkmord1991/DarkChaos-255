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
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#ifndef DEF_DC_NAXX40_DEFS_H
#define DEF_DC_NAXX40_DEFS_H

enum NX40Spells
{
    // Anub'Rekhan
    SPELL_SUMMON_CORPSE_SCRABS_5       = 90001, // Changed from 29105 to Level 60 Mob ID for summon
    SPELL_SUMMON_CORPSE_SCRABS_10      = 90002, // Changed from 29105 to Level 60 Mob ID for summon
    // Grobbulus
    SPELL_BOMBARD_SLIME_40             = 90003, // update summon entry
    // Loatheb
    SPELL_SUMMON_SPORE_40              = 90006,
    // Maexxna
    SPELL_WEB_WRAP_SUMMON_40           = 90007, // custom summon entry: 16486 -> 351075
    // Anub'Rekhan's spikes, used by the boss and by the spikes themselves
    SPELL_PURSUING_IMPALE_40           = 947119,
    SPELL_PURSUED_BY_ANUBREKHAN_40     = 947120
};

enum NX40Data
{
    DATA_HEIGAN_EXIT_GATE_OLD_40       = 4130,
    DATA_HEIGAN_ERUPTION_TUNNEL_40     = 4132,
    DATA_RAZUVIOUS_40                  = 4133
};

enum NX40GOs
{
    GO_HEIGAN_EXIT_GATE_40             = 181496,
    GO_HORSEMEN_CHEST_40               = 361000,
    GO_FROZEN_RUNE_40                  = 361002, // Sapphiron: safe from his breath
    GO_STRATH_GATE_40                  = 176424  // Gate to enter Naxx 40 from Strath
};

enum NX40NPCs
{
    // Anub'Rekhan
    NPC_CORPSE_SCARAB_40               = 351083,
    NPC_CRYPT_GUARD_40                 = 351082,
    NPC_PURSUING_SPIKES_40             = 351108,

    // Faerlina
    NPC_NAXXRAMAS_WORSHIPPER_40        = 351081,
    NPC_NAXXRAMAS_FOLLOWER_40          = 351080,

    // Gluth
    NPC_ZOMBIE_CHOW_40                 = 351069,

    // Thaddius
    NPC_THADDIUS_40                    = 351000,
    NPC_STALAGG_40                     = 351001,
    NPC_FEUGEN_40                      = 351002,

    // Grobbulus
    NPC_FALLOUT_SLIME_40               = 351067,
    NPC_SEWAGE_SLIME_40                = 351071,
    NPC_STICHED_GIANT_40               = 351027,

    // Noth
    NPC_PLAGUED_WARRIOR_40             = 351087,
    NPC_PLAGUED_CHAMPION_40            = 351086,
    NPC_PLAGUED_GUARDIAN_40            = 351085,

    // Razuvious
    NPC_RAZUVIOUS_40                   = 351036,
    NPC_DEATH_KNIGHT_UNDERSTUDY_40     = 351084,
    NPC_OBEDIENCE_CRYSTAL_40           = 351109,

    // Gothik
    NPC_GOTHIK_40                      = 351035,
    NPC_LIVING_TRAINEE_40              = 351043,
    NPC_LIVING_KNIGHT_40               = 351044,
    NPC_LIVING_RIDER_40                = 351045,
    NPC_DEAD_TRAINEE_40                = 351046,
    NPC_DEAD_KNIGHT_40                 = 351050,
    NPC_DEAD_HORSE_40                  = 351051,
    NPC_DEAD_RIDER_40                  = 351052,
    NPC_TRIGGER_40                     = 351047,

    // Maexxna
    NPC_MAEXXNA_40                     = 351006,
    NPC_WEB_WRAP_40                    = 351079, // not used
    NPC_MAEXXNA_SPIDERLING_40          = 351088,

    // Four horseman
    NPC_HIGHLORD_MOGRAINE_40           = 351037,
    NPC_SIR_ZELIEK_40                  = 351038,
    NPC_LADY_BLAUMEUX_40               = 351040,
    NPC_THANE_KORTHAZZ_40              = 351039,

    // Sapphiron
    NPC_SAPPHIRON_40                   = 351018,
    NPC_BLIZZARD_40                    = 351119,

    // Kel'Thuzad
    NPC_KELTHUZAD_40                      = 351019,
    NPC_SOLDIER_OF_THE_FROZEN_WASTES_40   = 351073,
    NPC_UNSTOPPABLE_ABOMINATION_40        = 351074,
    NPC_SOUL_WEAVER_40                    = 351075,
    NPC_GUARDIAN_OF_ICECROWN_40           = 351076,
    NPC_SHADOW_FISSURE_40                 = 351120,
    // Shades of the four wings in his last phase
    NPC_SHADE_ANUBREKHAN_40               = 351110,
    NPC_SHADE_FAERLINA_40                 = 351111,
    NPC_SHADE_NOTH_40                     = 351112,
    NPC_SHADE_HEIGAN_40                   = 351113,
    NPC_SHADE_PATCHWERK_40                = 351114,
    NPC_SHADE_THADDIUS_40                 = 351115,
    NPC_SHADE_RAZUVIOUS_40                = 351116,
    NPC_SHADE_MOGRAINE_40                 = 351117,

    // Frogger
    // NPC_LIVING_POISON_40               = 16027,
    // NPC_NAXXRAMAS_TRIGGER_40           = 16082,
    // NPC_MR_BIGGLESWORTH_40             = 16998,

    // Patchwerk
    NPC_PATCHWERK_40                   = 351028,
    NPC_PATCHWORK_GOLEM_40             = 351021,
    NPC_BILE_RETCHER_40                = 351022,
    NPC_MAD_SCIENTIST_40               = 351023,
    NPC_LIVING_MONSTROSITY_40          = 351024,
    NPC_SURGICAL_ASSIST_40             = 351025,
    NPC_SLUDGE_BELCHER_40              = 351029,

    // Heigan
    NPC_ROTTING_MAGGOT_40              = 351034,
    NPC_DISEASED_MAGGOT_40             = 351033,
    NPC_EYE_STALK_40                   = 351090,

    NPC_ARCHMAGE_TARSIS                = 16381,
};

enum NX40Maps
{
    MAP_NAXX = 2921,  // DC: SoD Naxxramas map
};

enum NX40Graveyards
{
    NAXX40_GRAVEYARD = 15116 // Blackwood Lake on map 751, where the raid's entrance is
};

enum NX40AttunementQuests
{
    NAXX40_ATTUNEMENT_1  = 9121,
    NAXX40_ATTUNEMENT_2  = 9122,
    NAXX40_ATTUNEMENT_3  = 9123,
    NAXX40_ENTRANCE_FLAG = 9378
};

// Outside the four exit portals of the hub; Plaguewood (map 751), next to the teleporter.
constexpr uint32 NAXX40_OUTSIDE_MAP = 751;
constexpr float NAXX40_ENTRANCE[4] = { 3019.34f, -3434.36f, 293.99f, 6.27f };
constexpr float NAXX40_OUTSIDE[4] = { 3113.0f, -3870.5f, 138.6f, 3.2f };

class Group;
class Player;

// Into the hub of map 2921. The core still checks level and raid group.
bool Naxx40TeleportIn(Player* player);

// Naxx40 entry rules, defined in custom_gameobjects_40.cpp.
bool IsAttuned(Player const* player);
// IsAttuned(), or true when DC.Naxx40.RequireAttunement is off.
bool Naxx40MeetsAttunement(Player const* player);
// Leader only, no difficulty-change cooldown, no member in a raid map or zoning.
bool Naxx40CanChangeGroupRaidDifficulty(Player* player, Group* group, bool notify);
// Puts the raid on the 40-man difficulty before an entrance teleport; false means do not teleport.
bool Naxx40PrepareRaidDifficulty(Player* player, bool notify);

#endif
