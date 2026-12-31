/*
 * This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

// DarkChaos downport of The Stonecore (map 725) instance script, from CataTC 4.3.4.
// AC deltas vs the source:
//   * raw NPC-flag field writes         -> typed SetNpcFlag(...)
//   * creature->SearchFormation()      -> dropped: AC resolves the formation in
//                                         Creature::AddToWorld() before OnCreatureCreate()
//   * SetMeleeAnimKitId(ANIM_READY2H)  -> SetEmoteState(EMOTE_STATE_READY2H) (no AnimKits in 3.3.5)
//   * save data writes the event index as a number (TC streamed the raw uint8 char)

#include "Creature.h"
#include "CreatureGroups.h"
#include "EventMap.h"
#include "GameObject.h"
#include "InstanceMapScript.h"
#include "InstanceScript.h"
#include "Map.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "PlayerMovementMgr.h"
#include "ScriptMgr.h"
#include "stonecore.h"

namespace Stonecore
{
/* Stonecore encounters:
0 - Corborus
1 - Slabhide
2 - Ozruk
3 - High Priestess Azil
*/

ObjectData const creatureData[] =
{
    { NPC_MILLHOUSE_MANASTORM,      DATA_MILLHOUSE_MANASTORM    },
    { BOSS_CORBORUS,                DATA_CORBORUS               },
    { BOSS_SLABHIDE,                DATA_SLABHIDE               },
    { BOSS_OZRUK,                   DATA_OZRUK                  },
    { BOSS_HIGH_PRIESTESS_AZIL,     DATA_HIGH_PRIESTESS_AZIL    },
    { NPC_STONECORE_TELEPORTER_1,   DATA_STONECORE_TELEPORTER_1 },
    { NPC_STONECORE_TELEPORTER_2,   DATA_STONECORE_TELEPORTER_2 },
    { 0,                            0                           } // END
};

enum InstanceSpells
{
    SPELL_TELEPORTER_ACTIVE_VISUAL = 95298
};

class instance_stonecore : public InstanceMapScript
{
public:
    instance_stonecore() : InstanceMapScript(SCScriptName, MapStonecore) { }

    struct instance_stonecore_InstanceMapScript : public InstanceScript
    {
        instance_stonecore_InstanceMapScript(Map* map) : InstanceScript(map)
        {
            SetHeaders(DataHeader);
            SetBossNumber(EncounterCount);
            LoadObjectData(creatureData, nullptr);
            _initialSetupDone = false;
            _eventIndex = EVENT_INDEX_NONE;
            _events.ScheduleEvent(EVENT_CHECK_INTRO_TRIGGERS, 1s);
        }

        void OnPlayerEnter(Player* /*player*/) override
        {
            if (_initialSetupDone)
                return;

            if (_eventIndex >= EVENT_INDEX_CORBORUS_INTRO && GetBossState(DATA_CORBORUS) != DONE)
                instance->SummonCreature(BOSS_CORBORUS, CorborusRespawnPos);
            else if (GetBossState(DATA_CORBORUS) != DONE)
                instance->SummonCreature(BOSS_CORBORUS, CorborusSpawnPos);

            if (_eventIndex == EVENT_INDEX_SLABHIDE_INTRO && GetBossState(DATA_SLABHIDE) != DONE)
                instance->SummonCreature(BOSS_SLABHIDE, SlabhideRespawnPos);
            else if (GetBossState(DATA_SLABHIDE) != DONE)
                instance->SummonCreature(BOSS_SLABHIDE, SlabhideSpawnPos);

            _initialSetupDone = true;
        }

        void OnGameObjectCreate(GameObject* go) override
        {
            switch (go->GetEntry())
            {
                case GAMEOBJECT_CORBORUS_ROCKDOOR:
                    _corborusRockDoorGUID = go->GetGUID();
                    if (_eventIndex >= EVENT_INDEX_CORBORUS_INTRO)
                        go->SetGoState(GO_STATE_ACTIVE);
                    break;
                case GAMEOBJECT_SLABHIDE_ROCK_WALL:
                    _slabhideRockWallGUIDs.push_back(go->GetGUID());
                    break;
                default:
                    break;
            }

            InstanceScript::OnGameObjectCreate(go);
        }

        uint32 GetData(uint32 type) const override
        {
            switch (type)
            {
                case DATA_EVENT_PROGRESS:
                    return _eventIndex;
                default:
                    break;
            }

            return 0;
        }

        void OnCreatureCreate(Creature* creature) override
        {
            switch (creature->GetEntry())
            {
                case NPC_STONECORE_TELEPORTER_1:
                case NPC_STONECORE_TELEPORTER_2:
                    if (AnyBossDone())
                        ActivateTeleporter(creature);
                    break;
                case BOSS_CORBORUS:
                case BOSS_SLABHIDE:
                    creature->setActive(true);
                    break;
                default:
                    break;
            }

            // Check if creature is part of the Millhouse event. AC already ran
            // Creature::SearchFormation() in AddToWorld(), so the group is set here.
            if (CreatureGroup* group = creature->GetFormation())
            {
                switch (group->GetId())
                {
                    case CREATURE_FORMATION_MILLHOUSE_EVENT_TRASH:
                        _millhouseTrashGUIDs.push_back(creature->GetGUID());
                        break;
                    case CREATURE_FORMATION_MILLHOUSE_EVENT_LAST_GROUP:
                        _millhouseLastGroupGUIDs.push_back(creature->GetGUID());
                        creature->SetReactState(REACT_PASSIVE);
                        // TC: SetMeleeAnimKitId(ANIM_READY2H). 3.3.5 has no AnimKits; the looping
                        // two-handed ready stance (emote 375 -> anim 27 ANIM_READY2H) matches it.
                        creature->SetEmoteState(EMOTE_STATE_READY2H);
                        break;
                    default:
                        break;
                }
            }

            InstanceScript::OnCreatureCreate(creature);
        }

        bool SetBossState(uint32 type, EncounterState state) override
        {
            if (state == DONE)
            {
                if (Creature* teleporter1 = GetCreature(DATA_STONECORE_TELEPORTER_1))
                    ActivateTeleporter(teleporter1);

                if (Creature* teleporter2 = GetCreature(DATA_STONECORE_TELEPORTER_2))
                    ActivateTeleporter(teleporter2);
            }

            switch (type)
            {
                case DATA_CORBORUS:
                    if (state == FAIL)
                        _events.ScheduleEvent(EVENT_RESPAWN_CORBORUS, 30s);
                    break;
                case DATA_SLABHIDE:
                    // Open rock walls (Slabhide AI handles closing because it must be delayed)
                    if (state != IN_PROGRESS)
                        SetData(DATA_SLABHIDE_ROCK_WALL, true);

                    if (state == FAIL)
                        _events.ScheduleEvent(EVENT_RESPAWN_SLABHIDE, 30s);
                    break;
                default:
                    break;
            }

            return InstanceScript::SetBossState(type, state);
        }

        void SetData(uint32 type, uint32 data) override
        {
            switch (type)
            {
                case DATA_HANDLE_CORBORUS_ROCKDOOR:
                    HandleGameObject(_corborusRockDoorGUID, true);
                    break;
                case DATA_MILLHOUSE_EVENT_FACE:
                    MillhouseEvent_Face();
                    break;
                case DATA_MILLHOUSE_EVENT_KNOCKBACK:
                    MillhouseEvent_Knockback();
                    break;
                case DATA_MILLHOUSE_EVENT_DESPAWN:
                    MillhouseEvent_Despawn();
                    break;
                case DATA_SLABHIDE_ROCK_WALL: // Handles rock walls
                    for (ObjectGuid const& guid : _slabhideRockWallGUIDs)
                        HandleGameObject(guid, data != 0);
                    break;
                case DATA_EVENT_PROGRESS:
                    if (data == EVENT_INDEX_CORBORUS_INTRO)
                    {
                        if (Creature* corborus = GetCreature(DATA_CORBORUS))
                            corborus->AI()->DoAction(ACTION_CORBORUS_INTRO);
                    }
                    else if (data == EVENT_INDEX_SLABHIDE_INTRO)
                    {
                        if (Creature* slabhide = GetCreature(DATA_SLABHIDE))
                            slabhide->AI()->DoAction(ACTION_SLABHIDE_INTRO);
                    }

                    _eventIndex = uint8(data);
                    SaveToDB();
                    break;
                default:
                    break;
            }
        }

        void Update(uint32 diff) override
        {
            InstanceScript::Update(diff); // AC base drives the instance TaskScheduler
            _events.Update(diff);

            while (uint32 eventId = _events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_RESPAWN_CORBORUS:
                        instance->SummonCreature(BOSS_CORBORUS, CorborusRespawnPos);
                        break;
                    case EVENT_RESPAWN_SLABHIDE:
                        instance->SummonCreature(BOSS_SLABHIDE, SlabhideRespawnPos);
                        break;
                    case EVENT_CHECK_INTRO_TRIGGERS:
                        CheckIntroTriggers();
                        if (_eventIndex < EVENT_INDEX_SLABHIDE_INTRO)
                            _events.ScheduleEvent(EVENT_CHECK_INTRO_TRIGGERS, 1s);
                        break;
                    default:
                        break;
                }
            }
        }

        void WriteSaveDataMore(std::ostringstream& data) override
        {
            data << uint32(_eventIndex) << ' ';
        }

        void ReadSaveDataMore(std::istringstream& data) override
        {
            uint32 eventIndex = EVENT_INDEX_NONE;
            data >> eventIndex;
            _eventIndex = eventIndex <= EVENT_INDEX_SLABHIDE_INTRO ? uint8(eventIndex) : uint8(EVENT_INDEX_NONE);
        }

    private:
        // DC: the Corborus and Slabhide intros are areatrigger scripts (stonecore.cpp), and only a game client sends
        // CMSG_AREATRIGGER. A party of bots has no client, so neither intro ever started and both bosses stayed
        // NOT_SELECTABLE for it. Fire them from here as well when a living player stands in the trigger volume.
        // Each intro starts only while the progress is below it, the same guard the areatrigger scripts use, so a
        // client's own trigger and this check never start one twice.
        void CheckIntroTriggers()
        {
            for (auto const& ref : instance->GetPlayers())
            {
                Player* player = ref.GetSource();
                if (!player || !player->IsAlive() || player->GetMovementMgr().IsBeingTeleported() ||
                    player->IsGameMaster())
                    continue;

                if (_eventIndex < EVENT_INDEX_CORBORUS_INTRO && IsInIntroTrigger(player, AREATRIGGER_CORBORUS_INTRO))
                    SetData(DATA_EVENT_PROGRESS, EVENT_INDEX_CORBORUS_INTRO);

                if (_eventIndex < EVENT_INDEX_SLABHIDE_INTRO && IsInIntroTrigger(player, AREATRIGGER_SLABHIDE_INTRO))
                    SetData(DATA_EVENT_PROGRESS, EVENT_INDEX_SLABHIDE_INTRO);
            }
        }

        static bool IsInIntroTrigger(Player const* player, uint32 triggerId)
        {
            // Null-safe, and false off the trigger's map.
            return player->IsInAreaTriggerRadius(sObjectMgr->GetAreaTrigger(triggerId));
        }

        // DC: the teleporters open a gossip menu (npc_sc_stonecore_teleporter, stonecore.cpp) in place of Cata's
        // spellclick, so they get no UNIT_NPC_FLAG_SPELLCLICK. The active visual shows once the first boss is dead,
        // which is when the menu first has somewhere to go.
        bool AnyBossDone() const
        {
            for (uint32 i = 0; i < EncounterCount; ++i)
                if (GetBossState(i) == DONE)
                    return true;

            return false;
        }

        static void ActivateTeleporter(Creature* teleporter)
        {
            if (!teleporter->HasAura(SPELL_TELEPORTER_ACTIVE_VISUAL))
                teleporter->CastSpell(teleporter, SPELL_TELEPORTER_ACTIVE_VISUAL);
        }

        // Face Millhouse and other nearby mobs to Corborus
        void MillhouseEvent_Face()
        {
            if (Creature* millhouse = GetCreature(DATA_MILLHOUSE_MANASTORM))
                millhouse->SetFacingTo(1.570796f);

            for (ObjectGuid const& guid : _millhouseLastGroupGUIDs)
                if (Creature* creature = instance->GetCreature(guid))
                    creature->SetFacingTo(1.570796f);
        }

        // Knock back Millhouse and other mobs
        void MillhouseEvent_Knockback()
        {
            if (Creature* millhouse = GetCreature(DATA_MILLHOUSE_MANASTORM))
                millhouse->CastSpell(millhouse, SPELL_RING_WYRM_KNOCKBACK, true);

            for (ObjectGuid const& guid : _millhouseLastGroupGUIDs)
                if (Creature* creature = instance->GetCreature(guid))
                    creature->CastSpell(creature, SPELL_RING_WYRM_KNOCKBACK, true);
        }

        // Despawn all mobs
        void MillhouseEvent_Despawn()
        {
            if (Creature* millhouse = GetCreature(DATA_MILLHOUSE_MANASTORM))
                millhouse->DespawnOrUnsummon(3s);

            for (ObjectGuid const& guid : _millhouseTrashGUIDs)
                if (Creature* creature = instance->GetCreature(guid))
                    creature->DespawnOrUnsummon(3s);

            for (ObjectGuid const& guid : _millhouseLastGroupGUIDs)
                if (Creature* creature = instance->GetCreature(guid))
                    creature->DespawnOrUnsummon(3s);
        }

        EventMap _events;
        GuidVector _millhouseTrashGUIDs;
        GuidVector _millhouseLastGroupGUIDs;
        ObjectGuid _corborusRockDoorGUID;
        GuidVector _slabhideRockWallGUIDs;
        uint8 _eventIndex;
        bool _initialSetupDone;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_stonecore_InstanceMapScript(map);
    }
};
}

void AddSC_instance_stonecore()
{
    using namespace Stonecore;
    new instance_stonecore();
}
