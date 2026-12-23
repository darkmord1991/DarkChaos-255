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
 * The Anglers (map 870, Anglers Wharf in the Krasarang Wilds), faction 1302, level 230.
 *
 *   go_anglers_mysterious_whirlpool      211112                   30585   the bobber brings up Narjon the Gulper
 *   npc_anglers_marsock                  60674                    30753   throws in chum, a shark comes
 *   npc_anglers_frenzied_reef_shark      60408                    30753   ridden and beaten with bare hands
 *   spell_anglers_shark_ride             116533 116543 116671     30753   the three buttons on the shark
 *   spell_anglers_spear_fish             115369                   30613 30658
 *
 * MoP keeps the grip on the shark in the alternate power bar, which 3.3.5 does not have: here it is the shark's energy,
 * which the vehicle frame shows. A shark without a rider goes after three minutes, one whose rider is gone at once.
 */

#include "Creature.h"
#include "CreatureScript.h"
#include "GameObject.h"
#include "GameObjectScript.h"
#include "GossipDef.h"
#include "MotionMaster.h"
#include "MoveSpline.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "QuestDef.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "TemporarySummon.h"
#include "Vehicle.h"
#include "../pandaria_script_helpers.h"
#include <algorithm>
#include <list>

namespace DCPandaria
{
namespace
{
enum AnglersData
{
    QUEST_WHAT_LURKS_BELOW          = 30585,
    QUEST_JUMPING_THE_SHARK         = 30753,

    NPC_NARJON                      = 59689,
    NPC_FRENZIED_REEF_SHARK         = 60408,

    SPELL_SHARK_JAB                 = 116533,
    SPELL_EYE_GOUGE                 = 116543,
    SPELL_HOLD_TIGHT                = 116671,

    MENU_MARSOCK                    = 60674,
    ACTION_CHUM                     = GOSSIP_ACTION_INFO_DEF + 1
};

// -------------------------------------------------------------------------------------------------------------------
// 30585 What Lurks Below
// -------------------------------------------------------------------------------------------------------------------

// Mysterious Whirlpool 211112: a fishing hole without loot. The bobber "uses" it when something bites.
class go_anglers_mysterious_whirlpool : public GameObjectScript
{
public:
    go_anglers_mysterious_whirlpool() : GameObjectScript("go_anglers_mysterious_whirlpool") { }

    bool OnGossipHello(Player* player, GameObject* go) override
    {
        if (player->GetQuestStatus(QUEST_WHAT_LURKS_BELOW) != QUEST_STATUS_INCOMPLETE ||
            go->FindNearestCreature(NPC_NARJON, 100.0f))
            return true;

        Position const pool(-1113.0f, 1352.0f, 11.5f, 5.6f);
        if (TempSummon* narjon = go->SummonCreature(NPC_NARJON, pool, TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT,
            2 * MINUTE * IN_MILLISECONDS))
        {
            SayIfText(narjon, 0, player);
            if (narjon->IsAIEnabled)
                narjon->AI()->AttackStart(player);
        }

        return true;
    }
};

// -------------------------------------------------------------------------------------------------------------------
// 30753 Jumping the Shark
// -------------------------------------------------------------------------------------------------------------------
struct npc_anglers_frenzied_reef_shark : public ScriptedAI
{
    npc_anglers_frenzied_reef_shark(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetRegeneratingHealth(false);
        me->RemoveUnitFlag2(UNIT_FLAG2_REGENERATE_POWER);
        me->setPowerType(POWER_ENERGY);
        me->SetMaxPower(POWER_ENERGY, GRIP_FULL);
        me->SetPower(POWER_ENERGY, GRIP_START);
        me->GetMotionMaster()->MoveRandom(6.0f);
    }

    void AttackStart(Unit* /*who*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }
    void OnCharmed(bool /*apply*/) override { }             // the rider has the buttons, not the reins

    bool BeforeSpellClick(Unit* clicker) override
    {
        Player* player = clicker->ToPlayer();
        return player && !_rider && !_over
            && player->GetQuestStatus(QUEST_JUMPING_THE_SHARK) == QUEST_STATUS_INCOMPLETE;
    }

    void PassengerBoarded(Unit* passenger, int8 /*seatId*/, bool apply) override
    {
        if (!apply)
        {
            if (!_over)
                me->DespawnOrUnsummon(1s);

            _over = true;
            _rider.Clear();
            return;
        }

        if (_over || !passenger->IsPlayer())
            return;

        _rider = passenger->GetGUID();
        _grip = GRIP_START;
        _events.ScheduleEvent(EVENT_SWIM, 500ms);
        _events.ScheduleEvent(EVENT_GRIP, 2s);
        _events.ScheduleEvent(EVENT_WARN, 2s);
    }

    // The three buttons, from spell_anglers_shark_ride
    void DoAction(int32 action) override
    {
        Player* rider = GetRider();
        if (!rider || _over)
            return;

        switch (action)
        {
            case SPELL_SHARK_JAB:
                Hurt(rider, 6);
                break;
            case SPELL_EYE_GOUGE:
                Hurt(rider, 15);
                break;
            case SPELL_HOLD_TIGHT:
                SetGrip(_grip + 20);
                break;
            default:
                break;
        }
    }

    void UpdateAI(uint32 diff) override
    {
        if (_over)
            return;

        if (!_rider)
        {
            _idle += diff;
            if (_idle >= 3 * MINUTE * IN_MILLISECONDS)
            {
                _over = true;
                me->DespawnOrUnsummon();
            }

            return;
        }

        Player* rider = GetRider();
        if (!rider)
        {
            _over = true;
            me->DespawnOrUnsummon();
            return;
        }

        _events.Update(diff);
        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_SWIM:
                    if (me->movespline->Finalized())
                        Swim(rider);

                    _events.ScheduleEvent(EVENT_SWIM, 2s);
                    break;
                case EVENT_WARN:
                    SayIfText(me, 0, rider);
                    break;
                case EVENT_GRIP:
                    SetGrip(_grip - 6);
                    if (!_grip)
                    {
                        ThrowOff();
                        return;
                    }

                    _events.ScheduleEvent(EVENT_GRIP, 1s);
                    break;
                default:
                    break;
            }
        }
    }

private:
    enum SharkEvents
    {
        EVENT_SWIM = 1,
        EVENT_GRIP,
        EVENT_WARN
    };

    static constexpr int32 GRIP_FULL = 100;
    static constexpr int32 GRIP_START = 50;

    Player* GetRider() const
    {
        return _rider ? ObjectAccessor::GetPlayer(*me, _rider) : nullptr;
    }

    void SetGrip(int32 grip)
    {
        _grip = std::clamp<int32>(grip, 0, GRIP_FULL);
        me->SetPower(POWER_ENERGY, _grip);
    }

    // The round of the 5.4.8 waypoints through the bay west of the wharf
    void Swim(Player* rider)
    {
        rider->SetClientControl(me, false, true);
        me->SetSpeed(MOVE_RUN, 2.0f);
        me->SetSpeed(MOVE_SWIM, 3.0f);

        Movement::PointsArray path;
        path.reserve(12);
        path.emplace_back(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ());
        for (G3D::Vector3 const& point : {
            G3D::Vector3(-1455.2f, -256.2f, -1.5f), G3D::Vector3(-1484.7f, -298.8f, -1.5f),
            G3D::Vector3(-1542.9f, -309.3f, -1.5f), G3D::Vector3(-1552.7f, -288.9f, -1.5f),
            G3D::Vector3(-1632.6f, -225.1f, -1.5f), G3D::Vector3(-1669.6f, -225.4f, -1.5f),
            G3D::Vector3(-1731.3f, -288.1f, -1.5f), G3D::Vector3(-1747.0f, -407.0f, -1.5f),
            G3D::Vector3(-1664.4f, -393.4f, -1.5f), G3D::Vector3(-1542.9f, -309.3f, -1.5f) })
            path.push_back(point);

        me->GetMotionMaster()->MoveSplinePath(&path, FORCED_MOVEMENT_RUN);
    }

    void Hurt(Player* rider, uint32 pct)
    {
        uint32 const damage = me->CountPctFromMaxHealth(int32(pct));
        if (damage < me->GetHealth())
        {
            me->SetHealth(me->GetHealth() - damage);
            return;
        }

        _over = true;
        rider->KilledMonsterCredit(NPC_FRENZIED_REEF_SHARK);
        if (Vehicle* shark = me->GetVehicleKit())
            shark->RemoveAllPassengers();

        me->KillSelf();
        me->DespawnOrUnsummon(10s);
    }

    void ThrowOff()
    {
        _over = true;
        if (Vehicle* shark = me->GetVehicleKit())
            shark->RemoveAllPassengers();

        me->DespawnOrUnsummon(2s);
    }

    EventMap _events;
    ObjectGuid _rider;
    int32 _grip = GRIP_START;
    uint32 _idle = 0;
    bool _over = false;
};

// 116533 Shark Jab, 116543 Eye Gouge, 116671 Hold Tight: MoP's effects (percent damage, alternate power) are not in
// 3.3.5
class spell_anglers_shark_ride : public SpellScript
{
    PrepareSpellScript(spell_anglers_shark_ride);

    void HandleAfterCast()
    {
        if (Creature* shark = GetCaster()->ToCreature())
            if (shark->GetEntry() == NPC_FRENZIED_REEF_SHARK && shark->IsAIEnabled)
                shark->AI()->DoAction(int32(GetSpellInfo()->Id));
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_anglers_shark_ride::HandleAfterCast);
    }
};

// John "Big Hook" Marsock 60674
class npc_anglers_marsock : public CreatureScript
{
public:
    npc_anglers_marsock() : CreatureScript("npc_anglers_marsock") { }

    bool OnQuestAccept(Player* player, Creature* creature, Quest const* quest) override
    {
        if (quest->GetQuestId() == QUEST_JUMPING_THE_SHARK)
            ThrowChum(player, creature);

        return false;
    }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        if (creature->IsQuestGiver())
            player->PrepareQuestMenu(creature->GetGUID());

        if (player->GetQuestStatus(QUEST_JUMPING_THE_SHARK) == QUEST_STATUS_INCOMPLETE && !player->GetVehicle())
            AddGossipItemFor(player, MENU_MARSOCK, 0, GOSSIP_SENDER_MAIN, ACTION_CHUM);

        SendGossipMenuWithQuests(player, creature);
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
    {
        CloseGossipMenuFor(player);
        if (action == ACTION_CHUM && player->GetQuestStatus(QUEST_JUMPING_THE_SHARK) == QUEST_STATUS_INCOMPLETE)
            ThrowChum(player, creature);

        return true;
    }

private:
    // One shark without a rider off the dock is enough: whoever is first takes it, the next one asks again.
    static void ThrowChum(Player* player, Creature* marsock)
    {
        std::list<Creature*> sharks;
        marsock->GetCreatureListWithEntryInGrid(sharks, NPC_FRENZIED_REEF_SHARK, 40.0f);
        bool const waiting = std::any_of(sharks.begin(), sharks.end(), [](Creature* shark)
        {
            return shark->IsAlive() && shark->GetVehicleKit() && !shark->GetVehicleKit()->IsVehicleInUse();
        });

        if (waiting || !player->IsInMap(marsock))
            return;

        Position const dock(-1459.92f, -247.145f, -1.52f, 6.18f);
        marsock->SummonCreature(NPC_FRENZIED_REEF_SHARK, dock, TEMPSUMMON_MANUAL_DESPAWN);
    }
};

// -------------------------------------------------------------------------------------------------------------------
// 30613 Armored Carp, 30658 Huff & Puff
// -------------------------------------------------------------------------------------------------------------------

// 115369 - Spear Fish (item 80403): the nearest fish of the cone, conditions name the two kinds
class spell_anglers_spear_fish : public SpellScript
{
    PrepareSpellScript(spell_anglers_spear_fish);

    void KeepNearest(std::list<WorldObject*>& targets)
    {
        Unit* caster = GetCaster();
        targets.remove_if([](WorldObject* target)
        {
            return !target->IsCreature() || !target->ToCreature()->IsAlive();
        });
        if (targets.size() < 2)
            return;

        targets.sort([caster](WorldObject* left, WorldObject* right)
        {
            return caster->GetExactDistSq(left) < caster->GetExactDistSq(right);
        });
        targets.resize(1);
    }

    void HandleHit(SpellEffIndex /*effIndex*/)
    {
        Unit* fish = GetHitUnit();
        if (fish && fish->IsAlive())
            Unit::DealDamage(GetCaster(), fish, fish->GetHealth());
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_anglers_spear_fish::KeepNearest, EFFECT_0,
            TARGET_UNIT_CONE_ENTRY);
        OnEffectHitTarget += SpellEffectFn(spell_anglers_spear_fish::HandleHit, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};
}
}

void AddSC_dc_pandaria_the_anglers()
{
    using namespace DCPandaria;

    RegisterCreatureAI(npc_anglers_frenzied_reef_shark);
    RegisterSpellScript(spell_anglers_shark_ride);
    RegisterSpellScript(spell_anglers_spear_fish);
    new go_anglers_mysterious_whirlpool();
    new npc_anglers_marsock();
}
