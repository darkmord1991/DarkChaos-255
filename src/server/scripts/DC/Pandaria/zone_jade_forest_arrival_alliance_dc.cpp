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
 * The Jade Forest, map 870: the Alliance arrival on the Skyfire - 29548 The Mission, 31732 Unleash Hell, 31733 Touching
 * Ground. The Horde's side is zone_jade_forest_arrival_dc.cpp; each side has its own switch.
 *
 * No 5.4.8 core has a script for the gyrocopter run (they give its credits when the quest is taken), so this is DC's
 * own, built from the client's data: the flight is MoP's TaxiPathNode (path 3539 down to the beach, 3535 around it,
 * 3553 back up to the deck), the seats are MoP's vehicles 2458 and 2459, the damage is that of 130629 and 130721.
 *
 *   npc_jade_forest_alliance_envoy                  870001                   29548, aboard once more
 *   npc_jade_forest_gyrocopter                      66297                    31732, the one parked on the deck
 *   npc_jade_forest_gyrocopter_flight               871400                   31732, the one that flies
 *   npc_jade_forest_gyrocopter_turret               66299                    31732, its gun, with the player in it
 *   npc_jade_forest_ship_explosives                 871414 871415            31732, the two orc ships
 *   go_jade_forest_skyfire_parachute                GO 215682                31733 Touching Ground
 *   dc_jade_forest_arrival_alliance_player          PlayerScript             29548, and the way out of the air
 *
 * The Skyfire and the orc ships are part of our 870's terrain (and of the server's vmaps), and the Skyfire's crew is
 * there for everybody. Only the men on the beach that the guns are for have a phase of their own (131072, while 31732
 * is in the log).
 *   - The ship mode is on while quest 31732 is not disabled; the ground arrival disables 31732 and 31733 with
 *     `disables` rows, and then nothing here does anything.
 *   - A player who is in the air over the beach for any reason but a parachute or an own mount (out of the seat, dead,
 *     logged out during the run) is put down at the ground camp.
 *   - A bot never goes aboard: it is put down at the ground camp, and is not offered the two quests.
 */

#include "CreatureScript.h"
#include "DC/CrossSystem/QuestPhaseLayer.h"
#include "DisableMgr.h"
#include "GameObjectAI.h"
#include "GameObjectScript.h"
#include "MotionMaster.h"
#include "MoveSpline.h"
#include "MoveSplineInitArgs.h"
#include "ObjectAccessor.h"
#include "ObjectMgr.h"
#include "PassiveAI.h"
#include "Player.h"
#include "PlayerMovementMgr.h"
#include "PlayerScript.h"
#include "QuestDef.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellMgr.h"
#include "Vehicle.h"
#include "WorldSession.h"
#include "pandaria_script_helpers.h"
#include <span>

namespace DCPandaria
{
enum JadeForestAllianceArrivalData
{
    MAP_PANDARIA_ALLIANCE_ARRIVAL       = 870,

    QUEST_THE_MISSION                   = 29548,
    QUEST_UNLEASH_HELL                  = 31732,
    QUEST_TOUCHING_GROUND_ALLIANCE      = 31733,

    NPC_ROGERS_SKYFIRE                  = 66292,
    NPC_GYROCOPTER_PILOT                = 66460,
    NPC_GYROCOPTER_FLIGHT               = 871400,
    NPC_GYROCOPTER_TURRET               = 66299,
    NPC_BLADEFIST_REAPER_EXPLOSIVES     = 871414,
    NPC_STYGIAN_SCAR_EXPLOSIVES         = 871415,
    NPC_BLADEFIST_REAPER_CREDIT         = 66400,
    NPC_STYGIAN_SCAR_CREDIT             = 66401,
    NPC_SKYFIRE_PARACHUTE_CREDIT        = 67061,

    SPELL_SKYFIRE_FADE_TO_BLACK         = 89147,
    SPELL_SKYFIRE_PARACHUTE             = 45472,
    SPELL_SHIP_EXPLOSION_VISUAL         = 71495,

    SEAT_GYROCOPTER_GUN                 = 0,
    SEAT_GYROCOPTER_PILOT               = 1,

    TEXT_ROGERS_ARRIVAL                 = 0,
    TEXT_ROGERS_UNLEASH_HELL            = 1,
    TEXT_ROGERS_TOUCHING_GROUND         = 2,
    TEXT_GYROCOPTER_NOT_YOURS           = 0,
    TEXT_FLIGHT_START                   = 0,
    TEXT_FLIGHT_DONE                    = 1,
    TEXT_FLIGHT_OUT_OF_FUEL             = 2,
    TEXT_FLIGHT_BLADEFIST_REAPER        = 3,
    TEXT_FLIGHT_STYGIAN_SCAR            = 4,

    ACTION_RIDER_LEFT                   = 1,
    DATA_ON_DECK                        = 1
};

constexpr Milliseconds SKYFIRE_FADE_TIME = 2s;      // 89147's duration: the teleport happens behind the black
constexpr Milliseconds SKYFIRE_LANDING_CHECK = 3s;  // after a teleport: the player has landed
constexpr Milliseconds AIR_RESCUE_DELAY = 1s;
constexpr float SKYFIRE_SPEAKER_RANGE = 40.0f;
constexpr float STANDS_ON_FLOOR = 6.0f;             // no farther over a floor than this
constexpr uint32 NO_BOTS_MIN_LEVEL = 1000;          // a minimum level nobody has
constexpr uint32 FLIGHT_LIMIT_MS = 15 * 60 * 1000;  // the run takes 9 minutes at most
constexpr uint32 MAX_LAPS = 5;                      // 86 seconds each
constexpr uint32 EXPLOSIVES_PER_SHIP = 6;           // of the 18 and 19 on the two decks

// 131603 Gunship Portal Click brings a player to the same place: 4 yd from Admiral Rogers (66292), facing him
Position const SkyfireArrivalPos = { -668.426f, -1482.39f, 130.3f, 5.97084f };
// Clear of the hull, high over the beach (the place the 5.4.8 world drops a player on), facing the ground camp
Position const SkyfireJumpPos = { -672.305f, -1535.07f, 128.0f, 5.66f };
// Where the envoy sent everybody before the ship was open: Sully "The Pickle" McLeary's (54616) camp
Position const GarrosharCampPos = { -568.0f, -1610.0f, 14.75f, 1.341f };

// The gyrocopter's way, without the point it starts from. MoP TaxiPathNode; the first three points off the deck, the
// eight past the two ships (from { -902, -1522 } on) and the joints between the paths are DC's.
G3D::Vector3 const PathToTheBeach[] =
{
    { -652.6f, -1485.6f, 135.0f }, { -655.0f, -1498.0f, 142.0f }, { -663.0f, -1517.0f, 144.0f },
    { -675.92f, -1535.58f, 140.02f }, { -696.5f, -1596.45f, 129.28f }, { -704.81f, -1645.01f, 119.91f },
    { -664.53f, -1693.09f, 108.56f }, { -602.02f, -1668.31f, 93.27f }, { -598.57f, -1594.88f, 77.41f },
    { -649.13f, -1536.82f, 61.88f }, { -707.3f, -1501.56f, 57.55f }, { -742.91f, -1498.61f, 58.94f },
    { -753.9f, -1500.15f, 59.0f }
};

G3D::Vector3 const PathAroundTheBeach[] =
{
    { -779.88f, -1515.64f, 57.0f }, { -829.94f, -1543.89f, 46.12f }, { -863.78f, -1562.79f, 34.81f },
    { -902.0f, -1522.0f, 36.0f }, { -950.0f, -1455.0f, 33.0f }, { -1000.0f, -1424.0f, 31.0f },
    { -1042.0f, -1440.0f, 33.0f }, { -1062.0f, -1490.0f, 36.0f }, { -1040.0f, -1542.0f, 37.0f },
    { -985.0f, -1566.0f, 37.0f }, { -932.0f, -1576.0f, 36.0f }, { -892.95f, -1603.51f, 35.47f },
    { -901.38f, -1626.5f, 31.1f }, { -900.82f, -1643.49f, 39.38f }, { -899.34f, -1659.57f, 39.15f },
    { -895.56f, -1679.67f, 31.1f }, { -884.53f, -1710.46f, 48.19f }, { -870.58f, -1736.45f, 54.75f },
    { -850.4f, -1767.73f, 44.73f }, { -812.16f, -1791.04f, 42.54f }, { -767.38f, -1802.87f, 61.66f },
    { -739.48f, -1809.59f, 51.16f }, { -702.99f, -1809.73f, 36.5f }, { -676.28f, -1805.92f, 39.8f },
    { -646.99f, -1799.44f, 37.43f }, { -622.5f, -1791.76f, 21.87f }, { -598.32f, -1785.69f, 19.2f },
    { -569.48f, -1776.55f, 22.36f }, { -539.86f, -1768.39f, 33.22f }, { -520.48f, -1761.26f, 38.77f },
    { -502.93f, -1741.04f, 27.98f }, { -493.47f, -1713.14f, 27.21f }, { -494.05f, -1683.92f, 48.77f },
    { -490.48f, -1658.1f, 60.41f }, { -495.83f, -1631.28f, 64.86f }, { -501.83f, -1605.83f, 62.69f },
    { -512.99f, -1582.52f, 37.18f }, { -529.78f, -1564.68f, 31.1f }, { -549.15f, -1542.76f, 27.71f },
    { -573.33f, -1522.46f, 35.9f }, { -599.91f, -1507.51f, 30.75f }, { -625.28f, -1496.02f, 57.1f },
    { -651.59f, -1488.31f, 45.38f }, { -682.72f, -1487.58f, 31.1f }, { -720.8f, -1495.68f, 55.04f },
    { -753.9f, -1500.15f, 59.0f }
};

G3D::Vector3 const PathToTheDeck[] =
{
    { -792.0f, -1470.0f, 70.0f }, { -812.0f, -1420.0f, 84.0f }, { -795.0f, -1384.0f, 100.0f },
    { -763.59f, -1373.11f, 113.46f }, { -701.24f, -1395.03f, 146.07f }, { -663.04f, -1432.03f, 151.65f },
    { -652.14f, -1461.64f, 146.07f }, { -650.5f, -1474.0f, 141.0f }, { -653.57f, -1482.47f, 133.0f }
};

static bool IsBotPlayer(Player const* player)
{
    return player->GetSession() && player->GetSession()->IsBot();
}

// The ship mode: the ground arrival switches the ship's quests off with `disables` rows.
static bool IsSkyfireOpen()
{
    return sObjectMgr->GetQuestTemplate(QUEST_UNLEASH_HELL)
        && !DisableMgr::IsDisabledFor(DISABLE_TYPE_QUEST, QUEST_UNLEASH_HELL, nullptr);
}

static bool HasInLog(Player const* player, uint32 questId)
{
    QuestStatus const status = player->GetQuestStatus(questId);
    return status == QUEST_STATUS_INCOMPLETE || status == QUEST_STATUS_COMPLETE;
}

// The Skyfire and the beach the run goes around, with room to spare.
static bool IsAroundTheSkyfire(WorldObject const* object)
{
    return object->GetMapId() == MAP_PANDARIA_ALLIANCE_ARRIVAL
        && object->GetPositionX() > -1150.0f && object->GetPositionX() < -430.0f
        && object->GetPositionY() > -1870.0f && object->GetPositionY() < -1300.0f;
}

// Over the ground, the deck and the sea.
static bool IsInTheAir(Player const* player)
{
    float const floor = player->GetMapWaterOrGroundLevel(player->GetPositionX(), player->GetPositionY(),
        player->GetPositionZ() + 1.0f);
    return player->GetPositionZ() - floor > STANDS_ON_FLOOR;
}

// Runs `action` on the player after `delay`, on the player's own event queue. The player is looked up again by GUID,
// so a logout in between drops it.
template <typename Action>
static void AfterDelay(Player* player, Milliseconds delay, Action action)
{
    ObjectGuid const guid = player->GetGUID();
    player->m_Events.AddEventAtOffset([guid, action]()
    {
        if (Player* target = ObjectAccessor::FindPlayer(guid))
            action(target);
    }, delay);
}

static void PutDownAt(Player* player, Position const& dest)
{
    if (player->GetVehicle())
        player->ExitVehicle();

    player->GetMovementMgr().TeleportTo(MAP_PANDARIA_ALLIANCE_ARRIVAL, dest.GetPositionX(), dest.GetPositionY(),
        dest.GetPositionZ(),
        dest.GetOrientation());
}

// Out of the seat before the run was over, by choice, by death or by a logout: the ground camp, before the fall ends.
// Whoever left it through a teleport of their own is somewhere else by then and stays there.
static void RescueFromTheAir(Player* player, Milliseconds delay)
{
    AfterDelay(player, delay, [](Player* target)
    {
        if (!IsAroundTheSkyfire(target) || target->GetVehicle() || target->IsMounted())
            return;

        if (!target->IsAlive() || IsInTheAir(target))
            PutDownAt(target, GarrosharCampPos);
    });
}

// The deck after the arrival: Admiral Rogers' welcome.
static void WelcomeAboard(Player* player)
{
    AfterDelay(player, SKYFIRE_LANDING_CHECK, [](Player* target)
    {
        if (!HasInLog(target, QUEST_THE_MISSION))
            return;

        if (Creature* rogers = target->FindNearestCreature(NPC_ROGERS_SKYFIRE, SKYFIRE_SPEAKER_RANGE))
            SayIfText(rogers, TEXT_ROGERS_ARRIVAL, target);
    });
}

// A fade to black at the breadcrumb's giver (MoP: a scene), then the deck of the Skyfire.
static void BringAboard(Player* player)
{
    player->RemoveAurasByType(SPELL_AURA_MOUNTED);
    if (sSpellMgr->GetSpellInfo(SPELL_SKYFIRE_FADE_TO_BLACK))
        player->CastSpell(player, SPELL_SKYFIRE_FADE_TO_BLACK, true);

    AfterDelay(player, SKYFIRE_FADE_TIME, [](Player* target)
    {
        // dropped the quest, or died, behind the black: stay (the envoy takes a player with the quest aboard once more)
        if (!target->IsAlive() || target->IsInFlight() || !HasInLog(target, QUEST_THE_MISSION))
            return;

        bool const sameMap = target->GetMapId() == MAP_PANDARIA_ALLIANCE_ARRIVAL;
        PutDownAt(target, SkyfireArrivalPos);
        if (sameMap)                                // from another map the welcome comes from OnPlayerMapChanged
            WelcomeAboard(target);
    });
}

// 870001 Alliance Envoy, Stormwind side of map 753 - 29548 The Mission.
// DC: accepting the quest starts the arrival. Whoever has it in the log and still stands here (a disconnect behind the
// black, a hearthstone) can ask to be taken aboard once more.
class npc_jade_forest_alliance_envoy : public CreatureScript
{
public:
    npc_jade_forest_alliance_envoy() : CreatureScript("npc_jade_forest_alliance_envoy") { }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        if (!IsSkyfireOpen() || IsBotPlayer(player) || !HasInLog(player, QUEST_THE_MISSION))
            return false;

        player->PrepareQuestMenu(creature->GetGUID());
        AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Take me aboard the Skyfire.", GOSSIP_SENDER_MAIN,
            GOSSIP_ACTION_INFO_DEF + 1);
        SendGossipMenuWithQuests(player, creature);
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* /*creature*/, uint32 /*sender*/, uint32 /*action*/) override
    {
        CloseGossipMenuFor(player);
        if (IsSkyfireOpen() && HasInLog(player, QUEST_THE_MISSION) && !player->GetVehicle())
            BringAboard(player);

        return true;
    }
};

// 66297 Skyfire Gyrocopter, parked at the end of the runway - 31732 Unleash Hell.
// Everybody gets a machine of their own (871400), so two players of a group fly at the same time.
class npc_jade_forest_gyrocopter : public CreatureScript
{
public:
    npc_jade_forest_gyrocopter() : CreatureScript("npc_jade_forest_gyrocopter") { }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        CloseGossipMenuFor(player);
        if (!IsSkyfireOpen() || player->GetQuestStatus(QUEST_UNLEASH_HELL) != QUEST_STATUS_INCOMPLETE)
        {
            SayIfText(creature, TEXT_GYROCOPTER_NOT_YOURS, player);
            return true;
        }

        if (player->GetVehicle() || HasOwnSummonNear(player, NPC_GYROCOPTER_FLIGHT, SKYFIRE_SPEAKER_RANGE))
            return true;

        player->RemoveAurasByType(SPELL_AURA_MOUNTED);
        player->SummonCreature(NPC_GYROCOPTER_FLIGHT, creature->GetPosition(), TEMPSUMMON_TIMED_DESPAWN,
            FLIGHT_LIMIT_MS);
        return true;
    }
};

// 871400 Skyfire Gyrocopter, the one that flies - 31732 Unleash Hell.
// Vehicle 2458: the gun (66299, a vehicle itself) sits on seat 0 with the player in it, a pilot on seat 1. The player
// controls the gun only, so the server can fly the machine. Down to the beach, then lap after lap until the quest is
// done or the fuel is out, and back to the deck.
struct npc_jade_forest_gyrocopter_flight : public ScriptedAI
{
    npc_jade_forest_gyrocopter_flight(Creature* creature) : ScriptedAI(creature), _summons(creature) { }

    void AttackStart(Unit* /*who*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/) override
    {
        damage = 0;
    }

    void IsSummonedBy(WorldObject* summoner) override
    {
        Player* player = summoner ? summoner->ToPlayer() : nullptr;
        if (!player || !me->GetVehicleKit())
        {
            me->DespawnOrUnsummon();
            return;
        }

        _riderGuid = player->GetGUID();
        me->SetReactState(REACT_PASSIVE);
        me->SetDisableGravity(true);
        if (Creature* pilot = SummonOnSeat(NPC_GYROCOPTER_PILOT, SEAT_GYROCOPTER_PILOT))
        {
            pilot->SetReactState(REACT_PASSIVE);
            pilot->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        }

        if (Creature* gun = SummonOnSeat(NPC_GYROCOPTER_TURRET, SEAT_GYROCOPTER_GUN))
            _gunGuid = gun->GetGUID();

        scheduler.Schedule(500ms, [this](TaskContext /*context*/)
        {
            Player* rider = Rider();
            Creature* gun = ObjectAccessor::GetCreature(*me, _gunGuid);
            if (!rider || !gun || !rider->IsAlive() || rider->GetVehicle())
                return;

            gun->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE);  // seat 0 puts it on its passenger; the player has to board
            rider->EnterVehicle(gun, 0);
        }).Schedule(3s, [this](TaskContext context)
        {
            Player* rider = Rider();
            if (!rider || rider->GetVehicleBase() == nullptr || rider->GetVehicleBase()->GetGUID() != _gunGuid)
            {
                Dismiss();
                return;
            }

            SayIfText(me, TEXT_FLIGHT_START, rider);
            Fly(Leg::Out, PathToTheBeach);
            context.Schedule(1s, [this](TaskContext check)
            {
                CheckQuest();
                check.Repeat();
            });
        });
    }

    void JustSummoned(Creature* summon) override
    {
        _summons.Summon(summon);
    }

    // Explosives of one of the two ships are gone.
    void SetData(uint32 entry, uint32 /*value*/) override
    {
        Player* rider = Rider();
        if (!rider)
            return;

        if (entry == NPC_BLADEFIST_REAPER_EXPLOSIVES && ++_bladefistHits == EXPLOSIVES_PER_SHIP)
        {
            rider->KilledMonsterCredit(NPC_BLADEFIST_REAPER_CREDIT);
            SayIfText(me, TEXT_FLIGHT_BLADEFIST_REAPER, rider);
        }
        else if (entry == NPC_STYGIAN_SCAR_EXPLOSIVES && ++_stygianHits == EXPLOSIVES_PER_SHIP)
        {
            rider->KilledMonsterCredit(NPC_STYGIAN_SCAR_CREDIT);
            SayIfText(me, TEXT_FLIGHT_STYGIAN_SCAR, rider);
        }
    }

    uint32 GetData(uint32 id) const override
    {
        return id == DATA_ON_DECK && _leg == Leg::Landed ? 1 : 0;
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_RIDER_LEFT)
            Dismiss();
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
        if (!me->movespline->Finalized())
            return;

        switch (_leg)
        {
            case Leg::Out:
            case Leg::Lap:
                if (_questDone)
                    Fly(Leg::Home, PathToTheDeck);
                else if (_laps++ < MAX_LAPS)
                    Fly(Leg::Lap, PathAroundTheBeach);
                else
                {
                    SayIfText(me, TEXT_FLIGHT_OUT_OF_FUEL, Rider());
                    Fly(Leg::Home, PathToTheDeck);
                }
                break;
            case Leg::Home:
                Land();
                break;
            default:
                break;
        }
    }

private:
    enum class Leg : uint8
    {
        Boarding,
        Out,
        Lap,
        Home,
        Landed
    };

    Player* Rider() const
    {
        return ObjectAccessor::GetPlayer(*me, _riderGuid);
    }

    Creature* SummonOnSeat(uint32 entry, int8 seat)
    {
        return me->SummonCreature(entry, me->GetPosition(), TEMPSUMMON_TIMED_DESPAWN, FLIGHT_LIMIT_MS, 0, nullptr,
            false, me->GetVehicleKit(), seat);
    }

    void Fly(Leg leg, std::span<G3D::Vector3 const> way)
    {
        _leg = leg;
        Movement::PointsArray points;
        points.reserve(way.size() + 1);
        points.emplace_back(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ());
        points.insert(points.end(), way.begin(), way.end());
        me->GetMotionMaster()->MoveSplinePath(&points, FORCED_MOVEMENT_FLY);
    }

    void CheckQuest()
    {
        Player* rider = Rider();
        if (!rider || _questDone || _leg == Leg::Landed)
            return;

        QuestStatus const status = rider->GetQuestStatus(QUEST_UNLEASH_HELL);
        if (status == QUEST_STATUS_INCOMPLETE)
            return;

        if (status == QUEST_STATUS_NONE)            // dropped it on the way
        {
            rider->ExitVehicle();
            return;
        }

        _questDone = true;
        SayIfText(me, TEXT_FLIGHT_DONE, rider);
    }

    void Land()
    {
        _leg = Leg::Landed;
        if (Player* rider = Rider())
            if (rider->GetVehicle())
            {
                PutDownAt(rider, SkyfireArrivalPos);
                rider->RemoveAurasDueToSpell(SPELL_SKYFIRE_PARACHUTE);
            }

        Dismiss();
    }

    void Dismiss()
    {
        scheduler.CancelAll();
        _summons.DespawnAll(1s);
        me->DespawnOrUnsummon(1s);
    }

    SummonList _summons;
    ObjectGuid _riderGuid;
    ObjectGuid _gunGuid;
    Leg _leg = Leg::Boarding;
    uint32 _laps = 0;
    uint32 _bladefistHits = 0;
    uint32 _stygianHits = 0;
    bool _questDone = false;
};

// 66299 Gyrocopter Turret (vehicle 8201, MoP's 2459 with an aiming line) - 31732 Unleash Hell. Fires 946501 Full
// Autofire and 946502 Torpedo Rocket.
// The gunner's seat takes control of the turret, which would swap this script for the core's possessed AI before it
// hears of its rider: OnCharmed keeps it.
struct npc_jade_forest_gyrocopter_turret : public ScriptedAI
{
    npc_jade_forest_gyrocopter_turret(Creature* creature) : ScriptedAI(creature) { }

    void OnCharmed(bool /*apply*/) override { }
    void AttackStart(Unit* /*who*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/) override
    {
        damage = 0;
    }

    void PassengerBoarded(Unit* passenger, int8 /*seatId*/, bool apply) override
    {
        Player* player = passenger->ToPlayer();
        if (!player || apply)
            return;

        me->CombatStop(true);
        Creature* gyrocopter = me->GetVehicleCreatureBase();
        if (gyrocopter && gyrocopter->IsAIEnabled && gyrocopter->AI()->GetData(DATA_ON_DECK))
            return;

        RescueFromTheAir(player, AIR_RESCUE_DELAY / 2);
        if (gyrocopter && gyrocopter->IsAIEnabled)
            gyrocopter->AI()->DoAction(ACTION_RIDER_LEFT);
    }

    void UpdateAI(uint32 /*diff*/) override { }
};

// 871414 871415 Ship Explosives, on the decks of the Bladefist Reaper and the Stygian Scar - 31732 Unleash Hell.
// MoP: the ships burn once their explosives go up. DC: six of them sink a ship for the gunner who shot them.
struct npc_jade_forest_ship_explosives : public PassiveAI
{
    npc_jade_forest_ship_explosives(Creature* creature) : PassiveAI(creature) { }

    void JustDied(Unit* killer) override
    {
        DoCastSelf(SPELL_SHIP_EXPLOSION_VISUAL, true);
        Player* player = killer ? killer->GetCharmerOrOwnerPlayerOrPlayerItself() : nullptr;
        Unit* gun = player ? player->GetVehicleBase() : nullptr;
        Creature* gyrocopter = gun ? gun->GetVehicleCreatureBase() : nullptr;
        if (gyrocopter && gyrocopter->GetEntry() == NPC_GYROCOPTER_FLIGHT && gyrocopter->IsAIEnabled)
            gyrocopter->AI()->SetData(me->GetEntry(), 1);
    }
};

// GO 215682 Skyfire Parachute, by the rail - 31733 Touching Ground.
// DC binding. The GO's spell (130883) summons the parachute's vehicle 66578; the GO does the work itself: the quest's
// credit, then off the ship with the stock parachute. Anyone may use one to get off the deck; only 31733 gets credit.
struct go_jade_forest_skyfire_parachute : public GameObjectAI
{
    go_jade_forest_skyfire_parachute(GameObject* go) : GameObjectAI(go) { }

    bool GossipHello(Player* player, bool reportUse) override
    {
        if (reportUse)
            return false;

        if (player->GetVehicle())
            return true;

        if (player->GetQuestStatus(QUEST_TOUCHING_GROUND_ALLIANCE) == QUEST_STATUS_INCOMPLETE)
            player->KilledMonsterCredit(NPC_SKYFIRE_PARACHUTE_CREDIT);

        player->RemoveAurasByType(SPELL_AURA_MOUNTED);
        player->CastSpell(player, SPELL_SKYFIRE_PARACHUTE, true);
        PutDownAt(player, SkyfireJumpPos);
        return true;
    }
};

// DC: the arrival in place of MoP's scene, the quest-accept lines on the ship, and the way out of the air after a
// logout.
class dc_jade_forest_arrival_alliance_player : public PlayerScript
{
public:
    dc_jade_forest_arrival_alliance_player() : PlayerScript("dc_jade_forest_arrival_alliance_player",
    {
        PLAYERHOOK_ON_LOGIN,
        PLAYERHOOK_ON_MAP_CHANGED,
        PLAYERHOOK_ON_GET_QUEST_MIN_LEVEL,
        PLAYERHOOK_ON_PLAYER_QUEST_ACCEPT
    }) { }

    // The far end of BringAboard from map 753.
    void OnPlayerMapChanged(Player* player) override
    {
        if (!player->IsChangingLayer() && IsAroundTheSkyfire(player) && IsSkyfireOpen()
            && HasInLog(player, QUEST_THE_MISSION))
            WelcomeAboard(player);
    }

    // A bot is never offered the ship's quests; the ground quests do not ask for them.
    void OnPlayerGetQuestMinLevel(Player const* player, Quest const* quest, uint32& minLevel) override
    {
        uint32 const id = quest->GetQuestId();
        if ((id == QUEST_UNLEASH_HELL || id == QUEST_TOUCHING_GROUND_ALLIANCE) && IsBotPlayer(player))
            minLevel = NO_BOTS_MIN_LEVEL;
    }

    // A logout during the run, or under a parachute. The deck of the Skyfire is solid ground here: whoever logged out
    // on it stays.
    void OnPlayerLogin(Player* player) override
    {
        if (IsAroundTheSkyfire(player) && IsSkyfireOpen()
            && (HasInLog(player, QUEST_UNLEASH_HELL) || HasInLog(player, QUEST_TOUCHING_GROUND_ALLIANCE)))
            RescueFromTheAir(player, AIR_RESCUE_DELAY);
    }

    void OnPlayerQuestAccept(Player* player, Quest const* quest) override
    {
        if (!IsSkyfireOpen())
            return;

        switch (quest->GetQuestId())
        {
            case QUEST_THE_MISSION:
                if (IsBotPlayer(player))
                    AfterDelay(player, AIR_RESCUE_DELAY, [](Player* target)
                    {
                        if (target->IsAlive())
                            PutDownAt(target, GarrosharCampPos);
                    });
                else
                    BringAboard(player);
                break;
            case QUEST_UNLEASH_HELL:
                if (Creature* rogers = player->FindNearestCreature(NPC_ROGERS_SKYFIRE, SKYFIRE_SPEAKER_RANGE))
                    SayIfText(rogers, TEXT_ROGERS_UNLEASH_HELL, player);
                break;
            case QUEST_TOUCHING_GROUND_ALLIANCE:
                if (Creature* rogers = player->FindNearestCreature(NPC_ROGERS_SKYFIRE, SKYFIRE_SPEAKER_RANGE))
                    SayIfText(rogers, TEXT_ROGERS_TOUCHING_GROUND, player);
                break;
            default:
                break;
        }
    }
};
}

void AddSC_dc_pandaria_jade_forest_arrival_alliance()
{
    using namespace DCPandaria;

    new npc_jade_forest_alliance_envoy();
    new npc_jade_forest_gyrocopter();
    RegisterCreatureAI(npc_jade_forest_gyrocopter_flight);
    RegisterCreatureAI(npc_jade_forest_gyrocopter_turret);
    RegisterCreatureAI(npc_jade_forest_ship_explosives);
    RegisterGameObjectAI(go_jade_forest_skyfire_parachute);
    new dc_jade_forest_arrival_alliance_player();
}
