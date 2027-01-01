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

// Ported from ArgusCore (Kalimdor/Firelands/boss_bethtilac.cpp, "not tested in game" says its author); what the drones
// do without energy from the Legends-of-Azeroth family (same path). Timers: BigWigs_Cataclysm / DBM-Cataclysm.
// AC deltas:
//   * Who is on the web and who is below is decided by IsOnBethtilacsWeb (header). She hits and is hit only on her own
//     level (CanAIAttack, DamageTaken), and so do her children.
//   * Without anybody on the web she is passive in the middle of it instead of going home.
//   * Her energy is the timer of the next Smoldering Devastation; the blue bar only shows it.
//   * A filament takes one player up by teleport, a little after its spinner has been taunted down or killed.
//   * Bots cannot use filaments: as soon as a human climbs (or if nobody does for a while) the script takes a team of
//     them up, and down again shortly before a Smoldering Devastation ends. Humans have to jump themselves.
//   * Consume and the energy of the drones are done by the AI: their spells need rows in `conditions`.
//   * The Widow's Kiss: its aura has no spell to trigger, the script casts the healing reduction and the fire.
//   * Volatile Burst leaves its killing effect out; the broodling itself becomes the pool of Volatile Poison.
//   * Missing as in ArgusCore: Meteor Burn and the holes it burns into the web, the staff questline.

#include "AchievementCriteriaScript.h"
#include "Containers.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "firelands.h"

namespace Firelands::Bethtilac
{
// Numbers to calibrate
uint8 constexpr DevastationsBeforeGround    = 3;
Milliseconds constexpr FirstDevastationAfter = 80s;
Milliseconds constexpr DevastationEvery     = 90s;
Milliseconds constexpr BotsDownAfter        = 6s;       // of the 8 s that Smoldering Devastation takes
Milliseconds constexpr VenomRainGrace       = 30s;      // after the pull and after every Devastation
Milliseconds constexpr VenomRainEvery       = 5s;
Milliseconds constexpr BotsGoUpAfter        = 14s;      // a raid of bots alone: when the first spinner could be down
Milliseconds constexpr FilamentLasts        = 15s;
Milliseconds constexpr FixateDuration       = 10s;
Milliseconds constexpr PoisonLasts          = 30s;
uint32 constexpr SpiderlingsPerWave         = 8;
uint32 constexpr DroneEnergy                = 90;       // one per second
Milliseconds constexpr LeechPerSecond       = 1s;       // so much sooner comes the next Devastation
uint32 constexpr WidowsKissMaxTicks         = 10;
float constexpr ConsumeRange                = 8.0f;
float constexpr GroundHeight                = 74.05f;
float constexpr SpinnerHangsAt              = 80.0f;
float constexpr ClimbSpeed                  = 20.0f;
uint32 constexpr ShownEnergy                = 9000;

struct WebTeam
{
    uint32 Tanks;
    uint32 Healers;
    uint32 Others;
};

WebTeam constexpr WebTeam10                 = { 1, 1, 3 };
WebTeam constexpr WebTeam25                 = { 1, 3, 6 };

enum Spells
{
    // Beth'tilac
    SPELL_ZERO_POWER                = 96301,
    SPELL_EMBER_FLARE_WEB           = 98934,
    SPELL_EMBER_FLARE_GROUND        = 99859,
    SPELL_VENOM_RAIN                = 99333,
    SPELL_SMOLDERING_DEVASTATION    = 99052,
    SPELL_THE_WIDOWS_KISS           = 99476,
    SPELL_THE_WIDOWS_KISS_EFFECT    = 99506,
    SPELL_FRENZY                    = 99497,

    // Filaments and spinners
    SPELL_FILAMENT_THREAD           = 98623,
    SPELL_FILAMENT_DOWN             = 98149,
    SPELL_TEMPERAMENT               = 98958,
    SPELL_BURNING_ACID              = 98471,
    SPELL_FIERY_WEB_SPIN            = 97202,

    // Drones
    SPELL_BOILING_SPATTER           = 99463,
    SPELL_FIXATE_MARK               = 99526,
    SPELL_FIXATE                    = 99559,
    SPELL_CONSUME                   = 100634,

    // Broodlings
    SPELL_FIXATE_BROODLING          = 99999,
    SPELL_VOLATILE_BURST            = 99990,
    SPELL_VOLATILE_POISON           = 99276
};

enum Events
{
    // Beth'tilac
    EVENT_ARRIVED                   = 1,
    EVENT_CHECK_WEB                 = 2,
    EVENT_EMBER_FLARE               = 3,
    EVENT_SPINNERS                  = 4,
    EVENT_DRONE                     = 5,
    EVENT_SPIDERLINGS               = 6,
    EVENT_DEVASTATION               = 7,
    EVENT_GO_DOWN                   = 8,
    EVENT_FRENZY                    = 9,
    EVENT_THE_WIDOWS_KISS           = 10,
    EVENT_BERSERK                   = 11,

    // Her children
    EVENT_BURNING_ACID              = 12,
    EVENT_FIERY_WEB_SPIN            = 13,
    EVENT_BOILING_SPATTER           = 14,
    EVENT_CONSUME                   = 15,
    EVENT_ENERGY                    = 16,
    EVENT_FIXATE                    = 17,
    EVENT_FIXATE_OFF                = 18,
    EVENT_LEECH                     = 19,
    EVENT_LOOK_FOR_DRONE            = 20,
    EVENT_CHECK_SPINNER             = 21
};

enum Texts
{
    EMOTE_SPINNERS                  = 0,
    EMOTE_DEVASTATION               = 1
};

enum Actions
{
    ACTION_SOMEBODY_CLIMBS          = 100,
    ACTION_LEECHED                  = 101,
    ACTION_DROP_FILAMENT            = 102,  // Beth'tilac: see SetGUID
    ACTION_LET_CLIMB                = 103,
    ACTION_LEAVE_WEB                = 104
};

enum Misc
{
    POINT_WEB                       = 1,
    POINT_GROUND                    = 2,
    GUID_SPINNER_DOWN               = 1,    // SetGUID on Beth'tilac: this spinner hangs no longer
    GUID_SPINNER                    = 2,    // SetGUID on a filament: this spinner hangs on it
    DATA_HANGING                    = 1,
    DATA_DEATH_FROM_ABOVE           = 5821  // the achievement: no drone has died below the web
};

enum class Phase : uint8
{
    Waiting,
    Web,
    Ground
};

Position const GroundMiddle         = { 41.594f, 378.043f, GroundHeight, 0.0f };
Position const DronePosition        = { 11.773f, 479.865f, 78.51f, 0.0f };
Position const FilamentPosition     = { 48.428f, 376.85f, 106.8785f, 0.0f };
Position const SpiderlingPositions[] =
{
    {  24.691f, 298.297f, 81.54f, 0.0f },
    { 134.570f, 360.037f, 85.42f, 0.0f },
    {  86.338f, 442.826f, 76.72f, 0.0f }
};
Position const WebLandings[] =
{
    { 55.301f, 375.729f, 111.0f, 0.94f },
    { 75.372f, 374.039f, 111.0f, 2.18f },
    { 59.665f, 406.437f, 111.0f, 5.02f }
};

bool IsFighter(Player const* player)
{
    return player && player->IsAlive() && !player->IsGameMaster();
}

// Below in her lair or up on the web
std::vector<Player*> GetPlayersOn(bool web, Unit const* source)
{
    std::vector<Player*> players;
    for (auto const& ref : source->GetMap()->GetPlayers())
        if (Player* player = ref.GetSource())
            if (IsFighter(player) && IsOnBethtilacsWeb(player) == web && source->IsWithinDist(player, 150.0f))
                players.push_back(player);

    return players;
}

Player* SelectPlayerBelow(Unit const* source)
{
    std::vector<Player*> const players = GetPlayersOn(false, source);
    return players.empty() ? nullptr : Acore::Containers::SelectRandomContainerElement(players);
}

void TeleportUp(Player* player)
{
    Position const& place = WebLandings[urand(0, std::size(WebLandings) - 1)];
    player->NearTeleportTo(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), place.GetOrientation());
}

void TeleportDown(Player* player)
{
    float const angle = frand(0.0f, 2.0f * float(M_PI));
    float const distance = frand(6.0f, 12.0f);
    float const x = GroundMiddle.GetPositionX() + distance * std::cos(angle);
    float const y = GroundMiddle.GetPositionY() + distance * std::sin(angle);
    float z = player->GetMapHeight(x, y, GroundHeight + 5.0f);
    if (std::fabs(z - GroundHeight) > 10.0f)
        z = GroundHeight;
    player->NearTeleportTo(x, y, z + 0.5f, angle);
}

// 52498 - Beth'tilac
struct boss_bethtilac : public FirelandsBossAI
{
    boss_bethtilac(Creature* creature) : FirelandsBossAI(creature, DATA_BETHTILAC)
    {
        me->setActive(true);
        // The scheduler of BossAI stands still during a cast, but the bots have to leave the web within one
        scheduler.ClearValidator();
    }

    void Reset() override
    {
        _Reset();
        _phase = Phase::Waiting;
        _arrived = false;
        _devastations = 0;
        _dronesDiedAbove = true;
        me->SetReactState(REACT_AGGRESSIVE);
        me->SetCanFly(false);
        me->SetDisableGravity(false);
        me->setPowerType(POWER_MANA);
        me->SetMaxPower(POWER_MANA, ShownEnergy);
        me->SetPower(POWER_MANA, ShownEnergy);
        DoCastSelf(SPELL_ZERO_POWER, true);
    }

    void JustEngagedWith(Unit* who) override
    {
        if (!StartEncounter(who))
            return;

        _phase = Phase::Web;
        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        me->SetCanFly(true);
        me->SetDisableGravity(true);
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MoveTakeoff(POINT_WEB, BethtilacWebMiddle, ClimbSpeed, true);

        _sinceWebEmpty = 0ms;
        events.ScheduleEvent(EVENT_ARRIVED, 6s);
        events.ScheduleEvent(EVENT_CHECK_WEB, 1s);
        events.ScheduleEvent(EVENT_EMBER_FLARE, 6s);
        events.ScheduleEvent(EVENT_SPIDERLINGS, 11s);
        events.ScheduleEvent(EVENT_SPINNERS, 12s);
        events.ScheduleEvent(EVENT_SPINNERS, 24s);
        events.ScheduleEvent(EVENT_SPINNERS, 35s);
        events.ScheduleEvent(EVENT_DRONE, 45s);
        ScheduleDevastation(FirstDevastationAfter);
        events.ScheduleEvent(EVENT_BERSERK, 10min);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        // Nobody of her level to fight with is not the end of the fight
        if (_phase == Phase::Web && why == EVADE_REASON_NO_HOSTILES && me->IsAlive() && me->IsInCombat())
        {
            StayInTheMiddle();
            return;
        }

        FirelandsBossAI::EnterEvadeMode(why);
    }

    bool CanAIAttack(Unit const* target) const override
    {
        return _phase == Phase::Waiting || IsOnBethtilacsWeb(target) == (_phase == Phase::Web);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType type, SpellSchoolMask school) override
    {
        if (attacker && attacker != me && _arrived && !CanAIAttack(attacker))
            damage = 0;

        FirelandsBossAI::DamageTaken(attacker, damage, type, school);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == EFFECT_MOTION_TYPE && id == POINT_WEB && !_arrived)
            events.RescheduleEvent(EVENT_ARRIVED, 1ms);
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
        if (summon->GetEntry() != NPC_SPIDERWEB_FILAMENT)
            DoZoneInCombat(summon);
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        if (summon->GetEntry() == NPC_CINDERWEB_DRONE && !IsOnBethtilacsWeb(summon))
            _dronesDiedAbove = false;
    }

    uint32 GetData(uint32 type) const override
    {
        return type == DATA_DEATH_FROM_ABOVE && _dronesDiedAbove ? 1 : 0;
    }

    void SetGUID(ObjectGuid const& guid, int32 id) override
    {
        Creature* spinner = id == GUID_SPINNER_DOWN ? me->GetMap()->GetCreature(guid) : nullptr;
        if (!spinner || _phase != Phase::Web)
            return;

        // The thread it hung on is left for one player
        Position place = spinner->GetPosition();
        float const ground = me->GetMapHeight(place.GetPositionX(), place.GetPositionY(), GroundHeight + 5.0f);
        place.m_positionZ = std::fabs(ground - GroundHeight) < 10.0f ? ground : GroundHeight;
        if (Creature* filament = me->SummonCreature(NPC_SPIDERWEB_FILAMENT, place, TEMPSUMMON_TIMED_DESPAWN,
            static_cast<uint32>(FilamentLasts.count())))
            if (filament->IsAIEnabled)
                filament->AI()->DoAction(ACTION_LET_CLIMB);
    }

    void DoAction(int32 action) override
    {
        if (_phase != Phase::Web)
            return;

        switch (action)
        {
            case ACTION_SOMEBODY_CLIMBS:
                SendBotsUp();
                break;
            case ACTION_LEECHED:
            {
                Milliseconds const left = events.GetTimeUntilEvent(EVENT_DEVASTATION);
                if (left > LeechPerSecond && left < _devastationTimer)
                    events.RescheduleEvent(EVENT_DEVASTATION, left - LeechPerSecond);
                break;
            }
            default:
                break;
        }
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_ARRIVED:
                _arrived = true;
                if (me->GetExactDist(BethtilacWebMiddle) > 5.0f)
                    me->NearTeleportTo(BethtilacWebMiddle.GetPositionX(), BethtilacWebMiddle.GetPositionY(),
                        BethtilacWebMiddle.GetPositionZ(), BethtilacWebMiddle.GetOrientation());
                break;
            case EVENT_CHECK_WEB:
                CheckWeb();
                events.ScheduleEvent(EVENT_CHECK_WEB, 1s);
                break;
            case EVENT_EMBER_FLARE:
                DoCastAOE(_phase == Phase::Web ? SPELL_EMBER_FLARE_WEB : SPELL_EMBER_FLARE_GROUND);
                events.ScheduleEvent(EVENT_EMBER_FLARE, 6s);
                break;
            case EVENT_SPINNERS:
                Talk(EMOTE_SPINNERS);
                SummonSpinners();
                break;
            case EVENT_DRONE:
                me->SummonCreature(NPC_CINDERWEB_DRONE, DronePosition);
                events.ScheduleEvent(EVENT_DRONE, 60s);
                break;
            case EVENT_SPIDERLINGS:
                SummonSpiderlings();
                events.ScheduleEvent(EVENT_SPIDERLINGS, 30s);
                break;
            case EVENT_DEVASTATION:
                Devastation();
                break;
            case EVENT_GO_DOWN:
                GoDown();
                break;
            case EVENT_FRENZY:
                DoCastSelf(SPELL_FRENZY, true);
                events.ScheduleEvent(EVENT_FRENZY, 7s);
                break;
            case EVENT_THE_WIDOWS_KISS:
                DoCastVictim(SPELL_THE_WIDOWS_KISS);
                events.ScheduleEvent(EVENT_THE_WIDOWS_KISS, 32s);
                break;
            case EVENT_BERSERK:
                DoCastSelf(SPELL_BERSERK, true);
                break;
            default:
                break;
        }
    }

private:
    void ScheduleDevastation(Milliseconds timer)
    {
        _devastationTimer = timer;
        events.RescheduleEvent(EVENT_DEVASTATION, timer);
    }

    void StayInTheMiddle()
    {
        if (me->HasReactState(REACT_PASSIVE))
            return;

        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MovePoint(0, BethtilacWebMiddle, FORCED_MOVEMENT_NONE, 0.0f, false);
    }

    void CheckWeb()
    {
        // The bar is only for the eye
        Milliseconds const left = events.GetTimeUntilEvent(EVENT_DEVASTATION);
        if (left <= _devastationTimer)
            me->SetPower(POWER_MANA, static_cast<uint32>(ShownEnergy * left.count() / _devastationTimer.count()));

        if (!_arrived)
            return;

        if (!GetPlayersOn(true, me).empty())
        {
            _sinceWebEmpty = 0ms;
            _venomRainIn = 0ms;
            if (me->HasReactState(REACT_PASSIVE))
                me->SetReactState(REACT_AGGRESSIVE);
            return;
        }

        StayInTheMiddle();
        _sinceWebEmpty += 1s;

        // Before the rain begins the bots go without a human in front, if there are any
        if (_sinceWebEmpty == VenomRainGrace || (_sinceWebEmpty >= BotsGoUpAfter && IsRaidOfBots(me->GetMap())))
            SendBotsUp();

        if (_sinceWebEmpty <= VenomRainGrace)
            return;

        if (_venomRainIn > 0ms)
            _venomRainIn -= 1s;
        else if (GetPlayersOn(true, me).empty())
        {
            DoCastAOE(SPELL_VENOM_RAIN);
            _venomRainIn = VenomRainEvery - 1s;
        }
    }

    // Fills the team on the web up with bots
    void SendBotsUp()
    {
        WebTeam wanted = Is25ManRaid() ? WebTeam25 : WebTeam10;
        auto const role = [&wanted](Player* player) -> uint32&
        {
            return player->HasTankSpec() ? wanted.Tanks : player->HasHealSpec() ? wanted.Healers : wanted.Others;
        };

        for (Player* player : GetPlayersOn(true, me))
            if (uint32& open = role(player))
                --open;

        for (Player* player : GetPlayersOn(false, me))
        {
            if (!IsBot(player))
                continue;

            uint32& open = role(player);
            if (!open)
                continue;

            --open;
            TeleportUp(player);
            // The tank has to hold her as soon as he is up
            if (player->HasTankSpec())
                DoAddThreat(player, 100000.0f);
        }
    }

    void SummonSpinners()
    {
        for (uint32 i = 0; i < RAID_MODE<uint32>(2, 4, 2, 4); ++i)
        {
            Position place = FilamentPosition;
            place.m_positionX += frand(-8.0f, 8.0f);
            place.m_positionY += frand(-8.0f, 8.0f);

            Creature* spinner = me->SummonCreature(NPC_CINDERWEB_SPINNER, place);
            Creature* filament = me->SummonCreature(NPC_SPIDERWEB_FILAMENT, place);
            if (spinner && filament && filament->IsAIEnabled)
                filament->AI()->SetGUID(spinner->GetGUID(), GUID_SPINNER);
        }
    }

    void SummonSpiderlings()
    {
        Position const place = SpiderlingPositions[urand(0, std::size(SpiderlingPositions) - 1)];
        scheduler.Schedule(1ms, [this, place](TaskContext context)
        {
            me->SummonCreature(NPC_CINDERWEB_SPIDERLING, place);
            if (context.GetRepeatCounter() + 1 < SpiderlingsPerWave)
                context.Repeat(500ms);
        });

        if (IsHeroic())
            for (uint32 i = 0; i < RAID_MODE<uint32>(0, 0, 1, 2); ++i)
                me->SummonCreature(NPC_ENGORGED_BROODLING, place);
    }

    void Devastation()
    {
        ++_devastations;
        Talk(EMOTE_DEVASTATION);
        StayInTheMiddle();
        // She casts where she is, not on the way
        me->StopMoving();
        DoCastAOE(SPELL_SMOLDERING_DEVASTATION);

        _sinceWebEmpty = 0ms;
        scheduler.Schedule(BotsDownAfter, [this](TaskContext /*context*/)
        {
            for (Player* player : GetPlayersOn(true, me))
                if (IsBot(player))
                    TeleportDown(player);
        });

        events.CancelEvent(EVENT_SPINNERS);
        if (_devastations < DevastationsBeforeGround)
        {
            events.RescheduleEvent(EVENT_EMBER_FLARE, 14s);
            events.ScheduleEvent(EVENT_SPINNERS, 20s);
            events.ScheduleEvent(EVENT_SPINNERS, 29s);
            events.ScheduleEvent(EVENT_SPINNERS, 40s);
            ScheduleDevastation(DevastationEvery);
        }
        else
        {
            events.CancelEvent(EVENT_CHECK_WEB);
            events.CancelEvent(EVENT_DRONE);
            events.CancelEvent(EVENT_SPIDERLINGS);
            events.RescheduleEvent(EVENT_EMBER_FLARE, 15s);
            events.ScheduleEvent(EVENT_GO_DOWN, 10s);
        }
    }

    // The web burns away: from here on everybody is on the ground
    void GoDown()
    {
        _phase = Phase::Ground;
        me->SetPower(POWER_MANA, 0);
        me->GetMotionMaster()->Clear();
        me->SetCanFly(false);
        me->SetDisableGravity(false);
        me->GetMotionMaster()->MoveJump(GroundMiddle, 40.0f, 20.0f, POINT_GROUND);

        for (Player* player : GetPlayersOn(true, me))
            TeleportDown(player);

        std::vector<ObjectGuid> const children(summons.begin(), summons.end());
        for (ObjectGuid const& guid : children)
            if (Creature* child = me->GetMap()->GetCreature(guid))
                if (child->IsAIEnabled)
                    child->AI()->DoAction(ACTION_LEAVE_WEB);

        me->SetReactState(REACT_AGGRESSIVE);
        events.ScheduleEvent(EVENT_FRENZY, 10s);
        events.ScheduleEvent(EVENT_THE_WIDOWS_KISS, 37s);   // 47 s after the last Devastation has begun
    }

    Milliseconds _devastationTimer = FirstDevastationAfter;
    Milliseconds _sinceWebEmpty = 0ms;
    Milliseconds _venomRainIn = 0ms;
    Phase _phase = Phase::Waiting;
    bool _dronesDiedAbove = true;
    uint8 _devastations = 0;
    bool _arrived = false;
};

// What her children have in common: they fight on their own level, and go only with her
struct BethtilacChildAI : public ScriptedAI
{
    BethtilacChildAI(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()) { }

    bool CanAIAttack(Unit const* target) const override
    {
        return IsOnBethtilacsWeb(target) == IsOnBethtilacsWeb(me);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        if (!GetBethtilac())
            ScriptedAI::EnterEvadeMode(why);
    }

protected:
    Creature* GetBethtilac() const
    {
        if (!_instance || _instance->GetBossState(DATA_BETHTILAC) != IN_PROGRESS)
            return nullptr;

        Creature* bethtilac = _instance->GetCreature(DATA_BETHTILAC);
        return bethtilac && bethtilac->IsAlive() && bethtilac->IsAIEnabled ? bethtilac : nullptr;
    }

    InstanceScript* _instance;
};

// 53082 - Spiderweb Filament: the end of a spinner's thread on the web, or the thread players can climb
struct npc_bethtilac_filament : public BethtilacChildAI
{
    npc_bethtilac_filament(Creature* creature) : BethtilacChildAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetIsCombatDisallowed(true);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
        me->SetCanFly(true);
        me->SetDisableGravity(true);
    }

    void SetGUID(ObjectGuid const& guid, int32 id) override
    {
        Creature* spinner = id == GUID_SPINNER ? me->GetMap()->GetCreature(guid) : nullptr;
        if (!spinner)
            return;

        _spinnerGUID = guid;
        DoCast(spinner, SPELL_FILAMENT_THREAD, true);
        events.ScheduleEvent(EVENT_CHECK_SPINNER, 1s);
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_LET_CLIMB)
            return;

        _climbable = true;
        DoCastSelf(SPELL_FILAMENT_DOWN, true);
        me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        me->SetNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
    }

    bool BeforeSpellClick(Unit* clicker) override
    {
        Player* player = clicker->ToPlayer();
        Creature* bethtilac = GetBethtilac();
        if (!_climbable || !bethtilac || !player || !player->IsAlive())
            return false;

        _climbable = false;
        TeleportUp(player);
        bethtilac->AI()->DoAction(ACTION_SOMEBODY_CLIMBS);
        me->RemoveNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
        me->DespawnOrUnsummon(500ms);
        // Everything is done here. The row in npc_spellclick_spells is never cast, but without one the core hides the
        // flag from the players (Player::CanSeeSpellClickOn).
        return false;
    }

    void AttackStart(Unit* /*who*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);
        if (events.ExecuteEvent() != EVENT_CHECK_SPINNER)
            return;

        Creature* spinner = me->GetMap()->GetCreature(_spinnerGUID);
        if (spinner && spinner->IsAlive() && spinner->IsAIEnabled && spinner->AI()->GetData(DATA_HANGING))
            events.ScheduleEvent(EVENT_CHECK_SPINNER, 1s);
        else
            me->DespawnOrUnsummon();
    }

private:
    ObjectGuid _spinnerGUID;
    bool _climbable = false;
};

// 52524 - Cinderweb Spinner: hangs from the web until it is taunted or killed
struct npc_bethtilac_spinner : public BethtilacChildAI
{
    npc_bethtilac_spinner(Creature* creature) : BethtilacChildAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCanFly(true);
        me->SetDisableGravity(true);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_TEMPERAMENT, true);
        me->GetMotionMaster()->MovePoint(0, me->GetPositionX(), me->GetPositionY(), SpinnerHangsAt,
            FORCED_MOVEMENT_NONE, 0.0f, 0.0f, false);
        events.ScheduleEvent(EVENT_BURNING_ACID, 7s, 15s);
        if (IsHeroic())
            events.ScheduleEvent(EVENT_FIERY_WEB_SPIN, 5s, 15s);
    }

    // It can be hit by those below from the start on
    bool CanAIAttack(Unit const* target) const override
    {
        return !IsOnBethtilacsWeb(target);
    }

    void SpellHit(Unit* caster, SpellInfo const* spellInfo) override
    {
        if (!_hanging || (!spellInfo->HasEffect(SPELL_EFFECT_ATTACK_ME) && !spellInfo->HasAura(SPELL_AURA_MOD_TAUNT)))
            return;

        ComeDown();
        me->SetReactState(REACT_AGGRESSIVE);
        me->GetMotionMaster()->MoveFall();
        events.CancelEvent(EVENT_FIERY_WEB_SPIN);
        if (caster && CanAIAttack(caster))
            AttackStart(caster);
    }

    void JustDied(Unit* /*killer*/) override
    {
        if (_hanging)
            ComeDown();
    }

    uint32 GetData(uint32 type) const override
    {
        return type == DATA_HANGING && _hanging ? 1 : 0;
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_LEAVE_WEB && _hanging)
            me->DespawnOrUnsummon();
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        switch (events.ExecuteEvent())
        {
            case EVENT_BURNING_ACID:
                DoCastAOE(SPELL_BURNING_ACID);
                events.ScheduleEvent(EVENT_BURNING_ACID, 7s, 15s);
                break;
            case EVENT_FIERY_WEB_SPIN:
                DoCastAOE(SPELL_FIERY_WEB_SPIN);
                events.ScheduleEvent(EVENT_FIERY_WEB_SPIN, 25s, 30s);
                break;
            default:
                break;
        }

        if (!_hanging)
            DoMeleeAttackIfReady();
    }

private:
    void ComeDown()
    {
        _hanging = false;
        me->InterruptNonMeleeSpells(false);
        me->RemoveAurasDueToSpell(SPELL_FILAMENT_THREAD);
        me->RemoveAurasDueToSpell(SPELL_TEMPERAMENT);
        me->SetCanFly(false);
        me->SetDisableGravity(false);
        if (Creature* bethtilac = GetBethtilac())
            bethtilac->AI()->SetGUID(me->GetGUID(), GUID_SPINNER_DOWN);
    }

    bool _hanging = true;
};

// 52581 - Cinderweb Drone
struct npc_bethtilac_drone : public BethtilacChildAI
{
    npc_bethtilac_drone(Creature* creature) : BethtilacChildAI(creature) { }

    void Reset() override
    {
        me->setPowerType(POWER_MANA);
        me->SetMaxPower(POWER_MANA, DroneEnergy);
        me->SetPower(POWER_MANA, DroneEnergy);
        DoCastSelf(SPELL_ZERO_POWER, true);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_ENERGY, 1s);
        events.ScheduleEvent(EVENT_CONSUME, 3s);
        events.ScheduleEvent(EVENT_BURNING_ACID, 7s, 15s);
        events.ScheduleEvent(EVENT_BOILING_SPATTER, 14s, 20s);
        if (IsHeroic())
            events.ScheduleEvent(EVENT_FIXATE, 12s, 15s);
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_LEAVE_WEB && _climbed)
            me->DespawnOrUnsummon();
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim() && !_climbed)
            return;

        events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 const eventId = events.ExecuteEvent())
        {
            ExecuteDroneEvent(eventId);
            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        if (!_climbed)
            DoMeleeAttackIfReady();
    }

private:
    void ExecuteDroneEvent(uint32 eventId)
    {
        switch (eventId)
        {
            case EVENT_ENERGY:
                _energy -= 1;
                me->SetPower(POWER_MANA, _energy);
                if (_energy)
                    events.ScheduleEvent(EVENT_ENERGY, 1s);
                else
                    ClimbUp();
                break;
            case EVENT_CONSUME:
                if (Creature* spiderling = me->FindNearestCreature(NPC_CINDERWEB_SPIDERLING, ConsumeRange))
                {
                    me->HandleEmoteCommand(EMOTE_ONESHOT_ATTACK1H);
                    Unit::Kill(me, spiderling);
                    DoCastSelf(SPELL_CONSUME, true);
                }
                events.ScheduleEvent(EVENT_CONSUME, 3s);
                break;
            case EVENT_BURNING_ACID:
                DoCastAOE(SPELL_BURNING_ACID);
                events.ScheduleEvent(EVENT_BURNING_ACID, 10s, 15s);
                break;
            case EVENT_BOILING_SPATTER:
                if (me->GetVictim())
                    DoCastVictim(SPELL_BOILING_SPATTER);
                events.ScheduleEvent(EVENT_BOILING_SPATTER, 15s, 20s);
                break;
            case EVENT_FIXATE:
                if (Player* target = SelectPlayerBelow(me))
                {
                    me->AddAura(SPELL_FIXATE_MARK, target);
                    // A taunt by the victim itself, and no other one until it ends
                    target->CastSpell(me, SPELL_FIXATE, true);
                    SetTauntImmune(true);
                    events.ScheduleEvent(EVENT_FIXATE_OFF, FixateDuration);
                }
                break;
            case EVENT_FIXATE_OFF:
                SetTauntImmune(false);
                events.ScheduleEvent(EVENT_FIXATE, 20s, 25s);
                break;
            case EVENT_LEECH:
            {
                Creature* bethtilac = GetBethtilac();
                if (!bethtilac)
                    break;

                if (!IsOnBethtilacsWeb(me))
                    me->NearTeleportTo(_webPlace.GetPositionX(), _webPlace.GetPositionY(), _webPlace.GetPositionZ(),
                        _webPlace.GetOrientation());
                bethtilac->AI()->DoAction(ACTION_LEECHED);
                events.ScheduleEvent(EVENT_LEECH, 1s);
                break;
            }
            default:
                break;
        }
    }

    void SetTauntImmune(bool immune)
    {
        me->ApplySpellImmune(0, IMMUNITY_STATE, SPELL_AURA_MOD_TAUNT, immune);
        me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_ATTACK_ME, immune);
    }

    // Out of energy: it goes to its mother and takes hers
    void ClimbUp()
    {
        _climbed = true;
        events.Reset();
        events.ScheduleEvent(EVENT_LEECH, 5s);
        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        me->SetCanFly(true);
        me->SetDisableGravity(true);
        _webPlace = WebLandings[urand(0, std::size(WebLandings) - 1)];
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MoveTakeoff(POINT_WEB, _webPlace, ClimbSpeed, true);
    }

    Position _webPlace;
    uint32 _energy = DroneEnergy;
    bool _climbed = false;
};

// 52447 - Cinderweb Spiderling: crawls to the next drone and is eaten
struct npc_bethtilac_spiderling : public BethtilacChildAI
{
    npc_bethtilac_spiderling(Creature* creature) : BethtilacChildAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        events.ScheduleEvent(EVENT_LOOK_FOR_DRONE, 500ms);
    }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);
        if (events.ExecuteEvent() != EVENT_LOOK_FOR_DRONE)
            return;

        events.ScheduleEvent(EVENT_LOOK_FOR_DRONE, 2s);

        Creature* drone = me->GetMap()->GetCreature(_droneGUID);
        if (drone && drone->IsAlive() && !IsOnBethtilacsWeb(drone))
            return;

        drone = me->FindNearestCreature(NPC_CINDERWEB_DRONE, 200.0f);
        if (drone && !IsOnBethtilacsWeb(drone))
        {
            _droneGUID = drone->GetGUID();
            me->GetMotionMaster()->Clear();
            me->GetMotionMaster()->MoveFollow(drone, 0.0f, 0.0f);
        }
        else if (!_droneGUID.IsEmpty() || !_onTheWay)
        {
            _droneGUID.Clear();
            _onTheWay = true;
            me->GetMotionMaster()->Clear();
            me->GetMotionMaster()->MovePoint(0, GroundMiddle);
        }
    }

private:
    ObjectGuid _droneGUID;
    bool _onTheWay = false;
};

// 53745 - Engorged Broodling (heroic): runs after one player and bursts at the first one it reaches
struct npc_bethtilac_broodling : public BethtilacChildAI
{
    npc_bethtilac_broodling(Creature* creature) : BethtilacChildAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetSpeed(MOVE_RUN, 2.0f, true);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        FindTarget();
    }

    void UpdateAI(uint32 /*diff*/) override
    {
        if (_burst)
            return;

        Player* prey = ObjectAccessor::GetPlayer(*me, _preyGUID);
        if (!IsFighter(prey) || IsOnBethtilacsWeb(prey))
            FindTarget();

        Player* nearest = me->SelectNearestPlayer(3.0f);
        if (!IsFighter(nearest) || me->HasUnitState(UNIT_STATE_STUNNED))
            return;

        _burst = true;
        me->GetMotionMaster()->Clear();
        me->StopMoving();
        me->SetControlled(true, UNIT_STATE_ROOT);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
        DoCastAOE(SPELL_VOLATILE_BURST, true);
        DoCastSelf(SPELL_VOLATILE_POISON, true);
        me->DespawnOrUnsummon(PoisonLasts);
    }

private:
    void FindTarget()
    {
        Player* prey = SelectPlayerBelow(me);
        if (!prey)
            return;

        _preyGUID = prey->GetGUID();
        DoCast(prey, SPELL_FIXATE_BROODLING, true);
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MoveFollow(prey, 0.0f, 0.0f);
    }

    ObjectGuid _preyGUID;
    bool _burst = false;
};

// 98934, 100648, 100834, 100835 - Ember Flare (web) and 99052 - Smoldering Devastation
class spell_bethtilac_only_web : public SpellScript
{
    PrepareSpellScript(spell_bethtilac_only_web);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject* target)
        {
            return !target->ToUnit() || !IsOnBethtilacsWeb(target->ToUnit());
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_bethtilac_only_web::FilterTargets, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

// 98471, 100826, 100827, 100828 - Burning Acid and 97202 - Fiery Web Spin: one player below
class spell_bethtilac_one_below : public SpellScript
{
    PrepareSpellScript(spell_bethtilac_one_below);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject* target)
        {
            Player* player = target->ToPlayer();
            return !player || IsOnBethtilacsWeb(player) || player->HasAura(SPELL_FIERY_WEB_SPIN);
        });
        if (targets.size() > 1)
            Acore::Containers::RandomResize(targets, 1);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_bethtilac_one_below::FilterTargets, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

// 99476 - The Widow's Kiss: every 2 s less healing for the victim and more fire for everybody around
class spell_bethtilac_widows_kiss : public AuraScript
{
    PrepareAuraScript(spell_bethtilac_widows_kiss);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_THE_WIDOWS_KISS_EFFECT });
    }

    void HandlePeriodic(AuraEffect const* aurEff)
    {
        PreventDefaultAction();

        SpellInfo const* effect = sSpellMgr->GetSpellInfo(SPELL_THE_WIDOWS_KISS_EFFECT);
        int32 const ticks = static_cast<int32>(std::clamp<uint32>(aurEff->GetTickNumber(), 1, WidowsKissMaxTicks));
        GetTarget()->CastCustomSpell(SPELL_THE_WIDOWS_KISS_EFFECT, SPELLVALUE_BASE_POINT0,
            effect->Effects[EFFECT_0].CalcValue() * ticks, GetTarget(), true);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_bethtilac_widows_kiss::HandlePeriodic, EFFECT_0,
            SPELL_AURA_PERIODIC_DUMMY);
    }
};

// 99990, 100838 - Volatile Burst: the broodling stays as a pool of poison
class spell_bethtilac_volatile_burst : public SpellScript
{
    PrepareSpellScript(spell_bethtilac_volatile_burst);

    void PreventKill(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_bethtilac_volatile_burst::PreventKill, EFFECT_2,
            SPELL_EFFECT_INSTAKILL);
    }
};

class achievement_death_from_above : public AchievementCriteriaScript
{
public:
    achievement_death_from_above() : AchievementCriteriaScript("achievement_death_from_above") { }

    bool OnCheck(Player* /*source*/, Unit* target, uint32 /*criteriaId*/) override
    {
        Creature* bethtilac = target ? target->ToCreature() : nullptr;
        return bethtilac && bethtilac->IsAIEnabled && bethtilac->AI()->GetData(DATA_DEATH_FROM_ABOVE) != 0;
    }
};
}

void AddSC_boss_bethtilac()
{
    using namespace Firelands;
    using namespace Firelands::Bethtilac;
    RegisterFirelandsCreatureAI(boss_bethtilac);
    RegisterFirelandsCreatureAI(npc_bethtilac_filament);
    RegisterFirelandsCreatureAI(npc_bethtilac_spinner);
    RegisterFirelandsCreatureAI(npc_bethtilac_drone);
    RegisterFirelandsCreatureAI(npc_bethtilac_spiderling);
    RegisterFirelandsCreatureAI(npc_bethtilac_broodling);

    RegisterSpellScript(spell_bethtilac_only_web);
    RegisterSpellScript(spell_bethtilac_one_below);
    RegisterSpellScript(spell_bethtilac_widows_kiss);
    RegisterSpellScript(spell_bethtilac_volatile_burst);

    new achievement_death_from_above();
}
