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
 * Temple of the Jade Serpent (map 960) instance script.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/TempleOfTheJadeSerpent/instance_temple_of_the_jade_serpent.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   instance_temple_of_jade_serpent        map 960
 *
 * DC deltas vs LoA:
 *   * Doors come from the door table, so they follow the boss states after a reload as well. LoA closed the
 *     Scrollkeeper's Sanctum door (213545) during Wise Mari; the Fountain of Everseeing door (213547) is Mari's room
 *     door here. Both wing exits (213549, 213550) and the courtyard door (213544) open when Mari and the Lorewalker
 *     are both done (LoA opened 213549 on the Lorewalker alone); the courtyard door closes during Liu, the Sha's door
 *     opens after Liu and closes during the Sha.
 *   * The twin-door state is no longer saved (the door table derives it); "Liu was summoned" is persistent data.
 *   * Liu appears when the last DB-spawned Minion of Doubt or Lesser Sha of the courtyard dies (LoA counted 17
 *     deaths). The DB spawn of Liu is removed by 08_cpp_port_bindings.sql, not hidden here.
 *   * Lorewalker event: the encounter is IN_PROGRESS while it runs, so the wipe check can reset it. The Corrupted
 *     Scroll comes back through Respawn(true), or through the map's forced respawn once its corpse is gone. Zao,
 *     Strife and Peril are map summons (LoA summoned them from the dead scroll).
 *   * The decor drained into the scroll jumps there with MoveJump: 111431 needs a live unit target.
 *   * Juggler (114745, 114718) is not cast: a NEARBY_ENTRY periodic trigger without conditions.
 *   * The five Haunting Shas that possess Zao are summoned again (LoA respawned dead TempSummons, which AC unsummons
 *     on death); they fly into Zao instead of attacking him, since Zao is not selectable until he turns.
 *   * Lorewalkers' Alacrity and Blessing of the Waterspeaker are added per player: their effects are SRC_AREA_ENTRY
 *     without conditions, a cast would also hit the creatures around.
 *   * The Mari room stalkers are immune to damage: hydrolance pulses are DEST_AREA_ENTRY without conditions.
 *   * Sha of Doubt done: the Seeds of Doubt (213183) despawn, also after a reload. LoA's 221413 flag is not ported.
 *   * No challenge mode, scenario or world-state code.
 */

#include "Creature.h"
#include "CreatureAI.h"
#include "GameObject.h"
#include "InstanceMapScript.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "TemporarySummon.h"
#include "temple_of_the_jade_serpent.h"
#include <cmath>
#include <list>
#include <set>
#include <vector>

namespace TempleOfTheJadeSerpent
{
DoorData const doorData[] =
{
    { GO_DOOR_TO_FOUNTAIN,           DATA_WISE_MARI,      DOOR_TYPE_ROOM    },
    { GO_FOUNTAIN_EXIT,              DATA_WISE_MARI,      DOOR_TYPE_PASSAGE },
    { GO_FOUNTAIN_EXIT,              DATA_LOREWALKER,     DOOR_TYPE_PASSAGE },
    { GO_SCROLLKEEPERS_SANCTUM_EXIT, DATA_WISE_MARI,      DOOR_TYPE_PASSAGE },
    { GO_SCROLLKEEPERS_SANCTUM_EXIT, DATA_LOREWALKER,     DOOR_TYPE_PASSAGE },
    { GO_DOOR_TO_COURTYARD,          DATA_WISE_MARI,      DOOR_TYPE_PASSAGE },
    { GO_DOOR_TO_COURTYARD,          DATA_LOREWALKER,     DOOR_TYPE_PASSAGE },
    { GO_DOOR_TO_COURTYARD,          DATA_LIU_FLAMEHEART, DOOR_TYPE_ROOM    },
    { GO_DOOR_TO_SHA_OF_DOUBT,       DATA_LIU_FLAMEHEART, DOOR_TYPE_PASSAGE },
    { GO_DOOR_TO_SHA_OF_DOUBT,       DATA_SHA_OF_DOUBT,   DOOR_TYPE_ROOM    },
    { 0,                             0,                   DOOR_TYPE_ROOM    } // END
};

ObjectData const creatureData[] =
{
    { NPC_WISE_MARI,            DATA_WISE_MARI        },
    { NPC_LOREWALKER_STONESTEP, DATA_LOREWALKER       },
    { NPC_LIU_FLAMEHEART,       DATA_LIU_FLAMEHEART   },
    { NPC_SHA_OF_DOUBT,         DATA_SHA_OF_DOUBT     },
    { NPC_ZAO_SUNSEEKER,        DATA_ZAO              },
    { NPC_STRIFE,               DATA_STRIFE           },
    { NPC_PERIL,                DATA_PERIL            },
    { NPC_CORRUPTED_SCROLL,     DATA_CORRUPTED_SCROLL },
    { NPC_WISE_STALKER,         DATA_WISE_STALKER     },
    { 0,                        0                     } // END
};

uint32 const InvisibleTriggerDisplayId = 11686;
uint8 const HauntingShaCount = 5;

class instance_temple_of_jade_serpent : public InstanceMapScript
{
public:
    instance_temple_of_jade_serpent() : InstanceMapScript(TJSScriptName, MapTempleOfTheJadeSerpent) { }

    struct instance_temple_of_jade_serpent_InstanceMapScript : public InstanceScript
    {
        instance_temple_of_jade_serpent_InstanceMapScript(Map* map) : InstanceScript(map)
        {
            SetHeaders(DataHeader);
            SetBossNumber(EncounterCount);
            SetPersistentDataCount(PERSIST_DATA_COUNT);
            LoadDoorData(doorData);
            LoadObjectData(creatureData, nullptr);
        }

        void OnCreatureCreate(Creature* creature) override
        {
            InstanceScript::OnCreatureCreate(creature);

            switch (creature->GetEntry())
            {
                case NPC_SPLASH_STALKER:
                case NPC_FOUNTAIN_STALKER:
                    creature->ApplySpellImmune(0, IMMUNITY_DAMAGE, SPELL_SCHOOL_MASK_ALL, true);
                    break;
                case NPC_WISE_STALKER:
                    creature->ApplySpellImmune(0, IMMUNITY_DAMAGE, SPELL_SCHOOL_MASK_ALL, true);
                    // DC: the template addon keeps Corrupted Waters on the stalker; the water is clean after Mari.
                    if (GetBossState(DATA_WISE_MARI) == DONE)
                        creature->RemoveAurasDueToSpell(SPELL_CORRUPTED_WATERS);
                    break;
                case NPC_LOREWALKER_STONESTEP:
                    creature->CastSpell(creature, SPELL_ROOT_SELF, true);
                    break;
                case NPC_CORRUPTED_SCROLL:
                    if (creature->GetSpawnId())
                        _scrollSpawnId = creature->GetSpawnId();
                    break;
                case NPC_OSONG:
                    CastIfAlive(creature, SPELL_SHA_CORRUPTION);
                    break;
                case NPC_WISE_DRAGON:
                case NPC_WELL:
                case NPC_STRIFE_PAINTING:
                case NPC_HEROINE:
                case NPC_MOON:
                case NPC_GOLDEN_BEETLE:
                case NPC_CRYBABY_HOZEN:
                case NPC_NODDING_TIGER:
                    CastIfAlive(creature, SPELL_SHA_CORRUPTION);
                    _corruptedGUIDs.push_back(creature->GetGUID());
                    break;
                case NPC_HAUNTING_SHA_LIBRARY:
                    CastIfAlive(creature, SPELL_SHA_CORRUPTION);
                    CastIfAlive(creature, SPELL_HAUNTING_GAZE_HOVER);
                    _corruptedGUIDs.push_back(creature->GetGUID());
                    break;
                case NPC_SONGBIRD_QUEEN:
                    CastIfAlive(creature, SPELL_SHA_CORRUPTION);
                    CastIfAlive(creature, SPELL_SINGING_SONGBIRD);
                    _corruptedGUIDs.push_back(creature->GetGUID());
                    break;
                case NPC_TALKING_FISH:
                    CastIfAlive(creature, SPELL_SHA_CORRUPTION);
                    CastIfAlive(creature, SPELL_WATER_BUBBLE_FISH);
                    _corruptedGUIDs.push_back(creature->GetGUID());
                    break;
                case NPC_JIANG:
                case NPC_XIANG:
                    // DC: Juggler (114745, 114718) left out, see the file header.
                    CastIfAlive(creature, SPELL_SHA_CORRUPTION_2);
                    _corruptedGUIDs.push_back(creature->GetGUID());
                    break;
                case NPC_SUN:
                    _sunGUIDs.push_back(creature->GetGUID());
                    _lorewalkerEventGUIDs.push_back(creature->GetGUID());
                    break;
                case NPC_SUN_TRIGGER:
                    creature->SetFaction(14);
                    creature->SetDisplayId(InvisibleTriggerDisplayId);
                    creature->SetReactState(REACT_PASSIVE);
                    _sunTriggerGUIDs.push_back(creature->GetGUID());
                    _lorewalkerEventGUIDs.push_back(creature->GetGUID());
                    break;
                case NPC_HAUNTING_SHA:
                case NPC_ZAO_SUNSEEKER:
                case NPC_STRIFE:
                case NPC_PERIL:
                    if (creature->IsSummon())
                        _lorewalkerEventGUIDs.push_back(creature->GetGUID());
                    break;
                case NPC_JADE_FIRE:
                    creature->SetFaction(14);
                    creature->SetDisplayId(InvisibleTriggerDisplayId);
                    creature->SetReactState(REACT_PASSIVE);
                    creature->CastSpell(creature, SPELL_JADE_FIRE_PERIODIC, true);
                    creature->DespawnOrUnsummon(5s);
                    break;
                case NPC_LIU_FLAMEHEART:
                    if (creature->IsSummon())
                        _liuGUID = creature->GetGUID();
                    break;
                case NPC_MINION_OF_DOUBT:
                case NPC_LESSER_SHA:
                    if (!creature->IsSummon() && creature->IsAlive())
                        _courtyardTrashGUIDs.insert(creature->GetGUID());
                    break;
                default:
                    break;
            }
        }

        void OnGameObjectCreate(GameObject* go) override
        {
            InstanceScript::OnGameObjectCreate(go);

            if (go->GetEntry() == GO_SEED_OF_DOUBT && GetBossState(DATA_SHA_OF_DOUBT) == DONE)
                go->DespawnOrUnsummon(1s, Seconds(WEEK));
        }

        void OnUnitDeath(Unit* unit) override
        {
            Creature* creature = unit->ToCreature();
            if (!creature)
                return;

            switch (creature->GetEntry())
            {
                case NPC_SUN:
                    // The dead sun releases a Haunting Sha (111768 may be cast while dead).
                    if (GetBossState(DATA_LOREWALKER) == IN_PROGRESS)
                        creature->CastSpell(creature, SPELL_EXTRACT_SHA, true);
                    break;
                case NPC_CORRUPTED_SCROLL:
                    StartLorewalkerEvent(creature);
                    break;
                case NPC_MINION_OF_DOUBT:
                case NPC_LESSER_SHA:
                    OnCourtyardTrashDied(creature);
                    break;
                default:
                    break;
            }
        }

        bool SetBossState(uint32 type, EncounterState state) override
        {
            if (!InstanceScript::SetBossState(type, state))
                return false;

            if (state != DONE)
                return true;

            switch (type)
            {
                case DATA_WISE_MARI:
                    if (Creature* stalker = GetCreature(DATA_WISE_STALKER))
                        if (stalker->IsAIEnabled)
                            stalker->AI()->DoAction(ACTION_STALKER_STOP);
                    break;
                case DATA_LIU_FLAMEHEART:
                    OnLiuDefeated();
                    break;
                case DATA_SHA_OF_DOUBT:
                    if (Creature* sha = GetCreature(DATA_SHA_OF_DOUBT))
                    {
                        std::list<GameObject*> seeds;
                        sha->GetGameObjectListWithEntryInGrid(seeds, GO_SEED_OF_DOUBT, 100.0f);
                        for (GameObject* seed : seeds)
                            seed->DespawnOrUnsummon(1s, Seconds(WEEK));
                    }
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
                case DATA_SUN_EVENT:
                    if (data == DONE)
                        ActivateSuns();
                    break;
                case DATA_HAUNTING_SHA_DIED:
                    if (GetBossState(DATA_LOREWALKER) == IN_PROGRESS && ++_hauntingShaDeaths == HauntingShaCount)
                        CorruptZao();
                    break;
                case DATA_ZAO_DIED:
                    if (GetBossState(DATA_LOREWALKER) == IN_PROGRESS)
                        CompleteLorewalkerEvent();
                    break;
                case DATA_TRIAL_DIED:
                    if (GetBossState(DATA_LOREWALKER) == IN_PROGRESS && ++_trialDeaths == 2)
                        CompleteLorewalkerEvent();
                    break;
                case DATA_LOREWALKER_WIPE:
                    ResetLorewalkerEvent();
                    break;
                case DATA_LIU_RESTORE:
                    RestoreLiu();
                    break;
                default:
                    break;
            }
        }

        uint32 GetData(uint32 type) const override
        {
            if (type == DATA_LIU_SUMMONED)
                return GetPersistentData(PERSIST_LIU_SUMMONED);

            return 0;
        }

    private:
        static void CastIfAlive(Creature* creature, uint32 spellId)
        {
            if (creature->IsAlive())
                creature->CastSpell(creature, spellId, true);
        }

        // Lorewalker Stonestep: the scroll died, the story picks the suns or the trial of Strife and Peril.
        void StartLorewalkerEvent(Creature* scroll)
        {
            EncounterState const state = GetBossState(DATA_LOREWALKER);
            if (state == DONE || state == IN_PROGRESS)
                return;

            SetBossState(DATA_LOREWALKER, IN_PROGRESS);
            _hauntingShaDeaths = 0;
            _trialDeaths = 0;

            bool const suns = urand(0, 1) == 0;
            if (Creature* lorewalker = GetCreature(DATA_LOREWALKER))
                if (lorewalker->IsAIEnabled)
                    lorewalker->AI()->DoAction(suns ? ACTION_LOREWALKER_SUNS : ACTION_LOREWALKER_TRIAL);

            // The story creatures around the library are drawn into the scroll.
            for (ObjectGuid const& guid : _corruptedGUIDs)
            {
                Creature* creature = instance->GetCreature(guid);
                if (!creature || !creature->IsAlive())
                    continue;

                creature->AddAura(SPELL_DRAW_SHA, creature);
                creature->GetMotionMaster()->MoveJump(*scroll, 20.0f, 10.0f);
                creature->DespawnOrUnsummon(2s);
            }
            _corruptedGUIDs.clear();

            if (suns)
            {
                for (Position const& pos : SunsSummonPosition)
                    instance->SummonCreature(NPC_SUN, pos);

                for (Position const& pos : SunTriggerSummonPosition)
                    instance->SummonCreature(NPC_SUN_TRIGGER, pos);

                instance->SummonCreature(NPC_ZAO_SUNSEEKER, ZaoSpawnPosition);
            }
            else
            {
                if (TempSummon* peril = instance->SummonCreature(NPC_PERIL, TrialSpawnPosition59726))
                    peril->SetReactState(REACT_PASSIVE);

                if (TempSummon* strife = instance->SummonCreature(NPC_STRIFE, TrialSpawnPosition59051))
                    strife->SetReactState(REACT_PASSIVE);
            }
        }

        void ActivateSuns()
        {
            for (ObjectGuid const& guid : _sunGUIDs)
            {
                Creature* sun = instance->GetCreature(guid);
                if (!sun || !sun->IsAlive())
                    continue;

                SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, sun);
                if (sun->IsAIEnabled)
                    sun->AI()->DoAction(ACTION_SUN_ACTIVATE);
            }

            for (ObjectGuid const& guid : _sunTriggerGUIDs)
                if (Creature* trigger = instance->GetCreature(guid))
                    trigger->CastSpell(trigger, SPELL_SUNFIRE_EXPLOSION, true);
        }

        void CorruptZao()
        {
            for (ObjectGuid const& guid : _sunGUIDs)
                if (Creature* sun = instance->GetCreature(guid))
                    SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, sun);

            Creature* zao = GetCreature(DATA_ZAO);
            if (!zao || !zao->IsAlive())
                return;

            if (zao->IsAIEnabled)
                zao->AI()->DoAction(ACTION_ZAO_COMBAT);

            for (Position const& pos : SunTriggerSummonPosition)
                if (TempSummon* sha = instance->SummonCreature(NPC_HAUNTING_SHA, pos))
                    if (sha->IsAIEnabled)
                        sha->AI()->DoAction(ACTION_HAUNT_ZAO);
        }

        void CompleteLorewalkerEvent()
        {
            SetBossState(DATA_LOREWALKER, DONE);

            if (Creature* lorewalker = GetCreature(DATA_LOREWALKER))
                if (lorewalker->IsAIEnabled)
                    lorewalker->AI()->DoAction(ACTION_LOREWALKER_DONE);

            // Leftovers go; the corpses of Zao and Strife keep their loot.
            for (ObjectGuid const& guid : _lorewalkerEventGUIDs)
                if (Creature* creature = instance->GetCreature(guid))
                    if (creature->IsAlive())
                        creature->DespawnOrUnsummon(1500ms);

            instance->DoForAllPlayers([](Player* player)
            {
                if (player->IsAlive() && !player->IsGameMaster())
                    player->AddAura(SPELL_LOREWALKERS_ALACRITY, player);
            });
        }

        void ResetLorewalkerEvent()
        {
            if (GetBossState(DATA_LOREWALKER) != IN_PROGRESS)
                return;

            SetBossState(DATA_LOREWALKER, FAIL);

            for (ObjectGuid const& guid : _lorewalkerEventGUIDs)
                if (Creature* creature = instance->GetCreature(guid))
                    creature->DespawnOrUnsummon();

            _lorewalkerEventGUIDs.clear();
            _sunGUIDs.clear();
            _sunTriggerGUIDs.clear();
            _hauntingShaDeaths = 0;
            _trialDeaths = 0;

            // The Lorewalker walks home and resets the encounter to NOT_STARTED.
            if (Creature* lorewalker = GetCreature(DATA_LOREWALKER))
                if (lorewalker->IsAIEnabled)
                    lorewalker->AI()->DoAction(ACTION_LOREWALKER_RESET);

            if (Creature* scroll = GetCreature(DATA_CORRUPTED_SCROLL))
            {
                if (!scroll->IsAlive())
                    scroll->Respawn(true);
            }
            else if (_scrollSpawnId)
                instance->ForceCreatureRespawn(_scrollSpawnId);
        }

        // Liu Flameheart: the courtyard trash is dead.
        void OnCourtyardTrashDied(Creature* creature)
        {
            if (creature->IsSummon() || GetPersistentData(PERSIST_LIU_SUMMONED))
                return;

            if (!_courtyardTrashGUIDs.erase(creature->GetGUID()) || !_courtyardTrashGUIDs.empty())
                return;

            StorePersistentData(PERSIST_LIU_SUMMONED, 1);
            SummonLiu();
        }

        void SummonLiu()
        {
            if (TempSummon* liu = instance->SummonCreature(NPC_LIU_FLAMEHEART, LiuSpawnPosition))
                _liuGUID = liu->GetGUID();
        }

        void RestoreLiu()
        {
            if (!GetPersistentData(PERSIST_LIU_SUMMONED) || GetBossState(DATA_LIU_FLAMEHEART) == DONE)
                return;

            if (instance->GetCreature(_liuGUID))
                return;

            SummonLiu();
        }

        void OnLiuDefeated()
        {
            // Three Minions of Doubt step out of the Sha's hall, and the Sha can be fought.
            for (Position const& pos : ShaSummonPosition)
            {
                TempSummon* minion = instance->SummonCreature(NPC_MINION_OF_DOUBT, pos);
                if (!minion)
                    continue;

                float x = pos.GetPositionX() + 18.0f * std::cos(pos.GetOrientation());
                float y = pos.GetPositionY() + 18.0f * std::sin(pos.GetOrientation());
                minion->GetMotionMaster()->MovePoint(0, x, y, pos.GetPositionZ());
            }

            if (Creature* sha = GetCreature(DATA_SHA_OF_DOUBT))
                sha->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
        }

        std::vector<ObjectGuid> _corruptedGUIDs;
        std::vector<ObjectGuid> _sunGUIDs;
        std::vector<ObjectGuid> _sunTriggerGUIDs;
        std::vector<ObjectGuid> _lorewalkerEventGUIDs;
        std::set<ObjectGuid> _courtyardTrashGUIDs;
        ObjectGuid _liuGUID;
        ObjectGuid::LowType _scrollSpawnId = 0;
        uint8 _hauntingShaDeaths = 0;
        uint8 _trialDeaths = 0;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_temple_of_jade_serpent_InstanceMapScript(map);
    }
};
}

void AddSC_instance_temple_of_the_jade_serpent()
{
    using namespace TempleOfTheJadeSerpent;
    new instance_temple_of_jade_serpent();
}
