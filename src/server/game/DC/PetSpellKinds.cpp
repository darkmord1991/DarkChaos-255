#include "PetSpellKinds.h"
#include "CharmInfo.h"
#include "Pet.h"
#include "PetIdentity.h"
#include "PetRolls.h"
#include "Player.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "StableRoll.h"
#include <vector>

namespace DarkChaos
{
    namespace
    {
        constexpr uint32 SALT_AUTOCAST = 0x50455410;

        std::unordered_map<uint32, PetSpellKindRow> spellKinds;

        PetSpellKindRow GetRow(SpellInfo const* spellInfo)
        {
            auto const itr = spellKinds.find(spellInfo->GetFirstRankSpell()->Id);
            return itr != spellKinds.end() ? itr->second : PetSpellKindRow{};
        }

        bool IsRuleFor(Pet const* pet)
        {
            return !spellKinds.empty() && pet->getPetType() == HUNTER_PET;
        }

        void SetAutocast(Pet* pet, SpellInfo const* spellInfo, bool on)
        {
            pet->ToggleAutocast(spellInfo, on);
            pet->GetCharmInfo()->SetSpellAutocast(spellInfo, on);
        }

        // Calls "what" with every spell of the pet that has a kind and can be on autocast. It may turn autocast on and
        // off.
        template <typename What>
        void ForEachSpellOfAKind(Pet const* pet, What const& what)
        {
            for (auto const& [spellId, petSpell] : pet->m_spells)
            {
                if (petSpell.state == PETSPELL_REMOVED)
                    continue;

                SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(spellId);
                if (!spellInfo || !spellInfo->IsAutocastable())
                    continue;

                PetSpellKindRow const row = GetRow(spellInfo);
                if (row.Kind != PetSpellKind::None)
                    what(spellInfo, row, petSpell.active == ACT_ENABLED);
            }
        }
    }

    void SetPetSpellKinds(std::unordered_map<uint32, PetSpellKindRow>&& kinds)
    {
        spellKinds = std::move(kinds);
    }

    PetSpellKind GetPetSpellKind(Pet const* pet, SpellInfo const* spellInfo)
    {
        return IsRuleFor(pet) ? GetRow(spellInfo).Kind : PetSpellKind::None;
    }

    bool HasOtherOfKindOnAutocast(Pet const* pet, SpellInfo const* spellInfo)
    {
        PetSpellKind const kind = GetPetSpellKind(pet, spellInfo);
        if (kind == PetSpellKind::None)
            return false;

        bool found = false;
        ForEachSpellOfAKind(pet, [&](SpellInfo const* other, PetSpellKindRow const& row, bool isOn)
        {
            found |= isOn && row.Kind == kind && other->GetFirstRankSpell() != spellInfo->GetFirstRankSpell();
        });
        return found;
    }

    bool StartsOnAutocast(Pet const* pet, SpellInfo const* spellInfo)
    {
        if (GetPetSpellKind(pet, spellInfo) == PetSpellKind::None)
            return true;

        PetSpellKindRow const own = GetRow(spellInfo);
        bool startsOn = true;
        ForEachSpellOfAKind(pet, [&](SpellInfo const* other, PetSpellKindRow const& row, bool isOn)
        {
            if (row.Kind != own.Kind || other->GetFirstRankSpell() == spellInfo->GetFirstRankSpell())
                return;

            // A hunter who has turned Growl off does not want the next taunt either
            if (own.Kind == PetSpellKind::Aggro)
                startsOn = false;
            // What is on stays on, but one that only makes the pet faster or hides it gives way
            else if (isOn && (row.Priority < PetRolls::LAST_CHOICE_PRIORITY ||
                own.Priority >= PetRolls::LAST_CHOICE_PRIORITY))
                startsOn = false;
        });
        return startsOn;
    }

    void KeepAutocastOfRank(Pet* pet, uint32 spellId, bool wasOnAutocast)
    {
        SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(spellId);
        if (spellInfo && GetPetSpellKind(pet, spellInfo) != PetSpellKind::None)
            SetAutocast(pet, spellInfo, wasOnAutocast);
    }

    void TurnOffOthersOfKind(Pet* pet, SpellInfo const* spellInfo)
    {
        PetSpellKind const kind = GetPetSpellKind(pet, spellInfo);
        if (kind == PetSpellKind::None)
            return;

        ForEachSpellOfAKind(pet, [&](SpellInfo const* other, PetSpellKindRow const& row, bool isOn)
        {
            if (isOn && row.Kind == kind && other != spellInfo)
                SetAutocast(pet, other, false);
        });
    }

    PetSpellChoice ChoosePetSpells(Pet const* pet, std::function<bool(SpellInfo const*)> const& isAllowed,
        bool keepsCurrent)
    {
        PetSpellChoice choice = {};
        if (!IsRuleFor(pet))
            return choice;

        Player const* owner = pet->GetOwner();
        bool const isBot = owner && !HasStoredPets(owner);
        PetSpellChoice current = {};
        std::array<std::vector<PetRolls::Autocast>, MAX_PET_SPELL_KINDS> pools;
        ForEachSpellOfAKind(pet, [&](SpellInfo const* spellInfo, PetSpellKindRow const& row, bool isOn)
        {
            if (!isAllowed(spellInfo))
                return;

            pools[uint8(row.Kind)].push_back({ spellInfo->GetFirstRankSpell()->Id, spellInfo->Id, row.Priority });
            if (isOn && keepsCurrent && !isBot)
                current[uint8(row.Kind)] = spellInfo->Id;
        });

        uint32 const seed = isBot ? StableRoll(owner->GetGUID().GetCounter(), pet->GetEntry()) : 0;
        for (uint8 kind = 0; kind < MAX_PET_SPELL_KINDS; ++kind)
        {
            if ((choice[kind] = current[kind]))
                continue;

            // Never at random between two taunts: which one a bot uses would decide who holds the enemy
            bool const atRandom = isBot && PetSpellKind(kind) != PetSpellKind::Aggro;
            choice[kind] = atRandom ? PetRolls::PickAutocast(pools[kind], StableRoll(seed, SALT_AUTOCAST + kind)) :
                PetRolls::GetFirstAutocast(pools[kind]);
        }

        return choice;
    }

    void StartWithOneOfAKind(Pet* pet)
    {
        if (!IsRuleFor(pet))
            return;

        PetSpellChoice const choice = ChoosePetSpells(pet, [](SpellInfo const*) { return true; }, false);
        ForEachSpellOfAKind(pet, [&](SpellInfo const* spellInfo, PetSpellKindRow const& row, bool isOn)
        {
            if (isOn && choice[uint8(row.Kind)] != spellInfo->Id)
                SetAutocast(pet, spellInfo, false);
        });

        for (uint32 spellId : choice)
            if (spellId)
                SetAutocast(pet, sSpellMgr->GetSpellInfo(spellId), true);
    }

    bool KeepOneOfAKind(Pet* pet)
    {
        if (!IsRuleFor(pet))
            return false;

        std::array<std::vector<PetRolls::Autocast>, MAX_PET_SPELL_KINDS> on;
        ForEachSpellOfAKind(pet, [&](SpellInfo const* spellInfo, PetSpellKindRow const& row, bool isOn)
        {
            if (isOn)
                on[uint8(row.Kind)].push_back({ spellInfo->GetFirstRankSpell()->Id, spellInfo->Id, row.Priority });
        });

        bool turnedOff = false;
        for (std::vector<PetRolls::Autocast> const& spells : on)
        {
            uint32 const first = PetRolls::GetFirstAutocast(spells);
            for (PetRolls::Autocast const& spell : spells)
            {
                if (spell.Spell == first)
                    continue;

                SetAutocast(pet, sSpellMgr->GetSpellInfo(spell.Spell), false);
                turnedOff = true;
            }
        }

        return turnedOff;
    }
}
