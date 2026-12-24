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
 * Siege of Orgrimmar - The Fallen Protectors
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/SiegeOfOrgrimmar/boss_fallen_protectors.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   boss_soo_rook_stonetoe             creature 71475
 *   boss_soo_he_softfoot               creature 71479
 *   boss_soo_sun_tenderheart           creature 71480
 *   npc_soo_embodied_misery            creature 71476
 *   npc_soo_embodied_sorrow            creature 71481
 *   npc_soo_embodied_gloom             creature 71477
 *   npc_soo_embodied_anguish           creature 71478
 *   npc_soo_embodied_emotion           creatures 71474 (Despair), 71482 (Desperation)
 *   npc_soo_manifested_emotion         creatures 71712 (Despair Spawn), 71993 (Desperation Spawn)
 *   spell_soo_vengeful_strikes         spell 144397
 *   spell_soo_inferno_strike           spell 143962
 *   spell_soo_mark_of_anguish_pass     spell 143842
 *
 * The three fight as one. At 66 % and 33 % each of them steps aside for Desperate Measures: nobody can hurt him until
 * his embodied fears are dead. Without health a protector ties himself to the Golden Lotus and is back with a part of
 * his health 15 seconds later; the fight is won when all three are tied at the same time.
 *
 * DC deltas vs LoA:
 *   * One path into the fight, one out of it: whoever leaves takes the other two along.
 *   * A protector who is tied to the lotus cannot be attacked, so that nobody wastes time on him.
 *   * Who is hit is chosen by the script and not by the area dummies of the spells: tanks last, and only players.
 *   * Vengeful Strikes, Corruption Kick and all that lies on the ground take at most a part of the health of a bot that
 *     does not step out of it.
 *   * Gouge: a player has to turn away as in MoP. A bot turns away in every other case.
 *   * Noxious Poison and Defiled Ground were area triggers. Triggers with an area of the same spells show them; pools
 *     have a radius of 3 yards (LoA 1.5), end after 45 seconds and are limited in number, Defiled Ground ends after a
 *     minute.
 *   * Mark of Anguish: a player passes it on with the extra button. A bot does so by itself after 7 seconds, and for a
 *     player who does not the script does it after 25 seconds.
 *   * Inferno Strike asks for players who share it. Bots count as being there, up to the number MoP asks for.
 *   * Dark Meditation hurts once a second (LoA twice), for bots always as if they stood in the field that weakens it.
 *   * Embodied Misery, Sorrow and Gloom share their health on heroic by the script; one death ends all three.
 *   * The spirits that circle the three before the fight (71683, 71684, 71686, 71711) are only scenery and not here.
 *   * The haste of He Softfoot on heroic and an achievement are left out.
 */

#include "Containers.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "siege_of_orgrimmar_dc.h"
#include "../pandaria_script_helpers.h"

using namespace SiegeOfOrgrimmar;
using namespace DCPandariaSoO;

namespace
{
enum ProtectorSpells
{
    // All three
    SPELL_GOLDEN_LOTUS              = 143497,
    SPELL_BERSERK                   = 144369,

    // Rook Stonetoe
    SPELL_VENGEFUL_STRIKES          = 144396,       // channel, 144397 every half second
    SPELL_CORRUPTED_BREW            = 143021,       // missile, 143023 where it lands
    SPELL_CORRUPTED_BREW_DAMAGE     = 143023,
    SPELL_CORRUPTED_BREW_STACKS     = 145605,
    SPELL_CLASH_BY_ROOK             = 143028,
    SPELL_CLASH_BY_PLAYER           = 143030,
    SPELL_CORRUPTION_KICK           = 143007,       // channel, 143009 and 143010 every second
    SPELL_CORRUPTION_KICK_EFFECT    = 143010,
    SPELL_MISERY_SORROW_GLOOM       = 143955,

    // He Softfoot
    SPELL_GARROTE                   = 143198,
    SPELL_GOUGE                     = 143330,
    SPELL_GOUGE_STUN                = 143301,
    SPELL_GOUGE_KNOCK_BACK          = 143331,
    SPELL_FIXATE                    = 143292,
    SPELL_INSTANT_POISON            = 143210,
    SPELL_INSTANT_POISON_DAMAGE     = 143224,
    SPELL_NOXIOUS_POISON            = 143225,
    SPELL_NOXIOUS_POISON_POOL       = 143235,       // look
    SPELL_NOXIOUS_POISON_DAMAGE     = 144367,
    SPELL_ANGUISH_KNEEL             = 143812,

    // Sun Tenderheart
    SPELL_SHA_SEAR                  = 143423,       // channel, 143424 every second
    SPELL_SHADOW_WORD_BANE          = 143446,
    SPELL_SHADOW_WORD_BANE_AURA     = 143434,
    SPELL_CALAMITY                  = 143491,
    SPELL_CALAMITY_DAMAGE           = 143493,
    SPELL_CALAMITY_STACKS           = 143544,
    SPELL_DARK_MEDITATION           = 143546,
    SPELL_DARK_MEDITATION_VISUAL    = 143843,
    SPELL_DARK_MEDITATION_DAMAGE    = 143559,
    SPELL_MEDITATIVE_FIELD          = 143564,

    // Embodied Misery, Sorrow and Gloom
    SPELL_DEFILED_GROUND            = 143961,
    SPELL_DEFILED_GROUND_AREA       = 143960,       // look
    SPELL_DEFILED_GROUND_DAMAGE     = 144357,
    SPELL_INFERNO_STRIKE            = 143962,
    SPELL_CORRUPTION_SHOCK          = 143958,
    SPELL_CORRUPTION_SHOCK_MISSILE  = 144020,
    SPELL_CORRUPTION_CHAIN          = 145653,
    SPELL_CORRUPTION_CHAIN_DAMAGE   = 145631,

    // Embodied Anguish
    SPELL_MARK_OF_ANGUISH           = 143840,       // the extra button, 143842, comes with it
    SPELL_MARK_OF_ANGUISH_DAMAGE    = 144365,
    SPELL_DEBILITATION              = 147383,
    SPELL_SHADOW_WEAKNESS           = 144176,

    // Embodied Despair and Desperation
    SPELL_MANIFEST_DESPAIR          = 143746,
    SPELL_MANIFEST_DESPERATION      = 144504
};

// The brew flies faster with every stack of 145605 (heroic).
uint32 const BrewMissiles[] = { SPELL_CORRUPTED_BREW, 145608, 145609, 145610, 145611, 145612, 145615, 145617 };

enum ProtectorTexts
{
    ROOK_AGGRO              = 3,
    ROOK_MEASURES_ANNOUNCE  = 4,
    ROOK_MEASURES           = 5,
    ROOK_LOTUS_ANNOUNCE     = 6,
    ROOK_LOTUS              = 7,
    ROOK_KICK               = 8,

    HE_MEASURES_ANNOUNCE    = 0,
    HE_MEASURES             = 1,
    HE_LOTUS_ANNOUNCE       = 2,
    HE_LOTUS                = 3,
    HE_GOUGE                = 4,
    HE_INSTANT_POISON       = 5,
    HE_NOXIOUS_POISON       = 6,

    SUN_MEASURES_ANNOUNCE   = 1,
    SUN_MEASURES            = 2,
    SUN_LOTUS               = 3,
    SUN_LOTUS_ANNOUNCE      = 4,
    SUN_CALAMITY            = 5,
    SUN_CALAMITY_ANNOUNCE   = 6
};

enum ProtectorEvents
{
    EVENT_VENGEFUL_STRIKES  = 1,
    EVENT_CORRUPTED_BREW,
    EVENT_CLASH,
    EVENT_CORRUPTION_KICK,

    EVENT_SHADOWSTEP,
    EVENT_GOUGE,
    EVENT_POISON,

    EVENT_SHA_SEAR,
    EVENT_SHADOW_WORD_BANE,
    EVENT_CALAMITY,

    EVENT_ADD_SPELL
};

enum ProtectorActions
{
    ACTION_PROTECTORS_DONE  = 50
};

enum ProtectorAIData
{
    DATA_PROTECTOR_STATE    = 1,
    GUID_MARK               = 2,
    POINT_LANDED            = 3
};

enum class ProtectorState : uint8
{
    Idle,
    Fight,
    Measures,
    Lotus,
    Done
};

enum class Poison : uint8
{
    None,
    Instant,
    Noxious
};

float const ArenaRadius         = 75.0f;
float const PoolRadius          = 3.0f;
float const DefiledRadius       = 14.0f;
float const DefiledArc          = float(M_PI) / 3.0f;
float const FieldRadius         = 10.0f;
float const EmotionDistance     = 26.5f;
float const LandingHeight       = 32.0f;
uint32 const LotusTime          = 15500;
uint32 const MeasuresMinTime    = 3000;
uint32 const FixateTime         = 30 * IN_MILLISECONDS;
uint32 const MarkTimeBot        = 7;            // seconds
uint32 const MarkTimePlayer     = 25;

uint32 const Protectors[] = { DATA_HE_SOFTFOOT, DATA_SUN_TENDERHEART, DATA_FALLEN_PROTECTORS };

// Auras of this fight that would stay on a player.
uint32 const FightAuras[] =
{
    SPELL_CORRUPTED_BREW_DAMAGE, SPELL_CORRUPTION_KICK_EFFECT, SPELL_GARROTE, SPELL_GOUGE_STUN,
    SPELL_SHADOW_WORD_BANE_AURA, SPELL_MEDITATIVE_FIELD, SPELL_MARK_OF_ANGUISH, SPELL_DEBILITATION,
    SPELL_SHADOW_WEAKNESS
};

struct EmbodiedSpot
{
    uint32 entry;
    Position place;
};

EmbodiedSpot const RookFears[] =
{
    { NPC_EMBODIED_SORROW, { 1229.10f, 1034.04f, 418.06f, 3.26f } },
    { NPC_EMBODIED_MISERY, { 1197.40f, 1014.59f, 418.06f, 0.17f } },
    { NPC_EMBODIED_GLOOM,  { 1191.78f, 1046.75f, 417.99f, 0.17f } }
};
}

// What the three share: the common fight, the steps aside, the lotus and the end.
struct boss_soo_protector_base : public SoOBossAI
{
    boss_soo_protector_base(Creature* creature) :
        SoOBossAI(creature, DATA_FALLEN_PROTECTORS, ProtectorsCenter, ArenaRadius) { }

    void Reset() override
    {
        if (_state == ProtectorState::Done)
            return;

        BossAI::Reset();
        _state = ProtectorState::Idle;
        _measures = 0;
        _fightTime = 0;
        _timeLimit = 0;
        _isBerserk = false;
        _isAtZero = false;
        me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
        me->SetReactState(REACT_DEFENSIVE);
    }

    uint32 GetData(uint32 type) const override
    {
        return type == DATA_PROTECTOR_STATE ? uint32(_state) : 0;
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_PROTECTORS_DONE)
            return;

        _state = ProtectorState::Done;
        events.Reset();
        summons.DespawnAll();
        me->InterruptNonMeleeSpells(false);
        me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
    }

    void JustEngagedWith(Unit* who) override
    {
        if (_state != ProtectorState::Idle)
            return;

        // Sends him home if Immerseus still lives.
        BossAI::JustEngagedWith(who);
        if (instance->GetBossState(DATA_FALLEN_PROTECTORS) != IN_PROGRESS)
            return;

        _state = ProtectorState::Fight;
        me->SetReactState(REACT_AGGRESSIVE);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        OnFightStart();
        ScheduleAbilities();

        for (Creature* other : GetOthers())
            if (other->IsAlive() && !other->IsEngaged())
                other->AI()->DoZoneInCombat();
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        if (_state == ProtectorState::Done)
            return;

        bool const wasFighting = _state != ProtectorState::Idle;
        _state = ProtectorState::Idle;
        if (wasFighting)
            instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);

        BossAI::EnterEvadeMode(why);
        if (!wasFighting)
            return;

        // Whoever leaves takes the others along. They find the fight over and only follow.
        ClearPlayers();
        for (Creature* other : GetOthers())
        {
            if (!other->IsAlive())
                other->Respawn();
            else if (GetState(other) != ProtectorState::Idle)
                other->AI()->EnterEvadeMode(EVADE_REASON_OTHER);
        }
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*mask*/) override
    {
        if (_isAtZero || (_state != ProtectorState::Idle && _state != ProtectorState::Fight))
        {
            if (_state != ProtectorState::Done)
                damage = 0;
            return;
        }

        if (me->GetHealth() > damage)
            return;

        // Nobody dies before all three are tied. The rest happens in the next update, out of the reach of the spell.
        damage = me->GetHealth() - 1;
        _isAtZero = true;
    }

    void JustDied(Unit* /*killer*/) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        if (_state == ProtectorState::Done)
            return;

        // By a game master's hand: he counts as tied.
        _state = ProtectorState::Lotus;
        events.Reset();
        summons.DespawnAll();
        if (AreAllBound())
            Finish();
    }

    void UpdateAI(uint32 diff) override
    {
        if (_state == ProtectorState::Idle || _state == ProtectorState::Done)
            return;

        if (IsAbandoned(diff))
        {
            EnterEvadeMode(EVADE_REASON_NO_HOSTILES);
            return;
        }

        UpdateBerserk(diff);
        _stateTime += diff;
        switch (_state)
        {
            case ProtectorState::Lotus:
                if (_stateTime < LotusTime)
                    return;

                // Bots do not bring all three down at the same moment: with them, who is tied stays tied.
                if (IsMostlyBots(me->GetMap()))
                {
                    _stateTime = 0;
                    // The last lotus has healed him.
                    me->SetHealth(1);
                    DoCastSelf(SPELL_GOLDEN_LOTUS);
                }
                else
                    EndLotus();
                return;
            case ProtectorState::Measures:
                UpdateMeasures(diff);
                return;
            default:
                break;
        }

        if (_isAtZero)
        {
            StartLotus();
            return;
        }

        bool const isCasting = me->HasUnitState(UNIT_STATE_CASTING);
        if (!isCasting && ((!_measures && HealthBelowPct(67)) || (_measures == 1 && HealthBelowPct(34))))
        {
            StartMeasures();
            return;
        }

        if (!UpdateVictim())
            return;

        events.Update(diff);
        UpdateAbilities(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 const eventId = events.ExecuteEvent())
        {
            ExecuteEvent(eventId);
            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        if (HasMelee())
            DoMeleeAttackIfReady();
    }

protected:
    virtual void OnFightStart() { }
    virtual void ScheduleAbilities() = 0;
    virtual void UpdateAbilities(uint32 /*diff*/) { }
    virtual void OnMeasuresStart() = 0;
    virtual void OnMeasuresSecond() { }
    virtual void OnMeasuresEnd() { }
    virtual bool AreFearsAlive() const = 0;
    virtual void OnLotus() = 0;
    virtual bool HasMelee() const { return true; }

    static ProtectorState GetState(Creature const* protector)
    {
        return ProtectorState(protector->AI()->GetData(DATA_PROTECTOR_STATE));
    }

    std::vector<Creature*> GetOthers() const
    {
        std::vector<Creature*> others;
        for (uint32 type : Protectors)
            if (Creature* protector = FindCreature(instance, type))
                if (protector != me && protector->IsAIEnabled)
                    others.push_back(protector);

        return others;
    }

    // Normal: Clash and Calamity wait while another protector is in his measures.
    bool HasToWait() const
    {
        if (IsHeroic())
            return false;

        for (Creature* other : GetOthers())
            if (GetState(other) == ProtectorState::Measures)
                return true;

        return false;
    }

private:
    void UpdateBerserk(uint32 diff)
    {
        _fightTime += diff;
        if (!_timeLimit)
            _timeLimit = GetTimeLimit(me->GetMap(), uint32((IsHeroic() ? 10 : 15) * MINUTE * IN_MILLISECONDS));

        if (_isBerserk || _fightTime < _timeLimit)
            return;

        _isBerserk = true;
        DoCastSelf(SPELL_BERSERK, true);
    }

    void ClearPlayers()
    {
        for (uint32 spellId : FightAuras)
            RemoveAuraFromPlayers(me, spellId);
    }

    void StepAside(ProtectorState state)
    {
        _state = state;
        _stateTime = 0;
        _secondTime = 0;
        _isAtZero = false;
        events.Reset();
        me->InterruptNonMeleeSpells(false);
        me->AttackStop();
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MoveIdle();
        me->StopMoving();
    }

    void StepBack()
    {
        _state = ProtectorState::Fight;
        me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
        me->SetReactState(REACT_AGGRESSIVE);
        DoZoneInCombat();
        ScheduleAbilities();
    }

    void StartMeasures()
    {
        ++_measures;
        StepAside(ProtectorState::Measures);
        me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        OnMeasuresStart();
    }

    void UpdateMeasures(uint32 diff)
    {
        _secondTime += diff;
        if (_secondTime < IN_MILLISECONDS)
            return;

        _secondTime = 0;
        OnMeasuresSecond();
        if (_stateTime < MeasuresMinTime || AreFearsAlive())
            return;

        OnMeasuresEnd();
        StepBack();
    }

    void StartLotus()
    {
        StepAside(ProtectorState::Lotus);
        me->SetHealth(1);
        OnLotus();
        DoCastSelf(SPELL_GOLDEN_LOTUS);
        if (AreAllBound())
            Finish();
    }

    void EndLotus()
    {
        uint32 const health = me->CountPctFromMaxHealth(ValueOf(me, SPELL_GOLDEN_LOTUS));
        if (me->GetHealth() < health)
            me->SetHealth(health);
        StepBack();
    }

    bool AreAllBound() const
    {
        for (Creature* other : GetOthers())
            if (GetState(other) != ProtectorState::Lotus)
                return false;

        return true;
    }

    // Once, by whoever is tied last. Rook has the loot.
    void Finish()
    {
        std::vector<ObjectGuid> protectors;
        for (uint32 type : Protectors)
            if (Creature* protector = FindCreature(instance, type))
            {
                protector->AI()->DoAction(ACTION_PROTECTORS_DONE);
                protectors.push_back(protector->GetGUID());
            }

        ClearPlayers();
        instance->SetBossState(DATA_FALLEN_PROTECTORS, DONE);
        SendCho(me->GetMap(), ACTION_CHO_PAST_PROTECTORS);

        Map* map = me->GetMap();
        for (ObjectGuid const& guid : protectors)
            if (Creature* protector = map->GetCreature(guid))
                KillForPlayers(protector, &ProtectorsCenter, ArenaRadius);
    }

    ProtectorState _state = ProtectorState::Idle;
    uint8 _measures = 0;                        // how often he has stepped aside
    uint32 _stateTime = 0;
    uint32 _secondTime = 0;
    uint32 _fightTime = 0;
    uint32 _timeLimit = 0;                          // worked out once, so that it does not jump when players leave
    bool _isBerserk = false;
    bool _isAtZero = false;
};

// 71475 - Rook Stonetoe
struct boss_soo_rook_stonetoe : public boss_soo_protector_base
{
    boss_soo_rook_stonetoe(Creature* creature) : boss_soo_protector_base(creature) { }

    void Reset() override
    {
        boss_soo_protector_base::Reset();
        _brews = 0;
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        // Heroic: they live and die together.
        if (!IsHeroic() || _isEndingFears)
            return;

        _isEndingFears = true;
        GuidVector const fears(summons.begin(), summons.end());
        for (ObjectGuid const& guid : fears)
            if (guid != summon->GetGUID())
                if (Creature* fear = me->GetMap()->GetCreature(guid))
                    KillForPlayers(fear);
        _isEndingFears = false;
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_VENGEFUL_STRIKES:
                if (!me->IsWithinMeleeRange(me->GetVictim()))
                {
                    events.ScheduleEvent(EVENT_VENGEFUL_STRIKES, 1s);
                    break;
                }
                DoCastVictim(SPELL_VENGEFUL_STRIKES);
                events.ScheduleEvent(EVENT_VENGEFUL_STRIKES, 21s);
                break;
            case EVENT_CORRUPTED_BREW:
                ThrowBrew();
                events.ScheduleEvent(EVENT_CORRUPTED_BREW, 17s, 25s);
                break;
            case EVENT_CLASH:
                if (HasToWait())
                {
                    events.ScheduleEvent(EVENT_CLASH, 2s);
                    break;
                }
                Clash();
                events.ScheduleEvent(EVENT_CLASH, 46s);
                break;
            case EVENT_CORRUPTION_KICK:
                DCPandaria::SayIfText(me, ROOK_KICK);
                me->StopMoving();
                DoCastSelf(SPELL_CORRUPTION_KICK);
                break;
            default:
                break;
        }
    }

protected:
    void OnFightStart() override
    {
        DCPandaria::SayIfText(me, ROOK_AGGRO);
    }

    void ScheduleAbilities() override
    {
        events.ScheduleEvent(EVENT_VENGEFUL_STRIKES, 7s);
        events.ScheduleEvent(EVENT_CORRUPTED_BREW, 18s);
        events.ScheduleEvent(EVENT_CLASH, 45s);
    }

    void OnMeasuresStart() override
    {
        DCPandaria::SayIfText(me, ROOK_MEASURES_ANNOUNCE);
        DCPandaria::SayIfText(me, ROOK_MEASURES);
        _brews = 0;
        RemoveAuraFor(me, SPELL_CORRUPTED_BREW_STACKS);
        DoCastSelf(SPELL_MISERY_SORROW_GLOOM, true);

        for (EmbodiedSpot const& fear : RookFears)
        {
            Position spot = PointFrom(ProtectorsCenter, 2.0f, ProtectorsCenter.GetAbsoluteAngle(&fear.place));
            spot.m_positionZ += LandingHeight;
            if (Creature* embodied = me->SummonCreature(fear.entry, spot, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 2000))
                embodied->GetMotionMaster()->MoveJump(fear.place, 15.0f, 15.0f, POINT_LANDED);
        }
    }

    void OnMeasuresEnd() override
    {
        me->RemoveAurasDueToSpell(SPELL_MISERY_SORROW_GLOOM);
        summons.DespawnAll();
    }

    bool AreFearsAlive() const override
    {
        return CountAlive(NPC_EMBODIED_SORROW) || CountAlive(NPC_EMBODIED_MISERY) || CountAlive(NPC_EMBODIED_GLOOM);
    }

    void OnLotus() override
    {
        DCPandaria::SayIfText(me, ROOK_LOTUS);
        DCPandaria::SayIfText(me, ROOK_LOTUS_ANNOUNCE);
        RemoveAuraFor(me, SPELL_CORRUPTED_BREW_STACKS);
        _brews = 0;
    }

private:
    void ThrowBrew()
    {
        uint8 stacks = 0;
        if (IsHeroic())
        {
            // Every second one makes the next ones faster.
            if (++_brews % 2 == 0)
                DoCastSelf(SPELL_CORRUPTED_BREW_STACKS, true);
            if (Aura const* aura = GetAuraFor(me, SPELL_CORRUPTED_BREW_STACKS))
                stacks = std::min<uint8>(aura->GetStackAmount(), uint8(std::size(BrewMissiles) - 1));
        }

        for (Player* player : PickVictims(me, ArenaRadius, Is25ManRaid() ? 3 : 1))
            DoCast(player, BrewMissiles[stacks], true);
    }

    // He and the player who is farthest away meet in the middle.
    void Clash()
    {
        std::vector<Player*> players = PickVictims(me, ArenaRadius, 40);
        if (players.empty())
            return;

        std::vector<Player*> others = players;
        std::erase_if(others, [this](Player* player)
        {
            return player == me->GetVictim() || IsTank(player);
        });
        if (!others.empty())
            players = others;

        Player* player = *std::max_element(players.begin(), players.end(), [this](Player* left, Player* right)
        {
            return left->GetExactDist2dSq(me) < right->GetExactDist2dSq(me);
        });

        float const distance = me->GetExactDist2d(player) / 2.0f;
        Position middle = PointFrom(me->GetPosition(), distance, me->GetAngle(player));
        me->UpdateGroundPositionZ(middle.GetPositionX(), middle.GetPositionY(), middle.m_positionZ);
        me->CastSpell(middle.GetPositionX(), middle.GetPositionY(), middle.GetPositionZ(), SPELL_CLASH_BY_ROOK, true);
        player->CastSpell(middle.GetPositionX(), middle.GetPositionY(), middle.GetPositionZ(), SPELL_CLASH_BY_PLAYER,
            true);
        events.ScheduleEvent(EVENT_CORRUPTION_KICK, 1s);
    }

    uint32 _brews = 0;
    bool _isEndingFears = false;
};

// 71479 - He Softfoot
struct boss_soo_he_softfoot : public boss_soo_protector_base
{
    boss_soo_he_softfoot(Creature* creature) : boss_soo_protector_base(creature) { }

    void Reset() override
    {
        boss_soo_protector_base::Reset();
        ClearAbilities();
    }

    void DamageDealt(Unit* victim, uint32& damage, DamageEffectType type, SpellSchoolMask /*mask*/) override
    {
        // His blades: what they carry is dealt in the next update.
        if (type == DIRECT_DAMAGE && damage && _poison != Poison::None && victim->IsPlayer())
            _poisoned = victim->GetGUID();
    }

    void OnSpellCast(SpellInfo const* spellInfo) override
    {
        boss_soo_protector_base::OnSpellCast(spellInfo);
        if (spellInfo->Id == SpellFor(me, SPELL_GOUGE))
            Gouge();
        else if (spellInfo->Id == SpellFor(me, SPELL_INSTANT_POISON))
            SetPoison(Poison::Instant);
        else if (spellInfo->Id == SpellFor(me, SPELL_NOXIOUS_POISON))
            SetPoison(Poison::Noxious);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_SHADOWSTEP:
                Shadowstep();
                if (IsHeroic())
                    events.ScheduleEvent(EVENT_SHADOWSTEP, 20s, 26s);
                else
                    events.ScheduleEvent(EVENT_SHADOWSTEP, 30s, 46s);
                break;
            case EVENT_GOUGE:
                if (_fixateTime || !me->IsWithinMeleeRange(me->GetVictim()))
                {
                    events.ScheduleEvent(EVENT_GOUGE, 2s);
                    break;
                }
                DCPandaria::SayIfText(me, HE_GOUGE, me->GetVictim());
                DoCastVictim(SPELL_GOUGE);
                events.ScheduleEvent(EVENT_GOUGE, 30s, 41s);
                break;
            case EVENT_POISON:
                // Normal: he leaves his blades alone while another protector is in his measures. The spells
                // are refused while he fixates somebody.
                if (HasToWait() || _fixateTime)
                {
                    events.ScheduleEvent(EVENT_POISON, 2s);
                    break;
                }
                DCPandaria::SayIfText(me, _poison == Poison::Instant ? HE_NOXIOUS_POISON : HE_INSTANT_POISON);
                DoCastSelf(_poison == Poison::Instant ? SPELL_NOXIOUS_POISON : SPELL_INSTANT_POISON);
                events.ScheduleEvent(EVENT_POISON, 46s);
                break;
            default:
                break;
        }
    }

protected:
    void ScheduleAbilities() override
    {
        events.ScheduleEvent(EVENT_SHADOWSTEP, 15s);
        events.ScheduleEvent(EVENT_GOUGE, 23s);
        events.ScheduleEvent(EVENT_POISON, 45s);
    }

    void UpdateAbilities(uint32 diff) override
    {
        if (_fixateTime)
        {
            _fixateTime -= std::min(_fixateTime, diff);
            if (!_fixateTime || !me->GetThreatMgr().GetFixateTarget() || me->HasAuraType(SPELL_AURA_MOD_TAUNT))
                EndFixate();
        }

        _hitTime += diff;
        if (_poisoned && _hitTime >= IN_MILLISECONDS)
        {
            _hitTime = 0;
            if (Player* player = ObjectAccessor::GetPlayer(*me, _poisoned))
                SpendPoison(player);
            _poisoned.Clear();
        }

        _poolTime += diff;
        if (_poolTime < IN_MILLISECONDS)
            return;

        _poolTime = 0;
        if (_pools.empty())
            return;

        std::erase_if(_pools, [this](ObjectGuid const& guid) { return !me->GetMap()->GetCreature(guid); });
        for (Player* player : GetFighters(me->GetMap(), ProtectorsCenter, ArenaRadius))
            if (IsNearAny(player, _pools, PoolRadius))
                StrikeSparing(me, player, SPELL_NOXIOUS_POISON_DAMAGE, 5);
    }

    void OnMeasuresStart() override
    {
        DCPandaria::SayIfText(me, HE_MEASURES_ANNOUNCE);
        DCPandaria::SayIfText(me, HE_MEASURES);
        ClearAbilities();
        RemoveAuraFromPlayers(me, SPELL_GARROTE);
        DoCastSelf(SPELL_ANGUISH_KNEEL, true);

        Position spot = me->GetPosition();
        spot.m_positionZ += LandingHeight;
        if (Creature* anguish = me->SummonCreature(NPC_EMBODIED_ANGUISH, spot, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 2000))
            anguish->GetMotionMaster()->MoveJump(PointFrom(me->GetPosition(), 6.0f, me->GetOrientation()), 5.0f, 5.0f,
                POINT_LANDED);
    }

    void OnMeasuresEnd() override
    {
        me->RemoveAurasDueToSpell(SPELL_ANGUISH_KNEEL);
        summons.DespawnAll();
    }

    bool AreFearsAlive() const override
    {
        return CountAlive(NPC_EMBODIED_ANGUISH) != 0;
    }

    void OnLotus() override
    {
        DCPandaria::SayIfText(me, HE_LOTUS);
        DCPandaria::SayIfText(me, HE_LOTUS_ANNOUNCE);
        ClearAbilities();
        RemoveAuraFromPlayers(me, SPELL_GARROTE);
    }

private:
    void ClearAbilities()
    {
        if (_fixateTime)
            EndFixate();
        SetPoison(Poison::None);
        _poisoned.Clear();
        summons.DespawnEntry(WORLD_TRIGGER);
        _pools.clear();
    }

    void SetPoison(Poison poison)
    {
        _poison = poison;
        if (poison != Poison::Instant)
            RemoveAuraFor(me, SPELL_INSTANT_POISON);
        if (poison != Poison::Noxious)
            RemoveAuraFor(me, SPELL_NOXIOUS_POISON);
    }

    void SpendPoison(Player* player)
    {
        if (_poison == Poison::Instant)
            DoCast(player, SPELL_INSTANT_POISON_DAMAGE, true);
        else if (_poison == Poison::Noxious && _pools.size() < (Is25ManRaid() ? 18u : 12u))
        {
            Position spot = PointFrom(player->GetPosition(), frand(0.0f, 1.5f), frand(0.0f, 2.0f * float(M_PI)));
            if (Creature* pool = PlaceMark(me, spot, 45s, SPELL_NOXIOUS_POISON_POOL))
                _pools.push_back(pool->GetGUID());
        }
    }

    // Behind each of them for a moment, and a bleeding that ends with his next measures.
    void Shadowstep()
    {
        for (Player* player : PickVictims(me, ArenaRadius, Is25ManRaid() ? 3 : 1, SPELL_GARROTE))
        {
            float x, y, z;
            player->GetClosePoint(x, y, z, me->GetObjectSize(), 1.5f, float(M_PI));
            me->NearTeleportTo(x, y, z, player->GetOrientation());
            DoCast(player, SPELL_GARROTE, true);
            if (IsHeroic())
                SpendPoison(player);
        }
    }

    // It stuns whoever looks at him, and then he runs after somebody else.
    void Gouge()
    {
        Player* victim = me->GetVictim() ? me->GetVictim()->ToPlayer() : nullptr;
        if (!victim)
            return;

        bool const isFacing = IsBot(victim) ? roll_chance_i(50) : victim->HasInArc(2.5f, me);
        if (!isFacing)
        {
            DoCast(victim, SPELL_GOUGE_KNOCK_BACK, true);
            return;
        }

        DoCast(victim, SPELL_GOUGE_STUN, true);
        Player* target = PickFarFighter(me, ProtectorsCenter, ArenaRadius);
        if (!target || target == victim)
            return;

        _fixateTime = FixateTime;
        me->AddAura(SpellFor(me, SPELL_FIXATE), me);
        me->GetThreatMgr().AddThreat(target, 1.0f);
        me->GetThreatMgr().FixateTarget(target);
    }

    void EndFixate()
    {
        _fixateTime = 0;
        RemoveAuraFor(me, SPELL_FIXATE);
        me->GetThreatMgr().ClearFixate();
    }

    Poison _poison = Poison::None;
    ObjectGuid _poisoned;
    GuidVector _pools;
    uint32 _fixateTime = 0;
    uint32 _hitTime = 0;
    uint32 _poolTime = 0;
};

// 71480 - Sun Tenderheart: she stands and casts.
struct boss_soo_sun_tenderheart : public boss_soo_protector_base
{
    boss_soo_sun_tenderheart(Creature* creature) : boss_soo_protector_base(creature)
    {
        me->SetCombatMovement(false);
    }

    void Reset() override
    {
        boss_soo_protector_base::Reset();
        _calamities = 0;
        _banes.clear();
    }

    void OnSpellCast(SpellInfo const* spellInfo) override
    {
        boss_soo_protector_base::OnSpellCast(spellInfo);
        if (spellInfo->Id == SpellFor(me, SPELL_SHADOW_WORD_BANE))
        {
            for (Player* player : PickVictims(me, ArenaRadius, Is25ManRaid() ? 5 : 2, SPELL_SHADOW_WORD_BANE_AURA))
            {
                DoCast(player, SPELL_SHADOW_WORD_BANE_AURA, true);
                _banes.push_back({ player->GetGUID(), 3, 0 });
            }
        }
        else if (spellInfo->Id == SpellFor(me, SPELL_CALAMITY))
            Calamity();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_SHA_SEAR:
                DoCastSelf(SPELL_SHA_SEAR);
                events.ScheduleEvent(EVENT_SHA_SEAR, 3s);
                break;
            case EVENT_SHADOW_WORD_BANE:
                DoCastSelf(SPELL_SHADOW_WORD_BANE);
                if (IsHeroic())
                    events.ScheduleEvent(EVENT_SHADOW_WORD_BANE, 13s, 20s);
                else
                    events.ScheduleEvent(EVENT_SHADOW_WORD_BANE, 18s, 25s);
                break;
            case EVENT_CALAMITY:
                if (HasToWait())
                {
                    events.ScheduleEvent(EVENT_CALAMITY, 2s);
                    break;
                }
                DCPandaria::SayIfText(me, SUN_CALAMITY);
                DCPandaria::SayIfText(me, SUN_CALAMITY_ANNOUNCE);
                DoCastSelf(SPELL_CALAMITY);
                events.ScheduleEvent(EVENT_CALAMITY, 40s);
                break;
            default:
                break;
        }
    }

protected:
    bool HasMelee() const override
    {
        return false;
    }

    void ScheduleAbilities() override
    {
        events.ScheduleEvent(EVENT_SHA_SEAR, 2s);
        events.ScheduleEvent(EVENT_SHADOW_WORD_BANE, 15s);
        events.ScheduleEvent(EVENT_CALAMITY, 31s);
    }

    // The first three ticks of a Bane jump on to somebody who has none. What has jumped does not jump again.
    void UpdateAbilities(uint32 diff) override
    {
        if (_banes.empty())
            return;

        std::erase_if(_banes, [this](Bane const& bane)
        {
            Player* player = ObjectAccessor::GetPlayer(*me, bane.player);
            return !bane.jumps || !player || !player->IsAlive() || !HasAuraFor(player, SPELL_SHADOW_WORD_BANE_AURA);
        });

        for (Bane& bane : _banes)
        {
            bane.time += diff;
            if (bane.time < 3 * IN_MILLISECONDS)
                continue;

            bane.time = 0;
            --bane.jumps;
            for (Player* next : PickVictims(me, ArenaRadius, 1, SPELL_SHADOW_WORD_BANE_AURA))
                me->AddAura(SpellFor(me, SPELL_SHADOW_WORD_BANE_AURA), next);
        }
    }

    void OnMeasuresStart() override
    {
        DCPandaria::SayIfText(me, SUN_MEASURES_ANNOUNCE);
        DCPandaria::SayIfText(me, SUN_MEASURES);
        _calamities = 0;
        RemoveAuraFor(me, SPELL_CALAMITY_STACKS);
        me->AddAura(SPELL_DARK_MEDITATION_VISUAL, me);
        DoCastSelf(SPELL_DARK_MEDITATION, true);

        // They come down on opposite sides of her.
        float const angle = frand(0.0f, 2.0f * float(M_PI));
        SummonEmotion(NPC_EMBODIED_DESPAIR, angle);
        SummonEmotion(NPC_EMBODIED_DESPERATION, angle + float(M_PI));
    }

    void OnMeasuresSecond() override
    {
        for (Player* player : GetFighters(me->GetMap(), ProtectorsCenter, ArenaRadius))
        {
            if (IsBot(player) || player->IsWithinDist2d(me, FieldRadius))
                HoldAura(me, player, SPELL_MEDITATIVE_FIELD, 1500ms);
            StrikeWith(me, player, SPELL_DARK_MEDITATION_DAMAGE);
        }
    }

    void OnMeasuresEnd() override
    {
        me->RemoveAurasDueToSpell(SPELL_DARK_MEDITATION_VISUAL);
        me->RemoveAurasDueToSpell(SPELL_DARK_MEDITATION);
        RemoveAuraFromPlayers(me, SPELL_MEDITATIVE_FIELD);
        summons.DespawnAll();
    }

    bool AreFearsAlive() const override
    {
        return CountAlive(NPC_EMBODIED_DESPAIR) || CountAlive(NPC_EMBODIED_DESPERATION);
    }

    void OnLotus() override
    {
        DCPandaria::SayIfText(me, SUN_LOTUS);
        DCPandaria::SayIfText(me, SUN_LOTUS_ANNOUNCE);
        _calamities = 0;
        RemoveAuraFor(me, SPELL_CALAMITY_STACKS);
    }

private:
    struct Bane
    {
        ObjectGuid player;
        uint8 jumps;
        uint32 time;
    };

    // A part of everybody's health, on heroic more each time, and the end of all Banes.
    void Calamity()
    {
        int32 const percent = ValueOf(me, SPELL_CALAMITY_DAMAGE) + (IsHeroic() ? 10 * _calamities : 0);
        for (Player* player : GetFighters(me->GetMap(), ProtectorsCenter, ArenaRadius))
        {
            StrikeFor(me, player, SPELL_CALAMITY_DAMAGE, int32(player->CountPctFromMaxHealth(percent)));
            RemoveAuraFor(player, SPELL_SHADOW_WORD_BANE_AURA);
        }

        ++_calamities;
        if (IsHeroic())
            DoCastSelf(SPELL_CALAMITY_STACKS, true);
    }

    void SummonEmotion(uint32 entry, float angle)
    {
        Position const target = PointFrom(ProtectorsCenter, EmotionDistance, angle);
        Position spot = PointFrom(ProtectorsCenter, 2.0f, angle);
        spot.m_positionZ += LandingHeight;
        if (Creature* emotion = me->SummonCreature(entry, spot, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 2000))
            emotion->GetMotionMaster()->MoveJump(target, 15.0f, 15.0f, POINT_LANDED);
    }

    int32 _calamities = 0;
    std::vector<Bane> _banes;
};

// The fears the protectors send into the fight: they come down from above and cannot be fought before they land.
struct npc_soo_embodied_base : public ScriptedAI
{
    npc_soo_embodied_base(Creature* creature) :
        ScriptedAI(creature), instance(creature->GetInstanceScript()), summons(creature) { }

    void Reset() override
    {
        events.Reset();
        summons.DespawnAll();
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        MakeSteadfast(me);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        // They only leave with the protector who sent them.
        if (instance->GetBossState(DATA_FALLEN_PROTECTORS) == IN_PROGRESS)
            me->SetInCombatWithZone();
        else
        {
            CreatureAI::EnterEvadeMode(why);
            me->DespawnOrUnsummon(1ms);
        }
    }

    void MovementInform(uint32 /*type*/, uint32 pointId) override
    {
        if (pointId == POINT_LANDED)
            Land();
    }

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
        events.Reset();
        summons.DespawnAll();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!_hasLanded)
        {
            // The jump may be lost.
            _airTime += diff;
            if (_airTime >= 4000)
                Land();
            return;
        }

        if (!UpdateVictim())
            return;

        events.Update(diff);
        UpdateFear(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (events.ExecuteEvent() == EVENT_ADD_SPELL)
            CastFear();

        if (HasMelee() && !me->HasUnitState(UNIT_STATE_CASTING))
            DoMeleeAttackIfReady();
    }

protected:
    virtual void OnLanded() = 0;
    virtual void CastFear() { }
    virtual void UpdateFear(uint32 /*diff*/) { }
    virtual bool HasMelee() const { return true; }

    InstanceScript* instance;
    SummonList summons;

private:
    void Land()
    {
        if (_hasLanded || !me->IsAlive())
            return;

        _hasLanded = true;
        me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        me->SetReactState(REACT_AGGRESSIVE);
        me->SetInCombatWithZone();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        OnLanded();
    }

    bool _hasLanded = false;
    uint32 _airTime = 0;
};

// Misery, Sorrow and Gloom share their health on heroic.
struct npc_soo_rook_fear_base : public npc_soo_embodied_base
{
    npc_soo_rook_fear_base(Creature* creature) : npc_soo_embodied_base(creature) { }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*mask*/) override
    {
        if (!IsHeroic() || !damage || attacker == me)
            return;

        if (_others.empty())
            FindOthers();
        for (ObjectGuid const& guid : _others)
            if (Creature* other = me->GetMap()->GetCreature(guid))
                if (other->IsAlive())
                    ShareDamage(other, damage);
    }

private:
    // Rook has called them all at once.
    void FindOthers()
    {
        std::list<Creature*> fears;
        me->GetCreatureListWithEntryInGrid(fears, { NPC_EMBODIED_SORROW, NPC_EMBODIED_MISERY, NPC_EMBODIED_GLOOM },
            2.0f * ArenaRadius);
        for (Creature* fear : fears)
            if (fear != me)
                _others.push_back(fear->GetGUID());
    }

    GuidVector _others;
};

// 71476 - Embodied Misery: defiles the ground in front of it.
struct npc_soo_embodied_misery : public npc_soo_rook_fear_base
{
    npc_soo_embodied_misery(Creature* creature) : npc_soo_rook_fear_base(creature) { }

    void OnSpellCast(SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id != SpellFor(me, SPELL_DEFILED_GROUND))
            return;

        // The oldest of four gives way.
        if (_grounds.size() >= 4)
        {
            if (Creature* oldest = me->GetMap()->GetCreature(_grounds.front()))
                oldest->DespawnOrUnsummon(1ms);
            _grounds.erase(_grounds.begin());
        }

        if (Creature* ground = PlaceMark(me, PointFrom(me->GetPosition(), 1.0f, me->GetOrientation()), 60s,
            SPELL_DEFILED_GROUND_AREA))
            _grounds.push_back(ground->GetGUID());
    }

protected:
    void OnLanded() override
    {
        events.ScheduleEvent(EVENT_ADD_SPELL, 8s);
    }

    void CastFear() override
    {
        DoCastVictim(SPELL_DEFILED_GROUND);
        events.ScheduleEvent(EVENT_ADD_SPELL, 10500ms);
    }

    void UpdateFear(uint32 diff) override
    {
        _groundTime += diff;
        if (_groundTime < IN_MILLISECONDS)
            return;

        _groundTime = 0;
        if (_grounds.empty())
            return;

        std::vector<Creature*> grounds;
        for (ObjectGuid const& guid : _grounds)
            if (Creature* ground = me->GetMap()->GetCreature(guid))
                grounds.push_back(ground);

        for (Player* player : GetFighters(me->GetMap(), ProtectorsCenter, ArenaRadius))
            if (std::any_of(grounds.begin(), grounds.end(), [player](Creature* ground)
                { return ground->IsWithinDist2d(player, DefiledRadius) && ground->HasInArc(DefiledArc, player); }))
                StrikeSparing(me, player, SPELL_DEFILED_GROUND_DAMAGE, 4);
    }

private:
    GuidVector _grounds;
    uint32 _groundTime = 0;
};

// 71481 - Embodied Sorrow: a strike that several players have to share.
struct npc_soo_embodied_sorrow : public npc_soo_rook_fear_base
{
    npc_soo_embodied_sorrow(Creature* creature) : npc_soo_rook_fear_base(creature)
    {
        me->SetCombatMovement(false);
    }

protected:
    void OnLanded() override
    {
        events.ScheduleEvent(EVENT_ADD_SPELL, 6s);
    }

    void CastFear() override
    {
        for (Player* player : PickVictims(me, 100.0f, 1))
            DoCast(player, SPELL_INFERNO_STRIKE);
        events.ScheduleEvent(EVENT_ADD_SPELL, 9500ms);
    }

    bool HasMelee() const override
    {
        return false;
    }
};

// 71477 - Embodied Gloom: Corruption Shock, on heroic Corruption Chain. It walks only while somebody keeps it from
// casting.
struct npc_soo_embodied_gloom : public npc_soo_rook_fear_base
{
    npc_soo_embodied_gloom(Creature* creature) : npc_soo_rook_fear_base(creature) { }

    void OnSpellCast(SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id == SpellFor(me, SPELL_CORRUPTION_SHOCK))
        {
            for (Player* player : PickVictims(me, 100.0f, Is25ManRaid() ? 5 : 2))
                DoCast(player, SPELL_CORRUPTION_SHOCK_MISSILE, true);
        }
        else if (spellInfo->Id == SpellFor(me, SPELL_CORRUPTION_CHAIN))
        {
            for (Player* player : PickVictims(me, 100.0f, 1))
                DoCast(player, SPELL_CORRUPTION_CHAIN_DAMAGE, true);
        }
    }

protected:
    void OnLanded() override
    {
        events.ScheduleEvent(EVENT_ADD_SPELL, 1500ms);
    }

    void CastFear() override
    {
        DoCastSelf(IsHeroic() ? SPELL_CORRUPTION_CHAIN : SPELL_CORRUPTION_SHOCK);
        events.ScheduleEvent(EVENT_ADD_SPELL, 3s);
    }
};

// 71478 - Embodied Anguish: hunts whoever wears its mark, and nobody can hold it.
struct npc_soo_embodied_anguish : public npc_soo_embodied_base
{
    npc_soo_embodied_anguish(Creature* creature) : npc_soo_embodied_base(creature) { }

    void Reset() override
    {
        npc_soo_embodied_base::Reset();
        me->ApplySpellImmune(0, IMMUNITY_STATE, SPELL_AURA_MOD_TAUNT, true);
        me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_ATTACK_ME, true);
    }

    // The player who wears the mark has passed it on (143842).
    void SetGUID(ObjectGuid const& guid, int32 id) override
    {
        if (id != GUID_MARK || !me->IsAlive())
            return;

        if (Player* player = ObjectAccessor::GetPlayer(*me, guid))
            SetMark(player, true);
    }

    ObjectGuid GetGUID(int32 id) const override
    {
        return id == GUID_MARK ? _mark : ObjectGuid::Empty;
    }

    void DamageDealt(Unit* victim, uint32& damage, DamageEffectType type, SpellSchoolMask /*mask*/) override
    {
        if (type == DIRECT_DAMAGE && damage && victim->IsPlayer())
            _isWeakening = true;
    }

    void JustDied(Unit* killer) override
    {
        npc_soo_embodied_base::JustDied(killer);
        RemoveAuraFromPlayers(me, SPELL_MARK_OF_ANGUISH);
        RemoveAuraFromPlayers(me, SPELL_SHADOW_WEAKNESS);
    }

protected:
    void OnLanded() override
    {
        PickMark(false);
    }

    void UpdateFear(uint32 diff) override
    {
        _secondTime += diff;
        if (_secondTime < IN_MILLISECONDS)
            return;

        _secondTime = 0;
        Player* marked = ObjectAccessor::GetPlayer(*me, _mark);
        if (!marked || !marked->IsAlive() || !HasAuraFor(marked, SPELL_MARK_OF_ANGUISH)
            || !marked->IsWithinDist2d(&ProtectorsCenter, ArenaRadius))
        {
            // Dead, gone or logged out: it takes somebody else.
            PickMark(true);
            return;
        }

        if (_isWeakening)
        {
            _isWeakening = false;
            me->AddAura(SpellFor(me, SPELL_SHADOW_WEAKNESS), marked);
        }

        // Normal: the core counts the weakness. Heroic: its aura is a dummy.
        int32 damage = ValueOf(me, SPELL_MARK_OF_ANGUISH_DAMAGE);
        if (IsHeroic())
            if (Aura const* weakness = GetAuraFor(marked, SPELL_SHADOW_WEAKNESS))
                AddPct(damage, ValueOf(me, SPELL_SHADOW_WEAKNESS) * weakness->GetStackAmount());
        StrikeFor(me, marked, SPELL_MARK_OF_ANGUISH_DAMAGE, SpareBot(marked, damage, 12));

        if (++_markTime >= (IsBot(marked) ? MarkTimeBot : MarkTimePlayer))
            PickMark(true);
    }

private:
    void PickMark(bool passed)
    {
        Player* target = nullptr;
        for (Player* player : PickVictims(me, 2.0f * ArenaRadius, 40))
            if (player->GetGUID() != _mark && player->IsWithinDist2d(&ProtectorsCenter, ArenaRadius))
            {
                if (!target)
                    target = player;
                if (!IsHealer(player))
                {
                    target = player;
                    break;
                }
            }

        if (target)
            SetMark(target, passed);
        else if (Player* marked = ObjectAccessor::GetPlayer(*me, _mark))
        {
            // Nobody else is left: whoever has it keeps it.
            _markTime = 0;
            if (marked->IsAlive() && !HasAuraFor(marked, SPELL_MARK_OF_ANGUISH))
                SetMark(marked, false);
        }
    }

    void SetMark(Player* player, bool passed)
    {
        RemoveAuraFromPlayers(me, SPELL_MARK_OF_ANGUISH);
        _mark = player->GetGUID();
        _markTime = 0;
        _isWeakening = false;
        me->AddAura(SpellFor(me, SPELL_MARK_OF_ANGUISH), player);
        player->CastSpell(player, SPELL_DEBILITATION, true);
        me->GetThreatMgr().AddThreat(player, 1.0f);
        me->GetThreatMgr().FixateTarget(player);

        // Everybody suffers a little each time it goes on.
        if (passed)
            for (Player* fighter : GetFighters(me->GetMap(), ProtectorsCenter, ArenaRadius))
                me->AddAura(SpellFor(me, SPELL_SHADOW_WEAKNESS), fighter);
    }

    ObjectGuid _mark;
    uint32 _markTime = 0;                       // seconds
    uint32 _secondTime = 0;
    bool _isWeakening = false;
};

// 71474 - Embodied Despair, 71482 - Embodied Desperation: stand and call spawns.
struct npc_soo_embodied_emotion : public npc_soo_embodied_base
{
    npc_soo_embodied_emotion(Creature* creature) : npc_soo_embodied_base(creature),
        _isDespair(creature->GetEntry() == NPC_EMBODIED_DESPAIR)
    {
        me->SetCombatMovement(false);
    }

    void JustSummoned(Creature* summon) override
    {
        npc_soo_embodied_base::JustSummoned(summon);
        summon->SetInCombatWithZone();
    }

protected:
    void OnLanded() override
    {
        me->SummonCreature(_isDespair ? NPC_DESPAIR_SPAWN : NPC_DESPERATION_SPAWN, me->GetPosition(),
            TEMPSUMMON_CORPSE_TIMED_DESPAWN, 2000);
        events.ScheduleEvent(EVENT_ADD_SPELL, 500ms);
    }

    void CastFear() override
    {
        if (summons.size() < (Is25ManRaid() ? 6u : 3u))
            DoCastSelf(_isDespair ? SPELL_MANIFEST_DESPAIR : SPELL_MANIFEST_DESPERATION);
        events.ScheduleEvent(EVENT_ADD_SPELL, 5s, 7s);
    }

    bool HasMelee() const override
    {
        return false;
    }

private:
    bool const _isDespair;
};

// 71712 - Despair Spawn, 71993 - Desperation Spawn: what hurts them hurts their maker as well.
struct npc_soo_manifested_emotion : public ScriptedAI
{
    npc_soo_manifested_emotion(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(WorldObject* summoner) override
    {
        _maker = summoner->GetGUID();
        me->SetCorpseDelay(2);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*mask*/) override
    {
        if (!damage || attacker == me)
            return;

        if (Creature* maker = me->GetMap()->GetCreature(_maker))
            if (maker->IsAlive())
                ShareDamage(maker, std::min(damage, me->GetHealth()));
    }

    void UpdateAI(uint32 /*diff*/) override
    {
        if (UpdateVictim())
            DoMeleeAttackIfReady();
    }

private:
    ObjectGuid _maker;
};

// 144397 - Vengeful Strikes: only players, and bots that stand beside the target get a part of it.
class spell_soo_vengeful_strikes : public SpellScript
{
    PrepareSpellScript(spell_soo_vengeful_strikes);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject* target) { return !target->IsPlayer(); });
    }

    void SpareBots()
    {
        Unit* target = GetHitUnit();
        if (target && GetHitDamage() > 0 && target != GetCaster()->GetVictim())
            SetHitDamage(SpareBot(target, GetHitDamage(), 5));
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_soo_vengeful_strikes::FilterTargets, EFFECT_1,
            TARGET_UNIT_CONE_ENEMY_104);
        OnHit += SpellHitFn(spell_soo_vengeful_strikes::SpareBots);
    }
};

// 143962 - Inferno Strike: four (25: nine) times the damage, divided by those who stand in it.
class spell_soo_inferno_strike : public SpellScript
{
    PrepareSpellScript(spell_soo_inferno_strike);

    void ShareAmongPlayers(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject* target) { return !target->IsPlayer(); });

        // Bots do not gather: as many as are needed count as being there.
        std::size_t const needed = std::size_t(std::max(GetSpellInfo()->Effects[EFFECT_0].CalcValue(), 0)) + 1;
        if (targets.size() < needed)
        {
            std::vector<Player*> bots = GetFighters(GetCaster()->GetMap(), ProtectorsCenter, ArenaRadius);
            std::erase_if(bots, [&targets](Player* player)
            {
                return !IsBot(player) || std::find(targets.begin(), targets.end(), player) != targets.end();
            });
            Acore::Containers::RandomShuffle(bots);
            for (Player* bot : bots)
                if (targets.size() < needed)
                    targets.push_back(bot);
        }

        _count = int32(targets.size());
    }

    void SetDamage(SpellEffIndex /*effIndex*/)
    {
        if (_count)
            SetHitDamage(GetHitDamage() * GetSpellInfo()->Effects[EFFECT_0].CalcValue() / _count);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_soo_inferno_strike::ShareAmongPlayers, EFFECT_1,
            TARGET_UNIT_DEST_AREA_ENEMY);
        OnEffectHitTarget += SpellEffectFn(spell_soo_inferno_strike::SetDamage, EFFECT_1, SPELL_EFFECT_SCHOOL_DAMAGE);
    }

    int32 _count = 0;
};

// 143842 - Mark of Anguish, the extra button of whoever wears the mark: it goes to the player he has chosen.
class spell_soo_mark_of_anguish_pass : public SpellScript
{
    PrepareSpellScript(spell_soo_mark_of_anguish_pass);

    SpellCastResult CheckTarget()
    {
        Unit* target = GetExplTargetUnit();
        if (!target || !target->IsPlayer() || target == GetCaster() || !target->IsAlive())
            return SPELL_FAILED_BAD_TARGETS;

        return HasAuraFor(GetCaster(), SPELL_MARK_OF_ANGUISH) ? SPELL_CAST_OK : SPELL_FAILED_CASTER_AURASTATE;
    }

    void PassOn()
    {
        InstanceScript* instance = GetCaster()->GetInstanceScript();
        Unit* target = GetExplTargetUnit();
        if (!instance || !target)
            return;

        if (Creature* anguish = FindCreature(instance, DATA_EMBODIED_ANGUISH))
            if (anguish->IsAIEnabled && anguish->AI()->GetGUID(GUID_MARK) == GetCaster()->GetGUID())
                anguish->AI()->SetGUID(target->GetGUID(), GUID_MARK);
    }

    void Register() override
    {
        OnCheckCast += SpellCheckCastFn(spell_soo_mark_of_anguish_pass::CheckTarget);
        AfterCast += SpellCastFn(spell_soo_mark_of_anguish_pass::PassOn);
    }
};

void AddSC_boss_soo_fallen_protectors_dc()
{
    RegisterSoOCreatureAI(boss_soo_rook_stonetoe);
    RegisterSoOCreatureAI(boss_soo_he_softfoot);
    RegisterSoOCreatureAI(boss_soo_sun_tenderheart);
    RegisterSoOCreatureAI(npc_soo_embodied_misery);
    RegisterSoOCreatureAI(npc_soo_embodied_sorrow);
    RegisterSoOCreatureAI(npc_soo_embodied_gloom);
    RegisterSoOCreatureAI(npc_soo_embodied_anguish);
    RegisterSoOCreatureAI(npc_soo_embodied_emotion);
    RegisterSoOCreatureAI(npc_soo_manifested_emotion);
    RegisterSpellScript(spell_soo_vengeful_strikes);
    RegisterSpellScript(spell_soo_inferno_strike);
    RegisterSpellScript(spell_soo_mark_of_anguish_pass);
}
