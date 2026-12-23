#ifndef AZEROTHCORE_DC_CHALLENGEMODES_H
#define AZEROTHCORE_DC_CHALLENGEMODES_H

#include "ScriptMgr.h"
#include "Player.h"
#include "Config.h"
#include "Chat.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "SpellMgr.h"
#include "Item.h"
#include "ItemTemplate.h"
#include "GameObjectAI.h"
#include "Pet.h"
#include <map>
#include <sstream>
#include <string>
#include <vector>

enum ChallengeModeSettings
{
    SETTING_HARDCORE           = 0,
    SETTING_SEMI_HARDCORE      = 1,
    SETTING_SELF_CRAFTED       = 2,
    SETTING_ITEM_QUALITY_LEVEL = 3,
    SETTING_SLOW_XP_GAIN       = 4,
    SETTING_VERY_SLOW_XP_GAIN  = 5,
    SETTING_QUEST_XP_ONLY      = 6,
    SETTING_IRON_MAN           = 7,
    HARDCORE_DEAD              = 8,
    // NOTE: value 8 is reserved for HARDCORE_DEAD (player state). Do not renumber existing settings.
    SETTING_IRON_MAN_PLUS      = 9
};

enum AllowedProfessions
{
    RUNEFORGING    = 53428,
    POISONS        = 2842,
    BEAST_TRAINING = 5149
};

enum ChallengeAuraSpells : uint32
{
    SPELL_AURA_HARDCORE          = 800020,
    SPELL_AURA_SEMI_HARDCORE     = 800021,
    SPELL_AURA_SELF_CRAFTED      = 800022,
    SPELL_AURA_ITEM_QUALITY      = 800023,
    SPELL_AURA_SLOW_XP           = 800024,
    SPELL_AURA_VERY_SLOW_XP      = 800025,
    SPELL_AURA_QUEST_XP_ONLY     = 800026,
    SPELL_AURA_IRON_MAN          = 800027,
    SPELL_AURA_COMBINATION       = 800028,
    SPELL_AURA_IRON_MAN_PLUS     = 800029
};

// Configuration structure for challenge mode settings
struct ChallengeSettingConfig
{
    ChallengeModeSettings setting;
    std::string name;
    std::string description;
    uint32 bitFlag;
    uint32 auraId;
};

// Global config map - eliminates 240 lines of duplicate switch statements
extern const std::map<ChallengeModeSettings, ChallengeSettingConfig> g_ChallengeSettingConfigs;

class ChallengeModes
{
public:
    static ChallengeModes* instance();

    bool challengesEnabled, hardcoreEnable, semiHardcoreEnable, selfCraftedEnable, itemQualityLevelEnable, slowXpGainEnable, verySlowXpGainEnable, questXpOnlyEnable, ironManEnable, ironManPlusEnable;
    uint32 hardcoreDisableLevel, semiHardcoreDisableLevel, selfCraftedDisableLevel, itemQualityLevelDisableLevel, slowXpGainDisableLevel, verySlowXpGainDisableLevel, questXpOnlyDisableLevel, ironManDisableLevel, ironManPlusDisableLevel;
    float hardcoreXpBonus, semiHardcoreXpBonus, selfCraftedXpBonus, itemQualityLevelXpBonus, questXpOnlyXpBonus, slowXpGainBonus, verySlowXpGainBonus, ironManXpBonus, ironManPlusXpBonus;

    [[nodiscard]] bool enabled() const { return challengesEnabled; }
    [[nodiscard]] bool challengeEnabled(ChallengeModeSettings setting) const;
    [[nodiscard]] uint32 getDisableLevel(ChallengeModeSettings setting) const;
    [[nodiscard]] float getXpBonusForChallenge(ChallengeModeSettings setting) const;
    bool challengeEnabledForPlayer(ChallengeModeSettings setting, Player* player) const;

    void RefreshChallengeAuras(Player* player);
};

#define sChallengeModes ChallengeModes::instance()

// Shared utility functions (implemented in dc_challenge_modes_customized.cpp)
std::string GetChallengeExplanation(ChallengeModeSettings setting);
std::string GetChallengeTitle(ChallengeModeSettings setting);

// ---------------------------------------------------------------------------
// Cross-library API
//
// modules.lib does not link scripts.lib and cannot see this header, so
// mod-playerbots mirrors these three declarations verbatim in
// modules/mod-playerbots/src/Script/DCBotChallengeModes.cpp. Both libraries end
// up in worldserver, so the symbols resolve at the final link - but only while
// the signatures stay byte-for-byte identical on both sides.
//
// The API is intentionally narrow and speaks plain integers: the caller never
// needs ChallengeModeSettings, g_ChallengeSettingConfigs or the tracking DB.
// ---------------------------------------------------------------------------
namespace DCChallengeModes
{
    // True when the player already runs at least one challenge mode.
    bool HasAnyActiveMode(Player* player);

    // Modes the player could take on right now, as ChallengeModeSettings values
    // in ascending order. Empty when challenges are off, when the player already
    // runs a mode, or when every mode is config- or level-disabled for them.
    void GetEligibleModes(Player* player, std::vector<uint8>& out);

    // Turns one mode on: player setting, auras, Iron Man restrictions and the
    // tracking row, exactly as the shrine gossip does. Returns false when the
    // mode is unknown, disabled in config, or level-disabled for this player.
    bool ActivateMode(Player* player, uint8 mode);
}

// ---------------------------------------------------------------------------
// Activation level (header-only, not part of the mirrored cross-library API).
//
// The challenge achievements mean "levelled with the mode on", but modes can be
// switched on at any level, so every enable path records the character level at
// which each mode went from off to on. Stored as a separate player-settings
// source, indexed by ChallengeModeSettings; 0 = no record.
// ---------------------------------------------------------------------------
namespace DCChallengeModes
{
    // A std::string, not a literal: the settings lookups take std::string const&, and a literal this
    // long allocates on each of the ten reads per XP gain.
    inline std::string const SETTINGS_SOURCE = "mod-challenge-modes";
    inline constexpr char const* ACTIVATION_LEVEL_SOURCE = "dc-challenge-activation-level";

    // Highest activation level that still counts for the challenge-mode achievements.
    inline constexpr uint32 ACHIEVEMENT_MAX_ACTIVATION_LEVEL = 10;

    // Turns the mode setting on and records the activation level on the off -> on transition.
    inline void SetModeActive(Player* player, ChallengeModeSettings setting)
    {
        if (player->GetPlayerSetting(SETTINGS_SOURCE, setting).value != 1)
            player->UpdatePlayerSetting(ACTIVATION_LEVEL_SOURCE, setting, player->GetLevel());

        player->UpdatePlayerSetting(SETTINGS_SOURCE, setting, 1);
    }

    // Level at which the mode was switched on, 0 when not recorded.
    inline uint32 GetActivationLevel(Player* player, ChallengeModeSettings setting)
    {
        return player->GetPlayerSetting(ACTIVATION_LEVEL_SOURCE, setting).value;
    }
}

// Script registration
void AddSC_dc_challenge_modes();

#endif //AZEROTHCORE_DC_CHALLENGEMODES_H
