/*
 * This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

// DarkChaos downport of the Throne of the Four Winds misc scripts, from CataTC 4.3.4.
// AC deltas vs the source:
//   * at_totfw_jet_stream / at_totfw_catch_fall / npc_totfw_fall_catcher / spell_totfw_jet_stream /
//     spell_totfw_catch_fall_summon -> not ported: the instance script's player poll does the jet streams and the
//     fall catch (no AreaTrigger rows, no 45710 vehicle)
//   * npc_totfw_slipstream: Cata seats the clicker on the slipstream (VehicleId 1238) and throws him next to Al'Akir.
//     Here the click (UNIT_NPC_FLAG_SPELLCLICK, kept by a dummy npc_spellclick_spells row, 56685 in
//     08_slipstream_spellclick.sql: without one the core strips the flag at load) is taken in BeforeSpellClick: the
//     player is put where CataTC's throw lands (Al'Akir's combat reach + 10 yd, on the slipstream's side) with
//     Slipstream's safe fall (87740).

#include "InstanceScript.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "throne_of_the_four_winds.h"
#include <cmath>

namespace ThroneOfTheFourWinds
{
float const SlipstreamLandingExtraDistance = 10.0f;

struct npc_totfw_slipstream : public ScriptedAI
{
    npc_totfw_slipstream(Creature* creature) : ScriptedAI(creature) { }

    void UpdateAI(uint32 /*diff*/) override { }

    bool BeforeSpellClick(Unit* clicker) override
    {
        Player* player = clicker ? clicker->ToPlayer() : nullptr;
        if (!player || !player->IsAlive())
            return false;

        InstanceScript* instance = me->GetInstanceScript();
        Creature* alakir = instance ? instance->GetCreature(DATA_ALAKIR) : nullptr;
        if (!alakir || alakir->IsInCombat())
            return false;

        Position const& center = alakir->GetHomePosition();
        float const angle = center.GetAngle(me);
        float const distance = alakir->GetCombatReach() + SlipstreamLandingExtraDistance;
        player->AddAura(SPELL_SLIPSTREAM_SAFE_FALL, player);
        player->NearTeleportTo(center.GetPositionX() + distance * std::cos(angle),
            center.GetPositionY() + distance * std::sin(angle), AlakirPlatformPos.GetPositionZ() + 1.0f,
            angle + float(M_PI));
        return false;
    }
};
}

void AddSC_throne_of_the_four_winds()
{
    using namespace ThroneOfTheFourWinds;
    RegisterThroneOfTheFourWindsCreatureAI(npc_totfw_slipstream);
}
