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
 * Return to Karazhan: Nightbane, the bonus boss on the Master's Terrace (map 1651).
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/ReturnToKarazhan/boss_nightbane.cpp).
 *
 *   boss_nightbane_rtk                       creature 114895
 *   npc_nightbane_bonecurse_rtk              creature 114903
 *   npc_image_of_medivh_rtk                  creature 115038
 *   npc_image_of_arcanagos_rtk               creature 115213
 *   npc_soul_fragment_rtk                    creature 115013, 115101, 115103, 115105, 115113
 *
 * DC deltas vs the source:
 *   * Legion has him on Mythic only, for groups that find five fragments of Medivh's soul against the clock. Here every
 *     difficulty has him and there is no clock. A fragment is found by coming close to it, no click is needed.
 *   * The instance remembers the fragments, so a restart of the server or a wipe takes nothing away.
 *   * The scene between Medivh and Arcanagos takes 34 instead of 87 seconds and is played once; after a wipe the Image
 *     calls Nightbane at once.
 *   * Ignite Soul: the target's health at the end hits everybody else in Legion, which kills bots of equal health. Here
 *     the others take a quarter of it.
 *   * Charred Earth stays a minute. At most four of its places burn at a time.
 *   * Tail Swipe is done by the script: 3.3.5 knows no cone behind the caster in a spell's row.
 *   * Burning Bones: the Restless Bones that come out of it have no behaviour in the source and are left out.
 *   * Rain of Bones: he comes down when the Bonecurse is dead, or by himself after 45 seconds. In the source a
 *     Bonecurse that got lost kept him in the air for ever.
 *
 * What a bot has to do: leave Charred Earth, kill the Bonecurse; he is a bonus, bots alone never start him.
 */

#include "GossipDef.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "return_to_karazhan_dc.h"

using namespace ReturnToKarazhan;

namespace
{
enum NightbaneTexts
{
    // Nightbane
    SAY_SUMMONED                    = 0,
    SAY_THREAT                      = 1,
    SAY_AGGRO                       = 2,
    EMOTE_IGNITE_SOUL               = 3,
    SAY_IGNITE_SOUL                 = 4,
    SAY_TAKE_OFF                    = 5,
    SAY_LAND                        = 6,
    EMOTE_BELLOWING_ROAR            = 7,
    SAY_DEATH                       = 9,
    SAY_KILL                        = 13,

    // Bonecurse
    EMOTE_ABSORB_VITALITY           = 0,

    // The Image of Medivh
    EMOTE_CHILL                     = 0,
    SAY_MEDIVH_FIRST                = 1,
    SAY_MEDIVH_SECOND               = 2,
    SAY_MEDIVH_THIRD                = 3,
    EMOTE_MEDIVH_SPELL              = 4,

    // The Image of Arcanagos
    SAY_ARCANAGOS                   = 3
};

enum NightbaneSpells
{
    SPELL_CINDER_BREATH             = 228785,
    SPELL_TAIL_SWIPE                = 228787,
    SPELL_CHARRED_EARTH             = 228864,
    SPELL_BURNING_BONES             = 228829,
    SPELL_IGNITE_SOUL               = 228796,
    SPELL_IGNITE_SOUL_BURST         = 228800,
    SPELL_REVERBERATING_SHADOWS     = 229307,
    SPELL_INFERNAL_POWER            = 228792,
    SPELL_CONCENTRATED_POWER        = 228790,
    SPELL_RAIN_OF_BONES             = 228839,
    SPELL_BELLOWING_ROAR            = 228837,

    SPELL_JAGGED_SHARDS             = 228834,
    SPELL_ABSORB_VITALITY           = 228835
};

enum NightbaneActions
{
    GOSSIP_ACTION_CALL              = GOSSIP_ACTION_INFO_DEF + 1
};

enum NightbanePoints
{
    POINT_ARRIVAL                   = 1,
    POINT_AIR                       = 2,
    POINT_GROUND                    = 3
};

Position const TerraceCenter        = { -11150.0f, -1888.0f, 91.5f, 5.37f };
Position const ArcanagosPos         = { -11170.3f, -1868.32f, 106.51f, 5.37f };
float const TerraceRadius           = 60.0f;
}

struct boss_nightbane_rtk : public BossAI
{
    boss_nightbane_rtk(Creature* creature) : BossAI(creature, DATA_NIGHTBANE) { }

    void Reset() override
    {
        _Reset();
        _bones.CancelAll();
        _phase = Phase::Ground;
        _charred.clear();
        ClearTraces();
    }

    // The Image of Medivh calls him: he flies in and cannot be fought before he has landed.
    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        _phase = Phase::Arrival;
        SetFlying(true);
        _bones.Schedule(1s, [this](TaskContext /*context*/)
        {
            Talk(SAY_SUMMONED);
            me->GetMotionMaster()->MoveLand(POINT_ARRIVAL, TerraceCenter, 10.0f);
        }).Schedule(7s, [this](TaskContext /*context*/)
        {
            Talk(SAY_THREAT);
        }).Schedule(10s, [this](TaskContext /*context*/)
        {
            BeginFight();                           // in case the landing was never reported
        });
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        Talk(SAY_AGGRO);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        if (_phase != Phase::Ground)
            return;                                 // in the air UpdateAI looks whether anybody is left

        LeaveTerrace(why);
    }

    void ScheduleTasks() override
    {
        ScheduleGround();
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer() && roll_chance_i(50))
            Talk(SAY_KILL);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& /*damage*/, DamageEffectType /*type*/,
        SpellSchoolMask /*mask*/) override
    {
        if (!_flown && _phase == Phase::Ground && me->IsEngaged() && me->HealthBelowPct(50))
        {
            _flown = true;
            _bones.Schedule(1ms, [this](TaskContext /*context*/)
            {
                TakeOff();
            });
        }
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != EFFECT_MOTION_TYPE)
            return;

        switch (id)
        {
            case POINT_ARRIVAL:
                _bones.Schedule(1ms, [this](TaskContext /*context*/)
                {
                    BeginFight();
                });
                break;
            case POINT_GROUND:
                _bones.Schedule(1ms, [this](TaskContext /*context*/)
                {
                    FightOnGround();
                });
                break;
            default:
                break;
        }
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        if (summon->GetEntry() == NPC_BONECURSE)
            _bones.Schedule(500ms, [this](TaskContext /*context*/)
            {
                Land();
            });
    }

    void JustDied(Unit* /*killer*/) override
    {
        Talk(SAY_DEATH);
        _JustDied();
        _bones.CancelAll();
        ClearTraces();
    }

    void UpdateAI(uint32 diff) override
    {
        _bones.Update(diff);

        if (_phase == Phase::Ground)
        {
            BossAI::UpdateAI(diff);
            return;
        }

        if (_phase != Phase::Air)
            return;

        _wipeTimer += diff;
        if (_wipeTimer >= 1000)
        {
            _wipeTimer = 0;
            if (IsWipe(me->GetMap(), TerraceCenter, TerraceRadius))
                LeaveTerrace(EVADE_REASON_NO_HOSTILES);
        }
    }

private:
    enum class Phase : uint8
    {
        Arrival,
        Ground,
        Air
    };

    void SetFlying(bool fly)
    {
        me->SetCanFly(fly);
        me->SetDisableGravity(fly);
        me->SetReactState(fly ? REACT_PASSIVE : REACT_AGGRESSIVE);
        if (fly)
        {
            me->AttackStop();
            me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        }
        else
            me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
    }

    void BeginFight()
    {
        if (_phase != Phase::Arrival)
            return;

        _bones.CancelAll();
        _phase = Phase::Ground;
        SetFlying(false);
        me->SetHomePosition(TerraceCenter);
        DoZoneInCombat();
    }

    void ScheduleGround()
    {
        ScheduleTimedEvent(8s, [this]
        {
            DoCastVictim(SPELL_CINDER_BREATH);
        }, 20s);
        ScheduleTimedEvent(20s, [this]
        {
            IgniteSoul();
        }, 25s);
        ScheduleTimedEvent(17s, [this]
        {
            DoCastAOE(SPELL_REVERBERATING_SHADOWS);
        }, 13s);
        ScheduleTimedEvent(3s, [this]
        {
            CharEarth();
        }, 12s);
        ScheduleTimedEvent(19s, [this]
        {
            DoCastRandomTarget(SPELL_BURNING_BONES, 0, 80.0f);
        }, 18s);
        ScheduleTimedEvent(12s, [this]
        {
            SwipeTail();
        }, 12s);
        ScheduleTimedEvent(30s, [this]
        {
            DoCastSelf(SPELL_CONCENTRATED_POWER);
        }, 60s);
        ScheduleTimedEvent(53s, [this]
        {
            DoCastSelf(SPELL_INFERNAL_POWER);
        }, 60s);
        if (_flown)
            ScheduleTimedEvent(20s, [this]
            {
                Talk(EMOTE_BELLOWING_ROAR);
                DoCastAOE(SPELL_BELLOWING_ROAR);
            }, 42s);
    }

    // A cone behind the caster is nothing 3.3.5 can read out of a spell's row.
    void SwipeTail()
    {
        ForEachPlayer(me->GetMap(), [this](Player* player)
        {
            if (!me->IsWithinDist(player, 15.0f) || !me->isInBack(player, float(M_PI) * 50.0f / 180.0f))
                return;

            HitWithSpell(me, player, SPELL_TAIL_SWIPE);
            player->KnockbackFrom(me->GetPositionX(), me->GetPositionY(), 10.0f, 9.0f);
        });
    }

    void IgniteSoul()
    {
        Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 70.0f, true);
        if (!target)
            return;

        Talk(EMOTE_IGNITE_SOUL, target);
        Talk(SAY_IGNITE_SOUL);
        DoCast(target, SPELL_IGNITE_SOUL);
        ObjectGuid const guid = target->GetGUID();
        _bones.Schedule(9s, [this, guid](TaskContext /*context*/)
        {
            Player* burning = ObjectAccessor::GetPlayer(*me, guid);
            if (!burning || !burning->IsAlive())
                return;

            uint32 const amount = burning->GetHealth() / 4;
            ForEachPlayer(me->GetMap(), [&](Player* player)
            {
                if (player->GetGUID() != guid && me->IsWithinDist(player, TerraceRadius))
                    HitWithSpell(me, player, SPELL_IGNITE_SOUL_BURST, amount);
            });
        });
    }

    void CharEarth()
    {
        Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 70.0f, true);
        if (!target)
            return;

        // The auras of ground effects of one caster add up where the effects overlap: no two at one place.
        Position const pos = target->GetPosition();
        for (Position const& old : _charred)
            if (old.GetExactDist2d(&pos) < 16.0f)
                return;

        if (_charred.size() >= 4)
        {
            me->RemoveDynObject(SPELL_CHARRED_EARTH);
            _charred.clear();
        }

        _charred.push_back(pos);
        me->CastSpell(pos.GetPositionX(), pos.GetPositionY(), pos.GetPositionZ(), SPELL_CHARRED_EARTH, true);
    }

    void TakeOff()
    {
        if (_phase != Phase::Ground || !me->IsAlive() || !me->IsEngaged())
            return;

        _phase = Phase::Air;
        _wipeTimer = 0;
        scheduler.CancelAll();
        me->InterruptNonMeleeSpells(false);
        Talk(SAY_TAKE_OFF);
        SetFlying(true);
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MoveTakeoff(POINT_AIR, me->GetPositionX(), me->GetPositionY(),
            TerraceCenter.GetPositionZ() + 18.0f, 10.0f);
        _bones.Schedule(3s, [this](TaskContext /*context*/)
        {
            RainOfBones();
        }).Schedule(45s, [this](TaskContext /*context*/)
        {
            Land();
        });
    }

    void RainOfBones()
    {
        DoCastSelf(SPELL_RAIN_OF_BONES);
        _bones.Schedule(4s, [this](TaskContext /*context*/)
        {
            // The spell brings the Bonecurse where he hovers; the script puts it on the ground.
            Creature* bonecurse = nullptr;
            for (ObjectGuid const& guid : summons)
                if (Creature* summon = ObjectAccessor::GetCreature(*me, guid))
                    if (summon->GetEntry() == NPC_BONECURSE && summon->IsAlive())
                        bonecurse = summon;
            if (!bonecurse && _phase == Phase::Air)
                bonecurse = me->SummonCreature(NPC_BONECURSE, TerraceCenter, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5000);
            if (bonecurse && std::fabs(bonecurse->GetPositionZ() - TerraceCenter.GetPositionZ()) > 3.0f)
                bonecurse->NearTeleportTo(TerraceCenter.GetPositionX(), TerraceCenter.GetPositionY(),
                    TerraceCenter.GetPositionZ() + 0.5f, TerraceCenter.GetOrientation());
        });
    }

    void Land()
    {
        if (_phase != Phase::Air || _landing)
            return;

        _landing = true;
        summons.DespawnAll();
        Talk(SAY_LAND);
        me->GetMotionMaster()->MoveLand(POINT_GROUND, TerraceCenter, 10.0f);
        _bones.Schedule(6s, [this](TaskContext /*context*/)
        {
            FightOnGround();                        // in case the landing was never reported
        });
    }

    void FightOnGround()
    {
        if (_phase != Phase::Air)
            return;

        _bones.CancelAll();
        _phase = Phase::Ground;
        _landing = false;
        SetFlying(false);
        ScheduleGround();
        if (Unit* target = SelectTarget(SelectTargetMethod::MaxThreat, 0, 100.0f, true))
            AttackStart(target);
        else
            DoZoneInCombat();
    }

    // Nobody is left: he goes, and the Image of Medivh may call him again.
    void LeaveTerrace(EvadeReason why)
    {
        _bones.CancelAll();
        ClearTraces();
        _phase = Phase::Ground;
        _landing = false;
        _flown = false;
        SetFlying(false);
        BossAI::EnterEvadeMode(why);
        me->DespawnOrUnsummon(1s);
    }

    void ClearTraces()
    {
        me->RemoveDynObject(SPELL_CHARRED_EARTH);
        RemoveAurasFromPlayers(instance, { SPELL_CHARRED_EARTH, SPELL_BURNING_BONES, SPELL_IGNITE_SOUL,
            SPELL_JAGGED_SHARDS });
    }

    TaskScheduler _bones;                           // runs beside the casts, unlike the timers of BossAI
    std::vector<Position> _charred;
    Phase _phase = Phase::Ground;
    uint32 _wipeTimer = 0;
    bool _flown = false;
    bool _landing = false;
};

struct npc_nightbane_bonecurse_rtk : public ScriptedAI
{
    npc_nightbane_bonecurse_rtk(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        scheduler.CancelAll();
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        scheduler.Schedule(2s, [this](TaskContext /*context*/)
        {
            DoZoneInCombat();
        });
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        scheduler.Schedule(3s, [this](TaskContext context)
        {
            DoCastAOE(SPELL_JAGGED_SHARDS);
            context.Repeat(10s);
        }).Schedule(8s, [this](TaskContext context)
        {
            if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 70.0f, true))
            {
                Talk(EMOTE_ABSORB_VITALITY, target);
                DoCast(target, SPELL_ABSORB_VITALITY);
            }
            context.Repeat(20s);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
        if (UpdateVictim())
            DoMeleeAttackIfReady();
    }
};

struct npc_image_of_arcanagos_rtk : public ScriptedAI
{
    npc_image_of_arcanagos_rtk(Creature* creature) : ScriptedAI(creature)
    {
        me->SetCanFly(true);
        me->SetDisableGravity(true);
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UnitFlags(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE));
    }

    void UpdateAI(uint32 /*diff*/) override { }
};

struct npc_image_of_medivh_rtk : public ScriptedAI
{
    npc_image_of_medivh_rtk(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript())
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void Reset() override
    {
        me->SetVisible(IsWaiting());
    }

    void sGossipHello(Player* player) override
    {
        ClearGossipMenuFor(player);
        if (!_busy && IsWaiting())
            AddGossipItemFor(player, GOSSIP_ICON_CHAT,
                "The fragments of your soul are together again. Show us your past.",
                GOSSIP_SENDER_MAIN, GOSSIP_ACTION_CALL);
        SendGossipMenuFor(player, player->GetGossipTextId(me), me->GetGUID());
    }

    void sGossipSelect(Player* player, uint32 /*sender*/, uint32 /*action*/) override
    {
        CloseGossipMenuFor(player);
        if (!_busy && IsWaiting())
            StartScene();
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
        if (_busy)
            return;

        // He shows himself once the last fragment is found, and again after a wipe.
        _lookTimer += diff;
        if (_lookTimer < 2000)
            return;

        _lookTimer = 0;
        if (me->IsVisible() != IsWaiting())
            me->SetVisible(IsWaiting());
    }

private:
    bool IsWaiting() const
    {
        return _instance && _instance->GetData(DATA_FRAGMENTS_FOUND) &&
            _instance->GetBossState(DATA_NIGHTBANE) != DONE &&
            _instance->GetBossState(DATA_NIGHTBANE) != IN_PROGRESS;
    }

    void StartScene()
    {
        _busy = true;
        if (_scenePlayed)
        {
            CallNightbane();
            return;
        }

        _scenePlayed = true;
        Talk(EMOTE_CHILL);
        if (Creature* arcanagos = me->SummonCreature(NPC_IMAGE_OF_ARCANAGOS, ArcanagosPos, TEMPSUMMON_TIMED_DESPAWN,
            35000))
            _arcanagos = arcanagos->GetGUID();

        scheduler.Schedule(4s, [this](TaskContext /*context*/)
        {
            Talk(SAY_MEDIVH_FIRST);
        }).Schedule(11s, [this](TaskContext /*context*/)
        {
            Talk(SAY_MEDIVH_SECOND);
        }).Schedule(18s, [this](TaskContext /*context*/)
        {
            if (Creature* arcanagos = ObjectAccessor::GetCreature(*me, _arcanagos))
                arcanagos->AI()->Talk(SAY_ARCANAGOS);
        }).Schedule(25s, [this](TaskContext /*context*/)
        {
            Talk(SAY_MEDIVH_THIRD);
        }).Schedule(32s, [this](TaskContext /*context*/)
        {
            Talk(EMOTE_MEDIVH_SPELL);
        }).Schedule(34s, [this](TaskContext /*context*/)
        {
            if (Creature* arcanagos = ObjectAccessor::GetCreature(*me, _arcanagos))
                arcanagos->DespawnOrUnsummon();
            CallNightbane();
        });
    }

    void CallNightbane()
    {
        me->SetVisible(false);
        me->SummonCreature(NPC_NIGHTBANE, ArcanagosPos, TEMPSUMMON_DEAD_DESPAWN);
        scheduler.Schedule(20s, [this](TaskContext context)
        {
            // As long as he is there, alive, the Image keeps out of the way.
            if (me->FindNearestCreature(NPC_NIGHTBANE, 200.0f))
                context.Repeat(5s);
            else
                _busy = false;
        });
    }

    InstanceScript* _instance;
    ObjectGuid _arcanagos;
    uint32 _lookTimer = 0;
    bool _busy = false;
    bool _scenePlayed = false;
};

struct npc_soul_fragment_rtk : public ScriptedAI
{
    npc_soul_fragment_rtk(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        scheduler.Schedule(2s, [this](TaskContext context)
        {
            if (IsFound())
                return;
            context.Repeat(1s);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }

private:
    bool IsFound()
    {
        InstanceScript* instance = me->GetInstanceScript();
        if (!instance || me->IsInCombat())
            return false;

        bool found = false;
        ForEachPlayer(me->GetMap(), [&](Player* player)
        {
            if (!player->IsInCombat() && me->IsWithinDist3d(player, 7.0f) && me->IsWithinLOSInMap(player))
                found = true;
        });
        if (!found)
            return false;

        ForEachPlayer(me->GetMap(), [this](Player* player)
        {
            player->KilledMonsterCredit(me->GetEntry());
        });
        instance->SetData(DATA_FRAGMENT, me->GetEntry());
        me->DespawnOrUnsummon(500ms, 604800s);              // found once per instance
        return true;
    }
};

void AddSC_boss_nightbane_rtk_dc()
{
    RegisterRTKCreatureAI(boss_nightbane_rtk);
    RegisterRTKCreatureAI(npc_nightbane_bonecurse_rtk);
    RegisterRTKCreatureAI(npc_image_of_arcanagos_rtk);
    RegisterRTKCreatureAI(npc_image_of_medivh_rtk);
    RegisterRTKCreatureAI(npc_soul_fragment_rtk);
}
