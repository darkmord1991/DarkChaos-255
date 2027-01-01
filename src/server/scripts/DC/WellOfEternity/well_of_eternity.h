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

// DarkChaos: Well of Eternity of Cataclysm 4.3 (map 939), five players, normal, heroic and Mythic. Cataclysm had it on
// heroic only.
// Course of the fights and most places: ArgusCore and Legends-of-Azeroth (GPL version 2 or later), written anew for
// this core.
// Notes: Custom/Custom feature SQLs/worlddb/HourOfTwilight/06_SCRIPT_NOTES_WELL_OF_ETERNITY.md

#ifndef DEF_DC_WELL_OF_ETERNITY_H
#define DEF_DC_WELL_OF_ETERNITY_H

#include "Creature.h"
#include "CreatureAIImpl.h"
#include "InstanceScript.h"
#include "PassiveAI.h"
#include "Position.h"
#include "ScriptedCreature.h"
#include "TaskScheduler.h"
#include <functional>
#include <vector>

class Map;
class Player;

namespace WellOfEternity
{
constexpr char const* DataHeader = "WOE";
#define WellOfEternityScriptName "instance_well_of_eternity"

constexpr uint32 MAP_WELL_OF_ETERNITY = 939;

// Bots do not step out of what lies on the ground: so much of its damage reaches them
constexpr float BOT_SHARE = 0.45f;
constexpr float GROUND_BOT_SHARE = 0.25f;

// ---------------------------------------------------------------------------------
// Data
// ---------------------------------------------------------------------------------
enum WoeData : uint32
{
    // Bosses, in the order of their DungeonEncounter rows
    DATA_PEROTHARN              = 0,
    DATA_AZSHARA                = 1,
    DATA_MANNOROTH              = 2,
    WOE_ENCOUNTER_COUNT         = 3,

    // Creatures: the instance calls them, there is exactly one of each
    DATA_ILLIDAN                = 10,   // 55500, from the terrace to Peroth'arn
    DATA_ILLIDAN_WELL,                  // 55532, at the Well
    DATA_TYRANDE,
    DATA_MALFURION,
    DATA_VAROTHEN,
    DATA_PEROTHARN_TERRACE,             // looks like him and speaks on the terrace

    // SetData / GetData
    DATA_STEPS                  = 20,   // bits, see WoeSteps; SetData adds them
    DATA_ILLIDAN_POINT,                 // so many points of Illidan's way lie behind him
    DATA_WELL_POINT,                    // the same at the Well
    DATA_BOSSES_SEEN                    // bits: this boss has shown himself, so he does not hide again
};

// What has been done on the way
enum WoeSteps : uint32
{
    STEP_ENTRY_OPEN             = 0x01, // the first Legion Demon is dead, the way from the terrace is free
    STEP_CRYSTAL_1              = 0x02,
    STEP_CRYSTAL_2              = 0x04,
    STEP_CRYSTAL_3              = 0x08,
    STEP_SECOND_DEMON           = 0x10, // the one before the third crystal
    STEP_QUEEN_REACHED          = 0x20,
    STEP_ALL_CRYSTALS           = STEP_CRYSTAL_1 | STEP_CRYSTAL_2 | STEP_CRYSTAL_3
};

constexpr uint32 CRYSTAL_COUNT = 3;

[[nodiscard]] constexpr uint32 GetCrystalStep(uint32 crystal) { return uint32(STEP_CRYSTAL_1) << crystal; }

// What the instance remembers over a reload
enum WoePersistentData : uint32
{
    PERSIST_STEPS               = 0,
    PERSIST_ILLIDAN_POINT       = 1,
    PERSIST_WELL_POINT          = 2,
    PERSIST_BOSSES_SEEN         = 3,
    WOE_PERSISTENT_COUNT        = 4
};

enum WoeActions : int32
{
    // To a boss
    ACTION_SHOW                 = 101,  // Illidan has called him

    // To the Illidan of the courtyard
    ACTION_COUNTER              = 110,  // Peroth'arn drains the group: he breaks it
    ACTION_HUNT                 = 111,  // Peroth'arn cannot be seen
    ACTION_HUNT_ENDS            = 112,

    // To the Illidan of the Well
    ACTION_GIFT_OF_SARGERAS     = 120,

    // To Tyrande
    ACTION_BIND                 = 130,  // she can do nothing until she is free
    ACTION_FREE                 = 131,
    ACTION_HAND_OF_ELUNE        = 132,
    ACTION_WRATH_OF_ELUNE       = 133,

    // To a magus of the queen, and to Varo'then
    ACTION_ENGAGE               = 140
};

// Phases of the map: the second one holds what must not be seen yet
constexpr uint32 PHASE_WORLD  = 1;
constexpr uint32 PHASE_HIDDEN = 2;

// Friend of all players and enemy of all monsters; Cataclysm's own, exists in our FactionTemplate
constexpr uint32 FACTION_COMPANION = 2141;

// Seconds
constexpr uint32 LONGEST_WAIT = 60;         // Illidan waits for nobody longer than that
constexpr uint32 LONGEST_FIGHT = 180;       // on the way; somebody may be held in combat by something nobody sees

// ---------------------------------------------------------------------------------
// Entries: Cataclysm's own; 939000 - 939099 are ours
// ---------------------------------------------------------------------------------
enum WoeCreatures : uint32
{
    // Bosses
    BOSS_PEROTHARN                  = 55085,
    BOSS_QUEEN_AZSHARA              = 54853,
    BOSS_MANNOROTH                  = 54969,

    // Friends
    NPC_ILLIDAN                     = 55500,
    NPC_ILLIDAN_WELL                = 55532,
    NPC_TYRANDE                     = 55524,
    NPC_MALFURION                   = 55570,
    NPC_NOZDORMU                    = 55624,
    NPC_CHROMIE                     = 57913,    // where Mannoroth has fallen

    // Ours: an invisible one that stands at a place and shows a spell, and the Peroth'arn of the terrace
    NPC_WOE_DUMMY                   = 939000,
    NPC_PEROTHARN_TERRACE           = 939001,

    // The courtyard
    NPC_LEGION_DEMON                = 55503,
    NPC_LEGION_DEMON_MARCHING       = 54500,
    NPC_CORRUPTED_ARCANIST          = 55654,
    NPC_DREADLORD_DEFENDER          = 55656,
    NPC_GUARDIAN_DEMON              = 54927,
    NPC_LEGION_PORTAL               = 54513,
    NPC_CRYSTAL_STALKER             = 55965,
    NPC_CRYSTAL_SPARK               = 55917,
    NPC_PORTAL_CONNECTOR_1          = 55541,
    NPC_PORTAL_CONNECTOR_2          = 55542,
    NPC_PORTAL_CONNECTOR_3          = 55543,

    // Peroth'arn
    NPC_FEL_FLAMES                  = 57329,
    NPC_EYE_OF_PEROTHARN            = 55868,

    // The palace
    NPC_ETERNAL_CHAMPION            = 54612,
    NPC_EYE_OF_THE_LEGION           = 54747,
    NPC_HIGHMISTRESS_FROST          = 54589,
    NPC_HIGHMISTRESS_FIRE           = 56579,
    NPC_ROYAL_HANDMAIDEN            = 54645,

    // Queen Azshara
    NPC_MAGUS_FIRE                  = 54882,
    NPC_MAGUS_FROST                 = 54883,
    NPC_MAGUS_ARCANE                = 54884,
    NPC_HAND_OF_THE_QUEEN           = 54728,
    NPC_COLDFLAME                   = 54635,
    NPC_HAMMER_OF_DIVINITY          = 54865,

    // The Well
    NPC_DOOMGUARD_ANNIHILATOR       = 55519,
    NPC_ABYSSAL_DOOMBRINGER         = 55510,

    // Mannoroth
    NPC_VAROTHEN                    = 55419,
    NPC_FIRESTORM_FLAMES            = 55502,
    NPC_DOOMGUARD_DEVASTATOR        = 55739,
    NPC_DOOMGUARD_DEVASTATOR_FLOOD  = 57410,
    NPC_DREADLORD_DEBILITATOR       = 55762,
    NPC_FELHOUND                    = 56001,
    NPC_FELGUARD                    = 56002,
    NPC_INFERNAL                    = 56036,

    // Nobody sees them: their number is what the quests 30099 and 30104 ask for
    CREDIT_PORTAL_1                 = 58239,
    CREDIT_PORTAL_2                 = 58240,
    CREDIT_PORTAL_3                 = 58241,
    CREDIT_LEGION_DEMON             = 57856,
    CREDIT_HANDMAIDEN               = 57857,
    CREDIT_VAROTHEN                 = 57858
};

enum WoeObjects : uint32
{
    GO_CRYSTAL_1                    = 209366,
    GO_CRYSTAL_2                    = 209447,
    GO_CRYSTAL_3                    = 209448,
    GO_COURTYARD_DOOR               = 210084,
    GO_FIRE_WALL_LARGE              = 210234,
    GO_FIRE_WALL_SMALL              = 210130,
    GO_INVISIBLE_WALL               = 210097,
    GO_DEVICE_ENTRANCE              = 209998,
    GO_DEVICE_PALACE_DOOR           = 209997,
    GO_DEVICE_PALACE                = 210000,
    GO_DEVICE_WELL                  = 209999,
    GO_ROYAL_CACHE                  = 210025,
    GO_CACHE_OF_THE_ASPECTS         = 209541,

    // Ours: an object has one list of loot for all modes, so heroic and Mythic have caches of their own
    GO_ROYAL_CACHE_HEROIC           = 939010,
    GO_CACHE_OF_THE_ASPECTS_HEROIC  = 939011
};

// ---------------------------------------------------------------------------------
// Spells: all of them stand here and nowhere else. Where both difficulties have a row of their own, this is the normal
// one; the core exchanges it while casting. 1047000 - 1047099 are ours.
// "at a player": the script decides who is hit and casts this one at him.
// ---------------------------------------------------------------------------------
enum WoeSpells : uint32
{
    // Marks a place on the ground where something will strike
    SPELL_GROUND_MARK               = 1047000,

    // Illidan and Tyrande
    SPELL_DARKLANCE                 = 104394,
    SPELL_RETURN_TO_SHADOWS         = 105635,
    SPELL_SHADOWCLOAK_ILLIDAN       = 105915,
    SPELL_SHADOWCLOAK               = 103004,
    SPELL_WALL_OF_SHADOW            = 104400,
    SPELL_CONSUME_ESSENCE           = 104738,
    SPELL_WATERS_OF_ETERNITY        = 103952,
    SPELL_GIFT_OF_SARGERAS          = 104998,
    SPELL_GIFT_OF_SARGERAS_PLAYER   = 105009,
    SPELL_LUNAR_SHOT                = 104688,
    SPELL_BLESSING_OF_ELUNE         = 103917,
    SPELL_HAND_OF_ELUNE             = 105072,
    SPELL_WRATH_OF_ELUNE            = 105073,
    SPELL_WRATH_OF_ELUNE_CAST       = 105075,

    // Peroth'arn
    SPELL_CORRUPTING_TOUCH          = 1047090,  // 108101 belongs to the felguards of the Broken Isles
    SPELL_FEL_FLAMES_CAST           = 108141,
    SPELL_FEL_FLAMES_LOOK           = 108214,
    SPELL_FEL_FLAMES_ERUPT          = 109824,   // at a player
    SPELL_FEL_FLAMES_GROUND         = 108217,   // at a player
    SPELL_FEL_DECAY                 = 105544,
    SPELL_DRAIN_ESSENCE             = 104905,
    SPELL_CAMOUFLAGE                = 105341,
    SPELL_EASY_PREY                 = 105493,
    SPELL_ENDLESS_FRENZY            = 105521,
    SPELL_ENFEEBLED                 = 105442,

    // Queen Azshara
    SPELL_TOTAL_OBEDIENCE           = 103241,
    SPELL_TOTAL_OBEDIENCE_HOLD      = 110096,
    SPELL_SERVANT_OF_THE_QUEEN      = 102334,
    SPELL_PUPPET_CROSS              = 102310,
    SPELL_WAITING_FIRE              = 110494,
    SPELL_WAITING_FROST             = 110492,
    SPELL_WAITING_ARCANE            = 110495,
    SPELL_FIREBALL                  = 102265,
    SPELL_FIREBOMB_THROW            = 1047001,
    SPELL_FIREBOMB                  = 102482,   // at a player
    SPELL_BLAST_WAVE                = 102483,
    SPELL_BLADES_OF_ICE             = 102467,
    SPELL_ICE_FLING                 = 102478,
    SPELL_COLDFLAME_CAST            = 102465,
    SPELL_COLDFLAME                 = 102466,   // at a player
    SPELL_COLDFLAME_LOOK            = 1047002,
    SPELL_ARCANE_SHOCK              = 102463,
    SPELL_HAMMER_CAST               = 102454,
    SPELL_HAMMER_LOOK               = 102460,
    SPELL_ARCANE_BOMB               = 102455,   // at a player
    SPELL_HAMMER_BURST              = 1047092,  // only the look, where the hammer lands

    // Mannoroth and Varo'then
    SPELL_MAGISTRIKE                = 103669,
    SPELL_FEL_FIRESTORM             = 103888,
    SPELL_FEL_METEOR                = 1047003,
    SPELL_FIRESTORM_FLAMES          = 103891,   // at a player
    SPELL_FIRESTORM_GROUND_LOOK     = 103892,
    SPELL_NETHER_PORTAL             = 104625,
    SPELL_NETHER_TEAR               = 105041,
    SPELL_DEBILITATING_FLAY         = 104678,
    SPELL_FEL_DRAIN                 = 104961,
    SPELL_EMBEDDED_BLADE            = 109542,
    SPELL_INFERNO                   = 105141,
    SPELL_FEL_FIRE_NOVA             = 105093,

    // On the ways between the bosses
    SPELL_STRIKE_FEAR               = 103913,
    SPELL_CRUSHING_LEAP             = 108474,
    SPELL_CRUSHING_LEAP_DAMAGE      = 108479,   // at a player
    SPELL_ARCANE_ANNIHILATION       = 107865,
    SPELL_CARRION_SWARM             = 107840,
    SPELL_DEMONIC_WARDING           = 107900,
    SPELL_DEMON_GRIP                = 102561,   // at a player
    SPELL_ABYSSAL_FLAMES            = 103992,   // at a player
    SPELL_QUEENS_BLADE              = 102260,
    SPELL_SHIMMERING_STRIKE         = 102257,
    SPELL_EYE_FEL_FLAMES            = 102356,
    SPELL_FROSTBOLT                 = 102266,
    SPELL_MISTRESS_FIREBOMB         = 102263,
    SPELL_BLIZZARD                  = 102267,
    SPELL_SWEET_LULLABY             = 102240,

    // The crystals and their portals
    SPELL_CRYSTAL_SPARKS            = 105055,
    SPELL_CRYSTAL_MELTS             = 105074,
    SPELL_CRYSTAL_BURSTS            = 105079,
    SPELL_PORTAL_BEAM               = 1047004
};

// ---------------------------------------------------------------------------------
// Places
// ---------------------------------------------------------------------------------
inline Position const entrancePos       = { 3238.55f, -4998.39f, 194.093f, 2.35619f };
inline Position const terracePos        = { 3194.4f, -4946.0f, 189.6f };
inline Position const courtyardPos      = { 3335.07f, -4891.54f, 181.07f };     // Peroth'arn fights here
inline Position const palacePos         = { 3446.79f, -5084.66f, 213.59f, 5.77f };
inline Position const overlookPos       = { 3492.21f, -5200.01f, 229.95f, 4.0f };
inline Position const queenPos          = { 3459.46f, -5239.58f, 230.66f, 4.555f };
inline Position const wellPos           = { 3067.0f, -5565.0f, 18.3f, 0.0175f };
inline Position const mannorothPos      = { 3353.07f, -5736.21f, 15.1f, 1.54f };

// ---------------------------------------------------------------------------------
// Shared helpers (instance_well_of_eternity.cpp); most of them stand in the same form in Hour of Twilight
// ---------------------------------------------------------------------------------
// The core exchanges a spell for the row of the difficulty while casting, so an aura on a unit and the spell that a
// script hears of carry that id
uint32 GetDifficultySpell(Unit const* unit, uint32 spellId);
bool HasDifficultyAura(Unit const* unit, uint32 spellId);
void RemoveDifficultyAura(Unit* unit, uint32 spellId);
void RemoveAuraFromPlayers(WorldObject const* center, uint32 spellId);

// Puts an aura on somebody whatever targets its row allows; it takes the row of the difficulty and ends after the time
void GiveAura(Unit* caster, Unit* target, uint32 spellId, Milliseconds time);

bool IsBotPlayer(Unit const* unit);

// Nobody but bots is on the map; game masters do not count
bool IsGroupOfBots(Map* map);

// A keystone runs against the clock: talks that nobody can skip are short then
bool IsKeystoneRunning(Map* map);

// Players of the map, game masters left out; how many of the living ones stand close (within the range), and how many
// of those fight
struct GroupCheck
{
    uint32 living = 0;
    uint32 close = 0;
    uint32 fighting = 0;
};
GroupCheck CheckGroup(Map* map, Position const& center, float range);

// Living players in the phase of the center within the range who fulfil the condition, no game masters
using PlayerCondition = std::function<bool(Player const*)>;
std::vector<Player*> GetPlayers(WorldObject const* center, float range, PlayerCondition const& condition = nullptr);
Player* SelectRandomPlayer(WorldObject const* center, float range);
Player* SelectNearestPlayer(WorldObject const* center, float range);

// Damage of a spell "at a player": what the row of the difficulty says, or a part of it
void HitPlayer(Creature* caster, Player* target, uint32 spellId, float share = 1.0f);

// The same for everybody who fulfils the condition. Bots get the smaller part, and so does everybody who cannot step
// out of it because something holds them. Returns how many were hit.
uint32 HitPlayers(Creature* caster, uint32 spellId, PlayerCondition const& condition, float botShare = BOT_SHARE);

// Does he stand on that spot? Height differences up to the height of a room do not count.
bool IsOnSpot(Position const& who, Position const& center, float radius);

// A point so far away in that direction, on the ground that lies there. No walls are looked at.
Position GetGroundPoint(WorldObject const* object, Position const& from, float angle, float distance);

// The furthest place that the dead bosses have opened: the group goes on there after a wipe. false: there is none yet,
// he fights, or a boss does.
bool CarryForward(Player* player);

// The same by a device in time; the one at the Well leads back to the entrance
void UseDevice(Player* player);

// An invisible helper at a place, which shows a spell there
Creature* CallDummy(Creature* summoner, Position const& place, Milliseconds time);

// Everybody who fights on the ways and lives, in the phase of the center; not the bosses and their helpers
std::vector<Creature*> GetTrash(WorldObject const* center, float range);

// It runs at the nearest player if it does not fight yet. false: there is nobody.
bool SetOnNearestPlayer(Creature* creature, float range);

// One of those the instance knows says or does something, if he is there
void SayLater(TaskScheduler& scheduler, InstanceScript* instance, Milliseconds time, uint32 who, uint8 text);
void Order(InstanceScript* instance, uint32 who, int32 action);

// A quest counts it for everybody who is on the map
void GiveCredit(Map* map, uint32 entry);

// Illidan's places if so many points of his way lie behind him (woe_companions.cpp)
Position GetIllidanPlace(uint32 point);
Position GetWellPlace(uint32 point);

// Burning, frozen or otherwise harmful places. However many lie over each other, they hurt once.
class HarmfulGround
{
public:
    void Add(Position const& place, uint32 seconds) { _places.push_back({ place, seconds }); }
    void Clear() { _places.clear(); }

    // Once a second
    void Hurt(Creature* caster, uint32 spellId, float radius);

private:
    struct Place
    {
        Position center;
        uint32 seconds;
    };
    std::vector<Place> _places;
};

// ---------------------------------------------------------------------------------
// What Peroth'arn and Mannoroth have in common
// ---------------------------------------------------------------------------------
constexpr uint8 NO_TEXT = 0xFF;

// Until the group has come, a boss cannot be fought. Illidan calls him; if he does not, the boss begins by himself once
// somebody has stood at his place for a while. Who has shown himself once stays ready, also after a wipe and in a saved
// instance.
struct WoeBossAI : public BossAI
{
    WoeBossAI(Creature* creature, uint32 bossId, uint8 deathText);

    void InitializeAI() override;
    void Reset() override;
    void EnterEvadeMode(EvadeReason why) override;
    void JustDied(Unit* killer) override;
    void DoAction(int32 action) override;
    void UpdateAI(uint32 diff) override;

    // Helpers are summoned by the fight and must not run at the group on their own
    void JustSummoned(Creature* summon) override { summons.Summon(summon); }

    // Illidan and Tyrande stand beside the fight and are no enemies
    [[nodiscard]] bool CanAIAttack(Unit const* target) const override
    {
        return !target->IsCreature() || target->GetFaction() != FACTION_COMPANION;
    }

protected:
    // The words and pictures of his coming, on the scheduler `show`; it has to end with GetReady()
    virtual void Show() = 0;

    // Nobody sees him before he comes, or he stands there and cannot be touched
    [[nodiscard]] virtual bool HidesBefore() const { return true; }

    // Is everything done that has to be done before him?
    [[nodiscard]] virtual bool CanCome() const { return instance->CheckRequiredBosses(_encounterId); }

    // How near somebody has to be to make him come without Illidan
    [[nodiscard]] virtual float GetShowRange() const { return 35.0f; }

    // From now on he can be fought. He attacks at once if somebody is near.
    void GetReady(float pullRange);

    // How he stands there as long as he cannot be fought
    void SetUntouchable(bool untouchable);

    // false: he has just gone back
    bool StartEncounter(Unit* who);

    // A random player who is not the one the boss hits; the victim only if there is nobody else, and that may be
    // nobody at all
    Unit* SelectNonTank(float range = 0.0f);

    // Casts only if there is somebody
    void CastAt(Unit* target, uint32 spellId, bool triggered = false);

    [[nodiscard]] bool IsReady() const { return _state == State::Ready; }

    // Runs while he does not fight
    TaskScheduler show;

private:
    enum class State : uint8
    {
        Waits,
        Shows,
        Ready
    };

    void BeginShow();
    void WaitForPlayers();

    uint32 const _encounterId;
    uint8 const _deathText;
    State _state = State::Waits;
    uint32 _patience = 0;
    uint32 _fightTime = 0;
};

// Eyes, flames and the like: they may hurt, but nobody can fight them, and they must not hold anybody in combat. They
// have no enemies, so they can never stand there with a victim that is gone.
struct WoeHazardAI : public NullCreatureAI
{
    explicit WoeHazardAI(Creature* creature) : NullCreatureAI(creature)
    {
        creature->SetReactState(REACT_PASSIVE);
        creature->SetIsCombatDisallowed(true);
        creature->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
    }

    void UpdateAI(uint32 diff) override { scheduler.Update(diff); }
};

template<class AI, class T>
inline AI* GetWellOfEternityAI(T* obj)
{
    return GetInstanceAI<AI>(obj, WellOfEternityScriptName);
}

#define RegisterWellOfEternityCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetWellOfEternityAI)
#define RegisterWellOfEternityGameObjectAI(ai_name) RegisterGameObjectAIWithFactory(ai_name, GetWellOfEternityAI)
}

#endif // DEF_DC_WELL_OF_ETERNITY_H
