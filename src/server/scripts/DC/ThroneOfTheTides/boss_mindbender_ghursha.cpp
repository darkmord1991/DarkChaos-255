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

// Erunak Stonespeaker and Mindbender Ghur'sha: she sits on his head until he is half beaten, then she looks for a new
// host among the players.
// The course of the fight comes from ArgusCore and Legends of Azeroth (both GPL version 2 or later), written anew here.

#include "Containers.h"
#include "CreatureScript.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "TemporarySummon.h"
#include "Vehicle.h"
#include "throne_of_the_tides.h"

namespace ThroneOfTheTides::MindbenderGhursha
{
enum Texts
{
    // Erunak Stonespeaker
    SAY_FREED               = 0,
    SAY_VICTORY             = 1,

    // Mindbender Ghur'sha
    SAY_NEW_HOST            = 0,
    SAY_SLAY                = 4,
    SAY_ENSLAVE             = 3,
    SAY_MIND_FOG            = 2,
    SAY_DEATH               = 1
};

enum Events
{
    // Erunak Stonespeaker
    EVENT_MAGMA_SPLASH      = 1,
    EVENT_EARTH_SHARDS,
    EVENT_EMBERSTRIKE,
    EVENT_LAVA_BOLT,

    // Mindbender Ghur'sha
    EVENT_ENSLAVE,
    EVENT_MIND_FOG,
    EVENT_UNRELENTING_AGONY,
    EVENT_ABSORB_MAGIC
};

constexpr uint32 FACTION_ERUNAK_FREED = 35;

// She leaves a player who is half beaten. If the others hit nobody, she leaves by herself (checks of half a second).
constexpr uint32 ENSLAVE_CHECKS_NORMAL = 40;
constexpr uint32 ENSLAVE_CHECKS_HEROIC = 60;
constexpr Milliseconds ENSLAVE_AURA_TIME = 35s;
constexpr float  ENSLAVE_RANGE = 60.0f;
constexpr float  ENSLAVE_LEAST_HEALTH = 60.0f;

// What Absorb Magic can heal at the most, in percent of her health: casters who do not stop must not make it endless
constexpr uint32 ABSORB_HEAL_NORMAL = 3;
constexpr uint32 ABSORB_HEAL_HEROIC = 6;

// Bots do not lead her out of the fog
constexpr Milliseconds FOG_TIME_BOT = 9s;

// 40825 - Erunak Stonespeaker. The state of the encounter is that of Ghur'sha, he only starts it.
struct boss_erunak_stonespeaker : public TottFighterAI
{
    boss_erunak_stonespeaker(Creature* creature) : TottFighterAI(creature), _instance(creature->GetInstanceScript()),
        _summons(creature) { }

    void Reset() override
    {
        TottFighterAI::Reset();
        me->m_Events.KillAllEvents(false);
        _summons.DespawnAll();
        _freed = false;

        if (_instance->IsBossDone(DATA_MINDBENDER_GHURSHA))
        {
            _freed = true;
            BecomeFriend();
            me->SetStandState(UNIT_STAND_STATE_STAND);
            return;
        }

        me->m_Events.AddEventAtOffset([this]
        {
            CallRider();
        }, 1s);
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_GHURSHA_DEFEATED)
        {
            me->SetStandState(UNIT_STAND_STATE_STAND);
            Talk(SAY_VICTORY);
        }
        else if (action == ACTION_ERUNAK_RESET && _freed)
        {
            // The group has lost against her: everything from the beginning
            _freed = false;
            me->RestoreFaction();
            me->SetImmuneToAll(false);
            me->SetStandState(UNIT_STAND_STATE_STAND);
            me->SetReactState(REACT_AGGRESSIVE);
            me->SetFullHealth();
            ScriptedAI::EnterEvadeMode(EVADE_REASON_OTHER);
        }
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _instance->SetBossState(DATA_MINDBENDER_GHURSHA, IN_PROGRESS);
        _instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me, 1);
        DoZoneInCombat();
        events.ScheduleEvent(EVENT_MAGMA_SPLASH, 6s);
        events.ScheduleEvent(EVENT_EARTH_SHARDS, 8s);
        events.ScheduleEvent(EVENT_EMBERSTRIKE, 11s);
        events.ScheduleEvent(EVENT_LAVA_BOLT, 13s);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        if (_freed)
            return;

        _instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        _instance->SetBossState(DATA_MINDBENDER_GHURSHA, NOT_STARTED);
        ScriptedAI::EnterEvadeMode(why);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/) override
    {
        if (_freed)
        {
            damage = 0;
            return;
        }

        if (!me->HealthBelowPctDamaged(50, damage))
            return;

        // Not within the blow itself, and not on the scheduler: that one stands still if nobody lives any more
        damage = 0;
        _freed = true;
        events.Reset();
        me->m_Events.AddEventAtOffset([this]
        {
            Free();
        }, 1ms);
    }

    void JustSummoned(Creature* summon) override { _summons.Summon(summon); }
    void SummonedCreatureDespawn(Creature* summon) override { _summons.Despawn(summon); }

protected:
    void HandleEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_MAGMA_SPLASH:
                DoCastVictim(SPELL_MAGMA_SPLASH);
                events.Repeat(13s);
                break;
            case EVENT_EARTH_SHARDS:
                if (Unit* target = SelectAnybody())
                    DoCast(target, SPELL_EARTH_SHARDS);
                events.Repeat(20s);
                break;
            case EVENT_EMBERSTRIKE:
                DoCastVictim(SPELL_EMBERSTRIKE);
                events.Repeat(11s);
                break;
            case EVENT_LAVA_BOLT:
                if (Unit* target = SelectAnybody())
                    DoCast(target, SPELL_LAVA_BOLT);
                events.Repeat(14s);
                break;
            default:
                break;
        }
    }

private:
    Creature* CallRider()
    {
        Creature* ghursha = me->SummonCreature(BOSS_MINDBENDER_GHURSHA, me->GetPosition());
        if (!ghursha)
            return nullptr;

        ghursha->EnterVehicle(me, 0);

        // Her own reset has just taken the state back, although somebody was quick enough to attack him
        if (me->IsEngaged())
            _instance->SetBossState(DATA_MINDBENDER_GHURSHA, IN_PROGRESS);
        return ghursha;
    }

    // He is out of the fight before she is in it: should she find nobody, she sends him back to the beginning at once
    void Free()
    {
        Creature* ghursha = _instance->GetCreature(DATA_MINDBENDER_GHURSHA);
        if (!ghursha || !ghursha->IsAlive())
            ghursha = CallRider();

        _instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        BecomeFriend();
        me->SetStandState(UNIT_STAND_STATE_KNEEL);
        Talk(SAY_FREED);

        if (ghursha)
            ghursha->AI()->DoAction(ACTION_GHURSHA_RELEASE);
        else
            DoAction(ACTION_ERUNAK_RESET);
    }

    void BecomeFriend()
    {
        me->InterruptNonMeleeSpells(false);
        me->SetReactState(REACT_PASSIVE);
        me->SetFaction(FACTION_ERUNAK_FREED);
        me->SetImmuneToAll(true);
        me->CombatStop(true);
        if (me->IsEngaged())
            EngagementOver();
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MoveIdle();
    }

    InstanceScript* const _instance;
    SummonList _summons;
    bool _freed = false;
};

// 40788 - Mindbender Ghur'sha
struct boss_mindbender_ghursha : public TottBossAI
{
    boss_mindbender_ghursha(Creature* creature) : TottBossAI(creature, DATA_MINDBENDER_GHURSHA, SAY_SLAY, SAY_DEATH) { }

    // On his head nobody can touch her
    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetImmuneToAll(true);
        me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        // After a lost fight a new one comes; on the head of a player she must not get her health back
        me->SetRegeneratingHealth(false);
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_GHURSHA_RELEASE)
            return;

        me->ExitVehicle();
        me->SetHomePosition(me->GetPosition());
        me->SetImmuneToAll(false);
        me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        me->SetReactState(REACT_AGGRESSIVE);
        DoZoneInCombat();
        if (!me->IsEngaged())
            EnterEvadeMode(EVADE_REASON_NO_HOSTILES);
    }

    void JustEngagedWith(Unit* who) override
    {
        if (!StartEncounter(who))
            return;

        Talk(SAY_NEW_HOST);
        ScheduleSpells();
        events.ScheduleEvent(EVENT_ENSLAVE, 5s, 13s);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        LeaveSlave();
        TottBossAI::EnterEvadeMode(why);
        if (Creature* erunak = instance->GetCreature(DATA_ERUNAK))
            erunak->AI()->DoAction(ACTION_ERUNAK_RESET);
        me->DespawnOrUnsummon();
    }

    void JustDied(Unit* killer) override
    {
        LeaveSlave();
        TottBossAI::JustDied(killer);
        if (Creature* erunak = instance->GetCreature(DATA_ERUNAK))
            erunak->AI()->DoAction(ACTION_GHURSHA_DEFEATED);
    }

    void JustSummoned(Creature* summon) override
    {
        TottBossAI::JustSummoned(summon);
        if (summon->GetEntry() == NPC_MIND_FOG && IsBotPlayer(me->GetThreatMgr().GetCurrentVictim()))
            summon->DespawnOrUnsummon(FOG_TIME_BOT);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_ENSLAVE:
                if (!Enslave())
                    events.Repeat(5s);
                break;
            case EVENT_MIND_FOG:
                Talk(SAY_MIND_FOG);
                DoCastSelf(SPELL_MIND_FOG);
                events.Repeat(18s, 25s);
                break;
            case EVENT_UNRELENTING_AGONY:
                DoCastSelf(SPELL_UNRELENTING_AGONY);
                events.Repeat(20s, 30s);
                break;
            case EVENT_ABSORB_MAGIC:
                DoCastSelf(SPELL_ABSORB_MAGIC);
                events.Repeat(20s, 25s);
                break;
            default:
                break;
        }
    }

private:
    void ScheduleSpells()
    {
        events.ScheduleEvent(EVENT_MIND_FOG, 6s, 12s);
        events.ScheduleEvent(EVENT_UNRELENTING_AGONY, 10s);
        events.ScheduleEvent(EVENT_ABSORB_MAGIC, 20s);
    }

    // ----- the player she sits on -----
    // Never the one who holds her, never somebody who is half beaten already; a rider on a mount cannot be charmed
    Player* SelectHost()
    {
        std::vector<Player*> hosts;
        uint32 living = 0;
        Unit const* tank = me->GetVictim();
        me->GetMap()->DoForAllPlayers([&](Player* player)
        {
            if (!player->IsAlive() || player->IsGameMaster() || !player->IsWithinDist(me, ENSLAVE_RANGE))
                return;

            ++living;
            if (player != tank && !player->IsMounted() && !player->GetVehicle() && !player->IsVehicle() &&
                !player->IsCharmed() && player->GetHealthPct() >= ENSLAVE_LEAST_HEALTH)
                hosts.push_back(player);
        });

        return living < 2 || hosts.empty() ? nullptr : Acore::Containers::SelectRandomContainerElement(hosts);
    }

    bool Enslave()
    {
        Player* host = SelectHost();
        if (!host)
            return false;

        host->CastSpell(host, SPELL_ENSLAVE_VEHICLE, true);
        host->CastSpell(host, SPELL_ENSLAVE_BUFF, true);
        LimitAura(host, SPELL_ENSLAVE_VEHICLE, ENSLAVE_AURA_TIME);
        LimitAura(host, SPELL_ENSLAVE_BUFF, ENSLAVE_AURA_TIME);
        me->CastSpell(host, SPELL_ENSLAVE, true);
        _slaveGUID = host->GetGUID();
        if (!HasDifficultyAura(host, SPELL_ENSLAVE))
        {
            LeaveSlave();
            return false;
        }

        Talk(SAY_ENSLAVE);
        events.Reset();
        me->AttackStop();
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);

        scheduler.Schedule(500ms, [this](TaskContext context)
        {
            uint32 const limit = IsHeroic() ? ENSLAVE_CHECKS_HEROIC : ENSLAVE_CHECKS_NORMAL;
            if (context.GetRepeatCounter() < limit && HoldsSlave())
            {
                context.Repeat();
                return;
            }

            LeaveSlave();
            ScheduleSpells();
            events.ScheduleEvent(EVENT_ENSLAVE, 31s, 45s);
        });
        return true;
    }

    bool HoldsSlave()
    {
        Player* slave = ObjectAccessor::GetPlayer(*me, _slaveGUID);
        if (!slave || !slave->IsAlive() || slave->HealthBelowPct(50) || !HasDifficultyAura(slave, SPELL_ENSLAVE))
            return false;

        // Somebody must be there to set him free
        return CheckGroup(me, 100.0f).close >= 2;
    }

    // The spell goes first: with it she leaves his head and gives him back to himself. The core stops the server if a
    // player is given back while the one who charmed him still sits on him.
    void LeaveSlave()
    {
        if (_slaveGUID.IsEmpty())
            return;

        Player* slave = ObjectAccessor::GetPlayer(*me, _slaveGUID);
        _slaveGUID.Clear();
        if (slave)
        {
            RemoveDifficultyAura(slave, SPELL_ENSLAVE);
            slave->RemoveAurasDueToSpell(SPELL_ENSLAVE_BUFF);
            slave->RemoveAurasDueToSpell(SPELL_ENSLAVE_VEHICLE);
        }

        if (me->GetVehicle())
            me->ExitVehicle();
        BringToFloor(me, me->GetHomePosition());
        if (slave)
            BringToFloor(slave, me->GetHomePosition());

        me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        me->SetReactState(REACT_AGGRESSIVE);
        if (me->IsAlive() && me->IsEngaged())
            DoZoneInCombat();
    }

    ObjectGuid _slaveGUID;
};

// 45469 - Earth Shards
struct npc_tott_earth_shards : public TottHazardAI
{
    npc_tott_earth_shards(Creature* creature) : TottHazardAI(creature)
    {
        scheduler.Schedule(1ms, [this](TaskContext /*context*/)
        {
            DoCastSelf(SPELL_EARTH_SHARDS_AURA, true);
            me->DespawnOrUnsummon(5s);
        });
    }
};

// 40861 - Mind Fog
struct npc_tott_mind_fog : public TottHazardAI
{
    npc_tott_mind_fog(Creature* creature) : TottHazardAI(creature)
    {
        scheduler.Schedule(1ms, [this](TaskContext /*context*/)
        {
            DoCastSelf(SPELL_MIND_FOG_AURA, true);
            DoCastSelf(SPELL_MIND_FOG_VISUAL, true);
        });
        scheduler.Schedule(20s, [this](TaskContext /*context*/)
        {
            me->DespawnOrUnsummon();
        });
    }
};

// 76307, 91492 - Absorb Magic: what it swallows heals her, up to a limit for each cast
class spell_tott_absorb_magic : public AuraScript
{
    PrepareAuraScript(spell_tott_absorb_magic);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_ABSORB_MAGIC_HEAL });
    }

    void HandleAbsorb(AuraEffect* /*aurEff*/, DamageInfo& /*damageInfo*/, uint32& absorbAmount)
    {
        Unit* target = GetTarget();
        uint32 const limit = target->CountPctFromMaxHealth(
            target->GetMap()->IsHeroic() ? ABSORB_HEAL_HEROIC : ABSORB_HEAL_NORMAL);
        uint32 const heal = std::min(absorbAmount, limit > _healed ? limit - _healed : 0);
        if (!heal)
            return;

        _healed += heal;
        target->CastCustomSpell(SPELL_ABSORB_MAGIC_HEAL, SPELLVALUE_BASE_POINT0, int32(heal), target, true);
    }

    void Register() override
    {
        AfterEffectAbsorb += AuraEffectAbsorbFn(spell_tott_absorb_magic::HandleAbsorb, EFFECT_0);
    }

    uint32 _healed = 0;
};
}

void AddSC_boss_mindbender_ghursha()
{
    using namespace ThroneOfTheTides;
    using namespace ThroneOfTheTides::MindbenderGhursha;
    RegisterThroneOfTheTidesCreatureAI(boss_erunak_stonespeaker);
    RegisterThroneOfTheTidesCreatureAI(boss_mindbender_ghursha);
    RegisterThroneOfTheTidesCreatureAI(npc_tott_earth_shards);
    RegisterThroneOfTheTidesCreatureAI(npc_tott_mind_fog);
    RegisterSpellScript(spell_tott_absorb_magic);
}
