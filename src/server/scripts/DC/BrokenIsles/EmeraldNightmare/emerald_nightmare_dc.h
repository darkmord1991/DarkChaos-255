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
 * The Emerald Nightmare (map 1520): ids, the instance AI factory and what the files of the raid share.
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/TheEmeraldNightmare/ at 9fa16d1ff). LegionCore is
 * GPL-2.0-or-later.
 *
 * Four difficulties: 10, 25, 10 heroic, 25 heroic. They have the values of Legion's Normal and Heroic; what only its
 * Mythic or its Raid Finder has is not ported. Spells whose numbers differ have one id per difficulty
 * (spelldifficulty_dbc): a cast of the Legion id picks the right one, whatever looks at an aura asks for the running id
 * (SpellFor, HasAuraFor and the other general helpers of the Siege of Orgrimmar's header, which this raid uses).
 *
 * Legion's ground effects (AreaTriggers) do not exist in 3.3.5. Here they are zones the boss script watches
 * (NightmareBossAI::AddZone): a mark on the ground with the look of a spell and an end of its own.
 */

#ifndef DEF_EMERALD_NIGHTMARE_DC_H
#define DEF_EMERALD_NIGHTMARE_DC_H

#include "DC/Pandaria/SiegeOfOrgrimmar/siege_of_orgrimmar_dc.h"
#include "DC/Pandaria/pandaria_script_helpers.h"
#include "ObjectAccessor.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"

namespace EmeraldNightmare
{
#define NightmareScriptName "instance_the_emerald_nightmare"
constexpr char const* DataHeader = "EN";

uint32 const EncounterCount = 7;
uint32 const MapEmeraldNightmare = 1520;

enum NightmareDataTypes
{
    // Encounters. 1 to 4 can be fought in any order.
    DATA_NYTHENDRA              = 0,
    DATA_ELERETHE               = 1,
    DATA_ILGYNOTH               = 2,
    DATA_URSOC                  = 3,
    DATA_DRAGONS                = 4,            // the creature: Ysondre
    DATA_CENARIUS               = 5,
    DATA_XAVIUS                 = 6,

    // GetData
    DATA_FIRST_FIVE             = 20,           // DONE: the way to Cenarius is open
    DATA_DRAGONS_OF_THE_WEEK    = 21,           // which of the three pairs fights beside Ysondre (0-2)
    DATA_SHADOWS_OF_THE_RIFT    = 22,           // DONE: the shadows before Xavius are beaten

    // Creatures and objects
    DATA_EYE_OF_ILGYNOTH        = 30,
    DATA_MALFURION              = 31,
    DATA_HEART_MEMBRANE         = 32,           // the forcefield before the heart of Il'gynoth
    DATA_CENARIUS_CHEST         = 33,
    DATA_NIGHTMARE_IRIS         = 34
};

enum NightmareActions
{
    ACTION_START                = 1,
    ACTION_RESET                = 2,
    ACTION_STOP                 = 3,
    ACTION_1                    = 11,           // the meaning stands in the file of the boss
    ACTION_2                    = 12,
    ACTION_3                    = 13,
    ACTION_4                    = 14
};

enum NightmareCreatures
{
    // Nythendra
    NPC_NYTHENDRA               = 102672,
    NPC_GELATINIZED_DECAY       = 111004,
    NPC_CORRUPTED_VERMIN        = 102998,
    NPC_CORRUPTED_VERMIN_DECAY  = 111005,

    // Elerethe Renferal
    NPC_ELERETHE_RENFERAL       = 106087,
    NPC_TWISTING_SHADOWS        = 106350,
    NPC_VENOMOUS_SPIDERLING     = 107459,
    NPC_SURGING_EGG_SAC         = 108540,
    NPC_WEB                     = 109519,
    NPC_SHADOWFEATHER           = 111975,
    NPC_NIGHTMOTHER             = 111980,

    // Il'gynoth
    NPC_ILGYNOTH                = 105393,
    NPC_EYE_OF_ILGYNOTH         = 105906,
    NPC_DOMINATOR_TENTACLE      = 105304,
    NPC_DEATHGLARE_TENTACLE     = 105322,
    NPC_CORRUPTOR_TENTACLE      = 105383,
    NPC_NIGHTMARE_HORROR        = 105591,
    NPC_NIGHTMARE_ICHOR         = 105721,

    // Ursoc
    NPC_URSOC                   = 100497,
    NPC_NIGHTMARE_IMAGE         = 100576,

    // Dragons of Nightmare
    NPC_YSONDRE                 = 102679,
    NPC_TAERAR                  = 102681,
    NPC_LETHON                  = 102682,
    NPC_EMERISS                 = 102683,
    NPC_NIGHTMARE_BLOOM         = 102804,
    NPC_DREAD_HORROR            = 103044,
    NPC_MUSHROOM_SMALL          = 103095,
    NPC_MUSHROOM_MEDIUM         = 103096,
    NPC_MUSHROOM_BIG            = 103097,
    NPC_SPIRIT_SHADE            = 103100,
    NPC_SHADE_OF_TAERAR         = 103145,
    NPC_ESSENCE_OF_CORRUPTION   = 103691,
    NPC_SEEPING_FOG             = 103697,

    // Cenarius
    NPC_CENARIUS                = 104636,
    NPC_MALFURION               = 106482,
    NPC_NIGHTMARE_ANCIENT       = 105468,
    NPC_ROTTEN_DRAKE            = 105494,
    NPC_TWISTED_SISTER          = 105495,
    NPC_NIGHTMARE_BRAMBLES      = 106167,
    NPC_CORRUPTED_WISP          = 106304,
    NPC_NIGHTMARE_SAPLING       = 106427,
    NPC_ROTTEN_BREATH           = 106562,
    NPC_WISP                    = 106659,
    NPC_CLEANSED_ANCIENT        = 106667,
    NPC_EMERALD_DRAKE           = 106809,
    NPC_REDEEMED_SISTER         = 106831,
    NPC_TORMENTED_SOULS         = 106895,
    NPC_CORRUPTED_EMERALD_EGG   = 106898,
    NPC_CORRUPTED_NATURE        = 106899,
    NPC_ENTANGLING_ROOTS        = 108040,

    // Xavius
    NPC_XAVIUS                  = 103769,
    NPC_LURKING_TERROR          = 103694,
    NPC_CORRUPTION_HORROR       = 103695,
    NPC_SLEEPING_VERSION        = 104096,
    NPC_NIGHTMARE_BLADES        = 104422,
    NPC_NIGHTMARE_TENTACLE      = 104592,
    NPC_DREAD_ABOMINATION       = 105343,
    NPC_INCONCEIVABLE_HORROR    = 105611
};

enum NightmareGameObjects
{
    GO_NYTHENDRA_ON_1           = 251533,
    GO_NYTHENDRA_ON_2           = 251534,
    GO_NYTHENDRA_IN_1           = 251535,
    GO_NYTHENDRA_IN_2           = 251536,
    GO_NEXUS_ROOTS_1            = 260550,
    GO_NEXUS_ROOTS_2            = 260551,
    GO_NEXUS_ROOTS_3            = 260552,
    GO_ELERETHE_DOOR            = 255000,
    GO_ILGYNOTH_DOOR_1          = 248848,
    GO_ILGYNOTH_DOOR_2          = 248849,
    GO_ILGYNOTH_DOOR_3          = 248850,
    GO_HEART_MEMBRANE           = 251555,
    GO_URSOC_DOOR_1             = 252042,
    GO_URSOC_DOOR_2             = 252043,
    GO_CENARIUS_CHEST           = 254168,
    GO_NIGHTMARE_IRIS           = 251980,
    GO_PORTAL                   = 251997        // a portal's picture, put where the raid can walk into one
};

template <class AI, class T>
inline AI* GetNightmareAI(T* obj)
{
    return GetInstanceAI<AI>(obj, NightmareScriptName);
}

#define RegisterNightmareCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetNightmareAI)
#define RegisterNightmareGameObjectAI(ai_name) RegisterGameObjectAIWithFactory(ai_name, GetNightmareAI)
}

namespace DCNightmare
{
using namespace DCPandariaSoO;

// Legion's numbers are made for a player of this raid (Normal: about 3,000,000 health); the data has them for level 255
// of this server. Numbers that lie in dummy effects or in the script are brought over here with the same factor:
// player health at 255 (103,259 by the band rules) / 3,000,000.
float const LegionScale = 0.03442f;

inline int32 FromLegion(float amount)
{
    return int32(amount * LegionScale);
}

// The amount of a hit on the running difficulty. The data has direct damage on the scale of this server already; the
// amount of a dummy effect is still Legion's.
inline int32 HitValueOf(Unit const* caster, uint32 spellId, SpellEffIndex effect = EFFECT_0)
{
    SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(SpellFor(caster, spellId));
    if (!spellInfo)
        return 0;

    int32 const amount = spellInfo->Effects[effect].CalcValue(caster);
    return spellInfo->Effects[effect].Effect == SPELL_EFFECT_DUMMY ? FromLegion(float(amount)) : amount;
}

// StrikeSparing with that amount.
inline void HitSparing(Unit* caster, Unit* victim, uint32 spellId, int32 botHealthPct = 30, float factor = 1.0f)
{
    StrikeFor(caster, victim, spellId, SpareBot(victim, int32(HitValueOf(caster, spellId) * factor), botHealthPct));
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

// One target for every so many players, at least one.
inline std::size_t OnePer(Map* map, uint32 players, uint32 atLeast = 1, uint32 atMost = 6)
{
    return std::clamp<uint32>(RaidSize(map) / players, atLeast, atMost);
}

// The effect of a spell on one player who stands in it: a hit for a spell with direct damage, the aura for all others.
// A bot, which does not step out of everything, loses at most the given part of its health.
inline void HurtIn(Unit* caster, Player* victim, uint32 spellId, int32 botHealthPct)
{
    SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(SpellFor(caster, spellId));
    if (!spellInfo)
        return;

    if (spellInfo->HasEffect(SPELL_EFFECT_SCHOOL_DAMAGE))
        StrikeSparing(caster, victim, spellId, botHealthPct);
    else if (spellInfo->HasAura(SPELL_AURA_PERIODIC_DAMAGE))
        HoldDamage(caster, victim, spellId, 1500ms, botHealthPct);
    else
        HoldAura(caster, victim, spellId, 1500ms);
}

// A pool that lies there by itself, for creatures without the zones of a boss. It hurts once a second.
inline Creature* PlacePool(Creature* owner, Position const& place, float radius, Milliseconds time, uint32 look,
    uint32 spellId, int32 botHealthPct = 8)
{
    Creature* mark = PlaceMark(owner, place, time, look);
    if (!mark)
        return nullptr;

    ObjectGuid const ownerGuid = owner->GetGUID();
    Pulse(mark, 1s, [ownerGuid, radius, spellId, botHealthPct](Unit* pool)
    {
        Creature* caster = pool->GetMap()->GetCreature(ownerGuid);
        for (Player* player : GetFighters(pool->GetMap(), pool->GetPosition(), radius))
            if (std::abs(player->GetPositionZ() - pool->GetPositionZ()) < 10.0f && player->InSamePhase(pool))
                HurtIn(caster && caster->IsAlive() ? caster : pool, player, spellId, botHealthPct);
        return true;
    });
    return mark;
}

// The look of another creature. In emerald_nightmare_dc.cpp.
void LookLike(Creature* creature, uint32 entry);

// Out of everybody's sight and reach, but still in the fight.
inline void SetAway(Creature* creature, bool isAway)
{
    creature->SetVisible(!isAway);
    // A passive one is not sent after its victim again in every tick.
    creature->SetReactState(isAway ? REACT_PASSIVE : REACT_AGGRESSIVE);
    creature->SetControlled(isAway, UNIT_STATE_ROOT);
    if (isAway)
        creature->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
    else
        creature->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
}

// Pushes a player away from a place. A bot flies only a little, it would fall off what it stands on.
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

// A stack of a debuff from the script: the stacks grow, the time starts anew.
inline void AddStack(Unit* caster, Unit* target, uint32 spellId, uint8 count = 1)
{
    if (Aura* aura = GetAuraFor(target, spellId))
    {
        aura->ModStackAmount(count);
        aura->RefreshDuration();
    }
    else if (Aura* fresh = caster->AddAura(SpellFor(caster, spellId), target))
        if (count > 1)
            fresh->SetStackAmount(count);
}

inline uint8 StacksOf(Unit* unit, uint32 spellId)
{
    Aura const* aura = GetAuraFor(unit, spellId);
    return aura ? aura->GetStackAmount() : 0;
}

// True for a place within the cone from the origin along the angle.
inline bool IsInCone(Position const& origin, float angle, float width, float radius, Position const& place)
{
    if (origin.GetExactDist2d(place.GetPositionX(), place.GetPositionY()) > radius)
        return false;

    float const diff = Position::NormalizeOrientation(
        origin.GetAngle(place.GetPositionX(), place.GetPositionY()) - angle + float(M_PI)) - float(M_PI);
    return std::abs(diff) <= width / 2.0f;
}

// Sends a creature to a place and holds it there.
inline void SendTo(Creature* creature, Position const& place, uint32 pointId = 0, bool usePaths = true)
{
    creature->GetMotionMaster()->Clear();
    creature->GetMotionMaster()->MovePoint(pointId, place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(),
        FORCED_MOVEMENT_NONE, 0.0f, 0.0f, usePaths);
}

// No single hit of a spell takes more than this part of a bot's health: bots do not get out of the way of everything.
int32 const BotHitPct           = 30;
int32 const BotTankHitPct       = 60;

uint32 const SpellBerserk       = 26662;        // stock

// The base of the raid's bosses: the wipe check, the zones on the ground and the frame of a fight.
struct NightmareBossAI : public SoOBossAI
{
    NightmareBossAI(Creature* creature, uint32 bossId, Position const& center, float radius) :
        SoOBossAI(creature, bossId, center, radius), _boss(bossId)
    {
        scheduler.ClearValidator();
    }

    void Reset() override
    {
        BossAI::Reset();
        always.Reset();
        _zones.clear();
        _zoneTime = 0;
        _fightTime = 0;
        _timeLimit = 0;
        _isBerserk = false;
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

    void DamageDealt(Unit* victim, uint32& damage, DamageEffectType type, SpellSchoolMask /*schoolMask*/) override
    {
        if (type == SPELL_DIRECT_DAMAGE)
            damage = uint32(SpareBot(victim, int32(damage), victim == me->GetVictim() ? BotTankHitPct : BotHitPct));
    }

protected:
    // Everything of the fight that would stay on the players or in the room. Called at the end of every fight.
    virtual void CleanUp() { }

    // What a zone does to somebody who stands in it, once a second.
    virtual void HurtInZone(Player* player, uint32 spellId, int32 botHealthPct)
    {
        HurtIn(me, player, spellId, botHealthPct);
    }

    bool IsFighting() const { return instance->GetBossState(_boss) == IN_PROGRESS; }

    std::vector<Player*> Fighters() const { return GetFighters(me->GetMap(), _center, _radius); }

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

        // What goes on whether or not the boss casts.
        always.Update(diff);
        while (uint32 const eventId = always.ExecuteEvent())
            ExecuteEvent(eventId);

        events.Update(diff);
        return me->IsAlive() && IsFighting();
    }

    // The events that are due, one after the other until one of them casts.
    void RunEvents()
    {
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 const eventId = events.ExecuteEvent())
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

    void CheckBerserk(uint32 limit)
    {
        if (_isBerserk || !IsTimeUp(limit))
            return;

        _isBerserk = true;
        me->CastSpell(me, SpellBerserk, true);
    }

    // A ground effect: hurts who stands in it, once a second, for as long as its mark is there. The mark may walk.
    Creature* AddZone(Position const& place, float radius, Milliseconds time, uint32 look, uint32 spellId,
        int32 botHealthPct = 8)
    {
        Creature* mark = PlaceMark(me, place, time, look);
        if (mark)
            _zones.push_back({ mark->GetGUID(), radius, spellId, botHealthPct });

        return mark;
    }

    void RemoveZones(uint32 spellId = 0)
    {
        std::erase_if(_zones, [this, spellId](Zone const& zone)
        {
            if (spellId && zone.SpellId != spellId)
                return false;

            if (Creature* mark = me->GetMap()->GetCreature(zone.Mark))
                mark->DespawnOrUnsummon();
            return true;
        });
    }

    // The zones of a spell crawl to a place.
    void MoveZones(uint32 spellId, Position const& place, float yardsPerSecond)
    {
        for (Zone const& zone : _zones)
            if (zone.SpellId == spellId)
                if (Creature* mark = me->GetMap()->GetCreature(zone.Mark))
                {
                    mark->SetSpeed(MOVE_RUN, yardsPerSecond / baseMoveSpeed[MOVE_RUN], true);
                    SendTo(mark, place, 0, false);
                }
    }

    std::size_t CountZones(uint32 spellId) const
    {
        return std::count_if(_zones.begin(), _zones.end(),
            [spellId](Zone const& zone) { return zone.SpellId == spellId; });
    }

    // Where the zones of a spell lie.
    std::vector<Position> ZonePlaces(uint32 spellId) const
    {
        std::vector<Position> places;
        for (Zone const& zone : _zones)
            if (zone.SpellId == spellId)
                if (Creature* mark = me->GetMap()->GetCreature(zone.Mark))
                    places.push_back(mark->GetPosition());

        return places;
    }

    // Something comes down on a place after a warning: the mark for the time, then the function with the place.
    void After(Position const& place, Milliseconds delay, uint32 look, std::function<void(Position const&)>&& then)
    {
        PlaceMark(me, place, delay, look);
        scheduler.Schedule(delay, [this, place, then = std::move(then)](TaskContext /*context*/)
        {
            if (me->IsAlive() && IsFighting())
                then(place);
        });
    }

    // A mark on a player, and what happens to that player when it runs out.
    void MarkThen(Player* player, uint32 markId, Milliseconds time, std::function<void(Player*)>&& then)
    {
        if (markId)
            me->CastSpell(player, markId, true);
        ObjectGuid const guid = player->GetGUID();
        scheduler.Schedule(time, [this, guid, then = std::move(then)](TaskContext /*context*/)
        {
            Player* target = ObjectAccessor::GetPlayer(*me, guid);
            if (target && target->IsAlive() && me->IsAlive() && IsFighting()
                && target->IsWithinDist2d(&_center, 1.5f * _radius))
                then(target);
        });
    }

    // The same for a mark that also does something every so often while the player wears it. It ends with the aura.
    void MarkWith(Player* player, uint32 markId, Milliseconds time, Milliseconds interval,
        std::function<void(Player*)>&& tick, std::function<void(Player*)>&& end)
    {
        me->CastSpell(player, markId, true);
        ObjectGuid const guid = player->GetGUID();
        uint32 const ticks = uint32(time.count() / interval.count());
        scheduler.Schedule(interval, [this, guid, markId, interval, ticks, tick = std::move(tick), end = std::move(end)]
            (TaskContext context)
        {
            Player* target = ObjectAccessor::GetPlayer(*me, guid);
            if (!target || !target->IsAlive() || !me->IsAlive() || !IsFighting())
                return;

            bool const isLast = context.GetRepeatCounter() + 1 >= ticks;
            if (!isLast && markId && !HasAuraFor(target, markId))
                return;

            if (tick)
                tick(target);
            if (!isLast)
                context.Repeat(interval);
            else if (end && target->IsAlive())
                end(target);
        });
    }

    // Damage around a place: every player within the radius, a bot at most the given part of its health.
    void StrikeAround(Unit* caster, Position const& place, float radius, uint32 spellId, int32 botHealthPct = 30,
        float factor = 1.0f)
    {
        for (Player* player : GetFighters(me->GetMap(), place, radius))
            if (player->InSamePhase(caster))
                HitSparing(caster, player, spellId, botHealthPct, factor);
    }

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

    // A summon that is only scenery.
    Creature* SummonProp(uint32 entry, Position const& place, Milliseconds time)
    {
        Creature* prop = me->SummonCreature(entry, place, TEMPSUMMON_TIMED_DESPAWN, uint32(time.count()));
        if (prop)
            MakeProp(prop);

        return prop;
    }

    // A summon that fights: it goes for the nearest player at once.
    Creature* SummonFighter(uint32 entry, Position const& place, uint32 despawnTime = 5000)
    {
        Creature* creature = me->SummonCreature(entry, place, TEMPSUMMON_CORPSE_TIMED_DESPAWN, despawnTime);
        if (creature && creature->IsAIEnabled)
            if (Player* player = NearestFighter(place))
                creature->AI()->AttackStart(player);

        return creature;
    }

    Player* NearestFighter(Position const& place) const
    {
        Player* nearest = nullptr;
        for (Player* player : Fighters())
            if (!nearest || player->GetExactDist2d(place.GetPositionX(), place.GetPositionY())
                < nearest->GetExactDist2d(place.GetPositionX(), place.GetPositionY()))
                nearest = player;

        return nearest;
    }

    void EndFight()
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        RemoveZones();
        // Before the way home begins: a rooted creature does not walk.
        if (me->IsAlive())
            me->SetControlled(false, UNIT_STATE_ROOT);
        CleanUp();
    }

    EventMap always;
    uint32 _fightTime = 0;

private:
    struct Zone
    {
        ObjectGuid Mark;
        float Radius;
        uint32 SpellId;
        int32 BotHealthPct;
    };

    void UpdateZones(uint32 diff)
    {
        _zoneTime += diff;
        if (_zoneTime < IN_MILLISECONDS)
            return;

        _zoneTime -= IN_MILLISECONDS;
        std::erase_if(_zones, [this](Zone const& zone) { return !me->GetMap()->GetCreature(zone.Mark); });
        // A copy: a death inside may end the fight and with it the list.
        std::vector<Zone> const zones = _zones;
        // Nobody is hurt twice in a second by the same kind of zone.
        std::vector<std::pair<ObjectGuid, uint32>> hurt;
        for (Zone const& zone : zones)
        {
            Creature* mark = me->GetMap()->GetCreature(zone.Mark);
            if (!mark)
                continue;

            for (Player* player : GetFighters(me->GetMap(), mark->GetPosition(), zone.Radius))
            {
                std::pair<ObjectGuid, uint32> const key{ player->GetGUID(), zone.SpellId };
                if (std::abs(player->GetPositionZ() - mark->GetPositionZ()) > 10.0f || !player->InSamePhase(mark)
                    || std::find(hurt.begin(), hurt.end(), key) != hurt.end())
                    continue;

                hurt.push_back(key);
                HurtInZone(player, zone.SpellId, zone.BotHealthPct);
            }
        }
    }

    uint32 const _boss;
    std::vector<Zone> _zones;
    uint32 _zoneTime = 0;
    uint32 _timeLimit = 0;
    bool _isBerserk = false;
};

// A creature that fights beside its boss: it knows the instance and goes with the encounter.
struct NightmareAddAI : public ScriptedAI
{
    NightmareAddAI(Creature* creature) : ScriptedAI(creature), instance(creature->GetInstanceScript()) { }

    void Reset() override { events.Reset(); }

    void DamageDealt(Unit* victim, uint32& damage, DamageEffectType type, SpellSchoolMask /*schoolMask*/) override
    {
        if (type == SPELL_DIRECT_DAMAGE)
            damage = uint32(SpareBot(victim, int32(damage), victim == me->GetVictim() ? BotTankHitPct : BotHitPct));
    }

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
        {
            LookForSomebody(diff);
            return;
        }

        events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (uint32 const eventId = events.ExecuteEvent())
            ExecuteEvent(eventId);

        if (!me->HasUnitState(UNIT_STATE_CASTING))
            DoMeleeAttackIfReady();
    }

    virtual void ExecuteEvent(uint32 /*eventId*/) { }

protected:
    // The one it was after is dead or gone: it goes for the next one while the fight lasts.
    void LookForSomebody(uint32 diff)
    {
        _idleTime += diff;
        if (_idleTime < 1500 || !me->IsSummon() || !me->IsAlive() || !me->HasReactState(REACT_AGGRESSIVE)
            || !instance->IsEncounterInProgress())
            return;

        _idleTime = 0;
        Player* nearest = nullptr;
        for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), 100.0f))
            if (std::abs(player->GetPositionZ() - me->GetPositionZ()) < 25.0f && player->InSamePhase(me)
                && (!nearest || me->GetExactDist2d(player) < me->GetExactDist2d(nearest)))
                nearest = player;

        if (nearest)
            AttackStart(nearest);
    }

    InstanceScript* const instance;
    EventMap events;

private:
    uint32 _idleTime = 0;
};
}

#endif // DEF_EMERALD_NIGHTMARE_DC_H
