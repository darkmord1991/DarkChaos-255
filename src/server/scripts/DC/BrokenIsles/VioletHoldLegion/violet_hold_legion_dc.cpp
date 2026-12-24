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
 * Assault on Violet Hold (map 1544): Sinclari, the guards, the invaders, the keepers of the portals and Lord Malgath.
 *
 * Follows violet_hold_legion.cpp of LegionCore Reforged (GPL-2.0-or-later like its bases).
 *
 *   npc_vhl_sinclari                   creature 102278
 *   npc_vhl_guard                      creature 102266
 *   npc_vhl_portal                     creatures 102279, 102281
 *   npc_vhl_intro_demon                creatures 102269, 102270, 102272, 102273
 *   npc_vhl_invader                    creatures 102368, 102369, 102370, 102380
 *   npc_vhl_elite                      creatures 102395, 102397, 102398, 102400
 *   npc_vhl_portal_keeper              creatures 102302, 102335, 102336, 102337
 *   npc_vhl_soul_vortex                creature 103312
 *   npc_vhl_eyebomb                    creature 103146
 *   npc_vhl_lord_malgath               creature 102282
 *   npc_vhl_shadow_beast               creature 103561
 *
 * DC deltas vs Reforged:
 *   * The course of the event stands in the instance script; here are the fights only.
 *   * A keeper lives for about half a minute. Reforged's first casts came after 20 to 30 seconds, here after 5 to 15.
 *   * An invader that loses its target goes on to the door from where it stands. It does not run back to its portal.
 *   * Areas of Legion's kind are held by the scripts (whirlwind, vortex, shadows): 3.3.5 has no aura for them.
 *   * The guards and the demons of the prelude hit each other with a share of their health, in both directions by
 *     script, so that their fight looks the same at every level.
 */

#include "Creature.h"
#include "CreatureScript.h"
#include "GameObject.h"
#include "InstanceScript.h"
#include "PassiveAI.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "violet_hold_legion_dc.h"

namespace VioletHoldLegion::Hall
{
enum Spells
{
    // Invaders
    SPELL_DESTRUCTIVE_WHIRLWIND     = 205115,
    SPELL_WHIRLWIND_AREA            = 205116,
    SPELL_RAVENOUS_ASSAULT          = 205108,
    SPELL_SUNDER_ARMOR              = 205513,
    SPELL_INCINERATE                = 205123,

    // Elite squads
    SPELL_FEL_BLIND                 = 205097,
    SPELL_SHADOW_MENDING            = 205099,
    SPELL_SOUL_ERUPTION             = 205101,
    SPELL_SHADOW_BLAST              = 205103,
    SPELL_SHIELD                    = 182405,
    SPELL_WRATHS_SHIELD             = 205082,

    // Keepers and guardians
    SPELL_MIND_SPIKE                = 204028,
    SPELL_SHIELD_OF_EYES            = 204140,
    SPELL_EYEBOMB                   = 204121,
    SPELL_SOUL_EXHAUSTION           = 204517,
    SPELL_SOUL_VORTEX               = 204465,
    SPELL_SOUL_EXPLOSION            = 204498,
    SPELL_FEL_DESTRUCTION           = 204876,
    SPELL_SOUL_SLASH                = 204895,
    SPELL_MIND_BLAST                = 204951,
    SPELL_CARRION_SWARM             = 204901,

    // Lord Malgath
    SPELL_FEL_SLASH                 = 205046,
    SPELL_SHADOW_BOMB               = 204962,
    SPELL_SHADOW_EXPLOSION          = 204961,
    SPELL_SHADOW_BOLT_VOLLEY        = 204963,
    SPELL_SEEPING_SHADOWS           = 205015,
    SPELL_SEEPING_SHADOWS_DAMAGE    = 205014
};

enum Events
{
    EVENT_ABILITY_1                 = 1,
    EVENT_ABILITY_2,
    EVENT_ABILITY_3,
    EVENT_ABILITY_4,
    EVENT_SHADOW_EXPLOSION
};

enum MalgathTexts
{
    SAY_MALGATH_DEFEATED            = 5
};

uint32 const NpcTextSinclariStart   = 28226;
uint32 const NpcTextDefault         = 907;          // "Greetings, $n."

enum SinclariGossip
{
    GOSSIP_START                    = GOSSIP_ACTION_INFO_DEF + 1,
    GOSSIP_SEND_ME_IN
};

// ---- Lieutenant Sinclari --------------------------------------------------------------------------------------------

struct npc_vhl_sinclariAI : public ScriptedAI
{
    npc_vhl_sinclariAI(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_RETREAT)
        {
            me->SetWalk(false);
            me->GetMotionMaster()->MovePoint(0, GuardExit);
        }
        else if (action == ACTION_RETURN)
        {
            Position const& home = me->GetHomePosition();
            me->GetMotionMaster()->Clear();
            me->GetMotionMaster()->MoveIdle();
            me->NearTeleportTo(home.GetPositionX(), home.GetPositionY(), home.GetPositionZ(), home.GetOrientation());
        }
    }

    void UpdateAI(uint32 /*diff*/) override { }
};

class npc_vhl_sinclari : public CreatureScript
{
public:
    npc_vhl_sinclari() : CreatureScript("npc_vhl_sinclari") { }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        InstanceScript* instance = creature->GetInstanceScript();
        if (!instance)
            return false;

        ClearGossipMenuFor(player);
        if (creature->IsQuestGiver())
            player->PrepareQuestMenu(creature->GetGUID());

        uint32 textId = NpcTextDefault;
        switch (instance->GetData(DATA_EVENT_STATE))
        {
            case NOT_STARTED:
            case FAIL:
                textId = NpcTextSinclariStart;
                AddGossipItemFor(player, GOSSIP_ICON_CHAT,
                    "Get your people to safety, we'll keep the Legion's forces at bay.", GOSSIP_SENDER_MAIN,
                    GOSSIP_START);
                break;
            case IN_PROGRESS:
                AddGossipItemFor(player, GOSSIP_ICON_CHAT, "I'm not fighting, so send me in now!", GOSSIP_SENDER_MAIN,
                    GOSSIP_SEND_ME_IN);
                break;
            default:
                break;
        }

        SendGossipMenuFor(player, textId, creature->GetGUID());
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
    {
        CloseGossipMenuFor(player);
        InstanceScript* instance = creature->GetInstanceScript();
        if (!instance)
            return true;

        // A menu that was left open must not start a running event again: the instance script looks at the state.
        if (action == GOSSIP_START)
            instance->SetData(DATA_EVENT_STATE, SPECIAL);
        else if (action == GOSSIP_SEND_ME_IN && instance->GetData(DATA_EVENT_STATE) == IN_PROGRESS)
            player->NearTeleportTo(HallInsideDoor.GetPositionX(), HallInsideDoor.GetPositionY(),
                HallInsideDoor.GetPositionZ(), HallInsideDoor.GetOrientation());

        return true;
    }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetVHLAI<npc_vhl_sinclariAI>(creature);
    }
};

// ---- the prelude ----------------------------------------------------------------------------------------------------

struct npc_vhl_guard : public ScriptedAI
{
    npc_vhl_guard(Creature* creature) : ScriptedAI(creature) { }

    void DoAction(int32 action) override
    {
        if (action == ACTION_RETREAT)
        {
            _isAway = true;
            me->SetReactState(REACT_PASSIVE);
            me->CombatStop(true);
            me->SetImmuneToAll(true);
            me->SetWalk(false);
            me->GetMotionMaster()->Clear();
            me->GetMotionMaster()->MovePoint(1, GuardExit);
        }
        else if (action == ACTION_RETURN && _isAway)
        {
            Position const& home = me->GetHomePosition();
            _isAway = false;
            me->GetMotionMaster()->Clear();
            me->GetMotionMaster()->MoveIdle();
            me->NearTeleportTo(home.GetPositionX(), home.GetPositionY(), home.GetPositionZ(), home.GetOrientation());
            me->SetImmuneToAll(false);
            me->SetReactState(REACT_AGGRESSIVE);
            me->SetVisible(true);
        }
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == 1 && _isAway)
            me->SetVisible(false);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damagetype*/,
        SpellSchoolMask /*damageSchoolMask*/) override
    {
        // The guards hold until the group is ready, whatever the demons do.
        if (attacker && attacker->IsCreature() && !attacker->IsControlledByPlayer())
            damage = 0;
    }

    void UpdateAI(uint32 /*diff*/) override
    {
        if (!_isAway && UpdateVictim())
            DoMeleeAttackIfReady();
    }

private:
    bool _isAway = false;
};

struct npc_vhl_portal : public NullCreatureAI
{
    npc_vhl_portal(Creature* creature) : NullCreatureAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetImmuneToAll(true);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
    }
};

struct npc_vhl_intro_demon : public ScriptedAI
{
    npc_vhl_intro_demon(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _search = 1500;
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damagetype*/,
        SpellSchoolMask /*damageSchoolMask*/) override
    {
        if (attacker && attacker->IsCreature() && !attacker->IsControlledByPlayer())
            damage = me->CountPctFromMaxHealth(5);
    }

    void UpdateAI(uint32 diff) override
    {
        if (UpdateVictim())
        {
            DoMeleeAttackIfReady();
            return;
        }

        if (_search > diff)
        {
            _search -= diff;
            return;
        }

        _search = 3000;
        if (Creature* guard = me->FindNearestCreature(NPC_GUARD, 120.0f))
            if (guard->IsVisible() && !guard->HasReactState(REACT_PASSIVE))
            {
                AttackStart(guard);
                if (guard->IsAIEnabled && !guard->GetVictim())
                    guard->AI()->AttackStart(me);
            }
    }

private:
    uint32 _search = 1500;
};

// ---- the invasion ---------------------------------------------------------------------------------------------------

// What invaders, elite squads and keepers share: the way to the main door for those that march, and the round of
// abilities. Each kind says in ScheduleAbilities() and UseAbility() what it does.
struct InvasionAI : public ScriptedAI
{
    InvasionAI(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        events.Reset();
        _isAtDoor = false;
        _wait = 1500;
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _isAtDoor = false;
        ScheduleAbilities();
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        // On from here, not back to the portal.
        me->SetHomePosition(me->GetPosition());
        ScriptedAI::EnterEvadeMode(why);
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_MARCH)
            _isMarching = true;
    }

    uint32 GetData(uint32 type) const override
    {
        return type == DATA_AT_DOOR && _isAtDoor ? 1 : 0;
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == POINT_DOOR && !me->IsInCombat())
            ReachDoor();
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
        {
            if (_isMarching && !me->IsInCombat() && !me->HasUnitState(UNIT_STATE_EVADE))
                UpdateMarch(diff);
            return;
        }

        events.Update(diff);
        WhileFighting(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 const eventId = events.ExecuteEvent())
        {
            UseAbility(eventId);
            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

protected:
    virtual void ScheduleAbilities() { }
    virtual void UseAbility(uint32 /*eventId*/) { }
    virtual void WhileFighting(uint32 /*diff*/) { }

    Unit* RandomTarget(float range)
    {
        return SelectTarget(SelectTargetMethod::Random, 0, range, true);
    }

    bool _isMarching = false;

private:
    void ReachDoor()
    {
        _isAtDoor = true;
        _wait = 1000;
        me->SetFacingTo(DoorSeal.GetOrientation());
    }

    void UpdateMarch(uint32 diff)
    {
        if (_wait > diff)
        {
            _wait -= diff;
            return;
        }

        if (_isAtDoor)
        {
            _wait = 2000;
            me->HandleEmoteCommand(EMOTE_ONESHOT_ATTACK_UNARMED);
            return;
        }

        _wait = 3000;
        if (me->IsWithinDist3d(&DoorSeal, 9.0f))
        {
            ReachDoor();
            return;
        }

        if (!me->isMoving())
        {
            Position spot = DoorSeal;
            spot.m_positionX += frand(-3.0f, 3.0f);
            spot.m_positionY += frand(-5.0f, 5.0f);
            me->SetWalk(false);
            me->GetMotionMaster()->MovePoint(POINT_DOOR, spot);
        }
    }

    bool _isAtDoor = false;
    uint32 _wait = 1500;
};

struct npc_vhl_invader : public InvasionAI
{
    npc_vhl_invader(Creature* creature) : InvasionAI(creature)
    {
        _isMarching = true;
    }

    void ScheduleAbilities() override
    {
        if (roll_chance_i(15))
            Talk(0);

        switch (me->GetEntry())
        {
            case NPC_SHADOW_COUNCIL_WARLOCK:
                events.ScheduleEvent(EVENT_ABILITY_1, 1s, 3s);
                break;
            case NPC_EREDAR_INVADER:
                events.ScheduleEvent(EVENT_ABILITY_1, 3s, 6s);
                break;
            default:
                events.ScheduleEvent(EVENT_ABILITY_1, 6s, 12s);
                break;
        }
    }

    void UseAbility(uint32 /*eventId*/) override
    {
        switch (me->GetEntry())
        {
            case NPC_FELGUARD_DESTROYER:
                DoCastSelf(SPELL_DESTRUCTIVE_WHIRLWIND);
                events.ScheduleEvent(EVENT_ABILITY_1, 15s);
                break;
            case NPC_FELSTALKER_RAVENER:
                DoCastSelf(SPELL_RAVENOUS_ASSAULT);
                events.ScheduleEvent(EVENT_ABILITY_1, 20s);
                break;
            case NPC_EREDAR_INVADER:
                DoCastVictim(SPELL_SUNDER_ARMOR);
                events.ScheduleEvent(EVENT_ABILITY_1, 10s);
                break;
            case NPC_SHADOW_COUNCIL_WARLOCK:
                DoCastVictim(SPELL_INCINERATE);
                events.ScheduleEvent(EVENT_ABILITY_1, 6s, 8s);
                break;
            default:
                break;
        }
    }

    void WhileFighting(uint32 diff) override
    {
        if (!me->HasAura(SPELL_DESTRUCTIVE_WHIRLWIND))
            return;

        if (_area > diff)
        {
            _area -= diff;
            return;
        }

        _area = 500;
        HoldAuraInside(me, 4.5f, SPELL_WHIRLWIND_AREA, 1000);
    }

private:
    uint32 _area = 0;
};

struct npc_vhl_elite : public InvasionAI
{
    npc_vhl_elite(Creature* creature) : InvasionAI(creature) { }

    void InitializeAI() override
    {
        ScriptedAI::InitializeAI();
        // The squad comes for the group, not for the door.
        scheduler.Schedule(1500ms, [this](TaskContext context)
        {
            if (!me->IsInCombat())
                DoZoneInCombat();
            context.Repeat(10s);
        });
    }

    void ScheduleAbilities() override
    {
        switch (me->GetEntry())
        {
            case NPC_INFILTRATOR_ASSASSIN:
                Talk(roll_chance_i(50) ? 0 : 1);
                events.ScheduleEvent(EVENT_ABILITY_1, 8s);
                break;
            case NPC_EREDAR_SHADOW_MENDER:
                DoCastSelf(SPELL_SHADOW_MENDING, true);
                events.ScheduleEvent(EVENT_ABILITY_1, 3s);
                events.ScheduleEvent(EVENT_ABILITY_2, 13s);
                break;
            case NPC_WRATHLORD_BULWARK:
                DoCastSelf(SPELL_SHIELD, true);
                events.ScheduleEvent(EVENT_ABILITY_1, 7s);
                break;
            default:
                break;
        }
    }

    void UseAbility(uint32 eventId) override
    {
        switch (me->GetEntry())
        {
            case NPC_INFILTRATOR_ASSASSIN:
                if (Unit* target = RandomTarget(30.0f))
                    DoCast(target, SPELL_FEL_BLIND);
                events.ScheduleEvent(eventId, 20s);
                break;
            case NPC_EREDAR_SHADOW_MENDER:
                if (eventId == EVENT_ABILITY_1)
                {
                    if (Unit* target = RandomTarget(40.0f))
                        DoCast(target, SPELL_SHADOW_BLAST);
                    events.ScheduleEvent(eventId, 7s);
                    break;
                }

                if (Unit* target = RandomTarget(40.0f))
                    me->CastSpell(target->GetPositionX(), target->GetPositionY(), target->GetPositionZ(),
                        SPELL_SOUL_ERUPTION, true);
                events.ScheduleEvent(eventId, 16s);
                break;
            case NPC_WRATHLORD_BULWARK:
                if (Unit* target = RandomTarget(40.0f))
                    DoCast(target, SPELL_WRATHS_SHIELD);
                events.ScheduleEvent(eventId, 14s);
                break;
            default:
                break;
        }
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
        InvasionAI::UpdateAI(diff);
    }
};

struct npc_vhl_portal_keeper : public InvasionAI
{
    npc_vhl_portal_keeper(Creature* creature) : InvasionAI(creature), summons(creature) { }

    void Reset() override
    {
        InvasionAI::Reset();
        summons.DespawnAll();
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
    }

    void ScheduleAbilities() override
    {
        switch (me->GetEntry())
        {
            case NPC_GUARDIAN_EYES:
                events.ScheduleEvent(EVENT_ABILITY_1, 4s);
                events.ScheduleEvent(EVENT_ABILITY_2, 9s);
                events.ScheduleEvent(EVENT_ABILITY_3, 16s);
                break;
            case NPC_GUARDIAN_SOULS:
                Talk(1);
                events.ScheduleEvent(EVENT_ABILITY_1, 8s);
                events.ScheduleEvent(EVENT_ABILITY_2, 13s);
                break;
            case NPC_KEEPER_AXE:
                events.ScheduleEvent(EVENT_ABILITY_1, 6s);
                events.ScheduleEvent(EVENT_ABILITY_2, 12s);
                break;
            case NPC_KEEPER_DREADLORD:
                events.ScheduleEvent(EVENT_ABILITY_1, 4s);
                events.ScheduleEvent(EVENT_ABILITY_2, 12s);
                break;
            default:
                break;
        }
    }

    void UseAbility(uint32 eventId) override
    {
        switch (me->GetEntry())
        {
            case NPC_GUARDIAN_EYES:
                if (eventId == EVENT_ABILITY_1)
                {
                    DoCastVictim(SPELL_MIND_SPIKE);
                    events.ScheduleEvent(eventId, 7s);
                }
                else if (eventId == EVENT_ABILITY_2)
                {
                    SummonNearTarget(NPC_EYEBOMB, 6000);
                    events.ScheduleEvent(eventId, 15s);
                }
                else
                {
                    DoCastSelf(SPELL_SHIELD_OF_EYES);
                    events.ScheduleEvent(eventId, 30s);
                }
                break;
            case NPC_GUARDIAN_SOULS:
                if (eventId == EVENT_ABILITY_1)
                {
                    if (Unit* target = RandomTarget(40.0f))
                        DoCast(target, SPELL_SOUL_EXHAUSTION);
                    events.ScheduleEvent(eventId, 16s);
                }
                else
                {
                    SummonNearTarget(NPC_SOUL_VORTEX, 20000);
                    events.ScheduleEvent(eventId, 18s);
                }
                break;
            case NPC_KEEPER_AXE:
                if (eventId == EVENT_ABILITY_1)
                {
                    DoCastVictim(SPELL_SOUL_SLASH);
                    events.ScheduleEvent(eventId, 16s);
                }
                else
                {
                    DoCastSelf(SPELL_FEL_DESTRUCTION);
                    events.ScheduleEvent(eventId, 25s);
                }
                break;
            case NPC_KEEPER_DREADLORD:
                if (eventId == EVENT_ABILITY_1)
                {
                    if (Unit* target = RandomTarget(40.0f))
                        DoCast(target, SPELL_MIND_BLAST);
                    events.ScheduleEvent(eventId, 9s);
                }
                else
                {
                    DoCastVictim(SPELL_CARRION_SWARM);
                    events.ScheduleEvent(eventId, 20s);
                }
                break;
            default:
                break;
        }
    }

    void JustDied(Unit* /*killer*/) override
    {
        summons.DespawnAll();
        switch (me->GetEntry())
        {
            case NPC_GUARDIAN_EYES:
                SayToMap(me, urand(1, 5));
                break;
            case NPC_GUARDIAN_SOULS:
                SayToMap(me, RAND(2, 3, 5, 8));
                break;
            case NPC_KEEPER_AXE:
                SayToMap(me, 2);
                break;
            case NPC_KEEPER_DREADLORD:
                SayToMap(me, urand(1, 2));
                break;
            default:
                break;
        }
    }

private:
    void SummonNearTarget(uint32 entry, uint32 duration)
    {
        if (Unit* target = RandomTarget(40.0f))
            me->SummonCreature(entry, target->GetPosition(), TEMPSUMMON_TIMED_DESPAWN, duration);
    }

    SummonList summons;
};

// It opens slowly; whoever steps into it later is hit and it is gone.
struct npc_vhl_soul_vortex : public ScriptedAI
{
    npc_vhl_soul_vortex(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatMovement(false);
    }

    void Reset() override
    {
        DoCastSelf(SPELL_SOUL_VORTEX);
    }

    void UpdateAI(uint32 diff) override
    {
        if (_isSpent)
            return;

        if (_wait > diff)
        {
            _wait -= diff;
            return;
        }

        _wait = 300;
        for (Player* player : LivingPlayers(me->GetMap()))
        {
            if (!player->IsWithinDist3d(me, 3.0f))
                continue;

            _isSpent = true;
            me->InterruptNonMeleeSpells(true);
            DoCastSelf(SPELL_SOUL_EXPLOSION, true);
            me->DespawnOrUnsummon(1s);
            return;
        }
    }

private:
    uint32 _wait = 3000;
    bool _isSpent = false;
};

struct npc_vhl_eyebomb : public ScriptedAI
{
    npc_vhl_eyebomb(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatMovement(false);
    }

    void InitializeAI() override
    {
        ScriptedAI::InitializeAI();
        // Four seconds, then the aura sets off the blast and ends the bomb.
        DoCastSelf(SPELL_EYEBOMB, true);
    }

    void UpdateAI(uint32 /*diff*/) override { }
};

// ---- Lord Malgath ---------------------------------------------------------------------------------------------------

struct npc_vhl_lord_malgath : public ScriptedAI
{
    npc_vhl_lord_malgath(Creature* creature) : ScriptedAI(creature), summons(creature) { }

    void Reset() override
    {
        events.Reset();
        summons.DespawnAll();
        _bombTarget.Clear();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_ABILITY_1, 6s);
        events.ScheduleEvent(EVENT_ABILITY_2, 14s);
        events.ScheduleEvent(EVENT_ABILITY_3, 10s);
        events.ScheduleEvent(EVENT_ABILITY_4, 19s);
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
        DoZoneInCombat(summon);
    }

    void JustDied(Unit* /*killer*/) override
    {
        summons.DespawnAll();
        SayToMap(me, SAY_MALGATH_DEFEATED);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        switch (events.ExecuteEvent())
        {
            case EVENT_ABILITY_1:
                DoCastVictim(SPELL_FEL_SLASH);
                events.ScheduleEvent(EVENT_ABILITY_1, 12s, 17s);
                break;
            case EVENT_ABILITY_2:
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 60.0f, true))
                {
                    _bombTarget = target->GetGUID();
                    DoCast(target, SPELL_SHADOW_BOMB, true);
                    events.ScheduleEvent(EVENT_SHADOW_EXPLOSION, 8s);
                }
                events.ScheduleEvent(EVENT_ABILITY_2, 30s);
                break;
            case EVENT_SHADOW_EXPLOSION:
                // The bomb's aura only counts down here; the blast comes from its owner.
                if (Player* target = ObjectAccessor::GetPlayer(*me, _bombTarget))
                    if (target->IsAlive())
                        DoCast(target, SPELL_SHADOW_EXPLOSION, true);
                break;
            case EVENT_ABILITY_3:
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 60.0f, true))
                    DoCast(target, SPELL_SHADOW_BOLT_VOLLEY);
                events.ScheduleEvent(EVENT_ABILITY_3, 18s);
                break;
            case EVENT_ABILITY_4:
            {
                std::list<Unit*> targets;
                SelectTargetList(targets, 3, SelectTargetMethod::Random, 0, 60.0f, true);
                for (Unit* target : targets)
                    if (Creature* beast = me->SummonCreature(NPC_SHADOW_BEAST, target->GetNearPosition(6.0f,
                        frand(0.0f, 2.0f * float(M_PI))), TEMPSUMMON_TIMED_DESPAWN, 30000))
                        beast->AI()->AttackStart(target);
                events.ScheduleEvent(EVENT_ABILITY_4, 25s);
                break;
            }
            default:
                break;
        }

        DoMeleeAttackIfReady();
    }

private:
    SummonList summons;
    ObjectGuid _bombTarget;
};

struct npc_vhl_shadow_beast : public ScriptedAI
{
    npc_vhl_shadow_beast(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        DoCastSelf(SPELL_SEEPING_SHADOWS, true);
        _seep = 3000;
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        if (_seep > diff)
            _seep -= diff;
        else
        {
            _seep = 3000;
            if (Unit* victim = me->GetVictim())
                if (me->IsWithinCombatRange(victim, 6.0f))
                    DoCast(victim, SPELL_SEEPING_SHADOWS_DAMAGE, true);
        }

        DoMeleeAttackIfReady();
    }

private:
    uint32 _seep = 3000;
};
}

void AddSC_violet_hold_legion_dc()
{
    using namespace VioletHoldLegion;
    using namespace VioletHoldLegion::Hall;

    new npc_vhl_sinclari();
    RegisterVHLCreatureAI(npc_vhl_guard);
    RegisterVHLCreatureAI(npc_vhl_portal);
    RegisterVHLCreatureAI(npc_vhl_intro_demon);
    RegisterVHLCreatureAI(npc_vhl_invader);
    RegisterVHLCreatureAI(npc_vhl_elite);
    RegisterVHLCreatureAI(npc_vhl_portal_keeper);
    RegisterVHLCreatureAI(npc_vhl_soul_vortex);
    RegisterVHLCreatureAI(npc_vhl_eyebomb);
    RegisterVHLCreatureAI(npc_vhl_lord_malgath);
    RegisterVHLCreatureAI(npc_vhl_shadow_beast);
}
