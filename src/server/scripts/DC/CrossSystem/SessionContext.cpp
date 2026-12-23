/*
 * DarkChaos Cross-System Session Context Implementation
 *
 * Author: DarkChaos Development Team
 * Date: January 2026
 */

#include "SessionContext.h"
#include "Log.h"
#include "Player.h"

namespace DarkChaos
{
namespace CrossSystem
{
    // =========================================================================
    // SessionContext Implementation
    // =========================================================================

    SessionContext::SessionContext(ObjectGuid playerGuid)
        : playerGuid_(playerGuid)
    {
    }

    SessionContext::~SessionContext() = default;

    // =========================================================================
    // Active Content State
    // =========================================================================

    void SessionContext::SetActiveContent(ContentType type, ContentDifficulty difficulty,
                                          uint32 mapId, uint32 instanceId, uint8 keystoneLevel)
    {
        std::lock_guard<std::mutex> lock(mutex_);

        activeContent_.type = type;
        activeContent_.difficulty = difficulty;
        activeContent_.mapId = mapId;
        activeContent_.instanceId = instanceId;
        activeContent_.keystoneLevel = keystoneLevel;

        LOG_DEBUG("dc.crosssystem", "Session {} entered content: type={}, map={}, keystone={}",
                  playerGuid_.GetCounter(), static_cast<uint8>(type), mapId, keystoneLevel);
    }

    RewardContext SessionContext::BuildRewardContext(SystemId sourceSystem, EventType triggerEvent,
                                                     uint32 sourceId, std::string const& sourceName) const
    {
        std::lock_guard<std::mutex> lock(mutex_);

        RewardContext ctx;
        ctx.playerGuid = playerGuid_;
        ctx.sourceSystem = sourceSystem;
        ctx.triggerEvent = triggerEvent;
        ctx.contentType = activeContent_.type;
        ctx.difficulty = activeContent_.difficulty;
        ctx.mapId = activeContent_.mapId;
        ctx.instanceId = activeContent_.instanceId;
        ctx.sourceId = sourceId;
        ctx.sourceName = sourceName;
        ctx.keystoneLevel = activeContent_.keystoneLevel;

        return ctx;
    }

    // =========================================================================
    // SessionManager Implementation
    // =========================================================================

    SessionManager* SessionManager::instance()
    {
        static SessionManager instance;
        return &instance;
    }

    SessionContext* SessionManager::GetSession(ObjectGuid guid)
    {
        std::lock_guard<std::mutex> lock(mutex_);

        auto it = sessions_.find(guid.GetCounter());
        if (it != sessions_.end())
            return it->second.get();

        return nullptr;
    }

    SessionContext* SessionManager::GetSession(Player* player)
    {
        if (!player)
            return nullptr;

        return GetSession(player->GetGUID());
    }

    SessionContext* SessionManager::CreateSession(Player* player)
    {
        if (!player)
            return nullptr;

        std::lock_guard<std::mutex> lock(mutex_);

        ObjectGuid guid = player->GetGUID();
        auto& session = sessions_[guid.GetCounter()];

        if (!session)
        {
            session = std::make_unique<SessionContext>(guid);

            LOG_DEBUG("dc.crosssystem", "Created session for player {} ({})",
                      player->GetName(), guid.GetCounter());
        }

        return session.get();
    }

    void SessionManager::DestroySession(ObjectGuid guid)
    {
        std::lock_guard<std::mutex> lock(mutex_);

        auto it = sessions_.find(guid.GetCounter());
        if (it != sessions_.end())
        {
            LOG_DEBUG("dc.crosssystem", "Destroyed session for player {}", guid.GetCounter());
            sessions_.erase(it);
        }
    }

} // namespace CrossSystem
} // namespace DarkChaos
