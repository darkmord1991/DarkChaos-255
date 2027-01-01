/*
 * Proving Grounds (map 1148): ids and places the files of the scenario share.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8 (src/server/scripts/Pandaria/Scenarios/ProvingGrounds at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 */

#ifndef DEF_PROVING_GROUNDS_DC_H
#define DEF_PROVING_GROUNDS_DC_H

#include "CreatureAIImpl.h"
#include "InstanceScript.h"
#include "Object.h"
#include "Position.h"
#include <vector>

class Creature;
class Player;

namespace ProvingGrounds
{
#define PVGScriptName "instance_proving_grounds"
constexpr char const* DataHeader = "PVG";

uint32 const MapProvingGrounds = 1148;

enum Disciplines : uint8
{
    DISCIPLINE_DAMAGE           = 0,
    DISCIPLINE_PROTECTION       = 1,
    DISCIPLINE_HEALING          = 2,
    DISCIPLINE_COUNT            = 3
};

enum Medals : uint8
{
    MEDAL_BRONZE                = 0,
    MEDAL_SILVER                = 1,
    MEDAL_GOLD                  = 2,
    MEDAL_ENDLESS               = 3,
    MEDAL_COUNT                 = 4
};

enum PVGDataTypes
{
    DATA_ROTUN                  = 0,
    DATA_FUSE                   = 1             // for a banshee: her spell with the time she has
};

enum PVGActions
{
    ACTION_TIME_WARP            = 1             // for Kavan
};

enum PVGCreatures
{
    NPC_ROTUN_OUTSIDE           = 72536,
    NPC_ROTUN                   = 61636,

    // The credits of the quests
    NPC_TRIAL_CREDIT            = 72319,
    NPC_SILVER_CREDIT           = 873101,
    NPC_GOLD_CREDIT             = 873102,

    // The trial of damage
    NPC_LARGE_SLAYER            = 71062,
    NPC_LARGE_GUARDIAN          = 71064,
    NPC_LARGE_VARMINT           = 71067,
    NPC_LARGE_AMBER_WEAVER      = 71068,
    NPC_LARGE_MYSTIC            = 71069,
    NPC_LARGE_BANSHEE           = 71070,
    NPC_LARGE_SHA               = 71072,
    NPC_SMALL_SHA               = 71074,
    NPC_SMALL_BANSHEE           = 71075,
    NPC_SMALL_MYSTIC            = 71076,
    NPC_SMALL_AMBER_WEAVER      = 71077,
    NPC_SMALL_VARMINT           = 71078,
    NPC_SMALL_GUARDIAN          = 71079,
    NPC_SMALL_SLAYER            = 71080,
    NPC_LARGE_BANANA_TOSSER     = 71414,
    NPC_SMALL_BANANA_TOSSER     = 71415,
    NPC_BERSERKING              = 73333,
    NPC_AMBER_GLOBULE           = 873100,       // our copy of 73332

    // The trial of protection
    NPC_SIKARI                  = 71828,
    NPC_LARGE_RIPPER            = 71829,
    NPC_SMALL_RIPPER            = 71830,
    NPC_LARGE_FORAGER           = 71831,
    NPC_SMALL_FORAGER           = 71832,
    NPC_LARGE_WIND_GUARD        = 71833,
    NPC_SMALL_WIND_GUARD        = 71834,
    NPC_LARGE_FLAMECALLER       = 71835,
    NPC_SMALL_FLAMECALLER       = 71836,
    NPC_LARGE_AMBUSHER          = 71838,
    NPC_SMALL_AMBUSHER          = 71839,
    NPC_LARGE_CONQUEROR         = 71841,
    NPC_SMALL_CONQUEROR         = 71842,

    // The trial of healing
    NPC_OTO                     = 72218,
    NPC_KI                      = 72219,
    NPC_SOOLI                   = 72220,
    NPC_KAVAN                   = 72221,
    NPC_SMALL_RIPPER_H          = 72336,
    NPC_LARGE_RIPPER_H          = 72337,
    NPC_SMALL_FLAMECALLER_H     = 72338,
    NPC_LARGE_FLAMECALLER_H     = 72339,
    NPC_SMALL_CONQUEROR_H       = 72340,
    NPC_LARGE_CONQUEROR_H       = 72341,
    NPC_SMALL_HIVE_SINGER       = 72342,
    NPC_LARGE_HIVE_SINGER       = 72343,
    NPC_SMALL_AQUALYTE          = 72344,
    NPC_LARGE_AQUALYTE          = 72346,
    NPC_SMALL_TUNNELER          = 72386,
    NPC_LARGE_TUNNELER          = 72387
};

enum PVGGameObjects
{
    GO_BERSERKING_RUNE          = 873110
};

// The spells of the banshee that show how long she still has
enum BansheeFuses
{
    SPELL_FUSE_10               = 141577,
    SPELL_FUSE_15               = 141557,
    SPELL_FUSE_18               = 141579,
    SPELL_FUSE_20               = 141580,
    SPELL_FUSE_25               = 141581,
    SPELL_FUSE_30               = 141582
};

Position const ArenaCenter = { 3795.67f, 533.56f, 639.0f, 2.99f };

// What the creatures of the arena ask the instance
class TrialMaster
{
public:
    virtual ~TrialMaster() = default;

    virtual bool IsTrialRunning() const = 0;
    virtual uint8 GetDiscipline() const = 0;

    // False if the player is not the one who may start it
    virtual bool StartTrial(Player* player, uint8 discipline, uint8 medal) = 0;

    // The trial ends with the next update of the instance.
    virtual void LoseTrial() = 0;

    // Who takes the trial, nullptr if no trial runs
    virtual Player* GetFighter() const = 0;

    // The living ones
    virtual std::vector<Creature*> GetIllusions() const = 0;
    virtual std::vector<Creature*> GetCompanions() const = 0;
};

inline TrialMaster* GetTrialMaster(WorldObject const* object)
{
    return dynamic_cast<TrialMaster*>(object->GetInstanceScript());
}

template <class AI, class T>
inline AI* GetPVGAI(T* obj)
{
    return GetInstanceAI<AI>(obj, PVGScriptName);
}

#define RegisterPVGCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetPVGAI)
}

#endif
