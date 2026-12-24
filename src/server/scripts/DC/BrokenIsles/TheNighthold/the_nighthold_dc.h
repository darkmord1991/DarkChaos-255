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
 * The Nighthold (map 1530): ids, the instance AI factory and the small helpers the files of the raid share.
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/TheNighthold/ at 9fa16d1ff). LegionCore is GPL-2.0-or-later.
 *
 * Four difficulties: 10, 25, 10 heroic, 25 heroic. They have the values of Legion's Normal and Heroic; what only its
 * Mythic or its Raid Finder has is not ported. Spells whose numbers differ have one id per difficulty
 * (spelldifficulty_dbc): a cast of the Legion id picks the right one, whatever looks at an aura asks for the running id
 * (SpellFor, HasAuraFor and the other general helpers of the Siege of Orgrimmar's header, which this raid uses).
 *
 * Legion's ground effects (AreaTriggers) do not exist in 3.3.5. Here they are zones the boss script watches
 * (NightholdBossAI::AddZone): a mark on the ground with the look of a spell and an end of its own.
 */

#ifndef DEF_THE_NIGHTHOLD_DC_H
#define DEF_THE_NIGHTHOLD_DC_H

#include "DC/Pandaria/SiegeOfOrgrimmar/siege_of_orgrimmar_dc.h"
#include "DC/Pandaria/pandaria_script_helpers.h"
#include "MoveSplineInit.h"
#include "ObjectAccessor.h"
#include "ScriptedGossip.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"

namespace Nighthold
{
#define NightholdScriptName "instance_the_nighthold"
constexpr char const* DataHeader = "NH";

uint32 const EncounterCount = 10;
uint32 const MapNighthold = 1530;

enum NightholdDataTypes
{
    // Encounters, in the order of the raid. 3 to 7 can be fought in any order.
    DATA_SKORPYRON              = 0,
    DATA_ANOMALY                = 1,
    DATA_TRILLIAX               = 2,
    DATA_ALURIEL                = 3,
    DATA_ETRAEUS                = 4,
    DATA_TELARN                 = 5,
    DATA_KROSUS                 = 6,
    DATA_TICHONDRIUS            = 7,
    DATA_ELISANDE               = 8,
    DATA_GULDAN                 = 9,

    // GetData / SetData, saved. NOT_STARTED, IN_PROGRESS or DONE where nothing else is said. A new event takes the next
    // free number and never moves the others, or the saves of running raids turn wrong.
    DATA_EVENT_FIRST            = 100,
    DATA_TORM_EVENT             = 100,          // DONE: Torm is dead, the door to the Anomaly is open
    DATA_KROSUS_EVENT           = 101,          // DONE: the three warlocks are dead, Krosus rises out of the sea
    DATA_GATE_EVENT             = 102,          // DONE: the raid has come up into the courtyard
    DATA_EVENT_END              = 110,

    // Creatures: FindCreature(instance, DATA_...). Only those who stand there once.
    DATA_TORM                   = 200,
    DATA_THALYSSRA              = 201,          // the one on the way in
    DATA_THALYSSRA_CATACOMBS    = 202,
    DATA_SLUDGERAX              = 203,
    DATA_BELERON                = 204,
    DATA_XIV                    = 205,
    DATA_PHARAMERE              = 206,
    DATA_IMAGE_OF_KHADGAR       = 207,          // on the Shattered Walkway, after Krosus

    // Gameobjects: FindObject(instance, DATA_...)
    DATA_WALKWAY_1              = 300,          // Krosus' bridge, in the order in which it breaks
    DATA_WALKWAY_2              = 301,
    DATA_WALKWAY_3              = 302,
    DATA_WALKWAY_4              = 303,
    DATA_DOME                   = 304,          // the picture of the sky over Etraeus
    DATA_GULDAN_PLATFORM        = 305,
    DATA_EYE_OF_AMANTHUL        = 306,
    DATA_STATUE_1               = 307,
    DATA_STATUE_2               = 308,
    DATA_STATUE_3               = 309,
    DATA_STATUE_4               = 310
};

uint32 const PERSIST_DATA_COUNT = DATA_EVENT_END - DATA_EVENT_FIRST;

enum NightholdActions
{
    ACTION_START                = 1,
    ACTION_RESET                = 2,
    ACTION_STOP                 = 3,
    ACTION_1                    = 11,           // the meaning stands in the file of the boss
    ACTION_2                    = 12,
    ACTION_3                    = 13,
    ACTION_4                    = 14,
    ACTION_5                    = 15,
    ACTION_6                    = 16
};

enum NightholdCreatures : uint32
{
    // The ways
    NPC_THALYSSRA               = 110791,
    NPC_KHADGAR_ESCORT          = 110792,
    NPC_KIRIN_TOR_GUARDIAN_1    = 113605,
    NPC_KIRIN_TOR_GUARDIAN_2    = 113608,
    NPC_TORM                    = 115914,
    NPC_TELEPORTER_WAY_IN       = 116819,
    NPC_TELEPORTER_COURTYARD    = 116820,
    NPC_TELEPORTER_SPIRE        = 116662,
    NPC_TELEPORTER_ELISANDE     = 116667,
    NPC_TELEPORTER_DWELLING     = 116670,
    NPC_NIGHTHOLD_CITIZEN       = 112660,

    // Skorpyron
    NPC_SKORPYRON               = 102263,
    NPC_CRYSTALLINE_SCORPID     = 103217,
    NPC_VOLATILE_SCORPID        = 103224,
    NPC_CRYSTALLINE_SHARD       = 103209,

    // Chronomatic Anomaly
    NPC_CHRONOMATIC_ANOMALY     = 104415,
    NPC_FRAGMENTED_TIME         = 114671,
    NPC_WANING_TIME_PARTICLE    = 104676,

    // Trilliax
    NPC_TRILLIAX                = 104288,
    NPC_SLUDGERAX               = 112255,
    NPC_PUTRID_SLUDGE           = 112251,
    NPC_SCRUBBER                = 104596,

    // Spellblade Aluriel
    NPC_ALURIEL                 = 104881,
    NPC_ALURIEL_IMAGE           = 107980,
    NPC_MARK_OF_FROST           = 107694,
    NPC_ICY_ENCHANTMENT         = 107237,
    NPC_SEARING_BRAND           = 107584,
    NPC_FIERY_ENCHANTMENT       = 107285,
    NPC_ARCANE_ORB              = 107510,
    NPC_ARCANE_ENCHANTMENT      = 107287,
    NPC_ICE_SHARDS              = 107592,

    // Star Augur Etraeus
    NPC_ETRAEUS                 = 103758,
    NPC_THING_THAT_SHOULD_NOT_BE = 104880,

    // High Botanist Tel'arn
    NPC_TELARN                  = 104528,
    NPC_SOLARIST_TELARN         = 109038,
    NPC_ARCANIST_TELARN         = 109040,
    NPC_NATURALIST_TELARN       = 109041,
    NPC_PARASITIC_LASHER        = 109075,
    NPC_TOXIC_SPORE             = 110125,
    NPC_PLASMA_SPHERE           = 109804,

    // Krosus
    NPC_KROSUS                  = 101002,
    NPC_KROSUS_BEAM             = 103725,
    NPC_BURNING_EMBER           = 104262,
    NPC_IMAGE_OF_KHADGAR        = 110677,
    NPC_BELERON                 = 111225,
    NPC_XIV                     = 111226,
    NPC_PHARAMERE               = 111227,
    NPC_FIERY_CORE              = 111581,

    // Tichondrius
    NPC_TICHONDRIUS             = 103685,
    NPC_TAINTED_BLOOD           = 108934,
    NPC_FEL_SPIRE               = 108625,
    NPC_CARRION_NIGHTMARE       = 108739,
    NPC_PHANTASMAL_BLOODFANG    = 104326,
    NPC_FELSWORN_SPELLGUARD     = 108591,
    NPC_SIGHTLESS_WATCHER       = 108593,

    // Grand Magistrix Elisande
    NPC_ELISANDE                = 106643,
    NPC_THE_NIGHTWELL_TOP       = 115683,
    NPC_ECHO_RING               = 105364,
    NPC_ECHO_SINGULARITY        = 105622,
    NPC_ECHO_ORB                = 106680,
    NPC_ARCANETIC_RING          = 105315,
    NPC_RECURSIVE_ELEMENTAL     = 105299,
    NPC_EXPEDIENT_ELEMENTAL     = 105301,
    NPC_EPOCHERIC_ORB           = 107754,

    // Gul'dan
    NPC_GULDAN                  = 104154,
    NPC_EYE_OF_GULDAN           = 105630,
    NPC_EMPOWERED_EYE_OF_GULDAN = 106545,
    NPC_KURAZMAL                = 104537,
    NPC_VETHRIZ                 = 104536,
    NPC_DZORYKX                 = 104534,
    NPC_KHADGAR                 = 106522,
    NPC_ILLIDAN                 = 116146,
    NPC_ILLIDAN_CRYSTAL         = 114437
};

enum NightholdGameObjects : uint32
{
    GO_SKORPYRON_ROOM           = 252105,
    GO_SKORPYRON_EXIT           = 252103,
    GO_NIGHTWELL_DOOR           = 251519,       // behind Torm
    GO_ANOMALY_ROOM             = 252349,
    GO_ANOMALY_EXIT             = 252348,
    GO_TRILLIAX_ROOM_1          = 251397,
    GO_TRILLIAX_ROOM_2          = 251398,
    GO_TRILLIAX_EXIT            = 250243,
    GO_COURTYARD_GATE           = 254241,
    GO_SEALED_DOOR              = 254240,       // from the way in to the courtyard's teleporter
    GO_ETRAEUS_ROOM             = 248932,
    GO_ETRAEUS_DOME             = 251401,
    GO_ETRAEUS_DOME_WALL        = 252435,
    GO_TELARN_ROOM_LEFT         = 251833,
    GO_TELARN_ROOM_RIGHT        = 251832,
    GO_TICHONDRIUS_BALCONY      = 253178,
    GO_TICHONDRIUS_ROOM_1       = 251686,
    GO_TICHONDRIUS_ROOM_2       = 251687,
    GO_TICHONDRIUS_ROOM_3       = 253923,
    GO_TICHONDRIUS_ROOM_4       = 253924,
    GO_ELISANDE_ROOM_1          = 251612,
    GO_ELISANDE_ROOM_2          = 252315,
    GO_ELISANDE_ROOM_3          = 252316,

    GO_WALKWAY_1                = 247972,
    GO_WALKWAY_2                = 247971,
    GO_WALKWAY_3                = 247973,
    GO_WALKWAY_4                = 247970,
    GO_KROSUS_CHEST             = 248513,
    GO_NIGHTWELL_LIGHT          = 8149909,

    GO_GULDAN_PLATFORM          = 253462,
    GO_EYE_OF_AMANTHUL          = 252318,
    GO_STATUE_1                 = 252319,
    GO_STATUE_2                 = 251988,
    GO_STATUE_3                 = 252320,
    GO_STATUE_4                 = 252321
};

// Where the raid is brought to (graveyards and teleporters of the instance in Legion).
Position const EntrancePos      = { -149.19f, 3531.72f, -253.88f, 5.494f };
Position const SkorpyronPos     = {  111.40f, 3423.64f, -250.15f, 2.170f };
Position const AnomalyPos       = {  271.90f, 3023.26f, -224.86f, 1.646f };
Position const CatacombsPos     = {  455.47f, 3378.57f,   47.50f, 3.377f };
Position const CourtyardPos     = {  557.75f, 3410.83f,  109.56f, 3.865f };
Position const WalkwayPos       = {  -20.50f, 2843.50f,    3.33f, 3.665f };
Position const WalkwayTopPos    = {  122.20f, 2974.00f,  109.40f, 0.785f };
Position const NightspirePos    = {  356.36f, 3284.64f,  142.01f, 2.387f };
Position const ElisandePos      = {  362.21f, 3056.37f,  216.16f, 2.400f };
Position const DwellingPos      = {  332.77f, 3084.27f,  289.41f, 2.230f };
Position const GuldanPos        = {  237.73f, 3132.10f,  465.85f, 0.122f };

template <class AI, class T>
inline AI* GetNightholdAI(T* obj)
{
    return GetInstanceAI<AI>(obj, NightholdScriptName);
}

#define RegisterNightholdCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetNightholdAI)
#define RegisterNightholdGameObjectAI(ai_name) RegisterGameObjectAIWithFactory(ai_name, GetNightholdAI)
}

namespace DCNighthold
{
using namespace DCPandariaSoO;

// The numbers of the raid's spells are final Legion numbers against players of about 4,000,000 health. The data brings
// direct and periodic damage to a level 255 player (103,259 health in the reference curve). Numbers that lie in dummy
// effects or in the script are brought down here. Not for DCPandariaSoO::Scaled: that one is for Pandaria's numbers.
float const LegionDamageScale = 0.0258f;

inline int32 LegionAmount(float value)
{
    return int32(value * LegionDamageScale);
}

inline float RandomAngle()
{
    return frand(0.0f, 2.0f * float(M_PI));
}

// Players in the instance who are no game masters, dead or alive. Legion counts its targets by the size of the raid.
inline uint32 RaidSize(Map* map)
{
    uint32 count = 0;
    for (auto const& ref : map->GetPlayers())
        if (Player* player = ref.GetSource())
            if (!player->IsGameMaster())
                ++count;

    return count;
}

// One target for every so many players.
inline std::size_t OnePer(Map* map, uint32 players, uint32 atLeast = 1, uint32 atMost = 6)
{
    return std::clamp<uint32>(RaidSize(map) / players, atLeast, atMost);
}

// The damage of a spell on the running difficulty: its first direct hit, else the tick of its first periodic damage.
// Legion's spells do not always have it in their first effect.
inline int32 AmountOf(Unit const* caster, uint32 spellId)
{
    SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(SpellFor(caster, spellId));
    if (!spellInfo)
        return 0;

    for (SpellEffectInfo const& effect : spellInfo->Effects)
        if (effect.Effect == SPELL_EFFECT_SCHOOL_DAMAGE)
            return effect.CalcValue(caster);
    for (SpellEffectInfo const& effect : spellInfo->Effects)
        if (effect.ApplyAuraName == SPELL_AURA_PERIODIC_DAMAGE || effect.ApplyAuraName == SPELL_AURA_PERIODIC_LEECH)
            return effect.CalcValue(caster);

    return 0;
}

// That damage on one unit, without a cast. A bot loses at most the given part of its health.
inline void Strike(Unit* caster, Unit* victim, uint32 spellId, int32 botHealthPct = 30, float factor = 1.0f)
{
    StrikeFor(caster, victim, spellId, SpareBot(victim, int32(AmountOf(caster, spellId) * factor), botHealthPct));
}

// The effect of a spell on one player who stands in it: a hit for a spell with direct damage, the aura for all others.
// A bot, which does not step out of everything, never gets the aura of a damage: a hit of the same size that spares it.
inline void HurtIn(Unit* caster, Player* victim, uint32 spellId, int32 botHealthPct)
{
    SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(SpellFor(caster, spellId));
    if (!spellInfo)
        return;

    if (spellInfo->HasEffect(SPELL_EFFECT_SCHOOL_DAMAGE)
        || (IsBot(victim) && spellInfo->HasAura(SPELL_AURA_PERIODIC_DAMAGE)))
        Strike(caster, victim, spellId, botHealthPct);
    else
        HoldAura(caster, victim, spellId, 1500ms);
}

// Straight through the air. MovePoint searches a path even without generatePath and drags what flies low to the ground.
inline void FlyTo(Creature* creature, Position const& goal, float speed)
{
    Movement::MoveSplineInit init(creature);
    init.MoveTo(goal.GetPositionX(), goal.GetPositionY(), goal.GetPositionZ(), false);
    init.SetVelocity(speed);
    init.Launch();
}

// Pushes a player away from a place. A bot flies only a little: it does not find back to the ground it stood on.
inline void PushFrom(Position const& place, Player* player, float speedXY, float speedZ)
{
    float const factor = IsBot(player) ? 0.3f : 1.0f;
    player->KnockbackFrom(place.GetPositionX(), place.GetPositionY(), speedXY * factor, speedZ * factor);
}

inline void BringTo(Player* player, Position const& place, float spread = 3.0f)
{
    float const angle = RandomAngle();
    float const distance = frand(0.0f, spread);
    player->NearTeleportTo(place.GetPositionX() + distance * std::cos(angle),
        place.GetPositionY() + distance * std::sin(angle), place.GetPositionZ() + 0.5f, place.GetOrientation());
}

// The point dist yards from the centre along the angle, on the ground there. The centre's height if there is none near.
inline Position GroundPoint(WorldObject const* object, Position const& center, float dist, float angle)
{
    Position place = PointFrom(center, dist, angle);
    float const z = object->GetMapHeight(place.GetPositionX(), place.GetPositionY(), center.GetPositionZ() + 5.0f);
    if (std::abs(z - center.GetPositionZ()) < 15.0f)
        place.m_positionZ = z;

    return place;
}

// True if the place lies in front of the origin within the angle and the distance.
inline bool IsInCone(Position const& origin, float angle, float width, float dist, Position const& place)
{
    if (origin.GetExactDist2d(place) > dist)
        return false;

    float const diff = Position::NormalizeOrientation(origin.GetAngle(&place) - angle + float(M_PI)) - float(M_PI);
    return std::abs(diff) <= width / 2.0f;
}

// The base of the raid's bosses: the wipe check, the zones on the ground and the frame of a fight.
struct NightholdBossAI : public SoOBossAI
{
    NightholdBossAI(Creature* creature, uint32 bossId, Position const& center, float radius) :
        SoOBossAI(creature, bossId, center, radius), _boss(bossId)
    {
        // What the scheduler holds belongs to the fight and not to the next free moment: it runs while the boss casts.
        scheduler.ClearValidator();
    }

    void Reset() override
    {
        BossAI::Reset();
        _zones.clear();
        _zoneTime = 0;
        _fightTime = 0;
        _timeLimit = 0;
    }

    bool CanAIAttack(Unit const* target) const override
    {
        return target->IsWithinDist2d(&_center, _radius) && IsOnFloor(target);
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        if (IsFighting())
            instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        EndFight();
        BossAI::EnterEvadeMode(why);
    }

    void JustDied(Unit* killer) override
    {
        BossAI::JustDied(killer);
        EndFight();
    }

    void JustSummoned(Creature* summon) override
    {
        // Without the attack order of BossAI: most of the summons are marks and props.
        summons.Summon(summon);
    }

protected:
    // Everything of the fight that would stay on the players or in the room. Called at the end of every fight.
    virtual void CleanUp() { }

    bool IsFighting() const { return instance->GetBossState(_boss) == IN_PROGRESS; }

    // The raid is one tower: other halls lie above and below this one.
    bool IsOnFloor(Unit const* unit) const
    {
        return std::abs(unit->GetPositionZ() - _center.GetPositionZ()) < 70.0f;
    }

    std::vector<Player*> Fighters() const
    {
        std::vector<Player*> fighters = GetFighters(me->GetMap(), _center, _radius);
        std::erase_if(fighters, [this](Player* player) { return !IsOnFloor(player); });
        return fighters;
    }

    // True once every two seconds while the fight runs and nobody alive is left in the hall.
    bool IsAbandoned(uint32 diff)
    {
        _wipeTime += diff;
        if (_wipeTime < 2 * IN_MILLISECONDS)
            return false;

        _wipeTime = 0;
        for (Player* player : Fighters())
            if (!player->IsCharmed())
                return false;

        return true;
    }

    // What runs in every tick of a fight, also while the boss casts. False: UpdateAI has to end here.
    bool RunFight(uint32 diff)
    {
        scheduler.Update(diff);
        if (!UpdateVictim())
            return false;

        if (IsAbandoned(diff))
        {
            EnterEvadeMode(EVADE_REASON_NO_HOSTILES);
            return false;
        }

        _fightTime += diff;
        UpdateZones(diff);
        events.Update(diff);
        return me->IsAlive() && IsFighting();
    }

    // The events that are due, one after the other until one of them casts.
    void RunEvents()
    {
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            ExecuteEvent(eventId);
            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }
    }

    // True from the moment the raid's time is up. Bots have half as long again.
    bool IsTimeUp(uint32 limit)
    {
        if (!_timeLimit)
            _timeLimit = GetTimeLimit(me->GetMap(), limit);

        return _fightTime >= _timeLimit;
    }

    // What a zone does to a player who stands in it, once a second.
    using ZoneEffect = std::function<void(Creature* /*mark*/, Player*)>;

    // A ground effect: hurts who stands in it, once a second, for as long as its mark is there. The mark may walk.
    Creature* AddZone(Position const& place, float radius, Milliseconds time, uint32 look, uint32 spellId,
        int32 botHealthPct = 8)
    {
        Creature* mark = PlaceMark(me, place, time, look);
        if (mark)
            _zones.push_back({ mark->GetGUID(), radius, spellId, botHealthPct, nullptr });

        return mark;
    }

    // The same with an effect of the script. The number tells the zones apart.
    Creature* AddZone(Position const& place, float radius, Milliseconds time, uint32 look, uint32 number,
        ZoneEffect effect)
    {
        Creature* mark = PlaceMark(me, place, time, look);
        if (mark)
            _zones.push_back({ mark->GetGUID(), radius, number, 0, std::move(effect) });

        return mark;
    }

    // Makes a zone of a creature that is there already, for example of one that walks.
    void AddZone(Creature* mark, float radius, uint32 spellId, int32 botHealthPct = 8)
    {
        _zones.push_back({ mark->GetGUID(), radius, spellId, botHealthPct, nullptr });
    }

    void AddZone(Creature* mark, float radius, uint32 number, ZoneEffect effect)
    {
        _zones.push_back({ mark->GetGUID(), radius, number, 0, std::move(effect) });
    }

    // Takes the zones of a spell away with their marks, 0 = all of them.
    void RemoveZones(uint32 number = 0)
    {
        std::erase_if(_zones, [this, number](Zone const& zone)
        {
            if (number && zone.number != number)
                return false;

            if (Creature* mark = me->GetMap()->GetCreature(zone.mark))
                mark->DespawnOrUnsummon();
            return true;
        });
    }

    // The zones of a spell with their marks. For the current call only.
    std::vector<Creature*> GetZoneMarks(uint32 number) const
    {
        std::vector<Creature*> marks;
        for (Zone const& zone : _zones)
            if (zone.number == number)
                if (Creature* mark = me->GetMap()->GetCreature(zone.mark))
                    marks.push_back(mark);

        return marks;
    }

    bool IsInZone(Position const& place, uint32 number) const
    {
        for (Zone const& zone : _zones)
            if (zone.number == number)
                if (Creature* mark = me->GetMap()->GetCreature(zone.mark))
                    if (mark->GetExactDist2d(place) <= zone.radius)
                        return true;

        return false;
    }

    // Something comes down on a place after a warning: the mark for the time, then the spell with its own area.
    void Bombard(Position const& place, Milliseconds delay, uint32 look, uint32 spellId)
    {
        PlaceMark(me, place, delay, look);
        scheduler.Schedule(delay, [this, place, spellId](TaskContext /*context*/)
        {
            if (me->IsAlive() && IsFighting())
                me->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), spellId, true);
        });
    }

    // Calls the function on every summon of the entry that is there, alive or dead. It may remove the summon.
    void ForEachSummon(uint32 entry, std::function<void(Creature*)> const& function)
    {
        GuidVector guids;
        for (ObjectGuid const& guid : summons)
            if (guid.GetEntry() == entry)
                guids.push_back(guid);

        for (ObjectGuid const& guid : guids)
            if (Creature* creature = me->GetMap()->GetCreature(guid))
                function(creature);
    }

    void EndFight()
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        scheduler.CancelAll();
        RemoveZones();
        CleanUp();
    }

    uint32 _fightTime = 0;

private:
    struct Zone
    {
        ObjectGuid mark;
        float radius;
        uint32 number;
        int32 botHealthPct;
        ZoneEffect effect;
    };

    void UpdateZones(uint32 diff)
    {
        _zoneTime += diff;
        if (_zoneTime < IN_MILLISECONDS)
            return;

        _zoneTime = 0;
        std::erase_if(_zones, [this](Zone const& zone) { return !me->GetMap()->GetCreature(zone.mark); });
        // A copy: a death inside may end the fight and with it the list.
        std::vector<Zone> const zones = _zones;
        // Nobody is hurt twice in a second by the same kind of zone.
        std::vector<std::pair<ObjectGuid, uint32>> hurt;
        for (Zone const& zone : zones)
        {
            Creature* mark = me->GetMap()->GetCreature(zone.mark);
            if (!mark)
                continue;

            for (Player* player : GetFighters(me->GetMap(), mark->GetPosition(), zone.radius))
            {
                std::pair<ObjectGuid, uint32> const key{ player->GetGUID(), zone.number };
                if (std::abs(player->GetPositionZ() - mark->GetPositionZ()) > 10.0f || !player->InSamePhase(mark)
                    || std::find(hurt.begin(), hurt.end(), key) != hurt.end())
                    continue;

                hurt.push_back(key);
                if (zone.effect)
                    zone.effect(mark, player);
                else
                    HurtIn(me, player, zone.number, zone.botHealthPct);
            }
        }
    }

    uint32 const _boss;
    std::vector<Zone> _zones;
    uint32 _zoneTime = 0;
    uint32 _wipeTime = 0;
    uint32 _timeLimit = 0;
};

// A creature that fights beside its boss: it knows the instance and goes with the encounter.
struct NightholdAddAI : public ScriptedAI
{
    NightholdAddAI(Creature* creature) : ScriptedAI(creature), instance(creature->GetInstanceScript()) { }

    void Reset() override { events.Reset(); }

    void EnterEvadeMode(EvadeReason why) override
    {
        // Its boss takes it away at the end of the fight; until then it waits for the next enemy where it stands.
        if (me->IsSummon())
        {
            me->GetThreatMgr().ClearAllThreat();
            me->CombatStop(true);
            return;
        }

        ScriptedAI::EnterEvadeMode(why);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (uint32 eventId = events.ExecuteEvent())
            ExecuteEvent(eventId);

        if (!me->HasUnitState(UNIT_STATE_CASTING))
            DoMeleeAttackIfReady();
    }

    virtual void ExecuteEvent(uint32 /*eventId*/) { }

protected:
    InstanceScript* const instance;
    EventMap events;
};
}

#endif // DEF_THE_NIGHTHOLD_DC_H
