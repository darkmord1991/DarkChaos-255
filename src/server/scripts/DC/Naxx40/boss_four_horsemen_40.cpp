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
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "naxx40_instance.h"
#include "naxx40_raid_size.h"

enum Spells
{
    SPELL_BERSERK                    = 26662,
    SPELL_SHIELDWALL                 = 29061, // at 50 and at 20 percent, for 20 seconds
    SPELL_SUMMON_PLAYER              = 25104,
    // Marks: copies of 28832 to 28835, so that map 533 keeps the marks of the core
    SPELL_MARK_OF_KORTHAZZ           = 947122,
    SPELL_MARK_OF_BLAUMEUX           = 947123,
    SPELL_MARK_OF_MOGRAINE           = 947124,
    SPELL_MARK_OF_ZELIEK             = 947125,
    SPELL_MARK_DAMAGE                = 28836,
    // Korth'azz
    SPELL_KORTHAZZ_METEOR            = 947084,
    // Mograine
    SPELL_MOGRAINE_UNHOLY_SHADOW     = 947082,
    // Blaumeux
    SPELL_BLAUMEUX_SHADOW_BOLT       = 947136,
    SPELL_BLAUMEUX_VOID_ZONE         = 947126,
    SPELL_BLAUMEUX_UNYIELDING_PAIN   = 947138,
    // Zeliek
    SPELL_ZELIEK_HOLY_BOLT           = 947137,
    SPELL_ZELIEK_HOLY_WRATH          = 947083,
    SPELL_ZELIEK_CONDEMNATION        = 947139
};

enum Events
{
    EVENT_MARK_CAST                  = 1,
    EVENT_SPECIAL_SPELL              = 2,
    EVENT_BERSERK                    = 3,
    EVENT_HEALTH_CHECK               = 4
};

enum Spirits
{
    // Spells
    SPELL_SUMMON_SPIRIT_ZELIEK       = 28934,
    SPELL_SUMMON_SPIRIT_BLAUMEUX     = 28931,
    SPELL_SUMMON_SPIRIT_MOGRAINE     = 28928,
    SPELL_SUMMON_SPIRIT_KORTHAZZ     = 28932,
    // NPCs
    NPC_SPIRIT_ZELIEK                = 16777,
    NPC_SPIRIT_BLAUMEUX              = 16776,
    NPC_SPIRIT_MOGRAINE              = 16775,
    NPC_SPIRIT_KORTHAZZ              = 16778
};

enum FourHorsemen
{
    SAY_AGGRO                        = 0,
    SAY_TAUNT                        = 1,
    SAY_SPECIAL                      = 2,
    SAY_SLAY                         = 3,
    SAY_DEATH                        = 4,
    EMOTE_RAGECAST                   = 7
};

struct HorsemanData
{
    uint32 entry;
    uint32 mark;
    uint32 special;             // every 15 seconds
    uint32 bolt;                // casters only: without pause at the nearest player ...
    uint32 punishment;          // ... or at everybody while nobody is near
    uint32 spiritSpell;
    Position way[3];            // to the corner this horseman keeps
};

// Korth'azz and Mograine are tanked in their corners. Blaumeux and Zeliek stay in theirs and cast: somebody has to
// stand near each of them, and take turns there because of the marks.
HorsemanData const horsemen[4] =
{
    { NPC_THANE_KORTHAZZ_40, SPELL_MARK_OF_KORTHAZZ, SPELL_KORTHAZZ_METEOR, 0, 0, SPELL_SUMMON_SPIRIT_KORTHAZZ,
        { { 2542.3f, -2984.1f, 241.49f, 5.362f }, { 2547.6f, -2999.4f, 241.34f, 5.049f },
          { 2542.9f, -3015.0f, 241.35f, 4.654f } } },
    { NPC_LADY_BLAUMEUX_40, SPELL_MARK_OF_BLAUMEUX, SPELL_BLAUMEUX_VOID_ZONE, SPELL_BLAUMEUX_SHADOW_BOLT,
        SPELL_BLAUMEUX_UNYIELDING_PAIN, SPELL_SUMMON_SPIRIT_BLAUMEUX,
        { { 2498.3f, -2961.8f, 241.28f, 3.267f }, { 2487.7f, -2959.2f, 241.28f, 2.890f },
          { 2469.4f, -2947.6f, 241.28f, 2.576f } } },
    { NPC_HIGHLORD_MOGRAINE_40, SPELL_MARK_OF_MOGRAINE, SPELL_MOGRAINE_UNHOLY_SHADOW, 0, 0,
        SPELL_SUMMON_SPIRIT_MOGRAINE,
        { { 2553.8f, -2968.4f, 241.33f, 5.757f }, { 2564.3f, -2972.5f, 241.33f, 5.890f },
          { 2583.9f, -2971.6f, 241.35f, 0.008f } } },
    { NPC_SIR_ZELIEK_40, SPELL_MARK_OF_ZELIEK, SPELL_ZELIEK_HOLY_WRATH, SPELL_ZELIEK_HOLY_BOLT,
        SPELL_ZELIEK_CONDEMNATION, SPELL_SUMMON_SPIRIT_ZELIEK,
        { { 2534.5f, -2921.7f, 241.53f, 1.363f }, { 2523.5f, -2902.8f, 241.28f, 2.095f },
          { 2517.8f, -2896.6f, 241.28f, 2.315f } } }
};

// A caster punishes the whole raid when nobody is this close.
constexpr float CASTER_RANGE = 45.0f;

class boss_four_horsemen_40 : public CreatureScript
{
public:
    boss_four_horsemen_40() : CreatureScript("boss_four_horsemen_40") { }

    CreatureAI* GetAI(Creature* pCreature) const override
    {
        return GetNaxxramasAI<boss_four_horsemen_40AI>(pCreature);
    }

    struct boss_four_horsemen_40AI : public BossAI
    {
        explicit boss_four_horsemen_40AI(Creature* c) : BossAI(c, BOSS_HORSEMAN), _data(horsemen[0])
        {
            for (HorsemanData const& data : horsemen)
                if (data.entry == me->GetEntry())
                    _data = data;
        }

        bool IsInRoom()
        {
            if (me->GetExactDist(2535.1f, -2968.7f, 241.3f) > 100.0f)
            {
                EnterEvadeMode(EVADE_REASON_BOUNDARY);
                return false;
            }
            return true;
        }

        void Reset() override
        {
            BossAI::Reset();
            me->SetPosition(me->GetHomePosition());
            me->SetReactState(REACT_AGGRESSIVE);
            _move = MOVE_NONE;
            _nextWaypoint = 0;
            _shieldWalls = 0;
            events.RescheduleEvent(EVENT_MARK_CAST, 24s);
            events.RescheduleEvent(EVENT_BERSERK, 10min);
            events.RescheduleEvent(EVENT_SPECIAL_SPELL, 10s, 15s);
            events.RescheduleEvent(EVENT_HEALTH_CHECK, 1s);
        }

        // They come together and they leave together.
        void EnterEvadeMode(EvadeReason why) override
        {
            BossAI::EnterEvadeMode(why);
            ForOthers([why](Creature* other)
            {
                if (other->IsEngaged() && !other->IsInEvadeMode())
                    other->AI()->EnterEvadeMode(why);
            });
        }

        void JustEngagedWith(Unit* who) override
        {
            BossAI::JustEngagedWith(who);
            if (_move == MOVE_NONE)
            {
                Talk(SAY_AGGRO);
                me->SetReactState(REACT_PASSIVE);
                _move = MOVE_STARTED;
                me->GetMotionMaster()->MovePoint(0, _data.way[0]);
            }

            if (who)
                ForOthers([who](Creature* other)
                {
                    if (!other->IsEngaged())
                        other->EngageWithTarget(who);
                });
        }

        void MovementInform(uint32 type, uint32 id) override
        {
            if (type != POINT_MOTION_TYPE || _move != MOVE_STARTED)
                return;

            if (id < 2)
            {
                _nextWaypoint = id + 1;
                return;
            }

            _move = MOVE_FINISHED;
            me->SetReactState(REACT_AGGRESSIVE);
            me->SetInCombatWithZone();
            if (!UpdateVictim())
            {
                EnterEvadeMode(EVADE_REASON_NO_HOSTILES);
                return;
            }

            if (_data.bolt)
            {
                me->GetMotionMaster()->Clear(false);
                me->GetMotionMaster()->MoveIdle();
            }
        }

        void AttackStart(Unit* who) override
        {
            if (_move != MOVE_FINISHED)
                return;

            if (_data.bolt)
                me->Attack(who, false);
            else
                ScriptedAI::AttackStart(who);
        }

        void KilledUnit(Unit* who) override
        {
            if (who->IsPlayer())
                Talk(SAY_SLAY);
        }

        void JustSummoned(Creature* summon) override
        {
            summons.Summon(summon);
            // A void zone stays where it is, the spirit of a dead horseman only watches.
            summon->SetUnitFlag(UNIT_FLAG_DISABLE_MOVE);
        }

        void JustDied(Unit* killer) override
        {
            BossAI::JustDied(killer);
            Talk(SAY_DEATH);

            if (instance->GetBossState(BOSS_HORSEMAN) != DONE)
            {
                DoCastSelf(_data.spiritSpell, true);
                return;
            }

            for (uint32 spirit : { NPC_SPIRIT_ZELIEK, NPC_SPIRIT_BLAUMEUX, NPC_SPIRIT_MOGRAINE, NPC_SPIRIT_KORTHAZZ })
                if (Creature* creature = GetClosestCreatureWithEntry(me, spirit, 200.0f))
                    creature->DespawnOrUnsummon();

            if (GameObject* chest = me->GetMap()->SummonGameObject(GO_HORSEMEN_CHEST_40, 2514.8f, -2944.9f, 245.55f,
                5.51f, 0, 0, 0, 0, 0))
            {
                chest->SetRespawnTime(7 * DAY);
                chest->SetLootRecipient(me);
            }
        }

        void UpdateAI(uint32 diff) override
        {
            if (_move == MOVE_STARTED && _nextWaypoint)
            {
                me->GetMotionMaster()->MovePoint(_nextWaypoint, _data.way[_nextWaypoint]);
                _nextWaypoint = 0;
            }

            if (me->IsEngaged() && !IsInRoom())
                return;

            if (_move != MOVE_FINISHED || !UpdateVictim())
                return;

            events.Update(diff);
            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;

            switch (events.ExecuteEvent())
            {
                case EVENT_MARK_CAST:
                    DoCastSelf(_data.mark);
                    // A mark lasts 25 seconds. The slower they follow one another, the longer a tank can stay.
                    events.Repeat(Seconds(Naxx40::ByRaidSize(me, 20, 12)));
                    return;
                case EVENT_BERSERK:
                    Talk(SAY_SPECIAL);
                    DoCastSelf(SPELL_BERSERK, true);
                    return;
                case EVENT_SPECIAL_SPELL:
                    if (roll_chance_i(30))
                        Talk(SAY_TAUNT);
                    // The meteor is shared by everybody in its reach, and a small raid has fewer to share it.
                    if (_data.special == SPELL_KORTHAZZ_METEOR)
                        me->CastCustomSpell(_data.special, SPELLVALUE_BASE_POINT0,
                            Naxx40::ByRaidSize(me, 110000, 290000), me->GetVictim());
                    else
                        DoCastVictim(_data.special);
                    events.Repeat(15s);
                    return;
                case EVENT_HEALTH_CHECK:
                    if ((_shieldWalls == 0 && me->HealthBelowPct(50)) || (_shieldWalls == 1 && me->HealthBelowPct(20)
                        && !me->HasAura(SPELL_SHIELDWALL)))
                    {
                        ++_shieldWalls;
                        DoCastSelf(SPELL_SHIELDWALL, true);
                    }
                    if (_shieldWalls < 2)
                        events.Repeat(1s);
                    return;
                default:
                    break;
            }

            if (_data.bolt)
                CastFromCorner();
            else
            {
                if (!me->IsWithinDistInMap(me->GetVictim(), VISIBILITY_DISTANCE_NORMAL))
                    DoCastVictim(SPELL_SUMMON_PLAYER, true);
                DoMeleeAttackIfReady();
            }
        }

    private:
        enum Movement
        {
            MOVE_NONE,
            MOVE_STARTED,
            MOVE_FINISHED
        };

        void CastFromCorner()
        {
            if (Player* nearest = me->SelectNearestPlayer(300.0f))
                if (me->IsValidAttackTarget(nearest))
                    AttackStart(nearest);

            Unit* victim = me->GetVictim();
            if (victim && me->IsWithinDistInMap(victim, CASTER_RANGE) && me->IsValidAttackTarget(victim))
                // Only one player can stand here in a small raid, and no healer reaches him.
                me->CastCustomSpell(_data.bolt, SPELLVALUE_BASE_POINT0, Naxx40::ByRaidSize(me, 8000, 24000), victim);
            else
            {
                // A small raid has nobody to spare: it gets the time to send somebody else.
                me->CastCustomSpell(_data.punishment, SPELLVALUE_BASE_POINT0, Naxx40::ByRaidSize(me, 13000, 20000));
                Talk(EMOTE_RAGECAST);
            }
        }

        template<typename Function>
        void ForOthers(Function function)
        {
            for (uint32 data : { DATA_BARON_RIVENDARE_BOSS, DATA_SIR_ZELIEK_BOSS, DATA_LADY_BLAUMEUX_BOSS,
                DATA_THANE_KORTHAZZ_BOSS })
                if (Creature* other = instance->GetCreature(data))
                    if (other != me && other->IsAlive())
                        function(other);
        }

        HorsemanData _data;
        Movement _move{MOVE_NONE};
        uint8 _nextWaypoint{0};
        uint8 _shieldWalls{0};
    };
};

// 947122 to 947125 - Mark of Korth'azz, Blaumeux, Mograine, Zeliek: the first is a warning, the fifth kills a caster.
class spell_naxx40_horsemen_mark_aura : public AuraScript
{
    PrepareAuraScript(spell_naxx40_horsemen_mark_aura);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MARK_DAMAGE });
    }

    void OnApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Unit* caster = GetCaster();
        if (!caster || GetStackAmount() < 2)
            return;

        int32 damage = 0;
        switch (GetStackAmount())
        {
            case 2:
                damage = 8000;
                break;
            case 3:
                damage = 25000;
                break;
            case 4:
                damage = 60000;
                break;
            default:
                damage = 110000 + 20000 * (GetStackAmount() - 5);
                break;
        }
        caster->CastCustomSpell(SPELL_MARK_DAMAGE, SPELLVALUE_BASE_POINT0, damage, GetTarget());
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_naxx40_horsemen_mark_aura::OnApply, EFFECT_0, SPELL_AURA_DUMMY,
            AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
    }
};

void AddSC_boss_four_horsemen_40()
{
    new boss_four_horsemen_40();
    RegisterSpellScript(spell_naxx40_horsemen_mark_aura);
}
