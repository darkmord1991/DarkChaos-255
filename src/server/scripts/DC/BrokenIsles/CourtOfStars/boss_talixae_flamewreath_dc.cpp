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
 * Court of Stars (map 1571): Talixae Flamewreath, her three guards, the Felbound Enforcers and the imps.
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/CourtofStars/boss_talixae_flamewreath.cpp).
 * LegionCore is GPL-2.0-or-later.
 *
 *   boss_talixae_flamewreath_dc        creature 104217
 *   npc_cos_talixae_guard              creatures 104273 (Jazshariu), 104274 (Baalgar), 104275 (Imacu'tya)
 *   npc_cos_felbound_enforcer          creature 104278
 *   npc_cos_felfire_imp                creature 112668
 *
 * DC deltas vs LegionCore:
 *   * The bonds are given by her script while a guard stands within thirty yards; the invisible areas are gone. Each
 *     bond is worth 25% instead of 100% (spell_dbc): beside three guards she is hard, not hopeless.
 *   * The guards and the Enforcers are spawns of the database. Where a guard was sent to is saved.
 *   * With nobody but bots on the map she sends her guards away by herself, one every ten seconds, when the group comes
 *     near.
 *   * Infernal Eruption hits the ground under every player, and up to three imps jump out of it (LegionCore had
 *     the cast only).
 *   * A guard of hers who is attacked beside her brings her, and the other way round.
 *   * What a player walks out of takes at most a quarter of a bot's health.
 */

#include "InstanceScript.h"
#include "ObjectAccessor.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "../../Pandaria/pandaria_script_helpers.h"
#include "court_of_stars_dc.h"
#include <array>

namespace CourtOfStars::Talixae
{
enum Texts
{
    // Talixae
    SAY_SEND_GUARD                  = 0,    // 0 to 2, one for each guard
    SAY_AGGRO_WITH_GUARDS           = 3,
    SAY_FIRE                        = 4,
    SAY_AGGRO_ALONE                 = 5,
    SAY_DEATH                       = 6,
    SAY_SLAY                        = 7,

    // Felbound Enforcer
    SAY_ENFORCER_DEATH              = 0,

    // Ly'leth Lunastre
    SAY_LYLETH_COME                 = 0
};

enum Spells
{
    // Talixae
    SPELL_BURNING_INTENSITY         = 207906,
    SPELL_WITHERING_SOUL            = 208165,
    SPELL_INFERNAL_ERUPTION         = 207881,
    SPELL_INFERNAL_ERUPTION_GROUND  = 207887,
    SPELL_INFERNAL_ERUPTION_IMP     = 211457,

    // the bonds: hers on the guards, theirs on her
    SPELL_BOND_OF_FLAME             = 209722,
    SPELL_BOND_OF_STRENGTH          = 207850,
    SPELL_BOND_OF_CRUELTY           = 209719,
    SPELL_BOND_OF_CUNNING           = 209713,

    // guards
    SPELL_WHIRLING_BLADES           = 209378,
    SPELL_DISINTEGRATION_BEAM       = 207980,
    SPELL_SHOCKWAVE                 = 207979,

    // Felbound Enforcer
    SPELL_FEL_DETONATION            = 211464,
    SPELL_FEROCITY                  = 211477,

    // Felfire Imp
    SPELL_FIREBOLT                  = 224374,
    SPELL_DRIFTING_EMBERS           = 224375,
    SPELL_DRIFTING_EMBERS_PICK      = 224376,
    SPELL_DRIFTING_EMBERS_BOLT      = 224377
};

struct GuardInfo
{
    uint32 Entry;
    uint32 Data;
    uint32 Bond;
};

// In the order in which she sends them away.
std::array<GuardInfo, 3> const Guards =
{{
    { NPC_IMACUTYA,  DATA_IMACUTYA,  SPELL_BOND_OF_CUNNING  },
    { NPC_BAALGAR,   DATA_BAALGAR,   SPELL_BOND_OF_CRUELTY  },
    { NPC_JAZSHARIU, DATA_JAZSHARIU, SPELL_BOND_OF_STRENGTH }
}};

float const BondRange = 30.0f;
float const RoomRadius = 60.0f;
uint32 const MaxImps = 6;

inline uint32 GetGuardIndex(uint32 entry)
{
    uint32 index = 0;
    while (index < Guards.size() && Guards[index].Entry != entry)
        ++index;

    return index;
}

// The post a guard was sent to, one higher; 0 for one who is still beside her.
inline uint32 GetPost(InstanceScript const* instance, uint32 guard)
{
    return (instance->GetPersistentData(PERSISTENT_GUARD_POSTS) >> (guard * 4)) & 0xF;
}

// 104217 - Talixae Flamewreath
struct boss_talixae_flamewreath_dc : public BossAI
{
    enum TalixaeEvents
    {
        EVENT_BURNING_INTENSITY     = 1,
        EVENT_WITHERING_SOUL,
        EVENT_INFERNAL_ERUPTION,
        EVENT_PLACE_CHECK
    };

    boss_talixae_flamewreath_dc(Creature* creature) : BossAI(creature, DATA_TALIXAE)
    {
        MakeSteadfast(me);
    }

    void Reset() override
    {
        _Reset();
        _bondTime = 0;
    }

    void JustEngagedWith(Unit* who) override
    {
        _JustEngagedWith(who);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);

        bool isAlone = true;
        for (GuardInfo const& info : Guards)
            if (Creature* guard = GetNearGuard(info))
            {
                isAlone = false;
                if (!guard->IsInCombat())
                    guard->AI()->AttackStart(who);
            }

        DCPandaria::SayIfText(me, isAlone ? SAY_AGGRO_ALONE : SAY_AGGRO_WITH_GUARDS);

        events.ScheduleEvent(EVENT_BURNING_INTENSITY, 6s);
        events.ScheduleEvent(EVENT_WITHERING_SOUL, 12s);
        events.ScheduleEvent(EVENT_INFERNAL_ERUPTION, 20s);
        events.ScheduleEvent(EVENT_PLACE_CHECK, 3s);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        BossAI::EnterEvadeMode(why);

        for (GuardInfo const& info : Guards)
            if (Creature* guard = GetNearGuard(info))
                if (guard->IsInCombat())
                    guard->AI()->EnterEvadeMode(why);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            DCPandaria::SayIfText(me, SAY_SLAY);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        DCPandaria::SayIfText(me, SAY_DEATH);
        if (Creature* lyleth = instance->GetCreature(DATA_LYLETH))
            DCPandaria::SayIfText(lyleth, SAY_LYLETH_COME, nullptr, 4s);
    }

    void DamageDealt(Unit* victim, uint32& damage, DamageEffectType type, SpellSchoolMask /*mask*/) override
    {
        SpareBot(victim, damage, type);
    }

    void DoAction(int32 action) override
    {
        if (action >= ACTION_GO_TO_POST && action < ACTION_GO_TO_POST + int32(std::size(GuardPosts)))
            SendGuard(uint32(action - ACTION_GO_TO_POST));
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spell) override
    {
        if (spell->Id != SPELL_INFERNAL_ERUPTION || !target->IsPlayer())
            return;

        Position const place = target->GetPosition();
        me->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), SPELL_INFERNAL_ERUPTION_GROUND,
            true);

        if (_newImps >= 3 || summons.GetEntryCount(NPC_FELFIRE_IMP) >= MaxImps)
            return;

        ++_newImps;
        me->SummonCreature(NPC_FELFIRE_IMP, place, TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 10 * IN_MILLISECONDS);
    }

    void UpdateAI(uint32 diff) override
    {
        _bondTime += diff;
        if (_bondTime >= 2 * IN_MILLISECONDS)
        {
            _bondTime = 0;
            UpdateBonds();
            if (!me->IsInCombat())
                SendGuardsForBots();
        }

        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 const eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_BURNING_INTENSITY:
                    DCPandaria::SayIfText(me, SAY_FIRE);
                    DoCastSelf(SPELL_BURNING_INTENSITY);
                    break;
                case EVENT_WITHERING_SOUL:
                    DoCastSelf(SPELL_WITHERING_SOUL);
                    events.ScheduleEvent(EVENT_WITHERING_SOUL, 15s);
                    break;
                case EVENT_INFERNAL_ERUPTION:
                    DCPandaria::SayIfText(me, SAY_FIRE);
                    _newImps = 0;
                    DoCastSelf(SPELL_INFERNAL_ERUPTION);
                    events.ScheduleEvent(EVENT_INFERNAL_ERUPTION, 32s);
                    break;
                case EVENT_PLACE_CHECK:
                    if (me->GetExactDist2d(me->GetHomePosition()) > RoomRadius)
                    {
                        EnterEvadeMode(EVADE_REASON_BOUNDARY);
                        return;
                    }
                    events.ScheduleEvent(EVENT_PLACE_CHECK, 3s);
                    break;
                default:
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

private:
    Creature* GetNearGuard(GuardInfo const& info) const
    {
        Creature* guard = instance->GetCreature(info.Data);
        bool const isNear = guard && guard->IsAlive() && guard->IsAIEnabled && me->IsWithinDistInMap(guard, BondRange);
        return isNear ? guard : nullptr;
    }

    void UpdateBonds()
    {
        for (GuardInfo const& info : Guards)
        {
            if (Creature* guard = GetNearGuard(info))
            {
                if (!me->HasAura(info.Bond))
                    guard->AddAura(info.Bond, me);
                if (!guard->HasAura(SPELL_BOND_OF_FLAME))
                    me->AddAura(SPELL_BOND_OF_FLAME, guard);
                continue;
            }

            me->RemoveAurasDueToSpell(info.Bond);
            if (Creature* guard = instance->GetCreature(info.Data))
                guard->RemoveAurasDueToSpell(SPELL_BOND_OF_FLAME);
        }
    }

    // A noise somewhere: the next of the three who is still beside her has a look.
    void SendGuard(uint32 post)
    {
        if (me->IsInCombat() || !me->IsAlive())
            return;

        for (uint32 i = 0; i < Guards.size(); ++i)
        {
            Creature* guard = GetNearGuard(Guards[i]);
            if (!guard || guard->IsInCombat() || GetPost(instance, i))
                continue;

            uint32 const sent = std::min<uint32>(instance->GetPersistentData(PERSISTENT_GUARDS_SENT), 2);
            DCPandaria::SayIfText(me, uint8(SAY_SEND_GUARD + sent), guard);
            instance->StorePersistentData(PERSISTENT_GUARDS_SENT, sent + 1);
            instance->StorePersistentData(PERSISTENT_GUARD_POSTS,
                instance->GetPersistentData(PERSISTENT_GUARD_POSTS) | ((post + 1) << (i * 4)));
            guard->AI()->DoAction(ACTION_GO_TO_POST + int32(post));
            return;
        }
    }

    // Bots neither hunt the Enforcers nor break statues.
    void SendGuardsForBots()
    {
        if (_sendTime > 2)
        {
            _sendTime -= 2;
            return;
        }

        if (HasHuman(me->GetMap()) || GetFighters(me->GetMap(), me->GetPosition(), 90.0f).empty())
            return;

        _sendTime = 10;
        SendGuard(std::min<uint32>(instance->GetPersistentData(PERSISTENT_GUARDS_SENT), 2));
    }

    uint32 _bondTime = 0;
    uint32 _sendTime = 0;
    uint32 _newImps = 0;
};

// 104273, 104274, 104275 - Jazshariu, Baalgar the Watchful, Imacu'tya
struct npc_cos_talixae_guard : public ScriptedAI
{
    npc_cos_talixae_guard(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()),
        _index(GetGuardIndex(creature->GetEntry())) { }

    void Reset() override
    {
        _aimed.Stop(me);
        _spellTime = me->GetEntry() == NPC_JAZSHARIU ? 7 * IN_MILLISECONDS : 3 * IN_MILLISECONDS;

        // After a restart they stand at her side again: back to the post.
        if (uint32 const post = _instance ? GetPost(_instance, _index) : 0)
            me->SetHomePosition(GuardPosts[std::min<uint32>(post - 1, uint32(std::size(GuardPosts)) - 1)]);
        _isOnPost = false;
    }

    void DoAction(int32 action) override
    {
        if (action < ACTION_GO_TO_POST || action >= ACTION_GO_TO_POST + int32(std::size(GuardPosts))
            || me->IsInCombat())
            return;

        me->SetHomePosition(GuardPosts[action - ACTION_GO_TO_POST]);
        _isOnPost = false;
    }

    void JustEngagedWith(Unit* who) override
    {
        if (Creature* talixae = _instance ? _instance->GetCreature(DATA_TALIXAE) : nullptr)
            if (talixae->IsAlive() && talixae->IsAIEnabled && !talixae->IsInCombat()
                && me->IsWithinDistInMap(talixae, BondRange))
                talixae->AI()->AttackStart(who);
    }

    void DamageDealt(Unit* victim, uint32& damage, DamageEffectType type, SpellSchoolMask /*mask*/) override
    {
        SpareBot(victim, damage, type);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
        {
            // Home is the post, once they have been sent.
            if (!_isOnPost && !me->IsInEvadeMode() && !me->IsInCombat())
            {
                _isOnPost = true;
                if (me->GetExactDist2d(me->GetHomePosition()) > 3.0f)
                    me->GetMotionMaster()->MoveTargetedHome();
            }
            return;
        }

        _spellTime = _spellTime > diff ? _spellTime - diff : 0;

        if (_aimed.IsRunning(me) || me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (!_spellTime)
        {
            CastOwnSpell();
            return;
        }

        DoMeleeAttackIfReady();
    }

private:
    void CastOwnSpell()
    {
        switch (me->GetEntry())
        {
            case NPC_IMACUTYA:
                DoCastSelf(SPELL_WHIRLING_BLADES);
                _spellTime = 17 * IN_MILLISECONDS;
                break;
            case NPC_BAALGAR:
                DoCastVictim(SPELL_DISINTEGRATION_BEAM);
                _spellTime = 13 * IN_MILLISECONDS;
                break;
            default:
                if (Unit* victim = me->GetVictim())
                    _aimed.Start(me, victim, SPELL_SHOCKWAVE);
                _spellTime = 11 * IN_MILLISECONDS;
                break;
        }
    }

    InstanceScript* _instance;
    uint32 _index;
    AimedCast _aimed;
    uint32 _spellTime = 0;
    bool _isOnPost = false;
};

// 104278 - Felbound Enforcer: his end is loud enough to be heard.
struct npc_cos_felbound_enforcer : public ScriptedAI
{
    npc_cos_felbound_enforcer(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _ferocity = 10 * IN_MILLISECONDS;
    }

    void JustDied(Unit* /*killer*/) override
    {
        DCPandaria::SayIfText(me, SAY_ENFORCER_DEATH);
        DoCastSelf(SPELL_FEL_DETONATION, true);

        InstanceScript* instance = me->GetInstanceScript();
        if (!instance)
            return;

        for (uint32 post = 0; post < PostOfStatue; ++post)
            if (me->GetExactDist2d(&GuardPosts[post]) < 40.0f)
            {
                SendAction(instance->GetCreature(DATA_TALIXAE), ACTION_GO_TO_POST + int32(post));
                return;
            }
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _ferocity = _ferocity > diff ? _ferocity - diff : 0;

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (!_ferocity)
        {
            DoCastSelf(SPELL_FEROCITY);
            _ferocity = 25 * IN_MILLISECONDS;
            return;
        }

        DoMeleeAttackIfReady();
    }

private:
    uint32 _ferocity = 0;
};

// 112668 - Felfire Imp: jumps out of the eruption.
struct npc_cos_felfire_imp : public ScriptedAI
{
    npc_cos_felfire_imp(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _embers = urand(6, 10) * IN_MILLISECONDS;
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        Position const landing = me->GetNearPosition(frand(6.0f, 9.0f), frand(0.0f, 2.0f * float(M_PI)));
        me->GetMotionMaster()->MoveJump(landing.GetPositionX(), landing.GetPositionY(), landing.GetPositionZ(), 10.0f,
            10.0f);
        _landTime = 1500;
    }

    void DamageDealt(Unit* victim, uint32& damage, DamageEffectType type, SpellSchoolMask /*mask*/) override
    {
        SpareBot(victim, damage, type, 10);
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spell) override
    {
        if (spell->Id == SPELL_DRIFTING_EMBERS_PICK && target->IsAlive())
            me->CastSpell(target, SPELL_DRIFTING_EMBERS_BOLT, true);
    }

    void UpdateAI(uint32 diff) override
    {
        if (_landTime)
        {
            _landTime = _landTime > diff ? _landTime - diff : 0;
            if (!_landTime)
                me->CastSpell(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ(), SPELL_INFERNAL_ERUPTION_IMP,
                    true);
            return;
        }

        if (!UpdateVictim())
            return;

        _embers = _embers > diff ? _embers - diff : 0;

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (!_embers)
        {
            _embers = 14 * IN_MILLISECONDS;
            DoCastSelf(SPELL_DRIFTING_EMBERS);
            return;
        }

        if (DoCastVictim(SPELL_FIREBOLT) != SPELL_CAST_OK)
            DoMeleeAttackIfReady();
    }

private:
    uint32 _embers = 0;
    uint32 _landTime = 0;
};
}

void AddSC_boss_talixae_flamewreath_dc()
{
    using namespace CourtOfStars;
    using namespace CourtOfStars::Talixae;

    RegisterCOSCreatureAI(boss_talixae_flamewreath_dc);
    RegisterCOSCreatureAI(npc_cos_talixae_guard);
    RegisterCOSCreatureAI(npc_cos_felbound_enforcer);
    RegisterCOSCreatureAI(npc_cos_felfire_imp);
}
