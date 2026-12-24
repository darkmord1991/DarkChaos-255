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
 * World bosses of the Broken Isles (map 1220): which of the eleven is there, registration with our world boss manager,
 * and the spell scripts that several fights share.
 *
 * Two bosses a week, never in the same zone: one of the five of Azsuna and Val'sharah, one of the six of Highmountain,
 * Stormheim and Suramar. Each boss has a game event of one week that comes back after five or six weeks; it starts on
 * Thursday at 6:00, when the weekly quests begin anew, and tells the realm by its description. The manager then does
 * for the boss what it does for Pandaria's: loot once per player and week, and the state for the boss bar, the map
 * pins and the Group Finder. A boss that is beaten comes back after half an hour, for players who have not had their
 * loot.
 *
 *   .event start <id> brings a boss at once, .event stop <id> takes it away.
 *
 *   spell_legion_boss_area_dc       a blow over an area around the caster: only on those who fight the boss
 *   spell_legion_boss_beat_dc       the same for one that beats again and again: a bot, which stays, loses little
 *   spell_legion_boss_place_dc      the same around a place
 *   spell_legion_boss_front_dc      the same in a cone of 60 degrees in front of the boss
 *   spell_legion_boss_narrow_dc     the same, 25 degrees wide
 *   spell_legion_boss_behind_dc     the same behind it, 60 degrees wide
 *   spell_legion_boss_lane_dc       the same in a straight lane in front of it
 *   spell_legion_boss_spare_dc      a blow at one player: bots take a part of it
 *   spell_legion_boss_ground_dc     an area on the ground: only on those who fight the boss
 *   npc_legion_boss_mark_dc         8600002, the ring on the ground before a blow lands
 */

#include "CreatureScript.h"
#include "GameEventMgr.h"
#include "GameTime.h"
#include "MapMgr.h"
#include "ObjectMgr.h"
#include "WorldScript.h"
#include "legion_world_bosses_dc.h"
#include <string_view>

using namespace DCLegionWB;

namespace
{
struct LegionWorldBoss
{
    uint32 entry;               // who carries the loot
    uint32 spawnId;
    uint16 eventId;
    uint32 zone;
    std::string_view name;
};

constexpr std::array<LegionWorldBoss, 11> LegionWorldBosses =
{{
    { NPC_LEVANTUS,         6090001, 221, 7334, "Levantus" },
    { NPC_HUMONGRIS,        6090004, 222, 7558, "Humongris" },
    { NPC_CALAMIR,          6090002, 223, 7334, "Calamir" },
    { NPC_SHARTHOS,         6090006, 224, 7558, "Shar'thos" },
    { NPC_WITHERED_JIM,     6090003, 225, 7334, "Withered J'im" },
    { NPC_FLOTSAM,          6090007, 226, 7503, "Flotsam" },
    { NPC_NITHOGG,          6090009, 227, 7541, "Nithogg" },
    { NPC_ANA_MOUZ,         6090013, 228, 7637, "Ana-Mouz" },
    { NPC_DRUGON,           6090008, 229, 7503, "Drugon the Frostblood" },
    { NPC_CAPTAIN_HRING,    6090010, 230, 7541, "The Soultakers" },
    { NPC_NAZAK,            6090014, 231, 7637, "Na'zak the Fiend" }
}};

constexpr uint32 StateInterval = 10 * IN_MILLISECONDS;

class world_broken_isles_bosses_dc : public WorldScript
{
public:
    world_broken_isles_bosses_dc() : WorldScript("world_broken_isles_bosses_dc",
        { WORLDHOOK_ON_STARTUP, WORLDHOOK_ON_UPDATE }) { }

    // A boss whose rows are not in the world yet is left out.
    void OnStartup() override
    {
        for (LegionWorldBoss const& boss : LegionWorldBosses)
        {
            CreatureData const* data = sObjectMgr->GetCreatureData(boss.spawnId);
            if (!data || data->id != boss.entry)
                continue;

            sWorldBossMgr->RegisterBoss(boss.entry, boss.spawnId, boss.name, boss.zone, data->spawntimesecs);
            _bosses.push_back(&boss);
        }
    }

    void OnUpdate(uint32 diff) override
    {
        _checkIn += diff;
        if (_checkIn < StateInterval)
            return;

        _checkIn = 0;
        Map* map = sMapMgr->FindMap(MapBrokenIsles, 0);
        for (LegionWorldBoss const* boss : _bosses)
            UpdateState(map, *boss);
    }

private:
    // Up while it is its week and no timer runs (its grid may just not be loaded).
    static void UpdateState(Map* map, LegionWorldBoss const& boss)
    {
        if (!sGameEventMgr->IsActiveEvent(boss.eventId))
        {
            sWorldBossMgr->SetBossState(boss.entry, false, -1);
            return;
        }

        time_t const now = GameTime::GetGameTime().count();
        time_t const back = map ? map->GetCreatureRespawnTime(boss.spawnId) : 0;
        Creature* alive = nullptr;
        if (map)
        {
            auto const bounds = map->GetCreatureBySpawnIdStore().equal_range(boss.spawnId);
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

    std::vector<LegionWorldBoss const*> _bosses;
    uint32 _checkIn = 0;
};
}

// Which part of the area around the caster a blow covers.
struct BlowShape
{
    float width = 0.0f;                 // of a cone; 0 = no cone
    float direction = 0.0f;             // of the cone, from the way the caster looks
    float laneHalfWidth = 0.0f;         // of a lane in front of the caster; 0 = no lane
};

constexpr float Degree = float(M_PI) / 180.0f;
constexpr BlowShape ShapeAll;
constexpr BlowShape ShapeFront = { 60.0f * Degree };
constexpr BlowShape ShapeNarrow = { 25.0f * Degree };
constexpr BlowShape ShapeBehind = { 60.0f * Degree, float(M_PI) };
constexpr BlowShape ShapeLane = { 0.0f, 0.0f, 4.0f };       // Legion's lanes are 5 yards wide, plus the players' size

// Keeps a blow over an area to those who fight the boss and stand in its shape, and takes at most a part of a bot's
// health.
class spell_legion_boss_fighters_dc : public SpellScript
{
    PrepareSpellScript(spell_legion_boss_fighters_dc);

public:
    spell_legion_boss_fighters_dc(uint32 targets, int32 botPct, BlowShape const& shape) :
        _targets(targets), _botPct(botPct), _shape(shape) { }

private:
    bool IsInShape(WorldObject const* target)
    {
        Unit* caster = GetCaster();
        if (_shape.laneHalfWidth > 0.0f)
            return IsInLane(caster->GetPosition(), caster->GetOrientation(), target->GetPosition(), 100.0f,
                _shape.laneHalfWidth);

        if (_shape.width <= 0.0f)
            return true;

        float const angle = caster->GetRelativeAngle(target) - _shape.direction;
        return std::fabs(Position::NormalizeOrientation(angle + float(M_PI)) - float(M_PI)) <= _shape.width / 2.0f;
    }

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        Creature* boss = BossOf(GetCaster());
        if (!boss)
            return;

        targets.remove_if([this, boss](WorldObject* target)
        {
            Unit const* unit = target->ToUnit();
            return !unit || !Fights(unit, boss) || !IsInShape(target);
        });
    }

    void SpareBots()
    {
        if (Unit const* target = GetHitUnit(); target && GetHitDamage() > 0)
            SetHitDamage(SpareBot(target, GetHitDamage(), _botPct));
    }

    void Register() override
    {
        if (_targets)
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_legion_boss_fighters_dc::FilterTargets,
                EFFECT_ALL, Targets(_targets));

        OnHit += SpellHitFn(spell_legion_boss_fighters_dc::SpareBots);
    }

    uint32 const _targets;
    int32 const _botPct;
    BlowShape const _shape;
};

class spell_legion_boss_ground_dc : public AuraScript
{
    PrepareAuraScript(spell_legion_boss_ground_dc);

    bool IsFighter(Unit* target)
    {
        Creature* boss = BossOf(GetCaster());
        return !boss || target == boss || Fights(target, boss);
    }

    void Register() override
    {
        DoCheckAreaTarget += AuraCheckAreaTargetFn(spell_legion_boss_ground_dc::IsFighter);
    }
};

struct npc_legion_boss_mark_dc : public PropAI
{
    npc_legion_boss_mark_dc(Creature* creature) : PropAI(creature) { }
};

void AddSC_world_bosses_broken_isles_dc()
{
    RegisterCreatureAI(npc_legion_boss_mark_dc);
    new world_broken_isles_bosses_dc();
    RegisterSpellScriptWithArgs(spell_legion_boss_fighters_dc, "spell_legion_boss_area_dc",
        uint32(TARGET_UNIT_SRC_AREA_ENEMY), 25, ShapeAll);
    RegisterSpellScriptWithArgs(spell_legion_boss_fighters_dc, "spell_legion_boss_beat_dc",
        uint32(TARGET_UNIT_SRC_AREA_ENEMY), 8, ShapeAll);
    RegisterSpellScriptWithArgs(spell_legion_boss_fighters_dc, "spell_legion_boss_front_dc",
        uint32(TARGET_UNIT_SRC_AREA_ENEMY), 25, ShapeFront);
    RegisterSpellScriptWithArgs(spell_legion_boss_fighters_dc, "spell_legion_boss_narrow_dc",
        uint32(TARGET_UNIT_SRC_AREA_ENEMY), 8, ShapeNarrow);
    RegisterSpellScriptWithArgs(spell_legion_boss_fighters_dc, "spell_legion_boss_behind_dc",
        uint32(TARGET_UNIT_SRC_AREA_ENEMY), 25, ShapeBehind);
    RegisterSpellScriptWithArgs(spell_legion_boss_fighters_dc, "spell_legion_boss_lane_dc",
        uint32(TARGET_UNIT_SRC_AREA_ENEMY), 25, ShapeLane);
    RegisterSpellScriptWithArgs(spell_legion_boss_fighters_dc, "spell_legion_boss_place_dc",
        uint32(TARGET_UNIT_DEST_AREA_ENEMY), 25, ShapeAll);
    RegisterSpellScriptWithArgs(spell_legion_boss_fighters_dc, "spell_legion_boss_spare_dc",
        uint32(0), 25, ShapeAll);
    RegisterSpellScript(spell_legion_boss_ground_dc);
}
