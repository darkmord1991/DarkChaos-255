/*
 * DarkChaos Cross-System Event Bus
 *
 * Provides a publish-subscribe event system for cross-system communication.
 * Systems register as handlers for specific event types and receive
 * notifications when those events occur.
 *
 * Features:
 * - Type-safe event data
 * - Priority-based handler ordering
 * - Synchronous event dispatch
 *
 * Author: DarkChaos Development Team
 * Date: January 2026
 */

#pragma once

#include "DC/CrossSystem/CrossSystemCore.h"
#include <array>
#include <atomic>
#include <functional>
#include <memory>
#include <mutex>
#include <unordered_map>
#include <vector>

namespace DarkChaos
{
namespace CrossSystem
{
    // =========================================================================
    // Event Subscription
    // =========================================================================

    struct EventSubscription
    {
        IEventHandler* handler = nullptr;
        uint8 priority = 100;       // Lower = earlier
    };

    // =========================================================================
    // Event Bus Class
    // =========================================================================

    class EventBus
    {
    public:
        static EventBus* instance();

        // =====================================================================
        // Subscription Management
        // =====================================================================

        // Subscribe a handler to receive specific events
        void Subscribe(IEventHandler* handler, EventType eventType, uint8 priority = 100);

        // Subscribe to multiple event types
        void SubscribeMultiple(IEventHandler* handler, std::vector<EventType> const& eventTypes, uint8 priority = 100);

        // Subscribe handler to all events it declares interest in
        void SubscribeHandler(IEventHandler* handler);

        // Unsubscribe all subscriptions for a handler
        void UnsubscribeHandler(IEventHandler* handler);

        // =====================================================================
        // Event Publishing
        // =====================================================================

        // Publish an event synchronously (blocks until all handlers complete).
        //
        // Handlers are invoked with mutex_ RELEASED, so a handler may publish
        // or subscribe without deadlocking. The consequence is that subscribers
        // must outlive the bus or unsubscribe before they are destroyed - a
        // handler destroyed concurrently with a Publish in flight would be
        // called through a dangling pointer. Today every Subscribe/Unsubscribe
        // happens at startup/shutdown, which satisfies this; keep it that way.
        void Publish(EventData const& event);

        // Lock-free. Publishers on hot paths test this first, so an event nobody listens to costs one load.
        bool HasSubscribers(EventType type) const
        {
            std::size_t const index = static_cast<std::size_t>(type);
            return index < hasSubscribers_.size() && hasSubscribers_[index].load(std::memory_order_acquire);
        }

        // Publish with specific event type (convenience for simple events)
        void PublishSimple(EventType type, ObjectGuid playerGuid, uint32 mapId = 0,
                          uint32 instanceId = 0);

        // =====================================================================
        // Typed Event Publishers
        // =====================================================================

        void PublishCreatureKill(Player* player, Creature* creature, bool isBoss = false,
                                 uint8 keystoneLevel = 0, uint32 partySize = 1);

        void PublishDungeonComplete(DungeonCompleteEvent const& event);

        void PublishQuestComplete(Player* player, uint32 questId, bool isDaily = false, bool isWeekly = false);

        void PublishItemUpgrade(Player* player, uint32 itemGuid, uint32 itemEntry,
                               uint8 fromLevel, uint8 toLevel, uint8 tierId,
                               uint32 tokensCost, uint32 essenceCost);

        void PublishPrestige(Player* player, uint8 fromPrestige, uint8 toPrestige,
                            uint8 fromLevel, bool keptGear);

        void PublishVaultClaim(Player* player, uint32 seasonId, uint8 slotClaimed,
                              uint32 itemId, uint32 tokens, uint32 essence);

        void PublishFeatureUsed(Player* player, FeatureKind kind, uint32 value = 0);

    private:
        EventBus() = default;

        // Get sorted handlers for an event type
        std::vector<EventSubscription> GetHandlersForEvent(EventType type);

        // Call with mutex_ held, after every change to subscriptions_.
        void RefreshSubscriberFlags();

        // Subscription storage (eventType -> subscriptions)
        std::unordered_map<EventType, std::vector<EventSubscription>> subscriptions_;
        std::array<std::atomic<bool>, static_cast<std::size_t>(EventType::Max)> hasSubscribers_{};

        std::mutex mutex_;
    };

    // Convenience inline
    inline EventBus* GetEventBus()
    {
        return EventBus::instance();
    }

} // namespace CrossSystem
} // namespace DarkChaos
