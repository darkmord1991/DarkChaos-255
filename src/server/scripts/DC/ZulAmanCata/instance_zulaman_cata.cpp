/*
 * This file is part of the AzerothCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

// Zul'Aman 4.1 on map 826: doors, the timed run, the four hostages and what is saved.
// The frame follows our stock instance script of map 568 (AzerothCore / TrinityCore, GPL version 2 or later).

#include "GameObject.h"
#include "InstanceMapScript.h"
#include "Map.h"
#include "Player.h"
#include "SpellMgr.h"
#include "TemporarySummon.h"
#include "WorldSession.h"
#include "WorldStateDefines.h"
#include "WorldStatePackets.h"
#include "zulaman_cata.h"

namespace ZulAmanCata
{
namespace
{
constexpr uint32 RUN_MINUTES_START = 15;
constexpr uint32 RUN_MINUTES_BONUS = 5;     // for Nalorakk and for Akil'zon, each
constexpr uint32 GROUP_TIMED_RUN   = 1;
constexpr uint32 GROUP_SAVAGES     = 2;

// Spell 45217 of the Strange Gong
constexpr uint32 EVENT_ID_GONG = 15897;

// All that stands behind the Massive Gate and in front of the stairs
constexpr float GATE_AREA_MIN_Y = 1500.0f;

enum HexLordVoiceTexts
{
    VOICE_RUN_STARTED   = 0,
    VOICE_RUN_FAILED    = 2
};

ZaHostageInfo const hostages[] =
{
    {
        DATA_ZA_AKILZON, NPC_ZA_BAKKALZU, NPC_ZA_BAKKALZU_CORPSE, GO_ZA_BAKKALZU_CAGE, GO_ZA_BAKKALZU_SATCHEL,
        { 296.225f, 1468.35f, 81.5893f, 5.376f }, { 296.225f, 1468.35f, 81.5893f, 5.376f },
        { 298.718f, 1464.671f, 81.558f, 5.294f }, { 304.3f, 1465.6f, 81.586f, 0.86f }
    },
    {
        DATA_ZA_NALORAKK, NPC_ZA_HAZLEK, NPC_ZA_HAZLEK_CORPSE, GO_ZA_HAZLEK_CAGE, GO_ZA_HAZLEK_TRUNK,
        { -147.696f, 1333.27f, 48.2572f, 0.82f }, { -147.696f, 1333.27f, 48.2572f, 0.82f },
        { -145.281f, 1335.401f, 48.174f, 0.775f }, { -136.526f, 1334.041f, 48.174f, 5.589f }
    },
    {
        DATA_ZA_JANALAI, NPC_ZA_NORKANI, NPC_ZA_NORKANI_CORPSE, GO_ZA_NORKANI_CAGE, GO_ZA_NORKANI_PACKAGE,
        { -73.821f, 1164.74f, 5.288f, 4.59f }, { -74.9698f, 1158.32f, 5.439f, 4.512f },
        { -74.335f, 1158.07f, 5.463f, 4.555f }, { -81.507f, 1126.152f, 5.594f, 5.564f }
    },
    {
        DATA_ZA_HALAZZI, NPC_ZA_KASHA, NPC_ZA_KASHA_CORPSE, GO_ZA_KASHA_CAGE, GO_ZA_KASHA_BAG,
        { 383.715f, 1083.34f, 6.0f, 1.751f }, { 383.479f, 1088.06f, 5.974f, 1.635f },
        { 383.4f, 1088.2f, 5.974f, 1.635f }, { 422.4f, 1082.4f, 6.603f, 0.68f }
    }
};

DoorData const doorData[] =
{
    { GO_ZA_WIND_DOOR,              DATA_ZA_AKILZON,    DOOR_TYPE_ROOM      },
    { GO_ZA_LYNX_TEMPLE_ENTRANCE,   DATA_ZA_HALAZZI,    DOOR_TYPE_ROOM      },
    { GO_ZA_LYNX_TEMPLE_EXIT,       DATA_ZA_HALAZZI,    DOOR_TYPE_PASSAGE   },
    { GO_ZA_WOODEN_DOOR,            DATA_ZA_HEXLORD,    DOOR_TYPE_PASSAGE   },
    { GO_ZA_FIRE_DOOR,              DATA_ZA_DAAKARA,    DOOR_TYPE_ROOM      },
    { GO_ZA_TORCH_EAGLE,            DATA_ZA_AKILZON,    DOOR_TYPE_PASSAGE   },
    { GO_ZA_TORCH_BEAR,             DATA_ZA_NALORAKK,   DOOR_TYPE_PASSAGE   },
    { GO_ZA_TORCH_DRAGONHAWK,       DATA_ZA_JANALAI,    DOOR_TYPE_PASSAGE   },
    { GO_ZA_TORCH_LYNX,             DATA_ZA_HALAZZI,    DOOR_TYPE_PASSAGE   },
    { 0,                            0,                  DOOR_TYPE_ROOM      }
};

ObjectData const creatureData[] =
{
    { BOSS_ZA_AKILZON,              DATA_ZA_AKILZON             },
    { BOSS_ZA_NALORAKK,             DATA_ZA_NALORAKK            },
    { BOSS_ZA_JANALAI,              DATA_ZA_JANALAI             },
    { BOSS_ZA_HALAZZI,              DATA_ZA_HALAZZI             },
    { BOSS_ZA_HEXLORD,              DATA_ZA_HEXLORD             },
    { BOSS_ZA_DAAKARA,              DATA_ZA_DAAKARA             },
    { NPC_ZA_HEXLORD_VOICE,         DATA_ZA_HEXLORD_VOICE       },
    { NPC_ZA_LOOKOUT,               DATA_ZA_LOOKOUT             },
    { NPC_ZA_BEAR_SPIRIT,           DATA_ZA_SPIRIT_BEAR         },
    { NPC_ZA_LYNX_SPIRIT,           DATA_ZA_SPIRIT_LYNX         },
    { NPC_ZA_EAGLE_SPIRIT,          DATA_ZA_SPIRIT_EAGLE        },
    { NPC_ZA_DRAGONHAWK_SPIRIT,     DATA_ZA_SPIRIT_DRAGONHAWK   },
    { 0,                            0                           }
};

ObjectData const gameObjectData[] =
{
    { GO_ZA_STRANGE_GONG,           DATA_ZA_GONG                },
    { GO_ZA_MASSIVE_GATE,           DATA_ZA_MASSIVE_GATE        },
    { GO_ZA_HEXLORD_ENTRANCE,       DATA_ZA_HEXLORD_GATE        },
    { GO_ZA_WOODEN_DOOR,            DATA_ZA_WOODEN_DOOR         },
    { 0,                            0                           }
};

// The places are those of the stock map, so are the limits
BossBoundaryData const boundaries =
{
    { DATA_ZA_AKILZON,  new ZRangeBoundary(72.0f, 105.0f)                                },
    { DATA_ZA_NALORAKK, new ZRangeBoundary(38.0f, 68.0f)                                 },
    { DATA_ZA_JANALAI,  new ZRangeBoundary(16.0f, 46.0f)                                 },
    { DATA_ZA_HALAZZI,  new RectangleBoundary(304.0f, 432.0f, 1052.0f, 1156.0f)          },
    { DATA_ZA_HEXLORD,  new RectangleBoundary(80.50557f, 155.88986f, 914.0f, 1023.0f)    },
    { DATA_ZA_DAAKARA,  new ZRangeBoundary(41.0f, 73.0f)                                 }
};
}

ZaHostageInfo const* GetHostageInfo(uint32 entry)
{
    for (ZaHostageInfo const& info : hostages)
        if (info.entry == entry || info.chest == entry || info.cage == entry)
            return &info;

    return nullptr;
}

bool HasDifficultyAura(Unit const* unit, uint32 spellId)
{
    return unit->HasAura(sSpellMgr->GetSpellIdForDifficulty(spellId, unit));
}

void RemoveDifficultyAura(Unit* unit, uint32 spellId)
{
    unit->RemoveAurasDueToSpell(sSpellMgr->GetSpellIdForDifficulty(spellId, unit));
}

bool IsBotPlayer(Unit const* unit)
{
    Player const* player = unit->ToPlayer();
    return player && player->GetSession() && player->GetSession()->IsBot();
}

ZaGroupCheck CheckGroup(WorldObject const* center, float range)
{
    ZaGroupCheck result;
    center->GetMap()->DoForAllPlayers([&](Player* player)
    {
        if (player->IsGameMaster())
            return;

        if (!IsBotPlayer(player))
            ++result.humans;

        if (!player->IsAlive())
        {
            ++result.dead;
            return;
        }

        ++result.living;
        if (player->IsWithinDist(center, range, false))
            ++result.close;
    });
    return result;
}

bool ZaBossAI::StartEncounter(Unit* who)
{
    BossAI::_JustEngagedWith(who);
    if (instance->GetBossState(_encounterId) != IN_PROGRESS)
        return false;

    instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me, 1);
    return true;
}

void ZaBossAI::EnterEvadeMode(EvadeReason why)
{
    instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    BossAI::EnterEvadeMode(why);
    summons.DespawnAll();
}

void ZaBossAI::JustDied(Unit* killer)
{
    instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    BossAI::JustDied(killer);
    Talk(_deathText);
}

void ZaBossAI::KilledUnit(Unit* victim)
{
    if (victim->IsPlayer())
        Talk(_slayText);
}

Unit* ZaBossAI::SelectNonTank(float range)
{
    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, range, true, false))
        return target;

    return me->GetVictim();
}

Unit* ZaBossAI::SelectSurgeTarget()
{
    return SelectTarget(SelectTargetMethod::MaxDistance, 0, [this](Unit const* unit)
    {
        if (!unit->IsPlayer() || !unit->IsWithinDist(me, 80.0f))
            return false;

        // The mark of the heroic difficulty is another spell
        return !HasDifficultyAura(unit, SPELL_ZA_SURGE) || (IsHeroic() && !IsBotPlayer(unit));
    });
}

class instance_zulaman_za826 : public InstanceMapScript
{
public:
    instance_zulaman_za826() : InstanceMapScript(ZulAmanCataScriptName, MAP_ZA_CATA) { }

    struct instance_zulaman_za826_InstanceMapScript : public InstanceScript
    {
        instance_zulaman_za826_InstanceMapScript(Map* map) : InstanceScript(map) { }

        void Initialize() override
        {
            SetHeaders(DataHeader);
            SetBossNumber(ZA_ENCOUNTER_COUNT);
            SetPersistentDataCount(ZA_PERSISTENT_COUNT);
            LoadObjectData(creatureData, gameObjectData);
            LoadBossBoundaries(boundaries);
            LoadDoorData(doorData);
        }

        void FillInitialWorldStates(WorldPackets::WorldState::InitWorldStates& packet) override
        {
            bool const running = GetPersistentData(PERSIST_ZA_RUN) == ZA_RUN_RUNNING;
            packet.Worldstates.emplace_back(WORLD_STATE_ZUL_AMAN_SHOW_TIMER, running ? 1 : 0);
            packet.Worldstates.emplace_back(WORLD_STATE_ZUL_AMAN_TIME_TO_SACRIFICE,
                running ? GetPersistentData(PERSIST_ZA_MINUTES) : 0);
        }

        void OnPlayerEnter(Player* player) override
        {
            InstanceScript::OnPlayerEnter(player);

            if (_prepared)
                return;

            _prepared = true;
            for (uint8 slot = 0; slot < std::size(hostages); ++slot)
                SpawnHostage(slot);

            // A saved instance: the run goes on with the minutes that were left. If the map went away between the
            // gong and the start of the run, it starts now.
            if (GetPersistentData(PERSIST_ZA_RUN) == ZA_RUN_RUNNING)
                ScheduleRunMinute();
            else if (GetPersistentData(PERSIST_ZA_GATE) && GetPersistentData(PERSIST_ZA_RUN) == ZA_RUN_NONE)
                scheduler.Schedule(10s, GROUP_TIMED_RUN, [this](TaskContext /*context*/)
                {
                    StartRun();
                });
        }

        void OnCreatureCreate(Creature* creature) override
        {
            InstanceScript::OnCreatureCreate(creature);

            switch (creature->GetEntry())
            {
                case NPC_ZA_VOLJIN:
                    // He stands twice in this place: at the gate and in front of Daakara. Only the first one works.
                    if (creature->GetPositionY() > GATE_AREA_MIN_Y)
                        _voljinGUID = creature->GetGUID();
                    break;
                case NPC_ZA_TEMPEST:
                    // The other ones of his kind belong to the Hex Lord's trash
                    if (creature->GetPositionZ() >= 50.0f)
                        _tempestGUID = creature->GetGUID();
                    break;
                case NPC_ZA_GUARDIAN:
                case NPC_ZA_SAVAGE:
                    if (creature->GetPositionY() < GATE_AREA_MIN_Y)
                        break;
                    if (creature->GetEntry() == NPC_ZA_GUARDIAN)
                        _guardianGUIDs.insert(creature->GetGUID());
                    else
                        _savageGUIDs.insert(creature->GetGUID());
                    if (!GetPersistentData(PERSIST_ZA_GATE))
                        creature->SetImmuneToAll(true);
                    break;
                default:
                    break;
            }
        }

        void OnGameObjectCreate(GameObject* go) override
        {
            InstanceScript::OnGameObjectCreate(go);

            switch (go->GetEntry())
            {
                case GO_ZA_MASSIVE_GATE:
                    HandleGameObject(ObjectGuid::Empty, GetPersistentData(PERSIST_ZA_GATE) != 0, go);
                    break;
                case GO_ZA_STRANGE_GONG:
                    go->SetGameObjectFlag(GO_FLAG_NOT_SELECTABLE);
                    break;
                case GO_ZA_HEXLORD_ENTRANCE:
                    HandleGameObject(ObjectGuid::Empty, IsHexlordGateOpen(), go);
                    break;
                default:
                    if (ZaHostageInfo const* info = GetHostageInfo(go->GetEntry()))
                        SetUpHostageObject(*info, go);
                    break;
            }
        }

        ObjectGuid GetGuidData(uint32 type) const override
        {
            switch (type)
            {
                case DATA_ZA_VOLJIN:
                    return _voljinGUID;
                case DATA_ZA_TEMPEST:
                    return _tempestGUID;
                default:
                    return InstanceScript::GetGuidData(type);
            }
        }

        void SetData(uint32 type, uint32 data) override
        {
            switch (type)
            {
                case DATA_ZA_GATE:
                    if (data == DONE && !GetPersistentData(PERSIST_ZA_GATE))
                        OpenTheGate();
                    break;
                case DATA_ZA_MASSIVE_GATE:
                    HandleGameObject(uint32(DATA_ZA_MASSIVE_GATE), true);
                    break;
                case DATA_ZA_RUN:
                    if (data == IN_PROGRESS && GetPersistentData(PERSIST_ZA_RUN) == ZA_RUN_NONE)
                        StartRun();
                    break;
                case DATA_ZA_SAVAGES:
                    CallSavages();
                    break;
                case DATA_ZA_WAVE:
                    StorePersistentData(PERSIST_ZA_WAVE, data);
                    break;
                case DATA_ZA_GAUNTLET:
                    SetGauntlet(static_cast<EncounterState>(data));
                    break;
                case DATA_ZA_HOSTAGE_FREED:
                    FreeHostage(data);
                    break;
                default:
                    break;
            }
        }

        uint32 GetData(uint32 type) const override
        {
            switch (type)
            {
                case DATA_ZA_GATE:
                    return GetPersistentData(PERSIST_ZA_GATE) ? DONE : NOT_STARTED;
                case DATA_ZA_RUN:
                    return GetPersistentData(PERSIST_ZA_RUN);
                case DATA_ZA_WAVE:
                    return GetPersistentData(PERSIST_ZA_WAVE);
                case DATA_ZA_GAUNTLET:
                    return _gauntlet;
                default:
                    return 0;
            }
        }

        // The spell of the gong sends an event and nothing else
        void ProcessEvent(WorldObject* /*obj*/, uint32 eventId) override
        {
            if (eventId != EVENT_ID_GONG)
                return;

            if (Creature* voljin = instance->GetCreature(_voljinGUID))
                voljin->AI()->DoAction(ACTION_ZA_GONG_STRUCK);
        }

        bool SetBossState(uint32 type, EncounterState state) override
        {
            if (!InstanceScript::SetBossState(type, state))
                return false;

            if (state == DONE && type <= DATA_ZA_HALAZZI)
                HandleTempleBossDied(type);

            // Shut while the Hex Lord fights, open as soon as the four temples are done
            HandleGameObject(uint32(DATA_ZA_HEXLORD_GATE), IsHexlordGateOpen());
            return true;
        }

        bool CheckRequiredBosses(uint32 bossId, Player const* player = nullptr) const override
        {
            if (_SkipCheckRequiredBosses(player))
                return true;

            switch (bossId)
            {
                case DATA_ZA_HEXLORD:
                    return AllTemplesDone();
                case DATA_ZA_DAAKARA:
                    return IsBossDone(DATA_ZA_HEXLORD);
                default:
                    return true;
            }
        }

    private:
        [[nodiscard]] bool AllTemplesDone() const
        {
            return AllBossesDone({ DATA_ZA_AKILZON, DATA_ZA_NALORAKK, DATA_ZA_JANALAI, DATA_ZA_HALAZZI });
        }

        [[nodiscard]] bool IsHexlordGateOpen() const
        {
            return AllTemplesDone() && GetBossState(DATA_ZA_HEXLORD) != IN_PROGRESS;
        }

        // ----- gate -----
        void OpenTheGate()
        {
            StorePersistentData(PERSIST_ZA_GATE, 1);

            // As in the raid: whoever stands here is now bound to this instance. Not in normal: that has no reset time,
            // so the bind would never end.
            if (instance->IsRaidOrHeroicDungeon())
                if (InstanceMap* map = instance->ToInstanceMap())
                    map->PermBindAllPlayers();

            for (ObjectGuid const& guid : _guardianGUIDs)
                if (Creature* guardian = instance->GetCreature(guid))
                    guardian->AI()->DoAction(ACTION_ZA_GATE_OPENING);
        }

        // The savages wait below the stairs until somebody strikes a guardian, or until they get tired of it
        void CallSavages()
        {
            scheduler.CancelGroup(GROUP_SAVAGES);
            if (_savagesCalled)
                return;

            _savagesCalled = true;
            for (ObjectGuid const& guid : _savageGUIDs)
                if (Creature* savage = instance->GetCreature(guid))
                    if (savage->IsAlive() && !savage->IsInCombat())
                        savage->AI()->DoAction(ACTION_ZA_CHARGE);
        }

        // ----- timed run -----
        void StartRun()
        {
            StorePersistentData(PERSIST_ZA_MINUTES, RUN_MINUTES_START);
            StorePersistentData(PERSIST_ZA_RUN, ZA_RUN_RUNNING);
            SendRunState();
            ScheduleRunMinute();

            if (Creature* voice = GetCreature(DATA_ZA_HEXLORD_VOICE))
                voice->AI()->Talk(VOICE_RUN_STARTED);

            scheduler.Schedule(90s, GROUP_SAVAGES, [this](TaskContext /*context*/)
            {
                CallSavages();
            });
        }

        void ScheduleRunMinute()
        {
            scheduler.CancelGroup(GROUP_TIMED_RUN);
            scheduler.Schedule(1min, GROUP_TIMED_RUN, [this](TaskContext context)
            {
                if (GetPersistentData(PERSIST_ZA_RUN) != ZA_RUN_RUNNING)
                    return;

                uint32 const minutes = GetPersistentData(PERSIST_ZA_MINUTES);
                StorePersistentData(PERSIST_ZA_MINUTES, minutes > 1 ? minutes - 1 : 0);
                if (minutes <= 1)
                {
                    FailRun();
                    return;
                }

                SendRunState();
                context.Repeat();
            });
        }

        void SendRunState()
        {
            uint32 const minutes = GetPersistentData(PERSIST_ZA_MINUTES);
            DoUpdateWorldState(WORLD_STATE_ZUL_AMAN_SHOW_TIMER, 1);
            DoUpdateWorldState(WORLD_STATE_ZUL_AMAN_TIME_TO_SACRIFICE, minutes);

            // The line at the top of the screen needs a WorldStateUI row for this map; the words work without it
            if (minutes % 5 == 0 || minutes <= 3)
                DoSendNotifyToInstance("%u minute%s until the next sacrifice", minutes, minutes == 1 ? "" : "s");
        }

        void EndRun(ZaRunState result)
        {
            scheduler.CancelGroup(GROUP_TIMED_RUN);
            StorePersistentData(PERSIST_ZA_RUN, result);
            DoUpdateWorldState(WORLD_STATE_ZUL_AMAN_SHOW_TIMER, 0);
        }

        void FailRun()
        {
            EndRun(ZA_RUN_FAILED);
            if (Creature* voice = GetCreature(DATA_ZA_HEXLORD_VOICE))
                voice->AI()->Talk(VOICE_RUN_FAILED);

            for (uint8 slot = 0; slot < std::size(hostages); ++slot)
                if (GetHostageState(slot) == ZA_HOSTAGE_CAPTIVE)
                    KillHostage(slot);
        }

        void HandleTempleBossDied(uint32 bossId)
        {
            bool const running = GetPersistentData(PERSIST_ZA_RUN) == ZA_RUN_RUNNING;
            for (uint8 slot = 0; slot < std::size(hostages); ++slot)
            {
                if (hostages[slot].bossId != bossId || GetHostageState(slot) != ZA_HOSTAGE_CAPTIVE)
                    continue;

                if (running)
                    SaveHostage(slot);
                else
                    KillHostage(slot);
            }

            if (!running)
                return;

            if (AllTemplesDone())
            {
                EndRun(ZA_RUN_DONE);
                return;
            }

            if (bossId == DATA_ZA_AKILZON || bossId == DATA_ZA_NALORAKK)
            {
                StorePersistentData(PERSIST_ZA_MINUTES, GetPersistentData(PERSIST_ZA_MINUTES) + RUN_MINUTES_BONUS);
                SendRunState();
            }
        }

        // ----- hostages -----
        // One number for each: the state in the low four bits, above it the how manyth rescue it was (1 to 4)
        [[nodiscard]] uint32 GetHostageState(uint8 slot) const
        {
            return GetPersistentData(PERSIST_ZA_HOSTAGE + slot) & 0xF;
        }

        [[nodiscard]] uint32 GetHostageRank(uint8 slot) const
        {
            return GetPersistentData(PERSIST_ZA_HOSTAGE + slot) >> 4;
        }

        void SetHostageState(uint8 slot, ZaHostageState state, uint32 rank)
        {
            StorePersistentData(PERSIST_ZA_HOSTAGE + slot, uint32(state) | (rank << 4));
        }

        void SpawnHostage(uint8 slot)
        {
            ZaHostageInfo const& info = hostages[slot];
            uint32 const state = GetHostageState(slot);
            if (state == ZA_HOSTAGE_DEAD)
            {
                instance->SummonCreature(info.corpse, info.corpsePos);
                return;
            }

            Position const& pos = state == ZA_HOSTAGE_FREED ? info.atChest : info.spawn;
            Creature* hostage = instance->SummonCreature(info.entry, pos);
            if (!hostage)
                return;

            _hostageGUIDs[slot] = hostage->GetGUID();
            if (state == ZA_HOSTAGE_SAVED)
                hostage->AI()->DoAction(ACTION_ZA_HOSTAGE_SAVED);
            else if (state == ZA_HOSTAGE_FREED)
                hostage->AI()->DoAction(ACTION_ZA_HOSTAGE_FREE);
        }

        void SaveHostage(uint8 slot)
        {
            uint32 rank = 1;
            for (uint8 other = 0; other < std::size(hostages); ++other)
                if (GetHostageState(other) == ZA_HOSTAGE_SAVED || GetHostageState(other) == ZA_HOSTAGE_FREED)
                    ++rank;

            SetHostageState(slot, ZA_HOSTAGE_SAVED, rank);
            if (Creature* hostage = instance->GetCreature(_hostageGUIDs[slot]))
                hostage->AI()->DoAction(ACTION_ZA_HOSTAGE_SAVED);
        }

        void KillHostage(uint8 slot)
        {
            SetHostageState(slot, ZA_HOSTAGE_DEAD, 0);
            if (Creature* hostage = instance->GetCreature(_hostageGUIDs[slot]))
                hostage->DespawnOrUnsummon();

            if (_prepared)
                instance->SummonCreature(hostages[slot].corpse, hostages[slot].corpsePos);
        }

        // The hostage has reached the things: the chest may be opened from now on
        void FreeHostage(uint32 entry)
        {
            for (uint8 slot = 0; slot < std::size(hostages); ++slot)
            {
                if (hostages[slot].entry != entry || GetHostageState(slot) != ZA_HOSTAGE_SAVED)
                    continue;

                SetHostageState(slot, ZA_HOSTAGE_FREED, GetHostageRank(slot));
                if (GameObject* chest = instance->GetGameObject(_chestGUIDs[slot]))
                    SetUpHostageObject(hostages[slot], chest);
            }
        }

        void SetUpHostageObject(ZaHostageInfo const& info, GameObject* go)
        {
            uint8 slot = 0;
            while (slot < std::size(hostages) && hostages[slot].bossId != info.bossId)
                ++slot;

            if (slot == std::size(hostages))
                return;

            uint32 const state = GetHostageState(slot);
            if (go->GetEntry() == info.cage)
            {
                go->SetGameObjectFlag(GO_FLAG_NOT_SELECTABLE);
                go->SetGoState(state == ZA_HOSTAGE_FREED ? GO_STATE_ACTIVE : GO_STATE_READY);
                return;
            }

            _chestGUIDs[slot] = go->GetGUID();
            if (state != ZA_HOSTAGE_FREED)
            {
                go->SetGameObjectFlag(GO_FLAG_NOT_SELECTABLE);
                return;
            }

            // Loot rows of a chest can ask for the second, third or fourth rescue: loot modes 1, 2, 4 and 8.
            // The things have only one template for both difficulties, so heroic uses 16, 32, 64 and 128 instead.
            uint16 lootMode = 1;
            for (uint32 rank = 2; rank <= GetHostageRank(slot) && rank <= 4; ++rank)
                lootMode |= uint16(1 << (rank - 1));

            if (instance->IsHeroic())
                lootMode = uint16(lootMode << 4);

            go->SetLootMode(lootMode);
            go->RemoveGameObjectFlag(GO_FLAG_NOT_SELECTABLE);
            go->RemoveGameObjectFlag(GO_FLAG_LOCKED);
        }

        // ----- the way up to Akil'zon -----
        void SetGauntlet(EncounterState state)
        {
            if (_gauntlet == state || _gauntlet == DONE || IsBossDone(DATA_ZA_AKILZON))
                return;

            _gauntlet = state;
            if (state == DONE)
                return;

            int32 const action = state == IN_PROGRESS ? ACTION_ZA_GAUNTLET_START : ACTION_ZA_GAUNTLET_RESET;
            if (Creature* tempest = instance->GetCreature(_tempestGUID))
            {
                if (tempest->IsAlive())
                    tempest->AI()->DoAction(action);
                else
                    _gauntlet = DONE;
            }

            if (Creature* lookout = GetCreature(DATA_ZA_LOOKOUT))
                lookout->AI()->DoAction(action);
        }

        ObjectGuid _voljinGUID;
        ObjectGuid _tempestGUID;
        ObjectGuid _hostageGUIDs[4];
        ObjectGuid _chestGUIDs[4];
        GuidSet _guardianGUIDs;
        GuidSet _savageGUIDs;
        EncounterState _gauntlet = NOT_STARTED;
        bool _prepared = false;
        bool _savagesCalled = false;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_zulaman_za826_InstanceMapScript(map);
    }
};
}

void AddSC_instance_zulaman_za826()
{
    new ZulAmanCata::instance_zulaman_za826();
}
