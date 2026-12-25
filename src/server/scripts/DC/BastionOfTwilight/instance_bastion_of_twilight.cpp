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

// AC deltas against CataTC's instance_bastion_of_twilight.cpp:
//   * SetBossNumber: always 5 (Sinestra's state simply stays NOT_STARTED on the normal difficulties).
//   * Halfus' dragon roll (3 of 5 on normal, all 5 on heroic) is kept; it is rolled once per instance.
//   * The intro area triggers (Cata AreaTrigger.dbc 6437 / 6442 / 6625-6627 / 6444, scripts at_*_intro) are not in
//     the 3.3.5 AreaTrigger.dbc: the instance polls player positions once a second instead, with the Cata boxes'
//     centres and a radius that covers them.
//   * The Dancing Flames cosmetic of the Cataclysm stalkers (83962) is not ported.
//   * Theralion and Valiona's Twilight Realm uses phase mask 32: when the encounter ends (any state but
//     IN_PROGRESS) every player loses the realm auras; while it runs, a player is sent back after 30 s in the realm
//     (the Collapsing Twilight Portals are not ported).
//     A raid of bots alone is sent back after 10 s: nothing in the realm has to be done.
//   * Sinestra's loot is on her corpse (the Cache of the Broodmother 208045 is not spawned).
//   * Achievements: Valiona and Theralion and Cho'gall are credited here when their encounter ends (BE_SPELL_TARGET
//     criteria of 4850 / 5117 / 5120), once per kill whichever dragon falls first and however the heroic Cho'gall
//     dies (KillSelf after his platform breaks).

#include "Containers.h"
#include "InstanceMapScript.h"
#include "InstanceScript.h"
#include "Map.h"
#include "Pet.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "SpellAuraDefines.h"
#include "WorldSession.h"
#include "bastion_of_twilight.h"
#include <unordered_map>
#include <vector>

namespace BastionOfTwilight
{
// Achievement credits for BE_SPELL_TARGET criteria: no spell carries these ids
constexpr uint32 ACHIEVEMENT_CREDIT_VALIONA_AND_THERALION = 9671001;
constexpr uint32 ACHIEVEMENT_CREDIT_CHOGALL = 9671002;

ObjectData const creatureData[] =
{
    { BOSS_HALFUS_WYRMBREAKER,          DATA_HALFUS_WYRMBREAKER             },
    { BOSS_THERALION,                   DATA_THERALION                      },
    { BOSS_VALIONA,                     DATA_VALIONA                        },
    { BOSS_IGNACIOUS,                   DATA_IGNACIOUS                      },
    { BOSS_FELUDIUS,                    DATA_FELUDIUS                       },
    { BOSS_TERRASTRA,                   DATA_TERRASTRA                      },
    { BOSS_ARION,                       DATA_ARION                          },
    { BOSS_ELEMENTIUM_MONSTROSITY,      DATA_ELEMENTIUM_MONSTROSITY         },
    { BOSS_CHOGALL,                     DATA_CHOGALL                        },
    { BOSS_SINESTRA,                    DATA_SINESTRA                       },
    { NPC_PROTO_BEHEMOTH,               DATA_PROTO_BEHEMOTH                 },
    { NPC_SLATE_DRAGON,                 DATA_SLATE_DRAGON                   },
    { NPC_NETHER_SCION,                 DATA_NETHER_SCION                   },
    { NPC_STORM_RIDER,                  DATA_STORM_RIDER                    },
    { NPC_TIME_WARDEN,                  DATA_TIME_WARDEN                    },
    { NPC_ASCENDANT_COUNCIL_CONTROLLER, DATA_ASCENDANT_COUNCIL_CONTROLLER   },
    { NPC_CORRUPTION,                   DATA_CORRUPTION                     },
    { NPC_CHOGALL_EVENT,                DATA_CHOGALL_EVENT                  },
    { NPC_CALEN,                        DATA_CALEN                          },
    { 0,                                0                                   }
};

ObjectData const gameObjectData[] =
{
    { GO_GRIM_BATOL_RAID_TRAP_DOOR, DATA_GRIM_BATOL_RAID_TRAP_DOOR  },
    { GO_WHELP_CAGE,                DATA_WHELP_CAGE                 },
    { 0,                            0                               }
};

DoorData const doorData[] =
{
    { GO_HALFUS_ENTRANCE,               DATA_HALFUS_WYRMBREAKER,    DOOR_TYPE_ROOM      },
    { GO_HALFUS_EXIT,                   DATA_HALFUS_WYRMBREAKER,    DOOR_TYPE_PASSAGE   },
    { GO_DRAGON_SIBLINGS_DOOR_ENTRANCE, DATA_THERALION_AND_VALIONA, DOOR_TYPE_ROOM      },
    { GO_DRAGON_SIBLINGS_DOOR_EXIT,     DATA_THERALION_AND_VALIONA, DOOR_TYPE_PASSAGE   },
    { GO_ASCENDANT_COUNCIL_ENTRANCE,    DATA_ASCENDANT_COUNCIL,     DOOR_TYPE_ROOM      },
    { GO_ASCENDANT_COUNCIL_EXIT,        DATA_ASCENDANT_COUNCIL,     DOOR_TYPE_PASSAGE   },
    { GO_CHOGALL_ENTRANCE,              DATA_CHOGALL,               DOOR_TYPE_ROOM      },
    { 0,                                0,                          DOOR_TYPE_ROOM      }
};

// The Cata intro area triggers, as poll circles: centre (Cata AreaTrigger.dbc box centre) and radius.
struct IntroTrigger
{
    uint32 DataType;
    uint32 Boss;
    Position Center;
    float Radius;
};

enum IntroTriggers
{
    INTRO_HALFUS        = 0,
    INTRO_DRAGONS,
    INTRO_COUNCIL_1,
    INTRO_COUNCIL_2,
    INTRO_COUNCIL_3,
    INTRO_CHOGALL,
    INTRO_MAX
};

IntroTrigger const IntroTriggers[INTRO_MAX] =
{
    { ACTION_TALK_HALFUS_WYRMBREAKER_INTRO,    DATA_HALFUS_WYRMBREAKER,    { -319.9f,  -637.6f, 888.1f }, 18.0f },
    { ACTION_TALK_THERALION_AND_VALIONA_INTRO, DATA_THERALION_AND_VALIONA, { -713.2f,  -683.7f, 831.9f }, 16.0f },
    { ACTION_TALK_ASCENDANT_COUNCIL_INTRO_1,   DATA_ASCENDANT_COUNCIL,     { -845.2f,  -624.1f, 831.9f }, 22.0f },
    { ACTION_TALK_ASCENDANT_COUNCIL_INTRO_2,   DATA_ASCENDANT_COUNCIL,     { -946.0f,  -575.5f, 831.9f }, 22.0f },
    { ACTION_TALK_ASCENDANT_COUNCIL_INTRO_3,   DATA_ASCENDANT_COUNCIL,     { -998.1f,  -584.3f, 831.9f }, 20.0f },
    { ACTION_TALK_CHOGALL_INTRO,               DATA_CHOGALL,               { -1162.0f, -703.7f, 841.3f }, 14.0f }
};

bool IsInTwilightRealm(Unit const* unit)
{
    uint32 phaseMask = unit->GetPhaseMask();
    return !(phaseMask & PHASEMASK_NORMAL) && (phaseMask & PHASEMASK_TWILIGHT_REALM);
}

void LeaveTwilightRealm(Unit* unit)
{
    unit->RemoveAurasByType(SPELL_AURA_PHASE);
    for (Unit* controlled : unit->m_Controlled)
        controlled->RemoveAurasByType(SPELL_AURA_PHASE);
}

void LeaveTwilightRealm(Map* map)
{
    for (auto const& ref : map->GetPlayers())
        if (Player* player = ref.GetSource())
            LeaveTwilightRealm(player);
}

bool IsRaidOfBots(Map* map)
{
    for (auto const& ref : map->GetPlayers())
        if (Player* player = ref.GetSource())
            if (!player->IsGameMaster() && !(player->GetSession() && player->GetSession()->IsBot()))
                return false;

    return true;
}

enum InstanceEvents
{
    EVENT_POLL_PLAYERS = 1,
    EVENT_CHOGALL_TALK_DRAGONS_DEAD
};

class instance_bastion_of_twilight : public InstanceMapScript
{
public:
    instance_bastion_of_twilight() : InstanceMapScript(BoTScriptName, MapBastionOfTwilight) { }

    struct instance_bastion_of_twilight_InstanceMapScript : public InstanceScript
    {
        instance_bastion_of_twilight_InstanceMapScript(Map* map) : InstanceScript(map)
        {
            SetHeaders(DataHeader);
            SetBossNumber(EncounterCount);
            LoadDoorData(doorData);
            LoadObjectData(creatureData, gameObjectData);

            _activeDragonFlags = DRAGON_FLAG_ALL_ACTIVE;
            if (!map->IsHeroic())
            {
                std::vector<uint8> dragons = { DRAGON_FLAG_NETHER_SCION, DRAGON_FLAG_SLATE_DRAGON,
                    DRAGON_FLAG_STORM_RIDER, DRAGON_FLAG_TIME_WARDEN, DRAGON_FLAG_EMERALD_WHELPS };
                Acore::Containers::RandomResize(dragons, 3);
                _activeDragonFlags = 0;
                for (uint8 flag : dragons)
                    _activeDragonFlags |= flag;
            }

            for (bool& done : _introDone)
                done = false;
            _events.ScheduleEvent(EVENT_POLL_PLAYERS, 1s);
        }

        bool SetBossState(uint32 type, EncounterState state) override
        {
            EncounterState const previousState = GetBossState(type);
            if (!InstanceScript::SetBossState(type, state))
                return false;

            // A fight that ran here: a DONE state read back from the save data credits nobody
            if (state == DONE && previousState == IN_PROGRESS)
            {
                if (type == DATA_THERALION_AND_VALIONA)
                    DoUpdateAchievementCriteria(ACHIEVEMENT_CRITERIA_TYPE_BE_SPELL_TARGET,
                        ACHIEVEMENT_CREDIT_VALIONA_AND_THERALION);
                else if (type == DATA_CHOGALL)
                    DoUpdateAchievementCriteria(ACHIEVEMENT_CRITERIA_TYPE_BE_SPELL_TARGET, ACHIEVEMENT_CREDIT_CHOGALL);
            }

            switch (type)
            {
                case DATA_HALFUS_WYRMBREAKER:
                    if (state == DONE)
                        if (Creature* chogall = GetCreature(DATA_CHOGALL_EVENT))
                            chogall->AI()->DoAction(ACTION_TALK_HALFUS_WYRMBREAKER_DEAD);
                    break;
                case DATA_THERALION_AND_VALIONA:
                    if (state != IN_PROGRESS)
                    {
                        LeaveTwilightRealm(instance);
                        _realmSeconds.clear();
                    }
                    if (state == DONE)
                        _events.ScheduleEvent(EVENT_CHOGALL_TALK_DRAGONS_DEAD, 6s);
                    break;
                default:
                    break;
            }
            return true;
        }

        uint32 GetData(uint32 type) const override
        {
            if (type == DATA_ACTIVE_DRAGON_FLAGS)
                return _activeDragonFlags;
            return 0;
        }

        void Update(uint32 diff) override
        {
            _events.Update(diff);
            while (uint32 eventId = _events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_POLL_PLAYERS:
                        PollIntroTriggers();
                        if (GetBossState(DATA_THERALION_AND_VALIONA) == IN_PROGRESS)
                            UpdateTwilightRealm();
                        _events.Repeat(1s);
                        break;
                    case EVENT_CHOGALL_TALK_DRAGONS_DEAD:
                        if (Creature* chogall = GetCreature(DATA_CHOGALL))
                            chogall->AI()->DoAction(ACTION_TALK_THERALION_AND_VALIONA_DEAD);
                        break;
                    default:
                        break;
                }
            }
        }

    private:
        // Sends a player back to the normal realm after TwilightRealmSeconds in the Twilight Realm.
        void UpdateTwilightRealm()
        {
            uint32 const realmSeconds = IsRaidOfBots(instance) ? TwilightRealmSecondsBots : TwilightRealmSeconds;
            for (auto const& ref : instance->GetPlayers())
            {
                Player* player = ref.GetSource();
                if (!player)
                    continue;

                if (!IsInTwilightRealm(player))
                {
                    _realmSeconds.erase(player->GetGUID());
                    continue;
                }

                if (++_realmSeconds[player->GetGUID()] >= realmSeconds)
                {
                    LeaveTwilightRealm(player);
                    _realmSeconds.erase(player->GetGUID());
                }
            }
        }

        void PollIntroTriggers()
        {
            for (uint8 i = 0; i < INTRO_MAX; ++i)
            {
                if (_introDone[i])
                    continue;

                IntroTrigger const& trigger = IntroTriggers[i];
                if (GetBossState(trigger.Boss) == DONE)
                {
                    _introDone[i] = true;
                    continue;
                }

                bool reached = false;
                for (auto const& ref : instance->GetPlayers())
                {
                    Player* player = ref.GetSource();
                    if (player && player->IsAlive() && !player->IsGameMaster()
                        && player->GetDistance(trigger.Center) <= trigger.Radius)
                    {
                        reached = true;
                        break;
                    }
                }

                if (!reached)
                    continue;

                _introDone[i] = true;
                FireIntro(trigger.DataType);
            }
        }

        void FireIntro(uint32 action)
        {
            switch (action)
            {
                case ACTION_TALK_HALFUS_WYRMBREAKER_INTRO:
                    if (Creature* chogall = GetCreature(DATA_CHOGALL_EVENT))
                        chogall->AI()->DoAction(action);
                    break;
                case ACTION_TALK_THERALION_AND_VALIONA_INTRO:
                    if (Creature* chogall = GetCreature(DATA_CHOGALL))
                        chogall->AI()->DoAction(action);
                    if (Creature* theralion = GetCreature(DATA_THERALION))
                        theralion->AI()->DoAction(ACTION_START_ARGUMENT_INTRO);
                    if (Creature* valiona = GetCreature(DATA_VALIONA))
                        valiona->AI()->DoAction(ACTION_START_ARGUMENT_INTRO);
                    break;
                default:
                    if (Creature* chogall = GetCreature(DATA_CHOGALL))
                        chogall->AI()->DoAction(action);
                    break;
            }
        }

        EventMap _events;
        uint8 _activeDragonFlags;
        bool _introDone[INTRO_MAX];
        std::unordered_map<ObjectGuid, uint32> _realmSeconds;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_bastion_of_twilight_InstanceMapScript(map);
    }
};
}

void AddSC_instance_bastion_of_twilight()
{
    using namespace BastionOfTwilight;
    new instance_bastion_of_twilight();
}
