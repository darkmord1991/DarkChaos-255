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

// DarkChaos downport of The Stonecore (map 725) misc scripts (Millhouse Manastorm event,
// trash spells, intro area triggers), from CataTC 4.3.4. AC deltas vs the source:
//   * CreatureScript/SpellScriptLoader wrappers -> RegisterStonecoreCreatureAI / RegisterSpellScript
//   * TC Register() syntax               -> AC "+= SpellEffectFn(...)" hook macros
//   * AreaTriggerEntry                   -> AC AreaTrigger (areatrigger_scripts binding unchanged)
//   * SummonGameObject(pos, quat, t)     -> AC float overload (x, y, z, o, rot0..3, respawn)

#include "AreaTriggerScript.h"
#include "Chat.h"
#include "CreatureScript.h"
#include "GameObject.h"
#include "InstanceScript.h"
#include "Language.h"
#include "MotionMaster.h"
#include "MoveSpline.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "PlayerMovementMgr.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "Spell.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "stonecore.h"
#include <array>
#include <cmath>

namespace Stonecore
{
enum MillhouseTexts
{
    // Millhouse Manastorm
    SAY_MILLHOUSE_EVENT_1           = 0,
    SAY_MILLHOUSE_EVENT_2           = 1
};

enum MillhouseSpells
{
    // Millhouse Manastorm
    SPELL_SHADOW_BOLT                     = 81439,
    SPELL_FROSTBOLT_VOLLEY                = 81440,
    SPELL_SHADOWFURY                      = 81441,
    SPELL_FEAR                            = 81442,
//  SPELL_MILLHOUSE_SAFE_CHECK            = 81213, // unknown purpose
    SPELL_CLEAR_ALL_DEBUFFS               = 34098,
    SPELL_BLUR                            = 81216,
    SPELL_ANCHOR_HERE                     = 45313,
    SPELL_TIGULE_AND_FORORS_SPECIAL_BLEND = 81220,
    SPELL_IMPENDING_DOOM                  = 86838,
    SPELL_IMPENDING_DOOM_CHANNEL          = 86830
//  SPELL_PORTAL_VISUAL                   = 79754,
};

enum MillhouseEvents
{
    // Millhouse Manastorm
    EVENT_FROSTBOLT_VOLLEY = 1,
    EVENT_SHADOWFURY,
    EVENT_FEAR,
    EVENT_SHADOW_BOLT,
    EVENT_CAST_IMPENDING_DOOM,
    EVENT_INTERRUPT_IMPENDING_DOOM,
    EVENT_RUN_AWAY
};

enum MillhouseMovementPoints
{
    POINT_NONE,

    POINT_MILLHOUSE_GROUP_2,
    POINT_MILLHOUSE_GROUP_3,
    POINT_MILLHOUSE_GROUP_4
};

// Millhouse trash groups
Position const MillhousePointGroup2 = { 977.3045f, 895.2347f, 306.3298f };
Position const MillhousePointGroup3 = { 1049.823f, 871.4349f, 295.006f };
Position const MillhousePointGroup4 = { 1149.04f, 884.431f, 284.9406f };

// 43391 - Millhouse Manastorm
struct npc_sc_millhouse_manastorm : public ScriptedAI
{
    npc_sc_millhouse_manastorm(Creature* creature) : ScriptedAI(creature), _fleeCounter(0) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.Reset();
        events.ScheduleEvent(EVENT_SHADOWFURY, 3s);
        events.ScheduleEvent(EVENT_FROSTBOLT_VOLLEY, 5s);
        events.ScheduleEvent(EVENT_FEAR, 8s);
        events.ScheduleEvent(EVENT_SHADOW_BOLT, 1ms);
    }

    void AttackStart(Unit* who) override
    {
        if (me->HasAura(SPELL_TIGULE_AND_FORORS_SPECIAL_BLEND))
            return;

        ScriptedAI::AttackStart(who);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        // TC's minimal _EnterEvadeMode() (combat/aura cleanup); the home move is issued explicitly.
        _EnterEvadeMode(why);
        me->GetMotionMaster()->MoveTargetedHome();

        if (_fleeCounter != 3)
            DoCast(me, SPELL_TIGULE_AND_FORORS_SPECIAL_BLEND);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damagetype*/,
        SpellSchoolMask /*damageSchoolMask*/) override
    {
        if (damage >= me->GetHealth())
            damage = me->GetHealth() - 1;

        if (me->HealthBelowPctDamaged(50, damage))
        {
            if (_fleeCounter > 3 || me->HasAura(SPELL_BLUR))
                return;

            events.Reset();
            me->InterruptNonMeleeSpells(true);
            me->AttackStop();
            me->SetReactState(REACT_PASSIVE);
            DoCast(me, SPELL_CLEAR_ALL_DEBUFFS);
            DoCast(me, SPELL_BLUR);

            if (_fleeCounter != 2)
                Talk(SAY_MILLHOUSE_EVENT_1);

            events.ScheduleEvent(EVENT_RUN_AWAY, 2s);
            _fleeCounter++;
        }
    }

    void MovementInform(uint32 type, uint32 pointId) override
    {
        if (type != POINT_MOTION_TYPE)
            return;

        if (pointId < POINT_MILLHOUSE_GROUP_2 || pointId > POINT_MILLHOUSE_GROUP_4)
            return;

        switch (pointId)
        {
            case POINT_MILLHOUSE_GROUP_2:
                me->SetReactState(REACT_AGGRESSIVE);
                if (Creature* worldtrigger = me->FindNearestCreature(NPC_WORLDTRIGGER, 200.0f))
                    me->SetFacingToObject(worldtrigger);
                DoCast(me, SPELL_ANCHOR_HERE);
                break;
            case POINT_MILLHOUSE_GROUP_3:
                me->SetReactState(REACT_AGGRESSIVE);
                me->SetOrientation(5.931499f);
                DoCast(me, SPELL_ANCHOR_HERE);
                break;
            case POINT_MILLHOUSE_GROUP_4:
                me->SetOrientation(3.455752f);
                DoCast(me, SPELL_ANCHOR_HERE);
                Talk(SAY_MILLHOUSE_EVENT_2);
                events.ScheduleEvent(EVENT_CAST_IMPENDING_DOOM, 1s);
                break;
            default:
                break;
        }

        EnterEvadeMode(EVADE_REASON_NO_HOSTILES);
    }

    void UpdateAI(uint32 diff) override
    {
        // Do not update events if Millhouse is aggressive and has no combat.
        if (!UpdateVictim() && me->GetReactState() == REACT_AGGRESSIVE)
            return;

        events.Update(diff);

        // Impending Doom is exception because it needs to be interrupted.
        if (me->HasUnitState(UNIT_STATE_CASTING) && !me->FindCurrentSpellBySpellId(SPELL_IMPENDING_DOOM))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_FROSTBOLT_VOLLEY:
                    DoCastAOE(SPELL_FROSTBOLT_VOLLEY);
                    events.ScheduleEvent(EVENT_FROSTBOLT_VOLLEY, 7s);
                    break;
                case EVENT_SHADOWFURY:
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 0.0f, true))
                        DoCast(target, SPELL_SHADOWFURY);
                    events.ScheduleEvent(EVENT_SHADOWFURY, 7s);
                    break;
                case EVENT_FEAR:
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 0.0f, true))
                        DoCast(target, SPELL_FEAR);
                    events.ScheduleEvent(EVENT_FEAR, 18s);
                    break;
                case EVENT_SHADOW_BOLT:
                    DoCastVictim(SPELL_SHADOW_BOLT);
                    events.Repeat(2s);
                    break;
                case EVENT_CAST_IMPENDING_DOOM:
                    DoCast(me, SPELL_IMPENDING_DOOM);
                    DoCast(me, SPELL_IMPENDING_DOOM_CHANNEL);
                    events.ScheduleEvent(EVENT_INTERRUPT_IMPENDING_DOOM, 15s, 20s);
                    break;
                case EVENT_INTERRUPT_IMPENDING_DOOM:
                    me->InterruptNonMeleeSpells(true);
                    me->RemoveAllAuras();
                    me->HandleEmoteCommand(EMOTE_ONESHOT_KNOCKDOWN_CATA);
                    events.ScheduleEvent(EVENT_CAST_IMPENDING_DOOM, 3s);
                    break;
                case EVENT_RUN_AWAY:
                    if (_fleeCounter == 1)
                        me->GetMotionMaster()->MovePoint(POINT_MILLHOUSE_GROUP_2, MillhousePointGroup2);
                    else if (_fleeCounter == 2)
                        me->GetMotionMaster()->MovePoint(POINT_MILLHOUSE_GROUP_3, MillhousePointGroup3);
                    else if (_fleeCounter == 3)
                        me->GetMotionMaster()->MovePoint(POINT_MILLHOUSE_GROUP_4, MillhousePointGroup4);
                    break;
                default:
                    break;
            }
        }
    }

private:
    uint8 _fleeCounter;
};

// 51396 / 51397 - Stonecore Teleporter
// DC change: a gossip menu in place of Cata's spellclick. In Cata, 95284 / 95285 only jumped to the other teleporter,
// and only once Slabhide was dead. Here the menu lists the entrance and every boss area whose boss is dead, so a
// group that wipes or comes back later can return to where it was. The destination next to the teleporter itself is
// left out. Landing spots are existing ground spawns (teleporter, Millhouse's last stand, trash spots).
struct TeleporterDestination
{
    uint32 bossData; // DATA_* that must be DONE; TELEPORT_ALWAYS = always offered
    char const* text;
    Position pos;
};

uint32 const TELEPORT_ALWAYS = EncounterCount;
float const TELEPORTER_HIDE_DISTANCE = 30.0f;

std::array<TeleporterDestination, 5> const TeleporterDestinations =
{{
    { TELEPORT_ALWAYS,          "Teleport to the entrance.",                   { 860.0f,   997.0f,   317.9f, 5.92f } },
    { DATA_CORBORUS,            "Teleport to Corborus' cavern.",               { 1149.04f, 884.43f,  285.5f, 1.23f } },
    { DATA_SLABHIDE,            "Teleport to Slabhide's lair.",                { 1302.8f,  1231.7f,  248.0f, 4.31f } },
    { DATA_OZRUK,               "Teleport to Ozruk's chamber.",                { 1526.94f, 1104.66f, 217.0f, 4.14f } },
    { DATA_HIGH_PRIESTESS_AZIL, "Teleport to High Priestess Azil's sanctum.",  { 1331.01f, 988.74f,  208.4f, 4.97f } }
}};

class npc_sc_stonecore_teleporter : public CreatureScript
{
public:
    npc_sc_stonecore_teleporter() : CreatureScript("npc_sc_stonecore_teleporter") { }

    static bool IsOpen(TeleporterDestination const& dest, Creature* creature)
    {
        if (dest.bossData == TELEPORT_ALWAYS)
            return true;

        InstanceScript* instance = creature->GetInstanceScript();
        return instance && instance->GetBossState(dest.bossData) == DONE;
    }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        ClearGossipMenuFor(player);

        for (uint32 i = 0; i < TeleporterDestinations.size(); ++i)
        {
            TeleporterDestination const& dest = TeleporterDestinations[i];
            if (creature->GetExactDist2d(dest.pos.GetPositionX(), dest.pos.GetPositionY()) < TELEPORTER_HIDE_DISTANCE)
                continue;

            if (IsOpen(dest, creature))
                AddGossipItemFor(player, GOSSIP_ICON_TAXI, dest.text, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + i);
        }

        SendGossipMenuFor(player, DEFAULT_GOSSIP_MESSAGE, creature->GetGUID());
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
    {
        ClearGossipMenuFor(player);
        CloseGossipMenuFor(player);

        if (action < GOSSIP_ACTION_INFO_DEF || action - GOSSIP_ACTION_INFO_DEF >= TeleporterDestinations.size())
            return true;

        TeleporterDestination const& dest = TeleporterDestinations[action - GOSSIP_ACTION_INFO_DEF];
        if (!IsOpen(dest, creature))
            return true;

        if (player->IsInCombat())
        {
            ChatHandler(player->GetSession()).SendNotification(LANG_YOU_IN_COMBAT);
            return true;
        }

        player->GetMovementMgr().TeleportTo(creature->GetMapId(), dest.pos.GetPositionX(), dest.pos.GetPositionY(),
            dest.pos.GetPositionZ(), dest.pos.GetOrientation());
        return true;
    }
};

// 81459 - Force of Earth
class spell_force_of_earth : public SpellScript
{
    PrepareSpellScript(spell_force_of_earth);

    void DummyEffect(SpellEffIndex /*effIndex*/)
    {
        // can be moved to SAI part, need sniffs to see what this dummy does (note: npc 43552)
        GetCaster()->SetDisplayId(26693);
    }

    void Register() override
    {
        OnEffectLaunch += SpellEffectFn(spell_force_of_earth::DummyEffect, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 45313 - Anchor Here
class spell_sc_anchor_here : public SpellScript
{
    PrepareSpellScript(spell_sc_anchor_here);

    void HandleScript(SpellEffIndex /*effIndex*/)
    {
        if (Creature* creature = GetHitCreature())
            creature->SetHomePosition(creature->GetPositionX(), creature->GetPositionY(), creature->GetPositionZ(),
                creature->GetOrientation());
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_sc_anchor_here::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 93167 - Twilight Documents
class spell_sc_twilight_documents : public SpellScript
{
    PrepareSpellScript(spell_sc_twilight_documents);

    bool Validate(SpellInfo const* /*spell*/) override
    {
        return sObjectMgr->GetGameObjectTemplate(GAMEOBJECT_TWILIGHT_DOCUMENTS) != nullptr;
    }

    void SpawnGameObject(SpellEffIndex /*effIndex*/)
    {
        if (WorldLocation const* loc = GetHitDest())
            GetCaster()->SummonGameObject(GAMEOBJECT_TWILIGHT_DOCUMENTS, loc->GetPositionX(), loc->GetPositionY(),
                loc->GetPositionZ(), loc->GetOrientation(), 0.0f, 0.0f, 0.0f, 0.0f, 7200);
    }

    void Register() override
    {
        OnEffectHit += SpellEffectFn(spell_sc_twilight_documents::SpawnGameObject, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 81008 - Quake
class JumpCheck
{
public:
    bool operator()(WorldObject* object) const
    {
        if (Unit* target = object->ToUnit())
            return target->HasUnitMovementFlag(MOVEMENTFLAG_FALLING)
                || target->HasUnitMovementFlag(MOVEMENTFLAG_FALLING_FAR)
                || target->HasUnitMovementFlag(MOVEMENTFLAG_PITCH_UP)
                // A bot hops on a spline ("cata hop" in mod-playerbots); it has no client that sends the falling flag.
                || (target->IsPlayer() && !target->movespline->Finalized() && target->movespline->isParabolic());

        return false;
    }
};

class spell_sc_quake : public SpellScript
{
    PrepareSpellScript(spell_sc_quake);

    void FilterTargets(std::list<WorldObject*>& unitList)
    {
        unitList.remove_if(JumpCheck());
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_sc_quake::FilterTargets, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

// 81235 - Ring Wyrm Knockback
class spell_sc_ring_wyrm_knockback : public SpellScript
{
    PrepareSpellScript(spell_sc_ring_wyrm_knockback);

    void SetDest(SpellDestination& dest)
    {
        Unit* caster = GetCaster();

        float angle = caster->GetOrientation();
        float x = caster->GetPositionX() + std::cos(angle + float(M_PI)) * 100.0f;
        float y = caster->GetPositionY() + std::sin(angle + float(M_PI)) * 100.0f;
        float z = caster->GetPositionZ();
        dest.Relocate(Position(x, y, z, 0.0f));
    }

    void Register() override
    {
        OnDestinationTargetSelect += SpellDestinationTargetSelectFn(spell_sc_ring_wyrm_knockback::SetDest, EFFECT_0,
            TARGET_DEST_CASTER_RANDOM);
    }
};

// 6076 - Corborus intro
class at_sc_corborus_intro : public AreaTriggerScript
{
public:
    at_sc_corborus_intro() : AreaTriggerScript("at_sc_corborus_intro") { }

    bool OnTrigger(Player* player, AreaTrigger const* /*areaTrigger*/) override
    {
        if (InstanceScript* instance = player->GetInstanceScript())
            if (instance->GetData(DATA_EVENT_PROGRESS) < EVENT_INDEX_CORBORUS_INTRO)
                instance->SetData(DATA_EVENT_PROGRESS, EVENT_INDEX_CORBORUS_INTRO);

        return true;
    }
};

// 6070 - Slabhide intro
class at_sc_slabhide_intro : public AreaTriggerScript
{
public:
    at_sc_slabhide_intro() : AreaTriggerScript("at_sc_slabhide_intro") { }

    bool OnTrigger(Player* player, AreaTrigger const* /*areaTrigger*/) override
    {
        if (InstanceScript* instance = player->GetInstanceScript())
            if (instance->GetData(DATA_EVENT_PROGRESS) < EVENT_INDEX_SLABHIDE_INTRO)
                instance->SetData(DATA_EVENT_PROGRESS, EVENT_INDEX_SLABHIDE_INTRO);

        return true;
    }
};
}

void AddSC_stonecore()
{
    using namespace Stonecore;
    RegisterStonecoreCreatureAI(npc_sc_millhouse_manastorm);
    new npc_sc_stonecore_teleporter();
    RegisterSpellScript(spell_force_of_earth);
    RegisterSpellScript(spell_sc_anchor_here);
    RegisterSpellScript(spell_sc_twilight_documents);
    RegisterSpellScript(spell_sc_quake);
    RegisterSpellScript(spell_sc_ring_wyrm_knockback);
    new at_sc_corborus_intro();
    new at_sc_slabhide_intro();
}
