#include "PetTalentSets.h"
#include "CharmInfo.h"
#include "Chat.h"
#include "DBCStores.h"
#include "DatabaseEnv.h"
#include "Pet.h"
#include "PetFamilyTalents.h"
#include "PetIdentity.h"
#include "PetSpellKinds.h"
#include "Player.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "StringConvert.h"
#include "StringFormat.h"
#include "Tokenize.h"
#include <algorithm>
#include <array>
#include <cstdlib>
#include <iterator>
#include <string>
#include <string_view>
#include <vector>

namespace
{
    using namespace DarkChaos;

    struct StoredTalent
    {
        uint32 SpellId = 0;
        bool IsOff = false;     // an ability the owner does not want on autocast
    };

    // As dc_pet_identity.other_talents keeps them: the spells of the talents, a minus before one that is off
    std::string WriteTalents(Pet const* pet)
    {
        std::string text;
        for (auto const& [spellId, spell] : pet->m_spells)
            if (spell.state != PETSPELL_REMOVED && GetTalentSpellPos(spellId))
                text += Acore::StringFormat("{}{}{}", text.empty() ? "" : " ", spell.active == ACT_DISABLED ? "-" : "",
                    spellId);

        return text;
    }

    // Talents can change with a new build: what is no talent of this pet any more is left out. Not GetTalentSpellPos: many
    // talents stand with the same spell in the trees of two or three kinds of pets, and it names only one of them.
    bool IsTalentOf(Pet const* pet, uint32 spellId)
    {
        CreatureFamilyEntry const* family = sCreatureFamilyStore.LookupEntry(pet->GetCreatureTemplate()->family);
        if (!spellId || !family || family->petTalentType < 0)
            return false;

        for (TalentEntry const* talent : sTalentStore)
        {
            TalentTabEntry const* tab = sTalentTabStore.LookupEntry(talent->TalentTab);
            if (tab && ((1 << family->petTalentType) & tab->petTalentMask) &&
                PetFamilyTalents::IsForFamily(talent->TalentID, family->ID) &&
                std::find(std::begin(talent->RankID), std::end(talent->RankID), spellId) != std::end(talent->RankID))
                return true;
        }

        return false;
    }

    std::vector<StoredTalent> ReadTalents(Pet const* pet, std::string const& text)
    {
        std::vector<StoredTalent> talents;
        for (std::string_view word : Acore::Tokenize(text, ' ', false))
        {
            int32 const number = Acore::StringTo<int32>(word).value_or(0);
            uint32 const spellId = uint32(std::abs(number));
            if (IsTalentOf(pet, spellId))
                talents.push_back({ spellId, number < 0 });
        }

        return talents;
    }

    uint32 GetCost(std::vector<StoredTalent> const& talents)
    {
        uint32 cost = 0;
        for (StoredTalent const& talent : talents)
            cost += GetTalentSpellCost(talent.SpellId);

        return cost;
    }

    // A talent of both sets is not touched, so an ability keeps its place on the bar. The client gets the whole list
    // from the caller instead of a line in the chat for each talent.
    void ReplaceTalents(Pet* pet, std::vector<StoredTalent> const& wanted)
    {
        std::array<bool, MAX_PET_SPELL_KINDS> wasOn = {};
        std::vector<uint32> unwanted;
        for (auto const& [spellId, spell] : pet->m_spells)
        {
            bool const isWanted = std::any_of(wanted.begin(), wanted.end(),
                [id = spellId](StoredTalent const& talent) { return talent.SpellId == id; });
            if (spell.state == PETSPELL_REMOVED || isWanted || !GetTalentSpellPos(spellId))
                continue;

            unwanted.push_back(spellId);
            SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(spellId);
            if (spellInfo && spell.active == ACT_ENABLED)
                wasOn[uint8(GetPetSpellKind(pet, spellInfo))] = true;
        }

        for (uint32 spellId : unwanted)
            pet->removeSpell(spellId, false);

        for (StoredTalent const& talent : wanted)
        {
            SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(talent.SpellId);
            if (spellInfo && !pet->HasSpell(talent.SpellId))
                pet->addSpell(talent.SpellId, !spellInfo->IsAutocastable() ? ACT_PASSIVE :
                    talent.IsOff ? ACT_DISABLED : ACT_ENABLED);
        }

        // An ability that was on is gone, and it had turned off the others of its kind: one of them takes its place
        PetSpellChoice const choice = ChoosePetSpells(pet, [](SpellInfo const*) { return true; }, true);
        for (uint8 kind = 1; kind < MAX_PET_SPELL_KINDS; ++kind)
            if (wasOn[kind] && choice[kind])
                KeepAutocastOfRank(pet, choice[kind], true);
    }

    void TellOwner(Player* owner, Pet const* pet, PetTalentSet set, bool isBack, bool hasOther, uint32 points)
    {
        ChatHandler chat(owner->GetSession());
        bool const isBeastMastery = set == PET_TALENT_SET_BEAST_MASTERY;
        if (isBack)
            chat.PSendSysMessage("{} has its {} talents back.", pet->GetName(),
                isBeastMastery ? "Beast Mastery" : "usual");
        else if (isBeastMastery && pet->m_usedTalentCount)
            chat.PSendSysMessage("{} can learn more talents with Beast Mastery. It will remember both sets.",
                pet->GetName());
        else if (!isBeastMastery && hasOther && !pet->m_usedTalentCount)
            chat.PSendSysMessage("{} keeps its Beast Mastery talents for later. Until then it has {} talent points "
                "to spend.", pet->GetName(), points);
    }
}

DarkChaos::PetTalentSet DarkChaos::GetPetTalentSet(Player const* owner)
{
    return owner->HasAuraType(SPELL_AURA_MOD_PET_TALENT_POINTS) ? PET_TALENT_SET_BEAST_MASTERY : PET_TALENT_SET_USUAL;
}

void DarkChaos::SwitchPetTalents(Pet* pet)
{
    Player* owner = pet->GetOwner();
    if (!owner || pet->getPetType() != HUNTER_PET)
        return;

    uint32 const petNumber = pet->GetCharmInfo()->GetPetNumber();
    PetIdentity* identity = GetPetIdentity(owner, petNumber, pet->GetEntry());
    if (!identity)
        return;

    uint32 const points = pet->GetMaxTalentPointsForLevel(pet->GetLevel());
    PetTalentSet const set = GetPetTalentSet(owner);

    // A pet from before this system that has too many talents got them with Beast Mastery
    uint8 last = identity->TalentSet;
    if (last == PET_TALENT_SET_UNKNOWN)
        last = pet->m_usedTalentCount > points ? PET_TALENT_SET_BEAST_MASTERY : set;

    if (last == set)
    {
        if (identity->TalentSet != set)
        {
            identity->TalentSet = set;
            SavePetTalentSets(owner, petNumber, *identity);
        }
        return;
    }

    std::vector<StoredTalent> const wanted = ReadTalents(pet, identity->OtherTalents);
    bool const isBack = !wanted.empty() && GetCost(wanted) <= points;
    identity->TalentSet = set;
    identity->OtherTalents = WriteTalents(pet);

    // Nothing to bring back: the pet goes on with what it has, unless that is too much
    if (isBack || pet->m_usedTalentCount > points)
        ReplaceTalents(pet, isBack ? wanted : std::vector<StoredTalent>());

    // Both in one, or a crash could leave the pet with one of its sets twice and the other lost
    CharacterDatabaseTransaction trans = CharacterDatabase.BeginTransaction();
    pet->_SaveSpells(trans);
    SavePetTalentSets(owner, petNumber, *identity, trans);
    CharacterDatabase.CommitTransaction(trans);

    if (!pet->isBeingLoaded())
        owner->PetSpellInitialize();

    TellOwner(owner, pet, set, isBack, !identity->OtherTalents.empty(), points);
}
