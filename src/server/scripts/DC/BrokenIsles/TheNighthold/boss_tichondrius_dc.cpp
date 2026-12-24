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
 * The Nighthold - Tichondrius
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/TheNighthold/boss_tichondrius.cpp at 9fa16d1ff). LegionCore
 * is GPL-2.0-or-later.
 *
 *   boss_tichondrius                   creature 103685
 *   npc_tichondrius_tainted_blood      creature 108934
 *   npc_tichondrius_spellguard         creature 108591
 *   npc_tichondrius_watcher            creature 108593
 *   npc_tichondrius_nightmare          creature 108739
 *
 * Carrion Plague eats at some of the raid; his Seeker Swarms fly at everybody who has it and give it to whoever stands
 * in their way. Feast of Blood makes his target soft and calls three Tainted Bloods that want nobody else; near him
 * they heal themselves with every swing. When he calls the Echoes of the Void, four Fel Spires break out of the floor:
 * a quarter of the raid can hide behind each of them. On heroic the Brand of Argus blows up when its bearers stand
 * among others. After 125 seconds he dissolves into bats for 30 seconds, twice in a fight: every bat leaves an essence
 * that makes one player stronger, and his shadow rushes through the room. After each of these nights guards come too.
 *
 * DC deltas vs LegionCore:
 *   * Lines, shelter and brands are worked out by the script. One hit per swarm, however many lines cross a player.
 *   * In the night he is invisible and cannot be attacked, but the raid stays in its phase; what is left of his
 *     servants goes with him. The bats are fewer and stronger, their number goes by the size of the raid.
 *   * A spire falls when too many players who are no bots stand behind it.
 *   * Bots neither hide, spread nor walk out of a line: they take a part of that damage, only some of them carry the
 *     plague at the same time, and theirs is not renewed. The one next to a dead bat gets its essence.
 *   * Burning Soul takes a part of all mana instead of a fixed number.
 *   * Mythic only and not ported: the Flames of Argus, the plague that grows, death for those without an essence.
 */

#include "the_nighthold_dc.h"

using namespace Nighthold;
using namespace DCNighthold;

namespace
{
enum TichondriusSpells
{
    SPELL_BERSERK                   = 47008,        // stock
    SPELL_LIGHT                     = 217507,       // look
    SPELL_VAMPIRIC_HEAL             = 206894,
    SPELL_CARRION_PLAGUE_CAST       = 212997,
    SPELL_CARRION_PLAGUE            = 206480,
    SPELL_SEEKER_SWARM_CAST         = 213238,
    SPELL_SEEKER_SWARM              = 206474,
    SPELL_FEAST_OF_BLOOD            = 208230,
    SPELL_ECHOES_OF_THE_VOID        = 213531,       // the channel
    SPELL_ECHOES_OF_THE_VOID_HIT    = 213534,       // every hit makes the next one worse
    SPELL_BRAND_OF_ARGUS            = 212794,       // heroic
    SPELL_BRAND_OF_ARGUS_LOOK       = 215413,
    SPELL_BRAND_OF_ARGUS_HIT        = 212795,
    SPELL_ILLUSIONARY_NIGHT         = 206365,       // the channel
    SPELL_ILLUSIONARY_NIGHT_LOOK    = 206311,       // what the players see

    // Fel Spire
    SPELL_SPIRE_LOOK                = 215668,
    SPELL_SPIRE_SHELTER             = 215879,       // tells a player that he is safe
    SPELL_SPIRE_HIT                 = 215906,       // look: the void beats against it
    SPELL_SPIRE_BROKEN              = 215918,       // look

    // Night
    SPELL_BAT_LOOK                  = 215605,
    SPELL_ESSENCE_OF_NIGHT_LOOK     = 206462,
    SPELL_ESSENCE_OF_NIGHT          = 206466,
    SPELL_NIGHTMARE_LOOK            = 215973,
    SPELL_CARRION_NIGHTMARE         = 215988,

    // Felsworn Spellguard
    SPELL_TELEPORT                  = 142193,       // look
    SPELL_RAPID_PURSUIT             = 216028,
    SPELL_VOLATILE_WOUND            = 216024,
    SPELL_NETHER_ZONE_LOOK          = 216026,
    SPELL_NETHER_ZONE               = 216027,

    // Sightless Watcher
    SPELL_FEL_DISSOLVE_IN           = 211762,       // look
    SPELL_BURNING_SOUL              = 216040,
    SPELL_BURNING_SOUL_HIT          = 216041,
    SPELL_RING_OF_SHADOWS           = 216723,       // heroic
    SPELL_RING_OF_SHADOWS_DAMAGE    = 216726
};

enum TichondriusTexts
{
    SAY_AGGRO                       = 0,
    SAY_FEAST_OF_BLOOD              = 1,
    SAY_CARRION_PLAGUE              = 2,
    SAY_WARN_CARRION_PLAGUE         = 3,
    SAY_ECHOES_OF_THE_VOID          = 4,
    SAY_NIGHT                       = 5,
    SAY_GUARDS                      = 6,
    SAY_WIPE                        = 7,
    SAY_KILL                        = 8,
    SAY_DEATH                       = 9
};

enum TichondriusEvents
{
    EVENT_CARRION_PLAGUE            = 1,
    EVENT_SEEKER_SWARM,
    EVENT_FEAST_OF_BLOOD,
    EVENT_ECHOES_OF_THE_VOID,
    EVENT_BRAND_OF_ARGUS,
    EVENT_GUARDS,
    EVENT_NIGHT,

    // The night
    EVENT_BATS,
    EVENT_NIGHTMARE,
    EVENT_DAWN,

    // The adds
    EVENT_VOLATILE_WOUND,
    EVENT_RAPID_PURSUIT,
    EVENT_BURNING_SOUL,
    EVENT_RING_OF_SHADOWS
};

uint32 const DisplayInvisible       = 11686;

float const ArenaRadius             = 60.0f;
float const LeashRadius             = 58.0f;
float const SwarmHalfWidth          = 3.0f;
float const SpireDistance           = 20.0f;        // from the middle of the room
float const SpireKnockRadius        = 8.0f;
float const ShelterRadius           = 10.0f;
float const ShelterHalfWidth        = 2.5f;
float const BrandRadius             = 6.0f;
std::size_t const BrandClump        = 4;            // so many together, the bearer with them, set it off
float const EssenceRadius           = 2.0f;
float const EssenceReach            = 15.0f;        // how far a bot runs for one
float const NightmareLength         = 100.0f;
float const NightmareHalfWidth      = 4.5f;
float const NetherZoneRadius        = 4.0f;
float const SoulRadius              = 8.0f;
float const RingInner               = 10.0f;
float const RingOuter               = 20.0f;
float const VampiricRadius          = 30.0f;
uint8 const EchoTicks               = 16;
uint32 const NightLength            = 30;           // seconds
uint8 const NightCount              = 2;

Position const ArenaCenter          = { 241.41f, 3399.45f, 171.80f };

Position const NightmarePlaces[] =
{
    { 240.79f, 3430.17f, 171.80f }, { 241.73f, 3354.39f, 171.80f }, { 252.31f, 3430.54f, 171.80f },
    { 289.90f, 3398.10f, 171.80f }, { 210.68f, 3390.30f, 171.80f }
};

Position const GuardPlaces[] =
{
    { 289.26f, 3394.23f, 171.91f, 2.38f }, { 246.59f, 3351.88f, 171.82f, 2.38f }
};
Position const WatcherPlace         = { 265.80f, 3374.88f, 171.78f, 2.35f };
}

// 103685 - Tichondrius
struct boss_tichondrius : public NightholdBossAI
{
    boss_tichondrius(Creature* creature) : NightholdBossAI(creature, DATA_TICHONDRIUS, ArenaCenter, ArenaRadius) { }

    void Reset() override
    {
        NightholdBossAI::Reset();
        _spires.clear();
        _wounded.clear();
        _burning.clear();
        _nights = 0;
        _isNight = false;
        _isBerserk = false;
        _hasLongPause = false;
        _brandTime = 0;
        _lastKill = 0;
        _waitTime = 0;
        // His servants stand around him: he waits until somebody attacks him.
        me->SetReactState(REACT_DEFENSIVE);
        DoCastSelf(SPELL_LIGHT, true);
    }

    void JustEngagedWith(Unit* who) override
    {
        NightholdBossAI::JustEngagedWith(who);
        if (!IsFighting())
            return;

        DCPandaria::SayIfText(me, SAY_AGGRO);
        me->SetReactState(REACT_AGGRESSIVE);
        ScheduleAttacks(0s);
        scheduler.Schedule(1s, [this](TaskContext context)
        {
            EverySecond();
            context.Repeat(1s);
        });
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        if (IsFighting())
            DCPandaria::SayIfText(me, SAY_WIPE);
        NightholdBossAI::EnterEvadeMode(why);
    }

    void KilledUnit(Unit* victim) override
    {
        if (!victim->IsPlayer() || _fightTime < _lastKill + 3 * IN_MILLISECONDS)
            return;

        _lastKill = _fightTime;
        DCPandaria::SayIfText(me, SAY_KILL);
    }

    void JustDied(Unit* killer) override
    {
        DCPandaria::SayIfText(me, SAY_DEATH);
        NightholdBossAI::JustDied(killer);
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        summon->DespawnOrUnsummon(3s);
        if (summon->GetEntry() == NPC_PHANTASMAL_BLOODFANG && _isNight)
            LeaveEssence(summon->GetPosition());
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        NightholdBossAI::OnSpellCast(spell);
        if (spell->Id == SpellFor(me, SPELL_CARRION_PLAGUE_CAST))
            SpreadPlague();
        else if (spell->Id == SpellFor(me, SPELL_SEEKER_SWARM_CAST))
            SendSwarms();
        else if (spell->Id == SpellFor(me, SPELL_ECHOES_OF_THE_VOID))
            StartEchoes();
        else if (spell->Id == SpellFor(me, SPELL_ILLUSIONARY_NIGHT))
            StartNight();
    }

    void UpdateAI(uint32 diff) override
    {
        if (!me->IsEngaged())
        {
            WaitForBots(diff);
            return;
        }

        if (!RunFight(diff))
            return;

        // The channel of the night does not stop what happens in it.
        if (_isNight)
        {
            while (uint32 eventId = events.ExecuteEvent())
                ExecuteEvent(eventId);
            return;
        }

        if (me->GetExactDist2d(ArenaCenter) > LeashRadius)
        {
            EnterEvadeMode(EVADE_REASON_BOUNDARY);
            return;
        }

        if (!_isBerserk && IsTimeUp((IsHeroic() ? 463 : 523) * IN_MILLISECONDS))
        {
            _isBerserk = true;
            DoCastSelf(SPELL_BERSERK, true);
        }

        RunEvents();
        if (!me->HasUnitState(UNIT_STATE_CASTING))
            DoMeleeAttackIfReady();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_CARRION_PLAGUE:
                DCPandaria::SayIfText(me, SAY_CARRION_PLAGUE);
                DoCastSelf(SPELL_CARRION_PLAGUE_CAST);
                events.Repeat(25s);
                break;
            case EVENT_SEEKER_SWARM:
                DoCastSelf(SPELL_SEEKER_SWARM_CAST);
                events.Repeat(25s);
                break;
            case EVENT_FEAST_OF_BLOOD:
                Feast();
                events.Repeat(25s);
                break;
            case EVENT_ECHOES_OF_THE_VOID:
                DCPandaria::SayIfText(me, SAY_ECHOES_OF_THE_VOID);
                RaiseSpires();
                DoCastSelf(SPELL_ECHOES_OF_THE_VOID);
                events.Repeat(65s);
                break;
            case EVENT_BRAND_OF_ARGUS:
                BrandPlayers();
                events.Repeat(_hasLongPause ? 35s : 25s);
                _hasLongPause = !_hasLongPause;
                break;
            case EVENT_GUARDS:
                CallGuards();
                events.Repeat(52s);
                break;
            case EVENT_NIGHT:
                events.Reset();
                DCPandaria::SayIfText(me, SAY_NIGHT);
                DoCastSelf(SPELL_ILLUSIONARY_NIGHT);
                // If something breaks the cast he tries again; StartNight takes this event away.
                events.ScheduleEvent(EVENT_NIGHT, 5s);
                break;
            case EVENT_BATS:
                CallBats();
                events.Repeat(6s);
                break;
            case EVENT_NIGHTMARE:
                me->SummonCreature(NPC_CARRION_NIGHTMARE, NightmarePlaces[urand(0, std::size(NightmarePlaces) - 1)],
                    TEMPSUMMON_TIMED_DESPAWN, 7 * IN_MILLISECONDS);
                events.Repeat(8s);
                break;
            case EVENT_DAWN:
                EndNight();
                break;
            default:
                break;
        }
    }

protected:
    void CleanUp() override
    {
        for (uint32 aura : { SPELL_CARRION_PLAGUE, SPELL_FEAST_OF_BLOOD, SPELL_ECHOES_OF_THE_VOID_HIT,
            SPELL_BRAND_OF_ARGUS, SPELL_BRAND_OF_ARGUS_LOOK, SPELL_ILLUSIONARY_NIGHT_LOOK, SPELL_ESSENCE_OF_NIGHT,
            SPELL_SPIRE_SHELTER, SPELL_CARRION_NIGHTMARE, SPELL_VOLATILE_WOUND, SPELL_NETHER_ZONE,
            SPELL_BURNING_SOUL, SPELL_RING_OF_SHADOWS_DAMAGE })
            RemoveAuraFromPlayers(me, aura);
        ShowBoss(true);
    }

private:
    // Nobody in a raid of bots takes the first step.
    void WaitForBots(uint32 diff)
    {
        _waitTime += diff;
        if (_waitTime < 30 * IN_MILLISECONDS)
            return;

        _waitTime = 0;
        if (!me->IsAlive() || me->IsInEvadeMode() || !IsRaidOfBots(me->GetMap())
            || !instance->CheckRequiredBosses(DATA_TICHONDRIUS))
            return;

        if (Player* player = PickFighter(me->GetMap(), ArenaCenter, 45.0f, [this](Player* fighter)
            { return !fighter->IsInCombat() && std::abs(fighter->GetPositionZ() - me->GetPositionZ()) < 10.0f; }))
            AttackStart(player);
    }

    // At the beginning and after each night, then everything comes three seconds earlier.
    void ScheduleAttacks(Seconds earlier)
    {
        events.Reset();
        events.ScheduleEvent(EVENT_CARRION_PLAGUE, 5s - earlier);
        events.ScheduleEvent(EVENT_FEAST_OF_BLOOD, 20s - earlier);
        events.ScheduleEvent(EVENT_SEEKER_SWARM, 25s - earlier);
        events.ScheduleEvent(EVENT_ECHOES_OF_THE_VOID, 55s - earlier);
        _hasLongPause = false;
        if (IsHeroic())
            events.ScheduleEvent(EVENT_BRAND_OF_ARGUS, 15s - earlier);
        if (_nights)
            events.ScheduleEvent(EVENT_GUARDS, 24s);
        if (_nights < NightCount)
            events.ScheduleEvent(EVENT_NIGHT, 125s);
    }

    void EverySecond()
    {
        CheckBrands();
        // Two states of his servants do something at the moment they end.
        WatchEnd(SPELL_VOLATILE_WOUND, _wounded, [this](Player* player)
        {
            AddZone(player->GetPosition(), NetherZoneRadius, 30s, SPELL_NETHER_ZONE_LOOK, SPELL_NETHER_ZONE, 3);
        });
        WatchEnd(SPELL_BURNING_SOUL, _burning, [this](Player* player)
        {
            ShowBlow(player->GetPosition(), SPELL_BURNING_SOUL_HIT);
            for (Player* victim : GetFighters(me->GetMap(), player->GetPosition(), SoulRadius))
                Strike(me, victim, SPELL_BURNING_SOUL_HIT, 10);
        });

        for (Player* player : Fighters())
            if (HasAuraFor(player, SPELL_BURNING_SOUL))
                player->ModifyPower(POWER_MANA, -int32(CalculatePct(player->GetMaxPower(POWER_MANA),
                    IsBot(player) ? 3 : 7)));
    }

    void WatchEnd(uint32 spellId, GuidSet& bearers, std::function<void(Player*)> const& atEnd)
    {
        GuidSet now;
        for (Player* player : Fighters())
        {
            if (HasAuraFor(player, spellId))
                now.insert(player->GetGUID());
            else if (bearers.count(player->GetGUID()))
                atEnd(player);
        }
        bearers = now;
    }

    // The picture of a blow whose victims the script picks: a helper hits itself with it, for nothing.
    void ShowBlow(Position const& place, uint32 spellId)
    {
        int32 const nothing = 0;
        if (Creature* helper = PlaceMark(me, place, 3s, 0))
            helper->CastCustomSpell(helper, SpellFor(me, spellId), &nothing, nullptr, nullptr, true);
    }

    // ---- the plague ------------------------------------------------------------------------------------------------
    std::vector<Player*> Plagued() const
    {
        std::vector<Player*> players = Fighters();
        std::erase_if(players, [](Player* player) { return !HasAuraFor(player, SPELL_CARRION_PLAGUE); });
        return players;
    }

    void Infect(Player* player)
    {
        me->CastSpell(player, SPELL_CARRION_PLAGUE, true);
        DCPandaria::SayIfText(me, SAY_WARN_CARRION_PLAGUE, player);
    }

    // As many bots as the healers of such a raid can bear have it at the same time.
    bool CanInfect(Player* player) const
    {
        return !IsBot(player) || (!HasAuraFor(player, SPELL_CARRION_PLAGUE)
            && Plagued().size() < OnePer(me->GetMap(), 4, 2, 6));
    }

    void SpreadPlague()
    {
        for (Player* player : PickVictims(me, ArenaRadius, OnePer(me->GetMap(), 8, 1, 3), SPELL_CARRION_PLAGUE))
            if (CanInfect(player))
                Infect(player);
    }

    // One swarm flies at each of the plagued, straight through whoever stands between him and them.
    void SendSwarms()
    {
        // Both effects of the spell go to a line of area triggers (target 134): its 3.3.5 row has none of them.
        int32 const amount = LegionAmount(IsHeroic() ? 628600.0f : 449400.0f);
        std::vector<Player*> const goals = Plagued();
        for (Player* goal : goals)
            if (Creature* mark = PlaceMark(me, goal->GetPosition(), 1200ms, 0))
                SetBeam(mark, me->GetGUID(), VISUAL_BEAM);

        for (Player* player : Fighters())
        {
            bool const isHit = std::any_of(goals.begin(), goals.end(), [this, player](Player* goal)
            {
                return player == goal || (me->GetExactDist2d(player) < me->GetExactDist2d(goal)
                    && DistanceToRay(me->GetPosition(), me->GetAngle(goal), player->GetPosition()) <= SwarmHalfWidth);
            });
            if (!isHit)
                continue;

            StrikeFor(me, player, SPELL_SEEKER_SWARM, SpareBot(player, amount, 12));
            if (player->IsAlive() && CanInfect(player))
                Infect(player);
        }
    }

    // ---- the feast -------------------------------------------------------------------------------------------------
    void Feast()
    {
        Unit* victim = me->GetVictim();
        if (!victim)
            return;

        DCPandaria::SayIfText(me, SAY_FEAST_OF_BLOOD);
        me->CastSpell(victim, SPELL_FEAST_OF_BLOOD, true);
        float const first = RandomAngle();
        for (uint8 number = 0; number < 3; ++number)
        {
            Position const place = GroundPoint(me, victim->GetPosition(), 5.0f,
                first + 2.0f * float(M_PI) * number / 3.0f);
            if (Creature* blood = me->SummonCreature(NPC_TAINTED_BLOOD, place, TEMPSUMMON_MANUAL_DESPAWN))
                blood->AI()->SetGUID(victim->GetGUID());
        }
        RelieveTank(me, SPELL_FEAST_OF_BLOOD, 2, ArenaRadius);
    }

    // ---- the echoes ------------------------------------------------------------------------------------------------
    void RaiseSpires()
    {
        _spires.clear();
        float const first = ArenaCenter.GetAngle(me) - float(M_PI) / 4.0f;
        for (uint8 number = 0; number < 4; ++number)
            scheduler.Schedule(500ms * number + 1ms, [this, angle = first + number * float(M_PI) / 2.0f](
                TaskContext /*context*/) { RaiseSpire(GroundPoint(me, ArenaCenter, SpireDistance, angle)); });
    }

    void RaiseSpire(Position const& place)
    {
        Creature* spire = me->SummonCreature(NPC_FEL_SPIRE, place, TEMPSUMMON_TIMED_DESPAWN, 20 * IN_MILLISECONDS);
        if (!spire)
            return;

        MakeProp(spire);
        ShowLook(spire, SPELL_SPIRE_LOOK);
        _spires.push_back(spire->GetGUID());
        for (Player* player : GetFighters(me->GetMap(), place, SpireKnockRadius))
            PushFrom(place, player, 10.0f, 5.0f);
    }

    void BreakSpire(ObjectGuid const& guid)
    {
        if (Creature* spire = me->GetMap()->GetCreature(guid))
        {
            HideLook(spire, SPELL_SPIRE_LOOK);
            ShowLook(spire, SPELL_SPIRE_BROKEN);
            spire->DespawnOrUnsummon(3s);
        }
    }

    void StartEchoes()
    {
        scheduler.Schedule(500ms, [this](TaskContext context)
        {
            if (me->HasUnitState(UNIT_STATE_CASTING))
            {
                EchoTick(context.GetRepeatCounter() % 2 == 0);
                if (context.GetRepeatCounter() + 1 < EchoTicks)
                {
                    context.Repeat();
                    return;
                }
            }

            for (ObjectGuid const& guid : _spires)
                BreakSpire(guid);
            _spires.clear();
        });
    }

    // Who has one of the spires between himself and him is safe.
    bool IsBehind(Player* player, Creature* spire) const
    {
        return player->GetExactDist2d(spire) <= ShelterRadius
            && me->GetExactDist2d(spire) < me->GetExactDist2d(player)
            && DistanceToRay(me->GetPosition(), me->GetAngle(player), spire->GetPosition()) <= ShelterHalfWidth;
    }

    void EchoTick(bool isLookDue)
    {
        std::vector<Player*> const players = Fighters();
        std::size_t const room = std::max<std::size_t>((players.size() + 3) / 4, 2);
        GuidSet sheltered;
        std::erase_if(_spires, [&](ObjectGuid const& guid)
        {
            Creature* spire = me->GetMap()->GetCreature(guid);
            if (!spire)
                return true;

            if (isLookDue)
                me->CastSpell(spire, SPELL_SPIRE_HIT, true);
            std::size_t guests = 0;
            for (Player* player : players)
                if (IsBehind(player, spire))
                {
                    sheltered.insert(player->GetGUID());
                    if (!IsBot(player))
                        ++guests;
                }

            if (guests <= room)
                return false;

            BreakSpire(guid);
            return true;
        });

        for (Player* player : players)
        {
            if (!player->IsAlive())
                continue;

            if (sheltered.count(player->GetGUID()))
            {
                if (!IsBot(player))
                    HoldAura(me, player, SPELL_SPIRE_SHELTER, 1s);
            }
            else if (IsBot(player))
                Strike(me, player, SPELL_ECHOES_OF_THE_VOID_HIT, 2);
            else
                me->CastSpell(player, SPELL_ECHOES_OF_THE_VOID_HIT, true);
        }
    }

    // ---- the brand -------------------------------------------------------------------------------------------------
    void BrandPlayers()
    {
        _brandTime = _fightTime;
        for (Player* player : PickVictims(me, ArenaRadius, OnePer(me->GetMap(), 10, 1, 3), SPELL_BRAND_OF_ARGUS))
        {
            // On a bot, which stays among the others, it goes off when its time is up.
            Milliseconds const time = IsBot(player) ? 10s : 600s;
            HoldAura(me, player, SPELL_BRAND_OF_ARGUS, time);
            HoldAura(me, player, SPELL_BRAND_OF_ARGUS_LOOK, time);
        }
    }

    // Four seconds to get away, then it goes off as soon as its bearer stands among others.
    void CheckBrands()
    {
        if (_isNight || !_brandTime || _fightTime < _brandTime + 4 * IN_MILLISECONDS)
            return;

        for (Player* player : Fighters())
        {
            Aura* brand = GetAuraFor(player, SPELL_BRAND_OF_ARGUS);
            if (!brand || (IsBot(player) ? brand->GetDuration() > 1500
                : GetFighters(me->GetMap(), player->GetPosition(), BrandRadius).size() < BrandClump))
                continue;

            RemoveAuraFor(player, SPELL_BRAND_OF_ARGUS);
            RemoveAuraFor(player, SPELL_BRAND_OF_ARGUS_LOOK);
            Position const place = player->GetPosition();
            ShowBlow(place, SPELL_BRAND_OF_ARGUS_HIT);
            // Two percent less for every yard.
            for (Player* victim : Fighters())
                Strike(me, victim, SPELL_BRAND_OF_ARGUS_HIT, 10,
                    std::max(1.0f - 0.02f * victim->GetExactDist2d(place), 0.01f));
        }
    }

    // ---- the guards ------------------------------------------------------------------------------------------------
    void CallGuards()
    {
        DCPandaria::SayIfText(me, SAY_GUARDS);
        for (Position const& place : GuardPlaces)
            me->SummonCreature(NPC_FELSWORN_SPELLGUARD, place, TEMPSUMMON_MANUAL_DESPAWN);
        if (_nights >= NightCount)
            me->SummonCreature(NPC_SIGHTLESS_WATCHER, WatcherPlace, TEMPSUMMON_MANUAL_DESPAWN);
    }

    // ---- the night -------------------------------------------------------------------------------------------------
    void ShowBoss(bool isShown)
    {
        if (isShown)
        {
            me->RestoreDisplayId();
            me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
        }
        else
        {
            me->SetDisplayId(DisplayInvisible);
            me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
        }
    }

    void StartNight()
    {
        ++_nights;
        _isNight = true;
        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        me->GetMotionMaster()->Clear();
        me->StopMoving();
        ShowBoss(false);
        for (uint32 entry : { NPC_TAINTED_BLOOD, NPC_FELSWORN_SPELLGUARD, NPC_SIGHTLESS_WATCHER })
            ForEachSummon(entry, [](Creature* servant) { servant->DespawnOrUnsummon(); });
        for (Player* player : Fighters())
            HoldAura(me, player, SPELL_ILLUSIONARY_NIGHT_LOOK, Seconds(NightLength));

        events.Reset();
        events.ScheduleEvent(EVENT_BATS, 1s);
        events.ScheduleEvent(EVENT_NIGHTMARE, 7s);
        events.ScheduleEvent(EVENT_DAWN, Seconds(NightLength));
    }

    void EndNight()
    {
        _isNight = false;
        me->InterruptNonMeleeSpells(false);
        ShowBoss(true);
        me->SetReactState(REACT_AGGRESSIVE);
        RemoveZones(SPELL_ESSENCE_OF_NIGHT);
        for (uint32 entry : { NPC_PHANTASMAL_BLOODFANG, NPC_CARRION_NIGHTMARE })
            ForEachSummon(entry, [](Creature* shade) { shade->DespawnOrUnsummon(); });
        for (Player* player : Fighters())
        {
            RemoveAuraFor(player, SPELL_ILLUSIONARY_NIGHT_LOOK);
            if (HasAuraFor(player, SPELL_ESSENCE_OF_NIGHT))
                HoldAura(me, player, SPELL_ESSENCE_OF_NIGHT, 30s);
        }
        ScheduleAttacks(3s);
    }

    void CallBats()
    {
        for (std::size_t number = 0; number < OnePer(me->GetMap(), 5, 2, 5); ++number)
            if (Creature* bat = me->SummonCreature(NPC_PHANTASMAL_BLOODFANG,
                GroundPoint(me, ArenaCenter, frand(10.0f, 35.0f), RandomAngle()), TEMPSUMMON_MANUAL_DESPAWN))
            {
                ShowLook(bat, SPELL_BAT_LOOK);
                DoZoneInCombat(bat, 100.0f);
            }
    }

    void LeaveEssence(Position const& place)
    {
        Player* bot = nullptr;
        for (Player* player : GetFighters(me->GetMap(), place, EssenceReach))
            if (IsBot(player) && !HasAuraFor(player, SPELL_ESSENCE_OF_NIGHT)
                && (!bot || player->GetExactDist2d(place) < bot->GetExactDist2d(place)))
                bot = player;

        if (bot)
        {
            HoldAura(me, bot, SPELL_ESSENCE_OF_NIGHT, Seconds(NightLength + 30));
            return;
        }

        AddZone(place, EssenceRadius, 10s, SPELL_ESSENCE_OF_NIGHT_LOOK, SPELL_ESSENCE_OF_NIGHT,
            [this](Creature* mark, Player* player)
            {
                if (HasAuraFor(player, SPELL_ESSENCE_OF_NIGHT))
                    return;

                HoldAura(me, player, SPELL_ESSENCE_OF_NIGHT, Seconds(NightLength + 30));
                mark->DespawnOrUnsummon(1ms);
            });
    }

    GuidVector _spires;
    GuidSet _wounded;
    GuidSet _burning;
    uint32 _brandTime = 0;
    uint32 _lastKill = 0;
    uint32 _waitTime = 0;
    uint8 _nights = 0;
    bool _isNight = false;
    bool _isBerserk = false;
    bool _hasLongPause = false;
};

// His servants. The Vampiric Aura heals them with every swing as long as they are near him.
struct TichondriusServantAI : public NightholdAddAI
{
    TichondriusServantAI(Creature* creature) : NightholdAddAI(creature)
    {
        MakeSteadfast(me);
    }

    void DamageDealt(Unit* victim, uint32& damage, DamageEffectType type, SpellSchoolMask /*school*/) override
    {
        Creature* boss = FindCreature(instance, DATA_TICHONDRIUS);
        if (type != DIRECT_DAMAGE || !boss || me->GetExactDist2d(boss) > VampiricRadius)
            return;

        // Seven times the damage, ten times while the victim has the mark of the feast. Bots do not lead them away.
        int32 const times = IsMostlyBots(me->GetMap()) ? 3 : HasAuraFor(victim, SPELL_FEAST_OF_BLOOD) ? 10 : 7;
        int32 const heal = int32(damage) * times;
        me->CastCustomSpell(me, SPELL_VAMPIRIC_HEAL, &heal, nullptr, nullptr, true);
    }
};

// 108934 - Tainted Blood
struct npc_tichondrius_tainted_blood : public TichondriusServantAI
{
    npc_tichondrius_tainted_blood(Creature* creature) : TichondriusServantAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void SetGUID(ObjectGuid const& guid, int32 /*id*/) override { _prey = guid; }

    void UpdateAI(uint32 diff) override
    {
        _time += diff;
        if (_time >= 2 * IN_MILLISECONDS)
        {
            _time = 0;
            Hunt();
        }

        TichondriusServantAI::UpdateAI(diff);
    }

private:
    // It wants the one it was made of, after that whoever is nearest.
    void Hunt()
    {
        Player* prey = ObjectAccessor::GetPlayer(*me, _prey);
        if (prey && prey->IsAlive() && me->GetVictim() == prey)
            return;

        if (!prey || !prey->IsAlive())
        {
            prey = nullptr;
            for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), 80.0f))
                if (!prey || me->GetExactDist2d(player) < me->GetExactDist2d(prey))
                    prey = player;
        }

        if (!prey)
            return;

        _prey = prey->GetGUID();
        me->SetReactState(REACT_AGGRESSIVE);
        me->GetThreatMgr().AddThreat(prey, 1000.0f, nullptr, true, true);
        me->GetThreatMgr().FixateTarget(prey);
        AttackStart(prey);
    }

    ObjectGuid _prey;
    uint32 _time = 0;
};

// 108591 - Felsworn Spellguard
struct npc_tichondrius_spellguard : public TichondriusServantAI
{
    npc_tichondrius_spellguard(Creature* creature) : TichondriusServantAI(creature) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_TELEPORT, true);
        DoZoneInCombat(me, 100.0f);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_VOLATILE_WOUND, 4s);
        events.ScheduleEvent(EVENT_RAPID_PURSUIT, 4500ms);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        if (eventId == EVENT_VOLATILE_WOUND)
        {
            DoCastVictim(SPELL_VOLATILE_WOUND, true);
            events.Repeat(4s);
        }
        else
        {
            DoCastSelf(SPELL_RAPID_PURSUIT, true);
            events.Repeat(6s);
        }
    }
};

// 108593 - Sightless Watcher
struct npc_tichondrius_watcher : public TichondriusServantAI
{
    npc_tichondrius_watcher(Creature* creature) : TichondriusServantAI(creature) { }

    void Reset() override
    {
        TichondriusServantAI::Reset();
        scheduler.CancelAll();
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        ShowLook(me, SPELL_FEL_DISSOLVE_IN);
        DoZoneInCombat(me, 100.0f);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_BURNING_SOUL, 9s);
        if (IsHeroic())
            events.ScheduleEvent(EVENT_RING_OF_SHADOWS, 11s);
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
        TichondriusServantAI::UpdateAI(diff);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        if (eventId == EVENT_BURNING_SOUL)
        {
            BurnHealer();
            events.Repeat(14s);
        }
        else
        {
            DoCastSelf(SPELL_RING_OF_SHADOWS);
            events.Repeat(24s);
        }
    }

    // The ring goes along with it: safe is who stands close by or far away.
    void OnSpellCast(SpellInfo const* spell) override
    {
        if (spell->Id != SpellFor(me, SPELL_RING_OF_SHADOWS))
            return;

        scheduler.Schedule(1s, [this](TaskContext context)
        {
            if (!me->IsAlive() || !me->HasUnitState(UNIT_STATE_CASTING))
                return;

            for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), RingOuter))
                if (me->GetExactDist2d(player) >= RingInner)
                    HurtIn(me, player, SPELL_RING_OF_SHADOWS_DAMAGE, 3);
            context.Repeat();
        });
    }

private:
    void BurnHealer()
    {
        Player* healer = PickFighter(me->GetMap(), me->GetPosition(), 80.0f, [](Player* player)
            { return IsHealer(player) && !HasAuraFor(player, SPELL_BURNING_SOUL); });
        if (!healer)
            return;

        // Until another healer takes it off; who is a bot suffers a third.
        int32 const amount = ValueOf(me, SPELL_BURNING_SOUL, EFFECT_1) / (IsBot(healer) ? 3 : 1);
        me->CastCustomSpell(healer, SPELL_BURNING_SOUL, nullptr, &amount, nullptr, false);
    }
};

// 108739 - Carrion Nightmare: his shadow at the wall, which rushes once through the room
struct npc_tichondrius_nightmare : public ScriptedAI
{
    npc_tichondrius_nightmare(Creature* creature) : ScriptedAI(creature)
    {
        MakeProp(me);
        // The spell would stun its caster along with the others.
        me->ApplySpellImmune(0, IMMUNITY_STATE, SPELL_AURA_MOD_STUN, true);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        ShowLook(me, SPELL_NIGHTMARE_LOOK);
        scheduler.Schedule(1s, [this](TaskContext /*context*/)
        {
            Player* target = nullptr;
            for (Player* player : GetFighters(me->GetMap(), ArenaCenter, ArenaRadius))
                if (!target || player->GetExactDist2d(ArenaCenter) < target->GetExactDist2d(ArenaCenter))
                    target = player;
            if (target)
                _rush.Start(me, target, SPELL_CARRION_NIGHTMARE);
        });
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        if (spell->Id != SpellFor(me, SPELL_CARRION_NIGHTMARE))
            return;

        for (Player* player : GetFighters(me->GetMap(), ArenaCenter, ArenaRadius))
        {
            if (me->GetExactDist2d(player) > NightmareLength
                || DistanceToRay(me->GetPosition(), me->GetOrientation(), player->GetPosition()) > NightmareHalfWidth)
                continue;

            Strike(me, player, SPELL_CARRION_NIGHTMARE, 25);
            if (player->IsAlive() && !IsBot(player))
                HoldAura(me, player, SPELL_CARRION_NIGHTMARE, 3s);
        }
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
        _rush.IsRunning(me);
    }

private:
    AimedCast _rush;
};

void AddSC_dc_boss_tichondrius()
{
    RegisterNightholdCreatureAI(boss_tichondrius);
    RegisterNightholdCreatureAI(npc_tichondrius_tainted_blood);
    RegisterNightholdCreatureAI(npc_tichondrius_spellguard);
    RegisterNightholdCreatureAI(npc_tichondrius_watcher);
    RegisterNightholdCreatureAI(npc_tichondrius_nightmare);
}
