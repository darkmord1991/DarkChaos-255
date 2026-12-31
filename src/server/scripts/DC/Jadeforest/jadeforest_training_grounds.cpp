/*
 * This file is part of the AzerothCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU Affero General Public License as published by
 * the Free Software Foundation; either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU Affero General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#include "DC/CrossSystem/PhaseLayers.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "Player.h"
#include "PlayerMovementMgr.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "ObjectMgr.h"
#include "Chat.h"
#include "Containers.h"
#include "DBCStores.h"
#include "DatabaseEnv.h"
#include "StringFormat.h"

#include <array>
#include <algorithm>
#include <cmath>
#include <limits>
#include <mutex>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace
{
    constexpr uint32 SPELL_STUN_PERMANENT = 61204;

    // ---------------------------------------------------------------------
    // Entries (DB)
    // ---------------------------------------------------------------------
    // NOTE: Per request, all Training Grounds NPC entries start at 800040.
    // Boss-display dummies (pads): three different creature templates, each with a model pool in DB
    // (creature_template_model supports up to 4 models via Idx 0..3).
    constexpr uint32 NPC_BOSS_DISPLAY_PAD_A = 800040;
    constexpr uint32 NPC_BOSS_TRAINING_DUMMY = 800041;
    constexpr uint32 NPC_TRAINING_ADD        = 800042;
    constexpr uint32 NPC_TRAINING_TOTEM      = 800043;
    constexpr uint32 NPC_BOSS_DISPLAY_PAD_B = 800044;
    constexpr uint32 NPC_BOSS_DISPLAY_PAD_C = 800045;

    // Pads are meant to be DB-spawned (persistent). Keep summon fallback off to avoid duplicates
    // if someone places the pads manually or via SQL.
    constexpr bool SUMMON_PADS_IF_MISSING = false;

    // Training dummy spawn anchor (requested).
    struct SpawnCoord
    {
        float x;
        float y;
        float z;
        float o;
    };

    static constexpr SpawnCoord TRAINING_SPAWN_ANCHOR = { 1165.2761f, -2461.5117f, 136.51105f, 0.049914345f };
    static constexpr SpawnCoord TRAINING_TELEPORT_ANCHOR = { 1165.2761f, -2461.5117f, 137.01105f, 0.049914345f };
    static constexpr float TRAINING_SPAWN_Z_OFFSET = 0.5f;

    // ---------------------------------------------------------------------
    // Spells (stock WotLK IDs; feel free to replace in DB/patches)
    // ---------------------------------------------------------------------
    constexpr uint32 SPELL_CLEAVE             = 15284; // creature cleave
    constexpr uint32 SPELL_SUNDER_ARMOR       = 25225; // stacking debuff
    constexpr uint32 SPELL_DEATH_AND_DECAY    = 43265; // ground AoE (DK)
    constexpr uint32 SPELL_SHADOW_BOLT        = 695;   // small penalty

    // ---------------------------------------------------------------------
    // Mechanics
    // ---------------------------------------------------------------------
    enum class TrainingProfile : uint8
    {
        None = 0,
        Cleave = 1,
        VoidZone = 2,
        StackingDebuff = 3,
        AddBeforeTotem = 4,
        MixedRandom = 5,
    };

    // Sentinel for TrainingConfig::bossVisualPool - roll across every expansion pool.
    constexpr uint8 BOSS_VISUAL_POOL_ANY = 0xFF;

    enum class ArmorMode : uint8
    {
        Normal = 0,
        Low = 1,
        Bossy = 2,
    };

    struct TrainingConfig
    {
        TrainingProfile profile = TrainingProfile::MixedRandom;
        ArmorMode armor = ArmorMode::Normal;
        bool moving = false;
        uint8 multiTargetCount = 1; // 1/2/3/5
        enum class LevelMode : uint8
        {
            Match = 0,
            MatchPlus3 = 1,
            MatchPlus5 = 2,
            Fixed80 = 3,
            Fixed100 = 4,
            Fixed130 = 5,
            Fixed255 = 6,
        };
        LevelMode levelMode = LevelMode::Match;
        bool randomBossVisual = true;
        // Index into the boss display pools, or BOSS_VISUAL_POOL_ANY to roll across all of them.
        uint8 bossVisualPool = BOSS_VISUAL_POOL_ANY;
        enum class SpawnLocation : uint8
        {
            Anchor = 0,
            NearMaster = 1,
            NearPlayer = 2,
            NearestPad = 3,
        };
        SpawnLocation spawnLocation = SpawnLocation::Anchor;
    };

    struct TrainingSession
    {
        std::vector<ObjectGuid> spawned;
    };

    static std::unordered_map<ObjectGuid, TrainingConfig> s_configByPlayer;
    static std::unordered_map<ObjectGuid, TrainingSession> s_sessionByPlayer;
    static std::mutex s_trainingMutex;  // Thread safety for static containers
    static std::unordered_map<ObjectGuid, uint32> s_spawnRequestByPlayer;
    static std::unordered_map<ObjectGuid, Position> s_spawnCenterOverrideByPlayer;

    // Personal phasing so other players neither see nor hit someone's training dummies. A bit is
    // taken only while a training session runs: it is allocated when dummies are spawned and given
    // back when the session ends (despawn, restart, all dummies timed out, leaving map 745, logout).
    // The player wears 1|bit (normal world plus own dummies); the dummies and their helpers wear
    // only the bit. Uses a small set of high bits to reduce collision with existing content.
    static constexpr uint32 PERSONAL_PHASE_BITS[] =
    {
        (1u << 30), (1u << 29), (1u << 28), (1u << 27), (1u << 26),
        (1u << 25), (1u << 24), (1u << 23), (1u << 22), (1u << 21), (1u << 20)
    };

    constexpr size_t PERSONAL_PHASE_CAPACITY = sizeof(PERSONAL_PHASE_BITS) / sizeof(PERSONAL_PHASE_BITS[0]);

    static std::unordered_map<ObjectGuid, uint32> s_personalPhaseByPlayer;
    static std::unordered_set<uint32> s_usedPersonalPhaseBits;

    uint32 EnsurePlayerPersonalPhase(Player* player)
    {
        if (!player)
            return 0;

        uint32 bit = 0;
        {
            std::lock_guard<std::mutex> lock(s_trainingMutex);

            auto it = s_personalPhaseByPlayer.find(player->GetGUID());
            if (it != s_personalPhaseByPlayer.end())
                bit = it->second;
            else
            {
                for (uint32 candidate : PERSONAL_PHASE_BITS)
                {
                    if (s_usedPersonalPhaseBits.count(candidate))
                        continue;

                    s_usedPersonalPhaseBits.insert(candidate);
                    s_personalPhaseByPlayer[player->GetGUID()] = candidate;
                    bit = candidate;
                    break;
                }
            }
        }

        // Phase changes run outside the lock (they trigger visibility work). An additive layer: the
        // player keeps the normal world and whatever other systems add, plus the dummies' bit.
        if (bit)
            player->SetPhaseLayer(DarkChaos::PhaseLayers::TrainingGrounds, bit, false);

        // 0 = no free bit available.
        return bit;
    }

    void ReleasePlayerPersonalPhase(Player* player)
    {
        if (!player)
            return;

        uint32 bit = 0;
        {
            std::lock_guard<std::mutex> lock(s_trainingMutex);

            auto it = s_personalPhaseByPlayer.find(player->GetGUID());
            if (it == s_personalPhaseByPlayer.end())
                return;

            bit = it->second;
            s_personalPhaseByPlayer.erase(it);
            s_usedPersonalPhaseBits.erase(bit);
        }

        if (bit)
            player->ClearPhaseLayer(DarkChaos::PhaseLayers::TrainingGrounds);
    }

    // Phase for a dummy's helpers (totem, adds): the owner's personal bit while the session holds
    // one. A totem is summoned from the dummy's Reset(), i.e. before the dummy itself is moved out
    // of the owner's 1|bit phase, so the dummy's own mask is only the fallback.
    uint32 GetTrainingPhaseMask(Creature const* dummy, Player const* owner)
    {
        if (owner)
        {
            std::lock_guard<std::mutex> lock(s_trainingMutex);

            auto it = s_personalPhaseByPlayer.find(owner->GetGUID());
            if (it != s_personalPhaseByPlayer.end() && it->second)
                return it->second;
        }

        return dummy->GetPhaseMask();
    }

    Position GetTrainingSpawnCenter()
    {
        Position p;
        p.m_positionX = TRAINING_SPAWN_ANCHOR.x;
        p.m_positionY = TRAINING_SPAWN_ANCHOR.y;
        p.m_positionZ = TRAINING_SPAWN_ANCHOR.z + TRAINING_SPAWN_Z_OFFSET;
        p.m_orientation = TRAINING_SPAWN_ANCHOR.o;
        return p;
    }

    Position OffsetPosition(Position const& base, float forward, float right);
    Position GetNearestBossPadPosition(Creature* master);

    enum class BossDisplayPoolId : uint8
    {
        Vanilla = 0,
        TBC = 1,
        WotLK = 2,
        Cataclysm = 3,
        Pandaria = 4,          // Mists of Pandaria / Warlords of Draenor downports
        Shadowlands = 5,       // Legion / Battle for Azeroth / Shadowlands downports
        DarkChaos = 6,         // DC-original bosses and retroported models
        Dragonflight = 7,
    };

    constexpr uint8 BOSS_DISPLAY_POOL_COUNT = 8;

    char const* BossDisplayPoolName(BossDisplayPoolId pool)
    {
        switch (pool)
        {
            case BossDisplayPoolId::Vanilla:     return "Classic";
            case BossDisplayPoolId::TBC:         return "Burning Crusade";
            case BossDisplayPoolId::WotLK:       return "Wrath of the Lich King";
            case BossDisplayPoolId::Cataclysm:   return "Cataclysm";
            case BossDisplayPoolId::Pandaria:    return "Pandaria / Draenor";
            case BossDisplayPoolId::Shadowlands: return "Legion / BfA / Shadowlands";
            case BossDisplayPoolId::DarkChaos:   return "Dark Chaos originals";
            case BossDisplayPoolId::Dragonflight: return "Dragonflight";
            default:                             return "Unknown";
        }
    }

    // A boss model pasted onto a dummy keeps its own CreatureDisplayInfo scale, and the modern
    // ones are enormous (Deathwing is 10x, Magmaw 7.5x) - unscaled they swallow the whole
    // training area. Counter-scale the object so no visual renders larger than this.
    constexpr float MAX_BOSS_VISUAL_SCALE = 4.0f;

    struct WeightedDisplay
    {
        uint32 displayId = 0;
        float weight = 1.0f;
    };

    static std::array<std::vector<WeightedDisplay>, BOSS_DISPLAY_POOL_COUNT> s_bossDisplayPools;
    static std::array<bool, BOSS_DISPLAY_POOL_COUNT> s_bossDisplayPoolsLoaded = {};

    uint8 PoolIndex(BossDisplayPoolId pool)
    {
        return uint8(pool);
    }

    void LoadBossDisplayPoolIfNeeded(BossDisplayPoolId pool)
    {
        uint8 idx = PoolIndex(pool);
        if (idx >= s_bossDisplayPools.size() || s_bossDisplayPoolsLoaded[idx])
            return;

        s_bossDisplayPools[idx].clear();
        s_bossDisplayPoolsLoaded[idx] = true;

        std::string sql = Acore::StringFormat(
            "SELECT display_id, weight FROM dc_training_boss_display_pool WHERE pool_id = {}",
            uint32(idx));

        QueryResult result = WorldDatabase.Query(sql.c_str());
        if (!result)
        {
            LOG_INFO("server.loading", "Loaded 0 boss display pool entries for pool_id={}", uint32(idx));
            return;
        }

        do
        {
            Field* fields = result->Fetch();
            uint32 displayId = fields[0].Get<uint32>();
            float weight = fields[1].Get<float>();

            if (!displayId || weight <= 0.0f)
                continue;

            if (CreatureModelInfo const* info = sObjectMgr->GetCreatureModelInfo(displayId))
                if (info->is_trigger != 0.0f)
                    continue;

            s_bossDisplayPools[idx].push_back({ displayId, weight });
        } while (result->NextRow());

        LOG_INFO("server.loading", "Loaded {} boss display pool entries for pool_id={}", s_bossDisplayPools[idx].size(), uint32(idx));
    }

    uint32 PickFromBossDisplayPool(BossDisplayPoolId pool)
    {
        LoadBossDisplayPoolIfNeeded(pool);
        uint8 idx = PoolIndex(pool);
        if (idx >= s_bossDisplayPools.size() || s_bossDisplayPools[idx].empty())
            return 0;

        float total = 0.0f;
        for (WeightedDisplay const& e : s_bossDisplayPools[idx])
            total += e.weight;

        if (total <= 0.0f)
            return 0;

        float roll = frand(0.0f, total);
        for (WeightedDisplay const& e : s_bossDisplayPools[idx])
        {
            roll -= e.weight;
            if (roll <= 0.0f)
                return e.displayId;
        }

        return s_bossDisplayPools[idx].back().displayId;
    }

    void ApplyDisplayId(Creature* creature, uint32 displayId)
    {
        if (!creature || !displayId)
            return;

        // The model carries its own scale from CreatureDisplayInfo.dbc; shrink the object back
        // down when that would render something absurdly large on a training pad. Feed it through
        // SetDisplayId so bounding radius and combat reach are recomputed against the same scale.
        float scale = 1.0f;
        if (CreatureDisplayInfoEntry const* info = sCreatureDisplayInfoStore.LookupEntry(displayId))
            if (info->scale > MAX_BOSS_VISUAL_SCALE)
                scale = MAX_BOSS_VISUAL_SCALE / info->scale;

        creature->SetDisplayId(displayId, scale);
        creature->SetNativeDisplayId(displayId);
    }

    // Roll across every populated pool at once, so a rare expansion isn't over-represented just
    // because it has fewer models than Classic.
    uint32 PickFromAnyBossDisplayPool()
    {
        float total = 0.0f;
        for (uint8 idx = 0; idx < BOSS_DISPLAY_POOL_COUNT; ++idx)
        {
            LoadBossDisplayPoolIfNeeded(BossDisplayPoolId(idx));
            total += float(s_bossDisplayPools[idx].size());
        }

        if (total <= 0.0f)
            return 0;

        float roll = frand(0.0f, total);
        for (uint8 idx = 0; idx < BOSS_DISPLAY_POOL_COUNT; ++idx)
        {
            if (s_bossDisplayPools[idx].empty())
                continue;

            roll -= float(s_bossDisplayPools[idx].size());
            if (roll <= 0.0f)
                return PickFromBossDisplayPool(BossDisplayPoolId(idx));
        }

        return 0;
    }

    uint32 TryPickBossVisualDisplayId(uint8 poolFilter)
    {
        if (poolFilter < BOSS_DISPLAY_POOL_COUNT)
            if (uint32 displayId = PickFromBossDisplayPool(BossDisplayPoolId(poolFilter)))
                return displayId;

        return PickFromAnyBossDisplayPool();
    }

    float GetArmorMultiplier(ArmorMode mode)
    {
        switch (mode)
        {
            case ArmorMode::Low:
                return 0.35f;
            case ArmorMode::Bossy:
                return 2.25f;
            case ArmorMode::Normal:
            default:
                return 1.0f;
        }
    }

    uint8 ClampLevel(uint32 level)
    {
        if (level < 1)
            return 1;
        if (level > 255)
            return 255;
        return uint8(level);
    }

    uint8 ResolveTrainingLevel(Player* owner, TrainingConfig const& cfg)
    {
        uint32 base = owner ? owner->GetLevel() : 1u;
        switch (cfg.levelMode)
        {
            case TrainingConfig::LevelMode::MatchPlus3:
                return ClampLevel(base + 3);
            case TrainingConfig::LevelMode::MatchPlus5:
                return ClampLevel(base + 5);
            case TrainingConfig::LevelMode::Fixed80:
                return ClampLevel(80);
            case TrainingConfig::LevelMode::Fixed100:
                return ClampLevel(100);
            case TrainingConfig::LevelMode::Fixed130:
                return ClampLevel(130);
            case TrainingConfig::LevelMode::Fixed255:
                return ClampLevel(255);
            case TrainingConfig::LevelMode::Match:
            default:
                return ClampLevel(base);
        }
    }

    TrainingConfig& GetOrCreateConfig(Player* player)
    {
        auto it = s_configByPlayer.find(player->GetGUID());
        if (it == s_configByPlayer.end())
            it = s_configByPlayer.emplace(player->GetGUID(), TrainingConfig{}).first;
        return it->second;
    }

    // Ends the player's training session: despawns everything it tracked (dummies, totems, adds) and
    // gives the personal phase bit back.
    void DespawnSession(Player* player)
    {
        auto it = s_sessionByPlayer.find(player->GetGUID());
        if (it != s_sessionByPlayer.end())
        {
            for (ObjectGuid guid : it->second.spawned)
            {
                if (Creature* c = ObjectAccessor::GetCreature(*player, guid))
                    c->DespawnOrUnsummon(Milliseconds(1));
            }

            it->second.spawned.clear();
        }

        ReleasePlayerPersonalPhase(player);
    }

    void TrackSpawn(Player* player, Creature* creature)
    {
        s_sessionByPlayer[player->GetGUID()].spawned.push_back(creature->GetGUID());
    }

    // The session lasts as long as one of its dummies; totems and adds alone do not keep it open.
    bool HasLiveTrainingDummy(Player* owner)
    {
        auto it = s_sessionByPlayer.find(owner->GetGUID());
        if (it == s_sessionByPlayer.end())
            return false;

        for (ObjectGuid const& guid : it->second.spawned)
        {
            if (Creature* c = ObjectAccessor::GetCreature(*owner, guid))
                if (c->GetEntry() == NPC_BOSS_TRAINING_DUMMY && c->IsInWorld())
                    return true;
        }

        return false;
    }

    void SpawnTrainingDummies(Player* player, Creature* master)
    {
        if (!player || player->GetMapId() != 745)
            return;

        TrainingConfig& cfg = GetOrCreateConfig(player);

        Position center;
        auto overrideIt = s_spawnCenterOverrideByPlayer.find(player->GetGUID());
        if (overrideIt != s_spawnCenterOverrideByPlayer.end())
        {
            center = overrideIt->second;
            s_spawnCenterOverrideByPlayer.erase(overrideIt);
        }
        else
        {
            switch (cfg.spawnLocation)
            {
                case TrainingConfig::SpawnLocation::NearMaster:
                    center = master ? master->GetPosition() : GetTrainingSpawnCenter();
                    break;
                case TrainingConfig::SpawnLocation::NearPlayer:
                    center = player->GetPosition();
                    center.m_positionZ += TRAINING_SPAWN_Z_OFFSET;
                    break;
                case TrainingConfig::SpawnLocation::NearestPad:
                    center = GetNearestBossPadPosition(master);
                    break;
                case TrainingConfig::SpawnLocation::Anchor:
                default:
                    center = GetTrainingSpawnCenter();
                    break;
            }
        }

        // Start the session: put the player in a personal phase bit (added to their phase mask) so
        // the dummies can be hidden from other players without writing any DB spawns.
        uint32 personalPhaseBit = EnsurePlayerPersonalPhase(player);
        if (!personalPhaseBit)
        {
            ChatHandler(player->GetSession()).PSendSysMessage(
                "All personal training phases are in use ({}). Try again later.",
                PERSONAL_PHASE_CAPACITY);
            return;
        }

        uint8 count = cfg.multiTargetCount;

        uint8 chosenLevel = ResolveTrainingLevel(player, cfg);

        for (uint8 i = 0; i < count; ++i)
        {
            Position pos = center;

            // Deterministic, anchor-based offsets so spawns don't end up player-relative.
            static constexpr float kOffsetsExactCenter[5][2] =
            {
                // First dummy spawns exactly at the configured center (requested teleport coords).
                { 0.0f,  0.0f },
                { 4.0f,  0.0f },
                { -4.0f, 0.0f },
                { 0.0f,  4.0f },
                { 0.0f, -4.0f },
            };

            static constexpr float kOffsetsAvoidCaster[5][2] =
            {
                // Avoid spawning exactly on the caster/master.
                { 6.0f,  0.0f },
                { 6.0f,  4.0f },
                { 6.0f, -4.0f },
                { 10.0f,  0.0f },
                { 10.0f,  4.0f },
            };

            uint8 offIdx = (i < 5) ? i : (i % 5);
            bool avoidCaster = (cfg.spawnLocation == TrainingConfig::SpawnLocation::NearMaster) || (cfg.spawnLocation == TrainingConfig::SpawnLocation::NearPlayer);
            float forward = avoidCaster ? kOffsetsAvoidCaster[offIdx][0] : kOffsetsExactCenter[offIdx][0];
            float right   = avoidCaster ? kOffsetsAvoidCaster[offIdx][1] : kOffsetsExactCenter[offIdx][1];
            pos = OffsetPosition(pos, forward, right);

            if (Creature* dummy = player->SummonCreature(NPC_BOSS_TRAINING_DUMMY, pos, TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 300000, 0, nullptr, true))
            {
                // Only the personal bit: the owner (1|bit) sees and fights it, players in the normal
                // phase neither see it nor reach it with their spells. "Visible by summoner only"
                // alone hid it visually but left it targetable by other players' AoE.
                dummy->SetPhaseMask(personalPhaseBit, true);

                // Apply level immediately (in case AI Reset hasn't run yet).
                dummy->SetLevel(chosenLevel);
                dummy->UpdateAllStats();

                if (player->IsGameMaster())
                {
                    float dist = player->GetDistance(dummy);
                    ChatHandler(player->GetSession()).PSendSysMessage(
                        "Boss dummy spawned at: {} {} {} (dist {:.1f}). Player phase: {} Dummy phase: {}.",
                        dummy->GetPositionX(), dummy->GetPositionY(), dummy->GetPositionZ(), dist,
                        uint32(player->GetPhaseMask()), uint32(dummy->GetPhaseMask()));
                }

                TrackSpawn(player, dummy);
            }
        }

        uint32 spawnedCount = count;
        ChatHandler(player->GetSession()).PSendSysMessage("Spawned {} training {}.", spawnedCount, spawnedCount == 1 ? "dummy" : "dummies");
    }

    bool ApplyBossDummyConfig(Creature* me, Player* owner, TrainingConfig const& cfg, bool allowVisual)
    {
        // Cosmetic level toggle (we don't rebuild creature base stats here, since dummies are invulnerable).
        uint8 level = ResolveTrainingLevel(owner, cfg);
        me->SetLevel(level);

        // Armor/resist modifiers.
        float baseArmor = me->GetFlatModifierValue(UNIT_MOD_ARMOR, BASE_VALUE);
        float mult = GetArmorMultiplier(cfg.armor);
        me->SetStatFlatModifier(UNIT_MOD_ARMOR, BASE_VALUE, std::max(1.0f, baseArmor * mult));

        // Keep resists modest, but allow "bossy" to feel tankier in PvE parses.
        if (cfg.armor == ArmorMode::Bossy)
        {
            me->SetStatFlatModifier(UNIT_MOD_RESISTANCE_SHADOW, BASE_VALUE, 75.0f);
            me->SetStatFlatModifier(UNIT_MOD_RESISTANCE_FIRE, BASE_VALUE, 75.0f);
            me->SetStatFlatModifier(UNIT_MOD_RESISTANCE_FROST, BASE_VALUE, 75.0f);
        }
        else
        {
            me->SetStatFlatModifier(UNIT_MOD_RESISTANCE_SHADOW, BASE_VALUE, 0.0f);
            me->SetStatFlatModifier(UNIT_MOD_RESISTANCE_FIRE, BASE_VALUE, 0.0f);
            me->SetStatFlatModifier(UNIT_MOD_RESISTANCE_FROST, BASE_VALUE, 0.0f);
        }

        me->UpdateAllStats();

        // Visual: optionally copy a boss model.
        bool visualApplied = false;
        if (allowVisual && cfg.randomBossVisual)
        {
            if (uint32 displayId = TryPickBossVisualDisplayId(cfg.bossVisualPool))
            {
                ApplyDisplayId(me, displayId);
                visualApplied = true;
            }
        }

        // Passive dummy behavior baseline.
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatMovement(false);

        return visualApplied;
    }

    TrainingProfile ResolveProfile(TrainingProfile configured)
    {
        if (configured != TrainingProfile::MixedRandom)
            return configured;

        // Randomly pick 2 mechanics and run them together.
        // We implement this as: pick one of the core types, with a chance to enable the add mechanic.
        uint32 roll = urand(1, 100);
        if (roll <= 25)
            return TrainingProfile::Cleave;
        if (roll <= 50)
            return TrainingProfile::VoidZone;
        if (roll <= 75)
            return TrainingProfile::StackingDebuff;
        return TrainingProfile::AddBeforeTotem;
    }

    // ---------------------------------------------------------------------
    // Gossip actions
    // ---------------------------------------------------------------------
    enum GossipAction : uint32
    {
        ACTION_SPAWN = 100,
        ACTION_DESPAWN = 101,

        ACTION_OPEN_PROFILE_MENU = 150,
        ACTION_OPEN_ARMOR_MENU = 151,
        ACTION_OPEN_TARGET_MENU = 152,
        ACTION_OPEN_LEVEL_MENU = 153,
        ACTION_OPEN_SPAWNLOC_MENU = 154,
        ACTION_BACK = 155,

        ACTION_PROFILE_NONE = 200,
        ACTION_PROFILE_CLEAVE = 201,
        ACTION_PROFILE_VOID = 202,
        ACTION_PROFILE_STACK = 203,
        ACTION_PROFILE_ADD = 204,
        ACTION_PROFILE_MIXED = 205,

        ACTION_ARMOR_NORMAL = 300,
        ACTION_ARMOR_LOW = 301,
        ACTION_ARMOR_BOSSY = 302,

        ACTION_MOVE_TOGGLE = 400,

        ACTION_MULTI_1 = 500,
        ACTION_MULTI_2 = 501,
        ACTION_MULTI_3 = 502,
        ACTION_MULTI_5 = 503,

        ACTION_LEVEL_MATCH = 600,
        ACTION_LEVEL_MATCH_PLUS_3 = 601,
        ACTION_LEVEL_MATCH_PLUS_5 = 602,
        ACTION_LEVEL_80 = 603,
        ACTION_LEVEL_100 = 604,
        ACTION_LEVEL_130 = 605,
        ACTION_LEVEL_255 = 606,

        ACTION_VISUAL_TOGGLE = 700,
        ACTION_OPEN_VISUAL_POOL_MENU = 710,
        // 720 + pool index; 720 itself means "any expansion".
        ACTION_VISUAL_POOL_ANY = 720,
        ACTION_VISUAL_POOL_FIRST = 721,

        ACTION_SPAWNLOC_ANCHOR = 800,
        ACTION_SPAWNLOC_MASTER = 801,
        ACTION_SPAWNLOC_PLAYER = 802,
        ACTION_SPAWNLOC_PAD    = 803,
    };

    void BuildProfileMenu(Player* player, Creature* creature)
    {
        AddGossipItemFor(player, GOSSIP_ICON_TRAINER, "Profile: None", GOSSIP_SENDER_MAIN, ACTION_PROFILE_NONE);
        AddGossipItemFor(player, GOSSIP_ICON_TRAINER, "Profile: Frontal cleave", GOSSIP_SENDER_MAIN, ACTION_PROFILE_CLEAVE);
        AddGossipItemFor(player, GOSSIP_ICON_TRAINER, "Profile: Targeted void zones", GOSSIP_SENDER_MAIN, ACTION_PROFILE_VOID);
        AddGossipItemFor(player, GOSSIP_ICON_TRAINER, "Profile: Stacking debuff", GOSSIP_SENDER_MAIN, ACTION_PROFILE_STACK);
        AddGossipItemFor(player, GOSSIP_ICON_TRAINER, "Profile: Kill add before totem", GOSSIP_SENDER_MAIN, ACTION_PROFILE_ADD);
        AddGossipItemFor(player, GOSSIP_ICON_TRAINER, "Profile: Mixed (random)", GOSSIP_SENDER_MAIN, ACTION_PROFILE_MIXED);
        AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Back", GOSSIP_SENDER_MAIN, ACTION_BACK);
        SendGossipMenuFor(player, player->GetGossipTextId(creature), creature->GetGUID());
    }

    void BuildArmorMenu(Player* player, Creature* creature)
    {
        AddGossipItemFor(player, GOSSIP_ICON_INTERACT_1, "Armor: Normal", GOSSIP_SENDER_MAIN, ACTION_ARMOR_NORMAL);
        AddGossipItemFor(player, GOSSIP_ICON_INTERACT_1, "Armor: Low", GOSSIP_SENDER_MAIN, ACTION_ARMOR_LOW);
        AddGossipItemFor(player, GOSSIP_ICON_INTERACT_1, "Armor: Bossy", GOSSIP_SENDER_MAIN, ACTION_ARMOR_BOSSY);
        AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Back", GOSSIP_SENDER_MAIN, ACTION_BACK);
        SendGossipMenuFor(player, player->GetGossipTextId(creature), creature->GetGUID());
    }

    void BuildTargetsMenu(Player* player, Creature* creature)
    {
        AddGossipItemFor(player, GOSSIP_ICON_VENDOR, "Targets: 1", GOSSIP_SENDER_MAIN, ACTION_MULTI_1);
        AddGossipItemFor(player, GOSSIP_ICON_VENDOR, "Targets: 2", GOSSIP_SENDER_MAIN, ACTION_MULTI_2);
        AddGossipItemFor(player, GOSSIP_ICON_VENDOR, "Targets: 3", GOSSIP_SENDER_MAIN, ACTION_MULTI_3);
        AddGossipItemFor(player, GOSSIP_ICON_VENDOR, "Targets: 5", GOSSIP_SENDER_MAIN, ACTION_MULTI_5);
        AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Back", GOSSIP_SENDER_MAIN, ACTION_BACK);
        SendGossipMenuFor(player, player->GetGossipTextId(creature), creature->GetGUID());
    }

    void BuildLevelMenu(Player* player, Creature* creature)
    {
        AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Level: Match player", GOSSIP_SENDER_MAIN, ACTION_LEVEL_MATCH);
        AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Level: Player +3", GOSSIP_SENDER_MAIN, ACTION_LEVEL_MATCH_PLUS_3);
        AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Level: Player +5", GOSSIP_SENDER_MAIN, ACTION_LEVEL_MATCH_PLUS_5);
        AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Level: 80", GOSSIP_SENDER_MAIN, ACTION_LEVEL_80);
        AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Level: 100", GOSSIP_SENDER_MAIN, ACTION_LEVEL_100);
        AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Level: 130", GOSSIP_SENDER_MAIN, ACTION_LEVEL_130);
        AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Level: 255", GOSSIP_SENDER_MAIN, ACTION_LEVEL_255);
        AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Back", GOSSIP_SENDER_MAIN, ACTION_BACK);
        SendGossipMenuFor(player, player->GetGossipTextId(creature), creature->GetGUID());
    }

    void BuildSpawnLocationMenu(Player* player, Creature* creature)
    {
        AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Spawn location: Center (Temple Grounds)", GOSSIP_SENDER_MAIN, ACTION_SPAWNLOC_ANCHOR);
        AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Spawn location: Near master", GOSSIP_SENDER_MAIN, ACTION_SPAWNLOC_MASTER);
        AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Spawn location: Near player", GOSSIP_SENDER_MAIN, ACTION_SPAWNLOC_PLAYER);
        AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Spawn location: Nearest pad", GOSSIP_SENDER_MAIN, ACTION_SPAWNLOC_PAD);
        AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Back", GOSSIP_SENDER_MAIN, ACTION_BACK);
        SendGossipMenuFor(player, player->GetGossipTextId(creature), creature->GetGUID());
    }

    void BuildVisualPoolMenu(Player* player, Creature* creature)
    {
        AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Boss models: Any expansion", GOSSIP_SENDER_MAIN, ACTION_VISUAL_POOL_ANY);

        for (uint8 idx = 0; idx < BOSS_DISPLAY_POOL_COUNT; ++idx)
        {
            LoadBossDisplayPoolIfNeeded(BossDisplayPoolId(idx));
            if (s_bossDisplayPools[idx].empty())
                continue;

            std::string text = Acore::StringFormat("Boss models: {} ({})",
                BossDisplayPoolName(BossDisplayPoolId(idx)), s_bossDisplayPools[idx].size());
            AddGossipItemFor(player, GOSSIP_ICON_CHAT, text.c_str(), GOSSIP_SENDER_MAIN, uint32(ACTION_VISUAL_POOL_FIRST) + idx);
        }

        AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Back", GOSSIP_SENDER_MAIN, ACTION_BACK);
        SendGossipMenuFor(player, player->GetGossipTextId(creature), creature->GetGUID());
    }

    void BuildMainMenu(Player* player, Creature* creature)
    {
        TrainingConfig const& cfg = GetOrCreateConfig(player);

        AddGossipItemFor(player, GOSSIP_ICON_BATTLE, "Spawn boss-training dummy", GOSSIP_SENDER_MAIN, ACTION_SPAWN);
        AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Despawn my training dummies", GOSSIP_SENDER_MAIN, ACTION_DESPAWN);

        char const* profileText = "Profile: Mixed (random)";
        switch (cfg.profile)
        {
            case TrainingProfile::None: profileText = "Profile: None"; break;
            case TrainingProfile::Cleave: profileText = "Profile: Frontal cleave"; break;
            case TrainingProfile::VoidZone: profileText = "Profile: Targeted void zones"; break;
            case TrainingProfile::StackingDebuff: profileText = "Profile: Stacking debuff"; break;
            case TrainingProfile::AddBeforeTotem: profileText = "Profile: Kill add before totem"; break;
            case TrainingProfile::MixedRandom:
            default: profileText = "Profile: Mixed (random)"; break;
        }
        AddGossipItemFor(player, GOSSIP_ICON_TRAINER, profileText, GOSSIP_SENDER_MAIN, ACTION_OPEN_PROFILE_MENU);

        char const* armorText = "Armor: Normal";
        switch (cfg.armor)
        {
            case ArmorMode::Low: armorText = "Armor: Low"; break;
            case ArmorMode::Bossy: armorText = "Armor: Bossy"; break;
            case ArmorMode::Normal:
            default: armorText = "Armor: Normal"; break;
        }
        AddGossipItemFor(player, GOSSIP_ICON_INTERACT_1, armorText, GOSSIP_SENDER_MAIN, ACTION_OPEN_ARMOR_MENU);

        AddGossipItemFor(player, GOSSIP_ICON_CHAT, cfg.moving ? "Movement: Moving (toggle)" : "Movement: Stationary (toggle)", GOSSIP_SENDER_MAIN, ACTION_MOVE_TOGGLE);

        std::string targetsText = "Targets: " + std::to_string(cfg.multiTargetCount);
        AddGossipItemFor(player, GOSSIP_ICON_VENDOR, targetsText.c_str(), GOSSIP_SENDER_MAIN, ACTION_OPEN_TARGET_MENU);

        char const* levelText = "Level: Match player";
        switch (cfg.levelMode)
        {
            case TrainingConfig::LevelMode::MatchPlus3: levelText = "Level: Player +3"; break;
            case TrainingConfig::LevelMode::MatchPlus5: levelText = "Level: Player +5"; break;
            case TrainingConfig::LevelMode::Fixed80: levelText = "Level: 80"; break;
            case TrainingConfig::LevelMode::Fixed100: levelText = "Level: 100"; break;
            case TrainingConfig::LevelMode::Fixed130: levelText = "Level: 130"; break;
            case TrainingConfig::LevelMode::Fixed255: levelText = "Level: 255"; break;
            case TrainingConfig::LevelMode::Match:
            default: levelText = "Level: Match player"; break;
        }
        AddGossipItemFor(player, GOSSIP_ICON_CHAT, levelText, GOSSIP_SENDER_MAIN, ACTION_OPEN_LEVEL_MENU);

        AddGossipItemFor(player, GOSSIP_ICON_CHAT, cfg.randomBossVisual ? "Visual: Random boss (toggle)" : "Visual: Dummy model (toggle)", GOSSIP_SENDER_MAIN, ACTION_VISUAL_TOGGLE);

        if (cfg.randomBossVisual)
        {
            std::string poolText = cfg.bossVisualPool < BOSS_DISPLAY_POOL_COUNT
                ? Acore::StringFormat("Boss models: {}", BossDisplayPoolName(BossDisplayPoolId(cfg.bossVisualPool)))
                : std::string("Boss models: Any expansion");
            AddGossipItemFor(player, GOSSIP_ICON_CHAT, poolText.c_str(), GOSSIP_SENDER_MAIN, ACTION_OPEN_VISUAL_POOL_MENU);
        }

        // Spawn location
        char const* spawnLocText = "Spawn location: Center (Temple Grounds)";
        switch (cfg.spawnLocation)
        {
            case TrainingConfig::SpawnLocation::NearMaster: spawnLocText = "Spawn location: Near master"; break;
            case TrainingConfig::SpawnLocation::NearPlayer: spawnLocText = "Spawn location: Near player"; break;
            case TrainingConfig::SpawnLocation::NearestPad: spawnLocText = "Spawn location: Nearest pad"; break;
            case TrainingConfig::SpawnLocation::Anchor:
            default: spawnLocText = "Spawn location: Center (Temple Grounds)"; break;
        }
        AddGossipItemFor(player, GOSSIP_ICON_CHAT, spawnLocText, GOSSIP_SENDER_MAIN, ACTION_OPEN_SPAWNLOC_MENU);

        SendGossipMenuFor(player, player->GetGossipTextId(creature), creature->GetGUID());
    }

    Position RandomPosAround(Position const& center, float radius)
    {
        static constexpr float TwoPi = 6.28318530718f;
        float angle = frand(0.0f, TwoPi);
        float dist = frand(2.0f, radius);
        Position p;
        p.m_positionX = center.m_positionX + std::cos(angle) * dist;
        p.m_positionY = center.m_positionY + std::sin(angle) * dist;
        p.m_positionZ = center.m_positionZ;
        p.m_orientation = center.m_orientation;
        return p;
    }

    // Fixed boss-dummy pads (user provided)
    struct PadCoord
    {
        float x;
        float y;
        float z;
        float o;
    };

    // There are only three physical pads but seven expansion pools, so each pad owns a themed
    // group and rerolls inside it. Pad 0 = classic era, pad 1 = Cataclysm/Pandaria, pad 2 = modern.
    static constexpr std::array<std::array<BossDisplayPoolId, 3>, 3> BossPadPoolGroups =
    { {
        { BossDisplayPoolId::Vanilla,     BossDisplayPoolId::TBC,         BossDisplayPoolId::WotLK },
        { BossDisplayPoolId::Cataclysm,   BossDisplayPoolId::Pandaria,    BossDisplayPoolId::Cataclysm },
        { BossDisplayPoolId::Shadowlands, BossDisplayPoolId::Dragonflight, BossDisplayPoolId::DarkChaos },
    } };

    static constexpr PadCoord BossPadCoords[3] =
    {
        {1262.8073f, -2434.2676f, 143.60002f, 5.3048515f},
        {1302.2822f, -2493.2632f, 143.59904f, 2.7208662f},
        {1263.06f,   -2525.243f,  143.59987f, 1.3307040f},
    };

    Position MakePosition(float x, float y, float z, float o)
    {
        Position p;
        p.m_positionX = x;
        p.m_positionY = y;
        p.m_positionZ = z;
        p.m_orientation = o;
        return p;
    }

    Position OffsetPosition(Position const& base, float forward, float right)
    {
        // Local-space offsets relative to orientation.
        float o = base.m_orientation;
        float cosO = std::cos(o);
        float sinO = std::sin(o);

        Position p = base;
        p.m_positionX += cosO * forward - sinO * right;
        p.m_positionY += sinO * forward + cosO * right;
        return p;
    }

    Position GetNearestBossPadPosition(Creature* master)
    {
        if (!master)
            return MakePosition(BossPadCoords[0].x, BossPadCoords[0].y, BossPadCoords[0].z, BossPadCoords[0].o);

        float bestDist = std::numeric_limits<float>::max();
        uint8 bestIdx = 0;

        for (uint8 i = 0; i < 3; ++i)
        {
            float dist = master->GetDistance(BossPadCoords[i].x, BossPadCoords[i].y, BossPadCoords[i].z);
            if (dist < bestDist)
            {
                bestDist = dist;
                bestIdx = i;
            }
        }

        return MakePosition(BossPadCoords[bestIdx].x, BossPadCoords[bestIdx].y, BossPadCoords[bestIdx].z, BossPadCoords[bestIdx].o);
    }

    static ObjectGuid s_bossPadGuids[3];

    Creature* FindExistingPadCreature(std::list<Creature*>& candidates, Position const& padPos)
    {
        Creature* best = nullptr;
        float bestDist = 999999.0f;

        for (Creature* c : candidates)
        {
            if (!c)
                continue;

            float dist = c->GetDistance(padPos.m_positionX, padPos.m_positionY, padPos.m_positionZ);
            if (dist < bestDist)
            {
                bestDist = dist;
                best = c;
            }
        }

        // Require it to be close to the intended pad.
        // Keep this lenient so minor coordinate tweaks still get adopted.
        if (best && bestDist <= 25.0f)
            return best;

        return nullptr;
    }

    void EnsureBossPadDummies(Player* player)
    {
        if (!player || player->GetMapId() != 745)
            return;

        // If all three exist, do nothing.
        bool allPresent = true;
        for (ObjectGuid const& guid : s_bossPadGuids)
        {
            if (guid.IsEmpty() || !ObjectAccessor::GetCreature(*player, guid))
            {
                allPresent = false;
                break;
            }
        }

        if (allPresent)
            return;

        // Prefer DB-spawned pads if they exist near the intended coordinates.
        static constexpr uint32 PadEntries[3] = { NPC_BOSS_DISPLAY_PAD_A, NPC_BOSS_DISPLAY_PAD_B, NPC_BOSS_DISPLAY_PAD_C };

        // Gather nearby pad candidates of ANY of the three entries.
        std::list<Creature*> padCandidates;
        player->GetCreatureListWithEntryInGrid(padCandidates, std::vector<uint32>{ PadEntries[0], PadEntries[1], PadEntries[2] }, 300.0f);

        for (uint8 pad = 0; pad < 3; ++pad)
        {
            // If we already track a live pad creature, keep it.
            if (!s_bossPadGuids[pad].IsEmpty())
                if (ObjectAccessor::GetCreature(*player, s_bossPadGuids[pad]))
                    continue;

            Position pos;
            pos.m_positionX = BossPadCoords[pad].x;
            pos.m_positionY = BossPadCoords[pad].y;
            pos.m_positionZ = BossPadCoords[pad].z;
            pos.m_orientation = BossPadCoords[pad].o;

            // Adopt existing DB spawn if present (any of the pad entries).
            if (Creature* existing = FindExistingPadCreature(padCandidates, pos))
            {
                s_bossPadGuids[pad] = existing->GetGUID();
                padCandidates.remove(existing);
                continue;
            }

            if (!SUMMON_PADS_IF_MISSING)
                continue;

            // Optional fallback: summon a temporary pad dummy (disabled by default).
            std::unordered_set<uint32> usedDisplayIds;
            if (!sObjectMgr->GetCreatureTemplate(PadEntries[pad]))
                continue;

            if (Creature* dummy = player->SummonCreature(PadEntries[pad], pos, TEMPSUMMON_MANUAL_DESPAWN, 0))
            {
                s_bossPadGuids[pad] = dummy->GetGUID();

                // Try to keep the three pads visually distinct.
                uint32 displayId = 0;
                for (uint8 attempt = 0; attempt < 20; ++attempt)
                {
                    displayId = PickFromBossDisplayPool(BossPadPoolGroups[pad][urand(0, 2)]);
                    if (!displayId || usedDisplayIds.count(displayId))
                        continue;
                    break;
                }

                if (displayId)
                {
                    usedDisplayIds.insert(displayId);
                    if (dummy->AI())
                        dummy->AI()->SetData(1, displayId);
                    else
                        ApplyDisplayId(dummy, displayId);
                }
            }
        }
    }
}

// -------------------------------------------------------------------------
// Training Add (killable runner)
// -------------------------------------------------------------------------
class jadeforest_training_add : public CreatureScript
{
public:
    jadeforest_training_add() : CreatureScript("jadeforest_training_add") { }

    struct jadeforest_training_addAI : public ScriptedAI
    {
        jadeforest_training_addAI(Creature* creature) : ScriptedAI(creature) { }

        ObjectGuid totemGuid;
        ObjectGuid playerGuid;
        uint32 checkTimer = 250;

        void SetGUID(ObjectGuid const& guid, int32 id = 0) override
        {
            if (id == 1)
                totemGuid = guid;
            else if (id == 2)
                playerGuid = guid;
        }

        void Reset() override
        {
            me->SetReactState(REACT_AGGRESSIVE);
        }

        void UpdateAI(uint32 diff) override
        {
            if (checkTimer <= diff)
            {
                checkTimer = 250;

                // The owner left the map: do not linger in a phase bit that may be handed out again.
                if (playerGuid.IsPlayer() && !ObjectAccessor::GetPlayer(me->GetMap(), playerGuid))
                {
                    me->DespawnOrUnsummon(Milliseconds(1));
                    return;
                }

                if (!totemGuid.IsEmpty())
                {
                    if (Creature* totem = ObjectAccessor::GetCreature(*me, totemGuid))
                    {
                        if (me->GetDistance(totem) <= 1.5f)
                        {
                            // Notify the player and apply a small penalty.
                            if (Player* player = ObjectAccessor::GetPlayer(me->GetMap(), playerGuid))
                            {
                                ChatHandler(player->GetSession()).PSendSysMessage("Training failed: add reached the totem!");
                                me->CastSpell(player, SPELL_SHADOW_BOLT, true);
                            }

                            me->DespawnOrUnsummon(Milliseconds(1));
                            return;
                        }
                    }
                }
            }
            else
                checkTimer -= diff;

            DoMeleeAttackIfReady();
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new jadeforest_training_addAI(creature);
    }
};

// -------------------------------------------------------------------------
// Boss Training Dummy (invulnerable, mechanic emitter)
// -------------------------------------------------------------------------
class jadeforest_boss_training_dummy : public CreatureScript
{
public:
    jadeforest_boss_training_dummy() : CreatureScript("jadeforest_boss_training_dummy") { }

    struct jadeforest_boss_training_dummyAI : public ScriptedAI
    {
        jadeforest_boss_training_dummyAI(Creature* creature) : ScriptedAI(creature)
        {
            me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_KNOCK_BACK, true);
        }

        static constexpr uint32 INACTIVITY_DESPAWN_MS = 5u * 60u * 1000u; // 5 minutes

        uint32 cleaveTimer = 7000;
        uint32 voidZoneTimer = 12000;
        uint32 stackTimer = 6000;
        uint32 moveTimer = 3500;
        uint32 addSpawnTimer = 15000;
        uint32 inactivityTimer = INACTIVITY_DESPAWN_MS;
        ObjectGuid totemGuid;
        TrainingProfile resolvedProfile = TrainingProfile::None;
        bool visualApplied = false;

        TrainingConfig GetConfigSafe(Player* owner)
        {
            auto it = s_configByPlayer.find(owner->GetGUID());
            if (it == s_configByPlayer.end())
                return TrainingConfig{};
            return it->second;
        }

        void Reset() override
        {
            cleaveTimer = 7000;
            voidZoneTimer = 12000;
            stackTimer = 6000;
            moveTimer = 3500;
            addSpawnTimer = 15000;
            inactivityTimer = INACTIVITY_DESPAWN_MS;

            totemGuid.Clear();

            ObjectGuid summonerGuid;
            if (TempSummon* ts = me->ToTempSummon())
                summonerGuid = ts->GetSummonerGUID();
            else
                summonerGuid = me->GetOwnerGUID();

            if (Player* owner = ObjectAccessor::GetPlayer(me->GetMap(), summonerGuid))
            {
                TrainingConfig cfg = GetConfigSafe(owner);
                if (ApplyBossDummyConfig(me, owner, cfg, !visualApplied))
                    visualApplied = true;
                resolvedProfile = ResolveProfile(cfg.profile);

                if (resolvedProfile == TrainingProfile::AddBeforeTotem)
                {
                    Position p = RandomPosAround(me->GetPosition(), 5.0f);
                    p.m_positionZ += 0.25f;
                    if (Creature* totem = me->SummonCreature(NPC_TRAINING_TOTEM, p, TEMPSUMMON_TIMED_DESPAWN, 300000))
                    {
                        totem->SetPhaseMask(GetTrainingPhaseMask(me, owner), true);
                        totem->SetReactState(REACT_PASSIVE);
                        totem->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
                        totem->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
                        totemGuid = totem->GetGUID();
                        // Part of the owner's session, so it goes away with it
                        TrackSpawn(owner, totem);
                    }
                }
            }
        }

        void EnterEvadeMode(EvadeReason why) override
        {
            if (!_EnterEvadeMode(why))
                return;

            me->GetMotionMaster()->Clear(false);
            me->GetMotionMaster()->MoveTargetedHome();

            // Keep spawned dummy alive, but reset mechanics.
            Reset();
            me->ClearUnitState(UNIT_STATE_EVADE);
        }

        void JustEngagedWith(Unit* /*who*/) override
        {
            inactivityTimer = INACTIVITY_DESPAWN_MS;
        }

        void DamageTaken(Unit*, uint32& damage, DamageEffectType, SpellSchoolMask) override
        {
            damage = 0;
            inactivityTimer = INACTIVITY_DESPAWN_MS;
        }

        ObjectGuid GetSummonerGuid()
        {
            if (TempSummon* ts = me->ToTempSummon())
                return ts->GetSummonerGUID();

            return me->GetOwnerGUID();
        }

        void UpdateAI(uint32 diff) override
        {
            // The owner left the map (teleport, logout): go with them, so nothing of the session
            // lingers in a phase bit that may already have been handed to another player.
            ObjectGuid const summonerGuid = GetSummonerGuid();
            if (summonerGuid.IsPlayer() && !ObjectAccessor::GetPlayer(me->GetMap(), summonerGuid))
            {
                me->DespawnOrUnsummon(Milliseconds(1));
                return;
            }

            // Despawn after a period of inactivity/out of combat.
            // We tick this even if there is no victim, so passive dummies still clean up.
            if (me->IsInCombat())
            {
                inactivityTimer = INACTIVITY_DESPAWN_MS;
            }
            else
            {
                if (inactivityTimer <= diff)
                {
                    me->DespawnOrUnsummon(Milliseconds(1));
                    return;
                }
                inactivityTimer -= diff;
            }

            if (!UpdateVictim())
                return;

            Player* owner = ObjectAccessor::GetPlayer(me->GetMap(), summonerGuid);
            if (!owner)
                return;

            TrainingConfig cfg = GetConfigSafe(owner);

            // Optional movement: orbit/relocate around the victim.
            if (cfg.moving)
            {
                if (moveTimer <= diff)
                {
                    moveTimer = 3500;

                    if (Unit* victim = me->GetVictim())
                    {
                        Position vp = victim->GetPosition();
                        Position rp = RandomPosAround(vp, 8.0f);
                        me->GetMotionMaster()->MovePoint(1, rp);
                    }
                }
                else
                    moveTimer -= diff;
            }

            Unit* victim = me->GetVictim();
            if (!victim)
                return;

            // Profile mechanics.
            if (resolvedProfile == TrainingProfile::Cleave)
            {
                if (cleaveTimer <= diff)
                {
                    cleaveTimer = 7000;
                    static constexpr float CleaveArc = 1.256637061f; // ~ PI / 2.5
                    if (me->IsWithinMeleeRange(victim) && me->HasInArc(CleaveArc, victim))
                        DoCastVictim(SPELL_CLEAVE, true);
                }
                else
                    cleaveTimer -= diff;
            }

            if (resolvedProfile == TrainingProfile::VoidZone)
            {
                if (voidZoneTimer <= diff)
                {
                    voidZoneTimer = 12000;
                    me->CastSpell(victim, SPELL_DEATH_AND_DECAY, true);
                }
                else
                    voidZoneTimer -= diff;
            }

            if (resolvedProfile == TrainingProfile::StackingDebuff)
            {
                if (stackTimer <= diff)
                {
                    stackTimer = 6000;
                    DoCast(victim, SPELL_SUNDER_ARMOR, true);
                }
                else
                    stackTimer -= diff;
            }

            if (resolvedProfile == TrainingProfile::AddBeforeTotem)
            {
                if (addSpawnTimer <= diff)
                {
                    addSpawnTimer = 15000;

                    if (!totemGuid.IsEmpty())
                    {
                        if (Creature* totem = ObjectAccessor::GetCreature(*me, totemGuid))
                        {
                            Position spawn = RandomPosAround(totem->GetPosition(), 18.0f);
                            if (Creature* add = me->SummonCreature(NPC_TRAINING_ADD, spawn, TEMPSUMMON_TIMED_DESPAWN, 60000))
                            {
                                add->SetPhaseMask(GetTrainingPhaseMask(me, owner), true);
                                TrackSpawn(owner, add);
                                add->SetReactState(REACT_AGGRESSIVE);
                                add->GetMotionMaster()->MovePoint(1, totem->GetPosition());

                                // Pass totem GUID to the add AI for reach-check.
                                if (CreatureAI* ai = add->AI())
                                {
                                    ai->SetGUID(totemGuid, 1);
                                    ai->SetGUID(owner->GetGUID(), 2);
                                }
                            }
                        }
                    }
                }
                else
                    addSpawnTimer -= diff;
            }

            // Keep dummy responsive.
            DoMeleeAttackIfReady();
        }

        void MoveInLineOfSight(Unit* /*who*/) override { }

        // Dummies also time out on their own (inactivity or the summon timer). Once the owner's last
        // one is gone the session ends: its totems and adds despawn and the personal phase bit is
        // given back. Checked a moment later on the owner, after this removal has completed.
        void OnDespawn() override
        {
            // The totem belongs to this dummy; it must not outlive it in a reusable phase bit.
            if (!totemGuid.IsEmpty())
                if (Creature* totem = ObjectAccessor::GetCreature(*me, totemGuid))
                    totem->DespawnOrUnsummon(Milliseconds(1));

            ObjectGuid const summonerGuid = GetSummonerGuid();
            Player* owner = ObjectAccessor::GetPlayer(me->GetMap(), summonerGuid);
            if (!owner)
                return;

            owner->m_Events.AddEventAtOffset([summonerGuid]
            {
                Player* player = ObjectAccessor::FindPlayer(summonerGuid);
                if (player && player->GetMapId() == 745 && !HasLiveTrainingDummy(player))
                    DespawnSession(player);
            }, 1s);
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new jadeforest_boss_training_dummyAI(creature);
    }
};

// -------------------------------------------------------------------------
// Boss Display Dummy (800028+) - invulnerable training dummy with fixed boss model
// -------------------------------------------------------------------------
class jadeforest_boss_display_dummy : public CreatureScript
{
public:
    jadeforest_boss_display_dummy() : CreatureScript("jadeforest_boss_display_dummy") { }

    struct jadeforest_boss_display_dummyAI : ScriptedAI
    {
        jadeforest_boss_display_dummyAI(Creature* creature) : ScriptedAI(creature)
        {
            me->SetCombatMovement(false);
            me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_KNOCK_BACK, true);
        }

        static constexpr uint32 DISPLAY_REROLL_INTERVAL_MS = 60u * 60u * 1000u; // 1 hour

        // Which expansion pool this pad should draw from: the themed group of the pad it stands
        // on, or any pool at all when the dummy isn't sitting on a known pad.
        BossDisplayPoolId ResolvePadPool() const
        {
            float bestDist = 999999.0f;
            int8 bestPad = -1;
            for (int8 i = 0; i < 3; ++i)
            {
                float dist = me->GetDistance(BossPadCoords[i].x, BossPadCoords[i].y, BossPadCoords[i].z);
                if (dist < bestDist)
                {
                    bestDist = dist;
                    bestPad = i;
                }
            }

            if (bestPad >= 0 && bestDist <= 25.0f)
                return BossPadPoolGroups[uint8(bestPad)][urand(0, 2)];

            return BossDisplayPoolId(urand(0, uint32(BOSS_DISPLAY_POOL_COUNT) - 1));
        }

        uint32 resetTimer = 5000;
        uint32 rerollTimer = DISPLAY_REROLL_INTERVAL_MS;
        uint32 forcedDisplayId = 0;

        void SetData(uint32 type, uint32 data) override
        {
            if (type != 1)
                return;

            forcedDisplayId = data;
            ApplyDisplayId(me, forcedDisplayId);
        }

        void Reset() override
        {
            me->CastSpell(me, SPELL_STUN_PERMANENT, true);
            resetTimer = 5000;
            rerollTimer = DISPLAY_REROLL_INTERVAL_MS;

            // If this creature was DB-spawned, it won't receive SetData(1, displayId).
            // In that case, choose a display from the pool based on entry and keep it stable.
            if (!forcedDisplayId)
            {
                // If this is a pad dummy, choose the pool based on the closest pad location.
                forcedDisplayId = PickFromBossDisplayPool(ResolvePadPool());
                if (!forcedDisplayId)
                    forcedDisplayId = PickFromAnyBossDisplayPool();
            }

            if (forcedDisplayId)
                ApplyDisplayId(me, forcedDisplayId);

            // Keep it effectively unkillable, but still allow damage to show up in meters.
            me->SetHealth(me->GetMaxHealth());
        }

        void EnterEvadeMode(EvadeReason why) override
        {
            if (!_EnterEvadeMode(why))
                return;

            me->GetMotionMaster()->Clear(false);
            me->GetMotionMaster()->MoveTargetedHome();
            Reset();
            me->ClearUnitState(UNIT_STATE_EVADE);
        }

        void DamageTaken(Unit*, uint32& damage, DamageEffectType, SpellSchoolMask) override
        {
            resetTimer = 5000;

            // Prevent death while still letting the damage be applied/logged.
            if (damage >= me->GetHealth())
                damage = me->GetHealth() > 1 ? (me->GetHealth() - 1) : 0;
        }

        void UpdateAI(uint32 diff) override
        {
            // Reroll visuals every hour, but only when out of combat.
            if (!me->IsInCombat())
            {
                if (rerollTimer <= diff)
                {
                    // Try to pick a different display than the current one. Reroll the pool too,
                    // so a pad cycles through its whole themed group rather than one expansion.
                    uint32 newDisplayId = 0;
                    for (uint8 attempt = 0; attempt < 20; ++attempt)
                    {
                        newDisplayId = PickFromBossDisplayPool(ResolvePadPool());
                        if (!newDisplayId)
                            continue;
                        if (newDisplayId != me->GetDisplayId())
                            break;
                    }

                    if (newDisplayId)
                    {
                        forcedDisplayId = newDisplayId;
                        ApplyDisplayId(me, forcedDisplayId);
                        me->SetHealth(me->GetMaxHealth());
                    }

                    rerollTimer = DISPLAY_REROLL_INTERVAL_MS;
                }
                else
                    rerollTimer -= diff;
            }
            else
            {
                // Only count down the reroll timer while out of combat.
                rerollTimer = DISPLAY_REROLL_INTERVAL_MS;
            }

            // Combat behavior: keep it full HP and reset after a short time with no hostiles.
            if (me->IsInCombat())
            {
                UpdateVictim();

                // Instantly restore health so the dummy stays "full" while still producing real damage numbers.
                if (me->GetHealth() < me->GetMaxHealth())
                    me->SetHealth(me->GetMaxHealth());

                if (resetTimer <= diff)
                {
                    EnterEvadeMode(EVADE_REASON_NO_HOSTILES);
                    resetTimer = 5000;
                }
                else
                    resetTimer -= diff;
            }
        }

        void MoveInLineOfSight(Unit* /*who*/) override { }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new jadeforest_boss_display_dummyAI(creature);
    }
};

// -------------------------------------------------------------------------
// Training Master (gossip spawner)
// -------------------------------------------------------------------------
class jadeforest_training_master : public CreatureScript
{
public:
    jadeforest_training_master() : CreatureScript("jadeforest_training_master") { }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        ClearGossipMenuFor(player);
        BuildMainMenu(player, creature);
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
    {
        ClearGossipMenuFor(player);

        TrainingConfig& cfg = GetOrCreateConfig(player);

        switch (action)
        {
            case ACTION_OPEN_PROFILE_MENU:
                BuildProfileMenu(player, creature);
                return true;
            case ACTION_OPEN_ARMOR_MENU:
                BuildArmorMenu(player, creature);
                return true;
            case ACTION_OPEN_TARGET_MENU:
                BuildTargetsMenu(player, creature);
                return true;
            case ACTION_OPEN_LEVEL_MENU:
                BuildLevelMenu(player, creature);
                return true;
            case ACTION_OPEN_SPAWNLOC_MENU:
                BuildSpawnLocationMenu(player, creature);
                return true;
            case ACTION_OPEN_VISUAL_POOL_MENU:
                BuildVisualPoolMenu(player, creature);
                return true;
            case ACTION_BACK:
                BuildMainMenu(player, creature);
                return true;

            case ACTION_SPAWN:
            {
                DespawnSession(player);

                if (player->GetMapId() != 745)
                {
                    ChatHandler(player->GetSession()).PSendSysMessage("This Training Master only works in the Jade Forest training grounds (map 745).");
                    break;
                }

                Position center;
                switch (cfg.spawnLocation)
                {
                    case TrainingConfig::SpawnLocation::NearMaster:
                        center = creature ? creature->GetPosition() : GetTrainingSpawnCenter();
                        break;
                    case TrainingConfig::SpawnLocation::NearPlayer:
                        center = player->GetPosition();
                        center.m_positionZ += TRAINING_SPAWN_Z_OFFSET;
                        break;
                    case TrainingConfig::SpawnLocation::NearestPad:
                        center = GetNearestBossPadPosition(creature);
                        break;
                    case TrainingConfig::SpawnLocation::Anchor:
                    default:
                        center = GetTrainingSpawnCenter();
                        break;
                }

                // Teleport player to the fixed training spot, then start after 3 seconds.
                player->GetMovementMgr().TeleportTo(player->GetMapId(), TRAINING_TELEPORT_ANCHOR.x, TRAINING_TELEPORT_ANCHOR.y, TRAINING_TELEPORT_ANCHOR.z, TRAINING_TELEPORT_ANCHOR.o);
                ChatHandler(player->GetSession()).PSendSysMessage("Training starts in 3 seconds...");

                s_spawnCenterOverrideByPlayer[player->GetGUID()] = center;

                ObjectGuid playerGuid = player->GetGUID();
                ObjectGuid masterGuid = creature ? creature->GetGUID() : ObjectGuid::Empty;
                uint32 requestId = ++s_spawnRequestByPlayer[playerGuid];
                Map* map = player->GetMap();

                player->m_Events.AddEventAtOffset([playerGuid, masterGuid, requestId, map]
                {
                    Player* owner = map ? ObjectAccessor::GetPlayer(map, playerGuid) : nullptr;
                    if (!owner)
                        return;

                    auto it = s_spawnRequestByPlayer.find(playerGuid);
                    if (it == s_spawnRequestByPlayer.end() || it->second != requestId)
                        return;

                    Creature* master = nullptr;
                    if (!masterGuid.IsEmpty())
                        master = ObjectAccessor::GetCreature(*owner, masterGuid);

                    SpawnTrainingDummies(owner, master);
                }, 3s);
                break;
            }

            case ACTION_DESPAWN:
                DespawnSession(player);
                ChatHandler(player->GetSession()).PSendSysMessage("Despawned your training dummies.");
                break;

            case ACTION_PROFILE_NONE: cfg.profile = TrainingProfile::None; break;
            case ACTION_PROFILE_CLEAVE: cfg.profile = TrainingProfile::Cleave; break;
            case ACTION_PROFILE_VOID: cfg.profile = TrainingProfile::VoidZone; break;
            case ACTION_PROFILE_STACK: cfg.profile = TrainingProfile::StackingDebuff; break;
            case ACTION_PROFILE_ADD: cfg.profile = TrainingProfile::AddBeforeTotem; break;
            case ACTION_PROFILE_MIXED: cfg.profile = TrainingProfile::MixedRandom; break;

            case ACTION_ARMOR_NORMAL: cfg.armor = ArmorMode::Normal; break;
            case ACTION_ARMOR_LOW: cfg.armor = ArmorMode::Low; break;
            case ACTION_ARMOR_BOSSY: cfg.armor = ArmorMode::Bossy; break;

            case ACTION_MOVE_TOGGLE: cfg.moving = !cfg.moving; break;

            case ACTION_MULTI_1: cfg.multiTargetCount = 1; break;
            case ACTION_MULTI_2: cfg.multiTargetCount = 2; break;
            case ACTION_MULTI_3: cfg.multiTargetCount = 3; break;
            case ACTION_MULTI_5: cfg.multiTargetCount = 5; break;

            case ACTION_LEVEL_MATCH:
                cfg.levelMode = TrainingConfig::LevelMode::Match;
                break;
            case ACTION_LEVEL_MATCH_PLUS_3:
                cfg.levelMode = TrainingConfig::LevelMode::MatchPlus3;
                break;
            case ACTION_LEVEL_MATCH_PLUS_5:
                cfg.levelMode = TrainingConfig::LevelMode::MatchPlus5;
                break;
            case ACTION_LEVEL_80:
                cfg.levelMode = TrainingConfig::LevelMode::Fixed80;
                break;
            case ACTION_LEVEL_100:
                cfg.levelMode = TrainingConfig::LevelMode::Fixed100;
                break;
            case ACTION_LEVEL_130:
                cfg.levelMode = TrainingConfig::LevelMode::Fixed130;
                break;
            case ACTION_LEVEL_255:
                cfg.levelMode = TrainingConfig::LevelMode::Fixed255;
                break;

            case ACTION_SPAWNLOC_ANCHOR:
                cfg.spawnLocation = TrainingConfig::SpawnLocation::Anchor;
                break;
            case ACTION_SPAWNLOC_MASTER:
                cfg.spawnLocation = TrainingConfig::SpawnLocation::NearMaster;
                break;
            case ACTION_SPAWNLOC_PLAYER:
                cfg.spawnLocation = TrainingConfig::SpawnLocation::NearPlayer;
                break;
            case ACTION_SPAWNLOC_PAD:
                cfg.spawnLocation = TrainingConfig::SpawnLocation::NearestPad;
                break;

            case ACTION_VISUAL_TOGGLE:
                cfg.randomBossVisual = !cfg.randomBossVisual;
                break;

            case ACTION_VISUAL_POOL_ANY:
                cfg.bossVisualPool = BOSS_VISUAL_POOL_ANY;
                break;

            default:
                if (action >= uint32(ACTION_VISUAL_POOL_FIRST) && action < uint32(ACTION_VISUAL_POOL_FIRST) + BOSS_DISPLAY_POOL_COUNT)
                    cfg.bossVisualPool = uint8(action - ACTION_VISUAL_POOL_FIRST);
                break;
        }

        BuildMainMenu(player, creature);
        return true;
    }
};

// -------------------------------------------------------------------------
// Cleanup on logout / map change
// -------------------------------------------------------------------------
class jadeforest_training_ground_player_cleanup : public PlayerScript
{
public:
    jadeforest_training_ground_player_cleanup() : PlayerScript("jadeforest_training_ground_player_cleanup",
    {
        PLAYERHOOK_ON_LOGIN, PLAYERHOOK_ON_LOGOUT, PLAYERHOOK_ON_MAP_CHANGED
    }) { }

    // No personal phase bit on login or on entering map 745: one is taken only when a training
    // session starts (SpawnTrainingDummies), so idle players and bots do not drain the small pool.
    void OnPlayerLogin(Player* player) override
    {
        EnsureBossPadDummies(player);
    }

    void OnPlayerLogout(Player* player) override
    {
        // Ends the session and gives the personal phase bit back
        DespawnSession(player);
        s_sessionByPlayer.erase(player->GetGUID());
        s_configByPlayer.erase(player->GetGUID());
        s_spawnRequestByPlayer.erase(player->GetGUID());
        s_spawnCenterOverrideByPlayer.erase(player->GetGUID());
    }

    void OnPlayerMapChanged(Player* player) override
    {
        // Leaving the map ends the session and frees the personal phase bit; the session's
        // creatures left on the old map despawn themselves once their owner is gone.
        DespawnSession(player);
        s_spawnRequestByPlayer.erase(player->GetGUID());
        s_spawnCenterOverrideByPlayer.erase(player->GetGUID());

        // Ensure random boss-display dummies exist when entering the training map.
        EnsureBossPadDummies(player);
    }
};

void AddSC_jadeforest_training_grounds()
{
    new jadeforest_training_master();
    new jadeforest_boss_training_dummy();
    new jadeforest_training_add();
    new jadeforest_boss_display_dummy();
    new jadeforest_training_ground_player_cleanup();
}
