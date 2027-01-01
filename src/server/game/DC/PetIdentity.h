#ifndef DC_PET_IDENTITY_H
#define DC_PET_IDENTITY_H

#include "DatabaseEnvFwd.h"
#include "Define.h"
#include "PetDefines.h"
#include <array>
#include <ctime>
#include <string>
#include <vector>

class Pet;
class Player;

// What a character's pets have of their own (characters.dc_pet_identity). The rows are read with the character, before
// its pet is loaded, so nothing here ever waits for the database. Bots have no rows, see HasStoredPets.
namespace DarkChaos
{
    // dc_pet_identity.origin
    enum class PetOrigin : uint8
    {
        Before      = 0,    // owned before this system
        Tamed       = 1,
        Given       = 2,    // adopted from the Beastmaster or created by a spell
        Summoned    = 3     // a demon, a ghoul, an elemental
    };

    // dc_pet_identity.flags
    enum PetIdentityFlags : uint8
    {
        PET_IDENTITY_FLAG_FAVOURITE = 0x01,
        PET_IDENTITY_FLAG_NAMED     = 0x02,     // its owner gave it the name it has (demons, ghouls, elementals)
        PET_IDENTITY_FLAG_NO_GLOW   = 0x04      // the owner turned the glow of its bond off
    };

    struct PetIdentity
    {
        uint32 Entry = 0;
        uint8 Nature = 0;               // 0 = not rolled yet, also for the next five
        uint8 Quirk1 = 0;
        uint8 Quirk2 = 0;
        uint8 SizePct = 0;
        uint8 FavouriteFood = 0;
        uint8 Variant = 0;              // dc_pet_wild_variants: what it was before it was tamed, 0 nothing special
        uint8 Flags = 0;
        uint32 Bond = 0;
        uint8 BondLevel = 0;
        PetOrigin Origin = PetOrigin::Before;
        uint32 Kills = 0;               // Trophies, these seven only ever grow
        uint32 BossKills = 0;
        uint32 Deaths = 0;
        uint32 Feedings = 0;
        uint32 SecondsTogether = 0;
        uint32 CreatedAt = 0;
        uint8 TalentSet = 0;            // PetTalentSet: which of its two sets of talents the pet has now
        std::string OtherTalents;       // the other one, see PetTalentSets.cpp
        bool IsStored = false;          // Not a column: false until the table has a row
        bool HasNewProgress = false;    // Not a column: bond or trophies are ahead of the table
        time_t LastMealForBond = 0;     // Not a column: after a login the time of the last logout
        std::array<time_t, 5> NextLineAt{};     // Not a column: by DCPets::PetMood, when it may talk again

        [[nodiscard]] bool HasFlag(PetIdentityFlags flag) const { return (Flags & flag) != 0; }
        [[nodiscard]] bool IsFavourite() const { return HasFlag(PET_IDENTITY_FLAG_FAVOURITE); }
    };

    // What the pet in the world has: rolled for the pets of players, derived for those of bots
    struct PetTraits
    {
        uint8 Nature = 0;
        uint8 Quirk1 = 0;
        uint8 Quirk2 = 0;
        uint8 SizePct = 100;
        uint8 BondLevel = 0;
        uint8 FavouriteFood = 0;        // item_template.FoodType, hunter pets only
        uint8 Variant = 0;              // dc_pet_wild_variants, never for the pets of bots
    };

    // Whether this character's pets are written to dc_pet_identity and dc_pet_log. Not for random bots, except on a
    // test server (DC.Pets.Identity.StoreForBots). A player's own character that plays as a bot keeps its rows, and the
    // characters of the gameplay tests count as players.
    AC_GAME_API bool HasStoredPets(Player const* player);

    // Set by mod-playerbots at startup: tells its random bots from the characters of players
    AC_GAME_API void SetRandomBotAccountCheck(bool (*isRandomBotAccount)(uint32 accountId));

    AC_GAME_API void LoadPetIdentities(Player* player, PreparedQueryResult result, time_t logoutTime);

    // The row of this pet, or nullptr. Pet numbers can be used again after a restart, so the creature has to match.
    AC_GAME_API PetIdentity* GetPetIdentity(Player* player, PetStable::PetInfo const& pet);

    AC_GAME_API PetIdentity* GetPetIdentity(Player* player, uint32 petNumber, uint32 entry);

    // A fresh one in the place of whatever this number had. Only in memory: whatever is saved first writes the whole row.
    // An INSERT of its own with an UPDATE right behind it would not do, because the two database workers do not keep the
    // order of statements, and an UPDATE that comes first finds no row.
    AC_GAME_API PetIdentity& NewPetIdentity(Player* player, PetStable::PetInfo const& pet, PetOrigin origin);

    // The one of this pet, or a fresh one. nullptr only for characters without stored pets.
    AC_GAME_API PetIdentity* GetOrCreatePetIdentity(Player* player, PetStable::PetInfo const& pet, PetOrigin origin);

    // Writes the whole row and keeps it in memory.
    AC_GAME_API void SetPetIdentity(Player* player, uint32 petNumber, PetIdentity const& identity);
    AC_GAME_API void SetPetFlag(Player* player, uint32 petNumber, PetIdentity& identity, PetIdentityFlags flag, bool on);

    // Writes nature, quirks, size and favourite food as they are now, and nothing else when there is a row
    AC_GAME_API void SavePetTraits(Player* player, uint32 petNumber, PetIdentity const& identity);

    // Writes which set of talents the pet has and the talents of the other one
    AC_GAME_API void SavePetTalentSets(Player* player, uint32 petNumber, PetIdentity const& identity,
        CharacterDatabaseTransaction trans = nullptr);

    // Writes the bond and the trophies of every pet that has new ones. They grow in memory only and are written when the
    // character is saved, so a crash takes from a pet what it takes from its owner.
    AC_GAME_API void SavePetProgress(Player* player, CharacterDatabaseTransaction trans = nullptr);
    AC_GAME_API void DeletePetIdentity(Player* player, uint32 petNumber, CharacterDatabaseTransaction trans = nullptr);
    AC_GAME_API uint32 CountFavouritePets(Player* player);

    // Whether the owner of this demon, ghoul or elemental gave it its name
    AC_GAME_API bool HasNameFromOwner(Pet* pet);

    // The creature of every hunter pet the character tamed, wherever it is. Pets from the Beastmaster do not count.
    AC_GAME_API std::vector<uint32> GetTamedPets(Player* player);

    // nullptr as long as the pet is not loaded, and for guardians
    AC_GAME_API PetTraits const* GetPetTraits(Pet const* pet);
    AC_GAME_API void SetPetTraits(Pet* pet, PetTraits const& traits);
}

#endif
