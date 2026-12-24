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
 * Eye of Azshara: the ritual and the Wrath of Azshara (map 1456).
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/EyeofAzshara/boss_wrath_of_azshara.cpp), timers from
 * ArgusCore 7.3.5 (src/server/scripts/BrokenIsles/EyeOfAzshara/boss_wrath_of_azshara.cpp). Both are GPL-2.0-or-later.
 *
 *   boss_wrath_of_azshara_dc           creature 96028
 *   npc_eoa_ritual_naga                creature 98173, 100248, 100249, 100250
 *   npc_eoa_mystic_tornado             creature 97673
 *   npc_eoa_arcane_bomb                creature 97691
 *   npc_eoa_tidal_wave                 creature 97739
 *   spell_eoa_crushing_depths          spell 197365
 *
 * DC deltas vs LegionCore:
 *   * Each naga of the ritual takes a fifth of her health with it. So the fight itself goes from 20 % to nothing; after
 *     a wipe she has 20 % again, and the nagas stay dead with the instance.
 *   * The storm of the fight belongs to her: a tidal wave every 20 seconds and a lightning strike every 7, after Cry of
 *     Wrath every 6 and 2. The waves come from the sea and roll through the arena. No wind pushes the players: that
 *     does not exist in 3.3.5.
 *   * Surging Waters: whoever stands in the pool round her is washed out onto the sand.
 *   * The Arcane Bomb hangs over the marked player without a vehicle. Taking the mark off makes it stop where it is.
 *   * A tornado lives 25 seconds and throws each player once.
 *   * Crushing Depths on a bot counts as shared by two, because bots do not run together for it.
 *
 * What a bot has to do: kill the four nagas, then stand on the sand in her reach; take the Arcane Bomb's mark off;
 * leave tornados and waves.
 */

#include "MoveSpline.h"
#include "MoveSplineInit.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "eye_of_azshara_dc.h"
#include <optional>

using namespace EyeOfAzshara;
using namespace DCLegionFight;

namespace
{
enum WrathTexts
{
    SAY_TIDES_RISE                  = 1,
    SAY_AGGRO                       = 2,
    SAY_DELUGE                      = 3,
    EMOTE_ARCANE_BOMB               = 4,
    SAY_ARCANE_BOMB                 = 5,
    EMOTE_CRY_OF_WRATH              = 6,
    SAY_CRY_OF_WRATH                = 7,
    EMOTE_RAGING_STORMS             = 8,
    SAY_DEATH                       = 9,

    // the nagas
    SAY_NAGA_DEATH                  = 0
};

enum WrathSpells
{
    SPELL_SURGING_WATERS            = 192632,
    SPELL_HEAVING_SANDS             = 197164,
    SPELL_MYSTIC_TORNADO            = 192680,
    SPELL_MYSTIC_TORNADO_AREA       = 192673,
    SPELL_MYSTIC_TORNADO_HIT        = 192675,
    SPELL_MASSIVE_DELUGE            = 192617,
    SPELL_MASSIVE_DELUGE_HIT        = 192619,
    SPELL_ARCANE_BOMB               = 192706,
    SPELL_ARCANE_BOMB_BLAST         = 192708,
    SPELL_CRUSHING_DEPTHS           = 197365,
    SPELL_RAGING_STORMS             = 192696,
    SPELL_CRY_OF_WRATH              = 192985,
    SPELL_TIDAL_WAVE_AREA           = 192753,
    SPELL_TIDAL_WAVE_HIT            = 192801,
    SPELL_LIGHTNING_STRIKES         = 192796,
    SPELL_LIGHTNING_STRIKE_HIT      = 192794,
    SPELL_MAGIC_RESONANCE           = 196665,
    SPELL_FROST_RESONANCE           = 196666,

    // the nagas
    SPELL_TEMPEST_ATTUNEMENT        = 193491,
    SPELL_STORM_CONDUIT             = 193196,
    SPELL_LIGHTNING_BLAST           = 196516,
    SPELL_STORM                     = 196870,
    SPELL_AQUA_SPOUT                = 196027,
    SPELL_AQUA_SPOUT_HIT            = 195217,
    SPELL_POLYMORPH_FISH            = 197105,
    SPELL_MAGIC_BINDING             = 196515
};

uint32 const NagasOfTheRitual = 4;
uint32 const HealthPerNaga = 20;
float const PoolRadius = 17.0f;                     // the sand begins there
float const PullRadius = 55.0f;
float const TornadoRadius = 3.0f;
float const WaveStart = 65.0f;
float const WaveSpeed = 10.0f;
float const WaveHalfWidth = 6.0f;
float const WaveHalfDepth = 3.0f;
float const LightningSpread = 6.0f;
float const BombHeight = 3.0f;
float const BombSpeed = 6.0f;
int32 const SecondsWithoutReach = 3;

// The bomb goes on falling when the one who made it dies, but not when the fight is lost.
void DropBomb(Creature* caster, Unit* target)
{
    Position place = target->GetPosition();
    place.m_positionZ += BombHeight;
    if (Creature* bomb = caster->SummonCreature(NPC_ARCANE_BOMB, place, TEMPSUMMON_TIMED_DESPAWN, 20000))
        if (bomb->IsAIEnabled)
            bomb->AI()->SetGUID(target->GetGUID());
}
}

struct boss_wrath_of_azshara_dc : public EOABossAI
{
    boss_wrath_of_azshara_dc(Creature* creature) : EOABossAI(creature, DATA_WRATH_OF_AZSHARA)
    {
        me->SetCombatMovement(false);
        _idle.Schedule(1s, [this](TaskContext context)
        {
            TakePlace();
            context.Repeat(2s);
        });
    }

    void Reset() override
    {
        EOABossAI::Reset();
        _outOfReach = 0;
        _raging = false;
        TakePlace();
        RemoveAurasFromPlayers(instance, { SPELL_ARCANE_BOMB, SPELL_RAGING_STORMS, SPELL_MAGIC_RESONANCE,
            SPELL_FROST_RESONANCE });
    }

    void JustReachedHome() override
    {
        BossAI::JustReachedHome();
        TakePlace();
    }

    void DoAction(int32 action) override
    {
        TakePlace();
        if (action == ACTION_NAGA_DIED && instance->GetData(DATA_NAGAS_DEAD) == NagasOfTheRitual)
            Talk(SAY_TIDES_RISE);
    }

    // Her reach is more than fifty yards. She waits until somebody has come down to the sand.
    void MoveInLineOfSight(Unit* who) override
    {
        if (who->GetExactDist2d(me) <= PullRadius)
            BossAI::MoveInLineOfSight(who);
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        Talk(SAY_AGGRO);
        DoCastSelf(SPELL_HEAVING_SANDS, true);
    }

    void ScheduleTasks() override
    {
        ScheduleTimedEvent(7s, [this] { DoCastSelf(SPELL_MYSTIC_TORNADO); }, 25s);
        ScheduleTimedEvent(11s, [this]
        {
            Unit* victim = me->GetVictim();
            if (!victim)
                return;

            _deluge = victim->GetPosition();
            FaceNow(me, victim);
            Talk(SAY_DELUGE);
            DoCastSelf(SPELL_MASSIVE_DELUGE);
        }, 38s);
        ScheduleTimedEvent(17s, [this]
        {
            if (Unit* target = AnybodyButTheTank(150.0f))
            {
                Talk(EMOTE_ARCANE_BOMB, target);
                Talk(SAY_ARCANE_BOMB);
                DoCast(target, SPELL_ARCANE_BOMB);
            }
        }, 25s);
        if (IsHeroic())
            ScheduleTimedEvent(21s, [this] { DoCastRandomTarget(SPELL_CRUSHING_DEPTHS, 0, 150.0f, true); }, 40s);

        ScheduleHealthCheckEvent(10, [this]
        {
            beside.Schedule(1ms, [this](TaskContext context)
            {
                // Again if something breaks the cast off: the last part of the storm always comes.
                if (_raging)
                    return;

                if (!me->FindCurrentSpellBySpellId(SPELL_CRY_OF_WRATH) && !me->HasUnitState(UNIT_STATE_CASTING) &&
                    DoCastSelf(SPELL_CRY_OF_WRATH) == SPELL_CAST_OK)
                {
                    Talk(EMOTE_CRY_OF_WRATH);
                    Talk(SAY_CRY_OF_WRATH);
                }

                context.Repeat(500ms);
            });
        });

        // After Cry of Wrath both come faster: Rage() has clocks of its own.
        beside.Schedule(8s, [this](TaskContext context)
        {
            if (_raging)
                return;

            SendTidalWave();
            context.Repeat(20s);
        });
        beside.Schedule(5s, [this](TaskContext context)
        {
            if (_raging)
                return;

            StrikeWithLightning();
            context.Repeat(7s);
        });
        beside.Schedule(1s, [this](TaskContext context)
        {
            WashOutOfPool();
            LookForReach();
            context.Repeat(1s);
        });
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        BossAI::OnSpellCast(spell);
        switch (spell->Id)
        {
            case SPELL_MASSIVE_DELUGE:
                me->CastSpell(_deluge.GetPositionX(), _deluge.GetPositionY(), _deluge.GetPositionZ(),
                    SPELL_MASSIVE_DELUGE_HIT, true);
                break;
            case SPELL_CRY_OF_WRATH:
                Rage();
                break;
            default:
                break;
        }
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spell) override
    {
        if (!target->IsPlayer())
            return;

        switch (spell->Id)
        {
            case SPELL_MYSTIC_TORNADO:
                me->SummonCreature(NPC_MYSTIC_TORNADO, OnGround(target, target->GetPosition(), frand(6.0f, 10.0f),
                    frand(0.0f, 2.0f * float(M_PI))), TEMPSUMMON_TIMED_DESPAWN, 25000);
                break;
            case SPELL_ARCANE_BOMB:
                DropBomb(me, target);
                break;
            case SPELL_MASSIVE_DELUGE_HIT:
            case SPELL_RAGING_STORMS:
            case SPELL_TIDAL_WAVE_HIT:
                if (IsHeroic())
                    me->CastSpell(target, SPELL_FROST_RESONANCE, true);
                break;
            case SPELL_MYSTIC_TORNADO_HIT:
            case SPELL_LIGHTNING_STRIKE_HIT:
                if (IsHeroic())
                    me->CastSpell(target, SPELL_MAGIC_RESONANCE, true);
                break;
            default:
                break;
        }
    }

    void JustDied(Unit* killer) override
    {
        EOABossAI::JustDied(killer);
        RemoveAurasFromPlayers(instance, { SPELL_ARCANE_BOMB, SPELL_RAGING_STORMS, SPELL_MAGIC_RESONANCE,
            SPELL_FROST_RESONANCE });
        Talk(SAY_DEATH);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!me->IsEngaged() && me->IsAlive())
            _idle.Update(diff);

        EOABossAI::UpdateAI(diff);
    }

private:
    // Where the ritual stands decides whether she is seen, whether she can be fought and how much health she has left.
    void TakePlace()
    {
        if (!instance || !me->IsAlive() || me->IsEngaged())
            return;

        bool const awake = instance->GetData(DATA_STORM_AWAKE) != 0;
        uint32 const nagas = instance->GetData(DATA_NAGAS_DEAD);
        bool const ready = awake && nagas >= NagasOfTheRitual;
        if (me->IsVisible() != awake)
            me->SetVisible(awake);

        me->SetRegeneratingHealth(false);
        uint32 const health = me->CountPctFromMaxHealth(100 - HealthPerNaga * std::min(nagas, NagasOfTheRitual));
        if (me->GetHealth() != health)
        {
            me->SetHealth(health);
            me->ResetPlayerDamageReq();
        }

        if (ready && !me->HasAura(SPELL_SURGING_WATERS))
            DoCastSelf(SPELL_SURGING_WATERS, true);

        if (_ready == ready)
            return;

        _ready = ready;
        SetOutOfReach(me, !ready);
        if (ready)
            me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        else
            me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
    }

    void Rage()
    {
        if (_raging)
            return;

        _raging = true;
        beside.Schedule(1s, [this](TaskContext context)
        {
            SendTidalWave();
            context.Repeat(6s);
        });
        beside.Schedule(500ms, [this](TaskContext context)
        {
            StrikeWithLightning();
            context.Repeat(2s);
        });
    }

    void WashOutOfPool()
    {
        for (Player* player : LivingPlayersNear(me, 40.0f))
            if (player->GetExactDist2d(me) < PoolRadius)
                player->KnockbackFrom(me->GetPositionX(), me->GetPositionY(), 16.0f, 8.0f);
    }

    void LookForReach()
    {
        for (Player* player : LivingPlayersNear(me, 100.0f))
            if (me->IsInCombatWith(player) && me->IsWithinMeleeRange(player))
            {
                _outOfReach = 0;
                return;
            }

        if (++_outOfReach < SecondsWithoutReach || me->HasUnitState(UNIT_STATE_CASTING))
            return;

        _outOfReach = 0;
        Talk(EMOTE_RAGING_STORMS);
        DoCastSelf(SPELL_RAGING_STORMS);
    }

    // From the sea through the arena and out on the other side, past her pool.
    void SendTidalWave()
    {
        float const angle = frand(0.0f, 2.0f * float(M_PI));
        float const aside = frand(18.0f, 40.0f) * (roll_chance_i(50) ? 1.0f : -1.0f);
        Position const from = { WrathCenter.GetPositionX() - WaveStart * std::cos(angle) - aside * std::sin(angle),
            WrathCenter.GetPositionY() - WaveStart * std::sin(angle) + aside * std::cos(angle), 1.5f, angle };
        me->SummonCreature(NPC_TIDAL_WAVE, from, TEMPSUMMON_TIMED_DESPAWN,
            uint32(2.0f * WaveStart / WaveSpeed * IN_MILLISECONDS));
    }

    void StrikeWithLightning()
    {
        Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 150.0f, true);
        if (!target)
            return;

        Position const place = OnGround(target, target->GetPosition(), frand(0.0f, LightningSpread),
            frand(0.0f, 2.0f * float(M_PI)));
        me->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), SPELL_LIGHTNING_STRIKES, true);
    }

    TaskScheduler _idle;                            // runs without a fight
    Position _deluge;
    int32 _outOfReach = 0;
    bool _raging = false;
    std::optional<bool> _ready;
};

// 98173 Mystic Ssa'veh, 100248 Ritualist Lesha, 100249 Channeler Varisz, 100250 Binder Ashioi
struct npc_eoa_ritual_naga : public ScriptedAI
{
    npc_eoa_ritual_naga(Creature* creature) : ScriptedAI(creature)
    {
        scheduler.SetValidator([this] { return !me->HasUnitState(UNIT_STATE_CASTING); });
        _idle.Schedule(1s, [this](TaskContext context)
        {
            Channel();
            context.Repeat(3s);
        });
    }

    void Reset() override
    {
        scheduler.CancelAll();
        _summons.DespawnAll();
        SetOutOfReach(me, !IsStormAwake());
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_STORM_AWAKES)
            return;

        me->RemoveAurasDueToSpell(SPELL_TEMPEST_ATTUNEMENT);
        me->InterruptNonMeleeSpells(false);
        SetOutOfReach(me, false);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        me->InterruptNonMeleeSpells(false);
        ScheduleTimedEvent(1s, [this] { DoCastRandomTarget(SPELL_LIGHTNING_BLAST, 0, 40.0f, true); }, 5s);
        ScheduleTimedEvent(5s, [this]
        {
            switch (me->GetEntry())
            {
                case NPC_MYSTIC_SSAVEH:
                    DoCastSelf(SPELL_STORM);
                    break;
                case NPC_RITUALIST_LESHA:
                    DoCastSelf(SPELL_AQUA_SPOUT);
                    break;
                case NPC_CHANNELER_VARISZ:
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 50.0f, true, false))
                        DoCast(target, SPELL_POLYMORPH_FISH);
                    break;
                default:
                    DoCastSelf(SPELL_MAGIC_BINDING);
                    break;
            }
        }, 18s);
        if (me->GetEntry() != NPC_MYSTIC_SSAVEH)
            ScheduleTimedEvent(10s, [this] { DoCastRandomTarget(SPELL_ARCANE_BOMB, 0, 100.0f, true); }, 18s);
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spell) override
    {
        if (!target->IsPlayer())
            return;

        if (spell->Id == SPELL_ARCANE_BOMB)
            DropBomb(me, target);
        else if (spell->Id == SPELL_AQUA_SPOUT)
            me->CastSpell(target->GetPositionX(), target->GetPositionY(), target->GetPositionZ(), SPELL_AQUA_SPOUT_HIT,
                true);
    }

    void JustSummoned(Creature* summon) override
    {
        _summons.Summon(summon);
    }

    void SummonedCreatureDespawn(Creature* summon) override
    {
        _summons.Despawn(summon);
    }

    void JustDied(Unit* /*killer*/) override
    {
        Talk(SAY_NAGA_DEATH);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
        {
            if (me->IsAlive() && !me->IsInEvadeMode())
                _idle.Update(diff);
            return;
        }

        scheduler.Update(diff);
        DoMeleeAttackIfReady();
    }

private:
    bool IsStormAwake() const
    {
        InstanceScript* instance = me->GetInstanceScript();
        return instance && instance->GetData(DATA_STORM_AWAKE);
    }

    // First they weave the storm round themselves, then they feed it to her.
    void Channel()
    {
        if (!IsStormAwake())
        {
            if (!me->HasAura(SPELL_TEMPEST_ATTUNEMENT))
                DoCastSelf(SPELL_TEMPEST_ATTUNEMENT, true);
            return;
        }

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        InstanceScript* instance = me->GetInstanceScript();
        if (Creature* wrath = instance->GetCreature(DATA_WRATH_OF_AZSHARA))
            DoCast(wrath, SPELL_STORM_CONDUIT);
    }

    TaskScheduler _idle;                            // runs without a fight
    SummonList _summons { me };
};

// 97673 - Mystic Tornado
struct npc_eoa_mystic_tornado : public AreaHelperAI
{
    npc_eoa_mystic_tornado(Creature* creature) : AreaHelperAI(creature, TornadoRadius) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        _home = me->GetPosition();
        DoCastSelf(SPELL_MYSTIC_TORNADO_AREA, true);
        scheduler.Schedule(2s, [this](TaskContext context)
        {
            Position const place = OnGround(me, _home, frand(3.0f, 15.0f), frand(0.0f, 2.0f * float(M_PI)));
            if (place.GetExactDist2d(&WrathCenter) > PoolRadius + TornadoRadius)
                me->GetMotionMaster()->MovePoint(1, place, FORCED_MOVEMENT_RUN, 3.0f);

            context.Repeat(5s);
        });
    }

    void OnEnter(Player* player) override
    {
        InstanceScript* instance = me->GetInstanceScript();
        Creature* wrath = instance ? instance->GetCreature(DATA_WRATH_OF_AZSHARA) : nullptr;
        if (wrath && wrath->IsAlive() && _thrown.insert(player->GetGUID()).second)
            wrath->CastSpell(player, SPELL_MYSTIC_TORNADO_HIT, true);
    }

private:
    Position _home;
    std::set<ObjectGuid> _thrown;
};

// 97691 - Arcane Bomb: falls for fifteen seconds and stays over the marked player as long as the mark is there.
struct npc_eoa_arcane_bomb : public AreaHelperAI
{
    npc_eoa_arcane_bomb(Creature* creature) : AreaHelperAI(creature, 0.0f, 1h) { }

    void SetGUID(ObjectGuid const& guid, int32 /*id*/) override
    {
        _marked = guid;
        me->SetDisableGravity(true);
        me->CastSpell(me, SPELL_ARCANE_BOMB_BLAST, false);
        scheduler.Schedule(1s, [this](TaskContext context)
        {
            Player* player = ObjectAccessor::GetPlayer(*me, _marked);
            if (!player || !player->IsAlive() || !player->HasAura(SPELL_ARCANE_BOMB))
            {
                if (!me->movespline->Finalized())
                    me->StopMoving();
                return;
            }

            // A spline of its own: the motion master stops whoever is casting.
            Position place = player->GetPosition();
            place.m_positionZ += BombHeight;
            if (me->GetExactDist(&place) > 1.0f)
            {
                Movement::MoveSplineInit init(me);
                init.MoveTo(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), false);
                init.SetVelocity(BombSpeed);
                init.Launch();
            }

            context.Repeat(500ms);
        });
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        if (spell->Id == SPELL_ARCANE_BOMB_BLAST)
        {
            scheduler.CancelAll();
            me->DespawnOrUnsummon(1500ms);
        }
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spell) override
    {
        if (spell->Id == SPELL_ARCANE_BOMB_BLAST && target->IsPlayer() && IsHeroic())
            me->CastSpell(target, SPELL_MAGIC_RESONANCE, true);
    }

private:
    ObjectGuid _marked;
};

// 97739 - Tidal Wave: a wall of water that rolls straight on and strikes everybody in its way once.
struct npc_eoa_tidal_wave : public AreaHelperAI
{
    npc_eoa_tidal_wave(Creature* creature) : AreaHelperAI(creature, WaveHalfWidth, 200ms) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        me->SetDisableGravity(true);
        DoCastSelf(SPELL_TIDAL_WAVE_AREA, true);
        float const angle = me->GetOrientation();
        FlyTo({ me->GetPositionX() + 2.0f * WaveStart * std::cos(angle), me->GetPositionY() +
            2.0f * WaveStart * std::sin(angle), me->GetPositionZ(), angle }, WaveSpeed);
    }

    // A strip across its way, not a circle.
    bool IsInside(Player const* player) const override
    {
        float const x = player->GetPositionX() - me->GetPositionX();
        float const y = player->GetPositionY() - me->GetPositionY();
        float const cosine = std::cos(me->GetOrientation());
        float const sine = std::sin(me->GetOrientation());
        return std::fabs(x * cosine + y * sine) <= WaveHalfDepth && std::fabs(y * cosine - x * sine) <= GetRadius()
            && std::fabs(player->GetPositionZ() - me->GetPositionZ()) < 6.0f;
    }

    void OnEnter(Player* player) override
    {
        InstanceScript* instance = me->GetInstanceScript();
        Creature* wrath = instance ? instance->GetCreature(DATA_WRATH_OF_AZSHARA) : nullptr;
        if (wrath && wrath->IsAlive() && _struck.insert(player->GetGUID()).second)
            wrath->CastSpell(player, SPELL_TIDAL_WAVE_HIT, true);
    }

private:
    std::set<ObjectGuid> _struck;
};

// 197365 - Crushing Depths: 60 % of the health of each, divided by how many stand together.
class spell_eoa_crushing_depths : public SpellScript
{
    PrepareSpellScript(spell_eoa_crushing_depths);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject* target) { return !target->IsPlayer(); });
        _together = uint32(targets.size());
    }

    void HandleHit()
    {
        Player const* player = GetHitUnit() ? GetHitUnit()->ToPlayer() : nullptr;
        if (!player)
            return;

        uint32 const together = std::max<uint32>(_together, IsBot(player) ? 2 : 1);
        SetHitDamage(int32(player->CountPctFromMaxHealth(60) / together));
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_eoa_crushing_depths::FilterTargets, EFFECT_0,
            TARGET_UNIT_DEST_AREA_ENEMY);
        OnHit += SpellHitFn(spell_eoa_crushing_depths::HandleHit);
    }

    uint32 _together = 1;
};

void AddSC_boss_wrath_of_azshara_dc()
{
    RegisterEOACreatureAI(boss_wrath_of_azshara_dc);
    RegisterEOACreatureAI(npc_eoa_ritual_naga);
    RegisterEOACreatureAI(npc_eoa_mystic_tornado);
    RegisterEOACreatureAI(npc_eoa_arcane_bomb);
    RegisterEOACreatureAI(npc_eoa_tidal_wave);
    RegisterSpellScript(spell_eoa_crushing_depths);
}
