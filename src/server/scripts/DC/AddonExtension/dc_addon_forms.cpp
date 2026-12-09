/*
 * Dark Chaos - Shapeshift Form Customization Addon Integration
 * ============================================================
 *
 * FORMS feature (part of the COLL / DC-Collection module): lets druids (and,
 * later, shaman ghost wolf) pick an alternate creature display for each of
 * their shapeshift forms - retail "barbershop forms" style.
 *
 * Data model:
 *   - Catalog ......... world table `dc_shapeshift_form_skins` (form, race,
 *                       model, name). The "standard" client models are seeded
 *                       here; custom/unlockable skins can be added later.
 *   - Player choice ... characters table `dc_character_shapeshift_form`
 *                       (guid, form, model). One pick per form.
 *
 * The engine consults the picks via a provider callback registered on
 * ObjectMgr (see ObjectMgr::GetModelForShapeshift). The picks are cached in
 * memory per logged-in character so the hot display-resolution path never
 * touches the DB.
 *
 * Pseudo-forms (ride the same catalog/picks/opcodes/UI as real forms):
 *   240-243 ... shaman totem element slots, applied by Totem.cpp.
 *   250-254 ... warlock demons (Imp, Voidwalker, Succubus, Felhunter,
 *               Felguard), and 255 the death knight ghoul, applied to the
 *               summoned pet by the display hooks at the bottom of this file. Only the native look is replaced;
 *               transform auras still win, and the pet row keeps saving the
 *               native display, so clearing a pick restores it.
 *
 * Opcodes (Module::COLLECTION):
 *   CMSG_GET_FORMS  -> SMSG_FORMS_DATA
 *   CMSG_SET_FORM   -> SMSG_FORM_RESULT (+ SMSG_FORMS_DATA)
 *   CMSG_RESET_FORM -> SMSG_FORM_RESULT (+ SMSG_FORMS_DATA)
 *
 * Copyright (C) 2025 Dark Chaos Development Team
 */

#include "dc_addon_namespace.h"
#include "Config.h"
#include "DatabaseEnv.h"
#include "Log.h"
#include "ObjectAccessor.h"
#include "ObjectMgr.h"
#include "Opcodes.h"
#include "Pet.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "SharedDefines.h"
#include "UnitDefines.h"
#include "WorldPacket.h"
#include "WorldSession.h"

#include <algorithm>
#include <map>
#include <mutex>
#include <shared_mutex>
#include <unordered_map>
#include <vector>

namespace DCAddon
{
namespace Forms
{
    using ObjectGuidLow = uint32;

    // Totem element slots exposed as pseudo-form ids so they ride the same
    // catalog/picks/opcodes/UI as real shapeshift forms. The display is applied
    // by Totem.cpp (which queries the override with these ids), not by
    // GetModelForShapeshift. 240 + slotIndex (slotIndex = summon slot - FIRE).
    constexpr uint8 FORM_TOTEM_FIRE  = 240;
    constexpr uint8 FORM_TOTEM_EARTH = 241;
    constexpr uint8 FORM_TOTEM_WATER = 242;
    constexpr uint8 FORM_TOTEM_AIR   = 243;

    // Warlock demons exposed as pseudo-form ids. The pick is applied to the
    // summoned pet (see FormsDemonUnitScript / FormsDemonPetScript), keyed by
    // the pet's creature entry.
    constexpr uint8 FORM_DEMON_IMP        = 250;
    constexpr uint8 FORM_DEMON_VOIDWALKER = 251;
    constexpr uint8 FORM_DEMON_SUCCUBUS   = 252;
    constexpr uint8 FORM_DEMON_FELHUNTER  = 253;
    constexpr uint8 FORM_DEMON_FELGUARD   = 254;
    // The death knight's ghoul, the same way (Ascension's "Blood Soaked Vellum" skins). Only the permanent ghoul
    // (Master of Ghouls) is a Pet; the talentless Raise Dead ghoul is a guardian and keeps its own look.
    constexpr uint8 FORM_DK_GHOUL         = 255;

    // Creature entries from PetDefines.h (NPCEntries).
    static uint8 DemonFormForEntry(uint32 entry)
    {
        switch (entry)
        {
            case NPC_IMP:         return FORM_DEMON_IMP;
            case NPC_VOIDWALKER:  return FORM_DEMON_VOIDWALKER;
            case NPC_SUCCUBUS:    return FORM_DEMON_SUCCUBUS;
            case NPC_FELHUNTER:   return FORM_DEMON_FELHUNTER;
            case NPC_FELGUARD:    return FORM_DEMON_FELGUARD;
            case NPC_RISEN_GHOUL: return FORM_DK_GHOUL;
            default:              return 0;
        }
    }

    // Pseudo-forms worn by a summoned pet rather than by the player
    static bool IsDemonForm(uint8 form)
    {
        return (form >= FORM_DEMON_IMP && form <= FORM_DEMON_FELGUARD) || form == FORM_DK_GHOUL;
    }

    // --- Catalog (world, read-only after load) ------------------------------
    struct SkinRow
    {
        uint32 model = 0;
        std::string name;
    };

    using FormRaceKey = std::pair<uint8 /*form*/, uint8 /*race*/>;

    static std::map<FormRaceKey, std::vector<SkinRow>> s_catalog;
    static std::map<FormRaceKey, uint32> s_catalogDefault; // is_default model per (form,race)
    static bool s_loaded = false; // catalog loaded lazily once DB is up

    // --- Per-character picks (mutable, guarded) -----------------------------
    static std::unordered_map<ObjectGuidLow, std::map<uint8, uint32>> s_picks;
    static std::shared_mutex s_picksMutex;

    // ------------------------------------------------------------------------
    // Form -> class gating. Tauren can be both druid and shaman, so we cannot
    // rely on race alone to decide which forms to offer.
    // ------------------------------------------------------------------------
    static uint8 ClassForForm(uint8 form)
    {
        switch (form)
        {
            case FORM_TREE:
            case FORM_CAT:
            case FORM_TRAVEL:
            case FORM_AQUA:
            case FORM_BEAR:
            case FORM_DIREBEAR:
            case FORM_FLIGHT_EPIC:
            case FORM_FLIGHT:
            case FORM_MOONKIN:
                return CLASS_DRUID;
            case FORM_GHOSTWOLF:
            case FORM_TOTEM_FIRE:
            case FORM_TOTEM_EARTH:
            case FORM_TOTEM_WATER:
            case FORM_TOTEM_AIR:
                return CLASS_SHAMAN;
            case FORM_METAMORPHOSIS:
            case FORM_DEMON_IMP:
            case FORM_DEMON_VOIDWALKER:
            case FORM_DEMON_SUCCUBUS:
            case FORM_DEMON_FELHUNTER:
            case FORM_DEMON_FELGUARD:
                return CLASS_WARLOCK;
            case FORM_DK_GHOUL:
                return CLASS_DEATH_KNIGHT;
            default:
                return 0;
        }
    }

    static char const* DefaultFormName(uint8 form)
    {
        switch (form)
        {
            case FORM_TREE:        return "Tree of Life";
            case FORM_CAT:         return "Cat Form";
            case FORM_TRAVEL:      return "Travel Form";
            case FORM_AQUA:        return "Aquatic Form";
            case FORM_BEAR:        return "Bear Form";
            case FORM_DIREBEAR:    return "Dire Bear Form";
            case FORM_FLIGHT_EPIC: return "Swift Flight Form";
            case FORM_FLIGHT:      return "Flight Form";
            case FORM_MOONKIN:     return "Moonkin Form";
            case FORM_GHOSTWOLF:   return "Ghost Wolf";
            case FORM_METAMORPHOSIS: return "Metamorphosis";
            case FORM_TOTEM_FIRE:  return "Fire Totem";
            case FORM_TOTEM_EARTH: return "Earth Totem";
            case FORM_TOTEM_WATER: return "Water Totem";
            case FORM_TOTEM_AIR:   return "Air Totem";
            case FORM_DEMON_IMP:        return "Imp";
            case FORM_DEMON_VOIDWALKER: return "Voidwalker";
            case FORM_DEMON_SUCCUBUS:   return "Succubus";
            case FORM_DEMON_FELHUNTER:  return "Felhunter";
            case FORM_DEMON_FELGUARD:   return "Felguard";
            case FORM_DK_GHOUL:         return "Ghoul";
            default:               return "Form";
        }
    }

    static bool ClassHasForms(uint8 playerClass)
    {
        return playerClass == CLASS_DRUID || playerClass == CLASS_SHAMAN
            || playerClass == CLASS_WARLOCK || playerClass == CLASS_DEATH_KNIGHT;
    }

    // Tables are created by SQL migrations under data/sql/updates/pending_*
    // (dc_shapeshift_form_skins in world, dc_character_shapeshift_form in
    // characters). This module never creates them at runtime.
    static bool LoadCatalog()
    {
        s_catalog.clear();
        s_catalogDefault.clear();

        QueryResult result = WorldDatabase.Query(
            "SELECT form, race, model, name, is_default FROM dc_shapeshift_form_skins "
            "ORDER BY form, race, sort_order, model");

        uint32 count = 0;
        if (result)
        {
            do
            {
                Field* fields = result->Fetch();
                uint8 form = fields[0].Get<uint8>();
                uint8 race = fields[1].Get<uint8>();
                uint32 model = fields[2].Get<uint32>();
                std::string name = fields[3].Get<std::string>();
                bool isDefault = fields[4].Get<uint8>() != 0;

                if (name.empty())
                    name = "Model " + std::to_string(model);

                FormRaceKey key(form, race);
                s_catalog[key].push_back({ model, name });
                if (isDefault)
                    s_catalogDefault[key] = model;
                ++count;
            } while (result->NextRow());
        }

        LOG_INFO("server.loading", ">> Loaded {} DC shapeshift form skins", count);
        return result != nullptr;
    }

    // Load the catalog into memory on first runtime use. This must NOT run at
    // AddSC/script-registration time: the WorldDatabase synchronous connection
    // pool is not open yet then, so a sync Query divides by zero in
    // DatabaseWorkerPool::GetFreeConnection (SIGFPE). All callers run from world
    // hooks/handlers, where the DB is fully up and the migration tables exist.
    static void EnsureLoaded()
    {
        if (s_loaded)
            return;
        if (LoadCatalog()) // latch only once the table was actually read
            s_loaded = true;
    }

    static bool CatalogHasSkin(uint8 form, uint8 race, uint32 model)
    {
        // race 0 rows are universal (offered to any druid/shaman).
        for (uint8 r : { race, uint8(0) })
        {
            auto it = s_catalog.find(FormRaceKey(form, r));
            if (it == s_catalog.end())
                continue;
            for (SkinRow const& s : it->second)
                if (s.model == model)
                    return true;
        }
        return false;
    }

    // ------------------------------------------------------------------------
    // Pick cache helpers
    // ------------------------------------------------------------------------
    static uint32 GetPick(ObjectGuidLow guid, uint8 form)
    {
        std::shared_lock<std::shared_mutex> lock(s_picksMutex);
        auto it = s_picks.find(guid);
        if (it == s_picks.end())
            return 0;
        auto f = it->second.find(form);
        return f != it->second.end() ? f->second : 0;
    }

    static void SetPick(ObjectGuidLow guid, uint8 form, uint32 model)
    {
        std::unique_lock<std::shared_mutex> lock(s_picksMutex);
        if (model)
            s_picks[guid][form] = model;
        else
        {
            auto it = s_picks.find(guid);
            if (it != s_picks.end())
                it->second.erase(form);
        }
    }

    // ------------------------------------------------------------------------
    // Warlock demon skins
    // ------------------------------------------------------------------------
    // The pick for a summoned warlock demon or death knight ghoul, or 0 when the pet is none of them, its owner is
    // not of the pet's class, or no pick is stored.
    static uint32 GetDemonSkin(Pet const* pet)
    {
        if (!pet || pet->getPetType() != SUMMON_PET)
            return 0;

        uint8 form = DemonFormForEntry(pet->GetEntry());
        if (!form)
            return 0;

        Player const* owner = pet->GetOwner();
        if (!owner || owner->getClass() != ClassForForm(form))
            return 0;

        return GetPick(owner->GetGUID().GetCounter(), form);
    }

    // Re-resolve the player's current demon display. RestoreDisplayId keeps
    // transform auras on top and otherwise falls back to SetDisplayId(native),
    // which FormsDemonUnitScript turns into the pick (or leaves native when
    // the pick was cleared).
    static void RefreshDemon(Player* player)
    {
        Pet* pet = player ? player->GetPet() : nullptr;
        if (!pet || !pet->IsInWorld() || !DemonFormForEntry(pet->GetEntry()))
            return;

        pet->RestoreDisplayId();
    }

    // Picks load asynchronously at login, so a pet resummoned at login (or a
    // shapeshift saved through logout) can already show the stock look. Runs
    // from the DC query-callback tick on the world thread, outside map updates.
    static void RefreshAfterPicksLoaded(ObjectGuidLow guid)
    {
        Player* player = ObjectAccessor::FindPlayerByLowGUID(guid);
        if (!player || !player->IsInWorld())
            return;

        ShapeshiftForm form = player->GetShapeshiftForm();
        if (form != FORM_NONE && GetPick(guid, uint8(form)))
            player->RestoreDisplayId();

        RefreshDemon(player);
    }

    static void LoadPicksFor(ObjectGuidLow guid)
    {
        // Async load so the login handler never blocks the world thread; the
        // pick cache is mutex-guarded, so the continuation just swaps it in.
        DCAddon::EnqueueQueryCallback(CharacterDatabase.AsyncQuery(Acore::StringFormat(
            "SELECT form, model FROM dc_character_shapeshift_form WHERE guid = {}", guid))
            .WithCallback([guid](QueryResult result)
        {
            std::map<uint8, uint32> picks;
            if (result)
            {
                do
                {
                    Field* fields = result->Fetch();
                    picks[fields[0].Get<uint8>()] = fields[1].Get<uint32>();
                } while (result->NextRow());
            }

            bool const hasPicks = !picks.empty();
            {
                std::unique_lock<std::shared_mutex> lock(s_picksMutex);
                if (hasPicks)
                    s_picks[guid] = std::move(picks);
                else
                    s_picks.erase(guid);
            }

            if (hasPicks)
                RefreshAfterPicksLoaded(guid);
        }));
    }

    static void UnloadPicksFor(ObjectGuidLow guid)
    {
        std::unique_lock<std::shared_mutex> lock(s_picksMutex);
        s_picks.erase(guid);
    }

    // ------------------------------------------------------------------------
    // Outgoing payloads
    // ------------------------------------------------------------------------
    // Form creature-cache pre-warm (the zero-DLL form texture fix).
    //
    // Forms are pure CreatureDisplayInfo display ids with no backing creature, so
    // Model:SetCreature (which textures, but needs a cached creature) and the
    // missing Model:SetDisplayInfo both fail, and SetModel(path) renders white. We
    // therefore push an (unsolicited) SMSG_CREATURE_QUERY_RESPONSE for a SYNTHETIC
    // creature entry (FORM_PREWARM_ENTRY_BASE + displayId) whose Modelid1 is the
    // form display. The client caches entry->display, and FormFrame then renders
    // the form TEXTURED via SetCreature(FORM_PREWARM_ENTRY_BASE + displayId) -- the
    // exact mechanism that already textures not-yet-collected pets. The entry is
    // synthetic (no creature_template needed, so no schema-drift risk); rendering is
    // client-side only. FormFrame keeps SetModel(path) as a fallback, so a miss just
    // yields today's white shape (no regression).
    //
    // Must match FORM_PREWARM_ENTRY_BASE in DC-Collection/UI/FormFrame.lua.
    static constexpr uint32 FORM_PREWARM_ENTRY_BASE = 0x40000000u;

    static void SendFabricatedFormCreature(WorldSession* session, uint32 displayId)
    {
        if (!session || !displayId)
            return;

        // Field order mirrors WorldSession::HandleCreatureQueryOpcode so the client
        // parses it identically and caches entry -> Modelid1(displayId).
        WorldPacket data(SMSG_CREATURE_QUERY_RESPONSE, 100);
        data << uint32(FORM_PREWARM_ENTRY_BASE + displayId);    // synthetic entry
        data << std::string("Form");                            // Name
        data << uint8(0) << uint8(0) << uint8(0);               // name2/3/4
        data << std::string("");                                // Title
        data << std::string("");                                // IconName
        data << uint32(0);                                      // type_flags
        data << uint32(0);                                      // type
        data << uint32(0);                                      // family
        data << uint32(0);                                      // rank
        data << uint32(0);                                      // KillCredit[0]
        data << uint32(0);                                      // KillCredit[1]
        data << uint32(displayId);                              // Modelid1
        data << uint32(0);                                      // Modelid2
        data << uint32(0);                                      // Modelid3
        data << uint32(0);                                      // Modelid4
        data << float(1.0f);                                    // ModHealth
        data << float(1.0f);                                    // ModMana
        data << uint8(0);                                       // RacialLeader
        for (uint8 i = 0; i < 6; ++i)                           // MAX_CREATURE_QUEST_ITEMS
            data << uint32(0);
        data << uint32(0);                                      // movementId
        session->SendPacket(&data);
    }

    static void SendFormsData(Player* player)
    {
        if (!player)
            return;

        uint8 playerClass = player->getClass();
        uint8 race = player->getRace();
        ObjectGuidLow guid = player->GetGUID().GetCounter();

        bool const prewarm = sConfigMgr->GetOption<bool>(
            "DCCollection.Forms.PreWarmCreatureCacheOnDefinitions", false);
        std::vector<uint32> prewarmDisplays;

        JsonValue forms;
        forms.SetArray();

        bool available = false;
        if (ClassHasForms(playerClass))
        {
            // Merge this race's skins with the universal race-0 catalog so a
            // player sees their own race skins plus all cross-race options.
            std::map<uint8, std::vector<SkinRow>> byForm;
            for (auto const& [key, skins] : s_catalog)
            {
                if (key.second != race && key.second != 0)
                    continue;
                if (ClassForForm(key.first) != playerClass)
                    continue;
                auto& dst = byForm[key.first];
                dst.insert(dst.end(), skins.begin(), skins.end());
            }

            for (auto const& [form, skins] : byForm)
            {
                if (skins.empty())
                    continue;

                available = true;

                JsonValue entry;
                entry.SetObject();
                entry.Set("form", JsonValue(static_cast<int32>(form)));
                entry.Set("name", JsonValue(std::string(DefaultFormName(form))));

                uint32 def = 0;
                auto defIt = s_catalogDefault.find(FormRaceKey(form, race));
                if (defIt == s_catalogDefault.end())
                    defIt = s_catalogDefault.find(FormRaceKey(form, 0));
                if (defIt != s_catalogDefault.end())
                    def = defIt->second;
                entry.Set("default", JsonValue(static_cast<int32>(def)));
                entry.Set("current", JsonValue(static_cast<int32>(GetPick(guid, form))));

                JsonValue skinArr;
                skinArr.SetArray();
                for (SkinRow const& s : skins)
                {
                    if (prewarm)
                        prewarmDisplays.push_back(s.model);

                    JsonValue skin;
                    skin.SetObject();
                    skin.Set("model", JsonValue(static_cast<int32>(s.model)));
                    skin.Set("name", JsonValue(s.name));
                    skin.Set("source", JsonValue(std::string("standard")));
                    skinArr.Push(skin);
                }
                entry.Set("skins", skinArr);

                forms.Push(entry);
            }
        }

        JsonMessage msg(Module::COLLECTION, Opcode::Collection::SMSG_FORMS_DATA);
        msg.Set("available", available);
        msg.Set("class", static_cast<uint32>(playerClass));
        msg.Set("forms", forms);
        msg.Send(player);

        // Pre-warm the client creature cache so the form previews render textured
        // (gated; best-effort; FormFrame falls back to SetModel if a row is missed).
        if (prewarm && !prewarmDisplays.empty())
        {
            if (WorldSession* session = player->GetSession())
            {
                std::map<uint32, bool> sentDisplay;
                for (uint32 d : prewarmDisplays)
                {
                    if (!d || sentDisplay[d])
                        continue;
                    sentDisplay[d] = true;
                    SendFabricatedFormCreature(session, d);
                }
            }
        }
    }

    static void SendFormResult(Player* player, uint8 form, uint32 model,
        bool success, std::string const& error = std::string())
    {
        JsonMessage msg(Module::COLLECTION, Opcode::Collection::SMSG_FORM_RESULT);
        msg.Set("form", static_cast<uint32>(form));
        msg.Set("model", model);
        msg.Set("success", success);
        if (!success && !error.empty())
            msg.Set("error", error);
        msg.Send(player);
    }

    // Re-apply the active form display if the player is currently shifted into
    // the form whose appearance just changed (or, for a demon pseudo-form, if
    // that demon is out).
    static void RefreshActiveForm(Player* player, uint8 form)
    {
        if (IsDemonForm(form))
        {
            RefreshDemon(player);
            return;
        }

        if (player->GetShapeshiftForm() == ShapeshiftForm(form))
            player->RestoreDisplayId();
    }

    // ------------------------------------------------------------------------
    // Handlers
    // ------------------------------------------------------------------------
    static void HandleGetForms(Player* player, ParsedMessage const& /*msg*/)
    {
        if (!player)
            return;
        EnsureLoaded();
        SendFormsData(player);
    }

    static void HandleSetForm(Player* player, ParsedMessage const& msg)
    {
        if (!player)
            return;
        EnsureLoaded();

        JsonValue json = GetJsonData(msg);
        uint8 form = static_cast<uint8>(json["form"].AsUInt32());
        uint32 model = json["model"].AsUInt32();

        if (!ClassHasForms(player->getClass())
            || ClassForForm(form) != player->getClass())
        {
            SendFormResult(player, form, model, false, "form_not_available");
            return;
        }

        if (!CatalogHasSkin(form, player->getRace(), model))
        {
            SendFormResult(player, form, model, false, "skin_not_unlocked");
            return;
        }

        ObjectGuidLow guid = player->GetGUID().GetCounter();
        CharacterDatabase.Execute(
            "REPLACE INTO dc_character_shapeshift_form (guid, form, model) VALUES ({}, {}, {})",
            guid, static_cast<uint32>(form), model);

        SetPick(guid, form, model);
        RefreshActiveForm(player, form);

        SendFormResult(player, form, model, true);
        SendFormsData(player);
    }

    static void HandleResetForm(Player* player, ParsedMessage const& msg)
    {
        if (!player)
            return;
        EnsureLoaded();

        JsonValue json = GetJsonData(msg);
        uint8 form = static_cast<uint8>(json["form"].AsUInt32());

        ObjectGuidLow guid = player->GetGUID().GetCounter();
        CharacterDatabase.Execute(
            "DELETE FROM dc_character_shapeshift_form WHERE guid = {} AND form = {}",
            guid, static_cast<uint32>(form));

        SetPick(guid, form, 0);
        RefreshActiveForm(player, form);

        SendFormResult(player, form, 0, true);
        SendFormsData(player);
    }

    // ------------------------------------------------------------------------
    // Playerbots
    //
    // Bots have no addon and never talk to SET_FORM, so left alone every druid
    // bot wears the same stock cat/bear its race defaults to. Give them a pick
    // per form straight from the catalog instead.
    //
    // The choice is derived from the character GUID (StableRoll below), so a
    // bot keeps the same skins for its whole life without a row in
    // dc_character_shapeshift_form - bot characters churn, and their cosmetics
    // are not worth persisting.
    // ------------------------------------------------------------------------
    // Playerbots are ordinary Player objects on a session flagged IsBot().
    static bool IsPlayerbot(Player const* player)
    {
        return player && player->GetSession() && player->GetSession()->IsBot();
    }

    // splitmix64 finalizer over the character GUID: cheap, and it spreads
    // adjacent GUIDs (bots are created in contiguous blocks) across the whole
    // output range.
    static uint32 StableRoll(ObjectGuidLow guid, uint32 salt)
    {
        uint64 h = uint64(guid) * 0x9E3779B97F4A7C15ull;
        h ^= uint64(salt) * 0xBF58476D1CE4E5B9ull;
        h ^= h >> 30;
        h *= 0xBF58476D1CE4E5B9ull;
        h ^= h >> 27;
        h *= 0x94D049BB133111EBull;
        h ^= h >> 31;
        return uint32(h & 0xFFFFFFFFull);
    }

    static void AssignBotPicks(Player* player)
    {
        uint8 playerClass = player->getClass();
        if (!ClassHasForms(playerClass))
            return;

        ObjectGuidLow guid = player->GetGUID().GetCounter();
        uint8 race = player->getRace();

        // Collect the forms this class can wear, from the catalog itself, so
        // new pseudo-forms (totems, metamorphosis) are covered automatically.
        std::vector<uint8> forms;
        for (auto const& entry : s_catalog)
        {
            uint8 form = entry.first.first;
            uint8 skinRace = entry.first.second;

            if (ClassForForm(form) != playerClass)
                continue;

            // race 0 rows are universal; anything else must match the bot.
            if (skinRace != 0 && skinRace != race)
                continue;

            if (std::find(forms.begin(), forms.end(), form) == forms.end())
                forms.push_back(form);
        }

        std::map<uint8, uint32> picks;
        for (uint8 form : forms)
        {
            std::vector<uint32> candidates;
            for (uint8 r : { race, uint8(0) })
            {
                auto it = s_catalog.find(FormRaceKey(form, r));
                if (it == s_catalog.end())
                    continue;

                for (SkinRow const& skin : it->second)
                    candidates.push_back(skin.model);
            }

            if (candidates.empty())
                continue;

            picks[form] = candidates[StableRoll(guid, form) % candidates.size()];
        }

        {
            std::unique_lock<std::shared_mutex> lock(s_picksMutex);
            if (picks.empty())
                s_picks.erase(guid);
            else
                s_picks[guid] = picks;
        }

        // A bot can log back in already shifted (the shapeshift aura is saved),
        // in which case the display was resolved before the picks existed.
        for (auto const& pick : picks)
            RefreshActiveForm(player, pick.first);
    }

    // ------------------------------------------------------------------------
    // Player lifecycle: load/unload the in-memory pick cache.
    // ------------------------------------------------------------------------
    class FormsPlayerScript : public PlayerScript
    {
    public:
        FormsPlayerScript() : PlayerScript("dc_forms_player", { PLAYERHOOK_ON_LOGIN, PLAYERHOOK_ON_LOGOUT }) {}

        void OnPlayerLogin(Player* player) override
        {
            if (!player)
                return;

            EnsureLoaded();

            // Bots never send SET_FORM, so roll their skins here instead of
            // reading a per-character row that will always be empty.
            if (IsPlayerbot(player))
            {
                if (sConfigMgr->GetOption<bool>("DC.AddonProtocol.Forms.BotSkins", true))
                    AssignBotPicks(player);

                return;
            }

            LoadPicksFor(player->GetGUID().GetCounter());
        }

        void OnPlayerLogout(Player* player) override
        {
            if (player)
                UnloadPicksFor(player->GetGUID().GetCounter());
        }
    };

    // ------------------------------------------------------------------------
    // Warlock demon display hooks.
    //
    // Every path that shows a pet's own look ends in SetDisplayId(native):
    // Pet::LoadPetFromDB, Creature::UpdateEntry, and Unit::RestoreDisplayId
    // once a polymorph/transform wears off. Swapping the native display for
    // the pick right there covers them all without touching core code, and
    // leaves the native display (what Pet::SavePetToDB stores) untouched.
    // ------------------------------------------------------------------------
    class FormsDemonUnitScript : public UnitScript
    {
    public:
        FormsDemonUnitScript() : UnitScript("dc_forms_demon_unit", true, { UNITHOOK_ON_DISPLAYID_CHANGE }) {}

        void OnDisplayIdChange(Unit* unit, uint32 displayId) override
        {
            // Hot path for every unit: bail out on the cheap mask test first.
            if (!unit || !unit->IsPet())
                return;

            Pet* pet = unit->ToPet();
            if (displayId != pet->GetNativeDisplayId())
                return;

            // The nested SetDisplayId re-enters this hook with the skin id,
            // which no longer equals the native display, so it stops there.
            uint32 skin = GetDemonSkin(pet);
            if (skin && skin != displayId)
                pet->SetDisplayId(skin);
        }
    };

    // A freshly created demon sets its display before its native display, so
    // the hook above misses it; apply the pick once the pet is in the world.
    class FormsDemonPetScript : public PetScript
    {
    public:
        FormsDemonPetScript() : PetScript("dc_forms_demon_pet", { PETHOOK_ON_PET_ADD_TO_WORLD }) {}

        void OnPetAddToWorld(Pet* pet) override
        {
            if (!pet || pet->GetDisplayId() != pet->GetNativeDisplayId())
                return;

            uint32 skin = GetDemonSkin(pet);
            if (skin && skin != pet->GetDisplayId())
                pet->SetDisplayId(skin);
        }
    };

    // Load the catalog once at world startup (DB is up by OnStartup), matching
    // the wardrobe's WorldScript pattern. EnsureLoaded stays idempotent, so the
    // handlers/login still cover the case where startup load found no rows yet.
    class FormsWorldScript : public WorldScript
    {
    public:
        FormsWorldScript() : WorldScript("dc_forms_world") {}

        void OnStartup() override
        {
            EnsureLoaded();
        }
    };

    static void RegisterHandlers()
    {
        if (!sConfigMgr->GetOption<bool>("DC.AddonProtocol.Forms.Enable", true))
            return;

        // NB: do NOT touch the DB here - script registration runs before the
        // WorldDatabase sync pool is open. The catalog is loaded from DB by
        // FormsWorldScript::OnStartup (and lazily by EnsureLoaded as a fallback).

        DC_REGISTER_HANDLER(Module::COLLECTION,
            Opcode::Collection::CMSG_GET_FORMS, HandleGetForms);
        DC_REGISTER_HANDLER(Module::COLLECTION,
            Opcode::Collection::CMSG_SET_FORM, HandleSetForm);
        DC_REGISTER_HANDLER(Module::COLLECTION,
            Opcode::Collection::CMSG_RESET_FORM, HandleResetForm);

        // Provider callback consulted by ObjectMgr::GetModelForShapeshift.
        sObjectMgr->SetShapeshiftFormModelOverride(
            [](Player const* p, uint8 form) -> uint32
            {
                if (!p)
                    return 0;
                return GetPick(p->GetGUID().GetCounter(), form);
            });

        new FormsWorldScript();
        new FormsPlayerScript();
        new FormsDemonUnitScript();
        new FormsDemonPetScript();
    }
}
}

void AddSC_dc_addon_forms()
{
    DCAddon::Forms::RegisterHandlers();
}
