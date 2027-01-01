/*
 * The Secret Ingredient (map 1157): ids the files of the scenario share.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8 (src/server/scripts/Pandaria/Scenarios/SecretIngridient at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 */

#ifndef DEF_THE_SECRET_INGREDIENT_DC_H
#define DEF_THE_SECRET_INGREDIENT_DC_H

#include "CreatureAIImpl.h"

namespace SecretIngredient
{
#define SISScriptName "instance_the_secret_ingredient"
constexpr char const* DataHeader = "SIS";

uint32 const MapSecretIngredient = 1157;

enum SISStages
{
    STAGE_LESSON                = 0,
    STAGE_SHIFT                 = 1,
    STAGE_RUSH                  = 2
};

enum SISDataTypes
{
    // Creatures
    DATA_SUNGSHIN               = 20,           // 73316

    // Messages to the instance
    DATA_OPEN                   = 40,           // set: a player needs no lesson. get: 1 while the lesson runs
    DATA_CARTS                  = 41            // get: 1 while soups are cooked
};

enum SISCreatures
{
    NPC_SUNGSHIN                = 73316,
    NPC_LIN_CHAO_WEI            = 873200,       // a copy of 72426

    // The first of two each: a man, and a woman under the next entry, or the other way round
    NPC_MERCHANT                = 72913,
    NPC_SCHOLAR                 = 72915,
    NPC_FARMHAND                = 72917,
    NPC_IMPATIENT_MERCHANT      = 72919,
    NPC_IMPATIENT_SCHOLAR       = 72921,
    NPC_IMPATIENT_FARMHAND      = 72923,
    NPC_HUNGRY_MERCHANT         = 72925,
    NPC_HUNGRY_SCHOLAR          = 72948,
    NPC_HUNGRY_FARMHAND         = 72950,

    // What the quests want
    NPC_CREDIT_SCENARIO         = 72984,        // 33027
    NPC_CREDIT_SHIFT            = 73417,        // 33146
    NPC_CREDIT_BONUS            = 74052         // 33358
};

enum SISObjects
{
    GO_CART_NOODLE              = 873200,       // to click
    GO_CART_DRAGONS_NEST        = 873201,
    GO_CART_TREASURES           = 873202,
    GO_BOWL_NOODLE              = 873203,       // over the head of a guest and on the table
    GO_BOWL_DRAGONS_NEST        = 873204,
    GO_BOWL_TREASURES           = 873205
};

enum SISSpells
{
    SPELL_MAKE_NOODLE           = 146421,       // cast by the players, gives the bowl below
    SPELL_MAKE_DRAGONS_NEST     = 146422,
    SPELL_MAKE_TREASURES        = 146423,
    SPELL_CARRY_NOODLE          = 949200,       // MoP: 146440 to 146442
    SPELL_CARRY_DRAGONS_NEST    = 949201,
    SPELL_CARRY_TREASURES       = 949202,
    SPELL_WAITING_FOR_FOOD      = 146448,
    SPELL_EAT_NOODLE            = 146472,
    SPELL_EAT_DRAGONS_NEST      = 146473,
    SPELL_EAT_TREASURES         = 146474
};

template <class AI, class T>
inline AI* GetSISAI(T* obj)
{
    return GetInstanceAI<AI>(obj, SISScriptName);
}

#define RegisterSISCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetSISAI)
}

#endif
