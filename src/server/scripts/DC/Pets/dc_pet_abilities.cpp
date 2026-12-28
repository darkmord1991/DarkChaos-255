/*
 * Dark Chaos - abilities of hunter pets
 * =====================================
 *
 *  - A beast that casts something in the wild keeps a pet version of it, a rare beast has a signature spell instead. It
 *    belongs to the creature, not to the single pet, so nothing of it is stored but what the pet has learned.
 *  - Of each kind only one spell is on autocast: the data for DC/PetSpellKinds.h.
 *  - Menacing Roar (970321) and Guardian Instinct (970322) of Tenacity pets. Both cause the threat of the pet's own
 *    Growl, so they need no ranks of their own.
 *
 * The conditions under which the defensive abilities are cast by themselves are in Spell::CanAutoCast.
 */

#include "dc_pet_abilities.h"
#include "Chat.h"
#include "Config.h"
#include "DCBalanceReference.h"
#include "DatabaseEnv.h"
#include "Log.h"
#include "Pet.h"
#include "PetIdentity.h"
#include "PetSpellKinds.h"
#include "Player.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include <algorithm>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

using namespace DarkChaos;

namespace
{
    enum AbilitySpells : uint32
    {
        SPELL_GROWL                     = 2649,         // first rank
        SPELL_SECOND_ABILITY_FIRST      = 970301,
        SPELL_SECOND_ABILITY_LAST       = 970310,
        SPELL_MENACING_ROAR             = 970321,
        SPELL_GUARDIAN_INSTINCT_GROWL   = 970323,
        SPELL_BEAST_FIRST               = 970401,       // wild traits and signatures
        SPELL_SIGNATURE_BASE            = 970450,       // + number
        SPELL_BEAST_LAST                = 970499
    };

    constexpr float GUARDIAN_INSTINCT_RANGE = 30.0f;    // that of the growl it triggers

    // Written once at startup: what the pets of a creature know
    std::unordered_map<uint32, uint32> beastSpells;

    bool IsKnownSpell(char const* table, uint32 id, uint32 spellId)
    {
        if (sSpellMgr->GetSpellInfo(spellId))
            return true;

        LOG_ERROR("dc.pets.load", "Table `{}`: row {} left out, spell {} is not in Spell.dbc", table, id, spellId);
        return false;
    }

    // The spells of a table that a beast can have. One error line for each of the others, not one for each beast.
    std::unordered_set<uint32> LoadBeastSpells(std::string const& table)
    {
        std::unordered_set<uint32> spells;
        if (QueryResult result = WorldDatabase.Query("SELECT DISTINCT spell FROM {}", table))
            do
            {
                uint32 const spell = result->Fetch()[0].Get<uint32>();
                if (spell < SPELL_BEAST_FIRST || spell > SPELL_BEAST_LAST)
                    LOG_ERROR("dc.pets.load", "Table `{}`: spell {} left out, only {}-{} can belong to a beast", table,
                        spell, uint32(SPELL_BEAST_FIRST), uint32(SPELL_BEAST_LAST));
                else if (IsKnownSpell(table.c_str(), spell, spell))
                    spells.insert(spell);
            } while (result->NextRow());

        return spells;
    }

    std::size_t LoadKinds()
    {
        std::unordered_map<uint32, PetSpellKindRow> kinds;
        if (sConfigMgr->GetOption<bool>("DC.Pets.OneOfAKind.Enable", true))
            if (QueryResult result = WorldDatabase.Query("SELECT spell, kind, priority FROM dc_pet_spell_kinds"))
                do
                {
                    Field const* fields = result->Fetch();
                    uint32 const spell = fields[0].Get<uint32>();
                    uint8 const kind = fields[1].Get<uint8>();
                    if (!kind || kind >= MAX_PET_SPELL_KINDS)
                        LOG_ERROR("dc.pets.load", "Table `dc_pet_spell_kinds`: row {} left out, there is no kind {}",
                            spell, kind);
                    else if (IsKnownSpell("dc_pet_spell_kinds", spell, spell))
                        kinds[spell] = { PetSpellKind(kind), fields[2].Get<uint8>() };
                } while (result->NextRow());

        std::size_t const count = kinds.size();
        SetPetSpellKinds(std::move(kinds));
        return count;
    }

    // The trait with the lowest priority comes first and stays
    void LoadWildTraits()
    {
        std::unordered_set<uint32> const usable = LoadBeastSpells("dc_pet_wild_spells");
        QueryResult result = WorldDatabase.Query("SELECT x.creature, w.spell FROM ("
            "SELECT entryorguid creature, action_param1 wild_spell FROM smart_scripts "
            "WHERE source_type = 0 AND entryorguid > 0 AND action_type = 11 "
            "UNION SELECT CreatureID, Spell FROM creature_template_spell) x "
            "JOIN dc_pet_wild_spells w ON w.wild_spell = x.wild_spell "
            "JOIN creature_template c ON c.entry = x.creature AND c.type = 1 AND c.type_flags & 1 "
            "ORDER BY w.priority, w.spell");
        if (!result)
            return;

        do
        {
            Field const* fields = result->Fetch();
            if (usable.count(fields[1].Get<uint32>()))
                beastSpells.emplace(uint32(fields[0].Get<int64>()), fields[1].Get<uint32>());
        } while (result->NextRow());
    }

    uint32 LoadSignatures()
    {
        std::unordered_set<uint32> const usable = LoadBeastSpells("dc_pet_signatures");
        uint32 count = 0;
        if (QueryResult result = WorldDatabase.Query("SELECT creature, spell FROM dc_pet_signatures"))
            do
            {
                Field const* fields = result->Fetch();
                if (!usable.count(fields[1].Get<uint32>()))
                    continue;                   // it keeps its trait, if it has one

                beastSpells[fields[0].Get<uint32>()] = fields[1].Get<uint32>();
                ++count;
            } while (result->NextRow());

        return count;
    }

    // Growl grows with the level of the pet, the threat of the others is taken from it
    int32 GetGrowlThreat(Pet const* pet)
    {
        for (auto const& [spellId, petSpell] : pet->m_spells)
        {
            if (petSpell.state == PETSPELL_REMOVED)
                continue;

            SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(spellId);
            if (spellInfo && spellInfo->GetFirstRankSpell()->Id == SPELL_GROWL)
                return spellInfo->Effects[EFFECT_0].CalcValue(pet);
        }

        return 0;
    }

    // A player who turns Growl off in a group does not want the pet to hold anything
    bool IsMeantToHoldAggro(Pet const* pet)
    {
        return std::any_of(pet->m_autospells.begin(), pet->m_autospells.end(), [](uint32 spellId)
        {
            SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(spellId);
            return spellInfo && (spellId == SPELL_MENACING_ROAR || spellInfo->GetFirstRankSpell()->Id == SPELL_GROWL);
        });
    }
}

void DCPets::LoadAbilityData()
{
    beastSpells.clear();
    std::size_t const kinds = LoadKinds();
    uint32 signatures = 0;
    if (sConfigMgr->GetOption<bool>("DC.Pets.Abilities.Enable", true))
    {
        LoadWildTraits();
        signatures = LoadSignatures();
    }

    LOG_INFO("dc.pets.load", "Class pets: {} creatures with a wild trait or a signature ({} signatures), {} spells of "
        "which only one of a kind is on autocast", beastSpells.size(), signatures, kinds);
}

uint32 DCPets::GetBeastSpell(Pet const* pet)
{
    return pet->getPetType() == HUNTER_PET ? GetBeastSpellOfEntry(pet->GetEntry()) : 0;
}

uint32 DCPets::GetBeastSpellOfEntry(uint32 entry)
{
    auto const itr = beastSpells.find(entry);
    return itr != beastSpells.end() ? itr->second : 0;
}

uint32 DCPets::GetSignature(Pet const* pet)
{
    uint32 const spell = GetBeastSpell(pet);
    return spell > SPELL_SIGNATURE_BASE ? spell - SPELL_SIGNATURE_BASE : 0;
}

void DCPets::TeachBeastSpell(Pet* pet)
{
    if (pet->getPetType() != HUNTER_PET || !pet->isControlled())
        return;

    // It is saved with the pet, so one from before a change of the data would stay
    uint32 const own = GetBeastSpell(pet);
    std::vector<uint32> old;
    for (auto const& [spellId, petSpell] : pet->m_spells)
        if (spellId >= SPELL_BEAST_FIRST && spellId <= SPELL_BEAST_LAST && spellId != own &&
            petSpell.state != PETSPELL_REMOVED)
            old.push_back(spellId);

    for (uint32 spellId : old)
    {
        pet->ToggleAutocast(sSpellMgr->AssertSpellInfo(spellId), false);
        pet->unlearnSpell(spellId, false);
    }

    if (own)
        pet->learnSpell(own);
}

uint32 DCPets::GetSecondAbility(Pet const* pet)
{
    return pet->getPetType() == HUNTER_PET ? GetSecondAbilityOfFamily(pet->GetCreatureTemplate()->family) : 0;
}

uint32 DCPets::GetSecondAbilityOfFamily(uint32 family)
{
    if (PetLevelupSpellSet const* spells = family ? sSpellMgr->GetPetLevelupSpellList(family) : nullptr)
        for (auto const& [level, spellId] : *spells)
            if (spellId >= SPELL_SECOND_ABILITY_FIRST && spellId <= SPELL_SECOND_ABILITY_LAST)
                return spellId;

    return 0;
}

std::vector<uint32> DCPets::GetDamageInText(uint32 spellId, uint8 level)
{
    std::vector<uint32> amounts;
    SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(spellId);
    if (!spellInfo)
        return amounts;

    // As in SpellEffectInfo::CalcValue, which needs a pet that is out
    int32 const levels = std::max(0, std::min<int32>(level, 80) - int32(spellInfo->SpellLevel));
    float const growth = std::max(1.0f, DarkChaos::BalanceReference::GuardianSpellGrowth(level, false));
    for (SpellEffectInfo const& effect : spellInfo->Effects)
    {
        bool const isPeriodic = effect.IsAura(SPELL_AURA_PERIODIC_DAMAGE);
        if (!isPeriodic && effect.Effect != SPELL_EFFECT_SCHOOL_DAMAGE && effect.Effect != SPELL_EFFECT_HEALTH_LEECH &&
            !effect.IsAura(SPELL_AURA_DAMAGE_SHIELD))
            continue;

        int32 const amount = effect.BasePoints + effect.DieSides + int32(levels * effect.RealPointsPerLevel);
        amounts.push_back(uint32(std::max(0.0f, amount * growth)) * (isPeriodic ? spellInfo->GetMaxTicks() : 1));
    }

    return amounts;
}

void DCPets::KeepOneOfAKind(Player* owner, Pet* pet)
{
    if (DarkChaos::KeepOneOfAKind(pet) && HasStoredPets(owner))
        ChatHandler(owner->GetSession()).PSendSysMessage("{} now uses only one spell of each kind by itself: one for "
            "aggro, one buff and one special attack. Bite, Claw and Smack always run. Turn on another one in the pet "
            "spellbook, and the first goes off.", pet->GetName());
}

// 970321 - Menacing Roar
class spell_dc_pet_menacing_roar : public SpellScript
{
    PrepareSpellScript(spell_dc_pet_menacing_roar);

    bool Load() override
    {
        return GetCaster()->IsPet();
    }

    // It must not bring in those who only stand near
    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject const* target)
        {
            Unit const* unit = target->ToUnit();
            return !unit || !unit->IsInCombat() || !unit->CanHaveThreatList();
        });
    }

    void SetThreat(SpellEffIndex /*effIndex*/)
    {
        SetEffectValue(GetGrowlThreat(GetCaster()->ToPet()));
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_dc_pet_menacing_roar::FilterTargets, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENEMY);
        OnEffectHitTarget += SpellEffectFn(spell_dc_pet_menacing_roar::SetThreat, EFFECT_0, SPELL_EFFECT_THREAT);
    }
};

// 970322 - Guardian Instinct. A passive of the pet with an effect on its hunter, once in 10 seconds (spell_proc)
class spell_dc_pet_guardian_instinct : public AuraScript
{
    PrepareAuraScript(spell_dc_pet_guardian_instinct);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_GUARDIAN_INSTINCT_GROWL });
    }

    Pet* GetPet() const
    {
        return GetCaster() ? GetCaster()->ToPet() : nullptr;
    }

    bool CheckProc(ProcEventInfo& eventInfo)
    {
        Unit const* attacker = eventInfo.GetActor();
        Pet const* pet = GetPet();
        return attacker && pet && pet->IsAlive() && attacker->IsAlive() && attacker->CanHaveThreatList() &&
            !pet->HasUnitState(UNIT_STATE_CONTROLLED) && !pet->HasReactState(REACT_PASSIVE) &&
            pet->IsWithinCombatRange(attacker, GUARDIAN_INSTINCT_RANGE) && IsMeantToHoldAggro(pet) &&
            pet->IsWithinLOSInMap(attacker);
    }

    void HandleProc(AuraEffect const* /*aurEff*/, ProcEventInfo& eventInfo)
    {
        PreventDefaultAction();
        Pet* pet = GetPet();
        if (int32 const threat = GetGrowlThreat(pet))
            pet->CastCustomSpell(SPELL_GUARDIAN_INSTINCT_GROWL, SPELLVALUE_BASE_POINT0, threat, eventInfo.GetActor(),
                true);
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(spell_dc_pet_guardian_instinct::CheckProc);
        OnEffectProc += AuraEffectProcFn(spell_dc_pet_guardian_instinct::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
    }
};

void AddSC_dc_pet_abilities()
{
    RegisterSpellScript(spell_dc_pet_menacing_roar);
    RegisterSpellScript(spell_dc_pet_guardian_instinct);
}
