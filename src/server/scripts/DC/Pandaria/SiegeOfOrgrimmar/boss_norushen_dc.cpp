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
 * Siege of Orgrimmar - Norushen
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/SiegeOfOrgrimmar/boss_norushen.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   npc_soo_norushen                   creature 71965
 *   boss_soo_amalgam_of_corruption     creature 72276
 *   npc_soo_purifying_light            creature 72065
 *   npc_soo_trial_manifestation        creature 71977
 *   npc_soo_trial_essence              creature 71976
 *   npc_soo_greater_corruption         creature 72001
 *   npc_soo_trial_ally                 creatures 71995, 71996, 72000
 *   npc_soo_titanic_corruption         creature 72051
 *   npc_soo_manifestation_corruption   creature 72264
 *   npc_soo_essence_corruption         creature 72263
 *   npc_soo_residual_corruption        creature 72550
 *   npc_soo_blind_hatred               creature 72565
 *
 * Norushen draws the corruption out of the raid: the Amalgam. Everybody starts with 75 corruption and hurts the Amalgam
 * by so many percent less. The purifying lights at the edge lead into a trial of one's own (damage, healing or holding
 * out, by talents), and who passes it is free of his corruption. What is beaten in the trials of the damage dealers
 * comes out into the room.
 *
 * DC deltas vs LoA:
 *   * The corruption is a number on an aura (its charges) instead of the alternate power bar.
 *   * A trial is a phase of the player's own (12 at the same time). The Amalgam keeps the list of them and ends a trial
 *     itself: passed, time up, dead, logged out, fight over. Nobody is left behind in one.
 *   * The lights are used by talking to them, so no spellclick row is needed. Bots do not click: from time to time the
 *     damage dealer among them with the most corruption is sent, a third of the raid at most. Healers and tanks among
 *     the bots stay outside; a player with their talents can go.
 *   * The trials end as soon as their enemies are dead (LoA: after a minute).
 *   * The dark orbs were area triggers. Here a trigger with a stock picture flies the way; the first player it meets
 *     takes the hit.
 *   * The blow of the light for the damage dealers of a clean soul (+10 %) counts against the Amalgam only: the effect
 *     is the 4th of its spell and not in the row.
 *   * Unchecked Corruption is cast only if nobody at all stands within the Amalgam's reach. Otherwise it turns to one
 *     of those who do.
 *   * Blind Hatred: the beam is the line from the middle to its end. A bot does not step out of it and loses a small
 *     part of its health per hit.
 *   * Residual Corruption: at most five at once. If no player takes one in for 8 seconds, a bot does.
 *   * At most 8 (25 players: 14) creatures of a kind come out into the room.
 *   * The Bottomless Pit opens under the healer only; his allies would stay in it.
 *   * After a wipe Norushen is back at his place at once (LoA: walks). A raid of bots alone is started by him after
 *     20 seconds near him.
 *   * No achievement.
 */

#include "Containers.h"
#include "CreatureTextMgr.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "SpellAuraEffects.h"
#include "siege_of_orgrimmar_dc.h"
#include "../pandaria_script_helpers.h"

using namespace SiegeOfOrgrimmar;
using namespace DCPandariaSoO;

namespace
{
enum NorushenSpells
{
    // The state of the players
    SPELL_CORRUPTION                = 144421,       // its charges are the number
    SPELL_PURIFIED                  = 144452,
    SPELL_PURIFIED_IMMUNITY         = 146022,
    SPELL_TEST_OF_SERENITY          = 144849,
    SPELL_TEST_OF_RELIANCE          = 144850,
    SPELL_TEST_OF_CONFIDENCE        = 144851,

    // The Amalgam
    SPELL_ICY_FEAR                  = 145735,
    SPELL_UNLEASHED_ANGER           = 145216,
    SPELL_UNLEASHED_ANGER_DAMAGE    = 145212,
    SPELL_SELF_DOUBT                = 146124,
    SPELL_UNCHECKED_CORRUPTION      = 145679,
    SPELL_BLIND_HATRED              = 145226,       // look: the beam and what is at its end
    SPELL_BLIND_HATRED_DAMAGE       = 145227,
    SPELL_UNLEASH_CORRUPTION        = 145769,       // look: a ball that flies there
    SPELL_FRAYED                    = 146179,
    SPELL_FUSION                    = 145132,
    SPELL_QUARANTINE_MEASURES       = 145779,

    // Trials
    SPELL_EMERGE                    = 144778,
    SPELL_TEAR_REALITY              = 144482,
    SPELL_EXPEL_CORRUPTION          = 144548,
    SPELL_EXPELLED_CORRUPTION       = 144547,
    SPELL_EXPEL_CORRUPTION_ORB      = 145064,       // look
    SPELL_DISHEARTENING_LAUGH       = 146707,
    SPELL_LINGERING_CORRUPTION      = 144514,
    SPELL_BOTTOMLESS_PIT            = 146793,       // look
    SPELL_BOTTOMLESS_PIT_DAMAGE     = 146703,
    SPELL_DAMAGE_DEALER             = 144521,
    SPELL_FIREBALL                  = 144522,
    SPELL_THREATENING_STRIKE        = 144527,
    SPELL_TITANIC_SMASH             = 144628,
    SPELL_HURL_CORRUPTION           = 144649,
    SPELL_PIERCING_CORRUPTION       = 144657,
    SPELL_BURST_OF_CORRUPTION       = 144654,

    // In the room
    SPELL_BURST_OF_ANGER            = 147082,
    SPELL_RESIDUAL_CORRUPTION       = 145073
};

enum NorushenTexts
{
    SAY_START_1             = 7,
    SAY_START_2             = 8,
    SAY_START_3             = 9,
    SAY_WON                 = 10,
    SAY_WIPE                = 13
};

enum NorushenEvents
{
    EVENT_UNLEASHED_ANGER   = 1,
    EVENT_BLIND_HATRED,
    EVENT_UNCHECKED,
    EVENT_ICY_FEAR,

    EVENT_LAUGH             = 1,
    EVENT_LINGERING,
    EVENT_PIT,
    EVENT_SMASH,
    EVENT_HURL,
    EVENT_PIERCING,
    EVENT_BURST
};

enum NorushenAIData
{
    GUID_TRIAL_DEATH        = 1,
    POINT_ORB               = 2
};

enum class TrialKind : uint8
{
    None,
    Serenity,           // damage
    Reliance,           // healing
    Confidence          // holding out
};

struct Trial
{
    TrialKind Kind = TrialKind::None;
    ObjectGuid Tested;
    uint32 TimeLeft = 0;
    GuidVector Enemies;
    GuidVector Allies;
};

struct OrbPlace
{
    ObjectGuid Orb;
    uint32 Seconds = 0;
};

struct IntroLine
{
    Milliseconds Delay;     // after the line before
    bool IsCho;
    uint8 Group;
};

IntroLine const IntroLines[] =
{
    { 1000ms,  true,  0 },
    { 6300ms,  true,  1 },
    { 7000ms,  true,  2 },
    { 7300ms,  false, 0 },
    { 2300ms,  true,  3 },
    { 6600ms,  false, 1 },
    { 6600ms,  true,  4 },
    { 8300ms,  false, 2 },
    { 5100ms,  true,  5 },
    { 3800ms,  false, 3 },
    { 13500ms, false, 4 },
    { 8400ms,  false, 5 },
    { 7700ms,  false, 6 }
};

Position const ChoPlaces[]      = { { 806.04f, 839.95f, 371.18f, 1.77f }, { 796.05f, 887.06f, 371.12f, 1.77f } };
Position const NorushenWatch    = { 796.05f, 887.06f, 371.12f, 1.77f };
Position const SunPlace         = { 781.99f, 953.02f, 356.33f, 1.79f };

float const RoomRadius          = 58.5f;
float const OrbDistance         = 32.5f;
float const HatredDistance      = 40.0f;
float const HatredSpeed         = 5.04f;
float const HatredWidth         = 2.5f;
float const EssenceDistance     = 23.5f;
float const TouchRadius         = 1.5f;
float const ResidualRadius      = 2.0f;
float const PitRadius           = 5.0f;
uint32 const StartCorruption    = 75;
uint32 const PurifiedBelow      = 25;
uint32 const TrialTime          = 60 * IN_MILLISECONDS;
uint32 const BerserkTime        = 7 * MINUTE * IN_MILLISECONDS;
uint32 const MaxResiduals       = 5;

TrialKind GetTrialKind(Player* player)
{
    if (IsTank(player))
        return TrialKind::Confidence;

    return IsHealer(player) ? TrialKind::Reliance : TrialKind::Serenity;
}

uint32 GetTestAura(TrialKind kind)
{
    switch (kind)
    {
        case TrialKind::Reliance:
            return SPELL_TEST_OF_RELIANCE;
        case TrialKind::Confidence:
            return SPELL_TEST_OF_CONFIDENCE;
        default:
            return SPELL_TEST_OF_SERENITY;
    }
}

// What is done to its parts is done to the Amalgam.
void ShareWithAmalgam(InstanceScript const* instance, Creature* part, uint32 damage, uint32 percent)
{
    if (Creature* amalgam = FindCreature(instance, DATA_NORUSHEN))
        if (amalgam->IsAlive() && !amalgam->HasUnitFlag(UNIT_FLAG_NON_ATTACKABLE))
            ShareDamage(amalgam, CalculatePct(std::min(damage, part->GetHealth()), percent));
}

// A ball of corruption that flies straight to its goal and bursts on the first player it meets. In a trial it meets
// nobody else; one in the room makes the Amalgam stronger if it gets there.
void SendOrb(Creature* source, Position const& goal, Seconds time, ObjectGuid const& tested)
{
    Position start = source->GetPosition();
    start.m_positionZ += 1.0f;
    Creature* orb = PlaceMark(source, start, time + 1s, SPELL_EXPEL_CORRUPTION_ORB);
    if (!orb)
        return;

    orb->SetDisableGravity(true);
    orb->GetMotionMaster()->MovePoint(POINT_ORB, goal.GetPositionX(), goal.GetPositionY(), start.GetPositionZ(),
        FORCED_MOVEMENT_NONE, start.GetExactDist2d(&goal) / float(time.count()), 0.0f, false);

    Pulse(orb, 250ms, [tested, goal](Unit* unit)
    {
        Creature* ball = unit->ToCreature();
        InstanceScript* instance = ball->GetInstanceScript();
        if (!instance || instance->GetBossState(DATA_NORUSHEN) != IN_PROGRESS)
        {
            ball->DespawnOrUnsummon();
            return false;
        }

        for (Player* player : GetFighters(ball->GetMap(), ball->GetPosition(), TouchRadius))
        {
            if (!player->InSamePhase(ball) || (tested && player->GetGUID() != tested))
                continue;

            StrikeSparing(ball, player, SPELL_EXPELLED_CORRUPTION, 20);
            ball->DespawnOrUnsummon();
            return false;
        }

        if (tested || ball->GetExactDist2d(&goal) > TouchRadius)
            return true;

        if (Creature* amalgam = FindCreature(instance, DATA_NORUSHEN))
            amalgam->CastSpell(amalgam, SPELL_FUSION, true);
        ball->DespawnOrUnsummon();
        return false;
    });
}
}

// 72276 - Amalgam of Corruption: comes out of the raid for one fight and goes with it
struct boss_soo_amalgam_of_corruption : public SoOBossAI
{
    boss_soo_amalgam_of_corruption(Creature* creature) :
        SoOBossAI(creature, DATA_NORUSHEN, NorushenCenter, RoomRadius)
    {
        me->SetCombatMovement(false);
        // While everybody left is in a trial it is out of combat, but the fight goes on.
        me->SetRegeneratingHealth(false);
        MakeSteadfast(me);
        // The trials and what comes out of them go on while it casts.
        scheduler.ClearValidator();
    }

    // Norushen has the say over the state of the encounter, so nothing of BossAI::Reset here.
    void Reset() override { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
        scheduler.Schedule(6s, [this](TaskContext const& /*context*/)
        {
            me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
            me->SetReactState(REACT_AGGRESSIVE);
            DoZoneInCombat();
        });
    }

    void JustEngagedWith(Unit* who) override
    {
        if (_isFighting || _isOver)
            return;

        BossAI::JustEngagedWith(who);
        if (_isOver || instance->GetBossState(DATA_NORUSHEN) != IN_PROGRESS)
            return;

        _isFighting = true;
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        for (Player* player : GetFighters(me->GetMap(), NorushenCenter, RoomRadius))
            SetCorruption(player, StartCorruption);

        SummonOrbs(Is25ManRaid() ? (IsHeroic() ? 10 : 5) : (IsHeroic() ? 5 : 2));
        events.ScheduleEvent(EVENT_ICY_FEAR, 3s);
        events.ScheduleEvent(EVENT_UNCHECKED, 6s);
        events.ScheduleEvent(EVENT_UNLEASHED_ANGER, 11s);
        events.ScheduleEvent(EVENT_BLIND_HATRED, 25s);
        scheduler.Schedule(30s, [this](TaskContext context)
        {
            SummonOrbs(Is25ManRaid() ? 2 : 1);
            context.Repeat(24s);
        });
    }

    void EnterEvadeMode(EvadeReason /*why*/) override
    {
        // Whoever could be hit may stand in a trial: the fight waits for him.
        if (_isFighting && CountTrials())
            return;

        Abandon();
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*mask*/) override
    {
        Player* player = attacker ? attacker->GetCharmerOrOwnerPlayerOrPlayerItself() : nullptr;
        if (!player)
            return;

        damage = CalculatePct(damage, 100 - std::min<uint32>(GetCounter(player, SPELL_CORRUPTION), 99));
        if (HasAuraFor(player, SPELL_PURIFIED) && !IsTank(player) && !IsHealer(player))
            AddPct(damage, 10);
    }

    void DamageDealt(Unit* victim, uint32& damage, DamageEffectType type, SpellSchoolMask mask) override
    {
        // Self Doubt grows on a tank nobody takes over from. Icy Fear, his only frost spell, hits everybody every 3 s.
        if (type == SPELL_DIRECT_DAMAGE)
            damage = uint32(SpareBot(victim, int32(damage), (mask & SPELL_SCHOOL_MASK_FROST) ? 5 : 70));
    }

    void SetGUID(ObjectGuid const& guid, int32 id) override
    {
        // The rest happens in the next update, out of the reach of the blow.
        if (id == GUID_TRIAL_DEATH)
            _deaths.push_back(guid);
    }

    void OnSpellCast(SpellInfo const* spellInfo) override
    {
        BossAI::OnSpellCast(spellInfo);
        if (spellInfo->Id != SpellFor(me, SPELL_UNLEASHED_ANGER))
            return;

        if (Unit* victim = me->GetVictim())
        {
            DoCast(victim, SPELL_UNLEASHED_ANGER_DAMAGE, true);
            DoCast(victim, SPELL_SELF_DOUBT, true);
            RelieveTank(me, SPELL_SELF_DOUBT, 3, RoomRadius);
        }
    }

    void JustDied(Unit* killer) override
    {
        _isOver = true;
        ClearPlayers();
        BossAI::JustDied(killer);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        SendAction(FindCreature(instance, DATA_NORUSHEN_NPC), ACTION_ENCOUNTER_WON);
    }

    void UpdateAI(uint32 diff) override
    {
        if (_isOver || !me->IsAlive())
            return;

        if (IsAbandoned(diff))
        {
            Abandon();
            return;
        }

        scheduler.Update(diff);
        if (!_isFighting)
            return;

        HandleDeaths();
        UpdateTrials(diff);
        _secondTime += diff;
        if (_secondTime >= IN_MILLISECONDS)
        {
            _secondTime = 0;
            UpdateSecond();
        }

        _fightTime += diff;
        if (!_timeLimit)
            _timeLimit = GetTimeLimit(me->GetMap(), BerserkTime);

        if (_fightTime >= _timeLimit)
        {
            // Whoever is in a trial comes back for it.
            _fightTime = _timeLimit - 10 * IN_MILLISECONDS;
            EndTrials();
            DoCastSelf(SPELL_QUARANTINE_MEASURES, true);
            return;
        }

        while (_nextUnleash >= 10 && me->HealthBelowPct(int32(_nextUnleash)))
        {
            if (_nextUnleash == 50)
                me->AddAura(SPELL_FRAYED, me);
            Unleash(NPC_MANIFESTATION);
            _nextUnleash -= 10;
        }

        if (!UpdateVictim())
            return;

        events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 const eventId = events.ExecuteEvent())
        {
            ExecuteEvent(eventId);
            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_ICY_FEAR:
                // One percent more for every percent of health it has lost.
                me->CastCustomSpell(SPELL_ICY_FEAR, SPELLVALUE_BASE_POINT0,
                    int32(ValueOf(me, SPELL_ICY_FEAR) * (200.0f - me->GetHealthPct()) / 100.0f), me, true);
                events.Repeat(3s);
                break;
            case EVENT_UNLEASHED_ANGER:
                DoCastVictim(SPELL_UNLEASHED_ANGER);
                events.Repeat(11s);
                break;
            case EVENT_BLIND_HATRED:
                me->SummonCreature(NPC_BLIND_HATRED, PointFrom(NorushenCenter, HatredDistance,
                    frand(0.0f, 2.0f * float(M_PI))), TEMPSUMMON_TIMED_DESPAWN, 33200);
                events.Repeat(60s);
                break;
            case EVENT_UNCHECKED:
                if (!me->IsWithinMeleeRange(me->GetVictim())
                    && !TurnToSomebodyInReach(me, NorushenCenter, RoomRadius))
                    DoCastSelf(SPELL_UNCHECKED_CORRUPTION);
                events.Repeat(4s);
                break;
            default:
                break;
        }
    }

    // The way into a trial. False if the player cannot go in now.
    bool StartTrial(Player* player)
    {
        if (!_isFighting || _isOver || !player->IsAlive() || player->IsCharmed() || FindTrial(player->GetGUID()))
            return false;

        auto const place = std::find_if(_trials.begin(), _trials.end(), [](Trial const& trial)
        {
            return trial.Kind == TrialKind::None;
        });
        if (place == _trials.end())
            return false;

        Trial& trial = *place;
        trial.Kind = GetTrialKind(player);
        trial.Tested = player->GetGUID();
        trial.TimeLeft = TrialTime;

        player->InterruptNonMeleeSpells(false);
        EnterOwnPhase(player, TrialPhaseFirst << uint32(std::distance(_trials.begin(), place)));
        HoldAura(player, player, GetTestAura(trial.Kind), Milliseconds(TrialTime));

        switch (trial.Kind)
        {
            case TrialKind::Reliance:
                StartReliance(trial, player);
                break;
            case TrialKind::Confidence:
                AddTo(trial.Enemies, player, NPC_TITANIC_CORRUPTION, NorushenCenter);
                break;
            default:
                StartSerenity(trial, player);
                break;
        }

        return true;
    }

    void TakeCorruption(Player* player, uint32 amount) const
    {
        SetCorruption(player, std::min<uint32>(GetCounter(player, SPELL_CORRUPTION) + amount, 100));
    }

    bool IsRunning() const
    {
        return _isFighting && !_isOver;
    }

private:
    Trial* FindTrial(ObjectGuid const& tested)
    {
        for (Trial& trial : _trials)
            if (trial.Kind != TrialKind::None && trial.Tested == tested)
                return &trial;

        return nullptr;
    }

    std::size_t CountTrials() const
    {
        return std::size_t(std::count_if(_trials.begin(), _trials.end(), [](Trial const& trial)
        {
            return trial.Kind != TrialKind::None;
        }));
    }

    Creature* AddTo(GuidVector& list, Player* player, uint32 entry, Position const& place)
    {
        // Summoned by the player, so that it stands in his phase from the start.
        Creature* creature = player->SummonCreature(entry, place, TEMPSUMMON_MANUAL_DESPAWN);
        if (!creature)
            return nullptr;

        list.push_back(creature->GetGUID());
        summons.Summon(creature);
        return creature;
    }

    void StartSerenity(Trial& trial, Player* player)
    {
        AddTo(trial.Enemies, player, NPC_MANIFESTATION_TRIAL, NorushenCenter);

        uint32 const corruption = GetCounter(player, SPELL_CORRUPTION);
        uint32 count = 1;
        for (uint32 step : { 55, 70, 85 })
            if (corruption >= step)
                ++count;

        float const first = frand(0.0f, 2.0f * float(M_PI));
        for (uint32 i = 0; i < count; ++i)
            AddTo(trial.Enemies, player, NPC_ESSENCE_TRIAL,
                PointFrom(NorushenCenter, EssenceDistance, first + 2.0f * float(M_PI) * float(i) / float(count)));
    }

    void StartReliance(Trial& trial, Player* player)
    {
        Creature* enemy = AddTo(trial.Enemies, player, NPC_GREATER_CORRUPTION, NorushenCenter);
        if (!enemy)
            return;

        Position const rookPlace = { NorushenCenter.GetPositionX() - 3.0f, NorushenCenter.GetPositionY() + 3.0f,
            NorushenCenter.GetPositionZ(), 0.0f };
        Position const levenPlace = { NorushenCenter.GetPositionX() - 3.0f, NorushenCenter.GetPositionY() - 3.0f,
            NorushenCenter.GetPositionZ(), 0.0f };

        Creature* rook = AddTo(trial.Allies, player, NPC_TRIAL_ROOK, rookPlace);
        for (Creature* ally : { rook, AddTo(trial.Allies, player, NPC_TRIAL_LEVEN, levenPlace),
            AddTo(trial.Allies, player, NPC_TRIAL_SUN, SunPlace) })
        {
            if (!ally)
                continue;

            enemy->EngageWithTarget(ally);
            ally->AI()->AttackStart(enemy);
        }

        // It is after Rook alone; the healer has to keep him on his feet.
        if (rook)
            enemy->GetThreatMgr().FixateTarget(rook);
    }

    void HandleDeaths()
    {
        GuidVector const deaths = std::exchange(_deaths, { });
        for (ObjectGuid const& guid : deaths)
            for (Trial& trial : _trials)
            {
                if (trial.Kind == TrialKind::None)
                    continue;

                if (std::find(trial.Allies.begin(), trial.Allies.end(), guid) != trial.Allies.end())
                {
                    EndTrial(trial, false);
                    break;
                }

                auto const enemy = std::find(trial.Enemies.begin(), trial.Enemies.end(), guid);
                if (enemy == trial.Enemies.end())
                    continue;

                trial.Enemies.erase(enemy);
                if (trial.Kind == TrialKind::Serenity)
                {
                    bool const isEssence = guid.GetEntry() == NPC_ESSENCE_TRIAL;
                    if (Player* player = ObjectAccessor::GetPlayer(*me, trial.Tested))
                    {
                        uint32 const corruption = GetCounter(player, SPELL_CORRUPTION);
                        SetCorruption(player, corruption - std::min<uint32>(corruption, isEssence ? 15 : 40));
                    }
                    Unleash(isEssence ? NPC_ESSENCE : NPC_MANIFESTATION);
                }

                if (trial.Enemies.empty())
                    EndTrial(trial, true);
                break;
            }
    }

    void UpdateTrials(uint32 diff)
    {
        for (std::size_t i = 0; i < _trials.size(); ++i)
        {
            Trial& trial = _trials[i];
            if (trial.Kind == TrialKind::None)
                continue;

            Player* player = ObjectAccessor::GetPlayer(*me, trial.Tested);
            if (!player || !player->IsAlive() || !(player->GetPhaseMask() & (TrialPhaseFirst << uint32(i))))
            {
                EndTrial(trial, false);
                continue;
            }

            if (trial.TimeLeft > diff)
            {
                trial.TimeLeft -= diff;
                continue;
            }

            // Holding out is all that two of the trials ask for. In the third the Manifestation has to be dead.
            EndTrial(trial, trial.Kind != TrialKind::Serenity
                || std::none_of(trial.Enemies.begin(), trial.Enemies.end(), [](ObjectGuid const& guid)
                {
                    return guid.GetEntry() == NPC_MANIFESTATION_TRIAL;
                }));
        }
    }

    void EndTrial(Trial& trial, bool isPassed)
    {
        // Free first: nothing that goes below may find the trial running.
        Trial const ended = std::exchange(trial, Trial());

        for (GuidVector const* list : { &ended.Enemies, &ended.Allies })
            for (ObjectGuid const& guid : *list)
                if (Creature* creature = me->GetMap()->GetCreature(guid))
                {
                    bool const isLeft = creature->IsAlive() && !_isOver && list == &ended.Enemies;
                    if (isLeft && ended.Kind == TrialKind::Serenity)
                        Unleash(creature->GetEntry() == NPC_ESSENCE_TRIAL ? NPC_ESSENCE : NPC_MANIFESTATION);
                    creature->DespawnOrUnsummon();
                }

        if (!isPassed && !_isOver && ended.Kind != TrialKind::Serenity)
            Unleash(NPC_MANIFESTATION);

        Player* player = ObjectAccessor::GetPlayer(*me, ended.Tested);
        if (!player)
            return;

        LeaveOwnPhase(player);
        RemoveAuraFor(player, GetTestAura(ended.Kind));
        RemoveAuraFor(player, SPELL_BOTTOMLESS_PIT_DAMAGE);
        if (!player->IsAlive() || _isOver)
            return;

        if (isPassed)
        {
            player->CastSpell(player, SPELL_PURIFIED_IMMUNITY, true);
            SetCorruption(player, 0);
        }

        // He has lost the Amalgam from sight in there.
        me->EngageWithTarget(player);
    }

    void EndTrials()
    {
        for (Trial& trial : _trials)
            if (trial.Kind != TrialKind::None)
                EndTrial(trial, false);
    }

    // A part of the Amalgam comes out into the room.
    void Unleash(uint32 entry)
    {
        if (_isOver || CountAlive(entry) + _coming >= (Is25ManRaid() ? 14u : 8u))
            return;

        ++_coming;
        float const distance = frand(20.0f, 28.0f);
        Position const place = PointFrom(NorushenCenter, distance, frand(0.0f, 2.0f * float(M_PI)));
        // It comes out of the ball that flies there, 5 yards a second (the row of the spell).
        me->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), SPELL_UNLEASH_CORRUPTION, true);
        scheduler.Schedule(Milliseconds(uint32(distance * 200.0f)),
            [this, entry, place](TaskContext const& /*context*/)
        {
            --_coming;
            me->SummonCreature(entry, place, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 3 * IN_MILLISECONDS);
        });
    }

    static void SetCorruption(Player* player, uint32 value)
    {
        SetCounter(player, SPELL_CORRUPTION, value);
        if (value < PurifiedBelow)
            Purify(player);
        else
            RemoveAuraFor(player, SPELL_PURIFIED);
    }

    static void Purify(Player* player)
    {
        if (HasAuraFor(player, SPELL_PURIFIED))
            return;

        Aura* aura = player->AddAura(SpellFor(player, SPELL_PURIFIED), player);
        if (!aura)
            return;

        // Healers heal more, tanks take less. The damage dealers' part is in DamageTaken.
        if (IsHealer(player))
        {
            if (AuraEffect* effect = aura->GetEffect(EFFECT_0))
                effect->ChangeAmount(30);
        }
        else if (IsTank(player))
        {
            if (AuraEffect* effect = aura->GetEffect(EFFECT_1))
                effect->ChangeAmount(-15);
        }
    }

    void SummonOrbs(uint32 count)
    {
        std::vector<std::size_t> places;
        for (std::size_t i = 0; i < _orbs.size(); ++i)
            if (!me->GetMap()->GetCreature(_orbs[i].Orb))
                places.push_back(i);

        Acore::Containers::RandomShuffle(places);
        if (places.size() > count)
            places.resize(count);

        for (std::size_t i : places)
            if (Creature* orb = me->SummonCreature(NPC_PURIFYING_LIGHT,
                PointFrom(NorushenCenter, OrbDistance, float(i) * float(M_PI) / 8.0f), TEMPSUMMON_MANUAL_DESPAWN))
                _orbs[i] = { orb->GetGUID(), 0 };
    }

    void UpdateSecond()
    {
        // Back from the dead, or a teleport has taken it.
        for (Player* player : GetFighters(me->GetMap(), NorushenCenter, RoomRadius))
        {
            if (!HasAuraFor(player, SPELL_CORRUPTION))
                SetCorruption(player, StartCorruption);
            else if (GetCounter(player, SPELL_CORRUPTION) < PurifiedBelow)
                Purify(player);
        }

        // One light a second for the bots, once the players have had the time to take it.
        uint32 const patience = IsRaidOfBots(me->GetMap()) ? 2 : 8;
        bool isSent = false;
        for (OrbPlace& place : _orbs)
        {
            Creature* orb = me->GetMap()->GetCreature(place.Orb);
            if (!orb || ++place.Seconds < patience || isSent)
                continue;

            isSent = true;
            if (SendBot())
            {
                orb->DespawnOrUnsummon();
                place = OrbPlace();
            }
        }
    }

    bool SendBot()
    {
        std::vector<Player*> bots = GetFighters(me->GetMap(), NorushenCenter, RoomRadius);
        if (CountTrials() >= std::max<std::size_t>(1, bots.size() / 3))
            return false;

        std::erase_if(bots, [this](Player* player)
        {
            return !IsBot(player) || player == me->GetVictim() || GetTrialKind(player) != TrialKind::Serenity
                || GetCounter(player, SPELL_CORRUPTION) < PurifiedBelow || FindTrial(player->GetGUID());
        });
        if (bots.empty())
            return false;

        return StartTrial(*std::max_element(bots.begin(), bots.end(), [](Player* left, Player* right)
        {
            return GetCounter(left, SPELL_CORRUPTION) < GetCounter(right, SPELL_CORRUPTION);
        }));
    }

    void ClearPlayers()
    {
        EndTrials();
        for (uint32 spellId : { SPELL_CORRUPTION, SPELL_PURIFIED, SPELL_PURIFIED_IMMUNITY, SPELL_SELF_DOUBT,
            SPELL_TEST_OF_SERENITY, SPELL_TEST_OF_RELIANCE, SPELL_TEST_OF_CONFIDENCE, SPELL_BOTTOMLESS_PIT_DAMAGE,
            SPELL_LINGERING_CORRUPTION, SPELL_DISHEARTENING_LAUGH })
            RemoveAuraFromPlayers(me, spellId);

        for (auto const& ref : me->GetMap()->GetPlayers())
            if (Player* player = ref.GetSource())
                LeaveOwnPhase(player);
    }

    void Abandon()
    {
        if (_isOver)
            return;

        _isOver = true;
        ClearPlayers();
        events.Reset();
        scheduler.CancelAll();
        summons.DespawnAll();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        SendAction(FindCreature(instance, DATA_NORUSHEN_NPC), ACTION_ENCOUNTER_RESET);
        me->DespawnOrUnsummon();
    }

    std::array<Trial, TrialPhaseCount> _trials;
    std::array<OrbPlace, 16> _orbs;
    GuidVector _deaths;
    uint32 _nextUnleash = 50;
    uint32 _coming = 0;
    uint32 _secondTime = 0;
    uint32 _fightTime = 0;
    uint32 _timeLimit = 0;                          // worked out once, so that it does not jump when players leave
    bool _isFighting = false;
    bool _isOver = false;
};

namespace
{
boss_soo_amalgam_of_corruption* GetAmalgamAI(InstanceScript const* instance)
{
    Creature* amalgam = instance ? FindCreature(instance, DATA_NORUSHEN) : nullptr;
    return amalgam ? dynamic_cast<boss_soo_amalgam_of_corruption*>(amalgam->AI()) : nullptr;
}
}

// 71965 - Norushen: waits over the room and draws the Amalgam out of the raid
struct npc_soo_norushen : public ScriptedAI
{
    npc_soo_norushen(Creature* creature) : ScriptedAI(creature), instance(creature->GetInstanceScript()) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        // The first state of a boss counts as loading: without this the doors stay open at the first pull.
        if (instance->GetBossState(DATA_NORUSHEN) == TO_BE_DECIDED)
            instance->SetBossState(DATA_NORUSHEN, NOT_STARTED);

        _isWaiting = instance->GetData(DATA_NORUSHEN_PRE_EVENT_2) == DONE;
        SetGossip(_isWaiting);
        if (instance->IsBossDone(DATA_NORUSHEN))
            SetShown(me, false);
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_START_INTRO:
                StartIntro();
                break;
            case ACTION_ENCOUNTER_RESET:
                Fail();
                break;
            case ACTION_ENCOUNTER_WON:
                Leave();
                break;
            default:
                break;
        }
    }

    void sGossipSelect(Player* player, uint32 /*menuId*/, uint32 /*optionId*/) override
    {
        CloseGossipMenuFor(player);
        Begin();
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);

        _secondTime += diff;
        if (_secondTime < IN_MILLISECONDS)
            return;

        _secondTime = 0;
        if (_isWaiting)
            WatchBots();
        else if (_isDrawing && ++_drawnSeconds > 5 && IsWipe(me->GetMap(), NorushenCenter, RoomRadius))
            Fail();
    }

private:
    void SetGossip(bool isOn)
    {
        if (isOn)
            me->SetNpcFlag(UNIT_NPC_FLAG_GOSSIP);
        else
            me->RemoveNpcFlag(UNIT_NPC_FLAG_GOSSIP);
    }

    void StartIntro()
    {
        if (_isIntroRunning || instance->GetData(DATA_NORUSHEN_PRE_EVENT_2) == DONE)
            return;

        _isIntroRunning = true;
        if (Creature* cho = me->SummonCreature(NPC_CHO_NORUSHEN, ChoPlaces[0], TEMPSUMMON_MANUAL_DESPAWN))
        {
            cho->SetReactState(REACT_PASSIVE);
            cho->GetMotionMaster()->MovePoint(0, ChoPlaces[1], FORCED_MOVEMENT_WALK);
        }
        SayLine(0);
    }

    void SayLine(std::size_t index)
    {
        if (index >= std::size(IntroLines))
        {
            instance->SetData(DATA_NORUSHEN_PRE_EVENT_2, DONE);
            _isWaiting = true;
            SetGossip(true);
            if (Creature* cho = FindCreature(instance, DATA_CHO_NORUSHEN))
            {
                cho->GetMotionMaster()->MovePoint(0, ChoPlaces[0], FORCED_MOVEMENT_WALK);
                cho->DespawnOrUnsummon(20s);
            }
            return;
        }

        scheduler.Schedule(IntroLines[index].Delay, [this, index](TaskContext const& /*context*/)
        {
            IntroLine const& line = IntroLines[index];
            DCPandaria::SayIfText(line.IsCho ? FindCreature(instance, DATA_CHO_NORUSHEN) : me, line.Group);
            SayLine(index + 1);
        });
    }

    void WatchBots()
    {
        bool const isAlone = IsRaidOfBots(me->GetMap()) && !IsWipe(me->GetMap(), me->GetPosition(), 60.0f);
        _aloneSeconds = isAlone ? _aloneSeconds + 1 : 0;
        if (_aloneSeconds >= 20)
            Begin();
    }

    void Begin()
    {
        if (!_isWaiting || instance->GetBossState(DATA_NORUSHEN) == IN_PROGRESS
            || instance->IsBossDone(DATA_NORUSHEN) || !instance->IsBossDone(DATA_FALLEN_PROTECTORS))
            return;

        _isWaiting = false;
        _aloneSeconds = 0;
        SetGossip(false);
        DCPandaria::SayIfText(me, SAY_START_1);

        scheduler.Schedule(2s, [this](TaskContext const& /*context*/)
        {
            me->NearTeleportTo(NorushenWatch.GetPositionX(), NorushenWatch.GetPositionY(),
                NorushenWatch.GetPositionZ(), NorushenWatch.GetOrientation());

            // In a ring around the place where the Amalgam will stand.
            for (Player* player : GetFighters(me->GetMap(), NorushenCenter))
            {
                Position const place = PointFrom(NorushenCenter, frand(23.0f, 28.0f), frand(0.0f, 2.0f * float(M_PI)));
                player->NearTeleportTo(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ() + 0.3f,
                    place.GetAngle(&NorushenCenter));
            }
            _isDrawing = true;
            _drawnSeconds = 0;
        }).Schedule(8s, [this](TaskContext const& /*context*/)
        {
            DCPandaria::SayIfText(me, SAY_START_2);
            // A stock beam: MoP's (145145) belongs to the moment of a cast and does not last.
            instance->SetBossState(DATA_NORUSHEN, IN_PROGRESS);
            SetBeam(me, instance->GetGuidData(DATA_QUARANTINE_MEASURES), VISUAL_BEAM);
        }).Schedule(18s, [this](TaskContext const& /*context*/)
        {
            DCPandaria::SayIfText(me, SAY_START_3);
            SetBeam(me, ObjectGuid::Empty, 0);
            _isDrawing = false;
            if (!me->SummonCreature(NPC_AMALGAM_OF_CORRUPTION, NorushenCenter, TEMPSUMMON_MANUAL_DESPAWN))
                Fail();
        });
    }

    void Fail()
    {
        if (instance->IsBossDone(DATA_NORUSHEN))
            return;

        scheduler.CancelAll();
        _isDrawing = false;
        _isWaiting = true;
        _aloneSeconds = 0;
        SetBeam(me, ObjectGuid::Empty, 0);
        instance->SetBossState(DATA_NORUSHEN, NOT_STARTED);
        DCPandaria::SayIfText(me, SAY_WIPE);

        Position const& home = me->GetHomePosition();
        me->NearTeleportTo(home.GetPositionX(), home.GetPositionY(), home.GetPositionZ(), home.GetOrientation());
        SetGossip(true);
    }

    // On to the Sha of Pride: his other self goes ahead (boss_sha_of_pride_dc.cpp).
    void Leave()
    {
        scheduler.CancelAll();
        _isWaiting = false;
        SetGossip(false);
        DCPandaria::SayIfText(me, SAY_WON);
        scheduler.Schedule(8s, [this](TaskContext const& /*context*/)
        {
            SetShown(me, false);
            if (!FindCreature(instance, DATA_NORUSHEN_SHA_ROOM))
                me->GetMap()->SummonCreature(NPC_NORUSHEN_SHA_ROOM, PointFrom(NorushenCenter, 25.0f, 1.76f));
        });
    }

    InstanceScript* instance;
    uint32 _secondTime = 0;
    uint32 _aloneSeconds = 0;
    uint32 _drawnSeconds = 0;
    bool _isIntroRunning = false;
    bool _isWaiting = false;
    bool _isDrawing = false;
};

// 72065 - Purifying Light: whoever talks to it looks within
struct npc_soo_purifying_light : public ScriptedAI
{
    npc_soo_purifying_light(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetFaction(FACTION_FRIENDLY);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        me->ReplaceAllNpcFlags(UNIT_NPC_FLAG_GOSSIP);
    }

    void sGossipHello(Player* player) override
    {
        CloseGossipMenuFor(player);
        boss_soo_amalgam_of_corruption* amalgam = GetAmalgamAI(me->GetInstanceScript());
        if (_isUsed || !amalgam || !amalgam->StartTrial(player))
            return;

        _isUsed = true;
        me->DespawnOrUnsummon();
    }

    void UpdateAI(uint32 /*diff*/) override { }

private:
    bool _isUsed = false;
};

// What stands in a trial sees only the one who is tested. The Amalgam hears of its death and takes it away in the end.
struct npc_soo_trial_base : public ScriptedAI
{
    npc_soo_trial_base(Creature* creature) : ScriptedAI(creature), instance(creature->GetInstanceScript())
    {
        MakeSteadfast(me);
    }

    void IsSummonedBy(WorldObject* summoner) override
    {
        _tested = summoner->GetGUID();
        DoCastSelf(SPELL_EMERGE, true);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }

    void JustDied(Unit* /*killer*/) override
    {
        if (Creature* amalgam = FindCreature(instance, DATA_NORUSHEN))
            if (amalgam->IsAIEnabled)
                amalgam->AI()->SetGUID(me->GetGUID(), GUID_TRIAL_DEATH);
        me->DespawnOrUnsummon(3s);
    }

protected:
    Player* GetTested() const { return ObjectAccessor::GetPlayer(*me, _tested); }

    // In combat with the one who is tested, also after he has vanished for a moment.
    void KeepFighting()
    {
        if (me->IsInCombat())
            return;

        if (Player* player = GetTested())
            if (player->IsAlive() && player->InSamePhase(me))
                me->EngageWithTarget(player);
    }

    InstanceScript* instance;
    ObjectGuid _tested;
};

struct npc_soo_trial_enemy : public npc_soo_trial_base
{
    npc_soo_trial_enemy(Creature* creature) : npc_soo_trial_base(creature) { }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*mask*/) override
    {
        ShareWithAmalgam(instance, me, damage, 100);
    }

    // Bots do not step out of a cone.
    void DamageDealt(Unit* victim, uint32& damage, DamageEffectType type, SpellSchoolMask /*mask*/) override
    {
        if (type == SPELL_DIRECT_DAMAGE)
            damage = uint32(SpareBot(victim, int32(damage), 35));
    }
};

// 71977 - Manifestation of Corruption, in the trial of the damage dealers
struct npc_soo_trial_manifestation : public npc_soo_trial_enemy
{
    npc_soo_trial_manifestation(Creature* creature) : npc_soo_trial_enemy(creature) { }

    void UpdateAI(uint32 diff) override
    {
        KeepFighting();
        if (_cone.IsRunning(me) || !UpdateVictim())
            return;

        if (_coneTimer > diff)
        {
            _coneTimer -= diff;
            return;
        }

        _coneTimer = urand(6, 9) * IN_MILLISECONDS;
        _cone.Start(me, me->GetVictim(), SPELL_TEAR_REALITY);
    }

private:
    AimedCast _cone;
    uint32 _coneTimer = 4 * IN_MILLISECONDS;
};

// 71976 - Essence of Corruption, in the trial of the damage dealers
struct npc_soo_trial_essence : public npc_soo_trial_enemy
{
    npc_soo_trial_essence(Creature* creature) : npc_soo_trial_enemy(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatMovement(false);
    }

    void OnSpellCast(SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id == SpellFor(me, SPELL_EXPEL_CORRUPTION))
            SendOrb(me, PointFrom(me->GetPosition(), 80.0f, me->GetOrientation()), 12s, _tested);
    }

    void UpdateAI(uint32 diff) override
    {
        KeepFighting();
        if (_expel.IsRunning(me))
            return;

        if (_expelTimer > diff)
        {
            _expelTimer -= diff;
            return;
        }

        _expelTimer = urand(4000, 5000);
        if (Player* player = GetTested())
            if (player->IsAlive())
                _expel.Start(me, player, SPELL_EXPEL_CORRUPTION);
    }

private:
    AimedCast _expel;
    uint32 _expelTimer = 2 * IN_MILLISECONDS;
};

// 72001 - Greater Corruption, in the trial of the healers
struct npc_soo_greater_corruption : public npc_soo_trial_enemy
{
    npc_soo_greater_corruption(Creature* creature) : npc_soo_trial_enemy(creature)
    {
        me->SetFaction(FACTION_MONSTER);
        events.ScheduleEvent(EVENT_LAUGH, 12s);
        events.ScheduleEvent(EVENT_LINGERING, 16s);
        events.ScheduleEvent(EVENT_PIT, 20s);
    }

    void IsSummonedBy(WorldObject* summoner) override
    {
        npc_soo_trial_enemy::IsSummonedBy(summoner);
        me->SetHealth(me->CountPctFromMaxHealth(50));
    }

    void UpdateAI(uint32 diff) override
    {
        KeepFighting();
        if (!UpdateVictim())
            return;

        events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        switch (events.ExecuteEvent())
        {
            case EVENT_LAUGH:
                DoCastSelf(SPELL_DISHEARTENING_LAUGH);
                events.ScheduleEvent(EVENT_LAUGH, 12s, 14s);
                break;
            case EVENT_LINGERING:
                DoCastSelf(SPELL_LINGERING_CORRUPTION);
                events.ScheduleEvent(EVENT_LINGERING, 16500ms, 18500ms);
                break;
            case EVENT_PIT:
                OpenPit();
                events.ScheduleEvent(EVENT_PIT, 25s, 30s);
                break;
            default:
                break;
        }

        DoMeleeAttackIfReady();
    }

private:
    void OpenPit()
    {
        Player* player = GetTested();
        if (!player || !player->IsAlive())
            return;

        if (Creature* pit = PlaceMark(me, player->GetPosition(), 20s, SPELL_BOTTOMLESS_PIT))
            Pulse(pit, 1s, [tested = _tested](Unit* unit)
            {
                Player* victim = ObjectAccessor::GetPlayer(*unit, tested);
                if (!victim || !victim->IsAlive() || !victim->InSamePhase(unit))
                    return false;

                if (victim->IsWithinDist2d(unit, PitRadius))
                    HoldDamage(unit, victim, SPELL_BOTTOMLESS_PIT_DAMAGE, 1500ms);
                return true;
            });
    }
};

// 71995, 71996, 72000 - Leven Dawnblade, Rook Stonetoe and Sun Tenderheart, whom the healer has to keep alive
struct npc_soo_trial_ally : public npc_soo_trial_base
{
    npc_soo_trial_ally(Creature* creature) : npc_soo_trial_base(creature)
    {
        if (me->GetEntry() == NPC_TRIAL_SUN)
            me->SetCombatMovement(false);
    }

    void IsSummonedBy(WorldObject* summoner) override
    {
        npc_soo_trial_base::IsSummonedBy(summoner);
        if (Unit* player = summoner->ToUnit())
            me->SetFaction(player->GetFaction());
        me->SetHealth(me->CountPctFromMaxHealth(50));
        // Without damage of their own: the trial is about healing.
        if (me->GetEntry() != NPC_TRIAL_ROOK)
            DoCastSelf(SPELL_DAMAGE_DEALER, true);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim() || me->HasUnitState(UNIT_STATE_CASTING))
            return;

        bool const isReady = _spellTimer <= diff;
        _spellTimer = isReady ? 0 : _spellTimer - diff;
        if (me->GetEntry() == NPC_TRIAL_SUN)
        {
            if (!isReady)
                return;

            DoCastVictim(SPELL_FIREBALL);
            _spellTimer = urand(200, 500);
            return;
        }

        if (isReady && me->GetEntry() == NPC_TRIAL_LEVEN && me->IsWithinMeleeRange(me->GetVictim()))
        {
            DoCastVictim(SPELL_THREATENING_STRIKE);
            _spellTimer = urand(5000, 7000);
        }

        DoMeleeAttackIfReady();
    }

private:
    uint32 _spellTimer = 1 * IN_MILLISECONDS;
};

// 72051 - Titanic Corruption, in the trial of the tanks
struct npc_soo_titanic_corruption : public npc_soo_trial_enemy
{
    npc_soo_titanic_corruption(Creature* creature) : npc_soo_trial_enemy(creature)
    {
        events.ScheduleEvent(EVENT_SMASH, 7s);
        events.ScheduleEvent(EVENT_HURL, 12s);
        events.ScheduleEvent(EVENT_PIERCING, 17s);
        events.ScheduleEvent(EVENT_BURST, 21s);
    }

    void UpdateAI(uint32 diff) override
    {
        KeepFighting();
        if (_smash.IsRunning(me) || !UpdateVictim())
            return;

        events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        switch (events.ExecuteEvent())
        {
            case EVENT_SMASH:
                _smash.Start(me, me->GetVictim(), SPELL_TITANIC_SMASH);
                events.ScheduleEvent(EVENT_SMASH, 14s, 17s);
                return;
            case EVENT_HURL:
                DoCastVictim(SPELL_HURL_CORRUPTION);
                events.ScheduleEvent(EVENT_HURL, 20s, 23s);
                break;
            case EVENT_PIERCING:
                DoCastVictim(SPELL_PIERCING_CORRUPTION);
                events.ScheduleEvent(EVENT_PIERCING, 17s, 20s);
                break;
            case EVENT_BURST:
                DoCastSelf(SPELL_BURST_OF_CORRUPTION);
                events.ScheduleEvent(EVENT_BURST, 20s, 23s);
                break;
            default:
                break;
        }

        DoMeleeAttackIfReady();
    }

private:
    AimedCast _smash;
};

// What has come out of a trial into the room. It goes with the Amalgam.
struct npc_soo_unleashed_base : public ScriptedAI
{
    npc_soo_unleashed_base(Creature* creature) : ScriptedAI(creature), instance(creature->GetInstanceScript())
    {
        MakeSteadfast(me);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_EMERGE, true);
        DoZoneInCombat();
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*mask*/) override
    {
        ShareWithAmalgam(instance, me, damage, 150);
    }

protected:
    // Whoever comes back from a trial or from the dead does not know it yet.
    void KeepFighting(uint32 diff)
    {
        _zoneTimer += diff;
        if (_zoneTimer < 2 * IN_MILLISECONDS)
            return;

        _zoneTimer = 0;
        if (!me->IsInCombat())
            DoZoneInCombat();
    }

    InstanceScript* instance;

private:
    uint32 _zoneTimer = 0;
};

// 72264 - Manifestation of Corruption, in the room
struct npc_soo_manifestation_corruption : public npc_soo_unleashed_base
{
    npc_soo_manifestation_corruption(Creature* creature) : npc_soo_unleashed_base(creature) { }

    void JustDied(Unit* /*killer*/) override
    {
        boss_soo_amalgam_of_corruption* amalgam = GetAmalgamAI(instance);
        if (!amalgam || !amalgam->IsRunning())
            return;

        std::list<Creature*> residuals;
        me->GetCreatureListWithEntryInGrid(residuals, NPC_RESIDUAL_CORRUPTION, 2.0f * RoomRadius);
        if (residuals.size() < MaxResiduals)
            amalgam->me->SummonCreature(NPC_RESIDUAL_CORRUPTION, me->GetPosition(), TEMPSUMMON_MANUAL_DESPAWN);
    }

    void UpdateAI(uint32 diff) override
    {
        KeepFighting(diff);
        if (!UpdateVictim())
            return;

        if (_burstTimer > diff)
            _burstTimer -= diff;
        else
        {
            DoCastSelf(SPELL_BURST_OF_ANGER, true);
            _burstTimer = urand(9000, 12000);
        }

        DoMeleeAttackIfReady();
    }

private:
    uint32 _burstTimer = urand(3000, 6000);
};

// 72263 - Essence of Corruption, in the room: feeds the Amalgam
struct npc_soo_essence_corruption : public npc_soo_unleashed_base
{
    npc_soo_essence_corruption(Creature* creature) : npc_soo_unleashed_base(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatMovement(false);
    }

    void OnSpellCast(SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id == SpellFor(me, SPELL_EXPEL_CORRUPTION))
            SendOrb(me, NorushenCenter, 10s, ObjectGuid::Empty);
    }

    void UpdateAI(uint32 diff) override
    {
        KeepFighting(diff);
        if (_expel.IsRunning(me))
            return;

        if (_expelTimer > diff)
        {
            _expelTimer -= diff;
            return;
        }

        _expelTimer = urand(4000, 5000);
        _expel.Start(me, me->GetAngle(NorushenCenter.GetPositionX(), NorushenCenter.GetPositionY()),
            SPELL_EXPEL_CORRUPTION);
    }

private:
    AimedCast _expel;
    uint32 _expelTimer = 2 * IN_MILLISECONDS;
};

// 72550 - Residual Corruption: hurts everybody until somebody takes it into himself
struct npc_soo_residual_corruption : public ScriptedAI
{
    npc_soo_residual_corruption(Creature* creature) : ScriptedAI(creature)
    {
        MakeProp(me);
    }

    void UpdateAI(uint32 diff) override
    {
        _touchTimer += diff;
        if (_touchTimer < 500)
            return;

        _touchTimer = 0;
        ++_halfSeconds;
        boss_soo_amalgam_of_corruption* amalgam = GetAmalgamAI(me->GetInstanceScript());
        if (!amalgam || !amalgam->IsRunning())
            return;

        if (Player* player = FindTaker())
        {
            amalgam->TakeCorruption(player, 25);
            me->DespawnOrUnsummon();
            return;
        }

        if (_halfSeconds % 6 == 0)
            DoCastSelf(SPELL_RESIDUAL_CORRUPTION, true);
    }

private:
    Player* FindTaker() const
    {
        Player* bot = nullptr;
        for (Player* player : GetFighters(me->GetMap(), NorushenCenter, RoomRadius))
        {
            uint32 const corruption = GetCounter(player, SPELL_CORRUPTION);
            if (!player->InSamePhase(me) || corruption > StartCorruption || !HasAuraFor(player, SPELL_CORRUPTION))
                continue;

            // The first moment belongs to the blow that has made it.
            if (_halfSeconds > 2 && player->IsWithinDist2d(me, ResidualRadius))
                return player;

            if (_halfSeconds >= 16 && IsBot(player) && (!bot || corruption < GetCounter(bot, SPELL_CORRUPTION)))
                bot = player;
        }

        return bot;
    }

    uint32 _touchTimer = 0;
    uint32 _halfSeconds = 0;
};

// 72565 - Blind Hatred: the end of a beam from the middle of the room, which goes round
struct npc_soo_blind_hatred : public ScriptedAI
{
    npc_soo_blind_hatred(Creature* creature) : ScriptedAI(creature)
    {
        MakeProp(me);
        me->SetDisableGravity(true);
    }

    void IsSummonedBy(WorldObject* summoner) override
    {
        SetBeam(me, summoner->GetGUID(), SPELL_BLIND_HATRED);
        ShowLook(me, SPELL_BLIND_HATRED);
        scheduler.Schedule(3s, [this](TaskContext const& /*context*/)
        {
            me->GetMotionMaster()->MoveCirclePath(NorushenCenter.GetPositionX(), NorushenCenter.GetPositionY(),
                NorushenCenter.GetPositionZ() + 1.0f, HatredDistance, roll_chance_i(50), 24, FORCED_MOVEMENT_FLY,
                HatredSpeed);
        }).Schedule(3500ms, [this](TaskContext context)
        {
            Burn();
            context.Repeat(250ms);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }

private:
    void Burn()
    {
        Creature* amalgam = FindCreature(me->GetInstanceScript(), DATA_NORUSHEN);
        if (!amalgam || !amalgam->IsAlive())
        {
            me->DespawnOrUnsummon();
            return;
        }

        float const angle = NorushenCenter.GetAngle(me);
        for (Player* player : GetFighters(me->GetMap(), NorushenCenter, HatredDistance + HatredWidth))
            if (player->InSamePhase(me) && DistanceToRay(NorushenCenter, angle, player->GetPosition()) <= HatredWidth)
                StrikeSparing(amalgam, player, SPELL_BLIND_HATRED_DAMAGE, 4);
    }
};

void AddSC_boss_soo_norushen_dc()
{
    RegisterSoOCreatureAI(boss_soo_amalgam_of_corruption);
    RegisterSoOCreatureAI(npc_soo_norushen);
    RegisterSoOCreatureAI(npc_soo_purifying_light);
    RegisterSoOCreatureAI(npc_soo_trial_manifestation);
    RegisterSoOCreatureAI(npc_soo_trial_essence);
    RegisterSoOCreatureAI(npc_soo_greater_corruption);
    RegisterSoOCreatureAI(npc_soo_trial_ally);
    RegisterSoOCreatureAI(npc_soo_titanic_corruption);
    RegisterSoOCreatureAI(npc_soo_manifestation_corruption);
    RegisterSoOCreatureAI(npc_soo_essence_corruption);
    RegisterSoOCreatureAI(npc_soo_residual_corruption);
    RegisterSoOCreatureAI(npc_soo_blind_hatred);
}
