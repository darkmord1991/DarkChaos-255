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
 * Terrace of Endless Spring (map 996) instance script.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/TerraceOfEndlessSpring/instance_terrace_of_endless_spring.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   instance_terrace_of_endless_spring map 996
 *
 * What it does: four apparitions guard the Protectors; the Protectors' death calls Tsulong; Tsulong's victory frees ten
 * corrupted protectors; their death calls Lei Shi out of the water; her defeat opens the way to the Sha of Fear.
 *
 * DC deltas vs LoA:
 *   * No Raid Finder, Determination, Ritual of Purification or achievement data.
 *   * Creatures that wait for their part of the raid are in a phase of their own instead of invisible in the players'
 *     phase: nothing can be hit or woken before its time.
 *   * Every state is worked out from the boss states and two saved flags when an object appears, so a reload of the
 *     instance needs no delayed events. The deaths of the trash are counted by looking who is still alive.
 *   * Lei's Hope (heroic) is given again every 40 seconds as in LoA, but only until the Sha of Fear is dead.
 *   * A player who leaves (or logs in after a crash) loses every state of the raid that must not go along.
 */

#include "Creature.h"
#include "GameObject.h"
#include "InstanceMapScript.h"
#include "InstanceScript.h"
#include "Map.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "TaskScheduler.h"
#include "terrace_of_endless_spring_dc.h"
#include <array>

using namespace TerraceOfEndlessSpring;

namespace
{
ObjectData const creatureData[] =
{
    { NPC_PROTECTOR_KAOLAN,   DATA_KAOLAN             },
    { NPC_ANCIENT_REGAIL,     DATA_REGAIL             },
    { NPC_ANCIENT_ASANI,      DATA_ASANI              },
    { NPC_FEAR_CONTROLLER,    DATA_FEAR_CONTROLLER    },
    { NPC_TSULONG,            DATA_TSULONG            },
    { NPC_LEI_SHI,            DATA_LEI_SHI            },
    { NPC_LEI_SHI_REFLECTION, DATA_LEI_SHI_REFLECTION },
    { NPC_SHA_OF_FEAR,        DATA_SHA_OF_FEAR        },
    { NPC_PURE_LIGHT_TERRACE, DATA_PURE_LIGHT_TERRACE },
    { 0,                      0                       }
};

// One chest per difficulty; only the running one is spawned.
ObjectData const gameObjectData[] =
{
    { GO_PROTECTORS_VORTEX,  DATA_PROTECTORS_VORTEX },
    { GO_PROTECTORS_WALL,    DATA_PROTECTORS_WALL   },
    { GO_LEI_SHI_VORTEX,     DATA_LEI_SHI_VORTEX    },
    { GO_LEI_SHI_WALL,       DATA_LEI_SHI_WALL      },
    { GO_SHA_VORTEX,         DATA_SHA_VORTEX        },
    { GO_SHA_WALL,           DATA_SHA_WALL          },
    { GO_TSULONG_CHEST_10,   DATA_TSULONG_CHEST     },
    { GO_TSULONG_CHEST_25,   DATA_TSULONG_CHEST     },
    { GO_TSULONG_CHEST_10H,  DATA_TSULONG_CHEST     },
    { GO_TSULONG_CHEST_25H,  DATA_TSULONG_CHEST     },
    { GO_LEI_SHI_CHEST_10,   DATA_LEI_SHI_CHEST     },
    { GO_LEI_SHI_CHEST_25,   DATA_LEI_SHI_CHEST     },
    { GO_LEI_SHI_CHEST_10H,  DATA_LEI_SHI_CHEST     },
    { GO_LEI_SHI_CHEST_25H,  DATA_LEI_SHI_CHEST     },
    { 0,                     0                      }
};

// States of the fights nobody may carry out of the raid.
std::array<uint32, 23> const RaidStates =
{
    117519,     // Touch of Sha
    118091,     // Defiled Ground
    117353,     // Overwhelming Corruption
    117436,     // Lightning Prison
    118191,     // Corrupted Essence
    122768,     // Dread Shadows
    122858,     // Bathed in Light
    123011,     // Terrorize
    123716,     // The Light of Day
    123121,     // Spray
    123705,     // Scary Fog, the damage
    123712,     // Scary Fog, the stacks
    125652,     // Parasitic Clutch
    117866,     // Champion of the Light, phase 1
    117999,     // Wall of Light
    118977,     // Fearless
    119086,     // Penetrating Bolt
    119983,     // Dread Spray
    120268,     // Champion of the Light, phase 2
    120629,     // Huddle in Terror
    120669,     // Naked and Afraid
    129147,     // Ominous Cackle, the transport
    129368      // Lei's Hope
};

Seconds const ChestTime = 7 * 24h;

// The Dread Expanse lies deep below the rest of the raid.
float const DreadExpanseHeight = -150.0f;
}

class instance_terrace_of_endless_spring : public InstanceMapScript
{
public:
    instance_terrace_of_endless_spring() : InstanceMapScript(TESScriptName, MapTerraceOfEndlessSpring) { }

    struct instance_terrace_of_endless_spring_InstanceMapScript : public InstanceScript
    {
        instance_terrace_of_endless_spring_InstanceMapScript(Map* map) : InstanceScript(map)
        {
            SetHeaders(DataHeader);
            SetBossNumber(EncounterCount);
            SetPersistentDataCount(PERSIST_DATA_COUNT);
            LoadObjectData(creatureData, gameObjectData);

            scheduler.Schedule(40s, [this](TaskContext context)
            {
                GiveLeisHope();
                context.Repeat(40s);
            });

            // Whoever comes back to life in the Dread Expanse after a wipe finds no way out.
            scheduler.Schedule(5s, [this](TaskContext context)
            {
                BringBack();
                context.Repeat(5s);
            });
        }

        void OnPlayerEnter(Player* player) override
        {
            InstanceScript::OnPlayerEnter(player);

            // After a crash the states of the last fight are still in the character's save.
            RemoveRaidStates(player);
            // If the last guard died while the instance went down, the flag of his group was not saved.
            scheduler.Schedule(2s, [this](TaskContext const& /*context*/)
            {
                CheckGuards();
                GiveLeisHope();
                WakeProtectors();
            });
        }

        void OnPlayerLeave(Player* player) override
        {
            InstanceScript::OnPlayerLeave(player);

            RemoveRaidStates(player);
        }

        void OnCreatureCreate(Creature* creature) override
        {
            InstanceScript::OnCreatureCreate(creature);

            switch (creature->GetEntry())
            {
                case NPC_APPARITION_OF_FEAR:
                case NPC_APPARITION_OF_TERROR:
                    _apparitions.insert(creature->GetGUID());
                    break;
                case NPC_CORRUPTED_PROTECTOR:
                    _corrupted.insert(creature->GetGUID());
                    DCPandariaTES::SetShown(creature, IsBossDone(DATA_TSULONG));
                    break;
                case NPC_ANIMATED_PROTECTOR:
                    _animated.insert(creature->GetGUID());
                    DCPandariaTES::SetShown(creature, GetData(DATA_REFLECTION) == DONE && !IsBossDone(DATA_LEI_SHI));
                    break;
                case NPC_LEI_SHI_REFLECTION:
                    DCPandariaTES::SetShown(creature, GetData(DATA_REFLECTION) != DONE);
                    break;
                case NPC_LEI_SHI:
                    DCPandariaTES::SetShown(creature, GetData(DATA_REFLECTION) == DONE && !IsBossDone(DATA_LEI_SHI));
                    break;
                case NPC_TSULONG:
                    // He yields and flies away; the core keeps only dead bosses from coming back.
                    DCPandariaTES::SetShown(creature, !IsBossDone(DATA_TSULONG));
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
                case GO_PROTECTORS_VORTEX:
                case GO_PROTECTORS_WALL:
                    HandleGameObject(ObjectGuid::Empty, GetData(DATA_APPARITIONS) == DONE, go);
                    break;
                case GO_LEI_SHI_VORTEX:
                case GO_LEI_SHI_WALL:
                    HandleGameObject(ObjectGuid::Empty, GetData(DATA_REFLECTION) == DONE, go);
                    break;
                case GO_SHA_VORTEX:
                case GO_SHA_WALL:
                    HandleGameObject(ObjectGuid::Empty, IsBossDone(DATA_LEI_SHI), go);
                    break;
                default:
                    break;
            }
        }

        void OnUnitDeath(Unit* unit) override
        {
            InstanceScript::OnUnitDeath(unit);

            if (_apparitions.contains(unit->GetGUID()) || _corrupted.contains(unit->GetGUID()))
                CheckGuards();
        }

        bool SetBossState(uint32 type, EncounterState state) override
        {
            if (!InstanceScript::SetBossState(type, state))
                return false;

            if (state != DONE)
                return true;

            switch (type)
            {
                case DATA_PROTECTORS:
                    DCPandariaTES::SendAction(GetCreature(DATA_TSULONG), ACTION_TSULONG_ARRIVE);
                    break;
                case DATA_TSULONG:
                    DoRespawnGameObject(GetObjectGuid(DATA_TSULONG_CHEST), uint32(ChestTime.count()));
                    ShowAll(_corrupted, true);
                    break;
                case DATA_LEI_SHI:
                    DoRespawnGameObject(GetObjectGuid(DATA_LEI_SHI_CHEST), uint32(ChestTime.count()));
                    ShowAll(_animated, false);
                    HandleGameObject(DATA_SHA_VORTEX, true);
                    HandleGameObject(DATA_SHA_WALL, true);
                    GiveLeisHope();
                    break;
                case DATA_SHA_OF_FEAR:
                    DoRemoveAurasDueToSpellOnPlayers(SPELL_LEIS_HOPE);
                    break;
                default:
                    break;
            }

            return true;
        }

        bool CheckRequiredBosses(uint32 bossId, Player const* player) const override
        {
            if (_SkipCheckRequiredBosses(player))
                return true;

            return bossId == DATA_PROTECTORS || GetBossState(bossId - 1) == DONE;
        }

        uint32 GetData(uint32 type) const override
        {
            switch (type)
            {
                case DATA_APPARITIONS:
                    return GetPersistentData(PERSIST_APPARITIONS) ? DONE : NOT_STARTED;
                case DATA_REFLECTION:
                    return GetPersistentData(PERSIST_REFLECTION) ? DONE : NOT_STARTED;
                case DATA_TSULONG_LANDED:
                    return _tsulongLanded ? DONE : NOT_STARTED;
                default:
                    return 0;
            }
        }

        void SetData(uint32 type, uint32 data) override
        {
            if (type == DATA_TSULONG_LANDED)
            {
                _tsulongLanded = data == DONE;
                return;
            }

            // The reflection has told its story: Lei Shi stands in the water.
            if (type != DATA_REFLECTION || data != DONE || GetPersistentData(PERSIST_REFLECTION))
                return;

            StorePersistentData(PERSIST_REFLECTION, 1);
            ShowAll(_animated, true);
            HandleGameObject(DATA_LEI_SHI_VORTEX, true);
            HandleGameObject(DATA_LEI_SHI_WALL, true);
            if (Creature* reflection = GetCreature(DATA_LEI_SHI_REFLECTION))
                DCPandariaTES::SetShown(reflection, false);
            if (Creature* leiShi = GetCreature(DATA_LEI_SHI))
            {
                DCPandariaTES::SetShown(leiShi, true);
                DCPandariaTES::SendAction(leiShi, ACTION_LEI_SHI_APPEAR);
            }
        }

    private:
        static void RemoveRaidStates(Player* player)
        {
            for (uint32 spellId : RaidStates)
                DCPandariaTES::RemoveAuraFor(player, spellId);
        }

        void ShowAll(GuidSet const& creatures, bool shown)
        {
            for (ObjectGuid const& guid : creatures)
                if (Creature* creature = instance->GetCreature(guid))
                    DCPandariaTES::SetShown(creature, shown);
        }

        // True when the group is there and nobody of it lives. The corpses stay in the map as dead creatures.
        bool IsGroupDead(GuidSet const& creatures) const
        {
            return !creatures.empty() && std::ranges::none_of(creatures, [this](ObjectGuid const& guid)
            {
                Creature* creature = instance->GetCreature(guid);
                return creature && creature->IsAlive();
            });
        }

        // The server went down in mid-fight with one of them dead: he would be missing in the next attempt.
        void WakeProtectors()
        {
            EncounterState const state = GetBossState(DATA_PROTECTORS);
            if (state == IN_PROGRESS || state == DONE)
                return;

            for (uint32 type : { DATA_KAOLAN, DATA_REGAIL, DATA_ASANI })
                if (Creature* brother = GetCreature(type))
                    if (!brother->IsAlive())
                        brother->Respawn();
        }

        // Nobody alive stays in the Dread Expanse while nothing goes on there: a login, a soulstone after a wipe.
        // The dead Sha keeps his phase, so the raid has time for the loot; the light takes it home. Bots do not click
        // it: they follow some 20 seconds after the last player, and stay with one who lies there dead.
        void BringBack()
        {
            std::vector<Player*> below;
            bool isPlayerBelow = false;
            for (auto const& ref : instance->GetPlayers())
            {
                Player* player = ref.GetSource();
                if (!player || player->IsGameMaster() || player->GetPositionZ() >= DreadExpanseHeight)
                    continue;

                if (player->IsAlive())
                    below.push_back(player);
                if (!DCPandariaTES::IsBot(player) && !player->HasPlayerFlag(PLAYER_FLAGS_GHOST))
                    isPlayerBelow = true;
            }

            Creature* sha = GetCreature(DATA_SHA_OF_FEAR);
            if (sha && sha->IsAIEnabled && sha->AI()->GetData(DATA_PHASE) == 2)
            {
                bool const onlyBots = IsBossDone(DATA_SHA_OF_FEAR) && !isPlayerBelow;
                _botRounds = onlyBots ? _botRounds + 1 : 0;
                if (_botRounds < 4)
                    return;
            }

            for (Player* player : below)
                player->NearTeleportTo(TerraceArrival.GetPositionX(), TerraceArrival.GetPositionY(),
                    TerraceArrival.GetPositionZ(), TerraceArrival.GetOrientation());
        }

        void CheckGuards()
        {
            if (GetData(DATA_APPARITIONS) != DONE && IsGroupDead(_apparitions))
            {
                StorePersistentData(PERSIST_APPARITIONS, 1);
                HandleGameObject(DATA_PROTECTORS_VORTEX, true);
                HandleGameObject(DATA_PROTECTORS_WALL, true);
                for (uint32 type : { DATA_KAOLAN, DATA_REGAIL, DATA_ASANI })
                    DCPandariaTES::SendAction(GetCreature(type), ACTION_COUNCIL_FREE);
            }

            if (IsBossDone(DATA_TSULONG) && GetData(DATA_REFLECTION) != DONE && IsGroupDead(_corrupted))
                DCPandariaTES::SendAction(GetCreature(DATA_LEI_SHI_REFLECTION), ACTION_LEI_SHI_APPEAR);
        }

        // Heroic: Lei Shi's blessing on whoever fights the Sha of Fear, as long as the fight is on the terrace.
        void GiveLeisHope()
        {
            if (!instance->IsHeroic() || !IsBossDone(DATA_LEI_SHI) || IsBossDone(DATA_SHA_OF_FEAR))
                return;

            Creature* sha = GetCreature(DATA_SHA_OF_FEAR);
            if (!sha || !sha->IsAIEnabled || sha->AI()->GetData(DATA_PHASE) == 2)
                return;

            for (auto const& ref : instance->GetPlayers())
                if (Player* player = ref.GetSource())
                    if (player->IsAlive() && !player->HasAura(SPELL_LEIS_HOPE))
                        player->AddAura(SPELL_LEIS_HOPE, player);
        }

        bool _tsulongLanded = false;
        GuidSet _apparitions;
        GuidSet _corrupted;
        GuidSet _animated;
        uint32 _botRounds = 0;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_terrace_of_endless_spring_InstanceMapScript(map);
    }
};

void AddSC_instance_terrace_of_endless_spring_dc()
{
    new instance_terrace_of_endless_spring();
}
