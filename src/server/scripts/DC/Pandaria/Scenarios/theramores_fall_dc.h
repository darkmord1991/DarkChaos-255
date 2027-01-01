/*
 * Theramore's Fall: what the two sides of the scenario share (map 1000 for the Alliance, map 999 for the Horde).
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8 (src/server/scripts/Pandaria/Scenarios/FallOfTheramoreAlliance and
 * FallOfTheramoreHorde at 02665d9f). LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 */

#ifndef DEF_THERAMORES_FALL_DC_H
#define DEF_THERAMORES_FALL_DC_H

#include "EventMap.h"
#include "ScriptedCreature.h"
#include "pandaria_scenario.h"
#include <vector>

namespace TheramoresFall
{
// The encounters have the same numbers on both maps, so both can use the same creature scripts.
enum TFEncounters
{
    DATA_STORM_CALLER           = 0,            // Gash'nul, Baldruc
    DATA_WAR_ENGINE             = 1,            // Gatecrusher, Big Bessa
    DATA_FIRST_CAPTAIN          = 2,
    DATA_SECOND_CAPTAIN         = 3,
    DATA_THIRD_CAPTAIN          = 4,
    DATA_LAST_FOE               = 5,            // Warlord Rok'nah, Hedric Evencane
    ENCOUNTER_COUNT             = 6
};

enum TFDataTypes
{
    DATA_READY                  = 40            // set: a player says so. get: 1 while a countdown can be cut short
};

enum TFCreatures
{
    NPC_GASHNUL                 = 64900,        // the ruins (map 1000)
    NPC_GATECRUSHER             = 64479,
    NPC_BALDRUC                 = 58777,        // the city (map 999)
    NPC_BIG_BESSA               = 58787,

    // Summoned by the scripts
    NPC_STORM_TOTEM             = 59604,
    NPC_CANNON_TARGET           = 59566
};

enum TFObjects
{
    GO_LARGE_FIRE               = 190797        // stock
};

enum TFSpells
{
    SPELL_CLEAVE                = 15496,
    SPELL_CHARGE                = 22911,
    SPELL_ENRAGE                = 8599,
    SPELL_ARCANE_BEAM           = 40639,
    SPELL_ICE_BLOCK             = 82950,
    SPELL_FEL_IMMOLATE          = 84469,
    SPELL_CHAOS_BOLT            = 79939,
    SPELL_FEL_INCINERATE        = 128658,
    SPELL_MULTI_SHOT            = 102411,
    SPELL_DANCING_BLADES        = 114449,
    SPELL_DASHING_SMILE         = 114480,
    SPELL_CANNON                = 114565,       // flies to the mark
    SPELL_CANNON_EXPLOSION      = 114568,
    SPELL_STORM_TOTEM           = 114674,
    SPELL_CANNON_MARK           = 114581,
    SPELL_LIGHTNING_SHIELD      = 131844,
    SPELL_PRIDEWING_POISON      = 81376,
    SPELL_STANDARD_OF_THERAMORE = 105690,

    // Copies of spells this server has with a stock amount
    SPELL_FROSTBOLT             = 948100,
    SPELL_ICE_LANCE             = 948102,
    SPELL_FROST_NOVA            = 948103,
    SPELL_BLIZZARD              = 948104,
    SPELL_HOLY_SMITE            = 948105,
    SPELL_HEAL                  = 948106,
    SPELL_POWER_WORD_SHIELD     = 948107,
    SPELL_FROST_SHOCK           = 948108,
    SPELL_HEALING_WAVE          = 948109,
    SPELL_SNAP_KICK             = 948110
};

// Whom a fighter casts at
enum class Aim : uint8
{
    Victim,
    Somebody,                                   // not the one it is fighting, if there is anybody else
    Around,                                     // from itself, when an enemy stands next to it
    Itself,
    Wounded,                                    // of its own side
    Friend                                      // of its own side, wounded or itself
};

struct FighterSpell
{
    uint32 Spell;
    Aim Target;
    Milliseconds First;
    Milliseconds MinPause;
    Milliseconds MaxPause;
};

struct Fighter
{
    uint32 Entry;
    float Range;                                // 0: goes up to its enemy
    std::vector<FighterSpell> Spells;
};

// The row of the creature, nullptr if it has none
Fighter const* FindFighter(std::vector<Fighter> const& fighters, Creature const* creature);

// Casts the spells of its row, then swings. A subclass can have events of its own.
struct FighterAI : public ScriptedAI
{
    FighterAI(Creature* creature, Fighter const* fighter);

    void Reset() override;
    void JustEngagedWith(Unit* who) override;
    void AttackStart(Unit* who) override;
    void UpdateAI(uint32 diff) override;

protected:
    enum
    {
        FIRST_OWN_EVENT         = 100
    };

    virtual void ExecuteEvent(uint32 /*eventId*/) { }

    Unit* SomebodyElse(float range);

    EventMap _events;

private:
    void CastNext(uint32 index);
    Unit* FindTarget(Aim aim);

    Fighter const* const _fighter;
};

// A fighter with an encounter of the instance
struct EncounterAI : public FighterAI
{
    EncounterAI(Creature* creature, uint32 encounter, Fighter const* fighter = nullptr);

    void JustEngagedWith(Unit* who) override;
    void EnterEvadeMode(EvadeReason why) override;
    void JustDied(Unit* killer) override;
    void JustSummoned(Creature* summon) override;

protected:
    InstanceScript* const _instance;
    SummonList _summons;

private:
    void SetState(EncounterState state);

    uint32 const _encounter;
};

// What the instance scripts of both sides need
class FallInstance : public DCPandaria::ScenarioInstance
{
public:
    using ScenarioInstance::ScenarioInstance;

protected:
    bool IsAlive(ObjectGuid const& guid) const;
    bool IsAnyAlive(GuidVector const& creatures) const;
    std::vector<Position> GetPlacesOfLiving(GuidVector const& creatures) const;

    // The creature of the list that is within range of the place
    Creature* FindNear(GuidVector const& creatures, Position const& where, float range) const;

    Player* FindNearestPlayer(Position const& where, float range) const;

    void Say(uint32 dataType, uint8 text, Milliseconds delay = 0ms);
    void SendAtPlayers(Creature* creature);
    void PlaceObject(uint32 entry, Position const& where);

    // A saved number as a list of what is done
    bool HasBit(uint32 persistent, uint32 bit) const;
    uint32 CountBits(uint32 persistent, uint32 count) const;
    void SetBit(uint32 persistent, uint32 bit);
};
}

#endif
