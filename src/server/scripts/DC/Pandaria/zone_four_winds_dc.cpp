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
 * Valley of the Four Winds (map 870, zone 5805) quest scripts.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8 (src/server/scripts/Pandaria/zone_valley_of_the_four_winds.cpp at
 * 02665d9f), limited to what an imported release-1 quest needs. LoA is GPL-2.0-or-later; its copyright holders are
 * listed in its THANKS.md. The ScriptNames are LoA's, except for the ones marked (DC): DC bindings for quests that no
 * source scripts, or whose LoA script lives on a creature we cannot import.
 *
 *   npc_q29982                                  57120 57121 57122 57123  29982 Evacuation Orders
 *                                               57124 57126 57127 57134
 *   spell_vfw_throw_orange_painted_turnip (DC)  106266                   29947 Crouching Carrot, Hidden Turnip
 *   spell_vfw_li_li_day_off (DC)                106276                   29950 Li Li's Day Off
 *   spell_gen_gather_muddy_water                106309                   29951 Muddy Water
 *   spell_vfw_breaking_barrel                   108817                   30077 Barrels, Man
 *   npc_vfw_unbarreled_pandaren                 57681                    30077 Barrels, Man
 *   npc_vfw_mudmug (DC)                         56474                    30172 Barreling Along
 *   npc_vfw_mudmug_follower (DC)                58341                    30172 Barreling Along
 *   spell_vfw_apply_mask                        115092                   30623 The Mantidote
 *   npc_vfw_ik_thik_wing_commander              56723                    30623 The Mantidote
 *   npc_vfw_manifestation_of_fear               59874                    30623 The Mantidote
 *
 * Where this differs from LoA, a "DC:" comment says what and why.
 */

#include "CreatureScript.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "QuestDef.h"
#include "Random.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "TemporarySummon.h"
#include "pandaria_script_helpers.h"
#include <algorithm>
#include <cmath>
#include <initializer_list>
#include <list>
#include <unordered_map>

namespace DCPandaria
{
enum EvacuationOrdersData
{
    QUEST_EVACUATION_ORDERS             = 29982,

    NPC_WEI_BLACKSOIL                   = 57120,
    NPC_FENG_SPADEPAW                   = 57121,
    NPC_SHU_LI_SPADEPAW                 = 57122,
    NPC_HAIYUN_GREENTILL                = 57123,
    NPC_YING_GREENTILL                  = 57124,
    NPC_HUIZHONG_GREENTILL              = 57125,
    NPC_ZHANG_MARLFUR                   = 57126,
    NPC_MIA_MARLFUR                     = 57127,
    NPC_IKTHIK_AMBUSHER                 = 57134,

    // The doubles that play each family's answer (LoA's *_SUM entries)
    NPC_WEI_BLACKSOIL_DOUBLE            = 57155,
    NPC_HAIYUN_GREENTILL_DOUBLE         = 57161,
    NPC_YING_GREENTILL_DOUBLE           = 57162,
    NPC_HUIZHONG_GREENTILL_DOUBLE       = 57163,
    NPC_ZHANG_MARLFUR_DOUBLE            = 57183,

    NPC_TEXT_WEI                        = 18832,
    NPC_TEXT_WEI_AMBUSH_CLEARED         = 18833,
    GOSSIP_OPTION_EVACUATION_ORDERS     = 0,    // "Loon Mai has issued evacuation orders." and its kin
    GOSSIP_OPTION_WEI_LETS_GO           = 1,    // "Yes, they're right here. Let's go."

    SAY_WEI_ORDERS                      = 0,
    SAY_WEI_AMBUSH                      = 1,
    SAY_WEI_AMBUSH_CLEARED              = 2,
    SAY_SHU_LI_ORDERS                   = 0,
    SAY_SHU_LI_PACKING                  = 1,
    SAY_FENG_ORDERS                     = 0,
    SAY_WEI_DOUBLE_PACK_UP              = 0,
    SAY_HAIYUN_DOUBLE_WE_WILL_LEAVE     = 0,
    SAY_HAIYUN_DOUBLE_GATHER_THINGS     = 1,
    SAY_HAIYUN_DOUBLE_I_DONT_KNOW       = 2,
    SAY_HAIYUN_DOUBLE_ARE_YOU           = 3,
    SAY_YING_DOUBLE_OH_HONEY            = 0,
    SAY_HUIZHONG_DOUBLE_NICE_PERSON     = 0,
    SAY_ZHANG_DOUBLE_SIGHS              = 0,
    SAY_ZHANG_DOUBLE_A_FARMER           = 1,
    SAY_ZHANG_DOUBLE_OUR_LAND           = 2,
    SAY_ZHANG_DOUBLE_I_WILL_NOT         = 3,
    SAY_ZHANG_DOUBLE_WE_CAN_PROTECT     = 4,

    DATA_AMBUSH_TARGET                  = 1,    // Wei -> ambusher: the player it is sent at
    DATA_AMBUSH_CLEARED                 = 2     // ambusher -> Wei: that player killed it
};

uint32 const ACTION_EVACUATION_ORDERS   = GOSSIP_ACTION_INFO_DEF + 1;
uint32 const ACTION_WEI_LETS_GO         = GOSSIP_ACTION_INFO_DEF + 2;
uint32 const AMBUSHER_DESPAWN_MS        = 25000;
uint32 const FAMILY_DOUBLE_DESPAWN_MS   = 60000;    // a safety net: the longest scene ends after 29 seconds
float const FAMILY_RANGE                = 15.0f;
float const HUIZHONG_RANGE              = 20.0f;    // LoA's: the son stands farther off than the rest of a family
Position const AmbusherSpawnPos         = { -318.643f, 2377.642f, 140.410f, 2.3762f };

// LoA's points for the doubles of 29982: Wei leaves the farm, the Greentills head down the road, Zhang paces.
Position const WeiLeavePoint1           = { -326.190f, 2393.927f, 140.406f, 0.0f };
Position const WeiLeavePoint2           = { -309.222f, 2400.113f, 140.223f, 0.0f };
Position const HuizhongGatherPoint      = { -374.923f, 2051.632f, 126.114f, 0.0f };
Position const HaiyunLeavePoint         = { -369.885f, 2013.500f, 125.777f, 0.0f };
Position const YingLeavePoint           = { -369.963f, 2007.283f, 125.334f, 0.0f };
Position const HuizhongLeavePoint       = { -366.897f, 1996.729f, 125.218f, 0.0f };
Position const ZhangPacePoint           = { -335.536f, 2069.130f, 119.780f, 0.0f };

// The quest has one objective per family; either member of a family gives it.
static uint32 GetEvacuationCredit(uint32 entry)
{
    switch (entry)
    {
        case NPC_WEI_BLACKSOIL:
            return NPC_WEI_BLACKSOIL;
        case NPC_FENG_SPADEPAW:
        case NPC_SHU_LI_SPADEPAW:
            return NPC_FENG_SPADEPAW;
        case NPC_HAIYUN_GREENTILL:
        case NPC_YING_GREENTILL:
            return NPC_HAIYUN_GREENTILL;
        case NPC_ZHANG_MARLFUR:
        case NPC_MIA_MARLFUR:
            return NPC_ZHANG_MARLFUR;
        default:
            return 0;
    }
}

static bool NeedsEvacuationCredit(Player* player, uint32 credit)
{
    return credit && player->GetQuestStatus(QUEST_EVACUATION_ORDERS) == QUEST_STATUS_INCOMPLETE
        && !player->GetReqKillOrCastCurrentCount(QUEST_EVACUATION_ORDERS, credit);
}

// 57120 Wei Blacksoil, 57121 Feng Spadepaw, 57122 Shu-Li Spadepaw, 57123 Haiyun Greentill, 57124 Ying Greentill,
// 57126 Zhang Marlfur, 57127 Mia Marlfur, 57134 Ik'thik Ambusher - 29982 Evacuation Orders (57120, 57121, 57123,
// 57126). Each family is told to leave. Wei only listens once the player has killed the Ik'thik Ambusher that jumps
// them at Wei's farm. Wei, the Greentills and Zhang answer with LoA's scenes: the family members hide while doubles
// (57155, 57161-57163, 57183) say their lines and walk off, then come back.
//
// DC: LoA summoned the doubles through spells 107515-107546, which are not in our Spell.dbc; they are summoned here
// directly, and a scene plays only when all its doubles' templates exist. The credit comes straight from the gossip,
// scene or not. The ambusher's Swift Ambush (118355) and Slit Throat (118370) are not in our Spell.dbc either; it
// fights in melee.
class npc_q29982 : public CreatureScript
{
public:
    npc_q29982() : CreatureScript("npc_q29982") { }

    struct npc_q29982AI : public ScriptedAI
    {
        npc_q29982AI(Creature* creature) : ScriptedAI(creature) { }

        void Reset() override
        {
            scheduler.CancelAll();
            _pendingAmbushes.clear();
            EndScene();
        }

        // Wei: Wei packs up and walks off the farm.
        void PlayWeiDeparture(Player* player)
        {
            if (!me->IsVisible() || !TemplatesExist({ NPC_WEI_BLACKSOIL_DOUBLE }))
                return;

            ObjectGuid const weiGuid = AddDouble(me, NPC_WEI_BLACKSOIL_DOUBLE);
            if (!weiGuid)
                return;

            if (Creature* wei = ObjectAccessor::GetCreature(*me, weiGuid))
            {
                wei->SetFacingToObject(player);
                SayIfText(wei, SAY_WEI_DOUBLE_PACK_UP);
            }

            MoveDouble(3s, weiGuid, WeiLeavePoint1);
            MoveDouble(6s, weiGuid, WeiLeavePoint2);
            scheduler.Schedule(9s, [this, weiGuid](TaskContext /*context*/) { Despawn(weiGuid); });
            scheduler.Schedule(19s, [this](TaskContext /*context*/) { EndScene(); });
        }

        // Haiyun or Ying: the Greentills agree to leave and head down the road with their son.
        void PlayGreentillDeparture(Player* player)
        {
            Creature* haiyun = me->GetEntry() == NPC_HAIYUN_GREENTILL ? me
                : me->FindNearestCreature(NPC_HAIYUN_GREENTILL, FAMILY_RANGE);
            Creature* ying = me->GetEntry() == NPC_YING_GREENTILL ? me
                : me->FindNearestCreature(NPC_YING_GREENTILL, FAMILY_RANGE);
            Creature* huizhong = me->FindNearestCreature(NPC_HUIZHONG_GREENTILL, HUIZHONG_RANGE);
            if (!haiyun || !ying || !huizhong || !haiyun->IsVisible() || !ying->IsVisible() || !huizhong->IsVisible()
                || !TemplatesExist({ NPC_HAIYUN_GREENTILL_DOUBLE, NPC_YING_GREENTILL_DOUBLE,
                    NPC_HUIZHONG_GREENTILL_DOUBLE }))
                return;

            ObjectGuid const playerGuid = player->GetGUID();
            ObjectGuid const yingGuid = AddDouble(ying, NPC_YING_GREENTILL_DOUBLE);
            ObjectGuid const haiyunGuid = AddDouble(haiyun, NPC_HAIYUN_GREENTILL_DOUBLE);
            ObjectGuid const huizhongGuid = AddDouble(huizhong, NPC_HUIZHONG_GREENTILL_DOUBLE);
            if (!yingGuid || !haiyunGuid || !huizhongGuid)
            {
                EndScene();
                return;
            }

            if (Creature* twin = ObjectAccessor::GetCreature(*me, haiyunGuid))
            {
                twin->SetFacingToObject(player);
                SayIfText(twin, SAY_HAIYUN_DOUBLE_WE_WILL_LEAVE);
            }

            scheduler.Schedule(3s, [this, haiyunGuid, yingGuid](TaskContext /*context*/)
            {
                Creature* twin = ObjectAccessor::GetCreature(*me, haiyunGuid);
                Creature* wife = ObjectAccessor::GetCreature(*me, yingGuid);
                if (twin && wife)
                    twin->SetFacingToObject(wife);
                SayIfText(twin, SAY_HAIYUN_DOUBLE_GATHER_THINGS);
            });
            MoveDouble(3s, huizhongGuid, HuizhongGatherPoint);
            SayLater(6s, yingGuid, SAY_YING_DOUBLE_OH_HONEY, ObjectGuid::Empty);
            SayLater(9s, huizhongGuid, SAY_HUIZHONG_DOUBLE_NICE_PERSON, playerGuid);
            SayLater(12s, haiyunGuid, SAY_HAIYUN_DOUBLE_I_DONT_KNOW, ObjectGuid::Empty);
            scheduler.Schedule(15s, [this, haiyunGuid, playerGuid](TaskContext /*context*/)
            {
                Creature* twin = ObjectAccessor::GetCreature(*me, haiyunGuid);
                Player* target = ObjectAccessor::GetPlayer(*me, playerGuid);
                if (twin && target)
                    twin->SetFacingToObject(target);
                SayIfText(twin, SAY_HAIYUN_DOUBLE_ARE_YOU);
            });
            MoveDouble(18s, haiyunGuid, HaiyunLeavePoint);
            MoveDouble(18s, yingGuid, YingLeavePoint);
            MoveDouble(19s, huizhongGuid, HuizhongLeavePoint);
            scheduler.Schedule(29s, [this](TaskContext /*context*/) { EndScene(); });
        }

        // Zhang or Mia: Zhang paces and refuses to leave the land.
        void PlayMarlfurRefusal(Player* player)
        {
            Creature* zhang = me->GetEntry() == NPC_ZHANG_MARLFUR ? me
                : me->FindNearestCreature(NPC_ZHANG_MARLFUR, FAMILY_RANGE);
            if (!zhang || !zhang->IsVisible() || !TemplatesExist({ NPC_ZHANG_MARLFUR_DOUBLE }))
                return;

            Position const home = zhang->GetPosition();
            ObjectGuid const playerGuid = player->GetGUID();
            ObjectGuid const zhangGuid = AddDouble(zhang, NPC_ZHANG_MARLFUR_DOUBLE);
            if (!zhangGuid)
                return;

            SayIfText(ObjectAccessor::GetCreature(*me, zhangGuid), SAY_ZHANG_DOUBLE_SIGHS);
            scheduler.Schedule(5s, [this, zhangGuid, playerGuid](TaskContext /*context*/)
            {
                Creature* twin = ObjectAccessor::GetCreature(*me, zhangGuid);
                Player* target = ObjectAccessor::GetPlayer(*me, playerGuid);
                if (!twin || !target)
                    return;

                twin->SetFacingToObject(target);
                SayIfText(twin, SAY_ZHANG_DOUBLE_A_FARMER, target);
            });
            MoveDouble(8s, zhangGuid, ZhangPacePoint);
            SayLater(8s, zhangGuid, SAY_ZHANG_DOUBLE_OUR_LAND, ObjectGuid::Empty);
            SayLater(11s, zhangGuid, SAY_ZHANG_DOUBLE_I_WILL_NOT, ObjectGuid::Empty);
            SayLater(14s, zhangGuid, SAY_ZHANG_DOUBLE_WE_CAN_PROTECT, ObjectGuid::Empty);
            MoveDouble(15s, zhangGuid, home);
            scheduler.Schedule(17s, [this](TaskContext /*context*/) { EndScene(); });
        }

        // Wei: true while this player's ambusher is on its way or alive.
        bool HasAmbush(ObjectGuid playerGuid) const
        {
            if (_pendingAmbushes.count(playerGuid))
                return true;

            auto const itr = _ambushers.find(playerGuid);
            if (itr == _ambushers.end())
                return false;

            Creature const* ambusher = ObjectAccessor::GetCreature(*me, itr->second);
            return ambusher && ambusher->IsAlive();
        }

        bool IsAmbushCleared(ObjectGuid playerGuid) const
        {
            return _clearedAmbushes.count(playerGuid) != 0;
        }

        void ForgetPlayer(ObjectGuid playerGuid)
        {
            _ambushers.erase(playerGuid);
            _clearedAmbushes.erase(playerGuid);
        }

        // Wei: the player passed on Loon Mai's orders; the mantid waiting at the farm jump them.
        void StartAmbush(Player* player)
        {
            ObjectGuid const playerGuid = player->GetGUID();
            if (HasAmbush(playerGuid))
                return;

            _pendingAmbushes.insert(playerGuid);
            SayIfText(me, SAY_WEI_ORDERS, player);

            scheduler.Schedule(3s, [this, playerGuid](TaskContext /*context*/)
            {
                _pendingAmbushes.erase(playerGuid);

                Player* target = ObjectAccessor::GetPlayer(*me, playerGuid);
                if (!target || !target->IsAlive())
                    return;

                SayIfText(me, SAY_WEI_AMBUSH, target);

                Creature* ambusher = me->SummonCreature(NPC_IKTHIK_AMBUSHER, AmbusherSpawnPos,
                    TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, AMBUSHER_DESPAWN_MS);
                if (!ambusher)
                    return;

                _ambushers[playerGuid] = ambusher->GetGUID();
                if (ambusher->IsAIEnabled)
                {
                    ambusher->AI()->SetGUID(playerGuid, DATA_AMBUSH_TARGET);
                    ambusher->AI()->AttackStart(target);
                }
            });
        }

        void SetGUID(ObjectGuid const& guid, int32 id) override
        {
            switch (id)
            {
                case DATA_AMBUSH_TARGET:
                    _ambushTarget = guid;
                    break;
                case DATA_AMBUSH_CLEARED:
                    _ambushers.erase(guid);
                    _clearedAmbushes.insert(guid);
                    SayIfText(me, SAY_WEI_AMBUSH_CLEARED, ObjectAccessor::GetPlayer(*me, guid));
                    break;
                default:
                    break;
            }
        }

        void JustDied(Unit* /*killer*/) override
        {
            // Only an ambusher that Wei sent has a target; the static Ik'thik Ambusher spawn has none.
            if (!_ambushTarget)
                return;

            // DC: LoA looked for Wei within 30 yards of the corpse and set one flag on Wei for everybody: any player
            // could then take the second option, and the first one to take it cleared it for all the others. Wei now
            // remembers each player whose ambusher died.
            TempSummon const* summon = me->ToTempSummon();
            Creature* wei = summon ? summon->GetSummonerCreatureBase() : nullptr;
            if (wei && wei->IsAIEnabled)
                wei->AI()->SetGUID(_ambushTarget, DATA_AMBUSH_CLEARED);
        }

        void UpdateAI(uint32 diff) override
        {
            scheduler.Update(diff);
            ScriptedAI::UpdateAI(diff);
        }

    private:
        static bool TemplatesExist(std::initializer_list<uint32> entries)
        {
            return std::all_of(entries.begin(), entries.end(),
                [](uint32 entry) { return sObjectMgr->GetCreatureTemplate(entry) != nullptr; });
        }

        // Hides a family member behind its double, which EndScene takes away again.
        ObjectGuid AddDouble(Creature* original, uint32 entry)
        {
            Creature* twin = original->SummonCreature(entry, original->GetPosition(), TEMPSUMMON_TIMED_DESPAWN,
                FAMILY_DOUBLE_DESPAWN_MS);
            if (!twin)
                return ObjectGuid::Empty;

            original->SetVisible(false);
            _hiddenFamily.push_back(original->GetGUID());
            _doubles.push_back(twin->GetGUID());
            return twin->GetGUID();
        }

        void Despawn(ObjectGuid guid)
        {
            if (Creature* twin = ObjectAccessor::GetCreature(*me, guid))
                twin->DespawnOrUnsummon();
        }

        void MoveDouble(Milliseconds delay, ObjectGuid guid, Position const& pos)
        {
            scheduler.Schedule(delay, [this, guid, pos](TaskContext /*context*/)
            {
                if (Creature* twin = ObjectAccessor::GetCreature(*me, guid))
                    twin->GetMotionMaster()->MovePoint(0, pos);
            });
        }

        void SayLater(Milliseconds delay, ObjectGuid speakerGuid, uint8 group, ObjectGuid targetGuid)
        {
            scheduler.Schedule(delay, [this, speakerGuid, group, targetGuid](TaskContext /*context*/)
            {
                Player* target = targetGuid ? ObjectAccessor::GetPlayer(*me, targetGuid) : nullptr;
                SayIfText(ObjectAccessor::GetCreature(*me, speakerGuid), group, target);
            });
        }

        // The family comes back and the doubles go, also when an evade cuts a scene short.
        void EndScene()
        {
            for (ObjectGuid const& guid : _doubles)
                Despawn(guid);

            for (ObjectGuid const& guid : _hiddenFamily)
                if (Creature* member = ObjectAccessor::GetCreature(*me, guid))
                    member->SetVisible(true);

            _doubles.clear();
            _hiddenFamily.clear();
        }

        std::unordered_map<ObjectGuid, ObjectGuid> _ambushers; // Wei: player -> the ambusher sent at them
        GuidUnorderedSet _pendingAmbushes;                     // Wei: players whose ambusher comes in 3 seconds
        GuidUnorderedSet _clearedAmbushes;                     // Wei: players who killed their ambusher
        ObjectGuid _ambushTarget;                              // ambusher: the player it was sent at
        GuidVector _hiddenFamily;                              // the family members a scene hides
        GuidVector _doubles;                                   // their doubles
    };

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        ClearGossipMenuFor(player);
        if (creature->IsQuestGiver())
            player->PrepareQuestMenu(creature->GetGUID());

        uint32 const entry = creature->GetEntry();
        uint32 const menuId = creature->GetGossipMenuId();
        auto const* ai = dynamic_cast<npc_q29982AI const*>(creature->AI());
        bool const ambushCleared = entry == NPC_WEI_BLACKSOIL && ai && ai->IsAmbushCleared(player->GetGUID());

        if (NeedsEvacuationCredit(player, GetEvacuationCredit(entry)))
        {
            if (entry != NPC_WEI_BLACKSOIL)
                AddGossipItemFor(player, menuId, GOSSIP_OPTION_EVACUATION_ORDERS, GOSSIP_SENDER_MAIN,
                    ACTION_EVACUATION_ORDERS);
            else if (ambushCleared)
                AddGossipItemFor(player, menuId, GOSSIP_OPTION_WEI_LETS_GO, GOSSIP_SENDER_MAIN, ACTION_WEI_LETS_GO);
            else if (ai && !ai->HasAmbush(player->GetGUID()))
                AddGossipItemFor(player, menuId, GOSSIP_OPTION_EVACUATION_ORDERS, GOSSIP_SENDER_MAIN,
                    ACTION_EVACUATION_ORDERS);
        }

        uint32 textId = player->GetGossipTextId(creature);
        if (entry == NPC_WEI_BLACKSOIL)
            textId = ambushCleared ? NPC_TEXT_WEI_AMBUSH_CLEARED : NPC_TEXT_WEI;

        SendGossipMenuFor(player, textId, creature->GetGUID());
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 sender, uint32 action) override
    {
        if (sender != GOSSIP_SENDER_MAIN || (action != ACTION_EVACUATION_ORDERS && action != ACTION_WEI_LETS_GO))
            return false;

        CloseGossipMenuFor(player);

        uint32 const entry = creature->GetEntry();
        uint32 const credit = GetEvacuationCredit(entry);
        if (!NeedsEvacuationCredit(player, credit))
            return true;

        switch (entry)
        {
            case NPC_WEI_BLACKSOIL:
            {
                auto* ai = dynamic_cast<npc_q29982AI*>(creature->AI());
                if (!ai)
                    break;

                if (action == ACTION_EVACUATION_ORDERS)
                    ai->StartAmbush(player);
                else if (ai->IsAmbushCleared(player->GetGUID()))
                {
                    player->KilledMonsterCredit(NPC_WEI_BLACKSOIL);
                    ai->ForgetPlayer(player->GetGUID());
                    ai->PlayWeiDeparture(player);
                }
                break;
            }
            case NPC_FENG_SPADEPAW:
            case NPC_SHU_LI_SPADEPAW:
            {
                player->KilledMonsterCredit(NPC_FENG_SPADEPAW);

                // Shu-Li's two lines are female lines and stay silent until the import copies text_female.
                Creature* feng = entry == NPC_FENG_SPADEPAW ? creature
                    : creature->FindNearestCreature(NPC_FENG_SPADEPAW, FAMILY_RANGE);
                Creature* shuLi = entry == NPC_SHU_LI_SPADEPAW ? creature
                    : creature->FindNearestCreature(NPC_SHU_LI_SPADEPAW, FAMILY_RANGE);
                if (shuLi)
                {
                    SayIfText(shuLi, SAY_SHU_LI_ORDERS);
                    SayIfText(shuLi, SAY_SHU_LI_PACKING, nullptr, 5s);
                }
                if (feng)
                    SayIfText(feng, SAY_FENG_ORDERS, player, 10s);
                break;
            }
            case NPC_HAIYUN_GREENTILL:
            case NPC_YING_GREENTILL:
                player->KilledMonsterCredit(NPC_HAIYUN_GREENTILL);
                if (auto* ai = dynamic_cast<npc_q29982AI*>(creature->AI()))
                    ai->PlayGreentillDeparture(player);
                break;
            case NPC_ZHANG_MARLFUR:
            case NPC_MIA_MARLFUR:
                // DC: LoA's Zhang and Mia branch had no kill credit of its own; the objective could only come from
                // 107546 Summon Zhang, which is not in our Spell.dbc.
                player->KilledMonsterCredit(NPC_ZHANG_MARLFUR);
                if (auto* ai = dynamic_cast<npc_q29982AI*>(creature->AI()))
                    ai->PlayMarlfurRefusal(player);
                break;
            default:
                break;
        }
        return true;
    }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_q29982AI(creature);
    }
};

enum CrouchingCarrotData
{
    QUEST_CROUCHING_CARROT_HIDDEN_TURNIP    = 29947,
    NPC_TWITCHHEEL_HOARDER                  = 56538,
    NPC_ORANGE_PAINTED_TURNIP               = 56539,
    NPC_ORANGE_TURNIP_CREDIT                = 56544,
    SAY_HOARDER_SEES_TURNIP                 = 0,
    SAY_HOARDER_TRICKED                     = 1,
    POINT_HOARDER_TURNIP                    = 1
};

float const TURNIP_LURE_RANGE           = 10.0f;    // LoA's turnip called the hoarders within 10 yards
float const TURNIP_REACH                = 1.0f;     // a hoarder stops this far short of the turnip

// 106266 Throw Orange-Painted Turnip - 29947 Crouching Carrot, Hidden Turnip (56544 Orange Turnip Credit x12). The
// quest's Orange-Painted Turnips (76370) cast 106263, which throws this spell at the spot the player picked.
// DC: LoA did this in the turnip the spell summons (56539, npc_orange_painted_turnip): it called the Twitchheel
// Hoarders within 10 yards that could see it, and eight seconds later credited the player once for each hoarder still
// there and sent that hoarder running. 56539 cannot be imported (display 41740 is not in our CreatureDisplayInfo), so
// the spell does the turnip's work from the spot it lands on. A hoarder already fighting is not fooled, and one that is
// pulled into a fight on its way to the turnip gives no credit and fights back.
class spell_vfw_throw_orange_painted_turnip : public SpellScript
{
    PrepareSpellScript(spell_vfw_throw_orange_painted_turnip);

    void HandleSummon(SpellEffIndex effIndex)
    {
        // Without the turnip's template the summon would only log an error.
        if (!sObjectMgr->GetCreatureTemplate(NPC_ORANGE_PAINTED_TURNIP))
            PreventHitDefaultEffect(effIndex);

        Player* player = GetCaster() ? GetCaster()->ToPlayer() : nullptr;
        WorldLocation const* dest = GetHitDest();
        if (!player || !dest
            || player->GetQuestStatus(QUEST_CROUCHING_CARROT_HIDDEN_TURNIP) != QUEST_STATUS_INCOMPLETE)
            return;

        std::list<Creature*> hoarders;
        player->GetCreatureListWithEntryInGrid(hoarders, NPC_TWITCHHEEL_HOARDER,
            player->GetExactDist(dest) + TURNIP_LURE_RANGE);

        for (Creature* hoarder : hoarders)
        {
            if (!hoarder->IsAlive() || hoarder->IsInCombat() || hoarder->HasReactState(REACT_PASSIVE)
                || hoarder->GetExactDist(dest) > TURNIP_LURE_RANGE
                || !hoarder->IsWithinLOS(dest->GetPositionX(), dest->GetPositionY(), dest->GetPositionZ()))
                continue;

            LureHoarder(hoarder, *dest, player->GetGUID());
        }
    }

    static void LureHoarder(Creature* hoarder, Position const& turnip, ObjectGuid playerGuid)
    {
        hoarder->SetReactState(REACT_PASSIVE);
        SayIfText(hoarder, SAY_HOARDER_SEES_TURNIP);

        // It stops just short of the turnip, facing it.
        float const angle = turnip.GetAngle(hoarder);
        Position const spot(turnip.GetPositionX() + TURNIP_REACH * std::cos(angle),
            turnip.GetPositionY() + TURNIP_REACH * std::sin(angle), turnip.GetPositionZ(), angle + float(M_PI));
        hoarder->GetMotionMaster()->MovePoint(POINT_HOARDER_TURNIP, spot);

        // The event sits in the hoarder's own queue: the hoarder outlives it, so the pointer it keeps stays good.
        hoarder->m_Events.AddEventAtOffset([hoarder, playerGuid]()
        {
            if (!hoarder->IsAlive())
                return;

            if (hoarder->IsInCombat())
            {
                hoarder->SetReactState(REACT_AGGRESSIVE);
                return;
            }

            Player* trickster = ObjectAccessor::GetPlayer(*hoarder, playerGuid);
            if (trickster
                && trickster->GetQuestStatus(QUEST_CROUCHING_CARROT_HIDDEN_TURNIP) == QUEST_STATUS_INCOMPLETE)
                trickster->KilledMonsterCredit(NPC_ORANGE_TURNIP_CREDIT);

            SayIfText(hoarder, SAY_HOARDER_TRICKED, trickster);
            if (trickster)
                hoarder->GetMotionMaster()->MoveFleeing(trickster, 4000);

            // Off with the turnip; the spawn comes back on its respawn time with its react state reset.
            hoarder->DespawnOrUnsummon(4s);
        }, 8s);
    }

    void Register() override
    {
        OnEffectHit += SpellEffectFn(spell_vfw_throw_orange_painted_turnip::HandleSummon, EFFECT_0,
            SPELL_EFFECT_SUMMON);
    }
};

enum LiLisDayOffData
{
    QUEST_LI_LIS_DAY_OFF                    = 29950,
    NPC_SILK_FARM_EXPLORATION_CREDIT        = 56546,
    NPC_WATER_VILLAGE_EXPLORATION_CREDIT    = 56547,
    NPC_WATERFALL_EXPLORATION_CREDIT        = 56548,
    AREA_SILKEN_FIELDS                      = 5986,
    AREA_NEW_CIFERA                         = 5973,
    AREA_NEW_CIFERA_2                       = 11051,
    AREA_HUANGTZE_FALLS                     = 11055,
    AREA_HUANGTZE_FALLS_2                   = 11075
};

// 106276 Li Li's Day Off: Summon Li Li - 29950 Li Li's Day Off (56546 Silk Farm, 56547 Water Village and 56548
// Waterfall Exploration Credit). Li Li's Wishing-Stone (76350) casts it.
// DC: no source scripts this quest. The spell summons Li Li (56549) with SummonProperties 3175, which 3.3.5 does not
// have, and marks the player with an aura that never ends; 56549 is not imported and nothing gives the three credits.
// So the stone gives the credit of the place it is used in, the Silken Fields, New Cifera or Huangtze Falls, and does
// not cast anywhere else. Neither the summon nor the aura happens.
class spell_vfw_li_li_day_off : public SpellScript
{
    PrepareSpellScript(spell_vfw_li_li_day_off);

    static uint32 GetPlaceCredit(uint32 areaId)
    {
        switch (areaId)
        {
            case AREA_SILKEN_FIELDS:
                return NPC_SILK_FARM_EXPLORATION_CREDIT;
            case AREA_NEW_CIFERA:
            case AREA_NEW_CIFERA_2:
                return NPC_WATER_VILLAGE_EXPLORATION_CREDIT;
            case AREA_HUANGTZE_FALLS:
            case AREA_HUANGTZE_FALLS_2:
                return NPC_WATERFALL_EXPLORATION_CREDIT;
            default:
                return 0;
        }
    }

    SpellCastResult CheckCast()
    {
        Unit* caster = GetCaster();
        if (caster && !GetPlaceCredit(caster->GetAreaId()))
            return SPELL_FAILED_INCORRECT_AREA;

        return SPELL_CAST_OK;
    }

    void HandleSummon(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);

        Player* player = GetCaster() ? GetCaster()->ToPlayer() : nullptr;
        if (!player || player->GetQuestStatus(QUEST_LI_LIS_DAY_OFF) != QUEST_STATUS_INCOMPLETE)
            return;

        if (uint32 const credit = GetPlaceCredit(player->GetAreaId()))
            player->KilledMonsterCredit(credit);
    }

    void HandleHit()
    {
        PreventHitAura();
    }

    void Register() override
    {
        OnCheckCast += SpellCheckCastFn(spell_vfw_li_li_day_off::CheckCast);
        OnEffectHit += SpellEffectFn(spell_vfw_li_li_day_off::HandleSummon, EFFECT_0, SPELL_EFFECT_SUMMON);
        OnHit += SpellHitFn(spell_vfw_li_li_day_off::HandleHit);
    }
};

enum MuddyWaterData
{
    QUEST_MUDDY_WATER                       = 29951,
    ITEM_STOPPERED_VIAL_OF_MUDDY_WATER      = 76356
};

// 106309 Gather Muddy Water - 29951 Muddy Water (76356 Stoppered Vial of Muddy Water). Using Mudmug's Vial (76362,
// spell 106318) on a pool of Muddy Water (goober 209921, whose lock 1989 wants the vial) makes the player cast it on
// themselves.
// DC: LoA filled an alternate power bar a little per pool (106284, 106294) and gave the vial at 100. 3.3.5 has no
// alternate power and neither spell is in our Spell.dbc, so one pool fills the vial.
class spell_gen_gather_muddy_water : public SpellScript
{
    PrepareSpellScript(spell_gen_gather_muddy_water);

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        Player* player = GetHitPlayer();
        if (player && player->GetQuestStatus(QUEST_MUDDY_WATER) == QUEST_STATUS_INCOMPLETE
            && !player->HasItemCount(ITEM_STOPPERED_VIAL_OF_MUDDY_WATER, 1, true))
            player->AddItem(ITEM_STOPPERED_VIAL_OF_MUDDY_WATER, 1);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_gen_gather_muddy_water::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

enum BarrelsManData
{
    QUEST_BARRELS_MAN                       = 30077,
    NPC_UNBARRELED_PANDAREN                 = 57681,
    SAY_UNBARRELED                          = 0,
    POINT_UNBARRELED_LEAVE                  = 1
};

uint32 const UNBARRELED_DESPAWN_MS      = 10000;    // a safety net: the pandaren is gone after about seven seconds
float const UNBARRELED_LEAVE_DISTANCE   = 15.0f;

// 108817 Breaking Barrel - 30077 Barrels, Man (57662 Barreled Pandaren x7). Clicking a Barreled Pandaren makes the
// player cast it on the barrel (npc_spellclick_spells); when its three seconds run out, the pandaren inside is free:
// an Unbarreled Pandaren (57681), seen by that player only, thanks them and walks off (npc_vfw_unbarreled_pandaren).
// It comes only while its template exists. Breaking off early gives nothing, as in LoA.
class spell_vfw_breaking_barrel : public AuraScript
{
    PrepareAuraScript(spell_vfw_breaking_barrel);

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_EXPIRE)
            return;

        Creature* barrel = GetTarget()->ToCreature();
        Player* player = GetCaster() ? GetCaster()->ToPlayer() : nullptr;
        if (!barrel || !barrel->IsAlive() || !player
            || player->GetQuestStatus(QUEST_BARRELS_MAN) != QUEST_STATUS_INCOMPLETE)
            return;

        player->KilledMonsterCredit(barrel->GetEntry());

        if (sObjectMgr->GetCreatureTemplate(NPC_UNBARRELED_PANDAREN))
            player->SummonCreature(NPC_UNBARRELED_PANDAREN, barrel->GetPosition(), TEMPSUMMON_TIMED_DESPAWN,
                UNBARRELED_DESPAWN_MS, 0, nullptr, true);

        // Not at once: the barrel is still removing this aura. It comes back on its respawn time.
        barrel->DespawnOrUnsummon(500ms);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_vfw_breaking_barrel::HandleRemove, EFFECT_0,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
    }
};

// 57681 Unbarreled Pandaren - 30077 Barrels, Man. Summoned by spell_vfw_breaking_barrel for the player who broke the
// barrel: after two seconds it turns to them with one of its six lines, three seconds later it walks 15 yards off in
// a random direction and is gone.
// DC: LoA despawned it after its spline's duration; here it goes when it arrives, or when the summon's ten seconds
// run out.
struct npc_vfw_unbarreled_pandaren : public ScriptedAI
{
    npc_vfw_unbarreled_pandaren(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(WorldObject* summoner) override
    {
        if (!summoner)
            return;

        ObjectGuid const summonerGuid = summoner->GetGUID();
        scheduler.Schedule(2s, [this, summonerGuid](TaskContext /*context*/)
        {
            Player* player = ObjectAccessor::GetPlayer(*me, summonerGuid);
            if (player)
                me->SetFacingToObject(player);
            SayIfText(me, SAY_UNBARRELED, player);
        });

        scheduler.Schedule(5s, [this](TaskContext /*context*/)
        {
            me->GetMotionMaster()->MovePoint(POINT_UNBARRELED_LEAVE,
                me->GetNearPosition(UNBARRELED_LEAVE_DISTANCE, frand(0.0f, 2.0f * float(M_PI))));
        });
    }

    void MovementInform(uint32 type, uint32 pointId) override
    {
        if (type == POINT_MOTION_TYPE && pointId == POINT_UNBARRELED_LEAVE)
            me->DespawnOrUnsummon();
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }
};

enum MantidoteData
{
    QUEST_THE_MANTIDOTE                     = 30623,
    NPC_IKTHIK_WING_COMMANDER               = 56723,
    NPC_MANIFESTATION_OF_FEAR               = 59874,
    NPC_MANTIDOTE_CREDIT                    = 59875,
    SPELL_PANICKED_STRIKE                   = 118544,
    SPELL_LASH_OUT                          = 118547,
    SPELL_FAR_REACHING_FEAR                 = 129499,
    EVENT_PANICKED_STRIKE                   = 1,
    EVENT_LASH_OUT                          = 2,
    EVENT_FAR_REACHING_FEAR                 = 3,
    SAY_WING_COMMANDER_FREED                = 0,
    DATA_MASK_USER                          = 1,    // Apply Mask -> commander (SetGUID): the player who masked it
    DATA_MASKED                             = 1,    // commander (GetData): 1 while it is masked and its fear is out
    POINT_WING_COMMANDER_LEAVE              = 1
};

uint32 const MANIFESTATION_DESPAWN_MS   = 60000;    // out of combat
float const MANIFESTATION_DISTANCE      = 3.0f;
float const WING_COMMANDER_LEAVE_RANGE  = 25.0f;

// 115092 Apply Mask - 30623 The Mantidote (59875 Mantidote Credit x5). Ken-Ken's Mask (80337) casts it on an Ik'thik
// Wing Commander, whose fear then takes shape (npc_vfw_ik_thik_wing_commander).
// DC: the mask only takes on a living Wing Commander that is not masked already; LoA took any target.
class spell_vfw_apply_mask : public SpellScript
{
    PrepareSpellScript(spell_vfw_apply_mask);

    SpellCastResult CheckCast()
    {
        Unit* target = GetExplTargetUnit();
        Creature* commander = target ? target->ToCreature() : nullptr;
        if (!commander || commander->GetEntry() != NPC_IKTHIK_WING_COMMANDER || !commander->IsAlive()
            || !commander->IsAIEnabled || commander->AI()->GetData(DATA_MASKED))
            return SPELL_FAILED_BAD_TARGETS;

        return SPELL_CAST_OK;
    }

    void HandleScript(SpellEffIndex /*effIndex*/)
    {
        Creature* commander = GetHitCreature();
        Unit* caster = GetCaster();
        if (commander && commander->IsAIEnabled && caster && caster->IsPlayer())
            commander->AI()->SetGUID(caster->GetGUID(), DATA_MASK_USER);
    }

    void Register() override
    {
        OnCheckCast += SpellCheckCastFn(spell_vfw_apply_mask::CheckCast);
        OnEffectHitTarget += SpellEffectFn(spell_vfw_apply_mask::HandleScript, EFFECT_1, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 56723 Ik'thik Wing Commander - 30623 The Mantidote. Masked, the commander stops fighting and its fear takes shape as
// a Manifestation of Fear that goes for the player; when that dies, the commander comes to its senses, the player gets
// the credit and the commander leaves.
// DC: LoA summoned the manifestation with 115094 and let the commander fly off; 115094 is not in our Spell.dbc and the
// commander cannot fly here, so it is summoned straight away and the commander walks off. If the player loses the
// manifestation (it despawns a minute after leaving combat), the commander is the swarm's again.
struct npc_vfw_ik_thik_wing_commander : public ScriptedAI
{
    npc_vfw_ik_thik_wing_commander(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        events.Reset();
        _maskUserGuid.Clear();
        _manifestationGuid.Clear();
        _freed = false;
        me->SetReactState(REACT_AGGRESSIVE);
        me->SetImmuneToPC(false);
    }

    uint32 GetData(uint32 type) const override
    {
        return type == DATA_MASKED && !_maskUserGuid.IsEmpty() ? 1 : 0;
    }

    void SetGUID(ObjectGuid const& guid, int32 id) override
    {
        if (id != DATA_MASK_USER || !_maskUserGuid.IsEmpty())
            return;

        Player* player = ObjectAccessor::GetPlayer(*me, guid);
        if (!player)
            return;

        _maskUserGuid = guid;
        events.Reset();
        me->CombatStop(true);
        me->SetReactState(REACT_PASSIVE);
        me->SetImmuneToPC(true);
        me->StopMoving();

        Creature* manifestation = me->SummonCreature(NPC_MANIFESTATION_OF_FEAR,
            me->GetNearPosition(MANIFESTATION_DISTANCE, 0.0f), TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT,
            MANIFESTATION_DESPAWN_MS);
        if (!manifestation)
        {
            EnterEvadeMode();
            return;
        }

        _manifestationGuid = manifestation->GetGUID();
        if (manifestation->IsAIEnabled)
            manifestation->AI()->AttackStart(player);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_PANICKED_STRIKE, 3500ms);
        events.ScheduleEvent(EVENT_LASH_OUT, 6s);
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        if (_freed || summon->GetGUID() != _manifestationGuid)
            return;

        _freed = true;
        Player* player = ObjectAccessor::GetPlayer(*me, _maskUserGuid);
        SayIfText(me, SAY_WING_COMMANDER_FREED, player);
        if (player && player->GetQuestStatus(QUEST_THE_MANTIDOTE) == QUEST_STATUS_INCOMPLETE)
            player->KilledMonsterCredit(NPC_MANTIDOTE_CREDIT);

        me->GetMotionMaster()->MovePoint(POINT_WING_COMMANDER_LEAVE,
            me->GetNearPosition(WING_COMMANDER_LEAVE_RANGE, frand(0.0f, 2.0f * float(M_PI))));
        me->DespawnOrUnsummon(5s);
    }

    void SummonedCreatureDespawn(Creature* summon) override
    {
        if (!_freed && summon->GetGUID() == _manifestationGuid)
            EnterEvadeMode();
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
                case EVENT_PANICKED_STRIKE:
                    DoCastVictim(SPELL_PANICKED_STRIKE);
                    events.ScheduleEvent(EVENT_PANICKED_STRIKE, 8500ms);
                    break;
                case EVENT_LASH_OUT:
                    DoCastSelf(SPELL_LASH_OUT);
                    events.ScheduleEvent(EVENT_LASH_OUT, 10500ms);
                    break;
                default:
                    break;
            }
        }

        DoMeleeAttackIfReady();
    }

private:
    ObjectGuid _maskUserGuid;
    ObjectGuid _manifestationGuid;
    bool _freed = false;
};

// 59874 Manifestation of Fear - 30623 The Mantidote. The static ones in Stoneplow Fields fight the same way.
// DC: What Lurks Beneath (129504) is left out: its effect 160 does nothing on 3.3.5.
struct npc_vfw_manifestation_of_fear : public ScriptedAI
{
    npc_vfw_manifestation_of_fear(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        events.Reset();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_FAR_REACHING_FEAR, 2500ms);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (events.ExecuteEvent() == EVENT_FAR_REACHING_FEAR)
        {
            DoCastVictim(SPELL_FAR_REACHING_FEAR);
            events.ScheduleEvent(EVENT_FAR_REACHING_FEAR, 9500ms);
        }

        DoMeleeAttackIfReady();
    }
};

enum BarrelingAlongData
{
    QUEST_BARRELING_ALONG                   = 30172,
    NPC_MUDMUG_FOLLOWER                     = 58341,
    AREA_HALFHILL                           = 5980
};

uint32 const ACTION_MUDMUG_FOLLOW       = GOSSIP_ACTION_INFO_DEF + 3;
uint32 const MUDMUG_DESPAWN_MS          = 30 * MINUTE * IN_MILLISECONDS;    // a safety net; the AI despawns it first
float const MUDMUG_FOLLOW_DISTANCE      = 3.0f;
float const MUDMUG_LEASH_RANGE          = 100.0f;

// 56474 Mudmug - 30172 Barreling Along (58341 Mudmug). Taking the quest sends a Mudmug carrying the barrels (58341)
// after the player, seen by that player only.
// DC: no source scripts this quest. A player who lost the barrel-laden Mudmug on the way can ask here for another,
// as the quest text says.
class npc_vfw_mudmug : public CreatureScript
{
public:
    npc_vfw_mudmug() : CreatureScript("npc_vfw_mudmug") { }

    static void SendFollower(Player* player, Creature* mudmug)
    {
        if (!HasOwnSummonNear(player, NPC_MUDMUG_FOLLOWER, MUDMUG_LEASH_RANGE))
            player->SummonCreature(NPC_MUDMUG_FOLLOWER, mudmug->GetPosition(), TEMPSUMMON_TIMED_DESPAWN,
                MUDMUG_DESPAWN_MS, 0, nullptr, true);
    }

    bool OnQuestAccept(Player* player, Creature* creature, Quest const* quest) override
    {
        if (quest->GetQuestId() == QUEST_BARRELING_ALONG)
            SendFollower(player, creature);

        return false;
    }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        player->PrepareGossipMenu(creature, creature->GetGossipMenuId(), true);

        if (player->GetQuestStatus(QUEST_BARRELING_ALONG) == QUEST_STATUS_INCOMPLETE
            && !HasOwnSummonNear(player, NPC_MUDMUG_FOLLOWER, MUDMUG_LEASH_RANGE))
            AddGossipItemFor(player, GOSSIP_ICON_CHAT, "I lost you on the way. Let's try that again.",
                GOSSIP_SENDER_MAIN, ACTION_MUDMUG_FOLLOW);

        SendGossipMenuWithQuests(player, creature);
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 sender, uint32 action) override
    {
        if (sender != GOSSIP_SENDER_MAIN || action != ACTION_MUDMUG_FOLLOW)
            return false;

        CloseGossipMenuFor(player);

        if (player->GetQuestStatus(QUEST_BARRELING_ALONG) == QUEST_STATUS_INCOMPLETE)
            SendFollower(player, creature);
        return true;
    }
};

// 58341 Mudmug - 30172 Barreling Along. Follows one player with the barrels and gives the credit on reaching Halfhill;
// it gives up when the player is more than 100 yards away, gone, or no longer on the quest.
struct npc_vfw_mudmug_follower : public ScriptedAI
{
    npc_vfw_mudmug_follower(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(WorldObject* summoner) override
    {
        Player* player = summoner ? summoner->ToPlayer() : nullptr;
        if (!player)
            return;

        _playerGuid = player->GetGUID();
        me->SetReactState(REACT_PASSIVE);
        me->SetImmuneToAll(true);
        me->GetMotionMaster()->MoveFollow(player, MUDMUG_FOLLOW_DISTANCE, float(M_PI));

        scheduler.Schedule(1s, [this](TaskContext context)
        {
            Player* leader = ObjectAccessor::GetPlayer(*me, _playerGuid);
            if (!leader || leader->GetQuestStatus(QUEST_BARRELING_ALONG) != QUEST_STATUS_INCOMPLETE
                || !me->IsWithinDistInMap(leader, MUDMUG_LEASH_RANGE))
            {
                me->DespawnOrUnsummon();
                return;
            }

            if (me->GetAreaId() == AREA_HALFHILL)
            {
                leader->KilledMonsterCredit(NPC_MUDMUG_FOLLOWER);
                me->GetMotionMaster()->Clear();
                me->StopMoving();
                me->DespawnOrUnsummon(3s);
                return;
            }

            if (me->GetMotionMaster()->GetCurrentMovementGeneratorType() != FOLLOW_MOTION_TYPE)
                me->GetMotionMaster()->MoveFollow(leader, MUDMUG_FOLLOW_DISTANCE, float(M_PI));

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
}

void AddSC_dc_pandaria_four_winds()
{
    using namespace DCPandaria;

    new npc_q29982();
    RegisterSpellScript(spell_vfw_throw_orange_painted_turnip);
    RegisterSpellScript(spell_vfw_li_li_day_off);
    RegisterSpellScript(spell_gen_gather_muddy_water);
    RegisterSpellScript(spell_vfw_breaking_barrel);
    RegisterCreatureAI(npc_vfw_unbarreled_pandaren);
    RegisterSpellScript(spell_vfw_apply_mask);
    RegisterCreatureAI(npc_vfw_ik_thik_wing_commander);
    RegisterCreatureAI(npc_vfw_manifestation_of_fear);
    new npc_vfw_mudmug();
    RegisterCreatureAI(npc_vfw_mudmug_follower);
}
