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
 * Siege of Orgrimmar - the Underhold: everybody between Nazgrim's hall and the door of the Paragons
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/SiegeOfOrgrimmar/siege_of_orgrimmar.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 * Kor'kron Barracks and artillery (around Malkorok):
 *   npc_soo_blood_axe                  creature 72728
 *   npc_soo_korkron_gunner             creatures 72784, 73250
 *   npc_soo_dark_farseer               creature 72770
 *   npc_soo_korkron_war_wolf           creature 72768
 *   npc_soo_skullsplitter              creature 72744
 *   npc_soo_corrupted_skullsplitter    creature 72983
 *   npc_soo_annihilator                creature 72847
 *   npc_soo_iron_scorpion              creature 73194
 *   npc_soo_talking_gunner             creature 74158
 *   spell_soo_skullsplitter_rage       spell 145937
 *
 * Siegeworks and vaults (around the Spoils of Pandaria):
 *   npc_soo_iron_sentinel              creatures 73745, 73904
 *   npc_soo_war_master_kragg           creature 73775
 *   npc_soo_thresher_turret            creature 73742
 *   npc_soo_storeroom_guard            creature 73152
 *   npc_soo_arcweaver_reinforcement    creature 73153
 *   npc_soo_brute_reinforcement        creature 73155
 *   spell_soo_strength_in_numbers      spell 148741
 *
 * Menagerie (around Thok):
 *   npc_soo_arena_jailer               creature 73195
 *   npc_soo_arena_mushan               creature 73185
 *   npc_soo_arena_yeti                 creature 73184
 *   npc_soo_caged_beast                creatures 72372, 73188, 73193, 73196, 73223
 *
 * Hall of the pipes (before Siegecrafter Blackfuse):
 *   npc_soo_aggron                     creature 72981
 *   npc_soo_gorodan                    creature 72964
 *   npc_soo_shanna_sparkfizz           creature 72986
 *   npc_soo_blackfuse_overseer         creature 73098
 *   npc_soo_blackfuse_sellsword        creature 73091
 *   npc_soo_blackfuse_engineer         creature 73095
 *
 * Used by several of them:
 *   spell_soo_underhold_selector       spells 146053, 146167, 146223, 146975, 148572
 *   spell_soo_underhold_blow           spells 145999, 146039, 146170, 146225, 146470, 146534, 146609, 146908, 146978,
 *                                      146995, 148133, 148576, 148785
 *   spell_soo_underhold_bleed          spells 145999, 146927, 148576
 *
 * When the raid enters the barracks the Kor'kron there take up their posts. In the hall of the pipes three packs come
 * one after the other: Aggron stands there, Goro'dan and Shanna Sparkfizz arrive through the pipes from Blackfuse's
 * platform. With Shanna's death the pipes are open for the raid.
 *
 * DC deltas vs LoA:
 *   * LoA rides the Dark Farseers on a vehicle wolf. Here the farseer sits on a mount, and the wolf appears at his side
 *     as soon as somebody attacks him.
 *   * The packs on the platform look every second whether it is their turn, so a crash or a server restart between two
 *     packs does not close the way to Blackfuse. LoA brings the dead back to life for that.
 *   * Drillstorm is held by the script and not channelled: a creature that channels cannot run in 3.3.5.
 *   * Drill charge, infusion and adrenaline bomb left area triggers on the ground; the scripts watch those places. In
 *     LoA the pool of the infusion heals nobody (its check asks for a creature and then for a player); here it heals
 *     players and the reinforcements, never the guard. If only bots are there it heals players only.
 *   * Acid Spray flies at players who stand apart from each other, at most five (ten), and not at everybody at once:
 *     a raid of bots stands together and would take every one of the missiles.
 *   * Bots do not walk out of circles and cones: they lose a part of their health.
 *   * Bots relieve a tank that has taken three Obliterating Strikes.
 *   * The storeroom guard has at most eight reinforcements at a time.
 *   * The two scenes with the texts of the Dark Farseers and the shouts of the Kor'kron are left out: the texts are not
 *     in the data. The film of the Siegeworks (147094, 148571) needs a spell effect that 3.3.5 does not have.
 *   * The animals in the cages neither fight nor can they be attacked.
 */

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "siege_of_orgrimmar_dc.h"
#include "../pandaria_script_helpers.h"

using namespace SiegeOfOrgrimmar;
using namespace DCPandariaSoO;

namespace
{
enum UnderholdSpells
{
    // Kor'kron Barracks and artillery
    SPELL_CLEAVE                    = 15284,
    SPELL_SKULLSPLITTERS_RAGE       = 145937,
    SPELL_MOLTEN_SLUG               = 146028,
    SPELL_FIRE_STORM                = 146050,
    SPELL_BLAZE_OF_GLORY            = 146038,
    SPELL_BALE_STRIKE               = 147447,
    SPELL_UMBRAL_TEMPEST            = 146163,
    SPELL_UMBRAL_TEMPEST_HIT        = 146170,
    SPELL_DARK_FURY                 = 145995,
    SPELL_REND                      = 146927,
    SPELL_DREAD_HOWL                = 146002,
    SPELL_ANNIHILATION              = 146504,
    SPELL_SCORCHED_EARTH            = 146223,
    SPELL_SCORCHED_EARTH_HIT        = 146225,
    SPELL_BATTLE_BOUND              = 145943,
    SPELL_SERRATED_RAMPAGE          = 145907,
    SPELL_ARCING_BLAST              = 146607,
    SPELL_ARCING_BLAST_HIT          = 146609,
    SPELL_SERRATED_CLEAVE           = 146995,
    SPELL_ACID_SPRAY                = 146975,
    SPELL_ACID_SPRAY_HIT            = 146978,

    // Siegeworks and vaults
    SPELL_STRENGTH_IN_NUMBERS       = 148795,
    SPELL_OBLITERATE                = 148785,
    SPELL_SHREDDING_BLAST           = 148572,
    SPELL_SHREDDING_BLAST_HIT       = 148576,
    SPELL_CALL_REINFORCEMENTS       = 145119,
    SPELL_DETERIORATE               = 145999,
    SPELL_INFUSION                  = 147884,
    SPELL_INFUSION_MISSILE          = 145120,
    SPELL_INFUSION_HEAL             = 147882,
    SPELL_SLOW_AND_STEADY           = 146908,

    // Menagerie
    SPELL_LACERATING_BITE           = 148136,
    SPELL_CRUSHING_SWIPE            = 148133,

    // Hall of the pipes
    SPELL_OBLITERATING_STRIKE       = 146537,
    SPELL_VIVISECTION               = 146534,
    SPELL_DRILL_CHARGE              = 146456,
    SPELL_DRILL_CHARGE_HIT          = 146459,
    SPELL_DRILLSTORM                = 146479,
    SPELL_DRILLSTORM_HIT            = 146470,
    SPELL_ENVENOMED_SHADOWSTEP      = 148141,
    SPELL_FAN_OF_KNIVES             = 148140,
    SPELL_ADRENALINE_BOMB           = 147868,
    SPELL_ADRENALINE_RUSH           = 147877,
    SPELL_HEALING_SPRAY             = 148085,
    SPELL_THROW_DYNAMITE            = 148138,

    // Marks. MoP warns of the blows of this wing by the casts alone; the target ring is that of the Iron Juggernaut's
    // mortar, the earth that of its drills.
    SPELL_MARK                      = 146027,       // 10 yards
    SPELL_DRILL_TRACK               = 144220,       // 3 yards
    SPELL_WRECKING_BALL_LINE        = 147946,       // the yeti

    // stock
    VISUAL_FLAMES                   = 42075         // the ring of the Adrenaline Bomb: 147876 is not in the data
};

enum UnderholdCreatures
{
    NPC_IRON_SENTINEL_2             = 73745,
    NPC_ARCWEAVER                   = 73153,
    NPC_BRUTE                       = 73155,
    NPC_CAVE_BAT                    = 73188,
    NPC_LASER_SPOT                  = 71740
};

enum UnderholdEvents
{
    EVENT_FIRST                     = 1,
    EVENT_SECOND,
    EVENT_THIRD,
    EVENT_ONCE,
    EVENT_FOLLOW_UP
};

enum UnderholdPoints
{
    POINT_MARCH                     = 1,
    POINT_PATROL,
    POINT_JUMP,
    POINT_POST
};

enum UnderholdActions
{
    ACTION_COME_THROUGH_PIPE        = 60            // + number of the place in the hall
};

enum UnderholdTexts
{
    SAY_GORODAN_AGGRO               = 0,
    SAY_GUNNER                      = 0,
    SAY_OTHER_GUNNER                = 1,
    SAY_PILOT_GORODAN               = 6,
    SAY_PILOT_SHANNA                = 7,
    SAY_PILOT_ALL_DEAD              = 8
};

uint32 const DisplayWarWolf = 50171;

// The guids of the spawns here are those of the 5.4.8 dump + 3,900,000.
ObjectGuid::LowType const SpawnFarseerBarracks      = 4458933;
ObjectGuid::LowType const SpawnFarseerSkullsplitter = 4459010;

// Everything above this height in the barracks is the gallery of the artillery.
float const GalleryFloor = -224.0f;
float const PatrolLength = 55.0f;

Position const BehindMalkorok = { 1989.0f, -4901.7f, -209.6f, 0.0f };

// ------------------------------------------------------------- the march of the Kor'kron
enum MarchGates : uint8 { GATE_NONE, GATE_WEST, GATE_EAST };

struct MarchRow
{
    ObjectGuid::LowType spawn;
    MarchGates gate;
    Position post;
};

Position const GatePoints[2][2] =
{
    { { 1818.2f, -4857.8f, -253.6f, 0.0f }, { 1809.5f, -4844.4f, -253.6f, 0.0f } },
    { { 1863.7f, -4827.1f, -253.6f, 0.0f }, { 1855.6f, -4815.8f, -253.6f, 0.0f } }
};

MarchRow const Marches[] =
{
    { 4458862, GATE_WEST, { 1811.2f, -4839.2f, -253.6f, 0.0f } },
    { 4458863, GATE_WEST, { 1813.3f, -4840.5f, -253.7f, 0.0f } },
    { 4458866, GATE_WEST, { 1808.2f, -4835.7f, -253.8f, 0.0f } },
    { 4458869, GATE_WEST, { 1809.0f, -4839.0f, -253.7f, 0.0f } },
    { 4458876, GATE_WEST, { 1816.2f, -4842.5f, -253.9f, 0.0f } },
    { 4458877, GATE_EAST, { 1850.1f, -4809.6f, -253.7f, 0.0f } },
    { 4458878, GATE_EAST, { 1849.9f, -4815.9f, -253.8f, 0.0f } },
    { 4458880, GATE_EAST, { 1849.5f, -4812.7f, -253.6f, 0.0f } },
    { 4458883, GATE_EAST, { 1851.0f, -4818.6f, -253.8f, 0.0f } },
    { 4458864, GATE_NONE, { 1830.7f, -4844.6f, -253.9f, 0.0f } },
    { 4458870, GATE_NONE, { 1845.5f, -4834.3f, -254.1f, 0.0f } },
    { 4458882, GATE_NONE, { 1841.7f, -4836.4f, -254.1f, 0.0f } },
    { 4458884, GATE_NONE, { 1838.0f, -4839.3f, -254.1f, 0.0f } },
    { 4458886, GATE_NONE, { 1849.2f, -4874.0f, -253.9f, 0.0f } },
    { 4458890, GATE_NONE, { 1853.1f, -4876.3f, -254.1f, 0.0f } },
    { 4458891, GATE_NONE, { 1858.3f, -4861.6f, -254.0f, 0.0f } },
    { 4458892, GATE_NONE, { 1851.2f, -4879.9f, -254.1f, 0.0f } },
    { 4458894, GATE_NONE, { 1860.5f, -4857.7f, -254.0f, 0.0f } },
    { 4458897, GATE_NONE, { 1835.1f, -4843.0f, -254.1f, 0.0f } },
    { 4458898, GATE_NONE, { 1866.9f, -4857.7f, -253.8f, 0.0f } },
    { 4458902, GATE_NONE, { 1853.1f, -4872.8f, -254.0f, 0.0f } },
    { 4458903, GATE_NONE, { 1848.0f, -4876.3f, -253.9f, 0.0f } },
    { 4458904, GATE_NONE, { 1864.3f, -4862.0f, -253.9f, 0.0f } }
};

MarchRow const* FindMarch(ObjectGuid::LowType spawn)
{
    for (MarchRow const& row : Marches)
        if (row.spawn == spawn)
            return &row;

    return nullptr;
}

// ------------------------------------------------------------- the menagerie
Position const ArenaCenter = { 1205.48f, -5110.47f, -289.94f, 0.58f };
Position const YetiLanding = { 1218.61f, -5127.42f, -289.94f, 1.66f };
float const ArenaRadius    = 100.0f;

// ------------------------------------------------------------- the hall of the pipes
Position const HallArrival = { 1894.37f, -5516.10f, -294.89f, 2.15f };
float const HallRadius     = 75.0f;

// Whoever waits on Blackfuse's platform stands east of this line, everybody in the hall west of it.
float const PlatformEdge   = 1899.0f;

// The places of Aggron's pack, which is dead when somebody arrives.
Position const HallPosts[] =
{
    HallArrival,
    { 1895.2f, -5507.9f, -294.8f, 2.14f },
    { 1885.5f, -5510.3f, -294.8f, 2.34f },
    { 1890.6f, -5509.7f, -294.8f, 2.51f },
    { 1896.4f, -5503.1f, -294.8f, 2.47f },
    { 1880.0f, -5517.2f, -294.8f, 2.21f },
    { 1878.4f, -5512.0f, -294.8f, 2.33f },
    { 1891.6f, -5503.8f, -294.8f, 2.57f },
    { 1875.1f, -5516.1f, -294.8f, 2.44f },
    { 1875.0f, -5511.6f, -294.8f, 2.23f }
};

uint32 const PipePack[] = { NPC_AGGRON, NPC_GORODAN, NPC_BLACKFUSE_KORKRON_OVERSEER, NPC_BLACKFUSE_SELLSWORD,
    NPC_BLACKFUSE_ENGINEER };

// The nearest players that did not pull: a random one, tanks last.
Player* PickOther(Creature* creature, float radius)
{
    std::vector<Player*> const players = PickVictims(creature, radius, 1);
    return players.empty() ? nullptr : players.front();
}

// How much of its health a bot loses to a blow at most.
int32 BotShare(Unit const* caster, uint32 spellId)
{
    struct ShareRow
    {
        uint32 spell;
        int32 percent;
    };

    // The first three hit again and again.
    static constexpr ShareRow shares[] =
    {
        { SPELL_DRILLSTORM_HIT, 3 }, { SPELL_UMBRAL_TEMPEST_HIT, 5 }, { SPELL_SHREDDING_BLAST_HIT, 12 },
        { SPELL_SCORCHED_EARTH_HIT, 15 }, { SPELL_ACID_SPRAY_HIT, 15 }
    };

    for (ShareRow const& row : shares)
        if (SpellFor(caster, row.spell) == spellId)
            return row.percent;

    return 25;
}
}

// Events, the scheduler and an own swing between the casts. Out of combat WhileWaiting() runs once a second.
struct UnderholdAI : public ScriptedAI
{
    UnderholdAI(Creature* creature) : ScriptedAI(creature), instance(creature->GetInstanceScript())
    {
        scheduler.ClearValidator();
    }

    void Reset() override
    {
        events.Reset();
        scheduler.CancelAll();
    }

    // Whoever was called into a fight does not wait for the next one.
    void JustReachedHome() override
    {
        if (me->IsSummon())
            me->DespawnOrUnsummon();
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
        if (!me->IsInCombat() && !me->IsInEvadeMode())
        {
            _waitTime += diff;
            if (_waitTime >= IN_MILLISECONDS)
            {
                _waitTime = 0;
                WhileWaiting();
            }
        }

        if (!UpdateVictim())
            return;

        events.Update(diff);
        if (_aimed.IsRunning(me) || me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            ExecuteEvent(eventId);
            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        if (_canSwing)
            DoMeleeAttackIfReady();
    }

protected:
    virtual void ExecuteEvent(uint32 /*eventId*/) { }
    virtual void WhileWaiting() { }

    // A cone at the victim: the direction does not follow the victim any more.
    void AimAtVictim(uint32 spellId)
    {
        if (Unit* victim = me->GetVictim())
            _aimed.Start(me, victim, spellId);
    }

    // Shows where the blow will fall: around him or, with a distance, in front of him.
    void Warn(float distance, Milliseconds time)
    {
        MarkTarget(me, PointFrom(me->GetPosition(), distance, me->GetOrientation()), time, SPELL_MARK);
    }

    InstanceScript* instance;
    bool _canSwing = true;
    AimedCast _aimed;

private:
    uint32 _waitTime = 0;
};

// ------------------------------------------------------------- Kor'kron Barracks

// The Kor'kron of the barracks: some of them run to their posts as soon as the raid comes in.
struct MarchingAI : public UnderholdAI
{
    MarchingAI(Creature* creature, Emote ready) : UnderholdAI(creature), _ready(ready),
        _march(FindMarch(creature->GetSpawnId())) { }

    void Reset() override
    {
        UnderholdAI::Reset();
        _isMarching = false;
    }

    void JustRespawned() override
    {
        _leg = 0;
        UnderholdAI::JustRespawned();
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE || id != POINT_MARCH || !_isMarching)
            return;

        // A fight on the way ends here and not at the start.
        me->SetHomePosition(me->GetPosition());
        ++_leg;
        _isMarching = false;
        if (_leg >= LegCount())
        {
            me->SetEmoteState(_ready);
            return;
        }

        scheduler.Schedule(1ms, [this](TaskContext /*context*/)
        {
            March();
        });
    }

protected:
    void WhileWaiting() override
    {
        if (_march && instance && instance->GetData(DATA_KORKRON_BARRACKS_EVENT) == DONE)
            March();
    }

private:
    uint8 LegCount() const { return _march->gate == GATE_NONE ? 1 : 3; }

    void March()
    {
        if (_isMarching || _leg >= LegCount() || me->IsInCombat() || !me->IsAlive())
            return;

        _isMarching = true;
        me->SetWalk(false);
        Position const& goal = _leg + 1 < LegCount() ? GatePoints[_march->gate - GATE_WEST][_leg] : _march->post;
        me->GetMotionMaster()->MovePoint(POINT_MARCH, goal);
    }

    Emote _ready;
    MarchRow const* _march;
    uint8 _leg = 0;
    bool _isMarching = false;
};

// 72728 - Kor'kron Blood Axe
struct npc_soo_blood_axe : public MarchingAI
{
    npc_soo_blood_axe(Creature* creature) : MarchingAI(creature, EMOTE_STATE_READY2H) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_FIRST, 2500ms, 6s);
    }

    void JustDied(Unit* /*killer*/) override
    {
        DoCastSelf(SPELL_SKULLSPLITTERS_RAGE, true);
    }

protected:
    void ExecuteEvent(uint32 /*eventId*/) override
    {
        DoCastVictim(SPELL_CLEAVE);
        events.Repeat(4500ms, 12s);
    }
};

// Whoever stands on the gallery of the artillery walks up and down there.
struct GalleryAI : public MarchingAI
{
    GalleryAI(Creature* creature, Emote ready) : MarchingAI(creature, ready) { }

    void Reset() override
    {
        MarchingAI::Reset();
        _isWalking = false;
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        me->SetWalk(false);
        if (!_isWalking)
            return;

        _isWalking = false;
        if (!me->IsCombatMovementAllowed())
        {
            me->GetMotionMaster()->Clear();
            me->StopMoving();
        }
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        MarchingAI::MovementInform(type, id);
        if (type == POINT_MOTION_TYPE && id == POINT_PATROL && _isWalking)
        {
            _isWalking = false;
            _isAway = !_isAway;
        }
    }

protected:
    void WhileWaiting() override
    {
        MarchingAI::WhileWaiting();
        Position const& home = me->GetHomePosition();
        if (_isWalking || home.GetPositionZ() < GalleryFloor)
            return;

        Position goal = _isAway ? home : PointFrom(home, PatrolLength, home.GetOrientation());
        if (!_isAway)
            me->UpdateAllowedPositionZ(goal.GetPositionX(), goal.GetPositionY(), goal.m_positionZ);

        _isWalking = true;
        me->SetWalk(true);
        me->GetMotionMaster()->MovePoint(POINT_PATROL, goal);
    }

private:
    bool _isWalking = false;
    bool _isAway = false;
};

// 72784 - Kor'kron Gunner, 73250 - Kor'kron Wild Gun: they do not leave their place in a fight
struct npc_soo_korkron_gunner : public GalleryAI
{
    npc_soo_korkron_gunner(Creature* creature) : GalleryAI(creature, EMOTE_STATE_READY_RIFLE)
    {
        me->SetCombatMovement(false);
    }

    void Reset() override
    {
        GalleryAI::Reset();
        _isBlazing = false;
    }

    void JustEngagedWith(Unit* who) override
    {
        GalleryAI::JustEngagedWith(who);
        events.ScheduleEvent(EVENT_FIRST, 1500ms);
        events.ScheduleEvent(EVENT_SECOND, 8s, 16s);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*mask*/) override
    {
        if (!_isBlazing && me->HealthBelowPctDamaged(30, damage))
        {
            _isBlazing = true;
            events.ScheduleEvent(EVENT_ONCE, 500ms);
        }
    }

protected:
    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_FIRST:
                DoCastVictim(SPELL_MOLTEN_SLUG);
                events.Repeat(2200ms, 2500ms);
                break;
            case EVENT_SECOND:
                DoCastSelf(SPELL_FIRE_STORM);
                events.Repeat(12s, 24s);
                break;
            case EVENT_ONCE:
                DoCastSelf(SPELL_BLAZE_OF_GLORY);
                break;
            default:
                break;
        }
    }

private:
    bool _isBlazing = false;
};

// 72770 - Kor'kron Dark Farseer: he rides a wolf that fights at his side
struct npc_soo_dark_farseer : public GalleryAI
{
    npc_soo_dark_farseer(Creature* creature) : GalleryAI(creature, EMOTE_STATE_READY1H), _wolves(creature) { }

    void Reset() override
    {
        GalleryAI::Reset();
        _wolves.DespawnAll();
        _isFurious = false;
    }

    void JustSummoned(Creature* summon) override
    {
        _wolves.Summon(summon);
    }

    void SummonedCreatureDespawn(Creature* summon) override
    {
        _wolves.Despawn(summon);
    }

    void JustEngagedWith(Unit* who) override
    {
        GalleryAI::JustEngagedWith(who);
        if (HasWolf() && _wolves.empty())
        {
            me->Dismount();
            if (Creature* wolf = me->SummonCreature(NPC_KORKRON_WAR_WOLF, me->GetPosition(),
                TEMPSUMMON_CORPSE_TIMED_DESPAWN, 30 * IN_MILLISECONDS))
                wolf->AI()->AttackStart(who);
        }
        events.ScheduleEvent(EVENT_FIRST, 1500ms, 4s);
        events.ScheduleEvent(EVENT_SECOND, 10s, 14s);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*mask*/) override
    {
        if (!_isFurious && me->HealthBelowPctDamaged(50, damage))
        {
            _isFurious = true;
            events.ScheduleEvent(EVENT_ONCE, 500ms);
        }
    }

protected:
    void WhileWaiting() override
    {
        if (HasWolf() && !me->IsMounted())
        {
            // The data holds the height of the saddle, the mount wants to stand on the ground.
            Position ground = me->GetHomePosition();
            me->UpdateGroundPositionZ(ground.GetPositionX(), ground.GetPositionY(), ground.m_positionZ);
            float const height = me->GetHomePosition().GetPositionZ() - ground.GetPositionZ();
            if (height > 0.5f && height < 5.0f)
            {
                me->SetHomePosition(ground);
                me->NearTeleportTo(ground.GetPositionX(), ground.GetPositionY(), ground.GetPositionZ(),
                    ground.GetOrientation());
            }
            me->Mount(DisplayWarWolf);
        }
        GalleryAI::WhileWaiting();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_FIRST:
                DoCastVictim(SPELL_BALE_STRIKE);
                events.Repeat(2500ms, 3s);
                break;
            case EVENT_SECOND:
                DoCastSelf(SPELL_UMBRAL_TEMPEST);
                events.Repeat(12s);
                break;
            case EVENT_ONCE:
                DoCastSelf(SPELL_DARK_FURY);
                break;
            default:
                break;
        }
    }

private:
    // The two that talk to their people stand on their own feet.
    bool HasWolf() const
    {
        return me->GetSpawnId() != SpawnFarseerBarracks && me->GetSpawnId() != SpawnFarseerSkullsplitter;
    }

    SummonList _wolves;
    bool _isFurious = false;
};

// 72768 - Kor'kron War Wolf
struct npc_soo_korkron_war_wolf : public UnderholdAI
{
    npc_soo_korkron_war_wolf(Creature* creature) : UnderholdAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_FIRST, 2500ms);
        events.ScheduleEvent(EVENT_SECOND, 8500ms, 17s);
    }

protected:
    void ExecuteEvent(uint32 eventId) override
    {
        if (eventId == EVENT_FIRST)
        {
            DoCastVictim(SPELL_REND);
            events.Repeat(6500ms, 10s);
            return;
        }

        DoCastSelf(SPELL_DREAD_HOWL);
        events.Repeat(12s, 18s);
    }
};

// 72744 - Kor'kron Skullsplitter
struct npc_soo_skullsplitter : public MarchingAI
{
    npc_soo_skullsplitter(Creature* creature) : MarchingAI(creature, EMOTE_STATE_READY1H) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        DoCastSelf(SPELL_BATTLE_BOUND, true);
        events.ScheduleEvent(EVENT_FIRST, 5500ms, 10s);
    }

protected:
    void ExecuteEvent(uint32 /*eventId*/) override
    {
        AimAtVictim(SPELL_SERRATED_RAMPAGE);
        events.Repeat(11s, 16500ms);
    }
};

// 72983 - Corrupted Skullsplitter
struct npc_soo_corrupted_skullsplitter : public UnderholdAI
{
    npc_soo_corrupted_skullsplitter(Creature* creature) : UnderholdAI(creature), _marks(creature) { }

    void Reset() override
    {
        UnderholdAI::Reset();
        _marks.DespawnAll();
    }

    void JustSummoned(Creature* summon) override
    {
        _marks.Summon(summon);
        MakeProp(summon);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_FIRST, 6s, 8s);
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        UnderholdAI::OnSpellCast(spell);
        if (spell->Id == SpellFor(me, SPELL_ARCING_BLAST))
            DoCastSelf(SPELL_ARCING_BLAST_HIT, true);
    }

protected:
    void ExecuteEvent(uint32 /*eventId*/) override
    {
        AimAtVictim(SPELL_ARCING_BLAST);
        events.Repeat(15s);
    }

private:
    SummonList _marks;
};

// 72847 - Hellscream Annihilator: it stands still and destroys itself after a minute
struct npc_soo_annihilator : public UnderholdAI
{
    npc_soo_annihilator(Creature* creature) : UnderholdAI(creature)
    {
        me->SetCombatMovement(false);
        _canSwing = false;
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        DoCastSelf(SPELL_ANNIHILATION, true);
        events.ScheduleEvent(EVENT_FIRST, 1500ms, 3s);
    }

protected:
    void ExecuteEvent(uint32 /*eventId*/) override
    {
        DoCastSelf(SPELL_SCORCHED_EARTH);
        events.Repeat(5s);
    }
};

// 73194 - Kor'kron Iron Scorpion
struct npc_soo_iron_scorpion : public UnderholdAI
{
    npc_soo_iron_scorpion(Creature* creature) : UnderholdAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_FIRST, 2500ms, 6s);
        events.ScheduleEvent(EVENT_SECOND, 11s);
    }

protected:
    void ExecuteEvent(uint32 eventId) override
    {
        if (eventId == EVENT_FIRST)
        {
            DoCastVictim(SPELL_SERRATED_CLEAVE);
            events.Repeat(6500ms, 10s);
            return;
        }

        DoCastSelf(SPELL_ACID_SPRAY);
        events.Repeat(13500ms, 20s);
    }
};

// 74158 - Kor'kron Gunner: the two behind Malkorok's hall talk before they notice the raid
struct npc_soo_talking_gunner : public npc_soo_korkron_gunner
{
    npc_soo_talking_gunner(Creature* creature) : npc_soo_korkron_gunner(creature) { }

protected:
    // Area trigger 9346
    void WhileWaiting() override
    {
        if (_hasTalked || !instance || instance->GetBossState(DATA_MALKOROK) != DONE
            || instance->GetGuidData(DATA_GUNNER_1) != me->GetGUID()
            || GetFighters(me->GetMap(), BehindMalkorok, 30.0f).empty())
            return;

        _hasTalked = true;
        DCPandaria::SayIfText(me, SAY_GUNNER);
        scheduler.Schedule(3s, [this](TaskContext /*context*/)
        {
            if (Creature* other = FindCreature(instance, DATA_GUNNER_2))
                if (other->IsAlive())
                    DCPandaria::SayIfText(other, SAY_OTHER_GUNNER);
        });
    }

private:
    bool _hasTalked = false;
};

// ------------------------------------------------------------- Siegeworks and vaults

// 73745, 73904 - Kor'kron Iron Sentinel
struct npc_soo_iron_sentinel : public UnderholdAI
{
    npc_soo_iron_sentinel(Creature* creature) : UnderholdAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        DoCastSelf(SPELL_STRENGTH_IN_NUMBERS, true);
    }
};

// 73775 - War Master Kragg
struct npc_soo_war_master_kragg : public UnderholdAI
{
    npc_soo_war_master_kragg(Creature* creature) : UnderholdAI(creature)
    {
        MakeSteadfast(me);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_FIRST, 8s);
    }

protected:
    void ExecuteEvent(uint32 /*eventId*/) override
    {
        Warn(0.0f, 3s);
        DoCastSelf(SPELL_OBLITERATE);
        events.Repeat(12s, 16s);
    }
};

// 73742 - Thresher Turret
struct npc_soo_thresher_turret : public UnderholdAI
{
    npc_soo_thresher_turret(Creature* creature) : UnderholdAI(creature)
    {
        me->SetCombatMovement(false);
        MakeSteadfast(me);
        _canSwing = false;
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_FIRST, 1500ms, 3s);
    }

protected:
    void ExecuteEvent(uint32 /*eventId*/) override
    {
        DoCastSelf(SPELL_SHREDDING_BLAST);
        events.Repeat(3500ms, 4s);
    }
};

// 73152 - Storeroom Guard
struct npc_soo_storeroom_guard : public UnderholdAI
{
    npc_soo_storeroom_guard(Creature* creature) : UnderholdAI(creature), _reinforcements(creature) { }

    void Reset() override
    {
        UnderholdAI::Reset();
        _reinforcements.DespawnAll();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_FIRST, 100ms);
    }

    void JustSummoned(Creature* summon) override
    {
        _reinforcements.Summon(summon);
        DoZoneInCombat(summon);
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        _reinforcements.Despawn(summon);
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        UnderholdAI::OnSpellCast(spell);
        if (spell->Id != SpellFor(me, SPELL_CALL_REINFORCEMENTS) || _reinforcements.size() >= MaxReinforcements)
            return;

        me->SummonCreature(roll_chance_i(50) ? NPC_ARCWEAVER : NPC_BRUTE, me->GetRandomNearPosition(15.0f),
            TEMPSUMMON_CORPSE_TIMED_DESPAWN, 30 * IN_MILLISECONDS);
    }

protected:
    void ExecuteEvent(uint32 /*eventId*/) override
    {
        DoCastSelf(SPELL_CALL_REINFORCEMENTS);
        events.Repeat(12s);
    }

private:
    static constexpr std::size_t MaxReinforcements = 8;

    SummonList _reinforcements;
};

// 73153 - Arcweaver Reinforcements
struct npc_soo_arcweaver_reinforcement : public UnderholdAI
{
    npc_soo_arcweaver_reinforcement(Creature* creature) : UnderholdAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_FIRST, 2500ms, 6s);
        events.ScheduleEvent(EVENT_SECOND, 8s);
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        UnderholdAI::OnSpellCast(spell);
        if (spell->Id == SpellFor(me, SPELL_INFUSION))
            ThrowInfusions();
    }

protected:
    void ExecuteEvent(uint32 eventId) override
    {
        if (eventId == EVENT_FIRST)
        {
            DoCastVictim(SPELL_DETERIORATE);
            events.Repeat(8s, 12s);
            return;
        }

        DoCastSelf(SPELL_INFUSION);
        events.Repeat(13500ms, 20s);
    }

private:
    // One pool each at three of his own people, for ten seconds.
    void ThrowInfusions()
    {
        std::vector<Creature*> friends;
        for (uint32 entry : { uint32(NPC_ARCWEAVER), uint32(NPC_BRUTE), uint32(NPC_STOREROOM_GUARD) })
        {
            std::list<Creature*> creatures;
            me->GetCreatureListWithEntryInGrid(creatures, entry, 100.0f);
            std::copy_if(creatures.begin(), creatures.end(), std::back_inserter(friends), [](Creature* creature)
            {
                return creature->IsAlive() && creature->IsInCombat();
            });
        }

        Acore::Containers::RandomShuffle(friends);
        if (friends.size() > 3)
            friends.resize(3);

        for (Creature* creature : friends)
        {
            Position const place = creature->GetPosition();
            me->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), SPELL_INFUSION_MISSILE,
                true);
            // Ten yards a second. Where it lands it lays the area that shows the pool.
            Milliseconds const flight(uint32(me->GetExactDist(&place) * 100.0f) + 100);
            scheduler.Schedule(flight, [this, place](TaskContext /*context*/)
            {
                if (Creature* pool = PlaceMark(me, place, 10s, 0))
                    Pulse(pool, 1s, [](Unit* mark)
                    {
                        HealAround(mark);
                        return true;
                    });
            });
        }
    }

    static void HealAround(Unit* pool)
    {
        for (Player* player : GetFighters(pool->GetMap(), pool->GetPosition(), 5.0f))
            HoldAura(player, player, SPELL_INFUSION_HEAL, 1500ms);

        // Nobody pulls them out of the pool if only bots are there.
        if (IsRaidOfBots(pool->GetMap()))
            return;

        for (uint32 entry : { uint32(NPC_ARCWEAVER), uint32(NPC_BRUTE) })
        {
            std::list<Creature*> creatures;
            pool->GetCreatureListWithEntryInGrid(creatures, entry, 5.0f);
            for (Creature* creature : creatures)
                if (creature->IsAlive())
                    HoldAura(creature, creature, SPELL_INFUSION_HEAL, 1500ms);
        }
    }
};

// 73155 - Brute Reinforcements
struct npc_soo_brute_reinforcement : public UnderholdAI
{
    npc_soo_brute_reinforcement(Creature* creature) : UnderholdAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_FIRST, 2500ms, 6s);
    }

protected:
    void ExecuteEvent(uint32 /*eventId*/) override
    {
        AimAtVictim(SPELL_SLOW_AND_STEADY);
        Warn(7.0f, 3s);
        events.Repeat(8s, 12s);
    }
};

// ------------------------------------------------------------- the menagerie

// 73195 - Kor'kron Jailer: they run to their posts around Thok (his script sends them) and die with the first blow of
// the fight. No player can fight them.
struct npc_soo_arena_jailer : public ScriptedAI
{
    npc_soo_arena_jailer(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void MovementInform(uint32 type, uint32 /*id*/) override
    {
        if (type != POINT_MOTION_TYPE)
            return;

        me->SetHomePosition(me->GetPosition());
        me->SetFacingTo(me->GetAngle(&ArenaCenter));
        me->SetEmoteState(EMOTE_STATE_READY1H);
    }

    void UpdateAI(uint32 /*diff*/) override { }
};

// A beast in a cage: it cannot be attacked. Thok's script lets one yeti and one mushan out; they jump into the arena.
struct ArenaBeastAI : public UnderholdAI
{
    ArenaBeastAI(Creature* creature, Position const& landing) : UnderholdAI(creature), _landing(landing)
    {
        MakeSteadfast(me);
    }

    void Reset() override
    {
        UnderholdAI::Reset();
        // After a new spawn it is back in its cage.
        if (me->GetHomePosition().GetExactDist2d(_landing) > 5.0f)
            SetCaged(true);
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_START_INTRO || !me->HasUnitFlag(UNIT_FLAG_IMMUNE_TO_PC))
            return;

        if (GameObject* door = me->FindNearestGameObjectOfType(GAMEOBJECT_TYPE_DOOR, 20.0f))
            door->SetGoState(GO_STATE_ACTIVE);

        me->SetWalk(false);
        me->GetMotionMaster()->MoveJump(_landing, 25.0f, 25.0f, POINT_JUMP);
        // Should the jump be cut short it stands there nevertheless.
        scheduler.Schedule(9s, [this](TaskContext /*context*/)
        {
            if (!me->HasUnitFlag(UNIT_FLAG_IMMUNE_TO_PC))
                return;

            me->NearTeleportTo(_landing.GetPositionX(), _landing.GetPositionY(), _landing.GetPositionZ(),
                _landing.GetOrientation());
            Land();
        });
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == EFFECT_MOTION_TYPE && id == POINT_JUMP && me->HasUnitFlag(UNIT_FLAG_IMMUNE_TO_PC))
            Land();
    }

private:
    void SetCaged(bool isCaged)
    {
        UnitFlags const flags = UnitFlags(UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_PACIFIED);
        me->SetReactState(isCaged ? REACT_PASSIVE : REACT_AGGRESSIVE);
        if (isCaged)
            me->SetUnitFlag(flags);
        else
            me->RemoveUnitFlag(flags);
    }

    void Land()
    {
        me->SetHomePosition(_landing);
        SetCaged(false);
    }

    Position _landing;
};

// 73185 - Enraged Mushan Beast
struct npc_soo_arena_mushan : public ArenaBeastAI
{
    npc_soo_arena_mushan(Creature* creature) : ArenaBeastAI(creature, ArenaCenter) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_FIRST, 3500ms);
        events.ScheduleEvent(EVENT_SECOND, 11s);
    }

protected:
    void ExecuteEvent(uint32 eventId) override
    {
        if (eventId == EVENT_FIRST)
        {
            DoCastVictim(SPELL_LACERATING_BITE);
            events.Repeat(10s, 11s);
            return;
        }

        AimAtVictim(SPELL_CRUSHING_SWIPE);
        Warn(8.0f, 2s);
        events.Repeat(15s);
    }
};

// 73184 - Starved Yeti: rolls through the arena
struct npc_soo_arena_yeti : public ArenaBeastAI
{
    npc_soo_arena_yeti(Creature* creature) : ArenaBeastAI(creature, YetiLanding) { }

    void Reset() override
    {
        ArenaBeastAI::Reset();
        _isRolling = false;
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_FIRST, 1s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (_isRolling && me->IsInCombat())
            scheduler.Update(diff);
        else
            ArenaBeastAI::UpdateAI(diff);
    }

protected:
    void ExecuteEvent(uint32 /*eventId*/) override
    {
        PrepareToRoll();
        events.Repeat(16s);
    }

private:
    enum YetiSpells : uint32
    {
        SPELL_WRECKING_BALL         = 147952,
        SPELL_WRECKING_BALL_HIT     = 148143,
        SPELL_WRECKING_BALL_BREAK   = 147906
    };

    // The line it is going to take is shown for three seconds.
    void PrepareToRoll()
    {
        Player* target = PickFarFighter(me, ArenaCenter, ArenaRadius);
        if (!target)
            return;

        _isRolling = true;
        me->GetMotionMaster()->Clear();
        me->StopMoving();
        FaceNow(me, target);
        DoCastSelf(SPELL_WRECKING_BALL);
        Position const from = me->GetPosition();
        float const angle = me->GetOrientation();
        float length = 8.0f;
        while (length < 70.0f && PointFrom(from, length + 8.0f, angle).GetExactDist2d(ArenaCenter) < 85.0f)
            length += 8.0f;
        for (float step = 8.0f; step <= length; step += 8.0f)
            PlaceMark(me, PointFrom(from, step, angle), 5s, SPELL_WRECKING_BALL_LINE);

        scheduler.Schedule(3200ms, [this, from, angle, length](TaskContext /*context*/)
        {
            Position const goal = PointFrom(from, length, angle);
            me->GetMotionMaster()->MoveCharge(goal.GetPositionX(), goal.GetPositionY(), goal.GetPositionZ(), 30.0f);
            _hit.clear();
            Roll(uint32(length / 30.0f * 5.0f) + 1);
        });
    }

    void Roll(uint32 steps)
    {
        for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), 6.0f))
            if (_hit.insert(player->GetGUID()).second)
            {
                StrikeSparing(me, player, SPELL_WRECKING_BALL_HIT, 25);
                if (player->IsAlive() && !IsBot(player))
                    player->KnockbackFrom(me->GetPositionX(), me->GetPositionY(), 15.0f, 9.0f);
            }

        scheduler.Schedule(200ms, [this, steps](TaskContext /*context*/)
        {
            if (steps)
            {
                Roll(steps - 1);
                return;
            }

            DoCastSelf(SPELL_WRECKING_BALL_BREAK, true);
            _isRolling = false;
            if (Unit* victim = me->GetVictim())
                me->GetMotionMaster()->MoveChase(victim);
        });
    }

    bool _isRolling = false;
    GuidUnorderedSet _hit;
};

// 72372 - Riding Raptor, 73188 - Captive Cave Bat, 73193 - Hatchling, 73196 - Tiger, 73223 - Pterrordax: whoever is in
// a cage is scenery. The bats above the arena are free.
struct npc_soo_caged_beast : public ScriptedAI
{
    npc_soo_caged_beast(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        if (me->GetEntry() == NPC_CAVE_BAT && me->GetHomePosition().GetExactDist2d(ArenaCenter) < 80.0f)
            return;

        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
    }
};

// ------------------------------------------------------------- the hall of the pipes

// Blackfuse's people. Those on the platform wait until their leader brings them through the pipe.
struct PipePackAI : public UnderholdAI
{
    PipePackAI(Creature* creature) : UnderholdAI(creature) { }

    void Reset() override
    {
        UnderholdAI::Reset();
        if (!IsOnPlatform())
            return;

        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_PACIFIED);
    }

    void DoAction(int32 action) override
    {
        if (action < ACTION_COME_THROUGH_PIPE || action >= ACTION_COME_THROUGH_PIPE + int32(std::size(HallPosts))
            || !IsOnPlatform())
            return;

        Position const& post = HallPosts[action - ACTION_COME_THROUGH_PIPE];
        me->SetHomePosition(post);
        me->NearTeleportTo(post.GetPositionX(), post.GetPositionY(), post.GetPositionZ(), post.GetOrientation());
        scheduler.Schedule(2s, [this](TaskContext /*context*/)
        {
            me->RemoveUnitFlag(UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_PACIFIED);
            me->SetReactState(REACT_AGGRESSIVE);
            if (Player* target = PickFighter(me->GetMap(), HallArrival, HallRadius))
                AttackStart(target);
        });
    }

protected:
    bool IsOnPlatform() const { return me->GetHomePosition().GetPositionX() > PlatformEdge; }

    // The fight for the hall is over: whoever is new on the platform would stand in the way of Blackfuse's fight.
    void WhileWaiting() override
    {
        if (IsOnPlatform() && instance && instance->GetData(DATA_SIEGECRAFTER_PRE_EVENT) == DONE)
            me->DespawnOrUnsummon();
    }
};

// Goro'dan and Shanna Sparkfizz: they come with everybody around them when the leader before them is dead.
struct PipeLeaderAI : public PipePackAI
{
    PipeLeaderAI(Creature* creature, uint32 predecessor, uint8 text) : PipePackAI(creature), _predecessor(predecessor),
        _text(text)
    {
        MakeSteadfast(me);
        me->setActive(true);
    }

protected:
    void WhileWaiting() override
    {
        PipePackAI::WhileWaiting();
        if (!instance || !IsOnPlatform() || instance->GetData(DATA_SIEGECRAFTER_PRE_EVENT) == DONE)
            return;

        Creature* predecessor = FindCreature(instance, _predecessor);
        if ((predecessor && predecessor->IsAlive()) || instance->GetBossState(DATA_THOK) != DONE
            || GetFighters(me->GetMap(), HallArrival, HallRadius).empty())
            return;

        std::list<Creature*> pack;
        for (uint32 entry : { uint32(NPC_BLACKFUSE_KORKRON_OVERSEER), uint32(NPC_BLACKFUSE_SELLSWORD),
            uint32(NPC_BLACKFUSE_ENGINEER) })
            me->GetCreatureListWithEntryInGrid(pack, entry, 35.0f);

        std::size_t post = 1;
        for (Creature* member : pack)
            if (member->IsAlive() && member->GetHomePosition().GetPositionX() > PlatformEdge)
                SendAction(member, ACTION_COME_THROUGH_PIPE + int32(post++ % std::size(HallPosts)));

        PilotSays(_text);
        DoAction(ACTION_COME_THROUGH_PIPE);
    }

    void PilotSays(uint8 text)
    {
        if (Creature* pilot = FindCreature(instance, DATA_SIEGECRAFTER_VEHICLE))
            DCPandaria::SayIfText(pilot, text);
    }

private:
    uint32 _predecessor;
    uint8 _text;
};

// 72981 - Aggron
struct npc_soo_aggron : public PipePackAI
{
    npc_soo_aggron(Creature* creature) : PipePackAI(creature)
    {
        MakeSteadfast(me);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_FIRST, 5500ms);
        events.ScheduleEvent(EVENT_SECOND, 10500ms);
    }

protected:
    void ExecuteEvent(uint32 eventId) override
    {
        if (eventId == EVENT_FIRST)
        {
            RelieveTank(me, SPELL_OBLITERATING_STRIKE, 3, 60.0f);
            DoCastVictim(SPELL_OBLITERATING_STRIKE);
            events.Repeat(6s, 8s);
            return;
        }

        Warn(0.0f, 3s);
        DoCastSelf(SPELL_VIVISECTION);
        events.Repeat(13s);
    }
};

// 73098 - Kor'kron Overseer
struct npc_soo_blackfuse_overseer : public PipePackAI
{
    npc_soo_blackfuse_overseer(Creature* creature) : PipePackAI(creature)
    {
        MakeSteadfast(me);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_FIRST, 7s);
    }

protected:
    void ExecuteEvent(uint32 /*eventId*/) override
    {
        RelieveTank(me, SPELL_OBLITERATING_STRIKE, 3, 60.0f);
        DoCastVictim(SPELL_OBLITERATING_STRIKE);
        events.Repeat(9s, 14s);
    }
};

// 73091 - Blackfuse Sellsword
struct npc_soo_blackfuse_sellsword : public PipePackAI
{
    npc_soo_blackfuse_sellsword(Creature* creature) : PipePackAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_FIRST, 7500ms, 11s);
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        PipePackAI::OnSpellCast(spell);
        if (spell->Id == SpellFor(me, SPELL_ENVENOMED_SHADOWSTEP))
            events.ScheduleEvent(EVENT_FOLLOW_UP, 500ms);
    }

protected:
    void ExecuteEvent(uint32 eventId) override
    {
        if (eventId == EVENT_FOLLOW_UP)
        {
            DoCastSelf(SPELL_FAN_OF_KNIVES);
            return;
        }

        if (Player* target = PickOther(me, 45.0f))
            DoCast(target, SPELL_ENVENOMED_SHADOWSTEP);
        events.Repeat(12s);
    }
};

// 73095 - Blackfuse Engineer
struct npc_soo_blackfuse_engineer : public PipePackAI
{
    npc_soo_blackfuse_engineer(Creature* creature) : PipePackAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_FIRST, 1s);
        events.ScheduleEvent(EVENT_SECOND, 5s, 15s);
        events.ScheduleEvent(EVENT_THIRD, 11s, 20s);
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        PipePackAI::OnSpellCast(spell);
        if (spell->Id != SpellFor(me, SPELL_ADRENALINE_BOMB))
            return;

        // In the ring of the bomb Blackfuse's people hit harder and faster. Only a player pulls them out of it.
        if (Creature* comrade = me->GetMap()->GetCreature(_bombGoal))
            if (Creature* bomb = PlaceMark(me, comrade->GetPosition(), IsRaidOfBots(me->GetMap()) ? 10s : 25s,
                VISUAL_FLAMES))
                Pulse(bomb, 1s, [](Unit* mark)
                {
                    for (uint32 entry : PipePack)
                    {
                        std::list<Creature*> creatures;
                        mark->GetCreatureListWithEntryInGrid(creatures, entry, 8.0f);
                        for (Creature* creature : creatures)
                            if (creature->IsAlive())
                                HoldAura(creature, creature, SPELL_ADRENALINE_RUSH, 1500ms);
                    }
                    return true;
                });
    }

protected:
    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_FIRST:
                if (Player* target = PickOther(me, 10.0f))
                    DoCast(target, SPELL_THROW_DYNAMITE);
                events.Repeat(4500ms);
                break;
            case EVENT_SECOND:
                if (Creature* comrade = FindWeakest())
                    DoCast(comrade, SPELL_HEALING_SPRAY);
                events.Repeat(18s);
                break;
            case EVENT_THIRD:
                if (Creature* comrade = FindWeakest())
                {
                    _bombGoal = comrade->GetGUID();
                    DoCast(comrade, SPELL_ADRENALINE_BOMB);
                }
                events.Repeat(12s);
                break;
            default:
                break;
        }
    }

private:
    Creature* FindWeakest() const
    {
        Creature* weakest = nullptr;
        for (uint32 entry : PipePack)
        {
            std::list<Creature*> creatures;
            me->GetCreatureListWithEntryInGrid(creatures, entry, 40.0f);
            for (Creature* creature : creatures)
                if (creature->IsAlive() && creature->IsInCombat()
                    && (!weakest || creature->GetHealthPct() < weakest->GetHealthPct()))
                    weakest = creature;
        }

        return weakest;
    }

    ObjectGuid _bombGoal;
};

// 72964 - Goro'dan
struct npc_soo_gorodan : public PipeLeaderAI
{
    npc_soo_gorodan(Creature* creature) : PipeLeaderAI(creature, DATA_AGGRON, SAY_PILOT_GORODAN) { }

    void Reset() override
    {
        PipeLeaderAI::Reset();
        me->GetThreatMgr().ClearFixate();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        DCPandaria::SayIfText(me, SAY_GORODAN_AGGRO);
        events.ScheduleEvent(EVENT_FIRST, 5s);
        events.ScheduleEvent(EVENT_SECOND, 10s);
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        PipeLeaderAI::OnSpellCast(spell);
        if (spell->Id == SpellFor(me, SPELL_DRILL_CHARGE))
            if (Player* target = ObjectAccessor::GetPlayer(*me, _chargeGoal))
                LeaveDrillTrack(target->GetPosition());
    }

protected:
    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_FIRST:
                if (Player* target = PickOther(me, 45.0f))
                {
                    _chargeGoal = target->GetGUID();
                    DoCast(target, SPELL_DRILL_CHARGE);
                }
                events.Repeat(8s);
                break;
            case EVENT_SECOND:
                if (Player* target = PickOther(me, 45.0f))
                    StartStorm(target);
                events.Repeat(19s);
                break;
            case EVENT_FOLLOW_UP:
                me->GetThreatMgr().ClearFixate();
                break;
            default:
                break;
        }
    }

private:
    // For five seconds the ground on his way throws up whoever touches it.
    void LeaveDrillTrack(Position const& goal)
    {
        Position const from = me->GetPosition();
        float const length = from.GetExactDist2d(goal);
        float const angle = from.GetAngle(&goal);
        for (float step = 0.0f; step <= length; step += 6.0f)
            if (Creature* mark = PlaceMark(me, PointFrom(from, step, angle), 5s, SPELL_DRILL_TRACK))
                if (DynamicObject* track = mark->GetDynObject(SpellFor(me, SPELL_DRILL_TRACK)))
                    track->SetDuration(5 * IN_MILLISECONDS);

        _drilled.clear();
        scheduler.Schedule(250ms, [this, from, angle, length](TaskContext context)
        {
            for (Player* player : GetFighters(me->GetMap(), from, length + 4.0f))
                if (DistanceToRay(from, angle, player->GetPosition()) < 4.0f
                    && _drilled.insert(player->GetGUID()).second)
                {
                    StrikeSparing(me, player, SPELL_DRILL_CHARGE_HIT, 25);
                    if (player->IsAlive() && !IsBot(player))
                        player->KnockbackFrom(from.GetPositionX(), from.GetPositionY(), 8.0f, 10.0f);
                }
            if (context.GetRepeatCounter() < 19)
                context.Repeat(250ms);
        });
    }

    // He runs slowly after one player, and everybody near him is cut.
    void StartStorm(Player* target)
    {
        if (!HoldAura(me, me, SPELL_DRILLSTORM, 15s))
            return;

        me->GetThreatMgr().AddThreat(target, 1.0f, nullptr, true, true);
        me->GetThreatMgr().FixateTarget(target);
        events.RescheduleEvent(EVENT_FIRST, 15500ms);
        events.ScheduleEvent(EVENT_FOLLOW_UP, 15s);
    }

    ObjectGuid _chargeGoal;
    GuidUnorderedSet _drilled;
};

// 72986 - Shanna Sparkfizz: she stays in one place and leads a laser over the floor. The laser is that of Blackfuse's
// fight (boss_siegecrafter_blackfuse_dc.cpp).
struct npc_soo_shanna_sparkfizz : public PipeLeaderAI
{
    npc_soo_shanna_sparkfizz(Creature* creature) : PipeLeaderAI(creature, DATA_GORODAN, SAY_PILOT_SHANNA),
        _lasers(creature)
    {
        me->SetCombatMovement(false);
    }

    void Reset() override
    {
        PipeLeaderAI::Reset();
        _lasers.DespawnAll();
        SetBeam(me, ObjectGuid::Empty, 0);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_FIRST, 2s);
    }

    void JustSummoned(Creature* summon) override
    {
        _lasers.Summon(summon);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _lasers.DespawnAll();
        SetBeam(me, ObjectGuid::Empty, 0);
        if (!instance)
            return;

        PilotSays(SAY_PILOT_ALL_DEAD);
        instance->SetData(DATA_SIEGECRAFTER_PRE_EVENT, DONE);
    }

protected:
    void ExecuteEvent(uint32 /*eventId*/) override
    {
        Player* target = PickFighter(me->GetMap(), me->GetPosition(), 60.0f, [](Player* player)
        {
            return player->HasCasterSpec();
        });
        if (!target)
            target = PickOther(me, 60.0f);
        if (target)
            if (Creature* spot = me->SummonCreature(NPC_LASER_SPOT, target->GetPosition(), TEMPSUMMON_TIMED_DESPAWN,
                18 * IN_MILLISECONDS))
                spot->AI()->SetGUID(target->GetGUID());
        events.Repeat(20s);
    }

private:
    SummonList _lasers;
};

// ------------------------------------------------------------- spells

// 146053 - Fire Storm, 146167 - Umbral Tempest, 146223 - Scorched Earth, 146975 - Acid Spray, 148572 - Shredding Blast:
// they choose the targets of the spell that does the damage
class spell_soo_underhold_selector : public SpellScript
{
    PrepareSpellScript(spell_soo_underhold_selector);

    // Two players who both get a missile stand so far apart that neither is hit by the other's.
    void Spread(std::list<WorldObject*>& targets)
    {
        if (GetSpellInfo()->Id != SpellFor(GetCaster(), SPELL_ACID_SPRAY))
            return;

        std::size_t const most = GetCaster()->GetMap()->Is25ManRaid() ? 10 : 5;
        std::vector<WorldObject*> all(targets.begin(), targets.end());
        Acore::Containers::RandomShuffle(all);
        targets.clear();
        for (WorldObject* target : all)
        {
            bool const isApart = std::none_of(targets.begin(), targets.end(), [target](WorldObject* other)
            {
                return other->GetExactDist2d(target) < 9.0f;
            });
            if (isApart)
                targets.push_back(target);
            if (targets.size() >= most)
                break;
        }
    }

    void Relay(SpellEffIndex /*effIndex*/)
    {
        if (Unit* target = GetHitUnit())
            GetCaster()->CastSpell(target, uint32(GetSpellInfo()->Effects[EFFECT_0].CalcValue()), true);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_soo_underhold_selector::Spread, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENEMY);
        OnEffectHitTarget += SpellEffectFn(spell_soo_underhold_selector::Relay, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// Blows a player walks out of, interrupts or prevents: bots do not, a part of their health is enough
class spell_soo_underhold_blow : public SpellScript
{
    PrepareSpellScript(spell_soo_underhold_blow);

    void Spare()
    {
        Unit* target = GetHitUnit();
        if (!target || !IsBot(target) || GetHitDamage() <= 0)
            return;

        int32 share = BotShare(GetCaster(), GetSpellInfo()->Id);
        if (share >= 25 && IsTank(target))
            share = 50;
        SetHitDamage(SpareBot(target, GetHitDamage(), share));
    }

    void Register() override
    {
        OnHit += SpellHitFn(spell_soo_underhold_blow::Spare);
    }
};

// 145999 - Deteriorate, 146927 - Rend, 148576 - Shredding Blast: the damage over time. Players dispel it, change the
// tank or leave the place.
class spell_soo_underhold_bleed : public AuraScript
{
    PrepareAuraScript(spell_soo_underhold_bleed);

    void Spare(AuraEffect const* /*aurEff*/, int32& amount, bool& /*canBeRecalculated*/)
    {
        Unit* target = GetUnitOwner();
        if (!target)
            return;

        // Rend ticks every three seconds, the two others every second.
        if (GetId() == SpellFor(target, SPELL_REND))
            amount = SpareBot(target, amount, 12);
        else
            amount = SpareBot(target, amount, GetId() == SpellFor(target, SPELL_DETERIORATE) ? 8 : 4);
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_soo_underhold_bleed::Spare, EFFECT_ALL,
            SPELL_AURA_PERIODIC_DAMAGE);
    }
};

// 145937 - Skullsplitter's Rage: only those that fight
class spell_soo_skullsplitter_rage : public SpellScript
{
    PrepareSpellScript(spell_soo_skullsplitter_rage);

    void KeepFighters(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject* target)
        {
            Creature const* creature = target->ToCreature();
            return !creature || !creature->IsAlive()
                || (creature->GetEntry() != NPC_KORKRON_SKULL_SPLITTER && !creature->IsInCombat());
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_soo_skullsplitter_rage::KeepFighters,
            EFFECT_ALL, TARGET_UNIT_SRC_AREA_ALLY);
    }
};

// 148741 - Strength in Numbers: only Iron Sentinels
class spell_soo_strength_in_numbers : public SpellScript
{
    PrepareSpellScript(spell_soo_strength_in_numbers);

    void KeepSentinels(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject* target)
        {
            return target->GetEntry() != NPC_KORKRON_IRON_SENTINEL && target->GetEntry() != NPC_IRON_SENTINEL_2;
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_soo_strength_in_numbers::KeepSentinels,
            EFFECT_ALL, TARGET_UNIT_SRC_AREA_ALLY);
    }
};

void AddSC_soo_underhold_dc()
{
    RegisterSoOCreatureAI(npc_soo_blood_axe);
    RegisterSoOCreatureAI(npc_soo_korkron_gunner);
    RegisterSoOCreatureAI(npc_soo_dark_farseer);
    RegisterSoOCreatureAI(npc_soo_korkron_war_wolf);
    RegisterSoOCreatureAI(npc_soo_skullsplitter);
    RegisterSoOCreatureAI(npc_soo_corrupted_skullsplitter);
    RegisterSoOCreatureAI(npc_soo_annihilator);
    RegisterSoOCreatureAI(npc_soo_iron_scorpion);
    RegisterSoOCreatureAI(npc_soo_talking_gunner);
    RegisterSoOCreatureAI(npc_soo_iron_sentinel);
    RegisterSoOCreatureAI(npc_soo_war_master_kragg);
    RegisterSoOCreatureAI(npc_soo_thresher_turret);
    RegisterSoOCreatureAI(npc_soo_storeroom_guard);
    RegisterSoOCreatureAI(npc_soo_arcweaver_reinforcement);
    RegisterSoOCreatureAI(npc_soo_brute_reinforcement);
    RegisterSoOCreatureAI(npc_soo_arena_jailer);
    RegisterSoOCreatureAI(npc_soo_arena_mushan);
    RegisterSoOCreatureAI(npc_soo_arena_yeti);
    RegisterSoOCreatureAI(npc_soo_caged_beast);
    RegisterSoOCreatureAI(npc_soo_aggron);
    RegisterSoOCreatureAI(npc_soo_blackfuse_overseer);
    RegisterSoOCreatureAI(npc_soo_blackfuse_sellsword);
    RegisterSoOCreatureAI(npc_soo_blackfuse_engineer);
    RegisterSoOCreatureAI(npc_soo_gorodan);
    RegisterSoOCreatureAI(npc_soo_shanna_sparkfizz);

    RegisterSpellScript(spell_soo_underhold_selector);
    RegisterSpellScript(spell_soo_underhold_blow);
    RegisterSpellScript(spell_soo_underhold_bleed);
    RegisterSpellScript(spell_soo_skullsplitter_rage);
    RegisterSpellScript(spell_soo_strength_in_numbers);
}
