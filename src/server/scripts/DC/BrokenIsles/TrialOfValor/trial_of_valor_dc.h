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
 * Trial of Valor (map 1648): ids, the instance AI factory and the small helpers the files share.
 *
 * Ported from ArgusCore 7.3.5 (src/server/scripts/BrokenIsles/TrialOfValor/ at aba56ec9) with the instance logic and
 * the audits of LegionCore 7.3.5 (src/server/scripts/Legion/TrialOfValor/ at 9fa16d1ff). Both are GPL-2.0-or-later.
 *
 * Four difficulties: 10, 25, 10 heroic, 25 heroic. They have the values of Legion's Normal and Heroic; what only its
 * Mythic or its Raid Finder has is not ported. Spells whose numbers differ have one id per difficulty
 * (spelldifficulty_dbc): whatever looks at an aura asks for the running id (SpellFor, HasAuraFor ... of the header of
 * the Siege of Orgrimmar, whose general helpers this raid uses).
 *
 * Legion's ground effects (AreaTriggers) do not exist in 3.3.5. Here they are zones the boss script watches
 * (TOVBossAI::AddZone): a mark on the ground with the look of the spell, an end of its own, and a check once a second.
 *
 * Helya, Odyn, Hymdall and Hyrja also stand in the five-mans Maw of Souls and Halls of Valor under other numbers:
 * every script of this raid carries _tov in its name.
 */

#ifndef DEF_TRIAL_OF_VALOR_DC_H
#define DEF_TRIAL_OF_VALOR_DC_H

#include "DC/Pandaria/SiegeOfOrgrimmar/siege_of_orgrimmar_dc.h"
#include "DC/Pandaria/pandaria_script_helpers.h"

namespace TrialOfValor
{
#define TOVScriptName "instance_trial_of_valor"
constexpr char const* DataHeader = "TOV";

uint32 const EncounterCount = 3;
uint32 const MapTrialOfValor = 1648;

enum TOVDataTypes
{
    // Encounters, in the order of the raid
    DATA_ODYN                   = 0,
    DATA_GUARM                  = 1,
    DATA_HELYA                  = 2,

    // Creatures and objects
    DATA_HYMDALL                = 10,
    DATA_HYRJA                  = 11,
    DATA_ODYN_CHEST             = 12,
    DATA_RUNE_GREEN             = 13,           // the five runes in the floor of Odyn's hall
    DATA_RUNE_BLUE              = 14,
    DATA_RUNE_YELLOW            = 15,
    DATA_RUNE_ORANGE            = 16,
    DATA_RUNE_PURPLE            = 17,

    // GetData / SetData, saved
    DATA_GREETING               = 20,           // DONE: Odyn has greeted the raid, his lieutenants can be fought
    DATA_HELYA_GUARDS           = 21            // DONE: the Kvaldir around Helya are dead, she can be fought
};

enum TOVPersistentData
{
    PERSIST_GREETING            = 0,
    PERSIST_HELYA_GUARDS        = 1,
    PERSIST_DATA_COUNT          = 2
};

enum TOVActions
{
    ACTION_FREE                 = 1,            // instance -> lieutenants, Helya: they can be fought now
    ACTION_ENGAGED              = 2,            // lieutenant -> Odyn
    ACTION_EVADES               = 3,            // lieutenant -> Odyn: it finds nobody to fight
    ACTION_SUBDUED              = 4,            // lieutenant -> Odyn: it is down to 25 percent
    ACTION_WITHDRAW             = 5,            // Odyn -> lieutenants
    ACTION_REJOIN               = 6,            // Odyn -> one lieutenant (heroic)
    ACTION_RESET                = 7,            // Odyn -> lieutenants
    ACTION_DONE                 = 8             // Odyn -> lieutenants
};

enum TOVCreatures
{
    // Odyn
    NPC_ODYN                    = 114263,
    NPC_HYRJA                   = 114360,
    NPC_HYMDALL                 = 114361,
    NPC_VALARJAR_RUNEBEARER     = 114996,
    NPC_SPEAR_OF_LIGHT          = 114467,
    NPC_DANCING_BLADE           = 114560,
    NPC_RAGING_TEMPEST          = 114485,

    // The spectators on the tiers of his hall (entries of the Halls of Valor)
    NPC_VALARJAR_MYSTIC         = 95834,
    NPC_VALARJAR_THUNDERCALLER  = 95842,
    NPC_STORMFORGED_SENTINEL    = 96574,
    NPC_VALARJAR_CHAMPION       = 97087,

    // Guarm
    NPC_GUARM                   = 114323,

    // Helya
    NPC_HELYA                   = 114537,
    NPC_BILEWATER_SLIME         = 114553,
    NPC_ORB_OF_CORRUPTION       = 114523,
    NPC_ORB_OF_CORROSION        = 114566,
    NPC_STRIKING_TENTACLE       = 114881,
    NPC_GRIPPING_TENTACLE       = 114900,
    NPC_GRIPPING_TENTACLE_ROOT_1 = 114901,
    NPC_GRIPPING_TENTACLE_ROOT_2 = 114905,
    NPC_GRIMELORD               = 114709,
    NPC_NIGHT_WATCH_MARINER     = 114809,
    NPC_DECAYING_MINION         = 114568,
    NPC_KVALDIR_LONGBOAT        = 115941,

    // The Kvaldir and their beasts around Helya; the first three also stand elsewhere in Helheim
    NPC_KVALDIR_REEFCALLER      = 114539,
    NPC_ANCIENT_BONETHRALL      = 114547,
    NPC_ROTSOUL_GIANT           = 114548,
    NPC_KVALDIR_CORAL_MAIDEN    = 114811,
    NPC_KVALDIR_TIDE_WITCH      = 114813,
    NPC_DARK_SERAPH             = 114922,
    NPC_DEEPBRINE_MONSTROSITY   = 114932,

    // Who comes to a victory
    NPC_VICTORY_ODYN            = 116760,
    NPC_VICTORY_HYMDALL         = 116761,
    NPC_VICTORY_SERAPH_1        = 116762,
    NPC_VICTORY_SERAPH_2        = 116763,
    NPC_VICTORY_EYIR            = 116818,
    NPC_VICTORY_HYRJA           = 116830
};

enum TOVGameObjects
{
    GO_ODYN_DOOR                = 246145,
    GO_RUNE_GREEN               = 245699,
    GO_RUNE_BLUE                = 245696,
    GO_RUNE_YELLOW              = 245695,
    GO_RUNE_ORANGE              = 245697,
    GO_RUNE_PURPLE              = 245698,
    GO_ODYN_CHEST_10            = 260526,       // Legion's own; the other three are copies (d_raid_loot.py)
    GO_ODYN_CHEST_25            = 1660526,
    GO_ODYN_CHEST_10H           = 1760526,
    GO_ODYN_CHEST_25H           = 1860526,

    GO_GUARM_DOOR_FRONT         = 266532,
    GO_GUARM_DOOR_BACK          = 266533,

    GO_LIGHT_RAY_1              = 266889,       // fall on Helya's throne once she is dead
    GO_LIGHT_RAY_2              = 266890
};

// The halves of the raid lie far apart on the map.
Position const OdynRoomCenter   = { 2428.83f, 528.594f, 748.995f, 0.00f };
Position const EntrancePos      = { 3207.87f, 529.281f, 633.148f, 3.09f };     // where a raid comes in
Position const HelheimPos       = { 3338.04f, 5874.24f, 118.219f, 5.49f };     // where Odyn's Sky Jump ends
Position const MistPos          = { 3660.70f, 5553.00f, -13.00f, 0.00f };      // the mist at the shore of Helheim ...
Position const MistBackPos      = { 3633.73f, 5581.62f, 0.49f, 2.31f };
Position const ThroneShorePos   = { 340.863f, 355.214f, 30.486f, 1.11f };      // ... leads to the shore of Guarm
Position const HelyaHomePos     = { 524.031f, 699.055f, 5.176f, 4.299f };
Position const StormheimPos     = { 2370.78f, 895.832f, 252.924f, 5.49f };     // the way out, on map 1220
uint32 const MapBrokenIsles     = 1220;

float const OdynRoomRadius      = 92.0f;
float const HelyaGuardRadius    = 130.0f;

template <class AI, class T>
inline AI* GetTOVAI(T* obj)
{
    return GetInstanceAI<AI>(obj, TOVScriptName);
}

#define RegisterTOVCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetTOVAI)
}

namespace DCTrialOfValor
{
using namespace DCPandariaSoO;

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

// Players in random order, tanks last, none of them closer than the gap to another one of the list. What falls down on
// several players at once then hits a heap of bots, which does not spread out, only one time.
inline std::vector<Player*> PickApart(Creature* source, float radius, std::size_t count, float gap,
    uint32 excludeAura = 0)
{
    std::vector<Player*> picked;
    for (Player* player : PickVictims(source, radius, 40, excludeAura))
    {
        if (picked.size() >= count)
            break;

        if (std::ranges::none_of(picked, [player, gap](Player* other) { return player->IsWithinDist2d(other, gap); }))
            picked.push_back(player);
    }

    return picked;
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
        place.GetPositionY() + distance * std::sin(angle), place.GetPositionZ() + 0.5f, place.GetOrientation());
}

// Puts a creature somewhere else at once.
inline void PutTo(Creature* creature, Position const& place)
{
    creature->NearTeleportTo(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), place.GetOrientation());
}

// The ways between the parts of the raid are clicks and gossip. Bots do neither: they go along with the first player
// who uses the way, all who stand around him and do not fight.
inline void BringBots(Player* leader, Position const& place, float radius = 60.0f)
{
    for (Player* player : GetFighters(leader->GetMap(), leader->GetPosition(), radius))
        if (player != leader && IsBot(player) && !player->IsInCombat())
            BringTo(player, place, 6.0f);
}

// The base of the raid's bosses: the wipe check, the zones on the ground and the frame of a fight.
struct TOVBossAI : public SoOBossAI
{
    TOVBossAI(Creature* creature, uint32 bossId, Position const& center, float radius) :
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

    [[nodiscard]] bool IsFighting() const { return instance->GetBossState(_boss) == IN_PROGRESS; }

    [[nodiscard]] std::vector<Player*> Fighters() const { return GetFighters(me->GetMap(), _center, _radius); }

    // What runs in every tick of a fight, also while the boss casts. False: UpdateAI has to end here. Without a victim
    // it serves a boss who lets others fight for him.
    bool RunFight(uint32 diff, bool needsVictim = true)
    {
        scheduler.Update(diff);
        if (needsVictim && !UpdateVictim())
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
            AddZone(mark, radius, spellId, botHealthPct);

        return mark;
    }

    // The same around a creature that is there already.
    void AddZone(Creature* mark, float radius, uint32 spellId, int32 botHealthPct = 8)
    {
        _zones.push_back({ mark->GetGUID(), radius, spellId, botHealthPct });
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

    // Something comes down on a place after a warning. The function gets the place and runs only while the fight goes
    // on.
    void After(Milliseconds delay, std::function<void()>&& then)
    {
        scheduler.Schedule(delay, [this, then = std::move(then)](TaskContext const& /*context*/)
        {
            if (me->IsAlive() && IsFighting())
                then();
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

    uint32 _fightTime = 0;

private:
    struct Zone
    {
        ObjectGuid mark;
        float radius;
        uint32 spellId;
        int32 botHealthPct;
    };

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
                    || std::ranges::find(hurt, key) != hurt.end())
                    continue;

                hurt.push_back(key);
                HurtIn(me, player, zone.spellId, zone.botHealthPct);
            }
        }
    }

    uint32 const _boss;
    std::vector<Zone> _zones;
    uint32 _zoneTime = 0;
    uint32 _timeLimit = 0;
};

// A creature that fights beside its boss: it knows the instance and goes with the encounter.
struct TOVAddAI : public ScriptedAI
{
    TOVAddAI(Creature* creature) : ScriptedAI(creature), instance(creature->GetInstanceScript()) { }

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

#endif // DEF_TRIAL_OF_VALOR_DC_H
