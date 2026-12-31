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
 * Mogu'shan Palace (map 994) instance script.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/MogushanPalace/instance_mogu_shan_palace.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   instance_mogu_shan_palace          map 994
 *
 * DC deltas vs LoA:
 *   * The order of the three clan leaders, their fights and the crowd belong to boss_trial_of_the_king_dc.cpp. This
 *     script keeps the doors, the two chests and the state.
 *   * The Legacy of the Clan Leaders stands there again after a reload only when nobody has emptied it.
 *   * The way from the arena to Xin is a stair, a jump of 10 yards, a jump of 25 yards and a lift. Playerbots that lose
 *     their human on it are brought to him after some seconds, and a group of bots alone is brought on when
 *     all of them stand still for a minute and a half (they walk down the stairs by themselves).
 *   * The saurok that run through the cave with their loot (61432) are not summoned.
 */

#include "Creature.h"
#include "GameObject.h"
#include "GameObjectAI.h"
#include "GameObjectScript.h"
#include "InstanceMapScript.h"
#include "InstanceScript.h"
#include "Map.h"
#include "PlayerMovementMgr.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "TaskScheduler.h"
#include "mogushan_palace_dc.h"
#include <cmath>
#include <unordered_map>
#include <vector>

using namespace MogushanPalace;

namespace
{
DoorData const doorData[] =
{
    { GO_DOOR_BEFORE_TRIAL,    DATA_TRIAL_OF_THE_KING, DOOR_TYPE_ROOM    },
    { GO_SECRET_STEPS,         DATA_TRIAL_OF_THE_KING, DOOR_TYPE_PASSAGE },
    { GO_DOOR_AFTER_TRIAL,     DATA_GEKKAN,            DOOR_TYPE_PASSAGE },
    { GO_GEKKAN_TREASURE_DOOR, DATA_GEKKAN,            DOOR_TYPE_PASSAGE },
    { GO_DOOR_BEFORE_XIN_1,    DATA_XIN,               DOOR_TYPE_ROOM    },
    { GO_DOOR_BEFORE_XIN_2,    DATA_XIN,               DOOR_TYPE_ROOM    },
    { 0,                       0,                      DOOR_TYPE_ROOM    }
};

ObjectData const creatureData[] =
{
    { NPC_GEKKAN,           DATA_GEKKAN           },
    { NPC_XIN,              DATA_XIN              },
    { NPC_XIN_AT_THE_TRIAL, DATA_XIN_AT_THE_TRIAL },
    { NPC_KUAI,             DATA_KUAI             },
    { NPC_MING,             DATA_MING             },
    { NPC_HAIYAN,           DATA_HAIYAN           },
    { NPC_TRIAL_SCOUT,      DATA_TRIAL_SCOUT      },
    { NPC_BEACON,           DATA_BEACON           },
    { 0,                    0                     }
};

ObjectData const gameObjectData[] =
{
    { GO_TRIAL_CHEST,     DATA_TRIAL_CHEST     },
    { GO_GEKKAN_TREASURE, DATA_GEKKAN_TREASURE },
    { 0,                  0                    }
};

enum Spells
{
    SPELL_SPOTLIGHT                 = 125313
};

Position const VaultFloor = { -4399.0f, -2640.0f, -54.3f, 1.57f };
Position const UpperLanding = { -4399.3f, -2725.0f, 22.5f, 1.57f };

uint32 const ChestTime = 7 * DAY;
uint32 const ShepherdInterval = 2;          // seconds
uint32 const StrayTimeWithHuman = 10;
uint32 const StrayTimeAlone = 90;

inline bool IsApart(Player const* player, Position const& from, float distance, float height)
{
    return !player->IsWithinDist2d(&from, distance)
        || std::fabs(player->GetPositionZ() - from.GetPositionZ()) > height;
}
}

class instance_mogu_shan_palace : public InstanceMapScript
{
public:
    instance_mogu_shan_palace() : InstanceMapScript(MGPScriptName, MapMogushanPalace) { }

    struct instance_mogu_shan_palace_InstanceMapScript : public InstanceScript
    {
        instance_mogu_shan_palace_InstanceMapScript(Map* map) : InstanceScript(map)
        {
            SetHeaders(DataHeader);
            SetBossNumber(EncounterCount);
            SetPersistentDataCount(PERSISTENT_DATA_COUNT);
            LoadDoorData(doorData);
            LoadObjectData(creatureData, gameObjectData);

            scheduler.Schedule(Seconds(ShepherdInterval), [this](TaskContext context)
            {
                ShepherdBots();
                context.Repeat();
            });
        }

        void OnCreatureCreate(Creature* creature) override
        {
            InstanceScript::OnCreatureCreate(creature);

            if (creature->GetEntry() == NPC_BEACON)
                ShowBeacon(creature, IsBossDone(DATA_TRIAL_OF_THE_KING));
        }

        void OnGameObjectCreate(GameObject* go) override
        {
            InstanceScript::OnGameObjectCreate(go);

            // The object is not in the map's store yet, so it is handed over instead of looked up.
            if (go->GetEntry() == GO_TRIAL_CHEST)
                ShowTrialChest(go);
            else if (go->GetEntry() == GO_GEKKAN_TREASURE)
                UnlockGekkanTreasure(go);
        }

        bool SetBossState(uint32 type, EncounterState state) override
        {
            if (!InstanceScript::SetBossState(type, state))
                return false;

            if (state == DONE)
            {
                if (type == DATA_TRIAL_OF_THE_KING)
                {
                    ShowTrialChest(GetGameObject(DATA_TRIAL_CHEST));
                    ShowBeacon(GetCreature(DATA_BEACON), true);
                }
                else if (type == DATA_GEKKAN)
                    UnlockGekkanTreasure(GetGameObject(DATA_GEKKAN_TREASURE));
            }

            return true;
        }

    private:
        void ShowTrialChest(GameObject* chest)
        {
            if (chest && !chest->isSpawned() && IsBossDone(DATA_TRIAL_OF_THE_KING)
                && !GetPersistentData(PERSISTENT_TRIAL_CHEST_LOOTED))
                chest->SetRespawnTime(ChestTime);
        }

        void UnlockGekkanTreasure(GameObject* treasure)
        {
            if (!treasure)
                return;

            if (IsBossDone(DATA_GEKKAN))
                treasure->RemoveGameObjectFlag(GO_FLAG_NOT_SELECTABLE | GO_FLAG_INTERACT_COND);
            else
                treasure->SetGameObjectFlag(GO_FLAG_NOT_SELECTABLE);
        }

        void ShowBeacon(Creature* beacon, bool visible)
        {
            if (!beacon)
                return;

            beacon->SetVisible(visible);
            if (visible)
                beacon->AddAura(SPELL_SPOTLIGHT, beacon);
        }

        // Bots do not dare the jumps and may miss the lift.
        void ShepherdBots()
        {
            if (!IsBossDone(DATA_TRIAL_OF_THE_KING) || IsBossDone(DATA_XIN) || IsEncounterInProgress())
            {
                _strayTime.clear();
                return;
            }

            if (!DCPandariaMGP::HasHuman(instance, false))
            {
                ShepherdBotsAlone();
                return;
            }

            for (auto const& ref : instance->GetPlayers())
            {
                Player* bot = ref.GetSource();
                if (!bot || !DCPandariaMGP::IsBot(bot))
                    continue;

                Position spot;
                bool const stray = bot->IsAlive() && !bot->IsInCombat() && !bot->GetMovementMgr().IsBeingTeleported()
                    && IsStrayFromHuman(bot, spot);

                uint32& time = _strayTime[bot->GetGUID()];
                time = stray ? time + ShepherdInterval : 0;
                if (time < StrayTimeWithHuman)
                    continue;

                time = 0;
                bot->NearTeleportTo(spot.GetPositionX(), spot.GetPositionY(), spot.GetPositionZ(),
                    spot.GetOrientation());
            }
        }

        // A group of bots walks down the stairs by itself. If all of them stand still for a while, those who are not
        // where the next boss is are taken there, everybody at once.
        void ShepherdBotsAlone()
        {
            _strayTime.clear();

            Position spot;
            bool isBusy = false;
            std::vector<Player*> strays;
            for (auto const& ref : instance->GetPlayers())
            {
                Player* bot = ref.GetSource();
                if (!bot || !bot->IsAlive())
                    continue;

                if (bot->IsInCombat() || bot->isMoving() || bot->GetMovementMgr().IsBeingTeleported())
                    isBusy = true;
                else if (IsStrayAlone(bot, spot))
                    strays.push_back(bot);
            }

            _aloneTime = isBusy || strays.empty() ? 0 : _aloneTime + ShepherdInterval;
            if (_aloneTime < StrayTimeAlone)
                return;

            _aloneTime = 0;
            for (Player* bot : strays)
                bot->NearTeleportTo(spot.GetPositionX(), spot.GetPositionY(), spot.GetPositionZ(),
                    spot.GetOrientation());
        }

        // The human who is nearest and already past the arena leads the way.
        bool IsStrayFromHuman(Player const* bot, Position& spot) const
        {
            Player const* leader = nullptr;
            for (auto const& ref : instance->GetPlayers())
            {
                Player const* player = ref.GetSource();
                if (!player || !player->IsAlive() || DCPandariaMGP::IsBot(player))
                    continue;

                if (!leader || bot->GetExactDistSq(player) < bot->GetExactDistSq(leader))
                    leader = player;
            }

            // Not while the human rides the lift or falls: there is no ground to stand on.
            if (!leader || leader->GetTransport() || leader->IsFalling() ||
                leader->GetMovementMgr().IsBeingTeleported())
                return false;

            if (leader->GetPositionZ() > 0.0f && leader->GetPositionX() > -4331.0f)
                return false;

            spot = leader->GetPosition();
            return IsApart(bot, spot, 90.0f, 12.0f);
        }

        bool IsStrayAlone(Player const* bot, Position& spot) const
        {
            if (!IsBossDone(DATA_GEKKAN))
            {
                spot = VaultFloor;
                return IsApart(bot, spot, 100.0f, 15.0f);
            }

            spot = UpperLanding;
            return bot->GetPositionZ() < 0.0f;
        }

        std::unordered_map<ObjectGuid, uint32> _strayTime;
        uint32 _aloneTime = 0;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_mogu_shan_palace_InstanceMapScript(map);
    }
};

// 214520 - Legacy of the Clan Leaders: remembers that it has been emptied.
struct go_legacy_of_the_clan_leaders : public GameObjectAI
{
    go_legacy_of_the_clan_leaders(GameObject* go) : GameObjectAI(go) { }

    void OnStateChanged(uint32 state, Unit* /*unit*/) override
    {
        if (state != GO_JUST_DEACTIVATED)
            return;

        if (InstanceScript* instance = me->GetInstanceScript())
            instance->StorePersistentData(PERSISTENT_TRIAL_CHEST_LOOTED, 1);
    }
};

void AddSC_instance_mogushan_palace_dc()
{
    new instance_mogu_shan_palace();
    RegisterGameObjectAI(go_legacy_of_the_clan_leaders);
}
