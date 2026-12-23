/*
 * DarkChaos QoL - Looter Pet (v2)
 *
 * Binds looter role to an active companion
 * (pet/demon/guardian/charm or summoned critter companion)
 * and periodically triggers AoE loot.
 * No helper summon is created in this mode.
 */

#include "ScriptMgr.h"
#include "Player.h"
#include "Pet.h"
#include "Unit.h"
#include "TemporarySummon.h"
#include "CommandScript.h"
#include "Chat.h"
#include "Config.h"
#include "Log.h"
#include "ObjectAccessor.h"
#include "DC/AddonExtension/dc_addon_namespace.h"
#include "DC/MythicPlus/dc_mythicplus_run_manager.h"

#include <atomic>
#include <mutex>
#include <unordered_map>

using namespace Acore::ChatCommands;

namespace DCAoELootExt
{
    bool IsPlayerAoELootEnabled(ObjectGuid playerGuid);
    void ReloadAoELootConfig();
    uint8 GetPlayerMinQuality(ObjectGuid playerGuid);
    bool GetPlayerGoldOnly(ObjectGuid playerGuid);
    bool GetLooterPetPathfindingEnabled();
    void SetLooterPetPathfindingEnabled(bool value);
    bool GetLooterPetPathAllowIncomplete();
    void SetLooterPetPathAllowIncomplete(bool value);
    bool GetLooterPetPathRejectShortcut();
    void SetLooterPetPathRejectShortcut(bool value);
    float GetLooterPetPathMaxLength();
    uint32 GetLooterPetPathMaxChecks();
    bool TriggerLooterPetLootPulse(Player* player, WorldObject* searchAnchor);
}

namespace
{

struct LooterPetConfig
{
    bool enabled = true;
    bool allowInCombat = false;
    uint32 pulseMs = 1500;
    bool fallbackToPlayerAnchor = true;
    bool companionLeashEnable = true;
    float companionMaxDistance = 45.0f;

    void Load()
    {
        enabled = sConfigMgr->GetOption<bool>("AoELoot.LooterPet.Enable", true);
        allowInCombat = sConfigMgr->GetOption<bool>(
            "AoELoot.LooterPet.AllowInCombat", false);
        pulseMs = sConfigMgr->GetOption<uint32>(
            "AoELoot.LooterPet.PulseMs", 1500);
        fallbackToPlayerAnchor = sConfigMgr->GetOption<bool>(
            "AoELoot.LooterPet.FallbackToPlayerAnchor", true);
        companionLeashEnable = sConfigMgr->GetOption<bool>(
            "AoELoot.LooterPet.CompanionLeash.Enable", true);
        companionMaxDistance = sConfigMgr->GetOption<float>(
            "AoELoot.LooterPet.CompanionLeash.MaxDistance", 45.0f);

        // Autonomous looter behavior is intentionally out-of-combat only.
        if (allowInCombat)
        {
            LOG_WARN("scripts.dc", "AoELoot.LooterPet.AllowInCombat=1 is ignored; autonomous looter pulses are forced out-of-combat.");
            allowInCombat = false;
        }

        if (pulseMs < 500)
            pulseMs = 500;
        if (pulseMs > 10000)
            pulseMs = 10000;
        if (companionMaxDistance < 5.0f)
            companionMaxDistance = 5.0f;
        if (companionMaxDistance > 150.0f)
            companionMaxDistance = 150.0f;
    }
};

struct LooterPetState
{
    bool enabled = false;
    uint32 elapsedMs = 0;
    ObjectGuid boundCompanionGuid;
};

static LooterPetConfig sLooterPetConfig;
static std::unordered_map<ObjectGuid, LooterPetState> sLooterPetStates;

// Map::Update() - and therefore OnPlayerUpdate and OnPlayerMapChanged - runs on
// several threads at once (MapUpdate.Threads),
// while enable/disable and logout mutate this map from the world thread. An
// unsynchronised find() racing an operator[] insert is undefined behaviour, so
// every access below is guarded.
//
// The lock is never held across engine calls (companion lookup, loot release,
// chat). OnPlayerUpdate instead snapshots the entry, does its work on the copy,
// and writes the two mutable fields back - see LooterPetStateWriteBack. If the
// entry disappears mid-tick (logout, disable) the write-back simply finds
// nothing and does not resurrect it.
static std::mutex sLooterPetStatesMutex;

// sLooterPetStates.size(), readable without the lock. The hooks run for every player on every
// update, and the map is empty until somebody switches the feature on.
static std::atomic<uint32> sLooterPetStateCount{ 0 };

// Bots never switch it on (only the chat command and the addon do), so they never pay for the lock.
static bool MayHaveLooterPetState(Player* player)
{
    return sLooterPetStateCount.load(std::memory_order_relaxed) && !DCAddon::IsBotRecipient(player);
}

// Writes a snapshotted entry's companion binding back on scope exit, so the
// pulse path can keep its many early returns without repeating the lock dance
// at each one. `enabled` is deliberately not written back: only the
// enable/disable and logout paths own that field. `elapsedMs` is not written
// back either - the pulse gate in OnPlayerUpdate advances and resets it under
// the same lock it takes to snapshot, so this must not stomp it afterwards.
struct LooterPetStateWriteBack
{
    ObjectGuid guid;
    LooterPetState const& state;

    ~LooterPetStateWriteBack()
    {
        std::lock_guard<std::mutex> lock(sLooterPetStatesMutex);
        auto it = sLooterPetStates.find(guid);
        if (it == sLooterPetStates.end())
            return;   // disabled or logged out mid-tick - do not resurrect

        it->second.boundCompanionGuid = state.boundCompanionGuid;
    }
};

static bool IsLooterPetEnabled(ObjectGuid guid)
{
    std::lock_guard<std::mutex> lock(sLooterPetStatesMutex);
    auto it = sLooterPetStates.find(guid);
    return it != sLooterPetStates.end() && it->second.enabled;
}

static Unit* GetActiveLooterCompanion(Player* player)
{
    if (!player || !player->IsInWorld())
        return nullptr;

    if (Pet* pet = player->GetPet())
    {
        if (pet->IsInWorld() && pet->IsAlive())
            return pet;
    }

    if (Guardian* guardian = player->GetGuardianPet())
    {
        if (guardian->IsInWorld() && guardian->IsAlive())
            return guardian;
    }

    if (Unit* charm = player->GetCharm())
    {
        if (charm->IsInWorld() && charm->IsAlive() &&
            charm->GetCharmerOrOwnerGUID() == player->GetGUID() &&
            (charm->IsPet() || charm->IsGuardian() ||
             charm->IsControlledByPlayer()))
        {
            return charm;
        }
    }

    if (Unit* critter = ObjectAccessor::GetUnit(*player, player->GetCritterGUID()))
    {
        if (critter->IsInWorld() && critter->IsAlive())
            return critter;
    }

    return nullptr;
}

// Hand the companion back to following its owner once a loot walk is done.
//
// The loot pulse pushes MovePoint(9001) onto the companion
// (dc_aoeloot_unified.cpp, MoveCompanionTowardTarget). MovePoint takes
// MOTION_SLOT_ACTIVE, which evicts the pet's follow generator - and PetAI does
// not repair it, because its COMMAND_FOLLOW branch only re-issues MoveFollow
// when the CONTROLLED slot is free and CharmInfo still reports the pet as
// following. So the pet walked to the first corpse and stayed there forever.
//
// Restoring here rather than in the pulse keeps the visual: the pet walks over,
// loots, and only then returns. Guarded so it reclaims nothing but the movement
// this system issued.
static void RestoreCompanionFollow(Player* player, Unit* companion)
{
    if (!player || !companion || !companion->IsAlive())
        return;

    Creature* creature = companion->ToCreature();
    if (!creature)
        return;

    // Only our own MovePoint - never an idle, chase, or scripted generator.
    if (creature->GetMotionMaster()->GetCurrentMovementGeneratorType() != POINT_MOTION_TYPE)
        return;

    // Let it finish walking to the corpse before calling it back.
    if (!creature->IsStopped())
        return;

    // Fighting pets keep their own movement.
    if (creature->IsInCombat())
        return;

    // A pet told to stay put stays put.
    if (CharmInfo* charmInfo = creature->GetCharmInfo())
        if (charmInfo->HasCommandState(COMMAND_STAY))
            return;

    creature->GetMotionMaster()->Clear();
    creature->GetMotionMaster()->MoveFollow(player, PET_FOLLOW_DIST,
        creature->GetFollowAngle());
}

static void SetLooterPetEnabled(Player* player, bool enabled)
{
    if (!player)
        return;

    std::lock_guard<std::mutex> lock(sLooterPetStatesMutex);

    if (!enabled)
    {
        sLooterPetStates.erase(player->GetGUID());
        sLooterPetStateCount = uint32(sLooterPetStates.size());
        return;
    }

    LooterPetState& state = sLooterPetStates[player->GetGUID()];
    sLooterPetStateCount = uint32(sLooterPetStates.size());
    state.enabled = true;
    state.elapsedMs = 0;
    state.boundCompanionGuid.Clear();
}

} // namespace

class DCLooterPetPlayerScript : public PlayerScript
{
public:
    DCLooterPetPlayerScript() : PlayerScript("DCLooterPetPlayerScript",
    {
        PLAYERHOOK_ON_LOGOUT, PLAYERHOOK_ON_MAP_CHANGED, PLAYERHOOK_ON_UPDATE
    }) { }

    void OnPlayerLogout(Player* player) override
    {
        if (!player)
            return;

        std::lock_guard<std::mutex> lock(sLooterPetStatesMutex);
        sLooterPetStates.erase(player->GetGUID());
        sLooterPetStateCount = uint32(sLooterPetStates.size());
    }

    void OnPlayerMapChanged(Player* player) override
    {
        if (!player || !MayHaveLooterPetState(player))
            return;

        std::lock_guard<std::mutex> lock(sLooterPetStatesMutex);
        auto it = sLooterPetStates.find(player->GetGUID());
        if (it == sLooterPetStates.end() || !it->second.enabled)
            return;

        it->second.boundCompanionGuid.Clear();
    }

    // Runs once per player per world tick, on whichever map-update thread owns
    // the player's map. Everything below the pulse gate
    // is therefore reached only once per PulseMs, not once per tick: the gate
    // used to sit at the very bottom, so a global mutex, a second global
    // recursive mutex inside IsMythicPlusActive(), a four-branch companion
    // lookup and a motion-master query all ran 20 times a second per player to
    // decide, almost always, to do nothing.
    void OnPlayerUpdate(Player* player, uint32 diff) override
    {
        if (!sLooterPetConfig.enabled || !player || !MayHaveLooterPetState(player))
            return;

        // Plain flag reads, no locks and no map lookups - cheapest gates first.
        // As before, none of these states advance the pulse timer.
        if (!player->IsAlive() || player->IsFlying())
            return;

        // Autonomous looter pulses are intentionally out-of-combat only.
        if (player->IsInCombat())
            return;

        // Snapshot and advance the timer under one lock, then release it:
        // everything below calls into the engine (companion lookup, loot
        // release, chat) and must not hold a global lock while doing so.
        //
        // The timer is consumed whether or not the pulse below actually fires.
        // A blocked attempt therefore waits another full interval instead of
        // re-running the expensive checks on every subsequent tick.
        LooterPetState state;
        bool pulseDue = false;
        {
            std::lock_guard<std::mutex> lock(sLooterPetStatesMutex);
            auto it = sLooterPetStates.find(player->GetGUID());
            if (it == sLooterPetStates.end() || !it->second.enabled)
                return;

            it->second.elapsedMs += diff;
            if (it->second.elapsedMs >= sLooterPetConfig.pulseMs)
            {
                it->second.elapsedMs = 0;
                pulseDue = true;
            }

            state = it->second;
        }

        // Reclaiming a companion that finished a loot walk stays on the per-tick
        // path so the pet does not idle at a corpse for up to a full interval.
        // Only a companion we bound ourselves can be mid-walk, so resolve the
        // stored guid directly rather than re-running the full lookup.
        if (state.boundCompanionGuid)
        {
            if (Unit* bound = ObjectAccessor::GetUnit(*player, state.boundCompanionGuid))
                RestoreCompanionFollow(player, bound);
        }

        if (!pulseDue)
            return;

        if (!DCAoELootExt::IsPlayerAoELootEnabled(player->GetGUID()))
            return;

        if (sMythicRuns->IsMythicPlusActive(player->GetMap()))
            return;

        if (ObjectGuid const lootGuid = player->GetLootGUID())
        {
            // A chest, node, fishing bobber or lockbox: that window is the player's own.
            if (!lootGuid.IsCreatureOrVehicle())
                return;

            Creature* lootCreature = player->GetMap()->GetCreature(lootGuid);
            if (lootCreature && lootCreature->HasDynamicFlag(UNIT_DYNFLAG_LOOTABLE))
                return;

            player->SendLootRelease(lootGuid);
        }

        // Publishes boundCompanionGuid back on every exit path below.
        LooterPetStateWriteBack writeBack{ player->GetGUID(), state };

        Unit* companion = GetActiveLooterCompanion(player);
        if (!companion)
        {
            state.boundCompanionGuid.Clear();
            return;
        }

        ObjectGuid const companionGuid = companion->GetGUID();
        if (state.boundCompanionGuid != companionGuid)
        {
            state.boundCompanionGuid = companionGuid;

            if (WorldSession* session = player->GetSession())
            {
                ChatHandler(session).PSendSysMessage(
                    "|cff00ff00[Looter Pet]|r New companion: {}",
                    companion->GetName());
            }
        }

        if (sLooterPetConfig.companionLeashEnable &&
            companion->GetDistance(player) > sLooterPetConfig.companionMaxDistance)
        {
            return;
        }

        bool const didLoot = DCAoELootExt::TriggerLooterPetLootPulse(player, companion);
        if (!didLoot && sLooterPetConfig.fallbackToPlayerAnchor)
            DCAoELootExt::TriggerLooterPetLootPulse(player, player);
    }
};

class DCLooterPetCommandScript : public CommandScript
{
public:
    DCLooterPetCommandScript() : CommandScript("DCLooterPetCommandScript") { }

    ChatCommandTable GetCommands() const override
    {
        // fallback, leash, leashdist and the path* switches write the realm-wide
        // looter-pet config every player shares, not a per-player setting.
        static ChatCommandTable looterPetTable =
        {
            { "toggle", HandleToggle, SEC_PLAYER, Console::No },
            { "on", HandleOn, SEC_PLAYER, Console::No },
            { "off", HandleOff, SEC_PLAYER, Console::No },
            { "fallback", HandleFallback, SEC_GAMEMASTER, Console::No },
            { "leash", HandleLeash, SEC_GAMEMASTER, Console::No },
            { "leashdist", HandleLeashDistance, SEC_GAMEMASTER, Console::No },
            { "path", HandlePathfinding, SEC_GAMEMASTER, Console::No },
            { "pathincomplete", HandlePathIncomplete, SEC_GAMEMASTER, Console::No },
            { "pathshortcutreject", HandlePathShortcutReject, SEC_GAMEMASTER, Console::No },
            { "status", HandleStatus, SEC_PLAYER, Console::No },
            { "reload", HandleReload, SEC_ADMINISTRATOR, Console::No },
        };

        static ChatCommandTable commandTable =
        {
            { "looterpet", looterPetTable },
            { "lpet", looterPetTable },
        };

        return commandTable;
    }

    static bool HandleToggle(ChatHandler* handler, Optional<bool> enabled = {})
    {
        Player* player = handler->GetPlayer();
        if (!player)
            return true;

        bool const current = IsLooterPetEnabled(player->GetGUID());
        bool const next = enabled.value_or(!current);
        SetLooterPetEnabled(player, next);

        handler->PSendSysMessage(
            "|cff00ff00[Looter Pet]|r {}",
            next ? "Enabled" : "Disabled");

        if (!next)
            return true;

        if (Unit* companion = GetActiveLooterCompanion(player))
        {
            {
                std::lock_guard<std::mutex> lock(sLooterPetStatesMutex);
                auto stateIt = sLooterPetStates.find(player->GetGUID());
                if (stateIt != sLooterPetStates.end())
                    stateIt->second.boundCompanionGuid = companion->GetGUID();
            }

            handler->PSendSysMessage(
                "|cff00ff00[Looter Pet]|r Bound to companion: {}",
                companion->GetName());
        }
        else
        {
            handler->SendSysMessage(
                "|cff00ff00[Looter Pet]|r Waiting for an active companion "
                "(pet/demon/guardian/charm/companion pet).");
        }

        return true;
    }

    static bool HandleOn(ChatHandler* handler)
    {
        return HandleToggle(handler, true);
    }

    static bool HandleOff(ChatHandler* handler)
    {
        return HandleToggle(handler, false);
    }

    static bool HandleFallback(ChatHandler* handler, Optional<bool> enabled = {})
    {
        sLooterPetConfig.fallbackToPlayerAnchor = enabled.value_or(!sLooterPetConfig.fallbackToPlayerAnchor);
        handler->PSendSysMessage(
            "|cff00ff00[Looter Pet]|r Fallback anchor: {}",
            sLooterPetConfig.fallbackToPlayerAnchor ? "Player" : "Off");
        return true;
    }

    static bool HandleLeash(ChatHandler* handler, Optional<bool> enabled = {})
    {
        sLooterPetConfig.companionLeashEnable = enabled.value_or(!sLooterPetConfig.companionLeashEnable);
        handler->PSendSysMessage(
            "|cff00ff00[Looter Pet]|r Companion leash: {}",
            sLooterPetConfig.companionLeashEnable ? "On" : "Off");
        return true;
    }

    static bool HandleLeashDistance(ChatHandler* handler, float distance)
    {
        if (distance < 5.0f)
            distance = 5.0f;
        if (distance > 150.0f)
            distance = 150.0f;

        sLooterPetConfig.companionMaxDistance = distance;
        handler->PSendSysMessage(
            "|cff00ff00[Looter Pet]|r Companion leash distance: {:.1f} yd",
            sLooterPetConfig.companionMaxDistance);
        return true;
    }

    static bool HandlePathfinding(ChatHandler* handler, Optional<bool> enabled = {})
    {
        bool const next = enabled.value_or(!DCAoELootExt::GetLooterPetPathfindingEnabled());
        DCAoELootExt::SetLooterPetPathfindingEnabled(next);
        handler->PSendSysMessage(
            "|cff00ff00[Looter Pet]|r Pathfinding: {}",
            next ? "On" : "Off");
        return true;
    }

    static bool HandlePathIncomplete(ChatHandler* handler, Optional<bool> enabled = {})
    {
        bool const next = enabled.value_or(!DCAoELootExt::GetLooterPetPathAllowIncomplete());
        DCAoELootExt::SetLooterPetPathAllowIncomplete(next);
        handler->PSendSysMessage(
            "|cff00ff00[Looter Pet]|r Path incomplete: {}",
            next ? "Allowed" : "Rejected");
        return true;
    }

    static bool HandlePathShortcutReject(ChatHandler* handler, Optional<bool> enabled = {})
    {
        bool const next = enabled.value_or(!DCAoELootExt::GetLooterPetPathRejectShortcut());
        DCAoELootExt::SetLooterPetPathRejectShortcut(next);
        handler->PSendSysMessage(
            "|cff00ff00[Looter Pet]|r Path shortcut reject: {}",
            next ? "On" : "Off");
        return true;
    }

    static bool HandleStatus(ChatHandler* handler)
    {
        Player* player = handler->GetPlayer();
        if (!player)
            return true;

        bool enabled = false;
        {
            std::lock_guard<std::mutex> lock(sLooterPetStatesMutex);
            auto it = sLooterPetStates.find(player->GetGUID());
            enabled = it != sLooterPetStates.end() && it->second.enabled;
        }
        bool const aoeEnabled = DCAoELootExt::IsPlayerAoELootEnabled(player->GetGUID());
        bool const goldOnly = DCAoELootExt::GetPlayerGoldOnly(player->GetGUID());
        uint8 const minQuality = DCAoELootExt::GetPlayerMinQuality(player->GetGUID());
        bool const pathfindingEnabled = DCAoELootExt::GetLooterPetPathfindingEnabled();
        bool const allowIncomplete = DCAoELootExt::GetLooterPetPathAllowIncomplete();
        bool const rejectShortcut = DCAoELootExt::GetLooterPetPathRejectShortcut();
        float const maxPathLength = DCAoELootExt::GetLooterPetPathMaxLength();
        uint32 const maxPathChecks = DCAoELootExt::GetLooterPetPathMaxChecks();
        bool const moveMapsEnabled = sConfigMgr->GetOption<bool>("MoveMaps.Enable", false);
        bool const mythicPlusActive = sMythicRuns->IsMythicPlusActive(player->GetMap());
        Unit* companion = GetActiveLooterCompanion(player);

        handler->PSendSysMessage(
            "|cff00ff00[Looter Pet]|r State: {}",
            enabled ? "Enabled" : "Disabled");
        handler->PSendSysMessage(
            "|cff00ff00[Looter Pet]|r AoE Loot: {}",
            aoeEnabled ? "Enabled" : "Disabled");
        handler->PSendSysMessage(
            "|cff00ff00[Looter Pet]|r Mode: companion bound");
        handler->PSendSysMessage(
            "|cff00ff00[Looter Pet]|r Companion: {}",
            companion ? companion->GetName() : "None");
        handler->PSendSysMessage(
            "|cff00ff00[Looter Pet]|r Pulse: {} ms",
            sLooterPetConfig.pulseMs);
        handler->PSendSysMessage(
            "|cff00ff00[Looter Pet]|r Combat: Paused (autonomous only)");
        handler->PSendSysMessage(
            "|cff00ff00[Looter Pet]|r Gold-Only: {}",
            goldOnly ? "On" : "Off");
        handler->PSendSysMessage(
            "|cff00ff00[Looter Pet]|r Min Quality: {}",
            minQuality);
        handler->PSendSysMessage(
            "|cff00ff00[Looter Pet]|r Fallback anchor: {}",
            sLooterPetConfig.fallbackToPlayerAnchor ? "Player" : "Off");
        handler->PSendSysMessage(
            "|cff00ff00[Looter Pet]|r Companion leash: {} ({:.1f} yd)",
            sLooterPetConfig.companionLeashEnable ? "On" : "Off",
            sLooterPetConfig.companionMaxDistance);
        handler->PSendSysMessage(
            "|cff00ff00[Looter Pet]|r Pathfinding: {} (checks={}, maxLen={:.1f})",
            pathfindingEnabled ? "On" : "Off",
            maxPathChecks,
            maxPathLength);

        if (pathfindingEnabled)
        {
            handler->PSendSysMessage(
                "|cff00ff00[Looter Pet]|r Path rules: incomplete={}, shortcutReject={}",
                allowIncomplete ? "On" : "Off",
                rejectShortcut ? "On" : "Off");
        }

        if (!aoeEnabled)
            handler->SendSysMessage("|cffff9900[Looter Pet]|r AoE Loot is disabled. Enable with .lp enable");

        if (player->IsInCombat())
            handler->SendSysMessage("|cffff9900[Looter Pet]|r Pulse currently paused while in combat.");

        if (enabled && mythicPlusActive)
            handler->SendSysMessage("|cffff9900[Looter Pet]|r Pulse currently paused while Mythic+ run is active.");

        if (pathfindingEnabled && !moveMapsEnabled)
            handler->SendSysMessage("|cffff9900[Looter Pet]|r MoveMaps.Enable is off; pathfinding quality may be reduced.");

        if (enabled && !companion)
            handler->SendSysMessage("|cffff9900[Looter Pet]|r No active companion currently bound.");

        if (enabled)
            handler->SendSysMessage("|cffff9900[Looter Pet]|r Gold has no minimum threshold; any gold on eligible corpses is looted.");

        return true;
    }

    static bool HandleReload(ChatHandler* handler)
    {
        DCAoELootExt::ReloadAoELootConfig();
        sLooterPetConfig.Load();
        handler->SendSysMessage("Looter Pet and AoE config reloaded.");
        return true;
    }
};

class DCLooterPetWorldScript : public WorldScript
{
public:
    DCLooterPetWorldScript() : WorldScript("DCLooterPetWorldScript", { WORLDHOOK_ON_STARTUP }) { }

    void OnStartup() override
    {
        sLooterPetConfig.Load();
        LOG_INFO(
            "scripts.dc",
            "DC Looter Pet v2 initialized (enabled={}, pulse={}ms)",
            sLooterPetConfig.enabled ? "yes" : "no",
            sLooterPetConfig.pulseMs);
    }
};

// Public API consumed by the AOE addon-protocol handler (dc_addon_aoeloot.cpp)
// so addon opcodes drive the same state as the .lpet chat commands.
// Note: everything except the per-player enable mirrors the chat commands and
// mutates the server-wide looter-pet config.
namespace DCLooterPet
{
    void SetEnabledForPlayer(Player* player, bool enabled)
    {
        if (!player)
            return;

        SetLooterPetEnabled(player, enabled);
        if (!enabled)
            return;

        if (Unit* companion = GetActiveLooterCompanion(player))
        {
            std::lock_guard<std::mutex> lock(sLooterPetStatesMutex);
            auto stateIt = sLooterPetStates.find(player->GetGUID());
            if (stateIt != sLooterPetStates.end())
                stateIt->second.boundCompanionGuid = companion->GetGUID();
        }
    }

    bool IsEnabledForPlayer(Player* player)
    {
        return player && IsLooterPetEnabled(player->GetGUID());
    }

    void SetFallbackToPlayerAnchor(bool value)
    {
        sLooterPetConfig.fallbackToPlayerAnchor = value;
    }

    void SetCompanionLeashEnabled(bool value)
    {
        sLooterPetConfig.companionLeashEnable = value;
    }

    void SetCompanionLeashDistance(float value)
    {
        if (value < 5.0f)
            value = 5.0f;
        if (value > 150.0f)
            value = 150.0f;

        sLooterPetConfig.companionMaxDistance = value;
    }
}

void AddSC_dc_looter_pet_qol()
{
    sLooterPetConfig.Load();
    new DCLooterPetPlayerScript();
    new DCLooterPetCommandScript();
    new DCLooterPetWorldScript();
}
