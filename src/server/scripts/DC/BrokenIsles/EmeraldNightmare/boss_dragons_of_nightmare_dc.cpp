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
 * The Emerald Nightmare - Dragons of Nightmare
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/TheEmeraldNightmare/boss_dragons_of_nightmare.cpp),
 * GPL-2.0-or-later. The timers of Blast, Fog, Essences and energy as in ArgusCore's version (from BigWigs).
 *
 *   boss_ysondre_dc                    creature 102679
 *   npc_en_dragon_dc                   creature 102681, 102682, 102683
 *   npc_en_shade_of_taerar_dc          creature 103145
 *   npc_en_spirit_shade_dc             creature 103100
 *   npc_en_dread_horror_dc             creature 103044
 *   npc_en_essence_of_corruption_dc    creature 103691
 *
 * Ysondre fights from the beginning to the end. Two of Taerar, Lethon and Emeriss stand by her, another pair every
 * week: one on the ground, one in the air; at 70 and at 40 percent they change places. The dragons on the ground have
 * their health in common and each marks everybody within 45 yards; ten marks of one dragon put a player to sleep. At
 * full energy each uses its own ability. In the heroic raid the one in the air does something as well.
 *
 * DC deltas vs LegionCore:
 *   * Ysondre's script carries the abilities of all dragons: what they leave behind goes with her fight.
 *   * Nobody stays for ever in a raid of bots: a bot gets no more than six marks of one dragon.
 *   * Nightmare Blooms on which nobody stands send a Dread Horror every three seconds; in a raid of mostly bots every
 *     nine, and never more than a dozen at once.
 *   * Tail Lash, Unrelenting, Collapsing Nightmare and the fourth dragon (Mythic) are not ported.
 */

#include "emerald_nightmare_dc.h"

using namespace EmeraldNightmare;
using namespace DCNightmare;

namespace
{
enum DragonSpells
{
    SPELL_CORRUPTED_BREATH          = 203028,
    SPELL_SLUMBERING_NIGHTMARE      = 203110,

    // The marks on the players
    SPELL_MARK_OF_YSONDRE           = 203102,
    SPELL_MARK_OF_TAERAR            = 203121,
    SPELL_MARK_OF_LETHON            = 203124,
    SPELL_MARK_OF_EMERISS           = 203125,

    // Ysondre
    SPELL_NIGHTMARE_BLAST           = 203151,       // the missile
    SPELL_NIGHTMARE_BLAST_HIT       = 203153,
    SPELL_NIGHTMARE_BLOOM           = 203687,       // look
    SPELL_NIGHTMARE_BLOOM_HIT       = 203690,
    SPELL_CALL_DEFILED_SPIRIT       = 207573,
    SPELL_DEFILED_SPIRIT            = 203768,       // look
    SPELL_DEFILED_VINES             = 203770,
    SPELL_DEFILED_ERUPTION          = 203771,

    // Taerar
    SPELL_SHADES_OF_TAERAR          = 204100,
    SPELL_NIGHTMARE_VISAGE          = 204084,
    SPELL_SHADE_BREATH              = 204767,
    SPELL_SEEPING_FOG               = 205337,       // look
    SPELL_SEEPING_FOG_SLEEP         = 205341,
    SPELL_BELLOWING_ROAR            = 204078,

    // Lethon
    SPELL_SIPHON_SPIRIT             = 203888,
    SPELL_SIPHON_SPIRIT_CLONE       = 203840,
    SPELL_SPIRIT_AURA               = 203950,
    SPELL_DARK_OFFERING             = 203897,
    SPELL_GLOOM                     = 205870,
    SPELL_SHADOW_BURST_MARK         = 204040,
    SPELL_SHADOW_BURST              = 204044,

    // Emeriss
    SPELL_VOLATILE_INFECTION        = 203787,       // a mark
    SPELL_VOLATILE_INFECTION_HIT    = 203788,
    SPELL_CORRUPTION                = 205300,
    SPELL_CORRUPTED_BURST_SMALL     = 203817,
    SPELL_CORRUPTED_BURST_MEDIUM    = 203827,
    SPELL_CORRUPTED_BURST_BIG       = 203828,

    // Dread Horror
    SPELL_WASTING_DREAD             = 204731
};

enum DragonTexts
{
    SAY_AGGRO                       = 0,
    SAY_SPECIAL                     = 1,
    EMOTE_SIPHON                    = 2,            // Lethon
    SAY_DEATH                       = 3             // Ysondre
};

enum DragonEvents
{
    EVENT_SECOND                    = 1,
    EVENT_MARK,
    EVENT_BREATH,
    EVENT_BLAST,
    EVENT_BLOOMS,
    EVENT_SPECIAL,
    EVENT_SMALL,                                    // Fog, Gloom, Essences: on the ground, beside the special
    EVENT_FROM_ABOVE,
    EVENT_CORRUPTION
};

enum DragonActions
{
    ACTION_TAKE_OFF                 = ACTION_1,
    ACTION_LAND                     = ACTION_2,
    ACTION_DIE                      = ACTION_3      // to Ysondre: the killing blow hit another dragon
};

enum DragonData : uint32
{
    DATA_IS_GROUNDED                = 1,
    DATA_IS_ABOVE                   = 2
};

enum DragonPoints : uint32
{
    POINT_AIR                       = 1,
    POINT_GROUND                    = 2
};

uint32 const NPC_DEFILED_SPIRIT     = 103080;

Position const DragonCenter         = { 576.33f, -12813.32f, 6.17f, 0.0f };
float const DragonRadius            = 110.0f;
float const DragonLeash             = 100.0f;

Position const FirstPlace           = { 617.51f, -12807.0f, 4.84f, 3.39f };
Position const LandingPlace         = { 623.48f, -12845.71f, 4.13f, 2.47f };
Position const AirPlace             = { 674.78f, -12875.5f, 42.21f, 2.91f };

// The pairs of the three weeks: who begins on the ground, who in the air.
uint32 const Pairs[3][2] =
{
    { NPC_TAERAR,  NPC_LETHON  },
    { NPC_LETHON,  NPC_EMERISS },
    { NPC_EMERISS, NPC_TAERAR  }
};

float const MarkRadius              = 45.0f;
uint8 const MarksToSleep            = 10;
uint8 const MarksOfBots             = 6;
float const BreathRange             = 45.0f;
float const BreathWidth             = 0.7f;
float const FlightSpeed             = 25.0f;
float const YsondreFillTime         = 30.0f;
float const FillTime                = 45.0f;
int32 const OfferingPct             = 2;

uint32 MarkOf(uint32 entry)
{
    switch (entry)
    {
        case NPC_TAERAR:
            return SPELL_MARK_OF_TAERAR;
        case NPC_LETHON:
            return SPELL_MARK_OF_LETHON;
        case NPC_EMERISS:
            return SPELL_MARK_OF_EMERISS;
        default:
            return SPELL_MARK_OF_YSONDRE;
    }
}

void MarkPlayers(Creature* dragon)
{
    uint32 const mark = MarkOf(dragon->GetEntry());
    for (Player* player : GetFighters(dragon->GetMap(), dragon->GetPosition(), MarkRadius))
    {
        if (HasAuraFor(player, SPELL_SLUMBERING_NIGHTMARE))
            continue;

        if (IsBot(player) && StacksOf(player, mark) >= MarksOfBots)
        {
            GetAuraFor(player, mark)->RefreshDuration();
            continue;
        }

        AddStack(dragon, player, mark);
        if (StacksOf(player, mark) < MarksToSleep)
            continue;

        for (uint32 spellId : { SPELL_MARK_OF_YSONDRE, SPELL_MARK_OF_TAERAR, SPELL_MARK_OF_LETHON,
            SPELL_MARK_OF_EMERISS })
            RemoveAuraFor(player, spellId);
        player->CastSpell(player, SPELL_SLUMBERING_NIGHTMARE, true);
    }
}

// Two seconds of drawing breath, then everybody in front of the dragon is hit.
class DragonBreath
{
public:
    bool Start(Creature* dragon, uint32 spellId)
    {
        Unit* victim = dragon->GetVictim();
        if (!victim)
            return false;

        _angle = dragon->GetAngle(victim);
        _spellId = spellId;
        if (!_aimed.Start(dragon, _angle, spellId))
            return false;

        _hitTime = 2 * IN_MILLISECONDS;
        return true;
    }

    // True while the dragon breathes.
    bool Update(Creature* dragon, uint32 diff)
    {
        if (_hitTime > diff)
            _hitTime -= diff;
        else if (_hitTime)
        {
            _hitTime = 0;
            for (Player* player : GetFighters(dragon->GetMap(), dragon->GetPosition(), BreathRange))
                if (IsInCone(dragon->GetPosition(), _angle, BreathWidth, BreathRange, player->GetPosition()))
                    StrikeSparing(dragon, player, _spellId, player == dragon->GetVictim() ? 45 : 20);
        }

        return _aimed.IsRunning(dragon) || _hitTime;
    }

private:
    AimedCast _aimed;
    float _angle = 0.0f;
    uint32 _spellId = 0;
    uint32 _hitTime = 0;
};
}

struct boss_ysondre_dc : public NightmareBossAI
{
    boss_ysondre_dc(Creature* creature) : NightmareBossAI(creature, DATA_DRAGONS, DragonCenter, DragonRadius)
    {
        MakeSteadfast(me);
    }

    void Reset() override
    {
        NightmareBossAI::Reset();
        _energy = 0.0f;
        _stage = 0;
        _isDying = false;
        _breath = DragonBreath();
        _bloomTicks = 0;
        _blooms.clear();
        SetEnergy(me, 0);

        scheduler.Schedule(1s, [this](TaskContext /*context*/)
        {
            if (!me->IsAlive() || IsFighting() || !_helpers[0].IsEmpty())
                return;

            uint32 const pair = instance->GetData(DATA_DRAGONS_OF_THE_WEEK) % std::size(Pairs);
            for (uint8 i = 0; i < 2; ++i)
                if (Creature* dragon = me->SummonCreature(Pairs[pair][i], i ? AirPlace : FirstPlace,
                    TEMPSUMMON_MANUAL_DESPAWN))
                {
                    _helpers[i] = dragon->GetGUID();
                    if (i)
                        dragon->AI()->DoAction(ACTION_RESET);
                }
        });
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        _helpers.fill(ObjectGuid::Empty);
        NightmareBossAI::EnterEvadeMode(why);
    }

    void JustEngagedWith(Unit* who) override
    {
        NightmareBossAI::JustEngagedWith(who);
        if (!IsFighting())
            return;

        Talk(SAY_AGGRO);
        instance->SetData(DATA_DRAGONS_OF_THE_WEEK, instance->GetData(DATA_DRAGONS_OF_THE_WEEK) % std::size(Pairs));
        events.ScheduleEvent(EVENT_BREATH, 17s);
        events.ScheduleEvent(EVENT_BLAST, 40s);
        always.ScheduleEvent(EVENT_SECOND, 1s);
        always.ScheduleEvent(EVENT_BLOOMS, 3s);
        always.ScheduleEvent(EVENT_MARK, MarkInterval());
        if (Creature* helper = GetHelper(0))
            helper->AI()->DoAction(ACTION_START);
    }

    void JustDied(Unit* killer) override
    {
        Talk(SAY_DEATH);
        // Who stands beside her dies with her, who is in the air flies away.
        for (ObjectGuid const& guid : _helpers)
            if (Creature* helper = me->GetMap()->GetCreature(guid))
                if (helper->IsAlive() && helper->AI()->GetData(DATA_IS_GROUNDED))
                {
                    summons.Despawn(helper);
                    instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, helper);
                    helper->KillSelf();
                    helper->DespawnOrUnsummon(3min);
                }

        NightmareBossAI::JustDied(killer);
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_DIE)
            _isDying = true;
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*mask*/) override
    {
        for (ObjectGuid const& guid : _helpers)
            if (Creature* helper = me->GetMap()->GetCreature(guid))
                if (helper->IsAlive() && helper->AI()->GetData(DATA_IS_GROUNDED))
                    ShareDamage(helper, damage);
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        Creature* emeriss = GetDragon(NPC_EMERISS);
        if (!IsFighting() || !IsHeroic() || !emeriss || !emeriss->AI()->GetData(DATA_IS_ABOVE))
            return;

        // Corruption of the Dream: a mushroom grows out of everything that dies.
        switch (summon->GetEntry())
        {
            case NPC_DREAD_HORROR:
                GrowMushroom(summon->GetPosition(), NPC_MUSHROOM_SMALL, SPELL_CORRUPTED_BURST_SMALL, 4.0f);
                break;
            case NPC_ESSENCE_OF_CORRUPTION:
            case NPC_SPIRIT_SHADE:
                GrowMushroom(summon->GetPosition(), NPC_MUSHROOM_MEDIUM, SPELL_CORRUPTED_BURST_MEDIUM, 7.0f);
                break;
            case NPC_SHADE_OF_TAERAR:
                GrowMushroom(summon->GetPosition(), NPC_MUSHROOM_BIG, SPELL_CORRUPTED_BURST_BIG, 10.0f);
                break;
            default:
                break;
        }
    }

    void UpdateAI(uint32 diff) override
    {
        if (!RunFight(diff))
            return;

        if (_isDying)
        {
            KillForPlayers(me, &_center, _radius);
            return;
        }

        if (me->GetExactDist2d(&_center) > DragonLeash)
        {
            EnterEvadeMode(EVADE_REASON_BOUNDARY);
            return;
        }

        CheckBerserk(10 * MINUTE * IN_MILLISECONDS);
        if (_breath.Update(me, diff))
            return;

        RunEvents();
        if (!me->HasUnitState(UNIT_STATE_CASTING))
            DoMeleeAttackIfReady();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_SECOND:
                EverySecond();
                always.ScheduleEvent(EVENT_SECOND, 1s);
                break;
            case EVENT_MARK:
                MarkPlayers(me);
                always.ScheduleEvent(EVENT_MARK, MarkInterval());
                break;
            case EVENT_BLOOMS:
                TendBlooms();
                always.ScheduleEvent(EVENT_BLOOMS, 3s);
                break;
            case EVENT_BREATH:
                _breath.Start(me, SPELL_CORRUPTED_BREATH);
                events.ScheduleEvent(EVENT_BREATH, 30s);
                break;
            case EVENT_BLAST:
                CastBlast();
                events.ScheduleEvent(EVENT_BLAST, 16s);
                break;
            case EVENT_SPECIAL:
                CallDefiledSpirits();
                break;
            default:
                break;
        }
    }

    Milliseconds MarkInterval() const
    {
        return IsHeroic() ? 8s : 10s;
    }

    // ---- what the other dragons do; their scripts call it

    void SplitTaerar(Creature* taerar)
    {
        taerar->CastSpell(taerar, SPELL_SHADES_OF_TAERAR, false);
        CallAfter(taerar, 3s, [this](Creature* dragon)
        {
            for (float side : { 1.6f, -1.6f })
                SummonFighter(NPC_SHADE_OF_TAERAR,
                    PointFrom(dragon->GetPosition(), 7.0f, dragon->GetOrientation() + side));
        });
    }

    void SpreadFog(Creature* taerar)
    {
        for (Player* player : PickVictims(taerar, MarkRadius, 2))
            if (Creature* fog = AddZone(player->GetPosition(), 5.0f, 45s, SPELL_SEEPING_FOG, SPELL_SEEPING_FOG_SLEEP))
            {
                fog->SetSpeed(MOVE_WALK, 0.6f, true);
                fog->GetMotionMaster()->MoveRandom(12.0f);
            }
    }

    void SiphonSpirits(Creature* lethon)
    {
        lethon->AI()->Talk(EMOTE_SIPHON);
        lethon->CastSpell(lethon, SPELL_SIPHON_SPIRIT, false);
        CallAfter(lethon, 4s, [this](Creature* dragon)
        {
            std::vector<Player*> players = Fighters();
            std::sort(players.begin(), players.end(), [dragon](Player const* left, Player const* right)
            {
                return dragon->GetExactDist2d(left) > dragon->GetExactDist2d(right);
            });
            std::size_t const count = std::min<std::size_t>(players.size(), RaidSize(me->GetMap()) / 5 + 1);
            for (std::size_t i = 0; i < count; ++i)
                if (Creature* shade = me->SummonCreature(NPC_SPIRIT_SHADE,
                    PointFrom(players[i]->GetPosition(), 2.0f, RandomAngle()), TEMPSUMMON_CORPSE_TIMED_DESPAWN, 3000))
                    players[i]->CastSpell(shade, SPELL_SIPHON_SPIRIT_CLONE, true);
        });
    }

    // A siphoned spirit has reached Lethon.
    void OfferSpirit(Creature* lethon)
    {
        lethon->CastSpell(lethon, SPELL_DARK_OFFERING, true);
        me->CastSpell(me, SPELL_DARK_OFFERING, true);
        uint32 const health = std::min(me->GetMaxHealth(), me->GetHealth() + me->CountPctFromMaxHealth(OfferingPct));
        me->SetHealth(health);
        lethon->SetHealth(health);
    }

    void DropGloom(Creature* lethon)
    {
        for (Player* player : PickVictims(lethon, MarkRadius, 1))
        {
            ObjectGuid const guid = lethon->GetGUID();
            After(player->GetPosition(), 2s, VISUAL_DARK_ZONE, [this, guid](Position const& place)
            {
                if (Creature* dragon = me->GetMap()->GetCreature(guid))
                    StrikeAround(dragon, place, 2.5f, SPELL_GLOOM, 4);
            });
        }
    }

    void InfectPlayers(Creature* emeriss)
    {
        for (Player* player : PickVictims(emeriss, MarkRadius, 2, SPELL_VOLATILE_INFECTION))
            MarkWith(player, SPELL_VOLATILE_INFECTION, 90s, 3s, [this](Player* target)
            {
                StrikeAround(me, target->GetPosition(), 10.0f, SPELL_VOLATILE_INFECTION_HIT, 3);
            }, nullptr);
    }

    void SummonEssences(Creature* emeriss)
    {
        float const angle = RandomAngle();
        for (uint8 i = 0; i < 2; ++i)
            SummonFighter(NPC_ESSENCE_OF_CORRUPTION, PointFrom(emeriss->GetPosition(), 14.0f, angle + i * float(M_PI)));
    }

    void BurstFromAbove()
    {
        for (Player* player : PickVictims(me, DragonRadius, 2, SPELL_SHADOW_BURST_MARK))
            MarkThen(player, SPELL_SHADOW_BURST_MARK, 10s, [this](Player* target)
            {
                std::vector<Player*> players = Fighters();
                std::sort(players.begin(), players.end(), [target](Player const* left, Player const* right)
                {
                    return target->GetExactDist2d(left) < target->GetExactDist2d(right);
                });
                if (players.size() > 3)
                    players.resize(3);
                for (Player* victim : players)
                    AddStack(me, victim, SPELL_SHADOW_BURST);
            });
    }

protected:
    void CleanUp() override
    {
        for (uint32 spellId : { SPELL_MARK_OF_YSONDRE, SPELL_MARK_OF_TAERAR, SPELL_MARK_OF_LETHON,
            SPELL_MARK_OF_EMERISS, SPELL_SLUMBERING_NIGHTMARE, SPELL_DEFILED_VINES, SPELL_SEEPING_FOG_SLEEP,
            SPELL_BELLOWING_ROAR, SPELL_SHADOW_BURST_MARK, SPELL_SHADOW_BURST,
            SPELL_VOLATILE_INFECTION, SPELL_WASTING_DREAD })
            RemoveAuraFromPlayers(me, spellId);
    }

    void HurtInZone(Player* player, uint32 spellId, int32 botHealthPct) override
    {
        if (spellId != SPELL_SEEPING_FOG_SLEEP)
        {
            NightmareBossAI::HurtInZone(player, spellId, botHealthPct);
            return;
        }

        if (HasAuraFor(player, spellId))
            return;

        me->CastSpell(player, spellId, true);
        // A bot would walk into the next cloud as soon as it wakes up.
        if (IsBot(player))
            if (Aura* sleep = GetAuraFor(player, spellId))
                sleep->SetDuration(2 * IN_MILLISECONDS);
    }

private:
    Creature* GetHelper(uint8 index) const
    {
        Creature* helper = me->GetMap()->GetCreature(_helpers[index]);
        return helper && helper->IsAlive() && helper->IsAIEnabled ? helper : nullptr;
    }

    Creature* GetDragon(uint32 entry) const
    {
        for (uint8 i = 0; i < 2; ++i)
            if (_helpers[i].GetEntry() == entry)
                return GetHelper(i);

        return nullptr;
    }

    // When the cast of another dragon is over.
    void CallAfter(Creature* dragon, Milliseconds time, std::function<void(Creature*)>&& then)
    {
        ObjectGuid const guid = dragon->GetGUID();
        scheduler.Schedule(time, [this, guid, then = std::move(then)](TaskContext /*context*/)
        {
            Creature* caster = me->GetMap()->GetCreature(guid);
            if (IsFighting() && caster && caster->IsAlive() && caster->AI()->GetData(DATA_IS_GROUNDED))
                then(caster);
        });
    }

    void EverySecond()
    {
        if (_energy < 100.0f)
        {
            _energy = std::min(100.0f, _energy + 100.0f / YsondreFillTime);
            if (_energy >= 100.0f)
                events.ScheduleEvent(EVENT_SPECIAL, 1ms);
        }
        SetEnergy(me, int32(_energy));

        if (_stage < 2 && me->HealthBelowPct(_stage ? 40 : 70))
        {
            // First the second one comes for the first, then the other way round.
            uint8 const leaving = _stage;
            ++_stage;
            if (Creature* dragon = GetHelper(leaving))
                dragon->AI()->DoAction(ACTION_TAKE_OFF);
            if (Creature* dragon = GetHelper(1 - leaving))
                dragon->AI()->DoAction(ACTION_LAND);
        }
    }

    void CastBlast()
    {
        for (Player* player : PickVictims(me, 55.0f, 1))
        {
            me->CastSpell(player, SPELL_NIGHTMARE_BLAST, true);
            After(player->GetPosition(), 1500ms, 0, [this](Position const& place)
            {
                for (Player* victim : GetFighters(me->GetMap(), place, 5.0f))
                {
                    StrikeSparing(me, victim, SPELL_NIGHTMARE_BLAST_HIT, 12);
                    if (victim->IsAlive())
                        PushFrom(place, victim, 7.0f, 7.0f);
                }

                if (Creature* bloom = SummonProp(NPC_NIGHTMARE_BLOOM, place, RaidSize(me->GetMap()) < 20 ? 20s : 40s))
                {
                    ShowLook(bloom, SPELL_NIGHTMARE_BLOOM);
                    _blooms.push_back(bloom->GetGUID());
                }
            });
        }
    }

    void TendBlooms()
    {
        ++_bloomTicks;
        std::erase_if(_blooms, [this](ObjectGuid const& guid) { return !me->GetMap()->GetCreature(guid); });
        bool const isForBots = IsMostlyBots(me->GetMap());
        GuidVector const blooms = _blooms;
        for (ObjectGuid const& guid : blooms)
        {
            Creature* bloom = me->GetMap()->GetCreature(guid);
            if (!bloom)
                continue;

            std::vector<Player*> const players = GetFighters(me->GetMap(), bloom->GetPosition(), 5.0f);
            for (Player* player : players)
                StrikeSparing(me, player, SPELL_NIGHTMARE_BLOOM_HIT, 3);
            if (players.empty() && (!isForBots || _bloomTicks % 3 == 0) && CountAlive(NPC_DREAD_HORROR) < 12)
                SummonFighter(NPC_DREAD_HORROR, PointFrom(bloom->GetPosition(), 3.0f, RandomAngle()), 2000);
        }
    }

    void CallDefiledSpirits()
    {
        Talk(SAY_SPECIAL);
        DoCastSelf(SPELL_CALL_DEFILED_SPIRIT);
        _energy = 0.0f;
        scheduler.Schedule(3s, [this](TaskContext /*context*/)
        {
            if (!IsFighting())
                return;

            for (Player* player : PickVictims(me, IsHeroic() ? 100.0f : MarkRadius, 2))
                CallSpirit(PointFrom(player->GetPosition(), 2.0f, RandomAngle()));
        });
    }

    // Its vines hold who is near, six seconds later it bursts.
    void CallSpirit(Position const& place)
    {
        Creature* spirit = SummonProp(NPC_DEFILED_SPIRIT, place, 8s);
        if (!spirit)
            return;

        ShowLook(spirit, SPELL_DEFILED_SPIRIT);
        for (Player* player : GetFighters(me->GetMap(), place, IsHeroic() ? 8.0f : 6.0f))
            me->CastSpell(player, SPELL_DEFILED_VINES, true);

        spirit->CastSpell(spirit, SPELL_DEFILED_ERUPTION, false);
        scheduler.Schedule(6s, [this, place](TaskContext /*context*/)
        {
            if (IsFighting())
                StrikeAround(me, place, 10.0f, SPELL_DEFILED_ERUPTION, 15);
        });
    }

    void GrowMushroom(Position const& place, uint32 entry, uint32 spellId, float radius)
    {
        Creature* mushroom = SummonProp(entry, place, 4500ms);
        if (!mushroom)
            return;

        mushroom->CastSpell(mushroom, spellId, false);
        scheduler.Schedule(3s, [this, place, spellId, radius](TaskContext /*context*/)
        {
            if (IsFighting())
                StrikeAround(me, place, radius, spellId, 12);
        });
    }

    DragonBreath _breath;
    std::array<ObjectGuid, 2> _helpers;
    GuidVector _blooms;
    float _energy = 0.0f;
    uint32 _bloomTicks = 0;
    uint8 _stage = 0;
    bool _isDying = false;
};

// Taerar, Lethon and Emeriss.
struct npc_en_dragon_dc : public NightmareAddAI
{
    npc_en_dragon_dc(Creature* creature) : NightmareAddAI(creature)
    {
        MakeSteadfast(me);
        SetEnergy(me, 0);
    }

    void Reset() override { }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_RESET:
                // The second one waits in the air until it is needed.
                _state = WAITING;
                SetFlying(true);
                SetReachable(false);
                me->SetVisible(false);
                break;
            case ACTION_START:
                me->SetInCombatWithZone();
                BeginOnGround();
                break;
            case ACTION_TAKE_OFF:
                _state = TAKING_OFF;
                _moveTime = 0;
                events.Reset();
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
                me->InterruptNonMeleeSpells(false);
                SetReachable(false);
                SetFlying(true);
                me->GetMotionMaster()->Clear();
                me->GetMotionMaster()->MoveTakeoff(POINT_AIR, AirPlace, FlightSpeed);
                break;
            case ACTION_LAND:
                _state = LANDING;
                _moveTime = 0;
                events.Reset();
                me->SetVisible(true);
                me->GetMotionMaster()->Clear();
                me->GetMotionMaster()->MoveLand(POINT_GROUND, LandingPlace, FlightSpeed);
                break;
            default:
                break;
        }
    }

    uint32 GetData(uint32 type) const override
    {
        if (type == DATA_IS_GROUNDED)
            return _state == ON_GROUND;

        return type == DATA_IS_ABOVE && _state == ABOVE;
    }

    void JustEngagedWith(Unit* who) override
    {
        if (Creature* ysondre = GetYsondre())
            if (!ysondre->IsInCombat())
                ysondre->AI()->AttackStart(who);
    }

    void MovementInform(uint32 type, uint32 pointId) override
    {
        if (type != EFFECT_MOTION_TYPE)
            return;

        if (pointId == POINT_AIR && _state == TAKING_OFF)
            _moveTime = 20 * IN_MILLISECONDS;
        else if (pointId == POINT_GROUND && _state == LANDING)
            _moveTime = 20 * IN_MILLISECONDS;
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*mask*/) override
    {
        Creature* ysondre = GetYsondre();
        if (!ysondre || _state != ON_GROUND)
            return;

        if (damage >= me->GetHealth())
        {
            damage = me->GetHealth() - 1;
            ysondre->AI()->DoAction(ACTION_DIE);
        }
        else
            ShareDamage(ysondre, damage);
    }

    void UpdateAI(uint32 diff) override
    {
        switch (_state)
        {
            case ON_GROUND:
                if (!_breath.Update(me, diff))
                    NightmareAddAI::UpdateAI(diff);
                return;
            case TAKING_OFF:
            case LANDING:
                _moveTime += diff;
                if (_moveTime >= 12 * IN_MILLISECONDS)
                    Arrive();
                return;
            case ABOVE:
                events.Update(diff);
                if (!me->HasUnitState(UNIT_STATE_CASTING) && events.ExecuteEvent() == EVENT_FROM_ABOVE)
                    AttackFromAbove();
                return;
            default:
                return;
        }
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_SECOND:
                if (_energy < 100.0f)
                {
                    _energy = std::min(100.0f, _energy + 100.0f / FillTime);
                    if (_energy >= 100.0f)
                        events.ScheduleEvent(EVENT_SPECIAL, 1ms);
                }
                SetEnergy(me, int32(_energy));
                events.ScheduleEvent(EVENT_SECOND, 1s);
                break;
            case EVENT_MARK:
                MarkPlayers(me);
                events.ScheduleEvent(EVENT_MARK, MarkInterval());
                break;
            case EVENT_BREATH:
                _breath.Start(me, SPELL_CORRUPTED_BREATH);
                events.ScheduleEvent(EVENT_BREATH, 30s);
                break;
            case EVENT_SPECIAL:
                UseSpecial();
                break;
            case EVENT_SMALL:
                UseSmall();
                break;
            default:
                break;
        }
    }

private:
    enum State : uint8
    {
        ON_GROUND,
        TAKING_OFF,
        ABOVE,
        LANDING,
        WAITING
    };

    Creature* GetYsondre() const
    {
        Creature* ysondre = FindCreature(instance, DATA_DRAGONS);
        return ysondre && ysondre->IsAlive() && ysondre->IsAIEnabled ? ysondre : nullptr;
    }

    boss_ysondre_dc* GetBoss() const
    {
        Creature* ysondre = GetYsondre();
        return ysondre ? CAST_AI(boss_ysondre_dc, ysondre->AI()) : nullptr;
    }

    bool IsRaidHeroic() const
    {
        return me->GetMap()->IsHeroic();
    }

    Milliseconds MarkInterval() const
    {
        return IsRaidHeroic() ? 8s : 10s;
    }

    void SetFlying(bool isFlying)
    {
        me->SetCanFly(isFlying);
        me->SetDisableGravity(isFlying);
    }

    void SetReachable(bool isReachable)
    {
        me->SetReactState(isReachable ? REACT_AGGRESSIVE : REACT_PASSIVE);
        if (isReachable)
        {
            me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
            return;
        }

        me->AttackStop();
        me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
    }

    void BeginOnGround()
    {
        _state = ON_GROUND;
        _energy = 0.0f;
        Talk(SAY_AGGRO);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        events.Reset();
        events.ScheduleEvent(EVENT_SECOND, 1s);
        events.ScheduleEvent(EVENT_MARK, MarkInterval());
        events.ScheduleEvent(EVENT_BREATH, 17s);
        events.ScheduleEvent(EVENT_SMALL, me->GetEntry() == NPC_LETHON ? 3s : me->GetEntry() == NPC_TAERAR ? 26s : 29s);
    }

    void Arrive()
    {
        events.Reset();
        if (_state == TAKING_OFF)
        {
            _state = ABOVE;
            me->NearTeleportTo(AirPlace.GetPositionX(), AirPlace.GetPositionY(), AirPlace.GetPositionZ(),
                AirPlace.GetOrientation());
            if (IsRaidHeroic())
                events.ScheduleEvent(EVENT_FROM_ABOVE, me->GetEntry() == NPC_TAERAR ? 45s : 15s);
            return;
        }

        SetFlying(false);
        me->NearTeleportTo(LandingPlace.GetPositionX(), LandingPlace.GetPositionY(), LandingPlace.GetPositionZ(),
            LandingPlace.GetOrientation());
        if (Creature* ysondre = GetYsondre())
            me->SetHealth(ysondre->GetHealth());
        SetReachable(true);
        me->SetInCombatWithZone();
        BeginOnGround();
    }

    void UseSpecial()
    {
        _energy = 0.0f;
        boss_ysondre_dc* boss = GetBoss();
        if (!boss)
            return;

        Talk(SAY_SPECIAL);
        switch (me->GetEntry())
        {
            case NPC_TAERAR:
                boss->SplitTaerar(me);
                break;
            case NPC_LETHON:
                boss->SiphonSpirits(me);
                break;
            default:
                boss->InfectPlayers(me);
                break;
        }
    }

    void UseSmall()
    {
        boss_ysondre_dc* boss = GetBoss();
        if (!boss)
            return;

        switch (me->GetEntry())
        {
            case NPC_TAERAR:
                boss->SpreadFog(me);
                events.ScheduleEvent(EVENT_SMALL, 16s);
                break;
            case NPC_LETHON:
                boss->DropGloom(me);
                events.ScheduleEvent(EVENT_SMALL, 1500ms);
                break;
            default:
                boss->SummonEssences(me);
                events.ScheduleEvent(EVENT_SMALL, 30s);
                break;
        }
    }

    void AttackFromAbove()
    {
        if (me->GetEntry() == NPC_TAERAR)
        {
            DoCastSelf(SPELL_BELLOWING_ROAR);
            events.ScheduleEvent(EVENT_FROM_ABOVE, 45s);
        }
        else if (me->GetEntry() == NPC_LETHON)
        {
            if (boss_ysondre_dc* boss = GetBoss())
                boss->BurstFromAbove();
            events.ScheduleEvent(EVENT_FROM_ABOVE, 15s);
        }
    }

    DragonBreath _breath;
    float _energy = 0.0f;
    uint32 _moveTime = 0;
    State _state = ON_GROUND;
};

struct npc_en_shade_of_taerar_dc : public NightmareAddAI
{
    npc_en_shade_of_taerar_dc(Creature* creature) : NightmareAddAI(creature) { }

    void Reset() override
    {
        NightmareAddAI::Reset();
        DoCastSelf(SPELL_NIGHTMARE_VISAGE, true);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_BREATH, 5s, 8s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!_breath.Update(me, diff))
            NightmareAddAI::UpdateAI(diff);
    }

    void ExecuteEvent(uint32 /*eventId*/) override
    {
        _breath.Start(me, SPELL_SHADE_BREATH);
        events.ScheduleEvent(EVENT_BREATH, 17s);
    }

private:
    DragonBreath _breath;
};

// A piece of a player's soul. It walks to Lethon and heals the dragons when it gets there.
struct npc_en_spirit_shade_dc : public ScriptedAI
{
    npc_en_spirit_shade_dc(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript())
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetSpeed(MOVE_RUN, 0.5f, true);
    }

    void Reset() override
    {
        DoCastSelf(SPELL_SPIRIT_AURA, true);
    }

    void AttackStart(Unit* /*who*/) override { }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        _timer += diff;
        if (_timer < 500 || !me->IsAlive())
            return;

        _timer = 0;
        Creature* ysondre = FindCreature(_instance, DATA_DRAGONS);
        Creature* lethon = me->FindNearestCreature(NPC_LETHON, 200.0f);
        if (!ysondre || !ysondre->IsAIEnabled || !lethon || !lethon->AI()->GetData(DATA_IS_GROUNDED))
        {
            me->DespawnOrUnsummon();
            return;
        }

        if (me->IsWithinDist2d(lethon, 6.0f))
        {
            if (boss_ysondre_dc* boss = CAST_AI(boss_ysondre_dc, ysondre->AI()))
                boss->OfferSpirit(lethon);
            me->DespawnOrUnsummon();
            return;
        }

        if (!me->HasUnitState(UNIT_STATE_STUNNED | UNIT_STATE_ROOT | UNIT_STATE_CONFUSED | UNIT_STATE_FLEEING))
            SendTo(me, lethon->GetPosition());
    }

private:
    InstanceScript* const _instance;
    uint32 _timer = 0;
};

struct npc_en_dread_horror_dc : public NightmareAddAI
{
    npc_en_dread_horror_dc(Creature* creature) : NightmareAddAI(creature) { }

    void Reset() override
    {
        NightmareAddAI::Reset();
        if (me->GetMap()->IsHeroic())
            events.ScheduleEvent(EVENT_SECOND, 1s);
    }

    // Wasting Dread: whoever stands beside it hits weakly.
    void ExecuteEvent(uint32 /*eventId*/) override
    {
        for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), 5.0f))
            HoldAura(me, player, SPELL_WASTING_DREAD, 1500ms);
        events.ScheduleEvent(EVENT_SECOND, 1s);
    }
};

struct npc_en_essence_of_corruption_dc : public NightmareAddAI
{
    npc_en_essence_of_corruption_dc(Creature* creature) : NightmareAddAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_CORRUPTION, 3s);
    }

    void ExecuteEvent(uint32 /*eventId*/) override
    {
        DoCastSelf(SPELL_CORRUPTION);
        events.ScheduleEvent(EVENT_CORRUPTION, 15s);
    }
};

void AddSC_dc_boss_dragons_of_nightmare()
{
    RegisterNightmareCreatureAI(boss_ysondre_dc);
    RegisterNightmareCreatureAI(npc_en_dragon_dc);
    RegisterNightmareCreatureAI(npc_en_shade_of_taerar_dc);
    RegisterNightmareCreatureAI(npc_en_spirit_shade_dc);
    RegisterNightmareCreatureAI(npc_en_dread_horror_dc);
    RegisterNightmareCreatureAI(npc_en_essence_of_corruption_dc);
}
