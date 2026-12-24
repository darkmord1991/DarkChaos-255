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
 * Neltharion's Lair (map 1458): Dargrul the Underking.
 *
 * Follows boss_dargrul_the_underking.cpp of LegionCore Reforged (GPL-2.0-or-later like TrinityCore, on which it rests).
 *
 *   boss_dargrul_the_underking_dc      creature 91007
 *   npc_nl_molten_charskin             creature 101476
 *   npc_nl_crystal_wall                creature 101593
 *   npc_nl_lava_geyser                 creature 108926
 *   spell_nl_magma_wave                spells 200404, 217090
 *   spell_nl_landslide                 spell 200721
 *
 * DC deltas vs Reforged:
 *   * Magma Wave comes by time, every 64 seconds: a creature has no energy on 3.3.5. A crystal between him and a player
 *     shields; a bot, which would never hide, counts as shielded as long as a crystal stands. At the end the crystals
 *     break.
 *   * A crystal is the creature itself with its look; Legion puts a wall object there. It stuns a Charskin that comes
 *     within three yards.
 *   * Landslide: twelve bursts along a line instead of a hundred. Nobody is struck twice by the same one.
 *   * The Charskin hunts a player, but a bot only through the one who holds Dargrul: bots do not run from it.
 *   * The second blow of Molten Crash, for tanks without active mitigation, is left out.
 *   * Heroic: four geysers at most.
 */

#include "Containers.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "neltharions_lair_dc.h"
#include <algorithm>

namespace NeltharionsLair::Dargrul
{
enum Texts
{
    SAY_AGGRO                       = 0,
    EMOTE_MAGMA_WAVE                = 1,
    SAY_DEATH                       = 2,

    EMOTE_CRYSTAL_CRACKED           = 0
};

enum Spells
{
    SPELL_MAGMA_SCULPTOR            = 200637,
    SPELL_LANDSLIDE                 = 200700,
    SPELL_LANDSLIDE_BURST           = 200722,
    SPELL_MOLTEN_CRASH              = 200732,
    SPELL_CRYSTAL_SPIKES            = 200551,
    SPELL_CRYSTAL_SPIKES_ERUPT      = 200338,
    SPELL_MAGMA_WAVE                = 200404,
    SPELL_MAGMA_WAVE_PULSE          = 217090,
    SPELL_MAGMA_BREAKER             = 209930,

    // Heroic
    SPELL_LAVA_GEYSER_SUMMON        = 216373,
    SPELL_LAVA_GEYSER               = 216385,
    SPELL_FLAME_GOUT_ERUPTS         = 216375,
    SPELL_FLAME_GOUT                = 216376,
    SPELL_RISING_INFERNO            = 216369,

    SPELL_CRYSTAL_BLOCKER           = 200367,
    SPELL_CRYSTAL_CRACKED           = 200672
};

enum Events
{
    EVENT_MAGMA_SCULPTOR            = 1,
    EVENT_LANDSLIDE,
    EVENT_MOLTEN_CRASH,
    EVENT_CRYSTAL_SPIKES,
    EVENT_MAGMA_WAVE,
    EVENT_LAVA_GEYSER,
    EVENT_MAGMA_BREAKER
};

uint8 const LandslideBursts         = 12;
float const LandslideStep           = 5.0f;
float const CaveFloorLimit          = -200.0f;      // the way up out of his hall
uint8 const MaxGeysers              = 4;

struct boss_dargrul_the_underking_dc : public NLBossAI
{
    boss_dargrul_the_underking_dc(Creature* creature) : NLBossAI(creature, DATA_DARGRUL, 75.0f) { }

    void ResetFight() override
    {
        _pulse = 0;
        _struck.clear();
    }

    void StartFight(Unit* /*who*/) override
    {
        SayToMap(me, SAY_AGGRO);
        events.ScheduleEvent(EVENT_CRYSTAL_SPIKES, 6s);
        events.ScheduleEvent(EVENT_MAGMA_SCULPTOR, 10s);
        events.ScheduleEvent(EVENT_LANDSLIDE, 16s);
        events.ScheduleEvent(EVENT_MAGMA_WAVE, 64s);
        if (IsHeroic())
            events.ScheduleEvent(EVENT_MAGMA_BREAKER, 2s);
    }

    void EndFight() override
    {
        SayToMap(me, SAY_DEATH);
    }

    // One Landslide strikes a unit once: true for the first burst that reaches it.
    bool StrikesFirst(ObjectGuid const& guid)
    {
        if (std::find(_struck.begin(), _struck.end(), guid) != _struck.end())
            return false;

        _struck.push_back(guid);
        return true;
    }

    // Behind a crystal nobody is burnt.
    bool IsShielded(Unit const* unit)
    {
        for (ObjectGuid const& guid : summons)
        {
            Creature const* crystal = ObjectAccessor::GetCreature(*me, guid);
            if (!crystal || crystal->GetEntry() != NPC_CRYSTAL_WALL || !crystal->IsAlive())
                continue;

            if (IsBot(unit) || crystal->IsInBetween(me, unit, 4.0f))
                return true;
        }

        return false;
    }

    void OnSpellCast(SpellInfo const* spellInfo) override
    {
        NLBossAI::OnSpellCast(spellInfo);

        switch (spellInfo->Id)
        {
            case SPELL_CRYSTAL_SPIKES:
                me->CastSpell(_spikes.GetPositionX(), _spikes.GetPositionY(), _spikes.GetPositionZ(),
                    SPELL_CRYSTAL_SPIKES_ERUPT, true);
                break;
            case SPELL_LANDSLIDE:
                Landslide();
                events.ScheduleEvent(EVENT_MOLTEN_CRASH, 2s);
                break;
            case SPELL_MAGMA_WAVE:
                summons.DespawnEntry(NPC_CRYSTAL_WALL);
                if (IsHeroic())
                    events.ScheduleEvent(EVENT_LAVA_GEYSER, 2s);
                break;
            default:
                break;
        }
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_MAGMA_SCULPTOR:
                DoCastSelf(SPELL_MAGMA_SCULPTOR);
                events.ScheduleEvent(EVENT_MAGMA_SCULPTOR, 70s);
                break;
            case EVENT_LANDSLIDE:
                if (Unit* victim = me->GetVictim())
                {
                    FaceNow(me, victim);
                    _struck.clear();
                    DoCast(victim, SPELL_LANDSLIDE);
                }
                events.ScheduleEvent(EVENT_LANDSLIDE, 16s);
                break;
            case EVENT_MOLTEN_CRASH:
                DoCastVictim(SPELL_MOLTEN_CRASH);
                break;
            case EVENT_CRYSTAL_SPIKES:
                // They come out where the target stood when the cast began.
                if (Unit* target = RandomTarget(60.0f))
                {
                    _spikes = target->GetPosition();
                    DoCastSelf(SPELL_CRYSTAL_SPIKES);
                }
                events.ScheduleEvent(EVENT_CRYSTAL_SPIKES, 22s);
                break;
            case EVENT_MAGMA_WAVE:
                SayToMap(me, EMOTE_MAGMA_WAVE);
                _pulse = 0;
                DoCastSelf(SPELL_MAGMA_WAVE);
                events.ScheduleEvent(EVENT_MAGMA_WAVE, 64s);
                break;
            case EVENT_LAVA_GEYSER:
                if (Count(NPC_LAVA_GEYSER) < MaxGeysers)
                    DoCastSelf(SPELL_LAVA_GEYSER_SUMMON);
                break;
            case EVENT_MAGMA_BREAKER:
                if (me->isMoving())
                    if (Unit* target = RandomTarget(100.0f, true))
                        DoCast(target, SPELL_MAGMA_BREAKER, true);
                events.ScheduleEvent(EVENT_MAGMA_BREAKER, 2s);
                break;
            default:
                break;
        }
    }

    void UpdateAI(uint32 diff) override
    {
        if (me->IsInCombat() && !me->IsInEvadeMode() && me->GetPositionZ() > CaveFloorLimit)
        {
            EnterEvadeMode(EVADE_REASON_BOUNDARY);
            return;
        }

        // The wave burns every two seconds while he readies it.
        Spell const* spell = me->GetCurrentSpell(CURRENT_GENERIC_SPELL);
        if (spell && spell->GetSpellInfo()->Id == SPELL_MAGMA_WAVE)
        {
            _pulse += diff;
            if (_pulse >= 2000)
            {
                _pulse -= 2000;
                DoCastSelf(SPELL_MAGMA_WAVE_PULSE, true);
            }
        }

        NLBossAI::UpdateAI(diff);
    }

private:
    uint32 Count(uint32 entry) const
    {
        uint32 count = 0;
        for (ObjectGuid const& guid : summons)
            if (guid.GetEntry() == entry)
                ++count;
        return count;
    }

    void Landslide()
    {
        for (uint8 i = 1; i <= LandslideBursts; ++i)
        {
            Position const spot = me->GetNearPosition(LandslideStep * i, 0.0f);
            me->CastSpell(spot.GetPositionX(), spot.GetPositionY(), spot.GetPositionZ(), SPELL_LANDSLIDE_BURST, true);
        }

        // It breaks the crystals on its way.
        std::vector<Creature*> broken;
        for (ObjectGuid const& guid : summons)
            if (Creature* crystal = ObjectAccessor::GetCreature(*me, guid))
                if (crystal->GetEntry() == NPC_CRYSTAL_WALL &&
                    me->isInFrontInMap(crystal, 60.0f, float(M_PI) / 12.0f))
                    broken.push_back(crystal);
        for (Creature* crystal : broken)
            crystal->DespawnOrUnsummon(300ms);
    }

    Position _spikes;
    std::vector<ObjectGuid> _struck;
    uint32 _pulse = 0;
};

// It hunts one player for ten seconds, then another one. On normal the ground breaks under its steps, on Heroic it
// grows faster and stronger with every second.
struct npc_nl_molten_charskin : public ScriptedAI
{
    npc_nl_molten_charskin(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoZoneInCombat();
        if (IsHeroic())
            DoCastSelf(SPELL_RISING_INFERNO, true);
        _hunt = 2000;
    }

    void SpellHit(Unit* /*caster*/, SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id == SPELL_CRYSTAL_CRACKED)
            SayToMap(me, EMOTE_CRYSTAL_CRACKED);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        if (_hunt <= diff)
        {
            _hunt = 10000;
            ChooseTarget();
        }
        else
            _hunt -= diff;

        if (_step <= diff)
        {
            _step = 2000;
            if (!IsHeroic() && me->isMoving())
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 100.0f, true))
                    DoCast(target, SPELL_MAGMA_BREAKER, true);
        }
        else
            _step -= diff;

        DoMeleeAttackIfReady();
    }

private:
    void ChooseTarget()
    {
        InstanceScript* instance = me->GetInstanceScript();
        Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 100.0f, true);
        if (target && IsBot(target) && instance)
            if (Creature* dargrul = instance->GetCreature(DATA_DARGRUL))
                if (Unit* tank = dargrul->GetVictim())
                    target = tank;

        if (!target)
            return;

        if (Aura* mark = me->AddAura(SPELL_BURNING_HATRED, target))
        {
            mark->SetMaxDuration(10000);
            mark->SetDuration(10000);
        }
        me->GetThreatMgr().FixateTarget(target);
    }

    uint32 _hunt = 2000;
    uint32 _step = 2000;
};

struct npc_nl_crystal_wall : public ScriptedAI
{
    npc_nl_crystal_wall(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatMovement(false);
    }

    void InitializeAI() override
    {
        ScriptedAI::InitializeAI();
        DoCastSelf(SPELL_CRYSTAL_BLOCKER, true);
    }

    void UpdateAI(uint32 diff) override
    {
        if (_isBroken)
            return;

        if (_look > diff)
        {
            _look -= diff;
            return;
        }

        _look = 400;
        Creature* charskin = me->FindNearestCreature(NPC_MOLTEN_CHARSKIN, 3.0f);
        if (!charskin || charskin->HasAura(SPELL_CRYSTAL_CRACKED))
            return;

        _isBroken = true;
        charskin->CastSpell(charskin, SPELL_CRYSTAL_CRACKED, true);
        me->DespawnOrUnsummon(300ms);
    }

private:
    uint32 _look = 1000;
    bool _isBroken = false;
};

struct npc_nl_lava_geyser : public ScriptedAI
{
    npc_nl_lava_geyser(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatMovement(false);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        me->CastSpell(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ(), SPELL_LAVA_GEYSER, true);
    }

    void UpdateAI(uint32 diff) override
    {
        if (_gout > diff)
        {
            _gout -= diff;
            return;
        }

        _gout = 5000;
        DoCastSelf(SPELL_FLAME_GOUT_ERUPTS, true);

        std::vector<Player*> players = LivingPlayers(me->GetMap());
        std::erase_if(players, [this](Player const* player)
        {
            return !player->IsWithinDist3d(me, 70.0f);
        });
        Acore::Containers::RandomResize(players, 2);
        for (Player* player : players)
            DoCast(player, SPELL_FLAME_GOUT, true);
    }

private:
    uint32 _gout = 5000;
};

// 200404, 217090 - Magma Wave: not behind a crystal
class spell_nl_magma_wave : public SpellScript
{
    PrepareSpellScript(spell_nl_magma_wave);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        Creature* caster = GetCaster()->ToCreature();
        if (!caster || caster->GetEntry() != NPC_DARGRUL || !caster->IsAIEnabled)
            return;

        boss_dargrul_the_underking_dc* dargrul = dynamic_cast<boss_dargrul_the_underking_dc*>(caster->AI());
        if (!dargrul)
            return;

        targets.remove_if([dargrul](WorldObject* object)
        {
            Unit const* unit = object->ToUnit();
            return !unit || dargrul->IsShielded(unit);
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_nl_magma_wave::FilterTargets, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

// 200721 - Landslide: the bursts of one line overlap
class spell_nl_landslide : public SpellScript
{
    PrepareSpellScript(spell_nl_landslide);

    bool Load() override
    {
        return GetCaster()->IsCreature();
    }

    void HandleDamage(SpellEffIndex /*effIndex*/)
    {
        Unit* target = GetHitUnit();
        boss_dargrul_the_underking_dc* dargrul =
            dynamic_cast<boss_dargrul_the_underking_dc*>(GetCaster()->ToCreature()->AI());
        _isFirst = !dargrul || !target || dargrul->StrikesFirst(target->GetGUID());
        if (!_isFirst)
            SetHitDamage(0);
    }

    void HandleKnockBack(SpellEffIndex effIndex)
    {
        if (!_isFirst)
            PreventHitDefaultEffect(effIndex);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_nl_landslide::HandleDamage, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
        OnEffectHitTarget += SpellEffectFn(spell_nl_landslide::HandleKnockBack, EFFECT_1, SPELL_EFFECT_KNOCK_BACK);
    }

    bool _isFirst = true;
};
}

void AddSC_boss_dargrul_the_underking_dc()
{
    using namespace NeltharionsLair;
    using namespace NeltharionsLair::Dargrul;

    RegisterNLCreatureAI(boss_dargrul_the_underking_dc);
    RegisterNLCreatureAI(npc_nl_molten_charskin);
    RegisterNLCreatureAI(npc_nl_crystal_wall);
    RegisterNLCreatureAI(npc_nl_lava_geyser);
    RegisterSpellScript(spell_nl_magma_wave);
    RegisterSpellScript(spell_nl_landslide);
}
