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
 * Terrace of Endless Spring: Tsulong.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/TerraceOfEndlessSpring/boss_tsulong.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   boss_tsulong                       creature 62442
 *   npc_sunbeam                        creature 62849
 *   npc_unstable_sha                   creature 62919
 *   npc_embodied_terror                creature 62969
 *   npc_fright_spawn                   creature 62977
 *   npc_light_of_day                   creature 63337
 *   npc_dark_of_night                  creature 63346
 *   spell_tes_dread_shadows            122768
 *   spell_tes_terrorize                123011
 *
 * The fight: two minutes of night, in which he is an enemy, take turns with two minutes of day, in which he is a friend
 * who has to be healed. Each change turns his health around (30 % left is 70 % healed). He is free when the night has
 * left him 1 % or the day has healed him to 99 %. If his health runs out by day, the Sha in him kills the raid.
 *
 * DC deltas vs LoA:
 *   * The clock of the script decides the phases; his energy only shows it.
 *   * He keeps his fight through the change of sides: by day neither his own threat list nor an evade can end it, only
 *     an empty arena does.
 *   * Bots do not heal a boss by themselves. By day every healer among them gives him a small share of his health, and
 *     every add that dies gives a little as well, so that the damage dealers have work too.
 *   * Bots do not walk into the Sunbeam. It takes the Dread Shadows off the one of them who carries the most, once a
 *     second, and pays for it as it does for a player.
 *   * One heal gives him at most 5 % of his health.
 *   * The Light of Day (heroic) that nobody touched for eight seconds goes to a healer among the bots.
 */

#include "Creature.h"
#include "InstanceScript.h"
#include "PassiveAI.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "terrace_of_endless_spring_dc.h"
#include <utility>

using namespace TerraceOfEndlessSpring;

namespace
{
enum TsulongSpells
{
    // Night
    SPELL_SHA_ACTIVE                = 122438,
    SPELL_DREAD_SHADOWS             = 122767,
    SPELL_DREAD_SHADOWS_STACKS      = 122768,
    SPELL_SHADOW_BREATH             = 122752,
    SPELL_NIGHTMARES                = 122775,
    SPELL_NIGHTMARES_MISSILE        = 122770,
    SPELL_DARK_OF_NIGHT             = 123740,
    SPELL_DARK_OF_NIGHT_EXPLOSION   = 130013,

    // Day
    SPELL_GOLD_ACTIVE               = 122453,
    SPELL_SUN_BREATH                = 122855,
    SPELL_BATHED_IN_LIGHT           = 122858,
    SPELL_EMBODIED_TERROR_SUMMON    = 122995,
    SPELL_UNSTABLE_SHA_SUMMON       = 122953,
    SPELL_UNLEASHED_SHA             = 130008,
    SPELL_LIGHT_OF_DAY              = 123716,
    SPELL_LIGHT_OF_DAY_BEAM         = 131988,

    // Adds
    SPELL_SUNBEAM_PROTECTION        = 122789,
    SPELL_TERRORIZE                 = 123011,
    SPELL_TERRORIZE_TSULONG         = 123012,
    SPELL_FRIGHT                    = 123036,
    SPELL_UNSTABLE_BOLT             = 122881,
    SPELL_INSTABILITY_DAMAGE        = 123697,
    SPELL_INSTABILITY_HEAL          = 130078
};

enum TsulongEvents
{
    // The way in and out
    EVENT_FLY_IN = 1,
    EVENT_FLY_DOWN,
    EVENT_LAND,
    EVENT_FLY_OUT,
    EVENT_VANISH,

    // Night
    EVENT_SHADOW_BREATH,
    EVENT_NIGHTMARES,
    EVENT_SUNBEAM,
    EVENT_DARK_OF_NIGHT,

    // Day
    EVENT_SUN_BREATH,
    EVENT_EMBODIED_TERROR,
    EVENT_UNSTABLE_SHA,
    EVENT_LIGHT_OF_DAY,
    EVENT_BOT_HEALING,

    // Adds
    EVENT_SEARCH,
    EVENT_CAST,
    EVENT_GIVE_AWAY
};

enum TsulongTexts
{
    SAY_INTRO           = 3,
    SAY_AGGRO           = 4,
    SAY_NIGHTMARES      = 5,
    SAY_NIGHT_TO_DAY    = 6,
    SAY_DAY_TO_NIGHT    = 7,
    SAY_SLAY_DAY        = 8,
    SAY_SLAY_NIGHT      = 9,
    SAY_FREED           = 10,
    SAY_WIPE            = 11
};

enum TsulongPoints
{
    POINT_HIGH = 1,
    POINT_GROUND,
    POINT_CENTER,
    POINT_LEAVE
};

enum class TsulongPhase
{
    Waiting,        // in the air, until the Protectors are dead
    Arriving,
    Ready,          // on the ground, no fight
    Night,
    Day,
    Freed
};

uint32 const FactionNight = 1965;

Position const HighPos   = { -1018.10f, -2947.431f, 50.12f, 4.72f };
Position const GroundPos = { -1017.841f, -3049.621f, 12.823f, 4.72f };
Position const LeavePos  = { -1086.18f, -2880.90f, 115.34f, 2.12f };

float const ArenaRadius = 100.0f;
uint32 const PhaseTime = 120000;
uint32 const BerserkTime = 490000;

float const SunbeamStartSize = 5.0f;
uint8 const BotShadowStacks = 12;
}

// 62442 - Tsulong
struct boss_tsulong : public DCPandariaTES::TESBossAI
{
    boss_tsulong(Creature* creature) :
        DCPandariaTES::TESBossAI(creature, DATA_TSULONG, GroundPos, ArenaRadius) { }

    void InitializeAI() override
    {
        me->SetFaction(FACTION_FRIENDLY);
        DCPandariaTES::MakeProp(me);
        SetFlying(true);
        // Freed before the instance was loaded: he lives, and BossAI::Reset would wipe the saved DONE.
        if (instance->IsBossDone(DATA_TSULONG))
        {
            _phase = TsulongPhase::Freed;
            return;
        }

        BossAI::InitializeAI();

        // The Protectors died before the instance was loaded.
        if (instance->IsBossDone(DATA_PROTECTORS))
            Arrive();
    }

    void Reset() override
    {
        if (_phase == TsulongPhase::Freed)
            return;

        BossAI::Reset();

        if (_phase == TsulongPhase::Night || _phase == TsulongPhase::Day)
            MakeReady();
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_TSULONG_ARRIVE && _phase == TsulongPhase::Waiting)
        {
            Talk(SAY_INTRO);
            Arrive();
        }
    }

    void JustEngagedWith(Unit* who) override
    {
        if (_phase != TsulongPhase::Ready)
            return;

        BossAI::JustEngagedWith(who);
        if (instance->GetBossState(DATA_TSULONG) != IN_PROGRESS)
            return;

        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        Talk(SAY_AGGRO);
        me->SetRegeneratingHealth(false);
        _fightTime = 0;
        _berserk = false;
        StartNight();
    }

    // By day he has nobody to fight. Only the script ends the fight then.
    void EnterEvadeMode(EvadeReason why) override
    {
        if (_phase == TsulongPhase::Night)
            Wipe(why);
        else if (_phase == TsulongPhase::Ready)
            BossAI::EnterEvadeMode(why);
    }

    void JustReachedHome() override
    {
        me->setActive(false);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            Talk(_phase == TsulongPhase::Day ? SAY_SLAY_DAY : SAY_SLAY_NIGHT);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*mask*/) override
    {
        if (_phase != TsulongPhase::Night && _phase != TsulongPhase::Day)
        {
            damage = 0;
            return;
        }

        uint32 const limit = _phase == TsulongPhase::Night ? me->CountPctFromMaxHealth(1) : 1;
        if (me->GetHealth() > damage && me->GetHealth() - damage > limit)
            return;

        // Nothing kills him. What it means is worked out in the next update, out of the reach of the spell.
        damage = 0;
        _outcome = _phase == TsulongPhase::Night ? Outcome::Freed : Outcome::Lost;
    }

    void HealReceived(Unit* /*healer*/, uint32& heal) override
    {
        if (_phase != TsulongPhase::Day)
            return;

        heal = std::min(heal, me->CountPctFromMaxHealth(5));
        CheckHealed(heal);
    }

    void JustDied(Unit* /*killer*/) override
    {
        // Only by a game master's hand.
        if (_phase != TsulongPhase::Freed)
            Finish();
    }

    void JustSummoned(Creature* summon) override
    {
        BossAI::JustSummoned(summon);
        // The spells that bring these two fly for some seconds: the fight may be over when they land.
        if ((summon->GetEntry() == NPC_EMBODIED_TERROR || summon->GetEntry() == NPC_UNSTABLE_SHA) &&
            _phase != TsulongPhase::Night && _phase != TsulongPhase::Day)
            summon->DespawnOrUnsummon(1ms);
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        switch (summon->GetEntry())
        {
            case NPC_EMBODIED_TERROR:
                for (uint8 i = 0; i < 5; ++i)
                    me->SummonCreature(NPC_FRIGHT_SPAWN, me->GetRandomPoint(summon->GetPosition(), 6.0f),
                        TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5000);
                Feed(4);
                break;
            case NPC_UNSTABLE_SHA:
            case NPC_FRIGHT_SPAWN:
                Feed(1);
                break;
            default:
                break;
        }
    }

    void MovementInform(uint32 type, uint32 pointId) override
    {
        if (type != POINT_MOTION_TYPE)
            return;

        // The next step waits for the next update: this one still runs inside the movement.
        switch (pointId)
        {
            case POINT_HIGH:
                events.RescheduleEvent(EVENT_FLY_DOWN, 1ms);
                break;
            case POINT_GROUND:
                events.RescheduleEvent(EVENT_LAND, 1ms);
                break;
            case POINT_CENTER:
                me->SetFacingTo(GroundPos.GetOrientation());
                break;
            case POINT_LEAVE:
                events.RescheduleEvent(EVENT_VANISH, 1ms);
                break;
            default:
                break;
        }
    }

    void OnSpellCast(SpellInfo const* spellInfo) override
    {
        BossAI::OnSpellCast(spellInfo);

        if (spellInfo->Id != DCPandariaTES::SpellFor(me, SPELL_SUN_BREATH))
            return;

        // The breath burns the Sha and strengthens whoever stands in it. Bots do not know; their healers get it anyway.
        for (Player* player : DCPandariaTES::GetFighters(me->GetMap(), me->GetPosition(), 60.0f))
            if (me->HasInArc(float(M_PI) / 3.0f, player)
                || (DCPandariaTES::IsBot(player) && player->HasHealSpec()))
                DoCast(player, SPELL_BATHED_IN_LIGHT, true);
    }

    void UpdateAI(uint32 diff) override
    {
        switch (std::exchange(_outcome, Outcome::Open))
        {
            case Outcome::Freed:
                Finish();
                return;
            case Outcome::Lost:
                DoCastSelf(SPELL_UNLEASHED_SHA, true);
                Wipe(EVADE_REASON_OTHER);
                return;
            default:
                break;
        }

        switch (_phase)
        {
            case TsulongPhase::Night:
            case TsulongPhase::Day:
                UpdateFight(diff);
                break;
            case TsulongPhase::Ready:
                UpdateVictim();
                break;
            default:
                events.Update(diff);
                while (uint32 const eventId = events.ExecuteEvent())
                    UpdateFlight(eventId);
                break;
        }
    }

private:
    enum class Outcome
    {
        Open,
        Freed,
        Lost
    };

    void SetFlying(bool flying)
    {
        me->SetCanFly(flying);
        me->SetDisableGravity(flying);
    }

    // The way down to the arena of the Protectors.
    void Arrive()
    {
        _phase = TsulongPhase::Arriving;
        me->setActive(true);
        events.ScheduleEvent(EVENT_FLY_IN, 5s);
    }

    void UpdateFlight(uint32 eventId)
    {
        switch (eventId)
        {
            case EVENT_FLY_IN:
                me->SetSpeed(MOVE_FLIGHT, 2.5f);
                me->GetMotionMaster()->MovePoint(POINT_HIGH, HighPos, FORCED_MOVEMENT_NONE, 0.0f, false);
                // In case he never gets there.
                events.ScheduleEvent(EVENT_LAND, 60s);
                break;
            case EVENT_FLY_DOWN:
                me->GetMotionMaster()->MovePoint(POINT_GROUND, GroundPos, FORCED_MOVEMENT_NONE, 0.0f, false);
                break;
            case EVENT_LAND:
                events.Reset();
                me->NearTeleportTo(GroundPos.GetPositionX(), GroundPos.GetPositionY(), GroundPos.GetPositionZ(),
                    GroundPos.GetOrientation());
                me->SetHomePosition(GroundPos);
                SetFlying(false);
                me->setActive(false);
                MakeReady();
                break;
            case EVENT_FLY_OUT:
                SetFlying(true);
                me->GetMotionMaster()->MovePoint(POINT_LEAVE, LeavePos, FORCED_MOVEMENT_NONE, 0.0f, false);
                events.ScheduleEvent(EVENT_VANISH, 30s);
                break;
            case EVENT_VANISH:
                events.Reset();
                me->setActive(false);
                DCPandariaTES::SetShown(me, false);
                break;
            default:
                break;
        }
    }

    // On the ground and an enemy.
    void MakeReady()
    {
        _phase = TsulongPhase::Ready;
        _outcome = Outcome::Open;
        me->RemoveAurasDueToSpell(SPELL_GOLD_ACTIVE);
        me->RemoveAurasDueToSpell(SPELL_DREAD_SHADOWS);
        me->RemoveAurasDueToSpell(SPELL_SHA_ACTIVE);
        me->SetFaction(FactionNight);
        me->SetRegeneratingHealth(true);
        me->setPowerType(POWER_ENERGY);
        me->SetMaxPower(POWER_ENERGY, 100);
        me->SetPower(POWER_ENERGY, 0);
        me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
        me->SetReactState(REACT_AGGRESSIVE);
        // A raid of bots waits for this before it goes to him.
        instance->SetData(DATA_TSULONG_LANDED, DONE);
    }

    // What was won so far is his loss now.
    void TurnHealth()
    {
        me->SetHealth(std::max<uint32>(me->GetMaxHealth() - me->GetHealth(), 1));
    }

    void StartNight()
    {
        bool const fromDay = _phase == TsulongPhase::Day;
        _phase = TsulongPhase::Night;
        _phaseTime = 0;
        events.Reset();
        if (fromDay)
        {
            Talk(SAY_DAY_TO_NIGHT);
            TurnHealth();
            me->RemoveAurasByType(SPELL_AURA_PERIODIC_HEAL);
            me->RemoveAurasDueToSpell(SPELL_GOLD_ACTIVE);
        }

        me->SetPower(POWER_ENERGY, 0);
        me->SetFaction(FactionNight);
        me->SetReactState(REACT_AGGRESSIVE);
        DoCastSelf(SPELL_SHA_ACTIVE, true);
        DoCastSelf(SPELL_DREAD_SHADOWS, true);
        DoZoneInCombat();

        events.ScheduleEvent(EVENT_SUNBEAM, 2s);
        events.ScheduleEvent(EVENT_SHADOW_BREATH, 10s);
        events.ScheduleEvent(EVENT_NIGHTMARES, 15s, 16s);
        if (IsHeroic())
            events.ScheduleEvent(EVENT_DARK_OF_NIGHT, 10s);
    }

    void StartDay()
    {
        _phase = TsulongPhase::Day;
        _phaseTime = 0;
        events.Reset();
        Talk(SAY_NIGHT_TO_DAY);
        TurnHealth();

        me->SetPower(POWER_ENERGY, 0);
        me->InterruptNonMeleeSpells(false);
        me->RemoveAurasDueToSpell(SPELL_SHA_ACTIVE);
        me->RemoveAurasDueToSpell(SPELL_DREAD_SHADOWS);
        for (AuraType type : { SPELL_AURA_PERIODIC_DAMAGE, SPELL_AURA_PERIODIC_DAMAGE_PERCENT,
            SPELL_AURA_PERIODIC_LEECH })
            me->RemoveAurasByType(type);
        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        me->SetFaction(FACTION_FRIENDLY);
        me->RemoveAllAttackers();
        DoCastSelf(SPELL_GOLD_ACTIVE, true);
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MovePoint(POINT_CENTER, GroundPos);

        events.ScheduleEvent(EVENT_BOT_HEALING, 2s);
        events.ScheduleEvent(EVENT_UNSTABLE_SHA, 5s);
        events.ScheduleEvent(EVENT_SUN_BREATH, 6s);
        events.ScheduleEvent(EVENT_EMBODIED_TERROR, 12s);
        if (IsHeroic())
            events.ScheduleEvent(EVENT_LIGHT_OF_DAY, 5s);
    }

    void UpdateFight(uint32 diff)
    {
        if (IsAbandoned(diff))
        {
            Wipe(EVADE_REASON_NO_HOSTILES);
            return;
        }

        if (_phase == TsulongPhase::Night && !UpdateVictim())
            return;

        UpdateClock(diff);
        events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 const eventId = events.ExecuteEvent())
        {
            ExecuteEvent(eventId);
            if (me->HasUnitState(UNIT_STATE_CASTING) || !IsEngaged())
                return;
        }

        if (_phase == TsulongPhase::Night)
            DoMeleeAttackIfReady();
    }

    void UpdateClock(uint32 diff)
    {
        _fightTime += diff;
        if (_fightTime >= BerserkTime && !_berserk)
        {
            _berserk = true;
            DoCastSelf(SPELL_BERSERK, true);
        }

        _phaseTime += diff;
        uint32 const energy = std::min<uint32>(_phaseTime / (PhaseTime / 100), 100);
        if (me->GetPower(POWER_ENERGY) != energy)
            me->SetPower(POWER_ENERGY, energy);

        if (_phaseTime < PhaseTime)
            return;

        if (_phase == TsulongPhase::Night)
            StartDay();
        else
            StartNight();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_SHADOW_BREATH:
                DoCastVictim(SPELL_SHADOW_BREATH);
                events.Repeat(25s, 30s);
                break;
            case EVENT_NIGHTMARES:
            {
                Talk(SAY_NIGHTMARES);
                DoCastSelf(SPELL_NIGHTMARES);
                // A third of the raid.
                std::size_t const fighters = DCPandariaTES::GetFighters(me->GetMap(), GroundPos, ArenaRadius).size();
                for (Player* player : DCPandariaTES::PickVictims(me, ArenaRadius, (fighters + 2) / 3))
                    DoCast(player, SPELL_NIGHTMARES_MISSILE, true);
                events.Repeat(15s);
                break;
            }
            case EVENT_SUNBEAM:
                summons.DespawnEntry(NPC_SUNBEAM);
                me->SummonCreature(NPC_SUNBEAM, me->GetRandomPoint(GroundPos, 30.0f), TEMPSUMMON_TIMED_DESPAWN, 120000);
                events.Repeat(40s);
                break;
            case EVENT_DARK_OF_NIGHT:
                SummonDarkOfNight();
                events.Repeat(25s, 45s);
                break;
            case EVENT_SUN_BREATH:
                me->SetFacingTo(GroundPos.GetOrientation());
                DoCastSelf(SPELL_SUN_BREATH);
                events.Repeat(29s);
                break;
            case EVENT_EMBODIED_TERROR:
            {
                Position const pos = me->GetRandomPoint(GroundPos, 30.0f);
                me->CastSpell(pos.GetPositionX(), pos.GetPositionY(), pos.GetPositionZ(), SPELL_EMBODIED_TERROR_SUMMON,
                    true);
                events.Repeat(30s);
                break;
            }
            case EVENT_UNSTABLE_SHA:
            {
                std::list<Creature*> places;
                me->GetCreatureListWithEntryInGrid(places, NPC_UNSTABLE_SHA_TARGET, 150.0f);
                Acore::Containers::RandomResize(places, Is25ManRaid() ? 8 : 3);
                for (Creature* place : places)
                    DoCast(place, SPELL_UNSTABLE_SHA_SUMMON, true);
                events.Repeat(18s);
                break;
            }
            case EVENT_LIGHT_OF_DAY:
                me->SummonCreature(NPC_LIGHT_OF_DAY, me->GetRandomPoint(GroundPos, 25.0f), TEMPSUMMON_TIMED_DESPAWN,
                    25000);
                events.Repeat(25s);
                break;
            case EVENT_BOT_HEALING:
                HealByBots();
                events.Repeat(2s);
                break;
            default:
                break;
        }
    }

    // Heroic: shades in a ring around the Sunbeam that walk into it to put it out.
    void SummonDarkOfNight()
    {
        Creature* sunbeam = me->FindNearestCreature(NPC_SUNBEAM, 200.0f);
        if (!sunbeam)
            return;

        uint8 const count = Is25ManRaid() ? 9 : 4;
        float const start = frand(0.0f, float(2 * M_PI));
        for (uint8 i = 0; i < count; ++i)
        {
            Position pos = DCPandariaTES::PointFrom(sunbeam->GetPosition(), 37.6f, start + float(2 * M_PI) * i / count);
            me->UpdateGroundPositionZ(pos.GetPositionX(), pos.GetPositionY(), pos.m_positionZ);
            me->SummonCreature(NPC_DARK_OF_NIGHT, pos, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5000);
        }
    }

    // Bots heal their raid, not him. Each healer among them gives him 0.1 % a second (25: 0.04 %), three times as much
    // while bathed in light.
    void HealByBots()
    {
        uint32 shares = 0;
        for (Player* player : DCPandariaTES::GetFighters(me->GetMap(), GroundPos, ArenaRadius))
            if (DCPandariaTES::IsBot(player) && player->HasHealSpec())
                shares += player->HasAura(SPELL_BATHED_IN_LIGHT) || player->HasAura(SPELL_LIGHT_OF_DAY) ? 3 : 1;

        GiveHealth(CalculatePct(me->GetMaxHealth(), shares * (Is25ManRaid() ? 0.08f : 0.2f)));
    }

    // The Sha in him gets weaker with each of its creatures that dies by day.
    void Feed(uint32 pct)
    {
        if (_phase == TsulongPhase::Day)
            GiveHealth(me->CountPctFromMaxHealth(pct));
    }

    void GiveHealth(uint32 health)
    {
        if (!health)
            return;

        CheckHealed(health);
        me->ModifyHealth(int32(health));
    }

    void CheckHealed(uint32 heal)
    {
        if (_phase == TsulongPhase::Day && _outcome == Outcome::Open
            && uint64(me->GetHealth()) + heal >= me->CountPctFromMaxHealth(99))
            _outcome = Outcome::Freed;
    }

    void ClearPlayers()
    {
        for (uint32 spellId : { SPELL_DREAD_SHADOWS_STACKS, SPELL_SHADOW_BREATH, SPELL_SUNBEAM_PROTECTION,
            SPELL_BATHED_IN_LIGHT, SPELL_LIGHT_OF_DAY, SPELL_TERRORIZE })
            DCPandariaTES::RemoveAuraFromPlayers(me, spellId);
    }

    void Wipe(EvadeReason why)
    {
        Talk(SAY_WIPE);
        ClearPlayers();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        me->SetFaction(FactionNight);
        BossAI::EnterEvadeMode(why);
    }

    void Finish()
    {
        _phase = TsulongPhase::Freed;
        events.Reset();
        summons.DespawnAll();
        ClearPlayers();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        if (me->IsAlive())
        {
            DCPandariaTES::ReportKill(me);
            DCPandariaTES::YieldFight(me);
            DCPandariaTES::MakeProp(me);
            DoCastSelf(SPELL_GOLD_ACTIVE, true);
            Talk(SAY_FREED);
            events.ScheduleEvent(EVENT_FLY_OUT, 8s);
        }

        instance->SetBossState(DATA_TSULONG, DONE);
        DCPandariaTES::CreditEncounter(me, NPC_TSULONG);
    }

    TsulongPhase _phase = TsulongPhase::Waiting;
    Outcome _outcome = Outcome::Open;
    uint32 _phaseTime = 0;
    uint32 _fightTime = 0;
    bool _berserk = false;
};

// 62849 - Sunbeam: takes the Dread Shadows off whoever stands in it and gets smaller with each.
struct npc_sunbeam : public NullCreatureAI
{
    npc_sunbeam(Creature* creature) : NullCreatureAI(creature) { }

    void InitializeAI() override
    {
        DCPandariaTES::MakeProp(me);
        me->SetObjectScale(SunbeamStartSize);
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_SUNBEAM_SPENT)
            me->DespawnOrUnsummon();
    }

    void UpdateAI(uint32 diff) override
    {
        _timer += diff;
        if (_timer < 1000)
            return;

        _timer = 0;
        Player* bot = nullptr;
        uint8 stacks = BotShadowStacks - 1;
        for (Player* player : DCPandariaTES::GetFighters(me->GetMap(), me->GetPosition(), 100.0f))
        {
            Aura const* shadows = DCPandariaTES::GetAuraFor(player, SPELL_DREAD_SHADOWS_STACKS);
            if (player->IsWithinDist2d(me, _size))
                Cleanse(player, shadows != nullptr);
            else if (shadows && shadows->GetStackAmount() > stacks && DCPandariaTES::IsBot(player))
            {
                bot = player;
                stacks = shadows->GetStackAmount();
            }
        }

        if (bot)
            Cleanse(bot, true);

        if (_size > 1.0f)
            me->SetObjectScale(_size);
        else
            me->DespawnOrUnsummon();
    }

private:
    void Cleanse(Player* player, bool hadShadows)
    {
        DCPandariaTES::HoldAura(me, player, SPELL_SUNBEAM_PROTECTION, 1500ms);
        if (!hadShadows)
            return;

        DCPandariaTES::RemoveAuraFor(player, SPELL_DREAD_SHADOWS_STACKS);
        _size -= me->GetMap()->Is25ManRaid() ? 0.1f : 0.2f;
    }

    float _size = SunbeamStartSize;
    uint32 _timer = 0;
};

// The adds of the fight come with it and go with it: Tsulong's summon list clears them away, they never evade.
struct npc_tsulong_add : public ScriptedAI
{
    npc_tsulong_add(Creature* creature) : ScriptedAI(creature) { }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

protected:
    Creature* GetTsulong() const
    {
        InstanceScript* instance = me->GetInstanceScript();
        return instance ? instance->GetCreature(DATA_TSULONG) : nullptr;
    }

    // By day he is the friend of the raid.
    static bool IsDay(Creature const* tsulong)
    {
        return tsulong && tsulong->HasAura(SPELL_GOLD_ACTIVE);
    }
};

// 62919 - Unstable Sha: walks to Tsulong and blows itself up. That hurts him by day and heals him by night.
struct npc_unstable_sha : public npc_tsulong_add
{
    npc_unstable_sha(Creature* creature) : npc_tsulong_add(creature) { }

    void InitializeAI() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetSpeed(MOVE_WALK, 1.5f);
        me->SetSpeed(MOVE_RUN, 0.54f);
        events.ScheduleEvent(EVENT_SEARCH, 1s);
        events.ScheduleEvent(EVENT_CAST, 2s, 6s);
    }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        switch (events.ExecuteEvent())
        {
            case EVENT_SEARCH:
                Approach();
                events.Repeat(500ms);
                break;
            case EVENT_CAST:
                for (Player* player : DCPandariaTES::PickVictims(me, 100.0f, 1))
                {
                    DoCast(player, SPELL_UNSTABLE_BOLT);
                    // It lives off itself.
                    if (me->HealthAbovePct(5))
                        me->ModifyHealth(-int32(me->CountPctFromMaxHealth(3)));
                }
                events.Repeat(8s, 16s);
                break;
            default:
                break;
        }
    }

private:
    void Approach()
    {
        Creature* tsulong = GetTsulong();
        if (!tsulong || !tsulong->IsAlive())
            return;

        if (!me->IsWithinDist2d(tsulong, 5.5f))
        {
            if (me->GetMotionMaster()->GetCurrentMovementGeneratorType() != FOLLOW_MOTION_TYPE)
                me->GetMotionMaster()->MoveFollow(tsulong, 1.0f, 0.0f);
            return;
        }

        DoCast(tsulong, IsDay(tsulong) ? SPELL_INSTABILITY_DAMAGE : SPELL_INSTABILITY_HEAL, true);
        events.Reset();
        me->DespawnOrUnsummon(500ms);
    }
};

// 62969 - Embodied Terror
struct npc_embodied_terror : public npc_tsulong_add
{
    npc_embodied_terror(Creature* creature) : npc_tsulong_add(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.RescheduleEvent(EVENT_CAST, 3s, 6s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);
        if (events.ExecuteEvent() == EVENT_CAST)
        {
            DoCastSelf(SPELL_TERRORIZE, true);
            Creature* tsulong = GetTsulong();
            if (IsDay(tsulong))
                DoCast(tsulong, SPELL_TERRORIZE_TSULONG, true);
            events.Repeat(11s, 25s);
        }

        DoMeleeAttackIfReady();
    }
};

// 62977 - Fright Spawn
struct npc_fright_spawn : public npc_tsulong_add
{
    npc_fright_spawn(Creature* creature) : npc_tsulong_add(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.RescheduleEvent(EVENT_CAST, 3s, 5s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (events.ExecuteEvent() == EVENT_CAST)
        {
            DoCastSelf(SPELL_FRIGHT);
            events.Repeat(8s, 10s);
        }

        DoMeleeAttackIfReady();
    }
};

// 63346 - The Dark of Night (heroic): puts out the Sunbeam it reaches.
struct npc_dark_of_night : public npc_tsulong_add
{
    npc_dark_of_night(Creature* creature) : npc_tsulong_add(creature) { }

    void InitializeAI() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetSpeed(MOVE_RUN, 0.35f);
        me->ApplySpellImmune(0, IMMUNITY_STATE, SPELL_AURA_MOD_TAUNT, true);
        me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_ATTACK_ME, true);
        DoCastSelf(SPELL_DARK_OF_NIGHT, true);
        events.ScheduleEvent(EVENT_SEARCH, 500ms);
    }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);
        if (events.ExecuteEvent() != EVENT_SEARCH)
            return;

        events.Repeat(500ms);
        // A new Sunbeam takes the place of the old one now and then.
        Creature* sunbeam = me->FindNearestCreature(NPC_SUNBEAM, 200.0f);
        if (!sunbeam)
            return;

        if (sunbeam->GetGUID() != _sunbeam)
        {
            _sunbeam = sunbeam->GetGUID();
            me->GetMotionMaster()->MovePoint(1, sunbeam->GetPosition());
        }
        else if (me->IsWithinDist2d(sunbeam, 2.0f))
        {
            DoCastSelf(SPELL_DARK_OF_NIGHT_EXPLOSION, true);
            sunbeam->AI()->DoAction(ACTION_SUNBEAM_SPENT);
            events.Reset();
            me->DespawnOrUnsummon(500ms);
        }
    }

private:
    ObjectGuid _sunbeam;
};

// 63337 - The Light of Day (heroic): a gift for the healer who touches it.
struct npc_light_of_day : public NullCreatureAI
{
    npc_light_of_day(Creature* creature) : NullCreatureAI(creature) { }

    void InitializeAI() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
        me->CastSpell(me, SPELL_LIGHT_OF_DAY_BEAM, true);
        events.ScheduleEvent(EVENT_GIVE_AWAY, 8s);
    }

    // The spell itself comes from npc_spellclick_spells.
    void OnSpellClick(Unit* /*clicker*/, bool& result) override
    {
        if (result)
            Spend();
    }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);
        if (events.ExecuteEvent() != EVENT_GIVE_AWAY)
            return;

        for (Player* player : DCPandariaTES::PickVictims(me, 100.0f, 25))
        {
            if (!DCPandariaTES::IsBot(player) || !player->HasHealSpec())
                continue;

            player->CastSpell(player, SPELL_LIGHT_OF_DAY, true);
            Spend();
            return;
        }
    }

private:
    void Spend()
    {
        events.Reset();
        me->RemoveNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
        me->DespawnOrUnsummon(1500ms);
    }
};

// 122768 - Dread Shadows: spares whoever stands in the Sunbeam.
class spell_tes_dread_shadows : public SpellScript
{
    PrepareSpellScript(spell_tes_dread_shadows);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject* target)
        {
            Unit const* unit = target->ToUnit();
            return !unit || unit->HasAura(SPELL_SUNBEAM_PROTECTION);
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_tes_dread_shadows::FilterTargets, EFFECT_ALL,
            TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

// 123011 - Terrorize: two players (25: five).
class spell_tes_terrorize : public SpellScript
{
    PrepareSpellScript(spell_tes_terrorize);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        Acore::Containers::RandomResize(targets, GetCaster()->GetMap()->Is25ManRaid() ? 5 : 2);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_tes_terrorize::FilterTargets, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

void AddSC_boss_tsulong_dc()
{
    RegisterTESCreatureAI(boss_tsulong);
    RegisterTESCreatureAI(npc_sunbeam);
    RegisterTESCreatureAI(npc_unstable_sha);
    RegisterTESCreatureAI(npc_embodied_terror);
    RegisterTESCreatureAI(npc_fright_spawn);
    RegisterTESCreatureAI(npc_light_of_day);
    RegisterTESCreatureAI(npc_dark_of_night);
    RegisterSpellScript(spell_tes_dread_shadows);
    RegisterSpellScript(spell_tes_terrorize);
}
