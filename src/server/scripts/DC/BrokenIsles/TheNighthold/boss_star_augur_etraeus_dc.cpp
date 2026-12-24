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
 * The Nighthold - Star Augur Etraeus
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/TheNighthold/boss_star_augur_etraeus.cpp at 9fa16d1ff).
 * LegionCore is GPL-2.0-or-later.
 *
 *   boss_star_augur_etraeus            creature 103758
 *   npc_etraeus_thing                  creature 104880
 *   npc_etraeus_voidling               creature 104688
 *
 * He stands in the middle of his observatory and throws bolts at whoever holds him, wherever that is. At 90, 60 and 30
 * percent of his health he takes the platform to another world, and the sky over it changes.
 *   Stars: Coronal Ejections burn a few players.
 *   Ice:   Icy Ejections slow a few players more and more until they shatter beside the others. The tank attracts
 *          comets; each leaves Absolute Zero on them, which only ends when others stand close. Who helps twice in 12
 *          seconds freezes.
 *   Fel:   Fel Ejections leave pools of Felflame behind the players. What the tank attracts now puts the pools out.
 *   Void:  Voidburst jumps to two others when it ends. Void Ejections set Voidlings free. What comes down on the tank
 *          is a Thing That Should Not Be: who looks at it while it casts runs away in fear, and it has to stay away
 *          from him, or both take next to no damage. After three minutes the Big Bang ends the fight.
 * The Gravitational Pull and the growing Felburst make the tanks change.
 * Heroic: a nova in each of the last three worlds (stand together, run away, heal through it), and the Grand
 * Conjunction: pairs of players get a star sign and have to touch each other.
 *
 * DC deltas vs LegionCore:
 *   * The targets, the ways of the debuffs and the damage are worked out by the boss.
 *   * A Gravitational Pull brings two impacts, not four: the next one would come before the last one was over.
 *   * Voidlings come from the players a Void Ejection has hit, as its text says, and not from a ball that stays.
 *   * The Grand Conjunction is Mythic only in Legion. Here heroic has a simple form: one to four pairs, and a pair that
 *     fails costs the raid half the damage and 20 seconds of 30 percent more damage taken.
 *   * Bots clear their star signs and Absolute Zero by themselves after a few seconds, do not run from the Thing and
 *     hold no more than a few stacks of Voidburst. With mostly bots there are fewer pools, a lonely Voidburst fades,
 *     the Thing does not protect him, and the Big Bang waits half as long again.
 *   * The light of the four skies and the voices between the phases are not ported.
 *   * Ice Crystals, Fel Embers, the Eye of the Void and its Remnants are Mythic only and not ported.
 */

#include "SpellAuraEffects.h"
#include "the_nighthold_dc.h"

using namespace Nighthold;
using namespace DCNighthold;

namespace
{
enum EtraeusSpells
{
    SPELL_PRE_COMBAT_VISUAL         = 232550,
    SPELL_NETHER_TRAVERSAL          = 221875,
    SPELL_GRAVITATIONAL_PULL        = 205984,
    SPELL_EJECTION_MISSILE          = 205554,
    SPELL_EJECTION_BALL             = 205563,       // the look of the ball before it bursts
    SPELL_BIG_BANG                  = 222761,

    // Stars
    SPELL_STARBURST                 = 205486,
    SPELL_CORONAL_EJECTION          = 206464,

    // Ice
    SPELL_ICEBURST                  = 206921,
    SPELL_ICY_EJECTION              = 206936,
    SPELL_SHATTER                   = 206938,
    SPELL_COMET_LOOK                = 206628,
    SPELL_COMET_IMPACT              = 206577,
    SPELL_ABSOLUTE_ZERO             = 206585,
    SPELL_CHILLED                   = 206589,
    SPELL_FROZEN_SOLID              = 206603,
    SPELL_FRIGID_NOVA               = 206949,
    SPELL_FRIGID_NOVA_HIT           = 206953,

    // Fel
    SPELL_FELBURST                  = 206388,
    SPELL_FEL_EJECTION              = 205649,
    SPELL_FELFLAME_LOOK             = 169040,       // a pool of another raid: Felflame's own spell has no picture
    SPELL_FELFLAME                  = 206398,
    SPELL_FEL_METEOR_LOOK           = 208426,
    SPELL_FEL_IMPACT                = 206433,
    SPELL_FEL_NOVA                  = 206517,

    // Void
    SPELL_VOIDBURST                 = 214486,       // the bolt; the debuff is 206965
    SPELL_VOIDBURST_DEBUFF          = 206965,
    SPELL_VOIDBURST_JUMP            = 214425,
    SPELL_VOID_EJECTION             = 207143,
    SPELL_VOID_METEOR_LOOK          = 207768,
    SPELL_VOID_IMPACT               = 207813,
    SPELL_VOID_SHIFT                = 207714,
    SPELL_VOID_NOVA                 = 207439,

    // Thing That Should Not Be
    SPELL_WITNESS_THE_VOID          = 207720,
    SPELL_VOID_EMPOWERMENT          = 214606,
    SPELL_PANIC                     = 19408,        // stock, 8 seconds of fear

    // Grand Conjunction
    SPELL_GRAND_CONJUNCTION         = 205408,
    SPELL_GRAND_TRINE               = 207831,
    SPELL_STAR_SIGN_CRAB            = 205429,
    SPELL_STAR_SIGN_WOLF            = 205445,
    SPELL_STAR_SIGN_DRAGON          = 216344,
    SPELL_STAR_SIGN_HUNTER          = 216345
};

enum EtraeusTexts
{
    SAY_AGGRO                       = 0,
    SAY_BIG_BANG                    = 1,
    SAY_GRAND_CONJUNCTION           = 2,
    SAY_KILL_FIRST                  = 3,
    SAY_KILL_LAST                   = 5,
    SAY_DEATH                       = 6,
    EMOTE_FRIGID_NOVA               = 16,
    EMOTE_FEL_NOVA                  = 39,
    EMOTE_VOID_NOVA                 = 222,

    SAY_LOOK_AWAY                   = 0             // Thing That Should Not Be
};

enum EtraeusEvents
{
    EVENT_BOLT                      = 1,
    EVENT_EJECTION,
    EVENT_PULL,
    EVENT_NOVA,
    EVENT_GRAND_CONJUNCTION,

    EVENT_WITNESS_THE_VOID
};

enum EtraeusPhases : uint8
{
    PHASE_STARS                     = 0,
    PHASE_ICE,
    PHASE_FEL,
    PHASE_VOID,
    PHASE_COUNT
};

uint32 const NPC_VOIDLING           = 104688;
int32 const DATA_VOIDBURST          = 1;            // SetGUID: a Voidling has hit this player

struct EtraeusPhase
{
    int32 until;                                    // the percent of his health the next phase begins at
    uint32 bolt;
    Milliseconds boltEvery;
    Milliseconds ejectionAt;
    std::vector<Milliseconds> ejectionEvery;        // the pauses, one after the other and round again
    uint8 impacts;                                  // of one Gravitational Pull
    uint32 meteor;                                  // the look of what comes down
    uint32 impact;
    Seconds pullAt;
    Seconds pullEvery;
    uint32 nova;
    uint8 novaEmote;
    Seconds novaAt;
    Seconds novaEvery;
    Seconds conjunctionAt;
    Seconds conjunctionEvery;
};

EtraeusPhase const Phases[PHASE_COUNT] =
{
    { 90, SPELL_STARBURST, 2s, 7s, { 14s, 18s, 15s, 17s },
        0, 0, 0, 0s, 0s,
        0, 0, 0s, 0s, 16s, 45s },
    { 60, SPELL_ICEBURST, 2s, 12s,
        { 35200ms, 6600ms, 4800ms, 51200ms, 2100ms, 3000ms, 24200ms, 2100ms, 2200ms },
        2, SPELL_COMET_LOOK, SPELL_COMET_IMPACT, 21s, 28s,
        SPELL_FRIGID_NOVA, EMOTE_FRIGID_NOVA, 40s, 60s, 17s, 45s },
    { 30, SPELL_FELBURST, 2s, 7s,
        { 3900ms, 2900ms, 2600ms, 9700ms, 2100ms, 1500ms, 32700ms, 1800ms, 2000ms, 13700ms, 3200ms, 1900ms, 21800ms,
          7300ms, 11100ms, 2900ms, 2100ms, 23300ms, 2000ms, 2000ms },
        2, SPELL_FEL_METEOR_LOOK, SPELL_FEL_IMPACT, 30s, 30s,
        SPELL_FEL_NOVA, EMOTE_FEL_NOVA, 60s, 50s, 50s, 42s },
    { 0, SPELL_VOIDBURST, 2500ms, 6s, { 10s, 10s, 42s },
        1, SPELL_VOID_METEOR_LOOK, SPELL_VOID_IMPACT, 30s, 65s,
        SPELL_VOID_NOVA, EMOTE_VOID_NOVA, 60s, 50s, 40s, 58s }
};

Position const ArenaCenter          = { 607.76f, 3187.98f, 195.95f };
float const ArenaRadius             = 40.0f;        // the platform is 32 yards round

uint32 const TraversalTime          = 9 * IN_MILLISECONDS;
uint32 const BigBangTime            = 3 * MINUTE * IN_MILLISECONDS;
// Legion has no other limit than the Big Bang; a raid that never gets to the void must not fight for ever.
uint32 const LongestFight           = 10 * MINUTE * IN_MILLISECONDS;

// What a single cast of him and a tick of his debuffs take from a bot at most, in percent of its health
int32 const BotBoltPct              = 20;
int32 const BotTickPct              = 5;

float const IceburstRadius          = 6.0f;
float const ShatterRadius           = 8.0f;
float const ImpactRadius            = 5.0f;
// Impacts and Absolute Zero were made for a tank with twice the health of the others, which ours do not have.
float const ImpactFactor            = 0.75f;
float const AbsoluteZeroFactor      = 0.6f;
float const AbsoluteZeroRadius      = 5.0f;
uint32 const AbsoluteZeroOfBots     = 5;            // seconds
uint32 const IcyEjectionTicks       = 5;
int32 const SlowestStep             = -90;          // percent: with 100 the client would not get free again
uint32 const FelEjectionTicks       = 4;
float const FelflameRadius          = 3.0f;
uint8 const FelburstStacks          = 8;
float const NovaShareRadius         = 5.0f;
std::size_t const NovaShareMost     = 5;
Milliseconds const VoidburstTime    = 6s;
uint32 const VoidburstMost          = 99;
uint32 const VoidburstOfBots        = 4;
float const VoidShiftRange          = 5.0f;
uint8 const EmpowermentOfBots       = 2;

uint32 const SignCheck              = 500;          // milliseconds
uint32 const SignTime               = 15 * IN_MILLISECONDS;
uint32 const SignTimeOfBots         = 6 * IN_MILLISECONDS;
uint32 const SignGrace              = 3 * IN_MILLISECONDS;
float const SignTouch               = 4.0f;
float const SignClash               = 2.0f;

uint32 const StarSigns[] =
{
    SPELL_STAR_SIGN_CRAB, SPELL_STAR_SIGN_WOLF, SPELL_STAR_SIGN_DRAGON, SPELL_STAR_SIGN_HUNTER
};

// The auras of the fight a player can have
uint32 const PlayerAuras[] =
{
    SPELL_GRAVITATIONAL_PULL, SPELL_CORONAL_EJECTION, SPELL_ICY_EJECTION, SPELL_ABSOLUTE_ZERO, SPELL_CHILLED,
    SPELL_FROZEN_SOLID, SPELL_FELBURST, SPELL_FEL_EJECTION, SPELL_FELFLAME, SPELL_VOIDBURST_DEBUFF, SPELL_VOID_EJECTION,
    SPELL_PANIC, SPELL_GRAND_TRINE, SPELL_STAR_SIGN_CRAB, SPELL_STAR_SIGN_WOLF, SPELL_STAR_SIGN_DRAGON,
    SPELL_STAR_SIGN_HUNTER
};

// The damage of a spell the data has made a dummy, so that its cast hurts nobody: the script deals it.
int32 DummyAmount(Unit const* caster, uint32 spellId)
{
    return LegionAmount(float(ValueOf(caster, spellId)));
}
}

// 103758 - Star Augur Etraeus
struct boss_star_augur_etraeus : public NightholdBossAI
{
    boss_star_augur_etraeus(Creature* creature) : NightholdBossAI(creature, DATA_ETRAEUS, ArenaCenter, ArenaRadius)
    {
        me->SetCombatMovement(false);
        // He goes on with his stars until somebody attacks him.
        me->SetReactState(REACT_DEFENSIVE);
    }

    void Reset() override
    {
        NightholdBossAI::Reset();
        ForgetMarks();
        _phase = PHASE_STARS;
        _phaseTime = 0;
        _ejections = 0;
        _isTraversing = false;
        me->AddAura(SPELL_PRE_COMBAT_VISUAL, me);
    }

    void JustEngagedWith(Unit* who) override
    {
        NightholdBossAI::JustEngagedWith(who);
        if (!IsFighting())
            return;

        me->RemoveAurasDueToSpell(SPELL_PRE_COMBAT_VISUAL);
        DCPandaria::SayIfText(me, SAY_AGGRO);
        WatchEverySecond();
        BeginPhase();
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer() && roll_chance_i(50))
            DCPandaria::SayIfText(me, uint8(urand(SAY_KILL_FIRST, SAY_KILL_LAST)));
    }

    void JustDied(Unit* killer) override
    {
        DCPandaria::SayIfText(me, SAY_DEATH);
        NightholdBossAI::JustDied(killer);
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        summon->DespawnOrUnsummon(5s);
    }

    void DamageDealt(Unit* victim, uint32& damage, DamageEffectType type, SpellSchoolMask /*school*/) override
    {
        damage = uint32(SpareBot(victim, int32(damage), type == DOT ? BotTickPct : BotBoltPct));
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spell) override
    {
        Player* player = target->ToPlayer();
        if (!player || !IsFighting())
            return;

        if (spell->Id == SpellFor(me, SPELL_ICEBURST))
            SplashIce(player);
        else if (spell->Id == SpellFor(me, SPELL_VOIDBURST))
            AddVoidburst(player, 1);
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        NightholdBossAI::OnSpellCast(spell);
        if (!IsFighting())
            return;

        if (spell->Id == SpellFor(me, SPELL_FRIGID_NOVA))
            FrigidNova();
        else if (spell->Id == SpellFor(me, SPELL_FEL_NOVA))
            FelNova();
        else if (spell->Id == SpellFor(me, SPELL_VOID_NOVA))
            VoidNova();
        else if (spell->Id == SpellFor(me, SPELL_GRAND_CONJUNCTION))
            GiveStarSigns();
        else if (spell->Id == SpellFor(me, SPELL_BIG_BANG))
            for (Player* player : Fighters())
                Unit::Kill(me, player);
    }

    void SetGUID(ObjectGuid const& guid, int32 id) override
    {
        if (id != DATA_VOIDBURST || !IsFighting())
            return;

        if (Player* player = ObjectAccessor::GetPlayer(*me, guid))
            AddVoidburst(player, 1);
    }

    // He has no blow of his own: his bolts reach whoever holds him.
    void UpdateAI(uint32 diff) override
    {
        if (!RunFight(diff))
            return;

        if (!_isTraversing && _phase + 1 < PHASE_COUNT && !me->HealthAbovePct(Phases[_phase].until))
        {
            Traverse();
            return;
        }

        RunEvents();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        EtraeusPhase const& phase = Phases[_phase];
        switch (eventId)
        {
            case EVENT_BOLT:
                events.Repeat(phase.boltEvery);
                ThrowBolt();
                break;
            case EVENT_EJECTION:
                events.Repeat(phase.ejectionEvery[_ejections++ % phase.ejectionEvery.size()]);
                ThrowEjection();
                break;
            case EVENT_PULL:
                events.Repeat(phase.pullEvery);
                PullTank();
                break;
            case EVENT_NOVA:
                events.Repeat(phase.novaEvery);
                DCPandaria::SayIfText(me, phase.novaEmote);
                DoCastSelf(phase.nova);
                break;
            case EVENT_GRAND_CONJUNCTION:
                events.Repeat(phase.conjunctionEvery);
                DCPandaria::SayIfText(me, SAY_GRAND_CONJUNCTION);
                DoCastSelf(SPELL_GRAND_CONJUNCTION);
                break;
            default:
                break;
        }
    }

protected:
    void CleanUp() override
    {
        ClearPlayers();
        ShowSky(false);
        RemoveAuraFor(me, SPELL_VOID_SHIFT);
    }

private:
    struct ColdTank
    {
        ObjectGuid player;
        uint32 age;
    };

    struct Voidburst
    {
        ObjectGuid player;
        uint32 stacks;
        uint32 endsAt;
    };

    struct SignPair
    {
        uint32 sign;
        ObjectGuid first;
        ObjectGuid second;
        uint32 age;
        bool hasClashed;
    };

    // ---- the phases ------------------------------------------------------------------------------------------------
    void WatchEverySecond()
    {
        scheduler.Schedule(1s, [this](TaskContext context)
        {
            ++_phaseTime;
            WarmTanks();
            PassVoidburstOn();
            WatchThings();
            RelieveTanks();
            context.Repeat(1s);
        });
    }

    void BeginPhase()
    {
        EtraeusPhase const& phase = Phases[_phase];
        _isTraversing = false;
        _phaseTime = 0;
        _ejections = 0;
        events.Reset();
        events.ScheduleEvent(EVENT_BOLT, 2s);
        events.ScheduleEvent(EVENT_EJECTION, phase.ejectionAt);
        if (phase.impacts)
            events.ScheduleEvent(EVENT_PULL, phase.pullAt);
        if (!IsHeroic())
            return;

        events.ScheduleEvent(EVENT_GRAND_CONJUNCTION, phase.conjunctionAt);
        if (phase.nova)
            events.ScheduleEvent(EVENT_NOVA, phase.novaAt);
    }

    // Everything of the old world stays behind. The next phase begins by the clock, whatever becomes of the cast.
    void Traverse()
    {
        _isTraversing = true;
        ++_phase;
        events.Reset();
        scheduler.CancelAll();
        me->InterruptNonMeleeSpells(false);
        RemoveZones();
        ClearPlayers();
        ShowSky(false);
        DoCastSelf(SPELL_NETHER_TRAVERSAL);
        WatchEverySecond();
        scheduler.Schedule(Milliseconds(TraversalTime), [this](TaskContext /*context*/)
        {
            ShowSky(true);
            BeginPhase();
        });
    }

    void ShowSky(bool isShown)
    {
        if (GameObject* dome = FindObject(instance, DATA_DOME))
            dome->SetGoState(isShown ? GO_STATE_ACTIVE : GO_STATE_READY);
    }

    void ForgetMarks()
    {
        _pulled.Clear();
        _coldTanks.clear();
        _voidbursts.clear();
        _signs.clear();
    }

    void ClearPlayers()
    {
        ForgetMarks();
        for (uint32 aura : PlayerAuras)
            RemoveAuraFromPlayers(me, aura);
    }

    bool IsBigBangDue()
    {
        return IsTimeUp(LongestFight) || (_phase == PHASE_VOID
            && _phaseTime * IN_MILLISECONDS >= GetTimeLimit(me->GetMap(), BigBangTime));
    }

    // Bots do not take him off each other. Whoever draws comets does not hold him, else the Felburst decides.
    void RelieveTanks()
    {
        Unit* victim = me->GetVictim();
        if (!victim)
            return;

        if (HasAuraFor(victim, SPELL_GRAVITATIONAL_PULL))
            RelieveTank(me, SPELL_GRAVITATIONAL_PULL, 1, ArenaRadius);
        else if (_pulled.IsEmpty())
            RelieveTank(me, SPELL_FELBURST, FelburstStacks, ArenaRadius);
    }

    // ---- bolts -----------------------------------------------------------------------------------------------------
    void ThrowBolt()
    {
        if (IsBigBangDue())
        {
            DCPandaria::SayIfText(me, SAY_BIG_BANG);
            DoCastSelf(SPELL_BIG_BANG);
            return;
        }

        Unit* target = me->GetVictim();
        if (_phase == PHASE_VOID)
            target = PickFighter(me->GetMap(), ArenaCenter, ArenaRadius);
        if (target)
            DoCast(target, Phases[_phase].bolt);
    }

    void SplashIce(Player* target)
    {
        for (Player* player : GetFighters(me->GetMap(), target->GetPosition(), IceburstRadius))
            if (player != target)
                Strike(me, player, SPELL_ICEBURST, 5);
    }

    // ---- ejections -------------------------------------------------------------------------------------------------
    // A ball flies to somebody, hangs there for two seconds and bursts.
    void ThrowEjection()
    {
        Player* target = PickFarFighter(me, ArenaCenter, ArenaRadius);
        if (!target)
            return;

        DoCast(target, SPELL_EJECTION_MISSILE, true);
        ObjectGuid const guid = target->GetGUID();
        scheduler.Schedule(1300ms, [this, guid](TaskContext /*context*/)
        {
            Player* target = ObjectAccessor::GetPlayer(*me, guid);
            if (!target)
                return;

            Position place = target->GetPosition();
            place.m_positionZ += 1.0f;
            PlaceMark(me, place, 2s, SPELL_EJECTION_BALL);
        });
        scheduler.Schedule(3300ms, [this](TaskContext /*context*/) { BurstEjection(); });
    }

    void BurstEjection()
    {
        Map* map = me->GetMap();
        switch (_phase)
        {
            case PHASE_STARS:
                for (Player* player : PickVictims(me, ArenaRadius, OnePer(map, 8, 2, 4), SPELL_CORONAL_EJECTION))
                    Infect(player, SPELL_CORONAL_EJECTION);
                break;
            case PHASE_ICE:
                for (Player* player : PickVictims(me, ArenaRadius, OnePer(map, 8, 2, 3), SPELL_ICY_EJECTION))
                    if (Infect(player, SPELL_ICY_EJECTION))
                        FreezeSlowly(player->GetGUID());
                break;
            case PHASE_FEL:
                for (Player* player : PickVictims(me, ArenaRadius, OnePer(map, 8, 2, 3), SPELL_FEL_EJECTION))
                    if (Infect(player, SPELL_FEL_EJECTION))
                        LeaveFelflame(player->GetGUID());
                break;
            default:
                for (Player* player : PickVictims(me, ArenaRadius, OnePer(map, 12, 1, 2), SPELL_VOID_EJECTION))
                    if (Infect(player, SPELL_VOID_EJECTION))
                        SetVoidlingFree(player->GetGUID());
                break;
        }
    }

    // The first blow and the debuff. False if there is nobody left to go on with.
    bool Infect(Player* player, uint32 spellId)
    {
        Strike(me, player, spellId, 12);
        return player->IsAlive() && me->AddAura(SpellFor(me, spellId), player);
    }

    void FreezeSlowly(ObjectGuid const& guid)
    {
        scheduler.Schedule(2s, [this, guid](TaskContext context)
        {
            Player* player = ObjectAccessor::GetPlayer(*me, guid);
            if (!player || !player->IsAlive())
                return;

            if (context.GetRepeatCounter() + 1 >= IcyEjectionTicks)
            {
                for (Player* neighbour : GetFighters(me->GetMap(), player->GetPosition(), ShatterRadius))
                    Strike(me, neighbour, SPELL_SHATTER, 8);
                return;
            }

            Aura* cold = GetAuraFor(player, SPELL_ICY_EJECTION);
            if (!cold)
                return;

            int32 const more = ValueOf(me, SPELL_ICY_EJECTION, EFFECT_2);
            if (AuraEffect* slow = cold->GetEffect(EFFECT_2))
                slow->ChangeAmount(std::max(slow->GetAmount() + more, SlowestStep));
            context.Repeat(2s);
        });
    }

    // A pool with every tick. Bots walk in no line, so they leave half as many.
    void LeaveFelflame(ObjectGuid const& guid)
    {
        scheduler.Schedule(2s, [this, guid](TaskContext context)
        {
            Player* player = ObjectAccessor::GetPlayer(*me, guid);
            if (!player || !player->IsAlive())
                return;

            uint32 const tick = context.GetRepeatCounter() + 1;
            if (!IsBot(player) || tick % 2 == 0)
                AddFelflame(player->GetPosition());
            if (tick < FelEjectionTicks)
                context.Repeat(2s);
        });
    }

    // The oldest pools go when there are too many: the platform is small.
    void AddFelflame(Position const& place)
    {
        std::vector<Creature*> const pools = GetZoneMarks(SPELL_FELFLAME);
        std::size_t const most = IsMostlyBots(me->GetMap()) ? 8 : 30;
        for (std::size_t oldest = 0; oldest + most <= pools.size(); ++oldest)
            pools[oldest]->DespawnOrUnsummon();

        // The look alone ends after six seconds.
        if (Creature* pool = AddZone(GroundPoint(me, place, 0.0f, 0.0f), FelflameRadius, 300s, SPELL_FELFLAME_LOOK,
            SPELL_FELFLAME, 3))
            HoldAura(pool, pool, SPELL_FELFLAME_LOOK, 300s);
    }

    void SetVoidlingFree(ObjectGuid const& guid)
    {
        scheduler.Schedule(8s, [this, guid](TaskContext /*context*/)
        {
            Player* player = ObjectAccessor::GetPlayer(*me, guid);
            if (player && player->IsAlive() && CountAlive(NPC_VOIDLING) < OnePer(me->GetMap(), 3, 3, 8))
                me->SummonCreature(NPC_VOIDLING, player->GetPosition(), TEMPSUMMON_MANUAL_DESPAWN);
        });
    }

    // ---- the Gravitational Pull ------------------------------------------------------------------------------------
    void PullTank()
    {
        Unit* victim = me->GetVictim();
        Player* target = victim ? victim->ToPlayer() : nullptr;
        // A pet can hold him.
        if (!target)
            target = PickFighter(me->GetMap(), ArenaCenter, ArenaRadius, [](Player* player) { return IsTank(player); });
        if (target)
            Pull(target, Phases[_phase].impacts);
    }

    void Pull(Player* target, uint8 impacts)
    {
        ObjectGuid const guid = target->GetGUID();
        _pulled = guid;
        HoldAura(me, target, SPELL_GRAVITATIONAL_PULL, 10s);
        scheduler.Schedule(10s, [this, guid, impacts](TaskContext /*context*/)
        {
            _pulled.Clear();
            Player* target = ObjectAccessor::GetPlayer(*me, guid);
            if (!target || !target->IsAlive() || !target->IsWithinDist2d(&ArenaCenter, ArenaRadius))
                return;

            RemoveAuraFor(target, SPELL_GRAVITATIONAL_PULL);
            MarkTarget(me, target->GetPosition(), 1s, Phases[_phase].meteor);
            scheduler.Schedule(1s, [this, guid](TaskContext /*context*/)
            {
                Player* target = ObjectAccessor::GetPlayer(*me, guid);
                if (target && target->IsAlive())
                    Impact(target);
            });
            if (impacts > 1)
                Pull(target, impacts - 1);
        });
    }

    void Impact(Player* target)
    {
        Position const place = target->GetPosition();
        for (Player* player : GetFighters(me->GetMap(), place, ImpactRadius))
            Strike(me, player, Phases[_phase].impact, player == target ? 20 : 10, ImpactFactor);

        switch (_phase)
        {
            case PHASE_ICE:
                if (target->IsAlive())
                    AddAbsoluteZero(target);
                break;
            case PHASE_FEL:
                for (Creature* pool : GetZoneMarks(SPELL_FELFLAME))
                    if (pool->GetExactDist2d(place) <= ImpactRadius + FelflameRadius)
                        pool->DespawnOrUnsummon();
                break;
            case PHASE_VOID:
                if (CountAlive(NPC_THING_THAT_SHOULD_NOT_BE) < OnePer(me->GetMap(), 10, 1, 3))
                    me->SummonCreature(NPC_THING_THAT_SHOULD_NOT_BE, place, TEMPSUMMON_MANUAL_DESPAWN);
                break;
            default:
                break;
        }
    }

    // ---- Absolute Zero ---------------------------------------------------------------------------------------------
    void AddAbsoluteZero(Player* player)
    {
        Aura* aura = me->AddAura(SpellFor(me, SPELL_ABSOLUTE_ZERO), player);
        if (!aura)
            return;

        if (AuraEffect* burn = aura->GetEffect(EFFECT_1))
            burn->ChangeAmount(int32(AmountOf(me, SPELL_ABSOLUTE_ZERO) * aura->GetStackAmount() * AbsoluteZeroFactor));

        ObjectGuid const guid = player->GetGUID();
        std::erase_if(_coldTanks, [&guid](ColdTank const& cold) { return cold.player == guid; });
        _coldTanks.push_back({ guid, 0 });
    }

    void WarmTanks()
    {
        for (ColdTank& cold : _coldTanks)
            ++cold.age;

        std::erase_if(_coldTanks, [this](ColdTank const& cold)
        {
            Player* player = ObjectAccessor::GetPlayer(*me, cold.player);
            return !player || !player->IsAlive() || !HasAuraFor(player, SPELL_ABSOLUTE_ZERO) || Warm(player, cold.age);
        });
    }

    // True if enough others stand close. They get cold themselves: the same ones cannot do it again at once.
    bool Warm(Player* player, uint32 age)
    {
        std::vector<Player*> helpers = GetFighters(me->GetMap(), player->GetPosition(), AbsoluteZeroRadius);
        std::erase(helpers, player);

        bool const isSpared = age >= AbsoluteZeroOfBots && (IsBot(player) || IsMostlyBots(me->GetMap()));
        if (helpers.size() < OnePer(me->GetMap(), 8, 1, 3) && !isSpared)
            return false;

        RemoveAuraFor(player, SPELL_ABSOLUTE_ZERO);
        for (Player* helper : helpers)
        {
            if (HasAuraFor(helper, SPELL_CHILLED))
                HoldAura(me, helper, SPELL_FROZEN_SOLID, IsBot(helper) ? 3s : 10s);
            else
                HoldAura(me, helper, SPELL_CHILLED, 12s);
        }

        return true;
    }

    // ---- Voidburst -------------------------------------------------------------------------------------------------
    void AddVoidburst(Player* player, uint32 stacks)
    {
        if (!player->IsAlive())
            return;

        if (Aura const* aura = GetAuraFor(player, SPELL_VOIDBURST_DEBUFF))
            stacks += aura->GetStackAmount();
        stacks = std::min(stacks, IsBot(player) ? VoidburstOfBots : VoidburstMost);

        Aura* aura = HoldAura(me, player, SPELL_VOIDBURST_DEBUFF, VoidburstTime);
        if (!aura)
            return;

        aura->SetStackAmount(uint8(stacks));
        ObjectGuid const guid = player->GetGUID();
        std::erase_if(_voidbursts, [&guid](Voidburst const& burst) { return burst.player == guid; });
        _voidbursts.push_back({ guid, stacks, _fightTime + uint32(VoidburstTime.count()) });
    }

    // It only jumps when its time is over, not when it was taken off or has killed.
    void PassVoidburstOn()
    {
        std::vector<Voidburst> ended;
        std::erase_if(_voidbursts, [this, &ended](Voidburst const& burst)
        {
            Player* player = ObjectAccessor::GetPlayer(*me, burst.player);
            if (player && HasAuraFor(player, SPELL_VOIDBURST_DEBUFF))
                return false;

            if (player && player->IsAlive() && _fightTime + 500 >= burst.endsAt)
                ended.push_back(burst);
            return true;
        });

        // The last stack goes on for ever; bots do not get over that.
        bool const doesFade = IsMostlyBots(me->GetMap());
        for (Voidburst const& burst : ended)
            if (burst.stacks > 1 || !doesFade)
                JumpFrom(ObjectAccessor::GetPlayer(*me, burst.player), burst.stacks);
    }

    void JumpFrom(Player* from, uint32 stacks)
    {
        std::vector<Player*> targets = Fighters();
        std::erase(targets, from);
        Acore::Containers::RandomShuffle(targets);
        if (targets.size() > (stacks > 1 ? 2u : 1u))
            targets.resize(stacks > 1 ? 2 : 1);

        // Not a cast of the player: it would be an attack on the own raid.
        Creature* sender = PlaceMark(me, from->GetPosition(), 2s, 0);
        for (Player* target : targets)
        {
            if (sender)
                sender->CastSpell(target, SPELL_VOIDBURST_JUMP, true);
            AddVoidburst(target, std::max(stacks / 2, 1u));
        }
    }

    // A Thing beside him protects both. Bots fight it where it comes down, so with them it does not.
    void WatchThings()
    {
        if (_phase != PHASE_VOID || IsMostlyBots(me->GetMap()))
            return;

        ForEachSummon(NPC_THING_THAT_SHOULD_NOT_BE, [this](Creature* thing)
        {
            if (!thing->IsAlive() || !thing->IsWithinCombatRange(me, VoidShiftRange))
                return;

            HoldAura(me, me, SPELL_VOID_SHIFT, 1500ms);
            HoldAura(me, thing, SPELL_VOID_SHIFT, 1500ms);
        });
    }

    // ---- the novas -------------------------------------------------------------------------------------------------
    // Everybody shares with those who stand close. The shares first: the blows may kill some of them.
    void FrigidNova()
    {
        int32 const amount = DummyAmount(me, SPELL_FRIGID_NOVA_HIT);
        std::vector<std::pair<Player*, int32>> blows;
        for (Player* player : Fighters())
        {
            std::size_t const sharers = GetFighters(me->GetMap(), player->GetPosition(), NovaShareRadius).size();
            blows.emplace_back(player, amount / int32(std::clamp<std::size_t>(sharers, 1, NovaShareMost)));
        }

        for (auto const& [player, blow] : blows)
            StrikeFor(me, player, SPELL_FRIGID_NOVA_HIT, SpareBot(player, blow, 15));
    }

    // Three percent less for every yard, a tenth is left.
    void FelNova()
    {
        int32 const amount = DummyAmount(me, SPELL_FEL_NOVA);
        for (Player* player : Fighters())
        {
            float const factor = std::max(1.0f - player->GetExactDist2d(me) * 0.03f, 0.1f);
            StrikeFor(me, player, SPELL_FEL_NOVA, SpareBot(player, int32(amount * factor), 15));
        }
    }

    void VoidNova()
    {
        int32 const amount = DummyAmount(me, SPELL_VOID_NOVA);
        for (Player* player : Fighters())
        {
            StrikeFor(me, player, SPELL_VOID_NOVA, SpareBot(player, amount, 12));
            AddVoidburst(player, 1);
        }
    }

    // ---- the Grand Conjunction -------------------------------------------------------------------------------------
    void GiveStarSigns()
    {
        std::vector<Player*> players = Fighters();
        Acore::Containers::RandomShuffle(players);
        std::size_t const pairs = std::min(OnePer(me->GetMap(), 5, 1, 4), players.size() / 2);
        _signs.clear();
        for (std::size_t pair = 0; pair < pairs; ++pair)
        {
            uint32 const sign = StarSigns[pair];
            Player* first = players[pair * 2];
            Player* second = players[pair * 2 + 1];
            me->AddAura(sign, first);
            me->AddAura(sign, second);
            _signs.push_back({ sign, first->GetGUID(), second->GetGUID(), 0, false });
        }

        scheduler.Schedule(Milliseconds(SignCheck), [this](TaskContext context)
        {
            CheckStarSigns();
            if (!_signs.empty())
                context.Repeat(Milliseconds(SignCheck));
        });
    }

    void CheckStarSigns()
    {
        for (SignPair& pair : _signs)
        {
            pair.age += SignCheck;
            pair.hasClashed = pair.age >= SignGrace && HasClashed(pair);
        }

        uint32 failed = 0;
        std::erase_if(_signs, [this, &failed](SignPair const& pair)
        {
            Player* first = ObjectAccessor::GetPlayer(*me, pair.first);
            Player* second = ObjectAccessor::GetPlayer(*me, pair.second);
            // Nobody can meet the dead: the other one is free.
            if (first && first->IsAlive() && second && second->IsAlive() && !HaveMet(first, second, pair.age))
            {
                if (pair.age < SignTime && !pair.hasClashed)
                    return false;

                ++failed;
            }

            for (Player* player : { first, second })
                if (player)
                    player->RemoveAurasDueToSpell(pair.sign);
            return true;
        });

        if (failed)
            GrandTrine(failed);
    }

    // Two bots do not look for each other.
    static bool HaveMet(Player* first, Player* second, uint32 age)
    {
        if (IsBot(first) && IsBot(second))
            return age >= SignTimeOfBots;

        return first->IsWithinDist2d(second, SignTouch);
    }

    // Players with different signs must not touch. Bots stand together and cannot help it.
    bool HasClashed(SignPair const& pair) const
    {
        for (SignPair const& other : _signs)
        {
            if (other.sign == pair.sign)
                continue;

            for (ObjectGuid const& own : { pair.first, pair.second })
                for (ObjectGuid const& foreign : { other.first, other.second })
                {
                    Player* one = ObjectAccessor::GetPlayer(*me, own);
                    Player* two = ObjectAccessor::GetPlayer(*me, foreign);
                    if (one && two && !IsBot(one) && !IsBot(two) && one->IsWithinDist2d(two, SignClash))
                        return true;
                }
        }

        return false;
    }

    void GrandTrine(uint32 failed)
    {
        for (Player* player : Fighters())
        {
            Strike(me, player, SPELL_GRAND_TRINE, 15, 0.5f * std::min(failed, 2u));
            if (player->IsAlive())
                HoldAura(me, player, SPELL_GRAND_TRINE, 20s);
        }
    }

    std::vector<ColdTank> _coldTanks;
    std::vector<Voidburst> _voidbursts;
    std::vector<SignPair> _signs;
    ObjectGuid _pulled;
    uint8 _phase = PHASE_STARS;
    uint32 _phaseTime = 0;
    uint32 _ejections = 0;
    bool _isTraversing = false;
};

// 104880 - Thing That Should Not Be
struct npc_etraeus_thing : public NightholdAddAI
{
    npc_etraeus_thing(Creature* creature) : NightholdAddAI(creature)
    {
        MakeSteadfast(me);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        events.ScheduleEvent(EVENT_WITNESS_THE_VOID, 10s);
        DoZoneInCombat(me, 100.0f);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        if (eventId != EVENT_WITNESS_THE_VOID)
            return;

        events.Repeat(10s);
        DCPandaria::SayIfText(me, SAY_LOOK_AWAY);
        DoCastSelf(SPELL_WITNESS_THE_VOID);
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        if (spell->Id != SpellFor(me, SPELL_WITNESS_THE_VOID))
            return;

        int32 const amount = DummyAmount(me, SPELL_WITNESS_THE_VOID);
        for (Player* player : GetFighters(me->GetMap(), ArenaCenter, ArenaRadius))
        {
            StrikeFor(me, player, SPELL_WITNESS_THE_VOID, SpareBot(player, amount, 5));
            // Bots do not turn away.
            if (player->IsAlive() && !IsBot(player) && player->isInFront(me, float(M_PI) / 2.0f))
                HoldAura(me, player, SPELL_PANIC, 8s);
        }

        // Every cast doubles its first strength once more.
        Aura const* power = me->GetAura(SPELL_VOID_EMPOWERMENT);
        if (!power || power->GetStackAmount() < EmpowermentOfBots || !IsMostlyBots(me->GetMap()))
            me->AddAura(SPELL_VOID_EMPOWERMENT, me);
    }
};

// 104688 - Voidling
struct npc_etraeus_voidling : public NightholdAddAI
{
    npc_etraeus_voidling(Creature* creature) : NightholdAddAI(creature) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override { DoZoneInCombat(me, 100.0f); }

    // Each of its blows leaves a stack of Voidburst.
    void DamageDealt(Unit* victim, uint32& damage, DamageEffectType type, SpellSchoolMask /*school*/) override
    {
        if (!damage || type != DIRECT_DAMAGE || !victim->IsPlayer())
            return;

        if (Creature* etraeus = FindCreature(instance, DATA_ETRAEUS))
            etraeus->AI()->SetGUID(victim->GetGUID(), DATA_VOIDBURST);
    }
};

void AddSC_dc_boss_star_augur_etraeus()
{
    RegisterNightholdCreatureAI(boss_star_augur_etraeus);
    RegisterNightholdCreatureAI(npc_etraeus_thing);
    RegisterNightholdCreatureAI(npc_etraeus_voidling);
}
