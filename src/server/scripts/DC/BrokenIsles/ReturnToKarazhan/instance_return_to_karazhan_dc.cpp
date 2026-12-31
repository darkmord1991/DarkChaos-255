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
 * Return to Karazhan: the instance script (map 1651).
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/ReturnToKarazhan/instance_return_to_karazhan.cpp).
 *
 *   instance_return_to_karazhan              map 1651
 *
 * The map is four separate places: the tower, the library, the big room of the Mana Devourer, and the Legion's world
 * with the chess hall and the ships. No path leads from one to the next.
 *
 * DC deltas vs the source:
 *   * The instance looks every second where the players are and takes them on: nobody has to click or jump, and an area
 *     trigger, which bots do not send, is not needed. Bots follow the people of their group; a group of bots goes on by
 *     itself twenty seconds after the boss.
 *   * The doors to the upper half open once Moroes is dead. In Legion a click does it on Heroic and Mythic. The other
 *     way up is Khadgar beside the entrance, for a group that wants the upper half only.
 *   * This core knows no graveyard inside an instance. Who comes back in as a ghost is taken to where Legion's
 *     graveyards are, by the bosses that are dead.
 *   * The play of the opera is drawn once per instance and saved. The decor of the other two is put into another phase.
 *   * The audience is no enemy before the play is over, and after it only for those who attack it.
 *   * The King's death and the soul fragments are saved, too. A group of bots finds the Nether Barrier open five
 *     minutes after the Mana Devourer, whatever became of the chess game.
 *   * The clock of the bonus boss and the vision after Moroes are left out.
 */

#include "InstanceMapScript.h"
#include "InstanceScript.h"
#include "Map.h"
#include "PlayerMovementMgr.h"
#include "ScriptMgr.h"
#include "return_to_karazhan_dc.h"

using namespace ReturnToKarazhan;

namespace
{
ObjectData const creatureData[] =
{
    { NPC_BARNES,               DATA_BARNES             },
    { NPC_MIDNIGHT,             DATA_MIDNIGHT           },
    { 0,                        0                       }
};

ObjectData const gameObjectData[] =
{
    { GO_STAGE_CURTAIN,         DATA_CURTAIN            },
    { GO_NETHER_BARRIER,        DATA_NETHER_BARRIER     },
    { 0,                        0                       }
};

DoorData const doorData[] =
{
    { GO_STAGE_DOOR_LEFT,       DATA_OPERA_HALL,        DOOR_TYPE_PASSAGE   },
    { GO_STAGE_DOOR_RIGHT,      DATA_OPERA_HALL,        DOOR_TYPE_ROOM      },
    { GO_BALLROOM_DOOR,         DATA_OPERA_HALL,        DOOR_TYPE_PASSAGE   },
    { GO_MOROES_BARRIER_1,      DATA_MOROES,            DOOR_TYPE_ROOM      },
    { GO_MOROES_BARRIER_2,      DATA_MOROES,            DOOR_TYPE_ROOM      },
    { GO_UPPER_DOOR_1,          DATA_MOROES,            DOOR_TYPE_PASSAGE   },
    { GO_UPPER_DOOR_2,          DATA_MOROES,            DOOR_TYPE_PASSAGE   },
    { GO_UPPER_DOOR_3,          DATA_MOROES,            DOOR_TYPE_PASSAGE   },
    { GO_CURATOR_WALL,          DATA_CURATOR,           DOOR_TYPE_PASSAGE   },
    { GO_SHADE_DOOR,            DATA_SHADE_OF_MEDIVH,   DOOR_TYPE_ROOM      },
    { GO_SHADE_BOOKCASE,        DATA_SHADE_OF_MEDIVH,   DOOR_TYPE_PASSAGE   },
    { GO_TOWER_DOOR,            DATA_VIZADUUM,          DOOR_TYPE_ROOM      },
    { 0,                        0,                      DOOR_TYPE_ROOM      }
};

BossBoundaryData const boundaries =
{
    { DATA_CURATOR,             new CircleBoundary(Position(-11096.19f, -1850.77f), 64.0) }
};

uint32 const FragmentEntries[] =
{
    NPC_FRAGMENT_GUEST_CHAMBERS, NPC_FRAGMENT_SERVANTS, NPC_FRAGMENT_BANQUET, NPC_FRAGMENT_OPERA, NPC_FRAGMENT_MENAGERIE
};
uint32 constexpr AllFragments = (1 << std::size(FragmentEntries)) - 1;

// The four places of the map, in the order of the way.
enum Section : uint8
{
    SECTION_TOWER               = 0,
    SECTION_LIBRARY             = 1,
    SECTION_BIG_ROOM            = 2,
    SECTION_LEGION              = 3
};

Position const* const SectionStart[] = { &EntrancePos, &LibraryPos, &BigRoomPos, &SmallRoomPos };

Position const LibraryPassagePos = { -11157.1f, -1899.98f, 165.76f, 0.0f };     // behind the wall of the Curator's hall
Position const TowerPos          = { 3663.27f, -2150.0f, 815.59f, 1.8f };       // where Viz'aduum's fight begins
Position const LastShipPos       = { 3481.0f, -1990.0f, 1039.9f, 4.2f };        // where it ends
Position const KhadgarEndPos     = { 3470.38f, -2027.17f, 1039.97f, 1.29f };
Position const MedivhEndPos      = { 3456.75f, -2019.77f, 1039.97f, 0.34f };
Position const EndPortalPos      = { 3474.21f, -2019.22f, 1039.83f, 4.2f };

float constexpr ShaftTop         = 2800.0f;         // below the floors of the library
float constexpr ShaftBottom      = 300.0f;          // above the ceiling of the big room
float constexpr LegionBottom     = 600.0f;          // below every floor of the chess hall and the ships
Seconds constexpr OneWeek        = 604800s;         // for what must not come back in this instance

uint32 constexpr BotsGoOnAfter   = 20;              // seconds after the boss
uint32 constexpr BotsLeaveBigRoom = 5;
uint32 constexpr BotsBarrierAfter = 300;

Section SectionOf(Player const* player)
{
    if (player->GetPositionX() < -8000.0f)
        return SECTION_TOWER;
    if (player->GetPositionX() > 2000.0f)
        return SECTION_LEGION;
    return player->GetPositionZ() > ShaftBottom ? SECTION_LIBRARY : SECTION_BIG_ROOM;
}

bool IsAudience(uint32 entry)
{
    // Skeletal Usher, Ghostly Understudy, Spectral Patron, Phantom Crew and the two who dance behind the stage
    return entry == 114544 || entry == 114526 || entry == 114541 || entry == 114584 ||
        entry == NPC_SPECTRAL_PATRON_OPERA || entry == NPC_BACKUP_SINGER;
}

bool IsChessPiece(uint32 entry)
{
    return entry == NPC_CHESS_KING || entry == NPC_CHESS_QUEEN || entry == NPC_CHESS_BISHOP_LIGHT ||
        entry == NPC_CHESS_BISHOP_DARK || entry == NPC_CHESS_KNIGHT || entry == NPC_CHESS_ROOK;
}

uint32 FragmentBit(uint32 entry)
{
    for (uint32 i = 0; i < std::size(FragmentEntries); ++i)
        if (FragmentEntries[i] == entry)
            return 1 << i;
    return 0;
}

uint32 SceneOfDecor(uint32 entry)
{
    if (entry >= GO_DECOR_BEAST_BACKGROUND && entry <= GO_DECOR_BEAST_FLOWER)
        return OPERA_BEAUTIFUL_BEAST;
    if (entry >= GO_DECOR_WESTFALL_FIRST && entry <= GO_DECOR_WESTFALL_LAST)
        return OPERA_WESTFALL_STORY;
    if (entry >= GO_DECOR_WIKKET_FIRST && entry <= GO_DECOR_WIKKET_LAST)
        return OPERA_WIKKET;
    return 0;
}

void SendTo(Player* player, Position const& position)
{
    player->NearTeleportTo(position.GetPositionX(), position.GetPositionY(), position.GetPositionZ() + 0.5f,
        position.GetOrientation());
}
}

struct instance_return_to_karazhan : public InstanceScript
{
    instance_return_to_karazhan(InstanceMap* map) : InstanceScript(map)
    {
        SetHeaders(DataHeader);
        SetBossNumber(EncounterCount);
        SetPersistentDataCount(PERSISTENT_COUNT);
        LoadBossBoundaries(boundaries);
        LoadObjectData(creatureData, gameObjectData);
        LoadDoorData(doorData);
        _newScene = urand(OPERA_WIKKET, OPERA_BEAUTIFUL_BEAST);

        scheduler.Schedule(1s, [this](TaskContext context)
        {
            if (!context.GetRepeatCounter())
                SettleStates();
            Look();
            context.Repeat(1s);
        });
    }

    void OnPlayerEnter(Player* player) override
    {
        InstanceScript::OnPlayerEnter(player);

        // A ghost who comes back for its body is brought to life right after this call.
        if (!player->IsAlive() && WakePosition())
            scheduler.Schedule(1s, [this, guid = player->GetGUID()](TaskContext /*context*/)
            {
                Player* returned = ObjectAccessor::GetPlayer(instance, guid);
                Position const* wake = WakePosition();
                if (returned && wake && returned->IsAlive() && returned->IsWithinDist3d(&EntrancePos, 60.0f))
                    SendTo(returned, *wake);
            });
    }

    void OnCreatureCreate(Creature* creature) override
    {
        InstanceScript::OnCreatureCreate(creature);

        uint32 const entry = creature->GetEntry();
        if (IsAudience(entry))
        {
            if (creature->GetPositionZ() > 95.0f || IsBossDone(DATA_OPERA_HALL))
                return;

            _audience.insert(creature->GetGUID());
            creature->SetReactState(REACT_PASSIVE);
            creature->SetUnitFlag(UnitFlags(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE));
            if (entry == NPC_SPECTRAL_PATRON_OPERA || entry == NPC_BACKUP_SINGER)
                creature->SetEmoteState(EMOTE_STATE_DANCE);
        }
        else if ((IsChessPiece(entry) && GetPersistentData(PERSISTENT_CHESS) == DONE) ||
            (FragmentBit(entry) & GetPersistentData(PERSISTENT_FRAGMENTS)))
            scheduler.Schedule(1s, [this, guid = creature->GetGUID()](TaskContext /*context*/)
            {
                if (Creature* gone = instance->GetCreature(guid))
                    gone->DespawnOrUnsummon(0ms, OneWeek);
            });
    }

    void OnCreatureRemove(Creature* creature) override
    {
        InstanceScript::OnCreatureRemove(creature);
        _audience.erase(creature->GetGUID());
    }

    void OnGameObjectCreate(GameObject* go) override
    {
        InstanceScript::OnGameObjectCreate(go);

        switch (go->GetEntry())
        {
            case GO_STAGE_CURTAIN:
                go->SetGoState(IsBossDone(DATA_OPERA_HALL) ? GO_STATE_ACTIVE : GO_STATE_READY);
                break;
            case GO_NETHER_BARRIER:
                go->SetGoState(GetPersistentData(PERSISTENT_CHESS) == DONE ? GO_STATE_ACTIVE : GO_STATE_READY);
                break;
            case GO_GHOST_TRAP:
                _traps.insert(go->GetGUID());
                break;
            default:
                if (uint32 const scene = SceneOfDecor(go->GetEntry()))
                    if (scene != GetData(DATA_OPERA_SCENE))
                        go->SetPhaseMask(2, false);
                break;
        }
    }

    void OnGameObjectRemove(GameObject* go) override
    {
        InstanceScript::OnGameObjectRemove(go);
        _traps.erase(go->GetGUID());
    }

    bool SetBossState(uint32 id, EncounterState state) override
    {
        if (!InstanceScript::SetBossState(id, state))
            return false;

        // A new timer for the way on; see Look()
        if (state == DONE)
            _sinceBoss = 0;

        switch (id)
        {
            case DATA_OPERA_HALL:
                HandleGameObject(DATA_CURTAIN, state == IN_PROGRESS || state == DONE);
                if (state == DONE)
                    ReleaseAudience();
                else
                    SaveScene();
                break;
            case DATA_MOROES:
                if (state != IN_PROGRESS)
                    for (ObjectGuid const& guid : _traps)
                        if (GameObject* trap = instance->GetGameObject(guid))
                        {
                            trap->RemoveGameObjectFlag(GO_FLAG_NOT_SELECTABLE);
                            trap->SetGoState(GO_STATE_READY);
                        }
                break;
            case DATA_NIGHTBANE:
                // The dead of this fight walk back to the terrace from the entrance.
                _atNightbane = state != DONE;
                break;
            default:
                if (state == IN_PROGRESS)
                    _atNightbane = false;
                break;
        }

        return true;
    }

    void SetData(uint32 type, uint32 data) override
    {
        switch (type)
        {
            case DATA_OPERA_WIN:
                // No actor stands in the encounter list, as every play has others: Barnes does.
                if (InstanceMap* map = instance->ToInstanceMap())
                    map->UpdateEncounterState(ENCOUNTER_CREDIT_KILL_CREATURE, NPC_BARNES, GetCreature(DATA_BARNES));
                break;
            case DATA_CHESS:
                StorePersistentData(PERSISTENT_CHESS, data);
                HandleGameObject(DATA_NETHER_BARRIER, data == DONE);
                break;
            case DATA_GO_UP:
                StorePersistentData(PERSISTENT_UPPER_HALF, 1);
                TeleportPlayers(instance, MenageriePos);
                break;
            case DATA_FRAGMENT:
                StorePersistentData(PERSISTENT_FRAGMENTS, GetPersistentData(PERSISTENT_FRAGMENTS) | FragmentBit(data));
                break;
            default:
                break;
        }
    }

    uint32 GetData(uint32 type) const override
    {
        switch (type)
        {
            case DATA_OPERA_SCENE:
                if (uint32 const saved = GetPersistentData(PERSISTENT_OPERA_SCENE))
                    return saved;
                return _newScene;
            case DATA_UPPER_HALF:
                return GetPersistentData(PERSISTENT_UPPER_HALF);
            case DATA_FRAGMENTS_FOUND:
                return GetPersistentData(PERSISTENT_FRAGMENTS) == AllFragments ? 1 : 0;
            default:
                return 0;
        }
    }

private:
    // An encounter nobody has touched is "to be decided", and its first change would move no door.
    void SettleStates()
    {
        for (uint32 id = 0; id < EncounterCount; ++id)
            if (GetBossState(id) == TO_BE_DECIDED)
                InstanceScript::SetBossState(id, NOT_STARTED);
    }

    void SaveScene()
    {
        StorePersistentData(PERSISTENT_OPERA_SCENE, GetData(DATA_OPERA_SCENE));
    }

    void ReleaseAudience()
    {
        SaveScene();
        for (ObjectGuid const& guid : _audience)
            if (Creature* patron = instance->GetCreature(guid))
            {
                patron->SetEmoteState(EMOTE_ONESHOT_NONE);
                patron->RemoveUnitFlag(UnitFlags(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE));
                patron->SetReactState(REACT_DEFENSIVE);
            }
        _audience.clear();
    }

    // Where the dead of the upper half go on; nullptr: at the entrance
    Position const* WakePosition() const
    {
        if (_atNightbane)
            return nullptr;
        if (IsBossDone(DATA_MANA_DEVOURER))
            return &SmallRoomPos;
        if (IsBossDone(DATA_SHADE_OF_MEDIVH))
            return &BigRoomPos;
        if (IsBossDone(DATA_CURATOR))
            return &LibraryPos;
        return GetPersistentData(PERSISTENT_UPPER_HALF) ? &MenageriePos : nullptr;
    }

    // Every second: who has reached the end of a place goes on to the next one.
    void Look()
    {
        std::vector<Player*> people, bots;
        bool human = false, fight = false;
        for (auto const& ref : instance->GetPlayers())
        {
            Player* player = ref.GetSource();
            if (!player || player->IsGameMaster() || player->GetMovementMgr().IsBeingTeleported())
                continue;

            human |= !IsBot(player);
            fight |= player->IsInCombat();
            if (player->IsAlive())
                (IsBot(player) ? bots : people).push_back(player);
        }

        if (!fight && !IsEncounterInProgress())
            ++_sinceBoss;

        for (Player* player : people)
            CheckPlace(player);
        for (Player* player : bots)
            CheckPlace(player);

        if (human)
            BotsFollow(people, bots);
        else if (!bots.empty() && !fight)
            BotsGoOn(bots);

        if (IsBossDone(DATA_VIZADUUM))
            BringEndScene();
    }

    void CheckPlace(Player* player)
    {
        switch (SectionOf(player))
        {
            case SECTION_TOWER:
                if (!IsBot(player) && IsBossDone(DATA_CURATOR) && player->IsWithinDist3d(&LibraryPassagePos, 5.0f))
                    SendTo(player, LibraryPos);
                else if (!GetPersistentData(PERSISTENT_UPPER_HALF) && player->IsWithinDist3d(&MenageriePos, 15.0f))
                    StorePersistentData(PERSISTENT_UPPER_HALF, 1);
                break;
            case SECTION_LIBRARY:
                // The hole behind the bookcase; who falls from somewhere else comes back up.
                if (player->GetPositionZ() < ShaftTop)
                    SendTo(player, IsBossDone(DATA_SHADE_OF_MEDIVH) ? BigRoomPos : LibraryPos);
                break;
            case SECTION_BIG_ROOM:
                if (IsBossDone(DATA_MANA_DEVOURER) && _sinceBoss >= BotsLeaveBigRoom)
                    SendTo(player, SmallRoomPos);
                break;
            case SECTION_LEGION:
                CheckShips(player);
                break;
        }
    }

    void CheckShips(Player* player)
    {
        EncounterState const state = GetBossState(DATA_VIZADUUM);
        if (state == IN_PROGRESS)
            return;

        bool const tower = player->IsWithinDist3d(&TowerPos, 18.0f);
        bool const lastShip = player->GetPositionX() < 3600.0f;
        bool const firstShip = !lastShip && player->GetPositionX() < 4060.0f && player->GetPositionY() > -2110.0f &&
            player->GetPositionZ() > 850.0f;
        if (state == DONE)
        {
            // The dead of the fight come after the others, and nobody falls from the deck.
            if (tower || (lastShip && player->GetPositionZ() < 1020.0f))
                SendTo(player, LastShipPos);
        }
        else if (lastShip || firstShip)
            SendTo(player, TowerPos);
        else if (player->GetPositionZ() < LegionBottom)
            SendTo(player, SmallRoomPos);
    }

    // Once all people of the group are in another place, their bots come after them.
    void BotsFollow(std::vector<Player*> const& people, std::vector<Player*> const& bots)
    {
        bool together = !people.empty();
        for (Player* player : people)
            together &= SectionOf(player) == SectionOf(people.front());

        std::vector<Player*> left;
        if (together)
            for (Player* bot : bots)
                if (!bot->IsInCombat() && SectionOf(bot) != SectionOf(people.front()))
                    left.push_back(bot);

        // Three seconds: a player who wakes at the entrance is about to be taken on.
        if (left.empty() || ++_followTimer < 3)
        {
            if (left.empty())
                _followTimer = 0;
            return;
        }

        _followTimer = 0;
        for (Player* bot : left)
            SendTo(bot, *SectionStart[SectionOf(people.front())]);
    }

    // A group without a person: twenty seconds after the boss they go on by themselves.
    void BotsGoOn(std::vector<Player*> const& bots)
    {
        if (_sinceBoss < BotsGoOnAfter)
            return;

        for (Player* bot : bots)
        {
            Section const section = SectionOf(bot);
            if (section == SECTION_TOWER && IsBossDone(DATA_CURATOR))
                SendTo(bot, LibraryPos);
            else if (section == SECTION_LIBRARY && IsBossDone(DATA_SHADE_OF_MEDIVH))
                SendTo(bot, BigRoomPos);
        }

        if (IsBossDone(DATA_MANA_DEVOURER) && _sinceBoss >= BotsBarrierAfter &&
            GetPersistentData(PERSISTENT_CHESS) != DONE)
            HandleGameObject(DATA_NETHER_BARRIER, true);
    }

    void BringEndScene()
    {
        if (_endScene)
            return;

        _endScene = true;
        instance->SummonCreature(NPC_KHADGAR_END, KhadgarEndPos);
        instance->SummonCreature(NPC_MEDIVH_END, MedivhEndPos);
        instance->SummonGameObject(GO_PORTAL_TO_ENTRANCE, EndPortalPos, 0.0f, 0.0f, 0.0f, 0.0f,
            uint32(OneWeek.count()));
    }

    GuidSet _audience;
    GuidSet _traps;
    uint32 _newScene;
    uint32 _sinceBoss = 0;                          // seconds without a fight since the last boss died
    uint32 _followTimer = 0;
    bool _atNightbane = false;
    bool _endScene = false;
};

void AddSC_instance_return_to_karazhan_dc()
{
    RegisterInstanceScript(instance_return_to_karazhan, MapReturnToKarazhan);
}
