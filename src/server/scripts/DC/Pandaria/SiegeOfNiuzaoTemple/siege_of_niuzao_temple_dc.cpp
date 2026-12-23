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
 * Siege of Niuzao Temple (map 1011): the trash, the prisoners and Shado-Master Chum Kiu.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/SiegeOfNiuzaoTemple/siege_of_niuzao_temple.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   npc_sikthik_guardian               creature 61928
 *   npc_sikthik_amber_weaver           creature 61929
 *   npc_resin_flake                    creature 61910
 *   npc_sap_spray                      creature 61964
 *   npc_mantid_catapult                creature 63565
 *   npc_mantid_soldier_catapult        creatures 62348, 61448
 *   npc_sikthik_battle_mender          creature 67093
 *   npc_sikthik_bladedancer            creature 61436
 *   npc_sikthik_builder                creature 62633
 *   npc_sikthik_engineer               creature 62632
 *   npc_sikthik_vanguard               creature 61434
 *   npc_niuzao_shado_pan_prisoner      creature 64520
 *   npc_chum_kiu                       creature 64517
 *   spell_resin_weaving                121114
 *
 * DC deltas vs LoA:
 *   * The spells behind the two charges (121421 of the guardians, 119345 of the vanguards) are cast by script; the
 *     charge effects of 3.3.5a do not trigger them.
 *   * Engineers throw their pitch every 10 to 12 seconds and crystallize it 3 seconds later (LoA: every 4 to 5
 *     seconds and 1), so that two of them do not stun a group for good. Builders throw a brick every 2 to 4 seconds.
 *   * A Battle-Mender heals the ally who has lost the most, every 4 to 6 seconds.
 *   * A Sap Spray goes off again after a minute; LoA's did it once. No creature here is active all the time.
 *   * Freeing a prisoner counts for the whole group, and also where the dump has no cage.
 */

#include "GameObject.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Random.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "../pandaria_script_helpers.h"
#include "siege_of_niuzao_temple_dc.h"
#include <cmath>
#include <list>
#include <vector>

namespace SiegeOfNiuzaoTemple::Trash
{
enum Spells
{
    // Sik'thik Guardian
    SPELL_MALLEABLE_RESIN           = 121422,
    SPELL_MALLEABLE_RESIN_HIT       = 121421,

    // Sik'thik Amber-Weaver
    SPELL_RESIN_WEAVE_COSMETIC      = 120596,
    SPELL_RESIN_WEAVING             = 121114,
    SPELL_RESIN_WEAVING_ENCASED     = 121116,
    SPELL_RESIN_SHELL               = 120946,

    // Resin Flake
    SPELL_RESIDUE                   = 120938,

    // Sap Spray
    SPELL_SAP_SPRAY                 = 120586,
    SPELL_SAP_PUDDLE                = 120591,

    // Catapults
    SPELL_CATAPULT_CHANNEL          = 124067,
    SPELL_CATAPULT_PRECAST          = 124083,
    SPELL_FIRE_CATAPULT             = 124017,
    SPELL_SERRATED_BLADE            = 119840,

    // Sik'thik Battle-Mender
    SPELL_MENDING                   = 131968,
    SPELL_WINDS_GRACE               = 131972,

    // Sik'thik Bladedancer
    SPELL_BLADE_DANCE               = 124253,
    SPELL_SIKTHIK_STRIKE            = 119354,

    // Sik'thik Builder
    SPELL_HURL_BRICK                = 121762,

    // Sik'thik Engineer
    SPELL_BURNING_PITCH             = 122259,
    SPELL_CRYSTALLIZE               = 122244,
    SPELL_CRYSTALLIZED_PITCH        = 122246,

    // Sik'thik Vanguard
    SPELL_BESIEGE                   = 119347,
    SPELL_BESIEGE_HIT               = 119345,
    SPELL_WILL_OF_THE_EMPRESS       = 124172,

    // Somewhere Inside
    SPELL_INTERACT                  = 125993,
    SPELL_STEALTH                   = 86603
};

enum Events
{
    EVENT_SPELL_1                   = 1,
    EVENT_SPELL_2
};

// Most of the trash: two spells on timers, melee in between.
struct TrashAI : public ScriptedAI
{
    TrashAI(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        events.Reset();
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 const eventId = events.ExecuteEvent())
        {
            HandleEvent(eventId);
            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

protected:
    virtual void HandleEvent(uint32 eventId) = 0;
};

// 61928 - Sik'thik Guardian
struct npc_sikthik_guardian : public TrashAI
{
    npc_sikthik_guardian(Creature* creature) : TrashAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_SPELL_1, 1s, 3s);
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spell) override
    {
        if (spell->Id == SPELL_MALLEABLE_RESIN)
            me->CastSpell(target, SPELL_MALLEABLE_RESIN_HIT, true);
    }

protected:
    void HandleEvent(uint32 /*eventId*/) override
    {
        if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 40.0f, true))
            DoCast(target, SPELL_MALLEABLE_RESIN, true);
        events.ScheduleEvent(EVENT_SPELL_1, 10s);
    }
};

// 61929 - Sik'thik Amber-Weaver: weaves at a Resin Stalker until somebody comes.
struct npc_sikthik_amber_weaver : public TrashAI
{
    npc_sikthik_amber_weaver(Creature* creature) : TrashAI(creature) { }

    void Reset() override
    {
        TrashAI::Reset();
        _visualTimer = 3 * IN_MILLISECONDS;
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _visualTimer = 0;
        me->InterruptNonMeleeSpells(true);
        events.ScheduleEvent(EVENT_SPELL_1, 6s, 12s);
        events.ScheduleEvent(EVENT_SPELL_2, 10s, 16s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (_visualTimer && !me->IsInCombat() && !me->IsInEvadeMode())
        {
            if (_visualTimer > diff)
                _visualTimer -= diff;
            else
            {
                _visualTimer = 0;
                DoCastSelf(SPELL_RESIN_WEAVE_COSMETIC);
            }
        }

        TrashAI::UpdateAI(diff);
    }

protected:
    void HandleEvent(uint32 eventId) override
    {
        if (eventId == EVENT_SPELL_1)
        {
            if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 40.0f, true))
                DoCast(target, SPELL_RESIN_WEAVING);
            events.ScheduleEvent(EVENT_SPELL_1, 10s);
        }
        else
        {
            DoCastSelf(SPELL_RESIN_SHELL);
            events.ScheduleEvent(EVENT_SPELL_2, 20s);
        }
    }

private:
    uint32 _visualTimer = 0;
};

// 61910 - Resin Flake
struct npc_resin_flake : public ScriptedAI
{
    npc_resin_flake(Creature* creature) : ScriptedAI(creature) { }

    void JustDied(Unit* /*killer*/) override
    {
        DoCastSelf(SPELL_RESIDUE, true);
    }
};

// 61964 - Sap Spray: a leak in the tree that opens when somebody comes near.
struct npc_sap_spray : public ScriptedAI
{
    npc_sap_spray(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void AttackStart(Unit* /*who*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }

    void UpdateAI(uint32 diff) override
    {
        if (_timer > diff)
        {
            _timer -= diff;
            return;
        }

        _timer = 500;
        if (!me->SelectNearestPlayer(10.0f))
            return;

        if (Creature* puddle = me->FindNearestCreature(NPC_SAP_SPRAY_PUDDLE, 20.0f))
        {
            DoCastSelf(SPELL_SAP_SPRAY);
            puddle->CastSpell(puddle, SPELL_SAP_PUDDLE, false);
        }

        _timer = 1 * MINUTE * IN_MILLISECONDS;
    }

private:
    uint32 _timer = 500;
};

Position const CatapultTarget = { 2080.853f, 5056.36f, 143.6199f, 0.0f };

enum CatapultData
{
    DATA_SERVES_CATAPULT            = 1
};

// 63565 - Mantid Catapult: fires as long as one of its three soldiers has time for it.
struct npc_mantid_catapult : public ScriptedAI
{
    enum CatapultEvents
    {
        EVENT_CALL_SOLDIERS         = 1,
        EVENT_LOAD,
        EVENT_AIM,
        EVENT_FIRE
    };

    npc_mantid_catapult(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        events.Reset();
        if (_soldiers.empty())
            events.ScheduleEvent(EVENT_CALL_SOLDIERS, 1s, 6s);
        else
            events.ScheduleEvent(EVENT_LOAD, 5s, 18s);
    }

    void AttackStart(Unit* /*who*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);

        while (uint32 const eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_CALL_SOLDIERS:
                    if (CallSoldiers())
                        events.ScheduleEvent(EVENT_LOAD, 5s, 18s);
                    break;
                case EVENT_LOAD:
                    if (Load())
                        events.ScheduleEvent(EVENT_AIM, 2s);
                    else
                        events.ScheduleEvent(EVENT_LOAD, 5s);
                    break;
                case EVENT_AIM:
                    DoCastSelf(SPELL_CATAPULT_PRECAST);
                    events.ScheduleEvent(EVENT_FIRE, 4500ms);
                    break;
                case EVENT_FIRE:
                    Fire();
                    events.ScheduleEvent(EVENT_LOAD, 10s);
                    break;
                default:
                    break;
            }
        }
    }

private:
    bool CallSoldiers()
    {
        std::list<Creature*> soldiers;
        me->GetCreatureListWithEntryInGrid(soldiers, NPC_CATAPULT_SOLDIER, 50.0f);
        soldiers.sort([this](Creature const* left, Creature const* right)
        {
            return me->GetExactDistSq(left) < me->GetExactDistSq(right);
        });

        for (Creature* soldier : soldiers)
        {
            if (_soldiers.size() >= 3)
                break;

            if (!soldier->IsAlive() || soldier->IsInCombat() || !soldier->IsAIEnabled
                || soldier->AI()->GetData(DATA_SERVES_CATAPULT))
                continue;

            _soldiers.push_back(soldier->GetGUID());
            soldier->AI()->SetGUID(me->GetGUID(), int32(_soldiers.size()));
        }

        return !_soldiers.empty();
    }

    bool Load()
    {
        bool loading = false;
        for (ObjectGuid const& guid : _soldiers)
        {
            Creature* soldier = ObjectAccessor::GetCreature(*me, guid);
            if (!soldier || !soldier->IsAlive() || soldier->IsInCombat() || soldier->IsInEvadeMode())
                continue;

            soldier->CastSpell(soldier, SPELL_CATAPULT_CHANNEL, true);
            loading = true;
        }

        return loading;
    }

    void Fire()
    {
        float const angle = frand(0.0f, 2.0f * float(M_PI));
        float const distance = frand(20.0f, 50.0f);
        Position target = { CatapultTarget.GetPositionX() + distance * std::cos(angle),
            CatapultTarget.GetPositionY() + distance * std::sin(angle), CatapultTarget.GetPositionZ(), 0.0f };

        // The spell reaches 200 yards.
        float const range = me->GetExactDist2d(&target);
        if (range > 195.0f)
        {
            float const share = 195.0f / range;
            target.Relocate(me->GetPositionX() + (target.GetPositionX() - me->GetPositionX()) * share,
                me->GetPositionY() + (target.GetPositionY() - me->GetPositionY()) * share, target.GetPositionZ());
        }

        me->CastSpell(target.GetPositionX(), target.GetPositionY(), target.GetPositionZ(), SPELL_FIRE_CATAPULT,
            false);
    }

    GuidVector _soldiers;
};

// 62348 - the soldiers behind the catapults, 61448 - General Pa'valak's reinforcements
struct npc_mantid_soldier_catapult : public TrashAI
{
    npc_mantid_soldier_catapult(Creature* creature) : TrashAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        me->InterruptNonMeleeSpells(true);
        events.ScheduleEvent(EVENT_SPELL_1, 5s, 6s);
    }

    uint32 GetData(uint32 type) const override
    {
        return type == DATA_SERVES_CATAPULT && _catapultGUID ? 1 : 0;
    }

    // The catapult has chosen him: he takes his place behind it, first, second or third.
    void SetGUID(ObjectGuid const& guid, int32 place) override
    {
        Creature* catapult = ObjectAccessor::GetCreature(*me, guid);
        if (!catapult)
            return;

        _catapultGUID = guid;

        Position pos = catapult->GetNearPosition(-9.0f, 0.0f);
        Position const middle = pos;
        me->MovePosition(pos, 5.0f, float(M_PI) / 2.0f * float(place));
        pos.SetOrientation(pos.GetAngle(&middle));

        me->SetHomePosition(pos);
        me->GetMotionMaster()->MoveTargetedHome(true);
    }

protected:
    void HandleEvent(uint32 /*eventId*/) override
    {
        DoCastVictim(SPELL_SERRATED_BLADE);
        events.ScheduleEvent(EVENT_SPELL_1, 4s, 7s);
    }

private:
    ObjectGuid _catapultGUID;
};

// 67093 - Sik'thik Battle-Mender
struct npc_sikthik_battle_mender : public TrashAI
{
    npc_sikthik_battle_mender(Creature* creature) : TrashAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_SPELL_1, 5s, 6s);
        events.ScheduleEvent(EVENT_SPELL_2, 1s, 2s);
    }

protected:
    void HandleEvent(uint32 eventId) override
    {
        if (eventId == EVENT_SPELL_1)
        {
            if (Unit* ally = DoSelectLowestHpFriendly(25.0f))
                DoCast(ally, SPELL_MENDING);
            events.ScheduleEvent(EVENT_SPELL_1, 4s, 6s);
        }
        else
        {
            DoCastSelf(SPELL_WINDS_GRACE);
            events.ScheduleEvent(EVENT_SPELL_2, 60s);
        }
    }
};

// 61436 - Sik'thik Bladedancer
struct npc_sikthik_bladedancer : public TrashAI
{
    npc_sikthik_bladedancer(Creature* creature) : TrashAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_SPELL_1, 5s, 6s);
        events.ScheduleEvent(EVENT_SPELL_2, 1s, 2s);
    }

protected:
    void HandleEvent(uint32 eventId) override
    {
        if (eventId == EVENT_SPELL_1)
        {
            DoCastVictim(SPELL_BLADE_DANCE);
            events.ScheduleEvent(EVENT_SPELL_1, 7s, 9s);
        }
        else
        {
            DoCastVictim(SPELL_SIKTHIK_STRIKE);
            events.ScheduleEvent(EVENT_SPELL_2, 5s, 5500ms);
        }
    }
};

// 62633 - Sik'thik Builder
struct npc_sikthik_builder : public TrashAI
{
    npc_sikthik_builder(Creature* creature) : TrashAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_SPELL_1, 1s, 2s);
    }

protected:
    void HandleEvent(uint32 /*eventId*/) override
    {
        DoCastVictim(SPELL_HURL_BRICK);
        events.ScheduleEvent(EVENT_SPELL_1, 2s, 4s);
    }
};

// 62632 - Sik'thik Engineer: whoever still burns when he crystallizes the pitch is stunned.
struct npc_sikthik_engineer : public TrashAI
{
    npc_sikthik_engineer(Creature* creature) : TrashAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_SPELL_1, 1s, 2s);
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spell) override
    {
        if (spell->Id == SPELL_CRYSTALLIZE && target->HasAura(SPELL_BURNING_PITCH))
            me->CastSpell(target, SPELL_CRYSTALLIZED_PITCH, true);
    }

protected:
    void HandleEvent(uint32 eventId) override
    {
        if (eventId == EVENT_SPELL_1)
        {
            DoCastSelf(SPELL_BURNING_PITCH);
            events.ScheduleEvent(EVENT_SPELL_1, 10s, 12s);
            events.RescheduleEvent(EVENT_SPELL_2, 4500ms);
        }
        else
            DoCastSelf(SPELL_CRYSTALLIZE);
    }
};

// 61434 - Sik'thik Vanguard
struct npc_sikthik_vanguard : public TrashAI
{
    npc_sikthik_vanguard(Creature* creature) : TrashAI(creature) { }

    void Reset() override
    {
        TrashAI::Reset();
        _besieging = false;
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_SPELL_1, 5s, 6s);
        events.ScheduleEvent(EVENT_SPELL_2, 100ms);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE || id != EVENT_CHARGE || !_besieging)
            return;

        _besieging = false;
        DoCastSelf(SPELL_BESIEGE_HIT, true);
    }

protected:
    void HandleEvent(uint32 eventId) override
    {
        if (eventId == EVENT_SPELL_1)
        {
            int32 const without = -int32(SPELL_BESIEGE);
            if (Unit* target = SelectTarget(SelectTargetMethod::MaxDistance, 0, 40.0f, true, true, without))
            {
                _besieging = true;
                DoCast(target, SPELL_BESIEGE);
            }
            events.ScheduleEvent(EVENT_SPELL_1, 10s, 15s);
        }
        else
        {
            DoCastSelf(SPELL_WILL_OF_THE_EMPRESS, true);
            events.ScheduleEvent(EVENT_SPELL_2, 18s, 20s);
        }
    }

private:
    bool _besieging = false;
};

// 121114 - Resin Weaving: who bears it to the end is encased.
class spell_resin_weaving : public AuraScript
{
    PrepareAuraScript(spell_resin_weaving);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_RESIN_WEAVING_ENCASED });
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (GetTargetApplication()->GetRemoveMode() == AURA_REMOVE_BY_EXPIRE)
            GetTarget()->CastSpell(GetTarget(), SPELL_RESIN_WEAVING_ENCASED, true);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_resin_weaving::HandleRemove, EFFECT_0,
            SPELL_AURA_PERIODIC_DAMAGE, AURA_EFFECT_HANDLE_REAL);
    }
};

// 64520 - Shado-Pan Prisoner (quest 31365, Somewhere Inside)
struct npc_niuzao_shado_pan_prisoner : public ScriptedAI
{
    enum PrisonerEvents
    {
        EVENT_WALK_OUT              = 1,
        EVENT_VANISH
    };

    npc_niuzao_shado_pan_prisoner(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        events.Reset();
        _freed = false;
    }

    void AttackStart(Unit* /*who*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }

    void SpellHit(Unit* caster, SpellInfo const* spell) override
    {
        Player* player = caster ? caster->ToPlayer() : nullptr;
        if (spell->Id != SPELL_INTERACT || !player || _freed)
            return;

        _freed = true;
        me->RemoveNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
        player->RewardPlayerAndGroupAtEvent(NPC_SHADO_PAN_PRISONER, me);

        if (GameObject* cage = me->FindNearestGameObject(GO_MANTID_CAGE, 5.0f))
            cage->UseDoorOrButton(DAY);

        events.ScheduleEvent(EVENT_WALK_OUT, 2s);
        events.ScheduleEvent(EVENT_VANISH, 5s);
    }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);

        while (uint32 const eventId = events.ExecuteEvent())
        {
            if (eventId == EVENT_WALK_OUT)
                me->GetMotionMaster()->MovePoint(1, me->GetNearPosition(3.0f, 0.0f), FORCED_MOVEMENT_WALK);
            else if (eventId == EVENT_VANISH)
            {
                DoCastSelf(SPELL_STEALTH, true);
                me->GetMotionMaster()->MovePoint(2, me->GetNearPosition(20.0f, 0.0f), FORCED_MOVEMENT_WALK);
                me->DespawnOrUnsummon(3s);
            }
        }
    }

private:
    bool _freed = false;
};

// 64517 - Shado-Master Chum Kiu. One stands at the entrance; the one Ner'onok's death summons sneaks in over the
// bridge first and has the quests for the way out.
struct npc_chum_kiu : public ScriptedAI
{
    npc_chum_kiu(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        me->RemoveNpcFlag(UNIT_NPC_FLAG_QUESTGIVER | UNIT_NPC_FLAG_GOSSIP);
        DoCastSelf(SPELL_STEALTH, true);

        static std::vector<Position> const path =
        {
            { 1847.3f,  5209.29f, 131.169f },
            { 1848.58f, 5203.1f,  131.169f },
            { 1855.8f,  5199.65f, 131.234f },
            { 1864.0f,  5197.16f, 131.234f },
            { 1872.96f, 5188.56f, 131.234f },
            { 1874.48f, 5181.34f, 131.234f },
            { 1870.9f,  5172.17f, 134.295f }
        };
        DCPandariaNZT::FollowPoints(me, path, FORCED_MOVEMENT_WALK);
        _walking = true;
    }

    void UpdateAI(uint32 diff) override
    {
        if (!_walking)
            return;

        if (_timer > diff)
        {
            _timer -= diff;
            return;
        }

        _timer = 500;
        if (DCPandariaNZT::IsFollowingPoints(me))
            return;

        _walking = false;
        me->SetFacingTo(0.4886922f);
        me->RemoveAurasDueToSpell(SPELL_STEALTH);
        me->SetNpcFlag(UNIT_NPC_FLAG_QUESTGIVER | UNIT_NPC_FLAG_GOSSIP);
        DCPandaria::SayIfText(me, 0, me->SelectNearestPlayer(50.0f));
    }

private:
    uint32 _timer = 2 * IN_MILLISECONDS;
    bool _walking = false;
};
}

void AddSC_siege_of_niuzao_temple_dc()
{
    using namespace SiegeOfNiuzaoTemple;
    using namespace SiegeOfNiuzaoTemple::Trash;
    RegisterNZTCreatureAI(npc_sikthik_guardian);
    RegisterNZTCreatureAI(npc_sikthik_amber_weaver);
    RegisterNZTCreatureAI(npc_resin_flake);
    RegisterNZTCreatureAI(npc_sap_spray);
    RegisterNZTCreatureAI(npc_mantid_catapult);
    RegisterNZTCreatureAI(npc_mantid_soldier_catapult);
    RegisterNZTCreatureAI(npc_sikthik_battle_mender);
    RegisterNZTCreatureAI(npc_sikthik_bladedancer);
    RegisterNZTCreatureAI(npc_sikthik_builder);
    RegisterNZTCreatureAI(npc_sikthik_engineer);
    RegisterNZTCreatureAI(npc_sikthik_vanguard);
    RegisterNZTCreatureAI(npc_niuzao_shado_pan_prisoner);
    RegisterNZTCreatureAI(npc_chum_kiu);
    RegisterSpellScript(spell_resin_weaving);
}
