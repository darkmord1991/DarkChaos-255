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
 * Cathedral of Eternal Night (map 1677) instance script: bosses, doors, and every scene that is no fight.
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/CathedralEternalNight/instance_cathedral_of_eternal_night.cpp
 * and cathedral_of_eternal_night.cpp at d107da614).
 *
 *   instance_cathedral_of_eternal_night    map 1677
 *
 * DC deltas vs LegionCore:
 *   * The scenes (Mephistroth behind the entrance, the soldiers, Maiev on the stairs, the way up to the summit) are
 *     started by one look per second at where the players are. LegionCore hung them on the sight of passive creatures.
 *     The spoken conversations of Legion do not exist in 3.3.5.
 *   * What is over stays over after a restart: the scene behind the entrance, Gazerax, Nal'asha and the four Dreadwings
 *     are saved, not only the bosses.
 *   * The four Dreadwings land on the summit, where melee fighters reach them. In LegionCore they circled in the air.
 *   * Domatrax also comes when nobody touches the Aegis: ten seconds after the first player on the summit while only
 *     playerbots are there, a minute with a human.
 *   * Mephistroth comes when no living Dreadwing is left, whatever happened to them.
 *   * Dul'zak does not charge across the hall at players 130 yards away. He walks his round and is met there.
 */

#include "Creature.h"
#include "CreatureAI.h"
#include "GameObject.h"
#include "InstanceMapScript.h"
#include "InstanceScript.h"
#include "Map.h"
#include "Random.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "TaskScheduler.h"
#include "TemporarySummon.h"
#include "../../Pandaria/pandaria_script_helpers.h"
#include "cathedral_of_eternal_night_dc.h"
#include <algorithm>
#include <cmath>
#include <functional>
#include <list>

using namespace CathedralOfEternalNight;

namespace
{
DoorData const doorData[] =
{
    { GO_AGRONOX_DOOR,        DATA_AGRONOX,     DOOR_TYPE_PASSAGE },
    { GO_THRASHBITE_ENTRANCE, DATA_THRASHBITE,  DOOR_TYPE_ROOM    },
    { GO_THRASHBITE_EXIT,     DATA_THRASHBITE,  DOOR_TYPE_PASSAGE },
    { GO_SUMMIT_ENTRANCE,     DATA_DOMATRAX,    DOOR_TYPE_ROOM    },
    { GO_SUMMIT_ENTRANCE,     DATA_MEPHISTROTH, DOOR_TYPE_ROOM    },
    { 0,                      0,                DOOR_TYPE_ROOM    }
};

ObjectData const creatureData[] =
{
    { NPC_AGRONOX,              DATA_AGRONOX              },
    { NPC_THRASHBITE,           DATA_THRASHBITE           },
    { NPC_DOMATRAX,             DATA_DOMATRAX             },
    { NPC_MEPHISTROTH,          DATA_MEPHISTROTH          },
    { NPC_AEGIS_OF_DOMATRAX,    DATA_AEGIS_OF_DOMATRAX    },
    { NPC_AEGIS_OF_MEPHISTROTH, DATA_AEGIS_OF_MEPHISTROTH },
    { 0,                        0                         }
};

ObjectData const gameObjectData[] =
{
    { GO_NALASHA_BARRIER_WEST, DATA_BARRIER_WEST },
    { GO_NALASHA_BARRIER_EAST, DATA_BARRIER_EAST },
    { GO_LAST_AEGIS,           DATA_LAST_AEGIS   },
    { 0,                       0                 }
};

enum Texts
{
    SAY_MAIEV_LIBRARY           = 0,
    SAY_MAIEV_LEAVES            = 1,
    SAY_SCAVENGER_RUN           = 0,
    SAY_ILLIDAN_SKIES           = 3
};

enum Spells
{
    SPELL_MEPHISTROTH_VANISH    = 240738,
    SPELL_ILLIDAN_ARRIVES       = 239484,
    SPELL_IMAGE_ARRIVES         = 241351,
    SPELL_SPAWN_FEIGN_DEATH     = 35356
};

enum class Scene : uint8
{
    Entrance,
    Soldiers,
    Library,
    WayToSummit,

    Count
};

float const EntranceFloor = 349.94f;            // the scenes of the ground floor ignore the stairs above this height
float const SummitFloor = 528.0f;

Position const EntranceMark = { -558.1f, 2525.4f, 334.5f, 0.0f };
Position const LibraryMark = { -643.6f, 2526.8f, 394.9f, 0.0f };
Position const WayToSummitMark = { -603.6f, 2526.5f, 483.3f, 0.0f };
Position const KhadgarImage = { -594.75f, 2526.80f, 532.37f, 3.19f };
Position const IllidanBeforeMephistroth = { -600.66f, 2527.25f, 532.47f, 0.02f };

// The paths of LegionCore's waypoint_data_script, by their old numbers.
std::vector<Position> const IllidanEntrance =                                  // 387377
{
    { -652.91f, 2527.94f, 335.06f }, { -625.43f, 2535.35f, 334.36f }, { -572.46f, 2526.00f, 334.82f }
};

std::vector<Position> const MaievEntrance =                                    // 387378
{
    { -652.97f, 2527.81f, 335.06f }, { -624.66f, 2519.44f, 334.36f }, { -572.40f, 2526.06f, 334.83f }
};

std::vector<Position> const MaievToLibrary =                                   // 387379
{
    { -641.87f, 2525.24f, 394.90f }, { -633.42f, 2518.25f, 398.65f }, { -624.22f, 2522.19f, 404.43f },
    { -626.75f, 2535.30f, 412.40f }, { -635.37f, 2537.15f, 417.59f }, { -641.00f, 2532.12f, 421.57f },
    { -641.82f, 2526.42f, 421.57f }, { -637.38f, 2519.00f, 422.91f }, { -632.03f, 2517.56f, 426.09f },
    { -627.51f, 2519.33f, 428.69f }, { -625.21f, 2522.56f, 430.89f }, { -624.03f, 2527.54f, 431.18f },
    { -622.31f, 2527.70f, 431.18f }
};

std::vector<Position> const LibraryFlight =                                    // 387382
{
    { -472.51f, 2524.06f, 436.46f }, { -464.36f, 2532.04f, 437.30f }, { -458.53f, 2534.43f, 440.92f },
    { -450.83f, 2531.97f, 445.36f }, { -447.74f, 2523.54f, 446.62f }, { -437.38f, 2523.94f, 446.94f },
    { -415.21f, 2523.45f, 446.84f }, { -404.21f, 2528.12f, 446.83f }, { -398.17f, 2531.46f, 447.95f },
    { -391.99f, 2524.27f, 448.91f }
};

std::vector<Position> const WayToSummit =                                      // 387384
{
    { -612.08f, 2528.27f, 484.18f }, { -619.15f, 2535.08f, 484.90f }, { -627.34f, 2537.70f, 489.94f },
    { -633.62f, 2531.72f, 494.34f }, { -631.71f, 2520.73f, 494.34f }, { -623.34f, 2518.33f, 499.69f },
    { -615.79f, 2525.38f, 505.67f }, { -619.22f, 2536.04f, 511.96f }, { -627.78f, 2537.22f, 516.94f },
    { -633.16f, 2532.63f, 521.00f }, { -633.51f, 2523.54f, 521.01f }, { -624.45f, 2518.75f, 525.74f },
    { -618.36f, 2522.04f, 529.80f }, { -614.67f, 2527.71f, 530.62f }, { -599.67f, 2527.11f, 532.32f }
};

std::vector<Position> const IllidanToSummit =                                  // 387354
{
    { -593.86f, 2526.82f, 532.44f }, { -589.92f, 2526.99f, 533.10f }, { -587.27f, 2527.10f, 534.15f },
    { -574.76f, 2527.11f, 534.03f }, { -566.67f, 2526.90f, 534.03f }, { -551.60f, 2526.50f, 534.03f }
};

// Where the four Dreadwings land (387386-387389 of LegionCore).
Position const DreadwingLanding[] =
{
    { -520.52f, 2503.52f, 533.94f, 2.36f },
    { -563.54f, 2504.05f, 533.94f, 0.79f },
    { -563.81f, 2548.02f, 533.94f, 5.50f },
    { -520.46f, 2547.97f, 533.94f, 3.93f }
};

// Behind the library's eastern door: whoever stands here runs away when Thrashbite falls.
bool IsBehindLibrary(Creature const* creature)
{
    Position const& home = creature->GetHomePosition();
    return home.GetPositionX() >= -487.1f && home.GetPositionX() <= -467.6f
        && home.GetPositionZ() >= 434.0f && home.GetPositionZ() <= 443.4f;
}
}

class instance_cathedral_of_eternal_night : public InstanceMapScript
{
public:
    instance_cathedral_of_eternal_night() : InstanceMapScript(CENScriptName, MapCathedralOfEternalNight) { }

    struct instance_cathedral_of_eternal_night_InstanceMapScript : public InstanceScript
    {
        instance_cathedral_of_eternal_night_InstanceMapScript(Map* map) : InstanceScript(map)
        {
            SetHeaders(DataHeader);
            SetBossNumber(EncounterCount);
            SetPersistentDataCount(PERSISTENT_COUNT);
            LoadDoorData(doorData);
            LoadObjectData(creatureData, gameObjectData);

            scheduler.Schedule(5s, [this](TaskContext context)
            {
                WatchPlayers();
                context.Repeat(1s);
            });
        }

        void OnCreatureCreate(Creature* creature) override
        {
            InstanceScript::OnCreatureCreate(creature);

            if (creature->IsSummon())
                return;

            switch (creature->GetEntry())
            {
                case NPC_MEPHISTROTH_ENTRANCE:
                    KeepUnless(GetPersistentData(PERSISTENT_ENTRANCE), creature, _entranceMephistroth);
                    break;
                case NPC_ILLIDAN:
                    if (creature->GetPositionZ() < EntranceFloor)
                        KeepUnless(GetPersistentData(PERSISTENT_ENTRANCE), creature, _entranceIllidan);
                    else
                        KeepUnless(IsBossDone(DATA_DOMATRAX), creature, _summitIllidan);
                    break;
                case NPC_MAIEV:
                    if (creature->GetPositionZ() < EntranceFloor)
                        KeepUnless(GetPersistentData(PERSISTENT_ENTRANCE), creature, _entranceMaiev);
                    else
                        KeepUnless(IsBossDone(DATA_DOMATRAX), creature, _summitMaiev);
                    break;
                case NPC_MAIEV_LIBRARY:
                    KeepUnless(IsBossDone(DATA_THRASHBITE), creature, _libraryMaiev);
                    break;
                case NPC_FELGUARD_ENTRANCE:
                case NPC_WRATHGUARD_ENTRANCE:
                    _entranceGuards.push_back(creature->GetGUID());
                    break;
                case NPC_SOLDIER:
                    // The dead of the hall lie there (their auras do it); the living ones wait for the Dreadwings.
                    if (!creature->HasAura(SPELL_SPAWN_FEIGN_DEATH))
                        _soldiers.push_back(creature->GetGUID());
                    break;
                case NPC_DREADWING_HUNTER:
                    _hunters.push_back(creature->GetGUID());
                    break;
                case NPC_HELBLAZE_IMP:
                case NPC_HELBLAZE_IMP_LIBRARY:
                case NPC_WYRMTONGUE_SCAVENGER:
                    if (IsBehindLibrary(creature))
                    {
                        if (IsBossDone(DATA_THRASHBITE))
                            creature->DespawnOrUnsummon(1s, 24h);
                        else
                            _runaways.push_back(creature->GetGUID());
                    }
                    break;
                case NPC_DREADWING_GUARD:
                    _dreadwings.push_back(creature->GetGUID());
                    DCCathedral::Conceal(creature);
                    break;
                case NPC_AEGIS_OF_MEPHISTROTH:
                    creature->SetVisible(IsBossDone(DATA_DOMATRAX) && !IsBossDone(DATA_MEPHISTROTH));
                    break;
                case NPC_ILLIDAN_OVERHEAD:
                    creature->SetReactState(REACT_PASSIVE);
                    creature->SetVisible(false);
                    _overhead.push_back(creature->GetGUID());
                    break;
                default:
                    break;
            }
        }

        void OnGameObjectCreate(GameObject* go) override
        {
            InstanceScript::OnGameObjectCreate(go);

            // The object is not in the map's store yet, so it is handed over instead of looked up.
            switch (go->GetEntry())
            {
                // The group comes up from the library on the east side; the stairs to the summit are in the west.
                case GO_NALASHA_BARRIER_EAST:
                    HandleGameObject(ObjectGuid::Empty, true, go);
                    break;
                case GO_NALASHA_BARRIER_WEST:
                    HandleGameObject(ObjectGuid::Empty, GetPersistentData(PERSISTENT_NALASHA) != 0, go);
                    break;
                case GO_LAST_AEGIS:
                    HandleGameObject(ObjectGuid::Empty, IsBossDone(DATA_MEPHISTROTH), go);
                    break;
                default:
                    if (go->GetEntry() >= GO_BOOKCASE_FIRST && go->GetEntry() <= GO_BOOKCASE_LAST)
                        _bookcases.push_back(go->GetGUID());
                    break;
            }
        }

        void OnUnitDeath(Unit* unit) override
        {
            InstanceScript::OnUnitDeath(unit);

            if (unit->GetEntry() == NPC_GAZERAX && !GetPersistentData(PERSISTENT_GAZERAX))
            {
                StorePersistentData(PERSISTENT_GAZERAX, 1);
                scheduler.Schedule(6s, [this](TaskContext const& /*context*/)
                {
                    DCCathedral::SendAction(GetCreature(DATA_THRASHBITE), ACTION_APPEAR);
                });
            }
        }

        bool SetBossState(uint32 type, EncounterState state) override
        {
            if (!InstanceScript::SetBossState(type, state))
                return false;

            switch (type)
            {
                case DATA_THRASHBITE:
                    if (state != DONE)
                        CloseBookcases();
                    else
                        EmptyLibrary();
                    break;
                case DATA_DOMATRAX:
                    if (state == DONE)
                        if (Creature* aegis = GetCreature(DATA_AEGIS_OF_MEPHISTROTH))
                            aegis->SetVisible(true);
                    break;
                case DATA_MEPHISTROTH:
                    SetIllidanOverhead(state == IN_PROGRESS);
                    HandleGameObject(DATA_LAST_AEGIS, state == DONE);
                    if (state == DONE)
                        Finale();
                    break;
                default:
                    break;
            }

            return true;
        }

        void SetData(uint32 type, uint32 data) override
        {
            switch (type)
            {
                case DATA_NALASHA:
                    HandleGameObject(DATA_BARRIER_EAST, data != IN_PROGRESS);
                    if (data == DONE)
                    {
                        HandleGameObject(DATA_BARRIER_WEST, true);
                        StorePersistentData(PERSISTENT_NALASHA, 1);
                    }
                    break;
                case DATA_START_DOMATRAX:
                    StartDomatrax();
                    break;
                case DATA_DOMATRAX_GONE:
                    _domatraxCalled = false;
                    _secondsOnSummit = 0;
                    DCCathedral::SendAction(GetCreature(DATA_AEGIS_OF_DOMATRAX), ACTION_AEGIS_WAITS);
                    break;
                case DATA_ILLIDAN_OVERHEAD:
                    SetIllidanOverhead(data != 0);
                    break;
                default:
                    break;
            }
        }

        uint32 GetData(uint32 type) const override
        {
            switch (type)
            {
                case DATA_THRASHBITE_READY:
                    return GetPersistentData(PERSISTENT_GAZERAX);
                case DATA_MEPHISTROTH_READY:
                    return IsBossDone(DATA_DOMATRAX) && GetPersistentData(PERSISTENT_DREADWINGS);
                default:
                    return 0;
            }
        }

    private:
        // A creature of a scene that is over leaves again; its place is kept for a day.
        static void KeepUnless(bool over, Creature* creature, ObjectGuid& slot)
        {
            if (over)
                creature->DespawnOrUnsummon(1s, 24h);
            else
                slot = creature->GetGUID();
        }

        bool AnyPlayer(std::function<bool(Player const*)> const& where) const
        {
            for (auto const& ref : instance->GetPlayers())
                if (DCCathedral::IsFighter(ref.GetSource()) && where(ref.GetSource()))
                    return true;

            return false;
        }

        static bool IsNear(Player const* player, Position const& mark, float distance, float height)
        {
            return player->IsWithinDist2d(&mark, distance)
                && std::abs(player->GetPositionZ() - mark.GetPositionZ()) <= height;
        }

        // True the first time it is asked for a scene.
        bool Begin(Scene scene)
        {
            bool& begun = _begun[std::size_t(scene)];
            if (begun)
                return false;

            begun = true;
            return true;
        }

        void WatchPlayers()
        {
            if (!GetPersistentData(PERSISTENT_ENTRANCE) && !_begun[std::size_t(Scene::Entrance)]
                && AnyPlayer([](Player const* player)
                {
                    return player->GetPositionZ() <= EntranceFloor && player->IsWithinDist2d(&EntranceMark, 85.0f);
                }))
                EntranceScene();

            if (!_begun[std::size_t(Scene::Soldiers)])
                SoldierScene();

            if (_libraryMaiev && !_begun[std::size_t(Scene::Library)]
                && AnyPlayer([](Player const* player) { return IsNear(player, LibraryMark, 17.0f, 8.0f); }))
                LibraryScene();

            if (!_begun[std::size_t(Scene::WayToSummit)] && !IsBossDone(DATA_DOMATRAX)
                && AnyPlayer([](Player const* player) { return IsNear(player, WayToSummitMark, 20.0f, 8.0f); }))
                WayToSummitScene();

            WatchSummit();
        }

        // Mephistroth looks up from his pit, sends two guards at the players and leaves; Illidan and Maiev follow him.
        void EntranceScene()
        {
            Begin(Scene::Entrance);
            StorePersistentData(PERSISTENT_ENTRANCE, 1);

            if (Creature* illidan = instance->GetCreature(_entranceIllidan))
            {
                DCCathedral::FollowPoints(illidan, IllidanEntrance, FORCED_MOVEMENT_RUN);
                illidan->DespawnOrUnsummon(20s, 24h);
            }

            if (Creature* maiev = instance->GetCreature(_entranceMaiev))
            {
                DCCathedral::FollowPoints(maiev, MaievEntrance, FORCED_MOVEMENT_RUN);
                maiev->DespawnOrUnsummon(22s, 24h);
            }

            for (ObjectGuid const& guid : _entranceGuards)
            {
                Creature* guard = instance->GetCreature(guid);
                if (!guard || !guard->IsAlive() || guard->IsInCombat())
                    continue;

                Position const landing = { guard->GetPositionX() - 14.0f, guard->GetPositionY(), 334.53f,
                    guard->GetOrientation() };
                guard->SetImmuneToPC(true);
                guard->SetHomePosition(landing);
                guard->GetMotionMaster()->MoveJump(landing, 14.0f, 8.0f);
            }

            scheduler.Schedule(3s, [this](TaskContext const& /*context*/)
            {
                for (ObjectGuid const& guid : _entranceGuards)
                {
                    Creature* guard = instance->GetCreature(guid);
                    if (!guard || !guard->IsAlive())
                        continue;

                    guard->SetImmuneToPC(false);
                    if (Player* player = guard->SelectNearestPlayer(60.0f))
                        if (!player->IsGameMaster() && guard->IsWithinLOSInMap(player))
                            guard->AI()->AttackStart(player);
                }
            });

            scheduler.Schedule(5s, [this](TaskContext const& /*context*/)
            {
                if (Creature* mephistroth = instance->GetCreature(_entranceMephistroth))
                    mephistroth->GetMotionMaster()->MoveJump(mephistroth->GetPositionX() - 14.0f,
                        mephistroth->GetPositionY(), 334.53f, 10.0f, 20.0f);
            });

            scheduler.Schedule(18s, [this](TaskContext const& /*context*/)
            {
                if (Creature* mephistroth = instance->GetCreature(_entranceMephistroth))
                {
                    mephistroth->CastSpell(mephistroth, SPELL_MEPHISTROTH_VANISH, false);
                    mephistroth->DespawnOrUnsummon(4s, 24h);
                }
            });
        }

        // Two Dreadwings drop on the last living soldiers of the southern hall.
        void SoldierScene()
        {
            for (ObjectGuid const& guid : _hunters)
            {
                Creature* hunter = instance->GetCreature(guid);
                if (!hunter || !hunter->IsAlive() || hunter->IsInCombat())
                    continue;

                if (!AnyPlayer([hunter](Player const* player) { return player->IsWithinDistInMap(hunter, 45.0f); }))
                    continue;

                Begin(Scene::Soldiers);

                Creature* prey = nullptr;
                for (ObjectGuid const& soldierGuid : _soldiers)
                    if (Creature* soldier = instance->GetCreature(soldierGuid))
                        if (soldier->IsAlive() && soldier->IsWithinDistInMap(hunter, 35.0f)
                            && (!prey || hunter->GetDistance(soldier) < hunter->GetDistance(prey)))
                            prey = soldier;

                if (!prey)
                    continue;

                std::erase(_soldiers, prey->GetGUID());
                hunter->SetHomePosition(prey->GetPosition());
                hunter->GetMotionMaster()->MoveJump(prey->GetPosition(), 15.0f, 10.0f);

                scheduler.Schedule(1500ms, [this, victim = prey->GetGUID()](TaskContext const& /*context*/)
                {
                    if (Creature* soldier = instance->GetCreature(victim))
                        if (soldier->IsAlive())
                            soldier->KillSelf();
                });
            }
        }

        // Maiev cuts down the scavengers around her and runs ahead up the stairs to the library.
        void LibraryScene()
        {
            Creature* maiev = instance->GetCreature(_libraryMaiev);
            if (!maiev)
                return;

            Begin(Scene::Library);
            DCPandaria::SayIfText(maiev, SAY_MAIEV_LIBRARY);

            for (uint32 entry : { NPC_HELBLAZE_IMP, NPC_WYRMTONGUE_SCAVENGER })
            {
                std::list<Creature*> victims;
                maiev->GetCreatureListWithEntryInGrid(victims, entry, 13.0f);
                for (Creature* victim : victims)
                    if (victim->IsAlive() && !victim->IsInCombat())
                        victim->KillSelf();
            }

            scheduler.Schedule(2s, [this](TaskContext const& /*context*/)
            {
                if (Creature* maiev = instance->GetCreature(_libraryMaiev))
                    DCCathedral::FollowPoints(maiev, MaievToLibrary, FORCED_MOVEMENT_RUN);
            });

            scheduler.Schedule(24s, [this](TaskContext const& /*context*/)
            {
                if (Creature* maiev = instance->GetCreature(_libraryMaiev))
                {
                    DCPandaria::SayIfText(maiev, SAY_MAIEV_LEAVES);
                    maiev->DespawnOrUnsummon(5s, 24h);
                }
            });
        }

        // Illidan and Maiev run ahead to the summit, where Khadgar's image waits for a while.
        void WayToSummitScene()
        {
            Begin(Scene::WayToSummit);

            for (ObjectGuid const& guid : { _summitIllidan, _summitMaiev })
                if (Creature* friendly = instance->GetCreature(guid))
                {
                    float const offset = guid == _summitIllidan ? 1.0f : -1.0f;
                    DCCathedral::FollowPoints(friendly, WayToSummit, FORCED_MOVEMENT_RUN, offset, offset);
                    friendly->DespawnOrUnsummon(40s, 24h);
                }

            scheduler.Schedule(22s, [this](TaskContext const& /*context*/)
            {
                if (Creature* khadgar = instance->SummonCreature(NPC_KHADGAR_IMAGE, KhadgarImage, nullptr, 29000))
                    khadgar->CastSpell(khadgar, SPELL_IMAGE_ARRIVES, true);
            });
        }

        void WatchSummit()
        {
            bool const somebody = AnyPlayer([](Player const* player)
            {
                return player->GetPositionZ() >= SummitFloor && player->IsWithinDist2d(&SummitCenter, SummitRadius);
            });

            if (!IsBossDone(DATA_DOMATRAX))
            {
                if (_domatraxCalled || !somebody)
                {
                    _secondsOnSummit = 0;
                    return;
                }

                if (++_secondsOnSummit >= (DCCathedral::HasHuman(instance) ? 60u : 10u))
                    StartDomatrax();

                return;
            }

            if (IsBossDone(DATA_MEPHISTROTH) || GetPersistentData(PERSISTENT_DREADWINGS) || !somebody)
                return;

            if (!_dreadwingsCalled)
            {
                _dreadwingsCalled = true;
                LandDreadwings();
                return;
            }

            bool const alive = std::any_of(_dreadwings.begin(), _dreadwings.end(), [this](ObjectGuid const& guid)
            {
                Creature const* dreadwing = instance->GetCreature(guid);
                return dreadwing && dreadwing->IsAlive();
            });

            if (!alive)
                MephistrothScene();
        }

        void StartDomatrax()
        {
            if (_domatraxCalled || IsBossDone(DATA_DOMATRAX) || GetBossState(DATA_DOMATRAX) == IN_PROGRESS)
                return;

            _domatraxCalled = true;
            DCCathedral::SendAction(GetCreature(DATA_AEGIS_OF_DOMATRAX), ACTION_AEGIS_TAKEN);
            DCCathedral::SendAction(GetCreature(DATA_DOMATRAX), ACTION_APPEAR);
        }

        void LandDreadwings()
        {
            std::size_t place = 0;
            for (ObjectGuid const& guid : _dreadwings)
            {
                Creature* dreadwing = instance->GetCreature(guid);
                if (!dreadwing || !dreadwing->IsAlive())
                    continue;

                Position const& landing = DreadwingLanding[place++ % std::size(DreadwingLanding)];
                dreadwing->SetVisible(true);
                dreadwing->SetHomePosition(landing);
                dreadwing->SetCanFly(false);
                dreadwing->SetDisableGravity(false);
                dreadwing->GetMotionMaster()->MoveLand(0, landing, 14.0f);
            }

            scheduler.Schedule(4s, [this](TaskContext const& /*context*/)
            {
                for (ObjectGuid const& guid : _dreadwings)
                    if (Creature* dreadwing = instance->GetCreature(guid))
                        if (dreadwing->IsAlive())
                            DCCathedral::Reveal(dreadwing);
            });
        }

        void MephistrothScene()
        {
            StorePersistentData(PERSISTENT_DREADWINGS, 1);

            if (Creature* illidan = instance->SummonCreature(NPC_ILLIDAN, IllidanBeforeMephistroth, nullptr, 14000))
            {
                DCCathedral::FollowPoints(illidan, IllidanToSummit, FORCED_MOVEMENT_RUN);
                scheduler.Schedule(9s, [this, guid = illidan->GetGUID()](TaskContext const& /*context*/)
                {
                    DCPandaria::SayIfText(instance->GetCreature(guid), SAY_ILLIDAN_SKIES);
                });
            }

            scheduler.Schedule(15s, [this](TaskContext const& /*context*/)
            {
                DCCathedral::SendAction(GetCreature(DATA_MEPHISTROTH), ACTION_APPEAR);
            });
        }

        void Finale()
        {
            if (Creature* aegis = GetCreature(DATA_AEGIS_OF_MEPHISTROTH))
                aegis->SetVisible(false);

            if (Creature* illidan = instance->SummonCreature(NPC_ILLIDAN, { -547.93f, 2532.18f, 533.94f, 5.01f }))
                illidan->CastSpell(illidan, SPELL_ILLIDAN_ARRIVES, true);

            if (Creature* maiev = instance->SummonCreature(NPC_MAIEV, { -579.73f, 2526.37f, 533.98f, 0.0f }))
                maiev->GetMotionMaster()->MovePoint(0, -553.83f, 2518.90f, 533.94f);

            if (Creature* aegwynn = instance->SummonCreature(NPC_AEGWYNN, { -546.11f, 2523.09f, 534.40f, 2.96f }))
                aegwynn->CastSpell(aegwynn, SPELL_IMAGE_ARRIVES, true);

            instance->SummonCreature(NPC_AEGIS_AFTERWARDS, { -541.89f, 2526.10f, 533.94f, 3.15f });
        }

        void SetIllidanOverhead(bool fighting)
        {
            std::size_t const chosen = _overhead.empty() ? 0 : urand(0, uint32(_overhead.size() - 1));
            for (std::size_t i = 0; i < _overhead.size(); ++i)
                if (Creature* illidan = instance->GetCreature(_overhead[i]))
                    illidan->SetVisible(fighting && i == chosen);
        }

        void CloseBookcases()
        {
            for (ObjectGuid const& guid : _bookcases)
                HandleGameObject(guid, false);
        }

        // "They smashed Thrashbite!? Run!!!"
        void EmptyLibrary()
        {
            for (ObjectGuid const& guid : _runaways)
                if (Creature* runaway = instance->GetCreature(guid))
                    if (runaway->IsAlive() && !runaway->IsInCombat())
                        runaway->SetReactState(REACT_PASSIVE);

            scheduler.Schedule(4s, [this](TaskContext const& /*context*/)
            {
                for (ObjectGuid const& guid : _runaways)
                {
                    Creature* runaway = instance->GetCreature(guid);
                    if (!runaway || !runaway->IsAlive() || runaway->GetEntry() != NPC_WYRMTONGUE_SCAVENGER)
                        continue;

                    DCPandaria::SayIfText(runaway, SAY_SCAVENGER_RUN);
                    break;
                }
            });

            scheduler.Schedule(6s, [this](TaskContext const& /*context*/)
            {
                for (ObjectGuid const& guid : _runaways)
                {
                    Creature* runaway = instance->GetCreature(guid);
                    if (!runaway || !runaway->IsAlive())
                        continue;

                    // Whoever a player caught in the meantime fights on.
                    if (runaway->IsInCombat())
                    {
                        runaway->SetReactState(REACT_AGGRESSIVE);
                        continue;
                    }

                    runaway->SetImmuneToAll(true);
                    DCCathedral::FollowPoints(runaway, LibraryFlight, FORCED_MOVEMENT_RUN, frand(-1.5f, 1.5f),
                        frand(-1.5f, 1.5f));
                    runaway->DespawnOrUnsummon(16s, 24h);
                }
            });
        }

        bool _begun[std::size_t(Scene::Count)] = { };
        bool _domatraxCalled = false;
        bool _dreadwingsCalled = false;
        uint32 _secondsOnSummit = 0;

        ObjectGuid _entranceMephistroth;
        ObjectGuid _entranceIllidan;
        ObjectGuid _entranceMaiev;
        ObjectGuid _libraryMaiev;
        ObjectGuid _summitIllidan;
        ObjectGuid _summitMaiev;
        GuidVector _entranceGuards;
        GuidVector _soldiers;
        GuidVector _hunters;
        GuidVector _runaways;
        GuidVector _dreadwings;
        GuidVector _overhead;
        GuidVector _bookcases;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_cathedral_of_eternal_night_InstanceMapScript(map);
    }
};

void AddSC_instance_cathedral_of_eternal_night_dc()
{
    new instance_cathedral_of_eternal_night();
}
