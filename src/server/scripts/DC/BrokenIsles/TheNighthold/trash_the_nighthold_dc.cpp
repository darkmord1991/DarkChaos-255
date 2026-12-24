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
 * The Nighthold (map 1530) - the creatures on the ways to the Chronomatic Anomaly and to Trilliax
 *
 * Ported from SylvaniaCore (src/server/scripts/BrokenIsles/TheNighthold/the_nighthold.cpp), which is GPL-2.0-or-later.
 * The slimes have no script there or in LegionCore: they are written after the texts of their spells and the timers of
 * a BfA world database.
 *
 * Script list:
 *   npc_torm_the_brute              creature 115914
 *   npc_fulminant                   creature 111081
 *   npc_pulsauron                   creature 111071
 *   npc_chaotoid                    creature 111075
 *   npc_putrid_sludge               creature 112251, 113512
 *
 * Torm hits the door to the Nightwell until the raid comes; the door opens when he is dead (the instance script does
 * that). Fulminants load themselves up with everybody they strike and burst at 100 energy. A Pulsauron only turns
 * slowly and fires its beam straight ahead. Chaotoids pull the raid together, and where a Fulminant or a Pulsauron
 * stands by that is their moment. Putrid Sludges leave pools behind.
 *
 * DC deltas vs SylvaniaCore:
 *   * Cones, beams and shared blows are worked out by the scripts, not by the spells.
 *   * Torm's boulder takes 45 percent of the health of those it hits instead of 90.
 *   * Pulsauron's shield takes three quarters of what players in front of it do, not all of it, and nothing of what
 *     bots do: they would stay there. Its second body (111073) is not used.
 *   * The slimes do not run after a player they have fixed on (Sludge Crawl).
 */

#include "the_nighthold_dc.h"

using namespace Nighthold;
using namespace DCNighthold;

namespace
{
enum TrashSpells
{
    // Torm the Brute
    SPELL_HIT_DOOR_1            = 230873,
    SPELL_HIT_DOOR_2            = 230880,
    SPELL_DEVASTATING_STRIKE    = 230438,
    SPELL_BOULDER_STRIKE        = 231086,
    SPELL_BOULDER_STRIKE_HIT    = 231124,
    SPELL_RUMBLING_BLOW         = 230482,

    // Fulminant
    SPELL_SCATTER               = 221172,
    SPELL_SCATTER_SHARED        = 221189,       // knows the damage all around the victim share
    SPELL_SCATTER_LOOK          = 221191,
    SPELL_FULMINATE             = 221164,

    // Pulsauron
    SPELL_SHIELD                = 205647,
    SPELL_BEAM                  = 221153,

    // Chaotoid
    SPELL_RELEASE_THE_VOID      = 221158,       // hits with 221156
    SPELL_RELEASE_THE_VOID_HIT  = 221156,
    SPELL_COMPRESS_THE_VOID     = 221160,

    // Putrid Sludge
    SPELL_SLOP_BURST            = 214181,       // hits with 223865
    SPELL_SLOP_BURST_HIT        = 223865,
    SPELL_VILE_SLUDGE           = 223539,       // on those who stand in a pool
    SPELL_SLIME_POOL            = 223601        // the burst of the dying slime
};

enum TrashEvents
{
    EVENT_DEVASTATING_STRIKE    = 1,
    EVENT_BOULDER_STRIKE,
    EVENT_BOULDER_LANDS,
    EVENT_RUMBLING_BLOW,

    EVENT_SCATTER,

    EVENT_BEAM,
    EVENT_TURN,

    EVENT_RELEASE,
    EVENT_COMPRESS,

    EVENT_SLOP_BURST,
    EVENT_VILE_SLUDGE
};

float const StrikeWidth         = 80.0f * float(M_PI) / 180.0f;
float const StrikeLength        = 14.0f;
float const BlowRadius          = 8.0f;
float const BoulderRadius       = 7.0f;

float const ScatterRadius       = 20.0f;
float const FulminateRadius     = 15.0f;

float const BeamLength          = 100.0f;
float const BeamHalfWidth       = 2.0f;
float const TurnPerSecond       = 2.0f * float(M_PI) / 180.0f;      // three minutes for a whole turn

float const CompressRadius      = 60.0f;
float const PoolRadius          = 3.0f;

// The share of a blow that is divided among those it hits. Whoever takes it alone still survives it.
int32 ShareOf(Unit const* target, int32 amount, std::size_t targets)
{
    return std::min<int32>(amount / int32(targets), int32(target->CountPctFromMaxHealth(45)));
}
}

// 115914 - Torm the Brute
struct npc_torm_the_brute : public NightholdAddAI
{
    npc_torm_the_brute(Creature* creature) : NightholdAddAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_DEVASTATING_STRIKE, 6s);
        events.ScheduleEvent(EVENT_BOULDER_STRIKE, 13s);
        events.ScheduleEvent(EVENT_RUMBLING_BLOW, 17s);
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        if (spell->Id == SpellFor(me, SPELL_DEVASTATING_STRIKE))
            HitCone();
        else if (spell->Id == SpellFor(me, SPELL_RUMBLING_BLOW))
            HitAround();
        else if (spell->Id == SpellFor(me, SPELL_BOULDER_STRIKE))
            ThrowBoulder(spell);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!me->IsEngaged())
        {
            HitDoor(diff);
            return;
        }

        // He keeps the direction of his strike until it is done.
        if (!_strike.IsRunning(me))
            NightholdAddAI::UpdateAI(diff);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_DEVASTATING_STRIKE:
                events.Repeat(22s);
                if (Unit* victim = me->GetVictim())
                    _strike.Start(me, victim, SPELL_DEVASTATING_STRIKE);
                break;
            case EVENT_BOULDER_STRIKE:
                events.Repeat(11s);
                if (Player* target = PickFarFighter(me, me->GetPosition(), 40.0f))
                {
                    _boulderTarget = target->GetGUID();
                    DoCast(target, SPELL_BOULDER_STRIKE);
                }
                break;
            case EVENT_BOULDER_LANDS:
                LandBoulder();
                break;
            case EVENT_RUMBLING_BLOW:
                events.Repeat(18s);
                DoCastSelf(SPELL_RUMBLING_BLOW);
                break;
            default:
                break;
        }
    }

private:
    void HitDoor(uint32 diff)
    {
        if (_doorTime > diff)
        {
            _doorTime -= diff;
            return;
        }

        _doorTime = urand(5, 15) * IN_MILLISECONDS;
        GameObject* door = me->FindNearestGameObject(GO_NIGHTWELL_DOOR, 40.0f);
        if (!door || me->IsInEvadeMode())
            return;

        FaceNow(me, door);
        me->CastSpell(door->GetPositionX(), door->GetPositionY(), door->GetPositionZ() + 4.0f,
            roll_chance_i(50) ? SPELL_HIT_DOOR_1 : SPELL_HIT_DOOR_2, false);
    }

    // Everybody in front of him shares it.
    void HitCone()
    {
        std::vector<Player*> hit;
        for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), StrikeLength))
            if (IsInCone(me->GetPosition(), me->GetOrientation(), StrikeWidth, StrikeLength, player->GetPosition()))
                hit.push_back(player);

        int32 const amount = LegionAmount(float(ValueOf(me, SPELL_DEVASTATING_STRIKE)));
        for (Player* player : hit)
        {
            StrikeFor(me, player, SPELL_DEVASTATING_STRIKE, SpareBot(player, ShareOf(player, amount, hit.size()), 25));
            PushFrom(me->GetPosition(), player, 12.0f, 6.0f);
        }
    }

    void HitAround()
    {
        int32 const amount = LegionAmount(float(ValueOf(me, SPELL_RUMBLING_BLOW, EFFECT_1)));
        for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), BlowRadius))
        {
            StrikeFor(me, player, SPELL_RUMBLING_BLOW, SpareBot(player, ShareOf(player, amount, 1), 20));
            PushFrom(me->GetPosition(), player, 12.0f, 6.0f);
        }
    }

    // It flies to where the target stands now.
    void ThrowBoulder(SpellInfo const* spell)
    {
        Unit* target = ObjectAccessor::GetUnit(*me, _boulderTarget);
        if (!target)
            return;

        _boulderPlace = target->GetPosition();
        float const flight = me->GetExactDist(target) / std::max(spell->Speed, 1.0f);
        events.ScheduleEvent(EVENT_BOULDER_LANDS, Milliseconds(uint32(flight * IN_MILLISECONDS)));
    }

    void LandBoulder()
    {
        me->CastSpell(_boulderPlace.GetPositionX(), _boulderPlace.GetPositionY(), _boulderPlace.GetPositionZ(),
            SPELL_BOULDER_STRIKE_HIT, true);
        for (Player* player : GetFighters(me->GetMap(), _boulderPlace, BoulderRadius))
            StrikeFor(me, player, SPELL_BOULDER_STRIKE_HIT,
                int32(player->CountPctFromMaxHealth(IsBot(player) ? 25 : 45)));
    }

    AimedCast _strike;
    ObjectGuid _boulderTarget;
    Position _boulderPlace;
    uint32 _doorTime = 10 * IN_MILLISECONDS;
};

// 111081 - Fulminant
struct npc_fulminant : public NightholdAddAI
{
    npc_fulminant(Creature* creature) : NightholdAddAI(creature) { }

    void Reset() override
    {
        NightholdAddAI::Reset();
        _energy = 0;
        SetEnergy(me, 0);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_SCATTER, 10s);
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        if (spell->Id != SpellFor(me, SPELL_FULMINATE))
            return;

        _energy = 0;
        SetEnergy(me, 0);
        int32 const amount = LegionAmount(float(ValueOf(me, SPELL_FULMINATE)));
        for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), FulminateRadius))
            StrikeFor(me, player, SPELL_FULMINATE, SpareBot(player, ShareOf(player, amount, 1), 25));
    }

    void ExecuteEvent(uint32 eventId) override
    {
        if (eventId != EVENT_SCATTER)
            return;

        events.Repeat(6s);
        if (_energy >= 100)
            DoCastSelf(SPELL_FULMINATE);
        else if (Unit* victim = me->GetVictim())
            Scatter(victim);
    }

private:
    // A blow for its victim and a second one for everybody around it to share. Each of them loads it up.
    void Scatter(Unit* victim)
    {
        if (DoCast(victim, SPELL_SCATTER) != SPELL_CAST_OK)
            return;

        std::vector<Player*> const hit = GetFighters(me->GetMap(), victim->GetPosition(), ScatterRadius);
        int32 const amount = LegionAmount(float(ValueOf(me, SPELL_SCATTER_SHARED, EFFECT_1)));
        for (Player* player : hit)
        {
            me->CastSpell(player, SPELL_SCATTER_LOOK, true);
            StrikeFor(me, player, SPELL_SCATTER_SHARED, SpareBot(player, ShareOf(player, amount, hit.size()), 25));
        }

        _energy = std::min<uint32>(_energy + (IsHeroic() ? 5 : 3) * uint32(hit.size()), 100);
        SetEnergy(me, _energy);
    }

    uint32 _energy = 0;
};

// 111071 - Pulsauron
struct npc_pulsauron : public NightholdAddAI
{
    npc_pulsauron(Creature* creature) : NightholdAddAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatMovement(false);
    }

    void Reset() override
    {
        NightholdAddAI::Reset();
        ShowLook(me, SPELL_SHIELD);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _turn = roll_chance_i(50) ? TurnPerSecond : -TurnPerSecond;
        events.ScheduleEvent(EVENT_TURN, 1s);
        events.ScheduleEvent(EVENT_BEAM, 5s);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/) override
    {
        if (attacker && attacker->IsPlayer() && !IsBot(attacker) && me->HasInArc(float(M_PI), attacker))
            damage /= 4;
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        if (spell->Id != SpellFor(me, SPELL_BEAM))
            return;

        int32 const amount = LegionAmount(float(ValueOf(me, SPELL_BEAM)));
        for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), BeamLength))
            if (DistanceToRay(me->GetPosition(), me->GetOrientation(), player->GetPosition()) <= BeamHalfWidth)
                StrikeFor(me, player, SPELL_BEAM, SpareBot(player, amount, 15));
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_TURN:
                events.Repeat(1s);
                FaceNow(me, Position::NormalizeOrientation(me->GetOrientation() + _turn));
                break;
            case EVENT_BEAM:
                events.Repeat(15s, 30s);
                DoCastSelf(SPELL_BEAM);
                break;
            default:
                break;
        }
    }

private:
    float _turn = TurnPerSecond;
};

// 111075 - Chaotoid
struct npc_chaotoid : public NightholdAddAI
{
    npc_chaotoid(Creature* creature) : NightholdAddAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_RELEASE, 10s, 20s);
        events.ScheduleEvent(EVENT_COMPRESS, 15s, 25s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_RELEASE:
                events.Repeat(15s, 25s);
                DoCastSelf(SPELL_RELEASE_THE_VOID);
                break;
            case EVENT_COMPRESS:
                events.Repeat(20s, 35s);
                Compress();
                break;
            default:
                break;
        }
    }

private:
    // Pulls everybody it can see to itself.
    void Compress()
    {
        DoCastSelf(SPELL_COMPRESS_THE_VOID);
        for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), CompressRadius))
        {
            if (player->IsWithinDist2d(me, 8.0f) || !me->IsWithinLOSInMap(player))
                continue;

            player->InterruptNonMeleeSpells(false);
            player->GetMotionMaster()->MoveJump(PointFrom(me->GetPosition(), 3.0f, me->GetAngle(player)), 30.0f, 8.0f);
        }
    }
};

// 112251, 113512 - Putrid Sludge
struct npc_putrid_sludge : public NightholdAddAI
{
    npc_putrid_sludge(Creature* creature) : NightholdAddAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_VILE_SLUDGE, 3s, 5s);
        events.ScheduleEvent(EVENT_SLOP_BURST, 10s, 14s);
    }

    void JustDied(Unit* /*killer*/) override
    {
        if (Creature* pool = SpillPool(me->GetPosition()))
            pool->CastSpell(pool, SPELL_SLIME_POOL, true);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_VILE_SLUDGE:
                events.Repeat(12s, 15s);
                SpillPool(GroundPoint(me, me->GetPosition(), frand(4.0f, 9.0f), RandomAngle()));
                break;
            case EVENT_SLOP_BURST:
                events.Repeat(20s, 22s);
                DoCastSelf(SPELL_SLOP_BURST);
                break;
            default:
                break;
        }
    }

private:
    // Twenty seconds long it hurts whoever stands in it.
    Creature* SpillPool(Position const& place)
    {
        Creature* pool = PlaceMark(me, place, 20s, VISUAL_POISON_CLOUD);
        if (pool)
            Pulse(pool, 1s, [](Unit* mark)
            {
                for (Player* player : GetFighters(mark->GetMap(), mark->GetPosition(), PoolRadius))
                    HurtIn(mark, player, SPELL_VILE_SLUDGE, 4);
                return true;
            });

        return pool;
    }
};

void AddSC_dc_trash_the_nighthold()
{
    RegisterNightholdCreatureAI(npc_torm_the_brute);
    RegisterNightholdCreatureAI(npc_fulminant);
    RegisterNightholdCreatureAI(npc_pulsauron);
    RegisterNightholdCreatureAI(npc_chaotoid);
    RegisterNightholdCreatureAI(npc_putrid_sludge);
}
