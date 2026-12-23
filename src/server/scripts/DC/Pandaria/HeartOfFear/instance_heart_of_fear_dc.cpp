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
 * Heart of Fear (map 1009) instance script.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/HeartOfFear/instance_heart_of_fear.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   instance_heart_of_fear             map 1009
 *
 * DC deltas vs LoA:
 *   * No Raid Finder halves, Determination or achievement data.
 *   * What happens before the fights with Zor'lok, Ta'yak, Garalon and Shek'zeer stays with the lockout, as in LoA. The
 *     bosses ask for it (GetData) and report it (SetData); LoA wrote it into the boss state as SPECIAL.
 *   * The doors without a boss of their own (both antechamber doors, both atrium doors) stay open. LoA closed all of
 *     them while Zor'lok was fought. The door to Garalon's terrace opens with Ta'yak's defeat.
 *   * The walls around the middle of the oratium are spawned open and close for the last part of Zor'lok's fight only.
 *   * Whoever enters after the first victories is set down further in, as in LoA, but only at the way in, so that a
 *     login or a summon further in never moves anyone.
 *   * A player who leaves loses every state of the raid that must not go along: Convert, the amber shape and its bar,
 *     the spear's bar, Garalon's pheromones, the Empress' eyes and what else the fights put on players (RaidStates).
 *     A logout saves the player before that, so the states without an end of their own have the attribute "cannot be
 *     saved" in spell_custom_attr.
 */

#include "Creature.h"
#include "GameObject.h"
#include "InstanceMapScript.h"
#include "InstanceScript.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "TaskScheduler.h"
#include "heart_of_fear_dc.h"

using namespace HeartOfFear;

namespace
{
DoorData const doorData[] =
{
    { GO_ORATIUM_DOOR_ENTRANCE,  DATA_ZORLOK,   DOOR_TYPE_ROOM    },
    { GO_QUARTERS_DOOR_ENTRANCE, DATA_ZORLOK,   DOOR_TYPE_PASSAGE },
    { GO_QUARTERS_DOOR_EXIT,     DATA_TAYAK,    DOOR_TYPE_PASSAGE },
    { GO_STAIRWAYS_DOOR_EXIT,    DATA_TAYAK,    DOOR_TYPE_PASSAGE },
    { GO_GARALON_DOOR,           DATA_GARALON,  DOOR_TYPE_ROOM    },
    { GO_GARALON_DOOR_UPPER,     DATA_GARALON,  DOOR_TYPE_PASSAGE },
    { GO_BALCONY_DOOR_EXIT,      DATA_MELJARAK, DOOR_TYPE_PASSAGE },
    { GO_SANCTUM_DOOR_ENTRANCE,  DATA_UNSOK,    DOOR_TYPE_ROOM    },
    { GO_HEART_DOOR_ENTRANCE,    DATA_UNSOK,    DOOR_TYPE_PASSAGE },
    { 0,                         0,             DOOR_TYPE_ROOM    }
};

ObjectData const creatureData[] =
{
    { NPC_ZORLOK,         DATA_ZORLOK_BOSS    },
    { NPC_TAYAK,          DATA_TAYAK_BOSS     },
    { NPC_GARALON,        DATA_GARALON_BOSS   },
    { NPC_MELJARAK,       DATA_MELJARAK_BOSS  },
    { NPC_UNSOK,          DATA_UNSOK_BOSS     },
    { NPC_SHEKZEER,       DATA_SHEKZEER_BOSS  },
    { NPC_MELJARAK_INTRO, DATA_MELJARAK_INTRO },
    { 0,                  0                   }
};

ObjectData const gameObjectData[] =
{
    { 0, 0 }
};

// States of the fights nobody may carry out of the raid.
uint32 const RaidStates[] =
{
    122740,     // Convert
    123812,     // Pheromones of Zeal
    122706,     // Noise Cancelling
    123017,     // Unseen Strike, the mark
    123180,     // Wind Step
    122835,     // Pheromones, the carrier's
    123081,     // Pungency
    121881,     // Amber Prison, the warning
    121885,     // Amber Prison
    122055,     // Residue
    122064,     // Corrosive Resin
    122220,     // Impaling Spear, the bar
    123963,     // Kor'thik Strike, the mark
    122784,     // Reshape Life, the change
    122370,     // Reshape Life, the shape and its bar
    121949,     // Parasitic Growth
    125502,     // Amber Beacon
    142191,     // Amber Globule Detonation
    123707,     // Eyes of the Empress
    123723,     // Servant of the Empress
    123788,     // Cry of Terror
    123845,     // Heart of Fear, the mark
    124097,     // Sticky Resin
    124842,     // Amassing Darkness
    124862,     // Visions of Demise, the mark
    124863,     // Visions of Demise
    125390,     // Fixate of a reaver
    34832       // the stock picture of Kor'thik Strike
};

Position const EntranceStart    = { -2378.92f, 459.88f, 422.44f, 0.0f };
Position const EntranceTayak    = { -2119.51f, 181.29f, 422.16f, 1.48f };
Position const EntranceGaralon  = { -2035.31f, 476.00f, 473.11f, 6.28f };
Position const EntranceMeljarak = { -2084.87f, 475.88f, 503.57f, 3.06f };
Position const EntranceUnsok    = { -2478.69f, 624.60f, 581.55f, 1.51f };
}

class instance_heart_of_fear : public InstanceMapScript
{
public:
    instance_heart_of_fear() : InstanceMapScript(HOFScriptName, MapHeartOfFear) { }

    struct instance_heart_of_fear_InstanceMapScript : public InstanceScript
    {
        instance_heart_of_fear_InstanceMapScript(Map* map) : InstanceScript(map)
        {
            SetHeaders(DataHeader);
            SetBossNumber(EncounterCount);
            SetPersistentDataCount(PERSIST_DATA_COUNT);
            LoadDoorData(doorData);
            LoadObjectData(creatureData, gameObjectData);
        }

        void OnPlayerEnter(Player* player) override
        {
            InstanceScript::OnPlayerEnter(player);

            // After a crash the states of the last fight are still in the character's save.
            RemoveRaidStates(player);

            Position const* goal = GetProgressEntrance();
            if (!goal || player->IsGameMaster() || !player->IsWithinDist3d(&EntranceStart, 40.0f))
                return;

            // Not in the middle of the arrival.
            ObjectGuid const guid = player->GetGUID();
            scheduler.Schedule(1s, [this, guid, goal](TaskContext const& /*context*/)
            {
                if (Player* entered = ObjectAccessor::GetPlayer(instance, guid))
                    if (entered->IsWithinDist3d(&EntranceStart, 40.0f))
                        entered->NearTeleportTo(goal->GetPositionX(), goal->GetPositionY(), goal->GetPositionZ(),
                            goal->GetOrientation());
            });
        }

        void OnPlayerLeave(Player* player) override
        {
            InstanceScript::OnPlayerLeave(player);

            RemoveRaidStates(player);
        }

        void OnGameObjectCreate(GameObject* go) override
        {
            InstanceScript::OnGameObjectCreate(go);

            if (go->GetEntry() != GO_ZORLOK_ARENA_WALL && go->GetEntry() != GO_ZORLOK_FINAL_WALL)
                return;

            _zorlokWalls.push_back(go->GetGUID());
            HandleGameObject(ObjectGuid::Empty, !_wallsClosed, go);
        }

        bool SetBossState(uint32 type, EncounterState state) override
        {
            if (!InstanceScript::SetBossState(type, state))
                return false;

            if (type == DATA_ZORLOK && state != IN_PROGRESS)
                CloseZorlokWalls(false);

            return true;
        }

        bool CheckRequiredBosses(uint32 bossId, Player const* player) const override
        {
            if (_SkipCheckRequiredBosses(player))
                return true;

            // Everybody waits behind the door of his predecessor.
            return bossId == DATA_ZORLOK || GetBossState(bossId - 1) == DONE;
        }

        void SetData(uint32 type, uint32 data) override
        {
            if (type == DATA_ZORLOK_WALLS)
            {
                CloseZorlokWalls(data != 0);
                return;
            }

            uint32 const index = PersistentIndex(type);
            if (index < PERSIST_DATA_COUNT && data == DONE && !GetPersistentData(index))
                StorePersistentData(index, 1);
        }

        uint32 GetData(uint32 type) const override
        {
            uint32 const index = PersistentIndex(type);
            return index < PERSIST_DATA_COUNT && GetPersistentData(index) ? DONE : NOT_STARTED;
        }

    private:
        static uint32 PersistentIndex(uint32 type)
        {
            switch (type)
            {
                case DATA_ZORLOK_EVENT:
                    return PERSIST_ZORLOK_EVENT;
                case DATA_TAYAK_EVENT:
                    return PERSIST_TAYAK_EVENT;
                case DATA_GARALON_EVENT:
                    return PERSIST_GARALON_EVENT;
                case DATA_SHEKZEER_EVENT:
                    return PERSIST_SHEKZEER_EVENT;
                default:
                    return PERSIST_DATA_COUNT;
            }
        }

        static void RemoveRaidStates(Player* player)
        {
            for (uint32 spellId : RaidStates)
                DCPandariaHOF::RemoveAuraFor(player, spellId);
        }

        // Where a raid goes on that has already won here; nothing before Ta'yak has fallen.
        Position const* GetProgressEntrance() const
        {
            if (IsBossDone(DATA_UNSOK))
                return &EntranceUnsok;
            if (IsBossDone(DATA_MELJARAK))
                return &EntranceMeljarak;
            if (IsBossDone(DATA_GARALON))
                return &EntranceGaralon;
            if (IsBossDone(DATA_TAYAK))
                return &EntranceTayak;

            return nullptr;
        }

        void CloseZorlokWalls(bool close)
        {
            if (_wallsClosed == close)
                return;

            _wallsClosed = close;
            for (ObjectGuid const& guid : _zorlokWalls)
                HandleGameObject(guid, !close);
        }

        GuidVector _zorlokWalls;
        bool _wallsClosed = false;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_heart_of_fear_InstanceMapScript(map);
    }
};

void AddSC_instance_heart_of_fear_dc()
{
    new instance_heart_of_fear();
}
