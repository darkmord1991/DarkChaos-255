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
 * Krasarang Wilds (map 870, zone 6134) quest scripts and creature AI.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8 (src/server/scripts/Pandaria/zone_krasarang_wilds.cpp at 02665d9f;
 * npc_kang_the_soul_thief from zone_vale_of_eternal_blossoms.cpp), limited to what an imported release-2 quest needs
 * and to the zone's combat AIs whose spells we have. LoA is GPL-2.0-or-later; its copyright holders are listed in its
 * THANKS.md. The ScriptNames are LoA's, except for the ones marked (DC): DC bindings for a quest chain that no source
 * scripts.
 *
 *   npc_stoneplow_envoy                             58955                    30357 / 30164 The Stoneplow Convoy
 *   npc_zhus_watch_courier                          59151                    30178 / 30133 Into the Wilds
 *   npc_krasarang_wilds_lyalia                      58976 58670              30359 The Lord Reclaimer (Alliance)
 *                                                                            30174 For Family (Horde)
 *   npc_groundbreaker_brojai                        58224                    30359, 30174
 *   npc_krasarang_kang_bramblestaff (DC)            56112                    30129 The Mogu Agenda (Horde)
 *   npc_krasarang_kang_bramblestaff_follower (DC)   58206                    30129, 30128 The Pools of Youth (Horde)
 *   npc_na_lek                                      55597                    30347 / 30128 The Pools of Youth
 *   npc_lorekeeper_vaeldrin                         58745                    30348 Immortality? (Alliance)
 *                                                                            30445 The Waters of Youth (Alliance)
 *
 * Combat AI for creatures that serve no quest: npc_go_kan 50331, npc_kang_the_soul_thief 50340, npc_torik_ethis 50388,
 * npc_nahassa 60203, npc_krasari_tormentor 58377, npc_krasari_runekeeper 65598, npc_viceclaw_scuttler 58881,
 * npc_sunwalker_scout 58850, npc_dojani_surveyor 58068, npc_dojani_enforcer 65626, npc_riverblade_slayer 58273,
 * npc_source_of_despair 65873, npc_child_of_chi_ji_krasarang 60616, npc_student_of_chi_ji 60601.
 *
 * Not ported: the patch 5.1 landfall (32247, 32249, 32250, 31483), scenarios and scene spells, and the AIs of which
 * none of the spells is in our Spell.dbc or the staged top-up.
 *
 * Spells marked "staged" are in the zone's Spell.dbc top-up (missing_spells_6134.csv) but not in Spell.dbc yet. A
 * script casts one only once Spell.dbc has it and does without it until then.
 *
 * Where this differs from LoA, a "DC:" comment says what and why.
 */

#include "CellImpl.h"
#include "CreatureScript.h"
#include "GridNotifiers.h"
#include "GridNotifiersImpl.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "QuestDef.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "TemporarySummon.h"
#include "pandaria_script_helpers.h"
#include <cmath>
#include <initializer_list>
#include <list>

namespace DCPandaria
{
// A staged spell is cast only once Spell.dbc has it: an unknown spell id would log an error at every cast.
static bool IsSpellKnown(uint32 spellId)
{
    return sSpellMgr->GetSpellInfo(spellId) != nullptr;
}

// A creature the zone import does not bring (yet) is left out of its scene.
static bool IsTemplateKnown(uint32 entry)
{
    return sObjectMgr->GetCreatureTemplate(entry) != nullptr;
}

static std::list<Player*> GetPlayersInRange(WorldObject* source, float range)
{
    std::list<Player*> players;
    Acore::AnyPlayerInObjectRangeCheck checker(source, range);
    Acore::PlayerListSearcher<Acore::AnyPlayerInObjectRangeCheck> searcher(source, players, checker);
    Cell::VisitObjects(source, searcher, range);
    return players;
}

enum KrasarangStoneplowConvoyData
{
    QUEST_THE_STONEPLOW_CONVOY_A            = 30357,
    QUEST_THE_STONEPLOW_CONVOY_H            = 30164,
    NPC_STONEPLOW_ENVOY                     = 58955,
    SPELL_PERMANENT_FEIGN_DEATH_STUN        = 108806,
    SPELL_REVIVE_STONEPLOW_ENVOY            = 111446,   // staged
    SAY_ENVOY_THANKS                        = 0,
    POINT_ENVOY_LEAVE                       = 1
};

int32 const ENVOY_HEALTH_PCT            = 25;       // LoA's 46087 of the 5.4.8 envoy's 184350
float const ENVOY_LEAVE_DISTANCE        = 20.0f;

static bool NeedsEnvoyCredit(Player* player)
{
    return player->GetQuestStatus(QUEST_THE_STONEPLOW_CONVOY_A) == QUEST_STATUS_INCOMPLETE
        || player->GetQuestStatus(QUEST_THE_STONEPLOW_CONVOY_H) == QUEST_STATUS_INCOMPLETE;
}

// 58955 Stoneplow Envoy - 30357 (Alliance) / 30164 (Horde) The Stoneplow Convoy (58955 x7). The envoys lie wounded in
// the jungle; the quest's Imperial Lotus Poultice (79163) casts 111446 Revive Stoneplow Envoy on one, which gets up,
// thanks the player and walks off.
// DC: 111446 is staged. The core drops the envoy's spellclick row while Spell.dbc lacks the spell, and it shows no
// player the spellclick flag of a creature without a row. The envoy takes a gossip click instead until then, which
// revives it for a player on the quest; the poultice does nothing yet.
struct npc_stoneplow_envoy : public ScriptedAI
{
    npc_stoneplow_envoy(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        scheduler.CancelAll();
        _revived = false;

        // The template brings the feign death flags; a respawn after a revive needs them back.
        me->SetRegeneratingHealth(false);
        me->SetUnitFlag(UNIT_FLAG_PREVENT_EMOTES_FROM_CHAT_TEXT);
        me->SetUnitFlag2(UNIT_FLAG2_FEIGN_DEATH);
        me->SetNpcFlag(HasSpellClick() ? UNIT_NPC_FLAG_SPELLCLICK : UNIT_NPC_FLAG_GOSSIP);
        DoCastSelf(SPELL_PERMANENT_FEIGN_DEATH_STUN, true);
        me->SetHealth(me->CountPctFromMaxHealth(ENVOY_HEALTH_PCT));
    }

    void SpellHit(Unit* caster, SpellInfo const* spellInfo) override
    {
        if (!caster || spellInfo->Id != SPELL_REVIVE_STONEPLOW_ENVOY)
            return;

        if (Player* player = caster->ToPlayer())
            Revive(player);
    }

    // Only without the spellclick row; with it the click casts 111446, and SpellHit takes it from there.
    void sGossipHello(Player* player) override
    {
        CloseGossipMenuFor(player);

        if (!HasSpellClick() && NeedsEnvoyCredit(player))
            Revive(player);
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }

private:
    bool HasSpellClick() const
    {
        SpellClickInfoMapBounds const bounds = sObjectMgr->GetSpellClickInfoMapBounds(me->GetEntry());
        return bounds.first != bounds.second;
    }

    void Revive(Player* player)
    {
        if (_revived)
            return;

        _revived = true;
        me->RemoveAurasDueToSpell(SPELL_PERMANENT_FEIGN_DEATH_STUN);
        me->RemoveUnitFlag(UNIT_FLAG_PREVENT_EMOTES_FROM_CHAT_TEXT);
        me->RemoveUnitFlag2(UNIT_FLAG2_FEIGN_DEATH);
        me->RemoveNpcFlag(UNIT_NPC_FLAG_SPELLCLICK | UNIT_NPC_FLAG_GOSSIP);
        player->KilledMonsterCredit(NPC_STONEPLOW_ENVOY);

        // LoA's sums put the walk 20 yards straight ahead.
        ObjectGuid const playerGuid = player->GetGUID();
        scheduler.Schedule(500ms, [this, playerGuid](TaskContext /*context*/)
        {
            SayIfText(me, SAY_ENVOY_THANKS, ObjectAccessor::GetPlayer(*me, playerGuid));
            me->GetMotionMaster()->MovePoint(POINT_ENVOY_LEAVE, me->GetNearPosition(ENVOY_LEAVE_DISTANCE, 0.0f));
            me->DespawnOrUnsummon(5500ms);
        });
    }

    bool _revived = false;
};

enum KrasarangIntoTheWildsData
{
    QUEST_INTO_THE_WILDS_A                  = 30178,
    QUEST_INTO_THE_WILDS_H                  = 30133,
    NPC_ZHUS_WATCH_COURIER                  = 59151,
    SPELL_INTO_THE_WILDS_CREDIT             = 113352    // staged: the 59151 credit and Zhu's Watch Supplies (79825)
};

float const COURIER_CREDIT_RANGE        = 7.0f;

static bool NeedsCourierCredit(Player* player)
{
    for (uint32 questId : { QUEST_INTO_THE_WILDS_A, QUEST_INTO_THE_WILDS_H })
        if (player->GetQuestStatus(questId) == QUEST_STATUS_INCOMPLETE
            && !player->GetReqKillOrCastCurrentCount(questId, NPC_ZHUS_WATCH_COURIER))
            return true;

    return false;
}

// 59151 Zhu's Watch Courier - 30178 (Alliance) / 30133 (Horde) Into the Wilds (59151). The wounded courier where the
// Krasarang River meets the sea gives the credit to a player on the quest who comes within 7 yards.
// DC: LoA gave the bare credit, to every player passing by and at every step. The 5.4.8 credit spell 113352 also hands
// over Zhu's Watch Supplies (79825), so it is cast once Spell.dbc has it (staged); until then the credit comes alone.
struct npc_zhus_watch_courier : public ScriptedAI
{
    npc_zhus_watch_courier(Creature* creature) : ScriptedAI(creature) { }

    void MoveInLineOfSight(Unit* who) override
    {
        ScriptedAI::MoveInLineOfSight(who);

        // MoveInLineOfSight runs on every move: once the objective is done, stay quiet.
        Player* player = who->ToPlayer();
        if (!player || !player->IsAlive() || !me->IsWithinDistInMap(player, COURIER_CREDIT_RANGE)
            || !NeedsCourierCredit(player))
            return;

        if (IsSpellKnown(SPELL_INTO_THE_WILDS_CREDIT))
            player->CastSpell(player, SPELL_INTO_THE_WILDS_CREDIT, true);
        else
            player->KilledMonsterCredit(NPC_ZHUS_WATCH_COURIER);
    }
};

enum KrasarangLordReclaimerData
{
    QUEST_THE_LORD_RECLAIMER                = 30359,    // Alliance
    QUEST_FOR_FAMILY                        = 30174,    // Horde
    NPC_GROUNDBREAKER_BROJAI                = 58224,
    NPC_LYALIA_CAPTIVE                      = 58976,
    NPC_KOR_BLOODTUSK                       = 58670,
    SAY_BROJAI_INTRO                        = 0,
    POINT_BROJAI_INTRO                      = 2
};

uint32 const ACTION_ITS_A_TRAP          = GOSSIP_ACTION_INFO_DEF + 1;
uint32 const BROJAI_DESPAWN_MS          = 180 * IN_MILLISECONDS;
float const BROJAI_INTRO_WALK           = 5.0f;
float const BROJAI_STRIKE_RANGE         = 40.0f;
float const BROJAI_SEARCH_RANGE         = 60.0f;
float const BROJAI_ATTACK_RANGE         = 50.0f;
Milliseconds const CAPTIVE_CORPSE_TIME  = 60s;
Seconds const CAPTIVE_RESPAWN_TIME      = 30s;

// Where Groundbreaker Brojai comes out of the Ruins of Korja (LoA's reclaimerFriends[2]).
Position const BrojaiTrapPos = { -1623.08f, 1836.52f, -2.56f, 3.09f };

// 58976 Lyalia, 58670 Kor Bloodtusk - 30359 The Lord Reclaimer (Alliance) / 30174 For Family (Horde) (58224). In the
// Ruins of Korja a player on the quest warns the captive that it is a trap; Groundbreaker Brojai (58224) comes out of
// the ruins, strikes Lyalia and Kor down and fights the player.
// DC: LoA also summoned Sunwalker Dezco (58666) and a Lorekeeper Vaeldrin (58975), who only talk; neither is imported.
// LoA let each captive call a Brojai, so players of both factions could raise two at once; while one is about, the
// trap now waits.
class npc_krasarang_wilds_lyalia : public CreatureScript
{
public:
    npc_krasarang_wilds_lyalia() : CreatureScript("npc_krasarang_wilds_lyalia") { }

    struct npc_krasarang_wilds_lyaliaAI : public ScriptedAI
    {
        npc_krasarang_wilds_lyaliaAI(Creature* creature) : ScriptedAI(creature) { }

        void Reset() override
        {
            // Lyalia's template has no gossip flag; the trap takes it away until the captive is back.
            me->SetNpcFlag(UNIT_NPC_FLAG_GOSSIP);
        }

        // The captives never fight.
        void UpdateAI(uint32 /*diff*/) override { }
    };

    static bool CanSpringTrap(Player* player, Creature* captive)
    {
        uint32 const questId = captive->GetEntry() == NPC_LYALIA_CAPTIVE ? QUEST_THE_LORD_RECLAIMER : QUEST_FOR_FAMILY;
        return player->GetQuestStatus(questId) == QUEST_STATUS_INCOMPLETE && captive->IsGossip()
            && !captive->FindNearestCreature(NPC_GROUNDBREAKER_BROJAI, BROJAI_SEARCH_RANGE);
    }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        player->PrepareGossipMenu(creature, creature->GetGossipMenuId(), true);

        if (CanSpringTrap(player, creature))
            AddGossipItemFor(player, GOSSIP_ICON_CHAT, "It's a trap!", GOSSIP_SENDER_MAIN, ACTION_ITS_A_TRAP);

        player->SendPreparedGossip(creature);
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 sender, uint32 action) override
    {
        if (sender != GOSSIP_SENDER_MAIN || action != ACTION_ITS_A_TRAP)
            return false;

        CloseGossipMenuFor(player);

        // A second player can still have the menu open after the trap sprang.
        if (!CanSpringTrap(player, creature))
            return true;

        TempSummon* brojai = player->SummonCreature(NPC_GROUNDBREAKER_BROJAI, BrojaiTrapPos,
            TEMPSUMMON_TIMED_DESPAWN, BROJAI_DESPAWN_MS);
        if (brojai)
            creature->RemoveNpcFlag(UNIT_NPC_FLAG_GOSSIP);
        return true;
    }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_krasarang_wilds_lyaliaAI(creature);
    }
};

// 58224 Groundbreaker Brojai - 30359 / 30174 (58224). Called by the trap, he walks out of the ruins out of reach, says
// his line, strikes the captives down and goes for the player who sprang the trap.
// DC: Earth Spike (80117) is not in our Spell.dbc; he fights in melee. LoA left the captives dead for their 300 s
// respawn time; they are back 90 s after the blow, so the next player can spring the trap again.
struct npc_groundbreaker_brojai : public ScriptedAI
{
    npc_groundbreaker_brojai(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(WorldObject* summoner) override
    {
        Player* player = summoner ? summoner->ToPlayer() : nullptr;
        if (!player)
            return;

        _playerGuid = player->GetGUID();
        me->SetUnitFlag(UNIT_FLAG_PACIFIED);
        me->SetImmuneToPC(true);
        me->GetMotionMaster()->MovePoint(POINT_BROJAI_INTRO, me->GetNearPosition(BROJAI_INTRO_WALK, 0.0f));

        // In case the walk is cut short.
        scheduler.Schedule(5s, [this](TaskContext /*context*/)
        {
            FinishIntro();
        });
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == POINT_BROJAI_INTRO)
            FinishIntro();
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);

        if (!UpdateVictim())
            return;

        DoMeleeAttackIfReady();
    }

private:
    void FinishIntro()
    {
        if (_introDone || _playerGuid.IsEmpty())
            return;

        _introDone = true;
        scheduler.CancelAll();
        me->RemoveUnitFlag(UNIT_FLAG_PACIFIED);
        me->SetImmuneToPC(false);

        Player* player = ObjectAccessor::GetPlayer(*me, _playerGuid);
        SayIfText(me, SAY_BROJAI_INTRO, player);

        for (uint32 entry : { NPC_LYALIA_CAPTIVE, NPC_KOR_BLOODTUSK })
        {
            Creature* captive = me->FindNearestCreature(entry, BROJAI_STRIKE_RANGE);
            if (!captive)
                continue;

            Unit::Kill(me, captive);
            captive->DespawnOrUnsummon(CAPTIVE_CORPSE_TIME, CAPTIVE_RESPAWN_TIME);
        }

        // DC: LoA left him to his faction's aggro; he goes for the player who called him.
        if (player && player->IsAlive() && me->IsWithinDistInMap(player, BROJAI_ATTACK_RANGE))
            AttackStart(player);
    }

    ObjectGuid _playerGuid;
    bool _introDone = false;
};

enum KrasarangMoguAgendaData
{
    QUEST_THE_MOGU_AGENDA                   = 30129,    // Horde
    QUEST_THE_POOLS_OF_YOUTH_H              = 30128,
    NPC_KANG_BRAMBLESTAFF_FOLLOWER          = 58206
};

uint32 const ACTION_KANG_FOLLOW         = GOSSIP_ACTION_INFO_DEF + 2;
uint32 const KANG_DESPAWN_MS            = 60 * MINUTE * IN_MILLISECONDS;    // a safety net; the AI despawns him first
float const KANG_FOLLOW_DISTANCE        = 3.0f;
float const KANG_CATCH_UP_RANGE         = 60.0f;
float const KANG_SEARCH_RANGE           = 100.0f;

// Kang goes along from the accept of 30129 until 30128 is handed in, also between the two while 30128 is to take.
static bool NeedsKang(Player* player)
{
    QuestStatus const agenda = player->GetQuestStatus(QUEST_THE_MOGU_AGENDA);
    if (agenda == QUEST_STATUS_INCOMPLETE || agenda == QUEST_STATUS_COMPLETE)
        return true;

    if (agenda != QUEST_STATUS_REWARDED)
        return false;

    QuestStatus const pools = player->GetQuestStatus(QUEST_THE_POOLS_OF_YOUTH_H);
    return pools == QUEST_STATUS_NONE || pools == QUEST_STATUS_INCOMPLETE || pools == QUEST_STATUS_COMPLETE;
}

// 56112 Kang Bramblestaff - 30129 The Mogu Agenda (Horde). On MoP taking 30129 sends Kang along (58206, summoned by
// 110110 / 110111); that Kang takes 30129, gives 30128 The Pools of Youth and has a word at the pools.
// DC: no source scripts this: nothing in the 5.4.8 dump casts 110110 or 110111, and LoA only looks for 58206 at the
// pools. Taking 30129 here sends 58206 after the player, seen by that player only, once its template is imported; a
// player who lost him on the way can ask here for another.
// Gossip only: no GetAI, so the creature keeps the AI the import gives it.
class npc_krasarang_kang_bramblestaff : public CreatureScript
{
public:
    npc_krasarang_kang_bramblestaff() : CreatureScript("npc_krasarang_kang_bramblestaff") { }

    static bool CanSendFollower(Player* player)
    {
        return IsTemplateKnown(NPC_KANG_BRAMBLESTAFF_FOLLOWER) && NeedsKang(player)
            && !HasOwnSummonNear(player, NPC_KANG_BRAMBLESTAFF_FOLLOWER, KANG_SEARCH_RANGE);
    }

    static void SendFollower(Player* player, Creature* kang)
    {
        if (CanSendFollower(player))
            player->SummonCreature(NPC_KANG_BRAMBLESTAFF_FOLLOWER, kang->GetPosition(), TEMPSUMMON_TIMED_DESPAWN,
                KANG_DESPAWN_MS, 0, nullptr, true);
    }

    bool OnQuestAccept(Player* player, Creature* creature, Quest const* quest) override
    {
        if (quest->GetQuestId() == QUEST_THE_MOGU_AGENDA)
            SendFollower(player, creature);

        return false;
    }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        player->PrepareGossipMenu(creature, creature->GetGossipMenuId(), true);

        if (CanSendFollower(player))
            AddGossipItemFor(player, GOSSIP_ICON_CHAT, "We got separated. Come with me again.", GOSSIP_SENDER_MAIN,
                ACTION_KANG_FOLLOW);

        SendGossipMenuWithQuests(player, creature);
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 sender, uint32 action) override
    {
        if (sender != GOSSIP_SENDER_MAIN || action != ACTION_KANG_FOLLOW)
            return false;

        CloseGossipMenuFor(player);
        SendFollower(player, creature);
        return true;
    }
};

// 58206 Kang Bramblestaff - 30129 The Mogu Agenda, 30128 The Pools of Youth (Horde). Follows one player, seen by that
// player only, to the Ruins of Dojan and on to the Pools of Youth. On MoP he takes 30129 and gives 30128: the data
// side gives him those quest rows with his template.
// DC: as Mudmug (58341) in the Four Winds, with one change for a longer road: a player on the ground who left him more
// than 60 yards behind finds him at their side again; a player in the air is waited for.
struct npc_krasarang_kang_bramblestaff_follower : public ScriptedAI
{
    npc_krasarang_kang_bramblestaff_follower(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(WorldObject* summoner) override
    {
        Player* player = summoner ? summoner->ToPlayer() : nullptr;
        if (!player)
            return;

        _playerGuid = player->GetGUID();
        me->SetReactState(REACT_PASSIVE);
        me->SetImmuneToAll(true);
        me->GetMotionMaster()->MoveFollow(player, KANG_FOLLOW_DISTANCE, float(M_PI));

        scheduler.Schedule(1s, [this](TaskContext context)
        {
            Player* leader = ObjectAccessor::GetPlayer(*me, _playerGuid);
            if (!leader || !NeedsKang(leader))
            {
                me->DespawnOrUnsummon();
                return;
            }

            if (!me->IsWithinDistInMap(leader, KANG_CATCH_UP_RANGE) && !leader->IsFlying() && !leader->IsInFlight()
                && !leader->GetVehicle())
            {
                Position behind = leader->GetNearPosition(KANG_FOLLOW_DISTANCE, float(M_PI));
                me->NearTeleportTo(behind);
            }

            if (me->GetMotionMaster()->GetCurrentMovementGeneratorType() != FOLLOW_MOTION_TYPE)
                me->GetMotionMaster()->MoveFollow(leader, KANG_FOLLOW_DISTANCE, float(M_PI));

            context.Repeat();
        });
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }

private:
    ObjectGuid _playerGuid;
};

enum KrasarangPoolsOfYouthData
{
    QUEST_THE_POOLS_OF_YOUTH_A              = 30347,
    NPC_SLEEPING_GUARDIAN                   = 58419,
    NPC_BROJAI_PROJECTION                   = 58606,
    GO_WATER_OF_YOUTH                       = 210229,
    ITEM_THE_WATER_OF_YOUTH                 = 78934,
    SPELL_MOGU_RUNE_PRISON                  = 129039,   // staged
    SPELL_COSMETIC_TELEPORT_EFFECT          = 52096,
    GOSSIP_MENU_NA_LEK                      = 13189,
    SAY_NA_LEK_FREED                        = 0,
    SAY_PROJECTION_DEFIANCE                 = 0,
    SAY_PROJECTION_ATTACK                   = 1,
    SAY_KANG_AT_THE_POOLS                   = 0
};

uint32 const GUARDIAN_CORPSE_MS         = 60 * IN_MILLISECONDS;
uint32 const PROJECTION_DESPAWN_MS      = 20 * IN_MILLISECONDS;
uint32 const WATER_OF_YOUTH_DESPAWN_SEC = 60;
float const NA_LEK_EVENT_RANGE          = 50.0f;
Seconds const NA_LEK_RESPAWN_TIME       = 30s;

// LoA's guardiansPos, waterPos and brojaiPos.
Position const SleepingGuardianPos[4] =
{
    { -1157.97f, 494.984f, 60.8149f, 6.22643f },
    { -1112.00f, 496.151f, 61.2683f, 3.18850f },
    { -1109.17f, 536.760f, 61.0410f, 3.15622f },
    { -1158.51f, 537.078f, 61.9583f, 6.22643f }
};

Position const WaterOfYouthPos[17] =
{
    { -1118.24f, 526.908f, 60.3002f, 1.10080f },
    { -1155.48f, 521.648f, 60.2913f, 4.85362f },
    { -1141.55f, 491.727f, 59.9428f, 0.0f },
    { -1149.42f, 525.325f, 59.9428f, 4.85362f },
    { -1144.60f, 497.361f, 60.2956f, 0.0f },
    { -1149.97f, 511.602f, 60.2929f, 4.85362f },
    { -1123.84f, 496.293f, 60.3002f, 0.0f },
    { -1122.19f, 509.057f, 59.9428f, 1.10080f },
    { -1115.11f, 508.597f, 60.2913f, 1.10080f },
    { -1144.28f, 529.139f, 60.2956f, 4.85362f },
    { -1121.62f, 518.418f, 60.2854f, 1.10080f },
    { -1113.86f, 519.984f, 60.2929f, 1.10080f },
    { -1138.75f, 485.215f, 60.2913f, 0.0f },
    { -1144.51f, 517.332f, 60.2854f, 4.85362f },
    { -1132.94f, 495.464f, 60.2854f, 0.0f },
    { -1128.04f, 489.254f, 60.2929f, 0.0f },
    { -1142.42f, 508.441f, 60.3002f, 4.85362f }
};

Position const BrojaiProjectionPos = { -1132.637f, 527.422f, 59.307f, 4.680599f };

static bool IsOnPoolsOfYouth(Player* player)
{
    return player->GetQuestStatus(QUEST_THE_POOLS_OF_YOUTH_A) == QUEST_STATUS_INCOMPLETE
        || player->GetQuestStatus(QUEST_THE_POOLS_OF_YOUTH_H) == QUEST_STATUS_INCOMPLETE;
}

// 55597 Na Lek - 30347 (Alliance) / 30128 (Horde) The Pools of Youth (78934). A player on the quest frees Na Lek from
// his mogu rune prison through gossip menu 13189, whose option the conditions show only with a quest taken. A
// projection of Groundbreaker Brojai (58606) appears and wakes the four Sleeping Guardians (58419). With them dead, Na
// Lek fills the pools with the Water of Youth (210229) and goes back to the water, and a Kang Bramblestaff who came
// along (58206) has a word.
// DC: Disperse (129042, 129043) is not in our Spell.dbc. 58419, 58606 and 210229 are not imported yet, and each part
// plays only once its template exists: without guardians Na Lek is free when the projection leaves, and without the
// water each player on the quest within 50 yards gets The Water of Youth (78934) directly. LoA kept Na Lek away for
// the spawn's 300 s; he is back after 30 s. LoA's freeing line had no player for its $p.
struct npc_na_lek : public ScriptedAI
{
    npc_na_lek(Creature* creature) : ScriptedAI(creature), _summons(me) { }

    void Reset() override
    {
        scheduler.CancelAll();
        _summons.DespawnAll();
        _playerGuid.Clear();
        _projectionGuid.Clear();
        _guardiansAlive = 0;
        _freed = false;

        if (IsSpellKnown(SPELL_MOGU_RUNE_PRISON))
            DoCastSelf(SPELL_MOGU_RUNE_PRISON, true);
        me->SetNpcFlag(UNIT_NPC_FLAG_GOSSIP);

        if (!IsTemplateKnown(NPC_SLEEPING_GUARDIAN))
            return;

        // On the first update rather than while the grid loads.
        scheduler.Schedule(1s, [this](TaskContext /*context*/)
        {
            for (Position const& pos : SleepingGuardianPos)
                me->SummonCreature(NPC_SLEEPING_GUARDIAN, pos, TEMPSUMMON_CORPSE_TIMED_DESPAWN, GUARDIAN_CORPSE_MS);
        });
    }

    void JustSummoned(Creature* summon) override
    {
        _summons.Summon(summon);

        if (summon->GetEntry() == NPC_BROJAI_PROJECTION)
        {
            _projectionGuid = summon->GetGUID();
            summon->CastSpell(summon, SPELL_COSMETIC_TELEPORT_EFFECT, true);
            return;
        }

        if (summon->GetEntry() != NPC_SLEEPING_GUARDIAN)
            return;

        ++_guardiansAlive;
        summon->SetStandState(UNIT_STAND_STATE_SIT);
        summon->SetImmuneToAll(true);
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        if (summon->GetEntry() != NPC_SLEEPING_GUARDIAN || !_guardiansAlive)
            return;

        if (!--_guardiansAlive && !_playerGuid.IsEmpty())
            Free();
    }

    void sGossipSelect(Player* player, uint32 menuId, uint32 /*gossipListId*/) override
    {
        if (menuId != GOSSIP_MENU_NA_LEK)
            return;

        CloseGossipMenuFor(player);

        // A second player can still have the menu open after the first freed him.
        if (!_playerGuid.IsEmpty() || !IsOnPoolsOfYouth(player))
            return;

        StartRelease(player);
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }

private:
    void StartRelease(Player* player)
    {
        _playerGuid = player->GetGUID();
        me->RemoveAurasDueToSpell(SPELL_MOGU_RUNE_PRISON);
        me->RemoveNpcFlag(UNIT_NPC_FLAG_GOSSIP);

        scheduler.Schedule(2s, [this](TaskContext /*context*/)
        {
            me->SetFacingTo(me->GetAngle(&BrojaiProjectionPos));
        });
        scheduler.Schedule(5s, [this](TaskContext /*context*/)
        {
            if (IsTemplateKnown(NPC_BROJAI_PROJECTION))
                me->SummonCreature(NPC_BROJAI_PROJECTION, BrojaiProjectionPos, TEMPSUMMON_TIMED_DESPAWN,
                    PROJECTION_DESPAWN_MS);
        });
        scheduler.Schedule(10s, [this](TaskContext /*context*/)
        {
            SayIfText(ObjectAccessor::GetCreature(*me, _projectionGuid), SAY_PROJECTION_DEFIANCE,
                ObjectAccessor::GetPlayer(*me, _playerGuid));
        });
        scheduler.Schedule(17s, [this](TaskContext /*context*/)
        {
            SayIfText(ObjectAccessor::GetCreature(*me, _projectionGuid), SAY_PROJECTION_ATTACK);
        });
        scheduler.Schedule(18s, [this](TaskContext /*context*/)
        {
            if (Creature* projection = ObjectAccessor::GetCreature(*me, _projectionGuid))
                projection->DespawnOrUnsummon();

            WakeGuardians();
        });
        // Nobody finished the guardians: Na Lek goes back into his prison.
        scheduler.Schedule(2min, [this](TaskContext /*context*/)
        {
            _summons.DespawnAll();
            me->DespawnOrUnsummon(0ms, NA_LEK_RESPAWN_TIME);
        });
    }

    void WakeGuardians()
    {
        if (!_guardiansAlive)
        {
            Free();
            return;
        }

        Player* player = ObjectAccessor::GetPlayer(*me, _playerGuid);
        for (ObjectGuid const& guid : _summons)
        {
            Creature* guardian = ObjectAccessor::GetCreature(*me, guid);
            if (!guardian || guardian->GetEntry() != NPC_SLEEPING_GUARDIAN || !guardian->IsAlive())
                continue;

            guardian->SetImmuneToAll(false);
            guardian->SetStandState(UNIT_STAND_STATE_STAND);
            if (player && guardian->IsAIEnabled)
                guardian->AI()->AttackStart(player);
        }
    }

    void Free()
    {
        if (_freed)
            return;

        _freed = true;
        scheduler.CancelAll();
        SayIfText(me, SAY_NA_LEK_FREED, ObjectAccessor::GetPlayer(*me, _playerGuid));
        FillPools();

        scheduler.Schedule(4s, [this](TaskContext /*context*/)
        {
            SayIfText(me->FindNearestCreature(NPC_KANG_BRAMBLESTAFF_FOLLOWER, NA_LEK_EVENT_RANGE),
                SAY_KANG_AT_THE_POOLS);
        });
        me->DespawnOrUnsummon(6s, NA_LEK_RESPAWN_TIME);
    }

    void FillPools()
    {
        if (sObjectMgr->GetGameObjectTemplate(GO_WATER_OF_YOUTH))
        {
            for (Position const& pos : WaterOfYouthPos)
                me->SummonGameObject(GO_WATER_OF_YOUTH, pos.GetPositionX(), pos.GetPositionY(), pos.GetPositionZ(),
                    pos.GetOrientation(), 0.0f, 0.0f, 0.0f, 0.0f, WATER_OF_YOUTH_DESPAWN_SEC, true,
                    GO_SUMMON_TIMED_DESPAWN);
            return;
        }

        if (!sObjectMgr->GetItemTemplate(ITEM_THE_WATER_OF_YOUTH))
            return;

        for (Player* player : GetPlayersInRange(me, NA_LEK_EVENT_RANGE))
            if (IsOnPoolsOfYouth(player) && !player->HasItemCount(ITEM_THE_WATER_OF_YOUTH))
                player->AddItem(ITEM_THE_WATER_OF_YOUTH, 1);
    }

    SummonList _summons;
    ObjectGuid _playerGuid;
    ObjectGuid _projectionGuid;
    uint32 _guardiansAlive = 0;
    bool _freed = false;
};

enum KrasarangVaeldrinData
{
    QUEST_IMMORTALITY                       = 30348,    // Alliance
    QUEST_THE_WATERS_OF_YOUTH               = 30445,    // Alliance
    NPC_LYALIA_INCURSION                    = 58735,
    NPC_LYALIA_KORJA                        = 58821,
    NPC_LYALIA_DYING                        = 58833,
    NPC_VAELDRIN_SACRIFICE                  = 58970,    // also the objective of 30445
    NPC_IMMORTALITY_CREDIT                  = 58894,
    SAY_VAELDRIN_MOMENT_OF_TRUTH            = 0,
    SAY_VAELDRIN_SCREAM                     = 1,
    SAY_VAELDRIN_THAT_HURT                  = 2,
    SAY_LYALIA_ARE_YOU_OKAY                 = 0,
    SAY_SACRIFICE_SO_LONG                   = 0,
    SAY_SACRIFICE_FOLLY                     = 1,
    SAY_SACRIFICE_THE_WATER                 = 2,
    SAY_SACRIFICE_I_LOVE_YOU                = 3,
    SAY_LYALIA_DYING_FATHER                 = 0
};

uint32 const ACTION_VAELDRIN_IMMORTALITY    = GOSSIP_ACTION_INFO_DEF + 3;
uint32 const ACTION_VAELDRIN_SACRIFICE      = GOSSIP_ACTION_INFO_DEF + 4;
uint32 const VAELDRIN_DOUBLE_DESPAWN_MS     = 60 * IN_MILLISECONDS;    // a safety net; the scene ends first
float const VAELDRIN_LYALIA_RANGE           = 30.0f;

// 58745 Lorekeeper Vaeldrin - 30348 Immortality? (58894) and 30445 The Waters of Youth (58970), Alliance. 30348 at the
// Incursion, with his daughter Lyalia (58735): he drinks the Water of Youth, it burns, and he lives. 30445 at Korja,
// with the wounded Lyalia (58821): Vaeldrin (58970) gives his life to save hers.
// DC: LoA gave the credits at the end of each scene, 32 s and 31 s after the accept; they now come with the accept,
// scene or not, and a player whose quest still lacks its credit can ask Vaeldrin for the scene again. LoA played
// 30348 with a copy of Vaeldrin that the player summoned and that brought this one back at its end, so a copy gone
// early left Vaeldrin hidden; he plays it himself now. The reading pose (5.x emote 483), the ritual (112853) and
// Transfer Life (111849) exist neither on 3.3.5 nor in our Spell.dbc: a kneel and a cast emote stand in. The wounded
// Lyalia of 30445 (58833) is not imported; until she is, Lyalia (58821) stays as she is. LoA's "todo: add phasing"
// (Vaeldrin gone for the player after 30445) is not done here either.
class npc_lorekeeper_vaeldrin : public CreatureScript
{
public:
    npc_lorekeeper_vaeldrin() : CreatureScript("npc_lorekeeper_vaeldrin") { }

    struct npc_lorekeeper_vaeldrinAI : public ScriptedAI
    {
        npc_lorekeeper_vaeldrinAI(Creature* creature) : ScriptedAI(creature) { }

        void Reset() override
        {
            scheduler.CancelAll();
            EndScene();
        }

        void sQuestAccept(Player* player, Quest const* quest) override
        {
            if (quest->GetQuestId() == QUEST_IMMORTALITY || quest->GetQuestId() == QUEST_THE_WATERS_OF_YOUTH)
                Answer(player, quest->GetQuestId());
        }

        // The credit, then the scene where Vaeldrin plays it and plays no other.
        void Answer(Player* player, uint32 questId)
        {
            if (questId == QUEST_IMMORTALITY)
            {
                player->KilledMonsterCredit(NPC_IMMORTALITY_CREDIT);
                PlayImmortality();
            }
            else
            {
                player->KilledMonsterCredit(NPC_VAELDRIN_SACRIFICE);
                PlaySacrifice();
            }
        }

        void UpdateAI(uint32 diff) override
        {
            scheduler.Update(diff);
        }

    private:
        void PlayImmortality()
        {
            Creature* lyalia = me->FindNearestCreature(NPC_LYALIA_INCURSION, VAELDRIN_LYALIA_RANGE);
            if (_scenePlaying || !lyalia)
                return;

            _scenePlaying = true;
            ObjectGuid const vaeldrinGuid = me->GetGUID();
            SayLater(2s, vaeldrinGuid, SAY_VAELDRIN_MOMENT_OF_TRUTH);
            EmoteLater(7s, vaeldrinGuid, EMOTE_ONESHOT_USE_STANDING);
            EmoteLater(12s, vaeldrinGuid, EMOTE_ONESHOT_EAT);
            StandLater(17s, vaeldrinGuid, UNIT_STAND_STATE_KNEEL);
            SayLater(22s, lyalia->GetGUID(), SAY_LYALIA_ARE_YOU_OKAY);
            SayLater(24s, vaeldrinGuid, SAY_VAELDRIN_SCREAM);
            SayLater(34s, vaeldrinGuid, SAY_VAELDRIN_THAT_HURT);
            StandLater(34s, vaeldrinGuid, UNIT_STAND_STATE_STAND);
            scheduler.Schedule(36s, [this](TaskContext /*context*/)
            {
                EndScene();
            });
        }

        void PlaySacrifice()
        {
            Creature* lyalia = me->FindNearestCreature(NPC_LYALIA_KORJA, VAELDRIN_LYALIA_RANGE);
            if (_scenePlaying || !lyalia || !IsTemplateKnown(NPC_VAELDRIN_SACRIFICE))
                return;

            ObjectGuid const sacrificeGuid = AddDouble(me, NPC_VAELDRIN_SACRIFICE);
            Creature* sacrifice = ObjectAccessor::GetCreature(*me, sacrificeGuid);
            if (!sacrifice)
                return;

            _scenePlaying = true;

            // LoA hid Lyalia behind her wounded double, whom Transfer Life brought back.
            ObjectGuid dyingGuid;
            if (IsTemplateKnown(NPC_LYALIA_DYING))
                dyingGuid = AddDouble(lyalia, NPC_LYALIA_DYING);

            Creature* daughter = dyingGuid.IsEmpty() ? lyalia : ObjectAccessor::GetCreature(*me, dyingGuid);
            if (daughter)
                sacrifice->SetFacingToObject(daughter);

            SayIfText(sacrifice, SAY_SACRIFICE_SO_LONG);
            StandLater(5s, sacrificeGuid, UNIT_STAND_STATE_KNEEL);
            SayLater(8s, sacrificeGuid, SAY_SACRIFICE_FOLLY);
            SayLater(13s, sacrificeGuid, SAY_SACRIFICE_THE_WATER);
            SayLater(16s, sacrificeGuid, SAY_SACRIFICE_I_LOVE_YOU);
            StandLater(16s, sacrificeGuid, UNIT_STAND_STATE_STAND);
            EmoteLater(17s, sacrificeGuid, EMOTE_ONESHOT_EAT);
            EmoteLater(22s, sacrificeGuid, EMOTE_ONESHOT_SPELL_CAST_OMNI);
            scheduler.Schedule(29s, [this, dyingGuid](TaskContext /*context*/)
            {
                if (Creature* dying = ObjectAccessor::GetCreature(*me, dyingGuid))
                    dying->RemoveUnitFlag2(UNIT_FLAG2_FEIGN_DEATH);
            });
            SayLater(31s, dyingGuid, SAY_LYALIA_DYING_FATHER);
            scheduler.Schedule(31s, [this, sacrificeGuid](TaskContext /*context*/)
            {
                if (Creature* father = ObjectAccessor::GetCreature(*me, sacrificeGuid))
                    father->KillSelf();
            });
            scheduler.Schedule(36s, [this](TaskContext /*context*/)
            {
                EndScene();
            });
        }

        // Hides the original behind its double, which EndScene takes away again.
        ObjectGuid AddDouble(Creature* original, uint32 entry)
        {
            Creature* twin = original->SummonCreature(entry, original->GetPosition(), TEMPSUMMON_TIMED_DESPAWN,
                VAELDRIN_DOUBLE_DESPAWN_MS);
            if (!twin)
                return ObjectGuid::Empty;

            original->SetVisible(false);
            _hidden.push_back(original->GetGUID());
            _doubles.push_back(twin->GetGUID());
            return twin->GetGUID();
        }

        void SayLater(Milliseconds delay, ObjectGuid speakerGuid, uint8 group)
        {
            scheduler.Schedule(delay, [this, speakerGuid, group](TaskContext /*context*/)
            {
                SayIfText(ObjectAccessor::GetCreature(*me, speakerGuid), group);
            });
        }

        void EmoteLater(Milliseconds delay, ObjectGuid actorGuid, Emote emote)
        {
            scheduler.Schedule(delay, [this, actorGuid, emote](TaskContext /*context*/)
            {
                if (Creature* actor = ObjectAccessor::GetCreature(*me, actorGuid))
                    actor->HandleEmoteCommand(emote);
            });
        }

        void StandLater(Milliseconds delay, ObjectGuid actorGuid, uint8 standState)
        {
            scheduler.Schedule(delay, [this, actorGuid, standState](TaskContext /*context*/)
            {
                if (Creature* actor = ObjectAccessor::GetCreature(*me, actorGuid))
                    actor->SetStandState(standState);
            });
        }

        // Everyone comes back and the doubles go, also when a reset cuts a scene short.
        void EndScene()
        {
            for (ObjectGuid const& guid : _doubles)
                if (Creature* twin = ObjectAccessor::GetCreature(*me, guid))
                    twin->DespawnOrUnsummon();

            for (ObjectGuid const& guid : _hidden)
                if (Creature* original = ObjectAccessor::GetCreature(*me, guid))
                    original->SetVisible(true);

            _doubles.clear();
            _hidden.clear();
            _scenePlaying = false;
        }

        GuidVector _hidden;
        GuidVector _doubles;
        bool _scenePlaying = false;
    };

    static bool LacksCredit(Player* player, uint32 questId)
    {
        uint32 const credit = questId == QUEST_IMMORTALITY ? NPC_IMMORTALITY_CREDIT : NPC_VAELDRIN_SACRIFICE;
        return player->GetQuestStatus(questId) == QUEST_STATUS_INCOMPLETE
            && !player->GetReqKillOrCastCurrentCount(questId, credit);
    }

    // Vaeldrin only gives quests: the core's own quest menu unless a quest lacks its credit.
    bool OnGossipHello(Player* player, Creature* creature) override
    {
        bool const immortality = LacksCredit(player, QUEST_IMMORTALITY);
        bool const sacrifice = LacksCredit(player, QUEST_THE_WATERS_OF_YOUTH);
        if (!immortality && !sacrifice)
            return false;

        player->PrepareGossipMenu(creature, creature->GetGossipMenuId(), true);

        if (immortality)
            AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Go on, drink the water.", GOSSIP_SENDER_MAIN,
                ACTION_VAELDRIN_IMMORTALITY);
        if (sacrifice)
            AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Lyalia needs you. Save her.", GOSSIP_SENDER_MAIN,
                ACTION_VAELDRIN_SACRIFICE);

        SendGossipMenuWithQuests(player, creature);
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 sender, uint32 action) override
    {
        if (sender != GOSSIP_SENDER_MAIN
            || (action != ACTION_VAELDRIN_IMMORTALITY && action != ACTION_VAELDRIN_SACRIFICE))
            return false;

        CloseGossipMenuFor(player);

        uint32 const questId = action == ACTION_VAELDRIN_IMMORTALITY ? QUEST_IMMORTALITY : QUEST_THE_WATERS_OF_YOUTH;
        if (!LacksCredit(player, questId))
            return true;

        if (auto* ai = dynamic_cast<npc_lorekeeper_vaeldrinAI*>(creature->AI()))
            ai->Answer(player, questId);
        return true;
    }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_lorekeeper_vaeldrinAI(creature);
    }
};

// The combat AIs below serve no quest. LoA's timers; a staged spell's event is scheduled only once Spell.dbc has it.
enum KrasarangCombatSpells
{
    SPELL_BELLOWING_RAGE                    = 124297,
    SPELL_RUSHING_CHARGE                    = 124302,
    SPELL_YAUNGOL_STOMP                     = 124289,
    SPELL_SHADOW_BOLT                       = 125212,
    SPELL_VOIDCLOUD                         = 125241,
    SPELL_WINDSONG                          = 125373,
    SPELL_JAW_SNAP                          = 118990,   // staged
    SPELL_ANCIENT_POISON                    = 111826,   // staged
    SPELL_RUNE_OF_SUFFERING                 = 128964,   // staged
    SPELL_DARK_MENDING                      = 16588,
    SPELL_RAGE_OF_ELDERS                    = 129427,   // staged
    SPELL_VICE_CLAW                         = 117372,   // staged
    SPELL_SCUTTLE                           = 117380,
    SPELL_HAMMER_OF_WRATH                   = 79971,
    SPELL_SUNDER_ARMOR                      = 11971,
    SPELL_SHOCKWAVE                         = 129018,   // staged
    SPELL_LEAP_OF_VICTORY                   = 129017,   // staged
    SPELL_ENRAGE                            = 129016,   // staged
    SPELL_SAVAGE_STRIKES                    = 119569,
    SPELL_LANGUOR                           = 129793,   // staged
    SPELL_WAVE_OF_DESPAIR                   = 130153,   // staged
    SPELL_GIFT_OF_CHI_JI                    = 129929,
    SPELL_HEALING_SONG_OF_THE_SINGER        = 131990,
    SPELL_WRATH_OF_CHI_JI                   = 129917    // staged
};

enum KrasarangCombatEvents
{
    EVENT_BELLOWING_RAGE                    = 1,
    EVENT_RUSHING_CHARGE,
    EVENT_YAUNGOL_STOMP,
    EVENT_SHADOW_BOLT,
    EVENT_VOIDCLOUD,
    EVENT_WINDSONG,
    EVENT_JAW_SNAP,
    EVENT_ANCIENT_POISON,
    EVENT_RUNE_OF_SUFFERING,
    EVENT_DARK_MENDING,
    EVENT_RAGE_OF_ELDERS,
    EVENT_VICE_CLAW,
    EVENT_HAMMER_OF_WRATH,
    EVENT_SUNDER_ARMOR,
    EVENT_SHOCKWAVE,
    EVENT_LEAP_OF_VICTORY,
    EVENT_SAVAGE_STRIKES,
    EVENT_LANGUOR,
    EVENT_WAVE_OF_DESPAIR,
    EVENT_GIFT_OF_CHI_JI,
    EVENT_HEALING_SONG,
    EVENT_WRATH_OF_CHI_JI
};

int32 const NAHASSA_HEALTH_PCT          = 25;       // LoA's 429970 of the 5.4.8 Nahassa's 1719880
int32 const SCUTTLE_HEALTH_PCT          = 31;
int32 const ENFORCER_ENRAGE_HEALTH_PCT  = 51;
float const DARK_MENDING_RANGE          = 40.0f;

// 50331 Go-Kan, a rare. He sits until a fight.
// DC: LoA aimed Bellowing Rage and Yaungol Stomp at the top threat target; both spells target their caster.
struct npc_go_kan : public ScriptedAI
{
    npc_go_kan(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        events.Reset();
        me->SetStandState(UNIT_STAND_STATE_SIT);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        me->SetStandState(UNIT_STAND_STATE_STAND);
        events.ScheduleEvent(EVENT_BELLOWING_RAGE, 8s);
        events.ScheduleEvent(EVENT_RUSHING_CHARGE, 17s);
        events.ScheduleEvent(EVENT_YAUNGOL_STOMP, 25s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_BELLOWING_RAGE:
                    DoCastSelf(SPELL_BELLOWING_RAGE);
                    events.ScheduleEvent(EVENT_BELLOWING_RAGE, 50s);
                    break;
                case EVENT_RUSHING_CHARGE:
                    DoCastVictim(SPELL_RUSHING_CHARGE);
                    events.ScheduleEvent(EVENT_RUSHING_CHARGE, 40s);
                    break;
                case EVENT_YAUNGOL_STOMP:
                    DoCastSelf(SPELL_YAUNGOL_STOMP);
                    events.ScheduleEvent(EVENT_YAUNGOL_STOMP, 65s);
                    break;
                default:
                    break;
            }
        }

        DoMeleeAttackIfReady();
    }
};

// 50340 Gaarn the Toxic, a rare: the 5.4.8 dump gives him LoA's script for Kang the Soul Thief (50349, Vale of
// Eternal Blossoms), which the Vale's port reuses from here.
struct npc_kang_the_soul_thief : public ScriptedAI
{
    npc_kang_the_soul_thief(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        events.Reset();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_SHADOW_BOLT, 4500ms, 12s);
        events.ScheduleEvent(EVENT_VOIDCLOUD, 8500ms);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_SHADOW_BOLT:
                    DoCastVictim(SPELL_SHADOW_BOLT);
                    events.ScheduleEvent(EVENT_SHADOW_BOLT, 6s, 13500ms);
                    break;
                case EVENT_VOIDCLOUD:
                    DoCastVictim(SPELL_VOIDCLOUD);
                    events.ScheduleEvent(EVENT_VOIDCLOUD, 9500ms, 18s);
                    break;
                default:
                    break;
            }
        }

        DoMeleeAttackIfReady();
    }
};

// 50388 Torik-Ethis, a rare.
// DC: Windsong only. Blade Fury (125370) would do no harm: the spell its aura triggers (125372) has no effect in our
// Spell.dbc. Tornado (125398) summons 64267, which is not imported, and its aura 131693 is not in Spell.dbc.
struct npc_torik_ethis : public ScriptedAI
{
    npc_torik_ethis(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        events.Reset();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_WINDSONG, 32s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (events.ExecuteEvent() == EVENT_WINDSONG)
        {
            DoCastSelf(SPELL_WINDSONG);
            events.ScheduleEvent(EVENT_WINDSONG, 32s);
        }

        DoMeleeAttackIfReady();
    }
};

// 60203 Nahassa. She lies dying at a quarter of her health, which does not come back.
// DC: the dying look (116342, 116348) and Feverish Deathbite (116343) are not in our Spell.dbc; Jaw Snap (staged) and
// melee.
struct npc_nahassa : public ScriptedAI
{
    npc_nahassa(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        events.Reset();
        me->SetRegeneratingHealth(false);
        me->SetHealth(me->CountPctFromMaxHealth(NAHASSA_HEALTH_PCT));
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        if (IsSpellKnown(SPELL_JAW_SNAP))
            events.ScheduleEvent(EVENT_JAW_SNAP, 0ms);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (events.ExecuteEvent() == EVENT_JAW_SNAP)
        {
            DoCastVictim(SPELL_JAW_SNAP);
            events.ScheduleEvent(EVENT_JAW_SNAP, 10s, 14s);
        }

        DoMeleeAttackIfReady();
    }
};

// 58377 Krasari Tormentor.
// DC: Tormentor's Slash (128954) is not in our Spell.dbc; Ancient Poison (staged) and melee.
struct npc_krasari_tormentor : public ScriptedAI
{
    npc_krasari_tormentor(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        events.Reset();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        if (IsSpellKnown(SPELL_ANCIENT_POISON))
            events.ScheduleEvent(EVENT_ANCIENT_POISON, 3s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (events.ExecuteEvent() == EVENT_ANCIENT_POISON)
        {
            DoCastVictim(SPELL_ANCIENT_POISON);
            events.ScheduleEvent(EVENT_ANCIENT_POISON, 9s, 13500ms);
        }

        DoMeleeAttackIfReady();
    }
};

// 65598 Krasari Runekeeper.
// DC: LoA mended the Krasari or Chi-Ji creature with the lowest health within 80 yards, even at full health; Dark
// Mending now goes to a wounded friend in combat within its 40 yards, and waits for one.
struct npc_krasari_runekeeper : public ScriptedAI
{
    npc_krasari_runekeeper(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        events.Reset();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        if (IsSpellKnown(SPELL_ANCIENT_POISON))
            events.ScheduleEvent(EVENT_ANCIENT_POISON, 3s);
        if (IsSpellKnown(SPELL_RUNE_OF_SUFFERING))
            events.ScheduleEvent(EVENT_RUNE_OF_SUFFERING, 6500ms);
        events.ScheduleEvent(EVENT_DARK_MENDING, 13s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_ANCIENT_POISON:
                    DoCastVictim(SPELL_ANCIENT_POISON);
                    events.ScheduleEvent(EVENT_ANCIENT_POISON, 9s, 13500ms);
                    break;
                case EVENT_RUNE_OF_SUFFERING:
                    DoCastVictim(SPELL_RUNE_OF_SUFFERING);
                    events.ScheduleEvent(EVENT_RUNE_OF_SUFFERING, 15500ms, 25s);
                    break;
                case EVENT_DARK_MENDING:
                    if (Unit* friendly = DoSelectLowestHpFriendly(DARK_MENDING_RANGE))
                        DoCast(friendly, SPELL_DARK_MENDING);
                    events.ScheduleEvent(EVENT_DARK_MENDING, 13s, 21s);
                    break;
                default:
                    break;
            }
        }

        DoMeleeAttackIfReady();
    }
};

// 58881 Viseclaw Scuttler. Below 31% health it casts Scuttle! once, for more speed and attack speed.
struct npc_viceclaw_scuttler : public ScriptedAI
{
    npc_viceclaw_scuttler(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        events.Reset();
        _scuttled = false;
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        if (IsSpellKnown(SPELL_RAGE_OF_ELDERS))
            events.ScheduleEvent(EVENT_RAGE_OF_ELDERS, 3s);
        if (IsSpellKnown(SPELL_VICE_CLAW))
            events.ScheduleEvent(EVENT_VICE_CLAW, 5500ms, 12s);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/,
        SpellSchoolMask /*damageSchoolMask*/) override
    {
        if (_scuttled || !me->HealthBelowPctDamaged(SCUTTLE_HEALTH_PCT, damage))
            return;

        _scuttled = true;
        DoCastSelf(SPELL_SCUTTLE, true);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_RAGE_OF_ELDERS:
                    DoCastSelf(SPELL_RAGE_OF_ELDERS);
                    events.ScheduleEvent(EVENT_RAGE_OF_ELDERS, 14500ms);
                    break;
                case EVENT_VICE_CLAW:
                    DoCastVictim(SPELL_VICE_CLAW);
                    events.ScheduleEvent(EVENT_VICE_CLAW, 10500ms, 17s);
                    break;
                default:
                    break;
            }
        }

        DoMeleeAttackIfReady();
    }

private:
    bool _scuttled = false;
};

// 58850 Sunwalker Scout.
// DC: Consecration (79966) and Avenger's Shield (79965) are not in our Spell.dbc; Hammer of Wrath and melee.
struct npc_sunwalker_scout : public ScriptedAI
{
    npc_sunwalker_scout(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        events.Reset();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_HAMMER_OF_WRATH, 4500ms, 12s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (events.ExecuteEvent() == EVENT_HAMMER_OF_WRATH)
        {
            DoCastVictim(SPELL_HAMMER_OF_WRATH);
            events.ScheduleEvent(EVENT_HAMMER_OF_WRATH, 4500ms, 12s);
        }

        DoMeleeAttackIfReady();
    }
};

// 58068 Dojani Surveyor.
struct npc_dojani_surveyor : public ScriptedAI
{
    npc_dojani_surveyor(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        events.Reset();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_SUNDER_ARMOR, 4500ms, 13s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (events.ExecuteEvent() == EVENT_SUNDER_ARMOR)
        {
            DoCastVictim(SPELL_SUNDER_ARMOR);
            events.ScheduleEvent(EVENT_SUNDER_ARMOR, 8500ms, 19500ms);
        }

        DoMeleeAttackIfReady();
    }
};

// 65626 Dojani Enforcer. Below 51% health it enrages once.
struct npc_dojani_enforcer : public ScriptedAI
{
    npc_dojani_enforcer(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        events.Reset();
        _enraged = false;
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        if (IsSpellKnown(SPELL_SHOCKWAVE))
            events.ScheduleEvent(EVENT_SHOCKWAVE, 4500ms);
        if (IsSpellKnown(SPELL_LEAP_OF_VICTORY))
            events.ScheduleEvent(EVENT_LEAP_OF_VICTORY, 8500ms, 18s);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/,
        SpellSchoolMask /*damageSchoolMask*/) override
    {
        if (_enraged || !me->HealthBelowPctDamaged(ENFORCER_ENRAGE_HEALTH_PCT, damage))
            return;

        _enraged = true;
        if (IsSpellKnown(SPELL_ENRAGE))
            DoCastSelf(SPELL_ENRAGE, true);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_SHOCKWAVE:
                    DoCastSelf(SPELL_SHOCKWAVE);
                    events.ScheduleEvent(EVENT_SHOCKWAVE, 12s);
                    break;
                case EVENT_LEAP_OF_VICTORY:
                    if (Unit* target = SelectTarget(SelectTargetMethod::MaxDistance, 0))
                        DoCast(target, SPELL_LEAP_OF_VICTORY);
                    events.ScheduleEvent(EVENT_LEAP_OF_VICTORY, 8500ms, 18s);
                    break;
                default:
                    break;
            }
        }

        DoMeleeAttackIfReady();
    }

private:
    bool _enraged = false;
};

// 58273 Riverblade Slayer.
struct npc_riverblade_slayer : public ScriptedAI
{
    npc_riverblade_slayer(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        events.Reset();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_SAVAGE_STRIKES, 4500ms, 13s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (events.ExecuteEvent() == EVENT_SAVAGE_STRIKES)
        {
            DoCastVictim(SPELL_SAVAGE_STRIKES);
            events.ScheduleEvent(EVENT_SAVAGE_STRIKES, 8500ms, 19500ms);
        }

        DoMeleeAttackIfReady();
    }
};

// 65873 Source of Despair. Both its spells are staged; until then it fights in melee.
struct npc_source_of_despair : public ScriptedAI
{
    npc_source_of_despair(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        events.Reset();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        if (IsSpellKnown(SPELL_LANGUOR))
            events.ScheduleEvent(EVENT_LANGUOR, 4500ms, 17s);
        if (IsSpellKnown(SPELL_WAVE_OF_DESPAIR))
            events.ScheduleEvent(EVENT_WAVE_OF_DESPAIR, 10s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_LANGUOR:
                    DoCastVictim(SPELL_LANGUOR);
                    events.ScheduleEvent(EVENT_LANGUOR, 8500ms, 19500ms);
                    break;
                case EVENT_WAVE_OF_DESPAIR:
                    DoCastSelf(SPELL_WAVE_OF_DESPAIR);
                    events.ScheduleEvent(EVENT_WAVE_OF_DESPAIR, 10s);
                    break;
                default:
                    break;
            }
        }

        DoMeleeAttackIfReady();
    }
};

// 60616 Child of Chi-Ji.
// DC: Beak Stab (129081) is left out: its damage spell (129083) is not in our Spell.dbc, and LoA aimed it with
// PrepareChanneledCast, which AzerothCore does not have.
struct npc_child_of_chi_ji_krasarang : public ScriptedAI
{
    npc_child_of_chi_ji_krasarang(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        events.Reset();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_GIFT_OF_CHI_JI, 4s);
        events.ScheduleEvent(EVENT_HEALING_SONG, 15s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_GIFT_OF_CHI_JI:
                    DoCastSelf(SPELL_GIFT_OF_CHI_JI);
                    events.ScheduleEvent(EVENT_GIFT_OF_CHI_JI, 13500ms);
                    break;
                case EVENT_HEALING_SONG:
                    DoCastSelf(SPELL_HEALING_SONG_OF_THE_SINGER);
                    events.ScheduleEvent(EVENT_HEALING_SONG, 15s, 25s);
                    break;
                default:
                    break;
            }
        }

        DoMeleeAttackIfReady();
    }
};

// 60601 Student of Chi-Ji.
// DC: LoA's Blessing of Chi-Ji cast 129929, Gift of Chi-Ji, at the weakest friend; that spell only ever lands on its
// caster, so the blessing was a second gift for the Student itself and is left out.
struct npc_student_of_chi_ji : public ScriptedAI
{
    npc_student_of_chi_ji(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        events.Reset();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_GIFT_OF_CHI_JI, 4s);
        if (IsSpellKnown(SPELL_WRATH_OF_CHI_JI))
            events.ScheduleEvent(EVENT_WRATH_OF_CHI_JI, 4500ms, 15s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_GIFT_OF_CHI_JI:
                    DoCastSelf(SPELL_GIFT_OF_CHI_JI);
                    events.ScheduleEvent(EVENT_GIFT_OF_CHI_JI, 13500ms);
                    break;
                case EVENT_WRATH_OF_CHI_JI:
                    DoCastVictim(SPELL_WRATH_OF_CHI_JI);
                    events.ScheduleEvent(EVENT_WRATH_OF_CHI_JI, 4500ms, 15s);
                    break;
                default:
                    break;
            }
        }

        DoMeleeAttackIfReady();
    }
};
}

void AddSC_dc_pandaria_krasarang_wilds()
{
    using namespace DCPandaria;

    RegisterCreatureAI(npc_stoneplow_envoy);
    RegisterCreatureAI(npc_zhus_watch_courier);
    new npc_krasarang_wilds_lyalia();
    RegisterCreatureAI(npc_groundbreaker_brojai);
    new npc_krasarang_kang_bramblestaff();
    RegisterCreatureAI(npc_krasarang_kang_bramblestaff_follower);
    RegisterCreatureAI(npc_na_lek);
    new npc_lorekeeper_vaeldrin();
    RegisterCreatureAI(npc_go_kan);
    RegisterCreatureAI(npc_kang_the_soul_thief);
    RegisterCreatureAI(npc_torik_ethis);
    RegisterCreatureAI(npc_nahassa);
    RegisterCreatureAI(npc_krasari_tormentor);
    RegisterCreatureAI(npc_krasari_runekeeper);
    RegisterCreatureAI(npc_viceclaw_scuttler);
    RegisterCreatureAI(npc_sunwalker_scout);
    RegisterCreatureAI(npc_dojani_surveyor);
    RegisterCreatureAI(npc_dojani_enforcer);
    RegisterCreatureAI(npc_riverblade_slayer);
    RegisterCreatureAI(npc_source_of_despair);
    RegisterCreatureAI(npc_child_of_chi_ji_krasarang);
    RegisterCreatureAI(npc_student_of_chi_ji);
}
