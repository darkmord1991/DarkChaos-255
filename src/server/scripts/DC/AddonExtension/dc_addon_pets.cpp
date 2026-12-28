/*
 * Dark Chaos - Class Pets Addon Handler (PETS)
 * ============================================
 *
 * Server side of the stable window in DC-CharacterFrame: 50 slots, search and five favourites. At a stable master a
 * hunter stores, takes out and releases pets. Anywhere else the list is read only, and a favourite can be called out of
 * combat, with a cooldown.
 *
 * It also tells what the temperament and the quirks of a pet are (pet page, tooltips), of the own pet the bond and the
 * trophies too, and takes the requests for the Temperament Tonic, a name and the glow. The client knows names, icons and
 * texts from the spells, so only their ids are sent, and the damage in the texts, which grows with the level of the pet.
 *
 * The moves themselves are Player::StorePetInStable, TakePetFromStable and DeletePet (PlayerPetStable.cpp), the same
 * ones the client's own stable window uses. The rules for favourites are in DC/Pets/dc_pets.cpp, those for the traits
 * in DC/Pets/dc_pet_identity.cpp.
 */

#include "dc_addon_namespace.h"
#include "Config.h"
#include "DBCStores.h"
#include "DC/Pets/dc_pet_abilities.h"
#include "DC/Pets/dc_pet_bond.h"
#include "DC/Pets/dc_pet_feeding.h"
#include "DC/Pets/dc_pet_identity.h"
#include "DC/Pets/dc_pet_wild_variants.h"
#include "DC/Pets/dc_pets.h"
#include "ObjectAccessor.h"
#include "ObjectMgr.h"
#include "Pet.h"
#include "PetIdentity.h"
#include "Player.h"
#include "WorldSession.h"
#include <algorithm>
#include <cstdlib>
#include <set>
#include <vector>

namespace DCAddon
{
namespace Pets
{
    constexpr uint32 PROTOCOL_VERSION = 4;

    // Ten requests at once, then one a second. Tooltips have a budget of their own, so that the mouse over a crowd of
    // pets does not use up what the stable needs.
    constexpr uint32 REQUEST_BURST = 10;
    constexpr uint32 REQUESTS_PER_SECOND = 1;
    constexpr uint32 TRAIT_REQUESTS_PER_SECOND = 3;

    constexpr uint8 SECOND_ABILITY_LEVEL = 100;

    // SMSG_STABLE, flags of a pet
    enum PetFlags : uint32
    {
        PET_FLAG_FAVOURITE          = 0x1,
        PET_FLAG_NEEDS_MASTERY      = 0x2,
        PET_FLAG_OUT                = 0x4,
        PET_FLAG_DEAD               = 0x8
    };

    struct Throttle : public DataMap::Base
    {
        RequestTokenBucket bucket;
    };

    static bool IsAllowedToAsk(Player* player)
    {
        if (!player || !player->IsInWorld())
            return false;

        Throttle* throttle = player->CustomData.GetDefault<Throttle>("DCPetsThrottle");
        return throttle->bucket.TryConsume(REQUEST_BURST, REQUESTS_PER_SECOND, getMSTime());
    }

    static bool IsAllowedToAskForTraits(Player* player)
    {
        if (!player || !player->IsInWorld())
            return false;

        Throttle* throttle = player->CustomData.GetDefault<Throttle>("DCPetsTraitsAsk");
        return throttle->bucket.TryConsume(REQUEST_BURST, TRAIT_REQUESTS_PER_SECOND, getMSTime());
    }

    static bool IsAtStableMaster(Player* player, JsonValue const& request)
    {
        if (!request.HasKey("npc") || !player->IsAlive())
            return false;

        ObjectGuid const npc(uint64(std::strtoull(request["npc"].AsString().c_str(), nullptr, 16)));
        return player->GetSession()->CheckStableMaster(npc);
    }

    static uint32 GetPetNumber(JsonValue const& request)
    {
        return request.HasKey("id") ? request["id"].AsUInt32() : 0;
    }

    static void SendResult(Player* player, uint8 opcode, uint32 petNumber, uint32 code)
    {
        JsonMessage reply(Module::PETS, Opcode::Pets::SMSG_RESULT);
        reply.Set("op", uint32(opcode));
        reply.Set("id", petNumber);
        reply.Set("code", code);
        reply.Set("cd", DCPets::GetCallCooldown(player));
        reply.Send(player);
    }

    static JsonValue ToArray(std::vector<uint32> const& numbers)
    {
        JsonValue array;
        array.SetArray();
        for (uint32 number : numbers)
            array.Push(JsonValue(number));
        return array;
    }

    // A pet that is too young for it sees what it will have
    static std::vector<uint32> GetSecondAbilityDamage(uint32 spell, uint8 petLevel)
    {
        return DCPets::GetDamageInText(spell, std::max(petLevel, SECOND_ABILITY_LEVEL));
    }

    static void SendStable(Player* player, bool isAtStableMaster)
    {
        DCPets::RollForStable(player);

        JsonValue pets;
        pets.SetArray();
        std::set<uint32> families;

        bool const hasBond = DCPets::IsBondEnabled();
        auto const add = [&](PetStable::PetInfo const& info, uint32 slot)
        {
            CreatureTemplate const* creatureInfo = sObjectMgr->GetCreatureTemplate(info.CreatureId);
            if (info.Type != HUNTER_PET || !creatureInfo)
                return;

            uint32 flags = 0;
            DarkChaos::PetIdentity const* identity = DarkChaos::GetPetIdentity(player, info);
            if (identity && identity->IsFavourite())
                flags |= PET_FLAG_FAVOURITE;
            if (creatureInfo->IsExotic() && !player->CanTameExoticPets())
                flags |= PET_FLAG_NEEDS_MASTERY;

            Pet* pet = slot == PET_SAVE_AS_CURRENT ? player->GetPet() : nullptr;
            if (pet)
                flags |= PET_FLAG_OUT;
            if (pet ? !pet->IsAlive() : !info.Health)
                flags |= PET_FLAG_DEAD;

            uint8 const level = pet ? pet->GetLevel() : info.Level;
            JsonValue entry;
            entry.SetArray();
            entry.Push(JsonValue(info.PetNumber));
            entry.Push(JsonValue(slot));
            entry.Push(JsonValue(info.CreatureId));
            entry.Push(JsonValue(info.DisplayId));
            entry.Push(JsonValue(uint32(level)));
            entry.Push(JsonValue(creatureInfo->family));
            entry.Push(JsonValue(flags));
            entry.Push(JsonValue(info.Name));
            if (identity && DCPets::IsIdentityEnabled())
            {
                entry.Push(JsonValue(DCPets::GetNatureSpell(identity->Nature)));
                entry.Push(JsonValue(DCPets::GetQuirkSpell(identity->Quirk1)));
                entry.Push(JsonValue(hasBond ? DCPets::GetQuirkSpell(identity->Quirk2) : 0));
                entry.Push(JsonValue(uint32(identity->SizePct)));
                entry.Push(JsonValue(uint32(identity->FavouriteFood)));
                entry.Push(JsonValue(hasBond ? uint32(identity->BondLevel) : 0));
                entry.Push(JsonValue(DCPets::GetVariantSpell(identity->Variant)));
                uint32 const beastSpell = DCPets::GetBeastSpellOfEntry(info.CreatureId);
                entry.Push(JsonValue(beastSpell));
                entry.Push(ToArray(DCPets::GetDamageInText(beastSpell, level)));
                entry.Push(ToArray(GetSecondAbilityDamage(DCPets::GetSecondAbilityOfFamily(creatureInfo->family),
                    level)));
            }
            pets.Push(entry);
            families.insert(creatureInfo->family);
        };

        if (PetStable const* stable = player->GetPetStable())
        {
            if (stable->CurrentPet)
                add(*stable->CurrentPet, PET_SAVE_AS_CURRENT);
            for (uint32 index = 0; index < stable->StabledPets.size(); ++index)
                if (stable->StabledPets[index])
                    add(*stable->StabledPets[index], PET_SAVE_FIRST_STABLE_SLOT + index);
            for (PetStable::PetInfo const& info : stable->UnslottedPets)
                add(info, PET_SAVE_NOT_IN_SLOT);
        }

        JsonValue familyNames;
        familyNames.SetArray();
        for (uint32 family : families)
        {
            CreatureFamilyEntry const* familyEntry = sCreatureFamilyStore.LookupEntry(family);
            if (!familyEntry)
                continue;

            char const* name = familyEntry->Name[player->GetSession()->GetSessionDbcLocale()];
            JsonValue entry;
            entry.SetArray();
            entry.Push(JsonValue(family));
            entry.Push(JsonValue(name && *name ? name : ""));
            entry.Push(JsonValue(familyEntry->petTalentType));
            entry.Push(JsonValue(DCPets::GetCompanionSpellOfFamily(family)));
            entry.Push(JsonValue(DCPets::GetSecondAbilityOfFamily(family)));
            familyNames.Push(entry);
        }

        JsonMessage reply(Module::PETS, Opcode::Pets::SMSG_STABLE);
        reply.Set("v", PROTOCOL_VERSION);
        reply.Set("at", isAtStableMaster);
        reply.Set("max", DCPets::GetMaxFavourites() ? uint32(MAX_PET_STABLES) : STOCK_PET_STABLES);
        reply.Set("maxFav", DCPets::GetMaxFavourites());
        reply.Set("cd", DCPets::GetCallCooldown(player));
        reply.Set("f", familyNames);
        reply.Set("p", pets);
        reply.Send(player);
    }

    static void HandleGetStable(Player* player, ParsedMessage const& msg)
    {
        if (IsAllowedToAsk(player))
            SendStable(player, IsAtStableMaster(player, GetJsonData(msg)));
    }

    // Store, take out and release: only at a stable master. The answer is the result and the new list.
    template <class Move>
    static void HandleMove(Player* player, ParsedMessage const& msg, uint8 opcode, Move const& move)
    {
        if (!IsAllowedToAsk(player))
            return;

        JsonValue const request = GetJsonData(msg);
        uint32 const petNumber = GetPetNumber(request);
        bool const isAtStableMaster = IsAtStableMaster(player, request);

        uint32 code = DCPets::STABLE_NO_STABLE_MASTER;
        if (isAtStableMaster)
        {
            // As the client's own window does it: a hunter who plays dead can still talk
            if (player->HasUnitState(UNIT_STATE_DIED))
                player->RemoveAurasByType(SPELL_AURA_FEIGN_DEATH);

            code = uint32(move(petNumber));
        }

        SendResult(player, opcode, petNumber, code);
        SendStable(player, isAtStableMaster);
    }

    static void HandleStore(Player* player, ParsedMessage const& msg)
    {
        HandleMove(player, msg, Opcode::Pets::CMSG_STORE,
            [player](uint32 /*petNumber*/) { return player->StorePetInStable(); });
    }

    static void HandleTake(Player* player, ParsedMessage const& msg)
    {
        HandleMove(player, msg, Opcode::Pets::CMSG_TAKE,
            [player](uint32 petNumber) { return player->TakePetFromStable(petNumber); });
    }

    static void HandleRelease(Player* player, ParsedMessage const& msg)
    {
        HandleMove(player, msg, Opcode::Pets::CMSG_RELEASE,
            [player](uint32 petNumber) { return DCPets::ReleaseStabledPet(player, petNumber); });
    }

    static void HandleSetFavourite(Player* player, ParsedMessage const& msg)
    {
        if (!IsAllowedToAsk(player))
            return;

        JsonValue const request = GetJsonData(msg);
        uint32 const petNumber = GetPetNumber(request);
        bool const favourite = request.HasKey("on") && request["on"].AsBool();
        SendResult(player, Opcode::Pets::CMSG_SET_FAVOURITE, petNumber,
            DCPets::SetFavourite(player, petNumber, favourite));
        SendStable(player, IsAtStableMaster(player, request));
    }

    static void HandleCallFavourite(Player* player, ParsedMessage const& msg)
    {
        if (!IsAllowedToAsk(player))
            return;

        uint32 const petNumber = GetPetNumber(GetJsonData(msg));
        SendResult(player, Opcode::Pets::CMSG_CALL_FAVOURITE, petNumber, DCPets::CallFavourite(player, petNumber));
        SendStable(player, false);
    }

    static JsonValue DescribeBond(Player* player, Pet* pet, DarkChaos::PetIdentity const& identity)
    {
        auto const [levelStart, nextLevel] = DCPets::GetBondRange(identity.BondLevel);
        bool const canGlow = identity.BondLevel >= DCPets::BOND_LEVEL_GLOW;
        bool const glows = !identity.HasFlag(DarkChaos::PET_IDENTITY_FLAG_NO_GLOW);

        JsonValue own;
        own.SetObject();
        own.Set("p", JsonValue(identity.Bond));
        own.Set("lo", JsonValue(levelStart));
        own.Set("hi", JsonValue(nextLevel));
        own.Set("k", JsonValue(identity.Kills));
        own.Set("bk", JsonValue(identity.BossKills));
        own.Set("d", JsonValue(identity.Deaths));
        own.Set("m", JsonValue(identity.Feedings));
        own.Set("t", JsonValue(identity.SecondsTogether));
        own.Set("o", JsonValue(uint32(identity.Origin)));
        own.Set("at", JsonValue(identity.CreatedAt));
        own.Set("glow", JsonValue(!canGlow ? 0u : glows ? 2u : 1u));
        own.Set("name", JsonValue(DCPets::CanName(player, pet)));
        return own;
    }

    // Also for a pet that is out of sight or has no traits: the client then knows and does not ask again
    static void SendTraits(Player* player, ObjectGuid guid)
    {
        Pet* pet = nullptr;
        if (Creature* creature = guid.IsPet() ? ObjectAccessor::GetCreatureOrPetOrVehicle(*player, guid) : nullptr)
            pet = player->HaveAtClient(creature) ? creature->ToPet() : nullptr;

        DarkChaos::PetTraits const* known = pet ? DarkChaos::GetPetTraits(pet) : nullptr;
        DarkChaos::PetTraits const traits = known ? *known : DarkChaos::PetTraits{};
        JsonMessage reply(Module::PETS, Opcode::Pets::SMSG_TRAITS);
        reply.Set("guid", Acore::StringFormat("0x{:016X}", guid.GetRawValue()));
        reply.Set("n", DCPets::GetNatureSpell(traits.Nature));
        reply.Set("q1", DCPets::GetQuirkSpell(traits.Quirk1));
        reply.Set("q2", DCPets::GetQuirkSpell(traits.Quirk2));
        reply.Set("s", uint32(traits.SizePct));
        reply.Set("b", uint32(traits.BondLevel));
        reply.Set("f", uint32(traits.FavouriteFood));
        reply.Set("c", pet ? DCPets::GetCompanionSpell(pet) : 0);
        uint32 const secondAbility = pet ? DCPets::GetSecondAbility(pet) : 0;
        reply.Set("a", secondAbility);
        reply.Set("ad", ToArray(GetSecondAbilityDamage(secondAbility, pet ? pet->GetLevel() : 0)));
        reply.Set("w", pet ? DCPets::GetBeastSpell(pet) : 0);
        reply.Set("v", DCPets::GetVariantSpell(traits.Variant));
        if (known && DCPets::IsBondEnabled() && pet->GetOwner() == player)
            if (DarkChaos::PetIdentity const* identity =
                DarkChaos::GetPetIdentity(player, pet->GetCharmInfo()->GetPetNumber(), pet->GetEntry()))
                reply.Set("own", DescribeBond(player, pet, *identity));
        reply.Send(player);
    }

    static void HandleGetTraits(Player* player, ParsedMessage const& msg)
    {
        if (!IsAllowedToAskForTraits(player))
            return;

        JsonValue const request = GetJsonData(msg);
        std::string const guid = request.HasKey("guid") ? request["guid"].AsString() : "";
        SendTraits(player, guid.empty() ? player->GetPetGUID() :
            ObjectGuid(uint64(std::strtoull(guid.c_str(), nullptr, 16))));
    }

    // Something about the pet that is out: the answer is the result, and the pet as it is now
    static void SendPetResult(Player* player, uint8 opcode, uint32 code)
    {
        Pet* pet = player->GetPet();
        SendResult(player, opcode, pet ? pet->GetCharmInfo()->GetPetNumber() : 0, code);
        SendTraits(player, player->GetPetGUID());
    }

    static void HandleReroll(Player* player, ParsedMessage const& /*msg*/)
    {
        if (IsAllowedToAsk(player))
            SendPetResult(player, Opcode::Pets::CMSG_REROLL, DCPets::RerollWithTonic(player));
    }

    static void HandleSetName(Player* player, ParsedMessage const& msg)
    {
        if (IsAllowedToAsk(player))
            SendPetResult(player, Opcode::Pets::CMSG_SET_NAME,
                DCPets::SetName(player, GetJsonData(msg)["name"].AsString()));
    }

    static void HandleSetGlow(Player* player, ParsedMessage const& msg)
    {
        if (IsAllowedToAsk(player))
            SendPetResult(player, Opcode::Pets::CMSG_SET_GLOW,
                DCPets::SetGlow(player, GetJsonData(msg)["on"].AsBool()));
    }

    static void RegisterHandlers()
    {
        bool const enabled = sConfigMgr->GetOption<bool>("DC.AddonProtocol.Pets.Enable", true);
        MessageRouter::Instance().SetModuleEnabled(Module::PETS, enabled);
        if (!enabled)
            return;

        DC_REGISTER_HANDLER(Module::PETS, Opcode::Pets::CMSG_GET_STABLE, HandleGetStable);
        DC_REGISTER_HANDLER(Module::PETS, Opcode::Pets::CMSG_STORE, HandleStore);
        DC_REGISTER_HANDLER(Module::PETS, Opcode::Pets::CMSG_TAKE, HandleTake);
        DC_REGISTER_HANDLER(Module::PETS, Opcode::Pets::CMSG_RELEASE, HandleRelease);
        DC_REGISTER_HANDLER(Module::PETS, Opcode::Pets::CMSG_SET_FAVOURITE, HandleSetFavourite);
        DC_REGISTER_HANDLER(Module::PETS, Opcode::Pets::CMSG_CALL_FAVOURITE, HandleCallFavourite);
        DC_REGISTER_HANDLER(Module::PETS, Opcode::Pets::CMSG_GET_TRAITS, HandleGetTraits);
        DC_REGISTER_HANDLER(Module::PETS, Opcode::Pets::CMSG_REROLL, HandleReroll);
        DC_REGISTER_HANDLER(Module::PETS, Opcode::Pets::CMSG_SET_NAME, HandleSetName);
        DC_REGISTER_HANDLER(Module::PETS, Opcode::Pets::CMSG_SET_GLOW, HandleSetGlow);
        LOG_INFO("dc.addon", "Class pets (PETS) module handlers registered");
    }
} // namespace Pets
} // namespace DCAddon

void AddSC_dc_addon_pets()
{
    DCAddon::Pets::RegisterHandlers();
}
