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
 * Kun-Lai Summit (map 870, zone 5841) quest scripts.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8 (src/server/scripts/Pandaria/zone_kun_lai_summit.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md. The ScriptNames are LoA's.
 *
 *   npc_waterspeaker_gorai              60973                30480 The Ritual
 *   npc_lorewalker_cho_bashon           60795                30829 The Tongue of Ba-Shon
 *   npc_xuen_celestial_experience       64528                31394 (Alliance) / 31395 (Horde) A Celestial Experience
 *   celestial_experience_sha            64656 64684 64744    31394, 31395
 *
 * The zone's other quests, its rares and its trash creatures work by SmartAI. Not ported: the Sha of Anger, the monk
 * quests and the dailies.
 *
 * Common to the three quest scripts: LoA put the player into phase 2 with summoned copies of the NPCs. Here the
 * permanent NPCs play their part and everybody nearby sees it, so a group can do it together and nobody can be left
 * behind in a phase. Every scene ends by itself when its fight is lost or its player is gone; the player keeps the
 * credits and can start again at once.
 *
 * Where this differs from LoA, a "DC:" comment says what and why.
 */

#include "CellImpl.h"
#include "CreatureScript.h"
#include "GridNotifiers.h"
#include "GridNotifiersImpl.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "TemporarySummon.h"
#include "pandaria_script_helpers.h"
#include <algorithm>
#include <cmath>
#include <initializer_list>
#include <list>
#include <unordered_map>

namespace DCPandaria
{
static std::list<Player*> GetPlayersInRange(WorldObject* source, float range)
{
    std::list<Player*> players;
    Acore::AnyPlayerInObjectRangeCheck checker(source, range);
    Acore::PlayerListSearcher<Acore::AnyPlayerInObjectRangeCheck> searcher(source, players, checker);
    Cell::VisitObjects(source, searcher, range);
    return players;
}

static bool IsOnQuest(Player* player, uint32 questId)
{
    return player->GetQuestStatus(questId) == QUEST_STATUS_INCOMPLETE;
}

// Credit for an objective the player still lacks; the core's own kill credit may have come first.
static void GiveMissingCredit(Player* player, uint32 questId, uint32 entry)
{
    if (IsOnQuest(player, questId) && !player->GetReqKillOrCastCurrentCount(questId, entry))
        player->KilledMonsterCredit(entry);
}

// How long a summoned enemy stays when nobody fights it, and how long it is still seen once its scene is over.
uint32 const KUN_LAI_ENEMY_IDLE_TIME        = 30000;
Milliseconds const KUN_LAI_ENEMY_LEAVE_TIME = 1s;

enum KunLaiRitualData
{
    QUEST_THE_RITUAL                        = 30480,
    NPC_WATERSPEAKER_GORAI                  = 60973,
    NPC_SWORDMISTRESS_MEI                   = 59273,
    NPC_EXPLOSIVE_HATRED                    = 61530,
    NPC_JINYU_CORPSES_CLEANSED_CREDIT       = 61654,
    GOSSIP_MENU_GORAI                       = 13783,
    GOSSIP_OPTION_BEGIN_THE_RITUAL          = 0,
    SAY_GORAI_NEVER_PERFORMED               = 0,
    SAY_GORAI_PASSED_DOWN                   = 1,
    SAY_GORAI_LET_US_SEE                    = 2,
    SAY_GORAI_IT_WORKED                     = 3,
    SAY_GORAI_WHAT_IS_HAPPENING             = 4,
    SAY_GORAI_WHAT_IS_THAT                  = 5,
    SAY_GORAI_A_BEAST_EMERGED               = 6,
    SAY_GORAI_NOW_KNOW                      = 7,
    SAY_MEI_CALMER                          = 0,
    SAY_MEI_FELT_A_PRESENCE                 = 1
};

enum KunLaiRitualEvents
{
    EVENT_RITUAL_PASSED_DOWN                = 1,
    EVENT_RITUAL_CLEANSE,
    EVENT_RITUAL_CLEANSED,
    EVENT_RITUAL_MEI_AFFECTED,
    EVENT_RITUAL_BEAST,
    EVENT_RITUAL_BEAST_EMERGED,
    EVENT_RITUAL_MEI_REMEMBERS,
    EVENT_RITUAL_NOW_KNOW,
    EVENT_RITUAL_END
};

enum class KunLaiRitualState : uint8
{
    Idle,
    Ritual,     // from the click to the beast's death
    Closing     // the lines afterwards; a new ritual may start
};

Position const EXPLOSIVE_HATRED_POSITION    = { 1921.28f, 167.02f, 477.382f, 4.82f };
float const RITUAL_RANGE                    = 40.0f;
float const RITUAL_CREDIT_RANGE             = 60.0f;

// 60973 Waterspeaker Gorai - 30480 The Ritual (60973, 61654, 61530). He performs the ritual on Swordmistress Mei
// (59273); it cleanses the bodies around them and draws the Explosive Hatred out of her.
// DC: LoA took his gossip and quest flags away for the whole scene and gave the credits to the player who had started
// it. He keeps them, as he serves four other quests, and everybody who asks during the ritual takes part in it.
// DC: the staff, pool and cleansing visuals (119729, 119542, 120138) are not in our Spell.dbc.
struct npc_waterspeaker_gorai : public ScriptedAI
{
    npc_waterspeaker_gorai(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        EndRitual();
    }

    void sGossipSelect(Player* player, uint32 menuId, uint32 gossipListId) override
    {
        if (menuId != GOSSIP_MENU_GORAI || gossipListId != GOSSIP_OPTION_BEGIN_THE_RITUAL)
            return;

        CloseGossipMenuFor(player);
        if (!IsOnQuest(player, QUEST_THE_RITUAL))
            return;

        if (_state == KunLaiRitualState::Closing)
            EndRitual();

        _participants.insert(player->GetGUID());
        GiveMissingCredit(player, QUEST_THE_RITUAL, NPC_WATERSPEAKER_GORAI);

        if (_state == KunLaiRitualState::Ritual)
            return;

        _state = KunLaiRitualState::Ritual;
        SayIfText(me, SAY_GORAI_NEVER_PERFORMED, player);
        events.ScheduleEvent(EVENT_RITUAL_PASSED_DOWN, 5s);
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        if (summon->GetGUID() != _beastGuid)
            return;

        _beastGuid.Clear();
        for (Player* player : GetPlayersInRange(me, RITUAL_CREDIT_RANGE))
            GiveCredits(player);

        // A participant who died in the fight has earned it as well.
        for (ObjectGuid const& guid : _participants)
            if (Player* player = ObjectAccessor::GetPlayer(*me, guid))
                if (me->IsWithinDistInMap(player, RITUAL_CREDIT_RANGE))
                    GiveCredits(player);

        _state = KunLaiRitualState::Closing;
        if (Creature* mei = SetMeiKneeling(false))
            SayIfText(mei, SAY_MEI_CALMER);

        events.Reset();
        events.ScheduleEvent(EVENT_RITUAL_BEAST_EMERGED, 5s);
    }

    void SummonedCreatureEvade(Creature* summon) override
    {
        if (summon->GetGUID() == _beastGuid)
            EndRitual();
    }

    void SummonedCreatureDespawn(Creature* summon) override
    {
        if (summon->GetGUID() != _beastGuid)
            return;

        _beastGuid.Clear();
        EndRitual();
    }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);

        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_RITUAL_PASSED_DOWN:
                    SayIfText(me, SAY_GORAI_PASSED_DOWN);
                    events.ScheduleEvent(EVENT_RITUAL_CLEANSE, 6s);
                    break;
                case EVENT_RITUAL_CLEANSE:
                    SayIfText(me, SAY_GORAI_LET_US_SEE);
                    me->SetEmoteState(EMOTE_STATE_SPELL_CHANNEL_OMNI);
                    events.ScheduleEvent(EVENT_RITUAL_CLEANSED, 5s);
                    break;
                case EVENT_RITUAL_CLEANSED:
                    me->ClearEmoteState();
                    if (!GetFighter())
                    {
                        EndRitual();
                        break;
                    }

                    SayIfText(me, SAY_GORAI_IT_WORKED);
                    for (ObjectGuid const& guid : _participants)
                        if (Player* player = ObjectAccessor::GetPlayer(*me, guid))
                            if (me->IsWithinDistInMap(player, RITUAL_CREDIT_RANGE))
                                GiveMissingCredit(player, QUEST_THE_RITUAL, NPC_JINYU_CORPSES_CLEANSED_CREDIT);

                    events.ScheduleEvent(EVENT_RITUAL_MEI_AFFECTED, 4s);
                    break;
                case EVENT_RITUAL_MEI_AFFECTED:
                    SayIfText(me, SAY_GORAI_WHAT_IS_HAPPENING);
                    SetMeiKneeling(true);
                    events.ScheduleEvent(EVENT_RITUAL_BEAST, 4s);
                    break;
                case EVENT_RITUAL_BEAST:
                    SummonBeast();
                    break;
                case EVENT_RITUAL_BEAST_EMERGED:
                    // Names the player, so it needs one of them.
                    if (Player* player = GetFighter())
                        SayIfText(me, SAY_GORAI_A_BEAST_EMERGED, player);

                    events.ScheduleEvent(EVENT_RITUAL_MEI_REMEMBERS, 5s);
                    break;
                case EVENT_RITUAL_MEI_REMEMBERS:
                    SayIfText(me->FindNearestCreature(NPC_SWORDMISTRESS_MEI, RITUAL_RANGE), SAY_MEI_FELT_A_PRESENCE);
                    events.ScheduleEvent(EVENT_RITUAL_NOW_KNOW, 5s);
                    break;
                case EVENT_RITUAL_NOW_KNOW:
                    SayIfText(me, SAY_GORAI_NOW_KNOW);
                    events.ScheduleEvent(EVENT_RITUAL_END, 1s);
                    break;
                case EVENT_RITUAL_END:
                    EndRitual();
                    break;
                default:
                    break;
            }
        }
    }

private:
    static void GiveCredits(Player* player)
    {
        GiveMissingCredit(player, QUEST_THE_RITUAL, NPC_JINYU_CORPSES_CLEANSED_CREDIT);
        GiveMissingCredit(player, QUEST_THE_RITUAL, NPC_EXPLOSIVE_HATRED);
    }

    // A participant who is here and alive.
    Player* GetFighter() const
    {
        for (ObjectGuid const& guid : _participants)
            if (Player* player = ObjectAccessor::GetPlayer(*me, guid))
                if (player->IsAlive() && me->IsWithinDistInMap(player, RITUAL_RANGE))
                    return player;

        return nullptr;
    }

    Creature* SetMeiKneeling(bool kneel)
    {
        Creature* mei = me->FindNearestCreature(NPC_SWORDMISTRESS_MEI, RITUAL_RANGE);
        if (mei)
            mei->SetStandState(kneel ? UNIT_STAND_STATE_KNEEL : UNIT_STAND_STATE_STAND);

        return mei;
    }

    void SummonBeast()
    {
        Player* player = GetFighter();
        Creature* beast = player ? me->SummonCreature(NPC_EXPLOSIVE_HATRED, EXPLOSIVE_HATRED_POSITION,
            TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, KUN_LAI_ENEMY_IDLE_TIME) : nullptr;
        if (!beast)
        {
            EndRitual();
            return;
        }

        _beastGuid = beast->GetGUID();
        SayIfText(me, SAY_GORAI_WHAT_IS_THAT);
        if (beast->IsAIEnabled)
            beast->AI()->AttackStart(player);
    }

    // Also the way out when nobody is left or the beast has won: the next click starts it again.
    void EndRitual()
    {
        if (_state == KunLaiRitualState::Idle)
            return;

        _state = KunLaiRitualState::Idle;
        events.Reset();
        _participants.clear();
        me->ClearEmoteState();
        SetMeiKneeling(false);

        // The GUID goes first: the despawn reports back to SummonedCreatureDespawn.
        ObjectGuid const beastGuid = _beastGuid;
        _beastGuid.Clear();
        if (Creature* beast = ObjectAccessor::GetCreature(*me, beastGuid))
            beast->DespawnOrUnsummon(KUN_LAI_ENEMY_LEAVE_TIME);
    }

    KunLaiRitualState _state = KunLaiRitualState::Idle;
    GuidSet _participants;
    ObjectGuid _beastGuid;
};

enum KunLaiBashonData
{
    QUEST_THE_TONGUE_OF_BA_SHON             = 30829,
    NPC_LOREWALKER_CHO_BASHON               = 60795,
    NPC_RECLAIMER_ZUAN                      = 61305,
    NPC_YAO                                 = 61306,
    NPC_YACHI                               = 61307,
    GOSSIP_MENU_CHO_BASHON                  = 13723,
    GOSSIP_OPTION_BEGIN_THE_BINDING         = 0,
    SAY_CHO_ENTRANCED                       = 0,
    SAY_CHO_WATCH_MY_BACK                   = 1,
    SAY_CHO_ALL_DONE                        = 2
};

enum KunLaiBashonEvents
{
    EVENT_BINDING_INTRO                     = 1,
    EVENT_BINDING_WATCH_MY_BACK,
    EVENT_BINDING_MEDITATE,
    EVENT_BINDING_ATTACK,
    EVENT_BINDING_DONE,
    EVENT_BINDING_END
};

struct KunLaiAttacker
{
    uint32 entry;
    Position position;
};

// Zuan is the last one: the scene hangs on him.
KunLaiAttacker const BashonAttackers[] =
{
    { NPC_YACHI,            { 3460.0f, 2118.0f, 1084.2f, 5.6f } },
    { NPC_YAO,              { 3466.0f, 2124.0f, 1083.0f, 5.6f } },
    { NPC_RECLAIMER_ZUAN,   { 3463.0f, 2120.0f, 1084.0f, 5.6f } }
};

float const BINDING_RANGE                   = 60.0f;

// 60795 Lorewalker Cho - 30829 The Tongue of Ba-Shon (61305). He binds the Tongue in a trance while the player keeps
// Reclaimer Zuan and his two quilen away from him.
// DC: LoA summoned a second Cho (61315) into the player's phase for it; its spells (118996, 118953, 118999, 118957) are
// not in our Spell.dbc. The Cho who gives the quest plays both parts and speaks 61315's three lines. He stays a quest
// giver meanwhile. Zuan's own fight is SmartAI.
struct npc_lorewalker_cho_bashon : public ScriptedAI
{
    npc_lorewalker_cho_bashon(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        EndBinding();
    }

    void sGossipSelect(Player* player, uint32 menuId, uint32 gossipListId) override
    {
        if (menuId != GOSSIP_MENU_CHO_BASHON || gossipListId != GOSSIP_OPTION_BEGIN_THE_BINDING)
            return;

        CloseGossipMenuFor(player);
        if (_running || !IsOnQuest(player, QUEST_THE_TONGUE_OF_BA_SHON))
            return;

        _running = true;
        _playerGuid = player->GetGUID();
        me->RemoveNpcFlag(UNIT_NPC_FLAG_GOSSIP);
        events.ScheduleEvent(EVENT_BINDING_INTRO, 1s);
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        if (summon->GetGUID() != _zuanGuid)
            return;

        _zuanGuid.Clear();
        for (Player* player : GetPlayersInRange(me, BINDING_RANGE))
            GiveMissingCredit(player, QUEST_THE_TONGUE_OF_BA_SHON, NPC_RECLAIMER_ZUAN);

        // The player who started it may have died right before Zuan did.
        if (Player* player = ObjectAccessor::GetPlayer(*me, _playerGuid))
            GiveMissingCredit(player, QUEST_THE_TONGUE_OF_BA_SHON, NPC_RECLAIMER_ZUAN);

        events.Reset();
        events.ScheduleEvent(EVENT_BINDING_DONE, 3500ms);
    }

    void SummonedCreatureEvade(Creature* summon) override
    {
        if (summon->GetGUID() == _zuanGuid)
            EndBinding();
    }

    void SummonedCreatureDespawn(Creature* summon) override
    {
        if (summon->GetGUID() != _zuanGuid)
            return;

        _zuanGuid.Clear();
        EndBinding();
    }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);

        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_BINDING_INTRO:
                    SayIfText(me, SAY_CHO_ENTRANCED, ObjectAccessor::GetPlayer(*me, _playerGuid));
                    events.ScheduleEvent(EVENT_BINDING_WATCH_MY_BACK, 5s);
                    break;
                case EVENT_BINDING_WATCH_MY_BACK:
                    SayIfText(me, SAY_CHO_WATCH_MY_BACK, ObjectAccessor::GetPlayer(*me, _playerGuid));
                    events.ScheduleEvent(EVENT_BINDING_MEDITATE, 3s);
                    break;
                case EVENT_BINDING_MEDITATE:
                    me->SetStandState(UNIT_STAND_STATE_SIT);
                    events.ScheduleEvent(EVENT_BINDING_ATTACK, 3s);
                    break;
                case EVENT_BINDING_ATTACK:
                    SummonAttackers();
                    break;
                case EVENT_BINDING_DONE:
                    me->SetStandState(UNIT_STAND_STATE_STAND);
                    SayIfText(me, SAY_CHO_ALL_DONE, ObjectAccessor::GetPlayer(*me, _playerGuid));
                    events.ScheduleEvent(EVENT_BINDING_END, 2s);
                    break;
                case EVENT_BINDING_END:
                    // The quilen may still be fighting; they leave by themselves.
                    _quilenGuids.clear();
                    EndBinding();
                    break;
                default:
                    break;
            }
        }
    }

private:
    void SummonAttackers()
    {
        Player* player = ObjectAccessor::GetPlayer(*me, _playerGuid);
        if (!player || !player->IsAlive() || !me->IsWithinDistInMap(player, BINDING_RANGE))
        {
            EndBinding();
            return;
        }

        for (KunLaiAttacker const& attacker : BashonAttackers)
        {
            Creature* summon = me->SummonCreature(attacker.entry, attacker.position,
                TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, KUN_LAI_ENEMY_IDLE_TIME);
            if (!summon)
                continue;

            if (attacker.entry == NPC_RECLAIMER_ZUAN)
                _zuanGuid = summon->GetGUID();
            else
                _quilenGuids.push_back(summon->GetGUID());

            if (summon->IsAIEnabled)
                summon->AI()->AttackStart(player);
        }

        if (!_zuanGuid)
            EndBinding();
    }

    // Also the way out when the player is gone or Zuan has won: the next click starts it again.
    void EndBinding()
    {
        if (!_running)
            return;

        _running = false;
        events.Reset();
        me->SetStandState(UNIT_STAND_STATE_STAND);
        me->SetNpcFlag(UNIT_NPC_FLAG_GOSSIP);
        _playerGuid.Clear();

        // The GUIDs go first: a despawn reports back to SummonedCreatureDespawn.
        GuidVector enemies;
        enemies.swap(_quilenGuids);
        enemies.push_back(_zuanGuid);
        _zuanGuid.Clear();
        for (ObjectGuid const& guid : enemies)
            if (Creature* enemy = ObjectAccessor::GetCreature(*me, guid))
                enemy->DespawnOrUnsummon(KUN_LAI_ENEMY_LEAVE_TIME);
    }

    bool _running = false;
    ObjectGuid _playerGuid;
    ObjectGuid _zuanGuid;
    GuidVector _quilenGuids;
};

enum KunLaiCelestialData
{
    QUEST_A_CELESTIAL_EXPERIENCE_A          = 31394,
    QUEST_A_CELESTIAL_EXPERIENCE_H          = 31395,
    NPC_XUEN                                = 64528,
    NPC_TARAN_ZHU_TEMPLE                    = 64536,
    NPC_ZHI_THE_HARMONIOUS                  = 64537,
    NPC_ANDUIN_TEMPLE                       = 64540,
    NPC_SPIRIT_OF_VIOLENCE                  = 64656,
    NPC_SPIRIT_OF_ANGER                     = 64684,
    NPC_SPIRIT_OF_HATRED_H                  = 64742,    // the Horde quest's objective; 64744 counts for it as well
    NPC_SPIRIT_OF_HATRED                    = 64744,
    SPELL_SHA_CORRUPTION                    = 126625,
    SPELL_HATED_BLAST                       = 126628,
    SPELL_DEVASTATION                       = 126631,
    SPELL_WHIRLWIND_OF_ANGER                = 126633,
    DISPLAY_VARIAN_WRYNN                    = 28127,    // of 29611
    DISPLAY_GARROSH_HELLSCREAM              = 23006,    // of 25237
    SAY_XUEN_STRANGER                       = 0,
    SAY_XUEN_TURMOIL                        = 1,
    SAY_XUEN_ANGER                          = 2,
    SAY_XUEN_HATRED                         = 3,
    SAY_XUEN_UNDERSTAND                     = 4,
    SAY_TARAN_DRAW_THE_LINE                 = 0,
    SAY_TARAN_YOUR_HELP                     = 1,
    SAY_TARAN_VIOLENCE                      = 2,
    SAY_TARAN_CONQUER                       = 3,
    SAY_TARAN_HATE                          = 4,
    SAY_ZHI_STRONG                          = 0,
    SAY_ZHI_WITHOUT_ANGER                   = 1,
    SAY_ZHI_SHADOW_OF_WAR                   = 2,
    SAY_ANDUIN_FIGHTERS                     = 1,
    SAY_ANDUIN_CONTROL                      = 2,
    SAY_ANDUIN_GARROSH                      = 3,
    SAY_ANDUIN_SO_MUCH_MORE                 = 4,
    SAY_ANDUIN_PEACE                        = 5
};

enum KunLaiCelestialTest : uint8
{
    TEST_OF_VIOLENCE,
    TEST_OF_ANGER,
    TEST_OF_HATRED,
    CELESTIAL_TEST_COUNT
};

struct KunLaiCelestialLine
{
    uint8 test;
    Milliseconds delay;
    uint32 speaker;
    uint8 group;
    bool allianceOnly;
};

struct KunLaiCelestialTrial
{
    uint8 test = TEST_OF_VIOLENCE;
    uint32 step = 0;                // what is scheduled for an older step does nothing
    ObjectGuid spiritGuid;          // empty until the spirit appears
};

uint32 const CelestialSpirits[CELESTIAL_TEST_COUNT] =
{
    NPC_SPIRIT_OF_VIOLENCE, NPC_SPIRIT_OF_ANGER, NPC_SPIRIT_OF_HATRED
};

// From the start of a test. The first test's lines are only heard once per quest.
KunLaiCelestialLine const CelestialIntroLines[] =
{
    { TEST_OF_VIOLENCE, 1s,     NPC_XUEN,               SAY_XUEN_STRANGER,          false },
    { TEST_OF_VIOLENCE, 6s,     NPC_TARAN_ZHU_TEMPLE,   SAY_TARAN_DRAW_THE_LINE,    false },
    { TEST_OF_VIOLENCE, 11s,    NPC_TARAN_ZHU_TEMPLE,   SAY_TARAN_YOUR_HELP,        false },
    { TEST_OF_VIOLENCE, 19s,    NPC_XUEN,               SAY_XUEN_TURMOIL,           false },
    { TEST_OF_ANGER,    3s,     NPC_XUEN,               SAY_XUEN_ANGER,             false },
    { TEST_OF_HATRED,   3s,     NPC_XUEN,               SAY_XUEN_HATRED,            false }
};

// From the spirit's appearance. A test that is over takes the rest of its lines with it.
KunLaiCelestialLine const CelestialFightLines[] =
{
    { TEST_OF_VIOLENCE, 8s,     NPC_TARAN_ZHU_TEMPLE,   SAY_TARAN_VIOLENCE,         false },
    { TEST_OF_VIOLENCE, 14s,    NPC_ANDUIN_TEMPLE,      SAY_ANDUIN_FIGHTERS,        false },
    { TEST_OF_VIOLENCE, 26s,    NPC_ZHI_THE_HARMONIOUS, SAY_ZHI_STRONG,             false },
    { TEST_OF_ANGER,    6s,     NPC_ANDUIN_TEMPLE,      SAY_ANDUIN_CONTROL,         false },
    { TEST_OF_ANGER,    19s,    NPC_TARAN_ZHU_TEMPLE,   SAY_TARAN_CONQUER,          false },
    { TEST_OF_ANGER,    24s,    NPC_ZHI_THE_HARMONIOUS, SAY_ZHI_WITHOUT_ANGER,      false },
    { TEST_OF_HATRED,   4s,     NPC_ANDUIN_TEMPLE,      SAY_ANDUIN_GARROSH,         true  },
    { TEST_OF_HATRED,   8s,     NPC_TARAN_ZHU_TEMPLE,   SAY_TARAN_HATE,             false },
    { TEST_OF_HATRED,   16s,    NPC_ANDUIN_TEMPLE,      SAY_ANDUIN_SO_MUCH_MORE,    false },
    { TEST_OF_HATRED,   23s,    NPC_ZHI_THE_HARMONIOUS, SAY_ZHI_SHADOW_OF_WAR,      false },
    { TEST_OF_HATRED,   30s,    NPC_ANDUIN_TEMPLE,      SAY_ANDUIN_PEACE,           false }
};

Position const CELESTIAL_ARENA_CENTER       = { 3795.73f, 533.61f, 639.0f, 0.0f };
Milliseconds const CELESTIAL_FIRST_INTRO    = 28s;
Milliseconds const CELESTIAL_NEXT_TEST      = 12s;
Milliseconds const CELESTIAL_RETRY          = 5s;
float const CELESTIAL_RANGE                 = 100.0f;

// 64528 Xuen - 31394 (Alliance) / 31395 (Horde) A Celestial Experience (64528, 64656, 64684, 64744 / 64742). He puts
// the player to three tests, one after the other: the spirits of violence, anger and hatred.
// DC: LoA had a phased copy of Xuen and of the four onlookers for every player and threw the player into the arena for
// each test. Every player has a trial of their own here, but in the open; the spirit comes to the player.
// DC: a player who dies or leaves goes on with the first test that is not done yet. Between two tests Xuen restores
// health and mana, since the spirits, unlike LoA's, follow each other without a pause.
struct npc_xuen_celestial_experience : public ScriptedAI
{
    npc_xuen_celestial_experience(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        // His faction is one that players can attack.
        me->SetReactState(REACT_PASSIVE);
        me->SetImmuneToAll(true);

        scheduler.CancelAll();
        _trials.clear();
        _speakingFor.Clear();
    }

    void sGossipHello(Player* player) override
    {
        uint32 const questId = GetCelestialQuest(player);
        if (!questId)
            return;

        CloseGossipMenuFor(player);
        if (_trials.count(player->GetGUID()))
            return;

        bool const firstTime = !player->GetReqKillOrCastCurrentCount(questId, NPC_XUEN);
        GiveMissingCredit(player, questId, NPC_XUEN);

        uint8 const test = GetNextTest(player, questId);
        if (test != CELESTIAL_TEST_COUNT)
            StartTest(player, test, firstTime);
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        auto const itr = FindTrialOf(summon);
        if (itr == _trials.end())
            return;

        ObjectGuid const playerGuid = itr->first;
        uint8 const test = itr->second.test;
        Player* player = ObjectAccessor::GetPlayer(*me, playerGuid);
        if (!player)
        {
            EndTrial(playerGuid);
            return;
        }

        if (uint32 questId = GetCelestialQuest(player))
            GiveMissingCredit(player, questId, GetTestCredit(questId, test));

        uint32 const questId = GetCelestialQuest(player);
        if (!questId)
        {
            // Done, unless the player has dropped the quest during the fight.
            if (test == TEST_OF_HATRED)
                SayIfText(me, SAY_XUEN_UNDERSTAND, player, 3s);

            EndTrial(playerGuid);
            return;
        }

        // The same test again means that the credit did not count, as in a raid group.
        uint8 const nextTest = GetNextTest(player, questId);
        if (nextTest == CELESTIAL_TEST_COUNT || nextTest == test)
        {
            EndTrial(playerGuid);
            return;
        }

        if (player->IsAlive())
        {
            player->SetFullHealth();
            if (uint32 maxMana = player->GetMaxPower(POWER_MANA))
                player->SetPower(POWER_MANA, maxMana);
        }

        StartTest(player, nextTest, true);
    }

    void SummonedCreatureEvade(Creature* summon) override
    {
        SummonedCreatureDespawn(summon);
        summon->DespawnOrUnsummon(KUN_LAI_ENEMY_LEAVE_TIME);
    }

    void SummonedCreatureDespawn(Creature* summon) override
    {
        auto const itr = FindTrialOf(summon);
        if (itr != _trials.end())
            EndTrial(itr->first);
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }

private:
    using TrialMap = std::unordered_map<ObjectGuid, KunLaiCelestialTrial>;

    static uint32 GetCelestialQuest(Player* player)
    {
        for (uint32 questId : { QUEST_A_CELESTIAL_EXPERIENCE_A, QUEST_A_CELESTIAL_EXPERIENCE_H })
            if (IsOnQuest(player, questId))
                return questId;

        return 0;
    }

    static uint32 GetTestCredit(uint32 questId, uint8 test)
    {
        if (test == TEST_OF_HATRED && questId == QUEST_A_CELESTIAL_EXPERIENCE_H)
            return NPC_SPIRIT_OF_HATRED_H;

        return CelestialSpirits[test];
    }

    // The first test the player has no credit for, CELESTIAL_TEST_COUNT if there is none.
    static uint8 GetNextTest(Player* player, uint32 questId)
    {
        uint8 test = TEST_OF_VIOLENCE;
        while (test < CELESTIAL_TEST_COUNT
            && player->GetReqKillOrCastCurrentCount(questId, GetTestCredit(questId, test)))
            ++test;

        return test;
    }

    TrialMap::iterator FindTrialOf(Creature const* spirit)
    {
        ObjectGuid const spiritGuid = spirit->GetGUID();
        return std::find_if(_trials.begin(), _trials.end(), [&spiritGuid](TrialMap::value_type const& trial)
        {
            return trial.second.spiritGuid == spiritGuid;
        });
    }

    KunLaiCelestialTrial* GetTrial(ObjectGuid const& playerGuid, uint32 step)
    {
        auto const itr = _trials.find(playerGuid);
        return itr != _trials.end() && itr->second.step == step ? &itr->second : nullptr;
    }

    // Takes a copy: the caller's GUID may be the key that goes.
    void EndTrial(ObjectGuid playerGuid)
    {
        _trials.erase(playerGuid);
        if (_speakingFor == playerGuid)
            _speakingFor.Clear();
    }

    void StartTest(Player* player, uint8 test, bool withIntro)
    {
        ObjectGuid const playerGuid = player->GetGUID();

        // One conversation at a time; whoever comes while it runs has a trial without it.
        if (!_speakingFor)
            _speakingFor = playerGuid;

        bool const speaks = _speakingFor == playerGuid;
        uint32 const step = ++_lastStep;
        KunLaiCelestialTrial& trial = _trials[playerGuid];
        trial.test = test;
        trial.step = step;
        trial.spiritGuid.Clear();

        Milliseconds spiritDelay = CELESTIAL_RETRY;
        if (withIntro && speaks)
            spiritDelay = test == TEST_OF_VIOLENCE ? CELESTIAL_FIRST_INTRO : CELESTIAL_NEXT_TEST;

        if (speaks)
        {
            if (withIntro)
                for (KunLaiCelestialLine const& line : CelestialIntroLines)
                    if (line.test == test)
                        ScheduleLine(playerGuid, step, line, 0ms);

            for (KunLaiCelestialLine const& line : CelestialFightLines)
                if (line.test == test)
                    ScheduleLine(playerGuid, step, line, spiritDelay);
        }

        scheduler.Schedule(spiritDelay, [this, playerGuid, step](TaskContext /*context*/)
        {
            SummonSpirit(playerGuid, step);
        });
    }

    // The lines are constants of this file, so the pointer stays good.
    void ScheduleLine(ObjectGuid const& playerGuid, uint32 step, KunLaiCelestialLine const& line, Milliseconds offset)
    {
        KunLaiCelestialLine const* linePtr = &line;
        scheduler.Schedule(offset + line.delay, [this, playerGuid, step, linePtr](TaskContext /*context*/)
        {
            if (GetTrial(playerGuid, step))
                SpeakLine(playerGuid, *linePtr);
        });
    }

    void SpeakLine(ObjectGuid const& playerGuid, KunLaiCelestialLine const& line)
    {
        Player* player = ObjectAccessor::GetPlayer(*me, playerGuid);
        if (!player || (line.allianceOnly && player->GetTeamId() != TEAM_ALLIANCE))
            return;

        Creature* speaker = line.speaker == NPC_XUEN ? me : me->FindNearestCreature(line.speaker, CELESTIAL_RANGE);
        SayIfText(speaker, line.group, player);
    }

    void SummonSpirit(ObjectGuid const& playerGuid, uint32 step)
    {
        KunLaiCelestialTrial* trial = GetTrial(playerGuid, step);
        if (!trial)
            return;

        Player* player = ObjectAccessor::GetPlayer(*me, playerGuid);
        Creature* spirit = nullptr;
        if (player && player->IsAlive() && GetCelestialQuest(player) && me->IsWithinDistInMap(player, CELESTIAL_RANGE))
            spirit = me->SummonCreature(CelestialSpirits[trial->test], CELESTIAL_ARENA_CENTER,
                TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, KUN_LAI_ENEMY_IDLE_TIME);

        if (!spirit)
        {
            EndTrial(playerGuid);
            return;
        }

        trial->spiritGuid = spirit->GetGUID();
        if (spirit->IsAIEnabled)
            spirit->AI()->AttackStart(player);
    }

    TrialMap _trials;
    ObjectGuid _speakingFor;
    uint32 _lastStep = 0;
};

enum KunLaiSpiritEvents
{
    EVENT_SPIRIT_HATED_BLAST                = 1,
    EVENT_SPIRIT_SHA_CORRUPTION,
    EVENT_SPIRIT_DEVASTATION,
    EVENT_SPIRIT_WHIRLWIND
};

float const DEVASTATION_RANGE               = 10.0f;
float const DEVASTATION_ARC                 = float(M_PI) / 2.0f;
uint32 const DEVASTATION_DAMAGE_PCT         = 20;

// 64656 Spirit of Violence, 64684 Spirit of Anger, 64744 Spirit of Hatred - Xuen's three tests, in rising difficulty.
// Violence has the ground pool (126625), Anger the frontal strike (126631), Hatred both and the look of the other
// faction's leader. Hated Blast (126628) is common to them.
// DC: the timers are slower than LoA's, which are made for a player with the health of MoP's level 90.
// DC: 126631 has no effect left (its effect type 165 does not exist here). The AI does its damage when the cast of four
// seconds ends: 20 % of the maximum health, not the original 35 %, to every player in front of the spirit. It keeps its
// facing during the cast, so stepping behind it, going away or a stun avoid it. Hated Blast can be interrupted.
// DC: LoA changed the look by 126562 / 126564, whose NPCs the server does not have; the client's own displays do.
struct celestial_experience_sha : public ScriptedAI
{
    celestial_experience_sha(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        events.Reset();
        _devastationDone = false;
    }

    void JustEngagedWith(Unit* who) override
    {
        events.ScheduleEvent(EVENT_SPIRIT_HATED_BLAST, 3s, 4s);
        switch (me->GetEntry())
        {
            case NPC_SPIRIT_OF_VIOLENCE:
                events.ScheduleEvent(EVENT_SPIRIT_SHA_CORRUPTION, 9s);
                break;
            case NPC_SPIRIT_OF_ANGER:
                events.ScheduleEvent(EVENT_SPIRIT_DEVASTATION, 9s);
                break;
            case NPC_SPIRIT_OF_HATRED:
                events.ScheduleEvent(EVENT_SPIRIT_SHA_CORRUPTION, 9s);
                events.ScheduleEvent(EVENT_SPIRIT_DEVASTATION, 16s);
                events.ScheduleEvent(EVENT_SPIRIT_WHIRLWIND, 24s);
                if (Player* player = who->GetCharmerOrOwnerPlayerOrPlayerItself())
                    me->SetDisplayId(player->GetTeamId() == TEAM_ALLIANCE ? DISPLAY_GARROSH_HELLSCREAM
                        : DISPLAY_VARIAN_WRYNN);
                break;
            default:
                break;
        }
    }

    void OnSpellCast(SpellInfo const* spellInfo) override
    {
        // The strike comes with the next update, not from within the cast.
        if (spellInfo->Id == SPELL_DEVASTATION)
            _devastationDone = true;
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        if (_devastationDone)
        {
            _devastationDone = false;
            StrikeInFront();
        }

        events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        // One event per update: most of them start a cast.
        switch (events.ExecuteEvent())
        {
            case EVENT_SPIRIT_HATED_BLAST:
                DoCastVictim(SPELL_HATED_BLAST);
                events.ScheduleEvent(EVENT_SPIRIT_HATED_BLAST, 10s, 14s);
                break;
            case EVENT_SPIRIT_SHA_CORRUPTION:
                DoCastVictim(SPELL_SHA_CORRUPTION);
                events.ScheduleEvent(EVENT_SPIRIT_SHA_CORRUPTION, 25s);
                break;
            case EVENT_SPIRIT_DEVASTATION:
                if (Unit* victim = me->GetVictim())
                {
                    me->SetInFront(victim);
                    _devastationFacing = me->GetOrientation();
                    DoCastSelf(SPELL_DEVASTATION);
                }

                events.ScheduleEvent(EVENT_SPIRIT_DEVASTATION, 22s, 26s);
                break;
            case EVENT_SPIRIT_WHIRLWIND:
                DoCastSelf(SPELL_WHIRLWIND_OF_ANGER);
                events.ScheduleEvent(EVENT_SPIRIT_WHIRLWIND, 40s);
                break;
            default:
                break;
        }

        DoMeleeAttackIfReady();
    }

private:
    void StrikeInFront()
    {
        SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(SPELL_DEVASTATION);
        if (!spellInfo)
            return;

        // The facing of the cast's start: the server's own turns with the victim meanwhile.
        Position origin = me->GetPosition();
        origin.SetOrientation(_devastationFacing);
        for (Player* player : GetPlayersInRange(me, DEVASTATION_RANGE))
        {
            if (!origin.HasInArc(DEVASTATION_ARC, player) || !me->IsValidAttackTarget(player))
                continue;

            uint32 damage = CalculatePct(player->GetMaxHealth(), DEVASTATION_DAMAGE_PCT);
            uint32 absorb = 0;
            Unit::DealDamageMods(player, damage, &absorb);
            me->SendSpellNonMeleeDamageLog(player, spellInfo, damage, spellInfo->GetSchoolMask(), absorb, 0, false, 0);
            Unit::DealDamage(me, player, damage, nullptr, SPELL_DIRECT_DAMAGE, spellInfo->GetSchoolMask(), spellInfo);
        }
    }

    bool _devastationDone = false;
    float _devastationFacing = 0.0f;
};
}

void AddSC_dc_pandaria_kun_lai_summit()
{
    using namespace DCPandaria;

    RegisterCreatureAI(npc_waterspeaker_gorai);
    RegisterCreatureAI(npc_lorewalker_cho_bashon);
    RegisterCreatureAI(npc_xuen_celestial_experience);
    RegisterCreatureAI(celestial_experience_sha);
}
