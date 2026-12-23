/*
 * DarkChaos Cross-System Event Bus Implementation
 *
 * Author: DarkChaos Development Team
 * Date: January 2026
 */

#include "EventBus.h"
#include "Creature.h"
#include "GameTime.h"
#include "Log.h"
#include "Player.h"
#include <algorithm>

namespace DarkChaos
{
namespace CrossSystem
{
    // =========================================================================
    // EventBus Implementation
    // =========================================================================

    EventBus* EventBus::instance()
    {
        static EventBus instance;
        return &instance;
    }

    // =========================================================================
    // Subscription Management
    // =========================================================================

    void EventBus::Subscribe(IEventHandler* handler, EventType eventType, uint8 priority)
    {
        if (!handler || eventType == EventType::None)
            return;

        std::lock_guard<std::mutex> lock(mutex_);

        EventSubscription sub;
        sub.handler = handler;
        sub.priority = priority;

        subscriptions_[eventType].push_back(sub);

        // Sort by priority
        std::sort(subscriptions_[eventType].begin(), subscriptions_[eventType].end(),
            [](EventSubscription const& a, EventSubscription const& b) {
                return a.priority < b.priority;
            });

        RefreshSubscriberFlags();
    }

    void EventBus::SubscribeMultiple(IEventHandler* handler, std::vector<EventType> const& eventTypes, uint8 priority)
    {
        for (EventType type : eventTypes)
        {
            Subscribe(handler, type, priority);
        }
    }

    void EventBus::SubscribeHandler(IEventHandler* handler)
    {
        if (!handler)
            return;

        auto events = handler->GetSubscribedEvents();
        SubscribeMultiple(handler, events, handler->GetPriority());
    }

    void EventBus::UnsubscribeHandler(IEventHandler* handler)
    {
        if (!handler)
            return;

        std::lock_guard<std::mutex> lock(mutex_);

        for (auto& [type, subs] : subscriptions_)
        {
            subs.erase(
                std::remove_if(subs.begin(), subs.end(),
                    [handler](EventSubscription const& s) {
                        return s.handler == handler;
                    }),
                subs.end());
        }

        RefreshSubscriberFlags();
    }

    // =========================================================================
    // Event Publishing
    // =========================================================================

    void EventBus::Publish(EventData const& event)
    {
        if (!HasSubscribers(event.type))
            return;

        for (EventSubscription const& sub : GetHandlersForEvent(event.type))
        {
            try
            {
                sub.handler->OnEvent(event);
            }
            catch (std::exception const& e)
            {
                LOG_ERROR("dc.crosssystem.events", "Exception in event handler {}: {}",
                          sub.handler->GetSystemName(), e.what());
            }
        }
    }

    void EventBus::PublishSimple(EventType type, ObjectGuid playerGuid, uint32 mapId,
                                 uint32 instanceId)
    {
        EventData event;
        event.type = type;
        event.timestamp = GameTime::GetGameTime().count();
        event.playerGuid = playerGuid;
        event.mapId = mapId;
        event.instanceId = instanceId;

        Publish(event);
    }

    // PublishAsync()/ProcessAsyncEvents() lived here. Nothing ever called
    // PublishAsync, so the queue was permanently empty while
    // CrossSystemManager::Update() drained it every 100 ms - a lock acquisition
    // per tick to find nothing. Removed Aug 2026; every publisher is
    // synchronous. If async dispatch is genuinely needed later, add it with a
    // caller in the same change.

    // =========================================================================
    // Typed Event Publishers
    // =========================================================================

    void EventBus::PublishCreatureKill(Player* player, Creature* creature, bool isBoss,
                                       uint8 keystoneLevel, uint32 partySize)
    {
        EventType const type = isBoss ? EventType::BossKill : EventType::CreatureKill;
        if (!player || !creature || !HasSubscribers(type))
            return;

        auto event = std::make_unique<CreatureKillEvent>();
        event->type = type;
        event->timestamp = GameTime::GetGameTime().count();
        event->playerGuid = player->GetGUID();
        event->mapId = player->GetMapId();
        event->instanceId = player->GetInstanceId();
        event->creatureEntry = creature->GetEntry();
        event->isBoss = isBoss;
        event->isRare = creature->isWorldBoss();  // Simplification
        event->isElite = creature->isElite();
        event->keystoneLevel = keystoneLevel;
        event->partySize = partySize;

        Publish(*event);
    }

    void EventBus::PublishDungeonComplete(DungeonCompleteEvent const& event)
    {
        Publish(event);
    }

    void EventBus::PublishQuestComplete(Player* player, uint32 questId, bool isDaily, bool isWeekly)
    {
        EventType const type = isDaily ? EventType::DailyQuestComplete
                             : (isWeekly ? EventType::WeeklyQuestComplete : EventType::QuestComplete);
        if (!player || !HasSubscribers(type))
            return;

        auto event = std::make_unique<QuestCompleteEvent>();
        event->type = type;
        event->timestamp = GameTime::GetGameTime().count();
        event->playerGuid = player->GetGUID();
        event->mapId = player->GetMapId();
        event->instanceId = player->GetInstanceId();
        event->questId = questId;
        event->isDaily = isDaily;
        event->isWeekly = isWeekly;

        Publish(*event);
    }

    void EventBus::PublishItemUpgrade(Player* player, uint32 itemGuid, uint32 itemEntry,
                                      uint8 fromLevel, uint8 toLevel, uint8 tierId,
                                      uint32 tokensCost, uint32 essenceCost)
    {
        if (!player)
            return;

        auto event = std::make_unique<ItemUpgradeEvent>();
        event->type = EventType::ItemUpgraded;
        event->timestamp = GameTime::GetGameTime().count();
        event->playerGuid = player->GetGUID();
        event->mapId = player->GetMapId();
        event->instanceId = player->GetInstanceId();
        event->itemGuid = itemGuid;
        event->itemEntry = itemEntry;
        event->fromLevel = fromLevel;
        event->toLevel = toLevel;
        event->tierId = tierId;
        event->tokensCost = tokensCost;
        event->essenceCost = essenceCost;

        Publish(*event);
    }

    void EventBus::PublishPrestige(Player* player, uint8 fromPrestige, uint8 toPrestige,
                                   uint8 fromLevel, bool keptGear)
    {
        if (!player)
            return;

        auto event = std::make_unique<PrestigeEvent>();
        event->type = EventType::PlayerPrestige;
        event->timestamp = GameTime::GetGameTime().count();
        event->playerGuid = player->GetGUID();
        event->mapId = player->GetMapId();
        event->instanceId = player->GetInstanceId();
        event->fromPrestige = fromPrestige;
        event->toPrestige = toPrestige;
        event->fromLevel = fromLevel;
        event->keptGear = keptGear;

        Publish(*event);
    }

    void EventBus::PublishVaultClaim(Player* player, uint32 seasonId, uint8 slotClaimed,
                                     uint32 itemId, uint32 tokens, uint32 essence)
    {
        if (!player)
            return;

        auto event = std::make_unique<VaultClaimEvent>();
        event->type = EventType::VaultClaimed;
        event->timestamp = GameTime::GetGameTime().count();
        event->playerGuid = player->GetGUID();
        event->mapId = player->GetMapId();
        event->instanceId = player->GetInstanceId();
        event->seasonId = seasonId;
        event->slotClaimed = slotClaimed;
        event->itemId = itemId;
        event->tokensClaimed = tokens;
        event->essenceClaimed = essence;

        Publish(*event);
    }

    void EventBus::PublishFeatureUsed(Player* player, FeatureKind kind, uint32 value)
    {
        if (!player)
            return;

        FeatureUsedEvent event;
        event.type = EventType::FeatureUsed;
        event.timestamp = GameTime::GetGameTime().count();
        event.playerGuid = player->GetGUID();
        event.mapId = player->GetMapId();
        event.instanceId = player->GetInstanceId();
        event.kind = kind;
        event.value = value;

        Publish(event);
    }

    // =========================================================================
    // Private Helpers
    // =========================================================================

    std::vector<EventSubscription> EventBus::GetHandlersForEvent(EventType type)
    {
        std::lock_guard<std::mutex> lock(mutex_);

        auto it = subscriptions_.find(type);
        if (it == subscriptions_.end())
            return {};

        return it->second;
    }

    void EventBus::RefreshSubscriberFlags()
    {
        for (auto const& [type, subs] : subscriptions_)
        {
            std::size_t const index = static_cast<std::size_t>(type);
            if (index < hasSubscribers_.size())
                hasSubscribers_[index].store(!subs.empty(), std::memory_order_release);
        }
    }

} // namespace CrossSystem
} // namespace DarkChaos
