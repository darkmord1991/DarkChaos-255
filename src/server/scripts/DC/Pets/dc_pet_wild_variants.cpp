/*
 * Dark Chaos - wild variants of tameable beasts
 * =============================================
 *
 * A tameable beast of normal rank in the open world has a small chance (DC.Pets.WildVariants.Chance) to be an Alpha, an
 * Elder or a Runt when it comes into the world, so with every respawn as well. It then has an aura with a name, an icon
 * and sparks, and another size. No spawns of its own, no other strength.
 *
 * A hunter who tames it gets a pet that is one too: OnPetCreated asks for the aura of the beast, and
 * dc_pet_identity.variant keeps it.
 */

#include "dc_pet_wild_variants.h"
#include "Config.h"
#include "Creature.h"
#include "DatabaseEnv.h"
#include "Log.h"
#include "Map.h"
#include "PetRolls.h"
#include "Random.h"
#include "ScriptMgr.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "StringFormat.h"
#include <algorithm>
#include <atomic>
#include <cmath>
#include <vector>

using namespace DarkChaos;

namespace
{
    // Written once at startup
    std::vector<PetRolls::Variant> variants;
    float chance = 0.0f;

    // The maps have threads of their own
    std::atomic<uint32> appeared{ 0 };
    std::atomic<uint32> tamed{ 0 };

    PetRolls::Variant const* FindVariant(uint8 id)
    {
        auto const itr = std::find_if(variants.begin(), variants.end(),
            [id](PetRolls::Variant const& variant) { return variant.Id == id; });
        return itr != variants.end() ? &*itr : nullptr;
    }

    bool CanBeSpecial(Creature const* creature)
    {
        CreatureTemplate const* info = creature->GetCreatureTemplate();
        return info->IsTameable(true) && info->rank == CREATURE_ELITE_NORMAL && creature->GetSpawnId() &&
            creature->IsAlive() && !creature->GetNpcFlags() && !creature->GetMap()->Instanceable() &&
            !creature->HasUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_NOT_SELECTABLE);
    }
}

void DCPets::LoadWildVariants()
{
    variants.clear();
    if (QueryResult result =
        WorldDatabase.Query("SELECT id, weight, size_pct, spell FROM dc_pet_wild_variants ORDER BY id"))
        do
        {
            Field const* fields = result->Fetch();
            PetRolls::Variant const variant{ fields[0].Get<uint8>(), fields[1].Get<uint8>(), fields[2].Get<uint8>(),
                fields[3].Get<uint32>() };
            if (!variant.Id || variant.SizePct < 50 || variant.SizePct > 200 || variant.Spell < SPELL_VARIANT_FIRST ||
                variant.Spell > SPELL_VARIANT_LAST || !sSpellMgr->GetSpellInfo(variant.Spell))
                LOG_ERROR("dc.pets.load", "Table `dc_pet_wild_variants`: row {} left out. It needs a size of 50-200 "
                    "and a spell of {}-{} that is in Spell.dbc", variant.Id, SPELL_VARIANT_FIRST, SPELL_VARIANT_LAST);
            else
                variants.push_back(variant);
        } while (result->NextRow());

    // Without the roll of an identity a tamed one would be like any other
    bool const isEnabled = sConfigMgr->GetOption<bool>("DC.Pets.WildVariants.Enable", true) &&
        sConfigMgr->GetOption<bool>("DC.Pets.Identity.Enable", true) && !variants.empty();
    chance = isEnabled ? sConfigMgr->GetOption<float>("DC.Pets.WildVariants.Chance", 1.5f) : 0.0f;
    LOG_INFO("dc.pets.load", "Class pets: {} wild variants, {}% of the tameable beasts", variants.size(), chance);
}

uint8 DCPets::GetWildVariant(Unit const* beast)
{
    if (beast)
        for (PetRolls::Variant const& variant : variants)
            if (beast->HasAura(variant.Spell))
                return variant.Id;

    return 0;
}

uint32 DCPets::GetVariantSpell(uint8 variant)
{
    PetRolls::Variant const* known = FindVariant(variant);
    return known ? known->Spell : 0;
}

uint8 DCPets::GetVariantSizePct(uint8 variant)
{
    PetRolls::Variant const* known = FindVariant(variant);
    return known ? known->SizePct : 0;
}

std::string DCPets::DescribeVariant(uint8 variant)
{
    SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(GetVariantSpell(variant));
    std::string const name = spellInfo ? spellInfo->SpellName[LOCALE_enUS] : "";
    if (name.empty())
        return "";

    bool const isVowel = std::string("AEIOU").find(name.front()) != std::string::npos;
    return (isVowel ? "an " : "a ") + name;
}

void DCPets::CountTamedVariant()
{
    ++tamed;
}

std::string DCPets::GetVariantReport()
{
    return Acore::StringFormat("Wild variants: {} appeared, {} tamed", appeared.load(), tamed.load());
}

class dc_pet_wild_variants_creature : public AllCreatureScript
{
public:
    dc_pet_wild_variants_creature() : AllCreatureScript("dc_pet_wild_variants_creature",
        { ALLCREATUREHOOK_ON_CREATURE_ADD_WORLD }) { }

    void OnCreatureAddWorld(Creature* creature) override
    {
        if (chance <= 0.0f || !CanBeSpecial(creature) || !roll_chance_f(chance))
            return;

        uint32 const spell = DCPets::GetVariantSpell(PetRolls::PickVariant(variants, rand32()));
        if (creature->AddAura(spell, creature))
            ++appeared;
    }
};

class dc_pet_wild_variants_world : public WorldScript
{
public:
    dc_pet_wild_variants_world() : WorldScript("dc_pet_wild_variants_world",
        { WORLDHOOK_ON_BEFORE_WORLD_INITIALIZED }) { }

    void OnBeforeWorldInitialized() override
    {
        DCPets::LoadWildVariants();
    }
};

// 970501-970503. The core adds the amount to the scale itself, so a beast that is half as large as its model would grow
// twice as much as one of usual size.
class spell_dc_pet_wild_variant : public AuraScript
{
    PrepareAuraScript(spell_dc_pet_wild_variant);

    void CalculateAmount(AuraEffect const* /*aurEff*/, int32& amount, bool& /*canBeRecalculated*/)
    {
        if (Unit const* target = GetUnitOwner())
            amount = int32(std::lround(target->GetNativeObjectScale() * amount));
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_dc_pet_wild_variant::CalculateAmount, EFFECT_0,
            SPELL_AURA_MOD_SCALE);
    }
};

void AddSC_dc_pet_wild_variants()
{
    new dc_pet_wild_variants_creature();
    new dc_pet_wild_variants_world();
    RegisterSpellScript(spell_dc_pet_wild_variant);
}
