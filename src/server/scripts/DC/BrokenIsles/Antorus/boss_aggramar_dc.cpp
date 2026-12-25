/*
 * Antorus, the Burning Throne - Aggramar
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/AntorusTheBurningThrone/boss_aggramar.cpp at 9fa16d1ff).
 * LegionCore is GPL-2.0-or-later.
 *
 *   boss_antorus_aggramar              creature 121975
 *   npc_antorus_ember_of_taeshalach    creature 122532
 *   npc_antorus_flame_of_taeshalach    creature 121985
 *   spell_antorus_look                 spell 245994, 244686, 245769, 244912, 244033
 *
 * At full energy he does five blows in a row: Foe Breaker, Flame Rend, Foe Breaker, Flame Rend, Searing Tempest. At 80
 * and at 40 percent he goes to the middle of the room and shields himself until two Flames of Taeshalach are dead;
 * Embers walk towards him from the edge meanwhile, and each that reaches him burns the whole raid.
 *
 * DC deltas vs LegionCore:
 *   * His sword hits a second tank who stands near the first. Without one it hits any second player, or the first
 *     again; bots who are no tanks are left out.
 *   * Flame Rend is shared by the players in front of him. Bots do not gather there: in a raid that is mostly bots
 *     all of them within 40 yards share it.
 *   * Whoever is caught by Searing Tempest is confused for 5 seconds, a bot for 2.
 *   * An Ember's eruption takes at most a tenth of a bot's health, that of the next ones less. On heroic an Ember melts
 *     only once if the raid is mostly bots; the second time it dies.
 *   * The Mythic form (empowered blows, Ravenous Blaze, catalyzed Embers) is not ported. The time limit is ours: 10
 *     minutes.
 */

#include "antorus_dc.h"

using namespace Antorus;
using namespace DCAntorus;

namespace
{
enum AggramarSpells
{
    SPELL_BERSERK               = 26662,        // stock
    SPELL_TAESHALACHS_REACH     = 245990,
    SPELL_TECHNIQUE             = 244688,

    SPELL_FOE_BREAKER_CAST      = 245458,
    SPELL_FOE_BREAKER           = 244291,
    SPELL_FLAME_REND_CAST       = 245463,
    SPELL_FLAME_REND            = 244033,
    SPELL_BURNING_RAGE          = 244713,
    SPELL_SEARING_TEMPEST_CAST  = 245301,
    SPELL_SEARING_TEMPEST       = 246014,

    SPELL_SCORCHING_BLAZE_LOOK  = 245994,
    SPELL_SCORCHING_BLAZE       = 245995,
    SPELL_WAKE_OF_FLAME_CAST    = 244693,
    SPELL_WAKE_OF_FLAME_LOOK    = 244718,       // look
    SPELL_WAKE_OF_FLAME         = 244736,
    SPELL_FLARE                 = 245391,
    SPELL_EMPOWERED_FLARE       = 245392,

    SPELL_CORRUPT_AEGIS         = 244894,
    SPELL_CORRUPT_AEGIS_BURN    = 254022,
    SPELL_SUMMON_EMBER          = 245056,       // look
    SPELL_METEOR_SMALL          = 245767,       // missiles, 244686 and 245769 where they land
    SPELL_METEOR_BIG            = 245920,
    SPELL_METEOR                = 244686,

    SPELL_BLAZING_ERUPTION      = 244912,
    SPELL_MOLTEN_REMNANTS_LOOK  = 245905,       // look
    SPELL_MOLTEN_REMNANTS       = 245916,
    SPELL_FLAME_SPAWN           = 245088,
    SPELL_UNCHECKED_FLAME       = 245632
};

enum AggramarTexts
{
    SAY_AGGRO                   = 0,
    SAY_WAKE_OF_FLAME           = 1,
    SAY_TECHNIQUE               = 3,
    SAY_FIRST_SHIELD            = 4,
    SAY_PHASE_2                 = 5,
    SAY_FLARE                   = 6,
    SAY_SECOND_SHIELD           = 7,
    SAY_PHASE_3                 = 8,
    SAY_DEATH                   = 9
};

enum AggramarEvents
{
    EVENT_SECOND                = 1,
    EVENT_COMBO,
    EVENT_SCORCHING_BLAZE,
    EVENT_WAKE_OF_FLAME,
    EVENT_FLARE,
    EVENT_SUMMON_FLAMES,
    EVENT_METEOR,
    EVENT_WAKE_AT_SOMEBODY
};

enum AggramarActions
{
    ACTION_EMBER_ARRIVED        = ACTION_1,
    ACTION_FLAME_DIED           = ACTION_2
};

float const RoomRadius          = 55.0f;
float const AegisRadius         = 12.0f;
float const PoolRadius          = 8.0f;

Position const RoomCenter       = { -12634.27f, -2254.40f, 2514.26f, 4.71f };

uint32 const FlareMissiles[2][3] = { { 245924, 245926, 245927 }, { 246051, 246052, 246053 } };
float const FlareRadius[3]      = { 12.0f, 15.0f, 18.0f };
}

// 121975 - Aggramar
struct boss_antorus_aggramar : public AntorusBossAI
{
    boss_antorus_aggramar(Creature* creature) : AntorusBossAI(creature, DATA_AGGRAMAR, RoomCenter, RoomRadius) { }

    void Reset() override
    {
        AntorusBossAI::Reset();
        _phase = 1;
        _isShielded = false;
        _isWalking = false;
        _energy = 0;
        _blow = 0;
        _flames = 0;
        _eruptions = 0;
        _aegisTimer = 0;
        _isBerserk = false;
        me->SetReactState(REACT_AGGRESSIVE);
        me->SetControlled(false, UNIT_STATE_ROOT);
        SetEnergy(me, 0);
    }

    void JustEngagedWith(Unit* who) override
    {
        AntorusBossAI::JustEngagedWith(who);
        DCPandaria::SayIfText(me, SAY_AGGRO);
        events.ScheduleEvent(EVENT_SECOND, 1s);
        ScheduleAttacks();
    }

    void JustDied(Unit* killer) override
    {
        AntorusBossAI::JustDied(killer);
        DCPandaria::SayIfText(me, SAY_DEATH);
    }

    void DoAction(int32 action) override
    {
        if (!IsFighting())
            return;

        if (action == ACTION_EMBER_ARRIVED)
        {
            // Each one within a quarter of a minute hits harder than the last.
            ++_eruptions;
            scheduler.Schedule(15s, [this](TaskContext /*context*/) { if (_eruptions) --_eruptions; });
            for (Player* player : Fighters())
            {
                StrikeSparing(me, player, SPELL_BLAZING_ERUPTION, std::max(10 / int32(_eruptions), 3),
                    float(_eruptions));
                if (player->IsAlive() && (!IsBot(player) || !HasAuraFor(player, SPELL_BLAZING_ERUPTION)))
                    me->AddAura(SpellFor(me, SPELL_BLAZING_ERUPTION), player);
            }
        }
        else if (action == ACTION_FLAME_DIED && _isShielded && _flames && !--_flames)
            EndShield();
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType type, SpellSchoolMask school) override
    {
        AntorusBossAI::DamageTaken(attacker, damage, type, school);
        if (_phase < 3 && !_isShielded && me->HealthBelowPctDamaged(_phase == 1 ? 80 : 40, damage))
            StartShield();
    }

    void UpdateAI(uint32 diff) override
    {
        if (!RunFight(diff))
            return;

        if (_isShielded)
        {
            UpdateShield(diff);
            while (uint32 eventId = events.ExecuteEvent())
                ExecuteEvent(eventId);
            return;
        }

        if (!_blow)
        {
            // A hundred of it in 36 seconds.
            _energy = std::min<uint32>(_energy + diff, 36000);
            SetEnergy(me, _energy / 360);
            if (_energy >= 36000 && !me->HasUnitState(UNIT_STATE_CASTING))
                StartCombo();
        }

        RunEvents();
        if (_isShielded || me->HasUnitState(UNIT_STATE_CASTING) || !me->isAttackReady()
            || !me->IsWithinMeleeRange(me->GetVictim()))
            return;

        DoMeleeAttackIfReady();
        Reach();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_SECOND:
                if (!_isBerserk && IsTimeUp(10 * MINUTE * IN_MILLISECONDS))
                {
                    _isBerserk = true;
                    DoCastSelf(SPELL_BERSERK, true);
                }
                if (!_isShielded)
                    RelieveTank(me, SPELL_FOE_BREAKER, 1, 40.0f);
                events.Repeat(1s);
                break;
            case EVENT_COMBO:
                Blow();
                break;
            case EVENT_SCORCHING_BLAZE:
                ScorchingBlaze();
                events.Repeat(6500ms);
                break;
            case EVENT_WAKE_OF_FLAME:
                DCPandaria::SayIfText(me, SAY_WAKE_OF_FLAME);
                DoCastVictim(SPELL_WAKE_OF_FLAME_CAST);
                scheduler.Schedule(2s, [this](TaskContext /*context*/)
                {
                    for (int8 i = -1; i <= 1; ++i)
                        WakeOfFlame(me->GetPosition(), me->GetOrientation() + 1.57f * i);
                });
                events.Repeat(24s);
                break;
            case EVENT_FLARE:
                Flares();
                events.Repeat(15s);
                break;
            case EVENT_SUMMON_FLAMES:
                SummonFlames();
                break;
            case EVENT_METEOR:
                Meteor();
                events.Repeat(2s);
                break;
            case EVENT_WAKE_AT_SOMEBODY:
                for (Player* player : PickVictims(me, RoomRadius, 1))
                    WakeOfFlame(me->GetPosition(), me->GetAngle(player));
                events.Repeat(3s);
                break;
            default:
                break;
        }
    }

protected:
    void CleanUp() override
    {
        for (uint32 aura : { SPELL_TAESHALACHS_REACH, SPELL_FOE_BREAKER, SPELL_SEARING_TEMPEST, SPELL_WAKE_OF_FLAME,
            SPELL_BLAZING_ERUPTION, SPELL_MOLTEN_REMNANTS })
            RemoveAuraFromPlayers(me, aura);
    }

private:
    void ScheduleAttacks()
    {
        events.RescheduleEvent(EVENT_SCORCHING_BLAZE, 6s);
        if (_phase == 1)
            events.RescheduleEvent(EVENT_WAKE_OF_FLAME, 7s);
        else
            events.RescheduleEvent(EVENT_FLARE, 10s);
    }

    // Every swing goes on to a second one beside the first and makes both take more physical damage.
    void Reach()
    {
        Unit* victim = me->GetVictim();
        if (!victim)
            return;

        bool const isBotRaid = IsMostlyBots(me->GetMap());
        Player* second = nullptr;
        for (Player* player : GetFighters(me->GetMap(), victim->GetPosition(), 10.0f))
        {
            if (player == victim || (IsBot(player) && !IsTank(player)))
                continue;
            if (!second || (IsTank(player) && !IsTank(second))
                || (IsTank(player) == IsTank(second) && me->GetExactDist2d(player) < me->GetExactDist2d(second)))
                second = player;
        }

        if (!second && isBotRaid)
            return;

        me->AttackerStateUpdate(second ? second : victim, BASE_ATTACK, true);
        for (Unit* target : { victim, static_cast<Unit*>(second) })
            if (target && target->IsAlive())
                me->AddAura(SpellFor(me, SPELL_TAESHALACHS_REACH), target);
    }

    void ScorchingBlaze()
    {
        uint32 const size = RaidSize(me->GetMap());
        std::size_t const count = std::min<uint32>(3 + (size > 10 ? (size - 10) / 3 : 0), 9);
        std::vector<Player*> targets = PickVictims(me, RoomRadius, 40);
        std::stable_partition(targets.begin(), targets.end(),
            [this](Player* player) { return me->GetExactDist2d(player) > 12.0f && !IsTank(player); });
        if (targets.size() > count)
            targets.resize(count);

        for (Player* player : targets)
        {
            me->CastSpell(player, SPELL_SCORCHING_BLAZE_LOOK, true);
            ObjectGuid const guid = player->GetGUID();
            for (uint8 i = 1; i <= 3; ++i)
                scheduler.Schedule(Milliseconds(500 * i), [this, guid](TaskContext /*context*/)
                {
                    if (Player* target = ObjectAccessor::GetPlayer(*me, guid))
                        for (Player* victim : GetFighters(me->GetMap(), target->GetPosition(), 3.5f))
                            StrikeSparing(me, victim, SPELL_SCORCHING_BLAZE, 5);
                });
        }
    }

    void WakeOfFlame(Position const& from, float angle)
    {
        SendWave(PointFrom(from, 5.0f, angle), { 80.0f, 14.3f, 0ms, 2.0f, 0.8f, SPELL_WAKE_OF_FLAME_LOOK },
            [this](Player* player, Position const& /*place*/)
        {
            StrikeSparing(me, player, SPELL_WAKE_OF_FLAME, 15);
            if (!player->IsAlive())
                return;

            if (Aura* aura = me->AddAura(SpellFor(me, SPELL_WAKE_OF_FLAME), player))
                if (IsBot(player))
                {
                    aura->SetMaxDuration(4000);
                    aura->SetDuration(4000);
                }
        });
    }

    // Three circles that go off after four seconds. In the last phase each leaves an Ember and waves of fire.
    void Flares()
    {
        DCPandaria::SayIfText(me, SAY_FLARE);
        bool const isEmpowered = _phase == 3;
        std::vector<Player*> const targets = PickVictims(me, RoomRadius, 3);
        for (std::size_t i = 0; i < targets.size(); ++i)
        {
            ObjectGuid const guid = targets[i]->GetGUID();
            scheduler.Schedule(Milliseconds(750 * i + 1), [this, guid, i, isEmpowered](TaskContext /*context*/)
            {
                Player* target = ObjectAccessor::GetPlayer(*me, guid);
                if (!target)
                    return;

                Position const place = target->GetPosition();
                me->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(),
                    FlareMissiles[isEmpowered][i], true);
                PlaceWarning(me, place, 4s, FlareRadius[i]);
                scheduler.Schedule(4s, [this, place, i, isEmpowered](TaskContext /*context*/)
                {
                    if (_isShielded)
                        return;

                    for (Player* player : GetFighters(me->GetMap(), place, FlareRadius[i]))
                        StrikeSparing(me, player, isEmpowered ? SPELL_EMPOWERED_FLARE : SPELL_FLARE, 18);
                    if (!isEmpowered)
                        return;

                    if (place.GetExactDist2d(&RoomCenter) < 45.0f)
                        me->SummonCreature(NPC_EMBER_OF_TAESHALACH, place);
                    float const first = RandomAngle();
                    for (uint8 wave = 0; wave < 3; ++wave)
                        WakeOfFlame(place, first + 2.0944f * wave);
                });
            });
        }
    }

    void StartCombo()
    {
        me->TextEmote("Aggramar unleashes the Taeshalach Technique!", nullptr, true);
        DCPandaria::SayIfText(me, SAY_TECHNIQUE);
        DoCastSelf(SPELL_TECHNIQUE, true);
        _blow = 1;
        _energy = 0;
        SetEnergy(me, 0);
        for (uint32 eventId : { EVENT_SCORCHING_BLAZE, EVENT_WAKE_OF_FLAME, EVENT_FLARE })
            events.CancelEvent(eventId);
        events.ScheduleEvent(EVENT_COMBO, 100ms);
    }

    void Blow()
    {
        switch (_blow++)
        {
            case 1:
            case 3:
                DoCastSelf(SPELL_FOE_BREAKER_CAST);
                After(2750ms, [this]() { FoeBreaker(); });
                break;
            case 2:
            case 4:
                DoCastSelf(SPELL_FLAME_REND_CAST);
                After(2750ms, [this]() { FlameRend(); });
                break;
            case 5:
                me->TextEmote("Searing Tempest! Get away from Aggramar.", nullptr, true);
                DoCastSelf(SPELL_SEARING_TEMPEST_CAST);
                After(6s, [this]() { SearingTempest(); });
                break;
            default:
                _blow = 0;
                RemoveAuraFor(me, SPELL_TECHNIQUE);
                ScheduleAttacks();
                return;
        }
        events.ScheduleEvent(EVENT_COMBO, _blow == 6 ? 7s : 5s);
    }

    // What a blow of the row does when its cast is over, unless he has gone behind his shield.
    void After(Milliseconds time, std::function<void()>&& blow)
    {
        scheduler.Schedule(time, [this, blow = std::move(blow)](TaskContext /*context*/)
        {
            if (!_isShielded && _blow)
                blow();
        });
    }

    // Everybody in front of him within his reach. Whoever was hit by one within half a minute takes six times as much.
    void FoeBreaker()
    {
        int32 const amount = ValueOf(me, SPELL_FOE_BREAKER, EFFECT_1);
        for (Player* player : Fighters())
        {
            if (!me->IsWithinMeleeRange(player) || !me->HasInArc(float(M_PI), player))
                continue;

            int32 const damage = amount * (HasAuraFor(player, SPELL_FOE_BREAKER) ? 6 : 1);
            StrikeFor(me, player, SPELL_FOE_BREAKER, SpareBot(player, damage, player == me->GetVictim() ? 100 : 30));
            if (player->IsAlive())
                me->AddAura(SpellFor(me, SPELL_FOE_BREAKER), player);
        }
    }

    // Shared by all in front of him. If hardly anybody is there, he rages.
    void FlameRend()
    {
        bool const isBotRaid = IsMostlyBots(me->GetMap());
        std::vector<Player*> targets = Fighters();
        std::size_t const size = targets.size();
        std::erase_if(targets, [this, isBotRaid](Player* player)
        {
            if (isBotRaid && IsBot(player))
                return me->GetExactDist2d(player) > 40.0f;

            return me->GetExactDist2d(player) > 25.0f + me->GetCombatReach() || !me->HasInArc(2.8f, player);
        });
        if (Unit* victim = me->GetVictim())
            me->CastSpell(victim, SPELL_FLAME_REND, true);
        if (targets.size() * 4 <= size)
            DoCastSelf(SPELL_BURNING_RAGE, true);
        if (targets.empty())
            return;

        float const part = float(targets.size()) / std::max<std::size_t>(size, 1);
        float const factor = std::max(1.0f, RaidSize(me->GetMap()) / 10.0f) / targets.size();
        int32 const amount = int32(ValueOf(me, SPELL_FLAME_REND, EFFECT_1) * factor);
        for (Player* player : targets)
        {
            StrikeFor(me, player, SPELL_FLAME_REND, SpareBot(player, amount, 35));
            if (player->IsAlive())
                PushFrom(me->GetPosition(), player, 12.0f + 18.0f * (1.0f - part), 8.0f);
        }
    }

    void SearingTempest()
    {
        for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), 35.0f))
        {
            StrikeSparing(me, player, SPELL_SEARING_TEMPEST, 25);
            if (!player->IsAlive())
                continue;

            if (Aura* aura = me->AddAura(SpellFor(me, SPELL_SEARING_TEMPEST), player))
                if (IsBot(player))
                {
                    aura->SetMaxDuration(2000);
                    aura->SetDuration(2000);
                }
        }
    }

    // To the middle of the room; there he stands behind his shield until both Flames are dead.
    void StartShield()
    {
        _isShielded = true;
        _isWalking = true;
        _walkTime = 0;
        _blow = 0;
        _energy = 0;
        _flames = 0;
        _aegisTimer = 0;
        _shieldSeconds = 0;
        _meteors = 0;
        events.Reset();
        events.ScheduleEvent(EVENT_SECOND, 1s);
        me->InterruptNonMeleeSpells(false);
        RemoveAuraFor(me, SPELL_TECHNIQUE);
        SetEnergy(me, 0);
        me->AttackStop();
        me->SetReactState(REACT_PASSIVE);
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MovePoint(1, RoomCenter);
    }

    void UpdateShield(uint32 diff)
    {
        if (_isWalking)
        {
            _walkTime += diff;
            if (me->GetExactDist2d(&RoomCenter) > 2.0f && _walkTime < 8 * IN_MILLISECONDS)
                return;

            _isWalking = false;
            me->SetControlled(true, UNIT_STATE_ROOT);
            DCPandaria::SayIfText(me, _phase == 1 ? SAY_FIRST_SHIELD : SAY_SECOND_SHIELD);
            DoCastSelf(SPELL_CORRUPT_AEGIS, true);
            events.ScheduleEvent(EVENT_SUMMON_FLAMES, 3s);
            if (IsHeroic() || _phase == 2)
                events.ScheduleEvent(EVENT_METEOR, 5s);
            if (IsHeroic() && _phase == 2)
                events.ScheduleEvent(EVENT_WAKE_AT_SOMEBODY, 4s);
            return;
        }

        _aegisTimer += diff;
        if (_aegisTimer < IN_MILLISECONDS)
            return;

        _aegisTimer = 0;
        ++_shieldSeconds;
        for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), AegisRadius))
        {
            StrikeSparing(me, player, SPELL_CORRUPT_AEGIS_BURN, 4);
            if (player->IsAlive() && !IsBot(player))
                PushFrom(me->GetPosition(), player, 10.0f, 7.5f);
        }

        // Both are gone, however that came about. They come three seconds after the shield.
        if (_shieldSeconds >= 8 && !CountAlive(NPC_FLAME_OF_TAESHALACH))
            EndShield();
    }

    void SummonFlames()
    {
        for (uint8 i = 0; i < 2; ++i)
            if (me->SummonCreature(NPC_FLAME_OF_TAESHALACH, PointFrom(RoomCenter, 18.0f, float(M_PI) * i),
                TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5000))
                ++_flames;

        float const first = RandomAngle();
        for (uint8 i = 0; i < 6; ++i)
        {
            Position place = PointFrom(RoomCenter, 45.0f, first + float(M_PI) / 3.0f * i);
            me->UpdateAllowedPositionZ(place.GetPositionX(), place.GetPositionY(), place.m_positionZ);
            me->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), SPELL_SUMMON_EMBER, true);
            scheduler.Schedule(2500ms, [this, place](TaskContext /*context*/)
            {
                if (_isShielded)
                    me->SummonCreature(NPC_EMBER_OF_TAESHALACH, place);
            });
        }
    }

    void EndShield()
    {
        _isShielded = false;
        _flames = 0;
        ++_phase;
        DCPandaria::SayIfText(me, _phase == 2 ? SAY_PHASE_2 : SAY_PHASE_3);
        RemoveAuraFor(me, SPELL_CORRUPT_AEGIS);
        me->SetControlled(false, UNIT_STATE_ROOT);
        me->SetReactState(REACT_AGGRESSIVE);
        events.Reset();
        events.ScheduleEvent(EVENT_SECOND, 1s);
        ScheduleAttacks();
        if (Unit* victim = SelectTarget(SelectTargetMethod::MaxThreat, 0, 2.0f * RoomRadius, true))
            AttackStart(victim);
    }

    // Burning debris on somebody's place, every third one a big one.
    void Meteor()
    {
        bool const isBig = ++_meteors % 3 == 0;
        for (Player* player : PickVictims(me, RoomRadius, 1))
        {
            Position const place = player->GetPosition();
            me->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(),
                isBig ? SPELL_METEOR_BIG : SPELL_METEOR_SMALL, true);
            PlaceWarning(me, place, isBig ? 3s : 2500ms, isBig ? 12.0f : 6.0f);
            scheduler.Schedule(isBig ? 3s : 2500ms, [this, place, isBig](TaskContext /*context*/)
            {
                for (Player* victim : GetFighters(me->GetMap(), place, isBig ? 12.0f : 6.0f))
                {
                    StrikeSparing(me, victim, SPELL_METEOR, 12);
                    if (victim->IsAlive())
                        PushFrom(place, victim, 8.0f, 10.0f);
                }
            });
        }
    }

    uint32 _energy = 0;                         // milliseconds of filling
    uint32 _walkTime = 0;
    uint32 _aegisTimer = 0;
    uint32 _shieldSeconds = 0;
    uint32 _flames = 0;
    uint32 _eruptions = 0;
    uint32 _meteors = 0;
    uint8 _phase = 1;
    uint8 _blow = 0;                            // 1-5: the blow that comes next, 0: no row of blows
    bool _isShielded = false;
    bool _isWalking = false;
    bool _isBerserk = false;
};

// 122532 - Ember of Taeshalach: walks to Aggramar. On heroic it melts when it is struck down and is back after 18
// seconds.
struct npc_antorus_ember_of_taeshalach : public AntorusAddAI
{
    npc_antorus_ember_of_taeshalach(Creature* creature) : AntorusAddAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_KNOCK_BACK, true);
        for (Mechanics mechanic : { MECHANIC_FEAR, MECHANIC_POLYMORPH, MECHANIC_HORROR, MECHANIC_SAPPED,
            MECHANIC_CHARM, MECHANIC_DISORIENTED, MECHANIC_DISTRACT })
            me->ApplySpellImmune(0, IMMUNITY_MECHANIC, mechanic, true);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override { DoZoneInCombat(me, 2.0f * RoomRadius); }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/) override
    {
        if (!me->GetMap()->IsHeroic() || damage < me->GetHealth())
            return;

        if (_hasMolten && !_moltenTime && IsMostlyBots(me->GetMap()))
            return;

        damage = 0;
        if (_moltenTime)
            return;

        _hasMolten = true;
        _moltenTime = 18 * IN_MILLISECONDS;
        me->StopMoving();
        me->GetMotionMaster()->Clear();
        me->RemoveAllAuras();
        me->SetFullHealth();
        me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
        ShowLook(me, SPELL_MOLTEN_REMNANTS_LOOK);
    }

    void UpdateAI(uint32 diff) override
    {
        _tick += diff;
        if (_tick < IN_MILLISECONDS)
            return;

        _tick = 0;
        Creature* aggramar = FindCreature(instance, DATA_AGGRAMAR);
        if (!aggramar || !aggramar->IsInCombat())
            return;

        if (_moltenTime)
        {
            for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), PoolRadius))
                HurtIn(me, player, SPELL_MOLTEN_REMNANTS, 5);
            _moltenTime -= std::min<uint32>(_moltenTime, IN_MILLISECONDS);
            if (!_moltenTime)
            {
                HideLook(me, SPELL_MOLTEN_REMNANTS_LOOK);
                me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
            }
            return;
        }

        if (me->GetExactDist2d(aggramar) <= 10.0f)
        {
            me->CastSpell(me, SpellFor(me, SPELL_BLAZING_ERUPTION), true);
            SendAction(aggramar, ACTION_EMBER_ARRIVED);
            me->DespawnOrUnsummon(500ms);
            _moltenTime = MINUTE * IN_MILLISECONDS;
            return;
        }

        if (!me->HasUnitState(UNIT_STATE_ROOT | UNIT_STATE_STUNNED | UNIT_STATE_CONFUSED | UNIT_STATE_FLEEING))
            me->GetMotionMaster()->MovePoint(1, aggramar->GetPosition());
    }

private:
    uint32 _moltenTime = 0;
    uint32 _tick = 0;
    bool _hasMolten = false;
};

// 121985 - Flame of Taeshalach: burns the raid, every time a fifth more.
struct npc_antorus_flame_of_taeshalach : public AntorusAddAI
{
    npc_antorus_flame_of_taeshalach(Creature* creature) : AntorusAddAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        MakeSteadfast(me);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_FLAME_SPAWN, true);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        scheduler.Schedule(2s, [this](TaskContext /*context*/)
        {
            me->SetReactState(REACT_AGGRESSIVE);
            DoZoneInCombat(me, 2.0f * RoomRadius);
        });
        scheduler.Schedule(5s, [this](TaskContext context)
        {
            for (Player* player : GetFighters(me->GetMap(), RoomCenter, RoomRadius))
                StrikeSparing(me, player, SPELL_UNCHECKED_FLAME, 6, 1.0f + 0.2f * _pulses);
            ++_pulses;
            context.Repeat(3s);
        });
    }

    void JustDied(Unit* /*killer*/) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        SendAction(FindCreature(instance, DATA_AGGRAMAR), ACTION_FLAME_DIED);
    }

private:
    uint32 _pulses = 0;
};

void AddSC_boss_aggramar_dc()
{
    RegisterAntorusCreatureAI(boss_antorus_aggramar);
    RegisterAntorusCreatureAI(npc_antorus_ember_of_taeshalach);
    RegisterAntorusCreatureAI(npc_antorus_flame_of_taeshalach);
}
