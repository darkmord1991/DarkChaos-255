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
 * The Nighthold - Skorpyron
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/TheNighthold/boss_skorpyron.cpp at 9fa16d1ff). LegionCore is
 * GPL-2.0-or-later.
 *
 *   boss_skorpyron                     creature 102263
 *   npc_skorpyron_scorpid              creature 103217, 103224
 *
 * His shell takes a quarter of the damage and loses its strength with his health. It breaks at 75, 50 and 25 percent:
 * he lies stunned for 15 seconds and takes double damage, then he grows a new one and hits harder. Splinters of the
 * shell fall on the raid and stay as shards. At 100 energy his Shockwave hits everybody who does not stand behind a
 * shard, and breaks them all. His claws tether the tank to the ground: one has to walk ten yards out of every tether.
 * Around the room 32 scorpids sleep; he calls some of them every 20 seconds, and players wake those they come close to.
 *
 * DC deltas vs LegionCore:
 *   * Shell, energy, shards and tethers are worked out by the boss once a second, not by scripts of the spells.
 *   * The scorpids sleep at their places at once; they do not walk there. The more players, the more of them wake.
 *   * A bot does not walk out of a tether: it breaks after 12 seconds and holds a bot at most three times.
 *   * Bots lose at most a part of their health to what a player has to walk out of.
 *   * The colours of his shell, the acid scorpids and the resonance are Mythic only and not ported.
 */

#include "the_nighthold_dc.h"
#include <unordered_map>

using namespace Nighthold;
using namespace DCNighthold;

namespace
{
enum SkorpyronSpells
{
    SPELL_FOCUSED_BLAST             = 204471,       // the cast; hits with 204483
    SPELL_FOCUSED_BLAST_HIT         = 204483,
    SPELL_SHOCKWAVE                 = 204316,       // the cast; hits with 210074
    SPELL_SHOCKWAVE_HIT             = 210074,
    SPELL_EXOSKELETON               = 204448,
    SPELL_VULNERABILITY             = 204459,
    SPELL_INFUSED_EXOSKELETON       = 205947,
    SPELL_ARCANOSLASH               = 204275,
    SPELL_CRYSTALLINE_FRAGMENTS     = 204292,
    SPELL_SHARD_LOOK                = 204306,
    SPELL_BROKEN_SHARD              = 204284,       // shows a player that he stands behind one
    SPELL_ARCANE_TETHER             = 204531,       // stacks: the tethers that hold the player
    SPELL_ARCANE_TETHER_DAMAGE      = 211659,
    SPELL_ARCANE_TETHER_LOOK        = 204373,

    // Scorpids
    SPELL_BURROW                    = 204732,
    SPELL_ENERGY_SURGE              = 204766,
    SPELL_BOON_OF_THE_SCORPID       = 205289,
    SPELL_SCORPID_SWARM             = 204698,       // haste, for the others near a volatile one
    SPELL_VOLATILE_CHITIN_LOOK      = 210165,
    SPELL_VOLATILE_CHITIN           = 204733
};

enum SkorpyronTexts
{
    SAY_BLAST                       = 0,
    SAY_SHOCKWAVE                   = 1
};

enum SkorpyronEvents
{
    EVENT_FOCUSED_BLAST             = 1,
    EVENT_CALL_OF_THE_SCORPID,
    EVENT_ARCANOSLASH,

    EVENT_ENERGY_SURGE,
    EVENT_BOON,
    EVENT_SWARM
};

float const ArenaRadius             = 50.0f;
float const LeashRadius             = 26.0f;
float const BlastLength             = 60.0f;
float const BlastHalfWidth          = 7.0f;
float const TetherRadius            = 10.0f;
float const ShardHalfWidth          = 2.5f;

Position const ArenaCenter          = { 91.59f, 3442.95f, -250.14f };

// The places where the scorpids sleep (the ends of LegionCore's paths 10226300 to 10226331)
std::pair<float, float> const ScorpidPlaces[] =
{
    {   67.6f, 3418.8f }, {   71.7f, 3410.9f }, {   80.6f, 3411.8f }, {   91.3f, 3409.6f },
    {   98.5f, 3407.3f }, {   74.7f, 3416.2f }, {  104.1f, 3412.2f }, {   84.3f, 3405.9f },
    {  116.5f, 3420.4f }, {  121.7f, 3458.6f }, {  124.4f, 3462.2f }, {  127.3f, 3454.2f },
    {  127.6f, 3447.5f }, {  124.9f, 3443.8f }, {  123.4f, 3434.7f }, {  121.0f, 3425.3f },
    {   68.9f, 3468.8f }, {   62.3f, 3464.7f }, {   61.0f, 3456.5f }, {   53.8f, 3452.4f },
    {   57.6f, 3444.8f }, {   53.7f, 3438.2f }, {   61.1f, 3433.6f }, {   59.6f, 3424.9f },
    {  115.7f, 3464.9f }, {   78.7f, 3474.2f }, {   81.3f, 3479.0f }, {   90.5f, 3479.3f },
    {   97.3f, 3476.0f }, {  101.4f, 3480.1f }, {  105.4f, 3474.8f }, {  112.2f, 3474.9f }
};
}

// 102263 - Skorpyron
struct boss_skorpyron : public NightholdBossAI
{
    boss_skorpyron(Creature* creature) : NightholdBossAI(creature, DATA_SKORPYRON, ArenaCenter, ArenaRadius)
    {
        me->m_SightDistance = 60.0f;
    }

    void Reset() override
    {
        NightholdBossAI::Reset();
        _blast = AimedCast();
        _tethers.clear();
        _lostHealth = 0;
        _energy = 0;
        _shellEnd = 0;
        _isBroken = false;
        me->SetControlled(false, UNIT_STATE_STUNNED);
        SetEnergy(me, 0);
    }

    void JustEngagedWith(Unit* who) override
    {
        NightholdBossAI::JustEngagedWith(who);
        GrowShell(false);
        for (uint8 place = 0; place < std::size(ScorpidPlaces); ++place)
            PlaceScorpid(place);

        events.ScheduleEvent(EVENT_ARCANOSLASH, 6s);
        events.ScheduleEvent(EVENT_FOCUSED_BLAST, 13s);
        events.ScheduleEvent(EVENT_CALL_OF_THE_SCORPID, 22s);
        scheduler.Schedule(1s, [this](TaskContext context)
        {
            EverySecond();
            context.Repeat(1s);
        });
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType type, SpellSchoolMask school) override
    {
        NightholdBossAI::DamageTaken(attacker, damage, type, school);

        // Each part of the shell that breaks off is one fortieth of his health.
        if (!IsFighting() || _isBroken || !_shellEnd)
            return;

        _lostHealth += damage;
        if (_lostHealth < me->GetMaxHealth() / 40)
            return;

        _lostHealth = 0;
        scheduler.Schedule(1ms, [this](TaskContext /*context*/) { DropFragments(); });
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        NightholdBossAI::OnSpellCast(spell);
        if (spell->Id == SpellFor(me, SPELL_FOCUSED_BLAST))
            Blast();
        else if (spell->Id == SpellFor(me, SPELL_SHOCKWAVE))
            Shockwave();
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        summon->DespawnOrUnsummon(5s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!RunFight(diff))
            return;

        // Nobody drags him out of his room.
        if (me->GetExactDist2d(ArenaCenter) > LeashRadius + 10.0f)
        {
            EnterEvadeMode(EVADE_REASON_BOUNDARY);
            return;
        }

        if (_isBroken || _blast.IsRunning(me))
            return;

        RunEvents();
        if (!me->HasUnitState(UNIT_STATE_CASTING))
            DoMeleeAttackIfReady();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_FOCUSED_BLAST:
                events.Repeat(33s);
                events.DelayEvents(5s);
                if (Player* target = PickFarFighter(me, ArenaCenter, ArenaRadius))
                {
                    DCPandaria::SayIfText(me, SAY_BLAST);
                    _blast.Start(me, target, SPELL_FOCUSED_BLAST);
                }
                break;
            case EVENT_CALL_OF_THE_SCORPID:
                events.Repeat(20s);
                CallScorpids();
                break;
            case EVENT_ARCANOSLASH:
                events.Repeat(10s);
                Slash();
                break;
            default:
                break;
        }
    }

protected:
    void CleanUp() override
    {
        for (uint32 aura : { SPELL_ARCANE_TETHER, SPELL_BROKEN_SHARD })
            RemoveAuraFromPlayers(me, aura);
        me->SetControlled(false, UNIT_STATE_STUNNED);
    }

private:
    struct Tether
    {
        ObjectGuid mark;
        ObjectGuid player;
        uint8 age;
    };

    void EverySecond()
    {
        UpdateShell();
        UpdateTethers();
        WakeScorpidsNearPlayers();
        ShowShelter();

        if (_isBroken)
            return;

        // 100 energy take 84 seconds
        _energy = std::min<uint32>(_energy + (++_energyTick % 5 ? 1 : 2), 100);
        SetEnergy(me, _energy);
        if (_energy >= 100 && !me->HasUnitState(UNIT_STATE_CASTING))
        {
            DCPandaria::SayIfText(me, SAY_SHOCKWAVE);
            DoCastSelf(SPELL_SHOCKWAVE);
        }
    }

    // ---- the shell -------------------------------------------------------------------------------------------------
    int32 HealthLeft() const { return int32(std::ceil(me->GetHealthPct())); }

    // 25 stacks, one for each percent of health down to the next quarter. The last one never breaks.
    void GrowShell(bool isInfused)
    {
        int32 const health = HealthLeft();
        _shellEnd = health > 75 ? 75 : health > 50 ? 50 : health > 25 ? 25 : 0;
        _lostHealth = 0;
        me->AddAura(SpellFor(me, SPELL_EXOSKELETON), me);
        if (isInfused)
            me->AddAura(SpellFor(me, SPELL_INFUSED_EXOSKELETON), me);
        UpdateShell();
    }

    void UpdateShell()
    {
        if (_isBroken)
            return;

        int32 const stacks = std::min(HealthLeft() - _shellEnd, 25);
        if (stacks > 0)
        {
            if (Aura* shell = GetAuraFor(me, SPELL_EXOSKELETON))
                shell->SetStackAmount(uint8(stacks));
        }
        else if (_shellEnd)
            BreakShell();
    }

    void BreakShell()
    {
        _isBroken = true;
        me->InterruptNonMeleeSpells(false);
        RemoveAuraFor(me, SPELL_EXOSKELETON);
        DoCastSelf(SPELL_VULNERABILITY, true);
        me->SetControlled(true, UNIT_STATE_STUNNED);
        events.DelayEvents(15s);
        scheduler.Schedule(15s, [this](TaskContext /*context*/)
        {
            _isBroken = false;
            RemoveAuraFor(me, SPELL_VULNERABILITY);
            me->SetControlled(false, UNIT_STATE_STUNNED);
            GrowShell(true);
        });
    }

    // Splinters hit everybody, and a shard stays where they come down.
    void DropFragments()
    {
        Player* target = PickFighter(me->GetMap(), ArenaCenter, ArenaRadius);
        if (!target)
            return;

        Position const place = GroundPoint(me, target->GetPosition(), frand(1.0f, 6.0f), RandomAngle());
        if (Creature* shard = me->SummonCreature(NPC_CRYSTALLINE_SHARD, place, TEMPSUMMON_TIMED_DESPAWN,
            155 * IN_MILLISECONDS))
        {
            MakeProp(shard);
            ShowLook(shard, SPELL_SHARD_LOOK);
        }

        for (Player* player : Fighters())
            Strike(me, player, SPELL_CRYSTALLINE_FRAGMENTS, 12);
    }

    // True if a shard stands between him and the player.
    bool IsSheltered(Player const* player)
    {
        bool isSheltered = false;
        float const angle = me->GetAngle(player);
        ForEachSummon(NPC_CRYSTALLINE_SHARD, [&](Creature* shard)
        {
            if (DistanceToRay(me->GetPosition(), angle, shard->GetPosition()) <= ShardHalfWidth
                && me->GetExactDist2d(shard) < me->GetExactDist2d(player))
                isSheltered = true;
        });

        return isSheltered;
    }

    void ShowShelter()
    {
        for (Player* player : Fighters())
        {
            if (IsBot(player))
                continue;

            if (IsSheltered(player))
                HoldAura(me, player, SPELL_BROKEN_SHARD, 1500ms);
            else
                RemoveAuraFor(player, SPELL_BROKEN_SHARD);
        }
    }

    // ---- his attacks -----------------------------------------------------------------------------------------------
    void Shockwave()
    {
        _energy = 0;
        SetEnergy(me, 0);
        for (Player* player : Fighters())
        {
            if (IsSheltered(player))
                continue;

            Strike(me, player, SPELL_SHOCKWAVE_HIT, 30);
            PushFrom(me->GetPosition(), player, 15.0f, 8.0f);
        }
        ForEachSummon(NPC_CRYSTALLINE_SHARD, [](Creature* shard) { shard->DespawnOrUnsummon(200ms); });
    }

    void Blast()
    {
        for (Player* player : Fighters())
        {
            if (me->GetExactDist2d(player) > BlastLength
                || DistanceToRay(me->GetPosition(), me->GetOrientation(), player->GetPosition()) > BlastHalfWidth)
                continue;

            Strike(me, player, SPELL_FOCUSED_BLAST_HIT, 25);
            if (player->IsAlive() && !IsBot(player))
                HoldAura(me, player, SPELL_FOCUSED_BLAST_HIT, 4s);
        }
    }

    // Two blows to the front. Each tethers the one who holds him to the place where he stands.
    void Slash()
    {
        for (Milliseconds delay : { 1ms, 900ms })
            scheduler.Schedule(delay, [this](TaskContext /*context*/)
            {
                Unit* victim = me->GetVictim();
                if (_isBroken || !victim || !me->IsWithinDist(victim, 18.0f))
                    return;

                me->CastSpell(victim, SPELL_ARCANOSLASH, true);
                if (Player* player = victim->ToPlayer())
                    if (Creature* mark = PlaceMark(me, player->GetPosition(), 60s, SPELL_ARCANE_TETHER_LOOK))
                        _tethers.push_back({ mark->GetGUID(), player->GetGUID(), 0 });
            });
    }

    void UpdateTethers()
    {
        std::unordered_map<ObjectGuid, uint32> held;
        std::vector<Tether> kept;
        for (Tether tether : _tethers)
        {
            Creature* mark = me->GetMap()->GetCreature(tether.mark);
            Player* player = ObjectAccessor::GetPlayer(*me, tether.player);
            ++tether.age;
            if (mark && player && player->IsAlive() && player->IsWithinDist2d(mark, TetherRadius)
                && (!IsBot(player) || tether.age <= 12))
            {
                ++held[tether.player];
                kept.push_back(tether);
            }
            else if (mark)
                mark->DespawnOrUnsummon();
        }
        _tethers = kept;

        for (auto const& [guid, count] : held)
            if (Player* player = ObjectAccessor::GetPlayer(*me, guid))
            {
                uint32 const stacks = IsBot(player) ? std::min<uint32>(count, 3) : count;
                if (Aura* aura = HoldAura(me, player, SPELL_ARCANE_TETHER, 1500ms))
                    aura->SetStackAmount(uint8(std::min<uint32>(stacks, 99)));
                Strike(me, player, SPELL_ARCANE_TETHER_DAMAGE, 6 * stacks, float(stacks));
            }
    }

    // ---- the scorpids ----------------------------------------------------------------------------------------------
    // Every eighth is a volatile one on heroic.
    void PlaceScorpid(uint8 place)
    {
        uint32 const entry = IsHeroic() && place % 8 == 0 ? NPC_VOLATILE_SCORPID : NPC_CRYSTALLINE_SCORPID;
        Position spawn(ScorpidPlaces[place].first, ScorpidPlaces[place].second, ArenaCenter.GetPositionZ());
        spawn.SetOrientation(spawn.GetAngle(&ArenaCenter));
        if (Creature* scorpid = me->SummonCreature(entry, spawn, TEMPSUMMON_MANUAL_DESPAWN))
            scorpid->AI()->SetData(0, place);
    }

    std::size_t ScorpidsPerCall() const { return OnePer(me->GetMap(), 5, 2, 5); }

    void CallScorpids()
    {
        std::vector<ObjectGuid> asleep = GetScorpids(false);
        if (asleep.empty())
            return;

        if (Creature* scorpid = me->GetMap()->GetCreature(Acore::Containers::SelectRandomContainerElement(asleep)))
            WakeScorpids(scorpid->GetPosition());
    }

    // Who comes too close wakes them. Bots run about in the room, so there is an end to it.
    void WakeScorpidsNearPlayers()
    {
        if (GetScorpids(true).size() >= 2 * ScorpidsPerCall())
            return;

        for (ObjectGuid const& guid : GetScorpids(false))
            if (Creature* scorpid = me->GetMap()->GetCreature(guid))
                if (!GetFighters(me->GetMap(), scorpid->GetPosition(), 5.0f).empty())
                {
                    WakeScorpids(scorpid->GetPosition());
                    return;
                }
    }

    void WakeScorpids(Position const& place)
    {
        std::vector<Creature*> sleepers;
        for (ObjectGuid const& guid : GetScorpids(false))
            if (Creature* scorpid = me->GetMap()->GetCreature(guid))
                if (scorpid->GetExactDist2d(place) <= 15.0f)
                    sleepers.push_back(scorpid);

        std::sort(sleepers.begin(), sleepers.end(), [&place](Creature* left, Creature* right)
        {
            return left->GetExactDist2d(place) < right->GetExactDist2d(place);
        });
        if (sleepers.size() > ScorpidsPerCall())
            sleepers.resize(ScorpidsPerCall());

        for (Creature* scorpid : sleepers)
        {
            uint8 const number = uint8(scorpid->AI()->GetData(0));
            scorpid->AI()->DoAction(ACTION_START);
            scheduler.Schedule(20s, [this, number](TaskContext /*context*/) { PlaceScorpid(number); });
        }
    }

    std::vector<ObjectGuid> GetScorpids(bool isAwake)
    {
        std::vector<ObjectGuid> scorpids;
        for (uint32 entry : { NPC_CRYSTALLINE_SCORPID, NPC_VOLATILE_SCORPID })
            ForEachSummon(entry, [&scorpids, isAwake](Creature* scorpid)
            {
                if (scorpid->IsAlive() && scorpid->HasUnitFlag(UNIT_FLAG_NOT_SELECTABLE) != isAwake)
                    scorpids.push_back(scorpid->GetGUID());
            });

        return scorpids;
    }

    AimedCast _blast;
    std::vector<Tether> _tethers;
    uint32 _lostHealth = 0;
    uint32 _energy = 0;
    uint32 _energyTick = 0;
    int32 _shellEnd = 0;
    bool _isBroken = false;
};

// 103217 - Crystalline Scorpid, 103224 - Volatile Scorpid
struct npc_skorpyron_scorpid : public NightholdAddAI
{
    npc_skorpyron_scorpid(Creature* creature) : NightholdAddAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_IMMUNE_TO_PC);
    }

    void SetData(uint32 /*type*/, uint32 data) override { _place = data; }
    uint32 GetData(uint32 /*type*/) const override { return _place; }

    void DoAction(int32 action) override
    {
        if (action != ACTION_START)
            return;

        DoCastSelf(SPELL_BURROW, true);
        me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_IMMUNE_TO_PC);
        me->SetReactState(REACT_AGGRESSIVE);
        DoZoneInCombat(me, 100.0f);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_BOON, 12s);
        if (me->GetEntry() == NPC_CRYSTALLINE_SCORPID)
            events.ScheduleEvent(EVENT_ENERGY_SURGE, 5s);
        else
        {
            ShowLook(me, SPELL_VOLATILE_CHITIN_LOOK);
            events.ScheduleEvent(EVENT_SWARM, 1s);
        }
    }

    void JustDied(Unit* /*killer*/) override
    {
        if (me->GetEntry() != NPC_VOLATILE_SCORPID)
            return;

        for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), 15.0f))
            Strike(me, player, SPELL_VOLATILE_CHITIN, 25);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_ENERGY_SURGE:
                DoCastVictim(SPELL_ENERGY_SURGE);
                events.Repeat(5s);
                break;
            case EVENT_BOON:
                DoCastSelf(SPELL_BOON_OF_THE_SCORPID, true);
                events.Repeat(10s);
                break;
            case EVENT_SWARM:
            {
                std::list<Creature*> scorpids;
                me->GetCreatureListWithEntryInGrid(scorpids, NPC_CRYSTALLINE_SCORPID, 10.0f);
                for (Creature* scorpid : scorpids)
                    if (scorpid->IsAlive() && scorpid->IsInCombat())
                        HoldAura(me, scorpid, SPELL_SCORPID_SWARM, 2500ms);
                events.Repeat(2s);
                break;
            }
            default:
                break;
        }
    }

private:
    uint32 _place = 0;
};

void AddSC_dc_boss_skorpyron()
{
    RegisterNightholdCreatureAI(boss_skorpyron);
    RegisterNightholdCreatureAI(npc_skorpyron_scorpid);
}
