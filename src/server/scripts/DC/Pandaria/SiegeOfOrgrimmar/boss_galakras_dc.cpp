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
 * Siege of Orgrimmar - Galakras
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/SiegeOfOrgrimmar/boss_galakras.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   boss_soo_galakras                  creature 72249
 *   npc_soo_beach_leader               creatures 72302, 72311, 73910, 72560, 72561, 73909
 *   npc_soo_beach_soldier              creatures 72581, 72579, 72580, 72549, 72548, 72534
 *   npc_soo_dagryn                     creature 72356
 *   npc_soo_krugruk                    creature 72357
 *   npc_soo_thranok                    creature 72355
 *   npc_soo_korgra                     creature 72456
 *   npc_soo_dragonmaw_bonecrusher      creature 72945
 *   npc_soo_dragonmaw_flagbearer       creature 72942
 *   npc_soo_dragonmaw_war_banner       creature 73088
 *   npc_soo_dragonmaw_tidal_shaman     creature 72958
 *   npc_soo_healing_tide_totem         creatures 73086, 73094
 *   npc_soo_dragonmaw_flameslinger     creature 72353
 *   npc_soo_dragonmaw_grunt            creature 72941
 *   npc_soo_dragonmaw_tower_grunt      creature 73530
 *   npc_soo_dragonmaw_proto_drake      creature 72943
 *   npc_soo_dragonmaw_ebon_stalker     creature 72352
 *   npc_soo_tower_demolisher           creature 72947
 *   npc_soo_demolitions_expert         creature 73550
 *   npc_soo_anti_air_turret            creature 72408
 *   npc_soo_tower_rope                 creature 73920
 *   spell_soo_shattering_roar          spell 147204
 *   spell_soo_healing_tide             spell 146726
 *   spell_soo_bombard                  spell 148311
 *   spell_soo_flame_arrows             spell 146763
 *   spell_soo_bots_stand_firm          spells 147688, 147824
 *
 * Zaela flies over the beach on Galakras, out of reach. The Dragonmaw come down to the beach in waves, while a
 * demolitions expert blows open one tower after the other. Once the defenders of a tower are dead, its turret shoots at
 * Galakras. Hit from both towers he comes down to the beach, and the fight against him begins.
 *
 * DC deltas vs LoA:
 *   * The state of the two towers (work of the expert, strength of the defenders) is kept by Galakras' script. The
 *     strength is a number on an aura of those in the tower instead of the alternate power bar.
 *   * In a tower is who stands in it (place and height), not who wears an aura. Those on the beach and those in a tower
 *     do not see each other as enemies.
 *   * The turrets are used by talking to them. One click is one shot, no vehicle and no trajectory. If nobody shoots, a
 *     soldier does it himself after a while. The ropes are used by talking to them as well.
 *   * Nobody in an open tower for a while: a party of bots is set down on its top and comes back once it is taken. The
 *     rest of the defenders gives up after their captain's death.
 *   * The leaders of the beach do not die. One who is down to his last health falls, and the raid has lost.
 *   * Shattering Roar comes once per Bonecrusher (LoA has the same through a wrong event number).
 *   * Fracture ends when the Bonecrusher is stunned, as in LoA, and after 4 seconds if a bot is near him.
 *   * Muzzle Spray and Arcing Smash: three casts in a row out of the middle of the platform. They do not throw bots off
 *     the tower.
 *   * Arrows on the ground burn for 12 seconds (LoA 30), or they would lie by the dozen.
 *   * Flames of Galakrond: a ball that flies to the place of its target. If too few players stand in its way, bots near
 *     it count as well.
 *   * Pulsing Flames are seven blows of the script, so Galakras goes on hitting his victim meanwhile.
 *   * No new wave while more than 20 Dragonmaw are alive on the beach.
 *   * No bars, no achievements.
 */

#include "Containers.h"
#include "CreatureScript.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "Vehicle.h"
#include "siege_of_orgrimmar_dc.h"
#include "../pandaria_script_helpers.h"
#include <array>

using namespace SiegeOfOrgrimmar;
using namespace DCPandariaSoO;

namespace
{
enum GalakrasSpells : uint32
{
    // Galakras
    SPELL_FLAMES_MARK               = 147068,
    SPELL_FLAMES_BALL               = 146991,       // look
    SPELL_FLAMES_DOT                = 147029,
    SPELL_FLAMES_EXPLOSION          = 146992,
    SPELL_PULSING_FLAMES            = 147043,

    // The towers
    SPELL_TOWER_STRENGTH_SOUTH      = 148119,
    SPELL_TOWER_STRENGTH_NORTH      = 148120,
    SPELL_BOMB_SOUTH                = 147897,
    SPELL_BOMB_NORTH                = 147916,
    SPELL_GOT_THE_BOMB              = 147966,
    SPELL_BOMBARD                   = 148302,
    SPELL_SHOOT                     = 146773,
    SPELL_TURRET_SHOT               = 146488,       // look
    SPELL_MUZZLE_SPRAY              = 147825,
    SPELL_THUNDER_CLAP              = 147683,
    SPELL_ARCING_SMASH              = 147688,

    // The Dragonmaw
    SPELL_SHATTERING_CLEAVE         = 146849,
    SPELL_CRUSHERS_CALL_JUMP        = 146780,
    SPELL_SKULL_CRACKER             = 146848,
    SPELL_POISON_CLOUD              = 147706,
    SPELL_POISON_CLOUD_HIT          = 147705,
    SPELL_POISON_TIPPED_BLADES      = 146902,
    SPELL_CURSE_OF_VENOM            = 147711,
    SPELL_POISON_BLAST              = 146606,
    SPELL_SHATTERING_ROAR           = 147204,
    SPELL_FRACTURE                  = 146899,
    SPELL_WAR_BANNER                = 146735,
    SPELL_TIDAL_WAVE                = 148522,
    SPELL_TIDAL_WAVE_LOOK           = 148519,
    SPELL_TIDAL_WAVE_HIT            = 147820,
    SPELL_CHAIN_HEAL                = 146757,
    SPELL_HEALING_TIDE              = 146725,
    SPELL_FLAME_ARROWS              = 146763,
    SPELL_FLAME_ARROWS_HIT          = 146764,
    SPELL_FLAME_ARROWS_GROUND       = 146765,
    SPELL_THROW_AXE                 = 147669,
    SPELL_DRAGONS_CLEAVE            = 148025,
    SPELL_FLAME_BREATH              = 146776,
    SPELL_DRAKEFIRE                 = 148352,
    SPELL_SHADOW_STALK              = 146864,
    SPELL_SHADOW_ASSAULT            = 146868,

    // The leaders of the beach and their soldiers
    SPELL_VARIAN_CLEAVE             = 146741,
    SPELL_WINDRUNNER_SHOOT          = 146768,
    SPELL_WINDRUNNER_MULTI_SHOT     = 146772,
    SPELL_AETHAS_FIREBALL           = 146786,
    SPELL_FLAMESTRIKE               = 148849,
    SPELL_FLAMESTRIKE_HIT           = 148848,
    SPELL_JAINA_FROSTBOLT           = 146781,
    SPELL_BLIZZARD                  = 146782,
    SPELL_BLIZZARD_HIT              = 147431,
    SPELL_LORTHEMAR_CLEAVE          = 148321,
    SPELL_LORTHEMAR_ARCANE_SHOT     = 148232,
    SPELL_SOLDIER_FIREBALL          = 11839,        // stock
    SPELL_SOLDIER_RIFLE_SHOT        = 147990,

    // A stock picture: MoP's burning arrows are only drawn by the spell that hits.
    VISUAL_GROUND_FIRE              = 51195         // Cosmetic - Low Poly Fire
};

enum GalakrasTexts
{
    SAY_GALAKRAS_STAGGERS           = 0,
    SAY_GALAKRAS_IS_HIT             = 1,

    // Zaela. The groups without a line in the data stay silent.
    SAY_ZAELA_START                 = 3,
    SAY_ZAELA_WAVE_1                = 4,
    SAY_ZAELA_WAVE_2                = 5,
    SAY_ZAELA_SOUTH_OPEN            = 6,
    SAY_ZAELA_DEMOLISHER            = 7,
    SAY_ZAELA_DEMOLISHER_ORDER      = 8,
    SAY_ZAELA_SOUTH_TAKEN           = 10,
    SAY_ZAELA_NORTH_OPEN            = 11,
    SAY_ZAELA_NORTH_TAKEN           = 12,
    SAY_ZAELA_FALLS                 = 14,
    SAY_ZAELA_LEAVES                = 15,

    SAY_CAPTAIN_START               = 0,
    SAY_CAPTAIN_DEATH               = 1,

    SAY_AETHAS_FLAMESTRIKE          = 0,
    SAY_JAINA_BLIZZARD              = 3,

    SAY_EXPERT_BOMB                 = 1,
    SAY_EXPERT_WIRE                 = 2
};

enum GalakrasEvents
{
    // On the ground
    EVENT_FLAMES_OF_GALAKROND       = 1,
    EVENT_PULSING_FLAMES,

    // While he is in the air
    EVENT_NEXT_WAVE,
    EVENT_SEND_EXPERT,
    EVENT_TOWER_GRUNT,
    EVENT_CALL_DEMOLISHER,

    // The others
    EVENT_ABILITY_1,
    EVENT_ABILITY_2,
    EVENT_ABILITY_3
};

enum GalakrasActions
{
    ACTION_BEACH_VICTORY            = 50,           // the speaker of the shown side
    ACTION_BEACH_RESET,
    ACTION_TOWER_LOCK,                              // turret and rope
    ACTION_TOWER_UNLOCK,
    ACTION_DRAKE_FLY
};

enum GalakrasPoints
{
    POINT_LANDED                    = 1,
    POINT_PLACE,
    POINT_SKY
};

enum Tower : uint8
{
    TOWER_SOUTH                     = 0,
    TOWER_NORTH                     = 1,
    TOWER_COUNT                     = 2,
    TOWER_NONE                      = TOWER_COUNT
};

// The middle of everything between the leaders and the towers.
Position const BeachCenter          = { 1415.00f, -4850.00f, 20.00f, 5.00f };
float const BeachRadius             = 125.0f;

Position const FlyPoint             = { 1409.35f, -4822.68f, 97.50f, 5.00f };
float const DrakeHeight             = 81.55f;
Position const LandingPlace         = { 1407.28f, -4815.41f, 21.13f, 4.99f };
Position const FlamestrikePlace     = { 1422.34f, -4867.66f, 11.78f, 4.94f };
Position const BeachPlace           = { 1424.50f, -4885.00f, 11.30f, 1.60f };     // where those out of the towers go
Position const DemolisherSpawn      = { 1370.02f, -4713.43f, 28.49f, 5.05f };
Position const DemolisherPlace      = { 1407.65f, -4818.29f, 20.57f, 5.00f };

Position const WavePlaces[] =
{
    { 1407.28f, -4815.41f, 21.13f, 4.99f },
    { 1410.74f, -4809.28f, 21.66f, 4.99f },
    { 1401.52f, -4811.92f, 22.10f, 4.99f },
    { 1411.80f, -4804.24f, 22.08f, 4.99f },
    { 1405.63f, -4806.01f, 22.31f, 4.99f },
    { 1399.91f, -4807.64f, 22.57f, 4.99f }
};

using Wave = std::vector<uint32>;

Wave const Waves[] =
{
    { NPC_GALAKRAS_DRAGONMAW_FLAGBEARER, NPC_GALAKRAS_DRAGONMAW_GRUNT, NPC_GALAKRAS_DRAGONMAW_GRUNT,
        NPC_GALAKRAS_DRAGONMAW_BONECRUSHER, NPC_GALAKRAS_DRAGONMAW_BONECRUSHER },
    { NPC_DRAGONMAW_FLAMESLINGER, NPC_DRAGONMAW_FLAMESLINGER, NPC_GALAKRAS_DRAGONMAW_GRUNT,
        NPC_GALAKRAS_DRAGONMAW_GRUNT, NPC_GALAKRAS_DRAGONMAW_FLAGBEARER, NPC_GALAKRAS_DRAGONMAW_TIDAL_SHAMAN },
    { NPC_KORGRA_THE_SNAKE, NPC_GALAKRAS_DRAGONMAW_EBON_STALKER, NPC_GALAKRAS_DRAGONMAW_EBON_STALKER },
    { NPC_GALAKRAS_DRAGONMAW_PROTO_DRAKE, NPC_GALAKRAS_DRAGONMAW_PROTO_DRAKE },
    { NPC_HIGH_ENFORCER_THRANOK, NPC_GALAKRAS_DRAGONMAW_FLAGBEARER, NPC_GALAKRAS_DRAGONMAW_GRUNT,
        NPC_GALAKRAS_DRAGONMAW_TIDAL_SHAMAN },
    // From here on again and again.
    { NPC_GALAKRAS_DRAGONMAW_BONECRUSHER, NPC_GALAKRAS_DRAGONMAW_FLAGBEARER, NPC_GALAKRAS_DRAGONMAW_GRUNT },
    { NPC_GALAKRAS_DRAGONMAW_GRUNT, NPC_GALAKRAS_DRAGONMAW_FLAGBEARER, NPC_DRAGONMAW_FLAMESLINGER,
        NPC_DRAGONMAW_FLAMESLINGER, NPC_GALAKRAS_DRAGONMAW_TIDAL_SHAMAN },
    { NPC_GALAKRAS_DRAGONMAW_TIDAL_SHAMAN, NPC_GALAKRAS_DRAGONMAW_FLAGBEARER, NPC_GALAKRAS_DRAGONMAW_GRUNT,
        NPC_GALAKRAS_DRAGONMAW_BONECRUSHER },
    { NPC_GALAKRAS_DRAGONMAW_PROTO_DRAKE, NPC_GALAKRAS_DRAGONMAW_PROTO_DRAKE }
};
std::size_t const FirstRepeatedWave = 5;
uint32 const MostFoesOnBeach = 20;

struct TowerGuard
{
    uint32 Entry;
    Position Place;
};

struct TowerData
{
    uint32 Door, Turret, Rope;                      // DATA_...
    uint32 StrengthSpell, BombSpell;
    uint8 SayOpen, SayTaken;
    Position Top;                                   // the middle of the platform
    Position Bombarded;
    Position GruntSpawn, GruntPlace;                // heroic: he jumps down to the expert
    std::vector<Position> ExpertPath;
    std::vector<TowerGuard> Guards;
};

TowerData const Towers[TOWER_COUNT] =
{
    {
        DATA_PORTCULLIS_SOUTH, DATA_CANNON_SOUTH, DATA_ROPE_SOUTH, SPELL_TOWER_STRENGTH_SOUTH, SPELL_BOMB_SOUTH,
        SAY_ZAELA_SOUTH_OPEN, SAY_ZAELA_SOUTH_TAKEN,
        { 1363.08f, -4839.60f, 71.84f, 5.20f }, { 1372.33f, -4835.18f, 32.70f, 3.58f },
        { 1364.26f, -4858.18f, 71.45f, 5.90f }, { 1375.27f, -4863.27f, 30.68f, 2.00f },
        {
            { 1429.03f, -4910.97f, 11.57f }, { 1423.13f, -4905.76f, 11.34f }, { 1377.68f, -4907.71f, 12.70f },
            { 1373.30f, -4862.76f, 31.13f }, { 1370.92f, -4850.82f, 32.70f }
        },
        {
            { NPC_LIEUTENANT_KRUGRUK,       { 1363.16f, -4840.75f, 71.92f, 1.95f } },
            { NPC_DRAGONMAW_FLAMESLINGER,   { 1378.73f, -4846.43f, 71.78f, 5.20f } },
            { NPC_DRAGONMAW_FLAMESLINGER,   { 1366.40f, -4854.79f, 71.75f, 4.91f } },
            { NPC_DRAGONMAW_FLAMESLINGER,   { 1363.98f, -4856.54f, 71.57f, 5.28f } },
            { NPC_DRAGONMAW_FLAMESLINGER,   { 1352.89f, -4838.47f, 43.86f, 6.21f } },
            { NPC_DRAGONMAW_FLAMESLINGER,   { 1363.43f, -4830.00f, 37.71f, 4.50f } },
            { NPC_GALAKRAS_DRAGONMAW_GRUNT, { 1363.14f, -4839.79f, 33.13f, 5.34f } }
        }
    },
    {
        DATA_PORTCULLIS_NORTH, DATA_CANNON_NORTH, DATA_ROPE_NORTH, SPELL_TOWER_STRENGTH_NORTH, SPELL_BOMB_NORTH,
        SAY_ZAELA_NORTH_OPEN, SAY_ZAELA_NORTH_TAKEN,
        { 1462.71f, -4804.88f, 68.46f, 4.30f }, { 1450.51f, -4807.24f, 29.19f, 0.16f },
        { 1446.02f, -4815.35f, 68.20f, 5.14f }, { 1452.04f, -4830.92f, 29.01f, 1.10f },
        {
            { 1439.23f, -4887.82f, 10.71f }, { 1462.43f, -4868.72f, 23.21f }, { 1463.19f, -4859.78f, 26.07f },
            { 1459.48f, -4817.73f, 29.19f }
        },
        {
            { NPC_MASTER_CANNONEER_DAGRYN,  { 1454.31f, -4803.16f, 68.54f, 0.47f } },
            { NPC_DRAGONMAW_FLAMESLINGER,   { 1448.68f, -4814.89f, 68.38f, 4.01f } },
            { NPC_DRAGONMAW_FLAMESLINGER,   { 1451.18f, -4816.37f, 68.54f, 4.31f } },
            { NPC_DRAGONMAW_FLAMESLINGER,   { 1464.84f, -4821.24f, 68.46f, 4.44f } },
            { NPC_DRAGONMAW_FLAMESLINGER,   { 1458.17f, -4795.58f, 40.45f, 5.20f } },
            { NPC_DRAGONMAW_FLAMESLINGER,   { 1470.42f, -4801.08f, 34.23f, 3.62f } },
            { NPC_GALAKRAS_DRAGONMAW_GRUNT, { 1461.85f, -4805.22f, 29.75f, 4.22f } }
        }
    }
};

uint32 const CaptainStrength = 40;                  // of 100
uint32 const GuardStrength = 10;

// The tower somebody stands in. The rooms below are narrower than the platform; the expert at the door is outside.
Tower TowerOf(Position const& place)
{
    for (uint8 i = 0; i < TOWER_COUNT; ++i)
    {
        float const height = place.GetPositionZ();
        float const radius = height >= 36.0f ? 20.0f : 9.5f;
        if (height >= 28.5f && height < 90.0f && place.GetExactDist2d(&Towers[i].Top) < radius)
            return Tower(i);
    }

    return TOWER_NONE;
}

// Those who speak for the raid's side.
uint32 GetSpeaker(InstanceScript const* instance)
{
    return GetTeam(instance) == TEAM_ALLIANCE ? DATA_JAINA : DATA_LORTHEMAR;
}

uint32 const Leaders[] = { DATA_JAINA, DATA_VARIAN, DATA_VEREESA, DATA_LORTHEMAR, DATA_SYLVANAS, DATA_AETHAS };

struct BeachLine
{
    Milliseconds Delay;                             // after the line before it
    uint32 Speaker;                                 // DATA_...
    uint8 Group;
};

std::vector<BeachLine> const IntroAlliance =
{
    { 0ms,     DATA_VARIAN, 0 }, { 6000ms,  DATA_JAINA,  0 }, { 3600ms, DATA_VARIAN, 1 }, { 11100ms, DATA_JAINA, 1 },
    { 5100ms,  DATA_VARIAN, 2 }, { 6100ms,  DATA_VARIAN, 3 }
};

std::vector<BeachLine> const IntroHorde =
{
    { 0ms,     DATA_LORTHEMAR, 0 }, { 4700ms, DATA_SYLVANAS,  0 }, { 5000ms, DATA_SYLVANAS,  1 },
    { 6000ms,  DATA_LORTHEMAR, 1 }, { 6100ms, DATA_LORTHEMAR, 2 }, { 6200ms, DATA_LORTHEMAR, 3 }
};
Milliseconds const IntroEnd = 3s;

std::vector<BeachLine> const VictoryAlliance =
{
    { 1000ms, DATA_JAINA, 6 }, { 1800ms, DATA_VARIAN, 5 }, { 3500ms, DATA_JAINA, 7 }, { 9700ms, DATA_VARIAN, 6 }
};

std::vector<BeachLine> const VictoryHorde =
{
    { 1000ms, DATA_LORTHEMAR, 7 }, { 1800ms, DATA_SYLVANAS, 5 }, { 3500ms, DATA_LORTHEMAR, 8 },
    { 9700ms, DATA_SYLVANAS, 6 }
};
}

struct boss_soo_galakras : public SoOBossAI
{
    boss_soo_galakras(Creature* creature) : SoOBossAI(creature, DATA_GALAKRAS, BeachCenter, BeachRadius)
    {
        scheduler.ClearValidator();
        MakeSteadfast(me);
    }

    bool IsInTheAir() const { return _phase == PHASE_SKY; }

    void DamageDealt(Unit* victim, uint32& damage, DamageEffectType type, SpellSchoolMask /*mask*/) override
    {
        // It grows with every pulse and hits everybody
        if (_isPulsing && type == SPELL_DIRECT_DAMAGE)
            damage = uint32(SpareBot(victim, int32(damage), 3));
    }

    // The speaker of the raid's side has given the sign.
    void StartBattle()
    {
        if (_phase != PHASE_IDLE || !me->IsAlive() || !instance->CheckRequiredBosses(DATA_GALAKRAS))
            return;

        _phase = PHASE_SKY;
        me->setActive(true);
        instance->SetBossState(DATA_GALAKRAS, IN_PROGRESS);
        DCPandaria::SayIfText(GetZaela(), SAY_ZAELA_START);

        _battle.ScheduleEvent(EVENT_NEXT_WAVE, 1500ms);
        _battle.ScheduleEvent(EVENT_SEND_EXPERT, 1s);
        if (IsHeroic())
            _battle.ScheduleEvent(EVENT_TOWER_GRUNT, 6s);
    }

    // One of the leaders is down.
    void LoseBeach()
    {
        if (_phase != PHASE_IDLE)
            _isBeachLost = true;
    }

    // The closest Dragonmaw on the ground around a place.
    Creature* FindFoe(Position const& place, float range) const
    {
        Creature* closest = nullptr;
        for (ObjectGuid const& guid : summons)
            if (Creature* foe = me->GetMap()->GetCreature(guid))
                if (foe->IsAlive() && foe->GetFaction() == FactionDragonmaw && TowerOf(foe->GetPosition()) == TOWER_NONE
                    && foe->GetPositionZ() < 50.0f && foe->GetExactDist2d(&place) < range)
                {
                    range = foe->GetExactDist2d(&place);
                    closest = foe;
                }

        return closest;
    }

    void ForFoesNear(WorldObject const* object, float radius, std::function<void(Creature*)> const& function) const
    {
        for (ObjectGuid const& guid : summons)
            if (Creature* foe = me->GetMap()->GetCreature(guid))
                if (foe->IsAlive() && foe->GetFaction() == FactionDragonmaw && foe->IsWithinDist(object, radius))
                    function(foe);
    }

    // A drake a turret can shoot at.
    Creature* FindFlyingDrake() const
    {
        for (ObjectGuid const& guid : summons)
            if (guid.GetEntry() == NPC_GALAKRAS_DRAGONMAW_PROTO_DRAKE)
                if (Creature* drake = me->GetMap()->GetCreature(guid))
                    if (drake->IsAlive() && drake->GetPositionZ() > 60.0f)
                        return drake;

        return nullptr;
    }

    uint32 CountFlyingDrakes() const
    {
        uint32 count = 0;
        for (ObjectGuid const& guid : summons)
            if (guid.GetEntry() == NPC_GALAKRAS_DRAGONMAW_PROTO_DRAKE)
                if (Creature* drake = me->GetMap()->GetCreature(guid))
                    if (drake->IsAlive() && drake->GetPositionZ() > 60.0f)
                        ++count;

        return count;
    }

    // The turret of this tower has not hit Galakras yet.
    bool IsWaitingForShot(Tower tower) const
    {
        return _phase == PHASE_SKY && _towers[tower].IsTaken && !_towers[tower].IsShot;
    }

    void OnTurretHit(Tower tower)
    {
        if (!IsWaitingForShot(tower))
            return;

        _towers[tower].IsShot = true;
        if (_towers[TOWER_SOUTH].IsShot && _towers[TOWER_NORTH].IsShot)
            BringDown();
        else
            DCPandaria::SayIfText(me, SAY_GALAKRAS_STAGGERS);
    }

    void Reset() override
    {
        BossAI::Reset();
        _battle.Reset();
        _phase = PHASE_IDLE;
        _wave = 0;
        _callDemolisherFor = TOWER_NONE;
        _isBeachLost = false;
        _towers = { };
        SetAloft(true);
        me->SetFullHealth();
        me->setActive(false);
        if (instance->GetBossState(DATA_GALAKRAS) != DONE)
            LockTowers();

        scheduler.Schedule(2s, [this](TaskContext /*context*/)
        {
            if (Creature* zaela = me->SummonCreature(NPC_ZAELA, me->GetPosition()))
                zaela->EnterVehicle(me, 0);
            Circle();
        });
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        if (_phase == PHASE_IDLE)
            return;

        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        CleanPlayers();
        for (uint32 leader : Leaders)
            SendAction(FindCreature(instance, leader), ACTION_BEACH_RESET);

        BossAI::EnterEvadeMode(why);
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        if (summon->GetEntry() != NPC_DEMOLITIONS_EXPERT || _phase != PHASE_SKY)
            return;

        for (TowerState& tower : _towers)
            if (tower.Expert == summon->GetGUID())
            {
                tower.Expert.Clear();
                // LoA: the work begins anew. A raid of bots does not guard him, it keeps what is done.
                if (!IsRaidOfBots(me->GetMap()))
                    tower.Progress = 0;
                _battle.RescheduleEvent(EVENT_SEND_EXPERT, 1s);
            }
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        _battle.Reset();
        _phase = PHASE_IDLE;
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        CleanPlayers();
        for (uint32 leader : Leaders)
            SendAction(FindCreature(instance, leader), ACTION_BEACH_RESET);
        SendAction(FindCreature(instance, GetSpeaker(instance)), ACTION_BEACH_VICTORY);
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
        if (_phase == PHASE_IDLE || !me->IsAlive())
            return;

        if (_isBeachLost || IsAbandoned(diff))
        {
            EnterEvadeMode(EVADE_REASON_NO_HOSTILES);
            return;
        }

        if (_phase == PHASE_SKY)
        {
            _battle.Update(diff);
            while (uint32 const eventId = _battle.ExecuteEvent())
                ExecuteBattleEvent(eventId);

            _secondTime += diff;
            if (_secondTime >= IN_MILLISECONDS)
            {
                _secondTime = 0;
                for (uint8 i = 0; i < TOWER_COUNT; ++i)
                    WatchTower(Tower(i));
            }

            return;
        }

        if (_phase != PHASE_GROUND || !UpdateVictim())
            return;

        events.Update(diff);
        while (uint32 const eventId = events.ExecuteEvent())
            ExecuteEvent(eventId);

        DoMeleeAttackIfReady();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_FLAMES_OF_GALAKROND:
                if (Player* target = PickFarFighter(me, me->GetPosition(), 100.0f))
                    ThrowFlames(target);
                events.ScheduleEvent(EVENT_FLAMES_OF_GALAKROND, 9500ms);
                break;
            case EVENT_PULSING_FLAMES:
                scheduler.Schedule(1s, [this](TaskContext context)
                {
                    if (_phase != PHASE_GROUND)
                        return;

                    _isPulsing = true;
                    me->CastSpell(me, SPELL_PULSING_FLAMES, true);
                    _isPulsing = false;
                    if (context.GetRepeatCounter() < 6)
                        context.Repeat(1s);
                });
                events.ScheduleEvent(EVENT_PULSING_FLAMES, 14s);
                break;
            default:
                break;
        }
    }

    static constexpr uint32 FactionDragonmaw = 1771;

private:
    enum Phase : uint8
    {
        PHASE_IDLE,
        PHASE_SKY,
        PHASE_FALLING,
        PHASE_GROUND
    };

    struct TowerState
    {
        uint32 Progress = 0;                        // of 100, the work of the expert
        bool IsOpen = false;
        bool IsTaken = false;
        bool IsShot = false;                        // its turret has hit Galakras
        uint32 EmptySeconds = 0;                    // open, and no player in it
        uint32 PartyPause = 0;                      // seconds until the next party of bots can come
        uint32 LeaderlessSeconds = 0;               // since the captain's death
        ObjectGuid Expert;
        ObjectGuid Demolisher;
        ObjectGuid Captain;
        GuidVector Guards;
    };

    Creature* GetZaela() const
    {
        for (ObjectGuid const& guid : summons)
            if (guid.GetEntry() == NPC_ZAELA)
                return me->GetMap()->GetCreature(guid);

        return nullptr;
    }

    void SetAloft(bool aloft)
    {
        me->SetCanFly(aloft);
        me->SetDisableGravity(aloft);
        me->SetImmuneToAll(aloft);
        me->SetReactState(aloft ? REACT_PASSIVE : REACT_AGGRESSIVE);
        if (aloft)
            me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
        else
            me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
    }

    void Circle()
    {
        me->GetMotionMaster()->MoveCirclePath(FlyPoint.GetPositionX(), FlyPoint.GetPositionY(), FlyPoint.GetPositionZ(),
            30.0f, true, 16, FORCED_MOVEMENT_NONE, 14.0f);
    }

    void LockTowers()
    {
        for (TowerData const& tower : Towers)
        {
            instance->HandleGameObject(instance->GetGuidData(tower.Door), false);
            SendAction(FindCreature(instance, tower.Turret), ACTION_TOWER_LOCK);
            SendAction(FindCreature(instance, tower.Rope), ACTION_TOWER_LOCK);
        }
    }

    // Everybody out of the towers and rid of what the fight has put on him.
    void CleanPlayers()
    {
        for (uint32 spellId : { SPELL_TOWER_STRENGTH_SOUTH, SPELL_TOWER_STRENGTH_NORTH, SPELL_FLAMES_MARK,
            SPELL_FLAMES_DOT, SPELL_FLAME_ARROWS_GROUND, SPELL_POISON_CLOUD_HIT })
            RemoveAuraFromPlayers(me, spellId);

        for (auto const& ref : me->GetMap()->GetPlayers())
            if (Player* player = ref.GetSource())
                if (!player->IsGameMaster() && TowerOf(player->GetPosition()) != TOWER_NONE)
                    SetDown(player, BeachPlace, 4.0f);
    }

    static void SetDown(Player* player, Position const& place, float radius)
    {
        Position const spot = PointFrom(place, frand(0.5f, 1.0f) * radius, frand(0.0f, 2.0f * float(M_PI)));
        player->NearTeleportTo(spot.GetPositionX(), spot.GetPositionY(), place.GetPositionZ() + 0.5f,
            place.GetOrientation());
    }

    Creature* Call(uint32 entry, Position const& place)
    {
        return me->SummonCreature(entry, place, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 8 * IN_MILLISECONDS);
    }

    void ExecuteBattleEvent(uint32 eventId)
    {
        switch (eventId)
        {
            case EVENT_NEXT_WAVE:
                CallWave();
                break;
            case EVENT_SEND_EXPERT:
                SendExpert();
                _battle.ScheduleEvent(EVENT_SEND_EXPERT, 2min);
                break;
            case EVENT_TOWER_GRUNT:
                for (uint8 i = 0; i < TOWER_COUNT; ++i)
                    if (!_towers[i].IsOpen)
                    {
                        if (Creature* grunt = Call(NPC_GALAKRAS_DRAGONMAW_GRUNT_H, Towers[i].GruntSpawn))
                            if (grunt->IsAIEnabled)
                            {
                                grunt->AI()->SetGUID(_towers[i].Expert);
                                grunt->GetMotionMaster()->MoveJump(Towers[i].GruntPlace, 12.0f, 12.0f);
                            }

                        _battle.ScheduleEvent(EVENT_TOWER_GRUNT, 1min);
                        break;
                    }
                break;
            case EVENT_CALL_DEMOLISHER:
                CallDemolisher();
                break;
            default:
                break;
        }
    }

    void CallWave()
    {
        uint32 alive = 0;
        for (ObjectGuid const& guid : summons)
            if (Creature* foe = me->GetMap()->GetCreature(guid))
                if (foe->IsAlive() && foe->GetFaction() == FactionDragonmaw
                    && TowerOf(foe->GetPosition()) == TOWER_NONE)
                    ++alive;

        if (alive > MostFoesOnBeach)
        {
            _battle.ScheduleEvent(EVENT_NEXT_WAVE, 10s);
            return;
        }

        std::size_t place = 0;
        for (uint32 entry : Waves[_wave])
            if (Creature* foe = Call(entry, WavePlaces[place++ % std::size(WavePlaces)]))
                // Some of the flameslingers' and drakes' templates belong to nobody's side.
                foe->SetFaction(FactionDragonmaw);

        // The two waves of drakes come without a word.
        if (Waves[_wave].front() != NPC_GALAKRAS_DRAGONMAW_PROTO_DRAKE)
            DCPandaria::SayIfText(GetZaela(), urand(SAY_ZAELA_WAVE_1, SAY_ZAELA_WAVE_2));

        if (++_wave >= std::size(Waves))
            _wave = FirstRepeatedWave;
        _battle.ScheduleEvent(EVENT_NEXT_WAVE, 1min);
    }

    // An expert for the first tower that is shut and has none.
    void SendExpert()
    {
        for (uint8 i = 0; i < TOWER_COUNT; ++i)
        {
            Creature* expert = me->GetMap()->GetCreature(_towers[i].Expert);
            if (_towers[i].IsOpen || (expert && expert->IsAlive()))
                continue;

            expert = Call(NPC_DEMOLITIONS_EXPERT, Towers[i].ExpertPath.front());
            if (!expert || !expert->IsAIEnabled)
                return;

            _towers[i].Expert = expert->GetGUID();
            expert->AI()->SetData(0, i);
            return;
        }
    }

    void CallDemolisher()
    {
        if (_callDemolisherFor == TOWER_NONE || _towers[_callDemolisherFor].IsTaken)
            return;

        Creature* zaela = GetZaela();
        DCPandaria::SayIfText(zaela, SAY_ZAELA_DEMOLISHER);
        DCPandaria::SayIfText(zaela, SAY_ZAELA_DEMOLISHER_ORDER);
        if (Creature* demolisher = Call(NPC_GALAKRAS_KORKRON_DEMOLISHER, DemolisherSpawn))
        {
            _towers[_callDemolisherFor].Demolisher = demolisher->GetGUID();
            if (demolisher->IsAIEnabled)
                demolisher->AI()->SetData(0, _callDemolisherFor);
        }
    }

    void WatchTower(Tower index)
    {
        TowerState& tower = _towers[index];
        if (tower.IsTaken)
            return;

        if (!tower.IsOpen)
        {
            Creature* expert = me->GetMap()->GetCreature(tower.Expert);
            if (expert && expert->IsAlive() && expert->HasAura(Towers[index].BombSpell) && ++tower.Progress >= 100)
                OpenTower(index);
            return;
        }

        uint32 strength = 0;
        for (ObjectGuid const& guid : tower.Guards)
            if (Creature* guard = me->GetMap()->GetCreature(guid))
                if (guard->IsAlive())
                    strength += guid == tower.Captain ? CaptainStrength : GuardStrength;

        bool isEmpty = true;
        for (auto const& ref : me->GetMap()->GetPlayers())
        {
            Player* player = ref.GetSource();
            if (!player || player->IsGameMaster())
                continue;

            if (strength && player->IsAlive() && TowerOf(player->GetPosition()) == index)
            {
                isEmpty = false;
                SetCounter(player, Towers[index].StrengthSpell, strength);
            }
            else
                RemoveAuraFor(player, Towers[index].StrengthSpell);
        }

        if (!strength)
        {
            TakeTower(index);
            return;
        }

        // The rest gives up after a while: those in the rooms below would have to be looked for.
        Creature* captain = me->GetMap()->GetCreature(tower.Captain);
        if ((!captain || !captain->IsAlive()) && ++tower.LeaderlessSeconds >= 20)
        {
            for (ObjectGuid const& guid : tower.Guards)
                if (Creature* guard = me->GetMap()->GetCreature(guid))
                    if (guard->IsAlive())
                        guard->KillSelf();
            return;
        }

        if (tower.PartyPause)
            --tower.PartyPause;

        tower.EmptySeconds = isEmpty ? tower.EmptySeconds + 1 : 0;
        if (tower.EmptySeconds >= (IsRaidOfBots(me->GetMap()) ? 5u : 20u) && !tower.PartyPause)
            SendParty(index);
    }

    void OpenTower(Tower index)
    {
        TowerState& tower = _towers[index];
        tower.IsOpen = true;
        instance->HandleGameObject(instance->GetGuidData(Towers[index].Door), true);
        DCPandaria::SayIfText(GetZaela(), Towers[index].SayOpen);

        for (TowerGuard const& guard : Towers[index].Guards)
            if (Creature* creature = Call(guard.Entry, guard.Place))
            {
                creature->SetFaction(FactionDragonmaw);
                tower.Guards.push_back(creature->GetGUID());
                if (guard.Entry == Towers[index].Guards.front().Entry)
                    tower.Captain = creature->GetGUID();
            }

        if (Creature* expert = me->GetMap()->GetCreature(tower.Expert))
        {
            expert->InterruptNonMeleeSpells(true);
            expert->DespawnOrUnsummon(3s);
        }

        _callDemolisherFor = index;
        _battle.RescheduleEvent(EVENT_CALL_DEMOLISHER, 9500ms);
        // The other tower comes next, not at the end of the two minutes that have begun.
        _battle.RescheduleEvent(EVENT_SEND_EXPERT, 15s);
        if (IsHeroic())
            _battle.RescheduleEvent(EVENT_TOWER_GRUNT, 24s);
    }

    void TakeTower(Tower index)
    {
        TowerState& tower = _towers[index];
        tower.IsTaken = true;
        RemoveAuraFromPlayers(me, Towers[index].StrengthSpell);
        DCPandaria::SayIfText(GetZaela(), Towers[index].SayTaken);
        SendAction(FindCreature(instance, Towers[index].Turret), ACTION_TOWER_UNLOCK);
        SendAction(FindCreature(instance, Towers[index].Rope), ACTION_TOWER_UNLOCK);

        // What bombards the tower has lost its target.
        if (Creature* demolisher = me->GetMap()->GetCreature(tower.Demolisher))
            if (demolisher->IsAlive())
                demolisher->KillSelf();

        // Bots do not find the way back.
        scheduler.Schedule(4s, [this, index](TaskContext /*context*/)
        {
            for (auto const& ref : me->GetMap()->GetPlayers())
                if (Player* player = ref.GetSource())
                    if (IsBot(player) && TowerOf(player->GetPosition()) == index)
                        SetDown(player, BeachPlace, 4.0f);
        });
    }

    // Bots do not climb the tower: a part of them is set down on its top, with somebody who holds the captain and
    // somebody who heals. The last tank and the last healer of the beach stay there.
    void SendParty(Tower index)
    {
        std::vector<Player*> tanks, healers, others;
        for (Player* player : GetFighters(me->GetMap(), BeachCenter, BeachRadius))
        {
            if (TowerOf(player->GetPosition()) != TOWER_NONE)
                continue;

            std::vector<Player*>& group = IsTank(player) ? tanks : IsHealer(player) ? healers : others;
            group.push_back(player);
        }

        std::size_t const size = Is25ManRaid() ? 8 : 4;
        std::vector<Player*> party;
        auto const take = [&party](std::vector<Player*>& group, std::size_t keep, std::size_t count)
        {
            Acore::Containers::RandomShuffle(group);
            std::size_t left = group.size();
            for (Player* player : group)
                if (count && left > keep && IsBot(player))
                {
                    party.push_back(player);
                    --count;
                    --left;
                }
        };
        take(tanks, 1, 1);
        take(healers, 1, Is25ManRaid() ? 2 : 1);
        take(others, 0, size - party.size());

        _towers[index].EmptySeconds = 0;
        _towers[index].PartyPause = 45;
        for (Player* player : party)
        {
            player->AttackStop();
            player->InterruptNonMeleeSpells(true);
            SetDown(player, Towers[index].Top, 8.0f);
        }
    }

    void BringDown()
    {
        _phase = PHASE_FALLING;
        _battle.Reset();
        DCPandaria::SayIfText(me, SAY_GALAKRAS_IS_HIT);
        summons.DespawnEntry(NPC_DEMOLITIONS_EXPERT);
        summons.DespawnEntry(NPC_GALAKRAS_KORKRON_DEMOLISHER);
        // The turrets fall silent with him, and nobody else reaches the drakes: they come down too.
        for (uint32 i = CountFlyingDrakes(); i; --i)
            if (Creature* drake = FindFlyingDrake())
                drake->KillSelf();

        for (TowerData const& tower : Towers)
            SendAction(FindCreature(instance, tower.Turret), ACTION_TOWER_LOCK);

        if (Creature* zaela = GetZaela())
        {
            DCPandaria::SayIfText(zaela, SAY_ZAELA_FALLS);
            DCPandaria::SayIfText(zaela, SAY_ZAELA_LEAVES);
            zaela->ExitVehicle();
            zaela->DespawnOrUnsummon(3s);
        }

        float const speed = 20.0f;
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MoveLand(POINT_LANDED, LandingPlace, speed);
        scheduler.Schedule(Milliseconds(uint32(me->GetExactDist(&LandingPlace) / speed * 1000.0f) + 500),
            [this](TaskContext /*context*/)
        {
            Land();
        });
    }

    void Land()
    {
        if (_phase != PHASE_FALLING)
            return;

        _phase = PHASE_GROUND;
        if (me->GetExactDist(&LandingPlace) > 5.0f)
            me->NearTeleportTo(LandingPlace.GetPositionX(), LandingPlace.GetPositionY(), LandingPlace.GetPositionZ(),
                LandingPlace.GetOrientation());
        me->GetMotionMaster()->Clear();
        SetAloft(false);
        events.ScheduleEvent(EVENT_FLAMES_OF_GALAKROND, 5500ms);
        events.ScheduleEvent(EVENT_PULSING_FLAMES, 12500ms);

        // Bots that are still on a tower come down for the fight.
        for (Player* player : GetFighters(me->GetMap(), BeachCenter, BeachRadius))
            if (IsBot(player) && TowerOf(player->GetPosition()) != TOWER_NONE)
                SetDown(player, BeachPlace, 4.0f);

        me->SetInCombatWithZone();
        if (Player* player = PickFighter(me->GetMap(), BeachCenter, BeachRadius, [](Player* fighter)
            { return IsTank(fighter); }))
            AttackStart(player);
        else if (Player* anybody = PickFighter(me->GetMap(), BeachCenter, BeachRadius))
            AttackStart(anybody);
    }

    // The mark for 5 seconds, then a ball of fire flies to where the marked one stands.
    void ThrowFlames(Player* target)
    {
        me->CastSpell(target, SPELL_FLAMES_MARK, true);

        scheduler.Schedule(5s, [this, guid = target->GetGUID()](TaskContext /*context*/)
        {
            Player* marked = ObjectAccessor::GetPlayer(*me, guid);
            if (_phase != PHASE_GROUND || !marked)
                return;

            Position const goal = marked->GetPosition();
            float const speed = 10.0f;
            Milliseconds const time = Milliseconds(uint32(me->GetExactDist(&goal) / speed * 1000.0f) + 250);
            Creature* ball = PlaceMark(me, me->GetPosition(), time + 2s, SPELL_FLAMES_BALL);
            if (!ball)
                return;

            ball->GetMotionMaster()->MovePoint(0, goal, FORCED_MOVEMENT_NONE, speed, false);
            RollFlames(ball->GetGUID(), goal, uint32(time.count()));
        });
    }

    void RollFlames(ObjectGuid ballGuid, Position const& goal, uint32 time)
    {
        scheduler.Schedule(250ms, [this, ballGuid, goal, time, touched = GuidVector()](TaskContext context) mutable
        {
            Creature* ball = me->GetMap()->GetCreature(ballGuid);
            if (_phase != PHASE_GROUND || !ball)
                return;

            for (Player* player : GetFighters(me->GetMap(), ball->GetPosition(), 3.0f))
                TouchFlames(player, touched);

            if ((context.GetRepeatCounter() + 1) * 250 < time)
            {
                context.Repeat(250ms);
                return;
            }

            ExplodeFlames(ball, goal, touched);
        });
    }

    // Each of the first few who are touched burns a little less than the one before him.
    void TouchFlames(Player* player, GuidVector& touched)
    {
        std::size_t const most = Is25ManRaid() ? 10 : 6;
        if (touched.size() >= most || std::find(touched.begin(), touched.end(), player->GetGUID()) != touched.end())
            return;

        float const less = std::min<std::size_t>(touched.size(), 3) * (Is25ManRaid() ? 0.1f : 0.2f);
        touched.push_back(player->GetGUID());
        int32 const amount = int32(ValueOf(me, SPELL_FLAMES_DOT) * (1.0f - less));
        me->CastCustomSpell(player, SpellFor(me, SPELL_FLAMES_DOT), &amount, nullptr, nullptr, true);
    }

    void ExplodeFlames(Creature* ball, Position const& goal, GuidVector& touched)
    {
        // Who stands in the way of the ball takes a part of the blow off the raid. Bots do not know that.
        std::vector<Player*> fighters = GetFighters(me->GetMap(), goal, 40.0f);
        std::sort(fighters.begin(), fighters.end(), [&goal](Player* left, Player* right)
        {
            return left->GetExactDist2dSq(&goal) < right->GetExactDist2dSq(&goal);
        });
        // Those who still burn from the last ball come last
        std::stable_partition(fighters.begin(), fighters.end(), [](Player* player)
        {
            return !HasAuraFor(player, SPELL_FLAMES_DOT);
        });
        std::size_t const wanted = Is25ManRaid() ? 8 : 4;
        for (Player* player : fighters)
            if (touched.size() < wanted && IsBot(player) && !IsTank(player))
                TouchFlames(player, touched);

        std::size_t const shares = std::max<std::size_t>(1, Is25ManRaid() ? touched.size() / 2 : touched.size());
        int32 const damage = int32(ValueOf(me, SPELL_FLAMES_EXPLOSION) / int32(shares));
        for (Player* player : GetFighters(me->GetMap(), BeachCenter, BeachRadius))
            StrikeFor(me, player, SPELL_FLAMES_EXPLOSION, SpareBot(player, damage, 10));

        ball->DespawnOrUnsummon(500ms);
    }

    EventMap _battle;                               // while he is in the air; events is for the ground
    Phase _phase = PHASE_IDLE;
    std::array<TowerState, TOWER_COUNT> _towers;
    std::size_t _wave = 0;
    Tower _callDemolisherFor = TOWER_NONE;
    uint32 _secondTime = 0;
    bool _isBeachLost = false;
    bool _isPulsing = false;
};

namespace
{
boss_soo_galakras* GetBattle(InstanceScript const* instance)
{
    Creature* galakras = instance ? FindCreature(instance, DATA_GALAKRAS) : nullptr;
    return galakras && galakras->IsAIEnabled ? dynamic_cast<boss_soo_galakras*>(galakras->AI()) : nullptr;
}

// What somebody summons in the fight goes with the others at its end.
Creature* CallHelper(Creature* caller, uint32 entry, Position const& place, uint32 lifeTime)
{
    Creature* helper = caller->SummonCreature(entry, place, TEMPSUMMON_TIMED_OR_DEAD_DESPAWN, lifeTime);
    if (!helper)
        return nullptr;

    helper->SetFaction(caller->GetFaction());
    if (boss_soo_galakras* battle = GetBattle(caller->GetInstanceScript()))
        battle->JustSummoned(helper);
    return helper;
}
}

// The base of the Dragonmaw of this fight. They fight until they are dead or the fight is over.
struct SoODragonmawAI : public ScriptedAI
{
    SoODragonmawAI(Creature* creature) : ScriptedAI(creature), instance(creature->GetInstanceScript()),
        _tower(TowerOf(creature->GetPosition())) { }

    // Those on the beach leave those in the towers alone and the other way round.
    bool CanAIAttack(Unit const* who) const override
    {
        return TowerOf(who->GetPosition()) == _tower;
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        me->SetInCombatWithZone();
        scheduler.Schedule(1s, [this](TaskContext /*context*/)
        {
            OnArrival();
        });
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        if (!_isScheduled)
            ScheduleAbilities();
        _isScheduled = true;
    }

    // A bot does not step out of what a player avoids.
    void DamageDealt(Unit* victim, uint32& damage, DamageEffectType type, SpellSchoolMask /*schoolMask*/) override
    {
        if (type == SPELL_DIRECT_DAMAGE)
            damage = uint32(SpareBot(victim, int32(damage), _botHealthPct));
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);

        _fightTime += diff;
        if (_fightTime >= 2 * IN_MILLISECONDS)
        {
            _fightTime = 0;
            if (!me->IsInCombat())
                me->SetInCombatWithZone();
        }

        if (!UpdateVictim() || _aim.IsRunning(me))
            return;

        events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 const eventId = events.ExecuteEvent())
        {
            UseAbility(eventId);
            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

protected:
    virtual void ScheduleAbilities() { }
    virtual void UseAbility(uint32 /*eventId*/) { }

    // Those on the beach go for the leaders first, until somebody draws them off.
    virtual void OnArrival()
    {
        if (_tower != TOWER_NONE)
            return;

        Creature* closest = nullptr;
        for (uint32 data : Leaders)
            if (Creature* leader = FindCreature(instance, data))
                if (IsShown(leader) && leader->IsAlive()
                    && (!closest || me->GetDistance(leader) < me->GetDistance(closest)))
                    closest = leader;

        if (closest)
            me->GetThreatMgr().AddThreat(closest, 10.0f, nullptr, true, true);
    }

    Player* PickEnemy(float radius)
    {
        return PickFighter(me->GetMap(), me->GetPosition(), radius, [this](Player* player)
        {
            return CanAIAttack(player);
        });
    }

    InstanceScript* instance;
    Tower const _tower;
    AimedCast _aim;
    int32 _botHealthPct = 25;

private:
    uint32 _fightTime = 0;
    bool _isScheduled = false;
};

// The captains of the two towers: now and then three aimed blows in a row from the middle of the platform.
struct SoOTowerCaptainAI : public SoODragonmawAI
{
    SoOTowerCaptainAI(Creature* creature, uint32 volleySpell) : SoODragonmawAI(creature), _volleySpell(volleySpell)
    {
        MakeSteadfast(me);
    }

    void JustDied(Unit* /*killer*/) override
    {
        DCPandaria::SayIfText(me, SAY_CAPTAIN_DEATH);
    }

    void AttackStart(Unit* victim) override
    {
        if (!_hasGreeted && victim && victim->IsPlayer())
        {
            _hasGreeted = true;
            DCPandaria::SayIfText(me, SAY_CAPTAIN_START);
        }

        SoODragonmawAI::AttackStart(victim);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!_volleys)
        {
            SoODragonmawAI::UpdateAI(diff);
            return;
        }

        scheduler.Update(diff);
        _walkTime -= std::min(_walkTime, diff);
        if (_walkTime || _aim.IsRunning(me) || me->HasUnitState(UNIT_STATE_STUNNED))
            return;

        if (--_volleys)
        {
            // Mostly at somebody, sometimes into the air.
            Player* target = roll_chance_i(70) ? PickEnemy(40.0f) : nullptr;
            _aim.Start(me, target ? me->GetAngle(target) : frand(0.0f, 2.0f * float(M_PI)), _volleySpell);
            return;
        }

        me->GetMotionMaster()->Clear();
        if (Unit* victim = me->GetVictim())
            me->GetMotionMaster()->MoveChase(victim);
    }

protected:
    void StartVolley()
    {
        _volleys = 4;
        _walkTime = 1500;
        if (_tower != TOWER_NONE)
            me->GetMotionMaster()->MovePoint(POINT_PLACE, Towers[_tower].Top);
    }

private:
    uint32 const _volleySpell;
    uint8 _volleys = 0;
    uint32 _walkTime = 0;
    bool _hasGreeted = false;
};

// Master Cannoneer Dagryn, the captain of the north tower.
struct npc_soo_dagryn : public SoOTowerCaptainAI
{
    npc_soo_dagryn(Creature* creature) : SoOTowerCaptainAI(creature, SPELL_MUZZLE_SPRAY)
    {
        _botHealthPct = 8;                          // the spray hits three times per cast
    }

    void ScheduleAbilities() override
    {
        events.ScheduleEvent(EVENT_ABILITY_1, 1500ms);
        events.ScheduleEvent(EVENT_ABILITY_2, 10s);
    }

    void UseAbility(uint32 eventId) override
    {
        if (eventId == EVENT_ABILITY_1)
        {
            DoCastVictim(SPELL_SHOOT);
            events.ScheduleEvent(EVENT_ABILITY_1, 2s, 2500ms);
        }
        else
        {
            StartVolley();
            events.ScheduleEvent(EVENT_ABILITY_2, 22s);
        }
    }
};

// Lieutenant Krugruk, the captain of the south tower. He calls drakes that fly over the beach.
struct npc_soo_krugruk : public SoOTowerCaptainAI
{
    npc_soo_krugruk(Creature* creature) : SoOTowerCaptainAI(creature, SPELL_ARCING_SMASH) { }

    void IsSummonedBy(WorldObject* summoner) override
    {
        SoOTowerCaptainAI::IsSummonedBy(summoner);
        scheduler.Schedule(2s, [this](TaskContext context)
        {
            boss_soo_galakras* battle = GetBattle(instance);
            if (!battle || !me->IsAlive() || !battle->IsInTheAir())
                return;

            if (battle->CountFlyingDrakes() < 3)
            {
                Position place = PointFrom(FlyPoint, frand(5.0f, 30.0f), frand(0.0f, 2.0f * float(M_PI)));
                place.m_positionZ = DrakeHeight;
                if (Creature* drake = battle->me->SummonCreature(NPC_GALAKRAS_DRAGONMAW_PROTO_DRAKE, place,
                    TEMPSUMMON_CORPSE_TIMED_DESPAWN, 8 * IN_MILLISECONDS))
                {
                    drake->SetFaction(me->GetFaction());
                    SendAction(drake, ACTION_DRAKE_FLY);
                }
            }

            // Ten in all.
            if (context.GetRepeatCounter() < 9)
                context.Repeat(15s);
        });
    }

    void ScheduleAbilities() override
    {
        events.ScheduleEvent(EVENT_ABILITY_1, 4500ms);
        events.ScheduleEvent(EVENT_ABILITY_2, 12500ms);
    }

    void UseAbility(uint32 eventId) override
    {
        if (eventId == EVENT_ABILITY_1)
        {
            DoCastSelf(SPELL_THUNDER_CLAP);
            events.ScheduleEvent(EVENT_ABILITY_1, 14500ms);
        }
        else
        {
            StartVolley();
            events.ScheduleEvent(EVENT_ABILITY_2, 22s);
        }
    }
};

// High Enforcer Thranok.
struct npc_soo_thranok : public SoODragonmawAI
{
    npc_soo_thranok(Creature* creature) : SoODragonmawAI(creature)
    {
        MakeSteadfast(me);
    }

    void ScheduleAbilities() override
    {
        events.ScheduleEvent(EVENT_ABILITY_1, 6500ms);
        events.ScheduleEvent(EVENT_ABILITY_2, 17500ms);
    }

    void UseAbility(uint32 eventId) override
    {
        if (eventId == EVENT_ABILITY_1)
        {
            DoCastVictim(SPELL_SHATTERING_CLEAVE);
            events.ScheduleEvent(EVENT_ABILITY_1, 10500ms);
            return;
        }

        // Crusher's Call: some of those around him are pulled to his feet and have 4.5 seconds to get away.
        for (Player* player : PickVictims(me, 45.0f, Is25ManRaid() ? 10 : 5))
            if (player != me->GetVictim() && CanAIAttack(player))
            {
                Position const place = PointFrom(me->GetPosition(), 3.0f, me->GetAngle(player));
                player->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(),
                    SPELL_CRUSHERS_CALL_JUMP, true);
            }

        DoCastSelf(SPELL_SKULL_CRACKER);
        events.ScheduleEvent(EVENT_ABILITY_2, 19500ms);
    }
};

// Korgra the Snake. Below half of her health she becomes one.
struct npc_soo_korgra : public SoODragonmawAI
{
    npc_soo_korgra(Creature* creature) : SoODragonmawAI(creature)
    {
        MakeSteadfast(me);
    }

    void ScheduleAbilities() override
    {
        events.ScheduleEvent(EVENT_ABILITY_1, 5500ms);
        events.ScheduleEvent(EVENT_ABILITY_2, 4500ms);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/,
        SpellSchoolMask /*schoolMask*/) override
    {
        if (_isSnake || !me->HealthBelowPctDamaged(50, damage))
            return;

        _isSnake = true;
        events.Reset();
        scheduler.Schedule(500ms, [this](TaskContext /*context*/)
        {
            me->CastSpell(me, SPELL_CURSE_OF_VENOM, true);
            events.ScheduleEvent(EVENT_ABILITY_3, 3s);
        });
    }

    void UseAbility(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_ABILITY_1:
                if (Player* target = PickEnemy(50.0f))
                    LayCloud(target->GetPosition());
                break;
            case EVENT_ABILITY_2:
                DoCastVictim(SPELL_POISON_TIPPED_BLADES);
                events.ScheduleEvent(EVENT_ABILITY_2, 7500ms);
                break;
            case EVENT_ABILITY_3:
                for (Player* player : PickVictims(me, 100.0f, Is25ManRaid() ? 7 : 3))
                    if (CanAIAttack(player))
                    {
                        StrikeWith(me, player, SPELL_POISON_BLAST);
                        me->AddAura(SpellFor(me, SPELL_POISON_BLAST), player);
                    }
                events.ScheduleEvent(EVENT_ABILITY_3, 3500ms, 4s);
                break;
            default:
                break;
        }
    }

private:
    // The area of the spell shows the cloud, the trigger harms.
    void LayCloud(Position const& place)
    {
        me->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), SPELL_POISON_CLOUD, true);
        Creature* cloud = PlaceMark(me, place, 60s, 0);
        if (!cloud)
            return;

        if (boss_soo_galakras* battle = GetBattle(instance))
            battle->JustSummoned(cloud);
        Pulse(cloud, 1s, [korgra = me->GetGUID()](Unit* source)
        {
            // Nobody sees the cloud any more once she is gone.
            if (!source->GetMap()->GetCreature(korgra))
                return false;

            for (Player* player : GetFighters(source->GetMap(), source->GetPosition(), 8.0f))
                if (TowerOf(player->GetPosition()) == TOWER_NONE)
                    HoldDamage(source, player, SPELL_POISON_CLOUD_HIT, 1500ms, 4);
            return true;
        });
    }

    bool _isSnake = false;
};

// Dragonmaw Bonecrusher: a roar over the whole beach, and he breaks the bones of one of the leaders.
struct npc_soo_dragonmaw_bonecrusher : public SoODragonmawAI
{
    npc_soo_dragonmaw_bonecrusher(Creature* creature) : SoODragonmawAI(creature) { }

    void ScheduleAbilities() override
    {
        events.ScheduleEvent(EVENT_ABILITY_1, 8s, 14500ms);
        events.ScheduleEvent(EVENT_ABILITY_2, 17s, 20s);
    }

    void UseAbility(uint32 eventId) override
    {
        if (eventId == EVENT_ABILITY_1)
        {
            DoCastSelf(SPELL_SHATTERING_ROAR);
            return;
        }

        DoCastSelf(SPELL_FRACTURE);
        events.ScheduleEvent(EVENT_ABILITY_2, 31s, 35s);

        // A player stuns him. A bot does not know that it has to, but it is there.
        scheduler.Schedule(4s, [this](TaskContext context)
        {
            Spell const* channel = me->GetCurrentSpell(CURRENT_CHANNELED_SPELL);
            if (!channel || channel->GetSpellInfo()->Id != SPELL_FRACTURE)
                return;

            if (PickFighter(me->GetMap(), me->GetPosition(), 30.0f, [](Player* player) { return IsBot(player); }))
                me->InterruptNonMeleeSpells(true);
            else
                context.Repeat(1s);
        });
    }
};

// Dragonmaw Flagbearer.
struct npc_soo_dragonmaw_flagbearer : public SoODragonmawAI
{
    npc_soo_dragonmaw_flagbearer(Creature* creature) : SoODragonmawAI(creature) { }

    void ScheduleAbilities() override
    {
        events.ScheduleEvent(EVENT_ABILITY_1, 8500ms);
    }

    void UseAbility(uint32 /*eventId*/) override
    {
        Position const place = me->GetNearPosition(3.0f, 0.8f);
        CallHelper(me, BannerEntry, place, 21 * IN_MILLISECONDS);
        events.ScheduleEvent(EVENT_ABILITY_1, 15s);
    }

private:
    static constexpr uint32 BannerEntry = 73088;
};

// The banner drives on the Dragonmaw around it. Players can cut it down.
struct npc_soo_dragonmaw_war_banner : public ScriptedAI
{
    npc_soo_dragonmaw_war_banner(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatMovement(false);
        MakeSteadfast(me);
        me->SetControlled(true, UNIT_STATE_ROOT);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        _pulseTime += diff;
        if (_pulseTime < IN_MILLISECONDS)
            return;

        _pulseTime = 0;
        if (boss_soo_galakras* battle = GetBattle(me->GetInstanceScript()))
            battle->ForFoesNear(me, 15.0f, [this](Creature* foe)
            {
                if (foe != me)
                    HoldAura(foe, foe, SPELL_WAR_BANNER, 2500ms);
            });
    }

private:
    uint32 _pulseTime = 0;
};

// Dragonmaw Tidal Shaman.
struct npc_soo_dragonmaw_tidal_shaman : public SoODragonmawAI
{
    npc_soo_dragonmaw_tidal_shaman(Creature* creature) : SoODragonmawAI(creature) { }

    void ScheduleAbilities() override
    {
        events.ScheduleEvent(EVENT_ABILITY_1, 12s);
        events.ScheduleEvent(EVENT_ABILITY_2, 5500ms);
        events.ScheduleEvent(EVENT_ABILITY_3, 9s);
    }

    void UseAbility(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_ABILITY_1:
                if (Player* target = PickEnemy(40.0f))
                    _aim.Start(me, target, SPELL_TIDAL_WAVE);
                events.ScheduleEvent(EVENT_ABILITY_1, 10500ms);
                break;
            case EVENT_ABILITY_2:
                if (Unit* friendly = DoSelectLowestHpFriendly(40.0f, 1000))
                    DoCast(friendly, SPELL_CHAIN_HEAL);
                events.ScheduleEvent(EVENT_ABILITY_2, 10500ms, 12s);
                break;
            case EVENT_ABILITY_3:
                CallHelper(me, TotemEntry, me->GetNearPosition(5.0f, -0.8f), 14 * IN_MILLISECONDS);
                events.ScheduleEvent(EVENT_ABILITY_3, 15s);
                break;
            default:
                break;
        }
    }

    // The wave runs 40 yards straight ahead. The effect of its spell has no target the client knows.
    void OnSpellCast(SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id != SPELL_TIDAL_WAVE)
            return;

        Position const end = PointFrom(me->GetPosition(), 40.0f, me->GetOrientation());
        me->CastSpell(end.GetPositionX(), end.GetPositionY(), end.GetPositionZ(), SPELL_TIDAL_WAVE_LOOK, true);

        float const mopDamage = RAID_MODE(146249.0f, 160874.0f, 224249.0f, 246674.0f);
        for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), 40.0f))
            if (CanAIAttack(player)
                && DistanceToRay(me->GetPosition(), me->GetOrientation(), player->GetPosition()) < 4.0f)
                StrikeFor(me, player, SPELL_TIDAL_WAVE_HIT, SpareBot(player, Scaled(mopDamage), 20));
    }

private:
    static constexpr uint32 TotemEntry = 73094;
};

// Healing Tide Totem: 73094 of this fight, 73086 of the shamans on the shore (soo_orgrimmar_city_dc.cpp).
struct npc_soo_healing_tide_totem : public ScriptedAI
{
    npc_soo_healing_tide_totem(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatMovement(false);
        MakeSteadfast(me);
        me->SetControlled(true, UNIT_STATE_ROOT);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        me->CastSpell(me, SPELL_HEALING_TIDE, true);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }
    void UpdateAI(uint32 /*diff*/) override { }
};

// Dragonmaw Flameslinger, on the beach and in the towers.
struct npc_soo_dragonmaw_flameslinger : public SoODragonmawAI
{
    npc_soo_dragonmaw_flameslinger(Creature* creature) : SoODragonmawAI(creature)
    {
        if (_tower != TOWER_NONE)
            me->SetCombatMovement(false);
    }

    void ScheduleAbilities() override
    {
        events.ScheduleEvent(EVENT_ABILITY_1, 2500ms);
    }

    void UseAbility(uint32 /*eventId*/) override
    {
        if (Player* target = PickEnemy(100.0f))
            DoCast(target, SPELL_FLAME_ARROWS);
        events.ScheduleEvent(EVENT_ABILITY_1, 3500ms);
    }
};

// Dragonmaw Grunt, on the beach and in the towers.
struct npc_soo_dragonmaw_grunt : public SoODragonmawAI
{
    npc_soo_dragonmaw_grunt(Creature* creature) : SoODragonmawAI(creature) { }

    void ScheduleAbilities() override
    {
        events.ScheduleEvent(EVENT_ABILITY_1, 3s, 8s);
    }

    void UseAbility(uint32 /*eventId*/) override
    {
        if (Player* target = PickEnemy(45.0f))
            DoCast(target, SPELL_THROW_AXE);
        events.ScheduleEvent(EVENT_ABILITY_1, 3s, 8s);
    }
};

// Heroic: a grunt who jumps off the tower and goes for the expert at its door.
struct npc_soo_dragonmaw_tower_grunt : public SoODragonmawAI
{
    npc_soo_dragonmaw_tower_grunt(Creature* creature) : SoODragonmawAI(creature) { }

    // He was up there only for a moment.
    bool CanAIAttack(Unit const* who) const override
    {
        return TowerOf(who->GetPosition()) == TOWER_NONE;
    }

    void SetGUID(ObjectGuid const& guid, int32 /*id*/) override
    {
        _expert = guid;
    }

    void ScheduleAbilities() override
    {
        events.ScheduleEvent(EVENT_ABILITY_1, 3s, 8s);
    }

    void UseAbility(uint32 /*eventId*/) override
    {
        DoCastSelf(SPELL_DRAGONS_CLEAVE);
        events.ScheduleEvent(EVENT_ABILITY_1, 3s, 8s);
    }

protected:
    void OnArrival() override
    {
        // The jump is over by the second second. Until then nobody can fight him and he fights nobody.
        scheduler.Schedule(1500ms, [this](TaskContext /*context*/)
        {
            me->RemoveUnitFlag(UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_PACIFIED);
            if (Creature* expert = me->GetMap()->GetCreature(_expert))
                if (expert->IsAlive())
                {
                    me->GetThreatMgr().AddThreat(expert, 100000000.0f, nullptr, true, true);
                    AttackStart(expert);
                }
        });
    }

private:
    ObjectGuid _expert;
};

// Dragonmaw Proto-Drake. Those of the waves fight on the ground, those Krugruk calls stay in the air.
struct npc_soo_dragonmaw_proto_drake : public SoODragonmawAI
{
    npc_soo_dragonmaw_proto_drake(Creature* creature) : SoODragonmawAI(creature) { }

    bool CanAIAttack(Unit const* who) const override
    {
        return _isFlying || TowerOf(who->GetPosition()) == TOWER_NONE;
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_DRAKE_FLY)
            return;

        _isFlying = true;
        me->SetCombatMovement(false);
        me->SetCanFly(true);
        me->SetDisableGravity(true);
        MakeSteadfast(me);
        events.Reset();
        events.ScheduleEvent(EVENT_ABILITY_2, 2500ms);
        scheduler.Schedule(1s, [this](TaskContext context)
        {
            Position place = PointFrom(FlyPoint, frand(5.0f, 30.0f), frand(0.0f, 2.0f * float(M_PI)));
            place.m_positionZ = DrakeHeight;
            me->GetMotionMaster()->MovePoint(POINT_SKY, place, FORCED_MOVEMENT_NONE, 8.0f, false);
            context.Repeat(5s, 7s);
        });
    }

    void ScheduleAbilities() override
    {
        if (!_isFlying)
            events.ScheduleEvent(EVENT_ABILITY_1, 6500ms, 10s);
    }

    void UseAbility(uint32 eventId) override
    {
        if (eventId == EVENT_ABILITY_1)
        {
            if (!_isFlying)
                DoCastVictim(SPELL_FLAME_BREATH);
            events.ScheduleEvent(EVENT_ABILITY_1, 20s);
            return;
        }

        for (Player* player : PickVictims(me, 150.0f, Is25ManRaid() ? 2 : 1))
            me->CastSpell(player, SPELL_DRAKEFIRE, true);
        events.ScheduleEvent(EVENT_ABILITY_2, 4500ms, 7s);
    }

protected:
    void OnArrival() override
    {
        if (!_isFlying)
            SoODragonmawAI::OnArrival();
    }

private:
    bool _isFlying = false;
};

// Dragonmaw Ebon Stalker: steps behind somebody and cuts at everything before him.
struct npc_soo_dragonmaw_ebon_stalker : public SoODragonmawAI
{
    npc_soo_dragonmaw_ebon_stalker(Creature* creature) : SoODragonmawAI(creature)
    {
        _botHealthPct = 5;
    }

    void ScheduleAbilities() override
    {
        events.ScheduleEvent(EVENT_ABILITY_1, 5500ms, 10s);
    }

    void UseAbility(uint32 /*eventId*/) override
    {
        events.ScheduleEvent(EVENT_ABILITY_1, 12500ms, 22s);
        Player* target = PickFighter(me->GetMap(), me->GetPosition(), 40.0f, [this](Player* player)
        {
            return CanAIAttack(player) && !IsTank(player);
        });
        if (!target)
            return;

        DoCast(target, SPELL_SHADOW_STALK);
        scheduler.Schedule(500ms, [this, guid = target->GetGUID()](TaskContext /*context*/)
        {
            if (Player* player = ObjectAccessor::GetPlayer(*me, guid))
                if (player->IsAlive() && !me->HasUnitState(UNIT_STATE_CASTING | UNIT_STATE_STUNNED))
                    _aim.Start(me, player, SPELL_SHADOW_ASSAULT);
        });
    }
};

// Kor'kron Demolisher: fires at the tower the raid is about to take, until it is destroyed.
struct npc_soo_tower_demolisher : public ScriptedAI
{
    npc_soo_tower_demolisher(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatMovement(false);
        MakeSteadfast(me);
    }

    void SetData(uint32 /*type*/, uint32 data) override
    {
        _target = Tower(data);
        me->SetInCombatWithZone();
        scheduler.Schedule(1500ms, [this](TaskContext /*context*/)
        {
            me->GetMotionMaster()->MovePoint(POINT_PLACE, DemolisherPlace);
        });
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void DamageDealt(Unit* victim, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*mask*/) override
    {
        damage = uint32(SpareBot(victim, int32(damage), 20));
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE || id != POINT_PLACE || _isFiring)
            return;

        _isFiring = true;
        scheduler.Schedule(1s, [this](TaskContext context)
        {
            if (_target != TOWER_NONE)
            {
                Position const& place = Towers[_target].Bombarded;
                FaceNow(me, me->GetAngle(&place));
                me->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), SPELL_BOMBARD, false);
            }
            context.Repeat(6500ms);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }

private:
    Tower _target = TOWER_NONE;
    bool _isFiring = false;
};

// Demolitions Expert: walks to the door of a tower and blows it open.
struct npc_soo_demolitions_expert : public ScriptedAI
{
    npc_soo_demolitions_expert(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatMovement(false);
        MakeSteadfast(me);
        // Only on heroic somebody comes for him.
        if (!IsHeroic())
            me->SetImmuneToAll(true);
    }

    void SetData(uint32 /*type*/, uint32 data) override
    {
        _target = Tower(data);
        me->CastSpell(me, SPELL_GOT_THE_BOMB, true);
        scheduler.Schedule(1s, [this](TaskContext /*context*/)
        {
            WalkOn();
        });
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE || id != _step || _target == TOWER_NONE || _isWorking)
            return;

        if (++_step < Towers[_target].ExpertPath.size())
            scheduler.Schedule(1ms, [this](TaskContext /*context*/)
            {
                WalkOn();
            });
        else
            StartWork();
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
        if (_target == TOWER_NONE || _isWorking)
            return;

        // Whatever holds him up on the way: after a minute he is there.
        _walkTime += diff;
        if (_walkTime < MINUTE * IN_MILLISECONDS)
            return;

        Position const& place = Towers[_target].ExpertPath.back();
        me->GetMotionMaster()->Clear();
        me->NearTeleportTo(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), 0.0f);
        StartWork();
    }

private:
    void WalkOn()
    {
        if (!_isWorking && _step < Towers[_target].ExpertPath.size())
            me->GetMotionMaster()->MovePoint(_step, Towers[_target].ExpertPath[_step]);
    }

    void StartWork()
    {
        _isWorking = true;
        me->GetMotionMaster()->Clear();
        me->SetFacingTo(me->GetAngle(&Towers[_target].Top));
        me->CastSpell(me, Towers[_target].BombSpell, true);
        DCPandaria::SayIfText(me, SAY_EXPERT_BOMB);
        DCPandaria::SayIfText(me, SAY_EXPERT_WIRE, nullptr, 40s);
    }

    Tower _target = TOWER_NONE;
    uint32 _step = 1;                               // he is called at the first place
    uint32 _walkTime = 0;
    bool _isWorking = false;
};

// Anti-Air Turret on each tower. Whoever talks to it once the tower is taken fires one shot.
struct npc_soo_anti_air_turret : public ScriptedAI
{
    npc_soo_anti_air_turret(Creature* creature) : ScriptedAI(creature), _tower(TowerOf(creature->GetPosition()))
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatMovement(false);
        // The data has a vehicle here; nobody sits down in it.
        me->RemoveNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
        me->RemoveUnitFlag(UNIT_FLAG_POSSESSED);
        me->SetImmuneToAll(true);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void DoAction(int32 action) override
    {
        if (action != ACTION_TOWER_LOCK && action != ACTION_TOWER_UNLOCK)
            return;

        _isUsable = action == ACTION_TOWER_UNLOCK;
        _idleTime = 0;
        if (_isUsable)
        {
            me->SetFaction(FACTION_FRIENDLY);
            me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
            me->SetNpcFlag(UNIT_NPC_FLAG_GOSSIP);
        }
        else
            me->RemoveNpcFlag(UNIT_NPC_FLAG_GOSSIP);
    }

    void sGossipHello(Player* player) override
    {
        CloseGossipMenuFor(player);
        Fire();
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
        _reloadTime -= std::min(_reloadTime, diff);
        if (!_isUsable)
            return;

        _secondTime += diff;
        if (_secondTime < IN_MILLISECONDS)
            return;

        _secondTime = 0;
        boss_soo_galakras* battle = GetBattle(me->GetInstanceScript());
        if (!battle || (!battle->IsWaitingForShot(_tower) && !battle->FindFlyingDrake()))
        {
            _idleTime = 0;
            return;
        }

        // Nobody fires: a soldier does it.
        if (++_idleTime >= (HasHuman(me->GetMap(), me->GetPosition(), 40.0f) ? 25u : 10u))
            Fire();
    }

private:
    void Fire()
    {
        boss_soo_galakras* battle = GetBattle(me->GetInstanceScript());
        if (!_isUsable || _reloadTime || !battle || !battle->IsInTheAir())
            return;

        bool const isForGalakras = battle->IsWaitingForShot(_tower);
        Creature* target = isForGalakras ? battle->me : battle->FindFlyingDrake();
        if (!target)
            target = battle->me;

        _reloadTime = 4 * IN_MILLISECONDS;
        _idleTime = 0;
        FaceNow(me, target);

        Position const goal = target->GetPosition();
        float const speed = 80.0f;                      // as in the row of the spell
        Milliseconds const time = Milliseconds(uint32(me->GetExactDist(&goal) / speed * 1000.0f) + 100);
        me->CastSpell(goal.GetPositionX(), goal.GetPositionY(), goal.GetPositionZ(), SPELL_TURRET_SHOT, true);

        scheduler.Schedule(time, [this, isForGalakras, guid = target->GetGUID()](TaskContext /*context*/)
        {
            boss_soo_galakras* galakras = GetBattle(me->GetInstanceScript());
            if (!galakras)
                return;

            if (isForGalakras)
                galakras->OnTurretHit(_tower);
            else if (Creature* drake = me->GetMap()->GetCreature(guid))
                if (drake->GetEntry() == NPC_GALAKRAS_DRAGONMAW_PROTO_DRAKE && drake->IsAlive())
                    drake->KillSelf();
        });
    }

    Tower const _tower;
    bool _isUsable = false;
    uint32 _reloadTime = 0;
    uint32 _secondTime = 0;
    uint32 _idleTime = 0;
};

// The rope at a tower that has been taken: up to the platform without the way through the rooms.
struct npc_soo_tower_rope : public ScriptedAI
{
    npc_soo_tower_rope(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatMovement(false);
        me->RemoveNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
        SetShown(me, false);
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_TOWER_LOCK && action != ACTION_TOWER_UNLOCK)
            return;

        SetShown(me, action == ACTION_TOWER_UNLOCK);
        if (action == ACTION_TOWER_UNLOCK)
        {
            me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
            me->SetNpcFlag(UNIT_NPC_FLAG_GOSSIP);
        }
        else
            me->RemoveNpcFlag(UNIT_NPC_FLAG_GOSSIP);
    }

    void sGossipHello(Player* player) override
    {
        CloseGossipMenuFor(player);
        if (!IsShown(me))
            return;

        Position const& top = Towers[me->GetPositionX() > Towers[TOWER_SOUTH].Top.GetPositionX() + 40.0f].Top;
        Position const place = PointFrom(top, 8.0f, frand(0.0f, 2.0f * float(M_PI)));
        player->NearTeleportTo(place.GetPositionX(), place.GetPositionY(), top.GetPositionZ() + 0.5f,
            top.GetOrientation());
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }
    void UpdateAI(uint32 /*diff*/) override { }
};

// The base of those who hold the beach: they fight whoever comes near their place and go back to it.
struct SoOBeachAllyAI : public ScriptedAI
{
    SoOBeachAllyAI(Creature* creature) : ScriptedAI(creature), instance(creature->GetInstanceScript())
    {
        MakeSteadfast(me);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        if (!IsFightOn())
        {
            ScriptedAI::EnterEvadeMode(why);
            return;
        }

        // Between two waves: back to the place, the wounds stay.
        me->AttackStop();
        Position const& home = me->GetHomePosition();
        if (me->GetExactDist2d(&home) > 3.0f && !me->HasUnitState(UNIT_STATE_ROAMING_MOVE))
            me->GetMotionMaster()->MovePoint(POINT_PLACE, home);
    }

    bool CanAIAttack(Unit const* who) const override
    {
        return who->GetExactDist2d(&me->GetHomePosition()) < 45.0f && TowerOf(who->GetPosition()) == TOWER_NONE;
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);

        _secondTime += diff;
        if (_secondTime >= IN_MILLISECONDS)
        {
            _secondTime = 0;
            OnSecond();
            if (IsFightOn() && !me->GetVictim())
                if (boss_soo_galakras* battle = GetBattle(instance))
                    if (Creature* foe = battle->FindFoe(me->GetHomePosition(), 45.0f))
                        AttackStart(foe);
        }

        if (!UpdateVictim())
            return;

        events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 const eventId = events.ExecuteEvent())
        {
            UseAbility(eventId);
            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

protected:
    bool IsFightOn() const
    {
        return instance->GetBossState(DATA_GALAKRAS) == IN_PROGRESS;
    }

    virtual void OnSecond() { }
    virtual void UseAbility(uint32 eventId) = 0;

    InstanceScript* instance;

private:
    uint32 _secondTime = 0;
};

namespace
{
struct LeaderAbility
{
    uint32 Entry;
    uint32 SpellId;
    Milliseconds First;
    Milliseconds Every;
};

LeaderAbility const LeaderAbilities[] =
{
    { NPC_KING_VARIAN_WRYNN,         SPELL_VARIAN_CLEAVE,          4s,     5500ms  },
    { NPC_LADY_SYLVANAS_WINDRUNNER,  SPELL_WINDRUNNER_SHOOT,       1s,     2500ms  },
    { NPC_LADY_SYLVANAS_WINDRUNNER,  SPELL_WINDRUNNER_MULTI_SHOT,  9s,     10s     },
    { NPC_VEREESA_WINDRUNNER,        SPELL_WINDRUNNER_SHOOT,       1s,     2500ms  },
    { NPC_VEREESA_WINDRUNNER,        SPELL_WINDRUNNER_MULTI_SHOT,  9s,     10s     },
    { NPC_ARCHMAGE_AETHAS_SUNREAVER, SPELL_AETHAS_FIREBALL,        1s,     2s      },
    { NPC_ARCHMAGE_AETHAS_SUNREAVER, SPELL_FLAMESTRIKE,            24s,    35s     },
    { NPC_LADY_JAINA_PROUDMOORE,     SPELL_JAINA_FROSTBOLT,        1s,     2500ms  },
    { NPC_LADY_JAINA_PROUDMOORE,     SPELL_BLIZZARD,               24s,    35s     },
    { NPC_LORTHEMAR_THERON,          SPELL_LORTHEMAR_CLEAVE,       3500ms, 5s      },
    { NPC_LORTHEMAR_THERON,          SPELL_LORTHEMAR_ARCANE_SHOT,  8500ms, 11500ms }
};
uint32 const FirstLeaderEvent = 100;                // + number in the table
uint32 const NPC_JAINA_WATER_ELEMENTAL = 73102;
uint32 const EVENT_WATER_ELEMENTALS = 99;
}

// The six leaders. Jaina and Lor'themar speak for their side: they start the fight and have the last word.
struct npc_soo_beach_leader : public SoOBeachAllyAI
{
    npc_soo_beach_leader(Creature* creature) : SoOBeachAllyAI(creature)
    {
        // Those who shoot and cast stay where they are.
        if (me->GetEntry() != NPC_KING_VARIAN_WRYNN && me->GetEntry() != NPC_LORTHEMAR_THERON)
            me->SetCombatMovement(false);
        me->SetRegeneratingHealth(false);
    }

    void Reset() override
    {
        events.Reset();
        _isDown = false;
        UpdateGossip();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.Reset();
        for (std::size_t i = 0; i < std::size(LeaderAbilities); ++i)
            if (LeaderAbilities[i].Entry == me->GetEntry())
                events.ScheduleEvent(FirstLeaderEvent + uint32(i), LeaderAbilities[i].First);
        if (me->GetEntry() == NPC_LADY_JAINA_PROUDMOORE)
            events.ScheduleEvent(EVENT_WATER_ELEMENTALS, 16s);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/,
        SpellSchoolMask /*schoolMask*/) override
    {
        if (damage < me->GetHealth())
            return;

        damage = me->GetHealth() - 1;
        if (_isDown || !IsFightOn())
            return;

        _isDown = true;
        me->SetStandState(UNIT_STAND_STATE_DEAD);
        if (boss_soo_galakras* battle = GetBattle(instance))
            battle->LoseBeach();
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_BEACH_RESET:
                scheduler.CancelAll();
                _isTalking = false;
                me->SetStandState(UNIT_STAND_STATE_STAND);
                me->SetFullHealth();
                ScriptedAI::EnterEvadeMode(EVADE_REASON_OTHER);
                break;
            case ACTION_BEACH_VICTORY:
                SayLines(GetTeam(instance) == TEAM_ALLIANCE ? VictoryAlliance : VictoryHorde);
                break;
            default:
                break;
        }
    }

    void sGossipHello(Player* player) override
    {
        if (!CanStart())
            return;

        ClearGossipMenuFor(player);
        AddGossipItemFor(player, GOSSIP_ICON_BATTLE, "We are ready!", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);
        SendGossipMenuFor(player, DEFAULT_GOSSIP_MESSAGE, me->GetGUID());
    }

    void sGossipSelect(Player* player, uint32 /*sender*/, uint32 /*action*/) override
    {
        CloseGossipMenuFor(player);
        Begin();
    }

protected:
    void OnSecond() override
    {
        if (IsFightOn())
        {
            Mend();
            return;
        }

        // A raid of bots asks nobody.
        bool const isWaiting = CanStart() && IsRaidOfBots(me->GetMap())
            && !GetFighters(me->GetMap(), me->GetPosition(), 60.0f).empty();
        _waitTime = isWaiting ? _waitTime + 1 : 0;
        if (_waitTime >= 20)
            Begin();
        else
            UpdateGossip();
    }

    void UseAbility(uint32 eventId) override
    {
        if (eventId == EVENT_WATER_ELEMENTALS)
        {
            for (uint8 i = 0; i < 3; ++i)
                if (Creature* elemental = CallHelper(me, NPC_JAINA_WATER_ELEMENTAL,
                    me->GetNearPosition(5.0f, float(i) - 1.0f), 15 * IN_MILLISECONDS))
                    if (elemental->IsAIEnabled && me->GetVictim())
                        elemental->AI()->AttackStart(me->GetVictim());
            return;
        }

        LeaderAbility const& ability = LeaderAbilities[eventId - FirstLeaderEvent];
        events.ScheduleEvent(eventId, ability.Every);
        if (ability.SpellId != SPELL_FLAMESTRIKE && ability.SpellId != SPELL_BLIZZARD)
        {
            DoCastVictim(ability.SpellId);
            return;
        }

        bool const isFire = ability.SpellId == SPELL_FLAMESTRIKE;
        DCPandaria::SayIfText(me, isFire ? SAY_AETHAS_FLAMESTRIKE : SAY_JAINA_BLIZZARD);
        me->CastSpell(FlamestrikePlace.GetPositionX(), FlamestrikePlace.GetPositionY(),
            FlamestrikePlace.GetPositionZ(), ability.SpellId, false);
        scheduler.Schedule(1s, [this, isFire](TaskContext /*context*/)
        {
            LayField(isFire);
        });
    }

private:
    bool IsSpeaker() const
    {
        return me->GetGUID() == instance->GetGuidData(GetSpeaker(instance));
    }

    bool CanStart() const
    {
        return !_isTalking && IsSpeaker() && IsShown(me) && instance->GetBossState(DATA_SHA_OF_PRIDE) == DONE
            && instance->GetData(DATA_GALAKRAS_PRE_EVENT) == DONE && instance->GetBossState(DATA_GALAKRAS) != DONE
            && !IsFightOn();
    }

    void UpdateGossip()
    {
        bool const canStart = CanStart();
        if (canStart == me->HasNpcFlag(UNIT_NPC_FLAG_GOSSIP))
            return;

        if (canStart)
            me->SetNpcFlag(UNIT_NPC_FLAG_GOSSIP);
        else
            me->RemoveNpcFlag(UNIT_NPC_FLAG_GOSSIP);
    }

    void Begin()
    {
        if (!CanStart())
            return;

        _isTalking = true;
        UpdateGossip();
        Milliseconds const length = SayLines(GetTeam(instance) == TEAM_ALLIANCE ? IntroAlliance : IntroHorde);
        scheduler.Schedule(length + IntroEnd, [this](TaskContext /*context*/)
        {
            _isTalking = false;
            if (boss_soo_galakras* battle = GetBattle(instance))
                battle->StartBattle();
        });
    }

    Milliseconds SayLines(std::vector<BeachLine> const& lines)
    {
        Milliseconds time = 0ms;
        for (BeachLine const& line : lines)
        {
            time += line.Delay;
            scheduler.Schedule(time, [this, line](TaskContext /*context*/)
            {
                DCPandaria::SayIfText(FindCreature(instance, line.Speaker), line.Group);
            });
        }

        return time;
    }

    // Bots do not heal those who are not of their group. As long as they have healers, the leaders mend slowly.
    void Mend()
    {
        if (me->IsFullHealth() || _isDown)
            return;

        uint32 healers = 0;
        for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), 100.0f))
            if (IsBot(player) && IsHealer(player))
                ++healers;
        if (healers)
            me->ModifyHealth(int32(me->GetMaxHealth() / 400 * std::min<uint32>(healers, 6)));
    }

    // The burning or freezing ground harms the Dragonmaw only. The spell of the leader shows it.
    void LayField(bool isFire)
    {
        Creature* field = PlaceMark(me, FlamestrikePlace, 20s, 0);
        if (!field)
            return;

        Pulse(field, 1s, [isFire, caster = me->GetGUID()](Unit* source)
        {
            Creature* leader = source->GetMap()->GetCreature(caster);
            boss_soo_galakras* battle = GetBattle(source->GetInstanceScript());
            if (!leader || !battle)
                return false;

            battle->ForFoesNear(source, 10.0f, [leader, isFire](Creature* foe)
            {
                HoldAura(leader, foe, isFire ? SPELL_FLAMESTRIKE_HIT : SPELL_BLIZZARD_HIT, 1500ms);
            });
            return true;
        });
    }

    bool _isTalking = false;
    bool _isDown = false;
    uint32 _waitTime = 0;
};

// The soldiers of both sides. Who falls is replaced after a while.
struct npc_soo_beach_soldier : public SoOBeachAllyAI
{
    npc_soo_beach_soldier(Creature* creature) : SoOBeachAllyAI(creature),
        _shot(me->GetEntry() == NPC_SUNREAVER_MAGUS ? uint32(SPELL_SOLDIER_FIREBALL)
            : me->GetEntry() == NPC_ALLIANCE_VANGUARD_2 ? uint32(SPELL_SOLDIER_RIFLE_SHOT) : 0)
    {
        if (_shot)
            me->SetCombatMovement(false);
        me->SetCorpseDelay(15);
        me->SetRespawnDelay(45);
    }

    void Reset() override
    {
        events.Reset();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        if (_shot)
            events.ScheduleEvent(EVENT_ABILITY_1, 3s, 5s);
    }

protected:
    void UseAbility(uint32 /*eventId*/) override
    {
        DoCastVictim(_shot);
        events.ScheduleEvent(EVENT_ABILITY_1, 3s, 5s);
    }

private:
    uint32 const _shot;
};

// 147204 - Shattering Roar. It does not reach into the towers.
class spell_soo_shattering_roar : public SpellScript
{
    PrepareSpellScript(spell_soo_shattering_roar);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject* target)
        {
            return TowerOf(target->GetPosition()) != TOWER_NONE;
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_soo_shattering_roar::FilterTargets, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

// 146726 - Healing Tide. No use for a machine.
class spell_soo_healing_tide : public SpellScript
{
    PrepareSpellScript(spell_soo_healing_tide);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject* target)
        {
            return target->GetEntry() == NPC_GALAKRAS_KORKRON_DEMOLISHER;
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_soo_healing_tide::FilterTargets, EFFECT_0,
            TARGET_UNIT_DEST_AREA_ALLY);
    }
};

// 148311 - Bombard. Only those in the tower that is hit.
class spell_soo_bombard : public SpellScript
{
    PrepareSpellScript(spell_soo_bombard);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        WorldLocation const* place = GetExplTargetDest();
        if (!place)
            return;

        bool const isSouth = place->GetExactDist2d(&Towers[TOWER_SOUTH].Top)
            < place->GetExactDist2d(&Towers[TOWER_NORTH].Top);
        Tower const hit = isSouth ? TOWER_SOUTH : TOWER_NORTH;
        targets.remove_if([hit](WorldObject* target)
        {
            return !target->IsPlayer() || TowerOf(target->GetPosition()) != hit;
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_soo_bombard::FilterTargets, EFFECT_0,
            TARGET_UNIT_DEST_AREA_ENTRY);
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_soo_bombard::FilterTargets, EFFECT_1,
            TARGET_UNIT_DEST_AREA_ENTRY);
    }
};

// 146763 - Flame Arrows. The core would let the second spell come down on the archer himself.
class spell_soo_flame_arrows : public SpellScript
{
    PrepareSpellScript(spell_soo_flame_arrows);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_FLAME_ARROWS_HIT, SPELL_FLAME_ARROWS_GROUND });
    }

    void HandleHit(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
        WorldLocation const* place = GetHitDest();
        Creature* archer = GetCaster()->ToCreature();
        if (!place || !archer || !archer->IsAlive())
            return;

        Tower const tower = TowerOf(place->GetPosition());
        for (Player* player : GetFighters(archer->GetMap(), place->GetPosition(), 4.0f))
            if (TowerOf(player->GetPosition()) == tower)
                StrikeSparing(archer, player, SPELL_FLAME_ARROWS_HIT, 20);

        Creature* fire = PlaceMark(archer, place->GetPosition(), 12s, VISUAL_GROUND_FIRE);
        if (!fire)
            return;

        if (boss_soo_galakras* battle = GetBattle(archer->GetInstanceScript()))
            battle->JustSummoned(fire);
        Pulse(fire, 1s, [tower](Unit* source)
        {
            for (Player* player : GetFighters(source->GetMap(), source->GetPosition(), 3.0f))
                if (TowerOf(player->GetPosition()) == tower)
                    HoldDamage(source, player, SPELL_FLAME_ARROWS_GROUND, 2100ms, 3);
            return true;
        });
    }

    void Register() override
    {
        OnEffectHit += SpellEffectFn(spell_soo_flame_arrows::HandleHit, EFFECT_0, SPELL_EFFECT_TRIGGER_MISSILE);
    }
};

// 147688 - Arcing Smash, 147824 - Muzzle Spray. A bot that is thrown off the tower would not come back.
class spell_soo_bots_stand_firm : public SpellScript
{
    PrepareSpellScript(spell_soo_bots_stand_firm);

    void HandleKnockBack(SpellEffIndex effIndex)
    {
        if (GetHitUnit() && IsBot(GetHitUnit()))
            PreventHitDefaultEffect(effIndex);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_soo_bots_stand_firm::HandleKnockBack, EFFECT_1,
            SPELL_EFFECT_KNOCK_BACK);
    }
};

void AddSC_boss_soo_galakras_dc()
{
    RegisterSoOCreatureAI(boss_soo_galakras);
    RegisterSoOCreatureAI(npc_soo_beach_leader);
    RegisterSoOCreatureAI(npc_soo_beach_soldier);
    RegisterSoOCreatureAI(npc_soo_dagryn);
    RegisterSoOCreatureAI(npc_soo_krugruk);
    RegisterSoOCreatureAI(npc_soo_thranok);
    RegisterSoOCreatureAI(npc_soo_korgra);
    RegisterSoOCreatureAI(npc_soo_dragonmaw_bonecrusher);
    RegisterSoOCreatureAI(npc_soo_dragonmaw_flagbearer);
    RegisterSoOCreatureAI(npc_soo_dragonmaw_war_banner);
    RegisterSoOCreatureAI(npc_soo_dragonmaw_tidal_shaman);
    RegisterSoOCreatureAI(npc_soo_healing_tide_totem);
    RegisterSoOCreatureAI(npc_soo_dragonmaw_flameslinger);
    RegisterSoOCreatureAI(npc_soo_dragonmaw_grunt);
    RegisterSoOCreatureAI(npc_soo_dragonmaw_tower_grunt);
    RegisterSoOCreatureAI(npc_soo_dragonmaw_proto_drake);
    RegisterSoOCreatureAI(npc_soo_dragonmaw_ebon_stalker);
    RegisterSoOCreatureAI(npc_soo_tower_demolisher);
    RegisterSoOCreatureAI(npc_soo_demolitions_expert);
    RegisterSoOCreatureAI(npc_soo_anti_air_turret);
    RegisterSoOCreatureAI(npc_soo_tower_rope);
    RegisterSpellScript(spell_soo_shattering_roar);
    RegisterSpellScript(spell_soo_healing_tide);
    RegisterSpellScript(spell_soo_bombard);
    RegisterSpellScript(spell_soo_flame_arrows);
    RegisterSpellScript(spell_soo_bots_stand_firm);
}
