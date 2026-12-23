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
 * Pandaria's achievements that ask for more than a kill: "feats" (without a hit, within ten seconds, with everybody
 * alive ...). They are watched from outside; no boss script knows of them.
 *
 *   What happens                 Who sees it                                     What it does
 *   a boss's state changes       PandariaFeatsStates (GlobalScript)              clears the notes of the fight, credits
 *   a creature dies              PandariaFeatsDeaths (UnitScript)                a note
 *   a player dances              PandariaFeatsPlayers (PlayerScript)             a note
 *   an aura comes or goes        spell_dc_pandaria_feat_aura (AuraScript)        a note or a credit
 *   a spell is cast, hits        spell_dc_pandaria_feat_cast (SpellScript)       a note or a credit
 *   the boss dies                achievement_dc_pandaria_feat (criteria script)  asks the notes
 *
 * Two ways to earn: the criterion is the boss's death and asks the notes (OnCheck), or it is a credit ("be the target
 * of spell N") that is given here. The numbers of the credits are only numbers, most of them are no spells. The
 * difficulty stands in achievement_criteria_data.
 *
 * The notes are kept per instance map, so only the thread of that map touches them. A key is the id of the achievement.
 * Playerbots neither help nor spoil: "everybody" and "nobody" mean the people.
 */

#ifndef DC_PANDARIA_FEATS_H
#define DC_PANDARIA_FEATS_H

#include "DataMap.h"
#include "InstanceScript.h"
#include "Map.h"
#include "ObjectGuid.h"
#include "Player.h"
#include "SpellAuraDefines.h"
#include <unordered_map>
#include <vector>

class Aura;
class Creature;
class Unit;

namespace DCPandariaFeats
{
// What is known of one feat in one instance.
struct Notes
{
    uint32 Count = 0;
    bool Done = false;
    uint32 Time = 0;                                    // game time in ms
    float Distance = 0.0f;
    ObjectGuid Object;
    GuidSet Guids;
    std::unordered_map<ObjectGuid, uint32> PerGuid;
    std::vector<uint32> Stamps;
};

Notes& NotesOf(Map* map, uint32 feat);

// Game time in ms.
uint32 Now();

// One more event; true when so many of them, this one included, came within the time.
bool IsWithin(Notes& notes, uint32 events, Milliseconds time);

bool IsHuman(Player const* player);
bool IsHuman(Unit const* unit);
void Credit(Player* player, uint32 credit);
void CreditMap(Map* map, uint32 credit);

// True when there is at least one human player in the map and the check holds for all of them.
template <class Check>
bool IsEveryHuman(Map* map, bool livingOnly, Check&& check)
{
    bool any = false;
    for (auto const& ref : map->GetPlayers())
    {
        Player* player = ref.GetSource();
        if (!player || !IsHuman(player) || player->IsGameMaster() || (livingOnly && !player->IsAlive()))
            continue;

        if (!check(player))
            return false;

        any = true;
    }

    return any;
}

// A boss is done: every player of the map gets the credit, if the feat was done (no function: always).
struct StateCredit
{
    uint32 MapId;
    uint32 BossId;
    uint32 CreditId;
    bool (*IsEarned)(Map* map);
};

// The notes of this feat belong to the fight with this boss and are cleared when it begins.
struct FeatOfFight
{
    uint32 MapId;
    uint32 BossId;
    uint32 Feat;
};

struct StateWatch
{
    uint32 MapId;
    uint32 BossId;
    void (*Function)(Map* map, EncounterState state);
};

struct AuraEvent
{
    Aura* What;
    Unit* Target;
    bool IsApplied;                                     // also for each new stack; else the aura goes
    AuraRemoveMode RemoveMode;
};

struct Watch
{
    std::vector<StateCredit> Credits;
    std::vector<FeatOfFight> Fights;
    std::vector<StateWatch> States;
    // entry of the creature that died in an instance
    std::unordered_map<uint32, void (*)(Creature* dead)> Deaths;
    // spell id
    std::unordered_map<uint32, void (*)(AuraEvent const& event)> Auras;
    std::unordered_map<uint32, void (*)(Unit* caster)> Casts;
    std::unordered_map<uint32, void (*)(Unit* caster, Unit* target)> Hits;
    // id of the criterion whose creature died
    std::unordered_map<uint32, bool (*)(Player* player, Creature* victim)> Checks;
};

// Filled while the scripts are loaded, only read afterwards.
Watch& GetWatch();

void AddDungeonFeats(Watch& watch);
void AddRaidFeats(Watch& watch);

// Called for a /dance in the Mogu'shan Vaults.
void DanceInTheVaults(Player* player);
}

#endif
