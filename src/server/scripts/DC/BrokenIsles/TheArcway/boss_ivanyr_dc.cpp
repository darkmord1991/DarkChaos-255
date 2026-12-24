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
 * The Arcway (map 1516): Ivanyr.
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/TheArcway/boss_ivanyr.cpp). LegionCore is GPL-2.0-or-later.
 *
 *   boss_ivanyr_dc                     creature 98203
 *
 * DC deltas vs LegionCore:
 *   * Nether Link is there: three players are linked for five seconds, then the ground burns in the middle between them
 *     (Legion: the triangle between the three; LegionCore had left it out).
 *   * Volatile Magic bursts at the place of the marked player, whoever stands near takes it.
 *   * The withering begins at a quarter of his health: his mana never runs dry in 3.3.5.
 *   * The bolts of the crystal fly in heroic and harder. Each is a helper that wears the look; the script asks who is
 *     hit.
 */

#include "ObjectAccessor.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "../../Pandaria/pandaria_script_helpers.h"
#include "the_arcway_dc.h"

namespace TheArcway::Ivanyr
{
enum Texts
{
    SAY_INTRO                       = 0,
    SAY_AGGRO                       = 1,
    SAY_MAGIC                       = 2,
    SAY_DEATH                       = 3
};

enum Spells
{
    SPELL_DRINK_FROM_CRYSTAL        = 202679,
    SPELL_ARCANE_BLAST              = 196357,
    SPELL_VOLATILE_MAGIC            = 196562,
    SPELL_VOLATILE_MAGIC_BURST      = 196570,
    SPELL_OVERCHARGE_MANA           = 196392,
    SPELL_OVERCHARGE                = 196396,
    SPELL_NETHER_LINK               = 196805,
    SPELL_NETHER_LINK_POOL          = 196806,
    SPELL_WITHERING_CONSUMPTION     = 196549,
    SPELL_CONSUME_ESSENCE           = 196877,
    SPELL_CHARGED_BOLT_LOOK         = 220569,
    SPELL_CHARGED_BOLT              = 220597
};

float const RoomRadius = 60.0f;
uint32 const VolatileMagicTime = 6 * IN_MILLISECONDS;
uint32 const NetherLinkTime = 5 * IN_MILLISECONDS;
float const BoltSpeed = 5.0f;
float const BoltRange = 35.0f;
float const BoltWidth = 2.0f;

// 98203 - Ivanyr
struct boss_ivanyr_dc : public ArcwayBossAI
{
    enum IvanyrEvents
    {
        EVENT_VOLATILE_MAGIC        = 1,
        EVENT_OVERCHARGE_WALK,
        EVENT_OVERCHARGE,
        EVENT_NETHER_LINK,
        EVENT_CONSUME_ESSENCE
    };

    enum IvanyrPoints
    {
        POINT_CRYSTAL               = 1
    };

    boss_ivanyr_dc(Creature* creature) : ArcwayBossAI(creature, DATA_IVANYR, RoomRadius) { }

    void Reset() override
    {
        _Reset();
        ClearField();
        _phase = PHASE_CASTER;
        _idleTime = 0;
        me->RemoveAurasDueToSpell(SPELL_WITHERING_CONSUMPTION);
        me->RemoveAurasDueToSpell(SPELL_OVERCHARGE);
        me->SetReactState(REACT_AGGRESSIVE);
    }

    void MoveInLineOfSight(Unit* who) override
    {
        if (!_introDone && who->IsPlayer() && !me->IsInCombat() && me->IsWithinDistInMap(who, 130.0f))
        {
            _introDone = true;
            DCPandaria::SayIfText(me, SAY_INTRO);
        }

        ArcwayBossAI::MoveInLineOfSight(who);
    }

    void JustEngagedWith(Unit* who) override
    {
        me->InterruptNonMeleeSpells(false);
        _JustEngagedWith(who);
        DCPandaria::SayIfText(me, SAY_AGGRO);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);

        events.ScheduleEvent(EVENT_VOLATILE_MAGIC, 8s);
        events.ScheduleEvent(EVENT_OVERCHARGE_WALK, 28s);
        events.ScheduleEvent(EVENT_NETHER_LINK, 45s);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        EndFight();
        ArcwayBossAI::EnterEvadeMode(why);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        EndFight();
        DCPandaria::SayIfText(me, SAY_DEATH);
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spell) override
    {
        if (spell->Id == SPELL_VOLATILE_MAGIC && target->IsPlayer())
            _marked.push_back({ target->GetGUID(), VolatileMagicTime });
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == POINT_CRYSTAL && _phase == PHASE_ON_THE_WAY)
            events.RescheduleEvent(EVENT_OVERCHARGE, 500ms);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
        {
            DrinkFromCrystal(diff);
            return;
        }

        if (!UpdateFight(diff) || me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (_phase == PHASE_CHARGING)
            GoOn();

        if (_phase == PHASE_CASTER && HealthBelowPct(25))
        {
            Wither();
            return;
        }

        while (uint32 const eventId = events.ExecuteEvent())
        {
            if (_phase == PHASE_ON_THE_WAY && eventId != EVENT_OVERCHARGE)
            {
                events.ScheduleEvent(eventId, 12s);
                continue;
            }

            switch (eventId)
            {
                case EVENT_VOLATILE_MAGIC:
                    DCPandaria::SayIfText(me, SAY_MAGIC);
                    DoCastSelf(SPELL_VOLATILE_MAGIC);
                    events.ScheduleEvent(EVENT_VOLATILE_MAGIC, 24s);
                    break;
                case EVENT_OVERCHARGE_WALK:
                    _phase = PHASE_ON_THE_WAY;
                    me->SetReactState(REACT_PASSIVE);
                    me->AttackStop();
                    me->GetMotionMaster()->Clear();
                    me->GetMotionMaster()->MovePoint(POINT_CRYSTAL, me->GetHomePosition());
                    events.ScheduleEvent(EVENT_OVERCHARGE_WALK, 40s);
                    // Should something hold him up, he drinks from where he stands.
                    events.ScheduleEvent(EVENT_OVERCHARGE, 10s);
                    return;
                case EVENT_OVERCHARGE:
                    Overcharge();
                    break;
                case EVENT_NETHER_LINK:
                    LinkPlayers();
                    events.ScheduleEvent(EVENT_NETHER_LINK, 56s);
                    break;
                case EVENT_CONSUME_ESSENCE:
                    DoCastSelf(SPELL_CONSUME_ESSENCE);
                    events.ScheduleEvent(EVENT_CONSUME_ESSENCE, 16s);
                    break;
                default:
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        if (_phase == PHASE_CASTER && me->GetVictim())
            DoSpellAttackIfReady(SPELL_ARCANE_BLAST);
        else if (_phase == PHASE_WITHERED)
            DoMeleeAttackIfReady();
    }

private:
    enum Phase : uint8
    {
        PHASE_CASTER,
        PHASE_ON_THE_WAY,           // to the crystal
        PHASE_CHARGING,             // the channel on the crystal
        PHASE_WITHERED
    };

    struct Mark
    {
        ObjectGuid Who;
        uint32 Time;
    };

    struct Bolt
    {
        ObjectGuid Helper;
        uint32 Time;
    };

    // Until somebody comes he lives on the crystal.
    void DrinkFromCrystal(uint32 diff)
    {
        _idleTime += diff;
        if (_idleTime < 3 * IN_MILLISECONDS)
            return;

        _idleTime = 0;
        if (me->IsInCombat() || me->IsInEvadeMode() || me->isMoving() || me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (Creature* crystal = instance->GetCreature(DATA_NIGHT_CRYSTAL))
            me->CastSpell(crystal, SPELL_DRINK_FROM_CRYSTAL, true);
    }

    void Overcharge()
    {
        events.CancelEvent(EVENT_OVERCHARGE);
        _phase = PHASE_CHARGING;
        _chargeTime = 0;
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MoveIdle();
        if (Creature* crystal = instance->GetCreature(DATA_NIGHT_CRYSTAL))
        {
            FaceNow(me, crystal);
            me->CastSpell(crystal, SPELL_OVERCHARGE_MANA, true);
        }
    }

    // The channel is over, or somebody broke it.
    void GoOn()
    {
        _phase = PHASE_CASTER;
        me->SetReactState(REACT_AGGRESSIVE);
        if (Unit* target = SelectTarget(SelectTargetMethod::MaxThreat, 0))
            AttackStart(target);
    }

    void Wither()
    {
        _phase = PHASE_WITHERED;
        events.Reset();
        events.ScheduleEvent(EVENT_CONSUME_ESSENCE, 8s);
        DoCastSelf(SPELL_WITHERING_CONSUMPTION);
    }

    void LinkPlayers()
    {
        std::vector<Player*> const players = PickFighters(me->GetMap(), me->GetPosition(), RoomRadius, 3);
        if (players.empty())
            return;

        _linked.clear();
        _linkTime = NetherLinkTime;
        for (Player* player : players)
        {
            _linked.push_back(player->GetGUID());
            me->CastSpell(player, SPELL_NETHER_LINK, true);
        }
    }

    void BurnLinkedGround()
    {
        float x = 0.0f, y = 0.0f, z = 0.0f;
        uint32 count = 0;
        for (ObjectGuid const& guid : _linked)
            if (Player* player = ObjectAccessor::GetPlayer(*me, guid))
                if (player->IsAlive())
                {
                    x += player->GetPositionX();
                    y += player->GetPositionY();
                    z += player->GetPositionZ();
                    ++count;
                }

        _linked.clear();
        if (!count)
            return;

        x /= float(count);
        y /= float(count);
        z = z / float(count) + 1.0f;
        me->UpdateGroundPositionZ(x, y, z);
        CastAt({ x, y, z }, SPELL_NETHER_LINK_POOL);
    }

    // Marks, links and bolts.
    void UpdateField(uint32 diff) override
    {
        for (auto itr = _marked.begin(); itr != _marked.end();)
        {
            if (itr->Time > diff)
            {
                itr->Time -= diff;
                ++itr;
                continue;
            }

            Player* player = ObjectAccessor::GetPlayer(*me, itr->Who);
            itr = _marked.erase(itr);
            if (player && player->IsAlive())
                CastAt(player->GetPosition(), SPELL_VOLATILE_MAGIC_BURST);
        }

        if (_linkTime)
        {
            _linkTime = _linkTime > diff ? _linkTime - diff : 0;
            if (!_linkTime)
                BurnLinkedGround();
        }

        if (_phase == PHASE_CHARGING && me->HasUnitState(UNIT_STATE_CASTING))
        {
            _chargeTime += diff;
            if (_chargeTime >= IN_MILLISECONDS)
            {
                _chargeTime -= IN_MILLISECONDS;
                me->CastSpell(me, SPELL_OVERCHARGE, true);
                if (IsHeroic())
                    SendBolt();
            }
        }

        UpdateBolts(diff);
    }

    // Out of the crystal in any direction.
    void SendBolt()
    {
        Creature* crystal = instance->GetCreature(DATA_NIGHT_CRYSTAL);
        if (!crystal)
            return;

        uint32 const flight = uint32(BoltRange / BoltSpeed * IN_MILLISECONDS);
        Creature* bolt = ShowSpell(me, crystal->GetPosition(), SPELL_CHARGED_BOLT_LOOK, flight);
        if (!bolt)
            return;

        float const angle = frand(0.0f, 2.0f * float(M_PI));
        Glide(bolt, { crystal->GetPositionX() + BoltRange * std::cos(angle),
            crystal->GetPositionY() + BoltRange * std::sin(angle), crystal->GetPositionZ() }, BoltSpeed);
        _bolts.push_back({ bolt->GetGUID(), flight });
    }

    void UpdateBolts(uint32 diff)
    {
        for (auto itr = _bolts.begin(); itr != _bolts.end();)
        {
            Creature* bolt = ObjectAccessor::GetCreature(*me, itr->Helper);
            if (!bolt || itr->Time <= diff)
            {
                itr = _bolts.erase(itr);
                continue;
            }

            itr->Time -= diff;
            ++itr;
            for (Player* player : GetFighters(me->GetMap(), bolt->GetPosition(), BoltWidth, 6.0f))
                if (!player->HasAura(SPELL_CHARGED_BOLT))
                    me->CastSpell(player, SPELL_CHARGED_BOLT, true);
        }
    }

    void ClearField()
    {
        _marked.clear();
        _linked.clear();
        _bolts.clear();
        _linkTime = 0;
        _chargeTime = 0;
    }

    void EndFight()
    {
        ClearField();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_VOLATILE_MAGIC);
        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_NETHER_LINK);
    }

    Phase _phase = PHASE_CASTER;
    std::vector<Mark> _marked;
    std::vector<ObjectGuid> _linked;
    std::vector<Bolt> _bolts;
    uint32 _linkTime = 0;
    uint32 _chargeTime = 0;
    uint32 _idleTime = 0;
    bool _introDone = false;
};
}

void AddSC_boss_ivanyr_dc()
{
    using namespace TheArcway;
    using namespace TheArcway::Ivanyr;

    RegisterArcwayCreatureAI(boss_ivanyr_dc);
}
