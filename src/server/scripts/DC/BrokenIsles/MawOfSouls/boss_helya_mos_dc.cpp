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
 * Maw of Souls (map 1492): Helya at the bow of the Naglfar.
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/MawofSouls/boss_helya.cpp). LegionCore is GPL-2.0-or-later.
 *
 *   boss_helya_mos_dc                  creature 96759
 *   npc_mos_helya_tentacle             creature 98363, 100354, 100360, 100362, 99801
 *   npc_mos_piercing_tentacle          creature 100188
 *   npc_mos_swirling_pool              creature 102306
 *   spell_mos_taint_of_the_sea         spell 197262
 *   spell_mos_brackwater_barrage       spell 202098
 *
 * The fight: she stands far out in the water and nobody can reach her. Six dead tentacles take a fifth of her health;
 * then she dives and comes up at the bow, and at seventy percent she lets the group go.
 *
 * What a player has to do: kill tentacles, one player always beside each Destructor and later beside her, leave the
 * hatches that boil, on heroic the half of the deck she aims at, and the cone of her Bellow. The script sends bots out
 * of those three; a bot that falls into a hatch is thrown out like everybody else.
 *
 * DC deltas vs LegionCore:
 *   * She shows herself when somebody comes down to the bow, and the fight begins with the first blow at a tentacle or
 *     the first step past the foremost hatches. A wipe hides her again, with all tentacles and pools.
 *   * A group of bots alone finds nobody to attack: when all of them have stood on the bow for a quarter of a minute,
 *     the fight begins by itself.
 *   * The tentacles stand on the rail themselves; in Legion they ride invisible helpers.
 *   * The pools are helpers with the look of Legion's area; the script asks for the distance.
 *   * The ship does not break when she comes up: 3.3.5 has no second state for a ship that is part of the map.
 *   * Submerged she is out of sight; Legion lets her model dive.
 */

#include "Containers.h"
#include "PlayerMovementMgr.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "maw_of_souls_dc.h"
#include <set>
#include <unordered_map>
#include <unordered_set>

namespace MawOfSouls::Helya
{
enum Texts
{
    SAY_INTRO                       = 0,
    SAY_AGGRO                       = 1,
    SAY_TAINT                       = 2,
    SAY_FIRST_TENTACLE              = 3,        // four of them, one for each of the first four
    SAY_COMES_UP                    = 7,
    SAY_WING_BUFFET                 = 8,
    SAY_YIELD                       = 9,
    SAY_DIVES                       = 10,

    // Destructor Tentacle
    EMOTE_RISES                     = 0
};

enum Spells
{
    SPELL_TAINT_OF_THE_SEA          = 197262,
    SPELL_TAINT_OF_THE_SEA_BURST    = 197264,
    SPELL_TAINTED_ESSENCE           = 202470,   // a missile; where it lands 202472 explodes
    SPELL_TAINTED_ESSENCE_BURST     = 202472,
    SPELL_TORRENT                   = 197805,
    SPELL_BRACKWATER_BARRAGE        = 202088,
    SPELL_BRACKWATER_BARRAGE_HIT    = 202098,
    SPELL_HELYA_AT_THE_BOW          = 197734,
    SPELL_WING_BUFFET               = 198520,
    SPELL_TORRENT_AT_THE_BOW        = 198495,
    SPELL_CORRUPTED_BELLOW          = 227233,
    SPELL_CORRUPTED_BELLOW_HIT      = 227234,
    SPELL_TURBULENT_WATERS          = 197858,

    // Tentacles
    SPELL_GRASP_LEFT                = 198180,
    SPELL_GRASP_RIGHT               = 196450,
    SPELL_RAPID_RUPTURE             = 185539,
    SPELL_SMASH                     = 196534,
    SPELL_PIERCING_TENTACLE_LOOK    = 197112,
    SPELL_PIERCING_TENTACLE         = 197117,

    // Swirling Pool
    SPELL_SWIRLING_POOL_LOOK        = 195167,
    SPELL_SWIRLING_WATER            = 195309
};

enum Events
{
    EVENT_CHECK_PLACE               = 1,
    EVENT_TAINT,
    EVENT_TORRENT,
    EVENT_BARRAGE,
    EVENT_DESTRUCTOR,
    EVENT_PIERCING_TENTACLE,
    EVENT_DIVE,
    EVENT_COME_UP,
    EVENT_WING_BUFFET,
    EVENT_TORRENT_AT_THE_BOW,
    EVENT_BELLOW,
    EVENT_BELLOW_OVER,
    EVENT_SPIT
};

enum Phases
{
    PHASE_WAITING,                              // out of sight, or in sight and not yet attacked
    PHASE_TENTACLES,
    PHASE_SUBMERGED,
    PHASE_AT_THE_BOW,
    PHASE_OVER
};

struct TentacleSpot
{
    uint32 entry;
    Position place;
};

// The first three on the left rail, the others on the right one
TentacleSpot const GraspingSpots[] =
{
    { NPC_GRASPING_TENTACLE_3, { 2917.30f, 950.65f, 512.26f, 5.73f } },
    { NPC_GRASPING_TENTACLE_4, { 2921.71f, 959.25f, 513.21f, 5.85f } },
    { NPC_GRASPING_TENTACLE_3, { 2925.54f, 965.84f, 512.26f, 5.65f } },
    { NPC_GRASPING_TENTACLE_1, { 2941.37f, 966.34f, 513.79f, 4.08f } },
    { NPC_GRASPING_TENTACLE_2, { 2945.93f, 958.59f, 513.23f, 3.58f } },
    { NPC_GRASPING_TENTACLE_1, { 2948.58f, 952.28f, 513.47f, 3.41f } }
};

Position const AtTheBow         = { 2933.50f, 961.79f, 512.38f, 4.71f };
Position const DeckCenter       = { 2933.30f, 938.00f, 512.40f };
Position const ThrownTo[]       = { { 2947.05f, 917.00f, 513.00f }, { 2933.61f, 917.00f, 512.50f },
                                    { 2923.04f, 917.00f, 512.50f } };
float const BellowAngles[]      = { 4.26f, 4.71f, 5.16f };

float const HatchFloor          = 510.40f;      // two yards below the deck
float const DeckLowestFloor     = 511.40f;
float const FightLine           = 935.0f;       // y: who passes it starts the fight
uint8 const BotsWait            = 15;           // seconds on the bow until the fight of bots alone begins
float const DeckMiddle          = 2933.30f;     // x
uint8 const TentaclesToKill     = 6;
uint8 const FirstPiercingHatch  = 4;            // hatches 0 to 3 are the Destructors'
uint8 const YieldHealth         = 70;

// The planks of Helya's deck: it narrows to the bow.
inline bool IsOnDeck(float x, float y)
{
    if (y < 915.5f || y > 966.0f)
        return false;

    float const halfWidth = y < 949.0f ? 15.5f : y < 958.0f ? 11.5f : 7.5f;
    return std::fabs(x - DeckMiddle) < halfWidth;
}

inline bool IsAtHatch(float x, float y)
{
    for (Position const& hatch : HatchPos)
        if (hatch.GetExactDist2d(x, y) < 4.0f)
            return true;

    return false;
}

// A place on the planks "distance" yards away, beside every hatch.
inline Position PlaceOnDeck(Position const& from, float distance)
{
    for (uint8 attempt = 0; attempt < 16; ++attempt)
    {
        float const angle = frand(0.0f, float(2 * M_PI));
        float const x = from.GetPositionX() + distance * std::cos(angle);
        float const y = from.GetPositionY() + distance * std::sin(angle);
        if (IsOnDeck(x, y) && !IsAtHatch(x, y))
            return { x, y, 512.60f, angle };
    }

    return BowPos;
}

inline void ThrowOut(Player* player, Position const& hatch)
{
    player->GetMotionMaster()->MoveJump(PlaceOnDeck(hatch, 7.0f), 10.0f, 10.0f);
}

// 96759 - Helya.
struct boss_helya_mos_dc : public BossAI
{
    boss_helya_mos_dc(Creature* creature) : BossAI(creature, DATA_HELYA)
    {
        me->SetCombatMovement(false);
        me->SetDisableGravity(true);
    }

    void InitializeAI() override
    {
        // She gave up before the server was started again.
        if (instance->IsBossDone(DATA_HELYA))
        {
            _phase = PHASE_OVER;
            YieldFight(me);
            me->SetVisible(false);
            me->DespawnOrUnsummon(1s);
            return;
        }

        BossAI::InitializeAI();
        me->SetReactState(REACT_PASSIVE);
    }

    void Reset() override
    {
        if (_phase == PHASE_OVER)
            return;

        _Reset();
        _phase = PHASE_WAITING;
        _isShown = false;
        _hasTentacles = false;
        _secondsOfBots = 0;
        _isBellowing = false;
        _barrageSide = 0.0f;
        _tentaclesKilled = 0;
        _pools.clear();
        _destructors.clear();
        for (uint8 i = 0; i < HatchCount; ++i)
            MoveHatch(i, false);

        me->RemoveAurasDueToSpell(SPELL_HELYA_AT_THE_BOW);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
        me->SetReactState(REACT_PASSIVE);
        me->SetVisible(false);
        ClearPlayers();
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_TENTACLE_PULLED && _phase == PHASE_WAITING && !me->IsInCombat())
            _isPulled = true;
    }

    // Her taint has run out on this player.
    void SetGUID(ObjectGuid const& guid, int32 id) override
    {
        if (id != GUID_TAINT_ENDED || !IsHeroic() || !me->IsInCombat())
            return;

        if (Player* player = ObjectAccessor::GetPlayer(*me, guid))
            me->CastSpell(player->GetPositionX(), player->GetPositionY(), player->GetPositionZ(),
                SPELL_TAINTED_ESSENCE, true);
    }

    void JustEngagedWith(Unit* who) override
    {
        _JustEngagedWith(who);
        SayIfText(me, SAY_AGGRO);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        PullBotsInside(me->GetMap(), DeckCenter, 32.0f, BowPos);
        _phase = PHASE_TENTACLES;

        // Three of the seven hatches at the sides are hers in this fight.
        _piercingHatches.clear();
        for (uint8 i = FirstPiercingHatch; i < HatchCount; ++i)
            _piercingHatches.push_back(i);
        Acore::Containers::RandomResize(_piercingHatches, 3);

        events.ScheduleEvent(EVENT_CHECK_PLACE, 2s);
        events.ScheduleEvent(EVENT_TAINT, 1s);
        events.ScheduleEvent(EVENT_PIERCING_TENTACLE, 8s);
        events.ScheduleEvent(EVENT_DESTRUCTOR, 26s);
        if (IsHeroic())
            events.ScheduleEvent(EVENT_BARRAGE, 15s);
        else
            events.ScheduleEvent(EVENT_TORRENT, 3s);

        for (ObjectGuid const& guid : summons)
            if (Creature* summon = ObjectAccessor::GetCreature(*me, guid))
                if (IsTentacleToKill(summon) && !summon->IsInCombat())
                    DoZoneInCombat(summon);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        if (_phase == PHASE_OVER || _phase == PHASE_WAITING)
            return;

        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        Position const& home = me->GetHomePosition();
        me->NearTeleportTo(home.GetPositionX(), home.GetPositionY(), home.GetPositionZ(), home.GetOrientation());
        BossAI::EnterEvadeMode(why);
    }

    void JustSummoned(Creature* summon) override
    {
        if (IsTentacleToKill(summon))
            BossAI::JustSummoned(summon);
        else
            summons.Summon(summon);
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        if (_phase != PHASE_TENTACLES || !IsTentacleToKill(summon))
            return;

        // Three, three and four percent of her health, twice
        uint32 const loss = me->CountPctFromMaxHealth(_tentaclesKilled % 3 == 2 ? 4 : 3);
        me->SetHealth(me->GetHealth() - loss);
        me->LowerPlayerDamageReq(loss);

        ++_tentaclesKilled;
        if (_tentaclesKilled <= 4)
            SayIfText(me, SAY_FIRST_TENTACLE + _tentaclesKilled - 1);

        auto const destructor = _destructors.find(summon->GetGUID());
        if (destructor != _destructors.end())
        {
            MoveHatch(destructor->second, false);
            _destructors.erase(destructor);
        }

        if (_tentaclesKilled >= TentaclesToKill)
        {
            events.Reset();
            events.ScheduleEvent(EVENT_CHECK_PLACE, 2s);
            events.ScheduleEvent(EVENT_DIVE, 1s);
        }
        else if (summon->GetEntry() != NPC_DESTRUCTOR_TENTACLE)
            scheduler.Schedule(5s, [this](TaskContext /*context*/)
            {
                if (_phase == PHASE_TENTACLES && _tentaclesKilled < TentaclesToKill)
                    SummonGrasping(urand(0, 5));
            });
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType damagetype,
        SpellSchoolMask damageSchoolMask) override
    {
        if (_phase != PHASE_AT_THE_BOW)
        {
            damage = 0;
            return;
        }

        BossAI::DamageTaken(attacker, damage, damagetype, damageSchoolMask);

        if (me->HealthBelowPctDamaged(YieldHealth, damage))
        {
            damage = 0;
            GiveUp();
        }
    }

    void OnSpellCast(SpellInfo const* spellInfo) override
    {
        BossAI::OnSpellCast(spellInfo);
        if (spellInfo->Id == SPELL_BRACKWATER_BARRAGE)
            Bombard();
    }

    // The volley of one barrage hits everybody once at most.
    bool HasStruck(ObjectGuid const& guid)
    {
        return !_struck.insert(guid).second;
    }

    void UpdateAI(uint32 diff) override
    {
        if (_phase == PHASE_OVER)
            return;

        _helpTimer += diff;
        if (_helpTimer >= IN_MILLISECONDS)
        {
            _helpTimer = 0;
            EmptyTheHatches();
            if (_phase == PHASE_WAITING)
                WaitForPlayers();
            else
                HelpBots();
        }

        BossAI::UpdateAI(diff);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_CHECK_PLACE:
                if (!IsAnybodyNear(me->GetMap(), DeckCenter, 50.0f, HatchFloor - 3.0f))
                {
                    EnterEvadeMode(EVADE_REASON_NO_HOSTILES);
                    return;
                }
                events.Repeat(2s);
                break;
            case EVENT_TAINT:
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 200.0f, true))
                {
                    if (roll_chance_i(35))
                        SayIfText(me, SAY_TAINT, target);
                    DoCast(target, SPELL_TAINT_OF_THE_SEA, true);
                }
                events.Repeat(12s);
                break;
            case EVENT_TORRENT:
                DoCastSelf(SPELL_TORRENT);
                events.Repeat(5s);
                break;
            case EVENT_BARRAGE:
                _struck.clear();
                _barrageSide = RAND(-1.0f, 1.0f);
                DoCastSelf(SPELL_BRACKWATER_BARRAGE);
                events.Repeat(22s);
                break;
            case EVENT_DESTRUCTOR:
                SummonDestructor();
                events.Repeat(26s);
                break;
            case EVENT_PIERCING_TENTACLE:
                SummonPiercingTentacle();
                events.Repeat(_phase == PHASE_SUBMERGED ? 2s : 8s);
                break;
            case EVENT_DIVE:
                Dive();
                break;
            case EVENT_COME_UP:
                ComeUp();
                break;
            case EVENT_WING_BUFFET:
                if (!IsAnybodyInReach(me))
                {
                    SayIfText(me, SAY_WING_BUFFET);
                    DoCastSelf(SPELL_WING_BUFFET);
                }
                events.Repeat(2s);
                break;
            case EVENT_TORRENT_AT_THE_BOW:
                DoCastSelf(SPELL_TORRENT_AT_THE_BOW);
                events.Repeat(8s);
                break;
            case EVENT_BELLOW:
                me->SetReactState(REACT_PASSIVE);
                me->AttackStop();
                _bellowAngle = BellowAngles[urand(0, 2)];
                _isBellowing = true;
                me->SetOrientation(_bellowAngle);
                me->SetFacingTo(_bellowAngle);
                DoCastSelf(SPELL_CORRUPTED_BELLOW);
                events.ScheduleEvent(EVENT_BELLOW_OVER, 7500ms);
                events.Repeat(21s);
                break;
            case EVENT_BELLOW_OVER:
                _isBellowing = false;
                me->SetReactState(REACT_AGGRESSIVE);
                break;
            case EVENT_SPIT:
                for (auto const& pool : _pools)
                {
                    Position const place = PlaceOnDeck(HatchPos[pool.first], frand(5.0f, 12.0f));
                    me->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(),
                        SPELL_TURBULENT_WATERS, true);
                }
                events.Repeat(5s);
                break;
            default:
                break;
        }
    }

    static bool IsAnybodyInReach(Creature* creature)
    {
        for (Player* player : LivingPlayers(creature->GetMap()))
            if (creature->IsWithinMeleeRange(player))
                return true;

        return false;
    }

private:
    static bool IsTentacleToKill(Creature const* summon)
    {
        switch (summon->GetEntry())
        {
            case NPC_DESTRUCTOR_TENTACLE:
            case NPC_GRASPING_TENTACLE_1:
            case NPC_GRASPING_TENTACLE_2:
            case NPC_GRASPING_TENTACLE_3:
            case NPC_GRASPING_TENTACLE_4:
                return true;
            default:
                return false;
        }
    }

    // She comes in sight when somebody is on her deck, her first three tentacles a moment later.
    void WaitForPlayers()
    {
        if (!instance->IsBossDone(DATA_SKJAL) || me->IsInEvadeMode())
            return;

        bool isSomebodyThere = false;
        bool areBotsReady = _hasTentacles;
        for (Player* player : LivingPlayers(me->GetMap()))
        {
            bool const isOnBow = GetRegion(player) == REGION_BOW && !player->GetMovementMgr().IsBeingTeleported();
            if (isOnBow)
            {
                isSomebodyThere = true;
                if (_hasTentacles && player->GetPositionY() > FightLine)
                    _isPulled = true;
            }

            if (!isOnBow)
                areBotsReady = false;
        }

        // For a person the bots wait, also for a dead one.
        for (auto const& ref : me->GetMap()->GetPlayers())
            if (Player* player = ref.GetSource())
                if (!IsBot(player) && !player->IsGameMaster())
                    areBotsReady = false;

        _secondsOfBots = areBotsReady ? _secondsOfBots + 1 : 0;
        if (_secondsOfBots >= BotsWait)
            _isPulled = true;

        if (!isSomebodyThere)
            return;

        if (!_isShown)
        {
            _isShown = true;
            _isPulled = false;
            me->SetVisible(true);
            if (!_hasSpoken)
                SayIfText(me, SAY_INTRO);
            _hasSpoken = true;
        }
        else if (!_hasTentacles)
        {
            _hasTentacles = true;
            SummonGrasping(urand(0, 2));
            SummonGrasping(urand(3, 5));
            SummonDestructor();
        }
        else if (_isPulled)
        {
            _isPulled = false;
            _secondsOfBots = 0;
            DoZoneInCombat();
        }
    }

    // On a free spot of the rail, the wished one if it can be.
    void SummonGrasping(uint8 spot)
    {
        for (uint8 i = 0; i < 6; ++i, spot = (spot + 1) % 6)
        {
            bool isFree = true;
            for (ObjectGuid const& guid : summons)
                if (Creature* summon = ObjectAccessor::GetCreature(*me, guid))
                    if (summon->IsAlive() && summon->GetExactDist2d(&GraspingSpots[spot].place) < 3.0f)
                        isFree = false;

            if (!isFree)
                continue;

            me->SummonCreature(GraspingSpots[spot].entry, GraspingSpots[spot].place, TEMPSUMMON_CORPSE_TIMED_DESPAWN,
                4 * IN_MILLISECONDS);
            return;
        }
    }

    void SummonDestructor()
    {
        std::vector<uint8> free;
        for (uint8 i = 0; i < FirstPiercingHatch; ++i)
        {
            bool isFree = true;
            for (auto const& destructor : _destructors)
                if (destructor.second == i)
                    isFree = false;

            if (isFree)
                free.push_back(i);
        }

        if (free.empty())
            return;

        uint8 const hatch = Acore::Containers::SelectRandomContainerElement(free);
        if (Creature* tentacle = SummonAt(hatch, NPC_DESTRUCTOR_TENTACLE, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 3s))
        {
            _destructors[tentacle->GetGUID()] = hatch;
            MoveHatch(hatch, true);
        }
    }

    void SummonPiercingTentacle()
    {
        if (_piercingHatches.empty())
            return;

        uint8 const hatch = Acore::Containers::SelectRandomContainerElement(_piercingHatches);
        MoveHatch(hatch, true);
        SummonAt(hatch, NPC_PIERCING_TENTACLE, TEMPSUMMON_TIMED_DESPAWN, 6s);
        if (_pools.count(hatch))
            return;

        scheduler.Schedule(6s, [this, hatch](TaskContext /*context*/)
        {
            if (!_pools.count(hatch))
                if (Creature* pool = SummonAt(hatch, NPC_SWIRLING_POOL, TEMPSUMMON_MANUAL_DESPAWN, 0s))
                    _pools[hatch] = pool->GetGUID();
        });
    }

    Creature* SummonAt(uint8 hatch, uint32 entry, TempSummonType type, Milliseconds time)
    {
        Position place = HatchPos[hatch];
        place.m_positionZ = HatchFloor;
        return me->SummonCreature(entry, place, type, uint32(time.count()));
    }

    void MoveHatch(uint8 hatch, bool open)
    {
        if (ObjectGuid const guid = instance->GetGuidData(DATA_HATCH + hatch))
            instance->HandleGameObject(guid, open);
    }

    void Dive()
    {
        bool const isFirst = _phase == PHASE_TENTACLES;
        _phase = PHASE_SUBMERGED;
        _isBellowing = false;
        me->InterruptNonMeleeSpells(true);
        SayIfText(me, isFirst ? SAY_COMES_UP : SAY_DIVES);
        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
        me->SetVisible(false);

        if (isFirst)
        {
            for (uint32 entry : { NPC_DESTRUCTOR_TENTACLE, NPC_GRASPING_TENTACLE_1, NPC_GRASPING_TENTACLE_2,
                NPC_GRASPING_TENTACLE_3, NPC_GRASPING_TENTACLE_4 })
                summons.DespawnEntry(entry);
            _destructors.clear();
            for (uint8 i = 0; i < FirstPiercingHatch; ++i)
                MoveHatch(i, false);
        }
        else
            for (uint8 i = FirstPiercingHatch; i < HatchCount; ++i)
                if (std::find(_piercingHatches.begin(), _piercingHatches.end(), i) == _piercingHatches.end())
                {
                    _piercingHatches.push_back(i);          // one hatch more every time she dives
                    break;
                }

        events.Reset();
        events.ScheduleEvent(EVENT_CHECK_PLACE, 2s);
        events.ScheduleEvent(EVENT_PIERCING_TENTACLE, 2s);
        events.ScheduleEvent(EVENT_COME_UP, 15s);
    }

    void ComeUp()
    {
        bool const isFirst = !me->HasAura(SPELL_HELYA_AT_THE_BOW);
        _phase = PHASE_AT_THE_BOW;
        if (isFirst)
        {
            me->NearTeleportTo(AtTheBow.GetPositionX(), AtTheBow.GetPositionY(), AtTheBow.GetPositionZ(),
                AtTheBow.GetOrientation());
            DoCastSelf(SPELL_HELYA_AT_THE_BOW, true);
        }

        for (Player* player : LivingPlayers(me->GetMap()))
            if (player->GetExactDist2d(&AtTheBow) < 25.0f)
                player->GetMotionMaster()->MoveJump(ThrownTo[urand(0, 2)], 30.0f, 10.0f);

        me->SetVisible(true);
        me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
        me->SetReactState(REACT_AGGRESSIVE);
        DoZoneInCombat();

        events.Reset();
        events.ScheduleEvent(EVENT_CHECK_PLACE, 2s);
        events.ScheduleEvent(EVENT_SPIT, 2s);
        events.ScheduleEvent(EVENT_WING_BUFFET, 10s);
        events.ScheduleEvent(EVENT_BELLOW, 15s);
        events.ScheduleEvent(EVENT_TORRENT_AT_THE_BOW, 16s);
        events.ScheduleEvent(EVENT_DIVE, 70s);
    }

    // Brackwater from the bow to the stern over one half of the deck, a second and a half long.
    void Bombard()
    {
        uint32 count = 0;
        for (float y = 962.0f; y > 915.0f; y -= 5.0f)
            for (float offset : { 5.0f, 11.0f })
            {
                float const x = DeckMiddle + offset * _barrageSide;
                if (!IsOnDeck(x, y))
                    continue;

                scheduler.Schedule(Milliseconds(75 * count++), [this, x, y](TaskContext /*context*/)
                {
                    if (_phase == PHASE_TENTACLES)
                        me->CastSpell(x, y, 512.6f, SPELL_BRACKWATER_BARRAGE_HIT, true);
                });
            }

        scheduler.Schedule(2s, [this](TaskContext /*context*/) { _barrageSide = 0.0f; });
    }

    // Who stands in a hatch without a pool gets out by himself only if he can jump that high.
    void EmptyTheHatches()
    {
        for (Player* player : LivingPlayers(me->GetMap()))
        {
            if (GetRegion(player) != REGION_BOW || player->GetPositionZ() > DeckLowestFloor || player->IsFalling())
                continue;

            for (Position const& hatch : HatchPos)
                if (player->GetExactDist2d(&hatch) < 4.0f)
                {
                    ThrowOut(player, hatch);
                    break;
                }
        }
    }

    void HelpBots()
    {
        if (!_isBellowing && _barrageSide == 0.0f)
            return;

        for (Player* player : LivingPlayers(me->GetMap()))
        {
            if (!IsBot(player) || GetRegion(player) != REGION_BOW
                || player->HasUnitState(UNIT_STATE_NOT_MOVE | UNIT_STATE_LOST_CONTROL | UNIT_STATE_CASTING))
                continue;

            if (_isBellowing)
            {
                float const relative = Position::NormalizeOrientation(me->GetAngle(player) - _bellowAngle);
                if (relative > float(M_PI) / 3 && relative < float(M_PI) * 5 / 3)
                    continue;

                // To the side of her that lies on the planks
                float angle = _bellowAngle + (_bellowAngle > 4.8f || (_bellowAngle > 4.5f && relative > float(M_PI))
                    ? -1.15f : 1.15f);
                player->GetMotionMaster()->MovePoint(0, me->GetPositionX() + 9.0f * std::cos(angle),
                    me->GetPositionY() + 9.0f * std::sin(angle), 512.60f);
            }
            else if ((player->GetPositionX() - DeckMiddle) * _barrageSide > -4.0f)
            {
                float const y = std::min(std::max(player->GetPositionY(), 918.0f), 955.0f);
                player->GetMotionMaster()->MovePoint(0, DeckMiddle - 9.0f * _barrageSide, y, 512.60f);
            }
        }
    }

    void ClearPlayers()
    {
        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_TAINT_OF_THE_SEA);
        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_RAPID_RUPTURE);
    }

    void GiveUp()
    {
        _phase = PHASE_OVER;
        SayIfText(me, SAY_YIELD);
        _JustDied();
        ClearPlayers();
        for (uint8 i = 0; i < HatchCount; ++i)
            MoveHatch(i, false);

        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        CreditYield(me);
        for (auto const& ref : me->GetMap()->GetPlayers())
            if (Player* player = ref.GetSource())
                player->KilledMonsterCredit(NPC_HELYA);

        YieldFight(me);
        me->DespawnOrUnsummon(3s);
    }

    std::vector<uint8> _piercingHatches;
    std::unordered_map<uint8, ObjectGuid> _pools;               // hatch, pool
    std::unordered_map<ObjectGuid, uint8> _destructors;         // tentacle, hatch
    std::unordered_set<ObjectGuid> _struck;
    Phases _phase = PHASE_WAITING;
    uint32 _helpTimer = 0;
    float _barrageSide = 0.0f;                                  // -1 or 1 while a barrage is on its way
    float _bellowAngle = 0.0f;
    uint8 _tentaclesKilled = 0;
    uint8 _secondsOfBots = 0;
    bool _isShown = false;
    bool _hasTentacles = false;
    bool _isPulled = false;
    bool _isBellowing = false;
    bool _hasSpoken = false;
};

// 98363, 100354, 100360, 100362 - the tentacles that grasp the rail, 99801 - a Destructor Tentacle in a hatch.
struct npc_mos_helya_tentacle : public ScriptedAI
{
    npc_mos_helya_tentacle(Creature* creature) : ScriptedAI(creature)
    {
        me->SetCombatMovement(false);
        me->SetDisableGravity(true);
        me->SetReactState(REACT_PASSIVE);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        if (me->GetEntry() == NPC_DESTRUCTOR_TENTACLE)
            return;

        bool const isLeft = me->GetPositionX() < DeckMiddle;
        DoCastSelf(isLeft ? SPELL_GRASP_LEFT : SPELL_GRASP_RIGHT, true);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        if (InstanceScript* instance = me->GetInstanceScript())
            if (Creature* helya = instance->GetCreature(DATA_HELYA))
                helya->AI()->DoAction(ACTION_TENTACLE_PULLED);

        if (me->GetEntry() != NPC_DESTRUCTOR_TENTACLE)
            return;

        SayIfText(me, EMOTE_RISES);
        me->SetReactState(REACT_AGGRESSIVE);
        _events.ScheduleEvent(EVENT_RAPID_RUPTURE, 2s);
        _events.ScheduleEvent(EVENT_SMASH, 4s);
    }

    // Helya takes them away when the fight is lost.
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        if (me->GetEntry() != NPC_DESTRUCTOR_TENTACLE || !UpdateVictim())
            return;

        _events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        switch (_events.ExecuteEvent())
        {
            case EVENT_RAPID_RUPTURE:
                if (Unit* victim = me->GetVictim(); victim && me->IsWithinMeleeRange(victim))
                {
                    DoCast(victim, SPELL_RAPID_RUPTURE);
                    _events.Repeat(12s);
                }
                else
                    _events.Repeat(2s);
                break;
            case EVENT_SMASH:
                LookAround();
                _events.Repeat(2s);
                break;
            default:
                break;
        }

        DoMeleeAttackIfReady();
    }

private:
    enum TentacleEvents
    {
        EVENT_RAPID_RUPTURE         = 1,
        EVENT_SMASH
    };

    // It cannot go to anybody: it hits whoever is in reach, and with nobody there it smashes the deck.
    void LookAround()
    {
        if (Unit* victim = me->GetVictim(); victim && me->IsWithinMeleeRange(victim))
            return;

        for (Player* player : LivingPlayers(me->GetMap()))
            if (me->IsWithinMeleeRange(player) && me->IsValidAttackTarget(player))
            {
                me->GetThreatMgr().FixateTarget(player);
                return;
            }

        me->GetThreatMgr().ClearFixate();
        DoCastSelf(SPELL_SMASH);
    }

    EventMap _events;
};

// 100188 - a Piercing Tentacle: breaks through a hatch and throws away who stands on it.
struct npc_mos_piercing_tentacle : public ScriptedAI
{
    npc_mos_piercing_tentacle(Creature* creature) : ScriptedAI(creature)
    {
        me->SetCombatMovement(false);
        me->SetDisableGravity(true);
        me->SetReactState(REACT_PASSIVE);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        _scheduler.Schedule(500ms, [this](TaskContext /*context*/)
        {
            DoCastSelf(SPELL_PIERCING_TENTACLE_LOOK, true);
            DoCastSelf(SPELL_PIERCING_TENTACLE);
        });
        _scheduler.Schedule(500ms, [this](TaskContext context)
        {
            for (Player* player : LivingPlayers(me->GetMap()))
                SendBotOut(player, me->GetPosition(), 8.0f);
            if (context.GetRepeatCounter() < 5)
                context.Repeat(500ms);
        });
        _scheduler.Schedule(4500ms, [this](TaskContext /*context*/)
        {
            me->SetVisible(false);
        });
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
};

// 102306 - a Swirling Pool in an open hatch: who steps in is hurt and thrown out.
struct npc_mos_swirling_pool : public ScriptedAI
{
    npc_mos_swirling_pool(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetDisableGravity(true);
    }

    void IsSummonedBy(WorldObject* summoner) override
    {
        if (summoner)
            _owner = summoner->GetGUID();

        DoCastSelf(SPELL_SWIRLING_POOL_LOOK, true);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        _time += diff;
        _timer += diff;
        if (_timer < TouchInterval)
            return;

        _timer = 0;
        for (Player* player : LivingPlayers(me->GetMap()))
        {
            if (player->GetExactDist2d(me) > TouchRadius || player->GetPositionZ() > 513.0f)
                continue;

            uint32& safeUntil = _safeUntil[player->GetGUID()];
            if (safeUntil > _time)
                continue;

            safeUntil = _time + 5 * IN_MILLISECONDS;
            HurtBySpell(player, SPELL_SWIRLING_WATER, _owner);
            if (player->IsAlive())
                ThrowOut(player, me->GetPosition());
        }
    }

private:
    static constexpr float TouchRadius = 2.7f;
    static constexpr uint32 TouchInterval = 300;

    std::unordered_map<ObjectGuid, uint32> _safeUntil;
    ObjectGuid _owner;
    uint32 _time = 0;
    uint32 _timer = 0;
};

// 197262 - Taint of the Sea: when it ends, by itself or by a healer, it bursts and everybody feels it.
class spell_mos_taint_of_the_sea : public AuraScript
{
    PrepareAuraScript(spell_mos_taint_of_the_sea);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_TAINT_OF_THE_SEA_BURST, SPELL_TAINTED_ESSENCE, SPELL_TAINTED_ESSENCE_BURST });
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        AuraRemoveMode const mode = GetTargetApplication()->GetRemoveMode();
        if (mode != AURA_REMOVE_BY_EXPIRE && mode != AURA_REMOVE_BY_ENEMY_SPELL)
            return;

        Unit* caster = GetCaster();
        Creature* helya = caster ? caster->ToCreature() : nullptr;
        if (!helya || !helya->IsAlive() || !helya->IsInCombat())
            return;

        helya->CastSpell(GetTarget(), SPELL_TAINT_OF_THE_SEA_BURST, true);
        helya->AI()->SetGUID(GetTarget()->GetGUID(), GUID_TAINT_ENDED);
    }

    void Register() override
    {
        OnEffectRemove += AuraEffectRemoveFn(spell_mos_taint_of_the_sea::HandleRemove, EFFECT_0,
            SPELL_AURA_PERIODIC_DAMAGE, AURA_EFFECT_HANDLE_REAL);
    }
};

// 202098 - one shot of the Brackwater Barrage: not on those whom a shot of the same volley has hit already.
class spell_mos_brackwater_barrage : public SpellScript
{
    PrepareSpellScript(spell_mos_brackwater_barrage);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        Creature* caster = GetCaster()->ToCreature();
        if (!caster || caster->GetEntry() != NPC_HELYA)
            return;

        if (boss_helya_mos_dc* helya = dynamic_cast<boss_helya_mos_dc*>(caster->AI()))
            targets.remove_if([helya](WorldObject const* target)
            {
                return target->IsPlayer() && helya->HasStruck(target->GetGUID());
            });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_mos_brackwater_barrage::FilterTargets, EFFECT_0,
            TARGET_UNIT_DEST_AREA_ENEMY);
    }
};
}

void AddSC_boss_helya_mos_dc()
{
    using namespace MawOfSouls;
    using namespace MawOfSouls::Helya;

    RegisterMOSCreatureAI(boss_helya_mos_dc);
    RegisterMOSCreatureAI(npc_mos_helya_tentacle);
    RegisterMOSCreatureAI(npc_mos_piercing_tentacle);
    RegisterMOSCreatureAI(npc_mos_swirling_pool);
    RegisterSpellScript(spell_mos_taint_of_the_sea);
    RegisterSpellScript(spell_mos_brackwater_barrage);
}
