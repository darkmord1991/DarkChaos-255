/*
 * This file is part of the AzerothCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU Affero General Public License as published by the
 * Free Software Foundation; either version 3 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License for
 * more details.
 *
 * You should have received a copy of the GNU Affero General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

/*
 * The eyes of Pandaria's feats (pandaria_feats_dc.h). What each feat asks for stands in the two files beside this one.
 *
 * ScriptNames:
 *   spell_dc_pandaria_feat_aura      the auras of Watch::Auras
 *   spell_dc_pandaria_feat_cast      the spells of Watch::Casts and Watch::Hits
 *   achievement_dc_pandaria_feat     the criteria of Watch::Checks (achievement_criteria_data, type 11)
 */

#include "pandaria_feats_dc.h"
#include "AchievementCriteriaScript.h"
#include "Creature.h"
#include "DBCStores.h"
#include "GameTime.h"
#include "GlobalScript.h"
#include "ObjectMgr.h"
#include "PlayerScript.h"
#include "QuestDef.h"
#include "ScriptMgr.h"
#include "SharedDefines.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "UnitScript.h"
#include "WorldSession.h"

namespace DCPandariaFeats
{
namespace
{
enum FeatMaps
{
    MAP_PANDARIA            = 870,
    MAP_MOGUSHAN_VAULTS     = 1008,
    MAP_ISLE_OF_THUNDER     = 1064
};

enum FeatCredits
{
    CREDIT_DAILY_QUESTS     = 945534
};

struct FeatNotes : public DataMap::Base
{
    std::unordered_map<uint32, Notes> ByFeat;
};
}

Watch& GetWatch()
{
    static Watch watch;
    return watch;
}

Notes& NotesOf(Map* map, uint32 feat)
{
    return map->CustomData.GetDefault<FeatNotes>("DCPandariaFeats")->ByFeat[feat];
}

uint32 Now()
{
    return uint32(GameTime::GetGameTimeMS().count());
}

bool IsWithin(Notes& notes, uint32 events, Milliseconds time)
{
    uint32 const now = Now();
    notes.Stamps.push_back(now);
    std::erase_if(notes.Stamps, [now, time](uint32 stamp) { return getMSTimeDiff(stamp, now) > uint32(time.count()); });
    return notes.Stamps.size() >= events;
}

bool IsHuman(Player const* player)
{
    return player->GetSession() && !player->GetSession()->IsBot();
}

bool IsHuman(Unit const* unit)
{
    Player const* player = unit ? unit->ToPlayer() : nullptr;
    return player && IsHuman(player);
}

void Credit(Player* player, uint32 credit)
{
    player->UpdateAchievementCriteria(ACHIEVEMENT_CRITERIA_TYPE_BE_SPELL_TARGET, credit);
}

void CreditMap(Map* map, uint32 credit)
{
    for (auto const& ref : map->GetPlayers())
        if (Player* player = ref.GetSource())
            Credit(player, credit);
}

// The core calls this before the state is kept, also while an instance is loaded and when nothing changes.
class PandariaFeatsStates : public GlobalScript
{
public:
    PandariaFeatsStates() : GlobalScript("PandariaFeatsStates", { GLOBALHOOK_ON_BEFORE_SET_BOSS_STATE }) { }

    void OnBeforeSetBossState(uint32 id, EncounterState newState, EncounterState oldState, Map* instance) override
    {
        if (!instance || newState == oldState || oldState == TO_BE_DECIDED)
            return;

        Watch const& watch = GetWatch();
        uint32 const mapId = instance->GetId();

        if (newState == IN_PROGRESS)
            for (FeatOfFight const& fight : watch.Fights)
                if (fight.MapId == mapId && fight.BossId == id)
                    NotesOf(instance, fight.Feat) = Notes();

        for (StateWatch const& state : watch.States)
            if (state.MapId == mapId && state.BossId == id)
                state.Function(instance, newState);

        if (newState != DONE)
            return;

        for (StateCredit const& credit : watch.Credits)
            if (credit.MapId == mapId && credit.BossId == id && (!credit.IsEarned || credit.IsEarned(instance)))
                CreditMap(instance, credit.CreditId);
    }
};

class PandariaFeatsDeaths : public UnitScript
{
public:
    PandariaFeatsDeaths() : UnitScript("PandariaFeatsDeaths", true, { UNITHOOK_ON_UNIT_DEATH }) { }

    void OnUnitDeath(Unit* unit, Unit* /*killer*/) override
    {
        if (!unit->IsCreature() || !unit->FindMap() || !unit->FindMap()->IsDungeon())
            return;

        auto const& deaths = GetWatch().Deaths;
        if (auto itr = deaths.find(unit->GetEntry()); itr != deaths.end())
            itr->second(unit->ToCreature());
    }
};

class PandariaFeatsPlayers : public PlayerScript
{
public:
    PandariaFeatsPlayers() : PlayerScript("PandariaFeatsPlayers",
        { PLAYERHOOK_ON_PLAYER_COMPLETE_QUEST, PLAYERHOOK_ON_TEXT_EMOTE }) { }

    void OnPlayerTextEmote(Player* player, uint32 textEmote, uint32 /*emoteNum*/, ObjectGuid /*guid*/) override
    {
        if (textEmote == TEXT_EMOTE_DANCE && player->GetMapId() == MAP_MOGUSHAN_VAULTS)
            DanceInTheVaults(player);
    }

    // Every Day I'm Pand-a-ren: the core holds 25 daily quests of one day, and all of them have to be Pandaria's.
    void OnPlayerCompleteQuest(Player* player, Quest const* quest) override
    {
        if (!quest->IsDaily() || !IsPandaria(quest))
            return;

        for (uint32 slot = 0; slot < PLAYER_MAX_DAILY_QUESTS; ++slot)
        {
            Quest const* done = sObjectMgr->GetQuestTemplate(
                player->GetUInt32Value(PLAYER_FIELD_DAILY_QUESTS_1 + slot));
            if (!done || !IsPandaria(done))
                return;
        }

        Credit(player, CREDIT_DAILY_QUESTS);
    }

private:
    static bool IsPandaria(Quest const* quest)
    {
        AreaTableEntry const* area = quest->GetZoneOrSort() > 0 ?
            sAreaTableStore.LookupEntry(uint32(quest->GetZoneOrSort())) : nullptr;
        return area && (area->mapid == MAP_PANDARIA || area->mapid == MAP_ISLE_OF_THUNDER);
    }
};

class spell_dc_pandaria_feat_aura : public AuraScript
{
    PrepareAuraScript(spell_dc_pandaria_feat_aura);

    void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Report(true, AURA_REMOVE_NONE);
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Report(false, GetTargetApplication()->GetRemoveMode());
    }

    void Report(bool isApplied, AuraRemoveMode removeMode)
    {
        auto const& auras = GetWatch().Auras;
        if (auto itr = auras.find(GetId()); itr != auras.end())
            itr->second({ GetAura(), GetTarget(), isApplied, removeMode });
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_dc_pandaria_feat_aura::HandleApply, EFFECT_FIRST_FOUND,
            SPELL_AURA_ANY, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
        AfterEffectRemove += AuraEffectRemoveFn(spell_dc_pandaria_feat_aura::HandleRemove, EFFECT_FIRST_FOUND,
            SPELL_AURA_ANY, AURA_EFFECT_HANDLE_REAL);
    }
};

class spell_dc_pandaria_feat_cast : public SpellScript
{
    PrepareSpellScript(spell_dc_pandaria_feat_cast);

    void HandleCast()
    {
        auto const& casts = GetWatch().Casts;
        if (auto itr = casts.find(GetSpellInfo()->Id); itr != casts.end())
            itr->second(GetCaster());
    }

    void HandleHit()
    {
        auto const& hits = GetWatch().Hits;
        if (auto itr = hits.find(GetSpellInfo()->Id); itr != hits.end() && GetHitUnit())
            itr->second(GetCaster(), GetHitUnit());
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_dc_pandaria_feat_cast::HandleCast);
        AfterHit += SpellHitFn(spell_dc_pandaria_feat_cast::HandleHit);
    }
};

class achievement_dc_pandaria_feat : public AchievementCriteriaScript
{
public:
    achievement_dc_pandaria_feat() : AchievementCriteriaScript("achievement_dc_pandaria_feat") { }

    bool OnCheck(Player* source, Unit* target, uint32 criteriaId) override
    {
        Creature* victim = target ? target->ToCreature() : nullptr;
        if (!victim || !victim->FindMap())
            return false;

        auto const& checks = GetWatch().Checks;
        auto itr = checks.find(criteriaId);
        return itr != checks.end() && itr->second(source, victim);
    }
};
}

void AddSC_dc_pandaria_feats()
{
    using namespace DCPandariaFeats;

    AddDungeonFeats(GetWatch());
    AddRaidFeats(GetWatch());

    new PandariaFeatsStates();
    new PandariaFeatsDeaths();
    new PandariaFeatsPlayers();
    new achievement_dc_pandaria_feat();
    RegisterSpellScript(spell_dc_pandaria_feat_aura);
    RegisterSpellScript(spell_dc_pandaria_feat_cast);
}
