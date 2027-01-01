/*
 * Dark Chaos - temperament, quirks, size and favourite food of class pets
 * =======================================================================
 *
 * A temperament and a quirk are passive spells. The pet learns them each time it appears, as PETSPELL_FAMILY like its
 * family passives, so nothing of it is saved with the pet: dc_pet_identity has the numbers, and a bot's pet does not
 * even need those.
 *
 * What a pet is like is rolled when it first appears, or before that for one that stands in the stable, so its hunter
 * can see it there.
 */

#include "dc_pet_identity.h"
#include "dc_pet_bond.h"
#include "dc_pet_feeding.h"
#include "dc_pet_wild_variants.h"
#include "CharmInfo.h"
#include "Chat.h"
#include "Config.h"
#include "DBCStores.h"
#include "DatabaseEnv.h"
#include "GameTime.h"
#include "Log.h"
#include "MotionMaster.h"
#include "ObjectMgr.h"
#include "PathGenerator.h"
#include "Pet.h"
#include "PetLog.h"
#include "PetRolls.h"
#include "PetTalentSets.h"
#include "Player.h"
#include "Random.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "StableRoll.h"
#include <algorithm>
#include <array>
#include <vector>

using namespace DarkChaos;

namespace
{
    enum RollSalt : uint32
    {
        SALT_NATURE     = 0x50455400,
        SALT_QUIRK      = 0x50455401,
        SALT_RARITY     = 0x50455402,
        SALT_SIZE       = 0x50455403,
        SALT_FOOD       = 0x50455404,
        SALT_QUIRK2     = 0x50455405,
        SALT_RARITY2    = 0x50455406
    };

    struct Nature
    {
        uint8 Id;
        uint32 Spell;
    };

    // Written once at startup
    std::vector<Nature> natures;
    std::vector<PetRolls::Quirk> quirks;
    bool isEnabled = false;
    uint32 botRedrawSeconds = 0;

    bool IsUsable(char const* table, uint32 id, uint32 spellId)
    {
        SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(spellId);
        if (!id || !spellInfo || !spellInfo->IsPassive())
        {
            LOG_ERROR("dc.pets.load", "Table `{}`: row {} left out, spell {} {}", table, id, spellId,
                spellInfo ? "is not passive" : "is not in Spell.dbc");
            return false;
        }

        return true;
    }

    uint8 PickNature(uint32 roll, uint8 without = 0)
    {
        std::vector<uint8> pool;
        for (Nature const& nature : natures)
            if (nature.Id != without)
                pool.push_back(nature.Id);
        return pool.empty() ? 0 : pool[roll % pool.size()];
    }

    // CreatureFamily.dbc petFoodMask, 0 for pets that cannot be fed and when food gives no bonus
    uint32 GetDiet(PetType type, uint32 entry)
    {
        CreatureTemplate const* creatureInfo =
            type == HUNTER_PET && DCPets::HasFoodBonus() ? sObjectMgr->GetCreatureTemplate(entry) : nullptr;
        CreatureFamilyEntry const* family =
            creatureInfo ? sCreatureFamilyStore.LookupEntry(creatureInfo->family) : nullptr;
        return family ? family->petFoodMask : 0;
    }

    // The same bot and creature always give the same traits, except in a test where they are drawn again every
    // DC.Pets.Identity.BotRedrawHours. Size and favourite food never change, so nothing that can be seen jumps.
    PetTraits GetBotTraits(Player const* owner, Pet const* pet)
    {
        uint32 const seed = StableRoll(owner->GetGUID().GetCounter(), pet->GetEntry());
        uint32 const draw =
            botRedrawSeconds ? StableRoll(seed, uint32(GameTime::GetGameTime().count() / botRedrawSeconds)) : seed;

        PetTraits traits;
        traits.Nature = PickNature(StableRoll(draw, SALT_NATURE));
        traits.Quirk1 = PetRolls::PickQuirk(quirks, StableRoll(draw, SALT_RARITY), StableRoll(draw, SALT_QUIRK));
        traits.BondLevel = DCPets::GetBotBondLevel(owner);
        if (traits.BondLevel >= PetRolls::SECOND_QUIRK_BOND_LEVEL)
            traits.Quirk2 = PetRolls::PickQuirk(quirks, StableRoll(draw, SALT_RARITY2), StableRoll(draw, SALT_QUIRK2),
                traits.Quirk1);
        traits.SizePct = PetRolls::GetSizePct(StableRoll(seed, SALT_SIZE));
        traits.FavouriteFood = PetRolls::PickFavouriteFood(GetDiet(pet->getPetType(), pet->GetEntry()),
            StableRoll(seed, SALT_FOOD));
        return traits;
    }

    uint8 RollQuirk(uint8 without1 = 0, uint8 without2 = 0)
    {
        return PetRolls::PickQuirk(quirks, rand32(), rand32(), without1, without2);
    }

    // An Alpha, an Elder or a Runt has something out of the ordinary
    uint8 RollFirstQuirk(PetIdentity const& identity, uint8 without1 = 0, uint8 without2 = 0)
    {
        if (!identity.Variant)
            return RollQuirk(without1, without2);
        return PetRolls::PickQuirk(quirks, PetRolls::GetUncommonRarityRoll(rand32()), rand32(), without1, without2);
    }

    bool HasSecondQuirkSlot(PetIdentity const& identity)
    {
        return DCPets::IsBondEnabled() && identity.BondLevel >= PetRolls::SECOND_QUIRK_BOND_LEVEL;
    }

    // True if something had never been rolled
    bool RollMissing(PetIdentity& identity, PetType type)
    {
        bool rolled = false;
        if (!identity.Nature)
        {
            identity.Nature = PickNature(rand32());
            rolled = true;
        }

        if (!identity.Quirk1)
        {
            identity.Quirk1 = RollFirstQuirk(identity);
            rolled = true;
        }

        if (!identity.Quirk2 && HasSecondQuirkSlot(identity))
        {
            identity.Quirk2 = RollQuirk(identity.Quirk1);
            rolled = true;
        }

        if (!identity.SizePct)
        {
            uint8 const variantSize = DCPets::GetVariantSizePct(identity.Variant);
            identity.SizePct = variantSize ? variantSize : PetRolls::GetSizePct(rand32());
            rolled = true;
        }

        if (uint32 const diet = identity.FavouriteFood ? 0 : GetDiet(type, identity.Entry))
            if ((identity.FavouriteFood = PetRolls::PickFavouriteFood(diet, rand32())))
                rolled = true;

        return rolled;
    }

    PetTraits ToTraits(PetIdentity const& identity)
    {
        PetTraits traits;
        traits.Nature = identity.Nature;
        traits.Quirk1 = identity.Quirk1;
        traits.SizePct = identity.SizePct ? identity.SizePct : 100;
        traits.Variant = identity.Variant;
        if (DCPets::IsBondEnabled())
        {
            traits.Quirk2 = identity.Quirk2;
            traits.BondLevel = identity.BondLevel;
        }

        traits.FavouriteFood = DCPets::HasFoodBonus() ? identity.FavouriteFood : 0;
        return traits;
    }

    std::array<uint32, 3> GetSpells(PetTraits const& traits)
    {
        return { DCPets::GetNatureSpell(traits.Nature), DCPets::GetQuirkSpell(traits.Quirk1),
            DCPets::GetQuirkSpell(traits.Quirk2) };
    }

    // Bots wear skins that can be large already, those get no larger (Playerbots.DCCosmetics.PetSkins.MaxScale)
    float GetSizeFactor(Player const* owner, Pet const* pet, uint8 sizePct)
    {
        float const factor = sizePct / 100.0f;
        if (factor <= 1.0f || HasStoredPets(owner))
            return factor;

        static float const maxScale =
            sConfigMgr->GetOption<float>("Playerbots.DCCosmetics.PetSkins.MaxScale", 1.6f, false);
        CreatureDisplayInfoEntry const* display = sCreatureDisplayInfoStore.LookupEntry(pet->GetDisplayId());
        float const usual = (display ? display->scale : 1.0f) * pet->GetObjectScale() / pet->GetSizeFactor();
        return usual > 0.0f ? std::min(factor, std::max(1.0f, maxScale / usual)) : factor;
    }

    void Apply(Player* owner, Pet* pet, PetTraits const& traits)
    {
        std::array<uint32, 3> const spells = GetSpells(traits);
        if (PetTraits const* before = GetPetTraits(pet))
            for (uint32 spell : GetSpells(*before))
                if (spell && std::find(spells.begin(), spells.end(), spell) == spells.end())
                    pet->removeSpell(spell, false, false);

        // Not saved with the pet, like the passives of its family
        for (uint32 spell : spells)
            if (spell)
                pet->addSpell(spell, ACT_DECIDE, PETSPELL_NEW, PETSPELL_FAMILY);

        SetPetTraits(pet, traits);
        pet->SetSizeFactor(GetSizeFactor(owner, pet, traits.SizePct));
    }

    PetIdentity* GetStoredIdentity(Player* owner, Pet* pet)
    {
        uint32 const petNumber = pet->GetCharmInfo()->GetPetNumber();
        if (!petNumber || !pet->isControlled() || pet->isTemporarySummoned())
            return nullptr;

        if (PetIdentity* identity = GetPetIdentity(owner, petNumber, pet->GetEntry()))
            return identity;

        PetStable::PetInfo info;
        pet->FillPetInfo(&info);
        PetIdentity* identity = GetOrCreatePetIdentity(owner, info, PetOrigin::Before);
        if (identity)
            identity->TalentSet = GetPetTalentSet(owner);

        return identity;
    }

    void LogTraits(char const* what, Player const* owner, uint32 petNumber, PetIdentity const& identity)
    {
        LOG_INFO("dc.pets.identity",
            "{} ({}): pet {} (creature {}) {}: temperament {}, quirks {} and {}, size {}%, favourite food {}, "
            "variant {}",
            owner->GetName(), owner->GetGUID().ToString(), petNumber, identity.Entry, what,
            identity.Nature, identity.Quirk1, identity.Quirk2, identity.SizePct, identity.FavouriteFood,
            identity.Variant);
    }

    std::string GetSpellText(uint32 spellId, bool asLink)
    {
        SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(spellId);
        char const* name = spellInfo ? spellInfo->SpellName[LOCALE_enUS] : nullptr;
        if (!name)
            return "";

        return asLink ? Acore::StringFormat("|cff71d5ff|Hspell:{}|h[{}]|h|r", spellId, name) : name;
    }
}

void DCPets::LoadIdentityData()
{
    natures.clear();
    quirks.clear();
    botRedrawSeconds = sConfigMgr->GetOption<uint32>("DC.Pets.Identity.BotRedrawHours", 0) * HOUR;

    if (QueryResult result = WorldDatabase.Query("SELECT id, spell FROM dc_pet_natures ORDER BY id"))
        do
        {
            Field const* fields = result->Fetch();
            Nature const nature{ fields[0].Get<uint8>(), fields[1].Get<uint32>() };
            if (IsUsable("dc_pet_natures", nature.Id, nature.Spell))
                natures.push_back(nature);
        } while (result->NextRow());

    if (QueryResult result = WorldDatabase.Query("SELECT id, weight, spell FROM dc_pet_quirks ORDER BY id"))
        do
        {
            Field const* fields = result->Fetch();
            PetRolls::Quirk const quirk{ fields[0].Get<uint8>(), fields[1].Get<uint8>(), fields[2].Get<uint32>() };
            if (IsUsable("dc_pet_quirks", quirk.Id, quirk.Spell))
                quirks.push_back(quirk);
        } while (result->NextRow());

    isEnabled = sConfigMgr->GetOption<bool>("DC.Pets.Identity.Enable", true) && !natures.empty() && !quirks.empty();
    LOG_INFO("dc.pets.load", "Class pets: {} temperaments, {} quirks, {}", natures.size(), quirks.size(),
        isEnabled ? "in use" : "turned off");
}

bool DCPets::IsIdentityEnabled()
{
    return isEnabled;
}

uint32 DCPets::GetNatureSpell(uint8 nature)
{
    auto const itr = std::find_if(natures.begin(), natures.end(),
        [nature](Nature const& other) { return other.Id == nature; });
    return itr != natures.end() ? itr->Spell : 0;
}

uint32 DCPets::GetQuirkSpell(uint8 quirk)
{
    auto const itr = std::find_if(quirks.begin(), quirks.end(),
        [quirk](PetRolls::Quirk const& other) { return other.Id == quirk; });
    return itr != quirks.end() ? itr->Spell : 0;
}

void DCPets::ApplySize(Player* owner, Pet* pet)
{
    if (!isEnabled || !pet->isControlled())
        return;

    if (!HasStoredPets(owner))
    {
        pet->SetSizeFactor(GetSizeFactor(owner, pet, GetBotTraits(owner, pet).SizePct));
        return;
    }

    PetIdentity const* identity = GetPetIdentity(owner, pet->GetCharmInfo()->GetPetNumber(), pet->GetEntry());
    if (identity && identity->SizePct)
        pet->SetSizeFactor(GetSizeFactor(owner, pet, identity->SizePct));
}

void DCPets::ApplyIdentity(Player* owner, Pet* pet)
{
    if (!isEnabled || !pet->isControlled())
        return;

    if (!HasStoredPets(owner))
    {
        Apply(owner, pet, GetBotTraits(owner, pet));
        return;
    }

    PetIdentity* identity = GetStoredIdentity(owner, pet);
    if (!identity)
        return;

    PetIdentity const before = *identity;
    if (RollMissing(*identity, pet->getPetType()))
    {
        uint32 const petNumber = pet->GetCharmInfo()->GetPetNumber();
        SavePetTraits(owner, petNumber, *identity);
        LogTraits("rolled", owner, petNumber, *identity);
    }

    Apply(owner, pet, ToTraits(*identity));

    // Once in the life of a pet. Later it stands in its spellbook, on the pet page and in its tooltip.
    if (!before.Nature)
        ChatHandler(owner->GetSession()).SendSysMessage(DescribePet(pet));
    else if (before.Quirk1 != identity->Quirk1 || before.Quirk2 != identity->Quirk2)
        ChatHandler(owner->GetSession()).SendSysMessage(
            Acore::StringFormat("{} has a new quirk. {}", pet->GetName(), DescribePet(pet)));
    else if (before.FavouriteFood != identity->FavouriteFood)
        ChatHandler(owner->GetSession()).SendSysMessage(
            Acore::StringFormat("{} has a favorite food. {}", pet->GetName(),
                DescribeFavouriteFood(identity->FavouriteFood)));
}

void DCPets::RollInStable(Player* owner, PetStable::PetInfo const& info)
{
    PetIdentity* identity = isEnabled ? GetOrCreatePetIdentity(owner, info, PetOrigin::Before) : nullptr;
    if (!identity || !RollMissing(*identity, info.Type))
        return;

    SavePetTraits(owner, info.PetNumber, *identity);
    LogTraits("rolled in the stable", owner, info.PetNumber, *identity);
}

bool DCPets::SetTraits(Player* owner, Pet* pet, PetTraits const& traits)
{
    PetIdentity* identity = isEnabled && HasStoredPets(owner) ? GetStoredIdentity(owner, pet) : nullptr;
    if (!identity || (traits.Nature && !GetNatureSpell(traits.Nature)) ||
        (traits.Quirk1 && !GetQuirkSpell(traits.Quirk1)) || (traits.Quirk2 && !GetQuirkSpell(traits.Quirk2)) ||
        (traits.Variant && traits.Variant != identity->Variant && !GetVariantSpell(traits.Variant)) ||
        (traits.FavouriteFood && (!GetFoodName(traits.FavouriteFood) || pet->getPetType() != HUNTER_PET)) ||
        (!IsBondEnabled() && (traits.Quirk2 || traits.BondLevel)))
        return false;

    identity->Nature = traits.Nature;
    identity->Quirk1 = traits.Quirk1;
    identity->SizePct = traits.SizePct;
    identity->Variant = traits.Variant;
    if (IsBondEnabled())
    {
        identity->Quirk2 = traits.Quirk2;
        if (identity->BondLevel != traits.BondLevel)
            identity->Bond = GetBondRange(traits.BondLevel).first;
        identity->BondLevel = traits.BondLevel;
    }

    identity->FavouriteFood = traits.FavouriteFood;
    SetPetIdentity(owner, pet->GetCharmInfo()->GetPetNumber(), PetIdentity(*identity));
    LogTraits("set by command", owner, pet->GetCharmInfo()->GetPetNumber(), *identity);
    Apply(owner, pet, ToTraits(*identity));
    ApplyBond(owner, pet);
    owner->PetSpellInitialize();
    return true;
}

uint32 DCPets::CanReroll(Player* owner)
{
    Pet* pet = owner->GetPet();
    if (!pet || pet->isBeingLoaded())
        return REROLL_NO_PET;

    if (!pet->IsAlive())
        return REROLL_DEAD;

    if (owner->IsInCombat() || pet->IsInCombat())
        return REROLL_IN_COMBAT;

    if (owner->InArena())
        return REROLL_IN_ARENA;

    return isEnabled && HasStoredPets(owner) && GetPetTraits(pet) ? REROLL_OK : REROLL_NO_IDENTITY;
}

uint32 DCPets::Reroll(Player* owner)
{
    if (uint32 const answer = CanReroll(owner))
        return answer;

    Pet* pet = owner->GetPet();
    PetIdentity* identity = GetStoredIdentity(owner, pet);
    if (!identity)
        return REROLL_NO_IDENTITY;

    // Never the same again: a tonic that changes nothing would be a fault for whoever paid for it
    identity->Nature = PickNature(rand32(), identity->Nature);
    uint8 const oldQuirk2 = identity->Quirk2;
    identity->Quirk1 = RollFirstQuirk(*identity, identity->Quirk1, oldQuirk2);
    if (HasSecondQuirkSlot(*identity))
        identity->Quirk2 = RollQuirk(identity->Quirk1, oldQuirk2);

    SavePetTraits(owner, pet->GetCharmInfo()->GetPetNumber(), *identity);
    LogTraits("rerolled", owner, pet->GetCharmInfo()->GetPetNumber(), *identity);

    PetStable::PetInfo info;
    pet->FillPetInfo(&info);
    LogPetEvent(owner, PetLogEvent::Rerolled, info, PET_SAVE_AS_CURRENT, PET_SAVE_AS_CURRENT);

    Apply(owner, pet, ToTraits(*identity));
    owner->PetSpellInitialize();
    ChatHandler(owner->GetSession()).SendSysMessage(DescribePet(pet));
    return REROLL_OK;
}

uint32 DCPets::RerollWithTonic(Player* owner)
{
    if (!owner->HasItemCount(ITEM_TEMPERAMENT_TONIC))
        return REROLL_NO_TONIC;

    uint32 const answer = Reroll(owner);
    if (answer == REROLL_OK)
        owner->DestroyItemCount(ITEM_TEMPERAMENT_TONIC, 1, true);
    return answer;
}

std::string DCPets::DescribeTraits(uint8 nature, uint8 quirk1, uint8 quirk2, bool asLinks)
{
    std::string text;
    for (uint32 spell : { GetNatureSpell(nature), GetQuirkSpell(quirk1), GetQuirkSpell(quirk2) })
        if (spell)
            text += (text.empty() ? "" : ", ") + GetSpellText(spell, asLinks);
    return text;
}

std::string DCPets::DescribeFavouriteFood(uint8 foodType)
{
    char const* name = GetFoodName(foodType);
    return name ? Acore::StringFormat("It likes {} best.", name) : "";
}

std::string DCPets::DescribePet(Pet const* pet)
{
    PetTraits const* traits = GetPetTraits(pet);
    if (!traits || !GetNatureSpell(traits->Nature))
        return Acore::StringFormat("{} is like any other of its kind.", pet->GetName());

    std::string text = Acore::StringFormat("Temperament of {}: {}.", pet->GetName(),
        GetSpellText(GetNatureSpell(traits->Nature), true));
    if (std::string const quirkNames = DescribeTraits(0, traits->Quirk1, traits->Quirk2, true); !quirkNames.empty())
        text += Acore::StringFormat(" {}: {}.", traits->Quirk2 ? "Quirks" : "Quirk", quirkNames);
    if (std::string const variant = DescribeVariant(traits->Variant); !variant.empty())
        text += Acore::StringFormat(" It is {}.", variant);
    else if (traits->SizePct <= PetRolls::RUNT_SIZE_PCT)
        text += " It is a runt.";
    else if (traits->SizePct >= PetRolls::GIANT_SIZE_PCT)
        text += " It is a giant of its kind.";
    if (std::string const food = DescribeFavouriteFood(traits->FavouriteFood); !food.empty())
        text += " " + food;
    return text;
}

bool DCPets::SendPetTo(Pet* pet, float x, float y, float z)
{
    // Like the Stay button, this must not free the pet from fear or confusion
    if (pet->GetMotionMaster()->GetMotionSlotType(MOTION_SLOT_CONTROLLED) != NULL_MOTION_TYPE)
        return false;

    PathGenerator path(pet);
    path.CalculatePath(x, y, z);
    if (path.GetPathType() & (PATHFIND_NOPATH | PATHFIND_INCOMPLETE))
        return false;

    // As the Stay button does it, but the place to stay is another one. PetAI walks back there after a fight, and
    // PetAI::MovementInform notes the arrival by the id of this movement.
    pet->AttackStop();
    pet->InterruptNonMeleeSpells(false);
    pet->ClearInPetCombat();
    pet->ClearCastWhenWillAvailable();

    CharmInfo* charmInfo = pet->GetCharmInfo();
    charmInfo->SetForcedSpell(0);
    charmInfo->SetForcedTargetGUID();
    charmInfo->SetCommandState(COMMAND_STAY);
    charmInfo->SetIsCommandAttack(false);
    charmInfo->SetIsCommandFollow(false);
    charmInfo->SetIsFollowing(false);
    charmInfo->SetIsAtStay(false);
    charmInfo->SetIsReturning(true);
    charmInfo->SetStayPosition(x, y, z);

    pet->GetMotionMaster()->Clear();
    pet->GetMotionMaster()->MovePoint(pet->GetGUID().GetCounter(), x, y, z);
    pet->GetOwner()->SendPetMode(pet);
    return true;
}
