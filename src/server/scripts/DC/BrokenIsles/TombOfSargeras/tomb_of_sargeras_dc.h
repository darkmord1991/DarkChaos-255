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
 * Tomb of Sargeras (map 1676): ids, the instance AI factory and the small helpers the files of the raid share.
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/TombOfSargeras/), GPL-2.0-or-later like TrinityCore, on
 * which it is built. The helpers come from this project's Siege of Orgrimmar.
 * Four difficulties: 10, 25, 10 heroic, 25 heroic. Raid Finder, Mythic and achievement parts are not ported.
 *
 * Spells whose numbers differ between the difficulties have one id per difficulty here (spelldifficulty_dbc). A cast of
 * the Legion id picks the right one by itself; everything that looks at an aura has to ask for the running id. That is
 * what DCLegionToS::SpellFor and the functions built on it are for.
 *
 * Legion's Area Triggers do not exist on 3.3.5: an invisible trigger with a pulse of its own takes their place
 * (PlacePool), or the script looks at the distances itself. Each has an end of its own.
 */

#ifndef DEF_TOMB_OF_SARGERAS_DC_H
#define DEF_TOMB_OF_SARGERAS_DC_H

#include "Containers.h"
#include "Creature.h"
#include "CreatureAIImpl.h"
#include "CreatureTextMgr.h"
#include "DC/CrossSystem/PhaseLayers.h"
#include "EventProcessor.h"
#include "GameObject.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "Player.h"
#include "Position.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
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

namespace TombOfSargeras
{
#define ToSDataHeader "TOS"
#define ToSScriptName "instance_tomb_of_sargeras_dc"

enum ToSDataTypes
{
    // Encounters
    DATA_GOROTH                     = 0,
    DATA_DEMONIC_INQUISITION        = 1,
    DATA_HARJATAN                   = 2,
    DATA_SISTERS_OF_THE_MOON        = 3,
    DATA_MISTRESS_SASSZINE          = 4,
    DATA_DESOLATE_HOST              = 5,
    DATA_MAIDEN_OF_VIGILANCE        = 6,
    DATA_FALLEN_AVATAR              = 7,
    DATA_KILJAEDEN                  = 8,
    MAX_ENCOUNTER                   = 9,

    // Creatures
    DATA_ATRIGAN                    = 20,
    DATA_BELAC                      = 21,
    DATA_KASPARIAN                  = 22,
    DATA_LUNASPYRE                  = 23,
    DATA_YATHAE                     = 24,
    DATA_ENGINE_OF_SOULS            = 25,
    DATA_SOUL_QUEEN_DEJAHNA         = 26,
    DATA_SASSZINE_BALCONY           = 28,
    DATA_HOST_BODY                  = 30,

    // Objects
    DATA_ALTAR                      = 43,

    // SetGUID, to the Maiden of Vigilance
    DATA_FELL_INTO_SHAFT            = 60,
    DATA_WRONG_COLOUR               = 61
};

enum ToSCreatures : uint32
{
    // Story
    NPC_KHADGAR                     = 119726,
    NPC_VELEN                       = 119728,
    NPC_ILLIDAN                     = 119729,
    NPC_MAIEV                       = 119730,
    NPC_DURGAN                      = 119777,
    NPC_AEGWYNN                     = 119723,
    NPC_ATRIGAN_INTRO               = 120996,
    NPC_SASSZINE_BALCONY            = 121184,
    NPC_SASSZINE_OUTRO              = 121190,
    NPC_TIDESCALE_WITCH             = 121011,
    NPC_TIDESCALE_LEGIONNAIRE       = 117123,
    NPC_KILJAEDEN_AVATAR            = 120867,
    NPC_HAMMER_1                    = 121494,
    NPC_HAMMER_2                    = 121111,
    NPC_TEARS_1                     = 121495,
    NPC_TEARS_2                     = 121110,
    NPC_TIDESTONE_1                 = 121496,
    NPC_TIDESTONE_2                 = 121105,

    // Trash with a part in a script
    NPC_LUNAR_ARCHER                = 120721,
    NPC_GUARDIAN_SENTRY             = 120777,

    // Goroth
    NPC_GOROTH                      = 115844,
    NPC_INFERNAL_SPIKE              = 116976,

    // Demonic Inquisition
    NPC_ATRIGAN                     = 116689,
    NPC_BELAC                       = 116691,

    // Harjatan
    NPC_HARJATAN                    = 116407,
    NPC_RAZORJAW_WAVEMENDER         = 116569,
    NPC_RAZORJAW_GLADIATOR          = 117596,

    // Sisters of the Moon
    NPC_KASPARIAN                   = 118523,
    NPC_LUNASPYRE                   = 118518,
    NPC_YATHAE                      = 118374,
    NPC_MOONTALON                   = 119205,

    // Mistress Sassz'ine
    NPC_SASSZINE                    = 115767,
    NPC_ABYSS_STALKER               = 115795,
    NPC_ELECTRIFYING_JELLYFISH      = 115896,
    NPC_RAZORJAW_WAVERUNNER         = 115902,

    // The Desolate Host
    NPC_SWIRLING_SOULS              = 120988,
    NPC_DESOLATE_HOST               = 119072,
    NPC_ENGINE_OF_SOULS             = 118460,
    NPC_SOUL_QUEEN_DEJAHNA          = 118462,
    NPC_REANIMATED_TEMPLAR          = 118715,
    NPC_GHASTLY_BONEWARDEN          = 118728,
    NPC_FALLEN_PRIESTESS            = 118729,
    NPC_SOUL_RESIDUE                = 118730,

    // Maiden of Vigilance
    NPC_MAIDEN_OF_VIGILANCE         = 118289,
    NPC_FRAGMENT_OF_CREATION        = 118640,
    NPC_FRAGMENT_OF_OBLITERATION    = 118643,

    // Fallen Avatar
    NPC_FALLEN_AVATAR               = 116939,
    NPC_AVATAR_MAIDEN               = 117264,
    NPC_CONTAINMENT_PYLON           = 117279,
    NPC_CORRUPTED_BLADE             = 119158,

    // Kil'jaeden
    NPC_KILJAEDEN                   = 117269,
    NPC_ERUPTING_REFLECTION         = 119206,
    NPC_WAILING_REFLECTION          = 119107,
    NPC_SHADOWSOUL                  = 121193,
    NPC_ILLIDAN_KILJAEDEN           = 121227,
    NPC_DEMONIC_OBELISK             = 120270
};

enum ToSGameObjects : uint32
{
    GO_GOROTH_SOUTH                 = 268514,
    GO_GOROTH_STAIRS                = 268580,
    GO_GOROTH_FIRE_SOUTH            = 269973,
    GO_GOROTH_FIRE_WEST             = 269974,
    GO_GOROTH_FIRE_EAST             = 269975,
    GO_DOOR_TO_SISTERS              = 268750,
    GO_DOOR_TO_HOST                 = 268752,
    GO_ALTAR                        = 269164,
    GO_INQUISITION_DOOR             = 268579,
    GO_HAMMER_PLUG                  = 269780,
    GO_HARJATAN_DOOR                = 269192,
    GO_MISTRESS_DOOR                = 269120,
    GO_SASSZINE_DOOR                = 269976,
    GO_TIDESTONE_PLUG               = 269782,
    GO_SISTERS_DOOR                 = 269045,
    GO_HOST_DOOR_1                  = 268749,
    GO_HOST_DOOR_2                  = 269781,
    GO_TEARS_PLUG                   = 269779,
    GO_MAIDEN_DOOR                  = 269988,
    GO_AVATAR_DOOR                  = 269262,
    GO_AVATAR_STORM                 = 269987,
    GO_KILJAEDEN_BRIDGE_1           = 271126,
    GO_KILJAEDEN_BRIDGE_2           = 271127,
    GO_KILJAEDEN_CHEST              = 271099
};

enum ToSActions
{
    ACTION_CAST_ONE,
};

template <class AI, class T>
inline AI* GetToSAI(T* obj)
{
    return GetInstanceAI<AI>(obj, ToSScriptName);
}

#define RegisterToSCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetToSAI)
#define RegisterToSGameObjectAI(ai_name) RegisterGameObjectAIWithFactory(ai_name, GetToSAI)
}

namespace DCLegionToS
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

// Nobody is left who fights: those a boss has charmed fight for it.
inline bool IsWipe(Map* map, Position const& center, float radius)
{
    for (Player* player : GetFighters(map, center, radius))
        if (!player->IsCharmed())
            return false;

    return true;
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
// over. UpdateVictim would turn it with its victim on the server, so the state holds its direction; UpdateAI has to ask
// IsRunning in every fight, this is where the state ends.
class AimedCast
{
public:
    bool Start(Creature* caster, float angle, uint32 spellId)
    {
        FaceNow(caster, angle);
        caster->SetTarget();
        _running = caster->CastSpell(caster, spellId, false) == SPELL_CAST_OK;
        if (_running)
            caster->AddUnitState(UNIT_STATE_ROTATING);
        else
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
            caster->ClearUnitState(UNIT_STATE_ROTATING);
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

// Keeps an aura on the target for the given time from now on. For ground effects that were area triggers in Legion:
// whoever stands in them gets this again and again, and the aura runs out by itself once the ground effect is gone.
inline Aura* HoldAura(Unit* caster, Unit* target, uint32 spellId, Milliseconds time)
{
    uint32 const id = SpellFor(caster, spellId);
    Aura* aura = target->GetAura(id);
    if (!aura)
        aura = caster->AddAura(id, target);

    if (aura)
    {
        // Without an end of its own it would stay for good.
        if (aura->IsPermanent())
            aura->SetMaxDuration(int32(time.count()));
        aura->SetDuration(int32(time.count()));
    }

    return aura;
}

// The number of a spell's effect on the running difficulty.
inline int32 ValueOf(Unit const* caster, uint32 spellId, SpellEffIndex effect = EFFECT_0)
{
    SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(SpellFor(caster, spellId));
    return spellInfo ? spellInfo->Effects[effect].CalcValue(caster) : 0;
}

// Damage of a script on one unit in the name of a spell, without a cast. For spells a player would cast on his own raid
// (they would put the raid in combat with itself) and for damage whose targets and share a script works out.
inline void StrikeFor(Unit* caster, Unit* victim, uint32 spellId, int32 amount)
{
    SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(SpellFor(caster, spellId));
    if (!spellInfo || amount <= 0 || !victim->IsAlive() || victim->IsImmunedToDamage(caster, spellInfo))
        return;

    uint32 damage = caster->SpellDamageBonusDone(victim, spellInfo, uint32(amount), SPELL_DIRECT_DAMAGE, EFFECT_0);
    damage = victim->SpellDamageBonusTaken(caster, spellInfo, damage, SPELL_DIRECT_DAMAGE);

    SpellNonMeleeDamage log(caster, victim, spellInfo, spellInfo->GetSchoolMask());
    caster->CalculateSpellDamageTaken(&log, int32(damage), spellInfo);
    Unit::DealDamageMods(victim, log.damage, &log.absorb);
    caster->SendSpellNonMeleeDamageLog(&log);
    caster->DealSpellDamage(&log, true);
}

// The same with the number of the spell's own effect.
inline void StrikeWith(Unit* caster, Unit* victim, uint32 spellId, float factor = 1.0f, SpellEffIndex effect = EFFECT_0)
{
    StrikeFor(caster, victim, spellId, int32(ValueOf(caster, spellId, effect) * factor));
}

// The same for what a player has to walk out of: a bot loses at most a part of its health.
inline void StrikeSparing(Unit* caster, Unit* victim, uint32 spellId, int32 botHealthPct = 30, float factor = 1.0f)
{
    StrikeFor(caster, victim, spellId, SpareBot(victim, int32(ValueOf(caster, spellId) * factor), botHealthPct));
}

inline bool IsTank(Unit* unit)
{
    Player* player = unit->ToPlayer();
    return player && player->HasTankSpec();
}

// One of the fighters around the centre who fulfils the condition; nobody if there is none.
inline Player* PickFighter(Map* map, Position const& center, float radius,
    std::function<bool(Player*)> const& condition = nullptr)
{
    std::vector<Player*> fighters = GetFighters(map, center, radius);
    if (condition)
        fighters.erase(std::remove_if(fighters.begin(), fighters.end(), [&condition](Player* player)
        {
            return !condition(player);
        }), fighters.end());

    return fighters.empty() ? nullptr : fighters[urand(0, uint32(fighters.size()) - 1)];
}

// Somebody other than the one who holds the creature, and no tank if there is anybody else.
inline Player* PickFarFighter(Creature* creature, Position const& center, float radius)
{
    if (Player* player = PickFighter(creature->GetMap(), center, radius, [creature](Player* fighter)
        { return fighter != creature->GetVictim() && !IsTank(fighter); }))
        return player;

    if (Player* player = PickFighter(creature->GetMap(), center, radius, [creature](Player* fighter)
        { return fighter != creature->GetVictim(); }))
        return player;

    return PickFighter(creature->GetMap(), center, radius);
}

// A summon that is only scenery or a carrier of effects: nobody can pick or fight it, and it runs after nobody.
inline void MakeProp(Creature* creature)
{
    creature->SetReactState(REACT_PASSIVE);
    creature->SetCombatMovement(false);
    creature->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
}

// Calls the function on the unit every interval until it returns false. The event dies with the unit, so the
// function needs no pointer of its own. For auras whose Legion effect (area trigger, 4th effect) has no tick here.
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

// Hidden creatures wait in a phase of their own: nobody sees, hits or wakes them there.
uint32 const HiddenPhase = 0x8000;

inline void SetShown(Creature* creature, bool shown)
{
    creature->SetPhaseMask(shown ? uint32(PHASEMASK_NORMAL) : HiddenPhase, true);
}

inline bool IsShown(Creature const* creature)
{
    return (creature->GetPhaseMask() & PHASEMASK_NORMAL) != 0;
}

// A phase of its own for players of one half of a raid. It hangs on a layer (PhaseLayers.h): it is not saved and falls
// off at logout; the instance takes it off everybody who enters or leaves.
inline void EnterOwnPhase(Player* player, uint32 phaseMask)
{
    player->SetPhaseLayer(DarkChaos::PhaseLayers::ZoneScript, phaseMask, true);
}

inline void LeaveOwnPhase(Player* player)
{
    if (player->HasPhaseLayer(DarkChaos::PhaseLayers::ZoneScript))
        player->ClearPhaseLayer(DarkChaos::PhaseLayers::ZoneScript);
}

// A creature or object of the raid by its DATA_ number. Works for all of them, also for those the instance keeps by
// their place (GetCreature and GetGameObject of the instance script do not know these).
inline Creature* FindCreature(InstanceScript const* instance, uint32 type)
{
    return instance->instance->GetCreature(instance->GetGuidData(type));
}

inline GameObject* FindObject(InstanceScript const* instance, uint32 type)
{
    return instance->instance->GetGameObject(instance->GetGuidData(type));
}

// Out of combat for good and friendly: the end of a fight that nobody dies in.
inline void YieldFight(Creature* creature)
{
    creature->InterruptNonMeleeSpells(false);
    creature->RemoveAllAuras();
    // After the auras: the scripts of some of them hand the unit back to the fight when they end.
    creature->SetReactState(REACT_PASSIVE);
    creature->AttackStop();
    creature->CombatStop(true);
    creature->GetThreatMgr().ClearAllThreat();
    creature->GetThreatMgr().RemoveMeFromThreatLists();
    if (creature->IsAIEnabled)
        creature->AI()->EngagementOver();
    creature->GetMotionMaster()->Clear();
    creature->GetMotionMaster()->MoveIdle();
    creature->StopMoving();
    creature->SetFaction(FACTION_FRIENDLY);
}

// The reward of an encounter without a corpse of its own: the credit of instance_encounters (once; a second call finds
// it done) and the lockout. It does not ask how much damage the players did, unlike the loot and the credit of a kill
// (Creature::IsDamageEnoughForLootingAndReward).
inline void CreditEncounter(Creature* source, uint32 creditEntry)
{
    Map* map = source->GetMap();
    map->UpdateEncounterState(ENCOUNTER_CREDIT_KILL_CREATURE, creditEntry, source);
    if (InstanceMap* instanceMap = map->ToInstanceMap())
        instanceMap->PermBindAllPlayers();
}

// Nobody lands the last blow on a boss that yields, so no kill hook runs: the seasonal chest and the other counters of
// slain bosses hear it from here. Call it as long as the boss knows who has a right to the loot.
inline void ReportKill(Creature* boss)
{
    Player* victor = boss->GetLootRecipient();
    if (!victor || !victor->IsInMap(boss))
    {
        std::vector<Player*> const fighters = GetFighters(boss->GetMap(), boss->GetPosition());
        if (fighters.empty())
            return;

        victor = fighters.front();
    }

    sScriptMgr->OnPlayerCreatureKill(victor, boss);
}

// Players in random order, those with a tank's talents last. For abilities Legion does not aim at tanks; bots have the
// talents of their role as well.
inline std::vector<Player*> PickVictims(Creature* source, float radius, std::size_t count, uint32 excludeAura = 0)
{
    std::vector<Player*> players = GetFighters(source->GetMap(), source->GetPosition(), radius);
    uint32 const id = excludeAura ? SpellFor(source, excludeAura) : 0;
    std::erase_if(players, [source, id](Player* player)
    {
        return !player->InSamePhase(source) || (id && player->HasAura(id));
    });

    Acore::Containers::RandomShuffle(players);
    std::stable_partition(players.begin(), players.end(), [source](Player* player)
    {
        return player != source->GetVictim() && !player->HasTankSpec();
    });
    if (players.size() > count)
        players.resize(count);

    return players;
}

inline bool IsHealer(Unit* unit)
{
    Player* player = unit->ToPlayer();
    return player && player->HasHealSpec();
}

// The damage of a ground effect for as long as somebody stands in it: the aura of the spell for players, a blow of the
// same size that spares its health for a bot, which does not step out. Call it once per tick of the spell or less.
inline void HoldDamage(Unit* caster, Player* victim, uint32 spellId, Milliseconds time, int32 botHealthPct = 10)
{
    if (IsBot(victim))
        StrikeSparing(caster, victim, spellId, botHealthPct);
    else
        HoldAura(caster, victim, spellId, time);
}

// A bar of 100 the script fills by itself: the energy of a creature would come back on its own otherwise.
uint32 const SpellNoPowerRegeneration = 72242;      // stock

inline void SetEnergy(Creature* creature, int32 energy)
{
    if (!creature->HasAura(SpellNoPowerRegeneration))
        creature->AddAura(SpellNoPowerRegeneration, creature);
    if (creature->getPowerType() != POWER_ENERGY)
        creature->setPowerType(POWER_ENERGY);
    if (creature->GetMaxPower(POWER_ENERGY) != 100)
        creature->SetMaxPower(POWER_ENERGY, 100);

    creature->SetPower(POWER_ENERGY, std::clamp<int32>(energy, 0, 100));
}

// Nothing a player does to a puddle, a shade or a totem of a fight moves it or takes it out of the fight.
inline void MakeSteadfast(Creature* creature)
{
    creature->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_KNOCK_BACK, true);
    creature->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_KNOCK_BACK_DEST, true);
    for (Mechanics mechanic : { MECHANIC_CHARM, MECHANIC_DISORIENTED, MECHANIC_FEAR, MECHANIC_GRIP, MECHANIC_SLEEP,
        MECHANIC_FREEZE, MECHANIC_POLYMORPH, MECHANIC_BANISH, MECHANIC_SHACKLE, MECHANIC_TURN, MECHANIC_HORROR,
        MECHANIC_SAPPED })
        creature->ApplySpellImmune(0, IMMUNITY_MECHANIC, mechanic, true);
}

// How far a place lies beside the ray from the origin along the angle; a huge number for a place behind the origin.
inline float DistanceToRay(Position const& origin, float angle, Position const& place)
{
    float const x = place.GetPositionX() - origin.GetPositionX();
    float const y = place.GetPositionY() - origin.GetPositionY();
    if (x * std::cos(angle) + y * std::sin(angle) < 0.0f)
        return 1000.0f;

    return std::abs(y * std::cos(angle) - x * std::sin(angle));
}

// Stock auras that draw something, for the few places where Legion's own spell has nothing the client can show.
enum StockVisuals : uint32
{
    VISUAL_DARK_ZONE            = 64469,        // Void Zone Visual; 46265 has a script of its own (Entropius)
    VISUAL_POISON_CLOUD         = 41290,        // Disease Cloud
    VISUAL_BEAM                 = 60857         // Drain Soul Visual, for SetBeam
};

// Shows the picture of a spell that does nothing else. Legion drew its area triggers that way. The spell lies on the
// creature and goes along with it; one with an area (effect 27) stays where the creature stands now. Bots walk out of
// an area against players. The picture ends with the creature, with the time of the spell or with HideLook.
inline void ShowLook(Creature* creature, uint32 spellId)
{
    uint32 const id = SpellFor(creature, spellId);
    SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(id);
    if (spellInfo && spellInfo->HasEffect(SPELL_EFFECT_PERSISTENT_AREA_AURA))
        creature->CastSpell(creature->GetPositionX(), creature->GetPositionY(), creature->GetPositionZ(), id, true);
    else
        creature->AddAura(id, creature);
}

inline void HideLook(Creature* creature, uint32 spellId)
{
    uint32 const id = SpellFor(creature, spellId);
    creature->RemoveAurasDueToSpell(id);
    creature->RemoveDynObject(id);
}

// An invisible trigger where a ground effect lies, with the look of a spell (0 = none). It is a summon of the owner
// and goes with the others.
inline Creature* PlaceMark(Creature* owner, Position const& place, Milliseconds time, uint32 look)
{
    Creature* mark = owner->SummonTrigger(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(),
        place.GetOrientation(), uint32(time.count()), true);
    if (mark && look)
        ShowLook(mark, look);

    return mark;
}

// The warning before something comes down. Legion hangs it on a missile without a model: the client draws the mark at
// the goal for as long as the missile flies. The spell itself does nothing here. The missile starts straight above the
// place, so high that it needs the given time, and is gone with whoever has sent it.
inline void MarkTarget(Creature* owner, Position const& place, Milliseconds time, uint32 spellId)
{
    SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(SpellFor(owner, spellId));
    if (!spellInfo || spellInfo->Speed <= 0.0f)
        return;

    Position above = place;
    above.m_positionZ += spellInfo->Speed * float(time.count()) / 1000.0f;
    Creature* sender = PlaceMark(owner, above, time + 1s, 0);
    if (!sender)
        return;

    sender->SetDisableGravity(true);
    sender->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), spellInfo->Id, true);
}

// True if one of the creatures is within the radius.
inline bool IsNearAny(WorldObject const* object, GuidVector const& guids, float radius)
{
    for (ObjectGuid const& guid : guids)
        if (Creature* creature = object->GetMap()->GetCreature(guid))
            if (object->IsWithinDist2d(creature, radius))
                return true;

    return false;
}

// True if no player on the map sits at a keyboard, alive or dead: nobody will click what starts a fight.
inline bool IsRaidOfBots(Map* map)
{
    for (auto const& ref : map->GetPlayers())
        if (Player* player = ref.GetSource())
            if (!player->IsGameMaster() && !IsBot(player))
                return false;

    return true;
}

// True if at least half of the players on the map are bots, whoever else is with them.
inline bool IsMostlyBots(Map* map)
{
    uint32 bots = 0;
    uint32 players = 0;
    for (auto const& ref : map->GetPlayers())
        if (Player* player = ref.GetSource())
            if (!player->IsGameMaster())
            {
                ++players;
                if (IsBot(player))
                    ++bots;
            }

    return players && bots * 2 >= players;
}

// The time a raid has for a fight that ends by the clock. Bots hit less hard than players: half as long again.
inline uint32 GetTimeLimit(Map* map, uint32 limit)
{
    return IsMostlyBots(map) ? limit * 3 / 2 : limit;
}

// A number per player that Legion shows on a bar of its own (alternate power): an aura of the script with that many
// charges. The client writes the number on the icon of the aura; at 0 there is only the icon.
inline uint32 GetCounter(Unit const* unit, uint32 spellId)
{
    Aura const* aura = unit->GetAura(SpellFor(unit, spellId));
    return aura ? aura->GetCharges() : 0;
}

inline void SetCounter(Unit* unit, uint32 spellId, uint32 value)
{
    uint32 const id = SpellFor(unit, spellId);
    Aura* aura = unit->GetAura(id);
    if (!aura)
        aura = unit->AddAura(id, unit);
    if (aura)
        aura->SetCharges(uint8(std::min<uint32>(value, 100)));
}

// The beam of a channelled spell from the creature to its target; 0 ends it. No cast, so the creature can go on with
// whatever it does.
inline void SetBeam(Creature* creature, ObjectGuid const& target, uint32 spellId)
{
    creature->SetGuidValue(UNIT_FIELD_CHANNEL_OBJECT, target);
    creature->SetUInt32Value(UNIT_CHANNEL_SPELL, spellId ? SpellFor(creature, spellId) : 0);
}

// Bots do not take a boss off each other. If a debuff of his tank has grown to the given number, another tank with less
// of it gets him. Two players do that by themselves.
inline void RelieveTank(Creature* boss, uint32 debuff, uint8 stacks, float radius)
{
    Player* tank = boss->GetVictim() ? boss->GetVictim()->ToPlayer() : nullptr;
    if (!tank)
        return;

    Aura const* own = GetAuraFor(tank, debuff);
    if (!own || own->GetStackAmount() < stacks)
        return;

    for (Player* other : GetFighters(boss->GetMap(), boss->GetPosition(), radius))
    {
        if (other == tank || other->IsCharmed() || !other->InSamePhase(boss) || !other->HasTankSpec()
            || (!IsBot(other) && !IsBot(tank)))
            continue;

        Aura const* aura = GetAuraFor(other, debuff);
        if (aura && aura->GetStackAmount() >= own->GetStackAmount())
            continue;

        ThreatManager& threat = boss->GetThreatMgr();
        threat.AddThreat(other, threat.GetThreat(tank) * 1.5f + 1.0f, nullptr, true, true);
        threat.ModifyThreatByPercent(tank, -50);
        return;
    }
}

// For a boss that does not move: if its victim is out of its reach, one of those who are not becomes its victim.
// False if there is nobody.
inline bool TurnToSomebodyInReach(Creature* boss, Position const& center, float radius)
{
    for (Player* player : GetFighters(boss->GetMap(), center, radius))
        if (player->InSamePhase(boss) && !player->IsCharmed() && boss->IsWithinMeleeRange(player))
        {
            boss->GetThreatMgr().AddThreat(player, 1.0f, nullptr, true, true);
            boss->GetThreatMgr().MatchUnitThreatToHighestThreat(player);
            boss->AI()->AttackStart(player);
            return true;
        }

    return false;
}

// Legion's numbers were made for players of level 110 with about 4,000,000 health. The data scales direct and periodic
// damage with this factor (103,259 is the health the reference gives a player of level 255); numbers that lie in dummy
// effects, in a fourth effect or in the script are scaled here.
float const DamageScale = 103259.0f / 4000000.0f;

inline int32 Scaled(float legionValue)
{
    return int32(legionValue * DamageScale);
}

// Talk() only when the speaker has a line in that group: the sources lack some.
inline void Say(Creature* speaker, uint8 group, WorldObject const* target = nullptr)
{
    if (!speaker || !speaker->IsAIEnabled)
        return;

    if (!sCreatureTextMgr->GetLocalizedChatString(speaker->GetEntry(), GENDER_MALE, group, 0,
        DEFAULT_LOCALE).empty())
        speaker->AI()->Talk(group, target);
}

// Sets a creature down at another place of the map at once, without a walk.
inline void SetAt(Creature* creature, Position const& place)
{
    creature->NearTeleportTo(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), place.GetOrientation());
}

// A spell for a place on the ground, at once.
inline void CastAt(Creature* caster, Position const& place, uint32 spellId)
{
    caster->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), spellId, true);
}

// Normal or heroic: the two sets of numbers and of abilities.
inline bool IsHeroicMap(WorldObject const* object)
{
    return object->GetMap()->IsHeroic();
}

template <class T>
inline T ByMode(WorldObject const* object, T normal, T heroic)
{
    return IsHeroicMap(object) ? heroic : normal;
}

// A patch of ground that hurts whoever stands in it, for the given time: an invisible trigger with the look of a spell.
// A bot does not step out by itself, so it loses at most botHealthPct of its health per second there.
inline Creature* PlacePool(Creature* owner, Position const& place, float radius, Milliseconds time, uint32 look,
    uint32 damageSpell, int32 botHealthPct = 4)
{
    Creature* pool = PlaceMark(owner, place, time, look);
    if (!pool)
        return nullptr;

    // The picture lies there for as long as it hurts, whatever time its spell has.
    int32 const duration = int32(time.count());
    if (Aura* aura = pool->GetAura(SpellFor(pool, look)))
    {
        if (!aura->IsPermanent())
        {
            aura->SetMaxDuration(duration);
            aura->SetDuration(duration);
        }
    }
    else if (DynamicObject* area = pool->GetDynObject(SpellFor(pool, look)))
        area->SetDuration(duration);

    Pulse(pool, 1s, [radius, damageSpell, botHealthPct](Unit* unit)
    {
        for (Player* player : GetFighters(unit->GetMap(), unit->GetPosition(), radius))
            if (player->InSamePhase(unit) && std::abs(player->GetPositionZ() - unit->GetPositionZ()) < 10.0f)
                HoldDamage(unit, player, damageSpell, 1500ms, botHealthPct);

        return true;
    });

    return pool;
}

// Shows the picture of a blow without a blow: an invisible trigger that is everybody's friend casts the spell on its
// own place. Only for spells that look for enemies; one that looks for allies would find the raid.
inline void ShowBlast(Creature* owner, Position const& place, uint32 spellId)
{
    if (Creature* mark = PlaceMark(owner, place, 6s, 0))
    {
        mark->SetFaction(FACTION_FRIENDLY);
        mark->CastSpell(mark, SpellFor(owner, spellId), true);
    }
}

// A blow on everybody around a place in the name of a spell, with its picture (look 0 = the spell itself). A player
// gets all of it, a bot at most botHealthPct of its health: it does not step out of the way.
inline void BlastAt(Creature* owner, Position const& place, float radius, uint32 spellId, int32 botHealthPct = 30,
    float factor = 1.0f, uint32 look = 0)
{
    ShowBlast(owner, place, look ? look : spellId);
    for (Player* player : GetFighters(owner->GetMap(), place, radius))
        if (player->InSamePhase(owner) && std::abs(player->GetPositionZ() - place.GetPositionZ()) < 15.0f)
            StrikeSparing(owner, player, spellId, botHealthPct, factor);
}

// The players a boss may aim an ability at that somebody has to carry away: humans first, because they can.
inline std::vector<Player*> PickCarriers(Creature* source, float radius, std::size_t count, uint32 excludeAura = 0)
{
    std::vector<Player*> players = PickVictims(source, radius, 40, excludeAura);
    std::stable_partition(players.begin(), players.end(), [](Player* player)
    {
        return !IsBot(player);
    });
    if (players.size() > count)
        players.resize(count);

    return players;
}

// A number that grows with the size of the raid: Legion gives it for 10 to 30 players.
inline uint32 ByRaidSize(Creature const* creature, uint32 ten, uint32 twentyFive)
{
    return creature->GetMap()->Is25ManRaid() ? twentyFive : ten;
}

// Something that flies through the room: an invisible helper with the look of a spell goes from one place to another
// and touches every player it passes once. It ends with its owner's fight; at its goal it calls the second function.
inline Creature* SendWave(Creature* owner, Position const& from, Position const& to, float speed, float radius,
    uint32 look, std::function<void(Creature*, Player*)>&& onTouch, std::function<void(Creature*)>&& onArrive = nullptr)
{
    uint32 const time = uint32(from.GetExactDist2d(&to) / speed * 1000.0f);
    Creature* wave = PlaceMark(owner, from, Milliseconds(time + 1500), look);
    if (!wave)
        return nullptr;

    wave->GetMotionMaster()->MovePoint(0, to, FORCED_MOVEMENT_NONE, speed, false);
    Pulse(wave, 200ms, [ownerGuid = owner->GetGUID(), radius, time, passed = 0u, touched = GuidSet(),
        onTouch = std::move(onTouch), onArrive = std::move(onArrive)](Unit* unit) mutable
    {
        Creature* boss = ObjectAccessor::GetCreature(*unit, ownerGuid);
        if (!boss || !boss->IsAlive() || !boss->IsInCombat())
        {
            unit->ToCreature()->DespawnOrUnsummon();
            return false;
        }

        for (Player* player : GetFighters(unit->GetMap(), unit->GetPosition(), radius))
            if (player->InSamePhase(unit) && std::abs(player->GetPositionZ() - unit->GetPositionZ()) < 10.0f
                && touched.insert(player->GetGUID()).second)
                onTouch(boss, player);

        passed += 200;
        if (passed < time)
            return true;

        if (onArrive)
            onArrive(boss);
        unit->ToCreature()->DespawnOrUnsummon();
        return false;
    });

    return wave;
}

// A boss who comes into the fight or back into it goes for a tank, not for whoever he sees first.
inline void HoldByTank(Creature* boss, Position const& center, float radius)
{
    Player* tank = PickFighter(boss->GetMap(), center, radius, [boss](Player* fighter)
    {
        return IsTank(fighter) && fighter->InSamePhase(boss);
    });
    if (!tank)
        return;

    boss->GetThreatMgr().AddThreat(tank, 1000.0f, nullptr, true, true);
    boss->GetThreatMgr().MatchUnitThreatToHighestThreat(tank);
    if (boss->IsAIEnabled)
        boss->AI()->AttackStart(tank);
}

// Two creatures that fight as one: whoever of them is hit or left calls this for the other.
inline void JoinFight(Creature* partner, Unit* who)
{
    if (!partner || !partner->IsAlive() || partner->IsInCombat() || !partner->IsAIEnabled)
        return;

    partner->AI()->AttackStart(who);
    partner->SetInCombatWithZone();
}

inline void LeaveFight(Creature* partner)
{
    if (partner && partner->IsAlive() && partner->IsInCombat() && !partner->IsInEvadeMode() && partner->IsAIEnabled)
        partner->AI()->EnterEvadeMode(CreatureAI::EVADE_REASON_OTHER);
}

// The living player with the guid on the creature's map; nobody once he is dead or gone.
inline Player* GetFighter(Creature const* creature, ObjectGuid const& guid)
{
    Player* player = guid ? ObjectAccessor::GetPlayer(*creature, guid) : nullptr;
    return player && player->IsAlive() ? player : nullptr;
}

// The base of creatures a boss calls: their spells spare bots like his own do.
struct ToSHelperAI : public ScriptedAI
{
    ToSHelperAI(Creature* creature, int32 botHitPct = 15) : ScriptedAI(creature), _botHitPct(botHitPct) { }

    void DamageDealt(Unit* victim, uint32& damage, DamageEffectType type, SpellSchoolMask /*mask*/) override
    {
        if (type == SPELL_DIRECT_DAMAGE && _botHitPct && IsBot(victim))
            damage = uint32(SpareBot(victim, int32(damage), _botHitPct));
    }

protected:
    EventMap events;
    int32 _botHitPct;
};

// Sets the number of an aura that has just been put on somebody.
inline void SetAmount(Unit* target, uint32 spellId, ObjectGuid const& caster, int32 amount,
    SpellEffIndex index = EFFECT_0)
{
    if (Aura* aura = GetAuraFor(target, spellId, caster))
        if (AuraEffect* effect = aura->GetEffect(index))
            effect->ChangeAmount(amount);
}

// The base of the raid's bosses: a fight nobody is left to fight in ends by itself.
struct ToSBossAI : public BossAI
{
    ToSBossAI(Creature* creature, uint32 bossId, Position const& center, float radius) :
        BossAI(creature, bossId), _center(center), _radius(radius), _encounter(bossId)
    {
        scheduler.ClearValidator();
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        EndFight();
        me->RemoveAllAuras();
        BossAI::EnterEvadeMode(why);
    }

    void JustDied(Unit* killer) override
    {
        BossAI::JustDied(killer);
        EndFight();
    }

    // The invisible triggers of PlaceMark take no part in the combat.
    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
        if (me->IsEngaged() && summon->GetEntry() != WORLD_TRIGGER)
            DoZoneInCombat(summon);
    }

    // Bots neither step out of a cone nor behind a pillar: one direct hit of a spell takes at most _botHitPct of a
    // bot's health. Players get what the spell says, and so does everybody from swings and from damage over time.
    void DamageDealt(Unit* victim, uint32& damage, DamageEffectType type, SpellSchoolMask /*mask*/) override
    {
        if (type == SPELL_DIRECT_DAMAGE && _botHitPct && IsBot(victim))
            damage = uint32(SpareBot(victim, int32(damage), _botHitPct));
    }

protected:
    // Everything of the fight that would stay on the players or on the floor; called on a wipe and on the death.
    virtual void EndFight() { }

    // The first lines of JustEngagedWith; false if the instance did not let the fight begin.
    bool BeginFight(Unit* who)
    {
        BossAI::JustEngagedWith(who);
        if (instance->GetBossState(_encounter) != IN_PROGRESS)
            return false;

        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        _fightTime = 0;
        _isEnraged = false;
        return true;
    }

    // The first lines of UpdateAI; false if there is nothing more to do in this tick.
    bool UpdateFight(uint32 diff)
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
        return true;
    }

    // The end by the clock: once, with the spell of the boss or a stock one that shows his rage.
    void EnrageAfter(uint32 limit, uint32 spellId)
    {
        if (_isEnraged || _fightTime < GetTimeLimit(me->GetMap(), limit))
            return;

        _isEnraged = true;
        me->AddAura(SpellFor(me, spellId), me);
    }

    void RunEvents()
    {
        while (uint32 eventId = events.ExecuteEvent())
        {
            ExecuteEvent(eventId);
            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }
    }

    std::vector<Player*> Fighters() const
    {
        return GetFighters(me->GetMap(), _center, _radius);
    }

    // The living summons of one kind.
    uint32 CountAlive(uint32 entry) const
    {
        uint32 count = 0;
        for (ObjectGuid const& guid : summons)
            if (guid.GetEntry() == entry)
                if (Creature* creature = me->GetMap()->GetCreature(guid))
                    if (creature->IsAlive())
                        ++count;

        return count;
    }

    // True once every two seconds while the fight runs and nobody alive is near the centre of the arena.
    bool IsAbandoned(uint32 diff)
    {
        _wipeTimer += diff;
        if (_wipeTimer < 2000)
            return false;

        _wipeTimer = 0;
        return IsWipe(me->GetMap(), _center, _radius);
    }

    Position const _center;
    float const _radius;
    uint32 _fightTime = 0;
    bool _isEnraged = false;
    int32 _botHitPct = 30;       // 0 = no limit

private:
    uint32 const _encounter;
    uint32 _wipeTimer = 0;
};
}

#endif // DEF_TOMB_OF_SARGERAS_DC_H
