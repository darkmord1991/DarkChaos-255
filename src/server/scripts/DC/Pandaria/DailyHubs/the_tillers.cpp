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
 * The Tillers (map 870, Halfhill in the Valley of the Four Winds), faction 1272, level 230. Everything but the kite is
 * SmartAI.
 *
 *   npc_tillers_wing_nga         60231     30317   Water, Water Everywhere: lends a kite
 *   npc_tillers_fungs_kite       63274     30317   flown by the player, who throws water (64558) on Dusty Spots 59574
 *
 * MoP's kite follows a path of its own; no source has it, so here the player steers. A kite without a rider goes at
 * once, one that nobody boards after ten seconds, every one after ten minutes. Whoever leaves it in the air gets a
 * parachute.
 */

#include "Creature.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "QuestDef.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "TemporarySummon.h"
#include "Vehicle.h"
#include "../pandaria_script_helpers.h"

namespace DCPandaria
{
namespace
{
enum TillersData
{
    QUEST_WATER_WATER_EVERYWHERE    = 30317,

    NPC_FUNGS_KITE                  = 63274,

    MENU_WING_NGA                   = 60231,
    OPTION_KITE                     = 1,

    SPELL_PARACHUTE                 = 45472,

    TEXT_TOO_FAR                    = 0,
    TEXT_DONE                       = 1
};

// Wing Nga in Halfhill: the kite belongs to the fields around the market
Position const KiteHome = { -221.9f, 461.7f, 185.5f, 0.0f };
}

// Wing Nga 60231: the options and their conditions are in gossip_menu_option and conditions
struct npc_tillers_wing_nga : public ScriptedAI
{
    explicit npc_tillers_wing_nga(Creature* creature) : ScriptedAI(creature) { }

    void sGossipSelect(Player* player, uint32 menuId, uint32 option) override
    {
        if (menuId != MENU_WING_NGA || option != OPTION_KITE)
            return;

        CloseGossipMenuFor(player);

        if (player->GetQuestStatus(QUEST_WATER_WATER_EVERYWHERE) != QUEST_STATUS_INCOMPLETE || player->GetVehicle()
            || player->IsInCombat() || !player->IsAlive() || HasOwnSummonNear(player, NPC_FUNGS_KITE, 50.0f))
            return;

        player->Dismount();
        player->RemoveAurasByType(SPELL_AURA_MOUNTED);

        Position place = player->GetPosition();
        place.m_positionZ += 3.0f;
        if (TempSummon* kite = player->SummonCreature(NPC_FUNGS_KITE, place, TEMPSUMMON_MANUAL_DESPAWN))
            player->EnterVehicle(kite, 0);
    }
};

// Fung's Kite 63274
struct npc_tillers_fungs_kite : public ScriptedAI
{
    explicit npc_tillers_fungs_kite(Creature* creature) : ScriptedAI(creature) { }

    void AttackStart(Unit* /*who*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }
    void OnCharmed(bool /*apply*/) override { }             // the script goes on while the player steers

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCanFly(true);
        me->SetSpeed(MOVE_FLIGHT, 2.0f);
    }

    void PassengerBoarded(Unit* passenger, int8 /*seatId*/, bool apply) override
    {
        if (!passenger->IsPlayer())
            return;

        if (apply)
        {
            _rider = passenger->GetGUID();
            return;
        }

        if (passenger->IsInWorld() && passenger->IsAlive())
            passenger->CastSpell(passenger, SPELL_PARACHUTE, true);

        _over = true;
        me->DespawnOrUnsummon(500ms);
    }

    void UpdateAI(uint32 diff) override
    {
        if (_over)
            return;

        _age += diff;
        _check += diff;
        if (_check < 2 * IN_MILLISECONDS)
            return;

        _check = 0;
        Player* rider = _rider ? ObjectAccessor::GetPlayer(*me, _rider) : nullptr;
        if (!rider)
        {
            if (_rider || _age >= 10 * IN_MILLISECONDS)
                Leave();

            return;
        }

        float const away = me->GetExactDist2d(KiteHome);
        if (_age >= 10 * MINUTE * IN_MILLISECONDS || away > 1300.0f)
        {
            Leave();
            return;
        }

        if (away > 1100.0f)
        {
            if (!_warned)
                SayIfText(me, TEXT_TOO_FAR, rider);

            _warned = true;
        }
        else
            _warned = false;

        if (!_told && rider->GetQuestStatus(QUEST_WATER_WATER_EVERYWHERE) != QUEST_STATUS_INCOMPLETE)
        {
            _told = true;
            SayIfText(me, TEXT_DONE, rider);
        }
    }

private:
    void Leave()
    {
        // The rider's exit comes back through PassengerBoarded, which has the parachute
        if (Vehicle* kite = me->GetVehicleKit())
            kite->RemoveAllPassengers();

        _over = true;
        me->DespawnOrUnsummon(500ms);
    }

    ObjectGuid _rider;
    uint32 _age = 0;
    uint32 _check = 0;
    bool _warned = false;
    bool _told = false;
    bool _over = false;
};
}

void AddSC_dc_pandaria_the_tillers()
{
    using namespace DCPandaria;

    RegisterCreatureAI(npc_tillers_wing_nga);
    RegisterCreatureAI(npc_tillers_fungs_kite);
}
