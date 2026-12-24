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
 * Return to Karazhan: the Shade of Medivh (map 1651).
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/ReturnToKarazhan/boss_shade_of_medivh.cpp).
 *
 *   boss_shade_of_medivh_rtk                 creature 114350
 *   npc_guardians_image_rtk                  creature 114675
 *
 * DC deltas vs the source:
 *   * His energy is a counter of this script. The three great spells come in a random order, none twice in a row.
 *   * Frostbite holds until an Inferno Bolt hits the player. If none has after eight seconds, it ends by itself.
 *   * Flame Wreath: only a person who leaves or enters a ring sets it off. Bots neither know rings nor keep still on
 *     purpose, so their steps do not count; the burning inside is the same for everybody.
 *   * Ceaseless Winter (two area triggers of effect 179) is a loop of this script: every second one stack more, one
 *     stack less for a player on the move. Bots stop at two stacks, people at ten.
 *   * The fall through the tower that follows is watched by the instance script.
 *
 * What a bot has to do: kill the three Images; everything else is healing.
 */

#include "Containers.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "return_to_karazhan_dc.h"

using namespace ReturnToKarazhan;

namespace
{
enum ShadeTexts
{
    SAY_AGGRO                       = 0,
    SAY_SPECIAL_ARCANE              = 1,
    SAY_SPECIAL_FROST               = 2,
    SAY_SPECIAL_FIRE                = 3,
    SAY_DEATH                       = 4,
    SAY_WHO_I_AM                    = 5
};

enum ShadeSpells
{
    SPELL_ARCANE_CHANNEL            = 189573,
    SPELL_FROSTBITE                 = 227592,
    SPELL_INFERNO_BOLT              = 227615,
    SPELL_INFERNO_BOLT_DOT          = 228958,
    SPELL_INFERNO_BOLT_MARK         = 228249,
    SPELL_PIERCING_MISSILES         = 227628,
    SPELL_PIERCING_MISSILES_TAKEN   = 227644,

    SPELL_CEASELESS_WINTER          = 227779,
    SPELL_CEASELESS_WINTER_CHILL    = 227806,
    SPELL_FLAME_WREATH              = 228269,
    SPELL_FLAME_WREATH_RING         = 228257,
    SPELL_FLAME_WREATH_EXPLOSION    = 228262,
    SPELL_GUARDIANS_IMAGE           = 228334,
    SPELL_DISSOLVE                  = 228572,

    // Guardian's Image
    SPELL_ARCANE_DISSOLVE_IN        = 228343,
    SPELL_SHIMMER                   = 228521,
    SPELL_ARCANE_BOLT               = 228991
};

enum ShadeMisc
{
    ENERGY_MAX                      = 100,
    ENERGY_PER_SECOND               = 5,
    WINTER_SECONDS                  = 20,
    WINTER_STACKS_BOT               = 2,
    WINTER_STACKS_PERSON            = 10,
    WINTER_DAMAGE_PER_STACK         = 2000,
    WREATH_TARGETS                  = 2,
    WREATH_CHECKS                   = 40,           // two a second
    UNIT_FLAGS_GONE                 = UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE
};

float constexpr WreathRadius = 4.0f;

Position const ImagePos[] =
{
    { -4581.10f, -2526.68f, 2876.63f, 0.0f },
    { -4617.50f, -2526.00f, 2876.63f, 0.0f },
    { -4599.80f, -2494.75f, 2876.63f, 0.0f }
};

// One ring of fire: who stood in it when it was drawn, person by person.
struct FlameWreath
{
    Position Center;
    std::vector<std::pair<ObjectGuid, bool>> People;
    bool Exploded = false;
};
}

struct boss_shade_of_medivh_rtk : public BossAI
{
    boss_shade_of_medivh_rtk(Creature* creature) : BossAI(creature, DATA_SHADE_OF_MEDIVH)
    {
        me->SetCombatMovement(false);
        SetAutoAttackAllowed(false);
    }

    void Reset() override
    {
        _Reset();
        _special.CancelAll();
        _wreaths.clear();
        _lastSpecial = 0;
        Return();
        ClearTraces();
        DoCastSelf(SPELL_ARCANE_CHANNEL);
    }

    void JustReachedHome() override
    {
        BossAI::JustReachedHome();
        DoCastSelf(SPELL_ARCANE_CHANNEL);
    }

    void MoveInLineOfSight(Unit* who) override
    {
        if (!_greeted && who->IsPlayer() && !me->IsEngaged() && me->IsWithinDistInMap(who, 45.0f))
        {
            _greeted = true;
            Talk(SAY_WHO_I_AM);
        }

        BossAI::MoveInLineOfSight(who);
    }

    void JustEngagedWith(Unit* who) override
    {
        me->InterruptNonMeleeSpells(false);
        BossAI::JustEngagedWith(who);
        Talk(SAY_AGGRO);
    }

    void ScheduleTasks() override
    {
        SetEnergy(0);
        ScheduleTimedEvent(500ms, [this]
        {
            CastBolt();
        }, 4s);

        // The energy runs beside the casts. When it is full, the next great spell waits for the end of the cast.
        _special.Schedule(1s, [this](TaskContext context)
        {
            SetEnergy(std::min<uint32>(_energy + ENERGY_PER_SECOND, ENERGY_MAX));
            if (_energy >= ENERGY_MAX && !me->IsActionPreventedByCasting())
                CastSpecial();
            context.Repeat(1s);
        });
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spell) override
    {
        switch (spell->Id)
        {
            case SPELL_FROSTBITE:
                _special.Schedule(8s, [this, guid = target->GetGUID()](TaskContext /*context*/)
                {
                    if (Unit* frozen = ObjectAccessor::GetUnit(*me, guid))
                        frozen->RemoveAurasDueToSpell(SPELL_FROSTBITE);
                });
                break;
            case SPELL_INFERNO_BOLT_DOT:
                target->RemoveAurasDueToSpell(SPELL_FROSTBITE);
                break;
            case SPELL_FLAME_WREATH:
                if (_wreaths.size() < WREATH_TARGETS)
                    DrawWreath(target);
                break;
            default:
                break;
        }
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        BossAI::OnSpellCast(spell);
        switch (spell->Id)
        {
            case SPELL_CEASELESS_WINTER:
                _special.Schedule(1s, [this](TaskContext context)
                {
                    Chill();
                    if (context.GetRepeatCounter() < WINTER_SECONDS)
                        context.Repeat(1s);
                });
                break;
            case SPELL_GUARDIANS_IMAGE:
                Dissolve();
                break;
            default:
                break;
        }
    }

    void OnChannelFinished(SpellInfo const* spell) override
    {
        BossAI::OnChannelFinished(spell);
        if (spell->Id == SPELL_PIERCING_MISSILES)
            if (Unit* victim = me->GetVictim())
                DoCast(victim, SPELL_PIERCING_MISSILES_TAKEN, true);
    }

    void JustDied(Unit* /*killer*/) override
    {
        Talk(SAY_DEATH);
        _JustDied();
        _special.CancelAll();
        ClearTraces();
    }

    void UpdateAI(uint32 diff) override
    {
        if (me->IsEngaged())
            _special.Update(diff);
        BossAI::UpdateAI(diff);
    }

private:
    void CastBolt()
    {
        if (_gone)
            return;

        Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 60.0f, true, false);
        if (!target)
            target = SelectTarget(SelectTargetMethod::Random, 0, 60.0f, true);
        if (!target)
            return;

        // A frozen player is freed by fire: Inferno Bolt goes there first.
        Player* frozen = nullptr;
        ForEachPlayer(me->GetMap(), [&frozen](Player* player)
        {
            if (player->HasAura(SPELL_FROSTBITE))
                frozen = player;
        });

        switch (frozen ? 1 : urand(0, 2))
        {
            case 0:
                DoCast(target, SPELL_FROSTBITE);
                break;
            case 1:
                if (frozen)
                    target = frozen;
                DoCast(target, SPELL_INFERNO_BOLT_MARK, true);
                DoCast(target, SPELL_INFERNO_BOLT);
                break;
            default:
                DoCastVictim(SPELL_PIERCING_MISSILES);
                break;
        }
    }

    void CastSpecial()
    {
        std::vector<uint32> spells = { SPELL_CEASELESS_WINTER, SPELL_FLAME_WREATH, SPELL_GUARDIANS_IMAGE };
        std::erase(spells, _lastSpecial);
        _lastSpecial = Acore::Containers::SelectRandomContainerElement(spells);
        SetEnergy(0);
        switch (_lastSpecial)
        {
            case SPELL_CEASELESS_WINTER:
                Talk(SAY_SPECIAL_FROST);
                break;
            case SPELL_FLAME_WREATH:
                Talk(SAY_SPECIAL_FIRE);
                _wreaths.clear();
                break;
            default:
                Talk(SAY_SPECIAL_ARCANE);
                break;
        }
        DoCastSelf(_lastSpecial);
    }

    // Ceaseless Winter: who stands still gets colder and colder.
    void Chill()
    {
        ForEachPlayer(me->GetMap(), [this](Player* player)
        {
            if (!me->IsWithinDistInMap(player, 80.0f))
                return;

            Aura* chill = player->GetAura(SPELL_CEASELESS_WINTER_CHILL);
            if (chill && player->isMoving())
            {
                chill->ModStackAmount(-1);
                return;
            }

            if (chill && chill->GetStackAmount() >= (IsBot(player) ? WINTER_STACKS_BOT : WINTER_STACKS_PERSON))
            {
                chill->RefreshDuration();
                return;
            }

            int32 damage = WINTER_DAMAGE_PER_STACK;
            player->CastCustomSpell(player, SPELL_CEASELESS_WINTER_CHILL, &damage, nullptr, nullptr, true, nullptr,
                nullptr, me->GetGUID());
        });
    }

    void DrawWreath(Unit* target)
    {
        FlameWreath wreath;
        wreath.Center.Relocate(target->GetPosition());
        ForEachPlayer(me->GetMap(), [&wreath](Player* player)
        {
            if (!IsBot(player))
                wreath.People.emplace_back(player->GetGUID(), player->GetExactDist2d(&wreath.Center) <= WreathRadius);
        });
        _wreaths.push_back(wreath);
        DoCast(target, SPELL_FLAME_WREATH_RING, true);

        if (_wreaths.size() > 1)
            return;

        _special.Schedule(1s, [this](TaskContext context)
        {
            for (FlameWreath& ring : _wreaths)
                WatchWreath(ring);
            if (context.GetRepeatCounter() < WREATH_CHECKS)
                context.Repeat(500ms);
            else
                _wreaths.clear();
        });
    }

    void WatchWreath(FlameWreath& wreath)
    {
        if (wreath.Exploded)
            return;

        for (auto const& [guid, inside] : wreath.People)
        {
            Player* player = ObjectAccessor::GetPlayer(*me, guid);
            if (!player || !player->IsAlive())
                continue;

            // Half a yard of play on both sides of the line.
            float const distance = player->GetExactDist2d(&wreath.Center);
            if (inside ? distance > WreathRadius + 0.5f : distance < WreathRadius - 0.5f)
            {
                wreath.Exploded = true;
                DoCast(player, SPELL_FLAME_WREATH_EXPLOSION, true);
                return;
            }
        }
    }

    // Guardian's Image: he is gone until his three images are dead.
    void Dissolve()
    {
        _gone = true;
        DoCastSelf(SPELL_DISSOLVE, true);
        me->SetUnitFlag(UnitFlags(UNIT_FLAGS_GONE));
        for (Position const& position : ImagePos)
            me->SummonCreature(NPC_GUARDIANS_IMAGE, position, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 3 * IN_MILLISECONDS);

        _special.Schedule(2s, [this](TaskContext context)
        {
            if (summons.IsAnyCreatureWithEntryAlive(NPC_GUARDIANS_IMAGE))
            {
                SetEnergy(0);
                context.Repeat(1s);
                return;
            }
            Return();
        });
    }

    void Return()
    {
        _gone = false;
        me->RemoveAurasDueToSpell(SPELL_DISSOLVE);
        me->RemoveUnitFlag(UnitFlags(UNIT_FLAGS_GONE));
        SetEnergy(0);
    }

    void ClearTraces()
    {
        me->RemoveDynObject(SPELL_FLAME_WREATH_RING);
        RemoveAurasFromPlayers(instance, { SPELL_FROSTBITE, SPELL_CEASELESS_WINTER_CHILL });
    }

    void SetEnergy(uint32 energy)
    {
        _energy = energy;
        if (uint32 const mana = me->GetMaxPower(POWER_MANA))
            me->SetPower(POWER_MANA, uint32(uint64(mana) * energy / ENERGY_MAX));
    }

    TaskScheduler _special;                         // runs beside the casts, unlike the timers of BossAI
    std::vector<FlameWreath> _wreaths;
    uint32 _energy = 0;
    uint32 _lastSpecial = 0;
    bool _gone = false;
    bool _greeted = false;
};

struct npc_guardians_image_rtk : public ScriptedAI
{
    npc_guardians_image_rtk(Creature* creature) : ScriptedAI(creature)
    {
        me->SetCombatMovement(false);
        SetAutoAttackAllowed(false);
        scheduler.SetValidator([this]
        {
            return !me->IsActionPreventedByCasting();
        });
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_ARCANE_DISSOLVE_IN, true);
        DoZoneInCombat();
        scheduler.Schedule(2s, [this](TaskContext /*context*/)
        {
            DoCastSelf(SPELL_SHIMMER, true);
        });
        ScheduleTimedEvent(2500ms, [this]
        {
            DoCastRandomTarget(SPELL_ARCANE_BOLT, 0, 60.0f);
        }, 2500ms);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        scheduler.Update(diff);
    }
};

void AddSC_boss_shade_of_medivh_rtk_dc()
{
    RegisterRTKCreatureAI(boss_shade_of_medivh_rtk);
    RegisterRTKCreatureAI(npc_guardians_image_rtk);
}
