#ifndef DC_PET_STATE_H
#define DC_PET_STATE_H

#include "CharmInfo.h"
#include "DataMap.h"
#include "Pet.h"
#include "PetCounters.h"
#include "Player.h"
#include "Timer.h"
#include "WorldSession.h"
#include <string>

namespace DarkChaos
{
    // Where a character's own pet is. dc_bench_fight stores these numbers (pet_state_start, pet_state_end), so they
    // never change their meaning.
    enum class PetState : uint8
    {
        None    = 0,    // owns no pet, or none that can be called (all stabled)
        Out     = 1,
        Dead    = 2,
        NotOut  = 3,    // owns one, but it is not called or summoned
        PutAway = 4,    // by a mount, vehicle, flight, ship or teleport: comes back by itself
        Held    = 5,    // out, but passive or told to stay, and not fighting
        NoWay   = 6     // out, but found no way to its target
    };

    // Reads flags only: no database, no search. Call it on the map thread of the player.
    inline PetState GetPetState(Player const* player)
    {
        if (Pet* pet = player->GetPet())
        {
            if (!pet->IsAlive())
                return PetState::Dead;

            if (pet->CanNotReachTarget())
                return PetState::NoWay;

            CharmInfo const* charmInfo = pet->GetCharmInfo();
            if (!pet->GetVictim() &&
                (pet->HasReactState(REACT_PASSIVE) || (charmInfo && charmInfo->HasCommandState(COMMAND_STAY))))
                return PetState::Held;

            return PetState::Out;
        }

        PetStable const* stable = player->GetPetStable();
        if (!stable || (!stable->CurrentPet && stable->UnslottedPets.empty()))
            return PetState::None;

        // A hunter's pet stays dead until it is revived. Every other pet is summoned with full health.
        PetStable::PetInfo const* stored =
            stable->CurrentPet ? &stable->CurrentPet.value() : &stable->UnslottedPets.front();
        if (stored->Type == HUNTER_PET && !stored->Health)
            return PetState::Dead;

        return player->GetTemporaryUnsummonedPetNumber() ? PetState::PutAway : PetState::NotOut;
    }

    inline char const* GetPetStateName(PetState state)
    {
        switch (state)
        {
            case PetState::None:
                return "none";
            case PetState::Out:
                return "out";
            case PetState::Dead:
                return "dead";
            case PetState::NotOut:
                return "not out";
            case PetState::PutAway:
                return "put away";
            case PetState::Held:
                return "out, passive or staying";
            case PetState::NoWay:
                return "out, no way to its target";
        }
        return "unknown";
    }

    inline bool IsBotPet(Pet const* pet)
    {
        Player const* owner = pet->GetOwner();
        return owner && owner->GetSession() && owner->GetSession()->IsBot();
    }

    // Kept on the pet (Object::CustomData): when it last gave up a chase. Its "cannot reach" flag is of no use after
    // the fact, the walk back to the owner clears it at once.
    struct PetChaseNote : public DataMap::Base
    {
        uint32 givenUpMs = 0;
        uint32 messageMs = 0;   // when the owner was told about the target
        ObjectGuid target;      // left alone for a while, see PetMovement.h
    };

    // Short enough to fit into the string itself, so a lookup allocates nothing.
    inline std::string const PET_CHASE_NOTE_KEY = "DCPetChase";

    inline PetChaseNote* NotePetChaseGivenUp(Pet* pet)
    {
        PetCounters::Count(PetCounter::ChaseGivenUp, IsBotPet(pet));
        PetChaseNote* note = pet->CustomData.GetDefault<PetChaseNote>(PET_CHASE_NOTE_KEY);
        note->givenUpMs = getMSTime();
        return note;
    }

    // Whether the pet gave up a chase after `sinceMs` (getMSTime).
    inline bool HasPetGivenUpChaseSince(Pet const* pet, uint32 sinceMs)
    {
        PetChaseNote const* note = pet->CustomData.Get<PetChaseNote>(PET_CHASE_NOTE_KEY);
        uint32 const now = getMSTime();
        return note && getMSTimeDiff(note->givenUpMs, now) <= getMSTimeDiff(sinceMs, now);
    }
}

#endif
