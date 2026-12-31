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

// DarkChaos downport of the Throne of the Four Winds (map 754) instance script, from CataTC 4.3.4.
// AC deltas vs the source:
//   * Jet streams (AT 6274-6280 / 6290)  -> a 250 ms player poll here tests Cata's eight trigger boxes and throws the
//                                          player to the next platform with a knockback (Cata: force cast 84576 ->
//                                          84610 KNOCK_BACK_DEST). The 84610 aura gives the safe fall.
//   * Catch Fall (AT 6281, vehicle 45710) -> the same poll: below FallCatchZ a player dies while an encounter is in
//                                          progress (as in CataTC); otherwise he goes back to a platform. A player
//                                          thrown by a jet stream in the last 10 s goes to his landing point instead.
//   * Conclave energy (89898 / 89840)    -> a counter here, pushed to the councillors' mana every second (same 90 s /
//                                          23.5 s / 113.5 s timings); the ultimates drain it at 6 per second.
//   * Relentless Storm vehicles (47806 / 47807, 88899 distance check) -> the poll: in Al'Akir's phase 3 a player
//                                          beyond 110 yd is put back at 80 yd, a player below the old platform level
//                                          goes back up into the storm, and every player keeps Eye of the Storm
//                                          (82724, SPELL_AURA_FLY).
//   * Slipstreams (click, vehicle 1238)   -> the click stays (npc_totfw_slipstream); the poll also carries a player
//                                          who walks under one (3 yd 2D) once the Conclave is down and Al'Akir is out
//                                          of combat, to the same landing. Bots never click a spellclick npc.
//   * Center platform GO 207737         -> not spawned and not handled (the WMO is static terrain here; see the port
//                                          notes on MODF flag 0x1), so the platform does not shatter in phase 3.
//   * Override lights 2768 / 2810         -> not used (Cata Light ids); only the zone weather changes.
//   * Almost-full-strength emote         -> spoken by Nezir (text group 7) instead of the 21252 world trigger, whose
//                                          creature_text is shared with every other map.
//   * A raid of bots alone (LeadBots)     -> stays together: it is carried to Nezir, then to Rohash and Anshal as each
//                                          councillor before falls to 1 %, and to Al'Akir at the end. A councillor whose
//                                          turn it is not waits, and one at 1 % does not heal up. The jet streams leave
//                                          such a raid alone, a fall puts a bot back on the platform instead of
//                                          killing it, and Al'Akir's phase 3 is fought on his platform. With one
//                                          person in the raid none of this happens.

#include "AreaBoundary.h"
#include "Creature.h"
#include "CreatureAI.h"
#include "EventMap.h"
#include "GameObject.h"
#include "InstanceMapScript.h"
#include "InstanceScript.h"
#include "Map.h"
#include "Player.h"
#include "PlayerMovementMgr.h"
#include "ScriptMgr.h"
#include "TemporarySummon.h"
#include "Weather.h"
#include "throne_of_the_four_winds.h"
#include <cmath>
#include <map>

namespace ThroneOfTheFourWinds
{
ObjectData const creatureData[] =
{
    { BOSS_ANSHAL,                      DATA_ANSHAL                     },
    { BOSS_NEZIR,                       DATA_NEZIR                      },
    { BOSS_ROHASH,                      DATA_ROHASH                     },
    { BOSS_ALAKIR,                      DATA_ALAKIR                     },
    { NPC_WORLD_TRIGGER_INFINITE_AOI,   DATA_WORLD_TRIGGER_INFINITE_AOI },
    { NPC_LIGHTNING_STRIKE_TRIGGER,     DATA_LIGHTNING_STRIKE_TRIGGER   },
    { 0,                                0                               } // End
};

ObjectData const gameObjectData[] =
{
    { GO_SKYWALL_DJIN_HEALING,              DATA_SKYWALL_DJIN_HEALING       },
    { GO_SKYWALL_DJIN_FROST,                DATA_SKYWALL_DJIN_FROST         },
    { GO_SKYWALL_DJIN_TORNADO,              DATA_SKYWALL_DJIN_TORNADO       },
    { GO_SKYWALL_WIND_DRAFT_EFFECT_CENTER,  DATA_SKYWALL_WIND_DRAFT_EFFECT  },
    { 0,                                    0                               } // End
};

enum Events
{
    EVENT_ENERGIZE = 1,
    EVENT_ENERGY_DRAIN,
    EVENT_ANNOUNCE_ALMOST_FULL_STRENGTH,
    EVENT_CONCLAVE_AT_FULL_STRENGTH,
    EVENT_BERSERK_CONCLAVE,
    EVENT_CHECK_PLAYERS,
    EVENT_LEAD_BOTS
};

enum Texts
{
    SAY_ANNOUNCE_ALMOST_FULL_STRENGTH = 7    // Nezir (see the header comment)
};

enum Platforms
{
    PLATFORM_ENTRANCE = 0,
    PLATFORM_ANSHAL,
    PLATFORM_NEZIR,
    PLATFORM_ROHASH,
    MAX_OUTER_PLATFORMS
};

Position const OuterPlatforms[MAX_OUTER_PLATFORMS] =
{
    EntrancePlatformPos,
    AnshalPlatformPos,
    NezirPlatformPos,
    RohashPlatformPos
};

// Cata's jet-stream area triggers: box centre, yaw of the long side, and the platforms it links.
struct JetStreamBox
{
    uint32 AreaTriggerId;
    Position Center;
    Platforms From;
    Platforms To;
};

JetStreamBox const JetStreams[] =
{
    { 6274, { -237.175f,  869.698f, 196.879f, 5.505f  }, PLATFORM_ENTRANCE, PLATFORM_ANSHAL   },
    { 6275, { -102.561f,  1002.24f, 196.898f, 5.492f  }, PLATFORM_ANSHAL,   PLATFORM_ENTRANCE },
    { 6276, {  4.32639f,  999.497f, 196.898f, 0.7664f }, PLATFORM_ANSHAL,   PLATFORM_NEZIR    },
    { 6277, {  134.491f,  865.844f, 196.898f, 0.789f  }, PLATFORM_NEZIR,    PLATFORM_ANSHAL   },
    { 6278, {  134.043f,  762.328f, 196.898f, 5.453f  }, PLATFORM_NEZIR,    PLATFORM_ROHASH   },
    { 6279, {  2.23785f,  629.523f, 196.898f, 5.445f  }, PLATFORM_ROHASH,   PLATFORM_NEZIR    },
    { 6280, { -103.538f,  629.781f, 196.878f, 0.8079f }, PLATFORM_ROHASH,   PLATFORM_ENTRANCE },
    { 6290, { -234.385f,  764.297f, 196.878f, 0.7943f }, PLATFORM_ENTRANCE, PLATFORM_ROHASH   }
};

// Cata trigger box size (length along the yaw, width, height).
float const JetStreamBoxLength = 50.35f;
float const JetStreamBoxWidth = 22.79f;
float const JetStreamBoxHeight = 20.2f;
// A throw lands this far from the destination platform's centre, on the side it came from.
float const JetStreamLandingInset = 30.0f;
float const JetStreamSpeedZ = 50.0f;
float const ClientGravity = 19.2911f;
uint32 const JetStreamCooldownMs = 3 * IN_MILLISECONDS;
uint32 const JetStreamGraceMs = 10 * IN_MILLISECONDS;

// Cata's catch-fall trigger (6281) tops out at 178.65; Al'Akir's floor is at 191.
float const FallCatchZ = 178.0f;

// A slipstream hangs 10 yd over its platform: a player within 3 yd of the spot under it rides it.
float const SlipstreamUseRange = 3.0f;
float const SlipstreamUseHeight = 14.0f;

// Al'Akir phase 3 (CataTC RelentlessStormTargetSelector / RelentlessStormTeleportReferencePos).
float const RelentlessStormMaxDistance = 110.0f;
float const RelentlessStormReturnDistance = 80.0f;
float const RelentlessStormFloorRadius = 75.0f;
float const RelentlessStormFloorZ = 200.0f;

// A raid of bots alone fights one councillor after the other, in this order.
struct BotTurn
{
    uint32 Data;
    uint32 Entry;
    Platforms From;
    Platforms On;
};

BotTurn const BotTurns[] =
{
    { DATA_NEZIR,  BOSS_NEZIR,  PLATFORM_ENTRANCE, PLATFORM_NEZIR  },
    { DATA_ROHASH, BOSS_ROHASH, PLATFORM_NEZIR,    PLATFORM_ROHASH },
    { DATA_ANSHAL, BOSS_ANSHAL, PLATFORM_ROHASH,   PLATFORM_ANSHAL }
};

// Seconds out of combat before such a raid is carried on: all alive, and with dead among them.
uint32 const BotRestSeconds = 20;
uint32 const BotRestWithDeadSeconds = 120;
// Seconds between a councillor's fall and the way to the next.
uint32 const BotTurnSeconds = 2;
float const BotLandingSpread = 5.0f;

Position GetPlatformLanding(Platforms fromPlatform, Platforms toPlatform)
{
    Position const& from = OuterPlatforms[fromPlatform];
    Position const& to = OuterPlatforms[toPlatform];
    float const angle = to.GetAngle(&from);
    return { to.GetPositionX() + JetStreamLandingInset * std::cos(angle),
        to.GetPositionY() + JetStreamLandingInset * std::sin(angle), to.GetPositionZ() + 0.5f, angle + float(M_PI) };
}

Position GetJetStreamLanding(JetStreamBox const& jet)
{
    return GetPlatformLanding(jet.From, jet.To);
}

bool IsInJetStreamBox(Player const* player, JetStreamBox const& jet)
{
    float const dx = player->GetPositionX() - jet.Center.GetPositionX();
    float const dy = player->GetPositionY() - jet.Center.GetPositionY();
    float const dz = player->GetPositionZ() - jet.Center.GetPositionZ();
    if (std::fabs(dz) > JetStreamBoxHeight / 2.0f)
        return false;

    float const c = std::cos(jet.Center.GetOrientation());
    float const s = std::sin(jet.Center.GetOrientation());
    float const along = dx * c + dy * s;
    float const across = -dx * s + dy * c;
    return std::fabs(along) <= JetStreamBoxLength / 2.0f && std::fabs(across) <= JetStreamBoxWidth / 2.0f;
}

class instance_throne_of_the_four_winds : public InstanceMapScript
{
public:
    instance_throne_of_the_four_winds() : InstanceMapScript(TotFWScriptName, MapThroneOfTheFourWinds) { }

    struct instance_throne_of_the_four_winds_InstanceMapScript : public InstanceScript
    {
        instance_throne_of_the_four_winds_InstanceMapScript(Map* map) : InstanceScript(map)
        {
            SetHeaders(DataHeader);
            SetBossNumber(EncounterCount);
            LoadObjectData(creatureData, gameObjectData);
            _conclaveEnergy = 0;
            _alakirPhase = ALAKIR_PHASE_NONE;
            _timeMs = 0;
            _events.ScheduleEvent(EVENT_CHECK_PLAYERS, 250ms);
            _events.ScheduleEvent(EVENT_LEAD_BOTS, 1s);
        }

        void OnCreatureCreate(Creature* creature) override
        {
            InstanceScript::OnCreatureCreate(creature);

            switch (creature->GetEntry())
            {
                case BOSS_ALAKIR:
                    if (GetBossState(DATA_CONCLAVE_OF_WIND) != DONE)
                        creature->SetImmuneToPC(true);
                    break;
                // Summoned by the Ravenous Creeper trigger: Anshal keeps them for Soothing Breeze / Toxic Spores.
                case NPC_RAVENOUS_CREEPER:
                    if (Creature* anshal = GetCreature(DATA_ANSHAL))
                        if (anshal->IsAIEnabled)
                            anshal->AI()->JustSummoned(creature);
                    break;
                // Summoned by Al'Akir's own summons (Ice Storm mover, Stormling pre-effect): Al'Akir tracks them.
                case NPC_ICE_STORM:
                case NPC_STORMLING:
                    if (Creature* alakir = GetCreature(DATA_ALAKIR))
                        if (alakir->IsAIEnabled)
                            alakir->AI()->JustSummoned(creature);
                    break;
                default:
                    break;
            }
        }

        void OnPlayerEnter(Player* player) override
        {
            InstanceScript::OnPlayerEnter(player);

            if (GetBossState(DATA_ALAKIR) == DONE)
                player->CastSpell(player, SPELL_SERENITY, true);
        }

        void OnUnitDeath(Unit* unit) override
        {
            // As in CataTC: a player who dies here is out of bounds, so releasing goes straight to the graveyard.
            if (Player* player = unit->ToPlayer())
                player->SetPlayerFlag(PLAYER_FLAGS_IS_OUT_OF_BOUNDS);
        }

        bool SetBossState(uint32 type, EncounterState state) override
        {
            if (!InstanceScript::SetBossState(type, state))
                return false;

            switch (type)
            {
                case DATA_CONCLAVE_OF_WIND:
                    if (state == IN_PROGRESS)
                    {
                        for (uint32 data : { DATA_ANSHAL, DATA_NEZIR, DATA_ROHASH })
                            if (Creature* councillor = GetCreature(data))
                                if (councillor->IsAIEnabled)
                                    councillor->AI()->DoZoneInCombat(nullptr, 600.0f);

                        SetConclaveEnergy(0);
                        _events.ScheduleEvent(EVENT_ENERGIZE, 1s);
                        _events.ScheduleEvent(EVENT_ANNOUNCE_ALMOST_FULL_STRENGTH, 80s);
                        _events.ScheduleEvent(EVENT_CONCLAVE_AT_FULL_STRENGTH, 90s);
                        _events.ScheduleEvent(EVENT_BERSERK_CONCLAVE, 8min);
                        break;
                    }

                    for (uint32 data : { DATA_SKYWALL_DJIN_TORNADO, DATA_SKYWALL_DJIN_FROST,
                        DATA_SKYWALL_DJIN_HEALING })
                        if (GameObject* effect = GetGameObject(data))
                            effect->SetGoState(GO_STATE_READY);

                    _events.CancelEvent(EVENT_ENERGIZE);
                    _events.CancelEvent(EVENT_ENERGY_DRAIN);
                    _events.CancelEvent(EVENT_ANNOUNCE_ALMOST_FULL_STRENGTH);
                    _events.CancelEvent(EVENT_CONCLAVE_AT_FULL_STRENGTH);
                    _events.CancelEvent(EVENT_BERSERK_CONCLAVE);
                    SetConclaveEnergy(0);

                    if (state == DONE)
                    {
                        if (Creature* alakir = GetCreature(DATA_ALAKIR))
                        {
                            alakir->SetImmuneToPC(false);
                            if (alakir->IsAIEnabled)
                                alakir->AI()->DoAction(ACTION_CONCLAVE_DEFEATED);
                        }
                    }
                    break;
                case DATA_ALAKIR:
                    if (state == IN_PROGRESS)
                        break;

                    _alakirPhase = ALAKIR_PHASE_NONE;
                    for (auto const& ref : instance->GetPlayers())
                        if (Player* player = ref.GetSource())
                            if (player->IsAlive() && player->HasAura(SPELL_EYE_OF_THE_STORM))
                                player->AddAura(SPELL_SLIPSTREAM_SAFE_FALL, player);
                    DoRemoveAurasDueToSpellOnPlayers(SPELL_EYE_OF_THE_STORM);
                    if (state == DONE)
                        instance->SetZoneWeather(ZONE_ID_THRONE_OF_THE_FOUR_WINDS, WEATHER_STATE_FOG, 0.0f);
                    else
                        instance->SetZoneWeather(ZONE_ID_THRONE_OF_THE_FOUR_WINDS, WEATHER_STATE_FINE, 0.0f);
                    break;
                default:
                    break;
            }

            return true;
        }

        void SetData(uint32 type, uint32 value) override
        {
            switch (type)
            {
                case DATA_ACID_RAIN_WEATHER:
                    if (value == IN_PROGRESS)
                        instance->SetZoneWeather(ZONE_ID_THRONE_OF_THE_FOUR_WINDS, WEATHER_STATE_HEAVY_RAIN, 1.0f);
                    else
                        instance->SetZoneWeather(ZONE_ID_THRONE_OF_THE_FOUR_WINDS, WEATHER_STATE_FINE, 0.0f);
                    break;
                case DATA_ALAKIR_PHASE:
                    _alakirPhase = value;
                    break;
                default:
                    break;
            }
        }

        uint32 GetData(uint32 type) const override
        {
            if (type == DATA_ALAKIR_PHASE)
                return _alakirPhase;
            if (type == DATA_CONCLAVE_BOT_TARGET)
                return _botTarget;

            return 0;
        }

        void Update(uint32 diff) override
        {
            _timeMs += diff;
            _events.Update(diff);

            while (uint32 eventId = _events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_ENERGIZE:
                        SetConclaveEnergy(_conclaveEnergy + 1);
                        _events.Repeat(1s);
                        break;
                    case EVENT_ENERGY_DRAIN:
                        SetConclaveEnergy(_conclaveEnergy > 6 ? _conclaveEnergy - 6 : 0);
                        if (_conclaveEnergy)
                            _events.Repeat(1s);
                        break;
                    case EVENT_ANNOUNCE_ALMOST_FULL_STRENGTH:
                        if (Creature* nezir = GetCreature(DATA_NEZIR))
                            if (nezir->IsAIEnabled)
                                nezir->AI()->Talk(SAY_ANNOUNCE_ALMOST_FULL_STRENGTH);
                        break;
                    case EVENT_CONCLAVE_AT_FULL_STRENGTH:
                        SetConclaveEnergy(CONCLAVE_MAX_ENERGY);
                        for (uint32 data : { DATA_ANSHAL, DATA_NEZIR, DATA_ROHASH })
                            if (Creature* councillor = GetCreature(data))
                                if (councillor->IsAIEnabled)
                                    councillor->AI()->DoAction(ACTION_CONCLAVE_AT_FULL_STRENGTH);

                        _events.CancelEvent(EVENT_ENERGIZE);
                        _events.ScheduleEvent(EVENT_ENERGY_DRAIN, 3500ms);
                        _events.ScheduleEvent(EVENT_ENERGIZE, 23500ms);
                        _events.ScheduleEvent(EVENT_ANNOUNCE_ALMOST_FULL_STRENGTH, 103500ms);
                        _events.Repeat(113500ms);
                        break;
                    case EVENT_BERSERK_CONCLAVE:
                        for (uint32 data : { DATA_ANSHAL, DATA_NEZIR, DATA_ROHASH })
                            if (Creature* councillor = GetCreature(data))
                                councillor->CastSpell(councillor, SPELL_BERSERK, true);
                        break;
                    case EVENT_CHECK_PLAYERS:
                        CheckPlayers();
                        _events.Repeat(250ms);
                        break;
                    case EVENT_LEAD_BOTS:
                        LeadBots();
                        _events.Repeat(1s);
                        break;
                    default:
                        break;
                }
            }
        }

    private:
        struct JetStreamState
        {
            uint32 CooldownEnd = 0;
            uint32 GraceEnd = 0;
            Position Landing;
        };

        EventMap _events;
        std::map<ObjectGuid, JetStreamState> _jetStreams;
        uint32 _conclaveEnergy;
        uint32 _alakirPhase;
        uint32 _timeMs;
        uint32 _botTarget = 0;      // entry of the councillor whose turn it is
        uint32 _botSeconds = 0;
        bool _botsAlone = false;

        void SetConclaveEnergy(uint32 energy)
        {
            _conclaveEnergy = std::min<uint32>(energy, CONCLAVE_MAX_ENERGY);
            for (uint32 data : { DATA_ANSHAL, DATA_NEZIR, DATA_ROHASH })
            {
                if (Creature* councillor = GetCreature(data))
                {
                    councillor->SetMaxPower(POWER_MANA, CONCLAVE_MAX_ENERGY);
                    councillor->SetPower(POWER_MANA, _conclaveEnergy);
                }
            }
        }

        Position const& GetCatchFallDestination(Player const* player) const
        {
            if (GetBossState(DATA_CONCLAVE_OF_WIND) != DONE)
                return EntranceLandingPos;

            Position const* best = &OuterPlatforms[PLATFORM_ENTRANCE];
            for (Position const& platform : OuterPlatforms)
                if (player->GetExactDist2d(&platform) < player->GetExactDist2d(best))
                    best = &platform;

            return *best;
        }

        void ThrowPlayer(Player* player, JetStreamBox const& jet)
        {
            Position const landing = GetJetStreamLanding(jet);
            float const dx = landing.GetPositionX() - player->GetPositionX();
            float const dy = landing.GetPositionY() - player->GetPositionY();
            float const dz = landing.GetPositionZ() - player->GetPositionZ();
            float const dist = std::sqrt(dx * dx + dy * dy);
            if (dist < 1.0f)
                return;

            // Flight time of a launch at JetStreamSpeedZ that comes down dz higher, then the horizontal speed that
            // covers dist in that time.
            float const root = std::sqrt(std::max(0.0f, JetStreamSpeedZ * JetStreamSpeedZ - 2.0f * ClientGravity * dz));
            float const flightTime = (JetStreamSpeedZ + root) / ClientGravity;
            float const speedXY = dist / flightTime;

            JetStreamState& state = _jetStreams[player->GetGUID()];
            state.CooldownEnd = _timeMs + JetStreamCooldownMs;
            state.GraceEnd = _timeMs + JetStreamGraceMs;
            state.Landing = landing;

            player->AddAura(SPELL_JET_STREAM_TRIGGERED, player);
            player->KnockbackFrom(player->GetPositionX() - dx / dist, player->GetPositionY() - dy / dist, speedXY,
                JetStreamSpeedZ);
        }

        void CheckRelentlessStorm(Player* player)
        {
            if (!player->HasAura(SPELL_EYE_OF_THE_STORM))
                player->AddAura(SPELL_EYE_OF_THE_STORM, player);

            float const dist = player->GetExactDist2d(&AlakirPlatformPos);
            if (dist > RelentlessStormMaxDistance)
            {
                float const angle = AlakirPlatformPos.GetAngle(player);
                float const z = std::max(player->GetPositionZ(), RelentlessStormFloorZ + 20.0f);
                player->AddAura(SPELL_SLIPSTREAM_SAFE_FALL, player);
                float const x = AlakirPlatformPos.GetPositionX() + RelentlessStormReturnDistance * std::cos(angle);
                float const y = AlakirPlatformPos.GetPositionY() + RelentlessStormReturnDistance * std::sin(angle);
                player->NearTeleportTo(x, y, z, angle + float(M_PI));
            }
            else if ((dist < RelentlessStormFloorRadius && player->GetPositionZ() < RelentlessStormFloorZ) ||
                player->GetPositionZ() < FallCatchZ)
            {
                Position const pos = GetRelentlessStormPosition();
                player->AddAura(SPELL_SLIPSTREAM_SAFE_FALL, player);
                player->NearTeleportTo(pos.GetPositionX(), pos.GetPositionY(), pos.GetPositionZ(),
                    pos.GetOrientation());
            }
        }

        // The slipstreams' click (npc_totfw_slipstream) on foot: once the Conclave is down and while Al'Akir is out of
        // combat, a player who walks under a slipstream lands where the click would put him. Bots never click a
        // spellclick npc, so this is their way to Al'Akir.
        bool CheckSlipstreams(Player* player)
        {
            if (GetBossState(DATA_CONCLAVE_OF_WIND) != DONE)
                return false;

            Creature* alakir = GetCreature(DATA_ALAKIR);
            if (!alakir || alakir->IsInCombat())
                return false;

            for (Position const& slipstream : SlipstreamPositions)
            {
                if (player->GetExactDist2d(&slipstream) > SlipstreamUseRange ||
                    std::fabs(player->GetPositionZ() - slipstream.GetPositionZ()) > SlipstreamUseHeight)
                    continue;

                Position const landing = GetSlipstreamLanding(alakir->GetHomePosition(), alakir->GetCombatReach(),
                    slipstream);
                player->AddAura(SPELL_SLIPSTREAM_SAFE_FALL, player);
                player->NearTeleportTo(landing.GetPositionX(), landing.GetPositionY(), landing.GetPositionZ(),
                    landing.GetOrientation());
                return true;
            }

            return false;
        }

        // The next place of a raid of bots alone.
        void LeadBots()
        {
            _botsAlone = IsRaidOfBots(instance);
            if (!_botsAlone || GetBossState(DATA_CONCLAVE_OF_WIND) != IN_PROGRESS)
                _botTarget = 0;

            if (!_botsAlone)
                return;

            if (GetBossState(DATA_CONCLAVE_OF_WIND) == IN_PROGRESS)
            {
                LeadBotsInConclave();
                return;
            }

            if (GetBossState(DATA_CONCLAVE_OF_WIND) != DONE)
            {
                BotTurn const& first = BotTurns[0];
                RestAndCarry(OuterPlatforms[first.On], ConclavePlatformRadius, GetPlatformLanding(first.From, first.On));
                return;
            }

            Creature* alakir = GetCreature(DATA_ALAKIR);
            if (GetBossState(DATA_ALAKIR) != DONE && alakir && alakir->IsAlive())
                RestAndCarry(AlakirPlatformPos, AlakirPlatformRadius,
                    GetSlipstreamLanding(alakir->GetHomePosition(), alakir->GetCombatReach(), SlipstreamPositions[2]));
        }

        void LeadBotsInConclave()
        {
            for (BotTurn const& turn : BotTurns)
            {
                Creature* councillor = GetCreature(turn.Data);
                if (!councillor || !councillor->IsAlive() || !councillor->IsAIEnabled ||
                    councillor->AI()->GetData(DATA_IS_GATHERING_STRENGTH))
                    continue;

                if (_botTarget != turn.Entry)
                {
                    _botTarget = turn.Entry;
                    _botSeconds = 0;
                    return;
                }

                if (++_botSeconds >= BotTurnSeconds)
                    CarryBots(OuterPlatforms[turn.On], ConclavePlatformRadius, GetPlatformLanding(turn.From, turn.On),
                        true);
                return;
            }
        }

        // Out of combat: some time to raise the dead, eat and drink, then on to the next platform.
        void RestAndCarry(Position const& platform, float radius, Position const& landing)
        {
            bool isAway = false;
            bool hasDead = false;
            for (auto const& ref : instance->GetPlayers())
            {
                Player* player = ref.GetSource();
                if (!player || player->IsGameMaster())
                    continue;

                if (player->GetMovementMgr().IsBeingTeleported() || player->IsInCombat())
                {
                    _botSeconds = 0;
                    return;
                }

                if (!player->IsAlive())
                    hasDead = true;
                else if (player->GetExactDist2d(&platform) > radius)
                    isAway = true;
            }

            if (!isAway)
            {
                _botSeconds = 0;
                return;
            }

            if (++_botSeconds < (hasDead ? BotRestWithDeadSeconds : BotRestSeconds))
                return;

            _botSeconds = 0;
            CarryBots(platform, radius, landing, false);
        }

        void CarryBots(Position const& platform, float radius, Position const& landing, bool withDead)
        {
            for (auto const& ref : instance->GetPlayers())
            {
                Player* player = ref.GetSource();
                if (!player || player->IsGameMaster() || player->GetMovementMgr().IsBeingTeleported() ||
                    player->GetExactDist2d(&platform) <= radius)
                    continue;

                if (!player->IsAlive() && (!withDead || player->HasPlayerFlag(PLAYER_FLAGS_GHOST)))
                    continue;

                PutOnPlatform(player, landing);
            }
        }

        void PutOnPlatform(Player* player, Position const& landing)
        {
            float const angle = frand(0.0f, 2.0f * float(M_PI));
            float const distance = frand(0.0f, BotLandingSpread);
            player->NearTeleportTo(landing.GetPositionX() + distance * std::cos(angle),
                landing.GetPositionY() + distance * std::sin(angle), landing.GetPositionZ(), landing.GetOrientation());
        }

        // A bot fell off a platform in a fight: it stands on it again. Bots do not see the edge.
        void CatchBot(Player* player)
        {
            if (GetBossState(DATA_CONCLAVE_OF_WIND) == IN_PROGRESS)
            {
                for (BotTurn const& turn : BotTurns)
                    if (turn.Entry == _botTarget || !_botTarget)
                    {
                        PutOnPlatform(player, GetPlatformLanding(turn.From, turn.On));
                        return;
                    }
            }

            Creature* alakir = GetCreature(DATA_ALAKIR);
            PutOnPlatform(player, GetSlipstreamLanding(AlakirPlatformPos, alakir ? alakir->GetCombatReach() : 0.0f,
                SlipstreamPositions[2]));
        }

        void CheckPlayers()
        {
            for (auto const& ref : instance->GetPlayers())
            {
                Player* player = ref.GetSource();
                if (!player || !player->IsAlive() || player->GetMovementMgr().IsBeingTeleported() ||
                    player->IsGameMaster())
                    continue;

                if (_alakirPhase == ALAKIR_PHASE_THREE && !_botsAlone)
                {
                    CheckRelentlessStorm(player);
                    continue;
                }

                // Wind Burst of phase 3 lets everybody fly, but a raid of bots stays on the ground.
                if (_alakirPhase == ALAKIR_PHASE_THREE)
                    player->RemoveAurasDueToSpell(SPELL_EYE_OF_THE_STORM);

                auto itr = _jetStreams.find(player->GetGUID());

                if (player->GetPositionZ() < FallCatchZ)
                {
                    if (itr != _jetStreams.end() && itr->second.GraceEnd > _timeMs)
                    {
                        Position const landing = itr->second.Landing;
                        itr->second.GraceEnd = 0;
                        player->NearTeleportTo(landing.GetPositionX(), landing.GetPositionY(), landing.GetPositionZ(),
                            landing.GetOrientation());
                    }
                    else if (IsEncounterInProgress() && _botsAlone)
                        CatchBot(player);
                    else if (IsEncounterInProgress())
                    {
                        player->SetPlayerFlag(PLAYER_FLAGS_IS_OUT_OF_BOUNDS);
                        player->KillSelf();
                    }
                    else
                    {
                        Position const& dest = GetCatchFallDestination(player);
                        player->AddAura(SPELL_SLIPSTREAM_SAFE_FALL, player);
                        player->NearTeleportTo(dest.GetPositionX(), dest.GetPositionY(), dest.GetPositionZ(),
                            dest.GetOrientation());
                    }
                    continue;
                }

                if (itr != _jetStreams.end() && itr->second.CooldownEnd > _timeMs)
                    continue;

                if (CheckSlipstreams(player) || _botsAlone)
                    continue;

                for (JetStreamBox const& jet : JetStreams)
                {
                    if (!IsInJetStreamBox(player, jet))
                        continue;

                    ThrowPlayer(player, jet);
                    break;
                }
            }
        }
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_throne_of_the_four_winds_InstanceMapScript(map);
    }
};
}

void AddSC_instance_throne_of_the_four_winds()
{
    using namespace ThroneOfTheFourWinds;
    new instance_throne_of_the_four_winds();
}
