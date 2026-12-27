/*
 * Dark Chaos - commands for class pets
 *
 *   .dcpet info <player>        the pets of a character with their places, and the last ten lines of the pet log
 *   .dcpet restore <log id>     gives a released pet back, into a free stable slot of its owner (who must be online)
 *   .dcpet set <what> <number>  changes the pet of the selected player: nature (dc_pet_natures), quirk1, quirk2
 *                               (dc_pet_quirks), size (percent), bond (level) or food (1 meat, 2 fish, 3 cheese,
 *                               4 bread, 5 fungus, 6 fruit). 0 is none; it is rolled again the next time the pet
 *                               appears. A bond level set this way brings its glow and talent point, but no gifts.
 *                               variant (1 Alpha, 2 Elder, 3 Runt, 0 none) sets the size with it.
 */

#include "Chat.h"
#include "CommandScript.h"
#include "DC/Pets/dc_pet_bond.h"
#include "DC/Pets/dc_pet_identity.h"
#include "DC/Pets/dc_pet_wild_variants.h"
#include "DC/Pets/dc_pets.h"
#include "DatabaseEnv.h"
#include "ObjectAccessor.h"
#include "ObjectMgr.h"
#include "Pet.h"
#include "Player.h"
#include "Util.h"

using namespace Acore::ChatCommands;

class dc_pets_commandscript : public CommandScript
{
public:
    dc_pets_commandscript() : CommandScript("dc_pets_commandscript") { }

    ChatCommandTable GetCommands() const override
    {
        static ChatCommandTable petTable =
        {
            { "info",    HandleInfoCommand,    SEC_GAMEMASTER, Console::Yes },
            { "restore", HandleRestoreCommand, SEC_GAMEMASTER, Console::Yes },
            { "set",     HandleSetCommand,     SEC_GAMEMASTER, Console::No  }
        };
        static ChatCommandTable commandTable =
        {
            { "dcpet", petTable }
        };
        return commandTable;
    }

    static bool HandleInfoCommand(ChatHandler* handler, Optional<PlayerIdentifier> target)
    {
        if (!target)
            target = PlayerIdentifier::FromTargetOrSelf(handler);
        if (!target)
        {
            handler->SendErrorMessage("Name a character or select one.");
            return false;
        }

        if (Player* player = target->GetConnectedPlayer())
            ShowPets(handler, player);
        else
            handler->PSendSysMessage("{} is offline. Use .pet list for the stored pets.", target->GetName());

        ShowLog(handler, target->GetGUID().GetCounter());
        return true;
    }

    static bool HandleRestoreCommand(ChatHandler* handler, uint32 logId)
    {
        QueryResult result = CharacterDatabase.Query(
            "SELECT owner, pet_id, entry, event, level, name, display_id, nature, quirk1, quirk2, size_pct, "
            "favourite_food, variant, bond, bond_level, origin, restored FROM dc_pet_log WHERE id = {}", logId);
        Field const* fields = result ? result->Fetch() : nullptr;
        if (!fields || fields[3].Get<uint8>() != uint8(DarkChaos::PetLogEvent::Released))
        {
            handler->SendErrorMessage("Line {} of the pet log is not a released pet.", logId);
            return false;
        }

        if (fields[16].Get<uint8>())
        {
            handler->SendErrorMessage("This pet was given back already.");
            return false;
        }

        Player* player = ObjectAccessor::FindPlayerByLowGUID(fields[0].Get<uint32>());
        if (!player)
        {
            handler->SendErrorMessage("The owner has to be online.");
            return false;
        }

        uint32 const oldNumber = fields[1].Get<uint32>();
        if (CharacterDatabase.Query("SELECT 1 FROM character_pet WHERE id = {} AND owner = {}", oldNumber,
            player->GetGUID().GetCounter()))
        {
            handler->SendErrorMessage("Pet {} still exists, nothing to give back.", oldNumber);
            return false;
        }

        PetStable::PetInfo pet;
        pet.CreatureId = fields[2].Get<uint32>();
        pet.Level = fields[4].Get<uint8>();
        pet.Name = fields[5].Get<std::string>();
        pet.DisplayId = fields[6].Get<uint32>();

        DarkChaos::PetIdentity identity;
        identity.Nature = fields[7].Get<uint8>();
        identity.Quirk1 = fields[8].Get<uint8>();
        identity.Quirk2 = fields[9].Get<uint8>();
        identity.SizePct = fields[10].Get<uint8>();
        identity.FavouriteFood = fields[11].Get<uint8>();
        identity.Variant = fields[12].Get<uint8>();
        identity.Bond = fields[13].Get<uint32>();
        identity.BondLevel = fields[14].Get<uint8>();
        identity.Origin = DarkChaos::PetOrigin(fields[15].Get<uint8>());

        std::string const name = pet.Name;
        uint32 const petNumber = DCPets::GivePetToStable(player, std::move(pet), identity,
            DarkChaos::PetLogEvent::Restored);
        if (!petNumber)
        {
            handler->SendErrorMessage("{} has no free stable slot, or is no hunter.", player->GetName());
            return false;
        }

        // At once, so the same command again finds it
        CharacterDatabase.DirectExecute("UPDATE dc_pet_log SET restored = 1 WHERE id = {}", logId);
        handler->PSendSysMessage("{} is back in the stable of {} as pet {}. Its talents have to be learned again.", name,
            player->GetName(), petNumber);
        return true;
    }

    static bool HandleSetCommand(ChatHandler* handler, std::string what, uint8 value)
    {
        Player* player = handler->getSelectedPlayerOrSelf();
        Pet* pet = player ? player->GetPet() : nullptr;
        if (!pet || pet->isBeingLoaded())
        {
            handler->SendErrorMessage("Select a player whose pet is out.");
            return false;
        }

        DarkChaos::PetTraits const* known = DarkChaos::GetPetTraits(pet);
        DarkChaos::PetTraits traits = known ? *known : DarkChaos::PetTraits{};
        if (what == "nature")
            traits.Nature = value;
        else if (what == "quirk1")
            traits.Quirk1 = value;
        else if (what == "quirk2")
            traits.Quirk2 = value;
        else if (what == "size" && value >= 50 && value <= 200)
            traits.SizePct = value;
        else if (what == "bond" && value <= 10)
            traits.BondLevel = value;
        else if (what == "food")
            traits.FavouriteFood = value;
        else if (what == "variant")
        {
            traits.Variant = value;
            traits.SizePct = value ? DCPets::GetVariantSizePct(value) : 100;
        }
        else
        {
            handler->SendErrorMessage(
                "Use nature, quirk1, quirk2, size (50-200), bond (0-10), food (0-6) or variant (0-3), and a number.");
            return false;
        }

        if (!DCPets::SetTraits(player, pet, traits))
        {
            handler->SendErrorMessage("Not possible: no such number, a pet of a bot, or it is turned off "
                "(DC.Pets.Identity.Enable, for bond and quirk2 also DC.Pets.Bond.Enable).");
            return false;
        }

        handler->PSendSysMessage("{} Size {}%, bond level {}.", DCPets::DescribePet(pet), traits.SizePct,
            traits.BondLevel);
        return true;
    }

private:
    static void ShowPet(ChatHandler* handler, Player* player, char const* place, PetStable::PetInfo const& pet)
    {
        CreatureTemplate const* creatureInfo = sObjectMgr->GetCreatureTemplate(pet.CreatureId);
        DarkChaos::PetIdentity const* identity = DarkChaos::GetPetIdentity(player, pet);
        handler->PSendSysMessage("{}: pet {} \"{}\", level {}, {} ({}){}", place, pet.PetNumber, pet.Name, pet.Level,
            creatureInfo ? creatureInfo->Name : "unknown creature", pet.CreatureId,
            identity && identity->IsFavourite() ? ", favourite" : "");
        if (identity && identity->Nature)
        {
            std::string const variant = DCPets::DescribeVariant(identity->Variant);
            handler->PSendSysMessage("    {}, size {}%{}. {}",
                DCPets::DescribeTraits(identity->Nature, identity->Quirk1, identity->Quirk2, false), identity->SizePct,
                variant.empty() ? "" : ", " + variant, DCPets::DescribeFavouriteFood(identity->FavouriteFood));
            handler->PSendSysMessage("    Bond level {} ({} points, next level at {}), {} kills, {} bosses, {} deaths, "
                "{} meals, {} together", identity->BondLevel, identity->Bond,
                DCPets::GetBondRange(identity->BondLevel).second, identity->Kills, identity->BossKills,
                identity->Deaths, identity->Feedings, secsToTimeString(identity->SecondsTogether, true));
        }
    }

    static void ShowPets(ChatHandler* handler, Player* player)
    {
        PetStable const* stable = player->GetPetStable();
        if (!stable)
        {
            handler->PSendSysMessage("{} has no pets.", player->GetName());
            return;
        }

        handler->PSendSysMessage("{}: {} stabled pets, {} favourites, bought slots {}", player->GetName(),
            stable->GetStabledPetCount(), DarkChaos::CountFavouritePets(player), stable->MaxStabledPets);
        if (stable->CurrentPet)
            ShowPet(handler, player, "Current", *stable->CurrentPet);
        for (PetStable::PetInfo const& pet : stable->UnslottedPets)
            ShowPet(handler, player, "Dismissed", pet);
        for (uint32 index = 0; index < stable->StabledPets.size(); ++index)
            if (Optional<PetStable::PetInfo> const& pet = stable->StabledPets[index])
                ShowPet(handler, player, Acore::StringFormat("Slot {}", index + 1).c_str(), *pet);
    }

    static void ShowLog(ChatHandler* handler, uint32 owner)
    {
        QueryResult result = CharacterDatabase.Query(
            "SELECT id, time, pet_id, event, from_slot, to_slot, level, name, restored FROM dc_pet_log "
            "WHERE owner = {} ORDER BY id DESC LIMIT 10", owner);
        if (!result)
        {
            handler->PSendSysMessage("The pet log has no lines for this character.");
            return;
        }

        do
        {
            Field const* fields = result->Fetch();
            handler->PSendSysMessage("{}  {}  pet {} \"{}\" ({}) {}, slot {} -> {}{}", fields[0].Get<uint32>(),
                Acore::Time::TimeToTimestampStr(Seconds(fields[1].Get<uint32>())), fields[2].Get<uint32>(),
                fields[7].Get<std::string>(), fields[6].Get<uint8>(),
                DarkChaos::GetPetLogEventName(DarkChaos::PetLogEvent(fields[3].Get<uint8>())), fields[4].Get<uint8>(),
                fields[5].Get<uint8>(), fields[8].Get<uint8>() ? ", given back" : "");
        } while (result->NextRow());
    }
};

void AddSC_dc_pets_commandscript()
{
    new dc_pets_commandscript();
}
