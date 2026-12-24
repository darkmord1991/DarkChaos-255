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
 * Vault of the Wardens: Glazer (map 1493).
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/VaultoftheWardens/boss_glazer.cpp), with the beam rules of
 * FelsoriaPlayerbot's copy (one hit of the beam ends the phase, pulse and gaze start anew). Both are GPL-2.0-or-later.
 *
 *   boss_glazer_dc                     creature 95887
 *   npc_votw_lens                      creature 98082
 *   npc_votw_glazer_beam               creature 102310
 *   npc_votw_pulse                     creature 5900006
 *   spell_votw_radiation               spell 195032
 *
 * DC deltas vs LegionCore:
 *   * The boss reckons the way of the beam: from lens to lens, to a wall or to himself. The lenses do not search.
 *   * The first beam comes after 15 seconds, not 30: with five bots the fight lasts about forty seconds.
 *   * A click turns a lens by a quarter. When nobody of the group can click, the lenses turn by themselves after three
 *     seconds, one step in 0.7 seconds; with people in the group after 15 seconds without a click.
 *   * A bot takes no more than four hits of one beam, because bots do not walk out of it.
 *   * The pulse is an invisible helper that flies in straight lines and bounces off the edge of the platform.
 *
 * What a bot has to do: step out of the gaze. The rest goes without them.
 */

#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "vault_of_the_wardens_dc.h"
#include <array>
#include <map>

using namespace VaultOfTheWardens;
using namespace DCLegionFight;

namespace
{
enum GlazerTexts
{
    SAY_AGGRO                       = 0,
    SAY_LINGERING_GAZE              = 1,
    SAY_FOCUS                       = 2,
    SAY_REFLECTED                   = 3,
    SAY_NOT_CLOSE                   = 4,
    SAY_PULSE                       = 5,
    EMOTE_FOCUSING                  = 6,
    SAY_DEATH                       = 7
};

enum GlazerSpells
{
    SPELL_PULSE                     = 194849,
    SPELL_PULSE_AREA                = 194853,
    SPELL_PULSE_HIT                 = 194880,
    SPELL_LINGERING_GAZE            = 194942,
    SPELL_LINGERING_GAZE_AREA       = 194946,
    SPELL_TELEPORT_CENTER           = 194149,
    SPELL_ENERGIZE                  = 193443,
    SPELL_FOCUSING                  = 194323,
    SPELL_RADIATION_LEVEL           = 195034,
    SPELL_BEAM                      = 201042,
    SPELL_BEAM_HIT                  = 202046,

    // Lens
    SPELL_LENS_RISES                = 203926,
    SPELL_LENS_BEAM                 = 193373,
    SPELL_BEAMED                    = 194333
};

enum GlazerMisc
{
    NPC_BEAM_WALL                   = 98118,
    DISPLAY_FLOOR_TILE              = 30352,
    DATA_FLIGHT_ANGLE               = 1             // SetData of the pulse: thousandths of a radian
};

enum GlazerPhases : uint8
{
    PHASE_FIGHT,
    PHASE_CHARGING,
    PHASE_SWEEP,                                    // the beam wanders toward the first lens
    PHASE_LENSES
};

std::size_t const MaxLenses = 5;

// The lenses stand in the order in which the beam has to run. Then it hits him in the back.
struct LensPlan
{
    Position sweepFrom;
    Position sweepTo;
    std::size_t count;
    std::array<Position, MaxLenses> lenses;
};

LensPlan const plans[] =
{
    { { 4486.56f, -708.61f, 117.4f, 0.0f }, { 4507.93f, -669.62f, 117.54f, 0.0f }, 3,
      { { { 4485.78f, -673.26f, 117.23f, 5.498f },
          { 4451.21f, -638.68f, 117.23f, 0.785f },
          { 4433.92f, -655.97f, 117.23f, 2.356f } } } },
    { { 4451.38f, -628.36f, 117.81f, 0.0f }, { 4421.46f, -643.74f, 117.46f, 0.0f }, 5,
      { { { 4433.92f, -655.97f, 117.23f, 3.142f },
          { 4468.50f, -655.97f, 117.23f, 0.0f },
          { 4468.50f, -690.55f, 117.23f, 0.785f },
          { 4451.21f, -707.84f, 117.23f, 5.498f },
          { 4442.56f, -699.19f, 117.23f, 1.257f } } } }
};

float const QuarterTurn = 0.5f * float(M_PI);
float const LensAim = 0.08f;                        // how far off a lens still hits the next one
float const WallAim = 0.12f;
float const SweepSpeed = 12.0f;
float const BeamHalfWidth = 1.5f;
uint8 const MaxBeamHitsOfBots = 4;

float const PulseSpeed = 12.1f;
float const PulseRadius = 2.0f;
float const PulseRange = 117.0f;
float const PlatformRadius = 38.0f;

float OffLine(Position const& from, float facing, WorldObject const* object)
{
    float const off = Position::NormalizeOrientation(from.GetAngle(object) - facing);
    return std::min(off, 2.0f * float(M_PI) - off);
}
}

struct boss_glazer_dc : public BossAI
{
    boss_glazer_dc(Creature* creature) : BossAI(creature, DATA_GLAZER) { }

    void Reset() override
    {
        _Reset();
        _beside.CancelAll();
        _phase = PHASE_FIGHT;
        me->SetReactState(REACT_AGGRESSIVE);
        me->SetControlled(false, UNIT_STATE_ROOT);
        ClearTraces();
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        Talk(SAY_AGGRO);
        FocusIn(15s);
    }

    void ScheduleTasks() override
    {
        ScheduleTimedEvent(5s, [this] { DoCastAOE(SPELL_PULSE); }, 12s);
        ScheduleTimedEvent(9s, [this]
        {
            if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 60.0f, true))
            {
                Talk(SAY_LINGERING_GAZE);
                DoCast(target, SPELL_LINGERING_GAZE);
            }
        }, 18s);
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spell) override
    {
        if (spell->Id != SPELL_PULSE)
            return;

        FaceNow(me, target);
        Talk(SAY_PULSE);
        if (Creature* pulse = me->SummonCreature(NPC_AREA_PULSE, me->GetPosition(), TEMPSUMMON_TIMED_DESPAWN, 12000))
            pulse->AI()->SetData(DATA_FLIGHT_ANGLE, uint32(me->GetOrientation() * 1000.0f));
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        BossAI::OnSpellCast(spell);
        if (spell->Id == SPELL_ENERGIZE)
            Focus();
    }

    // The beam has reached the end of its first way.
    void DoAction(int32 action) override
    {
        if (action == ACTION_SWEPT && _phase == PHASE_SWEEP)
            LightLenses();
    }

    // Somebody has clicked a lens.
    void SetGUID(ObjectGuid const& guid, int32 id) override
    {
        if (id != ACTION_CLICKED || _phase != PHASE_LENSES)
            return;

        for (std::size_t lens = 0; lens < Plan().count; ++lens)
            if (_lenses[lens] == guid)
            {
                TurnLens(lens);
                _quiet = 0;
                TraceBeam();
                return;
            }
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
            if (_phase != PHASE_FIGHT)
            {
                UpdateVictim();
                return;
            }
        }

        BossAI::UpdateAI(diff);
    }

    enum GlazerActions
    {
        ACTION_SWEPT                = 10
    };

private:
    struct Ray
    {
        Position from;
        Position to;
    };

    LensPlan const& Plan() const { return plans[_plan]; }

    // ---- the beam --------------------------------------------------------------------------------------------------
    void FocusIn(Milliseconds delay)
    {
        _beside.Schedule(delay, [this](TaskContext context)
        {
            if (me->HasUnitState(UNIT_STATE_CASTING))
            {
                context.Repeat(500ms);
                return;
            }

            _phase = PHASE_CHARGING;
            scheduler.CancelAll();
            me->SetReactState(REACT_PASSIVE);
            me->AttackStop();
            DoCastSelf(SPELL_TELEPORT_CENTER, true);
            Position const& home = me->GetHomePosition();
            me->NearTeleportTo(home.GetPositionX(), home.GetPositionY(), home.GetPositionZ(), me->GetOrientation());
            me->SetControlled(true, UNIT_STATE_ROOT);
            _beside.Schedule(500ms, [this](TaskContext /*context*/)
            {
                Talk(SAY_FOCUS);
                DoCastSelf(SPELL_ENERGIZE);
            });
            _beside.Schedule(4s, [this](TaskContext /*context*/) { Focus(); });
        });
    }

    void Focus()
    {
        if (_phase != PHASE_CHARGING)
            return;

        _phase = PHASE_SWEEP;
        _plan = urand(0, std::size(plans) - 1);
        _beamHits.clear();
        _rays.clear();
        DoCastSelf(SPELL_FOCUSING, true);
        Talk(EMOTE_FOCUSING);
        for (std::size_t lens = 0; lens < Plan().count; ++lens)
        {
            _facing[lens] = Plan().lenses[lens].GetOrientation();
            _aims[lens].Clear();
            _lenses[lens].Clear();
            if (Creature* summon = me->SummonCreature(NPC_LENS, Plan().lenses[lens], TEMPSUMMON_MANUAL_DESPAWN))
                _lenses[lens] = summon->GetGUID();
        }

        if (Creature* target = me->SummonCreature(NPC_GLAZER_BEAM, Plan().sweepFrom, TEMPSUMMON_TIMED_DESPAWN, 15000))
        {
            _sweeper = target->GetGUID();
            FaceNow(me, target);
            me->CastSpell(target, SPELL_BEAM, true);
            target->GetMotionMaster()->MovePoint(1, Plan().sweepTo, FORCED_MOVEMENT_RUN, SweepSpeed, false);
        }

        float const time = Plan().sweepFrom.GetExactDist2d(&Plan().sweepTo) / SweepSpeed;
        _beside.Schedule(Milliseconds(uint32(time * IN_MILLISECONDS) + 1000), [this](TaskContext /*context*/)
        {
            DoAction(ACTION_SWEPT);
        });
        _beside.Schedule(500ms, [this](TaskContext context)
        {
            if (_phase == PHASE_SWEEP)
                SweepOn();
            else if (_phase != PHASE_LENSES)
                return;

            if (context.GetRepeatCounter() % 2)
                BurnInBeam();
            context.Repeat(500ms);
        });
    }

    void SweepOn()
    {
        _rays.clear();
        if (Creature* target = ObjectAccessor::GetCreature(*me, _sweeper))
        {
            me->SetFacingToObject(target);
            _rays.push_back({ me->GetPosition(), target->GetPosition() });
        }
    }

    void LightLenses()
    {
        _phase = PHASE_LENSES;
        _quiet = 0;
        me->InterruptNonMeleeSpells(false);
        summons.DespawnEntry(NPC_GLAZER_BEAM);
        Creature* first = ObjectAccessor::GetCreature(*me, _lenses[0]);
        if (first)
        {
            FaceNow(me, first);
            me->CastSpell(first, SPELL_BEAM, true);
        }

        uint32 const wait = HasPerson(me->GetMap()) ? 20 : 3;       // steps of 0.7 seconds
        TraceBeam();
        _beside.Schedule(700ms, [this, wait](TaskContext context)
        {
            if (_phase != PHASE_LENSES)
                return;

            if (++_quiet > wait)
                TurnByItself();
            else
                TraceBeam();
            context.Repeat(700ms);
        });
    }

    void TurnLens(std::size_t lens)
    {
        _facing[lens] = Position::NormalizeOrientation(_facing[lens] - QuarterTurn);
        if (Creature* creature = ObjectAccessor::GetCreature(*me, _lenses[lens]))
        {
            creature->SetOrientation(_facing[lens]);
            creature->SetFacingTo(_facing[lens]);
        }
    }

    // One step of the first lens that does not yet shine on the next.
    void TurnByItself()
    {
        for (std::size_t lens = 0; lens < Plan().count; ++lens)
        {
            Creature* creature = ObjectAccessor::GetCreature(*me, _lenses[lens]);
            Creature* next = lens + 1 < Plan().count ? ObjectAccessor::GetCreature(*me, _lenses[lens + 1]) : me;
            if (!creature || !next)
            {
                Reflect(nullptr);                       // a lens is lost: no way to solve it
                return;
            }

            if (OffLine(creature->GetPosition(), _facing[lens], next) > LensAim)
            {
                TurnLens(lens);
                TraceBeam();
                return;
            }
        }

        TraceBeam();
    }

    void TraceBeam()
    {
        std::array<bool, MaxLenses> lit = { };
        _rays.clear();
        std::size_t lens = 0;
        Position from = me->GetPosition();
        while (Creature* creature = ObjectAccessor::GetCreature(*me, _lenses[lens]))
        {
            lit[lens] = true;
            _rays.push_back({ from, creature->GetPosition() });
            from = creature->GetPosition();

            std::size_t next = MaxLenses;
            Unit* aim = Aim(creature, lens, next);
            if (aim)
            {
                _rays.push_back({ from, aim->GetPosition() });
                if (aim == me)
                {
                    Reflect(creature);
                    return;
                }
            }

            Shine(creature, lens, aim);
            if (next == MaxLenses || lit[next])
                break;

            if (aim)
                _rays.pop_back();
            lens = next;
        }

        for (std::size_t dark = 0; dark < Plan().count; ++dark)
            if (!lit[dark])
                if (Creature* creature = ObjectAccessor::GetCreature(*me, _lenses[dark]))
                    Shine(creature, dark, nullptr);
    }

    // What the lens shines on: the next lens, the boss or a wall.
    Unit* Aim(Creature* creature, std::size_t lens, std::size_t& next)
    {
        Position const place = creature->GetPosition();
        Unit* aim = nullptr;
        if (OffLine(place, _facing[lens], me) <= LensAim)
            aim = me;
        for (std::size_t other = 0; other < Plan().count; ++other)
        {
            Creature* target = other != lens ? ObjectAccessor::GetCreature(*me, _lenses[other]) : nullptr;
            if (!target || OffLine(place, _facing[lens], target) > LensAim)
                continue;

            if (!aim || place.GetExactDist2d(target) < place.GetExactDist2d(aim))
            {
                aim = target;
                next = other;
            }
        }

        if (aim)
            return aim;

        std::list<Creature*> walls;
        creature->GetCreatureListWithEntryInGrid(walls, NPC_BEAM_WALL, 120.0f);
        float best = WallAim;
        for (Creature* wall : walls)
            if (float const off = OffLine(place, _facing[lens], wall); off < best)
            {
                best = off;
                aim = wall;
            }

        return aim;
    }

    void Shine(Creature* creature, std::size_t lens, Unit* aim)
    {
        ObjectGuid const guid = aim ? aim->GetGUID() : ObjectGuid::Empty;
        if (_aims[lens] == guid)
            return;

        _aims[lens] = guid;
        creature->InterruptNonMeleeSpells(false);
        if (aim)
            creature->CastSpell(aim, SPELL_LENS_BEAM, true);
    }

    void BurnInBeam()
    {
        for (Player* player : LivingPlayersNear(me, 80.0f))
        {
            bool const hit = std::any_of(_rays.begin(), _rays.end(), [player](Ray const& ray)
            {
                float const x = ray.to.GetPositionX() - ray.from.GetPositionX();
                float const y = ray.to.GetPositionY() - ray.from.GetPositionY();
                float const length = std::sqrt(x * x + y * y);
                if (length < 1.0f)
                    return false;

                float const px = player->GetPositionX() - ray.from.GetPositionX();
                float const py = player->GetPositionY() - ray.from.GetPositionY();
                float const along = (px * x + py * y) / length;
                return along > 0.0f && along < length && std::fabs(py * x - px * y) / length <= BeamHalfWidth;
            });

            if (hit && (_beamHits[player->GetGUID()]++ < MaxBeamHitsOfBots || !IsBot(player)))
                me->CastSpell(player, SPELL_BEAM_HIT, true);
        }
    }

    void Reflect(Creature* lens)
    {
        if (_phase != PHASE_LENSES)
            return;

        _phase = PHASE_FIGHT;
        if (lens)
        {
            lens->InterruptNonMeleeSpells(false);
            lens->CastSpell(me, SPELL_BEAMED, true);
        }

        Talk(SAY_REFLECTED);
        me->InterruptNonMeleeSpells(false);
        me->RemoveAurasDueToSpell(SPELL_FOCUSING);
        me->RemoveAurasDueToSpell(SPELL_RADIATION_LEVEL);
        me->SetControlled(false, UNIT_STATE_ROOT);
        me->SetReactState(REACT_AGGRESSIVE);
        _rays.clear();
        for (Creature* summon : SummonsOf(me, summons, NPC_LENS))
        {
            summon->RemoveNpcFlag(UNIT_NPC_FLAG_GOSSIP);
            summon->DespawnOrUnsummon(2s);
        }

        ScheduleTasks();
        FocusIn(30s);
    }

    void ClearTraces()
    {
        me->RemoveAurasDueToSpell(SPELL_FOCUSING);
        me->RemoveAurasDueToSpell(SPELL_RADIATION_LEVEL);
        me->RemoveAurasDueToSpell(SPELL_BEAMED);
        me->RemoveDynObject(SPELL_LINGERING_GAZE_AREA);
        RemoveAurasFromPlayers(instance, { SPELL_LINGERING_GAZE_AREA, SPELL_BEAM_HIT });
    }

    TaskScheduler _beside;                          // runs beside his casts
    GlazerPhases _phase = PHASE_FIGHT;
    std::size_t _plan = 0;
    uint32 _quiet = 0;                              // steps since the last click
    ObjectGuid _sweeper;
    std::array<ObjectGuid, MaxLenses> _lenses;
    std::array<ObjectGuid, MaxLenses> _aims;        // what each of them shines on
    std::array<float, MaxLenses> _facing = { };
    std::vector<Ray> _rays;
    std::map<ObjectGuid, uint8> _beamHits;
};

struct npc_votw_lens : public ScriptedAI
{
    npc_votw_lens(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void IsSummonedBy(WorldObject* summoner) override
    {
        _summoner = summoner->GetGUID();
        SetTile(true);
        DoCastSelf(SPELL_LENS_RISES, true);
    }

    void SetGUID(ObjectGuid const& /*guid*/, int32 id) override
    {
        if (id != ACTION_CLICKED)
            return;

        if (Creature* glazer = ObjectAccessor::GetCreature(*me, _summoner))
            if (glazer->IsAIEnabled)
                glazer->AI()->SetGUID(me->GetGUID(), ACTION_CLICKED);
    }

    void OnDespawn() override
    {
        SetTile(false);
    }

    void AttackStart(Unit* /*target*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }
    void UpdateAI(uint32 /*diff*/) override { }

private:
    // It stands on a tile of the floor that opens for it.
    void SetTile(bool open)
    {
        GameObject* tile = me->FindNearestGameObjectOfType(GAMEOBJECT_TYPE_DOOR, 3.0f);
        InstanceScript* instance = me->GetInstanceScript();
        if (tile && instance && tile->GetDisplayId() == DISPLAY_FLOOR_TILE)
            instance->HandleGameObject(ObjectGuid::Empty, open, tile);
    }

    ObjectGuid _summoner;
};

// What the beam follows on its first way
struct npc_votw_glazer_beam : public ScriptedAI
{
    npc_votw_glazer_beam(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void IsSummonedBy(WorldObject* summoner) override
    {
        _summoner = summoner->GetGUID();
    }

    void MovementInform(uint32 type, uint32 /*id*/) override
    {
        if (type == POINT_MOTION_TYPE)
            SendAction(ObjectAccessor::GetCreature(*me, _summoner), boss_glazer_dc::ACTION_SWEPT);
    }

    void AttackStart(Unit* /*target*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }
    void UpdateAI(uint32 /*diff*/) override { }

private:
    ObjectGuid _summoner;
};

struct npc_votw_pulse : public FlyingAreaAI
{
    npc_votw_pulse(Creature* creature) : FlyingAreaAI(creature, PulseRadius, PulseSpeed) { }

    void SetData(uint32 type, uint32 thousandths) override
    {
        if (type != DATA_FLIGHT_ANGLE)
            return;

        DoCastSelf(SPELL_PULSE_AREA, true);
        FlyToEdge(thousandths / 1000.0f);
    }

    void OnEnter(Player* player) override
    {
        if (_gone)
            return;

        _gone = true;
        if (InstanceScript* instance = me->GetInstanceScript())
            if (Creature* glazer = instance->GetCreature(DATA_GLAZER))
                glazer->CastSpell(player, SPELL_PULSE_HIT, true);
        me->DespawnOrUnsummon(100ms);
    }

    void OnArrived() override
    {
        if (_gone || _range <= 0.0f)
        {
            me->DespawnOrUnsummon();
            return;
        }

        // Back from the edge, as a ball would, with a little chance in it.
        float const outward = GlazerCenter.GetAngle(&Place());
        FlyToEdge(2.0f * outward + float(M_PI) - _angle + frand(-0.2f, 0.2f));
    }

private:
    void FlyToEdge(float angle)
    {
        _angle = angle;
        float const x = Place().GetPositionX() - GlazerCenter.GetPositionX();
        float const y = Place().GetPositionY() - GlazerCenter.GetPositionY();
        float const along = x * std::cos(angle) + y * std::sin(angle);
        float const inside = along * along + PlatformRadius * PlatformRadius - x * x - y * y;
        float distance = inside > 0.0f ? std::sqrt(inside) - along : 0.0f;
        distance = std::clamp(distance, 1.0f, std::max(_range, 1.0f));
        _range -= distance;
        Fly(Ahead(distance, angle));
    }

    float _angle = 0.0f;
    float _range = PulseRange;
    bool _gone = false;
};

// 195032 - Radiation: one hundredth more for each time it has struck
class spell_votw_radiation : public SpellScript
{
    PrepareSpellScript(spell_votw_radiation);

    void HandleHit()
    {
        if (Unit* caster = GetCaster())
            SetHitDamage(GetHitDamage() + CalculatePct(GetHitDamage(), caster->GetAuraCount(SPELL_RADIATION_LEVEL)));
    }

    void Register() override
    {
        OnHit += SpellHitFn(spell_votw_radiation::HandleHit);
    }
};

void AddSC_boss_glazer_dc()
{
    RegisterVOTWCreatureAI(boss_glazer_dc);
    new npc_votw_clickable<npc_votw_lens>("npc_votw_lens");
    RegisterVOTWCreatureAI(npc_votw_glazer_beam);
    RegisterVOTWCreatureAI(npc_votw_pulse);
    RegisterSpellScript(spell_votw_radiation);
}
