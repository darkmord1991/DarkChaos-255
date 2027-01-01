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

// Ported from CataTC 4.3.4 (Kalimdor/Firelands/boss_ragnaros_firelands.cpp). Timers: BigWigs_Cataclysm /
// DBM-Cataclysm, where they differ from CataTC's.
// AC deltas:
//   * No anim kits: emotes that his model has (emerge, talk, stomp). The Sons of Flame have none.
//   * He does not walk before phase four, so he may not evade because there is no way to somebody.
//   * No encounter credit for a spell cast: in normal mode, where he does not die, the kill credit of 52409 is given.
//   * The Lava Scions and the archdruids are summoned by positions in here, no summon groups or waypoints.
//   * The Dreadflame controller knows itself which places burn, and who stands in the fire. The ground effect
//     (100692) has the radius 0 in the client data and is for the eye only.
//   * A smash does not fall into World in Flames (CataTC asked for it, but cast it all the same).
//   * Only the end of its time makes a Molten Seed blow up, not the end of the fight.
//   * Aggro Demon Creator (100142) does nothing here: the script gives the threat of the elemental to its summoner.
//   * He goes berserk after 18 minutes, CataTC has no limit.
//   * Bots neither click nor run to a place on the floor. What nobody takes out of a Cloudburst goes to bots, and a
//     bot with the water puts out one flame a second. In a raid of bots alone the roots of Hamuul come to
//     Ragnaros, and everybody has been in the Breadth of Frost once. With a person in the raid the roots and the
//     frost are his job.
//   * Left out: the Heart of Ragnaros (101253, legendary staff) and the reputation (101620, no such faction here).

#include "CellImpl.h"
#include "Containers.h"
#include "DynamicObject.h"
#include "GameObject.h"
#include "GridNotifiers.h"
#include "GridNotifiersImpl.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "MoveSpline.h"
#include "ObjectAccessor.h"
#include "PassiveAI.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "TemporarySummon.h"
#include "firelands.h"
#include <algorithm>
#include <array>
#include <bitset>
#include <cmath>
#include <optional>

namespace Firelands::Ragnaros
{
// Numbers to calibrate
int32 constexpr FirstIntermissionBelow      = 70;       // percent of his health
int32 constexpr SecondIntermissionBelow     = 40;
int32 constexpr LastPhaseBelow              = 10;       // normal: he gives up; heroic: the archdruids come
uint32 constexpr SonsOfFlame                = 8;
float constexpr SonsAwayFromBlow            = 30.0f;
float constexpr SonReachesSulfuras          = 4.4f;
float constexpr SonsStandWithin             = 150.0f;   // of each other
Milliseconds constexpr SonsWait             = 2500ms;
Milliseconds constexpr SonsWaitForBots      = 8s;       // in a raid of bots alone: none of them stuns or roots a son
Milliseconds constexpr SonsGapForBots       = 2500ms;   // there they set off one after the other, two at once kill
float constexpr FlameRadius                 = 2.5f;     // Dreadflame, around the middle of its cell
float constexpr WaterRadius                 = 3.5f;     // what somebody with Deluge puts out in passing
float constexpr BotWaterRange               = 40.0f;    // so far a bot with Deluge would run
Milliseconds constexpr WaterLeftForBots     = 10s;      // people have the first choice
Milliseconds constexpr BerserkAfter         = 18min;

enum Texts
{
    // Ragnaros
    SAY_EMERGE                          = 0,
    SAY_AGGRO                           = 1,
    SAY_WRATH_OF_RAGNAROS               = 2,
    SAY_ANNOUNCE_MAGMA_TRAP             = 3,
    SAY_ANNOUNCE_SULFURAS_SMASH         = 4,
    SAY_ANNOUNCE_SPLITTING_BLOW         = 5,
    SAY_SPLITTING_BLOW                  = 6,
    SAY_INVOKE_SONS_OF_FLAME            = 7,
    SAY_PICK_UP_SULFURAS                = 8,
    SAY_ANNOUNCE_WORLD_IN_FLAMES        = 9,
    SAY_ANNOUNCE_ENGULFING_FLAMES       = 10,
    SAY_ANNOUNCE_EMERGE                 = 11,
    SAY_DEFEATED                        = 12,       // normal only
    SAY_SUBMERGE_HEROIC                 = 13,
    SAY_EMERGE_HEROIC                   = 14,
    SAY_BREAK_FREE                      = 15,
    SAY_ANNOUNCE_EMPOWER_SULFURAS       = 16,
    SAY_ANNOUNCE_DREADFLAME             = 17,
    SAY_SLAY                            = 18,
    SAY_DEATH                           = 19,

    // Lava Scion
    SAY_ANNOUNCE_BLAZING_HEAT           = 0,

    // Cenarius
    SAY_PREPARE_TO_DRAW_RAGNAROS_OUT    = 0,

    // Malfurion Stormrage
    SAY_RAGNAROS_BOUND                  = 0,

    // Archdruids
    SAY_OUTRO_1                         = 1,
    SAY_OUTRO_2                         = 2,
    SAY_OUTRO_3                         = 3
};

// With four modes the first id of the group: the core takes the right one, see GetDifficultySpell
enum Spells
{
    // Ragnaros
    SPELL_BASE_VISUAL                   = 98860,
    SPELL_BURNING_WOUND                 = 99401,
    SPELL_WRATH_OF_RAGNAROS             = 98259,
    SPELL_HAND_OF_RAGNAROS              = 98237,
    SPELL_MAGMA_TRAP                    = 98159,
    SPELL_MAGMA_BLAST                   = 98313,
    SPELL_SULFURAS_SMASH_TARGET         = 98703,
    SPELL_SULFURAS_SMASH_SUMMON         = 98706,
    SPELL_SULFURAS_SMASH                = 98710,
    SPELL_SPLITTING_BLOW                = 98951,
    SPELL_SUBMERGE                      = 100051,
    SPELL_SUBMERGE_AURA                 = 98982,
    SPELL_MOLTEN_SEED                   = 98333,
    SPELL_ENGULFING_FLAMES              = 99171,
    SPELL_ENGULFING_FLAMES_NEAR_VISUAL  = 99216,
    SPELL_ENGULFING_FLAMES_NEAR         = 99172,
    SPELL_ENGULFING_FLAMES_MIDDLE_VISUAL = 99217,
    SPELL_ENGULFING_FLAMES_MIDDLE       = 99235,
    SPELL_ENGULFING_FLAMES_FAR_VISUAL   = 99218,
    SPELL_ENGULFING_FLAMES_FAR          = 99236,
    SPELL_WORLD_IN_FLAMES               = 100171,
    SPELL_LIVING_METEOR                 = 99267,
    SPELL_ACHIEVEMENT_CHECK             = 101091,
    SPELL_RAGNAROS_KILL_CREDIT          = 102237,   // server side in Cata, for the criteria only
    SPELL_DEATH                         = 99430,
    SPELL_BURNING_BLAST                 = 99400,
    SPELL_LEGS_SUBMERGE                 = 100312,
    SPELL_LEGS_HEAL                     = 100346,
    SPELL_TRANSFORM                     = 100420,
    SPELL_SUPERHEATED                   = 100593,
    SPELL_SUPERHEATED_DAMAGE            = 100594,
    SPELL_DREADFLAME_SUMMON_CONTROLLER  = 100679,
    SPELL_DREADFLAME_PERIODIC           = 100691,
    SPELL_DREADFLAME_MISSILE            = 100675,
    SPELL_BREADTH_OF_FROST_TRIGGER      = 100472,
    SPELL_ENTRAPPING_ROOTS              = 100645,
    SPELL_EMPOWER_SULFURAS              = 100604,
    SPELL_EMPOWER_SULFURAS_PERIODIC     = 100605,
    SPELL_EMPOWER_SULFURAS_MISSILE      = 100606,

    // Magma Trap
    SPELL_MAGMA_TRAP_VISUAL             = 98179,
    SPELL_MAGMA_TRAP_PERIODIC           = 98172,
    SPELL_MAGMA_TRAP_ERUPTION           = 98175,

    // Sulfuras Smash
    SPELL_LAVA_WAVE_N                   = 98874,
    SPELL_LAVA_WAVE_E                   = 98875,
    SPELL_LAVA_WAVE_W                   = 98876,
    SPELL_LAVA_POOL                     = 98712,
    SPELL_LAVA_WAVE                     = 98873,
    SPELL_SCORCHED_GROUND               = 100119,

    // Splitting Blow and the Sons of Flame
    SPELL_SUMMON_SULFURAS               = 99056,
    SPELL_INVOKE_SONS_AOE               = 99054,
    SPELL_INVOKE_SONS                   = 99050,
    SPELL_SULFURAS                      = 100456,
    SPELL_HIT_ME                        = 100446,
    SPELL_INVIS_PRE_VISUAL_SON          = 98983,
    SPELL_BURNING_SPEED                 = 98473,
    SPELL_BURNING_SPEED_AURA            = 99414,
    SPELL_SUPERNOVA                     = 99112,

    // Molten Elemental
    SPELL_INVIS_PRE_VISUAL_SEED         = 100153,
    SPELL_MOLTEN_SEED_AOE               = 98497,
    SPELL_MOLTEN_SEED_VISUAL            = 98520,
    SPELL_MOLTEN_POWER                  = 100158,
    SPELL_MOLTEN_INFERNO                = 98518,
    SPELL_NO_CRITICAL_STRIKES           = 64481,

    // Lava Scion and Blazing Heat
    SPELL_BLAZING_HEAT                  = 100459,
    SPELL_BLAZING_HEAT_PLAYER           = 100460,
    SPELL_BLAZING_HEAT_SUMMON           = 99129,
    SPELL_BLAZING_HEAT_AURA             = 99128,

    // Living Meteor
    SPELL_LIVING_METEOR_REDUCTION       = 100904,
    SPELL_LIVING_METEOR_SEARCHER        = 99269,
    SPELL_LIVING_METEOR_SPEED_STACKER   = 100278,
    SPELL_LIVING_METEOR_SPEED           = 100277,
    SPELL_LIVING_METEOR_TRIGGERED       = 100910,
    SPELL_COMBUSTIBLE                   = 99296,
    SPELL_COMBUSTION                    = 99303,
    SPELL_FIXATE                        = 99849,
    SPELL_METEOR_IMPACT                 = 99287,

    // Archdruids
    SPELL_TRANSFORM_HAMUUL              = 100311,
    SPELL_TRANSFORM_MALFURION           = 100310,
    SPELL_DRAW_OUT_FIRELORD_HAMUUL      = 100344,
    SPELL_DRAW_OUT_FIRELORD_MALFURION   = 100342,
    SPELL_DRAW_OUT_FIRELORD_CENARIUS    = 100345,
    SPELL_ENTRAPPING_ROOTS_CAST         = 100646,
    SPELL_CLOUDBURST                    = 100751,
    SPELL_CLOUDBURST_VISUAL             = 100758,
    SPELL_DELUGE                        = 100713,
    SPELL_BREADTH_OF_FROST_CAST         = 100479,
    SPELL_BREADTH_OF_FROST_AURA         = 100503,

    // Dreadflame
    SPELL_DREADFLAME_CONTROL_SPREAD     = 100695,
    SPELL_DREADFLAME_CONTROL_DELUGE     = 100696,
    SPELL_DREADFLAME_CONTROL_DAMAGE     = 100965,
    SPELL_DREADFLAME_CONTROL_SPAWN      = 100905,
    SPELL_DREADFLAME_GROUND             = 100692,
    SPELL_DREADFLAME_DAMAGE             = 100941,
    SPELL_DELUGE_TRIGGERED              = 100757
};

enum Events
{
    // Ragnaros
    EVENT_EMERGE                        = 1,
    EVENT_BASE_VISUAL,
    EVENT_FINISH_ARRIVAL,
    EVENT_WRATH_OF_RAGNAROS,
    EVENT_HAND_OF_RAGNAROS,
    EVENT_MAGMA_TRAP,
    EVENT_SULFURAS_SMASH,
    EVENT_TURN_AGGRESSIVE,
    EVENT_SPLITTING_BLOW,
    EVENT_SONS_STILL_ASLEEP,
    EVENT_MOLTEN_SEED,
    EVENT_ENGULFING_FLAMES,
    EVENT_ANNOUNCE_END_OF_INTERMISSION,
    EVENT_FINISH_INTERMISSION,
    EVENT_LIVING_METEOR,
    EVENT_LEGS_HEAL,
    EVENT_FACE_HOME,
    EVENT_EMERGE_HEROIC,
    EVENT_TALK_EMERGE_HEROIC,
    EVENT_BREAK_FREE,
    EVENT_SUPERHEATED,
    EVENT_ENTRAPPING_ROOTS,
    EVENT_EMPOWER_SULFURAS,
    EVENT_DREADFLAME,
    EVENT_BREADTH_OF_FROST,
    EVENT_BERSERK,
    EVENT_ROOTS_COME_TO_HIM,            // raid of bots
    EVENT_BOTS_COOL_DOWN,               // raid of bots

    // Son of Flame
    EVENT_MOVE_TOWARDS_SULFURAS,

    // Lava Scion
    EVENT_BLAZING_HEAT,

    // Living Meteor
    EVENT_FIXATE,
    EVENT_COMBUSTIBLE,
    EVENT_RESUME_CHASE,

    // Archdruids
    EVENT_PREPARE_TO_DRAW_RAGNAROS_OUT,
    EVENT_DRAW_OUT_FIRELORD,
    EVENT_SAY_RAGNAROS_BOUND,
    EVENT_CLOUDBURST,
    EVENT_OUTRO_1,
    EVENT_OUTRO_2,
    EVENT_OUTRO_3
};

enum Phases
{
    PHASE_INTRO                         = 1,
    PHASE_ONE                           = 2,
    PHASE_INTERMISSION_1                = 3,
    PHASE_TWO                           = 4,
    PHASE_INTERMISSION_2                = 5,
    PHASE_THREE                         = 6,
    PHASE_FOUR                          = 7
};

enum Actions
{
    // Ragnaros
    ACTION_SONS_INVOKED                 = 100,
    ACTION_SON_OF_FLAME_DIED,
    ACTION_ARCHDRUIDS_ARRIVED,

    // Son of Flame
    ACTION_INVOKE_SON,

    // Lava Scion
    ACTION_DISENGAGE,

    // Living Meteor
    ACTION_COMBUSTION_TRIGGERED,
    ACTION_IMPACT_TRIGGERED,
    ACTION_FIXATED_TARGET_DIED,

    // Archdruids
    ACTION_RAGNAROS_KILLED
};

enum Misc
{
    // Ragnaros, GetGUID
    GUID_SPLITTING_BLOW                 = 100,
    // Ragnaros, SetData: so many flames fall
    DATA_CAST_DREADFLAMES               = 100,

    // Son of Flame
    POINT_SULFURAS                      = 1,
    // Lava Wave
    POINT_WAVE                          = 1,
    // Archdruids
    POINT_ENTER_PLATFORM                = 1,
    POINT_LAND                          = 2,

    // Sulfuras in his hand
    ITEM_SULFURAS                       = 69804,
    ITEM_SULFURAS_EMPOWERED             = 71036
};

float const PlatformHeight = 55.45f;
float const HeightInPhaseFour = 56.0f;
float const FacingOfDefeat = 3.5338607f;

std::array<Position, 17> const SonOfFlamePlaces =
{{
    { 1014.3246f,  -88.8021f, 55.5272f, 1.919862f },
    { 1055.3317f, -105.0139f, 55.4353f, 2.408554f },
    { 1035.0486f,  -98.7587f, 55.5821f, 2.234021f },
    { 1074.8663f, -100.7882f, 55.4241f, 2.600541f },
    { 1013.4583f,  -68.0851f, 55.4210f, 2.513274f },
    { 1074.8524f,  -12.3160f, 55.4241f, 3.700098f },
    { 1061.3403f,  -16.7413f, 55.5682f, 3.769911f },
    { 1051.4966f, -113.7292f, 55.4493f, 2.391101f },
    { 1051.7604f,    0.1285f, 55.4472f, 4.031711f },
    {  998.8941f,  -69.0764f, 55.5576f, 1.256637f },
    { 1065.2570f,   -6.9462f, 55.5682f, 3.839724f },
    { 1030.3716f,  -23.6372f, 55.4415f, 4.049164f },
    { 1068.1510f, -101.3924f, 55.5683f, 2.565634f },
    { 1055.5555f,   -8.8750f, 55.4335f, 3.874631f },
    { 1067.6927f,  -13.4115f, 55.5365f, 3.700098f },
    { 1060.9497f,  -98.1337f, 55.5683f, 2.513274f },
    { 1029.8038f,  -90.6910f, 55.5751f, 2.234021f }
}};

std::array<Position, 2> const LavaScionPlaces =
{{
    { 1026.86f,    5.8958f, 55.4470f, 4.90438f },
    { 1027.31f, -121.7470f, 55.4471f, 1.36136f }
}};

struct ArchdruidFlight
{
    uint32 Entry;
    Position From;
    Position To;
    Milliseconds DrawsOutAfter;
    uint32 DrawOutSpell;
};

float const ArchdruidSpeed = 24.0f;
float const ArchdruidLandingSpeed = 2.5f;
std::array<ArchdruidFlight, 3> const Archdruids =
{{
    { NPC_ARCHDRUID_HAMUUL_RUNETOTEM, { 787.210f, -50.7240f, 93.7738f, 6.27602f },
        { 982.913f, -43.2205f, 59.4954f, 0.0f }, 7s, SPELL_DRAW_OUT_FIRELORD_HAMUUL },
    { NPC_MALFURION_STORMRAGE, { 786.361f, -68.7708f, 93.9382f, 6.22837f },
        { 984.227f, -77.6215f, 61.6974f, 0.0f }, 8s, SPELL_DRAW_OUT_FIRELORD_MALFURION },
    { NPC_CENARIUS, { 786.000f, -59.5913f, 86.3943f, 0.02050f },
        { 984.137f, -57.6562f, 55.3665f, 0.0f }, 9s, SPELL_DRAW_OUT_FIRELORD_CENARIUS }
}};

ArchdruidFlight const* GetArchdruid(uint32 entry)
{
    for (ArchdruidFlight const& archdruid : Archdruids)
        if (archdruid.Entry == entry)
            return &archdruid;

    return nullptr;
}

struct FlameLane
{
    uint32 Visual;
    uint32 Damage;
};

// Engulfing Flames: near, in the middle, far away
std::array<FlameLane, 3> constexpr FlameLanes =
{{
    { SPELL_ENGULFING_FLAMES_NEAR_VISUAL,   SPELL_ENGULFING_FLAMES_NEAR     },
    { SPELL_ENGULFING_FLAMES_MIDDLE_VISUAL, SPELL_ENGULFING_FLAMES_MIDDLE   },
    { SPELL_ENGULFING_FLAMES_FAR_VISUAL,    SPELL_ENGULFING_FLAMES_FAR      }
}};

// The places of the Dreadflames: a grid of 31 x 31 cells over the platform, x first
uint32 constexpr GridSide = 31;
uint32 constexpr CellCount = GridSide * GridSide;
float constexpr CellSize = 5.0f;
float constexpr GridStartX = 968.0f;
float constexpr GridStartY = -133.0f;

constexpr uint32 Cells(uint32 first, uint32 last)
{
    return ((1u << (last - first + 1)) - 1) << first;
}

// Which cells of a row (one x) lie on the platform
std::array<uint32, GridSide> constexpr PlatformRows =
{{
    0, 0, 0,
    Cells(9, 21), Cells(9, 21), Cells(6, 6) | Cells(9, 21) | Cells(24, 24), Cells(6, 25), Cells(5, 25),
    Cells(4, 26), Cells(2, 28), Cells(1, 29), Cells(0, 30), Cells(0, 30), Cells(0, 30),
    Cells(1, 29), Cells(2, 28), Cells(3, 28), Cells(3, 27), Cells(3, 27), Cells(3, 27),
    Cells(4, 27), Cells(4, 4) | Cells(6, 24), Cells(6, 25), Cells(6, 25), Cells(6, 24),
    Cells(8, 22), Cells(9, 21), Cells(9, 21), Cells(11, 20), Cells(12, 18),
    0
}};

bool IsOnPlatform(int32 row, int32 column)
{
    int32 constexpr side = static_cast<int32>(GridSide);
    return row >= 0 && row < side && column >= 0 && column < side && (PlatformRows[row] & (1u << column));
}

Position GetCellPlace(uint32 cell)
{
    return { GridStartX + CellSize * static_cast<float>(cell / GridSide),
        GridStartY + CellSize * static_cast<float>(cell % GridSide), PlatformHeight, 0.0f };
}

std::optional<uint32> GetCellAt(Position const& place)
{
    int32 const row = static_cast<int32>(std::lround((place.GetPositionX() - GridStartX) / CellSize));
    int32 const column = static_cast<int32>(std::lround((place.GetPositionY() - GridStartY) / CellSize));
    if (!IsOnPlatform(row, column))
        return std::nullopt;

    return static_cast<uint32>(row) * GridSide + static_cast<uint32>(column);
}

// The fire on the platform in phase four
struct npc_ragnaros_dreadflame : public NullCreatureAI
{
    npc_ragnaros_dreadflame(Creature* creature) : NullCreatureAI(creature) { }

    // Where the next flame falls: a place that does not burn yet, nothing if there is none left
    std::optional<uint32> TakeFreeCell()
    {
        std::vector<uint32> cells;
        for (uint32 row = 0; row < GridSide; ++row)
            for (uint32 column = 0; column < GridSide; ++column)
                if (IsFree(row, column))
                    cells.push_back(row * GridSide + column);

        if (cells.empty())
            return std::nullopt;

        uint32 const cell = Acore::Containers::SelectRandomContainerElement(cells);
        _taken.set(cell);
        return cell;
    }

    void Burn(uint32 cell)
    {
        _taken.set(cell);
        if (_burning.test(cell))
            return;

        _burning.set(cell);
        me->CastSpell(GetCellPlace(cell), SPELL_DREADFLAME_GROUND, true);
    }

    // To the places next to the fire, at most half as many as there are already
    void Spread()
    {
        std::vector<uint32> cells;
        std::bitset<CellCount> found;
        for (int32 row = 0; row < static_cast<int32>(GridSide); ++row)
            for (int32 column = 0; column < static_cast<int32>(GridSide); ++column)
                if (_burning.test(row * GridSide + column))
                    for (auto const& [x, y] : { std::pair(-1, 0), std::pair(1, 0), std::pair(0, -1), std::pair(0, 1) })
                        if (IsFree(row + x, column + y))
                        {
                            uint32 const cell = (row + x) * GridSide + column + y;
                            if (!found.test(cell))
                                cells.push_back(cell);
                            found.set(cell);
                        }

        Acore::Containers::RandomResize(cells, _burning.count() / 2);
        for (uint32 const cell : cells)
            Burn(cell);
    }

    bool IsInFlames(Unit const* unit) const
    {
        std::optional<uint32> const cell = GetCellAt(unit->GetPosition());
        return cell && _burning.test(*cell) && unit->GetExactDist2d(GetCellPlace(*cell)) < FlameRadius;
    }

    // Somebody with the water of a Cloudburst goes by
    void PutOutAround(Unit const* unit)
    {
        for (uint32 cell = 0; cell < CellCount; ++cell)
            if (_burning.test(cell) && unit->GetExactDist2d(GetCellPlace(cell)) < WaterRadius)
                PutOut(cell);
    }

    void UpdateAI(uint32 diff) override
    {
        _botsPutOut += Milliseconds(diff);
        if (_botsPutOut < 1s)
            return;

        _botsPutOut = 0ms;
        for (auto const& ref : me->GetMap()->GetPlayers())
            if (Player* player = ref.GetSource())
                if (player->IsAlive() && IsBot(player) && player->HasAura(SPELL_DELUGE))
                    PutOutForBot(player);
    }

private:
    bool IsFree(int32 row, int32 column) const
    {
        return IsOnPlatform(row, column) && !_taken.test(row * GridSide + column);
    }

    void PutOut(uint32 cell)
    {
        Position const place = GetCellPlace(cell);
        _burning.reset(cell);
        _taken.reset(cell);
        me->CastSpell(place, SPELL_DELUGE_TRIGGERED, true);

        std::list<WorldObject*> grounds;
        auto check = [&place](WorldObject* object)
        {
            DynamicObject* ground = object->ToDynObject();
            return ground && ground->GetSpellId() == SPELL_DREADFLAME_GROUND && ground->GetExactDist2d(place) < 1.0f;
        };
        Acore::WorldObjectListSearcher<decltype(check)> searcher(me, grounds, check,
            GRID_MAP_TYPE_MASK_DYNAMICOBJECT);
        Cell::VisitObjects(place.GetPositionX(), place.GetPositionY(), me->GetMap(), searcher, CellSize);
        for (WorldObject* ground : grounds)
            ground->ToDynObject()->Remove();
    }

    // Bots do not run to a flame: the one under somebody else first, then the nearest
    void PutOutForBot(Player const* bot)
    {
        for (auto const& ref : me->GetMap()->GetPlayers())
            if (Player const* player = ref.GetSource())
                if (player->IsAlive() && !player->HasAura(SPELL_DELUGE) && IsInFlames(player) &&
                    bot->IsWithinDist(player, BotWaterRange))
                {
                    PutOut(*GetCellAt(player->GetPosition()));
                    return;
                }

        std::optional<uint32> nearest;
        float distance = BotWaterRange;
        for (uint32 cell = 0; cell < CellCount; ++cell)
            if (_burning.test(cell) && bot->GetExactDist2d(GetCellPlace(cell)) < distance)
            {
                distance = bot->GetExactDist2d(GetCellPlace(cell));
                nearest = cell;
            }

        if (nearest)
            PutOut(*nearest);
    }

    std::bitset<CellCount> _taken;          // burns, or a flame is on its way there
    std::bitset<CellCount> _burning;
    Milliseconds _botsPutOut = 0ms;
};

struct boss_ragnaros_firelands : public FirelandsBossAI
{
    boss_ragnaros_firelands(Creature* creature) : FirelandsBossAI(creature, DATA_RAGNAROS) { }

    void Reset() override
    {
        _Reset();
        _archdruidGUIDs.clear();
        _splittingBlowGUID.Clear();
        _rootsGUID.Clear();
        _sonsAlive = 0;
        _sonsInvoked = false;
        _canBeKilled = false;

        me->setActive(true);
        me->SetReactState(REACT_AGGRESSIVE);
        me->SetDisableGravity(true);
        me->SetControlled(true, UNIT_STATE_ROOT);
        me->ClearUnitState(UNIT_STATE_IGNORE_PATHFINDING);
        me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        me->SetCombatMovement(false);

        // Not at once: he is not on the map yet when he is created. The instance forgets the old stalkers when the
        // boss state changes, which _Reset has done.
        me->m_Events.AddEventAtOffset([this]()
        {
            // The platform lies on four grids, and the group leaves out what is not loaded
            me->GetMap()->LoadGridsInRange(me->GetPosition(), 150.0f);
            instance->instance->SpawnGroupSpawn(SPAWN_GROUP_ID_RAGNAROS_STALKERS, true);
        }, 500ms);

        events.SetPhase(PHASE_INTRO);
        events.ScheduleEvent(EVENT_EMERGE, 200ms, 0, PHASE_INTRO);
        events.ScheduleEvent(EVENT_BASE_VISUAL, 2s, 0, PHASE_INTRO);
        events.ScheduleEvent(EVENT_FINISH_ARRIVAL, 7s, 0, PHASE_INTRO);
    }

    void JustEngagedWith(Unit* who) override
    {
        if (!StartEncounter(who))
            return;

        Talk(SAY_AGGRO, who);
        if (!me->HasAura(SPELL_BASE_VISUAL))
            DoCastSelf(SPELL_BASE_VISUAL, true);
        DoCastSelf(SPELL_BURNING_WOUND, true);

        events.SetPhase(PHASE_ONE);
        events.ScheduleEvent(EVENT_WRATH_OF_RAGNAROS, 6s, 0, PHASE_ONE);
        events.ScheduleEvent(EVENT_MAGMA_TRAP, 16s, 0, PHASE_ONE);
        events.ScheduleEvent(EVENT_HAND_OF_RAGNAROS, 25s, 0, PHASE_ONE);
        events.ScheduleEvent(EVENT_SULFURAS_SMASH, 30s, 0, PHASE_ONE);
        events.ScheduleEvent(EVENT_BERSERK, BerserkAfter);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        // He cannot walk, so that there is no way to somebody means nothing. In phase four he has his legs, but the
        // floor is a building
        if (_defeated || why == EVADE_REASON_NO_PATH || !me->IsAlive() || me->IsInEvadeMode())
            return;

        CleanUp();
        SetBuildingState(instance->GetGameObject(DATA_RAGNAROS_PLATFORM), GO_DESTRUCTIBLE_INTACT);
        for (ObjectGuid const& guid : _archdruidGUIDs)
            if (Creature* archdruid = ObjectAccessor::GetCreature(*me, guid))
                archdruid->DespawnOrUnsummon();
        _archdruidGUIDs.clear();

        FirelandsBossAI::EnterEvadeMode(why);
    }

    // Heroic only
    void JustDied(Unit* killer) override
    {
        Talk(SAY_DEATH);
        CleanUp();
        DoCastSelf(SPELL_ACHIEVEMENT_CHECK, true);
        instance->DoUpdateAchievementCriteria(ACHIEVEMENT_CRITERIA_TYPE_BE_SPELL_TARGET, SPELL_RAGNAROS_KILL_CREDIT,
            0, me);
        for (ObjectGuid const& guid : _archdruidGUIDs)
            if (Creature* archdruid = ObjectAccessor::GetCreature(*me, guid))
                if (archdruid->IsAIEnabled)
                    archdruid->AI()->DoAction(ACTION_RAGNAROS_KILLED);

        FirelandsBossAI::JustDied(killer);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            Talk(SAY_SLAY, victim);
    }

    void JustSummoned(Creature* summon) override
    {
        if (GetArchdruid(summon->GetEntry()))
        {
            _archdruidGUIDs.push_back(summon->GetGUID());
            return;
        }

        // Not BossAI's way: most of these are not to be drawn into the fight
        summons.Summon(summon);

        // A missile that was still in the air when the fight ended
        if (!me->IsEngaged() || _defeated)
        {
            summon->DespawnOrUnsummon(1ms);
            return;
        }

        switch (summon->GetEntry())
        {
            case NPC_MAGMA_TRAP:
                summon->CastSpell(summon, SPELL_MAGMA_TRAP_VISUAL, true);
                summon->m_Events.AddEventAtOffset([summon]()
                {
                    summon->CastSpell(summon, SPELL_MAGMA_TRAP_PERIODIC, true);
                }, 1s);
                break;
            case NPC_SULFURAS_SMASH_1:
                Talk(SAY_ANNOUNCE_SULFURAS_SMASH, summon);
                me->AttackStop();
                me->SetReactState(REACT_PASSIVE);
                TurnTo(summon);
                DoCastSelf(SPELL_SULFURAS_SMASH_SUMMON, true);
                if (events.IsInPhase(PHASE_ONE))
                    Postpone(EVENT_WRATH_OF_RAGNAROS, 5500ms, PHASE_ONE);
                break;
            case NPC_SULFURAS_SMASH_2:
                DieLater(summon, 10s, 15);
                DoCastSelf(SPELL_SULFURAS_SMASH);
                events.RescheduleEvent(EVENT_TURN_AGGRESSIVE, 5500ms);
                for (uint32 const spellId : { SPELL_LAVA_WAVE_N, SPELL_LAVA_WAVE_W, SPELL_LAVA_WAVE_E,
                    SPELL_LAVA_POOL })
                    summon->CastSpell(summon, spellId, true);
                break;
            case NPC_LAVA_WAVE:
                DieLater(summon, 10s, 2);
                break;
            case NPC_SULFURAS_HAND_OF_RAGNAROS:
                summon->CastSpell(summon, SPELL_SULFURAS, true);
                break;
            case NPC_MOLTEN_ELEMENTAL:
                summon->SetCorpseDelay(2);
                summon->SetReactState(REACT_PASSIVE);
                summon->SetImmuneToPC(true);
                summon->CastSpell(summon, SPELL_INVIS_PRE_VISUAL_SEED, true);
                summon->CastSpell(summon, SPELL_MOLTEN_SEED_AOE, true);
                break;
            case NPC_BLAZING_HEAT:
                summon->CastSpell(summon, SPELL_BLAZING_HEAT_AURA, true);
                break;
            case NPC_ENTRAPPING_ROOTS:
                PlaceRoots(summon);
                break;
            case NPC_BREADTH_OF_FROST:
                if (Creature* cenarius = instance->GetCreature(DATA_CENARIUS))
                    cenarius->CastSpell(summon, SPELL_BREADTH_OF_FROST_CAST, false);
                if (IsRaidOfBots(me->GetMap()))
                    events.RescheduleEvent(EVENT_BOTS_COOL_DOWN, 12s, 0, PHASE_FOUR);
                break;
            case NPC_DREADFLAME:
                for (uint32 const spellId : { SPELL_DREADFLAME_CONTROL_SPREAD, SPELL_DREADFLAME_CONTROL_DELUGE,
                    SPELL_DREADFLAME_CONTROL_DAMAGE, SPELL_DREADFLAME_CONTROL_SPAWN })
                    summon->CastSpell(summon, spellId, true);
                break;
            default:
                break;
        }
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_SONS_INVOKED:
                if (_sonsInvoked || !IsInIntermission())
                    break;
                _sonsInvoked = true;
                Talk(SAY_INVOKE_SONS_OF_FLAME);
                events.CancelEvent(EVENT_SONS_STILL_ASLEEP);
                events.ScheduleEvent(EVENT_ANNOUNCE_END_OF_INTERMISSION, 42s);
                if (events.IsInPhase(PHASE_INTERMISSION_2))
                    for (Position const& place : LavaScionPlaces)
                        me->SummonCreature(NPC_LAVA_SCION, place, TEMPSUMMON_MANUAL_DESPAWN);
                break;
            case ACTION_SON_OF_FLAME_DIED:
                if (!_sonsAlive || !IsInIntermission())
                    break;
                if (!--_sonsAlive)
                {
                    events.CancelEvent(EVENT_ANNOUNCE_END_OF_INTERMISSION);
                    events.RescheduleEvent(EVENT_FINISH_INTERMISSION, 1500ms);
                }
                break;
            case ACTION_ARCHDRUIDS_ARRIVED:
                if (!events.IsInPhase(PHASE_FOUR))
                    break;
                Talk(SAY_SUBMERGE_HEROIC);
                events.CancelEvent(EVENT_TURN_AGGRESSIVE);
                me->AttackStop();
                me->SetReactState(REACT_PASSIVE);
                me->InterruptNonMeleeSpells(true);
                DoCastSelf(SPELL_LEGS_SUBMERGE, true);
                events.ScheduleEvent(EVENT_LEGS_HEAL, 5500ms, 0, PHASE_FOUR);
                break;
            default:
                break;
        }
    }

    ObjectGuid GetGUID(int32 type) const override
    {
        return type == GUID_SPLITTING_BLOW ? _splittingBlowGUID : ObjectGuid::Empty;
    }

    void SetData(uint32 type, uint32 value) override
    {
        if (type != DATA_CAST_DREADFLAMES)
            return;

        Creature* controller = instance->GetCreature(DATA_DREADFLAME_CONTROLLER);
        npc_ragnaros_dreadflame* flames = controller ? CAST_AI(npc_ragnaros_dreadflame, controller->AI()) : nullptr;
        if (!flames)
            return;

        bool cast = false;
        for (uint32 i = 0; i < value; ++i)
        {
            std::optional<uint32> const cell = flames->TakeFreeCell();
            if (!cell)
                break;

            me->CastSpell(GetCellPlace(*cell), SPELL_DREADFLAME_MISSILE, true);
            cast = true;
        }

        if (cast)
            Talk(SAY_ANNOUNCE_DREADFLAME);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/,
        SpellSchoolMask /*school*/) override
    {
        if (_defeated)
        {
            damage = 0;
            return;
        }

        if (events.IsInPhase(PHASE_ONE) && me->HealthBelowPctDamaged(FirstIntermissionBelow, damage))
            StartIntermission(PHASE_INTERMISSION_1);
        else if (events.IsInPhase(PHASE_TWO) && me->HealthBelowPctDamaged(SecondIntermissionBelow, damage))
            StartIntermission(PHASE_INTERMISSION_2);
        else if (events.IsInPhase(PHASE_THREE) && me->HealthBelowPctDamaged(LastPhaseBelow, damage))
        {
            if (IsHeroic())
            {
                events.SetPhase(PHASE_FOUR);
                me->m_Events.AddEventAtOffset([this]() { SummonArchdruids(); }, 1ms);
            }
            else
            {
                // Not in the middle of a hit
                _defeated = true;
                me->m_Events.AddEventAtOffset([this]() { GiveUp(); }, 1ms);
            }
        }

        if (!_canBeKilled && damage >= me->GetHealth())
            damage = me->GetHealth() - 1;
    }

    void UpdateAI(uint32 diff) override
    {
        if (_defeated || (!UpdateVictim() && !events.IsInPhase(PHASE_INTRO)))
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 const eventId = events.ExecuteEvent())
        {
            ExecuteEvent(eventId);
            // One of the events may have ended the fight
            if (!me->IsInCombat() || me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        Unit* victim = me->GetVictim();
        if (!victim)
            return;

        if (me->IsWithinMeleeRange(victim))
            DoMeleeAttackIfReady();
        else if (!events.IsInPhase(PHASE_FOUR))
            DoSpellAttackIfReady(SPELL_MAGMA_BLAST);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_EMERGE:
                me->HandleEmoteCommand(EMOTE_ONESHOT_EMERGE);
                break;
            case EVENT_BASE_VISUAL:
                DoCastSelf(SPELL_BASE_VISUAL, true);
                break;
            case EVENT_FINISH_ARRIVAL:
                DoCastSelf(SPELL_BURNING_WOUND, true);
                if (instance->GetData(DATA_FIRST_RAGNAROS_SPAWN))
                {
                    Talk(SAY_EMERGE);
                    me->HandleEmoteCommand(EMOTE_ONESHOT_TALK);
                    instance->SetData(DATA_FIRST_RAGNAROS_SPAWN, 0);
                }
                break;
            case EVENT_WRATH_OF_RAGNAROS:
                CastAtPlayers(SPELL_WRATH_OF_RAGNAROS, Is25ManRaid() ? 3 : 1);
                Talk(SAY_WRATH_OF_RAGNAROS);
                events.Repeat(30s);
                break;
            case EVENT_HAND_OF_RAGNAROS:
                DoCastAOE(SPELL_HAND_OF_RAGNAROS);
                events.Repeat(25s);
                break;
            case EVENT_MAGMA_TRAP:
                Talk(SAY_ANNOUNCE_MAGMA_TRAP);
                CastAtPlayers(SPELL_MAGMA_TRAP, 1);
                events.Repeat(25s);
                break;
            case EVENT_SULFURAS_SMASH:
                // Both together would leave no place to stand
                if (HasDifficultyAura(me, SPELL_WORLD_IN_FLAMES))
                {
                    events.Repeat(1s);
                    break;
                }
                CastAtPlayers(SPELL_SULFURAS_SMASH_TARGET, 1);
                events.Repeat(events.IsInPhase(PHASE_TWO) ? 40s : 30s);
                break;
            case EVENT_TURN_AGGRESSIVE:
                me->SetReactState(REACT_AGGRESSIVE);
                break;
            case EVENT_SPLITTING_BLOW:
                SplittingBlow();
                break;
            case EVENT_SONS_STILL_ASLEEP:
                // The blow has missed the stalker: without this the raid would wait for ever
                if (Creature* stalker = ObjectAccessor::GetCreature(*me, _splittingBlowGUID))
                    InvokeSons(stalker);
                DoAction(ACTION_SONS_INVOKED);
                break;
            case EVENT_MOLTEN_SEED:
                CastAtPlayers(SPELL_MOLTEN_SEED, Is25ManRaid() ? 20 : 10);
                events.Repeat(60s);
                break;
            case EVENT_ENGULFING_FLAMES:
                Talk(IsHeroic() ? SAY_ANNOUNCE_WORLD_IN_FLAMES : SAY_ANNOUNCE_ENGULFING_FLAMES);
                if (IsHeroic())
                    DoCastSelf(SPELL_WORLD_IN_FLAMES);
                else
                    me->CastSpell(me, SPELL_ENGULFING_FLAMES,
                        CastSpellExtraArgs(true).AddSpellBP0(urand(0, FlameLanes.size() - 1)));
                if (events.IsInPhase(PHASE_THREE))
                    events.Repeat(30s);
                else
                    events.Repeat(IsHeroic() ? 60s : 40s);
                break;
            case EVENT_LIVING_METEOR:
                Postpone(EVENT_SULFURAS_SMASH, 2s, PHASE_THREE);
                CastAtPlayers(SPELL_LIVING_METEOR, 1);
                events.Repeat(45s);
                break;
            case EVENT_ANNOUNCE_END_OF_INTERMISSION:
                Talk(SAY_ANNOUNCE_EMERGE);
                events.ScheduleEvent(EVENT_FINISH_INTERMISSION, IsHeroic() ? 20s : 5s);
                break;
            case EVENT_FINISH_INTERMISSION:
                FinishIntermission();
                break;
            case EVENT_LEGS_HEAL:
                DoCastSelf(SPELL_LEGS_HEAL, true);
                DoCastSelf(SPELL_TRANSFORM, true);
                me->AddUnitState(UNIT_STATE_IGNORE_PATHFINDING);
                me->NearTeleportTo(me->GetPositionX(), me->GetPositionY(), HeightInPhaseFour, me->GetOrientation());
                events.ScheduleEvent(EVENT_FACE_HOME, 8s, 0, PHASE_FOUR);
                break;
            case EVENT_FACE_HOME:
                me->SetFacingTo(me->GetHomePosition().GetOrientation());
                events.ScheduleEvent(EVENT_EMERGE_HEROIC, 500ms, 0, PHASE_FOUR);
                break;
            case EVENT_EMERGE_HEROIC:
                SetBuildingState(instance->GetGameObject(DATA_RAGNAROS_PLATFORM), GO_DESTRUCTIBLE_DAMAGED);
                me->RemoveAurasDueToSpell(SPELL_LEGS_SUBMERGE);
                me->SetControlled(false, UNIT_STATE_ROOT);
                me->HandleEmoteCommand(EMOTE_ONESHOT_EMERGE);
                instance->SetData(DATA_MAGMA_KNOCKBACK, 0);
                events.ScheduleEvent(EVENT_TALK_EMERGE_HEROIC, 3s, 0, PHASE_FOUR);
                break;
            case EVENT_TALK_EMERGE_HEROIC:
                Talk(SAY_EMERGE_HEROIC);
                me->HandleEmoteCommand(EMOTE_ONESHOT_TALK);
                for (ArchdruidFlight const& archdruid : Archdruids)
                    me->RemoveAurasDueToSpell(archdruid.DrawOutSpell);
                events.ScheduleEvent(EVENT_BREAK_FREE, 10s, 0, PHASE_FOUR);
                break;
            case EVENT_BREAK_FREE:
                BreakFree();
                break;
            case EVENT_SUPERHEATED:
                DoCastSelf(SPELL_SUPERHEATED, true);
                break;
            case EVENT_ENTRAPPING_ROOTS:
                DoCastSelf(SPELL_ENTRAPPING_ROOTS, true);
                events.ScheduleEvent(EVENT_EMPOWER_SULFURAS, 15s, 0, PHASE_FOUR);
                events.Repeat(55s);
                break;
            case EVENT_EMPOWER_SULFURAS:
                if (!me->HasUnitState(UNIT_STATE_STUNNED))
                {
                    Talk(SAY_ANNOUNCE_EMPOWER_SULFURAS);
                    DoCastSelf(SPELL_EMPOWER_SULFURAS);
                }
                break;
            case EVENT_DREADFLAME:
                DoCastSelf(SPELL_DREADFLAME_PERIODIC, true);
                break;
            case EVENT_BREADTH_OF_FROST:
                DoCastSelf(SPELL_BREADTH_OF_FROST_TRIGGER, true);
                events.Repeat(46s);
                break;
            case EVENT_ROOTS_COME_TO_HIM:
                RootsComeToHim();
                break;
            case EVENT_BOTS_COOL_DOWN:
                for (auto const& ref : me->GetMap()->GetPlayers())
                    if (Player* player = ref.GetSource())
                        RemoveDifficultyAura(player, SPELL_SUPERHEATED_DAMAGE);
                break;
            case EVENT_BERSERK:
                DoCastSelf(SPELL_BERSERK, true);
                break;
            default:
                break;
        }
    }

private:
    bool IsInIntermission() const
    {
        return events.IsInPhase(PHASE_INTERMISSION_1) || events.IsInPhase(PHASE_INTERMISSION_2);
    }

    void CastAtPlayers(uint32 spellId, int32 targets)
    {
        me->CastSpell(me, spellId, CastSpellExtraArgs(false).AddSpellMod(SPELLVALUE_MAX_TARGETS, targets));
    }

    void Postpone(uint16 eventId, Milliseconds by, uint8 phase)
    {
        if (events.HasTimeUntilEvent(eventId))
            events.RescheduleEvent(eventId, events.GetTimeUntilEvent(eventId) + by, 0, phase);
    }

    // The next cast needs the new direction already
    void TurnTo(WorldObject const* object)
    {
        float const angle = me->GetAngle(object);
        me->SetFacingTo(angle);
        me->SetOrientation(angle);
    }

    // They fall over before they go
    static void DieLater(Creature* summon, Milliseconds after, uint32 corpseDelay)
    {
        if (TempSummon* tempSummon = summon->ToTempSummon())
            tempSummon->SetTempSummonType(TEMPSUMMON_MANUAL_DESPAWN);
        summon->SetCorpseDelay(corpseDelay);
        summon->m_Events.AddEventAtOffset([summon]() { summon->KillSelf(); }, after);
    }

    static void InvokeSons(Creature* stalker)
    {
        stalker->CastSpell(stalker, SPELL_SUMMON_SULFURAS, true);
        stalker->CastSpell(stalker, SPELL_INVOKE_SONS_AOE, true);
    }

    void StartIntermission(uint8 phase)
    {
        events.CancelEvent(EVENT_TURN_AGGRESSIVE);
        events.SetPhase(phase);
        events.ScheduleEvent(EVENT_SPLITTING_BLOW, 1ms, 0, phase);
    }

    void SplittingBlow()
    {
        _splittingBlowGUID = instance->GetGuidData(DATA_RANDOM_SPLITTING_BLOW_GUID);
        Creature* stalker = ObjectAccessor::GetCreature(*me, _splittingBlowGUID);
        if (!stalker)
        {
            LOG_ERROR("scripts", "Ragnaros (Firelands) has no place for his Splitting Blow: spawn group {} is missing",
                uint32(SPAWN_GROUP_ID_RAGNAROS_STALKERS));
            EnterEvadeMode(EVADE_REASON_OTHER);
            return;
        }

        me->AttackStop();
        me->SetReactState(REACT_PASSIVE);

        std::vector<Position> places;
        for (Position const& place : SonOfFlamePlaces)
            if (place.GetExactDist(stalker->GetPosition()) > SonsAwayFromBlow)
                places.push_back(place);
        Acore::Containers::RandomResize(places, SonsOfFlame);

        _sonsAlive = 0;
        _sonsInvoked = false;
        for (Position const& place : places)
            if (me->SummonCreature(NPC_SON_OF_FLAME, place, TEMPSUMMON_MANUAL_DESPAWN))
                ++_sonsAlive;

        Talk(SAY_ANNOUNCE_SPLITTING_BLOW);
        Talk(SAY_SPLITTING_BLOW);
        DoCastSelf(SPELL_SUBMERGE, true);
        TurnTo(stalker);
        DoCastSelf(SPELL_SPLITTING_BLOW);
        events.ScheduleEvent(EVENT_SONS_STILL_ASLEEP, 15s);
    }

    void FinishIntermission()
    {
        if (!IsInIntermission())
            return;

        if (Creature* sulfuras = instance->GetCreature(DATA_SULFURAS_HAND_OF_RAGNAROS))
            sulfuras->DespawnOrUnsummon(3s);

        me->RemoveAurasDueToSpell(SPELL_SUBMERGE);
        RemoveDifficultyAura(me, SPELL_SUBMERGE_AURA);
        me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        Talk(SAY_PICK_UP_SULFURAS);
        DoCastSelf(SPELL_BASE_VISUAL, true);
        me->HandleEmoteCommand(EMOTE_ONESHOT_EMERGE);

        uint8 const phase = events.IsInPhase(PHASE_INTERMISSION_1) ? PHASE_TWO : PHASE_THREE;
        events.CancelEvent(EVENT_ANNOUNCE_END_OF_INTERMISSION);
        events.CancelEvent(EVENT_SONS_STILL_ASLEEP);
        events.SetPhase(phase);
        events.RescheduleEvent(EVENT_TURN_AGGRESSIVE, 5s);

        if (phase == PHASE_TWO)
        {
            events.ScheduleEvent(EVENT_SULFURAS_SMASH, IsHeroic() ? 6s : 15s, 0, PHASE_TWO);
            events.ScheduleEvent(EVENT_MOLTEN_SEED, IsHeroic() ? 15s : 22s, 0, PHASE_TWO);
            events.ScheduleEvent(EVENT_ENGULFING_FLAMES, 40s, 0, PHASE_TWO);
        }
        else
        {
            events.ScheduleEvent(EVENT_SULFURAS_SMASH, 15s, 0, PHASE_THREE);
            events.ScheduleEvent(EVENT_ENGULFING_FLAMES, 30s, 0, PHASE_THREE);
            events.ScheduleEvent(EVENT_LIVING_METEOR, 45s, 0, PHASE_THREE);
        }
    }

    void SummonArchdruids()
    {
        if (!me->IsAlive() || !events.IsInPhase(PHASE_FOUR))
            return;

        for (ArchdruidFlight const& archdruid : Archdruids)
        {
            // They come from far away
            me->GetMap()->LoadGrid(archdruid.From.GetPositionX(), archdruid.From.GetPositionY());
            me->SummonCreature(archdruid.Entry, archdruid.From, TEMPSUMMON_MANUAL_DESPAWN);
        }
    }

    void BreakFree()
    {
        SetBuildingState(instance->GetGameObject(DATA_RAGNAROS_PLATFORM), GO_DESTRUCTIBLE_DESTROYED);
        Talk(SAY_BREAK_FREE);
        DoCastSelf(SPELL_DREADFLAME_SUMMON_CONTROLLER, true);
        me->HandleEmoteCommand(EMOTE_ONESHOT_STOMP);
        me->SetDisableGravity(false);
        me->SetCombatMovement(true);
        _canBeKilled = true;

        events.ScheduleEvent(EVENT_TURN_AGGRESSIVE, 5s, 0, PHASE_FOUR);
        events.ScheduleEvent(EVENT_SUPERHEATED, 5s, 0, PHASE_FOUR);
        events.ScheduleEvent(EVENT_BREADTH_OF_FROST, 6s, 0, PHASE_FOUR);
        events.ScheduleEvent(EVENT_DREADFLAME, 16s, 0, PHASE_FOUR);
        events.ScheduleEvent(EVENT_ENTRAPPING_ROOTS, 41s, 0, PHASE_FOUR);
    }

    // The raid leads him into the roots before he empowers Sulfuras. A raid of bots cannot do that: there the roots
    // grow near Hamuul, and come to Ragnaros a little later
    void PlaceRoots(Creature* roots)
    {
        Creature* hamuul = instance->GetCreature(DATA_ARCHDRUID_HAMUUL_RUNETOTEM);
        if (hamuul && IsRaidOfBots(me->GetMap()))
        {
            _rootsGUID = roots->GetGUID();
            roots->NearTeleportTo(hamuul->GetPositionX() + 10.0f, hamuul->GetPositionY(), PlatformHeight, 0.0f);
            events.RescheduleEvent(EVENT_ROOTS_COME_TO_HIM, 8s, 0, PHASE_FOUR);
        }

        if (hamuul)
            hamuul->CastSpell(roots, SPELL_ENTRAPPING_ROOTS_CAST, false);
    }

    void RootsComeToHim()
    {
        Creature* roots = ObjectAccessor::GetCreature(*me, _rootsGUID);
        if (!roots || me->HasUnitState(UNIT_STATE_STUNNED))
            return;

        if (!roots->IsWithinDist2d(me, 3.0f))
            roots->NearTeleportTo(me->GetPositionX(), me->GetPositionY(), PlatformHeight, 0.0f);
        events.Repeat(1s);
    }

    // What has to go after a wipe and after a victory
    void CleanUp()
    {
        summons.DoAction(ACTION_DISENGAGE, [](ObjectGuid const& guid) { return guid.GetEntry() == NPC_LAVA_SCION; });
        me->InterruptNonMeleeSpells(true);
        instance->instance->SpawnGroupDespawn(SPAWN_GROUP_ID_RAGNAROS_STALKERS, true);

        for (auto const& ref : me->GetMap()->GetPlayers())
        {
            if (Player* player = ref.GetSource())
            {
                player->RemoveAurasDueToSpell(SPELL_DELUGE);
                RemoveDifficultyAura(player, SPELL_BLAZING_HEAT_PLAYER);
                RemoveDifficultyAura(player, SPELL_SUPERHEATED_DAMAGE);
                RemoveDifficultyAura(player, SPELL_DREADFLAME_DAMAGE);
            }
        }
    }

    // Normal mode: he sinks back into the lava and leaves his chest
    void GiveUp()
    {
        events.Reset();
        CleanUp();
        summons.DespawnAll();
        Talk(SAY_DEFEATED);

        DoCastSelf(SPELL_ACHIEVEMENT_CHECK, true);
        DoCastSelf(SPELL_SUMMON_CACHE_OF_THE_FIRELORD, true);
        instance->DoUpdateAchievementCriteria(ACHIEVEMENT_CRITERIA_TYPE_BE_SPELL_TARGET, SPELL_RAGNAROS_KILL_CREDIT,
            0, me);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        // He does not die, so nothing else would tell of it
        instance->instance->UpdateEncounterState(ENCOUNTER_CREDIT_KILL_CREATURE, BOSS_RAGNAROS, me);
        instance->SetBossState(DATA_RAGNAROS, DONE);
        if (InstanceMap* map = me->GetMap()->ToInstanceMap())
            map->PermBindAllPlayers();

        me->SetReactState(REACT_PASSIVE);
        me->CombatStop(true);
        me->SetFacingTo(FacingOfDefeat);
        DoCastSelf(SPELL_DEATH, true);
        me->DespawnOrUnsummon(4s, 7 * 24h);
    }

    GuidVector _archdruidGUIDs;
    ObjectGuid _splittingBlowGUID;
    ObjectGuid _rootsGUID;
    uint32 _sonsAlive = 0;
    bool _sonsInvoked = false;
    bool _canBeKilled = false;
    bool _defeated = false;
};

struct npc_ragnaros_son_of_flame : public ScriptedAI
{
    npc_ragnaros_son_of_flame(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()) { }

    void InitializeAI() override
    {
        ScriptedAI::InitializeAI();
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        me->SetDisableGravity(true);
        me->SetControlled(true, UNIT_STATE_ROOT);
        me->SetCorpseDelay(2);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_HIT_ME, true);
        DoCastSelf(SPELL_INVIS_PRE_VISUAL_SON, true);
    }

    // Ragnaros takes them away
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void JustDied(Unit* /*killer*/) override
    {
        _events.Reset();
        if (Creature* ragnaros = _instance->GetCreature(DATA_RAGNAROS))
            if (ragnaros->IsAIEnabled)
                ragnaros->AI()->DoAction(ACTION_SON_OF_FLAME_DIED);
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_INVOKE_SON || _invoked)
            return;

        _invoked = true;
        RemoveDifficultyAura(me, SPELL_INVIS_PRE_VISUAL_SON);
        DoCastSelf(SPELL_BURNING_SPEED, true);
        me->SetDisableGravity(false);
        me->SetControlled(false, UNIT_STATE_ROOT);
        me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        // For the bots: they fight only what has them on its list
        DoZoneInCombat();
        _events.ScheduleEvent(EVENT_MOVE_TOWARDS_SULFURAS,
            IsRaidOfBots(me->GetMap()) ? SonsWaitForBots : SonsWait);
    }

    void MovementInform(uint32 motionType, uint32 id) override
    {
        if (motionType == POINT_MOTION_TYPE && id == POINT_SULFURAS)
            _events.RescheduleEvent(EVENT_MOVE_TOWARDS_SULFURAS, 1ms);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!me->IsAlive())
            return;

        _events.Update(diff);
        if (_events.ExecuteEvent() == EVENT_MOVE_TOWARDS_SULFURAS)
            MoveTowardsSulfuras();
    }

private:
    // Asked again every second, he may have been stunned or thrown back
    void MoveTowardsSulfuras()
    {
        _events.ScheduleEvent(EVENT_MOVE_TOWARDS_SULFURAS, 1s);
        if (!me->movespline->Finalized() || me->HasUnitState(UNIT_STATE_NOT_MOVE))
            return;

        // The hammer lies there from the moment they are called, but its summoning may come after the call
        if (Creature const* sulfuras = _instance->GetCreature(DATA_SULFURAS_HAND_OF_RAGNAROS))
            _destination = sulfuras->GetPosition();
        if (!_destination)
            return;

        if (!_hasTurn)
        {
            _hasTurn = true;
            if (IsRaidOfBots(me->GetMap()))
                if (uint32 const before = CountSonsNearerToSulfuras())
                {
                    _events.RescheduleEvent(EVENT_MOVE_TOWARDS_SULFURAS, SonsGapForBots * before);
                    return;
                }
        }

        float const distance = me->GetExactDist(*_destination);
        if (distance <= SonReachesSulfuras + 0.5f)
        {
            DoCastSelf(SPELL_SUPERNOVA, true);
            me->KillSelf();
            return;
        }

        float const angle = me->GetAngle(_destination->GetPositionX(), _destination->GetPositionY());
        float const way = distance - SonReachesSulfuras;
        me->GetMotionMaster()->MovePoint(POINT_SULFURAS, me->GetPositionX() + std::cos(angle) * way,
            me->GetPositionY() + std::sin(angle) * way, PlatformHeight, FORCED_MOVEMENT_NONE, 0.0f, 0.0f, false);
    }

    uint32 CountSonsNearerToSulfuras() const
    {
        std::list<Creature*> sons;
        me->GetCreatureListWithEntryInGrid(sons, NPC_SON_OF_FLAME, SonsStandWithin);

        float const distance = me->GetExactDist(*_destination);
        return std::count_if(sons.begin(), sons.end(), [this, distance](Creature const* son)
        {
            return son != me && son->IsAlive() && son->GetExactDist(*_destination) < distance;
        });
    }

    InstanceScript* _instance;
    EventMap _events;
    std::optional<Position> _destination;
    bool _invoked = false;
    bool _hasTurn = false;
};

struct npc_ragnaros_lava_scion : public ScriptedAI
{
    npc_ragnaros_lava_scion(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()) { }

    void InitializeAI() override
    {
        ScriptedAI::InitializeAI();
        me->SetCorpseDelay(3);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoZoneInCombat();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me, 2);
        _events.ScheduleEvent(EVENT_BLAZING_HEAT, 15s);
    }

    // The floor is a building: what cannot be reached for a moment is no reason to go home
    void EnterEvadeMode(EvadeReason why) override
    {
        if (why == EVADE_REASON_NO_PATH)
            return;

        DoAction(ACTION_DISENGAGE);
        me->DespawnOrUnsummon();
    }

    void JustDied(Unit* /*killer*/) override
    {
        DoAction(ACTION_DISENGAGE);
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_DISENGAGE)
            return;

        _events.Reset();
        _instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _events.Update(diff);
        if (_events.ExecuteEvent() == EVENT_BLAZING_HEAT)
        {
            me->CastSpell(me, SPELL_BLAZING_HEAT, CastSpellExtraArgs(true).AddSpellMod(SPELLVALUE_MAX_TARGETS, 1));
            _events.ScheduleEvent(EVENT_BLAZING_HEAT, 23s);
        }

        DoMeleeAttackIfReady();
    }

private:
    InstanceScript* _instance;
    EventMap _events;
};

struct npc_ragnaros_living_meteor : public ScriptedAI
{
    npc_ragnaros_living_meteor(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_LIVING_METEOR_REDUCTION, true);
        DoZoneInCombat();
        _events.ScheduleEvent(EVENT_COMBUSTIBLE, 2500ms);
        _events.ScheduleEvent(EVENT_FIXATE, 3s);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        if (why != EVADE_REASON_NO_PATH)
            me->DespawnOrUnsummon();
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_COMBUSTION_TRIGGERED:
            case ACTION_IMPACT_TRIGGERED:
            {
                bool const combustion = action == ACTION_COMBUSTION_TRIGGERED;
                me->AttackStop();
                me->SetReactState(REACT_PASSIVE);
                // AttackStop alone does not end the chase
                me->GetMotionMaster()->Clear();
                me->GetMotionMaster()->MoveIdle();
                me->StopMoving();
                _events.RescheduleEvent(EVENT_FIXATE, 400ms);
                _events.RescheduleEvent(EVENT_COMBUSTIBLE, combustion ? 7s : 4s);
                _events.RescheduleEvent(EVENT_RESUME_CHASE, combustion ? 2s : 4s);
                break;
            }
            case ACTION_FIXATED_TARGET_DIED:
                _events.RescheduleEvent(EVENT_FIXATE, 1s);
                break;
            default:
                break;
        }
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _events.Update(diff);
        while (uint32 const eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_FIXATE:
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 100.0f, true))
                        DoCast(target, SPELL_FIXATE, true);
                    break;
                case EVENT_COMBUSTIBLE:
                    DoCastSelf(SPELL_COMBUSTIBLE, true);
                    break;
                case EVENT_RESUME_CHASE:
                    me->SetReactState(REACT_AGGRESSIVE);
                    break;
                default:
                    break;
            }
        }
    }

private:
    EventMap _events;
};

struct npc_ragnaros_archdruid : public NullCreatureAI
{
    npc_ragnaros_archdruid(Creature* creature) : NullCreatureAI(creature), _instance(creature->GetInstanceScript()) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        ArchdruidFlight const* flight = GetArchdruid(me->GetEntry());
        if (!flight)
            return;

        me->setActive(true);
        me->SetDisableGravity(true);
        me->GetMotionMaster()->MovePoint(POINT_ENTER_PLATFORM, flight->To.GetPositionX(), flight->To.GetPositionY(),
            flight->To.GetPositionZ(), FORCED_MOVEMENT_NONE, ArchdruidSpeed, 0.0f, false);
    }

    void MovementInform(uint32 motionType, uint32 id) override
    {
        if (motionType != POINT_MOTION_TYPE)
            return;

        if (id == POINT_ENTER_PLATFORM)
            Arrive();
        else if (id == POINT_LAND)
        {
            me->SetDisableGravity(false);
            me->SetHover(false);
            DoCastSelf(IsHamuul() ? SPELL_TRANSFORM_HAMUUL : SPELL_TRANSFORM_MALFURION, true);
        }
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_RAGNAROS_KILLED)
            return;

        _events.Reset();
        if (IsHamuul())
            _events.ScheduleEvent(EVENT_OUTRO_1, 32s);
        else if (IsMalfurion())
        {
            _events.ScheduleEvent(EVENT_OUTRO_1, 5500ms);
            _events.ScheduleEvent(EVENT_OUTRO_2, 12500ms);
        }
        else
        {
            _events.ScheduleEvent(EVENT_OUTRO_1, 9s);
            _events.ScheduleEvent(EVENT_OUTRO_2, 18500ms);
            _events.ScheduleEvent(EVENT_OUTRO_3, 45500ms);
        }
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);
        while (uint32 const eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_PREPARE_TO_DRAW_RAGNAROS_OUT:
                    Talk(SAY_PREPARE_TO_DRAW_RAGNAROS_OUT);
                    break;
                case EVENT_DRAW_OUT_FIRELORD:
                    if (ArchdruidFlight const* flight = GetArchdruid(me->GetEntry()))
                        DoCastSelf(flight->DrawOutSpell);
                    if (IsMalfurion())
                    {
                        _events.ScheduleEvent(EVENT_SAY_RAGNAROS_BOUND, 14s);
                        _events.ScheduleEvent(EVENT_CLOUDBURST, 27s);
                    }
                    break;
                case EVENT_SAY_RAGNAROS_BOUND:
                    Say(SAY_RAGNAROS_BOUND);
                    break;
                case EVENT_CLOUDBURST:
                    me->CastSpell(me, SPELL_CLOUDBURST,
                        CastSpellExtraArgs(false).AddSpellMod(SPELLVALUE_MAX_TARGETS, 1));
                    break;
                case EVENT_OUTRO_1:
                    Say(SAY_OUTRO_1);
                    break;
                case EVENT_OUTRO_2:
                    Say(SAY_OUTRO_2);
                    break;
                case EVENT_OUTRO_3:
                    Say(SAY_OUTRO_3);
                    break;
                default:
                    break;
            }
        }
    }

private:
    bool IsHamuul() const { return me->GetEntry() == NPC_ARCHDRUID_HAMUUL_RUNETOTEM; }
    bool IsMalfurion() const { return me->GetEntry() == NPC_MALFURION_STORMRAGE; }

    void Say(uint8 text)
    {
        if (IsMalfurion())
            me->HandleEmoteCommand(EMOTE_ONESHOT_SHOUT);
        Talk(text);
    }

    void Arrive()
    {
        if (IsHamuul() || IsMalfurion())
        {
            // A step that starts inside MovementInform stops at once: the MotionMaster resets it after the arrival.
            me->m_Events.AddEventAtOffset([this]()
            {
                me->GetMotionMaster()->MovePoint(POINT_LAND, me->GetPositionX(), me->GetPositionY(), PlatformHeight,
                    FORCED_MOVEMENT_NONE, ArchdruidLandingSpeed, 0.0f, false);
            }, 1ms);
        }
        else
        {
            // Cenarius comes for all three
            if (Creature* ragnaros = _instance->GetCreature(DATA_RAGNAROS))
                if (ragnaros->IsAIEnabled)
                    ragnaros->AI()->DoAction(ACTION_ARCHDRUIDS_ARRIVED);
            _events.ScheduleEvent(EVENT_PREPARE_TO_DRAW_RAGNAROS_OUT, 3600ms);
        }

        if (ArchdruidFlight const* flight = GetArchdruid(me->GetEntry()))
            _events.ScheduleEvent(EVENT_DRAW_OUT_FIRELORD, flight->DrawsOutAfter);
    }

    InstanceScript* _instance;
    EventMap _events;
};

// The water in it is for one player (10) or three (25)
struct npc_ragnaros_cloudburst : public NullCreatureAI
{
    npc_ragnaros_cloudburst(Creature* creature) : NullCreatureAI(creature),
        _water(creature->GetMap()->Is25ManRaid() ? 3 : 1), _timeForPeople(WaterLeftForBots) { }

    void InitializeAI() override
    {
        NullCreatureAI::InitializeAI();
        me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        // No rows in npc_spellclick_spells: the clicks are counted here
        me->SetNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_CLOUDBURST_VISUAL, true);
    }

    bool BeforeSpellClick(Unit* clicker) override
    {
        TakeWater(clicker);
        return false;
    }

    void UpdateAI(uint32 diff) override
    {
        if (!_water)
            return;

        _timeForPeople -= Milliseconds(diff);
        if (_timeForPeople > 0ms)
            return;

        _timeForPeople = 1s;
        for (auto const& ref : me->GetMap()->GetPlayers())
        {
            if (Player* player = ref.GetSource())
                if (IsBot(player))
                    TakeWater(player);
            if (!_water)
                return;
        }
    }

private:
    void TakeWater(Unit* unit)
    {
        if (!_water || !unit->IsAlive() || unit->HasAura(SPELL_DELUGE))
            return;

        unit->CastSpell(unit, SPELL_DELUGE, true);
        if (!--_water)
            me->DespawnOrUnsummon(1ms);
    }

    uint32 _water;
    Milliseconds _timeForPeople;
};

// 98259, 98260, 100110, 100111 - Wrath of Ragnaros
// 98159 - Magma Trap
// 99267, 101387, 101388, 101389 - Living Meteor
// 100459, 101249, 101250, 101251 - Blazing Heat
// 100751 - Cloudburst
// The effect names the spell that is to be cast at the target
class spell_ragnaros_cast_effect_value : public SpellScript
{
    PrepareSpellScript(spell_ragnaros_cast_effect_value);

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        GetCaster()->CastSpell(GetHitUnit(), static_cast<uint32>(GetEffectValue()), true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_ragnaros_cast_effect_value::HandleDummy, EFFECT_0,
            SPELL_EFFECT_DUMMY);
    }
};

// 100472 - Breadth of Frost Trigger
// 100645 - Entrapping Roots
// The effect names the spell that the target is to cast
class spell_ragnaros_target_casts_effect_value : public SpellScript
{
    PrepareSpellScript(spell_ragnaros_target_casts_effect_value);

    void HandleScript(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
        GetHitUnit()->CastSpell(GetHitUnit(), static_cast<uint32>(GetEffectValue()), true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_ragnaros_target_casts_effect_value::HandleScript, EFFECT_0,
            SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 98164 - Magma Trap: the target may be in the air
class spell_ragnaros_magma_trap_missile : public SpellScript
{
    PrepareSpellScript(spell_ragnaros_magma_trap_missile);

    void SetDest(SpellDestination& dest)
    {
        Position place = dest._position.GetPosition();
        place.m_positionZ = GetCaster()->GetMapHeight(place.GetPositionX(), place.GetPositionY(),
            PlatformHeight + 10.0f);
        if (place.GetPositionZ() < PlatformHeight - 5.0f)
            place.m_positionZ = PlatformHeight;
        dest.Relocate(place);
    }

    void Register() override
    {
        OnDestinationTargetSelect += SpellDestinationTargetSelectFn(spell_ragnaros_magma_trap_missile::SetDest,
            EFFECT_0, TARGET_DEST_TARGET_ANY);
    }
};

// 98171 - Magma Trap: goes off when somebody is near
class spell_ragnaros_magma_trap_periodic : public SpellScript
{
    PrepareSpellScript(spell_ragnaros_magma_trap_periodic);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MAGMA_TRAP_PERIODIC, SPELL_MAGMA_TRAP_VISUAL, SPELL_MAGMA_TRAP_ERUPTION });
    }

    void CountTargets(std::list<WorldObject*>& targets)
    {
        _somebodyNear = !targets.empty();
    }

    void Erupt()
    {
        Creature* trap = GetCaster()->ToCreature();
        if (!_somebodyNear || !trap)
            return;

        trap->CastSpell(trap, SPELL_MAGMA_TRAP_ERUPTION, true);
        trap->RemoveAurasDueToSpell(SPELL_MAGMA_TRAP_PERIODIC);
        trap->RemoveAurasDueToSpell(SPELL_MAGMA_TRAP_VISUAL);
        trap->DespawnOrUnsummon(4s);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_ragnaros_magma_trap_periodic::CountTargets,
            EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
        AfterCast += SpellCastFn(spell_ragnaros_magma_trap_periodic::Erupt);
    }

    bool _somebodyNear = false;
};

// 98708, 100256, 100257, 100258 - Sulfuras Smash: sends off the waves and burns the ground
class spell_ragnaros_sulfuras_smash : public SpellScript
{
    PrepareSpellScript(spell_ragnaros_sulfuras_smash);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_LAVA_WAVE, SPELL_SCORCHED_GROUND });
    }

    void SendWave(SpellEffIndex /*effIndex*/)
    {
        Creature* wave = GetHitCreature();
        InstanceScript* instance = GetCaster()->GetInstanceScript();
        Creature* smash = instance ? instance->GetCreature(DATA_SULFURAS_SMASH) : nullptr;
        if (!wave || !smash || wave->GetEntry() != NPC_LAVA_WAVE || wave->HasAura(SPELL_LAVA_WAVE))
            return;

        wave->CastSpell(wave, SPELL_LAVA_WAVE, true);

        float constexpr way = 80.0f;
        float const angle = smash->GetAngle(wave);
        wave->GetMotionMaster()->MovePoint(POINT_WAVE, wave->GetPositionX() + std::cos(angle) * way,
            wave->GetPositionY() + std::sin(angle) * way, wave->GetPositionZ(), FORCED_MOVEMENT_NONE, 0.0f, 0.0f,
            false);
    }

    void BurnGround(SpellEffIndex /*effIndex*/)
    {
        Creature* smash = GetHitCreature();
        if (!smash || smash->GetEntry() != NPC_SULFURAS_SMASH_2)
            return;

        smash->RemoveAllAuras();
        smash->CastSpell(smash, SPELL_SCORCHED_GROUND, true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_ragnaros_sulfuras_smash::SendWave, EFFECT_1, SPELL_EFFECT_DUMMY);
        OnEffectHitTarget += SpellEffectFn(spell_ragnaros_sulfuras_smash::BurnGround, EFFECT_2, SPELL_EFFECT_DUMMY);
    }
};

// 98951, 100883, 100884, 100885 - Splitting Blow: at the stalker he has chosen
class spell_ragnaros_splitting_blow : public SpellScript
{
    PrepareSpellScript(spell_ragnaros_splitting_blow);

    void SetDest(SpellDestination& dest)
    {
        Creature* caster = GetCaster()->ToCreature();
        if (!caster || !caster->IsAIEnabled)
            return;

        if (Creature* stalker = ObjectAccessor::GetCreature(*caster, caster->AI()->GetGUID(GUID_SPLITTING_BLOW)))
            dest.Relocate(stalker->GetPosition());
    }

    void Register() override
    {
        OnDestinationTargetSelect += SpellDestinationTargetSelectFn(spell_ragnaros_splitting_blow::SetDest, EFFECT_0,
            TARGET_DEST_NEARBY_ENTRY);
    }
};

// 99012 - Splitting Blow: Sulfuras stays there and calls the sons
class spell_ragnaros_splitting_blow_script : public SpellScript
{
    PrepareSpellScript(spell_ragnaros_splitting_blow_script);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_SUMMON_SULFURAS, SPELL_INVOKE_SONS_AOE });
    }

    void HandleScript(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
        Creature* stalker = GetHitCreature();
        Creature* ragnaros = GetCaster()->ToCreature();
        if (!stalker || !ragnaros || !ragnaros->IsAIEnabled ||
            stalker->GetGUID() != ragnaros->AI()->GetGUID(GUID_SPLITTING_BLOW))
            return;

        stalker->CastSpell(stalker, SPELL_SUMMON_SULFURAS, true);
        stalker->CastSpell(stalker, SPELL_INVOKE_SONS_AOE, true);
        ragnaros->AI()->DoAction(ACTION_SONS_INVOKED);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_ragnaros_splitting_blow_script::HandleScript, EFFECT_0,
            SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 99054 - Invoke Sons
class spell_ragnaros_invoke_sons : public SpellScript
{
    PrepareSpellScript(spell_ragnaros_invoke_sons);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_INVOKE_SONS });
    }

    void HandleScript(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
        GetCaster()->CastSpell(GetHitUnit(), SPELL_INVOKE_SONS, true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_ragnaros_invoke_sons::HandleScript, EFFECT_0,
            SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 99051 - Invoke Sons: arrives at the son
class spell_ragnaros_invoke_sons_script : public SpellScript
{
    PrepareSpellScript(spell_ragnaros_invoke_sons_script);

    void HandleScript(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
        if (Creature* son = GetHitCreature())
            if (son->IsAIEnabled)
                son->AI()->DoAction(ACTION_INVOKE_SON);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_ragnaros_invoke_sons_script::HandleScript, EFFECT_0,
            SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 98982, 100295, 100296, 100297 - Submerge
// 100312 - Legs Submerge
class spell_ragnaros_submerge : public SpellScript
{
    PrepareSpellScript(spell_ragnaros_submerge);

    void HandleScript(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
        Unit* target = GetHitUnit();
        target->RemoveAurasDueToSpell(SPELL_BASE_VISUAL);
        target->RemoveAppliedAuras([target](AuraApplication const* aurApp)
        {
            return aurApp->GetBase()->GetCasterGUID() != target->GetGUID();
        });
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_ragnaros_submerge::HandleScript, EFFECT_1,
            SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

class spell_ragnaros_submerge_aura : public AuraScript
{
    PrepareAuraScript(spell_ragnaros_submerge_aura);

    void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        GetTarget()->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        GetTarget()->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_ragnaros_submerge_aura::HandleApply, EFFECT_0, SPELL_AURA_ANY,
            AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_ragnaros_submerge_aura::HandleRemove, EFFECT_0, SPELL_AURA_ANY,
            AURA_EFFECT_HANDLE_REAL);
    }
};

// 98473 - Burning Speed: the healthier the faster
class spell_ragnaros_burning_speed : public AuraScript
{
    PrepareAuraScript(spell_ragnaros_burning_speed);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_BURNING_SPEED_AURA });
    }

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        Unit* target = GetTarget();
        if (uint32 const stacks = static_cast<uint32>(std::ceil(target->GetHealthPct() / 10.0f)))
            target->SetAuraStack(SPELL_BURNING_SPEED_AURA, target, stacks);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_ragnaros_burning_speed::HandlePeriodic, EFFECT_0,
            SPELL_AURA_PERIODIC_DUMMY);
    }
};

// 98497 - Molten Seed: the nearest stalker throws the seed
class spell_ragnaros_molten_seed : public SpellScript
{
    PrepareSpellScript(spell_ragnaros_molten_seed);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject const* target) { return target->GetEntry() != NPC_MOLTEN_SEED; });
        if (targets.empty())
            return;

        targets.sort(Acore::ObjectDistanceOrderPred(GetCaster()));
        targets.resize(1);
    }

    void HandleScript(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
        GetHitUnit()->CastSpell(GetCaster(), static_cast<uint32>(GetEffectValue()), true);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_ragnaros_molten_seed::FilterTargets, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENTRY);
        OnEffectHitTarget += SpellEffectFn(spell_ragnaros_molten_seed::HandleScript, EFFECT_0,
            SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 98498, 100579, 100580, 100581 - Molten Seed: it begins to grow
class spell_ragnaros_molten_seed_dummy : public SpellScript
{
    PrepareSpellScript(spell_ragnaros_molten_seed_dummy);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MOLTEN_SEED_VISUAL });
    }

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        // Two seeds may fall close to each other
        Creature* seed = GetHitCreature();
        if (seed && seed->GetEntry() == NPC_MOLTEN_ELEMENTAL && seed->IsImmuneToPC() &&
            !HasDifficultyAura(seed, SPELL_MOLTEN_SEED_VISUAL))
            seed->CastSpell(seed, SPELL_MOLTEN_SEED_VISUAL, true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_ragnaros_molten_seed_dummy::HandleDummy, EFFECT_1,
            SPELL_EFFECT_DUMMY);
    }
};

// 98520, 100887, 100888, 100889 - Molten Seed: after ten seconds it blows up, and an elemental comes out
class spell_ragnaros_molten_seed_visual : public AuraScript
{
    PrepareAuraScript(spell_ragnaros_molten_seed_visual);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MOLTEN_POWER, SPELL_MOLTEN_INFERNO, SPELL_NO_CRITICAL_STRIKES });
    }

    void HandlePeriodic(AuraEffect const* aurEff)
    {
        // Makes the other elementals near it stronger
        if (static_cast<int32>(aurEff->GetTickNumber()) == aurEff->GetTotalTicks())
            GetTarget()->CastSpell(GetTarget(), SPELL_MOLTEN_POWER, true);
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Creature* elemental = GetTarget()->ToCreature();
        if (!elemental || GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_EXPIRE)
            return;

        elemental->RemoveAurasDueToSpell(SPELL_INVIS_PRE_VISUAL_SEED);
        elemental->SetImmuneToPC(false);
        elemental->CastSpell(elemental, SPELL_MOLTEN_INFERNO, true);
        elemental->m_Events.AddEventAtOffset([elemental]() { GoForSummoner(elemental); }, 1s);
    }

    static void GoForSummoner(Creature* elemental)
    {
        if (!elemental->IsAlive() || !elemental->IsAIEnabled)
            return;

        elemental->CastSpell(elemental, SPELL_NO_CRITICAL_STRIKES, true);
        elemental->SetReactState(REACT_AGGRESSIVE);
        elemental->AI()->DoZoneInCombat();
        if (TempSummon* summon = elemental->ToTempSummon())
            if (Unit* summoner = ObjectAccessor::GetUnit(*elemental, summon->GetSummonerGUID()))
                if (summoner->IsAlive() && elemental->IsValidAttackTarget(summoner))
                    elemental->GetThreatMgr().AddThreat(summoner, 1000.0f, nullptr, true, true);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_ragnaros_molten_seed_visual::HandlePeriodic, EFFECT_0,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_ragnaros_molten_seed_visual::HandleRemove, EFFECT_0,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
    }
};

// 98518, 100252, 100253, 100254 - Molten Inferno: less damage farther away
class spell_ragnaros_molten_inferno : public SpellScript
{
    PrepareSpellScript(spell_ragnaros_molten_inferno);

    void HandleFalloff(SpellEffIndex /*effIndex*/)
    {
        float const divisor = GetCaster()->GetExactDist2d(GetHitUnit()) / 5.0f;
        if (divisor > 1.0f)
            SetHitDamage(static_cast<int32>(GetHitDamage() / divisor));
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_ragnaros_molten_inferno::HandleFalloff, EFFECT_0,
            SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

// 99171, 100172, 100173, 100174 - Engulfing Flames: a third of the platform, the value says which
class spell_ragnaros_engulfing_flames : public SpellScript
{
    PrepareSpellScript(spell_ragnaros_engulfing_flames);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        for (FlameLane const& lane : FlameLanes)
            if (!ValidateSpellInfo({ lane.Visual, lane.Damage }))
                return false;
        return true;
    }

    void HandleScript(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
        Unit* target = GetHitUnit();
        std::size_t const index = static_cast<std::size_t>(std::max(GetEffectValue(), 0));
        FlameLane const& lane = FlameLanes[std::min(index, FlameLanes.size() - 1)];
        target->CastSpell(target, lane.Visual, true);

        if (!HasDifficultyAura(target, SPELL_WORLD_IN_FLAMES))
        {
            target->CastSpell(target, lane.Damage, false);
            return;
        }

        // World in Flames: the next lane comes just when this cast would end, and would break it off
        SpellInfo const* damage = sSpellMgr->AssertSpellInfo(lane.Damage);
        target->m_Events.AddEventAtOffset([target, spellId = lane.Damage]()
        {
            if (target->IsAlive() && target->IsInCombat())
                target->CastSpell(target, spellId, true);
        }, Milliseconds(damage->CalcCastTime()));
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_ragnaros_engulfing_flames::HandleScript, EFFECT_0,
            SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 100171, 100190 - World in Flames: never the same third twice in a row
class spell_ragnaros_world_in_flames : public AuraScript
{
    PrepareAuraScript(spell_ragnaros_world_in_flames);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_ENGULFING_FLAMES });
    }

    bool Load() override
    {
        _lane = urand(0, FlameLanes.size() - 1);
        return true;
    }

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        PreventDefaultAction();
        _lane = (_lane + urand(1, FlameLanes.size() - 1)) % FlameLanes.size();
        GetTarget()->CastSpell(GetTarget(), SPELL_ENGULFING_FLAMES, CastSpellExtraArgs(true).AddSpellBP0(_lane));
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_ragnaros_world_in_flames::HandlePeriodic, EFFECT_0,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }

    uint32 _lane = 0;
};

// 100460, 100981, 100982, 100983 - Blazing Heat: tells the player
class spell_ragnaros_blazing_heat_script : public SpellScript
{
    PrepareSpellScript(spell_ragnaros_blazing_heat_script);

    void HandleScript(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
        if (Creature* scion = GetCaster()->ToCreature())
            if (scion->IsAIEnabled)
                scion->AI()->Talk(SAY_ANNOUNCE_BLAZING_HEAT, GetHitUnit());
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_ragnaros_blazing_heat_script::HandleScript, EFFECT_1,
            SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 99125 - Blazing Heat: leaves a fire behind where there is none yet
class spell_ragnaros_blazing_heat_aoe : public SpellScript
{
    PrepareSpellScript(spell_ragnaros_blazing_heat_aoe);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_BLAZING_HEAT_SUMMON });
    }

    void CountTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject const* target) { return target->GetEntry() != NPC_BLAZING_HEAT; });
        _fireNear = !targets.empty();
    }

    void Summon()
    {
        if (!_fireNear)
            GetCaster()->CastSpell(GetCaster()->GetPosition(), SPELL_BLAZING_HEAT_SUMMON, true);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_ragnaros_blazing_heat_aoe::CountTargets,
            EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
        AfterCast += SpellCastFn(spell_ragnaros_blazing_heat_aoe::Summon);
    }

    bool _fireNear = false;
};

// 99279 - Living Meteor: it has caught somebody
class spell_ragnaros_living_meteor_aoe : public SpellScript
{
    PrepareSpellScript(spell_ragnaros_living_meteor_aoe);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_METEOR_IMPACT, SPELL_LIVING_METEOR_TRIGGERED, SPELL_COMBUSTIBLE });
    }

    void HandleImpact()
    {
        // Once, however many stand there
        if (_caught)
            return;

        _caught = true;
        Unit* meteor = GetCaster();
        meteor->CastSpell(meteor, SPELL_METEOR_IMPACT, true);
        meteor->CastSpell(meteor, SPELL_LIVING_METEOR_TRIGGERED, true);
        RemoveDifficultyAura(meteor, SPELL_COMBUSTIBLE);

        if (Creature* creature = meteor->ToCreature())
            if (creature->IsAIEnabled)
                creature->AI()->DoAction(ACTION_IMPACT_TRIGGERED);
    }

    void Register() override
    {
        AfterHit += SpellHitFn(spell_ragnaros_living_meteor_aoe::HandleImpact);
    }

    bool _caught = false;
};

// 99849 - Fixate
class spell_ragnaros_fixate : public AuraScript
{
    PrepareAuraScript(spell_ragnaros_fixate);

    void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (Unit* caster = GetCaster())
            caster->GetThreatMgr().FixateTarget(GetTarget());
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Unit* caster = GetCaster();
        if (!caster)
            return;

        caster->GetThreatMgr().ClearFixate();

        AuraRemoveMode const mode = GetTargetApplication()->GetRemoveMode();
        if (mode != AURA_REMOVE_BY_DEATH && mode != AURA_REMOVE_BY_EXPIRE)
            return;

        if (Creature* meteor = caster->ToCreature())
            if (meteor->IsAIEnabled)
                meteor->AI()->DoAction(ACTION_FIXATED_TARGET_DIED);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_ragnaros_fixate::HandleApply, EFFECT_0, SPELL_AURA_DUMMY,
            AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_ragnaros_fixate::HandleRemove, EFFECT_0, SPELL_AURA_DUMMY,
            AURA_EFFECT_HANDLE_REAL);
    }
};

// 99296, 100282, 100283, 100284 - Combustible: hunts while it lasts, a hit throws the meteor back
class spell_ragnaros_combustible : public AuraScript
{
    PrepareAuraScript(spell_ragnaros_combustible);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_COMBUSTION, SPELL_LIVING_METEOR_SEARCHER, SPELL_LIVING_METEOR_SPEED_STACKER,
            SPELL_LIVING_METEOR_SPEED });
    }

    void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Unit* target = GetTarget();
        target->CastSpell(target, SPELL_LIVING_METEOR_SEARCHER, true);
        target->CastSpell(target, SPELL_LIVING_METEOR_SPEED_STACKER, true);
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        for (uint32 const spellId : { SPELL_LIVING_METEOR_SEARCHER, SPELL_LIVING_METEOR_SPEED_STACKER,
            SPELL_LIVING_METEOR_SPEED })
            RemoveDifficultyAura(GetTarget(), spellId);
    }

    bool CheckProc(ProcEventInfo& eventInfo)
    {
        return eventInfo.GetActor() && eventInfo.GetActor() != GetTarget();
    }

    void HandleProc(AuraEffect const* /*aurEff*/, ProcEventInfo& eventInfo)
    {
        PreventDefaultAction();
        Unit* target = GetTarget();
        // First: it ends the chase, and would end the flight as well
        if (Creature* meteor = target->ToCreature())
            if (meteor->IsAIEnabled)
                meteor->AI()->DoAction(ACTION_COMBUSTION_TRIGGERED);

        target->CastSpell(eventInfo.GetActor(), SPELL_COMBUSTION, true);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_ragnaros_combustible::HandleApply, EFFECT_0,
            SPELL_AURA_PROC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_ragnaros_combustible::HandleRemove, EFFECT_0,
            SPELL_AURA_PROC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
        DoCheckProc += AuraCheckProcFn(spell_ragnaros_combustible::CheckProc);
        OnEffectProc += AuraEffectProcFn(spell_ragnaros_combustible::HandleProc, EFFECT_0,
            SPELL_AURA_PROC_TRIGGER_SPELL);
    }
};

// 99430 - Death: normal mode, he sinks into the lava
class spell_ragnaros_death : public SpellScript
{
    PrepareSpellScript(spell_ragnaros_death);

    void HandleScript(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
        Unit* target = GetHitUnit();
        target->RemoveAppliedAuras([target](AuraApplication const* aurApp)
        {
            return aurApp->GetBase()->GetCasterGUID() != target->GetGUID();
        });
        target->RemoveAurasDueToSpell(SPELL_BASE_VISUAL);
        target->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_ragnaros_death::HandleScript, EFFECT_1, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 99399, 101238, 101239, 101240 - Burning Wound: every stack makes the blast of the tank's own hits stronger
class spell_ragnaros_burning_wound : public AuraScript
{
    PrepareAuraScript(spell_ragnaros_burning_wound);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_BURNING_BLAST });
    }

    void HandleProc(AuraEffect const* aurEff, ProcEventInfo& eventInfo)
    {
        PreventDefaultAction();
        Unit* target = GetTarget();
        Unit* victim = eventInfo.GetProcTarget();
        if (!victim)
            return;

        int32 damage = sSpellMgr->AssertSpellInfo(SPELL_BURNING_BLAST)->Effects[EFFECT_0].CalcValue(target);
        AddPct(damage, GetStackAmount() * 10);
        target->CastSpell(victim, SPELL_BURNING_BLAST, CastSpellExtraArgs(aurEff).AddSpellBP0(damage));
    }

    void Register() override
    {
        OnEffectProc += AuraEffectProcFn(spell_ragnaros_burning_wound::HandleProc, EFFECT_1,
            SPELL_AURA_PROC_TRIGGER_SPELL);
    }
};

// 100628 - Empowered Sulfuras
class spell_ragnaros_empowered_sulfuras : public AuraScript
{
    PrepareAuraScript(spell_ragnaros_empowered_sulfuras);

    void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        GetTarget()->SetVirtualItem(0, ITEM_SULFURAS_EMPOWERED);
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        GetTarget()->SetVirtualItem(0, ITEM_SULFURAS);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_ragnaros_empowered_sulfuras::HandleApply, EFFECT_0,
            SPELL_AURA_PROC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_ragnaros_empowered_sulfuras::HandleRemove, EFFECT_0,
            SPELL_AURA_PROC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
    }
};

// 100604, 100997 - Empower Sulfuras
class spell_ragnaros_empower_sulfuras : public SpellScript
{
    PrepareSpellScript(spell_ragnaros_empower_sulfuras);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_EMPOWER_SULFURAS_PERIODIC });
    }

    void HandleAfterCast()
    {
        GetCaster()->CastSpell(GetCaster(), SPELL_EMPOWER_SULFURAS_PERIODIC, true);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_ragnaros_empower_sulfuras::HandleAfterCast);
    }
};

// 100605 - Empower Sulfuras: the fires around the platform give him their strength, for the eye only
class spell_ragnaros_empower_sulfuras_periodic : public AuraScript
{
    PrepareAuraScript(spell_ragnaros_empower_sulfuras_periodic);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_EMPOWER_SULFURAS_MISSILE });
    }

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        if (roll_chance_i(25))
            GetTarget()->CastSpell(GetTarget(), SPELL_EMPOWER_SULFURAS_MISSILE, true);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_ragnaros_empower_sulfuras_periodic::HandlePeriodic, EFFECT_0,
            SPELL_AURA_PERIODIC_DUMMY);
    }
};

// 100653, 101237 - Entrapping Roots: they have caught him, once
class spell_ragnaros_entrapping_roots_aura : public SpellScript
{
    PrepareSpellScript(spell_ragnaros_entrapping_roots_aura);

    void HandleHit(SpellEffIndex /*effIndex*/)
    {
        Creature* roots = GetCaster()->ToCreature();
        if (!roots)
            return;

        roots->RemoveAllAuras();
        roots->DespawnOrUnsummon(2500ms);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_ragnaros_entrapping_roots_aura::HandleHit, EFFECT_0,
            SPELL_EFFECT_APPLY_AURA);
    }
};

// 100691, 101016 - Dreadflame: at first every 40 seconds, in the end every 5
class spell_ragnaros_dreadflame : public AuraScript
{
    PrepareAuraScript(spell_ragnaros_dreadflame);

    void HandlePeriodic(AuraEffect const* aurEff)
    {
        if (--_ticksUntilCast)
            return;

        Creature* target = GetTarget()->ToCreature();
        if (target && target->IsAIEnabled)
            target->AI()->SetData(DATA_CAST_DREADFLAMES, target->GetMap()->Is25ManRaid() ? 5 : 2);

        _ticksUntilCast = LongestPause - std::min(aurEff->GetTickNumber() / 2, LongestPause - 1);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_ragnaros_dreadflame::HandlePeriodic, EFFECT_0,
            SPELL_AURA_PERIODIC_DUMMY);
    }

    static uint32 constexpr LongestPause = 9;
    uint32 _ticksUntilCast = 1;
};

npc_ragnaros_dreadflame* GetFlames(Unit* unit)
{
    Creature* creature = unit->ToCreature();
    return creature && creature->IsAIEnabled ? CAST_AI(npc_ragnaros_dreadflame, creature->AI()) : nullptr;
}

// 100966 - Dreadflame Control Aura: hurts who stands in the fire
class spell_ragnaros_dreadflame_control_aura_damage : public SpellScript
{
    PrepareSpellScript(spell_ragnaros_dreadflame_control_aura_damage);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DREADFLAME_DAMAGE });
    }

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        npc_ragnaros_dreadflame const* flames = GetFlames(GetCaster());
        targets.remove_if([flames](WorldObject const* target)
        {
            Unit const* unit = target->ToUnit();
            return !flames || !unit || !flames->IsInFlames(unit);
        });
    }

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        GetCaster()->CastSpell(GetHitUnit(), SPELL_DREADFLAME_DAMAGE, true);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(
            spell_ragnaros_dreadflame_control_aura_damage::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
        OnEffectHitTarget += SpellEffectFn(spell_ragnaros_dreadflame_control_aura_damage::HandleDummy, EFFECT_0,
            SPELL_EFFECT_DUMMY);
    }
};

// 100906 - Dreadflame Control Aura: a flame has come down
class spell_ragnaros_dreadflame_control_aura_spawn : public SpellScript
{
    PrepareSpellScript(spell_ragnaros_dreadflame_control_aura_spawn);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DREADFLAME_GROUND });
    }

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        Creature* spawn = GetHitCreature();
        if (!spawn || spawn->GetEntry() != NPC_DREADFLAME_SPAWN)
            return;

        if (npc_ragnaros_dreadflame* flames = GetFlames(GetCaster()))
            if (std::optional<uint32> const cell = GetCellAt(spawn->GetPosition()))
                flames->Burn(*cell);
        spawn->DespawnOrUnsummon();
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_ragnaros_dreadflame_control_aura_spawn::HandleDummy, EFFECT_0,
            SPELL_EFFECT_DUMMY);
    }
};

// 100695 - Dreadflame Control Aura: the fire spreads
class spell_ragnaros_dreadflame_control_aura_spread : public AuraScript
{
    PrepareAuraScript(spell_ragnaros_dreadflame_control_aura_spread);

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        if (npc_ragnaros_dreadflame* flames = GetFlames(GetTarget()))
            flames->Spread();
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_ragnaros_dreadflame_control_aura_spread::HandlePeriodic,
            EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
    }
};

// 100823 - Dreadflame Control Aura: who carries the water of a Cloudburst puts the fire out
class spell_ragnaros_dreadflame_control_aura_deluge : public SpellScript
{
    PrepareSpellScript(spell_ragnaros_dreadflame_control_aura_deluge);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DELUGE, SPELL_DELUGE_TRIGGERED });
    }

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject const* target)
        {
            Unit const* unit = target->ToUnit();
            return !unit || !unit->HasAura(SPELL_DELUGE);
        });
    }

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        if (npc_ragnaros_dreadflame* flames = GetFlames(GetCaster()))
            flames->PutOutAround(GetHitUnit());
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(
            spell_ragnaros_dreadflame_control_aura_deluge::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
        OnEffectHitTarget += SpellEffectFn(spell_ragnaros_dreadflame_control_aura_deluge::HandleDummy, EFFECT_0,
            SPELL_EFFECT_DUMMY);
    }
};

// 100503 - Breadth of Frost: takes Superheated away
class spell_ragnaros_breadth_of_frost : public SpellScript
{
    PrepareSpellScript(spell_ragnaros_breadth_of_frost);

    void HandleScript(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
        RemoveDifficultyAura(GetHitUnit(), SPELL_SUPERHEATED_DAMAGE);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_ragnaros_breadth_of_frost::HandleScript, EFFECT_1,
            SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 100594, 100915 - Superheated: not in the Breadth of Frost
class spell_ragnaros_superheated : public SpellScript
{
    PrepareSpellScript(spell_ragnaros_superheated);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject const* target)
        {
            Unit const* unit = target->ToUnit();
            return !unit || unit->HasAura(SPELL_BREADTH_OF_FROST_AURA);
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_ragnaros_superheated::FilterTargets, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENEMY);
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_ragnaros_superheated::FilterTargets, EFFECT_1,
            TARGET_UNIT_SRC_AREA_ENEMY);
    }
};
}

void AddSC_boss_ragnaros_firelands()
{
    using namespace Firelands;
    using namespace Firelands::Ragnaros;

    RegisterFirelandsCreatureAI(boss_ragnaros_firelands);
    RegisterFirelandsCreatureAI(npc_ragnaros_son_of_flame);
    RegisterFirelandsCreatureAI(npc_ragnaros_lava_scion);
    RegisterFirelandsCreatureAI(npc_ragnaros_living_meteor);
    RegisterFirelandsCreatureAI(npc_ragnaros_archdruid);
    RegisterFirelandsCreatureAI(npc_ragnaros_dreadflame);
    RegisterFirelandsCreatureAI(npc_ragnaros_cloudburst);

    RegisterSpellScriptWithArgs(spell_ragnaros_cast_effect_value, "spell_ragnaros_wrath_of_ragnaros");
    RegisterSpellScriptWithArgs(spell_ragnaros_cast_effect_value, "spell_ragnaros_magma_trap");
    RegisterSpellScriptWithArgs(spell_ragnaros_cast_effect_value, "spell_ragnaros_living_meteor");
    RegisterSpellScriptWithArgs(spell_ragnaros_cast_effect_value, "spell_ragnaros_blazing_heat");
    RegisterSpellScriptWithArgs(spell_ragnaros_cast_effect_value, "spell_ragnaros_cloudburst");
    RegisterSpellScriptWithArgs(spell_ragnaros_target_casts_effect_value, "spell_ragnaros_breadth_of_frost_trigger");
    RegisterSpellScriptWithArgs(spell_ragnaros_target_casts_effect_value, "spell_ragnaros_entrapping_roots");
    RegisterSpellAndAuraScriptPair(spell_ragnaros_submerge, spell_ragnaros_submerge_aura);
    RegisterSpellScript(spell_ragnaros_magma_trap_missile);
    RegisterSpellScript(spell_ragnaros_magma_trap_periodic);
    RegisterSpellScript(spell_ragnaros_sulfuras_smash);
    RegisterSpellScript(spell_ragnaros_splitting_blow);
    RegisterSpellScript(spell_ragnaros_splitting_blow_script);
    RegisterSpellScript(spell_ragnaros_invoke_sons);
    RegisterSpellScript(spell_ragnaros_invoke_sons_script);
    RegisterSpellScript(spell_ragnaros_burning_speed);
    RegisterSpellScript(spell_ragnaros_molten_seed);
    RegisterSpellScript(spell_ragnaros_molten_seed_dummy);
    RegisterSpellScript(spell_ragnaros_molten_seed_visual);
    RegisterSpellScript(spell_ragnaros_molten_inferno);
    RegisterSpellScript(spell_ragnaros_engulfing_flames);
    RegisterSpellScript(spell_ragnaros_world_in_flames);
    RegisterSpellScript(spell_ragnaros_blazing_heat_script);
    RegisterSpellScript(spell_ragnaros_blazing_heat_aoe);
    RegisterSpellScript(spell_ragnaros_living_meteor_aoe);
    RegisterSpellScript(spell_ragnaros_fixate);
    RegisterSpellScript(spell_ragnaros_combustible);
    RegisterSpellScript(spell_ragnaros_death);
    RegisterSpellScript(spell_ragnaros_burning_wound);
    RegisterSpellScript(spell_ragnaros_empowered_sulfuras);
    RegisterSpellScript(spell_ragnaros_empower_sulfuras);
    RegisterSpellScript(spell_ragnaros_empower_sulfuras_periodic);
    RegisterSpellScript(spell_ragnaros_entrapping_roots_aura);
    RegisterSpellScript(spell_ragnaros_dreadflame);
    RegisterSpellScript(spell_ragnaros_dreadflame_control_aura_damage);
    RegisterSpellScript(spell_ragnaros_dreadflame_control_aura_spawn);
    RegisterSpellScript(spell_ragnaros_dreadflame_control_aura_spread);
    RegisterSpellScript(spell_ragnaros_dreadflame_control_aura_deluge);
    RegisterSpellScript(spell_ragnaros_breadth_of_frost);
    RegisterSpellScript(spell_ragnaros_superheated);
}
