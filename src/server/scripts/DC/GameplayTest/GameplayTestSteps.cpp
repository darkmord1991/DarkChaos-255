/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU AGPL v3 license
 * Copyright (C) 2025+ DarkChaos-255 Custom Scripts
 *
 * Gameplay test harness: scenario validation, step actions and metrics.
 * The schema is documented in apps/gameplay-test/README.md; keep the two (and
 * the offline validator in apps/gameplay-test/run.py) in step.
 *
 * World thread only (see GameplayTestRunner.h). Every unit a step touches is
 * resolved from the run's own references - an actor of the lab account or an
 * object the run spawned - so a step can never reach a real player.
 */

#include "GameplayTestRunner.h"
#include "GameplayTestActor.h"
#include "Bag.h"
#include "Creature.h"
#include "DBCStores.h"
#include "DCItemUpgradeApi.h"
#include "GameObject.h"
#include "GossipDef.h"
#include "InstanceSaveMgr.h"
#include "InstanceScript.h"
#include "Item.h"
#include "ItemPackets.h"
#include "Log.h"
#include "Mail.h"
#include "MailMgr.h"
#include "Map.h"
#include "ObjectMgr.h"
#include "Opcodes.h"
#include "Pet.h"
#include "PetPackets.h"
#include "Player.h"
#include "PlayerMovementMgr.h"
#include "QuestDef.h"
#include "Spell.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellHistory.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "StringFormat.h"
#include "TemporarySummon.h"
#include "Transport.h"
#include "World.h"
#include "WorldConfig.h"
#include "WorldPacket.h"
#include "WorldSession.h"
#include "DC/DungeonQoL/dc_dungeon_qol.h"
#include "DC/MythicPlus/dc_mythicplus_run_manager.h"
#include "DC/Pets/dc_pet_behaviour.h"
#include "DC/Pets/dc_pet_bond.h"
#include "DC/Pets/dc_pet_feeding.h"
#include "DC/Pets/dc_pet_identity.h"
#include "DC/Pets/dc_pets.h"
#include "DC/Professions/dc_professions.h"
#include "DC/Progression/Prestige/dc_prestige_api.h"
#include <algorithm>
#include <atomic>
#include <cctype>
#include <cmath>
#include <optional>
#include <set>
#include <unordered_map>

namespace DC::GameplayTest
{
    namespace
    {
        constexpr uint32 PENDING_GRACE_MS = 5000;
        constexpr uint32 DEFAULT_STEP_TIMEOUT_MS = 5000;
        constexpr uint32 TELEPORT_TIMEOUT_MS = 15000;
        constexpr uint32 UNTIL_TIMEOUT_MS = 10000;
        constexpr uint32 MAX_ITEM_COUNT = 1000;
        constexpr double DEFAULT_TOLERANCE = 0.0001;
        constexpr uint32 SPELL_CALL_PET = 883;

        // What a step needs besides "action". Refs are checked separately.
        struct ActionSpec
        {
            std::vector<char const*> required;
        };

        std::unordered_map<std::string, ActionSpec> const& Actions()
        {
            static std::unordered_map<std::string, ActionSpec> const actions =
            {
                { "teleport",          { {} } },
                { "world_phase",       { {} } },
                { "set_difficulty",    { {} } },
                { "clear_instances",   { {} } },
                { "fight",             { { "entries", "stages" } } },
                { "set_level",         { { "level" } } },
                { "set_skill",         { { "skill", "value" } } },
                { "learn",             { { "spell" } } },
                { "unlearn",           { { "spell" } } },
                { "add_item",          { { "item" } } },
                { "remove_item",       { { "item" } } },
                { "equip",             { { "item" } } },
                { "unequip",           { { "slot" } } },
                { "set_rest_bonus",    { { "value" } } },
                { "set_xp_gain",       { { "enabled" } } },
                { "cast",              { { "spell" } } },
                { "add_aura",          { { "spell", "target" } } },
                { "remove_aura",       { { "spell", "target" } } },
                { "spawn",             { { "id", "entry" } } },
                { "spawn_object",      { { "id", "entry" } } },
                { "find",              { { "id", "entry" } } },
                { "despawn",           { { "target" } } },
                { "kill",              { { "target" } } },
                { "talk",              { { "target" } } },
                { "use_object",        { { "target" } } },
                { "revive",            { {} } },
                { "accept_resurrect",  { {} } },
                { "set_health",        { { "target" } } },
                { "set_power",         { { "target", "value" } } },
                { "set_money",         { { "copper" } } },
                { "quest_add",         { { "quest" } } },
                { "quest_complete",    { { "quest" } } },
                { "quest_remove",      { { "quest" } } },
                { "item_upgrade",      { { "slot" } } },
                { "prestige",          { {} } },
                { "skill_up",          { { "skill" } } },
                { "order_post",        { { "spell" } } },
                { "order_fill",        { { "order" } } },
                { "order_cancel",      { { "order" } } },
                { "order_bot_fill",    { { "order" } } },
                { "order_expire",      { { "order" } } },
                { "force_masterwork",  { { "enabled" } } },
                { "force_kit",         { { "enabled" } } },
                { "clear_mail",        { {} } },
                { "reset_achievements", { {} } },
                { "pet_create",        { { "entry" } } },
                { "pet_tame",          { { "target" } } },
                { "pet_dismiss",       { {} } },
                { "pet_call",          { {} } },
                { "pet_attack",        { { "target" } } },
                { "pet_stable_give",   { { "entry" } } },
                { "pet_stable_store",  { {} } },
                { "pet_stable_open",   { {} } },
                { "pet_stable_take",   { { "stable" } } },
                { "pet_stable_release", { { "stable" } } },
                { "pet_favourite",     { { "stable" } } },
                { "pet_call_favourite", { { "stable" } } },
                { "pet_set",           { {} } },
                { "pet_reroll",        { {} } },
                { "pet_as_bot",        { { "enabled" } } },
                { "pet_move_to",       { { "x", "y", "z" } } },
                { "pet_feed",          { { "item" } } },
                { "pet_autocast",      { { "spell" } } },
                { "pet_set_name",      { { "name" } } },
                { "pet_set_glow",      { { "enabled" } } },
                { "pet_spend_talents", { {} } },
                { "pet_learn_talent",  { { "talent" } } },
                { "board_ship",        { { "entry" } } },
                { "leave_ship",        { {} } },
                { "wait",              { {} } },
                { "assert",            { { "metric" } } },
                { "snapshot",          { { "metric", "save_as" } } },
                { "log",               { { "message" } } },
            };
            return actions;
        }

        // Metric name -> the extra key it needs ("" for none).
        std::unordered_map<std::string, char const*> const& Metrics()
        {
            static std::unordered_map<std::string, char const*> const metrics =
            {
                { "health", "" }, { "max_health", "" }, { "health_pct", "" },
                { "power", "" }, { "max_power", "" }, { "level", "" }, { "alive", "" }, { "in_combat", "" },
                { "display_id", "" }, { "native_display_id", "" }, { "phase_mask", "" }, { "map_id", "" },
                { "zone_id", "" }, { "exists", "" }, { "creature_alive", "" },
                { "aura", "spell" }, { "aura_stacks", "spell" }, { "aura_charges", "spell" },
                { "aura_duration_ms", "spell" }, { "aura_amount", "spell" }, { "aura_count", "spells" },
                { "spell_cooldown_ms", "spell" }, { "stat", "stat" }, { "knows_spell", "spell" },
                { "item_count", "item" }, { "equipped_item", "slot" }, { "quest_status", "quest" },
                { "quest_rewarded", "quest" }, { "quest_available", "quest" }, { "money", "" },
                { "distance", "target" }, { "resurrect_requested", "" },
                { "mplus_active", "" }, { "mplus_keystone_level", "" }, { "mplus_run_deaths", "" },
                { "mplus_can_activate", "target" }, { "mplus_activation_error", "target" },
                { "battle_res_charges", "" },
                { "prestige_level", "" }, { "prestige_refusal", "" }, { "prestige_restart_level", "" },
                { "item_upgrade_level", "slot" }, { "upgrade_currency", "currency" },
                { "rating", "rating" }, { "rating_pct", "rating" }, { "crit_pct", "attack" },
                { "attack_power", "" }, { "spell_power", "" }, { "armor", "" }, { "speed_rate", "move" },
                { "xp", "" }, { "rest_bonus", "" }, { "skill", "skill" }, { "skill_max", "skill" },
                { "has_title", "title" }, { "has_achievement", "achievement" }, { "mail_count", "" },
                { "mail_items", "item" }, { "mail_money", "" },
                { "orders_open", "" }, { "order_open", "order" }, { "masterworks", "" }, { "prof_week", "board" },
                { "log_count", "" }, { "threat", "target" },
                { "pets_stabled", "" }, { "pets_dismissed", "" }, { "pets_without_traits", "" }, { "pet_rows", "" },
                { "pet_nature", "" }, { "pet_quirk", "" }, { "pet_quirk2", "" }, { "pet_size_pct", "" },
                { "pet_food", "" }, { "pet_bond", "" }, { "pet_bond_level", "" }, { "pet_kills", "" },
                { "pet_talent_points", "" }, { "pet_talents_spent", "" }, { "pet_named", "name" },
                { "pet_autocast", "spell" }, { "pet_variant", "" }, { "pet_lines", "mood" }, { "stand_state", "" },
                { "pet_stance", "" },
                { "pet_identity_rows", "" }, { "scale", "" }, { "weapon_damage", "" }, { "attack_time_ms", "" },
                { "cast_speed", "" }, { "damage_taken_pct", "school" }, { "melee_crit_pct", "" },
                { "spell_mod", "spell" },
            };
            return metrics;
        }

        bool RatingIndex(std::string const& name, CombatRating& out)
        {
            static std::unordered_map<std::string, CombatRating> const ratings =
            {
                { "defense", CR_DEFENSE_SKILL }, { "dodge", CR_DODGE }, { "parry", CR_PARRY }, { "block", CR_BLOCK },
                { "hit_melee", CR_HIT_MELEE }, { "hit_ranged", CR_HIT_RANGED }, { "hit_spell", CR_HIT_SPELL },
                { "crit_melee", CR_CRIT_MELEE }, { "crit_ranged", CR_CRIT_RANGED }, { "crit_spell", CR_CRIT_SPELL },
                { "resilience", CR_CRIT_TAKEN_MELEE }, { "haste_melee", CR_HASTE_MELEE },
                { "haste_ranged", CR_HASTE_RANGED }, { "haste_spell", CR_HASTE_SPELL }, { "expertise", CR_EXPERTISE },
                { "armor_penetration", CR_ARMOR_PENETRATION },
            };
            auto it = ratings.find(name);
            if (it == ratings.end())
                return false;
            out = it->second;
            return true;
        }

        // "melee", "ranged" or "spell"; attack_power takes the first two only.
        bool AttackIndex(std::string const& name, bool allowSpell, uint8& out)
        {
            if (name == "melee")
                out = 0;
            else if (name == "ranged")
                out = 1;
            else if (name == "spell" && allowSpell)
                out = 2;
            else
                return false;
            return true;
        }

        // Only the first change per skill: what the actor had before the run touched it.
        void RememberSkill(ActorState& actor, Player const* player, uint16 skill)
        {
            if (actor.originalSkills.count(skill))
                return;

            SkillSnapshot& original = actor.originalSkills[skill];
            if (!player->HasSkill(skill))
                return;

            original.step = player->GetSkillStep(skill);
            original.value = player->GetPureSkillValue(skill);
            original.max = player->GetPureMaxSkillValue(skill);
        }

        // Only the first piece per slot: what the actor wore before the run touched it.
        void RememberDisplaced(ActorState& actor, uint8 slot, ObjectGuid item)
        {
            for (auto const& [knownSlot, knownItem] : actor.displacedItems)
                if (knownSlot == slot)
                    return;
            actor.displacedItems.emplace_back(slot, item);
        }

        bool HasAutocast(Pet const* pet, uint32 spellId)
        {
            return std::find(pet->m_autospells.begin(), pet->m_autospells.end(), spellId) != pet->m_autospells.end();
        }

        bool MoveIndex(std::string const& name, UnitMoveType& out)
        {
            static std::unordered_map<std::string, UnitMoveType> const moves =
            {
                { "walk", MOVE_WALK }, { "run", MOVE_RUN }, { "run_back", MOVE_RUN_BACK }, { "swim", MOVE_SWIM },
                { "swim_back", MOVE_SWIM_BACK }, { "flight", MOVE_FLIGHT }, { "flight_back", MOVE_FLIGHT_BACK },
            };
            auto it = moves.find(name);
            if (it == moves.end())
                return false;
            out = it->second;
            return true;
        }

        bool IsIdentifier(std::string const& id)
        {
            if (id.empty() || id.size() > 32)
                return false;
            return std::all_of(id.begin(), id.end(), [](unsigned char c)
            {
                return std::islower(c) || std::isdigit(c) || c == '_' || c == '-';
            });
        }

        bool StatIndex(std::string const& name, Stats& out)
        {
            static std::unordered_map<std::string, Stats> const stats =
            {
                { "strength", STAT_STRENGTH }, { "agility", STAT_AGILITY }, { "stamina", STAT_STAMINA },
                { "intellect", STAT_INTELLECT }, { "spirit", STAT_SPIRIT },
            };
            auto it = stats.find(name);
            if (it == stats.end())
                return false;
            out = it->second;
            return true;
        }

        bool PowerIndex(JsonValue const& spec, Unit const* unit, Powers& out)
        {
            JsonValue const* power = spec.Find("power");
            if (!power)
            {
                out = unit->getPowerType();
                return true;
            }

            if (power->IsNumber())
            {
                if (power->AsNumber() < 0.0 || power->AsNumber() >= double(uint32(MAX_POWERS)))
                    return false;
                out = Powers(uint32(power->AsNumber()));
                return true;
            }

            static std::unordered_map<std::string, Powers> const powers =
            {
                { "mana", POWER_MANA }, { "rage", POWER_RAGE }, { "focus", POWER_FOCUS }, { "energy", POWER_ENERGY },
                { "happiness", POWER_HAPPINESS }, { "runes", POWER_RUNE }, { "runic_power", POWER_RUNIC_POWER },
            };
            auto it = power->IsString() ? powers.find(power->AsString()) : powers.end();
            if (it == powers.end())
                return false;
            out = it->second;
            return true;
        }

        bool CurrencyIndex(std::string const& name, DarkChaos::ItemUpgradeApi::Currency& out)
        {
            namespace Api = DarkChaos::ItemUpgradeApi;
            if (name == "token")
                out = Api::CURRENCY_UPGRADE_TOKEN;
            else if (name == "essence")
                out = Api::CURRENCY_ARTIFACT_ESSENCE;
            else if (name == "sap")
                out = Api::CURRENCY_FRONTIER_SAP;
            else
                return false;
            return true;
        }

        Item* FindBagItem(Player* player, uint32 entry)
        {
            for (uint8 slot = INVENTORY_SLOT_ITEM_START; slot < INVENTORY_SLOT_ITEM_END; ++slot)
                if (Item* item = player->GetItemByPos(INVENTORY_SLOT_BAG_0, slot))
                    if (item->GetEntry() == entry)
                        return item;

            for (uint8 bagSlot = INVENTORY_SLOT_BAG_START; bagSlot < INVENTORY_SLOT_BAG_END; ++bagSlot)
                if (Bag* bag = player->GetBagByPos(bagSlot))
                    for (uint32 slot = 0; slot < bag->GetBagSize(); ++slot)
                        if (Item* item = bag->GetItemByPos(uint8(slot)))
                            if (item->GetEntry() == entry)
                                return item;

            return nullptr;
        }

        void ApplyLevel(Player* player, uint8 level)
        {
            if (player->GetLevel() == level)
                return;
            player->GiveLevel(level);
            player->InitTalentForLevel();
            player->SetUInt32Value(PLAYER_XP, 0);
        }

        Outcome StepError(StepRecord& record, std::string message)
        {
            record.message = std::move(message);
            return Outcome::Error;
        }

        Outcome StepFail(StepRecord& record, std::string message)
        {
            record.message = std::move(message);
            return Outcome::Fail;
        }

        MetricResult MetricOk(double number, std::string detail = {})
        {
            return { Eval::Ok, Value::Number(number), std::move(detail) };
        }

        MetricResult MetricText(std::string text)
        {
            return { Eval::Ok, Value::Text(std::move(text)), {} };
        }

        MetricResult MetricPending(std::string why)
        {
            return { Eval::Pending, Value(), std::move(why) };
        }

        MetricResult MetricError(std::string why)
        {
            return { Eval::Error, Value(), std::move(why) };
        }

        // All comparators present must hold. Returns the first one that does not.
        bool Compare(Value const& value, JsonValue const& spec, std::string& why)
        {
            double const tolerance = spec.GetNumber("tolerance", DEFAULT_TOLERANCE);
            auto numberOf = [](JsonValue const& expected, double& out)
            {
                if (expected.IsNumber())
                    out = expected.AsNumber();
                else if (expected.IsBool())
                    out = expected.AsBool() ? 1.0 : 0.0;
                else
                    return false;
                return true;
            };

            auto equalsExpected = [&](JsonValue const& expected) -> bool
            {
                if (expected.IsString())
                    return value.kind == Value::Kind::Text && value.text == expected.AsString();

                double number = 0.0;
                return numberOf(expected, number) && value.kind == Value::Kind::Number &&
                    std::fabs(value.number - number) <= tolerance;
            };

            if (JsonValue const* expected = spec.Find("equals"))
            {
                if (!equalsExpected(*expected))
                {
                    why = "expected " + expected->Dump(false) + ", got " + value.ToString();
                    return false;
                }
            }

            if (JsonValue const* expected = spec.Find("not_equals"))
            {
                if (equalsExpected(*expected))
                {
                    why = "expected anything but " + expected->Dump(false);
                    return false;
                }
            }

            if (JsonValue const* bound = spec.Find("min"))
            {
                if (value.kind != Value::Kind::Number || value.number < bound->AsNumber() - tolerance)
                {
                    why = "expected at least " + bound->Dump(false) + ", got " + value.ToString();
                    return false;
                }
            }

            if (JsonValue const* bound = spec.Find("max"))
            {
                if (value.kind != Value::Kind::Number || value.number > bound->AsNumber() + tolerance)
                {
                    why = "expected at most " + bound->Dump(false) + ", got " + value.ToString();
                    return false;
                }
            }

            if (JsonValue const* needle = spec.Find("contains"))
            {
                if (value.kind != Value::Kind::Text || value.text.find(needle->AsString()) == std::string::npos)
                {
                    why = "expected text containing " + needle->Dump(false) + ", got " + value.ToString();
                    return false;
                }
            }

            if (JsonValue const* needle = spec.Find("not_contains"))
            {
                if (value.kind != Value::Kind::Text || value.text.find(needle->AsString()) != std::string::npos)
                {
                    why = "expected text without " + needle->Dump(false) + ", got " + value.ToString();
                    return false;
                }
            }

            return true;
        }

        // ------------------------------------------------------------------
        // Validation
        // ------------------------------------------------------------------

        struct ValidationContext
        {
            Config const& config;
            std::set<std::string> actors;
            std::set<std::string> spawns;
            std::set<std::string> vars;
            bool destructive = false;
            uint32 spawnCount = 0;
            uint8 logLevel = 0;                 // LogLevel the run will capture, 0: capture off
            std::set<std::string> found{};      // the names of "find"; they are in spawns too
        };

        bool CheckUnitRef(ValidationContext const& ctx, JsonValue const& step, char const* key, bool actorOnly,
            std::string& error)
        {
            JsonValue const* ref = step.Find(key);
            if (!ref)
                return true;

            if (!ref->IsString())
            {
                error = Acore::StringFormat("\"{}\" must be a string reference", key);
                return false;
            }

            std::string const& id = ref->AsString();
            if (ctx.actors.count(id) || (!actorOnly && ctx.spawns.count(id)))
                return true;
            if (!actorOnly)
                for (std::string_view suffix : { PET_REFERENCE, LURED_REFERENCE })
                    if (id.ends_with(suffix) && ctx.actors.count(id.substr(0, id.size() - suffix.size())))
                        return true;

            error = Acore::StringFormat("\"{}\": unknown {} '{}'{}", key, actorOnly ? "actor" : "reference", id,
                actorOnly ? "" : " (actors, \"<actor>.pet\", \"<actor>.lured\" and what an earlier step spawned)");
            return false;
        }

        bool CheckGameData(JsonValue const& step, std::string& error)
        {
            if (JsonValue const* spell = step.Find("spell"))
            {
                if (!spell->IsNumber() || !sSpellMgr->GetSpellInfo(uint32(spell->AsNumber())))
                {
                    error = "unknown spell " + spell->Dump(false);
                    return false;
                }
            }

            if (JsonValue const* item = step.Find("item"))
            {
                if (!item->IsNumber() || !sObjectMgr->GetItemTemplate(uint32(item->AsNumber())))
                {
                    error = "unknown item " + item->Dump(false);
                    return false;
                }
            }

            if (JsonValue const* quest = step.Find("quest"))
            {
                if (!quest->IsNumber() || !sObjectMgr->GetQuestTemplate(uint32(quest->AsNumber())))
                {
                    error = "unknown quest " + quest->Dump(false);
                    return false;
                }
            }

            if (JsonValue const* skill = step.Find("skill"))
            {
                if (!skill->IsNumber() || !sSkillLineStore.LookupEntry(uint32(skill->AsNumber())))
                {
                    error = "unknown skill " + skill->Dump(false);
                    return false;
                }
            }

            if (JsonValue const* slot = step.Find("slot"))
            {
                double const last = double(uint32(EQUIPMENT_SLOT_END));
                if (!slot->IsNumber() || slot->AsNumber() < 0.0 || slot->AsNumber() >= last)
                {
                    error = Acore::StringFormat("slot must be an equipment slot 0-{}", EQUIPMENT_SLOT_END - 1);
                    return false;
                }
            }

            return true;
        }

        bool ValidateMetricSpec(ValidationContext const& ctx, JsonValue const& spec, bool assertion, std::string& error)
        {
            std::string const metric = spec.GetString("metric");
            auto it = Metrics().find(metric);
            if (it == Metrics().end())
            {
                error = "unknown metric '" + metric + "'";
                return false;
            }

            if (*it->second && !spec.Has(it->second))
            {
                error = Acore::StringFormat("metric '{}' needs \"{}\"", metric, it->second);
                return false;
            }

            if (metric == "stat")
            {
                Stats stat = STAT_STRENGTH;
                if (!StatIndex(spec.GetString("stat"), stat))
                {
                    error = "\"stat\" must be strength, agility, stamina, intellect or spirit";
                    return false;
                }
            }

            if (metric == "upgrade_currency")
            {
                DarkChaos::ItemUpgradeApi::Currency currency = DarkChaos::ItemUpgradeApi::CURRENCY_NONE;
                if (!CurrencyIndex(spec.GetString("currency"), currency))
                {
                    error = "\"currency\" must be token, essence or sap";
                    return false;
                }
            }

            if (metric == "rating" || metric == "rating_pct")
            {
                CombatRating rating = CR_WEAPON_SKILL;
                if (!RatingIndex(spec.GetString("rating"), rating))
                {
                    error = "\"rating\" must be defense, dodge, parry, block, hit_melee, hit_ranged, hit_spell, "
                        "crit_melee, crit_ranged, crit_spell, resilience, haste_melee, haste_ranged, haste_spell, "
                        "expertise or armor_penetration";
                    return false;
                }
            }

            if (metric == "crit_pct" || (metric == "attack_power" && spec.Has("attack")))
            {
                uint8 attack = 0;
                if (!AttackIndex(spec.GetString("attack"), metric == "crit_pct", attack))
                {
                    error = metric == "crit_pct" ? "\"attack\" must be melee, ranged or spell" :
                        "\"attack\" must be melee or ranged";
                    return false;
                }
            }

            if (metric == "speed_rate")
            {
                UnitMoveType move = MOVE_RUN;
                if (!MoveIndex(spec.GetString("move"), move))
                {
                    error = "\"move\" must be walk, run, run_back, swim, swim_back, flight or flight_back";
                    return false;
                }
            }

            if (metric == "prof_week")
            {
                std::string const board = spec.GetString("board");
                if (board != "crafts" && board != "gathers" && board != "orders")
                {
                    error = "\"board\" must be crafts, gathers or orders";
                    return false;
                }
            }

            if (metric == "aura_amount")
            {
                JsonValue const* effect = spec.Find("effect");
                if (effect && (!effect->IsNumber() || effect->AsNumber() < 0.0 ||
                    effect->AsNumber() >= double(MAX_SPELL_EFFECTS)))
                {
                    error = Acore::StringFormat("\"effect\" must be an effect index 0-{}", MAX_SPELL_EFFECTS - 1);
                    return false;
                }
            }

            if (metric == "aura_count")
            {
                JsonValue const* spells = spec.Find("spells");
                if (!spells->IsArray() || spells->Items().empty())
                {
                    error = "\"spells\" must be a non-empty array of spell ids";
                    return false;
                }
                for (JsonValue const& spell : spells->Items())
                {
                    if (!spell.IsNumber() || !sSpellMgr->GetSpellInfo(uint32(spell.AsNumber())))
                    {
                        error = "unknown spell " + spell.Dump(false) + " in \"spells\"";
                        return false;
                    }
                }
            }

            if (metric == "log_count")
            {
                if (!ctx.logLevel)
                {
                    error = "log_count needs the run's log capture: DC.GameplayTest.LogCapture = 1 and a scenario "
                        "\"log_capture\" other than \"off\"";
                    return false;
                }

                uint8 severity = LOG_LEVEL_ERROR;
                if (JsonValue const* name = spec.Find("severity"))
                {
                    if (!name->IsString() || !ParseLogLevel(name->AsString(), severity))
                    {
                        error = "\"severity\" must be fatal, error, warn, info or debug";
                        return false;
                    }
                }

                if (severity > ctx.logLevel)
                {
                    error = Acore::StringFormat("\"severity\": this run captures '{}' lines and worse only; set the "
                        "scenario's \"log_capture\" to \"{}\"", LogLevelName(ctx.logLevel), LogLevelName(severity));
                    return false;
                }

                for (char const* key : { "category", "text" })
                {
                    JsonValue const* filter = spec.Find(key);
                    if (filter && (!filter->IsString() || filter->AsString().empty()))
                    {
                        error = Acore::StringFormat("\"{}\" must be a non-empty string", key);
                        return false;
                    }
                }

                if (!CheckUnitRef(ctx, spec, "mentions", true, error))
                    return false;
            }

            if (metric == "order_open" && !ctx.vars.count(spec.GetString("order")))
            {
                error = "\"order\" must name an order saved by an earlier order_post";
                return false;
            }

            if (metric == "has_title" && !sCharTitlesStore.LookupEntry(spec.GetUInt("title")))
            {
                error = "unknown title " + std::to_string(spec.GetUInt("title"));
                return false;
            }

            if (metric == "has_achievement" && !sAchievementStore.LookupEntry(spec.GetUInt("achievement")))
            {
                error = "unknown achievement " + std::to_string(spec.GetUInt("achievement"));
                return false;
            }

            if (!CheckUnitRef(ctx, spec, "unit", false, error) || !CheckUnitRef(ctx, spec, "target", false, error) ||
                !CheckUnitRef(ctx, spec, "caster", false, error) || !CheckGameData(spec, error))
                return false;

            for (char const* key : { "relative_to", "ratio_to" })
            {
                JsonValue const* saved = spec.Find(key);
                if (saved && (!saved->IsString() || !ctx.vars.count(saved->AsString())))
                {
                    error = Acore::StringFormat("\"{}\" must name a value saved by an earlier snapshot", key);
                    return false;
                }
            }

            if (!assertion)
                return true;

            static char const* const comparators[] =
            {
                "equals", "not_equals", "min", "max", "contains", "not_contains"
            };
            bool any = false;
            for (char const* key : comparators)
            {
                JsonValue const* value = spec.Find(key);
                if (!value)
                    continue;
                any = true;

                bool const textual = std::string_view(key).find("contains") != std::string_view::npos;
                bool const numeric = std::string_view(key) == "min" || std::string_view(key) == "max";
                if ((textual && !value->IsString()) || (numeric && !value->IsNumber()) ||
                    (!textual && !numeric && !value->IsNumber() && !value->IsString() && !value->IsBool()))
                {
                    error = Acore::StringFormat("\"{}\" has the wrong type", key);
                    return false;
                }
            }

            if (!any)
            {
                error = "an assertion needs equals, not_equals, min, max, contains or not_contains";
                return false;
            }

            return true;
        }

        bool ValidateStep(ValidationContext& ctx, JsonValue const& step, std::string& error)
        {
            if (!step.IsObject())
            {
                error = "a step must be an object";
                return false;
            }

            std::string const action = step.GetString("action");
            auto it = Actions().find(action);
            if (it == Actions().end())
            {
                error = "unknown action '" + action + "'";
                return false;
            }

            for (char const* key : it->second.required)
            {
                if (!step.Has(key))
                {
                    error = Acore::StringFormat("action '{}' needs \"{}\"", action, key);
                    return false;
                }
            }

            if (JsonValue const* timeout = step.Find("timeout_ms"))
            {
                if (!timeout->IsNumber() || timeout->AsNumber() < 0)
                {
                    error = "\"timeout_ms\" must be a non-negative number";
                    return false;
                }
            }

            if (!CheckUnitRef(ctx, step, "actor", true, error))
                return false;

            if (action == "assert" || action == "snapshot")
            {
                if (!ValidateMetricSpec(ctx, step, action == "assert", error))
                    return false;
                if (action == "snapshot")
                {
                    std::string const name = step.GetString("save_as");
                    if (!IsIdentifier(name))
                    {
                        error = "\"save_as\" must be a lower-case identifier";
                        return false;
                    }
                    ctx.vars.insert(name);
                }
                return true;
            }

            if (action == "wait")
            {
                JsonValue const* until = step.Find("until");
                if (!step.Has("ms") && !until)
                {
                    error = "wait needs \"ms\" or \"until\"";
                    return false;
                }
                if (until)
                {
                    if (!until->IsObject())
                    {
                        error = "\"until\" must be an assertion object";
                        return false;
                    }
                    if (!ValidateMetricSpec(ctx, *until, true, error))
                    {
                        error = "until: " + error;
                        return false;
                    }
                }
                return true;
            }

            if (!CheckUnitRef(ctx, step, "target", false, error) || !CheckUnitRef(ctx, step, "caster", false, error) ||
                !CheckGameData(step, error))
                return false;

            if (action == "teleport")
            {
                bool const coordinates = step.Has("map") && step.Has("x") && step.Has("y") && step.Has("z");
                if (!coordinates && !step.Has("to"))
                {
                    error = "teleport needs map/x/y/z or \"to\"";
                    return false;
                }
                if (!CheckUnitRef(ctx, step, "to", false, error))
                    return false;
                if (coordinates && !sMapStore.LookupEntry(step.GetUInt("map")))
                {
                    error = "unknown map " + std::to_string(step.GetUInt("map"));
                    return false;
                }
            }
            else if (action == "set_difficulty")
            {
                if (step.GetUInt("dungeon") >= MAX_DUNGEON_DIFFICULTY || step.GetUInt("raid") >= MAX_RAID_DIFFICULTY)
                {
                    error = "set_difficulty: \"dungeon\" must be 0-2 and \"raid\" 0-3";
                    return false;
                }
            }
            else if (action == "fight")
            {
                for (char const* key : { "entries", "stages" })
                {
                    JsonValue const* list = step.Find(key);
                    if (!list->IsArray() || list->Items().empty())
                    {
                        error = Acore::StringFormat("fight: \"{}\" must be a non-empty array of numbers", key);
                        return false;
                    }
                    for (JsonValue const& value : list->Items())
                    {
                        if (!value.IsNumber() || (std::string_view(key) == "entries" &&
                            !sObjectMgr->GetCreatureTemplate(uint32(value.AsNumber()))))
                        {
                            error = Acore::StringFormat("fight: bad value {} in \"{}\"", value.Dump(false), key);
                            return false;
                        }
                    }
                }
            }
            else if (action == "set_level")
            {
                uint32 const level = step.GetUInt("level");
                if (!level || level > sWorld->getIntConfig(CONFIG_MAX_PLAYER_LEVEL))
                {
                    error = Acore::StringFormat("level must be 1-{}", sWorld->getIntConfig(CONFIG_MAX_PLAYER_LEVEL));
                    return false;
                }
            }
            else if (action == "set_skill")
            {
                uint32 const value = step.GetUInt("value");
                uint32 const max = step.GetUInt("max", value);
                if (!value || max < value || max > 0xFFFF)
                {
                    error = "set_skill needs 1 <= value <= max <= 65535";
                    return false;
                }
            }
            else if (action == "spawn" || action == "spawn_object")
            {
                std::string const id = step.GetString("id");
                if (!IsIdentifier(id) || ctx.actors.count(id) || ctx.spawns.count(id))
                {
                    error = "\"id\" must be a new lower-case identifier, not used by an actor or another spawn";
                    return false;
                }

                if (step.GetBool("scale_stats", false) && (action != "spawn" || !step.GetUInt("level")))
                {
                    error = "\"scale_stats\" needs a creature spawn with \"level\"";
                    return false;
                }

                uint32 const entry = step.GetUInt("entry");
                bool const known = action == "spawn" ? sObjectMgr->GetCreatureTemplate(entry) != nullptr :
                    sObjectMgr->GetGameObjectTemplate(entry) != nullptr;
                if (!known)
                {
                    error = Acore::StringFormat("unknown {} entry {}", action == "spawn" ? "creature" : "gameobject",
                        entry);
                    return false;
                }

                if (++ctx.spawnCount > ctx.config.maxSpawns)
                {
                    error = Acore::StringFormat("more spawns than DC.GameplayTest.MaxSpawns ({})",
                        ctx.config.maxSpawns);
                    return false;
                }
                ctx.spawns.insert(id);
            }
            else if (action == "find")
            {
                std::string const id = step.GetString("id");
                if (!IsIdentifier(id) || ctx.actors.count(id) || (ctx.spawns.count(id) && !ctx.found.count(id)))
                {
                    error = "\"id\" must be a lower-case identifier, not used by an actor or a spawn";
                    return false;
                }

                bool const isObject = step.GetBool("object", false);
                uint32 const entry = step.GetUInt("entry");
                if (isObject ? !sObjectMgr->GetGameObjectTemplate(entry) : !sObjectMgr->GetCreatureTemplate(entry))
                {
                    error = Acore::StringFormat("unknown {} entry {}", isObject ? "gameobject" : "creature", entry);
                    return false;
                }
                ctx.spawns.insert(id);
                ctx.found.insert(id);
            }
            else if (action == "talk" && step.Has("choose") && step.GetString("choose").empty())
            {
                error = "\"choose\" must be words of the gossip option";
                return false;
            }
            else if (action == "pet_create" || action == "pet_stable_give")
            {
                uint32 const entry = step.GetUInt("entry");
                CreatureTemplate const* beast = sObjectMgr->GetCreatureTemplate(entry);
                if (!beast || !beast->IsTameable(true))
                {
                    error = Acore::StringFormat("creature entry {} does not exist or cannot be tamed", entry);
                    return false;
                }
            }
            else if (step.Has("stable") && (!step.GetUInt("stable") || step.GetUInt("stable") > MAX_PET_STABLES))
            {
                error = Acore::StringFormat("\"stable\" must be a stable slot, 1-{}", MAX_PET_STABLES);
                return false;
            }
            else if (action == "pet_set")
            {
                uint32 const size = step.GetUInt("size_pct", 100);
                if (size < 50 || size > 200)
                {
                    error = "\"size_pct\" must be 50-200";
                    return false;
                }
            }
            else if (action == "add_item" || action == "remove_item")
            {
                if (step.GetUInt("count", 1) == 0 || step.GetUInt("count", 1) > MAX_ITEM_COUNT)
                {
                    error = Acore::StringFormat("count must be 1-{}", MAX_ITEM_COUNT);
                    return false;
                }
            }
            else if (action == "item_upgrade")
            {
                if (!DarkChaos::ItemUpgradeApi::GetProvider())
                {
                    error = "item_upgrade needs the DC item upgrade scripts, which are not loaded";
                    return false;
                }
            }
            else if (action == "prestige")
            {
                if (!ctx.destructive)
                {
                    error = "prestige changes persistent progression; mark the scenario \"destructive\": true";
                    return false;
                }
            }
            else if (action == "set_health")
            {
                if (!step.Has("pct") && !step.Has("value"))
                {
                    error = "set_health needs \"pct\" or \"value\"";
                    return false;
                }
            }
            else if (action == "log")
            {
                if (JsonValue const* name = step.Find("severity"))
                {
                    uint8 severity = 0;
                    if (!name->IsString() || !ParseLogLevel(name->AsString(), severity) ||
                        severity == LOG_LEVEL_FATAL)
                    {
                        error = "\"severity\" must be error, warn, info or debug";
                        return false;
                    }
                }
            }
            else if (action == "skill_up")
            {
                uint32 const points = step.GetUInt("points", 1);
                if (!points || points > 100)
                {
                    error = "\"points\" must be 1-100";
                    return false;
                }
            }
            else if (action.rfind("order_", 0) == 0)
            {
                if (JsonValue const* expect = step.Find("expect"); expect && !expect->IsString())
                {
                    error = "\"expect\" must be a result code (\"ok\", \"reagents\", \"board\", ...)";
                    return false;
                }

                if (action == "order_post")
                {
                    if (JsonValue const* name = step.Find("save_as"))
                    {
                        if (!name->IsString() || !IsIdentifier(name->AsString()))
                        {
                            error = "\"save_as\" must be a lower-case identifier";
                            return false;
                        }
                        ctx.vars.insert(name->AsString());
                    }
                }
                else if (!ctx.vars.count(step.GetString("order")))
                {
                    error = "\"order\" must name an order saved by an earlier order_post";
                    return false;
                }
            }

            return true;
        }
    }

    bool ValidateScenario(JsonValue const& scenario, Config const& config, std::string& error)
    {
        if (!scenario.IsObject())
        {
            error = "the scenario must be a JSON object";
            return false;
        }

        if (scenario.GetUInt("schema") != SCENARIO_SCHEMA)
        {
            error = Acore::StringFormat("\"schema\" must be {}", SCENARIO_SCHEMA);
            return false;
        }

        if (scenario.GetString("name").empty())
        {
            error = "\"name\" is required";
            return false;
        }

        if (JsonValue const* location = scenario.Find("location"))
        {
            if (!location->IsObject() || !location->Has("map") || !location->Has("x") || !location->Has("y") ||
                !location->Has("z"))
            {
                error = "\"location\" needs map, x, y and z";
                return false;
            }
            if (!sMapStore.LookupEntry(location->GetUInt("map")))
            {
                error = "\"location\": unknown map " + std::to_string(location->GetUInt("map"));
                return false;
            }
        }

        if (JsonValue const* capture = scenario.Find("log_capture"))
        {
            uint8 level = 0;
            if (!capture->IsString() || (capture->AsString() != "off" && !ParseLogLevel(capture->AsString(), level)))
            {
                error = "\"log_capture\" must be off, fatal, error, warn, info or debug";
                return false;
            }
        }

        ValidationContext ctx{ config, {}, {}, {}, scenario.GetBool("destructive", false), 0,
            ScenarioLogLevel(scenario, config) };

        JsonValue const* actors = scenario.Find("actors");
        if (!actors || !actors->IsArray() || actors->Items().empty())
        {
            error = "\"actors\" must be a non-empty array";
            return false;
        }

        if (actors->Items().size() > config.maxActors)
        {
            error = Acore::StringFormat("more actors than DC.GameplayTest.MaxActors ({})", config.maxActors);
            return false;
        }

        std::set<std::string> names;
        for (JsonValue const& actor : actors->Items())
        {
            std::string const id = actor.GetString("id");
            std::string const name = actor.GetString("name");
            if (!IsIdentifier(id) || ctx.actors.count(id))
            {
                error = "every actor needs a unique lower-case \"id\"";
                return false;
            }
            if (name.empty() || !names.insert(name).second)
            {
                error = "actor " + id + ": every actor needs a unique character \"name\"";
                return false;
            }

            std::string const session = actor.GetString("session", "auto");
            if (session != "auto" && session != "headless" && session != "online")
            {
                error = "actor " + id + ": \"session\" must be auto, headless or online";
                return false;
            }

            if (JsonValue const* create = actor.Find("create"))
            {
                if (!create->IsObject() || !create->Has("race") || !create->Has("class"))
                {
                    error = "actor " + id + ": \"create\" needs race and class";
                    return false;
                }
            }

            if (uint32 const level = actor.GetUInt("level"))
            {
                if (level > sWorld->getIntConfig(CONFIG_MAX_PLAYER_LEVEL))
                {
                    error = "actor " + id + ": level above the server's MaxPlayerLevel";
                    return false;
                }
            }

            ctx.actors.insert(id);
        }

        JsonValue const* steps = scenario.Find("steps");
        if (!steps || !steps->IsArray() || steps->Items().empty() || steps->Items().size() > MAX_STEPS)
        {
            error = Acore::StringFormat("\"steps\" must be an array of 1-{} steps", MAX_STEPS);
            return false;
        }

        for (std::size_t i = 0; i < steps->Items().size(); ++i)
        {
            std::string stepError;
            if (!ValidateStep(ctx, steps->Items()[i], stepError))
            {
                error = Acore::StringFormat("step {} ({}): {}", i, steps->Items()[i].GetString("action", "?"),
                    stepError);
                return false;
            }
        }

        return true;
    }

    uint8 ScenarioLogLevel(JsonValue const& scenario, Config const& config)
    {
        if (!config.logCapture)
            return 0;

        uint8 level = LOG_LEVEL_ERROR;
        std::string const capture = scenario.GetString("log_capture", "error");
        if (capture == "off" || !ParseLogLevel(capture, level))
            return 0;
        return level;
    }

    namespace
    {
        // One override at a time: set and cleared around UpdateEntry within one world-thread call.
        std::atomic<Creature const*> sLevelOverrideCreature{nullptr};
        std::atomic<uint8> sLevelOverride{0};
    }

    void SetSpawnLevelOverride(Creature const* creature, uint8 level)
    {
        sLevelOverride = level;
        sLevelOverrideCreature = creature;
    }

    bool FindSpawnLevelOverride(Creature const* creature, uint8& level)
    {
        if (!creature || sLevelOverrideCreature.load() != creature)
            return false;
        level = sLevelOverride;
        return true;
    }

    // ------------------------------------------------------------------
    // Metrics
    // ------------------------------------------------------------------

    MetricResult Runner::EvaluateMetric(Run& run, JsonValue const& spec)
    {
        std::string const metric = spec.GetString("metric");
        std::string const unitRef = spec.GetString("unit", DefaultActorId(run));

        // About the server, not about a unit.
        if (metric == "log_count")
            return LogCountMetric(run, spec);

        // These two answer "no" for a unit that is gone instead of waiting for it.
        if (metric == "exists")
            return MetricOk(ResolveObject(run, unitRef) ? 1.0 : 0.0);
        if (metric == "creature_alive")
        {
            Unit* unit = ResolveUnit(run, unitRef);
            return MetricOk(unit && unit->IsAlive() ? 1.0 : 0.0);
        }

        WorldObject* object = ResolveObject(run, unitRef);
        if (!object)
            return MetricPending("'" + unitRef + "' is not in the world");

        if (metric == "phase_mask")
            return MetricOk(object->GetPhaseMask());
        if (metric == "map_id")
            return MetricOk(object->GetMapId());
        if (metric == "zone_id")
            return MetricOk(object->GetZoneId());
        if (metric == "distance")
        {
            WorldObject* other = ResolveObject(run, spec.GetString("target"));
            if (!other)
                return MetricPending("'" + spec.GetString("target") + "' is not in the world");
            if (other->GetMapId() != object->GetMapId() || other->GetInstanceId() != object->GetInstanceId())
                return MetricPending("the two objects are on different maps");
            return MetricOk(object->GetExactDist(other));
        }

        Map* map = object->GetMap();
        if (metric == "mplus_active")
            return MetricOk(sMythicRuns->IsMythicPlusActive(map) ? 1.0 : 0.0);
        if (metric == "mplus_keystone_level")
            return MetricOk(sMythicRuns->GetKeystoneLevel(map));
        if (metric == "mplus_run_deaths")
        {
            // Read within this call only: the state belongs to the run manager.
            MythicPlusRunManager::InstanceState const* state = sMythicRuns->GetRunState(map);
            return MetricOk(state ? double(state->deaths) : -1.0);
        }
        if (metric == "battle_res_charges")
        {
            uint32 remaining = 0;
            uint32 total = 0;
            if (!DC::DungeonQoL::GetBattleResCharges(map, remaining, total))
                return MetricOk(-1.0, "no battle resurrection limit applies here");
            return MetricOk(remaining, Acore::StringFormat("{} of {} left", remaining, total));
        }

        Unit* unit = object->ToUnit();
        if (!unit)
            return MetricError("metric '" + metric + "' needs a unit, '" + unitRef + "' is a gameobject");

        if (metric == "health")
            return MetricOk(unit->GetHealth());
        if (metric == "max_health")
            return MetricOk(unit->GetMaxHealth());
        if (metric == "health_pct")
            return MetricOk(unit->GetHealthPct());
        if (metric == "level")
            return MetricOk(unit->GetLevel());
        if (metric == "stand_state")
            return MetricOk(unit->getStandState());
        if (metric == "alive")
            return MetricOk(unit->IsAlive() ? 1.0 : 0.0);
        if (metric == "in_combat")
            return MetricOk(unit->IsInCombat() ? 1.0 : 0.0);
        if (metric == "display_id")
            return MetricOk(unit->GetDisplayId());
        if (metric == "native_display_id")
            return MetricOk(unit->GetNativeDisplayId());
        if (metric == "power" || metric == "max_power")
        {
            Powers power = POWER_MANA;
            if (!PowerIndex(spec, unit, power))
                return MetricError("\"power\" must be mana, rage, focus, energy, happiness, runes, runic_power or 0-6");
            return MetricOk(metric == "power" ? unit->GetPower(power) : unit->GetMaxPower(power));
        }
        if (metric == "stat")
        {
            Stats stat = STAT_STRENGTH;
            if (!StatIndex(spec.GetString("stat"), stat))
                return MetricError("unknown stat");
            return MetricOk(unit->GetStat(stat));
        }
        if (metric == "attack_power")
        {
            uint8 attack = 0;
            if (spec.Has("attack") && !AttackIndex(spec.GetString("attack"), false, attack))
                return MetricError("\"attack\" must be melee or ranged");
            return MetricOk(unit->GetTotalAttackPowerValue(attack ? RANGED_ATTACK : BASE_ATTACK));
        }
        if (metric == "armor")
            return MetricOk(unit->GetArmor());

        // What a unit really hits with and takes. For a pet these are the only places where its passives can be seen.
        if (metric == "scale")
            return MetricOk(unit->GetObjectScale());
        if (metric == "weapon_damage")
            return MetricOk((unit->GetFloatValue(UNIT_FIELD_MINDAMAGE) + unit->GetFloatValue(UNIT_FIELD_MAXDAMAGE)) / 2);
        if (metric == "attack_time_ms")
            return MetricOk(unit->GetFloatValue(UNIT_FIELD_BASEATTACKTIME));
        if (metric == "cast_speed")
            return MetricOk(unit->GetFloatValue(UNIT_MOD_CAST_SPEED));
        if (metric == "melee_crit_pct")
            return MetricOk(unit->GetUnitCriticalChance(BASE_ATTACK, unit));
        if (metric == "damage_taken_pct")
        {
            uint32 const school = spec.GetUInt("school");
            if (school >= MAX_SPELL_SCHOOL)
                return MetricError("\"school\" must be 0-6");
            return MetricOk(100.0 *
                unit->GetTotalAuraMultiplierByMiscMask(SPELL_AURA_MOD_DAMAGE_PERCENT_TAKEN, 1 << school));
        }

        // What talents and items make of "base" for a spell of this unit ("op" is a SpellModOp)
        if (metric == "spell_mod")
        {
            uint32 const op = spec.GetUInt("op");
            if (op >= MAX_SPELLMOD)
                return MetricError("\"op\" must be a spell modifier");
            float value = float(spec.GetNumber("base"));
            if (Player* modOwner = unit->GetSpellModOwner())
                modOwner->ApplySpellMod(spec.GetUInt("spell"), SpellModOp(op), value);
            return MetricOk(value);
        }

        // What only the owner reads in the chat, for all players together
        if (metric == "pet_lines")
            return MetricOk(DCPets::GetLineCount(DCPets::PetMood(spec.GetUInt("mood"))));

        if (metric == "pet_nature" || metric == "pet_quirk" || metric == "pet_quirk2" || metric == "pet_size_pct" ||
            metric == "pet_variant")
        {
            Pet const* pet = unit->ToPet();
            if (!pet)
                return MetricError("metric '" + metric + "' needs a pet: \"<actor>.pet\"");
            DarkChaos::PetTraits const* traits = DarkChaos::GetPetTraits(pet);
            DarkChaos::PetTraits const known = traits ? *traits : DarkChaos::PetTraits{};
            uint8 const value = metric == "pet_nature" ? known.Nature : metric == "pet_quirk" ? known.Quirk1 :
                metric == "pet_quirk2" ? known.Quirk2 : metric == "pet_size_pct" ? known.SizePct : known.Variant;
            return MetricOk(value, DCPets::DescribeTraits(known.Nature, known.Quirk1, known.Quirk2, false));
        }

        if (metric == "pet_food")
        {
            Pet const* pet = unit->ToPet();
            return pet ? MetricOk(DCPets::GetFood(pet)) :
                MetricError("metric 'pet_food' needs a pet: \"<actor>.pet\"");
        }

        if (metric == "pet_talent_points" || metric == "pet_talents_spent" || metric == "pet_named" ||
            metric == "pet_bond_level")
        {
            Pet* pet = unit->ToPet();
            if (!pet)
                return MetricError("metric '" + metric + "' needs a pet: \"<actor>.pet\"");
            if (metric == "pet_talent_points")
                return MetricOk(pet->GetMaxTalentPointsForLevel(pet->GetLevel()));
            if (metric == "pet_talents_spent")
                return MetricOk(pet->m_usedTalentCount);
            if (metric == "pet_named")
                return MetricOk(pet->GetName() == spec.GetString("name") ? 1 : 0, pet->GetName());
            DarkChaos::PetTraits const* traits = DarkChaos::GetPetTraits(pet);
            return MetricOk(traits ? traits->BondLevel : 0, DCPets::GetNameWithTitle(pet));
        }

        if (metric == "pet_stance")
        {
            Pet const* pet = unit->ToPet();
            if (!pet)
                return MetricError("metric 'pet_stance' needs a pet: \"<actor>.pet\"");
            return MetricOk(uint32(pet->GetReactState()));
        }

        if (metric == "pet_autocast")
        {
            Pet const* pet = unit->ToPet();
            if (!pet)
                return MetricError("metric 'pet_autocast' needs a pet: \"<actor>.pet\"");
            return MetricOk(HasAutocast(pet, spec.GetUInt("spell")) ? 1.0 : 0.0);
        }

        // In memory; the table gets them when the character is saved
        if (metric == "pet_bond" || metric == "pet_kills")
        {
            Pet* pet = unit->ToPet();
            Player* owner = pet ? pet->GetOwner() : nullptr;
            DarkChaos::PetIdentity const* identity = owner ?
                DarkChaos::GetPetIdentity(owner, pet->GetCharmInfo()->GetPetNumber(), pet->GetEntry()) : nullptr;
            if (!identity)
                return MetricError("metric '" + metric + "' needs the pet of a player: \"<actor>.pet\"");
            return MetricOk(metric == "pet_bond" ? identity->Bond : identity->Kills);
        }

        if (metric == "threat")
        {
            Unit* other = ResolveUnit(run, spec.GetString("target"));
            if (!other)
                return MetricPending("'" + spec.GetString("target") + "' is not in the world");
            if (!unit->GetThreatMgr().CanHaveThreatList())
                return MetricError("'" + unitRef + "' keeps no threat list");
            return MetricOk(unit->GetThreatMgr().GetThreat(other));
        }
        if (metric == "speed_rate")
        {
            UnitMoveType move = MOVE_RUN;
            if (!MoveIndex(spec.GetString("move"), move))
                return MetricError("unknown move type");
            return MetricOk(unit->GetSpeedRate(move));
        }
        if (metric.rfind("aura", 0) == 0)
        {
            ObjectGuid casterGuid;
            if (spec.Has("caster"))
            {
                Unit* caster = ResolveUnit(run, spec.GetString("caster"));
                if (!caster)
                    return MetricPending("caster '" + spec.GetString("caster") + "' is not in the world");
                casterGuid = caster->GetGUID();
            }

            // How many of the listed auras the unit has (one card of a Darkmoon deck, one buff of a set).
            if (metric == "aura_count")
            {
                uint32 count = 0;
                for (JsonValue const& spell : spec.Find("spells")->Items())
                    if (unit->GetAura(uint32(spell.AsNumber()), casterGuid))
                        ++count;
                return MetricOk(count);
            }

            Aura const* aura = unit->GetAura(spec.GetUInt("spell"), casterGuid);
            // The effect's amount now (a stat buff's points, a shield's absorb left); 0 without the aura or effect.
            if (metric == "aura_amount")
            {
                AuraEffect const* effect = aura ? aura->GetEffect(uint8(spec.GetUInt("effect", 0))) : nullptr;
                return MetricOk(effect ? effect->GetAmount() : 0);
            }
            if (metric == "aura")
                return MetricOk(aura ? 1.0 : 0.0);
            if (metric == "aura_stacks")
                return MetricOk(aura ? aura->GetStackAmount() : 0);
            if (metric == "aura_charges")
                return MetricOk(aura ? aura->GetCharges() : 0);
            return MetricOk(aura ? aura->GetDuration() : 0);
        }

        // A player's spellbook or what a pet has learned
        if (metric == "knows_spell")
            return MetricOk(unit->HasSpell(spec.GetUInt("spell")) ? 1.0 : 0.0);

        // What is left of the spell's own or category cooldown, in ms (0 when it is ready). For a pet the proof that it
        // cast the spell.
        if (metric == "spell_cooldown_ms")
            return MetricOk(unit->GetSpellHistory()->GetRemainingCooldown(spec.GetUInt("spell")));

        Player* player = unit->ToPlayer();
        if (!player)
            return MetricError("metric '" + metric + "' needs a player actor, '" + unitRef + "' is a creature");

        if (metric == "skill")
            return MetricOk(player->GetPureSkillValue(spec.GetUInt("skill")));
        if (metric == "skill_max")
            return MetricOk(player->GetPureMaxSkillValue(spec.GetUInt("skill")));
        if (metric == "item_count")
            return MetricOk(player->GetItemCount(spec.GetUInt("item"), spec.GetBool("bank", false)));
        if (metric == "equipped_item")
        {
            Item* item = player->GetItemByPos(INVENTORY_SLOT_BAG_0, uint8(spec.GetUInt("slot")));
            return MetricOk(item ? item->GetEntry() : 0);
        }
        if (metric == "quest_status")
            return MetricOk(uint32(player->GetQuestStatus(spec.GetUInt("quest"))));
        if (metric == "quest_rewarded")
            return MetricOk(player->GetQuestRewardStatus(spec.GetUInt("quest")) ? 1.0 : 0.0);
        if (metric == "quest_available")
        {
            Quest const* quest = sObjectMgr->GetQuestTemplate(spec.GetUInt("quest"));
            return MetricOk(quest && player->CanTakeQuest(quest, false) ? 1.0 : 0.0);
        }
        if (metric == "has_achievement")
            return MetricOk(player->HasAchieved(spec.GetUInt("achievement")) ? 1.0 : 0.0);
        if (metric == "money")
            return MetricOk(player->GetMoney());
        if (metric == "xp")
            return MetricOk(player->GetUInt32Value(PLAYER_XP));
        if (metric == "rest_bonus")
            return MetricOk(player->GetRestBonus());
        if (metric == "resurrect_requested")
            return MetricOk(player->isResurrectRequested() ? 1.0 : 0.0);

        if (metric == "has_title")
        {
            CharTitlesEntry const* title = sCharTitlesStore.LookupEntry(spec.GetUInt("title"));
            return MetricOk(title && player->HasTitle(title) ? 1.0 : 0.0);
        }

        // The letters in the mailbox now (a letter to an online player is there at once): how many, and the items
        // (stack counts) and money they carry.
        if (metric == "pets_stabled" || metric == "pets_dismissed")
        {
            PetStable const* stable = player->GetPetStable();
            if (!stable)
                return MetricOk(0);
            return MetricOk(metric == "pets_stabled" ? stable->GetStabledPetCount() : stable->UnslottedPets.size());
        }

        // Of the pets in the stable
        if (metric == "pets_without_traits")
        {
            PetStable const* stable = player->GetPetStable();
            if (!stable)
                return MetricOk(0);
            return MetricOk(std::count_if(stable->StabledPets.begin(), stable->StabledPets.end(),
                [player](Optional<PetStable::PetInfo> const& pet)
                {
                    DarkChaos::PetIdentity const* identity = pet ? DarkChaos::GetPetIdentity(player, *pet) : nullptr;
                    return pet && (!identity || !identity->Nature || !identity->Quirk1 || !identity->SizePct ||
                        !identity->FavouriteFood);
                }));
        }

        // What the database has. Writes are asynchronous, so ask with "within_ms".
        if (metric == "pet_rows")
        {
            QueryResult result = CharacterDatabase.Query("SELECT COUNT(*) FROM character_pet WHERE owner = {}",
                player->GetGUID().GetCounter());
            return MetricOk(result ? double(result->Fetch()[0].Get<uint64>()) : 0.0);
        }

        if (metric == "pet_identity_rows")
        {
            QueryResult result = CharacterDatabase.Query("SELECT COUNT(*) FROM dc_pet_identity WHERE owner = {}",
                player->GetGUID().GetCounter());
            return MetricOk(result ? double(result->Fetch()[0].Get<uint64>()) : 0.0);
        }

        if (metric == "mail_count" || metric == "mail_items" || metric == "mail_money")
        {
            uint32 const wanted = spec.GetUInt("item", 0);
            uint64 total = 0;
            for (Mail const* mail : player->GetMails())
            {
                if (mail->state == MAIL_STATE_DELETED)
                    continue;

                if (metric == "mail_count")
                    ++total;
                else if (metric == "mail_money")
                    total += mail->money;
                else
                {
                    for (MailItemInfo const& info : mail->items)
                    {
                        if (info.item_template != wanted)
                            continue;

                        Item const* item = player->GetMItem(info.item_guid);
                        total += item ? item->GetCount() : 1;
                    }
                }
            }
            return MetricOk(double(total));
        }

        if (metric == "orders_open")
            return MetricOk(DCProfessionOrdersTest::OpenOrders(player->GetGUID().GetCounter()));
        if (metric == "order_open")
        {
            auto const saved = run.vars.find(spec.GetString("order"));
            if (saved == run.vars.end())
                return MetricError("no order saved as '" + spec.GetString("order") + "'");
            return MetricOk(DCProfessionOrdersTest::IsOrderOpen(uint32(saved->second.number)) ? 1.0 : 0.0);
        }
        if (metric == "masterworks")
            return MetricOk(DCProfessionsTest::MasterworkCount(player));
        if (metric == "prof_week")
        {
            DCProfessionsTest::WeekCounts const counts = DCProfessionsTest::WeeklyCounts(player);
            std::string const board = spec.GetString("board");
            return MetricOk(board == "crafts" ? counts.crafts : board == "gathers" ? counts.gathers : counts.orders);
        }

        // What the character sheet shows: rating points, their percent at the player's level
        // (gtCombatRatings x gtOCTClassCombatRatingScalar), total crit chance, spell power.
        if (metric == "rating" || metric == "rating_pct")
        {
            CombatRating rating = CR_WEAPON_SKILL;
            if (!RatingIndex(spec.GetString("rating"), rating))
                return MetricError("unknown rating");
            if (metric == "rating_pct")
                return MetricOk(player->GetRatingBonusValue(rating));
            return MetricOk(player->GetUInt32Value(static_cast<uint16>(PLAYER_FIELD_COMBAT_RATING_1) + rating));
        }
        if (metric == "crit_pct")
        {
            uint8 attack = 0;
            if (!AttackIndex(spec.GetString("attack"), true, attack))
                return MetricError("\"attack\" must be melee, ranged or spell");
            if (attack == 0)
                return MetricOk(player->GetFloatValue(PLAYER_CRIT_PERCENTAGE));
            if (attack == 1)
                return MetricOk(player->GetFloatValue(PLAYER_RANGED_CRIT_PERCENTAGE));

            // Schools holy to arcane, the lowest one, as the character sheet does.
            float lowest = 0.0f;
            for (uint8 school = SPELL_SCHOOL_HOLY; school < MAX_SPELL_SCHOOL; ++school)
            {
                float const crit = player->GetFloatValue(static_cast<uint16>(PLAYER_SPELL_CRIT_PERCENTAGE1) + school);
                lowest = school == SPELL_SCHOOL_HOLY ? crit : std::min(lowest, crit);
            }
            return MetricOk(lowest);
        }
        if (metric == "spell_power")
        {
            int32 lowest = 0;
            for (uint8 school = SPELL_SCHOOL_HOLY; school < MAX_SPELL_SCHOOL; ++school)
            {
                int32 const power =
                    int32(player->GetUInt32Value(static_cast<uint16>(PLAYER_FIELD_MOD_DAMAGE_DONE_POS) + school)) -
                    int32(player->GetUInt32Value(static_cast<uint16>(PLAYER_FIELD_MOD_DAMAGE_DONE_NEG) + school));
                lowest = school == SPELL_SCHOOL_HOLY ? power : std::min(lowest, power);
            }
            return MetricOk(lowest);
        }

        if (metric == "mplus_can_activate" || metric == "mplus_activation_error")
        {
            GameObject* font = ResolveGameObject(run, spec.GetString("target"));
            if (!font)
                return MetricPending("font '" + spec.GetString("target") + "' is not in the world");

            KeystoneDescriptor descriptor;
            std::string refusal;
            bool const allowed = sMythicRuns->CanActivateKeystone(player, font, descriptor, refusal,
                uint8(spec.GetUInt("forced_level", 0)));
            if (metric == "mplus_activation_error")
                return MetricText(refusal);
            return MetricOk(allowed ? 1.0 : 0.0, refusal);
        }

        if (metric == "prestige_level")
            return MetricOk(PrestigeAPI::GetPrestigeLevel(player));
        if (metric == "prestige_refusal")
            return MetricText(PrestigeAPI::GetPrestigeRefusal(player));
        if (metric == "prestige_restart_level")
            return MetricOk(PrestigeAPI::GetRestartLevel(player));

        if (metric == "item_upgrade_level" || metric == "upgrade_currency")
        {
            DarkChaos::ItemUpgradeApi::Provider* provider = DarkChaos::ItemUpgradeApi::GetProvider();
            if (!provider)
                return MetricError("the DC item upgrade scripts are not loaded");

            if (metric == "upgrade_currency")
            {
                DarkChaos::ItemUpgradeApi::Currency currency = DarkChaos::ItemUpgradeApi::CURRENCY_NONE;
                if (!CurrencyIndex(spec.GetString("currency"), currency))
                    return MetricError("unknown currency");
                return MetricOk(provider->GetCurrencyAmount(player, currency));
            }

            DarkChaos::ItemUpgradeApi::SlotUpgradeInfo info;
            if (!provider->DescribeEquippedSlot(player, uint8(spec.GetUInt("slot")), info))
                return MetricError(Acore::StringFormat("slot {} holds nothing the upgrade system handles",
                    spec.GetUInt("slot")));

            if (!info.stateKnown)
            {
                // The provider never blocks on the database: warm the cache, ask again.
                if (run.NowMs() >= run.scratch.nextAttemptMs)
                {
                    provider->WarmItemStates(player, { info.itemGuid });
                    run.scratch.nextAttemptMs = run.NowMs() + 1000;
                }
                return MetricPending("the item's upgrade state is loading");
            }

            return MetricOk(info.level, Acore::StringFormat("tier {}, max {}, next cost {}", info.tier,
                info.tierMaxLevel, info.nextCost));
        }

        return MetricError("unknown metric '" + metric + "'");
    }

    // Server log lines captured since the run started that pass the filters. The observer sees a line the moment
    // it is logged, on the logging thread; a line a database or map worker writes later arrives later, so an
    // "equals 0" check belongs after a wait, and a "this was logged" check takes within_ms.
    MetricResult Runner::LogCountMetric(Run& run, JsonValue const& spec)
    {
        if (!run.logLevel)
            return MetricError("log_count needs the run's log capture, which is off");

        uint8 severity = LOG_LEVEL_ERROR;
        if (!ParseLogLevel(spec.GetString("severity", "error"), severity) || severity > run.logLevel)
            return MetricError("\"severity\" is not one the run captures");

        std::string mention;
        if (JsonValue const* ref = spec.Find("mentions"))
        {
            ActorState const* actor = ref->IsString() ? FindActor(run, ref->AsString()) : nullptr;
            if (!actor)
                return MetricError("\"mentions\" must name an actor");
            mention = actor->name;
        }

        std::string const category = spec.GetString("category");
        std::string const text = spec.GetString("text");
        LogCapture::Tally const tally = LogCapture::Instance().Count(severity, category, text, mention);
        return MetricOk(tally.matched, tally.dropped ? Acore::StringFormat("{} line(s) past the capture limit were "
            "not kept and are not counted", tally.dropped) : std::string());
    }

    Outcome Runner::EvaluateAssertion(Run& run, JsonValue const& spec, StepRecord& record, bool lastChance)
    {
        MetricResult const result = EvaluateMetric(run, spec);
        record.values.Set("metric", spec.GetString("metric"));
        if (result.status == Eval::Error)
            return StepError(record, result.detail);

        if (result.status == Eval::Pending)
        {
            if (!lastChance || run.NowMs() < run.scratch.startMs + PENDING_GRACE_MS)
                return Outcome::Running;
            return StepFail(record, "not available: " + result.detail);
        }

        Value value = result.value;
        if (!result.detail.empty())
            record.values.Set("detail", result.detail);

        std::string baselineError;
        if (!ApplyBaselines(run, spec, value, record, baselineError))
            return StepError(record, baselineError);

        record.values.Set("value", value.ToJson());

        std::string why;
        if (Compare(value, spec, why))
        {
            record.message.clear();
            return Outcome::Pass;
        }

        record.message = why;
        return lastChance ? Outcome::Fail : Outcome::Running;
    }

    // ------------------------------------------------------------------
    // Dispatch
    // ------------------------------------------------------------------

    Outcome Runner::ExecuteStep(Run& run, JsonValue const& step, StepRecord& record)
    {
        std::string const& action = record.action;

        if (!run.scratch.deadlineMs)
        {
            uint32 timeout = DEFAULT_STEP_TIMEOUT_MS;
            if (action == "teleport" || action == "prestige")
                timeout = TELEPORT_TIMEOUT_MS;
            else if (action == "item_upgrade" || action == "pet_call" || action == "pet_stable_take" ||
                action == "pet_call_favourite")
                timeout = 10000;
            else if (action == "fight")
                timeout = FIGHT_FIND_MS + uint32(step.Find("stages")->Items().size() + 1) *
                    (step.GetUInt("stage_ms", FIGHT_STAGE_MS) + FIGHT_CLOSED_MS);
            else if (action == "wait")
                timeout = step.Has("until") ? UNTIL_TIMEOUT_MS : step.GetUInt("ms") + 2000;
            else if (action == "assert")
                timeout = std::max(step.GetUInt("within_ms"), PENDING_GRACE_MS) + 1000;

            timeout = step.GetUInt("timeout_ms", timeout);
            run.scratch.deadlineMs = run.scratch.startMs + std::max<uint32>(timeout, 1);
        }

        if (action == "assert")
        {
            bool const lastChance = run.NowMs() >= run.scratch.startMs + step.GetUInt("within_ms", 0);
            return EvaluateAssertion(run, step, record, lastChance);
        }
        if (action == "snapshot")
            return StepSnapshot(run, step, record);
        if (action == "wait")
            return StepWait(run, step, record);
        if (action == "log")
        {
            // A marker: written to its own category at the step's severity, so the run's log capture keeps it
            // (when it captures that severity) and it shows between the server's own lines in the report.
            record.message = step.GetString("message");
            uint8 severity = LOG_LEVEL_INFO;
            ParseLogLevel(step.GetString("severity", "info"), severity);
            std::string const line = Acore::StringFormat("GameplayTest: run {} log: {}", run.runId, record.message);
            switch (severity)
            {
                case LOG_LEVEL_ERROR:
                    LOG_ERROR(LOG_MARK_CATEGORY, "{}", line);
                    break;
                case LOG_LEVEL_WARN:
                    LOG_WARN(LOG_MARK_CATEGORY, "{}", line);
                    break;
                case LOG_LEVEL_DEBUG:
                    LOG_DEBUG(LOG_MARK_CATEGORY, "{}", line);
                    break;
                default:
                    LOG_INFO(LOG_MARK_CATEGORY, "{}", line);
                    break;
            }
            return Outcome::Pass;
        }
        if (action == "teleport")
            return StepTeleport(run, step, record);
        if (action == "world_phase")
            return StepWorldPhase(run, step, record);
        if (action == "set_difficulty")
            return StepSetDifficulty(run, step, record);
        if (action == "clear_instances")
            return StepClearInstances(run, step, record);
        if (action == "fight")
            return StepFight(run, step, record);
        if (action == "set_level")
            return StepSetLevel(run, step, record);
        if (action == "set_skill")
            return StepSetSkill(run, step, record);
        if (action == "learn" || action == "unlearn")
            return StepLearn(run, step, record, action == "learn");
        if (action == "add_item")
            return StepAddItem(run, step, record);
        if (action == "remove_item")
            return StepRemoveItem(run, step, record);
        if (action == "equip")
            return StepEquip(run, step, record);
        if (action == "unequip")
            return StepUnequip(run, step, record);
        if (action == "set_rest_bonus")
            return StepSetRestBonus(run, step, record);
        if (action == "set_xp_gain")
            return StepSetXpGain(run, step, record);
        if (action == "cast")
            return StepCast(run, step, record);
        if (action == "add_aura")
            return StepAddAura(run, step, record);
        if (action == "remove_aura")
            return StepRemoveAura(run, step, record);
        if (action == "spawn" || action == "spawn_object")
            return StepSpawn(run, step, record, action == "spawn_object");
        if (action == "find")
            return StepFind(run, step, record);
        if (action == "despawn")
            return StepDespawn(run, step, record);
        if (action == "kill")
            return StepKill(run, step, record);
        if (action == "talk")
            return StepTalk(run, step, record);
        if (action == "use_object")
            return StepUseObject(run, step, record);
        if (action == "revive")
            return StepRevive(run, step, record);
        if (action == "accept_resurrect")
            return StepAcceptResurrect(run, step, record);
        if (action == "set_health")
            return StepSetHealth(run, step, record);
        if (action == "set_power")
            return StepSetPower(run, step, record);
        if (action == "set_money")
            return StepSetMoney(run, step, record);
        if (action.rfind("quest_", 0) == 0)
            return StepQuest(run, step, record, action);
        if (action == "item_upgrade")
            return StepItemUpgrade(run, step, record);
        if (action == "prestige")
            return StepPrestige(run, step, record);
        if (action == "skill_up")
            return StepSkillUp(run, step, record);
        if (action.rfind("order_", 0) == 0)
            return StepOrder(run, step, record, action);
        if (action == "force_masterwork")
            return StepForceMasterwork(run, step, record);
        if (action == "force_kit")
            return StepForceKit(run, step, record);
        if (action == "clear_mail")
            return StepClearMail(run, step, record);
        if (action == "reset_achievements")
            return StepResetAchievements(run, step, record);
        if (action == "pet_create")
            return StepPetCreate(run, step, record);
        if (action == "pet_tame")
            return StepPetTame(run, step, record);
        if (action == "pet_dismiss")
            return StepPetDismiss(run, step, record);
        if (action == "pet_call")
            return StepPetCall(run, step, record);
        if (action == "pet_attack")
            return StepPetAttack(run, step, record);
        if (action.rfind("pet_stable_", 0) == 0 || action == "pet_favourite" || action == "pet_call_favourite")
            return StepPetStable(run, step, record);
        if (action == "pet_set" || action == "pet_reroll" || action == "pet_as_bot" || action == "pet_move_to" ||
            action == "pet_set_name" || action == "pet_set_glow" || action == "pet_spend_talents" ||
            action == "pet_learn_talent")
            return StepPetTraits(run, step, record);
        if (action == "pet_autocast")
            return StepPetAutocast(run, step, record);
        if (action == "pet_feed")
            return StepPetFeed(run, step, record);
        if (action == "board_ship" || action == "leave_ship")
            return StepShip(run, step, record);

        return StepError(record, "unknown action '" + action + "'");
    }

    // ------------------------------------------------------------------
    // Steps
    // ------------------------------------------------------------------

    Outcome Runner::StepSnapshot(Run& run, JsonValue const& step, StepRecord& record)
    {
        MetricResult const result = EvaluateMetric(run, step);
        record.values.Set("metric", step.GetString("metric"));
        if (result.status == Eval::Error)
            return StepError(record, result.detail);
        if (result.status == Eval::Pending)
            return Outcome::Running;

        // relative_to / ratio_to save the difference or quotient, e.g. the XP one kill gave.
        Value value = result.value;
        std::string baselineError;
        if (!ApplyBaselines(run, step, value, record, baselineError))
            return StepError(record, baselineError);

        run.vars[step.GetString("save_as")] = value;
        record.values.Set("value", value.ToJson());
        if (!result.detail.empty())
            record.values.Set("detail", result.detail);
        return Outcome::Pass;
    }

    // relative_to subtracts a saved value, then ratio_to divides by one: (value - a) / b when both are given.
    bool Runner::ApplyBaselines(Run& run, JsonValue const& spec, Value& value, StepRecord& record, std::string& error)
    {
        double const absolute = value.number;
        bool changed = false;
        for (char const* key : { "relative_to", "ratio_to" })
        {
            JsonValue const* name = spec.Find(key);
            if (!name)
                continue;

            auto it = run.vars.find(name->AsString());
            if (it == run.vars.end())
            {
                error = "snapshot '" + name->AsString() + "' was never saved";
                return false;
            }
            if (it->second.kind != Value::Kind::Number || value.kind != Value::Kind::Number)
            {
                error = std::string(key) + " only works with numeric metrics";
                return false;
            }

            bool const ratio = std::string_view(key) == "ratio_to";
            if (ratio && it->second.number == 0.0)
            {
                error = "snapshot '" + name->AsString() + "' is 0, no ratio to it";
                return false;
            }

            record.values.Set(ratio ? "ratio_baseline" : "baseline", it->second.number);
            value.number = ratio ? value.number / it->second.number : value.number - it->second.number;
            changed = true;
        }

        if (changed)
            record.values.Set("absolute", absolute);
        return true;
    }

    // PLAYER_FLAGS_NO_XP_GAIN off (enabled) or on, as the Experience Eliminator does. Cleanup puts it back.
    Outcome Runner::StepSetXpGain(Run& run, JsonValue const& step, StepRecord& record)
    {
        Player* player = ResolvePlayer(run, step.GetString("actor", DefaultActorId(run)));
        if (!player)
            return StepError(record, "actor is not in the world");

        record.values.Set("no_xp_gain_before", player->HasPlayerFlag(PLAYER_FLAGS_NO_XP_GAIN));
        if (step.GetBool("enabled", true))
            player->RemovePlayerFlag(PLAYER_FLAGS_NO_XP_GAIN);
        else
            player->SetPlayerFlag(PLAYER_FLAGS_NO_XP_GAIN);
        record.values.Set("no_xp_gain_after", player->HasPlayerFlag(PLAYER_FLAGS_NO_XP_GAIN));
        return Outcome::Pass;
    }

    // The rested XP pool (Player::_restBonus): 0 makes kill XP plain. Cleanup puts the old pool back.
    Outcome Runner::StepSetRestBonus(Run& run, JsonValue const& step, StepRecord& record)
    {
        std::string const actorId = step.GetString("actor", DefaultActorId(run));
        Player* player = ResolvePlayer(run, actorId);
        ActorState* actor = FindActor(run, actorId);
        if (!player || !actor)
            return StepError(record, "actor is not in the world");

        record.values.Set("before", player->GetRestBonus());
        player->SetRestBonus(float(std::max(0.0, step.GetNumber("value"))));
        actor->restBonusTouched = true;
        record.values.Set("after", player->GetRestBonus());
        return Outcome::Pass;
    }

    Outcome Runner::StepWait(Run& run, JsonValue const& step, StepRecord& record)
    {
        if (JsonValue const* until = step.Find("until"))
        {
            uint32 const window = step.GetUInt("timeout_ms", UNTIL_TIMEOUT_MS);
            bool const lastChance = run.NowMs() + 50 >= run.scratch.startMs + window;
            return EvaluateAssertion(run, *until, record, lastChance);
        }

        return run.NowMs() >= run.scratch.startMs + step.GetUInt("ms") ? Outcome::Pass : Outcome::Running;
    }

    Outcome Runner::StepTeleport(Run& run, JsonValue const& step, StepRecord& record)
    {
        std::string const actorId = step.GetString("actor", DefaultActorId(run));
        ActorState* actor = FindActor(run, actorId);
        if (!actor)
            return StepError(record, "unknown actor '" + actorId + "'");

        if (!run.scratch.issued)
        {
            Player* player = ResolvePlayer(run, actorId);
            if (!player)
                return StepError(record, "actor '" + actorId + "' is not in the world");

            Location destination;
            if (step.Has("to"))
            {
                WorldObject* anchor = ResolveObject(run, step.GetString("to"));
                if (!anchor)
                    return StepError(record, "'" + step.GetString("to") + "' is not in the world");

                Position const spot = anchor->GetNearPosition(float(step.GetNumber("distance", 2.0)),
                    float(step.GetNumber("angle", 0.0)));
                destination = { anchor->GetMapId(), spot.GetPositionX(), spot.GetPositionY(), spot.GetPositionZ(),
                    spot.GetAngle(anchor) };
            }
            else
                destination = { step.GetUInt("map"), float(step.GetNumber("x")), float(step.GetNumber("y")),
                    float(step.GetNumber("z")), float(step.GetNumber("o")) };

            uint32 const options = step.GetBool("force", false) ? TELE_TO_GM_MODE : 0;
            if (!player->GetMovementMgr().TeleportTo(destination.mapId, destination.x, destination.y, destination.z,
                destination.o,
                options))
                return StepFail(record, Acore::StringFormat("teleport to map {} was refused", destination.mapId));

            run.scratch.issued = true;
            run.scratch.destination = destination;
            record.values.Set("map", destination.mapId);
            record.values.Set("x", destination.x);
            record.values.Set("y", destination.y);
            record.values.Set("z", destination.z);
            return Outcome::Running;
        }

        Player* player = ActorPlayer(*actor);
        if (!player)
            return StepError(record, "actor '" + actorId + "' logged out during the teleport");

        if (!player->IsInWorld() || player->GetMovementMgr().IsBeingTeleported() ||
            player->GetMapId() != run.scratch.destination.mapId)
            return Outcome::Running;

        EnforcePhase(run, player);
        Location const& destination = run.scratch.destination;
        record.values.Set("arrived_distance", player->GetDistance(destination.x, destination.y, destination.z));
        return Outcome::Pass;
    }

    // ------------------------------------------------------------------
    // Dungeon steps: world_phase, set_difficulty, clear_instances, fight
    // ------------------------------------------------------------------

    // The spawns of the world stand in phase 1, the harness's actors in a phase of their own. An actor in a dungeon
    // is alone in its copy anyway, so a scenario may switch the private phase off for that part of the run.
    Outcome Runner::StepWorldPhase(Run& run, JsonValue const& step, StepRecord& record)
    {
        Player* player = ResolvePlayer(run, step.GetString("actor", DefaultActorId(run)));
        if (!player)
            return StepError(record, "actor is not in the world");

        run.worldPhase = step.GetBool("enabled", true);
        if (run.worldPhase)
            player->ClearPhaseLayer(PHASE_LAYER_GAMEPLAY_TEST);
        else
            EnforcePhase(run, player);
        record.values.Set("phase_mask", player->GetPhaseMask());
        return Outcome::Pass;
    }

    Outcome Runner::StepSetDifficulty(Run& run, JsonValue const& step, StepRecord& record)
    {
        Player* player = ResolvePlayer(run, step.GetString("actor", DefaultActorId(run)));
        if (!player)
            return StepError(record, "actor is not in the world");

        player->SetDungeonDifficulty(Difficulty(step.GetUInt("dungeon", DUNGEON_DIFFICULTY_NORMAL)));
        player->SetRaidDifficulty(Difficulty(step.GetUInt("raid", RAID_DIFFICULTY_10MAN_NORMAL)));
        record.values.Set("dungeon", uint32(player->GetDungeonDifficulty()));
        record.values.Set("raid", uint32(player->GetRaidDifficulty()));
        return Outcome::Pass;
    }

    // Gives up the actor's instance copies, so that the next entry makes a new one (as `.instance unbind all`).
    Outcome Runner::StepClearInstances(Run& run, JsonValue const& step, StepRecord& record)
    {
        Player* player = ResolvePlayer(run, step.GetString("actor", DefaultActorId(run)));
        if (!player)
            return StepError(record, "actor is not in the world");

        uint32 count = 0;
        for (uint8 difficulty = 0; difficulty < MAX_RAID_DIFFICULTY; ++difficulty)
        {
            std::vector<uint32> maps;
            for (auto const& bound : sInstanceSaveMgr->PlayerGetBoundInstances(player->GetGUID(),
                Difficulty(difficulty)))
                if (bound.first != player->GetMapId())
                    maps.push_back(bound.first);

            for (uint32 mapId : maps)
            {
                sInstanceSaveMgr->PlayerUnbindInstance(player->GetGUID(), mapId, Difficulty(difficulty), true, player);
                ++count;
            }
        }
        record.values.Set("cleared", count);
        return Outcome::Pass;
    }

    // Fights the creatures of "entries" in the actor's own dungeon copy: starts the fight, holds each health step of
    // "stages" for "stage_ms", then kills them. The actor gets "health" points of health back every tick, so what it
    // loses is the damage the encounter does. Reports what the creatures cast, what they put on the actor, who joined,
    // the damage taken, and whether they evaded, died, credited the encounter and left loot.
    Outcome Runner::StepFight(Run& run, JsonValue const& step, StepRecord& record)
    {
        Player* player = ResolvePlayer(run, step.GetString("actor", DefaultActorId(run)));
        if (!player)
            return StepError(record, "actor is not in the world");

        Map* map = player->GetMap();
        if (!map->IsDungeon())
            return StepError(record, "fight only runs inside a dungeon or raid");

        FightState& fight = run.fight;
        uint32 const health = step.GetUInt("health", 100000000);
        uint32 const stageMs = step.GetUInt("stage_ms", FIGHT_STAGE_MS);

        auto const refill = [player, health]()
        {
            if (player->GetMaxHealth() != health)
                player->SetMaxHealth(health);
            player->SetHealth(health);
        };

        auto const targets = [&fight, map]()
        {
            std::vector<Creature*> list;
            for (ObjectGuid const& guid : fight.targets)
                if (Creature* creature = map->GetCreature(guid))
                    if (creature->IsAlive())
                        list.push_back(creature);
            return list;
        };

        auto const openToAttack = [](Creature const* creature)
        {
            return !creature->HasUnitFlag(UnitFlags(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_IMMUNE_TO_PC |
                UNIT_FLAG_NOT_SELECTABLE));
        };

        auto const idList = [](std::map<uint32, uint32> const& ids)
        {
            JsonValue list = JsonValue::MakeArray();
            for (auto const& [id, count] : ids)
                list.Push(JsonValue(Acore::StringFormat("{} x{}", id, count)));
            return list;
        };

        auto const report = [&]()
        {
            uint64 const seconds = std::max<uint64>((run.NowMs() - run.scratch.startMs) / IN_MILLISECONDS, 1);
            record.values.Set("seconds", uint32(seconds));
            record.values.Set("casts", idList(fight.casts));
            record.values.Set("auras_on_actor", idList(fight.auras));
            record.values.Set("attackers", idList(fight.attackers));
            record.values.Set("damage_taken", double(fight.damage));
            record.values.Set("damage_per_second", double(fight.damage / seconds));
            record.values.Set("damage_largest_tick", double(fight.largestTick));
            record.values.Set("actor_deaths", fight.deaths);
            record.values.Set("evades", fight.evades);
            record.values.Set("refused_damage", fight.refused);

            uint32 alive = 0;
            uint32 loot = 0;
            for (ObjectGuid const& guid : fight.targets)
            {
                Creature* creature = map->GetCreature(guid);
                if (creature && creature->IsAlive())
                    ++alive;
                else if (creature)
                    loot += uint32(creature->loot.items.size());
            }
            record.values.Set("targets", uint32(fight.targets.size()));
            record.values.Set("targets_alive", alive);
            record.values.Set("loot_items", loot);

            uint32 done = 0;
            if (InstanceMap* instanceMap = map->ToInstanceMap())
                if (InstanceScript* script = instanceMap->GetInstanceScript())
                    for (uint32 boss = 0; boss < MAX_FIGHT_BOSS_IDS; ++boss)
                        if (script->IsBossDone(boss))
                            ++done;
            record.values.Set("encounters_done", done);
            if (player->GetMaxHealth() == health)
            {
                player->UpdateAllStats();
                player->SetFullHealth();
            }
        };

        if (!run.scratch.issued)
        {
            fight = FightState();
            for (JsonValue const& entry : step.Find("entries")->Items())
                if (Creature* creature = player->FindNearestCreature(uint32(entry.AsNumber()),
                    float(step.GetNumber("range", 150.0)), true))
                    fight.targets.push_back(creature->GetGUID());

            // The grid around a fresh arrival may need a moment.
            if (fight.targets.size() < step.Find("entries")->Items().size() &&
                run.NowMs() < run.scratch.startMs + FIGHT_FIND_MS)
                return Outcome::Running;

            if (fight.targets.empty())
                return StepFail(record, "none of the creatures is there and alive");

            refill();
            for (Creature* creature : targets())
            {
                if (!openToAttack(creature))
                {
                    ++fight.closed;
                    continue;
                }

                creature->EngageWithTarget(player);
                if (creature->IsAIEnabled && !creature->GetVictim())
                    creature->AI()->AttackStart(player);
            }

            record.values.Set("found", uint32(fight.targets.size()));
            record.values.Set("not_attackable_at_start", fight.closed);
            fight.stageStartMs = run.NowMs();
            run.scratch.issued = true;
            return Outcome::Running;
        }

        // What happened since the last tick
        if (!player->IsAlive())
        {
            ++fight.deaths;
            player->ResurrectPlayer(1.0f);
            player->SpawnCorpseBones();
        }
        else if (player->GetHealth() < health)
        {
            uint32 const lost = player->GetMaxHealth() == health ? health - player->GetHealth() : 0;
            fight.damage += lost;
            fight.largestTick = std::max(fight.largestTick, lost);
        }
        refill();

        std::vector<Creature*> const alive = targets();
        bool engaged = false;
        bool evading = false;
        for (Creature* creature : alive)
        {
            engaged = engaged || creature->IsInCombat();
            evading = evading || creature->IsInEvadeMode();

            uint32 cast = 0;
            for (CurrentSpellTypes type : { CURRENT_GENERIC_SPELL, CURRENT_CHANNELED_SPELL })
                if (Spell* spell = creature->GetCurrentSpell(type))
                    cast = spell->GetSpellInfo()->Id;
            uint32& last = fight.lastCast[creature->GetGUID()];
            if (cast && cast != last)
                ++fight.casts[cast];
            last = cast;
        }
        if (evading && !fight.evading)
            ++fight.evades;
        fight.evading = evading;

        if (run.NowMs() >= fight.nextSampleMs)
        {
            fight.nextSampleMs = run.NowMs() + FIGHT_SAMPLE_MS;
            for (auto const& [spellId, application] : player->GetAppliedAuras())
                if (application->GetBase()->GetCasterGUID().IsCreatureOrVehicle())
                    ++fight.auras[spellId];
            for (Unit* attacker : player->getAttackers())
                if (attacker->IsCreature())
                    ++fight.attackers[attacker->GetEntry()];
        }

        // Nobody fights any more (or ever did): the encounter reset itself or cannot be started this way.
        if (engaged || alive.empty())
            fight.idleSinceMs = 0;
        else if (!fight.idleSinceMs)
            fight.idleSinceMs = run.NowMs();
        else if (run.NowMs() > fight.idleSinceMs + FIGHT_IDLE_MS)
        {
            report();
            return StepFail(record, Acore::StringFormat("no fight any more in stage {}, {} evade(s), {} target(s) "
                "could not be attacked at the start", fight.stage, fight.evades, fight.closed));
        }

        // Next health step; the last one kills
        std::vector<JsonValue> const& stages = step.Find("stages")->Items();
        if (alive.empty() && fight.stage < stages.size())
        {
            fight.stage = stages.size();
            fight.stageStartMs = run.NowMs();
        }

        if (run.NowMs() < fight.stageStartMs + (fight.stage < stages.size() ? stageMs : FIGHT_END_MS))
            return Outcome::Running;

        if (fight.stage < stages.size())
        {
            double const pct = std::clamp(stages[fight.stage].AsNumber(), 0.0, 100.0);
            bool waiting = false;
            for (Creature* creature : alive)
            {
                if (!openToAttack(creature))
                {
                    waiting = true;
                    continue;
                }

                uint32 const wanted = uint32(double(creature->GetMaxHealth()) * pct / 100.0);
                if (creature->GetHealth() <= wanted)
                    continue;

                uint32 const before = creature->GetHealth();
                creature->LowerPlayerDamageReq(creature->GetMaxHealth());
                Unit::DealDamage(player, creature, before - wanted, nullptr, DIRECT_DAMAGE, SPELL_SCHOOL_MASK_NORMAL,
                    nullptr, false);
                if (creature->IsAlive() && creature->GetHealth() >= before)
                    ++fight.refused;
            }

            // A phase in which nothing can be hit gets some time to end.
            if (waiting && run.NowMs() < fight.stageStartMs + stageMs + FIGHT_CLOSED_MS)
                return Outcome::Running;

            ++fight.stage;
            fight.stageStartMs = run.NowMs();
            return Outcome::Running;
        }

        report();
        if (fight.casts.empty() && fight.auras.empty() && !fight.damage)
            return StepFail(record, "nothing was cast and nothing hit the actor");
        if (!alive.empty())
            return StepFail(record, Acore::StringFormat("{} of {} still stand at the end", alive.size(),
                fight.targets.size()));
        return Outcome::Pass;
    }

    Outcome Runner::StepSetLevel(Run& run, JsonValue const& step, StepRecord& record)
    {
        Player* player = ResolvePlayer(run, step.GetString("actor", DefaultActorId(run)));
        if (!player)
            return StepError(record, "actor is not in the world");

        ApplyLevel(player, uint8(step.GetUInt("level")));
        record.values.Set("level", player->GetLevel());
        return player->GetLevel() == step.GetUInt("level") ? Outcome::Pass :
            StepFail(record, "the level did not change");
    }

    // Value, maximum and optionally the rank step of a skill, as .setskill does; cleanup puts back what the actor had.
    Outcome Runner::StepSetSkill(Run& run, JsonValue const& step, StepRecord& record)
    {
        std::string const actorId = step.GetString("actor", DefaultActorId(run));
        Player* player = ResolvePlayer(run, actorId);
        ActorState* actor = FindActor(run, actorId);
        if (!player || !actor)
            return StepError(record, "actor is not in the world");

        uint16 const skill = uint16(step.GetUInt("skill"));
        uint16 const value = uint16(step.GetUInt("value"));
        uint16 const max = uint16(step.GetUInt("max", value));
        uint16 const currentStep = player->HasSkill(skill) ? player->GetSkillStep(skill) : 0;
        uint16 const rankStep = uint16(step.GetUInt("step", currentStep));

        RememberSkill(*actor, player, skill);
        record.values.Set("value_before", player->GetPureSkillValue(skill));
        player->SetSkill(skill, rankStep, value, max);
        record.values.Set("value_after", player->GetPureSkillValue(skill));
        record.values.Set("max_after", player->GetPureMaxSkillValue(skill));

        if (player->GetPureSkillValue(skill) != value || player->GetPureMaxSkillValue(skill) != max)
            return StepFail(record, "the skill did not take the value (race or class cannot have it?)");
        return Outcome::Pass;
    }

    Outcome Runner::StepLearn(Run& run, JsonValue const& step, StepRecord& record, bool learn)
    {
        std::string const actorId = step.GetString("actor", DefaultActorId(run));
        Player* player = ResolvePlayer(run, actorId);
        ActorState* actor = FindActor(run, actorId);
        if (!player || !actor)
            return StepError(record, "actor is not in the world");

        uint32 const spell = step.GetUInt("spell");
        bool const knew = player->HasSpell(spell);
        record.values.Set("known_before", knew);

        // A profession or rank spell sets its skill, and unlearning a rank drops the skill value to 1.
        if (learn != knew)
            if (SpellLearnSkillNode const* skillNode = sSpellMgr->GetSpellLearnSkill(spell))
                RememberSkill(*actor, player, skillNode->skill);

        if (learn && !knew)
        {
            player->learnSpell(spell);
            if (!actor->unlearnedSpells.erase(spell))
                actor->learnedSpells.insert(spell);
        }
        else if (!learn && knew)
        {
            player->removeSpell(spell, SPEC_MASK_ALL, false);
            if (!actor->learnedSpells.erase(spell))
                actor->unlearnedSpells.insert(spell);
        }

        bool const knows = player->HasSpell(spell);
        record.values.Set("known_after", knows);
        return knows == learn ? Outcome::Pass : StepFail(record, learn ? "the spell was not learned" :
            "the spell is still known");
    }

    Outcome Runner::StepAddItem(Run& run, JsonValue const& step, StepRecord& record)
    {
        std::string const actorId = step.GetString("actor", DefaultActorId(run));
        Player* player = ResolvePlayer(run, actorId);
        ActorState* actor = FindActor(run, actorId);
        if (!player || !actor)
            return StepError(record, "actor is not in the world");

        uint32 const entry = step.GetUInt("item");
        uint32 const count = step.GetUInt("count", 1);
        if (!player->AddItem(entry, count))
            return StepFail(record, "the item could not be added (bag space, unique limit)");

        actor->addedItems[entry] += count;
        record.values.Set("count_after", player->GetItemCount(entry, false));
        return Outcome::Pass;
    }

    Outcome Runner::StepRemoveItem(Run& run, JsonValue const& step, StepRecord& record)
    {
        std::string const actorId = step.GetString("actor", DefaultActorId(run));
        Player* player = ResolvePlayer(run, actorId);
        ActorState* actor = FindActor(run, actorId);
        if (!player || !actor)
            return StepError(record, "actor is not in the world");

        uint32 const entry = step.GetUInt("item");
        // "all": whatever the actor holds, e.g. a craft's product, whose count can be random.
        bool const all = step.GetBool("all", false);
        uint32 const count = all ? player->GetItemCount(entry, false) : step.GetUInt("count", 1);
        if (!all && player->GetItemCount(entry, false) < count)
            return StepFail(record, Acore::StringFormat("the actor holds fewer than {}", count));

        if (count)
            player->DestroyItemCount(entry, count, true, false);
        uint32& added = actor->addedItems[entry];
        added = added > count ? added - count : 0;
        record.values.Set("count_after", player->GetItemCount(entry, false));
        return Outcome::Pass;
    }

    Outcome Runner::StepEquip(Run& run, JsonValue const& step, StepRecord& record)
    {
        std::string const actorId = step.GetString("actor", DefaultActorId(run));
        Player* player = ResolvePlayer(run, actorId);
        ActorState* actor = FindActor(run, actorId);
        if (!player || !actor)
            return StepError(record, "actor is not in the world");

        uint32 const entry = step.GetUInt("item");
        Item* item = FindBagItem(player, entry);
        if (!item)
        {
            if (!player->AddItem(entry, 1))
                return StepFail(record, "the item could not be added to the bags");
            actor->addedItems[entry] += 1;
            item = FindBagItem(player, entry);
            if (!item)
                return StepError(record, "the added item is not in the bags");
        }

        uint16 destination = 0;
        InventoryResult const result = player->CanEquipItem(NULL_SLOT, destination, item, true);
        record.values.Set("equip_result", uint32(result));
        if (result != EQUIP_ERR_OK)
            return StepFail(record, Acore::StringFormat("the item cannot be equipped (inventory result {})",
                uint32(result)));

        // Whatever the slot holds goes to the bags; cleanup puts the actor's own piece back.
        uint8 const slot = uint8(destination & 0xFF);
        if (Item* previous = player->GetItemByPos(INVENTORY_SLOT_BAG_0, slot))
            if (previous != item)
                RememberDisplaced(*actor, slot, previous->GetGUID());

        // The client's own request, so swapping out whatever is worn follows the core's rules.
        WorldPacket packet(CMSG_AUTOEQUIP_ITEM, 2);
        packet << uint8(item->GetBagSlot());
        packet << uint8(item->GetSlot());
        WorldPackets::Item::AutoEquipItem request(std::move(packet));
        request.Read();
        player->GetSession()->HandleAutoEquipItemOpcode(request);

        Item* worn = player->GetItemByPos(INVENTORY_SLOT_BAG_0, slot);
        record.values.Set("slot", slot);
        if (!worn || worn->GetEntry() != entry)
            return StepFail(record, Acore::StringFormat("slot {} does not hold the item after equipping", slot));
        return Outcome::Pass;
    }

    // Takes the worn item off into the bags (what CMSG_AUTOSTORE_BAG_ITEM does); an empty slot passes.
    Outcome Runner::StepUnequip(Run& run, JsonValue const& step, StepRecord& record)
    {
        std::string const actorId = step.GetString("actor", DefaultActorId(run));
        Player* player = ResolvePlayer(run, actorId);
        ActorState* actor = FindActor(run, actorId);
        if (!player || !actor)
            return StepError(record, "actor is not in the world");

        uint8 const slot = uint8(step.GetUInt("slot"));
        Item* item = player->GetItemByPos(INVENTORY_SLOT_BAG_0, slot);
        record.values.Set("slot", slot);
        if (!item)
        {
            record.values.Set("entry", 0);
            return Outcome::Pass;
        }

        record.values.Set("entry", item->GetEntry());
        InventoryResult result = player->CanUnequipItem(item->GetPos(), false);
        if (result == EQUIP_ERR_OK)
        {
            ItemPosCountVec destination;
            result = player->CanStoreItem(NULL_BAG, NULL_SLOT, destination, item, false);
            if (result == EQUIP_ERR_OK)
            {
                RememberDisplaced(*actor, slot, item->GetGUID());
                player->RemoveItem(INVENTORY_SLOT_BAG_0, slot, true);
                player->StoreItem(destination, item, true);
            }
        }

        record.values.Set("result", uint32(result));
        if (result != EQUIP_ERR_OK)
            return StepFail(record, Acore::StringFormat("the item cannot be taken off (inventory result {})",
                uint32(result)));
        return player->GetItemByPos(INVENTORY_SLOT_BAG_0, slot) ? StepFail(record, "the slot is still occupied") :
            Outcome::Pass;
    }

    Outcome Runner::StepCast(Run& run, JsonValue const& step, StepRecord& record)
    {
        // "caster" is a unit that casts in the place of the actor, such as its pet.
        Unit* caster = step.Has("caster") ? ResolveUnit(run, step.GetString("caster")) :
            ResolvePlayer(run, step.GetString("actor", DefaultActorId(run)));
        if (!caster)
            return StepError(record, "the caster is not in the world");

        // A unit, or a gameobject the run spawned (a gathering node for Herb Gathering, Mining, ...).
        Unit* target = nullptr;
        GameObject* targetObject = nullptr;
        if (step.Has("target"))
        {
            target = ResolveUnit(run, step.GetString("target"));
            if (!target)
                targetObject = ResolveGameObject(run, step.GetString("target"));
            if (!target && !targetObject)
                return StepError(record, "target '" + step.GetString("target") + "' is not in the world");
        }

        uint32 const spell = step.GetUInt("spell");
        bool const triggered = step.GetBool("triggered", false);
        // A client can only cast what is in its spellbook; Unit::CastSpell does not check that.
        bool const requireKnown = step.GetBool("require_known", !triggered);
        bool const known = caster->HasSpell(spell);
        record.values.Set("known", known);

        bool castOk = false;
        if (requireKnown && !known)
            record.values.Set("cast_result", "not_known");
        else
        {
            if (target && caster->IsPlayer())
                caster->ToPlayer()->SetSelection(target->GetGUID());
            SpellCastResult const result = targetObject ? caster->CastSpell(targetObject, spell, triggered) :
                caster->CastSpell(target, spell, triggered ? TRIGGERED_FULL_MASK : TRIGGERED_NONE);
            record.values.Set("cast_result", uint32(result));
            castOk = result == SPELL_CAST_OK;
        }

        JsonValue const* expect = step.Find("expect");
        if (expect && expect->IsNumber())
        {
            JsonValue const& got = *record.values.Find("cast_result");
            return got.IsNumber() && got.AsNumber() == expect->AsNumber() ? Outcome::Pass :
                StepFail(record, "cast result " + got.Dump(false) + ", expected " + expect->Dump(false));
        }

        bool const wantOk = !expect || !expect->IsString() || expect->AsString() != "fail";
        if (castOk == wantOk)
            return Outcome::Pass;
        return StepFail(record, wantOk ? "the cast was refused" : "the cast went through, a refusal was expected");
    }

    Outcome Runner::StepAddAura(Run& run, JsonValue const& step, StepRecord& record)
    {
        Unit* target = ResolveUnit(run, step.GetString("target"));
        if (!target)
            return StepError(record, "target '" + step.GetString("target") + "' is not in the world");

        Unit* caster = step.Has("caster") ? ResolveUnit(run, step.GetString("caster")) : target;
        if (!caster)
            return StepError(record, "caster '" + step.GetString("caster") + "' is not in the world");

        uint32 const spell = step.GetUInt("spell");
        Aura* aura = caster->AddAura(spell, target);
        if (!aura)
            return StepFail(record, "the aura was not applied (immune, invalid target or a stronger aura)");

        if (uint32 const stacks = step.GetUInt("stacks"))
            aura->SetStackAmount(uint8(std::min<uint32>(stacks, 255)));
        if (JsonValue const* duration = step.Find("duration_ms"))
        {
            aura->SetMaxDuration(int32(duration->AsNumber()));
            aura->SetDuration(int32(duration->AsNumber()));
        }

        for (ActorState& actor : run.actors)
            if (actor.guid == target->GetGUID())
                actor.addedAuras.insert(spell);

        record.values.Set("stacks", aura->GetStackAmount());
        record.values.Set("duration_ms", aura->GetDuration());
        return Outcome::Pass;
    }

    Outcome Runner::StepRemoveAura(Run& run, JsonValue const& step, StepRecord& record)
    {
        Unit* target = ResolveUnit(run, step.GetString("target"));
        if (!target)
            return StepError(record, "target '" + step.GetString("target") + "' is not in the world");

        uint32 const spell = step.GetUInt("spell");
        record.values.Set("had_aura", target->HasAura(spell));
        target->RemoveAurasDueToSpell(spell);
        return target->HasAura(spell) ? StepFail(record, "the aura is still there") : Outcome::Pass;
    }

    Outcome Runner::StepSpawn(Run& run, JsonValue const& step, StepRecord& record, bool gameObject)
    {
        auto const isOwn = [](SpawnRecord const& spawn) { return !spawn.found; };
        if (std::count_if(run.spawns.begin(), run.spawns.end(), isOwn) >= run.config.maxSpawns)
            return StepError(record, "DC.GameplayTest.MaxSpawns reached");

        Player* anchor = ResolvePlayer(run, step.GetString("actor", DefaultActorId(run)));
        if (!anchor)
            return StepError(record, "anchor actor is not in the world");

        uint32 const entry = step.GetUInt("entry");
        Position position = anchor->GetNearPosition(float(step.GetNumber("distance", 5.0)),
            float(step.GetNumber("angle", 0.0)));
        position.SetOrientation(position.GetAngle(anchor));

        // A timed despawn as the safety net: even if cleanup never runs, nothing the
        // harness spawned outlives the run by more than a minute.
        uint32 const lifetimeMs = step.GetUInt("duration_ms", run.timeoutMs + 60000);

        SpawnRecord spawn;
        spawn.id = step.GetString("id");
        spawn.entry = entry;
        spawn.gameObject = gameObject;

        if (gameObject)
        {
            GameObject* object = anchor->SummonGameObject(entry, position.GetPositionX(), position.GetPositionY(),
                position.GetPositionZ(), position.GetOrientation(), 0.0f, 0.0f, 0.0f, 0.0f,
                std::max<uint32>(lifetimeMs / IN_MILLISECONDS, 1), false, GO_SUMMON_TIMED_DESPAWN);
            if (!object)
                return StepFail(record, "the gameobject could not be spawned");

            object->SetPhaseMask(run.config.phaseMask, true);
            spawn.guid = object->GetGUID();
            spawn.mapId = object->GetMapId();
            spawn.instanceId = object->GetInstanceId();
        }
        else
        {
            TempSummon* summon = anchor->SummonCreature(entry, position, TEMPSUMMON_TIMED_DESPAWN, lifetimeMs);
            if (!summon)
                return StepFail(record, "the creature could not be spawned");

            summon->SetPhaseMask(run.config.phaseMask, true);
            if (uint32 const level = step.GetUInt("level"))
            {
                uint8 const wanted = uint8(std::min<uint32>(level, 255));
                if (step.GetBool("scale_stats", false))
                {
                    // The core's own stats for that level: UpdateEntry -> SelectLevel, with the level handed
                    // over through OnBeforeCreatureSelectLevel (dc_gameplay_test.cpp), then armor and the rest.
                    SetSpawnLevelOverride(summon, wanted);
                    summon->UpdateEntry(entry, nullptr, true);
                    SetSpawnLevelOverride(nullptr, 0);
                    summon->SetPhaseMask(run.config.phaseMask, true);
                }
                else
                    summon->SetLevel(wanted);
                record.values.Set("level", summon->GetLevel());
            }
            if (uint32 const faction = step.GetUInt("faction"))
                summon->SetFaction(faction);
            if (uint32 const health = step.GetUInt("health"))
            {
                summon->SetCreateHealth(health);
                summon->SetMaxHealth(health);
                summon->SetHealth(health);
            }
            if (step.GetBool("passive", false))
                summon->SetReactState(REACT_PASSIVE);

            spawn.guid = summon->GetGUID();
            spawn.mapId = summon->GetMapId();
            spawn.instanceId = summon->GetInstanceId();
        }

        record.values.Set("guid", spawn.guid.ToString());
        record.values.Set("x", position.GetPositionX());
        record.values.Set("y", position.GetPositionY());
        record.values.Set("z", position.GetPositionZ());
        run.spawns.push_back(std::move(spawn));
        return Outcome::Pass;
    }

    // Gives a creature or an object that stands in the world anyway a name for the steps after it.
    Outcome Runner::StepFind(Run& run, JsonValue const& step, StepRecord& record)
    {
        Player* player = ResolvePlayer(run, step.GetString("actor", DefaultActorId(run)));
        if (!player)
            return StepError(record, "actor is not in the world");

        uint32 const entry = step.GetUInt("entry");
        float const range = float(step.GetNumber("range", 50.0));
        bool const isObject = step.GetBool("object", false);
        WorldObject* thing = nullptr;
        if (isObject)
            thing = player->FindNearestGameObject(entry, range);
        else
            thing = player->FindNearestCreature(entry, range, step.GetBool("alive", true));

        if (!thing)
        {
            // The grid around a fresh arrival may need a moment.
            if (run.NowMs() < run.scratch.startMs + FIGHT_FIND_MS)
                return Outcome::Running;

            return StepFail(record, Acore::StringFormat("no {} {} within {} yards", isObject ? "object" : "creature",
                entry, range));
        }

        SpawnRecord spawn;
        spawn.id = step.GetString("id");
        spawn.gameObject = isObject;
        spawn.entry = entry;
        spawn.guid = thing->GetGUID();
        spawn.mapId = thing->GetMapId();
        spawn.instanceId = thing->GetInstanceId();
        spawn.found = true;
        record.values.Set("guid", spawn.guid.ToString());
        record.values.Set("distance", player->GetDistance(thing));

        if (SpawnRecord* known = FindSpawn(run, spawn.id))
            *known = std::move(spawn);
        else
            run.spawns.push_back(std::move(spawn));
        return Outcome::Pass;
    }

    Outcome Runner::StepDespawn(Run& run, JsonValue const& step, StepRecord& record)
    {
        std::string const ref = step.GetString("target");
        SpawnRecord const* spawn = FindSpawn(run, ref);
        if (!spawn || spawn->found)
            return StepError(record, "despawn only takes objects the run spawned");

        if (GameObject* object = ResolveGameObject(run, ref))
        {
            object->SetRespawnTime(0);
            object->Delete();
        }
        else if (Unit* unit = ResolveUnit(run, ref))
            if (Creature* creature = unit->ToCreature())
                creature->DespawnOrUnsummon();

        return Outcome::Pass;
    }

    Outcome Runner::StepKill(Run& run, JsonValue const& step, StepRecord& record)
    {
        Unit* victim = ResolveUnit(run, step.GetString("target"));
        if (!victim)
            return StepError(record, "target '" + step.GetString("target") + "' is not in the world");
        if (!victim->IsAlive())
            return StepFail(record, "the target is already dead");

        // In the open world others may be busy with it.
        SpawnRecord const* spawn = FindSpawn(run, step.GetString("target"));
        if (spawn && spawn->found && !victim->GetMap()->IsDungeon())
            return StepError(record, "a creature of the world can only be killed inside a dungeon or raid");

        Unit* killer = step.Has("actor") ? ResolveUnit(run, step.GetString("actor")) : nullptr;
        if (Creature* creature = victim->ToCreature())
        {
            creature->LowerPlayerDamageReq(creature->GetMaxHealth());
            // The killer tags the creature as its first hit would; without a loot recipient Player::GiveXP
            // gives nothing, so the kill rewards XP, quest credit and loot like a real killing blow.
            if (killer)
                creature->SetLootRecipient(killer);
        }

        Unit::Kill(killer, victim, false);
        return victim->IsAlive() ? StepFail(record, "the target survived") : Outcome::Pass;
    }

    // The request that a right click on an NPC sends
    Outcome Runner::StepTalk(Run& run, JsonValue const& step, StepRecord& record)
    {
        Player* player = ResolvePlayer(run, step.GetString("actor", DefaultActorId(run)));
        Unit* target = ResolveUnit(run, step.GetString("target"));
        if (!player || !target)
            return StepError(record, "actor or target is not in the world");
        if (!player->GetNPCIfCanInteractWith(target->GetGUID(), UNIT_NPC_FLAG_NONE))
            return StepFail(record, "the actor cannot talk to the target from here");

        WorldPacket packet(CMSG_GOSSIP_HELLO, 8);
        packet << target->GetGUID();
        player->GetSession()->HandleGossipHelloOpcode(packet);

        GossipMenu const& menu = player->PlayerTalkClass->GetGossipMenu();
        std::string const words = step.GetString("choose");
        JsonValue options = JsonValue::MakeArray();
        std::optional<uint32> choice;
        for (auto const& [id, item] : menu.GetMenuItems())
        {
            options.Push(JsonValue(item.Message));
            if (!choice && !words.empty() && item.Message.find(words) != std::string::npos)
                choice = id;
        }
        record.values.Set("options", options);
        if (words.empty())
            return Outcome::Pass;
        if (!choice)
            return StepFail(record, "no option holds the words \"" + words + "\"");

        // The click on the option. An option that asks for a code gets none.
        WorldPacket click(CMSG_GOSSIP_SELECT_OPTION, 8 + 4 + 4 + 1);
        click << target->GetGUID();
        click << uint32(menu.GetMenuId());
        click << uint32(*choice);
        click << std::string();
        player->GetSession()->HandleGossipSelectOptionOpcode(click);
        return Outcome::Pass;
    }

    // The request that a right click on an object sends. What comes of it is for the next steps to check.
    Outcome Runner::StepUseObject(Run& run, JsonValue const& step, StepRecord& record)
    {
        Player* player = ResolvePlayer(run, step.GetString("actor", DefaultActorId(run)));
        GameObject* object = ResolveGameObject(run, step.GetString("target"));
        if (!player || !object)
            return StepError(record, "the actor is not in the world, or the target is no object in the world");

        bool const wantUse = step.GetString("expect", "ok") != "fail";
        bool const canUse = player->CanUseGameObjectNow() && object->CanBeUsedDirectlyBy(player) &&
            object->IsWithinDistInMap(player, object->GetInteractionDistance());
        if (canUse != wantUse)
            return StepFail(record, wantUse ? "the actor cannot use the object from here" :
                "the actor can use the object, a refusal was expected");
        if (!canUse)
            return Outcome::Pass;

        WorldPacket packet(CMSG_GAMEOBJ_USE, 8);
        packet << object->GetGUID();
        player->GetSession()->HandleGameObjectUseOpcode(packet);
        return Outcome::Pass;
    }

    Outcome Runner::StepRevive(Run& run, JsonValue const& step, StepRecord& record)
    {
        Player* player = ResolvePlayer(run, step.GetString("target", step.GetString("actor", DefaultActorId(run))));
        if (!player)
            return StepError(record, "revive takes a player actor that is in the world");

        if (!player->IsAlive())
        {
            player->ResurrectPlayer(float(std::clamp(step.GetNumber("pct", 100.0), 1.0, 100.0) / 100.0));
            player->SpawnCorpseBones();
        }
        return player->IsAlive() ? Outcome::Pass : StepFail(record, "the actor is still dead");
    }

    Outcome Runner::StepAcceptResurrect(Run& run, JsonValue const& step, StepRecord& record)
    {
        Player* player = ResolvePlayer(run, step.GetString("actor", DefaultActorId(run)));
        if (!player)
            return StepError(record, "actor is not in the world");

        if (!run.scratch.issued)
        {
            if (player->IsAlive())
                return StepFail(record, "the actor is alive");
            if (!player->isResurrectRequested())
                return StepFail(record, "no resurrection request is pending");
            if (player->HasPreventResurectionAura())
                return StepFail(record, "an aura prevents resurrection");

            // What CMSG_RESURRECT_RESPONSE does on "accept". The resurrection itself can be
            // delayed until the short teleport to the caster is acknowledged.
            player->ResurectUsingRequestData();
            run.scratch.issued = true;
        }

        return player->IsAlive() ? Outcome::Pass : Outcome::Running;
    }

    Outcome Runner::StepSetHealth(Run& run, JsonValue const& step, StepRecord& record)
    {
        Unit* target = ResolveUnit(run, step.GetString("target"));
        if (!target || !target->IsAlive())
            return StepError(record, "target is not in the world or dead");

        uint32 health = step.Has("pct") ?
            uint32(std::clamp(step.GetNumber("pct"), 0.0, 100.0) * target->GetMaxHealth() / 100.0) :
            std::min(step.GetUInt("value"), target->GetMaxHealth());
        health = std::max<uint32>(health, 1);
        target->SetHealth(health);
        record.values.Set("health", target->GetHealth());
        return Outcome::Pass;
    }

    Outcome Runner::StepSetPower(Run& run, JsonValue const& step, StepRecord& record)
    {
        Unit* target = ResolveUnit(run, step.GetString("target"));
        if (!target)
            return StepError(record, "target is not in the world");

        Powers power = POWER_MANA;
        if (!PowerIndex(step, target, power))
            return StepError(record, "unknown power type");

        target->SetPower(power, std::min(step.GetUInt("value"), target->GetMaxPower(power)));
        record.values.Set("power", target->GetPower(power));
        return Outcome::Pass;
    }

    Outcome Runner::StepSetMoney(Run& run, JsonValue const& step, StepRecord& record)
    {
        Player* player = ResolvePlayer(run, step.GetString("actor", DefaultActorId(run)));
        if (!player)
            return StepError(record, "actor is not in the world");

        player->SetMoney(std::min<uint32>(step.GetUInt("copper"), MAX_MONEY_AMOUNT));
        record.values.Set("money", player->GetMoney());
        return Outcome::Pass;
    }

    Outcome Runner::StepQuest(Run& run, JsonValue const& step, StepRecord& record, std::string const& action)
    {
        std::string const actorId = step.GetString("actor", DefaultActorId(run));
        Player* player = ResolvePlayer(run, actorId);
        ActorState* actor = FindActor(run, actorId);
        if (!player || !actor)
            return StepError(record, "actor is not in the world");

        uint32 const questId = step.GetUInt("quest");
        Quest const* quest = sObjectMgr->GetQuestTemplate(questId);
        if (!quest)
            return StepError(record, "unknown quest");

        if (action == "quest_add")
        {
            if (!player->CanAddQuest(quest, false))
                return StepFail(record, "CanAddQuest refused (log full, already taken or done)");
            player->AddQuestAndCheckCompletion(quest, nullptr);
            actor->addedQuests.insert(questId);
        }
        else if (action == "quest_complete")
        {
            if (player->GetQuestStatus(questId) == QUEST_STATUS_NONE)
                return StepFail(record, "the quest is not in the log");
            player->CompleteQuest(questId);
            actor->addedQuests.insert(questId);
        }
        else
        {
            RemoveQuestFromPlayer(player, questId);
            actor->addedQuests.erase(questId);
        }

        record.values.Set("status", uint32(player->GetQuestStatus(questId)));
        return Outcome::Pass;
    }

    Outcome Runner::StepItemUpgrade(Run& run, JsonValue const& step, StepRecord& record)
    {
        Player* player = ResolvePlayer(run, step.GetString("actor", DefaultActorId(run)));
        if (!player)
            return StepError(record, "actor is not in the world");

        DarkChaos::ItemUpgradeApi::Provider* provider = DarkChaos::ItemUpgradeApi::GetProvider();
        if (!provider)
            return StepError(record, "the DC item upgrade scripts are not loaded");

        uint8 const slot = uint8(step.GetUInt("slot"));
        DarkChaos::ItemUpgradeApi::SlotUpgradeInfo info;
        if (!provider->DescribeEquippedSlot(player, slot, info))
            return StepFail(record, Acore::StringFormat("slot {} holds nothing the upgrade system handles", slot));

        if (!info.stateKnown)
        {
            if (run.NowMs() >= run.scratch.nextAttemptMs)
            {
                provider->WarmItemStates(player, { info.itemGuid });
                run.scratch.nextAttemptMs = run.NowMs() + 1000;
            }
            return Outcome::Running;
        }

        record.values.Set("level_before", info.level);
        record.values.Set("tier", info.tier);
        record.values.Set("cost", info.nextCost);
        record.values.Set("currency", uint32(info.currency));
        record.values.Set("balance", provider->GetCurrencyAmount(player, info.currency));

        // UpgradeOnce spends the currency, persists, and re-applies the stats.
        bool const upgraded = provider->UpgradeOnce(player, info.itemGuid);
        bool const wantOk = step.GetString("expect", "ok") != "fail";
        record.values.Set("upgraded", upgraded);
        if (upgraded == wantOk)
            return Outcome::Pass;
        return StepFail(record, wantOk ? "the upgrade was refused (currency, max level, ownership or combat)" :
            "the upgrade went through, a refusal was expected");
    }

    Outcome Runner::StepPrestige(Run& run, JsonValue const& step, StepRecord& record)
    {
        std::string const actorId = step.GetString("actor", DefaultActorId(run));
        ActorState* actor = FindActor(run, actorId);
        if (!actor)
            return StepError(record, "unknown actor");

        if (!run.scratch.issued)
        {
            Player* player = ResolvePlayer(run, actorId);
            if (!player)
                return StepError(record, "actor is not in the world");

            if (!actor->prestigeTouched)
            {
                actor->prestigeTouched = true;
                actor->originalPrestige = PrestigeAPI::GetPrestigeLevel(player);
            }

            record.values.Set("prestige_before", PrestigeAPI::GetPrestigeLevel(player));
            record.values.Set("level_before", player->GetLevel());
            std::string const refusal = PrestigeAPI::GetPrestigeRefusal(player);
            if (!refusal.empty())
                record.values.Set("refusal", refusal);

            bool const performed = PrestigeAPI::PerformPrestige(player);
            bool const wantOk = step.GetString("expect", "ok") != "refused";
            record.values.Set("performed", performed);
            run.scratch.issued = true;
            if (performed != wantOk)
                return StepFail(record, wantOk ? "the prestige was refused: " + refusal :
                    "the prestige went through, a refusal was expected");
            if (!performed)
                return Outcome::Pass;
        }

        // A prestige rebuilds the character and sends it to its starting zone.
        Player* player = ActorPlayer(*actor);
        if (!player)
            return StepError(record, "actor logged out during the prestige");
        if (!player->IsInWorld() || player->GetMovementMgr().IsBeingTeleported())
            return Outcome::Running;

        EnforcePhase(run, player);
        record.values.Set("level_after", player->GetLevel());
        record.values.Set("prestige_after", PrestigeAPI::GetPrestigeLevel(player));
        return Outcome::Pass;
    }

    // Points as a craft or a gather gives them: Player::UpdateSkillPro at 100%, which runs OnPlayerUpdateSkill
    // (profession titles, rank rewards) and stops at the skill's maximum. set_skill does not run that hook.
    Outcome Runner::StepSkillUp(Run& run, JsonValue const& step, StepRecord& record)
    {
        std::string const actorId = step.GetString("actor", DefaultActorId(run));
        Player* player = ResolvePlayer(run, actorId);
        ActorState* actor = FindActor(run, actorId);
        if (!player || !actor)
            return StepError(record, "actor is not in the world");

        uint16 const skill = uint16(step.GetUInt("skill"));
        if (!player->HasSkill(skill))
            return StepFail(record, "the actor does not have the skill");

        RememberSkill(*actor, player, skill);
        record.values.Set("value_before", player->GetPureSkillValue(skill));
        player->UpdateSkillPro(skill, 1000, step.GetUInt("points", 1));
        record.values.Set("value_after", player->GetPureSkillValue(skill));
        return Outcome::Pass;
    }

    // The crafting orders board's steps (dc_professions_orders.cpp) as the Orders page runs them. "expect" is the
    // result code the step must get: "ok" (the default) or a refusal ("reagents", "board", "own", "known", ...).
    Outcome Runner::StepOrder(Run& run, JsonValue const& step, StepRecord& record, std::string const& action)
    {
        std::string const actorId = step.GetString("actor", DefaultActorId(run));
        Player* player = ResolvePlayer(run, actorId);
        if (!player)
            return StepError(record, "actor is not in the world");

        // Orders mail products, tips and refunds to both sides (a fill reaches the requester, a bot fill any actor
        // that posted): cleanup discards every actor's open orders and deletes the letters the run brought.
        for (ActorState& actor : run.actors)
        {
            actor.ordersTouched = true;
            actor.mailTouched = true;
        }

        DCProfessionOrdersTest::Result result;
        if (action == "order_post")
            result = DCProfessionOrdersTest::PostOrder(player, step.GetUInt("spell"), step.GetUInt("tip", 0));
        else
        {
            auto const saved = run.vars.find(step.GetString("order"));
            if (saved == run.vars.end())
                return StepError(record, "no order saved as '" + step.GetString("order") + "'");

            uint32 const id = uint32(saved->second.number);
            record.values.Set("order", id);
            if (action == "order_fill")
                result = DCProfessionOrdersTest::FillOrder(player, id);
            else if (action == "order_cancel")
                result = DCProfessionOrdersTest::CancelOrder(player, id);
            else if (action == "order_bot_fill")
                result = DCProfessionOrdersTest::BotFillOrder(id);
            else if (action == "order_expire")
                result = DCProfessionOrdersTest::ExpireOrder(id);
            else
                return StepError(record, "unknown action '" + action + "'");
        }

        record.values.Set("code", result.code);
        record.values.Set("answer", result.message);
        if (result.ok && action == "order_post")
        {
            record.values.Set("order", result.id);
            if (step.Has("save_as"))
                run.vars[step.GetString("save_as")] = Value::Number(result.id);
        }

        std::string const expect = step.GetString("expect", "ok");
        if (result.code == expect)
            return Outcome::Pass;

        return StepFail(record, Acore::StringFormat("expected '{}', the board answered '{}': {}", expect, result.code,
            result.message));
    }

    Outcome Runner::StepForceMasterwork(Run& run, JsonValue const& step, StepRecord& record)
    {
        Player* player = ResolvePlayer(run, step.GetString("actor", DefaultActorId(run)));
        if (!player)
            return StepError(record, "actor is not in the world");

        if (!DCProfessionsTest::ForceMasterwork(player, step.GetBool("enabled", true)))
            return StepFail(record, "only a headless gameplay-test actor can have its Masterwork rolls forced");

        return Outcome::Pass;
    }

    Outcome Runner::StepForceKit(Run& run, JsonValue const& step, StepRecord& record)
    {
        Player* player = ResolvePlayer(run, step.GetString("actor", DefaultActorId(run)));
        if (!player)
            return StepError(record, "actor is not in the world");

        if (!DCProfessionsTest::ForceKit(player, step.GetBool("enabled", true)))
            return StepFail(record, "only a headless gameplay-test actor can have its profession kit rolls forced");

        return Outcome::Pass;
    }

    Outcome Runner::StepClearMail(Run& run, JsonValue const& step, StepRecord& record)
    {
        std::string const actorId = step.GetString("actor", DefaultActorId(run));
        Player* player = ResolvePlayer(run, actorId);
        ActorState* actor = FindActor(run, actorId);
        if (!player || !actor)
            return StepError(record, "actor is not in the world");

        actor->mailTouched = true;
        record.values.Set("deleted", DeleteMail(player, {}));
        return Outcome::Pass;
    }

    // A character keeps its achievements for good, so without this a test of them proves something only once.
    Outcome Runner::StepResetAchievements(Run& run, JsonValue const& step, StepRecord& record)
    {
        std::string const actorId = step.GetString("actor", DefaultActorId(run));
        ActorState const* actor = FindActor(run, actorId);
        Player* player = ResolvePlayer(run, actorId);
        if (!actor || !player)
            return StepError(record, "actor '" + actorId + "' is not in the world");
        if (!actor->headless)
            return StepError(record, "reset_achievements deletes all achievements: headless actors only");

        player->ResetAchievements();
        return Outcome::Pass;
    }

    // ------------------------------------------------------------------
    // Pet steps: pet_create, pet_dismiss, pet_call, pet_attack, and those of the stable
    // ------------------------------------------------------------------

    // A tamed pet of the actor's level without the hunt, made the way the Beastmaster makes one. It replaces every
    // pet the lab character still has, also one an interrupted run left behind.
    Outcome Runner::StepPetCreate(Run& run, JsonValue const& step, StepRecord& record)
    {
        std::string const actorId = step.GetString("actor", DefaultActorId(run));
        ActorState* actor = FindActor(run, actorId);
        Player* player = ResolvePlayer(run, actorId);
        if (!actor || !player)
            return StepError(record, "actor '" + actorId + "' is not in the world");
        if (!actor->headless)
            return StepError(record, "pet_create deletes the pets the character has: headless actors only");
        if (!player->IsClass(CLASS_HUNTER, CLASS_CONTEXT_PET))
            return StepError(record, "pet_create needs a hunter");

        uint32 const entry = step.GetUInt("entry");
        if (!sObjectMgr->GetCreatureTemplate(entry)->IsTameable(player->CanTameExoticPets()))
            return StepFail(record, "an exotic beast needs the Beast Mastery talent");

        actor->petsTouched = true;
        record.values.Set("deleted", DeletePets(player));

        Pet* pet = player->CreatePet(entry);
        if (!pet)
            return StepFail(record, "the pet could not be created");

        record.values.Set("guid", pet->GetGUID().ToString());
        record.values.Set("name", pet->GetName());
        record.values.Set("level", pet->GetLevel());
        return Outcome::Pass;
    }

    // What Tame Beast does at the end of its cast, with a beast the scenario has spawned.
    Outcome Runner::StepPetTame(Run& run, JsonValue const& step, StepRecord& record)
    {
        std::string const actorId = step.GetString("actor", DefaultActorId(run));
        ActorState* actor = FindActor(run, actorId);
        Player* player = ResolvePlayer(run, actorId);
        Unit* beast = ResolveUnit(run, step.GetString("target"));
        if (!actor || !player || !beast)
            return StepError(record, "'" + actorId + "' or the beast is not in the world");
        if (!actor->headless)
            return StepError(record, "pet_tame touches the pets the character has: headless actors only");
        if (step.GetBool("keep", false) && player->GetPetStable() && player->GetPetStable()->CurrentPet)
            return StepFail(record, "the actor has a pet already, and \"keep\" says not to delete it");
        Creature const* creature = beast->ToCreature();
        if (!creature || !creature->GetCreatureTemplate()->IsTameable(player->CanTameExoticPets()))
            return StepFail(record, "the target is no beast this character can tame");

        actor->petsTouched = true;
        if (!step.GetBool("keep", false))
            record.values.Set("deleted", DeletePets(player));

        // This spell takes the target of the channel that casts it, so it has to be told
        constexpr uint32 SPELL_TAME_BEAST_EFFECT = 13481;
        SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(SPELL_TAME_BEAST_EFFECT);
        if (!spellInfo)
            return StepError(record, "spell 13481 is missing");

        SpellCastTargets targets;
        targets.SetUnitTarget(beast);
        targets.SetObjectTargetChannel(beast->GetGUID());
        record.values.Set("cast_result",
            uint32(player->CastSpell(targets, spellInfo, nullptr, TRIGGERED_FULL_MASK)));
        return ResolveUnit(run, actorId + std::string(PET_REFERENCE)) ? Outcome::Pass :
            StepFail(record, "the beast was not tamed");
    }

    // What the hunter's Dismiss Pet does at the end of its cast.
    Outcome Runner::StepPetDismiss(Run& run, JsonValue const& step, StepRecord& record)
    {
        Player* player = ResolvePlayer(run, step.GetString("actor", DefaultActorId(run)));
        if (!player)
            return StepError(record, "actor is not in the world");

        Pet* pet = player->GetPet();
        if (!pet)
            return StepFail(record, "the actor has no pet out");

        player->RemovePet(pet, PET_SAVE_NOT_IN_SLOT);
        return Outcome::Pass;
    }

    // Passes when the pet is loaded, so the step's duration is the time a player waits for it.
    Outcome Runner::StepPetCall(Run& run, JsonValue const& step, StepRecord& record)
    {
        std::string const actorId = step.GetString("actor", DefaultActorId(run));
        Player* player = ResolvePlayer(run, actorId);
        if (!player)
            return StepError(record, "actor '" + actorId + "' is not in the world");

        if (!run.scratch.issued)
        {
            if (player->GetPet())
                return StepFail(record, "the actor already has a pet out");

            SpellCastResult const result = player->CastSpell(player, step.GetUInt("spell", SPELL_CALL_PET), true);
            record.values.Set("cast_result", uint32(result));
            if (result != SPELL_CAST_OK)
                return StepFail(record, "the call was refused");

            run.scratch.issued = true;
        }

        return ResolveUnit(run, actorId + std::string(PET_REFERENCE)) ? Outcome::Pass : Outcome::Running;
    }

    // The request a click on the pet bar's Attack button sends.
    Outcome Runner::StepPetAttack(Run& run, JsonValue const& step, StepRecord& record)
    {
        std::string const actorId = step.GetString("actor", DefaultActorId(run));
        Player* player = ResolvePlayer(run, actorId);
        Unit* pet = ResolveUnit(run, actorId + std::string(PET_REFERENCE));
        if (!player || !pet)
            return StepError(record, "'" + actorId + std::string(PET_REFERENCE) + "' is not in the world");

        Unit* target = ResolveUnit(run, step.GetString("target"));
        if (!target)
            return StepError(record, "target '" + step.GetString("target") + "' is not in the world");

        WorldPacket packet(CMSG_PET_ACTION, 8 + 4 + 8);
        packet << pet->GetGUID();
        packet << uint32(MAKE_UNIT_ACTION_BUTTON(COMMAND_ATTACK, ACT_COMMAND));
        packet << target->GetGUID();
        player->GetSession()->HandlePetAction(packet);

        bool const attacks = pet->GetVictim() == target;
        bool const wantAttack = step.GetString("expect", "ok") != "fail";
        record.values.Set("attacks", attacks);
        if (attacks == wantAttack)
            return Outcome::Pass;
        return StepFail(record, wantAttack ? "the pet did not take the target" :
            "the pet took the target, a refusal was expected");
    }

    // One request of the stable window, without the window: "stable" is the slot, "code" the answer that is expected
    // (DCPets::StableAnswer, 0 = done). Taking and calling a pet pass when it is loaded.
    Outcome Runner::StepPetStable(Run& run, JsonValue const& step, StepRecord& record)
    {
        std::string const actorId = step.GetString("actor", DefaultActorId(run));
        ActorState* actor = FindActor(run, actorId);
        Player* player = ResolvePlayer(run, actorId);
        if (!actor || !player)
            return StepError(record, "actor '" + actorId + "' is not in the world");
        if (!actor->headless)
            return StepError(record, record.action + " changes the pets the character has: headless actors only");

        if (!run.scratch.issued)
        {
            actor->petsTouched = true;

            uint32 const slot = step.GetUInt("stable");
            PetStable const* stable = player->GetPetStable();
            uint32 const petNumber = slot && stable && stable->StabledPets[slot - 1] ?
                stable->StabledPets[slot - 1]->PetNumber : 0;

            uint32 code = uint32(PetStableResult::Ok);
            if (record.action == "pet_stable_open")
                DCPets::RollForStable(player);
            else if (record.action == "pet_stable_give")
            {
                PetStable::PetInfo pet;
                pet.CreatureId = step.GetUInt("entry");
                pet.Level = player->GetLevel();

                DarkChaos::PetIdentity identity;
                identity.Origin = DarkChaos::PetOrigin::Given;
                code = uint32(DCPets::GivePetToStable(player, pet, identity, DarkChaos::PetLogEvent::Given) ?
                    PetStableResult::Ok : PetStableResult::NoFreeSlot);
            }
            else if (record.action == "pet_stable_store")
                code = uint32(player->StorePetInStable());
            else if (record.action == "pet_stable_take")
                code = uint32(player->TakePetFromStable(petNumber));
            else if (record.action == "pet_stable_release")
                code = DCPets::ReleaseStabledPet(player, petNumber);
            else if (record.action == "pet_favourite")
                code = DCPets::SetFavourite(player, petNumber, step.GetBool("on", true));
            else
                code = DCPets::CallFavourite(player, petNumber);

            uint32 const wanted = step.GetUInt("code");
            record.values.Set("code", code);

            // Stored a moment ago: the window asks again as well
            if (code == uint32(PetStableResult::Busy) && code != wanted)
            {
                record.message = "the pet was stored a moment ago";
                return Outcome::Running;
            }

            if (code != wanted)
                return StepFail(record, Acore::StringFormat("answer {}, expected {}", code, wanted));
            if (code || (record.action != "pet_stable_take" && record.action != "pet_call_favourite"))
                return Outcome::Pass;

            record.message.clear();
            run.scratch.issued = true;
        }

        return ResolveUnit(run, actorId + std::string(PET_REFERENCE)) ? Outcome::Pass : Outcome::Running;
    }

    // The pet's temperament, quirks and size: set, rolled again, or taken from the character as for a bot. And the
    // command Move To, without the spell in front of it.
    Outcome Runner::StepPetTraits(Run& run, JsonValue const& step, StepRecord& record)
    {
        std::string const actorId = step.GetString("actor", DefaultActorId(run));
        ActorState* actor = FindActor(run, actorId);
        Player* player = ResolvePlayer(run, actorId);
        if (!actor || !player)
            return StepError(record, "actor '" + actorId + "' is not in the world");
        if (!actor->headless)
            return StepError(record, record.action + " changes the pets the character has: headless actors only");

        actor->petsTouched = true;
        if (record.action == "pet_as_bot")
        {
            DC::GameplayTest::SetPetsOfABot(player, step.GetBool("enabled", true));
            return Outcome::Pass;
        }

        Unit* unit = ResolveUnit(run, actorId + std::string(PET_REFERENCE));
        Pet* pet = unit ? unit->ToPet() : nullptr;
        if (!pet)
            return StepError(record, "'" + actorId + std::string(PET_REFERENCE) + "' is not in the world");

        if (record.action == "pet_move_to")
        {
            bool const goes = DCPets::SendPetTo(pet, float(step.GetNumber("x")), float(step.GetNumber("y")),
                float(step.GetNumber("z")));
            return goes ? Outcome::Pass : StepFail(record, "the pet has no way there");
        }

        if (record.action == "pet_spend_talents")
        {
            uint8 points = 0;
            do
            {
                points = pet->GetFreeTalentPoints();
                for (TalentEntry const* talent : sTalentStore)
                    for (uint32 rank = 0; rank < MAX_PET_TALENT_RANK; ++rank)
                        if (talent->RankID[rank])
                            player->LearnPetTalent(pet->GetGUID(), talent->TalentID, rank);
            } while (points > pet->GetFreeTalentPoints());

            record.values.Set("spent", pet->m_usedTalentCount);
            return points ? StepFail(record, Acore::StringFormat("{} points are left", points)) : Outcome::Pass;
        }

        if (record.action == "pet_learn_talent")
        {
            // Both ranks of one talent, or a refusal ("refused": true), as the talent of another family has to be
            uint32 const talentId = step.GetUInt("talent");
            TalentEntry const* talent = sTalentStore.LookupEntry(talentId);
            if (!talent)
                return StepError(record, Acore::StringFormat("there is no talent {}", talentId));

            uint32 known = 0;
            for (uint32 rank = 0; rank < MAX_PET_TALENT_RANK; ++rank)
                if (talent->RankID[rank])
                {
                    player->LearnPetTalent(pet->GetGUID(), talentId, rank);
                    known += pet->HasSpell(talent->RankID[rank]) ? rank + 1 : 0;
                }

            record.values.Set("known", known);
            return (known > 0) != step.GetBool("refused", false) ? Outcome::Pass :
                StepFail(record, known ? "the pet learned it" : "the pet did not learn it");
        }

        if (record.action == "pet_reroll" || record.action == "pet_set_name" || record.action == "pet_set_glow")
        {
            uint32 const code = record.action == "pet_reroll" ? DCPets::Reroll(player) :
                record.action == "pet_set_name" ? DCPets::SetName(player, step.GetString("name")) :
                DCPets::SetGlow(player, step.GetBool("enabled", true));
            uint32 const wanted = step.GetUInt("code");
            record.values.Set("code", code);
            return code == wanted ? Outcome::Pass :
                StepFail(record, Acore::StringFormat("answer {}, expected {}", code, wanted));
        }

        DarkChaos::PetTraits traits;
        traits.Nature = uint8(step.GetUInt("nature"));
        traits.Quirk1 = uint8(step.GetUInt("quirk"));
        traits.Quirk2 = uint8(step.GetUInt("quirk2"));
        traits.SizePct = uint8(step.GetUInt("size_pct", 100));
        traits.BondLevel = uint8(step.GetUInt("bond_level"));
        traits.FavouriteFood = uint8(step.GetUInt("food"));
        return DCPets::SetTraits(player, pet, traits) ? Outcome::Pass :
            StepFail(record, "a number that is not there, or the identity is turned off");
    }

    // Onto a ship or zeppelin and off it again, by the movement a client sends. "board_ship" waits until the ship is near
    // the actor. "leave_ship" steps off where the ship is.
    Outcome Runner::StepShip(Run& run, JsonValue const& step, StepRecord& record)
    {
        std::string const actorId = step.GetString("actor", DefaultActorId(run));
        ActorState* actor = FindActor(run, actorId);
        Player* player = ResolvePlayer(run, actorId);
        if (!actor || !player)
            return StepError(record, "actor '" + actorId + "' is not in the world");
        if (!actor->headless)
            return StepError(record, record.action + " moves the character without its client: headless actors only");

        MovementInfo info = player->m_movementInfo;
        info.guid = player->GetGUID();
        info.time = getMSTime();
        info.pos.Relocate(player->GetPosition());
        if (record.action == "leave_ship")
        {
            if (!player->GetTransport())
                return StepFail(record, "the actor is on no ship");

            info.RemoveMovementFlag(MOVEMENTFLAG_ONTRANSPORT);
            info.transport.Reset();
            player->GetSession()->HandleMoverRelocation(info, player);
            return player->GetTransport() ? StepFail(record, "the actor is still aboard") : Outcome::Pass;
        }

        uint32 const entry = step.GetUInt("entry");
        float const range = float(step.GetNumber("range", 60.0));
        Transport* ship = nullptr;
        for (Transport* transport : player->GetMap()->GetAllTransports())
            if (transport->GetEntry() == entry && transport->IsMotionTransport())
                ship = transport;

        if (!ship || !ship->IsInWorld() || player->GetExactDist2d(ship) > range)
        {
            record.message = ship ? Acore::StringFormat("the ship is {:.0f} yards away", player->GetExactDist2d(ship)) :
                Acore::StringFormat("ship {} is not on this map", entry);
            return Outcome::Running;
        }

        record.message.clear();
        info.pos.Relocate(ship->GetPosition());
        info.AddMovementFlag(MOVEMENTFLAG_ONTRANSPORT);
        info.transport.guid = ship->GetGUID();
        info.transport.pos.Relocate(0.0f, 0.0f, 0.0f, 0.0f);
        player->GetSession()->HandleMoverRelocation(info, player);
        return player->GetTransport() == ship ? Outcome::Pass : StepFail(record, "the ship did not take the actor");
    }

    // The request a right click on a spell of the pet bar sends
    Outcome Runner::StepPetAutocast(Run& run, JsonValue const& step, StepRecord& record)
    {
        std::string const actorId = step.GetString("actor", DefaultActorId(run));
        Player* player = ResolvePlayer(run, actorId);
        Unit* unit = ResolveUnit(run, actorId + std::string(PET_REFERENCE));
        Pet const* pet = unit ? unit->ToPet() : nullptr;
        if (!player || !pet)
            return StepError(record, "'" + actorId + std::string(PET_REFERENCE) + "' is not in the world");

        WorldPacket packet(CMSG_PET_SPELL_AUTOCAST);
        WorldPackets::Pet::PetSpellAutocast request(std::move(packet));
        request.PetGUID = pet->GetGUID();
        request.SpellID = step.GetUInt("spell");
        request.AutocastEnabled = step.GetBool("enabled", true);
        player->GetSession()->HandlePetSpellAutocastOpcode(request);
        return HasAutocast(pet, request.SpellID) == request.AutocastEnabled ? Outcome::Pass :
            StepFail(record, "the pet does not know the spell, or it cannot be on autocast");
    }

    // Feed Pet with one of these items from the bags, as a client casts it
    Outcome Runner::StepPetFeed(Run& run, JsonValue const& step, StepRecord& record)
    {
        std::string const actorId = step.GetString("actor", DefaultActorId(run));
        ActorState* actor = FindActor(run, actorId);
        Player* player = ResolvePlayer(run, actorId);
        if (!actor || !player)
            return StepError(record, "actor '" + actorId + "' is not in the world");

        uint32 const entry = step.GetUInt("item");
        if (!player->HasItemCount(entry))
        {
            if (!player->AddItem(entry, 1))
                return StepFail(record, "the item could not be added");
            ++actor->addedItems[entry];
        }

        Item* food = player->GetItemByEntry(entry);
        if (!food)
            return StepFail(record, "the item is not in the bags");

        constexpr uint32 SPELL_FEED_PET = 6991;
        player->RemoveSpellCooldown(SPELL_FEED_PET);
        SpellCastTargets targets;
        targets.SetItemTarget(food);
        uint32 const before = player->GetItemCount(entry);
        uint32 const code = uint32(player->CastSpell(targets, sSpellMgr->GetSpellInfo(SPELL_FEED_PET), nullptr));
        uint32 const eaten = before - player->GetItemCount(entry);
        uint32& added = actor->addedItems[entry];
        added -= std::min(added, eaten);

        uint32 const wanted = step.GetUInt("code", uint32(SPELL_CAST_OK));
        record.values.Set("code", code);
        record.values.Set("eaten", eaten);
        if (code != wanted)
            return StepFail(record, Acore::StringFormat("cast result {}, expected {}", code, wanted));
        return eaten == (wanted == uint32(SPELL_CAST_OK) ? 1u : 0u) ? Outcome::Pass :
            StepFail(record, "the food was not eaten, or eaten though it was refused");
    }

    uint32 DeletePets(Player* player)
    {
        DCPets::ClearCallCooldown(player);

        uint32 deleted = 0;
        if (Pet* pet = player->GetPet())
        {
            player->RemovePet(pet, PET_SAVE_AS_DELETED);
            ++deleted;
        }
        player->SetTemporaryUnsummonedPetNumber(0);

        PetStable* stable = player->GetPetStable();
        if (!stable)
            return deleted;

        std::vector<uint32> stored;
        if (stable->CurrentPet)
            stored.push_back(stable->CurrentPet->PetNumber);
        for (Optional<PetStable::PetInfo> const& pet : stable->StabledPets)
            if (pet)
                stored.push_back(pet->PetNumber);
        for (PetStable::PetInfo const& pet : stable->UnslottedPets)
            stored.push_back(pet.PetNumber);

        for (uint32 petNumber : stored)
            deleted += player->DeletePet(petNumber);

        return deleted;
    }

    uint32 DeleteMail(Player* player, std::set<uint32> const& keep)
    {
        uint32 deleted = 0;
        for (Mail* mail : player->GetMails())
        {
            if (mail->state == MAIL_STATE_DELETED || keep.count(mail->messageID))
                continue;

            mail->state = MAIL_STATE_DELETED;
            sMailMgr->OnMailDeleted(player->GetGUID().GetCounter());
            ++deleted;
        }

        if (deleted)
            player->m_mailsUpdated = true;

        return deleted;
    }

    std::set<uint32> MailIds(Player const* player)
    {
        std::set<uint32> ids;
        for (Mail const* mail : player->GetMails())
            if (mail->state != MAIL_STATE_DELETED)
                ids.insert(mail->messageID);

        return ids;
    }
}
