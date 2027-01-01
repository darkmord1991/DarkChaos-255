/*
 * This file is part of the AzerothCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

// DarkChaos: Zul'Aman as Cataclysm 4.1 changed it (five players, normal and heroic) on our own map 826.
// The level 70 raid on map 568 keeps its own scripts in EasternKingdoms/ZulAman; nothing here touches it.
// Notes: Custom/Custom feature SQLs/worlddb/ZulAman/02_SCRIPT_NOTES.md

#ifndef DEF_DC_ZULAMAN_CATA_H
#define DEF_DC_ZULAMAN_CATA_H

#include "Creature.h"
#include "CreatureAIImpl.h"
#include "InstanceScript.h"
#include "Position.h"
#include "ScriptedCreature.h"

class Player;

namespace ZulAmanCata
{
constexpr char const* DataHeader = "ZAC";
#define ZulAmanCataScriptName "instance_zulaman_za826"

constexpr uint32 MAP_ZA_CATA  = 826;
constexpr uint32 ZONE_ZA_CATA = 3805;

// ---------------------------------------------------------------------------------
// Data
// ---------------------------------------------------------------------------------
enum ZaData : uint32
{
    // Bosses, in the order of their DungeonEncounter rows
    DATA_ZA_AKILZON     = 0,
    DATA_ZA_NALORAKK    = 1,
    DATA_ZA_JANALAI     = 2,
    DATA_ZA_HALAZZI     = 3,
    DATA_ZA_HEXLORD     = 4,
    DATA_ZA_DAAKARA     = 5,
    ZA_ENCOUNTER_COUNT  = 6,

    // Creatures and objects
    DATA_ZA_VOLJIN      = 10,
    DATA_ZA_GONG,
    DATA_ZA_MASSIVE_GATE,
    DATA_ZA_HEXLORD_GATE,
    DATA_ZA_WOODEN_DOOR,
    DATA_ZA_HEXLORD_VOICE,
    DATA_ZA_LOOKOUT,
    DATA_ZA_TEMPEST,
    DATA_ZA_SPIRIT_BEAR,
    DATA_ZA_SPIRIT_LYNX,
    DATA_ZA_SPIRIT_EAGLE,
    DATA_ZA_SPIRIT_DRAGONHAWK,

    // SetData / GetData
    DATA_ZA_RUN,                // SetData IN_PROGRESS starts the timed run
    DATA_ZA_GATE,               // DONE once the ritual of the gong has been finished
    DATA_ZA_WAVE,               // Nalorakk: how many of his four groups are beaten
    DATA_ZA_GAUNTLET,           // the way up to Akil'zon
    DATA_ZA_HOSTAGE_FREED,      // SetData(entry of the hostage)
    DATA_ZA_SAVAGES             // SetData: the savages behind the gate come
};

// What the instance remembers over a reload
enum ZaPersistentData : uint32
{
    PERSIST_ZA_GATE         = 0,
    PERSIST_ZA_RUN          = 1,
    PERSIST_ZA_MINUTES      = 2,
    PERSIST_ZA_WAVE         = 3,
    PERSIST_ZA_COMPANION_A  = 4,
    PERSIST_ZA_COMPANION_B  = 5,
    PERSIST_ZA_HOSTAGE      = 6,    // four rows, one for each of the first four bosses
    ZA_PERSISTENT_COUNT     = 10
};

enum ZaRunState : uint32
{
    ZA_RUN_NONE     = 0,
    ZA_RUN_RUNNING  = 1,
    ZA_RUN_FAILED   = 2,
    ZA_RUN_DONE     = 3
};

enum ZaHostageState : uint32
{
    ZA_HOSTAGE_CAPTIVE  = 0,        // the boss lives, the time runs
    ZA_HOSTAGE_SAVED    = 1,        // the boss died in time
    ZA_HOSTAGE_FREED    = 2,        // out of the cage, the chest is open
    ZA_HOSTAGE_DEAD     = 3
};

enum ZaActions : int32
{
    ACTION_ZA_GONG_STRUCK       = 101,
    ACTION_ZA_GATE_OPENING      = 102,
    ACTION_ZA_CHARGE            = 103,
    ACTION_ZA_HOSTAGE_SAVED     = 104,
    ACTION_ZA_GAUNTLET_START    = 105,
    ACTION_ZA_GAUNTLET_RESET    = 106,
    ACTION_ZA_HOSTAGE_FREE      = 107,
    ACTION_ZA_BLAST             = 109,
    ACTION_ZA_MERGE             = 110,
    ACTION_ZA_COMPANION_DIED    = 111
};

// ---------------------------------------------------------------------------------
// Entries: 7,400,000 + the Cataclysm entry, creatures and objects alike
// ---------------------------------------------------------------------------------
constexpr uint32 ZA_ENTRY = 7400000;

enum ZaCreatures : uint32
{
    // Bosses
    BOSS_ZA_AKILZON                 = 23574 + ZA_ENTRY,
    BOSS_ZA_NALORAKK                = 23576 + ZA_ENTRY,
    BOSS_ZA_HALAZZI                 = 23577 + ZA_ENTRY,
    BOSS_ZA_JANALAI                 = 23578 + ZA_ENTRY,
    BOSS_ZA_HEXLORD                 = 24239 + ZA_ENTRY,
    BOSS_ZA_DAAKARA                 = 23863 + ZA_ENTRY,

    // Akil'zon
    NPC_ZA_SOARING_EAGLE            = 24858 + ZA_ENTRY,
    NPC_ZA_AMANI_KIDNAPPER          = 52638 + ZA_ENTRY,

    // Nalorakk
    NPC_ZA_AXE_THROWER              = 23542 + ZA_ENTRY,
    NPC_ZA_WARBRINGER               = 23580 + ZA_ENTRY,
    NPC_ZA_MEDICINE_MAN             = 23581 + ZA_ENTRY,
    NPC_ZA_TRIBESMAN                = 23582 + ZA_ENTRY,

    // Jan'alai
    NPC_ZA_FIRE_WALL_TRIGGER        = 21252 + ZA_ENTRY,
    NPC_ZA_HATCHLING                = 23598 + ZA_ENTRY,
    NPC_ZA_DRAGONHAWK_EGG           = 23817 + ZA_ENTRY,
    NPC_ZA_HATCHER_RIGHT            = 23818 + ZA_ENTRY,
    NPC_ZA_HATCHER_LEFT             = 24504 + ZA_ENTRY,
    NPC_ZA_FIRE_BOMB                = 23920 + ZA_ENTRY,

    // Halazzi
    NPC_ZA_SPIRIT_OF_THE_LYNX       = 24143 + ZA_ENTRY,
    NPC_ZA_LIGHTNING_TOTEM          = 24224 + ZA_ENTRY,
    NPC_ZA_WATER_TOTEM              = 52755 + ZA_ENTRY,

    // Hex Lord Malacrass
    NPC_ZA_HEXLORD_VOICE            = 24363 + ZA_ENTRY,
    NPC_ZA_ALYSON_ANTILLE           = 24240 + ZA_ENTRY,
    NPC_ZA_THURG                    = 24241 + ZA_ENTRY,
    NPC_ZA_SLITHER                  = 24242 + ZA_ENTRY,
    NPC_ZA_LORD_RAADAN              = 24243 + ZA_ENTRY,
    NPC_ZA_GAZAKROTH                = 24244 + ZA_ENTRY,
    NPC_ZA_FENSTALKER               = 24245 + ZA_ENTRY,
    NPC_ZA_DARKHEART                = 24246 + ZA_ENTRY,
    NPC_ZA_KORAGG                   = 24247 + ZA_ENTRY,
    NPC_ZA_FIRE_NOVA_TOTEM          = 24320 + ZA_ENTRY,
    NPC_ZA_BLOOD_WORM               = 52827 + ZA_ENTRY,

    // Daakara
    NPC_ZA_LYNX_SPIRIT              = 23877 + ZA_ENTRY,
    NPC_ZA_BEAR_SPIRIT              = 23878 + ZA_ENTRY,
    NPC_ZA_DRAGONHAWK_SPIRIT        = 23879 + ZA_ENTRY,
    NPC_ZA_EAGLE_SPIRIT             = 23880 + ZA_ENTRY,
    NPC_ZA_AMANI_LYNX               = 52839 + ZA_ENTRY,
    NPC_ZA_FEATHER_VORTEX           = 24136 + ZA_ENTRY,
    NPC_ZA_COLUMN_OF_FIRE           = 24187 + ZA_ENTRY,

    // Entrance, gate and the ways between the bosses
    NPC_ZA_VOLJIN                   = 52924 + ZA_ENTRY,
    NPC_ZA_GUARDIAN                 = 23597 + ZA_ENTRY,
    NPC_ZA_SAVAGE                   = 23889 + ZA_ENTRY,
    NPC_ZA_SCOUT                    = 23586 + ZA_ENTRY,
    NPC_ZA_REINFORCEMENT            = 23587 + ZA_ENTRY,
    NPC_ZA_WORLD_TRIGGER            = 22515 + ZA_ENTRY,
    NPC_ZA_LOOKOUT                  = 24175 + ZA_ENTRY,
    NPC_ZA_TEMPEST                  = 24549 + ZA_ENTRY,
    NPC_ZA_EAGLE_TRIGGER            = 24223 + ZA_ENTRY,
    NPC_ZA_AMANI_EAGLE              = 24159 + ZA_ENTRY,
    NPC_ZA_WARRIOR                  = 24225 + ZA_ENTRY,

    // Hostages and what is left of them
    NPC_ZA_HAZLEK                   = 52939 + ZA_ENTRY,
    NPC_ZA_HAZLEK_CORPSE            = 52940 + ZA_ENTRY,
    NPC_ZA_BAKKALZU                 = 52941 + ZA_ENTRY,
    NPC_ZA_BAKKALZU_CORPSE          = 52942 + ZA_ENTRY,
    NPC_ZA_NORKANI                  = 52943 + ZA_ENTRY,
    NPC_ZA_NORKANI_CORPSE           = 52944 + ZA_ENTRY,
    NPC_ZA_KASHA                    = 52945 + ZA_ENTRY,
    NPC_ZA_KASHA_CORPSE             = 52946 + ZA_ENTRY
};

enum ZaObjects : uint32
{
    GO_ZA_LYNX_TEMPLE_EXIT          = 186303 + ZA_ENTRY,
    GO_ZA_LYNX_TEMPLE_ENTRANCE      = 186304 + ZA_ENTRY,
    GO_ZA_HEXLORD_ENTRANCE          = 186305 + ZA_ENTRY,
    GO_ZA_WOODEN_DOOR               = 186306 + ZA_ENTRY,
    GO_ZA_MASSIVE_GATE              = 186728 + ZA_ENTRY,
    GO_ZA_WIND_DOOR                 = 186858 + ZA_ENTRY,
    GO_ZA_FIRE_DOOR                 = 186859 + ZA_ENTRY,
    GO_ZA_TORCH_BEAR                = 186860 + ZA_ENTRY,
    GO_ZA_TORCH_EAGLE               = 187035 + ZA_ENTRY,
    GO_ZA_TORCH_DRAGONHAWK          = 187036 + ZA_ENTRY,
    GO_ZA_TORCH_LYNX                = 187037 + ZA_ENTRY,
    GO_ZA_STRANGE_GONG              = 187359 + ZA_ENTRY,

    GO_ZA_HAZLEK_CAGE               = 187377 + ZA_ENTRY,
    GO_ZA_HAZLEK_TRUNK              = 186648 + ZA_ENTRY,
    GO_ZA_BAKKALZU_CAGE             = 187378 + ZA_ENTRY,
    GO_ZA_BAKKALZU_SATCHEL          = 187021 + ZA_ENTRY,
    GO_ZA_NORKANI_CAGE              = 187379 + ZA_ENTRY,
    GO_ZA_NORKANI_PACKAGE           = 186667 + ZA_ENTRY,
    GO_ZA_KASHA_CAGE                = 187380 + ZA_ENTRY,
    GO_ZA_KASHA_BAG                 = 186672 + ZA_ENTRY,

    // Made by the spell 483444 of the Hex Lord; its own trap spell is 483446
    GO_ZA_EXPLOSIVE_TRAP            = 186668 + ZA_ENTRY
};

// ---------------------------------------------------------------------------------
// Spells: all of them stand here and nowhere else
// ---------------------------------------------------------------------------------
// Most spells of this place exist in our Spell.dbc with the amounts of the level 70 raid, and map 568 still uses them.
// So whatever differs from Cataclysm is a copy of its own: Cataclysm id + ZA_SPELL_COPY. Ids that are free here and ids
// whose row is the same in both versions keep their number.
constexpr uint32 ZA_SPELL_COPY = 440000;

enum ZaSpells : uint32
{
    // Several
    SPELL_ZA_BERSERK                = 45078,
    SPELL_ZA_ENRAGE_TRASH           = 8599,
    SPELL_ZA_SPIRIT_VISUAL          = 42466,

    // Gong, gate and the ways between the bosses
    SPELL_ZA_BANGING_THE_GONG       = 45225,
    SPELL_ZA_REND                   = 43246 + ZA_SPELL_COPY,
    SPELL_ZA_ALERT_DRUMS            = 42177,
    SPELL_ZA_SHOOT                  = 16496 + ZA_SPELL_COPY,
    SPELL_ZA_MULTI_SHOT             = 43205 + ZA_SPELL_COPY,
    SPELL_ZA_THUNDERCLAP_TEMPEST    = 44033 + ZA_SPELL_COPY,
    SPELL_ZA_CHAIN_LIGHTNING_TEMPEST = 97496,
    SPELL_ZA_HAMSTRING              = 9080,
    SPELL_ZA_SUNDER_ARMOR           = 11971,
    SPELL_ZA_ANCIENT_GUARDIAN       = 97978,

    // Akil'zon
    SPELL_ZA_STATIC_DISRUPTION      = 43622 + ZA_SPELL_COPY,
    SPELL_ZA_CALL_LIGHTNING         = 43661 + ZA_SPELL_COPY,
    SPELL_ZA_GUST_OF_WIND           = 43621,
    SPELL_ZA_GUST_OF_WIND_HEROIC    = 97319,
    SPELL_ZA_ELECTRICAL_STORM       = 43648 + ZA_SPELL_COPY,
    SPELL_ZA_ELECTRICAL_STORM_EYE   = 44007,
    SPELL_ZA_ELECTRICAL_ARC_1       = 43653,
    SPELL_ZA_ELECTRICAL_ARC_2       = 43654,
    SPELL_ZA_ELECTRICAL_ARC_3       = 43655,
    SPELL_ZA_ELECTRICAL_ARC_4       = 43656,
    SPELL_ZA_ELECTRICAL_ARC_5       = 43659,
    SPELL_ZA_EAGLE_SWOOP            = 44732 + ZA_SPELL_COPY,
    SPELL_ZA_PLUCKED                = 97318,

    // Nalorakk
    SPELL_ZA_BRUTAL_STRIKE          = 42384 + ZA_SPELL_COPY,
    SPELL_ZA_SURGE                  = 42402 + ZA_SPELL_COPY,
    SPELL_ZA_BEAR_SHAPE             = 42377,
    SPELL_ZA_LACERATING_SLASH       = 42395 + ZA_SPELL_COPY,
    SPELL_ZA_REND_FLESH             = 42397 + ZA_SPELL_COPY,
    SPELL_ZA_DEAFENING_ROAR         = 42398 + ZA_SPELL_COPY,

    // Jan'alai
    SPELL_ZA_FLAME_BREATH           = 43140 + ZA_SPELL_COPY,
    SPELL_ZA_FLAME_BREATH_GROUND    = 97497,
    SPELL_ZA_SUMMON_PLAYER          = 43097,
    SPELL_ZA_FIRE_BOMB_CHANNEL      = 42621,
    SPELL_ZA_FIRE_BOMB_THROW        = 42628,
    SPELL_ZA_FIRE_BOMB_DUMMY        = 42629,
    SPELL_ZA_FIRE_BOMB_DAMAGE       = 42630 + ZA_SPELL_COPY,
    SPELL_ZA_FIRE_WALL              = 43113 + ZA_SPELL_COPY,
    SPELL_ZA_HATCH_ALL_EGGS         = 43144,
    SPELL_ZA_HATCH_EGGS             = 42471 + ZA_SPELL_COPY,
    SPELL_ZA_FRENZY                 = 44779,
    SPELL_ZA_FLAME_BUFFET           = 43299 + ZA_SPELL_COPY,

    // Halazzi
    SPELL_ZA_SABER_LASH             = 43267,
    SPELL_ZA_ENRAGE_LYNX            = 43139,
    SPELL_ZA_TRANSFIGURE            = 44054 + ZA_SPELL_COPY,
    SPELL_ZA_TRANSFIGURE_TROLL      = 43573,
    SPELL_ZA_TRANSFORM_VISUAL       = 43615,
    SPELL_ZA_FLAME_SHOCK            = 43303 + ZA_SPELL_COPY,
    SPELL_ZA_EARTH_SHOCK            = 43305 + ZA_SPELL_COPY,
    SPELL_ZA_SHRED_ARMOR            = 43243 + ZA_SPELL_COPY,
    SPELL_ZA_LYNX_FLURRY            = 43290,
    SPELL_ZA_LIGHTNING              = 43301 + ZA_SPELL_COPY,
    SPELL_ZA_REFRESHING_STREAM      = 97502,

    // Hex Lord Malacrass
    SPELL_ZA_SPIRIT_BOLTS           = 43383 + ZA_SPELL_COPY,
    SPELL_ZA_SIPHON_SOUL            = 43501,
    SPELL_ZA_DRAIN_POWER            = 44131 + ZA_SPELL_COPY,
    // ... warrior
    SPELL_ZA_WR_MORTAL_STRIKE       = 43441,
    SPELL_ZA_WR_HEROIC_LEAP_LAND    = 97524,
    SPELL_ZA_WR_SPELL_REFLECT       = 43443,
    // ... paladin
    SPELL_ZA_PA_CONSECRATION        = 43429 + ZA_SPELL_COPY,
    SPELL_ZA_PA_AVENGING_WRATH      = 43430,
    SPELL_ZA_PA_HOLY_LIGHT          = 43451 + ZA_SPELL_COPY,
    // ... hunter
    SPELL_ZA_HU_EXPLOSIVE_TRAP      = 43444 + ZA_SPELL_COPY,
    SPELL_ZA_HU_FREEZING_TRAP       = 43447,
    SPELL_ZA_HU_SNAKE_TRAP          = 43449,
    // ... rogue
    SPELL_ZA_RO_SMOKE_BOMB          = 97643,
    SPELL_ZA_RO_WOUND_POISON        = 43461 + ZA_SPELL_COPY,
    SPELL_ZA_RO_SLICE_AND_DICE      = 43547,
    // ... priest
    SPELL_ZA_PR_FLASH_HEAL          = 43431 + ZA_SPELL_COPY,
    SPELL_ZA_PR_PSYCHIC_SCREAM      = 43432,
    SPELL_ZA_PR_LEAP_OF_FAITH       = 97817,
    SPELL_ZA_PR_SHADOW_WORD_PAIN    = 97642,
    // ... death knight
    SPELL_ZA_DK_PLAGUE_STRIKE       = 61600 + ZA_SPELL_COPY,
    SPELL_ZA_DK_DEATH_AND_DECAY     = 61603 + ZA_SPELL_COPY,
    SPELL_ZA_DK_BLOOD_WORM_BURST    = 97630,
    // ... shaman
    SPELL_ZA_SH_CHAIN_LIGHTNING     = 43435 + ZA_SPELL_COPY,
    SPELL_ZA_SH_FIRE_NOVA           = 43464 + ZA_SPELL_COPY,
    SPELL_ZA_SH_HEALING_WAVE        = 43548 + ZA_SPELL_COPY,
    // ... mage
    SPELL_ZA_MG_FROST_NOVA          = 43426 + ZA_SPELL_COPY,
    SPELL_ZA_MG_ICE_LANCE           = 43427 + ZA_SPELL_COPY,
    SPELL_ZA_MG_FROSTBOLT           = 43428 + ZA_SPELL_COPY,
    // ... warlock
    SPELL_ZA_WL_BANE_OF_DOOM        = 43439 + ZA_SPELL_COPY,
    SPELL_ZA_WL_RAIN_OF_FIRE        = 43440 + ZA_SPELL_COPY,
    SPELL_ZA_WL_UNSTABLE_AFFLICTION = 43522 + ZA_SPELL_COPY,
    SPELL_ZA_WL_UNSTABLE_DISPEL     = 43523,
    // ... druid
    SPELL_ZA_DR_TYPHOON             = 97637,
    SPELL_ZA_DR_LIFEBLOOM           = 43421 + ZA_SPELL_COPY,
    SPELL_ZA_DR_LIFEBLOOM_HEAL      = 43422 + ZA_SPELL_COPY,
    SPELL_ZA_DR_MOONFIRE            = 43545 + ZA_SPELL_COPY,
    // ... his companions
    SPELL_ZA_ARCANE_TORRENT         = 33390,
    SPELL_ZA_FLASH_HEAL             = 43575 + ZA_SPELL_COPY,
    SPELL_ZA_DISPEL_MAGIC           = 43577,
    SPELL_ZA_CLEAVE                 = 15496,
    SPELL_ZA_BLOODLUST              = 43578,
    SPELL_ZA_VENOM_SPIT             = 43579 + ZA_SPELL_COPY,
    SPELL_ZA_DEADLY_POISON          = 43580,
    SPELL_ZA_FLAME_BREATH_RAADAN    = 43582 + ZA_SPELL_COPY,
    SPELL_ZA_THUNDERCLAP            = 43583 + ZA_SPELL_COPY,
    SPELL_ZA_FIREBOLT               = 43584 + ZA_SPELL_COPY,
    SPELL_ZA_VOLATILE_INFECTION     = 43586 + ZA_SPELL_COPY,
    SPELL_ZA_PSYCHIC_WAIL           = 43590 + ZA_SPELL_COPY,
    SPELL_ZA_MIGHTY_BLOW            = 43592,
    SPELL_ZA_COLD_STARE             = 43593,

    // Daakara
    SPELL_ZA_SPIRIT_BEAM            = 47767,
    SPELL_ZA_GRIEVOUS_THROW         = 43093 + ZA_SPELL_COPY,
    SPELL_ZA_WHIRLWIND              = 17207 + ZA_SPELL_COPY,
    SPELL_ZA_SHAPE_OF_THE_BEAR      = 42594 + ZA_SPELL_COPY,
    SPELL_ZA_SHAPE_OF_THE_EAGLE     = 42606,
    SPELL_ZA_SHAPE_OF_THE_LYNX      = 42607 + ZA_SPELL_COPY,
    SPELL_ZA_SHAPE_OF_THE_DRAGON    = 42608,
    SPELL_ZA_CREEPING_PARALYSIS     = 43095 + ZA_SPELL_COPY,
    SPELL_ZA_OVERPOWER              = 43456 + ZA_SPELL_COPY,
    SPELL_ZA_CLAW_RAGE_CHARGE       = 42583 + ZA_SPELL_COPY,
    SPELL_ZA_CLAW_RAGE              = 43150 + ZA_SPELL_COPY,
    SPELL_ZA_LYNX_RUSH              = 43153 + ZA_SPELL_COPY,
    SPELL_ZA_FERAL_SWIPE            = 43357 + ZA_SPELL_COPY,
    SPELL_ZA_ENERGY_STORM           = 43983 + ZA_SPELL_COPY,
    SPELL_ZA_ZAP                    = 43137 + ZA_SPELL_COPY,
    SPELL_ZA_FEATHER_CYCLONE_VISUAL = 97835,
    SPELL_ZA_FEATHER_CYCLONE        = 43120 + ZA_SPELL_COPY,
    SPELL_ZA_SWEEPING_WINDS         = 97647,
    SPELL_ZA_FLAME_WHIRL            = 43213 + ZA_SPELL_COPY,
    SPELL_ZA_DAAKARA_BREATH         = 43215 + ZA_SPELL_COPY,
    SPELL_ZA_PILLAR_OF_FIRE_VISUAL  = 43541,
    SPELL_ZA_PILLAR_OF_FIRE         = 43218 + ZA_SPELL_COPY
};

// ---------------------------------------------------------------------------------
// Hostages
// ---------------------------------------------------------------------------------
struct ZaHostageInfo
{
    uint32 bossId;
    uint32 entry;
    uint32 corpse;
    uint32 cage;
    uint32 chest;
    Position spawn;
    Position corpsePos;
    Position exit;          // one step out of the cage
    Position atChest;       // in front of the things
};

ZaHostageInfo const* GetHostageInfo(uint32 entry);

// ---------------------------------------------------------------------------------
// Shared helpers (instance_zulaman_cata.cpp)
// ---------------------------------------------------------------------------------
// The core exchanges a spell for the row of the difficulty while casting, so the aura on a unit carries that id
bool HasDifficultyAura(Unit const* unit, uint32 spellId);
void RemoveDifficultyAura(Unit* unit, uint32 spellId);

bool IsBotPlayer(Unit const* unit);

// Living players of the map, game masters left out; how many of them stand close (within the range)
struct ZaGroupCheck
{
    uint32 living = 0;
    uint32 dead = 0;
    uint32 close = 0;
    uint32 humans = 0;

    bool AllNear() const { return living && !dead && close == living; }
};
ZaGroupCheck CheckGroup(WorldObject const* center, float range);

// What the six bosses have in common: the boss frame, the words of a kill and of the death
struct ZaBossAI : public BossAI
{
    ZaBossAI(Creature* creature, uint32 bossId, uint8 slayText, uint8 deathText) : BossAI(creature, bossId),
        _encounterId(bossId), _slayText(slayText), _deathText(deathText) { }

    void EnterEvadeMode(EvadeReason why) override;
    void JustDied(Unit* killer) override;
    void KilledUnit(Unit* victim) override;

    // Helpers are summoned by the fight and must not run at the group on their own
    void JustSummoned(Creature* summon) override { summons.Summon(summon); }

protected:
    // false: the bosses before this one still live, and he has just gone back
    bool StartEncounter(Unit* who);

    // A random player who is not the one the boss hits; the victim only if there is nobody else
    Unit* SelectNonTank(float range = 0.0f);

    // For the charge of Nalorakk and Daakara: the most distant player. Its mark makes a second charge deadly,
    // and only people who talk to each other can take turns; so in normal mode, and for bots always, somebody who
    // still has the mark is passed over.
    Unit* SelectSurgeTarget();

private:
    uint32 const _encounterId;
    uint8 const _slayText;
    uint8 const _deathText;
};

template<class AI, class T>
inline AI* GetZulAmanCataAI(T* obj)
{
    return GetInstanceAI<AI>(obj, ZulAmanCataScriptName);
}

#define RegisterZulAmanCataCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetZulAmanCataAI)
}

#endif // DEF_DC_ZULAMAN_CATA_H
