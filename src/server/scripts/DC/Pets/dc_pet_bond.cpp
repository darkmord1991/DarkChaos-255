/*
 * Dark Chaos - the bond with a class pet, and its trophies
 * ========================================================
 *
 * A pet that is out earns a point for every kill its owner gets credit for, more for elites and bosses, nothing for
 * what is grey to the owner. A hunter's pet also earns some with a meal. Ten levels, and none is ever lost:
 *   2 a title, 3 the second quirk, 5 a Temperament Tonic (hunter) or a name of its own (demon, ghoul, elemental),
 *   7 a glow the owner can turn off, 8 another title, 10 one more talent point (hunter pets).
 *
 * Bond and trophies (kills, bosses, deaths, meals, time together) are in the identity row of the pet. They grow in
 * memory and are written when the character is saved; a new level is written at once, together with what it gives. The
 * pets of bots have a bond level by the level of the bot, with the quirk and the talent point of it, and nothing else.
 */

#include "dc_pet_bond.h"
#include "dc_pet_identity.h"
#include "dc_pet_intro.h"
#include "Chat.h"
#include "Config.h"
#include "DatabaseEnv.h"
#include "Formulas.h"
#include "GameTime.h"
#include "Group.h"
#include "KillRewarder.h"
#include "Log.h"
#include "ObjectMgr.h"
#include "Pet.h"
#include "PetRolls.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "SpellMgr.h"
#include "WorldSession.h"
#include <algorithm>
#include <vector>

using namespace DarkChaos;

namespace
{
    constexpr uint32 POINTS_KILL = 1;
    constexpr uint32 POINTS_ELITE = 3;
    constexpr uint32 POINTS_BOSS = 25;
    constexpr uint32 POINTS_MEAL = 5;
    constexpr uint32 POINTS_FAVOURITE_MEAL = 10;

    // Six kinds of food in a row are one meal for the bond
    constexpr time_t MEAL_INTERVAL = 50 * MINUTE;

    constexpr uint32 SPELL_HEARTS = 52148;      // "Cosmetic - Love", three seconds

    constexpr uint32 TOGETHER_SECONDS = 10;

    // Written once at startup
    std::vector<uint32> levelPoints;            // of level 1, 2, ...
    float pointRate = 1.0f;
    bool isBondEnabled = false;

    // The row of a pet that can earn something. nullptr for the pets of bots and for a pet that is only summoned for a
    // moment.
    PetIdentity* GetRow(Player* owner, Pet* pet)
    {
        if (!isBondEnabled || !pet->isControlled() || pet->isTemporarySummoned() || !HasStoredPets(owner))
            return nullptr;

        return GetPetIdentity(owner, pet->GetCharmInfo()->GetPetNumber(), pet->GetEntry());
    }

    void Tell(Player const* owner, std::string const& text)
    {
        ChatHandler(owner->GetSession()).SendSysMessage(text);
    }

    void ApplyGlow(Pet* pet, PetIdentity const* identity)
    {
        // A glow on the pets of thousands of bots would be a burden for every client, so only pets with a row have it
        if (!identity || identity->BondLevel < DCPets::BOND_LEVEL_GLOW || identity->HasFlag(PET_IDENTITY_FLAG_NO_GLOW))
            pet->RemoveAurasDueToSpell(DCPets::SPELL_BOND_GLOW);
        else if (!pet->HasAura(DCPets::SPELL_BOND_GLOW) && sSpellMgr->GetSpellInfo(DCPets::SPELL_BOND_GLOW))
            pet->CastSpell(pet, DCPets::SPELL_BOND_GLOW, true);
    }

    void ReachLevel(Player* owner, Pet* pet, PetIdentity& identity, uint8 level)
    {
        uint8 const before = identity.BondLevel;
        identity.BondLevel = level;
        LOG_INFO("dc.pets.identity", "{} ({}): pet {} (creature {}) reached bond level {} with {} points",
            owner->GetName(), owner->GetGUID().ToString(), pet->GetCharmInfo()->GetPetNumber(), pet->GetEntry(),
            level, identity.Bond);

        bool const isHunterPet = pet->getPetType() == HUNTER_PET;
        auto const isNew = [before, level](uint8 reward) { return before < reward && level >= reward; };

        Tell(owner, Acore::StringFormat("Your bond with {} has grown to level {} of {}.", pet->GetName(), level,
            levelPoints.size()));
        pet->CastSpell(pet, SPELL_HEARTS, true);

        // Rolls the second quirk, and says so
        DCPets::ApplyIdentity(owner, pet);
        DCPets::ApplyBond(owner, pet);
        if (isNew(PetRolls::SECOND_QUIRK_BOND_LEVEL))
            owner->PetSpellInitialize();

        if (isNew(DCPets::BOND_LEVEL_TITLE) || isNew(DCPets::BOND_LEVEL_LAST_TITLE))
            Tell(owner, Acore::StringFormat("It has earned a title: {}.", DCPets::GetNameWithTitle(pet)));

        bool const getsTonic = isNew(DCPets::BOND_LEVEL_GIFT) && isHunterPet &&
            sObjectMgr->GetItemTemplate(DCPets::ITEM_TEMPERAMENT_TONIC);
        if (getsTonic)
        {
            Tell(owner, "You get a Temperament Tonic.");
            if (!owner->AddItem(DCPets::ITEM_TEMPERAMENT_TONIC, 1))
                owner->SendItemRetrievalMail(DCPets::ITEM_TEMPERAMENT_TONIC, 1);
        }
        else if (isNew(DCPets::BOND_LEVEL_GIFT) && !isHunterPet)
            Tell(owner, "You can now give it a name of your choice, on the pet page of the character window.");

        // In one piece: after a crash of the server the owner has both or neither, and a level is reached only once
        CharacterDatabaseTransaction trans = CharacterDatabase.BeginTransaction();
        SavePetProgress(owner, trans);
        if (getsTonic)
            owner->SaveInventoryAndGoldToDB(trans);
        CharacterDatabase.CommitTransaction(trans);

        if (isNew(DCPets::BOND_LEVEL_GLOW) && sSpellMgr->GetSpellInfo(DCPets::SPELL_BOND_GLOW))
            Tell(owner, "It glows now. The icon on the pet page of the character window turns that off and on.");

        if (isNew(DCPets::BOND_LEVEL_TALENT) && isHunterPet)
            Tell(owner, "It has one more talent point.");

        DCPets::CreditBond(owner, level);
    }

    void AddPoints(Player* owner, Pet* pet, PetIdentity& identity, uint32 points)
    {
        identity.HasNewProgress = true;

        // The part of a point that a rate leaves over is a chance for a whole one
        float const exact = points * pointRate;
        uint32 const whole = uint32(exact);
        identity.Bond += whole + (roll_chance_f((exact - whole) * 100.0f) ? 1 : 0);
        uint8 const level = PetRolls::GetBondLevel(levelPoints, identity.Bond);
        if (level > identity.BondLevel)
            ReachLevel(owner, pet, identity, level);
    }

    // For as long as this pet object lives, its event queue goes with it
    void CountTimeTogether(Pet* pet)
    {
        pet->m_Events.AddEventAtOffset([pet]()
        {
            Player* owner = pet->GetOwner();
            PetIdentity* identity = owner && pet->IsAlive() ? GetRow(owner, pet) : nullptr;
            if (identity)
            {
                identity->SecondsTogether += TOGETHER_SECONDS;
                identity->HasNewProgress = true;

                // Summoning the pet that is already out, and the start of an arena match, take it away
                ApplyGlow(pet, identity);
            }

            CountTimeTogether(pet);
        }, Seconds(TOGETHER_SECONDS));
    }
}

void DCPets::LoadBondData()
{
    levelPoints.clear();
    pointRate = std::max(0.0f, sConfigMgr->GetOption<float>("DC.Pets.Bond.Rate", 1.0f));
    isBondEnabled = false;
    if (!sConfigMgr->GetOption<bool>("DC.Pets.Bond.Enable", true) || !IsIdentityEnabled() || pointRate == 0.0f)
    {
        LOG_INFO("dc.pets.load", "Class pets: no bond, turned off");
        return;
    }

    if (QueryResult result = WorldDatabase.Query("SELECT level, points FROM dc_pet_bond_levels ORDER BY level"))
        do
        {
            Field const* fields = result->Fetch();
            uint32 const level = fields[0].Get<uint8>();
            uint32 const points = fields[1].Get<uint32>();
            if (level != levelPoints.size() + 1 || level > PetRolls::MAX_BOND_LEVEL ||
                points <= (levelPoints.empty() ? 0 : levelPoints.back()))
            {
                LOG_ERROR("dc.pets.load", "Table `dc_pet_bond_levels`: level {} with {} points left out, and all after "
                    "it. Levels are 1-{} without a gap, each needs more points than the one before", level, points,
                    PetRolls::MAX_BOND_LEVEL);
                break;
            }

            levelPoints.push_back(points);
        } while (result->NextRow());

    isBondEnabled = !levelPoints.empty();
    LOG_INFO("dc.pets.load", "Class pets: {} bond levels", levelPoints.size());
}

bool DCPets::IsBondEnabled()
{
    return isBondEnabled;
}

void DCPets::StartBond(Player* owner, Pet* pet)
{
    ApplyBond(owner, pet);
    if (PetIdentity const* identity = GetRow(owner, pet))
    {
        CountTimeTogether(pet);
        CreditBond(owner, identity->BondLevel);
    }
}

void DCPets::ApplyBond(Player* owner, Pet* pet)
{
    ApplyGlow(pet, GetRow(owner, pet));

    // A pet that is still loading has counted its points already, with GetBondTalentPoints
    if (pet->getPetType() == HUNTER_PET && !pet->isBeingLoaded() &&
        pet->GetFreeTalentPoints() + pet->m_usedTalentCount != pet->GetMaxTalentPointsForLevel(pet->GetLevel()))
        pet->InitTalentForLevel();
}

void DCPets::AddKill(Player* owner, Creature const* victim)
{
    Pet* pet = isBondEnabled ? owner->GetPet() : nullptr;
    if (!pet || !pet->IsAlive() || pet->isBeingLoaded())
        return;

    // The same creatures that give no experience
    if (victim->IsTotem() || victim->IsPet() || victim->IsCritter() ||
        victim->HasFlagsExtra(CREATURE_FLAG_EXTRA_NO_XP) ||
        victim->GetLevel() <= Acore::XP::GetGrayLevel(owner->GetLevel()))
        return;

    PetIdentity* identity = GetRow(owner, pet);
    if (!identity)
        return;

    bool const isBoss = victim->IsDungeonBoss() || victim->isWorldBoss();
    ++identity->Kills;
    if (isBoss)
        ++identity->BossKills;

    bool const isElite = victim->GetCreatureTemplate()->rank != CREATURE_ELITE_NORMAL;
    AddPoints(owner, pet, *identity, isBoss ? POINTS_BOSS : isElite ? POINTS_ELITE : POINTS_KILL);
}

void DCPets::AddMeal(Player* owner, Pet* pet, uint32 foodType)
{
    PetIdentity* identity = GetRow(owner, pet);
    if (!identity)
        return;

    ++identity->Feedings;
    identity->HasNewProgress = true;

    time_t const now = GameTime::GetGameTime().count();
    if (now < identity->LastMealForBond + MEAL_INTERVAL)
        return;

    identity->LastMealForBond = now;
    AddPoints(owner, pet, *identity, foodType == identity->FavouriteFood ? POINTS_FAVOURITE_MEAL : POINTS_MEAL);
}

void DCPets::AddDeath(Pet* pet)
{
    Player* owner = pet->GetOwner();
    if (PetIdentity* identity = owner ? GetRow(owner, pet) : nullptr)
    {
        ++identity->Deaths;
        identity->HasNewProgress = true;
    }
}

uint8 DCPets::GetBotBondLevel(Player const* owner)
{
    return isBondEnabled ? PetRolls::GetBondLevelOfBot(owner->GetLevel()) : 0;
}

std::pair<uint32, uint32> DCPets::GetBondRange(uint8 level)
{
    if (levelPoints.empty())
        return { 0, 0 };

    std::size_t const last = levelPoints.size();
    std::size_t const current = std::min<std::size_t>(level, last);
    return { current ? levelPoints[current - 1] : 0, levelPoints[std::min(current, last - 1)] };
}

uint8 DCPets::GetBondTalentPoints(Pet* pet)
{
    Player* owner = pet->getPetType() == HUNTER_PET && isBondEnabled ? pet->GetOwner() : nullptr;
    if (!owner)
        return 0;

    if (!HasStoredPets(owner))
        return GetBotBondLevel(owner) >= BOND_LEVEL_TALENT ? 1 : 0;

    PetIdentity const* identity = GetRow(owner, pet);
    return identity && identity->BondLevel >= BOND_LEVEL_TALENT ? 1 : 0;
}

std::string DCPets::GetNameWithTitle(Pet const* pet)
{
    PetTraits const* traits = GetPetTraits(pet);
    std::string const nature = traits ? DescribeTraits(traits->Nature, 0, 0, false) : "";
    if (nature.empty() || traits->BondLevel < BOND_LEVEL_TITLE)
        return pet->GetName();

    return Acore::StringFormat("{}{} the {}", traits->BondLevel >= BOND_LEVEL_LAST_TITLE ? "Faithful " : "",
        pet->GetName(), nature);
}

bool DCPets::CanName(Player* owner, Pet* pet)
{
    PetIdentity const* identity = GetRow(owner, pet);
    return identity && (pet->getPetType() == HUNTER_PET || identity->BondLevel >= BOND_LEVEL_GIFT);
}

uint32 DCPets::SetName(Player* owner, std::string const& name)
{
    Pet* pet = owner->GetPet();
    PetStable* stable = owner->GetPetStable();
    if (!pet || pet->isBeingLoaded() || !stable || !stable->CurrentPet ||
        stable->CurrentPet->PetNumber != pet->GetCharmInfo()->GetPetNumber())
        return BOND_NO_PET;

    if (!CanName(owner, pet))
        return BOND_TOO_LOW;

    if (ObjectMgr::CheckPetName(name, owner->GetSession()->GetSessionDbLocaleIndex()) != PET_NAME_SUCCESS)
        return BOND_BAD_NAME;

    uint32 const petNumber = pet->GetCharmInfo()->GetPetNumber();
    pet->SetName(name);
    pet->SetUInt32Value(UNIT_FIELD_PET_NAME_TIMESTAMP, uint32(GameTime::GetGameTime().count()));
    if (owner->GetGroup())
        owner->SetGroupUpdateFlag(GROUP_UPDATE_FLAG_PET_NAME);

    stable->CurrentPet->Name = name;
    stable->CurrentPet->WasRenamed = true;

    CharacterDatabasePreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_UPD_CHAR_PET_NAME);
    stmt->SetData(0, name);
    stmt->SetData(1, owner->GetGUID().GetCounter());
    stmt->SetData(2, petNumber);
    CharacterDatabase.Execute(stmt);

    // The ghoul gets another name with every summon, unless it has this
    PetIdentity* identity = GetRow(owner, pet);
    if (!identity->HasFlag(PET_IDENTITY_FLAG_NAMED))
        SetPetFlag(owner, petNumber, *identity, PET_IDENTITY_FLAG_NAMED, true);
    return BOND_OK;
}

uint32 DCPets::SetGlow(Player* owner, bool on)
{
    Pet* pet = owner->GetPet();
    PetIdentity* identity = pet && !pet->isBeingLoaded() ? GetRow(owner, pet) : nullptr;
    if (!identity)
        return BOND_NO_PET;

    if (identity->BondLevel < BOND_LEVEL_GLOW)
        return BOND_TOO_LOW;

    if (identity->HasFlag(PET_IDENTITY_FLAG_NO_GLOW) == on)
        SetPetFlag(owner, pet->GetCharmInfo()->GetPetNumber(), *identity, PET_IDENTITY_FLAG_NO_GLOW, !on);
    ApplyBond(owner, pet);
    return BOND_OK;
}

class dc_pet_bond_player : public PlayerScript
{
public:
    dc_pet_bond_player() : PlayerScript("dc_pet_bond_player",
        { PLAYERHOOK_ON_REWARD_KILL_REWARDER, PLAYERHOOK_ON_SAVE }) { }

    // Once for every member of a group who gets something for this kill
    void OnPlayerRewardKillRewarder(Player* player, KillRewarder* rewarder, bool /*isDungeon*/,
        float& /*rate*/) override
    {
        Unit* victim = rewarder->GetVictim();
        if (Creature const* creature = victim ? victim->ToCreature() : nullptr)
            DCPets::AddKill(player, creature);
    }

    void OnPlayerSave(Player* player) override
    {
        SavePetProgress(player);
    }
};

class dc_pet_bond_unit : public UnitScript
{
public:
    dc_pet_bond_unit() : UnitScript("dc_pet_bond_unit", true, { UNITHOOK_ON_UNIT_DEATH }) { }

    void OnUnitDeath(Unit* unit, Unit* /*killer*/) override
    {
        if (Pet* pet = unit->ToPet())
            DCPets::AddDeath(pet);
    }
};

void AddSC_dc_pet_bond()
{
    new dc_pet_bond_player();
    new dc_pet_bond_unit();
}
