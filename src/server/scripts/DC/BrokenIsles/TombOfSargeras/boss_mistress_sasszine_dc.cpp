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
 * Tomb of Sargeras: Mistress Sassz'ine.
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/TombOfSargeras/boss_MistressSasszine.cpp), GPL-2.0-or-later
 * like TrinityCore, on which it is built.
 *
 *   boss_mistress_sasszine_dc          creature 115767
 *   npc_tos_abyss_stalker_dc           creature 115795
 *   npc_tos_electrifying_jellyfish_dc  creature 115896
 *   npc_tos_razorjaw_waverunner_dc     creature 115902
 *
 * The fight, three phases (to 70 %, to 40 %, to the end):
 *   always  Burden of Pain on the tank hurts him and hands his bruises on to everybody (the other tank takes over), and
 *           three stalkers come out of the abyss with it. Hydra Shot marks some players, whoever stands in its line
 *           shares it.
 *   1, 3    Consuming Hunger: murlocs cling to players until a jellyfish of Thundering Shock bursts next to them. A row
 *           of tornadoes goes across the room.
 *   2, 3    Ossunet leaves clouds of ink, Vellius sends a wave across half the room. Phase 2: Sarukel opens his maw and
 *           sucks the life out of everybody until three players with ink on them have come to him.
 *
 * DC deltas vs LegionCore:
 *   * No bufferfish and no Dread Shark that would eat them (Mythic), no achievements.
 *   * The murloc runs with its victim, players are no vehicles here.
 *   * The maw does not pull; whoever stands right before it is bitten hard instead of swallowed whole.
 *   * Without players who carry the ink the maw shuts by itself after a while, and a murloc lets go of a bot.
 */

#include "tomb_of_sargeras_dc.h"

using namespace TombOfSargeras;
using namespace DCLegionToS;

namespace
{
enum SasszineSpells
{
    SPELL_BURDEN_OF_PAIN            = 230201,
    SPELL_BURDEN_OF_PAIN_SHARE      = 230214,
    SPELL_HYDRA_SHOT_MARK           = 230139,
    SPELL_HYDRA_SHOT                = 230143,
    SPELL_HYDRA_ACID                = 232754,
    SPELL_HYDRA_ACID_STUN           = 234332,
    SPELL_SLICING_TORNADO_CAST      = 232722,
    LOOK_SLICING_TORNADO            = 234809,
    SPELL_SLICING_TORNADO           = 232732,
    SPELL_THUNDERING_SHOCK_CAST     = 230358,
    SPELL_CONSUMING_HUNGER_CAST     = 230384,
    SPELL_CONSUMING_HUNGER          = 230920,
    SPELL_BECKON_SARUKEL            = 232746,
    SPELL_SUMMON_OSSUNET            = 232756,
    SPELL_CALL_VELLIUS              = 232757,
    BERSERK                         = 47008,        // stock

    // What the beasts do
    LOOK_MAW                        = 232886,
    LOOK_MAW_INNER                  = 232884,
    SPELL_DEVOURING_MAW             = 234621,
    LOOK_INK                        = 232905,
    SPELL_BEFOULING_INK             = 232913,
    LOOK_CRASHING_WAVE              = 240759,
    SPELL_CRASHING_WAVE             = 232827,

    // Abyss Stalker
    SPELL_CONCEALING_MURK           = 230950,       // an area on the ground
    SPELL_DARK_DEPTHS               = 230273,
    SPELL_JAWS_FROM_THE_DEEP        = 230276,

    // Electrifying Jellyfish
    SPELL_THUNDERING_SHOCK          = 230362,

    // Razorjaw Waverunner
    SPELL_WATER_BLAST               = 241509
};

enum SasszineTexts
{
    TEXT_AGGRO                      = 0,
    TEXT_THUNDERING_SHOCK           = 1,
    TEXT_HYDRA_SHOT_WARNING         = 2,
    TEXT_TORNADO                    = 3,
    TEXT_TORNADO_WARNING            = 4,
    TEXT_PHASE_2                    = 5,
    TEXT_VELLIUS                    = 6,
    TEXT_SARUKEL                    = 7,
    TEXT_SARUKEL_WARNING            = 8,
    TEXT_PHASE_3                    = 9,
    TEXT_DEATH                      = 10
};

enum SasszineEvents
{
    EVENT_BURDEN_OF_PAIN            = 1,
    EVENT_HYDRA_SHOT,
    EVENT_SLICING_TORNADO,
    EVENT_THUNDERING_SHOCK,
    EVENT_CONSUMING_HUNGER,
    EVENT_BECKON_SARUKEL,
    EVENT_SUMMON_OSSUNET,
    EVENT_CALL_VELLIUS,
    MAX_SASSZINE_EVENT,

    EVENT_DARK_DEPTHS               = 1
};

Position const ArenaCenter          = { 5799.70f, -1248.48f, 2786.24f, 0.0f };
float const ArenaRadius             = 50.0f;
uint32 const EnrageTime             = 8 * MINUTE * IN_MILLISECONDS;

Position const SarukelPlaces[]      =
{
    { 5771.40f, -1218.03f, 2785.67f, 5.48f },
    { 5826.77f, -1275.80f, 2785.67f, 2.32f },
    { 5770.53f, -1275.34f, 2785.67f, 0.76f }
};

Position const OssunetPlaces[]      =
{
    { 5833.75f, -1260.85f, 2785.67f, 2.78f },
    { 5762.73f, -1233.02f, 2785.67f, 5.91f },
    { 5784.01f, -1282.96f, 2785.67f, 1.17f }
};

Position const VelliusPlaces[]      =
{
    { 5813.55f, -1211.53f, 2785.97f, 4.35f },
    { 5833.01f, -1227.46f, 2785.97f, 3.70f },
    { 5781.11f, -1212.40f, 2786.33f, 5.19f },
    { 5761.98f, -1231.07f, 2786.33f, 5.84f },
    { 5837.62f, -1261.57f, 2786.33f, 2.81f },
    { 5818.79f, -1283.59f, 2786.33f, 2.06f },
    { 5763.95f, -1267.11f, 2786.33f, 0.47f },
    { 5784.16f, -1286.02f, 2786.33f, 1.17f }
};

float const MawRadius               = 23.0f;        // where the ink spoils his appetite
float const MawBiteRadius           = 10.0f;
uint8 const MawInk                  = 3;
float const WaveHalfWidth           = 20.0f;

// When an ability comes for the first time in a phase and after how long again, in seconds. The last number repeats.
struct Rhythm
{
    uint8 Phase;
    uint8 Event;
    std::vector<uint32> Normal;
    std::vector<uint32> Heroic;
};

std::vector<Rhythm> const Rhythms   =
{
    { 1, EVENT_THUNDERING_SHOCK,    { 10, 44, 32 },             { 10, 36, 38, 32 } },
    { 1, EVENT_CONSUMING_HUNGER,    { 64, 34 },                 { 20, 34, 38 } },
    { 1, EVENT_HYDRA_SHOT,          { 26, 40 },                 { 26, 40 } },
    { 1, EVENT_BURDEN_OF_PAIN,      { 19, 28 },                 { 15, 28 } },
    { 1, EVENT_SLICING_TORNADO,     { 36, 54, 45 },             { 30, 45 } },

    { 2, EVENT_BURDEN_OF_PAIN,      { 28, 40 },                 { 26, 30 } },
    { 2, EVENT_BECKON_SARUKEL,      { 42 },                     { 40, 42 } },
    { 2, EVENT_SUMMON_OSSUNET,      { 10, 50, 38, 42 },         { 10, 42 } },
    { 2, EVENT_CALL_VELLIUS,        { 36, 42, 44 },             { 30, 42, 44 } },
    { 2, EVENT_HYDRA_SHOT,          { 18, 40 },                 { 16, 40 } },

    { 3, EVENT_BURDEN_OF_PAIN,      { 28, 40 },                 { 26, 30 } },
    { 3, EVENT_SUMMON_OSSUNET,      { 10, 34, 34, 32, 32, 34 }, { 10, 38, 32, 34, 32, 34 } },
    { 3, EVENT_CONSUMING_HUNGER,    { 52, 32 },                 { 40, 32, 48, 42 } },
    { 3, EVENT_SLICING_TORNADO,     { 52, 82, 44, 46 },         { 58, 46, 48, 44 } },
    { 3, EVENT_CALL_VELLIUS,        { 36, 56, 76, 44, 32 },     { 32, 56, 38, 44, 32 } },
    { 3, EVENT_HYDRA_SHOT,          { 18, 40 },                 { 16, 40 } },
    // Without the jellyfish nobody would get rid of the murlocs.
    { 3, EVENT_THUNDERING_SHOCK,    { 60, 40 },                 { 48, 40 } }
};
}

// 115767 - Mistress Sassz'ine
struct boss_mistress_sasszine_dc : public ToSBossAI
{
    boss_mistress_sasszine_dc(Creature* creature) :
        ToSBossAI(creature, DATA_MISTRESS_SASSZINE, ArenaCenter, ArenaRadius) { }

    void Reset() override
    {
        BossAI::Reset();
        _phase = 0;
        _bruises = 0;
        _secondTimer = 0;
        std::fill(std::begin(_beats), std::end(_beats), 0);
    }

    void JustEngagedWith(Unit* who) override
    {
        if (!BeginFight(who))
            return;

        Say(me, TEXT_AGGRO);
        BeginPhase(1);
    }

    void JustDied(Unit* killer) override
    {
        Say(me, TEXT_DEATH);
        ToSBossAI::JustDied(killer);
    }

    // Burden of Pain: what her blows do to the tank everybody else feels as well.
    void DamageDealt(Unit* victim, uint32& damage, DamageEffectType type, SpellSchoolMask mask) override
    {
        ToSBossAI::DamageDealt(victim, damage, type, mask);
        if (type != DIRECT_DAMAGE || !damage || !HasAuraFor(victim, SPELL_BURDEN_OF_PAIN))
            return;

        _bruised = victim->GetGUID();
        _bruises += CalculatePct(damage, ByMode(me, 50, 75));
    }

    void OnSpellCast(SpellInfo const* spellInfo) override
    {
        BossAI::OnSpellCast(spellInfo);
        if (spellInfo->Id == SpellFor(me, SPELL_BURDEN_OF_PAIN))
            for (uint8 i = 0; i < 3; ++i)
                me->SummonCreature(NPC_ABYSS_STALKER, me->GetRandomNearPosition(10.0f), TEMPSUMMON_CORPSE_TIMED_DESPAWN,
                    5 * IN_MILLISECONDS);
        else if (spellInfo->Id == SpellFor(me, SPELL_SLICING_TORNADO_CAST))
            SendTornadoes();
        else if (spellInfo->Id == SpellFor(me, SPELL_BECKON_SARUKEL))
            OpenMaw();
        else if (spellInfo->Id == SpellFor(me, SPELL_SUMMON_OSSUNET))
            SprayInk();
        else if (spellInfo->Id == SpellFor(me, SPELL_CALL_VELLIUS))
            SendWaveAcross();
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spellInfo) override
    {
        Player* player = target->ToPlayer();
        if (!player)
            return;

        // A third of Legion's number: it was made for tanks with twice as much health as ours have.
        if (spellInfo->Id == SpellFor(me, SPELL_BURDEN_OF_PAIN))
            SetAmount(player, SPELL_BURDEN_OF_PAIN, me->GetGUID(),
                        ValueOf(me, SPELL_BURDEN_OF_PAIN, EFFECT_2) / 3, EFFECT_2);
        else if (spellInfo->Id == SpellFor(me, SPELL_THUNDERING_SHOCK_CAST))
            me->SummonCreature(NPC_ELECTRIFYING_JELLYFISH, player->GetPosition(), TEMPSUMMON_TIMED_DESPAWN,
                5 * IN_MILLISECONDS);
        else if (spellInfo->Id == SpellFor(me, SPELL_CONSUMING_HUNGER_CAST))
            if (Creature* murloc = me->SummonCreature(NPC_RAZORJAW_WAVERUNNER, player->GetPosition(),
                TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10 * IN_MILLISECONDS))
                murloc->AI()->SetGUID(player->GetGUID());
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateFight(diff))
            return;

        events.Update(diff);
        EnrageAfter(EnrageTime, BERSERK);
        if (_phase < 3 && me->HealthBelowPct(_phase == 1 ? 71 : 41))
            BeginPhase(_phase + 1);

        ShareBruises();
        _secondTimer += diff;
        if (_secondTimer >= 1000)
        {
            _secondTimer -= 1000;
            RelieveTank(me, SPELL_BURDEN_OF_PAIN, 1, ArenaRadius);
        }

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        RunEvents();
        DoMeleeAttackIfReady();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_BURDEN_OF_PAIN:
                DoCastVictim(SPELL_BURDEN_OF_PAIN);
                break;
            case EVENT_HYDRA_SHOT:
                Say(me, TEXT_HYDRA_SHOT_WARNING);
                MarkForHydra();
                break;
            case EVENT_SLICING_TORNADO:
                Say(me, TEXT_TORNADO);
                Say(me, TEXT_TORNADO_WARNING);
                DoCastSelf(SPELL_SLICING_TORNADO_CAST);
                break;
            case EVENT_THUNDERING_SHOCK:
                Say(me, TEXT_THUNDERING_SHOCK);
                DoCastSelf(SPELL_THUNDERING_SHOCK_CAST);
                break;
            case EVENT_CONSUMING_HUNGER:
                DoCastSelf(SPELL_CONSUMING_HUNGER_CAST);
                break;
            case EVENT_BECKON_SARUKEL:
                Say(me, TEXT_SARUKEL);
                Say(me, TEXT_SARUKEL_WARNING);
                DoCastVictim(SPELL_BECKON_SARUKEL);
                break;
            case EVENT_SUMMON_OSSUNET:
                DoCastVictim(SPELL_SUMMON_OSSUNET);
                break;
            case EVENT_CALL_VELLIUS:
                Say(me, TEXT_VELLIUS);
                DoCastVictim(SPELL_CALL_VELLIUS);
                break;
            default:
                return;
        }

        Beat(eventId);
    }

protected:
    void EndFight() override
    {
        for (uint32 spellId : { SPELL_BURDEN_OF_PAIN, SPELL_HYDRA_SHOT_MARK, SPELL_HYDRA_ACID, SPELL_HYDRA_ACID_STUN,
            SPELL_SLICING_TORNADO, SPELL_CONSUMING_HUNGER, SPELL_DEVOURING_MAW, SPELL_BEFOULING_INK })
            RemoveAuraFromPlayers(me, spellId);
        me->RemoveDynObject(SpellFor(me, SPELL_CONCEALING_MURK));
    }

private:
    void BeginPhase(uint8 phase)
    {
        if (phase > 1)
            Say(me, phase == 2 ? TEXT_PHASE_2 : TEXT_PHASE_3);

        _phase = phase;
        events.Reset();
        std::fill(std::begin(_beats), std::end(_beats), 0);
        for (Rhythm const& rhythm : Rhythms)
            if (rhythm.Phase == phase)
                Beat(rhythm.Event);
    }

    // The next time of an ability by the list of its phase.
    void Beat(uint32 eventId)
    {
        for (Rhythm const& rhythm : Rhythms)
            if (rhythm.Phase == _phase && rhythm.Event == eventId)
            {
                std::vector<uint32> const& times = IsHeroic() ? rhythm.Heroic : rhythm.Normal;
                std::size_t const beat = std::min<std::size_t>(_beats[eventId]++, times.size() - 1);
                events.ScheduleEvent(eventId, Seconds(times[beat]));
                return;
            }
    }

    void ShareBruises()
    {
        if (!_bruises)
            return;

        uint32 const damage = _bruises;
        _bruises = 0;
        for (Player* player : Fighters())
            if (player->GetGUID() != _bruised)
                StrikeFor(me, player, SPELL_BURDEN_OF_PAIN_SHARE, int32(damage));
    }

    // Six seconds later an arrow flies to each of them, and everybody up to him takes a share.
    void MarkForHydra()
    {
        for (Player* target : PickVictims(me, ArenaRadius, ByRaidSize(me, 2, 3)))
        {
            me->AddAura(SpellFor(me, SPELL_HYDRA_SHOT_MARK), target);
            scheduler.Schedule(6s, [this, guid = target->GetGUID()](TaskContext const& /*context*/)
            {
                Player* aim = GetFighter(me, guid);
                if (aim && me->IsInCombat())
                    ShootHydra(aim);
            });
        }
    }

    void ShootHydra(Player* aim)
    {
        RemoveAuraFor(aim, SPELL_HYDRA_SHOT_MARK);
        float const angle = me->GetAngle(aim);
        float const reach = me->GetExactDist2d(aim);
        std::vector<Player*> hit;
        uint8 helpers = 0;
        for (Player* player : Fighters())
        {
            bool const isInLine = me->GetExactDist2d(player) <= reach
                && DistanceToRay(me->GetPosition(), angle, player->GetPosition()) <= 1.5f;
            // Bots do not step into the line: up to four of them come to help all the same, tanks do not.
            if (player == aim || isInLine || (IsBot(player) && !IsTank(player) && helpers++ < 4))
                hit.push_back(player);
        }

        ShowBlast(me, aim->GetPosition(), SPELL_HYDRA_ACID);
        // The data has lost its only effect.
        int32 const share = Scaled(ByMode(me, 2825550.0f, 2902331.0f)) / int32(hit.size());
        for (Player* player : hit)
        {
            StrikeFor(me, player, SPELL_HYDRA_SHOT, SpareBot(player, share, _botHitPct));
            if (!player->IsAlive())
                continue;

            Aura const* acid = me->AddAura(SpellFor(me, SPELL_HYDRA_ACID), player);
            if (acid && acid->GetStackAmount() > 1 && !IsBot(player))
                me->AddAura(SpellFor(me, SPELL_HYDRA_ACID_STUN), player);
        }
    }

    // A row of twelve right across the room, from behind one player to the other side. Between two of them two yards
    // are free: each reaches three yards, a player's own size included.
    void SendTornadoes()
    {
        std::vector<Player*> const targets = PickVictims(me, ArenaRadius, 1);
        if (targets.empty())
            return;

        float const way = targets.front()->GetAngle(&ArenaCenter);
        Position const middle = targets.front()->GetPosition();
        for (int8 i = -6; i < 6; ++i)
        {
            Position const from = PointFrom(middle, 8.0f * float(i) + 5.0f, way + float(M_PI) / 2.0f);
            Position const to = PointFrom(from, 75.0f, way);
            SendWave(me, from, to, 5.5f, 1.5f, LOOK_SLICING_TORNADO, [](Creature* mistress, Player* player)
            {
                Aura* cut = mistress->AddAura(SpellFor(mistress, SPELL_SLICING_TORNADO), player);
                if (!cut)
                    return;

                if (IsBot(player))
                    cut->SetDuration(5 * IN_MILLISECONDS);
                else
                    player->KnockbackFrom(player->GetPositionX() + frand(-1.0f, 1.0f),
                        player->GetPositionY() + frand(-1.0f, 1.0f), 5.0f, 12.0f);
            });
        }
    }

    // Three players with ink on them make Sarukel shut his maw. Bots do not carry it: he has enough after 14 seconds.
    void OpenMaw()
    {
        Position const place = Acore::Containers::SelectRandomContainerElement(SarukelPlaces);
        uint32 const seconds = HasHuman(me->GetMap(), ArenaCenter, ArenaRadius) ? 26 : 14;
        Creature* maw = PlaceMark(me, place, Seconds(seconds), LOOK_MAW);
        if (!maw)
            return;

        ShowLook(maw, LOOK_MAW_INNER);
        Pulse(maw, 500ms, [this, ink = 0u, ticks = 0u, seconds](Unit* unit) mutable
        {
            ++ticks;
            bool const isEnd = !me->IsInCombat() || ticks >= seconds * 2 - 1 || ink >= MawInk;
            for (Player* player : Fighters())
            {
                if (isEnd)
                {
                    RemoveAuraFor(player, SPELL_DEVOURING_MAW);
                    continue;
                }

                if (!IsBot(player))
                    HoldAura(me, player, SPELL_DEVOURING_MAW, 2500ms);
                else if (ticks % 4 == 0)
                    StrikeSparing(me, player, SPELL_DEVOURING_MAW, 4);
                float const away = player->GetExactDist2d(unit);
                if (away <= MawRadius && HasAuraFor(player, SPELL_BEFOULING_INK))
                {
                    RemoveAuraFor(player, SPELL_BEFOULING_INK);
                    ++ink;
                }

                // He bites whoever stands in his mouth.
                if (away <= MawBiteRadius && !IsBot(player) && ticks > 6 && ticks % 2 == 0)
                    StrikeFor(me, player, SPELL_DEVOURING_MAW, int32(player->CountPctFromMaxHealth(40)));
            }

            if (isEnd)
                unit->ToCreature()->DespawnOrUnsummon();

            return !isEnd;
        });
    }

    void SprayInk()
    {
        Position const source = Acore::Containers::SelectRandomContainerElement(OssunetPlaces);
        for (uint32 i = 0; i < ByRaidSize(me, 4, 6); ++i)
            LeaveInk(PointFrom(source, frand(8.0f, 40.0f), source.GetOrientation() + frand(-0.7f, 0.7f)));
    }

    // The first who comes near takes the cloud along for eight seconds. A player who has not brought it to Sarukel by
    // then drops it again.
    void LeaveInk(Position const& place)
    {
        Creature* cloud = PlaceMark(me, place, 40s, LOOK_INK);
        if (!cloud)
            return;

        Pulse(cloud, 500ms, [this](Unit* unit)
        {
            if (!me->IsInCombat())
                return false;

            for (Player* player : GetFighters(unit->GetMap(), unit->GetPosition(), 5.0f))
            {
                if (HasAuraFor(player, SPELL_BEFOULING_INK))
                    continue;

                me->AddAura(SpellFor(me, SPELL_BEFOULING_INK), player);
                if (!IsBot(player))
                    scheduler.Schedule(7500ms, [this, guid = player->GetGUID()](TaskContext const& /*context*/)
                    {
                        if (Player* carrier = GetFighter(me, guid))
                            if (me->IsInCombat() && HasAuraFor(carrier, SPELL_BEFOULING_INK))
                                LeaveInk(PointFrom(carrier->GetPosition(), 9.0f, frand(0.0f, 2.0f * float(M_PI))));
                    });

                unit->ToCreature()->DespawnOrUnsummon();
                return false;
            }

            return true;
        });
    }

    // Four seconds of warning, then everything along the way is flooded.
    void SendWaveAcross()
    {
        Position const place = Acore::Containers::SelectRandomContainerElement(VelliusPlaces);
        if (Creature* mark = PlaceMark(me, place, 7s, LOOK_CRASHING_WAVE))
        {
            // Everybody's friend: the cast is only the picture.
            mark->SetFaction(FACTION_FRIENDLY);
            mark->CastSpell(mark, SpellFor(me, SPELL_CRASHING_WAVE), false);
        }

        scheduler.Schedule(4s, [this, place](TaskContext const& /*context*/)
        {
            if (!me->IsInCombat())
                return;

            for (Player* player : Fighters())
            {
                if (DistanceToRay(place, place.GetOrientation(), player->GetPosition()) > WaveHalfWidth)
                    continue;

                StrikeSparing(me, player, SPELL_CRASHING_WAVE, 20);
                if (player->IsAlive() && !IsBot(player))
                    player->KnockbackFrom(place.GetPositionX(), place.GetPositionY(), 15.0f, 10.0f);
            }
        });
    }

    uint8 _phase = 0;
    uint32 _bruises = 0;
    ObjectGuid _bruised;
    uint32 _secondTimer = 0;
    uint32 _beats[MAX_SASSZINE_EVENT] = { };
};

// 115795 - Abyss Stalker
struct npc_tos_abyss_stalker_dc : public ToSHelperAI
{
    npc_tos_abyss_stalker_dc(Creature* creature) : ToSHelperAI(creature) { }

    void Reset() override
    {
        events.Reset();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        if (IsHeroicMap(me))
            events.ScheduleEvent(EVENT_DARK_DEPTHS, 10s);
    }

    // The cloud belongs to the mistress: a corpse has no areas on the ground.
    void JustDied(Unit* /*killer*/) override
    {
        InstanceScript* instance = me->GetInstanceScript();
        if (Creature* mistress = instance ? FindCreature(instance, DATA_MISTRESS_SASSZINE) : nullptr)
            if (mistress->IsAlive() && mistress->IsInCombat())
                CastAt(mistress, me->GetPosition(), SPELL_CONCEALING_MURK);
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id != SpellFor(me, SPELL_DARK_DEPTHS) || !target->IsPlayer())
            return;

        SetAt(me, target->GetPosition());
        me->CastSpell(target, SPELL_JAWS_FROM_THE_DEEP, true);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (events.ExecuteEvent() == EVENT_DARK_DEPTHS)
        {
            DoCastSelf(SPELL_DARK_DEPTHS);
            events.Repeat(14s);
        }

        DoMeleeAttackIfReady();
    }
};

// 115896 - Electrifying Jellyfish
struct npc_tos_electrifying_jellyfish_dc : public ToSHelperAI
{
    npc_tos_electrifying_jellyfish_dc(Creature* creature) : ToSHelperAI(creature)
    {
        MakeProp(creature);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        me->m_Events.AddEventAtOffset([this]()
        {
            DoCastSelf(SPELL_THUNDERING_SHOCK);
        }, 100ms);
    }

    // It knocks a murloc off whoever it hits. Bots stand still in it: they are not stunned.
    void SpellHitTarget(Unit* target, SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id != SpellFor(me, SPELL_THUNDERING_SHOCK) || !target->IsPlayer())
            return;

        RemoveAuraFor(target, SPELL_CONSUMING_HUNGER);
        if (IsBot(target))
            me->m_Events.AddEventAtOffset([this, guid = target->GetGUID()]()
            {
                if (Player* player = ObjectAccessor::GetPlayer(*me, guid))
                    RemoveAuraFor(player, SPELL_THUNDERING_SHOCK);
            }, 1ms);
    }

    void UpdateAI(uint32 /*diff*/) override { }
};

// 115902 - Razorjaw Waverunner
struct npc_tos_razorjaw_waverunner_dc : public ToSHelperAI
{
    npc_tos_razorjaw_waverunner_dc(Creature* creature) : ToSHelperAI(creature) { }

    // The one it clings to.
    void SetGUID(ObjectGuid const& guid, int32 /*id*/) override
    {
        Player* victim = ObjectAccessor::GetPlayer(*me, guid);
        if (!victim)
            return;

        _host = guid;
        _hostTime = IsBot(victim) ? 12 * IN_MILLISECONDS : 60 * IN_MILLISECONDS;
        MakeProp(me);
        me->GetMotionMaster()->MoveFollow(victim, 0.1f, 0.0f);
        me->AddAura(SpellFor(me, SPELL_CONSUMING_HUNGER), victim);
    }

    void UpdateAI(uint32 diff) override
    {
        if (_host)
        {
            Player* victim = GetFighter(me, _host);
            _hostTime -= std::min(_hostTime, diff);
            if (victim && _hostTime && victim->HasAura(SpellFor(me, SPELL_CONSUMING_HUNGER), me->GetGUID()))
                return;

            // Knocked off: now it can be fought.
            if (victim)
                RemoveAuraFor(victim, SPELL_CONSUMING_HUNGER, me->GetGUID());
            _host.Clear();
            me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
            me->GetMotionMaster()->Clear();
            me->SetCombatMovement(true);
            me->SetReactState(REACT_AGGRESSIVE);
            DoZoneInCombat();
            return;
        }

        if (!UpdateVictim() || me->HasUnitState(UNIT_STATE_CASTING))
            return;

        _blastTimer += diff;
        if (_blastTimer >= 3500 && me->IsWithinCombatRange(me->GetVictim(), 15.0f))
        {
            _blastTimer = 0;
            DoCastVictim(SPELL_WATER_BLAST);
            return;
        }

        DoMeleeAttackIfReady();
    }

private:
    ObjectGuid _host;
    uint32 _hostTime = 0;
    uint32 _blastTimer = 0;
};

void AddSC_boss_mistress_sasszine_dc()
{
    RegisterToSCreatureAI(boss_mistress_sasszine_dc);
    RegisterToSCreatureAI(npc_tos_abyss_stalker_dc);
    RegisterToSCreatureAI(npc_tos_electrifying_jellyfish_dc);
    RegisterToSCreatureAI(npc_tos_razorjaw_waverunner_dc);
}
