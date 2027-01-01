// PORTED from Project-Neltharion zone_mount_hyjal.cpp by port_neltharion_cpp.py (first pass).
// MECHANICAL: applied API-delta subs + dc entry offset (+3600000 on NPC_/GO_ enums). NEEDS a compile
// pass on the AC build for the deeper 4.3.4->3.3.5 deltas (vehicle/escort signatures, helper
// renames). Spell IDs are CATA — see the spell-downport list. ScriptNames wired by SQL.

/* ScriptData
SDName: Mount Hyjal
SD%Complete: 100 (with SQL)
SDComment: Wondi Scripts!
SDCategory: Mount Hyjal
EndScriptData */

// NOTE (AC 3.3.5 port): dropped "UnorderedMap.h" (absent in AzerothCore).
#include "AchievementMgr.h"
#include "ScriptMgr.h"
#include "CreatureScript.h"      // AC: split script-registration class headers
#include "GameObjectScript.h"
#include "SpellScriptLoader.h"
#include "PlayerScript.h"
#include "CombatAI.h"            // AC: VehicleAI base class
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "ScriptedEscortAI.h"
#include "ScriptedFollowerAI.h"
#include "Player.h"
#include "PlayerMovementMgr.h"
#include "Vehicle.h"
#include "GameObject.h"
#include "CreatureAI.h"
#include "CreatureTextMgr.h"
#include "SpellScript.h"
#include "SpellMgr.h"         // AC: sSpellMgr for SpellScript::Validate
#include "SpellAuraEffects.h"
#include "SmartAI.h"
#include "SmartScript.h"
#include "ObjectAccessor.h"   // AC: Unit::GetPlayer/GetCreature -> ObjectAccessor::*
#include "MotionMaster.h"     // AC: Movement::PointsArray for MoveSmoothPath shim
#include "WaypointMgr.h"      // AC: sWaypointMgr, to read path 39436's first node
#include "GridNotifiers.h"    // AC: player-in-range searcher for GetPlayersInRange shim
#include "CellImpl.h"
#include <algorithm>
#include <array>
#include <list>

// ---------------------------------------------------------------------------
// AC 3.3.5 compatibility shims.
//
// The Project-Neltharion 4.3.4 source used several helper methods that do not
// exist in this AzerothCore fork:
//   Unit::CastWithDelay / UnitAI::TalkWithDelay / MotionMaster::MoveSmoothPath /
//   WorldObject::SelectNearbyUnits / WorldObject::GetPlayersInRange.
// They are reimplemented here as free functions (the mechanical port rewrote
// "x->Foo(...)" call sites into "Foo(x, ...)"). Behaviour is kept as close as
// 3.3.5 allows; see the port report for the MoveSmoothPath caveat.
// ---------------------------------------------------------------------------
namespace
{
    // CastWithDelay(caster, delayMs, target, spellId): 3.3.5 has no delayed-cast
    // primitive on Unit, so we cast immediately (triggered). The small visual
    // delay is lost but the gameplay effect is preserved.
    inline void CastWithDelay(Unit* caster, uint32 /*delayMs*/, Unit* target, uint32 spellId)
    {
        if (caster && target)
            caster->CastSpell(target, spellId, true);
    }

    // TalkWithDelay(ai, delayMs, textGroup, whisperGuid): AC's Talk() supports a
    // Milliseconds delay and a WorldObject* whisper target. Resolve the GUID to a
    // player for the whisper; fall back to a broadcast Talk if it cannot be found.
    inline void TalkWithDelay(CreatureAI* ai, uint32 delayMs, uint8 textGroup, ObjectGuid whisperGuid = ObjectGuid::Empty)
    {
        if (!ai)
            return;
        WorldObject* whisper = whisperGuid ? ObjectAccessor::FindPlayer(whisperGuid) : nullptr;
        ai->Talk(textGroup, whisper, Milliseconds(delayMs));
    }
    // UnitAI overload (callers pass me->AI() which is UnitAI*; downcast to CreatureAI).
    inline void TalkWithDelay(UnitAI* ai, uint32 delayMs, uint8 textGroup, ObjectGuid whisperGuid = ObjectGuid::Empty)
    {
        TalkWithDelay(dynamic_cast<CreatureAI*>(ai), delayMs, textGroup, whisperGuid);
    }
    // Creature overload (a couple of callers pass a Creature* directly).
    inline void TalkWithDelay(Creature* who, uint32 delayMs, uint8 textGroup, ObjectGuid whisperGuid = ObjectGuid::Empty)
    {
        if (who)
            TalkWithDelay(who->AI(), delayMs, textGroup, whisperGuid);
    }

    // AiTalk(ai, textGroup, whisperGuid): the 2-arg Talk(id, GUID) whisper form.
    inline void AiTalk(CreatureAI* ai, uint8 textGroup, ObjectGuid whisperGuid)
    {
        if (!ai)
            return;
        WorldObject* whisper = whisperGuid ? ObjectAccessor::FindPlayer(whisperGuid) : nullptr;
        ai->Talk(textGroup, whisper);
    }
    inline void AiTalk(UnitAI* ai, uint8 textGroup, ObjectGuid whisperGuid)
    {
        AiTalk(dynamic_cast<CreatureAI*>(ai), textGroup, whisperGuid);
    }

    // MoveSmoothPath(who, pointsArray, count): 4.3.4's MoveSmoothPath took a raw
    // G3D::Vector3[]+count and splined through every node, firing MovementInform
    // per node. 3.3.5's equivalent is MoveSplinePath.
    //
    // The unit's CURRENT position must be element 0. MoveSplineInit::Launch does
    // `args.path[0] = real_position` unconditionally, so whatever sits in slot 0
    // is discarded; and SplineHandler reports `currentPathIdx() - 1`, so with a
    // leading position node the reported id equals the authored index exactly.
    // Without it every id is off by one AND the final node is never reported,
    // which silently killed the terminal `case` in several of the AIs below.
    // Same idiom as boss_captain_skarloc.
    //
    // (The old note here claiming intermediate MovementInform callbacks are not
    // emitted was wrong: SplineHandler fires on Result_NextSegment too.)
    inline void MoveSmoothPath(Unit* who, G3D::Vector3 const* path, uint32 count)
    {
        if (!who || !path || !count)
            return;
        Movement::PointsArray points;
        points.reserve(count + 1);
        points.push_back(G3D::Vector3(who->GetPositionX(), who->GetPositionY(), who->GetPositionZ()));
        for (uint32 i = 0; i < count; ++i)
            points.push_back(path[i]);
        who->GetMotionMaster()->MoveSplinePath(&points);
    }

    // SelectNearbyUnits(who, entry, range): 4.3.4 returned a unit list of a given
    // creature entry in range. Reimplemented via GetCreatureListWithEntryInGrid.
    inline std::list<Unit*> SelectNearbyUnits(WorldObject* who, uint32 entry, float range)
    {
        std::list<Unit*> result;
        if (!who)
            return result;
        std::list<Creature*> creatures;
        who->GetCreatureListWithEntryInGrid(creatures, entry, range);
        for (Creature* c : creatures)
            result.push_back(c);
        return result;
    }

    // GetPlayersInRange(who, range, alive): 4.3.4 returned nearby players.
    inline std::list<Player*> GetPlayersInRange(WorldObject* who, float range, bool alive)
    {
        std::list<Player*> result;
        if (!who)
            return result;
        std::list<Player*> players;
        Acore::AnyPlayerInObjectRangeCheck checker(who, range, alive);
        Acore::PlayerListSearcher<Acore::AnyPlayerInObjectRangeCheck> searcher(who, players, checker);
        Cell::VisitObjects(who, searcher, range);
        for (Player* pl : players)
            result.push_back(pl);
        return result;
    }
}

enum MountHyjalDefaultSpells
{
    SPELL_DISMOUNT_AND_CANCEL_ALL_SHAPESHIFTS = 151235,
    SPELL_RIDE_VEHICLE = 46598,
    SPELL_RIDE_VEHICLE_SEAT_02 = 63313,
    SPELL_EJECT_ALL_PASSENGERS = 50630,
    SPELL_EJECT_PASSENGER_2 = 64630,
    SPELL_DUMMY_PING = 98914,
    SPELL_DUMMY_PING_2 = 98915,
    SPELL_DUMMY_PING_3 = 98916,
    SPELL_DUMMY_PING_4 = 98917,
    SPELL_DUMMY_PING_5 = 98918,
    SPELL_SANCTUARY_NO_COMBAT = 88467,
    SPELL_ROOT = 42716,
    SPELL_DUMMY_SPELLCLICK = 56685,
    SPELL_FLIGHT_SPEED_300 = 54422,
    SPELL_FLIGHT_SPEED_280 = 52211,
    SPELL_FLIGHT_SPEED_200 = 55034,
    SPELL_FLIGHT_SPEED_180 = 48602,
    SPELL_FLIGHT_SPEED_100 = 54421,
    SPELL_PLAYER_UPDATE_AREA = 93425,
};

enum MountHyjalEvents
{
    EVENT_TIMER_0 = 1,
    EVENT_TIMER_1,
    EVENT_TIMER_2,
    EVENT_TIMER_3,
    EVENT_TIMER_4,
    EVENT_TIMER_FADE,
    EVENT_PROVEDITOR_1,
    EVENT_FLAMEWARD_1,
    EVENT_FLAMEWARD_2,
    EVENT_AESSINA_VEH_1,
    EVENT_AESSINA_VEH_2,
    EVENT_AESSINA_VEH_3,
    EVENT_AESSINA_VEH_4,
    EVENT_AESSINA_VEH_5,
    EVENT_CHILD_OF_TORTOLLA_1,
    EVENT_AGILITY_TRAINER_1,
    EVENT_AGILITY_TRAINER_2,
    EVENT_EMERALD_DRAKE_1,
    EVENT_EMERALD_DRAKE_2,
    EVENT_GRADUATION_1,
    EVENT_GRADUATION_2,
    EVENT_WINGS_OF_AVIANA_1,
    EVENT_LOGOSH_1,
    EVENT_LOGOSH_2,
    EVENT_LOGOSH_3,

    EVENT_FANDRAL_CHECK,
    EVENT_OGRE_SPAWN_CONTROLLER,
    EVENT_SLAVEDRIVER_CHECK,
    EVENT_TWILIGHT_SLAVE_CHECK,
    EVENT_FLAMEWARD_CHECK,
    EVENT_FLAMEWARD_DESPAWN,
    EVENT_AESSINA_CHECK,
    EVENT_TORTOLLA_CHECK,
    EVENT_SMOLDEROS_DOG_CHECK,
    EVENT_GRUDGE_MATCH_BREATH,
    EVENT_GRUDGE_MATCH_COSMETIC,
    EVENT_WINGS_OF_AVIANA_CHECK,
    EVENT_PUNT_CHILD_CHECK,

    ACTION_GRADUATION_1,
    ACTION_GRADUATION_2,
    ACTION_GRADUATION_3,
    ACTION_GRADUATION_4,
};

enum AronusFlightData
{
    NPC_DEATHWING = 3639867,
    NPC_RAGNAROS = 3638806,

    SPELL_FLAME_BREATH = 95692,
    SPELL_EJECT_PASSENGER = 50630,
    SPELL_FADE_TO_BLACK = 97710,
};

uint32 const AronusVehiclePathSize1 = 3;
const G3D::Vector3 AronusVehiclePath1[AronusVehiclePathSize1] =
{
    { 4739.02f, -3237.51f, 1086.64f }, // 0
    { 4623.37f, -3210.95f, 1073.93f }, // 1
    { 4603.22f, -3288.47f, 1075.54f }, // 2
};

uint32 const AronusVehiclePathSize2 = 7;
const G3D::Vector3 AronusVehiclePath2[AronusVehiclePathSize2] =
{
    { 4702.86f, -3255.87f, 1091.969f},   // 0
    { 4673.62f, -3189.59f, 1105.02f },   // 1
    { 4415.34f, -3115.84f, 1099.76f },  // 2
    { 4333.77f, -3161.17f, 1082.10f },  // 3
    { 4170.11f, -3094.82f, 1062.42f },  // 4
    { 4120.65f, -3020.22f, 1019.12f },  // 5
    { 4062.83f, -3043.11f,  990.52f },  // 6
};

uint32 const AronusVehiclePathSize3 = 8;
const G3D::Vector3 AronusVehiclePath3[AronusVehiclePathSize3] =
{
   { 4181.818f, -3308.750f, 1114.41f },  // 0
   { 4331.326f, -2988.072f, 1188.50f },  // 1
   { 4653.400f, -3068.358f, 1323.18f },  // 2
   { 4885.663f, -3513.686f, 1659.74f },  // 3
   { 5178.740f, -3491.761f, 1762.36f },  // 4
   { 5357.850f, -3756.948f, 1735.16f },  // 5
   { 5566.035f, -3767.635f, 1654.33f },  // 6
   { 5533.055f, -3623.681f, 1570.04f },  // 7
};

static Position PlayerJumpPos = { 5531.485f, -3620.92f, 1567.53f };

class npc_aronus_vehicle : public CreatureScript
{
public:
    npc_aronus_vehicle() : CreatureScript("npc_aronus_vehicle") { }

    struct npc_aronus_vehicleAI : public npc_escortAI
    {
        npc_aronus_vehicleAI(Creature* creature) : npc_escortAI(creature) { }

        uint8 flyphase = 0;

        void IsSummonedBy(WorldObject* summoner) override
        {
            if (auto player = summoner->ToPlayer())
                playerGUID = player->GetGUID();
        }

        void PassengerBoarded(Unit* passenger, int8 /*seatId*/, bool apply) override
        {
            flyphase = 1;
            if (apply && passenger->IsPlayer())
                events.ScheduleEvent(EVENT_TIMER_0, Milliseconds(1000));
        }

        void MovementInform(uint32 type, uint32 point) override
        {
            if (type != ESCORT_MOTION_TYPE)
                return;

            if (me->GetVehicleKit() && me->GetVehicleKit()->GetPassenger(0))
            {
                switch (point)
                {
                case 2:
                    if (flyphase == 1)
                        events.ScheduleEvent(EVENT_TIMER_1, Milliseconds(1000));
                    break;
                case 3:
                    if (flyphase == 2)
                        AiTalk(me->AI(), 1, playerGUID);
                    break;
                case 6:
                    if (flyphase == 2)
                        events.ScheduleEvent(EVENT_TIMER_2, Milliseconds(1000));
                    break;
                case 7:
                    if (flyphase == 3)
                        events.ScheduleEvent(EVENT_TIMER_4, Milliseconds(3000));
                    break;
                default:
                    break;
                }
            }
        }
        void WaypointReached(uint32 /*waypointId*/) {}

        void UpdateAI(uint32 const diff) override
        {
            events.Update(diff);

            while (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                case EVENT_TIMER_0:
                    me->SetCanFly(true);
                    me->SetDisableGravity(true);
                    me->SetSpeed(MOVE_FLIGHT, 1.2f);
                    me->AI()->DoCast(SPELL_FLIGHT_SPEED_180);
                    MoveSmoothPath(me, AronusVehiclePath1, AronusVehiclePathSize1);
                    events.ScheduleEvent(EVENT_TIMER_FADE, Milliseconds(2000));
                    break;
                case EVENT_TIMER_1:
                    AiTalk(me->AI(), 0, playerGUID);
                    MoveSmoothPath(me, AronusVehiclePath2, AronusVehiclePathSize2);
                    me->RemoveAura(SPELL_FLIGHT_SPEED_180);
                    me->AI()->DoCast(SPELL_FLIGHT_SPEED_280);
                    flyphase = 2;
                    break;
                case EVENT_TIMER_2:
                    flyphase = 3;
                    me->SetOrientation(4.116f);
                    me->SummonCreature(NPC_RAGNAROS, 4024.39f, -3100.2f, 972.58f, 0.969f, TEMPSUMMON_TIMED_DESPAWN, 8000); //  SAI ragna
                    events.ScheduleEvent(EVENT_TIMER_3, Milliseconds(5000));

                    if (auto deathwing = me->FindNearestCreature(NPC_DEATHWING, 300.0f))
                        deathwing->AI()->DoCast(SPELL_FLAME_BREATH);
                    break;
                case EVENT_TIMER_3:
                    AiTalk(me->AI(), 2, playerGUID);
                    MoveSmoothPath(me, AronusVehiclePath3, AronusVehiclePathSize3);
                    me->RemoveAura(SPELL_FLIGHT_SPEED_280);
                    me->AI()->DoCast(SPELL_FLIGHT_SPEED_300);
                    me->SetSpeed(MOVE_FLIGHT, 2.5f);
                    break;
                case EVENT_TIMER_4:
                    me->AI()->DoCast(SPELL_EJECT_PASSENGER);
                    if (auto player = ObjectAccessor::GetPlayer(*me, playerGUID))
                        player->GetMotionMaster()->MoveJump(PlayerJumpPos, 12.0f, 14.0f);
                    me->DespawnOrUnsummon( Milliseconds(1000));
                    break;

                case EVENT_TIMER_FADE:
                    if (auto player = ObjectAccessor::GetPlayer(*me, playerGUID))
                    {
                        player->RemoveAura(SPELL_FADE_TO_BLACK);
                    }
                    break;
                default:
                    break;
                }
            }
        }
    private:
        EventMap events;
        ObjectGuid playerGUID;
    };
    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_aronus_vehicleAI(creature);
    }
};

// The DC terrain downport bakes ONE uniform area id per map into every MCNK
// (map 750 -> 4923 "Hyjal Frontier", map 861 -> 4925 "The Molten Front"), so the
// original Cata sub-area ids these scripts were written against are never
// reported in-world. Several of those ids were also repurposed by other DC
// custom maps (e.g. 5017 is now on map 1405), so they cannot simply be added to
// AreaTable for this continent -- the checks below accept the DC ids instead.
enum DCHyjalAreas
{
    DC_HYJAL_AREAID = 4923,
    DC_MOLTEN_FRONT_AREAID = 4925,
};

enum EnterMountHyjalZone
{
    // was Cata zone 616 / area 5017 (Scorched Plain) -- see DCHyjalAreas above
    MOUNT_HYJAL_ZONEID = DC_HYJAL_AREAID,
    SCORCHED_PLAIN_AREAID = DC_HYJAL_AREAID,
    AS_HYJAL_BURNS_QUESTID = 25316,
    SPELL_SUMMON_ARONUS = 151010,
};

static Position FirstQuestTeleport = { 4761.667f, -3234.507f, 1093.803f, 2.9624f };

class first_quest_mount_hyjal_playerscript : public PlayerScript
{
public:
    first_quest_mount_hyjal_playerscript() : PlayerScript("first_quest_mount_hyjal_playerscript", { PLAYERHOOK_ON_UPDATE_ZONE }) { }

    void OnPlayerUpdateZone(Player* player, uint32 newZone, uint32 newArea) override
    {
        // A player who changes the layer has been here all the time.
        if (player->IsChangingLayer())
            return;

        if (newZone == MOUNT_HYJAL_ZONEID && newArea == SCORCHED_PLAIN_AREAID && player->GetQuestStatus(AS_HYJAL_BURNS_QUESTID) == QUEST_STATUS_INCOMPLETE)
        {
            player->AreaExploredOrEventHappens(AS_HYJAL_BURNS_QUESTID);
            player->NearTeleportTo(FirstQuestTeleport);
            CastWithDelay(player, 2000, player, SPELL_SUMMON_ARONUS);
        }
        else
            return;
    }
};

enum EmeraldFlame
{
    QUEST_FLAMES_FROM_ABOVE = 25574,
    SPELL_TWILIGHT_BREATH = 78954,
    // +3,600,000 clone -- the raw Cata 203065 has no gameobject_template row,
    // so all five SummonGameObject calls below returned nullptr.
    OBJECT_FLAMES_1 = 3803065,
};

uint32 const EmeraldFlamePathSize = 10;
const G3D::Vector3 EmeraldFlamePath[EmeraldFlamePathSize] =
{
    { 5734.722f, -3301.180f, 1622.117f },
    { 5743.885f, -3294.595f, 1621.790f },
    { 5752.720f, -3289.144f, 1621.752f },
    { 5763.919f, -3283.627f, 1621.882f },
    { 5772.471f, -3285.888f, 1622.047f },
    { 5777.381f, -3290.716f, 1623.207f },
    { 5782.762f, -3302.702f, 1624.523f },
    { 5779.277f, -3314.132f, 1631.050f },
    { 5760.595f, -3333.994f, 1644.458f },
    { 5722.669f, -3357.374f, 1642.473f }, // 9
};

class npc_emerald_flameweaver_infiltrators : public CreatureScript
{
public:
    npc_emerald_flameweaver_infiltrators() : CreatureScript("npc_emerald_flameweaver_infiltrators") { }

    struct npc_emerald_flameweaver_infiltratorsAI : public ScriptedAI
    {
        npc_emerald_flameweaver_infiltratorsAI(Creature* creature) : ScriptedAI(creature) {}

        void IsSummonedBy(WorldObject* /*summoner*/) override
        {
            MoveSmoothPath(me, EmeraldFlamePath, EmeraldFlamePathSize);
        }

        void MovementInform(uint32 type, uint32 point) override
        {
            if (type != ESCORT_MOTION_TYPE)
                return;

            switch (point)
            {
            case 1:
                me->CastSpell(me, SPELL_TWILIGHT_BREATH);
                break;
            case 2:
                me->SummonGameObject(OBJECT_FLAMES_1, me->GetPositionX(), me->GetPositionY(), 1606.59f, me->GetOrientation(), 0, 0, 0, 0, 10);
                break;
            case 3:
                me->CastSpell(me, SPELL_TWILIGHT_BREATH);
                me->SummonGameObject(OBJECT_FLAMES_1, me->GetPositionX(), me->GetPositionY(), 1606.59f, me->GetOrientation(), 0, 0, 0, 0, 10);
                break;
            case 4:
                me->SummonGameObject(OBJECT_FLAMES_1, me->GetPositionX(), me->GetPositionY(), 1606.59f, me->GetOrientation(), 0, 0, 0, 0, 10);
                break;
            case 5:
                me->CastSpell(me, SPELL_TWILIGHT_BREATH);
                me->SummonGameObject(OBJECT_FLAMES_1, me->GetPositionX(), me->GetPositionY(), 1606.59f, me->GetOrientation(), 0, 0, 0, 0, 10);
                break;
            case 6:
            {
                me->SummonGameObject(OBJECT_FLAMES_1, me->GetPositionX(), me->GetPositionY(), 1606.59f, me->GetOrientation(), 0, 0, 0, 0, 10);

                auto character = GetPlayersInRange(me, 70, true);
                for (auto it = character.begin(); it != character.end(); it++)
                    if ((*it)->GetQuestStatus(QUEST_FLAMES_FROM_ABOVE) == QUEST_STATUS_INCOMPLETE)
                        (*it)->KilledMonsterCredit(me->GetEntry());
                break;
            }
            case 9:
                me->DespawnOrUnsummon();
                break;
            default:
                break;
            }
        }
    };
    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_emerald_flameweaver_infiltratorsAI(creature);
    }
};

enum Inferno
{
    SPELL_INFERNO_TICK_AURA = 74813,
    SPELL_INFERNO_AOE       = 74817,
};

// Restored from the commented-out 4.3.4 port. Both spells resolve (spell_dbc
// 74813 "Inferno", periodic-trigger aura, 1 s period; 74817 the AoE), and
// creature 3640147 carries 74813 both as a creature_template_addon aura and via
// SmartAI -- without this script the aura ticks its stock trigger and the
// escalating Inferno does no damage at all.
//
// Two things had to change versus the original:
//   * it indexed damageForTick with `GetTotalTicks() - 1`, which is the TOTAL
//     tick count (constant for the whole aura), not the current tick -- so every
//     tick dealt the same damage, and any duration longer than 8 ticks read off
//     the end of the array. GetTickNumber() is the 1-based current tick; it is
//     clamped so a longer duration simply holds the top value.
//   * TC_LOG_ERROR (and a stray unreachable one after `return true`) dropped.
class spell_inferno_tick : public SpellScriptLoader
{
public:
    spell_inferno_tick() : SpellScriptLoader("spell_inferno_tick") { }

    class spell_inferno_tick_AuraScript : public AuraScript
    {
        PrepareAuraScript(spell_inferno_tick_AuraScript);

        bool Validate(SpellInfo const* spellInfo) override
        {
            if (!sSpellMgr->GetSpellInfo(SPELL_INFERNO_AOE))
                return false;

            // Fail LOUDLY at load if the periodic-trigger aura ever moves off
            // effect 0 again, instead of silently doing nothing (see Register).
            return spellInfo->Effects[EFFECT_0].ApplyAuraName == SPELL_AURA_PERIODIC_TRIGGER_SPELL;
        }

        void HandleProc(AuraEffect const* aurEff)
        {
            // Suppress the aura's own default trigger. spell_dbc 74813 has
            // EffectTriggerSpell_1 = 18947 "Inferno Dummy Effect", which is a
            // do-nothing dummy -- letting it fire every tick alongside our real
            // damage cast is pure noise. (Cross-checked against CataTC's
            // spell_mh_inferno, which does the same.)
            PreventDefaultAction();

            // GetTarget(), not GetCaster(): this is a self-applied burning aura
            // (creature 3640147 carries it via creature_template_addon), so the
            // two are the same unit in practice -- but GetTarget() is always
            // valid inside an AuraScript, whereas GetCaster() goes null if the
            // summoner despawns, which silently stopped the damage.
            Unit* target = GetTarget();
            if (!target)
                return;

            static constexpr int32 damageForTick[8] = { 1500, 1500, 2000, 2000, 3000, 3000, 5000, 5000 };

            uint32 tick = aurEff->GetTickNumber();
            if (!tick)
                tick = 1;
            if (tick > 8)
                tick = 8;

            int32 damage = damageForTick[tick - 1];
            target->CastCustomSpell(target, SPELL_INFERNO_AOE, &damage, nullptr, nullptr, true);
        }

        void Register() override
        {
            // EFFECT_0. This previously bound EFFECT_1 on the strength of a
            // comment claiming 74813 was effects [0, 6, 6] / auras [0, 23, 26].
            // The live spell_dbc row is effects [6, 6, 6] / auras [23, 26, 25]
            // -- so SPELL_AURA_PERIODIC_TRIGGER_SPELL (23) is on DBC column
            // EffectAura_1, i.e. code index EFFECT_0, and EFFECT_1 is aura 26
            // (MOD_ROOT).
            //
            // Binding the wrong index is not a soft failure: SpellScript::_Validate
            // logs "did not match dbc effect data ... won't be executed" and DROPS
            // the handler, so the escalating Inferno damage never ran at all --
            // exactly the bug this script exists to fix. Remember DBC columns are
            // 1-based in the table and 0-based in code.
            OnEffectPeriodic += AuraEffectPeriodicFn(spell_inferno_tick_AuraScript::HandleProc, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
        }
    };

    AuraScript* GetAuraScript() const override
    {
        return new spell_inferno_tick_AuraScript();
    }
};

enum QuestThroughtheDream
{
    QUEST_THROUGH_THE_DREAM = 25325,

    SPELL_FANDRALS_CHAINS = 76236,
    SPELL_FANDRAL_CREATOR_AURA = 76237,
    SPELL_AURA_PHASE_2048 = 68480,
    SPELL_FANDRAL_PING = 77828,
};

class npc_archdruid_fandral_staghelm_dream : public CreatureScript
{
public:
    npc_archdruid_fandral_staghelm_dream() : CreatureScript("npc_archdruid_fandral_staghelm_dream") { }

    struct npc_archdruid_fandral_staghelm_dreamAI : public ScriptedAI
    {
        npc_archdruid_fandral_staghelm_dreamAI(Creature* creature) : ScriptedAI(creature) {}

        void IsSummonedBy(WorldObject* summoner) override
        {
            if (auto player = summoner->ToPlayer())
            {
                _playerGUID = player->GetGUID();
                me->GetMotionMaster()->MoveFollow(player, 1.f, 1.f * M_PI);
                CastWithDelay(me, 500, me, SPELL_FANDRALS_CHAINS);
                _events.ScheduleEvent(EVENT_FANDRAL_CHECK, Milliseconds(1000));
            }
            else
                me->DespawnOrUnsummon();
        }

        void SpellHit(Unit* who, SpellInfo const* spellInfo) override
        {
            if (spellInfo->Id == SPELL_FANDRAL_PING)
            {
                if (auto playerx = who->ToPlayer())
                    if (playerx->GetGUID() == _playerGUID)
                    {
                        playerx->AreaExploredOrEventHappens(QUEST_THROUGH_THE_DREAM);
                        me->CastSpell(me, SPELL_ROOT);
                        me->DespawnOrUnsummon( Milliseconds(5000));
                    }
            }
        }

        void UpdateAI(uint32 const diff) override
        {
            DoMeleeAttackIfReady();

            _events.Update(diff);

            while (uint32 eventId = _events.ExecuteEvent())
            {
                switch (eventId)
                {
                case EVENT_FANDRAL_CHECK:
                    if (auto player = ObjectAccessor::GetPlayer(*me, _playerGUID))
                    {
                        if (!player->IsAlive())
                            me->DespawnOrUnsummon();

                        if (player->HasAura(SPELL_AURA_PHASE_2048))
                            player->RemoveAura(SPELL_AURA_PHASE_2048);

                        if (player->GetQuestStatus(QUEST_THROUGH_THE_DREAM) == QUEST_STATUS_NONE)
                            me->DespawnOrUnsummon();

                        if (me->GetDistance(player) > 80.f)
                            me->DespawnOrUnsummon();
                    }
                    _events.ScheduleEvent(EVENT_FANDRAL_CHECK, Milliseconds(2000));
                    break;
                default:
                    break;
                }
            }
        }
    private:
        ObjectGuid _playerGUID;
        EventMap _events;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_archdruid_fandral_staghelm_dreamAI(creature);
    }
};

enum QuestEndSupply
{
    NPC_PROVEDITOR = 3639436,
    NPC_SLAVE_DRIVER = 3639438,
    NPC_TWILIGHT_SLAVE = 3639431,

    SPELL_UPPERCUT = 80182,
    SPELL_HOLD_BURDEN = 73918,
    SPELL_SUMMON_SUPPLIES = 73959,
    SPELL_FEAR_VISUAL = 151111,

    WAYPOINT_PATH = 39436,

    // How long a caravan may live, and how often a controller looks for a free
    // slot. These no longer multiply into a standing crowd: the controller now
    // waits for its previous caravan to be gone before sending another out.
    CARAVAN_DESPAWN_MS = 900000,    // 15 min -- ample to walk the whole route
    CARAVAN_CHECK_MS = 15000,

    // MovePoint id for the pathed approach to the route's first node.
    POINT_PATH_START = 1001,
};

class npc_spawn_ogres_and_slaves_controller : public CreatureScript
{
public:
    npc_spawn_ogres_and_slaves_controller() : CreatureScript("npc_spawn_ogres_and_slaves_controller") { }

    struct npc_spawn_ogres_and_slaves_controllerAI : public ScriptedAI
    {
        npc_spawn_ogres_and_slaves_controllerAI(Creature* creature) : ScriptedAI(creature) {}

        void Reset() override
        {
            me->setActive(true);
            _caravanGUID.Clear();
            _events.Reset();
            _events.ScheduleEvent(EVENT_OGRE_SPAWN_CONTROLLER, Milliseconds(5000));
        }

        void UpdateAI(uint32 const diff) override
        {
            _events.Update(diff);

            while (uint32 eventId = _events.ExecuteEvent())
            {
                switch (eventId)
                {
                case EVENT_OGRE_SPAWN_CONTROLLER:
                {
                    // ONE caravan per controller at a time.
                    //
                    // This used to summon unconditionally every 60s while each
                    // Proveditor lived for 900s, so every controller accumulated
                    // 15 of them -- and cata_world places TEN of these controllers
                    // along the road (all ten are correct Blizzard data). That is
                    // ~150 Proveditors standing around, each dragging a slave
                    // driver and three slaves behind it.
                    //
                    // A caravan ends by despawning itself at the last waypoint
                    // (see npc_twilight_proveditorAI::MovementInform) or by being
                    // killed, so gating on the previous one keeps the road busy
                    // without it silting up.
                    Creature* previous = ObjectAccessor::GetCreature(*me, _caravanGUID);
                    if (!previous || !previous->IsAlive())
                    {
                        if (Creature* proveditor = me->SummonCreature(NPC_PROVEDITOR, me->GetPositionX(), me->GetPositionY(), me->GetPositionZ() + 0.5f, me->GetOrientation(), TEMPSUMMON_TIMED_DESPAWN, CARAVAN_DESPAWN_MS))
                        {
                            proveditor->setActive(true);
                            _caravanGUID = proveditor->GetGUID();
                        }
                    }

                    _events.ScheduleEvent(EVENT_OGRE_SPAWN_CONTROLLER, Milliseconds(CARAVAN_CHECK_MS));
                    break;
                }
                default:
                    break;
                }
            }
        }
    private:
        ObjectGuid _caravanGUID;
        EventMap _events;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_spawn_ogres_and_slaves_controllerAI(creature);
    }
};

class npc_twilight_proveditor : public CreatureScript
{
public:
    npc_twilight_proveditor() : CreatureScript("npc_twilight_proveditor") { }

    struct npc_twilight_proveditorAI : public ScriptedAI
    {
        npc_twilight_proveditorAI(Creature* creature) : ScriptedAI(creature), _summons(me) {}

        void IsSummonedBy(WorldObject* /*summoner*/) override
        {
            // Escort positions are RELATIVE to the Proveditor now.
            //
            // They used to be three hardcoded literals around
            // (5127.5, -2356.8, 1414.8). That spot is next to the westernmost
            // controller only -- but ten controllers spread along ~500 yards of
            // road all summon through this same code, so for nine of them the
            // whole escort materialised far away at a z that did not match the
            // local ground, then MoveFollow'd across the zone to catch up,
            // clipping through terrain the entire way.
            //
            // GetNearPosition() also resolves real ground height at the target
            // spot, which a fixed literal cannot do for ten different locations.
            Position driverPos = me->GetNearPosition(3.0f, me->GetOrientation() + float(M_PI));
            if (auto slavedriver = me->SummonCreature(NPC_SLAVE_DRIVER, driverPos, TEMPSUMMON_TIMED_DESPAWN, CARAVAN_DESPAWN_MS))
            {
                slavedriver->setActive(true);

                // Fan the three slaves out behind the Proveditor at the same
                // relative angles their MoveFollow offsets use once moving
                // (0.7pi / 1.0pi / 1.3pi), so they start in formation instead of
                // snapping into it.
                float const slaveAngles[3] = { 0.7f, 1.0f, 1.3f };
                uint8 summoned = 0;

                for (uint8 i = 0; i < 3; ++i)
                {
                    Position slavePos = me->GetNearPosition(5.0f, me->GetOrientation() + slaveAngles[i] * float(M_PI));
                    if (auto slave = me->SummonCreature(NPC_TWILIGHT_SLAVE, slavePos, TEMPSUMMON_TIMED_DESPAWN, CARAVAN_DESPAWN_MS))
                    {
                        slave->setActive(true);
                        slave->AI()->SetData(i + 1, 1);
                        ++summoned;
                    }
                }

                // Same all-or-nothing rule the nested ifs enforced before: a
                // half-formed caravan does not set off.
                if (summoned == 3)
                    StartRoute();
            }
        }

        // Join the patrol route without walking through the mountain.
        //
        // waypoint_data path 39436 covers only the EASTERN half of the road --
        // its first node is at (5427.9, -2284.1, 1453.8) -- while six of the ten
        // controllers sit on the western half, up to ~350 yards away and ~44
        // yards below it. MovePath() splines straight at node 1 with no navmesh,
        // which is exactly what sent those caravans through the terrain.
        // MovePoint() with generatePath (its default) walks around it instead,
        // and the route proper starts on arrival (see MovementInform).
        void StartRoute()
        {
            if (WaypointPath const* path = sWaypointMgr->GetPath(WAYPOINT_PATH))
            {
                if (!path->Nodes.empty())
                {
                    WaypointNode const& first = path->Nodes.front();
                    if (me->GetExactDist(first.X, first.Y, first.Z) > 15.0f)
                    {
                        me->GetMotionMaster()->MovePoint(POINT_PATH_START, first.X, first.Y, first.Z);
                        return;
                    }
                }
            }

            me->GetMotionMaster()->MovePath(WAYPOINT_PATH, FORCED_MOVEMENT_NONE);
        }

        void JustSummoned(Creature* summoned) override
        {
            _summons.Summon(summoned);
        }

        void EnterEvadeMode(EvadeReason /*why*/) override
        {
        }

        void MovementInform(uint32 type, uint32 point) override
        {
            // Arrived at the route's first node under real pathfinding -- hand
            // over to the waypoint generator from here.
            if (type == POINT_MOTION_TYPE)
            {
                if (point == POINT_PATH_START)
                    me->GetMotionMaster()->MovePath(WAYPOINT_PATH, FORCED_MOVEMENT_NONE);

                return;
            }

            if (type != WAYPOINT_MOTION_TYPE)
                return;

            me->SetHomePosition(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ(), me->GetOrientation());

            // waypoint_data path 39436 has 17 points (1..17) on this fork; 48 was the
            // Cata path length and never arrived, so the caravan never cleaned itself up.
            if (point == 17)
            {
                _summons.DespawnAll();
                me->DespawnOrUnsummon();
            }
        }

        void JustEngagedWith(Unit* /*who*/) override
        {
            _events.ScheduleEvent(EVENT_PROVEDITOR_1, Milliseconds(urand(4000, 12000)));
        }

        void UpdateAI(uint32 const diff) override
        {
            DoMeleeAttackIfReady();

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;

            _events.Update(diff);

            while (uint32 eventId = _events.ExecuteEvent())
            {
                switch (eventId)
                {
                case EVENT_PROVEDITOR_1:
                    if (auto victim = me->GetVictim())
                        me->CastSpell(victim, SPELL_UPPERCUT);

                    _events.ScheduleEvent(EVENT_PROVEDITOR_1, Milliseconds(urand(11000, 16000)));
                    break;
                default:
                    break;
                }
            }
        }

    private:
        EventMap _events;
        SummonList _summons;
        ObjectGuid _slavedriverGUID;
        uint16 _checkTimer = 2000;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_twilight_proveditorAI(creature);
    }
};

class npc_twilight_slavedriver : public CreatureScript
{
public:
    npc_twilight_slavedriver() : CreatureScript("npc_twilight_slavedriver") { }

    struct npc_twilight_slavedriverAI : public ScriptedAI
    {
        npc_twilight_slavedriverAI(Creature* creature) : ScriptedAI(creature) {}

        void IsSummonedBy(WorldObject* summoner) override
        {
            if (auto owner = summoner->ToCreature())
                _proveditorGUID = owner->GetGUID();

            _events.ScheduleEvent(EVENT_SLAVEDRIVER_CHECK, Milliseconds(1000));
        }

        void JustEngagedWith(Unit* /*who*/) override
        {
        }

        void UpdateAI(uint32 const diff) override
        {
            DoMeleeAttackIfReady();

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;

            _events.Update(diff);

            while (uint32 eventId = _events.ExecuteEvent())
            {
                switch (eventId)
                {
                case EVENT_SLAVEDRIVER_CHECK:
                    if (auto prove = ObjectAccessor::GetCreature(*me, _proveditorGUID))
                    {
                        if (!prove->IsInCombat())
                        {
                            me->GetMotionMaster()->MoveFollow(prove, 0.6f, 1.5f * M_PI, MOTION_SLOT_ACTIVE);
                            me->GetThreatMgr().ClearAllThreat();

                            if (me->IsInCombat())
                                if (auto victim = me->GetVictim())
                                    prove->AI()->AttackStart(victim);
                        }
                        else
                        {
                            me->GetMotionMaster()->Clear();

                            if (!me->IsInCombat())
                                if (auto victim = prove->GetVictim())
                                    me->AI()->AttackStart(victim);
                        }
                    }
                    _events.ScheduleEvent(EVENT_SLAVEDRIVER_CHECK, Milliseconds(1000));
                    break;
                default:
                    break;
                }
            }
        }

    private:
        ObjectGuid _proveditorGUID;
        EventMap _events;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_twilight_slavedriverAI(creature);
    }
};

class npc_twilight_slave : public CreatureScript
{
public:
    npc_twilight_slave() : CreatureScript("npc_twilight_slave") { }

    struct npc_twilight_slaveAI : public ScriptedAI
    {
        npc_twilight_slaveAI(Creature* creature) : ScriptedAI(creature) {}

        void IsSummonedBy(WorldObject* summoner) override
        {
            if (auto owner = summoner->ToCreature())
                _proveditorGUID = owner->GetGUID();

            if (auto drive = me->FindNearestCreature(NPC_SLAVE_DRIVER, 10.f))
                _slavedriverGUID = drive->GetGUID();

            me->SetReactState(REACT_PASSIVE);
            CastWithDelay(me, 200, me, SPELL_HOLD_BURDEN);
            _opponentsDead = false;

            _events.ScheduleEvent(EVENT_TWILIGHT_SLAVE_CHECK, Milliseconds(1000));
        }

        void SetData(uint32 data, uint32 /*state*/) override
        {
            switch (data)
            {
            case 1:
                _whichSlave = 1;
                break;
            case 2:
                _whichSlave = 2;
                break;
            case 3:
                _whichSlave = 3;
                break;
            default:
                break;
            }
        }

        void UpdateAI(uint32 const diff) override
        {
            DoMeleeAttackIfReady();

            _events.Update(diff);

            while (uint32 eventId = _events.ExecuteEvent())
            {
                switch (eventId)
                {
                case EVENT_TWILIGHT_SLAVE_CHECK:
                    if (auto prove = ObjectAccessor::GetCreature(*me, _proveditorGUID))
                    {
                        if (!prove->IsInCombat())
                        {
                            switch (_whichSlave)
                            {
                            case 1:
                                me->SetControlled(false, UNIT_STATE_ROOT);
                                me->GetMotionMaster()->MoveFollow(prove, 2.0f, 0.7f * M_PI);
                                break;
                            case 2:
                                me->SetControlled(false, UNIT_STATE_ROOT);
                                me->GetMotionMaster()->MoveFollow(prove, 2.0f, 1.0f * M_PI);
                                break;
                            case 3:
                                me->SetControlled(false, UNIT_STATE_ROOT);
                                me->GetMotionMaster()->MoveFollow(prove, 2.0f, 1.3f * M_PI);
                                break;
                            default:
                                break;
                            }
                        }
                        else
                        {
                            me->GetMotionMaster()->Clear();
                            me->SetControlled(true, UNIT_STATE_ROOT);
                        }

                        if (!_opponentsDead)
                        {
                            if (auto driver = ObjectAccessor::GetCreature(*me, _slavedriverGUID))
                            {
                                if (!driver->IsAlive())
                                    if (!prove->IsAlive())
                                    {
                                        _opponentsDead = true;
                                        me->GetMotionMaster()->Clear();
                                        me->RemoveAura(SPELL_HOLD_BURDEN);
                                        me->CastSpell(me, SPELL_SUMMON_SUPPLIES);
                                        CastWithDelay(me, 2500, me, SPELL_FEAR_VISUAL);
                                        me->DespawnOrUnsummon( Milliseconds(6000));
                                    }
                            }
                        }
                    }
                    _events.ScheduleEvent(EVENT_TWILIGHT_SLAVE_CHECK, Milliseconds(800));
                    break;
                default:
                    break;
                }
            }
        }

    private:
        bool _opponentsDead = false;
        uint8 _whichSlave = 0;
        ObjectGuid _proveditorGUID;
        ObjectGuid _slavedriverGUID;
        EventMap _events;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_twilight_slaveAI(creature);
    }
};
//

enum PreppingSoil
{
    NPC_FLAMEWARD = 3640460,
};

class go_flameward_inferno : public GameObjectScript
{
public:
    go_flameward_inferno() : GameObjectScript("go_flameward_inferno") { }

    bool OnGossipHello(Player* player, GameObject* go) override
    {
        if (!player->FindNearestCreature(NPC_FLAMEWARD, 20.f))
        {
            go->SetLootState(GO_READY);
            go->UseDoorOrButton(0, false, player);

            if (auto flameward = player->SummonCreature(NPC_FLAMEWARD, go->GetPositionX(), go->GetPositionY() + 0.1f, go->GetPositionZ() + 1.8f, go->GetOrientation(), TEMPSUMMON_MANUAL_DESPAWN))
                flameward->setActive(true);
        }

        return true;
    }
};

enum QuestPrepping
{
    QUEST_PREPPING_THE_SOIL = 25502,

    NPC_ASHBEARER = 3646925,
    NPC_KILL_CREDIT_OBJ_1 = 3640461,
    NPC_KILL_CREDIT_OBJ_2 = 3640462,

    NPC_FLAMEWARD_HELPER = 3675029,
    // Spawn GUIDs of the five NPC_FLAMEWARD_HELPER anchors, one per Ashbearer
    // ring below. Laid down by HyjalCata/119_flameward_helper_spawns.sql in the
    // order the AshSpawnPosition arrays expect. The values these replaced were
    // nelt_world spawn guids (258933-937) with the creature-ENTRY offset applied
    // to them by mistake, so the switch below could never match.
    NPC_FLAMEWARD_HELPER_GUID_1 = 15400001,
    NPC_FLAMEWARD_HELPER_GUID_2 = 15400002,
    NPC_FLAMEWARD_HELPER_GUID_3 = 15400003,
    NPC_FLAMEWARD_HELPER_GUID_4 = 15400004,
    NPC_FLAMEWARD_HELPER_GUID_5 = 15400005,

    SPELL_COSMETIC_SHIELD = 75454,
};

const Position AshSpawnPosition1[] =
{
    { 4376.3364f, -2340.976f, 1151.636f },
    { 4357.4663f, -2347.303f, 1151.865f },
    { 4345.1542f, -2327.608f, 1154.054f },
    { 4362.5048f, -2306.074f, 1159.168f }
};

const Position AshSpawnPosition2[] =
{
    { 4718.090f, -2422.2038f, 1167.046f },
    { 4705.526f, -2381.7275f, 1169.674f },
    { 4683.125f, -2393.2082f, 1162.697f },
    { 4695.034f, -2429.7006f, 1159.009f }
};

const Position AshSpawnPosition3[] =
{
    { 4696.59082f, -2618.6320f, 1150.6185f },
    { 4669.40722f, -2626.2204f, 1149.2640f },
    { 4659.32617f, -2647.6511f, 1148.9287f },
    { 4680.89892f, -2681.4392f, 1156.8551f }
};

const Position AshSpawnPosition4[] =
{
    { 4591.5971f, -2697.4013f, 1140.8170f },
    { 4613.8149f, -2686.0078f, 1140.3431f },
    { 4626.1435f, -2709.4343f, 1146.9135f },
    { 4601.7211f, -2730.8833f, 1148.4626f }
};

const Position AshSpawnPosition5[] =
{
    { 4366.799f, -2547.478f, 1120.437f },
    { 4399.268f, -2534.519f, 1116.601f },
    { 4415.128f, -2559.662f, 1119.860f },
    { 4388.924f, -2581.268f, 1121.252f }
};

class npc_activated_flameward : public CreatureScript
{
public:
    npc_activated_flameward() : CreatureScript("npc_activated_flameward") { }

    struct npc_activated_flamewardAI : public ScriptedAI
    {
        npc_activated_flamewardAI(Creature* creature) : ScriptedAI(creature), _summons(me) {}

        void IsSummonedBy(WorldObject* summoner) override
        {
            me->SetReactState(REACT_PASSIVE);
            CastWithDelay(me, 100, me, SPELL_COSMETIC_SHIELD);

            if (auto player = summoner->ToPlayer())
            {
                _playerGUID = player->GetGUID();
                player->KilledMonsterCredit(NPC_KILL_CREDIT_OBJ_1);
            }

            if (auto locationhelper = me->FindNearestCreature(NPC_FLAMEWARD_HELPER, 10.f))
            {
                // GetSpawnId(), NOT GetGUID().GetCounter(): the latter is the map's
                // runtime object counter (Creature::LoadCreatureFromDB assigns it via
                // GenerateLowGuid), so it never equals the DB spawn ids below and the
                // switch always fell through to default -- no Ashbearer ever spawned.
                _flamewardHelperGUID = locationhelper->GetSpawnId();

                _started = true;
                TalkWithDelay(me->AI(), 1000, 0, _playerGUID);
                _events.ScheduleEvent(EVENT_FLAMEWARD_1, Milliseconds(3000));
            }

            _events.ScheduleEvent(EVENT_FLAMEWARD_CHECK, Milliseconds(1000));
            _events.ScheduleEvent(EVENT_FLAMEWARD_DESPAWN, Milliseconds(299900));
        }

        void JustDied(Unit* /* killer */) override
        {
            AiTalk(me->AI(), 2, _playerGUID);
            _summons.DespawnAll();
        }

        void SpellHit(Unit* /*who*/, SpellInfo const* spellInfo) override
        {
            if (spellInfo->Id == SPELL_DUMMY_PING_2)
            {
                _summons.RemoveNotExisting();

                if (_counter < 4)
                {
                    _counter++;
                    _events.ScheduleEvent(EVENT_FLAMEWARD_2, Milliseconds(6500));
                }
                else
                {
                    AiTalk(me->AI(), 1, _playerGUID);
                    me->DespawnOrUnsummon();
                    if (auto player = ObjectAccessor::GetPlayer(*me, _playerGUID))
                        player->KilledMonsterCredit(NPC_KILL_CREDIT_OBJ_2);
                }
            }
        }

        void UpdateAI(uint32 const diff) override
        {
            _events.Update(diff);

            while (uint32 eventId = _events.ExecuteEvent())
            {
                switch (eventId)
                {
                case EVENT_FLAMEWARD_CHECK:
                    if (_started)
                    {
                        if (auto player = ObjectAccessor::GetPlayer(*me, _playerGUID))
                        {
                            if (!player->IsAlive())
                            {
                                _started = false;
                                _summons.DespawnAll();
                                me->DespawnOrUnsummon();
                                AiTalk(me->AI(), 2, _playerGUID);
                            }

                            if (me->GetDistance(player) >= 60.f)
                            {
                                _started = false;
                                _summons.DespawnAll();
                                me->DespawnOrUnsummon();
                            }

                            if (player->GetQuestStatus(QUEST_PREPPING_THE_SOIL) == QUEST_STATUS_NONE)
                            {
                                _started = false;
                                _summons.DespawnAll();
                                me->DespawnOrUnsummon();
                            }
                        }
                    }
                    _events.ScheduleEvent(EVENT_FLAMEWARD_CHECK, Milliseconds(1000));
                    break;
                case EVENT_FLAMEWARD_DESPAWN:
                    _started = false;
                    _summons.DespawnAll();
                    me->DespawnOrUnsummon();
                    break;
                case EVENT_FLAMEWARD_1:
                    _counter = 1;

                    switch (_flamewardHelperGUID)
                    {
                    case NPC_FLAMEWARD_HELPER_GUID_1:
                        if (auto ash = me->SummonCreature(NPC_ASHBEARER, AshSpawnPosition1[urand(0, 3)], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10000))
                        {
                            _summons.Summon(ash);
                            ash->SetHomePosition(me->GetPositionX(), me->GetPositionY() + 2, me->GetPositionZ() + 0.5f, me->GetOrientation());
                        }
                        break;
                    case NPC_FLAMEWARD_HELPER_GUID_2:
                        if (auto ash = me->SummonCreature(NPC_ASHBEARER, AshSpawnPosition2[urand(0, 3)], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10000))
                        {
                            _summons.Summon(ash);
                            ash->SetHomePosition(me->GetPositionX(), me->GetPositionY() + 2, me->GetPositionZ() + 0.5f, me->GetOrientation());
                        }
                        break;
                    case NPC_FLAMEWARD_HELPER_GUID_3:
                        if (auto ash = me->SummonCreature(NPC_ASHBEARER, AshSpawnPosition3[urand(0, 3)], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10000))
                        {
                            _summons.Summon(ash);
                            ash->SetHomePosition(me->GetPositionX(), me->GetPositionY() + 2, me->GetPositionZ() + 0.5f, me->GetOrientation());
                        }
                        break;
                    case NPC_FLAMEWARD_HELPER_GUID_4:
                        if (auto ash = me->SummonCreature(NPC_ASHBEARER, AshSpawnPosition4[urand(0, 3)], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10000))
                        {
                            _summons.Summon(ash);
                            ash->SetHomePosition(me->GetPositionX(), me->GetPositionY() + 2, me->GetPositionZ() + 0.5f, me->GetOrientation());
                        }
                        break;
                    case NPC_FLAMEWARD_HELPER_GUID_5:
                        if (auto ash = me->SummonCreature(NPC_ASHBEARER, AshSpawnPosition5[urand(0, 3)], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10000))
                        {
                            _summons.Summon(ash);
                            ash->SetHomePosition(me->GetPositionX(), me->GetPositionY() + 2, me->GetPositionZ() + 0.5f, me->GetOrientation());
                        }
                        break;
                    default:
                        break;
                    }
                    break;
                case EVENT_FLAMEWARD_2:
                    switch (_flamewardHelperGUID)
                    {
                    case NPC_FLAMEWARD_HELPER_GUID_1:
                        if (auto ash = me->SummonCreature(NPC_ASHBEARER, AshSpawnPosition1[urand(0, 3)], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10000))
                        {
                            _summons.Summon(ash);
                            ash->SetHomePosition(me->GetPositionX(), me->GetPositionY() + 2, me->GetPositionZ() + 0.5f, me->GetOrientation());
                        }
                        break;
                    case NPC_FLAMEWARD_HELPER_GUID_2:
                        if (auto ash = me->SummonCreature(NPC_ASHBEARER, AshSpawnPosition2[urand(0, 3)], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10000))
                        {
                            _summons.Summon(ash);
                            ash->SetHomePosition(me->GetPositionX(), me->GetPositionY() + 2, me->GetPositionZ() + 0.5f, me->GetOrientation());
                        }
                        break;
                    case NPC_FLAMEWARD_HELPER_GUID_3:
                        if (auto ash = me->SummonCreature(NPC_ASHBEARER, AshSpawnPosition3[urand(0, 3)], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10000))
                        {
                            _summons.Summon(ash);
                            ash->SetHomePosition(me->GetPositionX(), me->GetPositionY() + 2, me->GetPositionZ() + 0.5f, me->GetOrientation());
                        }
                        break;
                    case NPC_FLAMEWARD_HELPER_GUID_4:
                        if (auto ash = me->SummonCreature(NPC_ASHBEARER, AshSpawnPosition4[urand(0, 3)], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10000))
                        {
                            _summons.Summon(ash);
                            ash->SetHomePosition(me->GetPositionX(), me->GetPositionY() + 2, me->GetPositionZ() + 0.5f, me->GetOrientation());
                        }
                        break;
                    case NPC_FLAMEWARD_HELPER_GUID_5:
                        if (auto ash = me->SummonCreature(NPC_ASHBEARER, AshSpawnPosition5[urand(0, 3)], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10000))
                        {
                            _summons.Summon(ash);
                            ash->SetHomePosition(me->GetPositionX(), me->GetPositionY() + 2, me->GetPositionZ() + 0.5f, me->GetOrientation());
                        }
                        break;
                    default:
                        break;
                    }
                    break;
                default:
                    break;
                }
            }
        }
    private:
        bool _started = false;
        EventMap _events;
        SummonList _summons;
        uint16 _counter = 0;
        uint32 _flamewardHelperGUID = 0;  // low GUID counter (compared against spawn-GUID constants)
        ObjectGuid _playerGUID;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_activated_flamewardAI(creature);
    }
};

enum AessinasMiracle
{
    NPC_HAMUUL_GROOVE = 3639858,
    NPC_SUMMONED_AESSINA = 3641406,

    SPELL_SWITCH_SEAT_01 = 84926,
    SPELL_CHANNEL_BEAM_1 = 76883,
    SPELL_SPOTLIGHT_1 = 77589,
    SPELL_SPEED_MINUS_90 = 47373,
};

class npc_aessina_miracle_vehicle : public CreatureScript
{
public:
    npc_aessina_miracle_vehicle() : CreatureScript("npc_aessina_miracle_vehicle") { }

    struct npc_aessina_miracle_vehicleAI : public VehicleAI
    {
        npc_aessina_miracle_vehicleAI(Creature* creature) : VehicleAI(creature), _summons(me) {}

        void IsSummonedBy(WorldObject* summoner) override
        {
            me->SetReactState(REACT_PASSIVE);
            // update = true: the spawn was already sent in the summoner's phase, so nearby players
            // need the visibility refresh or they keep a stale copy of the vehicle
            me->SetPhaseMask(32, true);
            me->setActive(true);
            me->SetControlled(true, UNIT_STATE_ROOT);
            CastWithDelay(me, 100, me, SPELL_SPEED_MINUS_90);
            CastWithDelay(me, 100, me, SPELL_SPOTLIGHT_1);

            if (auto player = summoner->ToPlayer())
            {
                _playerGUID = player->GetGUID();
                CastWithDelay(player, 100, me, SPELL_RIDE_VEHICLE);
            }

            _events.ScheduleEvent(EVENT_AESSINA_CHECK, Milliseconds(1000));
        }

        void PassengerBoarded(Unit* passenger, int8 seatId, bool apply) override
        {
            if (apply && passenger->IsPlayer())
            {
                if (seatId == 0)
                {
                    if (auto aessina = me->SummonCreature(NPC_SUMMONED_AESSINA, me->GetPositionX(), me->GetPositionY(), me->GetPositionZ(), me->GetOrientation(), TEMPSUMMON_MANUAL_DESPAWN))
                    {
                        aessina->setActive(true);  // AC: was me->setActive(aessina) (Creature*->bool); intent is to keep the summon active
                        _aessinaGUID = aessina->GetGUID();
                        _summons.Summon(aessina);
                        CastWithDelay(aessina, 300, me, SPELL_RIDE_VEHICLE_SEAT_02);
                    }

                    _events.ScheduleEvent(EVENT_AESSINA_VEH_1, Milliseconds(2000));
                }
                else
                    passenger->CastSpell(passenger, SPELL_SWITCH_SEAT_01);
            }

            if (!apply && passenger->IsPlayer())
            {
                if (seatId == 0)
                {
                    _summons.DespawnAll();
                    me->DespawnOrUnsummon();
                }
            }
        }

        void UpdateAI(uint32 const diff) override
        {
            _events.Update(diff);

            while (uint32 eventId = _events.ExecuteEvent())
            {
                switch (eventId)
                {
                case EVENT_AESSINA_CHECK:
                    if (auto player = ObjectAccessor::GetPlayer(*me, _playerGUID))
                    {
                        if (!player->IsAlive())
                        {
                            _summons.DespawnAll();
                            me->DespawnOrUnsummon();
                        }

                        if (me->GetDistance(player) >= 50.f)
                        {
                            _summons.DespawnAll();
                            me->DespawnOrUnsummon();
                        }
                    }
                    _events.ScheduleEvent(EVENT_AESSINA_CHECK, Milliseconds(1000));
                    break;
                case EVENT_AESSINA_VEH_1:
                    me->SetControlled(false, UNIT_STATE_ROOT);
                    me->GetMotionMaster()->MovePoint(1, 5135.51f, -1756.11f, 1349.144f); // AC: dropped 4.3.4 'generatePath=false' bool

                    if (auto aessina1 = ObjectAccessor::GetCreature(*me, _aessinaGUID))
                        if (auto aessina = aessina1->AI())
                        {
                            TalkWithDelay(aessina, 1000, 0, _playerGUID);
                            TalkWithDelay(aessina, 8000, 1, _playerGUID);
                            _events.ScheduleEvent(EVENT_AESSINA_VEH_2, Milliseconds(15000));
                        }
                    break;
                case EVENT_AESSINA_VEH_2:
                    if (auto aessina1 = ObjectAccessor::GetCreature(*me, _aessinaGUID))
                        if (auto aessina = aessina1->AI())
                        {
                            TalkWithDelay(aessina, 1000, 2, _playerGUID);
                            TalkWithDelay(aessina, 9000, 3, _playerGUID);
                            _events.ScheduleEvent(EVENT_AESSINA_VEH_3, Milliseconds(17000));
                        }
                    break;
                case EVENT_AESSINA_VEH_3:
                    if (auto aessina1 = ObjectAccessor::GetCreature(*me, _aessinaGUID))
                        if (auto aessina = aessina1->AI())
                        {
                            TalkWithDelay(aessina, 1000, 4, _playerGUID);
                            TalkWithDelay(aessina, 9500, 5, _playerGUID);
                            _events.ScheduleEvent(EVENT_AESSINA_VEH_4, Milliseconds(16500));
                        }
                    break;
                case EVENT_AESSINA_VEH_4:
                    if (auto aessina1 = ObjectAccessor::GetCreature(*me, _aessinaGUID))
                        if (auto aessina = aessina1->AI())
                        {
                            TalkWithDelay(aessina, 1000, 6, _playerGUID);
                            _events.ScheduleEvent(EVENT_AESSINA_VEH_5, Milliseconds(2500));
                        }
                    break;
                case EVENT_AESSINA_VEH_5:
                    if (auto player = ObjectAccessor::GetPlayer(*me, _playerGUID))
                    {
                        if (auto hamuul = me->FindNearestCreature(NPC_HAMUUL_GROOVE, 40.f))
                        {
                            _summons.DespawnAll();
                            me->DespawnOrUnsummon();
                            player->ExitVehicle();
                            TalkWithDelay(hamuul->AI(), 2000, 0, _playerGUID);
                        }
                    }
                    break;
                default:
                    break;
                }
            }
        }
    private:
        ObjectGuid _playerGUID;
        ObjectGuid _aessinaGUID;
        EventMap _events;
        SummonList _summons;
    };
    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_aessina_miracle_vehicleAI(creature);
    }
};

enum QuestStrenghtofTortolla
{
    QUEST_THE_STRENGTH_OF_TORTOLLA = 25915,
    QUEST_FINISH_NEMESIS = 25923,

    NPC_QUEST_EVENT_TRIGGER = 3675014,

    SPELL_NEMESIS_CRYSTAL_EXAMINATION = 77753,
    SPELL_CHILD_OF_TORTOLLA_AURA = 77736,
    SPELL_PING_CHILD = 77770,
    SPELL_CHILD_SHELL = 77775,
};

class npc_strength_of_tortolla : public CreatureScript
{
public:
    npc_strength_of_tortolla() : CreatureScript("npc_strength_of_tortolla") { }

    struct npc_strength_of_tortollaAI : public ScriptedAI
    {
        npc_strength_of_tortollaAI(Creature* creature) : ScriptedAI(creature) {}

        void IsSummonedBy(WorldObject* summoner) override
        {
            me->SetReactState(REACT_PASSIVE);
            me->setActive(true);

            if (auto player = summoner->ToPlayer())
            {
                CastWithDelay(me, 100, player, SPELL_CHILD_OF_TORTOLLA_AURA);
                _playerGUID = player->GetGUID();
                me->GetMotionMaster()->MoveFollow(player, 0.7f, 0.3f * M_PI);
            }

            _events.ScheduleEvent(EVENT_TORTOLLA_CHECK, Milliseconds(1000));
        }
        void SpellHit(Unit* /*who*/, SpellInfo const* spellInfo) override
        {
            if (spellInfo->Id == SPELL_PING_CHILD)
            {
                me->CastSpell(me, SPELL_CHILD_SHELL);
            }
        }

        void JustDied(Unit* /*killer*/) override
        {
            if (auto player = ObjectAccessor::GetPlayer(*me, _playerGUID))
                player->RemoveAura(SPELL_CHILD_OF_TORTOLLA_AURA);
        }

        void UpdateAI(uint32 const diff) override
        {
            DoMeleeAttackIfReady();

            _events.Update(diff);

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;

            while (uint32 eventId = _events.ExecuteEvent())
            {
                switch (eventId)
                {
                case EVENT_TORTOLLA_CHECK:
                    if (auto player = ObjectAccessor::GetPlayer(*me, _playerGUID))
                    {
                        if (player->GetQuestStatus(QUEST_THE_STRENGTH_OF_TORTOLLA) == QUEST_STATUS_INCOMPLETE)
                        {
                            if (!_inProgress)
                            {
                                if (auto trigger = me->FindNearestCreature(NPC_QUEST_EVENT_TRIGGER, 10.f))
                                {
                                    _inProgress = true;
                                    me->CastSpell(me, SPELL_ROOT);
                                    me->SetFacingToObject(trigger);
                                    me->CastSpell(trigger, SPELL_NEMESIS_CRYSTAL_EXAMINATION);
                                    trigger->CastSpell(player, SPELL_NEMESIS_CRYSTAL_EXAMINATION);
                                    AiTalk(me->AI(), 0, _playerGUID);
                                    _events.ScheduleEvent(EVENT_CHILD_OF_TORTOLLA_1, Milliseconds(6000));
                                }
                            }
                        }

                        if (!player->IsAlive())
                        {
                            me->DespawnOrUnsummon();
                            player->RemoveAura(SPELL_CHILD_OF_TORTOLLA_AURA);
                        }

                        if (player->GetQuestStatus(QUEST_THE_STRENGTH_OF_TORTOLLA) == QUEST_STATUS_NONE ||
                            player->GetQuestStatus(QUEST_FINISH_NEMESIS) == QUEST_STATUS_REWARDED)
                        {
                            me->DespawnOrUnsummon();
                            player->RemoveAura(SPELL_CHILD_OF_TORTOLLA_AURA);
                        }

                        if (me->GetReactState() != REACT_PASSIVE)
                        {
                            me->SetReactState(REACT_PASSIVE);
                            me->GetMotionMaster()->MoveFollow(player, 0.7f, 0.3f * M_PI);
                        }

                        if (me->GetDistance(player) > 80.f)
                        {
                            me->DespawnOrUnsummon();
                            player->RemoveAura(SPELL_CHILD_OF_TORTOLLA_AURA);
                        }
                    }
                    _events.ScheduleEvent(EVENT_TORTOLLA_CHECK, Milliseconds(1000));
                    break;
                case EVENT_CHILD_OF_TORTOLLA_1:
                    me->RemoveAura(SPELL_ROOT);
                    break;
                default:
                    break;
                }
            }
        }
    private:
        bool _inProgress = false;
        ObjectGuid _playerGUID;
        EventMap _events;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_strength_of_tortollaAI(creature);
    }
};

enum QuestAgilityTraining
{
    QUEST_AGILITY_TRAINING = 25499,

    SPELL_AGILITY_TRAINING_AURA = 75397,
    SPELL_IMMUNITY_ALL = 4309,
};

class npc_blazing_trainer_agility_training : public CreatureScript
{
public:
    npc_blazing_trainer_agility_training() : CreatureScript("npc_blazing_trainer_agility_training") { }

    struct npc_blazing_trainer_agility_trainingAI : public ScriptedAI
    {
        npc_blazing_trainer_agility_trainingAI(Creature* creature) : ScriptedAI(creature) {}

        void IsSummonedBy(WorldObject* summoner) override
        {
            //me->SetReactState(REACT_PASSIVE);
            me->setActive(true);
            me->SetControlled(true, UNIT_STATE_ROOT);

            if (auto player = summoner->ToPlayer())
            {
                _playerGUID = player->GetGUID();
                player->CastSpell(player, SPELL_DISMOUNT_AND_CANCEL_ALL_SHAPESHIFTS);
                TalkWithDelay(me->AI(), 100, 0, _playerGUID);
                CastWithDelay(me, 100, me, SPELL_IMMUNITY_ALL);
                _events.ScheduleEvent(EVENT_AGILITY_TRAINER_1, Milliseconds(500));
            }

            _events.ScheduleEvent(EVENT_AGILITY_TRAINER_2, Milliseconds(1000));
        }

        void UpdateAI(uint32 const diff) override
        {
            // Every branch below ends the encounter, so each one RETURNS.
            //
            // They used to fall through into each other, which was an outright
            // quest-breaker: when the player died, the first branch despawned the
            // trainer but execution carried on into the "< 1 yard" check -- and a
            // corpse is essentially always within a yard of the trainer chasing
            // it -- so dying during Agility Training also called
            // FailQuest(QUEST_AGILITY_TRAINING). The same fall-through let the
            // fail branches run after the QUEST_STATUS_COMPLETE branch had
            // already decided the run was a success.
            //
            // Throttled to once a second: this used to do two GetQuestStatus
            // lookups plus two GetDistance calls on EVERY tick for the whole
            // duration of the chase, and none of these conditions can change
            // meaningfully faster than that.
            if (_checkTimer <= diff)
            {
                _checkTimer = 1000;

                if (auto player = ObjectAccessor::GetPlayer(*me, _playerGUID))
                {
                    if (!player->IsAlive())
                    {
                        player->RemoveAura(SPELL_AGILITY_TRAINING_AURA);
                        me->DespawnOrUnsummon();
                        return;
                    }

                    QuestStatus const status = player->GetQuestStatus(QUEST_AGILITY_TRAINING);
                    if (status == QUEST_STATUS_NONE || status == QUEST_STATUS_COMPLETE)
                    {
                        player->CombatStop();
                        me->DespawnOrUnsummon();
                        return;
                    }

                    float const distance = me->GetDistance(player);
                    if (distance > 80.f)
                    {
                        player->CombatStop();
                        player->RemoveAura(SPELL_AGILITY_TRAINING_AURA);
                        me->DespawnOrUnsummon();
                        return;
                    }

                    if (distance < 1.f)
                    {
                        me->SetControlled(true, UNIT_STATE_ROOT);
                        AiTalk(me->AI(), 1, _playerGUID);
                        player->FailQuest(QUEST_AGILITY_TRAINING);
                        player->CombatStop();
                        player->RemoveAura(SPELL_AGILITY_TRAINING_AURA);
                        me->DespawnOrUnsummon();
                        return;
                    }

                    // 4994 is the raw Cata sub-area; DC map 750 bakes a single area id
                    // (DC_HYJAL_AREAID 4923), so this test failed on the very first tick
                    // and auto-failed the quest. Two sibling AIs were already patched.
                    if (player->GetAreaId() != DC_HYJAL_AREAID)
                    {
                        me->SetControlled(true, UNIT_STATE_ROOT);
                        AiTalk(me->AI(), 2, _playerGUID);
                        player->FailQuest(QUEST_AGILITY_TRAINING);
                        player->CombatStop();
                        player->RemoveAura(SPELL_AGILITY_TRAINING_AURA);
                        me->DespawnOrUnsummon();
                        return;
                    }
                }
            }
            else
                _checkTimer -= diff;

            _events.Update(diff);

            while (uint32 eventId = _events.ExecuteEvent())
            {
                switch (eventId)
                {
                case EVENT_AGILITY_TRAINER_1:
                    me->SetControlled(false, UNIT_STATE_ROOT);

                    if (auto player = ObjectAccessor::GetPlayer(*me, _playerGUID))
                        me->AI()->AttackStart(player);
                    break;
                case EVENT_AGILITY_TRAINER_2:
                    me->SetHomePosition(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ(), me->GetOrientation());
                    _events.ScheduleEvent(EVENT_AGILITY_TRAINER_2, Milliseconds(1000));
                    break;
                default:
                    break;
                }
            }
        }
    private:
        uint32 _checkTimer = 1000;
        ObjectGuid _playerGUID;
        EventMap _events;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_blazing_trainer_agility_trainingAI(creature);
    }
};

enum MentalTrainingSpeaking
{
    EVENT_QUESTION_1 = 1,      // 'Do Dogs bark?'             	   -- Yes
    EVENT_QUESTION_2 = 2,      // 'Are Oceans filled with water?'  -- Yes
    EVENT_QUESTION_3 = 3,      // 'Is Fire hot?'                   -- Yes
    EVENT_QUESTION_4 = 4,      // 'Is Vinegar sour?'               -- Yes
    EVENT_QUESTION_5 = 5,      // 'Is Blood red?'                  -- Yes
    EVENT_QUESTION_6 = 6,      // 'Do Maggots feast on corpses?'   -- Yes
    EVENT_QUESTION_7 = 7,      // 'Do Wolves Howl?'                -- Yes
    EVENT_QUESTION_8 = 8,      // 'Do Murderers kill?'             -- Yes
    EVENT_QUESTION_9 = 9,      // 'Do Rivers flow upstream?'       -- No
    EVENT_QUESTION_10 = 10,    // 'Are Deserts lush?'              -- No
    EVENT_QUESTION_11 = 11,    // 'Are Slaves free?'               -- No
    EVENT_QUESTION_12 = 12,    // 'Do Liars speak the truth?'      -- No
    EVENT_QUESTION_13 = 13,    // 'Is Ice hot?'                    -- No
    EVENT_QUESTION_14 = 14,    // 'Do Giants tread lightly?'       -- No
    EVENT_QUESTION_15 = 15,    // 'Does Fire consume stone?'       -- No
    EVENT_QUESTION_16 = 16,    // 'Do Rocks float on water? '      -- No

    EVENT_START = 17,
    EVENT_ASK_QUESTION = 18,

    QUEST_MENTAL_TRAINING_SPEAKING_THE_TRUTH_TO_POWER = 25299,

    SPELL_YES = 73982,
    // Trigger spell(74010) Answer Yes Correct.  // Caster Aura Spell (74008) Answer the Question!
    // Trigger spell(74011) Answer Yes Incorrect // Caster Aura Spell (74009) Answer the Question!

    SPELL_NO = 73983,
    // Trigger spell(74012) Answer No Correct   // Caster Aura Spell (74009) Answer the Question!
    // Trigger spell(74013) Answer No Incorrect // Caster Aura Spell (74008) Answer the Question!

    SPELL_ANSWER_THE_QUESTION_YES_CONTROLLER = 74008,
    SPELL_ANSWER_THE_QUESTION_NO_CONTROLLER = 74009,

    SPELL_ANSWER_YES_CORRECT = 74010,
    SPELL_ANSWER_YES_INCORRECT = 74011,
    SPELL_ANSWER_NO_CORRECT = 74012,
    SPELL_ANSWER_NO_INCORRECT = 74013,

    SPELL_ANSWER_THE_QUESTION_YES_CORRECT_NO_INCORRECT = 74008,
    SPELL_ANSWER_THE_QUESTION_NO_CORRECT_YES_INCORRECT = 74009,

    SPELL_DISMISS_ORB_OF_ASCENSION = 76643,
    SPELL_MENTAL_TRAINING = 73984,

    SPELL_PING_ORB = 150000,
    // 9 secs idle check aura after 8 seconds send ping to orb
    SPELL_IDLE_CHECK_AURA = 150001,

    NPC_ORB_OF_ASCENSION = 3639601,
};

class npc_orb_of_ascension : public CreatureScript
{
public:
    npc_orb_of_ascension() : CreatureScript("npc_orb_of_ascension") { }

    struct npc_orb_of_ascensionAI : public ScriptedAI
    {
        npc_orb_of_ascensionAI(Creature* creature) : ScriptedAI(creature) {}

        bool EventStarted = false;
        bool WaitingForAnswer = false;
        uint32 WaitingForAnswerTimer = 8000;

        void IsSummonedBy(WorldObject* summoner) override
        {
            if (auto player = summoner->ToPlayer())
            {
                playerGUID = player->GetGUID();
                events.ScheduleEvent(EVENT_ASK_QUESTION, Milliseconds(3000));
                player->SetControlled(true, UNIT_STATE_ROOT);
            }
        }
        void SpellHit(Unit* who, SpellInfo const* spellInfo) override
        {

            if (spellInfo->Id == SPELL_PING_ORB)
                if (auto player = ObjectAccessor::GetPlayer(*me, playerGUID))
                    if (who->GetGUID() == playerGUID)
                    {
                        player->RemoveAura(SPELL_IDLE_CHECK_AURA);
                        WaitingForAnswer = false;
                        events.ScheduleEvent(EVENT_ASK_QUESTION, Milliseconds(3500));
                    }

            if (spellInfo->Id == SPELL_DISMISS_ORB_OF_ASCENSION)
                if (auto player = ObjectAccessor::GetPlayer(*me, playerGUID))
                    if (who->GetGUID() == playerGUID)
                    {
                        player->SetControlled(false, UNIT_STATE_ROOT);
                        player->RemoveAura(SPELL_IDLE_CHECK_AURA);
                        player->RemoveAura(SPELL_MENTAL_TRAINING);
                        me->DespawnOrUnsummon();
                    }
        }
        void JustDied(Unit* /*killer*/) override
        {
            if (auto player = ObjectAccessor::GetPlayer(*me, playerGUID))
            {
                player->SetControlled(false, UNIT_STATE_ROOT);
                player->RemoveAura(SPELL_IDLE_CHECK_AURA);
                player->RemoveAura(SPELL_MENTAL_TRAINING);
                me->DespawnOrUnsummon();

            }
        }
        void RandomEvent()
        {
            if (auto player = ObjectAccessor::GetPlayer(*me, playerGUID))
            {
                if (player->GetQuestStatus(QUEST_MENTAL_TRAINING_SPEAKING_THE_TRUTH_TO_POWER) == QUEST_STATUS_INCOMPLETE)
                {
                    uint8 InitEvents[16] = { EVENT_QUESTION_1, EVENT_QUESTION_2, EVENT_QUESTION_3, EVENT_QUESTION_4, EVENT_QUESTION_5, EVENT_QUESTION_6, EVENT_QUESTION_7,
                EVENT_QUESTION_8, EVENT_QUESTION_9, EVENT_QUESTION_10, EVENT_QUESTION_11, EVENT_QUESTION_12, EVENT_QUESTION_13, EVENT_QUESTION_14, EVENT_QUESTION_15, EVENT_QUESTION_16 };

                    // i think to do (should be NOT repeatable, now the events can be draw many times
                    uint8 number = urand(0, 15);
                    events.ScheduleEvent(InitEvents[number], Milliseconds(0));
                }
                else
                {
                    player->SetControlled(false, UNIT_STATE_ROOT);
                    player->RemoveAura(SPELL_IDLE_CHECK_AURA);
                    player->RemoveAura(SPELL_MENTAL_TRAINING);
                    me->DespawnOrUnsummon();
                }
            }
        }
        void UpdateAI(uint32 const diff) override
        {
            events.Update(diff);

            while (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                case EVENT_ASK_QUESTION:
                    if (auto player = ObjectAccessor::GetPlayer(*me, playerGUID))
                    {
                        if (!player->isDead())
                            RandomEvent();
                        else
                        {
                            player->RemoveAura(SPELL_MENTAL_TRAINING);
                            me->DespawnOrUnsummon();
                        }
                    }
                    break;
                    // for answer "yes"
                case EVENT_QUESTION_1:
                    me->AI()->Talk(0);
                    if (auto player = ObjectAccessor::GetPlayer(*me, playerGUID))
                    {
                        me->CastSpell(player, SPELL_ANSWER_THE_QUESTION_YES_CORRECT_NO_INCORRECT);
                        player->CastSpell(player, SPELL_IDLE_CHECK_AURA);
                        WaitingForAnswer = true;
                    }
                    break;
                case EVENT_QUESTION_2:
                    me->AI()->Talk(1);
                    if (auto player = ObjectAccessor::GetPlayer(*me, playerGUID))
                    {
                        me->CastSpell(player, SPELL_ANSWER_THE_QUESTION_YES_CORRECT_NO_INCORRECT);
                        player->CastSpell(player, SPELL_IDLE_CHECK_AURA);
                        WaitingForAnswer = true;
                    }
                    break;
                case EVENT_QUESTION_3:
                    me->AI()->Talk(2);
                    if (auto player = ObjectAccessor::GetPlayer(*me, playerGUID))
                    {
                        me->CastSpell(player, SPELL_ANSWER_THE_QUESTION_YES_CORRECT_NO_INCORRECT);
                        player->CastSpell(player, SPELL_IDLE_CHECK_AURA);
                        WaitingForAnswer = true;
                    }
                    break;
                case EVENT_QUESTION_4:
                    me->AI()->Talk(3);
                    if (auto player = ObjectAccessor::GetPlayer(*me, playerGUID))
                    {
                        me->CastSpell(player, SPELL_ANSWER_THE_QUESTION_YES_CORRECT_NO_INCORRECT);
                        player->CastSpell(player, SPELL_IDLE_CHECK_AURA);
                        WaitingForAnswer = true;
                    }
                    break;
                case EVENT_QUESTION_5:
                    me->AI()->Talk(4);
                    if (auto player = ObjectAccessor::GetPlayer(*me, playerGUID))
                    {
                        me->CastSpell(player, SPELL_ANSWER_THE_QUESTION_YES_CORRECT_NO_INCORRECT);
                        player->CastSpell(player, SPELL_IDLE_CHECK_AURA);
                        WaitingForAnswer = true;
                    }
                    break;
                case EVENT_QUESTION_6:
                    me->AI()->Talk(5);
                    if (auto player = ObjectAccessor::GetPlayer(*me, playerGUID))
                    {
                        me->CastSpell(player, SPELL_ANSWER_THE_QUESTION_YES_CORRECT_NO_INCORRECT);
                        player->CastSpell(player, SPELL_IDLE_CHECK_AURA);
                        WaitingForAnswer = true;
                    }
                    break;
                case EVENT_QUESTION_7:
                    me->AI()->Talk(6);
                    if (auto player = ObjectAccessor::GetPlayer(*me, playerGUID))
                    {
                        me->CastSpell(player, SPELL_ANSWER_THE_QUESTION_YES_CORRECT_NO_INCORRECT);
                        player->CastSpell(player, SPELL_IDLE_CHECK_AURA);
                        WaitingForAnswer = true;
                    }
                    break;
                case EVENT_QUESTION_8:
                    me->AI()->Talk(7);
                    if (auto player = ObjectAccessor::GetPlayer(*me, playerGUID))
                    {
                        me->CastSpell(player, SPELL_ANSWER_THE_QUESTION_YES_CORRECT_NO_INCORRECT);
                        player->CastSpell(player, SPELL_IDLE_CHECK_AURA);
                        WaitingForAnswer = true;
                    }
                    break;
                    // for answer "no"
                case EVENT_QUESTION_9:
                    me->AI()->Talk(8);
                    if (auto player = ObjectAccessor::GetPlayer(*me, playerGUID))
                    {
                        me->CastSpell(player, SPELL_ANSWER_THE_QUESTION_NO_CORRECT_YES_INCORRECT);
                        player->CastSpell(player, SPELL_IDLE_CHECK_AURA);
                        WaitingForAnswer = true;
                    }
                    break;
                case EVENT_QUESTION_10:
                    me->AI()->Talk(9);
                    if (auto player = ObjectAccessor::GetPlayer(*me, playerGUID))
                    {
                        me->CastSpell(player, SPELL_ANSWER_THE_QUESTION_NO_CORRECT_YES_INCORRECT);
                        player->CastSpell(player, SPELL_IDLE_CHECK_AURA);
                        WaitingForAnswer = true;
                    }
                    break;
                case EVENT_QUESTION_11:
                    me->AI()->Talk(10);
                    if (auto player = ObjectAccessor::GetPlayer(*me, playerGUID))
                    {
                        me->CastSpell(player, SPELL_ANSWER_THE_QUESTION_NO_CORRECT_YES_INCORRECT);
                        player->CastSpell(player, SPELL_IDLE_CHECK_AURA);
                        WaitingForAnswer = true;
                    }
                    break;
                case EVENT_QUESTION_12:
                    me->AI()->Talk(11);
                    if (auto player = ObjectAccessor::GetPlayer(*me, playerGUID))
                    {
                        me->CastSpell(player, SPELL_ANSWER_THE_QUESTION_NO_CORRECT_YES_INCORRECT);
                        player->CastSpell(player, SPELL_IDLE_CHECK_AURA);
                        WaitingForAnswer = true;
                    }
                    break;
                case EVENT_QUESTION_13:
                    me->AI()->Talk(12);
                    if (auto player = ObjectAccessor::GetPlayer(*me, playerGUID))
                    {
                        me->CastSpell(player, SPELL_ANSWER_THE_QUESTION_NO_CORRECT_YES_INCORRECT);
                        player->CastSpell(player, SPELL_IDLE_CHECK_AURA);
                        WaitingForAnswer = true;
                    }
                    break;
                case EVENT_QUESTION_14:
                    me->AI()->Talk(13);
                    if (auto player = ObjectAccessor::GetPlayer(*me, playerGUID))
                    {
                        me->CastSpell(player, SPELL_ANSWER_THE_QUESTION_NO_CORRECT_YES_INCORRECT);
                        player->CastSpell(player, SPELL_IDLE_CHECK_AURA);
                        WaitingForAnswer = true;
                    }
                    break;
                case EVENT_QUESTION_15:
                    me->AI()->Talk(14);
                    if (auto player = ObjectAccessor::GetPlayer(*me, playerGUID))
                    {
                        me->CastSpell(player, SPELL_ANSWER_THE_QUESTION_NO_CORRECT_YES_INCORRECT);
                        player->CastSpell(player, SPELL_IDLE_CHECK_AURA);
                        WaitingForAnswer = true;
                    }
                    break;
                case EVENT_QUESTION_16:
                    me->AI()->Talk(15);
                    if (auto player = ObjectAccessor::GetPlayer(*me, playerGUID))
                    {
                        me->CastSpell(player, SPELL_ANSWER_THE_QUESTION_NO_CORRECT_YES_INCORRECT);
                        player->CastSpell(player, SPELL_IDLE_CHECK_AURA);
                        WaitingForAnswer = true;
                    }
                    break;
                default:
                    break;
                }
            }
        }
    private:
        EventMap events;
        ObjectGuid playerGUID;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_orb_of_ascensionAI(creature);
    }
};

// main YES spells
class spell_answer_yes_master : public SpellScriptLoader
{
public:
    spell_answer_yes_master() : SpellScriptLoader("spell_answer_yes_master") { }

    class spell_answer_yes_master_SpellScript : public SpellScript
    {
        PrepareSpellScript(spell_answer_yes_master_SpellScript);

        bool Validate(SpellInfo const* /*spellEntry*/)
        {
            return true;
        }
        void HandleScriptEffect(SpellEffIndex /*effIndex*/)
        {
            if (Unit* caster = GetCaster())
            {
                if (caster->HasAura(SPELL_ANSWER_THE_QUESTION_YES_CORRECT_NO_INCORRECT))
                    caster->CastSpell(caster, SPELL_ANSWER_YES_CORRECT);
                else if (caster->HasAura(SPELL_ANSWER_THE_QUESTION_NO_CORRECT_YES_INCORRECT))
                    caster->CastSpell(caster, SPELL_ANSWER_YES_INCORRECT);
            }
        }
        void Register()
        {
            OnEffectHitTarget += SpellEffectFn(spell_answer_yes_master_SpellScript::HandleScriptEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
        }

    };
    SpellScript* GetSpellScript() const
    {
        return new spell_answer_yes_master_SpellScript();
    }
};

enum AnswerYesCorrect
{
    SPELL_ANSWER_THE_QUESTION_YES_CORRECT_NO_INCORRECT_AURA = 74008,
    SPELL_ANSWER_THE_QUESTION_NO_CORRECT_YES_INCORRECT_AURA = 74009,
};

class spell_answer_yes_correct : public SpellScriptLoader
{
public:
    spell_answer_yes_correct() : SpellScriptLoader("spell_answer_yes_correct") { }

    class spell_answer_yes_correct_SpellScript : public SpellScript
    {
        PrepareSpellScript(spell_answer_yes_correct_SpellScript);

        bool Validate(SpellInfo const* /*spellEntry*/)
        {
            if (!sSpellMgr->GetSpellInfo(SPELL_ANSWER_THE_QUESTION_YES_CORRECT_NO_INCORRECT_AURA))
                return false;
            return true;
        }
        void HandleScriptEffect(SpellEffIndex /*effIndex*/)
        {
            if (Unit* caster = GetCaster())
            {
                caster->RemoveAura(SPELL_ANSWER_THE_QUESTION_YES_CORRECT_NO_INCORRECT_AURA);
                caster->CastSpell(caster, SPELL_PING_ORB);
            }
        }
        void Register()
        {
            OnEffectHitTarget += SpellEffectFn(spell_answer_yes_correct_SpellScript::HandleScriptEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
        }
    };
    SpellScript* GetSpellScript() const
    {
        return new spell_answer_yes_correct_SpellScript();
    }
};

class spell_answer_yes_incorrect : public SpellScriptLoader
{
public:
    spell_answer_yes_incorrect() : SpellScriptLoader("spell_answer_yes_incorrect") { }

    class spell_answer_yes_incorrect_SpellScript : public SpellScript
    {
        PrepareSpellScript(spell_answer_yes_incorrect_SpellScript);

        bool Validate(SpellInfo const* /*spellEntry*/)
        {
            if (!sSpellMgr->GetSpellInfo(SPELL_ANSWER_THE_QUESTION_NO_CORRECT_YES_INCORRECT_AURA))
                return false;
            return true;
        }
        void HandleScriptEffect(SpellEffIndex /*effIndex*/)
        {
            if (Unit* caster = GetCaster())
            {
                caster->RemoveAura(SPELL_ANSWER_THE_QUESTION_NO_CORRECT_YES_INCORRECT_AURA);
                caster->CastSpell(caster, SPELL_PING_ORB);
            }
        }
        void HandleOnHit(SpellEffIndex effIndex)
        {
            Unit* caster = GetCaster();
            if (!caster)
                return;

            uint32 amount = CalculatePct(caster->GetCreateHealth(), GetSpellInfo()->GetEffect(effIndex).BasePoints);

            SetHitDamage(amount);
        }
        void Register()
        {
            OnEffectLaunchTarget += SpellEffectFn(spell_answer_yes_incorrect_SpellScript::HandleOnHit, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
            OnEffectHitTarget += SpellEffectFn(spell_answer_yes_incorrect_SpellScript::HandleScriptEffect, EFFECT_1, SPELL_EFFECT_SCRIPT_EFFECT);
        }
    };

    SpellScript* GetSpellScript() const
    {
        return new spell_answer_yes_incorrect_SpellScript();
    }
};

// main no spells
class spell_answer_no_master : public SpellScriptLoader
{
public:
    spell_answer_no_master() : SpellScriptLoader("spell_answer_no_master") { }

    class spell_answer_no_master_SpellScript : public SpellScript
    {
        PrepareSpellScript(spell_answer_no_master_SpellScript);

        bool Validate(SpellInfo const* /*spellEntry*/)
        {
            return true;
        }
        void HandleScriptEffect(SpellEffIndex /*effIndex*/)
        {
            if (Unit* caster = GetCaster())
            {
                if (caster->HasAura(SPELL_ANSWER_THE_QUESTION_NO_CORRECT_YES_INCORRECT))
                    caster->CastSpell(caster, SPELL_ANSWER_NO_CORRECT);
                else if (caster->HasAura(SPELL_ANSWER_THE_QUESTION_YES_CORRECT_NO_INCORRECT))
                    caster->CastSpell(caster, SPELL_ANSWER_NO_INCORRECT);
            }
        }
        void Register()
        {
            OnEffectHitTarget += SpellEffectFn(spell_answer_no_master_SpellScript::HandleScriptEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
        }

    };
    SpellScript* GetSpellScript() const
    {
        return new spell_answer_no_master_SpellScript();
    }
};

class spell_answer_no_correct : public SpellScriptLoader
{
public:
    spell_answer_no_correct() : SpellScriptLoader("spell_answer_no_correct") { }

    class spell_answer_no_correct_SpellScript : public SpellScript
    {
        PrepareSpellScript(spell_answer_no_correct_SpellScript);

        bool Validate(SpellInfo const* /*spellEntry*/)
        {
            if (!sSpellMgr->GetSpellInfo(SPELL_ANSWER_THE_QUESTION_NO_CORRECT_YES_INCORRECT_AURA))
                return false;
            return true;
        }

        void HandleScriptEffect(SpellEffIndex /*effIndex*/)
        {
            if (Unit* caster = GetCaster())
            {
                caster->RemoveAura(SPELL_ANSWER_THE_QUESTION_NO_CORRECT_YES_INCORRECT_AURA);
                caster->CastSpell(caster, SPELL_PING_ORB);
            }
        }

        void Register()
        {
            OnEffectHitTarget += SpellEffectFn(spell_answer_no_correct_SpellScript::HandleScriptEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
        }

    };
    SpellScript* GetSpellScript() const
    {
        return new spell_answer_no_correct_SpellScript();
    }
};

class spell_answer_no_incorrect : public SpellScriptLoader
{
public:
    spell_answer_no_incorrect() : SpellScriptLoader("spell_answer_no_incorrect") { }

    class spell_answer_no_incorrect_SpellScript : public SpellScript
    {
        PrepareSpellScript(spell_answer_no_incorrect_SpellScript);

        bool Validate(SpellInfo const* /*spellEntry*/)
        {
            if (!sSpellMgr->GetSpellInfo(SPELL_ANSWER_THE_QUESTION_YES_CORRECT_NO_INCORRECT_AURA))
                return false;
            return true;
        }

        void HandleOnHit(SpellEffIndex effIndex)
        {
            Unit* caster = GetCaster();
            if (!caster)
                return;

            uint32 amount = CalculatePct(caster->GetCreateHealth(), GetSpellInfo()->GetEffect(effIndex).BasePoints);

            SetHitDamage(amount);
        }

        void HandleScriptEffect(SpellEffIndex /*effIndex*/)
        {
            if (Unit* caster = GetCaster())
            {
                caster->RemoveAura(SPELL_ANSWER_THE_QUESTION_YES_CORRECT_NO_INCORRECT_AURA);
                caster->CastSpell(caster, SPELL_PING_ORB);
            }
        }
        void Register()
        {
            OnEffectLaunchTarget += SpellEffectFn(spell_answer_no_incorrect_SpellScript::HandleOnHit, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
            OnEffectHitTarget += SpellEffectFn(spell_answer_no_incorrect_SpellScript::HandleScriptEffect, EFFECT_1, SPELL_EFFECT_SCRIPT_EFFECT);
        }

    };
    SpellScript* GetSpellScript() const
    {
        return new spell_answer_no_incorrect_SpellScript();
    }
};

enum QuestWalkingTheDog
{
    QUEST_WALKING_THE_DOG = 25294,
    NPC_WALKING_THE_DOG_CREDIT = 3639673,
    SPELL_FEED_SPAWN_OF_SMOLDEROS = 74142,
};

class npc_spawn_of_smolderos_dog : public CreatureScript
{
public:
    npc_spawn_of_smolderos_dog() : CreatureScript("npc_spawn_of_smolderos_dog") { }

    struct npc_spawn_of_smolderos_dogAI : public ScriptedAI
    {
        npc_spawn_of_smolderos_dogAI(Creature* creature) : ScriptedAI(creature) {}

        void IsSummonedBy(WorldObject* summoner) override
        {
            me->SetReactState(REACT_PASSIVE);
            me->setActive(true);

            if (auto player = summoner->ToPlayer())
                _playerGUID = player->GetGUID();

            _events.ScheduleEvent(EVENT_SMOLDEROS_DOG_CHECK, Milliseconds(1000));
        }

        void SpellHit(Unit* /*who*/, SpellInfo const* spellInfo) override
        {
            if (spellInfo->Id == SPELL_FEED_SPAWN_OF_SMOLDEROS)
            {
                if (auto player = ObjectAccessor::GetPlayer(*me, _playerGUID))
                    player->KilledMonsterCredit(NPC_WALKING_THE_DOG_CREDIT);
            }
        }

        void UpdateAI(uint32 const diff) override
        {
            DoMeleeAttackIfReady();

            _events.Update(diff);

            while (uint32 eventId = _events.ExecuteEvent())
            {
                switch (eventId)
                {
                case EVENT_SMOLDEROS_DOG_CHECK:
                    if (auto player = ObjectAccessor::GetPlayer(*me, _playerGUID))
                    {
                        if (!player->IsAlive())
                            me->DespawnOrUnsummon();

                        if (player->GetQuestStatus(QUEST_WALKING_THE_DOG) == QUEST_STATUS_NONE
                            || player->GetQuestStatus(QUEST_WALKING_THE_DOG) == QUEST_STATUS_COMPLETE
                            || player->GetQuestStatus(QUEST_WALKING_THE_DOG) == QUEST_STATUS_REWARDED)
                        {
                            me->SetControlled(true, UNIT_STATE_ROOT);
                            me->DespawnOrUnsummon( Milliseconds(6000));
                        }

                        if (me->GetReactState() != REACT_PASSIVE)
                        {
                            me->SetReactState(REACT_PASSIVE);
                            me->GetMotionMaster()->MoveFollow(player, 0.7f, 0.3f * M_PI);
                        }

                        if (me->GetDistance(player) > 100.f)
                            me->DespawnOrUnsummon();
                    }
                    _events.ScheduleEvent(EVENT_SMOLDEROS_DOG_CHECK, Milliseconds(1000));
                    break;
                default:
                    break;
                }
            }
        }
    private:
        ObjectGuid _playerGUID;
        EventMap _events;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_spawn_of_smolderos_dogAI(creature);
    }
};

enum QuestGrudgeMatch
{
    QUEST_GRUDGE_MATCH = 25496,
    SPELL_LITTLE_BIG_FLAME_BREATH = 74143,
    SPELL_ATTACK_COSMETIC = 42880,

    NPC_BUTCHER = 3640412,
    NPC_GROMMKO = 3640409,
};

class npc_spawn_of_smolderos_grudge_match : public CreatureScript
{
public:
    npc_spawn_of_smolderos_grudge_match() : CreatureScript("npc_spawn_of_smolderos_grudge_match") { }

    struct npc_spawn_of_smolderos_grudge_matchAI : public ScriptedAI
    {
        npc_spawn_of_smolderos_grudge_matchAI(Creature* creature) : ScriptedAI(creature) {}

        void IsSummonedBy(WorldObject* /*summoner*/) override
        {
            if (auto butcher = me->FindNearestCreature(NPC_BUTCHER, 30.f))
            {
                _butcherGUID = butcher->GetGUID();
                butcher->SetRegeneratingHealth(false);
            }

            if (auto grommko = me->FindNearestCreature(NPC_GROMMKO, 30.f))
            {
                _grommkoGUID = grommko->GetGUID();
                grommko->RemoveNpcFlag(UNIT_NPC_FLAG_GOSSIP | UNIT_NPC_FLAG_QUESTGIVER);
            }

            me->GetMotionMaster()->MovePoint(1, 4745.7036f, -4231.2216f, 894.522f);
            me->SetReactState(REACT_PASSIVE);
        }

        void MovementInform(uint32 type, uint32 point) override
        {
            if (type != POINT_MOTION_TYPE)
                return;

            if (!_butcherKilled)
            {
                if (point == 1)
                {
                    _fight = true;
                    _events.ScheduleEvent(EVENT_GRUDGE_MATCH_BREATH, Milliseconds(1000));
                    _events.ScheduleEvent(EVENT_GRUDGE_MATCH_COSMETIC, Milliseconds(1000));
                }
            }
            else
            {
                if (point == 2)
                {
                    if (auto grommko = ObjectAccessor::GetCreature(*me, _grommkoGUID))
                    {
                        me->SetFacingToObject(grommko);
                        me->DespawnOrUnsummon( Milliseconds(3000));
                    }
                }
            }
        }

        // Resolve the Butcher from the guid captured in IsSummonedBy instead of
        // sweeping the grid. FindNearestCreature() walks map cells; doing that
        // every single tick of an entire fight (and again in both timed events)
        // was pure waste when the guid was already sitting in a member.
        Creature* GetLivingButcher()
        {
            Creature* butcher = ObjectAccessor::GetCreature(*me, _butcherGUID);
            return (butcher && butcher->IsAlive()) ? butcher : nullptr;
        }

        void UpdateAI(uint32 const diff) override
        {
            DoMeleeAttackIfReady();

            if (_fight && !GetLivingButcher())
            {
                _butcherKilled = true;
                _fight = false;
                me->GetMotionMaster()->MovePoint(2, 4753.262f, -4237.679f, 894.65f);

                if (auto grommko = ObjectAccessor::GetCreature(*me, _grommkoGUID))
                {
                    grommko->AI()->Talk(0);
                    grommko->SetFaction(14);

                    if (auto player = grommko->SelectNearestPlayer(40.f))
                        grommko->AI()->AttackStart(player);
                }
            }

            _events.Update(diff);

            while (uint32 eventId = _events.ExecuteEvent())
            {
                switch (eventId)
                {
                // Both loops reschedule UNCONDITIONALLY while the fight is on.
                // The reschedule used to sit inside the "did we find the Butcher"
                // check, so a single transient miss killed the loop permanently
                // and the fight went silent for the rest of its duration.
                case EVENT_GRUDGE_MATCH_BREATH:
                    if (_fight)
                    {
                        if (Creature* butcher = GetLivingButcher())
                            me->CastSpell(butcher, SPELL_LITTLE_BIG_FLAME_BREATH);

                        _events.ScheduleEvent(EVENT_GRUDGE_MATCH_BREATH, Milliseconds(6500));
                    }
                    break;
                case EVENT_GRUDGE_MATCH_COSMETIC:
                    if (_fight)
                    {
                        if (Creature* butcher = GetLivingButcher())
                            butcher->CastSpell(me, SPELL_ATTACK_COSMETIC);

                        _events.ScheduleEvent(EVENT_GRUDGE_MATCH_COSMETIC, Milliseconds(2000));
                    }
                    break;
                default:
                    break;
                }
            }
        }
    private:
        bool _fight = false;
        bool _butcherKilled = false;
        ObjectGuid _butcherGUID;
        ObjectGuid _grommkoGUID;
        EventMap _events;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_spawn_of_smolderos_grudge_matchAI(creature);
    }
};

enum QuestSlashAndBurn
{
    QUEST_SLASH_AND_BURN = 25608,
    SPELL_PARACHUTE = 44795,
};

class npc_emerald_drake_slash_burn : public CreatureScript
{
public:
    npc_emerald_drake_slash_burn() : CreatureScript("npc_emerald_drake_slash_burn") { }

    struct npc_emerald_drake_slash_burnAI : public VehicleAI
    {
        npc_emerald_drake_slash_burnAI(Creature* creature) : VehicleAI(creature) {}

        void IsSummonedBy(WorldObject* summoner) override
        {
            me->SetReactState(REACT_PASSIVE);
            me->SetPhaseMask(32768, true);

            if (auto player = summoner->ToPlayer())
                _playerGUID = player->GetGUID();

            _events.ScheduleEvent(EVENT_EMERALD_DRAKE_2, Milliseconds(1000));
        }

        void SpellHit(Unit* /*who*/, SpellInfo const* spellInfo) override
        {
            if (spellInfo->Id == SPELL_DUMMY_PING)
            {
                if (auto player = ObjectAccessor::GetPlayer(*me, _playerGUID))
                    player->KilledMonsterCredit(3640573); // Twilight Stormwaker dc-clone (raw Cata 40573 was never offset)
            }
        }

        void UpdateAI(uint32 const diff) override
        {
            _events.Update(diff);

            while (uint32 eventId = _events.ExecuteEvent())
            {
                switch (eventId)
                {
                case EVENT_EMERALD_DRAKE_2:
                    if (_isInCorrectArea)
                    {
                        if (me->GetAreaId() != 4998
                            && me->GetAreaId() != 4991
                            && me->GetAreaId() != 4995
                            && me->GetAreaId() != 4984
                            && me->GetAreaId() != 4994
                            && me->GetAreaId() != DC_HYJAL_AREAID)
                        {
                            _isInCorrectArea = false;
                            AiTalk(me->AI(), 0, _playerGUID);
                            _events.ScheduleEvent(EVENT_EMERALD_DRAKE_1, Milliseconds(10000));
                        }
                    }
                    else
                    {
                        if (me->GetAreaId() == 4998
                            || me->GetAreaId() == 4984
                            || me->GetAreaId() == 4991
                            || me->GetAreaId() == 4995
                            || me->GetAreaId() == 4994
                            || me->GetAreaId() == DC_HYJAL_AREAID)
                        {
                            _events.CancelEvent(EVENT_EMERALD_DRAKE_1);
                            _isInCorrectArea = true;
                        }
                    }

                    if (auto player = ObjectAccessor::GetPlayer(*me, _playerGUID))
                    {
                        if (player->GetQuestStatus(QUEST_SLASH_AND_BURN) == QUEST_STATUS_NONE ||
                            player->GetQuestStatus(QUEST_SLASH_AND_BURN) == QUEST_STATUS_REWARDED)
                        {
                            me->CastSpell(me, SPELL_EJECT_ALL_PASSENGERS);
                            me->DespawnOrUnsummon();
                        }
                    }
                    _events.ScheduleEvent(EVENT_EMERALD_DRAKE_2, Milliseconds(1000));
                    break;
                case EVENT_EMERALD_DRAKE_1:
                    me->CastSpell(me, SPELL_EJECT_ALL_PASSENGERS);
                    me->DespawnOrUnsummon( Milliseconds(100));
                    break;
                default:
                    break;
                }
            }
        }
    private:
        bool _isInCorrectArea = false;
        ObjectGuid _playerGUID;

        EventMap _events;
    };
    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_emerald_drake_slash_burnAI(creature);
    }
};

enum GraduationSpeech
{
    QUEST_GRADUATION_SPEECH = 25315,

    NPC_GRADUATION_CREDIT = 3640618,
    NPC_TWILIGHT_INITIATE = 3640185,
    NPC_GRADUATION_CONTROLLER = 3675196,

    GO_PODIUM = 3802996,

    SPELL_TWILIGHT_SPEECH = 74948,
    SPELL_TWILIGHT_SPEECH_AURA = 94441,
};

class npc_graduation_speech_controller : public CreatureScript
{
public:
    npc_graduation_speech_controller() : CreatureScript("npc_graduation_speech_controller") { }

    struct npc_graduation_speech_controllerAI : public ScriptedAI
    {
        npc_graduation_speech_controllerAI(Creature* creature) : ScriptedAI(creature) {}

        void Reset() override
        {
            me->setActive(true);
            _eventStarted = false;
            _waitinForAnswer = false;
            _playerGUID = ObjectGuid::Empty;
            _satisfyAnswer = 0;

            if (auto podium = me->FindNearestGameObject(GO_PODIUM, 5.f))
                podium->ResetDoorOrButton();
        }

        void DrawNpcAndTalk()
        {
            // 1 - inspire / 2 - incite / 3 - pander
            _satisfyAnswer = urand(1, 3);
            _waitinForAnswer = true;
            _events.ScheduleEvent(EVENT_GRADUATION_1, Milliseconds(15000));
            auto initiates = SelectNearbyUnits(me, NPC_TWILIGHT_INITIATE, 25.f);

            if (!initiates.empty())
            {
                auto initiate = initiates.begin();
                advance(initiate, urand(0, initiates.size() - 1));
                auto result = *initiate;

                if (auto target = result->ToCreature())
                {
                    switch (_satisfyAnswer)
                    {
                    case 1: // inspire
                        AiTalk(target->AI(), 3, _playerGUID);
                        break;
                    case 2: // incite
                        AiTalk(target->AI(), 4, _playerGUID);
                        break;
                    case 3: // pander
                        AiTalk(target->AI(), 5, _playerGUID);
                        break;
                    default:
                        break;
                    }
                }
            }
            else
            {
                Reset();

                if (auto player = ObjectAccessor::GetPlayer(*me, _playerGUID))
                {
                    player->RemoveAura(SPELL_TWILIGHT_SPEECH_AURA);
                    player->RemoveAura(SPELL_TWILIGHT_SPEECH);
                }
            }
        }

        void DoAction(int32 const actionId) override
        {
            if (actionId == ACTION_GRADUATION_1)  // inspiration
            {
                _events.CancelEvent(EVENT_GRADUATION_1);
                _waitinForAnswer = false;

                if (_satisfyAnswer != 1)
                {
                    auto initiates = SelectNearbyUnits(me, NPC_TWILIGHT_INITIATE, 25.f);

                    if (!initiates.empty())
                    {
                        auto initiate = initiates.begin();
                        advance(initiate, urand(0, initiates.size() - 1));
                        auto result = *initiate;

                        if (auto target = result->ToCreature())
                        {
                            TalkWithDelay(target->AI(), 1500, 7, _playerGUID);
                            _events.ScheduleEvent(EVENT_GRADUATION_2, Milliseconds(5000));
                        }
                    }
                }
                else
                {
                    auto initiates = SelectNearbyUnits(me, NPC_TWILIGHT_INITIATE, 25.f);

                    if (!initiates.empty())
                    {
                        auto initiate = initiates.begin();
                        advance(initiate, urand(0, initiates.size() - 1));
                        auto result = *initiate;

                        if (auto target = result->ToCreature())
                        {
                            if (auto player = ObjectAccessor::GetPlayer(*me, _playerGUID))
                                player->KilledMonsterCredit(NPC_GRADUATION_CREDIT);

                            TalkWithDelay(target->AI(), 1500, 6, _playerGUID);
                            _events.ScheduleEvent(EVENT_GRADUATION_2, Milliseconds(5000));
                        }
                    }
                }
            }

            if (actionId == ACTION_GRADUATION_2)  // incite
            {
                _events.CancelEvent(EVENT_GRADUATION_1);
                _waitinForAnswer = false;

                if (_satisfyAnswer != 2)
                {
                    auto initiates = SelectNearbyUnits(me, NPC_TWILIGHT_INITIATE, 25.f);

                    if (!initiates.empty())
                    {
                        auto initiate = initiates.begin();
                        advance(initiate, urand(0, initiates.size() - 1));
                        auto result = *initiate;

                        if (auto target = result->ToCreature())
                        {
                            TalkWithDelay(target->AI(), 1500, 7, _playerGUID);
                            _events.ScheduleEvent(EVENT_GRADUATION_2, Milliseconds(5000));
                        }
                    }
                }
                else
                {
                    auto initiates = SelectNearbyUnits(me, NPC_TWILIGHT_INITIATE, 25.f);

                    if (!initiates.empty())
                    {
                        auto initiate = initiates.begin();
                        advance(initiate, urand(0, initiates.size() - 1));
                        auto result = *initiate;

                        if (auto target = result->ToCreature())
                        {
                            if (auto player = ObjectAccessor::GetPlayer(*me, _playerGUID))
                                player->KilledMonsterCredit(NPC_GRADUATION_CREDIT);

                            TalkWithDelay(target->AI(), 1500, 6, _playerGUID);
                            _events.ScheduleEvent(EVENT_GRADUATION_2, Milliseconds(5000));
                        }
                    }
                }
            }

            if (actionId == ACTION_GRADUATION_3)  // pander
            {
                _events.CancelEvent(EVENT_GRADUATION_1);
                _waitinForAnswer = false;

                if (_satisfyAnswer != 3)
                {
                    auto initiates = SelectNearbyUnits(me, NPC_TWILIGHT_INITIATE, 25.f);

                    if (!initiates.empty())
                    {
                        auto initiate = initiates.begin();
                        advance(initiate, urand(0, initiates.size() - 1));
                        auto result = *initiate;

                        if (auto target = result->ToCreature())
                        {
                            TalkWithDelay(target->AI(), 1500, 7, _playerGUID);
                            _events.ScheduleEvent(EVENT_GRADUATION_2, Milliseconds(5000));
                        }
                    }
                }
                else
                {
                    auto initiates = SelectNearbyUnits(me, NPC_TWILIGHT_INITIATE, 25.f);

                    if (!initiates.empty())
                    {
                        auto initiate = initiates.begin();
                        advance(initiate, urand(0, initiates.size() - 1));
                        auto result = *initiate;

                        if (auto target = result->ToCreature())
                        {
                            if (auto player = ObjectAccessor::GetPlayer(*me, _playerGUID))
                                player->KilledMonsterCredit(NPC_GRADUATION_CREDIT);

                            TalkWithDelay(target->AI(), 1500, 6, _playerGUID);
                            _events.ScheduleEvent(EVENT_GRADUATION_2, Milliseconds(5000));
                        }
                    }
                }
            }

            if (actionId == ACTION_GRADUATION_4)  // step down
            {
                _events.CancelEvent(EVENT_GRADUATION_1);
                _events.CancelEvent(EVENT_GRADUATION_2);
                Reset();
            }
        }

        void SpellHit(Unit* who, SpellInfo const* spellInfo) override
        {
            if (!_eventStarted)
            {
                if (spellInfo->Id == SPELL_DUMMY_PING)
                {
                    if (auto player = who->ToPlayer())
                    {
                        _eventStarted = true;
                        _playerGUID = player->GetGUID();
                        _events.ScheduleEvent(EVENT_GRADUATION_2, Milliseconds(2500), 1);
                    }
                }
            }
        }

        void UpdateAI(uint32 const diff) override
        {
            _events.Update(diff);

            while (uint32 eventId = _events.ExecuteEvent())
            {
                switch (eventId)
                {
                case EVENT_GRADUATION_1:
                    if (auto player = ObjectAccessor::GetPlayer(*me, _playerGUID))
                    {
                        player->RemoveAura(SPELL_TWILIGHT_SPEECH_AURA);
                        player->RemoveAura(SPELL_TWILIGHT_SPEECH);
                        AiTalk(me->AI(), 0, _playerGUID);
                        Reset();
                    }
                    break;
                case EVENT_GRADUATION_2:
                    if (auto player = ObjectAccessor::GetPlayer(*me, _playerGUID))
                    {
                        if (player->GetQuestStatus(QUEST_GRADUATION_SPEECH) == QUEST_STATUS_COMPLETE)
                        {
                            player->RemoveAura(SPELL_TWILIGHT_SPEECH_AURA);
                            player->RemoveAura(SPELL_TWILIGHT_SPEECH);
                            Reset();
                        }
                        else
                            DrawNpcAndTalk();
                    }
                    break;
                default:
                    break;
                }
            }
        }
    private:
        bool _eventStarted = false;
        bool _waitinForAnswer = false;
        uint8 _satisfyAnswer = 0; // 1 - inspire / 2 - incite / 3 - pander
        ObjectGuid _playerGUID;
        uint16 _noPlayerTimer = 1000;
        EventMap _events;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_graduation_speech_controllerAI(creature);
    }
};

class spell_inspiration_graduation : public SpellScriptLoader
{
public:
    spell_inspiration_graduation() : SpellScriptLoader("spell_inspiration_graduation") { }

    class spell_inspiration_graduation_SpellScript : public SpellScript
    {
        PrepareSpellScript(spell_inspiration_graduation_SpellScript);

        bool Validate(SpellInfo const* /*spellEntry*/)
        {
            return true;
        }
        void HandleScriptEffect(SpellEffIndex /*effIndex*/)
        {
            if (auto caster = GetCaster())
                if (auto player = caster->ToPlayer())
                {
                    if (auto initiate = caster->FindNearestCreature(NPC_TWILIGHT_INITIATE, 6.f))
                        if (auto controller = caster->FindNearestCreature(NPC_GRADUATION_CONTROLLER, 6.f))
                        {
                            sCreatureTextMgr->SendChat(initiate, 0, 0, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_NORMAL, 0, TEAM_NEUTRAL, false, player);
                            controller->AI()->DoAction(ACTION_GRADUATION_1);
                        }
                }
        }
        void Register()
        {
            // Cata 4.3.4 EFFECT_0 of this spell is DUMMY, not SCRIPT_EFFECT -- binding
            // SCRIPT_EFFECT made the handler silently never run ("did not match dbc
            // effect data" at boot).
            OnEffectHitTarget += SpellEffectFn(spell_inspiration_graduation_SpellScript::HandleScriptEffect, EFFECT_0, SPELL_EFFECT_DUMMY);
        }
    };
    SpellScript* GetSpellScript() const
    {
        return new spell_inspiration_graduation_SpellScript();
    }
};

class spell_divisiveness_graduation : public SpellScriptLoader
{
public:
    spell_divisiveness_graduation() : SpellScriptLoader("spell_divisiveness_graduation") { }

    class spell_divisiveness_graduation_SpellScript : public SpellScript
    {
        PrepareSpellScript(spell_divisiveness_graduation_SpellScript);

        bool Validate(SpellInfo const* /*spellEntry*/)
        {
            return true;
        }
        void HandleScriptEffect(SpellEffIndex /*effIndex*/)
        {
            if (auto caster = GetCaster())
                if (auto player = caster->ToPlayer())
                {
                    if (auto initiate = caster->FindNearestCreature(NPC_TWILIGHT_INITIATE, 6.f))
                        if (auto controller = caster->FindNearestCreature(NPC_GRADUATION_CONTROLLER, 6.f))
                        {
                            sCreatureTextMgr->SendChat(initiate, 1, 0, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_NORMAL, 0, TEAM_NEUTRAL, false, player);
                            controller->AI()->DoAction(ACTION_GRADUATION_2);
                        }
                }
        }
        void Register()
        {
            // Cata 4.3.4 EFFECT_0 of this spell is DUMMY, not SCRIPT_EFFECT -- binding
            // SCRIPT_EFFECT made the handler silently never run ("did not match dbc
            // effect data" at boot).
            OnEffectHitTarget += SpellEffectFn(spell_divisiveness_graduation_SpellScript::HandleScriptEffect, EFFECT_0, SPELL_EFFECT_DUMMY);
        }
    };
    SpellScript* GetSpellScript() const
    {
        return new spell_divisiveness_graduation_SpellScript();
    }
};

class spell_crazy_graduation : public SpellScriptLoader
{
public:
    spell_crazy_graduation() : SpellScriptLoader("spell_crazy_graduation") { }

    class spell_crazy_graduation_SpellScript : public SpellScript
    {
        PrepareSpellScript(spell_crazy_graduation_SpellScript);

        bool Validate(SpellInfo const* /*spellEntry*/)
        {
            return true;
        }
        void HandleScriptEffect(SpellEffIndex /*effIndex*/)
        {
            if (auto caster = GetCaster())
                if (auto player = caster->ToPlayer())
                {
                    if (auto initiate = caster->FindNearestCreature(NPC_TWILIGHT_INITIATE, 6.f))
                        if (auto controller = caster->FindNearestCreature(NPC_GRADUATION_CONTROLLER, 6.f))
                        {
                            sCreatureTextMgr->SendChat(initiate, 2, 0, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_NORMAL, 0, TEAM_NEUTRAL, false, player);
                            controller->AI()->DoAction(ACTION_GRADUATION_3);
                        }
                }
        }
        void Register()
        {
            // Cata 4.3.4 EFFECT_0 of this spell is DUMMY, not SCRIPT_EFFECT -- binding
            // SCRIPT_EFFECT made the handler silently never run ("did not match dbc
            // effect data" at boot).
            OnEffectHitTarget += SpellEffectFn(spell_crazy_graduation_SpellScript::HandleScriptEffect, EFFECT_0, SPELL_EFFECT_DUMMY);
        }
    };
    SpellScript* GetSpellScript() const
    {
        return new spell_crazy_graduation_SpellScript();
    }
};

class spell_step_down_graduation : public SpellScriptLoader
{
public:
    spell_step_down_graduation() : SpellScriptLoader("spell_step_down_graduation") { }

    class spell_step_down_graduation_SpellScript : public SpellScript
    {
        PrepareSpellScript(spell_step_down_graduation_SpellScript);

        void RemoveAura()
        {
            if (auto caster = GetCaster())
                if (caster->ToPlayer())
                {
                    if (auto controller = caster->FindNearestCreature(NPC_GRADUATION_CONTROLLER, 6.f))
                    {
                        controller->AI()->DoAction(ACTION_GRADUATION_4);
                    }
                }
        }

        void Register()
        {
            AfterHit += SpellHitFn(spell_step_down_graduation_SpellScript::RemoveAura);
        }
    };
    SpellScript* GetSpellScript() const
    {
        return new spell_step_down_graduation_SpellScript();
    }
};

enum QuestCalltheFlock
{
    QUEST_CALL_THE_FLOCK = 29147,

    SPELL_SOAR = 98027,
    SPELL_LUDICROUS_SPEED_ACHIEVEMENT = 115006,
};

class npc_wings_of_aviana_daily : public CreatureScript
{
public:
    npc_wings_of_aviana_daily() : CreatureScript("npc_wings_of_aviana_daily") { }

    struct npc_wings_of_aviana_dailyAI : public VehicleAI
    {
        npc_wings_of_aviana_dailyAI(Creature* creature) : VehicleAI(creature) {}

        void IsSummonedBy(WorldObject* summoner) override
        {
            me->SetReactState(REACT_PASSIVE);
            me->SetPhaseMask(32, true);

            if (auto player = summoner->ToPlayer())
                _playerGUID = player->GetGUID();

            _events.ScheduleEvent(EVENT_WINGS_OF_AVIANA_CHECK, Milliseconds(1000));
        }

        void SpellHit(Unit* /*who*/, SpellInfo const* spellInfo) override
        {
            if (spellInfo->Id == SPELL_SOAR)
            {
                if (!_gotAchievement)
                {
                    if (me->GetAuraCount(SPELL_SOAR) >= 65)
                    {
                        if (auto player = ObjectAccessor::GetPlayer(*me, _playerGUID))
                        {
                            player->CastSpell(player, SPELL_LUDICROUS_SPEED_ACHIEVEMENT);
                            _gotAchievement = true;
                        }
                    }
                }
            }
        }

        void UpdateAI(uint32 const diff) override
        {
            _events.Update(diff);

            while (uint32 eventId = _events.ExecuteEvent())
            {
                switch (eventId)
                {
                case EVENT_WINGS_OF_AVIANA_CHECK:
                    if (_isInCorrectArea)
                    {
                        if (me->GetAreaId() != 5018
                            && me->GetAreaId() != 5013
                            && me->GetAreaId() != 4989
                            && me->GetAreaId() != 5015
                            && me->GetAreaId() != 5781
                            && me->GetAreaId() != 5022
                            && me->GetAreaId() != 5019
                            && me->GetAreaId() != 5087
                            && me->GetAreaId() != 4861
                            && me->GetAreaId() != 5016
                            && me->GetAreaId() != DC_HYJAL_AREAID
                            && me->GetAreaId() != DC_MOLTEN_FRONT_AREAID)
                        {
                            _isInCorrectArea = false;
                            AiTalk(me->AI(), 0, _playerGUID);
                            _events.ScheduleEvent(EVENT_WINGS_OF_AVIANA_1, Milliseconds(10000));
                        }
                    }
                    else
                    {
                        if (me->GetAreaId() == 5018
                            || me->GetAreaId() == 5013
                            || me->GetAreaId() == 4989
                            || me->GetAreaId() == 5015
                            || me->GetAreaId() == 5781
                            || me->GetAreaId() == 5022
                            || me->GetAreaId() == 5019
                            || me->GetAreaId() == 5087
                            || me->GetAreaId() == 4861
                            || me->GetAreaId() == 5016
                            || me->GetAreaId() == DC_HYJAL_AREAID
                            || me->GetAreaId() == DC_MOLTEN_FRONT_AREAID)
                        {
                            _events.CancelEvent(EVENT_WINGS_OF_AVIANA_1);
                            _isInCorrectArea = true;
                        }
                    }

                    if (auto player = ObjectAccessor::GetPlayer(*me, _playerGUID))
                    {
                        if (player->GetQuestStatus(QUEST_CALL_THE_FLOCK) == QUEST_STATUS_NONE ||
                            player->GetQuestStatus(QUEST_CALL_THE_FLOCK) == QUEST_STATUS_REWARDED)
                        {
                            me->CastSpell(me, SPELL_EJECT_ALL_PASSENGERS);
                            me->DespawnOrUnsummon();
                        }
                    }
                    _events.ScheduleEvent(EVENT_WINGS_OF_AVIANA_CHECK, Milliseconds(1000));
                    break;
                case EVENT_WINGS_OF_AVIANA_1:
                    me->CastSpell(me, SPELL_EJECT_ALL_PASSENGERS);
                    me->DespawnOrUnsummon( Milliseconds(100));
                    break;
                default:
                    break;
                }
            }
        }
    private:
        bool _gotAchievement = false;
        bool _isInCorrectArea = false;
        ObjectGuid _playerGUID;

        EventMap _events;
    };
    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_wings_of_aviana_dailyAI(creature);
    }
};

enum QuestPuntingSeason
{
    QUEST_PUNTING_SEASON = 29101,
    NPC_PUTING_SEASON_CREDIT = 3652177,
    NPC_FLAME_ELEMENTAL = 3652219,
    SPELL_KNOCKBACK_ELEMENTAL = 74902,
    SPELL_VISUAL_HOLD_CHILD = 96303,
    SPELL_AND_THE_MEEK_SHALL_INHERIT_KALIMDOR_CHILD_UPDATE = 98102,
};

class npc_turtle_punter : public CreatureScript
{
public:
    npc_turtle_punter() : CreatureScript("npc_turtle_punter") { }

    struct npc_turtle_punterAI : public VehicleAI
    {
        npc_turtle_punterAI(Creature* creature) : VehicleAI(creature) {}

        void IsSummonedBy(WorldObject* summoner) override
        {
            me->setActive(true);
            me->SetReactState(REACT_PASSIVE);

            if (Player* player = summoner->ToPlayer())
                _playerGUID = player->GetGUID();
        }

        // (The empty `if (apply && passenger->IsPlayer()) {}` branch that used to
        // lead this function did nothing and is gone.)
        void PassengerBoarded(Unit* passenger, int8 /* seatId */, bool apply) override
        {
            if (!apply && passenger->IsPlayer())
            {
                passenger->RemoveAura(SPELL_VISUAL_HOLD_CHILD);
                me->RemoveNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
                _dismounted = true;
                me->DespawnOrUnsummon(Milliseconds(8000));
            }
        }

        void UpdateAI(uint32 const diff) override
        {
            // Once PassengerBoarded has scheduled the 8s courtesy despawn, stop
            // re-testing: the distance check below would otherwise immediately
            // re-despawn the same creature at 100ms and cut that window short.
            if (_dismounted)
                return;

            // Throttled to twice a second. This previously ran two GetQuestStatus
            // lookups and a GetDistance on every tick for as long as the vehicle
            // existed; neither condition can change faster than that.
            if (_checkTimer > diff)
            {
                _checkTimer -= diff;
                return;
            }

            _checkTimer = 500;

            // Each branch below ends the vehicle, so both return rather than
            // falling through into one another.
            if (auto player = ObjectAccessor::GetPlayer(*me, _playerGUID))
            {
                QuestStatus const status = player->GetQuestStatus(QUEST_PUNTING_SEASON);
                if (status == QUEST_STATUS_NONE || status == QUEST_STATUS_REWARDED)
                {
                    player->ExitVehicle();
                    me->RemoveNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
                    me->DespawnOrUnsummon(Milliseconds(100));
                    return;
                }

                if (me->GetDistance(player) >= 10.f)
                {
                    me->RemoveNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
                    me->DespawnOrUnsummon(Milliseconds(100));
                    return;
                }
            }
        }
    private:
        // The commented-out EventMap pump and its EVENT_STUNT_HORSE_1 case were
        // removed along with the now-unused `_events` member -- this AI schedules
        // no events, so the pump could never have run anything.
        bool _dismounted = false;
        uint32 _checkTimer = 500;
        ObjectGuid _playerGUID;
    };
    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_turtle_punterAI(creature);
    }
};

class npc_punt_child_of_tortolla : public CreatureScript
{
public:
    npc_punt_child_of_tortolla() : CreatureScript("npc_punt_child_of_tortolla") { }

    struct npc_punt_child_of_tortollaAI : public ScriptedAI
    {
        npc_punt_child_of_tortollaAI(Creature* creature) : ScriptedAI(creature) {}

        void IsSummonedBy(WorldObject* summonerObj) override
        {
            Unit* summoner = summonerObj ? summonerObj->ToUnit() : nullptr;
            if (summoner && me->GetOwnerGUID() != summoner->GetOwnerGUID())
            {
                if (auto myowner = summoner->GetOwner())
                    if (auto newowner = myowner->ToPlayer())
                    {
                        me->SetOwnerGUID(newowner->GetGUID());
                        _playerGUID = me->GetOwnerGUID();
                    }
            }

            me->setActive(true);
            me->SetReactState(REACT_PASSIVE);
            me->SetPhaseMask(32, true);

            _events.ScheduleEvent(EVENT_PUNT_CHILD_CHECK, Milliseconds(100));
        }

        void UpdateAI(uint32 const diff) override
        {
            _events.Update(diff);

            while (uint32 eventId = _events.ExecuteEvent())
            {
                switch (eventId)
                {
                case EVENT_PUNT_CHILD_CHECK:
                    // The 4.3.4 original polled at 100 ms and then every 20 s, but the
                    // "else" branch already scheduled a 6 s despawn -- so the turtle was
                    // always gone before the second poll, and the only sample ever taken
                    // was the one 100 ms after the punt, while it is still in the air.
                    // Result: quest 29101 needs 5 water landings and could never score
                    // one. (The flaw is upstream, not a port regression.)
                    // Poll every 500 ms instead and only commit to an outcome -- and to
                    // the despawn -- once the turtle has actually come down.
                    if (me->IsInWater())
                    {
                        if (auto player = ObjectAccessor::GetPlayer(*me, _playerGUID))
                            player->KilledMonsterCredit(NPC_PUTING_SEASON_CREDIT);

                        me->DespawnOrUnsummon( Milliseconds(6000));
                        break;
                    }

                    if (me->FindNearestCreature(NPC_FLAME_ELEMENTAL, 3.f))
                    {
                        me->CastSpell(me, SPELL_KNOCKBACK_ELEMENTAL);

                        if (auto player = ObjectAccessor::GetPlayer(*me, _playerGUID))
                            player->CastSpell(player, SPELL_AND_THE_MEEK_SHALL_INHERIT_KALIMDOR_CHILD_UPDATE);

                        me->DespawnOrUnsummon( Milliseconds(6000));
                        break;
                    }

                    // Still airborne (or landed on dry ground): keep watching, but give
                    // up after 30 s so a punt that goes nowhere still cleans itself up.
                    if (++_puntChecks >= 60)
                    {
                        me->DespawnOrUnsummon( Milliseconds(6000));
                        break;
                    }

                    _events.ScheduleEvent(EVENT_PUNT_CHILD_CHECK, Milliseconds(500));
                    break;
                default:
                    break;
                }
            }
        }
    private:
        ObjectGuid _playerGUID;
        uint32 _puntChecks = 0;
        EventMap _events;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_punt_child_of_tortollaAI(creature);
    }
};

class spell_tortolla_save_turtle : public SpellScriptLoader
{
public:
    spell_tortolla_save_turtle() : SpellScriptLoader("spell_tortolla_save_turtle") { }

    class spell_tortolla_save_turtle_SpellScript : public SpellScript
    {
        PrepareSpellScript(spell_tortolla_save_turtle_SpellScript);

        void HandleOnCast()
        {
            if (auto caster = GetCaster())
                if (auto owner = caster->GetOwner())
                    if (auto player = owner->ToPlayer())
                        if (caster->IsVehicle())
                            player->ExitVehicle();
        }

        void Register()
        {
            OnCast += SpellCastFn(spell_tortolla_save_turtle_SpellScript::HandleOnCast);
        }
    };
    SpellScript* GetSpellScript() const
    {
        return new spell_tortolla_save_turtle_SpellScript();
    }
};

class spell_drop_turtle : public SpellScriptLoader
{
public:
    spell_drop_turtle() : SpellScriptLoader("spell_drop_turtle") { }

    class spell_drop_turtle_SpellScript : public SpellScript
    {
        PrepareSpellScript(spell_drop_turtle_SpellScript);

        bool Validate(SpellInfo const* /*spellEntry*/)
        {
            return true;
        }
        void HandleScriptEffect(SpellEffIndex /*effIndex*/)
        {
            if (auto caster = GetCaster())
                if (auto owner = caster->GetOwner())
                    if (auto player = owner->ToPlayer())
                        if (caster->IsVehicle())
                        {
                            player->ExitVehicle();

                            if (auto veh = caster->ToCreature())
                                veh->SummonCreature(NPC_PUTING_SEASON_CREDIT, veh->GetPositionX(), veh->GetPositionY(), veh->GetPositionZ(), veh->GetOrientation(), TEMPSUMMON_TIMED_DESPAWN, 600000);
                        }

        }
        void Register()
        {
            OnEffectHitTarget += SpellEffectFn(spell_drop_turtle_SpellScript::HandleScriptEffect, EFFECT_1, SPELL_EFFECT_SCRIPT_EFFECT);
        }
    };
    SpellScript* GetSpellScript() const
    {
        return new spell_drop_turtle_SpellScript();
    }
};

enum QuestLycanthoth
{
    QUEST_LYCANTHOTH_H = 25272,
    QUEST_LYCANTHOTH_A = 25273,
    SPELL_SUMMON_SPIRIT_OF_GOLDRINN = 74078, // 39627
    SPELL_SUMMON_SPIRIT_OF_LOGOSH = 74077, // 39622
    // SPELL_TELEPORT_1 = 151415 removed: it was referenced exactly once -- here,
    // in this enum -- and never cast. It is also the ONLY id in either Hyjal
    // file with no `spell_dbc` row, i.e. a custom id (>150000) that was reserved
    // and then never authored. Nothing to fix server-side; the constant was the
    // only trace of it, so it goes rather than sitting here looking like a
    // missing spell.

    NPC_BUNNY_TRIGGER = 3675197,
};

uint32 const LogoshPathSize = 5;
const G3D::Vector3 LogoshPath[LogoshPathSize] =
{
    {  5149.99f, -2297.27f, 1278.9f },
    {  5157.30f, -2289.78f, 1279.9f },
    {  5166.50f, -2282.31f, 1279.9f },
    {  5176.72f, -2274.10f, 1276.9f },
    {  5187.57f, -2265.60f, 1273.67f}, // 4
};

uint32 const LogoshPathSize2 = 6;
const G3D::Vector3 LogoshPath2[LogoshPathSize2] =
{
    {  5187.57f, -2265.60f, 1273.67f },
    {  5196.64f, -2259.28f, 1271.77f },
    {  5210.09f, -2252.79f, 1269.05f },
    {  5223.82f, -2241.72f, 1266.35f },
    {  5234.68f, -2227.53f, 1264.19f },
    {  5246.96f, -2222.75f, 1263.87f }, // 5
};

class npc_spirit_of_logosh_goldrinn_vehicle : public CreatureScript
{
public:
    npc_spirit_of_logosh_goldrinn_vehicle() : CreatureScript("npc_spirit_of_logosh_goldrinn_vehicle") { }

    struct npc_spirit_of_logosh_goldrinn_vehicleAI : public VehicleAI
    {
        npc_spirit_of_logosh_goldrinn_vehicleAI(Creature* creature) : VehicleAI(creature) {}

        void IsSummonedBy(WorldObject* summoner) override
        {
            me->SetReactState(REACT_PASSIVE);
            me->SetControlled(true, UNIT_STATE_ROOT);
            me->RemoveNpcFlag(UNIT_NPC_FLAG_GOSSIP | UNIT_NPC_FLAG_QUESTGIVER);

            if (auto player = summoner->ToPlayer())
            {
                _playerGUID = player->GetGUID();
                player->CastSpell(me, SPELL_RIDE_VEHICLE);
            }
        }

        void PassengerBoarded(Unit* passenger, int8 /* seatId */, bool apply) override
        {
            if (apply && passenger->IsPlayer())
            {
                _events.ScheduleEvent(EVENT_LOGOSH_1, Milliseconds(2000));
            }

            if (!apply && passenger->IsPlayer())
            {
                me->DespawnOrUnsummon( Milliseconds(2500));
            }
        }

        void MovementInform(uint32 type, uint32 point) override
        {
            if (type != ESCORT_MOTION_TYPE)
                return;

            if (_pathmode == 1)
            {
                if (point == 2)
                {
                    if (auto player = ObjectAccessor::GetPlayer(*me, _playerGUID))
                        player->CastSpell(player, SPELL_FADE_TO_BLACK);
                }

                if (point == 4)
                {
                    if (auto player = ObjectAccessor::GetPlayer(*me, _playerGUID))
                    {
                        player->ExitVehicle();
                        player->GetMotionMaster()->MoveJump(5178.640f, -2269.761f, 1275.2f, 30.f, 30.f);
                    }

                    _events.ScheduleEvent(EVENT_LOGOSH_3, Milliseconds(1000));
                }
            }
            // cant script cuz because camera view is falling while using changeseat
            //if (_pathmode == 2)
            //{
            //    if (point == 5)
            //    {
            //        if (auto player = ObjectAccessor::GetPlayer(*me, _playerGUID))
            //        {
            //            player->ExitVehicle();
            //            me->RemoveNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
            //            me->DespawnOrUnsummon( Milliseconds(1000));
            //        }
            //    }
            //}
        }

        void UpdateAI(uint32 const diff) override
        {
            _events.Update(diff);

            while (uint32 eventId = _events.ExecuteEvent())
            {
                switch (eventId)
                {
                case EVENT_LOGOSH_1:
                    _pathmode = 1;
                    me->SetControlled(false, UNIT_STATE_ROOT);
                    MoveSmoothPath(me, LogoshPath, LogoshPathSize);
                    break;
                case EVENT_LOGOSH_2:
                    _pathmode++;
                    MoveSmoothPath(me, LogoshPath2, LogoshPathSize2);
                    break;
                case EVENT_LOGOSH_3:
                    if (auto player = ObjectAccessor::GetPlayer(*me, _playerGUID))
                    {
                        player->RemoveAura(SPELL_FADE_TO_BLACK);
                        player->GetMovementMgr().TeleportTo(750, 5360.246f, -2184.654f, 1287.916f, 5.919f); // dc Hyjal is map 750, not Kalimdor
                    }
                    break;
                default:
                    break;
                }
            }
        }
    private:
        bool _timeToTP = false;
        uint8 _pathmode = 0;
        ObjectGuid _playerGUID;
        EventMap _events;
    };
    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_spirit_of_logosh_goldrinn_vehicleAI(creature);
    }
};

// ===========================================================================
// CataTC content port (2026-07-20)
// ---------------------------------------------------------------------------
// Ported from "cata stuff/CataTC/src/server/scripts/Kalimdor/zone_mount_hyjal.cpp"
// (an independent modern-TrinityCore implementation of the same Cata zone) into
// this fork's 3.3.5 API. These are behaviours the Project-Neltharion source this
// file was originally ported from simply did not implement.
//
// Why these and not the rest of CataTC's file -- checked against our own data
// rather than ported blind:
//   * npc_mh_faerie_dragon + npc_mh_twilight_inciter FIX A BROKEN QUEST. Quest
//     25370 "Inciting the Elements" requires 4 kills of Twilight Inciter
//     (39926) -- and 39926 has ZERO spawns in this DB. It is summon-only, and
//     the summon chain (Feed Berries -> dragon walks off -> Spot Infiltrator)
//     is exactly what was never ported, so the quest is uncompletable today.
//   * npc_mh_raging_firestorm drives 22 already-spawned but inert Raging
//     Firestorms (3639939), including the Grove Warden counter-attack.
//   * at_mh_hyjal_barrow_dens completes quest 25325 "Through the Dream", which
//     exists here with no objectives and so has no other completion path.
//
// DELIBERATELY NOT PORTED -- these would be dead code in THIS DB (verified, not
// assumed):
//   * spell_mh_flamebreaker (75206) -- nothing here casts it, and its trigger
//     74723 summons creature 40080, which exists in neither raw nor +3,600,000
//     form.
//   * spell_mh_weakening (75192) -- nothing here casts it.
//   * spell_mh_summon_emerald_flameweaver (76212) -- nothing here casts it, and
//     we already script that NPC via npc_emerald_flameweaver_infiltrators.
//   * spell_mh_fandral_creator_aura (76237) -- the spell exists, but Fandral's
//     entry (raw 40180 / clone 3640180) does not exist in this DB at all.
//   * npc_mh_aronus / spell_mh_ragnaros -- the "As Hyjal Burns" intro flight,
//     excluded by request: this project deliberately replaced it with a
//     portal-GO + SmartAI teleport (see the file header).
//
// Entry-id note: the summon chain carries RAW Cata creature ids in its spell
// data (74514 summons 39926), and this DB has a fully-configured raw 39926
// template (level 80, hostile faction 2232, one model) while no +3,600,000
// clone exists -- and quest 25370 credits the raw id too. So Twilight Inciter
// is bound at 39926, NOT offset. Faerie Dragon, Raging Firestorm, Grove Warden
// and Laina follow the normal Hyjal +3,600,000 convention.
// ===========================================================================

enum IncitingTheElements
{
    // Texts -- creature_text groups supplied by the companion SQL (178_).
    SAY_FEED_BERRIES                    = 0,
    SAY_FIGHT_INFILTRATOR               = 1,
    SAY_INFILTRATOR_SPOTTED             = 0,

    EVENT_FIND_INFILTRATOR              = 1,
    EVENT_INFILTRATOR_TALK_SPOTTED      = 2,
    EVENT_INFILTRATOR_ATTACK            = 3,
    EVENT_INFILTRATOR_SHADOWSTEP        = 4,
    EVENT_INFILTRATOR_BACKSTAB          = 5,

    POINT_SUMMON_INFILTRATOR            = 1,

    SPELL_FEED_BERRIES                  = 74513,
    SPELL_FORCECAST_SPOT_INFILTRATOR    = 74515,
    SPELL_INFILTRATOR_STEALTH           = 30991,
    SPELL_INFILTRATOR_SHADOWSTEP        = 80576,
    SPELL_INFILTRATOR_BACKSTAB          = 37685,
};

class npc_mh_faerie_dragon : public CreatureScript
{
public:
    npc_mh_faerie_dragon() : CreatureScript("npc_mh_faerie_dragon") { }

    struct npc_mh_faerie_dragonAI : public ScriptedAI
    {
        npc_mh_faerie_dragonAI(Creature* creature) : ScriptedAI(creature) { }

        void Reset() override
        {
            _eventInProgress = false;
            _actorGUID.Clear();
            _events.Reset();
            me->GetMotionMaster()->MoveRandom(7.0f);
        }

        // 3.3.5 signature takes Unit*, where modern TC passes WorldObject*.
        void SpellHit(Unit* caster, SpellInfo const* spellInfo) override
        {
            if (!caster || !spellInfo || spellInfo->Id != SPELL_FEED_BERRIES || _eventInProgress)
                return;

            _eventInProgress = true;
            _actorGUID = caster->GetGUID();

            me->GetMotionMaster()->Clear();
            me->StopMoving();
            AiTalk(me->AI(), SAY_FEED_BERRIES, _actorGUID);
            _events.ScheduleEvent(EVENT_FIND_INFILTRATOR, Milliseconds(2500));
        }

        void UpdateAI(uint32 const diff) override
        {
            _events.Update(diff);

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;

            while (uint32 eventId = _events.ExecuteEvent())
            {
                switch (eventId)
                {
                case EVENT_FIND_INFILTRATOR:
                {
                    // Wander up to 30y away and "find" the hidden infiltrator
                    // there. MovePosition() resolves real ground height for the
                    // destination, so this does not pick a point inside terrain.
                    Position pos = me->GetPosition();
                    me->MovePosition(pos, 30.0f, frand(0.0f, 2.0f * float(M_PI)));
                    me->SetWalk(true);
                    me->GetMotionMaster()->MovePoint(POINT_SUMMON_INFILTRATOR, pos);
                    break;
                }
                default:
                    break;
                }
            }
        }

        void MovementInform(uint32 type, uint32 id) override
        {
            if (type != POINT_MOTION_TYPE && type != EFFECT_MOTION_TYPE)
                return;

            if (id != POINT_SUMMON_INFILTRATOR)
                return;

            // The PLAYER must be the one to cast the summon, so the Twilight
            // Inciter belongs to them and the kill credits their quest. 74515 is
            // a FORCE_CAST whose trigger 74514 is the actual summon of 39926.
            if (Player* player = ObjectAccessor::GetPlayer(*me, _actorGUID))
            {
                AiTalk(me->AI(), SAY_FIGHT_INFILTRATOR, _actorGUID);
                DoCast(player, SPELL_FORCECAST_SPOT_INFILTRATOR);
            }

            me->DespawnOrUnsummon(Milliseconds(3000));
        }

    private:
        EventMap _events;
        ObjectGuid _actorGUID;
        bool _eventInProgress = false;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_mh_faerie_dragonAI(creature);
    }
};

class npc_mh_twilight_inciter : public CreatureScript
{
public:
    npc_mh_twilight_inciter() : CreatureScript("npc_mh_twilight_inciter") { }

    struct npc_mh_twilight_inciterAI : public ScriptedAI
    {
        npc_mh_twilight_inciterAI(Creature* creature) : ScriptedAI(creature) { }

        void Reset() override
        {
            _spotted = false;
            _events.Reset();
            me->SetReactState(REACT_PASSIVE);
            me->SetUnitFlag(UNIT_FLAG_IMMUNE_TO_PC);
        }

        void JustEngagedWith(Unit* /*who*/) override
        {
            _events.ScheduleEvent(EVENT_INFILTRATOR_SHADOWSTEP, Milliseconds(25000));
        }

        void IsSummonedBy(WorldObject* summoner) override
        {
            DoCastSelf(SPELL_INFILTRATOR_STEALTH);

            if (summoner)
            {
                _summonerGUID = summoner->GetGUID();

                if (Unit* unit = summoner->ToUnit())
                    me->SetFacingToObject(unit);
            }

            _events.ScheduleEvent(EVENT_INFILTRATOR_TALK_SPOTTED, Milliseconds(1500));
            _events.ScheduleEvent(EVENT_INFILTRATOR_ATTACK, Milliseconds(5500));
        }

        void UpdateAI(uint32 const diff) override
        {
            // It sits stealthed and passive before the ambush, so the usual
            // "no victim -> bail" guard must only apply once it has revealed.
            if (_spotted && !UpdateVictim())
                return;

            _events.Update(diff);

            while (uint32 eventId = _events.ExecuteEvent())
            {
                switch (eventId)
                {
                case EVENT_INFILTRATOR_TALK_SPOTTED:
                    AiTalk(me->AI(), SAY_INFILTRATOR_SPOTTED, _summonerGUID);
                    break;
                case EVENT_INFILTRATOR_ATTACK:
                    _spotted = true;
                    me->SetReactState(REACT_AGGRESSIVE);
                    me->RemoveUnitFlag(UNIT_FLAG_IMMUNE_TO_PC);

                    if (Unit* target = ObjectAccessor::GetUnit(*me, _summonerGUID))
                        AttackStart(target);
                    break;
                case EVENT_INFILTRATOR_SHADOWSTEP:
                    DoCastVictim(SPELL_INFILTRATOR_SHADOWSTEP);
                    _events.ScheduleEvent(EVENT_INFILTRATOR_BACKSTAB, Milliseconds(1000));
                    _events.Repeat(Milliseconds(30000));
                    break;
                case EVENT_INFILTRATOR_BACKSTAB:
                    DoCastVictim(SPELL_INFILTRATOR_BACKSTAB);
                    break;
                default:
                    break;
                }
            }

            DoMeleeAttackIfReady();
        }

    private:
        EventMap _events;
        ObjectGuid _summonerGUID;
        bool _spotted = false;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_mh_twilight_inciterAI(creature);
    }
};

enum RagingFirestormDefines
{
    NPC_MH_GROVE_WARDEN         = 3639941,
    NPC_MH_LAINA_NIGHTSKY       = 3639927,

    SPELL_MH_SUMMON_TREES       = 74565,
    SPELL_GOUT_OF_FLAME         = 80549,

    EVENT_GOUT_OF_FLAME         = 1,

    POINT_GROVE_WARDEN_ADVANCE  = 10,
    POINT_GROVE_WARDEN_RETURN   = 11,

    QUEST_MH_THROUGH_THE_DREAM  = 25325,
};

Position const GroveWardenSummonPositions[6] =
{
    { 5041.51f, -1730.29f, 1323.29f, 1.6057f },
    { 5031.45f, -1734.11f, 1322.15f, 1.6057f },
    { 5033.78f, -1732.86f, 1322.35f, 1.6057f },
    { 5034.65f, -1729.32f, 1322.30f, 1.6057f },
    { 5042.12f, -1734.71f, 1323.35f, 1.6057f },
    { 5033.48f, -1737.55f, 1322.51f, 1.6057f }
};

Position const GroveWardenWaypointPosition1 = { 5026.774f, -1657.001f, 1326.920f, 0.0f };
Position const GroveWardenWaypointPosition2 = { 5028.423f, -1645.738f, 1327.722f, 0.0f };

class npc_mh_raging_firestorm : public CreatureScript
{
public:
    npc_mh_raging_firestorm() : CreatureScript("npc_mh_raging_firestorm") { }

    struct npc_mh_raging_firestormAI : public ScriptedAI
    {
        npc_mh_raging_firestormAI(Creature* creature) : ScriptedAI(creature)
        {
            // Only the firestorms burning near the grove get a Grove Warden
            // defender; the rest of the 22 spawns are ordinary mobs.
            _allowWardenCombat = me->GetExactDist2d(GroveWardenWaypointPosition1) < 140.0f;
        }

        void AttackStart(Unit* victim) override
        {
            // A Grove Warden only fights once it has actually walked into
            // contact -- without this the firestorm yanks it across the grove
            // the instant it is summoned.
            if (victim && victim->IsCreature() && victim->GetEntry() == NPC_MH_GROVE_WARDEN &&
                victim->GetExactDist2d(me) > me->GetCombatReach())
                return;

            ScriptedAI::AttackStart(victim);
        }

        void Reset() override
        {
            _events.Reset();

            if (_allowWardenCombat)
                SummonGroveWarden();
        }

        void JustEngagedWith(Unit* /*who*/) override
        {
            _events.ScheduleEvent(EVENT_GOUT_OF_FLAME, Milliseconds(8000), Milliseconds(10000));
        }

        void UpdateAI(uint32 const diff) override
        {
            UpdateVictim();

            _events.Update(diff);

            while (uint32 eventId = _events.ExecuteEvent())
            {
                switch (eventId)
                {
                case EVENT_GOUT_OF_FLAME:
                    DoCastVictim(SPELL_GOUT_OF_FLAME);
                    _events.Repeat(Milliseconds(21000));
                    break;
                default:
                    break;
                }
            }

            DoMeleeAttackIfReady();
        }

    private:
        void SummonGroveWarden()
        {
            Creature* warden = DoSummon(NPC_MH_GROVE_WARDEN, GroveWardenSummonPositions[urand(0, 5)], 20000);
            if (!warden)
                return;

            warden->DespawnOrUnsummon(Milliseconds(180000));
            warden->SetDisplayFromModel(0);

            if (Creature* laina = warden->FindNearestCreature(NPC_MH_LAINA_NIGHTSKY, 20.0f))
                warden->CastSpell(laina, SPELL_MH_SUMMON_TREES, true);

            // CataTC chains this with MoveSplineInit + a lambda on Creature's
            // m_Events keyed off the spline's own travel time. 3.3.5 has no such
            // deferred-event API here, so the identical shape is expressed as
            // two MovePoint hops driven by MovementInform (npc_mh_grove_warden
            // below): out to the grove edge, then back to the spawn point.
            Position const& waypointPos =
                (me->GetExactDist2d(GroveWardenWaypointPosition1) < me->GetExactDist2d(GroveWardenWaypointPosition2))
                ? GroveWardenWaypointPosition2 : GroveWardenWaypointPosition1;

            warden->SetHomePosition(warden->GetPositionX(), warden->GetPositionY(), warden->GetPositionZ(), warden->GetOrientation());
            warden->GetMotionMaster()->MovePoint(POINT_GROVE_WARDEN_ADVANCE,
                waypointPos.GetPositionX(), waypointPos.GetPositionY(), waypointPos.GetPositionZ());
        }

        EventMap _events;
        bool _allowWardenCombat = false;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_mh_raging_firestormAI(creature);
    }
};

// Companion to the firestorm above: walks home again after reaching the grove
// edge. Its own AI rather than a callback because the summoning firestorm may
// already be dead by the time the warden arrives.
class npc_mh_grove_warden : public CreatureScript
{
public:
    npc_mh_grove_warden() : CreatureScript("npc_mh_grove_warden") { }

    struct npc_mh_grove_wardenAI : public ScriptedAI
    {
        npc_mh_grove_wardenAI(Creature* creature) : ScriptedAI(creature) { }

        void MovementInform(uint32 type, uint32 id) override
        {
            if (type != POINT_MOTION_TYPE || id != POINT_GROVE_WARDEN_ADVANCE)
                return;

            // A step that starts inside this call is stopped at once: the MotionMaster resets it after the arrival.
            me->m_Events.AddEventAtOffset([this]()
            {
                me->GetMotionMaster()->MovePoint(POINT_GROVE_WARDEN_RETURN, me->GetHomePosition());
            }, 1ms);
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_mh_grove_wardenAI(creature);
    }
};

class at_mh_hyjal_barrow_dens : public AreaTriggerScript
{
public:
    at_mh_hyjal_barrow_dens() : AreaTriggerScript("at_mh_hyjal_barrow_dens") { }

    // NOTE: 3.3.5 passes `AreaTrigger const*` here; modern TC (and CataTC)
    // passes `AreaTriggerEntry const*`. Getting this wrong compiles as a NEW
    // overload that silently never fires -- `override` is what catches it.
    bool OnTrigger(Player* player, AreaTrigger const* /*trigger*/) override
    {
        // Quest 25325 "Through the Dream" exists here with no objectives at all,
        // so walking into the Barrow Dens is its only completion path.
        if (player && player->GetQuestStatus(QUEST_MH_THROUGH_THE_DREAM) == QUEST_STATUS_INCOMPLETE)
            player->CompleteQuest(QUEST_MH_THROUGH_THE_DREAM);

        return true;
    }
};

// ---------------------------------------------------------------------------
// Aviana's Guardian: Farden Talonshrike's joust quests (25523, 25525, 25544, 25560 and the daily 29177).
//
// The player takes a Twilight Firelance, clicks a standing Guardian and flies into the Twilight riders and the eggs.
// A rider cannot be targeted, and it gives no credit when its bird dies in a normal fight, so contact is the only way.
//
// DarkChaos: the mount flies freely. The original "Flap" button (spell 74183) needs a client patch.
// ---------------------------------------------------------------------------
enum AvianasGuardianJoust
{
    QUEST_FLIGHT_IN_THE_FIRELANDS   = 25523,
    QUEST_JOUST_WAVE_ONE            = 25525,
    QUEST_JOUST_WAVE_TWO            = 25544,
    QUEST_JOUST_EGG_WAVE            = 25560,
    QUEST_VIGILANCE_ON_WINGS        = 29177,

    NPC_TWILIGHT_BUZZARD            = 3639833,
    NPC_TWILIGHT_KNIGHT_RIDER       = 3639835, // sits on the buzzard
    NPC_TWILIGHT_FIREBIRD           = 3640650,
    NPC_TWILIGHT_LANCER             = 3640660, // sits on the firebird
    NPC_AVIANAS_GUARDIAN_MOUNT      = 3640719,
    NPC_FIRELANDS_EGG               = 3640762,
    NPC_GUARDIAN_FLAG_CREDIT        = 3647459,

    GO_GUARDIAN_FLAG                = 3802973,

    ITEM_TWILIGHT_FIRELANCE         = 52716,

    SPELL_JOUST_STRIKE_VISUAL       = 42904,

    SAY_GUARDIAN_NEEDS_LANCE        = 0, // standing Guardian

    SAY_JOUST_START                 = 0, // mount
    SAY_JOUST_TOO_FAR               = 1,

    EVENT_JOUST_NO_RIDER            = 1,
    EVENT_JOUST_CONTACT             = 2,
    EVENT_JOUST_CHECK_AREA          = 3,
    EVENT_JOUST_LEAVE_AREA          = 4
};

struct JoustTarget
{
    uint32 entry;
    uint32 creditEntry;
    std::array<uint32, 2> quests;
};

constexpr std::array<JoustTarget, 3> JOUST_TARGETS =
{{
    { NPC_TWILIGHT_BUZZARD,  NPC_TWILIGHT_KNIGHT_RIDER, { QUEST_JOUST_WAVE_ONE, 0 } },
    { NPC_TWILIGHT_FIREBIRD, NPC_TWILIGHT_LANCER,       { QUEST_JOUST_WAVE_TWO, QUEST_VIGILANCE_ON_WINGS } },
    { NPC_FIRELANDS_EGG,     NPC_FIRELANDS_EGG,         { QUEST_JOUST_EGG_WAVE, 0 } }
}};

constexpr std::array<uint32, 5> JOUST_QUESTS =
{
    QUEST_FLIGHT_IN_THE_FIRELANDS, QUEST_JOUST_WAVE_ONE, QUEST_JOUST_WAVE_TWO, QUEST_JOUST_EGG_WAVE,
    QUEST_VIGILANCE_ON_WINGS
};

// The mount covers about 5 yards between two checks, so it cannot pass a target unseen.
constexpr Milliseconds JOUST_CONTACT_INTERVAL = 250ms;
constexpr float JOUST_CONTACT_RANGE = 5.0f;
constexpr float JOUST_FLAG_RANGE = 12.0f;

// All eggs and all but two birds are less than 300 yards from Farden Talonshrike.
Position const JOUST_CENTER = { 4605.0f, -2509.0f, 829.0f, 0.0f };
constexpr float JOUST_AREA_RADIUS = 400.0f;

// The Guardians that stand next to Farden. A click brings the player their own mount.
struct npc_dc_avianas_guardian : public ScriptedAI
{
    npc_dc_avianas_guardian(Creature* creature) : ScriptedAI(creature) { }

    bool BeforeSpellClick(Unit* clicker) override
    {
        // Always false: this creature is no vehicle, so the spell of its npc_spellclick_spells row must not run.
        Player* player = clicker->ToPlayer();
        if (!player || !player->IsAlive() || player->GetVehicle() || !IsOnJoustQuest(player) ||
            !player->IsWithinDistInMap(me, INTERACTION_DISTANCE))
            return false;

        if (!player->HasItemOrGemWithIdEquipped(ITEM_TWILIGHT_FIRELANCE, 1))
        {
            Talk(SAY_GUARDIAN_NEEDS_LANCE, player);
            return false;
        }

        if (Creature* mount = player->SummonCreature(NPC_AVIANAS_GUARDIAN_MOUNT, player->GetPosition()))
            player->EnterVehicle(mount, 0);

        return false;
    }

private:
    static bool IsOnJoustQuest(Player const* player)
    {
        return std::any_of(JOUST_QUESTS.begin(), JOUST_QUESTS.end(), [player](uint32 questId)
        {
            QuestStatus const status = player->GetQuestStatus(questId);
            return status == QUEST_STATUS_INCOMPLETE || status == QUEST_STATUS_COMPLETE;
        });
    }
};

struct npc_dc_avianas_guardian_mount : public VehicleAI
{
    npc_dc_avianas_guardian_mount(Creature* creature) : VehicleAI(creature) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        // The player can fail to mount, for example in a druid form.
        _events.ScheduleEvent(EVENT_JOUST_NO_RIDER, 5s);
    }

    void PassengerBoarded(Unit* passenger, int8 /*seatId*/, bool apply) override
    {
        _events.Reset();

        if (!apply)
        {
            // The core gives the player a parachute, because the mount has a flight aura.
            me->DespawnOrUnsummon(2s);
            return;
        }

        // The flight aura came before the player took control, so their client must be told now.
        me->SetCanFly(true);

        Talk(SAY_JOUST_START, passenger);
        _events.ScheduleEvent(EVENT_JOUST_CONTACT, JOUST_CONTACT_INTERVAL);
        _events.ScheduleEvent(EVENT_JOUST_CHECK_AREA, 1s);
    }

    void UpdateAI(uint32 diff) override
    {
        VehicleAI::UpdateAI(diff);

        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            Player* rider = GetRider();
            if (!rider)
            {
                me->DespawnOrUnsummon();
                return;
            }

            switch (eventId)
            {
                case EVENT_JOUST_CONTACT:
                    StrikeTargets(rider);
                    VisitFlag(rider);
                    _events.ScheduleEvent(EVENT_JOUST_CONTACT, JOUST_CONTACT_INTERVAL);
                    break;
                case EVENT_JOUST_CHECK_AREA:
                    CheckArea(rider);
                    _events.ScheduleEvent(EVENT_JOUST_CHECK_AREA, 1s);
                    break;
                case EVENT_JOUST_LEAVE_AREA:
                    rider->ExitVehicle();
                    return;
                default:
                    break;
            }
        }
    }

private:
    Player* GetRider() const
    {
        Vehicle* vehicle = me->GetVehicleKit();
        Unit* passenger = vehicle ? vehicle->GetPassenger(0) : nullptr;
        return passenger ? passenger->ToPlayer() : nullptr;
    }

    static bool NeedsTarget(Player const* rider, JoustTarget const& target)
    {
        return std::any_of(target.quests.begin(), target.quests.end(), [rider](uint32 questId)
        {
            return questId && rider->GetQuestStatus(questId) == QUEST_STATUS_INCOMPLETE;
        });
    }

    void StrikeTargets(Player* rider)
    {
        for (JoustTarget const& target : JOUST_TARGETS)
        {
            if (!NeedsTarget(rider, target))
                continue;

            std::list<Creature*> creatures;
            me->GetCreatureListWithEntryInGrid(creatures, target.entry, JOUST_CONTACT_RANGE);

            for (Creature* creature : creatures)
            {
                // The list ignores the height, and a flying mount passes high above many eggs.
                if (!creature->IsAlive() || !me->IsWithinDist(creature, JOUST_CONTACT_RANGE))
                    continue;

                me->CastSpell(me, SPELL_JOUST_STRIKE_VISUAL, true);

                // KillSelf on purpose: a kill without a fight gives no experience and no loot.
                creature->KillSelf();
                if (target.entry == NPC_FIRELANDS_EGG)
                    creature->DespawnOrUnsummon(1s);

                rider->KilledMonsterCredit(target.creditEntry);
            }
        }
    }

    void VisitFlag(Player* rider)
    {
        if (rider->GetQuestStatus(QUEST_FLIGHT_IN_THE_FIRELANDS) == QUEST_STATUS_INCOMPLETE &&
            me->FindNearestGameObject(GO_GUARDIAN_FLAG, JOUST_FLAG_RANGE))
            rider->KilledMonsterCredit(NPC_GUARDIAN_FLAG_CREDIT);
    }

    // The mount is for the hatchery only. A player who flies away gets a warning, then has to leave it.
    void CheckArea(Player* rider)
    {
        bool const outside = me->GetExactDist2d(&JOUST_CENTER) > JOUST_AREA_RADIUS;
        if (outside == _outside)
            return;

        _outside = outside;
        if (!outside)
        {
            _events.CancelEvent(EVENT_JOUST_LEAVE_AREA);
            return;
        }

        Talk(SAY_JOUST_TOO_FAR, rider);
        _events.ScheduleEvent(EVENT_JOUST_LEAVE_AREA, 10s);
    }

    EventMap _events;
    bool _outside = false;
};

void AddSC_dc_mount_hyjal_ported()
{
    new npc_aronus_vehicle();
    new first_quest_mount_hyjal_playerscript();
    new npc_emerald_flameweaver_infiltrators();
    new spell_inferno_tick();
    new npc_archdruid_fandral_staghelm_dream();
    new npc_spawn_ogres_and_slaves_controller();
    new npc_twilight_proveditor();
    new npc_twilight_slavedriver();
    new npc_twilight_slave();
    new go_flameward_inferno();
    new npc_activated_flameward();
    new npc_aessina_miracle_vehicle();
    new npc_strength_of_tortolla();
    new npc_blazing_trainer_agility_training();
    new npc_spawn_of_smolderos_dog();
    new npc_orb_of_ascension();
    new spell_answer_yes_master();
    new spell_answer_yes_correct();
    new spell_answer_yes_incorrect();
    new spell_answer_no_master();
    new spell_answer_no_correct();
    new spell_answer_no_incorrect();
    new npc_spawn_of_smolderos_grudge_match();
    new npc_emerald_drake_slash_burn();
    new npc_graduation_speech_controller();
    new spell_inspiration_graduation();
    new spell_divisiveness_graduation();
    new spell_crazy_graduation();
    new spell_step_down_graduation();
    new npc_wings_of_aviana_daily();
    new npc_turtle_punter();
    new npc_punt_child_of_tortolla();
    new spell_tortolla_save_turtle();
    new spell_drop_turtle();
    new npc_spirit_of_logosh_goldrinn_vehicle();

    // CataTC content port
    new npc_mh_faerie_dragon();
    new npc_mh_twilight_inciter();
    new npc_mh_raging_firestorm();
    new npc_mh_grove_warden();
    new at_mh_hyjal_barrow_dens();

    // Farden Talonshrike's joust quests
    RegisterCreatureAI(npc_dc_avianas_guardian);
    RegisterCreatureAI(npc_dc_avianas_guardian_mount);
}
