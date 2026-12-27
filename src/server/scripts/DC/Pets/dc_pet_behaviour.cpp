/*
 * Dark Chaos - what class pets do by themselves
 * =============================================
 *
 *  - greets:     a moment after it appeared, once in half an hour,
 *  - rests:      its owner stands still for DC.Pets.Behaviour.RestSeconds. It lies or sits down, if its model can,
 *  - boss:       a roar and a line after a boss both of them had a part in,
 *  - owner hurt: a line when its owner is in a fight and below a quarter of the health, once in three minutes.
 *
 * Only for pets with an identity row, so not for those of bots, and not in battlegrounds and arenas. Everybody sees
 * the poses and animations, the lines go to the owner alone. There is no line for the death of the owner: the pet is
 * gone in the same moment.
 *
 * One event on the pet's own queue looks every two seconds, and four times a second while the pet lies there, so that
 * it does not slide along when its owner walks away.
 */

#include "dc_pet_behaviour.h"
#include "Chat.h"
#include "Config.h"
#include "DBCStores.h"
#include "DataMap.h"
#include "DatabaseEnv.h"
#include "GameTime.h"
#include "KillRewarder.h"
#include "Log.h"
#include "Map.h"
#include "Pet.h"
#include "PetIdentity.h"
#include "Player.h"
#include "Random.h"
#include "ScriptMgr.h"
#include <algorithm>
#include <array>
#include <atomic>
#include <string>
#include <tuple>
#include <unordered_map>
#include <vector>

using namespace DarkChaos;
using DCPets::PetMood;

namespace
{
    constexpr Milliseconds LOOK_INTERVAL = 2s;
    constexpr Milliseconds LOOK_INTERVAL_RESTING = 250ms;
    constexpr uint8 GREETING_TRIES = 5;             // ten seconds; then it has something better to do
    constexpr float OWNER_IS_NEAR = 12.0f;
    constexpr float OWNER_MOVED = 1.0f;
    constexpr float BOSS_RANGE = 60.0f;
    constexpr int32 HURT_PCT = 25;
    constexpr int32 HEALTHY_PCT = 50;               // from here on it can be hurt again

    // How long a pet has nothing new to say, by mood
    constexpr std::array<time_t, std::size_t(PetMood::Max)> LINE_INTERVALS =
        { 0, 30 * MINUTE, 10 * MINUTE, 0, 3 * MINUTE };
    static_assert(LINE_INTERVALS.size() == std::tuple_size_v<decltype(PetIdentity::NextLineAt)>);

    struct Line
    {
        uint32 Id;
        PetMood Mood;
        uint8 CreatureType;
        uint8 Nature;
        uint32 Emote;
        std::string Text;
    };

    // Written once at startup
    std::vector<Line> lines;
    std::unordered_map<uint32, uint8> restPoses;    // by family
    Milliseconds restTime = 45s;
    bool isEnabled = false;

    // The maps have threads of their own
    std::array<std::atomic<uint32>, std::size_t(PetMood::Max)> lineCounts;

    struct Behaviour : public DataMap::Base
    {
        Position OwnerPlace;
        Milliseconds OwnerStoodFor = 0ms;
        uint8 GreetingTries = GREETING_TRIES;
        uint32 LastLine = 0;
        bool IsStarted = false;
        bool IsResting = false;
        bool SawBossDie = false;
        bool OwnerWasHurt = false;
    };

    constexpr char const* BEHAVIOUR = "DCPetBehaviour";

    Behaviour* GetBehaviour(Pet* pet)
    {
        return pet->CustomData.GetDefault<Behaviour>(BEHAVIOUR);
    }

    Line const* PickLine(Pet const* pet, PetMood mood, uint32 without)
    {
        PetTraits const* traits = GetPetTraits(pet);
        uint32 const type = pet->GetCreatureTemplate()->type;
        std::vector<Line const*> fitting;
        for (Line const& line : lines)
            if (line.Mood == mood && line.Id != without && (!line.CreatureType || line.CreatureType == type) &&
                (!line.Nature || (traits && line.Nature == traits->Nature)))
                fitting.push_back(&line);
        return fitting.empty() ? nullptr : fitting[urand(0, fitting.size() - 1)];
    }

    // Nothing happens when the pet has said something like it a short time ago
    void Speak(Player* owner, Pet* pet, Behaviour& behaviour, PetMood mood)
    {
        PetIdentity* identity = GetPetIdentity(owner, pet->GetCharmInfo()->GetPetNumber(), pet->GetEntry());
        time_t const now = GameTime::GetGameTime().count();
        if (!identity || now < identity->NextLineAt[std::size_t(mood)])
            return;

        Line const* line = PickLine(pet, mood, behaviour.LastLine);
        if (!line)
            return;

        identity->NextLineAt[std::size_t(mood)] = now + LINE_INTERVALS[std::size_t(mood)];
        behaviour.LastLine = line->Id;
        ++lineCounts[std::size_t(mood)];

        WorldPacket data;
        ChatHandler::BuildChatPacket(data, CHAT_MSG_MONSTER_EMOTE, line->Text, LANG_UNIVERSAL, CHAT_TAG_NONE,
            pet->GetGUID(), pet->GetName(), owner->GetGUID(), owner->GetName());
        owner->SendDirectMessage(&data);

        if (line->Emote && !pet->IsInCombat() && pet->IsStandState())
            pet->HandleEmoteCommand(line->Emote);
    }

    bool IsCalm(Player const* owner, Pet const* pet)
    {
        return !owner->IsInCombat() && !pet->IsInCombat() && !owner->isMoving() && pet->IsStopped() &&
            !pet->IsInWater() && !pet->IsNonMeleeSpellCast(false) && !pet->isPossessed() &&
            !pet->HasUnitState(UNIT_STATE_CONTROLLED) && pet->IsWithinDist(owner, OWNER_IS_NEAR);
    }

    void Greet(Player* owner, Pet* pet, Behaviour& behaviour)
    {
        if (!behaviour.GreetingTries)
            return;

        --behaviour.GreetingTries;
        if (!IsCalm(owner, pet))
            return;

        behaviour.GreetingTries = 0;
        pet->SetFacingToObject(owner);
        Speak(owner, pet, behaviour, PetMood::Greets);
    }

    void GetUp(Pet* pet, Behaviour& behaviour)
    {
        behaviour.OwnerStoodFor = 0ms;
        if (!behaviour.IsResting)
            return;

        behaviour.IsResting = false;
        pet->SetStandState(UNIT_STAND_STATE_STAND);
    }

    void Rest(Player* owner, Pet* pet, Behaviour& behaviour, Milliseconds passed)
    {
        if (!IsCalm(owner, pet) || owner->GetExactDist(behaviour.OwnerPlace) > OWNER_MOVED)
        {
            behaviour.OwnerPlace.Relocate(*owner);
            GetUp(pet, behaviour);
            return;
        }

        behaviour.OwnerStoodFor += passed;
        if (behaviour.IsResting || behaviour.OwnerStoodFor < restTime)
            return;

        behaviour.IsResting = true;
        auto const pose = restPoses.find(pet->GetCreatureTemplate()->family);
        if (pose != restPoses.end())
            pet->SetStandState(pose->second);
        Speak(owner, pet, behaviour, PetMood::Rests);
    }

    void LookAfterOwner(Player* owner, Pet* pet, Behaviour& behaviour)
    {
        if (owner->HealthAbovePct(HEALTHY_PCT))
            behaviour.OwnerWasHurt = false;
        else if (!behaviour.OwnerWasHurt && owner->IsAlive() && owner->IsInCombat() && owner->HealthBelowPct(HURT_PCT))
        {
            behaviour.OwnerWasHurt = true;
            Speak(owner, pet, behaviour, PetMood::OwnerHurt);
        }
    }

    void Look(Pet* pet, Milliseconds passed)
    {
        Behaviour& behaviour = *GetBehaviour(pet);
        Player* owner = pet->GetOwner();
        if (owner && pet->IsAlive() && pet->IsInWorld() && !pet->GetMap()->IsBattlegroundOrArena())
        {
            Greet(owner, pet, behaviour);
            Rest(owner, pet, behaviour, passed);
            LookAfterOwner(owner, pet, behaviour);
            if (behaviour.SawBossDie)
            {
                pet->SendAIReaction(AI_REACTION_HOSTILE);       // the sound it makes when it attacks
                Speak(owner, pet, behaviour, PetMood::BossKilled);
            }
        }

        behaviour.SawBossDie = false;
        Milliseconds const next = pet->IsStandState() ? LOOK_INTERVAL : LOOK_INTERVAL_RESTING;
        pet->m_Events.AddEventAtOffset([pet, next]() { Look(pet, next); }, next);
    }

    bool IsUsable(Line const& line)
    {
        // The client puts the name in the place of %s, and any other % would make it read what is not there
        if (line.Mood < PetMood::Greets || line.Mood >= PetMood::Max || line.Text.rfind("%s ", 0) != 0 ||
            std::count(line.Text.begin(), line.Text.end(), '%') != 1)
        {
            LOG_ERROR("dc.pets.load", "Table `dc_pet_chatter`: row {} left out. The mood is 1-{}, and the text starts "
                "with \"%s \" and has no other %", line.Id, uint32(PetMood::Max) - 1);
            return false;
        }

        if (line.Emote && !sEmotesStore.LookupEntry(line.Emote))
        {
            LOG_ERROR("dc.pets.load", "Table `dc_pet_chatter`: row {} left out, emote {} is not in Emotes.dbc", line.Id,
                line.Emote);
            return false;
        }

        return true;
    }
}

void DCPets::LoadBehaviourData()
{
    lines.clear();
    restPoses.clear();
    isEnabled = sConfigMgr->GetOption<bool>("DC.Pets.Behaviour.Enable", true);
    restTime = Seconds(std::max<uint32>(sConfigMgr->GetOption<uint32>("DC.Pets.Behaviour.RestSeconds", 45), 5));

    if (QueryResult result =
        WorldDatabase.Query("SELECT id, mood, creature_type, nature, emote, text FROM dc_pet_chatter ORDER BY id"))
        do
        {
            Field const* fields = result->Fetch();
            Line const line{ fields[0].Get<uint16>(), PetMood(fields[1].Get<uint8>()), fields[2].Get<uint8>(),
                fields[3].Get<uint8>(), fields[4].Get<uint16>(), fields[5].Get<std::string>() };
            if (IsUsable(line))
                lines.push_back(line);
        } while (result->NextRow());

    if (QueryResult result = WorldDatabase.Query("SELECT family, stand_state FROM dc_pet_rest_poses"))
        do
        {
            Field const* fields = result->Fetch();
            uint8 const pose = fields[1].Get<uint8>();
            if (pose == UNIT_STAND_STATE_SIT || pose == UNIT_STAND_STATE_SLEEP)
                restPoses[fields[0].Get<uint32>()] = pose;
            else
                LOG_ERROR("dc.pets.load", "Table `dc_pet_rest_poses`: family {} left out, only 1 (sits) and 3 (lies) "
                    "are poses, not {}", fields[0].Get<uint32>(), pose);
        } while (result->NextRow());

    LOG_INFO("dc.pets.load", "Class pets: {} lines, {} families that lie or sit down, {}", lines.size(),
        restPoses.size(), isEnabled ? "in use" : "turned off");
}

void DCPets::StartBehaviour(Player* owner, Pet* pet)
{
    if (!isEnabled || !pet->isControlled() || pet->isTemporarySummoned() || !HasStoredPets(owner))
        return;

    Behaviour& behaviour = *GetBehaviour(pet);
    if (behaviour.IsStarted)
        return;

    behaviour.IsStarted = true;
    behaviour.OwnerPlace.Relocate(*owner);
    pet->m_Events.AddEventAtOffset([pet]() { Look(pet, LOOK_INTERVAL); }, LOOK_INTERVAL);
}

uint32 DCPets::GetLineCount(PetMood mood)
{
    return mood < PetMood::Max ? lineCounts[std::size_t(mood)].load() : 0;
}

class dc_pet_behaviour_player : public PlayerScript
{
public:
    dc_pet_behaviour_player() : PlayerScript("dc_pet_behaviour_player", { PLAYERHOOK_ON_REWARD_KILL_REWARDER }) { }

    // Once for every member of a group who gets something for this kill
    void OnPlayerRewardKillRewarder(Player* player, KillRewarder* rewarder, bool /*isDungeon*/,
        float& /*rate*/) override
    {
        Unit* victim = rewarder->GetVictim();
        Creature const* boss = victim ? victim->ToCreature() : nullptr;
        if (!boss || (!boss->IsDungeonBoss() && !boss->isWorldBoss()))
            return;

        // The pets of bots have none
        Pet* pet = player->GetPet();
        Behaviour* behaviour = pet ? pet->CustomData.Get<Behaviour>(BEHAVIOUR) : nullptr;
        if (behaviour && pet->IsAlive() && pet->IsWithinDistInMap(boss, BOSS_RANGE))
            behaviour->SawBossDie = true;
    }
};

void AddSC_dc_pet_behaviour()
{
    new dc_pet_behaviour_player();
}
