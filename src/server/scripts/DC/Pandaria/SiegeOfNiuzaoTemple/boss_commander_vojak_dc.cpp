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
 * Siege of Niuzao Temple (map 1011): Yang Ironclaw's defence of the platform and Commander Vo'jak.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/SiegeOfNiuzaoTemple/boss_commander_vojak.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   npc_yang_ironclaw                  creature 61620: starts and runs the event, blows the temple gate open
 *   npc_sikthik_warden                 creature 62795: holds Yang until it is killed
 *   npc_sikthik_swarmer                creature 63106
 *   npc_sikthik_demolisher             creature 61670
 *   npc_sikthik_warrior                creature 61701
 *   npc_sikthik_amberwing              creature 61699
 *   boss_commander_vojak               creature 61634
 *   npc_chu_helper                     creatures 61812 (Li Chu), 62794 (Lo Chu)
 *   npc_mantid_tar_keg                 creature 61817
 *   npc_sap_puddle_vojak               creature 61579
 *   spell_amberwing_bombard            120200
 *   spell_vojak_unstable_blast         121981, 121982
 *
 * The event: waves at 20, 60, 100 and 140 seconds, Vo'jak at 180. Li and Lo Chu bring tar kegs to twelve marks; a
 * player picks one up and throws it (override bar 1011). The puddle slows and hurts the mantid and takes Vo'jak's
 * growing haste away.
 *
 * DC deltas vs LoA:
 *   * Yang Ironclaw answers when the Warden beside him is dead; LoA offered the event at once. The Warden only swings
 *     at the air beside him, so nobody kills Yang and no fight goes on for ever.
 *   * The army is summoned once per try. A wipe is noticed by the distance of the living players to the platform (LoA
 *     read a WMO area id) or by Vo'jak giving up.
 *   * The mantid follow the ramp on one line each and go on after a stun; LoA rolled every point at random and timed
 *     their arrival.
 *   * The kegs are carried by script: one free mark on the helper's side, one keg from the pool. LoA found both with
 *     area spells (122347, 122346, 120405) that have no targets here.
 *   * The puddles (AreaTrigger 325, 349, 359 in 5.4.8) are creatures that look around themselves.
 *   * A group of playerbots alone starts the event after a short while, and Yang throws the tar for it.
 *   * Not ported: the achievement "Where's My Air Support?", the challenge mode and its gong.
 */

#include "MotionMaster.h"
#include "Random.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "Vehicle.h"
#include "../pandaria_script_helpers.h"
#include "siege_of_niuzao_temple_dc.h"
#include <algorithm>
#include <array>
#include <iterator>
#include <limits>
#include <list>
#include <vector>

namespace SiegeOfNiuzaoTemple::Vojak
{
enum YangTexts
{
    SAY_INTRO_1                     = 0,
    SAY_INTRO_2                     = 1,
    SAY_INTRO_3                     = 2,
    SAY_INTRO_4                     = 3,
    SAY_START_1                     = 4,
    SAY_START_2                     = 5,
    SAY_START_3                     = 6,
    SAY_START_4                     = 7,
    SAY_START_5                     = 8,
    SAY_WAVE_SWARMERS               = 10,
    SAY_WAVE_DEMOLISHERS            = 12,
    SAY_WAVE_WARRIOR                = 14,
    SAY_AMBERWING                   = 17,
    SAY_OUTRO_1                     = 18,
    SAY_OUTRO_2                     = 19,
    SAY_GATE_1                      = 20,
    SAY_GATE_2                      = 21,
    SAY_GATE_3                      = 22,
    SAY_GATE_4                      = 23
};

enum VojakTexts
{
    SAY_VOJAK_AGGRO                 = 0,
    SAY_VOJAK_WAVE_ONE              = 1,        // to 4: SAY_VOJAK_WAVE_FOUR
    SAY_VOJAK_NO_AIR_SUPPORT        = 5,
    SAY_VOJAK_ENGAGE_1              = 6,
    SAY_VOJAK_ENGAGE_2              = 7,
    SAY_VOJAK_AMBERWING             = 8,
    SAY_VOJAK_DEATH                 = 9,
    SAY_VOJAK_SLAY                  = 10
};

enum Spells
{
    // Kegs and tar
    SPELL_CARRYING_CAUSTIC_TAR      = 123032,
    SPELL_KEG_ACTIVE                = 123215,
    SPELL_KEG_INACTIVE              = 123218,
    SPELL_TAR_PUDDLE                = 122522,
    SPELL_TAR_SLOW                  = 120270,
    SPELL_TAR_BURN                  = 120269,

    // Yang Ironclaw
    SPELL_MAKESHIFT_CHARGE          = 127408,
    SPELL_DOOR_BREACH               = 127417,

    // Commander Vo'jak
    SPELL_FRANTIC_FIGHTER           = 120757,
    SPELL_DASHING_STRIKE            = 120789,
    SPELL_DASHING_STRIKE_AURA       = 120794,
    SPELL_DASHING_STRIKE_IMPACT     = 120800,
    SPELL_THOUSAND_BLADES           = 120759,

    // Sik'thik Amberwing
    SPELL_GREEN_WINGS               = 126316,
    SPELL_BOMBARD                   = 120199
};

enum Actions
{
    ACTION_WARDEN_DEAD              = 1,        // Warden -> Yang
    ACTION_VOJAK_GAVE_UP,                       // Vo'jak -> Yang
    ACTION_MARCH,                               // Yang -> army and Vo'jak
    ACTION_BOMBARD,                             // Yang -> Amberwing
    ACTION_CARRY_KEGS,                          // Yang -> Li and Lo Chu
    ACTION_STOP_CARRYING,
    ACTION_WALK_AWAY,
    ACTION_RESET_KEG,                           // Yang -> kegs
    ACTION_REMOVE_KEG
};

enum Data
{
    DATA_MARCH_DELAY                = 1,        // Yang -> army
    DATA_KEG_TARGET                 = 2         // Li and Lo Chu -> keg
};

enum Points
{
    POINT_PLATFORM_EDGE             = 1,
    POINT_CHARGE,
    POINT_GATE,
    POINT_KEG_POOL,
    POINT_KEG_TARGET,
    POINT_KEG_LANDED
};

uint32 const WaveCount = 4;

struct WaveSpawn
{
    uint32 wave;
    uint32 entry;
    uint32 delay;                               // after the call of the wave
    Position pos;
};

// Left column first, the right one three seconds later; one second between two mantid.
WaveSpawn const Army[] =
{
    { 0, NPC_SIKTHIK_SWARMER,    1000, { 1492.31f, 5381.32f, 139.523f, 5.21757f } },
    { 0, NPC_SIKTHIK_SWARMER,    2000, { 1497.94f, 5382.99f, 139.517f, 5.08107f } },
    { 0, NPC_SIKTHIK_SWARMER,    3000, { 1503.62f, 5384.27f, 138.987f, 4.98993f } },
    { 0, NPC_SIKTHIK_SWARMER,    4000, { 1518.57f, 5386.58f, 138.899f, 4.9688f  } },
    { 0, NPC_SIKTHIK_SWARMER,    5000, { 1524.63f, 5385.99f, 139.761f, 4.63027f } },
    { 0, NPC_SIKTHIK_SWARMER,    6000, { 1529.82f, 5384.92f, 139.999f, 4.53913f } },

    { 1, NPC_SIKTHIK_DEMOLISHER, 1000, { 1485.81f, 5387.15f, 139.537f, 5.13307f } },
    { 1, NPC_SIKTHIK_DEMOLISHER, 2000, { 1490.2f,  5388.31f, 139.501f, 5.07617f } },
    { 1, NPC_SIKTHIK_DEMOLISHER, 3000, { 1494.62f, 5389.79f, 139.373f, 5.21757f } },
    { 1, NPC_SIKTHIK_DEMOLISHER, 4000, { 1499.56f, 5390.67f, 139.093f, 5.08107f } },
    { 1, NPC_SIKTHIK_DEMOLISHER, 5000, { 1504.1f,  5391.9f,  138.702f, 4.98993f } },
    { 1, NPC_SIKTHIK_DEMOLISHER, 4000, { 1517.42f, 5394.66f, 139.189f, 4.50366f } },
    { 1, NPC_SIKTHIK_DEMOLISHER, 5000, { 1522.11f, 5394.43f, 139.199f, 4.59403f } },
    { 1, NPC_SIKTHIK_DEMOLISHER, 6000, { 1526.45f, 5393.73f, 139.188f, 4.70598f } },
    { 1, NPC_SIKTHIK_DEMOLISHER, 7000, { 1531.14f, 5393.0f,  139.114f, 4.56948f } },
    { 1, NPC_SIKTHIK_DEMOLISHER, 8000, { 1534.96f, 5390.47f, 139.256f, 4.47834f } },

    { 2, NPC_SIKTHIK_SWARMER,    1000, { 1490.23f, 5395.73f, 140.125f, 5.1752f  } },
    { 2, NPC_SIKTHIK_SWARMER,    2000, { 1496.01f, 5397.63f, 140.189f, 5.0387f  } },
    { 2, NPC_SIKTHIK_SWARMER,    3000, { 1501.61f, 5398.63f, 139.612f, 4.94756f } },
    { 2, NPC_SIKTHIK_SWARMER,    4000, { 1519.44f, 5400.56f, 139.6f,   4.66401f } },
    { 2, NPC_SIKTHIK_SWARMER,    5000, { 1534.09f, 5398.92f, 139.13f,  4.43637f } },
    { 2, NPC_SIKTHIK_SWARMER,    6000, { 1526.4f,  5400.53f, 139.564f, 4.52751f } },
    { 2, NPC_SIKTHIK_WARRIOR,    1000, { 1523.97f, 5414.13f, 141.615f, 4.91132f } },

    { 3, NPC_SIKTHIK_DEMOLISHER, 1000, { 1486.66f, 5399.95f, 142.134f, 5.1069f  } },
    { 3, NPC_SIKTHIK_DEMOLISHER, 2000, { 1490.58f, 5401.87f, 142.353f, 5.0562f  } },
    { 3, NPC_SIKTHIK_DEMOLISHER, 3000, { 1495.18f, 5403.71f, 142.512f, 5.1752f  } },
    { 3, NPC_SIKTHIK_DEMOLISHER, 4000, { 1499.73f, 5404.56f, 141.805f, 5.0387f  } },
    { 3, NPC_SIKTHIK_DEMOLISHER, 5000, { 1504.15f, 5404.81f, 140.792f, 4.94756f } },
    { 3, NPC_SIKTHIK_DEMOLISHER, 4000, { 1517.7f,  5406.8f,  140.215f, 4.67264f } },
    { 3, NPC_SIKTHIK_DEMOLISHER, 5000, { 1522.76f, 5407.42f, 140.269f, 4.71994f } },
    { 3, NPC_SIKTHIK_DEMOLISHER, 6000, { 1527.97f, 5406.99f, 140.135f, 4.66401f } },
    { 3, NPC_SIKTHIK_DEMOLISHER, 7000, { 1533.31f, 5406.38f, 139.854f, 4.52751f } },
    { 3, NPC_SIKTHIK_DEMOLISHER, 8000, { 1538.09f, 5404.21f, 139.43f,  4.43637f } },
    { 3, NPC_SIKTHIK_WARRIOR,    1000, { 1498.52f, 5411.15f, 144.389f, 4.91132f } }
};

Position const VojakSpawnPos = { 1509.67f, 5424.98f, 145.687f, 5.07204f };
Position const PlatformCenter = { 1520.0f, 5310.0f, 184.73f, 0.0f };
Position const PlatformEdge = { 1523.6736f, 5313.7813f, 185.22675f, 1.64f };
Position const GatePos = { 1615.413f, 5407.448f, 138.68094f, 0.0f };
float const PlatformRange = 120.0f;             // Jin'bak's room begins 147 yards from the middle of the platform

// From the courtyard up the ramp to the platform
std::vector<Position> const RampPath =
{
    { 1511.885f, 5378.232f, 138.9597f  },
    { 1512.162f, 5372.485f, 139.08124f },
    { 1512.879f, 5359.946f, 146.22418f },
    { 1524.942f, 5348.655f, 146.23088f },
    { 1549.231f, 5350.165f, 160.99088f },
    { 1567.434f, 5341.903f, 161.21361f },
    { 1555.366f, 5329.321f, 161.66699f },
    { 1507.551f, 5326.483f, 161.211f   },
    { 1480.644f, 5324.358f, 176.12379f },
    { 1470.566f, 5301.831f, 176.12379f },
    { 1471.052f, 5292.643f, 179.70631f },
    { 1483.235f, 5286.341f, 179.77177f },
    { 1493.571f, 5287.627f, 184.71986f }
};

std::vector<Position> const YangGatePath =
{
    { 1494.23f, 5287.28f, 184.718f }, { 1483.31f, 5286.88f, 179.771f }, { 1476.42f, 5292.71f, 179.706f },
    { 1474.88f, 5301.14f, 176.123f }, { 1479.86f, 5321.44f, 176.123f }, { 1506.89f, 5326.1f,  161.209f },
    { 1556.49f, 5335.32f, 161.656f }, { 1561.72f, 5345.77f, 161.21f  }, { 1549.24f, 5350.51f, 161.009f },
    { 1524.46f, 5348.87f, 146.23f  }, { 1512.02f, 5359.53f, 146.237f }, { 1511.78f, 5372.53f, 139.081f },
    { 1518.06f, 5398.04f, 139.317f }, { 1543.72f, 5404.46f, 139.159f }, { 1565.09f, 5410.88f, 137.895f },
    { 1583.2f,  5415.66f, 138.417f }, { 1602.04f, 5416.52f, 138.472f }, { 1612.17f, 5415.12f, 138.691f }
};

std::vector<Position> const LoChuPath =
{
    { 1494.23f, 5287.28f, 184.718f }, { 1483.31f, 5286.88f, 179.771f }, { 1476.42f, 5292.71f, 179.706f },
    { 1474.88f, 5301.14f, 176.123f }, { 1479.86f, 5321.44f, 176.123f }, { 1550.88f, 5329.24f, 161.349f },
    { 1557.13f, 5332.74f, 161.849f }, { 1562.88f, 5337.99f, 161.349f }, { 1561.38f, 5346.24f, 161.349f },
    { 1557.13f, 5350.49f, 161.349f }, { 1549.88f, 5351.74f, 161.349f }, { 1537.63f, 5350.99f, 154.099f },
    { 1525.13f, 5349.99f, 146.599f }, { 1520.63f, 5349.74f, 146.599f }, { 1516.63f, 5351.74f, 146.599f },
    { 1513.38f, 5354.99f, 146.599f }, { 1513.13f, 5359.24f, 146.599f }, { 1511.88f, 5371.99f, 139.849f },
    { 1512.13f, 5381.74f, 139.349f }, { 1520.88f, 5386.74f, 139.099f }, { 1534.38f, 5388.99f, 139.849f },
    { 1549.38f, 5389.49f, 139.349f }, { 1568.38f, 5390.99f, 140.099f }, { 1585.38f, 5388.74f, 139.849f },
    { 1589.13f, 5387.99f, 139.849f }, { 1591.88f, 5385.49f, 140.099f }
};

std::vector<Position> const LiChuPath =
{
    { 1494.23f, 5287.28f, 184.718f }, { 1483.31f, 5286.88f, 179.771f }, { 1476.42f, 5292.71f, 179.706f },
    { 1474.88f, 5301.14f, 176.123f }, { 1479.86f, 5321.44f, 176.123f }, { 1521.96f, 5324.58f, 161.355f },
    { 1540.71f, 5326.33f, 161.355f }, { 1550.96f, 5328.08f, 161.355f }, { 1556.96f, 5330.08f, 161.855f },
    { 1561.46f, 5333.58f, 161.355f }, { 1564.71f, 5337.58f, 161.355f }, { 1565.21f, 5342.58f, 161.355f },
    { 1562.71f, 5347.58f, 161.355f }, { 1558.96f, 5350.83f, 161.355f }, { 1554.71f, 5352.83f, 161.355f },
    { 1550.21f, 5353.58f, 161.355f }, { 1537.71f, 5352.83f, 154.105f }, { 1525.21f, 5351.58f, 146.605f },
    { 1520.21f, 5351.33f, 146.605f }, { 1516.96f, 5354.58f, 146.605f }, { 1515.46f, 5358.83f, 146.605f },
    { 1514.46f, 5365.83f, 143.605f }, { 1514.46f, 5371.83f, 139.855f }, { 1517.71f, 5380.83f, 139.355f },
    { 1523.21f, 5384.08f, 139.855f }, { 1535.71f, 5385.33f, 140.105f }, { 1548.71f, 5385.83f, 139.605f },
    { 1564.46f, 5386.08f, 140.355f }, { 1574.96f, 5384.83f, 140.605f }, { 1582.21f, 5381.83f, 140.105f }
};

std::vector<Position> const ChargePositions =
{
    { 1621.851f, 5411.984f, 138.73839f, 6.125f },
    { 1621.851f, 5408.082f, 138.74924f, 6.126f },
    { 1621.229f, 5404.804f, 138.73306f, 6.176f },
    { 1620.734f, 5400.718f, 138.73073f, 6.141f },
    { 1620.033f, 5397.146f, 139.07486f, 6.09f  }
};

Position const AmberwingSpawnPos = { 1639.88f, 5402.8f, 171.47f, 3.08f };
std::vector<Position> const AmberwingPath =
{
    { 1518.5f,  5418.21f, 195.18f, 3.26f },
    { 1528.25f, 5317.22f, 189.86f, 4.82f },     // over the platform: here it stays and throws its bombs
    { 1615.87f, 5261.91f, 218.84f, 5.8f  }
};

// The mantid of the army and Vo'jak himself
inline bool IsMantidAttacker(uint32 entry)
{
    return entry == NPC_SIKTHIK_SWARMER || entry == NPC_SIKTHIK_DEMOLISHER || entry == NPC_SIKTHIK_WARRIOR;
}

// 61620 - Yang Ironclaw runs the whole event.
class npc_yang_ironclaw : public CreatureScript
{
    enum Events
    {
        EVENT_STATUS                = 1,        // before the event: Warden dead, bots waiting
        EVENT_SPAWN_ARMY,
        EVENT_WALK_TO_EDGE,
        EVENT_CALL_WAVE,
        EVENT_CALL_VOJAK,
        EVENT_WIPE_CHECK,
        EVENT_TAR_FOR_BOTS,
        EVENT_RESET,

        EVENT_WALK_TO_GATE,
        EVENT_CHECK_WALK,
        EVENT_PLACE_CHARGE,
        EVENT_LIGHT_FUSE,
        EVENT_BREACH
    };

    enum Misc
    {
        ACTION_START_DEFENCE        = GOSSIP_ACTION_INFO_DEF + 1
    };

public:
    npc_yang_ironclaw() : CreatureScript("npc_yang_ironclaw") { }

    struct npc_yang_ironclawAI : public ScriptedAI
    {
        npc_yang_ironclawAI(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()),
            _summons(creature) { }

        void Reset() override
        {
            me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
            me->SetReactState(REACT_PASSIVE);
            me->RemoveNpcFlag(UNIT_NPC_FLAG_GOSSIP);

            events.Reset();
            if (_instance->IsBossDone(DATA_VOJAK))
                me->DespawnOrUnsummon(500ms, 24h);
            else
            {
                // The first change away from "to be decided" reaches no door and no minion
                if (_instance->GetBossState(DATA_VOJAK) == TO_BE_DECIDED)
                    _instance->SetBossState(DATA_VOJAK, NOT_STARTED);

                events.ScheduleEvent(EVENT_STATUS, 2s);
                events.ScheduleEvent(EVENT_SPAWN_ARMY, 1s);
            }
        }

        bool CanStart() const
        {
            return !_running && _armyReady && !_instance->IsBossDone(DATA_VOJAK) && !GetLivingWarden();
        }

        void StartEvent()
        {
            if (!CanStart())
                return;

            _running = true;
            _wave = 0;
            me->RemoveNpcFlag(UNIT_NPC_FLAG_GOSSIP);
            events.CancelEvent(EVENT_STATUS);
            _instance->SetBossState(DATA_VOJAK, IN_PROGRESS);

            DCPandaria::SayIfText(me, SAY_START_1);
            DCPandaria::SayIfText(me, SAY_START_2, nullptr, 3s);
            DCPandaria::SayIfText(_instance->GetCreature(DATA_VOJAK), SAY_VOJAK_AGGRO, nullptr, 9s);

            DCPandariaNZT::SendAction(_instance->GetCreature(DATA_LI_CHU), ACTION_CARRY_KEGS);
            DCPandariaNZT::SendAction(_instance->GetCreature(DATA_LO_CHU), ACTION_CARRY_KEGS);

            events.ScheduleEvent(EVENT_WALK_TO_EDGE, 5s);
            events.ScheduleEvent(EVENT_CALL_WAVE, 20s);
            events.ScheduleEvent(EVENT_CALL_VOJAK, 180s);
            events.ScheduleEvent(EVENT_WIPE_CHECK, 5s);
        }

        void DoAction(int32 action) override
        {
            if (action == ACTION_WARDEN_DEAD)
            {
                DCPandaria::SayIfText(me, SAY_INTRO_1, nullptr, 1s);
                DCPandaria::SayIfText(me, SAY_INTRO_2, nullptr, 6s);
                DCPandaria::SayIfText(me, SAY_INTRO_3, nullptr, 10s);
                DCPandaria::SayIfText(me, SAY_INTRO_4, nullptr, 15s);
            }
            else if (action == ACTION_VOJAK_GAVE_UP && _running)
                events.ScheduleEvent(EVENT_RESET, 100ms);
        }

        void JustSummoned(Creature* summon) override
        {
            _summons.Summon(summon);
        }

        void SummonedCreatureDespawn(Creature* summon) override
        {
            _summons.Despawn(summon);
        }

        void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
        {
            if (summon->GetEntry() != NPC_VOJAK)
                return;

            // His body stays for the loot.
            _summons.Despawn(summon);
            FinishEvent();
        }

        void MovementInform(uint32 type, uint32 id) override
        {
            if (type != POINT_MOTION_TYPE)
                return;

            switch (id)
            {
                case POINT_PLATFORM_EDGE:
                    DCPandaria::SayIfText(me, SAY_START_3);
                    DCPandaria::SayIfText(me, SAY_START_4, nullptr, 3s);
                    DCPandaria::SayIfText(me, SAY_START_5, nullptr, 7s);
                    break;
                case POINT_CHARGE:
                    DoCastSelf(SPELL_MAKESHIFT_CHARGE, true);
                    ++_charges;
                    if (_charges < ChargePositions.size())
                        events.ScheduleEvent(EVENT_PLACE_CHARGE, 1s);
                    else
                        events.ScheduleEvent(EVENT_LIGHT_FUSE, 1s);
                    break;
                default:
                    break;
            }
        }

        void UpdateAI(uint32 diff) override
        {
            events.Update(diff);

            while (uint32 const eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_STATUS:
                        CheckStatus();
                        if (!_running)
                            events.ScheduleEvent(EVENT_STATUS, 2s);
                        break;
                    case EVENT_SPAWN_ARMY:
                        SpawnArmy();
                        break;
                    case EVENT_WALK_TO_EDGE:
                        me->GetMotionMaster()->MovePoint(POINT_PLATFORM_EDGE, PlatformEdge);
                        break;
                    case EVENT_CALL_WAVE:
                        CallWave();
                        if (_wave < WaveCount)
                            events.Repeat(40s);
                        break;
                    case EVENT_CALL_VOJAK:
                        DCPandariaNZT::SendAction(_instance->GetCreature(DATA_VOJAK), ACTION_MARCH);
                        events.ScheduleEvent(EVENT_TAR_FOR_BOTS, 45s);
                        break;
                    case EVENT_WIPE_CHECK:
                        if (DCPandariaNZT::IsWipe(me->GetMap(), PlatformCenter, PlatformRange))
                        {
                            ResetEvent();
                            return;
                        }
                        events.Repeat(5s);
                        break;
                    case EVENT_TAR_FOR_BOTS:
                        ThrowTarForBots();
                        events.Repeat(25s);
                        break;
                    case EVENT_RESET:
                        ResetEvent();
                        return;
                    case EVENT_WALK_TO_GATE:
                        DCPandariaNZT::SendAction(_instance->GetCreature(DATA_LI_CHU), ACTION_WALK_AWAY);
                        DCPandariaNZT::SendAction(_instance->GetCreature(DATA_LO_CHU), ACTION_WALK_AWAY);
                        me->setActive(true);
                        DCPandariaNZT::FollowPoints(me, YangGatePath, FORCED_MOVEMENT_RUN);
                        events.ScheduleEvent(EVENT_CHECK_WALK, 2s);
                        break;
                    case EVENT_CHECK_WALK:
                        if (DCPandariaNZT::IsFollowingPoints(me))
                            events.Repeat(500ms);
                        else
                        {
                            DCPandaria::SayIfText(me, SAY_GATE_1);
                            events.ScheduleEvent(EVENT_PLACE_CHARGE, 5s);
                        }
                        break;
                    case EVENT_PLACE_CHARGE:
                        me->GetMotionMaster()->MovePoint(POINT_CHARGE, ChargePositions[_charges]);
                        break;
                    case EVENT_LIGHT_FUSE:
                        DCPandaria::SayIfText(me, SAY_GATE_2);
                        DCPandaria::SayIfText(me, SAY_GATE_3, nullptr, 5s);
                        me->GetMotionMaster()->MovePoint(POINT_GATE, GatePos);
                        events.ScheduleEvent(EVENT_BREACH, 7500ms);
                        break;
                    case EVENT_BREACH:
                        BreachGate();
                        break;
                    default:
                        break;
                }
            }
        }

    private:
        Creature* GetLivingWarden() const
        {
            return me->FindNearestCreature(NPC_SIKTHIK_WARDEN, 150.0f);
        }

        void CheckStatus()
        {
            bool const ready = CanStart();
            if (ready != me->HasNpcFlag(UNIT_NPC_FLAG_GOSSIP))
            {
                if (ready)
                    me->SetNpcFlag(UNIT_NPC_FLAG_GOSSIP);
                else
                    me->RemoveNpcFlag(UNIT_NPC_FLAG_GOSSIP);
            }

            // Playerbots do not talk to him: with nobody else on the map he starts when they have waited a little.
            Player* player = ready ? me->SelectNearestPlayer(20.0f) : nullptr;
            if (player && !player->IsInCombat() && !DCPandariaNZT::HasHuman(me->GetMap(), false))
            {
                if (++_botPatience >= 10)
                    StartEvent();
            }
            else
                _botPatience = 0;
        }

        void SpawnArmy()
        {
            _summons.DespawnAll();
            for (GuidVector& wave : _waves)
                wave.clear();

            for (WaveSpawn const& spawn : Army)
                if (Creature* mantid = me->SummonCreature(spawn.entry, spawn.pos, TEMPSUMMON_CORPSE_TIMED_DESPAWN,
                    10 * IN_MILLISECONDS))
                {
                    mantid->AI()->SetData(DATA_MARCH_DELAY, spawn.delay);
                    _waves[spawn.wave].push_back(mantid->GetGUID());
                }

            me->SummonCreature(NPC_VOJAK, VojakSpawnPos);
            _armyReady = true;
        }

        void CallWave()
        {
            for (ObjectGuid const& guid : _waves[_wave])
                DCPandariaNZT::SendAction(ObjectAccessor::GetCreature(*me, guid), ACTION_MARCH);

            Creature* vojak = _instance->GetCreature(DATA_VOJAK);
            DCPandaria::SayIfText(vojak, uint8(SAY_VOJAK_WAVE_ONE + _wave), nullptr, 500ms);

            Creature* amberwing = ObjectAccessor::GetCreature(*me, _amberwingGUID);
            bool const airSupport = amberwing && amberwing->IsAlive();

            switch (_wave)
            {
                case 0:
                    DCPandaria::SayIfText(me, SAY_WAVE_SWARMERS, nullptr, 6s);
                    if (Creature* summon = me->SummonCreature(NPC_AMBERWING, AmberwingSpawnPos))
                    {
                        _amberwingGUID = summon->GetGUID();
                        SendAmberwing(summon, vojak);
                    }
                    break;
                case 1:
                    DCPandaria::SayIfText(me, SAY_WAVE_DEMOLISHERS, nullptr, 6s);
                    if (airSupport)
                        SendAmberwing(amberwing, vojak);
                    break;
                case 2:
                    DCPandaria::SayIfText(me, SAY_WAVE_WARRIOR, nullptr, 6s);
                    if (airSupport)
                        SendAmberwing(amberwing, vojak);
                    break;
                default:
                    if (airSupport)
                        amberwing->DespawnOrUnsummon();
                    else
                        DCPandaria::SayIfText(vojak, SAY_VOJAK_NO_AIR_SUPPORT, nullptr, 6s);
                    break;
            }

            ++_wave;
        }

        void SendAmberwing(Creature* amberwing, Creature* vojak)
        {
            DCPandariaNZT::SendAction(amberwing, ACTION_BOMBARD);
            DCPandaria::SayIfText(vojak, SAY_VOJAK_AMBERWING, nullptr, 10s);
            DCPandaria::SayIfText(me, SAY_AMBERWING, nullptr, 2s);
        }

        void ThrowTarForBots()
        {
            if (DCPandariaNZT::HasHuman(me->GetMap()))
                return;

            if (Creature* vojak = _instance->GetCreature(DATA_VOJAK))
                if (vojak->IsAlive() && vojak->GetVictim())
                    me->SummonCreature(NPC_VOJAK_SAP_PUDDLE, vojak->GetPosition());
        }

        void ClearPlatform(int32 kegAction)
        {
            _instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_CARRYING_CAUSTIC_TAR);
            DCPandariaNZT::SendAction(_instance->GetCreature(DATA_LI_CHU), ACTION_STOP_CARRYING);
            DCPandariaNZT::SendAction(_instance->GetCreature(DATA_LO_CHU), ACTION_STOP_CARRYING);

            std::list<Creature*> kegs;
            me->GetCreatureListWithEntryInGrid(kegs, NPC_MANTID_TAR_KEG, 150.0f);
            for (Creature* keg : kegs)
                DCPandariaNZT::SendAction(keg, kegAction);
        }

        // Everybody dead or gone: the army comes back and he waits for the next try.
        void ResetEvent()
        {
            events.Reset();
            me->m_Events.KillAllEvents(false);
            _running = false;
            _armyReady = false;
            _wave = 0;
            _botPatience = 0;
            _amberwingGUID.Clear();

            if (!_instance->IsBossDone(DATA_VOJAK))
                _instance->SetBossState(DATA_VOJAK, NOT_STARTED);

            _summons.DespawnAll();
            ClearPlatform(ACTION_RESET_KEG);
            me->GetMotionMaster()->MoveTargetedHome();

            events.ScheduleEvent(EVENT_STATUS, 2s);
            events.ScheduleEvent(EVENT_SPAWN_ARMY, 5s);
        }

        void FinishEvent()
        {
            events.Reset();
            _running = false;
            _armyReady = false;
            _charges = 0;
            _summons.DespawnAll();
            ClearPlatform(ACTION_REMOVE_KEG);

            DCPandaria::SayIfText(me, SAY_OUTRO_1, nullptr, 2s);
            DCPandaria::SayIfText(me, SAY_OUTRO_2, nullptr, 5s);
            events.ScheduleEvent(EVENT_WALK_TO_GATE, 8s);
        }

        void BreachGate()
        {
            std::list<Creature*> charges;
            me->GetCreatureListWithEntryInGrid(charges, NPC_BREACHING_CHARGE, 40.0f);
            for (Creature* charge : charges)
            {
                charge->CastSpell(charge, SPELL_DOOR_BREACH, true);
                charge->DespawnOrUnsummon(300ms);
            }

            _instance->SetData(DATA_BREACH_GATE, 1);
            DCPandaria::SayIfText(me, SAY_GATE_4, nullptr, 4s);
            me->setActive(false);
        }

        InstanceScript* _instance;
        SummonList _summons;
        std::array<GuidVector, WaveCount> _waves;
        ObjectGuid _amberwingGUID;
        std::size_t _charges = 0;
        uint32 _wave = 0;
        uint32 _botPatience = 0;
        bool _running = false;
        bool _armyReady = false;
    };

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        if (npc_yang_ironclawAI* ai = CAST_AI(npc_yang_ironclawAI, creature->AI()))
            if (ai->CanStart())
                AddGossipItemFor(player, GOSSIP_ICON_BATTLE, "We're ready to defend!", GOSSIP_SENDER_MAIN,
                    ACTION_START_DEFENCE);

        SendGossipMenuFor(player, player->GetGossipTextId(creature), creature->GetGUID());
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
    {
        ClearGossipMenuFor(player);
        CloseGossipMenuFor(player);

        if (action == ACTION_START_DEFENCE)
            if (npc_yang_ironclawAI* ai = CAST_AI(npc_yang_ironclawAI, creature->AI()))
                ai->StartEvent();

        return true;
    }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetNZTAI<npc_yang_ironclawAI>(creature);
    }
};

// 62795 - the Warden beside Yang Ironclaw
struct npc_sikthik_warden : public ScriptedAI
{
    npc_sikthik_warden(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()) { }

    void JustDied(Unit* /*killer*/) override
    {
        if (!_instance->IsBossDone(DATA_VOJAK))
            DCPandariaNZT::SendAction(_instance->GetCreature(DATA_YANG_IRONCLAW), ACTION_WARDEN_DEAD);
    }

    void UpdateAI(uint32 diff) override
    {
        if (UpdateVictim())
        {
            DoMeleeAttackIfReady();
            return;
        }

        if (me->IsInCombat() || me->IsInEvadeMode())
            return;

        if (_swingTimer > diff)
        {
            _swingTimer -= diff;
            return;
        }

        // Yang holds his own. This is for the eye only.
        _swingTimer = 2 * IN_MILLISECONDS;
        if (Creature* yang = _instance->GetCreature(DATA_YANG_IRONCLAW))
            if (me->IsWithinDist(yang, 8.0f))
            {
                if (!me->HasInArc(0.5f, yang))
                    DCPandariaNZT::FaceNow(me, yang);
                me->HandleEmoteCommand(EMOTE_ONESHOT_ATTACK1H);
            }
    }

private:
    InstanceScript* _instance;
    uint32 _swingTimer = 2 * IN_MILLISECONDS;
};

// The way up the ramp, for the army and for Vo'jak. Nobody fights back before he has reached the platform.
struct VojakMarcherAI : public ScriptedAI
{
    VojakMarcherAI(Creature* creature) : ScriptedAI(creature) { }

    void AttackStart(Unit* who) override
    {
        if (!_marching)
            ScriptedAI::AttackStart(who);
    }

    void MoveInLineOfSight(Unit* who) override
    {
        if (!_marching)
            ScriptedAI::MoveInLineOfSight(who);
    }

protected:
    void StartMarch()
    {
        _marching = true;
        _marchTimer = 1 * IN_MILLISECONDS;
        _offset = frand(-1.2f, 1.2f);
        me->SetReactState(REACT_PASSIVE);
        me->SetImmuneToAll(false);
        me->setActive(true);
        ContinueMarch();
    }

    // True while the creature is on its way. Calls Arrive() once at the end.
    bool UpdateMarch(uint32 diff)
    {
        if (!_marching)
            return false;

        if (_marchTimer > diff)
        {
            _marchTimer -= diff;
            return true;
        }

        _marchTimer = 500;

        if (me->HasUnitState(UNIT_STATE_NOT_MOVE) || DCPandariaNZT::IsFollowingPoints(me))
            return true;

        // A stun or a fear ends the path: go on from the nearest point.
        if (me->GetExactDist(&RampPath.back()) > 8.0f)
        {
            ContinueMarch();
            return true;
        }

        _marching = false;
        me->SetReactState(REACT_AGGRESSIVE);
        Arrive();
        return true;
    }

    virtual void Arrive() = 0;

private:
    void ContinueMarch()
    {
        std::size_t next = 0;
        float nearest = std::numeric_limits<float>::max();
        for (std::size_t i = 0; i < RampPath.size(); ++i)
        {
            float const distance = me->GetExactDist(&RampPath[i]);
            if (distance < nearest)
            {
                nearest = distance;
                next = i;
            }
        }

        if (nearest < 5.0f && next + 1 < RampPath.size())
            ++next;

        DCPandariaNZT::FollowPoints(me, RampPath, FORCED_MOVEMENT_RUN, next, _offset);
    }

    uint32 _marchTimer = 0;
    float _offset = 0.0f;
    bool _marching = false;
};

// 63106, 61670, 61701 - the army. A demolisher's load (121986) goes off at the first hit.
struct VojakAddAI : public VojakMarcherAI
{
    VojakAddAI(Creature* creature) : VojakMarcherAI(creature) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void SetData(uint32 type, uint32 data) override
    {
        if (type == DATA_MARCH_DELAY)
            _delay = data;
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_MARCH || _called)
            return;

        _called = true;
        _timer = std::max<uint32>(_delay, 1);
    }

    // Lost sight of everybody on the platform: walk up again instead of standing in the courtyard for ever.
    void JustReachedHome() override
    {
        if (_called)
            _timer = 1;
    }

    void UpdateAI(uint32 diff) override
    {
        if (_timer)
        {
            if (_timer > diff)
                _timer -= diff;
            else
            {
                _timer = 0;
                StartMarch();
            }
            return;
        }

        if (!_called || UpdateMarch(diff) || !UpdateVictim())
            return;

        DoMeleeAttackIfReady();
    }

protected:
    void Arrive() override
    {
        DoZoneInCombat(nullptr, 100.0f);
    }

private:
    uint32 _delay = 0;
    uint32 _timer = 0;
    bool _called = false;
};

struct npc_sikthik_swarmer : public VojakAddAI
{
    npc_sikthik_swarmer(Creature* creature) : VojakAddAI(creature) { }
};

struct npc_sikthik_demolisher : public VojakAddAI
{
    npc_sikthik_demolisher(Creature* creature) : VojakAddAI(creature) { }
};

struct npc_sikthik_warrior : public VojakAddAI
{
    npc_sikthik_warrior(Creature* creature) : VojakAddAI(creature) { }
};

// 61634 - Commander Vo'jak
struct boss_commander_vojak : public VojakMarcherAI
{
    enum Events
    {
        EVENT_FRANTIC_FIGHTER       = 1,
        EVENT_DASHING_STRIKE,
        EVENT_THOUSAND_BLADES
    };

    boss_commander_vojak(Creature* creature) : VojakMarcherAI(creature), _instance(creature->GetInstanceScript()) { }

    void Reset() override
    {
        events.Reset();
        _dashing = false;
        if (!_called)
        {
            me->SetReactState(REACT_PASSIVE);
            me->GetMotionMaster()->MoveRandom(5.0f);
        }
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_MARCH || _called)
            return;

        _called = true;
        DCPandaria::SayIfText(me, SAY_VOJAK_ENGAGE_1);
        DCPandaria::SayIfText(me, SAY_VOJAK_ENGAGE_2, nullptr, 6s);
        events.ScheduleEvent(EVENT_FRANTIC_FIGHTER, 3s);
        StartMarch();
    }

    // Yang Ironclaw takes him away and starts over.
    void EnterEvadeMode(EvadeReason why) override
    {
        _instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        DCPandariaNZT::SendAction(_instance->GetCreature(DATA_YANG_IRONCLAW), ACTION_VOJAK_GAVE_UP);
        ScriptedAI::EnterEvadeMode(why);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE || id != EVENT_CHARGE || !_dashing)
            return;

        // The charge effect of 3.3.5a does not trigger the spell for the impact.
        _dashing = false;
        DoCastSelf(SPELL_DASHING_STRIKE_IMPACT, true);
        events.RescheduleEvent(EVENT_THOUSAND_BLADES, 500ms);
    }

    // The tar burns him, but it does not finish him.
    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/) override
    {
        if (attacker == me && damage >= me->GetHealth())
            damage = me->GetHealth() - 1;
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            DCPandaria::SayIfText(me, SAY_VOJAK_SLAY);
    }

    void JustDied(Unit* /*killer*/) override
    {
        events.Reset();
        DCPandaria::SayIfText(me, SAY_VOJAK_DEATH);
        _instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        _instance->SetBossState(DATA_VOJAK, DONE);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!_called)
            return;

        bool const marching = UpdateMarch(diff);
        if (!marching && !UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 const eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_FRANTIC_FIGHTER:
                    DoCastSelf(SPELL_FRANTIC_FIGHTER, true);
                    break;
                case EVENT_DASHING_STRIKE:
                {
                    // Somebody in the back row, if there is one.
                    Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 60.0f, true, false);
                    if (!target)
                        target = me->GetVictim();
                    if (target)
                    {
                        _dashing = true;
                        DoCast(target, SPELL_DASHING_STRIKE);
                        events.RescheduleEvent(EVENT_THOUSAND_BLADES, 3s);
                    }
                    events.Repeat(13500ms);
                    break;
                }
                case EVENT_THOUSAND_BLADES:
                    _dashing = false;
                    me->RemoveAurasDueToSpell(SPELL_DASHING_STRIKE_AURA);
                    DoCastSelf(SPELL_THOUSAND_BLADES);
                    break;
                default:
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        if (!marching)
            DoMeleeAttackIfReady();
    }

protected:
    void Arrive() override
    {
        DoZoneInCombat(nullptr, 100.0f);
        _instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        events.ScheduleEvent(EVENT_DASHING_STRIKE, 5s);
    }

private:
    InstanceScript* _instance;
    bool _called = false;
    bool _dashing = false;
};

// 61812 Li Chu (left pool), 62794 Lo Chu (right pool)
struct npc_chu_helper : public ScriptedAI
{
    enum Events
    {
        EVENT_RUN_TO_POOL           = 1,
        EVENT_PICK_UP_KEG,
        EVENT_CARRY_KEG,
        EVENT_WALK_AWAY
    };

    npc_chu_helper(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_CARRY_KEGS:
                events.Reset();
                events.ScheduleEvent(EVENT_RUN_TO_POOL, IsLoChu() ? 1s : 2s);
                break;
            case ACTION_STOP_CARRYING:
                // The kegs, this one too, get their own order from Yang Ironclaw.
                events.Reset();
                _kegGUID.Clear();
                _targetGUID.Clear();
                me->GetMotionMaster()->MoveTargetedHome();
                break;
            case ACTION_WALK_AWAY:
                events.Reset();
                events.ScheduleEvent(EVENT_WALK_AWAY, IsLoChu() ? 100ms : 1500ms);
                break;
            default:
                break;
        }
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE)
            return;

        if (id == POINT_KEG_POOL)
            events.RescheduleEvent(EVENT_PICK_UP_KEG, 1s);
        else if (id == POINT_KEG_TARGET)
        {
            if (Creature* keg = ObjectAccessor::GetCreature(*me, _kegGUID))
                if (keg->IsAlive() && keg->IsAIEnabled)
                    keg->AI()->SetGUID(_targetGUID, DATA_KEG_TARGET);

            _kegGUID.Clear();
            _targetGUID.Clear();
            events.RescheduleEvent(EVENT_RUN_TO_POOL, 1s);
        }
    }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);

        while (uint32 const eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_RUN_TO_POOL:
                    me->GetMotionMaster()->MovePoint(POINT_KEG_POOL, GetPool(), FORCED_MOVEMENT_RUN);
                    break;
                case EVENT_PICK_UP_KEG:
                    if (PickUpKeg())
                        events.ScheduleEvent(EVENT_CARRY_KEG, 1s);
                    else
                        events.Repeat(3s);
                    break;
                case EVENT_CARRY_KEG:
                    CarryKeg();
                    break;
                case EVENT_WALK_AWAY:
                    DCPandariaNZT::FollowPoints(me, IsLoChu() ? LoChuPath : LiChuPath, FORCED_MOVEMENT_RUN);
                    break;
                default:
                    break;
            }
        }
    }

private:
    bool IsLoChu() const { return me->GetEntry() == NPC_LO_CHU; }

    Position const& GetPool() const
    {
        static Position const leftPool = { 1488.913f, 5299.012f, 184.64816f, 4.785f };
        static Position const rightPool = { 1548.154f, 5287.516f, 184.74574f, 4.749f };
        return IsLoChu() ? rightPool : leftPool;
    }

    // A mark on this side without a keg, and a keg from the pool.
    bool PickUpKeg()
    {
        std::list<Creature*> kegs;
        me->GetCreatureListWithEntryInGrid(kegs, NPC_MANTID_TAR_KEG, 60.0f);

        std::vector<Creature*> stock;
        std::vector<Creature*> delivered;
        for (Creature* keg : kegs)
        {
            if (!keg->IsAlive())
                continue;

            if (keg->HasAura(SPELL_KEG_ACTIVE))
                delivered.push_back(keg);
            else if (!keg->GetVehicle() && me->IsWithinDist(keg, 12.0f))
                stock.push_back(keg);
        }

        std::list<Creature*> targets;
        me->GetCreatureListWithEntryInGrid(targets, NPC_BARREL_TARGET, 35.0f);
        targets.remove_if([&delivered](Creature const* target)
        {
            return std::any_of(delivered.begin(), delivered.end(), [target](Creature const* keg)
            {
                return keg->GetExactDist2d(target) < 1.0f;
            });
        });

        if (stock.empty() || targets.empty())
            return false;

        Creature* keg = stock[urand(0, stock.size() - 1)];
        Creature* target = *std::next(targets.begin(), urand(0, targets.size() - 1));
        _kegGUID = keg->GetGUID();
        _targetGUID = target->GetGUID();

        if (me->GetVehicleKit())
            keg->EnterVehicle(me, 0);

        return true;
    }

    void CarryKeg()
    {
        Creature* target = ObjectAccessor::GetCreature(*me, _targetGUID);
        if (!target)
        {
            events.ScheduleEvent(EVENT_RUN_TO_POOL, 1s);
            return;
        }

        Creature* mark = target->FindNearestCreature(NPC_INVISIBLE_STALKER, 10.0f);
        me->GetMotionMaster()->MovePoint(POINT_KEG_TARGET, mark ? mark->GetPosition() : target->GetPosition(),
            FORCED_MOVEMENT_WALK);
    }

    ObjectGuid _kegGUID;
    ObjectGuid _targetGUID;
};

// 61817 - a Mantid Tar Keg waits in the pool, rides on a helper, jumps to its mark and can be taken there.
struct npc_mantid_tar_keg : public ScriptedAI
{
    enum Events
    {
        EVENT_JUMP_TO_MARK          = 1,
        EVENT_LANDED
    };

    npc_mantid_tar_keg(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        events.Reset();
        _targetGUID.Clear();
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        me->RemoveNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
        me->RemoveAurasDueToSpell(SPELL_KEG_ACTIVE);
        DoCastSelf(SPELL_KEG_INACTIVE, true);
    }

    void AttackStart(Unit* /*who*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/,
        SpellSchoolMask /*school*/) override
    {
        damage = 0;
    }

    void SetGUID(ObjectGuid const& guid, int32 type) override
    {
        if (type != DATA_KEG_TARGET)
            return;

        _targetGUID = guid;
        me->ExitVehicle();
        events.RescheduleEvent(EVENT_JUMP_TO_MARK, 500ms);
    }

    void DoAction(int32 action) override
    {
        // Only a keg that has left the pool goes back to it; after the event none is left out.
        bool const moved = me->GetVehicle() || _targetGUID;
        if (action == ACTION_REMOVE_KEG)
            Remove(24h);
        else if (action == ACTION_RESET_KEG && moved)
            Remove(5s);
    }

    void OnSpellClick(Unit* /*clicker*/, bool& /*result*/) override
    {
        Remove(5s);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == EFFECT_MOTION_TYPE && id == POINT_KEG_LANDED)
            events.RescheduleEvent(EVENT_LANDED, 1ms);
    }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);

        while (uint32 const eventId = events.ExecuteEvent())
        {
            Creature* target = ObjectAccessor::GetCreature(*me, _targetGUID);
            if (eventId == EVENT_JUMP_TO_MARK && target)
            {
                me->GetMotionMaster()->MoveJump(target->GetPosition(), 10.0f, 5.0f, POINT_KEG_LANDED);
                events.ScheduleEvent(EVENT_LANDED, 3s);
            }
            else if (eventId == EVENT_LANDED && !me->HasAura(SPELL_KEG_ACTIVE))
            {
                if (target && me->GetExactDist2d(target) > 1.0f)
                    me->NearTeleportTo(target->GetPositionX(), target->GetPositionY(), target->GetPositionZ(),
                        me->GetOrientation());

                me->RemoveAurasDueToSpell(SPELL_KEG_INACTIVE);
                me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
                me->SetNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
                DoCastSelf(SPELL_KEG_ACTIVE, true);
            }
        }
    }

private:
    void Remove(Seconds respawn)
    {
        events.Reset();
        me->RemoveNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
        me->ExitVehicle();
        me->DespawnOrUnsummon(100ms, respawn);
    }

    ObjectGuid _targetGUID;
};

// 61579 - the puddle a thrown keg leaves behind
struct npc_sap_puddle_vojak : public ScriptedAI
{
    npc_sap_puddle_vojak(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_TAR_PUDDLE, true);
    }

    void AttackStart(Unit* /*who*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }

    void UpdateAI(uint32 diff) override
    {
        if (_dry)
            return;

        _age += diff;
        if (_age >= 15 * IN_MILLISECONDS)
        {
            _dry = true;
            for (ObjectGuid const& guid : _slowed)
                if (Creature* mantid = ObjectAccessor::GetCreature(*me, guid))
                    mantid->RemoveAurasDueToSpell(SPELL_TAR_SLOW, me->GetGUID());
            _slowed.clear();
            me->DespawnOrUnsummon();
            return;
        }

        if (_checkTimer > diff)
        {
            _checkTimer -= diff;
            return;
        }

        _checkTimer = 500;
        Soak();
    }

private:
    void Soak()
    {
        std::list<Creature*> inside;
        me->GetCreatureListWithEntryInGrid(inside,
            std::vector<uint32>{ NPC_SIKTHIK_SWARMER, NPC_SIKTHIK_DEMOLISHER, NPC_SIKTHIK_WARRIOR }, Radius);

        GuidSet stillInside;
        for (Creature* mantid : inside)
        {
            if (!mantid->IsAlive() || mantid->IsImmuneToPC())
                continue;

            stillInside.insert(mantid->GetGUID());
            if (!mantid->HasAura(SPELL_TAR_SLOW))
                me->AddAura(SPELL_TAR_SLOW, mantid);
        }

        for (ObjectGuid const& guid : _slowed)
            if (!stillInside.count(guid))
                if (Creature* mantid = ObjectAccessor::GetCreature(*me, guid))
                    mantid->RemoveAurasDueToSpell(SPELL_TAR_SLOW, me->GetGUID());

        _slowed.swap(stillInside);

        // A boss cannot be slowed. The tar burns him and takes his Rising Speed away all the same.
        if (Creature* vojak = _instance->GetCreature(DATA_VOJAK))
            if (vojak->IsAlive() && !vojak->IsImmuneToPC() && me->IsWithinDist(vojak, Radius))
                vojak->CastSpell(vojak, SPELL_TAR_BURN, true);
    }

    static constexpr float Radius = 4.0f;

    InstanceScript* _instance;
    GuidSet _slowed;
    uint32 _age = 0;
    uint32 _checkTimer = 500;
    bool _dry = false;
};

// 61699 - the Sik'thik Amberwing flies in with the first three waves. It can be shot down over the platform.
struct npc_sikthik_amberwing : public ScriptedAI
{
    enum Events
    {
        EVENT_NEXT_POINT            = 1,
        EVENT_THROW_BOMB,
        EVENT_LEAVE,
        EVENT_RETURN
    };

    npc_sikthik_amberwing(Creature* creature) : ScriptedAI(creature)
    {
        me->SetCombatMovement(false);
    }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCanFly(true);
        me->SetDisableGravity(true);
        me->setActive(true);
        SetOutOfReach(true);
        DoCastSelf(SPELL_GREEN_WINGS, true);
    }

    void AttackStart(Unit* /*who*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }

    void DoAction(int32 action) override
    {
        if (action != ACTION_BOMBARD || _flying)
            return;

        _flying = true;
        _point = 0;
        events.RescheduleEvent(EVENT_NEXT_POINT, 200ms);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE || id != _point)
            return;

        ++_point;
        if (_point == 2)
        {
            SetOutOfReach(false);
            events.ScheduleEvent(EVENT_THROW_BOMB, 500ms);
            events.ScheduleEvent(EVENT_LEAVE, 10s);
        }
        else if (_point < AmberwingPath.size())
            events.ScheduleEvent(EVENT_NEXT_POINT, 100ms);
        else
            events.ScheduleEvent(EVENT_RETURN, 100ms);
    }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);

        while (uint32 const eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_LEAVE:
                    events.CancelEvent(EVENT_THROW_BOMB);
                    SetOutOfReach(true);
                    me->CombatStop(true);
                    [[fallthrough]];
                case EVENT_NEXT_POINT:
                    me->GetMotionMaster()->MovePoint(_point, AmberwingPath[_point], FORCED_MOVEMENT_NONE, 28.0f,
                        false);
                    break;
                case EVENT_THROW_BOMB:
                    if (Player* player = SelectPlayerBelow())
                        me->CastSpell(player, SPELL_BOMBARD, true);
                    events.Repeat(1500ms, 3s);
                    break;
                case EVENT_RETURN:
                    me->NearTeleportTo(AmberwingSpawnPos.GetPositionX(), AmberwingSpawnPos.GetPositionY(),
                        AmberwingSpawnPos.GetPositionZ(), AmberwingSpawnPos.GetOrientation());
                    _flying = false;
                    break;
                default:
                    break;
            }
        }
    }

private:
    void SetOutOfReach(bool apply)
    {
        if (apply)
            me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_IMMUNE_TO_PC);
        else
            me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_IMMUNE_TO_PC);
    }

    Player* SelectPlayerBelow() const
    {
        std::vector<Player*> players;
        for (auto const& ref : me->GetMap()->GetPlayers())
            if (Player* player = ref.GetSource())
                if (player->IsAlive() && !player->IsGameMaster() && me->IsWithinDist(player, 60.0f))
                    players.push_back(player);

        return players.empty() ? nullptr : players[urand(0, players.size() - 1)];
    }

    uint32 _point = 0;
    bool _flying = false;
};

// 120200 - Bombard: effect 0 is for the players' side, effect 1 for the mantid under the bomb.
class spell_amberwing_bombard : public SpellScript
{
    PrepareSpellScript(spell_amberwing_bombard);

    void FilterPlayers(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject const* target)
        {
            Unit const* unit = target->ToUnit();
            return !unit || (!unit->IsPlayer() && !unit->IsControlledByPlayer());
        });
    }

    void FilterMantid(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject const* target)
        {
            return !IsMantidAttacker(target->GetEntry());
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_amberwing_bombard::FilterPlayers, EFFECT_0,
            TARGET_UNIT_DEST_AREA_ENEMY);
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_amberwing_bombard::FilterMantid, EFFECT_1,
            TARGET_UNIT_DEST_AREA_ENTRY);
    }
};

// 121981 (players), 121982 (mantid) - the load of a demolisher
class spell_vojak_unstable_blast : public SpellScript
{
    PrepareSpellScript(spell_vojak_unstable_blast);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        bool const forPlayers = GetSpellInfo()->Id == 121981;
        Unit const* caster = GetCaster();
        targets.remove_if([forPlayers, caster](WorldObject const* target)
        {
            Unit const* unit = target->ToUnit();
            if (!unit || unit == caster || !unit->IsAlive())
                return true;

            if (forPlayers)
                return !unit->IsPlayer() && !unit->IsControlledByPlayer();

            return !IsMantidAttacker(unit->GetEntry()) && unit->GetEntry() != NPC_VOJAK;
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_vojak_unstable_blast::FilterTargets, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENTRY);
    }
};
}

void AddSC_boss_commander_vojak_dc()
{
    using namespace SiegeOfNiuzaoTemple;
    using namespace SiegeOfNiuzaoTemple::Vojak;
    new npc_yang_ironclaw();
    RegisterNZTCreatureAI(npc_sikthik_warden);
    RegisterNZTCreatureAI(npc_sikthik_swarmer);
    RegisterNZTCreatureAI(npc_sikthik_demolisher);
    RegisterNZTCreatureAI(npc_sikthik_warrior);
    RegisterNZTCreatureAI(npc_sikthik_amberwing);
    RegisterNZTCreatureAI(boss_commander_vojak);
    RegisterNZTCreatureAI(npc_chu_helper);
    RegisterNZTCreatureAI(npc_mantid_tar_keg);
    RegisterNZTCreatureAI(npc_sap_puddle_vojak);
    RegisterSpellScript(spell_amberwing_bombard);
    RegisterSpellScript(spell_vojak_unstable_blast);
}
