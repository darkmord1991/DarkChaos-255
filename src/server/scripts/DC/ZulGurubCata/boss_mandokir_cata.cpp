/*
 * This file is part of the AzerothCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

// Bloodlord Mandokir: he beheads players, the chained spirits of the arena bring them back, and his raptor Ohgan hunts
// the spirits. The course comes from CataTC (GPL version 2 or later), written anew here. Differences on purpose: the
// boss himself keeps the list of those who wait for a spirit, so nobody is forgotten when a spirit is killed on its
// way; Ohgan runs to the spirits and kills them by script, because the two have no enemies in common.

#include "Map.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "TemporarySummon.h"
#include "zulgurub_cata.h"
#include <algorithm>

namespace ZulGurubCata
{
namespace
{
enum Texts : uint8
{
    SAY_AGGRO               = 0,
    SAY_KILL                = 1,
    SAY_SUMMON_OHGAN        = 2,
    SAY_SLAM                = 3,
    SAY_REANIMATE           = 4,
    SAY_FRENZY_EMOTE        = 5,
    SAY_FRENZY              = 6,
    SAY_DEATH               = 7
};

enum Events : uint32
{
    EVENT_DECAPITATE        = 1,
    EVENT_BLOODLETTING,
    EVENT_SUMMON_OHGAN,
    EVENT_SLAM,
    EVENT_REANIMATE
};

// ----- numbers to calibrate -----
constexpr Milliseconds DECAPITATE_FIRST     = 10s;
constexpr Milliseconds DECAPITATE_NEXT      = 35s;
constexpr Milliseconds DECAPITATE_FRENZY    = 17500ms;
constexpr Milliseconds BLOODLETTING_NEXT    = 25s;
constexpr Milliseconds SLAM_NEXT            = 30s;
constexpr Milliseconds OHGAN_FIRST          = 20s;
constexpr Milliseconds OHGAN_DOWN_TIME      = 4s;       // before his master thinks of him
constexpr Milliseconds REANIMATE_COOLDOWN   = 20s;
constexpr uint32 FRENZY_HEALTH = 20;

constexpr float SLAM_LENGTH = 66.0f;
constexpr float SLAM_ARC = 0.75f;

// Bloodletting takes a part of the health one has, but at least so much of the greatest health, and it never kills
constexpr float BLOODLETTING_LEAST = 3.0f;

// Milliseconds. A spirit that has not come to the dead one by then does its work from where it stands.
constexpr uint32 SPIRIT_PATIENCE = 8000;
constexpr float SPIRIT_RANGE = 6.0f;

Position const spiritPos[] =
{
    { -12330.3f, -1878.41f, 127.32f, 3.89208f },
    { -12351.9f, -1861.51f, 127.481f, 4.67748f },
    { -12326.7f, -1904.33f, 127.411f, 2.75762f },
    { -12347.4f, -1917.54f, 127.32f, 1.55334f },
    { -12378.6f, -1861.22f, 127.542f, 5.34071f },
    { -12397.8f, -1887.73f, 127.545f, 0.0349066f },
    { -12372.4f, -1918.84f, 127.343f, 1.15192f },
    { -12391.2f, -1905.27f, 127.32f, 0.610865f }
};

struct Revival
{
    ObjectGuid player;
    ObjectGuid spirit;      // the one that is on its way
};

bool WaitsForSpirit(Player const* player)
{
    return player && !player->IsAlive() && !player->HasPlayerFlag(PLAYER_FLAGS_GHOST);
}
}

// 52151 - Bloodlord Mandokir
struct boss_mandokir_zg859 : public ZgBossAI
{
    boss_mandokir_zg859(Creature* creature) : ZgBossAI(creature, DATA_MANDOKIR, NO_TEXT, SAY_DEATH) { }

    void Reset() override
    {
        ZgBossAI::Reset();
        if (me->IsEngaged() || !me->IsAlive())
            return;

        _revivals.clear();
        _frenzy = false;
        _reanimateReady = true;
        FreePlayers();
        if (CreatureTemplate const* ohgan = sObjectMgr->GetCreatureTemplate(NPC_OHGAN))
            if (CreatureModel const* model = ohgan->GetFirstValidModel())
                me->Mount(model->CreatureDisplayID);

        me->m_Events.AddEventAtOffset([this]
        {
            for (Position const& pos : spiritPos)
                me->SummonCreature(NPC_CHAINED_SPIRIT, pos);
        }, 1s);
    }

    void JustEngagedWith(Unit* who) override
    {
        if (!StartEncounter(who))
            return;

        Talk(SAY_AGGRO);
        events.ScheduleEvent(EVENT_DECAPITATE, DECAPITATE_FIRST);
        events.ScheduleEvent(EVENT_BLOODLETTING, 15s);
        events.ScheduleEvent(EVENT_SUMMON_OHGAN, OHGAN_FIRST);
        events.ScheduleEvent(EVENT_SLAM, 25s);
        ScheduleHealthCheckEvent(FRENZY_HEALTH, [this]
        {
            _frenzy = true;
            scheduler.Schedule(1ms, [this](TaskContext /*context*/)
            {
                DoCastSelf(SPELL_MANDOKIR_FRENZY, true);
                Talk(SAY_FRENZY);
                Talk(SAY_FRENZY_EMOTE);
            });
        });
        scheduler.Schedule(1s, [this](TaskContext context)
        {
            SendSpirits();
            context.Repeat();
        });
    }

    void JustDied(Unit* killer) override
    {
        FreePlayers();
        ZgBossAI::JustDied(killer);
    }

    void KilledUnit(Unit* victim) override
    {
        if (!victim->IsPlayer())
            return;

        Talk(SAY_KILL);
        DoCastSelf(SPELL_LEVEL_UP, true);
        SetGUID(victim->GetGUID());
    }

    // A player has died in this fight
    void SetGUID(ObjectGuid const& guid, int32 /*id*/ = 0) override
    {
        if (std::none_of(_revivals.begin(), _revivals.end(), [&guid](Revival const& revival)
        {
            return revival.player == guid;
        }))
            _revivals.push_back({ guid, ObjectGuid::Empty });
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_OHGAN_DOWN)
            events.ScheduleEvent(EVENT_REANIMATE, OHGAN_DOWN_TIME);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_DECAPITATE:
                // Never the last one: nobody would be left when he comes back
                if (CheckGroup(me, 100.0f).living > 1)
                    CastAt(SelectNonTank(100.0f), SPELL_DECAPITATE, true);
                events.Repeat(_frenzy ? DECAPITATE_FRENZY : DECAPITATE_NEXT);
                break;
            case EVENT_BLOODLETTING:
                CastAt(SelectNonTank(60.0f), SPELL_BLOODLETTING);
                events.Repeat(BLOODLETTING_NEXT);
                break;
            case EVENT_SUMMON_OHGAN:
                me->Dismount();
                Talk(SAY_SUMMON_OHGAN);
                me->SummonCreature(NPC_OHGAN, me->GetPosition());
                break;
            case EVENT_SLAM:
                Slam();
                events.Repeat(SLAM_NEXT);
                break;
            case EVENT_REANIMATE:
                if (_reanimateReady)
                    Reanimate();
                else
                    events.Repeat(1s);
                break;
            default:
                break;
        }
    }

private:
    void FreePlayers()
    {
        RemoveAuraFromPlayers(me, SPELL_BLOODLETTING);
        RemoveAuraFromPlayers(me, SPELL_SPIRITS_VENGEANCE);
    }

    void Slam()
    {
        Unit const* target = SelectNonTank(60.0f);
        if (!target)
            return;

        float const angle = me->GetAngle(target);
        Talk(SAY_SLAM);
        HoldFacing(angle);
        DoCastSelf(SPELL_DEVASTATING_SLAM);
        scheduler.Schedule(2s, [this, angle](TaskContext /*context*/)
        {
            for (uint32 row = 1; row <= uint32(SLAM_LENGTH / 6.0f); ++row)
                for (float side : { -0.3f, 0.0f, 0.3f })
                {
                    // The first row is as wide as he himself
                    if (row == 1 && side != 0.0f)
                        continue;

                    Position const pos = GetGroundPoint(me, *me, angle + side, float(row) * 6.0f);
                    me->CastSpell(pos.GetPositionX(), pos.GetPositionY(), pos.GetPositionZ(),
                        SPELL_DEVASTATING_SLAM_LOOK, true);
                }

            HitPlayers(me, SPELL_DEVASTATING_SLAM_DAMAGE, [this, angle](Player const* player)
            {
                return IsInCone(*player, *me, angle, SLAM_ARC, SLAM_LENGTH);
            });
            ReleaseFacing();
        });
    }

    void Reanimate()
    {
        Creature* ohgan = summons.GetCreatureWithEntry(NPC_OHGAN);
        if (!ohgan)
            return;

        _reanimateReady = false;
        Talk(SAY_REANIMATE);
        DoCast(ohgan, SPELL_REANIMATE_OHGAN);
        scheduler.Schedule(2500ms, [this](TaskContext /*context*/)
        {
            if (Creature* risen = summons.GetCreatureWithEntry(NPC_OHGAN))
                risen->AI()->DoAction(ACTION_OHGAN_REANIMATED);
        });
        scheduler.Schedule(REANIMATE_COOLDOWN, [this](TaskContext /*context*/)
        {
            _reanimateReady = true;
        });
    }

    // Once a second: everybody who lies there gets a spirit, and a new one if the first has not come through
    void SendSpirits()
    {
        std::erase_if(_revivals, [this](Revival const& revival)
        {
            return !WaitsForSpirit(ObjectAccessor::GetPlayer(*me, revival.player));
        });

        // Not only those he or Ohgan struck down: also who bled out, or a priest whose time as a spirit is over
        me->GetMap()->DoForAllPlayers([this](Player* player)
        {
            if (WaitsForSpirit(player) && !player->IsGameMaster() && player->IsWithinDist(me, 100.0f))
                SetGUID(player->GetGUID());
        });

        for (Revival& revival : _revivals)
        {
            Creature const* sent = ObjectAccessor::GetCreature(*me, revival.spirit);
            if (sent && sent->IsAlive())
                continue;

            Player const* player = ObjectAccessor::GetPlayer(*me, revival.player);
            Creature* spirit = FindFreeSpirit(player);
            if (!spirit)
                return;

            revival.spirit = spirit->GetGUID();
            spirit->AI()->SetGUID(revival.player);
        }
    }

    Creature* FindFreeSpirit(Player const* player) const
    {
        Creature* nearest = nullptr;
        for (ObjectGuid const& guid : summons)
        {
            Creature* spirit = ObjectAccessor::GetCreature(*me, guid);
            if (!spirit || spirit->GetEntry() != NPC_CHAINED_SPIRIT || !spirit->IsAlive())
                continue;

            if (std::any_of(_revivals.begin(), _revivals.end(), [&guid](Revival const& revival)
            {
                return revival.spirit == guid;
            }))
                continue;

            if (!nearest || player->GetExactDist(spirit) < player->GetExactDist(nearest))
                nearest = spirit;
        }
        return nearest;
    }

    std::vector<Revival> _revivals;
    bool _frenzy = false;
    bool _reanimateReady = true;
};

// 52157 - Ohgan: he hunts the spirits, and the players only when no spirit is left. He never dies as long as his master
// lives, he only lies down.
struct npc_mandokir_ohgan_zg859 : public ScriptedAI
{
    explicit npc_mandokir_ohgan_zg859(Creature* creature) : ScriptedAI(creature)
    {
        creature->SetReactState(REACT_PASSIVE);
    }

    void IsSummonedBy(WorldObject* summoner) override
    {
        _mandokir = summoner->GetGUID();
        me->HandleEmoteCommand(EMOTE_ONESHOT_MOUNT_SPECIAL);
        DoZoneInCombat();
        scheduler.Schedule(4500ms, [this](TaskContext context)
        {
            Hunt();
            context.Repeat(500ms);
        });
    }

    // His master calls him back when the fight ends
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/) override
    {
        if (_down)
        {
            damage = 0;
            return;
        }

        if (damage < me->GetHealth())
            return;

        damage = 0;
        _down = true;
        me->SetHealth(1);
        scheduler.Schedule(1ms, [this](TaskContext /*context*/)
        {
            LieDown();
        });
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            if (Creature* mandokir = ObjectAccessor::GetCreature(*me, _mandokir))
                mandokir->AI()->SetGUID(victim->GetGUID());
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_OHGAN_REANIMATED || !_down)
            return;

        _down = false;
        me->RemoveAurasDueToSpell(SPELL_OHGAN_FEIGN_DEATH);
        me->RemoveAurasDueToSpell(SPELL_OHGAN_HEART);
        me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        me->SetRegeneratingHealth(true);
        me->SetFullHealth();
        me->SetStandState(UNIT_STAND_STATE_STAND);
        DoZoneInCombat();
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
        if (_down || !UpdateVictim())
            return;

        DoMeleeAttackIfReady();
    }

private:
    void LieDown()
    {
        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        me->GetMotionMaster()->Clear();
        me->StopMoving();
        me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        // Out of a fight he would get his health back by himself
        me->SetRegeneratingHealth(false);
        _spirit.Clear();
        DoCastSelf(SPELL_OHGAN_FEIGN_DEATH, true);
        DoCastSelf(SPELL_OHGAN_HEART, true);
        if (Creature* mandokir = ObjectAccessor::GetCreature(*me, _mandokir))
            mandokir->AI()->DoAction(ACTION_OHGAN_DOWN);
    }

    // Twice a second
    void Hunt()
    {
        if (_down)
            return;

        Creature* spirit = ObjectAccessor::GetCreature(*me, _spirit);
        if (!spirit || !spirit->IsAlive())
        {
            _spirit.Clear();
            spirit = me->FindNearestCreature(NPC_CHAINED_SPIRIT, 150.0f);
            if (!spirit)
            {
                if (me->HasReactState(REACT_PASSIVE))
                {
                    me->SetReactState(REACT_AGGRESSIVE);
                    DoZoneInCombat();
                }
                return;
            }

            _spirit = spirit->GetGUID();
            _bites = 0;
            me->SetReactState(REACT_PASSIVE);
            me->CastSpell(spirit, SPELL_OHGANS_ORDERS, true);
            me->GetMotionMaster()->MoveFollow(spirit, 1.0f, 0.0f);
            return;
        }

        if (!me->IsWithinDist(spirit, 4.0f))
            return;

        // Three bites, and the spirit is gone: time enough to kill him first
        if (++_bites % 3 == 0)
            me->HandleEmoteCommand(EMOTE_ONESHOT_ATTACK_UNARMED);
        if (_bites >= 9)
        {
            _bites = 0;
            Unit::Kill(me, spirit);
        }
    }

    ObjectGuid _mandokir;
    ObjectGuid _spirit;
    uint32 _bites = 0;
    bool _down = false;
};

// 52156 - Chained Spirit: brings back one dead player, then it is free
struct npc_mandokir_chained_spirit_zg859 : public ZgHazardAI
{
    explicit npc_mandokir_chained_spirit_zg859(Creature* creature) : ZgHazardAI(creature) { }

    void SetGUID(ObjectGuid const& guid, int32 /*id*/) override
    {
        _player = guid;
        _waited = 0;
        Player const* player = ObjectAccessor::GetPlayer(*me, _player);
        if (!player)
            return;

        me->GetMotionMaster()->MovePoint(0, player->GetPosition(), FORCED_MOVEMENT_RUN);
        scheduler.Schedule(500ms, [this](TaskContext context)
        {
            if (!me->IsAlive())
                return;

            _waited += 500;
            Player* dead = ObjectAccessor::GetPlayer(*me, _player);
            if (!WaitsForSpirit(dead))
                Leave();
            else if (me->GetExactDist(dead) < SPIRIT_RANGE || _waited >= SPIRIT_PATIENCE)
                Revive(dead);
            else
                context.Repeat();
        });
    }

    void JustDied(Unit* /*killer*/) override
    {
        scheduler.CancelAll();
        me->DespawnOrUnsummon(4s);
    }

private:
    void Revive(Player* player)
    {
        me->GetMotionMaster()->Clear();
        me->StopMoving();
        DoCast(player, SPELL_REVIVE);
        scheduler.Schedule(1600ms, [this](TaskContext /*context*/)
        {
            Player* dead = ObjectAccessor::GetPlayer(*me, _player);
            if (me->IsAlive() && WaitsForSpirit(dead))
            {
                dead->ResurrectPlayer(1.0f);
                dead->SpawnCorpseBones();
                me->CastSpell(dead, SPELL_SPIRITS_VENGEANCE, true);
            }
            Leave();
        });
    }

    void Leave()
    {
        if (me->IsAlive())
            me->DespawnOrUnsummon(1500ms);
    }

    ObjectGuid _player;
    uint32 _waited = 0;
};

// 96776 - Bloodletting: every two seconds a part of the health that is left
class spell_mandokir_bloodletting_zg859 : public AuraScript
{
    PrepareAuraScript(spell_mandokir_bloodletting_zg859);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_BLOODLETTING_DAMAGE, SPELL_BLOODLETTING_HEAL });
    }

    void HandlePeriodic(AuraEffect const* aurEff)
    {
        PreventDefaultAction();
        Unit* caster = GetCaster();
        Unit* target = GetTarget();
        if (!caster || !target->IsAlive() || target->GetHealth() < 2)
            return;

        int32 const part = std::max(target->CountPctFromCurHealth(aurEff->GetAmount()),
            target->CountPctFromMaxHealth(int32(BLOODLETTING_LEAST)));
        int32 const damage = std::min(part, int32(target->GetHealth()) - 1);
        caster->CastCustomSpell(SPELL_BLOODLETTING_DAMAGE, SPELLVALUE_BASE_POINT0, damage, target, true);
        caster->CastCustomSpell(SPELL_BLOODLETTING_HEAL, SPELLVALUE_BASE_POINT0, damage, caster, true);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_mandokir_bloodletting_zg859::HandlePeriodic, EFFECT_0,
            SPELL_AURA_PERIODIC_DUMMY);
    }
};
}

void AddSC_boss_mandokir_zg859()
{
    using namespace ZulGurubCata;
    RegisterZulGurubCataCreatureAI(boss_mandokir_zg859);
    RegisterZulGurubCataCreatureAI(npc_mandokir_ohgan_zg859);
    RegisterZulGurubCataCreatureAI(npc_mandokir_chained_spirit_zg859);
    RegisterSpellScript(spell_mandokir_bloodletting_zg859);
}
