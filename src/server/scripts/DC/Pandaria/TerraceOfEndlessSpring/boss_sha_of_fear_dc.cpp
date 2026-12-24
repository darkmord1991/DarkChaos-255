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
 * Terrace of Endless Spring: Sha of Fear.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/TerraceOfEndlessSpring/boss_sha_of_fear.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   boss_sha_of_fear                   creature 60999
 *   npc_dread_spawn                    creature 61003
 *   npc_terror_spawn                   creature 61034
 *   npc_sha_of_fear_bowman             creatures 61038, 61042, 61046
 *   npc_sha_globe                      creature 65691
 *   npc_tes_return_to_terrace          creature 65736
 *   spell_tes_breath_of_fear           119414
 *   spell_tes_breath_of_fear_fear      125786
 *   spell_tes_death_blossom            119887
 *   spell_tes_sha_spine                120438
 *   spell_tes_step_aside               119086, 120458, 120521, 120672
 *
 * The fight: he stands on the terrace. Whoever stands in the light before him becomes its champion and keeps the Breath
 * of Fear off everybody behind. Now and then he throws some players to one of three shrines, where a corrupted bowman
 * waits. On heroic he takes the raid into the Dread Expanse at 66 %: there one player carries the light, and the Dread
 * Spawns hunt whoever has it.
 *
 * DC deltas vs LoA:
 *   * All clocks are the script's; the energy bar only shows the next Breath or Submerge.
 *   * Bots do not look for the light. A bot who tanks him counts as its champion wherever he stands, and the Breath
 *     takes a third from a bot outside the light and does not scare him.
 *   * The players thrown to a shrine lie in the Sha's cloud for three seconds and are set down there; LoA flies them on
 *     a path, which would work against the player's own client here. He needs six fighters for it, and the last healer
 *     stays on the terrace.
 *   * A bowman whose victims are all dead leaves, so his shrine is free again. Bots take the Sha Globes near them after
 *     four seconds and walk back into the light by themselves.
 *   * The carrier's light goes on by itself if he dies or leaves, and also if he is a bot and a Dread Spawn comes close
 *     or a player huddles in terror. It takes the terror off whoever gets it.
 *   * What one has to walk out of takes at most a part of a bot's health; Huddle in Terror and Naked and Afraid are
 *     shorter on bots.
 *   * If he dies in the Dread Expanse a light stands there that brings the players back. After a wipe the script does.
 */

#include "Creature.h"
#include "InstanceScript.h"
#include "ObjectAccessor.h"
#include "PassiveAI.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "terrace_of_endless_spring_dc.h"
#include <array>
#include <utility>

using namespace TerraceOfEndlessSpring;

namespace
{
enum ShaOfFearSpells
{
    // On the terrace
    SPELL_CHAMPION_OF_LIGHT         = 117866,
    SPELL_WALL_OF_LIGHT             = 117999,
    SPELL_BREATH_OF_FEAR            = 119414,
    SPELL_BREATH_OF_FEAR_FEAR       = 125786,
    SPELL_EERIE_SKULL               = 119519,
    SPELL_REACHING_ATTACK           = 119775,
    SPELL_CONJURE_TERROR_SPAWN      = 119312,
    SPELL_OMINOUS_CACKLE            = 119593,
    SPELL_OMINOUS_CACKLE_CLOUD      = 129147,

    // Both
    SPELL_THRASH                    = 131996,
    SPELL_THRASH_ATTACKS            = 131994,

    // In the Dread Expanse
    SPELL_DREAD_THRASH              = 132007,
    SPELL_DREAD_THRASH_ATTACKS      = 132000,
    SPELL_HEROIC_TRANSITION         = 120193,
    SPELL_FADING_LIGHT              = 129378,
    SPELL_CARRIED_LIGHT             = 120268,
    SPELL_SUBMERGE                  = 120455,
    SPELL_EMERGE                    = 120458,
    SPELL_HUDDLE_IN_TERROR          = 120629,
    SPELL_WATERSPOUT                = 120519,
    SPELL_WATERSPOUT_DAMAGE         = 120521,
    SPELL_WATERSPOUT_MARKER         = 120556,
    SPELL_IMPLACABLE_STRIKE         = 120672,
    SPELL_NAKED_AND_AFRAID          = 120669,

    // Terror Spawn
    SPELL_DARK_BULWARK              = 119083,
    SPELL_PENETRATING_BOLT          = 129075,
    SPELL_PENETRATING_BOLT_MISSILE  = 129077,
    SPELL_PENETRATING_BOLT_STACKS   = 119086,

    // Dread Spawn
    SPELL_SHA_SPINE                 = 120438,
    SPELL_GATHERING_SPEED           = 128419,
    SPELL_ETERNAL_DARKNESS          = 120394,

    // Bowmen
    SPELL_SHOOT                     = 119862,
    SPELL_DREAD_SPRAY_CHANNEL       = 120047,
    SPELL_DREAD_SPRAY               = 119983,
    SPELL_DREAD_SPRAY_FEAR          = 119985,
    SPELL_DEATH_BLOSSOM             = 119888,
    SPELL_SHA_GLOBE_HEAL            = 129190,
    SPELL_SHA_GLOBE_TAKEN           = 129189,

    // Return to the Terrace
    SPELL_FEARLESS                  = 118977,
    SPELL_FEARLESS_TELEPORT         = 119841
};

enum ShaOfFearEvents
{
    // On the terrace
    EVENT_CHECK_MELEE = 1,
    EVENT_EERIE_SKULL,
    EVENT_TERROR_SPAWNS,
    EVENT_OMINOUS_CACKLE,
    EVENT_CACKLE_LAND,

    // The way into the Dread Expanse
    EVENT_EXPANSE_TELEPORT,
    EVENT_EXPANSE_BEGIN,

    // In the Dread Expanse
    EVENT_HUDDLE_IN_TERROR,
    EVENT_WATERSPOUT,
    EVENT_WATERSPOUT_BURST,
    EVENT_IMPLACABLE_STRIKE,
    EVENT_NAKED_AND_AFRAID,
    EVENT_DREAD_SPAWNS,
    EVENT_EMERGE,
    EVENT_SURFACE,

    // Helpers
    EVENT_BOLT,
    EVENT_HUNT,
    EVENT_SPEED,
    EVENT_SHOOT,
    EVENT_DREAD_SPRAY,
    EVENT_DREAD_SPRAY_TICK,
    EVENT_DREAD_SPRAY_END,
    EVENT_DEATH_BLOSSOM,
    EVENT_LONELY
};

enum ShaOfFearTexts
{
    SAY_INTRO       = 0,
    SAY_AGGRO       = 1,
    SAY_BREATH      = 2,
    SAY_SLAY        = 3,
    SAY_PHASE_2     = 4,
    SAY_SUBMERGE    = 5,
    SAY_HUDDLE      = 6
};

enum class ShaPhase
{
    Waiting,        // until Lei Shi has come to the terrace
    Terrace,
    Transition,
    Expanse
};

struct Shrine
{
    uint32 bowman;
    Position post;
    Position landing;
};

std::array<Shrine, 3> const Shrines =
{{
    { NPC_YANG_GUOSHI, { -1214.795f, -2824.823f, 41.243f, 3.507f }, { -1237.62f, -2833.73f, 41.27f, 0.37f } },
    { NPC_CHENG_KANG,  { -1075.198f, -2577.711f, 15.828f, 1.725f }, { -1079.12f, -2553.06f, 15.88f, 4.87f } },
    { NPC_JINLUN_KUN,  { -832.0764f, -2745.405f, 31.678f, 0.158f }, { -807.401f, -2741.74f, 31.71f, 3.29f } }
}};

std::array<Position, 4> const TerrorSpawnPlaces =
{{
    { -1052.588f, -2788.164f, 38.268f, 0.0f },
    {  -983.455f, -2787.942f, 38.269f, 0.0f },
    {  -989.686f, -2772.245f, 38.303f, 0.0f },
    { -1046.274f, -2772.215f, 38.303f, 0.0f }
}};

// Its orientation points away from him: the wall of light is the 60 degree arc behind the champion.
Position const LightPos    = { -1017.835f, -2771.984f, 38.654f, 4.718f };
Position const DreadCenter = { -1738.82f, -3817.69f, -279.50f, 6.25f };

float const CombatReach = 32.0f;
float const TerraceRadius = 90.0f;
float const ShrineRadius = 60.0f;
float const ExpanseRadius = 300.0f;

uint32 const DisplayInvisible = 11686;
uint32 const BerserkTime = 900000;
uint32 const BreathTime = 33000;
uint32 const SubmergeTime = 50000;
uint32 const IntroTimeout = 120000;

bool IsSheltered(Unit const* unit)
{
    return unit->HasAura(SPELL_WALL_OF_LIGHT) || unit->HasAura(SPELL_CHAMPION_OF_LIGHT);
}

// The player who carries the light in the Dread Expanse.
Player* FindLight(Creature const* creature)
{
    for (auto const& ref : creature->GetMap()->GetPlayers())
        if (Player* player = ref.GetSource())
            if (player->IsAlive() && player->HasAura(SPELL_CARRIED_LIGHT))
                return player;

    return nullptr;
}

void SendToTerrace(Player* player)
{
    player->NearTeleportTo(TerraceArrival.GetPositionX(), TerraceArrival.GetPositionY(),
        TerraceArrival.GetPositionZ(), TerraceArrival.GetOrientation());
}
}

// 60999 - Sha of Fear
struct boss_sha_of_fear : public BossAI
{
    boss_sha_of_fear(Creature* creature) : BossAI(creature, DATA_SHA_OF_FEAR) { }

    void InitializeAI() override
    {
        DCPandariaTES::MakeProp(me);
        BossAI::InitializeAI();
        // Lei Shi led the raid here before the instance was loaded.
        if (instance->IsBossDone(DATA_LEI_SHI))
            Appear();
    }

    void Reset() override
    {
        BossAI::Reset();
        me->SetCombatMovement(false);
        me->setPowerType(POWER_ENERGY);
        me->SetMaxPower(POWER_ENERGY, 100);
        me->SetPower(POWER_ENERGY, 0);
        if (_phase != ShaPhase::Waiting)
            Appear();

        _under = false;
        _berserk = false;
        _fightTime = 0;
        _energyTime = 0;
        _checkTimer = 0;
        _lightTimer = 0;
        _lightPassTimer = 0;
        _swings = 0;
        _thrashes = 0;
        _dives = 0;
        _champion.Clear();
        _light.Clear();
        _passengers.clear();
        _abilities.clear();
        _spouts.clear();
        _bowmen.fill(ObjectGuid::Empty);
    }

    uint32 GetData(uint32 type) const override
    {
        if (type != DATA_PHASE)
            return 0;

        return _phase == ShaPhase::Transition || _phase == ShaPhase::Expanse ? 2 : 1;
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_SHA_APPEAR || _phase != ShaPhase::Waiting)
            return;

        Talk(SAY_INTRO);
        Appear();
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        if (instance->GetBossState(DATA_SHA_OF_FEAR) != IN_PROGRESS)
            return;

        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        Talk(SAY_AGGRO);
        events.ScheduleEvent(EVENT_CHECK_MELEE, 3s);
        events.ScheduleEvent(EVENT_EERIE_SKULL, 5s);
        events.ScheduleEvent(EVENT_TERROR_SPAWNS, 30s);
        events.ScheduleEvent(EVENT_OMINOUS_CACKLE, 35s);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        // Between the two places he has nobody near him.
        if (_phase == ShaPhase::Transition)
            return;

        Leave();
        if (_phase == ShaPhase::Expanse)
        {
            Position const& home = me->GetHomePosition();
            me->NearTeleportTo(home.GetPositionX(), home.GetPositionY(), home.GetPositionZ(), home.GetOrientation());
            for (Player* player : DCPandariaTES::GetFighters(me->GetMap(), DreadCenter, ExpanseRadius))
                SendToTerrace(player);
        }

        BossAI::EnterEvadeMode(why);
    }

    void JustReachedHome() override
    {
        me->setActive(false);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            Talk(SAY_SLAY);
    }

    void JustDied(Unit* killer) override
    {
        Leave();
        BossAI::JustDied(killer);
        if (_phase == ShaPhase::Expanse)
            me->SummonCreature(NPC_RETURN_TO_TERRACE, DreadCenter, TEMPSUMMON_TIMED_DESPAWN,
                2 * HOUR * IN_MILLISECONDS);
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
        // The bowmen are the business of those who are with them.
        if (summon->GetEntry() != NPC_TERROR_SPAWN && summon->GetEntry() != NPC_DREAD_SPAWN)
            return;

        // The spell of a Terror Spawn flies for up to three seconds: he may be dead by then, or in the Dread Expanse.
        if (!me->IsAlive() || !me->IsEngaged() ||
            (summon->GetEntry() == NPC_TERROR_SPAWN && _phase != ShaPhase::Terrace))
        {
            summon->DespawnOrUnsummon(1ms);
            return;
        }

        DoZoneInCombat(summon);
    }

    void OnSpellCast(SpellInfo const* spellInfo) override
    {
        BossAI::OnSpellCast(spellInfo);

        if (spellInfo->Id == SPELL_SUBMERGE)
        {
            _under = true;
            DCPandariaTES::MakeProp(me);
            me->AttackStop();
            _dive.Reset();
            _dive.ScheduleEvent(EVENT_EMERGE, 1500ms);
        }
        else if (spellInfo->Id == DCPandariaTES::SpellFor(me, SPELL_EMERGE))
            _dive.RescheduleEvent(EVENT_SURFACE, 100ms);
    }

    void UpdateAI(uint32 diff) override
    {
        switch (_phase)
        {
            case ShaPhase::Waiting:
                // Lei Shi did not make it here.
                if (instance->IsBossDone(DATA_LEI_SHI))
                {
                    _introTimer += diff;
                    if (_introTimer >= IntroTimeout)
                        DoAction(ACTION_SHA_APPEAR);
                }
                return;
            case ShaPhase::Transition:
                events.Update(diff);
                while (uint32 const eventId = events.ExecuteEvent())
                    ExecuteEvent(eventId);
                return;
            default:
                break;
        }

        if (!_under && !UpdateVictim())
            return;

        if (IsOver(diff))
        {
            EnterEvadeMode(EVADE_REASON_NO_HOSTILES);
            return;
        }

        UpdateBerserk(diff);
        UpdateLightTimer(diff);
        if (_under)
        {
            _dive.Update(diff);
            while (uint32 const eventId = _dive.ExecuteEvent())
                ExecuteEvent(eventId);
            return;
        }

        events.Update(diff);
        _energyTime += diff;
        ShowEnergy();
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (_phase == ShaPhase::Terrace && IsHeroic() && me->HealthBelowPct(66))
        {
            StartTransition();
            return;
        }

        if (_energyTime >= GetEnergyTime())
        {
            _energyTime = 0;
            if (_phase == ShaPhase::Terrace)
                Breathe();
            else
                Submerge();
            return;
        }

        while (uint32 const eventId = events.ExecuteEvent())
        {
            ExecuteEvent(eventId);
            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        Strike();
    }

private:
    // Every change of the display sets the reach of the model again.
    void ShowBody()
    {
        me->SetDisplayId(me->GetNativeDisplayId());
        me->SetFloatValue(UNIT_FIELD_COMBATREACH, CombatReach);
    }

    // On the terrace, ready for a fight.
    void Appear()
    {
        _phase = ShaPhase::Terrace;
        ShowBody();
        me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
        me->SetReactState(REACT_AGGRESSIVE);
    }

    // The end of the fight, one way or the other.
    void Leave()
    {
        _dive.Reset();
        ClearPlayers();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    }

    void ClearPlayers()
    {
        for (uint32 spellId : { SPELL_CHAMPION_OF_LIGHT, SPELL_WALL_OF_LIGHT, SPELL_REACHING_ATTACK,
            SPELL_PENETRATING_BOLT_STACKS, SPELL_OMINOUS_CACKLE_CLOUD, SPELL_DREAD_SPRAY, SPELL_DREAD_SPRAY_FEAR,
            SPELL_CARRIED_LIGHT, SPELL_HUDDLE_IN_TERROR, SPELL_NAKED_AND_AFRAID })
            DCPandariaTES::RemoveAuraFromPlayers(me, spellId);
    }

    std::vector<Player*> GetArenaFighters() const
    {
        return _phase == ShaPhase::Expanse ? DCPandariaTES::GetFighters(me->GetMap(), DreadCenter, ExpanseRadius)
            : DCPandariaTES::GetFighters(me->GetMap(), LightPos, TerraceRadius);
    }

    // Every two seconds: nobody alive is left, neither here nor at the shrines.
    bool IsOver(uint32 diff)
    {
        _checkTimer += diff;
        if (_checkTimer < 2000)
            return false;

        _checkTimer = 0;
        if (!GetArenaFighters().empty() || !_passengers.empty())
            return false;

        return _phase == ShaPhase::Expanse || std::ranges::all_of(Shrines, [this](Shrine const& shrine)
        {
            return DCPandariaTES::IsWipe(me->GetMap(), shrine.post, ShrineRadius);
        });
    }

    void UpdateBerserk(uint32 diff)
    {
        _fightTime += diff;
        if (_fightTime < BerserkTime || _berserk)
            return;

        _berserk = true;
        DoCastSelf(SPELL_BERSERK, true);
    }

    uint32 GetEnergyTime() const
    {
        return _phase == ShaPhase::Terrace ? BreathTime : SubmergeTime;
    }

    void ShowEnergy()
    {
        uint32 const energy = std::min<uint32>(_energyTime / (GetEnergyTime() / 100), 100);
        if (me->GetPower(POWER_ENERGY) != energy)
            me->SetPower(POWER_ENERGY, energy);
    }

    // Three swings, then one that strikes more often. In the Dread Expanse every fourth of those is worse.
    void Strike()
    {
        Unit* victim = me->GetVictim();
        if (!victim || !me->isAttackReady() || !me->IsWithinMeleeRange(victim))
            return;

        DoMeleeAttackIfReady();
        ++_swings;
        bool const dread = _phase == ShaPhase::Expanse && _thrashes >= 3;
        if (_swings == 3)
            DoCastSelf(dread ? SPELL_DREAD_THRASH : SPELL_THRASH, true);
        else if (_swings >= 4)
        {
            _swings = 0;
            _thrashes = dread ? 0 : _thrashes + 1;
            me->RemoveAurasDueToSpell(dread ? SPELL_DREAD_THRASH : SPELL_THRASH);
            DoCastSelf(dread ? SPELL_DREAD_THRASH_ATTACKS : SPELL_THRASH_ATTACKS, true);
        }
    }

    // Twice a second: who stands in the light, or who carries it.
    void UpdateLightTimer(uint32 diff)
    {
        if (_lightPassTimer > diff)
            _lightPassTimer -= diff;
        else
            _lightPassTimer = 0;

        _lightTimer += diff;
        if (_lightTimer < 500)
            return;

        _lightTimer = 0;
        if (_phase == ShaPhase::Terrace)
            UpdateWallOfLight();
        else
            UpdateCarriedLight();
    }

    void UpdateWallOfLight()
    {
        std::vector<Player*> const fighters = GetArenaFighters();
        Player* champion = nullptr;
        for (Player* player : fighters)
            if (player->IsWithinDist2d(&LightPos, 3.0f) && (!champion || player->GetGUID() == _champion))
                champion = player;

        if (champion)
            me->GetThreatMgr().FixateTarget(champion);
        else
        {
            me->GetThreatMgr().ClearFixate();
            // A bot does not know the place. If he is the one who holds the Sha it counts as if he did.
            Unit* victim = me->GetVictim();
            if (victim && victim->IsAlive() && DCPandariaTES::IsBot(victim))
                champion = victim->ToPlayer();
        }

        ObjectGuid const championGuid = champion ? champion->GetGUID() : ObjectGuid::Empty;
        if (_champion && _champion != championGuid)
            if (Player* former = ObjectAccessor::GetPlayer(*me, _champion))
                former->RemoveAurasDueToSpell(SPELL_CHAMPION_OF_LIGHT);

        _champion = championGuid;
        for (Player* player : fighters)
        {
            if (player == champion)
                DCPandariaTES::HoldAura(me, player, SPELL_CHAMPION_OF_LIGHT, 1500ms);
            else if (champion && LightPos.HasInArc(float(M_PI) / 3.0f, player))
                DCPandariaTES::HoldAura(me, player, SPELL_WALL_OF_LIGHT, 1500ms);
            else
                player->RemoveAurasDueToSpell(SPELL_WALL_OF_LIGHT);
        }
    }

    void UpdateCarriedLight()
    {
        // A transfer that has just hit leaves two of them for a moment: the older one is the one we know.
        Player* carrier = nullptr;
        for (Player* player : GetArenaFighters())
            if (player->HasAura(SPELL_CARRIED_LIGHT) && (!carrier || carrier->GetGUID() == _light))
                carrier = player;

        if (!carrier)
            carrier = PassLight(nullptr);
        else if (carrier->GetGUID() == _light && DCPandariaTES::IsBot(carrier) && !_lightPassTimer
            && IsLightNeeded(carrier))
        {
            _lightPassTimer = 8000;
            carrier = PassLight(carrier);
        }

        if (!carrier || carrier->GetGUID() == _light)
            return;

        if (Player* former = ObjectAccessor::GetPlayer(*me, _light))
            former->RemoveAurasDueToSpell(SPELL_CARRIED_LIGHT);
        _light = carrier->GetGUID();
        DCPandariaTES::RemoveAuraFor(carrier, SPELL_HUDDLE_IN_TERROR);
    }

    // A Dread Spawn is close to the carrier, or a player waits for the light to free him.
    bool IsLightNeeded(Player* carrier) const
    {
        if (Creature* spawn = carrier->FindNearestCreature(NPC_DREAD_SPAWN, 15.0f))
            if (spawn->IsAlive())
                return true;

        return FindHuddled() != nullptr;
    }

    Player* FindHuddled() const
    {
        for (Player* player : GetArenaFighters())
            if (!DCPandariaTES::IsBot(player) && DCPandariaTES::HasAuraFor(player, SPELL_HUDDLE_IN_TERROR))
                return player;

        return nullptr;
    }

    // To a player in terror, else to a healer, else to anybody but the tank.
    Player* PassLight(Player* from)
    {
        Player* next = FindHuddled();
        if (!next)
        {
            std::vector<Player*> candidates = DCPandariaTES::PickVictims(me, ExpanseRadius, 40);
            std::erase(candidates, from);
            auto const healer = std::ranges::find_if(candidates, [](Player* player) { return player->HasHealSpec(); });
            if (healer != candidates.end() && !from)
                next = *healer;
            else if (!candidates.empty())
                next = candidates.front();
        }

        if (!next || next == from)
            return from;

        next->CastSpell(next, SPELL_CARRIED_LIGHT, true);
        return next;
    }

    void Breathe()
    {
        Talk(SAY_BREATH);
        me->SetFacingTo(me->GetAngle(&LightPos));
        DoCastSelf(SPELL_BREATH_OF_FEAR);
        DoCastSelf(SPELL_BREATH_OF_FEAR_FEAR, true);
    }

    void Submerge()
    {
        Talk(SAY_SUBMERGE);
        DoCastSelf(SPELL_SUBMERGE);
        ++_dives;
        _abilities.clear();
        for (uint32 eventId : { EVENT_HUDDLE_IN_TERROR, EVENT_WATERSPOUT, EVENT_IMPLACABLE_STRIKE })
            events.CancelEvent(eventId);
        ScheduleAbility();
        events.RescheduleEvent(EVENT_NAKED_AND_AFRAID, 8s);
        events.RescheduleEvent(EVENT_DREAD_SPAWNS, 6s);
    }

    // One after the other, ten seconds apart, in a new order after every dive.
    void ScheduleAbility()
    {
        if (_abilities.empty())
        {
            _abilities = { EVENT_HUDDLE_IN_TERROR, EVENT_WATERSPOUT, EVENT_IMPLACABLE_STRIKE };
            Acore::Containers::RandomShuffle(_abilities);
        }

        events.RescheduleEvent(_abilities.back(), 10s);
        _abilities.pop_back();
    }

    void StartTransition()
    {
        _phase = ShaPhase::Transition;
        events.Reset();
        summons.DespawnAll();
        _passengers.clear();
        _bowmen.fill(ObjectGuid::Empty);
        _champion.Clear();
        me->GetThreatMgr().ClearFixate();
        me->RemoveAurasDueToSpell(SPELL_THRASH);
        _swings = 0;
        ClearPlayers();
        DCPandariaTES::RemoveAuraFromPlayers(me, SPELL_LEIS_HOPE);

        Talk(SAY_PHASE_2);
        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        DoCastSelf(SPELL_HEROIC_TRANSITION, true);
        for (Player* player : DCPandariaTES::GetFighters(me->GetMap(), LightPos))
            DoCast(player, SPELL_FADING_LIGHT, true);
        events.ScheduleEvent(EVENT_EXPANSE_TELEPORT, 2500ms);
        events.ScheduleEvent(EVENT_EXPANSE_BEGIN, 6s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_CHECK_MELEE:
                // Nobody within his reach: he takes hold of somebody.
                if (Unit* victim = me->GetVictim())
                    if (!me->IsWithinMeleeRange(victim))
                        CastAtRandom(SPELL_REACHING_ATTACK);
                events.Repeat(1s);
                break;
            case EVENT_EERIE_SKULL:
                CastAtRandom(SPELL_EERIE_SKULL);
                events.Repeat(5s);
                break;
            case EVENT_TERROR_SPAWNS:
                SummonTerrorSpawns();
                events.Repeat(60s);
                break;
            case EVENT_OMINOUS_CACKLE:
                CackleOminously();
                events.Repeat(Is25ManRaid() ? 45s : 90s);
                break;
            case EVENT_CACKLE_LAND:
                LandPassengers();
                break;
            case EVENT_EXPANSE_TELEPORT:
                me->NearTeleportTo(DreadCenter.GetPositionX(), DreadCenter.GetPositionY(), DreadCenter.GetPositionZ(),
                    DreadCenter.GetOrientation());
                for (Player* player : DCPandariaTES::GetFighters(me->GetMap(), LightPos))
                {
                    Position const pos = DCPandariaTES::PointFrom(DreadCenter, frand(15.0f, 30.0f),
                        frand(0.0f, float(2 * M_PI)));
                    player->NearTeleportTo(pos.GetPositionX(), pos.GetPositionY(), pos.GetPositionZ() + 1.0f,
                        player->GetAngle(&DreadCenter));
                }
                break;
            case EVENT_EXPANSE_BEGIN:
                BeginExpanse();
                break;
            case EVENT_HUDDLE_IN_TERROR:
                Talk(SAY_HUDDLE);
                for (Player* player : DCPandariaTES::PickVictims(me, 200.0f, Is25ManRaid() ? 5 : 2,
                    SPELL_CARRIED_LIGHT))
                    DCPandariaTES::HoldAura(me, player, SPELL_HUDDLE_IN_TERROR,
                        DCPandariaTES::IsBot(player) ? 3s : 12s);
                ScheduleAbility();
                break;
            case EVENT_WATERSPOUT:
                DoCastSelf(SPELL_WATERSPOUT, true);
                _spoutWaves = 3;
                MarkSpouts();
                ScheduleAbility();
                break;
            case EVENT_WATERSPOUT_BURST:
                for (Position const& pos : _spouts)
                    me->CastSpell(pos.GetPositionX(), pos.GetPositionY(), pos.GetPositionZ(), SPELL_WATERSPOUT_DAMAGE,
                        true);
                if (--_spoutWaves)
                    MarkSpouts();
                break;
            case EVENT_IMPLACABLE_STRIKE:
                // He strikes where his victim stood when he began.
                if (Unit* victim = me->GetVictim())
                    me->SetFacingToObject(victim);
                DoCastSelf(SPELL_IMPLACABLE_STRIKE);
                ScheduleAbility();
                break;
            case EVENT_NAKED_AND_AFRAID:
                if (Unit* victim = me->GetVictim())
                {
                    DoCast(victim, SPELL_NAKED_AND_AFRAID);
                    // Bots do not take turns at tanking.
                    if (DCPandariaTES::IsBot(victim))
                        if (Aura* naked = DCPandariaTES::GetAuraFor(victim, SPELL_NAKED_AND_AFRAID))
                            naked->SetDuration(6 * IN_MILLISECONDS);
                }
                events.Repeat(31s);
                break;
            case EVENT_DREAD_SPAWNS:
                SummonDreadSpawns();
                break;
            case EVENT_EMERGE:
            {
                std::vector<Player*> const fighters = GetArenaFighters();
                me->RemoveAurasDueToSpell(SPELL_SUBMERGE);
                me->SetDisplayId(DisplayInvisible);
                if (!fighters.empty())
                {
                    Player const* prey = fighters[urand(0, fighters.size() - 1)];
                    me->NearTeleportTo(prey->GetPositionX(), prey->GetPositionY(), prey->GetPositionZ(),
                        me->GetOrientation());
                }
                DoCastSelf(SPELL_EMERGE);
                _dive.ScheduleEvent(EVENT_SURFACE, 7s);
                break;
            }
            case EVENT_SURFACE:
                _dive.Reset();
                _under = false;
                Surface();
                break;
            default:
                break;
        }
    }

    void CastAtRandom(uint32 spellId)
    {
        for (Player* player : DCPandariaTES::PickVictims(me, 80.0f, 1))
            DoCast(player, spellId);
    }

    // Two on the side of the light where fewer of them live.
    void SummonTerrorSpawns()
    {
        std::array<uint32, 2> living = { 0, 0 };
        for (ObjectGuid const& guid : summons)
        {
            Creature* summon = ObjectAccessor::GetCreature(*me, guid);
            if (!summon || !summon->IsAlive() || summon->GetEntry() != NPC_TERROR_SPAWN)
                continue;

            auto const place = std::ranges::min_element(TerrorSpawnPlaces, {}, [summon](Position const& spot)
            {
                return summon->GetHomePosition().GetExactDist2dSq(spot);
            });
            ++living[std::distance(TerrorSpawnPlaces.begin(), place) / 2];
        }

        uint8 const first = living[1] < living[0] ? 2 : 0;
        for (uint8 i = first; i < first + 2; ++i)
            me->CastSpell(TerrorSpawnPlaces[i].GetPositionX(), TerrorSpawnPlaces[i].GetPositionY(),
                TerrorSpawnPlaces[i].GetPositionZ(), SPELL_CONJURE_TERROR_SPAWN, true);
    }

    // A tank, a healer and up to three others go to a shrine without a bowman.
    void CackleOminously()
    {
        std::vector<std::size_t> open;
        for (std::size_t i = 0; i < Shrines.size(); ++i)
        {
            Creature* bowman = ObjectAccessor::GetCreature(*me, _bowmen[i]);
            if (!bowman || !bowman->IsAlive())
                open.push_back(i);
        }

        std::vector<Player*> fighters = GetArenaFighters();
        if (open.empty() || fighters.size() < 6)
            return;

        std::size_t const stay = 4;
        std::size_t const room = std::min<std::size_t>(fighters.size() - stay, 5);
        std::erase_if(fighters, [this](Player* player)
        {
            return player == me->GetVictim() || player->GetGUID() == _champion;
        });
        Acore::Containers::RandomShuffle(fighters);

        std::vector<Player*> chosen;
        auto const tank = std::ranges::find_if(fighters, [](Player* player) { return player->HasTankSpec(); });
        if (tank != fighters.end())
            chosen.push_back(*tank);

        std::vector<Player*> healers;
        for (Player* player : fighters)
            if (player->HasHealSpec())
                healers.push_back(player);
        if (healers.size() > 1)
            chosen.push_back(healers.front());

        for (Player* player : fighters)
            if (chosen.size() < room && !player->HasTankSpec() && !player->HasHealSpec())
                chosen.push_back(player);

        if (chosen.empty())
            return;

        _shrine = open[urand(0, open.size() - 1)];
        Creature* bowman = me->SummonCreature(Shrines[_shrine].bowman, Shrines[_shrine].post,
            TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10000);
        if (!bowman)
            return;

        _bowmen[_shrine] = bowman->GetGUID();
        _passengers.clear();
        DoCastSelf(SPELL_OMINOUS_CACKLE, true);
        for (Player* player : chosen)
        {
            player->CastSpell(player, SPELL_OMINOUS_CACKLE_CLOUD, true);
            _passengers.push_back(player->GetGUID());
        }
        events.ScheduleEvent(EVENT_CACKLE_LAND, 3s);
    }

    void LandPassengers()
    {
        Creature* bowman = ObjectAccessor::GetCreature(*me, _bowmen[_shrine]);
        DCPandariaTES::SendAction(bowman, ACTION_BOWMAN_ATTACK);
        for (ObjectGuid const& guid : std::exchange(_passengers, { }))
        {
            Player* player = ObjectAccessor::GetPlayer(*me, guid);
            if (!player)
                continue;

            player->RemoveAurasDueToSpell(SPELL_OMINOUS_CACKLE_CLOUD);
            if (!player->IsAlive())
                continue;

            Position const pos = me->GetRandomPoint(Shrines[_shrine].landing, 3.0f);
            player->NearTeleportTo(pos.GetPositionX(), pos.GetPositionY(), pos.GetPositionZ() + 0.5f,
                Shrines[_shrine].landing.GetOrientation());
            me->GetThreatMgr().ResetThreat(player);
            if (bowman)
                bowman->EngageWithTarget(player);
        }
    }

    void BeginExpanse()
    {
        _phase = ShaPhase::Expanse;
        // The first dive after 25 seconds, the others every 50.
        _energyTime = SubmergeTime / 2;
        me->SetReactState(REACT_AGGRESSIVE);
        me->SetCombatMovement(true);
        DoZoneInCombat(me, ExpanseRadius);
        if (Unit* victim = me->GetVictim())
            me->GetMotionMaster()->MoveChase(victim);
        ScheduleAbility();
    }

    void Surface()
    {
        me->RemoveAurasDueToSpell(SPELL_SUBMERGE);
        ShowBody();
        me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
        me->SetReactState(REACT_AGGRESSIVE);
        DoZoneInCombat(me, ExpanseRadius);
    }

    void MarkSpouts()
    {
        _spouts.clear();
        for (Player* player : DCPandariaTES::PickVictims(me, 200.0f, Is25ManRaid() ? 8 : 3, SPELL_CARRIED_LIGHT))
        {
            _spouts.push_back(player->GetPosition());
            me->CastSpell(player->GetPositionX(), player->GetPositionY(), player->GetPositionZ(),
                SPELL_WATERSPOUT_MARKER, true);
        }
        events.ScheduleEvent(EVENT_WATERSPOUT_BURST, 1500ms);
    }

    // One after the first dive, one more after every second; at the edge of the expanse.
    void SummonDreadSpawns()
    {
        uint32 const count = std::min<uint32>(1 + _dives / 2, Is25ManRaid() ? 6 : 4);
        for (uint32 i = 0; i < count; ++i)
        {
            float const angle = frand(0.0f, float(2 * M_PI));
            Position pos = DreadCenter;
            for (float dist : { 150.0f, 110.0f, 70.0f })
            {
                pos = DCPandariaTES::PointFrom(DreadCenter, dist, angle);
                me->UpdateGroundPositionZ(pos.GetPositionX(), pos.GetPositionY(), pos.m_positionZ);
                if (std::fabs(pos.GetPositionZ() - DreadCenter.GetPositionZ()) < 10.0f)
                    break;
            }
            me->SummonCreature(NPC_DREAD_SPAWN, pos, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5000);
        }
    }

    ShaPhase _phase = ShaPhase::Waiting;
    EventMap _dive;
    std::array<ObjectGuid, 3> _bowmen;
    std::vector<ObjectGuid> _passengers;
    std::vector<uint32> _abilities;
    std::vector<Position> _spouts;
    ObjectGuid _champion;
    ObjectGuid _light;
    std::size_t _shrine = 0;
    uint32 _introTimer = 0;
    uint32 _fightTime = 0;
    uint32 _energyTime = 0;
    uint32 _checkTimer = 0;
    uint32 _lightTimer = 0;
    uint32 _lightPassTimer = 0;
    uint32 _dives = 0;
    uint8 _spoutWaves = 0;
    uint8 _swings = 0;
    uint8 _thrashes = 0;
    bool _under = false;
    bool _berserk = false;
};

// 61034 - Terror Spawn: stands where it came out and is hard to hurt from the front.
struct npc_terror_spawn : public ScriptedAI
{
    npc_terror_spawn(Creature* creature) : ScriptedAI(creature) { }

    void InitializeAI() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetControlled(true, UNIT_STATE_ROOT);
        me->SetFacingTo(me->GetAngle(&LightPos));
        DoCastSelf(SPELL_DARK_BULWARK, true);
        events.ScheduleEvent(EVENT_BOLT, 5s);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    // The bulwark blocks swings by itself; spells from the front do half. Bots do not walk around it.
    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType type, SpellSchoolMask /*mask*/) override
    {
        if (attacker && type != DIRECT_DAMAGE && me->HasInArc(float(M_PI), attacker) && !DCPandariaTES::IsBot(attacker))
            damage /= 2;
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id == SPELL_PENETRATING_BOLT)
            DoCast(target, SPELL_PENETRATING_BOLT_MISSILE, true);
    }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING) || events.ExecuteEvent() != EVENT_BOLT)
            return;

        for (Player* player : DCPandariaTES::PickVictims(me, 90.0f, 1))
            DoCast(player, SPELL_PENETRATING_BOLT);
        events.Repeat(5s);
    }
};

// 61003 - Dread Spawn (heroic): hunts whoever carries the light, faster and faster.
struct npc_dread_spawn : public ScriptedAI
{
    npc_dread_spawn(Creature* creature) : ScriptedAI(creature) { }

    void InitializeAI() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->ApplySpellImmune(0, IMMUNITY_STATE, SPELL_AURA_MOD_TAUNT, true);
        me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_ATTACK_ME, true);
        me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_KNOCK_BACK, true);
        for (uint32 mechanic : { MECHANIC_GRIP, MECHANIC_STUN, MECHANIC_FEAR, MECHANIC_ROOT, MECHANIC_FREEZE,
            MECHANIC_POLYMORPH, MECHANIC_HORROR, MECHANIC_SAPPED, MECHANIC_CHARM, MECHANIC_DISORIENTED })
            me->ApplySpellImmune(0, IMMUNITY_MECHANIC, mechanic, true);
        events.ScheduleEvent(EVENT_HUNT, 1s);
        events.ScheduleEvent(EVENT_SPEED, 8s);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);
        while (uint32 const eventId = events.ExecuteEvent())
        {
            if (eventId == EVENT_SPEED)
            {
                DoCastSelf(SPELL_GATHERING_SPEED, true);
                events.Repeat(8s);
            }
            else
                events.ScheduleEvent(EVENT_HUNT, Hunt());
        }
    }

private:
    // Returns the time until the next step.
    Milliseconds Hunt()
    {
        Player* light = FindLight(me);
        if (!light)
            return 500ms;

        if (light->GetGUID() != _light)
        {
            bool const passed = !_light.IsEmpty();
            _light = light->GetGUID();
            if (passed)
            {
                // The light got away: it shakes, spits its spines and has to gather speed again.
                me->InterruptNonMeleeSpells(false);
                me->RemoveAurasDueToSpell(SPELL_GATHERING_SPEED);
                events.RescheduleEvent(EVENT_SPEED, 8s);
                me->GetMotionMaster()->Clear();
                me->StopMoving();
                me->HandleEmoteCommand(EMOTE_ONESHOT_BATTLE_ROAR);
                DoCastSelf(SPELL_SHA_SPINE, true);
                return 2s;
            }
        }

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return 500ms;

        if (me->IsWithinDist2d(light, 4.0f))
            DoCast(light, SPELL_ETERNAL_DARKNESS);
        else if (me->GetMotionMaster()->GetCurrentMovementGeneratorType() != FOLLOW_MOTION_TYPE)
            me->GetMotionMaster()->MoveFollow(light, 0.0f, 0.0f);

        return 500ms;
    }

    ObjectGuid _light;
};

// 61038, 61042, 61046 - Yang Guoshi, Cheng Kang, Jinlun Kun: the corrupted bowmen of the shrines.
struct npc_sha_of_fear_bowman : public ScriptedAI
{
    npc_sha_of_fear_bowman(Creature* creature) : ScriptedAI(creature), summons(me) { }

    void InitializeAI() override
    {
        me->SetCombatMovement(false);
        me->setActive(true);
        DCPandariaTES::MakeProp(me);
        events.ScheduleEvent(EVENT_LONELY, 20s);
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_BOWMAN_ATTACK)
            return;

        me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
        me->SetReactState(REACT_AGGRESSIVE);
        events.ScheduleEvent(EVENT_SHOOT, 1s);
        events.ScheduleEvent(EVENT_DREAD_SPRAY, 8s);
        events.ScheduleEvent(EVENT_DEATH_BLOSSOM, 5s);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
    }

    void SummonedCreatureDespawn(Creature* summon) override
    {
        summons.Despawn(summon);
    }

    void JustDied(Unit* /*killer*/) override
    {
        summons.DespawnAll();
    }

    // The Sha runs out of him: a globe for every 4 % of his health.
    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*mask*/) override
    {
        if (damage >= me->GetHealth())
            return;

        float const pct = 100.0f * float(me->GetHealth() - damage) / float(me->GetMaxHealth());
        for (uint8 i = 0; i < 3 && _nextGlobe > 5 && pct <= float(_nextGlobe); ++i, _nextGlobe -= 4)
            me->SummonCreature(NPC_SHA_GLOBE, me->GetRandomPoint(me->GetPosition(), 10.0f), TEMPSUMMON_TIMED_DESPAWN,
                12000);
    }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);
        bool const casting = me->HasUnitState(UNIT_STATE_CASTING);
        while (uint32 const eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_LONELY:
                    // Nobody is left to fight him: the shrine is free for the next.
                    if (DCPandariaTES::IsWipe(me->GetMap(), me->GetHomePosition(), ShrineRadius))
                    {
                        summons.DespawnAll();
                        me->DespawnOrUnsummon();
                        return;
                    }
                    events.Repeat(3s);
                    break;
                case EVENT_SHOOT:
                    if (!casting && !_spraying && UpdateVictim())
                        DoCastVictim(SPELL_SHOOT);
                    events.Repeat(1s);
                    break;
                case EVENT_DREAD_SPRAY:
                    if (casting)
                    {
                        events.Repeat(1s);
                        break;
                    }
                    _spraying = true;
                    me->SetTarget();
                    DoCastSelf(SPELL_DREAD_SPRAY_CHANNEL);
                    events.ScheduleEvent(EVENT_DREAD_SPRAY_TICK, 1s);
                    events.ScheduleEvent(EVENT_DREAD_SPRAY_END, 8s);
                    events.Repeat(28s);
                    break;
                case EVENT_DREAD_SPRAY_TICK:
                    if (_spraying)
                    {
                        Spray();
                        events.Repeat(700ms);
                    }
                    break;
                case EVENT_DREAD_SPRAY_END:
                    _spraying = false;
                    me->RemoveAurasDueToSpell(SPELL_DREAD_SPRAY_CHANNEL);
                    if (Unit* victim = me->GetVictim())
                        me->SetTarget(victim->GetGUID());
                    break;
                case EVENT_DEATH_BLOSSOM:
                    if (!casting && !_spraying && me->HealthBelowPct(26))
                    {
                        DoCastSelf(SPELL_DEATH_BLOSSOM);
                        events.Repeat(13s);
                    }
                    else
                        events.Repeat(2s);
                    break;
                default:
                    break;
            }
        }
    }

private:
    // Arrows into a random direction; the second hit in a row is one of fear.
    void Spray()
    {
        float const angle = frand(0.0f, float(2 * M_PI));
        me->SetFacingTo(angle);
        Position from = me->GetPosition();
        from.SetOrientation(angle);
        for (Player* player : DCPandariaTES::GetFighters(me->GetMap(), from, 40.0f))
        {
            if (!from.HasInArc(float(M_PI) / 4.0f, player) || DCPandariaTES::HasAuraFor(player, SPELL_DREAD_SPRAY_FEAR)
                || !me->IsWithinLOSInMap(player))
                continue;

            DoCast(player, SPELL_DREAD_SPRAY, true);
            Aura* spray = DCPandariaTES::GetAuraFor(player, SPELL_DREAD_SPRAY);
            if (spray && spray->GetStackAmount() >= 2)
                player->CastSpell(player, SPELL_DREAD_SPRAY_FEAR, true);
        }
    }

    SummonList summons;
    int32 _nextGlobe = 96;
    bool _spraying = false;
};

// 65691 - Sha Globe: heals the bowman unless somebody walks into it first.
struct npc_sha_globe : public NullCreatureAI
{
    npc_sha_globe(Creature* creature) : NullCreatureAI(creature) { }

    void InitializeAI() override
    {
        DCPandariaTES::MakeProp(me);
    }

    void UpdateAI(uint32 diff) override
    {
        if (_spent)
            return;

        _age += diff;
        _timer += diff;
        if (_timer < 500)
            return;

        _timer = 0;
        Player* taker = nullptr;
        for (Player* player : DCPandariaTES::GetFighters(me->GetMap(), me->GetPosition(), 20.0f))
        {
            if (player->IsWithinDist2d(me, 2.0f))
            {
                taker = player;
                break;
            }

            // Bots do not pick it up; the nearest gets it after four seconds.
            if (_age >= 4000 && DCPandariaTES::IsBot(player)
                && (!taker || player->GetExactDist2dSq(me) < taker->GetExactDist2dSq(me)))
                taker = player;
        }

        if (taker)
            me->CastSpell(taker, SPELL_SHA_GLOBE_TAKEN, true);
        else if (_age >= 8000)
            me->CastSpell(me, SPELL_SHA_GLOBE_HEAL, true);
        else
            return;

        _spent = true;
        me->DespawnOrUnsummon(1s);
    }

private:
    uint32 _age = 0;
    uint32 _timer = 0;
    bool _spent = false;
};

// 65736 - Return to the Terrace: opens when the bowman of the shrine is dead, or when no fight goes on.
struct npc_tes_return_to_terrace : public NullCreatureAI
{
    npc_tes_return_to_terrace(Creature* creature) : NullCreatureAI(creature) { }

    bool BeforeSpellClick(Unit* /*clicker*/) override
    {
        return IsOpen();
    }

    // Fearless comes from npc_spellclick_spells. It is meant for the fight.
    void OnSpellClick(Unit* clicker, bool& result) override
    {
        if (!result)
            return;

        if (!IsFightOn())
            clicker->RemoveAurasDueToSpell(SPELL_FEARLESS);
        clicker->CastSpell(clicker, SPELL_FEARLESS_TELEPORT, true);
    }

    void UpdateAI(uint32 diff) override
    {
        _timer += diff;
        if (_timer < 2000)
            return;

        _timer = 0;
        bool const open = IsOpen();
        if (open != me->HasAura(SPELL_PURE_LIGHT_VISUAL))
        {
            if (open)
                me->CastSpell(me, SPELL_PURE_LIGHT_VISUAL, true);
            else
                me->RemoveAurasDueToSpell(SPELL_PURE_LIGHT_VISUAL);
        }

        // Bots do not click. They walk into the light a moment after the bowman's death.
        if (!open || !IsFightOn())
        {
            _openTime = 0;
            return;
        }

        _openTime += 2000;
        if (_openTime < 6000)
            return;

        for (Player* player : DCPandariaTES::GetFighters(me->GetMap(), me->GetPosition(), ShrineRadius))
        {
            if (!DCPandariaTES::IsBot(player))
                continue;

            player->CastSpell(player, SPELL_FEARLESS, true);
            player->CastSpell(player, SPELL_FEARLESS_TELEPORT, true);
        }
    }

private:
    bool IsFightOn() const
    {
        InstanceScript* instance = me->GetInstanceScript();
        return instance && instance->GetBossState(DATA_SHA_OF_FEAR) == IN_PROGRESS;
    }

    bool IsOpen() const
    {
        return !IsFightOn() || std::ranges::none_of(Shrines, [this](Shrine const& shrine)
        {
            return me->FindNearestCreature(shrine.bowman, 40.0f) != nullptr;
        });
    }

    uint32 _timer = 0;
    uint32 _openTime = 0;
};

// 119414 - Breath of Fear: nothing for those in the light, a third for bots outside of it.
class spell_tes_breath_of_fear : public AuraScript
{
    PrepareAuraScript(spell_tes_breath_of_fear);

    void CalculateAmount(AuraEffect const* /*aurEff*/, int32& amount, bool& /*canBeRecalculated*/)
    {
        if (DCPandariaTES::IsBot(GetUnitOwner()))
            amount /= 3;
    }

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        Unit* caster = GetCaster();
        if (!caster || IsSheltered(GetTarget()) || !GetTarget()->IsWithinDist2d(caster, TerraceRadius))
            PreventDefaultAction();
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_tes_breath_of_fear::CalculateAmount, EFFECT_0,
            SPELL_AURA_PERIODIC_DAMAGE);
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_tes_breath_of_fear::HandlePeriodic, EFFECT_0,
            SPELL_AURA_PERIODIC_DAMAGE);
    }
};

// 125786 - Breath of Fear, the fear.
class spell_tes_breath_of_fear_fear : public SpellScript
{
    PrepareSpellScript(spell_tes_breath_of_fear_fear);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        Unit* caster = GetCaster();
        targets.remove_if([caster](WorldObject* target)
        {
            Player const* player = target->ToPlayer();
            return !player || DCPandariaTES::IsBot(player) || IsSheltered(player)
                || player->HasAura(SPELL_OMINOUS_CACKLE_CLOUD) || !player->IsWithinDist2d(caster, TerraceRadius);
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_tes_breath_of_fear_fear::FilterTargets,
            EFFECT_ALL, TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

// 119887 - Death Blossom: hiding helps. Bots do not hide.
class spell_tes_death_blossom : public SpellScript
{
    PrepareSpellScript(spell_tes_death_blossom);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        Unit* caster = GetCaster();
        targets.remove_if([caster](WorldObject* target) { return !target->IsWithinLOSInMap(caster); });
    }

    void HandleHit()
    {
        if (Unit* target = GetHitUnit())
            SetHitDamage(DCPandariaTES::SpareBot(target, GetHitDamage(), 5.0f));
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_tes_death_blossom::FilterTargets, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENEMY);
        OnHit += SpellHitFn(spell_tes_death_blossom::HandleHit);
    }
};

// 120438 - Sha Spine: five players (25: ten).
class spell_tes_sha_spine : public SpellScript
{
    PrepareSpellScript(spell_tes_sha_spine);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        Acore::Containers::RandomResize(targets, GetCaster()->GetMap()->Is25ManRaid() ? 10 : 5);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_tes_sha_spine::FilterTargets, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

// 119086 Penetrating Bolt, 120458 Emerge, 120521 Waterspout, 120672 Implacable Strike: one steps aside. Bots do not.
class spell_tes_step_aside : public SpellScript
{
    PrepareSpellScript(spell_tes_step_aside);

    void HandleHit()
    {
        if (Unit* target = GetHitUnit())
            SetHitDamage(DCPandariaTES::SpareBot(target, GetHitDamage(), 30.0f));
    }

    void Register() override
    {
        OnHit += SpellHitFn(spell_tes_step_aside::HandleHit);
    }
};

void AddSC_boss_sha_of_fear_dc()
{
    RegisterTESCreatureAI(boss_sha_of_fear);
    RegisterTESCreatureAI(npc_terror_spawn);
    RegisterTESCreatureAI(npc_dread_spawn);
    RegisterTESCreatureAI(npc_sha_of_fear_bowman);
    RegisterTESCreatureAI(npc_sha_globe);
    RegisterTESCreatureAI(npc_tes_return_to_terrace);
    RegisterSpellScript(spell_tes_breath_of_fear);
    RegisterSpellScript(spell_tes_breath_of_fear_fear);
    RegisterSpellScript(spell_tes_death_blossom);
    RegisterSpellScript(spell_tes_sha_spine);
    RegisterSpellScript(spell_tes_step_aside);
}
