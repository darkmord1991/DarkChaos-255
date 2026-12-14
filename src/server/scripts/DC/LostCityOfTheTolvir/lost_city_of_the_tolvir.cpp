/*
 * This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

// DarkChaos downport of the Lost City of the Tol'vir trash scripts (pre-fight Augh, wind tunnels), from CataTC 4.3.4.
// AC deltas vs the source:
//   * CreatureScript wrapper            -> RegisterLostCityOfTheTolvirAI struct
//   * SetDisableGravity(apply, packet)  -> SetDisableGravity(apply)
//   * SetExtraUnitMovementFlags         -> dropped (no-strafe / no-jump flags are cosmetic)
//   * SlipstreamEvent (BasicEvent)      -> lambda on the passenger's event processor; the event dies with it
//   * Slipstream 85016 is a Cata spline-path spell: on 3.3.5 it may only lift the player (open item, see
//     worlddb/LostCityOfTheTolvir/00_SOURCES_AND_ASSETS.md).

#include "ObjectAccessor.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "lost_city_of_the_tolvir.h"

namespace LostCityOfTheTolvir
{
enum Texts
{
    SAY_AGGRO       = 0,
    SAY_SMOKE_BOMB  = 1
};

enum Events
{
    EVENT_SMOKE_BOMB = 1,
    EVENT_EJECT_ALL_PASSENGERS
};

enum Spells
{
    SPELL_SMOKE_BOMB                    = 84768,
    SPELL_GENERIC_EJECT_ALL_PASSENGERS  = 79737,
    SPELL_RIDE_VEHICLE                  = 93970,
    SPELL_SLIPSTREAM                    = 85016
};

struct npc_lct_augh : public ScriptedAI
{
    npc_lct_augh(Creature* creature) : ScriptedAI(creature), _finishedPreFight(false) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        Talk(SAY_AGGRO);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damagetype*/,
        SpellSchoolMask /*damageSchoolMask*/) override
    {
        if (me->HealthBelowPctDamaged(50, damage) && !_finishedPreFight)
        {
            me->AttackStop();
            me->SetReactState(REACT_PASSIVE);
            me->RemoveAllAuras();
            DoCastSelf(SPELL_SMOKE_BOMB, true);
            Talk(SAY_SMOKE_BOMB);
            _events.ScheduleEvent(EVENT_SMOKE_BOMB, 800ms);
            _finishedPreFight = true;
        }

        // Augh does not die here: he comes back as the heroic boss after Lockmaw
        if (damage >= me->GetHealth())
            damage = me->GetHealth() - 1;
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim() && !_finishedPreFight)
            return;

        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            if (eventId == EVENT_SMOKE_BOMB)
            {
                DoCastSelf(SPELL_SMOKE_BOMB);
                me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
                me->SetImmuneToAll(true);
                me->DespawnOrUnsummon(1200ms);
            }
        }

        DoMeleeAttackIfReady();
    }

private:
    EventMap _events;
    bool _finishedPreFight;
};

struct npc_lct_wind_tunnel_landing_zone : public ScriptedAI
{
    npc_lct_wind_tunnel_landing_zone(Creature* creature) : ScriptedAI(creature)
    {
        me->SetDisableGravity(true);
    }

    void PassengerBoarded(Unit* who, int8 /*seatId*/, bool apply) override
    {
        if (!who)
            return;

        if (apply)
        {
            who->SetDisableGravity(true);
            _events.ScheduleEvent(EVENT_EJECT_ALL_PASSENGERS, 1500ms);
        }
        else
            who->SetDisableGravity(false);
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
            if (eventId == EVENT_EJECT_ALL_PASSENGERS)
                DoCast(me, SPELL_GENERIC_EJECT_ALL_PASSENGERS);
    }

private:
    EventMap _events;
};

struct npc_lct_wind_tunnel : public ScriptedAI
{
    npc_lct_wind_tunnel(Creature* creature) : ScriptedAI(creature) { }

    void PassengerBoarded(Unit* who, int8 /*seatId*/, bool apply) override
    {
        if (!who || !apply)
            return;

        who->SetDisableGravity(true);
        ObjectGuid const windTunnelGUID = me->GetGUID();
        who->m_Events.AddEventAtOffset([who, windTunnelGUID]()
        {
            if (Creature* windTunnel = ObjectAccessor::GetCreature(*who, windTunnelGUID))
                windTunnel->CastSpell(who, SPELL_SLIPSTREAM);
        }, 500ms);
    }
};
}

void AddSC_lost_city_of_the_tolvir()
{
    using namespace LostCityOfTheTolvir;
    RegisterLostCityOfTheTolvirAI(npc_lct_augh);
    RegisterLostCityOfTheTolvirAI(npc_lct_wind_tunnel_landing_zone);
    RegisterLostCityOfTheTolvirAI(npc_lct_wind_tunnel);
}
