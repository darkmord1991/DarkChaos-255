#ifndef AZEROTHCORE_DC_PRESTIGE_API_H
#define AZEROTHCORE_DC_PRESTIGE_API_H

#include "Common.h"
#include <string>
#include <utility>
#include <vector>

class Player;

namespace PrestigeAPI
{
    // Core System
    bool IsEnabled();
    uint32 GetPrestigeLevel(Player* player);
    void SetPrestigeLevel(Player* player, uint32 level);
    uint32 GetMaxPrestigeLevel();
    uint32 GetRequiredLevel();
    uint32 GetStatBonusPercent();
    bool CanPrestige(Player* player);
    void ApplyPrestigeBuffs(Player* player);
    void RemovePrestigeBuffs(Player* player);
    // Re-reads the challenge stat bonus into the prestige aura already on the player.
    void RecalculatePrestigeBuffs(Player* player);
    // Tells the player why when it refuses.
    bool PerformPrestige(Player* player);
    // Why the player cannot prestige right now, or an empty string when they can. Covers the
    // requirements (CanPrestige) and the moment: alive, out of combat, not travelling, open world.
    std::string GetPrestigeRefusal(Player* player);
    // The level a prestige restarts this character at: Prestige.ResetLevel plus Head Start.
    uint32 GetRestartLevel(Player* player);
    // Prestige.FreshStart: a prestige also unlearns class spells above the restart level, unequips
    // gear the character can no longer use and makes completed zone quests and looted worldforged
    // pickups available again.
    bool IsFreshStartEnabled();

    // Challenges
    bool IsChallengesEnabled();
    bool StartChallenge(Player* player, uint8 challengeType, uint32 prestigeLevel);
    std::string GetChallengeName(uint8 challengeType);
    struct ActiveChallengeInfo
    {
        uint8 type;
        uint32 prestigeLevel;
    };
    std::vector<ActiveChallengeInfo> GetActiveChallenges(Player* player);
    uint32 GetTotalChallengeStatBonus(Player* player);
    bool IsIronEnabled();
    bool IsSpeedEnabled();
    bool IsSoloEnabled();

    // Alt Bonus
    bool IsAltBonusEnabled();
    uint32 GetAltBonusPercent(Player* player);
    // How many of an account's max-level characters count, and the XP percent for each. 0 when the bonus is off.
    uint32 GetAltBonusCharCount(uint32 maxLevelChars);
    uint32 GetAltBonusPercentPerChar();
    uint32 GetAccountMaxLevelCount(uint32 accountId);

    // Prestige Talents (dc_prestige_talents.cpp)
    // Modelled on the WoW Forever "Legacy" system. Points are earned ACCOUNT-WIDE from
    // two sources:
    //  - every prestige level on any character (Prestige.Talents.PointsPerPrestigeLevel)
    //  - "challenges" (feats on the client): Path of Chaos tasks that pay talent points
    //    (world.dc_path_tasks.reward_talent_points), counted once per account. While the
    //    Path's book carries none, achievements mapped to points in the legacy
    //    world.dc_prestige_talent_challenges instead
    // Every character spends that pool independently, up to Prestige.Talents.MaxSpentPoints.
    // The account total (spent or not) also unlocks the reward track
    // (world.dc_prestige_talent_rewards), claimed once per account.
    enum PrestigeTalentTree : uint8
    {
        PRESTIGE_TREE_ASCENSION = 0,
        PRESTIGE_TREE_FORTUNE   = 1,
        PRESTIGE_TREE_MIGHT     = 2,
        MAX_PRESTIGE_TREES      = 3
    };

    enum PrestigeTalentEffect : uint8
    {
        PRESTIGE_EFFECT_XP_KILL_PCT = 0,     // kill XP
        PRESTIGE_EFFECT_XP_QUEST_PCT,        // quest + exploration XP
        PRESTIGE_EFFECT_XP_ALL_PCT,          // every XP source
        PRESTIGE_EFFECT_RESET_LEVEL_BONUS,   // levels added to Prestige.ResetLevel
        PRESTIGE_EFFECT_REPUTATION_PCT,
        PRESTIGE_EFFECT_LOOT_GOLD_PCT,
        PRESTIGE_EFFECT_REPAIR_DISCOUNT_PCT,
        PRESTIGE_EFFECT_PROFESSION_CHANCE_PCT, // chance of +1 extra skill point
        PRESTIGE_EFFECT_DAMAGE_DONE_PCT,
        PRESTIGE_EFFECT_DAMAGE_TAKEN_PCT,    // damage taken reduction
        PRESTIGE_EFFECT_BOSS_DAMAGE_PCT,     // extra damage vs world/dungeon bosses
        PRESTIGE_EFFECT_KILL_RESTORE_PCT,    // % max health + mana on killing blow
        MAX_PRESTIGE_EFFECTS
    };

    constexpr uint8 MAX_PRESTIGE_TALENT_PREREQS = 2;

    struct PrestigeTalentDef
    {
        uint16 id;
        PrestigeTalentTree tree;
        uint8 row;                  // 1-based layout row (top to bottom)
        uint8 column;               // 1-based layout column (1-3)
        uint8 maxRank;
        // Talent ids this node hangs off (0 = unused). The node unlocks once ANY of
        // them is at max rank; a node without prereqs is always available.
        uint16 prereqs[MAX_PRESTIGE_TALENT_PREREQS];
        PrestigeTalentEffect effect;
        float valuePerRank;
        char const* name;
        char const* description;    // "{v}" is replaced client-side with rank * valuePerRank
        char const* icon;
    };

    // One source of talent points besides prestige levels. An achievement feat counts once any
    // character of the account has the achievement; a Path task feat once the Path recorded it
    // complete for the account.
    struct PrestigeChallengeDef
    {
        uint32 taskId = 0;          // Path of Chaos task, 0 for a legacy row
        uint32 achievementId = 0;   // the achievement that completes it, 0 for other objectives
        uint32 points = 0;
        std::string category;
        uint32 sortOrder = 0;
    };

    struct PrestigeChallengeStatus
    {
        PrestigeChallengeDef def;
        bool completed = false;
    };

    struct PrestigeRewardDef
    {
        uint32 threshold;           // account points needed
        uint32 itemEntry;
        uint32 itemCount;
        std::string rewardType;     // mount / pet / tabard / item (display only)
    };

    struct PrestigeTalentSnapshot
    {
        bool loaded = false;
        uint32 prestigePoints = 0;  // from prestige levels
        uint32 challengePoints = 0; // from completed challenges
        uint32 accountPoints = 0;   // prestigePoints + challengePoints
        uint32 spendCap = 0;        // min(accountPoints, MaxSpentPoints)
        uint32 spent = 0;
        uint32 treeSpent[MAX_PRESTIGE_TREES] = {};
        std::vector<std::pair<uint16, uint8>> ranks; // talent id -> rank (only rank > 0)
        std::vector<uint32> claimedRewards;          // thresholds
    };

    enum class PrestigeTalentResult : uint8
    {
        Ok = 0,
        Disabled,
        NotLoaded,
        UnknownTalent,
        MaxRank,
        NoPoints,
        TreeLocked,
        InCombat,
        NotEnoughGold,
        NothingToReset,
        NoChanges,
        CannotRefund,
        UnknownReward,
        RewardLocked,
        RewardClaimed,
        RewardFailed
    };

    bool IsTalentsEnabled();
    std::vector<PrestigeTalentDef> const& GetTalentDefinitions();
    // The feats in force now: the Path's talent tasks, or the legacy table while the book has none.
    std::vector<PrestigeChallengeDef> GetChallengeDefinitions();
    // The same, with this player's account progress. Empty until the login load finished.
    std::vector<PrestigeChallengeStatus> GetChallengeStatus(Player* player);
    std::vector<PrestigeRewardDef> const& GetRewardDefinitions();
    char const* GetTalentTreeName(uint8 tree);
    char const* GetTalentTreeIcon(uint8 tree);
    PrestigeTalentSnapshot GetTalentSnapshot(Player* player);
    PrestigeTalentResult LearnTalent(Player* player, uint16 talentId);
    // Commits a staged allocation in one go. `target` holds the wanted rank per
    // talent id; ranks may only go up (refunds go through ResetTalents).
    PrestigeTalentResult ApplyTalents(Player* player, std::vector<std::pair<uint16, uint8>> const& target);
    PrestigeTalentResult ResetTalents(Player* player);
    PrestigeTalentResult ClaimReward(Player* player, uint32 threshold);
    char const* GetTalentResultText(PrestigeTalentResult result);
    uint32 GetTalentResetCost();
    float GetTalentEffect(Player* player, PrestigeTalentEffect effect);
    // Addon asked for the talent panel before the async login load finished:
    // push SMSG_TALENTS as soon as the data arrives.
    void QueueTalentPush(Player* player);
    // Keep the cached account pool in sync when a prestige level changes.
    void OnPrestigeLevelChanged(Player* player, uint32 oldLevel, uint32 newLevel);
}

#endif // AZEROTHCORE_DC_PRESTIGE_API_H
