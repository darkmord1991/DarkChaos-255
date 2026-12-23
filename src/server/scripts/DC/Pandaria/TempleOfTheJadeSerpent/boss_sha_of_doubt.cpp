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
 * Temple of the Jade Serpent (map 960): the Sha of Doubt.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/TempleOfTheJadeSerpent/boss_sha_of_doubt.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   boss_sha_of_doubt          56439
 *   npc_figment_of_doubt       56792
 *   spell_sod_release_doubt    106112
 *
 * DC deltas vs LoA:
 *   * The doors are the instance's door data (LoA opened and closed the Sha's door from this script). The Sha cannot
 *     be attacked or selected until Liu is defeated; the instance lifts that when she dies.
 *   * Bounds of Reality ends when no living Figment of Doubt is left near the Sha (checked every second and on each
 *     figment death; LoA counted every player of the map, so a player without a figment kept the Sha immune).
 *     Only living players within 100 yards make a figment, and their cast is triggered.
 *   * Touch of Nothingness is added to a random player (the spell's own area targeting would hit any unit
 *     around the Sha, the Sha included). The reset line is said after an evade, not at spawn.
 *   * A figment copies its player's looks (Figment of Doubt clone aura) and weapons, starts on that player and
 *     fades when it has nobody left to fight. Its role spells follow the player's talents (tank, healer, else
 *     damage). LoA's Untamed Fury (23719) event is never scheduled there, so it is not used here.
 *   * Not ported: Lin Da-Gu (72726) and its Noodles / Dash of Spice area triggers (147143, 147152), and the Seed of
 *     Doubt achievement aura (123916). No challenge mode code.
 */

#include "CreatureScript.h"
#include "InstanceScript.h"
#include "Item.h"
#include "Map.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "TemporarySummon.h"
#include "temple_of_the_jade_serpent.h"
#include <cmath>
#include <list>

namespace TempleOfTheJadeSerpent::ShaOfDoubt
{
enum Texts
{
    SAY_AGGRO                       = 0,
    SAY_DEATH                       = 1,
    SAY_BOUNDS_OF_REALITY           = 2,
    SAY_RESET                       = 3,
    SAY_KILL                        = 4
};

enum Spells
{
    // Sha of Doubt
    SPELL_WITHER_WILL               = 106736,
    SPELL_TOUCH_OF_NOTHINGNESS      = 106113,
    SPELL_BOUNDS_OF_REALITY         = 117665,
    SPELL_SUMMON_FIGMENT            = 106936,
    SPELL_INVISIBILITY_DETECTION    = 126839,

    // Figment of Doubt
    SPELL_FIGMENT_CLONE             = 106935,
    SPELL_SHADOWFORM                = 41408,
    SPELL_GROW                      = 104921,
    SPELL_DROWNED_STATE             = 117509,
    SPELL_DRAW_DOUBT                = 106290,
    SPELL_GATHERING_DOUBT           = 117570,
    SPELL_GATHERING_DOUBT_STACK     = 117571,
    SPELL_RELEASE_DOUBT             = 106112,
    SPELL_SIPHON_ESSENCE            = 40291,

    // The figment's role spells (stock spells, as in LoA)
    SPELL_PHANTOM_STRIKE            = 9806,
    SPELL_ARMOR_BUFF                = 34199,
    SPELL_FURY                      = 15494,
    SPELL_SANCTUARY                 = 69207,
    SPELL_STUN                      = 23454,
    SPELL_BLADE_SONG                = 38282,
    SPELL_GLIMPSE_OF_MADNESS        = 26108
};

enum Events
{
    EVENT_WITHER_WILL               = 1,
    EVENT_TOUCH_OF_NOTHINGNESS,
    EVENT_BOUNDS_OF_REALITY,
    EVENT_CHECK_FIGMENTS,
    EVENT_SUMMON_MINIONS,

    EVENT_GATHERING_DOUBT,
    EVENT_SIPHON_ESSENCE,
    EVENT_PHANTOM_STRIKE,
    EVENT_ARMOR_BUFF,
    EVENT_FURY,
    EVENT_SANCTUARY,
    EVENT_STUN,
    EVENT_BLADE_SONG,
    EVENT_GLIMPSE_OF_MADNESS
};

enum FigmentRoles
{
    FIGMENT_ROLE_DAMAGE             = 0,
    FIGMENT_ROLE_TANK               = 1,
    FIGMENT_ROLE_HEALER             = 2
};

uint8 const GatheringDoubtMaxStacks = 30;
uint8 const ReloadMinionCount = 2;
uint8 const CopiedWeaponCount = 3;
float const ShaCombatRadius = 53.0f;
float const FigmentRange = 100.0f;
float const MinionWalkDistance = 18.0f;

struct boss_sha_of_doubt : public BossAI
{
    boss_sha_of_doubt(Creature* creature) : BossAI(creature, DATA_SHA_OF_DOUBT) { }

    void InitializeAI() override
    {
        BossAI::InitializeAI();

        if (!me->IsAlive())
            return;

        // The Sha can only be fought once Liu is free; the instance lifts the flags when she dies.
        if (instance->GetBossState(DATA_LIU_FLAMEHEART) != DONE)
            me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
        else
            _initEvents.ScheduleEvent(EVENT_SUMMON_MINIONS, 1s);
    }

    void Reset() override
    {
        _Reset();
        me->SetReactState(REACT_DEFENSIVE);
        if (!me->HasAura(SPELL_INVISIBILITY_DETECTION))
            DoCastSelf(SPELL_INVISIBILITY_DETECTION, true);
    }

    void JustEngagedWith(Unit* who) override
    {
        _JustEngagedWith(who);
        Talk(SAY_AGGRO);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        events.ScheduleEvent(EVENT_TOUCH_OF_NOTHINGNESS, 1s);
        events.ScheduleEvent(EVENT_WITHER_WILL, 5s);
        events.ScheduleEvent(EVENT_BOUNDS_OF_REALITY, 8s, 12s);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            Talk(SAY_KILL);
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_FIGMENT_DIED && !HasLivingFigment())
            me->RemoveAurasDueToSpell(SPELL_BOUNDS_OF_REALITY);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        DespawnFigments();
        BossAI::EnterEvadeMode(why);
        if (me->IsAlive())
            Talk(SAY_RESET);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        Talk(SAY_DEATH);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        DespawnFigments();
    }

    void UpdateAI(uint32 diff) override
    {
        _initEvents.Update(diff);
        if (_initEvents.ExecuteEvent() == EVENT_SUMMON_MINIONS)
            SummonMinions();

        if (!UpdateVictim())
            return;

        if (me->GetExactDist2d(me->GetHomePosition()) > ShaCombatRadius)
        {
            EnterEvadeMode(EVADE_REASON_BOUNDARY);
            return;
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

        if (!me->HasAura(SPELL_BOUNDS_OF_REALITY))
            DoMeleeAttackIfReady();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_WITHER_WILL:
                if (!me->HasAura(SPELL_BOUNDS_OF_REALITY))
                {
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 0.0f, true))
                    {
                        DoCast(target, SPELL_WITHER_WILL);
                        DoCast(target, SPELL_WITHER_WILL, true);
                    }
                }
                events.ScheduleEvent(EVENT_WITHER_WILL, 4s, 7s);
                break;
            case EVENT_TOUCH_OF_NOTHINGNESS:
                if (!me->HasAura(SPELL_BOUNDS_OF_REALITY))
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 0.0f, true))
                        me->AddAura(SPELL_TOUCH_OF_NOTHINGNESS, target);
                events.ScheduleEvent(EVENT_TOUCH_OF_NOTHINGNESS, 30s);
                break;
            case EVENT_BOUNDS_OF_REALITY:
                Talk(SAY_BOUNDS_OF_REALITY);
                DoCastSelf(SPELL_BOUNDS_OF_REALITY, true);
                me->GetMap()->DoForAllPlayers([this](Player* player)
                {
                    if (player->IsAlive() && !player->IsGameMaster() && me->IsWithinDistInMap(player, FigmentRange))
                        player->CastSpell(player, SPELL_SUMMON_FIGMENT, true);
                });
                events.ScheduleEvent(EVENT_CHECK_FIGMENTS, 1s);
                events.ScheduleEvent(EVENT_BOUNDS_OF_REALITY, 60s);
                break;
            case EVENT_CHECK_FIGMENTS:
                if (!me->HasAura(SPELL_BOUNDS_OF_REALITY))
                    break;
                if (!HasLivingFigment())
                    me->RemoveAurasDueToSpell(SPELL_BOUNDS_OF_REALITY);
                else
                    events.ScheduleEvent(EVENT_CHECK_FIGMENTS, 1s);
                break;
            default:
                break;
        }
    }

private:
    bool HasLivingFigment()
    {
        std::list<Creature*> figments;
        me->GetCreatureListWithEntryInGrid(figments, NPC_FIGMENT_OF_DOUBT, FigmentRange);
        for (Creature* figment : figments)
            if (figment->IsAlive())
                return true;

        return false;
    }

    void DespawnFigments()
    {
        std::list<Creature*> figments;
        me->GetCreatureListWithEntryInGrid(figments, NPC_FIGMENT_OF_DOUBT, FigmentRange);
        for (Creature* figment : figments)
            figment->DespawnOrUnsummon();
    }

    // After a reload with Liu defeated, two Minions of Doubt step out of the hall again (LoA).
    void SummonMinions()
    {
        for (uint8 i = 0; i < ReloadMinionCount; ++i)
        {
            Position const& pos = ShaSummonPosition[i];
            TempSummon* minion = me->GetMap()->SummonCreature(NPC_MINION_OF_DOUBT, pos);
            if (!minion)
                continue;

            float const x = pos.GetPositionX() + MinionWalkDistance * std::cos(pos.GetOrientation());
            float const y = pos.GetPositionY() + MinionWalkDistance * std::sin(pos.GetOrientation());
            minion->GetMotionMaster()->MovePoint(0, x, y, pos.GetPositionZ());
        }
    }

    EventMap _initEvents;
};

struct npc_figment_of_doubt : public ScriptedAI
{
    npc_figment_of_doubt(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()) { }

    void IsSummonedBy(WorldObject* summoner) override
    {
        DoCastSelf(SPELL_SHADOWFORM, true);
        DoCastSelf(SPELL_GROW, true);

        Player* player = summoner ? summoner->ToPlayer() : nullptr;
        if (!player)
            return;

        _playerGUID = player->GetGUID();
        if (player->HasTankSpec())
            _role = FIGMENT_ROLE_TANK;
        else if (player->HasHealSpec())
            _role = FIGMENT_ROLE_HEALER;

        // The figment takes its player's looks and weapons, and is drawn out of that player.
        player->CastSpell(me, SPELL_FIGMENT_CLONE, true);
        for (uint8 i = 0; i < CopiedWeaponCount; ++i)
        {
            Item const* item = player->GetItemByPos(INVENTORY_SLOT_BAG_0, uint8(EQUIPMENT_SLOT_MAINHAND + i));
            me->SetVirtualItem(i, item ? item->GetEntry() : 0);
        }
        me->AddAura(SPELL_DRAW_DOUBT, player);

        DoZoneInCombat();
        AttackStart(player);
        me->GetThreatMgr().AddThreat(player, 100.0f);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        DoCastSelf(SPELL_GATHERING_DOUBT, true);
        _events.ScheduleEvent(EVENT_GATHERING_DOUBT, 1s);
        _events.ScheduleEvent(EVENT_SIPHON_ESSENCE, 8s);

        switch (_role)
        {
            case FIGMENT_ROLE_HEALER:
                _events.ScheduleEvent(EVENT_PHANTOM_STRIKE, 20s);
                _events.ScheduleEvent(EVENT_STUN, 7s);
                break;
            case FIGMENT_ROLE_TANK:
                _events.ScheduleEvent(EVENT_ARMOR_BUFF, 10s);
                _events.ScheduleEvent(EVENT_SANCTUARY, 8s, 12s);
                _events.ScheduleEvent(EVENT_STUN, 7s);
                break;
            default:
                _events.ScheduleEvent(EVENT_FURY, 5s);
                _events.ScheduleEvent(EVENT_BLADE_SONG, 13s);
                _events.ScheduleEvent(EVENT_GLIMPSE_OF_MADNESS, 8s);
                break;
        }
    }

    void EnterEvadeMode(EvadeReason /*why*/) override
    {
        // Nobody left to fight: the figment fades.
        ReleasePlayer();
        me->DespawnOrUnsummon();
    }

    void JustDied(Unit* /*killer*/) override
    {
        _events.Reset();
        DoCastSelf(SPELL_DROWNED_STATE, true);
        me->RemoveAurasDueToSpell(SPELL_GATHERING_DOUBT);
        me->DespawnOrUnsummon(5s);
        ReleasePlayer();

        if (Creature* sha = _instance ? _instance->GetCreature(DATA_SHA_OF_DOUBT) : nullptr)
            if (sha->IsAIEnabled)
                sha->AI()->DoAction(ACTION_FIGMENT_DIED);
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
            ExecuteFigmentEvent(eventId);
            if (!me->IsAlive() || me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

private:
    void ExecuteFigmentEvent(uint32 eventId)
    {
        switch (eventId)
        {
            case EVENT_GATHERING_DOUBT:
            {
                Aura const* doubt = me->GetAura(SPELL_GATHERING_DOUBT_STACK);
                if (doubt && doubt->GetStackAmount() >= GatheringDoubtMaxStacks)
                {
                    // Not killed in time: the figment releases its doubt on the players and heals the Sha.
                    me->RemoveAurasDueToSpell(SPELL_GATHERING_DOUBT);
                    DoCastSelf(SPELL_RELEASE_DOUBT, true);
                    DoCastSelf(SPELL_QUIET_SUICIDE, true);
                }
                else
                    _events.ScheduleEvent(EVENT_GATHERING_DOUBT, 1s);
                break;
            }
            case EVENT_SIPHON_ESSENCE:
                DoCastSelf(SPELL_SIPHON_ESSENCE);
                _events.ScheduleEvent(EVENT_SIPHON_ESSENCE, 8s);
                break;
            case EVENT_PHANTOM_STRIKE:
                DoCastVictim(SPELL_PHANTOM_STRIKE);
                _events.ScheduleEvent(EVENT_PHANTOM_STRIKE, 20s);
                break;
            case EVENT_ARMOR_BUFF:
                DoCastSelf(SPELL_ARMOR_BUFF);
                _events.ScheduleEvent(EVENT_ARMOR_BUFF, 10s);
                break;
            case EVENT_FURY:
                DoCastSelf(SPELL_FURY);
                _events.ScheduleEvent(EVENT_FURY, 5s);
                break;
            case EVENT_SANCTUARY:
                DoCastSelf(SPELL_SANCTUARY);
                _events.ScheduleEvent(EVENT_SANCTUARY, 10s);
                break;
            case EVENT_STUN:
                DoCastVictim(SPELL_STUN);
                _events.ScheduleEvent(EVENT_STUN, 7s);
                break;
            case EVENT_BLADE_SONG:
                DoCastSelf(SPELL_BLADE_SONG);
                _events.ScheduleEvent(EVENT_BLADE_SONG, 13s);
                break;
            case EVENT_GLIMPSE_OF_MADNESS:
                DoCastVictim(SPELL_GLIMPSE_OF_MADNESS);
                _events.ScheduleEvent(EVENT_GLIMPSE_OF_MADNESS, 8s);
                break;
            default:
                break;
        }
    }

    void ReleasePlayer()
    {
        if (Player* player = ObjectAccessor::GetPlayer(*me, _playerGUID))
            player->RemoveAurasDueToSpell(SPELL_DRAW_DOUBT, me->GetGUID());
    }

    InstanceScript* _instance;
    EventMap _events;
    ObjectGuid _playerGUID;
    uint8 _role = FIGMENT_ROLE_DAMAGE;
};

// 106112 - Release Doubt: the damage hits only players, the heal only the Sha.
class spell_sod_release_doubt : public SpellScript
{
    PrepareSpellScript(spell_sod_release_doubt);

    void FilterPlayers(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject const* target) { return !target->IsPlayer(); });
    }

    void FilterSha(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject const* target) { return target->GetEntry() != NPC_SHA_OF_DOUBT; });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_sod_release_doubt::FilterPlayers, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENEMY);
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_sod_release_doubt::FilterSha, EFFECT_1,
            TARGET_UNIT_SRC_AREA_ENTRY);
    }
};
}

void AddSC_boss_sha_of_doubt()
{
    using namespace TempleOfTheJadeSerpent;
    using namespace TempleOfTheJadeSerpent::ShaOfDoubt;
    RegisterTJSCreatureAI(boss_sha_of_doubt);
    RegisterTJSCreatureAI(npc_figment_of_doubt);
    RegisterSpellScript(spell_sod_release_doubt);
}
