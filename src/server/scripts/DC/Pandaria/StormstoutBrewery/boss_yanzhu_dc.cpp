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
 * Stormstout Brewery: Uncle Gao's brews, Yan-Zhu the Uncasked, the alementals and the outro with Chen.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/StormstoutBrewery/boss_yanzhu_the_uncasked.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 * Uncle Gao at his pot (face it, stir two seconds later) follows the pandaria_5.4.8 tree (alexkulya).
 *
 *   npc_uncle_gao                  59074 Uncle Gao
 *   npc_chen_yanzhu                64361 Chen Stormstout (the tasting room copy)
 *   boss_yanzhu                    59479 Yan-Zhu the Uncasked
 *   npc_yeasty_alemental           59494
 *   npc_sudsy_alemental            59522
 *   npc_fizzy_alemental            59520
 *   npc_bloated_alemental          59518
 *   npc_stout_alemental            59519
 *   npc_bubbling_alemental         59521
 *   npc_suds_trigger               56748 (the Suds pool)
 *   npc_bubble_shield              65522
 *   npc_fizzy_bubble               59799
 *   npc_wall_of_suds               59512
 *   spell_blackout_brew            106851 Blackout Brew
 *   spell_bloat_aura               106546 Bloat
 *   spell_carbonation              114386 Carbonation
 *   spell_fizzi_buble              114459 Fizzy Bubbles
 *   spell_ssb_gushing_brew         106560 Gushing Brew (DC; bound by the SQL proposal, not by the dungeon SQL)
 *
 * DC deltas vs LoA:
 *   * Uncle Gao brews what LoA's code brewed in practice: 4 Fizzy, then 9 Bubbling, then 2 Bloated alementals.
 *     LoA picked each wave from a pair by GetData(3..5): 3 is the hozen count (non-zero after Ook-Ook, so the
 *     Bubbling one), 4 and 5 are always 0 (Fizzy, Bloated). The instance gives Yan-Zhu the matching Bubbling, Fizzy
 *     and Bloating brews; he puts them back on after an evade (AC's evade strips them, LoA's kept dummy auras).
 *   * A wave is over when its alementals are dead or gone (LoA waited for ones whose corpse had despawned).
 *   * Gao stirs with an emote state that he drops when he walks; LoA sent the state emote as a one-shot.
 *   * Yan-Zhu's Brew Bolt is 115652 (one target, 50 yards): LoA's 114548 hits every player in the map (radius
 *     index 28). He does not move; with his victim out of reach he bolts a random player in range instead (LoA
 *     turned to another unit, which the threat list took back at the next update). He gets no spellclick flag.
 *   * Bubble Shields float around their owner; the shield auras' vehicles (2067, 2420) do not exist in 3.3.5 and are
 *     not needed. LoA put Yan-Zhu's eight 8 yards up, out of everybody's melee reach; the seats of vehicle 2067 are a
 *     low ring just outside his body, and so are they here.
 *   * Bloat (106546): its vehicle (2066) does not exist, so the two Bloated Stalkers cannot ride the player. They are
 *     kept in front of and behind the player (every 250 ms), facing away from it, and spray Gushing Brew until Bloat
 *     ends. Gushing Brew (106560) hits every unit in its cone (the dump has no conditions); spell_ssb_gushing_brew,
 *     bound by the SQL proposal, keeps it on the players' side and off the bloated player.
 *   * The Fizzy alementals' Carbonation (116162) summons the Carbonate Trigger (56746), which has no template in DC:
 *     the alemental puts an untargetable Bloated Stalker (59482) with the trigger's pulse (116168) at the target.
 *   * The bolt casters (yeasty, bubbling) chase a victim that leaves bolt range; LoA's SetCombatMovement(true) plus
 *     AttackStart on the victim they already attacked never started a chase.
 *   * Not ported (unbound in the dungeon SQL, or dead code in LoA): Wall of Suds as Yan-Zhu's ability and the Sudsy
 *     jump controller (never scheduled), npc_carbonate_trigger, spell_brew_finale, spell_wall_of_suds,
 *     spell_brew_finale_wheat_effect. npc_wall_of_suds is ported for its binding; nothing summons it.
 */

#include "CreatureScript.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "TemporarySummon.h"
#include "stormstout_brewery_dc.h"
#include <algorithm>
#include <cmath>
#include <list>

namespace StormstoutBrewery::YanZhu
{
enum Spells
{
    // Uncle Gao
    SPELL_BREW_FINALE_WHEAT         = 128253,
    SPELL_BREW_FINALE_MEDIUM        = 128255,
    SPELL_BREW_FINALE_DARK          = 128257,
    SPELL_SMALL_SPAWN               = 128242,
    SPELL_MEDIUM_SPAWN              = 128243,
    SPELL_LARGE_SPAWN               = 128244,

    // Yan-Zhu
    SPELL_BLACKOUT                  = 106851,
    SPELL_BLACKOUT_DRUNK            = 106857,
    SPELL_BREW_BOLT_YANZHU          = 115652,   // LoA: 114548, which reaches the whole map
    SPELL_BLOAT                     = 106546,
    SPELL_CARBONATION               = 115003,
    SPELL_BUBBLE_SHIELD_YANZHU      = 106563,

    // Alementals
    SPELL_BREW_BOLT_LIGHT           = 116155,   // yeasty, bubbling
    SPELL_BREW_BOLT_MEDIUM          = 115650,   // sudsy, fizzy
    SPELL_BREW_BOLT_HEAVY           = 115652,   // bloated, stout
    SPELL_FERMENT                   = 106859,
    SPELL_SUDS                      = 116178,
    SPELL_SUDS_AURA                 = 116179,
    SPELL_CARBONATE_AURA            = 116168,   // the Carbonate Trigger's pulse
    SPELL_BUBBLE_SHIELD_ALEMENTAL   = 128708,

    // Bloat, Fizzy Bubble, Wall of Suds
    SPELL_BLOATED                   = 106549,   // the stalkers' Gushing Brew (106560) every 500 ms
    SPELL_FIZZY_BUBBLE_VISUAL       = 114458,
    SPELL_FIZZY_BUBBLE_FLIGHT       = 114459,
    SPELL_WALL_OF_SUDS              = 114467
};

enum Events
{
    // Uncle Gao
    EVENT_GAO_SUMMONING             = 1,
    EVENT_GAO_SPELLCASTING,
    EVENT_GAO_CRAFT_ANIMATION,
    EVENT_GAO_NEXT_POT,
    EVENT_GAO_POT_ANIMATION,
    EVENT_GAO_UPDATE_ENCOUNTER,
    EVENT_GAO_MOVECHECK,
    EVENT_GAO_OUTRO_1,
    EVENT_GAO_OUTRO_2,
    EVENT_GAO_OUTRO_3,
    EVENT_GAO_OUTRO_4,
    EVENT_GAO_OUTRO_5,
    EVENT_GAO_OUTRO_6,
    EVENT_GAO_OUTRO_7,
    EVENT_GAO_PLACE_DONE,

    // Chen
    EVENT_CHEN_MOVECHECK,
    EVENT_CHEN_MOVEBOSS,
    EVENT_CHEN_CARE,
    EVENT_CHEN_OUTRO_1,
    EVENT_CHEN_OUTRO_2,
    EVENT_CHEN_PLACE_DONE,

    // Yan-Zhu
    EVENT_BLOAT,
    EVENT_BLACKOUT,
    EVENT_ADDS,
    EVENT_BUBBLE_SHIELD,
    EVENT_CARBONATION,

    // Alementals
    EVENT_FERMENT,
    EVENT_SUDS,
    EVENT_BREW_BOLT,
    EVENT_ALEMENTAL_CARBONATION,
    EVENT_ALEMENTAL_BLOAT,
    EVENT_ALEMENTAL_BLACKOUT,
    EVENT_ALEMENTAL_BUBBLE_SHIELD,
    EVENT_PATROL_MOVE,

    // Suds pool, Fizzy Bubble
    EVENT_TRIGGER_DESPAWN,
    EVENT_TRIGGER_AURA
};

enum GaoTexts
{
    TALK_GAO_SUMMON_1               = 0,
    TALK_GAO_SUMMON_2               = 1,
    TALK_GAO_SUMMON_3               = 2,
    TALK_GAO_SUMMON_BOSS            = 3,
    TALK_GAO_BOSS_DEATH             = 4,
    TALK_GAO_OUTRO_1                = 5,
    TALK_GAO_OUTRO_2                = 6,
    TALK_GAO_OUTRO_3                = 7,
    TALK_GAO_OUTRO_4                = 8,
    TALK_GAO_OUTRO_5                = 9,
    TALK_GAO_OUTRO_6                = 10
};

enum ChenTexts
{
    TALK_CHEN_CARE                  = 0,
    TALK_CHEN_COST                  = 1,
    TALK_CHEN_VIRMEN                = 2,
    TALK_CHEN_FIRE                  = 3
};

// DoAction ids (LoA's values)
enum GaoActions
{
    ACTION_GAO_START_OUTRO          = 0,    // Yan-Zhu died
    ACTION_GAO_OUTRO_3              = 1,
    ACTION_GAO_OUTRO_4              = 2,
    ACTION_GAO_OUTRO_6              = 3,
    ACTION_GAO_START_BOSS           = 4,
    ACTION_GAO_SUMMON_BOSS          = 5
};

enum ChenActions
{
    ACTION_CHEN_INIT                = 0,
    ACTION_CHEN_OUTRO_1             = 1,
    ACTION_CHEN_OUTRO_2             = 2,
    ACTION_CHEN_OUTRO_3             = 3,
    ACTION_CHEN_PLACE               = 4     // Yan-Zhu is done: stand where the outro ends
};

enum GaoStages
{
    STAGE_MEDIUM_ADDS               = 0,
    STAGE_SMALL_ADDS,
    STAGE_LARGE_ADDS,
    STAGE_BOSS
};

enum Points
{
    // Uncle Gao and Chen walk to their waypoint index; 0 (Gao) and 1 (Chen) are the spot beside Yan-Zhu.
    POINT_GAO_POT                   = 101,
    POINT_WALL_OF_SUDS_END          = 1
};

// Uncle Gao's three waves (see the deltas above).
uint32 const MediumAddEntry         = NPC_FIZZY_ALEMENTAL;
uint32 const SmallAddEntry          = NPC_BUBBLING_ALEMENTAL;
uint32 const LargeAddEntry          = NPC_BLOATED_ALEMENTAL;

float const GaoStartRange           = 30.0f;    // LoA: a player within 30 yards...
float const GaoStartMinZ            = 160.0f;   // ...up on the tasting room floor
float const OutroStopDistance       = 1.5f;
uint32 const AddCorpseMinMs         = 14000;
uint32 const AddCorpseMaxMs         = 24000;
uint32 const YanZhuCorpseMs         = 300000;   // 5 minutes
float const BrewBoltRange           = 50.0f;    // SpellRange 37
uint8 const BubbleShieldCount       = 8;
float const BubbleShieldDistance    = 5.0f;     // outside Yan-Zhu's body
float const BubbleShieldHeight      = 3.0f;     // in melee reach (a shield's combat reach is 4.5 yards)
uint8 const AlementalShieldCount    = 2;
uint8 const YeastyAddCount          = 8;
uint8 const FizzyBubbleCount        = 6;
uint32 const FizzyBubbleLifetimeMs  = 12000;
float const CarbonationSafeHeight   = 4.9f;     // a player this far above Yan-Zhu rides a Fizzy Bubble
uint8 const BlackoutStackLimit      = 10;
uint32 const BloatedStalkerLifeMs   = 30000;    // Bloat's duration
float const BloatedStalkerDistance  = 1.0f;
Milliseconds const BloatedStalkerStep = 250ms;
uint32 const CarbonatePoolLifeMs    = 8200;     // LoA's Carbonate Trigger despawn
float const KinPullRange            = 10.0f;
float const WallOfSudsTravel        = 90.0f;

Position const GaoWaypoints[4] =
{
    { 0.0f, 0.0f, 0.0f, 0.0f },                 // beside Yan-Zhu, worked out at his death
    { -703.3f, 1187.5f, 166.7f, 0.0f },
    { -707.4f, 1189.8f, 166.7f, 0.0f },
    { -709.6f, 1185.0f, 166.7f, 4.905f }
};
uint32 const GaoLastWaypoint        = 3;

Position const ChenWaypoints[3] =
{
    { -673.7f, 1155.7f, 166.7f, 0.0f },
    { 0.0f, 0.0f, 0.0f, 0.0f },                 // beside Yan-Zhu, worked out when he gets there
    { -708.1f, 1180.2f, 166.7f, 1.832f }
};
uint32 const ChenLastWaypoint       = 2;

Position const LargeBrewPos[2] =
{
    { -702.09f, 1158.76f, 166.22f, 0.24f },
    { -704.20f, 1166.94f, 166.22f, 0.24f }
};

Position const SmallBrewPos[9] =
{
    { -709.23f, 1152.57f, 166.22f, 0.17f },
    { -711.52f, 1160.55f, 166.22f, 0.17f },
    { -713.58f, 1168.67f, 166.22f, 0.17f },
    { -701.03f, 1154.85f, 166.22f, 0.17f },
    { -703.38f, 1162.76f, 166.22f, 0.17f },
    { -705.75f, 1170.97f, 166.22f, 0.17f },
    { -693.20f, 1157.04f, 166.22f, 0.17f },
    { -695.33f, 1165.07f, 166.22f, 0.17f },
    { -697.44f, 1173.05f, 166.22f, 0.17f }
};

Position const MiddleBrewPos[4] =
{
    { -700.52f, 1167.84f, 166.22f, 0.25f },
    { -698.25f, 1159.97f, 166.22f, 0.25f },
    { -708.61f, 1165.69f, 166.22f, 0.25f },
    { -706.43f, 1157.70f, 166.22f, 0.25f }
};

Position const YanZhuPos            = { -703.44f, 1162.43f, 166.22f, 0.24f };
Position const GaoPotPos            = { -676.96f, 1193.96f, 166.79f, 1.82f };

uint32 const BrewSpells[3]          = { SPELL_BREW_FINALE_WHEAT, SPELL_BREW_FINALE_MEDIUM, SPELL_BREW_FINALE_DARK };

void DoActionOn(InstanceScript* instance, uint32 type, int32 action)
{
    if (!instance)
        return;

    if (Creature* creature = instance->GetCreature(type))
        if (creature->IsAIEnabled)
            creature->AI()->DoAction(action);
}

// The ground under (x, y), searched from just above the object; the object's height where there is none.
float GetGroundZ(WorldObject const* object, float x, float y)
{
    float const z = object->GetMap()->GetHeight(x, y, object->GetPositionZ() + 2.0f, true, 100.0f);
    return z > INVALID_HEIGHT ? z : object->GetPositionZ();
}

// LoA's outro walk: towards the target, stopping OutroStopDistance yards short of it.
void MoveBeside(Creature* walker, Creature const* target, uint32 pointId)
{
    float const distance = std::max(0.0f, walker->GetDistance(target) - OutroStopDistance);
    float x = 0.0f;
    float y = 0.0f;
    DCPandariaSSB::GetPositionWithDistInOrientation(walker, distance, walker->GetAngle(target), x, y);
    walker->GetMotionMaster()->MovePoint(pointId, x, y, GetGroundZ(walker, x, y));
}

// Bloat: a Bloated Stalker stays BloatedStalkerDistance yards in front of (angleOffset 0) or behind (pi) the bloated
// unit, facing away from it, so that its Gushing Brew cone points outward (LoA seated it on the unit). The event lives
// in the stalker's own event queue, so the stalker is valid whenever it runs.
void KeepBloatedStalkerInPlace(Creature* stalker, ObjectGuid bloatedGuid, float angleOffset)
{
    Unit* bloated = ObjectAccessor::GetUnit(*stalker, bloatedGuid);
    if (!bloated || !bloated->IsAlive() || !bloated->HasAura(SPELL_BLOAT))
    {
        stalker->DespawnOrUnsummon();
        return;
    }

    float const orientation = Position::NormalizeOrientation(bloated->GetOrientation() + angleOffset);
    float x = 0.0f;
    float y = 0.0f;
    DCPandariaSSB::GetPositionWithDistInOrientation(bloated, BloatedStalkerDistance, orientation, x, y);
    float const z = bloated->GetPositionZ();

    if (stalker->GetExactDist(x, y, z) > 0.25f || std::fabs(stalker->GetOrientation() - orientation) > 0.05f)
        stalker->NearTeleportTo(x, y, z, orientation);

    stalker->m_Events.AddEventAtOffset([stalker, bloatedGuid, angleOffset]()
    {
        KeepBloatedStalkerInPlace(stalker, bloatedGuid, angleOffset);
    }, BloatedStalkerStep);
}

// The Fizzy alementals' Carbonation pool: LoA's Carbonate Trigger (56746) has no template in DC, so an untargetable
// Bloated Stalker on the alemental's side carries the trigger's pulse for the trigger's lifetime.
void SummonCarbonatePool(Creature* alemental, Unit const* target)
{
    TempSummon* pool = alemental->SummonCreature(NPC_BLOATED_STALKER, target->GetPosition(), TEMPSUMMON_TIMED_DESPAWN,
        CarbonatePoolLifeMs);
    if (!pool)
        return;

    pool->SetFaction(alemental->GetFaction());
    pool->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
    pool->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
    pool->SetReactState(REACT_PASSIVE);
    pool->CastSpell(pool, SPELL_CARBONATE_AURA, true);
}

struct npc_uncle_gao : public ScriptedAI
{
    npc_uncle_gao(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()) { }

    void InitializeAI() override
    {
        // LoA placed him where the outro ends from Reset. He is still being added to the map here, so the teleport
        // waits a second.
        if (_instance && _instance->GetBossState(DATA_YAN_ZHU) == DONE)
        {
            _encounterStarted = true;
            events.ScheduleEvent(EVENT_GAO_PLACE_DONE, 1s);
        }

        ScriptedAI::InitializeAI();
    }

    void Reset() override { }

    void MoveInLineOfSight(Unit* who) override
    {
        if (_encounterStarted || !who->IsPlayer())
            return;

        if (me->IsWithinDist(who, GaoStartRange) && who->GetPositionZ() > GaoStartMinZ)
            StartEncounter();
    }

    void JustSummoned(Creature* summon) override
    {
        DoZoneInCombat(summon);
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_GAO_START_OUTRO:
                StartOutro();
                break;
            case ACTION_GAO_OUTRO_3:
                events.ScheduleEvent(EVENT_GAO_OUTRO_3, 6s);
                break;
            case ACTION_GAO_OUTRO_4:
                events.ScheduleEvent(EVENT_GAO_OUTRO_4, 5300ms);
                break;
            case ACTION_GAO_OUTRO_6:
                events.ScheduleEvent(EVENT_GAO_OUTRO_6, 3800ms);
                break;
            case ACTION_GAO_START_BOSS:
                if (!_encounterStarted)
                    StartEncounter();
                break;
            case ACTION_GAO_SUMMON_BOSS:
                AdvanceEncounter();
                break;
            default:
                break;
        }
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE)
            return;

        switch (id)
        {
            case 0:     // beside Yan-Zhu's remains
                ++_waypoint;
                me->SetStandState(UNIT_STAND_STATE_KNEEL);
                events.ScheduleEvent(EVENT_GAO_OUTRO_1, 3300ms);
                break;
            case 1:
            case 2:
                ++_waypoint;
                events.ScheduleEvent(EVENT_GAO_MOVECHECK, 100ms);
                break;
            case 3:
                ++_waypoint;
                me->SetFacingTo(GaoWaypoints[GaoLastWaypoint].GetOrientation());
                events.ScheduleEvent(EVENT_GAO_OUTRO_7, 3400ms);
                break;
            case POINT_GAO_POT:
                me->SetFacingTo(GaoPotPos.GetOrientation());
                events.ScheduleEvent(EVENT_GAO_POT_ANIMATION, 2s);
                break;
            default:
                break;
        }
    }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);

        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_GAO_SUMMONING:
                    events.ScheduleEvent(EVENT_GAO_UPDATE_ENCOUNTER, 3s);
                    SummonStage();
                    break;
                case EVENT_GAO_SPELLCASTING:
                    DoBrewFinale();
                    break;
                case EVENT_GAO_CRAFT_ANIMATION:
                case EVENT_GAO_POT_ANIMATION:
                    me->SetEmoteState(EMOTE_STATE_USE_STANDING);
                    break;
                case EVENT_GAO_NEXT_POT:
                    me->SetEmoteState(EMOTE_ONESHOT_NONE);
                    me->GetMotionMaster()->MovePoint(POINT_GAO_POT, GaoPotPos);
                    break;
                case EVENT_GAO_UPDATE_ENCOUNTER:
                    events.Repeat(1s);
                    UpdateWave();
                    break;
                case EVENT_GAO_MOVECHECK:
                    if (_waypoint >= 1 && _waypoint <= GaoLastWaypoint)
                        me->GetMotionMaster()->MovePoint(_waypoint, GaoWaypoints[_waypoint]);
                    break;
                case EVENT_GAO_OUTRO_1:
                    Talk(TALK_GAO_OUTRO_1);
                    events.ScheduleEvent(EVENT_GAO_OUTRO_2, 8900ms);
                    break;
                case EVENT_GAO_OUTRO_2:
                    Talk(TALK_GAO_OUTRO_2);
                    me->SetStandState(UNIT_STAND_STATE_STAND);

                    // Chen's part of the outro
                    if (Creature* chen = _instance ? _instance->GetCreature(DATA_CHEN_YANZHU) : nullptr)
                    {
                        chen->SetVisible(true);
                        chen->SetNpcFlag(UNIT_NPC_FLAG_QUESTGIVER);
                    }
                    DoActionOn(_instance, DATA_CHEN_YANZHU, ACTION_CHEN_INIT);
                    break;
                case EVENT_GAO_OUTRO_3:
                    Talk(TALK_GAO_OUTRO_3);
                    DoActionOn(_instance, DATA_CHEN_YANZHU, ACTION_CHEN_OUTRO_1);
                    break;
                case EVENT_GAO_OUTRO_4:
                    Talk(TALK_GAO_OUTRO_4);
                    DoActionOn(_instance, DATA_CHEN_YANZHU, ACTION_CHEN_OUTRO_2);
                    events.ScheduleEvent(EVENT_GAO_OUTRO_5, 6600ms);
                    break;
                case EVENT_GAO_OUTRO_5:
                    Talk(TALK_GAO_OUTRO_5);
                    me->SetWalk(true);
                    events.ScheduleEvent(EVENT_GAO_MOVECHECK, 100ms);
                    break;
                case EVENT_GAO_OUTRO_6:
                    Talk(TALK_GAO_OUTRO_6);
                    break;
                case EVENT_GAO_OUTRO_7:
                    DoActionOn(_instance, DATA_CHEN_YANZHU, ACTION_CHEN_OUTRO_3);
                    break;
                case EVENT_GAO_PLACE_DONE:
                {
                    Position end = GaoWaypoints[GaoLastWaypoint];
                    me->NearTeleportTo(end);
                    me->SetHomePosition(end);
                    DoActionOn(_instance, DATA_CHEN_YANZHU, ACTION_CHEN_PLACE);
                    break;
                }
                default:
                    break;
            }
        }
    }

private:
    void StartEncounter()
    {
        _encounterStarted = true;
        _encounterStage = 0;
        AdvanceEncounter();
    }

    void AdvanceEncounter()
    {
        events.CancelEvent(EVENT_GAO_UPDATE_ENCOUNTER);

        switch (_encounterStage)
        {
            case 0:
                events.ScheduleEvent(EVENT_GAO_SUMMONING, 9s);
                events.ScheduleEvent(EVENT_GAO_SPELLCASTING, 5s);
                events.ScheduleEvent(EVENT_GAO_NEXT_POT, 20s);
                TalkAndBrew(TALK_GAO_SUMMON_1);
                break;
            case 1:
                events.ScheduleEvent(EVENT_GAO_SUMMONING, 12s);
                events.ScheduleEvent(EVENT_GAO_SPELLCASTING, 7s);
                TalkAndBrew(TALK_GAO_SUMMON_2);
                break;
            case 2:
                events.ScheduleEvent(EVENT_GAO_SUMMONING, 9s);
                events.ScheduleEvent(EVENT_GAO_SPELLCASTING, 5s);
                TalkAndBrew(TALK_GAO_SUMMON_3);
                break;
            case 3:
                events.ScheduleEvent(EVENT_GAO_SPELLCASTING, 100ms);
                events.ScheduleEvent(EVENT_GAO_SUMMONING, 5100ms);
                break;
            default:
                return;     // Yan-Zhu is out
        }

        ++_encounterStage;
    }

    void TalkAndBrew(uint8 textGroup)
    {
        Talk(textGroup);
        events.ScheduleEvent(EVENT_GAO_CRAFT_ANIMATION, 2100ms);
    }

    // The stage AdvanceEncounter just started is _encounterStage - 1.
    void SummonStage()
    {
        switch (_encounterStage - 1)
        {
            case STAGE_MEDIUM_ADDS:
                SummonWave(MediumAddEntry, MiddleBrewPos, SPELL_MEDIUM_SPAWN);
                break;
            case STAGE_SMALL_ADDS:
                SummonWave(SmallAddEntry, SmallBrewPos, SPELL_SMALL_SPAWN);
                break;
            case STAGE_LARGE_ADDS:
                SummonWave(LargeAddEntry, LargeBrewPos, SPELL_LARGE_SPAWN);
                break;
            case STAGE_BOSS:
                events.CancelEvent(EVENT_GAO_UPDATE_ENCOUNTER);
                TalkAndBrew(TALK_GAO_SUMMON_BOSS);
                if (TempSummon* yanZhu = me->SummonCreature(NPC_YAN_ZHU, YanZhuPos, TEMPSUMMON_CORPSE_TIMED_DESPAWN,
                    YanZhuCorpseMs))
                {
                    yanZhu->CastSpell(yanZhu, SPELL_LARGE_SPAWN, true);
                    yanZhu->CastSpell(yanZhu, SPELL_MEDIUM_SPAWN, true);
                    yanZhu->CastSpell(yanZhu, SPELL_SMALL_SPAWN, true);
                }
                break;
            default:
                break;
        }
    }

    template <std::size_t N>
    void SummonWave(uint32 entry, Position const (&positions)[N], uint32 spawnVisual)
    {
        _waveGuids.clear();

        for (Position const& pos : positions)
        {
            TempSummon* add = me->SummonCreature(entry, pos, TEMPSUMMON_CORPSE_TIMED_DESPAWN,
                urand(AddCorpseMinMs, AddCorpseMaxMs));
            if (!add)
                continue;

            _waveGuids.push_back(add->GetGUID());
            add->CastSpell(add, spawnVisual, true);
        }
    }

    void UpdateWave()
    {
        _waveGuids.remove_if([this](ObjectGuid const& guid)
        {
            Creature* add = ObjectAccessor::GetCreature(*me, guid);
            return !add || !add->IsAlive();
        });

        if (_waveGuids.empty())
            AdvanceEncounter();
    }

    // The bunny beside the pot shows the brew of the stage: wheat, medium, dark, then wheat and medium for Yan-Zhu.
    void DoBrewFinale()
    {
        Creature* bunny = me->FindNearestCreature(NPC_BARREL_TOSS_BUNNY, 10.0f);
        if (!bunny)
            return;

        uint32 const stage = _encounterStage - 1;
        if (stage < STAGE_BOSS)
            bunny->CastSpell(bunny, BrewSpells[stage], true);
        else if (stage == STAGE_BOSS)
        {
            bunny->CastSpell(bunny, BrewSpells[0], true);
            bunny->CastSpell(bunny, BrewSpells[1], true);
        }
    }

    void StartOutro()
    {
        events.Reset();
        _waveGuids.clear();
        me->SetEmoteState(EMOTE_ONESHOT_NONE);

        if (Creature* yanZhu = _instance ? _instance->GetCreature(DATA_YAN_ZHU) : nullptr)
        {
            _waypoint = 0;
            me->SetWalk(false);
            MoveBeside(me, yanZhu, 0);
        }

        Talk(TALK_GAO_BOSS_DEATH);
    }

    InstanceScript* _instance;
    std::list<ObjectGuid> _waveGuids;
    uint32 _encounterStage = 0;
    uint32 _waypoint = 0;
    bool _encounterStarted = false;
};

struct npc_chen_yanzhu : public ScriptedAI
{
    npc_chen_yanzhu(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()) { }

    void InitializeAI() override
    {
        // LoA placed him where the outro ends from Reset (the instance hides him until then). He is still being added
        // to the map here, so the teleport waits a second.
        if (_instance && _instance->GetBossState(DATA_YAN_ZHU) == DONE)
            events.ScheduleEvent(EVENT_CHEN_PLACE_DONE, 1s);

        ScriptedAI::InitializeAI();
    }

    void Reset() override { }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_CHEN_INIT:
                _waypoint = 0;
                me->SetWalk(false);
                me->SetVisible(true);
                events.ScheduleEvent(EVENT_CHEN_MOVECHECK, 100ms);
                break;
            case ACTION_CHEN_OUTRO_1:
                events.ScheduleEvent(EVENT_CHEN_OUTRO_1, 10s);
                break;
            case ACTION_CHEN_OUTRO_2:
                me->SetWalk(true);
                events.ScheduleEvent(EVENT_CHEN_OUTRO_2, 2500ms);
                events.ScheduleEvent(EVENT_CHEN_MOVECHECK, 6500ms);
                break;
            case ACTION_CHEN_OUTRO_3:
                Talk(TALK_CHEN_FIRE);
                DoActionOn(_instance, DATA_UNCLE_GAO, ACTION_GAO_OUTRO_6);
                break;
            case ACTION_CHEN_PLACE:
                events.ScheduleEvent(EVENT_CHEN_PLACE_DONE, 0ms);
                break;
            default:
                break;
        }
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE)
            return;

        switch (id)
        {
            case 0:
                events.ScheduleEvent(EVENT_CHEN_MOVEBOSS, 100ms);
                break;
            case 1:     // beside Yan-Zhu's remains
                events.ScheduleEvent(EVENT_CHEN_CARE, 2400ms);
                break;
            case 2:
                me->SetFacingTo(ChenWaypoints[ChenLastWaypoint].GetOrientation());
                break;
            default:
                return;
        }

        ++_waypoint;
    }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);

        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_CHEN_MOVECHECK:
                    if (_waypoint == 0 || _waypoint == ChenLastWaypoint)
                        me->GetMotionMaster()->MovePoint(_waypoint, ChenWaypoints[_waypoint]);
                    break;
                case EVENT_CHEN_MOVEBOSS:
                    if (Creature* yanZhu = _instance ? _instance->GetCreature(DATA_YAN_ZHU) : nullptr)
                        MoveBeside(me, yanZhu, 1);
                    break;
                case EVENT_CHEN_CARE:
                    Talk(TALK_CHEN_CARE);
                    DoActionOn(_instance, DATA_UNCLE_GAO, ACTION_GAO_OUTRO_3);
                    break;
                case EVENT_CHEN_OUTRO_1:
                    Talk(TALK_CHEN_COST);
                    DoActionOn(_instance, DATA_UNCLE_GAO, ACTION_GAO_OUTRO_4);
                    break;
                case EVENT_CHEN_OUTRO_2:
                    Talk(TALK_CHEN_VIRMEN);
                    break;
                case EVENT_CHEN_PLACE_DONE:
                {
                    if (!_instance || _instance->GetBossState(DATA_YAN_ZHU) != DONE)
                        break;

                    Position end = ChenWaypoints[ChenLastWaypoint];
                    me->NearTeleportTo(end);
                    me->SetHomePosition(end);
                    me->SetVisible(true);
                    break;
                }
                default:
                    break;
            }
        }
    }

private:
    InstanceScript* _instance;
    uint32 _waypoint = 0;
};

struct boss_yanzhu : public BossAI
{
    boss_yanzhu(Creature* creature) : BossAI(creature, DATA_YAN_ZHU) { }

    void InitializeAI() override
    {
        me->SetCombatMovement(false);
        BossAI::InitializeAI();
    }

    void Reset() override
    {
        _Reset();

        for (uint32 brew : { SPELL_BUBBLING_BREW, SPELL_FIZZY_BREW, SPELL_BLOATING_BREW })
            if (!me->HasAura(brew))
                me->AddAura(brew, me);
    }

    void JustEngagedWith(Unit* who) override
    {
        _JustEngagedWith(who);

        if (me->HasAura(SPELL_YEASTY_BREW))
            events.ScheduleEvent(EVENT_ADDS, 9s, 17s);

        if (me->HasAura(SPELL_BUBBLING_BREW))
            events.ScheduleEvent(EVENT_BUBBLE_SHIELD, 6s, 14s);

        events.ScheduleEvent(EVENT_BLACKOUT, 8s);
        events.ScheduleEvent(EVENT_BLOAT, 8s);
        events.ScheduleEvent(EVENT_CARBONATION, 9s, 17s);
    }

    // His shields, bubbles and yeasty alementals; the yeasty ones are sent into the fight where they are summoned.
    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        DoActionOn(instance, DATA_UNCLE_GAO, ACTION_GAO_START_OUTRO);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_BLOAT:
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 50.0f, true))
                    {
                        DoCast(target, SPELL_BLOAT);
                        events.Repeat(10s, 18s);
                    }
                    else
                        events.Repeat(1s);
                    break;
                case EVENT_BLACKOUT:
                    DoCastSelf(SPELL_BLACKOUT);
                    events.Repeat(8s);
                    break;
                case EVENT_BUBBLE_SHIELD:
                    if (me->HasAura(SPELL_BUBBLE_SHIELD_YANZHU))
                    {
                        events.Repeat(10s);
                        break;
                    }

                    SummonBubbleShields();
                    events.Repeat(30s);
                    break;
                case EVENT_ADDS:
                    SummonYeastyAlementals();
                    events.Repeat(30s);
                    break;
                case EVENT_CARBONATION:
                    DoCastSelf(SPELL_CARBONATION);
                    SummonFizzyBubbles();
                    events.Repeat(35s, 48s);
                    break;
                default:
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        UpdateAttack();
    }

private:
    // Melee in reach, Brew Bolt beyond it; he does not move.
    void UpdateAttack()
    {
        Unit* victim = me->GetVictim();
        if (!victim || !me->isAttackReady())
            return;

        if (me->IsWithinMeleeRange(victim))
        {
            DoMeleeAttackIfReady();
            return;
        }

        Unit* target = victim;
        if (!me->IsWithinCombatRange(victim, BrewBoltRange) || !me->IsWithinLOSInMap(victim))
            target = SelectTarget(SelectTargetMethod::Random, 0, [this](Unit const* unit)
            {
                return unit->IsPlayer() && me->IsWithinCombatRange(unit, BrewBoltRange) && me->IsWithinLOSInMap(unit);
            });

        if (!target)
            return;

        DoCast(target, SPELL_BREW_BOLT_YANZHU);
        me->resetAttackTimer();
    }

    // Eight shields in a ring, starting due east; one stack of Bubble Shield each.
    void SummonBubbleShields()
    {
        for (uint8 i = 0; i < BubbleShieldCount; ++i)
        {
            float const angle = float(M_PI) / 4.0f * i;
            float x = 0.0f;
            float y = 0.0f;
            DCPandariaSSB::GetPositionWithDistInOrientation(me, BubbleShieldDistance, angle, x, y);
            Position const pos(x, y, me->GetPositionZ() + BubbleShieldHeight, angle);

            if (me->SummonCreature(NPC_BUBBLE_SHIELD, pos, TEMPSUMMON_CORPSE_DESPAWN))
                me->AddAura(SPELL_BUBBLE_SHIELD_YANZHU, me);
        }
    }

    void SummonYeastyAlementals()
    {
        for (uint8 i = 0; i < YeastyAddCount; ++i)
        {
            Position const pos = me->GetRandomNearPosition(frand(5.0f, 11.0f));
            if (TempSummon* add = me->SummonCreature(NPC_YEASTY_ALEMENTAL, pos, TEMPSUMMON_CORPSE_TIMED_DESPAWN,
                urand(6000, 14000)))
                DoZoneInCombat(add);
        }
    }

    void SummonFizzyBubbles()
    {
        for (uint8 i = 0; i < FizzyBubbleCount; ++i)
        {
            Position pos = me->GetRandomNearPosition(20.0f);
            pos.m_positionZ += frand(1.5f, 3.0f);
            me->SummonCreature(NPC_FIZZY_BUBBLE, pos, TEMPSUMMON_TIMED_DESPAWN, FizzyBubbleLifetimeMs);
        }
    }
};

// The six alementals: each pulls the alementals of its kind within 10 yards (LoA).
struct AlementalAI : public ScriptedAI
{
    AlementalAI(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()) { }

    void Reset() override
    {
        events.Reset();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        std::list<Creature*> kin;
        me->GetCreatureListWithEntryInGrid(kin, me->GetEntry(), KinPullRange);
        for (Creature* other : kin)
            if (other != me && other->IsAlive() && !other->IsInCombat() && other->IsAIEnabled)
                other->AI()->DoZoneInCombat();

        ScheduleEvents();
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            ExecuteEvent(eventId);

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        UpdateAttack();
    }

protected:
    virtual void ScheduleEvents() = 0;
    virtual void ExecuteEvent(uint32 eventId) = 0;

    virtual void UpdateAttack()
    {
        DoMeleeAttackIfReady();
    }

    // LoA's bolt casters: Brew Bolt at the victim in range, else close in and melee.
    void BoltOrMelee(uint32 boltSpell)
    {
        if (DoSpellAttackIfReady(boltSpell))
            return;

        if (Unit* victim = me->GetVictim())
            if (me->GetMotionMaster()->GetCurrentMovementGeneratorType() != CHASE_MOTION_TYPE)
                me->GetMotionMaster()->MoveChase(victim);

        DoMeleeAttackIfReady();
    }

    void BoltRandomPlayer(uint32 boltSpell)
    {
        if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 50.0f, true))
            DoCast(target, boltSpell);
    }

    InstanceScript* _instance;
};

struct npc_yeasty_alemental : public AlementalAI
{
    npc_yeasty_alemental(Creature* creature) : AlementalAI(creature)
    {
        me->SetCombatMovement(false);
    }

protected:
    void ScheduleEvents() override
    {
        events.ScheduleEvent(EVENT_FERMENT, 10s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        if (eventId != EVENT_FERMENT)
            return;

        // Ferment: a channel on Yan-Zhu
        if (Creature* yanZhu = _instance ? _instance->GetCreature(DATA_YAN_ZHU) : nullptr)
            if (yanZhu->IsAlive())
                DoCast(yanZhu, SPELL_FERMENT);

        events.Repeat(15s);
    }

    void UpdateAttack() override
    {
        BoltOrMelee(SPELL_BREW_BOLT_LIGHT);
    }
};

struct npc_sudsy_alemental : public AlementalAI
{
    npc_sudsy_alemental(Creature* creature) : AlementalAI(creature) { }

    // Suds (116178) puts a pool beside it; the pool carries the Suds damage aura.
    void JustSummoned(Creature* summon) override
    {
        summon->CastSpell(summon, SPELL_SUDS_AURA, true);
    }

protected:
    void ScheduleEvents() override
    {
        events.ScheduleEvent(EVENT_SUDS, 5s, 15s);
        events.ScheduleEvent(EVENT_BREW_BOLT, 4s, 11s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_SUDS:
                DoCastSelf(SPELL_SUDS);
                events.Repeat(10s, 16s);
                break;
            case EVENT_BREW_BOLT:
                BoltRandomPlayer(SPELL_BREW_BOLT_MEDIUM);
                events.Repeat(6s, 14s);
                break;
            default:
                break;
        }
    }
};

struct npc_fizzy_alemental : public AlementalAI
{
    npc_fizzy_alemental(Creature* creature) : AlementalAI(creature) { }

protected:
    void ScheduleEvents() override
    {
        events.ScheduleEvent(EVENT_ALEMENTAL_CARBONATION, 5s, 15s);
        events.ScheduleEvent(EVENT_BREW_BOLT, 4s, 11s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_ALEMENTAL_CARBONATION:
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 50.0f, true))
                    SummonCarbonatePool(me, target);
                events.Repeat(1600ms, 10s);
                break;
            case EVENT_BREW_BOLT:
                BoltRandomPlayer(SPELL_BREW_BOLT_MEDIUM);
                events.Repeat(6s, 14s);
                break;
            default:
                break;
        }
    }
};

struct npc_bloated_alemental : public AlementalAI
{
    npc_bloated_alemental(Creature* creature) : AlementalAI(creature) { }

protected:
    void ScheduleEvents() override
    {
        events.ScheduleEvent(EVENT_ALEMENTAL_BLOAT, 5s, 15s);
        events.ScheduleEvent(EVENT_BREW_BOLT, 4s, 11s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_ALEMENTAL_BLOAT:
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 99.0f, true))
                    DoCast(target, SPELL_BLOAT);
                events.Repeat(8s, 16s);
                break;
            case EVENT_BREW_BOLT:
                BoltRandomPlayer(SPELL_BREW_BOLT_HEAVY);
                events.Repeat(6s, 14s);
                break;
            default:
                break;
        }
    }
};

struct npc_stout_alemental : public AlementalAI
{
    npc_stout_alemental(Creature* creature) : AlementalAI(creature) { }

protected:
    void ScheduleEvents() override
    {
        events.ScheduleEvent(EVENT_ALEMENTAL_BLACKOUT, 8s);
        events.ScheduleEvent(EVENT_BREW_BOLT, 4s, 11s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_ALEMENTAL_BLACKOUT:
                DoCastSelf(SPELL_BLACKOUT);
                events.Repeat(6s, 10s);
                break;
            case EVENT_BREW_BOLT:
                BoltRandomPlayer(SPELL_BREW_BOLT_HEAVY);
                events.Repeat(6s, 14s);
                break;
            default:
                break;
        }
    }
};

struct npc_bubbling_alemental : public AlementalAI
{
    npc_bubbling_alemental(Creature* creature) : AlementalAI(creature), _shields(creature) { }

    void InitializeAI() override
    {
        // LoA: the dungeon's own bubbling alementals walk a loop in the cellar; Uncle Gao's stand where he brews them.
        _patrols = me->GetSpawnId() != 0;
        if (_patrols)
            _patrolEvents.ScheduleEvent(EVENT_PATROL_MOVE, 1500ms);
        else
            me->SetCombatMovement(false);

        AlementalAI::InitializeAI();
    }

    void Reset() override
    {
        AlementalAI::Reset();
        _shields.DespawnAll();
    }

    void JustEngagedWith(Unit* who) override
    {
        _patrolEvents.Reset();
        AlementalAI::JustEngagedWith(who);
    }

    void JustReachedHome() override
    {
        if (_patrols)
            _patrolEvents.ScheduleEvent(EVENT_PATROL_MOVE, 1500ms);
    }

    void MovementInform(uint32 type, uint32 /*id*/) override
    {
        if (type != POINT_MOTION_TYPE || !_patrols || me->IsInCombat())
            return;

        _waypoint = (_waypoint + 1) % 4;
        _patrolEvents.ScheduleEvent(EVENT_PATROL_MOVE, 100ms, 200ms);
    }

    void JustSummoned(Creature* summon) override
    {
        _shields.Summon(summon);
    }

    void SummonedCreatureDespawn(Creature* summon) override
    {
        _shields.Despawn(summon);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _shields.DespawnAll();
    }

    void UpdateAI(uint32 diff) override
    {
        if (_patrols && !me->IsInCombat())
        {
            _patrolEvents.Update(diff);
            if (_patrolEvents.ExecuteEvent() == EVENT_PATROL_MOVE)
            {
                Position const& point = BubblingAlementalPath[_waypoint];
                me->GetMotionMaster()->MovePoint(_waypoint, point.GetPositionX() + frand(-2.0f, 2.0f),
                    point.GetPositionY() + frand(-1.0f, 4.0f), point.GetPositionZ());
            }
        }

        AlementalAI::UpdateAI(diff);
    }

protected:
    void ScheduleEvents() override
    {
        events.ScheduleEvent(EVENT_ALEMENTAL_BUBBLE_SHIELD, 5s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        if (eventId != EVENT_ALEMENTAL_BUBBLE_SHIELD)
            return;

        ApplyBubbleShields();
        events.Repeat(12s);
    }

    void UpdateAttack() override
    {
        BoltOrMelee(SPELL_BREW_BOLT_LIGHT);
    }

private:
    // LoA: up to two shields, floating just above it, one stack of Bubble Shield each.
    void ApplyBubbleShields()
    {
        uint8 stacks = 0;
        if (Aura const* shield = me->GetAura(SPELL_BUBBLE_SHIELD_ALEMENTAL))
            stacks = shield->GetStackAmount();

        for (uint8 i = stacks; i < AlementalShieldCount; ++i)
        {
            float const x = me->GetPositionX() + frand(-1.5f, 1.5f);
            float const y = me->GetPositionY() + frand(-0.8f, 0.8f);
            if (me->SummonCreature(NPC_BUBBLE_SHIELD, x, y, me->GetPositionZ() + 3.0f, me->GetOrientation(),
                TEMPSUMMON_CORPSE_DESPAWN))
                me->AddAura(SPELL_BUBBLE_SHIELD_ALEMENTAL, me);
        }
    }

    SummonList _shields;
    EventMap _patrolEvents;
    uint32 _waypoint = 0;
    bool _patrols = false;
};

// The Suds pool (116178): Suds (116179) for 8 seconds.
struct npc_suds_trigger : public ScriptedAI
{
    npc_suds_trigger(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void Reset() override
    {
        if (me->HasAura(SPELL_SUDS_AURA))
            return;

        events.ScheduleEvent(EVENT_TRIGGER_DESPAWN, 8200ms);
        events.ScheduleEvent(EVENT_TRIGGER_AURA, 100ms);
    }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);

        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_TRIGGER_DESPAWN:
                    me->DespawnOrUnsummon();
                    return;
                case EVENT_TRIGGER_AURA:
                    me->AddAura(SPELL_SUDS_AURA, me);
                    break;
                default:
                    break;
            }
        }
    }
};

// A Bubble Shield: a lethal hit pops it and takes one stack of the shield aura from its owner.
struct npc_bubble_shield : public ScriptedAI
{
    npc_bubble_shield(Creature* creature) : ScriptedAI(creature)
    {
        me->SetCombatMovement(false);
        me->SetReactState(REACT_PASSIVE);
    }

    void IsSummonedBy(WorldObject* summoner) override
    {
        _ownerGuid = summoner->GetGUID();
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/,
        SpellSchoolMask /*schoolMask*/) override
    {
        if (damage < me->GetHealth())
            return;

        damage = 0;
        if (_popped)
            return;

        _popped = true;
        if (Unit* owner = ObjectAccessor::GetUnit(*me, _ownerGuid))
            owner->RemoveAuraFromStack(owner->GetEntry() == NPC_YAN_ZHU ? SPELL_BUBBLE_SHIELD_YANZHU :
                SPELL_BUBBLE_SHIELD_ALEMENTAL);

        me->DespawnOrUnsummon();
    }

    void UpdateAI(uint32 /*diff*/) override { }

private:
    ObjectGuid _ownerGuid;
    bool _popped = false;
};

// A Fizzy Bubble: clicking it lets the player float for a while (out of Carbonation's reach).
struct npc_fizzy_bubble : public ScriptedAI
{
    npc_fizzy_bubble(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        me->CastSpell(me, SPELL_FIZZY_BUBBLE_VISUAL, true);
        me->SetDisableGravity(true);
        me->SetCanFly(true);
    }

    void Reset() override
    {
        events.ScheduleEvent(EVENT_TRIGGER_DESPAWN, 20s);
    }

    bool BeforeSpellClick(Unit* /*clicker*/) override
    {
        return !_used;
    }

    // npc_spellclick_spells (59799 -> 114459) has already put the bubble on the clicker; LoA added it here.
    void OnSpellClick(Unit* clicker, bool& result) override
    {
        _used = true;

        if (!result && !clicker->HasAura(SPELL_FIZZY_BUBBLE_FLIGHT))
            clicker->AddAura(SPELL_FIZZY_BUBBLE_FLIGHT, clicker);

        me->DespawnOrUnsummon();
    }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);

        if (events.ExecuteEvent() == EVENT_TRIGGER_DESPAWN)
            me->DespawnOrUnsummon();
    }

private:
    bool _used = false;
};

// Wall of Suds: rolls 90 yards straight ahead with its aura. Nothing summons it (see the deltas).
struct npc_wall_of_suds : public ScriptedAI
{
    npc_wall_of_suds(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        me->SetReactState(REACT_PASSIVE);
        me->CastSpell(me, SPELL_WALL_OF_SUDS, false);
        me->SetWalk(true);
        me->SetSpeed(MOVE_WALK, 0.9f);

        float x = 0.0f;
        float y = 0.0f;
        DCPandariaSSB::GetPositionWithDistInOrientation(me, WallOfSudsTravel, me->GetOrientation(), x, y);
        me->GetMotionMaster()->MovePoint(POINT_WALL_OF_SUDS_END, x, y, me->GetPositionZ());
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == POINT_WALL_OF_SUDS_END)
            me->DespawnOrUnsummon();
    }

    void UpdateAI(uint32 /*diff*/) override { }
};

// 106851 Blackout Brew: moving takes a stack away, standing still adds one, and the tenth knocks the target out.
class spell_blackout_brew : public AuraScript
{
    PrepareAuraScript(spell_blackout_brew);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_BLACKOUT_DRUNK });
    }

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        Unit* target = GetTarget();
        uint8 const stacks = GetStackAmount();

        if (DCPandariaSSB::IsUnitMoving(target))
        {
            if (stacks <= 1)
                Remove(AURA_REMOVE_BY_EXPIRE);
            else
                SetStackAmount(stacks - 1);
            return;
        }

        if (stacks + 1 >= BlackoutStackLimit)
        {
            target->AddAura(SPELL_BLACKOUT_DRUNK, target);
            Remove(AURA_REMOVE_BY_EXPIRE);
            return;
        }

        SetStackAmount(stacks + 1);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_blackout_brew::HandlePeriodic, EFFECT_1,
            SPELL_AURA_PERIODIC_DUMMY);
    }
};

// 106546 Bloat: two Bloated Stalkers spray Gushing Brew out of the bloated player's front and back.
class spell_bloat_aura : public AuraScript
{
    PrepareAuraScript(spell_bloat_aura);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_BLOATED });
    }

    void HandleAfterApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Unit* bloated = GetTarget();

        for (float angleOffset : { 0.0f, float(M_PI) })
        {
            TempSummon* stalker = bloated->SummonCreature(NPC_BLOATED_STALKER, bloated->GetPosition(),
                TEMPSUMMON_TIMED_DESPAWN, BloatedStalkerLifeMs);
            if (!stalker)
                continue;

            stalker->SetReactState(REACT_PASSIVE);
            stalker->CastSpell(stalker, SPELL_BLOATED, true);
            KeepBloatedStalkerInPlace(stalker, bloated->GetGUID(), angleOffset);
        }
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_bloat_aura::HandleAfterApply, EFFECT_1, SPELL_AURA_SET_VEHICLE_ID,
            AURA_EFFECT_HANDLE_REAL);
    }
};

// 114386 Carbonation: a player floating on a Fizzy Bubble is out of reach.
class spell_carbonation : public SpellScript
{
    PrepareSpellScript(spell_carbonation);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        Unit* caster = GetCaster();
        if (!caster)
            return;

        float const maxZ = caster->GetPositionZ() + CarbonationSafeHeight;
        targets.remove_if([maxZ](WorldObject const* target)
        {
            return target->GetPositionZ() > maxZ;
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_carbonation::FilterTargets, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENEMY);
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_carbonation::FilterTargets, EFFECT_1,
            TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

// 114459 Fizzy Bubbles: LoA set and cleared the player's flight here. The engine's flight aura handler does it too;
// this keeps a flight that another aura still gives.
class spell_fizzi_buble : public AuraScript
{
    PrepareAuraScript(spell_fizzi_buble);

    void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (Player* player = GetTarget()->ToPlayer())
            player->SetCanFly(true);
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Player* player = GetTarget()->ToPlayer();
        if (!player || player->HasAuraType(SPELL_AURA_FLY) || player->HasIncreaseMountedFlightSpeedAura())
            return;

        player->SetCanFly(false);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_fizzi_buble::HandleApply, EFFECT_0, SPELL_AURA_FLY,
            AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_fizzi_buble::HandleRemove, EFFECT_0, SPELL_AURA_FLY,
            AURA_EFFECT_HANDLE_REAL);
    }
};

// 106560 Gushing Brew (DC): the dump has no conditions for its cone, which takes every unit. Keep the players' side
// and spare the bloated player the stalker belongs to. Bound by the SQL proposal.
class spell_ssb_gushing_brew : public SpellScript
{
    PrepareSpellScript(spell_ssb_gushing_brew);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        ObjectGuid bloatedGuid;
        if (Unit* caster = GetCaster())
            if (TempSummon const* stalker = caster->ToTempSummon())
                bloatedGuid = stalker->GetSummonerGUID();

        targets.remove_if([bloatedGuid](WorldObject const* target)
        {
            Unit const* unit = target->ToUnit();
            return !unit || !unit->IsControlledByPlayer() || unit->GetGUID() == bloatedGuid;
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_ssb_gushing_brew::FilterTargets, EFFECT_ALL,
            TARGET_UNIT_CONE_ENTRY);
    }
};
}

void AddSC_boss_yanzhu_dc()
{
    using namespace StormstoutBrewery;
    using namespace StormstoutBrewery::YanZhu;
    RegisterSSBCreatureAI(npc_uncle_gao);
    RegisterSSBCreatureAI(npc_chen_yanzhu);
    RegisterSSBCreatureAI(boss_yanzhu);
    RegisterSSBCreatureAI(npc_yeasty_alemental);
    RegisterSSBCreatureAI(npc_sudsy_alemental);
    RegisterSSBCreatureAI(npc_fizzy_alemental);
    RegisterSSBCreatureAI(npc_bloated_alemental);
    RegisterSSBCreatureAI(npc_stout_alemental);
    RegisterSSBCreatureAI(npc_bubbling_alemental);
    RegisterSSBCreatureAI(npc_suds_trigger);
    RegisterSSBCreatureAI(npc_bubble_shield);
    RegisterSSBCreatureAI(npc_fizzy_bubble);
    RegisterSSBCreatureAI(npc_wall_of_suds);
    RegisterSpellScript(spell_blackout_brew);
    RegisterSpellScript(spell_bloat_aura);
    RegisterSpellScript(spell_carbonation);
    RegisterSpellScript(spell_fizzi_buble);
    RegisterSpellScript(spell_ssb_gushing_brew);
}
