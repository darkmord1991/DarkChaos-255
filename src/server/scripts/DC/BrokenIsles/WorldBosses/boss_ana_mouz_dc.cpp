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
 * Ana-Mouz (109943), the mother of the imps, in the south of Suramar. Journal encounter 1790, quest 43512.
 *
 * Ported from the LegionCore 7.3.5 scripts (zone_suramar.cpp and world_boss_ana_mouz.cpp, TrinityCore based).
 *
 * Geysers break out under the players for ten seconds. Impish Flames double the next ones for half a minute, so two
 * tanks take turns. Her breath leaves a cloud and four imps behind. Mother's Embrace is magic to be dispelled within
 * six seconds; else the player fights for her until the raid has beaten the love out of them.
 *
 *   boss_ana_mouz_dc                109943
 *   npc_ana_mouz_imp_dc             109948
 *   spell_ana_mouz_embrace_dc       219045 (+ aura)
 */

#include "CreatureScript.h"
#include "legion_world_bosses_dc.h"

using namespace DCLegionWB;

namespace
{
enum AnaMouzSpells
{
    SPELL_FEL_GEYSER            = 218823,
    SPELL_FEL_GEYSER_MARK       = 218872,
    SPELL_FEL_GEYSER_HIT        = 226018,
    SPELL_IMPISH_FLAMES         = 218888,
    SPELL_GASEOUS_BREATH        = 219254,
    SPELL_GASEOUS_CLOUD         = 219257,
    SPELL_MOTHERS_EMBRACE       = 219045,
    SPELL_MOTHERS_EMBRACE_CHARM = 219068,

    SPELL_IMP_FIRE_BOLT         = 203368
};

enum AnaMouzEvents
{
    EVENT_FEL_GEYSER            = 1,
    EVENT_IMPISH_FLAMES,
    EVENT_GASEOUS_BREATH,
    EVENT_MOTHERS_EMBRACE,
    EVENT_FIRE_BOLT
};

constexpr float FightRange = 60.0f;

constexpr uint32 Geysers = 20;
constexpr Milliseconds GeyserPause = 500ms;
constexpr Milliseconds GeyserTime = 1500ms;
constexpr float GeyserRadius = 3.0f;
constexpr float GeyserSpread = 6.0f;

constexpr Milliseconds BreathCastTime = 2s;
constexpr float BreathSpeed = 40.0f;                // yards in a second
constexpr float CloudRadius = 8.0f;
constexpr uint32 ImpsAtOnce = 4;

constexpr std::size_t EmbracesAtMost = 3;
constexpr std::size_t PlayersPerEmbrace = 5;
}

struct boss_ana_mouz_dc : public LegionBossAI
{
    boss_ana_mouz_dc(Creature* creature) : LegionBossAI(creature) { }

    void StartBoss() override
    {
        events.ScheduleEvent(EVENT_FEL_GEYSER, 4s);
        events.ScheduleEvent(EVENT_GASEOUS_BREATH, 12s);
        events.ScheduleEvent(EVENT_MOTHERS_EMBRACE, 31s);
    }

    void EndFight(bool /*won*/) override
    {
        RemoveAuraNear(me, 200.0f, { SPELL_MOTHERS_EMBRACE_CHARM, SPELL_MOTHERS_EMBRACE });
    }

    void RunEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_FEL_GEYSER:
                DoCastSelf(SPELL_FEL_GEYSER);
                events.ScheduleEvent(EVENT_IMPISH_FLAMES, 3s);
                events.ScheduleEvent(EVENT_FEL_GEYSER, 22s);
                break;
            case EVENT_IMPISH_FLAMES:
                if (Unit* victim = me->GetVictim())
                    aimed.Start(me, victim, SPELL_IMPISH_FLAMES);
                break;
            case EVENT_GASEOUS_BREATH:
                if (Player* player = PickFighter(me, FightRange))
                {
                    _cloudAt = player->GetPosition();
                    if (me->CastSpell(_cloudAt.GetPositionX(), _cloudAt.GetPositionY(), _cloudAt.GetPositionZ(),
                        SPELL_GASEOUS_BREATH, false) == SPELL_CAST_OK)
                        MarkAt(me, _cloudAt, CloudRadius, BreathCastTime + FlightTime(me, _cloudAt, BreathSpeed),
                            SPELL_FEL_GEYSER_MARK);
                }
                events.ScheduleEvent(EVENT_GASEOUS_BREATH, 31s);
                break;
            case EVENT_MOTHERS_EMBRACE:
                DoCastSelf(SPELL_MOTHERS_EMBRACE);
                events.ScheduleEvent(EVENT_MOTHERS_EMBRACE, 65s);
                break;
            default:
                break;
        }
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        if (spell->Id == SPELL_FEL_GEYSER)
            Erupt();
        else if (spell->Id == SPELL_GASEOUS_BREATH)
            LaterInFight(me, FlightTime(me, _cloudAt, BreathSpeed), [where = _cloudAt](Creature* anaMouz)
            {
                CastAt(anaMouz, where, SPELL_GASEOUS_CLOUD);
                float const first = RandomAngle();
                for (uint32 i = 0; i < ImpsAtOnce; ++i)
                    anaMouz->SummonCreature(NPC_ANA_MOUZ_IMP,
                        PointFrom(where, CloudRadius / 2.0f, first + float(i) * float(M_PI) / 2.0f),
                        TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5 * IN_MILLISECONDS);
            });
    }

private:
    // One geyser every half second under or near one of the players.
    void Erupt()
    {
        Pulse(me, GeyserPause, [left = Geysers](Unit* unit) mutable
        {
            Creature* anaMouz = unit->ToCreature();
            if (!anaMouz->IsAlive() || !anaMouz->IsInCombat())
                return false;

            if (Player* player = PickFighter(anaMouz, FightRange))
                StrikeAt(anaMouz, GroundPoint(player, frand(0.0f, GeyserSpread), RandomAngle()), GeyserRadius,
                    GeyserTime, SPELL_FEL_GEYSER_MARK, SPELL_FEL_GEYSER_HIT);

            return --left > 0;
        });
    }

    Position _cloudAt;
};

struct npc_ana_mouz_imp_dc : public BossAddAI
{
    npc_ana_mouz_imp_dc(Creature* creature) : BossAddAI(creature) { }

    void StartAdd(Creature* /*boss*/) override
    {
        events.ScheduleEvent(EVENT_FIRE_BOLT, 1s, 3s);
    }

    void RunEvent(uint32 eventId, Creature* /*boss*/) override
    {
        if (eventId != EVENT_FIRE_BOLT)
            return;

        DoCastVictim(SPELL_IMP_FIRE_BOLT);
        events.ScheduleEvent(EVENT_FIRE_BOLT, 3s, 4s);
    }
};

// 219045 - Mother's Embrace: on some of those who fight her, not on her victim and not on a tank
class spell_ana_mouz_embrace_dc : public SpellScript
{
    PrepareSpellScript(spell_ana_mouz_embrace_dc);

    bool Validate(SpellInfo const* /*spell*/) override
    {
        return ValidateSpellInfo({ SPELL_MOTHERS_EMBRACE_CHARM });
    }

    void SelectTargets(std::list<WorldObject*>& targets)
    {
        targets.clear();
        Creature* boss = BossOf(GetCaster());
        if (!boss)
            return;

        std::size_t const fighters = FightersNear(boss, boss, FightRange).size();
        std::size_t const count = std::min(fighters / PlayersPerEmbrace, EmbracesAtMost);
        for (Player* player : PickFighters(boss, FightRange, count))
            if (player != boss->GetVictim() && !player->GetTransport())
                targets.push_back(player);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_ana_mouz_embrace_dc::SelectTargets,
            EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

class spell_ana_mouz_embrace_dc_aura : public AuraScript
{
    PrepareAuraScript(spell_ana_mouz_embrace_dc_aura);

    // Nobody has dispelled it: the player is hers, until half of their health is gone (or a quarter of it, for one who
    // is low already).
    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Unit* target = GetTarget();
        Unit* caster = GetCaster();
        if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_EXPIRE || !caster || !caster->IsAlive() ||
            !caster->IsInCombat() || !target->IsAlive() || target == caster->GetVictim())
            return;

        caster->CastSpell(target, SPELL_MOTHERS_EMBRACE_CHARM, true);
        float const freeBelow = std::min(50.0f, target->GetHealthPct() - 25.0f);
        Pulse(target, 500ms, [freeBelow](Unit* charmed)
        {
            if (!charmed->HasAura(SPELL_MOTHERS_EMBRACE_CHARM))
                return false;

            if (charmed->GetHealthPct() >= freeBelow)
                return true;

            charmed->RemoveAurasDueToSpell(SPELL_MOTHERS_EMBRACE_CHARM);
            return false;
        });
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_ana_mouz_embrace_dc_aura::HandleRemove, EFFECT_0,
            SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

void AddSC_boss_ana_mouz_dc()
{
    RegisterCreatureAI(boss_ana_mouz_dc);
    RegisterCreatureAI(npc_ana_mouz_imp_dc);
    RegisterSpellAndAuraScriptPair(spell_ana_mouz_embrace_dc, spell_ana_mouz_embrace_dc_aura);
}
