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
 * The Jade Forest (map 870, zone 5785) quest scripts.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8 (src/server/scripts/Pandaria/zone_the_jade_forest.cpp at 02665d9f),
 * limited to what an imported release-1 quest needs. LoA is GPL-2.0-or-later; its copyright holders are listed in its
 * THANKS.md. The ScriptNames are LoA's, except for the ones marked (DC): DC bindings, three of them designs of our own
 * for quests that no source scripts.
 *
 *   npc_nectarbreeze_farmer                         54763                    29579 Rally the Survivors
 *   npc_the_pearlfin_situation_q                    54960 56690 56693 59058  29883 The Pearlfin Situation (Alliance)
 *                                                   54960                    29894 Spirits of the Water (Alliance)
 *   npc_jade_forest_rassharom (DC)                  54894                    29894 Spirits of the Water (Alliance)
 *   npc_wounded_pilot                               61492 66564 66565 66567  29552 Critical Condition (Alliance)
 *   npc_plight_general_bunny                        65743                    29745 The Sprites' Plight
 *   npc_jade_forest_boiling_cauldron                55086                    29628 A Strong Back
 *   spell_summon_boiling_cauldron                   102879                   29628 A Strong Back
 *   npc_jade_forest_shao_the_defiant (DC)           55009                    29586 The Splintered Path
 *   spell_q29637                                    102953                   29637 The Rumpus
 *   npc_rumpus_spawn                                55139 55151              29637 The Rumpus
 *   spell_cho_teapot_master                        123246                   31121 Stay a While, and Listen (Horde)
 *   spell_jade_forest_lorewalker_cho_monolith       123544 123589 123590     31134 If These Stones Could Speak (Horde)
 *   spell_jade_forest_throw_spirit_bottle (DC)      104737                   29753 Back to Nature
 *   spell_jade_forest_mouthwatering_brew_launcher   105583                   29889 Borrowed Brew (Alliance)
 *   npc_prince_anduin_decision_questgiver           56434                    29901 Anduin's Decision (Alliance)
 *   npc_prince_anduin_decision                      56485                    29901 Anduin's Decision (Alliance)
 *   npc_jade_forest_hao_mann (DC)                   56467                    29930 What's Mined Is Yours
 *   npc_lorewalker_cho_stones_could_speak           63217                    31152 Peering Into the Past (Horde)
 *   npc_lorewalker_cho_peering_into_past            63307                    31152 Peering Into the Past (Horde)
 *
 * Where this differs from LoA, a "DC:" comment says what and why: a spell we do not have, an area trigger that does
 * not exist on 3.3.5, a 5.x scene, or a LoA bug.
 */

#include "CellImpl.h"
#include "CreatureScript.h"
#include "GridNotifiers.h"
#include "GridNotifiersImpl.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "QuestDef.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "TemporarySummon.h"
#include "pandaria_script_helpers.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <list>
#include <utility>

namespace DCPandaria
{
enum JadeForestQuests
{
    QUEST_CRITICAL_CONDITION            = 29552,
    QUEST_RALLY_THE_SURVIVORS           = 29579,
    QUEST_THE_SPLINTERED_PATH           = 29586,
    QUEST_A_STRONG_BACK                 = 29628,
    QUEST_THE_RUMPUS                    = 29637,
    QUEST_THE_SPRITES_PLIGHT            = 29745,
    QUEST_BACK_TO_NATURE                = 29753,
    QUEST_THE_PEARLFIN_SITUATION        = 29883,
    QUEST_BORROWED_BREW                 = 29889,
    QUEST_SPIRITS_OF_THE_WATER          = 29894,
    QUEST_ANDUINS_DECISION              = 29901,
    QUEST_WHATS_MINED_IS_YOURS          = 29930,
    QUEST_STAY_A_WHILE_AND_LISTEN       = 31121,
    QUEST_IF_THESE_STONES_COULD_SPEAK   = 31134,
    QUEST_PEERING_INTO_THE_PAST         = 31152
};

enum JadeForestCreatures
{
    NPC_RALLY_SURVIVOR_CREDIT           = 54872,
    NPC_RASSHAROM                       = 54894,
    NPC_GROUNDSKEEPER_WU                = 54915,
    NPC_INSTRUCTOR_MYANG                = 54918,
    NPC_CPR_CREDIT                      = 54929,
    NPC_ELDER_LUSSHAN                   = 54960,
    NPC_MOGU_CAMP_CREDIT                = 54999,
    NPC_GORMALI_STALKER                 = 55084,
    NPC_BOILING_CAULDRON                = 55086,
    NPC_CAULDRON_RETURNED_CREDIT        = 55105,
    NPC_RUMPUS_COMBATANT                = 55139,
    NPC_RUMPUS_BRUTE                    = 55151,
    NPC_BEAST_SPIRIT_CREDIT             = 55462,
    NPC_MOGU_RUINS_CREDIT               = 55471,
    NPC_BORROWED_BREW_CREDIT            = 56260,
    NPC_ELDER_LUSSHAN_CEREMONY          = 56398,
    NPC_ANDUIN_DECISION                 = 56485,
    NPC_JADE_CART                       = 56508,
    NPC_INSTRUCTOR_SHARPFIN             = 56690,
    NPC_OT_TEMMDO                       = 56693,
    NPC_PEARLKEEPER_FUJIN               = 59058,
    NPC_WOUNDED_PILOT                   = 61492,
    NPC_STAY_A_WHILE_CREDIT             = 63114,
    NPC_LOREWALKER_CHO_STONES           = 63217,
    NPC_CAIRN_OF_BONE_CREDIT_1          = 63235,
    NPC_CAIRN_OF_BONE_CREDIT_2          = 63236,
    NPC_CAIRN_OF_BONE_CREDIT_3          = 63237,
    NPC_CHO_ESCORT_BUNNY                = 63305,
    NPC_CHO_PEERING_INTO_THE_PAST       = 63307,
    NPC_TERRIBLY_WOUNDED_PILOT          = 66564,
    NPC_CRITICALLY_WOUNDED_PILOT        = 66565,
    NPC_MORTALLY_WOUNDED_PILOT          = 66567
};

enum JadeForestSpells
{
    SPELL_MONOLITH_02_MASTER            = 123544,
    SPELL_MONOLITH_01_MASTER            = 123589,
    SPELL_MONOLITH_03_MASTER            = 123590,
    SPELL_WOUNDED                       = 130851,
    SPELL_TERRIBLY_WOUNDED              = 130852,
    SPELL_CRITICALLY_WOUNDED            = 130854,
    SPELL_MORTALLY_WOUNDED              = 130855
};

enum JadeForestTexts
{
    SAY_FARMER_THANKS                   = 0,
    SAY_PEARLFIN_REPLY                  = 0,
    SAY_PILOT_THANKS                    = 0,
    SAY_WU_THANKS                       = 0,
    SAY_SHAO_OVER_HERE                  = 0,
    SAY_GORMALI_STALKER_AMBUSH          = 0,    // a raid boss whisper to the player
    SAY_GORMALI_STALKER_STRAGGLER       = 1,
    SAY_MYANG_ENTER_ARENA               = 1,
    SAY_MYANG_RUMPUS_START              = 2,
    SAY_MYANG_HALFWAY                   = 3,
    SAY_MYANG_NEARLY_DONE               = 4,
    SAY_MYANG_VICTOR                    = 5,
    SAY_CHO_MONOLITH_1                  = 0,
    SAY_CHO_MONOLITH_2                  = 2,
    SAY_CHO_MONOLITH_3                  = 3,
    SAY_ANDUIN_CANNOT_GO_BACK           = 0,
    SAY_ANDUIN_THE_VALE                 = 1,
    SAY_ANDUIN_I_WONT                   = 2,
    SAY_ANDUIN_LETS_GO                  = 3,
    SAY_CHO_PEERING_MOVE_ON             = 0,
    SAY_CHO_PEERING_YOUR_PEOPLE         = 1,
    SAY_CHO_PEERING_VETERAN             = 2,
    SAY_CHO_PEERING_SPECIAL_PLACE       = 3,
    SAY_CHO_PEERING_ANCESTORS           = 4,
    SAY_CHO_PEERING_GREAT_GRANDFATHER   = 5
};

enum JadeForestMisc
{
    POINT_PILOT_LEAVE                   = 1,
    POINT_ANDUIN_LEAVE                  = 2,
    POINT_CHO_PEERING_ROAD              = 3,
    POINT_CHO_PEERING_TRAIL_END         = 4,
    POINT_CHO_PEERING_STONE             = 5,
    POINT_RUMPUS_LEAVE                  = 6,
    RUMPUS_TICK_HALFWAY                 = 75,  // seconds into the two-minute aura, as in LoA
    RUMPUS_TICK_NEARLY_DONE             = 105,
    ACTION_RUMPUS_YIELD                 = 1,
    AREA_TIDEVIEW_THICKET               = 5912
};

uint32 const ACTION_PEARLFIN_SITUATION    = GOSSIP_ACTION_INFO_DEF + 1;
uint32 const ACTION_SPIRITS_OF_THE_WATER  = GOSSIP_ACTION_INFO_DEF + 2;
uint32 const ACTION_ANDUINS_DECISION      = GOSSIP_ACTION_INFO_DEF + 3;
uint32 const ACTION_WHATS_MINED_IS_YOURS  = GOSSIP_ACTION_INFO_DEF + 4;

uint32 const RASSHAROM_DESPAWN_MS       = 30000;    // a safety net: the ceremony itself ends after 12 seconds
uint32 const ANDUIN_DESPAWN_MS          = 60000;    // likewise, the walk off the hill ends after about 25
uint32 const CHO_ESCORT_DESPAWN_MS      = 200000;   // likewise, the escort ends or fails within 180
uint32 const GORMALI_DESPAWN_MS         = 10000;    // out of combat, as in LoA
uint32 const RUMPUS_SPAWN_DESPAWN_MS    = 60000;    // likewise

float const PLIGHT_DISCOVERY_RANGE      = 40.0f;
float const CAULDRON_FOLLOW_DISTANCE    = 4.0f;
float const CAULDRON_DELIVERY_RANGE     = 15.0f;
float const CAULDRON_LEASH_RANGE        = 100.0f;
float const SPLINTERED_PATH_RANGE       = 30.0f;
float const GORMALI_AMBUSH_RANGE        = 20.0f;
float const GORMALI_JUMP_SPEED          = 30.0f;    // LoA's speedXY and speedZ
float const MYANG_RANGE                 = 100.0f;
float const RUMPUS_SPAWN_RADIUS         = 15.0f;
float const CHO_RANGE                   = 100.0f;
float const RASSHAROM_DISTANCE          = 6.0f;
float const RASSHAROM_WITNESS_RANGE     = 40.0f;
float const ANDUIN_HILL_MIN_Z           = 85.0f;     // LoA's test: the Anduin up on the hill, not the one at the den
float const ANDUIN_SEARCH_RANGE         = 50.0f;
float const CHO_ESCORT_RANGE            = 100.0f;
float const CHO_TRAIL_SPEED             = 6.5f;      // LoA's turtle speed, yards a second

// LoA's anduinLeavePath: from the hilltop down towards the Den of Sorrow.
std::array<Position, 4> const AnduinLeavePath =
{{
    { -36.11f, -3144.30f, 86.164f, 0.0f },
    { -33.77f, -3141.67f, 85.574f, 0.0f },
    { -33.10f, -3136.49f, 82.485f, 0.0f },
    { -32.61f, -3125.35f, 74.688f, 0.0f }
}};

// LoA's pos[] for 29586: where each Gormali Stalker waits up in the trees, and where it lands on the path, about 50
// yards short of Shao. The ambush starts within GORMALI_AMBUSH_RANGE of the middle of the two landing spots.
std::array<std::pair<Position, Position>, 2> const GormaliAmbush =
{{
    { { 169.715f, -1470.011f, 107.864f, 0.8308f }, { 217.769f, -1460.120f, 81.6439f, 0.4533f } },
    { { 175.699f, -1476.424f, 107.567f, 0.5414f }, { 217.361f, -1469.312f, 82.2334f, 0.1932f } }
}};
Position const GormaliAmbushCenter      = { 217.565f, -1464.716f, 81.939f, 0.0f };

// 29637: one wave of Myang's every 15 seconds, by the aura's tick (a second each), and where the waves leave the pit.
struct RumpusWave
{
    uint32 tick;
    uint8 combatants;
    uint8 brutes;
};

std::array<RumpusWave, 8> const RumpusWaves =
{{
    { 0, 2, 0 }, { 15, 4, 0 }, { 30, 1, 1 }, { 45, 8, 0 }, { 60, 8, 0 }, { 75, 8, 0 }, { 90, 0, 1 }, { 105, 10, 0 }
}};
Position const RumpusEndPoint           = { 2576.164f, -1239.395f, 377.749f, 1.611f };

// Emperor's Omen, a few yards in front of Foreman Mann (56346) and facing the foreman, beside the crate; z is the
// terrain's plus a little.
Position const EmperorsOmenArrival      = { 2388.3f, -2100.6f, 231.4f, 5.60f };

// LoA's points for 31152: the road below Cho's camp, the trail up to the Circle of Stone, and the stone itself.
Position const PeeringRoadPoint         = { 2056.32f, -710.23f, 354.46f, 0.0f };
Position const PeeringStonePoint        = { 2137.39f, -561.47f, 391.45f, 0.0f };
Position const PeeringCenterPoint       = { 2137.19f, -572.76f, 391.45f, 0.0f };
std::array<Position, 12> const PeeringTrail =
{{
    { 2045.17f, -720.93f, 353.33f, 0.0f },
    { 2030.78f, -742.55f, 346.36f, 0.0f },
    { 2049.20f, -750.36f, 350.19f, 0.0f },
    { 2074.65f, -753.58f, 357.92f, 0.0f },
    { 2102.10f, -741.96f, 364.83f, 0.0f },
    { 2120.04f, -728.94f, 364.63f, 0.0f },
    { 2135.04f, -695.76f, 363.00f, 0.0f },
    { 2151.62f, -675.04f, 364.75f, 0.0f },
    { 2177.04f, -660.55f, 368.26f, 0.0f },
    { 2182.10f, -642.13f, 371.53f, 0.0f },
    { 2162.28f, -608.32f, 385.98f, 0.0f },
    { 2146.39f, -582.56f, 391.44f, 0.0f }
}};

static std::list<Player*> GetPlayersInRange(WorldObject* source, float range)
{
    std::list<Player*> players;
    Acore::AnyPlayerInObjectRangeCheck checker(source, range);
    Acore::PlayerListSearcher<Acore::AnyPlayerInObjectRangeCheck> searcher(source, players, checker);
    Cell::VisitObjects(source, searcher, range);
    return players;
}

// 54763 Nectarbreeze Farmer - 29579 Rally the Survivors (54872 x5).
// Gossip only: no GetAI, so the creature keeps the SmartAI the import gives it.
class npc_nectarbreeze_farmer : public CreatureScript
{
public:
    npc_nectarbreeze_farmer() : CreatureScript("npc_nectarbreeze_farmer") { }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        player->PrepareGossipMenu(creature, creature->GetGossipMenuId(), true);

        if (player->GetQuestStatus(QUEST_RALLY_THE_SURVIVORS) == QUEST_STATUS_INCOMPLETE)
            AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Get to Hanae's house. It's safe there.", GOSSIP_SENDER_MAIN,
                GOSSIP_ACTION_INFO_DEF + 1);

        player->SendPreparedGossip(creature);
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 sender, uint32 action) override
    {
        if (sender != GOSSIP_SENDER_MAIN || action != GOSSIP_ACTION_INFO_DEF + 1)
            return false;

        CloseGossipMenuFor(player);

        // A second player can still have the menu open while the farmer leaves.
        if (player->GetQuestStatus(QUEST_RALLY_THE_SURVIVORS) != QUEST_STATUS_INCOMPLETE || !creature->IsGossip())
            return true;

        // DC: LoA cast 102469 for this credit; that spell is not in our Spell.dbc.
        player->KilledMonsterCredit(NPC_RALLY_SURVIVOR_CREDIT);
        SayIfText(creature, SAY_FARMER_THANKS, player);
        creature->RemoveNpcFlag(UNIT_NPC_FLAG_GOSSIP);
        creature->DespawnOrUnsummon(2s);
        return true;
    }
};

// 59058 Pearlkeeper Fujin, 56693 Ot-Temmdo, 56690 Instructor Sharpfin, 54960 Elder Lusshan -
// 29883 The Pearlfin Situation. Each of the four is an objective of its own; talking to it credits its own entry.
//
// Elder Lusshan also holds the waterspeaking ceremony of 29894 Spirits of the Water (56398 Elder Lusshan, 54894
// Rassharom). DC: no source scripts that quest. On MoP 105938 summoned Elder Lusshan-Om (56398) for the ceremony and
// Rassharom rose from the water; 105938 is not in our Spell.dbc, so Elder Lusshan holds the ceremony with a word from
// the player (56398) and only that player sees Rassharom come (npc_jade_forest_rassharom gives 54894).
class npc_the_pearlfin_situation_q : public CreatureScript
{
public:
    npc_the_pearlfin_situation_q() : CreatureScript("npc_the_pearlfin_situation_q") { }

    static char const* GossipLine(uint32 entry)
    {
        switch (entry)
        {
            case NPC_PEARLKEEPER_FUJIN:
                return "Please allow us a chance to prove our friendship. We wish you no harm";
            case NPC_OT_TEMMDO:
                return "What are you doing?";
            case NPC_INSTRUCTOR_SHARPFIN:
                return "My friends and I come with peaceful intentions.";
            case NPC_ELDER_LUSSHAN:
                return "I come from the Alliance. We wish to be allies, not enemies.";
            default:
                return nullptr;
        }
    }

    static bool NeedsCeremony(Player* player)
    {
        return player->GetQuestStatus(QUEST_SPIRITS_OF_THE_WATER) == QUEST_STATUS_INCOMPLETE
            && (!player->GetReqKillOrCastCurrentCount(QUEST_SPIRITS_OF_THE_WATER, NPC_ELDER_LUSSHAN_CEREMONY)
                || !player->GetReqKillOrCastCurrentCount(QUEST_SPIRITS_OF_THE_WATER, NPC_RASSHAROM));
    }

    // A player who walked off before Rassharom finished can ask for the ceremony again.
    static void HoldCeremony(Player* player, Creature* lusshan)
    {
        if (!player->GetReqKillOrCastCurrentCount(QUEST_SPIRITS_OF_THE_WATER, NPC_ELDER_LUSSHAN_CEREMONY))
            player->KilledMonsterCredit(NPC_ELDER_LUSSHAN_CEREMONY);

        if (!HasOwnSummonNear(player, NPC_RASSHAROM, RASSHAROM_WITNESS_RANGE))
            player->SummonCreature(NPC_RASSHAROM, lusshan->GetNearPosition(RASSHAROM_DISTANCE, 0.0f),
                TEMPSUMMON_TIMED_DESPAWN, RASSHAROM_DESPAWN_MS, 0, nullptr, true);
    }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        // PrepareGossipMenu brings the quest list and the default vendor option (Ot-Temmdo) that LoA rebuilt by hand.
        player->PrepareGossipMenu(creature, creature->GetGossipMenuId(), true);

        // DC: LoA kept offering the line after the objective was done.
        char const* line = GossipLine(creature->GetEntry());
        if (line && player->GetQuestStatus(QUEST_THE_PEARLFIN_SITUATION) == QUEST_STATUS_INCOMPLETE
            && !player->GetReqKillOrCastCurrentCount(QUEST_THE_PEARLFIN_SITUATION, creature->GetEntry()))
            AddGossipItemFor(player, GOSSIP_ICON_CHAT, line, GOSSIP_SENDER_MAIN, ACTION_PEARLFIN_SITUATION);

        if (creature->GetEntry() == NPC_ELDER_LUSSHAN && NeedsCeremony(player))
            AddGossipItemFor(player, GOSSIP_ICON_CHAT, "The instruments are here. Please begin the ceremony.",
                GOSSIP_SENDER_MAIN, ACTION_SPIRITS_OF_THE_WATER);

        // Pearlkeeper Fujin is a questgiver without the gossip flag: SendPreparedGossip would show it the quest list
        // and drop the option whenever Fujin has a quest to offer.
        SendGossipMenuWithQuests(player, creature);
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 sender, uint32 action) override
    {
        if (sender != GOSSIP_SENDER_MAIN
            || (action != ACTION_PEARLFIN_SITUATION && action != ACTION_SPIRITS_OF_THE_WATER))
            return false;

        CloseGossipMenuFor(player);

        if (action == ACTION_SPIRITS_OF_THE_WATER)
        {
            if (creature->GetEntry() == NPC_ELDER_LUSSHAN && NeedsCeremony(player))
                HoldCeremony(player, creature);
            return true;
        }

        if (player->GetQuestStatus(QUEST_THE_PEARLFIN_SITUATION) != QUEST_STATUS_INCOMPLETE)
            return true;

        // Only Elder Lusshan has a line in the dump; the other three stay silent instead of logging a missing text.
        SayIfText(creature, SAY_PEARLFIN_REPLY, player);
        player->KilledMonsterCredit(creature->GetEntry());
        return true;
    }
};

struct PilotWound
{
    uint32 entry;
    uint32 spellId;
    uint32 healthPct;   // the wound spell's EffectBasePoints_1, which LoA read back from the aura
};

std::array<PilotWound, 4> const PilotWounds =
{{
    { NPC_WOUNDED_PILOT,            SPELL_WOUNDED,            75 },
    { NPC_TERRIBLY_WOUNDED_PILOT,   SPELL_TERRIBLY_WOUNDED,   50 },
    { NPC_CRITICALLY_WOUNDED_PILOT, SPELL_CRITICALLY_WOUNDED, 25 },
    { NPC_MORTALLY_WOUNDED_PILOT,   SPELL_MORTALLY_WOUNDED,   1  }
}};

// 61492 Wounded Pilot, 66564 Terribly Wounded Pilot, 66565 Critically Wounded Pilot, 66567 Mortally Wounded Pilot -
// 29552 Critical Condition (54929 x6). A player on the quest heals the pilot to full, with any heal or with the
// imported 131845 First Aid spellclick.
struct npc_wounded_pilot : public ScriptedAI
{
    npc_wounded_pilot(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        scheduler.CancelAll();
        _rescued = false;

        me->SetReactState(REACT_PASSIVE);
        // The template has RegenHealth 0; a pilot that heals itself to full can no longer be rescued.
        me->SetRegeneratingHealth(false);
        me->SetUnitFlag2(UNIT_FLAG2_FEIGN_DEATH);
        me->SetNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);

        // DC: LoA also applied 119550 (healing tracker) and 130865 (permanent feign death), which are not in our
        // Spell.dbc; the template's unit_flags2 already gives the feign death look. LoA then bled the pilot to death
        // 20-60 s after it spawned (respawn 1 s), so a rescue in progress could die under the healer; the wound now
        // stays where it is until someone heals it.
        auto const wound = std::find_if(PilotWounds.begin(), PilotWounds.end(), [this](PilotWound const& w)
        {
            return w.entry == me->GetEntry();
        });
        if (wound == PilotWounds.end())
            return;

        DoCastSelf(wound->spellId, true);
        me->SetHealth(me->CountPctFromMaxHealth(wound->healthPct));
    }

    void HealReceived(Unit* healer, uint32& heal) override
    {
        if (_rescued)
            return;

        Player* player = healer ? healer->GetCharmerOrOwnerPlayerOrPlayerItself() : nullptr;
        if (!player || player->GetQuestStatus(QUEST_CRITICAL_CONDITION) != QUEST_STATUS_INCOMPLETE)
        {
            // DC: LoA only stopped heals from players off the quest; a heal from an NPC filled the pilot up and left
            // it lying there at full health with nothing left to do.
            heal = 0;
            return;
        }

        // DC: LoA's HealthAbovePctHealed(100, heal) wants more than full health, so a heal that landed exactly on
        // full gave no credit.
        if (uint64(me->GetHealth()) + heal < me->GetMaxHealth())
            return;

        _rescued = true;
        player->KilledMonsterCredit(NPC_CPR_CREDIT);

        // We are inside the heal, often a First Aid tick on this very pilot, so the aura clean-up waits for the next
        // AI update instead of removing the aura that is ticking.
        ObjectGuid const playerGuid = player->GetGUID();
        scheduler.Schedule(0ms, [this, playerGuid](TaskContext /*context*/)
        {
            me->RemoveAllAuras();
            me->RemoveUnitFlag2(UNIT_FLAG2_FEIGN_DEATH);
            me->RemoveUnitFlag(UNIT_FLAG_STUNNED);
            me->RemoveNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
            me->SetStandState(UNIT_STAND_STATE_STAND);
            SayIfText(me, SAY_PILOT_THANKS, ObjectAccessor::GetPlayer(*me, playerGuid));
        });
        scheduler.Schedule(5s, [this](TaskContext /*context*/)
        {
            me->GetMotionMaster()->MovePoint(POINT_PILOT_LEAVE, me->GetRandomNearPosition(15.0f));
        });
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == POINT_PILOT_LEAVE)
            me->DespawnOrUnsummon(3s);
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }

private:
    bool _rescued = false;
};

// 65743 General Purpose Bunny (Gigantic AOI) (DLA) - 29745 The Sprites' Plight. A player on the quest who comes within
// 40 yards of one of the six bunnies in the mogu ruins gets 55471 Mogu Ruins Discovery Kill Credit.
struct npc_plight_general_bunny : public ScriptedAI
{
    npc_plight_general_bunny(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        scheduler.CancelAll();
        scheduler.Schedule(1s, [this](TaskContext context)
        {
            for (Player* player : GetPlayersInRange(me, PLIGHT_DISCOVERY_RANGE))
                if (player->GetQuestStatus(QUEST_THE_SPRITES_PLIGHT) == QUEST_STATUS_INCOMPLETE
                    && !player->GetReqKillOrCastCurrentCount(QUEST_THE_SPRITES_PLIGHT, NPC_MOGU_RUINS_CREDIT))
                    player->KilledMonsterCredit(NPC_MOGU_RUINS_CREDIT);

            context.Repeat(1500ms);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }
};

// 55086 Boiling Cauldron - 29628 A Strong Back. The Boiling Cauldron goober (209551) casts 102879, which summons this
// cauldron and gives the 55086 objective through its kill credit effect. The cauldron follows the player back to
// Groundskeeper Wu, which gives 55105 Cauldron Returned Credit.
//
// DC: LoA gave that credit from area trigger 6982 (AreaTrigger_at_groundkeepers_wu). Map 870 has no 3.3.5 area
// triggers, so the cauldron checks the distance to Wu itself. LoA also put 102878 (boiling visual) and 102881
// (the rope to the player) on it; neither spell is in our Spell.dbc.
struct npc_jade_forest_boiling_cauldron : public ScriptedAI
{
    npc_jade_forest_boiling_cauldron(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(WorldObject* summoner) override
    {
        Player* player = summoner ? summoner->ToPlayer() : nullptr;
        if (!player)
        {
            me->DespawnOrUnsummon();
            return;
        }

        _playerGuid = player->GetGUID();
        me->SetReactState(REACT_PASSIVE);
        me->GetMotionMaster()->MoveFollow(player, CAULDRON_FOLLOW_DISTANCE, float(M_PI));

        scheduler.Schedule(1s, [this](TaskContext context)
        {
            if (!CheckDelivery())
                context.Repeat(1s);
        });
    }

    // True once the cauldron is finished with, delivered or abandoned.
    bool CheckDelivery()
    {
        Player* player = ObjectAccessor::GetPlayer(*me, _playerGuid);
        if (!player || player->GetQuestStatus(QUEST_A_STRONG_BACK) != QUEST_STATUS_INCOMPLETE
            || !me->IsWithinDistInMap(player, CAULDRON_LEASH_RANGE))
        {
            me->DespawnOrUnsummon();
            return true;
        }

        if (!player->IsAlive())
            return false;

        // An evade sends a creature home, which here is the goober it came from.
        if (!me->IsInCombat() && me->GetMotionMaster()->GetCurrentMovementGeneratorType() != FOLLOW_MOTION_TYPE)
            me->GetMotionMaster()->MoveFollow(player, CAULDRON_FOLLOW_DISTANCE, float(M_PI));

        Creature* wu = player->FindNearestCreature(NPC_GROUNDSKEEPER_WU, CAULDRON_DELIVERY_RANGE);
        if (!wu)
            return false;

        player->KilledMonsterCredit(NPC_CAULDRON_RETURNED_CREDIT);
        SayIfText(wu, SAY_WU_THANKS, player);
        me->DespawnOrUnsummon(1s);
        return true;
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }

private:
    ObjectGuid _playerGuid;
};

// 102879 Summon Boiling Cauldron - one cauldron per player.
// DC: LoA refused the cast while the 102881 rope aura was up. That spell is not in our Spell.dbc, so look for a
// cauldron this player already summoned.
class spell_summon_boiling_cauldron : public SpellScript
{
    PrepareSpellScript(spell_summon_boiling_cauldron);

    SpellCastResult CheckCast()
    {
        Unit* caster = GetCaster();
        if (!caster)
            return SPELL_CAST_OK;

        std::list<Creature*> cauldrons;
        caster->GetCreatureListWithEntryInGrid(cauldrons, NPC_BOILING_CAULDRON, CAULDRON_LEASH_RANGE);
        for (Creature* cauldron : cauldrons)
        {
            TempSummon const* summon = cauldron->ToTempSummon();
            if (summon && cauldron->IsAlive() && summon->GetSummonerGUID() == caster->GetGUID())
                return SPELL_FAILED_ALREADY_HAVE_SUMMON;
        }

        return SPELL_CAST_OK;
    }

    void Register() override
    {
        OnCheckCast += SpellCheckCastFn(spell_summon_boiling_cauldron::CheckCast);
    }
};

static bool NeedsSplinteredPathCredit(Player* player)
{
    return player->GetQuestStatus(QUEST_THE_SPLINTERED_PATH) == QUEST_STATUS_INCOMPLETE
        && !player->GetReqKillOrCastCurrentCount(QUEST_THE_SPLINTERED_PATH, NPC_MOGU_CAMP_CREDIT);
}

// 55009 Shao the Defiant, the quest's ender - 29586 The Splintered Path (54999 Mogu Camp Kill Credit).
// DC binding: LoA gave the credit from area trigger 6976 (AreaTrigger_q29586). Map 870 has no 3.3.5 area triggers, so
// Shao, who hides at the edge of the camp, does the trigger's work. A player on the quest who reaches the landing
// spots on the path, about 50 yards short of Shao, is jumped by two Gormali Stalkers (55084) from the trees; four
// seconds later Shao calls out and the credit comes, as in LoA. A player who comes within 30 yards of Shao without
// that, or while 55084 is not imported, gets the call and the credit there.
struct npc_jade_forest_shao_the_defiant : public ScriptedAI
{
    npc_jade_forest_shao_the_defiant(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        scheduler.CancelAll();
        _ambushedPlayers.clear();
    }

    void MoveInLineOfSight(Unit* who) override
    {
        ScriptedAI::MoveInLineOfSight(who);

        // MoveInLineOfSight runs on every move: once the objective is done, stay quiet.
        Player* player = who->ToPlayer();
        if (!player || !player->IsAlive() || !NeedsSplinteredPathCredit(player))
            return;

        if (me->IsWithinDistInMap(player, SPLINTERED_PATH_RANGE))
            GiveCredit(player);
        else if (player->GetExactDist(&GormaliAmbushCenter) <= GORMALI_AMBUSH_RANGE)
            StartAmbush(player);
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
        ScriptedAI::UpdateAI(diff);
    }

private:
    void GiveCredit(Player* player)
    {
        player->KilledMonsterCredit(NPC_MOGU_CAMP_CREDIT);
        SayIfText(me, SAY_SHAO_OVER_HERE, player);
    }

    void StartAmbush(Player* player)
    {
        ObjectGuid const playerGuid = player->GetGUID();
        if (_ambushedPlayers.count(playerGuid) || !sObjectMgr->GetCreatureTemplate(NPC_GORMALI_STALKER))
            return;

        _ambushedPlayers.insert(playerGuid);

        GuidVector stalkers;
        for (auto const& [treePos, landingPos] : GormaliAmbush)
        {
            Creature* stalker = me->SummonCreature(NPC_GORMALI_STALKER, treePos, TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT,
                GORMALI_DESPAWN_MS);
            if (!stalker)
                continue;

            // Up in the trees nobody can target it; it fights from where it lands.
            stalker->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
            stalker->SetHomePosition(landingPos);
            stalkers.push_back(stalker->GetGUID());
        }

        if (stalkers.empty())
        {
            _ambushedPlayers.erase(playerGuid);
            return;
        }

        if (Creature* first = ObjectAccessor::GetCreature(*me, stalkers.front()))
            SayIfText(first, SAY_GORMALI_STALKER_AMBUSH, player);

        scheduler.Schedule(1s, [this, stalkers, playerGuid](TaskContext /*context*/)
        {
            Player* target = ObjectAccessor::GetPlayer(*me, playerGuid);
            for (ObjectGuid const& guid : stalkers)
            {
                Creature* stalker = ObjectAccessor::GetCreature(*me, guid);
                if (!stalker || !stalker->IsAlive())
                    continue;

                stalker->GetMotionMaster()->MoveJump(stalker->GetHomePosition(), GORMALI_JUMP_SPEED,
                    GORMALI_JUMP_SPEED);
                stalker->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
                if (target && target->IsAlive() && stalker->IsAIEnabled)
                    stalker->AI()->AttackStart(target);
            }
        });

        scheduler.Schedule(3s, [this, stalkers](TaskContext /*context*/)
        {
            Creature* first = ObjectAccessor::GetCreature(*me, stalkers.front());
            if (first && first->IsAlive())
                SayIfText(first, SAY_GORMALI_STALKER_STRAGGLER);
        });

        scheduler.Schedule(4s, [this, playerGuid](TaskContext /*context*/)
        {
            Player* target = ObjectAccessor::GetPlayer(*me, playerGuid);
            if (target && target->IsAlive() && NeedsSplinteredPathCredit(target))
                GiveCredit(target);
        });

        // A player who died before the credit may meet the next ambush once these stalkers are gone.
        scheduler.Schedule(15s, [this, playerGuid](TaskContext /*context*/)
        {
            _ambushedPlayers.erase(playerGuid);
        });
    }

    GuidUnorderedSet _ambushedPlayers;
};

// 102953 In the Rumpus - 29637 The Rumpus. The quest's Monastery Fireworks (73369) cast it: two minutes of a periodic
// dummy aura, one tick a second. A player who lasts the two minutes near Instructor Myang gets the 54918 objective.
// Myang sends a wave of Rumpus Combatants (55139) and Rumpus Brutes (55151) at the player every 15 seconds, on LoA's
// schedule (RumpusWaves); npc_rumpus_spawn makes them yield instead of dying. When the two minutes are up they bow
// and leave the pit; if the player dies or the aura ends early, they vanish.
//
// DC: LoA ran the waves on Myang's event list and, at the end, took every combatant within 100 yards of Myang, so two
// players in the pit ended each other's waves; here each aura keeps its own player's. While the two creatures are
// not imported, only Myang's calls and the survival remain. The credit also needs Myang within 100 yards at the end,
// as LoA needed Myang at the start.
class spell_q29637 : public AuraScript
{
    PrepareAuraScript(spell_q29637);

    static Creature* FindMyang(Unit* target)
    {
        return target->FindNearestCreature(NPC_INSTRUCTOR_MYANG, MYANG_RANGE);
    }

    void SpawnWave(Player* player, uint32 tick)
    {
        auto const wave = std::find_if(RumpusWaves.begin(), RumpusWaves.end(),
            [tick](RumpusWave const& w) { return w.tick == tick; });
        if (wave == RumpusWaves.end() || !player->IsAlive())
            return;

        Creature* myang = FindMyang(player);
        if (!myang)
            return;

        for (uint8 i = 0; i < wave->combatants + wave->brutes; ++i)
        {
            uint32 const entry = i < wave->combatants ? NPC_RUMPUS_COMBATANT : NPC_RUMPUS_BRUTE;
            if (!sObjectMgr->GetCreatureTemplate(entry))
                continue;

            Creature* spawn = myang->SummonCreature(entry, player->GetRandomNearPosition(RUMPUS_SPAWN_RADIUS),
                TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, RUMPUS_SPAWN_DESPAWN_MS);
            if (!spawn)
                continue;

            // LoA's workaround: the template's faction is friendly to players, so a spawn fights as a monster until it
            // yields and takes its own faction back.
            spawn->SetFaction(FACTION_MONSTER);
            if (spawn->IsAIEnabled)
                spawn->AI()->AttackStart(player);
            _spawns.push_back(spawn->GetGUID());
        }
    }

    void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Player* player = GetTarget()->ToPlayer();
        if (!player || player->GetQuestStatus(QUEST_THE_RUMPUS) != QUEST_STATUS_INCOMPLETE)
            return;

        if (Creature* myang = FindMyang(player))
        {
            SayIfText(myang, SAY_MYANG_ENTER_ARENA, player);
            SayIfText(myang, SAY_MYANG_RUMPUS_START, nullptr, 5s);
        }

        SpawnWave(player, 0);
    }

    void HandlePeriodic(AuraEffect const* aurEff)
    {
        Player* player = GetTarget()->ToPlayer();
        if (!player || player->GetQuestStatus(QUEST_THE_RUMPUS) != QUEST_STATUS_INCOMPLETE)
            return;

        uint32 const tick = aurEff->GetTickNumber();
        SpawnWave(player, tick);

        if (tick != RUMPUS_TICK_HALFWAY && tick != RUMPUS_TICK_NEARLY_DONE)
            return;

        if (Creature* myang = FindMyang(player))
            SayIfText(myang, tick == RUMPUS_TICK_HALFWAY ? SAY_MYANG_HALFWAY : SAY_MYANG_NEARLY_DONE, player);
    }

    // At the end of the two minutes the waves yield; death and cancelling end the aura early, with another remove
    // mode, and the waves vanish.
    void EndWaves(bool expired)
    {
        Unit* target = GetTarget();
        for (ObjectGuid const& guid : _spawns)
        {
            Creature* spawn = ObjectAccessor::GetCreature(*target, guid);
            if (!spawn || !spawn->IsAlive())
                continue;

            if (expired && spawn->IsAIEnabled)
                spawn->AI()->DoAction(ACTION_RUMPUS_YIELD);
            else
                spawn->DespawnOrUnsummon();
        }

        _spawns.clear();
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        bool const expired = GetTargetApplication()->GetRemoveMode() == AURA_REMOVE_BY_EXPIRE;
        EndWaves(expired);
        if (!expired)
            return;

        Player* player = GetTarget()->ToPlayer();
        if (!player || !player->IsAlive() || player->GetQuestStatus(QUEST_THE_RUMPUS) != QUEST_STATUS_INCOMPLETE)
            return;

        Creature* myang = FindMyang(player);
        if (!myang)
            return;

        player->KilledMonsterCredit(NPC_INSTRUCTOR_MYANG);
        SayIfText(myang, SAY_MYANG_VICTOR, player);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_q29637::HandleApply, EFFECT_1, SPELL_AURA_PERIODIC_DUMMY,
            AURA_EFFECT_HANDLE_REAL);
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_q29637::HandlePeriodic, EFFECT_1, SPELL_AURA_PERIODIC_DUMMY);
        AfterEffectRemove += AuraEffectRemoveFn(spell_q29637::HandleRemove, EFFECT_1, SPELL_AURA_PERIODIC_DUMMY,
            AURA_EFFECT_HANDLE_REAL);
    }

    GuidVector _spawns;
};

// 55139 Rumpus Combatant, 55151 Rumpus Brute - 29637 The Rumpus: Myang's waves (spell_q29637). A blow that would kill
// a spawn makes it yield instead: it takes its own faction back, which is friendly to players, bows, and walks out of
// the pit. The aura's end makes the rest yield the same way.
struct npc_rumpus_spawn : public ScriptedAI
{
    npc_rumpus_spawn(Creature* creature) : ScriptedAI(creature) { }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/,
        SpellSchoolMask /*schoolMask*/) override
    {
        if (!_yielded && damage < me->GetHealth())
            return;

        damage = 0;
        YieldFight();
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_RUMPUS_YIELD)
            YieldFight();
    }

    void MovementInform(uint32 type, uint32 pointId) override
    {
        if (type == POINT_MOTION_TYPE && pointId == POINT_RUMPUS_LEAVE)
            me->DespawnOrUnsummon(3s);
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);

        if (_yielded || !UpdateVictim())
            return;

        DoMeleeAttackIfReady();
    }

private:
    void YieldFight()
    {
        if (_yielded)
            return;

        _yielded = true;
        me->SetFaction(me->GetCreatureTemplate()->faction);
        me->SetReactState(REACT_PASSIVE);
        me->CombatStop(true);
        me->HandleEmoteCommand(EMOTE_ONESHOT_BOW);

        scheduler.Schedule(3s, [this](TaskContext /*context*/)
        {
            me->GetMotionMaster()->MovePoint(POINT_RUMPUS_LEAVE, RumpusEndPoint);
        });
    }

    bool _yielded = false;
};

// 123246 Cho's Teapot MASTER - 31121 Stay a While, and Listen (63114). Cast on the player by Cho's Teapot (212900).
// DC: LoA cast 123312 here, a 5.x scene of Cho's story that moved the player to phase 2 and gave the credit when it
// ended. 3.3.5 cannot play scenes, so the teapot gives the credit itself and no phase change is needed.
class spell_cho_teapot_master : public AuraScript
{
    PrepareAuraScript(spell_cho_teapot_master);

    void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Player* player = GetTarget()->ToPlayer();
        if (player && player->GetQuestStatus(QUEST_STAY_A_WHILE_AND_LISTEN) == QUEST_STATUS_INCOMPLETE)
            player->KilledMonsterCredit(NPC_STAY_A_WHILE_CREDIT);
    }

    void Register() override
    {
        OnEffectApply += AuraEffectApplyFn(spell_cho_teapot_master::HandleApply, EFFECT_0, SPELL_AURA_DUMMY,
            AURA_EFFECT_HANDLE_REAL);
    }
};

struct CairnOfBone
{
    uint32 spellId;
    uint32 credit;
    uint8 choLine;
};

std::array<CairnOfBone, 3> const CairnsOfBone =
{{
    { SPELL_MONOLITH_01_MASTER, NPC_CAIRN_OF_BONE_CREDIT_1, SAY_CHO_MONOLITH_1 },
    { SPELL_MONOLITH_02_MASTER, NPC_CAIRN_OF_BONE_CREDIT_2, SAY_CHO_MONOLITH_2 },
    { SPELL_MONOLITH_03_MASTER, NPC_CAIRN_OF_BONE_CREDIT_3, SAY_CHO_MONOLITH_3 }
}};

// 123589 Monolith 01 Master, 123544 Monolith 02 Master, 123590 Monolith 03 Master - 31134 If These Stones Could Speak
// (63235, 63236, 63237). Cast on the player by the three Stone Monoliths (212926, 212925, 212924).
class spell_jade_forest_lorewalker_cho_monolith : public SpellScript
{
    PrepareSpellScript(spell_jade_forest_lorewalker_cho_monolith);

    void HandleScript(SpellEffIndex /*effIndex*/)
    {
        Player* player = GetCaster() ? GetCaster()->ToPlayer() : nullptr;
        if (!player || player->GetQuestStatus(QUEST_IF_THESE_STONES_COULD_SPEAK) != QUEST_STATUS_INCOMPLETE)
            return;

        // DC: LoA used the lookup without checking it, so the script on any other spell read past the end of its map.
        uint32 const spellId = GetSpellInfo()->Id;
        auto const cairn = std::find_if(CairnsOfBone.begin(), CairnsOfBone.end(), [spellId](CairnOfBone const& c)
        {
            return c.spellId == spellId;
        });
        if (cairn == CairnsOfBone.end())
            return;

        // DC: LoA had Cho read the stone again on every click, and gave no credit at all when Cho was not within
        // 100 yards. The credit is the player's; Cho only comments.
        if (player->GetReqKillOrCastCurrentCount(QUEST_IF_THESE_STONES_COULD_SPEAK, cairn->credit))
            return;

        player->KilledMonsterCredit(cairn->credit);
        if (Creature* cho = player->FindNearestCreature(NPC_LOREWALKER_CHO_STONES, CHO_RANGE))
            SayIfText(cho, cairn->choLine, player);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_jade_forest_lorewalker_cho_monolith::HandleScript, EFFECT_0,
            SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 54894 Rassharom - 29894 Spirits of the Water (54894). Elder Lusshan's ceremony calls it for one player (see
// npc_the_pearlfin_situation_q); the player who stays to watch it rise gets the credit.
struct npc_jade_forest_rassharom : public ScriptedAI
{
    npc_jade_forest_rassharom(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(WorldObject* summoner) override
    {
        Player* player = summoner ? summoner->ToPlayer() : nullptr;
        if (!player)
        {
            me->DespawnOrUnsummon();
            return;
        }

        _playerGuid = player->GetGUID();
        me->SetReactState(REACT_PASSIVE);
        me->SetImmuneToAll(true);
        me->SetFacingToObject(player);

        scheduler.Schedule(12s, [this](TaskContext /*context*/)
        {
            Player* witness = ObjectAccessor::GetPlayer(*me, _playerGuid);
            if (witness && witness->IsAlive() && me->IsWithinDistInMap(witness, RASSHAROM_WITNESS_RANGE)
                && witness->GetQuestStatus(QUEST_SPIRITS_OF_THE_WATER) == QUEST_STATUS_INCOMPLETE)
                witness->KilledMonsterCredit(NPC_RASSHAROM);

            me->DespawnOrUnsummon(2s);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }

private:
    ObjectGuid _playerGuid;
};

// 104737 Throw Spirit Bottle - 29753 Back to Nature (55462 Beast Spirit Kill Credit x8). The quest's Spirit Bottles
// (74808) throw it; each bottle that breaks in Tideview Thicket sets one beast spirit free.
// DC: no source has this credit. On MoP the bottle's 104740 summoned a Peaceful Spirit Beast (104732, 55787) or a
// Raging Beast Spirit (104736, 55790) that had to be subdued first. Neither summon spell is in our Spell.dbc and 55787
// is not imported, so the bottle gives the credit itself, and only in the thicket. The 21 Raging Beast Spirits that
// stand there stay the danger of the place.
class spell_jade_forest_throw_spirit_bottle : public SpellScript
{
    PrepareSpellScript(spell_jade_forest_throw_spirit_bottle);

    SpellCastResult CheckCast()
    {
        Unit* caster = GetCaster();
        if (caster && caster->GetAreaId() != AREA_TIDEVIEW_THICKET)
            return SPELL_FAILED_INCORRECT_AREA;

        return SPELL_CAST_OK;
    }

    void HandleLanding(SpellEffIndex /*effIndex*/)
    {
        Player* player = GetCaster() ? GetCaster()->ToPlayer() : nullptr;
        if (player && player->GetQuestStatus(QUEST_BACK_TO_NATURE) == QUEST_STATUS_INCOMPLETE)
            player->KilledMonsterCredit(NPC_BEAST_SPIRIT_CREDIT);
    }

    void Register() override
    {
        OnCheckCast += SpellCheckCastFn(spell_jade_forest_throw_spirit_bottle::CheckCast);
        OnEffectHit += SpellEffectFn(spell_jade_forest_throw_spirit_bottle::HandleLanding, EFFECT_0,
            SPELL_EFFECT_TRIGGER_MISSILE);
    }
};

// 105583 Mouthwatering Brew - 29889 Borrowed Brew (56260 Kill Credit: Borrowed Brew). The Mouthwatering Brew on the
// table at the Dreamer's Pavilion (goober 209847, usable while the quest is incomplete) makes the player cast it on
// themselves: a 21-second stun with a dummy and a script effect.
// DC: LoA's SpellScript of this name played scene 35 through 127894 and gave the credit when the scene ended or was
// skipped. 3.3.5 has no scenes and 127894 is not in our Spell.dbc, so the player sleeps the brew off in the stun and
// gets the credit when it wears off. Dying first gives none; the brew can be tasted again.
class spell_jade_forest_mouthwatering_brew_launcher : public AuraScript
{
    PrepareAuraScript(spell_jade_forest_mouthwatering_brew_launcher);

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_EXPIRE)
            return;

        Player* player = GetTarget()->ToPlayer();
        if (player && player->IsAlive() && player->GetQuestStatus(QUEST_BORROWED_BREW) == QUEST_STATUS_INCOMPLETE)
            player->KilledMonsterCredit(NPC_BORROWED_BREW_CREDIT);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_jade_forest_mouthwatering_brew_launcher::HandleRemove, EFFECT_0,
            SPELL_AURA_MOD_STUN, AURA_EFFECT_HANDLE_REAL);
    }
};

// 56434 Anduin Wrynn - 29901 Anduin's Decision (56485). On the hill above the Den of Sorrow the player tells Anduin
// it is time to go home, and Anduin decides otherwise.
// DC: LoA's questgiver cast 106176 Summon Anduin; the Anduin it summoned gave the credit, called in Sully and Kearlen
// (106179, 106180), held Sully with a mind control (106185) and left with the Whitepaws (106177, 106178). None of those
// spells is in our Spell.dbc and 56486, 56487, 56488 and 54620 are not imported, so the gossip gives the credit itself
// and summons the Anduin who refuses (56485) for this player only. Sully's scene is left out.
class npc_prince_anduin_decision_questgiver : public CreatureScript
{
public:
    npc_prince_anduin_decision_questgiver() : CreatureScript("npc_prince_anduin_decision_questgiver") { }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        player->PrepareGossipMenu(creature, creature->GetGossipMenuId(), true);

        // The Anduin at the foot of the Den of Sorrow (z 47) is the one still waiting to be rescued.
        if (player->GetQuestStatus(QUEST_ANDUINS_DECISION) == QUEST_STATUS_INCOMPLETE
            && creature->GetPositionZ() >= ANDUIN_HILL_MIN_Z)
            AddGossipItemFor(player, GOSSIP_ICON_CHAT, "It is time to go home, Prince Anduin.", GOSSIP_SENDER_MAIN,
                ACTION_ANDUINS_DECISION);

        // Anduin is a questgiver without the gossip flag.
        SendGossipMenuWithQuests(player, creature);
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* /*creature*/, uint32 sender, uint32 action) override
    {
        if (sender != GOSSIP_SENDER_MAIN || action != ACTION_ANDUINS_DECISION)
            return false;

        CloseGossipMenuFor(player);

        if (player->GetQuestStatus(QUEST_ANDUINS_DECISION) != QUEST_STATUS_INCOMPLETE)
            return true;

        player->KilledMonsterCredit(NPC_ANDUIN_DECISION);

        // Anduin answers from the head of the path down the hill, facing the player. The questgiver stays where it is
        // for everybody else.
        Position pos = AnduinLeavePath.front();
        pos.SetOrientation(pos.GetAngle(player));
        if (!HasOwnSummonNear(player, NPC_ANDUIN_DECISION, ANDUIN_SEARCH_RANGE))
            player->SummonCreature(NPC_ANDUIN_DECISION, pos, TEMPSUMMON_TIMED_DESPAWN, ANDUIN_DESPAWN_MS, 0, nullptr,
                true);
        return true;
    }
};

// 56485 Anduin Wrynn - 29901 Anduin's Decision. The Anduin summoned for one player says no and walks off down the
// hill. The decorative 56485 at Pearlfin Village runs this AI too and does nothing with it.
struct npc_prince_anduin_decision : public ScriptedAI
{
    npc_prince_anduin_decision(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(WorldObject* summoner) override
    {
        Player* player = summoner ? summoner->ToPlayer() : nullptr;
        if (!player)
            return;

        _playerGuid = player->GetGUID();
        me->SetReactState(REACT_PASSIVE);
        me->SetImmuneToAll(true);

        // LoA's timing, less Sully's arrival and the mind control between the second line and the third.
        scheduler.Schedule(1s, [this](TaskContext /*context*/)
        {
            SayToPlayer(SAY_ANDUIN_CANNOT_GO_BACK);
        });
        scheduler.Schedule(4800ms, [this](TaskContext /*context*/)
        {
            SayToPlayer(SAY_ANDUIN_THE_VALE);
        });
        scheduler.Schedule(10800ms, [this](TaskContext /*context*/)
        {
            SayToPlayer(SAY_ANDUIN_I_WONT);
        });
        scheduler.Schedule(14800ms, [this](TaskContext /*context*/)
        {
            SayToPlayer(SAY_ANDUIN_LETS_GO);
        });
        scheduler.Schedule(16600ms, [this](TaskContext /*context*/)
        {
            Movement::PointsArray path;
            path.emplace_back(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ());
            for (std::size_t i = 1; i < AnduinLeavePath.size(); ++i)
                path.emplace_back(AnduinLeavePath[i].GetPositionX(), AnduinLeavePath[i].GetPositionY(),
                    AnduinLeavePath[i].GetPositionZ());

            me->GetMotionMaster()->MovePointByPath(POINT_ANDUIN_LEAVE, path, FORCED_MOVEMENT_WALK);
        });
    }

    void SayToPlayer(uint8 group)
    {
        SayIfText(me, group, ObjectAccessor::GetPlayer(*me, _playerGuid));
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == POINT_ANDUIN_LEAVE)
            me->DespawnOrUnsummon(1s);
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }

private:
    ObjectGuid _playerGuid;
};

// 56467 Hao Mann - 29930 What's Mined Is Yours (56508 Jade Cart). Hao pulls the cart, and the player on it, back to
// Emperor's Omen, where Foreman Mann takes the quest in.
// DC: no source scripts this quest. On MoP the player rode the Jade Cart (56508), a vehicle, down the road; the cart is
// not spawned and 3.3.5 has no such vehicle here, so a word to Hao boards it: the credit, and the ride is a jump to
// Emperor's Omen.
class npc_jade_forest_hao_mann : public CreatureScript
{
public:
    npc_jade_forest_hao_mann() : CreatureScript("npc_jade_forest_hao_mann") { }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        player->PrepareGossipMenu(creature, creature->GetGossipMenuId(), true);

        if (player->GetQuestStatus(QUEST_WHATS_MINED_IS_YOURS) == QUEST_STATUS_INCOMPLETE)
            AddGossipItemFor(player, GOSSIP_ICON_TAXI, "I'm on the cart. Take us back to Emperor's Omen.",
                GOSSIP_SENDER_MAIN, ACTION_WHATS_MINED_IS_YOURS);

        // Hao is a questgiver without the gossip flag.
        SendGossipMenuWithQuests(player, creature);
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* /*creature*/, uint32 sender, uint32 action) override
    {
        if (sender != GOSSIP_SENDER_MAIN || action != ACTION_WHATS_MINED_IS_YOURS)
            return false;

        CloseGossipMenuFor(player);

        if (player->GetQuestStatus(QUEST_WHATS_MINED_IS_YOURS) != QUEST_STATUS_INCOMPLETE)
            return true;

        player->KilledMonsterCredit(NPC_JADE_CART);
        player->NearTeleportTo(EmperorsOmenArrival.GetPositionX(), EmperorsOmenArrival.GetPositionY(),
            EmperorsOmenArrival.GetPositionZ(), EmperorsOmenArrival.GetOrientation());
        return true;
    }
};

// 63217 Lorewalker Cho - 31152 Peering Into the Past (63305 Cho Escort Bunny). Taking the quest sends a Cho (63307) off
// to the Circle of Stone with the player, seen by that player only.
class npc_lorewalker_cho_stones_could_speak : public CreatureScript
{
public:
    npc_lorewalker_cho_stones_could_speak() : CreatureScript("npc_lorewalker_cho_stones_could_speak") { }

    bool OnQuestAccept(Player* player, Creature* creature, Quest const* quest) override
    {
        if (quest->GetQuestId() == QUEST_PEERING_INTO_THE_PAST
            && !HasOwnSummonNear(player, NPC_CHO_PEERING_INTO_THE_PAST, CHO_ESCORT_RANGE))
            player->SummonCreature(NPC_CHO_PEERING_INTO_THE_PAST, creature->GetPosition(), TEMPSUMMON_TIMED_DESPAWN,
                CHO_ESCORT_DESPAWN_MS, 0, nullptr, true);

        return false;
    }
};

// 63307 Lorewalker Cho - 31152 Peering Into the Past. The Cho summoned for one player walks down to the road, takes the
// trail up to the Circle of Stone, tells the story of the stone there and gives the credit at the end. The Cho who
// stands at the Circle of Stone and takes the quest in runs this AI too and does nothing with it.
//
// DC: LoA rode the trail on a Great Black Dragon Turtle (127295), which is not in our Spell.dbc; Cho runs it instead,
// at the turtle's 6.5 yards a second. LoA gave the credit wherever the player was by then, and its escort despawned
// after two minutes whatever had happened. The credit now needs the player within 100 yards at the end; otherwise, or
// when the escort has not finished within three minutes, the quest fails and can be taken again.
struct npc_lorewalker_cho_peering_into_past : public ScriptedAI
{
    npc_lorewalker_cho_peering_into_past(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(WorldObject* summoner) override
    {
        Player* player = summoner ? summoner->ToPlayer() : nullptr;
        if (!player)
            return;

        _playerGuid = player->GetGUID();
        // The Cho at the Circle of Stone takes the quest in; this one only leads the way.
        me->RemoveNpcFlag(UNIT_NPC_FLAG_QUESTGIVER);
        me->SetReactState(REACT_PASSIVE);
        me->SetImmuneToAll(true);

        scheduler.Schedule(1s, [this](TaskContext /*context*/)
        {
            SayToPlayer(SAY_CHO_PEERING_MOVE_ON);
            me->SetWalk(true);
            me->GetMotionMaster()->MovePoint(POINT_CHO_PEERING_ROAD, PeeringRoadPoint, FORCED_MOVEMENT_WALK);
        });
        scheduler.Schedule(180s, [this](TaskContext /*context*/)
        {
            Finish(false);
        });
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE)
            return;

        if (id == POINT_CHO_PEERING_ROAD)
            TakeTheTrail();
        else if (id == POINT_CHO_PEERING_TRAIL_END)
            ShowTheStone();
    }

    // LoA mounted up on the road and set off three seconds later.
    void TakeTheTrail()
    {
        scheduler.Schedule(3s, [this](TaskContext /*context*/)
        {
            Movement::PointsArray path;
            path.emplace_back(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ());
            for (Position const& point : PeeringTrail)
                path.emplace_back(point.GetPositionX(), point.GetPositionY(), point.GetPositionZ());

            me->GetMotionMaster()->MovePointByPath(POINT_CHO_PEERING_TRAIL_END, path, FORCED_MOVEMENT_RUN,
                CHO_TRAIL_SPEED);
        });
        scheduler.Schedule(7400ms, [this](TaskContext /*context*/)
        {
            SayToPlayer(SAY_CHO_PEERING_YOUR_PEOPLE);
        });
        scheduler.Schedule(15960ms, [this](TaskContext /*context*/)
        {
            SayToPlayer(SAY_CHO_PEERING_VETERAN);
        });
    }

    void ShowTheStone()
    {
        scheduler.Schedule(1550ms, [this](TaskContext /*context*/)
        {
            FacePlayer();
            SayToPlayer(SAY_CHO_PEERING_SPECIAL_PLACE);
        });
        scheduler.Schedule(7050ms, [this](TaskContext /*context*/)
        {
            me->GetMotionMaster()->MovePoint(POINT_CHO_PEERING_STONE, PeeringStonePoint, FORCED_MOVEMENT_WALK);
        });
        scheduler.Schedule(20450ms, [this](TaskContext /*context*/)
        {
            FacePlayer();
            SayToPlayer(SAY_CHO_PEERING_ANCESTORS);
        });
        scheduler.Schedule(25450ms, [this](TaskContext /*context*/)
        {
            me->GetMotionMaster()->MovePoint(POINT_CHO_PEERING_STONE, PeeringCenterPoint, FORCED_MOVEMENT_WALK);
        });
        scheduler.Schedule(30450ms, [this](TaskContext /*context*/)
        {
            FacePlayer();
            SayToPlayer(SAY_CHO_PEERING_GREAT_GRANDFATHER);
        });
        scheduler.Schedule(40450ms, [this](TaskContext /*context*/)
        {
            Finish(true);
        });
    }

    void Finish(bool arrived)
    {
        if (_finished)
            return;

        _finished = true;
        scheduler.CancelAll();

        Player* player = ObjectAccessor::GetPlayer(*me, _playerGuid);
        if (player && player->GetQuestStatus(QUEST_PEERING_INTO_THE_PAST) == QUEST_STATUS_INCOMPLETE)
        {
            if (arrived && me->IsWithinDistInMap(player, CHO_ESCORT_RANGE))
                player->KilledMonsterCredit(NPC_CHO_ESCORT_BUNNY);
            else
                player->FailQuest(QUEST_PEERING_INTO_THE_PAST);
        }

        me->DespawnOrUnsummon(1s);
    }

    void FacePlayer()
    {
        if (Player* player = ObjectAccessor::GetPlayer(*me, _playerGuid))
            me->SetFacingToObject(player);
    }

    void SayToPlayer(uint8 group)
    {
        SayIfText(me, group, ObjectAccessor::GetPlayer(*me, _playerGuid));
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }

private:
    ObjectGuid _playerGuid;
    bool _finished = false;
};
}

void AddSC_dc_pandaria_jade_forest()
{
    using namespace DCPandaria;

    new npc_nectarbreeze_farmer();
    new npc_the_pearlfin_situation_q();
    RegisterCreatureAI(npc_jade_forest_rassharom);
    RegisterCreatureAI(npc_wounded_pilot);
    RegisterCreatureAI(npc_plight_general_bunny);
    RegisterCreatureAI(npc_jade_forest_boiling_cauldron);
    RegisterCreatureAI(npc_jade_forest_shao_the_defiant);
    RegisterSpellScript(spell_summon_boiling_cauldron);
    RegisterSpellScript(spell_q29637);
    RegisterCreatureAI(npc_rumpus_spawn);
    RegisterSpellScript(spell_cho_teapot_master);
    RegisterSpellScript(spell_jade_forest_lorewalker_cho_monolith);
    RegisterSpellScript(spell_jade_forest_throw_spirit_bottle);
    RegisterSpellScript(spell_jade_forest_mouthwatering_brew_launcher);
    new npc_prince_anduin_decision_questgiver();
    RegisterCreatureAI(npc_prince_anduin_decision);
    new npc_jade_forest_hao_mann();
    new npc_lorewalker_cho_stones_could_speak();
    RegisterCreatureAI(npc_lorewalker_cho_peering_into_past);
}
