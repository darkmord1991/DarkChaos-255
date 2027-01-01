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

// DarkChaos: Zul'Gurub of Cataclysm 4.1 (map 859), five players, normal, heroic and Mythic. The raid of level 60 on
// map 309 has its own scripts and is not touched.
// Course of the fights and most places: the TrinityCore 4.3.4 branch "CataTC" (GPL version 2 or later), written anew
// for this core. The four bosses of the Cache of Madness are empty there and are our own.
// Notes: Custom/Custom feature SQLs/worlddb/ZulGurub/02_SCRIPT_NOTES.md

#ifndef DEF_DC_ZULGURUB_CATA_H
#define DEF_DC_ZULGURUB_CATA_H

#include "Creature.h"
#include "CreatureAIImpl.h"
#include "InstanceScript.h"
#include "PassiveAI.h"
#include "Position.h"
#include "ScriptedCreature.h"
#include <array>
#include <functional>

class Map;
class Player;

namespace ZulGurubCata
{
constexpr char const* DataHeader = "ZGC";
#define ZulGurubCataScriptName "instance_zulgurub_zg859"

constexpr uint32 MAP_ZULGURUB_CATA = 859;

// Bots do not step out of what lies on the ground: so much of its damage reaches them
constexpr float BOT_SHARE = 0.45f;

// ---------------------------------------------------------------------------------
// Data
// ---------------------------------------------------------------------------------
enum ZgData : uint32
{
    // Bosses, in the order of their DungeonEncounter rows
    DATA_VENOXIS                = 0,
    DATA_MANDOKIR               = 1,
    DATA_CACHE_OF_MADNESS       = 2,    // one of four: Gri'lek, Hazza'rah, Renataki, Wushoolay
    DATA_KILNARA                = 3,
    DATA_ZANZIL                 = 4,
    DATA_JINDO                  = 5,
    ZG_ENCOUNTER_COUNT          = 6,

    // Objects
    DATA_VENOXIS_DOOR           = 10,
    DATA_MANDOKIR_DOOR,
    DATA_CACHE_DOOR,
    DATA_KILNARA_DOOR,
    DATA_ZANZIL_DOOR,

    // SetData / GetData
    DATA_ARTIFACT,              // SetData: entry of the artifact that a player has set in its place
    DATA_JINDO_OPEN             // GetData: 1 once Jin'do can be fought
};

// What the instance remembers over a reload
enum ZgPersistentData : uint32
{
    PERSIST_CACHE_BOSS          = 0,    // 1 - 4: which of the four it is this time
    PERSIST_RITUAL              = 1,    // 1: the ritual is done, he has come
    ZG_PERSISTENT_COUNT         = 4
};

enum ZgActions : int32
{
    ACTION_WAKE                 = 101,  // panthers, zombies, berserkers
    ACTION_LEAVE                = 102,
    ACTION_JINDO_OPEN           = 103,
    ACTION_CHAIN_BARRIER_BREAK  = 105,
    ACTION_OHGAN_REANIMATED     = 107,
    ACTION_OHGAN_DOWN           = 108,
    ACTION_NIGHTMARE_DONE       = 109
};

// Phases of the map: the second one is the spirit world, and what must not be seen yet
constexpr uint32 PHASE_WORLD  = 1;
constexpr uint32 PHASE_SPIRIT = 2;

// ---------------------------------------------------------------------------------
// Entries: Cataclysm's own; 859000 - 859099 are ours
// ---------------------------------------------------------------------------------
enum ZgCreatures : uint32
{
    // Bosses
    BOSS_VENOXIS                    = 52155,
    BOSS_MANDOKIR                   = 52151,
    BOSS_GRILEK                     = 52258,
    BOSS_HAZZARAH                   = 52271,
    BOSS_RENATAKI                   = 52269,
    BOSS_WUSHOOLAY                  = 52286,
    BOSS_KILNARA                    = 52059,
    BOSS_ZANZIL                     = 52053,
    BOSS_JINDO                      = 52148,

    // Ours: an invisible one that stands at a place and shows a spell
    NPC_ZG_DUMMY                    = 859000,

    // High Priest Venoxis
    NPC_VENOMOUS_EFFUSION_WALKER    = 52302,
    NPC_VENOMOUS_EFFUSION           = 52288,
    NPC_POOL_OF_ACRID_TEARS         = 52197,
    NPC_BLOODVENOM                  = 52525,

    // Bloodlord Mandokir
    NPC_OHGAN                       = 52157,
    NPC_CHAINED_SPIRIT              = 52156,

    // Cache of Madness
    NPC_NIGHTMARE_ILLUSION          = 52284,

    // High Priestess Kilnara
    NPC_PRIDE_OF_BETHEKK            = 52061,
    NPC_WAVE_OF_AGONY_TARGET        = 52160,
    NPC_CAVE_IN_STALKER             = 52387,

    // Zanzil
    NPC_ZANZILI_BERSERKER           = 52054,
    NPC_ZANZILI_ZOMBIE              = 52055,
    NPC_ZANZIL_GAS_STALKER          = 52062,

    // Jin'do the Godbreaker
    NPC_SPIRIT_OF_HAKKAR            = 52222,
    NPC_HAKKARS_CHAINS              = 52430,
    NPC_SPIRIT_PORTAL               = 52532,
    NPC_TWISTED_SPIRIT              = 52624,
    NPC_GURUBASHI_SPIRIT            = 52730,

    // The artifacts of the ritual: those that lie about, and those that shine at the altar
    NPC_ARTIFACT_1                  = 52449,
    NPC_ARTIFACT_2                  = 52451,
    NPC_ARTIFACT_3                  = 52453,
    NPC_ARTIFACT_4                  = 52455,
    NPC_ACTIVE_ARTIFACT_1           = 52446,
    NPC_ACTIVE_ARTIFACT_2           = 52450,
    NPC_ACTIVE_ARTIFACT_3           = 52452,
    NPC_ACTIVE_ARTIFACT_4           = 52454,

    // On the ways between the bosses
    NPC_POISON_PLANT_1              = 52331,
    NPC_POISON_PLANT_2              = 52332,
    NPC_VENOMGUARD_POOL             = 52320,
    NPC_BOULDER_LEFT                = 52351,
    NPC_BOULDER_CENTER              = 52353,
    NPC_BOULDER_RIGHT               = 52354
};

enum ZgObjects : uint32
{
    GO_VENOXIS_COIL                 = 208844,
    GO_ARENA_DOOR                   = 208845,
    GO_CACHE_OF_MADNESS_DOOR        = 208843,
    GO_KILNARA_FORCEFIELD           = 180497,
    GO_ZANZIL_DOOR                  = 208850,
    GO_CAULDRON_BURNING_BLOOD       = 208313,
    GO_CAULDRON_FROSTBURN           = 208314,
    GO_CAULDRON_TOXIC_TORMENT       = 208315
};

// ---------------------------------------------------------------------------------
// Spells: all of them stand here and nowhere else. Where both difficulties have a row of their own, this is the normal
// one; the core exchanges it while casting.
// "at a player": the script decides who is hit and casts this one at him.
// ---------------------------------------------------------------------------------
enum ZgSpells : uint32
{
    // High Priest Venoxis
    SPELL_WORD_OF_HETHISS           = 96560,
    SPELL_WHISPERS_OF_HETHISS       = 96466,
    SPELL_TOXIC_LINK                = 96475,
    SPELL_TOXIC_LINK_AURA           = 96477,
    SPELL_TOXIC_LINK_TENDRIL        = 96476,
    SPELL_TOXIC_LINK_DAMAGE         = 96478,    // at a player
    SPELL_TOXIC_EXPLOSION           = 96489,    // at a player
    SPELL_BLESSING_OF_THE_SNAKE_GOD = 96512,
    SPELL_POOL_MISSILE              = 96515,
    SPELL_POOL_DAMAGE               = 96521,    // at a player
    SPELL_BREATH_OF_HETHISS         = 96509,
    SPELL_BREATH_OF_HETHISS_DAMAGE  = 96744,    // at a player
    SPELL_BLOODVENOM                = 96842,
    SPELL_BLOODVENOM_BEAM           = 97098,
    SPELL_BLOODVENOM_DAMAGE         = 96638,    // at a player
    SPELL_VENOM_WITHDRAWAL          = 96653,
    SPELL_EFFUSION_DAMAGE           = 96685,    // at a player
    SPELL_VENOM_TOTEM               = 96534,
    SPELL_SNAKE_EYES                = 96533,
    SPELL_TOTEM_BEAM_LEFT           = 96536,
    SPELL_TOTEM_BEAM_RIGHT          = 96537,
    SPELL_ALTAR_MISSILE             = 96634,
    SPELL_ALTAR_CLOUD_LOOK          = 1044060,  // also the plants of the valley, which take a part of the damage
    SPELL_ALTAR_CLOUD_DAMAGE        = 1044062,  // at a player

    // Bloodlord Mandokir
    SPELL_DECAPITATE                = 96684,    // at a player
    SPELL_BLOODLETTING              = 96776,
    SPELL_BLOODLETTING_DAMAGE       = 96777,    // at a player
    SPELL_BLOODLETTING_HEAL         = 96778,
    SPELL_REANIMATE_OHGAN           = 96724,
    SPELL_DEVASTATING_SLAM          = 96740,
    SPELL_DEVASTATING_SLAM_LOOK     = 97385,
    SPELL_DEVASTATING_SLAM_DAMAGE   = 96743,    // at a player
    SPELL_MANDOKIR_FRENZY           = 96800,
    SPELL_LEVEL_UP                  = 96662,
    SPELL_REVIVE                    = 96484,
    SPELL_SPIRITS_VENGEANCE         = 96493,
    SPELL_OHGANS_ORDERS             = 96722,
    SPELL_OHGAN_HEART               = 96727,
    SPELL_OHGAN_FEIGN_DEATH         = 96733,

    // Cache of Madness: the ritual
    SPELL_CURSED_PORTAL             = 97081,
    SPELL_SHATTER_ARTIFACT          = 97065,

    // Gri'lek
    SPELL_AVATAR                    = 96618,
    SPELL_GRILEK_PURSUIT            = 96631,
    SPELL_ENTANGLING_ROOTS          = 1044001,
    SPELL_RUPTURE_LINE              = 96619,
    SPELL_RUPTURE_LINE_CRACK        = 96620,
    SPELL_RUPTURE_LINE_DAMAGE       = 96621,    // at a player

    // Hazza'rah
    SPELL_WRATH                     = 96651,
    SPELL_EARTH_SHOCK               = 96650,
    SPELL_AWAKEN_NIGHTMARES         = 96658,
    SPELL_WAKING_NIGHTMARE          = 96757,
    SPELL_CONSUME_SOUL              = 96758,    // at a player

    // Renataki
    SPELL_DEADLY_POISON             = 96648,
    SPELL_VANISH                    = 96639,
    SPELL_AMBUSH                    = 96640,
    SPELL_THOUSAND_BLADES           = 96646,
    SPELL_THOUSAND_BLADES_DAMAGE    = 96644,    // at a player
    SPELL_RENATAKI_FRENZY           = 8269,

    // Wushoolay
    SPELL_FORKED_LIGHTNING          = 96712,
    SPELL_LIGHTNING_CLOUD           = 96710,
    SPELL_LIGHTNING_RUSH            = 96697,
    SPELL_LIGHTNING_ROD             = 96698,
    SPELL_LIGHTNING_ROD_DAMAGE      = 1044063,  // at a player

    // High Priestess Kilnara
    SPELL_KILNARA_SHADOW_BOLT       = 96516,
    SPELL_TEARS_OF_BLOOD            = 96435,
    SPELL_WAIL_OF_SORROW            = 96909,
    SPELL_LASH_OF_ANGUISH           = 96423,
    SPELL_WAVE_OF_AGONY_GATHER      = 96457,
    SPELL_WAVE_OF_AGONY_MISSILE     = 96542,
    SPELL_WAVE_OF_AGONY_DAMAGE      = 96460,    // at a player
    SPELL_DARK_SLUMBER              = 96446,
    SPELL_GAPING_WOUND              = 97357,
    SPELL_CAVE_IN                   = 97380,
    SPELL_CAVE_IN_ROCKS             = 96935,
    SPELL_PRIMAL_BLESSING           = 96559,
    SPELL_RAGE_OF_THE_ANCIENTS      = 96896,
    SPELL_VENGEFUL_SMASH            = 96593,
    SPELL_RAVAGE                    = 96592,
    SPELL_CAMOUFLAGE                = 96594,
    SPELL_CAMOUFLAGE_RAVAGE         = 96700,    // at a player
    SPELL_KILNARA_HOVER_1           = 97428,
    SPELL_KILNARA_HOVER_2           = 97459,

    // Zanzil
    SPELL_VOODOO_BOLT               = 96346,
    SPELL_TERRIBLE_TONIC            = 96348,
    SPELL_ZANZILI_FIRE              = 96914,
    SPELL_ZANZILI_FIRE_LOOK         = 1044061,
    SPELL_ZANZILI_FIRE_DAMAGE       = 96916,    // at a player
    SPELL_RESURRECTION_ELIXIR_RED   = 96319,
    SPELL_RESURRECTION_ELIXIR_BLUE  = 96316,
    SPELL_ELIXIR_MISSILE_RED        = 96470,
    SPELL_ELIXIR_MISSILE_BLUE       = 96317,
    SPELL_GRAVEYARD_GAS             = 96338,
    SPELL_GRAVEYARD_GAS_LOOK        = 97180,
    SPELL_GRAVEYARD_GAS_SOUND       = 96500,
    SPELL_GRAVEYARD_GAS_DAMAGE      = 96335,
    SPELL_BURNING_BLOOD             = 96326,
    SPELL_BURNING_BLOOD_DAMAGE      = 96330,
    SPELL_FROSTBURN_FORMULA         = 96325,
    SPELL_FROSTBURN_FREEZE          = 96331,
    SPELL_TOXIC_TORMENT             = 96328,
    SPELL_POTION_SICKNESS           = 96329,
    SPELL_ZANZIL_PURSUIT            = 96342,
    SPELL_ZANZIL_THUNDERCLAP        = 1044000,
    SPELL_ZANZIL_KNOCK_AWAY         = 96341,

    // Jin'do the Godbreaker
    SPELL_JINDO_WAITS               = 82978,
    SPELL_DRAIN_SPIRIT_ESSENCE      = 97321,
    SPELL_DEADZONE                  = 97170,
    SPELL_SHADOWS_OF_HAKKAR         = 97172,
    SPELL_SHADOWS_OF_HAKKAR_DAMAGE  = 97173,    // at a player
    SPELL_SPIRIT_WORLD              = 96689,
    SPELL_JINDO_VANISH              = 97002,
    SPELL_SHADOW_SPIKE              = 97158,
    SPELL_SHADOW_SPIKE_LOOK         = 97160,
    SPELL_SHADOW_SPIKE_DAMAGE       = 97161,    // at a player
    SPELL_SUMMON_SPIRIT             = 97123,
    SPELL_BRITTLE_BARRIER           = 97417,
    SPELL_HAKKARS_CHAINS_BEAM       = 97022,
    SPELL_HAKKARS_CHAINS_LOOK       = 97091,
    SPELL_BARRIER_BREAKS            = 97032,
    SPELL_SPIRIT_FRENZY             = 97088,
    SPELL_SPIRIT_WARRIORS_GAZE      = 97597,
    SPELL_BODY_SLAM                 = 97198,
    SPELL_BODY_SLAM_DAMAGE          = 97252,    // at a player
    SPELL_HAKKAR_BREAKS_FREE        = 97209,
    SPELL_JINDO_DEAD_TRANSFORM      = 96716,

    // On the ways between the bosses
    SPELL_EXPLODING_BOULDER         = 96836,    // at a player
    SPELL_BERSERKER_THUNDERCLAP     = 1044003,
    SPELL_BERSERKER_KNOCK_AWAY      = 97616,
    SPELL_VENOMGUARD_BREATH         = 96753,
    SPELL_VENOMGUARD_BREATH_DAMAGE  = 96752,    // at a player
    SPELL_VENOMGUARD_POOL           = 96754,
    SPELL_TIKI_TORCH                = 96822,
    SPELL_BONE_VOLLEY               = 96871,
    SPELL_SIGIL_OF_FLAME            = 98006,
    SPELL_SIGIL_OF_FROST            = 98015,
    SPELL_SIGIL_OF_DEATH            = 98018,
    SPELL_TKULU_POISON_BOLT         = 96918
};

// ---------------------------------------------------------------------------------
// Shared helpers (instance_zulgurub_cata.cpp)
// ---------------------------------------------------------------------------------
// The core exchanges a spell for the row of the difficulty while casting, so an aura on a unit and the spell that a
// script hears of carry that id
uint32 GetDifficultySpell(Unit const* unit, uint32 spellId);
bool HasDifficultyAura(Unit const* unit, uint32 spellId);
void RemoveDifficultyAura(Unit* unit, uint32 spellId);
void RemoveAuraFromPlayers(WorldObject const* center, uint32 spellId);

// Some auras never end by themselves. A player who leaves the map with one of them would keep it, so scripts give them
// an end and renew it as long as the fight wants them.
void LimitAura(Unit* unit, uint32 spellId, Milliseconds time);

bool IsBotPlayer(Unit const* unit);

// Nobody but bots is on the map; game masters do not count
bool IsGroupOfBots(Map* map);

// Players of the map, game masters left out; how many of the living ones stand close (within the range)
struct GroupCheck
{
    uint32 living = 0;
    uint32 dead = 0;
    uint32 close = 0;
    uint32 humans = 0;
};
GroupCheck CheckGroup(WorldObject const* center, float range);

// Puts an aura on somebody whatever targets its row allows; it takes the row of the difficulty
void GiveAura(Unit* caster, Unit* target, uint32 spellId, Milliseconds time);

// Living players in the phase of the center within the range who fulfil the condition, no game masters
using PlayerCondition = std::function<bool(Player const*)>;
std::vector<Player*> GetPlayers(WorldObject const* center, float range, PlayerCondition const& condition = nullptr);
Player* SelectRandomPlayer(WorldObject const* center, float range);

// Damage of a spell "at a player": what the row of the difficulty says, or a part of it
void HitPlayer(Creature* caster, Player* target, uint32 spellId, float share = 1.0f);

// The same for everybody who fulfils the condition. Bots get the smaller part. Returns how many were hit.
uint32 HitPlayers(Creature* caster, uint32 spellId, PlayerCondition const& condition, float botShare = BOT_SHARE,
    float share = 1.0f);

// Does he stand on that spot, or in that strip of ground? Height differences up to the height of a room do not count.
bool IsOnSpot(Position const& who, Position const& center, float radius);
bool IsInLane(Position const& who, Position const& from, float angle, float length, float halfWidth);
bool IsInCone(Position const& who, Position const& from, float angle, float arc, float range);

// A point so far away in that direction, on the ground that lies there. No walls are looked at.
Position GetGroundPoint(WorldObject const* object, Position const& from, float angle, float distance);

// An invisible helper at a place, which shows a spell there. Zero: until its summoner calls it back.
Creature* CallDummy(Creature* summoner, Position const& place, Milliseconds time);

// Some marks on the ground last only as long as their missile flies. So a helper stands beside the place, just as far
// away as the missile needs time, and throws it; without him it is the summoner himself.
Creature* CallThrower(Creature* summoner, Position const& place, float angle, float distance);

// What the bosses have in common: the boss frame, the words of a kill and of the death
constexpr uint8 NO_TEXT = 0xFF;

struct ZgBossAI : public BossAI
{
    ZgBossAI(Creature* creature, uint32 bossId, uint8 slayText, uint8 deathText) : BossAI(creature, bossId),
        _encounterId(bossId), _slayText(slayText), _deathText(deathText)
    {
        // The scheduler of BossAI stands still during a cast or channel. What these bosses put on it must come in
        // time, and nothing of it casts into the middle of another spell.
        scheduler.ClearValidator();
    }

    void Reset() override;
    void EnterEvadeMode(EvadeReason why) override;
    void JustDied(Unit* killer) override;
    void KilledUnit(Unit* victim) override;

    // Helpers are summoned by the fight and must not run at the group on their own
    void JustSummoned(Creature* summon) override { summons.Summon(summon); }

protected:
    // false: the bosses before this one still live, and he has just gone back
    bool StartEncounter(Unit* who);

    // A random player who is not the one the boss hits; the victim only if there is nobody else, and that may be
    // nobody at all
    Unit* SelectNonTank(float range = 0.0f);

    // Casts only if there is somebody
    void CastAt(Unit* target, uint32 spellId, bool triggered = false);

    // He looks in that direction and does not turn or walk until he is released: for blows one can step out of
    void HoldFacing(float angle);
    void ReleaseFacing();

private:
    uint32 const _encounterId;
    uint8 const _slayText;
    uint8 const _deathText;
};

// The four bosses of the Cache of Madness are one encounter. The credit in the database stands on the first of them, so
// the other three report it themselves.
struct ZgCacheBossAI : public ZgBossAI
{
    ZgCacheBossAI(Creature* creature, uint8 slayText, uint8 deathText) :
        ZgBossAI(creature, DATA_CACHE_OF_MADNESS, slayText, deathText) { }

    void JustDied(Unit* killer) override;
};

// Pools, portals and the like: they may hurt, but nobody can fight them, and they must not hold anybody in combat.
// They have no enemies, so they can never stand there with a victim that is gone.
struct ZgHazardAI : public NullCreatureAI
{
    explicit ZgHazardAI(Creature* creature) : NullCreatureAI(creature)
    {
        creature->SetReactState(REACT_PASSIVE);
        creature->SetIsCombatDisallowed(true);
    }

    void UpdateAI(uint32 diff) override { scheduler.Update(diff); }
};

// Servants and trash who fight: their spells wait until the last one is out, and they strike in between
struct ZgFighterAI : public ScriptedAI
{
    explicit ZgFighterAI(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override;
    void UpdateAI(uint32 diff) override;

protected:
    virtual void HandleEvent(uint32 eventId) = 0;

    // Any living player of the fight, the victim if there is nobody else
    Unit* SelectAnybody(float range = 50.0f);
};

// Toxic Link (boss_venoxis_cata.cpp): binds two players of the fight until they run apart or its time is over
class ZgToxicLink
{
public:
    explicit ZgToxicLink(Creature* owner) : _owner(owner) { }

    void Start(TaskScheduler& scheduler);
    void Break();

private:
    // false: the link is gone
    bool Hold(bool last);

    Creature* const _owner;         // the creature whose script this is a part of
    std::array<ObjectGuid, 2> _linked;
};

// The berserkers of the Gurubashi and of Zanzil (zulgurub_cata.cpp): they pursue one player for a while. People run;
// where only bots are, they stay with the one who fights them.
struct ZgBerserkerAI : public ZgFighterAI
{
    ZgBerserkerAI(Creature* creature, uint32 thunderclap, uint32 knockAway) : ZgFighterAI(creature),
        _thunderclap(thunderclap), _knockAway(knockAway) { }

    void Reset() override;

protected:
    void HandleEvent(uint32 eventId) override;
    void StartFight();

    // The one who is held to be the tank if nobody can be pursued
    virtual Unit* SelectTank() { return me->GetVictim(); }

private:
    void Pursue();
    void EndPursuit();

    uint32 const _thunderclap;
    uint32 const _knockAway;
    ObjectGuid _pursued;
};

template<class AI, class T>
inline AI* GetZulGurubCataAI(T* obj)
{
    return GetInstanceAI<AI>(obj, ZulGurubCataScriptName);
}

#define RegisterZulGurubCataCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetZulGurubCataAI)
#define RegisterZulGurubCataGameObjectAI(ai_name) RegisterGameObjectAIWithFactory(ai_name, GetZulGurubCataAI)
}

#endif // DEF_DC_ZULGURUB_CATA_H
