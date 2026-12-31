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
 * Maw of Souls (map 1492): the instance.
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/MawofSouls/instance_maw_of_souls.cpp, MawSkjalCrew.h).
 * LegionCore is GPL-2.0-or-later.
 *
 *   go_mos_horn                        object 247041
 *   go_mos_portal                      object 267034
 *   go_mos_cache                       object 246036
 *
 * The way: the cliffs of Helheim with Ymiron, then the horn behind his throne calls the Naglfar. Aboard: the hold,
 * Harbaron on the stern, the upper deck with Skjal's crew, and a leap down to Helya's deck at the bow.
 *
 * DC deltas vs LegionCore:
 *   * The Naglfar stands still. In Legion it is a moving scene around a ship that does not move either; what is left
 *     out is the picture of its arrival. The horn sets everybody down in its hold.
 *   * Whoever comes back after a wipe enters on the cliffs. With Ymiron dead the ship takes him aboard at once, to the
 *     last place the group has reached; LegionCore had no way back but the horn at the far end of the cliffs.
 *   * Nobody drowns: who falls off the ship or the cliffs is set back.
 *   * Skjal's crew comes when Harbaron is dead. Who of them has been killed is saved, like the bosses.
 *   * Bots do not blow the horn and do not leap down to the bow. A bot whose human is on another part is set down
 *     beside the human; a group of bots alone goes on 20 seconds after the last fight of a part.
 */

#include "GameObjectAI.h"
#include "GameObjectScript.h"
#include "InstanceMapScript.h"
#include "PlayerMovementMgr.h"
#include "ScriptMgr.h"
#include "TemporarySummon.h"
#include "maw_of_souls_dc.h"
#include <array>
#include <unordered_map>
#include <unordered_set>

namespace MawOfSouls
{
DoorData const doorData[] =
{
    { GO_HARBARON_DOOR,      DATA_HARBARON, DOOR_TYPE_ROOM    },
    { GO_HARBARON_WALL,      DATA_HARBARON, DOOR_TYPE_PASSAGE },
    { GO_SKJAL_WALL,         DATA_SKJAL,    DOOR_TYPE_PASSAGE },
    { GO_SKJAL_FOG_LEFT,     DATA_SKJAL,    DOOR_TYPE_PASSAGE },
    { GO_SKJAL_FOG_RIGHT,    DATA_SKJAL,    DOOR_TYPE_PASSAGE },
    { 0,                     0,             DOOR_TYPE_ROOM    }
};

ObjectData const creatureData[] =
{
    { NPC_YMIRON,            DATA_YMIRON       },
    { NPC_HARBARON,          DATA_HARBARON     },
    { NPC_HELYA,             DATA_HELYA        },
    { NPC_SKJAL,             DATA_SKJAL        },
    { NPC_CAPTURED_VALKYR,   DATA_VALKYR       },
    { 0,                     0                 }
};

ObjectData const gameObjectData[] =
{
    { GO_HORN,               DATA_HORN         },
    { GO_HELYA_CHEST,        DATA_HELYA_CHEST  },
    { GO_HELYA_PORTAL,       DATA_HELYA_PORTAL },
    { 0,                     0                 }
};

struct CrewMember
{
    uint32 entry;
    Position home;
};

// Skjal's crew on the upper deck. One bit each in PERSISTENT_CREW, so the order must stay.
CrewMember const Crew[] =
{
    { NPC_HELARJAR_CHAMPION,    { 2906.68f, 752.27f, 538.55f, 4.72f } },
    { NPC_HELARJAR_CHAMPION,    { 2959.93f, 751.26f, 538.52f, 4.63f } },
    { NPC_HELARJAR_CHAMPION,    { 2916.09f, 807.88f, 535.81f, 4.66f } },
    { NPC_HELARJAR_CHAMPION,    { 2950.01f, 804.85f, 535.65f, 4.66f } },
    { NPC_SEACURSED_SWIFTBLADE, { 2923.85f, 771.78f, 538.59f, 4.53f } },
    { NPC_SEACURSED_SWIFTBLADE, { 2957.19f, 775.12f, 538.66f, 5.03f } },
    { NPC_SEACURSED_SWIFTBLADE, { 2923.93f, 838.52f, 536.17f, 4.66f } },
    { NPC_SEACURSED_SWIFTBLADE, { 2942.26f, 838.82f, 536.16f, 4.64f } },
    { NPC_HELARJAR_MISTCALLER,  { 2917.46f, 772.97f, 538.55f, 4.40f } },
    { NPC_HELARJAR_MISTCALLER,  { 2950.14f, 773.00f, 538.52f, 4.93f } },
    { NPC_HELARJAR_MISTCALLER,  { 2921.54f, 807.65f, 535.82f, 4.67f } },
    { NPC_HELARJAR_MISTCALLER,  { 2945.05f, 805.94f, 535.84f, 4.53f } },
    { NPC_SEACURSED_MISTMENDER, { 2911.42f, 775.00f, 538.55f, 4.43f } },
    { NPC_SEACURSED_MISTMENDER, { 2944.38f, 771.65f, 538.54f, 4.94f } },
    { NPC_SEACURSED_SOULKEEPER, { 2919.12f, 839.14f, 536.17f, 4.74f } },
    { NPC_SEACURSED_SOULKEEPER, { 2946.58f, 838.83f, 536.17f, 4.74f } }
};

uint8 const CrewCount = 16;

Position const SkjalPos         = { 2933.70f, 874.60f, 537.40f, 4.71f };
Position const OutsidePos       = { 3419.01f, 1988.64f, 15.54f, 2.97f };       // Stormheim, at the foot of the stairs
uint32 const MapBrokenIsles     = 1220;

Seconds const HelpInterval      = 2s;
Seconds const ShipArrival       = 2s;
uint32 const StrayTimeWithHuman = 6;            // seconds a bot stands on the wrong part before it is moved
uint32 const StrayTimeAlone     = 20;
float const CliffsLowestFloor   = 12.0f;
float const ShipLowestFloor     = 507.0f;       // the hatches of Helya's deck are the deepest place, at 510
}

using namespace MawOfSouls;

class instance_maw_of_souls : public InstanceMapScript
{
public:
    instance_maw_of_souls() : InstanceMapScript(MOSScriptName, MapMawOfSouls) { }

    struct instance_maw_of_souls_InstanceMapScript : public InstanceScript
    {
        instance_maw_of_souls_InstanceMapScript(Map* map) : InstanceScript(map)
        {
            SetHeaders(DataHeader);
            SetBossNumber(EncounterCount);
            SetPersistentDataCount(PERSISTENT_COUNT);
            LoadDoorData(doorData);
            LoadObjectData(creatureData, gameObjectData);

            scheduler.Schedule(HelpInterval, [this](TaskContext context)
            {
                CatchTheFallen();
                TakeAboard();
                CallTheCrew();
                HelpBots();
                context.Repeat();
            });
        }

        void OnCreatureCreate(Creature* creature) override
        {
            InstanceScript::OnCreatureCreate(creature);

            // The slaves of Ymiron's first words are gone when he is.
            if (creature->GetEntry() == NPC_RUNECARVER_INTRO && IsBossDone(DATA_YMIRON))
                creature->DespawnOrUnsummon(1ms, Seconds(7 * DAY));
            else if (creature->GetEntry() == NPC_CAPTURED_VALKYR && IsBossDone(DATA_HARBARON))
                creature->DespawnOrUnsummon(1ms, Seconds(7 * DAY));
        }

        void OnGameObjectCreate(GameObject* go) override
        {
            InstanceScript::OnGameObjectCreate(go);

            // The object is not in the map's store yet, so it is handed over instead of looked up.
            if (go->GetEntry() == GO_HORN)
                ShowHorn(go);
            else if (go->GetEntry() == GO_HELYA_CHEST || go->GetEntry() == GO_HELYA_PORTAL)
                ShowSpoils(go);
            else if (go->GetGoType() == GAMEOBJECT_TYPE_DOOR && go->GetPositionX() < ShipMaxX)
                for (uint8 i = 0; i < HatchCount; ++i)
                    if (go->GetExactDist(&HatchPos[i]) < 3.0f)
                        _hatches[i] = go->GetGUID();
        }

        void OnPlayerEnter(Player* player) override
        {
            InstanceScript::OnPlayerEnter(player);

            if (IsBossDone(DATA_YMIRON) && GetRegion(player) == REGION_CLIFFS)
                _arrivals.insert(player->GetGUID());
        }

        void OnPlayerLeave(Player* player) override
        {
            _arrivals.erase(player->GetGUID());
            InstanceScript::OnPlayerLeave(player);
        }

        void OnUnitDeath(Unit* unit) override
        {
            InstanceScript::OnUnitDeath(unit);

            auto const member = _crew.find(unit->GetGUID());
            if (member != _crew.end())
                StorePersistentData(PERSISTENT_CREW, GetPersistentData(PERSISTENT_CREW) | 1 << member->second);
        }

        bool SetBossState(uint32 type, EncounterState state) override
        {
            if (!InstanceScript::SetBossState(type, state))
                return false;

            if (state != DONE)
                return true;

            if (type == DATA_YMIRON)
                ShowHorn(GetGameObject(DATA_HORN));
            else if (type == DATA_HARBARON)
                FreeTheValkyr();
            else if (type == DATA_HELYA)
            {
                ShowSpoils(GetGameObject(DATA_HELYA_CHEST));
                ShowSpoils(GetGameObject(DATA_HELYA_PORTAL));
            }

            return true;
        }

        void SetData(uint32 type, uint32 /*data*/) override
        {
            if (type != DATA_BLOW_HORN || _isShipComing || !IsBossDone(DATA_YMIRON))
                return;

            _isShipComing = true;
            scheduler.Schedule(ShipArrival, [this](TaskContext /*context*/)
            {
                _isShipComing = false;
                for (Player* player : LivingPlayers(instance))
                    if (GetRegion(player) == REGION_CLIFFS && !player->GetMovementMgr().IsBeingTeleported())
                        MoveTo(player, ShipPos());
            });
        }

        ObjectGuid GetGuidData(uint32 type) const override
        {
            if (type >= DATA_HATCH && type < uint32(DATA_HATCH) + HatchCount)
                return _hatches[type - DATA_HATCH];

            return InstanceScript::GetGuidData(type);
        }

    private:
        // The horn can be blown when the king is dead.
        void ShowHorn(GameObject* horn)
        {
            if (!horn)
                return;

            if (IsBossDone(DATA_YMIRON))
                horn->RemoveGameObjectFlag(GO_FLAG_NOT_SELECTABLE);
            else
                horn->SetGameObjectFlag(GO_FLAG_NOT_SELECTABLE);
        }

        void ShowSpoils(GameObject* go)
        {
            if (!go || go->isSpawned() || !IsBossDone(DATA_HELYA))
                return;

            if (go->GetEntry() == GO_HELYA_PORTAL || !GetPersistentData(PERSISTENT_HELYA_CHEST))
                go->SetRespawnTime(7 * DAY);
        }

        void FreeTheValkyr()
        {
            if (Creature* valkyr = GetCreature(DATA_VALKYR))
            {
                SayIfText(valkyr, 2);
                valkyr->DespawnOrUnsummon(5s, Seconds(7 * DAY));
            }
        }

        // The last place on the ship the group has reached.
        Position const& ShipPos() const
        {
            if (IsBossDone(DATA_SKJAL))
                return BowPos;
            if (IsBossDone(DATA_HARBARON) || GetBossState(DATA_HARBARON) == IN_PROGRESS)
                return TopPos;
            return HoldPos;
        }

        static void MoveTo(Player* player, Position const& place)
        {
            player->NearTeleportTo(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ() + 0.5f,
                place.GetOrientation());
        }

        void CatchTheFallen()
        {
            for (Player* player : LivingPlayers(instance))
            {
                if (player->GetMovementMgr().IsBeingTeleported())
                    continue;

                if (GetRegion(player) == REGION_CLIFFS)
                {
                    if (player->GetPositionZ() < CliffsLowestFloor)
                        MoveTo(player, EntrancePos);
                }
                else if (player->GetPositionZ() < ShipLowestFloor)
                    MoveTo(player, ShipPos());
            }
        }

        // Who enters while Ymiron is dead is taken to the ship, but not into a fight that has begun without him.
        void TakeAboard()
        {
            if (_arrivals.empty() || IsEncounterInProgress())
                return;

            for (Player* player : LivingPlayers(instance))
                if (_arrivals.count(player->GetGUID()) && !player->GetMovementMgr().IsBeingTeleported())
                {
                    _arrivals.erase(player->GetGUID());
                    if (GetRegion(player) == REGION_CLIFFS)
                        MoveTo(player, ShipPos());
                }
        }

        void CallTheCrew()
        {
            if (_isCrewCalled || !IsBossDone(DATA_HARBARON) || IsBossDone(DATA_SKJAL))
                return;

            bool isSomebodyAboard = false;
            for (Player* player : LivingPlayers(instance))
                if (GetRegion(player) != REGION_CLIFFS)
                    isSomebodyAboard = true;

            if (!isSomebodyAboard)
                return;

            _isCrewCalled = true;
            instance->SummonCreature(NPC_SKJAL, SkjalPos);
            for (uint8 i = 0; i < CrewCount; ++i)
            {
                if (GetPersistentData(PERSISTENT_CREW) & 1 << i)
                    continue;

                if (Creature* member = instance->SummonCreature(Crew[i].entry, Crew[i].home))
                    _crew[member->GetGUID()] = i;
            }
        }

        void HelpBots()
        {
            if (IsEncounterInProgress())
            {
                _strayTime.clear();
                _aloneTime = 0;
                return;
            }

            std::vector<Player*> const players = LivingPlayers(instance);
            Player const* leader = nullptr;
            bool isBusy = players.empty();
            for (Player* player : players)
            {
                if (!leader && !IsBot(player) && !player->IsFalling() && !player->GetMovementMgr().IsBeingTeleported()
                    && !_arrivals.count(player->GetGUID()))
                    leader = player;
                if (player->IsInCombat() || player->GetMovementMgr().IsBeingTeleported())
                    isBusy = true;
            }

            if (leader)
            {
                _aloneTime = 0;
                FollowTheHuman(players, leader);
            }
            else if (!HasHuman(instance))
                GoOnAlone(players, isBusy);
        }

        void FollowTheHuman(std::vector<Player*> const& players, Player const* leader)
        {
            for (Player* player : players)
            {
                if (!IsBot(player))
                    continue;

                bool const isStray = GetRegion(player) != GetRegion(leader) && !player->IsInCombat()
                    && !player->GetMovementMgr().IsBeingTeleported();
                uint32& time = _strayTime[player->GetGUID()];
                time = isStray ? time + uint32(HelpInterval.count()) : 0;
                if (time < StrayTimeWithHuman)
                    continue;

                time = 0;
                MoveTo(player, leader->GetPosition());
            }
        }

        // The ship comes when Ymiron is dead, the leap to Helya's deck when Skjal is dead.
        void GoOnAlone(std::vector<Player*> const& players, bool isBusy)
        {
            _strayTime.clear();

            MOSRegions region = REGION_CLIFFS;
            if (IsBossDone(DATA_SKJAL))
                region = REGION_BOW;
            else if (IsBossDone(DATA_YMIRON))
                region = REGION_SHIP;

            std::vector<Player*> strays;
            for (Player* player : players)
                if (GetRegion(player) != region)
                    strays.push_back(player);

            _aloneTime = isBusy || strays.empty() ? 0 : _aloneTime + uint32(HelpInterval.count());
            if (_aloneTime < StrayTimeAlone)
                return;

            _aloneTime = 0;
            for (Player* player : strays)
                MoveTo(player, region == REGION_CLIFFS ? EntrancePos : ShipPos());
        }

        std::array<ObjectGuid, HatchCount> _hatches;
        std::unordered_map<ObjectGuid, uint8> _crew;
        std::unordered_map<ObjectGuid, uint32> _strayTime;
        std::unordered_set<ObjectGuid> _arrivals;
        uint32 _aloneTime = 0;
        bool _isCrewCalled = false;
        bool _isShipComing = false;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_maw_of_souls_InstanceMapScript(map);
    }
};

// 247041 - Echoing Horn of the Damned: it calls the Naglfar.
struct go_mos_horn : public GameObjectAI
{
    go_mos_horn(GameObject* go) : GameObjectAI(go) { }

    bool GossipHello(Player* player, bool reportUse) override
    {
        if (reportUse)
            return false;

        if (!player->IsInCombat())
            if (InstanceScript* instance = me->GetInstanceScript())
                instance->SetData(DATA_BLOW_HORN, 0);

        return true;
    }
};

// 267034 - Portal to Stormheim: the way out behind Helya. Legion's spell 241140 is not needed.
struct go_mos_portal : public GameObjectAI
{
    go_mos_portal(GameObject* go) : GameObjectAI(go) { }

    bool GossipHello(Player* player, bool reportUse) override
    {
        if (reportUse)
            return false;

        if (!player->IsInCombat())
            player->GetMovementMgr().TeleportTo(MapBrokenIsles, OutsidePos.GetPositionX(), OutsidePos.GetPositionY(),
                OutsidePos.GetPositionZ(), OutsidePos.GetOrientation());

        return true;
    }
};

// 246036 - Waterlogged Cache of Ancient Relics: Helya's chest remembers that it has been emptied.
struct go_mos_cache : public GameObjectAI
{
    go_mos_cache(GameObject* go) : GameObjectAI(go) { }

    void OnStateChanged(uint32 state, Unit* /*unit*/) override
    {
        if (state != GO_JUST_DEACTIVATED)
            return;

        if (InstanceScript* instance = me->GetInstanceScript())
            instance->StorePersistentData(PERSISTENT_HELYA_CHEST, 1);
    }
};

void AddSC_instance_maw_of_souls_dc()
{
    new instance_maw_of_souls();
    RegisterGameObjectAI(go_mos_horn);
    RegisterGameObjectAI(go_mos_portal);
    RegisterGameObjectAI(go_mos_cache);
}
