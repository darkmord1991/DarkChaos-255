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
 * The Arcway (map 1516): what belongs to no boss.
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/TheArcway/boss_advisor_vandros.cpp).
 * LegionCore is GPL-2.0-or-later.
 *
 *   npc_arcway_helper                  creatures 98734 (Night Crystal), 99446 (Pipe Stalker), 99628 (Suppression
 *                                      Protocol), 110863 (Destabilized Orb): they show something, the scripts of the
 *                                      bosses move them
 *   npc_arcway_unstable_ooze           creatures 98425 (Unstable Amalgamation), 98426 (Unstable Ooze)
 *
 * DC deltas vs LegionCore:
 *   * The four small ones jump to four sides (LegionCore: to two) and go for the one who made them.
 *   * They are gone when nobody has fought them for half a minute.
 */

#include "PassiveAI.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "the_arcway_dc.h"

namespace TheArcway
{
enum OozeSpells
{
    SPELL_OOZE_EXPLOSION            = 193938,
    SPELL_OOZE_PUDDLE               = 193942,
    SPELL_DIVIDE                    = 193852
};

// 98734, 99446, 99628, 110863
struct npc_arcway_helper : public NullCreatureAI
{
    npc_arcway_helper(Creature* creature) : NullCreatureAI(creature) { }
};

// 98425, 98426 - the big one splits into four, and each of those into four more.
struct npc_arcway_unstable_ooze : public ScriptedAI
{
    npc_arcway_unstable_ooze(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _explosionTime = 15 * IN_MILLISECONDS;
        _puddleTime = 30 * IN_MILLISECONDS;
    }

    void DamageDealt(Unit* victim, uint32& damage, DamageEffectType type, SpellSchoolMask /*mask*/) override
    {
        SpareBot(victim, damage, type, 10);
    }

    void JustDied(Unit* killer) override
    {
        uint32 const entry = me->GetEntry() == NPC_UNSTABLE_AMALGAMATION ? NPC_UNSTABLE_OOZE : NPC_UNSTABLE_OOZELING;
        for (uint32 i = 0; i < 4; ++i)
        {
            Creature* ooze = me->SummonCreature(entry, me->GetPosition(), TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT,
                30 * IN_MILLISECONDS);
            if (!ooze)
                continue;

            Position place = me->GetPosition();
            me->MovePositionToFirstCollision(place, 5.0f, float(i) * float(M_PI) / 2.0f);
            ooze->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), SPELL_DIVIDE, true);
            if (killer && killer != me && ooze->IsAIEnabled)
                ooze->AI()->AttackStart(killer);
        }
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _explosionTime = _explosionTime > diff ? _explosionTime - diff : 0;
        _puddleTime = _puddleTime > diff ? _puddleTime - diff : 0;

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (!_explosionTime && me->GetEntry() == NPC_UNSTABLE_AMALGAMATION)
        {
            _explosionTime = 15 * IN_MILLISECONDS;
            DoCastSelf(SPELL_OOZE_EXPLOSION);
            return;
        }

        if (!_puddleTime)
        {
            _puddleTime = 30 * IN_MILLISECONDS;
            DoCastSelf(SPELL_OOZE_PUDDLE);
            return;
        }

        DoMeleeAttackIfReady();
    }

private:
    uint32 _explosionTime = 0;
    uint32 _puddleTime = 0;
};
}

void AddSC_the_arcway_dc()
{
    using namespace TheArcway;

    RegisterArcwayCreatureAI(npc_arcway_helper);
    RegisterArcwayCreatureAI(npc_arcway_unstable_ooze);
}
