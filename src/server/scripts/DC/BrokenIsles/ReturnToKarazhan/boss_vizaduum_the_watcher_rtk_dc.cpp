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
 * Return to Karazhan: Viz'aduum the Watcher (map 1651).
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/ReturnToKarazhan/boss_vizaduum_the_watcher.cpp).
 *
 *   boss_vizaduum_the_watcher_rtk            creature 114790
 *   npc_vizaduum_fel_cannon_rtk              creature 115274
 *   npc_vizaduum_soul_harvester_rtk          creature 115694
 *   npc_vizaduum_felguard_sentry_rtk         creature 115730
 *   npc_vizaduum_end_scene_rtk               creature 115497, 114463
 *
 * DC deltas vs the source:
 *   * In Legion he flies to a command ship at 66 % and at 33 % and the players fly after him on a path of the newer
 *     client. Here the portal takes him and every living player to the ship four seconds after it opened. Nobody has to
 *     click or to walk into it. A wipe puts him back to his place in the tower.
 *   * Who falls from a ship is put back on its deck.
 *   * Fel Beam, Bombardment and Chaotic Shadows are driven by this script: their spells ask ships and players to cast
 *     for him, which 3.3.5 turns round. The Fel Flames go with the beam.
 *   * Soul Harvesters burn whoever comes within nine yards (twelve in the source): bots do not keep away from them.
 *   * Stabilize Rift ends after twelve seconds if nobody interrupts it. While it runs, sentries come, four at most.
 *   * The Shadow Spitters hang in the air out of reach of a melee fighter and are left out.
 *   * The talk of Khadgar and Medivh on the way up is a scene of the newer client; the one at the end is played.
 *
 * What a bot has to do: fight on, interrupt Burning Blast and Stabilize Rift if it can, dispel Chaotic Shadows.
 */

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "return_to_karazhan_dc.h"

using namespace ReturnToKarazhan;

namespace
{
enum VizaduumTexts
{
    SAY_AGGRO                       = 0,
    SAY_AGGRO_2                     = 1,
    SAY_COMMAND_FEL_BEAM            = 2,
    EMOTE_COMMAND_FEL_BEAM          = 3,
    SAY_DEMONIC_PORTAL              = 4,
    EMOTE_DEMONIC_PORTAL            = 5,
    SAY_FIRST_SHIP                  = 6,
    SAY_SECOND_SHIP                 = 7,
    SAY_STABILIZE_RIFT              = 8,
    SAY_DEATH                       = 9
};

enum VizaduumSpells
{
    SPELL_BURNING_BLAST             = 229083,
    SPELL_DISINTEGRATE              = 229151,
    SPELL_CHAOTIC_SHADOWS           = 229159,
    SPELL_EXPLOSIVE_SHADOWS         = 229161,
    SPELL_BOMBARDMENT               = 229285,
    SPELL_STABILIZE_RIFT            = 230084,
    SPELL_FEL_BEAM                  = 229244,
    SPELL_FEL_BEAM_DAMAGE           = 229248,
    SPELL_FEL_FLAMES                = 229249,
    SPELL_SOUL_HARVEST              = 229906,
    SPELL_SOUL_HARVEST_DAMAGE       = 229905,
    SPELL_LEGION_SPAWN              = 230280,
    SPELL_BLAZING_HAMSTRING         = 230002
};

enum VizaduumMisc
{
    FEL_BEAM_DAMAGE                 = 5000,         // every half second
    FEL_FLAMES_DAMAGE               = 8000,         // every second
    BOMBS                           = 6,
    MAX_SENTRIES                    = 4,
    UNIT_FLAGS_AWAY                 = UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE
};

float constexpr SoulHarvestRadius = 9.0f;

// The place of each phase: where he stands, where the players arrive and the middle of the floor.
struct Stage
{
    Position Boss;
    Position Players;
    Position Center;
};

Stage const Stages[] =
{
    { { 3657.5f, -2125.8f, 815.7f, 4.99f }, { 3663.3f, -2150.0f, 815.59f, 1.8f }, { 3663.3f, -2150.0f, 815.6f, 0.0f } },
    { { 3951.0f, -1998.0f, 927.0f, 5.61f }, { 3958.0f, -2004.0f, 927.0f, 2.45f }, { 3955.0f, -2003.0f, 927.0f, 0.0f } },
    { { 3476.0f, -2000.0f, 1039.9f, 1.1f }, { 3481.0f, -1990.0f, 1039.9f, 4.2f }, { 3482.0f, -1990.0f, 1039.9f, 0.0f } }
};

Position const ShipPos[] =
{
    { 3397.11f, -2142.85f, 977.43f, 6.1f },
    { 3496.74f, -1959.66f, 996.70f, 5.8f },
    { 3800.63f, -1876.49f, 869.97f, 4.1f }
};

Position const HarvesterPos[] =
{
    { 3939.42f, -2007.51f, 926.93f, 0.0f },
    { 3974.58f, -2001.94f, 927.57f, 0.0f },
    { 3948.79f, -1980.31f, 926.93f, 0.0f },
    { 3964.87f, -2028.79f, 927.57f, 0.0f }
};

// The first two come through the rift, the other two wait on the deck.
Position const SentryPos[] =
{
    { 3471.18f, -2030.16f, 1039.92f, 1.11f },
    { 3454.24f, -2021.22f, 1039.92f, 0.86f },
    { 3473.50f, -1976.96f, 1039.72f, 4.01f },
    { 3500.32f, -1979.89f, 1039.72f, 4.66f }
};
}

struct boss_vizaduum_the_watcher_rtk : public BossAI
{
    boss_vizaduum_the_watcher_rtk(Creature* creature) : BossAI(creature, DATA_VIZADUUM) { }

    void Reset() override
    {
        _Reset();
        _rounds.CancelAll();
        _stage = 0;
        me->RemoveUnitFlag(UnitFlags(UNIT_FLAGS_AWAY));
        me->SetReactState(REACT_AGGRESSIVE);
        RemoveAurasFromPlayers(instance, { SPELL_CHAOTIC_SHADOWS, SPELL_BURNING_BLAST });
        if (!me->IsAlive() || (instance && instance->GetBossState(DATA_VIZADUUM) == DONE))
            return;

        for (Position const& position : ShipPos)
            me->SummonCreature(NPC_COMMAND_SHIP, position);
        for (Position const& position : HarvesterPos)
            me->SummonCreature(NPC_SOUL_HARVESTER, position);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        // No path leads home from the ships, so he is home before he evades.
        if (_stage)
            me->NearTeleportTo(me->GetHomePosition().GetPositionX(), me->GetHomePosition().GetPositionY(),
                me->GetHomePosition().GetPositionZ(), me->GetHomePosition().GetOrientation());
        BossAI::EnterEvadeMode(why);
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        Talk(SAY_AGGRO);
        me->m_Events.AddEventAtOffset([this]
        {
            Talk(SAY_AGGRO_2);
        }, 4s);
    }

    void ScheduleTasks() override
    {
        ScheduleHealthCheckEvent({ 66, 33 }, [this]
        {
            OpenPortal();
        });
        ScheduleStage();
    }

    void JustSummoned(Creature* summon) override
    {
        // Only the sentries fight; ships, harvesters and portals are part of the place.
        summons.Summon(summon);
        if (me->IsEngaged() && summon->GetEntry() == NPC_FELGUARD_SENTRY)
            DoZoneInCombat(summon);
    }

    void JustDied(Unit* /*killer*/) override
    {
        Talk(SAY_DEATH);
        _JustDied();
        _rounds.CancelAll();
        RemoveAurasFromPlayers(instance, { SPELL_CHAOTIC_SHADOWS, SPELL_BURNING_BLAST });
    }

    void UpdateAI(uint32 diff) override
    {
        if (me->IsEngaged())
            _rounds.Update(diff);
        BossAI::UpdateAI(diff);
    }

private:
    void ScheduleStage()
    {
        ScheduleTimedEvent(2s, [this]
        {
            DoCastVictim(SPELL_BURNING_BLAST);
        }, 8s);
        ScheduleTimedEvent(11s, [this]
        {
            Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 100.0f, true);
            if (!target)
                return;

            FaceNow(me, target);
            DoCast(target, SPELL_DISINTEGRATE);
        }, 13s);
        ScheduleTimedEvent(16s, [this]
        {
            CastChaoticShadows();
        }, 30s);

        if (_stage == 0)
            ScheduleTimedEvent(6s, [this]
            {
                CommandFelBeam();
            }, 40s);
        if (_stage < 2)
            ScheduleTimedEvent(20s, [this]
            {
                CommandBombardment();
            }, 25s);
        if (_stage == 2)
            scheduler.Schedule(3s, [this](TaskContext /*context*/)
            {
                StabilizeRift();
            });
    }

    void CommandFelBeam()
    {
        Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 80.0f, true, false);
        if (!target)
            target = SelectTarget(SelectTargetMethod::Random, 0, 80.0f, true);
        if (!target)
            return;

        Talk(SAY_COMMAND_FEL_BEAM);
        Talk(EMOTE_COMMAND_FEL_BEAM, target);
        if (Creature* cannon = me->SummonCreature(NPC_FEL_CANNON,
            target->GetNearPosition(12.0f, frand(0.0f, 2 * float(M_PI))), TEMPSUMMON_TIMED_DESPAWN,
            14 * IN_MILLISECONDS))
            cannon->AI()->SetGUID(target->GetGUID());
    }

    void CommandBombardment()
    {
        _rounds.Schedule(1s, [this](TaskContext context)
        {
            Position const& center = Stages[_stage].Center;
            float const angle = frand(0.0f, 2 * float(M_PI));
            float const distance = frand(3.0f, 20.0f);
            me->CastSpell(center.GetPositionX() + distance * std::cos(angle),
                center.GetPositionY() + distance * std::sin(angle), center.GetPositionZ() + 0.5f,
                SPELL_BOMBARDMENT, true);
            if (context.GetRepeatCounter() < BOMBS - 1)
                context.Repeat(700ms);
        });
    }

    // The debuff goes to one player. Dispelled or run out, it leaves an explosion where the player stands.
    void CastChaoticShadows()
    {
        Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 100.0f, true);
        if (!target || !me->AddAura(SPELL_CHAOTIC_SHADOWS, target))
            return;

        _rounds.Schedule(1s, [this, guid = target->GetGUID()](TaskContext context)
        {
            Unit* carrier = ObjectAccessor::GetUnit(*me, guid);
            if (!carrier || !carrier->IsAlive())
                return;

            if (carrier->HasAura(SPELL_CHAOTIC_SHADOWS))
            {
                context.Repeat(500ms);
                return;
            }

            context.Schedule(2s, [this, spot = carrier->GetPosition()](TaskContext /*context*/)
            {
                me->CastSpell(spot.GetPositionX(), spot.GetPositionY(), spot.GetPositionZ(), SPELL_EXPLOSIVE_SHADOWS,
                    true);
            });
        });
    }

    void StabilizeRift()
    {
        Talk(SAY_STABILIZE_RIFT);
        DoCastSelf(SPELL_STABILIZE_RIFT);
        _rounds.Schedule(3s, [this](TaskContext context)
        {
            if (!me->FindCurrentSpellBySpellId(SPELL_STABILIZE_RIFT))
                return;

            if (context.GetRepeatCounter() >= 3)
            {
                me->InterruptNonMeleeSpells(false);
                return;
            }

            auto const sentries = std::count_if(summons.begin(), summons.end(), [this](ObjectGuid const& guid)
            {
                Creature* summon = ObjectAccessor::GetCreature(*me, guid);
                return summon && summon->IsAlive() && summon->GetEntry() == NPC_FELGUARD_SENTRY;
            });
            if (sentries < MAX_SENTRIES)
                SummonSentry(SentryPos[context.GetRepeatCounter() % 2]);
            context.Repeat(3s);
        });
    }

    void SummonSentry(Position const& position)
    {
        if (Creature* sentry = me->SummonCreature(NPC_FELGUARD_SENTRY, position, TEMPSUMMON_CORPSE_TIMED_DESPAWN,
            10 * IN_MILLISECONDS))
            sentry->CastSpell(sentry, SPELL_LEGION_SPAWN, true);
    }

    void OpenPortal()
    {
        if (_stage >= 2)
            return;

        ++_stage;
        scheduler.CancelAll();
        _rounds.CancelAll();
        me->InterruptNonMeleeSpells(false);
        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        me->SetUnitFlag(UnitFlags(UNIT_FLAGS_AWAY));
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MoveIdle();
        summons.DespawnEntry(NPC_FEL_CANNON);

        if (_stage == 1)
            Talk(SAY_DEMONIC_PORTAL);
        Talk(EMOTE_DEMONIC_PORTAL);
        me->SummonCreature(NPC_DEMONIC_PORTAL, me->GetNearPosition(4.0f, 0.0f), TEMPSUMMON_TIMED_DESPAWN,
            8 * IN_MILLISECONDS);

        _rounds.Schedule(4s, [this](TaskContext /*context*/)
        {
            BoardShip();
        });
    }

    void BoardShip()
    {
        Stage const& stage = Stages[_stage];
        Talk(_stage == 1 ? SAY_FIRST_SHIP : SAY_SECOND_SHIP);
        me->NearTeleportTo(stage.Boss.GetPositionX(), stage.Boss.GetPositionY(), stage.Boss.GetPositionZ(),
            stage.Boss.GetOrientation());
        TeleportPlayers(me->GetMap(), stage.Players);

        if (_stage == 2)
        {
            me->SummonCreature(NPC_DEMONIC_PORTAL, SentryPos[0]);
            SummonSentry(SentryPos[2]);
            SummonSentry(SentryPos[3]);
        }

        _rounds.Schedule(3s, [this](TaskContext /*context*/)
        {
            me->RemoveUnitFlag(UnitFlags(UNIT_FLAGS_AWAY));
            me->SetReactState(REACT_AGGRESSIVE);
            DoZoneInCombat();
            if (Unit* target = SelectTarget(SelectTargetMethod::MinDistance, 0, 100.0f, true))
                AttackStart(target);
            ScheduleStage();
        }).Schedule(2s, [this](TaskContext context)
        {
            // Nobody stays below the deck.
            Stage const& deck = Stages[_stage];
            ForEachPlayer(me->GetMap(), [&deck](Player* player)
            {
                if (player->GetPositionZ() < deck.Center.GetPositionZ() - 8.0f ||
                    player->GetExactDist2d(&deck.Center) > 90.0f)
                    player->NearTeleportTo(deck.Players.GetPositionX(), deck.Players.GetPositionY(),
                        deck.Players.GetPositionZ() + 0.5f, deck.Players.GetOrientation());
            });
            context.Repeat(1s);
        });
    }

    TaskScheduler _rounds;                          // runs beside the casts, unlike the timers of BossAI
    uint8 _stage = 0;                               // 0 the tower, 1 the first ship, 2 the second ship
};

// The beam of a command ship: walks after its target for eight seconds and leaves fire behind.
struct npc_vizaduum_fel_cannon_rtk : public AreaAuraAI
{
    npc_vizaduum_fel_cannon_rtk(Creature* creature) :
        AreaAuraAI(creature, 0, SPELL_FEL_BEAM_DAMAGE, 4.0f, FEL_BEAM_DAMAGE) { }

    void SetGUID(ObjectGuid const& guid, int32 /*id*/) override
    {
        DoCastSelf(SPELL_FEL_BEAM);
        me->SetWalk(true);
        scheduler.Schedule(1s, [this, guid](TaskContext context)
        {
            Unit* target = ObjectAccessor::GetUnit(*me, guid);
            if (!target || context.GetRepeatCounter() >= 8)
            {
                // The flames stay a little longer, the beam does not.
                scheduler.CancelAll();
                me->InterruptNonMeleeSpells(false);
                me->StopMoving();
                return;
            }

            me->GetMotionMaster()->MovePoint(0, target->GetPosition());
            if (context.GetRepeatCounter() % 3 == 2)
                me->CastCustomSpell(SPELL_FEL_FLAMES, SPELLVALUE_BASE_POINT0, FEL_FLAMES_DAMAGE, me, true);
            context.Repeat(1s);
        });
    }
};

struct npc_vizaduum_soul_harvester_rtk : public ScriptedAI
{
    npc_vizaduum_soul_harvester_rtk(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UnitFlags(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE));
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_SOUL_HARVEST, true);
        ScheduleTimedEvent(1s, [this]
        {
            ForEachPlayer(me->GetMap(), [this](Player* player)
            {
                if (me->GetExactDist(player) <= SoulHarvestRadius)
                    DoCast(player, SPELL_SOUL_HARVEST_DAMAGE, true);
            });
        }, 1s);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }
};

struct npc_vizaduum_felguard_sentry_rtk : public ScriptedAI
{
    npc_vizaduum_felguard_sentry_rtk(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        scheduler.CancelAll();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        ScheduleTimedEvent(4s, 7s, [this]
        {
            DoCastVictim(SPELL_BLAZING_HAMSTRING);
        }, 9s, 12s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        scheduler.Update(diff);
        DoMeleeAttackIfReady();
    }
};

// Khadgar and Medivh on the second ship: the last words, 80 seconds.
struct npc_vizaduum_end_scene_rtk : public ScriptedAI
{
    npc_vizaduum_end_scene_rtk(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        if (me->GetEntry() == NPC_KHADGAR_END)
            Speak({ 4s, 24s, 43s, 76s });
        else
        {
            Speak({ 15s, 30s, 49s, 55s, 67s });
            me->DespawnOrUnsummon(78s);
        }
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }

private:
    void Speak(std::initializer_list<Seconds> times)
    {
        uint8 text = 0;
        for (Seconds const time : times)
            scheduler.Schedule(time, [this, line = text++](TaskContext /*context*/)
            {
                Talk(line);
            });
    }
};

void AddSC_boss_vizaduum_the_watcher_rtk_dc()
{
    RegisterRTKCreatureAI(boss_vizaduum_the_watcher_rtk);
    RegisterRTKCreatureAI(npc_vizaduum_fel_cannon_rtk);
    RegisterRTKCreatureAI(npc_vizaduum_soul_harvester_rtk);
    RegisterRTKCreatureAI(npc_vizaduum_felguard_sentry_rtk);
    RegisterRTKCreatureAI(npc_vizaduum_end_scene_rtk);
}
