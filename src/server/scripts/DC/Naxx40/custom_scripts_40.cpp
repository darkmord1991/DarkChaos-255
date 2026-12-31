#include "Chat.h"
#include "DBCStructure.h"
#include "Group.h"
#include "Player.h"
#include "PlayerMovementMgr.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "WorldSession.h"
#include "naxx40_config.h"
#include "naxx40_instance.h"
#include "ObjectMgr.h"

class NaxxPlayerScript : public PlayerScript
{
public:
    NaxxPlayerScript() : PlayerScript("NaxxPlayerScript",
        { PLAYERHOOK_ON_BEFORE_CHOOSE_GRAVEYARD, PLAYERHOOK_CAN_ENTER_MAP }) { }

    void OnPlayerBeforeChooseGraveyard(Player* player, TeamId /*teamId*/, bool /*nearCorpse*/,
        uint32& graveyardOverride) override
    {
        if (player->GetMapId() == MAP_NAXX)
            graveyardOverride = NAXX40_GRAVEYARD;
    }

    // The entrance teleporters check these too, but summons and every other TeleportTo only pass through here.
    // GM mode is let through by MapMgr::PlayerCannotEnter before this hook runs.
    bool OnPlayerCanEnterMap(Player* player, MapEntry const* entry, InstanceTemplate const* /*instance*/,
        MapDifficulty const* /*mapDiff*/, bool loginCheck) override
    {
        if (!player || !entry || entry->MapID != MAP_NAXX)
            return true;

        // Playerbots follow their master in and never do the attunement quests.
        if (player->GetSession() && player->GetSession()->IsBot())
            return true;

        if (!Naxx40MeetsAttunement(player))
        {
            ChatHandler(player->GetSession()).SendSysMessage("You must be attuned to Naxxramas to enter.");
            return false;
        }

        // The first entry must come from the Stratholme entrance, which is what grants the entrance flag.
        if (!loginCheck && sVanillaNaxxramas->requireNaxxStrath && player->GetMapId() != MAP_STRATHOLME
            && player->GetQuestStatus(NAXX40_ENTRANCE_FLAG) != QUEST_STATUS_REWARDED)
        {
            ChatHandler(player->GetSession()).SendSysMessage(
                "You must enter Naxxramas through Stratholme once before you can be brought in another way.");
            return false;
        }

        return true;
    }
};

class naxx_northrend_entrance : public AreaTriggerScript
{
public:
    naxx_northrend_entrance() : AreaTriggerScript("naxx_northrend_entrance") { }

    bool OnTrigger(Player* player, AreaTrigger const* areaTrigger) override
    {
        // Do not allow entrance to Naxx 40 from Northrend
        // Change 10 man heroic to regular 10 man, as when 10 man heroic is not available
        Difficulty diff = player->GetGroup() ? player->GetGroup()->GetDifficulty(true) : player->GetDifficulty(true);
        // Without a guarded change map 533 still downscales 10H to 10N on entry, so skipping it is safe.
        if (diff == RAID_DIFFICULTY_10MAN_HEROIC)
        {
            Group* group = player->GetGroup();
            if (!group)
                player->SetRaidDifficulty(RAID_DIFFICULTY_10MAN_NORMAL);
            else if (Naxx40CanChangeGroupRaidDifficulty(player, group, false))
                group->SetRaidDifficulty(RAID_DIFFICULTY_10MAN_NORMAL);
        }
        switch (areaTrigger->entry)
        {
            // Naxx 10 and 25 entrances -- DC: stays map 533 (stock WotLK Naxxramas).
            // The 40-man lives on map 2921 and is entered via the EPL teleporter GO 361001.
            case 5191:
                player->GetMovementMgr().TeleportTo(533, 3005.68f, -3447.77f, 293.93f, 4.65f);
                break;
            case 5192:
                player->GetMovementMgr().TeleportTo(533, 3019.34f, -3434.36f, 293.99f, 6.27f);
                break;
            case 5193:
                player->GetMovementMgr().TeleportTo(533, 3005.9f, -3420.58f, 294.11f, 1.58f);
                break;
            case 5194:
                player->GetMovementMgr().TeleportTo(533, 2992.5f, -3434.42f, 293.94f, 3.13f);
                break;
        }
        return true;
    }
};

class naxx_exit_trigger : public AreaTriggerScript
{
public:
    naxx_exit_trigger() : AreaTriggerScript("naxx_exit_trigger") { }

    bool OnTrigger(Player* player, AreaTrigger const* areaTrigger) override
    {
        if (player->GetMapId() == MAP_NAXX)
            return player->GetMovementMgr().TeleportTo(NAXX40_OUTSIDE_MAP, NAXX40_OUTSIDE[0], NAXX40_OUTSIDE[1],
                NAXX40_OUTSIDE[2],
                NAXX40_OUTSIDE[3]);

        switch (areaTrigger->entry)
        {
            // Naxx 10 and 25 exits
            case 5196:
                player->GetMovementMgr().TeleportTo(571, 3679.25f, -1278.58f, 243.55f, 2.39f);
                break;
            case 5197:
                player->GetMovementMgr().TeleportTo(571, 3679.03f, -1259.68f, 243.55f, 3.98f);
                break;
            case 5198:
                player->GetMovementMgr().TeleportTo(571, 3661.14f, -1279.55f, 243.55f, 0.82f);
                break;
            case 5199:
                player->GetMovementMgr().TeleportTo(571, 3660.01f, -1260.99f, 243.55f, 5.51f);
                break;
        }
        return true;
    }
};

class NaxxEntryFlag_AllMapScript : public AllMapScript
{
public:
    NaxxEntryFlag_AllMapScript() : AllMapScript("NaxxEntryFlag_AllMapScript") { }

    void OnPlayerEnterAll(Map* map, Player* player) override
    {
        if (player->IsGameMaster())
            return;

        // Check if mapId equals to Naxxramas (DC: map 2921)
        if (map->GetId() != NaxxramasMapId)
            return;

        // Only an attuned player earns the flag; it unlocks the skip teleporter on later visits.
        if (Naxx40MeetsAttunement(player) && player->GetQuestStatus(NAXX40_ENTRANCE_FLAG) != QUEST_STATUS_REWARDED)
        {
            // Mark player as having entered
            Quest const* quest = sObjectMgr->GetQuestTemplate(NAXX40_ENTRANCE_FLAG);
            player->AddQuest(quest, nullptr);
            player->CompleteQuest(NAXX40_ENTRANCE_FLAG);
            player->RewardQuest(quest, 0, player, false, false);
            // Cast on player Naxxramas Entry Flag Trigger DND - Classic (spellID: 29296)
            player->CastSpell(player, 29296, true); // for visual effect only, possible crash if cast on login
        }
    }
};

void AddSC_custom_scripts_40()
{
    new NaxxPlayerScript();
    new naxx_exit_trigger();
    new naxx_northrend_entrance();
    new NaxxEntryFlag_AllMapScript();
}
