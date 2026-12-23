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
 * Mogu'shan Palace (map 994): Gekkan and the four Glintrok kinds, his own and those in the halls above.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/MogushanPalace/boss_gekkan.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   boss_gekkan                        creature 61243
 *   npc_glintrok_ironhide              creatures 61337 (Gekkan's), 61242
 *   npc_glintrok_skulker               creatures 61338 (Gekkan's), 61240
 *   npc_glintrok_oracle                creatures 61339 (Gekkan's), 61239
 *   npc_glintrok_hexxer                creatures 61340 (Gekkan's), 61216
 *
 * Gekkan cannot die before his four guards: beaten first, he lies there until the last of them falls.
 *
 * DC deltas vs LoA:
 *   * Whoever of the five is attacked brings the other four. LoA helped the oracle in only.
 *   * Gekkan gives up a victim who stands on the gallery (LoA), but takes a bot down to him first.
 *   * Oracles and hexxers walk up to 30 yards; LoA nailed them to the floor. The oracle heals when somebody needs it.
 *   * The oracles in the hall (61239) have the same script as Gekkan's; the dump gives them none.
 */

#include "ObjectAccessor.h"
#include "Random.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "../pandaria_script_helpers.h"
#include "mogushan_palace_dc.h"
#include <vector>

namespace MogushanPalace::Gekkan
{
enum Texts
{
    SAY_INTRO                       = 0,
    SAY_SLAY                        = 1,
    SAY_INSPIRATION                 = 2,
    SAY_AGGRO                       = 3,
    SAY_DEATH                       = 4
};

enum Spells
{
    // Gekkan
    SPELL_RECKLESS_INSPIRATION      = 118988,
    SPELL_RECKLESS_INSPIRATION_SELF = 129262,

    // Glintrok Ironhide
    SPELL_IRON_PROTECTOR            = 118958,

    // Glintrok Skulker
    SPELL_SHANK                     = 118963,
    SPELL_STEALTH                   = 118969,

    // Glintrok Oracle
    SPELL_FIRE_BOLT                 = 118936,
    SPELL_CLEANSING_FLAME           = 118940,

    // Glintrok Hexxer
    SPELL_HEX_OF_LETHARGY           = 118903,
    SPELL_DARK_BOLT                 = 118917
};

enum Actions
{
    ACTION_GUARD_DIED               = 1
};

uint32 const Guards[] = { NPC_GEKKAN_IRONHIDE, NPC_GEKKAN_SKULKER, NPC_GEKKAN_ORACLE, NPC_GEKKAN_HEXXER };

// The floor of the vault before him. The gallery is 26 yards higher.
Position const VaultFloor = { -4398.0f, -2612.0f, -54.3f, 1.57f };
float const GalleryHeight = -45.0f;

// 61243 - Gekkan
struct boss_gekkan : public BossAI
{
    enum GekkanEvents
    {
        EVENT_INSPIRATION           = 1,
        EVENT_PLACE_CHECK
    };

    boss_gekkan(Creature* creature) : BossAI(creature, DATA_GEKKAN)
    {
        DCPandariaMGP::MakeSteadfast(me);
    }

    void Reset() override
    {
        _Reset();
        _down = false;
        _onGallery = 0;
        me->SetReactState(REACT_AGGRESSIVE);
        me->SetStandState(UNIT_STAND_STATE_STAND);
        me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE);

        for (Creature* guard : GetGuards(false))
            guard->Respawn(true);
    }

    void MoveInLineOfSight(Unit* who) override
    {
        if (!_introDone && who->IsPlayer() && me->IsWithinDistInMap(who, 60.0f))
        {
            _introDone = true;
            DCPandaria::SayIfText(me, SAY_INTRO);
        }

        // Nobody is noticed from the vault's gallery.
        if (who->GetPositionZ() < GalleryHeight)
            BossAI::MoveInLineOfSight(who);
    }

    void JustEngagedWith(Unit* who) override
    {
        _JustEngagedWith(who);
        DCPandaria::SayIfText(me, SAY_AGGRO);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        DCPandariaMGP::GatherBots(me->GetMap(), VaultFloor, 70.0f, 15.0f);

        for (Creature* guard : GetGuards(true))
            if (!guard->IsInCombat())
                guard->AI()->AttackStart(who);

        events.ScheduleEvent(EVENT_INSPIRATION, 10s, 16s);
        events.ScheduleEvent(EVENT_PLACE_CHECK, 2s);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            DCPandaria::SayIfText(me, SAY_SLAY);
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_GUARD_DIED || _down || !me->IsInCombat())
            return;

        DCPandaria::SayIfText(me, SAY_INSPIRATION);
        DoCastSelf(SPELL_RECKLESS_INSPIRATION_SELF, true);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType type, SpellSchoolMask mask) override
    {
        if (!_down && damage >= me->GetHealth() && !GetGuards(true).empty())
            _down = true;

        // UpdateAI lays him down: the hit may come from an aura that is still at work.
        if (_down)
            damage = 0;

        BossAI::DamageTaken(attacker, damage, type, mask);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        _down = false;

        for (Creature* guard : GetGuards(true))
            if (guard->IsInCombat())
                guard->AI()->EnterEvadeMode(why);

        BossAI::EnterEvadeMode(why);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        if (!me->HasUnitFlag(UNIT_FLAG_NOT_SELECTABLE))
            DCPandaria::SayIfText(me, SAY_DEATH);
        me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
    }

    void UpdateAI(uint32 diff) override
    {
        if (_down)
        {
            LieDown(diff);
            return;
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
                case EVENT_INSPIRATION:
                    Inspire();
                    events.ScheduleEvent(EVENT_INSPIRATION, 15s, 21s);
                    break;
                case EVENT_PLACE_CHECK:
                    if (!CheckPlace())
                        return;
                    events.ScheduleEvent(EVENT_PLACE_CHECK, 2s);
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
    std::vector<Creature*> GetGuards(bool alive) const
    {
        std::vector<Creature*> guards;
        for (uint32 const entry : Guards)
            if (Creature* guard = me->FindNearestCreature(entry, 100.0f, alive))
                guards.push_back(guard);

        return guards;
    }

    void Inspire()
    {
        std::vector<Creature*> const guards = GetGuards(true);
        if (guards.empty())
            return;

        DCPandaria::SayIfText(me, SAY_INSPIRATION);
        DoCast(guards[urand(0, uint32(guards.size()) - 1)], SPELL_RECKLESS_INSPIRATION);
    }

    // False when he has gone home.
    bool CheckPlace()
    {
        if (DCPandariaMGP::IsWipe(me->GetMap(), VaultFloor, 100.0f))
        {
            EnterEvadeMode(EVADE_REASON_NO_HOSTILES);
            return false;
        }

        Unit* victim = me->GetVictim();
        if (!victim || victim->GetPositionZ() < GalleryHeight)
        {
            _onGallery = 0;
            return true;
        }

        if (DCPandariaMGP::IsBot(victim))
        {
            victim->NearTeleportTo(VaultFloor.GetPositionX(), VaultFloor.GetPositionY(), VaultFloor.GetPositionZ(),
                VaultFloor.GetOrientation());
            return true;
        }

        if (++_onGallery < 3)
            return true;

        EnterEvadeMode(EVADE_REASON_BOUNDARY);
        return false;
    }

    void LieDown(uint32 diff)
    {
        if (!me->HasUnitFlag(UNIT_FLAG_NOT_SELECTABLE))
        {
            events.Reset();
            me->InterruptNonMeleeSpells(true);
            me->RemoveAllAuras();
            me->AttackStop();
            me->SetReactState(REACT_PASSIVE);
            me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
            me->StopMoving();
            me->GetMotionMaster()->Clear();
            me->GetMotionMaster()->MoveIdle();
            me->SetHealth(1);
            me->SetStandState(UNIT_STAND_STATE_DEAD);
            DCPandaria::SayIfText(me, SAY_DEATH);
            _downTimer = 1 * IN_MILLISECONDS;

            for (Creature* guard : GetGuards(true))
                guard->CastSpell(guard, SPELL_RECKLESS_INSPIRATION_SELF, true);
        }

        if (_downTimer > diff)
        {
            _downTimer -= diff;
            return;
        }

        _downTimer = 1 * IN_MILLISECONDS;

        if (GetGuards(true).empty())
        {
            _down = false;
            if (Player* killer = me->GetLootRecipient())
                Unit::Kill(killer, me);
            else
                me->KillSelf();
        }
        else if (DCPandariaMGP::IsWipe(me->GetMap(), VaultFloor, 100.0f))
            EnterEvadeMode(EVADE_REASON_NO_HOSTILES);
    }

    uint32 _downTimer = 0;
    uint8 _onGallery = 0;
    bool _down = false;
    bool _introDone = false;
};

// What the four kinds share: two spells on timers, and Gekkan's guards call him.
struct GlintrokAI : public ScriptedAI
{
    enum GlintrokEvents
    {
        EVENT_SPELL_1               = 1,
        EVENT_SPELL_2
    };

    GlintrokAI(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()) { }

    void Reset() override
    {
        events.Reset();
    }

    void JustEngagedWith(Unit* who) override
    {
        ScheduleFight();

        if (Creature* gekkan = GetGekkan())
            if (!gekkan->IsInCombat())
                gekkan->AI()->AttackStart(who);
    }

    void JustDied(Unit* /*killer*/) override
    {
        DCPandariaMGP::SendAction(GetGekkan(), ACTION_GUARD_DIED);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 const eventId = events.ExecuteEvent())
        {
            HandleEvent(eventId);
            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

protected:
    virtual void ScheduleFight() { }
    virtual void HandleEvent(uint32 /*eventId*/) { }

    // Only for his four guards; the others live in the halls above.
    Creature* GetGekkan() const
    {
        if (me->GetEntry() < NPC_GEKKAN_IRONHIDE || me->GetEntry() > NPC_GEKKAN_HEXXER || !_instance)
            return nullptr;

        Creature* gekkan = _instance->GetCreature(DATA_GEKKAN);
        return gekkan && gekkan->IsAlive() && gekkan->IsAIEnabled ? gekkan : nullptr;
    }

private:
    InstanceScript* _instance;
};

// 61337, 61242 - Glintrok Ironhide: halves the damage of everybody close to him.
struct npc_glintrok_ironhide : public GlintrokAI
{
    npc_glintrok_ironhide(Creature* creature) : GlintrokAI(creature) { }

    void Reset() override
    {
        GlintrokAI::Reset();
        DoCastSelf(SPELL_IRON_PROTECTOR, true);
    }
};

// 61338, 61240 - Glintrok Skulker
struct npc_glintrok_skulker : public GlintrokAI
{
    npc_glintrok_skulker(Creature* creature) : GlintrokAI(creature) { }

    void Reset() override
    {
        GlintrokAI::Reset();
        DoCastSelf(SPELL_STEALTH, true);
    }

protected:
    void ScheduleFight() override
    {
        me->RemoveAurasDueToSpell(SPELL_STEALTH);
        events.ScheduleEvent(EVENT_SPELL_1, 2s);
    }

    void HandleEvent(uint32 /*eventId*/) override
    {
        DoCastVictim(SPELL_SHANK);
        events.ScheduleEvent(EVENT_SPELL_1, 7s);
    }
};

// 61339, 61239 - Glintrok Oracle
struct npc_glintrok_oracle : public GlintrokAI
{
    npc_glintrok_oracle(Creature* creature) : GlintrokAI(creature) { }

    void AttackStart(Unit* who) override
    {
        AttackStartCaster(who, 30.0f);
    }

protected:
    void ScheduleFight() override
    {
        events.ScheduleEvent(EVENT_SPELL_1, 4s);
        events.ScheduleEvent(EVENT_SPELL_2, 16s);
    }

    void HandleEvent(uint32 eventId) override
    {
        if (eventId == EVENT_SPELL_1)
        {
            DoCastVictim(SPELL_FIRE_BOLT);
            events.ScheduleEvent(EVENT_SPELL_1, 7s);
        }
        else if (DoSelectLowestHpFriendly(60.0f, 25000))
        {
            DoCastSelf(SPELL_CLEANSING_FLAME);
            events.ScheduleEvent(EVENT_SPELL_2, 25s);
        }
        else
            events.ScheduleEvent(EVENT_SPELL_2, 3s);
    }
};

// 61340, 61216 - Glintrok Hexxer
struct npc_glintrok_hexxer : public GlintrokAI
{
    npc_glintrok_hexxer(Creature* creature) : GlintrokAI(creature) { }

    void AttackStart(Unit* who) override
    {
        AttackStartCaster(who, 30.0f);
    }

protected:
    void ScheduleFight() override
    {
        events.ScheduleEvent(EVENT_SPELL_1, 4s);
        events.ScheduleEvent(EVENT_SPELL_2, 10s);
    }

    void HandleEvent(uint32 eventId) override
    {
        if (eventId == EVENT_SPELL_1)
        {
            DoCastVictim(SPELL_DARK_BOLT);
            events.ScheduleEvent(EVENT_SPELL_1, 5s);
        }
        else
        {
            if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 40.0f, true))
                DoCast(target, SPELL_HEX_OF_LETHARGY);
            events.ScheduleEvent(EVENT_SPELL_2, 20s);
        }
    }
};
}

void AddSC_boss_gekkan_dc()
{
    using namespace MogushanPalace;
    using namespace MogushanPalace::Gekkan;
    RegisterMGPCreatureAI(boss_gekkan);
    RegisterMGPCreatureAI(npc_glintrok_ironhide);
    RegisterMGPCreatureAI(npc_glintrok_skulker);
    RegisterMGPCreatureAI(npc_glintrok_oracle);
    RegisterMGPCreatureAI(npc_glintrok_hexxer);
}
