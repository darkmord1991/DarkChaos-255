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
 * The Emerald Nightmare - Il'gynoth, the Heart of Corruption
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/TheEmeraldNightmare/boss_ilgynoth.cpp), GPL-2.0-or-later.
 * The waves of tentacles and the two heart phases as in ArgusCore's version (from Deadly Boss Mods 7.3.31).
 *
 *   boss_ilgynoth_dc                   creature 105393
 *   npc_ilgynoth_eye_dc                creature 105906
 *   npc_ilgynoth_dominator_dc          creature 105304
 *   npc_ilgynoth_deathglare_dc         creature 105322
 *   npc_ilgynoth_corruptor_dc          creature 105383
 *   npc_ilgynoth_horror_dc             creature 105591
 *   npc_ilgynoth_ichor_dc              creature 105721
 *   spell_ilgynoth_spew_corruption_dc  spell 208929
 *
 * The Eye shuts the raid out of the chamber with the heart. Tentacles grow around it; each leaves Nightmare Ichors when
 * it dies. An Ichor runs after a player, and when it is beaten it stops and bursts: near the Eye this costs the Eye a
 * twentieth of its health. When the Eye is dead the heart lies open for 50 seconds, until it has grown the Eye again
 * (Dark Reconstitution kills whoever is still inside). The second time it casts Final Torpor, which ends the raid.
 *
 * DC deltas vs LegionCore:
 *   * Nobody can target the Eye: 99 percent of every hit would be lost, and bots would waste their time on it.
 *   * The Ichor of a bot creeps to the Eye by itself, and its burst reaches the Eye from everywhere in the hall.
 *   * When the Eye dies in a raid of mostly bots, what is left of the tentacles goes with it. Bots are brought into the
 *     chamber after eight seconds and out of it three seconds before the end. Such a raid sees the heart three times.
 *   * Death Blossom, Violent Bloodburst and the Shriveled Eyestalks (Mythic) are not ported.
 */

#include "emerald_nightmare_dc.h"

using namespace EmeraldNightmare;
using namespace DCNightmare;

namespace
{
enum IlgynothSpells
{
    SPELL_DARK_RECONSTITUTION       = 210781,
    SPELL_FINAL_TORPOR              = 223121,
    SPELL_CURSED_BLOOD              = 215128,
    SPELL_CURSED_BLOOD_EXPLOSION    = 215143,
    SPELL_REABSORPTION              = 212942,

    SPELL_STUFF_OF_NIGHTMARES       = 209915,
    SPELL_NIGHTMARE_GAZE            = 210931,

    SPELL_NIGHTMARISH_FURY          = 215234,
    SPELL_GROUND_SLAM               = 208689,
    SPELL_RUPTURING_ROAR            = 208685,
    SPELL_MIND_FLAY                 = 208697,
    SPELL_SPEW_CORRUPTION           = 208929,
    SPELL_NIGHTMARE_CORRUPTION      = 208931,       // look
    SPELL_NIGHTMARE_CORRUPTION_HIT  = 212886,
    SPELL_EYE_OF_FATE               = 210984,

    SPELL_UNSETTLED_BLOOD           = 209467,
    SPELL_FIXATE                    = 210099,       // a mark
    SPELL_NIGHTMARE_EXPLOSION       = 209471
};

enum IlgynothTexts
{
    SAY_AGGRO                       = 0,
    SAY_HEART                       = 1,
    SAY_HEART_AGAIN                 = 2,
    SAY_LOW_HEALTH                  = 3,
    EMOTE_RECONSTITUTION            = 4,
    SAY_RECONSTITUTED               = 5,
    SAY_DEATH                       = 6,

    EMOTE_HORROR                    = 0,            // the Eye
    EMOTE_GROUND_SLAM               = 0             // a Dominator Tentacle
};

enum IlgynothEvents
{
    EVENT_CHAMBER                   = 1,
    EVENT_WAVE,
    EVENT_CURSED_BLOOD,
    EVENT_HEART_SHUTS,

    EVENT_GAZE,
    EVENT_FURY,
    EVENT_GROUND_SLAM,
    EVENT_GROUND_SLAM_HIT,
    EVENT_ROAR,
    EVENT_MIND_FLAY,
    EVENT_SPEW_CORRUPTION,
    EVENT_SECOND,
    EVENT_SEEPING_CORRUPTION
};

enum IlgynothActions
{
    ACTION_EYE_HIT                  = ACTION_1,     // to the Eye: an Ichor burst beside it
    ACTION_EYE_DEAD                 = ACTION_2,     // to the heart
    ACTION_ICHOR_INSIDE             = ACTION_3      // to the heart: an Ichor got into the chamber
};

Position const HallCenter           = { -12830.0f, 12318.0f, -249.0f, 0.0f };
float const HallRadius              = 110.0f;

Position const EyePlace             = { -12818.1f, 12328.3f, -245.72f, 3.79f };
Position const HorrorPlace          = { -12833.5f, 12317.3f, -250.2f, 3.73f };
Position const DominatorPlaces[2]   =
{
    { -12848.88f, 12332.33f, -249.97f, 3.73f },
    { -12814.46f, 12288.64f, -248.52f, 3.73f }
};

// Floor in front of the Eye where tentacles grow.
Position const TentaclePlaces[]     =
{
    { -12840.4f, 12297.1f, -251.92f, 1.0f },
    { -12822.7f, 12281.8f, -250.72f, 1.2f },
    { -12848.9f, 12327.6f, -250.40f, 0.2f },
    { -12837.4f, 12314.9f, -250.81f, 0.7f },
    { -12824.1f, 12300.7f, -248.79f, 1.3f },
    { -12854.7f, 12310.2f, -252.30f, 0.5f },
    { -12861.6f, 12319.4f, -252.85f, 0.2f },
    { -12842.2f, 12285.1f, -253.12f, 1.0f },
    { -12858.0f, 12298.5f, -253.22f, 0.6f },
    { -12852.0f, 12290.9f, -253.25f, 0.8f }
};

// Where players are set down outside and inside the chamber.
Position const OutsidePlace         = { -12834.0f, 12314.0f, -249.5f, 0.75f };
Position const InsidePlace          = { -12803.0f, 12342.0f, -244.8f, 0.75f };

// The chamber lies behind the Eye.
Position const Mouth                = { -12816.82f, 12329.06f, -246.30f, 3.73f };
Position const HeartPlace           = { -12793.0f, 12352.53f, -244.93f, 0.0f };

bool IsInsideChamber(Position const& place)
{
    float const x = place.GetPositionX() - Mouth.GetPositionX();
    float const y = place.GetPositionY() - Mouth.GetPositionY();
    return x * std::cos(Mouth.GetOrientation()) + y * std::sin(Mouth.GetOrientation()) < 0.0f
        && place.GetExactDist2d(HeartPlace.GetPositionX(), HeartPlace.GetPositionY()) < 45.0f
        && std::abs(place.GetPositionZ() - HeartPlace.GetPositionZ()) < 15.0f;
}

struct Wave
{
    uint32 Second;          // of the phase before the Eye
    uint32 Entry;
    uint8 Count;
};

Wave const FirstWaves[]             =
{
    { 21,  NPC_DEATHGLARE_TENTACLE, 1 },
    { 60,  NPC_NIGHTMARE_HORROR,    1 },
    { 79,  NPC_CORRUPTOR_TENTACLE,  2 },
    { 84,  NPC_DEATHGLARE_TENTACLE, 2 },
    { 168, NPC_DEATHGLARE_TENTACLE, 1 },
    { 174, NPC_CORRUPTOR_TENTACLE,  2 },
    { 209, NPC_CORRUPTOR_TENTACLE,  1 },
    { 223, NPC_DEATHGLARE_TENTACLE, 1 }
};

Wave const LaterWaves[]             =
{
    { 21,  NPC_DEATHGLARE_TENTACLE, 1 },
    { 45,  NPC_CORRUPTOR_TENTACLE,  2 },
    { 95,  NPC_NIGHTMARE_HORROR,    1 },
    { 112, NPC_DEATHGLARE_TENTACLE, 2 },
    { 140, NPC_CORRUPTOR_TENTACLE,  2 },
    { 175, NPC_CORRUPTOR_TENTACLE,  1 },
    { 241, NPC_DEATHGLARE_TENTACLE, 1 },
    { 260, NPC_CORRUPTOR_TENTACLE,  1 },
    { 300, NPC_CORRUPTOR_TENTACLE,  1 }
};

uint32 const BurstsForTheEye        = 20;
float const BurstRange              = 15.0f;
Milliseconds const HeartTime        = 50s;
Milliseconds const TorporTime       = 90s;
float const PoolRadius              = 3.5f;

Creature* GetHeart(InstanceScript* instance)
{
    Creature* heart = FindCreature(instance, DATA_ILGYNOTH);
    return heart && heart->IsAlive() && heart->IsAIEnabled ? heart : nullptr;
}

void TellHeart(InstanceScript* instance, int32 action)
{
    if (Creature* heart = GetHeart(instance))
        heart->AI()->DoAction(action);
}

// A dead tentacle leaves its blood behind. The heart summons it, so it goes with the fight.
void SpillIchors(Creature* tentacle, InstanceScript* instance, uint8 count)
{
    if (instance->GetBossState(DATA_ILGYNOTH) != IN_PROGRESS)
        return;

    if (Creature* heart = GetHeart(instance))
        for (uint8 i = 0; i < count; ++i)
            heart->SummonCreature(NPC_NIGHTMARE_ICHOR, PointFrom(tentacle->GetPosition(), 2.0f, RandomAngle()),
                TEMPSUMMON_CORPSE_TIMED_DESPAWN, 1500);
}
}

struct boss_ilgynoth_dc : public NightmareBossAI
{
    boss_ilgynoth_dc(Creature* creature) : NightmareBossAI(creature, DATA_ILGYNOTH, HallCenter, HallRadius)
    {
        MakeSteadfast(me);
        me->SetCombatMovement(false);
        me->SetReactState(REACT_PASSIVE);
    }

    void Reset() override
    {
        NightmareBossAI::Reset();
        _heartPhases = 0;
        _isHeartOpen = false;
        _isLowHealthSaid = false;
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        SetMembrane(false);

        scheduler.Schedule(1s, [this](TaskContext /*context*/)
        {
            if (!me->IsAlive() || IsFighting() || CountAlive(NPC_EYE_OF_ILGYNOTH))
                return;

            GrowEye();
            GrowDominators();
        });
    }

    void AttackStart(Unit* /*who*/) override { }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_START:
                if (!IsFighting() && me->IsAlive())
                    me->SetInCombatWithZone();
                break;
            case ACTION_EYE_DEAD:
                if (IsFighting() && !_isHeartOpen)
                    OpenHeart();
                break;
            case ACTION_ICHOR_INSIDE:
                if (IsFighting() && _isHeartOpen)
                    me->CastSpell(me, SPELL_REABSORPTION, true);
                break;
            default:
                break;
        }
    }

    void JustEngagedWith(Unit* who) override
    {
        NightmareBossAI::JustEngagedWith(who);
        Talk(SAY_AGGRO);
        ForEachSummon(NPC_EYE_OF_ILGYNOTH, [](Creature* eye) { eye->AI()->DoAction(ACTION_START); });
        ForEachSummon(NPC_DOMINATOR_TENTACLE, [](Creature* tentacle) { tentacle->SetInCombatWithZone(); });
        always.ScheduleEvent(EVENT_CHAMBER, 1s);
        StartWaves();
    }

    void JustDied(Unit* killer) override
    {
        NightmareBossAI::JustDied(killer);
        Talk(SAY_DEATH);
        SetMembrane(true);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*mask*/) override
    {
        // Behind the Eye an area spell still finds it.
        if (!_isHeartOpen)
        {
            damage = 0;
            return;
        }

        if (!_isLowHealthSaid && me->HealthBelowPctDamaged(30, damage))
        {
            _isLowHealthSaid = true;
            Talk(SAY_LOW_HEALTH);
        }
    }

    void UpdateAI(uint32 diff) override
    {
        if (!RunFight(diff))
            return;

        uint32 const limit = 14 * MINUTE * IN_MILLISECONDS;
        CheckBerserk(limit);

        // A shut heart strikes nobody: the fight would go on for good.
        if (!_isHeartOpen && IsTimeUp(limit))
            for (Player* player : Fighters())
                Unit::Kill(me, player);
    }

    // Everything of the heart runs in `always`: its long cast must not hold up anything.
    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_CHAMBER:
                WatchChamber();
                always.ScheduleEvent(EVENT_CHAMBER, 1s);
                break;
            case EVENT_WAVE:
                SendWave();
                break;
            case EVENT_CURSED_BLOOD:
                CastCursedBlood();
                always.ScheduleEvent(EVENT_CURSED_BLOOD, 15s);
                break;
            case EVENT_HEART_SHUTS:
                ShutHeart();
                break;
            default:
                break;
        }
    }

protected:
    void CleanUp() override
    {
        for (uint32 spellId : { SPELL_CURSED_BLOOD, SPELL_SPEW_CORRUPTION, SPELL_NIGHTMARE_CORRUPTION_HIT,
            SPELL_FIXATE })
            RemoveAuraFromPlayers(me, spellId);
    }

private:
    void SetMembrane(bool isOpen)
    {
        if (GameObject* membrane = FindObject(instance, DATA_HEART_MEMBRANE))
            membrane->SetGoState(isOpen ? GO_STATE_ACTIVE : GO_STATE_READY);
    }

    void GrowEye()
    {
        me->SummonCreature(NPC_EYE_OF_ILGYNOTH, EyePlace, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 4000);
    }

    void GrowDominators()
    {
        for (Position const& place : DominatorPlaces)
        {
            Creature* tentacle = me->SummonCreature(NPC_DOMINATOR_TENTACLE, place, TEMPSUMMON_CORPSE_TIMED_DESPAWN,
                5000);
            if (tentacle && IsFighting())
                tentacle->SetInCombatWithZone();
        }
    }

    void StartWaves()
    {
        _wave = 0;
        std::vector<Wave> const waves = Waves();
        always.ScheduleEvent(EVENT_WAVE, Seconds(waves.front().Second));
    }

    std::vector<Wave> Waves() const
    {
        return _heartPhases ? std::vector<Wave>(std::begin(LaterWaves), std::end(LaterWaves))
            : std::vector<Wave>(std::begin(FirstWaves), std::end(FirstWaves));
    }

    void SendWave()
    {
        std::vector<Wave> const waves = Waves();
        if (_wave >= waves.size())
        {
            // The raid takes its time: one more every minute.
            Grow(roll_chance_i(50) ? NPC_DEATHGLARE_TENTACLE : NPC_CORRUPTOR_TENTACLE, 1);
            always.ScheduleEvent(EVENT_WAVE, 60s);
            return;
        }

        Grow(waves[_wave].Entry, waves[_wave].Count);
        ++_wave;
        always.ScheduleEvent(EVENT_WAVE, _wave < waves.size()
            ? Seconds(waves[_wave].Second - waves[_wave - 1].Second) : 60s);
    }

    void Grow(uint32 entry, uint8 count)
    {
        if (entry == NPC_NIGHTMARE_HORROR)
        {
            ForEachSummon(NPC_EYE_OF_ILGYNOTH, [](Creature* eye) { eye->AI()->Talk(EMOTE_HORROR); });
            me->SummonCreature(NPC_NIGHTMARE_HORROR, HorrorPlace, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5000);
            return;
        }

        std::vector<Position> places(std::begin(TentaclePlaces), std::end(TentaclePlaces));
        Acore::Containers::RandomShuffle(places);
        for (Position const& place : places)
        {
            if (!count)
                break;

            // Not on top of another one.
            if (IsNearTentacle(place) && places.size() > count)
                continue;

            --count;
            if (Creature* tentacle = me->SummonCreature(entry, place, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5000))
                tentacle->SetInCombatWithZone();
        }
    }

    bool IsNearTentacle(Position const& place) const
    {
        for (ObjectGuid const& guid : summons)
            if (guid.GetEntry() == NPC_DOMINATOR_TENTACLE || guid.GetEntry() == NPC_DEATHGLARE_TENTACLE
                || guid.GetEntry() == NPC_CORRUPTOR_TENTACLE)
                if (Creature* tentacle = me->GetMap()->GetCreature(guid))
                    if (tentacle->IsAlive() && tentacle->GetExactDist2d(&place) < 8.0f)
                        return true;

        return false;
    }

    void OpenHeart()
    {
        _isHeartOpen = true;
        _openTime = _fightTime;
        ++_heartPhases;
        always.CancelEvent(EVENT_WAVE);
        SetMembrane(true);
        me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        me->SetInCombatWithZone();
        Talk(_heartPhases == 1 ? SAY_HEART : SAY_HEART_AGAIN);

        if (IsMostlyBots(me->GetMap()))
            for (uint32 entry : { NPC_DOMINATOR_TENTACLE, NPC_DEATHGLARE_TENTACLE, NPC_CORRUPTOR_TENTACLE,
                NPC_NIGHTMARE_HORROR, NPC_NIGHTMARE_ICHOR })
                ForEachSummon(entry, [](Creature* creature) { creature->DespawnOrUnsummon(500ms); });

        bool const isLast = IsLastHeart();
        me->CastSpell(me, isLast ? SPELL_FINAL_TORPOR : SPELL_DARK_RECONSTITUTION, false);
        always.ScheduleEvent(EVENT_HEART_SHUTS, isLast ? TorporTime : HeartTime);
        always.ScheduleEvent(EVENT_CURSED_BLOOD, 15s);
    }

    bool IsLastHeart() const
    {
        return _heartPhases >= (IsMostlyBots(me->GetMap()) ? 3 : 2);
    }

    void ShutHeart()
    {
        bool const isLast = IsLastHeart();
        me->InterruptNonMeleeSpells(false);
        always.CancelEvent(EVENT_CURSED_BLOOD);
        for (Player* player : Fighters())
            if (isLast || IsInsideChamber(player->GetPosition()))
                Unit::Kill(me, player);

        // The last one ended the fight.
        if (!IsFighting() || isLast)
            return;

        _isHeartOpen = false;
        Talk(SAY_RECONSTITUTED);
        SetMembrane(false);
        me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        GrowEye();
        ForEachSummon(NPC_EYE_OF_ILGYNOTH, [](Creature* eye)
        {
            if (eye->IsAlive())
                eye->AI()->DoAction(ACTION_START);
        });
        GrowDominators();
        StartWaves();
    }

    // Nobody stays in the shut chamber. Bots need help on the way in and out.
    void WatchChamber()
    {
        uint32 const openFor = _fightTime - _openTime;
        bool const isLast = IsLastHeart();
        uint32 const shutsAfter = uint32((isLast ? TorporTime : HeartTime).count());
        if (_isHeartOpen && !_isWarned && openFor + 6 * IN_MILLISECONDS > shutsAfter)
            Talk(EMOTE_RECONSTITUTION);
        _isWarned = _isHeartOpen && openFor + 6 * IN_MILLISECONDS > shutsAfter;

        for (Player* player : Fighters())
        {
            bool const isInside = IsInsideChamber(player->GetPosition());
            if (!_isHeartOpen)
            {
                if (isInside)
                    BringTo(player, OutsidePlace, 5.0f);
                continue;
            }

            if (!IsBot(player) || isLast)
                continue;

            bool const isTimeToLeave = openFor + 3500 > shutsAfter;
            if (isInside && isTimeToLeave)
                BringTo(player, OutsidePlace, 6.0f);
            else if (!isInside && !isTimeToLeave && openFor > 8 * IN_MILLISECONDS)
                BringTo(player, InsidePlace, 4.0f);
        }

        if (_isHeartOpen && isLast && openFor > 8 * IN_MILLISECONDS)
            for (Player* player : Fighters())
                if (IsBot(player) && !IsInsideChamber(player->GetPosition()))
                    BringTo(player, InsidePlace, 4.0f);
    }

    void CastCursedBlood()
    {
        std::vector<Player*> victims = Fighters();
        std::erase_if(victims, [](Player* player) { return !IsInsideChamber(player->GetPosition()); });
        Acore::Containers::RandomShuffle(victims);
        std::size_t const count = OnePer(me->GetMap(), 5, 2, 5);
        if (victims.size() > count)
            victims.resize(count);

        for (Player* victim : victims)
            MarkThen(victim, SPELL_CURSED_BLOOD, 8s, [this](Player* player)
            {
                player->CastSpell(player, SPELL_CURSED_BLOOD_EXPLOSION, true);
                for (Player* other : GetFighters(me->GetMap(), player->GetPosition(), 11.0f))
                    if (other != player)
                        HitSparing(me, other, SPELL_CURSED_BLOOD_EXPLOSION, 6);
            });
    }

    uint32 _openTime = 0;
    std::size_t _wave = 0;
    uint8 _heartPhases = 0;
    bool _isHeartOpen = false;
    bool _isWarned = false;
    bool _isLowHealthSaid = false;
};

// The Eye: shoots at the raid, and loses a twentieth of its health with every Ichor that bursts beside it.
struct npc_ilgynoth_eye_dc : public ScriptedAI
{
    npc_ilgynoth_eye_dc(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript())
    {
        me->SetCombatMovement(false);
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
    }

    void Reset() override
    {
        DoCastSelf(SPELL_STUFF_OF_NIGHTMARES, true);
    }

    void AttackStart(Unit* /*who*/) override { }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void DoAction(int32 action) override
    {
        if (action == ACTION_START)
        {
            me->SetInCombatWithZone();
            _instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
            _events.ScheduleEvent(EVENT_GAZE, 3s);
        }
        else if (action == ACTION_EYE_HIT && !_isDead)
        {
            if (++_bursts < BurstsForTheEye)
            {
                me->SetHealth(me->GetMaxHealth() - me->GetMaxHealth() / BurstsForTheEye * _bursts);
                return;
            }

            me->KillSelf();
        }
    }

    // By the bursts, or by what area spells have taken off it.
    void JustDied(Unit* /*killer*/) override
    {
        _isDead = true;
        _instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        TellHeart(_instance, ACTION_EYE_DEAD);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!me->IsAlive() || _instance->GetBossState(DATA_ILGYNOTH) != IN_PROGRESS)
            return;

        _events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING) || _events.ExecuteEvent() != EVENT_GAZE)
            return;

        for (Player* player : PickVictims(me, 120.0f, 1))
            DoCast(player, SPELL_NIGHTMARE_GAZE);
        _events.ScheduleEvent(EVENT_GAZE, 2s, 3s);
    }

private:
    InstanceScript* const _instance;
    EventMap _events;
    uint32 _bursts = 0;
    bool _isDead = false;
};

// What the tentacles and the Horror have in common: they call the heart into the fight and bleed.
struct IlgynothTentacleAI : public NightmareAddAI
{
    IlgynothTentacleAI(Creature* creature, uint8 ichors, bool isRooted = true) :
        NightmareAddAI(creature), _ichors(ichors)
    {
        if (!isRooted)
            return;

        MakeSteadfast(me);
        me->SetCombatMovement(false);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        TellHeart(instance, ACTION_START);
        StartFight();
    }

    void JustDied(Unit* /*killer*/) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        SpillIchors(me, instance, _ichors);
    }

protected:
    virtual void StartFight() = 0;

private:
    uint8 const _ichors;
};

struct npc_ilgynoth_dominator_dc : public IlgynothTentacleAI
{
    npc_ilgynoth_dominator_dc(Creature* creature) : IlgynothTentacleAI(creature, 2) { }

    void DamageDealt(Unit* victim, uint32& damage, DamageEffectType type, SpellSchoolMask schoolMask) override
    {
        // Its flurry of eight blows.
        if (type == SPELL_DIRECT_DAMAGE && _isFury)
            damage = uint32(SpareBot(victim, int32(damage), 12));
        else
            IlgynothTentacleAI::DamageDealt(victim, damage, type, schoolMask);
    }

    void UpdateAI(uint32 diff) override
    {
        if (_aimed.IsRunning(me))
        {
            events.Update(diff);
            return;
        }

        _isFury = _isFury && me->HasUnitState(UNIT_STATE_CASTING);
        IlgynothTentacleAI::UpdateAI(diff);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_FURY:
                if (Unit* victim = me->GetVictim())
                    if (me->IsWithinMeleeRange(victim))
                    {
                        _isFury = true;
                        DoCastVictim(SPELL_NIGHTMARISH_FURY);
                    }
                events.ScheduleEvent(EVENT_FURY, 11s);
                break;
            case EVENT_GROUND_SLAM:
                CastGroundSlam();
                events.ScheduleEvent(EVENT_GROUND_SLAM, 20500ms);
                break;
            case EVENT_GROUND_SLAM_HIT:
                Slam();
                break;
            case EVENT_ROAR:
                if (!IsAnybodyInReach())
                    DoCastSelf(SPELL_RUPTURING_ROAR);
                events.ScheduleEvent(EVENT_ROAR, IsMostlyBots(me->GetMap()) ? 9s : 3s);
                break;
            default:
                break;
        }
    }

protected:
    void StartFight() override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        events.ScheduleEvent(EVENT_FURY, 6s);
        events.ScheduleEvent(EVENT_GROUND_SLAM, 12s);
        events.ScheduleEvent(EVENT_ROAR, 8s);
    }

private:
    bool IsAnybodyInReach() const
    {
        for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), 30.0f))
            if (me->IsWithinMeleeRange(player))
                return true;

        return false;
    }

    void CastGroundSlam()
    {
        for (Player* player : PickVictims(me, 40.0f, 1))
        {
            _angle = me->GetAngle(player);
            if (_aimed.Start(me, _angle, SPELL_GROUND_SLAM))
            {
                Talk(EMOTE_GROUND_SLAM, player);
                events.ScheduleEvent(EVENT_GROUND_SLAM_HIT, 2s);
            }
        }
    }

    void Slam()
    {
        for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), 40.0f))
            if (DistanceToRay(me->GetPosition(), _angle, player->GetPosition()) < 3.5f)
            {
                StrikeFor(me, player, SPELL_GROUND_SLAM, HitValueOf(me, SPELL_GROUND_SLAM, EFFECT_1));
                if (player->IsAlive() && player != me->GetVictim())
                    PushFrom(me->GetPosition(), player, 8.0f, 10.0f);
            }
    }

    AimedCast _aimed;
    float _angle = 0.0f;
    bool _isFury = false;
};

struct npc_ilgynoth_deathglare_dc : public IlgynothTentacleAI
{
    npc_ilgynoth_deathglare_dc(Creature* creature) : IlgynothTentacleAI(creature, 2) { }

    void ExecuteEvent(uint32 /*eventId*/) override
    {
        for (Player* player : PickVictims(me, 100.0f, 1))
            DoCast(player, SPELL_MIND_FLAY);
        events.ScheduleEvent(EVENT_MIND_FLAY, 2s);
    }

protected:
    void StartFight() override
    {
        events.ScheduleEvent(EVENT_MIND_FLAY, 1500ms);
    }
};

struct npc_ilgynoth_corruptor_dc : public IlgynothTentacleAI
{
    npc_ilgynoth_corruptor_dc(Creature* creature) : IlgynothTentacleAI(creature, 1) { }

    void ExecuteEvent(uint32 /*eventId*/) override
    {
        for (Player* player : PickVictims(me, 100.0f, 1, SPELL_SPEW_CORRUPTION))
            DoCast(player, SPELL_SPEW_CORRUPTION);
        events.ScheduleEvent(EVENT_SPEW_CORRUPTION, 1500ms);
    }

protected:
    void StartFight() override
    {
        events.ScheduleEvent(EVENT_SPEW_CORRUPTION, 1500ms);
    }
};

struct npc_ilgynoth_horror_dc : public IlgynothTentacleAI
{
    npc_ilgynoth_horror_dc(Creature* creature) : IlgynothTentacleAI(creature, 4, false)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        SetEnergy(me, 0);
        _scheduler.Schedule(5s, [this](TaskContext /*context*/)
        {
            // It has come out of the ground.
            me->SetReactState(REACT_AGGRESSIVE);
            me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
            me->SetInCombatWithZone();
        });
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
        IlgynothTentacleAI::UpdateAI(diff);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_SECOND:
                _energy += 10;
                if (_energy > 100)
                {
                    _energy = 0;
                    CastEyeOfFate();
                }
                SetEnergy(me, _energy);
                events.ScheduleEvent(EVENT_SECOND, 1s);
                break;
            case EVENT_SEEPING_CORRUPTION:
                PlacePool(me, me->GetPosition(), PoolRadius, IsMostlyBots(me->GetMap()) ? 15s : 60s,
                    SPELL_NIGHTMARE_CORRUPTION, SPELL_NIGHTMARE_CORRUPTION_HIT, 4);
                events.ScheduleEvent(EVENT_SEEPING_CORRUPTION, 5s);
                break;
            default:
                break;
        }
    }

protected:
    void StartFight() override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        events.ScheduleEvent(EVENT_SECOND, 1s);
        events.ScheduleEvent(EVENT_SEEPING_CORRUPTION, 5s);
    }

private:
    // A beam through the one it fights, worse with every one before.
    void CastEyeOfFate()
    {
        Unit* victim = me->GetVictim();
        if (!victim)
            return;

        float const angle = me->GetAngle(victim);
        float const perStack = float(ValueOf(me, SPELL_EYE_OF_FATE, EFFECT_1)) / 100.0f;
        for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), 100.0f))
            if (player == victim || DistanceToRay(me->GetPosition(), angle, player->GetPosition()) < 2.5f)
                HitSparing(me, player, SPELL_EYE_OF_FATE, player == victim ? 45 : 25,
                    1.0f + perStack * StacksOf(player, SPELL_EYE_OF_FATE));
        if (victim->IsAlive())
        {
            me->CastSpell(victim, SPELL_EYE_OF_FATE, true);
            RelieveTank(me, SPELL_EYE_OF_FATE, 2, 60.0f);
        }
    }

    TaskScheduler _scheduler;
    int32 _energy = 0;
};

// It runs after one player. When it is beaten it stays where it is and bursts.
struct npc_ilgynoth_ichor_dc : public ScriptedAI
{
    npc_ilgynoth_ichor_dc(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript())
    {
        MakeSteadfast(me);
        me->ApplySpellImmune(0, IMMUNITY_MECHANIC, MECHANIC_ROOT, true);
        me->ApplySpellImmune(0, IMMUNITY_STATE, SPELL_AURA_MOD_TAUNT, true);
        me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_ATTACK_ME, true);
        me->SetReactState(REACT_PASSIVE);
    }

    void Reset() override
    {
        DoCastSelf(SPELL_UNSETTLED_BLOOD, true);
    }

    void AttackStart(Unit* /*who*/) override { }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*mask*/) override
    {
        if (damage < me->GetHealth())
            return;

        // No damage kills it, only its own burst.
        damage = me->GetHealth() - 1;
        _isBeaten = true;
    }

    void UpdateAI(uint32 diff) override
    {
        if (!me->IsAlive() || _instance->GetBossState(DATA_ILGYNOTH) != IN_PROGRESS)
            return;

        if (_burstTime)
        {
            if (_burstTime > diff)
                _burstTime -= diff;
            else
                Burst();
            return;
        }

        if (_isBeaten)
        {
            // A raid of bots beats it within a second, before it has picked anybody.
            if (_target.IsEmpty() && IsMostlyBots(me->GetMap()))
                _isBotsIchor = true;

            ReleaseTarget();
            me->AttackStop();
            me->GetMotionMaster()->Clear();
            me->GetMotionMaster()->MoveIdle();
            me->StopMoving();
            DoCastSelf(SPELL_NIGHTMARE_EXPLOSION);
            _burstTime = 2600;
            return;
        }

        if (_timer > diff)
            _timer -= diff;
        else
        {
            _timer = 1000;
            if (IsInsideChamber(me->GetPosition()))
            {
                TellHeart(_instance, ACTION_ICHOR_INSIDE);
                ReleaseTarget();
                me->DespawnOrUnsummon();
                return;
            }
            Follow();
        }

        if (!_isBotsIchor)
            DoMeleeAttackIfReady();
    }

private:
    void ReleaseTarget()
    {
        if (Player* target = ObjectAccessor::GetPlayer(*me, _target))
            target->RemoveAurasDueToSpell(SPELL_FIXATE, me->GetGUID());
        _target.Clear();
    }

    void Follow()
    {
        Player* target = ObjectAccessor::GetPlayer(*me, _target);
        if (target && target->IsAlive() && target->IsWithinDist2d(&HallCenter, HallRadius))
            return;

        ReleaseTarget();
        std::vector<Player*> const targets = PickVictims(me, 120.0f, 1);
        if (targets.empty())
            return;

        target = targets.front();
        _target = target->GetGUID();
        _isBotsIchor = IsBot(target);
        me->SetInCombatWithZone();
        me->AddAura(SPELL_FIXATE, target);
        if (_isBotsIchor)
        {
            // A bot does not lead it anywhere.
            me->AttackStop();
            SendTo(me, PointFrom(EyePlace, frand(7.0f, 11.0f), EyePlace.GetOrientation() + frand(-0.6f, 0.6f)));
            return;
        }

        me->Attack(target, true);
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MoveChase(target);
    }

    void Burst()
    {
        Creature* eye = FindCreature(_instance, DATA_EYE_OF_ILGYNOTH);
        if (eye && eye->IsAlive() && eye->IsAIEnabled && (_isBotsIchor || me->IsWithinDist2d(eye, BurstRange)))
            eye->AI()->DoAction(ACTION_EYE_HIT);
        me->DespawnOrUnsummon(500ms);
        _burstTime = 60000;
    }

    InstanceScript* const _instance;
    ObjectGuid _target;
    uint32 _timer = 1000;
    uint32 _burstTime = 0;
    bool _isBeaten = false;
    bool _isBotsIchor = false;
};

// 208929 - Spew Corruption: whoever has it lays a pool every two seconds.
class spell_ilgynoth_spew_corruption_dc : public AuraScript
{
    PrepareAuraScript(spell_ilgynoth_spew_corruption_dc);

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        PreventDefaultAction();
        Unit* caster = GetCaster();
        Player* player = GetTarget()->ToPlayer();
        if (!caster || !caster->IsCreature() || !player)
            return;

        // A bot would stand in its own pools.
        bool const isBot = IsBot(player);
        Position const place = isBot ? PointFrom(player->GetPosition(), 7.0f, RandomAngle()) : player->GetPosition();
        PlacePool(caster->ToCreature(), place, PoolRadius, isBot ? 20s : 60s, SPELL_NIGHTMARE_CORRUPTION,
            SPELL_NIGHTMARE_CORRUPTION_HIT, 4);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_ilgynoth_spew_corruption_dc::HandlePeriodic, EFFECT_1,
            SPELL_AURA_PERIODIC_DUMMY);
    }
};

void AddSC_dc_boss_ilgynoth()
{
    RegisterNightmareCreatureAI(boss_ilgynoth_dc);
    RegisterNightmareCreatureAI(npc_ilgynoth_eye_dc);
    RegisterNightmareCreatureAI(npc_ilgynoth_dominator_dc);
    RegisterNightmareCreatureAI(npc_ilgynoth_deathglare_dc);
    RegisterNightmareCreatureAI(npc_ilgynoth_corruptor_dc);
    RegisterNightmareCreatureAI(npc_ilgynoth_horror_dc);
    RegisterNightmareCreatureAI(npc_ilgynoth_ichor_dc);
    RegisterSpellScript(spell_ilgynoth_spew_corruption_dc);
}
