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
 * Temple of the Jade Serpent (map 960): Lorewalker Stonestep and the Scrollkeeper's Sanctum.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/TempleOfTheJadeSerpent/boss_lorewalker_stonestep.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   boss_lorewalker_stonestep  56843          npc_strife_peril       59051 Strife, 59726 Peril
 *   npc_corrupted_scroll       57080          npc_nodding_tiger      59544
 *   npc_sun                    56915          npc_golden_beetle      59545
 *   npc_zao                    58826          npc_jiang_xiang        59547, 65317
 *   npc_haunting_sha           58856          npc_songbird_queen     59553
 *   spell_tjs_intensity        113316         npc_talking_fish       59546
 *
 * The instance script starts the story when the Corrupted Scroll dies and picks one of the two tales: the five suns
 * and Zao Sunseeker, or the trial of Strife and Peril. The Lorewalker tells it, and resets it when the group wipes.
 *
 * DC deltas vs LoA:
 *   * The encounter is IN_PROGRESS while the tale runs; the Lorewalker's wipe check hands the reset to the instance
 *     (despawn, scroll back) and walks home. If his AI is created again mid-tale, he goes on checking for a wipe.
 *   * The intro starts when a player comes within 60 yards in line of sight (LoA: anywhere in sight).
 *   * Zao turns when the five Haunting Shas the instance sends reach him (LoA let them hit him; he cannot be
 *     attacked before he turns), or at the latest when he speaks his aggro line. The Lorewalker then says his
 *     line about it (group 8, unused by LoA). Zao's kill credits the encounter's DungeonEncounter creature, Strife.
 *   * Zao shoots one random sun every 3 seconds (LoA cast at every sun in a loop; only the first cast got through).
 *   * Strife and Peril: a creature that is not a player's own unit cannot wear them down (LoA: any non-pet
 *     creature, player guardians included). Both keep their loot (only Strife has a loot table); LoA's rule that
 *     the first one to die drops nothing, and its currency reward, are not ported.
 *   * The suns join the fight with the group when they wake (the rays need a target list).
 *   * Corrupted Scroll: Sha Burning (111588) is not cast, its transform entry 54295 does not exist here.
 *   * No challenge mode credit (126948).
 */

#include "Containers.h"
#include "CreatureScript.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "TemporarySummon.h"
#include "temple_of_the_jade_serpent.h"
#include <list>
#include <utility>
#include <vector>

namespace TempleOfTheJadeSerpent::Lorewalker
{
enum LorewalkerTexts
{
    SAY_INTRO_0                     = 0,
    SAY_INTRO_1                     = 1,
    SAY_INTRO_2                     = 2,
    SAY_INTRO_3                     = 3,
    SAY_SUNS_0                      = 4,
    SAY_SUNS_1                      = 5,
    SAY_SUNS_2                      = 6,
    SAY_SUNS_3                      = 7,
    SAY_ZAO_CORRUPTED               = 8,
    SAY_TRIAL_0                     = 9,
    SAY_TRIAL_1                     = 10,
    SAY_TRIAL_2                     = 11,
    SAY_TRIAL_3                     = 12,
    SAY_TRIAL_4                     = 13
};

enum OtherTexts
{
    SAY_ZAO_INTRO                   = 0,
    SAY_ZAO_AGGRO                   = 1,

    SAY_FISH_0                      = 0,
    SAY_FISH_1                      = 1,
    SAY_FISH_2                      = 2,
    SAY_FISH_3                      = 3
};

enum Spells
{
    // Sun
    SPELL_SUN                       = 107349,
    SPELL_GROW                      = 104921,
    SPELL_SUNFIRE_RAYS              = 107223,

    // Zao Sunseeker
    SPELL_SHOOT_SUN                 = 112084,
    SPELL_HELLFIRE_ARROWS           = 113017,

    // Haunting Sha
    SPELL_HAUNTING_GAZE             = 114646,

    // Strife and Peril
    SPELL_AGONY                     = 114571,
    SPELL_SHA_CORRUPTION_TRIAL      = 115086,
    SPELL_INTENSITY_AURA            = 113316,
    SPELL_INTENSITY                 = 113315,
    SPELL_ULTIMATE_POWER            = 113309,
    SPELL_DISSIPATION               = 113379,

    // Library trash
    SPELL_CLAW                      = 31289,
    SPELL_SERRATED_SLASH            = 128051,
    SPELL_SHROUD_OF_GOLD            = 88023,
    SPELL_SLOW                      = 31589,
    SPELL_AERIALISTS_KICK           = 114805,
    SPELL_THROW_TORCH               = 114803,
    SPELL_SONGBIRD_SERENADE         = 114826,
    SPELL_BUBBLE_SPRAY              = 114811,

    // Corrupted Scroll
    SPELL_FLOOR_SCROLL              = 107350,
    SPELL_JADE_ENERGY               = 111452,
    SPELL_SHA_EXPLOSION             = 111579,
    SPELL_DEATH                     = 98391
};

enum Events
{
    // Lorewalker
    EVENT_INTRO_0                   = 1,
    EVENT_INTRO_1,
    EVENT_INTRO_2,
    EVENT_INTRO_3,
    EVENT_SUNS_0,
    EVENT_SUNS_1,
    EVENT_SUNS_2,
    EVENT_SUNS_3,
    EVENT_SUNS_4,
    EVENT_TRIAL_0,
    EVENT_TRIAL_1,
    EVENT_TRIAL_2,
    EVENT_TRIAL_3,
    EVENT_TRIAL_4,
    EVENT_CHECK_WIPE,

    // Creatures
    EVENT_SUNFIRE_RAYS,
    EVENT_ZAO_ENTER_COMBAT,
    EVENT_ZAO_AGGRO,
    EVENT_ZAO_ATTACK,
    EVENT_HAUNTING_GAZE,
    EVENT_AGONY,
    EVENT_CLAW,
    EVENT_SERRATED_SLASH,
    EVENT_SHROUD_OF_GOLD,
    EVENT_SLOW,
    EVENT_AERIALISTS_KICK,
    EVENT_THROW_TORCH,
    EVENT_SONGBIRD_SERENADE,
    EVENT_BUBBLE_SPRAY,
    EVENT_FISH_TALK_1,
    EVENT_FISH_TALK_2,
    EVENT_FISH_TALK_3
};

enum Points
{
    POINT_STORY_1                   = 1,
    POINT_STORY_2                   = 2,
    POINT_ZAO                       = 3
};

Position const StoryPoint1 = { 838.033f, -2480.518f, 176.744f, 0.0f };
Position const StoryPoint2 = { 834.643f, -2490.361f, 179.897f, 0.0f };
float const StoryFacing = 1.239f;

void CreditRestoreJadePurity(Map* map)
{
    map->DoForAllPlayers([](Player* player)
    {
        if (player->GetQuestStatus(QUEST_RESTORE_JADE_PURITY) == QUEST_STATUS_INCOMPLETE)
            player->KilledMonsterCredit(CREDIT_LOREWALKER_STONESTEP);
    });
}

struct boss_lorewalker_stonestep : public BossAI
{
    boss_lorewalker_stonestep(Creature* creature) : BossAI(creature, DATA_LOREWALKER) { }

    void InitializeAI() override
    {
        me->SetReactState(REACT_PASSIVE);

        switch (instance->GetBossState(DATA_LOREWALKER))
        {
            case DONE:
                _introDone = true;
                DoCastSelf(SPELL_MEDITATION, true);
                break;
            case IN_PROGRESS:
                // Created again in the middle of a tale: keep watching for a wipe.
                _introDone = true;
                events.ScheduleEvent(EVENT_CHECK_WIPE, 1s);
                break;
            default:
                _Reset();
                me->GetMotionMaster()->MoveTargetedHome();
                break;
        }
    }

    void Reset() override { }

    void MoveInLineOfSight(Unit* who) override
    {
        if (_introDone || !who->IsPlayer() || who->ToPlayer()->IsGameMaster())
            return;

        if (!me->IsWithinDistInMap(who, 60.0f) || !me->IsWithinLOSInMap(who))
            return;

        _introDone = true;
        events.ScheduleEvent(EVENT_INTRO_0, 500ms);
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_LOREWALKER_SUNS:
                _introDone = true;
                events.Reset();
                events.ScheduleEvent(EVENT_SUNS_0, 500ms);
                break;
            case ACTION_LOREWALKER_TRIAL:
                _introDone = true;
                events.Reset();
                events.ScheduleEvent(EVENT_TRIAL_0, 500ms);
                break;
            case ACTION_LOREWALKER_DONE:
                events.Reset();
                summons.DespawnAll();
                if (!me->HasAura(SPELL_MEDITATION))
                    DoCastSelf(SPELL_MEDITATION, true);
                break;
            case ACTION_LOREWALKER_RESET:
                events.Reset();
                me->RemoveAurasDueToSpell(SPELL_MEDITATION);
                _Reset();
                me->GetMotionMaster()->MoveTargetedHome();
                break;
            default:
                break;
        }
    }

    void JustReachedHome() override
    {
        _JustReachedHome();
        if (instance->GetBossState(DATA_LOREWALKER) != IN_PROGRESS)
            DoCastSelf(SPELL_ROOT_SELF, true);
    }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);

        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_INTRO_0:
                    Talk(SAY_INTRO_0);
                    events.ScheduleEvent(EVENT_INTRO_1, 8019ms);
                    break;
                case EVENT_INTRO_1:
                    Talk(SAY_INTRO_1);
                    events.ScheduleEvent(EVENT_INTRO_2, 16162ms);
                    break;
                case EVENT_INTRO_2:
                    Talk(SAY_INTRO_2);
                    events.ScheduleEvent(EVENT_INTRO_3, 9578ms);
                    break;
                case EVENT_INTRO_3:
                    Talk(SAY_INTRO_3);
                    break;
                case EVENT_SUNS_0:
                    me->RemoveAurasDueToSpell(SPELL_ROOT_SELF);
                    Talk(SAY_SUNS_0);
                    events.ScheduleEvent(EVENT_SUNS_1, 9641ms);
                    break;
                case EVENT_SUNS_1:
                    Talk(SAY_SUNS_1);
                    me->GetMotionMaster()->MovePoint(POINT_STORY_1, StoryPoint1);
                    events.ScheduleEvent(EVENT_SUNS_2, 12220ms);
                    break;
                case EVENT_SUNS_2:
                    Talk(SAY_SUNS_2);
                    me->GetMotionMaster()->MovePoint(POINT_STORY_2, StoryPoint2);
                    events.ScheduleEvent(EVENT_SUNS_3, 8280ms);
                    break;
                case EVENT_SUNS_3:
                    me->SetFacingTo(StoryFacing);
                    instance->SetData(DATA_SUN_EVENT, DONE);
                    if (Creature* zao = instance->GetCreature(DATA_ZAO))
                        if (zao->IsAIEnabled)
                            zao->AI()->DoAction(ACTION_ZAO_TALK);
                    events.ScheduleEvent(EVENT_SUNS_4, 4214ms);
                    break;
                case EVENT_SUNS_4:
                    DoCastSelf(SPELL_MEDITATION, true);
                    Talk(SAY_SUNS_3);
                    events.ScheduleEvent(EVENT_CHECK_WIPE, 1s);
                    break;
                case EVENT_TRIAL_0:
                    me->RemoveAurasDueToSpell(SPELL_ROOT_SELF);
                    Talk(SAY_TRIAL_0);
                    events.ScheduleEvent(EVENT_TRIAL_1, 8790ms);
                    break;
                case EVENT_TRIAL_1:
                    Talk(SAY_TRIAL_1);
                    me->GetMotionMaster()->MovePoint(POINT_STORY_1, StoryPoint1);
                    events.ScheduleEvent(EVENT_TRIAL_2, 10780ms);
                    break;
                case EVENT_TRIAL_2:
                    Talk(SAY_TRIAL_2);
                    me->GetMotionMaster()->MovePoint(POINT_STORY_2, StoryPoint2);
                    events.ScheduleEvent(EVENT_TRIAL_3, 9790ms);
                    break;
                case EVENT_TRIAL_3:
                    Talk(SAY_TRIAL_3);
                    me->SetFacingTo(StoryFacing);
                    StartTrial();
                    events.ScheduleEvent(EVENT_TRIAL_4, 6480ms);
                    break;
                case EVENT_TRIAL_4:
                    DoCastSelf(SPELL_MEDITATION, true);
                    Talk(SAY_TRIAL_4);
                    events.ScheduleEvent(EVENT_CHECK_WIPE, 1s);
                    break;
                case EVENT_CHECK_WIPE:
                    if (IsWipe())
                        instance->SetData(DATA_LOREWALKER_WIPE, 1);
                    else
                        events.ScheduleEvent(EVENT_CHECK_WIPE, 1s);
                    break;
                default:
                    break;
            }
        }
    }

private:
    // Strife and Peril wake up; Osong takes on Peril.
    void StartTrial()
    {
        if (Creature* peril = instance->GetCreature(DATA_PERIL))
        {
            WakeTrial(peril);
            if (Creature* osong = me->SummonCreature(NPC_OSONG, OsongSpawnPosition))
                if (osong->IsAIEnabled)
                    osong->AI()->AttackStart(peril);
        }

        if (Creature* strife = instance->GetCreature(DATA_STRIFE))
            WakeTrial(strife);
    }

    void WakeTrial(Creature* trial)
    {
        if (!trial->IsAlive())
            return;

        trial->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_DISABLE_MOVE);
        trial->SetImmuneToPC(false);
        trial->SetReactState(REACT_AGGRESSIVE);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, trial);

        // Only movement makes a creature look around: a group that stands still at the scroll would not be noticed.
        if (trial->IsAIEnabled)
            trial->AI()->DoZoneInCombat();
    }

    bool IsWipe()
    {
        bool wipe = true;
        me->GetMap()->DoForAllPlayers([&wipe](Player* player)
        {
            if (player->IsAlive() && !player->IsGameMaster())
                wipe = false;
        });
        return wipe;
    }

    bool _introDone = false;
};

struct npc_sun : public ScriptedAI
{
    npc_sun(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _events.Reset();
        me->SetReactState(REACT_PASSIVE);
        me->AddUnitState(UNIT_STATE_ROOT);
        me->SetDisableGravity(true);
        me->SetOrientation(StoryFacing);
        DoCastSelf(SPELL_SUN, true);
        DoCastSelf(SPELL_GROW, true);
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_SUN_ACTIVATE)
            return;

        me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        DoZoneInCombat();
        _events.ScheduleEvent(EVENT_SUNFIRE_RAYS, 2s);
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        if (_events.ExecuteEvent() == EVENT_SUNFIRE_RAYS)
        {
            if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 0.0f, true))
                me->CastSpell(target, SPELL_SUNFIRE_RAYS, true);

            _events.ScheduleEvent(EVENT_SUNFIRE_RAYS, 2s, 5s);
        }
    }

private:
    EventMap _events;
};

struct npc_zao : public ScriptedAI
{
    npc_zao(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()) { }

    void Reset() override
    {
        _events.Reset();
        me->AddUnitState(UNIT_STATE_ROOT);
        if (_corrupted)
        {
            DoCastSelf(SPELL_SHA_CORRUPTION_2, true);
            _events.ScheduleEvent(EVENT_ZAO_ATTACK, 3s);
        }
        else
            me->SetReactState(REACT_PASSIVE);
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_ZAO_TALK:
                Talk(SAY_ZAO_INTRO);
                _events.ScheduleEvent(EVENT_ZAO_ATTACK, 1s);
                break;
            case ACTION_ZAO_COMBAT:
                _events.Reset();
                _events.ScheduleEvent(EVENT_ZAO_ENTER_COMBAT, 1s);
                break;
            case ACTION_ZAO_CORRUPT:
                Corrupt();
                break;
            default:
                break;
        }
    }

    void JustDied(Unit* /*killer*/) override
    {
        _instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        CreditRestoreJadePurity(me->GetMap());

        // The encounter's DungeonEncounter credit is Strife; Zao ends the other tale.
        me->GetMap()->UpdateEncounterState(ENCOUNTER_CREDIT_KILL_CREATURE, NPC_STRIFE, me);
        _instance->SetData(DATA_ZAO_DIED, 1);
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_ZAO_ENTER_COMBAT:
                    _events.ScheduleEvent(EVENT_ZAO_AGGRO, 5500ms);
                    break;
                case EVENT_ZAO_AGGRO:
                    Talk(SAY_ZAO_AGGRO);
                    Corrupt();
                    _events.ScheduleEvent(EVENT_ZAO_ATTACK, 5s);
                    break;
                case EVENT_ZAO_ATTACK:
                    if (_corrupted)
                    {
                        if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 0.0f, true))
                            me->CastSpell(target, SPELL_HELLFIRE_ARROWS, true);
                    }
                    else if (Creature* sun = SelectSun())
                        DoCast(sun, SPELL_SHOOT_SUN);
                    _events.ScheduleEvent(EVENT_ZAO_ATTACK, 3s);
                    break;
                default:
                    break;
            }
        }

        if (_corrupted && UpdateVictim())
            DoMeleeAttackIfReady();
    }

private:
    void Corrupt()
    {
        if (_corrupted || !me->IsAlive())
            return;

        _corrupted = true;
        me->SetFaction(14);
        me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        me->SetReactState(REACT_AGGRESSIVE);
        DoCastSelf(SPELL_SHA_CORRUPTION_2, true);
        _instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        DoZoneInCombat();

        if (Creature* lorewalker = _instance->GetCreature(DATA_LOREWALKER))
            if (lorewalker->IsAIEnabled)
                lorewalker->AI()->Talk(SAY_ZAO_CORRUPTED);
    }

    Creature* SelectSun()
    {
        std::list<Creature*> suns;
        me->GetCreatureListWithEntryInGrid(suns, NPC_SUN, 100.0f);
        suns.remove_if([](Creature* sun)
        {
            return !sun->IsAlive() || sun->HasUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        });

        return suns.empty() ? nullptr : Acore::Containers::SelectRandomContainerElement(suns);
    }

    InstanceScript* _instance;
    EventMap _events;
    bool _corrupted = false;
};

struct npc_haunting_sha : public ScriptedAI
{
    npc_haunting_sha(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()) { }

    // Released from a dead sun: it fights the group.
    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoZoneInCombat();
        if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 0.0f, true))
            AttackStart(target);
    }

    // Sent by the instance once the five shas of the suns are dead: it flies into Zao and possesses him.
    void DoAction(int32 action) override
    {
        if (action != ACTION_HAUNT_ZAO)
            return;

        Creature* zao = _instance->GetCreature(DATA_ZAO);
        if (!zao || !zao->IsAlive())
        {
            me->DespawnOrUnsummon();
            return;
        }

        _corruptor = true;
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        me->SetImmuneToAll(true);
        me->GetMotionMaster()->MovePoint(POINT_ZAO, zao->GetPosition());
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE || id != POINT_ZAO)
            return;

        if (Creature* zao = _instance->GetCreature(DATA_ZAO))
            if (zao->IsAIEnabled)
                zao->AI()->DoAction(ACTION_ZAO_CORRUPT);

        me->DespawnOrUnsummon();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _events.ScheduleEvent(EVENT_HAUNTING_GAZE, 1s);
    }

    void JustDied(Unit* /*killer*/) override
    {
        if (!_corruptor)
            _instance->SetData(DATA_HAUNTING_SHA_DIED, 1);
    }

    void UpdateAI(uint32 diff) override
    {
        if (_corruptor || !UpdateVictim())
            return;

        _events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (_events.ExecuteEvent() == EVENT_HAUNTING_GAZE)
        {
            DoCastVictim(SPELL_HAUNTING_GAZE);
            _events.ScheduleEvent(EVENT_HAUNTING_GAZE, 2s);
        }

        DoMeleeAttackIfReady();
    }

private:
    InstanceScript* _instance;
    EventMap _events;
    bool _corruptor = false;
};

struct npc_strife_peril : public ScriptedAI
{
    npc_strife_peril(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()) { }

    void Reset() override
    {
        _events.Reset();
        _inFight = false;
        me->SetFaction(14);
        DoCastSelf(SPELL_SHA_CORRUPTION_TRIAL, true);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damagetype*/,
        SpellSchoolMask /*damageSchoolMask*/) override
    {
        if (!attacker)
            return;

        // Osong keeps Peril busy but cannot wear it down: only the first blow at full health lands.
        if (!attacker->GetCharmerOrOwnerPlayerOrPlayerItself())
        {
            if (me->GetHealth() < me->GetMaxHealth() || damage >= me->GetHealth())
                damage = 0;
            return;
        }

        StartIntensity(true);
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_TRIAL_IN_COMBAT)
            StartIntensity(false);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _events.ScheduleEvent(EVENT_AGONY, 1s);
    }

    void JustDied(Unit* /*killer*/) override
    {
        me->RemoveAurasDueToSpell(SPELL_INTENSITY_AURA);
        _instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        CreditRestoreJadePurity(me->GetMap());
        _instance->SetData(DATA_TRIAL_DIED, 1);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (_events.ExecuteEvent() == EVENT_AGONY)
        {
            DoCastVictim(SPELL_AGONY);
            _events.ScheduleEvent(EVENT_AGONY, 2s);
        }

        DoMeleeAttackIfReady();
    }

private:
    // Strife feeds on conflict: the first player blow on either of them starts Intensity on both.
    void StartIntensity(bool notifyPartner)
    {
        if (_inFight || me->HasAura(SPELL_INTENSITY_AURA))
            return;

        _inFight = true;
        DoCastSelf(SPELL_INTENSITY_AURA, true);

        if (!notifyPartner)
            return;

        if (Creature* partner = _instance->GetCreature(me->GetEntry() == NPC_STRIFE ? DATA_PERIL : DATA_STRIFE))
            if (partner->IsAIEnabled)
                partner->AI()->DoAction(ACTION_TRIAL_IN_COMBAT);
    }

    InstanceScript* _instance;
    EventMap _events;
    bool _inFight = false;
};

// Library trash: one or a few spells at the current victim on fixed timers.
struct npc_tjs_library_trash : public ScriptedAI
{
    struct TrashSpell
    {
        uint32 EventId;
        uint32 SpellId;
        Milliseconds First;
        Milliseconds Repeat;
        bool AtSelf;
    };

    npc_tjs_library_trash(Creature* creature, std::vector<TrashSpell> spells) : ScriptedAI(creature),
        _spells(std::move(spells)) { }

    void Reset() override
    {
        _events.Reset();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        for (TrashSpell const& spell : _spells)
            _events.ScheduleEvent(spell.EventId, spell.First);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = _events.ExecuteEvent())
        {
            ExecuteTrashEvent(eventId);
            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

protected:
    virtual void ExecuteTrashEvent(uint32 eventId)
    {
        for (TrashSpell const& spell : _spells)
        {
            if (spell.EventId != eventId)
                continue;

            if (spell.AtSelf)
                DoCastSelf(spell.SpellId);
            else
                DoCastVictim(spell.SpellId);

            _events.ScheduleEvent(spell.EventId, spell.Repeat);
            return;
        }
    }

    EventMap _events;

private:
    std::vector<TrashSpell> _spells;
};

struct npc_nodding_tiger : public npc_tjs_library_trash
{
    npc_nodding_tiger(Creature* creature) : npc_tjs_library_trash(creature,
        { { EVENT_CLAW, SPELL_CLAW, 2s, 3s, false } }) { }
};

struct npc_golden_beetle : public npc_tjs_library_trash
{
    npc_golden_beetle(Creature* creature) : npc_tjs_library_trash(creature,
        {
            { EVENT_SERRATED_SLASH, SPELL_SERRATED_SLASH, 2s, 10s, false },
            { EVENT_SHROUD_OF_GOLD, SPELL_SHROUD_OF_GOLD, 4s, 5s, true },
            { EVENT_SLOW, SPELL_SLOW, 6s, 15s, false }
        }) { }
};

struct npc_jiang_xiang : public npc_tjs_library_trash
{
    npc_jiang_xiang(Creature* creature) : npc_tjs_library_trash(creature,
        {
            { EVENT_AERIALISTS_KICK, SPELL_AERIALISTS_KICK, 2s, 10s, false },
            { EVENT_THROW_TORCH, SPELL_THROW_TORCH, 4s, 5s, false }
        }) { }
};

struct npc_songbird_queen : public npc_tjs_library_trash
{
    npc_songbird_queen(Creature* creature) : npc_tjs_library_trash(creature,
        { { EVENT_SONGBIRD_SERENADE, SPELL_SONGBIRD_SERENADE, 2s, 10s, false } }) { }
};

struct npc_talking_fish : public npc_tjs_library_trash
{
    npc_talking_fish(Creature* creature) : npc_tjs_library_trash(creature,
        { { EVENT_BUBBLE_SPRAY, SPELL_BUBBLE_SPRAY, 2s, 10s, false } }) { }

    void JustEngagedWith(Unit* who) override
    {
        npc_tjs_library_trash::JustEngagedWith(who);
        Talk(SAY_FISH_0);
        _events.ScheduleEvent(EVENT_FISH_TALK_1, 3s);
    }

protected:
    void ExecuteTrashEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_FISH_TALK_1:
                Talk(SAY_FISH_1);
                _events.ScheduleEvent(EVENT_FISH_TALK_2, 3500ms);
                break;
            case EVENT_FISH_TALK_2:
                Talk(SAY_FISH_2);
                _events.ScheduleEvent(EVENT_FISH_TALK_3, 3s);
                break;
            case EVENT_FISH_TALK_3:
                Talk(SAY_FISH_3);
                break;
            default:
                npc_tjs_library_trash::ExecuteTrashEvent(eventId);
                break;
        }
    }
};

struct npc_corrupted_scroll : public ScriptedAI
{
    npc_corrupted_scroll(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetRegeneratingHealth(false);
        DoCastSelf(SPELL_FLOOR_SCROLL, true);
        DoCastSelf(SPELL_JADE_ENERGY, true);
        DoCastSelf(SPELL_GROW, true);
    }

    void JustDied(Unit* /*killer*/) override
    {
        // The instance script starts the tale on this death.
        me->RemoveAllAuras();
        DoCastSelf(SPELL_SHA_EXPLOSION, true);
        DoCastSelf(SPELL_DEATH, true);
    }

    void UpdateAI(uint32 /*diff*/) override
    {
        UpdateVictim();
    }
};

// 113316 - Intensity: a stack for each moment of conflict, Ultimate Power at ten, decay in peace.
class spell_tjs_intensity : public AuraScript
{
    PrepareAuraScript(spell_tjs_intensity);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_INTENSITY, SPELL_ULTIMATE_POWER, SPELL_DISSIPATION });
    }

    bool CheckProc(ProcEventInfo& eventInfo)
    {
        if (!_canProc)
            return false;

        Unit* owner = eventInfo.GetActionTarget();
        if (owner && owner->HasAura(SPELL_ULTIMATE_POWER))
            return false;

        Unit* actor = eventInfo.GetActor();
        return actor && actor->IsPlayer();
    }

    void HandleProc(AuraEffect const* /*aurEff*/, ProcEventInfo& /*eventInfo*/)
    {
        Unit* owner = GetTarget();
        if (Aura* intensity = owner->GetAura(SPELL_INTENSITY))
        {
            _stacks = intensity->GetStackAmount();
            if (_stacks >= 10)
            {
                owner->RemoveAurasDueToSpell(SPELL_INTENSITY);
                owner->CastSpell(owner, SPELL_ULTIMATE_POWER, true);
            }
        }

        owner->RemoveAurasDueToSpell(SPELL_DISSIPATION);
        _canProc = false;
    }

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        PreventDefaultAction();

        if (_canProc)
        {
            Unit* owner = GetTarget();
            if (Aura* intensity = owner->GetAura(SPELL_INTENSITY))
            {
                if (_stacks <= _prevStacks)
                {
                    intensity->ModStackAmount(-1);
                    if (_stacks)
                        --_stacks;
                    if (_prevStacks)
                        --_prevStacks;
                }
                else
                    _prevStacks = intensity->GetStackAmount();
            }
            else if (!owner->HasAura(SPELL_ULTIMATE_POWER))
                owner->CastSpell(owner, SPELL_DISSIPATION, true);
        }

        _canProc = true;
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Unit* owner = GetTarget();
        owner->RemoveAurasDueToSpell(SPELL_INTENSITY);
        owner->RemoveAurasDueToSpell(SPELL_DISSIPATION);
        owner->RemoveAurasDueToSpell(SPELL_ULTIMATE_POWER);
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(spell_tjs_intensity::CheckProc);
        OnEffectProc += AuraEffectProcFn(spell_tjs_intensity::HandleProc, EFFECT_0, SPELL_AURA_PROC_TRIGGER_SPELL);
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_tjs_intensity::HandlePeriodic, EFFECT_1,
            SPELL_AURA_PERIODIC_DUMMY);
        AfterEffectRemove += AuraEffectRemoveFn(spell_tjs_intensity::HandleRemove, EFFECT_1, SPELL_AURA_PERIODIC_DUMMY,
            AURA_EFFECT_HANDLE_REAL);
    }

    bool _canProc = true;
    uint8 _stacks = 0;
    uint8 _prevStacks = 0;
};
}

void AddSC_boss_lorewalker_stonestep()
{
    using namespace TempleOfTheJadeSerpent;
    using namespace TempleOfTheJadeSerpent::Lorewalker;
    RegisterTJSCreatureAI(boss_lorewalker_stonestep);
    RegisterTJSCreatureAI(npc_sun);
    RegisterTJSCreatureAI(npc_zao);
    RegisterTJSCreatureAI(npc_haunting_sha);
    RegisterTJSCreatureAI(npc_strife_peril);
    RegisterTJSCreatureAI(npc_nodding_tiger);
    RegisterTJSCreatureAI(npc_golden_beetle);
    RegisterTJSCreatureAI(npc_jiang_xiang);
    RegisterTJSCreatureAI(npc_songbird_queen);
    RegisterTJSCreatureAI(npc_talking_fish);
    RegisterTJSCreatureAI(npc_corrupted_scroll);
    RegisterSpellScript(spell_tjs_intensity);
}
