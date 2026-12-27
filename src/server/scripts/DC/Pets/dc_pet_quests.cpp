/*
 * Dark Chaos - hunter quests with pets, map by map
 * ================================================
 *
 * A chain of quests at a Beast Handler, so far on map 750: feed the pet its favourite food, reach a bond level, tame
 * three kinds of beasts that are at home on this map, and lure a rare one that comes for this hunter alone. What a
 * quest asks for is a row of dc_pet_quests, and the credit is the first objective of the quest.
 *
 * The lure is an object that stands open to everybody with the quest. The beast that comes to it is seen by its hunter
 * only, has the level of the hunter, and cannot be killed: with its last strength it slips away, and the next click
 * brings it back. So there is no wait for a respawn, and nothing to gain from bringing it again and again.
 *
 * Every tamed beast counts for the achievements too: its kind on this map, its signature, and an Alpha, Elder or Runt.
 */

#include "dc_pet_quests.h"
#include "dc_pet_abilities.h"
#include "dc_pet_bond.h"
#include "dc_pet_feeding.h"
#include "dc_pet_identity.h"
#include "dc_pet_intro.h"
#include "dc_pet_wild_variants.h"
#include "Chat.h"
#include "DBCStores.h"
#include "DatabaseEnv.h"
#include "GameObject.h"
#include "Log.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "ObjectMgr.h"
#include "Pet.h"
#include "PetIdentity.h"
#include "PetRolls.h"
#include "Player.h"
#include "QuestDef.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "TemporarySummon.h"
#include <algorithm>
#include <unordered_map>
#include <unordered_set>
#include <vector>

using namespace DarkChaos;
using namespace std::chrono_literals;

namespace
{
    // dc_pet_quests.goal
    enum class PetGoal : uint8
    {
        Meal    = 1,        // the pet gets its favourite food
        Bond    = 2,        // a pet with bond level `value`
        Kinds   = 3,        // tamed pets of different families that live on map `value`
        Lure    = 4         // tame the `beast` that comes to the object `value`
    };

    struct PetQuest
    {
        uint32 Id;
        PetGoal Goal;
        uint32 Value;
        uint32 Beast;
        uint32 Credit;
        uint32 Count;
    };

    constexpr float LURED_FROM = 25.0f;             // yards in front of the lure
    constexpr float LURED_TO = 3.0f;
    constexpr uint32 LURED_FOR = 3 * MINUTE * IN_MILLISECONDS;

    // Written once at startup
    std::vector<PetQuest> quests;
    std::unordered_map<uint32, std::unordered_set<uint32>> natives;     // map: tameable creatures that stand there

    struct LuredBeast : DataMap::Base
    {
        ObjectGuid Guid;
    };

    constexpr char const* LURED_BEAST = "DCPetLure";

    void Tell(Player const* player, std::string const& text)
    {
        ChatHandler(player->GetSession()).SendSysMessage(text);
    }

    bool IsUsable(PetQuest const& row)
    {
        CreatureTemplate const* beast = sObjectMgr->GetCreatureTemplate(row.Beast);
        switch (row.Goal)
        {
            case PetGoal::Meal:
                return true;
            case PetGoal::Bond:
                return row.Value > 0 && row.Value <= PetRolls::MAX_BOND_LEVEL;
            case PetGoal::Kinds:
                return sMapStore.LookupEntry(row.Value) != nullptr;
            case PetGoal::Lure:
                return sObjectMgr->GetGameObjectTemplate(row.Value) && beast && beast->IsTameable(false);
            default:
                return false;
        }
    }

    // A random bot would carry these around for good, and nobody can finish one whose part is turned off
    bool CanFinish(Player const* player, PetQuest const& row)
    {
        if (!HasStoredPets(player))
            return false;

        switch (row.Goal)
        {
            case PetGoal::Meal:
                return DCPets::IsIdentityEnabled() && DCPets::HasFoodBonus();
            case PetGoal::Bond:
                return DCPets::IsBondEnabled();
            default:
                return true;
        }
    }

    // "newPet" is a pet that was tamed a moment ago and is not in the stable data yet
    uint32 CountKinds(Player* player, uint32 mapId, Pet const* newPet)
    {
        std::vector<uint32> pets = GetTamedPets(player);
        if (newPet)
            pets.push_back(newPet->GetEntry());

        std::unordered_set<uint32> const& atHome = natives.at(mapId);
        std::unordered_set<uint32> families;
        for (uint32 entry : pets)
            if (atHome.count(entry))
                families.insert(sObjectMgr->GetCreatureTemplate(entry)->family);

        return families.size();
    }

    void CheckQuest(Player* player, PetQuest const& row, Pet const* newPet)
    {
        if (player->GetQuestStatus(row.Id) != QUEST_STATUS_INCOMPLETE)
            return;

        if (row.Goal == PetGoal::Bond)
        {
            Pet const* pet = newPet ? newPet : player->GetPet();
            PetTraits const* traits = pet ? GetPetTraits(pet) : nullptr;
            if (traits && traits->BondLevel >= row.Value)
                DCPets::GiveCredit(player, row.Credit);
        }
        else if (row.Goal == PetGoal::Kinds)
        {
            uint32 const kinds = std::min(CountKinds(player, row.Value, newPet), row.Count);
            for (uint32 has = player->GetReqKillOrCastCurrentCount(row.Id, row.Credit); has < kinds; ++has)
                DCPets::GiveCredit(player, row.Credit);
        }
    }
}

void DCPets::LoadQuestData()
{
    quests.clear();
    natives.clear();
    if (QueryResult result = WorldDatabase.Query("SELECT quest, goal, value, beast FROM dc_pet_quests ORDER BY quest"))
        do
        {
            Field const* fields = result->Fetch();
            PetQuest row{ fields[0].Get<uint32>(), PetGoal(fields[1].Get<uint8>()), fields[2].Get<uint32>(),
                fields[3].Get<uint32>(), 0, 0 };
            Quest const* quest = sObjectMgr->GetQuestTemplate(row.Id);
            if (!quest || quest->RequiredNpcOrGo[0] <= 0 || !IsUsable(row))
            {
                LOG_ERROR("dc.pets.load", "Table `dc_pet_quests`: quest {} left out. It has to exist with a creature "
                    "as its first objective, and goal {}, value {} and beast {} have to fit together", row.Id,
                    uint32(row.Goal), row.Value, row.Beast);
                continue;
            }

            row.Credit = uint32(quest->RequiredNpcOrGo[0]);
            row.Count = quest->RequiredNpcOrGoCount[0];
            quests.push_back(row);
            if (row.Goal == PetGoal::Kinds)
                natives[row.Value];
        } while (result->NextRow());

    if (!natives.empty())
        for (auto const& [spawnId, data] : sObjectMgr->GetAllCreatureData())
        {
            auto const atHome = natives.find(data.mapid);
            CreatureTemplate const* info =
                atHome != natives.end() ? sObjectMgr->GetCreatureTemplate(data.id) : nullptr;
            if (info && info->IsTameable(true))
                atHome->second.insert(data.id);
        }

    std::size_t beasts = 0;
    for (auto const& [mapId, atHome] : natives)
        beasts += atHome.size();

    LOG_INFO("dc.pets.load", "Class pets: {} hunter quests, {} tameable creatures on their maps", quests.size(),
        beasts);
}

void DCPets::CheckQuests(Player* player)
{
    for (PetQuest const& row : quests)
        CheckQuest(player, row, nullptr);
}

void DCPets::CreditFavouriteMeal(Player* player)
{
    for (PetQuest const& row : quests)
        if (row.Goal == PetGoal::Meal)
            GiveCredit(player, row.Credit);
}

void DCPets::CreditTaming(Player* player, Pet const* pet, Creature const* beast)
{
    if (!HasStoredPets(player))
        return;

    for (PetQuest const& row : quests)
    {
        if (row.Goal == PetGoal::Lure && row.Beast == beast->GetEntry())
            GiveCredit(player, row.Credit);
        else
            CheckQuest(player, row, pet);
    }

    if (!HasAchievements())
        return;

    GiveCredit(player, CREDIT_KIND + pet->GetCreatureTemplate()->family);
    if (uint8 const variant = GetWildVariant(beast))
        GiveCredit(player, CREDIT_VARIANT + variant);

    if (uint32 const signature = GetSignature(pet))
        GiveCredit(player, CREDIT_SIGNATURE + signature);
}

Creature* DCPets::GetLuredBeast(Player* player)
{
    LuredBeast const* lured = player->CustomData.Get<LuredBeast>(LURED_BEAST);
    Creature* beast = lured ? ObjectAccessor::GetCreature(*player, lured->Guid) : nullptr;
    return beast && beast->IsAlive() ? beast : nullptr;
}

class dc_pet_quests_player : public PlayerScript
{
public:
    dc_pet_quests_player() : PlayerScript("dc_pet_quests_player", { PLAYERHOOK_ON_PLAYER_QUEST_ACCEPT }) { }

    void OnPlayerQuestAccept(Player* player, Quest const* quest) override
    {
        auto const row = std::find_if(quests.begin(), quests.end(),
            [quest](PetQuest const& petQuest) { return petQuest.Id == quest->GetQuestId(); });
        if (row == quests.end())
            return;

        if (CanFinish(player, *row))
            CheckQuest(player, *row, nullptr);
        else
            player->CompleteQuest(row->Id);
    }
};

// Clickable only for players with the quest: gameobject_template.Data1, and flag 4 of its addon row
class go_dc_pet_lure : public GameObjectScript
{
public:
    go_dc_pet_lure() : GameObjectScript("go_dc_pet_lure") { }

    bool OnGossipHello(Player* player, GameObject* lure) override
    {
        auto const row = std::find_if(quests.begin(), quests.end(), [lure](PetQuest const& quest)
            { return quest.Goal == PetGoal::Lure && quest.Value == lure->GetEntry(); });
        if (row == quests.end() || player->GetQuestStatus(row->Id) != QUEST_STATUS_INCOMPLETE)
            return true;

        if (DCPets::GetLuredBeast(player))
        {
            Tell(player, "It is here already. Look around you.");
            return true;
        }

        PetStable const* stable = player->GetPetStable();
        if (stable && (stable->CurrentPet || stable->GetUnslottedHunterPet()))
        {
            Tell(player, "You could not tame it, because you have a pet with you. Leave yours with a Stable Master and "
                "come back.");
            return true;
        }

        // Not from the middle of the lure: its own model would stop the beast right there
        Position to = lure->GetPosition();
        lure->MovePosition(to, LURED_TO, 0.0f);
        Position from = to;
        lure->MovePositionToFirstCollision(from, LURED_FROM - LURED_TO, 0.0f);
        from.SetOrientation(from.GetAngle(lure));
        TempSummon* beast = player->SummonCreature(row->Beast, from, TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, LURED_FOR,
            0, nullptr, true);
        if (!beast)
            return true;

        player->CustomData.GetDefault<LuredBeast>(LURED_BEAST)->Guid = beast->GetGUID();
        beast->SetHomePosition(to.GetPositionX(), to.GetPositionY(), to.GetPositionZ(), from.GetOrientation());
        beast->SetWalk(true);
        beast->GetMotionMaster()->MovePoint(0, to);
        Tell(player, "Something moves out there. It has picked up the scent.");
        return true;
    }
};

struct npc_dc_pet_lured_beast : public ScriptedAI
{
    npc_dc_pet_lured_beast(Creature* creature) : ScriptedAI(creature) { }

    // The core hides it from the eyes of others only. This keeps their spells away as well, and the bots of the group.
    bool CanBeSeen(Player const* seer) override
    {
        TempSummon const* summon = me->ToTempSummon();
        return !summon || summon->GetSummonerGUID() == seer->GetGUID();
    }

    // The template is of level 80: health and blows by the level of the hunter, before anybody sees the beast
    void InitializeAI() override
    {
        ScriptedAI::InitializeAI();
        Player const* hunter = GetHunter();
        if (!hunter)
            return;

        CreatureTemplate const* info = me->GetCreatureTemplate();
        CreatureBaseStats const* stats = sObjectMgr->GetCreatureBaseStats(hunter->GetLevel(), info->unit_class);
        uint32 const health = std::max<uint32>(stats->GenerateHealth(info), 1);
        float const damage = stats->GenerateBaseDamage(info);

        me->SetLevel(hunter->GetLevel());
        me->SetCreateHealth(health);
        me->SetStatFlatModifier(UNIT_MOD_HEALTH, BASE_VALUE, float(health));
        me->SetStatFlatModifier(UNIT_MOD_ATTACK_POWER, BASE_VALUE, float(stats->AttackPower));
        me->SetBaseWeaponDamage(BASE_ATTACK, MINDAMAGE, damage);
        me->SetBaseWeaponDamage(BASE_ATTACK, MAXDAMAGE, damage * 1.5f);
        me->UpdateAllStats();
        me->SetFullHealth();
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*mask*/) override
    {
        // Pets and totems of others can still hit it with area spells
        Player const* hunter = GetHunter();
        if (!hunter || !attacker || attacker->GetCharmerOrOwnerPlayerOrPlayerItself() != hunter)
        {
            damage = 0;
            return;
        }

        if (damage < me->GetHealth())
            return;

        damage = 0;
        if (_isLeaving)
            return;

        _isLeaving = true;
        me->DespawnOrUnsummon(500ms);
        Tell(hunter, "It has had enough and slips away. Lure it again, and do not hurt it this time.");
    }

private:
    Player const* GetHunter() const
    {
        TempSummon const* summon = me->ToTempSummon();
        Unit const* summoner = summon ? summon->GetSummonerUnit() : nullptr;
        return summoner ? summoner->ToPlayer() : nullptr;
    }

    bool _isLeaving = false;
};

void AddSC_dc_pet_quests()
{
    new dc_pet_quests_player();
    new go_dc_pet_lure();
    RegisterCreatureAI(npc_dc_pet_lured_beast);
}
