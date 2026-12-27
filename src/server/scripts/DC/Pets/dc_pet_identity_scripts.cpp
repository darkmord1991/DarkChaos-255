/*
 * Dark Chaos - spells and NPC of the pet identity
 * ===============================================
 *
 *  - four quirks that depend on the hour or on the owner's group (970143-970146),
 *  - Temperament Tonic (970151), used from the item,
 *  - Pet: Move To (970152), the command retail pets have had since Cataclysm,
 *  - the Beast Handler: sells the tonic and says what a pet is like, for players without the addon. The introduction
 *    line (dc_pet_intro.cpp) starts and ends with him.
 */

#include "dc_pet_identity.h"
#include "dc_pet_intro.h"
#include "Config.h"
#include "Creature.h"
#include "GameTime.h"
#include "Pet.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedGossip.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "Timer.h"
#include "WorldSession.h"

namespace
{
    enum QuirkSpells : uint32
    {
        SPELL_QUIRK_NIGHT_HUNTER    = 970143,
        SPELL_QUIRK_SUN_BASKER      = 970144,
        SPELL_QUIRK_LONER           = 970145,
        SPELL_QUIRK_PACK_ANIMAL     = 970146
    };

    // The clock of the server, which is the one players see at their minimap
    bool IsNight()
    {
        int const hour = Acore::Time::TimeBreakdown(GameTime::GetGameTime().count()).tm_hour;
        return hour < 6 || hour >= 18;
    }
}

// 970143-970146 - Night Hunter, Sun Basker, Loner, Pack Animal
class spell_dc_pet_quirk_conditional : public AuraScript
{
    PrepareAuraScript(spell_dc_pet_quirk_conditional);

    bool Load() override
    {
        return GetUnitOwner() && GetUnitOwner()->IsPet();
    }

    bool IsMet() const
    {
        Player const* owner = GetUnitOwner()->ToPet()->GetOwner();
        switch (GetId())
        {
            case SPELL_QUIRK_NIGHT_HUNTER:
                return IsNight();
            case SPELL_QUIRK_SUN_BASKER:
                return !IsNight();
            case SPELL_QUIRK_LONER:
                return owner && !owner->GetGroup();
            case SPELL_QUIRK_PACK_ANIMAL:
                return owner && owner->GetGroup();
            default:
                return true;
        }
    }

    void CalculateAmount(AuraEffect const* /*aurEff*/, int32& amount, bool& canBeRecalculated)
    {
        canBeRecalculated = true;
        if (!IsMet())
            amount = -amount;
    }

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        AuraEffect* damage = GetEffect(EFFECT_0);
        if (damage && (damage->GetAmount() > 0) != IsMet())
            damage->RecalculateAmount();
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_dc_pet_quirk_conditional::CalculateAmount, EFFECT_0,
            SPELL_AURA_MOD_DAMAGE_PERCENT_DONE);
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_dc_pet_quirk_conditional::HandlePeriodic, EFFECT_1,
            SPELL_AURA_PERIODIC_DUMMY);
    }
};

// 970151 - Temperament Tonic
class spell_dc_pet_temperament_tonic : public SpellScript
{
    PrepareSpellScript(spell_dc_pet_temperament_tonic);

    bool Load() override
    {
        return GetCaster()->IsPlayer();
    }

    SpellCastResult CheckCast()
    {
        switch (DCPets::CanReroll(GetCaster()->ToPlayer()))
        {
            case DCPets::REROLL_OK:
                return SPELL_CAST_OK;
            case DCPets::REROLL_DEAD:
                return SPELL_FAILED_TARGETS_DEAD;
            case DCPets::REROLL_IN_COMBAT:
                return SPELL_FAILED_AFFECTING_COMBAT;
            case DCPets::REROLL_IN_ARENA:
                return SPELL_FAILED_NOT_IN_ARENA;
            case DCPets::REROLL_NO_IDENTITY:
                return SPELL_FAILED_CANT_DO_THAT_RIGHT_NOW;
            default:
                return SPELL_FAILED_NO_PET;
        }
    }

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        DCPets::Reroll(GetCaster()->ToPlayer());
    }

    void Register() override
    {
        OnCheckCast += SpellCheckCastFn(spell_dc_pet_temperament_tonic::CheckCast);
        OnEffectHitTarget += SpellEffectFn(spell_dc_pet_temperament_tonic::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 970152 - Pet: Move To
class spell_dc_pet_move_to : public SpellScript
{
    PrepareSpellScript(spell_dc_pet_move_to);

    bool Load() override
    {
        return GetCaster()->IsPlayer();
    }

    Pet* GetFreePet()
    {
        Pet* pet = GetCaster()->ToPlayer()->GetPet();
        return pet && pet->IsAlive() && !pet->isBeingLoaded() && !pet->IsCharmed() ? pet : nullptr;
    }

    SpellCastResult CheckCast()
    {
        if (!sConfigMgr->GetOption<bool>("DC.Pets.MoveTo.Enable", true))
            return SPELL_FAILED_SPELL_UNAVAILABLE;

        Pet const* pet = GetFreePet();
        if (!pet)
            return SPELL_FAILED_NO_PET;

        // The arena takes the pet's bar away while its owner sits on a mount
        return pet->HasActionsDisabled() ||
            pet->GetMotionMaster()->GetMotionSlotType(MOTION_SLOT_CONTROLLED) != NULL_MOTION_TYPE ?
            SPELL_FAILED_CANT_DO_THAT_RIGHT_NOW : SPELL_CAST_OK;
    }

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        Pet* pet = GetFreePet();
        WorldLocation const* place = GetExplTargetDest();
        if (pet && place &&
            !DCPets::SendPetTo(pet, place->GetPositionX(), place->GetPositionY(), place->GetPositionZ()))
            Spell::SendCastResult(GetCaster()->ToPlayer(), GetSpellInfo(), 0, SPELL_FAILED_NOPATH);
    }

    void Register() override
    {
        OnCheckCast += SpellCheckCastFn(spell_dc_pet_move_to::CheckCast);
        OnEffectHit += SpellEffectFn(spell_dc_pet_move_to::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

class npc_dc_beast_handler : public CreatureScript
{
public:
    npc_dc_beast_handler() : CreatureScript("npc_dc_beast_handler") { }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        DCPets::ShowPet(player, creature);
        ClearGossipMenuFor(player);
        if (creature->IsQuestGiver())
            player->PrepareQuestMenu(creature->GetGUID());
        AddGossipItemFor(player, GOSSIP_ICON_CHAT, "What is my pet like?", GOSSIP_SENDER_MAIN, ACTION_MY_PET);
        AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Tell me about temperaments and quirks.", GOSSIP_SENDER_MAIN,
            ACTION_EXPLAIN);
        if (creature->HasNpcFlag(UNIT_NPC_FLAG_STABLEMASTER) && player->IsClass(CLASS_HUNTER, CLASS_CONTEXT_PET))
            AddGossipItemFor(player, GOSSIP_ICON_CHAT, "I want to visit my stable.", GOSSIP_SENDER_MAIN, ACTION_STABLE);
        if (creature->IsVendor())
            AddGossipItemFor(player, GOSSIP_ICON_VENDOR, "Show me your goods.", GOSSIP_SENDER_MAIN, ACTION_SHOP);
        SendGossipMenuFor(player, TEXT_HELLO, creature->GetGUID());
        return true;
    }

    bool OnQuestAccept(Player* player, Creature* creature, Quest const* /*quest*/) override
    {
        DCPets::ShowPet(player, creature);
        return false;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
    {
        switch (action)
        {
            case ACTION_MY_PET:
            {
                CloseGossipMenuFor(player);
                Pet const* pet = player->GetPet();
                creature->Whisper(pet ? DCPets::DescribePet(pet) : "Call your pet, then I can have a look at it.",
                    LANG_UNIVERSAL, player);
                break;
            }
            case ACTION_EXPLAIN:
                ClearGossipMenuFor(player);
                AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Back", GOSSIP_SENDER_MAIN, ACTION_BACK);
                SendGossipMenuFor(player, TEXT_EXPLAIN, creature->GetGUID());
                break;
            case ACTION_STABLE:
                CloseGossipMenuFor(player);
                player->GetSession()->SendStablePet(creature->GetGUID());
                break;
            case ACTION_SHOP:
                player->GetSession()->SendListInventory(creature->GetGUID());
                break;
            default:
                return OnGossipHello(player, creature);
        }

        return true;
    }

private:
    enum Actions : uint32
    {
        ACTION_MY_PET   = GOSSIP_ACTION_INFO_DEF + 1,
        ACTION_EXPLAIN  = GOSSIP_ACTION_INFO_DEF + 2,
        ACTION_SHOP     = GOSSIP_ACTION_INFO_DEF + 3,
        ACTION_BACK     = GOSSIP_ACTION_INFO_DEF + 4,
        ACTION_STABLE   = GOSSIP_ACTION_INFO_DEF + 5
    };

    // npc_text
    enum Texts : uint32
    {
        TEXT_HELLO      = 880000,
        TEXT_EXPLAIN    = 880001
    };
};

void AddSC_dc_pet_identity_scripts()
{
    RegisterSpellScript(spell_dc_pet_quirk_conditional);
    RegisterSpellScript(spell_dc_pet_temperament_tonic);
    RegisterSpellScript(spell_dc_pet_move_to);
    new npc_dc_beast_handler();
}
