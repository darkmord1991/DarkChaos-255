/*
 * Antorus, the Burning Throne (map 1712): ids, the instance AI factory and the small helpers the files share.
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/AntorusTheBurningThrone/ at 9fa16d1ff). LegionCore is
 * GPL-2.0-or-later.
 *
 * Four difficulties: 10, 25, 10 heroic, 25 heroic. They have the values of Legion's Normal and Heroic; what only its
 * Mythic or its Raid Finder has is not ported. Spells whose numbers differ have one id per difficulty
 * (spelldifficulty_dbc): whatever looks at an aura asks for the running id (SpellFor, HasAuraFor ... of the Siege of
 * Orgrimmar's header, whose general helpers this raid uses).
 *
 * Legion's ground effects (AreaTriggers) do not exist in 3.3.5. Here they are zones the boss script watches
 * (AntorusBossAI::AddZone): a mark on the ground with the look of the spell, an end of its own, and a check once a
 * second.
 */

#ifndef DEF_ANTORUS_DC_H
#define DEF_ANTORUS_DC_H

#include "DC/Pandaria/SiegeOfOrgrimmar/siege_of_orgrimmar_dc.h"
#include "DC/Pandaria/pandaria_script_helpers.h"
#include "Containers.h"
#include "PassiveAI.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"

namespace Antorus
{
#define AntorusScriptName "instance_antorus"
constexpr char const* DataHeader = "ATBT";

uint32 const EncounterCount = 11;
uint32 const MapAntorus = 1712;

enum AntorusDataTypes
{
    // Encounters, in the order of the raid
    DATA_GAROTHI_WORLDBREAKER   = 0,
    DATA_FELHOUNDS              = 1,            // the creature: F'harg; Shatug is DATA_SHATUG
    DATA_HIGH_COMMAND           = 2,            // the creature: the helper 122637, not one of the three
    DATA_HASABEL                = 3,
    DATA_EONAR                  = 4,            // the creature: the Essence of Eonar, whom the raid protects
    DATA_IMONAR                 = 5,
    DATA_KINGAROTH              = 6,
    DATA_VARIMATHRAS            = 7,
    DATA_COVEN                  = 8,            // the creature: the helper 128311, not one of the three
    DATA_AGGRAMAR               = 9,
    DATA_ARGUS                  = 10,

    // GetData / SetData
    DATA_TORMENT                = 20,           // the halls of Varimathras: which torment burns (0-3), 5 = none
    DATA_WAY_TO_IMONAR          = 21,           // DONE: the first five are dead, the beacon leads to Imonar

    // Creatures and objects
    DATA_SHATUG                 = 30,
    DATA_ADMIRAL_SVIRAX         = 31,
    DATA_ENGINEER_ISHKAR        = 32,
    DATA_GENERAL_ERODUS         = 33,
    DATA_ASARA                  = 34,
    DATA_NOURA                  = 35,
    DATA_DIIMA                  = 36,
    DATA_ELEVATOR               = 37,
    DATA_PORTAL_TO_EONAR        = 38,
    DATA_EONAR_CHEST            = 39,
    DATA_ARGUS_CHEST            = 40,
    DATA_PARAXIS                = 41
};

enum AntorusActions
{
    ACTION_START                = 1,
    ACTION_RESET                = 2,
    ACTION_STOP                 = 3,
    ACTION_1                    = 11,           // the meaning stands in the file of the boss
    ACTION_2                    = 12,
    ACTION_3                    = 13,
    ACTION_4                    = 14
};

enum AntorusCreatures
{
    // Beacons and teleporters
    NPC_BEACON_ENTRANCE         = 125720,
    NPC_BEACON_KINGAROTH        = 128303,
    NPC_BEACON_THRONE           = 128304,
    NPC_TELEPORT_POD            = 128289,       // over the broken bridge
    NPC_MAGNI_THRONE            = 128169,       // Magni Bronzebeard sends the raid to Argus

    // Garothi Worldbreaker
    NPC_GAROTHI_WORLDBREAKER    = 122450,
    NPC_WORLDBREAKER_DECIMATOR  = 122773,
    NPC_WORLDBREAKER_ANNIHILATOR = 122778,

    // Felhounds of Sargeras
    NPC_SHATUG                  = 122135,
    NPC_FHARG                   = 122477,

    // Antoran High Command
    NPC_HIGH_COMMAND            = 122637,
    NPC_ADMIRAL_SVIRAX          = 122367,
    NPC_ENGINEER_ISHKAR         = 122369,
    NPC_GENERAL_ERODUS          = 122333,
    NPC_ADMIRAL_POD             = 122554,
    NPC_ENGINEER_POD            = 123020,
    NPC_GENERAL_POD             = 123013,
    NPC_ENTROPIC_MINE           = 122992,
    NPC_FANATICAL_PYROMANCER    = 122890,
    NPC_FELBLADE_SHOCKTROOPER   = 122718,
    NPC_FELSHIELD_EMITTER       = 122867,

    // Portal Keeper Hasabel
    NPC_HASABEL                 = 122104,
    NPC_GATEWAY_XOROTH          = 122494,
    NPC_GATEWAY_XOROTH_BACK     = 122533,
    NPC_GATEWAY_RANCORA         = 122543,
    NPC_GATEWAY_RANCORA_BACK    = 122555,
    NPC_GATEWAY_NATHREZA        = 122558,
    NPC_GATEWAY_NATHREZA_BACK   = 122559,
    NPC_VULCANAR                = 122211,
    NPC_LADY_DACIDION           = 122212,
    NPC_LORD_EILGAR             = 122213,
    NPC_BLAZING_IMP             = 122783,
    NPC_HUNGERING_STALKER       = 123223,
    NPC_FELTOUCHED_SKITTERER    = 123702,
    NPC_FELSILK_WEB             = 122897,

    // Eonar the Life-Binder
    NPC_ESSENCE_OF_EONAR        = 122500,
    NPC_THE_PARAXIS             = 124445,
    NPC_FEL_INFUSED_DESTRUCTOR  = 123760,
    NPC_FEL_CHARGED_OBFUSCATOR  = 124207,
    NPC_FEL_POWERED_PURIFIER    = 123726,
    NPC_FEL_LORD                = 123452,
    NPC_EONAR_FELGUARD          = 123451,
    NPC_FEL_HOUND               = 123191,
    NPC_VOLANT_KERAPTERON       = 124227,
    NPC_SPEAR_OF_DOOM           = 125319,
    NPC_JUMP_PAD                = 124962,
    NPC_LEGION_SHIP_SMALL       = 124298,
    NPC_LEGION_SHIP_BIG         = 124288,
    NPC_DEMONIC_PORTAL          = 124424,

    // Imonar the Soulhunter
    NPC_IMONAR                  = 124158,
    NPC_IMONAR_CONFLAGRATION    = 124550,

    // Kin'garoth
    NPC_KINGAROTH               = 122578,
    NPC_DETONATION_CHARGE       = 122585,
    NPC_GAROTHI_ANNIHILATOR     = 123906,
    NPC_GAROTHI_DECIMATOR       = 123921,
    NPC_GAROTHI_DEMOLISHER      = 123929,

    // Varimathras
    NPC_VARIMATHRAS             = 122366,
    NPC_SHADOW_OF_VARIMATHRAS   = 122643,
    NPC_COSMETIC_TORMENT        = 68553,

    // The Coven of Shivarra
    NPC_COVEN_OF_SHIVARRA       = 128311,
    NPC_ASARA                   = 122467,
    NPC_NOURA                   = 122468,
    NPC_DIIMA                   = 122469,
    NPC_TORMENT_OF_NORGANNON    = 123503,
    NPC_TORMENT_OF_GOLGANNETH   = 124164,
    NPC_TORMENT_OF_KHAZGOROTH   = 124166,
    NPC_TORMENT_OF_AMANTHUL     = 125837,

    // Aggramar
    NPC_AGGRAMAR                = 121975,
    NPC_EMBER_OF_TAESHALACH     = 122532,
    NPC_FLAME_OF_TAESHALACH     = 121985,

    // Argus the Unmaker
    NPC_ARGUS                   = 124828,
    NPC_ARGUS_AMANTHUL          = 125885,
    NPC_ARGUS_KHAZGOROTH        = 125886,
    NPC_ARGUS_AGGRAMAR          = 125893,
    NPC_ARGUS_NORGANNON         = 126266,
    NPC_ARGUS_EONAR             = 126267,
    NPC_ARGUS_GOLGANNETH        = 126268,
    NPC_CONSTELLAR_DESIGNATE    = 127192,
    NPC_GIFT_OF_THE_LIFEBINDER  = 129386,
    NPC_REORIGINATION_MODULE    = 127809,
    NPC_MOTE_OF_TITANIC_POWER   = 129722,

    // Trash with a script
    NPC_FLAMEWEAVER             = 127233,
    NPC_PRIESTESS_OF_DELIRIUM   = 128060
};

enum AntorusGameObjects
{
    GO_ROCK                     = 278488,

    GO_ELEVATOR                 = 278815,
    GO_PORTAL_TO_EONAR          = 277474,
    GO_COMMAND_DOOR             = 277660,
    GO_HASABEL_DOOR             = 277521,
    GO_EONAR_DOOR               = 273688,
    GO_EONAR_DOOR_2             = 273687,
    GO_PARAXIS                  = 272683,
    GO_EONAR_CHEST              = 276503,
    GO_ARCANE_BARRIER           = 249386,
    GO_IMONAR_DOOR              = 273911,
    GO_KINGAROTH_DOOR           = 277531,
    GO_VARIMATHRAS_DOOR_1       = 277179,
    GO_VARIMATHRAS_DOOR_2       = 277180,
    GO_TORMENT_FIRST            = 272716,
    GO_TORMENT_LAST             = 272723,
    GO_COVEN_DOOR_1             = 272868,
    GO_COVEN_DOOR_2             = 277476,
    GO_AGGRAMAR_DOOR            = 273686,

    GO_ARGUS_CHEST              = 277355
};

// Where a raid is brought to (Legion's beacons, portals and graveyards of the instance).
Position const EntrancePos      = { -3437.50f, 10156.90f, -150.02f, 0.00f };
Position const BridgeEndPos     = { -3186.41f, 10345.27f, -113.00f, 0.80f };
Position const EonarPos         = { -4311.26f, -11160.00f, 772.10f, 6.17f };
Position const HasabelPos       = { -3703.94f, -1594.51f, 634.29f, 1.47f };
Position const ImonarPos        = { -10574.47f, 8772.07f, 1871.46f, 4.68f };
Position const KingarothPos     = { -10575.16f, 8199.96f, 1871.29f, 4.71f };
Position const ThronePos        = { -12633.91f, -3369.47f, 2513.82f, 1.57f };
Position const ArgusPos         = { 2825.47f, -4567.23f, 291.94f, 0.00f };

template <class AI, class T>
inline AI* GetAntorusAI(T* obj)
{
    return GetInstanceAI<AI>(obj, AntorusScriptName);
}

#define RegisterAntorusCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetAntorusAI)
#define RegisterAntorusGameObjectAI(ai_name) RegisterGameObjectAIWithFactory(ai_name, GetAntorusAI)
}

namespace DCAntorus
{
using namespace DCPandariaSoO;

// Legion's numbers are made for a player of this raid (Normal: about 6,000,000 health); the data has them for level
// 255 of this server. Numbers that lie in dummy effects or in the script are brought over here, by the same factor:
// the health of a player at 255 (103,259 by the band rules) / 6,000,000.
float const LegionScale = 0.01721f;

inline int32 FromLegion(float amount)
{
    return int32(amount * LegionScale);
}

// The immunities of a boss' template hold off every interrupt. For a cast that has to be stopped they are lifted.
inline void SetInterruptible(Creature* creature, bool apply)
{
    for (uint32 spellId : { uint32(0), std::numeric_limits<uint32>::max() })
        creature->ApplySpellImmune(spellId, IMMUNITY_MECHANIC, MECHANIC_INTERRUPT, false);
    if (!apply)
        creature->ApplySpellImmune(0, IMMUNITY_MECHANIC, MECHANIC_INTERRUPT, true);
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
        place.GetPositionY() + distance * std::sin(angle),
        place.GetPositionZ() + 0.5f, place.GetOrientation());
}

// The picture of a mark ends with its spell, which may be shorter than what the mark stands for.
inline void KeepLook(Creature* mark, uint32 look, Milliseconds time)
{
    int32 const duration = int32(time.count());
    if (Aura* aura = look ? GetAuraFor(mark, look) : nullptr)
        if (aura->GetDuration() >= 0 && aura->GetDuration() < duration)
        {
            aura->SetMaxDuration(duration);
            aura->SetDuration(duration);
        }
}

// The ground where something is about to come down, for blows of which the client shows nothing but the missile.
inline void PlaceWarning(Creature* owner, Position const& place, Milliseconds time, float radius)
{
    // The picture is five yards wide.
    if (Creature* mark = PlaceMark(owner, place, time, VISUAL_DARK_ZONE))
        mark->SetObjectScale(radius / 5.0f);
}

// Something comes down on a place after a warning, for creatures that are no AntorusBossAI: the mark for the time, then
// the blow on everybody within the radius. The picture of the blow is the spell itself (see spell_antorus_look).
inline void StrikeAt(Creature* caster, Position const& place, Milliseconds delay, float radius, uint32 look,
    uint32 spellId, int32 botHealthPct = 30)
{
    Creature* mark = PlaceMark(caster, place, delay + 2s, look);
    if (!mark)
        return;

    Pulse(mark, delay, [guid = caster->GetGUID(), place, radius, look, spellId, botHealthPct](Unit* unit)
    {
        Creature* caster = unit->GetMap()->GetCreature(guid);
        if (!caster || !caster->IsAlive())
            return false;

        if (look)
            HideLook(unit->ToCreature(), look);
        unit->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), SpellFor(caster, spellId),
            true);
        for (Player* player : GetFighters(unit->GetMap(), place, radius))
            StrikeSparing(caster, player, spellId, botHealthPct);
        return false;
    });
}

// Missiles that somebody has to catch. Whoever stands where one lands takes the blow (shared: each a part of it); one
// that nobody catches hits everybody around the caster. If no player is there, a free bot counts as catching it.
inline void CatchMissiles(Creature* caster, std::vector<Player*> const& fighters, std::vector<Position> const& places,
    float radius, uint32 hitSpell, uint32 missSpell, bool isShared)
{
    std::vector<ObjectGuid> bots;
    for (Player* player : fighters)
        if (IsBot(player) && player != caster->GetVictim())
            bots.push_back(player->GetGUID());

    for (Position const& place : places)
    {
        std::vector<Player*> const here = GetFighters(caster->GetMap(), place, radius);
        if (!here.empty())
        {
            for (Player* player : here)
            {
                std::erase(bots, player->GetGUID());
                StrikeSparing(caster, player, hitSpell, 30, isShared ? 1.0f / here.size() : 1.0f);
            }
            continue;
        }

        Player* nearest = nullptr;
        for (ObjectGuid const& guid : bots)
            if (Player* bot = ObjectAccessor::GetPlayer(*caster, guid))
                if (bot->IsAlive() && (!nearest || bot->GetExactDist2d(&place) < nearest->GetExactDist2d(&place)))
                    nearest = bot;

        if (nearest)
        {
            std::erase(bots, nearest->GetGUID());
            StrikeSparing(caster, nearest, hitSpell, 30);
            continue;
        }

        for (Player* player : fighters)
            if (player->IsInWorld() && player->IsAlive())
                StrikeSparing(caster, player, missSpell, 20);
    }
}

// The base of the raid's bosses: the wipe check, the zones on the ground and the frame of a fight.
struct AntorusBossAI : public SoOBossAI
{
    AntorusBossAI(Creature* creature, uint32 bossId, Position const& center, float radius) :
        SoOBossAI(creature, bossId, center, radius), _boss(bossId)
    {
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
        events.Update(diff);
        return true;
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

    // A ground effect: hurts who stands in it, once a second, for as long as its mark is there. The mark may walk.
    Creature* AddZone(Position const& place, float radius, Milliseconds time, uint32 look, uint32 spellId,
        int32 botHealthPct = 8)
    {
        Creature* mark = PlaceMark(me, place, time, look);
        if (mark)
        {
            KeepLook(mark, look, time);
            _zones.push_back({ mark->GetGUID(), radius, spellId, botHealthPct });
        }

        return mark;
    }

    void RemoveZones(uint32 spellId = 0)
    {
        std::erase_if(_zones, [this, spellId](Zone const& zone)
        {
            if (spellId && zone.spellId != spellId)
                return false;

            if (Creature* mark = me->GetMap()->GetCreature(zone.mark))
                mark->DespawnOrUnsummon();
            return true;
        });
    }

    std::size_t CountZones(uint32 spellId) const
    {
        return std::count_if(_zones.begin(), _zones.end(),
            [spellId](Zone const& zone) { return zone.spellId == spellId; });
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

    struct Wave
    {
        float length;                           // yards
        float speed;                            // yards a second
        Milliseconds wait;                      // before it sets off
        float radius;                           // of what it hits
        float growth;                           // yards the radius grows in a second
        uint32 look;
    };

    // Something that flies straight ahead from a place (along its orientation) and meets each player once.
    Creature* SendWave(Position const& start, Wave const& wave, std::function<void(Player*, Position const&)>&& hit)
    {
        Milliseconds const time = wave.wait + Milliseconds(uint32(wave.length / wave.speed * IN_MILLISECONDS));
        Creature* mark = PlaceMark(me, start, time + 500ms, wave.look);
        if (!mark)
            return nullptr;

        mark->SetSpeed(MOVE_RUN, wave.speed / baseMoveSpeed[MOVE_RUN], true);
        Pulse(mark, 200ms, [boss = me->GetGUID(), wave, hit = std::move(hit), age = 0ms,
            met = std::vector<ObjectGuid>()](Unit* unit) mutable
        {
            Creature* owner = unit->GetMap()->GetCreature(boss);
            if (!owner || !owner->IsAlive())
                return false;

            bool const isWaiting = age < wave.wait;
            age += 200ms;
            if (age < wave.wait)
                return true;

            if (isWaiting || age == 200ms)
                unit->GetMotionMaster()->MovePoint(1, PointFrom(unit->GetPosition(), wave.length,
                    unit->GetOrientation()), FORCED_MOVEMENT_NONE, 0.0f, 0.0f, false);

            float const radius = wave.radius + wave.growth * float((age - wave.wait).count()) / IN_MILLISECONDS;
            Position const place = unit->GetPosition();
            for (Player* player : GetFighters(unit->GetMap(), place, radius))
                if (std::abs(player->GetPositionZ() - place.GetPositionZ()) < 6.0f
                    && std::find(met.begin(), met.end(), player->GetGUID()) == met.end())
                {
                    met.push_back(player->GetGUID());
                    hit(player, place);
                }
            return true;
        });
        return mark;
    }

    // A mark on a player, and what happens to that player when it runs out.
    void MarkThen(Player* player, uint32 markId, Milliseconds time, std::function<void(Player*)>&& then)
    {
        me->CastSpell(player, markId, true);
        ObjectGuid const guid = player->GetGUID();
        scheduler.Schedule(time, [this, guid, then = std::move(then)](TaskContext /*context*/)
        {
            Player* target = ObjectAccessor::GetPlayer(*me, guid);
            if (target && target->IsAlive() && me->IsAlive() && target->IsWithinDist2d(&_center, 1.5f * _radius))
                then(target);
        });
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

    void EndFight()
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        RemoveZones();
        CleanUp();
    }

    void UpdateZones(uint32 diff)
    {
        _zoneTime += diff;
        if (_zoneTime < IN_MILLISECONDS)
            return;

        _zoneTime -= IN_MILLISECONDS;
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
                std::pair<ObjectGuid, uint32> const key{ player->GetGUID(), zone.spellId };
                if (std::abs(player->GetPositionZ() - mark->GetPositionZ()) > 10.0f || !player->InSamePhase(mark)
                    || std::find(hurt.begin(), hurt.end(), key) != hurt.end())
                    continue;

                hurt.push_back(key);
                HurtIn(me, player, zone.spellId, zone.botHealthPct);
            }
        }
    }

    uint32 _fightTime = 0;

private:
    struct Zone
    {
        ObjectGuid mark;
        float radius;
        uint32 spellId;
        int32 botHealthPct;
    };

    uint32 const _boss;
    std::vector<Zone> _zones;
    uint32 _zoneTime = 0;
    uint32 _timeLimit = 0;
};

// Bosses that stand and fall together. Nobody sees the creature with this AI: it places the members, runs what does not
// belong to a single one of them, and ends the fight. One of the members has the loot and the credit.
struct AntorusCouncilAI : public AntorusBossAI
{
    struct Member
    {
        uint32 entry;
        Position place;
    };

    AntorusCouncilAI(Creature* creature, uint32 bossId, Position const& center, float radius,
        std::vector<Member>&& members) :
        AntorusBossAI(creature, bossId, center, radius), _members(std::move(members)), _council(bossId) { }

    void InitializeAI() override
    {
        MakeProp(me);
        AntorusBossAI::InitializeAI();
    }

    void Reset() override
    {
        AntorusBossAI::Reset();
        _hasBegun = false;
        if (instance->GetBossState(_council) != DONE)
            scheduler.Schedule(_hasLost ? 10s : 2s, [this](TaskContext context)
            {
                // Not while the raid still fights for the way to them.
                if (!instance->CheckRequiredBosses(_council))
                {
                    context.Repeat(3s);
                    return;
                }

                for (Member const& member : _members)
                    if (Creature* creature = me->SummonCreature(member.entry, member.place))
                        MemberPlaced(creature);
            });
    }

    // From the members: one of them is in combat, or has died.
    void DoAction(int32 action) override
    {
        if (action == Antorus::ACTION_START && !_hasBegun)
            Begin();
        else if (action == Antorus::ACTION_STOP && _hasBegun)
            Win();
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
        if (!_hasBegun)
            return;

        if (IsAbandoned(diff))
        {
            Lose();
            return;
        }

        _fightTime += diff;
        UpdateZones(diff);
        events.Update(diff);
        while (uint32 eventId = events.ExecuteEvent())
            ExecuteEvent(eventId);
    }

protected:
    virtual void MemberPlaced(Creature* /*member*/) { }
    virtual void HasBegun() { }
    virtual void HasWon() { }

    void ForEachMember(std::function<void(Creature*)> const& function)
    {
        for (Member const& member : _members)
            ForEachSummon(member.entry, function);
    }

    bool IsMember(uint32 entry) const
    {
        return std::any_of(_members.begin(), _members.end(),
            [entry](Member const& member) { return member.entry == entry; });
    }

    bool IsRunning() const { return _hasBegun; }

    void Begin()
    {
        _hasBegun = true;
        me->setActive(true);
        instance->SetBossState(_council, IN_PROGRESS);
        ForEachMember([this](Creature* member)
        {
            member->AI()->DoZoneInCombat(member, 2.0f * _radius);
            instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, member);
        });
        HasBegun();
    }

    void StopAll()
    {
        _hasBegun = false;
        events.Reset();
        scheduler.CancelAll();
        ForEachMember([this](Creature* member) { instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, member); });
        EndFight();
        // The spells it cast itself have brought it into the fight, and it does not end with the members.
        me->CombatStop(true);
        me->setActive(false);
    }

    void Lose()
    {
        StopAll();
        _hasLost = true;
        Reset();
    }

    void Win()
    {
        StopAll();
        ForEachMember([this](Creature* member)
        {
            SetShown(member, true);
            KillForPlayers(member, &_center, _radius);
        });
        instance->SetBossState(_council, DONE);
        instance->SaveToDB();

        GuidVector others;
        for (ObjectGuid const& guid : summons)
            if (!IsMember(guid.GetEntry()))
                others.push_back(guid);
        for (ObjectGuid const& guid : others)
            if (Creature* creature = me->GetMap()->GetCreature(guid))
                creature->DespawnOrUnsummon();
        HasWon();
    }

private:
    std::vector<Member> const _members;
    uint32 const _council;
    bool _hasBegun = false;
    bool _hasLost = false;
};

// A creature that fights beside its boss: it knows the instance and goes with the encounter.
struct AntorusAddAI : public ScriptedAI
{
    AntorusAddAI(Creature* creature) : ScriptedAI(creature), instance(creature->GetInstanceScript())
    {
        scheduler.ClearValidator();
    }

    void Reset() override
    {
        events.Reset();
        scheduler.CancelAll();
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
        scheduler.Update(diff);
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
};

// One of the bosses an AntorusCouncilAI has placed.
struct AntorusMemberAI : public AntorusAddAI
{
    AntorusMemberAI(Creature* creature) : AntorusAddAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override { SendAction(Council(), Antorus::ACTION_START); }
    void JustDied(Unit* /*killer*/) override { SendAction(Council(), Antorus::ACTION_STOP); }

protected:
    Creature* Council() const
    {
        TempSummon* summon = me->ToTempSummon();
        return summon ? summon->GetSummonerCreatureBase() : nullptr;
    }

    // All of them have one pool of health.
    void ShareWith(uint32 damage, std::initializer_list<uint32> members)
    {
        if (damage >= me->GetHealth())
            return;

        for (uint32 member : members)
            if (Creature* other = FindCreature(instance, member))
                if (other != me && other->IsAlive())
                    ShareDamage(other, damage);
    }
};
}

#endif // DEF_ANTORUS_DC_H
