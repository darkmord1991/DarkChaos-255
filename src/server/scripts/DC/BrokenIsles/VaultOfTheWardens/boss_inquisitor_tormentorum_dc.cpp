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
 * Vault of the Wardens: Inquisitor Tormentorum (map 1493).
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/VaultoftheWardens/boss_inquisitor_tormentorum.cpp).
 * LegionCore is GPL-2.0-or-later.
 *
 *   boss_inquisitor_tormentorum_dc     creature 96015
 *   spell_votw_sapped_soul             spell 200904
 *   spell_votw_corrupted_touch         spell 206019
 *
 * DC deltas vs LegionCore:
 *   * Sap Soul can be interrupted, as in the live game. Only when he finishes it are the souls sapped.
 *   * The teleport is the script's; its spell shows it and shields him for six seconds (ten in the live game), which is
 *     as long as he needs to open the cells.
 *   * Which two of the four cell blocks he opens is drawn for every pull.
 *   * Corrupted Touch hurts everybody within eight yards of its victim when it ends, whoever they are.
 *
 * What a bot has to do: kill the prisoners, interrupt Sap Soul.
 */

#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "vault_of_the_wardens_dc.h"
#include <array>

using namespace VaultOfTheWardens;
using namespace DCLegionFight;

namespace
{
enum TormentorumTexts
{
    SAY_AGGRO                       = 0,
    EMOTE_TELEPORT                  = 1,
    SAY_DEATH                       = 2,
    EMOTE_SAPPED_SOUL               = 3
};

enum TormentorumSpells
{
    SPELL_TORMENT                   = 206470,
    SPELL_TORMENT_RAY               = 206472,
    SPELL_SAP_SOUL                  = 200905,
    SPELL_SAPPED_SOUL               = 200904,
    SPELL_TELEPORT                  = 200898,
    SPELL_VOID_SHIELD               = 202455,
    SPELL_OPEN_PRISONS              = 196821,
    SPELL_OPEN_PRISONS_CENTER       = 196993,
    SPELL_OPEN_PRISONS_LEFT         = 197009,
    SPELL_OPEN_PRISONS_RIGHT        = 197010,

    // Lingering Corruption
    SPELL_CORRUPTED_TOUCH           = 206019,
    SPELL_CORRUPTED_TOUCH_BURST     = 206020
};

enum TormentorumCreatures
{
    NPC_TORMENT                     = 104341
};

struct PrisonCell
{
    uint32 ray;                     // what he shoots at its door
    uint32 prisoner;
    Position place;
};

// Three cells of a block have doors with numbers in a row.
struct CellBlock
{
    Position inquisitor;
    std::array<PrisonCell, 3> cells;
};

CellBlock const blocks[] =
{
    // Orcs of the Shadowmoon
    { { 4423.45f, -423.79f, 119.87f, 2.33f },
      { { { SPELL_OPEN_PRISONS_LEFT,   NPC_FELGUARD_ANNIHILATOR,    { 4405.09f, -418.98f, 120.15f, 4.65f } },
          { SPELL_OPEN_PRISONS_CENTER, NPC_SHADOWMOON_WARLOCK,      { 4417.47f, -417.87f, 120.39f, 5.50f } },
          { SPELL_OPEN_PRISONS_RIGHT,  NPC_SHADOWMOON_TECHNICIAN,   { 4418.89f, -405.60f, 120.23f, 0.08f } } } } },
    // Mogu
    { { 4478.04f, -423.82f, 119.87f, 0.75f },
      { { { SPELL_OPEN_PRISONS_LEFT,   NPC_MOGUSHAN_SECRET_KEEPER,  { 4481.22f, -405.33f, 119.96f, 3.13f } },
          { SPELL_OPEN_PRISONS_CENTER, NPC_ENORMOUS_STONE_QUILEN,   { 4483.31f, -418.44f, 119.96f, 3.97f } },
          { SPELL_OPEN_PRISONS_RIGHT,  NPC_MOGUSHAN_SECRET_KEEPER,  { 4496.58f, -419.27f, 120.39f, 4.91f } } } } },
    // Servants of the Void
    { { 4478.52f, -478.88f, 119.87f, 5.44f },
      { { { SPELL_OPEN_PRISONS_LEFT,   NPC_DERANGED_MINDFLAYER,     { 4496.40f, -482.99f, 120.15f, 1.47f } },
          { SPELL_OPEN_PRISONS_CENTER, NPC_VOID_TOUCHED_JUGGERNAUT, { 4484.36f, -484.62f, 120.31f, 2.36f } },
          { SPELL_OPEN_PRISONS_RIGHT,  NPC_FACELESS_VOIDCASTER,     { 4483.17f, -496.78f, 120.15f, 3.25f } } } } },
    // Corruption
    { { 4423.03f, -478.81f, 119.87f, 3.90f },
      { { { SPELL_OPEN_PRISONS_RIGHT,  NPC_LINGERING_CORRUPTION,    { 4418.96f, -496.95f, 120.25f, 0.02f } },
          { SPELL_OPEN_PRISONS_CENTER, NPC_LINGERING_CORRUPTION,    { 4417.06f, -484.70f, 120.31f, 0.79f } },
          { SPELL_OPEN_PRISONS_LEFT,   NPC_LINGERING_CORRUPTION,    { 4405.20f, -483.58f, 120.25f, 1.68f } } } } }
};

float const BurstRadius = 8.0f;
}

struct boss_inquisitor_tormentorum_dc : public BossAI
{
    boss_inquisitor_tormentorum_dc(Creature* creature) : BossAI(creature, DATA_TORMENTORUM)
    {
        _idle.Schedule(3s, [this](TaskContext context)
        {
            TormentSouls();
            context.Repeat(4s);
        });
    }

    void Reset() override
    {
        _Reset();
        _beside.CancelAll();
        _opened = 0;
        _toCells = false;
        _blocks[0] = urand(0, 3);
        _blocks[1] = (_blocks[0] + urand(1, 3)) % 4;
        me->SetReactState(REACT_AGGRESSIVE);
        me->SetControlled(false, UNIT_STATE_ROOT);
        DoCastSelf(SPELL_TORMENT, true);
    }

    void JustEngagedWith(Unit* who) override
    {
        me->InterruptNonMeleeSpells(false);
        me->RemoveAurasDueToSpell(SPELL_TORMENT);
        BossAI::JustEngagedWith(who);
        Talk(SAY_AGGRO);
    }

    void ScheduleTasks() override
    {
        ScheduleTimedEvent(9s, [this] { DoCastSelf(SPELL_SAP_SOUL); }, 21s);
        ScheduleHealthCheckEvent({ 71, 41 }, [this]
        {
            Talk(EMOTE_TELEPORT);
            _toCells = true;
            me->SetReactState(REACT_PASSIVE);
            me->AttackStop();
            _beside.Schedule(1ms, [this](TaskContext context)
            {
                // Again if something breaks the cast off: he does not give up on his cells.
                if (!_toCells)
                    return;

                DoCastSelf(SPELL_TELEPORT);
                context.Repeat(1500ms);
            });
        }, false);
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        BossAI::OnSpellCast(spell);
        if (spell->Id != SPELL_TELEPORT || !_toCells)
            return;

        _toCells = false;
        DoCastSelf(SPELL_VOID_SHIELD, true);
        Position const& place = Block().inquisitor;
        me->NearTeleportTo(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), place.GetOrientation());
        me->SetControlled(true, UNIT_STATE_ROOT);
        _beside.Schedule(500ms, [this](TaskContext /*context*/)
        {
            me->SetFacingTo(Block().inquisitor.GetOrientation());
            DoCastSelf(SPELL_OPEN_PRISONS);
        });
        _beside.Schedule(1s, [this](TaskContext context)
        {
            if (context.GetRepeatCounter() < 4)
            {
                ShootAtDoors();
                context.Repeat(1s);
                return;
            }

            OpenCells();
        });
    }

    void OnChannelFinished(SpellInfo const* spell) override
    {
        BossAI::OnChannelFinished(spell);
        if (spell->Id == SPELL_SAP_SOUL)
            DoCastSelf(SPELL_SAPPED_SOUL, true);
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spell) override
    {
        if (spell->Id == SPELL_SAPPED_SOUL && target->IsPlayer())
            Talk(EMOTE_SAPPED_SOUL, target);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        _beside.CancelAll();
        RemoveAurasFromPlayers(instance, { SPELL_SAPPED_SOUL });
        Talk(SAY_DEATH);
    }

    void UpdateAI(uint32 diff) override
    {
        if (me->IsEngaged())
        {
            if (!CheckInRoom())
                return;

            _beside.Update(diff);
        }
        else if (me->IsAlive())
            _idle.Update(diff);

        BossAI::UpdateAI(diff);
    }

private:
    CellBlock const& Block() const { return blocks[_blocks[_opened & 1]]; }

    uint32 DoorData(std::size_t cell) const { return DATA_CAGE_FIRST + 3 * _blocks[_opened & 1] + uint32(cell); }

    // While nobody is there he torments the souls round him.
    void TormentSouls()
    {
        if (LivingPlayersNear(me, 100.0f).empty())
            return;

        std::list<Creature*> souls;
        me->GetCreatureListWithEntryInGrid(souls, NPC_TORMENT, 40.0f);
        for (Creature* soul : souls)
            if (roll_chance_i(50))
                me->CastSpell(soul, SPELL_TORMENT_RAY, true);
    }

    void ShootAtDoors()
    {
        if (!instance)
            return;

        for (std::size_t cell = 0; cell < Block().cells.size(); ++cell)
            if (GameObject* door = instance->GetGameObject(DoorData(cell)))
                me->CastSpell(door, Block().cells[cell].ray, true);
    }

    void OpenCells()
    {
        for (std::size_t cell = 0; cell < Block().cells.size(); ++cell)
        {
            if (instance)
                instance->HandleGameObject(DoorData(cell), true);

            PrisonCell const& prison = Block().cells[cell];
            me->SummonCreature(prison.prisoner, prison.place, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 8000);
        }

        ++_opened;
        FightOn();
    }

    void FightOn()
    {
        me->SetControlled(false, UNIT_STATE_ROOT);
        me->SetReactState(REACT_AGGRESSIVE);
    }

    TaskScheduler _idle;                            // runs without a fight
    TaskScheduler _beside;                          // runs beside his casts
    std::array<uint8, 2> _blocks = { 0, 1 };
    uint8 _opened = 0;
    bool _toCells = false;                          // he wants to go to the next cells
};

// 200904 - Sapped Soul: the next ability of the player's own uses it up
class spell_votw_sapped_soul : public AuraScript
{
    PrepareAuraScript(spell_votw_sapped_soul);

    bool CheckProc(ProcEventInfo& eventInfo)
    {
        Player const* player = GetTarget()->ToPlayer();
        SpellInfo const* spell = eventInfo.GetSpellInfo();
        return player && spell && player->HasSpell(spell->Id);
    }

    void HandleProc(AuraEffect const* /*aurEff*/, ProcEventInfo& /*eventInfo*/)
    {
        PreventDefaultAction();
        Remove();
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(spell_votw_sapped_soul::CheckProc);
        OnEffectProc += AuraEffectProcFn(spell_votw_sapped_soul::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
    }
};

// 206019 - Corrupted Touch
class spell_votw_corrupted_touch : public AuraScript
{
    PrepareAuraScript(spell_votw_corrupted_touch);

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Unit* victim = GetTarget();
        InstanceScript* instance = victim->GetInstanceScript();
        Creature* inquisitor = instance ? instance->GetCreature(DATA_TORMENTORUM) : nullptr;
        if (!inquisitor || !inquisitor->IsAlive())
            return;

        for (Player* player : LivingPlayersNear(victim, BurstRadius))
            inquisitor->CastSpell(player, SPELL_CORRUPTED_TOUCH_BURST, true);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_votw_corrupted_touch::HandleRemove, EFFECT_0, SPELL_AURA_DUMMY,
            AURA_EFFECT_HANDLE_REAL);
    }
};

void AddSC_boss_inquisitor_tormentorum_dc()
{
    RegisterVOTWCreatureAI(boss_inquisitor_tormentorum_dc);
    RegisterSpellScript(spell_votw_sapped_soul);
    RegisterSpellScript(spell_votw_corrupted_touch);
}
