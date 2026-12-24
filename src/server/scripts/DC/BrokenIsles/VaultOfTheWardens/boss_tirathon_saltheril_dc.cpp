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
 * Vault of the Wardens: Tirathon Saltheril (map 1493).
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/VaultoftheWardens/boss_tirathon_saltheril.cpp).
 * LegionCore is GPL-2.0-or-later.
 *
 *   boss_tirathon_saltheril_dc         creature 95885
 *   npc_votw_drelanim                  creature 99013
 *   spell_votw_darkstrikes             spell 191941
 *   spell_votw_darkstrike              spell 191948
 *
 * DC deltas vs LegionCore:
 *   * He cannot be fought while he hangs on his ledge. The talk and the leap begin when somebody is within 118 yards.
 *   * Swoop is a leap of the script: a strip ahead of him takes the blow, then he lands and casts Furious Blast.
 *   * Furious Blast can be interrupted unless Dark Energies shields him. Both flames burn for one minute, not two.
 *   * Hatred: the script looks who stands in the beam or at its end, once a second. Nobody takes more than four hits of
 *     one beam, because bots do not walk out of it.
 *   * Every ability comes earlier than in the live game: with five bots the fight lasts about forty seconds.
 *   * "Active mitigation" does not exist here: every Darkstrike that hits feeds the shield.
 *
 * What a bot has to do: step out of the flames, interrupt Furious Blast when the shield is down.
 */

#include "GameTime.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "vault_of_the_wardens_dc.h"
#include <map>

using namespace VaultOfTheWardens;
using namespace DCLegionFight;

namespace
{
enum TirathonTexts
{
    SAY_AGGRO                       = 0,
    SAY_DARKSTRIKES                 = 1,
    EMOTE_FURIOUS_BLAST             = 2,
    SAY_METAMORPHOSIS               = 3,
    SAY_EVADE                       = 4,
    SAY_DEATH                       = 5,
    // 6 to 9 are in the header: Glayvianna's fight is heard in his hall, too

    // Drelanim
    SAY_DRELANIM_THANKS             = 0,
    SAY_DRELANIM_WARNING            = 1
};

enum TirathonSpells
{
    SPELL_DARKSTRIKES               = 191941,
    SPELL_DARKSTRIKE                = 191948,
    SPELL_DARK_ENERGIES             = 191999,
    SPELL_SWOOP                     = 191766,
    SPELL_SWOOP_HIT                 = 191767,
    SPELL_FURIOUS_BLAST             = 191823,
    SPELL_FEL_MORTAR                = 202913,
    SPELL_FEL_MORTAR_MISSILE        = 202920,
    SPELL_FURIOUS_FLAMES            = 202919,

    // Below half: one of the two
    SPELL_METAMORPHOSIS_HAVOC       = 192504,
    SPELL_IMMOLATION_AURA           = 192502,
    SPELL_METAMORPHOSIS_VENGEANCE   = 202740,

    // Havoc
    SPELL_HATRED                    = 190830,
    SPELL_HATRED_MARK               = 190833,
    SPELL_HATRED_END                = 190836,
    SPELL_HATRED_BEAM               = 202862,

    // Drelanim
    SPELL_KNEEL                     = 194836
};

enum TirathonPoints
{
    POINT_LANDED                    = 1,
    POINT_SWOOP                     = 2
};

Position const Landing = { 4312.0f,  -451.4f,  259.8f,  3.14f };
Position const Refuge  = { 4244.69f, -428.03f, 259.35f, 5.8f  };

float const IntroRange = 118.0f;
uint8 const MaxBeamHits = 4;
}

struct boss_tirathon_saltheril_dc : public BossAI
{
    boss_tirathon_saltheril_dc(Creature* creature) : BossAI(creature, DATA_TIRATHON)
    {
        me->SetDisableGravity(true);
        _intro.Schedule(1s, [this](TaskContext context)
        {
            if (LivingPlayersNear(me, IntroRange).empty())
            {
                context.Repeat(1s);
                return;
            }

            Talk(SAY_TIRATHON_MY_PEOPLE);
            _intro.Schedule(5s, [this](TaskContext /*context*/) { Talk(SAY_TIRATHON_MENTOR); });
            _intro.Schedule(6s, [this](TaskContext /*context*/) { LeapDown(); });
        });
    }

    void Reset() override
    {
        _Reset();
        _beside.CancelAll();
        _havoc = roll_chance_i(50);
        _vengeance = false;
        _swooping = false;
        me->SetControlled(false, UNIT_STATE_ROOT);
        ClearTraces();
        if (!_down)
            SetOutOfReach(me, true);
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        Talk(SAY_AGGRO);
    }

    void ScheduleTasks() override
    {
        ScheduleTimedEvent(8s, [this]
        {
            Talk(SAY_DARKSTRIKES);
            DoCastSelf(SPELL_DARKSTRIKES);
        }, 32s);
        ScheduleTimedEvent(11s, [this] { DoCastAOE(SPELL_FEL_MORTAR); }, 15s);
        ScheduleTimedEvent(16s, [this] { Swoop(); }, 26s);
        ScheduleHealthCheckEvent(51, [this] { Metamorphose(); }, false);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != EFFECT_MOTION_TYPE)
            return;

        if (id == POINT_LANDED)
            Land();
        else if (id == POINT_SWOOP)
            Blast();
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spell) override
    {
        if (spell->Id != SPELL_FEL_MORTAR)
            return;

        Position const place = target->GetNearPosition(frand(0.0f, 5.0f), frand(0.0f, 2.0f * float(M_PI)));
        me->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), SPELL_FEL_MORTAR_MISSILE, true);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        if (me->IsEngaged())
            Talk(SAY_EVADE);
        BossAI::EnterEvadeMode(why);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        _beside.CancelAll();
        ClearTraces();
        Talk(SAY_DEATH);
        if (instance)
            SendAction(instance->GetCreature(DATA_DRELANIM), ACTION_DRELANIM_FREE);
    }

    void UpdateAI(uint32 diff) override
    {
        _intro.Update(diff);
        if (me->IsEngaged())
        {
            if (!CheckInRoom())
                return;

            _beside.Update(diff);
        }

        BossAI::UpdateAI(diff);
    }

private:
    // ---- the ledge -------------------------------------------------------------------------------------------------
    void LeapDown()
    {
        me->SetDisableGravity(false);
        me->GetMotionMaster()->MoveJump(Landing, 20.0f, 10.0f, POINT_LANDED);
        _intro.Schedule(3s, [this](TaskContext /*context*/) { Land(); });
        if (!instance)
            return;

        instance->SetData(DATA_POOL_IMAGES, 0);
        SendAction(instance->GetCreature(DATA_DRELANIM), ACTION_DRELANIM_ESCAPES);
    }

    void Land()
    {
        if (_down)
            return;

        _down = true;
        me->SetHomePosition(Landing);
        SetOutOfReach(me, false);
    }

    // ---- the fight -------------------------------------------------------------------------------------------------
    void Swoop()
    {
        if (_vengeance || me->HasUnitState(UNIT_STATE_ROOT))
            return;

        Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 45.0f, true);
        if (!target)
            return;

        FaceNow(me, target);
        float const distance = me->GetExactDist2d(target);
        DoCastSelf(SPELL_SWOOP, true);
        for (Player* player : PlayersAhead(me, distance, 3.0f))
            me->CastSpell(player, SPELL_SWOOP_HIT, true);

        _swooping = true;
        me->GetMotionMaster()->MoveJump(target->GetPosition(), 30.0f, 10.0f, POINT_SWOOP);
        _beside.Schedule(3s, [this](TaskContext /*context*/) { Blast(); });
    }

    void Blast()
    {
        if (!_swooping)
            return;

        _swooping = false;
        if (!me->IsAlive() || !me->IsEngaged())
            return;

        Talk(EMOTE_FURIOUS_BLAST);
        DoCastSelf(SPELL_FURIOUS_BLAST);
    }

    void Metamorphose()
    {
        Talk(SAY_METAMORPHOSIS);
        if (!_havoc)
        {
            _vengeance = true;
            DoCastSelf(SPELL_METAMORPHOSIS_VENGEANCE);
            return;
        }

        DoCastSelf(SPELL_METAMORPHOSIS_HAVOC);
        DoCastSelf(SPELL_IMMOLATION_AURA, true);
        ScheduleTimedEvent(6s, [this] { Hatred(); }, 28s);
    }

    // He looks at an invisible creature that wanders off; whoever stands between them or beside it burns.
    void Hatred()
    {
        Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 50.0f, true);
        if (!target || _swooping)
            return;

        Creature* mark = me->SummonCreature(NPC_TIRATHON_HATRED, target->GetPosition(), TEMPSUMMON_TIMED_DESPAWN,
            11000);
        if (!mark)
            return;

        ObjectGuid const guid = mark->GetGUID();
        _beamHits.clear();
        me->SetControlled(true, UNIT_STATE_ROOT);
        FaceNow(me, mark);
        me->CastSpell(mark, SPELL_HATRED_MARK, true);
        me->CastSpell(mark, SPELL_HATRED, false);
        _beside.Schedule(2s, [this, guid](TaskContext context)
        {
            Creature* mark = ObjectAccessor::GetCreature(*me, guid);
            if (!mark || context.GetRepeatCounter() > 7)
            {
                EndHatred();
                return;
            }

            if (!context.GetRepeatCounter())
                mark->GetMotionMaster()->MovePoint(1, mark->GetNearPosition(40.0f, frand(0.0f, 2.0f * float(M_PI))),
                    FORCED_MOVEMENT_RUN, 3.5f);
            me->SetFacingToObject(mark);
            BurnInBeam(mark);
            context.Repeat(1s);
        });
    }

    void BurnInBeam(Creature* mark)
    {
        float const angle = me->GetAngle(mark);
        float const length = me->GetExactDist2d(mark);
        for (Player* player : LivingPlayersNear(me, length + 6.0f))
        {
            uint32 spellId = 0;
            if (player->GetExactDist2d(mark) <= 5.0f)
                spellId = SPELL_HATRED_END;
            else
            {
                float const x = player->GetPositionX() - me->GetPositionX();
                float const y = player->GetPositionY() - me->GetPositionY();
                float const along = x * std::cos(angle) + y * std::sin(angle);
                if (along > 0.0f && along < length && std::fabs(y * std::cos(angle) - x * std::sin(angle)) <= 2.0f)
                    spellId = SPELL_HATRED_BEAM;
            }

            if (spellId && _beamHits[player->GetGUID()]++ < MaxBeamHits)
                me->CastSpell(player, spellId, true);
        }
    }

    void EndHatred()
    {
        me->InterruptNonMeleeSpells(false);
        me->SetControlled(false, UNIT_STATE_ROOT);
        summons.DespawnEntry(NPC_TIRATHON_HATRED);
    }

    void ClearTraces()
    {
        me->RemoveDynObject(SPELL_FURIOUS_BLAST);
        me->RemoveDynObject(SPELL_FURIOUS_FLAMES);
        RemoveAurasFromPlayers(instance, { SPELL_FURIOUS_BLAST, SPELL_FURIOUS_FLAMES });
    }

    TaskScheduler _intro;                           // runs without a fight
    TaskScheduler _beside;                          // runs beside his casts
    std::map<ObjectGuid, uint8> _beamHits;
    bool _down = false;
    bool _havoc = false;
    bool _vengeance = false;
    bool _swooping = false;
};

struct npc_votw_drelanim : public ScriptedAI
{
    npc_votw_drelanim(Creature* creature) : ScriptedAI(creature)
    {
        SetOutOfReach(me, true);
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_DRELANIM_ESCAPES)
        {
            me->SetHomePosition(Refuge);
            me->GetMotionMaster()->MoveJump(Refuge, 20.0f, 12.0f);
            scheduler.Schedule(3s, [this](TaskContext /*context*/) { DoCastSelf(SPELL_KNEEL, true); });
        }
        else if (action == ACTION_DRELANIM_FREE)
        {
            me->RemoveAurasDueToSpell(SPELL_KNEEL);
            Talk(SAY_DRELANIM_THANKS);
            scheduler.Schedule(5s, [this](TaskContext /*context*/) { Talk(SAY_DRELANIM_WARNING); });
        }
    }

    void AttackStart(Unit* /*target*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }
};

// 191941 - Darkstrikes: at most one a second
class spell_votw_darkstrikes : public AuraScript
{
    PrepareAuraScript(spell_votw_darkstrikes);

    bool CheckProc(ProcEventInfo& /*eventInfo*/)
    {
        Milliseconds const now = GameTime::GetGameTimeMS();
        if (now < _ready)
            return false;

        _ready = now + 1s;
        return true;
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(spell_votw_darkstrikes::CheckProc);
    }

    Milliseconds _ready = 0ms;
};

// 191948 - Darkstrike: what it does feeds Dark Energies
class spell_votw_darkstrike : public SpellScript
{
    PrepareSpellScript(spell_votw_darkstrike);

    void HandleHit()
    {
        Unit* caster = GetCaster();
        int32 amount = GetHitDamage();
        if (!caster || amount <= 0)
            return;

        if (AuraEffect const* shield = caster->GetAuraEffect(SPELL_DARK_ENERGIES, EFFECT_0))
            amount += shield->GetAmount();
        caster->CastCustomSpell(SPELL_DARK_ENERGIES, SPELLVALUE_BASE_POINT0, amount, caster, true);
    }

    void Register() override
    {
        AfterHit += SpellHitFn(spell_votw_darkstrike::HandleHit);
    }
};

void AddSC_boss_tirathon_saltheril_dc()
{
    RegisterVOTWCreatureAI(boss_tirathon_saltheril_dc);
    RegisterVOTWCreatureAI(npc_votw_drelanim);
    RegisterSpellScript(spell_votw_darkstrikes);
    RegisterSpellScript(spell_votw_darkstrike);
}
