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
 * The Emerald Nightmare - Cenarius
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/TheEmeraldNightmare/boss_cenarius.cpp), GPL-2.0-or-later.
 *
 *   boss_cenarius_dc                   creature 104636
 *   npc_en_malfurion_dc                creature 106482
 *   npc_cenarius_force_dc              creature 105468, 105494, 105495
 *   npc_cenarius_wisp_dc               creature 106304
 *   npc_cenarius_ally_dc               creature 106667, 106809, 106831
 *   npc_cenarius_roots_dc              creature 108040
 *   spell_cenarius_ancient_dream_dc    spell 211939
 *
 * Creeping Nightmares grow on everybody for the whole fight. Every 75 seconds three seeds of the forest appear, and ten
 * seconds later each becomes a Force of the Nightmare that fights the raid. Malfurion cleanses the ground under one of
 * them, the one with the most players around it: it becomes an ally for a minute, and whoever stands there loses the
 * Creeping Nightmares. Brambles wander after players and leave thorns. At 35 percent Cenarius gives himself to the
 * Nightmare: no more forces, but the Spear on the tank, and roots around Malfurion that have to be destroyed before he
 * dies.
 *
 * DC deltas vs LegionCore:
 *   * The seeds and what grows out of them stand in the boss script; the allies help with the one ability each of them
 *     is there for, their attacks are only pictures (as in Legion).
 *   * Aura of Dread Thorns gives back a fifth of the damage, at most an eighth of a player's health in a second: damage
 *     is higher in relation to health at level 255 than in Legion. It stays away from raids of mostly bots.
 *   * Bots have no more than 25 Creeping Nightmares.
 *   * The waves go on after the sixth until Cenarius is at 35 percent.
 *   * Nightmare Blast and Beasts of Nightmare (Mythic) are not ported.
 */

#include "emerald_nightmare_dc.h"

using namespace EmeraldNightmare;
using namespace DCNightmare;

namespace
{
enum CenariusSpells
{
    SPELL_CREEPING_NIGHTMARES       = 210279,
    SPELL_FORCES_OF_NIGHTMARE       = 212726,
    SPELL_NIGHTMARE_BRAMBLES        = 210290,
    SPELL_BRAMBLE_SWARM             = 210331,       // look
    SPELL_BRAMBLES                  = 210311,       // look
    SPELL_BRAMBLES_HIT              = 214308,
    SPELL_BRAMBLES_ROOT             = 210315,
    SPELL_DREAD_THORNS              = 210340,       // look
    SPELL_DREAD_THORNS_HIT          = 210342,
    SPELL_OVERWHELMING_NIGHTMARE    = 217368,
    SPELL_SPEAR_OF_NIGHTMARES       = 214529,
    SPELL_NIGHTMARES                = 214712,
    SPELL_ENTANGLING_NIGHTMARES     = 214460,       // look
    SPELL_ENTANGLED                 = 214505,

    // The seeds
    SPELL_GERMINATING               = 210861,
    SPELL_TORMENTED                 = 212466,
    SPELL_TORMENTED_CLEANSED        = 212467,
    SPELL_INCUBATING                = 212231,
    SPELL_SUMMONING                 = 212241,

    // Malfurion
    SPELL_CLEANSING_GROUND          = 212630,
    SPELL_CLEANSING_GROUND_FAST     = 214249,
    SPELL_CLEANSED_GROUND           = 212639,       // look
    SPELL_STORMS_RAGE               = 214713,

    // Forces of the Nightmare
    SPELL_DESICCATING_STOMP         = 211073,
    SPELL_DESICCATION               = 211156,
    SPELL_ROTTEN_BREATH             = 211192,
    SPELL_ROTTEN_BREATH_HIT         = 211196,
    SPELL_NIGHTMARE_BUFFET          = 211178,
    SPELL_NIGHTMARE_JAVELIN         = 211498,       // the missile
    SPELL_NIGHTMARE_JAVELIN_HIT     = 211507,
    SPELL_TWISTED_TOUCH_OF_LIFE     = 211368,
    SPELL_SCORNED_TOUCH             = 211471,
    SPELL_SCORNED_TOUCH_HIT         = 211472,
    SPELL_DESTRUCTIVE_NIGHTMARES    = 210617,       // look
    SPELL_DESTRUCTIVE_NIGHTMARES_HIT = 210619,

    // Allies
    SPELL_NATURES_FURY              = 215099,
    SPELL_REPLENISHING_ROOTS        = 211619,
    SPELL_REPLENISHED               = 211612,
    SPELL_POISON_BLAST              = 216510,
    SPELL_ANCIENT_DREAM             = 211939,
    SPELL_JAVELIN_TOSS              = 215106,
    SPELL_UNBOUND_TOUCH             = 211989,
    SPELL_UNBOUND_ESSENCE           = 211990,
    SPELL_CLEANSING_DETONATE        = 211878
};

enum CenariusTexts
{
    SAY_AGGRO                       = 0,
    EMOTE_FORCES                    = 1,
    SAY_FORCES                      = 2,
    SAY_BRAMBLES                    = 3,
    SAY_ENTANGLE                    = 4,
    SAY_SECOND_PHASE                = 5,
    SAY_DEATH                       = 6,

    SAY_MALFURION_INTRO_1           = 0,
    SAY_MALFURION_INTRO_2           = 1,
    SAY_MALFURION_OUTRO_1           = 3             // to 6
};

enum CenariusEvents
{
    EVENT_CREEPING                  = 1,
    EVENT_SECOND,
    EVENT_FORCES,
    EVENT_SEEDS,
    EVENT_CLEANSE,
    EVENT_HATCH,
    EVENT_BRAMBLES,
    EVENT_SWARMS,
    EVENT_SPEAR,
    EVENT_ENTANGLE,
    EVENT_FAST_CLEANSE,

    EVENT_ATTACK,
    EVENT_ABILITY,
    EVENT_JAVELIN,
    EVENT_TOUCH_OF_LIFE,
    EVENT_BUFFET,
    EVENT_TALK
};

uint32 const NPC_NIGHTMARE_CENARIUS = 113534;       // only its look

Position const GroveCenter          = { 11366.2f, -12695.1f, 486.91f, 0.0f };
float const GroveRadius             = 75.0f;
float const GroveLeash              = 58.0f;
Position const MalfurionPlace       = { 11359.5f, -12665.9f, 487.3f, 4.79f };

Position const SeedPlaces[4]        =
{
    { 11392.7f, -12723.7f, 487.0f, 2.3f },
    { 11339.5f, -12719.2f, 487.33f, 0.8f },
    { 11340.0f, -12667.8f, 487.45f, 5.5f },
    { 11391.2f, -12670.0f, 487.18f, 3.9f }
};

uint8 const SeedsPerWave            = 3;

struct Seed
{
    uint32 Entry;
    uint8 Place;
};

Seed const Waves[6][SeedsPerWave]   =
{
    { { NPC_TORMENTED_SOULS, 0 },    { NPC_NIGHTMARE_SAPLING, 1 },     { NPC_CORRUPTED_EMERALD_EGG, 3 } },
    { { NPC_TORMENTED_SOULS, 0 },    { NPC_CORRUPTED_NATURE, 2 },      { NPC_CORRUPTED_EMERALD_EGG, 3 } },
    { { NPC_NIGHTMARE_SAPLING, 1 },  { NPC_CORRUPTED_NATURE, 2 },      { NPC_CORRUPTED_NATURE, 3 } },
    { { NPC_TORMENTED_SOULS, 0 },    { NPC_CORRUPTED_EMERALD_EGG, 2 }, { NPC_CORRUPTED_EMERALD_EGG, 3 } },
    { { NPC_NIGHTMARE_SAPLING, 1 },  { NPC_CORRUPTED_NATURE, 2 },      { NPC_CORRUPTED_NATURE, 3 } },
    { { NPC_TORMENTED_SOULS, 0 },    { NPC_CORRUPTED_NATURE, 2 },      { NPC_CORRUPTED_NATURE, 3 } }
};

float const FirstEnergy             = 90.0f;
float const EnergyPerSecond         = 4.0f / 3.0f;
float const CleansedRadius          = 12.0f;
float const ThornsRadius            = 10.0f;
uint32 const ThornsTime             = 45 * IN_MILLISECONDS;
uint8 const CreepingOfBots          = 25;
uint8 const CreepingMost            = 100;
Milliseconds const AllyTime         = 58s;
float const NightmaresRadius        = 9.0f;

uint32 LookOfSeed(uint32 entry)
{
    switch (entry)
    {
        case NPC_NIGHTMARE_SAPLING:
            return SPELL_GERMINATING;
        case NPC_TORMENTED_SOULS:
            return SPELL_TORMENTED;
        case NPC_CORRUPTED_EMERALD_EGG:
            return SPELL_INCUBATING;
        default:
            return SPELL_SUMMONING;
    }
}

// What grows out of a seed: the enemy, or the friend if the ground is cleansed.
uint32 FruitOf(uint32 entry, bool isCleansed)
{
    switch (entry)
    {
        case NPC_NIGHTMARE_SAPLING:
            return isCleansed ? NPC_CLEANSED_ANCIENT : NPC_NIGHTMARE_ANCIENT;
        case NPC_TORMENTED_SOULS:
            return isCleansed ? NPC_WISP : NPC_CORRUPTED_WISP;
        case NPC_CORRUPTED_EMERALD_EGG:
            return isCleansed ? NPC_EMERALD_DRAKE : NPC_ROTTEN_DRAKE;
        default:
            return isCleansed ? NPC_REDEEMED_SISTER : NPC_TWISTED_SISTER;
    }
}

void Cleanse(Player* player)
{
    RemoveAuraFor(player, SPELL_CREEPING_NIGHTMARES);
}
}

struct boss_cenarius_dc : public NightmareBossAI
{
    boss_cenarius_dc(Creature* creature) : NightmareBossAI(creature, DATA_CENARIUS, GroveCenter, GroveRadius)
    {
        MakeSteadfast(me);
    }

    void Reset() override
    {
        NightmareBossAI::Reset();
        _energy = FirstEnergy;
        _thornsTime = 0;
        _changeTime = 0;
        _waveCount = 0;
        _isSecondPhase = false;
        _seeds.clear();
        _swarms.clear();
        _malfurion.Clear();
        SetEnergy(me, int32(_energy));
        LookLike(me, NPC_CENARIUS);
        me->SetReactState(REACT_AGGRESSIVE);

        scheduler.Schedule(1s, [this](TaskContext /*context*/)
        {
            if (!me->IsAlive() || IsFighting() || !_malfurion.IsEmpty())
                return;

            if (Creature* malfurion = me->SummonCreature(NPC_MALFURION, MalfurionPlace, TEMPSUMMON_MANUAL_DESPAWN))
                _malfurion = malfurion->GetGUID();
        });
    }

    void JustEngagedWith(Unit* who) override
    {
        NightmareBossAI::JustEngagedWith(who);
        if (!IsFighting())
            return;

        Talk(SAY_AGGRO);
        always.ScheduleEvent(EVENT_CREEPING, 2s);
        always.ScheduleEvent(EVENT_SECOND, 1s);
        always.ScheduleEvent(EVENT_SWARMS, 1s);
        events.ScheduleEvent(EVENT_BRAMBLES, 25s);
        if (Creature* malfurion = GetMalfurion())
            malfurion->AI()->DoAction(ACTION_START);
    }

    void JustDied(Unit* killer) override
    {
        Talk(SAY_DEATH);
        NightmareBossAI::JustDied(killer);
        // Malfurion comes to his teacher and tells the raid what waits ahead.
        Position const place = PointFrom(me->GetPosition(), 6.0f, me->GetAngle(&GroveCenter));
        if (Creature* malfurion = me->SummonCreature(NPC_MALFURION, place, TEMPSUMMON_MANUAL_DESPAWN))
        {
            malfurion->SetFacingToObject(me);
            malfurion->AI()->DoAction(ACTION_STOP);
        }
    }

    void DoAction(int32 action) override
    {
        // Malfurion is dead.
        if (action == ACTION_RESET && IsFighting())
            EnterEvadeMode(EVADE_REASON_OTHER);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*mask*/) override
    {
        if (!_isSecondPhase && IsFighting() && me->HealthBelowPctDamaged(35, damage))
            StartSecondPhase();
    }

    void UpdateAI(uint32 diff) override
    {
        if (!RunFight(diff))
            return;

        if (me->GetExactDist2d(&_center) > GroveLeash)
        {
            EnterEvadeMode(EVADE_REASON_BOUNDARY);
            return;
        }

        CheckBerserk(11 * MINUTE * IN_MILLISECONDS);
        _thornsTime = _thornsTime > diff ? _thornsTime - diff : 0;
        if (_changeTime)
        {
            if (_changeTime > diff)
                _changeTime -= diff;
            else
                FinishChange();
            return;
        }

        RunEvents();
        if (!me->HasUnitState(UNIT_STATE_CASTING))
            DoMeleeAttackIfReady();
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spell) override
    {
        if (spell->Id != SpellFor(me, SPELL_SPEAR_OF_NIGHTMARES) || !target->IsPlayer())
            return;

        // Outside of the spell that is just being dealt with.
        ObjectGuid const guid = target->GetGUID();
        scheduler.Schedule(1ms, [this, guid](TaskContext /*context*/)
        {
            Player* player = ObjectAccessor::GetPlayer(*me, guid);
            if (IsFighting() && player && player->IsAlive())
                PlantSpear(player);
        });
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_CREEPING:
                CreepOn();
                always.ScheduleEvent(EVENT_CREEPING, 2s);
                break;
            case EVENT_SECOND:
                GainEnergy();
                always.ScheduleEvent(EVENT_SECOND, 1s);
                break;
            case EVENT_SWARMS:
                LeadSwarms();
                always.ScheduleEvent(EVENT_SWARMS, 1s);
                break;
            case EVENT_FORCES:
                CallForces();
                break;
            case EVENT_SEEDS:
                PlantSeeds();
                break;
            case EVENT_CLEANSE:
                CleanseSeed();
                break;
            case EVENT_HATCH:
                HatchSeeds();
                break;
            case EVENT_BRAMBLES:
                CastBrambles();
                events.ScheduleEvent(EVENT_BRAMBLES, 30s);
                break;
            case EVENT_SPEAR:
                DoCastVictim(SPELL_SPEAR_OF_NIGHTMARES);
                events.ScheduleEvent(EVENT_SPEAR, 18s);
                break;
            case EVENT_ENTANGLE:
                EntangleMalfurion();
                events.ScheduleEvent(EVENT_ENTANGLE, 51s);
                break;
            case EVENT_FAST_CLEANSE:
                CleanseClump();
                always.ScheduleEvent(EVENT_FAST_CLEANSE, 60s);
                break;
            default:
                break;
        }
    }

    // True for a creature that stands in the Aura of Dread Thorns.
    bool IsThorny(Creature* creature) const
    {
        return _thornsTime && creature->IsWithinDist2d(me, ThornsRadius);
    }

    // Twisted Sister: the touch goes over to whoever stands near when it runs out.
    void TouchPlayers(Creature* sister)
    {
        for (Player* player : PickVictims(sister, 100.0f, OnePer(me->GetMap(), 8, 1, 3), SPELL_SCORNED_TOUCH))
            TouchPlayer(player, true);
    }

protected:
    void CleanUp() override
    {
        for (uint32 spellId : { SPELL_CREEPING_NIGHTMARES, SPELL_BRAMBLES_ROOT, SPELL_SPEAR_OF_NIGHTMARES,
            SPELL_NIGHTMARE_JAVELIN_HIT, SPELL_SCORNED_TOUCH, SPELL_ANCIENT_DREAM, SPELL_UNBOUND_TOUCH,
            SPELL_UNBOUND_ESSENCE })
            RemoveAuraFromPlayers(me, spellId);
    }

    void HurtInZone(Player* player, uint32 spellId, int32 botHealthPct) override
    {
        switch (spellId)
        {
            case SPELL_CLEANSED_GROUND:
                Cleanse(player);
                break;
            case SPELL_BRAMBLES_ROOT:
                if (HasAuraFor(player, spellId))
                    break;

                StrikeSparing(me, player, SPELL_BRAMBLES_HIT, 6);
                if (player->IsAlive())
                    me->AddAura(SpellFor(me, spellId), player);
                break;
            default:
                NightmareBossAI::HurtInZone(player, spellId, botHealthPct);
                break;
        }
    }

private:
    struct Planted
    {
        ObjectGuid Guid;
        uint32 Entry;
        Position Place;
        bool IsCleansed;
    };

    Creature* GetMalfurion() const
    {
        Creature* malfurion = me->GetMap()->GetCreature(_malfurion);
        return malfurion && malfurion->IsAlive() && malfurion->IsAIEnabled ? malfurion : nullptr;
    }

    void CreepOn()
    {
        for (Player* player : Fighters())
        {
            uint8 const stacks = StacksOf(player, SPELL_CREEPING_NIGHTMARES);
            StrikeSparing(me, player, SPELL_CREEPING_NIGHTMARES, 4, 1.0f + 0.2f * stacks);
            if (!player->IsAlive())
                continue;

            if (stacks < (IsBot(player) ? CreepingOfBots : CreepingMost))
                AddStack(me, player, SPELL_CREEPING_NIGHTMARES);
            else
                GetAuraFor(player, SPELL_CREEPING_NIGHTMARES)->RefreshDuration();
        }
    }

    void GainEnergy()
    {
        if (_isSecondPhase)
            return;

        if (_energy < 100.0f)
        {
            _energy = std::min(100.0f, _energy + EnergyPerSecond);
            if (_energy >= 100.0f)
                events.ScheduleEvent(EVENT_FORCES, 1ms);
        }
        SetEnergy(me, int32(_energy));
    }

    // ---- the forces

    void CallForces()
    {
        if (_isSecondPhase)
            return;

        Talk(EMOTE_FORCES);
        Talk(SAY_FORCES);
        DoCastSelf(SPELL_FORCES_OF_NIGHTMARE);
        _energy = 0.0f;
        always.ScheduleEvent(EVENT_SEEDS, 3s);
    }

    void PlantSeeds()
    {
        if (_isSecondPhase)
            return;

        if (!IsMostlyBots(me->GetMap()))
            _thornsTime = ThornsTime;

        _seeds.clear();
        for (Seed const& seed : Waves[_waveCount % std::size(Waves)])
            if (Creature* creature = SummonProp(seed.Entry, SeedPlaces[seed.Place], 11s))
            {
                ShowLook(creature, LookOfSeed(seed.Entry));
                _seeds.push_back({ creature->GetGUID(), seed.Entry, SeedPlaces[seed.Place], false });
            }

        ++_waveCount;
        if (Creature* malfurion = GetMalfurion())
        {
            malfurion->InterruptNonMeleeSpells(false);
            malfurion->CastSpell(malfurion, SPELL_CLEANSING_GROUND, false);
        }
        always.ScheduleEvent(EVENT_CLEANSE, 8s);
        always.ScheduleEvent(EVENT_HATCH, 10s);
    }

    // The one with the most players around it.
    void CleanseSeed()
    {
        if (_seeds.empty() || !GetMalfurion())
            return;

        auto const hasFewer = [this](Planted const& left, Planted const& right)
        {
            return GetFighters(me->GetMap(), left.Place, 20.0f).size()
                < GetFighters(me->GetMap(), right.Place, 20.0f).size();
        };
        Planted& best = *std::max_element(_seeds.begin(), _seeds.end(), hasFewer);
        best.IsCleansed = true;
        CleanseGround(best.Place);
        if (best.Entry == NPC_TORMENTED_SOULS)
            if (Creature* souls = me->GetMap()->GetCreature(best.Guid))
                ShowLook(souls, SPELL_TORMENTED_CLEANSED);
    }

    void CleanseGround(Position const& place)
    {
        AddZone(place, CleansedRadius, 30s, SPELL_CLEANSED_GROUND, SPELL_CLEANSED_GROUND);
        for (Player* player : GetFighters(me->GetMap(), place, CleansedRadius))
            Cleanse(player);
    }

    void HatchSeeds()
    {
        std::vector<Planted> const seeds = std::move(_seeds);
        _seeds.clear();
        for (Planted const& seed : seeds)
        {
            uint32 const entry = FruitOf(seed.Entry, seed.IsCleansed);
            switch (entry)
            {
                case NPC_WISP:
                    ReleaseWisps();
                    break;
                case NPC_CORRUPTED_WISP:
                    for (uint8 i = 0; i < 5; ++i)
                        SummonFighter(entry, PointFrom(seed.Place, 4.0f, i * 1.2566f));
                    break;
                default:
                    if (seed.IsCleansed)
                        me->SummonCreature(entry, seed.Place, TEMPSUMMON_TIMED_DESPAWN, uint32(AllyTime.count()));
                    else
                        SummonFighter(entry, seed.Place);
                    break;
            }
        }
    }

    // Friendly wisps go where the Creeping Nightmares are worst and burst there.
    void ReleaseWisps()
    {
        std::vector<Player*> players = Fighters();
        std::sort(players.begin(), players.end(), [](Player* left, Player* right)
        {
            return StacksOf(left, SPELL_CREEPING_NIGHTMARES) > StacksOf(right, SPELL_CREEPING_NIGHTMARES);
        });
        if (players.size() > 5)
            players.resize(5);

        for (Player* player : players)
        {
            Position const place = PointFrom(player->GetPosition(), 2.0f, RandomAngle());
            if (Creature* wisp = SummonProp(NPC_WISP, place, 4s))
                wisp->CastSpell(wisp, SPELL_CLEANSING_DETONATE, false);
            scheduler.Schedule(3s, [this, place](TaskContext /*context*/)
            {
                for (Player* neighbour : GetFighters(me->GetMap(), place, 8.0f))
                    Cleanse(neighbour);
            });
        }
    }

    // ---- the brambles

    void CastBrambles()
    {
        Talk(SAY_BRAMBLES);
        for (Player* player : PickVictims(me, 80.0f, 1))
        {
            Position const place = PointFrom(player->GetPosition(), 8.0f, RandomAngle());
            DoCast(player, SPELL_NIGHTMARE_BRAMBLES);
            scheduler.Schedule(4s, [this, place](TaskContext /*context*/)
            {
                if (!IsFighting())
                    return;

                if (Creature* swarm = SummonProp(NPC_NIGHTMARE_BRAMBLES, place, 30s))
                {
                    ShowLook(swarm, SPELL_BRAMBLE_SWARM);
                    swarm->SetSpeed(MOVE_RUN, 0.5f, true);
                    _swarms.push_back({ swarm->GetGUID(), ObjectGuid::Empty });
                }
            });
        }
    }

    // Each goes after one player and leaves thorns behind.
    void LeadSwarms()
    {
        ++_swarmTicks;
        std::erase_if(_swarms, [this](std::pair<ObjectGuid, ObjectGuid> const& swarm)
        {
            return !me->GetMap()->GetCreature(swarm.first);
        });

        for (auto& [swarmGuid, targetGuid] : _swarms)
        {
            Creature* swarm = me->GetMap()->GetCreature(swarmGuid);
            if (!swarm)
                continue;

            Player* target = ObjectAccessor::GetPlayer(*me, targetGuid);
            if (!target || !target->IsAlive() || !target->IsWithinDist2d(&_center, GroveRadius))
            {
                std::vector<Player*> const targets = PickVictims(me, 80.0f, 1);
                target = targets.empty() ? nullptr : targets.front();
                targetGuid = target ? target->GetGUID() : ObjectGuid::Empty;
            }

            if (target)
                SendTo(swarm, target->GetPosition());
            if (_swarmTicks % 2 == 0)
                AddZone(swarm->GetPosition(), 2.5f, 25s, SPELL_BRAMBLES, SPELL_BRAMBLES_ROOT);
        }
    }

    // ---- the second phase

    void StartSecondPhase()
    {
        _isSecondPhase = true;
        _changeTime = 4 * IN_MILLISECONDS;
        _seeds.clear();
        events.Reset();
        for (uint32 eventId : { EVENT_SEEDS, EVENT_CLEANSE, EVENT_HATCH })
            always.CancelEvent(eventId);
        SetEnergy(me, 0);
        scheduler.Schedule(1ms, [this](TaskContext /*context*/)
        {
            Talk(SAY_SECOND_PHASE);
            me->InterruptNonMeleeSpells(false);
            me->SetControlled(true, UNIT_STATE_ROOT);
            DoCastSelf(SPELL_OVERWHELMING_NIGHTMARE);
        });
    }

    void FinishChange()
    {
        _changeTime = 0;
        me->SetControlled(false, UNIT_STATE_ROOT);
        LookLike(me, NPC_NIGHTMARE_CENARIUS);
        events.ScheduleEvent(EVENT_SPEAR, 18s);
        events.ScheduleEvent(EVENT_BRAMBLES, 25s);
        events.ScheduleEvent(EVENT_ENTANGLE, 32s);
        always.ScheduleEvent(EVENT_FAST_CLEANSE, 28s);
        if (Creature* malfurion = GetMalfurion())
            instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, malfurion);
    }

    // The spear has hit and left its stack: the first one hurts once, the second twice and so on.
    void PlantSpear(Player* target)
    {
        Position const place = target->GetPosition();
        HitSparing(me, target, SPELL_SPEAR_OF_NIGHTMARES, BotTankHitPct,
            std::max<uint8>(1, StacksOf(target, SPELL_SPEAR_OF_NIGHTMARES)));
        if (Creature* pool = AddZone(place, NightmaresRadius, 90s, VISUAL_DARK_ZONE, SPELL_NIGHTMARES, 4))
            pool->SetObjectScale(1.8f);
        RelieveTank(me, SPELL_SPEAR_OF_NIGHTMARES, 1, 60.0f);
    }

    void EntangleMalfurion()
    {
        Creature* malfurion = GetMalfurion();
        if (!malfurion || CountAlive(NPC_ENTANGLING_ROOTS))
            return;

        Talk(SAY_ENTANGLE);
        SummonFighter(NPC_ENTANGLING_ROOTS, malfurion->GetPosition(), 2000);
    }

    void CleanseClump()
    {
        Creature* malfurion = GetMalfurion();
        if (!malfurion || malfurion->HasUnitState(UNIT_STATE_STUNNED))
            return;

        malfurion->InterruptNonMeleeSpells(false);
        malfurion->CastSpell(malfurion, SPELL_CLEANSING_GROUND_FAST, false);
        scheduler.Schedule(3s, [this](TaskContext /*context*/)
        {
            if (!IsFighting() || !GetMalfurion())
                return;

            Player* best = nullptr;
            std::size_t most = 0;
            for (Player* player : Fighters())
            {
                std::size_t const count = GetFighters(me->GetMap(), player->GetPosition(), CleansedRadius).size();
                if (count > most)
                {
                    most = count;
                    best = player;
                }
            }

            if (best)
                CleanseGround(best->GetPosition());
        });
    }

    void TouchPlayer(Player* player, bool isSpreading)
    {
        MarkThen(player, SPELL_SCORNED_TOUCH, 8s, [this, isSpreading](Player* target)
        {
            RemoveAuraFor(target, SPELL_SCORNED_TOUCH);
            for (Player* victim : GetFighters(me->GetMap(), target->GetPosition(), 8.0f))
            {
                // Its damage is the second effect of the spell.
                StrikeFor(me, victim, SPELL_SCORNED_TOUCH_HIT,
                    SpareBot(victim, ValueOf(me, SPELL_SCORNED_TOUCH_HIT, EFFECT_1), 10));
                if (isSpreading && victim != target && victim->IsAlive() && !IsBot(victim)
                    && !HasAuraFor(victim, SPELL_SCORNED_TOUCH))
                    TouchPlayer(victim, false);
            }
        });
    }

    std::vector<Planted> _seeds;
    std::vector<std::pair<ObjectGuid, ObjectGuid>> _swarms;     // a swarm and the player it follows
    ObjectGuid _malfurion;
    float _energy = FirstEnergy;
    uint32 _thornsTime = 0;
    uint32 _changeTime = 0;
    uint32 _swarmTicks = 0;
    uint32 _waveCount = 0;
    bool _isSecondPhase = false;
};

namespace
{
boss_cenarius_dc* GetCenariusAI(InstanceScript* instance)
{
    Creature* cenarius = FindCreature(instance, DATA_CENARIUS);
    if (!cenarius || !cenarius->IsAlive() || !cenarius->IsAIEnabled)
        return nullptr;

    return CAST_AI(boss_cenarius_dc, cenarius->AI());
}
}

// Malfurion: in the nexus he shows the raid the way, in the Grove he fights at its side.
struct npc_en_malfurion_dc : public ScriptedAI
{
    npc_en_malfurion_dc(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript())
    {
        me->SetReactState(REACT_PASSIVE);
        if (me->IsSummon())
        {
            me->SetRegeneratingHealth(false);
            me->ReplaceAllNpcFlags(UNIT_NPC_FLAG_NONE);
        }
    }

    void AttackStart(Unit* /*who*/) override { }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void DoAction(int32 action) override
    {
        if (action == ACTION_START)
            _events.ScheduleEvent(EVENT_ATTACK, 1s);
        else if (action == ACTION_STOP)
        {
            _text = SAY_MALFURION_OUTRO_1;
            _events.ScheduleEvent(EVENT_TALK, 4s);
        }
    }

    void JustDied(Unit* /*killer*/) override
    {
        if (boss_cenarius_dc* boss = GetCenariusAI(_instance))
            boss->DoAction(ACTION_RESET);
    }

    void MoveInLineOfSight(Unit* who) override
    {
        if (_isIntroDone || me->IsSummon() || !who->IsPlayer() || !me->IsWithinDist3d(who, 60.0f)
            || _instance->GetBossState(DATA_CENARIUS) == DONE)
            return;

        _isIntroDone = true;
        _text = SAY_MALFURION_INTRO_1;
        _events.ScheduleEvent(EVENT_TALK, 4s);
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING | UNIT_STATE_STUNNED))
            return;

        switch (_events.ExecuteEvent())
        {
            case EVENT_ATTACK:
                Attack();
                _events.ScheduleEvent(EVENT_ATTACK, 3s);
                break;
            case EVENT_TALK:
                Talk(_text);
                ++_text;
                if (_text == SAY_MALFURION_INTRO_2
                    || (_text > SAY_MALFURION_OUTRO_1 && _text < SAY_MALFURION_OUTRO_1 + 4))
                    _events.ScheduleEvent(EVENT_TALK, me->IsSummon() ? 12s : 16s);
                break;
            default:
                break;
        }
    }

private:
    void Attack()
    {
        Creature* cenarius = FindCreature(_instance, DATA_CENARIUS);
        if (!cenarius || !cenarius->IsAlive())
            return;

        if (!me->IsWithinDist2d(cenarius, 28.0f))
            SendTo(me, PointFrom(cenarius->GetPosition(), 18.0f, cenarius->GetAngle(me)));
        else
        {
            me->SetFacingToObject(cenarius);
            DoCast(cenarius, SPELL_STORMS_RAGE);
        }
    }

    InstanceScript* const _instance;
    EventMap _events;
    uint8 _text = 0;
    bool _isIntroDone = false;
};

// Nightmare Ancient, Rotten Drake and Twisted Sister.
struct npc_cenarius_force_dc : public NightmareAddAI
{
    npc_cenarius_force_dc(Creature* creature) : NightmareAddAI(creature)
    {
        MakeSteadfast(me);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        if (_isStarted)
            return;

        _isStarted = true;
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        events.ScheduleEvent(EVENT_SECOND, 1s);
        switch (me->GetEntry())
        {
            case NPC_NIGHTMARE_ANCIENT:
                events.ScheduleEvent(EVENT_ABILITY, 15s);
                break;
            case NPC_ROTTEN_DRAKE:
                events.ScheduleEvent(EVENT_ABILITY, 17s);
                break;
            default:
                events.ScheduleEvent(EVENT_ABILITY, 4s);
                events.ScheduleEvent(EVENT_JAVELIN, 6s);
                events.ScheduleEvent(EVENT_TOUCH_OF_LIFE, 11s);
                break;
        }
    }

    void JustDied(Unit* /*killer*/) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType type, SpellSchoolMask /*mask*/) override
    {
        if (!attacker || type == DOT)
            return;

        Player* player = attacker->GetCharmerOrOwnerPlayerOrPlayerItself();
        boss_cenarius_dc* boss = GetCenariusAI(instance);
        if (player && boss && boss->IsThorny(me))
            _thorns[player->GetGUID()] += damage / 5;
    }

    void UpdateAI(uint32 diff) override
    {
        if (_castTime)
            Finish(diff);

        if (_aimed.IsRunning(me))
        {
            events.Update(diff);
            return;
        }

        NightmareAddAI::UpdateAI(diff);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_SECOND:
                EverySecond();
                events.ScheduleEvent(EVENT_SECOND, 1s);
                break;
            case EVENT_ABILITY:
                UseAbility();
                break;
            case EVENT_BUFFET:
                ++_buffets;
                for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), 50.0f))
                    StrikeSparing(me, player, SPELL_NIGHTMARE_BUFFET, 5, 1.0f + 0.2f * _buffets);
                events.ScheduleEvent(EVENT_BUFFET, 2s);
                break;
            case EVENT_JAVELIN:
                ThrowJavelin();
                events.ScheduleEvent(EVENT_JAVELIN, 5s, 8s);
                break;
            case EVENT_TOUCH_OF_LIFE:
                HealSomebody();
                events.ScheduleEvent(EVENT_TOUCH_OF_LIFE, 12s);
                break;
            default:
                break;
        }
    }

private:
    void EverySecond()
    {
        // What the Dread Thorns give back.
        std::map<ObjectGuid, uint32> const thorns = std::move(_thorns);
        _thorns.clear();
        for (auto const& [guid, damage] : thorns)
            if (Player* player = ObjectAccessor::GetPlayer(*me, guid))
                if (player->IsAlive())
                    StrikeFor(me, player, SPELL_DREAD_THORNS_HIT,
                        std::min(damage, player->CountPctFromMaxHealth(IsBot(player) ? 3 : 12)));

        boss_cenarius_dc* boss = GetCenariusAI(instance);
        bool const isThorny = boss && boss->IsThorny(me);
        if (isThorny && !me->HasAura(SPELL_DREAD_THORNS))
            me->AddAura(SPELL_DREAD_THORNS, me);
        else if (!isThorny)
            me->RemoveAurasDueToSpell(SPELL_DREAD_THORNS);

        if (me->GetEntry() == NPC_ROTTEN_DRAKE && !_isEnraged && me->HealthBelowPct(46))
        {
            _isEnraged = true;
            events.ScheduleEvent(EVENT_BUFFET, 1s);
        }
    }

    void UseAbility()
    {
        switch (me->GetEntry())
        {
            case NPC_NIGHTMARE_ANCIENT:
                DoCastSelf(SPELL_DESICCATING_STOMP);
                _castTime = 3 * IN_MILLISECONDS;
                events.ScheduleEvent(EVENT_ABILITY, 32s);
                break;
            case NPC_ROTTEN_DRAKE:
                BreatheRot();
                events.ScheduleEvent(EVENT_ABILITY, 25s);
                break;
            default:
                if (boss_cenarius_dc* boss = GetCenariusAI(instance))
                    boss->TouchPlayers(me);
                events.ScheduleEvent(EVENT_ABILITY, 20s);
                break;
        }
    }

    // Everybody beside the Ancient shares the stomp. If nobody is there, all of the raid pay for it.
    void Finish(uint32 diff)
    {
        if (_castTime > diff)
        {
            _castTime -= diff;
            return;
        }

        _castTime = 0;
        if (!me->IsAlive())
            return;

        std::vector<Player*> const players = GetFighters(me->GetMap(), me->GetPosition(), 10.0f);
        if (players.empty())
        {
            me->CastSpell(me, SPELL_DESICCATION, true);
            return;
        }

        int32 const amount = HitValueOf(me, SPELL_DESICCATING_STOMP, EFFECT_1) / int32(players.size());
        for (Player* player : players)
            StrikeFor(me, player, SPELL_DESICCATING_STOMP, SpareBot(player, amount, 35));
    }

    void BreatheRot()
    {
        for (Player* player : PickVictims(me, 50.0f, 1))
        {
            float const angle = me->GetAngle(player);
            if (!_aimed.Start(me, angle, SPELL_ROTTEN_BREATH))
                return;

            uint32 ticks = 0;
            Pulse(me, 1s, [angle, ticks](Unit* unit) mutable
            {
                Creature* drake = unit->ToCreature();
                ++ticks;
                if (!drake->IsAlive() || !drake->HasUnitState(UNIT_STATE_CASTING))
                    return false;

                // The first second and a half it only draws breath.
                if (ticks > 1)
                    for (Player* victim : GetFighters(drake->GetMap(), drake->GetPosition(), 45.0f))
                        if (IsInCone(drake->GetPosition(), angle, float(M_PI) / 3.0f, 45.0f, victim->GetPosition()))
                            StrikeSparing(drake, victim, SPELL_ROTTEN_BREATH_HIT, 4);
                return ticks < 6;
            });
        }
    }

    void ThrowJavelin()
    {
        for (Player* player : PickVictims(me, 60.0f, 1))
        {
            me->CastSpell(player, SPELL_NIGHTMARE_JAVELIN, true);
            Position const place = player->GetPosition();
            Pulse(me, 800ms, [place](Unit* sister)
            {
                for (Player* victim : GetFighters(sister->GetMap(), place, 4.0f))
                    AddStack(sister, victim, SPELL_NIGHTMARE_JAVELIN_HIT);
                return false;
            });
        }
    }

    // The most wounded of the forces gets a heal over time that a priest can take away. The cast can be interrupted.
    void HealSomebody()
    {
        Creature* wounded = nullptr;
        for (uint32 entry : { NPC_NIGHTMARE_ANCIENT, NPC_ROTTEN_DRAKE, NPC_TWISTED_SISTER })
        {
            std::list<Creature*> creatures;
            me->GetCreatureListWithEntryInGrid(creatures, entry, 100.0f);
            for (Creature* creature : creatures)
                if (creature->IsAlive() && creature->GetHealthPct() < (wounded ? wounded->GetHealthPct() : 95.0f))
                    wounded = creature;
        }

        if (!wounded || DoCast(wounded, SPELL_TWISTED_TOUCH_OF_LIFE) != SPELL_CAST_OK)
            return;

        uint32 ticks = 0;
        Pulse(wounded, 2s, [ticks](Unit* unit) mutable
        {
            ++ticks;
            // The cast takes two and a half seconds.
            if (ticks < 2)
                return true;

            if (!unit->IsAlive() || !HasAuraFor(unit, SPELL_TWISTED_TOUCH_OF_LIFE))
                return false;

            unit->ModifyHealth(int32(unit->CountPctFromMaxHealth(4)));
            return ticks < 6;
        });
    }

    AimedCast _aimed;
    std::map<ObjectGuid, uint32> _thorns;
    uint32 _castTime = 0;
    uint32 _buffets = 0;
    bool _isEnraged = false;
    bool _isStarted = false;
};

// Floats from player to player and bursts at each.
struct npc_cenarius_wisp_dc : public ScriptedAI
{
    npc_cenarius_wisp_dc(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript())
    {
        MakeSteadfast(me);
        me->SetReactState(REACT_PASSIVE);
        me->SetSpeed(MOVE_RUN, 0.6f, true);
    }

    void Reset() override
    {
        me->AddAura(SPELL_DESTRUCTIVE_NIGHTMARES, me);
    }

    void AttackStart(Unit* /*who*/) override { }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        _pause = _pause > diff ? _pause - diff : 0;
        if (_pause || !me->IsAlive() || _instance->GetBossState(DATA_CENARIUS) != IN_PROGRESS)
            return;

        _pause = 500;
        Player* target = ObjectAccessor::GetPlayer(*me, _target);
        if (!target || !target->IsAlive() || !me->IsWithinDist2d(target, 100.0f))
        {
            std::vector<Player*> const targets = PickVictims(me, 100.0f, 1);
            if (targets.empty())
                return;

            target = targets.front();
            _target = target->GetGUID();
            me->SetInCombatWith(target);
            target->SetInCombatWith(me);
            me->GetThreatMgr().AddThreat(target, 1000.0f);
            me->GetMotionMaster()->MoveFollow(target, 0.5f, 0.0f);
        }

        if (me->IsWithinDist2d(target, 4.0f))
        {
            me->CastSpell(me, SPELL_DESTRUCTIVE_NIGHTMARES_HIT, true);
            _target.Clear();
            _pause = 2000;
        }
    }

    void DamageDealt(Unit* victim, uint32& damage, DamageEffectType type, SpellSchoolMask /*mask*/) override
    {
        if (type == SPELL_DIRECT_DAMAGE)
            damage = uint32(SpareBot(victim, int32(damage), 5));
    }

private:
    InstanceScript* const _instance;
    ObjectGuid _target;
    uint32 _pause = 1000;
};

// The cleansed ones: a minute at the side of the raid, each with one gift.
struct npc_cenarius_ally_dc : public ScriptedAI
{
    npc_cenarius_ally_dc(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript())
    {
        me->SetReactState(REACT_PASSIVE);
        _events.ScheduleEvent(EVENT_ATTACK, 2s);
        _events.ScheduleEvent(EVENT_ABILITY, 5s);
    }

    void AttackStart(Unit* /*who*/) override { }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        switch (_events.ExecuteEvent())
        {
            case EVENT_ATTACK:
                Attack();
                _events.ScheduleEvent(EVENT_ATTACK, 4s);
                break;
            case EVENT_ABILITY:
                Help();
                break;
            default:
                break;
        }
    }

private:
    void Attack()
    {
        Creature* cenarius = FindCreature(_instance, DATA_CENARIUS);
        if (!cenarius || !cenarius->IsAlive() || !me->IsWithinDist2d(cenarius, 50.0f))
            return;

        me->SetFacingToObject(cenarius);
        DoCast(cenarius, me->GetEntry() == NPC_CLEANSED_ANCIENT ? SPELL_NATURES_FURY
            : me->GetEntry() == NPC_EMERALD_DRAKE ? SPELL_POISON_BLAST : SPELL_JAVELIN_TOSS);
    }

    void Help()
    {
        switch (me->GetEntry())
        {
            case NPC_CLEANSED_ANCIENT:
                // Mana for everybody near it.
                DoCastSelf(SPELL_REPLENISHING_ROOTS);
                for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), 40.0f))
                    if (player->getPowerType() == POWER_MANA)
                        player->CastSpell(player, SPELL_REPLENISHED, true);
                _events.ScheduleEvent(EVENT_ABILITY, 30s);
                break;
            case NPC_EMERALD_DRAKE:
            {
                // The tank survives a blow that would kill.
                Creature* cenarius = FindCreature(_instance, DATA_CENARIUS);
                Unit* tank = cenarius ? cenarius->GetVictim() : nullptr;
                if (tank && tank->IsPlayer())
                    me->CastSpell(tank, SPELL_ANCIENT_DREAM, true);
                _events.ScheduleEvent(EVENT_ABILITY, 32s);
                break;
            }
            default:
                // Eight seconds without Shadow damage, then the same for those beside.
                for (Player* player : PickVictims(me, 100.0f, 1))
                {
                    me->CastSpell(player, SPELL_UNBOUND_TOUCH, true);
                    Pulse(player, 8s, [](Unit* unit)
                    {
                        for (Player* friendly : GetFighters(unit->GetMap(), unit->GetPosition(), 6.0f))
                            if (friendly != unit)
                                friendly->AddAura(SPELL_UNBOUND_ESSENCE, friendly);
                        return false;
                    });
                }
                _events.ScheduleEvent(EVENT_ABILITY, 20s);
                break;
        }
    }

    InstanceScript* const _instance;
    EventMap _events;
};

// Holds Malfurion and drains him until it is destroyed.
struct npc_cenarius_roots_dc : public ScriptedAI
{
    npc_cenarius_roots_dc(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript())
    {
        MakeSteadfast(me);
        me->SetReactState(REACT_PASSIVE);
        me->SetControlled(true, UNIT_STATE_ROOT);
    }

    void AttackStart(Unit* /*who*/) override { }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void JustDied(Unit* /*killer*/) override
    {
        if (Creature* malfurion = me->FindNearestCreature(NPC_MALFURION, 20.0f))
            malfurion->RemoveAurasDueToSpell(SPELL_ENTANGLED);
    }

    void UpdateAI(uint32 diff) override
    {
        _timer += diff;
        if (_timer < 1000 || !me->IsAlive())
            return;

        _timer = 0;
        Creature* malfurion = me->FindNearestCreature(NPC_MALFURION, 20.0f);
        if (_instance->GetBossState(DATA_CENARIUS) != IN_PROGRESS || !malfurion)
        {
            me->DespawnOrUnsummon();
            return;
        }

        if (!_isHolding)
        {
            _isHolding = true;
            ShowLook(me, SPELL_ENTANGLING_NIGHTMARES);
            malfurion->InterruptNonMeleeSpells(false);
            me->SetInCombatWithZone();
        }

        if (!malfurion->HasAura(SPELL_ENTANGLED))
            me->AddAura(SPELL_ENTANGLED, malfurion);

        uint32 const loss = malfurion->CountPctFromMaxHealth(IsMostlyBots(me->GetMap()) ? 1 : 3);
        if (malfurion->GetHealth() > loss)
            malfurion->SetHealth(malfurion->GetHealth() - loss);
        else
        {
            me->DespawnOrUnsummon(1s);
            Unit::Kill(me, malfurion);
        }
    }

private:
    InstanceScript* const _instance;
    uint32 _timer = 0;
    bool _isHolding = false;
};

// 211939 - Ancient Dream: the next blow that would kill heals half of the health instead.
class spell_cenarius_ancient_dream_dc : public AuraScript
{
    PrepareAuraScript(spell_cenarius_ancient_dream_dc);

    void CalculateAmount(AuraEffect const* /*aurEff*/, int32& amount, bool& /*canBeRecalculated*/)
    {
        amount = -1;
    }

    void Absorb(AuraEffect* aurEff, DamageInfo& damageInfo, uint32& absorbAmount)
    {
        Unit* target = GetTarget();
        if (damageInfo.GetDamage() < target->GetHealth())
        {
            absorbAmount = 0;
            return;
        }

        absorbAmount = damageInfo.GetDamage();
        target->SetHealth(std::max(target->GetHealth(), target->CountPctFromMaxHealth(50)));
        aurEff->GetBase()->Remove();
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_cenarius_ancient_dream_dc::CalculateAmount, EFFECT_0,
            SPELL_AURA_SCHOOL_ABSORB);
        OnEffectAbsorb += AuraEffectAbsorbFn(spell_cenarius_ancient_dream_dc::Absorb, EFFECT_0);
    }
};

void AddSC_dc_boss_cenarius()
{
    RegisterNightmareCreatureAI(boss_cenarius_dc);
    RegisterNightmareCreatureAI(npc_en_malfurion_dc);
    RegisterNightmareCreatureAI(npc_cenarius_force_dc);
    RegisterNightmareCreatureAI(npc_cenarius_wisp_dc);
    RegisterNightmareCreatureAI(npc_cenarius_ally_dc);
    RegisterNightmareCreatureAI(npc_cenarius_roots_dc);
    RegisterSpellScript(spell_cenarius_ancient_dream_dc);
}
