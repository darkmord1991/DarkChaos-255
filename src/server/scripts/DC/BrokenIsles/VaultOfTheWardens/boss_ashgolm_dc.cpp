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
 * Vault of the Wardens: Ash'golm (map 1493).
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/VaultoftheWardens/boss_ashgolm.cpp).
 * LegionCore is GPL-2.0-or-later.
 *
 *   boss_ashgolm_dc                    creature 95886
 *   npc_votw_ember                     creature 99233
 *   npc_votw_countermeasures           creature 99240
 *   npc_votw_lava                      creature 5900005
 *
 * DC deltas vs LegionCore:
 *   * Every ability comes earlier than in the live game and the countermeasures are armed after 23 seconds, not 45:
 *     with five bots the fight lasts about forty seconds.
 *   * The countermeasures are three devices on the platform. A click on one freezes the room three seconds later. When
 *     nobody of the group can click, they work by themselves after 5 seconds; with people in the group after 25.
 *   * Lava lies there as an invisible helper. The first who steps in takes it away and burns (four stacks at most); an
 *     ember that lies in it takes it, too, and explodes soon after.
 *   * A volcano and its lava last one minute, not ten. At most three embers live at a time.
 *
 * What a bot has to do: step out of the volcanoes, kill the embers.
 */

#include "SpellInfo.h"
#include "vault_of_the_wardens_dc.h"

using namespace VaultOfTheWardens;
using namespace DCLegionFight;

namespace
{
enum AshgolmTexts
{
    SAY_AGGRO                       = 0,
    SAY_LAVA_WREATH                 = 1,
    SAY_FREEZE                      = 2,
    EMOTE_FREEZE                    = 3,
    SAY_THAWED                      = 4,
    SAY_EMBER                       = 5,
    SAY_DEATH                       = 6,
    EMOTE_ARMED                     = 7
};

enum AshgolmSpells
{
    SPELL_FROZEN                    = 200354,
    SPELL_HEAT_UP                   = 200981,
    SPELL_SMOLDERING                = 193209,
    SPELL_VOLCANO                   = 192622,
    SPELL_VOLCANO_MISSILE           = 192621,
    SPELL_VOLCANO_AREA              = 192520,
    SPELL_LAVA_WREATH               = 192631,
    SPELL_LAVA_WREATH_MISSILE       = 193354,
    SPELL_LAVA_WREATH_AREA          = 192571,
    SPELL_FISSURE                   = 192522,
    SPELL_FISSURE_AREA              = 193238,
    SPELL_LAVA                      = 192519,
    SPELL_BRITTLE                   = 192517,

    // Ember
    SPELL_EMBER_SMOLDERING          = 195188,
    SPELL_SEAR                      = 195332,
    SPELL_FIRED_UP                  = 202169,
    SPELL_DETONATE                  = 195187,
    SPELL_EMBER_BRITTLE             = 201523,

    // Countermeasures
    SPELL_DEVICE_ARMED              = 195189,
    SPELL_DEVICE_BEAM               = 195213,
    SPELL_DEVICE_FREEZES            = 195227
};

enum AshgolmData
{
    DATA_LAVA_RADIUS                = 1             // SetData of the lava: tenths of a yard
};

// Directions from the centre to the three statues that hold the frost.
float const deviceAngles[] = { 4.837f, 3.158f, 1.417f };
float const DeviceDistance = 24.0f;

float const FissureStep = 6.0f;
uint8 const FissurePools = 5;
uint8 const WreathPools = 6;
uint8 const MaxLavaStacks = 4;
std::size_t const MaxEmbers = 3;
}

struct boss_ashgolm_dc : public BossAI
{
    boss_ashgolm_dc(Creature* creature) : BossAI(creature, DATA_ASHGOLM) { }

    void Reset() override
    {
        _Reset();
        _beside.CancelAll();
        _armed = false;
        _brittle = false;
        me->SetControlled(false, UNIT_STATE_STUNNED);
        me->RemoveAurasDueToSpell(SPELL_BRITTLE);
        me->RemoveAurasDueToSpell(SPELL_SMOLDERING);
        me->SetReactState(REACT_DEFENSIVE);
        ClearTraces();
        me->AddAura(SPELL_FROZEN, me);
    }

    void JustReachedHome() override
    {
        BossAI::JustReachedHome();
        me->AddAura(SPELL_FROZEN, me);
    }

    void JustEngagedWith(Unit* who) override
    {
        me->RemoveAurasDueToSpell(SPELL_FROZEN);
        me->SetReactState(REACT_AGGRESSIVE);
        BossAI::JustEngagedWith(who);
        Talk(SAY_AGGRO);
        DoCastSelf(SPELL_HEAT_UP);
        ArmDevicesIn(23s);
    }

    void ScheduleTasks() override
    {
        // The clock stands still while he heats up.
        ScheduleTimedEvent(3s, [this] { DoCastAOE(SPELL_VOLCANO); }, 18s);
        ScheduleTimedEvent(9s, [this] { SummonEmber(); }, 15s);
        ScheduleTimedEvent(12s, [this] { DoCastAOE(SPELL_LAVA_WREATH); }, 40s);
        ScheduleTimedEvent(19s, [this] { DoCastVictim(SPELL_FISSURE); }, 32s);
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        BossAI::OnSpellCast(spell);
        if (spell->Id == SPELL_HEAT_UP)
            DoCastSelf(SPELL_SMOLDERING, true);
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spell) override
    {
        switch (spell->Id)
        {
            case SPELL_VOLCANO:
                me->CastSpell(target->GetPositionX(), target->GetPositionY(), target->GetPositionZ(),
                    SPELL_VOLCANO_MISSILE, true);
                break;
            case SPELL_LAVA_WREATH:
                ThrowWreath(target->GetPosition());
                break;
            case SPELL_FISSURE:
                OpenFissure(AshgolmCenter.GetAngle(target));
                break;
            default:
                break;
        }
    }

    // Somebody has clicked one of the devices.
    void DoAction(int32 action) override
    {
        if (action != ACTION_CLICKED || !_armed || !me->IsEngaged())
            return;

        _armed = false;
        for (Creature* device : SummonsOf(me, summons, NPC_COUNTERMEASURES))
        {
            device->RemoveNpcFlag(UNIT_NPC_FLAG_GOSSIP);
            device->CastSpell(me, SPELL_DEVICE_BEAM, true);
        }

        _beside.Schedule(3s, [this](TaskContext /*context*/) { Freeze(); });
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        _beside.CancelAll();
        ClearTraces();
        Talk(SAY_DEATH);
    }

    void UpdateAI(uint32 diff) override
    {
        if (me->IsEngaged())
        {
            if (!CheckInRoom())
                return;

            _beside.Update(diff);
            if (_brittle)
            {
                UpdateVictim();
                return;
            }
        }

        BossAI::UpdateAI(diff);
    }

private:
    // ---- lava ------------------------------------------------------------------------------------------------------
    void ThrowWreath(Position const& center)
    {
        Talk(SAY_LAVA_WREATH);
        me->CastSpell(center.GetPositionX(), center.GetPositionY(), center.GetPositionZ(), SPELL_LAVA_WREATH_MISSILE,
            true);
        _beside.Schedule(2s, [this, center](TaskContext /*context*/)
        {
            for (uint8 pool = 0; pool < WreathPools; ++pool)
                PourLava(center, 5.0f, 2.0f * float(M_PI) * pool / WreathPools, SPELL_LAVA_WREATH_AREA, 25);
        });
    }

    void OpenFissure(float angle)
    {
        _beside.Schedule(1s, [this, angle](TaskContext /*context*/)
        {
            for (uint8 pool = 0; pool < FissurePools; ++pool)
                PourLava(AshgolmCenter, FissureStep * pool, angle, SPELL_FISSURE_AREA, 35);
        });
    }

    void PourLava(Position const& from, float distance, float angle, uint32 look, uint32 tenths)
    {
        Position const place = { from.GetPositionX() + distance * std::cos(angle),
            from.GetPositionY() + distance * std::sin(angle), AshgolmCenter.GetPositionZ(), 0.0f };
        if (place.GetExactDist2d(&AshgolmCenter) > 30.0f)
            return;

        if (Creature* lava = me->SummonCreature(NPC_AREA_LAVA, place, TEMPSUMMON_TIMED_DESPAWN, 60000))
        {
            lava->AI()->SetData(DATA_LAVA_RADIUS, tenths);
            lava->CastSpell(lava, look, true);
        }
    }

    // ---- embers ----------------------------------------------------------------------------------------------------
    void SummonEmber()
    {
        if (SummonsOf(me, summons, NPC_EMBER).size() >= MaxEmbers)
            return;

        std::list<GameObject*> volcanoes;
        me->GetGameObjectListWithEntryInGrid(volcanoes, GO_VOLCANO, 60.0f);
        if (volcanoes.empty())
            return;

        // Beside the volcano: who fights the ember should not have to stand in the fire.
        GameObject const* volcano = Acore::Containers::SelectRandomContainerElement(volcanoes);
        float const angle = volcano->GetAngle(&AshgolmCenter);
        Position const place = { volcano->GetPositionX() + 7.0f * std::cos(angle),
            volcano->GetPositionY() + 7.0f * std::sin(angle), AshgolmCenter.GetPositionZ(), angle };
        if (me->SummonCreature(NPC_EMBER, place, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5000) && !_emberSpoken)
        {
            _emberSpoken = true;
            Talk(SAY_EMBER);
        }
    }

    // ---- countermeasures -------------------------------------------------------------------------------------------
    void ArmDevicesIn(Milliseconds delay)
    {
        _beside.Schedule(delay, [this](TaskContext /*context*/)
        {
            _armed = true;
            Talk(EMOTE_ARMED);
            for (float angle : deviceAngles)
                me->SummonCreature(NPC_COUNTERMEASURES, AshgolmCenter.GetPositionX() + DeviceDistance * std::cos(angle),
                    AshgolmCenter.GetPositionY() + DeviceDistance * std::sin(angle), AshgolmCenter.GetPositionZ(),
                    Position::NormalizeOrientation(angle + float(M_PI)), TEMPSUMMON_MANUAL_DESPAWN);

            _beside.Schedule(HasPerson(me->GetMap()) ? 25s : 5s, [this](TaskContext /*context*/)
            {
                DoAction(ACTION_CLICKED);
            });
        });
    }

    void Freeze()
    {
        for (Creature* device : SummonsOf(me, summons, NPC_COUNTERMEASURES))
        {
            device->CastSpell(device, SPELL_DEVICE_FREEZES, true);
            device->DespawnOrUnsummon(2s);
        }

        Talk(SAY_FREEZE);
        Talk(EMOTE_FREEZE);
        _brittle = true;
        me->InterruptNonMeleeSpells(false);
        me->RemoveAurasDueToSpell(SPELL_SMOLDERING);
        me->AddAura(SPELL_BRITTLE, me);
        me->SetControlled(true, UNIT_STATE_STUNNED);
        for (Creature* ember : SummonsOf(me, summons, NPC_EMBER))
        {
            ember->InterruptNonMeleeSpells(false);
            ember->AddAura(SPELL_EMBER_BRITTLE, ember);
            ember->SetControlled(true, UNIT_STATE_STUNNED);
        }

        SetIcicles(true);
        _beside.Schedule(20s, [this](TaskContext /*context*/) { Thaw(); });
        ArmDevicesIn(80s);
    }

    void Thaw()
    {
        _brittle = false;
        me->RemoveAurasDueToSpell(SPELL_BRITTLE);
        me->SetControlled(false, UNIT_STATE_STUNNED);
        DoCastSelf(SPELL_SMOLDERING, true);
        Talk(SAY_THAWED);
        for (Creature* ember : SummonsOf(me, summons, NPC_EMBER))
        {
            ember->RemoveAurasDueToSpell(SPELL_EMBER_BRITTLE);
            ember->SetControlled(false, UNIT_STATE_STUNNED);
        }

        SetIcicles(false);
    }

    void SetIcicles(bool seen)
    {
        if (instance)
            instance->HandleGameObject(DATA_ASHGOLM_ICICLES, seen);
    }

    void ClearTraces()
    {
        me->RemoveDynObject(SPELL_VOLCANO_AREA);
        RemoveAurasFromPlayers(instance, { SPELL_VOLCANO_AREA, SPELL_LAVA });
        std::list<GameObject*> volcanoes;
        me->GetGameObjectListWithEntryInGrid(volcanoes, GO_VOLCANO, 80.0f);
        for (GameObject* volcano : volcanoes)
            volcano->DespawnOrUnsummon();
        _emberSpoken = false;
    }

    TaskScheduler _beside;                          // runs beside his casts
    bool _armed = false;
    bool _brittle = false;
    bool _emberSpoken = false;
};

struct npc_votw_ember : public ScriptedAI
{
    npc_votw_ember(Creature* creature) : ScriptedAI(creature)
    {
        scheduler.SetValidator([this] { return !me->HasUnitState(UNIT_STATE_CASTING | UNIT_STATE_STUNNED); });
    }

    // It burns where it stands.
    void AttackStart(Unit* target) override
    {
        AttackStartNoMove(target);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        DoCastSelf(SPELL_EMBER_SMOLDERING, true);
        scheduler.Schedule(2s, [this](TaskContext context)
        {
            DoCastRandomTarget(SPELL_SEAR, 0, 80.0f);
            context.Repeat(4s);
        });
        scheduler.Schedule(IsMythic(me) ? 40s : 120s, [this](TaskContext /*context*/) { DoCastAOE(SPELL_DETONATE); });
    }

    void SpellHit(Unit* /*caster*/, SpellInfo const* spell) override
    {
        if (spell->Id != SPELL_FIRED_UP)
            return;

        me->InterruptNonMeleeSpells(false);
        scheduler.Schedule(500ms, [this](TaskContext /*context*/) { DoCastAOE(SPELL_DETONATE); });
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        scheduler.Update(diff);
        DoMeleeAttackIfReady();
    }
};

struct npc_votw_countermeasures : public ScriptedAI
{
    npc_votw_countermeasures(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_DEVICE_ARMED, true);
    }

    void SetGUID(ObjectGuid const& /*guid*/, int32 id) override
    {
        if (id == ACTION_CLICKED)
            if (InstanceScript* instance = me->GetInstanceScript())
                SendAction(instance->GetCreature(DATA_ASHGOLM), ACTION_CLICKED);
    }

    void AttackStart(Unit* /*target*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }
    void UpdateAI(uint32 /*diff*/) override { }
};

struct npc_votw_lava : public AreaHelperAI
{
    npc_votw_lava(Creature* creature) : AreaHelperAI(creature, 2.5f)
    {
        scheduler.Schedule(2s, [this](TaskContext context)
        {
            HeatEmber();
            context.Repeat(1s);
        });
    }

    void SetData(uint32 type, uint32 tenths) override
    {
        if (type == DATA_LAVA_RADIUS)
            SetRadius(tenths / 10.0f);
    }

    void OnEnter(Player* player) override
    {
        if (_gone || player->GetAuraCount(SPELL_LAVA) >= MaxLavaStacks)
            return;

        TakeAway(player, SPELL_LAVA);
    }

private:
    void HeatEmber()
    {
        if (_gone)
            return;

        Creature* ember = me->FindNearestCreature(NPC_EMBER, GetRadius());
        if (ember && !ember->HasAura(SPELL_FIRED_UP))
            TakeAway(ember, SPELL_FIRED_UP);
    }

    void TakeAway(Unit* target, uint32 spellId)
    {
        InstanceScript* instance = me->GetInstanceScript();
        Creature* boss = instance ? instance->GetCreature(DATA_ASHGOLM) : nullptr;
        if (!boss || !boss->IsAlive())
            return;

        _gone = true;
        boss->CastSpell(target, spellId, true);
        me->DespawnOrUnsummon(100ms);
    }

    bool _gone = false;
};

void AddSC_boss_ashgolm_dc()
{
    RegisterVOTWCreatureAI(boss_ashgolm_dc);
    RegisterVOTWCreatureAI(npc_votw_ember);
    new npc_votw_clickable<npc_votw_countermeasures>("npc_votw_countermeasures");
    RegisterVOTWCreatureAI(npc_votw_lava);
}
