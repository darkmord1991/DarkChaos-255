/*
 * DarkChaos: the spell scripts of the 750-975 profession gear (professions phase 8.4k).
 *
 * The gear's spells are data (tools/professions/gen_phase8_gearprocs.py: Spell.dbc overlay, spell_proc,
 * conditions, spell_pet_auras); these scripts do the parts the data can not:
 *
 * - Alchemist stones (157136, 188026, 362523-362526, 362575-362582): the proc raises the wearer's highest of
 *   Strength, Agility and Intellect (362520-362522) by the proc aura's amount, as the Darkmoon Card: Greatness does
 *   with its fixed buffs.
 *   The amount is the band's, so one buff spell per stat serves every stone.
 * - Wanton Sorcery (222276, Sorcerous Shadowruby Pendant): the use hits the target with a fire, frost or arcane
 *   bolt (362527-362529) at random.
 * - Utterly Twisted (362530, on the warlock's demons through spell_pet_auras): the demon's death heals the master
 *   with 222302, whose 3-min marker on the master stops the next heal. The proc's own cooldown would not do: a
 *   newly summoned demon gets a new aura.
 * - Subtle Advantage (222273, Subtle Shadowruby Pendant): a killing blow on an enemy that gives experience or honor
 *   (spell_proc AttributesMask) takes the aura's amount in seconds off the remaining cooldown of Sprint.
 *
 * Phase 8.4l (tools/professions/gen_phase8_decks.py) adds the Endless Tinctures, Card of Omens and the Darkmoon decks:
 *
 * - Tincture of Fractional Power (265440): the use needs an active flask (a spell of both elixir groups) and copies
 *   its stat (the MiscValue of its first SPELL_AURA_MOD_STAT effect) with one of four buffs; a flask of another kind
 *   gives the wearer's highest of Strength, Agility and Intellect.
 * - Darkmoon decks (8 equip auras): the deck draws a random card of its eight (a buff with the card's amount) when it
 *   is applied and every 20 sec in combat (or when no card is up, after death). The cards are not saved
 *   (spell_custom_attr), so a login draws again; removing the deck removes its card.
 * - Fathoms, Squalls and Tides also proc: the topmost card gives the anchor's damage, the squall's duration or the
 *   number of injured party members the tide heals.
 * - Flip Card (166550, Card of Omens): the spell loot gives now and then a card; the script adds the coins.
 * The generator checks the card lists, the four buffs and the coins below against spec/phase8_decks.json.
 */

#include "Containers.h"
#include "Opcodes.h"
#include "Player.h"
#include "Random.h"
#include "SpellAuraEffects.h"
#include "SpellHistory.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "WorldPacket.h"
#include "dc_professions.h"

#include <algorithm>
#include <array>
#include <list>
#include <unordered_map>
#include <utility>
#include <vector>

namespace
{
    enum DCProfessionGearSpells : uint32
    {
        SPELL_DC_STONE_STRENGTH        = 362520,
        SPELL_DC_STONE_AGILITY         = 362521,
        SPELL_DC_STONE_INTELLECT       = 362522,
        SPELL_DC_WANTON_FIRE           = 362527,
        SPELL_DC_WANTON_FROST          = 362528,
        SPELL_DC_WANTON_ARCANA         = 362529,
        SPELL_DC_UTTERLY_TWISTED_HEAL  = 222302,
        SPELL_SPRINT_RANK_1            = 2983,
        SPELL_SPRINT_RANK_2            = 8696,
        SPELL_SPRINT_RANK_3            = 11305
    };

    std::array<uint32, 3> const WantonSorcerySpells = { SPELL_DC_WANTON_FIRE, SPELL_DC_WANTON_FROST,
        SPELL_DC_WANTON_ARCANA };
    std::array<uint32, 3> const SprintSpells = { SPELL_SPRINT_RANK_1, SPELL_SPRINT_RANK_2, SPELL_SPRINT_RANK_3 };

    enum DCProfessionDeckSpells : uint32
    {
        SPELL_DC_DECK_SQUALLS          = 276123,
        SPELL_DC_DECK_TIDES            = 276135,
        SPELL_DC_DECK_FATHOMS          = 276176,
        SPELL_DC_SUFFOCATING_SQUALL    = 276132,
        SPELL_DC_REJUVENATING_TIDES    = 276146,
        SPELL_DC_FATHOM_FALL           = 276199
    };

    uint32 constexpr CARD_OF_OMENS_MONEY_MIN = 5000;
    uint32 constexpr CARD_OF_OMENS_MONEY_MAX = 30000;
    float constexpr TIDES_RANGE = 40.0f;

    using DeckCards = std::array<uint32, 8>;

    // Tincture of Fractional Power: the flask's stat -> the buff that copies it (Tincture of the Undertow, of the
    // Currents, of the Vast Horizon, of Endless Fathoms)
    std::array<std::pair<Stats, uint32>, 4> const FractionalPowerBuffs = { {
        { STAT_STRENGTH, 265446 },
        { STAT_AGILITY, 265442 },
        { STAT_STAMINA, 265444 },
        { STAT_INTELLECT, 265443 }
    } };

    // deck aura -> its eight card buffs, Ace first (spec/phase8_decks.json 'decks')
    std::unordered_map<uint32, DeckCards> const DarkmoonDeckCards = {
        { 191563, { 191545, 191548, 191549, 191550, 191551, 191552, 191553, 191554 } }, // Dominion
        { 191611, { 191603, 191604, 191605, 191606, 191607, 191608, 191609, 191610 } }, // Hellfire
        { 191623, { 191615, 191616, 191617, 191618, 191619, 191620, 191621, 191622 } }, // Promises
        { 191632, { 191624, 191625, 191626, 191627, 191628, 191629, 191630, 191631 } }, // Immortality
        { 276176, { 276187, 276188, 276189, 276190, 276191, 276192, 276193, 276194 } }, // Fathoms
        { 276123, { 276124, 276125, 276126, 276127, 276128, 276129, 276130, 276131 } }, // Squalls
        { 276135, { 276136, 276137, 276138, 276139, 276140, 276141, 276142, 276143 } }, // Tides
        { 276202, { 276204, 276205, 276206, 276207, 276208, 276209, 276210, 276211 } }  // Blockades
    };

    DeckCards const* CardsOf(uint32 deck)
    {
        auto itr = DarkmoonDeckCards.find(deck);
        return itr != DarkmoonDeckCards.end() ? &itr->second : nullptr;
    }

    // the card that is up: the deck's card buff on the target, nullptr when none
    AuraEffect const* TopCard(Unit const* target, DeckCards const& cards)
    {
        for (uint32 card : cards)
            if (AuraEffect const* effect = target->GetAuraEffect(card, EFFECT_0))
                return effect;

        return nullptr;
    }

    void RemoveCards(Unit* target, DeckCards const& cards)
    {
        for (uint32 card : cards)
            target->RemoveAurasDueToSpell(card);
    }

    // a new card on top: the old one goes, a random one of the eight comes up (its heal or mana with it)
    void ShuffleDeck(Unit* target, uint32 deck)
    {
        DeckCards const* cards = CardsOf(deck);
        if (!cards)
            return;

        RemoveCards(target, *cards);
        target->CastSpell(target, Acore::Containers::SelectRandomContainerElement(*cards), true);
    }

    // in combat every tick; out of combat only when no card is up (after death or on login)
    void ShuffleOnTick(Unit* target, uint32 deck)
    {
        DeckCards const* cards = CardsOf(deck);
        if (cards && (target->IsInCombat() || !TopCard(target, *cards)))
            ShuffleDeck(target, deck);
    }

    // the flask the unit has up: a spell of both the battle and the guardian elixir group
    Aura const* ActiveFlask(Unit const* unit)
    {
        for (auto const& [spellId, application] : unit->GetAppliedAuras())
            if (sSpellMgr->IsSpellMemberOfSpellGroup(spellId, SPELL_GROUP_ELIXIR_BATTLE)
                && sSpellMgr->IsSpellMemberOfSpellGroup(spellId, SPELL_GROUP_ELIXIR_GUARDIAN))
                return application->GetBase();

        return nullptr;
    }
}

// 157136, 188026, 362523-362526, 362575-362582 (Kul Tiran upgrade stages 1-8) - Alchemist Stone
class spell_dc_prof_alchemist_stone : public AuraScript
{
    PrepareAuraScript(spell_dc_prof_alchemist_stone);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DC_STONE_STRENGTH, SPELL_DC_STONE_AGILITY, SPELL_DC_STONE_INTELLECT });
    }

    void HandleProc(AuraEffect const* aurEff, ProcEventInfo& /*eventInfo*/)
    {
        PreventDefaultAction();

        Unit* target = GetTarget();
        uint32 buff = SPELL_DC_STONE_STRENGTH;
        float best = target->GetStat(STAT_STRENGTH);

        if (target->GetStat(STAT_AGILITY) > best)
        {
            buff = SPELL_DC_STONE_AGILITY;
            best = target->GetStat(STAT_AGILITY);
        }

        if (target->GetStat(STAT_INTELLECT) > best)
            buff = SPELL_DC_STONE_INTELLECT;

        target->CastCustomSpell(buff, SPELLVALUE_BASE_POINT0, aurEff->GetAmount(), target, TRIGGERED_FULL_MASK,
            nullptr, aurEff);
    }

    void Register() override
    {
        OnEffectProc += AuraEffectProcFn(spell_dc_prof_alchemist_stone::HandleProc, EFFECT_0,
            SPELL_AURA_PROC_TRIGGER_SPELL);
    }
};

// 222276 - Wanton Sorcery
class spell_dc_prof_wanton_sorcery : public SpellScript
{
    PrepareSpellScript(spell_dc_prof_wanton_sorcery);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo(WantonSorcerySpells);
    }

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        if (Unit* target = GetHitUnit())
            GetCaster()->CastSpell(target, Acore::Containers::SelectRandomContainerElement(WantonSorcerySpells), true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_dc_prof_wanton_sorcery::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 362530 - Utterly Twisted (the demon's aura)
class spell_dc_prof_utterly_twisted : public AuraScript
{
    PrepareAuraScript(spell_dc_prof_utterly_twisted);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DC_UTTERLY_TWISTED_HEAL });
    }

    bool CheckProc(ProcEventInfo& /*eventInfo*/)
    {
        Unit* owner = GetTarget()->GetOwner();
        return owner && owner->IsAlive() && !owner->HasAura(SPELL_DC_UTTERLY_TWISTED_HEAL);
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(spell_dc_prof_utterly_twisted::CheckProc);
    }
};

// 222273 - Subtle Advantage
class spell_dc_prof_subtle_advantage : public AuraScript
{
    PrepareAuraScript(spell_dc_prof_subtle_advantage);

    void HandleProc(AuraEffect const* aurEff, ProcEventInfo& /*eventInfo*/)
    {
        PreventDefaultAction();

        int32 const reduction = -aurEff->GetAmount() * static_cast<int32>(IN_MILLISECONDS);
        for (uint32 sprint : SprintSpells)
            GetTarget()->GetSpellHistory()->ModifyCooldown(sprint, reduction);
    }

    void Register() override
    {
        OnEffectProc += AuraEffectProcFn(spell_dc_prof_subtle_advantage::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
    }
};

// 265440 - Tincture of Fractional Power
class spell_dc_prof_fractional_power : public SpellScript
{
    PrepareSpellScript(spell_dc_prof_fractional_power);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        for (auto const& entry : FractionalPowerBuffs)
            if (!ValidateSpellInfo({ entry.second }))
                return false;

        return true;
    }

    SpellCastResult CheckCast()
    {
        return ActiveFlask(GetCaster()) ? SPELL_CAST_OK : SPELL_FAILED_CASTER_AURASTATE;
    }

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        Unit* caster = GetCaster();
        Aura const* flask = ActiveFlask(caster);
        if (!flask)
            return;

        // the flask's stat, else the highest of Strength, Agility and Intellect
        int32 stat = -1;
        for (uint8 i = 0; i < MAX_SPELL_EFFECTS && stat < 0; ++i)
            if (AuraEffect const* effect = flask->GetEffect(i))
                if (effect->GetAuraType() == SPELL_AURA_MOD_STAT && effect->GetMiscValue() >= STAT_STRENGTH
                    && effect->GetMiscValue() <= STAT_INTELLECT)
                    stat = effect->GetMiscValue();

        if (stat < 0)
        {
            stat = STAT_STRENGTH;
            if (caster->GetStat(STAT_AGILITY) > caster->GetStat(Stats(stat)))
                stat = STAT_AGILITY;
            if (caster->GetStat(STAT_INTELLECT) > caster->GetStat(Stats(stat)))
                stat = STAT_INTELLECT;
        }

        for (auto const& [buffStat, buff] : FractionalPowerBuffs)
            if (buffStat == stat)
                caster->CastSpell(caster, buff, true);
    }

    void Register() override
    {
        OnCheckCast += SpellCheckCastFn(spell_dc_prof_fractional_power::CheckCast);
        OnEffectHitTarget += SpellEffectFn(spell_dc_prof_fractional_power::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 191563, 191611, 191623, 191632, 276202 - Darkmoon Deck (Dominion, Hellfire, Promises, Immortality, Blockades)
class spell_dc_prof_darkmoon_deck : public AuraScript
{
    PrepareAuraScript(spell_dc_prof_darkmoon_deck);

    bool Validate(SpellInfo const* spellInfo) override
    {
        DeckCards const* cards = CardsOf(spellInfo->Id);
        return cards && ValidateSpellInfo(*cards);
    }

    void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        ShuffleDeck(GetTarget(), GetId());
    }

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        ShuffleOnTick(GetTarget(), GetId());
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (DeckCards const* cards = CardsOf(GetId()))
            RemoveCards(GetTarget(), *cards);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_dc_prof_darkmoon_deck::HandleApply, EFFECT_0,
            SPELL_AURA_PERIODIC_DUMMY, AURA_EFFECT_HANDLE_REAL);
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_dc_prof_darkmoon_deck::HandlePeriodic, EFFECT_0,
            SPELL_AURA_PERIODIC_DUMMY);
        AfterEffectRemove += AuraEffectRemoveFn(spell_dc_prof_darkmoon_deck::HandleRemove, EFFECT_0,
            SPELL_AURA_PERIODIC_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 276176, 276123, 276135 - Darkmoon Deck (Fathoms, Squalls, Tides): the shuffle, and a proc the topmost card sets
class spell_dc_prof_darkmoon_deck_proc : public AuraScript
{
    PrepareAuraScript(spell_dc_prof_darkmoon_deck_proc);

    bool Validate(SpellInfo const* spellInfo) override
    {
        DeckCards const* cards = CardsOf(spellInfo->Id);
        return cards && ValidateSpellInfo(*cards)
            && ValidateSpellInfo({ SPELL_DC_FATHOM_FALL, SPELL_DC_SUFFOCATING_SQUALL, SPELL_DC_REJUVENATING_TIDES });
    }

    void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        ShuffleDeck(GetTarget(), GetId());
    }

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        ShuffleOnTick(GetTarget(), GetId());
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (DeckCards const* cards = CardsOf(GetId()))
            RemoveCards(GetTarget(), *cards);
    }

    bool CheckProc(ProcEventInfo& eventInfo)
    {
        DeckCards const* cards = CardsOf(GetId());
        return cards && TopCard(GetTarget(), *cards) && (GetId() == SPELL_DC_DECK_TIDES || eventInfo.GetActionTarget());
    }

    // Tides: up to the card's number of injured party members in range, the most injured first
    void HealParty(Unit* caster, int32 count, AuraEffect const* aurEff)
    {
        std::list<Unit*> members;
        caster->GetPartyMembers(members);

        std::vector<Unit*> injured;
        for (Unit* member : members)
            if (member->IsAlive() && !member->IsFullHealth() && caster->IsWithinDistInMap(member, TIDES_RANGE))
                injured.push_back(member);

        std::sort(injured.begin(), injured.end(), [](Unit const* a, Unit const* b)
        {
            return a->GetHealthPct() < b->GetHealthPct();
        });

        if (injured.size() > static_cast<size_t>(std::max(count, 0)))
            injured.resize(static_cast<size_t>(std::max(count, 0)));

        for (Unit* member : injured)
            caster->CastSpell(member, SPELL_DC_REJUVENATING_TIDES, TRIGGERED_FULL_MASK, nullptr, aurEff);
    }

    void HandleProc(AuraEffect const* aurEff, ProcEventInfo& eventInfo)
    {
        PreventDefaultAction();

        Unit* target = GetTarget();
        DeckCards const* cards = CardsOf(GetId());
        AuraEffect const* card = cards ? TopCard(target, *cards) : nullptr;
        if (!card)
            return;

        int32 const amount = card->GetAmount();
        Unit* victim = eventInfo.GetActionTarget();
        switch (GetId())
        {
            case SPELL_DC_DECK_FATHOMS:
                if (victim)
                    target->CastCustomSpell(SPELL_DC_FATHOM_FALL, SPELLVALUE_BASE_POINT0, amount, victim,
                        TRIGGERED_FULL_MASK, nullptr, aurEff);
                break;
            case SPELL_DC_DECK_SQUALLS:
                if (victim)
                    target->CastCustomSpell(SPELL_DC_SUFFOCATING_SQUALL, SPELLVALUE_AURA_DURATION, amount, victim,
                        TRIGGERED_FULL_MASK, nullptr, aurEff);
                break;
            case SPELL_DC_DECK_TIDES:
                HealParty(target, amount, aurEff);
                break;
            default:
                break;
        }
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_dc_prof_darkmoon_deck_proc::HandleApply, EFFECT_0,
            SPELL_AURA_PERIODIC_DUMMY, AURA_EFFECT_HANDLE_REAL);
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_dc_prof_darkmoon_deck_proc::HandlePeriodic, EFFECT_0,
            SPELL_AURA_PERIODIC_DUMMY);
        AfterEffectRemove += AuraEffectRemoveFn(spell_dc_prof_darkmoon_deck_proc::HandleRemove, EFFECT_0,
            SPELL_AURA_PERIODIC_DUMMY, AURA_EFFECT_HANDLE_REAL);
        DoCheckProc += AuraCheckProcFn(spell_dc_prof_darkmoon_deck_proc::CheckProc);
        OnEffectProc += AuraEffectProcFn(spell_dc_prof_darkmoon_deck_proc::HandleProc, EFFECT_1,
            SPELL_AURA_PROC_TRIGGER_SPELL);
    }
};

// 166550 - Flip Card (Card of Omens)
class spell_dc_prof_card_of_omens : public SpellScript
{
    PrepareSpellScript(spell_dc_prof_card_of_omens);

    void HandleCoins(SpellEffIndex /*effIndex*/)
    {
        Player* player = GetHitUnit() ? GetHitUnit()->ToPlayer() : nullptr;
        if (!player)
            return;

        uint32 const money = urand(CARD_OF_OMENS_MONEY_MIN, CARD_OF_OMENS_MONEY_MAX);
        if (!player->ModifyMoney(static_cast<int32>(money)))
            return;

        WorldPacket data(SMSG_LOOT_MONEY_NOTIFY, 4 + 1);
        data << uint32(money);
        data << uint8(1);                                   // "You loot ..."
        player->SendDirectMessage(&data);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_dc_prof_card_of_omens::HandleCoins, EFFECT_0,
            SPELL_EFFECT_CREATE_RANDOM_ITEM);
    }
};

void AddSC_dc_professions_spells()
{
    RegisterSpellScript(spell_dc_prof_alchemist_stone);
    RegisterSpellScript(spell_dc_prof_wanton_sorcery);
    RegisterSpellScript(spell_dc_prof_utterly_twisted);
    RegisterSpellScript(spell_dc_prof_subtle_advantage);
    RegisterSpellScript(spell_dc_prof_fractional_power);
    RegisterSpellScript(spell_dc_prof_darkmoon_deck);
    RegisterSpellScript(spell_dc_prof_darkmoon_deck_proc);
    RegisterSpellScript(spell_dc_prof_card_of_omens);
}
