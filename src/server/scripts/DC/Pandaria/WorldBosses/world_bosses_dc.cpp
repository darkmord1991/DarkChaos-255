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
 * World bosses of Pandaria (map 870): registration with our world boss manager, and the state it shows.
 *
 * A boss is registered only if it stands in the world (its rows are in `creature`), so each of the four groups can go
 * live by itself. The manager then does for it what it does for the bosses of the Giant Isles: loot once per player and
 * week (DC.WorldBoss.Lockout.*), and the state for the boss bar, the map pins and the Group Finder.
 *
 * Unlike there, nothing here holds a boss back: the Sha of Anger, Galleon and Ordos come back after their respawn time,
 * and the court (npc_celestial_court_dc) picks the Celestial whose turn it is.
 *
 *   spell_pandaria_boss_wide_dc          spells 119489, 144612, 144630, 144697
 */

#include "DatabaseEnv.h"
#include "GameTime.h"
#include "MapMgr.h"
#include "ObjectMgr.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "Timer.h"
#include "WorldScript.h"
#include "world_bosses_dc.h"
#include <string_view>

using namespace DCPandariaWB;

namespace
{
struct WorldBossSpawn
{
    uint32 entry;
    std::string_view name;
    uint32 zone;
    std::array<uint32, 5> spawns;           // creature.guid; the Sha of Anger has five places, one at a time (a pool)
};

constexpr std::array<WorldBossSpawn, 7> WorldBossSpawns =
{{
    { NPC_SHA_OF_ANGER, "Sha of Anger", 5841, { 4464256, 4464257, 4464258, 4464259, 4464260 } },
    { NPC_GALLEON,      "Galleon",      5805, { 4416616 } },
    { NPC_CHI_JI,       "Chi-Ji",       6757, { 4436869 } },
    { NPC_XUEN,         "Xuen",         6757, { 4436946 } },
    { NPC_NIUZAO,       "Niuzao",       6757, { 4436868 } },
    { NPC_YU_LON,       "Yu'lon",       6757, { 4436919 } },
    { NPC_ORDOS,        "Ordos",        6757, { 4436663 } }
}};

constexpr uint32 StateInterval = 10 * IN_MILLISECONDS;

// Bit = day of the week (0 = Sunday). Written once at startup, read by the map threads after that.
std::unordered_map<uint32, uint8> CelestialDays;

void LoadCelestialDays()
{
    CelestialDays.clear();
    QueryResult result = WorldDatabase.Query("SELECT `boss_entry`, `day_of_week` FROM `dc_world_boss_schedule` "
        "WHERE `enabled` = 1 AND `boss_entry` IN (71952, 71953, 71954, 71955)");
    if (!result)
        return;

    do
    {
        Field* fields = result->Fetch();
        CelestialDays[fields[0].Get<uint32>()] |= uint8(1 << (fields[1].Get<uint8>() % 7));
    } while (result->NextRow());
}

class world_pandaria_bosses_dc : public WorldScript
{
public:
    world_pandaria_bosses_dc() : WorldScript("world_pandaria_bosses_dc",
        { WORLDHOOK_ON_STARTUP, WORLDHOOK_ON_UPDATE }) { }

    void OnStartup() override
    {
        LoadCelestialDays();

        for (WorldBossSpawn const& boss : WorldBossSpawns)
        {
            CreatureData const* data = sObjectMgr->GetCreatureData(boss.spawns[0]);
            if (!data || data->id != boss.entry)
                continue;

            sWorldBossMgr->RegisterBoss(boss.entry, boss.spawns[0], boss.name, boss.zone, data->spawntimesecs);
            _bosses.push_back(&boss);
        }
    }

    void OnUpdate(uint32 diff) override
    {
        _checkIn += diff;
        if (_checkIn < StateInterval)
            return;

        _checkIn = 0;
        Map* map = sMapMgr->FindMap(MapPandaria, 0);
        for (WorldBossSpawn const* boss : _bosses)
            UpdateState(map, *boss);
    }

private:
    // Up while one of its spawns is alive, or while no timer runs (its grid may just not be loaded).
    static void UpdateState(Map* map, WorldBossSpawn const& boss)
    {
        time_t const now = GameTime::GetGameTime().count();
        time_t back = 0;
        Creature* alive = nullptr;

        for (uint32 spawnId : boss.spawns)
        {
            if (!map || !spawnId)
                continue;

            back = std::max(back, map->GetCreatureRespawnTime(spawnId));
            auto const bounds = map->GetCreatureBySpawnIdStore().equal_range(spawnId);
            for (auto itr = bounds.first; itr != bounds.second; ++itr)
                if (itr->second->IsAlive())
                    alive = itr->second;
        }

        if (alive)
            sWorldBossMgr->SetBossState(boss.entry, true, -1, alive);
        else if (back > now)
            sWorldBossMgr->SetBossState(boss.entry, false, int32(back - now));
        else
            sWorldBossMgr->SetBossState(boss.entry, true, -1);
    }

    std::vector<WorldBossSpawn const*> _bosses;
    uint32 _checkIn = 0;
};
}

// 119489 Unleashed Wrath, 144612 Massive Quake, 144630 Jadeflame Buffet, 144697 Eternal Agony: 60 to 100 yards around
// the boss, but only on those who fight it. The Sha stands near a camp, and players level in these zones.
class spell_pandaria_boss_wide_dc : public SpellScript
{
    PrepareSpellScript(spell_pandaria_boss_wide_dc);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        KeepFighters(targets, GetCaster());
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_pandaria_boss_wide_dc::FilterTargets,
            EFFECT_ALL, TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

bool DCPandariaWB::IsCelestialScheduledToday(uint32 entry)
{
    if (CelestialDays.empty())
        return true;

    auto const itr = CelestialDays.find(entry);
    if (itr == CelestialDays.end())
        return false;

    int const today = Acore::Time::TimeBreakdown(GameTime::GetGameTime().count()).tm_wday;
    return (itr->second & (1 << today)) != 0;
}

void AddSC_world_bosses_dc()
{
    new world_pandaria_bosses_dc();
    RegisterSpellScript(spell_pandaria_boss_wide_dc);
}
