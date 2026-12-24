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
 * The Nighthold - Gul'dan
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/TheNighthold/boss_guldan.cpp at 9fa16d1ff). LegionCore is
 * GPL-2.0-or-later.
 *
 *   boss_guldan                        creature 104154
 *   npc_guldan_kurazmal                creature 104537
 *   npc_guldan_vethriz                 creature 104536
 *   npc_guldan_dzorykx                 creature 104534
 *   npc_guldan_dreadlord               creature 105295, 107232, 107233
 *   npc_guldan_eye                     creature 105630, 106545
 *   npc_guldan_gaze                    creature 106986
 *
 * On the top of the Nighthold, in three phases. First the Eye of Aman'thul shields him and the Hand of Gul'dan brings
 * three demons, one after the other; with the last of them the shield is gone. Then he binds players to the place they
 * stand on (the bond bursts when they walk out of it, and the blow is shared by those who stand together) and calls
 * eyes that double themselves if they live too long. At 85, 70 and 55 percent health the bonds, the Liquid Hellfire and
 * the eyes grow stronger. At 40 percent he opens the Well of Souls: Soul Siphon fills it, who stands in it carries the
 * souls out, and every one that is left bursts with the Black Harvest. The Flames of Sargeras leave burning ground
 * behind until the Storm of the Destroyer, which reaches everything but the rim of the platform, blows it out.
 *
 * DC deltas vs LegionCore:
 *   * Beams, circles, pools and shares are worked out by the scripts, not by area triggers and scripts of the spells.
 *   * He is shielded from the pull to the last demon. LegionCore shields him after 34 seconds.
 *   * Fel Efflux goes on in the second phase, less often.
 *   * Shatter Essence takes about half of the target's health instead of a number that kills everybody who is no tank
 *     of Legion; the target may walk out of its reach.
 *   * D'zorykx casts his first Soul Vortex after 15 instead of 35 seconds: he would be dead before.
 *   * There is a limit to the eyes, the burning places and the souls. A soul for a full well bursts at once.
 *   * The bond of a bot breaks by itself after some seconds, and its fire falls at the rim. For raids that are mostly
 *     bots the well opens beside the middle, and one of them takes a soul out of it every nine seconds.
 *   * The tower above the platform (object 253462) does not fall apart in the second phase.
 *   * Mythic only and not ported: the Demon Within, the Nightorb, the parasites, the winds and the extra buttons. The
 *     scenes with Khadgar and Illidan are down to a few words.
 */

#include "SpellAuraEffects.h"
#include "the_nighthold_dc.h"
#include <limits>
#include <map>

using namespace Nighthold;
using namespace DCNighthold;

namespace
{
enum GuldanSpells
{
    SPELL_RITUAL                    = 227743,       // his look before the fight
    SPELL_BERSERK                   = 64238,

    // First phase. "Picture": the data takes the damage out of the spell, HitOf reads the number.
    SPELL_EYE_OF_AMANTHUL           = 206516,       // the shield
    SPELL_LIQUID_HELLFIRE           = 206219,       // the cast
    SPELL_LIQUID_HELLFIRE_EMPOWERED = 206220,
    SPELL_LIQUID_HELLFIRE_ORB       = 206611,       // the orb above him
    SPELL_LIQUID_HELLFIRE_MISSILE   = 206554,
    SPELL_LIQUID_HELLFIRE_HIT       = 206555,       // picture
    SPELL_LIQUID_HELLFIRE_POOL      = 206581,       // the blow of the empowered one, stays on the ground
    SPELL_LIQUID_HELLFIRE_BURN      = 209191,       // in the pool
    SPELL_FEL_EFFLUX                = 206514,       // the cast and the beam
    SPELL_FEL_EFFLUX_HIT            = 206515,
    SPELL_HAND_OF_GULDAN            = 212258,       // the cast and its missile
    SPELL_HAND_OF_GULDAN_HIT        = 212262,       // picture

    // Second phase
    SPELL_FEL_SCYTHE                = 227550,       // picture
    SPELL_FURY_OF_THE_FEL           = 227556,
    SPELL_BONDS_OF_FEL              = 206222,       // the cast
    SPELL_BONDS_OF_FEL_EMPOWERED    = 206221,
    SPELL_BOND                      = 209011,       // on the player
    SPELL_BOND_EMPOWERED            = 206384,
    SPELL_BOND_CIRCLE               = 206354,
    SPELL_BOND_CIRCLE_EMPOWERED     = 209086,
    SPELL_BOND_TICK                 = 206339,
    SPELL_BOND_TICK_EMPOWERED       = 206367,
    SPELL_BOND_BURST                = 206340,       // picture
    SPELL_BOND_BURST_EMPOWERED      = 206370,       // picture
    SPELL_EYE_OF_GULDAN             = 209270,       // the cast
    SPELL_EYE_OF_GULDAN_EMPOWERED   = 211152,

    // Third phase
    SPELL_EYE_OF_AMANTHUL_END       = 227427,
    SPELL_DEMON_FORM                = 206509,       // with the body of 104157
    SPELL_WELL_OF_SOULS             = 206939,       // the cast and the well
    SPELL_WELL_OF_SOULS_BURN        = 208536,       // in the well
    SPELL_SOUL_EXPULSION            = 228267,
    SPELL_SOUL_CORROSION            = 208802,
    SPELL_SOUL_CORROSION_MISSILE    = 212140,
    SPELL_SOUL_SIPHON_CAST          = 217766,
    SPELL_SOUL_SIPHON               = 221891,
    SPELL_DARK_SOUL                 = 206227,       // the look of a soul
    SPELL_BLACK_HARVEST             = 206744,       // the cast
    SPELL_BLACK_HARVEST_HIT         = 221807,       // picture
    SPELL_BLACK_HARVEST_SOUL        = 209087,       // picture
    SPELL_FLAMES_OF_SARGERAS        = 221783,       // the cast
    SPELL_FLAMES_WARNING            = 221606,
    SPELL_FLAMES_BURNING            = 221603,
    SPELL_FLAMES_SELF               = 228190,
    SPELL_FLAMES_SPREAD             = 206503,       // picture
    SPELL_FLAMES_EMBER              = 221605,       // the burning place
    SPELL_DESOLATE_GROUND           = 221781,       // in the burning place
    SPELL_STORM_1                   = 167819,       // all four: the cast and its picture
    SPELL_STORM_2                   = 167935,
    SPELL_STORM_3                   = 177380,
    SPELL_STORM_4                   = 152987,

    // Khadgar
    SPELL_ARCANE_FLIGHT             = 227671,
    SPELL_ILLIDANS_SOUL             = 227674,

    // Fel Lord Kuraz'mal
    SPELL_ARRIVAL_KURAZMAL          = 212292,
    SPELL_SHATTER_ESSENCE           = 206675,       // picture
    SPELL_FEL_OBELISK_LOOK          = 229952,
    SPELL_FEL_OBELISK_HIT           = 229948,
    SPELL_FEL_OBELISK_IMPALE        = 229951,

    // Inquisitor Vethriz
    SPELL_ARRIVAL_VETHRIZ           = 212293,
    SPELL_DARK_BLAST                = 207006,
    SPELL_DRAIN                     = 212568,
    SPELL_SHADOWBLINK               = 207938,
    SPELL_GAZE_OF_VETHRIZ           = 206840,       // the cast
    SPELL_GAZE_BEAM                 = 217771,
    SPELL_GAZE_HIT                  = 217770,

    // D'zorykx the Trapper
    SPELL_ARRIVAL_DZORYKX           = 212275,
    SPELL_SOUL_VORTEX               = 206883,       // the cast
    SPELL_SOUL_VORTEX_MISSILE       = 206884,
    SPELL_SOUL_VORTEX_CAGE          = 206885,
    SPELL_SOUL_VORTEX_HIT           = 206757,
    SPELL_TORN_SOUL                 = 206896,
    SPELL_ANGUISHED_SPIRITS         = 208545,       // the cast
    SPELL_ANGUISHED_SPIRITS_HIT     = 208546,       // picture

    // The dreadlords
    SPELL_ARRIVAL_DREADLORD         = 209127,
    SPELL_CARRION_WAVE              = 208672,       // the cast
    SPELL_CARRION_WAVE_HIT          = 208671,       // picture, with the sleep
    SPELL_FERVOR                    = 208626,

    // The eyes
    SPELL_EYE_SPAWN                 = 211133,
    SPELL_EYE_LOOK                  = 207718,
    SPELL_EYE_LOOK_EMPOWERED        = 211107,
    SPELL_EYE_HIT                   = 209518,       // picture
    SPELL_EYE_HIT_EMPOWERED         = 211132,       // picture
    SPELL_EYE_TARGET                = 221728,
    SPELL_DUPLICATE                 = 209291
};

enum GuldanTexts
{
    SAY_INTRO_1                     = 0,            // to 3
    SAY_AGGRO                       = 4,
    EMOTE_HELLFIRE                  = 5,
    SAY_HAND_1                      = 6,
    SAY_BURN                        = 7,
    SAY_HAND_2                      = 8,
    SAY_HAND_3                      = 9,
    SAY_WELL                        = 10,
    SAY_DEMONS_DEAD                 = 11,
    SAY_SECOND_PHASE                = 12,
    EMOTE_BONDS_EMPOWERED           = 13,
    SAY_BONDS                       = 14,
    SAY_EYES                        = 15,
    SAY_HELLFIRE                    = 16,
    SAY_BONDS_EMPOWERED             = 19,
    EMOTE_EYES_EMPOWERED            = 20,
    SAY_THIRD_PHASE                 = 23,
    SAY_DEMON_FORM                  = 24,
    SAY_BLACK_HARVEST               = 25,
    SAY_STORM                       = 26,
    EMOTE_HELLFIRE_EMPOWERED        = 30,
    SAY_KILL_1                      = 80,
    WHISPER_BOND_EMPOWERED          = 85,
    SAY_KILL_2                      = 96,
    SAY_DEATH                       = 131,
    SAY_KILL_3                      = 186,
    WHISPER_BOND                    = 224,

    EMOTE_SHATTER_ESSENCE           = 0,            // Kuraz'mal
    WHISPER_EYE                     = 0,            // the eyes

    SAY_KHADGAR_END                 = 0,
    SAY_KHADGAR_WAVERS              = 2,
    SAY_KHADGAR_ARRIVAL             = 3
};

enum GuldanCreatures : uint32
{
    NPC_AZAGRIM                     = 105295,
    NPC_BELTHERIS                   = 107232,
    NPC_DALVENGYR                   = 107233,
    NPC_FEL_OBELISK                 = 104569,
    NPC_GAZE_OF_VETHRIZ             = 106986,
    NPC_DARK_SOUL                   = 110688
};

enum GuldanEvents
{
    EVENT_HAND                      = 1,
    EVENT_HELLFIRE,
    EVENT_EFFLUX,
    EVENT_BONDS,
    EVENT_EYES,
    EVENT_WELL,
    EVENT_SIPHON,
    EVENT_FLAMES,
    EVENT_BLACK_HARVEST,
    EVENT_STORM,

    EVENT_SHATTER_ESSENCE,
    EVENT_FEL_OBELISK,
    EVENT_DARK_BLAST,
    EVENT_GAZE,
    EVENT_SOUL_VORTEX,
    EVENT_ANGUISHED_SPIRITS,
    EVENT_CARRION_WAVE,
    EVENT_EYE_BEAT
};

enum GuldanPhases : uint8
{
    PHASE_NONE                      = 0,
    PHASE_DEMONS                    = 1,
    PHASE_GULDAN                    = 2,
    PHASE_WELL                      = 3
};

enum GuldanMisc
{
    ZONE_WELL                       = 1,
    DATA_DUPLICATE                  = 1             // SetGUID of the boss: this eye doubles itself
};

Position const Middle               = { 282.3f, 3135.4f, 465.9f, 0.78f };
Position const CrystalPos           = { 294.6f, 3147.3f, 482.7f, 4.21f };
Position const KhadgarPos           = { 266.7f, 3104.8f, 465.9f, 1.10f };
float const ArenaRadius             = 65.0f;        // with the way in and the corners of the platform
float const InnerRadius             = 26.0f;        // where adds and marks are put
float const RimStart                = 30.0f;        // where the embers of bots fall
float const RimEnd                  = 36.0f;

uint32 const BerserkTime            = 12 * MINUTE * IN_MILLISECONDS;
Milliseconds const DemonsDeadTime   = 13s;          // from the last demon to the second phase
Milliseconds const DemonFormTime    = 9s;           // from the end of the second phase
Milliseconds const ThirdPhaseTime   = 14s;

int32 const BondsEmpoweredPct       = 85;
int32 const HellfireEmpoweredPct    = 70;
int32 const EyesEmpoweredPct        = 55;
int32 const WellPct                 = 40;
int32 const WaveringPct             = 20;

float const OrbHeight               = 9.0f;
float const HellfireReach           = 40.0f;        // there is little left of the blow this far away
float const EffluxHalfWidth         = 5.0f;
Milliseconds const EffluxInterval   = 500ms;
uint32 const EffluxTicks            = 12;
float const HandRadius              = 10.0f;
float const HandDistance            = 17.0f;
float const ScytheShareRadius       = 5.0f;
int32 const ScytheEnergy            = 25;
float const BondLength              = 10.0f;
float const BondShareRadius         = 5.0f;
uint32 const BondMaxTime            = 30;           // seconds
uint32 const BondBotTime            = 6;
float const WellRadius              = 14.0f;
float const WellSide                = 24.0f;        // from the middle, for bots
uint32 const WellSoulTime           = 3;            // seconds in the well for one soul
uint32 const BotSoulTime            = 9;
uint32 const MaxSouls               = 8;
int32 const CorrosionTime           = 30 * IN_MILLISECONDS;     // on normal; on heroic it is the spell's own
float const SiphonAbsorb            = 650000.0f;    // healing
float const FlamesRadius            = 8.0f;
uint32 const MaxEmbers              = 12;

// Yards from him and the most a bot loses. The last one ends before the corners of the platform.
struct StormStep
{
    uint32 Spell;
    float Radius;
    int32 BotPct;
};

StormStep const StormSteps[] =
{
    { SPELL_STORM_1, 10.0f,  8 },
    { SPELL_STORM_2, 20.0f, 10 },
    { SPELL_STORM_3, 30.0f, 10 },
    { SPELL_STORM_4, 38.0f, 15 }
};

// Whom his Hand brings: the first three in the first phase, the others on heroic in the second one.
struct Arrival
{
    uint32 Entry;
    uint8 Text;
    float Angle;                // from the middle
    uint8 Delay;                // seconds after the one before or after the beginning of the phase
};

Arrival const Arrivals[] =
{
    { NPC_KURAZMAL,  SAY_HAND_1, 3.14f,   6 },
    { NPC_VETHRIZ,   SAY_HAND_2, 1.05f,  15 },
    { NPC_DZORYKX,   SAY_HAND_3, 5.24f,  10 },
    { NPC_AZAGRIM,   SAY_HAND_1, 3.14f,  33 },
    { NPC_BELTHERIS, SAY_HAND_2, 1.05f,  48 },
    { NPC_DALVENGYR, SAY_HAND_3, 5.24f, 139 }
};

uint8 const ArrivalCount            = std::size(Arrivals);
uint8 const DemonCount              = 3;

// Seconds between two casts, on normal and on heroic. A raid that takes longer gets the last number again.
struct Rhythm
{
    std::vector<uint8> Normal;
    std::vector<uint8> Heroic;
};

Rhythm const DemonsHellfireRhythm   = { { 2, 15, 15, 32 }, { 2, 15, 15, 24 } };
Rhythm const DemonsEffluxRhythm     = { { 11, 14, 20, 16, 17, 16, 16, 12 }, { 11, 14, 19, 12 } };
Rhythm const HellfireRhythm         = { { 63, 41, 41, 84, 41, 84, 36, 41 }, { 59, 36, 36, 74, 36, 74, 32, 36 } };
Rhythm const EffluxRhythm           = { { 36, 50 }, { 34, 45 } };
Rhythm const BondsRhythm            = { { 25, 49 }, { 25, 43 } };
Rhythm const EyesRhythm             = { { 50, 60 }, { 48, 48 } };
Rhythm const WellEyesRhythm         = { { 43, 72, 71, 29, 114 }, { 39, 63, 63, 25, 100 } };
Rhythm const SiphonRhythm           = { { 27, 25 }, { 27, 22 } };
Rhythm const FlamesRhythm           = { { 29, 19 }, { 28, 14 } };
Rhythm const BlackHarvestRhythm     = { { 63, 83, 100 }, { 64, 73, 88 } };
Rhythm const StormRhythm            = { { 94, 79, 70, 87 }, { 84, 69, 61, 77 } };

// The damage of a spell the data has made a picture of: its number is still the one of Legion. Without a caster, whose
// level would make it bigger.
int32 HitOf(WorldObject const* object, uint32 spellId)
{
    SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(SpellFor(object, spellId));
    return spellInfo ? LegionAmount(float(spellInfo->Effects[EFFECT_0].CalcValue())) : 0;
}

void Blow(Unit* caster, Unit* victim, uint32 spellId, int32 botHealthPct, float factor = 1.0f)
{
    StrikeFor(caster, victim, spellId, SpareBot(victim, int32(HitOf(caster, spellId) * factor), botHealthPct));
}

// A blow with a limit for everybody, for what a raid shares.
void SharedBlow(Unit* caster, Unit* victim, uint32 spellId, float factor, int32 botHealthPct, int32 playerHealthPct)
{
    int32 const limit = victim->CountPctFromMaxHealth(IsBot(victim) ? botHealthPct : playerHealthPct);
    StrikeFor(caster, victim, spellId, std::min(int32(HitOf(caster, spellId) * factor), limit));
}

void ShowAt(Unit* caster, Position const& place, uint32 spellId)
{
    caster->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), spellId, true);
}

Milliseconds FlightOf(WorldObject const* object, uint32 spellId, float distance)
{
    SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(SpellFor(object, spellId));
    if (!spellInfo || spellInfo->Speed <= 0.0f)
        return 0ms;

    return Milliseconds(uint32(distance / spellInfo->Speed * float(IN_MILLISECONDS)));
}

Position RandomPlace(WorldObject const* object)
{
    return GroundPoint(object, Middle, frand(8.0f, InnerRadius), RandomAngle());
}
}

// 104154 - Gul'dan
struct boss_guldan : public NightholdBossAI
{
    boss_guldan(Creature* creature) : NightholdBossAI(creature, DATA_GULDAN, Middle, ArenaRadius) { }

    void Reset() override
    {
        NightholdBossAI::Reset();
        _bonds.clear();
        _inWell.clear();
        _phase = PHASE_NONE;
        _isChanging = false;
        _hasWell = false;
        _isWavering = false;
        _isEnraged = false;
        _called = 0;
        _landed = 0;
        _hellfires = 0;
        _effluxes = 0;
        _bindings = 0;
        _eyes = 0;
        _siphons = 0;
        _flames = 0;
        _harvests = 0;
        _storms = 0;
        _stormStep = 0;
        _embers = 0;
        _wellSeconds = 0;
        _ignitions = 0;
        _energy = 0;
        me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        me->SetReactState(REACT_AGGRESSIVE);
        SetEnergy(me, 0);
        ShowLook(me, SPELL_RITUAL);
    }

    void JustEngagedWith(Unit* who) override
    {
        // What is left of his speech
        scheduler.CancelAll();
        NightholdBossAI::JustEngagedWith(who);
        if (!IsFighting())
            return;

        HideLook(me, SPELL_RITUAL);
        DCPandaria::SayIfText(me, SAY_AGGRO);
        _phase = PHASE_DEMONS;
        SetShield(true);
        for (uint8 statue = 0; statue < StatueCount; ++statue)
            SetGlowing(DATA_STATUE_1 + statue, true);

        events.ScheduleEvent(EVENT_HAND, Seconds(Arrivals[_called].Delay));
        events.ScheduleEvent(EVENT_HELLFIRE, NextOf(DemonsHellfireRhythm, _hellfires));
        events.ScheduleEvent(EVENT_EFFLUX, NextOf(DemonsEffluxRhythm, _effluxes));
        scheduler.Schedule(1s, [this](TaskContext context)
        {
            EverySecond();
            context.Repeat(1s);
        });
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer() && roll_chance_i(30))
            DCPandaria::SayIfText(me, RAND(SAY_KILL_1, SAY_KILL_2, SAY_KILL_3));
    }

    void JustDied(Unit* killer) override
    {
        DCPandaria::SayIfText(me, SAY_DEATH);
        NightholdBossAI::JustDied(killer);
        SummonCrystal(30s);

        // The allies on the platform are there from now on.
        std::list<Creature*> khadgars;
        me->GetCreatureListWithEntryInGrid(khadgars, NPC_KHADGAR, ArenaRadius);
        for (Creature* khadgar : khadgars)
            if (!khadgar->IsSummon())
                DCPandaria::SayIfText(khadgar, SAY_KHADGAR_END, nullptr, 6s);
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        for (uint8 demon = 0; demon < DemonCount; ++demon)
            if (summon->GetEntry() == Arrivals[demon].Entry)
                SetGlowing(DATA_STATUE_1 + demon, false);
    }

    void SetGUID(ObjectGuid const& guid, int32 id) override
    {
        if (id == DATA_DUPLICATE)
            DuplicateEye(guid);
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        NightholdBossAI::OnSpellCast(spell);
        if (!IsFighting())
            return;

        if (spell->Id == SpellFor(me, SPELL_FEL_EFFLUX))
            BurnRay();
        else if (spell->Id == SpellFor(me, SPELL_BONDS_OF_FEL))
            BindPlayers(false);
        else if (spell->Id == SpellFor(me, SPELL_BONDS_OF_FEL_EMPOWERED))
            BindPlayers(true);
        else if (spell->Id == SpellFor(me, SPELL_EYE_OF_GULDAN))
            SummonEyes(false);
        else if (spell->Id == SpellFor(me, SPELL_EYE_OF_GULDAN_EMPOWERED))
            SummonEyes(true);
        else if (spell->Id == SpellFor(me, SPELL_WELL_OF_SOULS))
            OpenWell();
        else if (spell->Id == SpellFor(me, SPELL_BLACK_HARVEST))
            Harvest();
        else if (spell->Id == SpellFor(me, SPELL_FLAMES_OF_SARGERAS))
            IgnitePlayers();
        else if (_phase == PHASE_WELL && spell->Id == SpellFor(me, StormSteps[_stormStep].Spell))
            HitWithStorm();
    }

    void UpdateAI(uint32 diff) override
    {
        if (!me->IsInCombat())
            Watch(diff);

        if (!RunFight(diff))
            return;

        // Always asked: this is where he may turn again.
        bool const isBurning = _efflux.IsRunning(me);
        if (_phase == PHASE_GULDAN && !_isChanging && me->HealthBelowPct(WellPct))
        {
            BeginThirdPhase();
            return;
        }

        if (isBurning)
            return;

        RunEvents();
        if (_phase != PHASE_DEMONS && !_isChanging && !me->HasUnitState(UNIT_STATE_CASTING))
            DoMeleeAttackIfReady();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        bool const isWellOpen = _phase == PHASE_WELL;
        bool const isFirst = _phase == PHASE_DEMONS;
        switch (eventId)
        {
            case EVENT_HAND:
                CallWithHand();
                break;
            case EVENT_HELLFIRE:
                events.Repeat(NextOf(isFirst ? DemonsHellfireRhythm : HellfireRhythm, _hellfires));
                ThrowHellfire();
                break;
            case EVENT_EFFLUX:
                events.Repeat(NextOf(isFirst ? DemonsEffluxRhythm : EffluxRhythm, _effluxes));
                if (Player* target = PickFarFighter(me, _center, _radius))
                {
                    DCPandaria::SayIfText(me, SAY_BURN);
                    _efflux.Start(me, target, SPELL_FEL_EFFLUX);
                }
                break;
            case EVENT_BONDS:
            {
                events.Repeat(NextOf(BondsRhythm, _bindings));
                bool const isEmpowered = me->HealthBelowPct(BondsEmpoweredPct);
                DCPandaria::SayIfText(me, isEmpowered ? SAY_BONDS_EMPOWERED : SAY_BONDS);
                if (isEmpowered)
                    DCPandaria::SayIfText(me, EMOTE_BONDS_EMPOWERED);
                DoCastSelf(isEmpowered ? SPELL_BONDS_OF_FEL_EMPOWERED : SPELL_BONDS_OF_FEL);
                break;
            }
            case EVENT_EYES:
            {
                events.Repeat(NextOf(isWellOpen ? WellEyesRhythm : EyesRhythm, _eyes));
                bool const isEmpowered = isWellOpen || me->HealthBelowPct(EyesEmpoweredPct);
                DCPandaria::SayIfText(me, isEmpowered ? EMOTE_EYES_EMPOWERED : SAY_EYES);
                DoCastSelf(isEmpowered ? SPELL_EYE_OF_GULDAN_EMPOWERED : SPELL_EYE_OF_GULDAN);
                break;
            }
            case EVENT_WELL:
                if (_hasWell)
                    break;
                events.Repeat(10s);
                DCPandaria::SayIfText(me, SAY_WELL);
                _wellPlace = PickWellPlace();
                me->CastSpell(_wellPlace.GetPositionX(), _wellPlace.GetPositionY(), _wellPlace.GetPositionZ(),
                    SPELL_WELL_OF_SOULS, false);
                break;
            case EVENT_SIPHON:
                events.Repeat(NextOf(SiphonRhythm, _siphons));
                SiphonSouls();
                break;
            case EVENT_FLAMES:
                events.Repeat(NextOf(FlamesRhythm, _flames));
                DoCastSelf(SPELL_FLAMES_OF_SARGERAS);
                break;
            case EVENT_BLACK_HARVEST:
                events.Repeat(NextOf(BlackHarvestRhythm, _harvests));
                DCPandaria::SayIfText(me, SAY_BLACK_HARVEST);
                DoCastSelf(SPELL_BLACK_HARVEST);
                break;
            case EVENT_STORM:
                events.Repeat(NextOf(StormRhythm, _storms));
                DCPandaria::SayIfText(me, SAY_STORM);
                _stormStep = 0;
                DoCastSelf(StormSteps[_stormStep].Spell);
                break;
            default:
                break;
        }
    }

protected:
    void CleanUp() override
    {
        for (uint32 aura : { SPELL_BOND, SPELL_BOND_EMPOWERED, SPELL_EYE_TARGET, SPELL_SOUL_CORROSION,
            SPELL_SOUL_SIPHON, SPELL_FLAMES_WARNING, SPELL_FLAMES_BURNING, SPELL_TORN_SOUL, SPELL_DRAIN,
            SPELL_FEL_OBELISK_IMPALE, SPELL_CARRION_WAVE_HIT })
            RemoveAuraFromPlayers(me, aura);
        for (uint32 area : { SPELL_LIQUID_HELLFIRE_POOL, SPELL_FLAMES_EMBER, SPELL_WELL_OF_SOULS })
            HideLook(me, area);

        _bonds.clear();
        _hasWell = false;
        SetGlowing(DATA_EYE_OF_AMANTHUL, false);
        for (uint8 statue = 0; statue < StatueCount; ++statue)
            SetGlowing(DATA_STATUE_1 + statue, false);
    }

private:
    static uint8 const StatueCount = 4;

    // A player who is tied to a place
    struct Bond
    {
        ObjectGuid PlayerGuid;
        ObjectGuid MarkGuid;
        uint32 Age;                 // seconds
        uint32 BotAge;              // the age at which that of a bot breaks
        bool IsEmpowered;
    };

    Seconds NextOf(Rhythm const& rhythm, uint8& count) const
    {
        std::vector<uint8> const& times = IsHeroic() ? rhythm.Heroic : rhythm.Normal;
        std::size_t const number = std::min<std::size_t>(count, times.size() - 1);
        ++count;
        return Seconds(times[number]);
    }

    // The Eye of Aman'thul and the four statues round the platform
    void SetGlowing(uint32 type, bool isGlowing)
    {
        if (GameObject* object = FindObject(instance, type))
            object->SetGoState(isGlowing ? GO_STATE_ACTIVE : GO_STATE_READY);
    }

    // Behind the shield he attacks nobody, and no bot tries to attack him.
    void SetShield(bool isUp)
    {
        SetGlowing(DATA_EYE_OF_AMANTHUL, isUp);
        if (isUp)
        {
            me->SetReactState(REACT_PASSIVE);
            me->AttackStop();
            me->GetMotionMaster()->Clear();
            me->StopMoving();
            me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
            ShowLook(me, SPELL_EYE_OF_AMANTHUL);
        }
        else
        {
            HideLook(me, SPELL_EYE_OF_AMANTHUL);
            me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
            me->SetReactState(REACT_AGGRESSIVE);
        }
    }

    // Before the fight: the crystal hangs in the air, and he speaks to the first who come up.
    void Watch(uint32 diff)
    {
        _watchTimer += diff;
        if (_watchTimer < IN_MILLISECONDS || me->IsInEvadeMode())
            return;

        _watchTimer = 0;
        if (!CountAlive(NPC_ILLIDAN_CRYSTAL))
            SummonCrystal(0ms);

        // The way up winds round under the platform.
        if (_hasSpoken || !PickFighter(me->GetMap(), _center, _radius, [](Player* player)
            { return std::abs(player->GetPositionZ() - Middle.GetPositionZ()) < 20.0f; }))
            return;

        _hasSpoken = true;
        uint8 line = SAY_INTRO_1;
        for (Seconds delay : { 0s, 23s, 41s, 57s })
        {
            scheduler.Schedule(delay, [this, line](TaskContext /*context*/) { DCPandaria::SayIfText(me, line); });
            ++line;
        }
    }

    void SummonCrystal(Milliseconds time)
    {
        Creature* crystal = me->SummonCreature(NPC_ILLIDAN_CRYSTAL, CrystalPos,
            time > 0ms ? TEMPSUMMON_TIMED_DESPAWN : TEMPSUMMON_MANUAL_DESPAWN, uint32(time.count()));
        if (!crystal)
            return;

        MakeProp(crystal);
        crystal->SetDisableGravity(true);
    }

    Creature* SummonFoe(uint32 entry, Position const& place)
    {
        Creature* foe = me->SummonCreature(entry, place, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5 * IN_MILLISECONDS);
        if (foe)
        {
            foe->SetFaction(me->GetFaction());
            DoZoneInCombat(foe);
        }

        return foe;
    }

    void EverySecond()
    {
        if (!_isEnraged && IsTimeUp(BerserkTime))
        {
            _isEnraged = true;
            DoCastSelf(SPELL_BERSERK, true);
        }

        if (_isChanging)
            return;

        if (_phase == PHASE_DEMONS)
        {
            if (_landed >= DemonCount && !AreDemonsAlive())
                BeginSecondPhase();
            return;
        }

        PullBonds();
        SwingScythe();
        if (_phase == PHASE_WELL)
            TendWell();
    }

    bool AreDemonsAlive() const
    {
        for (uint8 demon = 0; demon < DemonCount; ++demon)
            if (CountAlive(Arrivals[demon].Entry))
                return true;

        return false;
    }

    // ---- the phases ------------------------------------------------------------------------------------------------
    void BeginSecondPhase()
    {
        _phase = PHASE_GULDAN;
        _isChanging = true;
        events.Reset();
        ForEachSummon(NPC_GAZE_OF_VETHRIZ, [](Creature* gaze) { gaze->DespawnOrUnsummon(); });
        DCPandaria::SayIfText(me, SAY_DEMONS_DEAD);
        scheduler.Schedule(DemonsDeadTime, [this](TaskContext /*context*/)
        {
            _isChanging = false;
            DCPandaria::SayIfText(me, SAY_SECOND_PHASE);
            SetGlowing(DATA_STATUE_4, false);
            // Behind the shield only the healers have made him angry.
            me->GetThreatMgr().ResetAllThreat();
            SetShield(false);
        });

        _hellfires = 0;
        _effluxes = 0;
        events.ScheduleEvent(EVENT_BONDS, NextOf(BondsRhythm, _bindings));
        events.ScheduleEvent(EVENT_EFFLUX, NextOf(EffluxRhythm, _effluxes));
        events.ScheduleEvent(EVENT_EYES, NextOf(EyesRhythm, _eyes));
        events.ScheduleEvent(EVENT_HELLFIRE, NextOf(HellfireRhythm, _hellfires));
        if (IsHeroic())
            events.ScheduleEvent(EVENT_HAND, Seconds(Arrivals[_called].Delay));
    }

    void BeginThirdPhase()
    {
        _phase = PHASE_WELL;
        _isChanging = true;
        events.Reset();
        me->InterruptNonMeleeSpells(false);
        ReleaseBonds();
        HideLook(me, SPELL_LIQUID_HELLFIRE_POOL);
        for (uint32 eye : { NPC_EYE_OF_GULDAN, NPC_EMPOWERED_EYE_OF_GULDAN })
            ForEachSummon(eye, [](Creature* creature) { creature->DespawnOrUnsummon(); });

        _energy = 0;
        SetEnergy(me, 0);
        SetShield(true);
        DCPandaria::SayIfText(me, SAY_THIRD_PHASE);
        me->GetMotionMaster()->MovePoint(0, Middle, FORCED_MOVEMENT_RUN, 0.0f, false);
        scheduler.Schedule(4s, [this](TaskContext /*context*/) { DoCastSelf(SPELL_EYE_OF_AMANTHUL_END); });
        scheduler.Schedule(DemonFormTime, [this](TaskContext /*context*/)
        {
            DCPandaria::SayIfText(me, SAY_DEMON_FORM);
            ShowLook(me, SPELL_DEMON_FORM);
        });
        scheduler.Schedule(ThirdPhaseTime, [this](TaskContext /*context*/)
        {
            _isChanging = false;
            SetShield(false);
        });
        scheduler.Schedule(ThirdPhaseTime + 4s, [this](TaskContext /*context*/) { SummonKhadgar(); });

        _eyes = 0;
        events.ScheduleEvent(EVENT_WELL, ThirdPhaseTime);
        events.ScheduleEvent(EVENT_SIPHON, NextOf(SiphonRhythm, _siphons));
        events.ScheduleEvent(EVENT_FLAMES, NextOf(FlamesRhythm, _flames));
        events.ScheduleEvent(EVENT_EYES, NextOf(WellEyesRhythm, _eyes));
        events.ScheduleEvent(EVENT_BLACK_HARVEST, NextOf(BlackHarvestRhythm, _harvests));
        events.ScheduleEvent(EVENT_STORM, NextOf(StormRhythm, _storms));
    }

    void SummonKhadgar()
    {
        Creature* khadgar = me->SummonCreature(NPC_KHADGAR, KhadgarPos);
        if (!khadgar)
            return;

        MakeProp(khadgar);
        khadgar->ReplaceAllNpcFlags(UNIT_NPC_FLAG_NONE);
        ShowLook(khadgar, SPELL_ARCANE_FLIGHT);
        scheduler.Schedule(2s, [this, guid = khadgar->GetGUID()](TaskContext /*context*/)
        {
            Creature* arrived = me->GetMap()->GetCreature(guid);
            if (!arrived)
                return;

            HideLook(arrived, SPELL_ARCANE_FLIGHT);
            DCPandaria::SayIfText(arrived, SAY_KHADGAR_ARRIVAL);
            arrived->CastSpell(arrived, SPELL_ILLIDANS_SOUL, false);
        });
    }

    // ---- the Hand, the hellfire and the ray ------------------------------------------------------------------------
    void CallWithHand()
    {
        if (_called >= ArrivalCount)
            return;

        Arrival const& arrival = Arrivals[_called++];
        if (_called != DemonCount && _called < ArrivalCount)
            events.Repeat(Seconds(Arrivals[_called].Delay));

        Position const place = GroundPoint(me, Middle, HandDistance, arrival.Angle);
        DCPandaria::SayIfText(me, arrival.Text);
        Milliseconds const time = 1s + FlightOf(me, SPELL_HAND_OF_GULDAN, me->GetExactDist(place));
        PlaceMark(me, place, time, VISUAL_DARK_ZONE);
        me->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), SPELL_HAND_OF_GULDAN, false);
        scheduler.Schedule(time, [this, place, entry = arrival.Entry](TaskContext /*context*/)
        {
            ++_landed;
            ShowAt(me, place, SPELL_HAND_OF_GULDAN_HIT);
            for (Player* player : GetFighters(me->GetMap(), place, HandRadius))
                Blow(me, player, SPELL_HAND_OF_GULDAN_HIT, 25);
            SummonFoe(entry, place);
        });
    }

    void ThrowHellfire()
    {
        Player* target = PickFarFighter(me, _center, _radius);
        if (!target)
            return;

        bool const isEmpowered = _phase == PHASE_GULDAN && me->HealthBelowPct(HellfireEmpoweredPct);
        Position const place = target->GetPosition();
        Position above = me->GetPosition();
        above.m_positionZ += OrbHeight;
        Milliseconds const time = 3s
            + FlightOf(me, SPELL_LIQUID_HELLFIRE_MISSILE, above.GetExactDist(&place));

        DCPandaria::SayIfText(me, SAY_HELLFIRE);
        DCPandaria::SayIfText(me, isEmpowered ? EMOTE_HELLFIRE_EMPOWERED : EMOTE_HELLFIRE);
        PlaceMark(me, place, time, VISUAL_DARK_ZONE);
        DoCastSelf(isEmpowered ? SPELL_LIQUID_HELLFIRE_EMPOWERED : SPELL_LIQUID_HELLFIRE);

        ObjectGuid orbGuid;
        if (Creature* orb = PlaceMark(me, above, time, SPELL_LIQUID_HELLFIRE_ORB))
        {
            orb->SetDisableGravity(true);
            orbGuid = orb->GetGUID();
        }

        scheduler.Schedule(3s, [this, place, orbGuid](TaskContext /*context*/)
        {
            if (Creature* orb = me->GetMap()->GetCreature(orbGuid))
            {
                HideLook(orb, SPELL_LIQUID_HELLFIRE_ORB);
                ShowAt(orb, place, SPELL_LIQUID_HELLFIRE_MISSILE);
            }
        });
        scheduler.Schedule(time, [this, place, isEmpowered](TaskContext /*context*/)
        {
            LandHellfire(place, isEmpowered);
        });
    }

    void LandHellfire(Position const& place, bool isEmpowered)
    {
        // The pools go with the second phase.
        bool const isPool = isEmpowered && _phase == PHASE_GULDAN;
        ShowAt(me, place, isPool ? SPELL_LIQUID_HELLFIRE_POOL : SPELL_LIQUID_HELLFIRE_HIT);
        for (Player* player : Fighters())
            Blow(me, player, SPELL_LIQUID_HELLFIRE_HIT, 25,
                std::max(1.0f - player->GetExactDist2d(place) / HellfireReach, 0.15f));
    }

    void BurnRay()
    {
        scheduler.Schedule(EffluxInterval, [this, angle = me->GetOrientation()](TaskContext context)
        {
            if (!me->GetCurrentSpell(CURRENT_CHANNELED_SPELL))
                return;

            for (Player* player : Fighters())
                if (DistanceToRay(me->GetPosition(), angle, player->GetPosition()) <= EffluxHalfWidth)
                    Strike(me, player, SPELL_FEL_EFFLUX_HIT, 2);
            if (context.GetRepeatCounter() + 1 < EffluxTicks)
                context.Repeat(EffluxInterval);
        });
    }

    // ---- the second phase ------------------------------------------------------------------------------------------
    // The scythe grows with his energy. Whoever stands beside his target takes a share of the blow.
    void SwingScythe()
    {
        _energy = std::min<int32>(_energy + urand(2, 3), 100);
        SetEnergy(me, _energy);

        Unit* victim = me->GetVictim();
        if (_energy < ScytheEnergy || !victim || me->HasUnitState(UNIT_STATE_CASTING)
            || !me->IsWithinMeleeRange(victim))
            return;

        std::vector<Player*> const sharers = GetFighters(me->GetMap(), victim->GetPosition(), ScytheShareRadius);
        if (sharers.empty() || (sharers.size() < 2 && _energy < 100))
            return;

        float const factor = (1.0f + 0.05f * float(_energy)) / float(sharers.size());
        me->CastSpell(victim, SPELL_FEL_SCYTHE, true);
        for (Player* player : sharers)
        {
            bool const isTarget = player == victim;
            SharedBlow(me, player, SPELL_FEL_SCYTHE, factor, isTarget ? 30 : 12, isTarget ? 60 : 40);
        }

        DoCastSelf(SPELL_FURY_OF_THE_FEL, true);
        _energy = 0;
        SetEnergy(me, 0);
    }

    // His target and some of the others
    void BindPlayers(bool isEmpowered)
    {
        std::vector<Player*> targets = PickVictims(me, _radius, OnePer(me->GetMap(), 10, 1, 3),
            isEmpowered ? SPELL_BOND_EMPOWERED : SPELL_BOND);
        if (Player* victim = me->GetVictim() ? me->GetVictim()->ToPlayer() : nullptr)
            if (std::find(targets.begin(), targets.end(), victim) == targets.end())
                targets.push_back(victim);

        uint32 botSeconds = BondBotTime;
        for (Player* player : targets)
        {
            if (!isEmpowered)
                Bind(player, false, botSeconds);
            else
            {
                // First they are thrown off, then they hang where they come down.
                PushFrom(me->GetPosition(), player, 15.0f, 8.0f);
                scheduler.Schedule(3s, [this, guid = player->GetGUID(), botSeconds](TaskContext /*context*/)
                {
                    Player* thrown = ObjectAccessor::GetPlayer(*me, guid);
                    if (_phase == PHASE_GULDAN && thrown && thrown->IsAlive()
                        && thrown->IsWithinDist2d(&_center, _radius))
                        Bind(thrown, true, botSeconds);
                });
            }
            botSeconds += 3;
        }
    }

    void Bind(Player* player, bool isEmpowered, uint32 botSeconds)
    {
        Creature* mark = PlaceMark(me, player->GetPosition(), Seconds(BondMaxTime + 5),
            isEmpowered ? SPELL_BOND_CIRCLE_EMPOWERED : SPELL_BOND_CIRCLE);
        if (!mark)
            return;

        me->AddAura(SpellFor(me, isEmpowered ? SPELL_BOND_EMPOWERED : SPELL_BOND), player);
        SetBeam(mark, player->GetGUID(), VISUAL_BEAM);
        if (!IsBot(player))
            DCPandaria::SayIfText(me, isEmpowered ? WHISPER_BOND_EMPOWERED : WHISPER_BOND, player);
        _bonds.push_back({ player->GetGUID(), mark->GetGUID(), 0, botSeconds, isEmpowered });
    }

    // Once a second: the bonds hurt more and more until their players walk out of the circle.
    void PullBonds()
    {
        std::vector<Bond> bonds;
        bonds.swap(_bonds);
        for (Bond& bond : bonds)
        {
            Player* player = ObjectAccessor::GetPlayer(*me, bond.PlayerGuid);
            Creature* mark = me->GetMap()->GetCreature(bond.MarkGuid);
            if (!player || !player->IsAlive() || !mark)
            {
                LoosenBond(bond);
                continue;
            }

            ++bond.Age;
            bool const isOver = bond.Age >= (IsBot(player) ? bond.BotAge : BondMaxTime);
            if (isOver || player->GetExactDist2d(mark) > BondLength)
            {
                LoosenBond(bond);
                BurstBond(player->GetPosition(), bond.IsEmpowered);
                continue;
            }

            // Two ticks a second
            Strike(me, player, bond.IsEmpowered ? SPELL_BOND_TICK_EMPOWERED : SPELL_BOND_TICK, 4,
                2.0f + 0.1f * float(bond.Age));
            _bonds.push_back(bond);
        }
    }

    void BurstBond(Position const& place, bool isEmpowered)
    {
        uint32 const spellId = isEmpowered ? SPELL_BOND_BURST_EMPOWERED : SPELL_BOND_BURST;
        ShowAt(me, place, spellId);
        std::vector<Player*> const sharers = GetFighters(me->GetMap(), place, BondShareRadius);
        // Bots do not come together for it.
        int32 const playerPct = IsMostlyBots(me->GetMap()) ? 45 : 100;
        for (Player* player : sharers)
            SharedBlow(me, player, spellId, 1.0f / float(sharers.size()), 35, playerPct);
    }

    void LoosenBond(Bond const& bond)
    {
        if (Player* player = ObjectAccessor::GetPlayer(*me, bond.PlayerGuid))
            RemoveAuraFor(player, bond.IsEmpowered ? SPELL_BOND_EMPOWERED : SPELL_BOND);
        if (Creature* mark = me->GetMap()->GetCreature(bond.MarkGuid))
            mark->DespawnOrUnsummon();
    }

    void ReleaseBonds()
    {
        for (Bond const& bond : _bonds)
            LoosenBond(bond);
        _bonds.clear();
    }

    uint32 GetEyeLimit() const { return IsMostlyBots(me->GetMap()) ? 4 : 8; }

    uint32 CountEyes() const { return CountAlive(NPC_EYE_OF_GULDAN) + CountAlive(NPC_EMPOWERED_EYE_OF_GULDAN); }

    void SummonEyes(bool isEmpowered)
    {
        std::size_t const count = isEmpowered ? OnePer(me->GetMap(), 20, 1, 2)
            : OnePer(me->GetMap(), 5, 2, 3) + (IsHeroic() ? 1 : 0);
        for (std::size_t eye = 0; eye < count && CountEyes() < GetEyeLimit(); ++eye)
            SummonFoe(isEmpowered ? NPC_EMPOWERED_EYE_OF_GULDAN : NPC_EYE_OF_GULDAN, RandomPlace(me));
    }

    // The copy is as badly hurt as the eye itself.
    void DuplicateEye(ObjectGuid const& guid)
    {
        Creature* eye = me->GetMap()->GetCreature(guid);
        if (!eye || !eye->IsAlive() || _isChanging || CountEyes() >= GetEyeLimit())
            return;

        if (Creature* copy = SummonFoe(eye->GetEntry(), RandomPlace(me)))
            copy->SetHealth(std::min(eye->GetHealth(), copy->GetMaxHealth()));
    }

    // ---- the Well of Souls -----------------------------------------------------------------------------------------
    // Bots leave the well at once but not to a place their tank needs: for them it lies where the fewest of them stand.
    Position PickWellPlace() const
    {
        if (!IsMostlyBots(me->GetMap()))
            return Middle;

        Position best = Middle;
        std::size_t fewest = std::numeric_limits<std::size_t>::max();
        for (uint8 side = 0; side < 8; ++side)
        {
            Position const place = GroundPoint(me, Middle, WellSide, float(side) * float(M_PI) / 4.0f);
            std::size_t const count = GetFighters(me->GetMap(), place, WellRadius + 4.0f).size();
            if (count < fewest)
            {
                fewest = count;
                best = place;
            }
        }

        return best;
    }

    // The cast has laid the well on the ground, where it burns. The zone counts how long somebody stands in it.
    void OpenWell()
    {
        _hasWell = true;
        AddZone(_wellPlace, WellRadius, 60min, 0, ZONE_WELL, [this](Creature* /*mark*/, Player* player)
        {
            if (++_inWell[player->GetGUID()] % WellSoulTime == 0)
                TakeSoul(player, true);
        });
    }

    void SiphonSouls()
    {
        if (!_hasWell)
            return;

        DoCastSelf(SPELL_SOUL_SIPHON_CAST, true);
        for (Player* player : PickVictims(me, _radius, OnePer(me->GetMap(), 5, 2, 4), SPELL_SOUL_SIPHON))
        {
            Position const place = player->GetPosition();
            me->CastSpell(player, SPELL_SOUL_SIPHON, true);
            if (AuraEffect* absorb = player->GetAuraEffect(SpellFor(me, SPELL_SOUL_SIPHON), EFFECT_1))
                absorb->SetAmount(LegionAmount(SiphonAbsorb));
            if (CountAlive(NPC_DARK_SOUL) < MaxSouls)
                SendSoul(place);
            else
                BurstSoul();
        }
    }

    // It floats from the player into the well and stays there.
    void SendSoul(Position const& place)
    {
        Creature* soul = me->SummonCreature(NPC_DARK_SOUL, place);
        if (!soul)
            return;

        MakeProp(soul);
        if (!HasAuraFor(soul, SPELL_DARK_SOUL))
            ShowLook(soul, SPELL_DARK_SOUL);
        soul->SetDisableGravity(true);
        Position goal = PointFrom(_wellPlace, frand(2.0f, WellRadius - 4.0f), RandomAngle());
        goal.m_positionZ += 2.0f;
        FlyTo(soul, goal, soul->GetSpeed(MOVE_RUN));
    }

    void TakeSoul(Player* player, bool isCorroding)
    {
        Position place;
        bool isTaken = false;
        ForEachSummon(NPC_DARK_SOUL, [&place, &isTaken](Creature* soul)
        {
            if (isTaken)
                return;

            isTaken = true;
            place = soul->GetPosition();
            soul->DespawnOrUnsummon();
        });
        if (!isTaken)
            return;

        if (Creature* sender = PlaceMark(me, place, 3s, 0))
            sender->CastSpell(player, SPELL_SOUL_CORROSION_MISSILE, true);
        if (isCorroding)
            Corrode(player);
        for (Player* hurt : GetFighters(me->GetMap(), player->GetPosition(), 5.0f))
            Strike(me, hurt, SPELL_SOUL_EXPULSION, 3);
    }

    void Corrode(Player* player)
    {
        Aura* corrosion = me->AddAura(SpellFor(me, SPELL_SOUL_CORROSION), player);
        if (!corrosion || IsHeroic())
            return;

        corrosion->SetMaxDuration(CorrosionTime);
        corrosion->SetDuration(CorrosionTime);
    }

    void TendWell()
    {
        ++_wellSeconds;
        if (_hasWell && _wellSeconds % BotSoulTime == 0 && IsMostlyBots(me->GetMap()))
            if (Player* bot = PickFighter(me->GetMap(), _center, _radius,
                [](Player* player) { return IsBot(player) && !IsTank(player); }))
                TakeSoul(bot, false);

        if (!_isWavering && me->HealthBelowPct(WaveringPct))
        {
            _isWavering = true;
            ForEachSummon(NPC_KHADGAR, [](Creature* khadgar)
            {
                DCPandaria::SayIfText(khadgar, SAY_KHADGAR_WAVERS);
            });
        }
    }

    // ---- the third phase -------------------------------------------------------------------------------------------
    // Two blows on everybody, then every soul in the well bursts.
    void Harvest()
    {
        scheduler.Schedule(2s, [this](TaskContext context)
        {
            ShowAt(me, _hasWell ? _wellPlace : me->GetPosition(), SPELL_BLACK_HARVEST_HIT);
            for (Player* player : Fighters())
                Blow(me, player, SPELL_BLACK_HARVEST_HIT, 10);

            if (!context.GetRepeatCounter())
            {
                context.Repeat(2s);
                return;
            }

            Milliseconds delay = 500ms;
            ForEachSummon(NPC_DARK_SOUL, [this, &delay](Creature* soul)
            {
                scheduler.Schedule(delay, [this, guid = soul->GetGUID()](TaskContext /*next*/)
                {
                    // Somebody may have carried it out in the meantime.
                    Creature* left = me->GetMap()->GetCreature(guid);
                    if (!left)
                        return;

                    left->DespawnOrUnsummon();
                    BurstSoul();
                });
                delay += 500ms;
            });
        });
    }

    void BurstSoul()
    {
        ShowAt(me, _wellPlace, SPELL_BLACK_HARVEST_SOUL);
        for (Player* player : Fighters())
            Blow(me, player, SPELL_BLACK_HARVEST_SOUL, 4);
    }

    void IgnitePlayers()
    {
        // One and two by turns, on heroic one, two and three.
        uint32 const count = _ignitions++ % (IsHeroic() ? 3 : 2) + 1;
        for (Player* player : PickVictims(me, _radius, count, SPELL_FLAMES_WARNING))
        {
            HoldAura(me, player, SPELL_FLAMES_WARNING, 3s);
            scheduler.Schedule(3s, [this, guid = player->GetGUID()](TaskContext context)
            {
                if (Burn(guid, context.GetRepeatCounter()))
                    context.Repeat(1s);
            });
        }
    }

    // False when it is over: three seconds after the warning.
    bool Burn(ObjectGuid const& guid, uint32 second)
    {
        Player* player = ObjectAccessor::GetPlayer(*me, guid);
        if (!player || !player->IsAlive() || !player->IsWithinDist2d(&_center, _radius))
            return false;

        if (!second)
        {
            HoldAura(me, player, SPELL_FLAMES_BURNING, 3s);
            return true;
        }

        bool const isLast = second >= 3;
        Position const place = player->GetPosition();
        ShowAt(me, place, SPELL_FLAMES_SPREAD);
        for (Player* other : GetFighters(me->GetMap(), place, FlamesRadius))
            if (other->GetGUID() != guid)
                Blow(me, other, SPELL_FLAMES_SPREAD, 6);

        // A bot does not carry the fire away from the others.
        if (!IsBot(player))
            DropEmber(place);
        else if (isLast)
            DropEmber(GroundPoint(me, Middle, frand(RimStart, RimEnd), Middle.GetAngle(&place)));

        Strike(me, player, SPELL_FLAMES_SELF, 4);
        return !isLast;
    }

    void DropEmber(Position const& place)
    {
        if (_embers >= MaxEmbers)
            return;

        ++_embers;
        ShowAt(me, place, SPELL_FLAMES_EMBER);
    }

    void HitWithStorm()
    {
        StormStep const& step = StormSteps[_stormStep];
        for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), step.Radius))
            Blow(me, player, step.Spell, step.BotPct);

        if (std::size_t(_stormStep) + 1 < std::size(StormSteps))
        {
            ++_stormStep;
            // Before anything else can be cast
            scheduler.Schedule(1ms, [this](TaskContext /*context*/) { DoCastSelf(StormSteps[_stormStep].Spell); });
            return;
        }

        // It blows the fires out.
        _stormStep = 0;
        _embers = 0;
        HideLook(me, SPELL_FLAMES_EMBER);
    }

    AimedCast _efflux;
    std::vector<Bond> _bonds;
    std::map<ObjectGuid, uint32> _inWell;       // seconds somebody has stood in the well
    Position _wellPlace = Middle;
    uint32 _watchTimer = 0;
    uint32 _wellSeconds = 0;
    uint32 _embers = 0;         // burning places since the last storm
    uint32 _ignitions = 0;
    int32 _energy = 0;
    uint8 _phase = PHASE_NONE;
    uint8 _called = 0;          // how often the Hand has been cast
    uint8 _landed = 0;          // how many it has brought
    uint8 _hellfires = 0;
    uint8 _effluxes = 0;
    uint8 _bindings = 0;
    uint8 _eyes = 0;
    uint8 _siphons = 0;
    uint8 _flames = 0;
    uint8 _harvests = 0;
    uint8 _storms = 0;
    uint8 _stormStep = 0;
    bool _isChanging = false;   // between two phases
    bool _hasWell = false;
    bool _hasSpoken = false;
    bool _isWavering = false;
    bool _isEnraged = false;
};

namespace
{
// What his demons have in common.
struct GuldanDemonAI : public NightholdAddAI
{
    GuldanDemonAI(Creature* creature, uint32 arrivalSpell) : NightholdAddAI(creature), _arrivalSpell(arrivalSpell) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(_arrivalSpell, true);
    }

protected:
    // Props are summons of his, so that they go with the fight.
    Creature* Guldan() const { return FindCreature(instance, DATA_GULDAN); }

    // A warning on the ground, then the picture of the spell and the blow on whoever stands there.
    void StrikePlace(Position const& place, Milliseconds delay, uint32 spellId, float radius, int32 botHealthPct)
    {
        PlaceMark(me, place, delay, VISUAL_DARK_ZONE);
        me->m_Events.AddEventAtOffset([this, place, spellId, radius, botHealthPct]()
        {
            ShowAt(me, place, spellId);
            for (Player* player : GetFighters(me->GetMap(), place, radius))
                Blow(me, player, spellId, botHealthPct);
        }, delay);
    }

private:
    uint32 const _arrivalSpell;
};
}

// 104537 - Fel Lord Kuraz'mal
struct npc_guldan_kurazmal : public GuldanDemonAI
{
    npc_guldan_kurazmal(Creature* creature) : GuldanDemonAI(creature, SPELL_ARRIVAL_KURAZMAL) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.RescheduleEvent(EVENT_SHATTER_ESSENCE, 19s);
        if (IsHeroic())
            events.RescheduleEvent(EVENT_FEL_OBELISK, 23s);
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        if (spell->Id != SpellFor(me, SPELL_SHATTER_ESSENCE))
            return;

        Unit* target = ObjectAccessor::GetUnit(*me, _shattered);
        if (target && me->IsWithinDist2d(target, ShatterReach))
            StrikeFor(me, target, SPELL_SHATTER_ESSENCE,
                target->CountPctFromMaxHealth(IsBot(target) ? 35 : IsHeroic() ? 55 : 45));
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_SHATTER_ESSENCE:
                events.Repeat(40s);
                if (Unit* victim = me->GetVictim())
                {
                    _shattered = victim->GetGUID();
                    DCPandaria::SayIfText(me, EMOTE_SHATTER_ESSENCE);
                    DoCast(victim, SPELL_SHATTER_ESSENCE);
                }
                break;
            case EVENT_FEL_OBELISK:
                events.Repeat(23s);
                for (Player* player : PickVictims(me, ArenaRadius, OnePer(me->GetMap(), 8, 1, 3)))
                    RaiseObelisk(player->GetPosition());
                break;
            default:
                break;
        }
    }

private:
    static constexpr float ShatterReach = 10.0f;

    void RaiseObelisk(Position const& place)
    {
        PlaceMark(me, place, 2s, VISUAL_DARK_ZONE);
        me->m_Events.AddEventAtOffset([this, place]()
        {
            Creature* guldan = Guldan();
            Creature* obelisk = guldan ? guldan->SummonCreature(NPC_FEL_OBELISK, place, TEMPSUMMON_TIMED_DESPAWN,
                4 * IN_MILLISECONDS) : nullptr;
            if (obelisk)
            {
                MakeProp(obelisk);
                ShowLook(obelisk, SPELL_FEL_OBELISK_LOOK);
            }

            for (Player* player : GetFighters(me->GetMap(), place, 5.0f))
            {
                Strike(me, player, SPELL_FEL_OBELISK_HIT, 20);
                if (!IsBot(player) && player->IsAlive())
                    HoldAura(me, player, SPELL_FEL_OBELISK_IMPALE, 4s);
            }
        }, 2s);
    }

    ObjectGuid _shattered;
};

// 104536 - Inquisitor Vethriz
struct npc_guldan_vethriz : public GuldanDemonAI
{
    npc_guldan_vethriz(Creature* creature) : GuldanDemonAI(creature, SPELL_ARRIVAL_VETHRIZ)
    {
        me->SetCombatMovement(false);
    }

    void Reset() override
    {
        GuldanDemonAI::Reset();
        _energy = 0;
        _blasts = 0;
        SetEnergy(me, 0);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.RescheduleEvent(EVENT_DARK_BLAST, 3s);
        events.RescheduleEvent(EVENT_GAZE, 15s);
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        if (spell->Id == SpellFor(me, SPELL_GAZE_OF_VETHRIZ))
            SummonGazes();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_DARK_BLAST:
                events.Repeat(3s);
                // Three to five a second in Legion, also while he casts
                _energy += urand(9, 15);
                SetEnergy(me, _energy);
                if (_energy >= 100)
                    Blink();
                else
                    Blast();
                break;
            case EVENT_GAZE:
                events.Repeat(30s);
                DoCastSelf(SPELL_GAZE_OF_VETHRIZ);
                break;
            default:
                break;
        }
    }

private:
    void Blast()
    {
        for (Player* player : PickVictims(me, 60.0f, 1))
        {
            // On heroic every sixth cast drains.
            bool const isDrain = IsHeroic() && ++_blasts % 6 == 0;
            DoCast(player, isDrain ? SPELL_DRAIN : SPELL_DARK_BLAST);
        }
    }

    void Blink()
    {
        _energy = 0;
        SetEnergy(me, 0);
        Position const place = RandomPlace(me);
        DoCastSelf(SPELL_SHADOWBLINK, true);
        me->NearTeleportTo(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), me->GetOrientation());
    }

    void SummonGazes()
    {
        Creature* guldan = Guldan();
        if (!guldan)
            return;

        for (uint8 gaze = 0; gaze < 2; ++gaze)
        {
            Position place = RandomPlace(me);
            place.SetOrientation(RandomAngle());
            guldan->SummonCreature(NPC_GAZE_OF_VETHRIZ, place, TEMPSUMMON_TIMED_DESPAWN, 22 * IN_MILLISECONDS);
        }
    }

    int32 _energy = 0;
    uint32 _blasts = 0;
};

// 106986 - Gaze of Vethriz: an eye whose beam turns round once
struct npc_guldan_gaze : public NightholdAddAI
{
    npc_guldan_gaze(Creature* creature) : NightholdAddAI(creature) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        MakeProp(me);
        ShowLook(me, SPELL_GAZE_BEAM);
        _step = urand(0, 1) ? GazeStep : -GazeStep;
    }

    void UpdateAI(uint32 diff) override
    {
        _timer += diff;
        if (_timer < IN_MILLISECONDS)
            return;

        _timer = 0;
        Creature* guldan = FindCreature(instance, DATA_GULDAN);
        if (++_seconds <= GazeRest || !guldan || !guldan->IsAlive())
            return;

        // Everybody the beam passes on its way to the next direction
        float const angle = me->GetOrientation();
        for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), GazeLength))
            if (IsInCone(me->GetPosition(), angle + _step / 2.0f, GazeStep, GazeLength, player->GetPosition()))
                Strike(guldan, player, SPELL_GAZE_HIT, 5);

        FaceNow(me, Position::NormalizeOrientation(angle + _step));
    }

private:
    static constexpr float GazeLength = 15.0f;
    static constexpr float GazeStep = 0.314f;       // round in twenty seconds
    static constexpr uint32 GazeRest = 2;           // seconds before it moves

    float _step = GazeStep;
    uint32 _timer = 0;
    uint32 _seconds = 0;
};

// 104534 - D'zorykx the Trapper
struct npc_guldan_dzorykx : public GuldanDemonAI
{
    npc_guldan_dzorykx(Creature* creature) : GuldanDemonAI(creature, SPELL_ARRIVAL_DZORYKX) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.RescheduleEvent(EVENT_SOUL_VORTEX, 15s);
        if (IsHeroic())
            events.RescheduleEvent(EVENT_ANGUISHED_SPIRITS, 8s);
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        if (spell->Id == SpellFor(me, SPELL_SOUL_VORTEX))
            OpenVortex();
        else if (spell->Id == SpellFor(me, SPELL_ANGUISHED_SPIRITS))
            for (Player* player : PickVictims(me, ArenaRadius, 2))
                StrikePlace(player->GetPosition(), 1500ms, SPELL_ANGUISHED_SPIRITS_HIT, 5.0f, 15);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_SOUL_VORTEX:
                events.Repeat(25s);
                if (Player* target = PickFarFighter(me, Middle, ArenaRadius))
                {
                    _vortexPlace = target->GetPosition();
                    PlaceMark(me, _vortexPlace, 3s, VISUAL_DARK_ZONE);
                    DoCast(target, SPELL_SOUL_VORTEX);
                }
                break;
            case EVENT_ANGUISHED_SPIRITS:
                events.Repeat(26s);
                DoCastSelf(SPELL_ANGUISHED_SPIRITS);
                break;
            default:
                break;
        }
    }

private:
    static constexpr float CageRadius = 6.0f;
    static constexpr uint32 VortexTime = 6;         // seconds

    // The cage hurts everybody a little and tears the souls of those who stay beside it.
    void OpenVortex()
    {
        ShowAt(me, _vortexPlace, SPELL_SOUL_VORTEX_MISSILE);
        ShowAt(me, _vortexPlace, SPELL_SOUL_VORTEX_CAGE);
        for (uint32 second = 1; second <= VortexTime; ++second)
            me->m_Events.AddEventAtOffset([this, second]()
            {
                if (!me->IsAlive())
                    return;

                for (Player* player : GetFighters(me->GetMap(), Middle, ArenaRadius))
                    Strike(me, player, SPELL_SOUL_VORTEX_HIT, 2);
                if (second % 2)
                    return;

                for (Player* player : GetFighters(me->GetMap(), _vortexPlace, CageRadius))
                    if (!IsBot(player) || (!IsTank(player) && !HasAuraFor(player, SPELL_TORN_SOUL)))
                        me->AddAura(SpellFor(me, SPELL_TORN_SOUL), player);
            }, Seconds(second));
    }

    Position _vortexPlace;
};

// 105295, 107232, 107233 - Azagrim, Beltheris and Dalvengyr
struct npc_guldan_dreadlord : public GuldanDemonAI
{
    npc_guldan_dreadlord(Creature* creature) : GuldanDemonAI(creature, SPELL_ARRIVAL_DREADLORD) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.RescheduleEvent(EVENT_CARRION_WAVE, 6s);
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        if (spell->Id != SpellFor(me, SPELL_CARRION_WAVE))
            return;

        // The sleep comes with the picture.
        ShowAt(me, _wavePlace, SPELL_CARRION_WAVE_HIT);
        for (Player* player : GetFighters(me->GetMap(), _wavePlace, 5.0f))
            Blow(me, player, SPELL_CARRION_WAVE_HIT, 20);
    }

    // Who takes the wave from him makes him angry.
    void OnSpellFailed(SpellInfo const* spell) override
    {
        if (spell->Id != SpellFor(me, SPELL_CARRION_WAVE) || !me->IsAlive() || !me->IsInCombat())
            return;

        Aura const* fervor = GetAuraFor(me, SPELL_FERVOR);
        if (!fervor || fervor->GetStackAmount() < MaxFervor)
            DoCastSelf(SPELL_FERVOR, true);
    }

    void ExecuteEvent(uint32 /*eventId*/) override
    {
        events.Repeat(8s, 10s);
        for (Player* player : PickVictims(me, ArenaRadius, 1))
        {
            _wavePlace = player->GetPosition();
            PlaceMark(me, _wavePlace, 2500ms, VISUAL_DARK_ZONE);
            DoCast(player, SPELL_CARRION_WAVE);
        }
    }

private:
    static constexpr uint8 MaxFervor = 4;

    Position _wavePlace;
};

// 105630, 106545 - Eye of Gul'dan, Empowered Eye of Gul'dan
struct npc_guldan_eye : public NightholdAddAI
{
    npc_guldan_eye(Creature* creature) : NightholdAddAI(creature),
        _isEmpowered(creature->GetEntry() == NPC_EMPOWERED_EYE_OF_GULDAN)
    {
        // The empowered one rolls after whoever it hates most.
        me->SetCombatMovement(_isEmpowered);
        MakeSteadfast(me);
    }

    void Reset() override
    {
        NightholdAddAI::Reset();
        _energy = 0;
        _beat = 0;
        _targets.clear();
        SetEnergy(me, 0);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_EYE_SPAWN, true);
        ShowLook(me, _isEmpowered ? SPELL_EYE_LOOK_EMPOWERED : SPELL_EYE_LOOK);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.RescheduleEvent(EVENT_EYE_BEAT, 2s);
    }

    void JustDied(Unit* /*killer*/) override
    {
        SetBeam(me, ObjectGuid::Empty, 0);
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        if (spell->Id == SpellFor(me, SPELL_DUPLICATE))
            if (Creature* guldan = FindCreature(instance, DATA_GULDAN))
                guldan->AI()->SetGUID(me->GetGUID(), DATA_DUPLICATE);
    }

    // Once a second: one second of aiming, then the beam for seven.
    void ExecuteEvent(uint32 /*eventId*/) override
    {
        events.Repeat(1s);
        _energy = std::min<int32>(_energy + urand(2, 3), 100);
        SetEnergy(me, _energy);
        if (_energy >= 100)
        {
            _energy = 0;
            _beat = 0;
            SetBeam(me, ObjectGuid::Empty, 0);
            DoCastSelf(SPELL_DUPLICATE);
            return;
        }

        if (!_beat)
            Aim();
        else
            Burn();
        _beat = (_beat + 1) % BeatCount;
    }

private:
    static constexpr uint8 BeatCount = 8;
    static constexpr float BurnRadius = 8.0f;

    void Aim()
    {
        _targets.clear();
        ++_rounds;
        for (Player* player : PickVictims(me, ArenaRadius, _isEmpowered ? OnePer(me->GetMap(), 5, 2, 4) : 1))
        {
            _targets.push_back(player->GetGUID());
            HoldAura(me, player, SPELL_EYE_TARGET, Seconds(BeatCount));
            if (!IsBot(player))
                DCPandaria::SayIfText(me, WHISPER_EYE, player);
        }

        if (_targets.empty())
            SetBeam(me, ObjectGuid::Empty, 0);
        else
            SetBeam(me, _targets.front(), VISUAL_BEAM);
    }

    void Burn()
    {
        uint32 const spellId = _isEmpowered ? SPELL_EYE_HIT_EMPOWERED : SPELL_EYE_HIT;
        float const factor = 1.0f + 0.05f * float(_rounds - 1);
        // Nobody is hit twice in a second by the same eye.
        GuidSet hit;
        for (ObjectGuid const& guid : _targets)
        {
            Player* target = ObjectAccessor::GetPlayer(*me, guid);
            if (!target || !target->IsAlive() || !target->IsWithinDist2d(me, 2.0f * ArenaRadius))
                continue;

            Position const place = target->GetPosition();
            ShowAt(me, place, spellId);
            for (Player* player : GetFighters(me->GetMap(), place, BurnRadius))
                if (hit.insert(player->GetGUID()).second)
                    Blow(me, player, spellId, 2, factor);
        }
    }

    bool const _isEmpowered;
    GuidVector _targets;
    int32 _energy = 0;
    uint32 _rounds = 0;
    uint8 _beat = 0;
};

void AddSC_dc_boss_guldan()
{
    RegisterNightholdCreatureAI(boss_guldan);
    RegisterNightholdCreatureAI(npc_guldan_kurazmal);
    RegisterNightholdCreatureAI(npc_guldan_vethriz);
    RegisterNightholdCreatureAI(npc_guldan_gaze);
    RegisterNightholdCreatureAI(npc_guldan_dzorykx);
    RegisterNightholdCreatureAI(npc_guldan_dreadlord);
    RegisterNightholdCreatureAI(npc_guldan_eye);
}
