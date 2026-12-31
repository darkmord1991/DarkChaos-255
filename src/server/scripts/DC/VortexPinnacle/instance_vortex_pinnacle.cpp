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

// DarkChaos downport of The Vortex Pinnacle (map 657) instance script, from CataTC 4.3.4.
// AC deltas vs the source:
//   * Slipstreams                       -> a proximity teleport run here, instead of Cata's chained vehicle rides
//                                          (control-vehicle spells 84978-85017 and vehicles 1111-1551 do not work on
//                                          3.3.5). A player within 5 yd of a usable slipstream is put on the next
//                                          platform; the Slipstream creatures (45455) stay as the visual. The
//                                          slipstreams hang 6-15 yd out from the platform edge, so the walkable spot
//                                          nearest each one (SlipstreamEdgeInfo, from the navmesh) uses it too.
//   * Catch Fall                        -> Cata's trigger boxes + vehicle (89522 / 89525) become a height check here:
//                                          a living player below FallCatchZ goes to the nearest unlocked platform
//                                          (entrance, Altairus' landing after Ertan, Asaad's landing after Altairus).
//   * Grounding Field prisms            -> summoned on the first update with the grid loaded (CataTC summoned them in
//                                          the constructor, before the map can hold creatures)
//   * Golden Orb achievement            -> Extra Credit Bonus Stage (5289, criteria 13602): the fifth orb of a visit
//                                          credits every player in the instance (heroic only, by the criteria data)
//   * Zephyrs                           -> only summoned when their waypoint path exists

#include "AreaBoundary.h"
#include "Creature.h"
#include "CreatureAI.h"
#include "EventMap.h"
#include "InstanceMapScript.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "Player.h"
#include "PlayerMovementMgr.h"
#include "ScriptMgr.h"
#include "TemporarySummon.h"
#include "WaypointMgr.h"
#include "vortex_pinnacle.h"

namespace VortexPinnacle
{
struct SlipstreamData
{
    uint32 DataId;
    Position SpawnPosition;
};

SlipstreamData const SlipStreamInfo[] =
{
    // Grand Vizier Ertan link
    { DATA_SLIPSTREAM_ERTAN_1,      { -775.517f,  -70.9323f,  640.3123f } },
    { DATA_SLIPSTREAM_ERTAN_2,      { -848.227f,  -68.724f,   654.2203f } },
    { DATA_SLIPSTREAM_ERTAN_3,      { -844.885f,  -205.135f,  660.7083f } },
    // Altairus link
    { DATA_SLIPSTREAM_ALTAIRUS_1,   { -1190.88f,  125.203f,   737.6243f } },
    { DATA_SLIPSTREAM_ALTAIRUS_2,   { -1138.55f,  178.524f,   711.4943f } },
    { DATA_SLIPSTREAM_ALTAIRUS_3,   { -1245.21f,  230.986f,   690.6083f } },
    { DATA_SLIPSTREAM_ALTAIRUS_4,   { -1282.07f,  344.856f,   660.9873f } },
    { DATA_SLIPSTREAM_ALTAIRUS_5,   { -1229.64f,  412.26f,    641.2933f } },
    // Asaad link
    { DATA_SLIPSTREAM_ASAAD_1,      { -746.9566f, 529.1406f,  644.8316f } },
    // Entrance links
    { DATA_SLIPSTREAM_ENTRANCE_1,   { -310.4583f, -29.74479f, 625.0833f } },
    { DATA_SLIPSTREAM_ENTRANCE_2,   { -382.441f,  42.31597f,  625.0833f } }
};

// The walkable spot nearest each usable slipstream: the end of the platform a player can walk to. The slipstream
// itself is 15 (Ertan), 6.4 (Altairus), 9.9 (Asaad) and 8.2 (entrance) yd further out. The route to Asaad passes
// 16.6 yd from the Asaad spot at the closest, so walking to him does not send anyone back to the entrance.
SlipstreamData const SlipstreamEdgeInfo[] =
{
    { DATA_SLIPSTREAM_ERTAN_1,      {  -768.0f,  -57.9f, 639.9f } },
    { DATA_SLIPSTREAM_ALTAIRUS_1,   { -1192.7f,  119.1f, 729.3f } },
    { DATA_SLIPSTREAM_ASAAD_1,      {  -751.5f,  520.3f, 647.7f } },
    { DATA_SLIPSTREAM_ENTRANCE_1,   {  -318.4f,  -31.5f, 627.1f } },
    { DATA_SLIPSTREAM_ENTRANCE_2,   {  -376.4f,   36.8f, 627.1f } }
};

Position const SouthZephyrSummonLocation = { -1072.87f,  432.4446f, 646.7279f, 6.157519f  };
Position const NorthZephyrSummonLocation = { -781.4438f, 491.1446f, 698.0991f, 0.3193802f };

Position const FirstPrismGroundingFieldTop = { -1008.997f, 474.3663f, 708.1033f, 0.0f };
Position const FirstPrismGroundingFieldPoints[PrismGroundingFieldPoints] =
{
    {  -990.934f, 466.7552f, 700.0436f, 0.0f },
    { -1021.677f, 461.6684f, 700.1023f, 0.0f },
    { -1016.434f, 492.8455f, 700.0325f, 0.0f }
};

Position const SecondPrismGroundingFieldTop = { -829.7674f, 477.9531f, 708.1063f, 4.328416f };
Position const SecondPrismGroundingFieldPoints[PrismGroundingFieldPoints] =
{
    { -851.3368f, 469.3629f, 700.0286f, 4.328416f },
    { -820.2327f, 468.5017f, 700.1062f, 4.328416f },
    { -821.4792f, 500.3004f, 700.0289f, 4.328416f }
};

ObjectData const creatureData[] =
{
    { BOSS_GRAND_VIZIER_ERTAN,  DATA_GRAND_VIZIER_ERTAN },
    { BOSS_ALTAIRUS,            DATA_ALTAIRUS           },
    { BOSS_ASAAD,               DATA_ASAAD              },
    { 0,                        0                       } // End
};

BossBoundaryData const boundaries =
{
    { DATA_GRAND_VIZIER_ERTAN, new CircleBoundary(Position(-719.430f,   4.329f), 60.0f) },
    { DATA_ALTAIRUS,           new CircleBoundary(Position(-1215.796f, 64.425f), 50.0f) },
    { DATA_ASAAD,              new CircleBoundary(Position(-622.729f, 503.509f), 45.0f) }
};

// Extra Credit Bonus Stage (achievement 5289): a BE_SPELL_TARGET criterion, no spell carries this id
constexpr uint32 ACHIEVEMENT_CREDIT_EXTRA_CREDIT_BONUS_STAGE = 9657001;
constexpr uint32 GOLDEN_ORBS_FOR_EXTRA_CREDIT = 5;

enum Events
{
    EVENT_SUMMON_ZEPHYRS = 1,
    EVENT_CHECK_PLAYERS
};

float const SlipstreamUseRange = 5.0f;
float const SlipstreamUseHeight = 10.0f;
float const SlipstreamEdgeUseRange = 3.0f;
float const SlipstreamEdgeUseHeight = 5.0f;

class instance_vortex_pinnacle : public InstanceMapScript
{
public:
    instance_vortex_pinnacle() : InstanceMapScript(VPScriptName, MapVortexPinnacle) { }

    struct instance_vortex_pinnacle_InstanceMapScript : public InstanceScript
    {
        instance_vortex_pinnacle_InstanceMapScript(Map* map) : InstanceScript(map)
        {
            SetHeaders(DataHeader);
            SetBossNumber(EncounterCount);
            LoadObjectData(creatureData, nullptr);
            LoadBossBoundaries(boundaries);
            _collectedGoldenOrbs = 0;
            _prismsSummoned = false;
            _events.ScheduleEvent(EVENT_SUMMON_ZEPHYRS, 1s);
            _events.ScheduleEvent(EVENT_CHECK_PLAYERS, 500ms);
        }

        void OnCreatureCreate(Creature* creature) override
        {
            InstanceScript::OnCreatureCreate(creature);

            switch (creature->GetEntry())
            {
                case NPC_HOWLING_GALE:
                case NPC_GOLDEN_ORB:
                    creature->SetDisplayFromModel(1);
                    break;
                case NPC_AIR_CURRENT:
                    _airCurrentGUIDs.push_back(creature->GetGUID());
                    break;
                case NPC_SLIPSTREAM:
                    for (SlipstreamData const& info : SlipStreamInfo)
                    {
                        if (creature->GetExactDist2d(info.SpawnPosition.GetPositionX(),
                            info.SpawnPosition.GetPositionY()) < 1.0f)
                        {
                            _slipstreamGUIDs[info.DataId] = creature->GetGUID();
                            break;
                        }
                    }
                    break;
                default:
                    break;
            }
        }

        ObjectGuid GetGuidData(uint32 type) const override
        {
            auto itr = _slipstreamGUIDs.find(type);
            if (itr != _slipstreamGUIDs.end())
                return itr->second;

            return InstanceScript::GetGuidData(type);
        }

        bool SetBossState(uint32 type, EncounterState state) override
        {
            if (!InstanceScript::SetBossState(type, state))
                return false;

            if (type == DATA_ALTAIRUS && (state == DONE || state == FAIL))
            {
                for (ObjectGuid const& guid : _airCurrentGUIDs)
                    if (Creature* air = instance->GetCreature(guid))
                        air->DespawnOrUnsummon(0ms, 30s);

                _airCurrentGUIDs.clear();
            }

            return true;
        }

        void SetData(uint32 type, uint32 /*value*/) override
        {
            switch (type)
            {
                case DATA_COLLECTED_GOLDEN_ORB:
                    ++_collectedGoldenOrbs;
                    DoUpdateWorldState(WS_GOLDEN_ORBS_COLLECTED, _collectedGoldenOrbs);
                    if (_collectedGoldenOrbs == GOLDEN_ORBS_FOR_EXTRA_CREDIT)
                        DoUpdateAchievementCriteria(ACHIEVEMENT_CRITERIA_TYPE_BE_SPELL_TARGET,
                            ACHIEVEMENT_CREDIT_EXTRA_CREDIT_BONUS_STAGE);
                    SaveToDB();
                    break;
                default:
                    break;
            }
        }

        uint32 GetData(uint32 type) const override
        {
            if (type == DATA_COLLECTED_GOLDEN_ORB)
                return _collectedGoldenOrbs;

            return 0;
        }

        void Update(uint32 diff) override
        {
            _events.Update(diff);

            while (uint32 eventId = _events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_SUMMON_ZEPHYRS:
                        SummonZephyr(SouthZephyrSummonLocation, PATH_ZEPHYR_SOUTH);
                        SummonZephyr(NorthZephyrSummonLocation, PATH_ZEPHYR_NORTH);
                        _events.Repeat(10s);
                        break;
                    case EVENT_CHECK_PLAYERS:
                        if (!_prismsSummoned && instance->IsGridLoaded(FirstPrismGroundingFieldTop.GetPositionX(),
                            FirstPrismGroundingFieldTop.GetPositionY()) && instance->IsGridLoaded(
                            SecondPrismGroundingFieldTop.GetPositionX(), SecondPrismGroundingFieldTop.GetPositionY()))
                        {
                            _prismsSummoned = true;
                            SummonGroundingFieldPrism(FirstPrismGroundingFieldTop, FirstPrismGroundingFieldPoints);
                            SummonGroundingFieldPrism(SecondPrismGroundingFieldTop, SecondPrismGroundingFieldPoints);
                        }
                        CheckPlayers();
                        _events.Repeat(500ms);
                        break;
                    default:
                        break;
                }
            }
        }

        void WriteSaveDataMore(std::ostringstream& data) override
        {
            data << uint32(_collectedGoldenOrbs);
        }

        void ReadSaveDataMore(std::istringstream& data) override
        {
            uint32 orbs = 0;
            data >> orbs;
            _collectedGoldenOrbs = orbs;
        }

    private:
        std::map<uint32, ObjectGuid> _slipstreamGUIDs;
        GuidVector _airCurrentGUIDs;
        EventMap _events;
        uint32 _collectedGoldenOrbs;
        bool _prismsSummoned;

        // A slipstream the players can use, and where it puts them; nullptr while it is locked (or a mid-route one).
        Position const* GetSlipstreamDestination(uint32 dataId) const
        {
            switch (dataId)
            {
                case DATA_SLIPSTREAM_ERTAN_1:
                case DATA_SLIPSTREAM_ENTRANCE_1:
                    return GetBossState(DATA_GRAND_VIZIER_ERTAN) == DONE ? &AltairusTeleportPos : nullptr;
                case DATA_SLIPSTREAM_ALTAIRUS_1:
                case DATA_SLIPSTREAM_ENTRANCE_2:
                    return GetBossState(DATA_ALTAIRUS) == DONE ? &AsaadTeleportPos : nullptr;
                case DATA_SLIPSTREAM_ASAAD_1:
                    return &EntranceTeleportPos;
                default:
                    return nullptr;
            }
        }

        Position const& GetCatchFallDestination(Player const* player) const
        {
            Position const* best = &EntranceTeleportPos;
            float bestDist = player->GetExactDist2d(best->GetPositionX(), best->GetPositionY());

            auto consider = [&](Position const& pos)
            {
                float dist = player->GetExactDist2d(pos.GetPositionX(), pos.GetPositionY());
                if (dist < bestDist)
                {
                    bestDist = dist;
                    best = &pos;
                }
            };

            if (GetBossState(DATA_GRAND_VIZIER_ERTAN) == DONE)
                consider(AltairusTeleportPos);
            if (GetBossState(DATA_ALTAIRUS) == DONE)
                consider(AsaadTeleportPos);

            return *best;
        }

        void CheckPlayers()
        {
            for (auto const& ref : instance->GetPlayers())
            {
                Player* player = ref.GetSource();
                if (!player || !player->IsAlive() || player->GetMovementMgr().IsBeingTeleported() ||
                    player->IsGameMaster())
                    continue;

                if (player->GetPositionZ() < FallCatchZ)
                {
                    Position const& dest = GetCatchFallDestination(player);
                    player->NearTeleportTo(dest.GetPositionX(), dest.GetPositionY(), dest.GetPositionZ(),
                        dest.GetOrientation());
                    continue;
                }

                if (Position const* dest = GetUsedSlipstreamDestination(player))
                    player->NearTeleportTo(dest->GetPositionX(), dest->GetPositionY(), dest->GetPositionZ(),
                        dest->GetOrientation());
            }
        }

        // Where the slipstream the player is in (or at the edge of) puts them; nullptr if none is in use.
        Position const* GetUsedSlipstreamDestination(Player const* player) const
        {
            auto isAt = [player](Position const& pos, float range, float height)
            {
                return player->GetExactDist2d(pos.GetPositionX(), pos.GetPositionY()) <= range &&
                    std::fabs(player->GetPositionZ() - pos.GetPositionZ()) <= height;
            };

            for (SlipstreamData const& info : SlipStreamInfo)
                if (Position const* dest = GetSlipstreamDestination(info.DataId))
                    if (isAt(info.SpawnPosition, SlipstreamUseRange, SlipstreamUseHeight))
                        return dest;

            for (SlipstreamData const& info : SlipstreamEdgeInfo)
                if (Position const* dest = GetSlipstreamDestination(info.DataId))
                    if (isAt(info.SpawnPosition, SlipstreamEdgeUseRange, SlipstreamEdgeUseHeight))
                        return dest;

            return nullptr;
        }

        void SummonZephyr(Position const& pos, uint32 pathId)
        {
            if (!sWaypointMgr->GetPath(pathId))
                return;

            if (!instance->IsGridLoaded(pos.GetPositionX(), pos.GetPositionY()))
                return;

            if (TempSummon* zephyr = instance->SummonCreature(NPC_ZEPHYR, pos, nullptr, 18 * IN_MILLISECONDS))
                zephyr->GetMotionMaster()->MovePath(pathId);
        }

        // Three lower Grounding Fields linked by beams, plus the upper one that pulses the prism.
        void SummonGroundingFieldPrism(Position const& positionTop, Position const* positionPoints)
        {
            TempSummon* points[PrismGroundingFieldPoints];
            for (uint8 i = 0; i < PrismGroundingFieldPoints; ++i)
                points[i] = instance->SummonCreature(NPC_GROUNDING_FIELD, positionPoints[i]);

            if (!points[0] || !points[1] || !points[2])
                return;

            points[1]->CastSpell(points[0], SPELL_BEAM_A, true);
            points[2]->CastSpell(points[1], SPELL_BEAM_B, true);
            points[0]->CastSpell(points[2], SPELL_BEAM_C, true);

            if (TempSummon* top = instance->SummonCreature(NPC_GROUNDING_FIELD, positionTop))
                if (top->IsAIEnabled)
                    top->AI()->DoAction(ACTION_GROUNDING_FIELD_TOP);
        }
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_vortex_pinnacle_InstanceMapScript(map);
    }
};
}

void AddSC_instance_vortex_pinnacle()
{
    using namespace VortexPinnacle;
    new instance_vortex_pinnacle();
}
