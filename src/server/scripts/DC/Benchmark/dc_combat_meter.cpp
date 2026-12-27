/*
 * DarkChaos: server-side combat meter for balance benchmarks.
 *
 * Writes one row per finished fight of a player or playerbot into the
 * characters table `dc_bench_fight`: how long the fight took, what the
 * character, its pet and its other minions dealt, what it healed and what it
 * took. Comparing those rows between level bands, classes and balance
 * revisions is how scaling changes are checked (pet share of owner damage,
 * time to kill, health lost per kill).
 *
 * Why on the server: Mythic+ scales creature spell damage after the combat
 * log packet is sent, so a client meter never sees it, and playerbots have no
 * client at all.
 *
 * What is counted
 *  - Damage comes from the DealDamage hook, the first thing Unit::DealDamage
 *    runs. That is before a training dummy's AI zeroes the hit, so dummies
 *    can be measured. This script is registered last, so it sees the value
 *    the Mythic+ script (registered earlier) has already scaled.
 *  - Overkill is cut off at the victim's remaining health.
 *  - Healing is the effective amount (the OnHeal hook passes the health
 *    actually gained).
 *  - A pet is the owner's permanent pet; totems, guardians and charmed
 *    creatures count as minions.
 *  - The biggest single spell hit a creature landed on the character, and
 *    which spell it was. This is what shows a creature spell that scales
 *    out of proportion: compare it with max_health.
 *  - Who dealt the killing blow (creature with its entry, or a player with
 *    their pets and minions) and how much of the damage taken came from
 *    players. On maps both factions share, this separates world PvP from
 *    mob balance. Written only if the columns exist.
 *  - The character's spell power, attack power and crit chances when the
 *    fight started, so the damage per hit of a spell rank can be read against
 *    them. Written only if the columns exist.
 *  - Its haste, hit, expertise and armor penetration when the fight started,
 *    and how its own attacks ended: auto attacks that crit, missed, were
 *    dodged or parried, or glanced; damage spells that missed, were resisted,
 *    dodged or parried, and how many direct hits crit. Combat ratings convert
 *    to less and less of a percentage above 80; these show what that costs.
 *    From two read-only hooks (OnMeleeAttackOutcome, OnSpellHitOutcome).
 *    Written only if the columns exist.
 *  - Per spell (table `dc_bench_spell`, written only if it exists): the
 *    damage of every spell the character, its pet and each minion dealt in
 *    the fight, with the minion's creature entry. Spell 0 is a melee swing.
 *    This is what tells which ability (or which totem) carries a spec.
 *  - The pet (a permanent one, not a guardian): which one, where it was when
 *    the fight started and ended (DarkChaos::PetState, so "dealt nothing" has
 *    a reason), how often it died, when it first hit, what it took and was
 *    healed for, its health and attack power. Its spells that deal no damage
 *    (Growl, howls, heals) get rows in `dc_bench_spell` with damage 0 and the
 *    times they landed; the ones that missed or were resisted stand beside
 *    them under source 3. None of this starts a fight or moves its times, so
 *    fights are as long as they were before. What a pet does in the moments
 *    before its owner's fight starts (it often growls first) counts into that
 *    fight. Written only if the columns exist.
 *  - The pet's temperament and quirks, as numbers of `dc_pet_natures` and
 *    `dc_pet_quirks`. Written only if the columns exist.
 *  - What the pet had eaten when the fight first saw it (DCPets::GetFood),
 *    and its bond level. Each written only if its column exists.
 *
 * Threading: every hook here runs on the map thread of the player it reads
 * or writes, and the running totals live in that player's CustomData, so
 * there is no shared state between maps. Config values are atomics.
 *
 * Off by default (DC.Bench.Meter.Enable). The table comes from a pending
 * characters SQL file; apply it before switching the meter on.
 *
 * Rows older than DC.Bench.Meter.RetentionDays are deleted in small batches
 * every few minutes, also while the meter is off. A deleted row frees disk
 * space only once OPTIMIZE TABLE rebuilds the table.
 */

#include "AsyncCallbackProcessor.h"
#include "Config.h"
#include "Creature.h"
#include "DC/Pets/dc_pet_feeding.h"
#include "DataMap.h"
#include "DatabaseEnv.h"
#include "Group.h"
#include "Pet.h"
#include "PetIdentity.h"
#include "PetState.h"
#include "Player.h"
#include "Random.h"
#include "ScriptMgr.h"
#include "SpellInfo.h"
#include "Timer.h"
#include "WorldSession.h"
#include "StringFormat.h"
#include <algorithm>
#include <atomic>
#include <limits>
#include <string>
#include <vector>

namespace
{
    // Rows older than this many days are deleted (DC.Bench.Meter.RetentionDays, 0 keeps every row).
    constexpr uint32 DEFAULT_RETENTION_DAYS = 14;

    // The prune runs this often and looks at this many ids per table per run, oldest first. That clears about
    // 14 million rows a day per table. With thousands of bots online the meter writes about 7 million rows a day
    // to dc_bench_spell, so the retention sets the size: at 7 million a day, 14 days are about 100 million rows.
    constexpr uint32 PRUNE_INTERVAL_MS = 5 * MINUTE * IN_MILLISECONDS;
    constexpr uint64 PRUNE_BATCH_IDS = 50000;

    struct MeterConfig
    {
        std::atomic<bool> enabled{false};
        std::atomic<bool> bots{true};
        std::atomic<bool> players{true};
        std::atomic<uint32> runId{0};
        std::atomic<uint32> samplePct{100};
        std::atomic<uint32> minDurationMs{3000};
        std::atomic<uint32> minLevel{1};
        std::atomic<uint32> retentionDays{DEFAULT_RETENTION_DAYS};

        // Set at config load: whether dc_bench_fight exists, so the prune never runs against a missing table.
        std::atomic<bool> hasFightTable{false};

        // Set at config load: whether dc_bench_fight already has the two
        // biggest_spell_* columns. They arrived in a later SQL file than the
        // table, and an INSERT naming a missing column would lose every row.
        std::atomic<bool> hasSpellHitColumns{false};

        // Set at config load: whether the per-spell table dc_bench_spell exists (a later SQL file).
        std::atomic<bool> hasSpellTable{false};

        // Set at config load: whether dc_bench_fight has damage_taken_players, killer_type and killer_entry.
        std::atomic<bool> hasKillerColumns{false};

        // Set at config load: whether dc_bench_fight has spell_power, attack_power, spell_crit and physical_crit.
        std::atomic<bool> hasStatColumns{false};

        // Set at config load: whether dc_bench_fight has the haste, hit, expertise and armor penetration columns
        // and the outcome counts (swing_* and spell_*).
        std::atomic<bool> hasRatingColumns{false};

        // Set at config load: whether dc_bench_fight has the pet_* columns. Nothing about pets is counted without them.
        std::atomic<bool> hasPetColumns{false};

        // Set at config load: whether dc_bench_fight has pet_nature, pet_quirk1 and pet_quirk2.
        std::atomic<bool> hasPetTraitColumns{false};
        // The same for pet_food and pet_bond.
        std::atomic<bool> hasPetFoodColumn{false};
        std::atomic<bool> hasPetBondColumn{false};
    };

    MeterConfig s_config;

    // A std::string, not a literal: DataMap takes std::string const&, and 18 characters do not fit
    // the small-string buffer, so a literal allocated on every metered hit.
    std::string const FIGHT_KEY = "DCCombatMeterFight";

    // Events further apart than this belong to different fights. It keeps a
    // stray totem tick after combat from being glued onto the next pull.
    constexpr uint32 FIGHT_GAP_MS = 15000;

    enum DamageSource : uint8
    {
        SOURCE_PLAYER = 0,
        SOURCE_PET    = 1,
        SOURCE_MINION = 2,
        SOURCE_PET_MISSED = 3,  // spells of the pet that deal no damage and did not land
    };

    // Values of dc_bench_fight.killer_type.
    enum KillerType : uint8
    {
        KILLER_NONE     = 0,    // no killing blow seen
        KILLER_CREATURE = 1,    // killer_entry holds the creature entry
        KILLER_PLAYER   = 2,    // a player, or a pet, totem or guardian a player controls
        KILLER_OTHER    = 3,    // no attacker (scripted kill)
    };

    struct SpellTotal
    {
        uint8 source = SOURCE_PLAYER;
        uint32 casterEntry = 0;     // creature entry of the pet or minion, 0 for the character
        uint32 spellId = 0;         // 0: melee swing
        uint64 damage = 0;
        uint32 hits = 0;
    };

    // A fight rarely uses more; the rest is lumped into one "other" entry so a long multi-pull stays bounded.
    constexpr size_t MAX_SPELL_TOTALS = 40;
    constexpr uint32 OTHER_SPELLS_ID = std::numeric_limits<uint32>::max();

    struct Fight : public DataMap::Base
    {
        bool active = false;
        uint32 startMs = 0;
        uint32 lastEventMs = 0;
        uint64 damagePlayer = 0;
        uint64 damagePet = 0;
        uint64 damageMinion = 0;
        uint64 healingDone = 0;
        uint64 damageTaken = 0;
        uint64 damageTakenPlayers = 0;  // the part of damageTaken that players (or what they control) dealt

        uint8 killerType = KILLER_NONE;
        uint32 killerEntry = 0;

        // The creature with the most health among those hit: the boss in a
        // boss fight, the mob in a solo kill.
        uint32 targetEntry = 0;
        uint32 targetMaxHealth = 0;
        uint8 targetLevel = 0;
        uint8 targetRank = 0;

        uint32 biggestSpellHit = 0;
        uint32 biggestSpellId = 0;

        // The character's offence when the fight started, before any of its procs: what the damage per hit of a
        // spell rank is to be read against.
        uint32 spellPower = 0;      // magic schools
        uint32 attackPower = 0;     // ranged for hunters, melee for everyone else
        float spellCrit = 0.0f;     // percent, the best magic school
        float physicalCrit = 0.0f;  // percent, ranged for hunters
        float spellHaste = 0.0f;    // percent from haste rating only (no talents or buffs)
        float physicalHaste = 0.0f; // percent from haste rating only, ranged for hunters
        float spellHit = 0.0f;      // percent bonus to hit (rating and talents)
        float physicalHit = 0.0f;   // percent bonus to hit, ranged for hunters
        float expertise = 0.0f;     // percent off the target's dodge and parry chance
        float armorPen = 0.0f;      // percent from armor penetration rating

        // How the character's own attacks ended (pets and minions not included). Swings are main and off hand auto
        // attacks; spells are the ones that deal damage, directly or over time, cast at a target not friendly to it.
        uint32 swings = 0;
        uint32 swingCrits = 0;
        uint32 swingMisses = 0;
        uint32 swingDodgesParries = 0;
        uint32 swingGlancing = 0;
        uint32 spellAttempts = 0;
        uint32 spellMisses = 0;
        uint32 spellResists = 0;
        uint32 spellDodgesParries = 0;
        uint32 spellOther = 0;      // immune, evade, reflect, absorb, deflect
        uint32 spellDirectHits = 0; // landed spells with a direct damage effect: what spellCrits is out of
        uint32 spellCrits = 0;

        uint32 earlyMs = 0;         // the last thing the pet did or took before the fight started, 0: nothing
        DarkChaos::PetState petStateStart = DarkChaos::PetState::None;
        DarkChaos::PetState petStateEnd = DarkChaos::PetState::None;
        bool petStateEndKnown = false;  // taken at the killing blow: a dead character's pet is gone when the fight ends
        uint32 petEntry = 0;
        uint8 petLevel = 0;
        uint8 petDeaths = 0;
        uint32 petFirstHitMs = 0;   // since the start, at least 1; 0: never
        uint64 petDamageTaken = 0;
        uint64 petHealingTaken = 0;
        uint32 petMaxHealth = 0;
        uint32 petAttackPower = 0;
        DarkChaos::PetTraits petTraits;
        uint8 petFood = 0;

        std::vector<SpellTotal> spells;
    };

    void AddSpellTotal(Fight* fight, uint8 source, uint32 casterEntry, uint32 spellId, uint32 damage)
    {
        for (SpellTotal& total : fight->spells)
            if (total.source == source && total.casterEntry == casterEntry && total.spellId == spellId)
            {
                total.damage += damage;
                ++total.hits;
                return;
            }

        if (fight->spells.size() >= MAX_SPELL_TOTALS)
        {
            source = SOURCE_PLAYER;
            casterEntry = 0;
            spellId = OTHER_SPELLS_ID;
            for (SpellTotal& total : fight->spells)
                if (total.spellId == OTHER_SPELLS_ID)
                {
                    total.damage += damage;
                    ++total.hits;
                    return;
                }
        }

        fight->spells.push_back({ source, casterEntry, spellId, damage, 1 });
    }

    void NoteOffence(Fight* fight, Player* player)
    {
        bool const ranged = player->getClass() == CLASS_HUNTER;
        fight->spellPower = uint32(std::max(0, player->SpellBaseDamageBonusDone(SPELL_SCHOOL_MASK_MAGIC)));
        WeaponAttackType const attack = ranged ? RANGED_ATTACK : BASE_ATTACK;
        fight->attackPower = uint32(std::max(0.0f, player->GetTotalAttackPowerValue(attack)));
        fight->spellCrit = 0.0f;
        for (uint8 school = SPELL_SCHOOL_HOLY; school < MAX_SPELL_SCHOOL; ++school)
        {
            float const crit = player->GetFloatValue(PLAYER_SPELL_CRIT_PERCENTAGE1 + school);
            fight->spellCrit = std::max(fight->spellCrit, crit);
        }
        fight->physicalCrit = player->GetFloatValue(ranged ? PLAYER_RANGED_CRIT_PERCENTAGE : PLAYER_CRIT_PERCENTAGE);
        fight->spellHaste = player->GetRatingBonusValue(CR_HASTE_SPELL);
        fight->physicalHaste = player->GetRatingBonusValue(ranged ? CR_HASTE_RANGED : CR_HASTE_MELEE);
        fight->spellHit = player->m_modSpellHitChance;
        fight->physicalHit = ranged ? player->m_modRangedHitChance : player->m_modMeleeHitChance;
        fight->expertise = player->GetExpertiseDodgeOrParryReduction(BASE_ATTACK);
        fight->armorPen = player->GetRatingBonusValue(CR_ARMOR_PENETRATION);
    }

    // What the pet is, as it was when the fight first saw it.
    void NotePet(Fight* fight, Pet const* pet)
    {
        // A pet that is still being loaded has no auras yet and would count as not fed
        if (fight->petEntry || pet->isBeingLoaded())
            return;

        fight->petEntry = pet->GetEntry();
        fight->petLevel = pet->GetLevel();
        fight->petMaxHealth = pet->GetMaxHealth();
        fight->petAttackPower = uint32(std::max(0.0f, pet->GetTotalAttackPowerValue(BASE_ATTACK)));
        if (DarkChaos::PetTraits const* traits = DarkChaos::GetPetTraits(pet))
            fight->petTraits = *traits;
        fight->petFood = DCPets::GetFood(pet);
    }

    DarkChaos::PetState GetPetStateAtEnd(Fight const& fight, Player const* player)
    {
        // The pet's own "cannot reach" flag is cleared as soon as it walks back, so ask whether it gave up on the way.
        DarkChaos::PetState const state = DarkChaos::GetPetState(player);
        if (state == DarkChaos::PetState::Out && !fight.damagePet)
            if (Pet const* pet = player->GetPet())
                if (DarkChaos::HasPetGivenUpChaseSince(pet, fight.startMs))
                    return DarkChaos::PetState::NoWay;

        return state;
    }

    // Whether a spell's outcome is counted: it deals damage, directly or over time. `direct` tells which, since
    // only a direct hit can crit when it lands (the crit flag of a periodic aura says nothing about its ticks).
    bool IsDamageSpell(SpellInfo const* spellInfo, bool& direct)
    {
        bool periodic = false;
        direct = false;
        for (SpellEffectInfo const& effect : spellInfo->Effects)
        {
            switch (effect.Effect)
            {
                case SPELL_EFFECT_SCHOOL_DAMAGE:
                case SPELL_EFFECT_WEAPON_DAMAGE:
                case SPELL_EFFECT_WEAPON_DAMAGE_NOSCHOOL:
                case SPELL_EFFECT_NORMALIZED_WEAPON_DMG:
                case SPELL_EFFECT_WEAPON_PERCENT_DAMAGE:
                case SPELL_EFFECT_HEALTH_LEECH:
                    direct = true;
                    break;
                case SPELL_EFFECT_APPLY_AURA:
                    if (effect.ApplyAuraName == SPELL_AURA_PERIODIC_DAMAGE ||
                        effect.ApplyAuraName == SPELL_AURA_PERIODIC_LEECH ||
                        effect.ApplyAuraName == SPELL_AURA_PERIODIC_DAMAGE_PERCENT)
                        periodic = true;
                    break;
                default:
                    break;
            }
        }
        return direct || periodic;
    }

    bool IsMetered(Player const* player)
    {
        if (player->GetLevel() < s_config.minLevel)
            return false;

        WorldSession const* session = player->GetSession();
        bool isBot = session && session->IsBot();
        return isBot ? s_config.bots.load() : s_config.players.load();
    }

    // The player's running fight. Starts one when `start` is set and none is
    // running (or the running one has gone quiet); returns nullptr otherwise.
    Fight* TouchFight(Player* player, bool start)
    {
        Fight* fight = player->CustomData.GetDefault<Fight>(FIGHT_KEY);
        uint32 now = getMSTime();

        if (fight->active && getMSTimeDiff(fight->lastEventMs, now) > FIGHT_GAP_MS)
            *fight = Fight();

        if (!fight->active)
        {
            if (!start)
                return nullptr;

            if (fight->earlyMs && getMSTimeDiff(fight->earlyMs, now) > FIGHT_GAP_MS)
                *fight = Fight();

            fight->active = true;
            fight->startMs = now;
            NoteOffence(fight, player);

            if (s_config.hasPetColumns)
            {
                fight->petStateStart = DarkChaos::GetPetState(player);
                if (Pet const* pet = player->GetPet())
                    NotePet(fight, pet);
            }
        }

        fight->lastEventMs = now;
        return fight;
    }

    // The fight that something the pet does or takes belongs to: the running one, or the one about to start. Never
    // starts one and never moves its times. nullptr when the running one has gone quiet, or when nothing is counted.
    Fight* PetFight(Player* owner)
    {
        if (!owner || !s_config.hasPetColumns || !IsMetered(owner))
            return nullptr;

        Fight* fight = owner->CustomData.GetDefault<Fight>(FIGHT_KEY);
        uint32 const now = getMSTime();
        if (fight->active)
            return getMSTimeDiff(fight->lastEventMs, now) > FIGHT_GAP_MS ? nullptr : fight;

        if (fight->earlyMs && getMSTimeDiff(fight->earlyMs, now) > FIGHT_GAP_MS)
            *fight = Fight();

        fight->earlyMs = now;
        return fight;
    }

    void NoteTarget(Fight* fight, Unit const* victim)
    {
        Creature const* creature = victim->ToCreature();
        if (!creature || creature->GetMaxHealth() <= fight->targetMaxHealth)
            return;

        fight->targetEntry = creature->GetEntry();
        fight->targetMaxHealth = creature->GetMaxHealth();
        fight->targetLevel = creature->GetLevel();
        fight->targetRank = uint8(creature->GetCreatureTemplate()->rank);
    }

    uint32 ClampToUInt32(uint64 value)
    {
        return uint32(std::min<uint64>(value, std::numeric_limits<uint32>::max()));
    }

    uint32 ClampToUInt16(uint32 value)
    {
        return std::min<uint32>(value, std::numeric_limits<uint16>::max());
    }
}

class dc_combat_meter_world : public WorldScript
{
public:
    dc_combat_meter_world() : WorldScript("dc_combat_meter_world",
        { WORLDHOOK_ON_AFTER_CONFIG_LOAD, WORLDHOOK_ON_STARTUP, WORLDHOOK_ON_UPDATE }) { }

    // The first config load runs before the world is up; the column check waits for OnStartup then.
    void OnStartup() override
    {
        RefreshColumns();
    }

    void OnUpdate(uint32 diff) override
    {
        _queryProcessor.ProcessReadyCallbacks();

        _pruneTimer += diff;
        if (_pruneTimer < PRUNE_INTERVAL_MS)
            return;

        _pruneTimer = 0;
        uint32 const retentionDays = s_config.retentionDays;
        if (!retentionDays)
            return;

        if (s_config.hasFightTable)
            PruneOldest("dc_bench_fight", retentionDays);
        if (s_config.hasSpellTable)
            PruneOldest("dc_bench_spell", retentionDays);
    }

    void OnAfterConfigLoad(bool reload) override
    {
        if (reload)
            RefreshColumns();

        s_config.bots = sConfigMgr->GetOption<bool>("DC.Bench.Meter.Bots", true);
        s_config.players = sConfigMgr->GetOption<bool>("DC.Bench.Meter.Players", true);
        s_config.runId = sConfigMgr->GetOption<uint32>("DC.Bench.Meter.RunId", 0);
        s_config.samplePct = std::min<uint32>(sConfigMgr->GetOption<uint32>("DC.Bench.Meter.SamplePct", 100), 100);
        s_config.minDurationMs = sConfigMgr->GetOption<uint32>("DC.Bench.Meter.MinDurationMs", 3000);
        s_config.minLevel = sConfigMgr->GetOption<uint32>("DC.Bench.Meter.MinLevel", 1);
        s_config.retentionDays = sConfigMgr->GetOption<uint32>("DC.Bench.Meter.RetentionDays", DEFAULT_RETENTION_DAYS);
        s_config.enabled = sConfigMgr->GetOption<bool>("DC.Bench.Meter.Enable", false);
    }

private:
    // Ids grow with fight_time and neither table indexes fight_time, so this looks up the oldest id and deletes the
    // expired rows among the next PRUNE_BATCH_IDS ids: a primary key range, never a full table scan.
    void PruneOldest(char const* table, uint32 retentionDays)
    {
        _queryProcessor.AddCallback(CharacterDatabase.AsyncQuery(Acore::StringFormat("SELECT MIN(id) FROM {}", table))
            .WithCallback([table, retentionDays](QueryResult result)
            {
                if (!result || result->Fetch()[0].IsNull())
                    return;

                uint64 const oldestId = result->Fetch()[0].Get<uint64>();
                CharacterDatabase.Execute(Acore::StringFormat(
                    "DELETE FROM {} WHERE id < {} AND fight_time < NOW() - INTERVAL {} DAY",
                    table, oldestId + PRUNE_BATCH_IDS, retentionDays));
            }));
    }

    static void RefreshColumns()
    {
        s_config.hasFightTable = CharacterDatabase.Query("SHOW TABLES LIKE 'dc_bench_fight'") != nullptr;
        s_config.hasSpellHitColumns =
            CharacterDatabase.Query("SHOW COLUMNS FROM dc_bench_fight LIKE 'biggest_spell_hit'") != nullptr;
        s_config.hasSpellTable = CharacterDatabase.Query("SHOW TABLES LIKE 'dc_bench_spell'") != nullptr;
        s_config.hasKillerColumns =
            CharacterDatabase.Query("SHOW COLUMNS FROM dc_bench_fight LIKE 'killer_type'") != nullptr;
        s_config.hasStatColumns =
            CharacterDatabase.Query("SHOW COLUMNS FROM dc_bench_fight LIKE 'physical_crit'") != nullptr;
        s_config.hasRatingColumns =
            CharacterDatabase.Query("SHOW COLUMNS FROM dc_bench_fight LIKE 'spell_crits'") != nullptr;
        s_config.hasPetColumns =
            CharacterDatabase.Query("SHOW COLUMNS FROM dc_bench_fight LIKE 'pet_attack_power'") != nullptr;
        s_config.hasPetTraitColumns = s_config.hasPetColumns &&
            CharacterDatabase.Query("SHOW COLUMNS FROM dc_bench_fight LIKE 'pet_quirk2'") != nullptr;
        s_config.hasPetFoodColumn = s_config.hasPetColumns &&
            CharacterDatabase.Query("SHOW COLUMNS FROM dc_bench_fight LIKE 'pet_food'") != nullptr;
        s_config.hasPetBondColumn = s_config.hasPetColumns &&
            CharacterDatabase.Query("SHOW COLUMNS FROM dc_bench_fight LIKE 'pet_bond'") != nullptr;
    }

    QueryCallbackProcessor _queryProcessor;
    uint32 _pruneTimer = 0;
};

class dc_combat_meter_unit : public UnitScript
{
public:
    dc_combat_meter_unit() : UnitScript("dc_combat_meter_unit", true,
        { UNITHOOK_ON_HEAL, UNITHOOK_MODIFY_SPELL_DAMAGE_TAKEN, UNITHOOK_ON_DEAL_DAMAGE_DETAIL,
          UNITHOOK_ON_MELEE_ATTACK_OUTCOME, UNITHOOK_ON_SPELL_HIT_OUTCOME }) { }

    void OnMeleeAttackOutcome(Unit* attacker, Unit* /*victim*/, WeaponAttackType /*attType*/, uint8 outcome) override
    {
        if (!s_config.enabled || !s_config.hasRatingColumns || outcome == MELEE_HIT_EVADE || !attacker)
            return;

        Player* player = attacker->ToPlayer();
        if (!player || !IsMetered(player))
            return;

        Fight* fight = TouchFight(player, true);
        ++fight->swings;
        switch (outcome)
        {
            case MELEE_HIT_CRIT:
                ++fight->swingCrits;
                break;
            case MELEE_HIT_MISS:
                ++fight->swingMisses;
                break;
            case MELEE_HIT_DODGE:
            case MELEE_HIT_PARRY:
                ++fight->swingDodgesParries;
                break;
            case MELEE_HIT_GLANCING:
                ++fight->swingGlancing;
                break;
            default:
                break;
        }
    }

    void OnSpellHitOutcome(Unit* caster, Unit* target, SpellInfo const* spellInfo, uint8 missInfo, bool crit) override
    {
        if (!s_config.enabled || !caster || !target || !spellInfo)
            return;

        if (Pet const* pet = caster->ToPet())
        {
            NotePetSpell(pet, spellInfo, missInfo);
            return;
        }

        if (!s_config.hasRatingColumns || caster == target)
            return;

        Player* player = caster->ToPlayer();
        if (!player || !IsMetered(player))
            return;

        bool direct = false;
        if (!IsDamageSpell(spellInfo, direct) || player->IsFriendlyTo(target))
            return;

        Fight* fight = TouchFight(player, true);
        ++fight->spellAttempts;
        switch (missInfo)
        {
            case SPELL_MISS_NONE:
            case SPELL_MISS_BLOCK:  // a blocked ability still lands, for less
                if (direct)
                {
                    ++fight->spellDirectHits;
                    if (crit)
                        ++fight->spellCrits;
                }
                break;
            case SPELL_MISS_MISS:
                ++fight->spellMisses;
                break;
            case SPELL_MISS_RESIST:
                ++fight->spellResists;
                break;
            case SPELL_MISS_DODGE:
            case SPELL_MISS_PARRY:
                ++fight->spellDodgesParries;
                break;
            default:
                ++fight->spellOther;
                break;
        }
    }

    // Right after the DealDamage hooks (so after the Mythic+ scaling) with the spell that dealt the damage.
    void OnDealDamageDetail(Unit* attacker, Unit* victim, uint32 damage, DamageEffectType /*damagetype*/,
        SpellInfo const* spellProto) override
    {
        if (!s_config.enabled || !damage || !victim || attacker == victim)
            return;

        uint32 effective = std::min(damage, victim->GetHealth());

        if (attacker)
            if (Player* owner = attacker->GetCharmerOrOwnerPlayerOrPlayerItself())
                if (IsMetered(owner))
                {
                    Fight* fight = TouchFight(owner, true);
                    uint8 source = SOURCE_PLAYER;
                    if (attacker == owner)
                        fight->damagePlayer += effective;
                    else if (Pet const* pet = attacker->ToPet())
                    {
                        fight->damagePet += effective;
                        source = SOURCE_PET;
                        if (s_config.hasPetColumns)
                        {
                            NotePet(fight, pet);
                            if (!fight->petFirstHitMs)
                                fight->petFirstHitMs = std::max<uint32>(1, getMSTimeDiff(fight->startMs, getMSTime()));
                        }
                    }
                    else
                    {
                        fight->damageMinion += effective;
                        source = SOURCE_MINION;
                    }

                    if (s_config.hasSpellTable && effective)
                        AddSpellTotal(fight, source, attacker->IsCreature() ? attacker->GetEntry() : 0,
                            spellProto ? spellProto->Id : 0, effective);

                    NoteTarget(fight, victim);
                }

        if (Pet const* pet = victim->ToPet())
            if (Fight* fight = PetFight(pet->GetOwner()))
            {
                NotePet(fight, pet);
                fight->petDamageTaken += effective;
                if (damage >= victim->GetHealth() && fight->petDeaths < std::numeric_limits<uint8>::max())
                    ++fight->petDeaths;
            }

        if (Player* target = victim->ToPlayer())
            if (IsMetered(target))
            {
                Fight* fight = TouchFight(target, true);
                fight->damageTaken += effective;

                Player const* attackingPlayer = attacker ? attacker->GetCharmerOrOwnerPlayerOrPlayerItself() : nullptr;
                if (attackingPlayer)
                    fight->damageTakenPlayers += effective;

                // This hook runs before the health drops and after absorbs, so a hit this large is the killing blow.
                if (damage >= victim->GetHealth())
                {
                    if (s_config.hasPetColumns)
                    {
                        fight->petStateEnd = GetPetStateAtEnd(*fight, target);
                        fight->petStateEndKnown = true;
                    }

                    if (attackingPlayer)
                    {
                        fight->killerType = KILLER_PLAYER;
                        fight->killerEntry = 0;
                    }
                    else if (attacker && attacker->IsCreature())
                    {
                        fight->killerType = KILLER_CREATURE;
                        fight->killerEntry = attacker->GetEntry();
                    }
                    else
                    {
                        fight->killerType = KILLER_OTHER;
                        fight->killerEntry = 0;
                    }
                }
            }
    }

    void ModifySpellDamageTaken(Unit* target, Unit* attacker, int32& damage, SpellInfo const* spellInfo) override
    {
        if (!s_config.enabled || damage <= 0 || !target || !attacker || !spellInfo)
            return;

        Player* player = target->ToPlayer();
        if (!player || !attacker->IsCreature() || attacker->IsControlledByPlayer() || !IsMetered(player))
            return;

        Fight* fight = TouchFight(player, true);
        if (uint32(damage) > fight->biggestSpellHit)
        {
            fight->biggestSpellHit = uint32(damage);
            fight->biggestSpellId = spellInfo->Id;
        }
    }

    void OnHeal(Unit* healer, Unit* receiver, uint32& gain) override
    {
        if (!s_config.enabled || !gain)
            return;

        if (Pet const* pet = receiver ? receiver->ToPet() : nullptr)
            if (Fight* fight = PetFight(pet->GetOwner()))
                fight->petHealingTaken += gain;

        if (!healer)
            return;

        // Healing never starts a fight: topping up between pulls is not combat.
        if (Player* owner = healer->GetCharmerOrOwnerPlayerOrPlayerItself())
            if (IsMetered(owner))
                if (Fight* fight = TouchFight(owner, false))
                    fight->healingDone += gain;
    }

private:
    // A spell of the pet that deals no damage. The ones that do are counted by what they deal, passives and the
    // spells its abilities trigger are not counted.
    static void NotePetSpell(Pet const* pet, SpellInfo const* spellInfo, uint8 missInfo)
    {
        bool direct = false;
        if (!s_config.hasSpellTable || spellInfo->IsPassive() || !pet->HasSpell(spellInfo->Id) ||
            IsDamageSpell(spellInfo, direct))
            return;

        if (Fight* fight = PetFight(pet->GetOwner()))
        {
            NotePet(fight, pet);
            AddSpellTotal(fight, missInfo == SPELL_MISS_NONE ? SOURCE_PET : SOURCE_PET_MISSED, pet->GetEntry(),
                spellInfo->Id, 0);
        }
    }
};

class dc_combat_meter_player : public PlayerScript
{
public:
    dc_combat_meter_player() : PlayerScript("dc_combat_meter_player", { PLAYERHOOK_ON_PLAYER_LEAVE_COMBAT }) { }

    void OnPlayerLeaveCombat(Player* player) override
    {
        Fight* running = player->CustomData.Get<Fight>(FIGHT_KEY);
        if (!running || !running->active)
            return;

        Fight fight = *running;
        *running = Fight();

        if (!s_config.enabled)
            return;

        uint32 durationMs = getMSTimeDiff(fight.startMs, fight.lastEventMs);
        uint64 dealt = fight.damagePlayer + fight.damagePet + fight.damageMinion;
        if (durationMs < s_config.minDurationMs || (!dealt && !fight.healingDone))
            return;

        uint32 samplePct = s_config.samplePct;
        if (samplePct < 100 && urand(1, 100) > samplePct)
            return;

        WorldSession const* session = player->GetSession();
        Group const* group = player->GetGroup();

        if (s_config.hasSpellTable && !fight.spells.empty())
            WriteSpellTotals(player, fight, session && session->IsBot());

        // Numbers only, so the statement can be built as text. Optional columns are named only when they exist:
        // an INSERT naming a missing column would lose every row.
        std::string columns = "run_id, guid, is_bot, class, spec, level, item_level, group_size, map, zone, "
            "target_entry, target_level, target_rank, target_max_health, duration_ms, damage_player, damage_pet, "
            "damage_minion, healing_done, damage_taken, max_health, died";
        std::string values = Acore::StringFormat(
            "{}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}",
            s_config.runId.load(), player->GetGUID().GetCounter(), (session && session->IsBot()) ? 1 : 0,
            uint32(player->getClass()), uint32(player->GetMostPointsTalentTree()), uint32(player->GetLevel()),
            uint32(player->GetAverageItemLevel()), group ? group->GetMembersCount() : uint32(1), player->GetMapId(),
            player->GetZoneId(), fight.targetEntry, uint32(fight.targetLevel), uint32(fight.targetRank),
            fight.targetMaxHealth, durationMs, ClampToUInt32(fight.damagePlayer), ClampToUInt32(fight.damagePet),
            ClampToUInt32(fight.damageMinion), ClampToUInt32(fight.healingDone), ClampToUInt32(fight.damageTaken),
            player->GetMaxHealth(), player->IsAlive() ? 0 : 1);

        if (s_config.hasSpellHitColumns)
        {
            columns += ", biggest_spell_hit, biggest_spell_id";
            values += Acore::StringFormat(", {}, {}", fight.biggestSpellHit, fight.biggestSpellId);
        }

        if (s_config.hasKillerColumns)
        {
            columns += ", damage_taken_players, killer_type, killer_entry";
            values += Acore::StringFormat(", {}, {}, {}", ClampToUInt32(fight.damageTakenPlayers),
                uint32(fight.killerType), fight.killerEntry);
        }

        if (s_config.hasStatColumns)
        {
            columns += ", spell_power, attack_power, spell_crit, physical_crit";
            values += Acore::StringFormat(", {}, {}, {:.2f}, {:.2f}", fight.spellPower, fight.attackPower,
                fight.spellCrit, fight.physicalCrit);
        }

        if (s_config.hasRatingColumns)
        {
            columns += ", spell_haste, physical_haste, spell_hit, physical_hit, expertise, armor_pen, swings, "
                "swing_crits, swing_misses, swing_dodges_parries, swing_glancing, spell_attempts, spell_misses, "
                "spell_resists, spell_dodges_parries, spell_other, spell_direct_hits, spell_crits";
            values += Acore::StringFormat(", {:.2f}, {:.2f}, {:.2f}, {:.2f}, {:.2f}, {:.2f}", fight.spellHaste,
                fight.physicalHaste, fight.spellHit, fight.physicalHit, fight.expertise, fight.armorPen);
            values += Acore::StringFormat(", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}",
                ClampToUInt16(fight.swings), ClampToUInt16(fight.swingCrits), ClampToUInt16(fight.swingMisses),
                ClampToUInt16(fight.swingDodgesParries), ClampToUInt16(fight.swingGlancing),
                ClampToUInt16(fight.spellAttempts), ClampToUInt16(fight.spellMisses),
                ClampToUInt16(fight.spellResists), ClampToUInt16(fight.spellDodgesParries),
                ClampToUInt16(fight.spellOther), ClampToUInt16(fight.spellDirectHits), ClampToUInt16(fight.spellCrits));
        }

        if (s_config.hasPetColumns)
        {
            DarkChaos::PetState const stateEnd =
                fight.petStateEndKnown && !player->IsAlive() ? fight.petStateEnd : GetPetStateAtEnd(fight, player);
            columns += ", pet_entry, pet_level, pet_state_start, pet_state_end, pet_deaths, pet_first_hit_ms, "
                "pet_damage_taken, pet_healing_taken, pet_max_health, pet_attack_power";
            values += Acore::StringFormat(", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}", fight.petEntry,
                uint32(fight.petLevel), uint32(fight.petStateStart), uint32(stateEnd), uint32(fight.petDeaths),
                fight.petFirstHitMs, ClampToUInt32(fight.petDamageTaken), ClampToUInt32(fight.petHealingTaken),
                fight.petMaxHealth, fight.petAttackPower);
        }

        if (s_config.hasPetTraitColumns)
        {
            columns += ", pet_nature, pet_quirk1, pet_quirk2";
            values += Acore::StringFormat(", {}, {}, {}", uint32(fight.petTraits.Nature),
                uint32(fight.petTraits.Quirk1), uint32(fight.petTraits.Quirk2));
        }

        if (s_config.hasPetFoodColumn)
        {
            columns += ", pet_food";
            values += Acore::StringFormat(", {}", uint32(fight.petFood));
        }

        if (s_config.hasPetBondColumn)
        {
            columns += ", pet_bond";
            values += Acore::StringFormat(", {}", uint32(fight.petTraits.BondLevel));
        }

        CharacterDatabase.Execute("INSERT INTO dc_bench_fight (" + columns + ") VALUES (" + values + ")");
    }

private:
    // One row per spell, pet and minion of the fight. Numbers only, so the statement can be built as text.
    static void WriteSpellTotals(Player const* player, Fight const& fight, bool isBot)
    {
        std::string values;
        values.reserve(fight.spells.size() * 64);
        for (SpellTotal const& total : fight.spells)
        {
            if (!values.empty())
                values += ", ";
            values += Acore::StringFormat("({}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {})", s_config.runId.load(),
                player->GetGUID().GetCounter(), isBot ? 1 : 0, uint32(player->getClass()),
                uint32(player->GetMostPointsTalentTree()), uint32(player->GetLevel()), player->GetMapId(),
                uint32(total.source), total.casterEntry, total.spellId, ClampToUInt32(total.damage), total.hits);
        }

        CharacterDatabase.Execute("INSERT INTO dc_bench_spell (run_id, guid, is_bot, class, spec, level, map, source, "
            "caster_entry, spell_id, damage, hits) VALUES " + values);
    }
};

void AddSC_dc_combat_meter()
{
    new dc_combat_meter_world();
    new dc_combat_meter_unit();
    new dc_combat_meter_player();
}
