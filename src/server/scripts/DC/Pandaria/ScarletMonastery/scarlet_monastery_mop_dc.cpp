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
 * Scarlet Monastery of Pandaria (map 1004): the priests of the crusade and the Hooded Crusader at the entrance.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/EasternKingdoms/ScarletMonastery/scarlet_monastery.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   npc_scarlet_zealot                 creature 58590
 *   npc_scm_spirit_of_redemption       creature 58592
 *   npc_scm_hooded_crusader            creature 64838
 *   spell_scm_raise_crusaders          111670, 113134
 *   at_scm_hooded_crusader             area trigger 8364
 *
 * The other creatures of the dungeon run on SmartAI.
 *
 * DC deltas vs LoA:
 *   * A priest raises a corpse once only. LoA raised it as often as the priest lived, without experience and loot; here
 *     the second death still pays if nobody had looted the first one, and the loot is made new.
 *   * Whitemane's Mass Resurrection (113134) raises the five nearest corpses in sight within 40 yards, not everybody
 *     within 80.
 *   * The raised stand up where they lay and go for the nearest player.
 */

#include "AreaTriggerScript.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "../pandaria_script_helpers.h"
#include "scarlet_monastery_mop_dc.h"

namespace ScarletMonasteryMoP::Trash
{
enum Texts
{
    EMOTE_PILES_OF_CORPSES          = 1
};

enum Spells
{
    SPELL_HEAL                      = 111008,
    SPELL_SMITE                     = 111010,
    SPELL_RESURRECTION              = 111670,
    SPELL_MASS_RESURRECTION         = 113134
};

float const HealRange = 40.0f;
float const ResurrectionRange = 40.0f;
std::size_t const MassResurrectionLimit = 5;
uint32 const SpiritTime = 12 * IN_MILLISECONDS;

// 58590 - Scarlet Zealot
struct npc_scarlet_zealot : public ScriptedAI
{
    enum Events
    {
        EVENT_SMITE                 = 1,
        EVENT_HEAL,
        EVENT_RESURRECTION
    };

    npc_scarlet_zealot(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _events.Reset();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _events.ScheduleEvent(EVENT_SMITE, 4s, 6s);
        _events.ScheduleEvent(EVENT_HEAL, 10s);
        _events.ScheduleEvent(EVENT_RESURRECTION, 15s);
    }

    void JustDied(Unit* /*killer*/) override
    {
        me->SummonCreature(NPC_SPIRIT_OF_REDEMPTION, me->GetPosition(), TEMPSUMMON_TIMED_DESPAWN, SpiritTime);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        switch (_events.ExecuteEvent())
        {
            case EVENT_SMITE:
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, HealRange, true))
                    DoCast(target, SPELL_SMITE);
                _events.Repeat(4s, 6s);
                break;
            case EVENT_HEAL:
                if (Unit* target = DoSelectLowestHpFriendly(HealRange))
                    DoCast(target, SPELL_HEAL);
                _events.Repeat(9s, 14s);
                break;
            case EVENT_RESURRECTION:
                if (!DCPandariaSCM::CrusadeCorpses(me, ResurrectionRange, 1).empty())
                    DoCastSelf(SPELL_RESURRECTION);         // ten seconds
                _events.Repeat(9s, 18s);
                break;
            default:
                break;
        }

        DoMeleeAttackIfReady();
    }

private:
    EventMap _events;
};

// 58592 - Spirit of Redemption: a dead zealot heals for twelve seconds more
struct npc_scm_spirit_of_redemption : public ScriptedAI
{
    npc_scm_spirit_of_redemption(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
    }

    void UpdateAI(uint32 diff) override
    {
        _wait += diff;
        if (_wait < 500 || me->HasUnitState(UNIT_STATE_CASTING))
            return;

        _wait = 0;
        if (Unit* target = DoSelectLowestHpFriendly(HealRange))
            DoCast(target, SPELL_HEAL);
    }

private:
    uint32 _wait = 0;
};

// 64838 - Hooded Crusader at the entrance
struct npc_scm_hooded_crusader : public ScriptedAI
{
    npc_scm_hooded_crusader(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetEmoteState(EMOTE_STATE_READY1H);
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_ANNOUNCE || _announced)
            return;

        _announced = true;
        Talk(EMOTE_PILES_OF_CORPSES);
    }

    void UpdateAI(uint32 /*diff*/) override { }

private:
    bool _announced = false;
};

// 111670 - Resurrection, 113134 - Mass Resurrection
class spell_scm_raise_crusaders : public SpellScript
{
    PrepareSpellScript(spell_scm_raise_crusaders);

    bool Load() override
    {
        return GetCaster()->IsCreature();
    }

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        Creature* priest = GetCaster()->ToCreature();
        std::size_t const limit = GetSpellInfo()->Id == SPELL_MASS_RESURRECTION ? MassResurrectionLimit : 1;
        for (Creature* corpse : DCPandariaSCM::CrusadeCorpses(priest, ResurrectionRange, limit))
            Raise(corpse);
    }

    static void Raise(Creature* corpse)
    {
        bool const looted = corpse->loot.isLooted();
        corpse->CustomData.GetDefault<DCPandariaSCM::RaisedMark>(DCPandariaSCM::RaisedMarkKey);
        corpse->loot.clear();
        corpse->RemoveDynamicFlag(UNIT_DYNFLAG_LOOTABLE);
        if (corpse->GetSpawnId())
            corpse->GetMap()->RemoveCreatureRespawnTime(corpse->GetSpawnId());

        corpse->setDeathState(DeathState::JustRespawned);
        if (looted)
            corpse->SetLootRewardDisabled(true);

        if (!corpse->IsAIEnabled)
            return;

        // The core keeps the mark of the first fight on a corpse; without this JustEngagedWith does not come again
        corpse->AI()->EngagementOver();
        corpse->AI()->JustRespawned();
        if (Player* player = DCPandariaSCM::NearestPlayer(corpse, 100.0f))
            corpse->AI()->AttackStart(player);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_scm_raise_crusaders::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 8364 - at the entrance
class at_scm_hooded_crusader : public AreaTriggerScript
{
public:
    at_scm_hooded_crusader() : AreaTriggerScript("at_scm_hooded_crusader") { }

    bool OnTrigger(Player* player, AreaTrigger const* /*trigger*/) override
    {
        if (!player->IsGameMaster())
            DCPandariaSCM::SendAction(player->FindNearestCreature(NPC_CRUSADER_INTRO, 50.0f), ACTION_ANNOUNCE);

        return false;
    }
};
}

void AddSC_scarlet_monastery_mop_dc()
{
    using namespace ScarletMonasteryMoP;
    using namespace ScarletMonasteryMoP::Trash;

    RegisterSCMCreatureAI(npc_scarlet_zealot);
    RegisterSCMCreatureAI(npc_scm_spirit_of_redemption);
    RegisterSCMCreatureAI(npc_scm_hooded_crusader);
    RegisterSpellScript(spell_scm_raise_crusaders);
    new at_scm_hooded_crusader();
}
