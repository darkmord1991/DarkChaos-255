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
 * Stormstout Brewery (map 961) instance script and the entrance area trigger.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/StormstoutBrewery/instance_stormstout_brewery.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   instance_stormstout_brewery        map 961
 *   at_stormstout_intro                areatrigger 7998
 *
 * DC deltas vs LoA:
 *   * The hozen count (MoP alternate power "Banana Bar") is the charge count of the 107297 aura, added to every
 *     player in the map and refreshed every 7 seconds (death, re-entry). 107297 is never cast: its effects reach
 *     the whole map (radius index 28) and would land on every creature. The count is persistent data. The bar
 *     reaches 40 (LoA stopped it at 39, as SylvaniaCore notes) and goes away when Ook-Ook wakes up, when he is
 *     done and when the player leaves the dungeon.
 *   * The wake-up check retries until Ook-Ook is loaded (LoA cancelled it before it looked for him).
 *   * The carrot door (211126) is a PASSAGE door of Hoptallus, so it is open after a reload too; LoA only took it
 *     away when the Nibbler walked by. The carrot wall on the bunny (116005) goes away once Hoptallus is done.
 *   * The barrel door (211127) is a map summon, not one of Ook-Ook.
 *   * The Hoptallus pre-event waves stop for good once his intro starts (LoA could miss the short SPECIAL state and
 *     send waves into the fight); Hoptallus skips a wave while nobody is near or 20 summons are out.
 *   * Yan-Zhu always gets the brews LoA ended up with (Bubbling, Fizzy, Bloating): LoA meant a random pick per
 *     pair but read the hozen count as the first pick.
 *   * Party animal hats are put on by their AI, so they come back after an evade.
 *   * The entrance trigger looks for Chen within 50 yards (LoA 20): the trigger box is 68 yards wide. Chen talks
 *     once; Auntie Stormstout starts the same talk for players that never send the trigger (bots).
 *   * No challenge mode, scenario, encounter frame or achievement code.
 */

#include "AreaTriggerScript.h"
#include "Creature.h"
#include "CreatureAI.h"
#include "EventMap.h"
#include "GameObject.h"
#include "InstanceMapScript.h"
#include "InstanceScript.h"
#include "Map.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuras.h"
#include "stormstout_brewery_dc.h"
#include <algorithm>
#include <vector>

using namespace StormstoutBrewery;

namespace
{
DoorData const doorData[] =
{
    { GO_OOK_EXIT_DOOR,      DATA_OOK_OOK,   DOOR_TYPE_PASSAGE },
    { GO_HOPTALLUS_ENTRANCE, DATA_HOPTALLUS, DOOR_TYPE_ROOM    },
    { GO_CARROT_DOOR,        DATA_HOPTALLUS, DOOR_TYPE_PASSAGE },
    { GO_YANZHU_ENTRANCE,    DATA_YAN_ZHU,   DOOR_TYPE_ROOM    },
    { 0,                     0,              DOOR_TYPE_ROOM    }
};

ObjectData const creatureData[] =
{
    { NPC_OOK_OOK,     DATA_OOK_OOK     },
    { NPC_HOPTALLUS,   DATA_HOPTALLUS   },
    { NPC_YAN_ZHU,     DATA_YAN_ZHU     },
    { NPC_UNCLE_GAO,   DATA_UNCLE_GAO   },
    { NPC_CHEN_YANZHU, DATA_CHEN_YANZHU },
    { NPC_NIBBLER,     DATA_NIBBLER     },
    { 0,               0                }
};

ObjectData const gameObjectData[] =
{
    { GO_OOK_DOOR, DATA_OOK_DOOR },
    { 0,           0             }
};

Position const OokOokDoorPos = { -766.863f, 1391.67f, 146.739f, 0.298219f };

uint32 const OokOokDoorDespawnSeconds = 14400;
float const ChenIntroSearchRange = 50.0f;

enum SSBInstanceEvents
{
    EVENT_CHECK_HOZEN_PARTY     = 1,
    EVENT_OOK_DONE_BOUNCERS,
    EVENT_HOPTALLUS_PRE_EVENT
};

bool IsCountedHozen(uint32 entry)
{
    switch (entry)
    {
        case NPC_DRUNKEN_HOZEN_BRAWLER:
        case NPC_INFLAMED_HOZEN_BRAWLER:
        case NPC_SLEEPY_HOZEN_BRAWLER:
        case NPC_SODDEN_HOZEN_BRAWLER:
        case NPC_HOZEN_PARTY_ANIMAL:
        case NPC_HOZEN_PARTY_ANIMAL_2:
        case NPC_HOZEN_PARTY_ANIMAL_3:
            return true;
        default:
            return false;
    }
}
}

class instance_stormstout_brewery : public InstanceMapScript
{
public:
    instance_stormstout_brewery() : InstanceMapScript(SSBScriptName, MapStormstoutBrewery) { }

    struct instance_stormstout_brewery_InstanceMapScript : public InstanceScript
    {
        instance_stormstout_brewery_InstanceMapScript(Map* map) : InstanceScript(map)
        {
            SetHeaders(DataHeader);
            SetBossNumber(EncounterCount);
            SetPersistentDataCount(PERSIST_DATA_COUNT);
            LoadDoorData(doorData);
            LoadObjectData(creatureData, gameObjectData);

            _events.ScheduleEvent(EVENT_CHECK_HOZEN_PARTY, 10s);
            _events.ScheduleEvent(EVENT_OOK_DONE_BOUNCERS, 10s);
            _events.ScheduleEvent(EVENT_HOPTALLUS_PRE_EVENT, 10s);
        }

        void OnPlayerEnter(Player* player) override
        {
            InstanceScript::OnPlayerEnter(player);
            UpdateBananaBar(player);
        }

        void OnPlayerLeave(Player* player) override
        {
            InstanceScript::OnPlayerLeave(player);
            player->RemoveAurasDueToSpell(SPELL_BANANA_BAR);
        }

        void OnCreatureCreate(Creature* creature) override
        {
            InstanceScript::OnCreatureCreate(creature);

            switch (creature->GetEntry())
            {
                case NPC_CHEN_YANZHU:
                    // Uncle Gao's outro brings him in; once Yan-Zhu is done he stays (his AI places him).
                    if (GetBossState(DATA_YAN_ZHU) != DONE)
                    {
                        creature->SetVisible(false);
                        creature->RemoveNpcFlag(UNIT_NPC_FLAG_QUESTGIVER);
                    }
                    break;
                case NPC_YAN_ZHU:
                    creature->AddAura(SPELL_BUBBLING_BREW, creature);
                    creature->AddAura(SPELL_FIZZY_BREW, creature);
                    creature->AddAura(SPELL_BLOATING_BREW, creature);
                    break;
                case NPC_HOZEN_CLINGER:
                    creature->SetCanFly(true);
                    break;
                case NPC_HOZEN_PARTY_ANIMAL:
                case NPC_HOZEN_PARTY_ANIMAL_2:
                case NPC_HOZEN_PARTY_ANIMAL_3:
                    _partyAnimalGuids.push_back(creature->GetGUID());
                    break;
                case NPC_HOZEN_BOUNCER:
                    _bouncerGuids.push_back(creature->GetGUID());
                    break;
                case NPC_PURPOSE_BUNNY_GROUND:
                {
                    creature->RemoveAurasDueToSpell(SPELL_LOOT_SPARKLES);

                    ObjectGuid const bunnyGuid = creature->GetGUID();
                    creature->m_Events.AddEventAtOffset([this, bunnyGuid]()
                    {
                        if (Creature* bunny = instance->GetCreature(bunnyGuid))
                            if (Creature* flyingBunny = bunny->FindNearestCreature(NPC_PURPOSE_BUNNY_FLYING, 30.0f))
                                bunny->CastSpell(flyingBunny, SPELL_GUSHING_BREW, true);
                    }, 1500ms);
                    break;
                }
                case NPC_BARREL_TOSS_BUNNY:
                    // The bunny in front of the carrot door carries the carrot wall (116005) from its addon.
                    if (GetBossState(DATA_HOPTALLUS) == DONE)
                    {
                        ObjectGuid const bunnyGuid = creature->GetGUID();
                        creature->m_Events.AddEventAtOffset([this, bunnyGuid]()
                        {
                            if (Creature* bunny = instance->GetCreature(bunnyGuid))
                                bunny->RemoveAurasDueToSpell(SPELL_CARROT_DOOR);
                        }, 1s);
                    }
                    break;
                case NPC_DRUNKEN_HOZEN_BRAWLER:
                    creature->SetRegeneratingHealth(false);
                    creature->SetHealth(creature->CountPctFromMaxHealth(10));
                    break;
                default:
                    break;
            }
        }

        void OnUnitDeath(Unit* unit) override
        {
            if (!unit->IsCreature() || !IsCountedHozen(unit->GetEntry()))
                return;

            StorePersistentData(PERSIST_HOZEN_SLAIN, GetPersistentData(PERSIST_HOZEN_SLAIN) + 1);
            UpdateBananaBars();
        }

        bool SetBossState(uint32 type, EncounterState state) override
        {
            if (type == DATA_HOPTALLUS && state == SPECIAL)
                _hoptallusIntroStarted = true;

            if (!InstanceScript::SetBossState(type, state))
                return false;

            if (type == DATA_OOK_OOK)
            {
                if (state == DONE)
                {
                    if (GameObject* door = GetGameObject(DATA_OOK_DOOR))
                        door->Delete();

                    UpdateBananaBars();
                }
                else if (!GetGameObject(DATA_OOK_DOOR))
                {
                    if (GameObject* door = instance->SummonGameObject(GO_OOK_DOOR, OokOokDoorPos, 0.0f, 0.0f, 0.0f,
                        0.0f, OokOokDoorDespawnSeconds))
                    {
                        door->SetGoState(GO_STATE_ACTIVE);
                        door->SetGameObjectFlag(GO_FLAG_INTERACT_COND);
                    }
                }
            }

            return true;
        }

        void SetData(uint32 type, uint32 data) override
        {
            if (type != DATA_HOZEN_SLAIN)
                return;

            StorePersistentData(PERSIST_HOZEN_SLAIN, data);
            UpdateBananaBars();
        }

        uint32 GetData(uint32 type) const override
        {
            if (type == DATA_HOZEN_SLAIN)
                return GetPersistentData(PERSIST_HOZEN_SLAIN);

            return 0;
        }

        void Update(uint32 diff) override
        {
            InstanceScript::Update(diff);

            _events.Update(diff);

            while (uint32 const eventId = _events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_CHECK_HOZEN_PARTY:
                        if (!CheckHozenParty())
                            _events.Repeat(7s);
                        break;
                    case EVENT_OOK_DONE_BOUNCERS:
                        if (GetBossState(DATA_OOK_OOK) == DONE)
                            ReleaseBouncers();
                        else
                            _events.Repeat(3s);
                        break;
                    case EVENT_HOPTALLUS_PRE_EVENT:
                        if (RunHoptallusPreEvent())
                            _events.Repeat(12s, 14s);
                        break;
                    default:
                        break;
                }
            }
        }

    private:
        bool IsHozenPartyOver() const
        {
            return GetPersistentData(PERSIST_HOZEN_SLAIN) >= HozenToWakeOokOok || GetBossState(DATA_OOK_OOK) == DONE;
        }

        // The alternate power bar of MoP: the aura's charges show the count.
        void UpdateBananaBar(Player* player) const
        {
            if (IsHozenPartyOver())
            {
                player->RemoveAurasDueToSpell(SPELL_BANANA_BAR);
                return;
            }

            if (!player->IsAlive())
                return;

            Aura* bar = player->GetAura(SPELL_BANANA_BAR);
            if (!bar)
                bar = player->AddAura(SPELL_BANANA_BAR, player);

            if (bar)
                bar->SetCharges(uint8(std::min<uint32>(GetPersistentData(PERSIST_HOZEN_SLAIN), HozenToWakeOokOok)));
        }

        void UpdateBananaBars() const
        {
            for (auto const& ref : instance->GetPlayers())
                if (Player* player = ref.GetSource())
                    UpdateBananaBar(player);
        }

        // Returns true once the party is over and Ook-Ook was woken up (or is done): the check stops.
        bool CheckHozenParty()
        {
            UpdateBananaBars();

            if (GetBossState(DATA_OOK_OOK) == DONE)
                return true;

            if (GetPersistentData(PERSIST_HOZEN_SLAIN) < HozenToWakeOokOok)
                return false;

            Creature* ookOok = GetCreature(DATA_OOK_OOK);
            if (!ookOok || !ookOok->IsAlive() || !ookOok->IsAIEnabled)
                return false;

            SetBossState(DATA_OOK_OOK, SPECIAL);
            ookOok->AI()->DoAction(ACTION_OOK_WAKE_UP);

            for (ObjectGuid const& guid : _partyAnimalGuids)
                if (Creature* hozen = instance->GetCreature(guid))
                    if (hozen->IsAlive() && hozen->IsAIEnabled)
                        hozen->AI()->DoAction(ACTION_PARTY_OVER);

            for (auto const& ref : instance->GetPlayers())
                if (Player* player = ref.GetSource())
                    if (player->IsAlive() && !player->IsGameMaster())
                        player->CombatStop(true);

            return true;
        }

        void ReleaseBouncers()
        {
            int32 number = 0;
            for (ObjectGuid const& guid : _bouncerGuids)
                if (Creature* bouncer = instance->GetCreature(guid))
                    if (bouncer->IsAlive() && bouncer->IsAIEnabled)
                        bouncer->AI()->DoAction(number++);
        }

        // Returns false once the pre-event is over.
        bool RunHoptallusPreEvent()
        {
            EncounterState const state = GetBossState(DATA_HOPTALLUS);
            if (_hoptallusIntroStarted || state == SPECIAL || state == IN_PROGRESS || state == DONE)
                return false;

            if (Creature* hoptallus = GetCreature(DATA_HOPTALLUS))
                if (hoptallus->IsAlive() && hoptallus->IsAIEnabled && !hoptallus->IsInCombat())
                    hoptallus->AI()->DoAction(ACTION_HOPTALLUS_PRE_EVENT);

            return true;
        }

        EventMap _events;
        std::vector<ObjectGuid> _partyAnimalGuids;
        std::vector<ObjectGuid> _bouncerGuids;
        bool _hoptallusIntroStarted = false;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_stormstout_brewery_InstanceMapScript(map);
    }
};

// 7998: the stairs behind the entrance portal. LoA bound it to 7755 or 7998 ("usually exit").
class at_stormstout_intro : public AreaTriggerScript
{
public:
    at_stormstout_intro() : AreaTriggerScript("at_stormstout_intro") { }

    bool OnTrigger(Player* player, AreaTrigger const* /*trigger*/) override
    {
        Creature* chen = GetClosestCreatureWithEntry(player, NPC_CHEN_STORMSTOUT, ChenIntroSearchRange);
        if (!chen || !chen->IsAIEnabled)
            return false;

        chen->AI()->DoAction(ACTION_CHEN_INTRO);
        return true;
    }
};

void AddSC_instance_stormstout_brewery_dc()
{
    new instance_stormstout_brewery();
    new at_stormstout_intro();
}
