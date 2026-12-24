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
 * Siege of Orgrimmar - Paragons of the Klaxxi
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/SiegeOfOrgrimmar/boss_paragons_of_the_klaxxi.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   boss_soo_klaxxi_paragons           creature 71592 (nobody sees it; it runs the fight)
 *   npc_soo_mantid_amber               creature 71628
 *   boss_soo_kilruk                    creature 71161 (has the loot and the credit)
 *   boss_soo_xaril                     creature 71157
 *   boss_soo_kaztik                    creature 71156
 *   boss_soo_korven                    creature 71155
 *   boss_soo_iyyokuk                   creature 71160
 *   boss_soo_karoz                     creature 71154
 *   boss_soo_skeer                     creature 71152
 *   boss_soo_rikkal                    creature 71158
 *   boss_soo_hisek                     creature 71153
 *   npc_soo_klaxxi_encasement          creature 71407
 *   npc_soo_hungry_kunchong            creature 71420
 *   npc_soo_klaxxi_blood               creature 71542
 *   npc_soo_amber_parasite             creature 71578
 *   npc_soo_eerie_fog                  creature 71453
 *   spell_soo_klaxxi_*                 what the Paragons cast, see PORT_NOTES_4.md
 *   spell_soo_power_*                  what players take over from a beaten Paragon
 *
 * Nine Paragons, three of them fight at the same time. Whoever falls is followed by the next one in a fixed order, and
 * the others are healed and grow stronger. A player can take over a power from each beaten Paragon. The fight is won
 * when the ninth one falls.
 *
 * DC deltas vs LoA:
 *   * The nine are placed by the script around the chamber as soon as somebody is near, not after the intro.
 *   * The fight starts with a click on the amber. In a raid of bots it starts by itself once the chamber is cleared.
 *   * A beaten Paragon lies on the ground and answers to a normal click (LoA: spell click). Whoever takes the power
 *     needs the role LoA asks for; a Paragon gives it to one player, a player takes one. Bots take none.
 *   * MoP's own auto attacks (Hew and the like) are normal swings that add the debuff.
 *   * Who is hit is chosen by the script, not by the area dummies of the spells: players only, tanks last.
 *   * All that was an area trigger is counted by the script once a second or less; the spells of the area triggers show
 *     it (the vapours of the yellow reaction: a stock picture).
 *   * Bots walk out of burning ground and amber if nothing keeps them, and out of nothing else. What lies on the ground
 *     takes 3 % of their health per second, a blow to be dodged at most 30 %. Where MoP asks players to stand
 *     together, bots count as being there.
 *   * Fiery Edge hits those who share a colour or a shape of their symbols (LoA: anybody).
 *   * Mesmerize takes the player to the Kunchong at a walk. Hungry Kunchongs cannot be attacked before that.
 *   * Damage of bots on a Paragon in amber goes to the amber.
 *   * The adds of a beaten Paragon go with it.
 *   * Reave does not draw players in, and the raid gets no titles or achievements.
 */

#include "Containers.h"
#include "GameTime.h"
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
enum KlaxxiSpells
{
    // All of them
    SPELL_READY_TO_FIGHT            = 143542,
    SPELL_PARAGONS_PURPOSE          = 143482,
    SPELL_PARAGONS_PURPOSE_HEAL     = 143483,
    SPELL_BERSERK                   = 146982,
    SPELL_CLICK_ME                  = 144833,
    SPELL_FIGHT_STARTER             = 143548,

    // Kil'ruk the Wind-Reaver
    SPELL_EXPOSED_VEINS             = 142931,
    SPELL_GOUGE                     = 143939,
    SPELL_MUTILATE                  = 143941,
    SPELL_DEATH_FROM_ABOVE          = 142232,
    // Look: the mark of the Iron Juggernaut's mortar. Kil'ruk's own (144126) is the same beam, but only a flash.
    SPELL_DEATH_FROM_ABOVE_MARK     = 146027,
    SPELL_REAVE                     = 148676,       // channel, 142228 every second

    // Xaril the Poisoned Mind
    SPELL_TENDERIZING_STRIKES       = 142929,
    SPELL_TOXIN_BLUE                = 142532,
    SPELL_TOXIN_RED                 = 142533,
    SPELL_TOXIN_YELLOW              = 142534,
    SPELL_CAUSTIC_BLOOD             = 142315,
    SPELL_BLOODY_EXPLOSION          = 142317,
    SPELL_CATALYST_BLUE             = 142725,
    SPELL_CATALYST_RED              = 142726,
    SPELL_CATALYST_YELLOW           = 142727,
    SPELL_CATALYST_ORANGE           = 142728,
    SPELL_CATALYST_PURPLE           = 142729,
    SPELL_CATALYST_GREEN            = 142730,
    SPELL_REACTION_BLUE             = 142735,
    SPELL_REACTION_RED              = 142736,
    SPELL_NOXIOUS_VAPORS            = 142797,
    SPELL_EXPLOSIVE_RING            = 142803,
    SPELL_EXPLOSIVE_RING_FAST       = 144191,       // look: balls that roll 25 yards in 5 seconds
    SPELL_EXPLOSIVE_RING_MEDIUM     = 144192,       // 20 in 6
    SPELL_EXPLOSIVE_RING_SLOW       = 144193,       // 15 in 7
    SPELL_CANNED_HEAT_START         = 143570,       // 143572 after three seconds
    SPELL_CANNED_HEAT               = 143572,
    SPELL_CANNED_HEAT_FIRE          = 143575,       // look
    SPELL_CANNED_HEAT_DAMAGE        = 143576,
    SPELL_EERIE_FOG_CLOUD           = 142812,       // look
    SPELL_EERIE_FOG                 = 142945,
    SPELL_CHILLED_TO_THE_BONE       = 144216,

    // Kaz'tik the Manipulator
    SPELL_SONIC_PROJECTION          = 143765,       // the cast, and as an aura the look of the bolt
    SPELL_SONIC_PROJECTION_DAMAGE   = 143768,
    SPELL_MESMERIZE                 = 142668,
    SPELL_MESMERIZE_AURA            = 142671,
    SPELL_HUNGRY                    = 142630,       // 142638 every second
    SPELL_THICK_SHELL               = 142667,
    SPELL_DEVOUR                    = 142649,
    SPELL_MOLT                      = 142651,
    SPELL_SWIPE                     = 142655,

    // Korven the Prime
    SPELL_SHIELD_BASH               = 143974,
    SPELL_VICIOUS_ASSAULT           = 143977,
    SPELL_VICIOUS_ASSAULT_BLEED     = 143979,
    SPELL_ENCASE_IN_AMBER           = 142564,
    SPELL_AMBER_REGENERATION        = 142576,
    SPELL_AMBER_BARRIER             = 144120,

    // Iyyokuk the Lucid
    SPELL_CALCULATED                = 144095,
    SPELL_DIMINISH                  = 143666,
    SPELL_FIERY_EDGE                = 142416,
    SPELL_FIERY_EDGE_BEAM           = 142811,       // the client draws both from their caster to whoever wears them
    SPELL_FIERY_EDGE_BURNS          = 142808,
    SPELL_FIERY_EDGE_DAMAGE         = 142809,

    // Ka'roz the Locust
    SPELL_STORE_KINETIC_ENERGY      = 143709,
    SPELL_FLASH                     = 143700,
    SPELL_WHIRLING                  = 143701,
    SPELL_WHIRLING_DAMAGE           = 143702,
    SPELL_HURL_AMBER                = 143733,
    SPELL_CAUSTIC_AMBER             = 143735,
    SPELL_CAUSTIC_AMBER_POOL        = 143740,       // look

    // Skeer the Bloodseeker
    SPELL_HEWN                      = 143275,
    SPELL_BLOODLETTING              = 143280,
    SPELL_BLOOD_INFUSION            = 143294,

    // Rik'kal the Dissector
    SPELL_GENETIC_ALTERATION        = 143279,
    SPELL_INJECTION                 = 143339,
    SPELL_MUTATE                    = 143337,
    SPELL_FAULTY_MUTATION           = 148589,
    SPELL_FAULTY_MUTATION_DEATH     = 148587,
    SPELL_FEED                      = 143362,

    // Hisek the Swarmkeeper
    SPELL_MULTI_SHOT                = 144839,
    SPELL_AIM                       = 142948,
    SPELL_AIM_THROW_BACK            = 143505,
    SPELL_AIM_ROOT                  = 144759,
    SPELL_FIRE                      = 142950,
    SPELL_SONIC_RESONANCE           = 144094,
    SPELL_RAPID_FIRE                = 143243,
    SPELL_SONIC_PULSE               = 143240,
    SPELL_SONIC_PULSE_WAVE          = 143226,       // look

    // The powers: a mark on the player, which brings a bar with the button (142269 and so on)
    SPELL_POWER_OF_SKEER            = 141851,
    SPELL_POWER_OF_HISEK            = 141852,
    SPELL_POWER_OF_KAROZ            = 141853,
    SPELL_POWER_OF_KORVEN           = 141854,
    SPELL_POWER_OF_KAZTIK           = 141855,
    SPELL_POWER_OF_XARIL            = 141856,
    SPELL_POWER_OF_RIKKAL           = 141857,
    SPELL_POWER_OF_IYYOKUK          = 141858,
    SPELL_POWER_OF_KILRUK           = 141859,
    SPELL_PLAYER_REAVE_DAMAGE       = 142272,
    SPELL_PLAYER_ENCASE             = 142618,
    SPELL_PLAYER_POULTICE_STORE     = 142877,
    SPELL_PLAYER_POULTICE_HEAL      = 142897,
    SPELL_PLAYER_REGENERATION       = 143322,
    SPELL_PLAYER_HURL_AMBER         = 143966,
    SPELL_MUTATION_FIERY_TAIL       = 144182,
    SPELL_MUTATION_SWIPE            = 144275
};

uint32 const Bloodletting[] = { 143287, 143288, 143289, 143284 };       // missiles, 71542 where they land

// Iyyokuk's symbols: a shape and a colour each.
uint32 const Symbols[5][4] =
{
    { 143605, 143607, 143608, 143609 },             // swords
    { 143610, 143612, 143613, 143614 },             // drums
    { 143615, 143617, 143618, 143619 },             // bombs
    { 143620, 143622, 143623, 143624 },             // mantids
    { 143627, 143629, 143630, 143631 }              // staves
};

enum KlaxxiTexts
{
    KLAXXI_INTRO                    = 0,
    KLAXXI_JOIN                     = 1,
    KLAXXI_LANDED                   = 2             // only Xaril and Iyyokuk
};

enum KlaxxiEvents
{
    // The one who runs the fight
    EVENT_PLACE_KLAXXI              = 1,
    EVENT_INTRO,
    EVENT_HEROIC_PURPOSE,
    EVENT_BERSERK,

    EVENT_GOUGE,
    EVENT_DEATH_FROM_ABOVE,
    EVENT_REAVE,

    EVENT_CATALYST,
    EVENT_CAUSTIC_BLOOD,

    EVENT_SONIC_PROJECTION,
    EVENT_KUNCHONG,
    EVENT_MESMERIZE,

    EVENT_SHIELD_BASH,
    EVENT_ENCASE,

    EVENT_CALCULATE,
    EVENT_DIMINISH,
    EVENT_FIERY_EDGE,

    EVENT_FLASH,
    EVENT_HURL_AMBER,

    EVENT_BLOODLETTING,

    EVENT_INJECTION,
    EVENT_MUTATE,

    EVENT_MULTI_SHOT,
    EVENT_AIM,
    EVENT_RAPID_FIRE,

    EVENT_SWIPE,
    EVENT_FEED,

    // From here on: the next steps of something that has begun. They run while the Paragon is busy with it.
    EVENT_FOLLOW_UPS                = 100,
    EVENT_MUTILATE,
    EVENT_ABOVE_JUMP,
    EVENT_ABOVE_STRIKE,
    EVENT_REAVE_CHANNEL,
    EVENT_REAVE_END,
    EVENT_REACTION,
    EVENT_SONIC_WAVE,
    EVENT_MESMERIZE_TARGET,
    EVENT_ASSAULT,
    EVENT_ASSAULT_END,
    EVENT_FIERY_EDGE_LINK,
    EVENT_FLASH_CHARGE,
    EVENT_FLASH_HIT,
    EVENT_HURL_JUMP,
    EVENT_HURL_THROW,
    EVENT_HURL_BACK,
    EVENT_HURL_END,
    EVENT_BLOODS,
    EVENT_PARASITES,
    EVENT_AIM_ROOT,
    EVENT_AIM_SHOT,
    EVENT_RAPID_FIRE_END
};

enum KlaxxiActions
{
    ACTION_KLAXXI_START             = 50,           // to the one who runs the fight: from the amber
    ACTION_KLAXXI_BEATEN,                           // to the same: from a Paragon
    ACTION_KLAXXI_READY,                            // to a Paragon: it is the next one
    ACTION_KLAXXI_JOIN,
    ACTION_KLAXXI_PURPOSE,                          // another one has fallen
    ACTION_KLAXXI_STRONGER,                         // heroic, every half minute
    ACTION_KLAXXI_BERSERK,
    ACTION_KLAXXI_ENCASE,
    ACTION_KLAXXI_LEAVE,                            // the fight is lost
    ACTION_KLAXXI_OVER,                             // the fight is won
    ACTION_KUNCHONG_GROW
};

enum KlaxxiData
{
    DATA_KLAXXI_STATE               = 1,
    DATA_KLAXXI_BERSERK             = 2,
    DATA_KUNCHONG_HUNGRY            = 3,
    DATA_KLAXXI_BUSY                = 4,

    GUID_KLAXXI_TARGET              = 1,            // for the spells that aim at one player only
    GUID_KLAXXI_INJECTED            = 2,
    GUID_KUNCHONG_FOOD              = 3,

    POINT_KLAXXI_LANDED             = 1
};

enum class KlaxxiState : uint8
{
    Waiting,
    Joining,
    Fighting,
    Beaten,
    Over
};

enum class KlaxxiRole : uint8
{
    Any,
    Tank,
    Healer,
    Damage
};

// The amber in the middle of the chamber.
Position const KlaxxiCenter         = { 1582.95f, -5685.20f, -314.63f, 0.0f };
float const ChamberRadius           = 90.0f;        // for wipe checks and everybody who can be hit
float const FloorRadius             = 46.0f;        // where somebody can land
uint32 const KunchongLimit          = 12;
uint32 const ParasiteLimit          = 32;

struct KlaxxiInfo
{
    uint32 Data;
    uint32 Entry;
    Position Perch;
    uint32 JumpDelay;           // between the call and the jump, in ms
    uint8 DeathText;
    bool HasJoinText;
    KlaxxiRole Role;            // of the player who can take the power
    uint32 Power;
};

// In the order in which they join the fight.
KlaxxiInfo const Klaxxi[] =
{
    { DATA_RIKKAL,  NPC_RIKKAL_THE_DISSECTOR,   { 1624.32f, -5730.02f, -290.92f, 2.332f }, 5000, 2, true,
        KlaxxiRole::Any,    SPELL_POWER_OF_RIKKAL  },
    { DATA_HISEK,   NPC_HISEK_THE_SWARMKEEPER,  { 1519.40f, -5637.15f, -291.02f, 5.624f }, 6000, 1, false,
        KlaxxiRole::Damage, SPELL_POWER_OF_HISEK   },
    { DATA_SKEER,   NPC_SKEER_THE_BLOODSEEKER,  { 1608.89f, -5740.58f, -290.91f, 2.023f }, 7000, 1, false,
        KlaxxiRole::Damage, SPELL_POWER_OF_SKEER   },
    { DATA_KAROZ,   NPC_KAROZ_THE_LOCUST,       { 1552.96f, -5640.81f, -291.07f, 5.289f }, 5000, 2, true,
        KlaxxiRole::Damage, SPELL_POWER_OF_KAROZ   },
    { DATA_KORVEN,  NPC_KORVEN_THE_PRIME,       { 1650.02f, -5732.45f, -291.00f, 2.540f }, 5000, 2, true,
        KlaxxiRole::Tank,   SPELL_POWER_OF_KORVEN  },
    { DATA_IYYOKUK, NPC_IYYOKUK_THE_LUCID,      { 1576.09f, -5698.48f, -279.78f, 3.552f }, 5000, 3, true,
        KlaxxiRole::Healer, SPELL_POWER_OF_IYYOKUK },
    { DATA_XARIL,   NPC_XARIL_THE_POISONED_MIND, { 1602.25f, -5765.94f, -290.97f, 1.815f }, 5000, 3, true,
        KlaxxiRole::Healer, SPELL_POWER_OF_XARIL   },
    { DATA_KAZTIK,  NPC_KAZTIK_THE_MANIPULATOR, { 1561.88f, -5608.13f, -291.02f, 4.970f }, 5000, 2, true,
        KlaxxiRole::Any,    SPELL_POWER_OF_KAZTIK  },
    { DATA_KILRUK,  NPC_KILRUK_THE_WIND_REAVER, { 1581.19f, -5660.76f, -286.94f, 3.193f }, 5000, 2, true,
        KlaxxiRole::Damage, SPELL_POWER_OF_KILRUK  }
};

struct KlaxxiIntroLine
{
    uint32 Data;
    uint32 Delay;               // after the line before, in ms
};

KlaxxiIntroLine const IntroLines[] =
{
    { DATA_KILRUK, 0 }, { DATA_RIKKAL, 4800 }, { DATA_IYYOKUK, 6900 }, { DATA_XARIL, 6000 }, { DATA_KAZTIK, 7400 },
    { DATA_KORVEN, 6000 }, { DATA_KAROZ, 10700 }, { DATA_SKEER, 7160 }, { DATA_HISEK, 6800 }
};

// What a Paragon leaves on players. It goes with the Paragon, or with the one whose blows it makes stronger.
struct KlaxxiMark
{
    uint32 Data;
    uint32 Spell;
};

KlaxxiMark const Marks[] =
{
    { DATA_KILRUK,  SPELL_GOUGE                 },
    { DATA_KILRUK,  SPELL_TENDERIZING_STRIKES   },
    { DATA_XARIL,   SPELL_EXPOSED_VEINS         },
    { DATA_XARIL,   SPELL_TOXIN_BLUE            },
    { DATA_XARIL,   SPELL_TOXIN_RED             },
    { DATA_XARIL,   SPELL_TOXIN_YELLOW          },
    { DATA_XARIL,   SPELL_CAUSTIC_BLOOD         },
    { DATA_XARIL,   SPELL_NOXIOUS_VAPORS        },
    { DATA_XARIL,   SPELL_EXPLOSIVE_RING        },
    { DATA_XARIL,   SPELL_CANNED_HEAT_START     },
    { DATA_XARIL,   SPELL_CANNED_HEAT           },
    { DATA_XARIL,   SPELL_CANNED_HEAT_DAMAGE    },
    { DATA_XARIL,   SPELL_EERIE_FOG             },
    { DATA_XARIL,   SPELL_CHILLED_TO_THE_BONE   },
    { DATA_KAZTIK,  SPELL_SONIC_PROJECTION_DAMAGE },
    { DATA_KAZTIK,  SPELL_MESMERIZE_AURA        },
    { DATA_KAZTIK,  SPELL_DEVOUR                },
    { DATA_KORVEN,  SPELL_SHIELD_BASH           },
    { DATA_KORVEN,  SPELL_VICIOUS_ASSAULT_BLEED },
    { DATA_IYYOKUK, SPELL_CALCULATED            },
    { DATA_IYYOKUK, SPELL_FIERY_EDGE_BEAM       },
    { DATA_IYYOKUK, SPELL_FIERY_EDGE_BURNS      },
    { DATA_KAROZ,   SPELL_WHIRLING              },
    { DATA_KAROZ,   SPELL_WHIRLING_DAMAGE       },
    { DATA_KAROZ,   SPELL_CAUSTIC_AMBER         },
    { DATA_SKEER,   SPELL_GENETIC_ALTERATION    },
    { DATA_RIKKAL,  SPELL_HEWN                  },
    { DATA_RIKKAL,  SPELL_INJECTION             },
    { DATA_RIKKAL,  SPELL_MUTATE                },
    { DATA_RIKKAL,  SPELL_FAULTY_MUTATION       },
    { DATA_RIKKAL,  SPELL_FEED                  },
    { DATA_HISEK,   SPELL_AIM                   },
    { DATA_HISEK,   SPELL_AIM_ROOT              }
};

// The bars that come with the powers.
uint32 const PowerBars[] = { 142269, 142513, 142546, 142616, 142701, 143216, 143318, 143372, 143963 };

// Ka'roz' platforms.
Position const AmberPlatforms[] =
{
    { 1520.51f, -5666.36f, -295.14f, 0.0f },
    { 1495.81f, -5694.37f, -299.28f, 0.0f },
    { 1541.58f, -5762.19f, -299.28f, 0.0f },
    { 1576.78f, -5749.70f, -295.14f, 0.0f },
    { 1645.19f, -5703.36f, -295.14f, 0.0f },
    { 1669.87f, -5675.59f, -299.27f, 0.0f },
    { 1624.29f, -5607.76f, -299.27f, 0.0f },
    { 1589.00f, -5619.98f, -295.15f, 0.0f }
};

// Where the Bloods of Skeer come from.
Position const BloodPlaces[] =
{
    { 1634.86f, -5697.51f, -313.70f, 0.0f },
    { 1575.19f, -5738.07f, -313.71f, 0.0f },
    { 1531.14f, -5672.60f, -313.70f, 0.0f },
    { 1603.76f, -5631.88f, -313.76f, 0.0f }
};

// The directions of Hisek's Sonic Pulses, in twelfths of a circle. Every wave is faster than the one before.
uint32 const PulseDirections[] = { 4, 0, 10, 16, 2, 22, 6, 12, 8, 14, 18, 20 };

KlaxxiInfo const* GetInfo(uint32 entry)
{
    for (KlaxxiInfo const& info : Klaxxi)
        if (info.Entry == entry)
            return &info;

    return nullptr;
}

KlaxxiState GetState(Creature const* klaxxi)
{
    return KlaxxiState(klaxxi->AI()->GetData(DATA_KLAXXI_STATE));
}

bool IsBeaten(InstanceScript const* instance, uint32 data)
{
    Creature* klaxxi = FindCreature(instance, data);
    return !klaxxi || !klaxxi->IsAlive() || (klaxxi->IsAIEnabled && GetState(klaxxi) == KlaxxiState::Beaten);
}

// The Paragons who fight, the one who has the smallest part of its health first.
std::vector<Creature*> GetFightingKlaxxi(InstanceScript const* instance)
{
    std::vector<Creature*> fighting;
    for (KlaxxiInfo const& info : Klaxxi)
        if (Creature* klaxxi = FindCreature(instance, info.Data))
            if (klaxxi->IsAlive() && klaxxi->IsAIEnabled && GetState(klaxxi) == KlaxxiState::Fighting)
                fighting.push_back(klaxxi);

    std::sort(fighting.begin(), fighting.end(), [](Creature* left, Creature* right)
    {
        return left->GetHealthPct() < right->GetHealthPct();
    });
    return fighting;
}

std::vector<Player*> GetChamberFighters(Unit* unit)
{
    return GetFighters(unit->GetMap(), KlaxxiCenter, ChamberRadius);
}

bool HasPower(Player const* player)
{
    for (KlaxxiInfo const& info : Klaxxi)
        if (player->HasAura(info.Power))
            return true;

    return false;
}

bool HasRole(Player* player, KlaxxiRole role)
{
    switch (role)
    {
        case KlaxxiRole::Tank:
            return IsTank(player);
        case KlaxxiRole::Healer:
            return IsHealer(player);
        case KlaxxiRole::Damage:
            return !IsTank(player) && !IsHealer(player);
        default:
            return true;
    }
}

void ClearMarks(Creature* creature, uint32 data = 0)
{
    for (KlaxxiMark const& mark : Marks)
        if (!data || mark.Data == data)
            RemoveAuraFromPlayers(creature, mark.Spell);

    if (!data || data == DATA_IYYOKUK)
        for (auto const& shape : Symbols)
            for (uint32 symbol : shape)
                RemoveAuraFromPlayers(creature, symbol);
}

// The place on the chamber's floor; one outside comes back to the edge.
Position GetFloorPlace(Unit const* unit, Position place)
{
    float const distance = KlaxxiCenter.GetExactDist2d(&place);
    if (distance > FloorRadius)
        place = PointFrom(KlaxxiCenter, FloorRadius, KlaxxiCenter.GetAbsoluteAngle(&place));

    // The floor is even; the search starts from its height and not from a platform's.
    place.m_positionZ = KlaxxiCenter.GetPositionZ();
    unit->UpdateGroundPositionZ(place.GetPositionX(), place.GetPositionY(), place.m_positionZ);
    return place;
}

Position GetRandomPlace(Unit const* unit, Position const& around, float minDistance, float maxDistance)
{
    return GetFloorPlace(unit, PointFrom(around, frand(minDistance, maxDistance), frand(0.0f, 2.0f * float(M_PI))));
}

// How far the place lies beside the line between two others; a huge number beyond its ends.
float DistanceToLine(Position const& from, Position const& to, Position const& place)
{
    if (from.GetExactDist2d(&place) > from.GetExactDist2d(&to))
        return 1000.0f;

    return DistanceToRay(from, from.GetAbsoluteAngle(&to), place);
}

// Something on the ground that hurts for as long as somebody stands in it.
class GroundSpots
{
public:
    void Add(Creature* owner, Position const& place, uint32 seconds, uint32 look, uint32 delay = 0)
    {
        _spots.push_back({ place, seconds + delay, seconds });
        if (look)
            PlaceMark(owner, place, Seconds(seconds + delay), look);
    }

    void Clear() { _spots.clear(); }

    std::size_t Count() const { return _spots.size(); }

    // Once a second.
    void Tick(Creature* owner, uint32 spellId, float radius, uint32 excludeAura = 0)
    {
        if (_spots.empty())
            return;

        for (Player* player : GetChamberFighters(owner))
        {
            if (excludeAura && HasAuraFor(player, excludeAura))
                continue;

            for (Spot const& spot : _spots)
                if (spot.Left <= spot.Active && player->IsWithinDist2d(&spot.Place, radius))
                {
                    HoldDamage(owner, player, spellId, 1500ms, 3);
                    break;
                }
        }

        for (Spot& spot : _spots)
            --spot.Left;
        std::erase_if(_spots, [](Spot const& spot) { return !spot.Left; });
    }

private:
    struct Spot
    {
        Position Place;
        uint32 Left;            // seconds
        uint32 Active;          // it hurts once no more than this is left
    };

    std::vector<Spot> _spots;
};

// Something that runs over the floor from its origin and hits everybody in its way once: a bolt of the given width, a
// part of a circle, or a whole ring.
struct SoundWave
{
    Position From;
    float Angle;
    float HalfWidth;            // yards beside its line, 0 = it has an arc
    float HalfArc;
    float Speed;                // yards per second
    float Reach;
    float Start;                // harmless up to here
    float Distance;
    GuidSet Hit;
};

class SoundWaves
{
public:
    // Marks that run along show the wave: one, or several over its arc.
    void Send(Creature* owner, SoundWave const& wave, uint32 marks, uint32 look)
    {
        _waves.push_back(wave);

        for (uint32 i = 0; i < marks; ++i)
        {
            float const part = marks > 1 ? (2.0f * float(i) + 1.0f) / float(marks) - 1.0f : 0.0f;
            float const angle = wave.Angle + wave.HalfArc * part;
            Creature* mark = PlaceMark(owner, wave.From, Milliseconds(uint32(wave.Reach / wave.Speed * 1000.0f)),
                look);
            if (!mark)
                continue;

            mark->GetMotionMaster()->MovePoint(0, PointFrom(wave.From, wave.Reach, angle), FORCED_MOVEMENT_NONE,
                wave.Speed, false);
        }
    }

    void Clear() { _waves.clear(); }

    // Every update.
    void Move(Creature* owner, uint32 diff, uint32 spellId, int32 botPct)
    {
        if (_waves.empty())
            return;

        std::vector<Player*> const players = GetChamberFighters(owner);
        for (SoundWave& wave : _waves)
        {
            float const before = wave.Distance;
            wave.Distance += wave.Speed * float(diff) / 1000.0f;
            if (wave.Distance < wave.Start)
                continue;

            for (Player* player : players)
            {
                if (!player->IsAlive() || wave.Hit.count(player->GetGUID()))
                    continue;

                float const distance = wave.From.GetExactDist2d(player);
                if (distance < std::max(before, wave.Start) - 1.0f || distance > wave.Distance + 1.0f
                    || !IsInWay(wave, player))
                    continue;

                wave.Hit.insert(player->GetGUID());
                StrikeSparing(owner, player, spellId, botPct);
            }
        }

        std::erase_if(_waves, [](SoundWave const& wave) { return wave.Distance >= wave.Reach; });
    }

private:
    static bool IsInWay(SoundWave const& wave, Player const* player)
    {
        if (wave.HalfWidth > 0.0f)
            return DistanceToRay(wave.From, wave.Angle, player->GetPosition()) <= wave.HalfWidth;

        float const angle = Position::NormalizeOrientation(wave.From.GetAbsoluteAngle(player) - wave.Angle);
        return std::min(angle, 2.0f * float(M_PI) - angle) <= wave.HalfArc;
    }

    std::vector<SoundWave> _waves;
};
}

// 71592 - Paragon of the Klaxxi: nobody sees it. It places the nine, calls them into the fight and ends it.
struct boss_soo_klaxxi_paragons : public SoOBossAI
{
    boss_soo_klaxxi_paragons(Creature* creature) :
        SoOBossAI(creature, DATA_PARAGONS_OF_THE_KLAXXI, KlaxxiCenter, ChamberRadius)
    {
        me->setActive(true);
        me->SetReactState(REACT_PASSIVE);
    }

    // It stands here after the victory as well: that must not be taken back.
    void Reset() override
    {
        if (_isRunning || instance->GetBossState(DATA_PARAGONS_OF_THE_KLAXXI) == DONE)
            return;

        BossAI::Reset();
        _joined = 0;
        _beaten = 0;
        _isBerserk = false;
        _isPlaced = false;
        _calmTime = 0;
        events.ScheduleEvent(EVENT_PLACE_KLAXXI, 2s);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }
    void AttackStart(Unit* /*who*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }

    uint32 GetData(uint32 type) const override
    {
        return type == DATA_KLAXXI_BERSERK && _isBerserk ? 1 : 0;
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_START_INTRO:
                if (!_isPlaced || instance->GetData(DATA_PARAGON_PRE_EVENT) == DONE)
                    break;
                instance->SetData(DATA_PARAGON_PRE_EVENT, DONE);
                _introLine = 0;
                events.ScheduleEvent(EVENT_INTRO, 1ms);
                break;
            case ACTION_KLAXXI_START:
                Start();
                break;
            case ACTION_KLAXXI_BEATEN:
                HandleBeaten();
                break;
            default:
                break;
        }
    }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);
        while (uint32 const eventId = events.ExecuteEvent())
            HandleEvent(eventId);

        if (_isRunning)
        {
            if (IsAbandoned(diff))
                Fail();
            return;
        }

        if (_isPlaced)
            StartForBots(diff);
    }

private:
    void HandleEvent(uint32 eventId)
    {
        switch (eventId)
        {
            case EVENT_PLACE_KLAXXI:
                PlaceKlaxxi();
                break;
            case EVENT_INTRO:
                if (Creature* klaxxi = FindCreature(instance, IntroLines[_introLine].Data))
                    DCPandaria::SayIfText(klaxxi, KLAXXI_INTRO);
                if (++_introLine < std::size(IntroLines))
                    events.ScheduleEvent(EVENT_INTRO, Milliseconds(IntroLines[_introLine].Delay));
                break;
            case EVENT_HEROIC_PURPOSE:
                SendToAll(ACTION_KLAXXI_STRONGER);
                events.ScheduleEvent(EVENT_HEROIC_PURPOSE, 30s);
                break;
            case EVENT_BERSERK:
                _isBerserk = true;
                SendToAll(ACTION_KLAXXI_BERSERK);
                break;
            default:
                break;
        }
    }

    void SendToAll(int32 action)
    {
        for (KlaxxiInfo const& info : Klaxxi)
            SendAction(FindCreature(instance, info.Data), action);
    }

    void PlaceKlaxxi()
    {
        for (KlaxxiInfo const& info : Klaxxi)
            me->SummonCreature(info.Entry, info.Perch, TEMPSUMMON_MANUAL_DESPAWN);

        // The first three stand ready.
        for (uint32 i = 0; i < 3; ++i)
            SendAction(FindCreature(instance, Klaxxi[i].Data), ACTION_KLAXXI_READY);

        if (Creature* amber = FindCreature(instance, DATA_MANTID_AMBER))
            SetShown(amber, true);
        _isPlaced = true;
    }

    void Start()
    {
        if (_isRunning || !_isPlaced || instance->GetBossState(DATA_PARAGONS_OF_THE_KLAXXI) == DONE
            || GetChamberFighters(me).empty())
            return;

        _isRunning = true;
        events.CancelEvent(EVENT_INTRO);
        instance->SetBossState(DATA_PARAGONS_OF_THE_KLAXXI, IN_PROGRESS);
        if (Creature* amber = FindCreature(instance, DATA_MANTID_AMBER))
            SetShown(amber, false);

        for (uint32 i = 0; i < 3; ++i)
            CallNext();

        events.ScheduleEvent(EVENT_BERSERK, Milliseconds(GetTimeLimit(me->GetMap(), 12 * MINUTE * IN_MILLISECONDS)));
        if (IsHeroic())
            events.ScheduleEvent(EVENT_HEROIC_PURPOSE, 35s);
    }

    void CallNext()
    {
        if (_joined >= std::size(Klaxxi))
            return;

        SendAction(FindCreature(instance, Klaxxi[_joined].Data), ACTION_KLAXXI_JOIN);
        if (++_joined < std::size(Klaxxi))
            SendAction(FindCreature(instance, Klaxxi[_joined].Data), ACTION_KLAXXI_READY);
    }

    void HandleBeaten()
    {
        if (!_isRunning)
            return;

        if (++_beaten >= std::size(Klaxxi))
        {
            Finish();
            return;
        }

        SendToAll(ACTION_KLAXXI_PURPOSE);
        CallNext();
    }

    // Nobody clicks for a raid of bots. It starts once the chamber is cleared and the raid has had time to rest.
    void StartForBots(uint32 diff)
    {
        _checkTime += diff;
        if (_checkTime < 2000)
            return;

        _checkTime = 0;
        if (instance->GetBossState(DATA_PARAGONS_OF_THE_KLAXXI) == DONE || !IsReadyForBots())
        {
            _calmTime = 0;
            return;
        }

        _calmTime += 2000;
        if (_calmTime >= 40000)
        {
            _calmTime = 0;
            Start();
        }
    }

    bool IsReadyForBots() const
    {
        std::vector<Player*> const players = GetFighters(me->GetMap(), KlaxxiCenter, 60.0f);
        if (players.empty() || !IsRaidOfBots(me->GetMap())
            || players.size() < GetFighters(me->GetMap(), KlaxxiCenter).size())
            return false;

        for (Player* player : players)
            if (player->IsInCombat())
                return false;

        for (uint32 entry : { NPC_KLAXXI_SKIRMISHER, NPC_KORTHIK_HONOR_GUARD, NPC_SRATHIK_AMBER_MASTER, NPC_KOVOK })
        {
            std::list<Creature*> guards;
            me->GetCreatureListWithEntryInGrid(guards, entry, ChamberRadius);
            for (Creature* guard : guards)
                if (guard->IsAlive())
                    return false;
        }

        return true;
    }

    void ClearPlayers()
    {
        ClearMarks(me);
        for (KlaxxiInfo const& info : Klaxxi)
            RemoveAuraFromPlayers(me, info.Power);
        for (uint32 bar : PowerBars)
            RemoveAuraFromPlayers(me, bar);
    }

    void Fail()
    {
        SendToAll(ACTION_KLAXXI_LEAVE);
        _isRunning = false;
        ClearPlayers();
        // Sends the nine away and opens the door.
        Reset();
        events.RescheduleEvent(EVENT_PLACE_KLAXXI, 10s);
    }

    // Kil'ruk has the loot and the credit, whoever has been the last to fall.
    void Finish()
    {
        _isRunning = false;
        events.Reset();
        ClearPlayers();

        std::vector<ObjectGuid> fallen;
        for (KlaxxiInfo const& info : Klaxxi)
            if (Creature* klaxxi = FindCreature(instance, info.Data))
            {
                SendAction(klaxxi, ACTION_KLAXXI_OVER);
                fallen.push_back(klaxxi->GetGUID());
            }

        instance->SetBossState(DATA_PARAGONS_OF_THE_KLAXXI, DONE);

        Map* map = me->GetMap();
        for (ObjectGuid const& guid : fallen)
        {
            Creature* klaxxi = map->GetCreature(guid);
            if (!klaxxi || !klaxxi->IsAlive())
                continue;

            if (klaxxi->GetEntry() == NPC_KILRUK_THE_WIND_REAVER)
            {
                KillForPlayers(klaxxi, &KlaxxiCenter, ChamberRadius);
                continue;
            }

            klaxxi->SetLootRecipient(nullptr);
            Unit::Kill(klaxxi, klaxxi);
        }
    }

    std::size_t _joined = 0;
    std::size_t _beaten = 0;
    std::size_t _introLine = 0;
    uint32 _checkTime = 0;
    uint32 _calmTime = 0;
    bool _isRunning = false;
    bool _isPlaced = false;
    bool _isBerserk = false;
};

// 71628 - Mantid Amber: a click on it starts the fight
struct npc_soo_mantid_amber : public ScriptedAI
{
    npc_soo_mantid_amber(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        InstanceScript* instance = me->GetInstanceScript();
        SetShown(me, instance && instance->GetBossState(DATA_PARAGONS_OF_THE_KLAXXI) != DONE);
        me->SetReactState(REACT_PASSIVE);
        me->SetNpcFlag(UNIT_NPC_FLAG_GOSSIP);
        DoCastSelf(SPELL_FIGHT_STARTER, true);
    }

    void sGossipHello(Player* player) override
    {
        CloseGossipMenuFor(player);
        if (InstanceScript* instance = me->GetInstanceScript())
            SendAction(FindCreature(instance, DATA_PARAGONS_OF_THE_KLAXXI), ACTION_KLAXXI_START);
    }

    void UpdateAI(uint32 /*diff*/) override { }
};

// What the nine share: the wait on their perches, the jump into the fight, the fall and the power they leave.
struct boss_soo_klaxxi_base : public ScriptedAI
{
    boss_soo_klaxxi_base(Creature* creature) : ScriptedAI(creature), instance(creature->GetInstanceScript()),
        summons(creature), _info(GetInfo(creature->GetEntry())) { }

    void Reset() override
    {
        if (_state != KlaxxiState::Waiting)
            return;

        events.Reset();
        summons.DespawnAll();
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        me->SetReactState(REACT_PASSIVE);
    }

    // The one who runs the fight decides when it is lost. A Paragon without an enemy looks for the next one.
    void EnterEvadeMode(EvadeReason /*why*/) override
    {
        if (_state == KlaxxiState::Fighting && !IsWipe(me->GetMap(), KlaxxiCenter, ChamberRadius))
            DoZoneInCombat();
    }

    uint32 GetData(uint32 type) const override
    {
        switch (type)
        {
            case DATA_KLAXXI_STATE:
                return uint32(_state);
            case DATA_KLAXXI_BUSY:
                return _isBusy || _isEncased || _isAtZero ? 1 : 0;
            default:
                return 0;
        }
    }

    void JustSummoned(Creature* summon) override
    {
        // A missile that lands after the Paragon's fall.
        if (_state != KlaxxiState::Fighting)
        {
            summon->DespawnOrUnsummon();
            return;
        }

        summons.Summon(summon);
        OnSummon(summon);
    }

    void SummonedCreatureDespawn(Creature* summon) override
    {
        summons.Despawn(summon);
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        if (_isEncased && summon->GetEntry() == NPC_AMBER)
            BreakAmber(false);
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_KLAXXI_READY:
                if (_state == KlaxxiState::Waiting)
                    DoCastSelf(SPELL_READY_TO_FIGHT, true);
                break;
            case ACTION_KLAXXI_JOIN:
                Join();
                break;
            case ACTION_KLAXXI_PURPOSE:
                if (_state != KlaxxiState::Fighting || _isAtZero)
                    break;
                DoCastSelf(SPELL_PARAGONS_PURPOSE_HEAL, true);
                DoCastSelf(SPELL_PARAGONS_PURPOSE, true);
                break;
            case ACTION_KLAXXI_STRONGER:
                if (_state == KlaxxiState::Fighting)
                    DoCastSelf(SPELL_PARAGONS_PURPOSE, true);
                break;
            case ACTION_KLAXXI_BERSERK:
                if (_state == KlaxxiState::Fighting)
                    me->AddAura(SPELL_BERSERK, me);
                break;
            case ACTION_KLAXXI_ENCASE:
                Encase();
                break;
            case ACTION_KLAXXI_LEAVE:
                if (_state == KlaxxiState::Fighting)
                    instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
                _state = KlaxxiState::Over;
                events.Reset();
                summons.DespawnAll();
                break;
            case ACTION_KLAXXI_OVER:
                PrepareForDeath();
                break;
            default:
                break;
        }
    }

    void DamageDealt(Unit* victim, uint32& damage, DamageEffectType type, SpellSchoolMask /*mask*/) override
    {
        if (type != DIRECT_DAMAGE || !damage || _state != KlaxxiState::Fighting || !victim->IsPlayer())
            return;

        // MoP: a blow of its own instead of the normal swing. It makes the blows of another Paragon stronger.
        if (uint32 const debuff = GetMeleeDebuff())
            me->AddAura(debuff, victim);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*mask*/) override
    {
        if (_state != KlaxxiState::Fighting)
        {
            if (_state != KlaxxiState::Over)
                damage = 0;
            return;
        }

        if (_isEncased)
        {
            WearDownAmber(attacker, damage);
            damage = 0;
            return;
        }

        if (_isAtZero)
        {
            damage = 0;
            return;
        }

        if (me->GetHealth() > damage)
            return;

        // The rest happens in the next update, out of the reach of the spell.
        damage = me->GetHealth() - 1;
        _isAtZero = true;
    }

    void JustDied(Unit* /*killer*/) override
    {
        if (_state == KlaxxiState::Over || _state == KlaxxiState::Beaten)
            return;

        // By a game master's hand: it counts as beaten.
        EndFight();
        SendAction(FindCreature(instance, DATA_PARAGONS_OF_THE_KLAXXI), ACTION_KLAXXI_BEATEN);
    }

    void MovementInform(uint32 /*type*/, uint32 id) override
    {
        if (id == POINT_KLAXXI_LANDED && _state == KlaxxiState::Joining)
            _hasLanded = true;
    }

    void sGossipHello(Player* player) override
    {
        CloseGossipMenuFor(player);
        if (_state != KlaxxiState::Beaten || _isTaken || !_info || HasPower(player) || !HasRole(player, _info->Role))
            return;

        _isTaken = true;
        me->RemoveNpcFlag(UNIT_NPC_FLAG_GOSSIP);
        me->RemoveAurasDueToSpell(SPELL_CLICK_ME);
        player->CastSpell(player, _info->Power, true);
    }

    void UpdateAI(uint32 diff) override
    {
        switch (_state)
        {
            case KlaxxiState::Waiting:
                if (me->CanFly() || me->IsLevitating())
                    Hover(diff);
                return;
            case KlaxxiState::Joining:
                UpdateJoining(diff);
                return;
            case KlaxxiState::Fighting:
                break;
            default:
                return;
        }

        if (_isAtZero)
        {
            Fall();
            return;
        }

        // What is on its way or on the ground goes on, whatever the Paragon does.
        MoveWaves(diff);
        _secondTime += diff;
        if (_secondTime >= IN_MILLISECONDS)
        {
            _secondTime -= IN_MILLISECONDS;
            OnSecond();
        }

        if (_isEncased)
        {
            if (_encasedTime <= diff)
                BreakAmber(true);
            else
                _encasedTime -= diff;
            return;
        }

        events.Update(diff);
        if (_aim.IsRunning(me))
            return;

        if (!_isBusy && !UpdateVictim())
            return;

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 const eventId = events.ExecuteEvent())
        {
            // Something has begun that must come to its end first.
            if (_isBusy && eventId < EVENT_FOLLOW_UPS)
            {
                events.ScheduleEvent(eventId, 1s);
                continue;
            }

            ExecuteEvent(eventId);
            // Its victim may have died of that.
            if (me->HasUnitState(UNIT_STATE_CASTING) || _state != KlaxxiState::Fighting
                || (!_isBusy && !me->GetVictim()))
                return;
        }

        if (!_isBusy && HasMelee())
            DoMeleeAttackIfReady();
    }

protected:
    virtual void ScheduleAbilities() = 0;
    virtual void ExecuteEvent(uint32 eventId) = 0;
    virtual void OnSecond() { }
    virtual void MoveWaves(uint32 /*diff*/) { }
    virtual void OnSummon(Creature* /*summon*/) { }
    virtual void OnFightEnd() { }
    virtual uint32 GetMeleeDebuff() const { return 0; }
    virtual bool HasMelee() const { return true; }

    // Busy: it neither follows nor hits anybody and begins nothing else.
    void SetBusy(bool busy)
    {
        _isBusy = busy;
        if (busy)
        {
            me->SetTarget();
            me->GetMotionMaster()->Clear();
            me->StopMoving();
            return;
        }

        Unit* victim = me->GetVictim();
        if (!victim)
            return;

        me->SetTarget(victim->GetGUID());
        if (HasMelee())
            me->GetMotionMaster()->MoveChase(victim);
    }

    bool IsEncased() const { return _isEncased; }
    bool IsBusy() const { return _isBusy; }

    // The living summons of one kind.
    uint32 CountSummons(uint32 entry) const
    {
        uint32 count = 0;
        for (ObjectGuid const& guid : summons)
            if (guid.GetEntry() == entry)
                if (Creature* summon = me->GetMap()->GetCreature(guid))
                    if (summon->IsAlive())
                        ++count;

        return count;
    }

    InstanceScript* instance;
    EventMap events;
    SummonList summons;
    AimedCast _aim;

private:
    // Kil'ruk and Iyyokuk fly around over their places.
    void Hover(uint32 diff)
    {
        if (_hoverTime > diff)
        {
            _hoverTime -= diff;
            return;
        }

        _hoverTime = urand(6000, 9000);
        if (_info)
            me->GetMotionMaster()->MovePoint(0, PointFrom(_info->Perch, frand(3.0f, 18.0f),
                frand(0.0f, 2.0f * float(M_PI))), FORCED_MOVEMENT_WALK, 0.0f, false);
    }

    void Join()
    {
        if (_state != KlaxxiState::Waiting || !_info)
            return;

        _state = KlaxxiState::Joining;
        _stateTime = 0;
        _hasJumped = false;
        _hasLanded = false;
        me->GetMotionMaster()->Clear();
        me->StopMoving();
        me->RemoveAurasDueToSpell(SPELL_READY_TO_FIGHT);
        if (_info->HasJoinText)
            DCPandaria::SayIfText(me, KLAXXI_JOIN);
    }

    void UpdateJoining(uint32 diff)
    {
        _stateTime += diff;
        if (!_hasJumped)
        {
            if (_stateTime < _info->JumpDelay)
                return;

            _hasJumped = true;
            // Hisek shoots from the middle, the others come down around it.
            _landing = _info->Data == DATA_HISEK ? GetFloorPlace(me, KlaxxiCenter)
                : GetRandomPlace(me, KlaxxiCenter, 4.0f, 15.0f);
            me->GetMotionMaster()->MoveJump(_landing, 30.0f, 20.0f, POINT_KLAXXI_LANDED);
            return;
        }

        if (!_hasLanded && _stateTime < _info->JumpDelay + 6 * IN_MILLISECONDS)
            return;

        // The jump got lost: it stands there all the same.
        if (!_hasLanded)
            me->NearTeleportTo(_landing.GetPositionX(), _landing.GetPositionY(), _landing.GetPositionZ(),
                me->GetOrientation());
        StartFight();
    }

    void StartFight()
    {
        _state = KlaxxiState::Fighting;
        _secondTime = 0;
        me->SetHomePosition(me->GetPosition());
        me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_PACIFIED | UNIT_FLAG_NOT_SELECTABLE);
        if (!HasMelee())
            me->SetCombatMovement(false);
        me->SetReactState(REACT_AGGRESSIVE);
        DoZoneInCombat();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);

        // Only two have one: with the others this number is the text of their death.
        if (_info->DeathText > KLAXXI_LANDED)
            DCPandaria::SayIfText(me, KLAXXI_LANDED);

        ScheduleAbilities();

        Creature* paragons = FindCreature(instance, DATA_PARAGONS_OF_THE_KLAXXI);
        if (paragons && paragons->AI()->GetData(DATA_KLAXXI_BERSERK))
            me->AddAura(SPELL_BERSERK, me);
    }

    void EndFight()
    {
        _state = KlaxxiState::Beaten;
        _isAtZero = false;
        _isBusy = false;
        _isEncased = false;
        events.Reset();
        OnFightEnd();
        summons.DespawnAll();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        if (_info)
            ClearMarks(me, _info->Data);
    }

    void Fall()
    {
        EndFight();
        me->SetControlled(false, UNIT_STATE_ROOT);
        YieldFight(me);
        me->SetRegeneratingHealth(false);
        me->SetHealth(1);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);

        // Not on a platform or in the air: somebody wants to reach it.
        if (me->GetPositionZ() > KlaxxiCenter.GetPositionZ() + 3.0f
            || KlaxxiCenter.GetExactDist2d(me) > FloorRadius + 5.0f)
        {
            Position const place = GetFloorPlace(me, me->GetPosition());
            me->NearTeleportTo(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(),
                me->GetOrientation());
        }

        me->SetStandState(UNIT_STAND_STATE_DEAD);
        me->SetNpcFlag(UNIT_NPC_FLAG_GOSSIP);
        DoCastSelf(SPELL_CLICK_ME, true);
        if (_info)
            DCPandaria::SayIfText(me, _info->DeathText);

        // The last one ends the fight in there.
        SendAction(FindCreature(instance, DATA_PARAGONS_OF_THE_KLAXXI), ACTION_KLAXXI_BEATEN);
    }

    void PrepareForDeath()
    {
        _state = KlaxxiState::Over;
        events.Reset();
        summons.DespawnAll();
        me->RemoveNpcFlag(UNIT_NPC_FLAG_GOSSIP);
        me->RemoveAurasDueToSpell(SPELL_CLICK_ME);
        me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
        me->SetStandState(UNIT_STAND_STATE_STAND);
        me->RestoreFaction();
    }

    // Korven's amber around this Paragon: nothing hurts it, and after ten seconds it is as good as new.
    void Encase()
    {
        if (_state != KlaxxiState::Fighting || _isAtZero || _isEncased)
            return;

        Position const place = me->GetPosition();
        Creature* amber = me->SummonCreature(NPC_AMBER, place, TEMPSUMMON_TIMED_DESPAWN, 11000);
        if (!amber)
            return;

        _isEncased = true;
        _encasedTime = 10 * IN_MILLISECONDS;
        _amber = amber->GetGUID();
        me->InterruptNonMeleeSpells(false);
        me->StopMoving();
        me->SetControlled(true, UNIT_STATE_ROOT);
    }

    void BreakAmber(bool isHealed)
    {
        _isEncased = false;
        me->RemoveAurasDueToSpell(SPELL_ENCASE_IN_AMBER);
        me->SetControlled(false, UNIT_STATE_ROOT);
        if (isHealed)
            DoCastSelf(SPELL_AMBER_REGENERATION, true);

        summons.DespawnEntry(NPC_AMBER);
        if (GameObject* object = FindObject(instance, DATA_AMBER_PARAGONS))
            object->DespawnOrUnsummon();
    }

    // A bot goes on hitting the Paragon. Its blows count for the amber around it.
    void WearDownAmber(Unit* attacker, uint32 damage)
    {
        Player* player = attacker ? attacker->GetCharmerOrOwnerPlayerOrPlayerItself() : nullptr;
        // Heroic: nothing breaks it, but a raid of bots alone would not get past Korven that way.
        if (!damage || !player || !IsBot(player) || (IsHeroic() && !IsRaidOfBots(me->GetMap())))
            return;

        Creature* amber = me->GetMap()->GetCreature(_amber);
        if (amber && amber->IsAlive())
            Unit::DealDamage(attacker, amber, damage);
    }

    KlaxxiInfo const* const _info;
    KlaxxiState _state = KlaxxiState::Waiting;
    Position _landing;
    ObjectGuid _amber;
    uint32 _stateTime = 0;
    uint32 _secondTime = 0;
    uint32 _hoverTime = 1000;
    uint32 _encasedTime = 0;
    bool _hasJumped = false;
    bool _hasLanded = false;
    bool _isAtZero = false;
    bool _isBusy = false;
    bool _isEncased = false;
    bool _isTaken = false;
};

// 71161 - Kil'ruk the Wind-Reaver
struct boss_soo_kilruk : public boss_soo_klaxxi_base
{
    boss_soo_kilruk(Creature* creature) : boss_soo_klaxxi_base(creature) { }

protected:
    void ScheduleAbilities() override
    {
        events.ScheduleEvent(EVENT_GOUGE, 17s);
        events.ScheduleEvent(EVENT_DEATH_FROM_ABOVE, 26s);
        if (IsHeroic())
            events.ScheduleEvent(EVENT_REAVE, 40s);
    }

    uint32 GetMeleeDebuff() const override
    {
        return IsBeaten(instance, DATA_XARIL) ? 0 : SPELL_EXPOSED_VEINS;
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_GOUGE:
                _target = me->GetVictim()->GetGUID();
                DoCastVictim(SPELL_GOUGE);
                events.ScheduleEvent(EVENT_MUTILATE, 1200ms);
                events.ScheduleEvent(EVENT_GOUGE, 25s);
                break;
            case EVENT_MUTILATE:
                if (Unit* target = ObjectAccessor::GetUnit(*me, _target))
                    if (target->IsAlive() && HasAuraFor(target, SPELL_GOUGE))
                        DoCast(target, SPELL_MUTILATE);
                break;
            case EVENT_DEATH_FROM_ABOVE:
                RiseAbove();
                events.ScheduleEvent(EVENT_DEATH_FROM_ABOVE, 40s);
                break;
            case EVENT_ABOVE_JUMP:
                me->GetMotionMaster()->MoveJump(_place, 40.0f, 8.0f);
                events.ScheduleEvent(EVENT_ABOVE_STRIKE, FlightTime(40.0f));
                break;
            case EVENT_ABOVE_STRIKE:
                DoCastSelf(SPELL_DEATH_FROM_ABOVE, true);
                SetBusy(false);
                break;
            case EVENT_REAVE:
                StartReave();
                events.ScheduleEvent(EVENT_REAVE, 30s);
                break;
            case EVENT_REAVE_CHANNEL:
                DoCastSelf(SPELL_REAVE);
                events.ScheduleEvent(EVENT_REAVE_END, 3500ms);
                break;
            case EVENT_REAVE_END:
                SetBusy(false);
                break;
            default:
                break;
        }
    }

private:
    Milliseconds FlightTime(float speed) const
    {
        return Milliseconds(uint32(me->GetExactDist2d(&_place) / speed * 1000.0f) + 400);
    }

    // The place is marked, he rises and comes down on it.
    void RiseAbove()
    {
        Player* target = PickFarFighter(me, KlaxxiCenter, ChamberRadius);
        if (!target)
            return;

        SetBusy(true);
        _place = GetFloorPlace(me, target->GetPosition());
        MarkTarget(me, _place, 3500ms, SPELL_DEATH_FROM_ABOVE_MARK);
        Position above = me->GetPosition();
        above.m_positionZ = KlaxxiCenter.GetPositionZ() + 18.0f;
        me->GetMotionMaster()->MoveTakeoff(0, above, 14.0f);
        events.ScheduleEvent(EVENT_ABOVE_JUMP, 2500ms);
    }

    // Heroic: he leaps to somebody far away and whirls there. It hurts less with every yard.
    void StartReave()
    {
        Player* target = PickFarFighter(me, KlaxxiCenter, ChamberRadius);
        if (!target)
            return;

        SetBusy(true);
        _place = GetFloorPlace(me, target->GetPosition());
        me->GetMotionMaster()->MoveJump(_place, 35.0f, 12.0f);
        events.ScheduleEvent(EVENT_REAVE_CHANNEL, FlightTime(35.0f));
    }

    ObjectGuid _target;
    Position _place;
};

// 71157 - Xaril the Poisoned Mind
struct boss_soo_xaril : public boss_soo_klaxxi_base
{
    boss_soo_xaril(Creature* creature) : boss_soo_klaxxi_base(creature) { }

    void SpellHitTarget(Unit* target, SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id != SpellFor(me, SPELL_CAUSTIC_BLOOD))
            return;

        Aura const* aura = GetAuraFor(target, SPELL_CAUSTIC_BLOOD);
        if (!aura || aura->GetStackAmount() < 10)
            return;

        // Ten of them blow up, and that hits everybody.
        RemoveAuraFor(target, SPELL_CAUSTIC_BLOOD);
        for (Player* player : GetChamberFighters(me))
            StrikeSparing(me, player, SPELL_BLOODY_EXPLOSION, 30);
    }

protected:
    void ScheduleAbilities() override
    {
        for (Player* player : GetChamberFighters(me))
            me->AddAura(Acore::Containers::SelectRandomContainerElement(_toxins), player);

        events.ScheduleEvent(EVENT_CATALYST, 17s);
        events.ScheduleEvent(EVENT_CAUSTIC_BLOOD, 9s, 10500ms);
    }

    uint32 GetMeleeDebuff() const override
    {
        return IsBeaten(instance, DATA_KILRUK) ? 0 : SPELL_TENDERIZING_STRIKES;
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_CATALYST:
                Mix();
                events.ScheduleEvent(EVENT_REACTION, 3200ms);
                events.ScheduleEvent(EVENT_CATALYST, 33s);
                break;
            case EVENT_REACTION:
                React();
                break;
            case EVENT_CAUSTIC_BLOOD:
                // Too many of them on a bot: another tank takes him.
                RelieveTank(me, SPELL_CAUSTIC_BLOOD, 2, ChamberRadius);
                DoCastVictim(SPELL_CAUSTIC_BLOOD);
                events.ScheduleEvent(EVENT_CAUSTIC_BLOOD, 9s, 10500ms);
                break;
            default:
                break;
        }
    }

    void OnSecond() override
    {
        _vapors.Tick(me, SPELL_NOXIOUS_VAPORS, 5.0f);
        _fires.Tick(me, SPELL_CANNED_HEAT_DAMAGE, 3.0f, SPELL_CANNED_HEAT);
        SpreadFires();
    }

    void MoveWaves(uint32 diff) override
    {
        _rings.Move(me, diff, SPELL_EXPLOSIVE_RING, 10);
    }

    void OnFightEnd() override
    {
        _vapors.Clear();
        _fires.Clear();
        _rings.Clear();
        _running.clear();
    }

private:
    // Never the same catalyst twice in a row.
    void Mix()
    {
        std::vector<uint32> catalysts;
        if (IsHeroic())
            catalysts = { SPELL_CATALYST_PURPLE, SPELL_CATALYST_GREEN, SPELL_CATALYST_ORANGE };
        else
            catalysts = { SPELL_CATALYST_BLUE, SPELL_CATALYST_RED, SPELL_CATALYST_YELLOW };

        std::erase(catalysts, _catalyst);
        _catalyst = Acore::Containers::SelectRandomContainerElement(catalysts);
        DoCastSelf(_catalyst);
    }

    std::vector<Player*> GetPoisoned(uint32 first, uint32 second = 0) const
    {
        std::vector<Player*> players = GetChamberFighters(me);
        std::erase_if(players, [first, second](Player* player)
        {
            return !player->HasAura(first) && !(second && player->HasAura(second));
        });
        return players;
    }

    void React()
    {
        switch (_catalyst)
        {
            case SPELL_CATALYST_BLUE:
                for (Player* player : GetPoisoned(SPELL_TOXIN_BLUE))
                    DoCast(player, SPELL_REACTION_BLUE, true);
                break;
            case SPELL_CATALYST_RED:
                for (Player* player : GetPoisoned(SPELL_TOXIN_RED))
                    DoCast(player, SPELL_REACTION_RED, true);
                break;
            case SPELL_CATALYST_YELLOW:
                for (Player* player : GetPoisoned(SPELL_TOXIN_YELLOW))
                    _vapors.Add(me, GetFloorPlace(me, player->GetPosition()), 28, VISUAL_POISON_CLOUD, 2);
                break;
            case SPELL_CATALYST_PURPLE:
                for (Player* player : GetPoisoned(SPELL_TOXIN_RED, SPELL_TOXIN_BLUE))
                    HeatUp(player);
                break;
            case SPELL_CATALYST_GREEN:
                for (Player* player : GetPoisoned(SPELL_TOXIN_BLUE, SPELL_TOXIN_YELLOW))
                    me->SummonCreature(EerieFogEntry, GetFloorPlace(me, player->GetPosition()),
                        TEMPSUMMON_TIMED_DESPAWN, 50 * IN_MILLISECONDS);
                break;
            case SPELL_CATALYST_ORANGE:
                for (Player* player : GetPoisoned(SPELL_TOXIN_RED, SPELL_TOXIN_YELLOW))
                    SendRing(player);
                break;
            default:
                break;
        }
    }

    // The player runs ahead for ten seconds and leaves a trail of fire. A bot stands still and leaves one fire.
    void HeatUp(Player* player)
    {
        if (IsBot(player))
        {
            _fires.Add(me, GetFloorPlace(me, player->GetPosition()), 10, SPELL_CANNED_HEAT_FIRE, 3);
            return;
        }

        DoCast(player, SPELL_CANNED_HEAT_START, true);
        _running[player->GetGUID()] = player->GetPosition();
    }

    void SpreadFires()
    {
        for (auto& [guid, last] : _running)
        {
            Player* player = ObjectAccessor::GetPlayer(*me, guid);
            if (!player || !player->IsAlive() || !player->HasAura(SPELL_CANNED_HEAT)
                || player->GetExactDist2d(&last) < 3.0f || _fires.Count() >= 80)
                continue;

            last = player->GetPosition();
            _fires.Add(me, last, 40, SPELL_CANNED_HEAT_FIRE);
        }
    }

    // A ring runs outwards from the player and hits the others.
    void SendRing(Player* player)
    {
        struct Ring
        {
            float Reach;
            float Time;
            uint32 Ball;            // flies as fast as the ring grows
        };
        Ring const rings[] =
        {
            { 25.0f, 5.0f, SPELL_EXPLOSIVE_RING_FAST }, { 20.0f, 6.0f, SPELL_EXPLOSIVE_RING_MEDIUM },
            { 15.0f, 7.0f, SPELL_EXPLOSIVE_RING_SLOW }
        };
        Ring const& ring = rings[urand(0, 2)];

        SoundWave wave = { player->GetPosition(), 0.0f, 0.0f, float(M_PI), ring.Reach / ring.Time, ring.Reach, 1.0f,
            0.0f, { player->GetGUID() } };
        _rings.Send(me, wave, 0, 0);

        Creature* middle = PlaceMark(me, wave.From, Milliseconds(uint32(ring.Time * 1000.0f) + 500), 0);
        if (!middle)
            return;

        uint8 const balls = 12;
        for (uint8 i = 0; i < balls; ++i)
        {
            Position const goal = PointFrom(wave.From, ring.Reach, 2.0f * float(M_PI) / float(balls) * float(i));
            middle->CastSpell(goal.GetPositionX(), goal.GetPositionY(), goal.GetPositionZ(), ring.Ball, true);
        }
    }

    static uint32 const EerieFogEntry = 71453;

    std::vector<uint32> const _toxins = { SPELL_TOXIN_BLUE, SPELL_TOXIN_RED, SPELL_TOXIN_YELLOW };
    GroundSpots _vapors;
    GroundSpots _fires;
    SoundWaves _rings;
    std::map<ObjectGuid, Position> _running;
    uint32 _catalyst = 0;
};

// 71156 - Kaz'tik the Manipulator: he stands where he has landed and does not hit
struct boss_soo_kaztik : public boss_soo_klaxxi_base
{
    boss_soo_kaztik(Creature* creature) : boss_soo_klaxxi_base(creature) { }

protected:
    void ScheduleAbilities() override
    {
        for (uint32 i = 0; i < (Is25ManRaid() ? 4u : 2u); ++i)
            SummonKunchong();

        events.ScheduleEvent(EVENT_SONIC_PROJECTION, 3s, 4s);
        events.ScheduleEvent(EVENT_KUNCHONG, 25s);
        events.ScheduleEvent(EVENT_MESMERIZE, 26s);
    }

    bool HasMelee() const override { return false; }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_SONIC_PROJECTION:
                events.ScheduleEvent(EVENT_SONIC_PROJECTION, 4s);
                if (Player* target = PickFighter(me->GetMap(), KlaxxiCenter, ChamberRadius))
                    if (_aim.Start(me, target, SPELL_SONIC_PROJECTION))
                    {
                        _angle = me->GetAngle(target);
                        events.ScheduleEvent(EVENT_SONIC_WAVE, 3100ms);
                    }
                break;
            case EVENT_SONIC_WAVE:
                // A bolt that crawls ahead for ten seconds.
                _waves.Send(me, { me->GetPosition(), _angle, 2.0f, 0.0f, 4.0f, 40.0f, 3.0f, 0.0f, { } }, 1,
                    SPELL_SONIC_PROJECTION);
                break;
            case EVENT_KUNCHONG:
                SummonKunchong();
                events.ScheduleEvent(EVENT_KUNCHONG, 25s);
                break;
            case EVENT_MESMERIZE:
                DoCastSelf(SPELL_MESMERIZE);
                events.ScheduleEvent(EVENT_MESMERIZE_TARGET, 1100ms);
                events.ScheduleEvent(EVENT_MESMERIZE, 35s);
                break;
            case EVENT_MESMERIZE_TARGET:
                Mesmerize();
                break;
            default:
                break;
        }
    }

    void MoveWaves(uint32 diff) override
    {
        _waves.Move(me, diff, SPELL_SONIC_PROJECTION_DAMAGE, 10);
    }

    void OnFightEnd() override
    {
        _waves.Clear();
    }

private:
    void SummonKunchong()
    {
        if (CountSummons(NPC_HUNGRY_KUNCHONG) < KunchongLimit)
            me->SummonCreature(NPC_HUNGRY_KUNCHONG, GetRandomPlace(me, KlaxxiCenter, 28.0f, 40.0f),
                TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5000);
    }

    // One player walks to a Kunchong that is still hungry.
    void Mesmerize()
    {
        std::vector<Player*> const players = PickVictims(me, ChamberRadius, 1, SPELL_MUTATE);
        if (players.empty())
            return;

        std::vector<Creature*> hungry;
        for (ObjectGuid const& guid : summons)
            if (guid.GetEntry() == NPC_HUNGRY_KUNCHONG)
                if (Creature* kunchong = me->GetMap()->GetCreature(guid))
                    if (kunchong->IsAlive() && kunchong->IsAIEnabled
                        && kunchong->AI()->GetData(DATA_KUNCHONG_HUNGRY))
                        hungry.push_back(kunchong);
        if (hungry.empty())
            return;

        Player* player = players.front();
        me->AddAura(SPELL_MESMERIZE_AURA, player);
        Acore::Containers::SelectRandomContainerElement(hungry)->AI()->SetGUID(player->GetGUID(), GUID_KUNCHONG_FOOD);
    }

    SoundWaves _waves;
    float _angle = 0.0f;
};

// 71155 - Korven the Prime
struct boss_soo_korven : public boss_soo_klaxxi_base
{
    boss_soo_korven(Creature* creature) : boss_soo_klaxxi_base(creature) { }

protected:
    void ScheduleAbilities() override
    {
        events.ScheduleEvent(EVENT_ENCASE, 5s);
        events.ScheduleEvent(EVENT_SHIELD_BASH, 18s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_SHIELD_BASH:
                _target = me->GetVictim()->GetGUID();
                DoCastVictim(SPELL_SHIELD_BASH);
                events.ScheduleEvent(EVENT_ASSAULT, 1700ms);
                events.ScheduleEvent(EVENT_SHIELD_BASH, 18s);
                break;
            case EVENT_ASSAULT:
                if (Unit* target = ObjectAccessor::GetUnit(*me, _target))
                    if (target->IsAlive() && HasAuraFor(target, SPELL_SHIELD_BASH))
                    {
                        // Six blows ahead, whoever stands there by then.
                        SetBusy(true);
                        FaceNow(me, target);
                        DoCastSelf(SPELL_VICIOUS_ASSAULT);
                        events.ScheduleEvent(EVENT_ASSAULT_END, 1s);
                    }
                break;
            case EVENT_ASSAULT_END:
                SetBusy(false);
                break;
            case EVENT_ENCASE:
                events.ScheduleEvent(EVENT_ENCASE, EncaseWeakest() ? 40s : 1s);
                break;
            default:
                break;
        }
    }

private:
    // The one with the smallest part of its health, below one half; he himself only if there is no other.
    bool EncaseWeakest()
    {
        std::vector<Creature*> fighting = GetFightingKlaxxi(instance);
        std::erase_if(fighting, [this](Creature* klaxxi)
        {
            return klaxxi->GetHealthPct() > 50.0f || (klaxxi != me && klaxxi->AI()->GetData(DATA_KLAXXI_BUSY));
        });
        if (fighting.empty())
            return false;

        Creature* target = fighting.front();
        if (target == me && fighting.size() > 1)
            target = fighting[1];

        target->AI()->DoAction(ACTION_KLAXXI_ENCASE);
        DoCast(target, SPELL_ENCASE_IN_AMBER, true);
        return true;
    }

    ObjectGuid _target;
};

// 71160 - Iyyokuk the Lucid
struct boss_soo_iyyokuk : public boss_soo_klaxxi_base
{
    boss_soo_iyyokuk(Creature* creature) : boss_soo_klaxxi_base(creature) { }

protected:
    void ScheduleAbilities() override
    {
        events.ScheduleEvent(EVENT_CALCULATE, 1s);
        events.ScheduleEvent(EVENT_DIMINISH, 4s);
        events.ScheduleEvent(EVENT_FIERY_EDGE, 19s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_CALCULATE:
                _symbols.clear();
                for (Player* player : GetChamberFighters(me))
                {
                    Symbol const symbol = { urand(0, 4), urand(0, 3) };
                    me->AddAura(Symbols[symbol.Shape][symbol.Colour], player);
                    _symbols[player->GetGUID()] = symbol;
                }
                break;
            case EVENT_DIMINISH:
                DoCastSelf(SPELL_DIMINISH);
                events.ScheduleEvent(EVENT_DIMINISH, 6s);
                break;
            case EVENT_FIERY_EDGE:
                DoCastSelf(SPELL_FIERY_EDGE);
                events.ScheduleEvent(EVENT_FIERY_EDGE_LINK, 3100ms);
                events.ScheduleEvent(EVENT_FIERY_EDGE, 50s);
                break;
            case EVENT_FIERY_EDGE_LINK:
                Link();
                break;
            default:
                break;
        }
    }

    void OnSecond() override
    {
        if (_linked.empty())
            return;

        // Five seconds to find a place, six that burn.
        ++_linkSeconds;
        for (std::size_t i = 0; i < _linked.size(); ++i)
        {
            Player* from = ObjectAccessor::GetPlayer(*me, _linked[i]);
            Player* to = ObjectAccessor::GetPlayer(*me, _linked[(i + 1) % _linked.size()]);
            if (!from || !to || !from->IsAlive() || !to->IsAlive())
            {
                if (to)
                    for (uint32 beam : { SPELL_FIERY_EDGE_BEAM, SPELL_FIERY_EDGE_BURNS })
                        RemoveAuraFor(to, beam, _linked[i]);
                continue;
            }

            if (_linkSeconds == 5)
                from->AddAura(SpellFor(me, SPELL_FIERY_EDGE_BURNS), to);
            else if (_linkSeconds > 5)
                Burn(from, to);
        }

        if (_linkSeconds >= 11)
            _linked.clear();
    }

    void OnFightEnd() override
    {
        _linked.clear();
    }

private:
    struct Symbol
    {
        uint32 Shape;
        uint32 Colour;
    };

    // Those who share a shape or a colour, if they are neither too few nor too many; otherwise anybody.
    std::vector<Player*> Calculate(uint32 most)
    {
        std::vector<Player*> const players = GetChamberFighters(me);
        std::vector<std::vector<Player*>> groups;
        for (uint32 i = 0; i < 9; ++i)
        {
            std::vector<Player*> group;
            for (Player* player : players)
            {
                auto const itr = _symbols.find(player->GetGUID());
                if (itr != _symbols.end() && (i < 5 ? itr->second.Shape == i : itr->second.Colour == i - 5))
                    group.push_back(player);
            }

            if (group.size() >= 2 && group.size() <= most)
                groups.push_back(group);
        }

        if (!groups.empty())
            return Acore::Containers::SelectRandomContainerElement(groups);

        return PickVictims(me, ChamberRadius, most);
    }

    void Link()
    {
        uint32 most = Is25ManRaid() ? 8 : 3;
        if (IsHeroic())
            most += Is25ManRaid() ? 5 : 3;

        _linked.clear();
        _linkSeconds = 0;
        std::vector<Player*> const players = Calculate(most);
        if (players.size() < 2)
            return;

        for (std::size_t i = 0; i < players.size(); ++i)
        {
            Player* player = players[i];
            me->AddAura(SPELL_CALCULATED, player);
            player->AddAura(SPELL_FIERY_EDGE_BEAM, players[(i + 1) % players.size()]);
            _linked.push_back(player->GetGUID());
        }
    }

    void Burn(Player* from, Player* to)
    {
        int32 const damage = ValueOf(me, SPELL_FIERY_EDGE_BURNS);
        for (Player* player : GetChamberFighters(me))
            if (player != from && player != to
                && DistanceToLine(from->GetPosition(), to->GetPosition(), player->GetPosition()) <= 1.5f)
                StrikeFor(me, player, SPELL_FIERY_EDGE_DAMAGE, SpareBot(player, damage, 5));
    }

    std::map<ObjectGuid, Symbol> _symbols;
    GuidVector _linked;                             // each has a beam to the next, the last one to the first
    uint32 _linkSeconds = 0;
};

// 71154 - Ka'roz the Locust
struct boss_soo_karoz : public boss_soo_klaxxi_base
{
    boss_soo_karoz(Creature* creature) : boss_soo_klaxxi_base(creature) { }

protected:
    void ScheduleAbilities() override
    {
        events.ScheduleEvent(EVENT_FLASH, 9s);
        events.ScheduleEvent(EVENT_HURL_AMBER, 45s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_FLASH:
                SetBusy(true);
                _charges = 0;
                DoCastSelf(SPELL_STORE_KINETIC_ENERGY);
                events.ScheduleEvent(EVENT_FLASH_CHARGE, 2500ms);
                events.ScheduleEvent(EVENT_FLASH, 75s);
                break;
            case EVENT_FLASH_CHARGE:
                Charge();
                break;
            case EVENT_FLASH_HIT:
                HitOnTheWay();
                if (++_charges < 4)
                {
                    events.ScheduleEvent(EVENT_FLASH_CHARGE, 1500ms);
                    break;
                }
                me->RemoveAurasDueToSpell(SPELL_FLASH);
                SetBusy(false);
                break;
            case EVENT_HURL_AMBER:
                SetBusy(true);
                _platform = GetNearestPlatform();
                if (Creature* bomb = me->SummonCreature(NPC_AMBER_BOMB, _platform, TEMPSUMMON_TIMED_DESPAWN, 9000))
                    MakeProp(bomb);
                events.ScheduleEvent(EVENT_HURL_JUMP, 3s);
                events.ScheduleEvent(EVENT_HURL_AMBER, 64s);
                break;
            case EVENT_HURL_JUMP:
                _throws = Is25ManRaid() && !IsHeroic() ? 3 : 2;
                me->GetMotionMaster()->MoveJump(_platform, 30.0f, 25.0f);
                events.ScheduleEvent(EVENT_HURL_THROW, 3s);
                break;
            case EVENT_HURL_THROW:
                Throw();
                if (--_throws)
                    events.ScheduleEvent(EVENT_HURL_THROW, 1s);
                else
                    events.ScheduleEvent(EVENT_HURL_BACK, 2s);
                break;
            case EVENT_HURL_BACK:
                me->GetMotionMaster()->MoveJump(GetRandomPlace(me, KlaxxiCenter, 0.0f, 10.0f), 25.0f, 20.0f);
                events.ScheduleEvent(EVENT_HURL_END, 3s);
                break;
            case EVENT_HURL_END:
                SetBusy(false);
                break;
            default:
                break;
        }
    }

    void OnSecond() override
    {
        _pools.Tick(me, SPELL_CAUSTIC_AMBER, 5.0f);

        // Whoever whirls hurts those around him.
        std::vector<Player*> const players = GetChamberFighters(me);
        std::vector<Player*> whirling;
        for (Player* player : players)
            if (HasAuraFor(player, SPELL_WHIRLING))
                whirling.push_back(player);
        if (whirling.empty())
            return;

        for (Player* player : players)
            for (Player* source : whirling)
                if (source != player && player->IsWithinDist2d(source, 5.0f))
                {
                    HoldDamage(me, player, SPELL_WHIRLING_DAMAGE, 1100ms, 5);
                    break;
                }
    }

    void OnFightEnd() override
    {
        _pools.Clear();
    }

private:
    Position GetNearestPlatform() const
    {
        Position const* nearest = std::min_element(std::begin(AmberPlatforms), std::end(AmberPlatforms),
            [this](Position const& left, Position const& right)
            {
                return me->GetExactDist2dSq(&left) < me->GetExactDist2dSq(&right);
            });
        return *nearest;
    }

    // To the one who is farthest away, tanks last, and a little beyond.
    void Charge()
    {
        std::vector<Player*> players = PickVictims(me, ChamberRadius, 40);
        if (players.empty())
        {
            events.ScheduleEvent(EVENT_FLASH_HIT, 1ms);
            _from = _to = me->GetPosition();
            return;
        }

        std::vector<Player*> others = players;
        std::erase_if(others, [](Player* player) { return IsTank(player); });
        if (!others.empty())
            players = others;

        Player* target = *std::max_element(players.begin(), players.end(), [this](Player* left, Player* right)
        {
            return left->GetExactDist2dSq(me) < right->GetExactDist2dSq(me);
        });

        _from = me->GetPosition();
        _to = GetFloorPlace(me, PointFrom(target->GetPosition(), 5.0f, me->GetAngle(target)));
        FaceNow(me, target);
        float const speed = 60.0f;
        me->GetMotionMaster()->MoveCharge(_to.GetPositionX(), _to.GetPositionY(), _to.GetPositionZ(), speed);
        events.ScheduleEvent(EVENT_FLASH_HIT, Milliseconds(uint32(_from.GetExactDist2d(&_to) / speed * 1000) + 200));
    }

    void HitOnTheWay()
    {
        int32 const damage = ValueOf(me, SPELL_WHIRLING, EFFECT_2);
        for (Player* player : GetChamberFighters(me))
            if (DistanceToLine(_from, _to, player->GetPosition()) <= 2.5f)
            {
                StrikeFor(me, player, SPELL_WHIRLING, SpareBot(player, damage, 15));
                if (player->IsAlive())
                    me->AddAura(SpellFor(me, SPELL_WHIRLING), player);
            }
    }

    void Throw()
    {
        Player* target = PickFarFighter(me, KlaxxiCenter, ChamberRadius);
        if (!target)
            return;

        Position const place = GetFloorPlace(me, target->GetPosition());
        FaceNow(me, target);
        me->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), SPELL_HURL_AMBER, true);

        uint32 const time = IsHeroic() ? 60 : 45;
        _pools.Add(me, place, time, 0, 2);
        me->m_Events.AddEventAtOffset([this, place, time]()
        {
            if (me->IsAlive() && _pools.Count())
                PlaceMark(me, place, Seconds(time), SPELL_CAUSTIC_AMBER_POOL);
        }, 2s);
    }

    GroundSpots _pools;
    Position _platform;
    Position _from;
    Position _to;
    uint32 _charges = 0;
    uint32 _throws = 0;
};

// 71152 - Skeer the Bloodseeker
struct boss_soo_skeer : public boss_soo_klaxxi_base
{
    boss_soo_skeer(Creature* creature) : boss_soo_klaxxi_base(creature) { }

protected:
    void ScheduleAbilities() override
    {
        events.ScheduleEvent(EVENT_BLOODLETTING, 5s);
    }

    uint32 GetMeleeDebuff() const override
    {
        return IsBeaten(instance, DATA_RIKKAL) ? 0 : SPELL_HEWN;
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_BLOODLETTING:
                DoCastVictim(SPELL_BLOODLETTING);
                events.ScheduleEvent(EVENT_BLOODS, 1600ms);
                events.ScheduleEvent(EVENT_BLOODLETTING, 42s, 43s);
                break;
            case EVENT_BLOODS:
                SendBloods();
                break;
            default:
                break;
        }
    }

private:
    // The Bloods crawl to the weakest Paragon from where the missiles land.
    void SendBloods()
    {
        uint32 const count = (Is25ManRaid() ? 3 : 2) + (IsHeroic() ? 1 : 0);
        for (uint32 i = 0; i < count; ++i)
        {
            Position const& place = BloodPlaces[i];
            me->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), Bloodletting[i], true);
        }
    }
};

// 71158 - Rik'kal the Dissector
struct boss_soo_rikkal : public boss_soo_klaxxi_base
{
    boss_soo_rikkal(Creature* creature) : boss_soo_klaxxi_base(creature) { }

    // From the end of an injection.
    void SetGUID(ObjectGuid const& guid, int32 id) override
    {
        if (id != GUID_KLAXXI_INJECTED || GetData(DATA_KLAXXI_STATE) != uint32(KlaxxiState::Fighting))
            return;

        _injected.push_back(guid);
        events.ScheduleEvent(EVENT_PARASITES, 1ms);
    }

protected:
    void ScheduleAbilities() override
    {
        events.ScheduleEvent(EVENT_INJECTION, 8s);
        events.ScheduleEvent(EVENT_MUTATE, 20s);
    }

    uint32 GetMeleeDebuff() const override
    {
        return IsBeaten(instance, DATA_SKEER) ? 0 : SPELL_GENETIC_ALTERATION;
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_INJECTION:
                RelieveTank(me, SPELL_INJECTION, 3, ChamberRadius);
                DoCastVictim(SPELL_INJECTION);
                events.ScheduleEvent(EVENT_INJECTION, 9s);
                break;
            case EVENT_MUTATE:
                Mutate();
                events.ScheduleEvent(EVENT_MUTATE, 31s, 32s);
                break;
            case EVENT_PARASITES:
                Hatch();
                break;
            default:
                break;
        }
    }

    void OnFightEnd() override
    {
        _injected.clear();
    }

private:
    // Heroic: a player who has not hunted a parasite dies of it at the end. A bot cannot, so it does not get that.
    void Mutate()
    {
        for (Player* player : PickVictims(me, ChamberRadius, Is25ManRaid() ? 3 : 1, SPELL_MUTATE))
        {
            DoCast(player, SPELL_MUTATE, true);
            if (IsHeroic() && !IsBot(player))
                me->AddAura(SPELL_FAULTY_MUTATION, player);
        }
    }

    void Hatch()
    {
        // Bots do not hunt them down in time
        uint32 const count = IsMostlyBots(me->GetMap()) ? 3 : 8;
        for (ObjectGuid const& guid : _injected)
        {
            Player* player = ObjectAccessor::GetPlayer(*me, guid);
            if (!player)
                continue;

            for (uint32 i = 0; i < count && CountSummons(NPC_AMBER_PARASITE) < ParasiteLimit; ++i)
                me->SummonCreature(NPC_AMBER_PARASITE, GetRandomPlace(me, player->GetPosition(), 5.0f, 20.0f),
                    TEMPSUMMON_CORPSE_TIMED_DESPAWN, 2000);
        }
        _injected.clear();
    }

    std::vector<ObjectGuid> _injected;
};

// 71153 - Hisek the Swarmkeeper: he stands in the middle and shoots
struct boss_soo_hisek : public boss_soo_klaxxi_base
{
    boss_soo_hisek(Creature* creature) : boss_soo_klaxxi_base(creature) { }

    ObjectGuid GetGUID(int32 id) const override
    {
        return id == GUID_KLAXXI_TARGET ? _target : ObjectGuid::Empty;
    }

protected:
    void ScheduleAbilities() override
    {
        me->SetEmoteState(EMOTE_STATE_READY_RIFLE);
        events.ScheduleEvent(EVENT_MULTI_SHOT, 5s);
        events.ScheduleEvent(EVENT_AIM, 35s);
        if (IsHeroic())
            events.ScheduleEvent(EVENT_RAPID_FIRE, 42s);
    }

    bool HasMelee() const override { return false; }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_MULTI_SHOT:
                DoCastSelf(SPELL_MULTI_SHOT);
                events.ScheduleEvent(EVENT_MULTI_SHOT, 4s);
                break;
            case EVENT_AIM:
                Aim();
                events.ScheduleEvent(EVENT_AIM, 35s);
                break;
            case EVENT_AIM_SHOT:
                Shoot();
                break;
            case EVENT_RAPID_FIRE:
                SetBusy(true);
                DoCastSelf(SPELL_RAPID_FIRE);
                _pulses = 0;
                _pulseTime = 2500;          // the cast and the first half second
                events.ScheduleEvent(EVENT_RAPID_FIRE_END, 3s);
                events.ScheduleEvent(EVENT_RAPID_FIRE, 50s);
                break;
            case EVENT_RAPID_FIRE_END:
                SetBusy(false);
                break;
            default:
                break;
        }
    }

    void MoveWaves(uint32 diff) override
    {
        _waves.Move(me, diff, SPELL_SONIC_PULSE, 15);

        if (_rootTime)
        {
            _rootTime = _rootTime > diff ? _rootTime - diff : 0;
            Player* target = _rootTime ? nullptr : ObjectAccessor::GetPlayer(*me, _target);
            if (target && target->IsAlive() && !IsEncased())
                me->AddAura(SPELL_AIM_ROOT, target);
        }

        if (_pulses >= std::size(PulseDirections) || IsEncased())
            return;

        if (_pulseTime > diff)
        {
            _pulseTime -= diff;
            return;
        }

        // Twelve pulses, each over a twelfth of the circle and faster than the one before.
        _pulseTime = 500;
        float const angle = float(PulseDirections[_pulses]) * float(M_PI) / 12.0f;
        float const speed = 80.0f / (12.8f - 0.8f * float(_pulses));
        ++_pulses;
        _waves.Send(me, { me->GetPosition(), Position::NormalizeOrientation(angle), 0.0f, float(M_PI) / 12.0f, speed,
            60.0f, 2.0f, 0.0f, { } }, 3, SPELL_SONIC_PULSE_WAVE);
    }

    void OnFightEnd() override
    {
        _waves.Clear();
        _pulses = std::size(PulseDirections);
        _rootTime = 0;
        me->SetEmoteState(EMOTE_ONESHOT_NONE);
        SetBeam(me, ObjectGuid::Empty, 0);
    }

private:
    void Aim()
    {
        std::vector<Player*> const players = PickVictims(me, ChamberRadius, 1, SPELL_MUTATE);
        if (players.empty())
            return;

        Player* target = players.front();
        _target = target->GetGUID();
        SetBusy(true);
        FaceNow(me, target);

        // He throws the player back so that there is room for the others in between.
        if (!IsBot(target) && me->GetExactDist2d(target) < FloorRadius - 1.0f)
        {
            Position const place = GetFloorPlace(me, PointFrom(me->GetPosition(), FloorRadius - 1.0f,
                me->GetAngle(target)));
            target->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), SPELL_AIM_THROW_BACK,
                true);
            _rootTime = 1200;
        }
        else
            me->AddAura(SPELL_AIM_ROOT, target);

        DoCast(target, SPELL_AIM);
        SetBeam(me, _target, SPELL_AIM);
        events.ScheduleEvent(EVENT_AIM_SHOT, Is25ManRaid() ? 6100ms : 5100ms);
    }

    // Everybody between him and his target takes a share. Bots count as standing there.
    void Shoot()
    {
        SetBeam(me, ObjectGuid::Empty, 0);
        SetBusy(false);

        Player* target = ObjectAccessor::GetPlayer(*me, _target);
        _target.Clear();
        if (!target || !target->IsAlive() || target->HasAura(SPELL_PLAYER_ENCASE)
            || !target->IsWithinDist2d(&KlaxxiCenter, ChamberRadius))
            return;

        std::vector<Player*> line;
        int32 shares = 0;
        for (Player* player : GetChamberFighters(me))
        {
            bool const isHit = player == target
                || DistanceToLine(me->GetPosition(), target->GetPosition(), player->GetPosition()) <= 2.0f;
            if (isHit)
                line.push_back(player);
            if (isHit || IsBot(player))
                ++shares;
        }

        int32 const damage = ValueOf(me, SPELL_FIRE, EFFECT_1) / std::max(shares, 1);
        for (Player* player : line)
        {
            StrikeFor(me, player, SPELL_FIRE, SpareBot(player, damage, 30));
            DoCast(player, SPELL_SONIC_RESONANCE, true);
        }
    }

    SoundWaves _waves;
    ObjectGuid _target;
    std::size_t _pulses = std::size(PulseDirections);
    uint32 _pulseTime = 0;
    uint32 _rootTime = 0;
};

// 71407 - Amber: Korven's shell around a Paragon
struct npc_soo_klaxxi_encasement : public ScriptedAI
{
    npc_soo_klaxxi_encasement(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatMovement(false);
        me->RemoveUnitFlag(UNIT_FLAG_PACIFIED);
        me->SetControlled(true, UNIT_STATE_ROOT);
        MakeSteadfast(me);
        DoCastSelf(SPELL_AMBER_BARRIER, true);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        // Heroic: nothing breaks it.
        if (IsHeroic())
            me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
        else
            DoZoneInCombat();
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }
    void UpdateAI(uint32 /*diff*/) override { }
};

// 71420 - Hungry Kunchong: waits for food and then fights
struct npc_soo_hungry_kunchong : public ScriptedAI
{
    npc_soo_hungry_kunchong(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        if (_state != KunchongState::Hungry)
            return;

        me->SetReactState(REACT_PASSIVE);
        MakeSteadfast(me);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        SetEnergy(me, 0);
        DoCastSelf(SPELL_HUNGRY, true);
        Close();
        me->GetMotionMaster()->MoveRandom(6.0f);
    }

    uint32 GetData(uint32 type) const override
    {
        return type == DATA_KUNCHONG_HUNGRY && _state == KunchongState::Hungry && !_openTime ? 1 : 0;
    }

    void SetGUID(ObjectGuid const& guid, int32 id) override
    {
        if (id != GUID_KUNCHONG_FOOD || _state != KunchongState::Hungry)
            return;

        _food = guid;
        _state = KunchongState::Waiting;
        _stateTime = 0;
        me->GetMotionMaster()->Clear();
        me->StopMoving();
        CallFood();
    }

    void DoAction(int32 action) override
    {
        // It has caught somebody who came too near.
        if (action == ACTION_KUNCHONG_GROW)
            _isFed = true;
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*mask*/) override
    {
        if (HasAuraFor(me, SPELL_THICK_SHELL))
        {
            damage = 0;
            return;
        }

        // It lets go of its food when it has lost a quarter of its health since then.
        if (_state == KunchongState::Devouring && me->GetHealth() > damage
            && me->GetHealth() - damage + me->CountPctFromMaxHealth(25) <= _healthBefore)
            _hasToLetGo = true;
    }

    void EnterEvadeMode(EvadeReason /*why*/) override
    {
        if (_state == KunchongState::Grown && !IsWipe(me->GetMap(), KlaxxiCenter, ChamberRadius))
            DoZoneInCombat();
    }

    void JustDied(Unit* /*killer*/) override
    {
        FreeFood();
    }

    void UpdateAI(uint32 diff) override
    {
        _stateTime += diff;
        switch (_state)
        {
            case KunchongState::Hungry:
                UpdateHungry(diff);
                break;
            case KunchongState::Waiting:
                UpdateWaiting();
                break;
            case KunchongState::Devouring:
                UpdateDevouring();
                break;
            case KunchongState::Grown:
                UpdateGrown(diff);
                break;
        }
    }

private:
    enum class KunchongState : uint8
    {
        Hungry,
        Waiting,
        Devouring,
        Grown
    };

    // The shell: nothing hurts it, so nobody shall waste time on it.
    void Close()
    {
        DoCastSelf(SPELL_THICK_SHELL, true);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
    }

    void Open()
    {
        me->RemoveAurasDueToSpell(SPELL_THICK_SHELL);
        me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_PACIFIED);
        DoZoneInCombat();
    }

    void UpdateHungry(uint32 diff)
    {
        if (_isFed)
        {
            Grow();
            return;
        }

        // Somebody it has let go gets a moment to run away.
        if (!_openTime)
            return;
        if (_openTime > diff)
        {
            _openTime -= diff;
            return;
        }

        _openTime = 0;
        Close();
        me->GetMotionMaster()->MoveRandom(6.0f);
    }

    // The player walks to it, as if by himself.
    void CallFood()
    {
        Player* player = ObjectAccessor::GetPlayer(*me, _food);
        if (!player)
            return;

        Position const place = GetPlaceBefore(player);
        player->GetMotionMaster()->MoveCharge(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), 5.0f);
    }

    Position GetPlaceBefore(Player const* player) const
    {
        return PointFrom(me->GetPosition(), 3.5f, me->GetAngle(player));
    }

    void UpdateWaiting()
    {
        Player* player = ObjectAccessor::GetPlayer(*me, _food);
        if (!player || !player->IsAlive())
        {
            GoOnWaiting(1);
            return;
        }

        bool const isNear = me->IsWithinDist2d(player, 5.0f);
        if (!isNear && _stateTime < 14 * IN_MILLISECONDS)
            return;

        // The walk did not work out: it pulls him in.
        if (!isNear)
            player->GetMotionMaster()->MoveJump(GetPlaceBefore(player), 30.0f, 8.0f);

        _state = KunchongState::Devouring;
        _stateTime = 0;
        _eaten = 0;
        _healthBefore = me->GetHealth();
        _hasToLetGo = false;
        Open();
        me->AttackStop();
        FaceNow(me, player);
        DoCast(player, SPELL_DEVOUR);
    }

    void UpdateDevouring()
    {
        Player* player = ObjectAccessor::GetPlayer(*me, _food);
        if (_hasToLetGo)
        {
            GoOnWaiting(4 * IN_MILLISECONDS);
            return;
        }

        // Twenty seconds make it full, a dead player as well.
        if (_stateTime / IN_MILLISECONDS > _eaten)
        {
            ++_eaten;
            SetEnergy(me, int32(_eaten) * 5);
        }
        if (!player || !player->IsAlive() || _eaten >= 20)
            Grow();
    }

    void GoOnWaiting(uint32 openTime)
    {
        me->InterruptNonMeleeSpells(false);
        FreeFood();
        _state = KunchongState::Hungry;
        _openTime = openTime;
    }

    void FreeFood()
    {
        if (Player* player = ObjectAccessor::GetPlayer(*me, _food))
        {
            RemoveAuraFor(player, SPELL_DEVOUR);
            player->RemoveAurasDueToSpell(SPELL_MESMERIZE_AURA);
        }
        _food.Clear();
    }

    void Grow()
    {
        me->InterruptNonMeleeSpells(false);
        FreeFood();
        _state = KunchongState::Grown;
        SetEnergy(me, 100);
        me->RemoveAurasDueToSpell(SPELL_HUNGRY);
        DoCastSelf(SPELL_MOLT, true);
        me->GetMotionMaster()->Clear();
        Open();
        me->SetReactState(REACT_AGGRESSIVE);
        _events.ScheduleEvent(EVENT_SWIPE, 6s);
    }

    void UpdateGrown(uint32 diff)
    {
        _events.Update(diff);
        if (_aim.IsRunning(me) || !UpdateVictim())
            return;

        if (_events.ExecuteEvent() == EVENT_SWIPE)
        {
            _aim.Start(me, me->GetVictim(), SPELL_SWIPE);
            _events.ScheduleEvent(EVENT_SWIPE, 10s);
        }

        DoMeleeAttackIfReady();
    }

    KunchongState _state = KunchongState::Hungry;
    EventMap _events;
    AimedCast _aim;
    ObjectGuid _food;
    uint32 _stateTime = 0;
    uint32 _openTime = 0;
    uint32 _eaten = 0;
    uint32 _healthBefore = 0;
    bool _hasToLetGo = false;
    bool _isFed = false;
};

// 71542 - Blood: crawls to the weakest Paragon and heals it by what is left of its own health
struct npc_soo_klaxxi_blood : public ScriptedAI
{
    npc_soo_klaxxi_blood(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetWalk(true);
        me->ApplySpellImmune(0, IMMUNITY_STATE, SPELL_AURA_MOD_TAUNT, true);
        me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_ATTACK_ME, true);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoZoneInCombat();
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        _time += diff;
        if (_time < IN_MILLISECONDS || _isDone)
            return;

        _time = 0;
        if (_wait)
        {
            --_wait;
            return;
        }

        Creature* target = GetTarget();
        if (!target)
            return;

        if (me->GetExactDist2d(target) > 8.0f)
        {
            Position const place = GetFloorPlace(me, target->GetPosition());
            me->GetMotionMaster()->MovePoint(0, place, FORCED_MOVEMENT_WALK, 0.0f, false);
            return;
        }

        _isDone = true;
        me->StopMoving();
        me->CastCustomSpell(SPELL_BLOOD_INFUSION, SPELLVALUE_BASE_POINT0, int32(me->GetHealthPct()), target, true);
        me->DespawnOrUnsummon(500ms);
    }

private:
    // It keeps the one it has chosen for as long as that one fights.
    Creature* GetTarget()
    {
        Creature* target = me->GetMap()->GetCreature(_target);
        if (target && target->IsAlive() && target->IsAIEnabled && GetState(target) == KlaxxiState::Fighting)
            return target;

        InstanceScript* instance = me->GetInstanceScript();
        std::vector<Creature*> const fighting = instance ? GetFightingKlaxxi(instance) : std::vector<Creature*>();
        if (fighting.empty())
            return nullptr;

        _target = fighting.front()->GetGUID();
        return fighting.front();
    }

    ObjectGuid _target;
    uint32 _time = 0;
    uint32 _wait = 2;
    bool _isDone = false;
};

// 71578 - Amber Parasite: feeds on players and is as good as new every ten seconds
struct npc_soo_amber_parasite : public ScriptedAI
{
    npc_soo_amber_parasite(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->ApplySpellImmune(0, IMMUNITY_STATE, SPELL_AURA_MOD_TAUNT, true);
        me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_ATTACK_ME, true);
    }

    // Its meal grows with every bite
    void DamageDealt(Unit* victim, uint32& damage, DamageEffectType type, SpellSchoolMask /*mask*/) override
    {
        if (type == DOT)
            damage = uint32(SpareBot(victim, int32(damage), 3));
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        SetEnergy(me, 0);
        DoZoneInCombat();
        _events.ScheduleEvent(EVENT_FEED, 1s, 4s);
    }

    ObjectGuid GetGUID(int32 id) const override
    {
        return id == GUID_KLAXXI_TARGET ? _target : ObjectGuid::Empty;
    }

    void EnterEvadeMode(EvadeReason /*why*/) override
    {
        if (!IsWipe(me->GetMap(), KlaxxiCenter, ChamberRadius))
            DoZoneInCombat();
    }

    void UpdateAI(uint32 diff) override
    {
        _time += diff;
        if (_time >= IN_MILLISECONDS)
        {
            _time -= IN_MILLISECONDS;
            _energy += 10;
            if (_energy >= 100)
            {
                _energy = 0;
                me->SetFullHealth();
            }
            SetEnergy(me, _energy);
        }

        if (!UpdateVictim())
            return;

        _events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (_events.ExecuteEvent() == EVENT_FEED)
        {
            Feed();
            _events.ScheduleEvent(EVENT_FEED, 5s);
        }

        DoMeleeAttackIfReady();
    }

private:
    // On the same player for as long as he lives; otherwise on somebody no other one feeds on.
    void Feed()
    {
        Player* target = ObjectAccessor::GetPlayer(*me, _target);
        if (!target || !target->IsAlive())
            target = PickFighter(me->GetMap(), KlaxxiCenter, ChamberRadius, [](Player* player)
            {
                return !HasAuraFor(player, SPELL_FEED);
            });
        if (!target)
            target = PickFighter(me->GetMap(), KlaxxiCenter, ChamberRadius);
        if (!target)
            return;

        _target = target->GetGUID();
        DoCast(target, SPELL_FEED);
    }

    EventMap _events;
    ObjectGuid _target;
    uint32 _time = 0;
    int32 _energy = 0;
};

// 71453 - Eerie Fog: a cloud that wanders around
struct npc_soo_eerie_fog : public ScriptedAI
{
    npc_soo_eerie_fog(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        MakeProp(me);
    }

    void IsSummonedBy(WorldObject* summoner) override
    {
        _owner = summoner->GetGUID();
        _place = me->GetPosition();
        ShowLook(me, SPELL_EERIE_FOG_CLOUD);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        _time += diff;
        if (_time < IN_MILLISECONDS)
            return;

        _time -= IN_MILLISECONDS;
        ++_seconds;
        if (_seconds % 4 == 1)
            me->GetMotionMaster()->MovePoint(0, GetRandomPlace(me, _place, 2.0f, 12.0f), FORCED_MOVEMENT_WALK, 0.0f,
                false);

        // Harmless for the first moment.
        Creature* owner = me->GetMap()->GetCreature(_owner);
        if (_seconds < 2 || !owner)
            return;

        for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), 4.0f))
        {
            Aura const* aura = GetAuraFor(player, SPELL_EERIE_FOG);
            if (aura && aura->GetDuration() > 6 * IN_MILLISECONDS)
                continue;

            if (IsBot(player))
            {
                StrikeSparing(owner, player, SPELL_EERIE_FOG, 3);
                continue;
            }

            owner->AddAura(SPELL_EERIE_FOG, player);
            owner->AddAura(SPELL_CHILLED_TO_THE_BONE, player);
        }
    }

private:
    ObjectGuid _owner;
    Position _place;
    uint32 _time = 0;
    uint32 _seconds = 0;
};

// 142228 - Reave: every yard takes 2 % off, beyond 35 yards three tenths are left. That much hits a bot anywhere.
class spell_soo_klaxxi_reave : public SpellScript
{
    PrepareSpellScript(spell_soo_klaxxi_reave);

    void HandleHit()
    {
        Unit* target = GetHitUnit();
        if (!target)
            return;

        float const distance = GetCaster()->GetExactDist2d(target);
        float const factor = IsBot(target) || distance >= 35.0f ? 0.3f : 1.0f - 0.02f * distance;
        SetHitDamage(int32(GetHitDamage() * factor));
    }

    void Register() override
    {
        OnHit += SpellHitFn(spell_soo_klaxxi_reave::HandleHit);
    }
};

// 143939 - Gouge, 143974 - Shield Bash: the spell that follows is cast by the script, at whom it is meant for. The core
// would let the caster force himself to it.
class spell_soo_klaxxi_no_follow_up : public SpellScript
{
    PrepareSpellScript(spell_soo_klaxxi_no_follow_up);

    void Prevent(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_soo_klaxxi_no_follow_up::Prevent, EFFECT_ALL,
            SPELL_EFFECT_FORCE_CAST_2);
    }
};

// 142232 - Death from Above, 144094 - Sonic Resonance: an area without a side of its own. Only players are meant.
class spell_soo_klaxxi_players_only : public SpellScript
{
    PrepareSpellScript(spell_soo_klaxxi_players_only);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject* target) { return !target->IsPlayer(); });
    }

    void HandleHit()
    {
        if (Unit* target = GetHitUnit())
            SetHitDamage(SpareBot(target, GetHitDamage(), 10));
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_soo_klaxxi_players_only::FilterTargets,
            EFFECT_0, TARGET_UNIT_DEST_AREA_ENTRY);
        OnHit += SpellHitFn(spell_soo_klaxxi_players_only::HandleHit);
    }
};

// 142655 - Swipe, 142736 - Reaction: Red, 143980, 143981, 143982, 143984, 143985 - Vicious Assault: a bot stays where
// it is.
class spell_soo_klaxxi_spare_bots : public SpellScript
{
    PrepareSpellScript(spell_soo_klaxxi_spare_bots);

    void HandleHit()
    {
        // Each player with the red poison is the middle of a blow of its own, and bots do not stand apart.
        int32 const healthPct = GetSpellInfo()->Id == SpellFor(GetCaster(), SPELL_REACTION_RED) ? 10 : 30;
        if (Unit* target = GetHitUnit())
            SetHitDamage(SpareBot(target, GetHitDamage(), healthPct));
    }

    void Register() override
    {
        OnHit += SpellHitFn(spell_soo_klaxxi_spare_bots::HandleHit);
    }
};

// 142649 - Devour, 143979 - Vicious Assault: the damage over time
class spell_soo_klaxxi_spare_bots_aura : public AuraScript
{
    PrepareAuraScript(spell_soo_klaxxi_spare_bots_aura);

    void CalculateAmount(AuraEffect const* /*aurEff*/, int32& amount, bool& /*canBeRecalculated*/)
    {
        if (Unit* target = GetUnitOwner())
            amount = SpareBot(target, amount, 5);
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_soo_klaxxi_spare_bots_aura::CalculateAmount, EFFECT_0,
            SPELL_AURA_PERIODIC_DAMAGE);
    }
};

// 142735 - Reaction: Blue. Players who stand together share it, two at most, five in a large raid.
class spell_soo_klaxxi_reaction_blue : public SpellScript
{
    PrepareSpellScript(spell_soo_klaxxi_reaction_blue);

    // Bots do not come together: all of them count as standing there.
    void CountTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject* target) { return !target->IsPlayer(); });

        int32 shares = int32(std::count_if(targets.begin(), targets.end(), [](WorldObject* target)
        {
            return !IsBot(target->ToPlayer());
        }));
        for (Player* player : GetChamberFighters(GetCaster()))
            if (IsBot(player))
                ++shares;

        _shares = std::clamp<int32>(shares, 1, GetCaster()->GetMap()->Is25ManRaid() ? 5 : 2);
    }

    void HandleHit()
    {
        if (Unit* target = GetHitUnit())
            SetHitDamage(SpareBot(target, GetHitDamage() / _shares, 10));
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_soo_klaxxi_reaction_blue::CountTargets,
            EFFECT_0, TARGET_UNIT_DEST_AREA_ENEMY);
        OnHit += SpellHitFn(spell_soo_klaxxi_reaction_blue::HandleHit);
    }

    int32 _shares = 1;
};

// 142638 - Devour: a hungry Kunchong eats whoever comes near it, and grows. Not while it feeds, not those it has called
// and not bots, which do not keep away.
class spell_soo_klaxxi_hungry : public SpellScript
{
    PrepareSpellScript(spell_soo_klaxxi_hungry);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        bool const isHungry = HasAuraFor(GetCaster(), SPELL_THICK_SHELL);
        targets.remove_if([isHungry](WorldObject* target)
        {
            Player const* player = target->ToPlayer();
            return !isHungry || !player || !player->IsAlive() || player->IsGameMaster() || IsBot(player)
                || player->HasAura(SPELL_MESMERIZE_AURA);
        });
    }

    void HandleHit()
    {
        if (Unit* caster = GetCaster())
            SendAction(caster->ToCreature(), ACTION_KUNCHONG_GROW);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_soo_klaxxi_hungry::FilterTargets, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENTRY);
        OnHit += SpellHitFn(spell_soo_klaxxi_hungry::HandleHit);
    }
};

// 143977 - Vicious Assault: a wound that bleeds after one second, then a blow every second
class spell_soo_klaxxi_vicious_assault : public AuraScript
{
    PrepareAuraScript(spell_soo_klaxxi_vicious_assault);

    void HandlePeriodic(AuraEffect const* aurEff)
    {
        uint32 const blows[] = { SPELL_VICIOUS_ASSAULT_BLEED, 143980, 143981, 143982, 143984, 143985 };
        uint32 const tick = aurEff->GetTickNumber();
        if (tick % 2 == 0 && tick / 2 >= 1 && tick / 2 <= std::size(blows))
            GetTarget()->CastSpell(GetTarget(), blows[tick / 2 - 1], true);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_soo_klaxxi_vicious_assault::HandlePeriodic, EFFECT_0,
            SPELL_AURA_PERIODIC_DUMMY);
    }
};

// 143979 - Vicious Assault: only those right before him
class spell_soo_klaxxi_vicious_assault_bleed : public SpellScript
{
    PrepareSpellScript(spell_soo_klaxxi_vicious_assault_bleed);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        Unit* caster = GetCaster();
        targets.remove_if([caster](WorldObject* target)
        {
            return !target->IsPlayer() || !caster->HasInArc(float(M_PI) / 4.0f, target)
                || caster->GetExactDist2d(target) > 10.0f;
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(
            spell_soo_klaxxi_vicious_assault_bleed::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(
            spell_soo_klaxxi_vicious_assault_bleed::FilterTargets, EFFECT_1, TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

// 143666 - Diminish: a third of the health a player has left; somebody below a quarter dies
class spell_soo_klaxxi_diminish : public SpellScript
{
    PrepareSpellScript(spell_soo_klaxxi_diminish);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject* target) { return !target->IsPlayer(); });
    }

    void HandleHit()
    {
        Unit* target = GetHitUnit();
        if (!target)
            return;

        // Nobody heals a bot because of it.
        bool const isDeadly = target->GetHealthPct() < 25.0f && !IsBot(target);
        SetHitDamage(isDeadly ? int32(target->GetHealth()) * 2 : int32(target->CountPctFromCurHealth(34)));
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_soo_klaxxi_diminish::FilterTargets, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENEMY);
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_soo_klaxxi_diminish::FilterTargets, EFFECT_1,
            TARGET_UNIT_SRC_AREA_ENEMY);
        OnHit += SpellHitFn(spell_soo_klaxxi_diminish::HandleHit);
    }
};

// 142948 - Aim, 143362 - Feed: only the player the script has chosen
class spell_soo_klaxxi_chosen_target : public SpellScript
{
    PrepareSpellScript(spell_soo_klaxxi_chosen_target);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        Creature* caster = GetCaster()->ToCreature();
        ObjectGuid const chosen = caster && caster->IsAIEnabled ? caster->AI()->GetGUID(GUID_KLAXXI_TARGET)
            : ObjectGuid::Empty;
        targets.remove_if([chosen](WorldObject* target) { return target->GetGUID() != chosen; });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_soo_klaxxi_chosen_target::FilterTargets,
            EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_soo_klaxxi_chosen_target::FilterTargets,
            EFFECT_1, TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

// 144839 - Multi-Shot: players, and tanks only if there are not enough others
class spell_soo_klaxxi_multi_shot : public SpellScript
{
    PrepareSpellScript(spell_soo_klaxxi_multi_shot);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject* target) { return !target->IsPlayer(); });

        auto const isTank = [](WorldObject* target) { return IsTank(target->ToUnit()); };
        std::size_t const others = targets.size() - std::count_if(targets.begin(), targets.end(), isTank);
        if (others >= GetSpellInfo()->MaxAffectedTargets)
            targets.remove_if(isTank);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_soo_klaxxi_multi_shot::FilterTargets, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

// 143339 - Injection: parasites hatch around the player when it is over
class spell_soo_klaxxi_injection : public AuraScript
{
    PrepareAuraScript(spell_soo_klaxxi_injection);

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Unit* caster = GetCaster();
        if (Creature* rikkal = caster ? caster->ToCreature() : nullptr)
            if (rikkal->IsAlive() && rikkal->IsAIEnabled)
                rikkal->AI()->SetGUID(GetTarget()->GetGUID(), GUID_KLAXXI_INJECTED);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_soo_klaxxi_injection::HandleRemove, EFFECT_1, SPELL_AURA_DUMMY,
            AURA_EFFECT_HANDLE_REAL);
    }
};

// 148589 - Faulty Mutation: whoever has not eaten a parasite until the end dies of it
class spell_soo_klaxxi_faulty_mutation : public AuraScript
{
    PrepareAuraScript(spell_soo_klaxxi_faulty_mutation);

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (GetTargetApplication()->GetRemoveMode() == AURA_REMOVE_BY_EXPIRE)
            GetTarget()->CastSpell(GetTarget(), SPELL_FAULTY_MUTATION_DEATH, true);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_soo_klaxxi_faulty_mutation::HandleRemove, EFFECT_0,
            SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 144286 - Prey: the mutated player eats a parasite, and nothing else
class spell_soo_klaxxi_prey : public SpellScript
{
    PrepareSpellScript(spell_soo_klaxxi_prey);

    SpellCastResult CheckTarget()
    {
        Unit* target = GetExplTargetUnit();
        return target && target->GetEntry() == NPC_AMBER_PARASITE ? SPELL_CAST_OK : SPELL_FAILED_BAD_TARGETS;
    }

    void HandleHit()
    {
        GetCaster()->RemoveAurasDueToSpell(SPELL_FAULTY_MUTATION);
    }

    void Register() override
    {
        OnCheckCast += SpellCheckCastFn(spell_soo_klaxxi_prey::CheckTarget);
        OnHit += SpellHitFn(spell_soo_klaxxi_prey::HandleHit);
    }
};

// The powers of beaten Paragons.

// 142270 - Reave: the player whirls where he lands
class spell_soo_power_reave : public SpellScript
{
    PrepareSpellScript(spell_soo_power_reave);

    void HandleAfterCast()
    {
        Pulse(GetCaster(), 600ms, [](Unit* caster)
        {
            if (caster->IsAlive())
                caster->CastSpell(caster, SPELL_PLAYER_REAVE_DAMAGE, true);
            return false;
        });
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_soo_power_reave::HandleAfterCast);
    }
};

// 142272 - Reave: as much as the player has health; Hungry Kunchongs die of it
class spell_soo_power_reave_damage : public SpellScript
{
    PrepareSpellScript(spell_soo_power_reave_damage);

    void FilterKunchongs(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject* target)
        {
            return target->GetEntry() != NPC_HUNGRY_KUNCHONG || !target->ToUnit() || !target->ToUnit()->IsAlive();
        });
    }

    void HandleDamage(SpellEffIndex /*effIndex*/)
    {
        SetHitDamage(int32(GetCaster()->GetMaxHealth()));
    }

    void HandleKunchong(SpellEffIndex /*effIndex*/)
    {
        if (Creature* kunchong = GetHitCreature())
            Unit::Kill(GetCaster(), kunchong);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_soo_power_reave_damage::FilterKunchongs,
            EFFECT_1, TARGET_UNIT_SRC_AREA_ENTRY);
        OnEffectHitTarget += SpellEffectFn(spell_soo_power_reave_damage::HandleDamage, EFFECT_0,
            SPELL_EFFECT_SCHOOL_DAMAGE);
        OnEffectHitTarget += SpellEffectFn(spell_soo_power_reave_damage::HandleKunchong, EFFECT_1, SPELL_EFFECT_DUMMY);
    }
};

// 142598 - Apothecary: Volatile Poultice. What the player heals stays with the healed one as a second heal.
class spell_soo_power_poultice : public AuraScript
{
    PrepareAuraScript(spell_soo_power_poultice);

    void HandleProc(AuraEffect const* /*aurEff*/, ProcEventInfo& eventInfo)
    {
        PreventDefaultAction();
        HealInfo const* heal = eventInfo.GetHealInfo();
        Unit* healed = eventInfo.GetActionTarget();
        if (!heal || !heal->GetHeal() || !healed || healed->HasAura(SPELL_PLAYER_POULTICE_STORE))
            return;

        if (Aura* store = GetTarget()->AddAura(SPELL_PLAYER_POULTICE_STORE, healed))
        {
            // Without an end in the data.
            store->SetMaxDuration(30 * IN_MILLISECONDS);
            store->SetDuration(30 * IN_MILLISECONDS);
            if (AuraEffect* effect = store->GetEffect(EFFECT_0))
                effect->SetAmount(int32(heal->GetHeal()));
        }
    }

    void Register() override
    {
        OnEffectProc += AuraEffectProcFn(spell_soo_power_poultice::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
    }
};

// 142877 - Volatile Poultice: the next blow sets the stored heal free
class spell_soo_power_poultice_store : public AuraScript
{
    PrepareAuraScript(spell_soo_power_poultice_store);

    void HandleProc(AuraEffect const* aurEff, ProcEventInfo& /*eventInfo*/)
    {
        PreventDefaultAction();
        Unit* target = GetTarget();
        if (aurEff->GetAmount() > 0)
            target->CastCustomSpell(SPELL_PLAYER_POULTICE_HEAL, SPELLVALUE_BASE_POINT0, aurEff->GetAmount(), target,
                true);
        Remove();
    }

    void Register() override
    {
        OnEffectProc += AuraEffectProcFn(spell_soo_power_poultice_store::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
    }
};

// 142618 - Encase in Amber: nothing hurts the other player for a while, Hisek's shot included. The spell that would
// follow (142619) is not in the data and would only be a picture.
class spell_soo_power_encase : public SpellScript
{
    PrepareSpellScript(spell_soo_power_encase);

    void Prevent(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_soo_power_encase::Prevent, EFFECT_1, SPELL_EFFECT_FORCE_CAST);
    }
};

// 143217 - Snipe: the full damage from 45 yards
class spell_soo_power_snipe : public SpellScript
{
    PrepareSpellScript(spell_soo_power_snipe);

    void HandleHit()
    {
        if (Unit* target = GetHitUnit())
            SetHitDamage(int32(GetHitDamage() * std::min(target->GetExactDist2d(GetCaster()), 45.0f) / 45.0f));
    }

    void Register() override
    {
        OnHit += SpellHitFn(spell_soo_power_snipe::HandleHit);
    }
};

// 143319 - Bloodletting: the player's blows heal the raid, one player at a time (MoP: an orb to walk into)
class spell_soo_power_bloodletting : public AuraScript
{
    PrepareAuraScript(spell_soo_power_bloodletting);

    void HandleProc(AuraEffect const* /*aurEff*/, ProcEventInfo& /*eventInfo*/)
    {
        PreventDefaultAction();
        Milliseconds const now = GameTime::GetGameTimeMS();
        if (now < _next)
            return;

        _next = now + 1s;
        std::vector<Player*> const players = GetFighters(GetTarget()->GetMap(), GetTarget()->GetPosition(), 100.0f);
        if (players.empty())
            return;

        Player* weakest = *std::min_element(players.begin(), players.end(), [](Player* left, Player* right)
        {
            return left->GetHealthPct() < right->GetHealthPct();
        });
        weakest->CastSpell(weakest, SPELL_PLAYER_REGENERATION, true);
    }

    void Register() override
    {
        OnEffectProc += AuraEffectProcFn(spell_soo_power_bloodletting::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
    }

    Milliseconds _next = 0ms;
};

// 143964 - Strong Legs: up on the nearest platform, a lump of amber at the weakest Paragon, and back
class spell_soo_power_strong_legs : public SpellScript
{
    PrepareSpellScript(spell_soo_power_strong_legs);

    SpellCastResult CheckPlace()
    {
        return GetCaster()->IsWithinDist2d(&KlaxxiCenter, FloorRadius + 5.0f) && GetCaster()->GetInstanceScript()
            ? SPELL_CAST_OK : SPELL_FAILED_INCORRECT_AREA;
    }

    void Prevent(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
    }

    void HandleAfterCast()
    {
        Unit* caster = GetCaster();
        Position const back = caster->GetPosition();
        Position const* platform = std::min_element(std::begin(AmberPlatforms), std::end(AmberPlatforms),
            [caster](Position const& left, Position const& right)
            {
                return caster->GetExactDist2dSq(&left) < caster->GetExactDist2dSq(&right);
            });

        caster->GetMotionMaster()->MoveJump(*platform, 30.0f, 25.0f);
        Pulse(caster, 3s, [back, hasThrown = false](Unit* player) mutable
        {
            if (!player->IsAlive())
                return false;

            if (hasThrown)
            {
                player->GetMotionMaster()->MoveJump(back, 25.0f, 20.0f);
                return false;
            }

            hasThrown = true;
            InstanceScript* instance = player->GetInstanceScript();
            std::vector<Creature*> const fighting = instance ? GetFightingKlaxxi(instance) : std::vector<Creature*>();
            if (!fighting.empty())
            {
                Creature* target = fighting.front();
                player->CastSpell(target->GetPositionX(), target->GetPositionY(), target->GetPositionZ(),
                    SPELL_PLAYER_HURL_AMBER, true);
            }
            return true;
        });
    }

    void Register() override
    {
        OnCheckCast += SpellCheckCastFn(spell_soo_power_strong_legs::CheckPlace);
        OnEffectLaunch += SpellEffectFn(spell_soo_power_strong_legs::Prevent, EFFECT_0, SPELL_EFFECT_JUMP_DEST);
        AfterCast += SpellCastFn(spell_soo_power_strong_legs::HandleAfterCast);
    }
};

// 144111 - Calculated Heal: MoP's number depends on the player's own; here it is a tenth of everybody's health
class spell_soo_power_calculated_heal : public SpellScript
{
    PrepareSpellScript(spell_soo_power_calculated_heal);

    void HandleHeal(SpellEffIndex /*effIndex*/)
    {
        if (Unit* target = GetHitUnit())
            SetHitHeal(int32(target->CountPctFromMaxHealth(target->IsPlayer() ? 10 : 2)));
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_soo_power_calculated_heal::HandleHeal, EFFECT_1, SPELL_EFFECT_HEAL);
    }
};

// 143338, 144274 - Claw, 143377, 144277 - Sting, 143378, 144275 - Swipe, 144182 - Fiery Tail: the blows of a player in
// the shape of a scorpion follow what is best among the player's own numbers
class spell_soo_power_mutation_blow : public SpellScript
{
    PrepareSpellScript(spell_soo_power_mutation_blow);

    void HandleHit()
    {
        Unit* caster = GetCaster();
        float damage = caster->GetTotalAttackPowerValue(BASE_ATTACK);
        damage = std::max(damage, 2.0f * caster->GetTotalAttackPowerValue(RANGED_ATTACK));
        damage = std::max(damage, 2.0f * float(caster->SpellBaseDamageBonusDone(SPELL_SCHOOL_MASK_FIRE)));
        if (GetSpellInfo()->Id == SPELL_MUTATION_FIERY_TAIL || GetSpellInfo()->Id == SPELL_MUTATION_SWIPE)
            damage *= 1.5f;
        SetHitDamage(int32(damage));
    }

    void Register() override
    {
        OnHit += SpellHitFn(spell_soo_power_mutation_blow::HandleHit);
    }
};

void AddSC_boss_soo_paragons_of_the_klaxxi_dc()
{
    RegisterSoOCreatureAI(boss_soo_klaxxi_paragons);
    RegisterSoOCreatureAI(npc_soo_mantid_amber);
    RegisterSoOCreatureAI(boss_soo_kilruk);
    RegisterSoOCreatureAI(boss_soo_xaril);
    RegisterSoOCreatureAI(boss_soo_kaztik);
    RegisterSoOCreatureAI(boss_soo_korven);
    RegisterSoOCreatureAI(boss_soo_iyyokuk);
    RegisterSoOCreatureAI(boss_soo_karoz);
    RegisterSoOCreatureAI(boss_soo_skeer);
    RegisterSoOCreatureAI(boss_soo_rikkal);
    RegisterSoOCreatureAI(boss_soo_hisek);
    RegisterSoOCreatureAI(npc_soo_klaxxi_encasement);
    RegisterSoOCreatureAI(npc_soo_hungry_kunchong);
    RegisterSoOCreatureAI(npc_soo_klaxxi_blood);
    RegisterSoOCreatureAI(npc_soo_amber_parasite);
    RegisterSoOCreatureAI(npc_soo_eerie_fog);
    RegisterSpellScript(spell_soo_klaxxi_reave);
    RegisterSpellScript(spell_soo_klaxxi_no_follow_up);
    RegisterSpellScript(spell_soo_klaxxi_players_only);
    RegisterSpellScript(spell_soo_klaxxi_spare_bots);
    RegisterSpellScript(spell_soo_klaxxi_spare_bots_aura);
    RegisterSpellScript(spell_soo_klaxxi_reaction_blue);
    RegisterSpellScript(spell_soo_klaxxi_hungry);
    RegisterSpellScript(spell_soo_klaxxi_vicious_assault);
    RegisterSpellScript(spell_soo_klaxxi_vicious_assault_bleed);
    RegisterSpellScript(spell_soo_klaxxi_diminish);
    RegisterSpellScript(spell_soo_klaxxi_chosen_target);
    RegisterSpellScript(spell_soo_klaxxi_multi_shot);
    RegisterSpellScript(spell_soo_klaxxi_injection);
    RegisterSpellScript(spell_soo_klaxxi_faulty_mutation);
    RegisterSpellScript(spell_soo_klaxxi_prey);
    RegisterSpellScript(spell_soo_power_reave);
    RegisterSpellScript(spell_soo_power_reave_damage);
    RegisterSpellScript(spell_soo_power_poultice);
    RegisterSpellScript(spell_soo_power_poultice_store);
    RegisterSpellScript(spell_soo_power_encase);
    RegisterSpellScript(spell_soo_power_snipe);
    RegisterSpellScript(spell_soo_power_bloodletting);
    RegisterSpellScript(spell_soo_power_strong_legs);
    RegisterSpellScript(spell_soo_power_calculated_heal);
    RegisterSpellScript(spell_soo_power_mutation_blow);
}
