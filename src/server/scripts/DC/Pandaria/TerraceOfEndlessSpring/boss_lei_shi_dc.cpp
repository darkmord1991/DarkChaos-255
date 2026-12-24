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
 * Terrace of Endless Spring: Lei Shi, and the protectors around her pool.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/TerraceOfEndlessSpring/boss_lei_shi.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   boss_lei_shi                       creature 62983
 *   npc_animated_protector             creature 62995
 *   npc_lei_shi_hidden                 creature 63099
 *   npc_lei_shi_corrupted_protector    creature 63275
 *   npc_parasitoid_sha                 creature 64346
 *   npc_lei_shi_reflection             creature 71095
 *   spell_tes_get_away                 123467
 *
 * The fight: she stands in her pool and sprays. Get Away! and Hide take turns; at 80, 60, 40 and 20 % she shields
 * herself until one of the Animated Protectors is dead. At 2 % she gives up and leads the raid to the Sha of Fear.
 *
 * DC deltas vs LoA:
 *   * Get Away! does not push: this client knows no steady wind, and knockbacks would break every cast. What is left is
 *     its other half: whoever runs towards her takes half the damage. Bots always take half.
 *   * Hide is stealth, so only spells that hit an area find her, as in MoP. It ends by itself after 30 seconds. Bots
 *     search as well: ten bots find her in about ten seconds.
 *   * Protect ends after 90 seconds at the latest, in case nobody can reach a protector.
 *   * The Parasitoid Sha does not ride its victim. It runs at one player of its choice, leaves its poison and is gone.
 *   * Scary Fog (heroic) is worked out by her, every ten seconds, for everybody 21 yards or more from the centre of the
 *     pool. It does not jump from one player to the next. Bots do not know the line; it stops at five stacks for them.
 *   * A Corrupted Protector disperses (and heals) at most twice in a fight, so a slow group can still kill it.
 */

#include "Creature.h"
#include "InstanceScript.h"
#include "PassiveAI.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "terrace_of_endless_spring_dc.h"
#include <array>
#include <utility>

using namespace TerraceOfEndlessSpring;

namespace
{
enum LeiShiSpells
{
    SPELL_AFRAID                    = 123181,
    SPELL_SPRAY                     = 123121,
    SPELL_HIDE                      = 123244,
    SPELL_GET_AWAY                  = 123461,
    SPELL_PROTECT                   = 123250,
    SPELL_SCARY_FOG                 = 123705,
    SPELL_SCARY_FOG_STACKS          = 123712,
    SPELL_TRANSFORM                 = 127535,

    // Animated Protector
    SPELL_PROTECTOR_ASLEEP          = 123493,
    SPELL_PROTECTOR_AWAKE           = 123505,

    // Corrupted Protector
    SPELL_DISPERSE                  = 123610,

    // Parasitoid Sha
    SPELL_PARASITIC_CLUTCH          = 125652,

    // Reflection
    SPELL_CLOUDED_IMPACT            = 123625
};

enum LeiShiEvents
{
    EVENT_SPRAY = 1,
    EVENT_SPECIAL,
    EVENT_PARASITOID,
    EVENT_SCARY_FOG,

    // The way to the Sha of Fear
    EVENT_OUTRO_POOL,
    EVENT_OUTRO_STAIRS,
    EVENT_OUTRO_TERRACE,
    EVENT_OUTRO_END,

    // Helpers
    EVENT_DISPERSE,
    EVENT_CONTACT,
    EVENT_RIPPLE_1,
    EVENT_RIPPLE_2,
    EVENT_APPEAR
};

enum LeiShiTexts
{
    SAY_AGGRO           = 1,
    EMOTE_HIDE          = 2,
    SAY_GET_AWAY        = 3,
    SAY_SLAY            = 4,
    SAY_INTRO           = 5,
    SAY_DEFEATED        = 6,
    SAY_OUTRO_1         = 7,
    SAY_OUTRO_2         = 8,

    // Reflection
    EMOTE_RIPPLE_1      = 0,
    EMOTE_RIPPLE_2      = 1,
    EMOTE_APPEAR        = 2
};

enum LeiShiPoints
{
    POINT_POOL = 1,
    POINT_STAIRS,
    POINT_TERRACE
};

enum class LeiShiPhase
{
    Open,           // she only sprays
    GetAway,
    Hidden,
    Protected,
    Freed
};

Position const PoolCenter = { -1017.93f, -2911.3f, 19.902f, 4.74f };
float const PoolRadius = 80.0f;
float const FogDistance = 21.0f;
uint32 const BerserkTime = 600000;
uint32 const ProtectTime = 90000;

std::array<Position, 4> const HidePlaces =
{{
    {  -990.678f, -2890.043f, 19.172f, 3.781f },
    {  -994.835f, -2933.835f, 19.172f, 2.377f },
    { -1041.316f, -2932.840f, 19.172f, 0.733f },
    { -1045.101f, -2890.742f, 19.172f, 5.646f }
}};

std::array<Position, 2> const ParasitoidPlaces =
{{
    { -1056.78f, -2950.57f, 2.29f, 5.63f },
    {  -979.63f, -2949.90f, 2.29f, 3.70f }
}};

Position const PoolSide  = { -1018.36f, -2880.54f, 19.64f, 4.71f };
Position const StairsTop = { -1018.20f, -2851.89f, 38.09f, 1.56f };
Position const Terrace   = { -1017.80f, -2771.90f, 38.09f, 4.71f };

// A spell of a player or his pet that does damage and hits an area.
bool IsAreaAttack(Unit const* caster, SpellInfo const* spellInfo)
{
    return caster && caster->IsControlledByPlayer() && spellInfo->IsAffectingArea()
        && (spellInfo->HasEffect(SPELL_EFFECT_SCHOOL_DAMAGE) || spellInfo->HasEffect(SPELL_EFFECT_WEAPON_DAMAGE)
            || spellInfo->HasEffect(SPELL_EFFECT_NORMALIZED_WEAPON_DMG)
            || spellInfo->HasEffect(SPELL_EFFECT_WEAPON_PERCENT_DAMAGE)
            || spellInfo->HasEffect(SPELL_EFFECT_WEAPON_DAMAGE_NOSCHOOL));
}
}

// 62983 - Lei Shi
struct boss_lei_shi : public DCPandariaTES::TESBossAI
{
    boss_lei_shi(Creature* creature) : DCPandariaTES::TESBossAI(creature, DATA_LEI_SHI, PoolCenter, PoolRadius) { }

    void InitializeAI() override
    {
        me->SetCombatMovement(false);
        DCPandariaTES::MakeProp(me);
        // Beaten before the instance was loaded: she lives, and BossAI::Reset would wipe the saved DONE.
        if (instance->IsBossDone(DATA_LEI_SHI))
        {
            _phase = LeiShiPhase::Freed;
            return;
        }

        BossAI::InitializeAI();
        if (instance->GetData(DATA_REFLECTION) == DONE)
            MakeReady();
    }

    void Reset() override
    {
        if (_phase == LeiShiPhase::Freed)
            return;

        BossAI::Reset();
        _phase = LeiShiPhase::Open;
        _freed = false;
        _berserk = false;
        _fightTime = 0;
        _afraid = 0;
        _nextProtect = 80;
        _hideNext = roll_chance_i(50);
        for (uint32 spellId : { SPELL_AFRAID, SPELL_HIDE, SPELL_GET_AWAY, SPELL_PROTECT })
            DCPandariaTES::RemoveAuraFor(me, spellId);
        SendToProtectors(ACTION_PROTECTOR_SLEEP);
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_LEI_SHI_APPEAR:
                Talk(SAY_INTRO);
                MakeReady();
                break;
            case ACTION_PROTECTOR_SLEEP:
                // One of the protectors died.
                if (_phase == LeiShiPhase::Protected)
                    EndProtect();
                break;
            default:
                break;
        }
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        if (instance->GetBossState(DATA_LEI_SHI) != IN_PROGRESS)
            return;

        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        Talk(SAY_AGGRO);
        events.ScheduleEvent(EVENT_SPRAY, 400ms);
        events.ScheduleEvent(EVENT_PARASITOID, 20s);
        events.ScheduleEvent(EVENT_SPECIAL, 30s);
        if (IsHeroic())
            events.ScheduleEvent(EVENT_SCARY_FOG, 10s);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        if (_phase == LeiShiPhase::Freed)
            return;

        ClearPlayers();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        me->InterruptNonMeleeSpells(true);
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

    void SpellHit(Unit* caster, SpellInfo const* spellInfo) override
    {
        if (_phase == LeiShiPhase::Hidden && IsAreaAttack(caster, spellInfo))
            FindHer();
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*mask*/) override
    {
        if (_phase == LeiShiPhase::Freed)
        {
            damage = 0;
            return;
        }

        if (me->GetHealth() > damage && me->GetHealth() - damage > me->CountPctFromMaxHealth(2))
            return;

        // She yields. The rest follows in the next update, out of the reach of the spell.
        damage = 0;
        _freed = true;
    }

    void JustDied(Unit* /*killer*/) override
    {
        // Only by a game master's hand.
        if (_phase != LeiShiPhase::Freed)
            Finish();
    }

    void MovementInform(uint32 type, uint32 pointId) override
    {
        if (type != POINT_MOTION_TYPE || _phase != LeiShiPhase::Freed)
            return;

        if (pointId == POINT_POOL)
            events.RescheduleEvent(EVENT_OUTRO_STAIRS, 500ms);
        else if (pointId == POINT_TERRACE)
            events.RescheduleEvent(EVENT_OUTRO_END, 1s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (std::exchange(_freed, false))
        {
            Finish();
            return;
        }

        if (_phase == LeiShiPhase::Freed)
        {
            events.Update(diff);
            while (uint32 const eventId = events.ExecuteEvent())
                UpdateOutro(eventId);
            return;
        }

        if (!UpdateVictim())
            return;

        if (IsAbandoned(diff))
        {
            EnterEvadeMode(EVADE_REASON_NO_HOSTILES);
            return;
        }

        UpdateTimers(diff);
        UpdatePhase(diff);
        if (_phase == LeiShiPhase::Hidden)
            return;

        events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 const eventId = events.ExecuteEvent())
        {
            ExecuteEvent(eventId);
            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }
    }

private:
    void MakeReady()
    {
        me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
        me->SetReactState(REACT_AGGRESSIVE);
    }

    void UpdateTimers(uint32 diff)
    {
        _fightTime += diff;
        if (_fightTime >= BerserkTime && !_berserk)
        {
            _berserk = true;
            DoCastSelf(SPELL_BERSERK, true);
        }

        // The more afraid, the faster: 8 % for every 10 % of her health lost.
        uint8 const afraid = uint8((100.0f - me->GetHealthPct()) / 10.0f);
        if (afraid > _afraid)
        {
            _afraid = afraid;
            SetAfraid(me);
        }
    }

    void SetAfraid(Creature* target)
    {
        Aura* aura = target->GetAura(SPELL_AFRAID);
        if (!aura)
            aura = target->AddAura(SPELL_AFRAID, target);
        if (AuraEffect* haste = aura ? aura->GetEffect(EFFECT_0) : nullptr)
            haste->ChangeAmount(8 * _afraid);
    }

    void UpdatePhase(uint32 diff)
    {
        _phaseTime += diff;
        switch (_phase)
        {
            case LeiShiPhase::Open:
                if (_nextProtect >= 20 && me->HealthBelowPct(_nextProtect))
                    StartProtect();
                break;
            case LeiShiPhase::GetAway:
                // Over when she has lost 4 % of her health, or when the channel has run out.
                if (me->GetHealthPct() <= _getAwayEnd || (_phaseTime > 2000 && !me->HasUnitState(UNIT_STATE_CASTING)))
                {
                    me->InterruptNonMeleeSpells(true);
                    DCPandariaTES::RemoveAuraFor(me, SPELL_GET_AWAY);
                    EndSpecial();
                }
                break;
            case LeiShiPhase::Hidden:
                UpdateHidden(diff);
                break;
            case LeiShiPhase::Protected:
                if (_phaseTime > ProtectTime)
                    EndProtect();
                break;
            default:
                break;
        }
    }

    void SetPhase(LeiShiPhase phase)
    {
        _phase = phase;
        _phaseTime = 0;
    }

    void EndSpecial()
    {
        SetPhase(LeiShiPhase::Open);
        _hideNext = !_hideNext;
        events.RescheduleEvent(EVENT_SPRAY, 400ms);
        events.RescheduleEvent(EVENT_SPECIAL, 50s);
    }

    void StartGetAway()
    {
        SetPhase(LeiShiPhase::GetAway);
        _getAwayEnd = me->GetHealthPct() - 4.0f;
        Talk(SAY_GET_AWAY);
        me->InterruptNonMeleeSpells(true);
        DoCastSelf(SPELL_GET_AWAY);
    }

    void StartHide()
    {
        SetPhase(LeiShiPhase::Hidden);
        _hideHits = Is25ManRaid() ? 25 : 10;
        _hideDone = false;
        _botSearch = 0;
        Talk(EMOTE_HIDE);
        me->InterruptNonMeleeSpells(true);
        DoCastSelf(SPELL_HIDE);
    }

    // Two steps: the cast itself, then the time in hiding until the aura ends or somebody finds her.
    void UpdateHidden(uint32 diff)
    {
        if (!_hideDone)
        {
            if (me->HasAura(SPELL_HIDE))
            {
                _hideDone = true;
                Position const& place = HidePlaces[urand(0, HidePlaces.size() - 1)];
                me->NearTeleportTo(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(),
                    place.GetOrientation());
                if (Creature* voice = me->SummonCreature(NPC_LEI_SHI_HIDDEN, place, TEMPSUMMON_TIMED_DESPAWN, 40000))
                    SetAfraid(voice);
            }
            else if (_phaseTime > 4000)
                EndHide();
            return;
        }

        _botSearch += diff;
        if (_botSearch >= 1000)
        {
            _botSearch -= 1000;
            std::vector<Player*> const fighters = DCPandariaTES::GetFighters(me->GetMap(), PoolCenter, PoolRadius);
            _botHits += uint32(std::ranges::count_if(fighters, [](Player* player)
            {
                return DCPandariaTES::IsBot(player);
            }));
            for (; _botHits >= 10 && _hideHits; _botHits -= 10)
                FindHer();
        }

        if (!_hideHits || !me->HasAura(SPELL_HIDE))
            EndHide();
    }

    void FindHer()
    {
        if (_hideHits)
            --_hideHits;
    }

    void EndHide()
    {
        _botHits = 0;
        me->RemoveAurasDueToSpell(SPELL_HIDE);
        me->NearTeleportTo(PoolCenter.GetPositionX(), PoolCenter.GetPositionY(), PoolCenter.GetPositionZ(),
            PoolCenter.GetOrientation());
        summons.DespawnEntry(NPC_LEI_SHI_HIDDEN);
        EndSpecial();
    }

    // Three or four of the protectors (heroic one more) wake up; the death of the first ends the shield.
    void StartProtect()
    {
        uint8 count = _nextProtect > 40 ? 3 : 4;
        if (IsHeroic())
            ++count;

        std::vector<Creature*> sleepers = GetProtectors(true);
        Acore::Containers::RandomShuffle(sleepers);
        if (sleepers.size() > count)
            sleepers.resize(count);
        if (sleepers.empty())
        {
            _nextProtect -= 20;
            return;
        }

        SetPhase(LeiShiPhase::Protected);
        me->InterruptNonMeleeSpells(true);
        DoCastSelf(SPELL_PROTECT, true);
        for (Creature* protector : sleepers)
            DCPandariaTES::SendAction(protector, ACTION_PROTECTOR_WAKE);
        events.RescheduleEvent(EVENT_SPRAY, 400ms);
    }

    void EndProtect()
    {
        SetPhase(LeiShiPhase::Open);
        _nextProtect -= 20;
        me->RemoveAurasDueToSpell(SPELL_PROTECT);
        for (Creature* protector : GetProtectors(true))
            DCPandariaTES::SendAction(protector, ACTION_PROTECTOR_SLEEP);
    }

    std::vector<Creature*> GetProtectors(bool onlyAlive) const
    {
        std::list<Creature*> found;
        me->GetCreatureListWithEntryInGrid(found, NPC_ANIMATED_PROTECTOR, 100.0f);
        std::vector<Creature*> protectors;
        for (Creature* protector : found)
            if (protector->IsAlive() || !onlyAlive)
                protectors.push_back(protector);

        return protectors;
    }

    void SendToProtectors(int32 action)
    {
        for (Creature* protector : GetProtectors(false))
        {
            if (!protector->IsAlive())
                protector->Respawn();
            DCPandariaTES::SendAction(protector, action);
        }
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_SPRAY:
                if (_phase != LeiShiPhase::GetAway)
                    DoCastVictim(SPELL_SPRAY);
                events.Repeat(400ms);
                break;
            case EVENT_SPECIAL:
                if (_phase != LeiShiPhase::Open)
                    events.Repeat(1s);
                else if (_hideNext)
                    StartHide();
                else
                    StartGetAway();
                break;
            case EVENT_PARASITOID:
                SummonParasitoid();
                events.Repeat(15s);
                break;
            case EVENT_SCARY_FOG:
                SpreadFog();
                events.Repeat(10s);
                break;
            default:
                break;
        }
    }

    // At most two at a time.
    void SummonParasitoid()
    {
        std::list<Creature*> parasitoids;
        me->GetCreatureListWithEntryInGrid(parasitoids, NPC_PARASITOID_SHA, 200.0f);
        std::erase_if(parasitoids, [](Creature* parasitoid) { return !parasitoid->IsAlive(); });
        if (parasitoids.size() < 2)
            me->SummonCreature(NPC_PARASITOID_SHA, ParasitoidPlaces[urand(0, ParasitoidPlaces.size() - 1)],
                TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5000);
    }

    void SpreadFog()
    {
        for (Player* player : DCPandariaTES::GetFighters(me->GetMap(), PoolCenter, 0.0f))
        {
            if (player->IsWithinDist2d(&PoolCenter, FogDistance))
                continue;

            DCPandariaTES::HoldAura(me, player, SPELL_SCARY_FOG, 35s);
            Aura* stacks = player->GetAura(SPELL_SCARY_FOG_STACKS);
            if (!stacks || !DCPandariaTES::IsBot(player) || stacks->GetStackAmount() < 5)
                stacks = me->AddAura(SPELL_SCARY_FOG_STACKS, player);
            if (stacks)
            {
                stacks->SetMaxDuration(35000);
                stacks->SetDuration(35000);
            }
        }
    }

    void ClearPlayers()
    {
        for (uint32 spellId : { SPELL_SPRAY, SPELL_SCARY_FOG, SPELL_SCARY_FOG_STACKS, SPELL_PARASITIC_CLUTCH })
            DCPandariaTES::RemoveAuraFromPlayers(me, spellId);
    }

    void Finish()
    {
        SetPhase(LeiShiPhase::Freed);
        events.Reset();
        summons.DespawnAll();
        ClearPlayers();
        for (Creature* protector : GetProtectors(true))
            DCPandariaTES::SendAction(protector, ACTION_PROTECTOR_SLEEP);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        if (me->IsAlive())
        {
            DCPandariaTES::ReportKill(me);
            DCPandariaTES::YieldFight(me);
            DCPandariaTES::MakeProp(me);
            me->NearTeleportTo(PoolCenter.GetPositionX(), PoolCenter.GetPositionY(), PoolCenter.GetPositionZ(),
                PoolCenter.GetOrientation());
            me->SetRegeneratingHealth(false);
            me->setActive(true);
            DoCastSelf(SPELL_TRANSFORM, true);
            Talk(SAY_DEFEATED);
            events.ScheduleEvent(EVENT_OUTRO_POOL, 15s);
            // In case the way is blocked.
            events.ScheduleEvent(EVENT_OUTRO_END, 90s);
        }

        instance->SetBossState(DATA_LEI_SHI, DONE);
        DCPandariaTES::CreditEncounter(me, NPC_LEI_SHI);
    }

    void UpdateOutro(uint32 eventId)
    {
        switch (eventId)
        {
            case EVENT_OUTRO_POOL:
                Talk(SAY_OUTRO_1);
                me->SetWalk(true);
                me->GetMotionMaster()->MovePoint(POINT_POOL, PoolSide);
                break;
            case EVENT_OUTRO_STAIRS:
                Talk(SAY_OUTRO_2);
                me->GetMotionMaster()->MovePoint(POINT_STAIRS, StairsTop);
                events.ScheduleEvent(EVENT_OUTRO_TERRACE, 8s);
                break;
            case EVENT_OUTRO_TERRACE:
                me->SetWalk(false);
                me->GetMotionMaster()->MovePoint(POINT_TERRACE, Terrace);
                break;
            case EVENT_OUTRO_END:
                events.Reset();
                me->setActive(false);
                DCPandariaTES::SendAction(instance->GetCreature(DATA_SHA_OF_FEAR), ACTION_SHA_APPEAR);
                DCPandariaTES::SetShown(me, false);
                break;
            default:
                break;
        }
    }

    LeiShiPhase _phase = LeiShiPhase::Open;
    uint32 _phaseTime = 0;
    uint32 _fightTime = 0;
    uint32 _botSearch = 0;
    uint32 _botHits = 0;
    float _getAwayEnd = 0.0f;
    int32 _nextProtect = 80;
    uint8 _hideHits = 0;
    uint8 _afraid = 0;
    bool _hideDone = false;
    bool _hideNext = false;
    bool _berserk = false;
    bool _freed = false;
};

// 62995 - Animated Protector: asleep around the pool until Lei Shi calls for help.
struct npc_animated_protector : public ScriptedAI
{
    npc_animated_protector(Creature* creature) : ScriptedAI(creature) { }

    bool CanRespawn() override
    {
        InstanceScript* instance = me->GetInstanceScript();
        return !instance || !instance->IsBossDone(DATA_LEI_SHI);
    }

    void InitializeAI() override
    {
        Sleep();
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_PROTECTOR_SLEEP)
            Sleep();
        else if (action == ACTION_PROTECTOR_WAKE)
            Wake();
    }

    // Lei Shi decides when it is over.
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void JustDied(Unit* /*killer*/) override
    {
        if (InstanceScript* instance = me->GetInstanceScript())
            DCPandariaTES::SendAction(instance->GetCreature(DATA_LEI_SHI), ACTION_PROTECTOR_SLEEP);
    }

    void UpdateAI(uint32 /*diff*/) override
    {
        if (_awake && UpdateVictim())
            DoMeleeAttackIfReady();
    }

private:
    void Sleep()
    {
        bool const wasAwake = std::exchange(_awake, false);
        DCPandariaTES::MakeProp(me);
        me->RemoveAurasDueToSpell(SPELL_PROTECTOR_AWAKE);
        // What still burns on it would pull the raid back into a fight that nobody ends.
        me->RemoveAppliedAuras([](AuraApplication const* application) { return !application->IsPositive(); });
        me->CombatStop(true);
        if (wasAwake)
        {
            me->AttackStop();
            EngagementOver();
            me->GetMotionMaster()->Clear();
            me->SetFullHealth();
            Position const& home = me->GetHomePosition();
            me->NearTeleportTo(home.GetPositionX(), home.GetPositionY(), home.GetPositionZ(), home.GetOrientation());
        }

        if (!me->HasAura(SPELL_PROTECTOR_ASLEEP))
            me->AddAura(SPELL_PROTECTOR_ASLEEP, me);
    }

    void Wake()
    {
        _awake = true;
        me->RemoveAurasDueToSpell(SPELL_PROTECTOR_ASLEEP);
        me->SetFullHealth();
        DoCastSelf(SPELL_PROTECTOR_AWAKE, true);
        me->SetImmuneToAll(false);
        me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
        me->SetReactState(REACT_AGGRESSIVE);
        DoZoneInCombat();
    }

    bool _awake = false;
};

// 63099 - Lei Shi (hidden): her voice and her water while nobody sees her.
struct npc_lei_shi_hidden : public NullCreatureAI
{
    npc_lei_shi_hidden(Creature* creature) : NullCreatureAI(creature) { }

    void InitializeAI() override
    {
        DCPandariaTES::MakeProp(me);
        // The template's immunity works both ways: with it her water would hit nobody.
        me->SetImmuneToAll(false);
        me->SetControlled(true, UNIT_STATE_ROOT);
    }

    void UpdateAI(uint32 diff) override
    {
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        _timer += diff;
        if (_timer < 400)
            return;

        _timer = 0;
        for (Player* player : DCPandariaTES::PickVictims(me, 100.0f, 1))
            me->CastSpell(player, SPELL_SPRAY, false);
    }

private:
    uint32 _timer = 0;
};

// 63275 - Corrupted Protector: ten of them around the pool, freed of the Sha by their death.
struct npc_lei_shi_corrupted_protector : public ScriptedAI
{
    npc_lei_shi_corrupted_protector(Creature* creature) : ScriptedAI(creature) { }

    bool CanRespawn() override
    {
        InstanceScript* instance = me->GetInstanceScript();
        return !instance || instance->GetData(DATA_REFLECTION) != DONE;
    }

    void Reset() override
    {
        events.Reset();
        _dispersed = 0;
        me->RemoveAurasDueToSpell(SPELL_DISPERSE);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_DISPERSE, 1s);
    }

    void OnSpellCast(SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id == SPELL_DISPERSE)
            events.RescheduleEvent(EVENT_DISPERSE, 2500ms);
    }

    void OnSpellFailed(SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id == SPELL_DISPERSE)
            events.RescheduleEvent(EVENT_DISPERSE, 8s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (events.ExecuteEvent() == EVENT_DISPERSE)
        {
            // Water again: a cast that came through holds it still until here.
            me->RemoveAurasDueToSpell(SPELL_DISPERSE);
            if (_dispersed < 2)
            {
                ++_dispersed;
                DoCastSelf(SPELL_DISPERSE);
                return;
            }
        }

        DoMeleeAttackIfReady();
    }

private:
    uint8 _dispersed = 0;
};

// 64346 - Parasitoid Sha: runs at one player and poisons whoever it reaches first.
struct npc_parasitoid_sha : public ScriptedAI
{
    npc_parasitoid_sha(Creature* creature) : ScriptedAI(creature) { }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        for (Player* player : DCPandariaTES::PickVictims(me, 200.0f, 1, SPELL_PARASITIC_CLUTCH))
            me->GetThreatMgr().AddThreat(player, 1000000.0f);
        events.RescheduleEvent(EVENT_CONTACT, 1s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);
        if (events.ExecuteEvent() != EVENT_CONTACT)
            return;

        events.Repeat(500ms);
        for (Player* player : DCPandariaTES::PickVictims(me, 3.0f, 1, SPELL_PARASITIC_CLUTCH))
        {
            DoCast(player, SPELL_PARASITIC_CLUTCH, true);
            events.Reset();
            me->DespawnOrUnsummon(500ms);
        }
    }
};

// 71095 - Reflection of Lei Shi: the water stirs, then she stands in it.
struct npc_lei_shi_reflection : public NullCreatureAI
{
    npc_lei_shi_reflection(Creature* creature) : NullCreatureAI(creature) { }

    void DoAction(int32 action) override
    {
        if (action != ACTION_LEI_SHI_APPEAR || std::exchange(_started, true))
            return;

        me->setActive(true);
        events.ScheduleEvent(EVENT_RIPPLE_1, 2s);
        events.ScheduleEvent(EVENT_RIPPLE_2, 16s);
        events.ScheduleEvent(EVENT_APPEAR, 26s);
    }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);
        switch (events.ExecuteEvent())
        {
            case EVENT_RIPPLE_1:
                me->CastSpell(me, SPELL_CLOUDED_IMPACT, true);
                Talk(EMOTE_RIPPLE_1);
                break;
            case EVENT_RIPPLE_2:
                me->CastSpell(me, SPELL_CLOUDED_IMPACT, true);
                Talk(EMOTE_RIPPLE_2);
                break;
            case EVENT_APPEAR:
                Talk(EMOTE_APPEAR);
                me->setActive(false);
                if (InstanceScript* instance = me->GetInstanceScript())
                    instance->SetData(DATA_REFLECTION, DONE);
                break;
            default:
                break;
        }
    }

private:
    bool _started = false;
};

// 123467 - Get Away!, the damage: half of it for whoever runs towards her.
class spell_tes_get_away : public SpellScript
{
    PrepareSpellScript(spell_tes_get_away);

    void HandleHit()
    {
        Player* player = GetHitPlayer();
        if (!player)
            return;

        if (DCPandariaTES::IsBot(player) || (player->isMoving() && !player->HasUnitMovementFlag(MOVEMENTFLAG_BACKWARD)
            && player->HasInArc(float(M_PI), GetCaster())))
            SetHitDamage(GetHitDamage() / 2);
    }

    void Register() override
    {
        OnHit += SpellHitFn(spell_tes_get_away::HandleHit);
    }
};

void AddSC_boss_lei_shi_dc()
{
    RegisterTESCreatureAI(boss_lei_shi);
    RegisterTESCreatureAI(npc_animated_protector);
    RegisterTESCreatureAI(npc_lei_shi_hidden);
    RegisterTESCreatureAI(npc_lei_shi_corrupted_protector);
    RegisterTESCreatureAI(npc_parasitoid_sha);
    RegisterTESCreatureAI(npc_lei_shi_reflection);
    RegisterSpellScript(spell_tes_get_away);
}
