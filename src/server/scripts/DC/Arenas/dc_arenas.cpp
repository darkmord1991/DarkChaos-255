/*
 * DarkChaos - arenas of the later expansions
 *
 *   980  Tol'viron Arena        (Cataclysm)       battleground type 41
 *   1134 The Tiger's Peak       (Pandaria)        battleground type 42
 *   1504 Black Rook Hold Arena  (Legion)          battleground type 43
 *   1552 Ashamane's Fall        (Legion)          battleground type 44
 *   1505 Nagrand Arena          (Legion remake)   battleground type 45
 *   1672 Blade's Edge Arena     (Legion remake)   battleground type 46
 *
 * Retail's own battleground ids (719 to 844) do not fit into BattlegroundTypeId, which is one byte wide.
 *
 * All six play by the same rules: two gates that open at the start and are gone five seconds later, and two
 * Shadow Sight crystals that appear after 90 seconds. So there is one class and one table of places.
 * The places are from retail (TrinityCore's world data).
 *
 * Registering the types does nothing by itself: an arena exists only once `battleground_template` has its row.
 * The rows are in "Custom/Custom feature SQLs/worlddb/Arenas".
 */

#include "Arena.h"
#include "BattlegroundMgr.h"
#include "EventMap.h"
#include "GameObject.h"
#include "Log.h"
#include "Player.h"
#include "WorldStateDefines.h"
#include "WorldStatePackets.h"
#include <vector>

namespace DCArenas
{
    enum BattlegroundTypes : uint8
    {
        TYPE_TOLVIRON           = 41,
        TYPE_TIGERS_PEAK        = 42,
        TYPE_BLACK_ROOK_HOLD    = 43,
        TYPE_ASHAMANES_FALL     = 44,
        TYPE_NAGRAND_LEGION     = 45,
        TYPE_BLADES_EDGE_LEGION = 46
    };

    enum GameObjects
    {
        GO_SHADOW_SIGHT_1 = 184663,
        GO_SHADOW_SIGHT_2 = 184664
    };

    enum Events
    {
        EVENT_REMOVE_GATES = 1
    };

    constexpr Seconds GATE_REMOVE_DELAY = 5s;
    constexpr uint32 SHADOW_SIGHT_DELAY = 90; // seconds after the start

    struct ObjectSpot
    {
        uint32 Entry;
        float X, Y, Z, O;
        float Rotation2, Rotation3;
    };

    struct ArenaData
    {
        uint8 TypeId;
        uint32 ZoneId;
        Position Middle;                    // retail's graveyard: where a player goes who fell through the floor
        std::vector<ObjectSpot> Gates;      // open at the start
        std::vector<ObjectSpot> ShutGates;  // never open
        std::vector<ObjectSpot> ShadowSights;
    };

    std::vector<ArenaData> const Arenas =
    {
        {
            TYPE_TOLVIRON, 6296, { -10716.7f, 429.295f, 24.4117f },
            {
                { 213196, -10654.3f, 428.305f, 23.5428f, 3.1416f, -1.0f, 0.0f },
                { 213197, -10774.6f, 431.238f, 23.5428f, 0.0f, 0.0f, 1.0f }
            },
            {},
            {
                { GO_SHADOW_SIGHT_1, -10715.2f, 484.535f, 24.6963f, 2.4609f, 0.9426f, 0.3338f },
                { GO_SHADOW_SIGHT_2, -10715.9f, 375.997f, 24.4469f, 3.3161f, -0.9962f, 0.0872f }
            }
        },
        {
            TYPE_TIGERS_PEAK, 6732, { 565.578f, 631.54f, 380.704f },
            {
                { 219395, 502.437f, 633.095f, 380.655f, 3.1416f, -1.0f, 0.0f },
                { 219396, 632.495f, 633.095f, 380.655f, 0.0f, 0.0f, 1.0f }
            },
            {},
            {
                { GO_SHADOW_SIGHT_1, 566.656f, 664.566f, 383.681f, 2.4609f, 0.9426f, 0.3338f },
                { GO_SHADOW_SIGHT_2, 566.681f, 602.227f, 383.681f, 3.3161f, -0.9962f, 0.0872f }
            }
        },
        {
            TYPE_BLACK_ROOK_HOLD, 7816, { 1419.42f, 1255.49f, 34.1073f },
            {
                { 245763, 1464.32f, 1254.88f, 33.2425f, 0.8425f, 0.4089f, 0.9126f },
                { 245766, 1384.07f, 1258.2f, 33.2119f, 3.4645f, -0.987f, 0.1608f },
                { 245767, 1384.61f, 1232.35f, 33.2702f, 2.8669f, 0.9906f, 0.1369f },
                { 245768, 1411.42f, 1206.09f, 33.2234f, 5.034f, -0.5847f, 0.8112f },
                { 245770, 1437.22f, 1206.75f, 33.2387f, 4.4365f, -0.7976f, 0.6031f },
                { 245781, 1450.72f, 1276.74f, 33.2425f, 0.2491f, 0.1242f, 0.9923f }
            },
            {
                { 245762, 1455.9f, 1265.0f, 33.2702f, 0.5411f, 0.2672f, 0.9636f },
                { 245765, 1385.85f, 1245.19f, 33.2702f, 3.1632f, -0.9999f, 0.0108f },
                { 245769, 1424.42f, 1208.04f, 33.2706f, 4.7326f, -0.6999f, 0.7142f }
            },
            {
                { GO_SHADOW_SIGHT_1, 1421.51f, 1286.46f, 32.9392f, 2.4609f, 0.9426f, 0.3338f },
                { GO_SHADOW_SIGHT_2, 1458.58f, 1225.12f, 33.0034f, 3.3161f, -0.9962f, 0.0872f }
            }
        },
        {
            TYPE_ASHAMANES_FALL, 8008, { 3542.7f, 5538.14f, 324.235f },
            {
                { 250431, 3539.87f, 5488.7f, 323.582f, 1.5533f, 0.7009f, 0.7133f },
                { 250430, 3548.34f, 5584.78f, 323.612f, 1.5446f, 0.6978f, 0.7163f }
            },
            {},
            {
                { GO_SHADOW_SIGHT_1, 3579.07f, 5575.94f, 326.891f, 2.4609f, 0.9426f, 0.3338f },
                { GO_SHADOW_SIGHT_2, 3503.28f, 5502.15f, 325.707f, 3.3161f, -0.9962f, 0.0872f }
            }
        },
        {
            TYPE_NAGRAND_LEGION, 7822, { -2045.12f, 6653.07f, 13.6274f },
            {
                { 260527, -2067.72f, 6699.39f, 11.9068f, 2.0636f, 0.8582f, 0.5133f },
                { 260528, -2019.24f, 6609.1f, 11.9068f, 5.2052f, -0.5133f, 0.8582f }
            },
            {},
            {
                { GO_SHADOW_SIGHT_1, -2092.83f, 6628.22f, 12.8211f, 0.0f, 0.0f, 1.0f },
                { GO_SHADOW_SIGHT_1, -1994.89f, 6680.2f, 13.0634f, 0.0f, 0.0f, 1.0f }
            }
        },
        {
            TYPE_BLADES_EDGE_LEGION, 8482, { 2788.93f, 6003.73f, 4.9419f },
            {
                { 265571, 2776.37f, 6055.7f, -3.734f, 2.218f, 0.8952f, 0.4456f },
                { 265569, 2797.01f, 5953.53f, -4.0992f, 5.4105f, -0.4226f, 0.9063f }
            },
            {},
            {
                { GO_SHADOW_SIGHT_1, 2760.42f, 6037.5f, -3.3528f, 4.8346f, -0.6626f, 0.749f },
                { GO_SHADOW_SIGHT_2, 2815.56f, 5971.96f, -4.4591f, 6.2134f, -0.0349f, 0.9994f }
            }
        }
    };
}

// The core copies the first object of a type for every match, so the pointer to the table is all it keeps.
class DCExpansionArena : public Arena
{
public:
    explicit DCExpansionArena(DCArenas::ArenaData const* data) : _data(data),
        _firstShutGate(data->Gates.size()),
        _firstShadowSight(_firstShutGate + data->ShutGates.size()),
        _objectCount(_firstShadowSight + data->ShadowSights.size())
    {
        BgObjects.resize(_objectCount);
    }

    bool SetupBattleground() override
    {
        return AddSpots(_data->Gates, 0) && AddSpots(_data->ShutGates, _firstShutGate)
            && AddSpots(_data->ShadowSights, _firstShadowSight);
    }

    void StartingEventCloseDoors() override
    {
        for (uint32 i = 0; i < _firstShadowSight; ++i)
            SpawnBGObject(i, RESPAWN_IMMEDIATELY);

        for (uint32 i = _firstShadowSight; i < _objectCount; ++i)
            SpawnBGObject(i, RESPAWN_ONE_DAY);
    }

    void StartingEventOpenDoors() override
    {
        for (uint32 i = 0; i < _firstShutGate; ++i)
            DoorOpen(i);

        for (uint32 i = _firstShadowSight; i < _objectCount; ++i)
            SpawnBGObject(i, DCArenas::SHADOW_SIGHT_DELAY);

        _events.ScheduleEvent(DCArenas::EVENT_REMOVE_GATES, DCArenas::GATE_REMOVE_DELAY);
    }

    void FillInitialWorldStates(WorldPackets::WorldState::InitWorldStates& packet) override
    {
        packet.Worldstates.emplace_back(WORLD_STATE_BATTLEGROUND_RV_ARENA_SHOW, 1);
        Arena::FillInitialWorldStates(packet);
    }

    bool HandlePlayerUnderMap(Player* player) override
    {
        Position const& middle = _data->Middle;
        player->NearTeleportTo(middle.GetPositionX(), middle.GetPositionY(), middle.GetPositionZ(),
            player->GetOrientation());
        return true;
    }

private:
    void PostUpdateImpl(uint32 diff) override
    {
        if (GetStatus() != STATUS_IN_PROGRESS)
            return;

        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            if (eventId != DCArenas::EVENT_REMOVE_GATES)
                continue;

            for (uint32 i = 0; i < _firstShutGate; ++i)
                DelObject(i);
        }
    }

    bool AddSpots(std::vector<DCArenas::ObjectSpot> const& spots, uint32 firstType)
    {
        for (DCArenas::ObjectSpot const& spot : spots)
        {
            if (!AddObject(firstType++, spot.Entry, spot.X, spot.Y, spot.Z, spot.O, 0.0f, 0.0f,
                spot.Rotation2, spot.Rotation3, RESPAWN_IMMEDIATELY))
            {
                LOG_ERROR("sql.sql", "DCExpansionArena: battleground type {} could not spawn gameobject {}.",
                    _data->TypeId, spot.Entry);
                return false;
            }
        }

        return true;
    }

    DCArenas::ArenaData const* _data;
    uint32 _firstShutGate;
    uint32 _firstShadowSight;
    uint32 _objectCount;
    EventMap _events;
};

void AddSC_dc_arenas()
{
    for (DCArenas::ArenaData const& data : DCArenas::Arenas)
    {
        // Arenas have no queue of their own: players queue for "All Arenas" by team size.
        BattlegroundMgr::bgToQueue[data.TypeId] = BattlegroundQueueTypeId(0);
        BattlegroundMgr::bgtypeToBattleground[data.TypeId] = new DCExpansionArena(&data);
        BattlegroundMgr::bgTypeToTemplate[data.TypeId] = [](Battleground* bg) -> Battleground*
        {
            return new DCExpansionArena(*static_cast<DCExpansionArena*>(bg));
        };

        Player::bgZoneIdToFillWorldStates[data.ZoneId] =
            [](Battleground* bg, WorldPackets::WorldState::InitWorldStates& packet)
        {
            if (bg && bg->isArena())
                bg->FillInitialWorldStates(packet);
        };
    }
}
