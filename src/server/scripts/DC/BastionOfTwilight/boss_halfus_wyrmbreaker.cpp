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

// DarkChaos downport of Halfus Wyrmbreaker (The Bastion of Twilight), from CataTC 4.3.4.
// AC deltas vs the source:
//   * Spawn group 462 (the encounter setup: Proto-Behemoth, the four dragons, the whelps) -> plain SQL spawns. On a
//     wipe Halfus forces every setup creature to respawn 15 s later (AC's Respawn restores the original entry, so a
//     freed dragon comes back caged); on his death the leftovers despawn for the lockout.
//   * The dragon roll is the instance's (3 of 5 on normal, all 5 on heroic). Halfus' and the Proto-Behemoth's buffs
//     follow the roll from Reset() (AC has no JustAppeared). The unresponsive dragons lose their gossip flag in C++
//     (CataTC: spell_halfus_unresponsive on 86003 / 86022 effect 1); the spells stay as the visual.
//   * Freeing a dragon: AC calls BeforeSpellClick before npc_spellclick_spells, so the click frees the dragon there
//     (each encounter entry still needs an npc_spellclick_spells row, dummy 56685 in 08_load_fixes.sql: without one
//     the core strips the flag at load). The whelp cage (a door GO) frees the whelps from GossipHello.
//   * Proto-Behemoth: Fireball (86058 / 83862, dummy + spell_halfus_fireball + SPELLVALUE_MAX_TARGETS) -> the
//     Behemoth casts the Fireball Barrage missile (83720 fast / 83733 under Time Dilation) on a random player.
//     Fireball Barrage (83706 periodic -> 83719 dummy + target filter script) -> ten missiles 0.5 s apart from an
//     EventMap. Scorching Breath (83707) kept as is.
//   * Cyclone Winds (83612): CataTC moves the summon 7 yd in front; the spell's own front destination is used here.
//     The Storm Rider then casts 84092 (Halfus' casting speed -500% until he evades or dies) as Neltharion does; its
//     nearby-entry target is Halfus through the conditions row of 13_trash_spells_cata.sql. The summon's 11.4 s
//     despawn is its SmartAI (12_trash_smartai.sql).
//   * Dancing Flames (84106 target filter for the stalkers' cosmetic) dropped; 84106 / 83956 stay as the markers.
//   * The Only Escape achievement world state (Dragon's Vengeance twice in 10 s) dropped (no Cata achievements).
//   * Nobody clicks a dragon in a raid of bots alone: there Halfus' script frees the active ones, one after the other
//     (FreeNextDragon). With a person in the raid nothing changes.
//   * TC Register() syntax -> AC "+= ...Fn(...)" hook macros; Trinity:: -> Acore::.

#include "Containers.h"
#include "GameObject.h"
#include "GameObjectAI.h"
#include "InstanceScript.h"
#include "MotionMaster.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "bastion_of_twilight.h"
#include <array>
#include <cmath>
#include <list>

namespace BastionOfTwilight::HalfusWyrmbreaker
{
enum Spells
{
    // Halfus Wyrmbreaker
    SPELL_FRENZIED_ASSAULT      = 83693,
    SPELL_MALEVOLENT_STRIKES    = 39171,
    SPELL_SHADOW_NOVA           = 83703,
    SPELL_BIND_WILL_TRIGGERED   = 83432,
    SPELL_PARALYSIS             = 84030,
    SPELL_FURIOUS_ROAR          = 83710,
    SPELL_SHADOW_WRAPPED        = 83952,

    // Proto Behemoth
    SPELL_DRAGONS_VENGEANCE     = 87683,
    SPELL_DANCING_FLAMES        = 84106,
    SPELL_SUPERHEATED_BREATH    = 83956,
    SPELL_FIREBALL_BARRAGE_FAST = 83720,
    SPELL_FIREBALL_BARRAGE_SLOW = 83733,
    SPELL_SCORCHING_BREATH      = 83707,

    // Enslaved Dragons
    SPELL_UNRESPONSIVE_DRAGON   = 86003,
    SPELL_UNRESPONSIVE_WHELP    = 86022,
    SPELL_NETHER_BLINDNESS      = 83611,
    SPELL_STONE_TOUCH           = 83603,
    SPELL_CYCLONE_WINDS         = 83612,
    SPELL_TIME_DILATION         = 83601,
    SPELL_ATROPHIC_POISON       = 83609,
    SPELL_BIND_WILL             = 84246,
    SPELL_CYCLONE_WINDS_HALFUS  = 84092
};

enum Events
{
    // Halfus Wyrmbreaker
    EVENT_SHADOW_NOVA = 1,
    EVENT_FURIOUS_ROAR,
    EVENT_BERSERK,
    EVENT_FREE_NEXT_DRAGON,

    // Proto-Behemoth
    EVENT_FIREBALL,
    EVENT_FIREBALL_BARRAGE,
    EVENT_FIREBALL_BARRAGE_MISSILE,
    EVENT_SCORCHING_BREATH,

    // Enslaved Dragons
    EVENT_LIFTOFF,
    EVENT_CAST_DEBUFF,
    EVENT_BIND_TO_HALFUS_WILL,
    EVENT_MOVE_OUT_OF_CAGE,
    EVENT_ENGAGE_WITH_PLAYERS
};

enum Texts
{
    // Halfus Wyrmbreaker
    SAY_AGGRO                   = 0,
    SAY_SLAY                    = 1,
    SAY_ANNOUNCE_BIND_DRAGON    = 2,
    SAY_ANNOUNCE_FURIOUS_ROAR   = 3
};

struct EncounterDragonData
{
    uint32 DataType;
    uint32 EncounterCreatureId;
    uint8 Flag;
};

std::array<EncounterDragonData, 4> const DragonData =
{ {
    { DATA_SLATE_DRAGON, NPC_SLATE_DRAGON_ENCOUNTER, DRAGON_FLAG_SLATE_DRAGON },
    { DATA_NETHER_SCION, NPC_NETHER_SCION_ENCOUNTER, DRAGON_FLAG_NETHER_SCION },
    { DATA_STORM_RIDER,  NPC_STORM_RIDER_ENCOUNTER,  DRAGON_FLAG_STORM_RIDER  },
    { DATA_TIME_WARDEN,  NPC_TIME_WARDEN_ENCOUNTER,  DRAGON_FLAG_TIME_WARDEN  }
} };

uint8 const OrphanedEmeraldWhelpPackSize = 8;
uint8 const FireballBarrageMissiles = 10;
float const EncounterSearchRange = 150.0f;
Seconds const SetupRespawnAfterWipe = 15s;
Seconds const SetupRespawnAfterKill = 604800s;

// A raid of bots alone: the first dragon is freed so long after the pull, and so often is asked whether it is dead.
Seconds const FirstDragonForBots = 8s;
Seconds const NextDragonForBots = 3s;

uint8 GetActiveDragonFlags(InstanceScript* instance)
{
    return instance ? static_cast<uint8>(instance->GetData(DATA_ACTIVE_DRAGON_FLAGS)) : 0;
}

// Wipe: every setup creature (alive or corpse) comes back after the timer with its original entry.
// Kill: the leftovers go away for the lockout.
void ResetEncounterSetup(Creature* halfus, Seconds respawnTimer)
{
    InstanceScript* instance = halfus->GetInstanceScript();
    if (!instance)
        return;

    std::list<Creature*> setup;
    halfus->GetCreatureListWithEntryInGrid(setup, std::vector<uint32>{ NPC_PROTO_BEHEMOTH, NPC_ORPHANED_EMERALD_WHELP,
        NPC_SLATE_DRAGON, NPC_SLATE_DRAGON_ENCOUNTER, NPC_NETHER_SCION, NPC_NETHER_SCION_ENCOUNTER, NPC_STORM_RIDER,
        NPC_STORM_RIDER_ENCOUNTER, NPC_TIME_WARDEN, NPC_TIME_WARDEN_ENCOUNTER }, EncounterSearchRange);

    for (Creature* creature : setup)
    {
        if (creature->IsSummon())
            continue;

        creature->DespawnOrUnsummon(0ms, respawnTimer);
    }
}

struct boss_halfus_wyrmbreaker : public BossAI
{
    boss_halfus_wyrmbreaker(Creature* creature) : BossAI(creature, DATA_HALFUS_WYRMBREAKER)
    {
        Initialize();
    }

    void Initialize()
    {
        _announcedOrphanedEmeraldWhelpBinding = false;
        _furiousRoarEnabled = false;
        _furiousRoarCount = 0;
    }

    void Reset() override
    {
        _Reset();
        Initialize();

        uint8 activeDragonFlags = GetActiveDragonFlags(instance);
        if (activeDragonFlags & DRAGON_FLAG_SLATE_DRAGON)
            DoCastSelf(SPELL_MALEVOLENT_STRIKES, true);

        if (activeDragonFlags & DRAGON_FLAG_NETHER_SCION)
            DoCastSelf(SPELL_FRENZIED_ASSAULT, true);

        if (activeDragonFlags & DRAGON_FLAG_STORM_RIDER)
            DoCastSelf(SPELL_SHADOW_WRAPPED, true);
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        Talk(SAY_AGGRO);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me, 1);
        events.ScheduleEvent(EVENT_BERSERK, 10min);

        if (Creature* protoBehemoth = instance->GetCreature(DATA_PROTO_BEHEMOTH))
            if (protoBehemoth->IsAlive())
                DoZoneInCombat(protoBehemoth);

        uint8 activeDragonFlags = GetActiveDragonFlags(instance);
        for (EncounterDragonData const& dragonData : DragonData)
            if (activeDragonFlags & dragonData.Flag)
                if (Creature* dragon = instance->GetCreature(dragonData.DataType))
                    if (dragon->IsAlive() && dragon->GetEntry() != dragonData.EncounterCreatureId)
                        dragon->UpdateEntry(dragonData.EncounterCreatureId);

        if (activeDragonFlags & DRAGON_FLAG_EMERALD_WHELPS)
            if (GameObject* cage = instance->GetGameObject(DATA_WHELP_CAGE))
                cage->RemoveGameObjectFlag(GO_FLAG_NOT_SELECTABLE);

        if (me->HasAura(SPELL_SHADOW_WRAPPED))
            events.ScheduleEvent(EVENT_SHADOW_NOVA, 7s);

        if (IsRaidOfBots(me->GetMap()))
            events.ScheduleEvent(EVENT_FREE_NEXT_DRAGON, FirstDragonForBots);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            Talk(SAY_SLAY);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        ResetEncounterSetup(me, SetupRespawnAfterKill);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        _EnterEvadeMode(why);
        summons.DespawnAll();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);

        if (GameObject* cage = instance->GetGameObject(DATA_WHELP_CAGE))
        {
            cage->SetGameObjectFlag(GO_FLAG_NOT_SELECTABLE);
            cage->ResetDoorOrButton();
        }

        ResetEncounterSetup(me, SetupRespawnAfterWipe);
        me->DespawnOnEvade(SetupRespawnAfterWipe);
    }

    void SpellHit(Unit* caster, SpellInfo const* spell) override
    {
        if (!caster || spell->Id != SPELL_BIND_WILL)
            return;

        if (caster->GetEntry() == NPC_ORPHANED_EMERALD_WHELP)
        {
            if (_announcedOrphanedEmeraldWhelpBinding)
                return;
            _announcedOrphanedEmeraldWhelpBinding = true;
        }

        Talk(SAY_ANNOUNCE_BIND_DRAGON, caster);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& /*damage*/, DamageEffectType /*damageType*/,
        SpellSchoolMask /*damageSchoolMask*/) override
    {
        if (!_furiousRoarEnabled && me->HealthBelowPct(50))
        {
            _furiousRoarEnabled = true;
            events.ScheduleEvent(EVENT_FURIOUS_ROAR, 1ms);
        }
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING) || me->HasUnitState(UNIT_STATE_STUNNED))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_SHADOW_NOVA:
                    DoCastAOE(SPELL_SHADOW_NOVA);
                    events.Repeat(8s);
                    break;
                case EVENT_FURIOUS_ROAR:
                    if (_furiousRoarCount == 0)
                        Talk(SAY_ANNOUNCE_FURIOUS_ROAR);

                    DoCastAOE(SPELL_FURIOUS_ROAR);
                    if (_furiousRoarCount != 2)
                    {
                        events.Repeat(3s);
                        ++_furiousRoarCount;
                    }
                    else
                    {
                        events.Repeat(25s);
                        _furiousRoarCount = 0;
                    }
                    break;
                case EVENT_BERSERK:
                    DoCastSelf(SPELL_BERSERK, true);
                    break;
                case EVENT_FREE_NEXT_DRAGON:
                    if (FreeNextDragon())
                        events.Repeat(NextDragonForBots);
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
    // Frees the next active dragon once the one before is dead, the whelps last. False: nothing is left to free.
    bool FreeNextDragon()
    {
        uint8 const activeDragonFlags = GetActiveDragonFlags(instance);
        for (EncounterDragonData const& dragonData : DragonData)
        {
            if (!(activeDragonFlags & dragonData.Flag))
                continue;

            Creature* dragon = instance->GetCreature(dragonData.DataType);
            if (!dragon || !dragon->IsAlive() || !dragon->IsAIEnabled)
                continue;

            if (dragon->HasNpcFlag(UNIT_NPC_FLAG_SPELLCLICK))
                dragon->AI()->DoAction(ACTION_DRAGON_FREED);
            return true;
        }

        if (activeDragonFlags & DRAGON_FLAG_EMERALD_WHELPS)
            if (GameObject* cage = instance->GetGameObject(DATA_WHELP_CAGE))
                if (cage->AI())
                    cage->AI()->GossipHello(nullptr, false);
        return false;
    }

    bool _announcedOrphanedEmeraldWhelpBinding;
    bool _furiousRoarEnabled;
    uint8 _furiousRoarCount;
};

// Hovers above the room, never moves, never melees.
struct npc_halfus_proto_behemoth : public ScriptedAI
{
    npc_halfus_proto_behemoth(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript())
    {
        Initialize();
    }

    void Initialize()
    {
        _killedEmeraldWhelps = 0;
        _barrageMissiles = 0;
    }

    void Reset() override
    {
        Initialize();
        _events.Reset();
        me->SetCombatMovement(false);
        me->SetDisableGravity(true);

        uint8 activeDragonFlags = GetActiveDragonFlags(_instance);
        if (activeDragonFlags & DRAGON_FLAG_EMERALD_WHELPS)
            DoCastSelf(SPELL_SUPERHEATED_BREATH, true);

        if (activeDragonFlags & DRAGON_FLAG_TIME_WARDEN)
            DoCastSelf(SPELL_DANCING_FLAMES, true);
    }

    void AttackStart(Unit* /*who*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _events.ScheduleEvent(EVENT_FIREBALL, 1s);

        bool barrage = me->HasAura(SPELL_DANCING_FLAMES);
        bool breath = me->HasAura(SPELL_SUPERHEATED_BREATH);
        if (barrage)
            _events.ScheduleEvent(EVENT_FIREBALL_BARRAGE, 13s);
        if (breath)
            _events.ScheduleEvent(EVENT_SCORCHING_BREATH, barrage ? 24s : 13s);
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_ORPHANED_WHELP_KILLED)
            return;

        if (++_killedEmeraldWhelps == OrphanedEmeraldWhelpPackSize)
            DoCastAOE(SPELL_DRAGONS_VENGEANCE, true);
    }

    uint32 FireballSpell() const
    {
        return me->HasAura(SPELL_TIME_DILATION) ? SPELL_FIREBALL_BARRAGE_SLOW : SPELL_FIREBALL_BARRAGE_FAST;
    }

    void UpdateAI(uint32 diff) override
    {
        if (!me->IsInCombat())
            return;

        if (_instance && _instance->GetBossState(DATA_HALFUS_WYRMBREAKER) != IN_PROGRESS)
        {
            EnterEvadeMode(EVADE_REASON_OTHER);
            return;
        }

        _events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_FIREBALL:
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, EncounterSearchRange, true))
                        DoCast(target, FireballSpell(), true);
                    _events.Repeat(me->HasAura(SPELL_TIME_DILATION) ? 3500ms : 2500ms);
                    break;
                case EVENT_FIREBALL_BARRAGE:
                    _barrageMissiles = FireballBarrageMissiles;
                    _events.ScheduleEvent(EVENT_FIREBALL_BARRAGE_MISSILE, 0ms);
                    _events.Repeat(31s);
                    _events.RescheduleEvent(EVENT_FIREBALL, 11s);
                    break;
                case EVENT_FIREBALL_BARRAGE_MISSILE:
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, EncounterSearchRange, true))
                        DoCast(target, FireballSpell(), true);
                    if (--_barrageMissiles > 0)
                        _events.Repeat(500ms);
                    break;
                case EVENT_SCORCHING_BREATH:
                    DoCastSelf(SPELL_SCORCHING_BREATH);
                    _events.Repeat(31s);
                    _events.RescheduleEvent(EVENT_FIREBALL, 11s);
                    break;
                default:
                    break;
            }
        }
    }

private:
    EventMap _events;
    InstanceScript* _instance;
    uint8 _killedEmeraldWhelps;
    uint8 _barrageMissiles;
};

struct npc_halfus_enslaved_dragon : public ScriptedAI
{
    npc_halfus_enslaved_dragon(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()),
        _despawnForLockout(false) { }

    void Reset() override
    {
        _events.Reset();
        me->SetReactState(REACT_PASSIVE);

        // Respawned after the kill (e.g. a server restart): gone for the lockout, on the next update.
        _despawnForLockout = _instance && _instance->GetBossState(DATA_HALFUS_WYRMBREAKER) == DONE;
        if (_despawnForLockout)
            return;

        if (IsUnresponsive())
        {
            me->RemoveNpcFlag(UNIT_NPC_FLAG_GOSSIP);
            DoCastSelf(me->GetEntry() != NPC_ORPHANED_EMERALD_WHELP ? SPELL_UNRESPONSIVE_DRAGON
                : SPELL_UNRESPONSIVE_WHELP, true);
        }
    }

    // A freed dragon fights on; a caged one ignores the raid.
    void EnterEvadeMode(EvadeReason why) override
    {
        if (_instance && _instance->GetBossState(DATA_HALFUS_WYRMBREAKER) == IN_PROGRESS)
            return;

        ScriptedAI::EnterEvadeMode(why);
    }

    bool BeforeSpellClick(Unit* /*clicker*/) override
    {
        DoAction(ACTION_DRAGON_FREED);
        return false;
    }

    void JustDied(Unit* /*killer*/) override
    {
        me->SetDisableGravity(false);
        me->DespawnOrUnsummon(6s);

        if (!_instance)
            return;

        if (Creature* protoBehemoth = _instance->GetCreature(DATA_PROTO_BEHEMOTH))
        {
            if (me->GetEntry() != NPC_ORPHANED_EMERALD_WHELP)
                protoBehemoth->CastSpell(protoBehemoth, SPELL_DRAGONS_VENGEANCE, true);
            else if (protoBehemoth->IsAIEnabled)
                protoBehemoth->AI()->DoAction(ACTION_ORPHANED_WHELP_KILLED);
        }
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_DRAGON_FREED)
            return;

        if (me->HasNpcFlag(UNIT_NPC_FLAG_SPELLCLICK))
        {
            me->RemoveNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
            me->RemoveAllAuras();
            _events.ScheduleEvent(EVENT_LIFTOFF, 1ms);
        }
        else if (me->GetEntry() == NPC_ORPHANED_EMERALD_WHELP && me->HasNpcFlag(UNIT_NPC_FLAG_GOSSIP))
        {
            me->RemoveNpcFlag(UNIT_NPC_FLAG_GOSSIP);
            _events.ScheduleEvent(EVENT_MOVE_OUT_OF_CAGE, 1ms);
        }
    }

    void UpdateAI(uint32 diff) override
    {
        if (_despawnForLockout)
        {
            _despawnForLockout = false;
            me->DespawnOrUnsummon(0ms, SetupRespawnAfterKill);
            return;
        }

        UpdateVictim();

        _events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_LIFTOFF:
                    me->SetDisableGravity(true);
                    me->GetMotionMaster()->MoveTakeoff(0, me->GetPositionX(), me->GetPositionY(),
                        me->GetPositionZ() + 5.5f, 4.0f);
                    _events.ScheduleEvent(EVENT_CAST_DEBUFF, 2500ms);
                    break;
                case EVENT_MOVE_OUT_OF_CAGE:
                {
                    float angle = me->GetOrientation();
                    me->GetMotionMaster()->MovePoint(0, me->GetPositionX() + std::cos(angle) * 20.0f,
                        me->GetPositionY() + std::sin(angle) * 20.0f, 888.1f);
                    _events.ScheduleEvent(EVENT_CAST_DEBUFF, 2500ms);
                    break;
                }
                case EVENT_CAST_DEBUFF:
                {
                    if (!_instance)
                        break;

                    Creature* halfus = _instance->GetCreature(DATA_HALFUS_WYRMBREAKER);
                    Creature* protoBehemoth = _instance->GetCreature(DATA_PROTO_BEHEMOTH);
                    if (!halfus || !protoBehemoth)
                        break;

                    switch (me->GetEntry())
                    {
                        case NPC_NETHER_SCION_ENCOUNTER:
                            me->SetFacingToObject(halfus);
                            DoCastSelf(SPELL_NETHER_BLINDNESS);
                            break;
                        case NPC_SLATE_DRAGON_ENCOUNTER:
                            me->SetFacingToObject(halfus);
                            DoCastSelf(SPELL_STONE_TOUCH);
                            break;
                        case NPC_STORM_RIDER_ENCOUNTER:
                            me->SetFacingToObject(halfus);
                            DoCastSelf(SPELL_CYCLONE_WINDS);
                            DoCast(halfus, SPELL_CYCLONE_WINDS_HALFUS, true);
                            break;
                        case NPC_TIME_WARDEN_ENCOUNTER:
                            me->SetFacingToObject(protoBehemoth);
                            DoCastSelf(SPELL_TIME_DILATION);
                            break;
                        case NPC_ORPHANED_EMERALD_WHELP:
                            me->SetFacingToObject(protoBehemoth);
                            DoCastSelf(SPELL_ATROPHIC_POISON);
                            break;
                        default:
                            break;
                    }
                    _events.ScheduleEvent(EVENT_BIND_TO_HALFUS_WILL, 2s);
                    break;
                }
                case EVENT_BIND_TO_HALFUS_WILL:
                    DoCastSelf(SPELL_BIND_WILL);
                    _events.ScheduleEvent(EVENT_ENGAGE_WITH_PLAYERS, 1s);
                    break;
                case EVENT_ENGAGE_WITH_PLAYERS:
                    me->SetReactState(REACT_AGGRESSIVE);
                    if (!me->IsInCombat())
                        if (Unit* target = me->SelectNearestTarget(100.0f))
                            AttackStart(target);
                    break;
                default:
                    break;
            }
        }

        if (me->GetVictim())
            DoMeleeAttackIfReady();
    }

private:
    bool IsUnresponsive() const
    {
        uint8 activeDragonFlags = GetActiveDragonFlags(_instance);
        switch (me->GetEntry())
        {
            case NPC_SLATE_DRAGON:
                return !(activeDragonFlags & DRAGON_FLAG_SLATE_DRAGON);
            case NPC_NETHER_SCION:
                return !(activeDragonFlags & DRAGON_FLAG_NETHER_SCION);
            case NPC_STORM_RIDER:
                return !(activeDragonFlags & DRAGON_FLAG_STORM_RIDER);
            case NPC_TIME_WARDEN:
                return !(activeDragonFlags & DRAGON_FLAG_TIME_WARDEN);
            case NPC_ORPHANED_EMERALD_WHELP:
                return !(activeDragonFlags & DRAGON_FLAG_EMERALD_WHELPS);
            default:
                return false;
        }
    }

    EventMap _events;
    InstanceScript* _instance;
    bool _despawnForLockout;
};

struct go_halfus_whelp_cage : public GameObjectAI
{
    go_halfus_whelp_cage(GameObject* go) : GameObjectAI(go) { }

    bool GossipHello(Player* /*player*/, bool /*reportUse*/) override
    {
        if (me->HasGameObjectFlag(GO_FLAG_NOT_SELECTABLE))
            return true;

        me->SetGameObjectFlag(GO_FLAG_NOT_SELECTABLE);

        // There is no event linked to releasing the whelps, so they are found by a grid search.
        std::list<Creature*> whelps;
        me->GetCreatureListWithEntryInGrid(whelps, NPC_ORPHANED_EMERALD_WHELP, 20.0f);
        for (Creature* whelp : whelps)
            if (whelp->IsAlive() && whelp->IsAIEnabled)
                whelp->AI()->DoAction(ACTION_DRAGON_FREED);

        me->UseDoorOrButton();
        return true;
    }
};

// 84246 - Bind Will: Halfus binds the dragon (83432, faction 16).
class spell_halfus_bind_will : public SpellScript
{
    PrepareSpellScript(spell_halfus_bind_will);

    void HandleHit(SpellEffIndex effIndex)
    {
        Unit* caster = GetCaster();
        Unit* target = GetHitUnit();
        if (!caster || !target)
            return;

        target->CastSpell(caster, uint32(GetSpellInfo()->Effects[effIndex].CalcValue()), true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_halfus_bind_will::HandleHit, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 83603 - Stone Touch: Halfus is paralysed every 35 s.
class spell_halfus_stone_touch : public AuraScript
{
    PrepareAuraScript(spell_halfus_stone_touch);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_PARALYSIS });
    }

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        if (Unit* target = GetTarget())
            target->CastSpell(target, SPELL_PARALYSIS, true);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_halfus_stone_touch::HandlePeriodic, EFFECT_0,
            SPELL_AURA_PERIODIC_DUMMY);
    }
};
}

void AddSC_boss_halfus_wyrmbreaker()
{
    using namespace BastionOfTwilight;
    using namespace BastionOfTwilight::HalfusWyrmbreaker;
    RegisterBastionOfTwilightCreatureAI(boss_halfus_wyrmbreaker);
    RegisterBastionOfTwilightCreatureAI(npc_halfus_proto_behemoth);
    RegisterBastionOfTwilightCreatureAI(npc_halfus_enslaved_dragon);
    RegisterGameObjectAI(go_halfus_whelp_cage);
    RegisterSpellScript(spell_halfus_bind_will);
    RegisterSpellScript(spell_halfus_stone_touch);
}
