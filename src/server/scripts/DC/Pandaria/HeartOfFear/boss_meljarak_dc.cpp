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
 * Heart of Fear (map 1009): Wind Lord Mel'jarak.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/HeartOfFear/boss_meljarak.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   boss_wind_lord_meljarak            creature 62397
 *   npc_meljarak_swarm                 creatures 65498, 65499, 65500
 *   npc_meljarak_whirling_blade        creature 63930
 *   npc_meljarak_wind_bomb             creature 67053
 *   npc_meljarak_resin_pool            creature 67046
 *   npc_meljarak_amber_prison          creature 62531
 *   npc_mantid_spear                   creature 65519
 *   spell_meljarak_amber_prison        spell 121876
 *   spell_meljarak_amber_prison_warning  spell 121881
 *   spell_meljarak_corrosive_resin     spell 122064
 *   spell_meljarak_resin_pool          spell 129005
 *   spell_meljarak_mending             spell 122193
 *
 * The fight: three groups of three stand by him, and each group shares its health. The raid keeps a part of them out of
 * the fight; if it holds more than he puts up with (four, three in heroic mode, fewer when groups have fallen) all of
 * them come free. Every fallen group makes him reckless: he hits harder and is hurt more. In heroic mode a new group
 * lands 45 seconds later. The trappers seal players in amber that others have to open and cover them with resin that
 * comes off while they walk, the menders heal the weakest group, the blademasters strike one player together. He throws
 * his blade, rains blades on all, and from 75 % on lays wind bombs.
 *
 * DC deltas vs LoA:
 *   * The shared health is worked out here, and counts as the players' damage on all three.
 *   * Impaling Spear: the weapon racks (212386) outside the hall give the button by themselves (aura 293). In addition
 *     four Mantid Spears (65519) stand in the hall: who clicks one names a group and throws it.
 *   * Amber Prison: opened by a click as before. A bot does it after 8 seconds, and it breaks by itself after 25.
 *   * The players who are hit by the ground effects are picked here, not by conditions.
 *   * Playerbots do not set off wind bombs and leave no pools of resin; the resin comes off them as if they walked.
 *   * Eight wind bombs and fifteen pools at most.
 *   * His blade leaves with the end of the cast; he is not disarmed meanwhile.
 *   * The nine mantids of the scene on Garalon's terrace (same creatures) leave when Garalon is dead.
 */

#include "Creature.h"
#include "EventMap.h"
#include "InstanceScript.h"
#include "Map.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "TemporarySummon.h"
#include "../pandaria_script_helpers.h"
#include "heart_of_fear_dc.h"
#include "ObjectMgr.h"
#include <array>
#include <deque>
#include <list>
#include <unordered_set>
#include <vector>

using namespace HeartOfFear;

namespace
{
enum MeljarakSpells : uint32
{
    SPELL_WHIRLING_BLADE            = 121896,
    SPELL_WHIRLING_BLADE_THROWN     = 121897,       // the blade in flight, hits nobody
    SPELL_WHIRLING_BLADE_WHIRL      = 122083,       // the whirl around it, the same
    SPELL_WHIRLING_BLADE_DAMAGE     = 121898,
    SPELL_RAIN_OF_BLADES            = 122406,
    SPELL_WIND_BOMB_THROWN          = 131830,
    SPELL_WIND_BOMB                 = 131835,       // the ring of wind around it
    SPELL_WIND_BOMB_EXPLOSION       = 131842,
    SPELL_WATCHFUL_EYE_ALL          = 125933,
    SPELL_WATCHFUL_EYE_TWO_GROUPS   = 125935,
    SPELL_WATCHFUL_EYE_ONE_GROUP    = 125936,
    SPELL_RECKLESSNESS_NORMAL       = 122354,
    SPELL_RECKLESSNESS_HEROIC       = 125873,
    SPELL_MELJARAK_BERSERK          = 120207,

    // The swarm
    SPELL_KORTHIK_STRIKE            = 123962,
    SPELL_KORTHIK_STRIKE_MARK       = 123963,
    SPELL_AMBER_PRISON_CAST         = 121876,
    SPELL_AMBER_PRISON_WARNING      = 121881,
    SPELL_AMBER_PRISON              = 121885,
    SPELL_RESIDUE                   = 122055,
    SPELL_CORROSIVE_RESIN           = 122064,
    SPELL_RESIN_POOL                = 129005,       // the pool; hurts with 122125 every second
    SPELL_MENDING                   = 122193,
    SPELL_MENDING_HEAL              = 122147,
    SPELL_QUICKENING                = 122149,
    SPELL_IMPALING_SPEAR            = 122224,

    // Stock pictures
    SPELL_STRIKE_VISUAL             = 34832         // Hunter's Mark Visual Only
};

enum MeljarakEvents
{
    EVENT_WHIRLING_BLADE            = 1,
    EVENT_RAIN_OF_BLADES,
    EVENT_WIND_BOMB,

    // They run on while he casts
    EVENT_WATCH,
    EVENT_KORTHIK_STRIKE,
    EVENT_STRIKE_TOGETHER,
    EVENT_NEW_KORTHIK,
    EVENT_NEW_SRATHIK,
    EVENT_NEW_ZARTHIK,
    EVENT_BERSERK,

    // The swarm
    EVENT_AMBER_PRISON,
    EVENT_CORROSIVE_RESIN,
    EVENT_MENDING,
    EVENT_QUICKENING
};

enum MeljarakTexts
{
    TALK_GREETING                   = 0,
    TALK_AGGRO                      = 1,
    TALK_SLAY                       = 2,
    TALK_DEATH                      = 3,
    TALK_WHIRLING_BLADE             = 4,
    TALK_RAIN_OF_BLADES             = 5,
    TALK_WATCHFUL_EYE               = 6,
    TALK_GROUP_DIES                 = 7,
    TALK_REINFORCEMENTS             = 8,
    TALK_WHIRLING_BLADE_EMOTE       = 9,
    TALK_RAIN_OF_BLADES_EMOTE       = 10,
    TALK_REINFORCEMENTS_EMOTE       = 11
};

int32 const ActionFlyIn = 100;
uint32 const PointLanded = 1;

Position const HallCenter = { -2095.0f, 476.0f, 503.57f, 3.14f };
float const HallRadius = 75.0f;

struct SwarmGroup
{
    uint32 Entry;
    uint32 NewGroupEvent;
    std::array<Position, 3> Places;
};

std::array<SwarmGroup, 3> const Groups =
{{
    { NPC_KORTHIK_BLADEMASTER, EVENT_NEW_KORTHIK,
        {{ { -2088.58f, 483.26f, 503.57f, 3.2f }, { -2092.15f, 475.87f, 503.57f, 3.2f },
            { -2088.77f, 468.71f, 503.57f, 3.2f } }} },
    { NPC_SRATHIK_AMBER_TRAPPER, EVENT_NEW_SRATHIK,
        {{ { -2072.11f, 498.11f, 503.57f, 3.2f }, { -2080.35f, 493.19f, 503.57f, 3.2f },
            { -2075.78f, 485.97f, 503.57f, 3.2f } }} },
    { NPC_ZARTHIK_BATTLE_MENDER, EVENT_NEW_ZARTHIK,
        {{ { -2076.62f, 467.52f, 503.57f, 3.2f }, { -2080.39f, 459.07f, 503.57f, 3.2f },
            { -2072.23f, 454.48f, 503.57f, 3.2f } }} }
}};

Position const NewGroupStart = { -2028.0f, 476.2f, 520.0f, 3.16f };
Position const NewGroupLanding = { -2061.28f, 476.08f, 503.57f, 3.14f };

std::array<Position, 4> const SpearPlaces =
{{
    { -2090.0f, 456.0f, 503.57f, 1.57f }, { -2090.0f, 496.0f, 503.57f, 4.71f },
    { -2100.0f, 456.0f, 503.57f, 1.57f }, { -2100.0f, 496.0f, 503.57f, 4.71f }
}};

std::size_t const WindBombLimit = 8;
std::size_t const ResinPoolLimit = 15;

bool IsSwarm(uint32 entry)
{
    return std::any_of(Groups.begin(), Groups.end(), [entry](SwarmGroup const& group) { return group.Entry == entry; });
}

// Whoever has fallen out of the fight and would come back with the next blow.
bool IsHeld(Unit const* unit)
{
    return unit->HasBreakableByDamageCrowdControlAura();
}
}

// 62397 - Wind Lord Mel'jarak
struct boss_wind_lord_meljarak : public DCPandariaHOF::HOFBossAI
{
    boss_wind_lord_meljarak(Creature* creature) : HOFBossAI(creature, DATA_MELJARAK, HallCenter, HallRadius) { }

    void Reset() override
    {
        _Reset();
        _roomEvents.Reset();
        _swarmThere = false;
        _spawnTimer = 0;
        _bombsStarted = false;
        _strikeTarget.Clear();
        _bombs.clear();
        _groupsAlive = uint32(Groups.size());
        _groupAlive.fill(true);
        for (uint32 spellId : { SPELL_WATCHFUL_EYE_ALL, SPELL_WATCHFUL_EYE_TWO_GROUPS, SPELL_WATCHFUL_EYE_ONE_GROUP,
            SPELL_RECKLESSNESS_NORMAL, SPELL_RECKLESSNESS_HEROIC, SPELL_MELJARAK_BERSERK, SPELL_WHIRLING_BLADE })
            DCPandariaHOF::RemoveAuraFor(me, spellId);
        ClearPlayers();
        ShowFrame(false);
        me->SetReactState(REACT_AGGRESSIVE);
    }

    void JustEngagedWith(Unit* who) override
    {
        _JustEngagedWith(who);
        if (!me->IsEngaged())
            return;

        SpawnSwarm();
        for (Creature* mantid : Swarm())
            mantid->AI()->DoZoneInCombat();

        ShowFrame(true);
        DCPandaria::SayIfText(me, TALK_AGGRO);
        events.ScheduleEvent(EVENT_WHIRLING_BLADE, 18s);
        events.ScheduleEvent(EVENT_RAIN_OF_BLADES, 30s);
        _roomEvents.ScheduleEvent(EVENT_KORTHIK_STRIKE, 19s);
        _roomEvents.ScheduleEvent(EVENT_WATCH, 1s);
        _roomEvents.ScheduleEvent(EVENT_BERSERK, 8min);
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
        if (summon->GetEntry() != NPC_MANTID_SPEAR)
            summon->SetFaction(me->GetFaction());
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        for (std::size_t i = 0; i < Groups.size(); ++i)
        {
            if (Groups[i].Entry != summon->GetEntry())
                continue;

            summon->DespawnOrUnsummon(5s);
            if (!_groupAlive[i])
                return;

            // The rest of the group falls with the first; they come through here again.
            _groupAlive[i] = false;
            for (Creature* mantid : Swarm(Groups[i].Entry))
                DCPandariaHOF::KillForPlayers(mantid);
            GroupFallen(i);
            return;
        }
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            DCPandaria::SayIfText(me, TALK_SLAY);
    }

    void JustDied(Unit* /*killer*/) override
    {
        DCPandaria::SayIfText(me, TALK_DEATH);
        _JustDied();
        _roomEvents.Reset();
        ClearPlayers();
        ShowFrame(false);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!me->IsEngaged())
        {
            UpdateWaiting(diff);
            return;
        }

        if (!UpdateVictim())
            return;

        if (IsAbandoned(diff))
        {
            EndFight();
            return;
        }

        // The aura of the cast would strike around him for ever; the blade does it on its way.
        if (me->HasAura(SPELL_WHIRLING_BLADE))
        {
            me->RemoveAurasDueToSpell(SPELL_WHIRLING_BLADE);
            ThrowBlade();
        }

        _roomEvents.Update(diff);
        while (uint32 eventId = _roomEvents.ExecuteEvent())
            ExecuteRoomEvent(eventId);

        events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (!_bombsStarted && me->HealthBelowPct(75))
        {
            _bombsStarted = true;
            events.ScheduleEvent(EVENT_WIND_BOMB, 5s);
        }

        while (uint32 eventId = events.ExecuteEvent())
        {
            ExecuteEvent(eventId);
            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_WHIRLING_BLADE:
                DCPandaria::SayIfText(me, TALK_WHIRLING_BLADE);
                DCPandaria::SayIfText(me, TALK_WHIRLING_BLADE_EMOTE);
                DoCastSelf(SPELL_WHIRLING_BLADE);
                events.ScheduleEvent(EVENT_WHIRLING_BLADE, 48s, 64s);
                break;
            case EVENT_RAIN_OF_BLADES:
                DCPandaria::SayIfText(me, TALK_RAIN_OF_BLADES);
                DCPandaria::SayIfText(me, TALK_RAIN_OF_BLADES_EMOTE);
                DoCastSelf(SPELL_RAIN_OF_BLADES);
                events.ScheduleEvent(EVENT_RAIN_OF_BLADES, 48s, 64s);
                break;
            case EVENT_WIND_BOMB:
                LayWindBomb();
                events.ScheduleEvent(EVENT_WIND_BOMB, 18s, 24s);
                break;
            default:
                break;
        }
    }

    // A blow on one of a group is felt by the others too.
    void ShareBlow(Creature const* hit, uint32 damage)
    {
        for (Creature* mantid : Swarm(hit->GetEntry()))
            if (mantid != hit)
                DCPandariaHOF::TakeHealth(mantid, damage);
    }

    // The living ones, for the current call only.
    std::vector<Creature*> Swarm(uint32 entry = 0) const
    {
        std::vector<Creature*> swarm;
        for (ObjectGuid const& guid : summons)
            if (Creature* summon = ObjectAccessor::GetCreature(*me, guid))
                if (summon->IsAlive() && (entry ? summon->GetEntry() == entry : IsSwarm(summon->GetEntry())))
                    swarm.push_back(summon);

        return swarm;
    }

private:
    void UpdateWaiting(uint32 diff)
    {
        _spawnTimer += diff;
        if (_spawnTimer < 1 * IN_MILLISECONDS || me->IsInEvadeMode())
            return;

        _spawnTimer = 0;
        if (!_swarmThere)
            SpawnSwarm();

        if (!_greeted && !DCPandariaHOF::GetFighters(me->GetMap(), HallCenter, 60.0f).empty())
        {
            _greeted = true;
            DCPandaria::SayIfText(me, TALK_GREETING);
        }
    }

    void SpawnSwarm()
    {
        if (_swarmThere)
            return;

        _swarmThere = true;
        me->AddAura(DCPandariaHOF::SpellFor(me, SPELL_WATCHFUL_EYE_ALL), me);
        for (SwarmGroup const& group : Groups)
            for (Position const& place : group.Places)
                me->SummonCreature(group.Entry, place, TEMPSUMMON_MANUAL_DESPAWN);

        for (Position const& place : SpearPlaces)
            me->SummonCreature(NPC_MANTID_SPEAR, place, TEMPSUMMON_MANUAL_DESPAWN);
    }

    void GroupFallen(std::size_t group)
    {
        if (!me->IsEngaged())
            return;

        --_groupsAlive;
        DCPandaria::SayIfText(me, TALK_GROUP_DIES);
        me->AddAura(IsHeroic() ? SPELL_RECKLESSNESS_HEROIC : SPELL_RECKLESSNESS_NORMAL, me);
        if (IsHeroic())
        {
            _roomEvents.ScheduleEvent(Groups[group].NewGroupEvent, 45s);
            return;
        }

        // The fewer are left, the fewer he lets go.
        for (uint32 spellId : { SPELL_WATCHFUL_EYE_ALL, SPELL_WATCHFUL_EYE_TWO_GROUPS, SPELL_WATCHFUL_EYE_ONE_GROUP })
            DCPandariaHOF::RemoveAuraFor(me, spellId);
        if (_groupsAlive)
            me->AddAura(_groupsAlive == 2 ? SPELL_WATCHFUL_EYE_TWO_GROUPS : SPELL_WATCHFUL_EYE_ONE_GROUP, me);
    }

    void CallNewGroup(uint32 eventId)
    {
        for (std::size_t i = 0; i < Groups.size(); ++i)
        {
            if (Groups[i].NewGroupEvent != eventId || _groupAlive[i])
                continue;

            _groupAlive[i] = true;
            ++_groupsAlive;
            DCPandaria::SayIfText(me, TALK_REINFORCEMENTS);
            DCPandaria::SayIfText(me, TALK_REINFORCEMENTS_EMOTE);
            for (uint8 k = 0; k < 3; ++k)
            {
                float const side = (k - 1) * 5.0f;
                Position start = NewGroupStart;
                Position landing = NewGroupLanding;
                start.m_positionY += side;
                landing.m_positionY += side;
                if (Creature* mantid = me->SummonCreature(Groups[i].Entry, start, TEMPSUMMON_MANUAL_DESPAWN))
                {
                    mantid->AI()->DoAction(ActionFlyIn);
                    mantid->GetMotionMaster()->MoveJump(landing, 15.0f, 6.0f, PointLanded);
                }
            }
        }
    }

    uint32 HeldLimit() const
    {
        if (IsHeroic())
            return 3;

        return _groupsAlive == 3 ? 4 : _groupsAlive == 2 ? 2 : 0;
    }

    void Watch()
    {
        std::vector<Creature*> const swarm = Swarm();
        if (std::size_t(std::count_if(swarm.begin(), swarm.end(), &IsHeld)) <= HeldLimit())
            return;

        DCPandaria::SayIfText(me, TALK_WATCHFUL_EYE);
        for (Creature* mantid : swarm)
            if (IsHeld(mantid))
                mantid->RemoveAurasWithInterruptFlags(AURA_INTERRUPT_FLAG_TAKE_DAMAGE);
    }

    void ThrowBlade()
    {
        // To the player who stands farthest away.
        Player* farthest = nullptr;
        for (Player* player : Fighters())
            if (!player->IsCharmed() && (!farthest || me->GetExactDist2d(player) > me->GetExactDist2d(farthest)))
                farthest = player;

        if (!farthest)
            return;

        Position place = me->GetPosition();
        place.SetOrientation(me->GetAngle(farthest));
        me->SummonCreature(NPC_WHIRLING_BLADE, place, TEMPSUMMON_TIMED_DESPAWN, 15 * IN_MILLISECONDS);
    }

    void LayWindBomb()
    {
        Player* target = DCPandariaHOF::PickVictim(me, 100.0f);
        if (!target)
            return;

        Creature* bomb = me->SummonCreature(NPC_WIND_BOMB, *target, TEMPSUMMON_MANUAL_DESPAWN);
        if (!bomb)
            return;

        _bombs.push_back(bomb->GetGUID());
        if (_bombs.size() <= WindBombLimit)
            return;

        if (Creature* oldest = ObjectAccessor::GetCreature(*me, _bombs.front()))
            oldest->DespawnOrUnsummon();
        _bombs.pop_front();
    }

    void ExecuteRoomEvent(uint32 eventId)
    {
        switch (eventId)
        {
            case EVENT_WATCH:
                Watch();
                _roomEvents.ScheduleEvent(EVENT_WATCH, 1s);
                break;
            case EVENT_KORTHIK_STRIKE:
                if (!Swarm(NPC_KORTHIK_BLADEMASTER).empty())
                    if (Player* target = DCPandariaHOF::PickVictim(me, 100.0f))
                    {
                        _strikeTarget = target->GetGUID();
                        DCPandariaHOF::HoldAura(me, target, SPELL_KORTHIK_STRIKE_MARK, 5s);
                        DCPandariaHOF::HoldAura(target, target, SPELL_STRIKE_VISUAL, 5s);
                        _roomEvents.ScheduleEvent(EVENT_STRIKE_TOGETHER, 4s);
                    }
                _roomEvents.ScheduleEvent(EVENT_KORTHIK_STRIKE, 19s, 29s);
                break;
            case EVENT_STRIKE_TOGETHER:
                StrikeTogether();
                break;
            case EVENT_NEW_KORTHIK:
            case EVENT_NEW_SRATHIK:
            case EVENT_NEW_ZARTHIK:
                CallNewGroup(eventId);
                break;
            case EVENT_BERSERK:
                me->AddAura(SPELL_MELJARAK_BERSERK, me);
                for (Creature* mantid : Swarm())
                    mantid->AddAura(SPELL_MELJARAK_BERSERK, mantid);
                break;
            default:
                break;
        }
    }

    void StrikeTogether()
    {
        for (Creature* korthik : Swarm(NPC_KORTHIK_BLADEMASTER))
        {
            Player* target = ObjectAccessor::GetPlayer(*me, _strikeTarget);
            if (!target || !target->IsAlive())
                break;

            if (korthik->HasUnitState(UNIT_STATE_CONTROLLED) || korthik->HasReactState(REACT_PASSIVE))
                continue;

            korthik->GetMotionMaster()->MoveCharge(target->GetPositionX(), target->GetPositionY(),
                target->GetPositionZ(), 40.0f);
            korthik->CastSpell(target, SPELL_KORTHIK_STRIKE, true);
        }

        _strikeTarget.Clear();
    }

    void ClearPlayers()
    {
        for (uint32 spellId : { SPELL_AMBER_PRISON_WARNING, SPELL_AMBER_PRISON, SPELL_RESIDUE, SPELL_CORROSIVE_RESIN,
            SPELL_KORTHIK_STRIKE_MARK })
            DCPandariaHOF::RemoveAuraFromPlayers(me, spellId);
    }

    EventMap _roomEvents;
    bool _swarmThere = false;
    bool _greeted = false;
    bool _bombsStarted = false;
    uint32 _spawnTimer = 0;
    uint32 _groupsAlive = 0;
    std::array<bool, 3> _groupAlive = {{ true, true, true }};
    ObjectGuid _strikeTarget;
    std::deque<ObjectGuid> _bombs;
};

// 65498 Zar'thik Battle-Mender, 65499 Sra'thik Amber-Trapper, 65500 Kor'thik Elite Blademaster
struct npc_meljarak_swarm : public ScriptedAI
{
    npc_meljarak_swarm(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _events.Reset();
        if (!GetBoss())
            DCPandariaHOF::MakeProp(me);
    }

    void DoAction(int32 action) override
    {
        if (action != ActionFlyIn)
            return;

        _landingTimer = 4 * IN_MILLISECONDS;
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
    }

    void JustEngagedWith(Unit* who) override
    {
        Creature* boss = GetBoss();
        if (boss && boss->IsAlive() && !boss->IsEngaged())
            boss->AI()->AttackStart(who);

        if (me->GetEntry() == NPC_SRATHIK_AMBER_TRAPPER)
        {
            _events.ScheduleEvent(EVENT_AMBER_PRISON, 13s, 24s);
            _events.ScheduleEvent(EVENT_CORROSIVE_RESIN, 8s, 20s);
        }
        else if (me->GetEntry() == NPC_ZARTHIK_BATTLE_MENDER)
        {
            _events.ScheduleEvent(EVENT_MENDING, 30s, 49s);
            _events.ScheduleEvent(EVENT_QUICKENING, 12s, 28s);
        }
    }

    // They do not go home while he fights.
    void EnterEvadeMode(EvadeReason why) override
    {
        Creature* boss = GetBoss();
        if (boss && boss->IsAlive() && boss->IsEngaged())
        {
            DoZoneInCombat();
            return;
        }

        ScriptedAI::EnterEvadeMode(why);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/) override
    {
        if (!damage || damage >= me->GetHealth())
            return;

        if (Creature* boss = GetBoss())
            if (auto* meljarak = dynamic_cast<boss_wind_lord_meljarak*>(boss->AI()))
                meljarak->ShareBlow(me, damage);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!GetBoss())
        {
            UpdateScenery(diff);
            return;
        }

        if (_landingTimer)
        {
            _landingTimer -= std::min(_landingTimer, diff);
            if (!_landingTimer)
            {
                me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
                me->SetReactState(REACT_AGGRESSIVE);
                me->SetHomePosition(*me);
                DoZoneInCombat();
            }
            return;
        }

        if (!UpdateVictim())
            return;

        _events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING | UNIT_STATE_CONTROLLED))
            return;

        if (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_AMBER_PRISON:
                    DoCastSelf(SPELL_AMBER_PRISON_CAST);
                    _events.ScheduleEvent(EVENT_AMBER_PRISON, 35s, 70s);
                    break;
                case EVENT_CORROSIVE_RESIN:
                    DoCastSelf(SPELL_CORROSIVE_RESIN);
                    _events.ScheduleEvent(EVENT_CORROSIVE_RESIN, 25s, 32s);
                    break;
                case EVENT_MENDING:
                    DoCastSelf(SPELL_MENDING);
                    _events.ScheduleEvent(EVENT_MENDING, 37s, 62s);
                    break;
                case EVENT_QUICKENING:
                    DoCastSelf(SPELL_QUICKENING);
                    _events.ScheduleEvent(EVENT_QUICKENING, 33s, 54s);
                    break;
                default:
                    break;
            }
            return;
        }

        DoMeleeAttackIfReady();
    }

private:
    // Nullptr for the ones that belong to the scene on Garalon's terrace.
    Creature* GetBoss() const
    {
        TempSummon* summon = me->ToTempSummon();
        return summon ? summon->GetSummonerCreatureBase() : nullptr;
    }

    void UpdateScenery(uint32 diff)
    {
        _sceneTimer += diff;
        if (_sceneTimer < 5 * IN_MILLISECONDS)
            return;

        _sceneTimer = 0;
        InstanceScript* instance = me->GetInstanceScript();
        if (instance && me->IsVisible() && instance->GetBossState(DATA_GARALON) == DONE)
            me->SetVisible(false);
    }

    EventMap _events;
    uint32 _landingTimer = 0;
    uint32 _sceneTimer = 0;
};

// 63930 - Whirling Blade: out and back again, once through everybody each way
struct npc_meljarak_whirling_blade : public ScriptedAI
{
    npc_meljarak_whirling_blade(Creature* creature) : ScriptedAI(creature)
    {
        DCPandariaHOF::MakeProp(me);
        _start = me->GetPosition();
    }

    void AttackStart(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void MovementInform(uint32 type, uint32 pointId) override
    {
        if (type != POINT_MOTION_TYPE)
            return;

        _hit.clear();
        _next = pointId + 1;
    }

    void UpdateAI(uint32 /*diff*/) override
    {
        if (_next == 3)
        {
            me->DespawnOrUnsummon();
            return;
        }

        if (_next)
        {
            Position const place = _next == 1
                ? DCPandariaHOF::PointFrom(_start, frand(35.0f, 42.0f), _start.GetOrientation()) : _start;
            // Players see only the thrown blade; it flies as fast as this creature moves.
            for (uint32 spellId : { SPELL_WHIRLING_BLADE_THROWN, SPELL_WHIRLING_BLADE_WHIRL })
                me->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), spellId, true);
            me->GetMotionMaster()->MovePoint(_next, place, FORCED_MOVEMENT_NONE, 24.0f, false);
            _next = 0;
        }

        for (Player* player : DCPandariaHOF::GetFighters(me->GetMap(), *me, 5.0f))
            if (_hit.insert(player->GetGUID()).second)
                DCPandariaHOF::StrikeWith(me, player, SPELL_WHIRLING_BLADE_DAMAGE, 1.0f, EFFECT_0, 30);
    }

private:
    Position _start;
    uint32 _next = 1;
    std::unordered_set<ObjectGuid> _hit;
};

// 67053 - Wind Bomb
struct npc_meljarak_wind_bomb : public ScriptedAI
{
    npc_meljarak_wind_bomb(Creature* creature) : ScriptedAI(creature)
    {
        DCPandariaHOF::MakeProp(me);
        me->SetCombatMovement(false);
    }

    void AttackStart(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        if (_exploded)
            return;

        if (!_age)
        {
            // The client draws the ring by the size of its bearer: on the bomb itself it would be 39 yards wide.
            if (Creature* ring = me->SummonTrigger(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ(), 0.0f, 0,
                true))
            {
                _ring = ring->GetGUID();
                ring->CastSpell(ring, SPELL_WIND_BOMB, true);
            }

            DoCastSelf(SPELL_WIND_BOMB_THROWN, true);
        }

        _age += std::max<uint32>(diff, 1);
        _checkTimer += diff;
        if (_age < 4 * IN_MILLISECONDS || _checkTimer < 500)
            return;

        _checkTimer = 0;
        for (Player* player : DCPandariaHOF::GetFighters(me->GetMap(), *me, 5.0f))
            if (!DCPandariaHOF::IsBot(player))
            {
                DoCastSelf(SPELL_WIND_BOMB_EXPLOSION, true);
                me->DespawnOrUnsummon(500ms);
                _exploded = true;
                return;
            }
    }

    void OnDespawn() override
    {
        // Not at once: this runs also while the map unloads, and then nothing may be put on its remove list.
        if (Creature* ring = ObjectAccessor::GetCreature(*me, _ring))
            ring->DespawnOrUnsummon(1ms);
    }

private:
    ObjectGuid _ring;
    uint32 _age = 0;
    uint32 _checkTimer = 0;
    bool _exploded = false;
};

// 67046 - Corrosive Resin Pool
struct npc_meljarak_resin_pool : public ScriptedAI
{
    npc_meljarak_resin_pool(Creature* creature) : ScriptedAI(creature)
    {
        DCPandariaHOF::MakeProp(me);
        me->SetCombatMovement(false);
    }

    void Reset() override
    {
        if (!me->HasAura(SPELL_RESIN_POOL))
            DoCastSelf(SPELL_RESIN_POOL, true);
    }

    void AttackStart(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }
    void UpdateAI(uint32 /*diff*/) override { }
};

// 62531 - Amber Prison: somebody else has to open it
struct npc_meljarak_amber_prison : public ScriptedAI
{
    npc_meljarak_amber_prison(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_DISABLE_MOVE);
        me->ReplaceAllNpcFlags(UNIT_NPC_FLAG_GOSSIP);         // no spell click: 46598 would seat the helper
    }

    void AttackStart(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void SetGUID(ObjectGuid const& guid, int32 /*id*/) override
    {
        _prisoner = guid;
    }

    void sGossipHello(Player* player) override
    {
        CloseGossipMenuFor(player);
        if (CanHelp(player))
            Open(player);
    }

    void UpdateAI(uint32 diff) override
    {
        _checkTimer += diff;
        if (_checkTimer < 500)
            return;

        _age += _checkTimer;
        _checkTimer = 0;
        Player* prisoner = ObjectAccessor::GetPlayer(*me, _prisoner);
        if (!prisoner || !prisoner->IsAlive() || !prisoner->HasAura(SPELL_AMBER_PRISON))
        {
            me->DespawnOrUnsummon();
            return;
        }

        if (_age >= 25 * IN_MILLISECONDS)
        {
            Open(nullptr);
            return;
        }

        if (_age >= 8 * IN_MILLISECONDS)
            for (Player* player : DCPandariaHOF::GetFighters(me->GetMap(), *me, 60.0f))
                if (DCPandariaHOF::IsBot(player) && CanHelp(player))
                {
                    Open(player);
                    return;
                }
    }

private:
    bool CanHelp(Player const* player) const
    {
        return player->IsAlive() && !player->IsCharmed() && player->GetGUID() != _prisoner
            && !player->HasAura(SPELL_RESIDUE) && !player->HasAura(SPELL_AMBER_PRISON);
    }

    void Open(Player* helper)
    {
        if (Player* prisoner = ObjectAccessor::GetPlayer(*me, _prisoner))
            prisoner->RemoveAurasDueToSpell(SPELL_AMBER_PRISON);
        if (helper)
            helper->AddAura(SPELL_RESIDUE, helper);

        me->DespawnOrUnsummon();
    }

    ObjectGuid _prisoner;
    uint32 _checkTimer = 0;
    uint32 _age = 0;
};

// 65519 - Mantid Spear: the ones in the hall can be thrown at the swarm
struct npc_mantid_spear : public ScriptedAI
{
    npc_mantid_spear(Creature* creature) : ScriptedAI(creature)
    {
        DCPandariaHOF::MakeProp(me);
    }

    void AttackStart(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }
    void UpdateAI(uint32 /*diff*/) override { }

    void IsSummonedBy(WorldObject* summoner) override
    {
        if (!summoner || summoner->GetEntry() != NPC_MELJARAK)
            return;

        me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        me->SetNpcFlag(UNIT_NPC_FLAG_GOSSIP);
    }

    void sGossipHello(Player* player) override
    {
        ClearGossipMenuFor(player);
        for (std::size_t i = 0; i < Groups.size(); ++i)
            if (CreatureTemplate const* info = sObjectMgr->GetCreatureTemplate(Groups[i].Entry))
                AddGossipItemFor(player, GOSSIP_ICON_BATTLE, info->Name, GOSSIP_SENDER_MAIN, uint32(i));
        SendGossipMenuFor(player, DEFAULT_GOSSIP_MESSAGE, me);
    }

    void sGossipSelect(Player* player, uint32 /*menuId*/, uint32 item) override
    {
        CloseGossipMenuFor(player);
        TempSummon* summon = me->ToTempSummon();
        Creature* boss = summon ? summon->GetSummonerCreatureBase() : nullptr;
        auto* meljarak = boss ? dynamic_cast<boss_wind_lord_meljarak*>(boss->AI()) : nullptr;
        if (!meljarak || item >= Groups.size() || !boss->IsEngaged() || !player->IsAlive())
            return;

        // The one the fewest players look at: a blow would wake it at once.
        Creature* best = nullptr;
        std::size_t bestCount = 0;
        for (Creature* mantid : meljarak->Swarm(Groups[item].Entry))
        {
            if (IsHeld(mantid) || !player->IsWithinDistInMap(mantid, 40.0f) || !player->IsWithinLOSInMap(mantid))
                continue;

            std::size_t count = 0;
            for (Player const* other : DCPandariaHOF::GetFighters(me->GetMap(), *mantid, 60.0f))
                if (other->GetTarget() == mantid->GetGUID())
                    ++count;

            if (!best || count < bestCount)
            {
                best = mantid;
                bestCount = count;
            }
        }

        if (best)
            player->CastSpell(best, SPELL_IMPALING_SPEAR, false);
    }
};

// 121876 - Amber Prison: who is to be sealed. In LoA every spell of the chain is cast by the player himself.
class spell_meljarak_amber_prison : public SpellScript
{
    PrepareSpellScript(spell_meljarak_amber_prison);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_AMBER_PRISON_WARNING, SPELL_AMBER_PRISON });
    }

    void PickTargets(std::list<WorldObject*>& targets)
    {
        targets.clear();
        if (Creature* caster = GetCaster()->ToCreature())
            for (Player* player : DCPandariaHOF::PickVictims(caster, 150.0f,
                caster->GetMap()->Is25ManRaid() ? 2 : 1, SPELL_AMBER_PRISON))
                targets.push_back(player);
    }

    void Warn(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
        GetCaster()->AddAura(SPELL_AMBER_PRISON_WARNING, GetHitUnit());
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_meljarak_amber_prison::PickTargets, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENEMY);
        OnEffectHitTarget += SpellEffectFn(spell_meljarak_amber_prison::Warn, EFFECT_0, SPELL_EFFECT_FORCE_CAST);
    }
};

// 121881 - Amber Prison: three seconds to get away from the others
class spell_meljarak_amber_prison_warning : public AuraScript
{
    PrepareAuraScript(spell_meljarak_amber_prison_warning);

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        PreventDefaultAction();
    }

    void Seal(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Player* target = GetTarget()->ToPlayer();
        if (!target || GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_EXPIRE)
            return;

        for (Player* player : DCPandariaHOF::GetFighters(target->GetMap(), *target, 2.0f))
        {
            if (player->HasAura(SPELL_AMBER_PRISON) || !player->AddAura(SPELL_AMBER_PRISON, player)
                || !player->HasAura(SPELL_AMBER_PRISON))
                continue;

            if (Creature* prison = player->SummonCreature(NPC_AMBER_PRISON, *player, TEMPSUMMON_MANUAL_DESPAWN))
                prison->AI()->SetGUID(player->GetGUID());
        }
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_meljarak_amber_prison_warning::HandlePeriodic, EFFECT_0,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_meljarak_amber_prison_warning::Seal, EFFECT_0,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
    }
};

// 122064 - Corrosive Resin: one player who has none
class spell_meljarak_corrosive_resin : public SpellScript
{
    PrepareSpellScript(spell_meljarak_corrosive_resin);

    void PickTarget(std::list<WorldObject*>& targets)
    {
        targets.clear();
        Creature* caster = GetCaster()->ToCreature();
        if (!caster)
            return;

        // Both effects go to the same player.
        if (!_target)
            if (Player* player = DCPandariaHOF::PickVictim(caster, 150.0f, SPELL_CORROSIVE_RESIN))
                _target = player->GetGUID();

        if (Player* player = ObjectAccessor::GetPlayer(*caster, _target))
            targets.push_back(player);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_meljarak_corrosive_resin::PickTarget,
            EFFECT_ALL, TARGET_UNIT_SRC_AREA_ENEMY);
    }

    ObjectGuid _target;
};

// It comes off in five parts while the player walks, and each part stays on the ground.
class spell_meljarak_corrosive_resin_aura : public AuraScript
{
    PrepareAuraScript(spell_meljarak_corrosive_resin_aura);

    void Fill(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        SetStackAmount(5);
    }

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        Player* target = GetTarget()->ToPlayer();
        if (!target)
            return;

        bool const bot = DCPandariaHOF::IsBot(target);
        if (!bot && !target->isMoving())
            return;

        if (!bot)
            LeavePool(target);

        // Not before the tick is over: the last stack takes the aura with it.
        _wornOff = true;
    }

    void WearOff(AuraEffect* /*aurEff*/)
    {
        if (!_wornOff)
            return;

        _wornOff = false;
        ModStackAmount(-1);
    }

    void LeavePool(Player* target)
    {
        InstanceScript* instance = target->GetInstanceScript();
        Creature* boss = instance ? instance->GetCreature(DATA_MELJARAK_BOSS) : nullptr;
        if (!boss || !boss->IsEngaged())
            return;

        auto* meljarak = dynamic_cast<boss_wind_lord_meljarak*>(boss->AI());
        if (!meljarak || meljarak->Swarm(NPC_CORROSIVE_RESIN_POOL).size() >= ResinPoolLimit)
            return;

        boss->SummonCreature(NPC_CORROSIVE_RESIN_POOL, *target, TEMPSUMMON_TIMED_DESPAWN, 60 * IN_MILLISECONDS);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_meljarak_corrosive_resin_aura::Fill, EFFECT_0,
            SPELL_AURA_PERIODIC_DAMAGE, AURA_EFFECT_HANDLE_REAL);
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_meljarak_corrosive_resin_aura::HandlePeriodic, EFFECT_0,
            SPELL_AURA_PERIODIC_DAMAGE);
        OnEffectUpdatePeriodic += AuraEffectUpdatePeriodicFn(spell_meljarak_corrosive_resin_aura::WearOff, EFFECT_0,
            SPELL_AURA_PERIODIC_DAMAGE);
    }

    bool _wornOff = false;
};

// 129005 - Corrosive Resin, the pool: an area aura for a party, but the mantids near by are no part of it
class spell_meljarak_resin_pool : public AuraScript
{
    PrepareAuraScript(spell_meljarak_resin_pool);

    bool IsPool(Unit* target)
    {
        return target == GetUnitOwner();
    }

    void Register() override
    {
        DoCheckAreaTarget += AuraCheckAreaTargetFn(spell_meljarak_resin_pool::IsPool);
    }
};

// 122193 - Mending: the group that is worst off
class spell_meljarak_mending : public SpellScript
{
    PrepareSpellScript(spell_meljarak_mending);

    void PickGroup(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject const* target)
        {
            return !target->IsCreature() || !IsSwarm(target->GetEntry()) || !target->ToUnit()->IsAlive();
        });
        if (targets.empty())
            return;

        auto const worst = std::min_element(targets.begin(), targets.end(),
            [](WorldObject const* left, WorldObject const* right)
        {
            return left->ToUnit()->GetHealthPct() < right->ToUnit()->GetHealthPct();
        });
        uint32 const entry = (*worst)->GetEntry();
        targets.remove_if([entry](WorldObject const* target) { return target->GetEntry() != entry; });
    }

    // The spell it would trigger looks for its own targets.
    void PreventTrigger(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
    }

    void Mend(SpellEffIndex /*effIndex*/)
    {
        Unit* target = GetHitUnit();
        SpellInfo const* heal = sSpellMgr->GetSpellInfo(DCPandariaHOF::SpellFor(GetCaster(), SPELL_MENDING_HEAL));
        if (!heal)
            return;

        HealInfo info(GetCaster(), target, target->CountPctFromMaxHealth(heal->Effects[EFFECT_0].CalcValue()), heal,
            heal->GetSchoolMask());
        GetCaster()->HealBySpell(info);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_meljarak_mending::PickGroup, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ALLY);
        OnEffectHitTarget += SpellEffectFn(spell_meljarak_mending::Mend, EFFECT_0, SPELL_EFFECT_DUMMY);
        OnEffectLaunch += SpellEffectFn(spell_meljarak_mending::PreventTrigger, EFFECT_1,
            SPELL_EFFECT_TRIGGER_SPELL);
    }
};

void AddSC_boss_meljarak_dc()
{
    RegisterHOFCreatureAI(boss_wind_lord_meljarak);
    RegisterHOFCreatureAI(npc_meljarak_swarm);
    RegisterHOFCreatureAI(npc_meljarak_whirling_blade);
    RegisterHOFCreatureAI(npc_meljarak_wind_bomb);
    RegisterHOFCreatureAI(npc_meljarak_resin_pool);
    RegisterHOFCreatureAI(npc_meljarak_amber_prison);
    RegisterHOFCreatureAI(npc_mantid_spear);
    RegisterSpellScript(spell_meljarak_amber_prison);
    RegisterSpellScript(spell_meljarak_amber_prison_warning);
    RegisterSpellAndAuraScriptPair(spell_meljarak_corrosive_resin, spell_meljarak_corrosive_resin_aura);
    RegisterSpellScript(spell_meljarak_resin_pool);
    RegisterSpellScript(spell_meljarak_mending);
}
