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
 * Legion Assaults of the Broken Isles (map 1220, level 255): six hours in one of the four older zones, then a pause of
 * twelve and a half, then the next zone. The round is data: the start, length and occurence of the events 247-250.
 * The events bring the invaders and, by conditions, the quests.
 *
 * What data cannot do is here:
 *   - the quests are ordinary ones, done once per assault. When a new assault begins, whoever did some of the last one
 *     gets the marks "done" taken away. An assault is known by its start time, and a player's setting keeps the one the
 *     marks belong to; so it does not matter how long a player was away, nor whether the server was.
 *   - the first foothold that is broken brings the quest "Assault on <zone>", and that one the closing battle.
 *   - a word to players of level 255 on the Broken Isles at the start and one hour before the end.
 *   - DC.LegionAssaults.Enable = 0 stops the four events as soon as the core has started them, and with them go the
 *     spawns and the offers.
 *
 * Unfinished quests leave the log when the event ends: the world quest scripts do that for both kinds. A finished one
 * stays and can be handed in later; it then counts as done in the assault that began last.
 */

#include "Chat.h"
#include "ConditionMgr.h"
#include "Config.h"
#include "GameEventMgr.h"
#include "GameEventScript.h"
#include "GameTime.h"
#include "LegionAssaults.h"
#include "Log.h"
#include "ObjectAccessor.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "PlayerScript.h"
#include "ScriptMgr.h"
#include "StringFormat.h"
#include "World.h"
#include "WorldConfig.h"
#include "WorldScript.h"
#include "WorldSession.h"
#include <algorithm>
#include <array>
#include <atomic>
#include <shared_mutex>

namespace DarkChaos::LegionAssaults
{
namespace
{
constexpr char const* SETTING = "dc-legion-assaults";       // index 0: start time of the assault the marks belong to
constexpr uint32 LAST_HOUR = 60 * MINUTE;
constexpr uint32 CHECK_EVERY = 10 * IN_MILLISECONDS;

std::array<char const*, MAX_ASSAULTS> const ZoneNames = { "Azsuna", "Val'sharah", "Highmountain", "Stormheim" };
std::array<Assault, MAX_ASSAULTS> Assaults;
std::array<uint32, MAX_ASSAULTS> LastSeconds = { };         // left at the last look, 0: not running
std::atomic<bool> Enabled = true;                           // read by the maps' threads, too

bool IsAssaultEvent(uint32 eventId)
{
    return eventId >= FIRST_EVENT && eventId < uint32(FIRST_EVENT + MAX_ASSAULTS);
}

// The row of the event, or nothing while its zone is not in the database.
GameEventData const* GetEvent(uint8 zone)
{
    GameEventMgr::GameEventDataMap const& events = sGameEventMgr->GetEventMap();
    std::size_t const eventId = FIRST_EVENT + zone;
    if (eventId >= events.size() || !events[eventId].Length || !events[eventId].Occurence)
        return nullptr;

    return &events[eventId];
}

// Start time of the assault that began last, in whichever zone. 0: there was none yet.
uint32 LastStart()
{
    time_t const now = GameTime::GetGameTime().count();
    time_t last = 0;
    for (uint8 zone = 0; zone < MAX_ASSAULTS; ++zone)
        if (GameEventData const* event = GetEvent(zone); event && event->Start <= now)
            last = std::max(last, now - (now - event->Start) % time_t(event->Occurence * MINUTE));

    return uint32(last);
}

void LoadAssaults()
{
    Assaults = { };

    auto const eventOf = [](uint32 questId) -> uint32
    {
        for (Condition const* condition :
            sConditionMgr->GetConditionsForNotGroupedEntry(CONDITION_SOURCE_TYPE_QUEST_AVAILABLE, questId))
            if (condition->ConditionType == CONDITION_ACTIVE_EVENT && !condition->NegativeCondition &&
                IsAssaultEvent(condition->ConditionValue1))
                return condition->ConditionValue1;

        return 0;
    };

    std::vector<Quest const*> quests;
    for (auto const& [questId, quest] : sObjectMgr->GetQuestTemplates())
        if (uint32 const eventId = eventOf(questId))
        {
            uint8 const zone = uint8(eventId - FIRST_EVENT);
            if (quest->RequiredNpcOrGo[0] == int32(NPC_FOOTHOLD_BROKEN + zone))
                Assaults[zone].assaultQuest = questId;
            else
                quests.push_back(quest);
        }

    for (Quest const* quest : quests)
    {
        Assault& assault = Assaults[eventOf(quest->GetQuestId()) - FIRST_EVENT];
        if (assault.assaultQuest && quest->GetPrevQuestId() == int32(assault.assaultQuest))
            assault.battleQuest = quest->GetQuestId();
        else
            assault.footholds.push_back(quest->GetQuestId());
    }

    for (uint8 zone = 0; zone < MAX_ASSAULTS; ++zone)
    {
        Assault& assault = Assaults[zone];
        std::ranges::sort(assault.footholds);
        if (!assault.footholds.empty() && (!assault.assaultQuest || !assault.battleQuest))
            LOG_ERROR("sql.sql", "Legion Assault on {}: {} fields and elites, but the quest that counts them ({}) or "
                "the battle ({}) is missing.", ZoneNames[zone], assault.footholds.size(), assault.assaultQuest,
                assault.battleQuest);
    }
}

bool IsOurs(uint32 questId)
{
    return std::ranges::any_of(Assaults, [questId](Assault const& assault)
    {
        return questId == assault.assaultQuest || questId == assault.battleQuest ||
            std::ranges::binary_search(assault.footholds, questId);
    });
}

// "Done" is for one assault. Level and marks are asked first: nearly nobody who logs in gets as far as the setting.
void ForgetLastAssault(Player* player)
{
    if (player->GetLevel() < ASSAULT_LEVEL || !sWorld->getBoolConfig(CONFIG_PLAYER_SETTINGS_ENABLED))
        return;

    std::vector<uint32> done;
    auto const look = [player, &done](uint32 questId)
    {
        if (questId && player->IsQuestRewarded(questId))
            done.push_back(questId);
    };

    for (Assault const& assault : Assaults)
    {
        look(assault.assaultQuest);
        look(assault.battleQuest);
        std::ranges::for_each(assault.footholds, look);
    }

    uint32 const last = LastStart();
    if (done.empty() || player->GetPlayerSetting(SETTING, 0).value == last)
        return;

    for (uint32 questId : done)
        player->RemoveRewardedQuest(questId, false);

    player->UpdatePlayerSetting(SETTING, 0, last);
}

void Give(Player* player, uint32 questId)
{
    Quest const* quest = sObjectMgr->GetQuestTemplate(questId);
    if (quest && player->GetQuestStatus(questId) == QUEST_STATUS_NONE && player->CanTakeQuest(quest, false) &&
        player->CanAddQuest(quest, false))
        player->AddQuestAndCheckCompletion(quest, nullptr);
}

// Collected first, as in the world quest scripts: what follows may look players up itself.
std::vector<Player*> Players()
{
    std::vector<Player*> players;
    std::shared_lock<std::shared_mutex> lock(*HashMapHolder<Player>::GetLock());
    for (auto const& [guid, player] : ObjectAccessor::GetPlayers())
        if (player && player->GetLevel() >= ASSAULT_LEVEL)
            players.push_back(player);

    return players;
}

void Announce(std::vector<Player*> const& players, std::string const& text)
{
    for (Player* player : players)
        if (player->IsInWorld() && player->GetMapId() == MAP_BROKEN_ISLES)
            Tell(player, text);
}

class legion_assaults_broken_isles_world : public WorldScript
{
public:
    legion_assaults_broken_isles_world() : WorldScript("legion_assaults_broken_isles_world",
        { WORLDHOOK_ON_AFTER_CONFIG_LOAD, WORLDHOOK_ON_STARTUP, WORLDHOOK_ON_UPDATE }) { }

    // The first time before the core starts its events. A later change is carried out by OnUpdate.
    void OnAfterConfigLoad(bool /*reload*/) override
    {
        Enabled = sConfigMgr->GetOption<bool>("DC.LegionAssaults.Enable", true);
    }

    void OnStartup() override
    {
        LoadAssaults();
        std::size_t quests = 0;
        for (Assault const& assault : Assaults)
            quests += assault.footholds.size() + (assault.assaultQuest ? 1 : 0) + (assault.battleQuest ? 1 : 0);

        LOG_INFO("server.loading", ">> Loaded {} quests of the Legion Assaults{}", quests,
            Enabled ? "" : " (switched off by DC.LegionAssaults.Enable)");
        if (Enabled && !sWorld->getBoolConfig(CONFIG_PLAYER_SETTINGS_ENABLED))
            LOG_WARN("server.loading", "Legion Assaults: EnablePlayerSettings is 0, so a player can do each of their "
                "quests only once.");
    }

    void OnUpdate(uint32 diff) override
    {
        _timer += diff;
        if (_timer < CHECK_EVERY)
            return;

        _timer = 0;
        bool start = false;
        for (uint8 zone = 0; zone < MAX_ASSAULTS; ++zone)
        {
            uint16 const eventId = FIRST_EVENT + zone;
            if (!GetEvent(zone))
                continue;

            uint32 const seconds = SecondsLeft(zone);
            if (!Enabled && sGameEventMgr->IsActiveEvent(eventId))
                sGameEventMgr->StopEvent(eventId);
            else if (Enabled && !seconds && sGameEventMgr->CheckOneGameEvent(eventId))
                start = true;                               // switched on again in the middle of an assault
            else if (LastSeconds[zone] > LAST_HOUR && seconds && seconds <= LAST_HOUR)
                Announce(Players(), Acore::StringFormat("The Legion Assault on {} ends in one hour.", ZoneNames[zone]));

            LastSeconds[zone] = seconds;
        }

        if (start)
            sWorld->ForceGameEventUpdate();
    }

private:
    uint32 _timer = 0;
};

class legion_assaults_broken_isles_event : public GameEventScript
{
public:
    legion_assaults_broken_isles_event() : GameEventScript("legion_assaults_broken_isles_event",
        { GAMEEVENTHOOK_ON_START, GAMEEVENTHOOK_ON_STOP }) { }

    void OnStart(uint16 eventId) override
    {
        if (!IsAssaultEvent(eventId))
            return;

        if (!Enabled)
        {
            sGameEventMgr->StopEvent(eventId);
            return;
        }

        std::vector<Player*> const players = Players();
        for (Player* player : players)
            ForgetLastAssault(player);

        uint8 const zone = uint8(eventId - FIRST_EVENT);
        LastSeconds[zone] = SecondsLeft(zone);
        Announce(players, Acore::StringFormat("The Burning Legion attacks {}! The scouts of the Kirin Tor need every "
            "hand there.", ZoneNames[zone]));
    }

    // The core has already taken the event's own spawns away, and with them the script that led the battle.
    void OnStop(uint16 eventId) override
    {
        if (IsAssaultEvent(eventId))
            RemoveBattle(uint8(eventId - FIRST_EVENT));
    }
};

class legion_assaults_broken_isles_player : public PlayerScript
{
public:
    legion_assaults_broken_isles_player() : PlayerScript("legion_assaults_broken_isles_player",
        { PLAYERHOOK_ON_LOGIN, PLAYERHOOK_ON_PLAYER_COMPLETE_QUEST, PLAYERHOOK_ON_PLAYER_QUEST_ACCEPT }) { }

    void OnPlayerLogin(Player* player) override
    {
        ForgetLastAssault(player);
    }

    // The quest that counts the footholds also counts those that were broken before it came into the log.
    void OnPlayerQuestAccept(Player* player, Quest const* quest) override
    {
        for (uint8 zone = 0; zone < MAX_ASSAULTS; ++zone)
        {
            Assault const& assault = Assaults[zone];
            if (assault.assaultQuest != quest->GetQuestId())
                continue;

            std::ptrdiff_t const broken = std::ranges::count_if(assault.footholds, [player](uint32 questId)
            {
                return player->IsQuestRewarded(questId);
            });
            for (std::ptrdiff_t i = 0; i < broken; ++i)
                player->KilledMonsterCredit(NPC_FOOTHOLD_BROKEN + zone);

            return;
        }
    }

    // Called when the reward is given, not when the last goal is met.
    void OnPlayerCompleteQuest(Player* player, Quest const* quest) override
    {
        uint32 const questId = quest->GetQuestId();
        if (!IsOurs(questId))
            return;

        if (sWorld->getBoolConfig(CONFIG_PLAYER_SETTINGS_ENABLED))
            player->UpdatePlayerSetting(SETTING, 0, LastStart());

        for (uint8 zone = 0; zone < MAX_ASSAULTS; ++zone)
        {
            Assault const& assault = Assaults[zone];
            if (questId == assault.assaultQuest)
                Give(player, assault.battleQuest);
            else if (std::ranges::binary_search(assault.footholds, questId))
            {
                if (player->GetQuestStatus(assault.assaultQuest) == QUEST_STATUS_NONE)
                    Give(player, assault.assaultQuest);
                else
                    player->KilledMonsterCredit(NPC_FOOTHOLD_BROKEN + zone);
            }
        }
    }
};
}

Assault const& Get(uint8 zone)
{
    return Assaults[zone];
}

uint32 SecondsLeft(uint8 zone)
{
    GameEventData const* event = GetEvent(zone);
    if (!event || !sGameEventMgr->IsActiveEvent(FIRST_EVENT + zone))
        return 0;

    time_t const gone = (GameTime::GetGameTime().count() - event->Start) % time_t(event->Occurence * MINUTE);
    time_t const length = event->Length * MINUTE;
    return gone < length ? uint32(length - gone) : 0;
}

void Tell(Player* player, std::string const& text)
{
    if (player->GetSession()->IsBot())
        return;

    ChatHandler handler(player->GetSession());
    handler.SendNotification(std::string_view(text));
    handler.SendSysMessage(text);
}
}

void AddSC_legion_assault_battle_dc();

void AddSC_dc_broken_isles_assaults()
{
    new DarkChaos::LegionAssaults::legion_assaults_broken_isles_world();
    new DarkChaos::LegionAssaults::legion_assaults_broken_isles_event();
    new DarkChaos::LegionAssaults::legion_assaults_broken_isles_player();
    AddSC_legion_assault_battle_dc();
}
