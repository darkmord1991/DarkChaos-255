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
 * Court of Stars (map 1571): Patrol Captain Gerdo, his guards, his beacons and the Duskwatch Sentries.
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/CourtofStars/boss_patrol_captain_gerdo.cpp).
 * LegionCore is GPL-2.0-or-later.
 *
 *   boss_patrol_captain_gerdo_dc       creature 104215
 *   npc_cos_vigilant_duskwatch         creature 104918
 *   npc_cos_streetsweeper              creature 110403
 *   npc_cos_arcane_beacon              creature 104245
 *   npc_cos_duskwatch_sentry           creature 104251
 *
 * DC deltas vs LegionCore:
 *   * Resonant Slash: the two cones before and behind him are cast by Gerdo himself when his strike lands; the
 *     two helper creatures are gone.
 *   * Arcane Lockdown: a jump takes one of the three charges off, as in Legion. 3.3.5 has no proc for a jump, so his
 *     script watches the players' movement. Bots do not jump: they lose a charge every two seconds.
 *   * The Streetsweeper's beam takes everybody in a line eight yards wide.
 *   * The Flask of the Solemn Night can be poisoned (see npc_cos_diversion): then the first sip is his last.
 *   * A beacon can be put out with a click, by a bot that comes near it, and stays out after a restart.
 *   * The sentry's alarm calls one guard; without a working beacon they simply fight.
 *   * What a player walks out of takes at most a quarter of a bot's health.
 */

#include "InstanceScript.h"
#include "ObjectAccessor.h"
#include "PassiveAI.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "SpellAuras.h"
#include "../../Pandaria/pandaria_script_helpers.h"
#include "court_of_stars_dc.h"
#include <unordered_map>

namespace CourtOfStars::Gerdo
{
enum Texts
{
    // Gerdo
    SAY_AGGRO                       = 0,
    EMOTE_ARCANE_LOCKDOWN           = 1,
    SAY_SIGNAL                      = 2,
    SAY_FLASK                       = 3,
    SAY_DEATH                       = 4,

    // a Suramar Citizen in a window above the plaza
    SAY_CITIZEN_KEEP_IT_DOWN        = 0,

    // Duskwatch Sentry
    SAY_SENTRY_ALARM                = 0,

    // Arcane Beacon
    EMOTE_BEACON                    = 0
};

enum Spells
{
    // Gerdo
    SPELL_RESONANT_SLASH            = 207261,
    SPELL_RESONANT_SLASH_FRONT      = 206574,
    SPELL_RESONANT_SLASH_BACK       = 206580,
    SPELL_SIGNAL_BEACON             = 207806,
    SPELL_FLASK_OF_THE_SOLEMN_NIGHT = 207815,

    // Vigilant Duskwatch
    SPELL_HINDER                    = 215204,

    // Streetsweeper
    SPELL_STREETSWEEPER_LOOK        = 219475,
    SPELL_STREETSWEEPER_WARNING     = 219477,
    SPELL_STREETSWEEPER_BEAM        = 219483,
    SPELL_STREETSWEEPER_DAMAGE      = 219498,

    // Duskwatch Sentry
    SPELL_THROW_TORCH               = 209036,
    SPELL_SOUND_ALARM               = 210261
};

enum Points
{
    POINT_FLASK                     = 1,
    POINT_BEACON                    = 2
};

Position const FlaskPlace = { 1308.29f, 3537.42f, 20.76f };

float const PlazaRadius = 75.0f;

// 104215 - Patrol Captain Gerdo
struct boss_patrol_captain_gerdo_dc : public BossAI
{
    enum GerdoEvents
    {
        EVENT_RESONANT_SLASH        = 1,
        EVENT_ARCANE_LOCKDOWN,
        EVENT_SIGNAL_BEACON,
        EVENT_STREETSWEEPER,
        EVENT_GO_TO_FLASK,
        EVENT_DRINK,
        EVENT_PLACE_CHECK
    };

    boss_patrol_captain_gerdo_dc(Creature* creature) : BossAI(creature, DATA_GERDO)
    {
        MakeSteadfast(me);
    }

    void Reset() override
    {
        _Reset();
        _aimed.Stop(me);
        _flask = FLASK_LATER;
        _locked.clear();
        me->SetReactState(REACT_AGGRESSIVE);
    }

    void JustEngagedWith(Unit* who) override
    {
        _JustEngagedWith(who);
        DCPandaria::SayIfText(me, SAY_AGGRO);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);

        events.ScheduleEvent(EVENT_RESONANT_SLASH, 7s);
        events.ScheduleEvent(EVENT_ARCANE_LOCKDOWN, 15s);
        events.ScheduleEvent(EVENT_STREETSWEEPER, 18s);
        events.ScheduleEvent(EVENT_SIGNAL_BEACON, 23s);
        events.ScheduleEvent(EVENT_PLACE_CHECK, 3s);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        EndFight();
        BossAI::EnterEvadeMode(why);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        EndFight();
        DCPandaria::SayIfText(me, SAY_DEATH);
        if (Creature* citizen = me->FindNearestCreature(NPC_SURAMAR_CITIZEN, 250.0f, true))
            DCPandaria::SayIfText(citizen, SAY_CITIZEN_KEEP_IT_DOWN, nullptr, 4s);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType type, SpellSchoolMask mask) override
    {
        if (_flask == FLASK_LATER && me->HealthBelowPctDamaged(26, damage) && damage < me->GetHealth())
        {
            _flask = FLASK_WANTED;
            events.ScheduleEvent(EVENT_GO_TO_FLASK, 500ms);
        }

        BossAI::DamageTaken(attacker, damage, type, mask);
    }

    void DamageDealt(Unit* victim, uint32& damage, DamageEffectType type, SpellSchoolMask /*mask*/) override
    {
        SpareBot(victim, damage, type);
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        BossAI::OnSpellCast(spell);

        // The strike lands: once ahead, once behind his back.
        if (spell->Id != SPELL_RESONANT_SLASH)
            return;

        float const ahead = me->GetOrientation();
        me->CastSpell(me, SPELL_RESONANT_SLASH_FRONT, true);
        me->SetOrientation(Position::NormalizeOrientation(ahead + float(M_PI)));
        me->CastSpell(me, SPELL_RESONANT_SLASH_BACK, true);
        me->SetOrientation(ahead);
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spell) override
    {
        if (spell->Id != SPELL_ARCANE_LOCKDOWN || !target->IsPlayer())
            return;

        if (Aura* aura = target->GetAura(SPELL_ARCANE_LOCKDOWN, me->GetGUID()))
        {
            aura->SetStackAmount(3);
            _locked[target->GetGUID()] = Lock{ target->IsFalling(), 0 };
        }
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == POINT_FLASK && _flask == FLASK_ON_THE_WAY)
            events.RescheduleEvent(EVENT_DRINK, 500ms);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        WatchJumps(diff);
        events.Update(diff);

        if (_aimed.IsRunning(me) || me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 const eventId = events.ExecuteEvent())
        {
            // On his way to the flask he does nothing else.
            if (_flask == FLASK_ON_THE_WAY && eventId != EVENT_DRINK && eventId != EVENT_PLACE_CHECK)
            {
                events.ScheduleEvent(eventId, 3s);
                continue;
            }

            switch (eventId)
            {
                case EVENT_RESONANT_SLASH:
                    if (Unit* victim = me->GetVictim())
                        _aimed.Start(me, victim, SPELL_RESONANT_SLASH);
                    events.ScheduleEvent(EVENT_RESONANT_SLASH, 12s);
                    break;
                case EVENT_ARCANE_LOCKDOWN:
                    DCPandaria::SayIfText(me, EMOTE_ARCANE_LOCKDOWN);
                    DoCastSelf(SPELL_ARCANE_LOCKDOWN);
                    events.ScheduleEvent(EVENT_ARCANE_LOCKDOWN, 28s);
                    break;
                case EVENT_SIGNAL_BEACON:
                    DCPandaria::SayIfText(me, SAY_SIGNAL);
                    DoCastSelf(SPELL_SIGNAL_BEACON);
                    instance->SetData(DATA_BEACONS_CALL, 1);
                    break;
                case EVENT_STREETSWEEPER:
                    me->SummonCreature(NPC_STREETSWEEPER, me->GetNearPosition(10.0f, frand(0.0f, 2.0f * float(M_PI))),
                        TEMPSUMMON_TIMED_DESPAWN, 6 * IN_MILLISECONDS);
                    events.ScheduleEvent(EVENT_STREETSWEEPER, 18s);
                    break;
                case EVENT_GO_TO_FLASK:
                    DCPandaria::SayIfText(me, SAY_FLASK);
                    _flask = FLASK_ON_THE_WAY;
                    me->SetReactState(REACT_PASSIVE);
                    me->AttackStop();
                    me->GetMotionMaster()->Clear();
                    me->GetMotionMaster()->MovePoint(POINT_FLASK, FlaskPlace);
                    // Should something hold him up, he drinks where he stands.
                    events.ScheduleEvent(EVENT_DRINK, 10s);
                    return;
                case EVENT_DRINK:
                    if (Drink())
                        return;
                    break;
                case EVENT_PLACE_CHECK:
                    if (me->GetExactDist2d(me->GetHomePosition()) > PlazaRadius)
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

        if (_flask != FLASK_ON_THE_WAY)
            DoMeleeAttackIfReady();
    }

private:
    enum FlaskState : uint8
    {
        FLASK_LATER,
        FLASK_WANTED,
        FLASK_ON_THE_WAY,
        FLASK_EMPTY
    };

    struct Lock
    {
        bool InTheAir;
        uint32 Time;
    };

    void EndFight()
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_ARCANE_LOCKDOWN);
        _locked.clear();
        _aimed.Stop(me);
    }

    // A jump takes one charge of the Arcane Lockdown off; a bot loses one every two seconds.
    void WatchJumps(uint32 diff)
    {
        for (auto itr = _locked.begin(); itr != _locked.end();)
        {
            Player* player = ObjectAccessor::GetPlayer(*me, itr->first);
            Aura* aura = player ? player->GetAura(SPELL_ARCANE_LOCKDOWN) : nullptr;
            if (!aura)
            {
                itr = _locked.erase(itr);
                continue;
            }

            Lock& lock = itr->second;
            ++itr;

            bool const inTheAir = player->IsFalling();
            bool jumped = inTheAir && !lock.InTheAir;
            lock.InTheAir = inTheAir;

            if (IsBot(player))
            {
                lock.Time += diff;
                jumped = lock.Time >= 2 * IN_MILLISECONDS;
                if (jumped)
                    lock.Time = 0;
            }

            if (jumped)
                aura->ModStackAmount(-1);
        }
    }

    // True when it was his last sip.
    bool Drink()
    {
        events.CancelEvent(EVENT_DRINK);
        _flask = FLASK_EMPTY;

        if (instance->GetPersistentData(PERSISTENT_FLASK_POISONED))
        {
            std::vector<Player*> const players = GetFighters(me->GetMap(), me->GetPosition(), 100.0f);
            Unit* poisoner = players.empty() ? static_cast<Unit*>(me) : players.front();
            Unit::Kill(poisoner, me);
            return true;
        }

        DoCastSelf(SPELL_FLASK_OF_THE_SOLEMN_NIGHT);
        me->SetReactState(REACT_AGGRESSIVE);
        if (Unit* target = SelectTarget(SelectTargetMethod::MaxThreat, 0))
            AttackStart(target);

        return false;
    }

    AimedCast _aimed;
    FlaskState _flask = FLASK_LATER;
    std::unordered_map<ObjectGuid, Lock> _locked;
};

// 104918 - Vigilant Duskwatch: comes from a beacon.
struct npc_cos_vigilant_duskwatch : public ScriptedAI
{
    npc_cos_vigilant_duskwatch(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _hinder = 5 * IN_MILLISECONDS;
    }

    // The guards of a lost fight do not stay behind.
    void EnterEvadeMode(EvadeReason why) override
    {
        ScriptedAI::EnterEvadeMode(why);
        me->DespawnOrUnsummon(3s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _hinder = _hinder > diff ? _hinder - diff : 0;

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (!_hinder)
        {
            DoCastVictim(SPELL_HINDER);
            _hinder = 10 * IN_MILLISECONDS;
            return;
        }

        DoMeleeAttackIfReady();
    }

private:
    uint32 _hinder = 0;
};

// 110403 - Streetsweeper: aims at somebody, warns, and sweeps the line.
struct npc_cos_streetsweeper : public NullCreatureAI
{
    npc_cos_streetsweeper(Creature* creature) : NullCreatureAI(creature) { }

    void IsSummonedBy(WorldObject* summoner) override
    {
        _boss = summoner->GetGUID();
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
        DoCastSelf(SPELL_STREETSWEEPER_LOOK, true);
    }

    void UpdateAI(uint32 diff) override
    {
        _time += diff;
        if (_step == 0 && _time >= 500)
        {
            ++_step;
            std::vector<Player*> const players = GetFighters(me->GetMap(), me->GetPosition(), 40.0f);
            if (!players.empty())
                FaceNow(me, players[urand(0, uint32(players.size()) - 1)]);
            DoCastSelf(SPELL_STREETSWEEPER_WARNING, true);
        }
        else if (_step == 1 && _time >= 2500)
        {
            ++_step;
            DoCastSelf(SPELL_STREETSWEEPER_BEAM, true);
            Sweep();
        }
    }

private:
    void Sweep()
    {
        Creature* boss = ObjectAccessor::GetCreature(*me, _boss);
        if (!boss || !boss->IsAlive())
            return;

        for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), 45.0f, 10.0f))
        {
            float const angle = me->GetRelativeAngle(player);
            float const distance = me->GetExactDist2d(player);
            if (std::cos(angle) * distance > -1.0f && std::fabs(std::sin(angle) * distance) < 4.0f)
                boss->CastSpell(player, SPELL_STREETSWEEPER_DAMAGE, true);
        }
    }

    ObjectGuid _boss;
    uint32 _time = 0;
    uint8 _step = 0;
};

// 104245 - Arcane Beacon: put out by a click or by a bot that comes near while nobody fights.
struct npc_cos_arcane_beacon : public NullCreatureAI
{
    npc_cos_arcane_beacon(Creature* creature) : NullCreatureAI(creature), _instance(creature->GetInstanceScript()) { }

    void Reset() override
    {
        if (IsOut())
            ShowOut();
    }

    void sGossipHello(Player* player) override
    {
        CloseGossipMenuFor(player);
        PutOut();
    }

    void UpdateAI(uint32 diff) override
    {
        if (_out)
            return;

        _time += diff;
        if (_time < 2 * IN_MILLISECONDS)
            return;

        _time = 0;
        for (Player const* player : GetFighters(me->GetMap(), me->GetPosition(), 12.0f))
            if (IsBot(player) && !player->IsInCombat())
            {
                PutOut();
                return;
            }
    }

private:
    uint32 GetBit() const
    {
        uint32 const place = FindPlace(BeaconPlaces, me);
        return place < std::size(BeaconPlaces) ? 1u << place : 0u;
    }

    bool IsOut() const
    {
        return _instance && (_instance->GetPersistentData(PERSISTENT_BEACONS) & GetBit());
    }

    void PutOut()
    {
        if (_out || !_instance)
            return;

        _instance->StorePersistentData(PERSISTENT_BEACONS, _instance->GetPersistentData(PERSISTENT_BEACONS) | GetBit());
        ShowOut();
    }

    void ShowOut()
    {
        _out = true;
        me->AddAura(SPELL_BEACON_DISABLED, me);
        me->RemoveNpcFlag(UNIT_NPC_FLAG_GOSSIP);
    }

    InstanceScript* _instance;
    bool _out = false;
    uint32 _time = 0;
};

// 104251 - Duskwatch Sentry: runs to the next beacon and sounds the alarm.
struct npc_cos_duskwatch_sentry : public ScriptedAI
{
    npc_cos_duskwatch_sentry(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _alarm = ALARM_NONE;
        _time = 0;
        _beacon.Clear();
        me->SetReactState(REACT_AGGRESSIVE);
    }

    void JustEngagedWith(Unit* who) override
    {
        DoCast(who, SPELL_THROW_TORCH, true);

        Creature* beacon = FindBeacon();
        if (!beacon)
            return;

        DCPandaria::SayIfText(me, SAY_SENTRY_ALARM);
        _beacon = beacon->GetGUID();
        _alarm = ALARM_RUNNING;
        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MovePoint(POINT_BEACON, beacon->GetNearPosition(3.0f, beacon->GetRelativeAngle(me)));
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE || id != POINT_BEACON || _alarm != ALARM_RUNNING)
            return;

        _alarm = ALARM_SOUNDING;
        _time = 0;
        if (DoCastSelf(SPELL_SOUND_ALARM) != SPELL_CAST_OK)
            Fight();
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        if (spell->Id != SPELL_SOUND_ALARM || _alarm != ALARM_SOUNDING)
            return;

        Creature* beacon = ObjectAccessor::GetCreature(*me, _beacon);
        Unit* target = SelectTarget(SelectTargetMethod::MaxThreat, 0);
        if (!beacon || beacon->HasAura(SPELL_BEACON_DISABLED) || !target)
            return;

        DCPandaria::SayIfText(beacon, EMOTE_BEACON);
        if (Creature* guard = me->SummonCreature(NPC_VIGILANT_DUSKWATCH, beacon->GetPosition(),
            TEMPSUMMON_TIMED_OR_CORPSE_DESPAWN, 2 * MINUTE * IN_MILLISECONDS))
            guard->AI()->AttackStart(target);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        if (_alarm == ALARM_RUNNING || _alarm == ALARM_SOUNDING)
        {
            _time += diff;
            bool const isDone = _alarm == ALARM_SOUNDING && !me->HasUnitState(UNIT_STATE_CASTING);
            if (isDone || _time > 12 * IN_MILLISECONDS)
                Fight();
            return;
        }

        DoMeleeAttackIfReady();
    }

private:
    enum Alarm : uint8
    {
        ALARM_NONE,
        ALARM_RUNNING,
        ALARM_SOUNDING,
        ALARM_OVER
    };

    Creature* FindBeacon() const
    {
        std::list<Creature*> beacons;
        me->GetCreatureListWithEntryInGrid(beacons, NPC_ARCANE_BEACON, 60.0f);
        Creature* nearest = nullptr;
        for (Creature* beacon : beacons)
            if (!beacon->HasAura(SPELL_BEACON_DISABLED)
                && (!nearest || me->GetExactDistSq(beacon) < me->GetExactDistSq(nearest)))
                nearest = beacon;

        return nearest;
    }

    void Fight()
    {
        _alarm = ALARM_OVER;
        me->SetReactState(REACT_AGGRESSIVE);
        if (Unit* target = SelectTarget(SelectTargetMethod::MaxThreat, 0))
            AttackStart(target);
    }

    Alarm _alarm = ALARM_NONE;
    ObjectGuid _beacon;
    uint32 _time = 0;
};
}

void AddSC_boss_patrol_captain_gerdo_dc()
{
    using namespace CourtOfStars;
    using namespace CourtOfStars::Gerdo;

    RegisterCOSCreatureAI(boss_patrol_captain_gerdo_dc);
    RegisterCOSCreatureAI(npc_cos_vigilant_duskwatch);
    RegisterCOSCreatureAI(npc_cos_streetsweeper);
    RegisterCOSCreatureAI(npc_cos_arcane_beacon);
    RegisterCOSCreatureAI(npc_cos_duskwatch_sentry);
}
