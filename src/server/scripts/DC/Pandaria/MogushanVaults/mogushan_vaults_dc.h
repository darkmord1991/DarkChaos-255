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
 * Mogu'shan Vaults (map 1008): ids, the instance AI factory and the small helpers the files of the raid share.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8 (src/server/scripts/Pandaria/MogushanVault/mogu_shan_vault.h at
 * 02665d9f). LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 * Four difficulties: 10, 25, 10 heroic, 25 heroic. The Raid Finder, Flex and achievement parts are not ported.
 *
 * Spells whose numbers differ between the difficulties have one id per difficulty here (spelldifficulty_dbc). A cast of
 * the MoP id picks the right one by itself; everything that looks at an aura has to ask for the running id. That is
 * what DCPandariaMSV::SpellFor and the functions built on it are for.
 */

#ifndef DEF_MOGUSHAN_VAULTS_DC_H
#define DEF_MOGUSHAN_VAULTS_DC_H

#include "Creature.h"
#include "CreatureAIImpl.h"
#include "EventProcessor.h"
#include "GameObject.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "Player.h"
#include "Position.h"
#include "ScriptMgr.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "TemporarySummon.h"
#include "WorldSession.h"
#include <algorithm>
#include <cmath>
#include <functional>
#include <vector>

namespace MogushanVaults
{
#define MSVScriptName "instance_mogushan_vaults"
constexpr char const* DataHeader = "MSV";

uint32 const EncounterCount = 6;
uint32 const MapMogushanVaults = 1008;

enum MSVDataTypes
{
    // Encounters, in the order of the raid
    DATA_STONE_GUARD            = 0,
    DATA_FENG                   = 1,
    DATA_GARAJAL                = 2,
    DATA_SPIRIT_KINGS           = 3,
    DATA_ELEGON                 = 4,
    DATA_WILL_OF_EMPEROR        = 5,

    // SetData / GetData
    DATA_KINGS_STORY            = 10,           // Cho has told the history of the kings: DONE opens their hall
    DATA_ABSENT_GUARDIAN        = 11,           // GetData: entry of the guardian that is missing with 10 players

    // Creatures
    DATA_STONE_GUARD_CONTROLLER = 20,
    DATA_JASPER_GUARDIAN        = 21,
    DATA_JADE_GUARDIAN          = 22,
    DATA_AMETHYST_GUARDIAN      = 23,
    DATA_COBALT_GUARDIAN        = 24,
    DATA_GHOST_ESSENCE          = 25,
    DATA_LOREWALKER_CHO         = 26,
    DATA_SPIRIT_KINGS_CONTROL   = 27,
    DATA_QIANG                  = 28,
    DATA_SUBETAI                = 29,
    DATA_MENG                   = 30,
    DATA_ZIAN                   = 31,
    DATA_INFINITE_ENERGY        = 32,
    DATA_ANCIENT_MOGU_MACHINE   = 33,
    DATA_QIN_XI                 = 34,
    DATA_JAN_XI                 = 35,

    // Gameobjects
    DATA_SHROUD_OF_REVERSAL     = 50,
    DATA_NULLIFICATION_BARRIER  = 51,
    DATA_FIST_STATUE            = 52,
    DATA_SPEAR_STATUE           = 53,
    DATA_STAFF_STATUE           = 54,
    DATA_SHIELD_STATUE          = 55,
    DATA_KINGS_WALL             = 56,
    DATA_ENERGY_PLATFORM        = 57,
    DATA_TITAN_DISCS            = 58,
    DATA_CELESTIAL_CONSOLE      = 59,
    DATA_ANCIENT_CONSOLE        = 60
};

enum MSVPersistentData
{
    PERSIST_ABSENT_GUARDIAN     = 0,            // 1-4
    PERSIST_KINGS_STORY         = 1,
    PERSIST_DATA_COUNT          = 2
};

// MoP ids, but two: 60009 and 60576 are held by older custom creatures of this server.
enum MSVCreatures : uint32
{
    NPC_LOREWALKER_CHO          = 61348,

    // The Stone Guard
    NPC_STONE_GUARD_CONTROLLER  = 60089,
    NPC_JASPER_GUARDIAN         = 59915,
    NPC_JADE_GUARDIAN           = 60043,
    NPC_AMETHYST_GUARDIAN       = 60047,
    NPC_COBALT_GUARDIAN         = 60051,
    NPC_COBALT_MINE             = 65803,
    NPC_LIVING_COBALT_CRYSTAL   = 60304,
    NPC_LIVING_JADE_CRYSTAL     = 60306,
    NPC_LIVING_JASPER_CRYSTAL   = 60307,
    NPC_LIVING_AMETHYST_CRYSTAL = 60308,
    NPC_STONE_QUILEN            = 2360576,      // MoP: 60576
    NPC_FRENZIED_STONE_QUILEN   = 60833,
    NPC_ENORMOUS_STONE_QUILEN   = 64183,

    // Feng the Accursed
    NPC_CURSED_MOGU_SCULPTURE_1 = 61989,
    NPC_CURSED_MOGU_SCULPTURE_2 = 61334,
    NPC_GHOST_ESSENCE           = 62004,
    NPC_FENG                    = 2360009,      // MoP: 60009
    NPC_LIGHTNING_FIST          = 60241,
    NPC_WILDFIRE_SPARK          = 60438,
    NPC_SIPHONING_SHIELD        = 60627,
    NPC_SOUL_FRAGMENT           = 60781,

    // Gara'jal the Spiritbinder
    NPC_GARAJAL                 = 60143,
    NPC_ZANDALARI_WAR_WYVERN    = 60385,
    NPC_ZANDALARI_SKULLCHARGER  = 60375,
    NPC_ZANDALARI_FIRE_DANCER   = 60402,
    NPC_ZANDALARI_INFILTRATOR   = 60381,
    NPC_ZANDALARI_PTERROR_WING  = 60384,
    NPC_ZANDALARI_TERROR_RIDER  = 60386,
    NPC_SHADOWY_MINION_REAL     = 60940,
    NPC_SHADOWY_MINION_SPIRIT   = 60184,
    NPC_SEVERER_OF_SOULS        = 62003,
    NPC_SPIRIT_TOTEM            = 60240,
    NPC_TROLL_EXPLOSIVES        = 60644,

    // The Spirit Kings
    NPC_SPIRIT_KINGS_CONTROLLER = 60984,
    NPC_ZIAN                    = 60701,
    NPC_MENG                    = 60708,
    NPC_QIANG                   = 60709,
    NPC_SUBETAI                 = 60710,
    NPC_FLANKING_MOGU           = 60847,
    NPC_PINNING_ARROW           = 60958,
    NPC_UNDYING_SHADOW          = 60731,
    NPC_STORY_ZIAN              = 61421,
    NPC_STORY_QIANG             = 61423,
    NPC_STORY_SUBETAI           = 61427,
    NPC_STORY_MENG              = 61429,
    NPC_SORCERER_MOGU           = 61250,
    NPC_MOUNTED_MOGU            = 61341,
    NPC_MOGU_ARCHER             = 61345,
    NPC_KINGSGUARD              = 61347,

    // Elegon
    NPC_ELEGON                  = 60410,
    NPC_EMPYREAL_FOCUS          = 60776,
    NPC_CELESTIAL_PROTECTOR     = 60793,
    NPC_INFINITE_ENERGY         = 65293,
    NPC_ENERGY_CHARGE           = 60913,
    NPC_COSMIC_SPARK            = 62618,
    NPC_MOGUSHAN_ARCANIST       = 64063,
    NPC_MOGUSHAN_WARDEN         = 64061,
    NPC_MOGUSHAN_WARDEN_2       = 64947,
    NPC_MOGUSHAN_ENGINE_KEEPER  = 64068,

    // Will of the Emperor
    NPC_QIN_XI                  = 60399,
    NPC_JAN_XI                  = 60400,
    NPC_EMPERORS_RAGE           = 60396,
    NPC_EMPERORS_STRENGTH       = 60397,
    NPC_EMPERORS_COURAGE        = 60398,
    NPC_TITAN_SPARK             = 60480,
    NPC_ANCIENT_MOGU_MACHINE    = 60648,
    NPC_MOGUSHAN_SECRET_KEEPER  = 61131,
    NPC_SHAN_XI_WATERSHAPER     = 61139
};

enum MSVGameObjects
{
    GO_STONE_GUARD_ENTRANCE     = 214497,
    GO_STONE_GUARD_EXIT         = 214526,
    GO_FENG_FENCE               = 214452,       // both ways
    GO_FENG_EXIT                = 214696,
    GO_GARAJAL_FENCE            = 213933,       // both ways
    GO_GARAJAL_EXIT             = 213285,
    GO_KINGS_WIND_WALL          = 215114,
    GO_KINGS_MYSTERIOUS_WALL    = 213373,       // between the gallery of the kings' history and their hall
    GO_ELEGON_APPROACH          = 213244,       // behind the kings
    GO_CELESTIAL_DOOR           = 214412,
    GO_EMPERORS_APPROACH        = 213258,
    GO_TERRACOTTA_DOOR          = 211603,

    GO_SHROUD_OF_REVERSAL       = 211628,
    GO_NULLIFICATION_BARRIER    = 211626,
    GO_SPEAR_STATUE             = 213245,
    GO_FIST_STATUE              = 213246,
    GO_SHIELD_STATUE            = 213247,
    GO_STAFF_STATUE             = 213248,

    GO_ENERGY_PLATFORM          = 213526,
    GO_TITAN_DISCS              = 213506,
    GO_TITAN_RING_1             = 213527,
    GO_TITAN_RING_2             = 213528,
    GO_TITAN_RING_3             = 213529,
    GO_MOGU_RUNE_FIRST          = 213937,
    GO_MOGU_RUNE_LAST           = 213955,
    GO_CELESTIAL_CONSOLE        = 211650,
    GO_ANCIENT_CONSOLE          = 211584
};

enum MSVSharedSpells
{
    SPELL_BERSERK               = 26662
};

enum MSVActions
{
    ACTION_ENCOUNTER_START      = 1,
    ACTION_ENCOUNTER_RESET,
    ACTION_ENCOUNTER_WON,

    // The Stone Guard
    ACTION_START_PETRIFICATION,
    ACTION_OVERLOAD_DONE,
    ACTION_POWER_DOWN,

    // The Spirit Kings
    ACTION_KING_ACTIVATE,
    ACTION_KING_VANQUISHED,
    ACTION_KING_LOW,
    ACTION_STORY_START,

    // Elegon
    ACTION_CONSOLE_USED,
    ACTION_CHARGE_ARRIVED,
    ACTION_FOCUS_DIED
};

template <class AI, class T>
inline AI* GetMSVAI(T* obj)
{
    return GetInstanceAI<AI>(obj, MSVScriptName);
}

#define RegisterMSVCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetMSVAI)
#define RegisterMSVGameObjectAI(ai_name) RegisterGameObjectAIWithFactory(ai_name, GetMSVAI)
}

namespace DCPandariaMSV
{
// The id a spell has on the difficulty of the object's map. The same id for spells without own numbers per difficulty.
inline uint32 SpellFor(WorldObject const* object, uint32 spellId)
{
    return sSpellMgr->GetSpellIdForDifficulty(spellId, object);
}

inline bool HasAuraFor(Unit const* unit, uint32 spellId)
{
    return unit->HasAura(SpellFor(unit, spellId));
}

inline Aura* GetAuraFor(Unit* unit, uint32 spellId, ObjectGuid casterGuid = ObjectGuid::Empty)
{
    return unit->GetAura(SpellFor(unit, spellId), casterGuid);
}

inline void RemoveAuraFor(Unit* unit, uint32 spellId, ObjectGuid casterGuid = ObjectGuid::Empty)
{
    unit->RemoveAurasDueToSpell(SpellFor(unit, spellId), casterGuid);
}

// Takes the aura off everybody on the object's map.
inline void RemoveAuraFromPlayers(WorldObject const* object, uint32 spellId)
{
    uint32 const id = SpellFor(object, spellId);
    for (auto const& ref : object->GetMap()->GetPlayers())
        if (Player* player = ref.GetSource())
            player->RemoveAurasDueToSpell(id);
}

// True for a playerbot: it neither clicks what it has to click nor gathers where it should.
inline bool IsBot(Unit const* unit)
{
    Player const* player = unit->ToPlayer();
    return player && player->GetSession() && player->GetSession()->IsBot();
}

// Players who take part: alive, no game master, within the radius (0 = anywhere on the map) of the centre.
// The list is for the current call only.
inline std::vector<Player*> GetFighters(Map* map, Position const& center, float radius = 0.0f)
{
    std::vector<Player*> fighters;
    for (auto const& ref : map->GetPlayers())
        if (Player* player = ref.GetSource())
            if (player->IsInWorld() && player->IsAlive() && !player->IsGameMaster()
                && (radius <= 0.0f || player->IsWithinDist2d(&center, radius)))
                fighters.push_back(player);

    return fighters;
}

// True while a player who is no bot fights around the centre.
inline bool HasHuman(Map* map, Position const& center, float radius = 0.0f)
{
    for (Player* player : GetFighters(map, center, radius))
        if (!IsBot(player))
            return true;

    return false;
}

inline bool IsWipe(Map* map, Position const& center, float radius)
{
    return GetFighters(map, center, radius).empty();
}

// Turns the unit on the client and on the server at once; cones and front destinations read the server's angle.
inline void FaceNow(Unit* unit, float angle)
{
    unit->SetOrientation(angle);
    unit->SetFacingTo(angle);
}

inline void FaceNow(Unit* unit, WorldObject const* target)
{
    FaceNow(unit, unit->GetAngle(target));
}

// A cast straight ahead (cone, beam): the creature turns to its aim once and keeps the direction until the cast is
// over. UpdateVictim would turn it with its victim, so UpdateAI has to return while IsRunning says so.
class AimedCast
{
public:
    bool Start(Creature* caster, float angle, uint32 spellId)
    {
        FaceNow(caster, angle);
        caster->SetTarget();
        _running = caster->CastSpell(caster, spellId, false) == SPELL_CAST_OK;
        if (!_running)
            Release(caster);

        return _running;
    }

    bool Start(Creature* caster, WorldObject const* target, uint32 spellId)
    {
        return Start(caster, caster->GetAngle(target), spellId);
    }

    bool IsRunning(Creature* caster)
    {
        if (_running && !caster->HasUnitState(UNIT_STATE_CASTING))
        {
            _running = false;
            Release(caster);
        }

        return _running;
    }

private:
    static void Release(Creature* caster)
    {
        if (Unit* victim = caster->GetVictim())
            caster->SetTarget(victim->GetGUID());
    }

    bool _running = false;
};

// Bots do not step out of a cone or a circle. What a player has to walk out of takes at most a part of a bot's health.
inline int32 SpareBot(Unit const* target, int32 damage, int32 maxHealthPct = 30)
{
    return IsBot(target) ? std::min<int32>(damage, int32(target->CountPctFromMaxHealth(maxHealthPct))) : damage;
}

// DoAction of a creature, if it is there and has its AI.
inline void SendAction(Creature* creature, int32 action)
{
    if (creature && creature->IsAlive() && creature->IsAIEnabled)
        creature->AI()->DoAction(action);
}

// The point dist yards from the origin along the angle, on the origin's height.
inline Position PointFrom(Position const& origin, float dist, float angle)
{
    return Position(origin.GetPositionX() + dist * std::cos(angle), origin.GetPositionY() + dist * std::sin(angle),
        origin.GetPositionZ(), angle);
}

// Keeps an aura on the target for the given time from now on. For ground effects that were area triggers in MoP:
// whoever stands in them gets this again and again, and the aura runs out by itself once the ground effect is gone.
inline void HoldAura(Unit* caster, Unit* target, uint32 spellId, Milliseconds time)
{
    uint32 const id = SpellFor(caster, spellId);
    Aura* aura = target->GetAura(id);
    if (!aura)
        aura = caster->AddAura(id, target);

    if (aura)
        aura->SetDuration(int32(time.count()));
}

// Shows the picture of an aura whose beats a script works out itself: its periodic effects never run. Not for an aura
// the unit has already, a second one would start the beats again.
inline void ShowOnly(Unit* unit, uint32 spellId)
{
    if (unit->HasAura(spellId))
        return;

    if (Aura* aura = unit->AddAura(spellId, unit))
        for (uint8 i = 0; i < MAX_SPELL_EFFECTS; ++i)
            if (AuraEffect* effect = aura->GetEffect(i))
                effect->SetPeriodic(false);
}

// The damage of a spell's effect on one unit, without a cast. For spells a player would cast on his own raid (they
// would put the raid in combat with itself) and for damage whose targets and share a script works out.
inline void StrikeWith(Unit* caster, Unit* victim, uint32 spellId, float factor = 1.0f, SpellEffIndex effect = EFFECT_0)
{
    SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(SpellFor(caster, spellId));
    if (!spellInfo || !victim->IsAlive() || victim->IsImmunedToDamage(caster, spellInfo))
        return;

    uint32 damage = uint32(std::max<int32>(0, spellInfo->Effects[effect].CalcValue(caster)) * factor);
    damage = caster->SpellDamageBonusDone(victim, spellInfo, damage, SPELL_DIRECT_DAMAGE, effect);
    damage = victim->SpellDamageBonusTaken(caster, spellInfo, damage, SPELL_DIRECT_DAMAGE);

    SpellNonMeleeDamage log(caster, victim, spellInfo, spellInfo->GetSchoolMask());
    caster->CalculateSpellDamageTaken(&log, int32(damage), spellInfo);
    Unit::DealDamageMods(victim, log.damage, &log.absorb);
    caster->SendSpellNonMeleeDamageLog(&log);
    caster->DealSpellDamage(&log, true);
}

// A summon that is only scenery or a carrier of effects: nobody can pick or fight it.
inline void MakeProp(Creature* creature)
{
    creature->SetReactState(REACT_PASSIVE);
    creature->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
}

// Calls the function on the unit every interval until it returns false. The event dies with the unit, so the
// function needs no pointer of its own. For auras whose MoP effect (area trigger, 4th effect) has no tick here.
class PulseEvent : public BasicEvent
{
public:
    PulseEvent(Unit* owner, Milliseconds interval, std::function<bool(Unit*)>&& pulse) :
        _owner(owner), _interval(interval), _pulse(std::move(pulse)) { }

    bool Execute(uint64 /*time*/, uint32 /*diff*/) override
    {
        if (!_pulse(_owner))
            return true;

        _owner->m_Events.AddEventAtOffset(this, _interval);
        return false;
    }

private:
    Unit* _owner;
    Milliseconds _interval;
    std::function<bool(Unit*)> _pulse;
};

inline void Pulse(Unit* owner, Milliseconds interval, std::function<bool(Unit*)>&& pulse)
{
    owner->m_Events.AddEventAtOffset(new PulseEvent(owner, interval, std::move(pulse)), interval);
}

// For creatures that share their health: takes a blow on one of them off another. It counts as the players' damage
// there too. Without that the one who is hit last can fall without loot and credit, because the core asks for half
// its health.
inline void ShareDamage(Creature* creature, uint32 damage)
{
    creature->SetHealth(creature->GetHealth() > damage ? creature->GetHealth() - damage : 1);
    creature->LowerPlayerDamageReq(damage);
}

// Kills a creature the players have fought through a shared health pool: the reward must not depend on who hit it. With
// a centre the loot goes to the group of somebody who is there at the end, not of whoever has tapped it at some time.
inline void KillForPlayers(Creature* creature, Position const* center = nullptr, float radius = 0.0f)
{
    if (!creature->IsAlive())
        return;

    if (center)
    {
        std::vector<Player*> const fighters = GetFighters(creature->GetMap(), *center, radius);
        if (!fighters.empty())
            creature->SetLootRecipient(fighters.front());
        else if (!creature->hasLootRecipient())
            // The last blow was an effect of a player who is dead by now.
            for (auto const& ref : creature->GetMap()->GetPlayers())
                if (Player* player = ref.GetSource())
                    if (!player->IsGameMaster())
                    {
                        creature->SetLootRecipient(player);
                        break;
                    }
    }

    creature->LowerPlayerDamageReq(creature->GetMaxHealth());

    // By a player's hand when there is one: the seasonal chest does not count a creature that kills itself.
    Player* killer = creature->GetLootRecipient();
    if (killer && killer->IsInMap(creature))
        Unit::Kill(killer, creature);
    else
        Unit::Kill(creature, creature);
}

// The credit of a fight against several belongs to its controller, and nobody kills that one: the seasonal chest and
// the other counters of slain bosses hear it from here, once for the whole encounter.
inline void ReportKill(Creature* controller, Position const& center, float radius)
{
    std::vector<Player*> const fighters = GetFighters(controller->GetMap(), center, radius);
    if (!fighters.empty())
        sScriptMgr->OnPlayerCreatureKill(fighters.front(), controller);
}
}

#endif // DEF_MOGUSHAN_VAULTS_DC_H
