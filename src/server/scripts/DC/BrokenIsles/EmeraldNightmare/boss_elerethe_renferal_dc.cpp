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
 * The Emerald Nightmare - Elerethe Renferal
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/TheEmeraldNightmare/boss_elerethe_renferal.cpp),
 * GPL-2.0-or-later. Timers of the two forms and the course of the flight as in ArgusCore's version (from Deadly Boss
 * Mods 7.3.31).
 *
 *   boss_elerethe_renferal_dc          creature 106087
 *   npc_elerethe_spiderling_dc         creature 107459, 106311
 *   npc_elerethe_egg_sac_dc            creature 108540
 *   npc_en_nightmother_dc              creature 111980
 *   npc_en_shadowfeather_dc            creature 111975
 *
 * She shows herself when the Nightmother and Shadowfeather are dead. As a spider (90 seconds): Web of Pain links two
 * players who hurt each other when they are apart, Necrotic Venom makes two players lay pools, and at Feeding Time she
 * goes up into her web, her children come down, and she drops onto a player: the nearer, the worse. As a roc (132
 * seconds): Twisting Shadows, Gathering Clouds, Raking Talons on the tank, Razor Wing in front of her, and twice she
 * flies to the next platform while a storm grows that spares only those who are on it.
 *
 * DC deltas vs LegionCore:
 *   * The Shimmering Feathers (jumping onto spiderlings) are not ported: 3.3.5 cannot jump higher for a player.
 *   * In the web she is simply gone for ten seconds; she comes back where the mark lies.
 *   * A tornado holds whoever it touches for four seconds and lets go of him for ten; Legion used a vehicle.
 *   * Bots that did not make it over the bridge are brought to the platform after twelve seconds, and do not wake the
 *     egg sacs. Whoever falls off a platform during the fight is set back on it, hurt.
 *   * Violent Winds and Pain Lash (Mythic) are not ported.
 */

#include "emerald_nightmare_dc.h"
#include "PlayerMovementMgr.h"

using namespace EmeraldNightmare;
using namespace DCNightmare;

namespace
{
enum EleretheSpells
{
    SPELL_ARACHNID_FORM         = 210326,
    SPELL_WEB_OF_PAIN           = 215288,
    SPELL_WEB_OF_PAIN_1         = 215300,       // a mark
    SPELL_WEB_OF_PAIN_2         = 215307,       // a mark
    SPELL_NECROTIC_VENOM        = 215443,
    SPELL_NECROTIC_VENOM_MARK   = 215449,       // a mark
    SPELL_NECROTIC_VENOM_DOT    = 215460,
    SPELL_NECROTIC_VENOM_NEAR   = 215461,
    SPELL_VENOMOUS_POOL         = 213123,       // look
    SPELL_VENOMOUS_POOL_HIT     = 213124,
    SPELL_FEEDING_TIME          = 212364,
    SPELL_VILE_AMBUSH           = 214348,

    SPELL_DARKWING_FORM         = 210308,
    SPELL_TWISTING_SHADOWS      = 210864,
    SPELL_TWISTING_MARK         = 210863,       // a mark
    SPELL_TWISTING_LOOK         = 210792,       // look
    SPELL_TWISTING_HOLD         = 210850,
    SPELL_GATHERING_CLOUDS      = 212707,
    SPELL_GATHERING_CLOUDS_HIT  = 212709,
    SPELL_RAKING_TALONS         = 215582,
    SPELL_RAKING_TALONS_AGAIN   = 222037,
    SPELL_RAZOR_WING            = 210547,
    SPELL_RAZOR_WING_HIT        = 212853,
    SPELL_DARK_STORM            = 210948,
    SPELL_DARK_STORM_HIT        = 213936,
    SPELL_EYE_OF_THE_STORM      = 211124,       // look

    SPELL_NOXIOUS_VENOM         = 223057,
    SPELL_WRETCHED_AMBUSH       = 223029,
    SPELL_TALONS                = 222996,
    SPELL_GATHERING_WINDS       = 222999,
    SPELL_GATHERING_WINDS_HIT   = 223000
};

enum EleretheTexts
{
    EMOTE_FEEDING_TIME          = 0,
    EMOTE_GATHERING_CLOUDS      = 1,
    EMOTE_RAZOR_WING            = 2,
    SAY_AGGRO                   = 3,
    SAY_FEEDING_TIME            = 4,
    SAY_GATHERING_CLOUDS        = 5,
    SAY_RAZOR_WING              = 6
};

enum EleretheEvents
{
    EVENT_SECOND                = 1,

    EVENT_WEB_OF_PAIN,
    EVENT_NECROTIC_VENOM,
    EVENT_FEEDING_TIME,
    EVENT_AMBUSH_MARK,
    EVENT_AMBUSH,

    EVENT_TWISTING_SHADOWS,
    EVENT_GATHERING_CLOUDS,
    EVENT_DARK_STORM,
    EVENT_RAKING_TALONS,
    EVENT_RAKING_TALONS_AGAIN,
    EVENT_RAZOR_WING,

    EVENT_NOXIOUS_VENOM,
    EVENT_WRETCHED_AMBUSH,
    EVENT_TALONS,
    EVENT_GATHERING_WINDS
};

enum EleretheFlight : uint32
{
    POINT_OVER_BRIDGE           = 1,
    POINT_LANDING               = 2
};

enum EleretheCreatures
{
    NPC_ROC_FORM                = 105604,       // only its look
    NPC_SKITTERING_SPIDERLING   = 106311
};

Position const EleretheCenter   = { 11440.0f, 11310.0f, -90.0f, 0.0f };
float const EleretheRadius      = 170.0f;

uint8 const PlatformCount       = 3;
float const PlatformRadius      = 46.0f;
Position const Platforms[PlatformCount] =
{
    { 11401.60f, 11404.18f, -85.50f, 4.62f },
    { 11372.93f, 11223.45f, -101.95f, 0.42f },
    { 11540.08f, 11301.36f, -87.15f, 2.49f }
};
Position const OverBridges[PlatformCount - 1] =
{
    { 11370.10f, 11318.25f, -76.0f, 4.7f },
    { 11457.22f, 11233.29f, -72.0f, 0.5f }
};
float const BelowPlatforms      = -114.0f;

Position const ShadowfeatherPlace = { 11396.70f, 11259.00f, -98.38f, 4.35f };
Position const NightmotherPlace = { 11556.90f, 11291.40f, -84.95f, 2.85f };

float const FirstSpiderTime     = 90.0f;
float const SpiderTime          = 92.0f;
float const RocTime             = 132.0f;
uint8 const Flights             = 2;
float const FlightSpeed         = 28.0f;
uint32 const StormTime          = 45;
uint32 const TimeForBots        = 12;

float const PoolRadius          = 5.0f;
float const TornadoRadius       = 5.0f;
float const RazorWingWidth      = float(M_PI) / 3.0f;

// All of it at the point of the impact, 58 percent at 14 yards, 20 percent and less from there on.
float AmbushPart(float distance)
{
    return distance < 15.0f ? 1.0f - distance * 0.03f : std::max(0.1f, 0.2f - distance / 1000.0f);
}
}

struct boss_elerethe_renferal_dc : public NightmareBossAI
{
    boss_elerethe_renferal_dc(Creature* creature) :
        NightmareBossAI(creature, DATA_ELERETHE, EleretheCenter, EleretheRadius)
    {
        MakeSteadfast(me);
    }

    void Reset() override
    {
        NightmareBossAI::Reset();
        _platform = 0;
        _flights = 0;
        _stormTime = 0;
        _isRoc = false;
        _isFirstForm = true;
        _isBusy = false;
        _isWaiting = false;
        _webPartners.clear();
        _heldUntil.clear();
        SetEnergy(me, 0);
        LookLike(me, NPC_ELERETHE_RENFERAL);
        SetFlying(false);
        SetAway(me, !_isShown);

        if (_isShown)
        {
            me->SetReactState(REACT_AGGRESSIVE);
            return;
        }

        me->SetReactState(REACT_PASSIVE);
        me->SetImmuneToPC(true);
        scheduler.Schedule(1s, [this](TaskContext /*context*/)
        {
            if (!_isShown && !CountAlive(NPC_SHADOWFEATHER) && !CountAlive(NPC_NIGHTMOTHER))
            {
                me->SummonCreature(NPC_SHADOWFEATHER, ShadowfeatherPlace, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 120000);
                me->SummonCreature(NPC_NIGHTMOTHER, NightmotherPlace, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 120000);
            }
        });
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        // Home lies two bridges away.
        if (me->IsAlive() && IsFighting())
            me->NearTeleportTo(me->GetHomePosition().GetPositionX(), me->GetHomePosition().GetPositionY(),
                me->GetHomePosition().GetPositionZ(), me->GetHomePosition().GetOrientation());
        NightmareBossAI::EnterEvadeMode(why);
    }

    void JustEngagedWith(Unit* who) override
    {
        NightmareBossAI::JustEngagedWith(who);
        Talk(SAY_AGGRO);
        always.ScheduleEvent(EVENT_SECOND, 1s);
        StartSpiderForm();
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        switch (summon->GetEntry())
        {
            case NPC_SHADOWFEATHER:
            case NPC_NIGHTMOTHER:
                if (!CountAlive(NPC_SHADOWFEATHER) && !CountAlive(NPC_NIGHTMOTHER))
                    ShowUp();
                break;
            case NPC_VENOMOUS_SPIDERLING:
                if (IsFighting())
                    AddPool(summon->GetPosition());
                break;
            default:
                break;
        }
    }

    void DamageDealt(Unit* victim, uint32& damage, DamageEffectType type, SpellSchoolMask schoolMask) override
    {
        NightmareBossAI::DamageDealt(victim, damage, type, schoolMask);
        ReflectPain(victim, damage);
    }

    void MovementInform(uint32 type, uint32 pointId) override
    {
        if (type != EFFECT_MOTION_TYPE || !_isWaiting)
            return;

        if (pointId == POINT_OVER_BRIDGE)
            _nextPoint = POINT_LANDING;
        else if (pointId == POINT_LANDING)
            _nextPoint = 0;
    }

    void UpdateAI(uint32 diff) override
    {
        if (!RunFight(diff))
            return;

        CheckBerserk(9 * MINUTE * IN_MILLISECONDS);
        UpdateFlight(diff);
        if (_aimed.IsRunning(me) || _isBusy)
            return;

        RunEvents();
        if (!_isBusy && !me->HasUnitState(UNIT_STATE_CASTING))
            DoMeleeAttackIfReady();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_SECOND:
                EverySecond();
                always.ScheduleEvent(EVENT_SECOND, 1s);
                break;
            case EVENT_WEB_OF_PAIN:
                CastWebOfPain();
                events.ScheduleEvent(EVENT_WEB_OF_PAIN, 30s);
                break;
            case EVENT_NECROTIC_VENOM:
                CastNecroticVenom();
                events.ScheduleEvent(EVENT_NECROTIC_VENOM, 21800ms);
                break;
            case EVENT_FEEDING_TIME:
                StartFeedingTime();
                events.ScheduleEvent(EVENT_FEEDING_TIME, 50s);
                break;
            case EVENT_AMBUSH_MARK:
                MarkAmbush();
                break;
            case EVENT_AMBUSH:
                Ambush();
                break;
            case EVENT_TWISTING_SHADOWS:
                CastTwistingShadows();
                events.ScheduleEvent(EVENT_TWISTING_SHADOWS, 32s);
                break;
            case EVENT_GATHERING_CLOUDS:
                CastGatheringClouds();
                break;
            case EVENT_DARK_STORM:
                DoCastSelf(SPELL_DARK_STORM);
                always.ScheduleEvent(EVENT_DARK_STORM + 100, 4s);
                break;
            case EVENT_DARK_STORM + 100:
                StartFlight();
                break;
            case EVENT_RAKING_TALONS:
                DoCastVictim(SPELL_RAKING_TALONS);
                events.ScheduleEvent(EVENT_RAKING_TALONS_AGAIN, 2100ms);
                events.ScheduleEvent(EVENT_RAKING_TALONS, 32500ms);
                break;
            case EVENT_RAKING_TALONS_AGAIN:
                DoCastVictim(SPELL_RAKING_TALONS_AGAIN);
                break;
            case EVENT_RAZOR_WING:
                CastRazorWing();
                events.ScheduleEvent(EVENT_RAZOR_WING, 32500ms);
                break;
            default:
                break;
        }
    }

protected:
    void CleanUp() override
    {
        for (uint32 spellId : { SPELL_WEB_OF_PAIN_1, SPELL_WEB_OF_PAIN_2, SPELL_NECROTIC_VENOM_MARK,
            SPELL_NECROTIC_VENOM_DOT, SPELL_VENOMOUS_POOL_HIT, SPELL_TWISTING_MARK, SPELL_TWISTING_HOLD,
            SPELL_RAKING_TALONS })
            RemoveAuraFromPlayers(me, spellId);
        SetAway(me, false);
        SetFlying(false);
        _webPartners.clear();
    }

    void HurtInZone(Player* player, uint32 spellId, int32 botHealthPct) override
    {
        if (spellId != SPELL_TWISTING_HOLD)
        {
            NightmareBossAI::HurtInZone(player, spellId, botHealthPct);
            return;
        }

        // Caught by a tornado: held for four seconds, then thrown out and safe for a while.
        uint32& until = _heldUntil[player->GetGUID()];
        if (until > _fightTime)
            return;

        until = _fightTime + 14 * IN_MILLISECONDS;
        me->CastSpell(player, SPELL_TWISTING_HOLD, true);
    }

private:
    void ShowUp()
    {
        _isShown = true;
        SetAway(me, false);
        me->SetImmuneToPC(false);
        me->SetReactState(REACT_AGGRESSIVE);
    }

    void SetFlying(bool isFlying)
    {
        me->SetCanFly(isFlying);
        me->SetDisableGravity(isFlying);
    }

    void StartSpiderForm()
    {
        _isRoc = false;
        _energy = 0.0f;
        _formTime = _isFirstForm ? FirstSpiderTime : SpiderTime;
        _isFirstForm = false;
        events.Reset();
        events.ScheduleEvent(EVENT_WEB_OF_PAIN, 6s);
        events.ScheduleEvent(EVENT_NECROTIC_VENOM, 12200ms);
        events.ScheduleEvent(EVENT_FEEDING_TIME, 15500ms);
    }

    void StartRocForm()
    {
        _isRoc = true;
        _energy = 0.0f;
        _formTime = RocTime;
        events.Reset();
        events.ScheduleEvent(EVENT_TWISTING_SHADOWS, 6600ms);
        events.ScheduleEvent(EVENT_GATHERING_CLOUDS, 15800ms);
        if (_flights < Flights)
            events.ScheduleEvent(EVENT_DARK_STORM, 26s);
        events.ScheduleEvent(EVENT_RAKING_TALONS, 52s);
        events.ScheduleEvent(EVENT_RAZOR_WING, 59s);
    }

    void EverySecond()
    {
        _energy = std::min(100.0f, _energy + 100.0f / _formTime);
        SetEnergy(me, int32(_energy));
        if (_energy >= 100.0f && !_isBusy && !me->HasUnitState(UNIT_STATE_CASTING))
            ChangeForm();

        BlowStorm();

        for (Player* player : Fighters())
            if (player->GetPositionZ() < BelowPlatforms)
            {
                BringTo(player, Platforms[_platform], 8.0f);
                player->GetMovementMgr().SetFallInformation(0, Platforms[_platform].GetPositionZ());
                Unit::DealDamage(me, player, player->CountPctFromMaxHealth(25), nullptr, DIRECT_DAMAGE);
            }
    }

    void ChangeForm()
    {
        bool const isToRoc = !_isRoc;
        DoCastSelf(isToRoc ? SPELL_DARKWING_FORM : SPELL_ARACHNID_FORM);
        if (isToRoc)
            StartRocForm();
        else
            StartSpiderForm();

        scheduler.Schedule(3s, [this, isToRoc](TaskContext /*context*/)
        {
            if (IsFighting())
                LookLike(me, isToRoc ? uint32(NPC_ROC_FORM) : uint32(NPC_ELERETHE_RENFERAL));
        });
    }

    // ---- the spider

    void CastWebOfPain()
    {
        std::vector<Player*> const victims = PickVictims(me, 100.0f, Is25ManRaid() ? 4 : 2, SPELL_WEB_OF_PAIN_1);
        DoCastSelf(SPELL_WEB_OF_PAIN);
        for (std::size_t i = 0; i + 1 < victims.size(); i += 2)
        {
            me->CastSpell(victims[i], SPELL_WEB_OF_PAIN_1, true);
            me->CastSpell(victims[i + 1], SPELL_WEB_OF_PAIN_2, true);
            _webPartners[victims[i]->GetGUID()] = victims[i + 1]->GetGUID();
            _webPartners[victims[i + 1]->GetGUID()] = victims[i]->GetGUID();
        }
    }

    // What she does to one of the two is done to the other as well: half of it, all of it beyond 20 yards.
    void ReflectPain(Unit* victim, uint32 damage)
    {
        auto const itr = _webPartners.find(victim->GetGUID());
        if (itr == _webPartners.end() || _isReflecting || !damage)
            return;

        if (!HasAuraFor(victim, SPELL_WEB_OF_PAIN_1) && !HasAuraFor(victim, SPELL_WEB_OF_PAIN_2))
            return;

        ObjectGuid const guid = itr->second;
        Player* other = ObjectAccessor::GetPlayer(*me, guid);
        if (!other || !other->IsAlive())
            return;

        float const distance = victim->GetExactDist2d(other);
        int32 const amount = int32(damage * (distance > 20.0f ? 1.0f : 0.5f));
        scheduler.Schedule(100ms, [this, guid, amount](TaskContext /*context*/)
        {
            Player* partner = ObjectAccessor::GetPlayer(*me, guid);
            if (!partner || !partner->IsAlive() || !IsFighting())
                return;

            _isReflecting = true;
            StrikeFor(me, partner, SPELL_WEB_OF_PAIN_1, SpareBot(partner, amount, 8));
            _isReflecting = false;
        });
    }

    void CastNecroticVenom()
    {
        DoCastSelf(SPELL_NECROTIC_VENOM);
        for (Player* victim : PickVictims(me, 100.0f, OnePer(me->GetMap(), 10, 1, 2), SPELL_NECROTIC_VENOM_MARK))
            MarkThen(victim, SPELL_NECROTIC_VENOM_MARK, 10s, [this](Player* player)
            {
                MarkWith(player, SPELL_NECROTIC_VENOM_DOT, 6s, 1s, [this](Player* target)
                {
                    AddPool(target->GetPosition());
                    for (Player* other : GetFighters(me->GetMap(), target->GetPosition(), 7.0f))
                        if (other != target)
                            StrikeSparing(me, other, SPELL_NECROTIC_VENOM_NEAR, 3);
                }, nullptr);
            });
    }

    void AddPool(Position const& place)
    {
        Position spot = place;
        me->UpdateGroundPositionZ(spot.m_positionX, spot.m_positionY, spot.m_positionZ);
        if (spot.GetPositionZ() > BelowPlatforms)
            AddZone(spot, PoolRadius, 90s, SPELL_VENOMOUS_POOL, SPELL_VENOMOUS_POOL_HIT, 3);
    }

    void StartFeedingTime()
    {
        Talk(EMOTE_FEEDING_TIME);
        Talk(SAY_FEEDING_TIME);
        DoCastSelf(SPELL_FEEDING_TIME, true);
        _isBusy = true;
        me->AttackStop();
        SetAway(me, true);

        uint32 const count = Is25ManRaid() ? 8 : 4;
        for (uint32 i = 0; i < count; ++i)
            DropSpiderling(PointFrom(Platforms[_platform], frand(8.0f, 28.0f), RandomAngle()));

        always.ScheduleEvent(EVENT_AMBUSH_MARK, 7s);
    }

    void DropSpiderling(Position const& place)
    {
        Position spot = place;
        spot.m_positionZ += 2.0f;
        me->UpdateGroundPositionZ(spot.m_positionX, spot.m_positionY, spot.m_positionZ);
        if (spot.GetPositionZ() > BelowPlatforms)
            SummonFighter(NPC_VENOMOUS_SPIDERLING, spot);
    }

    void MarkAmbush()
    {
        _ambushPlace = Platforms[_platform];
        std::vector<Player*> const targets = PickVictims(me, 100.0f, 1);
        // Never on a bridge, she would stand in the air.
        if (!targets.empty() && targets.front()->IsWithinDist2d(&Platforms[_platform], PlatformRadius - 6.0f))
            _ambushPlace = targets.front()->GetPosition();

        PlaceMark(me, _ambushPlace, 3s, VISUAL_DARK_ZONE);
        always.ScheduleEvent(EVENT_AMBUSH, 3s);
    }

    void Ambush()
    {
        _isBusy = false;
        me->NearTeleportTo(_ambushPlace.GetPositionX(), _ambushPlace.GetPositionY(), _ambushPlace.GetPositionZ(),
            me->GetOrientation());
        SetAway(me, false);
        for (Player* player : Fighters())
        {
            float const distance = player->GetExactDist2d(&_ambushPlace);
            StrikeSparing(me, player, SPELL_VILE_AMBUSH, 25, AmbushPart(distance));
            if (distance < 15.0f && player->IsAlive())
                PushFrom(_ambushPlace, player, 12.0f, 8.0f);
        }

        ChaseAgain();
    }

    void ChaseAgain()
    {
        if (Unit* victim = me->SelectVictim())
        {
            me->Attack(victim, true);
            me->GetMotionMaster()->MoveChase(victim);
        }
    }

    // ---- the roc

    void CastTwistingShadows()
    {
        DoCastSelf(SPELL_TWISTING_SHADOWS);
        for (Player* victim : PickVictims(me, 100.0f, OnePer(me->GetMap(), 10, 1, 2), SPELL_TWISTING_MARK))
            MarkThen(victim, SPELL_TWISTING_MARK, 10s, [this](Player* player)
            {
                Creature* tornado = AddZone(player->GetPosition(), TornadoRadius, 30s, SPELL_TWISTING_LOOK,
                    SPELL_TWISTING_HOLD);
                if (!tornado)
                    return;

                tornado->SetSpeed(MOVE_WALK, 0.8f, true);
                tornado->GetMotionMaster()->MoveRandom(10.0f);
            });
    }

    void CastGatheringClouds()
    {
        Talk(EMOTE_GATHERING_CLOUDS);
        Talk(SAY_GATHERING_CLOUDS);
        DoCastSelf(SPELL_GATHERING_CLOUDS);
        scheduler.Schedule(3500ms, [this](TaskContext context)
        {
            if (!IsFighting() || !me->HasUnitState(UNIT_STATE_CASTING))
                return;

            Position const place = me->GetPosition();
            for (Player* player : Fighters())
            {
                // The further away, the more quills hit.
                float const distance = player->GetExactDist2d(&place);
                StrikeSparing(me, player, SPELL_GATHERING_CLOUDS_HIT, 4,
                    std::clamp(0.2f + distance / 100.0f, 0.3f, 0.7f));
                if (player->IsAlive() && !IsBot(player))
                    PushFrom(place, player, 4.0f, 1.5f);
            }

            if (context.GetRepeatCounter() < 7)
                context.Repeat(1s);
        });
    }

    void CastRazorWing()
    {
        Unit* victim = me->GetVictim();
        if (!victim)
            return;

        Talk(EMOTE_RAZOR_WING);
        Talk(SAY_RAZOR_WING);
        float const angle = me->GetAngle(victim);
        if (!_aimed.Start(me, angle, SPELL_RAZOR_WING))
            return;

        scheduler.Schedule(4500ms, [this, angle](TaskContext /*context*/)
        {
            if (!IsFighting())
                return;

            for (Player* player : Fighters())
                if (IsInCone(me->GetPosition(), angle, RazorWingWidth, 100.0f, player->GetPosition()))
                {
                    StrikeSparing(me, player, SPELL_RAZOR_WING_HIT, 15);
                    if (player->IsAlive() && !IsTank(player))
                        PushFrom(me->GetPosition(), player, 15.0f, 10.0f);
                }
        });
    }

    void StartFlight()
    {
        if (!_isRoc || _isBusy || _platform + 1 >= PlatformCount)
            return;

        _isBusy = true;
        _isWaiting = true;
        ++_flights;
        _nextPoint = POINT_OVER_BRIDGE;
        _lastPoint = 0;
        _stormTime = 1;
        // Passive, or every tick would send her back after her victim.
        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        SetFlying(true);
        _flightTime = 0;

        Position const& goal = Platforms[_platform + 1];
        PlaceMark(me, goal, Seconds(StormTime), SPELL_EYE_OF_THE_STORM);
    }

    // First to a point over the bridge, then down onto the next platform. If she does not arrive in time she is set
    // down there.
    void UpdateFlight(uint32 diff)
    {
        if (!_isWaiting)
            return;

        _flightTime += diff;
        if (!_nextPoint || _flightTime > 14 * IN_MILLISECONDS)
        {
            Land();
            return;
        }

        if (_nextPoint == _lastPoint)
            return;

        _lastPoint = _nextPoint;
        if (_nextPoint == POINT_OVER_BRIDGE)
            me->GetMotionMaster()->MoveTakeoff(POINT_OVER_BRIDGE, OverBridges[_platform], FlightSpeed);
        else
            me->GetMotionMaster()->MoveLand(POINT_LANDING, Platforms[_platform + 1], FlightSpeed);
    }

    void Land()
    {
        _isWaiting = false;
        _isBusy = false;
        Position const from = OverBridges[_platform];
        ++_platform;
        SetFlying(false);
        Position const& place = Platforms[_platform];
        me->NearTeleportTo(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), place.GetOrientation());
        me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        me->SetReactState(REACT_AGGRESSIVE);
        RemoveZones(SPELL_TWISTING_HOLD);
        ChaseAgain();

        // Her children wait on the bridge.
        for (uint8 i = 0; i < 2; ++i)
        {
            Position spot = from;
            spot.m_positionZ -= 18.0f;
            DropSpiderling(spot);
        }
    }

    // The storm: every second a little worse, and nothing in its eye.
    void BlowStorm()
    {
        if (!_stormTime)
            return;

        Position const& eye = Platforms[_isWaiting ? _platform + 1 : _platform];
        float const factor = 1.0f + 0.05f * _stormTime;
        for (Player* player : Fighters())
        {
            if (player->IsWithinDist2d(&eye, PlatformRadius))
                continue;

            StrikeSparing(me, player, SPELL_DARK_STORM_HIT, 3, factor);
            if (IsBot(player) && player->IsAlive() && _stormTime >= TimeForBots)
                BringTo(player, eye, 12.0f);
        }

        if (++_stormTime > StormTime)
            _stormTime = 0;
    }

    AimedCast _aimed;
    Position _ambushPlace;
    std::map<ObjectGuid, ObjectGuid> _webPartners;
    std::map<ObjectGuid, uint32> _heldUntil;
    float _energy = 0.0f;
    float _formTime = FirstSpiderTime;
    uint32 _stormTime = 0;
    uint32 _flightTime = 0;
    uint32 _nextPoint = 0;
    uint32 _lastPoint = 0;
    uint8 _platform = 0;
    uint8 _flights = 0;
    bool _isRoc = false;
    bool _isFirstForm = true;
    bool _isBusy = false;               // in the web or in flight: no other ability
    bool _isWaiting = false;            // in flight
    bool _isShown = false;
    bool _isReflecting = false;
};

struct npc_elerethe_spiderling_dc : public NightmareAddAI
{
    npc_elerethe_spiderling_dc(Creature* creature) : NightmareAddAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        me->CallForHelp(10.0f);
    }
};

// Lies on the bridges and bursts when a player comes too near during the fight.
struct npc_elerethe_egg_sac_dc : public ScriptedAI
{
    npc_elerethe_egg_sac_dc(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatMovement(false);
        _timer = urand(500, 1500);
        _isBurst = false;
    }

    void AttackStart(Unit* /*who*/) override { }

    void UpdateAI(uint32 diff) override
    {
        if (_timer > diff)
        {
            _timer -= diff;
            return;
        }

        _timer = 700;
        InstanceScript* instance = me->GetInstanceScript();
        bool const isFight = instance && instance->GetBossState(DATA_ELERETHE) == IN_PROGRESS;
        if (_isBurst)
        {
            // Whole again for the next try.
            if (!isFight)
            {
                _isBurst = false;
                me->SetVisible(true);
            }
            return;
        }

        if (!isFight)
            return;

        for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), 2.5f))
            if (!IsBot(player) && std::abs(player->GetPositionZ() - me->GetPositionZ()) < 5.0f)
            {
                Burst(instance, player);
                return;
            }
    }

private:
    void Burst(InstanceScript* instance, Player* player)
    {
        _isBurst = true;
        me->SetVisible(false);
        Creature* elerethe = FindCreature(instance, DATA_ELERETHE);
        if (!elerethe || !elerethe->IsAIEnabled)
            return;

        for (uint8 i = 0; i < 3; ++i)
            if (Creature* spider = elerethe->SummonCreature(NPC_SKITTERING_SPIDERLING,
                PointFrom(me->GetPosition(), 1.5f, RandomAngle()), TEMPSUMMON_CORPSE_TIMED_DESPAWN, 3000))
                spider->AI()->AttackStart(player);
    }

    uint32 _timer = 0;
    bool _isBurst = false;
};

struct npc_en_nightmother_dc : public NightmareAddAI
{
    npc_en_nightmother_dc(Creature* creature) : NightmareAddAI(creature) { }

    void EnterEvadeMode(EvadeReason why) override
    {
        SetAway(me, false);
        ScriptedAI::EnterEvadeMode(why);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_NOXIOUS_VENOM, 4s, 5s);
        events.ScheduleEvent(EVENT_AMBUSH_MARK, 15s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_NOXIOUS_VENOM:
                DoCastSelf(SPELL_NOXIOUS_VENOM);
                for (Player* player : PickVictims(me, 60.0f, 3))
                    PlacePool(me, player->GetPosition(), PoolRadius, 15s, SPELL_VENOMOUS_POOL, SPELL_VENOMOUS_POOL_HIT,
                        4);
                events.ScheduleEvent(EVENT_NOXIOUS_VENOM, 10s, 13s);
                break;
            case EVENT_AMBUSH_MARK:
                for (Player* player : PickVictims(me, 45.0f, 1))
                {
                    _place = player->GetPosition();
                    PlaceMark(me, _place, 4s, VISUAL_DARK_ZONE);
                    SetAway(me, true);
                    events.ScheduleEvent(EVENT_WRETCHED_AMBUSH, 4s);
                }
                events.ScheduleEvent(EVENT_AMBUSH_MARK, 29s);
                break;
            case EVENT_WRETCHED_AMBUSH:
                me->NearTeleportTo(_place.GetPositionX(), _place.GetPositionY(), _place.GetPositionZ(),
                    me->GetOrientation());
                SetAway(me, false);
                for (Player* player : GetFighters(me->GetMap(), _place, 60.0f))
                    StrikeSparing(me, player, SPELL_WRETCHED_AMBUSH, 20,
                        AmbushPart(player->GetExactDist2d(&_place)));
                if (Unit* victim = me->GetVictim())
                    me->GetMotionMaster()->MoveChase(victim);
                break;
            default:
                break;
        }
    }

private:
    Position _place;
};

struct npc_en_shadowfeather_dc : public NightmareAddAI
{
    npc_en_shadowfeather_dc(Creature* creature) : NightmareAddAI(creature) { }

    void EnterEvadeMode(EvadeReason why) override
    {
        ScriptedAI::EnterEvadeMode(why);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _winds = 0;
        events.ScheduleEvent(EVENT_TALONS, 4s);
        events.ScheduleEvent(EVENT_GATHERING_WINDS, 20s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_TALONS:
                DoCastVictim(SPELL_TALONS);
                events.ScheduleEvent(EVENT_TALONS, 10s);
                break;
            case EVENT_GATHERING_WINDS:
                DoCastSelf(SPELL_GATHERING_WINDS);
                _winds = 4;
                _windTimer = 3500;
                events.ScheduleEvent(EVENT_GATHERING_WINDS, 24s);
                break;
            default:
                break;
        }
    }

    void UpdateAI(uint32 diff) override
    {
        NightmareAddAI::UpdateAI(diff);
        if (!_winds || !me->IsInCombat())
            return;

        if (_windTimer > diff)
        {
            _windTimer -= diff;
            return;
        }

        _windTimer = 1000;
        --_winds;
        for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), 60.0f))
            StrikeSparing(me, player, SPELL_GATHERING_WINDS_HIT, 4);
    }

private:
    uint32 _windTimer = 0;
    uint8 _winds = 0;
};

void AddSC_dc_boss_elerethe_renferal()
{
    RegisterNightmareCreatureAI(boss_elerethe_renferal_dc);
    RegisterNightmareCreatureAI(npc_elerethe_spiderling_dc);
    RegisterNightmareCreatureAI(npc_elerethe_egg_sac_dc);
    RegisterNightmareCreatureAI(npc_en_nightmother_dc);
    RegisterNightmareCreatureAI(npc_en_shadowfeather_dc);
}
