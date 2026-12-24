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
 * The Nighthold - Krosus
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/TheNighthold/boss_krosus.cpp at 9fa16d1ff). LegionCore is
 * GPL-2.0-or-later.
 *
 *   boss_krosus                        creature 101002
 *   npc_krosus_burning_ember           creature 104262
 *
 * He rises out of the sea in front of the Shattered Walkway and never chases anybody. At 100 energy both fists come
 * down on the bridge: somebody has to stand under each of them, or the blow hits the whole raid harder. Every third
 * Slam breaks the foremost of the four sections; whoever stands there falls into the sea, and he wades on to the next
 * one. With the last section the fight is lost. Between the Slams he burns one half of the bridge, left and right by
 * turns, throws an Orb of Destruction that hurts less the further away it bursts, and lobs Burning Pitch: a lump that
 * nobody catches becomes a Burning Ember. The brand on his target grows until another tank takes over.
 *
 * DC deltas vs LegionCore:
 *   * Fists, beam, orb and pitch are worked out by the boss, not by area triggers and scripts of the spells.
 *   * A broken section has no floor on the server but bots stand in the air: the script takes everybody down who stands
 *     there. The instance script catches them in the sea: a player is dead, a bot comes back with half its health.
 *   * The beams come from helpers the script sets beside him; LegionCore's two stay where he stood at the beginning.
 *   * Raids that are mostly bots have 45 instead of 30 seconds from Slam to Slam. One of them near by counts as
 *     standing under a fist or a lump of pitch that no player is at.
 *   * The pitch falls in four to eight lumps instead of one for each player.
 *   * Mythic only and not ported: Accelerate and Burnout of the embers.
 */

#include "the_nighthold_dc.h"
#include "MoveSplineInit.h"

using namespace Nighthold;
using namespace DCNighthold;

namespace
{
enum KrosusSpells
{
    SPELL_SLAM                      = 205862,       // the cast
    SPELL_FIST_RIGHT                = 205880,       // the circle under a fist
    SPELL_FIST_LEFT                 = 205881,
    SPELL_SLAM_FIST                 = 205863,       // hits those who stand under one
    SPELL_SLAM_CAUGHT               = 225362,       // hits the others if somebody stands under both
    SPELL_SLAM_SMASH                = 205875,       // hits everybody if not
    SPELL_SEARING_BRAND             = 206677,
    SPELL_FEL_BEAM                  = 205370,       // the cast
    SPELL_FEL_BEAM_HIT              = 205391,
    SPELL_ORB_OF_DESTRUCTION        = 205344,       // on the target, 5 seconds
    SPELL_ORB_OF_DESTRUCTION_CAST   = 205361,
    SPELL_ORB_OF_DESTRUCTION_HIT    = 205348,
    SPELL_BURNING_PITCH             = 205420,       // the cast
    SPELL_BURNING_PITCH_LUMP_1      = 206307,       // the missiles from his two shoulders
    SPELL_BURNING_PITCH_LUMP_2      = 206281,
    SPELL_BURNING_PITCH_HIT         = 206376,
    SPELL_ISOLATED_RAGE_1           = 208203,
    SPELL_ISOLATED_RAGE_2           = 208194,

    // Burning Ember
    SPELL_FELBLAST                  = 209017,
    SPELL_FELBURST                  = 206351,       // heroic, bursts with 206352
    SPELL_FELBURST_HIT              = 206352
};

enum KrosusTexts
{
    SAY_AGGRO                       = 0,
    SAY_ORB                         = 1,
    SAY_WARN_ORB                    = 2,
    SAY_TAUNT_FIRST                 = 3,            // 3, 4 and 5
    SAY_SLAM                        = 6,
    SAY_WARN_BREAK                  = 7,
    SAY_TAUNT_SECOND                = 8,            // 8, 9 and 10
    SAY_DEATH                       = 11,
    SAY_KILL                        = 15,
    SAY_RISE                        = 26
};

enum KrosusEvents
{
    EVENT_SLAM                      = 1,
    EVENT_FEL_BEAM,
    EVENT_ORB,
    EVENT_PITCH,
    EVENT_BRAND,
    EVENT_CHECK_REACH,
    EVENT_TAUNT,

    EVENT_FELBLAST
};

// One of the four parts of the bridge. All numbers are yards along it from where he rises.
struct Section
{
    float Stand;                // where he stands while it is the foremost one
    float Edge;                 // where it begins
    float Floor;                // from here on it is whole over all its width
    float Fists;                // where his fists come down
};

Section const Sections[] =
{
    {  0.0f,   0.0f,  27.0f,  21.4f },
    { 31.2f,  47.0f,  58.0f,  51.8f },
    { 60.4f,  76.0f,  83.0f,  82.2f },
    { 89.5f, 103.0f, 106.0f, 112.6f }
};

uint8 const SectionCount            = std::size(Sections);
uint8 const SlamsPerSection         = 3;

// The bridge runs straight from the sea to the land.
Position const BridgeStart          = { -123.65f, 2778.91f, 3.17f };
float const BridgeAngle             = float(M_PI) / 6.0f;
float const BridgeEnd               = 118.0f;
float const BridgeHalfWidth         = 12.0f;        // of what can be used everywhere
float const SeaLevel                = -6.0f;        // so deep that the instance script finds who has fallen

float const ArenaRadius             = 90.0f;
float const FistSide                = 6.7f;         // yards to the left and right of the middle
float const FistRadius              = 4.0f;
float const BeamSide                = 10.2f;
float const BeamHalfWidth           = 11.0f;
float const BeamStart               = 12.5f;        // yards in front of him
float const PitchRadius             = 3.0f;
float const PitchSpeed              = 40.0f;
float const HelperReach             = 12.0f;        // how far a bot runs to catch a blow

// Seconds between two casts, on normal and on heroic. A raid that takes longer gets the last number again.
struct Rhythm
{
    std::vector<uint8> Normal;
    std::vector<uint8> Heroic;
};

Rhythm const BeamRhythm =
{
    { 5, 15, 30, 30, 23, 27, 30, 44, 14, 16, 14, 16, 22, 60 },
    { 7, 29, 30, 42, 16, 16, 14, 16, 27, 54, 26, 5, 5, 16, 5, 12, 12, 5, 13 }
};
Rhythm const OrbRhythm = { { 70, 40, 60, 25, 60, 37, 15, 15, 30 }, { 19, 60, 23, 62, 27, 25, 15, 15, 14, 30, 55 } };
Rhythm const PitchRhythm = { { 38, 102, 85, 90 }, { 49, 85, 90, 94 } };

// The place on the bridge so many yards along it and to the left of its middle.
Position OnBridge(float depth, float side = 0.0f)
{
    float const x = std::cos(BridgeAngle);
    float const y = std::sin(BridgeAngle);
    return Position(BridgeStart.GetPositionX() + depth * x - side * y,
        BridgeStart.GetPositionY() + depth * y + side * x, BridgeStart.GetPositionZ(), BridgeAngle);
}

float DepthOf(Position const& place)
{
    return (place.GetPositionX() - BridgeStart.GetPositionX()) * std::cos(BridgeAngle)
        + (place.GetPositionY() - BridgeStart.GetPositionY()) * std::sin(BridgeAngle);
}

float SideOf(Position const& place)
{
    return (place.GetPositionY() - BridgeStart.GetPositionY()) * std::cos(BridgeAngle)
        - (place.GetPositionX() - BridgeStart.GetPositionX()) * std::sin(BridgeAngle);
}
}

// 101002 - Krosus
struct boss_krosus : public NightholdBossAI
{
    boss_krosus(Creature* creature) : NightholdBossAI(creature, DATA_KROSUS, OnBridge(70.0f), ArenaRadius)
    {
        me->SetCombatMovement(false);
        me->SetUnitFlag2(UNIT_FLAG2_CANNOT_TURN);
    }

    void Reset() override
    {
        NightholdBossAI::Reset();
        _pitch.clear();
        _broken = 0;
        _slams = 0;
        _beams = 0;
        _orbs = 0;
        _pitches = 0;
        _rages = 0;
        _isBeamLeft = urand(0, 1) != 0;
        me->SetReactState(REACT_AGGRESSIVE);
        SetEnergy(me, 0);
        for (uint8 section = 0; section < SectionCount; ++section)
            SetSection(section, GO_DESTRUCTIBLE_INTACT);
    }

    // The three warlocks are dead: he rises, and the raid has a moment before he looks for a fight.
    void DoAction(int32 action) override
    {
        if (action != ACTION_START || me->IsInCombat())
            return;

        DCPandaria::SayIfText(me, SAY_RISE);
        me->SetReactState(REACT_DEFENSIVE);
        me->m_Events.AddEventAtOffset([this]() { me->SetReactState(REACT_AGGRESSIVE); }, 15s);
    }

    void JustEngagedWith(Unit* who) override
    {
        NightholdBossAI::JustEngagedWith(who);
        if (!IsFighting())
            return;

        DCPandaria::SayIfText(me, SAY_AGGRO);
        me->SetReactState(REACT_AGGRESSIVE);
        _slamTime = Milliseconds(GetTimeLimit(me->GetMap(), 30 * IN_MILLISECONDS));
        events.ScheduleEvent(EVENT_SLAM, _slamTime);
        events.ScheduleEvent(EVENT_BRAND, 2s);
        events.ScheduleEvent(EVENT_CHECK_REACH, 8s);
        events.ScheduleEvent(EVENT_TAUNT, 30s);
        events.ScheduleEvent(EVENT_FEL_BEAM, NextOf(BeamRhythm, _beams));
        events.ScheduleEvent(EVENT_ORB, NextOf(OrbRhythm, _orbs));
        events.ScheduleEvent(EVENT_PITCH, NextOf(PitchRhythm, _pitches));
        scheduler.Schedule(1s, [this](TaskContext context)
        {
            EverySecond();
            context.Repeat(1s);
        });
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        // The way back over the broken bridge is none.
        Position const& home = me->GetHomePosition();
        me->NearTeleportTo(home.GetPositionX(), home.GetPositionY(), home.GetPositionZ(), home.GetOrientation());
        NightholdBossAI::EnterEvadeMode(why);
        // The core lets the way home end at the surface of the sea, almost five yards too deep.
        me->NearTeleportTo(home.GetPositionX(), home.GetPositionY(), home.GetPositionZ(), home.GetOrientation());
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer() && roll_chance_i(30))
            DCPandaria::SayIfText(me, SAY_KILL);
    }

    // His loot lies in the chest at the end of the bridge.
    void JustDied(Unit* killer) override
    {
        DCPandaria::SayIfText(me, SAY_DEATH);
        NightholdBossAI::JustDied(killer);
        me->DespawnOrUnsummon(8s);
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        NightholdBossAI::OnSpellCast(spell);
        if (spell->Id == SpellFor(me, SPELL_SLAM))
            Slam();
        else if (spell->Id == SpellFor(me, SPELL_FEL_BEAM))
            Burn();
        else if (spell->Id == SpellFor(me, SPELL_BURNING_PITCH))
            ThrowPitch();
    }

    void UpdateAI(uint32 diff) override
    {
        // He looks along the bridge all the time. Some casts take the state away when they end.
        me->AddUnitState(UNIT_STATE_ROTATING);
        if (!RunFight(diff) || me->isMoving())
            return;

        RunEvents();
        if (!me->HasUnitState(UNIT_STATE_CASTING))
            DoMeleeAttackIfReady();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_SLAM:
                events.Repeat(_slamTime);
                PlaceMark(me, FistPlace(-1.0f), WarnTime(3200ms), SPELL_FIST_RIGHT);
                PlaceMark(me, FistPlace(1.0f), WarnTime(3200ms), SPELL_FIST_LEFT);
                DCPandaria::SayIfText(me, IsBreaking() ? SAY_WARN_BREAK : SAY_SLAM);
                DoCastSelf(SPELL_SLAM);
                break;
            case EVENT_FEL_BEAM:
                events.Repeat(NextOf(BeamRhythm, _beams));
                WarnOfBeam();
                DoCastSelf(SPELL_FEL_BEAM);
                break;
            case EVENT_ORB:
                events.Repeat(NextOf(OrbRhythm, _orbs));
                ThrowOrb();
                break;
            case EVENT_PITCH:
                events.Repeat(NextOf(PitchRhythm, _pitches));
                AimPitch();
                DoCastSelf(SPELL_BURNING_PITCH);
                break;
            case EVENT_BRAND:
                events.Repeat(4s);
                BrandVictim();
                break;
            case EVENT_CHECK_REACH:
                events.Repeat(CheckReach() ? 2000ms : 800ms);
                break;
            case EVENT_TAUNT:
                events.Repeat(15s, 60s);
                DCPandaria::SayIfText(me, (urand(0, 1) ? SAY_TAUNT_FIRST : SAY_TAUNT_SECOND) + urand(0, 2));
                break;
            default:
                break;
        }
    }

protected:
    void CleanUp() override
    {
        for (uint32 aura : { SPELL_SEARING_BRAND, SPELL_ORB_OF_DESTRUCTION })
            RemoveAuraFromPlayers(me, aura);
    }

private:
    Section const& Foremost() const { return Sections[std::min<uint8>(_broken, SectionCount - 1)]; }

    // Where he stands now.
    Position Stand() const
    {
        Position place = OnBridge(Foremost().Stand);
        place.m_positionZ = me->GetHomePosition().GetPositionZ();
        return place;
    }

    // His casts take a second longer on normal.
    Milliseconds WarnTime(Milliseconds onHeroic) const { return IsHeroic() ? onHeroic : onHeroic + 1s; }

    Seconds NextOf(Rhythm const& rhythm, uint8& count) const
    {
        std::vector<uint8> const& times = IsHeroic() ? rhythm.Heroic : rhythm.Normal;
        std::size_t const number = std::min<std::size_t>(count, times.size() - 1);
        ++count;
        return Seconds(times[number]);
    }

    void EverySecond()
    {
        int64 const left = events.GetTimeUntilEvent(EVENT_SLAM).count();
        SetEnergy(me, int32(100 - 100 * std::max<int64>(left, 0) / _slamTime.count()));

        if (me->GetExactDist2d(Stand()) > 2.0f && !me->isMoving() && !me->HasUnitState(UNIT_STATE_CASTING))
            MoveToStand();

        KeepOffTheGap();
    }

    // Straight through the air. MovePoint searches a path in any case: along what is no more, or down into the sea.
    void MoveToStand()
    {
        Position const stand = Stand();
        Movement::MoveSplineInit init(me);
        init.MoveTo(stand.GetPositionX(), stand.GetPositionY(), stand.GetPositionZ(), false);
        init.SetFacing(BridgeAngle);
        init.SetWalk(false);
        init.Launch();
    }

    // The picture of a blow whose victims the script picks: a helper hits itself with it, for nothing.
    void ShowBlow(Creature* helper, uint32 spellId)
    {
        int32 const nothing = 0;
        if (helper)
            helper->CastCustomSpell(helper, SpellFor(me, spellId), &nothing, nullptr, nullptr, true);
    }

    // A bot near the place who can be spared: neither the tank nor one who has caught something already.
    Player* FindHelper(Position const& place, std::vector<Player*> const& busy) const
    {
        if (!IsMostlyBots(me->GetMap()))
            return nullptr;

        Player* helper = nullptr;
        for (Player* player : GetFighters(me->GetMap(), place, HelperReach))
            if (IsBot(player) && player != me->GetVictim()
                && std::find(busy.begin(), busy.end(), player) == busy.end()
                && (!helper || player->GetExactDist2d(place) < helper->GetExactDist2d(place)))
                helper = player;

        return helper;
    }

    // ---- the bridge ------------------------------------------------------------------------------------------------
    void SetSection(uint8 section, GameObjectDestructibleState state)
    {
        GameObject* bridge = FindObject(instance, DATA_WALKWAY_1 + section);
        if (!bridge || !bridge->IsDestructibleBuilding() || bridge->GetDestructibleState() == state)
            return;

        // Without a model of the cracked section the core takes the floor away one blow too early.
        if (state == GO_DESTRUCTIBLE_DAMAGED)
        {
            DestructibleModelDataEntry const* models =
                sDestructibleModelDataStore.LookupEntry(bridge->GetGOInfo()->building.destructibleData);
            if (!models || !sGameObjectDisplayInfoStore.LookupEntry(models->DamagedDisplayId))
                return;
        }

        bridge->SetDestructibleState(state);
    }

    bool IsBreaking() const { return _slams % SlamsPerSection == SlamsPerSection - 1; }

    void BreakSection()
    {
        SetSection(_broken, GO_DESTRUCTIBLE_DESTROYED);
        events.RescheduleEvent(EVENT_CHECK_REACH, 10s);
        // A player's own client lets him fall. Who still stands there a second later is taken down.
        scheduler.Schedule(1s, [this](TaskContext /*context*/)
        {
            ++_broken;
            if (_broken >= SectionCount)
            {
                for (Player* player : Fighters())
                    Unit::Kill(me, player);
                return;
            }

            for (Player* player : Fighters())
                if (IsOverSea(player))
                    DropIntoSea(player);
            ForEachSummon(NPC_BURNING_EMBER, [this](Creature* ember)
            {
                if (IsOverSea(ember))
                    ember->DespawnOrUnsummon();
            });
        });
    }

    // Players have a few yards more: nobody but their client knows how the edge is broken.
    bool IsOverSea(Unit const* unit) const
    {
        float const edge = Foremost().Edge - (unit->IsPlayer() && !IsBot(unit) ? 5.0f : 0.0f);
        return _broken && DepthOf(unit->GetPosition()) < edge && unit->GetPositionZ() > SeaLevel + 4.0f;
    }

    void DropIntoSea(Player* player)
    {
        player->NearTeleportTo(player->GetPositionX(), player->GetPositionY(), SeaLevel, player->GetOrientation());
    }

    // Nothing holds a bot back from walking on through the air.
    void KeepOffTheGap()
    {
        for (Player* player : Fighters())
        {
            if (!IsOverSea(player) || player->IsBeingTeleported())
                continue;

            if (IsBot(player))
                BringTo(player, OnBridge(Foremost().Edge + 5.0f, std::clamp(SideOf(player->GetPosition()),
                    -BridgeHalfWidth, BridgeHalfWidth)), 1.0f);
            else
                DropIntoSea(player);
        }
    }

    // ---- his attacks -----------------------------------------------------------------------------------------------
    Position FistPlace(float side) const { return OnBridge(Foremost().Fists, side * FistSide); }

    void Slam()
    {
        std::vector<Player*> under;
        bool isCaught = true;
        for (float side : { -1.0f, 1.0f })
        {
            std::vector<Player*> here = GetFighters(me->GetMap(), FistPlace(side), FistRadius);
            if (here.empty())
                if (Player* helper = FindHelper(FistPlace(side), under))
                    here.push_back(helper);

            isCaught = isCaught && !here.empty();
            under.insert(under.end(), here.begin(), here.end());
        }

        for (Player* player : Fighters())
        {
            bool const isUnder = std::find(under.begin(), under.end(), player) != under.end();
            if (!isCaught)
                Strike(me, player, SPELL_SLAM_SMASH, 30);
            else if (isUnder)
                Strike(me, player, SPELL_SLAM_FIST, 35);
            else
                Strike(me, player, SPELL_SLAM_CAUGHT, 20);
        }

        bool const isBreaking = IsBreaking();
        ++_slams;
        if (isBreaking)
            BreakSection();
        else if (IsBreaking())
            SetSection(_broken, GO_DESTRUCTIBLE_DAMAGED);
    }

    float NextBeamSide() const { return _isBeamLeft ? 1.0f : -1.0f; }

    // The half that is going to burn grows dark.
    void WarnOfBeam()
    {
        for (float depth = Foremost().Floor; depth < BridgeEnd; depth += 14.0f)
            PlaceMark(me, OnBridge(depth, NextBeamSide() * BeamSide), WarnTime(3500ms), VISUAL_DARK_ZONE);
    }

    void Burn()
    {
        float const side = NextBeamSide() * BeamSide;
        _isBeamLeft = !_isBeamLeft;
        Position place = OnBridge(Foremost().Stand + BeamStart, side);
        place.m_positionZ += 1.5f;
        if (Creature* beam = me->SummonCreature(NPC_KROSUS_BEAM, place, TEMPSUMMON_TIMED_DESPAWN,
            5 * IN_MILLISECONDS))
        {
            MakeProp(beam);
            ShowBlow(beam, SPELL_FEL_BEAM_HIT);
        }

        for (Player* player : Fighters())
            if (std::abs(SideOf(player->GetPosition()) - side) <= BeamHalfWidth)
                Strike(me, player, SPELL_FEL_BEAM_HIT, 25);
    }

    void ThrowOrb()
    {
        Player* target = PickFarFighter(me, _center, _radius);
        if (!target)
            return;

        DCPandaria::SayIfText(me, SAY_ORB);
        DCPandaria::SayIfText(me, SAY_WARN_ORB, target);
        me->CastSpell(target, SPELL_ORB_OF_DESTRUCTION, true);
        DoCast(target, SPELL_ORB_OF_DESTRUCTION_CAST);
        scheduler.Schedule(5s, [this, guid = target->GetGUID()](TaskContext /*context*/)
        {
            Player* marked = ObjectAccessor::GetPlayer(*me, guid);
            if (!marked || !marked->IsWithinDist2d(&_center, _radius))
                return;

            Position const place = marked->GetPosition();
            ShowBlow(PlaceMark(me, place, 3s, 0), SPELL_ORB_OF_DESTRUCTION_HIT);
            // One and a half percent less for every yard.
            for (Player* player : Fighters())
                Strike(me, player, SPELL_ORB_OF_DESTRUCTION_HIT, 25,
                    std::max(1.0f - 0.015f * player->GetExactDist2d(place), 0.01f));
        });
    }

    float PitchFlight(Position const& place) const { return me->GetExactDist(place) / PitchSpeed; }

    void AimPitch()
    {
        _pitch.clear();
        for (std::size_t lump = 0; lump < OnePer(me->GetMap(), 3, 4, 8); ++lump)
        {
            Position const place = OnBridge(frand(Foremost().Floor, BridgeEnd),
                frand(-BridgeHalfWidth, BridgeHalfWidth));
            _pitch.push_back(place);
            PlaceMark(me, place, WarnTime(Milliseconds(uint32((3.2f + PitchFlight(place)) * IN_MILLISECONDS))),
                VISUAL_DARK_ZONE);
        }
    }

    void ThrowPitch()
    {
        // Those who have caught one of these lumps already
        std::shared_ptr<GuidSet> busy = std::make_shared<GuidSet>();
        for (Position const& place : _pitch)
        {
            me->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(),
                urand(0, 1) ? SPELL_BURNING_PITCH_LUMP_1 : SPELL_BURNING_PITCH_LUMP_2, true);
            scheduler.Schedule(Milliseconds(uint32(PitchFlight(place) * IN_MILLISECONDS)),
                [this, place, busy](TaskContext /*context*/) { LandPitch(place, *busy); });
        }
        _pitch.clear();
    }

    void LandPitch(Position const& place, GuidSet& busy)
    {
        std::vector<Player*> here = GetFighters(me->GetMap(), place, PitchRadius);
        if (here.empty())
        {
            std::vector<Player*> catchers;
            for (ObjectGuid const& guid : busy)
                if (Player* player = ObjectAccessor::GetPlayer(*me, guid))
                    catchers.push_back(player);
            if (Player* helper = FindHelper(place, catchers))
                here.push_back(helper);
        }

        for (Player* player : here)
        {
            busy.insert(player->GetGUID());
            me->CastSpell(player, SPELL_BURNING_PITCH_HIT, true);
        }

        if (here.empty() && DepthOf(place) > Foremost().Edge)
            if (Creature* ember = me->SummonCreature(NPC_BURNING_EMBER, place, TEMPSUMMON_CORPSE_TIMED_DESPAWN,
                3 * IN_MILLISECONDS))
                DoZoneInCombat(ember, 150.0f);
    }

    void BrandVictim()
    {
        Unit* victim = me->GetVictim();
        if (!victim || !me->IsWithinMeleeRange(victim))
            return;

        me->CastSpell(victim, SPELL_SEARING_BRAND, true);
        // Without a second tank there is an end to it.
        if (IsBot(victim))
            if (Aura* brand = GetAuraFor(victim, SPELL_SEARING_BRAND))
                if (brand->GetStackAmount() > 4)
                    brand->SetStackAmount(4);
        RelieveTank(me, SPELL_SEARING_BRAND, 3, 60.0f);
    }

    // True if somebody stands before him. If not, he pounds the bridge with one fist after the other.
    bool CheckReach()
    {
        Unit* victim = me->GetVictim();
        if ((victim && me->IsWithinMeleeRange(victim)) || TurnToSomebodyInReach(me, me->GetPosition(), ArenaRadius))
            return true;

        DoCastSelf(++_rages % 2 ? SPELL_ISOLATED_RAGE_1 : SPELL_ISOLATED_RAGE_2, true);
        return false;
    }

    std::vector<Position> _pitch;
    Milliseconds _slamTime = 30s;
    uint8 _broken = 0;          // sections that are gone
    uint8 _slams = 0;
    uint8 _beams = 0;
    uint8 _orbs = 0;
    uint8 _pitches = 0;
    uint8 _rages = 0;
    bool _isBeamLeft = false;
};

// 104262 - Burning Ember
struct npc_krosus_burning_ember : public NightholdAddAI
{
    npc_krosus_burning_ember(Creature* creature) : NightholdAddAI(creature)
    {
        me->SetCombatMovement(false);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_FELBLAST, 2s);
    }

    void ExecuteEvent(uint32 /*eventId*/) override
    {
        for (Player* player : PickVictims(me, 150.0f, 1))
            DoCast(player, IsHeroic() ? SPELL_FELBURST : SPELL_FELBLAST);
        events.Repeat(4s);
    }
};

void AddSC_dc_boss_krosus()
{
    RegisterNightholdCreatureAI(boss_krosus);
    RegisterNightholdCreatureAI(npc_krosus_burning_ember);
}
