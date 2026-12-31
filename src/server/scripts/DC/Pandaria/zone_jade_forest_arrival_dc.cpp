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
 * The Jade Forest (map 870, zone 5785): the Horde arrival on the wreck of Hellscream's Fist (plan section 8).
 *
 * Ported from alexkulya pandaria_5.4.8 (src/server/scripts/Pandaria/Zones/zone_the_jade_forest.cpp at e6b18fd2,
 * the Into the Mists, Rappelling Rope and Paint it Red! blocks). That project is GPL-2.0-or-later; its copyright
 * holders are listed in its THANKS.md. The ScriptNames are alexkulya's, except for the ones marked (DC). Spec:
 * Custom/Custom feature SQLs/worlddb/Pandaria/tools/out/arrival_ship_spec.md.
 *
 *   spell_into_the_mists_scene_jade_forest          121545                   29690 Into the Mists
 *   spell_into_the_mists_scene_end_jade_forest      130723                   29690 Into the Mists
 *   spell_into_the_mists_cancel_blackout            130812                   29690 Into the Mists
 *   npc_jade_forest_rappelling_rope                 66640                    31766 Touching Ground
 *   spell_jade_forest_rappelling_rope               130960                   31766 Touching Ground
 *   spell_jade_forest_rappelling_rope_aura          130970                   31766 Touching Ground
 *   spell_summon_gunship_turret                     130996 130997 130998     31765 Paint it Red!
 *   spell_gunship_turret_barrage                    130994                   31765 Paint it Red!
 *   spell_cannon_explosion_reversecast              130233                   31765 Paint it Red!
 *   spell_barrel_explosion_reversecast              130246                   31765 Paint it Red!
 *   npc_jade_forest_gunship_turret (DC)             66674 66676 66677        31765 Paint it Red!
 *   go_jade_forest_rappelling_rope (DC)             GO 215689                31766 Touching Ground
 *   go_jade_forest_gunship_portal (DC)              GO 215766                31767-31769, back up to the deck
 *   npc_jade_forest_horde_envoy (DC)                870002                   29690, aboard once more
 *   dc_jade_forest_arrival_player (DC)              PlayerScript             29690, and the way off the deck
 *
 * The wreck is not a transport: its hull is terrain swap 1076, baked into our 870 (and into the server's vmaps), and
 * its crew are the dump's phase bit 26 spawns. That bit is one of QuestPhaseLayer's script bits, so our spawns and the
 * rules of world.dc_quest_phase use 32768. Everything here is harmless before its data exists:
 *   - The ship mode is on while quest 31765 is not disabled. The fallback (PC.ARRIVAL_MODE "fallback") disables
 *     31765-31769 with `disables` rows, and then the arrival on accept and the portal stay silent.
 *   - A missing fade, rope vehicle or text is looked up and skipped; the spell scripts are bound only to spells our
 *     Spell.dbc has.
 *   - Nobody stays stranded on the deck, in any mode: a login there without anything left to do, a login in the air, a
 *     fall from a turret and a rope ride that stops in the air all end at the ground camp or the rope's foot.
 *   - A bot never goes aboard: it can neither aim a turret nor find the rope. It is put down at Thunder Hold, where
 *     Into the Mists ends as well, and the five quests of the ship are not offered to it.
 *
 * DC: 3.3.5 has no scenes, so scene 87 (121545 / 130723) becomes a fade, a line from Nazgrim and a teleport; the
 * turret's MoP summon auras (130996-130998) and 92678 Abandon Vehicle become the turret's own check; 85299 Reverse
 * Cast Ride Seat 1 becomes EnterVehicle; 131469 Gunship Portal, Click becomes the portal GO's own teleport.
 */

#include "CreatureScript.h"
#include "DBCStores.h"
#include "DC/CrossSystem/QuestPhaseLayer.h"
#include "DisableMgr.h"
#include "GameObjectAI.h"
#include "GameObjectScript.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "PlayerMovementMgr.h"
#include "PlayerScript.h"
#include "QuestDef.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "TemporarySummon.h"
#include "Vehicle.h"
#include "WorldSession.h"
#include "pandaria_script_helpers.h"
#include <array>

namespace DCPandaria
{
enum ArrivalData : uint32
{
    MAP_PANDARIA                        = 870,

    QUEST_INTO_THE_MISTS                = 29690,
    QUEST_PAINT_IT_RED                  = 31765,
    QUEST_TOUCHING_GROUND               = 31766,
    QUEST_THE_FINAL_BLOW                = 31769,

    NPC_NAZGRIM_SHIP                    = 55135,
    NPC_NAZGRIM_GROUND                  = 66190,
    NPC_RIVETT_SHIP                     = 66667,
    NPC_THUNDER_HOLD_SOLDIER            = 66200,
    NPC_THUNDER_HOLD_CANNON             = 66203,
    NPC_RAPPELLING_ROPE                 = 66640,
    NPC_RAPELLING_MANFRED               = 67129,    // the dump's spelling: the rail the ropes hang from
    NPC_DISCOVERED_PANDARIA_CREDIT      = 67040,

    GO_RAPPELLING_ROPE                  = 215689,

    SPELL_FADE_TO_BLACK                 = 89147,    // aura 260 SCREEN_EFFECT, 2 s; in our Spell.dbc
    SPELL_RAPPELLING_ROPE               = 130960,
    SPELL_RAPPELLING_ROPE_AURA          = 130970,   // the rope itself: a beam between 67129 and the rider
    SPELL_TELEPORT_PREP_HORDE           = 130810,
    SPELL_CANNON_EXPLOSION_TRIGGER      = 130234,
    SPELL_BARREL_EXPLOSION_TRIGGER      = 130247,

    POINT_ROPE_BOTTOM                   = 1
};

// creature_text groups (DC lines; SayIfText stays silent while a group has no row)
enum ArrivalTexts : uint8
{
    TEXT_NAZGRIM_SHIP_ARRIVAL           = 0,    // 55135, a player lands on the deck
    TEXT_NAZGRIM_SHIP_PAINT_IT_RED      = 1,    // 55135, 31765 accepted
    TEXT_RIVETT_TOUCHING_GROUND         = 0,    // 66667, 31766 accepted
    TEXT_NAZGRIM_GROUND_MADE_IT         = 0     // 66190, a player is put down at the ground camp
};

constexpr Milliseconds FADE_TIME = 2s;          // 89147's duration: the teleport happens behind the black
constexpr Milliseconds LANDING_CHECK = 3s;      // after a teleport: the player has landed, or fell through
constexpr Milliseconds RESCUE_DELAY = 1s;
constexpr uint32 ROPE_DESPAWN_MS = 30000;       // alexkulya: the rope spell's duration, or 30 s
constexpr float SPEAKER_RANGE = 40.0f;
constexpr uint32 NOT_FOR_BOTS = 1000;           // a minimum level nobody has
constexpr float ROPE_LENGTH = 100.0f;           // the rail is 60 yd over the rope's foot
constexpr float STANDS_ON_DECK = 4.0f;          // no farther over a floor than this

// The upper deck, on the line between Nazgrim (55135: 3178.84 -696.88 321.11) and Shikyo (65148: 3177.96 -683.25
// 321.108); the dump's officers all stand at z 321.108 there. Faces Nazgrim.
Position const ShipArrivalPos = { 3178.4f, -690.1f, 321.4f, 4.78f };
// 131469 Gunship Portal, Click: the dump's spell_target_position
Position const ShipPortalLandingPos = { 3139.04f, -721.228f, 325.0f, 0.3f };
// The ground camp in Honeydew Glade: 3.7 yd from General Nazgrim (66190: 3123.55 -756.69 227.98), facing him
Position const GroundCampPos = { 3121.0f, -754.0f, 229.0f, 5.47f };

// The top of Thunder Hold, by General Nazgrim (66656): where the envoy sent everybody before the ship was rebuilt. Bots
// still go there.
Position const ThunderHoldPos = { 3155.0f, -899.5f, 325.28f, 0.406f };

// alexkulya's RappellingRopeSpawns (the rail, where a rope appears) and RappellingRopeDestinations (its foot in
// Honeydew Glade, about 58 yd down), in the order of the three rope GOs 215689 along the rail.
std::array<Position, 3> const RopeTops =
{ {
    { 3133.9192f, -750.8542f, 298.9847f, 0.0f },
    { 3156.4932f, -742.7101f, 297.54916f, 0.0f },
    { 3169.0479f, -737.92017f, 298.42493f, 0.0f }
} };

std::array<Position, 3> const RopeFeet =
{ {
    { 3133.9475f, -749.46844f, 240.00467f, 0.0f },
    { 3156.2786f, -742.8666f, 239.32095f, 0.0f },
    { 3168.5525f, -738.01764f, 240.19081f, 0.0f }
} };

// The wreck's footprint (every bit-26 spawn of the dump lies inside) and its lowest deck: the decks are at 296.8,
// 301-302, 321.1 and 325-336; the ground below is at 225-245.
static bool OverShip(WorldObject const* object)
{
    return object->GetMapId() == MAP_PANDARIA
        && object->GetPositionX() > 3080.0f && object->GetPositionX() < 3215.0f
        && object->GetPositionY() > -765.0f && object->GetPositionY() < -660.0f;
}

static bool IsOnShip(WorldObject const* object)
{
    return OverShip(object) && object->GetPositionZ() > 255.0f;
}

static bool IsBot(Player const* player)
{
    return player->GetSession() && player->GetSession()->IsBot();
}

// The ship mode: the fallback switches the ship quests off with `disables` rows.
static bool IsShipModeOn()
{
    return sObjectMgr->GetQuestTemplate(QUEST_PAINT_IT_RED)
        && !DisableMgr::IsDisabledFor(DISABLE_TYPE_QUEST, QUEST_PAINT_IT_RED, nullptr);
}

// A Horde player whose story is still on the deck: on the breadcrumb, or between its turn-in and The Final Blow!
// (31767-31769 are given and taken by Nazgrim on the ship).
static bool HasShipBusiness(Player const* player)
{
    if (player->GetTeamId(true) != TEAM_HORDE)
        return false;

    QuestStatus const breadcrumb = player->GetQuestStatus(QUEST_INTO_THE_MISTS);
    if (breadcrumb == QUEST_STATUS_INCOMPLETE || breadcrumb == QUEST_STATUS_COMPLETE)
        return true;

    return player->GetQuestRewardStatus(QUEST_INTO_THE_MISTS) && !player->GetQuestRewardStatus(QUEST_THE_FINAL_BLOW);
}

static std::size_t ClosestRope(WorldObject const* object)
{
    std::size_t best = 0;
    for (std::size_t i = 1; i < RopeTops.size(); ++i)
        if (object->GetExactDist2dSq(RopeTops[i].GetPositionX(), RopeTops[i].GetPositionY())
            < object->GetExactDist2dSq(RopeTops[best].GetPositionX(), RopeTops[best].GetPositionY()))
            best = i;

    return best;
}

// Runs `action` on the player after `delay`, on the player's own event queue. The player is looked up again by GUID,
// so a logout in between drops it.
template <typename Action>
static void LaterForPlayer(Player* player, Milliseconds delay, Action action)
{
    ObjectGuid const guid = player->GetGUID();
    player->m_Events.AddEventAtOffset([guid, action]()
    {
        if (Player* target = ObjectAccessor::FindPlayer(guid))
            action(target);
    }, delay);
}

// The nearest creature of this entry says a line to the player, once the player has arrived (a teleport moves the
// player only when the client acknowledges it).
static void GreetLater(Player* player, uint32 speakerEntry, uint8 group)
{
    LaterForPlayer(player, LANDING_CHECK, [speakerEntry, group](Player* target)
    {
        if (Creature* speaker = target->FindNearestCreature(speakerEntry, SPEAKER_RANGE))
            SayIfText(speaker, group, target);
    });
}

static void TeleportInZone(Player* player, Position const& dest)
{
    if (player->GetVehicle())
        player->ExitVehicle();

    player->GetMovementMgr().TeleportTo(MAP_PANDARIA, dest.GetPositionX(), dest.GetPositionY(), dest.GetPositionZ(),
        dest.GetOrientation());
}

// A fade, then the teleport behind it. Without 89147 the teleport just happens FADE_TIME later.
static void FadeAndTeleport(Player* player, Position const& dest)
{
    if (sSpellMgr->GetSpellInfo(SPELL_FADE_TO_BLACK))
        player->CastSpell(player, SPELL_FADE_TO_BLACK, true);

    LaterForPlayer(player, FADE_TIME, [dest](Player* target)
    {
        TeleportInZone(target, dest);
    });
}

// The way off the deck: the ground camp next to General Nazgrim (66190), where 31766 ends.
static void SendToGroundCamp(Player* player, bool fade)
{
    if (fade)
        FadeAndTeleport(player, GroundCampPos);
    else
        TeleportInZone(player, GroundCampPos);

    GreetLater(player, NPC_NAZGRIM_GROUND, TEXT_NAZGRIM_GROUND_MADE_IT);
}

// A player put back on the deck (a turret exit) who instead drops off its edge, or who has nothing left up there, is
// taken to the ground camp before the fall can kill them.
static void GuardDeck(Player* player, float deckZ)
{
    LaterForPlayer(player, RESCUE_DELAY, [deckZ](Player* target)
    {
        if (target->GetVehicle() || !OverShip(target))
            return;

        bool const falling = target->IsAlive() && target->IsFalling() && target->GetPositionZ() < deckZ - 5.0f;
        if (falling || (IsOnShip(target) && !HasShipBusiness(target)))
            SendToGroundCamp(target, !falling);
    });
}

// The deck after the teleport: the breadcrumb's credit (67040 "Discovered Pandaria", the scene end's kill credit in
// MoP), the phase bit for the crew right away, and Nazgrim's welcome. A player still falling under the deck (no
// collision under the landing point) is caught at the ground camp. One already moved off the deck (the login rescue:
// OnPlayerMapChanged also runs at login) is left alone.
static void LandOnDeck(Player* player)
{
    LaterForPlayer(player, LANDING_CHECK, [](Player* target)
    {
        if (!IsOnShip(target))
        {
            if (OverShip(target) && target->IsFalling())
                SendToGroundCamp(target, false);
            return;
        }

        QuestStatus const status = target->GetQuestStatus(QUEST_INTO_THE_MISTS);
        target->KilledMonsterCredit(NPC_DISCOVERED_PANDARIA_CREDIT);
        DarkChaos::QuestPhase::Refresh(target);
        if (status != QUEST_STATUS_INCOMPLETE && status != QUEST_STATUS_COMPLETE)
            return;                             // back up through the portal, or a login: the welcome is over

        if (Creature* nazgrim = target->FindNearestCreature(NPC_NAZGRIM_SHIP, SPEAKER_RANGE))
            SayIfText(nazgrim, TEXT_NAZGRIM_SHIP_ARRIVAL, target);
    });
}

// The arrival in place of scene 87: fade to black at the breadcrumb's giver, then the deck of Hellscream's Fist.
// From another map (the breadcrumb's giver is on 753) the landing comes from OnPlayerMapChanged, once the player is
// on 870; a teleport within 870 lands here.
static void StartArrival(Player* player)
{
    player->RemoveAurasByType(SPELL_AURA_MOUNTED);
    if (sSpellMgr->GetSpellInfo(SPELL_FADE_TO_BLACK))
        player->CastSpell(player, SPELL_FADE_TO_BLACK, true);

    LaterForPlayer(player, FADE_TIME, [](Player* target)
    {
        // dropped the quest, or died, behind the black: stay (the envoy takes a player with the quest aboard once more)
        if (!target->IsAlive() || target->IsInFlight() || !HasShipBusiness(target))
            return;

        bool const sameMap = target->GetMapId() == MAP_PANDARIA;
        TeleportInZone(target, ShipArrivalPos);
        if (sameMap)
            LandOnDeck(target);
    });
}

// The rope vehicle can carry a rider: its template, its vehicle (546) and the vehicle's first seat (6387) all exist.
static bool CanRideRope()
{
    CreatureTemplate const* rope = sObjectMgr->GetCreatureTemplate(NPC_RAPPELLING_ROPE);
    if (!rope || !rope->VehicleId)
        return false;

    VehicleEntry const* vehicle = sVehicleStore.LookupEntry(rope->VehicleId);
    return vehicle && vehicle->m_seatID[0] && sVehicleSeatStore.LookupEntry(vehicle->m_seatID[0]);
}

// Down from the rail at the closest of the three ropes: on the rope vehicle when it can carry a rider, else a fade
// to the rope's foot.
static void StartRappel(Player* player)
{
    if (player->GetVehicle())
        return;

    std::size_t const rope = ClosestRope(player);
    if (CanRideRope())
    {
        if (TempSummon* summon = player->SummonCreature(NPC_RAPPELLING_ROPE, RopeTops[rope], TEMPSUMMON_TIMED_DESPAWN,
            ROPE_DESPAWN_MS, 0, nullptr, true))
        {
            player->EnterVehicle(summon, 0);
            if (player->GetVehicleBase() == summon)
                return;

            summon->DespawnOrUnsummon();
        }
    }

    // the feet are where the rope vehicle lets go, 10 yd up; without the ride the player starts on the ground
    Position foot = RopeFeet[rope];
    float const ground = player->GetMapHeight(foot.GetPositionX(), foot.GetPositionY(), foot.GetPositionZ());
    if (ground > INVALID_HEIGHT)
        foot.m_positionZ = ground + 0.5f;

    FadeAndTeleport(player, foot);
    GreetLater(player, NPC_NAZGRIM_GROUND, TEXT_NAZGRIM_GROUND_MADE_IT);
}

// A Thunder Hold target's 31765 credit: the cannons count as 66203; Soldier 66200 and every template whose kill
// credit names it (Laborer 66202, the second Soldier 66291) as 66200. 0 for anything else.
static uint32 BarrageCredit(Creature const* target)
{
    uint32 const entry = target->GetEntry();
    if (entry == NPC_THUNDER_HOLD_CANNON || entry == NPC_THUNDER_HOLD_SOLDIER)
        return entry;

    CreatureTemplate const* data = target->GetCreatureTemplate();
    for (uint32 credit : data->KillCredit)
        if (credit == NPC_THUNDER_HOLD_SOLDIER)
            return NPC_THUNDER_HOLD_SOLDIER;

    return 0;
}

// 121545 Into the Mists Scene - JF. MoP: the arrival scene (scene 87); its script effect dismounted the player and
// put the blackout aura on. DC: no scenes on 3.3.5. Should the spell ever be imported, its script effect starts the
// DC arrival instead; normally the arrival starts from the quest accept (dc_jade_forest_arrival_player).
class spell_into_the_mists_scene_jade_forest : public SpellScript
{
    PrepareSpellScript(spell_into_the_mists_scene_jade_forest);

    void HandleScript(SpellEffIndex /*effIndex*/)
    {
        if (Player* player = GetHitPlayer())
            if (!IsOnShip(player))
                StartArrival(player);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_into_the_mists_scene_jade_forest::HandleScript, EFFECT_2,
            SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 130723 Into the Mists (scene end). MoP: teleport to the crash site (102930), cut to black (122343), wake up dead
// (122344). DC: none of the three is in our Spell.dbc; the end of the scene is the landing on the deck.
class spell_into_the_mists_scene_end_jade_forest : public SpellScript
{
    PrepareSpellScript(spell_into_the_mists_scene_end_jade_forest);

    void HandleScript(SpellEffIndex /*effIndex*/)
    {
        if (Player* player = GetHitPlayer())
        {
            TeleportInZone(player, ShipArrivalPos);
            LandOnDeck(player);
        }
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_into_the_mists_scene_end_jade_forest::HandleScript, EFFECT_1,
            SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 130812 Cancel Blackout: when it ends, 130810 Teleport Prep (Horde) ends with it.
class spell_into_the_mists_cancel_blackout : public AuraScript
{
    PrepareAuraScript(spell_into_the_mists_cancel_blackout);

    void AfterRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        GetTarget()->RemoveAurasDueToSpell(SPELL_TELEPORT_PREP_HORDE);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_into_the_mists_cancel_blackout::AfterRemove, EFFECT_0,
            SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 66640 Rappelling Rope - 31766 Touching Ground. Carries its rider from the rail down to Honeydew Glade and lets go
// at the bottom.
// DC: a rider who leaves before the bottom is put at the rope's foot instead of falling the rest of the way. The rope a
// player sees is the beam of 130970 between the rider and 67129 on the rail (MoP: 130960 triggers it).
struct npc_jade_forest_rappelling_rope : public ScriptedAI
{
    npc_jade_forest_rappelling_rope(Creature* creature) : ScriptedAI(creature) { }

    void PassengerBoarded(Unit* passenger, int8 /*seatId*/, bool apply) override
    {
        if (apply)
        {
            me->SetDisableGravity(true);
            if (sSpellMgr->GetSpellInfo(SPELL_RAPPELLING_ROPE_AURA))
                passenger->CastSpell(passenger, SPELL_RAPPELLING_ROPE_AURA, true);

            scheduler.Schedule(1500ms, [this](TaskContext /*context*/)
            {
                Position const& foot = RopeFeet[ClosestRope(me)];
                me->GetMotionMaster()->MovePoint(POINT_ROPE_BOTTOM, foot.GetPositionX(), foot.GetPositionY(),
                    foot.GetPositionZ(), FORCED_MOVEMENT_NONE, 0.0f, 0.0f, false);
            });
            return;
        }

        LetGoOfRope(passenger);
        if (Player* player = passenger->ToPlayer())
            if (!_atBottom && player->IsAlive())
            {
                Position const foot = RopeFeet[ClosestRope(me)];
                LaterForPlayer(player, 200ms, [foot](Player* target)
                {
                    TeleportInZone(target, foot);
                });
            }

        me->DespawnOrUnsummon(1s);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE || id != POINT_ROPE_BOTTOM)
            return;

        _atBottom = true;
        if (Vehicle* vehicle = me->GetVehicleKit())
            vehicle->RemoveAllPassengers();

        me->DespawnOrUnsummon(1s);
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }

private:
    void LetGoOfRope(Unit* rider)
    {
        rider->RemoveAurasDueToSpell(SPELL_RAPPELLING_ROPE_AURA);
        std::list<Creature*> anchors;
        me->GetCreatureListWithEntryInGrid(anchors, NPC_RAPELLING_MANFRED, ROPE_LENGTH);
        for (Creature* anchor : anchors)
            anchor->RemoveAurasDueToSpell(SPELL_RAPPELLING_ROPE_AURA, rider->GetGUID());
    }

    bool _atBottom = false;
};

// 130960 Rappelling Rope, the rope GO's spell. MoP: summons the rope vehicle at the closest rail point and boards the
// caster through 85299. DC: the rope GO does the ride itself (go_jade_forest_rappelling_rope) and never casts it; a
// cast from elsewhere takes the same path. Our row has SUMMON (66640) and TRIGGER_SPELL 130970: the summon is
// StartRappel, which falls back to a fade while the rope vehicle is missing, and the trigger is dropped (the rope
// vehicle casts 130970 itself, once its rider sits).
class spell_jade_forest_rappelling_rope : public SpellScript
{
    PrepareSpellScript(spell_jade_forest_rappelling_rope);

    void HandleSummon(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
        if (Unit* caster = GetCaster())
            if (Player* player = caster->ToPlayer())
                StartRappel(player);
    }

    void HandleTrigger(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
    }

    void Register() override
    {
        OnEffectHit += SpellEffectFn(spell_jade_forest_rappelling_rope::HandleSummon, EFFECT_0, SPELL_EFFECT_SUMMON);
        OnEffectHitTarget += SpellEffectFn(spell_jade_forest_rappelling_rope::HandleTrigger, EFFECT_1,
            SPELL_EFFECT_TRIGGER_SPELL);
    }
};

// 130970 Rappelling Rope Aura: when it ends, so does the rope spell.
class spell_jade_forest_rappelling_rope_aura : public AuraScript
{
    PrepareAuraScript(spell_jade_forest_rappelling_rope_aura);

    void AfterRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        GetTarget()->RemoveAurasDueToSpell(SPELL_RAPPELLING_ROPE);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_jade_forest_rappelling_rope_aura::AfterRemove, EFFECT_1,
            SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 130996 130997 130998 Summon Gunship Turret, Left / Middle / Right - MoP's own-turret variant of 31765. A rider
// whose quest is complete leaves the turret (MoP cast 92678 Abandon Vehicle, which we lack). DC boards the spawned
// turrets through their spellclick (57573) instead, so this runs only if the spells are ever imported.
class spell_summon_gunship_turret : public AuraScript
{
    PrepareAuraScript(spell_summon_gunship_turret);

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        Player* player = GetTarget()->ToPlayer();
        if (player && player->GetVehicle() && player->GetQuestStatus(QUEST_PAINT_IT_RED) == QUEST_STATUS_COMPLETE)
            player->ExitVehicle();
    }

    void AfterApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (Player* player = GetTarget()->ToPlayer())
            DarkChaos::QuestPhase::Refresh(player);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_summon_gunship_turret::HandlePeriodic, EFFECT_1,
            SPELL_AURA_PERIODIC_DUMMY);
        AfterEffectApply += AuraEffectApplyFn(spell_summon_gunship_turret::AfterApply, EFFECT_1,
            SPELL_AURA_PERIODIC_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 130994 Powder Round, the turret's shell - 31765 Paint it Red!. The spell's own kill credit (effect 2,
// KILL_CREDIT2) targets the turret, never its rider, so the rider is credited for every Thunder Hold trooper or cannon
// a shell hits, as in alexkulya: a hit, not a kill, so the twelve soldiers can make up the 80.
// DC: MoP limits the area to the Alliance's men by data; here the blast (15 yd, everything in a column) would also hit
// General Nazgrim and players. Only what the gunner may attack stays, and no player or player's creature.
class spell_gunship_turret_barrage : public SpellScript
{
    PrepareSpellScript(spell_gunship_turret_barrage);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        Unit* caster = GetCaster();
        targets.remove_if([caster](WorldObject const* object)
        {
            Creature const* creature = object->ToCreature();
            return !creature || creature->IsControlledByPlayer() || !caster->IsValidAttackTarget(creature);
        });
    }

    void HandleHit(SpellEffIndex /*effIndex*/)
    {
        Unit* caster = GetCaster();
        Creature* target = GetHitCreature();
        if (!caster || !target)
            return;

        Player* player = caster->GetCharmerOrOwnerPlayerOrPlayerItself();
        if (!player || player->GetQuestStatus(QUEST_PAINT_IT_RED) != QUEST_STATUS_INCOMPLETE)
            return;

        if (uint32 credit = BarrageCredit(target))
            player->KilledMonsterCredit(credit);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_gunship_turret_barrage::FilterTargets,
            EFFECT_0, TARGET_UNIT_DEST_AREA_ENTRY);
        OnEffectHitTarget += SpellEffectFn(spell_gunship_turret_barrage::HandleHit, EFFECT_0,
            SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

// 130233 Cannon Explosion Reversecast: the target casts 130234 Cannon Explosion Trigger back on the caster.
class spell_cannon_explosion_reversecast : public SpellScript
{
    PrepareSpellScript(spell_cannon_explosion_reversecast);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_CANNON_EXPLOSION_TRIGGER });
    }

    void HandleScript(SpellEffIndex /*effIndex*/)
    {
        Unit* caster = GetCaster();
        Unit* target = GetHitUnit();
        if (caster && target)
            target->CastSpell(caster, SPELL_CANNON_EXPLOSION_TRIGGER, true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_cannon_explosion_reversecast::HandleScript, EFFECT_0,
            SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 130246 Barrel Explosion Reversecast: the target casts 130247 Barrel Explosion Trigger back on the caster.
class spell_barrel_explosion_reversecast : public SpellScript
{
    PrepareSpellScript(spell_barrel_explosion_reversecast);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_BARREL_EXPLOSION_TRIGGER });
    }

    void HandleScript(SpellEffIndex /*effIndex*/)
    {
        Unit* caster = GetCaster();
        Unit* target = GetHitUnit();
        if (caster && target)
            target->CastSpell(caster, SPELL_BARREL_EXPLOSION_TRIGGER, true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_barrel_explosion_reversecast::HandleScript, EFFECT_0,
            SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 66674 66676 66677 Gunship Turret (vehicle 8200, MoP's 2455 with an aiming line) - 31765 Paint it Red!
// DC binding. Boarded through the stock spellclick 57573; fires 946500 Powder Round (130973 with a flight path,
// triggers 130994). It stays rooted, as the dump's SmartAI had it, and puts its rider out once 31765 is complete or
// dropped. A rider who has nothing left on the deck, or who drops off its edge on the way out, is taken to the ground
// camp.
// The gunner's seat takes control of the turret, which would swap this script for the core's possessed AI before it
// hears of its rider: OnCharmed keeps it.
struct npc_jade_forest_gunship_turret : public ScriptedAI
{
    npc_jade_forest_gunship_turret(Creature* creature) : ScriptedAI(creature) { }

    void OnCharmed(bool /*apply*/) override { }
    void AttackStart(Unit* /*who*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetControlled(true, UNIT_STATE_ROOT);
    }

    // Thunder Hold shoots back: the gunner is safe behind the plate
    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/) override
    {
        damage = 0;
    }

    void PassengerBoarded(Unit* passenger, int8 /*seatId*/, bool apply) override
    {
        Player* player = passenger->ToPlayer();
        if (!player)
            return;

        if (!apply)
        {
            me->CombatStop(true);
            GuardDeck(player, me->GetPositionZ());
            return;
        }

        scheduler.CancelAll();
        ObjectGuid const riderGuid = player->GetGUID();
        scheduler.Schedule(1s, [this, riderGuid](TaskContext context)
        {
            Player* rider = ObjectAccessor::GetPlayer(*me, riderGuid);
            if (!rider || rider->GetVehicleBase() != me)
                return;

            if (rider->GetQuestStatus(QUEST_PAINT_IT_RED) != QUEST_STATUS_INCOMPLETE)
            {
                rider->ExitVehicle();
                return;
            }

            context.Repeat();
        });
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }
};

// GO 215689 Rappelling Rope - 31766 Touching Ground.
// DC binding. The GO's spell (130960) summons the rope vehicle 66640; the GO does the work itself: the quest's credit,
// then the ride down (or the fade while the rope vehicle, its vehicle 546 or the seat 6387 is missing).
// Anyone may use a rope to get off the deck; only 31766 gets credit.
struct go_jade_forest_rappelling_rope : public GameObjectAI
{
    go_jade_forest_rappelling_rope(GameObject* go) : GameObjectAI(go) { }

    bool GossipHello(Player* player, bool reportUse) override
    {
        if (reportUse)
            return false;

        if (player->GetVehicle())
            return true;

        if (player->GetQuestStatus(QUEST_TOUCHING_GROUND) == QUEST_STATUS_INCOMPLETE)
            player->KillCreditGO(GO_RAPPELLING_ROPE, me->GetGUID());

        StartRappel(player);
        return true;
    }
};

// GO 215766 Gunship Portal - from the ground camp back up to the deck, where Nazgrim gives and takes 31767-31769.
// DC binding: 131469 Gunship Portal, Click is not in our Spell.dbc; the GO teleports to the spell's target position
// itself. Only a Horde player whose story is still on the ship goes up, and only in the ship mode.
struct go_jade_forest_gunship_portal : public GameObjectAI
{
    go_jade_forest_gunship_portal(GameObject* go) : GameObjectAI(go) { }

    bool GossipHello(Player* player, bool reportUse) override
    {
        if (reportUse)
            return false;

        if (IsShipModeOn() && HasShipBusiness(player) && !player->GetVehicle())
        {
            FadeAndTeleport(player, ShipPortalLandingPos);
            LaterForPlayer(player, FADE_TIME, [](Player* target)
            {
                LandOnDeck(target);
            });
        }

        return true;
    }
};

// 870002 Horde Envoy, Dragonmaw Port (map 753) - 29690 Into the Mists.
// DC: accepting the quest starts the arrival. Whoever has it in the log and still stands here (a disconnect behind the
// black, a hearthstone) can ask to be taken aboard once more.
class npc_jade_forest_horde_envoy : public CreatureScript
{
public:
    npc_jade_forest_horde_envoy() : CreatureScript("npc_jade_forest_horde_envoy") { }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        QuestStatus const status = player->GetQuestStatus(QUEST_INTO_THE_MISTS);
        if (!IsShipModeOn() || IsBot(player) || player->GetTeamId(true) != TEAM_HORDE
            || (status != QUEST_STATUS_COMPLETE && status != QUEST_STATUS_INCOMPLETE))
            return false;

        player->PrepareQuestMenu(creature->GetGUID());
        AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Take me aboard Hellscream's Fist.", GOSSIP_SENDER_MAIN,
            GOSSIP_ACTION_INFO_DEF + 1);
        SendGossipMenuWithQuests(player, creature);
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* /*creature*/, uint32 /*sender*/, uint32 /*action*/) override
    {
        CloseGossipMenuFor(player);
        if (IsShipModeOn() && HasShipBusiness(player) && !player->GetVehicle())
            StartArrival(player);

        return true;
    }
};

// DC: the arrival in place of scene 87, the quest-accept lines on the ship, and the way off the deck after a logout.
class dc_jade_forest_arrival_player : public PlayerScript
{
public:
    dc_jade_forest_arrival_player() : PlayerScript("dc_jade_forest_arrival_player",
    {
        PLAYERHOOK_ON_LOGIN,
        PLAYERHOOK_ON_MAP_CHANGED,
        PLAYERHOOK_ON_GET_QUEST_MIN_LEVEL,
        PLAYERHOOK_ON_PLAYER_QUEST_ACCEPT
    }) { }

    // The far end of the arrival (StartArrival from map 753): the player is on the deck now. ScriptMgr calls this
    // on every map entry, the login's included; LandOnDeck leaves a player the login rescue moved alone.
    void OnPlayerMapChanged(Player* player) override
    {
        if (!player->IsChangingLayer() && IsOnShip(player) && IsShipModeOn() && HasShipBusiness(player))
            LandOnDeck(player);
    }

    // A bot is never offered the ship's quests; the ground quests do not ask for them.
    void OnPlayerGetQuestMinLevel(Player const* player, Quest const* quest, uint32& minLevel) override
    {
        uint32 const id = quest->GetQuestId();
        if (id >= QUEST_PAINT_IT_RED && id <= QUEST_THE_FINAL_BLOW && IsBot(player))
            minLevel = NOT_FOR_BOTS;
    }

    // A player who logged out on the deck stays there while the story is still on the ship: the hull is solid ground
    // here. Anybody else, and a player who logged out in the air (on a rope, over the rail), wakes up at the ground
    // camp.
    void OnPlayerLogin(Player* player) override
    {
        if (!IsOnShip(player))
            return;

        LaterForPlayer(player, RESCUE_DELAY, [](Player* target)
        {
            if (!IsOnShip(target) || target->GetVehicle())
                return;

            float const floor = target->GetMapHeight(target->GetPositionX(), target->GetPositionY(),
                target->GetPositionZ() + 1.0f);
            if (!IsShipModeOn() || !HasShipBusiness(target) || target->GetPositionZ() - floor > STANDS_ON_DECK)
                SendToGroundCamp(target, false);
        });
    }

    void OnPlayerQuestAccept(Player* player, Quest const* quest) override
    {
        switch (quest->GetQuestId())
        {
            case QUEST_INTO_THE_MISTS:
                if (!IsShipModeOn() || IsOnShip(player))
                    break;

                if (IsBot(player))
                    LaterForPlayer(player, RESCUE_DELAY, [](Player* target)
                    {
                        if (target->IsAlive())
                            TeleportInZone(target, ThunderHoldPos);
                    });
                else
                    StartArrival(player);
                break;
            case QUEST_PAINT_IT_RED:
                if (Creature* nazgrim = player->FindNearestCreature(NPC_NAZGRIM_SHIP, SPEAKER_RANGE))
                    SayIfText(nazgrim, TEXT_NAZGRIM_SHIP_PAINT_IT_RED, player);
                break;
            case QUEST_TOUCHING_GROUND:
                if (Creature* rivett = player->FindNearestCreature(NPC_RIVETT_SHIP, SPEAKER_RANGE))
                    SayIfText(rivett, TEXT_RIVETT_TOUCHING_GROUND, player);
                break;
            default:
                break;
        }
    }
};
}

void AddSC_dc_pandaria_jade_forest_arrival()
{
    using namespace DCPandaria;

    RegisterSpellScript(spell_into_the_mists_scene_jade_forest);
    RegisterSpellScript(spell_into_the_mists_scene_end_jade_forest);
    RegisterSpellScript(spell_into_the_mists_cancel_blackout);
    RegisterCreatureAI(npc_jade_forest_rappelling_rope);
    RegisterSpellScript(spell_jade_forest_rappelling_rope);
    RegisterSpellScript(spell_jade_forest_rappelling_rope_aura);
    RegisterSpellScript(spell_summon_gunship_turret);
    RegisterSpellScript(spell_gunship_turret_barrage);
    RegisterSpellScript(spell_cannon_explosion_reversecast);
    RegisterSpellScript(spell_barrel_explosion_reversecast);
    RegisterCreatureAI(npc_jade_forest_gunship_turret);
    RegisterGameObjectAI(go_jade_forest_rappelling_rope);
    RegisterGameObjectAI(go_jade_forest_gunship_portal);
    new npc_jade_forest_horde_envoy();
    new dc_jade_forest_arrival_player();
}
