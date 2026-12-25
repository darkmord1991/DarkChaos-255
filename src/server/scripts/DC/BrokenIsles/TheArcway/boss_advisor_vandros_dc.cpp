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
 * The Arcway (map 1516): Advisor Vandros.
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/TheArcway/boss_advisor_vandros.cpp).
 * LegionCore is GPL-2.0-or-later.
 *
 *   boss_advisor_vandros_dc            creature 98208
 *   npc_arcway_chrono_shard            creature 102849
 *
 * DC deltas vs LegionCore:
 *   * He is hidden and untouchable until the other four are dead, also after a restart.
 *   * The Force Bomb leaves a ring that grows through the hall and hurts who it passes once.
 *   * Banish in Time: the first who comes back to him ends it for all. Bots without a living human at their side are
 *     brought back after twenty-five seconds, and when it ends every bot who is still under way stands in the hall
 *     again. A person who is not back after two minutes is lost in time; the bots left over are brought back then.
 *   * Unstable Mana strikes where its target was a second ago.
 *   * His chrono shards come every twelve seconds instead of every six: there would be more than a group can clear.
 */

#include "ObjectAccessor.h"
#include "PassiveAI.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "../../Pandaria/pandaria_script_helpers.h"
#include "the_arcway_dc.h"
#include <unordered_set>

namespace TheArcway::Vandros
{
enum Texts
{
    // 0 and 1 are the instance's: the hunt is on
    SAY_AGGRO                       = 2,
    SAY_BOMB                        = 3,
    SAY_BANISH                      = 4,
    EMOTE_BANISH                    = 5,
    SAY_COME_BACK                   = 6,
    SAY_SLAY                        = 7,
    SAY_EVADE                       = 8,
    SAY_DEATH                       = 9
};

enum Spells
{
    // Advisor Vandros
    SPELL_ACCELERATING_BLAST        = 203176,
    SPELL_FORCE_BOMB                = 202974,
    SPELL_FORCE_BOMB_LOOK           = 202975,
    SPELL_FORCE_DETONATION          = 203087,
    SPELL_FORCE_NOVA_LOOK           = 203090,
    SPELL_FORCE_NOVA                = 203139,
    SPELL_BANISH_IN_TIME_STUN       = 203922,
    SPELL_BANISH_IN_TIME            = 203882,
    SPELL_BANISHED_IN_TIME          = 203914,
    SPELL_UNSTABLE_MANA             = 220871,
    SPELL_UNSTABLE_MANA_STRIKE      = 220875,

    // Chrono Shard
    SPELL_PULSE_VISUAL              = 203835,
    SPELL_TIME_SPLIT                = 203833
};

float const RoomRadius = 70.0f;
uint32 const BombTime = 5 * IN_MILLISECONDS;
uint32 const NovaTime = 12500;
float const NovaSpeed = 4.5f;                                   // yards a second
uint32 const BanishTime = 2 * MINUTE * IN_MILLISECONDS;
uint32 const BanishTimeOfBots = 25 * IN_MILLISECONDS;
float const ComeBackRange = 20.0f;

// Beside the halls of the four who are dead.
Position const BanishPlaces[] =
{
    { 3134.70f, 4892.10f, 617.64f, 2.86f },
    { 3151.23f, 5109.96f, 623.22f, 2.06f },
    { 3154.38f, 4661.42f, 574.20f, 2.95f },
    { 3327.04f, 4523.76f, 570.80f, 3.25f }
};

// They wait on the way back.
Position const WraithPlaces[] =
{
    { 3202.04f, 4863.76f, 619.78f, 5.94f }, { 3214.42f, 4990.87f, 624.14f, 1.79f },
    { 3237.84f, 4626.11f, 575.03f, 2.78f }, { 3244.24f, 4937.37f, 619.45f, 3.66f },
    { 3263.59f, 4879.47f, 619.14f, 0.64f }, { 3323.22f, 4962.37f, 619.30f, 0.00f },
    { 3348.97f, 4608.84f, 550.74f, 6.01f }, { 3413.84f, 4714.62f, 590.55f, 0.00f },
    { 3415.29f, 4962.56f, 598.39f, 0.00f }, { 3432.10f, 4775.44f, 590.94f, 0.70f },
    { 3451.70f, 4640.10f, 567.34f, 1.53f }, { 3467.79f, 4543.19f, 571.34f, 0.03f }
};

// 98208 - Advisor Vandros
struct boss_advisor_vandros_dc : public ArcwayBossAI
{
    enum VandrosEvents
    {
        EVENT_ACCELERATING_BLAST    = 1,
        EVENT_CHRONO_SHARDS,
        EVENT_FORCE_BOMB,
        EVENT_UNSTABLE_MANA,
        EVENT_SEND_AWAY
    };

    boss_advisor_vandros_dc(Creature* creature) : ArcwayBossAI(creature, DATA_VANDROS, RoomRadius) { }

    // Also called by the instance when the last of the four has died.
    void Reset() override
    {
        _Reset();
        ClearField();
        _phase = PHASE_FIRST;

        bool const isHere = instance->GetData(DATA_FOUR_ARE_DEAD) != 0;
        me->SetVisible(isHere);
        me->SetImmuneToAll(!isHere);
        me->SetReactState(isHere ? REACT_AGGRESSIVE : REACT_PASSIVE);
    }

    void JustEngagedWith(Unit* who) override
    {
        _JustEngagedWith(who);
        DCPandaria::SayIfText(me, SAY_AGGRO);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        ScheduleFight();
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        if (me->IsInCombat() && !me->IsInEvadeMode())
            DCPandaria::SayIfText(me, SAY_EVADE);

        EndFight();
        ArcwayBossAI::EnterEvadeMode(why);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            DCPandaria::SayIfText(me, SAY_SLAY);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        EndFight();
        DCPandaria::SayIfText(me, SAY_DEATH);
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);     // the wraiths wait where they stand
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spell) override
    {
        if (!target->IsPlayer())
            return;

        if (spell->Id == SPELL_FORCE_BOMB)
        {
            _bombs.push_back({ target->GetPosition(), BombTime });
            ShowSpell(me, target->GetPosition(), SPELL_FORCE_BOMB_LOOK, BombTime);
        }
        else if (spell->Id == SPELL_UNSTABLE_MANA)
        {
            _unstable = target->GetGUID();
            _unstablePlace = target->GetPosition();
            _unstableTime = 0;
        }
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        if (!UpdateFight(diff))
            return;

        if (_phase == PHASE_AWAY)
        {
            UpdateBanish(diff);
            return;
        }

        if (_phase == PHASE_BANISHING)
        {
            if (events.ExecuteEvent() == EVENT_SEND_AWAY)
                SendAway();
            return;
        }

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (_phase == PHASE_FIRST && HealthBelowPct(50))
        {
            BeginBanish();
            return;
        }

        while (uint32 const eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_ACCELERATING_BLAST:
                    DoCastVictim(SPELL_ACCELERATING_BLAST);
                    events.ScheduleEvent(EVENT_ACCELERATING_BLAST, 6s);
                    break;
                case EVENT_CHRONO_SHARDS:
                    for (uint32 i = 0; i < 3; ++i)
                    {
                        Position place = me->GetPosition();
                        me->MovePositionToFirstCollision(place, frand(6.0f, 22.0f), frand(0.0f, 2.0f * float(M_PI)));
                        me->SummonCreature(NPC_CHRONO_SHARD, place, TEMPSUMMON_TIMED_DESPAWN, 10 * IN_MILLISECONDS);
                    }
                    events.ScheduleEvent(EVENT_CHRONO_SHARDS, 12s);
                    break;
                case EVENT_FORCE_BOMB:
                    DCPandaria::SayIfText(me, SAY_BOMB);
                    DoCastSelf(SPELL_FORCE_BOMB);
                    events.ScheduleEvent(EVENT_FORCE_BOMB, 16s);
                    break;
                case EVENT_UNSTABLE_MANA:
                    DoCastSelf(SPELL_UNSTABLE_MANA);
                    events.ScheduleEvent(EVENT_UNSTABLE_MANA, 30s);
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
    enum Phase : uint8
    {
        PHASE_FIRST,
        PHASE_BANISHING,            // he casts, nobody can move
        PHASE_AWAY,                 // the players are somewhere else
        PHASE_SECOND
    };

    struct Bomb
    {
        Position Place;
        uint32 Time;
    };

    struct Nova
    {
        Position Place;
        uint32 Time;
        std::unordered_set<ObjectGuid> Hit;
    };

    void ScheduleFight()
    {
        events.ScheduleEvent(EVENT_ACCELERATING_BLAST, 3s);
        events.ScheduleEvent(EVENT_CHRONO_SHARDS, 6s);
        events.ScheduleEvent(EVENT_FORCE_BOMB, 16s);
    }

    // ---- Banish in Time --------------------------------------------------------------------------------------------

    void BeginBanish()
    {
        _phase = PHASE_BANISHING;
        events.Reset();
        ClearField();
        summons.DespawnAll();
        DCPandaria::SayIfText(me, SAY_BANISH);

        Position const home = me->GetHomePosition();
        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        me->SetImmuneToAll(true, true);
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MoveIdle();
        me->NearTeleportTo(home.GetPositionX(), home.GetPositionY(), home.GetPositionZ(), home.GetOrientation());
        DoCastSelf(SPELL_BANISH_IN_TIME_STUN, true);
        DoCastSelf(SPELL_BANISH_IN_TIME, true);
        events.ScheduleEvent(EVENT_SEND_AWAY, 2500ms);
    }

    void SendAway()
    {
        _phase = PHASE_AWAY;
        _banishTime = 0;
        DCPandaria::SayIfText(me, EMOTE_BANISH);

        for (Position const& place : WraithPlaces)
            me->SummonCreature(NPC_TIMELESS_WRAITH, place, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10 * IN_MILLISECONDS);

        std::vector<Player*> const players = GetFighters(me->GetMap());
        for (Player* player : players)
        {
            player->RemoveAurasDueToSpell(SPELL_BANISH_IN_TIME_STUN);
            player->CastSpell(player, SPELL_BANISHED_IN_TIME, true);
        }

        MovePlayers(players, BanishPlaces[urand(0, uint32(std::size(BanishPlaces)) - 1)]);
    }

    void UpdateBanish(uint32 diff)
    {
        uint32 const before = _banishTime;
        _banishTime += diff;
        if (_banishTime < 4 * IN_MILLISECONDS || before / 500 == _banishTime / 500)
            return;

        std::vector<Player*> const back = GetFighters(me->GetMap(), me->GetPosition(), ComeBackRange, 10.0f);
        if (!back.empty())
        {
            EndBanish(back.front());
            return;
        }

        std::vector<Player*> const players = GetFighters(me->GetMap());
        if (_banishTime >= BanishTime)
        {
            // The bots do not find the way; without people they are brought back at the next look.
            for (Player* player : players)
                if (!IsBot(player))
                    Unit::Kill(me, player);
        }

        if (_banishTime >= BanishTimeOfBots && !players.empty() && std::all_of(players.begin(), players.end(), IsBot))
            BringBack(players);
    }

    // To the edge of his hall, in front of him.
    void BringBack(std::vector<Player*> const& players)
    {
        Position place = me->GetPosition();
        me->MovePositionToFirstCollision(place, 14.0f, 0.0f);
        MovePlayers(players, place);
    }

    void EndBanish(Player* first)
    {
        _phase = PHASE_SECOND;
        summons.DespawnEntry(NPC_TIMELESS_WRAITH);
        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_BANISHED_IN_TIME);
        me->RemoveAurasDueToSpell(SPELL_BANISH_IN_TIME);
        me->InterruptNonMeleeSpells(false);
        me->SetImmuneToAll(false);
        me->SetReactState(REACT_AGGRESSIVE);
        DCPandaria::SayIfText(me, SAY_COME_BACK);

        std::vector<Player*> late = GetFighters(me->GetMap());
        std::erase_if(late, [this](Player* player) { return !IsBot(player) || player->IsWithinDist2d(me, 45.0f); });
        BringBack(late);

        AttackStart(first);
        ScheduleFight();
        events.ScheduleEvent(EVENT_UNSTABLE_MANA, 3s);
    }

    // ---- bombs, rings, unstable mana -------------------------------------------------------------------------------

    void UpdateField(uint32 diff) override
    {
        for (auto itr = _bombs.begin(); itr != _bombs.end();)
        {
            if (itr->Time > diff)
            {
                itr->Time -= diff;
                ++itr;
                continue;
            }

            Position const place = itr->Place;
            itr = _bombs.erase(itr);
            _novas.push_back({ place, 0, { } });
            ShowSpell(me, place, SPELL_FORCE_NOVA_LOOK, NovaTime);
            CastAt(place, SPELL_FORCE_DETONATION);
        }

        for (auto itr = _novas.begin(); itr != _novas.end();)
        {
            float const inner = NovaSpeed * float(itr->Time) / float(IN_MILLISECONDS);
            itr->Time += diff;
            if (itr->Time >= NovaTime)
            {
                itr = _novas.erase(itr);
                continue;
            }

            // Everybody the ring has passed since the last look.
            float const outer = NovaSpeed * float(itr->Time) / float(IN_MILLISECONDS);
            for (Player* player : GetFighters(me->GetMap(), itr->Place, outer, 8.0f))
                if (player->GetExactDist2d(&itr->Place) >= inner - 1.0f && itr->Hit.insert(player->GetGUID()).second)
                    me->CastSpell(player, SPELL_FORCE_NOVA, true);

            ++itr;
        }

        if (_unstable)
            UpdateUnstableMana(diff);
    }

    void UpdateUnstableMana(uint32 diff)
    {
        _unstableTime += diff;
        if (_unstableTime < IN_MILLISECONDS)
            return;

        _unstableTime -= IN_MILLISECONDS;
        Player* player = ObjectAccessor::GetPlayer(*me, _unstable);
        if (!player || !player->IsAlive() || !player->HasAura(SPELL_UNSTABLE_MANA))
        {
            _unstable.Clear();
            return;
        }

        Position const place = _unstablePlace;
        _unstablePlace = player->GetPosition();
        CastAt(place, SPELL_UNSTABLE_MANA_STRIKE, 5);
    }

    void ClearField()
    {
        _bombs.clear();
        _novas.clear();
        _unstable.Clear();
    }

    void EndFight()
    {
        ClearField();
        me->RemoveAurasDueToSpell(SPELL_BANISH_IN_TIME);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        for (uint32 const spellId : { SPELL_BANISHED_IN_TIME, SPELL_BANISH_IN_TIME_STUN, SPELL_UNSTABLE_MANA })
            instance->DoRemoveAurasDueToSpellOnPlayers(spellId);
    }

    Phase _phase = PHASE_FIRST;
    std::vector<Bomb> _bombs;
    std::vector<Nova> _novas;
    ObjectGuid _unstable;
    Position _unstablePlace;
    uint32 _unstableTime = 0;
    uint32 _banishTime = 0;
};

// 102849 - Chrono Shard: drifts a little and splits the time around it after eight seconds.
struct npc_arcway_chrono_shard : public NullCreatureAI
{
    npc_arcway_chrono_shard(Creature* creature) : NullCreatureAI(creature) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_PULSE_VISUAL, true);
        Position place = me->GetPosition();
        me->MovePositionToFirstCollision(place, frand(3.0f, 10.0f), frand(0.0f, 2.0f * float(M_PI)));
        me->GetMotionMaster()->MovePoint(1, place);
    }

    void DamageDealt(Unit* victim, uint32& damage, DamageEffectType type, SpellSchoolMask /*mask*/) override
    {
        SpareBot(victim, damage, type, 8);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!_time)
            return;

        _time = _time > diff ? _time - diff : 0;
        if (_time)
            return;

        DoCastSelf(SPELL_TIME_SPLIT, true);
        me->DespawnOrUnsummon(1s);
    }

private:
    uint32 _time = 8 * IN_MILLISECONDS;
};
}

void AddSC_boss_advisor_vandros_dc()
{
    using namespace TheArcway;
    using namespace TheArcway::Vandros;

    RegisterArcwayCreatureAI(boss_advisor_vandros_dc);
    RegisterArcwayCreatureAI(npc_arcway_chrono_shard);
}
