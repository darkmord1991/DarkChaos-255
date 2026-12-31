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
 * Trial of Valor (map 1648) instance script.
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/TrialOfValor/instance_trial_of_valor.cpp at 9fa16d1ff) and
 * ArgusCore 7.3.5 (src/server/scripts/BrokenIsles/TrialOfValor/instance_trial_of_valor.cpp at aba56ec9). Both are
 * GPL-2.0-or-later.
 *
 *   instance_trial_of_valor map 1648
 *   npc_victory_odyn_tov   creature 116760
 *
 * What it does. The raid has three parts that no path connects: Odyn's hall, the shore of Helheim, Helya's isle. Odyn's
 * gossip leads from the first to the second (boss_odyn_tov), a mist from the second to the third and back (here). The
 * Kvaldir around Helya have to die before she can be fought. Who has won meets the Valarjar.
 *
 * DC deltas vs LegionCore:
 *   * No conversations, scenes and Mythic achievement. The mist is a check of places, not an area trigger.
 *   * Every state is worked out from the boss states and two saved flags, so a reload of the instance needs no delayed
 *     events. Who of the Kvaldir is alive is looked up, not counted.
 *   * Who comes back into the raid after Odyn's chest is empty arrives where the raid goes on.
 *   * Bots do not click, swim or jump: they go along with the first player who uses a way, and nothing drowns them.
 */

#include "Creature.h"
#include "GameObject.h"
#include "InstanceMapScript.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerMovementMgr.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "TaskScheduler.h"
#include "trial_of_valor_dc.h"
#include <array>

using namespace TrialOfValor;
using namespace DCTrialOfValor;

namespace
{
enum TOVInstanceSpells
{
    SPELL_DARK_WATERS               = 230197        // 15 percent of the health a second, for swimmers
};

ObjectData const creatureData[] =
{
    { NPC_ODYN,    DATA_ODYN    },
    { NPC_HYMDALL, DATA_HYMDALL },
    { NPC_HYRJA,   DATA_HYRJA   },
    { NPC_GUARM,   DATA_GUARM   },
    { NPC_HELYA,   DATA_HELYA   },
    { 0,           0            }
};

// One chest per difficulty; only the running one is spawned.
ObjectData const gameObjectData[] =
{
    { GO_ODYN_CHEST_10,  DATA_ODYN_CHEST  },
    { GO_ODYN_CHEST_25,  DATA_ODYN_CHEST  },
    { GO_ODYN_CHEST_10H, DATA_ODYN_CHEST  },
    { GO_ODYN_CHEST_25H, DATA_ODYN_CHEST  },
    { GO_RUNE_GREEN,     DATA_RUNE_GREEN  },
    { GO_RUNE_BLUE,      DATA_RUNE_BLUE   },
    { GO_RUNE_YELLOW,    DATA_RUNE_YELLOW },
    { GO_RUNE_ORANGE,    DATA_RUNE_ORANGE },
    { GO_RUNE_PURPLE,    DATA_RUNE_PURPLE },
    { 0,                 0                }
};

DoorData const doorData[] =
{
    { GO_ODYN_DOOR,        DATA_ODYN,  DOOR_TYPE_ROOM    },
    { GO_GUARM_DOOR_FRONT, DATA_GUARM, DOOR_TYPE_ROOM    },
    { GO_GUARM_DOOR_BACK,  DATA_GUARM, DOOR_TYPE_PASSAGE },
    { 0,                   0,          DOOR_TYPE_ROOM    }
};

// States of the fights nobody may carry out of the raid.
std::array<uint32, 27> const RaidStates =
{
    228932,     // Stormforged Spear
    228918,     // Stormforged Spear, the wait
    227807,     // Storm of Justice
    228686,     // Cleansing Flame
    228007,     // Dancing Blade
    227781,     // Glowing Fragment
    228029,     // Expel Light
    228270,     // Shield of Light, the mark
    227500,     // Branded, five colours
    227499,
    227498,
    227491,
    227490,
    228758,     // Fiery Phlegm
    228768,     // Salty Spittle
    228769,     // Dark Discharge
    228253,     // Shadow Lick
    228248,     // Frost Lick
    227982,     // Bilewater Redox
    227998,     // Bilewater Corrosion
    228054,     // Taint of the Sea
    229119,     // Orb of Corruption, the mark
    230267,     // Orb of Corrosion, the mark
    193367,     // Fetid Rot
    232488,     // Dark Hatred
    232450,     // Corrupted Axion
    230197      // Dark Waters
};

struct Actor
{
    uint32 entry;
    Position place;
};

// The Valarjar who come down to the raid when Odyn has yielded, and those who come when Helya is dead.
std::array<Actor, 4> const OdynActors =
{{
    { 116270, { 2417.55f, 548.087f, 749.078f, 5.21375f } },
    { 116268, { 2417.54f, 510.002f, 749.078f, 1.09311f } },
    { 116269, { 2409.18f, 539.234f, 749.078f, 5.70767f } },
    { 116271, { 2409.47f, 517.804f, 749.078f, 0.492901f } }
}};

std::array<Actor, 9> const HelyaActors =
{{
    { NPC_VICTORY_ODYN,     { 498.5955f, 640.2118f, 1.8432f, 1.167363f } },
    { NPC_VICTORY_HYMDALL,  { 485.639f, 644.747f, 1.92648f, 1.16736f } },
    { NPC_VICTORY_SERAPH_1, { 555.688f, 650.215f, 24.2717f, 5.14957f } },
    { NPC_VICTORY_SERAPH_1, { 542.759f, 600.101f, 24.4042f, 0.444993f } },
    { NPC_VICTORY_EYIR,     { 519.887f, 630.771f, 19.2822f, 1.52475f } },
    { NPC_VICTORY_HYRJA,    { 538.222f, 618.411f, 28.9495f, 1.95377f } },
    { NPC_VICTORY_SERAPH_2, { 463.908f, 664.0347f, 5.285385f, 0.35242f } },
    { NPC_VICTORY_SERAPH_2, { 467.6684f, 656.8646f, 5.112077f, 0.489215f } },
    { NPC_VICTORY_SERAPH_2, { 458.8663f, 671.7118f, 9.075208f, 0.207866f } }
}};

Seconds const ChestTime             = 7 * 24h;
Position const MistFarPos           = { 332.67f, 340.431f, 24.73f, 0.72f };     // the mist on the side of Helya's isle
float const MistRadius              = 5.0f;
float const HallFloor               = 600.0f;                                   // Odyn's hall floats high in the sky
uint32 const GossipMenuLeave        = 20849;
uint32 const GossipOptionLeave      = 1;

// The part of the raid a place lies in.
bool IsInHallPart(Position const& place) { return place.GetPositionX() > 2000.0f && place.GetPositionY() < 2000.0f; }
bool IsOnFirstShore(Position const& place) { return place.GetPositionX() > 2000.0f && place.GetPositionY() > 4000.0f; }
bool IsOnHelyaIsle(Position const& place) { return place.GetPositionX() < 2000.0f && place.GetPositionY() < 2000.0f; }

bool IsHelyaGuard(uint32 entry)
{
    switch (entry)
    {
        case NPC_KVALDIR_REEFCALLER:
        case NPC_ANCIENT_BONETHRALL:
        case NPC_ROTSOUL_GIANT:
        case NPC_KVALDIR_CORAL_MAIDEN:
        case NPC_KVALDIR_TIDE_WITCH:
        case NPC_DARK_SERAPH:
        case NPC_DEEPBRINE_MONSTROSITY:
            return true;
        default:
            return false;
    }
}
}

class instance_trial_of_valor : public InstanceMapScript
{
public:
    instance_trial_of_valor() : InstanceMapScript(TOVScriptName, MapTrialOfValor) { }

    struct instance_trial_of_valor_InstanceMapScript : public InstanceScript
    {
        instance_trial_of_valor_InstanceMapScript(Map* map) : InstanceScript(map)
        {
            SetHeaders(DataHeader);
            SetBossNumber(EncounterCount);
            SetPersistentDataCount(PERSIST_DATA_COUNT);
            LoadObjectData(creatureData, gameObjectData);
            LoadDoorData(doorData);

            scheduler.Schedule(1s, [this](TaskContext context)
            {
                WatchPlaces();
                context.Repeat(1s);
            });
        }

        void OnPlayerEnter(Player* player) override
        {
            InstanceScript::OnPlayerEnter(player);

            // After a crash the states of the last fight are still in the character's save.
            RemoveRaidStates(player);
            scheduler.Schedule(2s, [this, guid = player->GetGUID()](TaskContext const& /*context*/)
            {
                // If the last guard died while the instance went down, the flag of his group was not saved.
                CheckGuards();
                ShowVictories();
                if (Player* newcomer = ObjectAccessor::GetPlayer(instance, guid))
                    SendOn(newcomer);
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
                case NPC_VALARJAR_MYSTIC:
                case NPC_VALARJAR_THUNDERCALLER:
                case NPC_STORMFORGED_SENTINEL:
                case NPC_VALARJAR_CHAMPION:
                    // They fight in the Halls of Valor. Here they only watch.
                    creature->SetReactState(REACT_PASSIVE);
                    creature->SetFaction(FACTION_FRIENDLY);
                    creature->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                    break;
                default:
                    if (IsHelyaGuard(creature->GetEntry()) && !creature->IsSummon()
                        && creature->GetHomePosition().GetExactDist2d(&HelyaHomePos) < HelyaGuardRadius)
                        _guards.insert(creature->GetGUID());
                    break;
            }
        }

        void OnGameObjectCreate(GameObject* go) override
        {
            InstanceScript::OnGameObjectCreate(go);

            if (go->GetEntry() == GO_LIGHT_RAY_1 || go->GetEntry() == GO_LIGHT_RAY_2)
                _rays.insert(go->GetGUID());
        }

        void OnUnitDeath(Unit* unit) override
        {
            InstanceScript::OnUnitDeath(unit);

            if (_guards.contains(unit->GetGUID()))
                CheckGuards();
        }

        bool SetBossState(uint32 type, EncounterState state) override
        {
            if (!InstanceScript::SetBossState(type, state))
                return false;

            if (state != DONE)
                return true;

            if (type == DATA_ODYN)
                DoRespawnGameObject(GetObjectGuid(DATA_ODYN_CHEST), uint32(ChestTime.count()));

            // The dead stay a moment alone with the raid before anybody comes.
            scheduler.Schedule(8s, [this](TaskContext const& /*context*/) { ShowVictories(); });
            return true;
        }

        bool CheckRequiredBosses(uint32 bossId, Player const* player) const override
        {
            if (_SkipCheckRequiredBosses(player))
                return true;

            return bossId == DATA_ODYN || GetBossState(bossId - 1) == DONE;
        }

        uint32 GetData(uint32 type) const override
        {
            switch (type)
            {
                case DATA_GREETING:
                    return GetPersistentData(PERSIST_GREETING) ? DONE : NOT_STARTED;
                case DATA_HELYA_GUARDS:
                    return GetPersistentData(PERSIST_HELYA_GUARDS) ? DONE : NOT_STARTED;
                default:
                    return 0;
            }
        }

        void SetData(uint32 type, uint32 data) override
        {
            if (type != DATA_GREETING || data != DONE || GetPersistentData(PERSIST_GREETING))
                return;

            StorePersistentData(PERSIST_GREETING, 1);
            for (uint32 lieutenant : { DATA_HYMDALL, DATA_HYRJA })
                SendAction(GetCreature(lieutenant), ACTION_FREE);
        }

    private:
        static void RemoveRaidStates(Player* player)
        {
            for (uint32 spellId : RaidStates)
                RemoveAuraFor(player, spellId);
        }

        // True when the guards are there and nobody of them lives. The corpses stay in the map as dead creatures.
        void CheckGuards()
        {
            if (GetData(DATA_HELYA_GUARDS) == DONE || _guards.empty())
                return;

            for (ObjectGuid const& guid : _guards)
                if (Creature* guard = instance->GetCreature(guid))
                    if (guard->IsAlive())
                        return;

            StorePersistentData(PERSIST_HELYA_GUARDS, 1);
            SendAction(GetCreature(DATA_HELYA), ACTION_FREE);
        }

        // The Valarjar of a victory, once per map: also when the instance is loaded again after it.
        void ShowVictories()
        {
            if (IsBossDone(DATA_ODYN) && !_odynActors)
            {
                _odynActors = true;
                for (Actor const& actor : OdynActors)
                    Summon(actor);
            }

            if (IsBossDone(DATA_HELYA) && !_helyaActors)
            {
                _helyaActors = true;
                for (Actor const& actor : HelyaActors)
                    Summon(actor);
                for (ObjectGuid const& guid : _rays)
                    DoRespawnGameObject(guid, uint32(ChestTime.count()));
            }
        }

        void Summon(Actor const& actor)
        {
            Creature* creature = instance->SummonCreature(actor.entry, actor.place);
            if (!creature)
                return;

            creature->SetReactState(REACT_PASSIVE);
            creature->SetFaction(FACTION_FRIENDLY);
            // The seraphs hover over the isle.
            if (actor.place.GetPositionZ() < 100.0f && actor.place.GetPositionZ() > 15.0f)
                creature->SetDisableGravity(true);
        }

        // The way into the raid ends in front of Odyn's hall. Who comes back later goes on where the raid is, unless
        // there still lies something in Odyn's chest.
        void SendOn(Player* player)
        {
            if (!IsBossDone(DATA_ODYN) || player->IsGameMaster() || !player->IsWithinDist2d(&EntrancePos, 60.0f))
                return;

            GameObject* chest = instance->GetGameObject(GetObjectGuid(DATA_ODYN_CHEST));
            if (chest && chest->isSpawned())
                return;

            BringTo(player, IsBossDone(DATA_GUARM) ? ThroneShorePos : HelheimPos);
        }

        void WatchPlaces()
        {
            std::vector<Player*> const players = GetFighters(instance, EntrancePos);
            bool resting = !IsEncounterInProgress();
            for (Player* player : players)
            {
                resting &= !player->IsInCombat();
                if (player->GetMovementMgr().IsBeingTeleported())
                    continue;

                if (IsInHallPart(player->GetPosition()))
                    WatchFall(player);
                else
                    WatchWater(player);
            }

            // The mist. Only a player at a keyboard opens it; the bots around follow.
            for (Player* player : players)
            {
                if (IsBot(player) || player->IsInCombat() || !IsBossDone(DATA_ODYN))
                    continue;

                if (player->IsWithinDist2d(&MistPos, MistRadius))
                    Cross(player, ThroneShorePos);
                else if (player->IsWithinDist2d(&MistFarPos, MistRadius))
                    Cross(player, MistBackPos);
            }

            LeadBots(players, resting);
        }

        static void Cross(Player* player, Position const& place)
        {
            BringBots(player, place);
            BringTo(player, place);
        }

        // Nobody survives a fall from the hall. A bot comes back to its middle.
        static void WatchFall(Player* player)
        {
            if (player->GetPositionZ() > HallFloor)
                return;

            if (IsBot(player))
                BringTo(player, OdynRoomCenter);
            else
                player->EnvironmentalDamage(DAMAGE_FALL_TO_VOID, player->GetMaxHealth());
        }

        static void WatchWater(Player* player)
        {
            if (!player->IsInWater())
                return;

            if (!IsBot(player))
                HoldAura(player, player, SPELL_DARK_WATERS, 1500ms);
            else if (IsOnFirstShore(player->GetPosition()))
                BringTo(player, MistBackPos);
            else if (player->IsWithinDist2d(&HelyaHomePos, 200.0f))
                BringTo(player, HelyaActors.front().place);
            else
                BringTo(player, ThroneShorePos);
        }

        // A raid without any player at a keyboard: a minute after the fight it goes to Helya's isle by itself.
        void LeadBots(std::vector<Player*> const& players, bool resting)
        {
            if (!resting || players.empty() || !IsBossDone(DATA_ODYN) || !IsRaidOfBots(instance)
                || std::ranges::all_of(players, [](Player* player) { return IsOnHelyaIsle(player->GetPosition()); }))
            {
                _botSeconds = 0;
                return;
            }

            if (++_botSeconds < 60)
                return;

            _botSeconds = 0;
            for (Player* player : players)
                if (!IsOnHelyaIsle(player->GetPosition()))
                    BringTo(player, ThroneShorePos, 6.0f);
        }

        GuidSet _guards;
        GuidSet _rays;
        uint32 _botSeconds = 0;
        bool _odynActors = false;
        bool _helyaActors = false;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_trial_of_valor_InstanceMapScript(map);
    }
};

// Odyn at the end of the raid: his second choice leads out to Stormheim.
struct npc_victory_odyn_tov : public ScriptedAI
{
    npc_victory_odyn_tov(Creature* creature) : ScriptedAI(creature) { }

    void sGossipSelect(Player* player, uint32 menuId, uint32 option) override
    {
        if (menuId != GossipMenuLeave || option != GossipOptionLeave)
            return;

        CloseGossipMenuFor(player);
        player->GetMovementMgr().TeleportTo(MapBrokenIsles, StormheimPos.GetPositionX(), StormheimPos.GetPositionY(),
            StormheimPos.GetPositionZ(), StormheimPos.GetOrientation());
    }

    void UpdateAI(uint32 /*diff*/) override { }
};

void AddSC_instance_trial_of_valor_dc()
{
    new instance_trial_of_valor();
    RegisterTOVCreatureAI(npc_victory_odyn_tov);
}
