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
 * The feats of the five raids (pandaria_feats_dc.h).
 *
 * Where it is not as in MoP:
 *   * Show Me Your Moves!: "within a single Unbalanced phase" is one combo here: everybody strikes back at its end.
 *   * Rescue Raiders: Ji is free when Overseer Komak is dead.
 *   * Go Long counts whoever wears the mark, playerbots too: they pass it on by themselves.
 */

#include "pandaria_feats_dc.h"
#include "Creature.h"
#include "ObjectAccessor.h"
#include "SpellAuras.h"
#include <algorithm>
#include <list>
#include <unordered_set>

namespace DCPandariaFeats
{
namespace
{
enum RaidMaps
{
    MAP_TERRACE                     = 996,
    MAP_VAULTS                      = 1008,
    MAP_HEART_OF_FEAR               = 1009,
    MAP_THRONE_OF_THUNDER           = 1098,
    MAP_SIEGE_OF_ORGRIMMAR          = 1136
};

// The boss numbers of the instance scripts.
enum RaidBosses
{
    // Mogu'shan Vaults
    BOSS_STONE_GUARD                = 0,
    BOSS_FENG                       = 1,
    BOSS_SPIRIT_KINGS               = 3,
    BOSS_ELEGON                     = 4,
    BOSS_WILL_OF_THE_EMPEROR        = 5,
    // Heart of Fear
    BOSS_GARALON                    = 2,
    BOSS_UNSOK                      = 4,
    BOSS_SHEKZEER                   = 5,
    // Terrace of Endless Spring
    BOSS_PROTECTORS                 = 0,
    BOSS_TSULONG                    = 1,
    BOSS_LEI_SHI                    = 2,
    BOSS_SHA_OF_FEAR                = 3,
    // Throne of Thunder
    BOSS_HORRIDON                   = 1,
    BOSS_COUNCIL_OF_ELDERS          = 2,
    BOSS_MEGAERA                    = 4,
    BOSS_PRIMORDIUS                 = 7,
    BOSS_IRON_QON                   = 9,
    BOSS_TWIN_EMPYREANS             = 10,
    BOSS_RA_DEN                     = 12,
    // Siege of Orgrimmar
    BOSS_IMMERSEUS                  = 0,
    BOSS_FALLEN_PROTECTORS          = 1,
    BOSS_NORUSHEN                   = 2,
    BOSS_SHA_OF_PRIDE               = 3,
    BOSS_GALAKRAS                   = 4,
    BOSS_DARK_SHAMANS               = 6,
    BOSS_SPOILS                     = 9,
    BOSS_BLACKFUSE                  = 11,
    BOSS_PARAGONS                   = 12,
    BOSS_GARROSH                    = 13
};

// Other data of the Siege's instance script.
enum SiegeData
{
    DATA_SHAMANS_PRISON             = 112,
    DATA_PRISONERS_LEAVE            = 114,
    DATA_KOMAK                      = 249
};

enum RaidFeats
{
    FEAT_SHOW_ME_YOUR_MOVES         = 6455,
    FEAT_HEARD_YOU_LIKE_AMBER       = 6518,
    FEAT_ARROW_TO_THE_FACE          = 6553,
    FEAT_ANYTHING_YOU_CAN_DO        = 6674,
    FEAT_STRAIGHT_SIX               = 6686,
    FEAT_GETTING_HOT                = 6687,
    FEAT_FACE_CLUTCHERS             = 6824,
    FEAT_MIND_KILLER                = 6825,
    FEAT_TIMING                     = 6922,
    FEAT_UNMODIFIED_ORGANISM        = 8037,
    FEAT_CRETACEOUS_COLLECTOR       = 8038,
    FEAT_FROM_DUSK_TILL_DAWN        = 8086,
    FEAT_CANT_TOUCH_THIS            = 8087,
    FEAT_SWALLOW_YOUR_PRIDE         = 8521,
    FEAT_GO_LONG                    = 8528,
    FEAT_IMMORTAL_VANGUARD          = 8530,
    FEAT_NONE_SHALL_PASS            = 8532,
    FEAT_STRIKE                     = 8537,
    FEAT_LASERS_AND_MAGNETS         = 8543
};

enum RaidCriteria
{
    CRITERIA_HEARD_YOU_LIKE_AMBER   = 19219,
    CRITERIA_ARROW_TO_THE_FACE      = 19408,
    CRITERIA_EPICENTER              = 19501,
    CRITERIA_LIGHTNING_FISTS        = 19502,
    CRITERIA_WILDFIRE_SPARK         = 19504,
    CRITERIA_ARCANE_VELOCITY        = 19506,
    CRITERIA_ARCANE_RESONANCE       = 19507,
    CRITERIA_KAOLAN_LAST            = 19624,
    CRITERIA_REGAIL_LAST            = 19625,
    CRITERIA_ASANI_LAST             = 19626,
    CRITERIA_MIND_KILLER            = 20018,
    CRITERIA_TIMING                 = 21107,
    CRITERIA_STRAIGHT_SIX           = 21271,
    CRITERIA_UNMODIFIED_ORGANISM    = 22653,
    CRITERIA_CRETACEOUS_COLLECTOR   = 22677,
    CRITERIA_BURNING_CINDERS        = 22791,
    CRITERIA_FROZEN_BLOOD           = 22792,
    CRITERIA_STORM_CLOUD            = 22793,
    CRITERIA_FROZEN_SOLID           = 22794,
    CRITERIA_RUSHING_WINDS          = 22795,
    CRITERIA_GAMON                  = 23649,
    CRITERIA_SWALLOW_YOUR_PRIDE     = 23723,
    CRITERIA_IMMORTAL_VANGUARD      = 23733,
    CRITERIA_LASER_TURRET           = 23772,
    CRITERIA_ELECTROMAGNET          = 23773,
    CRITERIA_MISSILE_TURRET         = 23774,
    CRITERIA_CRAWLER_MINES          = 23775,
    CRITERIA_STRIKE                 = 23893
};

enum RaidCredits
{
    CREDIT_PROTECTORS               = 123900,
    CREDIT_TSULONG                  = 123901,
    CREDIT_LEI_SHI                  = 123903,
    CREDIT_MUST_LOVE_DOGS           = 125625,
    CREDIT_FACE_CLUTCHERS           = 125724,
    CREDIT_STONE_GUARD              = 128288,
    CREDIT_GETTING_HOT              = 128545,
    CREDIT_RA_DEN                   = 140182,
    CREDIT_MEGAERA                  = 140353,
    CREDIT_GO_LONG                  = 145538,
    CREDIT_IMMERSEUS                = 145889,
    CREDIT_SPOILS                   = 145904,
    CREDIT_PARAGONS                 = 148512,
    // own numbers: MoP counts these by one of several creatures
    CREDIT_SHOW_ME_YOUR_MOVES       = 945530,
    CREDIT_FROM_DUSK_TILL_DAWN      = 945531,
    CREDIT_NONE_SHALL_PASS          = 945532,
    CREDIT_RESCUE_RAIDERS           = 945533,
    CREDIT_SPIRIT_KINGS             = 945540,
    CREDIT_WILL_OF_THE_EMPEROR      = 945541,
    CREDIT_COUNCIL_OF_ELDERS        = 945542,
    CREDIT_TWIN_EMPYREANS           = 945543,
    CREDIT_FALLEN_PROTECTORS        = 945544,
    CREDIT_DARK_SHAMANS             = 945545
};

enum RaidSpells
{
    SPELL_OVERLOADED                = 117204,
    SPELL_OVERLOADED_HEROIC         = 667204,
    SPELL_GROWING_OPPORTUNITY       = 117854,
    SPELL_PILLAGED                  = 118048,
    SPELL_PILLAGED_HEROIC           = 668048,
    SPELL_BROKEN_LEG                = 123500,
    SPELL_PARASITIC_CLUTCH          = 125652,
    SPELL_BREATH_OF_FEAR            = 125786,
    SPELL_DREAD_SPRAY               = 119985,
    SPELL_DREAD_SPRAY_HEROIC        = 669985,
    SPELL_MARK_OF_ANGUISH           = 143840
};

enum RaidNpcs
{
    NPC_KAOLAN                      = 2360583,
    NPC_REGAIL                      = 60585,
    NPC_ASANI                       = 60586,
    NPC_SUBETAI                     = 60710,
    NPC_BURNING_AMBER               = 62512,
    NPC_LIVING_AMBER                = 62691,
    NPC_KORTHIK_REAVER              = 63591,
    NPC_SUEN                        = 68904,
    NPC_LULIN                       = 68905,
    NPC_DINOMANCER                  = 69221,
    NPC_MISSILE_TURRET              = 71606,
    NPC_ELECTROMAGNET               = 71694,
    NPC_LASER_TURRET                = 71751,
    NPC_CRAWLER_MINES               = 71790,
    NPC_NORUSHEN                    = 71967,
    NPC_WARBRINGER                  = 71979,
    NPC_IRON_STAR                   = 71985,
    NPC_GAMON                       = 72192
};

// Dogs, wolves, foxes and hounds among the companions of this server.
std::unordered_set<uint32> const CanineCompanions =
{
    10259, 36871, 37865, 3461239, 3462214, 3462215, 3462216, 3462217, 3462218, 3462219, 3462220, 3462760, 3462761,
    3462762, 3462817, 3462818, 3462819, 3462988, 3462989, 3462992, 3462993, 3463086, 3463190, 3463193, 3463212,
    3463236, 3463237, 3463250, 3463329, 3463354, 3463746, 3463769, 3463797, 3464193, 3464194, 3464195, 3464217,
    3464218, 3464219, 3464365, 3464366, 3464367, 3464368, 3464441, 3464442, 3464443, 3464444, 3464472, 3464473,
    3464482, 3464497, 3466560, 3466561, 3466562, 3466571, 3466572, 3466573, 3466590, 3466594, 3466597, 3466611,
    3466612, 3466613, 3466614, 3466624
};

// The friends on the way to Galakras' towers.
uint32 const VanguardFriends[] =
{
    72302, 72311, 72549, 72560, 72561, 72579, 72580, 72581, 73909, 73910
};

template <uint32 Feat>
void CountDeath(Creature* dead)
{
    ++NotesOf(dead->GetMap(), Feat).Count;
}

template <uint32 Feat>
bool IsNothingCounted(Player* /*player*/, Creature* victim)
{
    return !NotesOf(victim->GetMap(), Feat).Count;
}

template <uint32 Feat>
bool IsDone(Player* /*player*/, Creature* victim)
{
    return NotesOf(victim->GetMap(), Feat).Done;
}

template <uint32 Feat>
bool IsDoneInMap(Map* map)
{
    return NotesOf(map, Feat).Done;
}

// An aura that spoils a feat of the whole raid, on one of the people.
template <uint32 Feat>
void CountHumanWithAura(AuraEvent const& event)
{
    if (event.IsApplied && IsHuman(event.Target))
        ++NotesOf(event.Target->GetMap(), Feat).Count;
}

// ---------------------------------------------------------------------------------------------- Mogu'shan Vaults, 1008
bool HasEveryoneADog(Map* map)
{
    return IsEveryHuman(map, false, [map](Player* player)
    {
        Creature* companion = map->GetCreature(player->GetCritterGUID());
        return companion && CanineCompanions.contains(companion->GetEntry());
    });
}

// Anything You Can Do, I Can Do Better...: the abilities a player has taken from Feng, one bit for each.
enum FengAbilities
{
    ABILITY_EPICENTER               = 0x01,
    ABILITY_LIGHTNING_FISTS         = 0x02,
    ABILITY_WILDFIRE_SPARK          = 0x04,
    ABILITY_ARCANE_VELOCITY         = 0x08,
    ABILITY_ARCANE_RESONANCE        = 0x10
};

template <uint32 Ability>
void WatchMimic(Unit* caster)
{
    if (IsHuman(caster))
        NotesOf(caster->GetMap(), FEAT_ANYTHING_YOU_CAN_DO).Count |= Ability;
}

template <uint32 Ability>
bool WasMimicked(Player* /*player*/, Creature* victim)
{
    return (NotesOf(victim->GetMap(), FEAT_ANYTHING_YOU_CAN_DO).Count & Ability) != 0;
}

// Getting Hot In Here: PerGuid is 1 for whoever was pillaged and 2 for whoever danced after it.
void WatchPillaged(AuraEvent const& event)
{
    if (event.IsApplied && IsHuman(event.Target))
        NotesOf(event.Target->GetMap(), FEAT_GETTING_HOT).PerGuid.try_emplace(event.Target->GetGUID(), 1);
}

// Straight Six: six focuses go out within ten seconds; each gives Elegon a stack.
void WatchOverloaded(AuraEvent const& event)
{
    if (!event.IsApplied)
        return;

    Notes& notes = NotesOf(event.Target->GetMap(), FEAT_STRAIGHT_SIX);
    if (IsWithin(notes, 6, 10s))
        notes.Done = true;
}

// Show Me Your Moves!: who has dodged every blow of a combo strikes back at its end and loses the stacks by it.
void WatchOpportunity(AuraEvent const& event)
{
    Map* map = event.Target->GetMap();
    if (event.IsApplied || event.RemoveMode != AURA_REMOVE_BY_DEFAULT ||
        event.What->GetStackAmount() < (map->IsHeroic() ? 10 : 5) || !IsHuman(event.Target))
        return;

    Notes& notes = NotesOf(map, FEAT_SHOW_ME_YOUR_MOVES);
    if (notes.Object != event.What->GetCasterGUID() || getMSTimeDiff(notes.Time, Now()) > IN_MILLISECONDS)
        notes.Guids.clear();

    notes.Object = event.What->GetCasterGUID();
    notes.Time = Now();
    notes.Guids.insert(event.Target->GetGUID());
    if (IsEveryHuman(map, true, [&notes](Player* player) { return notes.Guids.contains(player->GetGUID()); }))
        notes.Done = true;
}

// ------------------------------------------------------------------------------------------------- Heart of Fear, 1009
void WatchReaver(Creature* dead)
{
    Notes& notes = NotesOf(dead->GetMap(), FEAT_TIMING);
    if (IsWithin(notes, 2, 10s))
        notes.Done = true;
}

// I Heard You Like Amber...: a living amber dies where eight pools of burning amber lie over each other.
void WatchLivingAmber(Creature* dead)
{
    constexpr float poolSize = 8.0f;

    std::list<Creature*> pools;
    dead->GetCreatureListWithEntryInGrid(pools, NPC_BURNING_AMBER, poolSize);
    if (std::count_if(pools.begin(), pools.end(), [](Creature* pool) { return pool->IsAlive(); }) >= 8)
        NotesOf(dead->GetMap(), FEAT_HEARD_YOU_LIKE_AMBER).Done = true;
}

// ------------------------------------------------------------------------------ Terrace of Endless Spring, 996
bool IsLastProtector(Player* /*player*/, Creature* victim)
{
    for (uint32 entry : { NPC_KAOLAN, NPC_REGAIL, NPC_ASANI })
        if (entry != victim->GetEntry() && victim->FindNearestCreature(entry, 200.0f, true))
            return false;

    return true;
}

// Face Clutchers: the boss script frees everybody just before the fight is done, so the time counts.
void WatchClutch(AuraEvent const& event)
{
    if (!event.IsApplied && IsHuman(event.Target))
        NotesOf(event.Target->GetMap(), FEAT_FACE_CLUTCHERS).PerGuid[event.Target->GetGUID()] = Now();
}

bool IsEveryoneClutched(Map* map)
{
    Notes const& notes = NotesOf(map, FEAT_FACE_CLUTCHERS);
    return IsEveryHuman(map, true, [&notes](Player* player)
    {
        auto itr = notes.PerGuid.find(player->GetGUID());
        return player->HasAura(SPELL_PARASITIC_CLUTCH) ||
            (itr != notes.PerGuid.end() && getMSTimeDiff(itr->second, Now()) <= IN_MILLISECONDS);
    });
}

// --------------------------------------------------------------------------------------------- Throne of Thunder, 1098
// From Dusk 'til Dawn: Lu'lin falls first, and Suen has at least 30 % of her health then.
void WatchLulin(Creature* dead)
{
    Creature* suen = dead->FindNearestCreature(NPC_SUEN, 300.0f, true);
    if (suen && suen->GetHealthPct() >= 30.0f)
        NotesOf(dead->GetMap(), FEAT_FROM_DUSK_TILL_DAWN).Done = true;
}

// Can't Touch This: what has touched each player, one bit for each.
enum QonAbilities
{
    TOUCH_BURNING_CINDERS           = 0x01,
    TOUCH_FROZEN_BLOOD              = 0x02,
    TOUCH_STORM_CLOUD               = 0x04,
    TOUCH_FROZEN_SOLID              = 0x08,
    TOUCH_RUSHING_WINDS             = 0x10
};

template <uint32 Ability>
void WatchTouch(AuraEvent const& event)
{
    if (event.IsApplied && event.Target->IsPlayer())
        NotesOf(event.Target->GetMap(), FEAT_CANT_TOUCH_THIS).PerGuid[event.Target->GetGUID()] |= Ability;
}

// The cyclone carries whoever casts this on it.
void WatchCyclone(AuraEvent const& event)
{
    Unit* rider = event.What->GetCaster();
    if (event.IsApplied && rider && rider->IsPlayer())
        NotesOf(rider->GetMap(), FEAT_CANT_TOUCH_THIS).PerGuid[rider->GetGUID()] |= TOUCH_RUSHING_WINDS;
}

template <uint32 Ability>
bool IsUntouched(Player* player, Creature* victim)
{
    Notes const& notes = NotesOf(victim->GetMap(), FEAT_CANT_TOUCH_THIS);
    auto itr = notes.PerGuid.find(player->GetGUID());
    return itr == notes.PerGuid.end() || !(itr->second & Ability);
}

// -------------------------------------------------------------------------------------------- Siege of Orgrimmar, 1136
// Go Long: at least five players, and at least 200 yards between those who gave it and those who got it.
void WatchMark(AuraEvent const& event)
{
    Player* marked = event.Target->ToPlayer();
    if (!marked || !event.IsApplied)
        return;

    Notes& notes = NotesOf(marked->GetMap(), FEAT_GO_LONG);
    // Nobody keeps the mark that long: another phase has begun.
    if (!notes.Object || getMSTimeDiff(notes.Time, Now()) > 40 * IN_MILLISECONDS)
    {
        notes.Guids.clear();
        notes.Distance = 0.0f;
    }
    else if (Player* giver = ObjectAccessor::GetPlayer(*marked, notes.Object))
        notes.Distance += giver->GetExactDist2d(marked);

    notes.Object = marked->GetGUID();
    notes.Time = Now();
    notes.Guids.insert(marked->GetGUID());
    if (notes.Guids.size() >= 5 && notes.Distance >= 200.0f)
        notes.Done = true;
}

// None Shall Pass: unleashed corruption reaches the Amalgam.
void WatchFusion(Unit* caster)
{
    ++NotesOf(caster->GetMap(), FEAT_NONE_SHALL_PASS).Count;
}

bool HasNothingPassed(Map* map)
{
    return !NotesOf(map, FEAT_NONE_SHALL_PASS).Count;
}

// Swallow Your Pride: a manifestation gives a player pride while Norushen still lives.
void WatchMockingBlast(Unit* /*caster*/, Unit* target)
{
    if (IsHuman(target) && target->FindNearestCreature(NPC_NORUSHEN, 300.0f, true))
        ++NotesOf(target->GetMap(), FEAT_SWALLOW_YOUR_PRIDE).Count;
}

// Rescue Raiders: the caged ones, the unwilling fighters and Ji Firepaw are free.
bool AreRaidersRescued(Map* map)
{
    InstanceMap* instance = map->ToInstanceMap();
    InstanceScript* script = instance ? instance->GetInstanceScript() : nullptr;
    if (!script || script->GetData(DATA_SHAMANS_PRISON) != DONE || script->GetData(DATA_PRISONERS_LEAVE) != DONE)
        return false;

    Creature* komak = script->GetCreature(DATA_KOMAK);
    return !komak || !komak->IsAlive();
}

// Gamon Will Save Us!
bool IsGamonFighting(Player* /*player*/, Creature* victim)
{
    Creature* gamon = victim->FindNearestCreature(NPC_GAMON, 200.0f, true);
    return gamon && gamon->IsInCombat();
}

// Strike!: eighteen warbringers under one iron star. The star makes each of them cast the blow on himself.
void WatchStar(Unit* /*caster*/, Unit* target)
{
    if (target->GetEntry() != NPC_WARBRINGER || target->IsAlive())
        return;

    Creature* star = target->FindNearestCreature(NPC_IRON_STAR, 50.0f, true);
    if (!star)
        return;

    Notes& notes = NotesOf(target->GetMap(), FEAT_STRIKE);
    if (++notes.PerGuid[star->GetGUID()] >= 18)
        notes.Done = true;
}

// Lasers and Magnets and Drills! Oh My!: the weapons that were destroyed in this fight, one bit for each.
enum BlackfuseWeapons
{
    WEAPON_LASER_TURRET             = 0x01,
    WEAPON_ELECTROMAGNET            = 0x02,
    WEAPON_MISSILE_TURRET           = 0x04,
    WEAPON_CRAWLER_MINES            = 0x08
};

template <uint32 Weapon>
void WatchWeapon(Creature* dead)
{
    NotesOf(dead->GetMap(), FEAT_LASERS_AND_MAGNETS).Count |= Weapon;
}

template <uint32 Weapon>
bool WasWeaponSpared(Player* /*player*/, Creature* victim)
{
    return !(NotesOf(victim->GetMap(), FEAT_LASERS_AND_MAGNETS).Count & Weapon);
}
}

// Everybody who was pillaged dances with Subetai, and that is everybody.
void DanceInTheVaults(Player* player)
{
    Notes& notes = NotesOf(player->GetMap(), FEAT_GETTING_HOT);
    auto itr = notes.PerGuid.find(player->GetGUID());
    if (itr == notes.PerGuid.end() || !player->IsAlive())
        return;

    Creature* subetai = player->FindNearestCreature(NPC_SUBETAI, 60.0f, true);
    if (!subetai || !subetai->IsInCombat())
        return;

    itr->second = 2;
    if (IsEveryHuman(player->GetMap(), true, [&notes](Player* other)
        {
            auto dancer = notes.PerGuid.find(other->GetGUID());
            return dancer != notes.PerGuid.end() && dancer->second == 2;
        }))
        CreditMap(player->GetMap(), CREDIT_GETTING_HOT);
}

void AddRaidFeats(Watch& watch)
{
    // Who gives up, who fights in a group, and the feats that are read when the boss is done.
    for (StateCredit const& credit : std::initializer_list<StateCredit>
        {
            { MAP_TERRACE, BOSS_PROTECTORS, CREDIT_PROTECTORS, nullptr },
            { MAP_TERRACE, BOSS_TSULONG, CREDIT_TSULONG, nullptr },
            { MAP_TERRACE, BOSS_LEI_SHI, CREDIT_LEI_SHI, nullptr },
            { MAP_TERRACE, BOSS_LEI_SHI, CREDIT_FACE_CLUTCHERS, &IsEveryoneClutched },
            { MAP_VAULTS, BOSS_STONE_GUARD, CREDIT_STONE_GUARD, nullptr },
            { MAP_VAULTS, BOSS_STONE_GUARD, CREDIT_MUST_LOVE_DOGS, &HasEveryoneADog },
            { MAP_VAULTS, BOSS_SPIRIT_KINGS, CREDIT_SPIRIT_KINGS, nullptr },
            { MAP_VAULTS, BOSS_WILL_OF_THE_EMPEROR, CREDIT_WILL_OF_THE_EMPEROR, nullptr },
            { MAP_VAULTS, BOSS_WILL_OF_THE_EMPEROR, CREDIT_SHOW_ME_YOUR_MOVES, &IsDoneInMap<FEAT_SHOW_ME_YOUR_MOVES> },
            { MAP_THRONE_OF_THUNDER, BOSS_COUNCIL_OF_ELDERS, CREDIT_COUNCIL_OF_ELDERS, nullptr },
            { MAP_THRONE_OF_THUNDER, BOSS_MEGAERA, CREDIT_MEGAERA, nullptr },
            { MAP_THRONE_OF_THUNDER, BOSS_TWIN_EMPYREANS, CREDIT_TWIN_EMPYREANS, nullptr },
            { MAP_THRONE_OF_THUNDER, BOSS_TWIN_EMPYREANS, CREDIT_FROM_DUSK_TILL_DAWN,
                &IsDoneInMap<FEAT_FROM_DUSK_TILL_DAWN> },
            { MAP_THRONE_OF_THUNDER, BOSS_RA_DEN, CREDIT_RA_DEN, nullptr },
            { MAP_SIEGE_OF_ORGRIMMAR, BOSS_IMMERSEUS, CREDIT_IMMERSEUS, nullptr },
            { MAP_SIEGE_OF_ORGRIMMAR, BOSS_FALLEN_PROTECTORS, CREDIT_FALLEN_PROTECTORS, nullptr },
            { MAP_SIEGE_OF_ORGRIMMAR, BOSS_FALLEN_PROTECTORS, CREDIT_GO_LONG, &IsDoneInMap<FEAT_GO_LONG> },
            { MAP_SIEGE_OF_ORGRIMMAR, BOSS_NORUSHEN, CREDIT_NONE_SHALL_PASS, &HasNothingPassed },
            { MAP_SIEGE_OF_ORGRIMMAR, BOSS_DARK_SHAMANS, CREDIT_DARK_SHAMANS, nullptr },
            { MAP_SIEGE_OF_ORGRIMMAR, BOSS_DARK_SHAMANS, CREDIT_RESCUE_RAIDERS, &AreRaidersRescued },
            { MAP_SIEGE_OF_ORGRIMMAR, BOSS_SPOILS, CREDIT_SPOILS, nullptr },
            { MAP_SIEGE_OF_ORGRIMMAR, BOSS_PARAGONS, CREDIT_PARAGONS, nullptr }
        })
        watch.Credits.push_back(credit);

    for (FeatOfFight const& fight : std::initializer_list<FeatOfFight>
        {
            { MAP_VAULTS,             BOSS_FENG,                FEAT_ANYTHING_YOU_CAN_DO  },
            { MAP_VAULTS,             BOSS_SPIRIT_KINGS,        FEAT_GETTING_HOT          },
            { MAP_VAULTS,             BOSS_ELEGON,              FEAT_STRAIGHT_SIX         },
            { MAP_VAULTS,             BOSS_WILL_OF_THE_EMPEROR, FEAT_SHOW_ME_YOUR_MOVES   },
            { MAP_HEART_OF_FEAR,      BOSS_GARALON,             FEAT_ARROW_TO_THE_FACE    },
            { MAP_HEART_OF_FEAR,      BOSS_UNSOK,               FEAT_HEARD_YOU_LIKE_AMBER },
            { MAP_HEART_OF_FEAR,      BOSS_SHEKZEER,            FEAT_TIMING               },
            { MAP_TERRACE,            BOSS_LEI_SHI,             FEAT_FACE_CLUTCHERS       },
            { MAP_TERRACE,            BOSS_SHA_OF_FEAR,         FEAT_MIND_KILLER          },
            { MAP_THRONE_OF_THUNDER,  BOSS_HORRIDON,            FEAT_CRETACEOUS_COLLECTOR },
            { MAP_THRONE_OF_THUNDER,  BOSS_PRIMORDIUS,          FEAT_UNMODIFIED_ORGANISM  },
            { MAP_THRONE_OF_THUNDER,  BOSS_IRON_QON,            FEAT_CANT_TOUCH_THIS      },
            { MAP_THRONE_OF_THUNDER,  BOSS_TWIN_EMPYREANS,      FEAT_FROM_DUSK_TILL_DAWN  },
            { MAP_SIEGE_OF_ORGRIMMAR, BOSS_FALLEN_PROTECTORS,   FEAT_GO_LONG              },
            { MAP_SIEGE_OF_ORGRIMMAR, BOSS_NORUSHEN,            FEAT_NONE_SHALL_PASS      },
            { MAP_SIEGE_OF_ORGRIMMAR, BOSS_SHA_OF_PRIDE,        FEAT_SWALLOW_YOUR_PRIDE   },
            { MAP_SIEGE_OF_ORGRIMMAR, BOSS_GALAKRAS,            FEAT_IMMORTAL_VANGUARD    },
            { MAP_SIEGE_OF_ORGRIMMAR, BOSS_BLACKFUSE,           FEAT_LASERS_AND_MAGNETS   },
            { MAP_SIEGE_OF_ORGRIMMAR, BOSS_GARROSH,             FEAT_STRIKE               }
        })
        watch.Fights.push_back(fight);

    watch.Deaths[NPC_KORTHIK_REAVER] = &WatchReaver;
    watch.Deaths[NPC_LIVING_AMBER] = &WatchLivingAmber;
    watch.Deaths[NPC_DINOMANCER] = &CountDeath<FEAT_CRETACEOUS_COLLECTOR>;
    watch.Deaths[NPC_LULIN] = &WatchLulin;
    watch.Deaths[NPC_LASER_TURRET] = &WatchWeapon<WEAPON_LASER_TURRET>;
    watch.Deaths[NPC_ELECTROMAGNET] = &WatchWeapon<WEAPON_ELECTROMAGNET>;
    watch.Deaths[NPC_MISSILE_TURRET] = &WatchWeapon<WEAPON_MISSILE_TURRET>;
    watch.Deaths[NPC_CRAWLER_MINES] = &WatchWeapon<WEAPON_CRAWLER_MINES>;
    for (uint32 entry : VanguardFriends)
        watch.Deaths[entry] = &CountDeath<FEAT_IMMORTAL_VANGUARD>;

    // The rows of a spell for the other difficulties have own ids: 500000, 550000 and 600000 above the first.
    for (uint32 spellId : { 116937, 616937, 666937, 716937 })
        watch.Casts[spellId] = &WatchMimic<ABILITY_EPICENTER>;
    for (uint32 spellId : { 115730, 615730, 665730 })
        watch.Casts[spellId] = &WatchMimic<ABILITY_LIGHTNING_FISTS>;
    for (uint32 spellId : { 116940, 616940, 666940, 716940 })
        watch.Casts[spellId] = &WatchMimic<ABILITY_WILDFIRE_SPARK>;
    for (uint32 spellId : { 116939, 616939, 666939, 716939 })
        watch.Casts[spellId] = &WatchMimic<ABILITY_ARCANE_VELOCITY>;
    for (uint32 spellId : { 118194, 618194, 668194, 718194 })
        watch.Casts[spellId] = &WatchMimic<ABILITY_ARCANE_RESONANCE>;
    for (uint32 spellId : { 145132, 695132, 745132 })
        watch.Casts[spellId] = &WatchFusion;
    for (uint32 spellId : { 144379, 694379 })
        watch.Hits[spellId] = &WatchMockingBlast;
    for (uint32 spellId : { 144653, 644653, 694653, 744653 })
        watch.Hits[spellId] = &WatchStar;

    watch.Auras[SPELL_OVERLOADED] = &WatchOverloaded;
    watch.Auras[SPELL_OVERLOADED_HEROIC] = &WatchOverloaded;
    watch.Auras[SPELL_GROWING_OPPORTUNITY] = &WatchOpportunity;
    watch.Auras[SPELL_PILLAGED] = &WatchPillaged;
    watch.Auras[SPELL_PILLAGED_HEROIC] = &WatchPillaged;
    watch.Auras[SPELL_BROKEN_LEG] = [](AuraEvent const& event)
    {
        if (event.IsApplied)
            ++NotesOf(event.Target->GetMap(), FEAT_ARROW_TO_THE_FACE).Count;
    };
    watch.Auras[SPELL_PARASITIC_CLUTCH] = &WatchClutch;
    watch.Auras[SPELL_MARK_OF_ANGUISH] = &WatchMark;
    for (uint32 spellId : { SPELL_BREATH_OF_FEAR, SPELL_DREAD_SPRAY, SPELL_DREAD_SPRAY_HEROIC })
        watch.Auras[spellId] = &CountHumanWithAura<FEAT_MIND_KILLER>;
    // Impaired Eyesight, Dulled Synapses, Fragile Bones, Clouded Mind
    for (uint32 spellId : { 136181, 136183, 136185, 136187 })
        watch.Auras[spellId] = &CountHumanWithAura<FEAT_UNMODIFIED_ORGANISM>;
    for (uint32 spellId : { 137668, 637668, 687668, 737668 })
        watch.Auras[spellId] = &WatchTouch<TOUCH_BURNING_CINDERS>;
    for (uint32 spellId : { 137664, 637664, 687664, 737664 })
        watch.Auras[spellId] = &WatchTouch<TOUCH_FROZEN_BLOOD>;
    for (uint32 spellId : { 137669, 637669, 687669, 737669 })
        watch.Auras[spellId] = &WatchTouch<TOUCH_STORM_CLOUD>;
    watch.Auras[136892] = &WatchTouch<TOUCH_FROZEN_SOLID>;
    for (uint32 spellId : { 137654, 687654 })
        watch.Auras[spellId] = &WatchCyclone;

    watch.Checks[CRITERIA_EPICENTER] = &WasMimicked<ABILITY_EPICENTER>;
    watch.Checks[CRITERIA_LIGHTNING_FISTS] = &WasMimicked<ABILITY_LIGHTNING_FISTS>;
    watch.Checks[CRITERIA_WILDFIRE_SPARK] = &WasMimicked<ABILITY_WILDFIRE_SPARK>;
    watch.Checks[CRITERIA_ARCANE_VELOCITY] = &WasMimicked<ABILITY_ARCANE_VELOCITY>;
    watch.Checks[CRITERIA_ARCANE_RESONANCE] = &WasMimicked<ABILITY_ARCANE_RESONANCE>;
    watch.Checks[CRITERIA_STRAIGHT_SIX] = &IsDone<FEAT_STRAIGHT_SIX>;
    watch.Checks[CRITERIA_ARROW_TO_THE_FACE] = &IsNothingCounted<FEAT_ARROW_TO_THE_FACE>;
    watch.Checks[CRITERIA_HEARD_YOU_LIKE_AMBER] = &IsDone<FEAT_HEARD_YOU_LIKE_AMBER>;
    watch.Checks[CRITERIA_TIMING] = &IsDone<FEAT_TIMING>;
    for (uint32 criteria : { CRITERIA_KAOLAN_LAST, CRITERIA_REGAIL_LAST, CRITERIA_ASANI_LAST })
        watch.Checks[criteria] = &IsLastProtector;
    watch.Checks[CRITERIA_MIND_KILLER] = &IsNothingCounted<FEAT_MIND_KILLER>;
    watch.Checks[CRITERIA_CRETACEOUS_COLLECTOR] = &IsNothingCounted<FEAT_CRETACEOUS_COLLECTOR>;
    watch.Checks[CRITERIA_UNMODIFIED_ORGANISM] = &IsNothingCounted<FEAT_UNMODIFIED_ORGANISM>;
    watch.Checks[CRITERIA_BURNING_CINDERS] = &IsUntouched<TOUCH_BURNING_CINDERS>;
    watch.Checks[CRITERIA_FROZEN_BLOOD] = &IsUntouched<TOUCH_FROZEN_BLOOD>;
    watch.Checks[CRITERIA_STORM_CLOUD] = &IsUntouched<TOUCH_STORM_CLOUD>;
    watch.Checks[CRITERIA_FROZEN_SOLID] = &IsUntouched<TOUCH_FROZEN_SOLID>;
    watch.Checks[CRITERIA_RUSHING_WINDS] = &IsUntouched<TOUCH_RUSHING_WINDS>;
    watch.Checks[CRITERIA_SWALLOW_YOUR_PRIDE] = &IsNothingCounted<FEAT_SWALLOW_YOUR_PRIDE>;
    watch.Checks[CRITERIA_IMMORTAL_VANGUARD] = &IsNothingCounted<FEAT_IMMORTAL_VANGUARD>;
    watch.Checks[CRITERIA_GAMON] = &IsGamonFighting;
    watch.Checks[CRITERIA_LASER_TURRET] = &WasWeaponSpared<WEAPON_LASER_TURRET>;
    watch.Checks[CRITERIA_ELECTROMAGNET] = &WasWeaponSpared<WEAPON_ELECTROMAGNET>;
    watch.Checks[CRITERIA_MISSILE_TURRET] = &WasWeaponSpared<WEAPON_MISSILE_TURRET>;
    watch.Checks[CRITERIA_CRAWLER_MINES] = &WasWeaponSpared<WEAPON_CRAWLER_MINES>;
    watch.Checks[CRITERIA_STRIKE] = &IsDone<FEAT_STRIKE>;
}
}
