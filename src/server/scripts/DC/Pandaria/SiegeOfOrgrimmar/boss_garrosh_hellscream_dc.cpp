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
 * Siege of Orgrimmar - Garrosh Hellscream
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/SiegeOfOrgrimmar/boss_garrosh_hellscream.cpp and siege_of_orgrimmar.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   boss_soo_garrosh                   creature 71865
 *   npc_soo_garrosh_guard              creatures 71979, 71983 (Warbringer, Wolf Rider)
 *   npc_soo_garrosh_engineer           creature 71984
 *   npc_soo_garrosh_iron_star          creature 71985
 *   npc_soo_garrosh_weapon             creatures 72154, 72198
 *   npc_soo_garrosh_embodied           creatures 72236, 72237, 72238
 *   npc_soo_garrosh_minion             creature 72272
 *   npc_soo_garrosh_heart              creatures 72215, 72228
 *   npc_soo_garrosh_sha_vortex         creature 72239 (brings lost players out of the realms)
 *   npc_soo_garrosh_fleet_cannon       creature 73258 (brings players back from Stormwind)
 *   npc_soo_garrosh_unstable_star      creature 73059
 *   npc_soo_garrosh_thrall             creature 73483 (the scene before the fight)
 *   spell_soo_garrosh_*                see PORT_NOTES_4.md
 *
 * Phase one: weapons that spoil the ground, reinforcements, iron stars. At 10 % he turns to the Heart of Y'Shaarj.
 * Phase two: every three and a half minutes the raid is drawn into a realm of the Heart for a minute. There he gathers
 * energy as long as his minions live; the energy strengthens his spells one after the other. At 10 % he turns to the
 * Heart again. Phase three: all his spells are strengthened. On heroic he takes the raid into his dream of a burning
 * Stormwind at the end of it.
 *
 * DC deltas vs LoA:
 *   * The fight ends only when nobody is left in the chamber and where he is. He never evades out of a realm.
 *   * The realms are places of the map; everybody is taken there and back by the script, without the leap to the Heart
 *     and without an own phase. In the Red Crane the raid arrives on the ground (LoA: a fall of 40 yards).
 *   * Whoever is lost in a realm or in Stormwind while no fight runs is brought back to the chamber.
 *   * The energy is counted by the script; the beam between him and the heart is a picture.
 *   * The ground around a weapon is drawn as wide as at full health, also when it has shrunk with the weapon.
 *   * His health in phase two is 160 % of that of phase one, as in LoA (MoP: aura 133, which this client lacks).
 *   * Desecrated ground hurts once a second, however many weapons somebody stands at.
 *   * Touch of Y'Shaarj is a stock charm for up to a minute (bots 20 seconds). It ends at 20 % health, nobody dies in
 *     it, only charmed players spread it (bots do not) and never to more than half of the raid.
 *   * Bots walk out of the fires of Stormwind only. They lose a part of their health, and pick up Courage, Faith and
 *     Hope without a step. Gripping Despair lets a second tank take over in a raid with bots.
 *   * Malice: bots count as standing with the marked player.
 *   * The fleet's bombs, Crushing Fear, Malice and the gifts of the minions are placed by the script.
 *   * No heirloom weapons, no videos, no achievement counters.
 */

#include "Containers.h"
#include "EventMap.h"
#include "MoveSplineInit.h"
#include "PassiveAI.h"
#include "PlayerMovementMgr.h"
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
enum GarroshSpells
{
    // Phase one
    SPELL_DESECRATE                 = 144748,
    SPELL_DESECRATE_EMPOWERED       = 144749,
    SPELL_DESECRATED                = 144762,
    SPELL_DESECRATED_EMPOWERED      = 144817,
    SPELL_WEAPON_GROUND             = 144760,       // look
    SPELL_WEAPON_GROUND_EMPOWERED   = 144818,       // look
    SPELL_HELLSCREAMS_WARSONG       = 144821,

    // The reinforcements
    SPELL_HAMSTRING                 = 144582,
    SPELL_ANCESTRAL_CHAIN_HEAL      = 144583,
    SPELL_CHAIN_LIGHTNING           = 144584,
    SPELL_FURY                      = 144588,
    SPELL_POWER_IRON_STAR           = 144616,
    SPELL_IRON_STAR_IMPACT          = 144650,
    SPELL_IRON_STAR_IMPACT_KORKRON  = 144653,
    SPELL_EXPLODING_IRON_STAR       = 144798,
    SPELL_BLOOD_FRENZIED            = 147300,
    SPELL_WEAK_MINDED               = 145331,

    // At the Heart of Y'Shaarj
    SPELL_THROW_AXE_AT_HEART        = 145235,
    SPELL_TRANSITION_VISUAL         = 144852,
    SPELL_PHASE_TWO_TRANSFORM       = 144842,
    SPELL_TRANSITION_VISUAL_THIRD   = 145222,
    SPELL_PHASE_THREE_TRANSFORM     = 145246,
    SPELL_PHASE_THREE_POWER         = 145598,

    // The realms
    SPELL_YSHAARJS_PROTECTION       = 144945,
    SPELL_REALM_OF_YSHAARJ          = 144954,
    SPELL_ABSORB_ENERGY             = 144946,       // look: the beam
    SPELL_ANNIHILATE                = 144969,
    SPELL_COSMETIC_CHANNEL          = 145431,
    SPELL_EMBODIED_DESPAIR          = 145276,
    SPELL_EMBODIED_DOUBT            = 149347,
    SPELL_ULTIMATE_DESPAIR          = 147341,
    SPELL_CRUSHING_FEAR_MISSILE     = 147320,
    SPELL_CRUSHING_FEAR             = 147324,
    SPELL_GIFT_GROUND               = 148982,       // look: the area of Courage
    SPELL_COURAGE                   = 148983,
    SPELL_FAITH                     = 148994,
    SPELL_HOPE                      = 149004,

    // Phases two and three
    SPELL_WHIRLING_CORRUPTION       = 144985,
    SPELL_WHIRLING_EMPOWERED        = 145037,
    SPELL_WHIRLING_MISSILE          = 145023,
    SPELL_TOUCH_OF_YSHAARJ          = 145071,
    SPELL_TOUCH_EMPOWERED           = 145175,
    SPELL_TOUCH_SPREAD              = 145599,
    SPELL_GRIPPING_DESPAIR          = 145183,
    SPELL_GRIPPING_EMPOWERED        = 145195,
    SPELL_EXPLOSIVE_DESPAIR         = 145199,
    SPELL_EXPLOSIVE_DESPAIR_DEBUFF  = 145213,
    SPELL_EMPOWERED                 = 145050,
    SPELL_EMPOWERING_CORRUPTION     = 149536,
    SPELL_POWER_DESECRATE           = 145829,
    SPELL_POWER_GRIPPING            = 145831,
    SPELL_POWER_TOUCH               = 145832,
    SPELL_POWER_WHIRLING            = 145833,

    // Phase four
    SPELL_PHASE_FOUR_TRANSFORM      = 146987,
    SPELL_GARROSH_WEAK_MINDED       = 148440,
    SPELL_MALICE                    = 147209,
    SPELL_MALICIOUS_BLAST           = 147235,
    SPELL_MALICIOUS_EXPLOSION       = 147733,
    SPELL_CALL_BOMBARDMENT          = 147120,
    SPELL_BOMBARDMENT               = 147133,
    SPELL_BOMBARDMENT_FIRE          = 147135,
    SPELL_NAPALM                    = 147136,
    SPELL_FIRE_UNSTABLE_STAR        = 147047,
    SPELL_MANIFEST_RAGE             = 147011,
    SPELL_IRON_STAR_FIXATE          = 147665,
    SPELL_IRON_STAR_EXPLOSION       = 147173,
    SPELL_IRON_STAR_STUN            = 147177,

    // The scene before the fight
    SPELL_CALL_OF_THE_ELEMENTS      = 147815,
    SPELL_ATTACK_THRALL             = 147831,
    SPELL_EXHAUSTED                 = 147861,
    SPELL_ATTACK_GARROSH            = 147892,

    // Stock: Consuming Madness, a charm of any length without other effects. MoP's Touch has it as its fourth effect.
    SPELL_STOCK_CHARM               = 37749
};

enum GarroshTexts
{
    TEXT_AGGRO                      = 0,
    TEXT_ENGINEERS,
    TEXT_WARSONG,
    TEXT_FARSEERS,
    TEXT_TO_SECOND,
    TEXT_SECOND,
    TEXT_REALM,
    TEXT_WHIRLING_YELL,
    TEXT_WHIRLING,
    TEXT_WHIRLING_EMPOWERED,
    TEXT_WHIRLING_EMPOWERED_YELL,
    TEXT_TO_THIRD,
    TEXT_SCENE_HONOR,
    TEXT_SCENE_TRUE_HORDE,
    TEXT_SCENE_NO_ORC,
    TEXT_SCENE_FOOL,
    TEXT_SCENE_REAL_WARCHIEF,
    TEXT_TO_FOURTH,
    TEXT_FOURTH,
    TEXT_MALICE,
    TEXT_BOMBARDMENT_YELL,
    TEXT_IRON_STAR,
    TEXT_BOMBARDMENT,
    TEXT_MANIFEST_RAGE,

    TEXT_THRALL_PLEA                = 0,
    TEXT_THRALL_ELEMENTS,
    TEXT_THRALL_NOT_ALONE
};

// Of his fight: they rest while he casts, in a realm and between the phases.
enum GarroshEvents
{
    EVENT_DESECRATE                 = 1,
    EVENT_WARSONG,
    EVENT_ENGINEERS,
    EVENT_WOLF_RIDER,
    EVENT_WARBRINGERS,
    EVENT_WHIRLING,
    EVENT_TOUCH,
    EVENT_GRIPPING,
    EVENT_MALICE,
    EVENT_BOMBARDMENT,
    EVENT_MANIFEST_RAGE
};

// They run on, whatever he does.
enum GarroshScenes
{
    SCENE_CLOSE_DOORS               = 1,
    SCENE_AT_HEART,
    SCENE_THROW_AXE,
    SCENE_HEART_CHANNELS,
    SCENE_TRANSFORMED,
    SCENE_FIGHT_AGAIN,
    SCENE_REALM_CALLS,
    SCENE_REALM_ENTER,
    SCENE_REALM_SHIELD,
    SCENE_REALM_ENERGY,
    SCENE_REALM_FEAR,
    SCENE_REALM_FEAR_LANDS,
    SCENE_REALM_ANNIHILATE,
    SCENE_REALM_LEAVE,
    SCENE_WHIRLING_MISSILE,
    SCENE_FOURTH_SPEAK,
    SCENE_FOURTH_ENTER,
    SCENE_FOURTH_FIGHT,
    SCENE_FOURTH_ENERGY,
    SCENE_MALICE_TICK,
    SCENE_BOMBS,
    SCENE_CLUMP_CHECK,
    SCENE_RAGE,
    SCENE_STUN_ENDS
};

// Between the creatures of this file.
enum GarroshActions
{
    ACTION_ROLL_STAR                = 50,       // to an iron star
    ACTION_JOIN_FIGHT,                          // to a guard
    ACTION_STAR_HITS                            // to Garrosh
};

enum GarroshStage : uint8
{
    STAGE_FIRST                     = 1,
    STAGE_SECOND,
    STAGE_THIRD,
    STAGE_FOURTH
};

enum GarroshPoints
{
    POINT_HEART                     = 1,
    POINT_SCENE,
    POINT_GUARD_GATE,
    POINT_GUARD_HEART,
    POINT_ENGINEER,
    POINT_STAR_END
};

// The places of the fight. They lie on one map; one of them is right below the chamber.
enum GarroshPlace : uint8
{
    PLACE_CHAMBER,
    PLACE_SERPENT,
    PLACE_SPRING,
    PLACE_CRANE,
    PLACE_STORMWIND,
    PLACE_COUNT
};

struct PlaceInfo
{
    Position Center;
    float Radius;
    float MinZ;
    float MaxZ;
    Position Garrosh;
    Position Arrival;
    uint32 Minion;
    uint32 Gift;                // what a fallen minion leaves behind
};

PlaceInfo const Places[PLACE_COUNT] =
{
    { { 1072.89f, -5639.42f, -317.38f, 0.0f }, 112.0f, -345.0f, -240.0f, { 1072.89f, -5639.42f, -317.38f, 3.12f },
        { 1072.89f, -5639.42f, -317.38f, 0.0f }, 0, 0 },
    // The Temple of the Jade Serpent: 144881, 15 Embodied Doubts
    { { 1100.0f, -5408.0f, -352.0f, 0.0f }, 118.0f, -400.0f, -320.0f, { 1105.85f, -5339.25f, -349.70f, 1.44f },
        { 1090.02f, -5478.10f, -355.15f, 1.44f }, NPC_EMBODIED_DOUBT, SPELL_FAITH },
    // The Terrace of Endless Spring: 144886, 32 Embodied Fears
    { { 950.0f, -5615.0f, -410.0f, 0.0f }, 200.0f, -470.0f, -385.0f, { 818.97f, -5603.12f, -397.70f, 6.12f },
        { 1084.44f, -5631.01f, -423.45f, 3.10f }, NPC_EMBODIED_FEAR, SPELL_COURAGE },
    // The Temple of the Red Crane: 144884 would set the raid on the ceiling of the hall; two Embodied Despairs
    { { 1055.0f, -5850.0f, -360.0f, 0.0f }, 90.0f, -400.0f, -300.0f, { 1056.72f, -5829.73f, -368.66f, 4.56f },
        { 1053.00f, -5854.00f, -368.20f, 4.58f }, NPC_EMBODIED_DESPAIR_GARROSH, SPELL_HOPE },
    // Stormwind burns: 146986
    { { -8495.0f, 1105.0f, 18.0f, 0.0f }, 170.0f, -40.0f, 90.0f, { -8499.52f, 1080.75f, 17.95f, 1.35f },
        { -8486.28f, 1143.59f, 17.94f, 4.50f }, 0, 0 }
};

Position const DoubtPlaces[] =
{
    { 1071.90f, -5431.65f, -355.15f, 4.58f }, { 1114.69f, -5436.27f, -355.15f, 4.58f },
    { 1098.63f, -5397.41f, -349.76f, 4.58f }, { 1131.39f, -5363.80f, -350.56f, 4.58f },
    { 1073.66f, -5357.72f, -350.56f, 4.58f }
};

Position const FearPlaces[] =
{
    { 1050.52f, -5640.76f, -423.70f, 0.0f }, { 1053.43f, -5614.22f, -423.70f, 0.0f },
    { 1032.36f, -5625.66f, -423.97f, 0.0f }, { 1011.95f, -5623.40f, -423.96f, 0.0f },
    {  977.96f, -5619.63f, -416.90f, 0.0f }, {  932.32f, -5615.01f, -416.65f, 0.0f },
    {  847.36f, -5582.81f, -398.02f, 0.0f }, {  842.55f, -5628.58f, -398.02f, 0.0f }
};

Position const DespairPlaces[] =
{
    { 1067.10f, -5877.11f, -360.35f, 1.73f }, { 1036.59f, -5873.62f, -360.35f, 1.13f }
};

// The first three come through the south western door, the others through the south eastern one.
Position const WarbringerPlaces[] =
{
    { 997.77f, -5567.39f, -310.48f, 0.54f }, { 997.23f, -5561.72f, -309.81f, 6.11f },
    { 997.14f, -5554.83f, -309.33f, 5.47f }, { 980.55f, -5706.04f, -308.92f, 5.76f },
    { 982.08f, -5699.49f, -309.42f, 6.23f }, { 983.45f, -5692.31f, -309.77f, 6.03f }
};

Position const WolfRiderPlaces[] =
{
    { 997.41f, -5561.68f, -309.98f, 6.15f }, { 981.11f, -5699.22f, -308.89f, 6.23f }
};

Position const EngineerPlaces[] =
{
    { 1060.98f, -5761.37f, -304.48f, 1.47f }, { 1085.09f, -5520.41f, -304.35f, 4.67f }
};

Position const IronStarPlaces[] =
{
    { 1059.92f, -5520.20f, -317.57f, 4.65f }, { 1086.87f, -5755.29f, -317.57f, 1.43f }
};

// The guards run in along this angle, then to the side of the Heart that is nearer.
float const GuardAngle = 6.16f;
float const GuardWay = 45.0f;
Position const GuardGoals[] =
{
    { 1075.11f, -5616.70f, -317.68f, 0.0f }, { 1070.14f, -5662.05f, -317.68f, 0.0f }
};

Position const SceneGarrosh = { 1026.44f, -5634.30f, -317.68f, 6.17f };
Position const SceneThrall  = { 1033.76f, -5635.01f, -317.68f, 3.04f };

float const DesecratedRadius    = 20.0f;        // of a weapon with full health
float const StarWay             = 195.0f;
float const StarSpeed           = 23.0f;
float const StarWidth           = 8.5f;
float const NapalmRadius        = 6.0f;
Milliseconds const RealmTime    = 60500ms;
Milliseconds const RealmCycle   = 208s;

// What nobody may keep when the fight is over.
uint32 const GarroshPlayerAuras[] =
{
    SPELL_STOCK_CHARM, SPELL_TOUCH_OF_YSHAARJ, SPELL_TOUCH_EMPOWERED, SPELL_DESECRATED, SPELL_DESECRATED_EMPOWERED,
    SPELL_REALM_OF_YSHAARJ, SPELL_COURAGE, SPELL_FAITH, SPELL_HOPE, SPELL_EMBODIED_DOUBT, SPELL_GRIPPING_DESPAIR,
    SPELL_GRIPPING_EMPOWERED, SPELL_EXPLOSIVE_DESPAIR_DEBUFF, SPELL_MALICE, SPELL_MALICIOUS_BLAST, SPELL_NAPALM,
    SPELL_IRON_STAR_FIXATE, SPELL_GARROSH_WEAK_MINDED
};

bool IsAt(GarroshPlace place, Position const& position)
{
    PlaceInfo const& info = Places[place];
    return position.GetPositionZ() >= info.MinZ && position.GetPositionZ() <= info.MaxZ
        && info.Center.GetExactDist2d(&position) <= info.Radius;
}

// Those who fight at the place. Whoever is charmed is not one of them.
std::vector<Player*> GetFightersAt(Map* map, GarroshPlace place)
{
    std::vector<Player*> fighters = GetFighters(map, Places[place].Center, Places[place].Radius);
    std::erase_if(fighters, [place](Player* player)
    {
        return player->IsCharmed() || !IsAt(place, player->GetPosition());
    });

    return fighters;
}

// A place around the goal on solid ground.
Position GetPlaceAround(Unit const* unit, Position const& goal, float minDistance, float maxDistance)
{
    Position place = PointFrom(goal, frand(minDistance, maxDistance), frand(0.0f, 2.0f * float(M_PI)));
    float z = place.GetPositionZ() + 2.0f;
    unit->UpdateGroundPositionZ(place.GetPositionX(), place.GetPositionY(), z);
    // No ground is known there, or it is that of another floor.
    if (std::abs(z - goal.GetPositionZ()) < 12.0f)
        place.m_positionZ = z;

    return place;
}

void Bring(Player* player, Position const& goal, float minDistance, float maxDistance)
{
    Position const place = GetPlaceAround(player, goal, minDistance, maxDistance);
    player->NearTeleportTo(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), goal.GetOrientation(),
        false, false, true);
}

bool IsFightRunning(InstanceScript const* instance)
{
    return instance->GetBossState(DATA_GARROSH_HELLSCREAM) == IN_PROGRESS;
}

struct boss_soo_garrosh : public SoOBossAI
{
    boss_soo_garrosh(Creature* creature) :
        SoOBossAI(creature, DATA_GARROSH_HELLSCREAM, Places[PLACE_CHAMBER].Center, Places[PLACE_CHAMBER].Radius) { }

    void Reset() override
    {
        if (!me->IsAlive())
            return;

        _Reset();
        _scene.Reset();
        _stage = STAGE_FIRST;
        _place = PLACE_CHAMBER;
        _lastRealm = PLACE_CHAMBER;
        _isPaused = false;
        _isUntouchable = false;
        _isShielded = false;
        _isWalking = false;
        _riderSide = 0;
        _realms = 0;
        _energy = 0;
        _energySteps = 0;
        _touches = 0;
        _bombardments = 0;
        _bombs = 0;
        _starChecks = 0;
        _rages = 0;
        _maliceTicks = 0;
        _malice.Clear();
        _touched.clear();
        _gifts.clear();
        _fears.clear();
        _napalm.clear();
        HideLook(me, SPELL_BOMBARDMENT_FIRE);

        me->SetStatPctModifier(UNIT_MOD_HEALTH, TOTAL_PCT, 1.0f);
        me->UpdateMaxHealth();
        me->SetFullHealth();
        SetEquipmentSlots(true);
        SetEnergy(me, 0);
        SetBeam(me, ObjectGuid::Empty, 0);
        me->SetControlled(false, UNIT_STATE_STUNNED);
        // Until Thrall has met him he starts no fight by himself.
        if (instance->GetData(DATA_GARROSH_PRE_EVENT) == DONE)
        {
            me->SetReactState(REACT_AGGRESSIVE);
            me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        }
        else
        {
            me->SetReactState(REACT_PASSIVE);
            me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        }
    }

    void JustEngagedWith(Unit* who) override
    {
        // He can lose sight of everybody for a moment when the raid is moved. That is no new fight.
        if (IsFightRunning(instance))
            return;

        BossAI::JustEngagedWith(who);
        if (!IsFightRunning(instance))
            return;

        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        Talk(TEXT_AGGRO);
        events.ScheduleEvent(EVENT_WARBRINGERS, 1s);
        events.ScheduleEvent(EVENT_DESECRATE, 10500ms);
        events.ScheduleEvent(EVENT_WARSONG, 12s);
        events.ScheduleEvent(EVENT_ENGINEERS, 15s);
        events.ScheduleEvent(EVENT_WOLF_RIDER, 60s);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        if (why != EVADE_REASON_OTHER && IsFightRunning(instance) && IsSomebodyLeft())
            return;

        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        CleanUp();
        // From a realm or from Stormwind there is no way home on foot.
        Position const home = me->GetHomePosition();
        if (me->GetExactDist(&home) > 5.0f)
            Move(home);

        BossAI::EnterEvadeMode(why);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        _scene.Reset();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        CleanUp();
        // The last breath of Y'Shaarj, for those who have the quest.
        me->SummonCreature(NPC_FADING_BREATH, GetPlaceAround(me, me->GetPosition(), 6.0f, 7.0f),
            TEMPSUMMON_TIMED_DESPAWN, 30 * MINUTE * IN_MILLISECONDS);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType type, SpellSchoolMask school) override
    {
        if (_isUntouchable)
            damage = 0;
        else if (damage >= me->GetHealth() && !CanDie())
            damage = me->GetHealth() - 1;

        SoOBossAI::DamageTaken(attacker, damage, type, school);
    }

    // Whatever a player walks out of or shares out takes at most a part of a bot's health.
    void DamageDealt(Unit* victim, uint32& damage, DamageEffectType type, SpellSchoolMask /*school*/) override
    {
        if (type == SPELL_DIRECT_DAMAGE)
            damage = uint32(SpareBot(victim, int32(damage), victim == me->GetVictim() ? 60 : 25));
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
        switch (summon->GetEntry())
        {
            case NPC_MINION_OF_YSHAARJ:
                summon->AddAura(SpellFor(me, SPELL_EMPOWERED), summon);
                DoZoneInCombat(summon);
                break;
            case NPC_MANIFESTATION_OF_RAGE:
                DoZoneInCombat(summon);
                break;
            default:
                break;
        }
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        if (!Places[_place].Minion || summon->GetEntry() != Places[_place].Minion)
            return;

        Gift gift;
        gift.Place = summon->GetPosition();
        if (Creature* mark = PlaceMark(me, gift.Place, RealmTime, SPELL_GIFT_GROUND))
            gift.Mark = mark->GetGUID();
        _gifts.push_back(gift);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == POINT_HEART && _isWalking)
            _scene.RescheduleEvent(SCENE_AT_HEART, 1ms);
    }

    // A charmed player has got hold of somebody else (145599).
    void SetGUID(ObjectGuid const& guid, int32 /*id*/) override
    {
        if (Player* player = ObjectAccessor::GetPlayer(*me, guid))
            if (!_isPaused && _place == PLACE_CHAMBER)
                Touch(player);
    }

    void DoAction(int32 action) override
    {
        // An iron star has gone off beside him.
        if (action != ACTION_STAR_HITS || _stage != STAGE_FOURTH || _isPaused)
            return;

        me->InterruptNonMeleeSpells(false);
        _scene.CancelEvent(SCENE_RAGE);
        events.CancelEvent(EVENT_MANIFEST_RAGE);
        if (_energy >= 100)
            GainEnergy(-_energy);

        // The stun of the spell (147177) may meet an immunity of the template.
        me->SetControlled(true, UNIT_STATE_STUNNED);
        _scene.RescheduleEvent(SCENE_STUN_ENDS, 5s);
    }

    // A bomb of the fleet has come down (147135). The spell shows the fire for as long.
    void BurnGround(Position const& place)
    {
        if (_place != PLACE_STORMWIND)
            return;

        _napalm.push_back({ place, 45 });
    }

    void UpdateAI(uint32 diff) override
    {
        _scene.Update(diff);
        while (uint32 const sceneId = _scene.ExecuteEvent())
            PlayScene(sceneId);

        if (!me->IsAlive())
            return;

        if (!IsFightRunning(instance))
        {
            WaitForBots(diff);
            // Whoever comes near him starts the fight.
            UpdateVictim();
            return;
        }

        if (IsEverybodyGone(diff))
        {
            EnterEvadeMode(EVADE_REASON_NO_HOSTILES);
            return;
        }

        _tickTimer += diff;
        if (_tickTimer >= 500)
        {
            _tickTimer = 0;
            _isSecond = !_isSecond;
            UpdateTouched();
            UpdateGifts();
            UpdateMinions();
            if (_isSecond)
                UpdateGround();
        }

        if (_isPaused)
            return;

        if (!UpdateVictim())
        {
            DoZoneInCombat();
            return;
        }

        if (TurnsToNextStage())
            return;

        if (me->HasUnitState(UNIT_STATE_STUNNED))
            return;

        events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 const eventId = events.ExecuteEvent())
        {
            ExecuteEvent(eventId);
            if (_isPaused || me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_DESECRATE:
                Desecrate();
                events.ScheduleEvent(EVENT_DESECRATE,
                    _stage == STAGE_FIRST ? 41s : _stage == STAGE_SECOND ? 35s : 25s);
                break;
            case EVENT_WARSONG:
                Talk(TEXT_WARSONG);
                DoCastSelf(SPELL_HELLSCREAMS_WARSONG);
                events.ScheduleEvent(EVENT_WARSONG, 42200ms);
                break;
            case EVENT_ENGINEERS:
                Talk(TEXT_ENGINEERS);
                // The star first: the engineer looks for the one beside him.
                for (Position const& place : IronStarPlaces)
                    me->SummonCreature(NPC_IRON_STAR, place);
                for (Position const& place : EngineerPlaces)
                    me->SummonCreature(NPC_SIEGE_ENGINEER, place, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10000);
                events.ScheduleEvent(EVENT_ENGINEERS, 45s, 49s);
                break;
            case EVENT_WOLF_RIDER:
                Talk(TEXT_FARSEERS);
                OpenGates(true);
                me->SummonCreature(NPC_WOLF_RIDER_FARSEER, WolfRiderPlaces[_riderSide],
                    TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10000);
                _riderSide = 1 - _riderSide;
                events.ScheduleEvent(EVENT_WOLF_RIDER, 50s);
                break;
            case EVENT_WARBRINGERS:
                OpenGates(true);
                for (Position const& place : WarbringerPlaces)
                    me->SummonCreature(NPC_WARBRINGER_KORKRON, place, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10000);
                events.ScheduleEvent(EVENT_WARBRINGERS, 47s, 49s);
                break;
            case EVENT_WHIRLING:
            {
                bool const isEmpowered = me->HasAura(SPELL_POWER_WHIRLING);
                Talk(isEmpowered ? TEXT_WHIRLING_EMPOWERED : TEXT_WHIRLING);
                Talk(isEmpowered ? TEXT_WHIRLING_EMPOWERED_YELL : TEXT_WHIRLING_YELL);
                DoCastSelf(isEmpowered ? SPELL_WHIRLING_EMPOWERED : SPELL_WHIRLING_CORRUPTION);
                if (isEmpowered)
                    _scene.RescheduleEvent(SCENE_WHIRLING_MISSILE, 3s);
                events.RescheduleEvent(EVENT_GRIPPING, 9500ms);
                events.ScheduleEvent(EVENT_WHIRLING, 49500ms);
                break;
            }
            case EVENT_TOUCH:
                for (Player* player : PickVictims(me, 100.0f, Is25ManRaid() ? 4 : 2, SPELL_STOCK_CHARM))
                    Touch(player);
                ++_touches;
                events.ScheduleEvent(EVENT_TOUCH,
                    _stage == STAGE_SECOND ? 45000ms : _touches > 1 ? 42000ms : 34500ms);
                break;
            case EVENT_GRIPPING:
            {
                uint32 const spell = me->HasAura(SPELL_POWER_GRIPPING) ? SPELL_GRIPPING_EMPOWERED
                    : SPELL_GRIPPING_DESPAIR;
                RelieveTank(me, spell, 3, 100.0f);
                DoCastVictim(spell);
                events.ScheduleEvent(EVENT_GRIPPING, 3200ms);
                break;
            }
            case EVENT_MALICE:
                BeginMalice();
                events.ScheduleEvent(EVENT_MALICE, 29500ms);
                break;
            case EVENT_BOMBARDMENT:
                ++_bombardments;
                Talk(TEXT_BOMBARDMENT_YELL);
                Talk(TEXT_BOMBARDMENT);
                DoCastSelf(SPELL_CALL_BOMBARDMENT);
                _bombs = 10;
                _starChecks = 3;
                _scene.RescheduleEvent(SCENE_BOMBS, 2s);
                _scene.RescheduleEvent(SCENE_CLUMP_CHECK, 3s);
                events.ScheduleEvent(EVENT_BOMBARDMENT, _bombardments == 1 ? 55s : _bombardments < 4 ? 40s : 25s);
                break;
            case EVENT_MANIFEST_RAGE:
                Talk(TEXT_MANIFEST_RAGE);
                DoCastSelf(SPELL_MANIFEST_RAGE);
                _rages = 4;
                _scene.RescheduleEvent(SCENE_RAGE, 3s);
                break;
            default:
                break;
        }
    }

private:
    struct Gift
    {
        Position Place;
        ObjectGuid Mark;
        uint32 Age = 0;
        bool IsTaken = false;
    };

    struct Flames
    {
        Position Place;
        uint32 Seconds;
    };

    struct TouchedPlayer
    {
        ObjectGuid Guid;
        uint32 SpreadTimer;
    };

    // ---- the fight as a whole ----

    bool CanDie() const
    {
        return !_isPaused && _stage == (IsHeroic() ? STAGE_FOURTH : STAGE_THIRD);
    }

    bool IsSomebodyLeft() const
    {
        return !GetFightersAt(me->GetMap(), PLACE_CHAMBER).empty()
            || (_place != PLACE_CHAMBER && !GetFightersAt(me->GetMap(), _place).empty());
    }

    // Every two seconds. Whoever was brought back to life at another place meanwhile follows the raid: who accepts a
    // resurrection comes back where its caster stood.
    bool IsEverybodyGone(uint32 diff)
    {
        _lookTimer += diff;
        if (_lookTimer < 2000)
            return false;

        _lookTimer = 0;
        bool const isChamber = _place == PLACE_CHAMBER;
        for (GarroshPlace place : { PLACE_CHAMBER, PLACE_SERPENT, PLACE_SPRING, PLACE_CRANE })
            if (place != _place)
                for (Player* player : GetFightersAt(me->GetMap(), place))
                    if (!player->GetMovementMgr().IsBeingTeleported())
                        Bring(player, Places[_place].Arrival, isChamber ? 5.0f : 0.0f, isChamber ? 14.0f : 4.0f);

        return !IsSomebodyLeft();
    }

    void CleanUp()
    {
        for (TouchedPlayer const& touched : _touched)
            if (Player* player = ObjectAccessor::GetPlayer(*me, touched.Guid))
                Release(player);
        _touched.clear();
        for (uint32 aura : GarroshPlayerAuras)
            RemoveAuraFromPlayers(me, aura);

        SetBeam(me, ObjectGuid::Empty, 0);
        OpenGates(false);
        instance->SetData(DATA_SHA_VORTEX, NOT_STARTED);
        if (Creature* heart = FindCreature(instance, DATA_HEART_OF_YSHAARJ))
            heart->InterruptNonMeleeSpells(false);
    }

    void Move(Position const& place)
    {
        me->GetMap()->LoadGrid(place.GetPositionX(), place.GetPositionY());
        me->NearTeleportTo(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), place.GetOrientation());
    }

    // Nobody in a raid of bots draws a boss: he comes once they have stood in the chamber for half a minute.
    void WaitForBots(uint32 diff)
    {
        _waitTime += diff;
        if (_waitTime < 30 * IN_MILLISECONDS)
            return;

        _waitTime = 0;
        if (me->IsInEvadeMode() || instance->GetData(DATA_GARROSH_PRE_EVENT) != DONE || !IsRaidOfBots(me->GetMap())
            || !instance->CheckRequiredBosses(DATA_GARROSH_HELLSCREAM))
            return;

        std::vector<Player*> const fighters = GetFightersAt(me->GetMap(), PLACE_CHAMBER);
        if (!fighters.empty())
            AttackStart(fighters.front());
    }

    void SetUntouchable(bool untouchable)
    {
        _isUntouchable = untouchable;
        if (untouchable)
            me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        else
            me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
    }

    // He stands still, and nobody can hurt him. Between the phases and while he is on his way to a realm.
    void Pause()
    {
        _isPaused = true;
        events.Reset();
        _scene.CancelEvent(SCENE_WHIRLING_MISSILE);
        me->InterruptNonMeleeSpells(false);
        RemoveAuraFor(me, SPELL_WHIRLING_CORRUPTION);
        RemoveAuraFor(me, SPELL_WHIRLING_EMPOWERED);
        SetUntouchable(true);
        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MoveIdle();
        me->StopMoving();
    }

    void Resume()
    {
        _isPaused = false;
        SetUntouchable(false);
        me->SetReactState(REACT_AGGRESSIVE);
        DoZoneInCombat();
    }

    void OpenGates(bool open)
    {
        instance->HandleGameObject(DATA_DOOR_GARROSH_SW, open);
        instance->HandleGameObject(DATA_DOOR_GARROSH_SE, open);
        if (open)
            _scene.RescheduleEvent(SCENE_CLOSE_DOORS, 8s);
        else
            _scene.CancelEvent(SCENE_CLOSE_DOORS);
    }

    // ---- between the phases ----

    bool TurnsToNextStage()
    {
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return false;

        if (_stage == STAGE_FIRST || _stage == STAGE_SECOND)
        {
            if (!HealthBelowPct(10))
                return false;

            ReleaseAll();
            // No realm any more, and nothing else he had in mind.
            _scene.Reset();
            OpenGates(false);
            Pause();
            _isWalking = true;
            _scene.ScheduleEvent(SCENE_AT_HEART, 12s);
            me->GetMotionMaster()->MovePoint(POINT_HEART, Places[PLACE_CHAMBER].Garrosh);
            return true;
        }

        if (_stage == STAGE_THIRD && IsHeroic() && HealthBelowPct(2))
        {
            ReleaseAll();
            _scene.Reset();
            Pause();
            Talk(TEXT_TO_FOURTH);
            _scene.ScheduleEvent(SCENE_FOURTH_SPEAK, 13500ms);
            _scene.ScheduleEvent(SCENE_FOURTH_ENTER, 22250ms);
            return true;
        }

        return false;
    }

    void Transform()
    {
        SetEquipmentSlots(true);
        if (_stage == STAGE_FIRST)
        {
            _stage = STAGE_SECOND;
            if (!HasAuraFor(me, SPELL_PHASE_TWO_TRANSFORM))
                DoCastSelf(SPELL_PHASE_TWO_TRANSFORM, true);
            me->ApplyStatPctModifier(UNIT_MOD_HEALTH, TOTAL_PCT, 60.0f);
            me->SetFullHealth();
            GainEnergy(-_energy);
            Talk(TEXT_SECOND);
            Resume();
            // Until the first realm he has nothing but his axe.
            _scene.ScheduleEvent(SCENE_REALM_CALLS, 15s);
            return;
        }

        _stage = STAGE_THIRD;
        _touches = 0;
        if (!HasAuraFor(me, SPELL_PHASE_THREE_TRANSFORM))
            DoCastSelf(SPELL_PHASE_THREE_TRANSFORM, true);
        DoCastSelf(SPELL_PHASE_THREE_POWER, true);
        _energy = 100;
        SetEnergy(me, _energy);
        for (uint32 power : { SPELL_POWER_WHIRLING, SPELL_POWER_TOUCH, SPELL_POWER_DESECRATE, SPELL_POWER_GRIPPING })
            if (!me->HasAura(power))
                me->AddAura(power, me);
        _scene.ScheduleEvent(SCENE_FIGHT_AGAIN, 7s);
    }

    void FightAgain()
    {
        Resume();
        bool const isThird = _stage == STAGE_THIRD;
        events.ScheduleEvent(EVENT_DESECRATE, isThird ? 3s : 10s);
        events.ScheduleEvent(EVENT_GRIPPING, isThird ? 5000ms : 12500ms);
        events.ScheduleEvent(EVENT_TOUCH, isThird ? 13s : 15s);
        events.ScheduleEvent(EVENT_WHIRLING, isThird ? 27s : 30s);
    }

    void PlayScene(uint32 sceneId)
    {
        switch (sceneId)
        {
            case SCENE_CLOSE_DOORS:
                OpenGates(false);
                break;
            case SCENE_AT_HEART:
                _isWalking = false;
                Talk(_stage == STAGE_FIRST ? TEXT_TO_SECOND : TEXT_TO_THIRD);
                _scene.ScheduleEvent(SCENE_THROW_AXE, 5s);
                _scene.ScheduleEvent(SCENE_HEART_CHANNELS, 7s);
                _scene.ScheduleEvent(SCENE_TRANSFORMED, 15500ms);
                break;
            case SCENE_THROW_AXE:
                if (_stage == STAGE_FIRST)
                    DoCastSelf(SPELL_THROW_AXE_AT_HEART, true);
                SetEquipmentSlots(false, EQUIP_UNEQUIP);
                break;
            case SCENE_HEART_CHANNELS:
                if (Creature* heart = FindCreature(instance, DATA_HEART_OF_YSHAARJ))
                    heart->CastSpell(heart, _stage == STAGE_FIRST ? SPELL_TRANSITION_VISUAL
                        : SPELL_TRANSITION_VISUAL_THIRD, true);
                break;
            case SCENE_TRANSFORMED:
                Transform();
                break;
            case SCENE_FIGHT_AGAIN:
                FightAgain();
                break;
            case SCENE_REALM_CALLS:
                if (me->HasUnitState(UNIT_STATE_CASTING))
                {
                    _scene.ScheduleEvent(SCENE_REALM_CALLS, 1s);
                    break;
                }
                _scene.ScheduleEvent(SCENE_REALM_CALLS, RealmCycle);
                _scene.ScheduleEvent(SCENE_REALM_ENTER, 2500ms);
                Talk(TEXT_REALM);
                break;
            case SCENE_REALM_ENTER:
                EnterRealm();
                break;
            case SCENE_REALM_SHIELD:
                for (Player* player : GetFightersAt(me->GetMap(), _place))
                    HoldAura(me, player, SPELL_REALM_OF_YSHAARJ, RealmTime);
                if (Creature* heart = me->FindNearestCreature(NPC_HEART_OF_YSHAARJ_REALM, 100.0f))
                    SetBeam(me, heart->GetGUID(), SPELL_ABSORB_ENERGY);
                break;
            case SCENE_REALM_ENERGY:
                if (_isShielded)
                {
                    GainEnergy(1);
                    _scene.ScheduleEvent(SCENE_REALM_ENERGY, IsHeroic() ? 1000ms : 1500ms);
                }
                break;
            case SCENE_REALM_FEAR:
                CastFear();
                break;
            case SCENE_REALM_FEAR_LANDS:
                for (Position const& place : _fears)
                    me->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(),
                        SPELL_CRUSHING_FEAR, true);
                _fears.clear();
                break;
            case SCENE_REALM_ANNIHILATE:
                FaceNow(me, frand(0.0f, 2.0f * float(M_PI)));
                DoCastSelf(SPELL_ANNIHILATE);
                _scene.ScheduleEvent(SCENE_REALM_ANNIHILATE, 3s);
                break;
            case SCENE_REALM_LEAVE:
                LeaveRealm();
                break;
            case SCENE_WHIRLING_MISSILE:
                if (!HasAuraFor(me, SPELL_WHIRLING_EMPOWERED))
                    break;
                if (CountAlive(NPC_MINION_OF_YSHAARJ) < (Is25ManRaid() ? 10u : 8u))
                    for (Player* player : PickVictims(me, 100.0f, 1))
                        me->CastSpell(player, SPELL_WHIRLING_MISSILE, true);
                _scene.ScheduleEvent(SCENE_WHIRLING_MISSILE, 500ms);
                break;
            case SCENE_FOURTH_SPEAK:
                Talk(TEXT_FOURTH);
                break;
            case SCENE_FOURTH_ENTER:
                EnterStormwind();
                break;
            case SCENE_FOURTH_FIGHT:
                Resume();
                events.ScheduleEvent(EVENT_MALICE, 9s);
                events.ScheduleEvent(EVENT_BOMBARDMENT, 50s);
                _scene.ScheduleEvent(SCENE_FOURTH_ENERGY, 1s);
                break;
            case SCENE_FOURTH_ENERGY:
                GainEnergy(1);
                if (_energy >= 100)
                {
                    events.RescheduleEvent(EVENT_MANIFEST_RAGE, 500ms);
                    _scene.ScheduleEvent(SCENE_FOURTH_ENERGY, 8s);
                    break;
                }
                ++_energySteps;
                _scene.ScheduleEvent(SCENE_FOURTH_ENERGY, _energySteps % 4 ? 800ms : 1300ms);
                break;
            case SCENE_MALICE_TICK:
                TickMalice();
                break;
            case SCENE_BOMBS:
                DropBombs();
                break;
            case SCENE_CLUMP_CHECK:
                CheckClump();
                break;
            case SCENE_STUN_ENDS:
                me->SetControlled(false, UNIT_STATE_STUNNED);
                break;
            case SCENE_RAGE:
                // Stunned, or the cast has failed.
                if (!HasAuraFor(me, SPELL_MANIFEST_RAGE))
                    break;
                GainEnergy(-_energy);
                for (uint8 i = 0; i < 2; ++i)
                    me->SummonCreature(NPC_MANIFESTATION_OF_RAGE,
                        GetPlaceAround(me, me->GetPosition(), 8.0f, 15.0f), TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5000);
                if (--_rages)
                    _scene.ScheduleEvent(SCENE_RAGE, 1s);
                break;
            default:
                break;
        }
    }

    void GainEnergy(int32 amount)
    {
        _energy = std::clamp<int32>(_energy + amount, 0, 100);
        SetEnergy(me, _energy);
        if (_stage != STAGE_SECOND)
            return;

        struct Threshold { int32 Energy; uint32 Power; };
        static Threshold const thresholds[] =
        {
            { 25, SPELL_POWER_WHIRLING }, { 50, SPELL_POWER_TOUCH }, { 75, SPELL_POWER_DESECRATE },
            { 100, SPELL_POWER_GRIPPING }
        };
        for (Threshold const& threshold : thresholds)
            if (_energy >= threshold.Energy && !me->HasAura(threshold.Power))
                me->AddAura(threshold.Power, me);
    }

    // ---- phase one ----

    // At somebody away from him, if enough of the raid is there; else at anybody.
    void Desecrate()
    {
        std::vector<Player*> const fighters = GetFightersAt(me->GetMap(), PLACE_CHAMBER);
        std::vector<Player*> distant;
        for (Player* player : fighters)
            if (!IsTank(player) && !me->IsWithinDist2d(player, 12.5f))
                distant.push_back(player);
        if (distant.size() < (Is25ManRaid() ? 7u : 3u))
            distant = fighters;
        if (distant.empty())
            return;

        Player* target = Acore::Containers::SelectRandomContainerElement(distant);
        me->CastSpell(target->GetPositionX(), target->GetPositionY(), target->GetPositionZ(),
            me->HasAura(SPELL_POWER_DESECRATE) ? SPELL_DESECRATE_EMPOWERED : SPELL_DESECRATE, true);
    }

    // Once a second: the ground around the weapons, or the fires in Stormwind.
    void UpdateGround()
    {
        if (_place == PLACE_STORMWIND)
        {
            for (Player* player : GetFightersAt(me->GetMap(), _place))
                if (std::any_of(_napalm.begin(), _napalm.end(), [player](Flames const& flames)
                    { return flames.Place.GetExactDist2d(player) <= NapalmRadius; }))
                    HoldDamage(me, player, SPELL_NAPALM, 1500ms, 3);

            for (Flames& flames : _napalm)
                --flames.Seconds;
            std::erase_if(_napalm, [](Flames const& flames) { return !flames.Seconds; });
            return;
        }

        if (_place != PLACE_CHAMBER)
            return;

        std::vector<Creature*> weapons;
        for (ObjectGuid const& guid : summons)
            if (guid.GetEntry() == NPC_DESECRATED_WEAPON || guid.GetEntry() == NPC_DESECRATED_WEAPON_EMPOWERED)
                if (Creature* weapon = me->GetMap()->GetCreature(guid))
                    if (weapon->IsAlive())
                        weapons.push_back(weapon);
        if (weapons.empty())
            return;

        for (Player* player : GetFightersAt(me->GetMap(), PLACE_CHAMBER))
            for (Creature* weapon : weapons)
                if (weapon->GetExactDist2d(player) <= DesecratedRadius * (weapon->GetHealthPct() + 1.0f) / 100.0f)
                {
                    HoldDamage(me, player, weapon->GetEntry() == NPC_DESECRATED_WEAPON ? SPELL_DESECRATED
                        : SPELL_DESECRATED_EMPOWERED, 1500ms, 3);
                    break;
                }
    }

    // ---- the realms ----

    // Normal: any but the last one. Heroic: always in the same order.
    GarroshPlace PickRealm()
    {
        if (IsHeroic())
            _lastRealm = _lastRealm == PLACE_SERPENT ? PLACE_SPRING : _lastRealm == PLACE_SPRING ? PLACE_CRANE
                : PLACE_SERPENT;
        else
        {
            std::vector<GarroshPlace> realms = { PLACE_SERPENT, PLACE_SPRING, PLACE_CRANE };
            std::erase(realms, _lastRealm);
            _lastRealm = Acore::Containers::SelectRandomContainerElement(realms);
        }

        return _lastRealm;
    }

    // His helpers wait in the chamber while the raid is away.
    void FreezeHelpers(bool freeze)
    {
        for (ObjectGuid const& guid : summons)
        {
            uint32 const entry = guid.GetEntry();
            if (entry != NPC_WARBRINGER_KORKRON && entry != NPC_WOLF_RIDER_FARSEER && entry != NPC_SIEGE_ENGINEER
                && entry != NPC_MINION_OF_YSHAARJ)
                continue;

            Creature* helper = me->GetMap()->GetCreature(guid);
            if (!helper || !helper->IsAlive())
                continue;

            if (freeze)
                helper->AddAura(SPELL_WEAK_MINDED, helper);
            else
            {
                helper->RemoveAurasDueToSpell(SPELL_WEAK_MINDED);
                DoZoneInCombat(helper);
            }
        }
    }

    void SummonMinions()
    {
        auto summon = [this](Position const& around, uint32 count, float distance)
        {
            for (uint32 i = 0; i < count; ++i)
                me->SummonCreature(Places[_place].Minion,
                    distance > 0.0f ? GetPlaceAround(me, around, 0.0f, distance) : around,
                    TEMPSUMMON_CORPSE_TIMED_DESPAWN, 3000);
        };

        switch (_place)
        {
            case PLACE_SERPENT:
                for (Position const& place : DoubtPlaces)
                    summon(place, 3, 5.0f);
                break;
            case PLACE_SPRING:
                for (Position const& place : FearPlaces)
                    summon(place, 4, 7.0f);
                break;
            case PLACE_CRANE:
                for (Position const& place : DespairPlaces)
                    summon(place, 1, 0.0f);
                break;
            default:
                break;
        }
    }

    void EnterRealm()
    {
        ReleaseAll();
        Pause();
        OpenGates(false);
        FreezeHelpers(true);
        _place = PickRealm();
        PlaceInfo const& info = Places[_place];
        std::vector<Player*> const raid = GetFightersAt(me->GetMap(), PLACE_CHAMBER);
        Move(info.Garrosh);
        me->GetMap()->LoadGrid(info.Arrival.GetPositionX(), info.Arrival.GetPositionY());
        for (Player* player : raid)
        {
            RemoveAuraFor(player, SPELL_DESECRATED);
            RemoveAuraFor(player, SPELL_DESECRATED_EMPOWERED);
            Bring(player, info.Arrival, 0.0f, 4.0f);
        }

        instance->SetData(DATA_SHA_VORTEX, NOT_STARTED);
        SummonMinions();
        // The shield heals him, but not the first time.
        if (_realms++)
            DoCastSelf(SPELL_YSHAARJS_PROTECTION, true);
        else
            me->AddAura(SpellFor(me, SPELL_YSHAARJS_PROTECTION), me);
        _isShielded = true;

        _scene.ScheduleEvent(SCENE_REALM_SHIELD, 1500ms);
        _scene.ScheduleEvent(SCENE_REALM_ENERGY, 3s);
        if (_place == PLACE_SPRING && IsHeroic())
            _scene.ScheduleEvent(SCENE_REALM_FEAR, 5s);
        _scene.ScheduleEvent(SCENE_REALM_LEAVE, RealmTime);
    }

    // His minions are dead: the way to him is free, and he gets no more energy.
    void BreakShield()
    {
        _isShielded = false;
        SetUntouchable(false);
        RemoveAuraFor(me, SPELL_YSHAARJS_PROTECTION);
        SetBeam(me, ObjectGuid::Empty, 0);
        instance->SetData(DATA_SHA_VORTEX, DONE);
        _scene.CancelEvent(SCENE_REALM_FEAR);
        _scene.ScheduleEvent(SCENE_REALM_ANNIHILATE, 5s);
    }

    void LeaveRealm()
    {
        for (uint32 sceneId : { SCENE_REALM_SHIELD, SCENE_REALM_ENERGY, SCENE_REALM_FEAR, SCENE_REALM_FEAR_LANDS,
            SCENE_REALM_ANNIHILATE })
            _scene.CancelEvent(sceneId);

        Pause();
        _isShielded = false;
        RemoveAuraFor(me, SPELL_YSHAARJS_PROTECTION);
        SetBeam(me, ObjectGuid::Empty, 0);
        GarroshPlace const realm = _place;
        _place = PLACE_CHAMBER;
        // The dead come along, or nobody could bring them back to life.
        for (auto const& ref : me->GetMap()->GetPlayers())
            if (Player* player = ref.GetSource())
                if (IsAt(realm, player->GetPosition()))
                {
                    for (uint32 aura : { SPELL_REALM_OF_YSHAARJ, SPELL_COURAGE, SPELL_FAITH, SPELL_HOPE })
                        RemoveAuraFor(player, aura);
                    Bring(player, Places[PLACE_CHAMBER].Arrival, 5.0f, 14.0f);
                }

        summons.DespawnEntry(Places[realm].Minion);
        for (Gift const& gift : _gifts)
            if (Creature* mark = me->GetMap()->GetCreature(gift.Mark))
                mark->DespawnOrUnsummon();
        _gifts.clear();
        _fears.clear();
        instance->SetData(DATA_SHA_VORTEX, NOT_STARTED);
        Move(Places[PLACE_CHAMBER].Garrosh);
        FreezeHelpers(false);
        _scene.ScheduleEvent(SCENE_FIGHT_AGAIN, 2s);
    }

    // The shield lasts as long as one of them lives. Players look for them; bots fight only what comes to them, so when
    // nobody fights, those nearest to a bot get up.
    void UpdateMinions()
    {
        if (!_isShielded)
            return;

        std::vector<Creature*> minions;
        bool isFighting = false;
        for (ObjectGuid const& guid : summons)
            if (guid.GetEntry() == Places[_place].Minion)
                if (Creature* minion = me->GetMap()->GetCreature(guid))
                    if (minion->IsAlive())
                    {
                        minions.push_back(minion);
                        isFighting = isFighting || minion->IsEngaged();
                    }

        if (minions.empty())
        {
            BreakShield();
            return;
        }

        _idleTime = isFighting ? 0 : _idleTime + 500;
        if (_idleTime < 3000)
            return;

        _idleTime = 0;
        Creature* nearest = nullptr;
        float distance = 0.0f;
        for (Player* player : GetFightersAt(me->GetMap(), _place))
            if (IsBot(player))
                for (Creature* minion : minions)
                    if (!nearest || minion->GetExactDist(player) < distance)
                    {
                        nearest = minion;
                        distance = minion->GetExactDist(player);
                    }
        if (!nearest)
            return;

        for (Creature* minion : minions)
            if (minion->GetExactDist(nearest) <= 12.0f)
                DoZoneInCombat(minion);
    }

    // Heroic, in the Spring: fear comes down where some of them stand now.
    void CastFear()
    {
        for (Player* player : PickVictims(me, Places[PLACE_SPRING].Radius * 2.0f, Is25ManRaid() ? 9 : 4))
            if (IsAt(_place, player->GetPosition()))
            {
                _fears.push_back(player->GetPosition());
                MarkTarget(me, player->GetPosition(), 2s, SPELL_CRUSHING_FEAR_MISSILE);
            }

        _scene.RescheduleEvent(SCENE_REALM_FEAR_LANDS, 2s);
        _scene.ScheduleEvent(SCENE_REALM_FEAR, 3s);
    }

    // What the fallen minions leave halves the damage of whoever takes it. Courage is for one, Faith and Hope are for
    // those around him. Bots do not go for it: it comes to them.
    void UpdateGifts()
    {
        if (_place == PLACE_CHAMBER || _place == PLACE_STORMWIND)
            return;

        uint32 const spell = Places[_place].Gift;
        uint32 const aura = SpellFor(me, spell);
        std::size_t const botCount = spell == SPELL_COURAGE ? 1 : spell == SPELL_FAITH ? 3 : 25;
        for (Gift& gift : _gifts)
        {
            gift.Age += 500;
            std::vector<Player*> takers;
            std::vector<Player*> bots;
            for (Player* player : GetFightersAt(me->GetMap(), _place))
            {
                if (player->HasAura(aura))
                    continue;

                if (gift.Place.GetExactDist2d(player) <= 4.0f && (spell != SPELL_COURAGE || takers.empty()))
                    takers.push_back(player);
                else if (IsBot(player) && bots.size() < botCount)
                    bots.push_back(player);
            }

            if (takers.empty() && (bots.empty() || gift.Age < 2000))
                continue;

            if (takers.empty() || spell != SPELL_COURAGE)
                takers.insert(takers.end(), bots.begin(), bots.end());
            for (Player* player : takers)
                me->AddAura(aura, player);

            if (Creature* mark = me->GetMap()->GetCreature(gift.Mark))
                mark->DespawnOrUnsummon();
            gift.IsTaken = true;
        }
        std::erase_if(_gifts, [](Gift const& gift) { return gift.IsTaken; });
    }

    // ---- Touch of Y'Shaarj ----

    void Touch(Player* player)
    {
        if (!player->IsAlive() || player->IsCharmed() || player->IsGameMaster()
            || (_touched.size() + 1) * 2 > _touched.size() + GetFightersAt(me->GetMap(), PLACE_CHAMBER).size())
            return;

        Milliseconds const time = IsBot(player) ? 20s : 60s;
        Aura* charm = me->AddAura(SPELL_STOCK_CHARM, player);
        if (!charm)
            return;

        charm->SetMaxDuration(int32(time.count()));
        charm->SetDuration(int32(time.count()));
        HoldAura(me, player, me->HasAura(SPELL_POWER_TOUCH) ? SPELL_TOUCH_EMPOWERED : SPELL_TOUCH_OF_YSHAARJ, time);
        _touched.push_back({ player->GetGUID(), urand(2000, 4000) });
    }

    void Release(Player* player)
    {
        player->RemoveAurasDueToSpell(SPELL_STOCK_CHARM);
        RemoveAuraFor(player, SPELL_TOUCH_OF_YSHAARJ);
        RemoveAuraFor(player, SPELL_TOUCH_EMPOWERED);
    }

    void ReleaseAll()
    {
        for (TouchedPlayer const& touched : _touched)
            if (Player* player = ObjectAccessor::GetPlayer(*me, touched.Guid))
                Release(player);
        _touched.clear();
    }

    // Every half second: whoever has been beaten enough comes to his senses.
    void UpdateTouched()
    {
        std::vector<TouchedPlayer> const touchedPlayers = std::move(_touched);
        _touched.clear();
        for (TouchedPlayer touched : touchedPlayers)
        {
            Player* player = ObjectAccessor::GetPlayer(*me, touched.Guid);
            if (!player)
                continue;

            if (!player->IsAlive() || !player->HasAura(SPELL_STOCK_CHARM) || player->HealthBelowPct(21))
            {
                Release(player);
                continue;
            }

            if (touched.SpreadTimer > 500)
                touched.SpreadTimer -= 500;
            else
            {
                touched.SpreadTimer = 7000;
                SpreadTouch(player);
            }
            _touched.push_back(touched);
        }
    }

    // A bot is only a danger to the others by its blows: nobody would interrupt it.
    void SpreadTouch(Player* player)
    {
        if (IsBot(player))
            return;

        Player* nearest = nullptr;
        for (Player* other : GetFightersAt(me->GetMap(), PLACE_CHAMBER))
            if (!IsTank(other) && player->IsWithinDistInMap(other, 35.0f)
                && (!nearest || player->GetExactDist(other) < player->GetExactDist(nearest)))
                nearest = other;
        if (!nearest)
            return;

        player->StopMoving();
        player->CastSpell(nearest, SPELL_TOUCH_SPREAD, false);
    }

    // ---- Stormwind ----

    void EnterStormwind()
    {
        _stage = STAGE_FOURTH;
        _place = PLACE_STORMWIND;
        _energySteps = 0;
        GainEnergy(-_energy);
        for (uint32 aura : { SPELL_POWER_WHIRLING, SPELL_POWER_TOUCH, SPELL_POWER_DESECRATE, SPELL_POWER_GRIPPING,
            SPELL_PHASE_THREE_POWER, SPELL_PHASE_THREE_TRANSFORM, SPELL_PHASE_TWO_TRANSFORM })
            RemoveAuraFor(me, aura);
        DoCastSelf(SPELL_PHASE_FOUR_TRANSFORM, true);
        me->SetHealth(std::min<uint32>(me->GetMaxHealth(), me->GetHealth() + me->CountPctFromMaxHealth(60)));
        // Weapons and minions stay behind in the chamber, and nobody comes back to them.
        summons.DespawnAll();

        PlaceInfo const& info = Places[PLACE_STORMWIND];
        std::vector<Player*> raid;
        for (auto const& ref : me->GetMap()->GetPlayers())
            if (Player* player = ref.GetSource())
                if (!player->IsGameMaster() && IsAt(PLACE_CHAMBER, player->GetPosition()))
                    raid.push_back(player);
        Move(info.Garrosh);
        me->GetMap()->LoadGrid(info.Arrival.GetPositionX(), info.Arrival.GetPositionY());
        for (Player* player : raid)
        {
            for (uint32 aura : { SPELL_EXPLOSIVE_DESPAIR_DEBUFF, SPELL_GRIPPING_EMPOWERED, SPELL_DESECRATED,
                SPELL_DESECRATED_EMPOWERED })
                RemoveAuraFor(player, aura);
            Bring(player, info.Arrival, 0.0f, 5.0f);
            if (player->IsAlive())
                HoldAura(me, player, SPELL_GARROSH_WEAK_MINDED, 15s);
        }

        _scene.ScheduleEvent(SCENE_FOURTH_FIGHT, 17250ms);
    }

    void BeginMalice()
    {
        std::vector<Player*> const victims = PickVictims(me, 150.0f, 1);
        if (victims.empty())
            return;

        _malice = victims.front()->GetGUID();
        _maliceTicks = 7;
        HoldAura(me, victims.front(), SPELL_MALICE, 14s);
        Talk(TEXT_MALICE, victims.front());
        _scene.RescheduleEvent(SCENE_MALICE_TICK, 2s);
    }

    // It has to be shared by two or five others who stand with the victim. For everybody missing he gains energy, and
    // the raid is hit. A bot counts as standing there.
    void TickMalice()
    {
        Player* victim = ObjectAccessor::GetPlayer(*me, _malice);
        if (!victim || !victim->IsAlive() || !HasAuraFor(victim, SPELL_MALICE))
            return;

        std::vector<Player*> helpers = GetFightersAt(me->GetMap(), _place);
        std::erase_if(helpers, [victim](Player* player)
        {
            return player == victim || (!IsBot(player) && !player->IsWithinDist2d(victim, 10.0f));
        });
        Acore::Containers::RandomShuffle(helpers);
        std::size_t const needed = Is25ManRaid() ? 5 : 2;
        if (helpers.size() > needed)
            helpers.resize(needed);

        for (Player* player : helpers)
            if (IsBot(player))
                StrikeSparing(me, player, SPELL_MALICIOUS_BLAST, 10);
            else
                me->CastSpell(player, SPELL_MALICIOUS_BLAST, true);

        for (std::size_t missing = helpers.size(); missing < needed; ++missing)
        {
            GainEnergy(5);
            DoCastSelf(SPELL_MALICIOUS_EXPLOSION, true);
        }

        if (--_maliceTicks)
            _scene.ScheduleEvent(SCENE_MALICE_TICK, 2s);
    }

    // The fleet lies far out in the harbour. Its shots come out of the sky.
    void Fire(Position const& place, uint32 spell, Milliseconds time)
    {
        if (Creature* gun = me->SummonTrigger(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ() + 55.0f,
            0.0f, uint32(time.count()), true))
            gun->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), spell, true, nullptr,
                nullptr, me->GetGUID());
    }

    void DropBombs()
    {
        for (Player* player : PickVictims(me, 150.0f, 3))
            Fire(player->GetPosition(), SPELL_BOMBARDMENT, 5s);

        if (--_bombs)
            _scene.ScheduleEvent(SCENE_BOMBS, 1s);
    }

    // Where many stand together during a bombardment, the fleet sends one iron star.
    void CheckClump()
    {
        std::vector<Player*> const fighters = GetFightersAt(me->GetMap(), _place);
        std::size_t const needed = Is25ManRaid() ? 7 : 4;
        for (Player* player : fighters)
        {
            auto const count = std::count_if(fighters.begin(), fighters.end(), [player](Player* other)
            {
                return other->IsWithinDist2d(player, 8.0f);
            });
            if (std::size_t(count) < needed)
                continue;

            Talk(TEXT_IRON_STAR);
            Fire(player->GetPosition(), SPELL_FIRE_UNSTABLE_STAR, 15s);
            return;
        }

        if (--_starChecks)
            _scene.ScheduleEvent(SCENE_CLUMP_CHECK, 3s);
    }

    EventMap _scene;
    GarroshStage _stage = STAGE_FIRST;
    GarroshPlace _place = PLACE_CHAMBER;
    GarroshPlace _lastRealm = PLACE_CHAMBER;
    bool _isPaused = false;
    bool _isUntouchable = false;
    bool _isShielded = false;
    bool _isWalking = false;
    bool _isSecond = false;
    uint8 _riderSide = 0;
    uint32 _realms = 0;
    int32 _energy = 0;
    uint32 _energySteps = 0;
    uint32 _touches = 0;
    uint32 _bombardments = 0;
    uint32 _bombs = 0;
    uint32 _starChecks = 0;
    uint32 _rages = 0;
    uint32 _maliceTicks = 0;
    ObjectGuid _malice;
    std::vector<TouchedPlayer> _touched;
    std::vector<Gift> _gifts;
    std::vector<Position> _fears;
    std::vector<Flames> _napalm;
    uint32 _tickTimer = 0;
    uint32 _lookTimer = 0;
    uint32 _waitTime = 0;
    uint32 _idleTime = 0;
};

// 71979, 71983 - Kor'kron Warbringer and Farseer Wolf Rider. They run in through a side door to the Heart and fight on
// the way only whoever hits them.
struct npc_soo_garrosh_guard : public ScriptedAI
{
    npc_soo_garrosh_guard(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        me->SetReactState(REACT_PASSIVE);
        if (!IsWarbringer())
        {
            me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_KNOCK_BACK, true);
            if (!IsHeroic())
                me->SetSpeedRate(MOVE_RUN, 0.96f);
        }

        Position const gate = GetPlaceAround(me, PointFrom(me->GetPosition(), GuardWay, GuardAngle), 0.0f, 1.0f);
        me->GetMotionMaster()->MovePoint(POINT_GUARD_GATE, gate);
        // If the way is blocked.
        _runTime = 14 * IN_MILLISECONDS;
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE || _isFighting)
            return;

        if (id == POINT_GUARD_GATE)
        {
            // A walk that starts in the moment of the arrival is stopped again at once: one update later
            me->m_Events.AddEventAtOffset([this]()
            {
                if (_isFighting || !me->IsAlive())
                    return;

                bool const isFirst = me->GetExactDist2d(&GuardGoals[0]) < me->GetExactDist2d(&GuardGoals[1]);
                me->GetMotionMaster()->MovePoint(POINT_GUARD_HEART, GuardGoals[isFirst ? 0 : 1]);
            }, 1ms);
        }
        else if (id == POINT_GUARD_HEART)
            _runTime = 1;
    }

    void DamageTaken(Unit* /*attacker*/, uint32& /*damage*/, DamageEffectType /*type*/,
        SpellSchoolMask /*school*/) override
    {
        if (_isFighting)
            return;

        std::list<Creature*> others;
        me->GetCreatureListWithEntryInGrid(others, me->GetEntry(), 15.0f);
        Join();
        for (Creature* other : others)
            if (other != me)
                SendAction(other, ACTION_JOIN_FIGHT);
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_JOIN_FIGHT)
            Join();
    }

    // Whom a Warbringer has chosen on heroic.
    ObjectGuid GetGUID(int32 /*id*/) const override
    {
        return _quarry;
    }

    void OnSpellFailed(SpellInfo const* spellInfo) override
    {
        if (!IsWarbringer() && me->IsAlive() && (spellInfo->Id == SpellFor(me, SPELL_CHAIN_LIGHTNING)
            || spellInfo->Id == SpellFor(me, SPELL_ANCESTRAL_CHAIN_HEAL)))
            me->AddAura(SPELL_FURY, me);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        if (!_isFighting)
        {
            if (_runTime > diff)
                _runTime -= diff;
            else
                Join();
            return;
        }

        if (!UpdateVictim())
            return;

        events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING) || me->HasUnitState(UNIT_STATE_STUNNED))
            return;

        while (uint32 const eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_HAMSTRING:
                    DoCastVictim(SPELL_HAMSTRING);
                    events.ScheduleEvent(EVENT_HAMSTRING, 6s, 15s);
                    break;
                case EVENT_FIXATE:
                    Fixate();
                    events.ScheduleEvent(EVENT_FIXATE, 1s);
                    break;
                case EVENT_CHAIN_LIGHTNING:
                    if (Player* player = PickFarFighter(me, Places[PLACE_CHAMBER].Center, 90.0f))
                        DoCast(player, SPELL_CHAIN_LIGHTNING);
                    events.ScheduleEvent(EVENT_CHAIN_LIGHTNING, 13500ms, 27s);
                    break;
                case EVENT_CHAIN_HEAL:
                    DoCastSelf(SPELL_ANCESTRAL_CHAIN_HEAL);
                    events.ScheduleEvent(EVENT_CHAIN_HEAL, 7s, 12s);
                    break;
                default:
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

private:
    enum Events : uint32
    {
        EVENT_HAMSTRING = 1,
        EVENT_FIXATE,
        EVENT_CHAIN_LIGHTNING,
        EVENT_CHAIN_HEAL
    };

    bool IsWarbringer() const
    {
        return me->GetEntry() == NPC_WARBRINGER_KORKRON;
    }

    void Join()
    {
        if (_isFighting)
            return;

        _isFighting = true;
        me->GetMotionMaster()->Clear();
        me->SetSpeedRate(MOVE_RUN, me->GetCreatureTemplate()->speed_run);
        me->RemoveUnitFlag(UNIT_FLAG_PACIFIED);
        me->SetReactState(REACT_AGGRESSIVE);
        DoZoneInCombat();
        if (IsWarbringer())
        {
            events.ScheduleEvent(EVENT_HAMSTRING, 2s, 5500ms);
            if (IsHeroic())
            {
                DoCastSelf(SPELL_BLOOD_FRENZIED, true);
                events.ScheduleEvent(EVENT_FIXATE, 1ms);
            }
        }
        else
        {
            events.ScheduleEvent(EVENT_CHAIN_LIGHTNING, 4s, 12s);
            events.ScheduleEvent(EVENT_CHAIN_HEAL, 6500ms, 19500ms);
        }
    }

    // Heroic: each Warbringer runs after somebody of his own until one of the two is dead.
    void Fixate()
    {
        if (Player* quarry = ObjectAccessor::GetPlayer(*me, _quarry))
            if (quarry->IsAlive() && !quarry->IsCharmed())
                return;

        GuidSet taken;
        std::list<Creature*> others;
        me->GetCreatureListWithEntryInGrid(others, NPC_WARBRINGER_KORKRON, 150.0f);
        for (Creature* other : others)
            if (other != me && other->IsAlive() && other->IsAIEnabled)
                taken.insert(other->AI()->GetGUID());

        Player* nearest = nullptr;
        for (Player* player : GetFightersAt(me->GetMap(), PLACE_CHAMBER))
        {
            if (nearest && taken.contains(player->GetGUID()) && !taken.contains(nearest->GetGUID()))
                continue;

            bool const isFree = nearest && taken.contains(nearest->GetGUID()) && !taken.contains(player->GetGUID());
            if (!nearest || isFree || me->GetExactDist2d(player) < me->GetExactDist2d(nearest))
                nearest = player;
        }

        me->GetThreatMgr().ClearFixate();
        _quarry.Clear();
        if (!nearest)
            return;

        _quarry = nearest->GetGUID();
        me->GetThreatMgr().AddThreat(nearest, 1.0f, nullptr, true, true);
        me->GetThreatMgr().FixateTarget(nearest);
    }

    ObjectGuid _quarry;
    uint32 _runTime = 0;
    bool _isFighting = false;
};

// 71984 - Siege Engineer: charges the iron star at his side.
struct npc_soo_garrosh_engineer : public ScriptedAI
{
    npc_soo_garrosh_engineer(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        me->SetReactState(REACT_PASSIVE);
        MakeSteadfast(me);
        DoZoneInCombat();
        Position const place = GetPlaceAround(me, PointFrom(me->GetPosition(), 14.3f, me->GetOrientation()), 0.0f,
            0.1f);
        me->GetMotionMaster()->MovePoint(POINT_ENGINEER, place);
        scheduler.Schedule(6s, [this](TaskContext /*context*/)
        {
            Charge();
        });
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == POINT_ENGINEER)
            scheduler.Schedule(1ms, [this](TaskContext /*context*/)
            {
                Charge();
            });
    }

    void JustDied(Unit* /*killer*/) override
    {
        // Killed on the way to it: it would stand there for the rest of the fight.
        Creature* star = _isCharging ? me->GetMap()->GetCreature(_star) : me->FindNearestCreature(NPC_IRON_STAR, 45.0f);
        if (star)
            star->DespawnOrUnsummon(1s);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }

private:
    void Charge()
    {
        if (_isCharging)
            return;

        _isCharging = true;
        Creature* star = me->FindNearestCreature(NPC_IRON_STAR, 45.0f);
        if (!star)
            return;

        _star = star->GetGUID();
        me->StopMoving();
        FaceNow(me, star);
        DoCastSelf(SPELL_POWER_IRON_STAR);
        scheduler.Schedule(IsHeroic() ? 10s : 15s, [this](TaskContext /*context*/)
        {
            if (Creature* star = me->GetMap()->GetCreature(_star))
                SendAction(star, ACTION_ROLL_STAR);
            _star.Clear();
        });
    }

    ObjectGuid _star;
    bool _isCharging = false;
};

// 71985 - Kor'kron Iron Star: rolls through the chamber to the other side and goes off there.
struct npc_soo_garrosh_iron_star : public ScriptedAI
{
    npc_soo_garrosh_iron_star(Creature* creature) : ScriptedAI(creature)
    {
        MakeProp(me);
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_ROLL_STAR || _isRolling)
            return;

        _isRolling = true;
        Position const goal = PointFrom(me->GetPosition(), StarWay, me->GetOrientation());
        Movement::MoveSplineInit init(me);
        init.MoveTo(goal.GetPositionX(), goal.GetPositionY(), goal.GetPositionZ(), false);
        init.SetVelocity(StarSpeed);
        init.Launch();

        scheduler.Schedule(200ms, [this](TaskContext context)
        {
            RollOver();
            context.Repeat(200ms);
        });
        scheduler.Schedule(Milliseconds(uint32(StarWay / StarSpeed * float(IN_MILLISECONDS))),
            [this](TaskContext /*context*/)
        {
            scheduler.CancelAll();
            DoCastSelf(SPELL_EXPLODING_IRON_STAR, true);
            me->DespawnOrUnsummon(1s);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }

private:
    // The position of a creature on a spline is up to date only every few hundred milliseconds.
    void RollOver()
    {
        for (Player* player : GetFightersAt(me->GetMap(), PLACE_CHAMBER))
            if (me->GetExactDist2d(player) <= StarWidth && _hit.insert(player->GetGUID()).second)
            {
                if (IsBot(player))
                    StrikeSparing(me, player, SPELL_IRON_STAR_IMPACT, 25);
                else
                    me->CastSpell(player, SPELL_IRON_STAR_IMPACT, true);
            }

        for (uint32 entry : { NPC_WARBRINGER_KORKRON, NPC_WOLF_RIDER_FARSEER })
        {
            std::list<Creature*> guards;
            me->GetCreatureListWithEntryInGrid(guards, entry, StarWidth);
            for (Creature* guard : guards)
                if (guard->IsAlive() && _hit.insert(guard->GetGUID()).second)
                    guard->CastSpell(guard, SPELL_IRON_STAR_IMPACT_KORKRON, true);
        }
    }

    GuidSet _hit;
    bool _isRolling = false;
};

// 72154, 72198 - Desecrated Weapon. Garrosh's AI hurts those who stand on the ground around it: the less health it has,
// the smaller the spoiled ground. The empowered one cannot be destroyed and mends itself.
struct npc_soo_garrosh_weapon : public ScriptedAI
{
    npc_soo_garrosh_weapon(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatMovement(false);
        MakeSteadfast(me);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        ShowLook(me, IsEmpowered() ? SPELL_WEAPON_GROUND_EMPOWERED : SPELL_WEAPON_GROUND);
        if (!IsEmpowered())
        {
            // So that bots go for it.
            DoZoneInCombat();
            return;
        }

        scheduler.Schedule(600ms, [this](TaskContext context)
        {
            if (me->GetHealth() < me->GetMaxHealth())
                me->SetHealth(std::min<uint32>(me->GetMaxHealth(), me->GetHealth() + me->CountPctFromMaxHealth(1)));
            context.Repeat(600ms);
        });
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/,
        SpellSchoolMask /*school*/) override
    {
        if (IsEmpowered() && damage >= me->GetHealth())
            damage = me->GetHealth() - 1;
    }

    void JustDied(Unit* /*killer*/) override
    {
        HideLook(me, SPELL_WEAPON_GROUND);
        me->DespawnOrUnsummon(3s);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }

private:
    bool IsEmpowered() const
    {
        return me->GetEntry() == NPC_DESECRATED_WEAPON_EMPOWERED;
    }
};

// 72236, 72237, 72238 - Embodied Doubt, Fear and Despair: they feed Garrosh's shield in the realms.
struct npc_soo_garrosh_embodied : public ScriptedAI
{
    npc_soo_garrosh_embodied(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_COSMETIC_CHANNEL, true);
        if (me->GetEntry() == NPC_EMBODIED_FEAR)
            return;

        me->SetCombatMovement(false);
        me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_KNOCK_BACK, true);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        me->InterruptNonMeleeSpells(false);
        if (me->GetEntry() == NPC_EMBODIED_DOUBT && IsHeroic())
            events.ScheduleEvent(EVENT_DOUBT, 4s, 9500ms);
        else if (me->GetEntry() == NPC_EMBODIED_DESPAIR_GARROSH)
            events.ScheduleEvent(EVENT_DESPAIR, 2500ms, 5s);
    }

    // Heroic: when one Despair falls, the other one loses all restraint.
    void DoAction(int32 action) override
    {
        if (action != ACTION_JOIN_FIGHT)
            return;

        events.Reset();
        DoZoneInCombat();
        me->InterruptNonMeleeSpells(false);
        DoCastSelf(SPELL_ULTIMATE_DESPAIR);
    }

    void JustDied(Unit* /*killer*/) override
    {
        if (me->GetEntry() != NPC_EMBODIED_DESPAIR_GARROSH || !IsHeroic())
            return;

        std::list<Creature*> others;
        me->GetCreatureListWithEntryInGrid(others, me->GetEntry(), 100.0f);
        for (Creature* other : others)
            if (other != me)
                SendAction(other, ACTION_JOIN_FIGHT);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        switch (events.ExecuteEvent())
        {
            case EVENT_DOUBT:
                DoCastSelf(SPELL_EMBODIED_DOUBT);
                events.ScheduleEvent(EVENT_DOUBT, 4s, 9500ms);
                return;
            case EVENT_DESPAIR:
                DoCastSelf(SPELL_EMBODIED_DESPAIR);
                events.ScheduleEvent(EVENT_DESPAIR, 9s);
                return;
            default:
                break;
        }

        DoMeleeAttackIfReady();
    }

private:
    enum Events : uint32
    {
        EVENT_DOUBT = 1,
        EVENT_DESPAIR
    };
};

// 72272 - Minion of Y'Shaarj. Its death strengthens the others near it (145050, in the data). On heroic it strengthens
// itself and them with every tenth blow.
struct npc_soo_garrosh_minion : public ScriptedAI
{
    npc_soo_garrosh_minion(Creature* creature) : ScriptedAI(creature) { }

    void DamageDealt(Unit* /*victim*/, uint32& /*damage*/, DamageEffectType type, SpellSchoolMask /*school*/) override
    {
        if (type == DIRECT_DAMAGE && IsHeroic())
            ++_blows;
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        // Not out of the blow itself.
        scheduler.Update(diff);
        if (_blows >= 10)
        {
            _blows = 0;
            DoCastSelf(SPELL_EMPOWERING_CORRUPTION, true);
        }

        DoMeleeAttackIfReady();
    }

private:
    uint32 _blows = 0;
};

// 72215, 72228 - Heart of Y'Shaarj, in the chamber and in the realms.
struct npc_soo_garrosh_heart : public NullCreatureAI
{
    npc_soo_garrosh_heart(Creature* creature) : NullCreatureAI(creature) { }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/,
        SpellSchoolMask /*school*/) override
    {
        damage = 0;
    }
};

// 72239 - Sha Vortex: one in each realm. Whoever is there while no fight runs has lost his way.
struct npc_soo_garrosh_sha_vortex : public NullCreatureAI
{
    npc_soo_garrosh_sha_vortex(Creature* creature) : NullCreatureAI(creature),
        _instance(creature->GetInstanceScript()) { }

    void UpdateAI(uint32 diff) override
    {
        _timer += diff;
        if (_timer < 3000)
            return;

        _timer = 0;
        if (!_instance || IsFightRunning(_instance))
            return;

        for (GarroshPlace place : { PLACE_SERPENT, PLACE_SPRING, PLACE_CRANE })
            if (IsAt(place, me->GetPosition()))
                for (Player* player : GetFightersAt(me->GetMap(), place))
                    if (!player->GetMovementMgr().IsBeingTeleported())
                        Bring(player, Places[PLACE_CHAMBER].Arrival, 5.0f, 12.0f);
    }

private:
    InstanceScript* const _instance;
    uint32 _timer = 0;
};

// 73258 - Gunship Main Cannon, over Stormwind (heroic). It brings the raid home: some minutes after the victory, so
// that everybody can take his share, and soon if there is no fight.
struct npc_soo_garrosh_fleet_cannon : public NullCreatureAI
{
    npc_soo_garrosh_fleet_cannon(Creature* creature) : NullCreatureAI(creature),
        _instance(creature->GetInstanceScript()) { }

    void UpdateAI(uint32 diff) override
    {
        _timer += diff;
        if (_timer < 3000)
            return;

        _timer = 0;
        if (!_instance || IsFightRunning(_instance))
        {
            _waited = 0;
            return;
        }

        std::vector<Player*> strays;
        for (auto const& ref : me->GetMap()->GetPlayers())
            if (Player* player = ref.GetSource())
                if (!player->IsGameMaster() && !player->GetMovementMgr().IsBeingTeleported()
                    && IsAt(PLACE_STORMWIND, player->GetPosition()))
                    strays.push_back(player);
        if (strays.empty())
        {
            _waited = 0;
            return;
        }

        _waited += 3;
        bool const isWon = _instance->GetBossState(DATA_GARROSH_HELLSCREAM) == DONE;
        if (_waited < (isWon ? IsRaidOfBots(me->GetMap()) ? 60u : 240u : 9u))
            return;

        for (Player* player : strays)
            Bring(player, Places[PLACE_CHAMBER].Arrival, 5.0f, 12.0f);
    }

private:
    InstanceScript* const _instance;
    uint32 _timer = 0;
    uint32 _waited = 0;
};

// 73059 - Unstable Iron Star: rolls after somebody and goes off when it has reached him. Near Garrosh it stuns him,
// which is the only way to stop his rage. After a bot it does not roll: it goes for Garrosh.
struct npc_soo_garrosh_unstable_star : public ScriptedAI
{
    npc_soo_garrosh_unstable_star(Creature* creature) : ScriptedAI(creature)
    {
        MakeProp(me);
        MakeSteadfast(me);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        scheduler.Schedule(2s, [this](TaskContext context)
        {
            Roll();
            if (_hasGoneOff)
                return;

            _rollTime += 500;
            context.Repeat(500ms);
        });
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }

private:
    void Roll()
    {
        Creature* garrosh = nullptr;
        if (InstanceScript* instance = me->GetInstanceScript())
            garrosh = FindCreature(instance, DATA_GARROSH_HELLSCREAM);

        Player* target = ObjectAccessor::GetPlayer(*me, _target);
        if (!target || !target->IsAlive() || !IsAt(PLACE_STORMWIND, target->GetPosition())
            || _rollTime % (12 * IN_MILLISECONDS) == 0)
        {
            target = nullptr;
            for (Player* player : GetFightersAt(me->GetMap(), PLACE_STORMWIND))
                if (!target || me->GetExactDist2d(player) < me->GetExactDist2d(target))
                    target = player;
            _target = target ? target->GetGUID() : ObjectGuid::Empty;
            if (target)
                HoldAura(me, target, SPELL_IRON_STAR_FIXATE, 12s);
        }

        if (!target)
        {
            _hasGoneOff = true;
            me->DespawnOrUnsummon(1s);
            return;
        }

        bool const isBesideGarrosh = garrosh && garrosh->IsAlive() && me->IsWithinDist2d(garrosh, 10.0f);
        if (isBesideGarrosh || (!IsBot(target) && me->IsWithinDist2d(target, 3.0f)) || _rollTime >= 60000)
        {
            GoOff(isBesideGarrosh ? garrosh : nullptr);
            return;
        }

        WorldObject const* goal = IsBot(target) && garrosh ? static_cast<WorldObject*>(garrosh) : target;
        me->GetMotionMaster()->MovePoint(0, goal->GetPosition());
    }

    void GoOff(Creature* garrosh)
    {
        _hasGoneOff = true;
        me->GetMotionMaster()->Clear();
        me->StopMoving();
        DoCastSelf(SPELL_IRON_STAR_EXPLOSION, true);
        if (garrosh)
        {
            DoCastSelf(SPELL_IRON_STAR_STUN, true);
            SendAction(garrosh, ACTION_STAR_HITS);
        }
        me->DespawnOrUnsummon(1s);
    }

    ObjectGuid _target;
    uint32 _rollTime = 0;
    bool _hasGoneOff = false;
};

// 73483 - Thrall before the Heart of Y'Shaarj. He speaks once somebody is near (IntroZones of the instance script); the
// scene ends with Garrosh free to be attacked.
struct npc_soo_garrosh_thrall : public ScriptedAI
{
    npc_soo_garrosh_thrall(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript())
    {
        me->SetReactState(REACT_PASSIVE);
        if (_instance && _instance->GetData(DATA_GARROSH_PRE_EVENT) == DONE)
            scheduler.Schedule(1s, [this](TaskContext /*context*/)
            {
                DoCastSelf(SPELL_EXHAUSTED, true);
            });
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_START_INTRO || _hasBegun || !_instance
            || _instance->GetData(DATA_GARROSH_PRE_EVENT) == DONE)
            return;

        _hasBegun = true;
        Talk(TEXT_THRALL_PLEA);
        Let(TEXT_SCENE_HONOR, 12500ms);
        Let(TEXT_SCENE_TRUE_HORDE, 34300ms);
        Let(TEXT_SCENE_NO_ORC, 47800ms);
        scheduler.Schedule(66100ms, [this](TaskContext /*context*/)
        {
            Talk(TEXT_THRALL_ELEMENTS);
        });
        scheduler.Schedule(74300ms, [this](TaskContext /*context*/)
        {
            DoCastSelf(SPELL_CALL_OF_THE_ELEMENTS);
        });
        Let(TEXT_SCENE_FOOL, 80700ms);
        // The call is over after 12 seconds.
        scheduler.Schedule(87s, [this](TaskContext /*context*/)
        {
            me->InterruptNonMeleeSpells(false);
            SetEquipmentSlots(false, DoomhammerItem);
            Talk(TEXT_THRALL_NOT_ALONE);
        });
        Let(TEXT_SCENE_REAL_WARCHIEF, 93s);
        scheduler.Schedule(93100ms, [this](TaskContext /*context*/)
        {
            if (Creature* garrosh = GetGarrosh())
                garrosh->GetMotionMaster()->MovePoint(POINT_SCENE, SceneGarrosh);
        });
        scheduler.Schedule(95s, [this](TaskContext /*context*/)
        {
            me->GetMotionMaster()->MovePoint(POINT_SCENE, SceneThrall);
        });
        scheduler.Schedule(101s, [this](TaskContext /*context*/)
        {
            Meet();
        });
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }

private:
    // Stock: the hammer of the Thrall of Outland.
    static int32 constexpr DoomhammerItem = 12183;

    Creature* GetGarrosh() const
    {
        return FindCreature(_instance, DATA_GARROSH_HELLSCREAM);
    }

    void Let(uint8 text, Milliseconds time)
    {
        scheduler.Schedule(time, [this, text](TaskContext /*context*/)
        {
            if (Creature* garrosh = GetGarrosh())
                garrosh->AI()->Talk(text);
        });
    }

    void Meet()
    {
        Creature* garrosh = GetGarrosh();
        if (garrosh)
            FaceNow(me, garrosh);
        DoCastSelf(SPELL_ATTACK_GARROSH, true);
        _instance->SetData(DATA_GARROSH_PRE_EVENT, DONE);
        if (garrosh)
        {
            FaceNow(garrosh, me);
            garrosh->CastSpell(garrosh, SPELL_ATTACK_THRALL, true);
            garrosh->SetReactState(REACT_AGGRESSIVE);
            garrosh->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        }
        scheduler.Schedule(2500ms, [this](TaskContext /*context*/)
        {
            DoCastSelf(SPELL_EXHAUSTED, true);
        });
    }

    InstanceScript* const _instance;
    bool _hasBegun = false;
};

// 144583 - Ancestral Chain Heal: for the Kor'kron, not for Garrosh and his weapons.
class spell_soo_garrosh_chain_heal : public SpellScript
{
    PrepareSpellScript(spell_soo_garrosh_chain_heal);

    void HandleHit()
    {
        Unit* target = GetHitUnit();
        if (target && target->GetEntry() != NPC_WARBRINGER_KORKRON && target->GetEntry() != NPC_WOLF_RIDER_FARSEER
            && target->GetEntry() != NPC_SIEGE_ENGINEER)
            SetHitHeal(0);
    }

    void Register() override
    {
        OnHit += SpellHitFn(spell_soo_garrosh_chain_heal::HandleHit);
    }
};

// 144798 - Exploding Iron Star: the farther away, the less it hurts, down to 15 % at 45 yards.
class spell_soo_garrosh_exploding_star : public SpellScript
{
    PrepareSpellScript(spell_soo_garrosh_exploding_star);

    void HandleHit()
    {
        Unit* target = GetHitUnit();
        if (!target)
            return;

        float const distance = std::min(GetCaster()->GetExactDist2d(target), 45.0f);
        SetHitDamage(SpareBot(target, int32(GetHitDamage() * (1.0f - 0.85f * distance / 45.0f)), 15));
    }

    void Register() override
    {
        OnHit += SpellHitFn(spell_soo_garrosh_exploding_star::HandleHit);
    }
};

// 144989 - Whirling Corruption: twice a second for six seconds. Full within 8 yards, about a third from 30 yards on.
class spell_soo_garrosh_whirling : public SpellScript
{
    PrepareSpellScript(spell_soo_garrosh_whirling);

    void HandleHit()
    {
        Unit* target = GetHitUnit();
        if (!target)
            return;

        float const distance = std::clamp(GetCaster()->GetExactDist2d(target), 8.0f, 30.0f);
        float const factor = IsBot(target) ? 0.35f : 1.0f - 0.65f * (distance - 8.0f) / 22.0f;
        SetHitDamage(SpareBot(target, int32(GetHitDamage() * factor), 5));
    }

    void Register() override
    {
        OnHit += SpellHitFn(spell_soo_garrosh_whirling::HandleHit);
    }
};

// 144969 - Annihilate: nobody survives in front of him. Bots do not get out of the way: the cone spares them.
class spell_soo_garrosh_annihilate : public SpellScript
{
    PrepareSpellScript(spell_soo_garrosh_annihilate);

    void FilterCone(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject* target)
        {
            return !target->IsPlayer() || IsBot(target->ToPlayer());
        });
    }

    void FilterAll(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject* target) { return !target->IsPlayer(); });
    }

    void HandleHit()
    {
        if (Unit* target = GetHitUnit())
            SetHitDamage(SpareBot(target, GetHitDamage(), 8));
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_soo_garrosh_annihilate::FilterCone, EFFECT_0,
            TARGET_UNIT_CONE_ENEMY_104);
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_soo_garrosh_annihilate::FilterAll, EFFECT_1,
            TARGET_UNIT_SRC_AREA_ENEMY);
        OnHit += SpellHitFn(spell_soo_garrosh_annihilate::HandleHit);
    }
};

// 145276, 147342, 149347 - what the Embodied throw at everybody. A raid interrupts it or takes it with the gifts of the
// fallen ones; bots do so by chance only.
class spell_soo_garrosh_embodied : public SpellScript
{
    PrepareSpellScript(spell_soo_garrosh_embodied);

    void HandleHit()
    {
        if (Unit* target = GetHitUnit())
            SetHitDamage(SpareBot(target, GetHitDamage(), 8));
    }

    void Register() override
    {
        OnHit += SpellHitFn(spell_soo_garrosh_embodied::HandleHit);
    }
};

// 145195 - Empowered Gripping Despair: when it ends, half of it strikes everybody and makes the next time worse.
class spell_soo_garrosh_empowered_despair : public AuraScript
{
    PrepareAuraScript(spell_soo_garrosh_empowered_despair);

    void Explode(AuraEffect const* aurEff, AuraEffectHandleModes /*mode*/)
    {
        // Taken off by a script: the fight or the phase is over.
        if (GetTargetApplication()->GetRemoveMode() == AURA_REMOVE_BY_DEFAULT)
            return;

        Unit* garrosh = GetCaster();
        InstanceScript* instance = GetUnitOwner()->GetInstanceScript();
        if (!garrosh || !garrosh->IsAlive() || !instance || !IsFightRunning(instance))
            return;

        // The number holds all stacks already.
        int32 const damage = aurEff->GetAmount() / 2;
        for (Player* player : GetFightersAt(garrosh->GetMap(), PLACE_CHAMBER))
        {
            StrikeFor(garrosh, player, SPELL_EXPLOSIVE_DESPAIR, damage);
            if (player->IsAlive())
                garrosh->AddAura(SpellFor(garrosh, SPELL_EXPLOSIVE_DESPAIR_DEBUFF), player);
        }
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_soo_garrosh_empowered_despair::Explode, EFFECT_0,
            SPELL_AURA_PERIODIC_DAMAGE, AURA_EFFECT_HANDLE_REAL);
    }
};

// 145071, 145175 - Touch of Y'Shaarj: nobody dies by the hands of his friends.
class spell_soo_garrosh_touch : public AuraScript
{
    PrepareAuraScript(spell_soo_garrosh_touch);

    void CalculateAmount(AuraEffect const* /*aurEff*/, int32& amount, bool& canBeRecalculated)
    {
        // Never used up.
        canBeRecalculated = false;
        amount = -1;
    }

    void Absorb(AuraEffect* /*aurEff*/, DamageInfo& dmgInfo, uint32& absorbAmount)
    {
        uint32 const health = GetUnitOwner()->GetHealth();
        absorbAmount = dmgInfo.GetDamage() >= health ? dmgInfo.GetDamage() - health + 1 : 0;
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_soo_garrosh_touch::CalculateAmount, EFFECT_0,
            SPELL_AURA_SCHOOL_ABSORB);
        OnEffectAbsorb += AuraEffectAbsorbFn(spell_soo_garrosh_touch::Absorb, EFFECT_0);
    }
};

// 145599 - Touch of Y'Shaarj, cast by a charmed player on somebody who is still himself.
class spell_soo_garrosh_touch_spread : public SpellScript
{
    PrepareSpellScript(spell_soo_garrosh_touch_spread);

    void HandleScript(SpellEffIndex /*effIndex*/)
    {
        InstanceScript* instance = GetCaster()->GetInstanceScript();
        if (!instance || !GetHitPlayer())
            return;

        if (Creature* garrosh = FindCreature(instance, DATA_GARROSH_HELLSCREAM))
            garrosh->AI()->SetGUID(GetHitPlayer()->GetGUID());
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_soo_garrosh_touch_spread::HandleScript, EFFECT_0,
            SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 147135 - Bombardment: the ground burns where the bomb has come down.
class spell_soo_garrosh_bombardment : public SpellScript
{
    PrepareSpellScript(spell_soo_garrosh_bombardment);

    void HandleLanding(SpellEffIndex /*effIndex*/)
    {
        InstanceScript* instance = GetCaster()->GetInstanceScript();
        WorldLocation const* place = GetHitDest();
        if (!instance || !place)
            return;

        if (Creature* garrosh = FindCreature(instance, DATA_GARROSH_HELLSCREAM))
            if (garrosh->IsAlive() && IsFightRunning(instance))
                CAST_AI(boss_soo_garrosh, garrosh->AI())->BurnGround(*place);
    }

    void HandleHit()
    {
        if (Unit* target = GetHitUnit())
            SetHitDamage(SpareBot(target, GetHitDamage(), 15));
    }

    void Register() override
    {
        OnEffectHit += SpellEffectFn(spell_soo_garrosh_bombardment::HandleLanding, EFFECT_0,
            SPELL_EFFECT_SCHOOL_DAMAGE);
        OnHit += SpellHitFn(spell_soo_garrosh_bombardment::HandleHit);
    }
};
}

void AddSC_boss_soo_garrosh_hellscream_dc()
{
    RegisterSoOCreatureAI(boss_soo_garrosh);
    RegisterSoOCreatureAI(npc_soo_garrosh_guard);
    RegisterSoOCreatureAI(npc_soo_garrosh_engineer);
    RegisterSoOCreatureAI(npc_soo_garrosh_iron_star);
    RegisterSoOCreatureAI(npc_soo_garrosh_weapon);
    RegisterSoOCreatureAI(npc_soo_garrosh_embodied);
    RegisterSoOCreatureAI(npc_soo_garrosh_minion);
    RegisterSoOCreatureAI(npc_soo_garrosh_heart);
    RegisterSoOCreatureAI(npc_soo_garrosh_sha_vortex);
    RegisterSoOCreatureAI(npc_soo_garrosh_fleet_cannon);
    RegisterSoOCreatureAI(npc_soo_garrosh_unstable_star);
    RegisterSoOCreatureAI(npc_soo_garrosh_thrall);

    RegisterSpellScript(spell_soo_garrosh_chain_heal);
    RegisterSpellScript(spell_soo_garrosh_exploding_star);
    RegisterSpellScript(spell_soo_garrosh_whirling);
    RegisterSpellScript(spell_soo_garrosh_annihilate);
    RegisterSpellScript(spell_soo_garrosh_embodied);
    RegisterSpellScript(spell_soo_garrosh_empowered_despair);
    RegisterSpellScript(spell_soo_garrosh_touch);
    RegisterSpellScript(spell_soo_garrosh_touch_spread);
    RegisterSpellScript(spell_soo_garrosh_bombardment);
}
