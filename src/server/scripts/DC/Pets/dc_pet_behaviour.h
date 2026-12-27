#ifndef DC_PET_BEHAVIOUR_H
#define DC_PET_BEHAVIOUR_H

#include "Define.h"

class Pet;
class Player;

// What the pets of players do by themselves: they greet, rest, roar after a boss and worry about their owner. The lines
// and the poses are data (dc_pet_chatter and dc_pet_rest_poses in the world database, written by
// tools/pets/gen_pet_life.py). Pets of bots do nothing of it.
namespace DCPets
{
    // dc_pet_chatter.mood
    enum class PetMood : uint8
    {
        Greets      = 1,
        Rests       = 2,
        BossKilled  = 3,
        OwnerHurt   = 4,
        Max
    };

    // At startup
    void LoadBehaviourData();

    // For a pet that has just come into the world. Lasts as long as the pet object does.
    void StartBehaviour(Player* owner, Pet* pet);

    // How many lines players got since the server started
    uint32 GetLineCount(PetMood mood);
}

#endif
