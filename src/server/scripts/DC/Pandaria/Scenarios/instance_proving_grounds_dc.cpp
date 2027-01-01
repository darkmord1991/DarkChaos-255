/*
 * Proving Grounds (map 1148) instance script.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (instance_proving_grounds.cpp, proving_grounds.h and the controller of proving_grounds.cpp,
 * src/server/scripts/Pandaria/Scenarios/ProvingGrounds at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   instance_proving_grounds       map 1148
 *
 * Trials for one player, chosen at Trial Master Rotun by gossip, as often as the player likes:
 *   Damage         every wave has to be dead before its time is up.
 *   Protection     the waves come by the clock. The player and Sikari have to stay alive.
 *   Healing        the waves come by the clock. The player and four fighters have to stay alive.
 * Each of them in bronze (5 waves), silver (8), gold (10) and endless (the waves of gold again and again, a little
 * stronger each time). A better medal gives the credits of the lower ones as well. Endless gives all of them as soon
 * as its first ten waves are done, and goes on.
 *
 * DC deltas vs LoA:
 *   * Every trial is open from the start (MoP: silver after bronze, gold after silver).
 *   * A wave that is dead brings the next one at once in all three trials.
 *   * Late illusions of a wave come at once when all the others are dead.
 *   * One player at a time. Playerbots and other players are sent out again.
 *   * The barricades of the trial of protection are left out: the path mesh has no holes for them.
 */

#include "Creature.h"
#include "DBCStores.h"
#include "InstanceMapScript.h"
#include "InstanceScript.h"
#include "Map.h"
#include "Player.h"
#include "Random.h"
#include "ScriptMgr.h"
#include "TemporarySummon.h"
#include "../pandaria_script_helpers.h"
#include "pandaria_scenario.h"
#include "proving_grounds_dc.h"
#include <algorithm>
#include <cmath>
#include <vector>

using namespace ProvingGrounds;

namespace
{
enum Stages
{
    STAGE_CHOOSE                = 0,
    STAGE_FIRST_TRIAL           = 1,            // + the discipline
    STAGE_COMPLETED             = 4
};

enum Texts
{
    // Trial Master Rotun
    SAY_ROTUN_BRONZE            = 0,
    SAY_ROTUN_SLAYER            = 1,
    SAY_ROTUN_GUARDIAN          = 2,
    SAY_ROTUN_VARMINT           = 3,
    SAY_ROTUN_SUCCESS           = 4,
    SAY_ROTUN_SILVER            = 5,
    SAY_ROTUN_AMBER_WEAVER      = 6,
    SAY_ROTUN_MYSTIC            = 7,
    SAY_ROTUN_GOLD              = 8,
    SAY_ROTUN_BANANA_TOSSER     = 9,
    SAY_ROTUN_BANSHEE           = 10,
    SAY_ROTUN_SHA               = 11,
    SAY_ROTUN_LOST              = 12,
    SAY_ROTUN_GUESTS            = 13,

    // Sikari the Mistweaver
    SAY_SIKARI_BRONZE           = 0,
    SAY_SIKARI_RIPPER           = 1,
    SAY_SIKARI_FORAGER          = 2,
    SAY_SIKARI_SILVER           = 3,
    SAY_SIKARI_FLAMECALLER      = 4,
    SAY_SIKARI_WIND_GUARD       = 5,
    SAY_SIKARI_GOLD             = 6,
    SAY_SIKARI_AMBUSHER         = 7,
    SAY_SIKARI_CONQUEROR        = 8,

    // The four fighters of the trial of healing
    SAY_OTO_BRONZE              = 0,
    SAY_OTO_HIVE_SINGER         = 1,
    SAY_OTO_CONQUEROR           = 3,
    SAY_KI_RIPPER               = 0,
    SAY_KI_FLAMECALLER          = 1,
    SAY_KI_GOLD                 = 2,
    SAY_SOOLI_SUCCESS           = 0,
    SAY_SOOLI_TUNNELER          = 1,
    SAY_KAVAN_SILVER            = 0,
    SAY_KAVAN_AQUALYTE          = 1
};

enum Spells
{
    SPELL_XUENS_PRESENCE        = 144053,
    SPELL_ENDLESS_HEALTH        = 144651,
    SPELL_ENDLESS_DAMAGE        = 144763
};

enum WorldStates
{
    WORLD_STATE_CHOOSE          = 9920,
    WORLD_STATE_DAMAGE          = 9921,
    WORLD_STATE_PROTECTION      = 9922,
    WORLD_STATE_HEALING         = 9923,
    WORLD_STATE_COMPLETED       = 9924,
    WORLD_STATE_MEDAL           = 9925,         // + the medal
    WORLD_STATE_NEXT_WAVE_IN    = 9929,         // seconds
    WORLD_STATE_WAVE            = 9930,
    WORLD_STATE_TIME_LEFT       = 9931,         // seconds
    WORLD_STATE_ILLUSIONS       = 9932,
    WORLD_STATE_HEALTH_SIKARI   = 9933,         // percent
    WORLD_STATE_HEALTH_OTO      = 9934,
    WORLD_STATE_HEALTH_KI       = 9935,
    WORLD_STATE_HEALTH_KAVAN    = 9936,
    WORLD_STATE_HEALTH_SOOLI    = 9937
};

// Where the illusions appear
enum Spot : uint8
{
    // The trial of damage: around the middle, Rotun stands in the west
    MIDDLE,
    LEFT_NEAR, RIGHT_NEAR,                      // 5 yards
    LEFT, RIGHT,                                // 9 yards
    LEFT_FAR, RIGHT_FAR,                        // 15 yards
    LEFT_CLOSE, RIGHT_CLOSE,                    // 3 yards
    FRONT, FRONT_LEFT, FRONT_RIGHT, FRONT_FAR, FRONT_FARTHER,
    BACK, BACK_LEFT, BACK_RIGHT, BACK_FAR, BACK_FARTHER,

    // The other two: between the pillars
    PILLAR_FRONT_RIGHT, PILLAR_FRONT_LEFT, PILLAR_RIGHT, PILLAR_LEFT, PILLAR_BACK_RIGHT, PILLAR_BACK_LEFT, GATE,

    // The rune of Berserking
    RUNE_LEFT, RUNE_RIGHT,

    SPOT_COUNT
};

Position const Spots[SPOT_COUNT] =
{
    { 3795.67f, 533.56f, 639.0f, 2.99f },
    { 3795.07f, 529.26f, 639.0f, 3.0f  }, { 3796.29f, 537.98f, 639.0f, 3.0f  },
    { 3794.78f, 524.70f, 639.0f, 3.0f  }, { 3796.75f, 542.18f, 639.0f, 3.0f  },
    { 3793.72f, 518.85f, 639.0f, 3.0f  }, { 3797.42f, 548.36f, 639.0f, 3.0f  },
    { 3795.44f, 530.48f, 639.0f, 3.0f  }, { 3796.12f, 536.56f, 639.0f, 3.0f  },
    { 3791.43f, 534.16f, 639.0f, 3.0f  }, { 3792.65f, 530.36f, 639.0f, 3.0f  }, { 3793.17f, 536.97f, 639.0f, 3.0f  },
    { 3785.57f, 534.81f, 639.0f, 3.0f  }, { 3781.34f, 535.35f, 639.0f, 3.0f  },
    { 3800.09f, 533.03f, 639.0f, 3.0f  }, { 3798.14f, 530.16f, 639.0f, 3.0f  }, { 3798.99f, 536.0f,  639.0f, 3.0f  },
    { 3804.99f, 532.42f, 639.0f, 3.0f  }, { 3809.9f,  531.81f, 639.0f, 3.0f  },

    { 3770.06f, 557.29f, 639.82f, 0.0f }, { 3765.17f, 516.49f, 639.82f, 0.0f }, { 3800.27f, 568.24f, 639.82f, 0.0f },
    { 3791.67f, 498.88f, 639.82f, 0.0f }, { 3826.21f, 550.42f, 639.82f, 0.0f }, { 3821.37f, 509.75f, 639.82f, 0.0f },
    { 3752.25f, 538.76f, 639.69f, 0.0f },

    { 3779.84f, 521.22f, 639.1f, 0.0f  }, { 3783.29f, 549.29f, 639.1f, 0.0f  }
};

struct Illusion
{
    uint32 Entry;
    Spot Where;
    uint32 After = 0;                           // seconds after the start of the wave
    uint32 Fuse = 0;                            // for a banshee, see DATA_FUSE
};

struct Wave
{
    uint32 Seconds;
    std::vector<Illusion> Illusions;
    uint32 TimeWarpAfter = 0;                   // seconds: Kavan helps
};

typedef std::vector<Wave> Trial;

// The trial of damage
Trial const DamageBronze =
{
    { 30, { { NPC_LARGE_SLAYER, MIDDLE } } },
    { 40, { { NPC_SMALL_SLAYER, LEFT_CLOSE }, { NPC_SMALL_SLAYER, RIGHT_CLOSE } } },
    { 50, { { NPC_LARGE_SLAYER, MIDDLE }, { NPC_SMALL_GUARDIAN, RIGHT_NEAR }, { NPC_SMALL_GUARDIAN, LEFT_NEAR } } },
    { 60, { { NPC_SMALL_GUARDIAN, MIDDLE },
        { NPC_LARGE_VARMINT, RIGHT_NEAR }, { NPC_LARGE_VARMINT, LEFT_NEAR }, { NPC_LARGE_VARMINT, BACK },
        { NPC_LARGE_VARMINT, FRONT }, { NPC_SMALL_VARMINT, LEFT }, { NPC_SMALL_VARMINT, RIGHT },
        { NPC_SMALL_VARMINT, FRONT_RIGHT }, { NPC_SMALL_VARMINT, FRONT_LEFT }, { NPC_SMALL_VARMINT, BACK_LEFT },
        { NPC_SMALL_VARMINT, BACK_RIGHT }, { NPC_BERSERKING, RUNE_LEFT } } },
    { 70, { { NPC_LARGE_VARMINT, MIDDLE },
        { NPC_SMALL_VARMINT, RIGHT_NEAR }, { NPC_SMALL_VARMINT, LEFT_NEAR }, { NPC_SMALL_VARMINT, FRONT },
        { NPC_SMALL_VARMINT, FRONT_RIGHT }, { NPC_SMALL_VARMINT, FRONT_LEFT }, { NPC_SMALL_GUARDIAN, RIGHT_FAR },
        { NPC_SMALL_GUARDIAN, LEFT_FAR }, { NPC_SMALL_SLAYER, FRONT_FARTHER } } }
};

Trial const DamageSilver =
{
    { 30, { { NPC_SMALL_GUARDIAN, LEFT }, { NPC_SMALL_SLAYER, RIGHT } } },
    { 35, { { NPC_SMALL_VARMINT, MIDDLE }, { NPC_SMALL_VARMINT, RIGHT_NEAR }, { NPC_SMALL_VARMINT, LEFT_NEAR },
        { NPC_LARGE_VARMINT, BACK }, { NPC_LARGE_VARMINT, BACK_LEFT }, { NPC_LARGE_VARMINT, BACK_RIGHT },
        { NPC_SMALL_SLAYER, FRONT_FAR } } },
    { 40, { { NPC_SMALL_AMBER_WEAVER, MIDDLE }, { NPC_SMALL_SLAYER, LEFT }, { NPC_SMALL_SLAYER, RIGHT } } },
    { 45, { { NPC_LARGE_VARMINT, MIDDLE }, { NPC_LARGE_VARMINT, RIGHT_NEAR }, { NPC_LARGE_VARMINT, LEFT_NEAR },
        { NPC_SMALL_VARMINT, FRONT }, { NPC_SMALL_VARMINT, FRONT_RIGHT }, { NPC_SMALL_VARMINT, FRONT_LEFT },
        { NPC_SMALL_AMBER_WEAVER, BACK_FARTHER }, { NPC_BERSERKING, RUNE_LEFT } } },
    { 50, { { NPC_LARGE_MYSTIC, FRONT_FAR }, { NPC_SMALL_VARMINT, BACK }, { NPC_SMALL_VARMINT, BACK_LEFT },
        { NPC_SMALL_VARMINT, BACK_RIGHT }, { NPC_SMALL_VARMINT, BACK_FAR } } },
    { 55, { { NPC_SMALL_MYSTIC, MIDDLE }, { NPC_SMALL_SLAYER, LEFT }, { NPC_LARGE_GUARDIAN, RIGHT } } },
    { 60, { { NPC_SMALL_MYSTIC, FRONT_FAR }, { NPC_SMALL_GUARDIAN, RIGHT_FAR }, { NPC_SMALL_GUARDIAN, LEFT_FAR },
        { NPC_SMALL_AMBER_WEAVER, BACK }, { NPC_SMALL_VARMINT, BACK_LEFT }, { NPC_SMALL_VARMINT, BACK_RIGHT },
        { NPC_BERSERKING, RUNE_RIGHT } } },
    { 65, { { NPC_LARGE_MYSTIC, MIDDLE }, { NPC_SMALL_SLAYER, FRONT_FAR }, { NPC_SMALL_AMBER_WEAVER, LEFT },
        { NPC_SMALL_AMBER_WEAVER, RIGHT } } }
};

Trial const DamageGold =
{
    { 35, { { NPC_SMALL_AMBER_WEAVER, MIDDLE }, { NPC_SMALL_SLAYER, LEFT }, { NPC_SMALL_SLAYER, RIGHT } } },
    { 40, { { NPC_LARGE_AMBER_WEAVER, MIDDLE }, { NPC_LARGE_BANANA_TOSSER, RIGHT_NEAR } } },
    { 45, { { NPC_SMALL_BANANA_TOSSER, MIDDLE }, { NPC_SMALL_AMBER_WEAVER, LEFT }, { NPC_SMALL_MYSTIC, RIGHT } } },
    { 50, { { NPC_LARGE_MYSTIC, MIDDLE }, { NPC_SMALL_BANANA_TOSSER, BACK }, { NPC_BERSERKING, RUNE_LEFT } } },
    { 55, { { NPC_SMALL_BANSHEE, MIDDLE }, { NPC_SMALL_GUARDIAN, LEFT }, { NPC_SMALL_GUARDIAN, RIGHT },
        { NPC_SMALL_GUARDIAN, BACK_FAR }, { NPC_SMALL_BANSHEE, MIDDLE, 15, SPELL_FUSE_10 },
        { NPC_SMALL_BANSHEE, MIDDLE, 30, SPELL_FUSE_15 }, { NPC_SMALL_BANSHEE, MIDDLE, 45, SPELL_FUSE_15 } } },
    { 60, { { NPC_LARGE_VARMINT, MIDDLE }, { NPC_SMALL_VARMINT, RIGHT_NEAR }, { NPC_SMALL_VARMINT, LEFT_NEAR },
        { NPC_SMALL_VARMINT, BACK_LEFT }, { NPC_SMALL_VARMINT, FRONT_RIGHT }, { NPC_SMALL_VARMINT, FRONT_LEFT },
        { NPC_SMALL_MYSTIC, RIGHT_FAR }, { NPC_SMALL_MYSTIC, LEFT_FAR } } },
    { 65, { { NPC_SMALL_GUARDIAN, MIDDLE }, { NPC_SMALL_AMBER_WEAVER, RIGHT_FAR }, { NPC_SMALL_MYSTIC, LEFT_FAR },
        { NPC_LARGE_BANANA_TOSSER, RIGHT_NEAR }, { NPC_BERSERKING, RUNE_RIGHT },
        { NPC_SMALL_BANSHEE, MIDDLE, 20, SPELL_FUSE_18 }, { NPC_LARGE_BANSHEE, MIDDLE, 45, SPELL_FUSE_30 } } },
    { 70, { { NPC_SMALL_SHA, MIDDLE }, { NPC_SMALL_AMBER_WEAVER, LEFT }, { NPC_SMALL_AMBER_WEAVER, RIGHT } } },
    { 75, { { NPC_SMALL_BANANA_TOSSER, FRONT_RIGHT }, { NPC_SMALL_SHA, FRONT_LEFT }, { NPC_LARGE_MYSTIC, FRONT_FAR },
        { NPC_LARGE_BANSHEE, MIDDLE, 0, SPELL_FUSE_25 }, { NPC_SMALL_BANSHEE, MIDDLE, 25, SPELL_FUSE_10 } } },
    { 80, { { NPC_LARGE_SHA, MIDDLE }, { NPC_LARGE_SLAYER, FRONT_FAR },
        { NPC_SMALL_BANSHEE, MIDDLE, 30, SPELL_FUSE_10 }, { NPC_SMALL_BANSHEE, MIDDLE, 55, SPELL_FUSE_10 } } }
};

// The trial of protection
Trial const ProtectionBronze =
{
    { 40, { { NPC_LARGE_RIPPER, PILLAR_FRONT_RIGHT } } },
    { 50, { { NPC_SMALL_RIPPER, PILLAR_FRONT_LEFT }, { NPC_SMALL_RIPPER, PILLAR_FRONT_LEFT } } },
    { 60, { { NPC_LARGE_FORAGER, PILLAR_FRONT_RIGHT }, { NPC_LARGE_FORAGER, PILLAR_FRONT_RIGHT },
        { NPC_LARGE_FORAGER, PILLAR_FRONT_RIGHT }, { NPC_LARGE_FORAGER, PILLAR_FRONT_RIGHT } } },
    { 70, { { NPC_SMALL_FORAGER, PILLAR_FRONT_LEFT }, { NPC_SMALL_FORAGER, PILLAR_FRONT_LEFT },
        { NPC_SMALL_FORAGER, PILLAR_FRONT_LEFT }, { NPC_SMALL_FORAGER, PILLAR_FRONT_LEFT },
        { NPC_SMALL_FORAGER, PILLAR_FRONT_LEFT }, { NPC_LARGE_RIPPER, PILLAR_FRONT_LEFT } } },
    { 80, { { NPC_SMALL_RIPPER, PILLAR_FRONT_LEFT }, { NPC_SMALL_RIPPER, PILLAR_FRONT_LEFT },
        { NPC_LARGE_RIPPER, PILLAR_FRONT_LEFT }, { NPC_SMALL_FORAGER, PILLAR_FRONT_RIGHT, 30 },
        { NPC_SMALL_FORAGER, PILLAR_FRONT_RIGHT, 30 }, { NPC_LARGE_FORAGER, PILLAR_FRONT_RIGHT, 30 },
        { NPC_LARGE_FORAGER, PILLAR_FRONT_RIGHT, 30 } } }
};

Trial const ProtectionSilver =
{
    { 40, { { NPC_SMALL_RIPPER, PILLAR_FRONT_RIGHT }, { NPC_LARGE_RIPPER, PILLAR_FRONT_RIGHT } } },
    { 40, { { NPC_LARGE_FORAGER, PILLAR_FRONT_LEFT }, { NPC_LARGE_FORAGER, PILLAR_FRONT_LEFT },
        { NPC_LARGE_FORAGER, PILLAR_FRONT_LEFT }, { NPC_SMALL_FORAGER, PILLAR_FRONT_LEFT },
        { NPC_SMALL_FORAGER, PILLAR_FRONT_LEFT }, { NPC_SMALL_FORAGER, PILLAR_FRONT_LEFT } } },
    { 40, { { NPC_SMALL_FLAMECALLER, PILLAR_FRONT_RIGHT }, { NPC_LARGE_RIPPER, PILLAR_FRONT_RIGHT } } },
    { 45, { { NPC_LARGE_FLAMECALLER, PILLAR_FRONT_LEFT }, { NPC_LARGE_FORAGER, PILLAR_FRONT_LEFT },
        { NPC_LARGE_FORAGER, PILLAR_FRONT_LEFT }, { NPC_SMALL_FORAGER, PILLAR_FRONT_LEFT },
        { NPC_SMALL_FORAGER, PILLAR_FRONT_LEFT } } },
    { 50, { { NPC_SMALL_FLAMECALLER, PILLAR_FRONT_RIGHT }, { NPC_SMALL_RIPPER, PILLAR_FRONT_RIGHT },
        { NPC_SMALL_RIPPER, PILLAR_FRONT_RIGHT }, { NPC_LARGE_FORAGER, PILLAR_FRONT_LEFT, 20 },
        { NPC_LARGE_FORAGER, PILLAR_FRONT_LEFT, 20 }, { NPC_LARGE_FORAGER, PILLAR_FRONT_LEFT, 20 } } },
    { 55, { { NPC_LARGE_WIND_GUARD, PILLAR_FRONT_RIGHT }, { NPC_SMALL_RIPPER, PILLAR_FRONT_RIGHT } } },
    { 60, { { NPC_LARGE_WIND_GUARD, PILLAR_FRONT_LEFT }, { NPC_LARGE_RIPPER, PILLAR_FRONT_LEFT },
        { NPC_SMALL_FLAMECALLER, PILLAR_FRONT_LEFT } } },
    { 65, { { NPC_LARGE_WIND_GUARD, PILLAR_FRONT_RIGHT }, { NPC_SMALL_FORAGER, PILLAR_FRONT_RIGHT },
        { NPC_SMALL_FORAGER, PILLAR_FRONT_RIGHT }, { NPC_SMALL_FORAGER, PILLAR_FRONT_RIGHT },
        { NPC_SMALL_FORAGER, PILLAR_FRONT_RIGHT }, { NPC_LARGE_FLAMECALLER, PILLAR_FRONT_LEFT, 20 },
        { NPC_SMALL_RIPPER, PILLAR_FRONT_LEFT, 20 } } }
};

Trial const ProtectionGold =
{
    { 40, { { NPC_SMALL_WIND_GUARD, PILLAR_FRONT_RIGHT }, { NPC_SMALL_RIPPER, PILLAR_FRONT_RIGHT } } },
    { 40, { { NPC_SMALL_FLAMECALLER, PILLAR_FRONT_LEFT }, { NPC_SMALL_FORAGER, PILLAR_FRONT_LEFT },
        { NPC_SMALL_FORAGER, PILLAR_FRONT_LEFT }, { NPC_LARGE_FORAGER, PILLAR_FRONT_LEFT },
        { NPC_LARGE_FORAGER, PILLAR_FRONT_LEFT } } },
    { 40, { { NPC_SMALL_AMBUSHER, PILLAR_BACK_LEFT }, { NPC_SMALL_RIPPER, PILLAR_FRONT_RIGHT },
        { NPC_SMALL_RIPPER, PILLAR_FRONT_RIGHT }, { NPC_SMALL_AMBUSHER, PILLAR_BACK_RIGHT, 15 } } },
    { 50, { { NPC_SMALL_WIND_GUARD, PILLAR_FRONT_LEFT }, { NPC_SMALL_RIPPER, PILLAR_FRONT_LEFT },
        { NPC_SMALL_AMBUSHER, PILLAR_BACK_RIGHT, 5 }, { NPC_SMALL_AMBUSHER, PILLAR_BACK_LEFT, 15 } } },
    { 50, { { NPC_SMALL_FLAMECALLER, PILLAR_FRONT_RIGHT }, { NPC_SMALL_WIND_GUARD, PILLAR_FRONT_LEFT, 15 },
        { NPC_SMALL_AMBUSHER, PILLAR_BACK_RIGHT, 25 } } },
    { 60, { { NPC_SMALL_CONQUEROR, GATE }, { NPC_SMALL_RIPPER, GATE } } },
    { 70, { { NPC_SMALL_CONQUEROR, PILLAR_LEFT }, { NPC_SMALL_WIND_GUARD, PILLAR_LEFT },
        { NPC_SMALL_AMBUSHER, PILLAR_BACK_RIGHT, 35 } } },
    { 80, { { NPC_LARGE_CONQUEROR, PILLAR_RIGHT }, { NPC_SMALL_FLAMECALLER, PILLAR_RIGHT },
        { NPC_LARGE_AMBUSHER, PILLAR_BACK_LEFT, 25 }, { NPC_SMALL_AMBUSHER, PILLAR_BACK_RIGHT, 40 } } },
    { 110, { { NPC_LARGE_FLAMECALLER, PILLAR_FRONT_LEFT }, { NPC_SMALL_AMBUSHER, PILLAR_BACK_RIGHT, 10 },
        { NPC_SMALL_WIND_GUARD, PILLAR_LEFT, 20 }, { NPC_LARGE_CONQUEROR, PILLAR_LEFT, 20 },
        { NPC_SMALL_AMBUSHER, PILLAR_BACK_LEFT, 50 }, { NPC_LARGE_AMBUSHER, PILLAR_BACK_RIGHT, 60 } } },
    { 120, { { NPC_SMALL_FLAMECALLER, PILLAR_FRONT_RIGHT }, { NPC_SMALL_WIND_GUARD, PILLAR_RIGHT, 15 },
        { NPC_LARGE_CONQUEROR, PILLAR_RIGHT, 15 }, { NPC_LARGE_CONQUEROR, PILLAR_RIGHT, 15 },
        { NPC_SMALL_AMBUSHER, PILLAR_BACK_LEFT, 25 }, { NPC_SMALL_AMBUSHER, PILLAR_BACK_RIGHT, 40 },
        { NPC_LARGE_AMBUSHER, PILLAR_BACK_LEFT, 60 }, { NPC_LARGE_AMBUSHER, PILLAR_BACK_RIGHT, 60 } } }
};

// The trial of healing
Trial const HealingBronze =
{
    { 25, { { NPC_SMALL_RIPPER_H, PILLAR_FRONT_RIGHT } } },
    { 30, { { NPC_LARGE_RIPPER_H, PILLAR_FRONT_LEFT } } },
    { 45, { { NPC_SMALL_RIPPER_H, PILLAR_FRONT_RIGHT }, { NPC_SMALL_HIVE_SINGER, PILLAR_FRONT_RIGHT } } },
    { 60, { { NPC_LARGE_RIPPER_H, PILLAR_FRONT_LEFT }, { NPC_LARGE_HIVE_SINGER, PILLAR_FRONT_LEFT } } },
    { 90, { { NPC_SMALL_RIPPER_H, PILLAR_FRONT_RIGHT }, { NPC_LARGE_RIPPER_H, PILLAR_FRONT_RIGHT },
        { NPC_SMALL_HIVE_SINGER, PILLAR_FRONT_LEFT, 20 }, { NPC_SMALL_HIVE_SINGER, PILLAR_FRONT_LEFT, 20 } }, 20 }
};

Trial const HealingSilver =
{
    { 35, { { NPC_LARGE_RIPPER_H, PILLAR_FRONT_RIGHT } } },
    { 35, { { NPC_SMALL_RIPPER_H, PILLAR_FRONT_LEFT }, { NPC_LARGE_HIVE_SINGER, PILLAR_FRONT_LEFT } } },
    { 40, { { NPC_SMALL_RIPPER_H, PILLAR_FRONT_RIGHT }, { NPC_SMALL_FLAMECALLER_H, PILLAR_FRONT_RIGHT } } },
    { 50, { { NPC_LARGE_RIPPER_H, PILLAR_FRONT_LEFT }, { NPC_LARGE_FLAMECALLER_H, PILLAR_FRONT_LEFT } } },
    { 60, { { NPC_LARGE_RIPPER_H, PILLAR_FRONT_RIGHT }, { NPC_SMALL_HIVE_SINGER, PILLAR_FRONT_RIGHT },
        { NPC_LARGE_FLAMECALLER_H, PILLAR_FRONT_LEFT, 20 } } },
    { 55, { { NPC_LARGE_RIPPER_H, PILLAR_FRONT_RIGHT }, { NPC_SMALL_AQUALYTE, PILLAR_FRONT_RIGHT } } },
    { 60, { { NPC_SMALL_FLAMECALLER_H, PILLAR_FRONT_LEFT }, { NPC_LARGE_AQUALYTE, PILLAR_FRONT_LEFT } } },
    { 65, { { NPC_SMALL_HIVE_SINGER, PILLAR_FRONT_RIGHT }, { NPC_SMALL_AQUALYTE, PILLAR_FRONT_RIGHT },
        { NPC_LARGE_FLAMECALLER_H, PILLAR_FRONT_LEFT, 25 }, { NPC_SMALL_RIPPER_H, PILLAR_FRONT_LEFT, 25 },
        { NPC_SMALL_RIPPER_H, PILLAR_FRONT_LEFT, 25 } }, 20 }
};

Trial const HealingGold =
{
    { 35, { { NPC_LARGE_FLAMECALLER_H, PILLAR_FRONT_RIGHT }, { NPC_SMALL_RIPPER_H, PILLAR_FRONT_RIGHT } } },
    { 45, { { NPC_LARGE_AQUALYTE, PILLAR_FRONT_LEFT }, { NPC_SMALL_HIVE_SINGER, PILLAR_FRONT_LEFT } } },
    { 40, { { NPC_SMALL_HIVE_SINGER, PILLAR_FRONT_RIGHT }, { NPC_SMALL_RIPPER_H, PILLAR_FRONT_RIGHT },
        { NPC_SMALL_TUNNELER, PILLAR_FRONT_RIGHT } } },
    { 55, { { NPC_LARGE_FLAMECALLER_H, PILLAR_FRONT_LEFT }, { NPC_SMALL_RIPPER_H, PILLAR_FRONT_LEFT },
        { NPC_LARGE_TUNNELER, PILLAR_FRONT_LEFT } } },
    { 65, { { NPC_SMALL_TUNNELER, PILLAR_FRONT_RIGHT }, { NPC_LARGE_AQUALYTE, PILLAR_FRONT_RIGHT },
        { NPC_SMALL_FLAMECALLER_H, PILLAR_FRONT_LEFT, 15 }, { NPC_SMALL_HIVE_SINGER, PILLAR_FRONT_LEFT, 15 } } },
    { 55, { { NPC_SMALL_RIPPER_H, GATE }, { NPC_SMALL_RIPPER_H, GATE }, { NPC_SMALL_CONQUEROR_H, GATE } } },
    { 65, { { NPC_SMALL_HIVE_SINGER, PILLAR_FRONT_RIGHT }, { NPC_LARGE_TUNNELER, PILLAR_FRONT_RIGHT },
        { NPC_SMALL_CONQUEROR_H, PILLAR_FRONT_RIGHT } } },
    { 65, { { NPC_LARGE_FLAMECALLER_H, PILLAR_FRONT_LEFT }, { NPC_SMALL_CONQUEROR_H, PILLAR_FRONT_LEFT } } },
    { 80, { { NPC_SMALL_FLAMECALLER_H, PILLAR_RIGHT }, { NPC_LARGE_CONQUEROR_H, PILLAR_RIGHT },
        { NPC_SMALL_AQUALYTE, PILLAR_LEFT, 15 }, { NPC_SMALL_HIVE_SINGER, PILLAR_LEFT, 15 } } },
    { 90, { { NPC_SMALL_TUNNELER, GATE }, { NPC_LARGE_CONQUEROR_H, GATE },
        { NPC_SMALL_AQUALYTE, PILLAR_FRONT_LEFT, 20 }, { NPC_SMALL_FLAMECALLER_H, PILLAR_FRONT_LEFT, 20 },
        { NPC_SMALL_CONQUEROR_H, PILLAR_FRONT_RIGHT, 40 }, { NPC_SMALL_HIVE_SINGER, PILLAR_FRONT_RIGHT, 40 } }, 45 }
};

// Endless takes the waves of gold.
Trial const* const Trials[DISCIPLINE_COUNT][MEDAL_ENDLESS] =
{
    { &DamageBronze,        &DamageSilver,      &DamageGold     },
    { &ProtectionBronze,    &ProtectionSilver,  &ProtectionGold },
    { &HealingBronze,       &HealingSilver,     &HealingGold    }
};

// Who says what when a wave starts, the greeting before the first wave included (Wave 0)
struct Speech
{
    uint8 Discipline;
    uint8 Medal;
    uint32 Wave;                                // counted from 1
    uint32 Speaker;
    uint8 Text;
};

Speech const Speeches[] =
{
    { DISCIPLINE_DAMAGE,     MEDAL_BRONZE,  0, NPC_ROTUN,  SAY_ROTUN_BRONZE         },
    { DISCIPLINE_DAMAGE,     MEDAL_BRONZE,  1, NPC_ROTUN,  SAY_ROTUN_SLAYER         },
    { DISCIPLINE_DAMAGE,     MEDAL_BRONZE,  3, NPC_ROTUN,  SAY_ROTUN_GUARDIAN       },
    { DISCIPLINE_DAMAGE,     MEDAL_BRONZE,  4, NPC_ROTUN,  SAY_ROTUN_VARMINT        },
    { DISCIPLINE_DAMAGE,     MEDAL_SILVER,  0, NPC_ROTUN,  SAY_ROTUN_SILVER         },
    { DISCIPLINE_DAMAGE,     MEDAL_SILVER,  3, NPC_ROTUN,  SAY_ROTUN_AMBER_WEAVER   },
    { DISCIPLINE_DAMAGE,     MEDAL_SILVER,  5, NPC_ROTUN,  SAY_ROTUN_MYSTIC         },
    { DISCIPLINE_DAMAGE,     MEDAL_GOLD,    0, NPC_ROTUN,  SAY_ROTUN_GOLD           },
    { DISCIPLINE_DAMAGE,     MEDAL_GOLD,    2, NPC_ROTUN,  SAY_ROTUN_BANANA_TOSSER  },
    { DISCIPLINE_DAMAGE,     MEDAL_GOLD,    5, NPC_ROTUN,  SAY_ROTUN_BANSHEE        },
    { DISCIPLINE_DAMAGE,     MEDAL_GOLD,    8, NPC_ROTUN,  SAY_ROTUN_SHA            },

    { DISCIPLINE_PROTECTION, MEDAL_BRONZE,  0, NPC_SIKARI, SAY_SIKARI_BRONZE        },
    { DISCIPLINE_PROTECTION, MEDAL_BRONZE,  1, NPC_SIKARI, SAY_SIKARI_RIPPER        },
    { DISCIPLINE_PROTECTION, MEDAL_BRONZE,  3, NPC_SIKARI, SAY_SIKARI_FORAGER       },
    { DISCIPLINE_PROTECTION, MEDAL_SILVER,  0, NPC_SIKARI, SAY_SIKARI_SILVER        },
    { DISCIPLINE_PROTECTION, MEDAL_SILVER,  3, NPC_SIKARI, SAY_SIKARI_FLAMECALLER   },
    { DISCIPLINE_PROTECTION, MEDAL_SILVER,  6, NPC_SIKARI, SAY_SIKARI_WIND_GUARD    },
    { DISCIPLINE_PROTECTION, MEDAL_GOLD,    0, NPC_SIKARI, SAY_SIKARI_GOLD          },
    { DISCIPLINE_PROTECTION, MEDAL_GOLD,    3, NPC_SIKARI, SAY_SIKARI_AMBUSHER      },
    { DISCIPLINE_PROTECTION, MEDAL_GOLD,    6, NPC_SIKARI, SAY_SIKARI_CONQUEROR     },

    { DISCIPLINE_HEALING,    MEDAL_BRONZE,  0, NPC_OTO,    SAY_OTO_BRONZE           },
    { DISCIPLINE_HEALING,    MEDAL_BRONZE,  1, NPC_KI,     SAY_KI_RIPPER            },
    { DISCIPLINE_HEALING,    MEDAL_BRONZE,  3, NPC_OTO,    SAY_OTO_HIVE_SINGER      },
    { DISCIPLINE_HEALING,    MEDAL_SILVER,  0, NPC_KAVAN,  SAY_KAVAN_SILVER         },
    { DISCIPLINE_HEALING,    MEDAL_SILVER,  3, NPC_KI,     SAY_KI_FLAMECALLER       },
    { DISCIPLINE_HEALING,    MEDAL_SILVER,  6, NPC_KAVAN,  SAY_KAVAN_AQUALYTE       },
    { DISCIPLINE_HEALING,    MEDAL_GOLD,    0, NPC_KI,     SAY_KI_GOLD              },
    { DISCIPLINE_HEALING,    MEDAL_GOLD,    3, NPC_SOOLI,  SAY_SOOLI_TUNNELER       },
    { DISCIPLINE_HEALING,    MEDAL_GOLD,    6, NPC_OTO,    SAY_OTO_CONQUEROR        }
};

struct Ally
{
    uint8 Discipline;
    uint32 Entry;
    Position Where;
    uint32 WorldState;
};

// The first one of a trial is the one the illusions go for.
Ally const Allies[] =
{
    { DISCIPLINE_PROTECTION, NPC_SIKARI, ArenaCenter,                         WORLD_STATE_HEALTH_SIKARI },
    { DISCIPLINE_HEALING,    NPC_OTO,    ArenaCenter,                         WORLD_STATE_HEALTH_OTO    },
    { DISCIPLINE_HEALING,    NPC_KI,     { 3794.78f, 524.70f, 639.0f, 3.0f }, WORLD_STATE_HEALTH_KI     },
    { DISCIPLINE_HEALING,    NPC_KAVAN,  { 3796.29f, 537.98f, 639.0f, 3.0f }, WORLD_STATE_HEALTH_KAVAN  },
    { DISCIPLINE_HEALING,    NPC_SOOLI,  { 3795.07f, 529.26f, 639.0f, 3.0f }, WORLD_STATE_HEALTH_SOOLI  }
};

ObjectData const creatureData[] =
{
    { NPC_ROTUN,    DATA_ROTUN  },
    { 0,            0           }
};

Position const Arrival = { 3765.39f, 516.38f, 639.81f, 2.62f };

uint32 const StepInterval = 200;
uint32 const GuestInterval = 3 * IN_MILLISECONDS;
uint32 const FirstBreak = 12 * IN_MILLISECONDS;     // to walk to the middle
uint32 const Break = 3 * IN_MILLISECONDS;

// The last wave of the trials of protection and healing: whoever holds out so long after its time has passed as well.
uint32 const LastWaveGrace = 60 * IN_MILLISECONDS;
}

class instance_proving_grounds : public InstanceMapScript
{
public:
    instance_proving_grounds() : InstanceMapScript(PVGScriptName, MapProvingGrounds) { }

    struct instance_proving_grounds_InstanceMapScript : public DCPandaria::ScenarioInstance, public TrialMaster
    {
        instance_proving_grounds_InstanceMapScript(Map* map) : ScenarioInstance(map,
            {
                { WORLD_STATE_CHOOSE,       "Speak with Trial Master Rotun to choose a trial."                      },
                { WORLD_STATE_DAMAGE,       "The trial of damage: defeat each wave before its time runs out!"       },
                { WORLD_STATE_PROTECTION,   "The trial of protection: keep Sikari alive!"                           },
                { WORLD_STATE_HEALING,      "The trial of healing: keep your four companions alive!"                },
                { WORLD_STATE_COMPLETED,    "Trial completed!"                                                      }
            }, NPC_TRIAL_CREDIT, Arrival)
        {
            SetHeaders(DataHeader);
            LoadObjectData(creatureData, nullptr);
        }

        void OnPlayerEnter(Player* player) override
        {
            ScenarioInstance::OnPlayerEnter(player);

            // Playerbots arrive before the player they follow.
            if (!player->IsGameMaster() && !DCPandaria::IsBot(player) && !GetOwner())
                _owner = player->GetGUID();
        }

        void OnPlayerLeave(Player* player) override
        {
            ScenarioInstance::OnPlayerLeave(player);
            player->RemoveAurasDueToSpell(SPELL_XUENS_PRESENCE);

            if (_owner == player->GetGUID())
                _owner.Clear();

            if (_fighter == player->GetGUID())
                _isLost = true;
        }

        void Update(uint32 diff) override
        {
            ScenarioInstance::Update(diff);

            _stepTime += diff;
            if (_stepTime < StepInterval)
                return;

            uint32 const step = _stepTime;
            _stepTime = 0;

            _guestTime += step;
            if (_guestTime >= GuestInterval)
            {
                _guestTime = 0;
                SendGuestsOut();
            }

            if (IsTrialRunning())
                UpdateTrial(step);
            else if (GetStage() != STAGE_CHOOSE && GetStage() != STAGE_COMPLETED)
                StartStage(STAGE_CHOOSE);           // the server was stopped during a trial
        }

        // ---------------------------------------------------------------------------------- what the creatures ask
        bool IsTrialRunning() const override { return !_fighter.IsEmpty(); }
        uint8 GetDiscipline() const override { return _discipline; }

        bool StartTrial(Player* player, uint8 discipline, uint8 medal) override
        {
            if (IsTrialRunning() || !player->IsAlive() || discipline >= DISCIPLINE_COUNT || medal >= MEDAL_COUNT)
                return false;

            if (player->GetGUID() != _owner && !player->IsGameMaster())
                return false;

            _fighter = player->GetGUID();
            _discipline = discipline;
            _medal = medal;
            _wave = 0;
            _isLost = false;
            _hasAllCredits = false;
            _isWaveOn = false;
            _time = FirstBreak;

            StartStage(STAGE_FIRST_TRIAL + discipline);
            ShowWorldState(WORLD_STATE_MEDAL + medal, 1);
            for (Ally const& ally : Allies)
                if (ally.Discipline == discipline)
                    SummonAlly(ally, player);

            SayFor(0);
            ShowTrial();
            return true;
        }

        void LoseTrial() override { _isLost = true; }

        Player* GetFighter() const override
        {
            for (auto const& ref : instance->GetPlayers())
                if (Player* player = ref.GetSource())
                    if (player->GetGUID() == _fighter)
                        return player;

            return nullptr;
        }

        std::vector<Creature*> GetIllusions() const override { return GetLiving(_illusions); }
        std::vector<Creature*> GetCompanions() const override { return GetLiving(_allies); }

    protected:
        // Whoever falls in a trial has lost it.
        bool CanRevive() const override { return !IsTrialRunning(); }

    private:
        // ---------------------------------------------------------------------------------- helpers
        std::vector<Creature*> GetLiving(GuidVector const& guids) const
        {
            std::vector<Creature*> creatures;
            for (ObjectGuid const& guid : guids)
                if (Creature* creature = instance->GetCreature(guid))
                    if (creature->IsAlive())
                        creatures.push_back(creature);

            return creatures;
        }

        void Despawn(GuidVector& guids, Milliseconds delay = 0ms)
        {
            for (ObjectGuid const& guid : guids)
                if (Creature* creature = instance->GetCreature(guid))
                    creature->DespawnOrUnsummon(delay);

            guids.clear();
        }

        Player* GetOwner() const
        {
            for (auto const& ref : instance->GetPlayers())
                if (Player* player = ref.GetSource())
                    if (player->GetGUID() == _owner)
                        return player;

            return nullptr;
        }

        // The trials are for one player. The guide leaves playerbots outside, but there are other ways in.
        void SendGuestsOut()
        {
            std::vector<Player*> guests;
            for (auto const& ref : instance->GetPlayers())
                if (Player* player = ref.GetSource())
                    if (player->GetGUID() != _owner && !player->IsGameMaster() && player->IsAlive())
                        guests.push_back(player);

            if (guests.empty())
                return;

            // Nobody of them is left to be the owner: the next real player is.
            if (!GetOwner())
            {
                auto const next = std::find_if(guests.begin(), guests.end(),
                    [](Player const* guest) { return !DCPandaria::IsBot(guest); });
                if (next != guests.end())
                {
                    _owner = (*next)->GetGUID();
                    guests.erase(next);
                }
            }

            bool isPersonThere = false;
            for (Player* guest : guests)
            {
                isPersonThere |= !DCPandaria::IsBot(guest);
                if (guest->IsInCombat())
                    guest->CombatStop(true);

                DCPandaria::LeaveScenario(guest);
            }

            if (isPersonThere)
                DCPandaria::SayIfText(GetCreature(DATA_ROTUN), SAY_ROTUN_GUESTS);
        }

        Creature* GetSpeaker(uint32 entry)
        {
            if (entry == NPC_ROTUN)
                return GetCreature(DATA_ROTUN);

            for (Creature* ally : GetCompanions())
                if (ally->GetEntry() == entry)
                    return ally;

            return nullptr;
        }

        // ---------------------------------------------------------------------------------- a trial
        Trial const& GetTrial() const
        {
            return *Trials[_discipline][std::min<uint8>(_medal, MEDAL_GOLD)];
        }

        Wave const& GetWave() const
        {
            Trial const& trial = GetTrial();
            return trial[_wave % trial.size()];
        }

        bool IsLastWave() const
        {
            return _medal != MEDAL_ENDLESS && _wave + 1 >= GetTrial().size();
        }

        void SayFor(uint32 wave)
        {
            uint8 const medal = std::min<uint8>(_medal, MEDAL_GOLD);
            for (Speech const& speech : Speeches)
                if (speech.Discipline == _discipline && speech.Medal == medal && speech.Wave == wave)
                    DCPandaria::SayIfText(GetSpeaker(speech.Speaker), speech.Text);
        }

        void SummonAlly(Ally const& ally, Player const* player)
        {
            Creature* creature = instance->SummonCreature(ally.Entry, ally.Where);
            if (!creature)
                return;

            // That of the race: a game master's own one would make friends of the illusions.
            ChrRacesEntry const* race = sChrRacesStore.LookupEntry(player->getRace());
            creature->SetFaction(race ? race->FactionID : player->GetFaction());
            _allies.push_back(creature->GetGUID());
        }

        void SummonIllusion(Illusion const& illusion)
        {
            Position where = Spots[illusion.Where];

            // Groups come through one gate: a step apart from each other
            if (illusion.Where >= PILLAR_FRONT_RIGHT && illusion.Where <= GATE)
            {
                where.m_positionX += frand(-2.5f, 2.5f);
                where.m_positionY += frand(-2.5f, 2.5f);
                where.SetOrientation(where.GetAngle(&ArenaCenter));
            }

            float const height = instance->GetHeight(PHASEMASK_NORMAL, where.GetPositionX(), where.GetPositionY(),
                where.GetPositionZ() + 2.0f);
            if (height > INVALID_HEIGHT)
                where.m_positionZ = height + 0.05f;

            TempSummon* creature = instance->SummonCreature(illusion.Entry, where);
            if (!creature)
                return;

            if (illusion.Entry == NPC_BERSERKING)
            {
                _runes.push_back(creature->GetGUID());
                return;
            }

            if (illusion.Fuse)
                creature->AI()->SetData(DATA_FUSE, illusion.Fuse);

            // Endless: each wave is a little stronger than the one before.
            if (_medal == MEDAL_ENDLESS && _wave)
            {
                int32 const health = _discipline == DISCIPLINE_HEALING ? 0 : int32(_wave) *
                    (_discipline == DISCIPLINE_DAMAGE ? 2 : 3);
                if (health)
                    creature->CastCustomSpell(SPELL_ENDLESS_HEALTH, SPELLVALUE_BASE_POINT0, health, creature, true);

                if (_discipline != DISCIPLINE_DAMAGE)
                    creature->CastCustomSpell(SPELL_ENDLESS_DAMAGE, SPELLVALUE_BASE_POINT0, int32(_wave) * 3,
                        creature, true);

                creature->SetFullHealth();
            }

            _illusions.push_back(creature->GetGUID());
        }

        void StartWave(Player* fighter)
        {
            _isWaveOn = true;
            _time = 0;
            _hasTimeWarp = GetWave().TimeWarpAfter != 0;
            Despawn(_runes);
            std::erase_if(_illusions, [this](ObjectGuid const& guid)
            {
                Creature const* creature = instance->GetCreature(guid);
                return !creature || !creature->IsAlive();
            });

            fighter->CastSpell(fighter, SPELL_XUENS_PRESENCE, true);

            for (Illusion const& illusion : GetWave().Illusions)
            {
                if (illusion.After)
                    _toCome.push_back(illusion);
                else
                    SummonIllusion(illusion);
            }

            SayFor(_wave + 1);
            if (_medal == MEDAL_ENDLESS)
                Announce(Acore::StringFormat("Wave {}", _wave + 1));
            else
                Announce(Acore::StringFormat("Wave {} of {}", _wave + 1, GetTrial().size()));
        }

        // Late ones come when it is their time, or when nobody else is left.
        void UpdateArrivals()
        {
            bool const isEmpty = GetIllusions().empty();
            std::vector<Illusion> const toCome = std::move(_toCome);
            _toCome.clear();
            for (Illusion const& illusion : toCome)
            {
                if (_time >= illusion.After * IN_MILLISECONDS || (isEmpty && illusion.After == toCome.front().After))
                    SummonIllusion(illusion);
                else
                    _toCome.push_back(illusion);
            }

            if (_hasTimeWarp && _time >= GetWave().TimeWarpAfter * IN_MILLISECONDS)
            {
                _hasTimeWarp = false;
                if (Creature* kavan = GetSpeaker(NPC_KAVAN))
                    kavan->AI()->DoAction(ACTION_TIME_WARP);
            }
        }

        void EndWave()
        {
            _isWaveOn = false;
            _time = Break;
            ++_wave;

            // Endless: the first round is a trial of gold.
            if (_medal == MEDAL_ENDLESS && _wave == GetTrial().size())
                GiveCredits();
        }

        void UpdateTrial(uint32 step)
        {
            Player* fighter = GetFighter();
            if (_isLost || !fighter || !fighter->IsAlive() || GetCompanions().size() < _allies.size())
            {
                FinishLost();
                return;
            }

            if (!_isWaveOn)
            {
                if (_time > step)
                    _time -= step;
                else
                    StartWave(fighter);

                ShowTrial();
                return;
            }

            _time += step;
            if (!_toCome.empty() || _hasTimeWarp)
                UpdateArrivals();

            uint32 const waveTime = GetWave().Seconds * IN_MILLISECONDS;
            bool const isClear = _toCome.empty() && GetIllusions().empty();
            if (isClear)
            {
                if (IsLastWave())
                {
                    FinishWon();
                    return;
                }

                EndWave();
            }
            else if (_time >= waveTime)
            {
                if (_discipline == DISCIPLINE_DAMAGE)
                {
                    FinishLost();
                    return;
                }

                if (!IsLastWave())
                {
                    EndWave();
                    _time = 0;                      // the next one does not wait
                }
                else if (_time >= waveTime + LastWaveGrace)
                {
                    FinishWon();
                    return;
                }
            }

            ShowTrial();
        }

        void ShowTrial()
        {
            uint32 const waveTime = GetWave().Seconds * IN_MILLISECONDS;
            uint32 const rest = _isWaveOn ? (waveTime > _time ? waveTime - _time : 0) : _time;
            uint32 const seconds = (rest + IN_MILLISECONDS - 1) / IN_MILLISECONDS;
            bool const isNextWave = !_isWaveOn || (_discipline != DISCIPLINE_DAMAGE && !IsLastWave());

            ShowWorldState(WORLD_STATE_WAVE, _wave + 1);
            ShowWorldState(WORLD_STATE_NEXT_WAVE_IN, isNextWave ? seconds : 0);
            ShowWorldState(WORLD_STATE_TIME_LEFT, isNextWave ? 0 : seconds);
            ShowWorldState(WORLD_STATE_ILLUSIONS, uint32(GetIllusions().size() + _toCome.size()));

            std::vector<Creature*> const allies = GetCompanions();
            for (Ally const& ally : Allies)
            {
                auto const itr = std::find_if(allies.begin(), allies.end(),
                    [&ally](Creature const* creature) { return creature->GetEntry() == ally.Entry; });
                ShowWorldState(ally.WorldState, itr != allies.end() ? uint32(std::ceil((*itr)->GetHealthPct())) : 0);
            }
        }

        // All credits go to the fighter, none to a friend who came in to watch: so FinishScenario gives none here.
        void GiveCredits()
        {
            Player* fighter = GetFighter();
            if (!fighter || _hasAllCredits)
                return;

            _hasAllCredits = _medal == MEDAL_ENDLESS;
            fighter->KilledMonsterCredit(NPC_TRIAL_CREDIT);
            if (_medal >= MEDAL_SILVER)
                fighter->KilledMonsterCredit(NPC_SILVER_CREDIT);
            if (_medal >= MEDAL_GOLD)
                fighter->KilledMonsterCredit(NPC_GOLD_CREDIT);
        }

        void FinishWon()
        {
            GiveCredits();
            DCPandaria::SayIfText(GetCreature(DATA_ROTUN), SAY_ROTUN_SUCCESS);
            DCPandaria::SayIfText(GetSpeaker(NPC_SOOLI), SAY_SOOLI_SUCCESS, nullptr, 3s);
            ClearArena(10s);
            FinishScenario(false);
        }

        void FinishLost()
        {
            // An endless trial ends like this, but not without a result.
            bool const isPassed = _hasAllCredits;
            if (isPassed)
                Announce(Acore::StringFormat("You came as far as wave {}.", _wave + 1));

            DCPandaria::SayIfText(GetCreature(DATA_ROTUN), isPassed ? SAY_ROTUN_SUCCESS : SAY_ROTUN_LOST);
            ClearArena(0ms);
            if (isPassed)
                FinishScenario(false);
            else
                StartStage(STAGE_CHOOSE);
        }

        void ClearArena(Milliseconds alliesStay)
        {
            if (Player* fighter = GetFighter())
                fighter->RemoveAurasDueToSpell(SPELL_XUENS_PRESENCE);

            _fighter.Clear();
            _isLost = false;
            _isWaveOn = false;
            _hasTimeWarp = false;
            _toCome.clear();
            Despawn(_illusions);
            Despawn(_runes);
            Despawn(_allies, alliesStay);

            for (uint32 worldState = WORLD_STATE_MEDAL; worldState <= WORLD_STATE_HEALTH_SOOLI; ++worldState)
                ShowWorldState(worldState, 0);
        }

        ObjectGuid _owner;                      // the one player who may stay here
        ObjectGuid _fighter;                    // empty: no trial runs
        uint8 _discipline = DISCIPLINE_DAMAGE;
        uint8 _medal = MEDAL_BRONZE;
        uint32 _wave = 0;
        uint32 _time = 0;                       // since the start of the wave, or until the next one
        bool _isWaveOn = false;
        bool _isLost = false;
        bool _hasTimeWarp = false;
        bool _hasAllCredits = false;

        std::vector<Illusion> _toCome;
        GuidVector _illusions;
        GuidVector _allies;
        GuidVector _runes;

        uint32 _stepTime = 0;
        uint32 _guestTime = 0;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_proving_grounds_InstanceMapScript(map);
    }
};

void AddSC_instance_proving_grounds()
{
    new instance_proving_grounds();

    // Trial Master Rotun, Temple of the White Tiger in Kun-Lai. Inside he has another entry.
    DCPandaria::AddScenarioGuide({ NPC_ROTUN_OUTSIDE, MapProvingGrounds, 230,
        "Take me to the Proving Grounds. (Scenario for one player)",
        Arrival, WorldLocation(870, 3757.0f, 525.0f, 639.7f, 3.33f), TEAM_NEUTRAL, 0, true });
}
