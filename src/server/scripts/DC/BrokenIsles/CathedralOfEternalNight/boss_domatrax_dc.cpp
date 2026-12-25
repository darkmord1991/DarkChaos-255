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
 * Cathedral of Eternal Night (map 1677): Domatrax, third boss, on top of the tower, and the Aegis of Aggramar.
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/CathedralEternalNight/boss_domatrax.cpp at d107da614).
 *
 *   boss_domatrax                      118804
 *   npc_cen_fel_portal                 118834
 *   npc_cen_aegis_of_aggramar          118884
 *   spell_cen_felsoul_cleave           236543
 *
 * What a bot has to do: kill the portals and what comes out of them. Chaotic Energy can be healed without the Aegis; a
 * bot that stands beside the Aegis is protected while the spell is being cast.
 *
 * DC deltas vs LegionCore:
 *   * He comes when a player takes the Aegis, or by himself when nobody does (instance script).
 *   * Chaotic Energy comes by the clock (33 seconds, then every 38), as an energy of 100 at three a second gave it.
 *   * The dome of the Aegis is counted here: 3.3.5 has no area that goes with a unit and shrinks. A playerbot gets it
 *     only while Chaotic Energy is being cast, because it takes three quarters of the damage of whoever stands in it.
 *   * No more than eight demons of the portals at a time.
 */

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "TemporarySummon.h"
#include "../../Pandaria/pandaria_script_helpers.h"
#include "cathedral_of_eternal_night_dc.h"
#include <algorithm>

namespace CathedralOfEternalNight::Domatrax
{
enum Texts
{
    SAY_INTRO                       = 0,
    SAY_AGGRO                       = 1,
    SAY_PORTALS                     = 2,        // to the raid warning
    SAY_PORTALS_TWO                 = 3,
    SAY_CHAOTIC_ENERGY_WARNING      = 4,
    SAY_CHAOTIC_ENERGY              = 5,
    SAY_DEATH                       = 6,

    // Aegis
    SAY_AEGIS_DEPLETED              = 0
};

enum Spells
{
    SPELL_ARRIVES                   = 241001,
    SPELL_FELSOUL_CLEAVE            = 236543,
    SPELL_CHAOTIC_ENERGY_VISUAL     = 239339,
    SPELL_CHAOTIC_ENERGY            = 234107,   // 236482 and 236551 by spell_cen_hits_with_second_spell
    SPELL_PORTALS_ONE               = 235822,
    SPELL_PORTALS_TWO               = 235862,
    SPELL_FRENZY                    = 243157,
    SPELL_STEAL_AEGIS               = 241382,

    // Portals
    SPELL_PORTAL_ONE                = 235827,
    SPELL_PORTAL_TWO                = 235881,
    SPELL_APPROACHING_DOOM          = 241622,   // Mythic

    // Aegis
    SPELL_AEGIS_WAITS               = 144373,
    SPELL_AEGIS_DOME                = 239350,
    SPELL_AEGIS_PROTECTION          = 238410
};

enum Events
{
    EVENT_FELSOUL_CLEAVE            = 1,
    EVENT_CHAOTIC_ENERGY
};

// Two neighbouring ones open at a time.
Position const PortalPositions[] =
{
    { -519.670f, 2548.22f, 533.94f, 3.94f },
    { -522.056f, 2504.01f, 533.94f, 2.24f },
    { -564.170f, 2503.62f, 533.94f, 0.77f },
    { -561.850f, 2549.77f, 533.94f, 5.45f }
};

std::size_t const MaxDemons = 8;
float const AegisRadius = 6.0f;
int32 const AegisPower = 100;
float const CleaveReach = 20.0f;

// 118804 - Domatrax
struct boss_domatrax : public BossAI
{
    boss_domatrax(Creature* creature) : BossAI(creature, DATA_DOMATRAX) { }

    void Reset() override
    {
        _Reset();
        _wave = 0;
        DCCathedral::Conceal(me);
        instance->SetData(DATA_DOMATRAX_GONE, 0);

        ScheduleHealthCheckEvent(90, [this] { OpenPortals(SPELL_PORTALS_ONE); }, false);
        ScheduleHealthCheckEvent(50, [this] { OpenPortals(SPELL_PORTALS_TWO); }, false);
        ScheduleHealthCheckEvent(25, [this] { DoCastSelf(SPELL_FRENZY, true); });
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_APPEAR)
            return;

        // Bots walk up to his place and strike before he is there. Then he only has to come out: hidden and passive he
        // would stay out of reach for everybody but the one who struck.
        if (me->IsInCombat())
        {
            DCCathedral::Reveal(me);
            return;
        }

        me->SetVisible(true);
        DoCastSelf(SPELL_ARRIVES, true);

        scheduler.CancelAll();
        scheduler.Schedule(1s, [this](TaskContext const& /*context*/)
        {
            DCPandaria::SayIfText(me, SAY_INTRO);
        });

        scheduler.Schedule(3s, [this](TaskContext const& /*context*/)
        {
            DCCathedral::Reveal(me);
        });

        // He looks for somebody for a minute, then the Aegis waits again.
        scheduler.Schedule(6s, [this](TaskContext context)
        {
            if (me->IsInCombat())
                return;

            if (Player* player = me->SelectNearestPlayer(60.0f))
                if (DCCathedral::IsFighter(player))
                {
                    AttackStart(player);
                    return;
                }

            if (context.GetRepeatCounter() < 30)
                context.Repeat(2s);
            else
                Reset();
        });
    }

    void JustEngagedWith(Unit* who) override
    {
        _JustEngagedWith(who);
        DCPandaria::SayIfText(me, SAY_AGGRO);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        DCCathedral::SendAction(instance->GetCreature(DATA_AEGIS_OF_DOMATRAX), ACTION_AEGIS_PROTECTS);

        events.ScheduleEvent(EVENT_FELSOUL_CLEAVE, 8s);
        events.ScheduleEvent(EVENT_CHAOTIC_ENERGY, 33s);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        BossAI::EnterEvadeMode(why);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        DCPandaria::SayIfText(me, SAY_DEATH);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);

        if (Creature* aegis = instance->GetCreature(DATA_AEGIS_OF_DOMATRAX))
        {
            me->CastSpell(aegis, SPELL_STEAL_AEGIS, true);
            DCCathedral::SendAction(aegis, ACTION_AEGIS_STOLEN);
        }
    }

    // What steps out of a portal belongs to him, so that a wipe takes it away.
    void SendDemon(Creature* portal, uint32 entry)
    {
        std::size_t demons = 0;
        for (ObjectGuid const& guid : summons)
            if (Creature const* summon = ObjectAccessor::GetCreature(*me, guid))
                if (summon->IsAlive() && summon->GetEntry() != NPC_FEL_PORTAL)
                    ++demons;

        if (me->IsInCombat() && demons < MaxDemons)
            me->SummonCreature(entry, portal->GetPosition(), TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5 * IN_MILLISECONDS);
    }

    uint8 GetWave() const { return _wave; }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
        {
            if (!me->IsInEvadeMode())
                scheduler.Update(diff);
            return;
        }

        scheduler.Update(diff);
        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (uint32 const eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_FELSOUL_CLEAVE:
                    if (Unit* victim = me->GetVictim())
                        DCCathedral::FaceNow(me, victim);
                    DoCastVictim(SPELL_FELSOUL_CLEAVE);
                    events.Repeat(18s);
                    break;
                case EVENT_CHAOTIC_ENERGY:
                    DCPandaria::SayIfText(me, SAY_CHAOTIC_ENERGY_WARNING);
                    DCPandaria::SayIfText(me, SAY_CHAOTIC_ENERGY);
                    DoCastSelf(SPELL_CHAOTIC_ENERGY_VISUAL, true);
                    DoCastAOE(SPELL_CHAOTIC_ENERGY);
                    events.Repeat(38s);
                    break;
                default:
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

private:
    void OpenPortals(uint32 spellId)
    {
        ++_wave;
        DoCastSelf(spellId, true);
        DCPandaria::SayIfText(me, SAY_PORTALS);
        if (_wave == 2)
            DCPandaria::SayIfText(me, SAY_PORTALS_TWO);

        std::size_t const first = urand(0, uint32(std::size(PortalPositions) - 1));
        for (std::size_t i = 0; i < 2; ++i)
            me->SummonCreature(NPC_FEL_PORTAL, PortalPositions[(first + i) % std::size(PortalPositions)],
                TEMPSUMMON_CORPSE_TIMED_DESPAWN, 2 * IN_MILLISECONDS);
    }

    uint8 _wave = 0;
};

// 118834 - Fel Portal Guardian: a demon every fifteen seconds until it is destroyed.
struct npc_cen_fel_portal : public ScriptedAI
{
    npc_cen_fel_portal(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetControlled(true, UNIT_STATE_ROOT);
    }

    void AttackStart(Unit* /*who*/) override { }

    void IsSummonedBy(WorldObject* summoner) override
    {
        Creature* creature = summoner ? summoner->ToCreature() : nullptr;
        boss_domatrax* boss = creature ? CAST_AI(boss_domatrax, creature->AI()) : nullptr;
        if (!boss)
            return;

        _boss = creature->GetGUID();
        bool const mythic = GetDifficulty() == DUNGEON_DIFFICULTY_EPIC;
        uint32 const demon = boss->GetWave() < 2 ? NPC_PORTAL_IMP : mythic ? NPC_PORTAL_SHIVARRA : NPC_PORTAL_FELGUARD;
        DoCastSelf(boss->GetWave() < 2 ? SPELL_PORTAL_ONE : SPELL_PORTAL_TWO, true);

        if (mythic)
            scheduler.Schedule(1s, [this](TaskContext const& /*context*/)
            {
                DoCastSelf(SPELL_APPROACHING_DOOM);
            });

        scheduler.Schedule(5s, [this, demon, mythic](TaskContext context)
        {
            if (Creature* domatrax = ObjectAccessor::GetCreature(*me, _boss))
                if (boss_domatrax* ai = CAST_AI(boss_domatrax, domatrax->AI()))
                    ai->SendDemon(me, demon);
            context.Repeat(mythic ? 10s : 15s);
        });
    }

    void JustSummoned(Creature* summon) override
    {
        // The Searing Overfiend: it has to go with the fight.
        if (Creature* domatrax = ObjectAccessor::GetCreature(*me, _boss))
            if (domatrax->IsAIEnabled)
                domatrax->AI()->JustSummoned(summon);
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }

private:
    ObjectGuid _boss;
};

// 118884 - The Aegis of Aggramar: taking it calls Domatrax, and its dome protects while he is fought.
struct npc_cen_aegis_of_aggramar : public ScriptedAI
{
    npc_cen_aegis_of_aggramar(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetImmuneToAll(true);

        if (_instance && _instance->GetBossState(DATA_DOMATRAX) == DONE)
            me->SetVisible(false);
        else
            DoAction(ACTION_AEGIS_WAITS);
    }

    void AttackStart(Unit* /*who*/) override { }

    void sGossipHello(Player* player) override
    {
        CloseGossipMenuFor(player);
        if (_instance && me->HasNpcFlag(UNIT_NPC_FLAG_GOSSIP))
            _instance->SetData(DATA_START_DOMATRAX, 1);
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_AEGIS_WAITS:
                StopProtecting();
                me->SetNpcFlag(UNIT_NPC_FLAG_GOSSIP);
                me->AddAura(SPELL_AEGIS_WAITS, me);
                break;
            case ACTION_AEGIS_TAKEN:
                me->RemoveNpcFlag(UNIT_NPC_FLAG_GOSSIP);
                me->RemoveAurasDueToSpell(SPELL_AEGIS_WAITS);
                break;
            case ACTION_AEGIS_PROTECTS:
                DoAction(ACTION_AEGIS_TAKEN);
                _power = AegisPower;
                me->AddAura(SPELL_AEGIS_DOME, me);
                scheduler.CancelAll();
                scheduler.Schedule(1s, [this](TaskContext context)
                {
                    Protect();
                    if (_power > 0)
                        context.Repeat(1s);
                });
                break;
            case ACTION_AEGIS_CLEAVED:
                if (_power > 0)
                    Drain(AegisPower / 2);
                break;
            case ACTION_AEGIS_STOLEN:
                StopProtecting();
                me->DespawnOrUnsummon(4s, 24h);
                break;
            default:
                break;
        }
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }

private:
    void Protect()
    {
        Creature const* domatrax = _instance ? _instance->GetCreature(DATA_DOMATRAX) : nullptr;
        Spell const* spell = domatrax ? domatrax->GetCurrentSpell(CURRENT_GENERIC_SPELL) : nullptr;
        bool const chaos = spell && spell->GetSpellInfo()->Id == SPELL_CHAOTIC_ENERGY;
        float const radius = AegisRadius * _power / AegisPower;

        int32 inside = 0;
        for (auto const& ref : me->GetMap()->GetPlayers())
        {
            Player* player = ref.GetSource();
            if (!DCCathedral::IsFighter(player) || !player->IsWithinDist2d(me, radius)
                || (!chaos && DCCathedral::IsBot(player)))
                continue;

            ++inside;
            if (Aura* aura = me->AddAura(SPELL_AEGIS_PROTECTION, player))
            {
                aura->SetMaxDuration(1500);
                aura->SetDuration(1500);
            }
        }

        if (inside)
            Drain(inside);
    }

    void Drain(int32 amount)
    {
        _power = std::max(0, _power - amount);
        if (_power)
            return;

        DCPandaria::SayIfText(me, SAY_AEGIS_DEPLETED);
        StopProtecting();
    }

    void StopProtecting()
    {
        _power = 0;
        scheduler.CancelAll();
        me->RemoveAurasDueToSpell(SPELL_AEGIS_DOME);
    }

    InstanceScript* _instance;
    int32 _power = 0;
};

// 236543 - Felsoul Cleave takes half of the Aegis' power when it goes over it.
class spell_cen_felsoul_cleave : public SpellScript
{
    PrepareSpellScript(spell_cen_felsoul_cleave);

    void HandleAfterCast()
    {
        Unit* caster = GetCaster();
        InstanceScript* instance = caster->GetInstanceScript();
        Creature* aegis = instance ? instance->GetCreature(DATA_AEGIS_OF_DOMATRAX) : nullptr;
        if (aegis && caster->IsWithinDist2d(aegis, CleaveReach) && caster->HasInArc(float(M_PI) / 4.0f, aegis))
            DCCathedral::SendAction(aegis, ACTION_AEGIS_CLEAVED);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_cen_felsoul_cleave::HandleAfterCast);
    }
};
}

using namespace CathedralOfEternalNight;
using namespace CathedralOfEternalNight::Domatrax;

void AddSC_boss_domatrax_dc()
{
    RegisterCENCreatureAI(boss_domatrax);
    RegisterCENCreatureAI(npc_cen_fel_portal);
    RegisterCENCreatureAI(npc_cen_aegis_of_aggramar);
    RegisterSpellScript(spell_cen_felsoul_cleave);
}
