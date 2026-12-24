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
 * Assault on Violet Hold (map 1544): Shivermaw.
 *
 * Follows boss_shivermaw.cpp of LegionCore Reforged (GPL-2.0-or-later like its bases).
 *
 *   boss_shivermaw                     creature 101951
 *   npc_vhl_ice_block                  creature 102301
 *
 * DC deltas vs Reforged:
 *   * In Reforged a missing break cast the tail sweep with every storm. Here each has its own round.
 *   * The stones of the storm fall at places the script draws, some of them where players stand.
 *   * The Ice Bomb freezes whoever stands on the lower floor (below 82). The block around a player is an enemy the
 *     others break. When all of them are frozen everybody comes free after six seconds; Reforged held them for
 *     thirty, and he finished them off.
 *   * The bomb falls by a timer, so a flight that is cut short cannot leave him in the air.
 *   * Heroic: Frigid Winds hit everybody every three seconds for eighteen seconds, from him. As written each player
 *     would send its own waves over the others.
 */

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "violet_hold_legion_dc.h"

namespace VioletHoldLegion::Shivermaw
{
enum Texts
{
    EMOTE_ICE_BOMB                  = 0
};

enum Spells
{
    SPELL_FROST_BREATH              = 201379,
    SPELL_RELENTLESS_STORM          = 201672,
    SPELL_RELENTLESS_STORM_DAMAGE   = 201852,
    SPELL_TAIL_SWEEP                = 201354,
    SPELL_WING_BUFFET               = 201355,
    SPELL_ICE_BOMB                  = 201960,
    SPELL_ICE_BOMB_DAMAGE           = 201961,
    SPELL_FROZEN                    = 202037,
    SPELL_CHILL                     = 202065
};

enum Events
{
    EVENT_FROST_BREATH              = 1,
    EVENT_RELENTLESS_STORM,
    EVENT_TAIL_SWEEP,
    EVENT_WING_BUFFET,
    EVENT_TAKE_OFF,
    EVENT_ICE_BOMB,
    EVENT_ICE_BOMB_HITS,
    EVENT_LAND,
    EVENT_LANDED,
    EVENT_FRIGID_WINDS,
    EVENT_CHILL
};

uint32 const NPC_ICE_BLOCK          = 102301;
float const UpperFloorZ             = 82.0f;

Position const FlightSpot           = { 4632.15f, 4016.52f, 100.0f, 3.1f };
Position const LandingSpot          = { 4632.15f, 4016.52f, 78.0f, 3.1f };

struct boss_shivermaw : public VHLBossAI
{
    boss_shivermaw(Creature* creature) : VHLBossAI(creature, DATA_SHIVERMAW) { }

    void ResetFight() override
    {
        SetFlying(false);
        FreeEverybody();
    }

    void StartFight(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_FROST_BREATH, 5s);
        events.ScheduleEvent(EVENT_RELENTLESS_STORM, 10s);
        events.ScheduleEvent(EVENT_TAIL_SWEEP, 17s);
        events.ScheduleEvent(EVENT_TAKE_OFF, 40s);
        if (IsHeroic())
            events.ScheduleEvent(EVENT_FRIGID_WINDS, 27s);
    }

    void EndFight() override
    {
        FreeEverybody();
        if (_isFlying)
            me->GetMotionMaster()->MoveFall();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_FROST_BREATH:
                if (Unit* victim = me->GetVictim())
                    FaceNow(me, me->GetAngle(victim));
                DoCastSelf(SPELL_FROST_BREATH);
                events.ScheduleEvent(EVENT_FROST_BREATH, 26s);
                break;
            case EVENT_RELENTLESS_STORM:
                DoCastSelf(SPELL_RELENTLESS_STORM);
                ScheduleStorm();
                events.ScheduleEvent(EVENT_RELENTLESS_STORM, 20s);
                break;
            case EVENT_TAIL_SWEEP:
                DoCastSelf(SPELL_TAIL_SWEEP);
                events.ScheduleEvent(EVENT_WING_BUFFET, 3s);
                events.ScheduleEvent(EVENT_TAIL_SWEEP, 21s);
                break;
            case EVENT_WING_BUFFET:
                DoCastSelf(SPELL_WING_BUFFET);
                break;
            case EVENT_TAKE_OFF:
                SetFlying(true);
                me->SetReactState(REACT_PASSIVE);
                me->AttackStop();
                me->GetMotionMaster()->Clear();
                me->GetMotionMaster()->MovePoint(POINT_AIR, FlightSpot, FORCED_MOVEMENT_NONE, 20.0f, false);
                // Nothing else starts before he has been down again for a moment.
                events.DelayEvents(16s);
                events.ScheduleEvent(EVENT_ICE_BOMB, 4s);
                events.ScheduleEvent(EVENT_TAKE_OFF, 60s);
                break;
            case EVENT_ICE_BOMB:
                SayToMap(me, EMOTE_ICE_BOMB);
                events.ScheduleEvent(EVENT_ICE_BOMB_HITS, 5s);
                break;
            case EVENT_ICE_BOMB_HITS:
                IceBomb();
                events.ScheduleEvent(EVENT_LAND, 1s);
                break;
            case EVENT_LAND:
                me->GetMotionMaster()->Clear();
                me->GetMotionMaster()->MovePoint(POINT_GROUND, LandingSpot, FORCED_MOVEMENT_NONE, 20.0f, false);
                events.ScheduleEvent(EVENT_LANDED, 2s);
                break;
            case EVENT_LANDED:
                me->NearTeleportTo(LandingSpot.GetPositionX(), LandingSpot.GetPositionY(), LandingSpot.GetPositionZ(),
                    me->GetOrientation());
                SetFlying(false);
                me->SetReactState(REACT_AGGRESSIVE);
                if (Unit* target = SelectTarget(SelectTargetMethod::MaxThreat, 0, 0.0f, true))
                    AttackStart(target);
                break;
            case EVENT_FRIGID_WINDS:
                _chills = 6;
                events.ScheduleEvent(EVENT_CHILL, 1s);
                events.ScheduleEvent(EVENT_FRIGID_WINDS, 60s);
                break;
            case EVENT_CHILL:
                DoCastSelf(SPELL_CHILL, true);
                if (--_chills)
                    events.ScheduleEvent(EVENT_CHILL, 3s);
                break;
            default:
                break;
        }
    }

private:
    void SetFlying(bool flying)
    {
        _isFlying = flying;
        me->SetCanFly(flying);
        me->SetDisableGravity(flying);
    }

    // Twelve stones (heroic sixteen) in four seconds: two fall near players, the others somewhere in the hall.
    void ScheduleStorm()
    {
        uint8 const stones = IsHeroic() ? 16 : 12;
        for (uint8 i = 0; i < stones; ++i)
            scheduler.Schedule(200ms + 300ms * i, [this, i](TaskContext /*context*/)
            {
                Position spot = FloorSpotNear(me, 4.0f, 40.0f);
                if (i % 6 == 0)
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 60.0f, true))
                        spot = target->GetNearPosition(frand(1.0f, 4.0f), frand(0.0f, 2.0f * float(M_PI)));

                me->CastSpell(spot.GetPositionX(), spot.GetPositionY(), spot.GetPositionZ(),
                    SPELL_RELENTLESS_STORM_DAMAGE, true);
            });
    }

    void IceBomb()
    {
        me->CastSpell(LandingSpot.GetPositionX(), LandingSpot.GetPositionY(), LandingSpot.GetPositionZ(),
            SPELL_ICE_BOMB_DAMAGE, true);

        bool isAnybodyFree = false;
        for (Player* player : LivingPlayers(me->GetMap()))
        {
            if (player->GetPositionZ() >= UpperFloorZ)
            {
                isAnybodyFree = true;
                continue;
            }

            DoCast(player, SPELL_FROZEN, true);
            if (Creature* block = me->SummonCreature(NPC_ICE_BLOCK, player->GetPosition(), TEMPSUMMON_TIMED_DESPAWN,
                30000))
                block->AI()->SetGUID(player->GetGUID());
        }

        // In the scheduler, not among the events: they stand still while he lands.
        if (!isAnybodyFree)
            scheduler.Schedule(6s, [this](TaskContext /*context*/)
            {
                FreeEverybody();
            });
    }

    void FreeEverybody()
    {
        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_FROZEN);
        summons.DespawnEntry(NPC_ICE_BLOCK);
    }

    uint8 _chills = 0;
    bool _isFlying = false;
};

struct npc_vhl_ice_block : public ScriptedAI
{
    npc_vhl_ice_block(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatMovement(false);
    }

    void SetGUID(ObjectGuid const& guid, int32 /*id*/) override
    {
        _player = guid;
    }

    void JustDied(Unit* /*killer*/) override
    {
        if (Player* player = ObjectAccessor::GetPlayer(*me, _player))
            player->RemoveAurasDueToSpell(SPELL_FROZEN);
        me->DespawnOrUnsummon(500ms);
    }

    void UpdateAI(uint32 diff) override
    {
        // The ice goes when its player is dead or free.
        if (_check > diff)
        {
            _check -= diff;
            return;
        }

        _check = 1000;
        Player* player = ObjectAccessor::GetPlayer(*me, _player);
        if (me->IsAlive() && (!player || !player->HasAura(SPELL_FROZEN)))
            me->DespawnOrUnsummon();
    }

private:
    ObjectGuid _player;
    uint32 _check = 2000;
};
}

void AddSC_boss_shivermaw_dc()
{
    using namespace VioletHoldLegion;
    using namespace VioletHoldLegion::Shivermaw;

    RegisterVHLCreatureAI(boss_shivermaw);
    RegisterVHLCreatureAI(npc_vhl_ice_block);
}
