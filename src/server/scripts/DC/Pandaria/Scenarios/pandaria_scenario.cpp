/*
 * Scenarios of Mists of Pandaria as short instances: the shared instance part and the way in and out.
 *
 *   npc_dc_scenario_guide    creature rows: the quest giver on map 870 and the one inside (bound to the spawns,
 *                            creature.ScriptName, because both share one template)
 *
 * See pandaria_scenario.h for how a scenario works here.
 */

#include "pandaria_scenario.h"
#include "../pandaria_script_helpers.h"
#include "Chat.h"
#include "Creature.h"
#include "GossipDef.h"
#include "Group.h"
#include "InstanceSaveMgr.h"
#include "Map.h"
#include "MapMgr.h"
#include "ObjectAccessor.h"
#include "Opcodes.h"
#include "Player.h"
#include "PlayerMovementMgr.h"
#include "ScriptMgr.h"
#include "ScriptedGossip.h"
#include "WorldSession.h"
#include "WorldPacket.h"
#include "WorldStatePackets.h"
#include <algorithm>
#include <cmath>
#include <iterator>

namespace
{
uint32 const CheckInterval = 2 * IN_MILLISECONDS;
uint32 const ReviveDelay = 6 * IN_MILLISECONDS;

// Share of the health for one, two and three players. More than a third each: one player meets every mechanic alone.
float const HealthShare[DCPandaria::ScenarioMaxPlayers] = { 0.45f, 0.75f, 1.0f };

struct ScenarioGuide
{
    uint32 Entry;
    uint32 Map;
    uint8 MinLevel;
    char const* Offer;
    Position Inside;
    WorldLocation Outside;
};

ScenarioGuide const ScenarioGuides[] =
{
    // Gurgthock, Temple of the White Tiger in Kun-Lai: the Arena of Annihilation
    { 63315, 1031, 230, "Take us to the Arena of Annihilation. (Scenario, 1 to 3 players)",
        { 3795.64f, 533.615f, 639.7f, 6.149f }, WorldLocation(870, 3595.4f, 541.9f, 616.1f, 6.15f) },
    // Brewmaster Blanche, Thunderpaw Overlook in the Jade Forest: A Brewing Storm. Inside she has another entry.
    { 59569, 1005, 230, "Take us to the hilltop. (Scenario \"A Brewing Storm\", 1 to 3 players)",
        { 2249.79f, -1124.65f, 485.53f, 4.656f }, WorldLocation(870, 2247.5f, -1201.3f, 424.7f, 2.6f) },
    // Brewmaster Tzu, the dojo of Greenstone Village in the Jade Forest. Inside he has another entry.
    { 62321, 1024, 230, "Take us to the village under attack. (Scenario \"Greenstone Village\", 1 to 3 players)",
        { 2009.54f, -2040.32f, 221.4f, 1.649f }, WorldLocation(870, 1932.5f, -1860.5f, 203.6f, 2.28f) },
    // Brewmaster Bo, the shore of the Krasarang Wilds: Unga Ingoo. Inside he has two other entries.
    { 65289, 1048, 230, "Take us to the island. (Scenario \"Unga Ingoo\", 1 to 3 players)",
        { -3101.01f, 729.67f, 0.75f, 1.0f }, WorldLocation(870, -2470.5f, 495.6f, 1.9f, 2.8f) }
};

uint32 const ActionEnter = GOSSIP_ACTION_INFO_DEF + 1;
uint32 const ActionLeave = GOSSIP_ACTION_INFO_DEF + 2;

float const CompanionRange = 60.0f;

ScenarioGuide const* FindGuide(uint32 entry)
{
    auto const itr = std::find_if(std::begin(ScenarioGuides), std::end(ScenarioGuides),
        [entry](ScenarioGuide const& guide) { return guide.Entry == entry; });
    return itr != std::end(ScenarioGuides) ? itr : nullptr;
}

ScenarioGuide const* FindGuideOfMap(uint32 mapId)
{
    auto const itr = std::find_if(std::begin(ScenarioGuides), std::end(ScenarioGuides),
        [mapId](ScenarioGuide const& guide) { return guide.Map == mapId; });
    return itr != std::end(ScenarioGuides) ? itr : nullptr;
}

bool CanTravel(Player const* player)
{
    return player->IsAlive() && !player->IsInCombat() && !player->GetVehicle() &&
        !player->GetMovementMgr().IsBeingTeleported();
}

// Playerbots do not follow through a gossip option, so those of the group who stand near come along.
void Travel(Player* player, WorldLocation const& where, uint8 minLevel)
{
    std::vector<Player*> travellers = { player };
    if (Group* group = player->GetGroup())
        for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
            if (Player* member = ref->GetSource())
                if (member != player && DCPandaria::IsBot(member) && member->IsInWorld()
                    && member->GetMap() == player->GetMap() && member->IsWithinDist(player, CompanionRange)
                    && member->GetLevel() >= minLevel && CanTravel(member))
                    travellers.push_back(member);

    for (Player* traveller : travellers)
        traveller->GetMovementMgr().TeleportTo(where);
}

// A copy lives for days and the quests are dailies: without this the guide would lead back into yesterday's finished
// copy. The same steps as in Player::ResetInstances. A finished copy somebody is still in stays.
void ForgetFinishedCopy(Player* player, uint32 mapId)
{
    uint32 const instanceId = sInstanceSaveMgr->PlayerGetDestinationInstanceId(player, mapId,
        player->GetDifficulty(false));
    InstanceSave* save = instanceId ? sInstanceSaveMgr->GetInstanceSave(instanceId) : nullptr;
    if (!save || !save->GetCompletedEncounterMask())
        return;

    Map* map = sMapMgr->FindMap(mapId, instanceId);
    if (map && !map->ToInstanceMap()->Reset(INSTANCE_RESET_ALL))
        return;

    sInstanceSaveMgr->DeleteInstanceSavedData(instanceId);
    sInstanceSaveMgr->UnbindAllFor(save);
}
}

namespace DCPandaria
{
bool IsBot(Unit const* unit)
{
    Player const* player = unit->ToPlayer();
    return player && player->GetSession() && player->GetSession()->IsBot();
}

void LeaveScenario(Player* player)
{
    ScenarioGuide const* guide = FindGuideOfMap(player->GetMapId());
    if (!guide)
        return;

    if (CanTravel(player))
        Travel(player, guide->Outside, 0);
    else
        ChatHandler(player->GetSession()).SendNotification("You cannot do that now.");
}

ScenarioInstance::ScenarioInstance(Map* map, std::vector<ScenarioStage> stages, uint32 questCredit,
    Position const& checkpoint)
    : InstanceScript(map), _stages(std::move(stages)), _questCredit(questCredit), _checkpoint(checkpoint),
      _checkTimer(CheckInterval), _fallenTime(0), _countdownWorldState(0), _countdownTime(0)
{
    SetPersistentDataCount(PERSISTENT_SCENARIO_COUNT);
    ShowStage();
}

void ScenarioInstance::ReadSaveDataMore(std::istringstream& /*data*/)
{
    // A save of a version with more stages
    if (GetStage() >= _stages.size())
        StorePersistentData(PERSISTENT_STAGE, 0);

    ShowStage();
}

void ScenarioInstance::Update(uint32 diff)
{
    InstanceScript::Update(diff);
    UpdateCountdown(diff);

    if (_checkTimer > diff)
    {
        _checkTimer -= diff;
        return;
    }

    _checkTimer = CheckInterval;
    ReviveFallen();
    UpdateGroupSizeHealth();
}

void ScenarioInstance::OnPlayerEnter(Player* player)
{
    InstanceScript::OnPlayerEnter(player);
    _shownWays.erase(player->GetGUID());

    WorldPacket data;
    ChatHandler::BuildChatPacket(data, CHAT_MSG_RAID_BOSS_EMOTE, _stages[GetStage()].Announcement);
    player->SendDirectMessage(&data);
}

void ScenarioInstance::OnCreatureCreate(Creature* creature)
{
    InstanceScript::OnCreatureCreate(creature);

    if (!creature->IsTrigger() && !creature->GetOwnerGUID().IsPlayer() && creature->IsHostileToPlayers())
        AddGroupSizeHealth(creature);
}

void ScenarioInstance::OnCreatureRemove(Creature* creature)
{
    InstanceScript::OnCreatureRemove(creature);
    _fullHealth.erase(creature->GetGUID());
}

void ScenarioInstance::FillInitialWorldStates(WorldPackets::WorldState::InitWorldStates& packet)
{
    for (auto const& [worldState, value] : _worldStates)
        packet.Worldstates.emplace_back(worldState, value);
}

void ScenarioInstance::ShowStage()
{
    for (uint32 i = 0; i < _stages.size(); ++i)
        ShowWorldState(_stages[i].WorldState, i == GetStage() ? 1 : 0);
}

void ScenarioInstance::StartStage(uint32 stage)
{
    if (stage >= _stages.size() || stage == GetStage())
        return;

    StorePersistentData(PERSISTENT_STAGE, stage);
    ShowStage();
    Announce(_stages[stage].Announcement);
}

void ScenarioInstance::FinishScenario()
{
    if (IsFinished())
        return;

    StopCountdown();
    StartStage(uint32(_stages.size()) - 1);
    SetCompletedEncountersMask(1, true);            // the guide's mark of a finished copy

    instance->DoForAllPlayers([this](Player* player)
    {
        if (!player->IsGameMaster())
            player->KilledMonsterCredit(_questCredit);
    });
}

void ScenarioInstance::ShowWorldState(uint32 worldState, uint32 value)
{
    auto const [itr, isNew] = _worldStates.try_emplace(worldState, value);
    if (!isNew && itr->second == value)
        return;

    itr->second = value;
    DoUpdateWorldState(worldState, value);
}

void ScenarioInstance::Announce(std::string_view text)
{
    WorldPacket data;
    ChatHandler::BuildChatPacket(data, CHAT_MSG_RAID_BOSS_EMOTE, text);
    instance->SendToPlayers(&data);
}

void ScenarioInstance::ShowWay(std::vector<Position> const& places, std::string const& name)
{
    // As in the rows of points_of_interest: seen on every map, gone when the player gets there
    uint32 const flags = 99;
    float const muchNearer = 30.0f;

    if (places.empty())
        return;

    for (auto const& ref : instance->GetPlayers())
    {
        Player* player = ref.GetSource();
        if (!player || IsBot(player))
            continue;

        Position const& nearest = *std::min_element(places.begin(), places.end(),
            [player](Position const& a, Position const& b)
            { return player->GetExactDist2dSq(&a) < player->GetExactDist2dSq(&b); });

        // The flag stays where it is until its place is done or another one is much nearer.
        auto const shown = _shownWays.find(player->GetGUID());
        if (shown != _shownWays.end())
        {
            bool const isOpen = std::any_of(places.begin(), places.end(),
                [shown](Position const& place) { return place.GetExactDist2d(&shown->second) < 1.0f; });
            if (isOpen && player->GetExactDist2d(&shown->second) < player->GetExactDist2d(&nearest) + muchNearer)
                continue;
        }

        _shownWays[player->GetGUID()] = nearest;

        WorldPacket data(SMSG_GOSSIP_POI, 4 + 4 + 4 + 4 + 4 + name.size() + 1);
        data << uint32(flags);
        data << float(nearest.GetPositionX());
        data << float(nearest.GetPositionY());
        data << uint32(ICON_POI_REDFLAG);
        data << uint32(0);
        data << name;
        player->SendDirectMessage(&data);
    }
}

void ScenarioInstance::StartCountdown(uint32 worldState, Seconds time, std::function<void()> action)
{
    StopCountdown();
    _countdownWorldState = worldState;
    _countdownTime = uint32(Milliseconds(time).count());
    _countdownAction = std::move(action);
    ShowWorldState(worldState, uint32(time.count()));
}

void ScenarioInstance::SkipCountdown()
{
    // The action may start the next countdown.
    std::function<void()> const action = std::move(_countdownAction);
    StopCountdown();
    if (action)
        action();
}

void ScenarioInstance::StopCountdown()
{
    _countdownAction = nullptr;
    if (_countdownWorldState)
        ShowWorldState(_countdownWorldState, 0);

    _countdownWorldState = 0;
    _countdownTime = 0;
}

void ScenarioInstance::UpdateCountdown(uint32 diff)
{
    if (!_countdownAction || !GetAnyPlayer() || !IsEverybodyAlive())
        return;

    if (_countdownTime <= diff)
    {
        SkipCountdown();
        return;
    }

    _countdownTime -= diff;
    ShowWorldState(_countdownWorldState, (_countdownTime + IN_MILLISECONDS - 1) / IN_MILLISECONDS);
}

Player* ScenarioInstance::GetAnyPlayer() const
{
    for (auto const& ref : instance->GetPlayers())
        if (Player* player = ref.GetSource())
            if (player->IsAlive() && !player->IsGameMaster())
                return player;

    return nullptr;
}

bool ScenarioInstance::IsEverybodyAlive() const
{
    for (auto const& ref : instance->GetPlayers())
        if (Player* player = ref.GetSource())
            if (!player->IsAlive() && !player->IsGameMaster())
                return false;

    return true;
}

void ScenarioInstance::ReviveFallen()
{
    if (IsEverybodyAlive() || !CanRevive())
    {
        _fallenTime = 0;
        return;
    }

    _fallenTime += CheckInterval;
    if (_fallenTime < ReviveDelay)
        return;

    _fallenTime = 0;
    instance->DoForAllPlayers([this](Player* player)
    {
        if (player->IsAlive() || player->IsGameMaster() || player->GetMovementMgr().IsBeingTeleported())
            return;

        player->ResurrectPlayer(1.0f);
        player->SpawnCorpseBones();
        player->NearTeleportTo(_checkpoint.GetPositionX(), _checkpoint.GetPositionY(), _checkpoint.GetPositionZ(),
            _checkpoint.GetOrientation());
    });
}

void ScenarioInstance::AddGroupSizeHealth(Creature* creature)
{
    float const fullHealth = creature->GetFlatModifierValue(UNIT_MOD_HEALTH, BASE_VALUE);
    if (fullHealth <= 0.0f)
        return;

    if (_fullHealth.try_emplace(creature->GetGUID(), fullHealth).second)
        ApplyGroupSizeHealth(creature, fullHealth);
}

void ScenarioInstance::UpdateGroupSizeHealth()
{
    for (auto const& [guid, fullHealth] : _fullHealth)
        if (Creature* creature = instance->GetCreature(guid))
            if (creature->IsAlive() && !creature->IsInCombat())
                ApplyGroupSizeHealth(creature, fullHealth);
}

void ScenarioInstance::ApplyGroupSizeHealth(Creature* creature, float fullHealth) const
{
    // The first creatures are there before the first player.
    uint32 const players = std::clamp<uint32>(instance->GetPlayersCountExceptGMs(), 1, ScenarioMaxPlayers);
    float const health = std::round(fullHealth * HealthShare[players - 1]);
    if (creature->GetFlatModifierValue(UNIT_MOD_HEALTH, BASE_VALUE) == health)
        return;

    float const pct = creature->GetHealthPct();
    uint32 const oldMaxHealth = creature->GetMaxHealth();
    creature->SetCreateHealth(uint32(health));
    creature->SetStatFlatModifier(UNIT_MOD_HEALTH, BASE_VALUE, health);
    creature->UpdateMaxHealth();
    creature->SetHealth(std::max<uint32>(1, CalculatePct(creature->GetMaxHealth(), pct)));
    creature->ScalePlayerDamageReq(oldMaxHealth, creature->GetMaxHealth());
}
}

class npc_dc_scenario_guide : public CreatureScript
{
public:
    npc_dc_scenario_guide() : CreatureScript("npc_dc_scenario_guide") { }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        ScenarioGuide const* guide = FindGuide(creature->GetEntry());
        if (!guide)
            return false;

        player->PrepareGossipMenu(creature, creature->GetGossipMenuId(), true);
        if (creature->GetMapId() == guide->Map)
            AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Take me back.", GOSSIP_SENDER_MAIN, ActionLeave);
        else
            AddGossipItemFor(player, GOSSIP_ICON_BATTLE, guide->Offer, GOSSIP_SENDER_MAIN, ActionEnter);

        DCPandaria::SendGossipMenuWithQuests(player, creature);
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
    {
        ScenarioGuide const* guide = FindGuide(creature->GetEntry());
        if (!guide || (action != ActionEnter && action != ActionLeave))
            return false;

        CloseGossipMenuFor(player);
        ChatHandler handler(player->GetSession());
        if (!CanTravel(player))
        {
            handler.SendNotification("You cannot do that now.");
            return true;
        }

        if (action == ActionLeave)
        {
            Travel(player, guide->Outside, 0);
            return true;
        }

        if (player->GetLevel() < guide->MinLevel)
        {
            handler.SendNotification("You must be level {}.", guide->MinLevel);
            return true;
        }

        if (Group const* group = player->GetGroup())
        {
            if (group->GetMembersCount() > DCPandaria::ScenarioMaxPlayers)
            {
                handler.SendNotification("A scenario takes at most {} players.", DCPandaria::ScenarioMaxPlayers);
                return true;
            }

            // The quests give no credit in a raid group.
            if (group->isRaidGroup())
            {
                handler.SendNotification("A raid group cannot enter a scenario.");
                return true;
            }
        }

        ForgetFinishedCopy(player, guide->Map);
        Travel(player, WorldLocation(guide->Map, guide->Inside), guide->MinLevel);
        return true;
    }
};

void AddSC_dc_pandaria_scenario()
{
    new npc_dc_scenario_guide();
}
