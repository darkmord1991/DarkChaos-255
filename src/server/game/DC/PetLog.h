#ifndef DC_PET_LOG_H
#define DC_PET_LOG_H

#include "DatabaseEnvFwd.h"
#include "Define.h"
#include "ObjectGuid.h"
#include "PetDefines.h"

class Player;

namespace DarkChaos
{
    // dc_pet_log.event. The numbers are stored, so they never change their meaning.
    enum class PetLogEvent : uint8
    {
        Tamed       = 1,
        Given       = 2,    // adopted from the Beastmaster or created by a spell
        Stored      = 3,
        TakenOut    = 4,
        Called      = 5,    // a favourite, away from a stable master
        Released    = 6,
        Repaired    = 7,    // had no place of its own at login and got one
        Restored    = 8,    // a released pet, brought back by a game master
        Rerolled    = 9,    // a new temperament and new quirks, the row has the new ones
        Max
    };

    // dc_pet_log.from_slot and to_slot: a slot of character_pet, or this one for a pet that is new or gone
    constexpr uint8 PET_LOG_NOWHERE = 255;

    // One line in dc.pets.stable and one row in dc_pet_log, only for characters with stored pets (HasStoredPets).
    // Bots are only counted. The row goes into the transaction of the move, if there is one.
    AC_GAME_API void LogPetEvent(Player* player, PetLogEvent event, PetStable::PetInfo const& pet, uint8 fromSlot,
        uint8 toSlot, CharacterDatabaseTransaction trans = nullptr);

    // Released, for a pet that is deleted for good: the row in the log keeps what a game master needs to give it back,
    // then the identity goes.
    AC_GAME_API void LogReleasedPet(Player* player, PetStable::PetInfo const& pet, uint8 fromSlot,
        CharacterDatabaseTransaction trans = nullptr);

    // The same for a pet whose owner is offline: reads the pet from the database, so call it before the pet is deleted
    AC_GAME_API void LogReleasedOfflinePet(ObjectGuid::LowType owner, uint32 petNumber);

    AC_GAME_API char const* GetPetLogEventName(PetLogEvent event);

    // How often since the server started, for the hourly line
    AC_GAME_API uint64 GetPetEventCount(PetLogEvent event, bool bot);
}

#endif
