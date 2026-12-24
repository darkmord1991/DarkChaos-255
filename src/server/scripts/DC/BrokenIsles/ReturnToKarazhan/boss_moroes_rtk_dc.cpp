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
 * Return to Karazhan: Moroes and his guests (map 1651).
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/ReturnToKarazhan/boss_moroes.cpp).
 *
 *   boss_moroes_rtk                          creature 114312
 *   npc_moroes_guest_rtk                     creature 114316, 114317, 114318, 114319, 114320, 114321
 *   npc_moroes_whirling_edge_rtk             creature 114327
 *   go_moroes_ghost_trap_rtk                 object 259928
 *
 * DC deltas vs the source:
 *   * Dinner Party (guests who stand together get stronger) is left out: bots cannot pull guests apart.
 *   * The guests fight and reset with Moroes; when he dies, those who are left go with him.
 *   * Healing Stream heals him by 2 % a second, not 25 %, and Empowered Arms gives him 50 % haste and damage: five bots
 *     cannot be asked to interrupt every one of them.
 *   * Garrote lasts until he dies, as in Legion; a reset takes it away too.
 *   * Ghastly Purge has nine effects, 3.3.5 knows three: the script gives the guests the immunities.
 *   * Whirling Edge (area trigger aura 395) is watched by its helper creature.
 *   * The vision of Medivh and Nielas Aran after the fight is a scene of the newer client and is left out.
 *
 * What a bot has to do: kill the guests, then Moroes; step out of the Whirling Edge. People can click the ghost traps.
 */

#include "Containers.h"
#include "GameObjectAI.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "return_to_karazhan_dc.h"

using namespace ReturnToKarazhan;

namespace
{
enum MoroesTexts
{
    SAY_AGGRO                       = 0,
    SAY_GHASTLY_PURGE               = 1,
    SAY_DEATH                       = 2,
    EMOTE_DOOR_UNLOCKS              = 3
};

enum MoroesSpells
{
    SPELL_VANISH                    = 227736,
    SPELL_GARROTE                   = 227742,
    SPELL_COAT_CHECK                = 227851,
    SPELL_COAT_CHECK_ARMOR          = 227832,

    // Baroness Dorothea Millstipe
    SPELL_ARCANE_BLAST              = 227575,
    SPELL_MANA_DRAIN                = 227545,
    // Lady Catriona Von'Indi
    SPELL_SMITE                     = 227542,
    SPELL_HEALING_STREAM            = 227578,
    // Baron Rafe Dreuger
    SPELL_IRON_WHIRLWIND            = 227646,
    // Lady Keira Berrybuck
    SPELL_EMPOWERED_ARMS            = 227616,
    // Lord Robin Daris
    SPELL_WHIRLING_EDGE             = 227463,
    SPELL_WHIRLING_EDGE_VISUAL      = 227472,
    SPELL_WHIRLING_EDGE_DAMAGE      = 227473,
    // Lord Crispin Ference
    SPELL_WILL_BREAKER              = 227672,

    SPELL_GHOST_TRAP                = 227909
};

enum MoroesMisc
{
    GUESTS_AT_THE_TABLE             = 4,
    HEALTH_PCT_PURGE                = 50,
    HEALING_STREAM_PCT              = 2,
    EMPOWERED_ARMS_PCT              = 50,
    ACTION_PURGE                    = 10
};

Position const GuestPos[GUESTS_AT_THE_TABLE] =
{
    { -10988.90f, -1878.57f, 81.81f, 0.04f },
    { -10986.40f, -1876.76f, 81.81f, 4.26f },
    { -10978.29f, -1877.71f, 81.81f, 4.87f },
    { -10976.29f, -1879.96f, 81.81f, 3.19f }
};
}

struct boss_moroes_rtk : public BossAI
{
    boss_moroes_rtk(Creature* creature) : BossAI(creature, DATA_MOROES) { }

    void Reset() override
    {
        _Reset();
        RemoveAurasFromPlayers(instance, { SPELL_GARROTE });
        if (me->IsAlive() && instance && instance->GetBossState(DATA_MOROES) != DONE)
            SeatGuests();
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        Talk(SAY_AGGRO);
        summons.DoZoneInCombat();
    }

    void ScheduleTasks() override
    {
        ScheduleHealthCheckEvent(HEALTH_PCT_PURGE, [this]
        {
            Talk(SAY_GHASTLY_PURGE);
            summons.DoAction(ACTION_PURGE);
        });
        ScheduleTimedEvent(7s, [this]
        {
            Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 60.0f, true, false);
            if (!target)
                target = SelectTarget(SelectTargetMethod::Random, 0, 60.0f, true);
            if (target)
                DoCast(target, SPELL_VANISH);
        }, 19s);
        ScheduleTimedEvent(30s, [this]
        {
            DoCastVictim(SPELL_COAT_CHECK);
        }, 30s);
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spell) override
    {
        if (spell->Id == SPELL_VANISH)
        {
            Position const behind = target->GetNearPosition(2.0f, float(M_PI));
            me->NearTeleportTo(behind.GetPositionX(), behind.GetPositionY(), behind.GetPositionZ(),
                me->GetAngle(target));
            DoCast(target, SPELL_GARROTE, true);
        }
        else if (spell->Id == SPELL_COAT_CHECK)
            DoCast(target, SPELL_COAT_CHECK_ARMOR, true);
    }

    void SummonedCreatureDies(Creature* /*summon*/, Unit* /*killer*/) override { }

    void JustDied(Unit* /*killer*/) override
    {
        Talk(SAY_DEATH);
        Talk(EMOTE_DOOR_UNLOCKS);
        _JustDied();
        RemoveAurasFromPlayers(instance, { SPELL_GARROTE });
    }

private:
    void SeatGuests()
    {
        std::vector<uint32> guests = { NPC_BARONESS_DOROTHEA, NPC_LADY_CATRIONA, NPC_BARON_RAFE, NPC_LADY_KEIRA,
            NPC_LORD_ROBIN, NPC_LORD_CRISPIN };
        Acore::Containers::RandomResize(guests, GUESTS_AT_THE_TABLE);
        for (std::size_t i = 0; i < guests.size(); ++i)
            me->SummonCreature(guests[i], GuestPos[i], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 20 * IN_MILLISECONDS);
    }
};

struct npc_moroes_guest_rtk : public ScriptedAI
{
    npc_moroes_guest_rtk(Creature* creature) : ScriptedAI(creature)
    {
        scheduler.SetValidator([this]
        {
            return !me->IsActionPreventedByCasting();
        });
    }

    void Reset() override
    {
        scheduler.CancelAll();
    }

    void JustEngagedWith(Unit* who) override
    {
        if (Creature* moroes = GetMoroes())
            if (!moroes->IsEngaged())
                moroes->AI()->AttackStart(who);

        switch (me->GetEntry())
        {
            case NPC_BARONESS_DOROTHEA:
                ScheduleTimedEvent(1s, [this]
                {
                    DoCastRandomTarget(SPELL_ARCANE_BLAST, 0, 40.0f);
                }, 4s);
                ScheduleTimedEvent(9s, [this]
                {
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, [this](Unit* unit)
                    {
                        return unit->IsPlayer() && unit->getPowerType() == POWER_MANA &&
                            me->IsWithinDistInMap(unit, 60.0f);
                    }))
                        DoCast(target, SPELL_MANA_DRAIN);
                }, 15s);
                break;
            case NPC_LADY_CATRIONA:
                ScheduleTimedEvent(1s, [this]
                {
                    DoCastVictim(SPELL_SMITE);
                }, 4s);
                ScheduleTimedEvent(20s, [this]
                {
                    if (Creature* moroes = GetMoroes())
                        me->CastCustomSpell(SPELL_HEALING_STREAM, SPELLVALUE_BASE_POINT0, HEALING_STREAM_PCT, moroes);
                }, 30s);
                break;
            case NPC_BARON_RAFE:
                ScheduleTimedEvent(5s, [this]
                {
                    DoCastSelf(SPELL_IRON_WHIRLWIND);
                }, 16s);
                break;
            case NPC_LADY_KEIRA:
                ScheduleTimedEvent(10s, [this]
                {
                    Creature* moroes = GetMoroes();
                    if (!moroes)
                        return;

                    CustomSpellValues values;
                    values.AddSpellMod(SPELLVALUE_BASE_POINT0, EMPOWERED_ARMS_PCT);
                    values.AddSpellMod(SPELLVALUE_BASE_POINT1, EMPOWERED_ARMS_PCT);
                    me->CastCustomSpell(SPELL_EMPOWERED_ARMS, values, moroes);
                }, 12s);
                break;
            case NPC_LORD_ROBIN:
                ScheduleTimedEvent(1s, [this]
                {
                    DoCastRandomTarget(SPELL_WHIRLING_EDGE, 0, 80.0f);
                }, 18s);
                break;
            case NPC_LORD_CRISPIN:
                ScheduleTimedEvent(11s, [this]
                {
                    Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 80.0f, true);
                    if (!target)
                        return;

                    FaceNow(me, target);
                    DoCast(target, SPELL_WILL_BREAKER);
                }, 18s);
                break;
            default:
                break;
        }
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spell) override
    {
        // Moroes owns the blade: it goes when he resets or dies, even if Lord Robin is dead by then.
        if (spell->Id == SPELL_WHIRLING_EDGE)
            if (Creature* moroes = GetMoroes())
                moroes->SummonCreature(NPC_WHIRLING_EDGE, target->GetPosition(), TEMPSUMMON_TIMED_DESPAWN,
                    18 * IN_MILLISECONDS);
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_PURGE)
            return;

        uint32 const bonds = (1 << MECHANIC_STUN) | (1 << MECHANIC_ROOT) | (1 << MECHANIC_SHACKLE) |
            (1 << MECHANIC_FEAR) | (1 << MECHANIC_POLYMORPH) | (1 << MECHANIC_SLEEP) | (1 << MECHANIC_KNOCKOUT) |
            (1 << MECHANIC_DISORIENTED) | (1 << MECHANIC_FREEZE) | (1 << MECHANIC_SAPPED);
        me->RemoveAurasWithMechanic(bonds);
        for (uint8 mechanic = MECHANIC_CHARM; mechanic < MAX_MECHANIC; ++mechanic)
            if (bonds & (1 << mechanic))
                me->ApplySpellImmune(0, IMMUNITY_MECHANIC, mechanic, true);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        // The table fights as one: a guest who lost his target waits for Moroes.
        Creature* moroes = GetMoroes();
        if (moroes && moroes->IsEngaged())
            return;

        ScriptedAI::EnterEvadeMode(why);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        if (me->HasUnitState(UNIT_STATE_STUNNED))
            return;

        scheduler.Update(diff);
        if (!me->IsActionPreventedByCasting())
            DoMeleeAttackIfReady();
    }

private:
    Creature* GetMoroes()
    {
        TempSummon* summon = me->ToTempSummon();
        Creature* moroes = summon ? ObjectAccessor::GetCreature(*me, summon->GetSummonerGUID()) : nullptr;
        return moroes && moroes->IsAlive() ? moroes : nullptr;
    }
};

struct npc_moroes_whirling_edge_rtk : public AreaAuraAI
{
    npc_moroes_whirling_edge_rtk(Creature* creature) :
        AreaAuraAI(creature, SPELL_WHIRLING_EDGE_VISUAL, SPELL_WHIRLING_EDGE_DAMAGE, 6.0f) { }
};

// A click shuts the nearest guest in for up to 70 seconds, once per trap and fight.
struct go_moroes_ghost_trap_rtk : public GameObjectAI
{
    go_moroes_ghost_trap_rtk(GameObject* object) : GameObjectAI(object) { }

    bool GossipHello(Player* player, bool reportUse) override
    {
        if (reportUse || me->HasGameObjectFlag(GO_FLAG_NOT_SELECTABLE))
            return true;

        Creature* nearest = nullptr;
        for (uint32 entry : { NPC_BARONESS_DOROTHEA, NPC_LADY_CATRIONA, NPC_BARON_RAFE, NPC_LADY_KEIRA, NPC_LORD_ROBIN,
            NPC_LORD_CRISPIN })
            if (Creature* guest = me->FindNearestCreature(entry, 35.0f))
                if (!guest->HasUnitState(UNIT_STATE_STUNNED) &&
                    (!nearest || me->GetDistance(guest) < me->GetDistance(nearest)))
                    nearest = guest;
        if (!nearest)
            return true;

        player->CastSpell(nearest, SPELL_GHOST_TRAP, true);
        me->SetGameObjectFlag(GO_FLAG_NOT_SELECTABLE);
        me->SetGoState(GO_STATE_ACTIVE);
        return true;
    }
};

void AddSC_boss_moroes_rtk_dc()
{
    RegisterRTKCreatureAI(boss_moroes_rtk);
    RegisterRTKCreatureAI(npc_moroes_guest_rtk);
    RegisterRTKCreatureAI(npc_moroes_whirling_edge_rtk);
    RegisterGameObjectAI(go_moroes_ghost_trap_rtk);
}
