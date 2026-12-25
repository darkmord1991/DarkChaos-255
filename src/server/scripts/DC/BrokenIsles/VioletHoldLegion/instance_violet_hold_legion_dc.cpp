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
 * Assault on Violet Hold (map 1544): the instance script and its event.
 *
 * Follows instance_violet_hold_legion.cpp of LegionCore Reforged (GPL-2.0-or-later like its bases).
 *
 *   instance_violet_hold_legion        map 1544
 *
 * The run: Sinclari's guards hold the hall against small groups of demons. When the group is ready the guards leave and
 * the main door shuts. Three times portals open, then a prisoner comes out: two of the six lesser ones, drawn for this
 * run, and Sael'orn or Fel Lord Betrug at the end. A step ends when 75 points of invaders are dead: a portal keeper or
 * guardian counts 15, one of an elite squad 5, the small ones that run to the door 1. In the last step 50 points and
 * Lord Malgath with 25.
 *
 * DC deltas vs Reforged:
 *   * One script holds the whole event and looks at it once a second. There portals, trash and Sinclari each kept a
 *     part of it, and a creature that was gone without a death stopped the run.
 *   * No step can hang: a keeper that nobody reaches walks to the door after two minutes and is taken off after four,
 *     with its points; a boss that stands about goes for the group; an attempt ends when everybody is dead for eight
 *     seconds or the door has fallen, and then the hall is as before the start, only the finished bosses stay done.
 *   * The drawn bosses are saved, so a run goes on with the same ones after a restart. The event itself is not saved:
 *     after a restart the door is open and Sinclari can be asked again.
 *   * A group of bots without a player starts the event by itself and the invaders go for it at once.
 *   * The seal loses one percent for each invader at the door every three seconds, three at most.
 *   * No scenario, criteria or conversations. The bar of the door's seal is told by messages.
 */

#include "Containers.h"
#include "Creature.h"
#include "CreatureAI.h"
#include "GameObject.h"
#include "Group.h"
#include "InstanceMapScript.h"
#include "InstanceScript.h"
#include "LFGMgr.h"
#include "Map.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "violet_hold_legion_dc.h"
#include <algorithm>

using namespace VioletHoldLegion;

namespace
{
ObjectData const creatureData[] =
{
    { NPC_SHIVERMAW,   DATA_SHIVERMAW   },
    { NPC_KAAHRJ,      DATA_KAAHRJ      },
    { NPC_MILLIFICENT, DATA_MILLIFICENT },
    { NPC_FESTERFACE,  DATA_FESTERFACE  },
    { NPC_SAELORN,     DATA_SAELORN     },
    { NPC_ANUBESSET,   DATA_ANUBESSET   },
    { NPC_THALENA,     DATA_THALENA     },
    { NPC_BETRUG,      DATA_BETRUG      },
    { NPC_SINCLARI,    DATA_SINCLARI    },
    { 0,               0                }
};

ObjectData const gameObjectData[] =
{
    { GO_MAIN_DOOR,        DATA_MAIN_DOOR                    },
    { GO_CELL_SHIVERMAW,   DATA_CELL_DOOR + DATA_SHIVERMAW   },
    { GO_CELL_KAAHRJ,      DATA_CELL_DOOR + DATA_KAAHRJ      },
    { GO_CELL_MILLIFICENT, DATA_CELL_DOOR + DATA_MILLIFICENT },
    { GO_CELL_FESTERFACE,  DATA_CELL_DOOR + DATA_FESTERFACE  },
    { GO_CELL_SAELORN,     DATA_CELL_DOOR + DATA_SAELORN     },
    { GO_CELL_ANUBESSET,   DATA_CELL_DOOR + DATA_ANUBESSET   },
    { GO_CELL_THALENA,     DATA_CELL_DOOR + DATA_THALENA     },
    { 0,                   0                                 }
};

uint32 const EVENT_ACTIVATE_CRYSTAL     = 20001;    // the stock crystal's spell 57804 sends it
uint32 const LFG_DUNGEON_NORMAL         = 1208;
uint32 const LFG_DUNGEON_HEROIC         = 1209;

enum TaskGroups
{
    GROUP_EVENT                         = 1
};

enum SinclariTexts
{
    SAY_SINCLARI_RETREAT                = 0,
    SAY_SINCLARI_DOOR                   = 1,
    EMOTE_KEEPER                        = 2,
    EMOTE_ELITE                         = 3,
    EMOTE_GUARDIAN                      = 4
};

enum MalgathTexts
{
    SAY_MALGATH_FACELESS                = 0,
    SAY_MALGATH_CRYPT_LORD              = 1,
    SAY_MALGATH_FIGHT                   = 2,
    SAY_MALGATH_ANY                     = 3
};

uint32 const PointsKeeper               = 15;
uint32 const PointsElite                = 5;
uint32 const PointsInvader              = 1;
uint32 const PointsMalgath              = 25;
int32 const PointsOfAStep               = 75;

uint32 const PortalInterval             = 90;       // seconds between two portals
uint32 const PortalAfterClose           = 5;
uint32 const WaveInterval               = 20;
uint32 const InvadersAlive              = 12;
uint32 const IdleMarch                  = 120;      // a keeper that nobody fights walks to the door
uint32 const IdleGone                   = 240;
uint32 const AgeGone                    = 420;
uint32 const WipeSeconds                = 8;
uint32 const BotStartSeconds            = 20;
uint32 const IntroInterval              = 20;

std::array<Position, 5> const PortalPlaces =
{{
    { 4682.28f, 4013.68f, 91.80f, 3.14f },
    { 4653.47f, 4041.61f, 78.08f, 3.74f },
    { 4636.86f, 3963.92f, 87.05f, 2.05f },
    { 4623.71f, 4060.67f, 82.72f, 4.76f },
    { 4604.43f, 3980.73f, 78.04f, 1.10f }
}};

std::array<Position, 3> const IntroPortalPlaces =
{{
    { 4663.58f, 4014.96f, 82.72f, 3.14f },
    { 4667.05f, 3981.97f, 70.02f, 2.36f },
    { 4667.37f, 4058.25f, 86.54f, 3.92f }
}};

Position const MalgathInTheAir          = { 4637.53f, 4016.16f, 98.52f, 3.14f };
Position const MalgathFightSpot         = { 4663.58f, 4014.95f, 82.72f, 3.01f };
Position const ArrivalSpot              = { 4581.61f, 3993.07f, 83.49f, 1.13f };

std::array<uint32, 4> const KeeperEntries =
    {{ NPC_KEEPER_AXE, NPC_GUARDIAN_SOULS, NPC_KEEPER_DREADLORD, NPC_GUARDIAN_EYES }};
std::array<uint32, 4> const EliteEntries =
    {{ NPC_EREDAR_SHADOW_MENDER, NPC_BLAZING_INFERNAL, NPC_INFILTRATOR_ASSASSIN, NPC_WRATHLORD_BULWARK }};
std::array<uint32, 4> const InvaderEntries =
    {{ NPC_FELGUARD_DESTROYER, NPC_FELSTALKER_RAVENER, NPC_EREDAR_INVADER, NPC_SHADOW_COUNCIL_WARLOCK }};
std::array<uint32, 4> const IntroEntries =
    {{ NPC_INTRO_RAVENER, NPC_INTRO_INVADER, NPC_INTRO_DESTROYER, NPC_INTRO_INFILTRATOR }};
std::array<uint32, 6> const LesserBosses =
    {{ DATA_SHIVERMAW, DATA_KAAHRJ, DATA_MILLIFICENT, DATA_FESTERFACE, DATA_ANUBESSET, DATA_THALENA }};

enum Phases : uint8
{
    PHASE_WAITING,          // before the start, after a wipe and after the last boss
    PHASE_RETREAT,          // the guards leave
    PHASE_PORTALS,
    PHASE_MALGATH,
    PHASE_RELEASE,          // the cell is about to open
    PHASE_BOSS,
    PHASE_PAUSE             // between two steps
};

struct Portal
{
    ObjectGuid Guid;
    uint8 Place = 0;
    bool Elite = false;
    bool Opened = false;                // its keeper or squad has come out
    uint32 Age = 0;
    uint32 NextWave = 0;
    std::vector<ObjectGuid> Masters;    // the portal closes when they are dead
};

struct Invader
{
    ObjectGuid Guid;
    uint32 Points = 0;
    uint32 Age = 0;
    uint32 Idle = 0;
};
}

class instance_violet_hold_legion : public InstanceMapScript
{
public:
    instance_violet_hold_legion() : InstanceMapScript(VHLScriptName, MapVioletHoldLegion) { }

    struct instance_violet_hold_legion_InstanceMapScript : public InstanceScript
    {
        instance_violet_hold_legion_InstanceMapScript(Map* map) : InstanceScript(map)
        {
            SetHeaders(DataHeader);
            SetBossNumber(EncounterCount);
            SetPersistentDataCount(PERSIST_DATA_COUNT);
            LoadObjectData(creatureData, gameObjectData);

            scheduler.Schedule(1s, [this](TaskContext context)
            {
                Tick();
                context.Repeat();
            });
        }

        void OnCreatureCreate(Creature* creature) override
        {
            InstanceScript::OnCreatureCreate(creature);

            if (creature->GetEntry() == NPC_GUARD)
                _guards.push_back(creature->GetGUID());
        }

        void OnGameObjectCreate(GameObject* go) override
        {
            InstanceScript::OnGameObjectCreate(go);

            // The object is not in the map's store yet, so it is handed over instead of looked up.
            switch (go->GetEntry())
            {
                case GO_MAIN_DOOR:
                    HandleGameObject(ObjectGuid::Empty, !IsDoorShut(), go);
                    break;
                case GO_ACTIVATION_CRYSTAL:
                    _crystals.push_back(go->GetGUID());
                    break;
                default:
                    for (ObjectData const* data = gameObjectData; data->entry; ++data)
                        if (data->entry == go->GetEntry() && data->type >= DATA_CELL_DOOR)
                            HandleGameObject(ObjectGuid::Empty, IsCellOpen(data->type - DATA_CELL_DOOR), go);
                    break;
            }
        }

        void OnPlayerLeave(Player* player) override
        {
            InstanceScript::OnPlayerLeave(player);

            // Areas of a fight hold their auras for one or two seconds; Thal'ena's gift has no end of its own.
            player->RemoveAurasDueToSpell(SPELL_ESSENCE);
        }

        void OnUnitDeath(Unit* unit) override
        {
            InstanceScript::OnUnitDeath(unit);

            auto itr = std::find_if(_invaders.begin(), _invaders.end(), [unit](Invader const& invader)
            {
                return invader.Guid == unit->GetGUID();
            });
            if (itr == _invaders.end())
                return;

            _strength -= itr->Points;
            _invaders.erase(itr);
        }

        // A crystal of the hall was used (stock spell 57804).
        void ProcessEvent(WorldObject* /*obj*/, uint32 eventId) override
        {
            if (eventId != EVENT_ACTIVATE_CRYSTAL)
                return;

            if (_phase == PHASE_PORTALS)
                Discharge();
            else
                _crystalsWasted = true;
        }

        bool SetBossState(uint32 type, EncounterState state) override
        {
            if (!InstanceScript::SetBossState(type, state))
                return false;

            if (state == DONE && _phase == PHASE_BOSS && type == _boss)
                OnBossDefeated();

            return true;
        }

        void SetData(uint32 type, uint32 data) override
        {
            if (type == DATA_EVENT_STATE && data == SPECIAL)
                StartEvent();
        }

        uint32 GetData(uint32 type) const override
        {
            switch (type)
            {
                case DATA_EVENT_STATE:
                    return CurrentStep() >= StepCount ? uint32(DONE) : _state;
                case DATA_BOTS_ONLY:
                    return IsBotsOnly(instance) ? 1 : 0;
                default:
                    return 0;
            }
        }

    private:
        // ---- the state ----------------------------------------------------------------------------------------------

        uint32 DrawnBoss(uint8 step) const
        {
            uint32 const drawn = GetPersistentData(PERSIST_BOSS_1 + step);
            return drawn ? drawn - 1 : EncounterCount;
        }

        // The number of drawn bosses that are dead. Three: the run is over.
        uint8 CurrentStep() const
        {
            uint8 step = 0;
            while (step < StepCount && DrawnBoss(step) < EncounterCount && GetBossState(DrawnBoss(step)) == DONE)
                ++step;
            return step;
        }

        bool IsDoorShut() const
        {
            return _phase != PHASE_WAITING && _phase != PHASE_RETREAT;
        }

        bool IsCellOpen(uint32 boss) const
        {
            return GetBossState(boss) == DONE || (_phase == PHASE_BOSS && _boss == boss);
        }

        void DrawBosses()
        {
            if (GetPersistentData(PERSIST_BOSS_1))
                return;

            std::vector<uint32> lesser(LesserBosses.begin(), LesserBosses.end());
            Acore::Containers::RandomShuffle(lesser);
            StorePersistentData(PERSIST_BOSS_1, lesser[0] + 1);
            StorePersistentData(PERSIST_BOSS_2, lesser[1] + 1);
            StorePersistentData(PERSIST_BOSS_3, (roll_chance_i(50) ? DATA_SAELORN : DATA_BETRUG) + 1);
        }

        // Everybody who can still fight. Game masters only count when they are alone, so that one can try the event.
        std::vector<Player*> Fighters() const
        {
            std::vector<Player*> fighters = LivingPlayers(instance);
            if (!fighters.empty())
                return fighters;

            for (auto const& ref : instance->GetPlayers())
                if (Player* player = ref.GetSource())
                {
                    if (!player->IsGameMaster())
                        return { };

                    if (player->IsAlive())
                        fighters.push_back(player);
                }

            return fighters;
        }

        void Notice(std::string_view text)
        {
            for (auto const& ref : instance->GetPlayers())
                if (Player* player = ref.GetSource())
                    player->GetSession()->SendAreaTriggerMessage(text);
        }

        void Order(Creature* creature, int32 action)
        {
            if (creature && creature->IsAIEnabled)
                creature->AI()->DoAction(action);
        }

        void OrderGuards(int32 action)
        {
            for (ObjectGuid const& guid : _guards)
                Order(instance->GetCreature(guid), action);
        }

        void RestoreCrystals()
        {
            _crystalsWasted = false;
            for (ObjectGuid const& guid : _crystals)
                if (GameObject* crystal = instance->GetGameObject(guid))
                    crystal->RemoveGameObjectFlag(GO_FLAG_NOT_SELECTABLE);
        }

        void UpdateDoors()
        {
            HandleGameObject(DATA_MAIN_DOOR, !IsDoorShut());
            for (uint32 boss = 0; boss < EncounterCount; ++boss)
                if (boss != DATA_BETRUG)
                    HandleGameObject(DATA_CELL_DOOR + boss, IsCellOpen(boss));
        }

        // ---- once a second ------------------------------------------------------------------------------------------

        void Tick()
        {
            if (_phase == PHASE_WAITING)
            {
                TickWaiting();
                return;
            }

            if (Fighters().empty())
            {
                if (++_wipeSeconds >= WipeSeconds)
                    FailEvent("Everybody has fallen. The Violet Hold is sealed again.");
                return;
            }

            _wipeSeconds = 0;
            switch (_phase)
            {
                case PHASE_PORTALS:
                    TickInvaders();
                    TickPortals();
                    TickSeal();
                    break;
                case PHASE_MALGATH:
                    TickInvaders();
                    if (_invaders.empty())
                        PrepareBoss(5s);
                    break;
                case PHASE_BOSS:
                    TickBoss();
                    break;
                default:
                    break;
            }

            if (_crystalsWasted)
                RestoreCrystals();
        }

        void TickWaiting()
        {
            if (instance->GetPlayers().IsEmpty() || GetData(DATA_EVENT_STATE) == DONE)
                return;

            if (_crystalsWasted)
                RestoreCrystals();

            TickIntro();

            // Bots cannot talk to Sinclari. Without a player among them they begin when everybody is here and well.
            Creature* sinclari = GetCreature(DATA_SINCLARI);
            bool isReady = sinclari && IsBotsOnly(instance);
            if (isReady)
                for (auto const& ref : instance->GetPlayers())
                    if (Player* player = ref.GetSource())
                        if (!player->IsAlive() || player->HealthBelowPct(70) || !player->IsWithinDist(sinclari, 70.0f))
                            isReady = false;

            _botSeconds = isReady ? _botSeconds + 1 : 0;
            if (_botSeconds >= BotStartSeconds)
                StartEvent();
        }

        // Small groups of demons run at the guards until the event starts.
        void TickIntro()
        {
            if (_introPortals.empty())
                for (Position const& place : IntroPortalPlaces)
                    if (Creature* portal = instance->SummonCreature(NPC_INTRO_PORTAL, place))
                        _introPortals.push_back(portal->GetGUID());

            _introDemons.erase(std::remove_if(_introDemons.begin(), _introDemons.end(), [this](ObjectGuid const& guid)
            {
                Creature* demon = instance->GetCreature(guid);
                return !demon || !demon->IsAlive();
            }), _introDemons.end());

            if (++_introSeconds < IntroInterval || _introDemons.size() >= 2)
                return;

            _introSeconds = 0;
            Position const& place = Acore::Containers::SelectRandomContainerElement(IntroPortalPlaces);
            if (Creature* demon = instance->SummonCreature(
                Acore::Containers::SelectRandomContainerElement(IntroEntries), place))
                _introDemons.push_back(demon->GetGUID());
        }

        void EndIntro()
        {
            Discharge();
            for (ObjectGuid const& guid : _introDemons)
                if (Creature* demon = instance->GetCreature(guid))
                    if (demon->IsAlive())
                        demon->KillSelf();

            for (ObjectGuid const& guid : _introPortals)
                if (Creature* portal = instance->GetCreature(guid))
                    portal->DespawnOrUnsummon();

            _introDemons.clear();
            _introPortals.clear();
        }

        // ---- the course of the event --------------------------------------------------------------------------------

        void StartEvent()
        {
            if (_phase != PHASE_WAITING || GetData(DATA_EVENT_STATE) == DONE || !GetCreature(DATA_SINCLARI))
                return;

            DrawBosses();
            _state = SPECIAL;
            _phase = PHASE_RETREAT;
            _botSeconds = 0;
            _wipeSeconds = 0;
            RestoreCrystals();

            SayToMap(GetCreature(DATA_SINCLARI), SAY_SINCLARI_RETREAT);
            scheduler.Schedule(3s, GROUP_EVENT, [this](TaskContext /*context*/)
            {
                OrderGuards(ACTION_RETREAT);
            });
            scheduler.Schedule(6s, GROUP_EVENT, [this](TaskContext /*context*/)
            {
                EndIntro();
            });
            scheduler.Schedule(10s, GROUP_EVENT, [this](TaskContext /*context*/)
            {
                SayToMap(GetCreature(DATA_SINCLARI), SAY_SINCLARI_DOOR);
                Order(GetCreature(DATA_SINCLARI), ACTION_RETREAT);
            });
            scheduler.Schedule(16s, GROUP_EVENT, [this](TaskContext /*context*/)
            {
                _state = IN_PROGRESS;
                BeginStep();
            });
        }

        void BeginStep()
        {
            _phase = PHASE_PORTALS;
            _step = CurrentStep();
            _strength = _step + 1 < StepCount ? PointsOfAStep : PointsOfAStep - int32(PointsMalgath);
            _seal = 100;
            _sealTold = 100;
            _nextPortal = 5;
            _portals.clear();
            _invaders.clear();
            UpdateDoors();
            GatherAtTheDoor();
            Notice("The Legion opens its portals. Hold the hall and the seal of the main door!");
        }

        // The door has shut: whoever is behind it comes in.
        void GatherAtTheDoor()
        {
            for (Player* player : LivingPlayers(instance))
                if (player->GetPositionX() < 4569.0f)
                    player->NearTeleportTo(ArrivalSpot.GetPositionX(), ArrivalSpot.GetPositionY(),
                        ArrivalSpot.GetPositionZ(), ArrivalSpot.GetOrientation());
        }

        uint32 LivingPoints() const
        {
            uint32 points = 0;
            for (Invader const& invader : _invaders)
                points += invader.Points;
            return points;
        }

        Creature* SummonInvader(uint32 entry, uint32 points, Position const& place)
        {
            Creature* creature = instance->SummonCreature(entry, place);
            if (!creature)
                return nullptr;

            Invader invader;
            invader.Guid = creature->GetGUID();
            invader.Points = points;
            _invaders.push_back(invader);
            return creature;
        }

        // Living ones of this wave stand around the portal, not in one point.
        Position InFrontOf(Position const& place, uint8 index) const
        {
            float const angle = place.GetOrientation() + (index % 2 ? 0.5f : -0.5f) * float(index);
            return { place.GetPositionX() + 3.0f * std::cos(angle), place.GetPositionY() + 3.0f * std::sin(angle),
                place.GetPositionZ() + 0.2f, place.GetOrientation() };
        }

        void OpenPortal()
        {
            std::vector<uint8> places;
            for (uint8 i = 0; i < PortalPlaces.size(); ++i)
                if (i != _lastPlace && std::none_of(_portals.begin(), _portals.end(), [i](Portal const& portal)
                    { return portal.Place == i; }))
                    places.push_back(i);

            Portal portal;
            portal.Place = Acore::Containers::SelectRandomContainerElement(places);
            portal.Elite = roll_chance_i(30);
            if (Creature* creature = instance->SummonCreature(NPC_PORTAL, PortalPlaces[portal.Place]))
                portal.Guid = creature->GetGUID();

            _lastPlace = portal.Place;
            _nextPortal = PortalInterval;
            _portals.push_back(portal);
            Notice(Acore::StringFormat("A portal opens! Strength of the invasion: {}", _strength));
        }

        void TickPortals()
        {
            bool const hasForces = _strength > 0 && LivingPoints() < uint32(_strength);

            if (_strength <= 0)
            {
                EndPortals();
                return;
            }

            if (_nextPortal)
                --_nextPortal;
            if (!_nextPortal && hasForces && _portals.size() < 2)
                OpenPortal();

            uint8 const extra = _step ? 1 : 0;
            for (auto itr = _portals.begin(); itr != _portals.end();)
            {
                Portal& portal = *itr;
                ++portal.Age;
                Position const& place = PortalPlaces[portal.Place];
                Creature* gate = instance->GetCreature(portal.Guid);

                if (!portal.Opened)
                {
                    if (!hasForces)
                    {
                        // The rest of this step is already in the hall.
                        ClosePortal(portal);
                        itr = _portals.erase(itr);
                        continue;
                    }

                    if (portal.Age >= (portal.Elite ? 4u : 10u))
                    {
                        portal.Opened = true;
                        portal.NextWave = WaveInterval;
                        if (portal.Elite)
                            SummonSquad(portal, place, 2 + extra);
                        else
                            SummonKeeper(portal, place, gate);
                    }

                    ++itr;
                    continue;
                }

                bool const isHeld = std::any_of(portal.Masters.begin(), portal.Masters.end(),
                    [this](ObjectGuid const& guid)
                {
                    Creature* master = instance->GetCreature(guid);
                    return master && master->IsAlive();
                });
                if (!isHeld)
                {
                    ClosePortal(portal);
                    itr = _portals.erase(itr);
                    _nextPortal = std::min(_nextPortal, PortalAfterClose);
                    continue;
                }

                if (!portal.Elite && portal.NextWave && !--portal.NextWave)
                {
                    portal.NextWave = WaveInterval;
                    for (uint8 i = 0; i < 3 + extra; ++i)
                        if (_invaders.size() < InvadersAlive && LivingPoints() < uint32(_strength))
                            SummonInvader(Acore::Containers::SelectRandomContainerElement(InvaderEntries),
                                PointsInvader, InFrontOf(place, i));
                }

                ++itr;
            }
        }

        void SummonSquad(Portal& portal, Position const& place, uint8 count)
        {
            SayToMap(GetCreature(DATA_SINCLARI), EMOTE_ELITE);
            uint32 const first = urand(0, uint32(EliteEntries.size()) - 1);
            for (uint8 i = 0; i < count; ++i)
                if (Creature* elite = SummonInvader(EliteEntries[(first + i) % EliteEntries.size()], PointsElite,
                    InFrontOf(place, i)))
                    portal.Masters.push_back(elite->GetGUID());

            // The squad comes through and the portal is gone.
            if (Creature* gate = instance->GetCreature(portal.Guid))
                gate->DespawnOrUnsummon(3s);
        }

        void SummonKeeper(Portal& portal, Position const& place, Creature* gate)
        {
            uint32 const entry = Acore::Containers::SelectRandomContainerElement(KeeperEntries);
            Creature* keeper = SummonInvader(entry, PointsKeeper, InFrontOf(place, 0));
            if (!keeper)
                return;

            portal.Masters.push_back(keeper->GetGUID());
            SayToMap(GetCreature(DATA_SINCLARI),
                entry == NPC_GUARDIAN_SOULS || entry == NPC_GUARDIAN_EYES ? EMOTE_GUARDIAN : EMOTE_KEEPER);
            SayToMap(keeper, 0);
            if (gate)
                gate->CastSpell(keeper, SPELL_PORTAL_CHANNEL, true);
        }

        void ClosePortal(Portal const& portal)
        {
            if (Creature* gate = instance->GetCreature(portal.Guid))
                gate->DespawnOrUnsummon();
        }

        // Nobody of the invasion can stop the run: neither one that nobody reaches nor one that is gone.
        void TickInvaders()
        {
            bool const isBotsOnly = IsBotsOnly(instance);
            std::vector<ObjectGuid> lost;
            for (Invader& invader : _invaders)
            {
                Creature* creature = instance->GetCreature(invader.Guid);
                if (!creature || !creature->IsAlive())
                {
                    lost.push_back(invader.Guid);
                    continue;
                }

                bool const isSmall = invader.Points == PointsInvader;
                ++invader.Age;
                invader.Idle = creature->IsInCombat() ? 0 : invader.Idle + 1;
                if (isSmall && creature->IsAIEnabled && creature->AI()->GetData(DATA_AT_DOOR))
                    invader.Idle = 0;

                if (isBotsOnly && !creature->IsInCombat() && creature->IsAIEnabled &&
                    invader.Age >= (invader.Points == PointsKeeper ? 30u : 2u) && invader.Age % 3 == 0)
                    creature->AI()->DoZoneInCombat();

                if (invader.Idle == IdleMarch && !isSmall)
                    Order(creature, ACTION_MARCH);
                else if (invader.Idle >= IdleGone || (invader.Points == PointsKeeper && invader.Age >= AgeGone))
                {
                    lost.push_back(invader.Guid);
                    creature->DespawnOrUnsummon();
                }
            }

            for (ObjectGuid const& guid : lost)
            {
                auto itr = std::find_if(_invaders.begin(), _invaders.end(), [guid](Invader const& invader)
                {
                    return invader.Guid == guid;
                });
                if (itr != _invaders.end())
                {
                    _strength -= itr->Points;
                    _invaders.erase(itr);
                }
            }
        }

        // The invaders at the door take the seal apart.
        void TickSeal()
        {
            if (_phase != PHASE_PORTALS || ++_sealSeconds < 3)
                return;

            _sealSeconds = 0;
            int32 workers = 0;
            for (Invader const& invader : _invaders)
                if (Creature* creature = instance->GetCreature(invader.Guid))
                    if (creature->IsAlive() && creature->IsAIEnabled && creature->AI()->GetData(DATA_AT_DOOR))
                        ++workers;

            _seal -= std::min(workers, 3);
            if (_seal <= 0)
            {
                FailEvent("The seal of the main door is broken. The Violet Hold is lost.");
                return;
            }

            if (_seal <= _sealTold - 20)
            {
                _sealTold = _seal;
                Notice(Acore::StringFormat("Invaders are at the main door! The seal holds at {}%.", _seal));
            }
        }

        // One use of a crystal: the small invaders die, the others lose a third of their health.
        void Discharge()
        {
            Creature* sinclari = GetCreature(DATA_SINCLARI);
            if (Creature* storm = instance->SummonCreature(WORLD_TRIGGER, HallCentre, nullptr, 5000))
            {
                if (sinclari)
                    storm->SetFaction(sinclari->GetFaction());
                storm->CastSpell(storm, SPELL_ARCANE_LIGHTNING, true);
            }

            std::vector<std::pair<ObjectGuid, uint32>> targets;
            for (Invader const& invader : _invaders)
                targets.emplace_back(invader.Guid, invader.Points);

            for (auto const& [guid, points] : targets)
            {
                Creature* creature = instance->GetCreature(guid);
                if (!creature || !creature->IsAlive())
                    continue;

                if (points == PointsInvader)
                {
                    creature->KillSelf();
                    continue;
                }

                uint32 const loss = std::min(creature->GetMaxHealth() / 3, creature->GetHealth() / 2);
                creature->LowerPlayerDamageReq(loss);
                creature->ModifyHealth(-int32(loss));
            }
        }

        // The forces of this step are beaten.
        void EndPortals()
        {
            for (Portal const& portal : _portals)
                ClosePortal(portal);
            _portals.clear();
            RemoveInvaders();
            _strength = 0;

            if (_step + 1 < StepCount)
            {
                PrepareBoss(3s);
                return;
            }

            // The last step: Lord Malgath comes himself.
            _phase = PHASE_MALGATH;
            if (Creature* malgath = SummonInvader(NPC_LORD_MALGATH, PointsMalgath, MalgathFightSpot))
            {
                _strength = int32(PointsMalgath);
                // His template cannot be attacked: he is a herald until now.
                malgath->SetImmuneToAll(false);
                SayToMap(malgath, SAY_MALGATH_FIGHT);
                Notice("Lord Malgath himself steps into the hall!");
            }
        }

        void RemoveInvaders()
        {
            for (Invader const& invader : _invaders)
                if (Creature* creature = instance->GetCreature(invader.Guid))
                    if (creature->IsAlive())
                        creature->DespawnOrUnsummon();
            _invaders.clear();
        }

        void PrepareBoss(Milliseconds delay)
        {
            _phase = PHASE_RELEASE;
            _boss = DrawnBoss(_step);

            // Lord Malgath opens the first two cells.
            if (_step + 1 < StepCount)
                scheduler.Schedule(delay, GROUP_EVENT, [this](TaskContext /*context*/)
                {
                    Creature* malgath = instance->SummonCreature(NPC_LORD_MALGATH, MalgathInTheAir, nullptr, 14000);
                    if (!malgath)
                        return;

                    _herald = malgath->GetGUID();
                    malgath->SetReactState(REACT_PASSIVE);
                    malgath->SetImmuneToAll(true);
                    malgath->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
                    malgath->SetCanFly(true);
                    malgath->SetDisableGravity(true);
                    malgath->SetFacingTo(malgath->GetAngle(&BossPlaces[_boss].Cell));
                    SayToMap(malgath, _boss == DATA_KAAHRJ ? SAY_MALGATH_FACELESS :
                        _boss == DATA_ANUBESSET ? SAY_MALGATH_CRYPT_LORD : SAY_MALGATH_ANY);
                });

            scheduler.Schedule(delay + 8s, GROUP_EVENT, [this](TaskContext /*context*/)
            {
                ReleaseBoss();
            });
        }

        void ReleaseBoss()
        {
            _phase = PHASE_BOSS;
            _bossIdle = 0;
            UpdateDoors();
            GatherAtTheDoor();
            Order(GetCreature(_boss), ACTION_RELEASED);
        }

        // A boss that waits for nobody goes for the group.
        void TickBoss()
        {
            Creature* boss = GetCreature(_boss);
            if (!boss)
                return;

            if (!boss->IsAlive() || boss->IsInCombat())
            {
                _bossIdle = 0;
                return;
            }

            if (++_bossIdle >= (IsBotsOnly(instance) ? 15u : 60u) && boss->IsAIEnabled &&
                boss->HasReactState(REACT_AGGRESSIVE))
            {
                _bossIdle = 0;
                boss->AI()->DoZoneInCombat();
            }
        }

        void OnBossDefeated()
        {
            if (CurrentStep() >= StepCount)
            {
                FinishEvent();
                return;
            }

            _phase = PHASE_PAUSE;
            scheduler.Schedule(25s, GROUP_EVENT, [this](TaskContext /*context*/)
            {
                BeginStep();
            });
        }

        void FinishEvent()
        {
            // The quest asks for Sael'orn; when Betrug came in the end his death counts for hers.
            if (_boss == DATA_BETRUG)
            {
                for (auto const& ref : instance->GetPlayers())
                    if (Player* player = ref.GetSource())
                        player->KilledMonsterCredit(NPC_SAELORN);

                FinishDungeonFinder();
            }

            _phase = PHASE_WAITING;
            _state = DONE;
            BringBackSinclari();
            UpdateDoors();
            Notice("The Violet Hold stands. The main door is open.");
        }

        /// instance_encounters can name one last boss per dungeon, and that is Sael'orn.
        void FinishDungeonFinder()
        {
            for (auto const& ref : instance->GetPlayers())
            {
                Player* player = ref.GetSource();
                Group* group = player ? player->GetGroup() : nullptr;
                if (!group || !group->isLFGGroup())
                    continue;

                sLFGMgr->FinishDungeon(group->GetGUID(),
                    instance->IsHeroic() ? LFG_DUNGEON_HEROIC : LFG_DUNGEON_NORMAL, instance);
                return;
            }
        }

        void FailEvent(std::string_view reason)
        {
            scheduler.CancelGroup(GROUP_EVENT);

            for (Portal const& portal : _portals)
                ClosePortal(portal);
            _portals.clear();
            RemoveInvaders();
            if (Creature* herald = instance->GetCreature(_herald))
                herald->DespawnOrUnsummon();

            for (uint32 boss = 0; boss < EncounterCount; ++boss)
                if (GetBossState(boss) != DONE)
                    Order(GetCreature(boss), ACTION_CAGED);

            _phase = PHASE_WAITING;
            _state = FAIL;
            _boss = EncounterCount;
            _wipeSeconds = 0;
            _introSeconds = 0;
            RestoreCrystals();
            BringBackSinclari();
            UpdateDoors();
            Notice(reason);
        }

        void BringBackSinclari()
        {
            Order(GetCreature(DATA_SINCLARI), ACTION_RETURN);
            OrderGuards(ACTION_RETURN);
        }

        std::vector<ObjectGuid> _guards;
        std::vector<ObjectGuid> _crystals;
        std::vector<ObjectGuid> _introPortals;
        std::vector<ObjectGuid> _introDemons;
        std::vector<Portal> _portals;
        std::vector<Invader> _invaders;
        ObjectGuid _herald;
        uint32 _state = NOT_STARTED;
        uint32 _boss = EncounterCount;
        Phases _phase = PHASE_WAITING;
        uint8 _step = 0;
        uint8 _lastPlace = 0xFF;
        int32 _strength = 0;
        int32 _seal = 100;
        int32 _sealTold = 100;
        uint32 _nextPortal = 0;
        uint32 _sealSeconds = 0;
        uint32 _wipeSeconds = 0;
        uint32 _botSeconds = 0;
        uint32 _introSeconds = 0;
        uint32 _bossIdle = 0;
        bool _crystalsWasted = false;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_violet_hold_legion_InstanceMapScript(map);
    }
};

void AddSC_instance_violet_hold_legion_dc()
{
    new instance_violet_hold_legion();
}
