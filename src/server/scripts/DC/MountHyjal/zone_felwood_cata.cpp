/*
 * Copyright (C) 2016+ DarkChaos <www.azerothcore.org>, released under AGPL v3.
 *
 * Cataclysm-era Felwood content that lives on the downported continent (map 750).
 *
 * Map 750 is a coordinate-preserving copy of the Hyjal corner of Kalimdor, so it
 * also carries the Cata revamp of Felwood -- Whisperwind Grove, Wildheart Point
 * and Irontree Clearing. Those creatures were imported by
 * Custom/Custom feature SQLs/worlddb/HyjalCata/181_ and 183_ at the +3,700,000
 * offset; this file is the C++ half.
 *
 * Ported from CataTC src/server/scripts/Kalimdor/zone_felwood.cpp. The other
 * three scripts in that file (spell_swipe_honey, spell_beesbees,
 * spell_ruumbos_silly_dance) are deliberately NOT ported: they drive the Ruumbo
 * honey quests, whose NPCs (Honey Bunny 47308, Ferli 47558), item (Honey Glob
 * 62820) and quests (27989, 27995) were never downported, so the scripts would
 * be dead code. See the audit note in 186_.
 *
 * Also here: the map-750 copy of the stock Cenarion Beacon gossip
 * (npcs_riverbreeze_and_silversky in src/server/scripts/Kalimdor/zone_felwood.cpp),
 * so the stock script stays untouched. See npc_dc_riverbreeze_and_silversky below.
 *
 * And the protectors of the Irontree Woods, see npc_irontree_protector below, and
 * Feronas Sindweller's visions of Illidan, see npc_vision_of_illidan.
 */

#include "Chat.h"
#include "CreatureScript.h"
#include "DC/CrossSystem/QuestPhaseLayer.h"
#include "GameObject.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "Random.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "ScriptMgr.h"
#include "TemporarySummon.h"
#include "WorldSession.h"

#include <algorithm>
#include <cmath>
#include <list>
#include <map>
#include <utility>
#include <vector>

enum WhisperwindLasher
{
    EVENT_CHECK_OOC             = 1,

    // Both of these exist in the stock 3.3.5 Spell.dbc -- verified against
    // Custom/CSV DBC/Spell.csv, no overlay row needed.
    SPELL_INFECTED_WOUND        = 52225,
    SPELL_STAND                 = 37752,

    // +3,700,000 Kalimdor-clone band (181_ / 186_).
    NPC_WHISPERWIND_LASHER      = 3747747,
    NPC_CORRUPTED_LASHER        = 3748387,

    FACTION_HOSTILE             = 14,
    CHANCE_HOSTILE              = 30
};

// EventMap::ScheduleEvent takes Milliseconds on this core, not a raw uint32.
constexpr Milliseconds DESPAWN_CHECK_FIRST = Milliseconds(20000);
constexpr Milliseconds DESPAWN_CHECK_RETRY = Milliseconds(5000);
constexpr float WANDER_DISTANCE = 8.0f;

// Clicking a lasher coaxes it upright. Most of the grove is merely dormant, but
// roughly a third of it has taken the corruption and turns on the player.
struct npc_whisperwind_lasher : public ScriptedAI
{
    npc_whisperwind_lasher(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _events.Reset();
        _lasherClicked = false;
    }

    void OnSpellClick(Unit* clicker, bool& result) override
    {
        // result is false when every spellclick row was filtered out (conditions,
        // user type). Nothing was cast, so nothing should happen here either.
        if (!result || _lasherClicked)
        {
            return;
        }

        if (roll_chance_i(CHANCE_HOSTILE))
        {
            me->CastSpell(me, SPELL_INFECTED_WOUND, true);
            me->SetEntry(NPC_CORRUPTED_LASHER);
            me->SetFaction(FACTION_HOSTILE);
        }
        else
        {
            me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        }

        me->RemoveNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
        me->CastSpell(me, SPELL_STAND, true);
        me->GetMotionMaster()->MoveRandom(WANDER_DISTANCE);
        _events.ScheduleEvent(EVENT_CHECK_OOC, DESPAWN_CHECK_FIRST);
        _lasherClicked = true;

        if (Player* player = clicker->ToPlayer())
        {
            player->KilledMonsterCredit(NPC_WHISPERWIND_LASHER);
        }
    }

    void UpdateAI(uint32 diff) override
    {
        // Untouched lashers are scenery -- no combat, no timers, no melee.
        if (!_lasherClicked)
        {
            return;
        }

        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_CHECK_OOC:
                    // Never yank a lasher out from under a player mid-fight.
                    if (!me->IsInCombat())
                    {
                        me->DespawnOrUnsummon();
                    }
                    else
                    {
                        _events.ScheduleEvent(EVENT_CHECK_OOC, DESPAWN_CHECK_RETRY);
                    }
                    break;
                default:
                    break;
            }
        }

        DoMeleeAttackIfReady();
    }

private:
    EventMap _events;
    bool _lasherClicked = false;
};

// ---------------------------------------------------------------------------
// Arathandris Silversky / Maybess Riverbreeze -- Cleansing Felwood and the Salve quests
// ---------------------------------------------------------------------------
// The map-750 copies 3709528 / 3709529 offer the +100000 copies of the Felwood
// quests (104101 Cleansing Felwood and 104103-104112 for the Alliance, 104102 and
// 105882-105891 for the Horde). They used to run the stock script, which compares
// the creature entry with 9528 / 9529: on the copies it matched neither NPC and
// sent no window at all, so none of those quests could be taken.
enum DCRiverbreezeAndSilversky
{
    SPELL_CENARION_BEACON           = 15120,
    ITEM_CENARION_BEACON            = 11511,
    ACTION_CREATE_CENARION_BEACON   = GOSSIP_ACTION_INFO_DEF + 1,

    // +3,700,000 Kalimdor-clone band
    NPC_DC_ARATHANDRIS_SILVERSKY    = 3709528,
    NPC_DC_MAYBESS_RIVERBREEZE      = 3709529,

    // Cleansing Felwood on map 750 (stock 4101 / 4102 + 100000)
    QUEST_DC_CLEANSING_FELWOOD_A    = 104101,
    QUEST_DC_CLEANSING_FELWOOD_H    = 104102,

    // the stock menus and texts
    GOSSIP_MENU_SILVERSKY           = 2208,
    GOSSIP_MENU_RIVERBREEZE         = 21400,
    GOSSIP_OPTION_BEACON            = 0,

    TEXT_SILVERSKY_DONE             = 2848,
    TEXT_SILVERSKY_HORDE            = 2845,
    TEXT_SILVERSKY_NOT_DONE         = 2844,
    TEXT_RIVERBREEZE_DONE           = 2849,
    TEXT_RIVERBREEZE_ALLIANCE       = 2843,
    TEXT_RIVERBREEZE_NOT_DONE       = 2842
};

class npc_dc_riverbreeze_and_silversky : public CreatureScript
{
public:
    npc_dc_riverbreeze_and_silversky() : CreatureScript("npc_dc_riverbreeze_and_silversky") { }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        if (creature->IsQuestGiver())
            player->PrepareQuestMenu(creature->GetGUID());

        switch (creature->GetEntry())
        {
            case NPC_DC_ARATHANDRIS_SILVERSKY:
                SendBeaconMenu(player, creature, QUEST_DC_CLEANSING_FELWOOD_A, GOSSIP_MENU_SILVERSKY,
                    TEXT_SILVERSKY_DONE,
                    player->GetTeamId() == TEAM_HORDE ? TEXT_SILVERSKY_HORDE : TEXT_SILVERSKY_NOT_DONE);
                break;
            case NPC_DC_MAYBESS_RIVERBREEZE:
                SendBeaconMenu(player, creature, QUEST_DC_CLEANSING_FELWOOD_H, GOSSIP_MENU_RIVERBREEZE,
                    TEXT_RIVERBREEZE_DONE,
                    player->GetTeamId() == TEAM_ALLIANCE ? TEXT_RIVERBREEZE_ALLIANCE : TEXT_RIVERBREEZE_NOT_DONE);
                break;
            default:
                // Assigned to some other creature: still open its quest list rather than nothing.
                SendGossipMenuFor(player, player->GetGossipTextId(creature), creature->GetGUID());
                break;
        }

        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
    {
        ClearGossipMenuFor(player);

        if (action == ACTION_CREATE_CENARION_BEACON)
        {
            CloseGossipMenuFor(player);
            creature->CastSpell(player, SPELL_CENARION_BEACON, false);
        }

        return true;
    }

private:
    // Whoever finished this NPC's Cleansing Felwood can get a lost Cenarion Beacon back; the Salve quests need it.
    static void SendBeaconMenu(Player* player, Creature* creature, uint32 questId, uint32 menuId, uint32 doneText,
        uint32 otherText)
    {
        if (!player->GetQuestRewardStatus(questId))
        {
            SendGossipMenuFor(player, otherText, creature->GetGUID());
            return;
        }

        if (!player->HasItemCount(ITEM_CENARION_BEACON, 1, true))
            AddGossipItemFor(player, menuId, GOSSIP_OPTION_BEACON, GOSSIP_SENDER_MAIN, ACTION_CREATE_CENARION_BEACON);

        SendGossipMenuFor(player, doneText, creature->GetGUID());
    }
};

enum IrontreeProtectors
{
    QUEST_SEEKING_SOIL                  = 28220,
    QUEST_SINGIN_IN_THE_SUN             = 28222,
    QUEST_REJOINING_THE_FOREST          = 28228,

    NPC_SEEDLING_PROTECTOR              = 3748032,
    NPC_SAPLING_PROTECTOR               = 3748042,
    NPC_FLOURISHING_PROTECTOR           = 3748044,
    NPC_IRONTREE_SOIL_CREDIT            = 3748164,
    NPC_SUNBEAM_CREDIT                  = 3748200,

    GO_RICH_IRONTREE_SOIL               = 3906963,
    GO_SHAFT_OF_SUNLIGHT                = 3907063,

    EVENT_FOLLOWER_CHECK                = 1,
    EVENT_FOLLOWER_AT_SPOT              = 2,
    EVENT_FOLLOWER_RETURN               = 3,
    EVENT_FOLLOWER_FAREWELL             = 4,

    SAY_THIS_IS_THE_SPOT                = 0,
    SAY_FAREWELL                        = 1
};

// The hill in the middle of the Irontree Woods, where the full-grown protector takes root
Position const IrontreeHill = { 6220.98f, -1152.32f, 383.26f, 1.18682f };

constexpr float PROTECTOR_LEASH = 40.0f;        // farther than this, and it is put back beside the player
constexpr float PROTECTOR_SPOT_RANGE = 8.0f;    // how close it has to be led to a spot
constexpr float PROTECTOR_HILL_RANGE = 8.0f;

// 3748032 Seedling, 3748042 Sapling and 3748044 Flourishing Protector.
//
// In the Cataclysm game one protector follows the player through all seven quests. Here each of them stands in the
// Irontree Woods and gives and takes its quests, and only the three quests that lead a protector somewhere get a
// follower: the standing one sends out a second one that nobody but its player sees. It goes when the goal is
// reached, the quest is dropped or the player leaves Felwood. A lost one comes back by talking to the standing one.
//
// Bots get no follower. They get the soil and the sunlight at the map markers (Playerbots.DCLevelAreas.
// PointCreditQuests) and the way to the hill at once.
struct npc_irontree_protector : public ScriptedAI
{
    npc_irontree_protector(Creature* creature) : ScriptedAI(creature), _quest(GetQuestToLead(creature->GetEntry())) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void AttackStart(Unit* /*who*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }

    void sQuestAccept(Player* player, Quest const* quest) override
    {
        if (quest->GetQuestId() == _quest)
            SendFollower(player);
    }

    void sGossipHello(Player* player) override
    {
        if (player->GetQuestStatus(_quest) == QUEST_STATUS_INCOMPLETE)
            SendFollower(player);
    }

    void IsSummonedBy(WorldObject* summoner) override
    {
        Player* player = summoner->ToPlayer();
        if (!player)
            return;

        _playerGUID = player->GetGUID();
        me->ReplaceAllNpcFlags(UNIT_NPC_FLAG_NONE);
        me->SetImmuneToAll(true);
        Follow(player);
        _events.ScheduleEvent(EVENT_FOLLOWER_CHECK, 1s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!_playerGUID)
            return;

        _events.Update(diff);

        while (uint32 const eventId = _events.ExecuteEvent())
        {
            Player* player = ObjectAccessor::GetPlayer(*me, _playerGUID);
            if (!player)
            {
                me->DespawnOrUnsummon();
                return;
            }

            switch (eventId)
            {
                case EVENT_FOLLOWER_CHECK:
                    if (!CheckPlayer(player))
                        return;
                    break;
                case EVENT_FOLLOWER_AT_SPOT:
                    player->KilledMonsterCredit(_quest == QUEST_SEEKING_SOIL ? NPC_IRONTREE_SOIL_CREDIT
                        : NPC_SUNBEAM_CREDIT);
                    _events.ScheduleEvent(EVENT_FOLLOWER_RETURN, 2s);
                    break;
                case EVENT_FOLLOWER_RETURN:
                    Follow(player);
                    _events.ScheduleEvent(EVENT_FOLLOWER_CHECK, 1s);
                    break;
                case EVENT_FOLLOWER_FAREWELL:
                    // The rooted protector (3748241) shows up with the finished quest, in this one's place
                    Talk(SAY_FAREWELL, player);
                    player->AreaExploredOrEventHappens(_quest);
                    DarkChaos::QuestPhase::Refresh(player);
                    me->DespawnOrUnsummon(1s);
                    return;
                default:
                    break;
            }
        }
    }

private:
    static uint32 GetQuestToLead(uint32 entry)
    {
        switch (entry)
        {
            case NPC_SEEDLING_PROTECTOR:
                return QUEST_SEEKING_SOIL;
            case NPC_SAPLING_PROTECTOR:
                return QUEST_SINGIN_IN_THE_SUN;
            case NPC_FLOURISHING_PROTECTOR:
                return QUEST_REJOINING_THE_FOREST;
            default:
                return 0;
        }
    }

    void SendFollower(Player* player)
    {
        if (player->GetSession()->IsBot())
        {
            if (_quest == QUEST_REJOINING_THE_FOREST)
                player->AreaExploredOrEventHappens(_quest);
            return;
        }

        // Still on its way with the player: it comes back by itself
        ObjectGuid& follower = _followers[player->GetGUID()];
        if (ObjectAccessor::GetCreature(*me, follower))
            return;

        if (TempSummon* summon = player->SummonCreature(me->GetEntry(), me->GetPosition(), TEMPSUMMON_MANUAL_DESPAWN, 0,
            0, nullptr, true))
            follower = summon->GetGUID();
    }

    void Follow(Player* player)
    {
        me->SetSpeed(UnitMoveType::MOVE_RUN, std::max(1.2f, player->GetSpeedRate(MOVE_RUN)));
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MoveFollow(player, PET_FOLLOW_DIST, me->GetFollowAngle());
    }

    // False when the follower leaves. While it is busy at a spot, its return schedules the next check.
    bool CheckPlayer(Player* player)
    {
        if (player->GetQuestStatus(_quest) != QUEST_STATUS_INCOMPLETE || player->GetZoneId() != me->GetZoneId())
        {
            me->DespawnOrUnsummon(2s);
            return false;
        }

        if (!me->IsWithinDistInMap(player, PROTECTOR_LEASH))
        {
            if (player->IsAlive() && !player->IsFlying() && !player->IsInFlight())
            {
                me->NearTeleportTo(player->GetPositionX(), player->GetPositionY(), player->GetPositionZ(),
                    player->GetOrientation());
                Follow(player);
            }
        }
        else if (_quest == QUEST_REJOINING_THE_FOREST)
        {
            if (me->IsWithinDist3d(&IrontreeHill, PROTECTOR_HILL_RANGE))
            {
                me->GetMotionMaster()->Clear();
                me->GetMotionMaster()->MovePoint(0, IrontreeHill);
                Talk(SAY_THIS_IS_THE_SPOT, player);
                _events.ScheduleEvent(EVENT_FOLLOWER_FAREWELL, 4s);
                return true;
            }
        }
        else if (GoToSpot())
            return true;

        _events.ScheduleEvent(EVENT_FOLLOWER_CHECK, 1s);
        return true;
    }

    // Each spot counts once for each player; it stays for the others.
    bool GoToSpot()
    {
        std::list<GameObject*> spots;
        me->GetGameObjectListWithEntryInGrid(spots, _quest == QUEST_SEEKING_SOIL ? GO_RICH_IRONTREE_SOIL
            : GO_SHAFT_OF_SUNLIGHT, PROTECTOR_SPOT_RANGE);

        for (GameObject* spot : spots)
        {
            if (!spot->isSpawned() || !_usedSpots.insert(spot->GetGUID()).second)
                continue;

            me->GetMotionMaster()->Clear();
            me->GetMotionMaster()->MovePoint(0, spot->GetPosition());
            _events.ScheduleEvent(EVENT_FOLLOWER_AT_SPOT, 2s);
            return true;
        }

        return false;
    }

    uint32 const _quest;
    EventMap _events;

    // Standing protector: the follower it sent to each player
    std::map<ObjectGuid, ObjectGuid> _followers;

    // Follower
    ObjectGuid _playerGUID;
    GuidSet _usedSpots;
};

enum VisionsOfIllidan
{
    QUEST_DESTINY_OF_FLAME_AND_SORROW   = 28218,
    QUEST_THE_SKULL_OF_GULDAN           = 28256,
    QUEST_THE_FALL_OF_TICHONDRIUS       = 28257,

    NPC_VISION_ARTHAS                   = 3747733,
    NPC_VISION_ILLIDAN                  = 3747735,
    NPC_VISION_DOOMGUARD                = 3747795,
    NPC_VISION_FELHOUND                 = 3747800,
    NPC_VISION_INFERNAL                 = 3747802,
    NPC_VISION_ILLIDAN_DEMON            = 3747819,
    NPC_VISION_TICHONDRIUS              = 3747917,
    NPC_VISION_MALFURION                = 3748134,
    NPC_VISION_TYRANDE                  = 3748135,
    GO_VISION_SKULL_OF_GULDAN           = 3947812,

    DISPLAY_ILLIDAN_DEMON               = 21135,

    SPELL_VISION_MOCKING_BLOW           = 21008,    // Illidan
    SPELL_VISION_CLEAVE                 = 85625,
    SPELL_VISION_DEATH_COIL             = 79903,    // Arthas
    SPELL_VISION_MIND_BLAST             = 13860,    // Tichondrius

    DATA_VISION_QUEST                   = 1,

    EVENT_VISION_STEP                   = 1,
    EVENT_VISION_WATCH                  = 2,
    EVENT_VISION_TIME_UP                = 3,
    EVENT_VISION_SPELL_1                = 4,
    EVENT_VISION_SPELL_2                = 5
};

constexpr float VISION_RANGE = 60.0f;           // whoever goes farther away has left the vision
constexpr int32 VISION_HEALTH_FLOOR_PCT = 20;   // Illidan and Arthas do not fall below this

// Where Illidan stands: before Arthas in the first vision, facing the skull (and Tichondrius) in the others
Position const VisionIllidanPos = { 6435.91f, -946.681f, 423.232f, 3.08923f };
Position const VisionIllidanSkullPos = { 6435.84f, -947.493f, 423.232f, 0.994838f };
Position const VisionSkullPos = { 6445.14f, -934.521f, 423.232f, 4.04916f };
Position const VisionBeforeSkullPos = { 6443.97f, -936.15f, 423.232f, 0.947f };

struct VisionActor
{
    uint32 entry;
    Position pos;
};

VisionActor const VisionActors[] =
{
    { NPC_VISION_ARTHAS,        { 6444.12f, -946.594f, 423.232f, 3.15905f  } },
    { NPC_VISION_TICHONDRIUS,   { 6441.37f, -938.175f, 423.232f, 4.11898f  } },
    { NPC_VISION_MALFURION,     { 6427.09f, -955.266f, 423.232f, 0.837758f } },
    { NPC_VISION_TYRANDE,       { 6431.17f, -958.717f, 423.232f, 0.907571f } },
    { NPC_VISION_FELHOUND,      { 6451.60f, -944.399f, 423.175f, 3.2927f   } },
    { NPC_VISION_FELHOUND,      { 6436.00f, -931.703f, 423.225f, 4.75412f  } },
    { NPC_VISION_FELHOUND,      { 6444.08f, -937.203f, 423.175f, 4.02993f  } },
    { NPC_VISION_INFERNAL,      { 6441.52f, -932.726f, 423.175f, 4.37452f  } },
    { NPC_VISION_INFERNAL,      { 6448.97f, -937.853f, 423.175f, 3.74957f  } },
    { NPC_VISION_DOOMGUARD,     { 6451.44f, -936.812f, 423.175f, 3.72063f  } },
    { NPC_VISION_DOOMGUARD,     { 6439.44f, -930.189f, 423.225f, 4.54687f  } }
};

enum class VisionAction : uint8
{
    Say,            // the actor (0 = Illidan) says its line
    Enter,          // the actor appears
    Fight,          // Illidan fights the actor; the next step comes after the fight
    GoToSkull,
    TakeSkull,
    Complete,
    End
};

struct VisionStep
{
    VisionAction action;
    uint32 actor;
    uint8 line;
    Seconds next;
};

VisionStep const VisionOfArthas[] =
{
    { VisionAction::Enter,      NPC_VISION_ARTHAS,      0, 2s  },
    { VisionAction::Say,        0,                      0, 9s  },
    { VisionAction::Say,        NPC_VISION_ARTHAS,      0, 5s  },
    { VisionAction::Say,        0,                      1, 5s  },
    { VisionAction::Say,        NPC_VISION_ARTHAS,      1, 4s  },
    { VisionAction::Fight,      NPC_VISION_ARTHAS,      0, 0s  },
    { VisionAction::Say,        0,                      2, 5s  },
    { VisionAction::Say,        NPC_VISION_ARTHAS,      2, 11s },
    { VisionAction::Say,        0,                      3, 5s  },
    { VisionAction::Say,        NPC_VISION_ARTHAS,      3, 7s  },
    { VisionAction::Complete,   0,                      0, 4s  },
    { VisionAction::End,        0,                      0, 0s  }
};

VisionStep const VisionOfTheSkull[] =
{
    { VisionAction::Enter,      GO_VISION_SKULL_OF_GULDAN, 0, 2s },
    { VisionAction::Say,        0,                      4, 6s  },
    { VisionAction::Fight,      NPC_VISION_FELHOUND,    0, 0s  },
    { VisionAction::Fight,      NPC_VISION_INFERNAL,    0, 0s  },
    { VisionAction::Fight,      NPC_VISION_DOOMGUARD,   0, 0s  },
    { VisionAction::GoToSkull,  0,                      0, 5s  },
    { VisionAction::Say,        0,                      5, 9s  },
    { VisionAction::Say,        0,                      6, 4s  },
    { VisionAction::TakeSkull,  0,                      0, 2s  },
    { VisionAction::Say,        0,                      7, 2s  },
    { VisionAction::Complete,   0,                      0, 4s  },
    { VisionAction::End,        0,                      0, 0s  }
};

VisionStep const VisionOfTichondrius[] =
{
    { VisionAction::Enter,      NPC_VISION_TICHONDRIUS, 0, 2s  },
    { VisionAction::Say,        NPC_VISION_TICHONDRIUS, 0, 4s  },
    { VisionAction::Say,        0,                      0, 4s  },
    { VisionAction::Fight,      NPC_VISION_TICHONDRIUS, 0, 0s  },
    { VisionAction::Enter,      NPC_VISION_MALFURION,   0, 0s  },
    { VisionAction::Enter,      NPC_VISION_TYRANDE,     0, 2s  },
    { VisionAction::Say,        NPC_VISION_MALFURION,   0, 5s  },
    { VisionAction::Say,        0,                      1, 5s  },
    { VisionAction::Say,        NPC_VISION_TYRANDE,     0, 4s  },
    { VisionAction::Say,        0,                      2, 6s  },
    { VisionAction::Say,        NPC_VISION_MALFURION,   1, 8s  },
    { VisionAction::Say,        0,                      3, 3s  },
    { VisionAction::Complete,   0,                      0, 0s  },
    { VisionAction::GoToSkull,  0,                      0, 4s  },
    { VisionAction::End,        0,                      0, 0s  }
};

// 3747733 Arthas, 3747917 Tichondrius and the demons at the skull. Illidan summons and directs them; they only fight.
struct npc_vision_of_illidan_foe : public ScriptedAI
{
    npc_vision_of_illidan_foe(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void MoveInLineOfSight(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }   // Illidan makes them fight on

    void JustEngagedWith(Unit* /*who*/) override
    {
        _events.RescheduleEvent(EVENT_VISION_SPELL_1, 5s);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/) override
    {
        if (me->GetEntry() == NPC_VISION_ARTHAS)
            StopAtHealthFloor(me, damage);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _events.Update(diff);

        if (_events.ExecuteEvent() == EVENT_VISION_SPELL_1)
        {
            if (me->GetEntry() == NPC_VISION_ARTHAS)
                DoCastVictim(SPELL_VISION_DEATH_COIL);
            else if (me->GetEntry() == NPC_VISION_TICHONDRIUS)
                DoCastVictim(SPELL_VISION_MIND_BLAST);
            _events.ScheduleEvent(EVENT_VISION_SPELL_1, 10s);
        }

        DoMeleeAttackIfReady();
    }

    static void StopAtHealthFloor(Creature* creature, uint32& damage)
    {
        uint32 const floor = creature->CountPctFromMaxHealth(VISION_HEALTH_FLOOR_PCT);
        damage = creature->GetHealth() > floor ? std::min(damage, creature->GetHealth() - floor) : 0;
    }

private:
    EventMap _events;
};

// 3747735 Illidan Stormrage and 3747819, his form after the skull: he directs the vision.
//
// The lines and their order, who stands where, the waves of demons and most of the times come from the script in
// SkyFire_548 (GPL v2). Different here: a vision cannot fail. Illidan does not fall, and each fight has a time
// limit, so it ends whatever the strength of both sides. Players may help. Everybody sees the vision, and all who
// hold its quest and stay to the end get the credit; whoever leaves can see it again by talking to Feronas Sindweller.
struct npc_vision_of_illidan : public ScriptedAI
{
    npc_vision_of_illidan(Creature* creature) : ScriptedAI(creature), _summons(creature) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void MoveInLineOfSight(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    // A player who watches: the first one starts the vision
    void SetGUID(ObjectGuid const& guid, int32 questId) override
    {
        _viewers.insert(guid);

        if (_step)
            return;

        _quest = questId;
        switch (_quest)
        {
            case QUEST_DESTINY_OF_FLAME_AND_SORROW:
                _step = VisionOfArthas;
                break;
            case QUEST_THE_SKULL_OF_GULDAN:
                _step = VisionOfTheSkull;
                break;
            case QUEST_THE_FALL_OF_TICHONDRIUS:
                _step = VisionOfTichondrius;
                break;
            default:
                End();
                return;
        }

        _events.ScheduleEvent(EVENT_VISION_STEP, 1ms);
        _events.ScheduleEvent(EVENT_VISION_WATCH, 1s);
    }

    uint32 GetData(uint32 id) const override
    {
        return id == DATA_VISION_QUEST && !_over ? _quest : 0;
    }

    void JustSummoned(Creature* summon) override
    {
        _summons.Summon(summon);
    }

    void SummonedCreatureDespawn(Creature* summon) override
    {
        _summons.Despawn(summon);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/) override
    {
        npc_vision_of_illidan_foe::StopAtHealthFloor(me, damage);
    }

    void UpdateAI(uint32 diff) override
    {
        if (_over)
            return;

        _events.Update(diff);

        while (uint32 const eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_VISION_STEP:
                    DoStep(*_step++);
                    break;
                case EVENT_VISION_WATCH:
                    _events.ScheduleEvent(EVENT_VISION_WATCH, 1s);
                    Watch();
                    break;
                case EVENT_VISION_TIME_UP:
                    EndFight();
                    break;
                case EVENT_VISION_SPELL_1:
                    DoCastVictim(SPELL_VISION_MOCKING_BLOW);
                    _events.ScheduleEvent(EVENT_VISION_SPELL_1, 12s);
                    break;
                case EVENT_VISION_SPELL_2:
                    DoCastVictim(SPELL_VISION_CLEAVE);
                    _events.ScheduleEvent(EVENT_VISION_SPELL_2, 8s);
                    break;
                default:
                    break;
            }

            if (_over)
                return;
        }

        if (_foe && UpdateVictim())
            DoMeleeAttackIfReady();
    }

private:
    void DoStep(VisionStep const& step)
    {
        switch (step.action)
        {
            case VisionAction::Say:
                Say(step.actor, step.line);
                break;
            case VisionAction::Enter:
                Enter(step.actor);
                break;
            case VisionAction::Fight:
                StartFight(step.actor);
                return;
            case VisionAction::GoToSkull:
                me->GetMotionMaster()->MovePoint(0, VisionBeforeSkullPos);
                break;
            case VisionAction::TakeSkull:
                me->SetDisplayId(DISPLAY_ILLIDAN_DEMON, 1.0f);
                me->HandleEmoteCommand(EMOTE_ONESHOT_ROAR);
                me->RemoveGameObject(ObjectAccessor::GetGameObject(*me, _skullGUID), true);
                break;
            case VisionAction::Complete:
                for (ObjectGuid const& guid : _viewers)
                    if (Player* player = ObjectAccessor::GetPlayer(*me, guid))
                        player->AreaExploredOrEventHappens(_quest);
                break;
            case VisionAction::End:
                End();
                return;
        }

        _events.ScheduleEvent(EVENT_VISION_STEP, step.next);
    }

    std::vector<Creature*> GetActors(uint32 entry) const
    {
        std::vector<Creature*> actors;
        for (ObjectGuid const& guid : _summons)
            if (Creature* actor = ObjectAccessor::GetCreature(*me, guid))
                if (actor->GetEntry() == entry && actor->IsAlive())
                    actors.push_back(actor);

        return actors;
    }

    void Say(uint32 entry, uint8 line)
    {
        if (!entry)
        {
            Talk(line);
            return;
        }

        for (Creature* actor : GetActors(entry))
        {
            me->SetFacingToObject(actor);
            actor->AI()->Talk(line);
        }
    }

    void Enter(uint32 entry)
    {
        if (entry == GO_VISION_SKULL_OF_GULDAN)
        {
            Position const& pos = VisionSkullPos;
            float const half = pos.GetOrientation() / 2.0f;
            if (GameObject* skull = me->SummonGameObject(entry, pos.GetPositionX(), pos.GetPositionY(),
                pos.GetPositionZ(), pos.GetOrientation(), 0.0f, 0.0f, std::sin(half), std::cos(half), 0))
                _skullGUID = skull->GetGUID();
            return;
        }

        for (VisionActor const& actor : VisionActors)
            if (actor.entry == entry)
                me->SummonCreature(entry, actor.pos, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5 * IN_MILLISECONDS);
    }

    void StartFight(uint32 entry)
    {
        if (GetActors(entry).empty())
            Enter(entry);

        _foe = entry;
        me->SetImmuneToAll(false);
        me->SetReactState(REACT_AGGRESSIVE);

        for (Creature* foe : GetActors(entry))
        {
            foe->SetImmuneToAll(false);
            foe->SetReactState(REACT_AGGRESSIVE);
        }

        KeepFighting();
        _events.ScheduleEvent(EVENT_VISION_SPELL_1, 5s);
        if (me->GetEntry() == NPC_VISION_ILLIDAN)
            _events.ScheduleEvent(EVENT_VISION_SPELL_2, 3s);
        _events.ScheduleEvent(EVENT_VISION_TIME_UP, 30s);
    }

    // False when no foe is left
    bool KeepFighting()
    {
        std::vector<Creature*> const foes = GetActors(_foe);
        for (Creature* foe : foes)
        {
            if (!foe->GetVictim())
                foe->AI()->AttackStart(me);

            if (!me->GetVictim())
                AttackStart(foe);
        }

        return !foes.empty();
    }

    // Arthas gives up, all others fall
    void EndFight()
    {
        uint32 const entry = std::exchange(_foe, 0);
        _events.CancelEvent(EVENT_VISION_TIME_UP);
        _events.CancelEvent(EVENT_VISION_SPELL_1);
        _events.CancelEvent(EVENT_VISION_SPELL_2);

        for (Creature* foe : GetActors(entry))
        {
            if (entry == NPC_VISION_ARTHAS)
            {
                StandDown(foe);
                foe->SetFacingToObject(me);
            }
            else
                Unit::Kill(me, foe);
        }

        StandDown(me);
        me->SetFullHealth();
        _events.ScheduleEvent(EVENT_VISION_STEP, 3s);
    }

    static void StandDown(Creature* creature)
    {
        creature->SetReactState(REACT_PASSIVE);
        creature->CombatStop(true);
        creature->SetImmuneToAll(true);
        creature->GetMotionMaster()->Clear();
        creature->GetMotionMaster()->MoveIdle();
    }

    bool HasArthasGivenUp() const
    {
        return _foe == NPC_VISION_ARTHAS && GetActors(_foe).front()->GetHealthPct() <= VISION_HEALTH_FLOOR_PCT + 1.0f;
    }

    void Watch()
    {
        for (auto itr = _viewers.begin(); itr != _viewers.end();)
        {
            Player* player = ObjectAccessor::GetPlayer(*me, *itr);
            if (player && player->IsWithinDist3d(&VisionIllidanPos, VISION_RANGE)
                && player->GetQuestStatus(_quest) != QUEST_STATUS_NONE)
            {
                ++itr;
                continue;
            }

            if (player && player->GetQuestStatus(_quest) == QUEST_STATUS_INCOMPLETE)
                ChatHandler(player->GetSession()).SendNotification(
                    "The vision fades. Speak to Feronas Sindweller to see it again.");
            itr = _viewers.erase(itr);
        }

        if (_viewers.empty())
        {
            End();
            return;
        }

        if (!_foe)
            return;

        if (!KeepFighting() || HasArthasGivenUp())
            EndFight();
    }

    void End()
    {
        _over = true;
        _summons.DespawnAll();
        me->DespawnOrUnsummon();
    }

    EventMap _events;
    SummonList _summons;
    GuidSet _viewers;
    ObjectGuid _skullGUID;
    VisionStep const* _step = nullptr;
    uint32 _quest = 0;
    uint32 _foe = 0;
    bool _over = false;
};

// 3747923 Feronas Sindweller: shows the three visions of Illidan. The SmartAI (the fight of another quest) stays in
// place beside this script.
// Bots do not watch: they get the credit at once.
class npc_feronas_sindweller_visions : public CreatureScript
{
public:
    npc_feronas_sindweller_visions() : CreatureScript("npc_feronas_sindweller_visions") { }

    bool OnQuestAccept(Player* player, Creature* creature, Quest const* quest) override
    {
        ShowVision(player, creature, quest->GetQuestId());
        return false;
    }

    // Talking to him again brings back a vision that was cut short
    bool OnGossipHello(Player* player, Creature* creature) override
    {
        for (uint32 const questId : { QUEST_DESTINY_OF_FLAME_AND_SORROW, QUEST_THE_SKULL_OF_GULDAN,
            QUEST_THE_FALL_OF_TICHONDRIUS })
            ShowVision(player, creature, questId);

        return false;
    }

private:
    static void ShowVision(Player* player, Creature* feronas, uint32 questId)
    {
        if (questId != QUEST_DESTINY_OF_FLAME_AND_SORROW && questId != QUEST_THE_SKULL_OF_GULDAN
            && questId != QUEST_THE_FALL_OF_TICHONDRIUS)
            return;

        if (player->GetQuestStatus(questId) != QUEST_STATUS_INCOMPLETE)
            return;

        if (player->GetSession()->IsBot())
        {
            player->AreaExploredOrEventHappens(questId);
            return;
        }

        uint32 const entry = questId == QUEST_THE_FALL_OF_TICHONDRIUS ? NPC_VISION_ILLIDAN_DEMON : NPC_VISION_ILLIDAN;

        std::list<Creature*> illidans;
        feronas->GetCreatureListWithEntryInGrid(illidans, entry, VISION_RANGE);
        for (Creature* illidan : illidans)
        {
            if (illidan->AI()->GetData(DATA_VISION_QUEST) != questId)
                continue;

            illidan->AI()->SetGUID(player->GetGUID(), questId);
            return;
        }

        Position const& pos = questId == QUEST_DESTINY_OF_FLAME_AND_SORROW ? VisionIllidanPos : VisionIllidanSkullPos;
        if (Creature* illidan = feronas->SummonCreature(entry, pos, TEMPSUMMON_TIMED_DESPAWN,
            10 * MINUTE * IN_MILLISECONDS))
            illidan->AI()->SetGUID(player->GetGUID(), questId);
    }
};

void AddSC_dc_felwood_cata()
{
    RegisterCreatureAI(npc_whisperwind_lasher);
    RegisterCreatureAI(npc_irontree_protector);
    RegisterCreatureAI(npc_vision_of_illidan);
    RegisterCreatureAI(npc_vision_of_illidan_foe);
    new npc_dc_riverbreeze_and_silversky();
    new npc_feronas_sindweller_visions();
}
