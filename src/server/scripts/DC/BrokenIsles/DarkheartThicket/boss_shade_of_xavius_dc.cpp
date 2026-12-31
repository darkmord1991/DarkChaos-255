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
 * Darkheart Thicket: the Shade of Xavius (map 1466).
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/DarkHeartThicket/boss_shade_of_xavius.cpp).
 * LegionCore is GPL-2.0-or-later.
 *
 *   boss_shade_of_xavius_dc            creature 99192
 *   npc_dht_malfurion                  creature 100652
 *   spell_dht_growing_paranoia         spell 200289
 *   spell_dht_waking_nightmare         spell 200243
 *
 * DC deltas vs LegionCore:
 *   * Growing Paranoia and Waking Nightmare are areas round a player in Legion (aura 395). The boss watches the
 *     distances instead: whoever comes near a paranoid player is hit and runs, whoever is alone in a Waking Nightmare
 *     is silenced and pacified. For a bot an ally within ten yards is near enough, for everybody else five as in
 *     Legion.
 *   * Paranoia needs four seconds to grow before it does anything: time to walk apart.
 *   * The fire of the second half falls every one and a half seconds near one of the players and shows itself first.
 *   * Malfurion stands in his cage; he is not a passenger of it. After the fight he steps out by himself.
 *   * The scene with Malfurion and Tyrande after the fight and the achievement of the ten stacks are left out.
 *
 * What a bot has to do: stay near one ally after a Nightmare Bolt, keep away from a paranoid ally, leave the places
 * where fire falls.
 */

#include "Containers.h"
#include "PlayerMovementMgr.h"
#include "ScriptedGossip.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "darkheart_thicket_dc.h"

using namespace DarkheartThicket;
using namespace DCLegionFight;

namespace
{
enum XaviusTexts
{
    SAY_AGGRO                       = 0,
    SAY_DEATH                       = 1,

    SAY_MALFURION_FREE              = 0
};

enum XaviusSpells
{
    SPELL_FESTERING_RIP             = 200182,
    SPELL_NIGHTMARE_BOLT            = 200185,
    SPELL_WAKING_NIGHTMARE          = 200243,       // the bolt leaves it behind
    SPELL_COWARDICE                 = 200273,
    SPELL_FEED_ON_THE_WEAK          = 200238,
    SPELL_GROWING_PARANOIA          = 200289,
    SPELL_OVERWHELMING_TERROR       = 200329,
    SPELL_APOCALYPTIC_NIGHTMARE     = 200050,
    SPELL_APOCALYPTIC_FALL          = 221063,
    SPELL_APOCALYPTIC_FIRE          = 200111,
    SPELL_APOCALYPTIC_EMPOWERMENT   = 221315,

    // Malfurion's cage
    SPELL_NIGHTMARE_SHIELD          = 204511,
    SPELL_NIGHTMARE_BINDINGS        = 199752
};

Position const CagePos              = { 2689.05f, 1297.46f, 128.40f, 1.0f };
Position const FreedPos             = { 2692.97f, 1302.77f, 128.36f, 1.0f };
Position const EntrancePos          = { 3248.16f, 1829.34f, 236.84f, 0.1f };

float const ParanoiaRadius = 7.5f;
Seconds const ParanoiaGrowth = 4s;
float const FireRadius = 8.0f;
uint32 const POINT_MIDDLE = 1;
}

struct boss_shade_of_xavius_dc : public BossAI
{
    boss_shade_of_xavius_dc(Creature* creature) : BossAI(creature, DATA_XAVIUS) { }

    void Reset() override
    {
        _Reset();
        _nightmare.CancelAll();
        _paranoia.clear();
        _cagePlaced = false;
        ClearTraces();
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        SayIfText(me, SAY_AGGRO);
    }

    void ScheduleTasks() override
    {
        ScheduleTimedEvent(3s, [this] { DoCastVictim(SPELL_FESTERING_RIP); }, 17s);
        ScheduleTimedEvent(9s, [this] { DoCastRandomTarget(SPELL_NIGHTMARE_BOLT, 0, 50.0f); }, 17s);
        ScheduleTimedEvent(14s, [this]
        {
            // Not the tank, if there is anybody else.
            Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 50.0f, true, false);
            if (!target)
                target = me->GetVictim();
            if (target)
                DoCast(target, SPELL_FEED_ON_THE_WEAK);
        }, 30s);
        ScheduleTimedEvent(21s, [this] { DoCastRandomTarget(SPELL_GROWING_PARANOIA, 0, 80.0f); }, 21s);
        ScheduleHealthCheckEvent(50, [this]
        {
            me->InterruptNonMeleeSpells(false);
            DoCastSelf(SPELL_APOCALYPTIC_NIGHTMARE);
        });

        // These run beside his casts, unlike the timers above.
        _nightmare.Schedule(1s, [this](TaskContext context)
        {
            WatchParanoia();
            WatchNightmares();
            context.Repeat(500ms);
        });
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        BossAI::OnSpellCast(spell);
        if (spell->Id != SPELL_APOCALYPTIC_NIGHTMARE)
            return;

        _nightmare.Schedule(2s, [this](TaskContext context)
        {
            LetFireFall();
            context.Repeat(1500ms);
        });
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spell) override
    {
        if (spell->Id == SPELL_GROWING_PARANOIA)
            _paranoia[target->GetGUID()] = ParanoiaGrowth;
    }

    void JustDied(Unit* /*killer*/) override
    {
        SayIfText(me, SAY_DEATH);

        // Malfurion stays when the other summons of the fight go.
        Creature* malfurion = ObjectAccessor::GetCreature(*me, _malfurion);
        if (malfurion)
            summons.Despawn(malfurion);
        _JustDied();
        _nightmare.CancelAll();
        ClearTraces();
        SendAction(malfurion, ACTION_FREE_MALFURION);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!_cagePlaced)
            PlaceCage();

        if (me->IsEngaged())
        {
            if (!CheckInRoom())
                return;

            _nightmare.Update(diff);
        }

        BossAI::UpdateAI(diff);
    }

private:
    void PlaceCage()
    {
        _cagePlaced = true;
        if (Creature* cage = me->SummonCreature(NPC_NIGHTMARE_BINDINGS, CagePos))
        {
            cage->SetReactState(REACT_PASSIVE);
            cage->CastSpell(cage, SPELL_NIGHTMARE_SHIELD, true);
            cage->CastSpell(cage, SPELL_NIGHTMARE_BINDINGS, true);
        }

        if (Creature* malfurion = me->SummonCreature(NPC_MALFURION, CagePos))
            _malfurion = malfurion->GetGUID();
    }

    // Nobody may stand near a paranoid player.
    void WatchParanoia()
    {
        for (auto itr = _paranoia.begin(); itr != _paranoia.end();)
        {
            Player* paranoid = ObjectAccessor::GetPlayer(*me, itr->first);
            if (!paranoid || !paranoid->IsAlive() || !paranoid->HasAura(SPELL_GROWING_PARANOIA))
            {
                itr = _paranoia.erase(itr);
                continue;
            }

            if (itr->second > 0ms)
            {
                itr->second -= 500ms;
                ++itr;
                continue;
            }

            std::vector<Player*> const close = LivingPlayersNear(paranoid, ParanoiaRadius);
            if (close.size() < 2)
            {
                ++itr;
                continue;
            }

            for (Player* player : close)
            {
                me->CastSpell(player, SPELL_OVERWHELMING_TERROR, true);
                me->CastSpell(player, SPELL_TORMENTING_FEAR, true);
            }
            paranoid->RemoveAurasDueToSpell(SPELL_GROWING_PARANOIA);
            itr = _paranoia.erase(itr);
        }
    }

    // Whoever is alone in a Waking Nightmare can do nothing.
    void WatchNightmares()
    {
        for (Player* player : LivingPlayers(me->GetMap()))
        {
            if (!player->HasAura(SPELL_WAKING_NIGHTMARE))
                continue;

            bool const alone = LivingPlayersNear(player, IsBot(player) ? 10.0f : 5.0f).size() < 2;
            if (!alone)
                player->RemoveAurasDueToSpell(SPELL_COWARDICE);
            else if (!player->HasAura(SPELL_COWARDICE))
                player->CastSpell(player, SPELL_COWARDICE, true);
        }
    }

    void LetFireFall()
    {
        std::vector<Player*> const players = LivingPlayersNear(me, 60.0f);
        if (players.empty())
            return;

        Position const place = Acore::Containers::SelectRandomContainerElement(players)->GetRandomNearPosition(10.0f);
        me->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), SPELL_APOCALYPTIC_FALL, true);
        _nightmare.Schedule(1500ms, [this, place](TaskContext /*context*/)
        {
            me->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(),
                SPELL_APOCALYPTIC_FIRE, true);
            if (IsHeroic() && me->IsWithinDist3d(&place, FireRadius))
                me->AddAura(SPELL_APOCALYPTIC_EMPOWERMENT, me);
        });
    }

    void ClearTraces()
    {
        me->RemoveAurasDueToSpell(SPELL_APOCALYPTIC_NIGHTMARE);
        me->RemoveAurasDueToSpell(SPELL_APOCALYPTIC_EMPOWERMENT);
        RemoveAurasFromPlayers(instance, { SPELL_GROWING_PARANOIA, SPELL_WAKING_NIGHTMARE, SPELL_COWARDICE,
            SPELL_FEED_ON_THE_WEAK, SPELL_FESTERING_RIP });
    }

    TaskScheduler _nightmare;
    std::unordered_map<ObjectGuid, Milliseconds> _paranoia;     // the time it still grows
    ObjectGuid _malfurion;
    bool _cagePlaced = false;
};

// Sits in the cage until the Shade is dead, then takes whoever asks back to the entrance.
struct npc_dht_malfurion : public ScriptedAI
{
    npc_dht_malfurion(Creature* creature) : ScriptedAI(creature)
    {
        SetOutOfReach(me, true);
        me->RemoveNpcFlag(UNIT_NPC_FLAG_GOSSIP);
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_FREE_MALFURION)
            return;

        me->GetMotionMaster()->MoveJump(FreedPos, 10.0f, 10.0f);
        scheduler.Schedule(3s, [this](TaskContext /*context*/)
        {
            SayIfText(me, SAY_MALFURION_FREE);
            me->SetNpcFlag(UNIT_NPC_FLAG_GOSSIP);
            me->GetMotionMaster()->MovePoint(POINT_MIDDLE, XaviusCenter);
        });
    }

    void sGossipSelect(Player* player, uint32 /*menuId*/, uint32 /*gossipListId*/) override
    {
        CloseGossipMenuFor(player);
        if (player->IsAlive() && !player->IsInCombat())
            player->GetMovementMgr().TeleportTo(MapDarkheartThicket, EntrancePos.GetPositionX(),
                EntrancePos.GetPositionY(),
                EntrancePos.GetPositionZ(), EntrancePos.GetOrientation());
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }
};

// 200289 - Growing Paranoia: whoever kept away for the whole time is left alone with a Waking Nightmare.
class spell_dht_growing_paranoia : public AuraScript
{
    PrepareAuraScript(spell_dht_growing_paranoia);

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (GetTargetApplication()->GetRemoveMode() == AURA_REMOVE_BY_EXPIRE)
            GetTarget()->CastSpell(GetTarget(), SPELL_WAKING_NIGHTMARE, true);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_dht_growing_paranoia::HandleRemove, EFFECT_0, SPELL_AURA_DUMMY,
            AURA_EFFECT_HANDLE_REAL);
    }
};

// 200243 - Waking Nightmare
class spell_dht_waking_nightmare : public AuraScript
{
    PrepareAuraScript(spell_dht_waking_nightmare);

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        GetTarget()->RemoveAurasDueToSpell(SPELL_COWARDICE);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_dht_waking_nightmare::HandleRemove, EFFECT_0, SPELL_AURA_DUMMY,
            AURA_EFFECT_HANDLE_REAL);
    }
};

void AddSC_boss_shade_of_xavius_dc()
{
    RegisterDHTCreatureAI(boss_shade_of_xavius_dc);
    RegisterDHTCreatureAI(npc_dht_malfurion);
    RegisterSpellScript(spell_dht_growing_paranoia);
    RegisterSpellScript(spell_dht_waking_nightmare);
}
