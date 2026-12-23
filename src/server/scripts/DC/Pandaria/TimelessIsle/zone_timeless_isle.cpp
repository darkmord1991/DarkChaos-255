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
 * The Timeless Isle (map 870, zone 6757).
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8 at 02665d9f: TimelessIsle/zone_timeless_isle.cpp. LoA is
 * GPL-2.0-or-later; its copyright holders are listed in its THANKS.md. Only what SmartAI cannot do is here:
 *  - the treasure chests, each found once per character (hidden tracking quests, as pandaria_treasures.cpp does it)
 *  - the Neverending Spritewood and Zarhym's way into the spirit world, once a day
 *  - Senior Historian Evelyna's questions, the Highwind Albatross that carries its attacker, the crane's wings
 *  - the armour tokens and caches (MoP makes the pieces from a loot list, effect 157, which 3.3.5 does not know)
 *  - Book of the Ages, which raises the attribute of the reader's role
 * The fights, the shrine, the shell, the stone, the gravestone and the ship are SmartAI (08_smartai.sql). The
 * Celestials, Ordos and Emperor Shaohao's event belong to the world bosses.
 */

#include "Containers.h"
#include "CreatureScript.h"
#include "EventMap.h"
#include "GameObject.h"
#include "GameObjectAI.h"
#include "GameObjectScript.h"
#include "GameTime.h"
#include "Item.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "Vehicle.h"
#include "WorldSession.h"
#include <array>
#include <list>
#include <unordered_map>
#include <vector>

namespace DCPandaria
{
enum TimelessIsleSpells
{
    SPELL_SPIRIT_WORLD          = 144145,   // phase 1 + 4096 for five minutes
    SPELL_CRANE_WINGS           = 144385,
    SPELL_LINGERING_CRANE       = 148162,   // safe fall
    SPELL_TIMELESS_AGILITY      = 147355,
    SPELL_TIMELESS_INTELLECT    = 147357,
    SPELL_TIMELESS_STRENGTH     = 147359,
    SPELL_TIMELESS_STAMINA      = 147361
};

enum TimelessIsleQuests
{
    QUEST_TRACK_SPRITEWOOD      = 32961,    // daily
    QUEST_TRACK_SPIRIT_WORLD    = 32962,    // daily
    QUEST_TRACK_FEATHER_FALL    = 32971,
    QUEST_A_TIMELESS_QUESTION   = 33211
};

enum TimelessIsleNpcs
{
    NPC_WINDFEATHER_CHICK       = 71143,
    NPC_WINDFEATHER_NESTKEEPER  = 72761,
    NPC_BRILLIANT_WINDFEATHER   = 72762,
    NPC_QUESTION_CREDIT         = 73570,
    NPC_TREASURE_CREDIT         = 73982     // Timeless Treasures 33333
};

enum TimelessIsleObjects
{
    GO_MIST_COVERED_CHEST       = 220908,
    GO_CRANE_NEST               = 222685
};

// ---------------------------------------------------------------------------------------------------------------------
// Treasures

// Chest -> the hidden quest that remembers it. LoA's timelessRareChestsMap, every pair checked against the 5.4.8 dump.
std::unordered_map<uint32, uint32> const TimelessChestQuests =
{
    { 220832, 32957 },      // Sunken Treasure
    { 220901, 32969 },      // Gleaming Treasure Chest: pillar hopping
    { 220902, 32968 },      // Rope-Bound Treasure Chest
    { 220908, 32971 },      // Mist-Covered Treasure Chest: 24 of them, all in one flight of the crane's wings
    { 220986, 32956 },      // Blackguard's Jetsam
    { 221036, 32970 },      // Gleaming Treasure Satchel
    { 221617, 33203 },      // Skull-Covered Chest
    { 221670, 33170 },      // Moss-Covered Chest, with 223084-223115 and 223204
    { 221671, 33204 }, { 223116, 33205 }, { 223117, 33206 }, { 223118, 33207 },     // Sturdy Chest
    { 221672, 33208 }, { 223119, 33209 },                                           // Smoldering Chest
    { 221673, 33210 },      // Blazing Chest
    { 223204, 33227 }
};

uint32 constexpr GO_MOSS_COVERED_FIRST    = 223084;
uint32 constexpr GO_MOSS_COVERED_LAST     = 223115;
uint32 constexpr QUEST_MOSS_COVERED_FIRST = 33171;

Quest const* GetTimelessChestQuest(uint32 entry)
{
    if (entry >= GO_MOSS_COVERED_FIRST && entry <= GO_MOSS_COVERED_LAST)
        return sObjectMgr->GetQuestTemplate(QUEST_MOSS_COVERED_FIRST + entry - GO_MOSS_COVERED_FIRST);

    auto const itr = TimelessChestQuests.find(entry);
    return itr != TimelessChestQuests.end() ? sObjectMgr->GetQuestTemplate(itr->second) : nullptr;
}

// Nests, crystals and piles that are no treasure for Timeless Treasures 33333.
bool CountsAsTreasure(uint32 entry)
{
    return !(entry >= 222684 && entry <= 222689) && entry != 221764 && entry != 223193;
}

// A tracking quest without a daily or weekly flag is done for good. With one of the flags (quest_template.Flags 0x1000
// or 0x8000) the treasure comes back: MoP has the weekly flag on 32956, 32957 and 32968 to 32971.
bool HasFoundTreasure(Player const* player, Quest const* quest)
{
    if (quest->IsDaily())
        return !player->SatisfyQuestDay(quest, false);

    if (quest->IsWeekly())
        return !player->SatisfyQuestWeek(quest, false);

    return player->GetQuestRewardStatus(quest->GetQuestId());
}

// How long a finder can come back to the chest, and how long an open chest waits for its finder.
Seconds constexpr TREASURE_GRACE = 60s;

// 220832, 220901, 220902, 220908, 220986, 220994-221026, 221036, 221617, 221670-221673, 222684-222689, 223084-223119,
// 223204 and 220819 - the isle's chests.
struct go_timeless_isle_chest : public GameObjectAI
{
    go_timeless_isle_chest(GameObject* go) : GameObjectAI(go) { }

    // Asked when the chest is used and again when the open-lock spell wants its loot (reportUse false). Returning true
    // keeps the loot window shut.
    bool GossipHello(Player* player, bool reportUse) override
    {
        if (reportUse)
            return false;

        Seconds const now = GameTime::GetGameTime();
        ForgetOldFinders(now);

        ObjectGuid const playerGuid = player->GetGUID();
        bool const isFinder = _finders.count(playerGuid) != 0;

        if (Quest const* quest = GetTimelessChestQuest(me->GetEntry()))
        {
            bool const isMistCovered = me->GetEntry() == GO_MIST_COVERED_CHEST;
            bool const hasWings = player->HasAura(SPELL_CRANE_WINGS) || player->HasAura(SPELL_LINGERING_CRANE);
            if (isMistCovered && !hasWings)
                return Refuse(player, EQUIP_ERR_CANT_DO_RIGHT_NOW);

            // Another finder's loot is still in it.
            if (!isFinder && me->getLootState() == GO_ACTIVATED)
                return Refuse(player, EQUIP_ERR_OBJECT_IS_BUSY);

            if (!HasFoundTreasure(player, quest))
                player->RewardQuest(quest, 0, me, false);
            else if (!isFinder && !isMistCovered)
                return Refuse(player, EQUIP_ERR_ALREADY_LOOTED);
        }

        if (!isFinder)
        {
            _finders[playerGuid] = now;
            if (CountsAsTreasure(me->GetEntry()))
                player->KilledMonsterCredit(NPC_TREASURE_CREDIT);

            if (me->GetEntry() == GO_CRANE_NEST)
                CallCranes(player);
        }

        // A chest without a lock gets no loot from the core on use, so open it here.
        if (!me->GetGOInfo()->GetLockId())
        {
            player->SendLoot(me->GetGUID(), LOOT_CORPSE);
            return true;
        }

        return false;
    }

    // What a finder leaves behind must not block the chest for the next one.
    void UpdateAI(uint32 diff) override
    {
        if (me->getLootState() != GO_ACTIVATED)
        {
            _openTime = 0ms;
            return;
        }

        _openTime += Milliseconds(diff);
        if (_openTime < TREASURE_GRACE)
            return;

        _openTime = 0ms;
        me->SetLootState(GO_JUST_DEACTIVATED);
    }

private:
    static bool Refuse(Player* player, InventoryResult reason)
    {
        player->SendEquipError(reason, nullptr);
        return true;
    }

    void CallCranes(Player* player)
    {
        for (uint32 const entry : { NPC_WINDFEATHER_CHICK, NPC_WINDFEATHER_NESTKEEPER, NPC_BRILLIANT_WINDFEATHER })
        {
            std::list<Creature*> cranes;
            me->GetCreatureListWithEntryInGrid(cranes, entry, 20.0f);
            for (Creature* crane : cranes)
                if (crane->IsAlive() && !crane->IsInCombat() && crane->AI())
                    crane->AI()->AttackStart(player);
        }
    }

    void ForgetOldFinders(Seconds now)
    {
        if (me->getLootState() == GO_ACTIVATED)
            return;

        for (auto itr = _finders.begin(); itr != _finders.end();)
        {
            if (now - itr->second > TREASURE_GRACE)
                itr = _finders.erase(itr);
            else
                ++itr;
        }
    }

    std::unordered_map<ObjectGuid, Seconds> _finders;
    Milliseconds _openTime = 0ms;
};

// 220807 - Neverending Spritewood: its spell 144052 makes the Nice Sprites hostile to the player for three minutes.
struct go_timeless_isle_spritewood : public GameObjectAI
{
    go_timeless_isle_spritewood(GameObject* go) : GameObjectAI(go) { }

    bool GossipHello(Player* player, bool reportUse) override
    {
        if (reportUse)
            return false;

        Quest const* quest = sObjectMgr->GetQuestTemplate(QUEST_TRACK_SPRITEWOOD);
        if (!quest)
            return false;

        if (HasFoundTreasure(player, quest))
        {
            player->SendEquipError(EQUIP_ERR_ALREADY_LOOTED, nullptr);
            return true;
        }

        // The object casts the spell itself (goober.spellId) and comes back after its respawn time.
        player->RewardQuest(quest, 0, me, false);
        return false;
    }
};

// ---------------------------------------------------------------------------------------------------------------------
// People

// 71876 - Zarhym: the way into the spirit world, once a day.
class npc_timeless_isle_zarhym : public CreatureScript
{
public:
    npc_timeless_isle_zarhym() : CreatureScript("npc_timeless_isle_zarhym") { }

    static Quest const* GetTracker(Player const* player)
    {
        Quest const* quest = sObjectMgr->GetQuestTemplate(QUEST_TRACK_SPIRIT_WORLD);
        return quest && !HasFoundTreasure(player, quest) ? quest : nullptr;
    }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        ClearGossipMenuFor(player);

        if (GetTracker(player))
            AddGossipItemFor(player, creature->GetGossipMenuId(), 0, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);

        SendGossipMenuFor(player, player->GetGossipTextId(creature), creature->GetGUID());
        return true;
    }

    // LoA despawned Zarhym here; he stays for the next visitor.
    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
    {
        CloseGossipMenuFor(player);

        if (action != GOSSIP_ACTION_INFO_DEF + 1)
            return true;

        if (Quest const* quest = GetTracker(player))
        {
            player->RewardQuest(quest, 0, creature, false);
            player->CastSpell(player, SPELL_SPIRIT_WORLD, true);
        }

        return true;
    }
};

struct TimelessQuestion
{
    uint32 menuId;
    uint32 textId;
    uint32 rightOption;
};

uint32 constexpr TIMELESS_ANSWERS   = 4;
uint32 constexpr NPC_TEXT_WRONG     = 22901;
uint32 constexpr NPC_TEXT_RIGHT     = 22902;

std::array<TimelessQuestion, 36> constexpr TimelessQuestions =
{{
    { 15889, 22900, 1 }, { 15921, 22931, 0 }, { 65110, 22905, 0 }, { 65111, 22906, 3 }, { 15933, 22943, 2 },
    { 65112, 22938, 1 }, { 65113, 22908, 1 }, { 15910, 22920, 0 }, { 65115, 22942, 2 }, { 65116, 22904, 2 },
    { 65117, 22909, 2 }, { 65118, 22923, 1 }, { 65119, 22946, 0 }, { 65120, 22922, 0 }, { 65121, 22934, 3 },
    { 65122, 22926, 0 }, { 15919, 22929, 1 }, { 65123, 22925, 3 }, { 65124, 22935, 0 }, { 65125, 22944, 1 },
    { 65126, 22924, 0 }, { 65127, 22937, 1 }, { 65128, 22921, 2 }, { 65129, 22945, 2 }, { 65130, 61009, 3 },
    { 65131, 22907, 0 }, { 15930, 22940, 1 }, { 65132, 22928, 0 }, { 65133, 22941, 2 }, { 65134, 22918, 2 },
    { 65135, 22939, 3 }, { 65136, 22927, 3 }, { 65137, 22903, 2 }, { 65138, 22936, 3 }, { 65139, 22930, 1 },
    { 65140, 22933, 2 }
}};

// 73570 - Senior Historian Evelyna: one of 36 questions for A Timeless Question 33211. A wrong answer costs nothing.
class npc_timeless_isle_evelyna : public CreatureScript
{
public:
    npc_timeless_isle_evelyna() : CreatureScript("npc_timeless_isle_evelyna") { }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        ClearGossipMenuFor(player);
        player->PrepareQuestMenu(creature->GetGUID());

        if (player->GetQuestStatus(QUEST_A_TIMELESS_QUESTION) != QUEST_STATUS_INCOMPLETE)
        {
            SendGossipMenuFor(player, player->GetGossipTextId(creature), creature->GetGUID());
            return true;
        }

        TimelessQuestion const& question = Acore::Containers::SelectRandomContainerElement(TimelessQuestions);
        for (uint32 option = 0; option < TIMELESS_ANSWERS; ++option)
            AddGossipItemFor(player, question.menuId, option, GOSSIP_SENDER_MAIN,
                GOSSIP_ACTION_INFO_DEF + (option == question.rightOption ? 2 : 1));

        SendGossipMenuFor(player, question.textId, creature->GetGUID());
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
    {
        ClearGossipMenuFor(player);

        bool const isRight = action == GOSSIP_ACTION_INFO_DEF + 2;
        if (isRight)
            player->KilledMonsterCredit(NPC_QUESTION_CREDIT);

        SendGossipMenuFor(player, isRight ? NPC_TEXT_RIGHT : NPC_TEXT_WRONG, creature->GetGUID());
        return true;
    }
};

// ---------------------------------------------------------------------------------------------------------------------
// The albatross and the crane

enum HighwindAlbatross
{
    EVENT_CARRY_OFF             = 1,
    EVENT_FOLLOW_PATH           = 2,

    POINT_UP                    = 1,
    PATH_HIGHWIND_ALBATROSS     = 7353100
};

// 73531 - Highwind Albatross: whoever hits it is carried off along the cliffs, to the ledges with the Sturdy Chests.
struct npc_timeless_isle_albatross : public ScriptedAI
{
    npc_timeless_isle_albatross(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _events.Reset();
        _rider.Clear();
        me->SetImmuneToAll(false);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*mask*/) override
    {
        if (!attacker || damage >= me->GetHealth() || !_rider.IsEmpty())
            return;

        // Bots would be carried away from what they are doing.
        Player* player = attacker->ToPlayer();
        if (!player || player->GetSession()->IsBot() || player->GetVehicle() || !player->IsWithinDistInMap(me, 30.0f))
            return;

        if (!me->GetVehicleKit() || !me->GetVehicleKit()->HasEmptySeat(0))
            return;

        // Not inside the damage call.
        _rider = player->GetGUID();
        _events.ScheduleEvent(EVENT_CARRY_OFF, 1ms);
    }

    void PassengerBoarded(Unit* passenger, int8 /*seatId*/, bool apply) override
    {
        if (apply)
            return;

        passenger->CastSpell(passenger, SPELL_LINGERING_CRANE, true);
        me->DespawnOrUnsummon(1s);
    }

    void PathEndReached(uint32 pathId) override
    {
        if (pathId != PATH_HIGHWIND_ALBATROSS)
            return;

        if (Vehicle* kit = me->GetVehicleKit())
            kit->RemoveAllPassengers();
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        switch (_events.ExecuteEvent())
        {
            case EVENT_CARRY_OFF:
                CarryOff();
                return;
            case EVENT_FOLLOW_PATH:
                me->GetMotionMaster()->MoveWaypoint(PATH_HIGHWIND_ALBATROSS, false);
                return;
            default:
                break;
        }

        if (!_rider.IsEmpty() || !UpdateVictim())
            return;

        DoMeleeAttackIfReady();
    }

private:
    void CarryOff()
    {
        Player* player = ObjectAccessor::GetPlayer(*me, _rider);
        Vehicle* kit = me->GetVehicleKit();
        if (!player || !player->IsAlive() || player->GetVehicle() || !kit || !kit->HasEmptySeat(0))
        {
            _rider.Clear();
            return;
        }

        me->SetImmuneToAll(true);
        me->CombatStop(true);
        me->SetWalk(false);
        me->SetCanFly(true);
        me->SetDisableGravity(true);
        player->EnterVehicle(me, 0);
        // Nobody on its back: nothing would end the flight, and it would stay immune.
        if (player->GetVehicle() != kit)
        {
            me->DespawnOrUnsummon(1s);
            return;
        }

        // Two heights: over the cliffs, and over the low land (LoA).
        float const height = me->GetPositionZ() > 65.0f ? 240.0f : 80.0f;
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MovePoint(POINT_UP, me->GetPositionX(), me->GetPositionY(), height,
            FORCED_MOVEMENT_NONE, 0.0f, me->GetOrientation(), false);
        _events.ScheduleEvent(EVENT_FOLLOW_PATH, 3s);
    }

    EventMap _events;
    ObjectGuid _rider;
};

// 144385 - Crane Wings: when they end, the traveller does not fall to death.
class spell_timeless_isle_crane_wings : public AuraScript
{
    PrepareAuraScript(spell_timeless_isle_crane_wings);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_LINGERING_CRANE });
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Unit* target = GetTarget();
        if (target->IsAlive())
            target->CastSpell(target, SPELL_LINGERING_CRANE, true);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_timeless_isle_crane_wings::HandleRemove, EFFECT_0,
            SPELL_AURA_FEATHER_FALL, AURA_EFFECT_HANDLE_REAL);
    }
};

// ---------------------------------------------------------------------------------------------------------------------
// Tokens, caches and the Book of the Ages

enum class TimelessRole : uint8
{
    Strength,
    Tank,
    Agility,
    Caster,
    Healer
};

TimelessRole GetTimelessRole(Player* player)
{
    if (player->HasTankSpec() && !player->IsClass(CLASS_DRUID, CLASS_CONTEXT_STATS))
        return TimelessRole::Tank;

    if (player->HasHealSpec())
        return TimelessRole::Healer;

    switch (player->getClass())
    {
        case CLASS_WARRIOR:
        case CLASS_PALADIN:
        case CLASS_DEATH_KNIGHT:
            return TimelessRole::Strength;
        case CLASS_ROGUE:
        case CLASS_HUNTER:                              // HasCasterSpec counts hunters in
            return TimelessRole::Agility;
        case CLASS_SHAMAN:
        case CLASS_DRUID:
            return player->HasCasterSpec() ? TimelessRole::Caster : TimelessRole::Agility;
        default:
            return TimelessRole::Caster;
    }
}

bool HasItemStat(ItemTemplate const& item, uint32 stat)
{
    for (uint32 i = 0; i < item.StatsCount && i < MAX_ITEM_PROTO_STATS; ++i)
        if (item.ItemStat[i].ItemStatType == stat && item.ItemStat[i].ItemStatValue > 0)
            return true;

    return false;
}

// How well a piece fits a role, 0 = not at all. The stats come from 17_timeless_items.sql.
uint32 ScoreTimelessPiece(ItemTemplate const& item, TimelessRole role)
{
    bool const isTankPiece = HasItemStat(item, ITEM_MOD_DEFENSE_SKILL_RATING);
    bool const hasSpirit = HasItemStat(item, ITEM_MOD_SPIRIT);

    switch (role)
    {
        case TimelessRole::Tank:
            return isTankPiece ? 2 : HasItemStat(item, ITEM_MOD_STRENGTH) ? 1 : 0;
        case TimelessRole::Strength:
            return HasItemStat(item, ITEM_MOD_STRENGTH) ? (isTankPiece ? 1 : 2) : 0;
        case TimelessRole::Agility:
            return HasItemStat(item, ITEM_MOD_AGILITY) ? 2 : 0;
        case TimelessRole::Caster:
            return HasItemStat(item, ITEM_MOD_SPELL_POWER) ? (hasSpirit ? 1 : 2) : 0;
        case TimelessRole::Healer:
            return HasItemStat(item, ITEM_MOD_SPELL_POWER) ? (hasSpirit ? 2 : 1) : 0;
    }

    return 0;
}

// Spell of a token or cache -> the pieces it can turn into. LoA's timelessLoot and timelessCacheLoot.
std::unordered_map<uint32, std::vector<uint32>> const TimelessArmor =
{
    { 146236, { 101792, 101854, 101821 } },
    { 146237, { 101797, 101859, 101825 } },
    { 146238, { 101789, 101851, 101819 } },
    { 146239, { 101791, 101853, 101820 } },
    { 146240, { 101793, 101855, 101822 } },
    { 146241, { 101794, 101856, 101823 } },
    { 146242, { 101796, 101858, 101824 } },
    { 146243, { 101799, 101861, 101826 } },
    { 146244, { 101809, 101798, 101860, 101850, 101829 } },
    { 146246, { 101800, 101790, 101852, 101848, 101828 } },
    { 146259, { 101838, 101830 } },
    { 146260, { 101841, 101833 } },
    { 146261, { 101845, 101837 } },
    { 146263, { 101840, 101832 } },
    { 146264, { 101842, 101834 } },
    { 146265, { 101843, 101835 } },
    { 146266, { 101844, 101836 } },
    { 146267, { 101839, 101831 } },
    { 146268, { 101869, 101788 } },
    { 146269, { 101863, 101782 } },
    { 146270, { 101867, 101786 } },
    { 146271, { 101865, 101784 } },
    { 146272, { 101866, 101785 } },
    { 146273, { 101864, 101783 } },
    { 146274, { 101868, 101787 } },
    { 146275, { 101862, 101781 } },
    { 146276, { 101801, 101811 } },
    { 146277, { 101807, 101816 } },
    { 146278, { 101806, 101815 } },
    { 146279, { 101803, 101813 } },
    { 146280, { 101802, 101812 } },
    { 146281, { 101804, 101814 } },
    { 146282, { 101808, 101817 } },
    { 146283, { 101810, 101818 } },
    { 148740, { 101805, 101795, 101857, 101849, 101827 } },
    { 148746, { 103689, 103688, 103686, 103690, 103687 } },
    // Timeless Plate / Mail / Leather / Cloth Armor Cache
    { 147597, { 101789, 101791, 101792, 101793, 101794, 101796, 101797, 101799, 101819, 101820, 101821, 101822,
        101823, 101824, 101825, 101826, 101851, 101853, 101854, 101855, 101856, 101858, 101859, 101861 } },
    { 148099, { 101830, 101831, 101832, 101833, 101834, 101835, 101836, 101837, 101838, 101839, 101840, 101841,
        101842, 101843, 101844, 101845 } },
    { 148103, { 101781, 101782, 101783, 101784, 101785, 101786, 101787, 101788, 101862, 101863, 101864, 101865,
        101866, 101867, 101868, 101869 } },
    { 148104, { 101801, 101802, 101803, 101804, 101806, 101807, 101808, 101810, 101811, 101812, 101813, 101814,
        101815, 101816, 101817, 101818 } }
};

// 146236-146283, 147597, 148099, 148103, 148104, 148740, 148746 - an armour token or cache of the isle is opened.
class spell_timeless_isle_armor : public SpellScript
{
    PrepareSpellScript(spell_timeless_isle_armor);

    bool Load() override
    {
        return GetCaster()->IsPlayer();
    }

    // The pieces that fit best; `reason` says why there is none.
    std::vector<uint32> GetFittingPieces(Player* player, InventoryResult& reason)
    {
        std::vector<uint32> best;
        reason = EQUIP_ERR_YOU_CAN_NEVER_USE_THAT_ITEM;

        auto const itr = TimelessArmor.find(GetSpellInfo()->Id);
        if (itr == TimelessArmor.end())
            return best;

        TimelessRole const role = GetTimelessRole(player);
        uint32 bestScore = 1;
        for (uint32 const itemId : itr->second)
        {
            ItemTemplate const* item = sObjectMgr->GetItemTemplate(itemId);
            if (!item)
                continue;

            InventoryResult const canUse = player->CanUseItem(item);
            if (canUse == EQUIP_ERR_CANT_EQUIP_LEVEL_I)
                reason = canUse;

            if (canUse != EQUIP_ERR_OK)
                continue;

            uint32 const score = ScoreTimelessPiece(*item, role);
            if (score < bestScore)
                continue;

            if (score > bestScore)
                best.clear();

            bestScore = score;
            best.push_back(itemId);
        }

        return best;
    }

    SpellCastResult CheckCast()
    {
        Player* player = GetCaster()->ToPlayer();
        InventoryResult reason = EQUIP_ERR_OK;
        std::vector<uint32> const pieces = GetFittingPieces(player, reason);
        if (!pieces.empty())
        {
            ItemPosCountVec dest;
            reason = player->CanStoreNewItem(NULL_BAG, NULL_SLOT, dest, pieces.front(), 1);
        }

        if (reason == EQUIP_ERR_OK)
            return SPELL_CAST_OK;

        player->SendEquipError(reason, GetCastItem());
        return SPELL_FAILED_DONT_REPORT;
    }

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        Player* player = GetCaster()->ToPlayer();
        InventoryResult reason = EQUIP_ERR_OK;
        std::vector<uint32> const pieces = GetFittingPieces(player, reason);
        if (pieces.empty())
            return;

        // CheckCast looked for room a moment ago; if it is gone, AddItem tells the player.
        player->AddItem(Acore::Containers::SelectRandomContainerElement(pieces), 1);
    }

    void Register() override
    {
        OnCheckCast += SpellCheckCastFn(spell_timeless_isle_armor::CheckCast);
        OnEffectHitTarget += SpellEffectFn(spell_timeless_isle_armor::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 147226 - Book of the Ages
class spell_timeless_isle_book_of_the_ages : public AuraScript
{
    PrepareAuraScript(spell_timeless_isle_book_of_the_ages);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_TIMELESS_AGILITY, SPELL_TIMELESS_INTELLECT, SPELL_TIMELESS_STRENGTH,
            SPELL_TIMELESS_STAMINA });
    }

    static uint32 GetSpellFor(TimelessRole role)
    {
        switch (role)
        {
            case TimelessRole::Tank:
                return SPELL_TIMELESS_STAMINA;
            case TimelessRole::Strength:
                return SPELL_TIMELESS_STRENGTH;
            case TimelessRole::Agility:
                return SPELL_TIMELESS_AGILITY;
            default:
                return SPELL_TIMELESS_INTELLECT;
        }
    }

    void HandleProc(AuraEffect const* /*aurEff*/, ProcEventInfo& /*eventInfo*/)
    {
        PreventDefaultAction();
        if (Player* player = GetTarget()->ToPlayer())
            player->CastSpell(player, GetSpellFor(GetTimelessRole(player)), true);
    }

    void Register() override
    {
        OnEffectProc += AuraEffectProcFn(spell_timeless_isle_book_of_the_ages::HandleProc, EFFECT_0,
            SPELL_AURA_PROC_TRIGGER_SPELL);
    }
};
}

void AddSC_dc_pandaria_timeless_isle()
{
    using namespace DCPandaria;

    RegisterGameObjectAI(go_timeless_isle_chest);
    RegisterGameObjectAI(go_timeless_isle_spritewood);
    new npc_timeless_isle_zarhym();
    new npc_timeless_isle_evelyna();
    RegisterCreatureAI(npc_timeless_isle_albatross);
    RegisterSpellScript(spell_timeless_isle_crane_wings);
    RegisterSpellScript(spell_timeless_isle_armor);
    RegisterSpellScript(spell_timeless_isle_book_of_the_ages);
}
