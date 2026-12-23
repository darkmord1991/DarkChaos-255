/*
 * DarkChaos Cross-System Session Context
 *
 * Tracks per-player state across all DC systems during a play session.
 * Provides centralized access to player's current dungeon and difficulty.
 *
 * Author: DarkChaos Development Team
 * Date: January 2026
 */

#pragma once

#include "DC/CrossSystem/CrossSystemCore.h"
#include "ObjectGuid.h"
#include <memory>
#include <mutex>
#include <string>
#include <unordered_map>

namespace DarkChaos
{
namespace CrossSystem
{
    // =========================================================================
    // Active Content State
    // =========================================================================

    struct ActiveContentState
    {
        ContentType type = ContentType::None;
        ContentDifficulty difficulty = ContentDifficulty::None;
        uint32 mapId = 0;
        uint32 instanceId = 0;
        uint8 keystoneLevel = 0;      // For M+ dungeons
    };

    // =========================================================================
    // Session Context Class
    // =========================================================================

    class SessionContext
    {
    public:
        explicit SessionContext(ObjectGuid playerGuid);
        ~SessionContext();

        // Non-copyable
        SessionContext(SessionContext const&) = delete;
        SessionContext& operator=(SessionContext const&) = delete;

        // =====================================================================
        // Basic Info
        // =====================================================================

        ObjectGuid GetPlayerGuid() const { return playerGuid_; }

        // =====================================================================
        // Active Content State
        // =====================================================================

        ActiveContentState const& GetActiveContent() const { return activeContent_; }

        void SetActiveContent(ContentType type, ContentDifficulty difficulty,
                             uint32 mapId, uint32 instanceId, uint8 keystoneLevel = 0);

        // Build a RewardContext with current session state
        RewardContext BuildRewardContext(SystemId sourceSystem, EventType triggerEvent,
                                         uint32 sourceId = 0, std::string const& sourceName = "") const;

    private:
        ObjectGuid playerGuid_;

        ActiveContentState activeContent_;

        mutable std::mutex mutex_;
    };

    // =========================================================================
    // Session Manager
    // =========================================================================

    class SessionManager
    {
    public:
        static SessionManager* instance();

        // Get or create session for player
        SessionContext* GetSession(ObjectGuid guid);
        SessionContext* GetSession(Player* player);

        // Session lifecycle
        SessionContext* CreateSession(Player* player);
        void DestroySession(ObjectGuid guid);

    private:
        SessionManager() = default;

        std::unordered_map<ObjectGuid::LowType, std::unique_ptr<SessionContext>> sessions_;
        std::mutex mutex_;
    };

    // Convenience inline
    inline SessionContext* GetPlayerSession(Player* player)
    {
        return SessionManager::instance()->GetSession(player);
    }

} // namespace CrossSystem
} // namespace DarkChaos
