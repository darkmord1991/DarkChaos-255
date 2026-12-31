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
 * Halls of Valor (map 1477): the instance.
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/HallsofValor/instance_halls_of_valor.cpp).
 * LegionCore is GPL-2.0-or-later.
 *
 *   npc_hov_way                        creature 101697, 101712
 *   npc_hov_flying_light               creature 6650001, 6650002
 *   go_hov_spoils                      object 258968, 245847
 *   spell_hov_thunderstrike            spell 198599
 *
 * DC deltas vs LegionCore:
 *   * Everything that opens the way is saved: which defenders and which kings are beaten and whether Fenryr was met.
 *     LegionCore forgot the defenders and the kings at a restart, and a chest came back after every one.
 *   * Bots do not click the two light pillars between the halls and the hunting grounds. A bot whose human is on the
 *     other side is set down beside the human; a group of bots alone goes over once the halls (or the hunt) are done.
 *   * Whoever falls off the halls dies, like in Legion; a bot is put back to the place the group has reached.
 */

#include "GameObjectAI.h"
#include "GameObjectScript.h"
#include "InstanceMapScript.h"
#include "PlayerMovementMgr.h"
#include "ScriptMgr.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "TemporarySummon.h"
#include "halls_of_valor_dc.h"
#include <unordered_map>
#include <unordered_set>

namespace HallsOfValor
{
DoorData const doorData[] =
{
    { GO_HYMDALL_ENTRANCE,   DATA_HYMDALL,  DOOR_TYPE_ROOM    },
    { GO_HYMDALL_EXIT,       DATA_HYMDALL,  DOOR_TYPE_PASSAGE },
    { GO_HYRJA_DOOR,         DATA_HYRJA,    DOOR_TYPE_ROOM    },
    { GO_GATES_OF_GLORY,     DATA_HYRJA,    DOOR_TYPE_PASSAGE },
    { GO_GATES_OF_GLORY,     DATA_FENRYR,   DOOR_TYPE_PASSAGE },
    { GO_ODYNS_HALL_DOOR,    DATA_SKOVALD,  DOOR_TYPE_ROOM    },
    { GO_ODYNS_HALL_DOOR,    DATA_ODYN,     DOOR_TYPE_ROOM    },
    { 0,                     0,             DOOR_TYPE_ROOM    }
};

ObjectData const creatureData[] =
{
    { NPC_HYMDALL,           DATA_HYMDALL       },
    { NPC_HYRJA,             DATA_HYRJA         },
    { NPC_FENRYR,            DATA_FENRYR        },
    { NPC_SKOVALD,           DATA_SKOVALD       },
    { NPC_ODYN,              DATA_ODYN          },
    { NPC_OLMYR,             DATA_OLMYR         },
    { NPC_SOLSTEN,           DATA_SOLSTEN       },
    { NPC_KING_HALDOR,       DATA_KING_HALDOR   },
    { NPC_KING_BJORN,        DATA_KING_BJORN    },
    { NPC_KING_RANULF,       DATA_KING_RANULF   },
    { NPC_KING_TOR,          DATA_KING_TOR      },
    { 0,                     0                  }
};

ObjectData const gameObjectData[] =
{
    { GO_HYMDALL_CHEST,      DATA_HYMDALL_CHEST },
    { GO_ODYN_CHEST,         DATA_ODYN_CHEST    },
    { GO_RUNE_WHITE,         DATA_RUNE_WHITE    },
    { GO_RUNE_RED,           DATA_RUNE_RED      },
    { GO_RUNE_YELLOW,        DATA_RUNE_YELLOW   },
    { GO_RUNE_BLUE,          DATA_RUNE_BLUE     },
    { GO_RUNE_GREEN,         DATA_RUNE_GREEN    },
    { 0,                     0                  }
};

uint32 const AllDefenders = 3;
uint32 const AllKings = 15;

Seconds const HelpInterval = 2s;
uint32 const StrayTimeWithHuman = 6;            // seconds a bot stands on the wrong side before it is moved
uint32 const StrayTimeAlone = 20;
float const HallsLowestFloor = 590.0f;          // the lowest floor of the halls lies at 602, at the entrance

inline uint32 DefenderBit(uint32 entry)
{
    return entry == NPC_OLMYR ? 1 : 2;
}

inline uint32 KingBit(uint32 entry)
{
    switch (entry)
    {
        case NPC_KING_HALDOR:
            return 1;
        case NPC_KING_BJORN:
            return 2;
        case NPC_KING_RANULF:
            return 4;
        default:
            return 8;
    }
}
}

using namespace HallsOfValor;

class instance_halls_of_valor : public InstanceMapScript
{
public:
    instance_halls_of_valor() : InstanceMapScript(HOVScriptName, MapHallsOfValor) { }

    struct instance_halls_of_valor_InstanceMapScript : public InstanceScript
    {
        instance_halls_of_valor_InstanceMapScript(Map* map) : InstanceScript(map)
        {
            SetHeaders(DataHeader);
            SetBossNumber(EncounterCount);
            SetPersistentDataCount(PERSISTENT_COUNT);
            LoadDoorData(doorData);
            LoadObjectData(creatureData, gameObjectData);

            scheduler.Schedule(HelpInterval, [this](TaskContext context)
            {
                CatchTheFallen();
                HelpBots();
                context.Repeat();
            });
        }

        void OnGameObjectCreate(GameObject* go) override
        {
            InstanceScript::OnGameObjectCreate(go);

            // The object is not in the map's store yet, so it is handed over instead of looked up.
            if (go->GetEntry() == GO_HYMDALL_CHEST || go->GetEntry() == GO_ODYN_CHEST)
                ShowChest(go);
        }

        void OnPlayerEnter(Player* player) override
        {
            InstanceScript::OnPlayerEnter(player);

            if (HasBlessing())
                player->CastSpell(player, SPELL_ODYNS_BLESSING, true);
        }

        void OnPlayerLeave(Player* player) override
        {
            player->RemoveAurasDueToSpell(SPELL_ODYNS_BLESSING);
            InstanceScript::OnPlayerLeave(player);
        }

        bool SetBossState(uint32 type, EncounterState state) override
        {
            if (!InstanceScript::SetBossState(type, state))
                return false;

            if (state == DONE)
            {
                if (type == DATA_HYMDALL)
                    ShowChest(GetGameObject(DATA_HYMDALL_CHEST));
                else if (type == DATA_ODYN)
                {
                    ShowChest(GetGameObject(DATA_ODYN_CHEST));
                    if (GameObject* chest = GetGameObject(DATA_ODYN_CHEST))
                        chest->SummonCreature(NPC_SPOILS_GLOW, chest->GetPosition(), TEMPSUMMON_MANUAL_DESPAWN);
                }
                else if (type == DATA_SKOVALD)
                    SendAction(DATA_ODYN, ACTION_SKOVALD_DONE);

                if ((type == DATA_HYRJA || type == DATA_FENRYR) && HasBlessing())
                    DoCastSpellOnPlayers(SPELL_ODYNS_BLESSING);
            }

            if (type == DATA_ODYN && state != IN_PROGRESS)
                for (uint32 rune = DATA_RUNE_WHITE; rune <= DATA_RUNE_GREEN; ++rune)
                    HandleGameObject(rune, false);

            return true;
        }

        void SetData(uint32 type, uint32 data) override
        {
            switch (type)
            {
                case DATA_DEFENDER_DONE:
                    StorePersistentData(PERSISTENT_DEFENDERS,
                        GetPersistentData(PERSISTENT_DEFENDERS) | DefenderBit(data));
                    SendAction(DATA_HYRJA, ACTION_DEFENDER_DONE);
                    break;
                case DATA_FENRYR_MET:
                    StorePersistentData(PERSISTENT_FENRYR_MET, 1);
                    SendAction(DATA_FENRYR, ACTION_FENRYR_MET);
                    break;
                case DATA_KING_DONE:
                    StorePersistentData(PERSISTENT_KINGS, GetPersistentData(PERSISTENT_KINGS) | KingBit(data));
                    SendAction(DATA_SKOVALD, ACTION_KING_FALLEN);
                    break;
                case DATA_END_BLESSING:
                    DoRemoveAurasDueToSpellOnPlayers(SPELL_ODYNS_BLESSING);
                    break;
                default:
                    break;
            }
        }

        uint32 GetData(uint32 type) const override
        {
            switch (type)
            {
                case DATA_ALL_DEFENDERS_DONE:
                    return GetPersistentData(PERSISTENT_DEFENDERS) == AllDefenders;
                case DATA_FENRYR_MET:
                    return GetPersistentData(PERSISTENT_FENRYR_MET);
                case DATA_ALL_KINGS_DONE:
                    return GetPersistentData(PERSISTENT_KINGS) == AllKings;
                // An entry asks for itself: has this defender or this king been beaten?
                case NPC_OLMYR:
                case NPC_SOLSTEN:
                    return GetPersistentData(PERSISTENT_DEFENDERS) & DefenderBit(type);
                case NPC_KING_HALDOR:
                case NPC_KING_BJORN:
                case NPC_KING_RANULF:
                case NPC_KING_TOR:
                    return GetPersistentData(PERSISTENT_KINGS) & KingBit(type);
                default:
                    return 0;
            }
        }

    private:
        void SendAction(uint32 type, int32 action)
        {
            if (Creature* creature = GetCreature(type))
                if (creature->IsAlive() && creature->IsAIEnabled)
                    creature->AI()->DoAction(action);
        }

        // The way to the kings is free and none of the fights there has been won yet.
        bool HasBlessing() const
        {
            return IsBossDone(DATA_HYRJA) && IsBossDone(DATA_FENRYR) && !GetData(DATA_ALL_KINGS_DONE);
        }

        void ShowChest(GameObject* chest)
        {
            if (!chest || chest->isSpawned())
                return;

            bool const isHymdalls = chest->GetEntry() == GO_HYMDALL_CHEST;
            if (IsBossDone(isHymdalls ? DATA_HYMDALL : DATA_ODYN)
                && !GetPersistentData(isHymdalls ? PERSISTENT_HYMDALL_CHEST : PERSISTENT_ODYN_CHEST))
                chest->SetRespawnTime(7 * DAY);
        }

        // Where the group has got to in the halls.
        Position const& HallsPos() const
        {
            if (GetData(DATA_ALL_KINGS_DONE))
                return OdynsHallPos;
            if (IsBossDone(DATA_HYRJA) && IsBossDone(DATA_FENRYR))
                return BridgePos;
            if (IsBossDone(DATA_HYMDALL))
                return CrossroadsPos;
            return EntrancePos;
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
                if (IsOnTheHunt(player) || player->GetPositionZ() > HallsLowestFloor ||
                    player->GetMovementMgr().IsBeingTeleported())
                    continue;

                if (IsBot(player))
                    MoveTo(player, HallsPos());
                else
                    player->KillSelf();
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
                if (!leader && !IsBot(player) && !player->IsFalling() && !player->GetMovementMgr().IsBeingTeleported())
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

                bool const isStray = IsOnTheHunt(player) != IsOnTheHunt(leader) && !player->IsInCombat()
                    && !player->GetMovementMgr().IsBeingTeleported();
                uint32& time = _strayTime[player->GetGUID()];
                time = isStray ? time + uint32(HelpInterval.count()) : 0;
                if (time < StrayTimeWithHuman)
                    continue;

                time = 0;
                MoveTo(player, leader->GetPosition());
            }
        }

        // The hunt comes when Hyrja is dead, the bridge when Fenryr is dead too.
        void GoOnAlone(std::vector<Player*> const& players, bool isBusy)
        {
            _strayTime.clear();

            bool const toTheHunt = IsBossDone(DATA_HYMDALL) && IsBossDone(DATA_HYRJA) && !IsBossDone(DATA_FENRYR);
            std::vector<Player*> strays;
            for (Player* player : players)
                if (IsOnTheHunt(player) != toTheHunt)
                    strays.push_back(player);

            _aloneTime = isBusy || strays.empty() ? 0 : _aloneTime + uint32(HelpInterval.count());
            if (_aloneTime < StrayTimeAlone)
                return;

            _aloneTime = 0;
            for (Player* player : strays)
                MoveTo(player, toTheHunt ? HuntPos : HallsPos());
        }

        std::unordered_map<ObjectGuid, uint32> _strayTime;
        uint32 _aloneTime = 0;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_halls_of_valor_InstanceMapScript(map);
    }
};

// 101697, 101712 - the pillars of light between the halls and the Fields of the Eternal Hunt
struct npc_hov_way : public ScriptedAI
{
    npc_hov_way(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    bool BeforeSpellClick(Unit* clicker) override
    {
        Player* player = clicker->ToPlayer();
        if (!player || player->IsInCombat())
            return false;

        Position const& place = me->GetEntry() == NPC_WAY_TO_THE_HUNT ? HuntPos : CrossroadsPos;
        player->NearTeleportTo(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ() + 0.5f,
            place.GetOrientation());
        return false;               // no spell: the teleport is done here
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }
    void UpdateAI(uint32 /*diff*/) override { }
};

// 6650001 - an orb of Sanctify, 6650002 - a fragment of Odyn's spears: fly straight on and hurt whom they touch, once.
struct npc_hov_flying_light : public ScriptedAI
{
    npc_hov_flying_light(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetDisableGravity(true);
    }

    void IsSummonedBy(WorldObject* summoner) override
    {
        if (!summoner)
            return;

        _owner = summoner->GetGUID();
        DoCastSelf(me->GetEntry() == NPC_SANCTIFY_ORB ? SPELL_SANCTIFY_LOOK : SPELL_FRAGMENT_LOOK, true);
        float const angle = me->GetOrientation();
        me->GetMotionMaster()->MovePoint(POINT_END, me->GetPositionX() + Way * std::cos(angle),
            me->GetPositionY() + Way * std::sin(angle), me->GetPositionZ(), FORCED_MOVEMENT_NONE, Speed, 0.0f, false,
            true);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == POINT_END)
            me->DespawnOrUnsummon(1ms);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        _timer += diff;
        if (_timer < TouchInterval)
            return;

        _timer = 0;
        for (Player* player : LivingPlayers(me->GetMap()))
            if (!_touched.count(player->GetGUID()) && player->GetExactDist2d(me) < TouchRadius
                && std::fabs(player->GetPositionZ() - me->GetPositionZ()) < 5.0f)
            {
                _touched.insert(player->GetGUID());
                HurtBySpell(player, me->GetEntry() == NPC_SANCTIFY_ORB ? SPELL_SANCTIFY_TOUCH : SPELL_FRAGMENT_TOUCH,
                    _owner);
            }
    }

private:
    enum FlyingLight
    {
        SPELL_SANCTIFY_LOOK         = 192163,       // Legion's moving areas; here only their look, worn by the helper
        SPELL_FRAGMENT_LOOK         = 198078,
        SPELL_SANCTIFY_TOUCH        = 192206,
        SPELL_FRAGMENT_TOUCH        = 198088,
        POINT_END                   = 1
    };

    static constexpr float Way = 60.0f;             // Legion: 75 yards; both rooms are smaller than that
    static constexpr float Speed = 6.25f;
    static constexpr float TouchRadius = 2.0f;
    static constexpr uint32 TouchInterval = 200;

    ObjectGuid _owner;
    std::unordered_set<ObjectGuid> _touched;
    uint32 _timer = 0;
};

// 258968, 245847 - the chests of Hymdall and Odyn remember that they have been emptied.
struct go_hov_spoils : public GameObjectAI
{
    go_hov_spoils(GameObject* go) : GameObjectAI(go) { }

    void OnStateChanged(uint32 state, Unit* /*unit*/) override
    {
        if (state != GO_JUST_DEACTIVATED)
            return;

        if (InstanceScript* instance = me->GetInstanceScript())
            instance->StorePersistentData(
                me->GetEntry() == GO_HYMDALL_CHEST ? PERSISTENT_HYMDALL_CHEST : PERSISTENT_ODYN_CHEST, 1);
    }
};

// 198599 - Thunderstrike of the Valarjar Thundercaller: after three seconds the lightning strikes around its target.
class spell_hov_thunderstrike : public AuraScript
{
    PrepareAuraScript(spell_hov_thunderstrike);

    enum Thunderstrike
    {
        SPELL_THUNDERSTRIKE_BLAST   = 198605
    };

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_THUNDERSTRIKE_BLAST });
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_EXPIRE)
            return;

        if (Unit* caster = GetCaster())
            caster->CastSpell(GetTarget(), SPELL_THUNDERSTRIKE_BLAST, true);
    }

    void Register() override
    {
        OnEffectRemove += AuraEffectRemoveFn(spell_hov_thunderstrike::HandleRemove, EFFECT_0, SPELL_AURA_DUMMY,
            AURA_EFFECT_HANDLE_REAL);
    }
};

void AddSC_instance_halls_of_valor_dc()
{
    new instance_halls_of_valor();
    RegisterHOVCreatureAI(npc_hov_way);
    RegisterHOVCreatureAI(npc_hov_flying_light);
    RegisterGameObjectAI(go_hov_spoils);
    RegisterSpellScript(spell_hov_thunderstrike);
}
