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
 * The Arcway (map 1516): ids, the instance AI factory and the small helpers the files share.
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/TheArcway/). LegionCore is GPL-2.0-or-later.
 */

#ifndef DEF_THE_ARCWAY_DC_H
#define DEF_THE_ARCWAY_DC_H

#include "Containers.h"
#include "Creature.h"
#include "CreatureAIImpl.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "Player.h"
#include "PlayerMovementMgr.h"
#include "Position.h"
#include "ScriptedCreature.h"
#include "SpellInfo.h"
#include "TemporarySummon.h"
#include "WorldSession.h"
#include <algorithm>
#include <cmath>
#include <iterator>
#include <vector>

namespace TheArcway
{
#define ArcwayScriptName "instance_the_arcway"
constexpr char const* DataHeader = "ARW";

uint32 const EncounterCount = 5;
uint32 const MapTheArcway = 1516;

enum ArcwayDataTypes
{
    // Encounters in the order of the DungeonEncounter bits, also the ObjectData types of the bosses
    DATA_CORSTILAX              = 0,
    DATA_NALTIRA                = 1,
    DATA_IVANYR                 = 2,
    DATA_XAKAL                  = 3,
    DATA_VANDROS                = 4,

    // Creatures
    DATA_NIGHT_CRYSTAL          = 10,
    DATA_PIPE                   = 11,

    // GetData: 1 once Ivanyr, Corstilax, Xakal and Nal'tira are dead, in whatever order
    DATA_FOUR_ARE_DEAD          = 20
};

enum ArcwayPersistentData
{
    PERSISTENT_LAYOUT           = 0,    // which way through the Arcway is open: 1 south first, 2 north first
    PERSISTENT_BROOD            = 1,    // how much of Nal'tira's brood is dead; BROOD_IS_DEAD once she has come down
    PERSISTENT_VANDROS_INTRO    = 2,
    PERSISTENT_DATA_COUNT       = 3
};

enum ArcwayCreatures
{
    // Ivanyr
    NPC_IVANYR                  = 98203,
    NPC_NIGHT_CRYSTAL           = 98734,

    // Corstilax
    NPC_CORSTILAX               = 98205,
    NPC_PIPE_STALKER            = 99446,
    NPC_QUARANTINE              = 99560,
    NPC_SUPPRESSION_PROTOCOL    = 99628,
    NPC_DESTABILIZED_ORB        = 110863,

    // General Xakal
    NPC_XAKAL                   = 98206,
    NPC_FISSURE                 = 100342,
    NPC_DREAD_FELBAT            = 100393,

    // Nal'tira
    NPC_NALTIRA                 = 98207,
    NPC_BROOD_MANAFANG          = 98759,
    NPC_ENCHANTED_BROODLING     = 105876,
    NPC_VICIOUS_MANAFANG        = 110966,

    // Advisor Vandros
    NPC_VANDROS                 = 98208,
    NPC_CHRONO_SHARD            = 102849,
    NPC_TIMELESS_WRAITH         = 103130,

    // The oozes
    NPC_UNSTABLE_AMALGAMATION   = 98425,
    NPC_UNSTABLE_OOZE           = 98426,
    NPC_UNSTABLE_OOZELING       = 98435
};

enum ArcwayGameObjects
{
    GO_DOOR_A                   = 250272,   // the round hall to the south
    GO_DOOR_B                   = 250278,   // behind A
    GO_DOOR_C                   = 250434,   // the round hall to the north
    GO_DOOR_D_BOTTOM            = 250273,   // the northern stairs
    GO_DOOR_D_TOP               = 250274,
    GO_DOOR_G                   = 250275,
    GO_DOOR_K                   = 250276,   // the small round room to the south
    GO_DOOR_GRATE               = 252164    // the small round room to Vandros' hall
};

uint32 const BROOD_IS_DEAD = 100;

template <class AI, class T>
inline AI* GetArcwayAI(T* obj)
{
    return GetInstanceAI<AI>(obj, ArcwayScriptName);
}

#define RegisterArcwayCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetArcwayAI)

// True for a playerbot: it neither clicks what it has to click nor runs where it should.
inline bool IsBot(Unit const* unit)
{
    Player const* player = unit ? unit->ToPlayer() : nullptr;
    return player && player->GetSession() && player->GetSession()->IsBot();
}

inline bool CanFight(Player const* player)
{
    return player && player->IsAlive() && !player->IsGameMaster() && !player->GetMovementMgr().IsBeingTeleported();
}

// The living players of the map who are no game masters. A copy: a teleport or a death may change the map's list.
inline std::vector<Player*> GetFighters(Map* map)
{
    std::vector<Player*> players;
    for (auto const& ref : map->GetPlayers())
        if (Player* player = ref.GetSource())
            if (CanFight(player))
                players.push_back(player);

    return players;
}

inline std::vector<Player*> GetFighters(Map* map, Position const& center, float radius, float height = 15.0f)
{
    std::vector<Player*> players = GetFighters(map);
    std::erase_if(players, [&](Player* player)
    {
        return !player->IsWithinDist2d(&center, radius)
            || std::fabs(player->GetPositionZ() - center.GetPositionZ()) > height;
    });
    return players;
}

// Some of the players around the place, no one twice.
inline std::vector<Player*> PickFighters(Map* map, Position const& center, float radius, uint32 count,
    float height = 15.0f)
{
    std::vector<Player*> players = GetFighters(map, center, radius, height);
    Acore::Containers::RandomResize(players, count);
    return players;
}

inline Player* PickFighter(Map* map, Position const& center, float radius, float height = 15.0f)
{
    std::vector<Player*> const players = PickFighters(map, center, radius, 1, height);
    return players.empty() ? nullptr : players.front();
}

// Everybody a little apart from the others.
inline void MovePlayers(std::vector<Player*> const& players, Position const& to)
{
    uint8 count = 0;
    for (Player* player : players)
    {
        float const angle = float(count) * 1.2566f;
        float const distance = count ? 1.5f : 0.0f;
        ++count;
        player->NearTeleportTo(to.GetPositionX() + distance * std::cos(angle),
            to.GetPositionY() + distance * std::sin(angle), to.GetPositionZ() + 0.3f, to.GetOrientation());
    }
}

// Turns the unit on the client and on the server at once; cones and front destinations read the server's angle.
inline void FaceNow(Unit* unit, WorldObject const* target)
{
    float const angle = unit->GetAngle(target);
    unit->SetOrientation(angle);
    unit->SetFacingTo(angle);
}

// A cast straight ahead (cone, beam): the creature turns to its aim once and keeps the direction until the cast is
// over. UpdateVictim would turn it with its victim on the server, so the state holds its direction; UpdateAI has to ask
// IsRunning in every fight, this is where the state ends.
class AimedCast
{
public:
    bool Start(Creature* caster, WorldObject const* target, uint32 spellId)
    {
        FaceNow(caster, target);
        caster->SetTarget();
        _running = caster->CastSpell(caster, spellId, false) == SPELL_CAST_OK;
        if (_running)
            caster->AddUnitState(UNIT_STATE_ROTATING);
        else
            Release(caster);

        return _running;
    }

    bool IsRunning(Creature* caster)
    {
        if (_running && !caster->HasUnitState(UNIT_STATE_CASTING))
        {
            _running = false;
            caster->ClearUnitState(UNIT_STATE_ROTATING);
            Release(caster);
        }

        return _running;
    }

    void Stop(Creature* caster)
    {
        if (!_running)
            return;

        _running = false;
        caster->ClearUnitState(UNIT_STATE_ROTATING);
    }

private:
    static void Release(Creature* caster)
    {
        if (Unit* victim = caster->GetVictim())
            caster->SetTarget(victim->GetGUID());
    }

    bool _running = false;
};

// Bots do not step out of a cone or a circle: a spell a player walks out of takes at most a part of a bot's health.
inline void SpareBot(Unit const* victim, uint32& damage, DamageEffectType type, uint32 maxHealthPct = 25)
{
    if (type != DIRECT_DAMAGE && IsBot(victim))
        damage = std::min<uint32>(damage, victim->CountPctFromMaxHealth(maxHealthPct));
}

// Bosses are neither pushed nor pulled away.
inline void MakeSteadfast(Creature* creature)
{
    creature->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_KNOCK_BACK, true);
    creature->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_KNOCK_BACK_DEST, true);
    creature->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_PULL_TOWARDS, true);
    creature->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_PULL_TOWARDS_DEST, true);
}

// The entries that only show something: no one fights them, they join no fight and the script of a boss moves them.
inline bool IsHelper(Creature const* creature)
{
    switch (creature->GetEntry())
    {
        case NPC_PIPE_STALKER:
        case NPC_SUPPRESSION_PROTOCOL:
        case NPC_DESTABILIZED_ORB:
        case NPC_FISSURE:
        case NPC_CHRONO_SHARD:
        case NPC_QUARANTINE:
            return true;
        default:
            return false;
    }
}

// What Legion makes an area trigger of: an invisible helper wears the look at the place, the boss keeps the logic.
inline Creature* ShowSpell(Creature* owner, Position const& place, uint32 spellId, uint32 duration)
{
    Creature* helper = owner->SummonCreature(NPC_PIPE_STALKER, place, TEMPSUMMON_TIMED_DESPAWN, duration);
    if (helper)
        helper->CastSpell(helper, spellId, true);

    return helper;
}

// Straight to the place at this speed, whatever lies between.
inline void Glide(Creature* helper, Position const& to, float speed)
{
    helper->GetMotionMaster()->MovePoint(1, to, FORCED_MOVEMENT_RUN, speed, false);
}

// What the five bosses share: a field of marks, pools and bolts that runs on while they cast, helpers that join no
// fight, a cap for what bots take from things a player walks out of, and the end of the fight outside of their room.
struct ArcwayBossAI : public BossAI
{
    ArcwayBossAI(Creature* creature, uint32 bossId, float roomRadius) : BossAI(creature, bossId),
        _roomRadius(roomRadius)
    {
        MakeSteadfast(me);
    }

    void JustSummoned(Creature* summon) override
    {
        if (IsHelper(summon))
            summons.Summon(summon);
        else
            BossAI::JustSummoned(summon);
    }

    void DamageDealt(Unit* victim, uint32& damage, DamageEffectType type, SpellSchoolMask /*mask*/) override
    {
        SpareBot(victim, damage, type, _botCap);
    }

protected:
    // Four times a second in the fight, whatever the boss is doing.
    virtual void UpdateField(uint32 /*diff*/) { }

    // Before anything else in UpdateAI, once there is a victim. False when the fight is over.
    bool UpdateFight(uint32 diff)
    {
        _placeTime += diff;
        if (_placeTime >= 3 * IN_MILLISECONDS)
        {
            _placeTime = 0;
            if (me->GetExactDist2d(me->GetHomePosition()) > _roomRadius)
            {
                EnterEvadeMode(EVADE_REASON_BOUNDARY);
                return false;
            }
        }

        _fieldTime += diff;
        if (_fieldTime >= FieldInterval)
        {
            uint32 const passed = _fieldTime;
            _fieldTime = 0;
            UpdateField(passed);
        }

        events.Update(diff);
        return me->IsAlive() && !me->IsInEvadeMode();
    }

    void CastAt(Position const& place, uint32 spellId)
    {
        me->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), spellId, true);
    }

    // For spells that hit several times: this one takes at most botCap percent of a bot's health.
    void CastAt(Position const& place, uint32 spellId, uint32 botCap)
    {
        _botCap = botCap;
        CastAt(place, spellId);
        _botCap = _normalBotCap;
    }

    void SetNormalBotCap(uint32 botCap)
    {
        _botCap = botCap;
        _normalBotCap = botCap;
    }

    static uint32 constexpr FieldInterval = 250;

private:
    float _roomRadius;
    uint32 _normalBotCap = 25;
    uint32 _botCap = 25;
    uint32 _fieldTime = 0;
    uint32 _placeTime = 0;
};
}

#endif // DEF_THE_ARCWAY_DC_H
