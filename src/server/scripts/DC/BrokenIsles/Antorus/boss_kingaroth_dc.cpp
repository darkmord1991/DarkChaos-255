/*
 * Antorus, the Burning Throne - Kin'garoth
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/AntorusTheBurningThrone/boss_kingaroth.cpp at 9fa16d1ff).
 * LegionCore is GPL-2.0-or-later.
 *
 *   boss_antorus_kingaroth             creature 122578
 *   npc_antorus_garothi_reaver         creature 123906, 123921, 123929
 *   spell_antorus_forging_strike       spell 254919
 *   spell_antorus_look                 spell 244328, 246634, 246664, 246690, 246779
 *
 * He stands in the middle of his forge. At full energy he goes into his console for 40 seconds: he takes hardly any
 * damage, the forge burns everybody, and two (heroic: three) Fel Reavers are built in the chambers around the room.
 * They are weak while they start up; each that dies takes a part of his health. Outside of that time the floors of the
 * chambers burn.
 *
 * DC deltas vs LegionCore:
 *   * The chambers do not close and kill who is inside; the fire on their floors is all. Bots are brought out.
 *   * Bots do not run into a Diabolic Bomb. In a raid that is mostly bots the bombs go off by themselves, one every
 *     5 seconds.
 *   * All Detonation Charges burst together; whoever stands near several of them is hit once.
 *   * The Fel Reavers' missiles count as caught when a free bot is there for each of them.
 *   * The Mythic form (his weapons grow stronger with the last Reaver that died) is not ported.
 */

#include "antorus_dc.h"

using namespace Antorus;
using namespace DCAntorus;

namespace
{
enum KingarothSpells
{
    SPELL_FORGING_STRIKE        = 254919,
    SPELL_REVERBERATING_STRIKE  = 254926,
    SPELL_DETONATION_CHARGE     = 244313,       // look
    SPELL_FLAME_REVERBERATION   = 244328,
    SPELL_DIABOLIC_BOMB_THROW   = 246754,
    SPELL_DIABOLIC_BOMB_LOOK    = 246746,       // look
    SPELL_DIABOLIC_BOMB         = 246779,
    SPELL_RUINER                = 246833,       // look
    SPELL_RUINER_BEAM           = 255618,       // look
    SPELL_RUINER_DAMAGE         = 246840,
    SPELL_SHATTERING_STRIKE     = 248375,
    SPELL_SHATTERING_WAVE       = 254900,
    SPELL_PURGING_PROTOCOL_LOOK = 248048,       // look
    SPELL_PURGING_PROTOCOL      = 258021,

    SPELL_APOCALYPSE_PROTOCOL   = 246516,
    SPELL_APOCALYPSE_BLAST      = 246629,       // the missile, hits with 246634
    SPELL_APOCALYPSE_BLAST_HIT  = 246634,
    SPELL_REAVER_SPAWN          = 246511,
    SPELL_INITIALIZING          = 246504,

    SPELL_ANNIHILATION_CAST     = 246657,       // look
    SPELL_ANNIHILATION_CIRCLE   = 246667,       // look
    SPELL_ANNIHILATION_MISSILE  = 246661,       // hits with 246664
    SPELL_ANNIHILATION          = 246664,
    SPELL_ANNIHILATION_BLAST    = 246666,
    SPELL_DECIMATION_MARK       = 246687,
    SPELL_DECIMATION            = 246690,
    SPELL_DEMOLISH_CAST         = 246692,
    SPELL_DEMOLISH_MARK         = 246698,
    SPELL_DEMOLISH              = 246706
};

enum KingarothTexts
{
    SAY_AGGRO                   = 0,
    SAY_RUINER                  = 1,
    SAY_REVERBERATING_STRIKE    = 2,
    SAY_APOCALYPSE_PROTOCOL     = 4,
    SAY_PROTOCOL_ENDS           = 6,
    SAY_DEATH                   = 7
};

enum KingarothEvents
{
    EVENT_FORGING_STRIKE        = 1,
    EVENT_REVERBERATING_STRIKE,
    EVENT_DIABOLIC_BOMB,
    EVENT_RUINER,
    EVENT_CHECK_MELEE,
    EVENT_SECOND,
    EVENT_APOCALYPSE_BLAST,

    EVENT_ANNIHILATION,
    EVENT_DECIMATION,
    EVENT_DEMOLISH
};

float const RoomRadius          = 85.0f;
float const BombRadius          = 3.0f;
float const RuinerLength        = 45.0f;
float const RuinerHalfWidth     = 3.0f;
float const ChargeRadius        = 5.0f;

Position const ForgeCenter      = { -10574.70f, 8098.39f, 1873.73f, 4.71f };

// Left, right, back: where a Reaver is built.
Position const Chambers[3] =
{
    { -10635.07f, 8142.42f, 1873.17f, 5.65f }, { -10514.54f, 8142.44f, 1873.17f, 3.76f },
    { -10574.77f, 8024.12f, 1873.14f, 1.57f }
};

Position const BlastPlaces[2] =
{
    { -10612.70f, 8025.21f, 1915.17f, 0.0f }, { -10535.10f, 8025.50f, 1916.21f, 0.0f }
};

struct Order
{
    uint32 entry;
    uint8 chamber;
};

std::vector<Order> const HeroicOrders[3] =
{
    { { NPC_GAROTHI_DECIMATOR, 0 }, { NPC_GAROTHI_DEMOLISHER, 1 }, { NPC_GAROTHI_ANNIHILATOR, 2 } },
    { { NPC_GAROTHI_ANNIHILATOR, 0 }, { NPC_GAROTHI_DEMOLISHER, 1 }, { NPC_GAROTHI_ANNIHILATOR, 2 } },
    { { NPC_GAROTHI_DECIMATOR, 0 }, { NPC_GAROTHI_DECIMATOR, 1 }, { NPC_GAROTHI_ANNIHILATOR, 2 } }
};

std::vector<Order> const NormalOrders[3] =
{
    { { NPC_GAROTHI_DECIMATOR, 0 }, { NPC_GAROTHI_DEMOLISHER, 1 } },
    { { NPC_GAROTHI_ANNIHILATOR, 1 }, { NPC_GAROTHI_DEMOLISHER, 2 } },
    { { NPC_GAROTHI_DEMOLISHER, 2 }, { NPC_GAROTHI_DECIMATOR, 0 } }
};
}

// 122578 - Kin'garoth
struct boss_antorus_kingaroth : public AntorusBossAI
{
    boss_antorus_kingaroth(Creature* creature) : AntorusBossAI(creature, DATA_KINGAROTH, ForgeCenter, RoomRadius)
    {
        me->SetCombatMovement(false);
    }

    void Reset() override
    {
        AntorusBossAI::Reset();
        _charges.clear();
        _bombs.clear();
        _isBuilding = false;
        _buildTime = 0;
        _builds = 0;
        _energy = StartEnergy;
        _bombTimer = 0;
        _bombClock = 0;
        StopRuiner();
        me->SetReactState(REACT_AGGRESSIVE);
        SetEnergy(me, _energy / 100);
    }

    void JustEngagedWith(Unit* who) override
    {
        AntorusBossAI::JustEngagedWith(who);
        DCPandaria::SayIfText(me, SAY_AGGRO);
        events.ScheduleEvent(EVENT_FORGING_STRIKE, 6s);
        events.ScheduleEvent(EVENT_REVERBERATING_STRIKE, 14s);
        events.ScheduleEvent(EVENT_DIABOLIC_BOMB, 14s);
        events.ScheduleEvent(EVENT_RUINER, 26s);
        events.ScheduleEvent(EVENT_CHECK_MELEE, 5s);
        BurnChambers();
    }

    void JustDied(Unit* killer) override
    {
        AntorusBossAI::JustDied(killer);
        DCPandaria::SayIfText(me, SAY_DEATH);
    }

    void SummonedCreatureDies(Creature* summon, Unit* killer) override
    {
        AntorusBossAI::SummonedCreatureDies(summon, killer);
        switch (summon->GetEntry())
        {
            case NPC_GAROTHI_ANNIHILATOR:
            case NPC_GAROTHI_DECIMATOR:
            case NPC_GAROTHI_DEMOLISHER:
                // The end of a Reaver burns him, whatever protects him.
                if (me->IsAlive() && IsFighting())
                    ShareDamage(me, me->CountPctFromMaxHealth(IsHeroic() ? 4 : 6));
                break;
            default:
                break;
        }
    }

    void UpdateAI(uint32 diff) override
    {
        if (!RunFight(diff))
            return;

        _bombTimer += diff;
        if (_bombTimer >= 500)
        {
            CheckBombs(_bombTimer);
            _bombTimer = 0;
        }

        if (_isBuilding)
        {
            _buildTime += diff;
            UpdateBuilding(diff);
            return;
        }

        // A hundred of it in about two minutes.
        _energy += diff * 6 / 70;
        SetEnergy(me, _energy / 100);

        if (_ruinerTime)
        {
            UpdateRuiner(diff);
            return;
        }

        if (_energy >= 10000 && !me->HasUnitState(UNIT_STATE_CASTING))
        {
            StartBuilding();
            return;
        }

        RunEvents();
        if (!_isBuilding && !_ruinerTime && !me->HasUnitState(UNIT_STATE_CASTING))
            DoMeleeAttackIfReady();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_FORGING_STRIKE:
                DoCastVictim(SPELL_FORGING_STRIKE);
                events.Repeat(14s);
                // The next one goes to somebody else who holds him.
                scheduler.Schedule(3s, [this](TaskContext /*context*/)
                {
                    RelieveTank(me, SPELL_FORGING_STRIKE, 1, 40.0f);
                });
                break;
            case EVENT_REVERBERATING_STRIKE:
                ReverberatingStrike();
                events.Repeat(30s);
                break;
            case EVENT_DIABOLIC_BOMB:
                ThrowBombs();
                events.Repeat(20s);
                break;
            case EVENT_RUINER:
                StartRuiner();
                events.Repeat(30s);
                break;
            case EVENT_CHECK_MELEE:
                if (!me->IsWithinMeleeRange(me->GetVictim()) && !TurnToSomebodyInReach(me, ForgeCenter, 40.0f))
                    Shatter();
                events.Repeat(2s);
                break;
            default:
                break;
        }
    }

protected:
    void CleanUp() override
    {
        StopRuiner();
        for (uint32 aura : { SPELL_FORGING_STRIKE, SPELL_DECIMATION_MARK, SPELL_DEMOLISH_MARK })
            RemoveAuraFromPlayers(me, aura);
    }

private:
    static uint32 constexpr StartEnergy = 7500;
    static uint32 constexpr RuinerCast = 3 * IN_MILLISECONDS;
    static uint32 constexpr RuinerEnd = 9 * IN_MILLISECONDS;

    void Shatter()
    {
        DoCastVictim(SPELL_SHATTERING_STRIKE);
        scheduler.Schedule(1300ms, [this](TaskContext /*context*/) { DoCastSelf(SPELL_SHATTERING_WAVE, true); });
    }

    // The charges that lie there burst, and one more is left where he has struck.
    void ReverberatingStrike()
    {
        DCPandaria::SayIfText(me, SAY_REVERBERATING_STRIKE);
        Unit* target = me->GetVictim();
        std::vector<Player*> inReach = Fighters();
        std::erase_if(inReach, [this](Player* player) { return !me->IsWithinMeleeRange(player); });
        if (!inReach.empty())
            target = Acore::Containers::SelectRandomContainerElement(inReach);

        // The last one near him can have died a moment ago.
        if (!target)
            return;

        DoCast(target, SPELL_REVERBERATING_STRIKE);
        Position const place = target->GetPosition();
        scheduler.Schedule(1200ms, [this, place](TaskContext /*context*/)
        {
            BurstCharges();
            if (Creature* charge = PlaceMark(me, place, 10min, SPELL_DETONATION_CHARGE))
                _charges.push_back(charge->GetGUID());
        });
    }

    void BurstCharges()
    {
        std::vector<Creature*> charges;
        for (ObjectGuid const& guid : _charges)
            if (Creature* charge = me->GetMap()->GetCreature(guid))
            {
                charges.push_back(charge);
                charge->CastSpell(charge, SpellFor(me, SPELL_FLAME_REVERBERATION), true);
            }

        for (Player* player : Fighters())
            if (std::any_of(charges.begin(), charges.end(),
                [player](Creature* charge) { return player->IsWithinDist2d(charge, ChargeRadius); }))
                StrikeSparing(me, player, SPELL_FLAME_REVERBERATION, 20);
    }

    void ThrowBombs()
    {
        for (uint8 i = 0; i < (IsHeroic() ? 3 : 2); ++i)
        {
            Position const place = PointFrom(ForgeCenter, frand(23.0f, 45.0f), RandomAngle());
            me->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), SPELL_DIABOLIC_BOMB_THROW,
                true);
            scheduler.Schedule(3500ms, [this, place](TaskContext /*context*/)
            {
                if (Creature* bomb = PlaceMark(me, place, 10min, SPELL_DIABOLIC_BOMB_LOOK))
                    _bombs.push_back(bomb->GetGUID());
            });
        }
    }

    // A bomb goes off when somebody touches it and hurts everybody: near it with all it has, far from it with a
    // quarter.
    void CheckBombs(uint32 time)
    {
        _bombClock += time;
        ObjectGuid touched;
        for (ObjectGuid const& guid : _bombs)
            if (Creature* bomb = me->GetMap()->GetCreature(guid))
                if (!GetFighters(me->GetMap(), bomb->GetPosition(), BombRadius).empty())
                {
                    touched = guid;
                    break;
                }

        if (!touched && !_bombs.empty() && _bombClock >= 5 * IN_MILLISECONDS && IsMostlyBots(me->GetMap()))
            touched = _bombs.front();
        if (!touched)
            return;

        _bombClock = 0;
        std::erase(_bombs, touched);
        Creature* bomb = me->GetMap()->GetCreature(touched);
        if (!bomb)
            return;

        Position const place = bomb->GetPosition();
        bomb->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(),
            SpellFor(me, SPELL_DIABOLIC_BOMB), true);
        bomb->DespawnOrUnsummon(500ms);
        for (Player* player : Fighters())
        {
            float const distance = player->GetExactDist2d(&place);
            float const factor = distance <= 9.0f ? 1.0f - 0.08f * distance : 0.25f;
            StrikeSparing(me, player, SPELL_DIABOLIC_BOMB, 20, factor);
        }
    }

    // A beam from him to a point that runs along a circle around him: 3 seconds to see where it starts, then 6 seconds.
    void StartRuiner()
    {
        DCPandaria::SayIfText(me, SAY_RUINER);
        std::vector<Player*> const targets = PickVictims(me, RoomRadius, 1);
        if (targets.empty())
            return;

        _ruinerAngle = me->GetAngle(targets.front());
        _ruinerTurn = urand(0, 1) ? 0.16f : -0.16f;
        _ruinerTime = 1;
        _ruinerTick = 0;
        FaceNow(me, _ruinerAngle);
        me->AddUnitState(UNIT_STATE_ROTATING);
        me->SetTarget();
        if (Creature* end = PlaceMark(me, PointFrom(ForgeCenter, 35.0f, _ruinerAngle), 10s, 0))
        {
            _ruinerEnd = end->GetGUID();
            me->CastSpell(end, SPELL_RUINER, false);
        }
    }

    void UpdateRuiner(uint32 diff)
    {
        _ruinerTime += diff;
        _ruinerTick += diff;
        if (_ruinerTime >= RuinerEnd)
        {
            StopRuiner();
            if (Unit* victim = me->GetVictim())
                me->SetTarget(victim->GetGUID());
            return;
        }

        if (_ruinerTick < 500)
            return;

        _ruinerTick -= 500;
        if (_ruinerTime < RuinerCast)
            return;

        if (!HasAuraFor(me, SPELL_RUINER_BEAM))
            ShowLook(me, SPELL_RUINER_BEAM);
        _ruinerAngle += _ruinerTurn / 2.0f;
        FaceNow(me, _ruinerAngle);
        if (Creature* end = me->GetMap()->GetCreature(_ruinerEnd))
        {
            Position place = PointFrom(ForgeCenter, 35.0f, _ruinerAngle);
            end->NearTeleportTo(place);
        }

        for (Player* player : Fighters())
            if (player->GetExactDist2d(&ForgeCenter) < RuinerLength
                && DistanceToRay(ForgeCenter, _ruinerAngle, player->GetPosition()) < RuinerHalfWidth)
                // The spell hits four times a second, here twice.
                StrikeSparing(me, player, SPELL_RUINER_DAMAGE, 5, 2.0f);
    }

    void StopRuiner()
    {
        if (!_ruinerTime)
            return;

        _ruinerTime = 0;
        HideLook(me, SPELL_RUINER_BEAM);
        me->InterruptNonMeleeSpells(false);
        me->ClearUnitState(UNIT_STATE_ROTATING);
        if (Creature* end = me->GetMap()->GetCreature(_ruinerEnd))
            end->DespawnOrUnsummon();
        _ruinerEnd.Clear();
    }

    // The floors of the chambers burn while no Reaver is built there.
    void BurnChambers()
    {
        for (Position const& chamber : Chambers)
        {
            for (Player* player : GetFighters(me->GetMap(), chamber, 16.0f))
                if (IsBot(player))
                    BringTo(player, PointFrom(chamber, 28.0f, chamber.GetOrientation()));
            AddZone(chamber, 13.0f, 10min, SPELL_PURGING_PROTOCOL_LOOK, SPELL_PURGING_PROTOCOL);
        }
    }

    void StartBuilding()
    {
        _isBuilding = true;
        _buildTime = 0;
        events.Reset();
        me->TextEmote("Kin'garoth begins to channel Apocalypse Protocol!", nullptr, true);
        DCPandaria::SayIfText(me, SAY_APOCALYPSE_PROTOCOL);
        me->AttackStop();
        me->SetReactState(REACT_PASSIVE);
        DoCastSelf(SPELL_APOCALYPSE_PROTOCOL);
        RemoveZones(SPELL_PURGING_PROTOCOL);
        events.ScheduleEvent(EVENT_APOCALYPSE_BLAST, 5s);
        std::vector<Order> const& orders = (IsHeroic() ? HeroicOrders : NormalOrders)[_builds % 3];
        ++_builds;
        scheduler.Schedule(2500ms, [this, &orders](TaskContext /*context*/)
        {
            _energy = 0;
            SetEnergy(me, 0);
            for (Order const& order : orders)
                me->SummonCreature(order.entry, Chambers[order.chamber], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10000);
        });
        scheduler.Schedule(35s, [this](TaskContext /*context*/)
        {
            me->TextEmote("Kin'garoth is about to activate the Purging Protocol. Leave the construction chambers!",
                nullptr, true);
        });
    }

    void UpdateBuilding(uint32 /*diff*/)
    {
        while (uint32 eventId = events.ExecuteEvent())
            if (eventId == EVENT_APOCALYPSE_BLAST)
            {
                ApocalypseBlast();
                events.Repeat(2s);
            }

        // A cast of 2.3 seconds, then 40 seconds of it.
        if (_buildTime < 3 * IN_MILLISECONDS
            || (HasAuraFor(me, SPELL_APOCALYPSE_PROTOCOL) && _buildTime < 45 * IN_MILLISECONDS))
            return;

        _isBuilding = false;
        me->InterruptNonMeleeSpells(false);
        RemoveAuraFor(me, SPELL_APOCALYPSE_PROTOCOL);
        DCPandaria::SayIfText(me, SAY_PROTOCOL_ENDS);
        me->SetReactState(REACT_AGGRESSIVE);
        events.Reset();
        events.ScheduleEvent(EVENT_FORGING_STRIKE, 2s);
        events.ScheduleEvent(EVENT_REVERBERATING_STRIKE, 4s);
        events.ScheduleEvent(EVENT_DIABOLIC_BOMB, 20s);
        events.ScheduleEvent(EVENT_RUINER, 22s);
        events.ScheduleEvent(EVENT_CHECK_MELEE, 5s);
        BurnChambers();
    }

    // Embers from one of the two chimneys on three players' places.
    void ApocalypseBlast()
    {
        Position const& from = BlastPlaces[urand(0, 1)];
        Creature* chimney = PlaceMark(me, from, 6s, 0);
        if (!chimney)
            return;

        std::vector<Position> places;
        for (Player* player : PickVictims(me, RoomRadius, OnePer(me->GetMap(), 8, 1, 3)))
        {
            Position const place = player->GetPosition();
            places.push_back(place);
            chimney->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(),
                SpellFor(me, SPELL_APOCALYPSE_BLAST), true);
            PlaceWarning(me, place, 3s, 8.0f);
        }

        scheduler.Schedule(3s, [this, places](TaskContext /*context*/)
        {
            std::vector<ObjectGuid> bots;
            for (Position const& place : places)
                for (Player* victim : GetFighters(me->GetMap(), place, 8.0f))
                {
                    // Of several that come down on a group a bot takes one: it does not step aside.
                    if (IsBot(victim))
                    {
                        if (std::find(bots.begin(), bots.end(), victim->GetGUID()) != bots.end())
                            continue;

                        bots.push_back(victim->GetGUID());
                    }
                    StrikeSparing(me, victim, SPELL_APOCALYPSE_BLAST_HIT, 12);
                }
        });
    }

    std::vector<ObjectGuid> _charges;
    std::vector<ObjectGuid> _bombs;
    ObjectGuid _ruinerEnd;
    float _ruinerAngle = 0.0f;
    float _ruinerTurn = 0.0f;
    uint32 _ruinerTime = 0;
    uint32 _ruinerTick = 0;
    uint32 _energy = StartEnergy;               // in hundredths
    uint32 _buildTime = 0;
    uint32 _bombTimer = 0;
    uint32 _bombClock = 0;
    uint8 _builds = 0;
    bool _isBuilding = false;
};

// 123906 - Garothi Annihilator, 123921 - Garothi Decimator, 123929 - Garothi Demolisher: built in a chamber. Starts up
// for 30 seconds, during which it takes more damage, then comes out and fights.
struct npc_antorus_garothi_reaver : public AntorusAddAI
{
    npc_antorus_garothi_reaver(Creature* creature) : AntorusAddAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        MakeSteadfast(me);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoZoneInCombat(me, 150.0f);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        DoCastSelf(SPELL_REAVER_SPAWN, true);
        if (Aura* aura = me->AddAura(SPELL_INITIALIZING, me))
        {
            aura->SetMaxDuration(StartUpSeconds * IN_MILLISECONDS);
            aura->SetDuration(StartUpSeconds * IN_MILLISECONDS);
            aura->SetStackAmount(StartUpSeconds);
        }

        Pulse(me, 1s, [seconds = 0](Unit* unit) mutable
        {
            if (++seconds >= StartUpSeconds)
            {
                SendAction(unit->ToCreature(), ACTION_START);
                return false;
            }

            if (Aura* aura = unit->GetAura(SPELL_INITIALIZING))
                aura->ModStackAmount(-1);
            return true;
        });
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_START)
            return;

        // Out of the chamber first: it is about to burn.
        me->RemoveAurasDueToSpell(SPELL_INITIALIZING);
        Position const place = PointFrom(me->GetPosition(), 40.0f, me->GetOrientation());
        me->SetWalk(false);
        me->GetMotionMaster()->MovePoint(1, place);
        events.ScheduleEvent(EVENT_START_FIGHT, 6s);
        switch (me->GetEntry())
        {
            case NPC_GAROTHI_ANNIHILATOR:
                events.ScheduleEvent(EVENT_ANNIHILATION, 15s);
                break;
            case NPC_GAROTHI_DECIMATOR:
                events.ScheduleEvent(EVENT_DECIMATION, 15s);
                break;
            default:
                events.ScheduleEvent(EVENT_DEMOLISH, 16s);
                break;
        }
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == 1)
            events.RescheduleEvent(EVENT_START_FIGHT, 500ms);
    }

    void JustDied(Unit* /*killer*/) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_START_FIGHT:
                me->SetReactState(REACT_AGGRESSIVE);
                if (Unit* victim = SelectTarget(SelectTargetMethod::MaxThreat, 0, 150.0f, true))
                    AttackStart(victim);
                break;
            case EVENT_ANNIHILATION:
                Annihilate();
                events.Repeat(14s);
                break;
            case EVENT_DECIMATION:
                Decimate();
                events.Repeat(16s);
                break;
            case EVENT_DEMOLISH:
                Demolish();
                events.Repeat(16s);
                break;
            default:
                break;
        }
    }

private:
    static int32 constexpr StartUpSeconds = 30;
    static uint32 constexpr EVENT_START_FIGHT = 100;

    // Missiles on places around it. Somebody has to stand where each of them lands.
    void Annihilate()
    {
        DoCastSelf(SPELL_ANNIHILATION_CAST);
        std::vector<Position> places;
        std::size_t const count = IsHeroic() ? 4 : 3;
        float const first = RandomAngle();
        for (std::size_t i = 0; i < count; ++i)
        {
            Position const place = PointFrom(me->GetPosition(), frand(8.0f, 24.0f),
                first + 2.0f * float(M_PI) * i / count);
            places.push_back(place);
            PlaceMark(me, place, 6s, SPELL_ANNIHILATION_CIRCLE);
            me->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), SPELL_ANNIHILATION_MISSILE,
                true);
        }

        scheduler.Schedule(5s, [this, places](TaskContext /*context*/)
        {
            CatchMissiles(me, GetFighters(me->GetMap(), me->GetPosition(), 35.0f), places, 4.0f, SPELL_ANNIHILATION,
                SPELL_ANNIHILATION_BLAST, false);
        });
    }

    void Decimate()
    {
        for (Player* player : PickVictims(me, 100.0f, OnePer(me->GetMap(), 8, 1, 3)))
        {
            me->CastSpell(player, SPELL_DECIMATION_MARK, true);
            ObjectGuid const guid = player->GetGUID();
            scheduler.Schedule(6s, [this, guid](TaskContext /*context*/)
            {
                Player* target = ObjectAccessor::GetPlayer(*me, guid);
                if (!target || !target->IsAlive())
                    return;

                target->CastSpell(target, SpellFor(me, SPELL_DECIMATION), true);
                for (Player* victim : GetFighters(me->GetMap(), target->GetPosition(), 10.0f))
                    StrikeSparing(me, victim, SPELL_DECIMATION, 25);
            });
        }
    }

    // One player is marked; the blow is shared by all who stand near when it falls.
    void Demolish()
    {
        DoCastSelf(SPELL_DEMOLISH_CAST);
        std::vector<Player*> const targets = PickVictims(me, 50.0f, 1);
        if (targets.empty())
            return;

        ObjectGuid const guid = targets.front()->GetGUID();
        me->TextEmote("The Demolisher marks " + targets.front()->GetName() + ". Gather there!", nullptr, true);
        scheduler.Schedule(2500ms, [this, guid](TaskContext /*context*/)
        {
            if (Player* target = ObjectAccessor::GetPlayer(*me, guid))
                me->CastSpell(target, SPELL_DEMOLISH_MARK, true);
        });
        scheduler.Schedule(8500ms, [this, guid](TaskContext /*context*/)
        {
            Player* target = ObjectAccessor::GetPlayer(*me, guid);
            if (!target || !target->IsAlive())
                return;

            std::vector<Player*> const around = GetFighters(me->GetMap(), target->GetPosition(), 10.0f);
            for (Player* player : around)
                StrikeSparing(me, player, SPELL_DEMOLISH, 40, 1.0f / around.size());
        });
    }
};

// 254919 - Forging Strike: hits three times as hard whoever was hit by the last one; bots beside the tank lose at most
// a third of their health.
class spell_antorus_forging_strike : public SpellScript
{
    PrepareSpellScript(spell_antorus_forging_strike);

    void CheckTarget(SpellMissInfo /*missInfo*/)
    {
        _isMarked = GetHitUnit() && GetHitUnit()->HasAura(GetSpellInfo()->Id);
    }

    void HandleHit()
    {
        Unit* target = GetHitUnit();
        if (!target)
            return;

        int32 const damage = GetHitDamage() * (_isMarked ? 3 : 1);
        bool const isVictim = GetCaster()->GetVictim() == target;
        SetHitDamage(SpareBot(target, damage, isVictim ? 80 : 30));
    }

    void Register() override
    {
        BeforeHit += BeforeSpellHitFn(spell_antorus_forging_strike::CheckTarget);
        OnHit += SpellHitFn(spell_antorus_forging_strike::HandleHit);
    }

    bool _isMarked = false;
};

void AddSC_boss_kingaroth_dc()
{
    RegisterAntorusCreatureAI(boss_antorus_kingaroth);
    RegisterAntorusCreatureAI(npc_antorus_garothi_reaver);
    RegisterSpellScript(spell_antorus_forging_strike);
}
