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
 * Sunsong Ranch (map 870, area 11091), the farm of the Tillers.
 *
 * Every player from level 230 on who has done "Learn and Grow V: Halfhill Market" (30257) has a farm of his own on the
 * same field: 4 plots, and 4 more for each of the quests 30516, 30524 and 30529. Untilled soil is clicked and becomes
 * tilled soil, tilled soil takes a seed, the crop grows until the next daily reset and is harvested with a click. A
 * crop may need water, a pest spray or weeding first; it waits until it is tended and grows from then on.
 *
 * A plot is a creature that only its farmer sees (visibleBySummonerOnly), so nobody can use or even see the crops of
 * somebody else, and nothing is spawned for a player who is not on the ranch. What is in the ground is kept in
 * dc_tillers_farm of the characters database, one row for each plot that is not untilled. The creature entry follows
 * from that row, so a crop ripens without a timer. Bots do not farm.
 *
 * Which entry stands for which state is in the table Crops below, what a crop yields is the creature_loot_template of
 * its ripe entry.
 */

#include "Chat.h"
#include "CreatureScript.h"
#include "DatabaseEnv.h"
#include "GameTime.h"
#include "Item.h"
#include "LootMgr.h"
#include "Mail.h"
#include "ObjectAccessor.h"
#include "ObjectMgr.h"
#include "PassiveAI.h"
#include "Player.h"
#include "PlayerScript.h"
#include "QuestDef.h"
#include "Random.h"
#include "ScriptedGossip.h"
#include "SpellInfo.h"
#include "TemporarySummon.h"
#include "Util.h"
#include "World.h"
#include "WorldScript.h"
#include "WorldSession.h"
#include <algorithm>
#include <array>
#include <vector>

namespace DCPandaria::TillersFarm
{
namespace
{
constexpr uint32 MapPandaria = 870;
constexpr uint32 AreaSunsongRanch = 11091;
constexpr uint8 FarmLevel = 230;

enum FarmQuests
{
    QUEST_HALFHILL_MARKET           = 30257,                // opens the farm
    QUEST_A_LITTLE_PROBLEM          = 30516,                // plots 5 to 8
    QUEST_KNOCK_ON_WOOD             = 30524,                // plots 9 to 12
    QUEST_THE_MOSSY_BOULDER         = 30529,                // plots 13 to 16
    QUEST_IRRIGATION_SYSTEM         = 31936,                // no crop needs water any more
    QUEST_PEST_REPELLERS            = 31937,                // no pests any more
    QUEST_MASTER_PLOW               = 31938                 // one click tills everything
};

enum FarmCreatures
{
    NPC_UNTILLED_SOIL               = 58562,
    NPC_TILLED_SOIL                 = 58563,
    NPC_FARMER_YOON                 = 58646
};

enum FarmTexts
{
    TEXT_CHOOSE_SEED                = 870500,
    TEXT_CHOOSE_PLOTS               = 870501
};

enum FarmNeed : uint8
{
    NEED_NONE                       = 0,
    NEED_WATER                      = 1,
    NEED_PEST_SPRAY                 = 2,
    NEED_WEEDING                    = 3
};

enum FarmGossip
{
    ACTION_SEED                     = 100,                  // + index in Crops: a seed was chosen
    ACTION_BAG                      = 200,                  // a bag of seeds was chosen
    ACTION_PLANT_ONE                = 300,
    ACTION_PLANT_ALL                = 400,
    ACTION_STEP                     = 100
};

struct Crop
{
    uint32 seed;                                            // item: one seed
    uint32 seedSpell;                                       // its spell, cast on tilled soil
    uint32 bag;                                             // item: a bag of seeds
    uint32 bagSpell;                                        // its spell, sows all tilled soil within 5 yards
    uint32 growing;                                         // creature entries of the plot
    uint32 parched;
    uint32 infested;
    uint32 tangled;
    uint32 ripe;
    uint32 plantCredit;                                     // kill credits for the quests
    uint32 harvestCredit;
};

// 870500 and 870501 are ours: the 5.4.8 data has no ripe Enigma crop, and 66129 is a spawned decoration here
constexpr std::array<Crop, 16> Crops =
{{
    { 79102, 111102, 80809, 116356, 58566, 58565, 60026, 60270,  58567, 65479, 66908 },     // Green Cabbage
    { 80590, 123361, 84782, 123362, 63153, 63144, 63145, 63151,  63154, 65480, 66907 },     // Juicycrunch Carrot
    { 80591, 123388, 84783, 123389, 63161, 63163, 63162, 63168,  63165, 65481, 66906 },     // Scallions
    { 80592, 123485, 85153, 123486, 63181, 63183, 63182, 63188,  63185, 65482, 70192 },     // Mogu Pumpkin
    { 80593, 123535, 85158, 123537, 63224, 63227, 63226, 63232,  63229, 65483, 70180 },     // Red Blossom Leek
    { 80594, 123565, 85162, 123566, 63246, 63248, 63247, 63253,  63250, 65484,     0 },     // Pink Turnip
    { 80595, 123568, 85163, 123567, 63261, 63263, 63262, 63269,  63265, 65485, 70190 },     // White Turnip
    { 89326, 129974, 89847, 131093, 66081, 66083, 66082, 66088,  66085, 66737, 66909 },     // Witchberries
    { 89328, 129976, 89848, 131094, 66109, 66111, 66110, 66116,  66113, 66735,     0 },     // Jade Squash
    { 89329, 129978, 89849, 131095, 66124, 66127, 66125, 66132, 870501, 66736, 66910 },     // Striped Melon
    { 85216, 123774, 95449, 139978, 65916, 65919, 65918, 65922, 870500,     0,     0 },     // Enigma Seed
    { 85215, 123773, 95447, 139977, 65965, 65967, 65966, 65970,  65973,     0,     0 },     // Snakeroot
    { 85217, 123775, 95451, 139981, 65986, 65988, 65987, 65992,  65989,     0,     0 },     // Magebulb
    { 89197, 129623, 95454, 139983, 66003, 66005, 66004, 66009,  66006,     0,     0 },     // Windshear Cactus
    { 89202, 129628, 95457, 139986, 66013, 66015, 66014, 66019,  66016,     0,     0 },     // Raptorleaf
    { 89233, 129863, 95445, 139975, 66040, 66042, 66041, 66046,  66043,     0,     0 }      // Songbell
}};

// What opens the four groups of plots, in this order
constexpr std::array<uint32, 4> GroupQuests =
{
    QUEST_HALFHILL_MARKET, QUEST_A_LITTLE_PROBLEM, QUEST_KNOCK_ON_WOOD, QUEST_THE_MOSSY_BOULDER
};

constexpr uint8 PlotsPerGroup = 4;
constexpr uint8 PlotCount = uint8(GroupQuests.size() * PlotsPerGroup);

// The spawns of the General Purpose Bunny 55626 on the field: that is where MoP has its plots
std::array<Position, PlotCount> const PlotPositions =
{{
    { -171.543f, 637.844f, 165.493f, 6.229f },              // south-west, the first four
    { -166.279f, 636.965f, 165.493f, 0.070f },
    { -171.727f, 642.276f, 165.493f, 6.229f },
    { -166.521f, 641.210f, 165.493f, 6.229f },
    { -172.071f, 646.583f, 165.493f, 6.229f },              // north-west, below the weeds
    { -166.536f, 645.502f, 165.493f, 6.229f },
    { -172.089f, 650.839f, 165.493f, 6.229f },
    { -166.623f, 649.691f, 165.493f, 6.229f },
    { -156.767f, 647.411f, 165.493f, 6.274f },              // north-east, below the broken wagon
    { -151.193f, 646.580f, 165.493f, 6.274f },
    { -156.983f, 651.663f, 165.493f, 6.274f },
    { -151.464f, 650.762f, 165.493f, 6.274f },
    { -156.000f, 638.984f, 165.493f, 6.274f },              // south-east, below the boulder
    { -150.700f, 638.340f, 165.493f, 0.115f },
    { -156.382f, 643.403f, 165.493f, 6.274f },
    { -151.130f, 642.566f, 165.493f, 6.274f }
}};

// False until dc_tillers_farm is found at startup: a query on a missing table would stop the server
bool sFarmTableExists = false;

std::string const FarmDataKey = "dc_tillers_farm";

struct Plot
{
    bool tilled = false;                                    // there is a row in the table
    uint32 seed = 0;                                        // what is in the ground, 0 = nothing yet
    uint8 need = NEED_NONE;
    uint32 since = 0;                                       // unix time from which the crop grows
    ObjectGuid object;                                      // the creature that shows the plot now
};

struct Farm : public DataMap::Base
{
    bool loaded = false;
    std::array<Plot, PlotCount> plots;
};

Farm* GetFarm(Player* player)
{
    Farm* farm = player->CustomData.Get<Farm>(FarmDataKey);
    return farm && farm->loaded ? farm : nullptr;
}

Crop const* FindCrop(uint32 seed)
{
    auto const itr = std::find_if(Crops.begin(), Crops.end(), [seed](Crop const& crop) { return crop.seed == seed; });
    return itr != Crops.end() ? &*itr : nullptr;
}

bool CanFarm(Player const* player)
{
    return sFarmTableExists && player->GetLevel() >= FarmLevel && player->IsQuestRewarded(QUEST_HALFHILL_MARKET);
}

bool IsPlotOpen(Player const* player, uint8 plotId)
{
    return plotId < PlotCount && player->IsQuestRewarded(GroupQuests[plotId / PlotsPerGroup]);
}

bool IsRipe(Plot const& plot)
{
    Seconds const lastReset = sWorld->GetNextDailyQuestsResetTime() - Seconds(DAY);
    return plot.need == NEED_NONE && Seconds(plot.since) < lastReset;
}

// The creature entry that stands for the state of the plot
uint32 GetPlotEntry(Plot const& plot)
{
    if (!plot.tilled)
        return NPC_UNTILLED_SOIL;

    Crop const* crop = FindCrop(plot.seed);
    if (!crop)
        return NPC_TILLED_SOIL;

    switch (plot.need)
    {
        case NEED_WATER:
            return crop->parched;
        case NEED_PEST_SPRAY:
            return crop->infested;
        case NEED_WEEDING:
            return crop->tangled;
        default:
            return IsRipe(plot) ? crop->ripe : crop->growing;
    }
}

void SavePlot(CharacterDatabaseTransaction trans, Player const* player, Farm const& farm, uint8 plotId)
{
    Plot const& plot = farm.plots[plotId];
    uint32 const guid = player->GetGUID().GetCounter();

    if (!plot.tilled)
        trans->Append("DELETE FROM dc_tillers_farm WHERE guid = {} AND plot = {}", guid, uint32(plotId));
    else
        trans->Append("REPLACE INTO dc_tillers_farm (guid, plot, seed, need, since) VALUES ({}, {}, {}, {}, {})",
            guid, uint32(plotId), plot.seed, uint32(plot.need), plot.since);
}

// Puts the creature on the plot that belongs to its state and takes away the one before
void ShowPlot(Player* player, Farm& farm, uint8 plotId)
{
    Plot& plot = farm.plots[plotId];
    if (Creature* old = ObjectAccessor::GetCreature(*player, plot.object))
        old->DespawnOrUnsummon(1ms);                        // not at once: it may be the target of a spell just now

    plot.object.Clear();

    TempSummon* object = player->SummonCreature(GetPlotEntry(plot), PlotPositions[plotId], TEMPSUMMON_MANUAL_DESPAWN,
        0, 0, nullptr, true);
    if (!object)
        return;

    // Only the farmer sees it, whatever quest phases he is in
    object->SetPhaseMask(PHASEMASK_ANYWHERE, false);
    plot.object = object->GetGUID();
}

void ShowFarm(Player* player, Farm& farm)
{
    if (!player->IsInWorld() || player->GetMapId() != MapPandaria || !CanFarm(player))
        return;

    for (uint8 plotId = 0; plotId < PlotCount; ++plotId)
        if (IsPlotOpen(player, plotId) && !ObjectAccessor::GetCreature(*player, farm.plots[plotId].object))
            ShowPlot(player, farm, plotId);
}

void LoadFarm(Player* player)
{
    // Not loaded yet, and marks that the query is on its way
    player->CustomData.GetDefault<Farm>(FarmDataKey);

    ObjectGuid const guid = player->GetGUID();
    player->GetSession()->GetQueryProcessor().AddCallback(CharacterDatabase.AsyncQuery(Acore::StringFormat(
        "SELECT plot, seed, need, since FROM dc_tillers_farm WHERE guid = {}", guid.GetCounter()))
        .WithCallback([guid](QueryResult result)
    {
        Player* player = ObjectAccessor::FindConnectedPlayer(guid);
        Farm* farm = player ? player->CustomData.Get<Farm>(FarmDataKey) : nullptr;
        if (!farm || farm->loaded)
            return;

        if (result)
        {
            do
            {
                Field* fields = result->Fetch();
                uint8 const plotId = fields[0].Get<uint8>();
                if (plotId >= PlotCount)
                    continue;

                Plot& plot = farm->plots[plotId];
                plot.tilled = true;
                plot.seed = fields[1].Get<uint32>();
                plot.need = fields[2].Get<uint8>();
                plot.since = fields[3].Get<uint32>();
            } while (result->NextRow());
        }

        farm->loaded = true;
        if (player->GetAreaId() == AreaSunsongRanch)
            ShowFarm(player, *farm);
    }));
}

void EnterFarm(Player* player)
{
    if (!CanFarm(player) || player->GetSession()->IsBot())
        return;

    if (Farm* farm = GetFarm(player))
        ShowFarm(player, *farm);
    else if (!player->CustomData.Get<Farm>(FarmDataKey))
        LoadFarm(player);
}

uint8 RollNeed(Player const* player)
{
    std::vector<uint8> needs = { NEED_NONE, NEED_WEEDING };
    if (!player->IsQuestRewarded(QUEST_IRRIGATION_SYSTEM))
        needs.push_back(NEED_WATER);
    if (!player->IsQuestRewarded(QUEST_PEST_REPELLERS))
        needs.push_back(NEED_PEST_SPRAY);

    return needs[urand(0, uint32(needs.size()) - 1)];
}

void Kneel(Player* player)
{
    if (!player->IsMounted())
        player->HandleEmoteCommand(EMOTE_ONESHOT_KNEEL);
}

// Tilled, open and without a seed
std::vector<uint8> GetFreePlots(Player const* player, Farm const& farm)
{
    std::vector<uint8> plots;
    for (uint8 plotId = 0; plotId < PlotCount; ++plotId)
        if (IsPlotOpen(player, plotId) && farm.plots[plotId].tilled && !farm.plots[plotId].seed)
            plots.push_back(plotId);

    return plots;
}

void Till(Player* player, Farm& farm, uint8 plotId)
{
    std::vector<uint8> plots = { plotId };
    if (player->IsQuestRewarded(QUEST_MASTER_PLOW))
        for (uint8 other = 0; other < PlotCount; ++other)
            if (other != plotId && IsPlotOpen(player, other) && !farm.plots[other].tilled)
                plots.push_back(other);

    CharacterDatabaseTransaction trans = CharacterDatabase.BeginTransaction();
    for (uint8 id : plots)
    {
        Plot& plot = farm.plots[id];
        plot.tilled = true;
        plot.seed = 0;
        plot.need = NEED_NONE;
        plot.since = 0;
        SavePlot(trans, player, farm, id);
        ShowPlot(player, farm, id);
    }
    CharacterDatabase.CommitTransaction(trans);

    Kneel(player);
}

// The seeds are paid for by the caller
void Plant(CharacterDatabaseTransaction trans, Player* player, Farm& farm, uint8 plotId, Crop const& crop)
{
    Plot& plot = farm.plots[plotId];
    plot.seed = crop.seed;
    plot.need = RollNeed(player);
    plot.since = uint32(GameTime::GetGameTime().count());
    SavePlot(trans, player, farm, plotId);
    ShowPlot(player, farm, plotId);

    if (crop.plantCredit)
        player->KilledMonsterCredit(crop.plantCredit);
}

void PlantFromBags(Player* player, Farm& farm, std::vector<uint8> plots, Crop const& crop)
{
    uint32 const seeds = std::min<uint32>(player->GetItemCount(crop.seed), uint32(plots.size()));
    if (!seeds)
        return;

    plots.resize(seeds);
    player->DestroyItemCount(crop.seed, seeds, true);

    CharacterDatabaseTransaction trans = CharacterDatabase.BeginTransaction();
    for (uint8 plotId : plots)
        Plant(trans, player, farm, plotId, crop);
    player->SaveInventoryAndGoldToDB(trans);
    CharacterDatabase.CommitTransaction(trans);

    Kneel(player);
}

void Tend(Player* player, Farm& farm, uint8 plotId)
{
    Plot& plot = farm.plots[plotId];
    plot.need = NEED_NONE;
    plot.since = uint32(GameTime::GetGameTime().count());

    CharacterDatabaseTransaction trans = CharacterDatabase.BeginTransaction();
    SavePlot(trans, player, farm, plotId);
    CharacterDatabase.CommitTransaction(trans);

    ShowPlot(player, farm, plotId);
    Kneel(player);
}

// Everything goes into the bags, what has no room there by mail
void GiveHarvest(CharacterDatabaseTransaction trans, Player* player, uint32 lootId)
{
    Loot loot;
    if (!loot.FillLoot(lootId, LootTemplates_Creature, player, true))
        return;

    MailDraft mail("Your harvest", "Your bags were full, so I packed up what was left on your field.");
    bool useMail = false;

    for (LootItem const& lootItem : loot.items)
    {
        if (lootItem.is_looted)
            continue;

        // With too little room this fails, but "places" holds what still fits
        ItemPosCountVec places;
        player->CanStoreNewItem(NULL_BAG, NULL_SLOT, places, lootItem.itemid, lootItem.count);

        uint32 stored = 0;
        for (ItemPosCount const& place : places)
            stored += place.count;

        if (stored)
            if (Item* item = player->StoreNewItem(places, lootItem.itemid, true))
                player->SendNewItem(item, stored, true, false);

        if (stored == lootItem.count)
            continue;

        if (Item* item = Item::CreateItem(lootItem.itemid, lootItem.count - stored))
        {
            item->SaveToDB(trans);
            mail.AddItem(item);
            useMail = true;
        }
    }

    if (!useMail)
        return;

    mail.SendMailTo(trans, MailReceiver(player), MailSender(MAIL_CREATURE, NPC_FARMER_YOON));
    ChatHandler(player->GetSession()).SendNotification("Your bags are full. Farmer Yoon sends you the rest by mail.");
}

void Harvest(Player* player, Farm& farm, uint8 plotId, Crop const& crop)
{
    CreatureTemplate const* ripe = sObjectMgr->GetCreatureTemplate(crop.ripe);
    if (!ripe)
        return;

    Plot& plot = farm.plots[plotId];
    plot.tilled = false;
    plot.seed = 0;
    plot.need = NEED_NONE;
    plot.since = 0;

    CharacterDatabaseTransaction trans = CharacterDatabase.BeginTransaction();
    GiveHarvest(trans, player, ripe->lootid);
    SavePlot(trans, player, farm, plotId);
    player->SaveInventoryAndGoldToDB(trans);
    CharacterDatabase.CommitTransaction(trans);

    ShowPlot(player, farm, plotId);
    Kneel(player);

    if (crop.harvestCredit)
        player->KilledMonsterCredit(crop.harvestCredit);
}
}

// A plot of the farm, in every state. It goes when its farmer has left the ranch, and it is replaced when the state it
// shows is no longer that of the plot. That is how a crop ripens at the daily reset.
struct npc_tillers_farm_plotAI : public NullCreatureAI
{
    explicit npc_tillers_farm_plotAI(Creature* creature) : NullCreatureAI(creature) { }

    // The farm this object is a plot of, or nullptr for everybody but its farmer
    Farm* GetFarmOf(Player* player, uint8& plotId) const
    {
        TempSummon const* summon = me->ToTempSummon();
        if (!summon || summon->GetSummonerGUID() != player->GetGUID() || !CanFarm(player))
            return nullptr;

        Farm* farm = GetFarm(player);
        if (!farm)
            return nullptr;

        for (plotId = 0; plotId < PlotCount; ++plotId)
            if (farm->plots[plotId].object == me->GetGUID())
                return farm;

        return nullptr;
    }

    // A seed or a bag of seeds that was used on the field
    void SpellHit(Unit* caster, SpellInfo const* spell) override
    {
        Player* player = caster ? caster->ToPlayer() : nullptr;
        if (!player || me->GetEntry() != NPC_TILLED_SOIL)
            return;

        auto const crop = std::find_if(Crops.begin(), Crops.end(), [spell](Crop const& candidate)
        {
            return candidate.seedSpell == spell->Id || candidate.bagSpell == spell->Id;
        });
        if (crop == Crops.end())
            return;

        uint8 plotId = 0;
        Farm* farm = GetFarmOf(player, plotId);
        if (!farm || !farm->plots[plotId].tilled || farm->plots[plotId].seed)
            return;

        CharacterDatabaseTransaction trans = CharacterDatabase.BeginTransaction();
        Plant(trans, player, *farm, plotId, *crop);
        CharacterDatabase.CommitTransaction(trans);
    }

    void UpdateAI(uint32 diff) override
    {
        if (_checkTimer > diff)
        {
            _checkTimer -= diff;
            return;
        }

        _checkTimer = CheckInterval;

        TempSummon const* summon = me->ToTempSummon();
        Player* player = summon ? ObjectAccessor::GetPlayer(*me, summon->GetSummonerGUID()) : nullptr;
        uint8 plotId = 0;
        Farm* farm = player ? GetFarmOf(player, plotId) : nullptr;
        if (!farm)
        {
            me->DespawnOrUnsummon();
            return;
        }

        // The hook that brings the plots back runs once a second, a short step over the border must not outrun it
        if (player->GetAreaId() != AreaSunsongRanch)
        {
            if (++_checksOutside >= ChecksOutsideMax)
                me->DespawnOrUnsummon();
            return;
        }

        _checksOutside = 0;

        if (GetPlotEntry(farm->plots[plotId]) != me->GetEntry())
            ShowPlot(player, *farm, plotId);
    }

private:
    static constexpr uint32 CheckInterval = 2000;
    static constexpr uint8 ChecksOutsideMax = 3;

    uint32 _checkTimer = CheckInterval;
    uint8 _checksOutside = 0;
};

class npc_tillers_farm_plot : public CreatureScript
{
public:
    npc_tillers_farm_plot() : CreatureScript("npc_tillers_farm_plot") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_tillers_farm_plotAI(creature);
    }

    // Always true: a plot has no window of its own but the choice of the seed
    bool OnGossipHello(Player* player, Creature* creature) override
    {
        uint8 plotId = 0;
        Farm* farm = GetFarmOf(player, creature, plotId);
        if (!farm)
            return true;

        Plot const& plot = farm->plots[plotId];
        if (!plot.tilled)
        {
            Till(player, *farm, plotId);
            return true;
        }

        Crop const* crop = FindCrop(plot.seed);
        if (!crop)
            SendSeedMenu(player, creature);
        else if (plot.need != NEED_NONE)
            Tend(player, *farm, plotId);
        else if (IsRipe(plot))
            Harvest(player, *farm, plotId, *crop);
        else
        {
            Seconds const left = sWorld->GetNextDailyQuestsResetTime() - GameTime::GetGameTime();
            ChatHandler(player->GetSession()).SendNotification("This crop is still growing. It is ripe in {}.",
                secsToTimeString(uint64(std::max<int64>(left.count(), MINUTE)), true));
        }

        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
    {
        ClearGossipMenuFor(player);

        uint32 const kind = action / ACTION_STEP * ACTION_STEP;
        uint32 const index = action % ACTION_STEP;
        uint8 plotId = 0;
        Farm* farm = GetFarmOf(player, creature, plotId);
        if (!farm || index >= Crops.size() || !farm->plots[plotId].tilled || farm->plots[plotId].seed)
        {
            CloseGossipMenuFor(player);
            return true;
        }

        Crop const& crop = Crops[index];
        std::vector<uint8> plots = GetFreePlots(player, *farm);

        switch (kind)
        {
            case ACTION_SEED:
            {
                uint32 const seeds = std::min<uint32>(player->GetItemCount(crop.seed), uint32(plots.size()));
                if (seeds > 1)
                {
                    AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Plant one seed here.", GOSSIP_SENDER_MAIN,
                        ACTION_PLANT_ONE + index);
                    AddGossipItemFor(player, GOSSIP_ICON_CHAT, Acore::StringFormat("Plant {} seeds, one in each "
                        "tilled plot.", seeds), GOSSIP_SENDER_MAIN, ACTION_PLANT_ALL + index);
                    SendGossipMenuFor(player, TEXT_CHOOSE_PLOTS, creature->GetGUID());
                    return true;
                }

                PlantFromBags(player, *farm, { plotId }, crop);
                break;
            }
            case ACTION_PLANT_ONE:
                PlantFromBags(player, *farm, { plotId }, crop);
                break;
            case ACTION_PLANT_ALL:
                // The plot that was clicked comes first, in case there are fewer seeds than plots
                std::stable_partition(plots.begin(), plots.end(), [plotId](uint8 id) { return id == plotId; });
                PlantFromBags(player, *farm, std::move(plots), crop);
                break;
            case ACTION_BAG:
                if (Item* bag = player->GetItemByEntry(crop.bag))
                    player->CastSpell(creature->GetPositionX(), creature->GetPositionY(), creature->GetPositionZ(),
                        crop.bagSpell, false, bag);
                break;
            default:
                break;
        }

        CloseGossipMenuFor(player);
        return true;
    }

private:
    static Farm* GetFarmOf(Player* player, Creature* creature, uint8& plotId)
    {
        npc_tillers_farm_plotAI const* ai = dynamic_cast<npc_tillers_farm_plotAI const*>(creature->AI());
        return ai ? ai->GetFarmOf(player, plotId) : nullptr;
    }

    static void SendSeedMenu(Player* player, Creature* creature)
    {
        ClearGossipMenuFor(player);

        bool hasSeeds = false;
        for (uint32 index = 0; index < Crops.size(); ++index)
        {
            Crop const& crop = Crops[index];
            if (uint32 const count = player->GetItemCount(crop.seed))
                if (ItemTemplate const* seed = sObjectMgr->GetItemTemplate(crop.seed))
                {
                    AddGossipItemFor(player, GOSSIP_ICON_CHAT, Acore::StringFormat("{} ({})", seed->Name1, count),
                        GOSSIP_SENDER_MAIN, ACTION_SEED + index);
                    hasSeeds = true;
                }

            if (player->HasItemCount(crop.bag))
                if (ItemTemplate const* bag = sObjectMgr->GetItemTemplate(crop.bag))
                {
                    AddGossipItemFor(player, GOSSIP_ICON_VENDOR, bag->Name1, GOSSIP_SENDER_MAIN, ACTION_BAG + index);
                    hasSeeds = true;
                }
        }

        if (hasSeeds)
            SendGossipMenuFor(player, TEXT_CHOOSE_SEED, creature->GetGUID());
        else
            ChatHandler(player->GetSession()).SendNotification(
                "You have no seeds. Merchant Greenfield at the Halfhill Market sells them.");
    }
};

class tillers_farm_player : public PlayerScript
{
public:
    tillers_farm_player() : PlayerScript("tillers_farm_player",
        { PLAYERHOOK_ON_UPDATE_AREA, PLAYERHOOK_ON_PLAYER_COMPLETE_QUEST, PLAYERHOOK_ON_DELETE_FROM_DB }) { }

    void OnPlayerUpdateArea(Player* player, uint32 /*oldArea*/, uint32 newArea) override
    {
        if (newArea == AreaSunsongRanch)
            EnterFarm(player);
    }

    // The quest that opens the farm or four more plots of it, turned in on the ranch
    void OnPlayerCompleteQuest(Player* player, Quest const* quest) override
    {
        if (std::find(GroupQuests.begin(), GroupQuests.end(), quest->GetQuestId()) != GroupQuests.end()
            && player->GetAreaId() == AreaSunsongRanch)
            EnterFarm(player);
    }

    void OnPlayerDeleteFromDB(CharacterDatabaseTransaction trans, uint32 guid) override
    {
        if (sFarmTableExists)
            trans->Append("DELETE FROM dc_tillers_farm WHERE guid = {}", guid);
    }
};

class tillers_farm_world : public WorldScript
{
public:
    tillers_farm_world() : WorldScript("tillers_farm_world", { WORLDHOOK_ON_STARTUP }) { }

    void OnStartup() override
    {
        sFarmTableExists = CharacterDatabase.Query("SELECT 1 FROM information_schema.TABLES "
            "WHERE TABLE_SCHEMA = DATABASE() AND TABLE_NAME = 'dc_tillers_farm'") != nullptr;
        if (!sFarmTableExists)
            LOG_WARN("server.loading", ">> Table `dc_tillers_farm` does not exist, the Tillers' farm is closed.");
    }
};
}

void AddSC_dc_pandaria_tillers_farm()
{
    new DCPandaria::TillersFarm::npc_tillers_farm_plot();
    new DCPandaria::TillersFarm::tillers_farm_player();
    new DCPandaria::TillersFarm::tillers_farm_world();
}
