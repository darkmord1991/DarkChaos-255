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
 * Siege of Orgrimmar - Siegecrafter Blackfuse
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/SiegeOfOrgrimmar/boss_siegecrafter_blackfuse.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   boss_soo_siegecrafter_blackfuse    creature 71504
 *   npc_soo_blackfuse_helper           creature 71520
 *   npc_soo_blackfuse_shredder         creature 71591
 *   npc_soo_blackfuse_saw              creature 71532
 *   npc_soo_blackfuse_unfinished       creatures 71606, 71694, 71751, 71790, 72904
 *   npc_soo_blackfuse_weapon           creatures 71638, 71696, 71752, 71795, 72905
 *   npc_soo_blackfuse_laser            creature 71740
 *   npc_soo_blackfuse_missile          creatures 72052, 72832
 *   npc_soo_blackfuse_mine             creature 71788
 *   spell_soo_blackfuse_blow           spells 143385, 143641, 144210, 145444, 146152
 *   spell_soo_blackfuse_shockwave      spells 144658, 144660, 144661, 144662, 144663, 144664
 *   spell_soo_blackfuse_detonate       spell 143002
 *
 * Every 40 seconds three unfinished weapons roll over the assembly line beside the platform. Players jump through the
 * pipes, run through the gaps of three rows of lasers and destroy one of the three; the other two are safe then and go
 * into the fight half a minute later. If none is destroyed all three come, and Blackfuse takes hardly any damage for 20
 * seconds. On the platform he throws sawblades that stay, charges his tank, and sends a shredder every minute.
 *
 * DC deltas vs LoA:
 *   * The belt does not carry players: 3.3.5 has no movement force. The magnet pulls them by a jolt every four seconds.
 *   * The pipes were area triggers with a camera flight. The helper bunny, which is always there, watches their mouths,
 *     the belt and the pit under the platform, and sets everybody down at the other end. It also brings the bots over.
 *   * Bots never go on the belt. If no player is there 20 seconds after a wave has started, a few bots that deal damage
 *     destroy one of the weapons: each of them pays a quarter of its health and cannot do it again for a minute.
 *   * Lasers, sawblades, burning ground, the magnet and the repair beam were area triggers; the scripts watch them. The
 *     laser arrays are found by their place, not by their spawn numbers. Each stands at the edge of its lane; the beam
 *     is drawn in the middle of it.
 *   * Turrets ride on their bases as in MoP; of the crawler mines the first three do.
 *   * Mines hardly move towards a bot, so that the raid has time to kill them. In a raid of bots the repair beam is
 *     off: they do not pull the shredder away from Blackfuse.
 *   * The overcharged magnet moves the saws in and out between two arcs. The overcharged laser draws three circles.
 *   * In a raid of bots he starts by himself once they have stood on the platform for 20 seconds.
 *   * No achievement, no Winter Veil decoration, no Raid Finder and Flex.
 */

#include "ObjectMgr.h"
#include "PlayerMovementMgr.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "Vehicle.h"
#include "siege_of_orgrimmar_dc.h"
#include "../pandaria_script_helpers.h"

using namespace SiegeOfOrgrimmar;
using namespace DCPandariaSoO;

namespace
{
enum BlackfuseSpells
{
    // Siegecrafter Blackfuse
    SPELL_ELECTROSTATIC_CHARGE      = 143385,
    SPELL_LAUNCH_SAWBLADE           = 143265,
    SPELL_SERRATED_SLASH            = 143327,
    SPELL_SERRATED_SLASH_SHREDDER   = 143328,
    SPELL_PROTECTIVE_FRENZY         = 145365,
    SPELL_DEFENSIVE_MATRIX          = 148990,
    SPELL_REPAIR_BEAM               = 144213,
    SPELL_BERSERK                   = 64238,
    SPELL_OVERCHARGE_WEAPON         = 145774,       // heroic

    // Automated Shredder
    SPELL_OVERLOAD                  = 145444,
    SPELL_DEATH_FROM_ABOVE_LEAP     = 144208,
    SPELL_DEATH_FROM_ABOVE_MARK     = 147010,       // look
    SPELL_DEATH_FROM_ABOVE          = 144210,

    // The belt
    SPELL_ON_CONVEYOR               = 144287,
    SPELL_PATTERN_RECOGNITION       = 144236,
    SPELL_PURIFICATION_BEAM         = 144335,
    SPELL_CONVEYOR_DEATH_BEAM       = 144284,       // look
    SPELL_ELECTROMAGNETIC_BARRIER   = 145154,

    // Shockwave missiles
    SPELL_SHOCKWAVE_MISSILE         = 143640,
    SPELL_SHOCKWAVE_IMPACT          = 143641,
    SPELL_SHOCKWAVE_MISSILE_HC      = 146153,
    SPELL_SHOCKWAVE_IMPACT_HC       = 146152,
    SPELL_SHOCKWAVE_INNER           = 144658,
    SPELL_SHOCKWAVE_1               = 144660,
    SPELL_SHOCKWAVE_2               = 144661,
    SPELL_SHOCKWAVE_3               = 144662,
    SPELL_SHOCKWAVE_4               = 144663,
    SPELL_SHOCKWAVE_5               = 144664,
    SPELL_SHOCKWAVE_DESTRUCTION     = 149069,

    // Laser turret
    SPELL_LOCKED_ON                 = 143828,
    SPELL_DISINTEGRATION_LASER      = 143867,       // look: the beam and its end
    SPELL_SUPERHEATED               = 144040,
    SPELL_SUPERHEATED_DAMAGE        = 143856,

    // Electromagnet
    SPELL_MAGNETIC_CRUSH            = 144466,
    SPELL_MAGNETIC_PULL             = 143487,       // look

    // Crawler mines
    SPELL_MINE_FIXATE               = 149147,
    SPELL_BREAK_IN_PERIOD           = 145269,
    SPELL_READY_TO_GO               = 145580,
    SPELL_DETONATE                  = 143002,

    // Overcharged weapons, the end of the fight
    SPELL_OVERCHARGED               = 146092,
    SPELL_DEATHDEALER               = 146373,
    SPELL_DISINTEGRATION            = 146406
};

enum BlackfuseVisuals : uint32
{
    // Stock. MoP's burning ground (143830) is a rain of models this client does not have.
    VISUAL_FLAMES                   = 42075
};

enum BlackfuseTexts
{
    // 71504
    TEXT_DOORS_OPEN                 = 0,
    TEXT_SAWBLADE                   = 1,

    // 72694, the goblin in the seat
    TEXT_AGGRO                      = 0,
    TEXT_BELT_STARTS                = 1,
    TEXT_WEAPON_BROKEN              = 2,
    TEXT_SHREDDER                   = 3,
    TEXT_SHREDDER_ANNOUNCE          = 4,
    TEXT_DEATH                      = 5,
    TEXT_SLAY                       = 9,
    TEXT_OVERCHARGED_MISSILE        = 10,
    TEXT_OVERCHARGED_MINES          = 11,
    TEXT_OVERCHARGED_LASER          = 12,
    TEXT_OVERCHARGED_MAGNET         = 13,

    // 71740
    TEXT_LOCKED_ON                  = 0,

    // 71788
    TEXT_MINE_FIXATE                = 0,
    TEXT_MINE_DETONATE              = 1
};

enum BlackfuseEvents
{
    EVENT_BERSERK                   = 1,
    EVENT_WAVE,
    EVENT_SAWBLADE,
    EVENT_SHREDDER,
    EVENT_ELECTROSTATIC_CHARGE
};

enum BlackfuseData
{
    DATA_WEAPON_BROKEN              = 1,            // to Blackfuse, value = entry
    DATA_WEAPON_ARRIVED,                            // to Blackfuse, value = entry
    DATA_SLOT,                                      // to an activated weapon: its place on the second belt
    DATA_OVERCHARGED,                               // to an activated weapon, a mine, a missile
    DATA_CARVES                                     // to the spot of a laser: number of its circle
};

enum BlackfuseActions
{
    ACTION_LAND                     = ACTION_PART_3 + 40,   // to a mine: off the carrier
    ACTION_REFORM_NEAR,                                     // to a saw: overcharged magnet
    ACTION_REFORM_FAR,
    ACTION_TO_MAGNET                                        // to a saw, its GUID is set before
};

// The platform and the ways to it.
Position const PlatformCenter       = { 1956.19f, -5608.70f, -309.24f, 5.30f };
Position const PlatformArrival      = { 1921.70f, -5590.21f, -309.32f, 5.79f };
Position const PlatformFromBelt     = { 1960.49f, -5560.35f, -309.32f, 4.57f };
Position const ThrownFromBelt       = { 1992.15f, -5582.18f, -309.32f, 0.57f };
Position const HallArrival          = { 1894.37f, -5516.10f, -294.89f, 2.15f };
Position const BeltArrival          = { 1995.68f, -5503.18f, -302.50f, 5.30f };
float const PlatformRadius          = 80.0f;
float const FightRadius             = 160.0f;
float const HallRadius              = 75.0f;
float const HallFloor               = -301.0f;      // the platform lies lower
float const PitDepth                = -335.0f;

Position const ShredderStart        = { 1870.85f, -5642.97f, -248.54f, 0.48f };
Position const ShredderLanding      = { 1906.32f, -5624.50f, -309.32f, 0.48f };

// The belt of the unfinished weapons, with a system of coordinates of its own: along the belt and across it.
Position const BeltStart            = { 1962.337f, -5452.712f, -303.05f, 5.305801f };
float const BeltLength              = 205.0f;
float const BeltHalfWidth           = 19.0f;
float const BeltSpeed               = 6.75f;
float const BeltFirstGate           = 45.0f;
float const BeltLastGate            = 184.0f;
float const LaserLines[]            = { 91.6f, 123.4f, 151.9f };
uint8 const LanesPerLine            = 5;
float const LaneWidth               = 7.0f;

// The belt of the finished ones.
Position const WeaponStart          = { 1935.752f, -5739.543f, -302.9146f, 2.146755f };
Position const WeaponPlaces[]       =
{
    { 1871.357f, -5644.402f, -302.885f, 0.593235f },
    { 1886.838f, -5667.875f, -302.885f, 0.577523f },
    { 1902.893f, -5690.880f, -302.885f, 0.534326f }
};
Position const WeaponExit           = { 1801.648f, -5539.229f, -302.998f, 2.153203f };
float const WeaponSpeed             = 17.0f;
uint8 const WeaponsPerWave          = 3;

// The middle of the arc on which the overcharged magnet lines the saws up.
Position const SawArc               = { 1910.70f, -5639.94f, -309.32f, 5.258132f };

struct PipeMouth
{
    float X, Y, Z, Radius;
};

PipeMouth const PipesFromHall[] =
{
    { 1921.27f, -5527.65f, -295.84f, 6.0f }, { 1893.55f, -5545.66f, -294.26f, 6.0f },
    { 1907.06f, -5536.55f, -297.59f, 6.0f }
};

PipeMouth const PipesToHall[] =
{
    { 1914.81f, -5550.26f, -308.70f, 3.5f }, { 1902.35f, -5563.69f, -307.73f, 3.5f },
    { 1894.49f, -5573.44f, -303.45f, 4.0f }, { 1886.37f, -5587.89f, -309.57f, 4.4f },
    { 1878.15f, -5595.11f, -307.17f, 3.5f }, { 1885.30f, -5607.66f, -307.79f, 3.5f }
};

PipeMouth const PipesToBelt[] =
{
    { 1936.27f, -5540.58f, -307.34f, 3.75f }, { 1945.76f, -5537.06f, -306.92f, 3.25f },
    { 1958.02f, -5537.26f, -308.85f, 3.75f }, { 1973.80f, -5538.78f, -304.47f, 4.5f },
    { 1988.72f, -5543.64f, -317.10f, 3.25f }
};

PipeMouth const PipesFromBelt[] =
{
    { 2052.68f, -5549.35f, -304.31f, 3.5f }, { 2071.74f, -5579.07f, -304.06f, 4.0f },
    { 2027.93f, -5592.83f, -304.96f, 3.5f }, { 2036.46f, -5605.05f, -304.64f, 3.5f }
};

// What rolls over the belt in which wave. From the 13th on the turrets come that end the fight.
uint32 const Waves[][WeaponsPerWave] =
{
    { NPC_DEACTIVATED_MISSILE_TURRET,  NPC_DISASSEMBLED_CRAWLER_MINES,  NPC_DEACTIVATED_LASER_TURRET   },
    { NPC_DISASSEMBLED_CRAWLER_MINES,  NPC_DEACTIVATED_LASER_TURRET,    NPC_DEACTIVATED_MISSILE_TURRET },
    { NPC_DEACTIVATED_LASER_TURRET,    NPC_DEACTIVATED_ELECTROMAGNET,   NPC_DEACTIVATED_MISSILE_TURRET },
    { NPC_DEACTIVATED_LASER_TURRET,    NPC_DEACTIVATED_MISSILE_TURRET,  NPC_DISASSEMBLED_CRAWLER_MINES },
    { NPC_DEACTIVATED_MISSILE_TURRET,  NPC_DEACTIVATED_ELECTROMAGNET,   NPC_DISASSEMBLED_CRAWLER_MINES },
    { NPC_DEACTIVATED_LASER_TURRET,    NPC_DISASSEMBLED_CRAWLER_MINES,  NPC_DISASSEMBLED_CRAWLER_MINES },
    { NPC_DISASSEMBLED_CRAWLER_MINES,  NPC_DEACTIVATED_LASER_TURRET,    NPC_DEACTIVATED_MISSILE_TURRET },
    { NPC_DEACTIVATED_MISSILE_TURRET,  NPC_DEACTIVATED_ELECTROMAGNET,   NPC_DISASSEMBLED_CRAWLER_MINES },
    { NPC_DEACTIVATED_LASER_TURRET,    NPC_DISASSEMBLED_CRAWLER_MINES,  NPC_DEACTIVATED_LASER_TURRET   },
    { NPC_DEACTIVATED_MISSILE_TURRET,  NPC_DEACTIVATED_LASER_TURRET,    NPC_DISASSEMBLED_CRAWLER_MINES },
    { NPC_DEACTIVATED_MISSILE_TURRET,  NPC_DEACTIVATED_ELECTROMAGNET,   NPC_DEACTIVATED_MISSILE_TURRET },
    { NPC_DISASSEMBLED_CRAWLER_MINES,  NPC_DEACTIVATED_ELECTROMAGNET,   NPC_DEACTIVATED_LASER_TURRET   },
    { NPC_DEACTIVATED_DEATHDEALER_TURRET, NPC_DEACTIVATED_DEATHDEALER_TURRET, NPC_DEACTIVATED_DEATHDEALER_TURRET }
};

struct WeaponRow
{
    uint32 unfinished;
    uint32 weapon;
    uint32 base;                // 0: it moves by itself
    uint32 overchargedModel;    // the creature whose model it gets
    uint8 text;
};

// In the order in which Blackfuse chooses what he overcharges; bots break the first of the list first as well.
WeaponRow const Weapons[] =
{
    { NPC_DEACTIVATED_ELECTROMAGNET,      NPC_ACTIVATED_ELECTROMAGNET, 0,
        NPC_OVERCHARGED_ELECTROMAGNET, TEXT_OVERCHARGED_MAGNET },
    { NPC_DISASSEMBLED_CRAWLER_MINES,     NPC_ACTIVATED_CRAWLER_MINE_VEHICLE, 0,
        0, TEXT_OVERCHARGED_MINES },
    { NPC_DEACTIVATED_MISSILE_TURRET,     NPC_ACTIVATED_MISSILE_TURRET, NPC_ACTIVATED_MISSILE_TURRET_BASE,
        NPC_OVERCHARGED_MISSILE_TURRET, TEXT_OVERCHARGED_MISSILE },
    { NPC_DEACTIVATED_LASER_TURRET,       NPC_ACTIVATED_LASER_TURRET, NPC_ACTIVATED_LASER_TURRET_BASE,
        NPC_OVERCHARGED_LASER_TURRET, TEXT_OVERCHARGED_LASER },
    { NPC_DEACTIVATED_DEATHDEALER_TURRET, NPC_ACTIVATED_DEATHDEALER_TURRET, 0, 0, 0 }
};

// Everything of this fight that would stay on a player.
uint32 const FightAuras[] =
{
    SPELL_ELECTROSTATIC_CHARGE, SPELL_ON_CONVEYOR, SPELL_PATTERN_RECOGNITION, SPELL_LOCKED_ON, SPELL_SUPERHEATED,
    SPELL_SUPERHEATED_DAMAGE, SPELL_MAGNETIC_CRUSH, SPELL_MINE_FIXATE, SPELL_DEATHDEALER, SPELL_DISINTEGRATION
};

bool IsFighting(WorldObject const* object)
{
    InstanceScript* instance = object->GetInstanceScript();
    return instance && instance->GetBossState(DATA_SIEGECRAFTER_BLACKFUSE) == IN_PROGRESS;
}

Creature* FindBlackfuse(WorldObject const* object)
{
    InstanceScript* instance = object->GetInstanceScript();
    return instance ? FindCreature(instance, DATA_SIEGECRAFTER_BLACKFUSE) : nullptr;
}

float GetAlongBelt(Position const& place)
{
    return (place.GetPositionX() - BeltStart.GetPositionX()) * std::cos(BeltStart.GetOrientation())
        + (place.GetPositionY() - BeltStart.GetPositionY()) * std::sin(BeltStart.GetOrientation());
}

float GetAcrossBelt(Position const& place)
{
    return (place.GetPositionY() - BeltStart.GetPositionY()) * std::cos(BeltStart.GetOrientation())
        - (place.GetPositionX() - BeltStart.GetPositionX()) * std::sin(BeltStart.GetOrientation());
}

bool IsOnBelt(Position const& place)
{
    float const along = GetAlongBelt(place);
    float const above = place.GetPositionZ() - BeltStart.GetPositionZ();
    return along > 30.0f && along < 200.0f && std::abs(GetAcrossBelt(place)) < BeltHalfWidth && above > -5.0f
        && above < 12.0f;
}

bool IsOnPlatform(Position const& place)
{
    return place.GetExactDist2d(PlatformCenter) < PlatformRadius && place.GetPositionZ() > PitDepth
        && place.GetPositionZ() < HallFloor && !IsOnBelt(place);
}

// Those who fight on the platform.
std::vector<Player*> GetPlatformFighters(Map* map, float radius = PlatformRadius,
    Position const& center = PlatformCenter)
{
    std::vector<Player*> fighters = GetFighters(map, center, radius);
    std::erase_if(fighters, [](Player* player) { return IsOnBelt(player->GetPosition()); });
    return fighters;
}

// One of them, no tank and nobody with the aura if there is anybody else.
Player* PickOnPlatform(Creature* source, uint32 excludeAura = 0, bool prefersCasters = false)
{
    std::vector<Player*> fighters = GetPlatformFighters(source->GetMap());
    if (fighters.empty())
        return nullptr;

    Acore::Containers::RandomShuffle(fighters);
    auto const badness = [source, excludeAura, prefersCasters](Player* player)
    {
        uint32 value = 0;
        if (IsTank(player))
            value += 4;
        if (excludeAura && HasAuraFor(player, excludeAura))
            value += 2;
        if (prefersCasters && player->HasMeleeSpec())
            value += 1;
        return value;
    };
    return *std::min_element(fighters.begin(), fighters.end(), [&badness](Player* left, Player* right)
    {
        return badness(left) < badness(right);
    });
}

void SetDown(Player* player, Position const& place, float spread = 2.5f)
{
    Position const spot = PointFrom(place, frand(0.0f, spread), frand(0.0f, 2.0f * float(M_PI)));
    player->NearTeleportTo(spot.GetPositionX(), spot.GetPositionY(), place.GetPositionZ() + 0.5f,
        place.GetOrientation());
}

WeaponRow const* FindWeapon(uint32 entry)
{
    for (WeaponRow const& row : Weapons)
        if (row.unfinished == entry || row.weapon == entry)
            return &row;

    return nullptr;
}
}

// 71504 - Siegecrafter Blackfuse
struct boss_soo_siegecrafter_blackfuse : public SoOBossAI
{
    boss_soo_siegecrafter_blackfuse(Creature* creature) :
        SoOBossAI(creature, DATA_SIEGECRAFTER_BLACKFUSE, PlatformCenter, FightRadius)
    {
        scheduler.ClearValidator();
        me->setActive(true);
    }

    void Reset() override
    {
        BossAI::Reset();
        _wave = 0;
        _isBroken = false;
        _arrived.clear();
        _unfinished.clear();
        _saws = 0;
        _lastOvercharged = 0;
        _sawTarget.Clear();
        _beltPlaces.clear();
        _waitTime = 0;
        _botSeconds = 0;
        me->SetReactState(REACT_DEFENSIVE);

        // The goblin in the seat does the talking, also before the fight.
        scheduler.Schedule(1500ms, [this](TaskContext /*context*/)
        {
            if (Creature* pilot = me->SummonCreature(NPC_SIEGECRAFTER_BLACKFUSE_1, me->GetPosition(),
                TEMPSUMMON_MANUAL_DESPAWN))
            {
                pilot->SetReactState(REACT_PASSIVE);
                pilot->EnterVehicle(me, 1);
            }
        });
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        if (instance->GetBossState(DATA_SIEGECRAFTER_BLACKFUSE) != IN_PROGRESS)
            return;

        me->SetReactState(REACT_AGGRESSIVE);
        PilotSays(TEXT_AGGRO);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        FindLasers();
        events.ScheduleEvent(EVENT_ELECTROSTATIC_CHARGE, 500ms);
        events.ScheduleEvent(EVENT_WAVE, 1s);
        events.ScheduleEvent(EVENT_SAWBLADE, 7s);
        events.ScheduleEvent(EVENT_SHREDDER, 35s);
        events.ScheduleEvent(EVENT_BERSERK, 10min);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        EndFight();
        me->RemoveAllAuras();
        BossAI::EnterEvadeMode(why);
    }

    void JustReachedHome() override
    {
        BossAI::JustReachedHome();
        me->LoadCreaturesAddon(true);
    }

    void JustDied(Unit* killer) override
    {
        PilotSays(TEXT_DEATH);
        DCPandaria::SayIfText(me, TEXT_DOORS_OPEN);
        BossAI::JustDied(killer);
        EndFight();
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            PilotSays(TEXT_SLAY);
    }

    // Nobody on the belt or in the hall.
    bool CanAIAttack(Unit const* target) const override
    {
        return IsOnPlatform(target->GetPosition()) && BossAI::CanAIAttack(target);
    }

    void SetData(uint32 type, uint32 value) override
    {
        if (!IsFighting(me))
            return;

        if (type == DATA_WEAPON_BROKEN)
        {
            PilotSays(TEXT_WEAPON_BROKEN);
            _isBroken = true;
            DoCastSelf(SPELL_PROTECTIVE_FRENZY, true);
            // Only one of three: the others are out of reach now.
            for (ObjectGuid const& guid : _unfinished)
                if (Creature* weapon = me->GetMap()->GetCreature(guid))
                    if (weapon->IsAlive())
                        weapon->AddAura(SPELL_ELECTROMAGNETIC_BARRIER, weapon);
        }
        else if (type == DATA_WEAPON_ARRIVED)
            _arrived.push_back(value);
        else
            return;

        if (_arrived.size() + (_isBroken ? 1 : 0) >= WeaponsPerWave)
            FinishWave();
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        BossAI::OnSpellCast(spell);
        if (spell->Id == SpellFor(me, SPELL_LAUNCH_SAWBLADE))
            LaunchSaw();
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
        if (!me->IsInCombat())
        {
            // The last of them has fallen: nothing else sends him home.
            if (me->IsEngaged())
                EnterEvadeMode(EVADE_REASON_NO_HOSTILES);
            else
                WaitForBots(diff);
            return;
        }

        // Those on the belt are out of his reach, but they keep the fight going.
        std::vector<Player*> const living = GetFighters(me->GetMap(), PlatformCenter, FightRadius);
        if (std::none_of(living.begin(), living.end(),
                [](Player* player) { return IsOnPlatform(player->GetPosition()); })
            && std::any_of(living.begin(), living.end(),
                [](Player* player) { return IsOnBelt(player->GetPosition()); }))
            return;

        if (!UpdateVictim())
            return;

        _beltTime += diff;
        if (_beltTime >= 200)
        {
            _beltTime = 0;
            // Whoever waits in the hall does not keep the fight going.
            std::vector<Player*> const fighters = GetFighters(me->GetMap(), PlatformCenter, FightRadius);
            if (std::none_of(fighters.begin(), fighters.end(), [](Player* player)
                { return IsOnPlatform(player->GetPosition()) || IsOnBelt(player->GetPosition()); }))
            {
                EnterEvadeMode(EVADE_REASON_NO_HOSTILES);
                return;
            }

            WatchLasers();
        }

        events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            ExecuteEvent(eventId);
            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_BERSERK:
                DoCastSelf(SPELL_BERSERK, true);
                break;
            case EVENT_WAVE:
                StartWave();
                events.Repeat(40s);
                break;
            case EVENT_SAWBLADE:
                AimSaw();
                events.Repeat(15s);
                break;
            case EVENT_SHREDDER:
                PilotSays(TEXT_SHREDDER_ANNOUNCE);
                PilotSays(TEXT_SHREDDER);
                me->SummonCreature(NPC_AUTOMATED_SHREDDER, ShredderStart, TEMPSUMMON_CORPSE_TIMED_DESPAWN,
                    10 * IN_MILLISECONDS);
                events.Repeat(60s);
                break;
            case EVENT_ELECTROSTATIC_CHARGE:
                RelieveTank(me, SPELL_ELECTROSTATIC_CHARGE, 2, PlatformRadius);
                DoCastVictim(SPELL_ELECTROSTATIC_CHARGE);
                events.Repeat(16s);
                break;
            default:
                break;
        }
    }

private:
    struct LaserLane
    {
        ObjectGuid array;           // empty: there is none in this place
        ObjectGuid beam;            // the trigger that shows it
        bool isOn = false;
    };

    void PilotSays(uint8 text)
    {
        if (Creature* pilot = FindCreature(instance, DATA_SIEGECRAFTER_VEHICLE))
            DCPandaria::SayIfText(pilot, text);
    }

    void WaitForBots(uint32 diff)
    {
        _waitTime += diff;
        if (_waitTime < IN_MILLISECONDS)
            return;

        _waitTime = 0;
        if (!IsRaidOfBots(me->GetMap()) || instance->GetData(DATA_SIEGECRAFTER_PRE_EVENT) != DONE)
        {
            _botSeconds = 0;
            return;
        }

        std::vector<Player*> const fighters = GetPlatformFighters(me->GetMap());
        _botSeconds = fighters.empty() ? 0 : _botSeconds + 1;
        // The tank comes first and the others within half a minute; he does not wait for somebody who is lost.
        bool const isComplete = fighters.size() >= GetFighters(me->GetMap(), PlatformCenter).size();
        if (_botSeconds >= (isComplete ? 20u : 60u))
        {
            _botSeconds = 0;
            AttackStart(fighters.front());
        }
    }

    // ------------------------------------------------- the belt

    void StartWave()
    {
        _wave = std::min<uint32>(_wave + 1, std::size(Waves));
        _isBroken = false;
        _arrived.clear();
        _unfinished.clear();
        PilotSays(TEXT_BELT_STARTS);
        if (!IsHeroic() || _wave == 1)
            MixLasers();

        for (uint8 i = 0; i < WeaponsPerWave; ++i)
        {
            uint32 const entry = Waves[_wave - 1][i];
            scheduler.Schedule(Milliseconds(1000 + 3000 * i), [this, entry](TaskContext /*context*/)
            {
                if (Creature* weapon = me->SummonCreature(entry, BeltStart, TEMPSUMMON_CORPSE_TIMED_DESPAWN,
                    5 * IN_MILLISECONDS))
                {
                    _unfinished.push_back(weapon->GetGUID());
                    if (_isBroken)
                        weapon->AddAura(SPELL_ELECTROMAGNETIC_BARRIER, weapon);
                }
            });
        }

        scheduler.Schedule(20s, [this](TaskContext /*context*/) { SendBots(); });
    }

    // Nobody is on the belt: bots break a weapon, at a price.
    void SendBots()
    {
        if (_isBroken || !IsFighting(me))
            return;

        std::vector<Player*> crew;
        for (Player* player : GetFighters(me->GetMap(), PlatformCenter, FightRadius))
        {
            if (!IsBot(player))
            {
                if (IsOnBelt(player->GetPosition()))
                    return;
            }
            else if (IsOnPlatform(player->GetPosition()) && !IsTank(player) && !IsHealer(player)
                && !HasAuraFor(player, SPELL_PATTERN_RECOGNITION))
                crew.push_back(player);
        }

        std::size_t const needed = Is25ManRaid() ? 4 : 2;
        if (crew.size() < needed)
            return;

        for (WeaponRow const& row : Weapons)
            for (ObjectGuid const& guid : _unfinished)
            {
                Creature* weapon = me->GetMap()->GetCreature(guid);
                if (!weapon || !weapon->IsAlive() || weapon->GetEntry() != row.unfinished)
                    continue;

                Acore::Containers::RandomShuffle(crew);
                crew.resize(needed);
                for (Player* player : crew)
                {
                    StrikeFor(weapon, player, SPELL_PURIFICATION_BEAM, int32(player->CountPctFromMaxHealth(25)));
                    if (player->IsAlive())
                        player->AddAura(SPELL_PATTERN_RECOGNITION, player);
                }
                Unit::Kill(me, weapon);
                return;
            }
    }

    void FinishWave()
    {
        std::vector<uint32> const weapons = _arrived;
        _arrived.clear();
        _unfinished.clear();
        if (!_isBroken)
            DoCastSelf(SPELL_DEFENSIVE_MATRIX, true);
        _isBroken = false;

        for (Player* player : GetFighters(me->GetMap(), PlatformCenter, FightRadius))
            if (IsOnBelt(player->GetPosition()))
                SetDown(player, ThrownFromBelt);

        scheduler.Schedule(7s, [this, weapons](TaskContext /*context*/)
        {
            uint32 const overcharged = ChooseOvercharged(weapons);
            for (std::size_t i = 0; i < weapons.size() && i < std::size(WeaponPlaces); ++i)
                if (WeaponRow const* row = FindWeapon(weapons[i]))
                {
                    // Only the first of a kind.
                    bool const isOvercharged = overcharged == weapons[i]
                        && std::find(weapons.begin(), weapons.end(), overcharged) == weapons.begin() + i;
                    uint32 const slot = uint32(i);
                    Milliseconds const wait(100 + 3000 * slot);
                    scheduler.Schedule(wait, [this, row, slot, isOvercharged](TaskContext /*context*/)
                    {
                        SendWeapon(*row, slot, isOvercharged);
                    });
                }
        });
    }

    // Heroic: one of them, not the same kind twice.
    uint32 ChooseOvercharged(std::vector<uint32> const& weapons)
    {
        if (!IsHeroic())
            return 0;

        for (WeaponRow const& row : Weapons)
            if (row.text && row.unfinished != _lastOvercharged
                && std::find(weapons.begin(), weapons.end(), row.unfinished) != weapons.end())
            {
                _lastOvercharged = row.unfinished;
                return row.unfinished;
            }

        return 0;
    }

    void SendWeapon(WeaponRow const& row, uint32 slot, bool isOvercharged)
    {
        Creature* base = row.base ? me->SummonCreature(row.base, WeaponStart, TEMPSUMMON_TIMED_DESPAWN,
            60 * IN_MILLISECONDS) : nullptr;
        Creature* weapon = me->SummonCreature(row.weapon, WeaponStart, TEMPSUMMON_TIMED_DESPAWN, 60 * IN_MILLISECONDS);
        if (!weapon)
            return;

        if (base)
        {
            weapon->EnterVehicle(base, 0);
            MakeProp(base);
        }

        if (isOvercharged)
        {
            PilotSays(row.text);
            if (row.overchargedModel)
                if (CreatureTemplate const* model = sObjectMgr->GetCreatureTemplate(row.overchargedModel))
                    if (CreatureModel const* display = model->GetModelByIdx(0))
                        weapon->SetDisplayId(display->CreatureDisplayID);
            weapon->AI()->SetData(DATA_OVERCHARGED, 1);
            me->CastSpell(weapon, SPELL_OVERCHARGE_WEAPON, true);
        }
        weapon->AI()->SetData(DATA_SLOT, slot);
    }

    // The arrays of the three rows, each at the beginning of its lane.
    void FindLasers()
    {
        for (auto& line : _lanes)
            for (LaserLane& lane : line)
                lane = LaserLane();

        std::list<Creature*> arrays;
        me->GetCreatureListWithEntryInGrid(arrays, NPC_LASER_ARRAY, 300.0f);
        for (std::size_t i = 0; i < std::size(LaserLines); ++i)
        {
            std::vector<Creature*> row;
            for (Creature* array : arrays)
                if (std::abs(GetAlongBelt(array->GetPosition()) - LaserLines[i]) < 8.0f)
                    row.push_back(array);
            std::sort(row.begin(), row.end(), [](Creature* left, Creature* right)
            {
                return GetAcrossBelt(left->GetPosition()) < GetAcrossBelt(right->GetPosition());
            });
            if (row.empty())
                continue;

            row.resize(std::min<std::size_t>(row.size(), LanesPerLine));
            _firstLane[i] = GetAcrossBelt(row.front()->GetPosition());
            for (std::size_t lane = 0; lane < row.size(); ++lane)
            {
                _lanes[i][lane].array = row[lane]->GetGUID();
                if (Creature* beam = PlaceMark(me, PointFrom(row[lane]->GetPosition(), LaneWidth / 2.0f,
                    BeltStart.GetOrientation() + float(M_PI) / 2.0f), 0ms, 0))
                    _lanes[i][lane].beam = beam->GetGUID();
            }
        }
    }

    void SwitchLaser(LaserLane& lane, bool isOn)
    {
        lane.isOn = isOn;
        Creature* beam = lane.beam ? me->GetMap()->GetCreature(lane.beam) : nullptr;
        if (!beam)
            return;

        if (isOn)
            ShowLook(beam, SPELL_CONVEYOR_DEATH_BEAM);
        else
            HideLook(beam, SPELL_CONVEYOR_DEATH_BEAM);
    }

    // Three of five in every row; heroic four, and the gap wanders.
    void MixLasers()
    {
        for (uint32 i = 0; i < std::size(LaserLines); ++i)
        {
            if (IsHeroic())
            {
                _gaps[i] = urand(0, LanesPerLine - 1);
                scheduler.Schedule(Milliseconds(100 + 1000 * i), [this, i](TaskContext context)
                {
                    _gaps[i] = (_gaps[i] + 1) % LanesPerLine;
                    for (uint8 lane = 0; lane < LanesPerLine; ++lane)
                        if (_lanes[i][lane].isOn != (lane != _gaps[i]))
                            SwitchLaser(_lanes[i][lane], lane != _gaps[i]);
                    context.Repeat(3s);
                });
                continue;
            }

            std::array<bool, LanesPerLine> isOn = { true, true, true, false, false };
            Acore::Containers::RandomShuffle(isOn);
            for (uint8 lane = 0; lane < LanesPerLine; ++lane)
                SwitchLaser(_lanes[i][lane], isOn[lane]);
        }
    }

    // Who runs through a row between two looks is hit as well.
    void WatchLasers()
    {
        for (Player* player : GetFighters(me->GetMap(), PlatformCenter, FightRadius))
        {
            if (IsBot(player))
                continue;

            if (!IsOnBelt(player->GetPosition()))
            {
                _beltPlaces.erase(player->GetGUID());
                continue;
            }

            float const along = GetAlongBelt(player->GetPosition());
            float const across = GetAcrossBelt(player->GetPosition());
            auto const [place, isNew] = _beltPlaces.try_emplace(player->GetGUID(), along);
            float const before = place->second;
            place->second = along;
            if (isNew)
                continue;

            for (std::size_t i = 0; i < std::size(LaserLines); ++i)
            {
                bool const isCrossed = (before - LaserLines[i]) * (along - LaserLines[i]) <= 0.0f;
                if (!isCrossed && std::abs(along - LaserLines[i]) > 1.0f)
                    continue;

                int32 const lane = int32(std::floor((across - _firstLane[i]) / LaneWidth));
                if (lane < 0 || lane >= LanesPerLine || !_lanes[i][lane].isOn)
                    continue;

                if (Creature* array = me->GetMap()->GetCreature(_lanes[i][lane].array))
                    StrikeWith(array, player, SPELL_PURIFICATION_BEAM);
                break;
            }
        }
    }

    // ------------------------------------------------- the platform

    // Somebody who stands away from him.
    void AimSaw()
    {
        std::vector<Player*> fighters = GetPlatformFighters(me->GetMap());
        std::vector<Player*> distant = fighters;
        std::erase_if(distant, [this](Player* player)
        {
            return IsTank(player) || player->GetExactDist2d(me) < 13.5f;
        });
        if (distant.size() >= (Is25ManRaid() ? 7u : 3u))
            fighters = distant;
        if (fighters.empty())
            return;

        Player* target = fighters[urand(0, uint32(fighters.size()) - 1)];
        _sawTarget = target->GetGUID();
        DCPandaria::SayIfText(me, TEXT_SAWBLADE, target);
        DoCast(target, SPELL_LAUNCH_SAWBLADE);
    }

    void LaunchSaw()
    {
        Player* target = ObjectAccessor::GetPlayer(*me, _sawTarget);
        if (!target || !IsOnPlatform(target->GetPosition()))
            target = PickOnPlatform(me);
        if (!target)
            return;

        Creature* saw = me->SummonCreature(NPC_SAWBLADE, me->GetPosition(), TEMPSUMMON_MANUAL_DESPAWN);
        if (!saw)
            return;

        // Its number is its place on the arc of the overcharged magnet.
        saw->AI()->SetData(DATA_SLOT, _saws++);
        saw->AI()->SetGUID(target->GetGUID());
    }

    void EndFight()
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        for (auto& line : _lanes)
            for (LaserLane& lane : line)
                SwitchLaser(lane, false);
        summons.DespawnAll();
        for (uint32 aura : FightAuras)
            RemoveAuraFromPlayers(me, aura);
    }

    uint32 _wave = 0;
    bool _isBroken = false;
    std::vector<uint32> _arrived;
    GuidVector _unfinished;
    uint32 _saws = 0;
    uint32 _lastOvercharged = 0;
    uint32 _beltTime = 0;
    uint32 _waitTime = 0;
    uint32 _botSeconds = 0;
    ObjectGuid _sawTarget;
    std::array<std::array<LaserLane, LanesPerLine>, std::size(LaserLines)> _lanes;
    std::array<float, std::size(LaserLines)> _firstLane = { };
    std::array<uint32, std::size(LaserLines)> _gaps = { };
    std::unordered_map<ObjectGuid, float> _beltPlaces;
};

// 71520 - Siege Engineer Helper Bunny: watches the pipes, the belt and the pit, before, during and after the fight
struct npc_soo_blackfuse_helper : public ScriptedAI
{
    npc_soo_blackfuse_helper(Creature* creature) : ScriptedAI(creature)
    {
        me->setActive(true);
        me->SetReactState(REACT_PASSIVE);
    }

    void AttackStart(Unit* /*target*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        InstanceScript* instance = me->GetInstanceScript();
        if (!instance)
            return;

        _time += diff;
        if (_time < 250)
            return;

        _time = 0;
        for (auto const& ref : me->GetMap()->GetPlayers())
            if (Player* player = ref.GetSource())
                if (player->IsInWorld() && !player->IsGameMaster() && !player->GetMovementMgr().IsBeingTeleported())
                    WatchPlayer(instance, player);

        if (++_ticks % 4 == 0)
            BringBots(instance);
    }

private:
    template <std::size_t Count>
    static bool IsInPipe(Player const* player, PipeMouth const (&pipes)[Count])
    {
        return std::any_of(std::begin(pipes), std::end(pipes), [player](PipeMouth const& pipe)
        {
            float const above = player->GetPositionZ() - pipe.Z;
            return player->GetExactDist2d(pipe.X, pipe.Y) < pipe.Radius && above > -12.0f && above < pipe.Radius + 2.0f;
        });
    }

    void WatchPlayer(InstanceScript* instance, Player* player)
    {
        Position const place = player->GetPosition();
        if (place.GetExactDist2d(PlatformCenter) > 250.0f)
            return;

        bool const isFight = IsFighting(me);
        if (place.GetPositionZ() < PitDepth)
        {
            // In the fight a fall is a death, but the body comes back up. Bots do not see the edge.
            if (player->IsAlive() && isFight && !IsBot(player))
                Unit::Kill(player, player);
            if (player->IsAlive() || !player->HasPlayerFlag(PLAYER_FLAGS_GHOST))
                SetDown(player, PlatformCenter);
            return;
        }

        if (!player->IsAlive())
            return;

        if (IsInPipe(player, PipesFromHall))
        {
            bool const isOpen = !isFight && instance->GetData(DATA_SIEGECRAFTER_PRE_EVENT) == DONE;
            SetDown(player, isOpen ? PlatformArrival : HallArrival);
        }
        else if (IsInPipe(player, PipesToHall))
            SetDown(player, isFight ? PlatformArrival : HallArrival);
        else if (IsInPipe(player, PipesToBelt))
        {
            if (isFight && !IsBot(player) && !HasAuraFor(player, SPELL_PATTERN_RECOGNITION))
            {
                player->AddAura(SPELL_PATTERN_RECOGNITION, player);
                SetDown(player, BeltArrival);
            }
            else
                SetDown(player, PlatformFromBelt);
        }
        else if (IsInPipe(player, PipesFromBelt))
            SetDown(player, PlatformFromBelt);
        else if (IsOnBelt(place))
        {
            float const along = GetAlongBelt(place);
            if (!isFight || IsBot(player))
                SetDown(player, PlatformFromBelt);
            // The presses at both ends.
            else if (along < BeltFirstGate || along > BeltLastGate)
            {
                Unit::Kill(player, player);
                SetDown(player, PlatformCenter);
            }
            else
                HoldAura(me, player, SPELL_ON_CONVEYOR, 1500ms);
        }
    }

    static bool IsInHall(Position const& place)
    {
        return place.GetExactDist2d(HallArrival) < HallRadius && place.GetPositionZ() > HallFloor
            && !IsOnBelt(place);
    }

    // Everywhere on this side of the pipes, also in the void beside the platform: no way on foot leads out of here, and
    // a bot that sets off for the Paragons walks straight over the edge.
    static bool IsBehindPipes(Position const& place)
    {
        return IsOnPlatform(place) || (place.GetPositionX() > 1740.0f && place.GetPositionY() < -5540.0f
            && place.GetPositionZ() > PitDepth && !IsInHall(place));
    }

    // Bots do not find the pipes: they come after the first player, and by themselves in a raid of bots.
    void BringBots(InstanceScript* instance)
    {
        // Who was late when a player has started the fight.
        if (IsFighting(me))
        {
            _botSeconds = 0;
            for (Player* player : GetFighters(me->GetMap(), HallArrival, HallRadius))
                if (IsBot(player) && IsInHall(player->GetPosition()))
                    SetDown(player, PlatformArrival);
            return;
        }

        bool const isOver = instance->GetBossState(DATA_SIEGECRAFTER_BLACKFUSE) == DONE;
        if (!isOver && instance->GetData(DATA_SIEGECRAFTER_PRE_EVENT) != DONE)
        {
            _botSeconds = 0;
            return;
        }

        // No way leads back from the hall to the platform: who still lies there after the fight has to come along.
        std::vector<Player*> bodies;
        if (isOver)
            for (auto const& ref : me->GetMap()->GetPlayers())
                if (Player* player = ref.GetSource())
                    if (player->IsInWorld() && !player->GetMovementMgr().IsBeingTeleported() && !player->IsAlive()
                        && IsBot(player)
                        && !player->HasPlayerFlag(PLAYER_FLAGS_GHOST) && IsBehindPipes(player->GetPosition()))
                        bodies.push_back(player);

        std::vector<Player*> bots;
        bool isAnybodyFighting = false;
        bool isPlayerThere = false;
        for (Player* player : GetFighters(me->GetMap(), PlatformCenter, 250.0f))
        {
            bool const isInHall = IsInHall(player->GetPosition());
            bool const isOnPlatform = isOver ? IsBehindPipes(player->GetPosition())
                : IsOnPlatform(player->GetPosition());
            isAnybodyFighting |= player->IsInCombat();
            if (!IsBot(player))
                isPlayerThere |= isOver ? isInHall : isOnPlatform;
            else if (isOver ? isOnPlatform : isInHall)
                bots.push_back(player);
        }

        if ((bots.empty() && bodies.empty()) || isAnybodyFighting)
        {
            _botSeconds = 0;
            return;
        }

        // Bots alone get the time to rest or to look at the corpse first, and to raise their dead.
        if (IsRaidOfBots(me->GetMap()))
        {
            if (++_botSeconds < (!bodies.empty() ? 120u : isOver ? 20u : 30u))
                return;
        }
        else if (!isPlayerThere)
            return;

        _botSeconds = 0;
        bots.insert(bots.end(), bodies.begin(), bodies.end());
        for (Player* bot : bots)
            SetDown(bot, isOver ? HallArrival : PlatformArrival);
    }

    uint32 _time = 0;
    uint32 _ticks = 0;
    uint32 _botSeconds = 0;
};

// 71591 - Automated Shredder
struct npc_soo_blackfuse_shredder : public ScriptedAI
{
    npc_soo_blackfuse_shredder(Creature* creature) : ScriptedAI(creature)
    {
        scheduler.ClearValidator();
        MakeSteadfast(me);
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        scheduler.Schedule(200ms, [this](TaskContext context)
        {
            me->GetMotionMaster()->MoveJump(ShredderLanding, 25.0f, 15.0f);
            context.Schedule(4s, [this](TaskContext /*context*/) { Land(); });
        });
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_OVERLOAD, 6s);
        events.ScheduleEvent(EVENT_DEATH_FROM_ABOVE, 19s);
        if (InstanceScript* instance = me->GetInstanceScript())
            instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    // He lies on his back after the fall.
    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*mask*/) override
    {
        if (_isStunned)
            damage *= 3;
    }

    void JustDied(Unit* /*killer*/) override
    {
        if (InstanceScript* instance = me->GetInstanceScript())
            instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        if (Creature* blackfuse = FindBlackfuse(me))
            if (IsFighting(me))
                blackfuse->CastSpell(blackfuse, SPELL_PROTECTIVE_FRENZY, true);
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        if (spell->Id == SpellFor(me, SPELL_DEATH_FROM_ABOVE_LEAP))
            Leap();
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
        if (_isLeaping || _isStunned || !UpdateVictim())
            return;

        _repairTime += diff;
        if (_repairTime >= IN_MILLISECONDS)
        {
            _repairTime = 0;
            GetRepaired();
        }

        events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            if (eventId == EVENT_OVERLOAD)
            {
                DoCastSelf(SPELL_OVERLOAD);
                events.Repeat(11s);
            }
            else
            {
                MarkTarget(me, me->GetPosition(), 8s, SPELL_DEATH_FROM_ABOVE_MARK);
                DoCastSelf(SPELL_DEATH_FROM_ABOVE_LEAP);
                events.Repeat(40s);
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

private:
    enum Events { EVENT_OVERLOAD = 1, EVENT_DEATH_FROM_ABOVE };

    void Land()
    {
        me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        me->SetReactState(REACT_AGGRESSIVE);
        me->SetHomePosition(me->GetPosition());
        DoZoneInCombat(me);
    }

    // Blackfuse's machine mends whatever stands near him.
    void GetRepaired()
    {
        Creature* blackfuse = FindBlackfuse(me);
        if (blackfuse && me->IsWithinDist2d(blackfuse, 35.0f) && !IsRaidOfBots(me->GetMap()))
            HoldAura(blackfuse, me, SPELL_REPAIR_BEAM, 3500ms);
    }

    void Leap()
    {
        _isLeaping = true;
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MoveJump(PointFrom(me->GetPosition(), 1.0f, me->GetOrientation()), 0.5f, 22.0f);
        scheduler.Schedule(2200ms, [this](TaskContext context)
        {
            _isLeaping = false;
            _isStunned = true;
            DoCastSelf(SPELL_DEATH_FROM_ABOVE, true);
            context.Schedule(5s, [this](TaskContext /*context*/)
            {
                _isStunned = false;
                if (Unit* victim = me->GetVictim())
                    me->GetMotionMaster()->MoveChase(victim);
            });
        });
    }

    bool _isLeaping = false;
    bool _isStunned = false;
    uint32 _repairTime = 0;
};

// 71532 - Sawblade: flies to its place and stays there until a magnet takes it
struct npc_soo_blackfuse_saw : public ScriptedAI
{
    npc_soo_blackfuse_saw(Creature* creature) : ScriptedAI(creature)
    {
        MakeProp(me);
    }

    void AttackStart(Unit* /*target*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void SetData(uint32 type, uint32 value) override
    {
        if (type == DATA_SLOT)
            _number = value;
    }

    // The player it flies to, later the magnet.
    void SetGUID(ObjectGuid const& guid, int32 /*id*/) override
    {
        _target = guid;
        if (guid.IsPlayer())
            if (Player* player = ObjectAccessor::GetPlayer(*me, guid))
                FlyTo(player->GetPosition(), 30.0f);
    }

    void DoAction(int32 action) override
    {
        // Not out of its first flight.
        if (_isLeaving || _clock < 2500)
            return;

        if (action == ACTION_TO_MAGNET)
        {
            Creature* magnet = me->GetMap()->GetCreature(_target);
            if (!magnet)
                return;

            _isLeaving = true;
            Position place = magnet->GetPosition();
            place.m_positionZ = me->GetPositionZ();
            FlyTo(place, 20.0f);
            me->DespawnOrUnsummon(Milliseconds(uint32(me->GetExactDist2d(place) * 50.0f) + 300));
        }
        else if (action == ACTION_REFORM_NEAR || action == ACTION_REFORM_FAR)
        {
            // Ten places on a half circle; near the magnets, then on the far side of the platform.
            bool const isNear = action == ACTION_REFORM_NEAR;
            float const angle = SawArc.GetOrientation() + (_number % 10) * float(M_PI) / 9.0f;
            FlyTo(PointFrom(isNear ? SawArc : PlatformCenter, isNear ? 12.5f : 55.0f, angle), 25.0f);
        }
    }

    void UpdateAI(uint32 diff) override
    {
        _time += diff;
        if (_time < 200)
            return;

        _clock += _time;
        _time = 0;
        for (Player* player : GetPlatformFighters(me->GetMap(), 4.0f, me->GetPosition()))
        {
            // Bots do not walk around it: one cut per flight.
            auto const last = _hits.find(player->GetGUID());
            if (last != _hits.end() && (IsBot(player) || _clock < last->second + 1500))
                continue;

            _hits[player->GetGUID()] = _clock;
            StrikeSparing(me, player, SPELL_SERRATED_SLASH, 25);
            if (player->IsAlive() && !IsBot(player))
                player->KnockbackFrom(me->GetPositionX(), me->GetPositionY(), 8.0f, 5.0f);
        }

        if (Creature* shredder = me->FindNearestCreature(NPC_AUTOMATED_SHREDDER, 5.0f))
            HoldAura(me, shredder, SPELL_SERRATED_SLASH_SHREDDER, 1000ms);
    }

private:
    void FlyTo(Position const& place, float speed)
    {
        _hits.clear();
        me->GetMotionMaster()->MoveCharge(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ() + 0.5f,
            speed);
    }

    ObjectGuid _target;
    uint32 _number = 0;
    uint32 _time = 0;
    uint32 _clock = 0;
    bool _isLeaving = false;
    std::unordered_map<ObjectGuid, uint32> _hits;
};

// 71606, 71694, 71751, 71790, 72904 - the unfinished weapons on the belt
struct npc_soo_blackfuse_unfinished : public ScriptedAI
{
    npc_soo_blackfuse_unfinished(Creature* creature) : ScriptedAI(creature)
    {
        MakeSteadfast(me);
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatMovement(false);
    }

    void AttackStart(Unit* /*target*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == POINT_END)
            _wayTime = 0;
    }

    void JustDied(Unit* /*killer*/) override
    {
        SendFrame(ENCOUNTER_FRAME_DISENGAGE);
        Tell(DATA_WEAPON_BROKEN);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!_hasStarted)
        {
            _hasStarted = true;
            SendFrame(ENCOUNTER_FRAME_ENGAGE);
            Position const goal = PointFrom(BeltStart, BeltLength, BeltStart.GetOrientation());
            me->GetMotionMaster()->MovePoint(POINT_END, goal, FORCED_MOVEMENT_NONE, BeltSpeed, false);
            // Not only the movement decides whether it arrives.
            _wayTime = uint32(BeltLength / BeltSpeed * IN_MILLISECONDS) + 500;
            return;
        }

        _threatTime += diff;
        if (_threatTime >= 500)
        {
            // Bots on the platform take whatever threatens their raid for a target and would jump after it.
            _threatTime = 0;
            me->GetThreatMgr().ClearAllThreat();
        }

        if (_wayTime > diff)
        {
            _wayTime -= diff;
            return;
        }

        if (_hasArrived)
            return;

        _hasArrived = true;
        SendFrame(ENCOUNTER_FRAME_DISENGAGE);
        Tell(DATA_WEAPON_ARRIVED);
        me->DespawnOrUnsummon(1ms);
    }

private:
    enum Points : uint32 { POINT_END = 1 };

    void Tell(uint32 type)
    {
        if (Creature* blackfuse = FindBlackfuse(me))
            blackfuse->AI()->SetData(type, me->GetEntry());
    }

    void SendFrame(EncounterFrameType type)
    {
        if (InstanceScript* instance = me->GetInstanceScript())
            instance->SendEncounterUnit(type, me);
    }

    uint32 _wayTime = 0;
    uint32 _threatTime = 0;
    bool _hasStarted = false;
    bool _hasArrived = false;
};

// 71638 - missile turret, 71696 - electromagnet, 71752 - laser turret, 71795 - carrier of the crawler mines, 72905 -
// Deathdealer turret: 30 seconds beside the platform
struct npc_soo_blackfuse_weapon : public ScriptedAI
{
    npc_soo_blackfuse_weapon(Creature* creature) : ScriptedAI(creature)
    {
        scheduler.ClearValidator();
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatMovement(false);
    }

    void AttackStart(Unit* /*target*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    // Everything belongs to Blackfuse, so that it goes with his fight.
    void JustSummoned(Creature* summon) override
    {
        if (Creature* blackfuse = FindBlackfuse(me))
            blackfuse->AI()->JustSummoned(summon);
        if (_isOvercharged && summon->IsAIEnabled)
            summon->AI()->SetData(DATA_OVERCHARGED, 1);
    }

    void SetData(uint32 type, uint32 value) override
    {
        if (type == DATA_OVERCHARGED)
        {
            _isOvercharged = true;
            me->AddAura(SPELL_OVERCHARGED, me);
        }
        else if (type == DATA_SLOT && value < std::size(WeaponPlaces))
        {
            if (me->GetEntry() == NPC_ACTIVATED_CRAWLER_MINE_VEHICLE)
                LoadMines();
            Position const& place = WeaponPlaces[value];
            Move(place);
            scheduler.Schedule(GetWayTime(place) + 2s, [this](TaskContext /*context*/) { Work(); });
            scheduler.Schedule(GetWayTime(place) + 30s, [this](TaskContext /*context*/) { Leave(); });
        }
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }

private:
    Milliseconds GetWayTime(Position const& place) const
    {
        return Milliseconds(uint32(me->GetExactDist2d(place) / WeaponSpeed * IN_MILLISECONDS));
    }

    void Move(Position const& place)
    {
        Unit* base = me->GetVehicleBase();
        (base ? base : me)->GetMotionMaster()->MovePoint(0, place, FORCED_MOVEMENT_NONE, WeaponSpeed, false);
    }

    void Work()
    {
        me->SetFacingTo(me->GetAngle(&PlatformCenter));
        switch (me->GetEntry())
        {
            case NPC_ACTIVATED_MISSILE_TURRET:
                FireMissiles(_isOvercharged ? 4 : IsHeroic() ? 2 : 1);
                break;
            case NPC_ACTIVATED_LASER_TURRET:
                if (_isOvercharged)
                    CarveCircles();
                else
                    FireLaser(IsHeroic() ? 2 : 1);
                break;
            case NPC_ACTIVATED_ELECTROMAGNET:
                ShowLook(me, SPELL_MAGNETIC_PULL);
                Crush(0);
                break;
            case NPC_ACTIVATED_CRAWLER_MINE_VEHICLE:
                LaunchMine();
                break;
            case NPC_ACTIVATED_DEATHDEALER_TURRET:
                KillSix();
                break;
            default:
                break;
        }
    }

    void Leave()
    {
        scheduler.CancelAll();
        if (me->GetEntry() == NPC_ACTIVATED_ELECTROMAGNET)
        {
            HideLook(me, SPELL_MAGNETIC_PULL);
            ActSaws(ACTION_TO_MAGNET);
        }

        Unit* base = me->GetVehicleBase();
        Milliseconds const way = GetWayTime(WeaponExit);
        Move(WeaponExit);
        if (base && base->IsCreature())
            base->ToCreature()->DespawnOrUnsummon(way);
        me->DespawnOrUnsummon(way);
    }

    // The missile comes down at the edge on Blackfuse's side; every further one an eighth of the circle further. Its
    // spell marks the place for as long as it flies.
    void FireMissiles(uint32 count)
    {
        Creature* blackfuse = FindBlackfuse(me);
        if (!blackfuse || !count)
            return;

        Position const place = PointFrom(PlatformCenter, 52.0f, PlatformCenter.GetAngle(blackfuse)
            - _shots++ * float(M_PI) / 4.0f);
        me->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(),
            _isOvercharged ? SPELL_SHOCKWAVE_MISSILE_HC : SPELL_SHOCKWAVE_MISSILE, false);
        if (count > 1)
            scheduler.Schedule(_isOvercharged ? 12s : 15s, [this, count](TaskContext /*context*/)
            {
                FireMissiles(count - 1);
            });
    }

    void FireLaser(uint32 count)
    {
        if (Player* target = PickOnPlatform(me, SPELL_LOCKED_ON, true))
            if (Creature* spot = me->SummonCreature(NPC_LASER_TARGET_BUNNY, target->GetPosition(),
                TEMPSUMMON_TIMED_DESPAWN, 20 * IN_MILLISECONDS))
                spot->AI()->SetGUID(target->GetGUID());
        if (count > 1)
            scheduler.Schedule(16500ms, [this, count](TaskContext /*context*/) { FireLaser(count - 1); });
    }

    void CarveCircles()
    {
        for (uint32 i = 0; i < 3; ++i)
            if (Creature* spot = me->SummonCreature(NPC_LASER_TARGET_BUNNY, PlatformCenter, TEMPSUMMON_TIMED_DESPAWN,
                30 * IN_MILLISECONDS))
                spot->AI()->SetData(DATA_CARVES, i);
    }

    void ActSaws(int32 action)
    {
        std::list<Creature*> saws;
        me->GetCreatureListWithEntryInGrid(saws, NPC_SAWBLADE, 250.0f);
        for (Creature* saw : saws)
            if (saw->IsAIEnabled)
            {
                saw->AI()->SetGUID(me->GetGUID());
                saw->AI()->DoAction(action);
            }
    }

    // Once a second: everybody on the platform is crushed and drawn to the magnet, and so are the saws.
    void Crush(uint32 second)
    {
        for (Player* player : GetPlatformFighters(me->GetMap()))
        {
            HoldDamage(me, player, SPELL_MAGNETIC_CRUSH, 2500ms, 3);
            if (second % 4 == 3 && !IsBot(player))
            {
                // The overcharged one pushes in every other turn.
                bool const isPush = _isOvercharged && (second / 5) % 2;
                float const angle = isPush ? player->GetAngle(me) : me->GetAngle(player);
                Position const origin = PointFrom(player->GetPosition(), 5.0f, angle);
                player->KnockbackFrom(origin.GetPositionX(), origin.GetPositionY(), 9.0f, 4.0f);
            }
        }

        if (!_isOvercharged)
            ActSaws(ACTION_TO_MAGNET);
        else if (second % 5 == 0)
            ActSaws((second / 5) % 2 ? ACTION_REFORM_FAR : ACTION_REFORM_NEAR);

        scheduler.Schedule(1s, [this, second](TaskContext /*context*/) { Crush(second + 1); });
    }

    // ------------------------------------------------- crawler mines

    void LoadMines()
    {
        _mines = Is25ManRaid() ? 8 : 3;
        for (int8 seat = 0; seat < 3; ++seat)
            if (Creature* mine = me->SummonCreature(NPC_SIEGECRAFTER_CRAWLER_MINE, me->GetPosition(),
                TEMPSUMMON_CORPSE_TIMED_DESPAWN, 3 * IN_MILLISECONDS))
            {
                mine->EnterVehicle(me, seat);
                _loaded.push_back(mine->GetGUID());
            }
    }

    void LaunchMine()
    {
        if (!_mines)
            return;

        --_mines;
        Creature* mine = nullptr;
        if (!_loaded.empty())
        {
            mine = me->GetMap()->GetCreature(_loaded.back());
            _loaded.pop_back();
        }
        if (!mine)
            mine = me->SummonCreature(NPC_SIEGECRAFTER_CRAWLER_MINE, me->GetPosition(), TEMPSUMMON_CORPSE_TIMED_DESPAWN,
                3 * IN_MILLISECONDS);
        SendAction(mine, ACTION_LAND);
        scheduler.Schedule(Is25ManRaid() ? 3s : 5s, [this](TaskContext /*context*/) { LaunchMine(); });
    }

    // ------------------------------------------------- the end

    // Nobody is spared: this is his enrage.
    void KillSix()
    {
        std::vector<Player*> fighters = GetPlatformFighters(me->GetMap());
        Acore::Containers::RandomShuffle(fighters);
        if (fighters.size() > 6)
            fighters.resize(6);
        for (Player* player : fighters)
            me->CastSpell(player, SPELL_DEATHDEALER, true);
        scheduler.Schedule(6s, [this](TaskContext /*context*/) { KillSix(); });
    }

    bool _isOvercharged = false;
    uint32 _shots = 0;
    uint32 _mines = 0;
    GuidVector _loaded;
};

// 71740 - Laser Target Bunny: the spot of a laser. It creeps after a player and leaves burning ground. Shanna
// Sparkfizz uses it as well.
struct npc_soo_blackfuse_laser : public ScriptedAI
{
    npc_soo_blackfuse_laser(Creature* creature) : ScriptedAI(creature)
    {
        scheduler.ClearValidator();
        MakeProp(me);
        me->SetSpeed(MOVE_WALK, 0.64f, true);
        me->SetSpeed(MOVE_RUN, 0.64f, true);
        _source = me->IsSummon() ? me->ToTempSummon()->GetSummonerGUID() : ObjectGuid::Empty;
    }

    void AttackStart(Unit* /*target*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void SetGUID(ObjectGuid const& guid, int32 /*id*/) override
    {
        Follow(ObjectAccessor::GetPlayer(*me, guid));
        ShowBeam(true);
        scheduler.Schedule(2s, [this](TaskContext context)
        {
            Player* target = ObjectAccessor::GetPlayer(*me, _target);
            if (!target || !target->IsAlive() || IsOnBelt(target->GetPosition()))
                Follow(PickNext());
            Burn(context.GetRepeatCounter() < 3 ? 4 : 2);
            if (context.GetRepeatCounter() < 18)
            {
                context.Repeat(750ms);
                return;
            }

            ShowBeam(false);
            me->GetMotionMaster()->Clear();
            me->StopMoving();
        });
    }

    // Overcharged: nine tenths of a circle around the middle of the platform.
    void SetData(uint32 type, uint32 value) override
    {
        if (type != DATA_CARVES)
            return;

        static float const radii[] = { 55.0f, 35.0f, 16.0f };
        static float const starts[] = { 3.59f, 2.26f, 4.07f };
        float const radius = radii[value % 3];
        float const start = starts[value % 3];
        ShowBeam(true);
        scheduler.Schedule(500ms, [this, radius, start](TaskContext context)
        {
            uint32 const step = context.GetRepeatCounter();
            if (step >= 36 || !IsFighting(me))
            {
                ShowBeam(false);
                return;
            }

            Position const place = PointFrom(PlatformCenter, radius, start - step * float(M_PI) / 20.0f);
            me->NearTeleportTo(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), 0.0f);
            // The inner circles need fewer flames to close.
            if (radius > 40.0f || step % 2 == 0)
                LeaveFire(place, 8s);
            BurnPlayers(me, 6, true);
            context.Repeat(450ms);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }

private:
    // In Blackfuse's fight he owns everything, otherwise whoever has called the laser.
    Creature* GetKeeper() const
    {
        return IsFighting(me) ? FindBlackfuse(me) : me->GetMap()->GetCreature(_source);
    }

    Player* PickNext()
    {
        if (IsFighting(me))
            return PickOnPlatform(me, SPELL_LOCKED_ON, true);

        return PickFighter(me->GetMap(), me->GetPosition(), 60.0f);
    }

    void ShowBeam(bool isOn)
    {
        if (Creature* source = me->GetMap()->GetCreature(_source))
            SetBeam(source, isOn ? me->GetGUID() : ObjectGuid::Empty, isOn ? SPELL_DISINTEGRATION_LASER : 0);
        if (isOn)
            ShowLook(me, SPELL_DISINTEGRATION_LASER);
        else
            HideLook(me, SPELL_DISINTEGRATION_LASER);
    }

    void Follow(Player* target)
    {
        if (!target)
            return;

        _target = target->GetGUID();
        DCPandaria::SayIfText(me, TEXT_LOCKED_ON, target);
        HoldAura(me, target, SPELL_LOCKED_ON, 15s);
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MoveFollow(target, 0.0f, 0.0f);
    }

    void Burn(int32 botPct)
    {
        BurnPlayers(me, botPct, true);
        if (Creature* shredder = me->FindNearestCreature(NPC_AUTOMATED_SHREDDER, 5.0f))
            HoldAura(me, shredder, SPELL_SUPERHEATED, 2500ms);
        if (_lastFire.GetExactDist2d(me) < 2.5f)
            return;

        _lastFire = me->GetPosition();
        LeaveFire(_lastFire, 45s);
    }

    void LeaveFire(Position const& place, Milliseconds time)
    {
        Creature* keeper = GetKeeper();
        Creature* fire = keeper ? PlaceMark(keeper, place, time, VISUAL_FLAMES) : nullptr;
        if (!fire)
            return;

        // Bots do not walk around it: only the spot of the laser itself burns them.
        Pulse(fire, 1s, [](Unit* mark)
        {
            BurnPlayers(mark, 0, false);
            return true;
        });
    }

    static void BurnPlayers(Unit* fire, int32 botPct, bool burnsBots)
    {
        for (Player* player : GetFighters(fire->GetMap(), fire->GetPosition(), 3.5f))
        {
            if (!IsBot(player))
                HoldAura(fire, player, SPELL_SUPERHEATED, 1500ms);
            else if (burnsBots)
                StrikeSparing(fire, player, SPELL_SUPERHEATED_DAMAGE, botPct);
        }
    }

    ObjectGuid _source;
    ObjectGuid _target;
    Position _lastFire;
};

// 72052 - Shockwave Missile, 72832 - Overcharged Shockwave Missile: six rings, one after the other. The overcharged one
// goes on until it is destroyed.
struct npc_soo_blackfuse_missile : public ScriptedAI
{
    npc_soo_blackfuse_missile(Creature* creature) : ScriptedAI(creature)
    {
        scheduler.ClearValidator();
        MakeSteadfast(me);
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatMovement(false);
        scheduler.Schedule(1s, [this](TaskContext /*context*/)
        {
            if (!IsFighting(me))
            {
                me->DespawnOrUnsummon();
                return;
            }

            if (me->GetEntry() == NPC_SHOCKWAVE_MISSILE_HC)
                DoZoneInCombat(me);
            CastRing(0);
        });
    }

    void AttackStart(Unit* /*target*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void OnSpellCast(SpellInfo const* spell) override
    {
        for (uint32 i = 0; i < std::size(Rings); ++i)
            if (spell->Id == SpellFor(me, Rings[i]))
            {
                uint32 next = i + 1;
                if (next == std::size(Rings))
                {
                    if (me->GetEntry() != NPC_SHOCKWAVE_MISSILE_HC)
                    {
                        DoCastSelf(SPELL_SHOCKWAVE_DESTRUCTION, true);
                        me->DespawnOrUnsummon(2s);
                        return;
                    }
                    next = 0;
                }

                scheduler.Schedule(100ms, [this, next](TaskContext /*context*/) { CastRing(next); });
                return;
            }
    }

    void JustDied(Unit* /*killer*/) override
    {
        DoCastSelf(SPELL_SHOCKWAVE_DESTRUCTION, true);
        me->DespawnOrUnsummon(2s);
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }

private:
    static constexpr uint32 Rings[] =
    {
        SPELL_SHOCKWAVE_INNER, SPELL_SHOCKWAVE_1, SPELL_SHOCKWAVE_2, SPELL_SHOCKWAVE_3, SPELL_SHOCKWAVE_4,
        SPELL_SHOCKWAVE_5
    };

    // The spell itself marks the ground that will break while he casts.
    void CastRing(uint32 ring)
    {
        if (!IsFighting(me) || !me->IsAlive())
            return;

        DoCastSelf(Rings[ring]);
    }
};

// 71788 - Crawler Mine
struct npc_soo_blackfuse_mine : public ScriptedAI
{
    npc_soo_blackfuse_mine(Creature* creature) : ScriptedAI(creature)
    {
        scheduler.ClearValidator();
        me->SetReactState(REACT_PASSIVE);
        // Those of an overcharged mine come out of it and start at once.
        if (me->IsSummon())
            if (Creature* source = me->GetMap()->GetCreature(me->ToTempSummon()->GetSummonerGUID()))
                if (source->GetEntry() == NPC_SIEGECRAFTER_CRAWLER_MINE)
                    scheduler.Schedule(500ms, [this](TaskContext /*context*/) { Start(); });
    }

    void AttackStart(Unit* /*target*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void JustSummoned(Creature* summon) override
    {
        if (Creature* blackfuse = FindBlackfuse(me))
            blackfuse->AI()->JustSummoned(summon);
    }

    void SetData(uint32 type, uint32 /*value*/) override
    {
        if (type != DATA_OVERCHARGED)
            return;

        _isOvercharged = true;
        me->AddAura(SPELL_OVERCHARGED, me);
        if (CreatureTemplate const* model = sObjectMgr->GetCreatureTemplate(NPC_OVERCHARGED_CRAWLER_MINE))
            if (CreatureModel const* display = model->GetModelByIdx(0))
                me->SetDisplayId(display->CreatureDisplayID);
        uint32 const health = std::max<uint32>(me->GetMaxHealth() / 2, 1);
        me->SetMaxHealth(health);
        me->SetHealth(health);
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_LAND || _hasStarted)
            return;

        me->ExitVehicle();
        Position place = PointFrom(me->GetPosition(), 40.0f, me->GetAngle(&PlatformCenter));
        place.m_positionZ = PlatformCenter.GetPositionZ();
        scheduler.Schedule(100ms, [this, place](TaskContext context)
        {
            me->GetMotionMaster()->MoveJump(place, 25.0f, 15.0f);
            context.Schedule(2500ms, [this](TaskContext /*context*/) { Start(); });
        });
    }

    void JustDied(Unit* /*killer*/) override
    {
        LoseTarget();
        if (_isOvercharged && !_hasBurst && IsFighting(me))
            Split(2);
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
        if (!_hasStarted || _hasBurst)
            return;

        _time += diff;
        if (_time < 250)
            return;

        _time = 0;
        Player* target = ObjectAccessor::GetPlayer(*me, _target);
        if (!target || !target->IsAlive() || IsOnBelt(target->GetPosition()))
        {
            LoseTarget();
            Fixate(PickOnPlatform(me, SPELL_MINE_FIXATE));
            return;
        }

        HoldAura(me, target, SPELL_MINE_FIXATE, 1500ms);
        if (_age < 2000)
            _age += 250;
        else if (me->IsWithinDist2d(target, 2.5f) && !me->HasUnitState(UNIT_STATE_CONTROLLED))
            Burst(target);
    }

private:
    void Start()
    {
        if (_hasStarted || !me->IsAlive())
            return;

        _hasStarted = true;
        me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_PACIFIED);
        DoCastSelf(SPELL_BREAK_IN_PERIOD, true);
        DoZoneInCombat(me);
        Fixate(PickOnPlatform(me, SPELL_MINE_FIXATE));
        // After a minute nothing stops it any more.
        scheduler.Schedule(1min, [this](TaskContext /*context*/)
        {
            RemoveAuraFor(me, SPELL_BREAK_IN_PERIOD);
            DoCastSelf(SPELL_READY_TO_GO, true);
            MakeSteadfast(me);
            for (Mechanics mechanic : { MECHANIC_STUN, MECHANIC_SNARE, MECHANIC_ROOT })
                me->ApplySpellImmune(0, IMMUNITY_MECHANIC, mechanic, true);
        });
    }

    void LoseTarget()
    {
        if (Player* player = ObjectAccessor::GetPlayer(*me, _target))
            RemoveAuraFor(player, SPELL_MINE_FIXATE, me->GetGUID());
        _target.Clear();
        _age = 0;
    }

    void Fixate(Player* target)
    {
        if (!target)
            return;

        _target = target->GetGUID();
        DCPandaria::SayIfText(me, TEXT_MINE_FIXATE, target);
        // Nobody runs from it with a bot: it creeps, and the others have the time to shoot it.
        me->SetSpeed(MOVE_RUN, IsBot(target) ? 0.25f : me->GetCreatureTemplate()->speed_run, true);
        me->Attack(target, false);
        me->GetMotionMaster()->MoveChase(target, 0.5f);
    }

    void Burst(Player* target)
    {
        _hasBurst = true;
        me->GetMotionMaster()->Clear();
        me->StopMoving();
        DCPandaria::SayIfText(me, TEXT_MINE_DETONATE, target);
        DoCastSelf(SPELL_DETONATE, true);
        LoseTarget();
        if (_isOvercharged)
            Split(Is25ManRaid() ? 3 : 2);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
        me->DespawnOrUnsummon(1s);
    }

    void Split(uint8 count)
    {
        for (uint8 i = 0; i < count; ++i)
            me->SummonCreature(NPC_SIEGECRAFTER_CRAWLER_MINE, PointFrom(me->GetPosition(), 6.0f,
                frand(0.0f, 2.0f * float(M_PI))), TEMPSUMMON_CORPSE_TIMED_DESPAWN, 3 * IN_MILLISECONDS);
    }

    bool _isOvercharged = false;
    bool _hasStarted = false;
    bool _hasBurst = false;
    uint32 _time = 0;
    uint32 _age = 0;
    ObjectGuid _target;
};

// 143385 - Electrostatic Charge, 143641 and 146152 - impact of a missile, 144210 - Death from Above, 145444 - Overload:
// bots, which neither change the tank in time nor step out, lose a part of their health
class spell_soo_blackfuse_blow : public SpellScript
{
    PrepareSpellScript(spell_soo_blackfuse_blow);

    void Spare()
    {
        Unit* target = GetHitUnit();
        if (!target)
            return;

        int32 percent = 35;
        if (GetSpellInfo()->Id == SpellFor(GetCaster(), SPELL_ELECTROSTATIC_CHARGE))
            percent = 60;
        else if (GetSpellInfo()->Id == SpellFor(GetCaster(), SPELL_SHOCKWAVE_IMPACT)
            || GetSpellInfo()->Id == SpellFor(GetCaster(), SPELL_SHOCKWAVE_IMPACT_HC))
            percent = 15;
        SetHitDamage(SpareBot(target, GetHitDamage(), percent));
    }

    void Register() override
    {
        OnHit += SpellHitFn(spell_soo_blackfuse_blow::Spare);
    }
};

// 144658, 144660 to 144664 - Shockwave Missile: a ring, not the whole circle, and only on the platform
class spell_soo_blackfuse_shockwave : public SpellScript
{
    PrepareSpellScript(spell_soo_blackfuse_shockwave);

    float GetInnerRadius()
    {
        static std::pair<uint32, float> const rings[] =
        {
            { SPELL_SHOCKWAVE_1, 10.0f }, { SPELL_SHOCKWAVE_2, 25.0f }, { SPELL_SHOCKWAVE_3, 45.0f },
            { SPELL_SHOCKWAVE_4, 65.0f }, { SPELL_SHOCKWAVE_5, 85.0f }
        };
        for (auto const& [spellId, radius] : rings)
            if (GetSpellInfo()->Id == SpellFor(GetCaster(), spellId))
                return radius;

        return 0.0f;
    }

    void KeepRing(std::list<WorldObject*>& targets)
    {
        float const radius = GetInnerRadius();
        Unit* caster = GetCaster();
        targets.remove_if([caster, radius](WorldObject* target)
        {
            return caster->GetExactDist2d(target) < radius || !IsOnPlatform(target->GetPosition())
                || (!target->IsPlayer() && target->GetEntry() != NPC_AUTOMATED_SHREDDER);
        });
    }

    void KeepPlayers(std::list<WorldObject*>& targets)
    {
        KeepRing(targets);
        targets.remove_if([](WorldObject* target) { return !target->IsPlayer(); });
    }

    void Spare()
    {
        if (Unit* target = GetHitUnit())
            SetHitDamage(SpareBot(target, GetHitDamage(), 15));
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_soo_blackfuse_shockwave::KeepPlayers, EFFECT_1,
            TARGET_UNIT_DEST_AREA_ENEMY);
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_soo_blackfuse_shockwave::KeepRing, EFFECT_2,
            TARGET_UNIT_DEST_AREA_ENTRY);
        OnHit += SpellHitFn(spell_soo_blackfuse_shockwave::Spare);
    }
};

// 143002 - Detonate!: the mine wounds everybody
class spell_soo_blackfuse_detonate : public SpellScript
{
    PrepareSpellScript(spell_soo_blackfuse_detonate);

    void KeepPlayers(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject* target) { return !target->IsPlayer(); });
    }

    void Spare()
    {
        if (Unit* target = GetHitUnit())
            SetHitDamage(SpareBot(target, GetHitDamage(), 8));
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_soo_blackfuse_detonate::KeepPlayers, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENEMY);
        OnHit += SpellHitFn(spell_soo_blackfuse_detonate::Spare);
    }
};

void AddSC_boss_soo_siegecrafter_blackfuse_dc()
{
    RegisterSoOCreatureAI(boss_soo_siegecrafter_blackfuse);
    RegisterSoOCreatureAI(npc_soo_blackfuse_helper);
    RegisterSoOCreatureAI(npc_soo_blackfuse_shredder);
    RegisterSoOCreatureAI(npc_soo_blackfuse_saw);
    RegisterSoOCreatureAI(npc_soo_blackfuse_unfinished);
    RegisterSoOCreatureAI(npc_soo_blackfuse_weapon);
    RegisterSoOCreatureAI(npc_soo_blackfuse_laser);
    RegisterSoOCreatureAI(npc_soo_blackfuse_missile);
    RegisterSoOCreatureAI(npc_soo_blackfuse_mine);
    RegisterSpellScript(spell_soo_blackfuse_blow);
    RegisterSpellScript(spell_soo_blackfuse_shockwave);
    RegisterSpellScript(spell_soo_blackfuse_detonate);
}
