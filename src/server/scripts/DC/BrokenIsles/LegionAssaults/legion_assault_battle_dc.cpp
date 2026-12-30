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
 * The closing battle of a Legion Assault. The event spawns one invisible creature per zone, and this is its script.
 *
 *   wait       until somebody of level 255 with the unfinished battle quest stands near
 *   muster     one minute, everybody of that level in the zone hears of it; the zone's own fighters arrive
 *   portals    four of them; a small group steps out of every living one every twenty seconds
 *   waves      two, the second when the first is nearly dead or after 75 seconds
 *   commander  calls help at 66% and at 33% health
 *   pause      three minutes, then the next battle for whoever comes later
 *
 * Who is there when the commander dies gets every goal of the quest, no matter who hit what. Twelve minutes after the
 * muster, or 90 seconds after the last one standing is gone, the battle is lost. It never begins when the assault would
 * end in the middle of it; if a game master stops the event, RemoveBattle() clears the place.
 *
 * Everything the battle calls stands in creature_summon_groups, every word in creature_text. All of it is in the phase
 * of the world quests, like this creature: nobody without the quests of the assault sees it or can be hurt by it.
 *
 * Every layer of the map (MapLayer.h) has this creature and so a battle of its own. They begin and end one by one, and
 * each takes only its own creatures away; the end of the event takes those of all layers.
 */

#include "Containers.h"
#include "Creature.h"
#include "CreatureScript.h"
#include "CreatureTextMgr.h"
#include "LegionAssaults.h"
#include "Map.h"
#include "MapLayer.h"
#include "MapMgr.h"
#include "ObjectAccessor.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "ScriptedCreature.h"
#include "TemporarySummon.h"
#include "WorldSession.h"
#include <algorithm>
#include <array>
#include <list>
#include <mutex>
#include <vector>

namespace DarkChaos::LegionAssaults
{
namespace
{
constexpr float RANGE_START = 60.0f;
constexpr float RANGE_BATTLE = 100.0f;
constexpr float RANGE_PORTAL = 15.0f;                       // a group belongs to the portal it stands in front of

constexpr uint32 MUSTER = 60;                               // all in seconds
constexpr uint32 LIMIT = 12 * MINUTE;
constexpr uint32 TIME_NEEDED = 13 * MINUTE;
constexpr uint32 NOBODY_LEFT = 90;
constexpr uint32 PAUSE = 3 * MINUTE;
constexpr uint32 PACK_EVERY = 20;
constexpr uint32 WAVE_AT_MOST = 75;
constexpr uint32 LOOK_EVERY = 5;

constexpr uint8 PORTALS = 4;

enum SummonGroups : uint8
{
    GROUP_PORTALS   = 1,
    GROUP_WAVE_1    = 2,
    GROUP_WAVE_2    = 3,
    GROUP_COMMANDER = 4,
    GROUP_HELP_66   = 5,
    GROUP_HELP_33   = 6,
    GROUP_ALLIES    = 7,
    GROUP_PACK      = 11                                    // to 14, one per portal
};

enum Texts : uint8
{
    SAY_MUSTER      = 0,                                    // of the battle itself, to the zone
    SAY_PORTALS     = 1,
    SAY_WAVES       = 2,
    SAY_WON         = 3,
    SAY_LOST        = 4,

    SAY_COMMANDER   = 0,
    SAY_HELP        = 1,
    SAY_ALLY        = 0
};

enum class Stage : uint8
{
    Wait,
    Muster,
    Portals,
    Wave1,
    Wave2,
    Commander,
    Pause
};

// What the last battle of each zone called, by layer. The script goes with the event, its summons do not.
std::mutex CalledLock;
std::array<std::array<std::vector<ObjectGuid>, MapLayer::MAX_LAYERS>, MAX_ASSAULTS> Called;

// Whatever the last battle of this zone called on this map and is still there
void RemoveBattle(Map* map, uint8 zone)
{
    std::vector<ObjectGuid> guids;
    {
        std::lock_guard<std::mutex> guard(CalledLock);
        guids.swap(Called[zone][map->GetLayer()]);
    }

    for (ObjectGuid guid : guids)
        if (Creature* creature = map->GetCreature(guid))
            creature->DespawnOrUnsummon();
}

// Three players of level 255 are the measure.
float HealthFor(std::size_t players)
{
    if (players <= 1)
        return 0.55f;

    return players == 2 ? 0.8f : 1.0f + 0.3f * float(players - 3);
}
}

struct npc_legion_assault_battle : public ScriptedAI
{
    explicit npc_legion_assault_battle(Creature* creature) : ScriptedAI(creature),
        _zone(uint8((creature->GetEntry() - NPC_BATTLE) / ENTRIES_PER_ZONE)) { }

    void MoveInLineOfSight(Unit* /*who*/) override { }
    void AttackStart(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void JustSummoned(Creature* summon) override
    {
        {
            std::lock_guard<std::mutex> guard(CalledLock);
            Called[_zone][me->GetMap()->GetLayer()].push_back(summon->GetGUID());
        }

        uint32 const offset = _zone * ENTRIES_PER_ZONE;
        if (summon->GetEntry() != NPC_LEGION_PORTAL + offset && summon->GetEntry() != NPC_COMMANDER + offset)
            return;

        summon->SetMaxHealth(uint32(float(summon->GetMaxHealth()) * HealthFor(Fighters().size())));
        summon->SetFullHealth();
        summon->ResetPlayerDamageReq();
    }

    void UpdateAI(uint32 diff) override
    {
        _clock += diff;
        if (_clock < IN_MILLISECONDS)
            return;

        _clock -= IN_MILLISECONDS;
        ++_seconds;

        if (_stage == Stage::Wait)
        {
            if (_seconds % LOOK_EVERY == 0 && SecondsLeft(_zone) >= TIME_NEEDED && IsSomebodyReady())
                Muster();
            return;
        }

        if (_stage == Stage::Pause)
        {
            if (_seconds >= PAUSE)
                Enter(Stage::Wait);
            return;
        }

        ++_battle;
        std::vector<Player*> const fighters = Fighters();
        _nobody = fighters.empty() ? _nobody + 1 : 0;
        if (_nobody >= NOBODY_LEFT || _battle >= LIMIT)
        {
            End(false);
            return;
        }

        if (_battle % LOOK_EVERY == 0)
            SendIntoBattle(fighters);

        UpdateStage(fighters.size());
    }

private:
    void Enter(Stage stage)
    {
        _stage = stage;
        _seconds = 0;
    }

    uint32 BattleQuest() const
    {
        return _zone < MAX_ASSAULTS ? Get(_zone).battleQuest : 0;
    }

    // Everybody of level 255 who stands here in this phase, with the quest or without.
    std::vector<Player*> Fighters() const
    {
        std::vector<Player*> fighters;
        me->GetMap()->DoForAllPlayers([this, &fighters](Player* player)
        {
            if (player->GetLevel() >= ASSAULT_LEVEL && player->IsAlive() && !player->IsGameMaster() &&
                player->InSamePhase(me) && me->IsWithinDist(player, RANGE_BATTLE))
                fighters.push_back(player);
        });

        return fighters;
    }

    bool IsSomebodyReady() const
    {
        uint32 const questId = BattleQuest();
        std::vector<Player*> const fighters = Fighters();
        return questId && std::ranges::any_of(fighters, [this, questId](Player const* player)
        {
            return me->IsWithinDist(player, RANGE_START) && player->GetQuestStatus(questId) == QUEST_STATUS_INCOMPLETE;
        });
    }

    std::vector<Creature*> Living(std::vector<ObjectGuid> const& guids) const
    {
        std::vector<Creature*> living;
        for (ObjectGuid guid : guids)
            if (Creature* creature = ObjectAccessor::GetCreature(*me, guid); creature && creature->IsAlive())
                living.push_back(creature);

        return living;
    }

    std::vector<ObjectGuid> Summon(uint8 group)
    {
        std::list<TempSummon*> summons;
        me->SummonCreatureGroup(group, &summons);

        std::vector<ObjectGuid> guids;
        for (TempSummon const* summon : summons)
            guids.push_back(summon->GetGUID());

        return guids;
    }

    void SummonEnemies(uint8 group)
    {
        _wave = Summon(group);
        _enemies.insert(_enemies.end(), _wave.begin(), _wave.end());
    }

    void SayToZone(uint8 text) const
    {
        me->GetMap()->DoForAllPlayers([this, text](Player* player)
        {
            if (player->GetLevel() >= ASSAULT_LEVEL && player->GetZoneId() == me->GetZoneId())
                Tell(player, sCreatureTextMgr->GetLocalizedChatString(me->GetEntry(), GENDER_MALE, text, 0,
                    player->GetSession()->GetSessionDbLocaleIndex()));
        });
    }

    void Muster()
    {
        RemoveBattle(me->GetMap(), _zone);
        _portals.clear();
        _enemies.clear();
        _wave.clear();
        _commander.Clear();
        _help = 0;
        _battle = 0;
        _nobody = 0;
        Enter(Stage::Muster);
        SayToZone(SAY_MUSTER);
        _allies = Summon(GROUP_ALLIES);
        if (std::vector<Creature*> const allies = Living(_allies); !allies.empty())
            allies.front()->AI()->Talk(SAY_ALLY);
    }

    void UpdateStage(std::size_t fighters)
    {
        switch (_stage)
        {
            case Stage::Muster:
                if (_seconds < MUSTER)
                    return;

                Enter(Stage::Portals);
                SayToZone(SAY_PORTALS);
                _portals = Summon(GROUP_PORTALS);
                break;
            case Stage::Portals:
                if (std::vector<Creature*> const portals = Living(_portals); !portals.empty())
                    UpdatePortals(portals, fighters);
                else
                {
                    Enter(Stage::Wave1);
                    SayToZone(SAY_WAVES);
                    SummonEnemies(GROUP_WAVE_1);
                }
                break;
            case Stage::Wave1:
                if (IsWaveOver())
                {
                    Enter(Stage::Wave2);
                    SummonEnemies(GROUP_WAVE_2);
                }
                break;
            case Stage::Wave2:
                if (IsWaveOver())
                {
                    Enter(Stage::Commander);
                    SummonEnemies(GROUP_COMMANDER);
                    if (std::vector<Creature*> const commander = Living(_wave); !commander.empty())
                    {
                        _commander = commander.front()->GetGUID();
                        commander.front()->AI()->Talk(SAY_COMMANDER);
                    }
                }
                break;
            case Stage::Commander:
                UpdateCommander();
                break;
            default:
                break;
        }
    }

    // One group after the other, five seconds apart; the more players, the more demons may be there at once.
    void UpdatePortals(std::vector<Creature*> const& portals, std::size_t fighters)
    {
        for (uint8 i = 0; i < PORTALS; ++i)
        {
            if ((_seconds + i * PACK_EVERY / PORTALS) % PACK_EVERY || Living(_enemies).size() >= 4 + 2 * fighters)
                continue;

            std::vector<TempSummonData> const* pack = sObjectMgr->GetSummonGroup(me->GetEntry(), SUMMONER_TYPE_CREATURE,
                GROUP_PACK + i);
            if (pack && !pack->empty() && std::ranges::any_of(portals, [pack](Creature const* portal)
            {
                return portal->GetExactDist(pack->front().pos) < RANGE_PORTAL;
            }))
                SummonEnemies(GROUP_PACK + i);
        }
    }

    bool IsWaveOver() const
    {
        return _seconds >= LOOK_EVERY && (_seconds >= WAVE_AT_MOST || Living(_wave).size() <= 1);
    }

    void UpdateCommander()
    {
        Creature* commander = ObjectAccessor::GetCreature(*me, _commander);
        if (!commander || !commander->IsAlive())
        {
            End(commander != nullptr);
            return;
        }

        if (commander->GetHealthPct() > (_help ? 33.0f : 66.0f) || _help > 1)
            return;

        commander->AI()->Talk(SAY_HELP);
        SummonEnemies(_help ? GROUP_HELP_33 : GROUP_HELP_66);
        ++_help;
    }

    // Whoever stands idle gets somebody to fight: the enemies a player, or an ally of theirs, and the other way round.
    void SendIntoBattle(std::vector<Player*> const& fighters) const
    {
        std::vector<Creature*> const allies = Living(_allies);
        std::vector<Creature*> const enemies = Living(_enemies);

        for (Creature* enemy : enemies)
            if (!enemy->GetVictim() && !enemy->IsInEvadeMode())
            {
                if (!fighters.empty())
                    enemy->AI()->AttackStart(Acore::Containers::SelectRandomContainerElement(fighters));
                else if (!allies.empty())
                    enemy->AI()->AttackStart(Acore::Containers::SelectRandomContainerElement(allies));
            }

        std::vector<Creature*> const portals = Living(_portals);
        for (Creature* ally : allies)
            if (!ally->GetVictim() && !ally->IsInEvadeMode() && !(enemies.empty() && portals.empty()))
                ally->AI()->AttackStart(Acore::Containers::SelectRandomContainerElement(
                    enemies.empty() ? portals : enemies));
    }

    void End(bool won)
    {
        uint32 const questId = BattleQuest();
        uint32 const offset = _zone * ENTRIES_PER_ZONE;
        if (won && questId)
        {
            std::vector<Player*> winners;                   // the dead have fought, too
            me->GetMap()->DoForAllPlayers([this, questId, &winners](Player* player)
            {
                if (player->GetQuestStatus(questId) == QUEST_STATUS_INCOMPLETE && player->InSamePhase(me) &&
                    me->IsWithinDist(player, RANGE_BATTLE))
                    winners.push_back(player);
            });

            for (Player* player : winners)
            {
                for (uint8 i = 0; i < PORTALS; ++i)
                    player->KilledMonsterCredit(NPC_LEGION_PORTAL + offset);
                player->KilledMonsterCredit(NPC_COMMANDER + offset);
            }
        }

        SayToZone(won ? SAY_WON : SAY_LOST);
        for (std::vector<ObjectGuid> const* guids : { &_portals, &_enemies })
            for (Creature* creature : Living(*guids))
                creature->DespawnOrUnsummon();              // a body stays for its loot

        for (Creature* ally : Living(_allies))
            ally->DespawnOrUnsummon(20s);

        Enter(Stage::Pause);
    }

    uint8 const _zone;
    Stage _stage = Stage::Wait;
    uint32 _clock = 0;                                      // milliseconds
    uint32 _seconds = 0;                                    // in this stage
    uint32 _battle = 0;                                     // since the muster
    uint32 _nobody = 0;                                     // since the last player who can fight was here
    uint8 _help = 0;
    std::vector<ObjectGuid> _allies;
    std::vector<ObjectGuid> _portals;
    std::vector<ObjectGuid> _enemies;
    std::vector<ObjectGuid> _wave;                          // the last group of them
    ObjectGuid _commander;
};

// By the world's thread when an event ends: no map runs then.
void RemoveBattle(uint8 zone)
{
    if (Map* map = sMapMgr->FindBaseNonInstanceMap(MAP_BROKEN_ISLES))
        RemoveBattle(map, zone);

    for (Map* layer : sMapMgr->GetLayers(MAP_BROKEN_ISLES))
        RemoveBattle(layer, zone);
}
}

void AddSC_legion_assault_battle_dc()
{
    using namespace DarkChaos::LegionAssaults;
    RegisterCreatureAI(npc_legion_assault_battle);
}
