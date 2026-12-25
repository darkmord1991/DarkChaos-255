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
 * Tomb of Sargeras: Goroth.
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/TombOfSargeras/boss_Goroth.cpp), GPL-2.0-or-later like
 * TrinityCore, on which it is built.
 *
 *   boss_goroth_dc                     creature 115844
 *
 * The fight: Burning Armor on the tank explodes after 6 seconds and leaves Melted Armor, so two tanks take turns.
 * Infernal Spikes come out of the floor under players and stay. They are the only cover against Infernal Burning (once
 * a minute), and each one a Shattering Star flies through takes a share of its blow. Comets, the burning armor, the
 * star and the eruptions destroy spikes. Heroic: Fel Eruption throws pools into the room.
 *
 * DC deltas vs LegionCore:
 *   * No Brimstone Infernals (Mythic).
 *   * The spikes hold the line of sight in the script (IsBehindSpike), not as an object with a wall. The star is worked
 *     out when it lands: the spikes on the straight line from Goroth to his aim are the ones it goes through.
 *   * Bots neither run behind a spike nor lead the star: while a spike stands, they count as behind it, and a star
 *     aimed at a bot goes through one spike. Comets, spikes and the armor take at most a part of a bot's health. If no
 *     spike stands, Infernal Burning hurts them badly, but it burns on them for a shorter time.
 */

#include "tomb_of_sargeras_dc.h"

using namespace TombOfSargeras;
using namespace DCLegionToS;

namespace
{
enum GorothSpells
{
    SPELL_BURNING_ARMOR         = 231363,
    SPELL_BURNING_ERUPTION      = 231395,
    SPELL_MELTED_ARMOR          = 234264,
    SPELL_CRASHING_COMET_MARK   = 232249,
    SPELL_CRASHING_COMET        = 230345,
    SPELL_INFERNAL_SPIKE_CAST   = 233050,       // look of the summoning
    SPELL_INFERNAL_SPIKE        = 233021,
    SPELL_SHATTERING_STAR       = 233272,
    SPELL_SHATTERING_NOVA       = 233283,
    SPELL_STAR_BURN             = 236329,
    SPELL_INFERNAL_BURNING      = 233062,
    SPELL_FEL_CENTRUM           = 234331,       // look of a pool
    SPELL_FEL_POOL              = 230348
};

enum GorothTexts
{
    TEXT_AGGRO                  = 1,
    TEXT_SPIKES                 = 6,
    TEXT_BURNING_ANNOUNCE       = 4,
    TEXT_BURNING                = 5,
    TEXT_KILL_1                 = 7,
    TEXT_KILL_2                 = 9,
    TEXT_KILL_3                 = 10,
    TEXT_COMET                  = 11,
    TEXT_DEATH                  = 12
};

enum GorothEvents
{
    EVENT_BURNING_ARMOR         = 1,
    EVENT_CRASHING_COMET,
    EVENT_INFERNAL_SPIKE,
    EVENT_SHATTERING_STAR,
    EVENT_FEL_ERUPTION
};

Position const ArenaCenter      = { 6100.85f, -795.70f, 2971.72f, 0.0f };
float const ArenaRadius         = 70.0f;
float const SpikeRadius         = 5.0f;
float const SpikeCover          = 4.0f;         // how far beside the line a spike still covers somebody
float const CometRadius         = 10.0f;
float const PoolRadius          = 5.0f;
uint8 const PoolsPerEruption    = 8;

// The four corners the Fel Eruption comes from: the angle from the centre of the hall.
float const EruptionCorners[]   = { 0.785f, 2.356f, 3.927f, 5.498f };
}

// 115844 - Goroth
struct boss_goroth_dc : public ToSBossAI
{
    boss_goroth_dc(Creature* creature) : ToSBossAI(creature, DATA_GOROTH, ArenaCenter, ArenaRadius) { }

    void Reset() override
    {
        BossAI::Reset();
        _stars = 0;
        _energy = 0;
        _energyTimer = 0;
        _armored.Clear();
        SetEnergy(me, 0);
    }

    void JustEngagedWith(Unit* who) override
    {
        if (!BeginFight(who))
            return;

        Say(me, TEXT_AGGRO);
        events.ScheduleEvent(EVENT_INFERNAL_SPIKE, 4s);
        events.ScheduleEvent(EVENT_CRASHING_COMET, 8s);
        events.ScheduleEvent(EVENT_BURNING_ARMOR, 10s);
        events.ScheduleEvent(EVENT_SHATTERING_STAR, 24s);
        if (IsHeroic())
            events.ScheduleEvent(EVENT_FEL_ERUPTION, 30s);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            Say(me, RAND(TEXT_KILL_1, TEXT_KILL_2, TEXT_KILL_3));
    }

    void JustDied(Unit* killer) override
    {
        Say(me, TEXT_DEATH);
        ToSBossAI::JustDied(killer);
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
        if (summon->GetEntry() != NPC_INFERNAL_SPIKE)
            return;

        MakeProp(summon);
        MakeSteadfast(summon);
    }

    // Infernal Burning has hit: it takes every spike with it.
    void OnSpellCast(SpellInfo const* spellInfo) override
    {
        BossAI::OnSpellCast(spellInfo);
        if (spellInfo->Id != SpellFor(me, SPELL_INFERNAL_BURNING))
            return;

        Uncover();
        for (Player* player : Fighters())
            if (Aura* burn = IsBot(player) ? GetAuraFor(player, SPELL_INFERNAL_BURNING, me->GetGUID()) : nullptr)
                burn->SetDuration(4 * IN_MILLISECONDS);
        for (Creature* spike : GetSpikes())
            Shatter(spike);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateFight(diff))
            return;

        events.Update(diff);
        _energyTimer += diff;
        while (_energyTimer >= 1000)
        {
            _energyTimer -= 1000;
            if (_energy < 200)
                ++_energy;
            SetEnergy(me, _energy * 10 / 6);
            RelieveTank(me, SPELL_MELTED_ARMOR, 1, ArenaRadius);
        }

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        // 100 energy after a minute.
        if (_energy >= 60)
        {
            _energy = 0;
            Say(me, TEXT_BURNING_ANNOUNCE);
            Say(me, TEXT_BURNING);
            if (me->CastSpell(me, SPELL_INFERNAL_BURNING, false) == SPELL_CAST_OK)
                scheduler.Schedule(5700ms, [this](TaskContext const& /*context*/)
                {
                    CoverPlayers();
                });
            return;
        }

        RunEvents();
        DoMeleeAttackIfReady();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_BURNING_ARMOR:
                if (Unit* victim = me->GetVictim())
                {
                    _armored = victim->GetGUID();
                    me->CastSpell(victim, SPELL_BURNING_ARMOR, true);
                    scheduler.Schedule(6s, [this](TaskContext const& /*context*/)
                    {
                        ExplodeArmor();
                    });
                }
                events.Repeat(24s);
                break;
            case EVENT_CRASHING_COMET:
                Say(me, TEXT_COMET);
                CallComets();
                events.Repeat(18s);
                break;
            case EVENT_INFERNAL_SPIKE:
                CallSpikes();
                events.Repeat(16s);
                break;
            case EVENT_SHATTERING_STAR:
                ThrowStar();
                ++_stars;
                events.Repeat(_stars >= 4 ? 50s : 60s);
                break;
            case EVENT_FEL_ERUPTION:
                EruptFel();
                events.Repeat(30s);
                break;
            default:
                break;
        }
    }

protected:
    void EndFight() override
    {
        Uncover();
        for (uint32 spellId : { SPELL_BURNING_ARMOR, SPELL_MELTED_ARMOR, SPELL_CRASHING_COMET,
            SPELL_CRASHING_COMET_MARK,
            SPELL_SHATTERING_STAR, SPELL_STAR_BURN, SPELL_INFERNAL_BURNING })
            RemoveAuraFromPlayers(me, spellId);
    }

private:
    std::vector<Creature*> GetSpikes() const
    {
        std::vector<Creature*> spikes;
        for (ObjectGuid const& guid : summons)
            if (guid.GetEntry() == NPC_INFERNAL_SPIKE)
                if (Creature* spike = me->GetMap()->GetCreature(guid))
                    if (spike->IsAlive())
                        spikes.push_back(spike);

        return spikes;
    }

    // Without the look of a blow: whatever destroys a spike has its own.
    static void Shatter(Creature* spike)
    {
        spike->DespawnOrUnsummon(500ms);
        spike->KillSelf();
    }

    void ShatterSpikesAround(Position const& place, float radius)
    {
        for (Creature* spike : GetSpikes())
            if (spike->IsWithinDist2d(&place, radius))
                Shatter(spike);
    }

    void ExplodeArmor()
    {
        Player* bearer = ObjectAccessor::GetPlayer(*me, _armored);
        _armored.Clear();
        if (!bearer || !bearer->IsAlive() || !me->IsInCombat())
            return;

        float const radius = ByMode(me, 10.0f, 25.0f);
        ShowBlast(me, bearer->GetPosition(), SPELL_BURNING_ERUPTION);
        for (Player* player : GetFighters(me->GetMap(), bearer->GetPosition(), radius))
        {
            // Bots around the tank do not run: they lose a part of their health and keep their armor.
            if (player != bearer && IsBot(player))
            {
                StrikeSparing(me, player, SPELL_BURNING_ERUPTION, 15);
                continue;
            }

            StrikeWith(me, player, SPELL_BURNING_ERUPTION);
            if (player->IsAlive())
                me->AddAura(SpellFor(me, SPELL_MELTED_ARMOR), player);
        }

        ShatterSpikesAround(bearer->GetPosition(), radius);
    }

    void CallComets()
    {
        for (Player* player : PickVictims(me, ArenaRadius, ByRaidSize(me, 2, 3), SPELL_CRASHING_COMET_MARK))
        {
            me->AddAura(SpellFor(me, SPELL_CRASHING_COMET_MARK), player);
            ObjectGuid const guid = player->GetGUID();
            scheduler.Schedule(5s, [this, guid](TaskContext const& /*context*/)
            {
                Player* target = ObjectAccessor::GetPlayer(*me, guid);
                if (!target || !me->IsInCombat())
                    return;

                ShowBlast(me, target->GetPosition(), SPELL_CRASHING_COMET);
                for (Player* hit : GetFighters(me->GetMap(), target->GetPosition(), CometRadius))
                {
                    // The fire that goes on burning is for those who let themselves be hit; bots only carry their own
                    // comet.
                    StrikeSparing(me, hit, SPELL_CRASHING_COMET, 12);
                    if (hit->IsAlive() && (!IsBot(hit) || hit == target))
                        if (Aura* burn = me->AddAura(SpellFor(me, SPELL_CRASHING_COMET), hit))
                            if (IsBot(hit))
                                burn->SetDuration(6 * IN_MILLISECONDS);
                }

                ShatterSpikesAround(target->GetPosition(), CometRadius);
            });
        }
    }

    void CallSpikes()
    {
        DoCastSelf(SPELL_INFERNAL_SPIKE_CAST, true);
        for (Player* player : PickVictims(me, ArenaRadius, ByRaidSize(me, 2, 3)))
        {
            Position const place = player->GetPosition();
            scheduler.Schedule(2500ms, [this, place](TaskContext const& /*context*/)
            {
                if (!me->IsInCombat())
                    return;

                if (me->SummonCreature(NPC_INFERNAL_SPIKE, place, TEMPSUMMON_TIMED_DESPAWN,
                    10 * MINUTE * IN_MILLISECONDS))
                    BlastAt(me, place, SpikeRadius, SPELL_INFERNAL_SPIKE, 12);
            });
        }
    }

    void ThrowStar()
    {
        std::vector<Player*> const aims = PickCarriers(me, ArenaRadius, 1);
        if (aims.empty())
            return;

        Player* aim = aims.front();
        ObjectGuid const guid = aim->GetGUID();
        if (Aura* mark = me->AddAura(SpellFor(me, SPELL_SHATTERING_STAR), aim))
            mark->SetDuration(6 * IN_MILLISECONDS);

        scheduler.Schedule(7s, [this, guid](TaskContext const& /*context*/)
        {
            Player* target = ObjectAccessor::GetPlayer(*me, guid);
            if (!target || !me->IsInCombat())
                return;

            LandStar(target);
        });
    }

    void LandStar(Player* aim)
    {
        float const angle = me->GetAngle(aim);
        float const reach = me->GetExactDist2d(aim);
        uint32 touched = 0;
        for (Creature* spike : GetSpikes())
        {
            bool const isOnTheWay = me->GetExactDist2d(spike) <= reach + SpikeCover
                && DistanceToRay(me->GetPosition(), angle, spike->GetPosition()) <= SpikeCover;
            // A bot does not lead the star: it goes through one spike, wherever that stands.
            if (!isOnTheWay && (!IsBot(aim) || touched))
                continue;

            Shatter(spike);
            ++touched;
            if (IsBot(aim))
                break;
        }

        ShowBlast(me, aim->GetPosition(), SPELL_SHATTERING_NOVA);
        for (Player* player : Fighters())
            StrikeWith(me, player, SPELL_SHATTERING_NOVA, 1.0f / float(1 + touched));

        if (!touched && aim->IsAlive() && !IsBot(aim))
            me->AddAura(SpellFor(me, SPELL_STAR_BURN), aim);
    }

    // True if a spike stands between Goroth and the player.
    bool IsBehindSpike(Player* player, std::vector<Creature*> const& spikes) const
    {
        if (IsBot(player))
            return !spikes.empty();

        float const angle = me->GetAngle(player);
        float const reach = me->GetExactDist2d(player);
        return std::any_of(spikes.begin(), spikes.end(), [&](Creature* spike)
        {
            return me->GetExactDist2d(spike) < reach
                && DistanceToRay(me->GetPosition(), angle, spike->GetPosition()) <= SpikeCover;
        });
    }

    // Just before the fire comes: whoever stands behind a spike now is out of its sight.
    void CoverPlayers()
    {
        if (!me->IsInCombat())
            return;

        std::vector<Creature*> const spikes = GetSpikes();
        uint32 const id = SpellFor(me, SPELL_INFERNAL_BURNING);
        for (Player* player : Fighters())
            if (IsBehindSpike(player, spikes))
            {
                player->ApplySpellImmune(id, IMMUNITY_ID, id, true);
                _covered.push_back(player->GetGUID());
            }
    }

    void Uncover()
    {
        uint32 const id = SpellFor(me, SPELL_INFERNAL_BURNING);
        for (ObjectGuid const& guid : _covered)
            if (Player* player = ObjectAccessor::GetPlayer(*me, guid))
                player->ApplySpellImmune(id, IMMUNITY_ID, id, false);

        _covered.clear();
    }

    void EruptFel()
    {
        float const corner = EruptionCorners[urand(0, 3)];
        for (uint8 i = 0; i < PoolsPerEruption; ++i)
        {
            Position const place = PointFrom(ArenaCenter, frand(12.0f, 55.0f), corner + frand(-0.7f, 0.7f));
            PlaceMark(me, place, 7s, SPELL_FEL_CENTRUM);
            scheduler.Schedule(7s, [this, place](TaskContext const& /*context*/)
            {
                if (!me->IsInCombat())
                    return;

                PlacePool(me, place, PoolRadius, 20s, SPELL_FEL_CENTRUM, SPELL_FEL_POOL);
                ShatterSpikesAround(place, PoolRadius);
            });
        }
    }

    ObjectGuid _armored;
    GuidVector _covered;
    uint8 _stars = 0;
    int32 _energy = 0;          // seconds towards the next Infernal Burning
    uint32 _energyTimer = 0;
};

void AddSC_boss_goroth_dc()
{
    RegisterToSCreatureAI(boss_goroth_dc);
}
