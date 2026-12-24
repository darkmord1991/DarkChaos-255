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
 * Siege of Orgrimmar - Iron Juggernaut
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/SiegeOfOrgrimmar/boss_iron_juggernaut.cpp and siege_of_orgrimmar.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   boss_soo_iron_juggernaut           creature 71466
 *   npc_soo_crawler_mine               creature 72050
 *   npc_soo_voljin                     creature 73942
 *   npc_soo_gate_grunt                 creature 73964
 *   spell_soo_shock_pulse              spell 144485
 *
 * A machine before the Gates of Orgrimmar. For two minutes it goes after its victim (Assault Mode), then it digs itself
 * in for one minute and shakes the ground (Siege Mode). Vol'jin and Baine speak before the fight; once it is won, the
 * night elves come down from the ridge and the gates open.
 *
 * DC deltas vs LoA:
 *   * The boss casts everything himself; his five weapons (vehicle seats) are only there to be seen.
 *   * The energy is the time of the running mode: 118 seconds of assault, 60 seconds of siege (LoA's steps add up to
 *     the same).
 *   * The drills, the tar, the cutter laser and the saw blade were area triggers. Here the creature itself looks who
 *     stands in it.
 *   * Mortar Blast shows its place for 1.6 seconds before the shell comes down.
 *   * Crawler Mines are stamped on by talking to them. If nobody does, a bot does it, tanks first, and loses at most
 *     half of its health.
 *   * The cutter laser sets fire to tar only if it runs after a player. A bot does not know where it leads it.
 *   * Explosive Tar: 15 patches (25 players: 25; LoA always 25).
 *   * Shock Pulse does not throw bots across the field.
 *   * If the raid is made of bots alone, the Juggernaut attacks by itself after 30 seconds.
 *   * The grunts behind the gates fall after the scene. In LoA they fight the sentinels for ever.
 *   * No achievement.
 */

#include "Containers.h"
#include "CreatureScript.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "Vehicle.h"
#include "siege_of_orgrimmar_dc.h"
#include "../pandaria_script_helpers.h"

using namespace SiegeOfOrgrimmar;
using namespace DCPandariaSoO;

namespace
{
enum JuggernautSpells : uint32
{
    SPELL_LASER_BURN                = 144459,
    SPELL_MORTAR_BLAST              = 144316,
    SPELL_MORTAR_BLAST_MARK         = 146027,       // look
    SPELL_FLAME_VENTS               = 144464,
    SPELL_IGNITE_ARMOR              = 144467,
    SPELL_CRAWLER_MINE_BLAST        = 144766,
    SPELL_DETONATION_SEQUENCE       = 144718,       // look
    SPELL_ENGULFED_EXPLOSION        = 144791,
    SPELL_BORER_DRILL               = 144218,
    SPELL_DEMOLISHER_CANNON         = 144153,
    SPELL_LASER_STRIKE              = 144456,       // in the data as an aura of the tail gun; its beam

    SPELL_SEISMIC_ACTIVITY          = 144483,
    SPELL_SEISMIC_ACTIVITY_HIT      = 144484,
    SPELL_SHOCK_PULSE               = 144485,
    SPELL_EXPLOSIVE_TAR_MISSILE     = 144496,
    SPELL_EXPLOSIVE_TAR             = 144498,
    SPELL_EXPLOSIVE_TAR_PATCH       = 146191,       // look
    SPELL_TAR_EXPLOSION             = 144919,
    SPELL_CUTTER_LASER              = 144918,
    SPELL_CUTTER_LASER_BEAM         = 144576,       // look
    SPELL_CUTTER_LASER_TARGET       = 146325,

    SPELL_RICOCHET                  = 144327,
    SPELL_MORTAR_BARRAGE            = 144553,

    SPELL_BERSERK                   = 26662         // stock
};

enum JuggernautTexts
{
    SAY_SIEGE_MODE                  = 0,
    SAY_ASSAULT_MODE                = 1,

    SAY_VOLJIN_NO_OTHER_WAY         = 0,
    SAY_VOLJIN_HEROES               = 1,
    SAY_VOLJIN_BEAST_SLAIN          = 2,
    SAY_VOLJIN_TYRANDE              = 3,
    SAY_BAINE_CASUALTIES            = 0,
    SAY_BAINE_REINFORCEMENTS        = 1,
    SAY_BAINE_HOPE                  = 2,
    SAY_BAINE_BLESSINGS             = 3,
    SAY_NAZGRIM_FOOLISH             = 0,
    SAY_NAZGRIM_GATE_STANDS         = 1,
    SAY_NAZGRIM_TO_THE_GATES        = 2,
    SAY_TYRANDE_ARRIVAL             = 0,
    SAY_TYRANDE_GATES               = 1,
    SAY_TYRANDE_END                 = 2,
    SAY_WARRIOR_CHARGE              = 0
};

enum JuggernautEvents
{
    EVENT_SCATTER_LASER             = 1,
    EVENT_MORTAR_BLAST,
    EVENT_FLAME_VENTS,
    EVENT_CRAWLER_MINES,
    EVENT_BORER_DRILL,
    EVENT_RICOCHET,

    EVENT_SHOCK_PULSE,
    EVENT_EXPLOSIVE_TAR,
    EVENT_CUTTER_LASER,
    EVENT_MORTAR_BARRAGE,

    EVENT_DEMOLISHER_CANNONS,
    EVENT_BERSERK
};

enum JuggernautActions
{
    ACTION_VOLJIN_FIGHT             = 50,
    ACTION_VOLJIN_VICTORY
};

enum JuggernautSeats : int8
{
    SEAT_TOP_CANNON                 = 0,
    SEAT_SAWBLADE                   = 1,
    SEAT_CANNON_2                   = 2,
    SEAT_CANNON_1                   = 3,
    SEAT_TAIL_GUN                   = 4
};

struct Weapon
{
    uint32 Entry;
    int8 Seat;
};

Weapon const Weapons[] =
{
    { NPC_IJ_TOP_CANNON, SEAT_TOP_CANNON },
    { NPC_IJ_SAWBLADE,   SEAT_SAWBLADE   },
    { NPC_IJ_CANNON_2,   SEAT_CANNON_2   },
    { NPC_IJ_CANNON_1,   SEAT_CANNON_1   },
    { NPC_IJ_TAIL_GUN,   SEAT_TAIL_GUN   }
};

Position const JuggernautCenter         = { 1297.25f, -4392.61f, 26.16f, 3.42f };
float const JuggernautRadius            = 110.0f;

uint32 const AssaultTime                = 118 * IN_MILLISECONDS;
uint32 const SiegeTime                  = 60 * IN_MILLISECONDS;

// Vol'jin and Baine: in the fight and after it.
Position const HeroPlaces[2]            = { { 1253.06f, -4398.66f, 26.15f, 0.08f },
    { 1253.27f, -4406.47f, 26.11f, 0.03f } };
Position const HeroPlacesVictory[2]     = { { 1291.52f, -4390.15f, 26.03f, 0.25f },
    { 1293.76f, -4397.80f, 26.03f, 0.25f } };
Position const WarriorsEnd              = { 1276.46f, -4397.25f, 26.03f, 0.20f };
float const GroundBeforeGates           = 26.03f;
}

struct boss_soo_iron_juggernaut : public SoOBossAI
{
    boss_soo_iron_juggernaut(Creature* creature) :
        SoOBossAI(creature, DATA_IRON_JUGGERNAUT, JuggernautCenter, JuggernautRadius)
    {
        scheduler.ClearValidator();
        MakeSteadfast(me);
    }

    void Reset() override
    {
        BossAI::Reset();
        _isSiege = false;
        _modeTime = 0;
        _mines = 0;
        _waitTime = 0;
        me->SetControlled(false, UNIT_STATE_ROOT);
        me->SetReactState(REACT_DEFENSIVE);
        me->SetAnimTier(AnimTier::Ground);
        SetEnergy(me, 0);

        scheduler.Schedule(2s, [this](TaskContext /*context*/)
        {
            for (Weapon const& weapon : Weapons)
                if (Creature* creature = me->SummonCreature(weapon.Entry, me->GetPosition()))
                {
                    MakeProp(creature);
                    // The data gives the tail gun the shot itself as an aura.
                    RemoveAuraFor(creature, SPELL_LASER_STRIKE);
                    creature->EnterVehicle(me, weapon.Seat);
                }
        });
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        CleanPlayers();
        BossAI::EnterEvadeMode(why);
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        me->SetReactState(REACT_AGGRESSIVE);
        SendAction(FindCreature(instance, DATA_VOLJIN), ACTION_VOLJIN_FIGHT);

        ScheduleAssault();
        _always.Reset();
        _always.ScheduleEvent(EVENT_DEMOLISHER_CANNONS, 10s);
        uint32 const limit = (IsHeroic() ? 450 : 600) * IN_MILLISECONDS;
        _always.ScheduleEvent(EVENT_BERSERK, Milliseconds(GetTimeLimit(me->GetMap(), limit)));
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
        if (summon->GetEntry() == NPC_EXPLOSIVE_TAR)
            SpreadTar(summon);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        CleanPlayers();
        SendAction(FindCreature(instance, DATA_VOLJIN), ACTION_VOLJIN_VICTORY);
    }

    // Everything but the blows on his victim can be avoided by a player, not by a bot.
    void DamageDealt(Unit* victim, uint32& damage, DamageEffectType type, SpellSchoolMask /*schoolMask*/) override
    {
        if (type != SPELL_DIRECT_DAMAGE)
            return;

        // The quake of the siege is by far his smallest blow, but it hits everybody every second for a minute.
        if (_isSiege && int32(damage) <= ValueOf(me, SPELL_SEISMIC_ACTIVITY_HIT) * 3 / 2)
            damage = uint32(SpareBot(victim, int32(damage), 2));
        else
            damage = uint32(SpareBot(victim, int32(damage), victim == me->GetVictim() ? 60 : 30));
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
        if (!UpdateVictim())
        {
            WaitForBots(diff);
            return;
        }

        if (IsAbandoned(diff))
        {
            EnterEvadeMode(EVADE_REASON_NO_HOSTILES);
            return;
        }

        UpdateMode(diff);

        _always.Update(diff);
        while (uint32 const eventId = _always.ExecuteEvent())
            ExecuteEvent(eventId);

        events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 const eventId = events.ExecuteEvent())
        {
            ExecuteEvent(eventId);
            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        if (!_isSiege)
            DoMeleeAttackIfReady();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_SCATTER_LASER:
                scheduler.Schedule(1ms, [this](TaskContext context)
                {
                    FireScatterLaser();
                    if (Is25ManRaid() && context.GetRepeatCounter() < 2)
                        context.Repeat(500ms);
                });
                events.ScheduleEvent(EVENT_SCATTER_LASER, 10s);
                break;
            case EVENT_MORTAR_BLAST:
                for (Player* player : PickRanged(1))
                    FireMortar(player->GetPosition());
                events.ScheduleEvent(EVENT_MORTAR_BLAST, 15s);
                break;
            case EVENT_FLAME_VENTS:
                DoCastVictim(SPELL_FLAME_VENTS);
                RelieveTank(me, SPELL_IGNITE_ARMOR, 3, 60.0f);
                events.ScheduleEvent(EVENT_FLAME_VENTS, 8s, 12s);
                break;
            case EVENT_CRAWLER_MINES:
                if (!_isSiege && ++_mines > 3)
                    break;

                for (Player* player : PickRanged(3))
                    if (Creature* mine = me->SummonCreature(NPC_CRAWLER_MINE, me->GetPosition()))
                        if (mine->IsAIEnabled)
                            mine->AI()->SetGUID(player->GetGUID());
                events.ScheduleEvent(EVENT_CRAWLER_MINES, _isSiege ? 21s : 30s);
                break;
            case EVENT_BORER_DRILL:
                for (Player* player : PickRanged(Is25ManRaid() ? 5 : 3))
                    SendDrill(player);
                events.ScheduleEvent(EVENT_BORER_DRILL, 17s);
                break;
            case EVENT_RICOCHET:
                ThrowSawblade();
                events.ScheduleEvent(EVENT_RICOCHET, 15s);
                break;
            case EVENT_SHOCK_PULSE:
                DoCastSelf(SPELL_SHOCK_PULSE);
                events.ScheduleEvent(EVENT_SHOCK_PULSE, 16s);
                break;
            case EVENT_EXPLOSIVE_TAR:
                scheduler.Schedule(1s, [this](TaskContext context)
                {
                    if (!_isSiege)
                        return;

                    for (uint8 i = 0; i < (Is25ManRaid() ? 5 : 3); ++i)
                    {
                        Position const place = GetPlaceAround(95.0f);
                        me->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(),
                            SPELL_EXPLOSIVE_TAR_MISSILE, true);
                    }

                    if (context.GetRepeatCounter() < 4)
                        context.Repeat(1s);
                });
                events.ScheduleEvent(EVENT_EXPLOSIVE_TAR, 39s);
                break;
            case EVENT_CUTTER_LASER:
                for (Player* player : PickRanged(1))
                    StartCutterLaser(player);
                // LoA: 46 seconds, which is past the end of this mode.
                events.ScheduleEvent(EVENT_CUTTER_LASER, 46s);
                break;
            case EVENT_MORTAR_BARRAGE:
                scheduler.Schedule(1s, [this](TaskContext context)
                {
                    if (!_isSiege)
                        return;

                    // Three cannons fire at the same time.
                    for (uint8 i = 0; i < 3; ++i)
                    {
                        Position const place = GetPlaceAround(65.0f);
                        me->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(),
                            SPELL_MORTAR_BARRAGE, true);
                    }

                    if (context.GetRepeatCounter() < 9)
                        context.Repeat(1s);
                });
                events.ScheduleEvent(EVENT_MORTAR_BARRAGE, 30s);
                break;
            case EVENT_DEMOLISHER_CANNONS:
                for (Player* player : PickRanged(Is25ManRaid() ? 5 : 3))
                    me->CastSpell(player, SPELL_DEMOLISHER_CANNON, true);
                _always.ScheduleEvent(EVENT_DEMOLISHER_CANNONS, 11s);
                break;
            case EVENT_BERSERK:
                me->CastSpell(me, SPELL_BERSERK, true);
                break;
            default:
                break;
        }
    }

private:
    void CleanPlayers()
    {
        for (uint32 spellId : { SPELL_LASER_BURN, SPELL_IGNITE_ARMOR, SPELL_CUTTER_LASER, SPELL_CUTTER_LASER_TARGET,
            SPELL_BORER_DRILL, SPELL_EXPLOSIVE_TAR })
            RemoveAuraFromPlayers(me, spellId);
    }

    // It waits to be attacked. Nobody in a raid of bots takes the first step.
    void WaitForBots(uint32 diff)
    {
        _waitTime += diff;
        if (_waitTime < 30 * IN_MILLISECONDS)
            return;

        _waitTime = 0;
        if (!me->IsAlive() || me->IsInEvadeMode() || !IsRaidOfBots(me->GetMap())
            || !instance->CheckRequiredBosses(DATA_IRON_JUGGERNAUT))
            return;

        if (Player* player = PickFighter(me->GetMap(), me->GetPosition(), 70.0f))
            AttackStart(player);
    }

    void ScheduleAssault()
    {
        events.Reset();
        events.ScheduleEvent(EVENT_SCATTER_LASER, 10s);
        events.ScheduleEvent(EVENT_MORTAR_BLAST, 15s);
        events.ScheduleEvent(EVENT_FLAME_VENTS, 6500ms);
        events.ScheduleEvent(EVENT_CRAWLER_MINES, 30s);
        events.ScheduleEvent(EVENT_BORER_DRILL, 17s);
        if (IsHeroic())
            events.ScheduleEvent(EVENT_RICOCHET, 15s);
    }

    void UpdateMode(uint32 diff)
    {
        uint32 const length = _isSiege ? SiegeTime : AssaultTime;
        _modeTime += diff;
        if (_modeTime < length)
        {
            _energyTime += diff;
            if (_energyTime >= IN_MILLISECONDS)
            {
                _energyTime = 0;
                int32 const share = int32(uint64(_modeTime) * 100 / length);
                SetEnergy(me, _isSiege ? 100 - share : share);
            }
            return;
        }

        _modeTime = 0;
        _mines = 0;
        _isSiege = !_isSiege;
        me->InterruptNonMeleeSpells(false);
        SetEnergy(me, _isSiege ? 100 : 0);
        DCPandaria::SayIfText(me, _isSiege ? SAY_SIEGE_MODE : SAY_ASSAULT_MODE);

        if (!_isSiege)
        {
            RemoveAuraFor(me, SPELL_SEISMIC_ACTIVITY);
            me->SetControlled(false, UNIT_STATE_ROOT);
            me->SetReactState(REACT_AGGRESSIVE);
            me->SetAnimTier(AnimTier::Ground);
            ScheduleAssault();
            return;
        }

        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        me->SetControlled(true, UNIT_STATE_ROOT);
        me->SetAnimTier(AnimTier::Fly);             // the legs go into the ground
        DoCastSelf(SPELL_SEISMIC_ACTIVITY);

        events.Reset();
        events.ScheduleEvent(EVENT_EXPLOSIVE_TAR, 8s);
        events.ScheduleEvent(EVENT_CUTTER_LASER, 16s);
        events.ScheduleEvent(EVENT_SHOCK_PULSE, 18s);
        events.ScheduleEvent(EVENT_CRAWLER_MINES, 28s);
        if (IsHeroic())
            events.ScheduleEvent(EVENT_MORTAR_BARRAGE, 20s);
    }

    // Those who stand off first, then the others, tanks last.
    std::vector<Player*> PickRanged(std::size_t count)
    {
        std::vector<Player*> players = PickVictims(me, JuggernautRadius, 40);
        std::stable_partition(players.begin(), players.end(), [this](Player* player)
        {
            return !IsTank(player) && me->GetDistance2d(player) > 8.0f;
        });
        if (players.size() > count)
            players.resize(count);

        return players;
    }

    // Somewhere around him, no further away than the last player.
    Position GetPlaceAround(float most) const
    {
        float farthest = 0.0f;
        for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), 100.0f))
            farthest = std::max(farthest, me->GetExactDist2d(player));

        Position place = PointFrom(me->GetPosition(), frand(12.0f, std::clamp(farthest + 5.0f, 25.0f, most)),
            frand(0.0f, 2.0f * float(M_PI)));
        me->UpdateGroundPositionZ(place.GetPositionX(), place.GetPositionY(), place.m_positionZ);
        return place;
    }

    Creature* GetWeapon(int8 seat) const
    {
        Unit* weapon = me->GetVehicleKit() ? me->GetVehicleKit()->GetPassenger(seat) : nullptr;
        return weapon ? weapon->ToCreature() : nullptr;
    }

    void FireScatterLaser()
    {
        std::vector<Player*> players = PickVictims(me, JuggernautRadius, 1, SPELL_LASER_BURN);
        if (players.empty())
            players = PickVictims(me, JuggernautRadius, 1);

        for (Player* player : players)
        {
            StrikeWith(me, player, SPELL_LASER_BURN);
            if (player->IsAlive())
                me->AddAura(SpellFor(me, SPELL_LASER_BURN), player);
            if (Creature* gun = GetWeapon(SEAT_TAIL_GUN))
                ShowBeam(gun, player->GetGUID(), 700ms, SPELL_LASER_STRIKE);
        }
    }

    void ShowBeam(Creature* gun, ObjectGuid const& target, Milliseconds time, uint32 spellId)
    {
        SetBeam(gun, target, spellId);
        scheduler.Schedule(time, [this, target](TaskContext /*context*/)
        {
            if (Creature* weapon = GetWeapon(SEAT_TAIL_GUN))
                if (weapon->GetGuidValue(UNIT_FIELD_CHANNEL_OBJECT) == target)
                    SetBeam(weapon, ObjectGuid::Empty, 0);
        });
    }

    void FireMortar(Position const& place)
    {
        MarkTarget(me, place, 2500ms, SPELL_MORTAR_BLAST_MARK);
        scheduler.Schedule(1600ms, [this, place](TaskContext /*context*/)
        {
            if (me->IsEngaged())
                me->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), SPELL_MORTAR_BLAST,
                    true);
        });
    }

    // The drill crawls after its target under the ground. The way it has come burns on for 4 seconds; its aura (144221,
    // in the data) shows that by an area of 144220 twice a second.
    void SendDrill(Player* target)
    {
        Creature* drill = me->SummonCreature(NPC_BORER_DRILL, me->GetPosition(), TEMPSUMMON_TIMED_DESPAWN,
            13 * IN_MILLISECONDS);
        if (!drill)
            return;

        MakeProp(drill);
        drill->SetSpeed(MOVE_RUN, 0.64f);
        drill->GetMotionMaster()->MoveFollow(target, 0.0f, 0.0f);

        Pulse(drill, 500ms, [guid = target->GetGUID(), trail = std::vector<Position>(), ticks = 0u]
            (Unit* source) mutable
        {
            trail.push_back(source->GetPosition());
            if (trail.size() > 8)
                trail.erase(trail.begin());

            Player* followed = ObjectAccessor::GetPlayer(*source, guid);
            if (!followed || !followed->IsAlive())
                if (Player* next = PickFighter(source->GetMap(), source->GetPosition(), 80.0f))
                {
                    guid = next->GetGUID();
                    source->GetMotionMaster()->MoveFollow(next, 0.0f, 0.0f);
                }

            if (++ticks % 2)
                return true;

            for (Player* player : GetFighters(source->GetMap(), source->GetPosition(), 40.0f))
                if (std::any_of(trail.begin(), trail.end(), [player](Position const& place)
                    { return player->GetExactDist2d(&place) < 2.5f; }))
                    HoldDamage(source, player, SPELL_BORER_DRILL, 1500ms, 4);
            return true;
        });
    }

    // Heroic: the saw blade leaves its holder, cuts through the raid and comes back.
    void ThrowSawblade()
    {
        std::vector<Player*> players = PickVictims(me, 80.0f, 40);
        if (players.empty())
            return;

        Player* farthest = *std::max_element(players.begin(), players.end(), [this](Player* left, Player* right)
        {
            return me->GetExactDist2dSq(left) < me->GetExactDist2dSq(right);
        });
        Position const first = farthest->GetPosition();
        Position second = first;
        for (Player* player : players)
            if (player != farthest && player->GetExactDist2d(&first) < 30.0f)
            {
                second = player->GetPosition();
                break;
            }

        Creature* blade = me->SummonCreature(NPC_IJ_SAWBLADE, me->GetPosition(), TEMPSUMMON_TIMED_DESPAWN,
            20 * IN_MILLISECONDS);
        if (!blade)
            return;

        MakeProp(blade);
        if (Creature* hung = GetWeapon(SEAT_SAWBLADE))
            SetShown(hung, false);

        float const speed = 20.0f;
        auto const timeTo = [speed](Position const& from, Position const& to)
        {
            return Milliseconds(uint32(from.GetExactDist2d(&to) / speed * 1000.0f) + 100);
        };
        Milliseconds const atFirst = timeTo(me->GetPosition(), first);
        Milliseconds const atSecond = atFirst + timeTo(first, second);
        Milliseconds const atHome = atSecond + timeTo(second, me->GetPosition());

        blade->GetMotionMaster()->MovePoint(1, first, FORCED_MOVEMENT_NONE, speed, false);
        scheduler.Schedule(atFirst, [this, guid = blade->GetGUID(), second, speed](TaskContext /*context*/)
        {
            if (Creature* flying = me->GetMap()->GetCreature(guid))
                flying->GetMotionMaster()->MovePoint(2, second, FORCED_MOVEMENT_NONE, speed, false);
        });
        scheduler.Schedule(atSecond, [this, guid = blade->GetGUID(), speed](TaskContext /*context*/)
        {
            if (Creature* flying = me->GetMap()->GetCreature(guid))
                flying->GetMotionMaster()->MovePoint(3, me->GetPosition(), FORCED_MOVEMENT_NONE, speed, false);
        });
        scheduler.Schedule(atHome, [this, guid = blade->GetGUID()](TaskContext /*context*/)
        {
            if (Creature* flying = me->GetMap()->GetCreature(guid))
                flying->DespawnOrUnsummon();
            if (Creature* hung = GetWeapon(SEAT_SAWBLADE))
                SetShown(hung, true);
        });

        Pulse(blade, 200ms, [this, juggernaut = me->GetGUID(), hits = std::vector<ObjectGuid>(), ticks = 0u]
            (Unit* source) mutable
        {
            Creature* owner = source->GetMap()->GetCreature(juggernaut);
            if (!owner || !owner->IsAlive())
                return false;

            // The same player can be hit again on the way back.
            if (++ticks % 10 == 0)
                hits.clear();
            for (Player* player : GetFighters(source->GetMap(), source->GetPosition(), 3.0f))
                if (std::find(hits.begin(), hits.end(), player->GetGUID()) == hits.end())
                {
                    hits.push_back(player->GetGUID());
                    StrikeWith(owner, player, SPELL_RICOCHET);
                    if (!IsBot(player))
                        player->KnockbackFrom(source->GetPositionX(), source->GetPositionY(), 5.0f, 5.0f);
                }
            return true;
        });
    }

    void SpreadTar(Creature* tar)
    {
        if (!me->IsEngaged())
        {
            tar->DespawnOrUnsummon(1ms);
            return;
        }

        MakeProp(tar);
        // MoP's puddle is half as wide again as what burns.
        tar->SetObjectScale(0.68f);
        ShowLook(tar, SPELL_EXPLOSIVE_TAR_PATCH);
        Pulse(tar, 1s, [](Unit* source)
        {
            for (Player* player : GetFighters(source->GetMap(), source->GetPosition(), 4.0f))
                HoldDamage(source, player, SPELL_EXPLOSIVE_TAR, 1500ms, 2);
            return true;
        });
    }

    // The beam runs after its target for ten seconds, and burns from the second second on.
    void StartCutterLaser(Player* target)
    {
        Creature* laser = me->SummonCreature(NPC_CUTTER_LASER, target->GetPosition(), TEMPSUMMON_TIMED_DESPAWN,
            10 * IN_MILLISECONDS);
        if (!laser)
            return;

        MakeProp(laser);
        laser->SetSpeed(MOVE_RUN, 0.64f);
        ShowLook(laser, SPELL_CUTTER_LASER_BEAM);
        HoldAura(me, target, SPELL_CUTTER_LASER_TARGET, 10s);
        if (Creature* gun = GetWeapon(SEAT_TAIL_GUN))
            ShowBeam(gun, laser->GetGUID(), 10s, SPELL_CUTTER_LASER_BEAM);

        Pulse(laser, 500ms, [guid = target->GetGUID(), juggernaut = me->GetGUID(), ticks = 0u](Unit* source) mutable
        {
            if (++ticks < 4)
                return true;

            Player* followed = ObjectAccessor::GetPlayer(*source, guid);
            if (followed && followed->IsAlive() && ticks == 4)
                source->GetMotionMaster()->MoveFollow(followed, 0.0f, 0.0f);
            else if (!followed || !followed->IsAlive())
                if (Player* next = PickFighter(source->GetMap(), source->GetPosition(), 80.0f))
                {
                    guid = next->GetGUID();
                    source->GetMotionMaster()->MoveFollow(next, 0.0f, 0.0f);
                }

            if (ticks % 2 == 0)
                for (Player* player : GetFighters(source->GetMap(), source->GetPosition(), 2.5f))
                    HoldDamage(source, player, SPELL_CUTTER_LASER, 1100ms, 8);

            Creature* owner = source->GetMap()->GetCreature(juggernaut);
            if (!owner || !followed || IsBot(followed))
                return true;

            if (Creature* tar = source->FindNearestCreature(NPC_EXPLOSIVE_TAR, 4.0f))
            {
                tar->DespawnOrUnsummon(1ms);
                owner->CastSpell(owner, SPELL_TAR_EXPLOSION, true);
            }
            return true;
        });
    }

    EventMap _always;                               // what goes on in both modes
    bool _isSiege = false;
    uint32 _modeTime = 0;
    uint32 _energyTime = 0;
    uint32 _waitTime = 0;
    uint8 _mines = 0;
};

// Crawler Mine: runs to a player, digs itself in and explodes 15 seconds later under the whole raid, unless somebody
// stamps on it.
struct npc_soo_crawler_mine : public ScriptedAI
{
    npc_soo_crawler_mine(Creature* creature) : ScriptedAI(creature)
    {
        MakeProp(me);
        me->RemoveNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
    }

    void SetGUID(ObjectGuid const& guid, int32 /*id*/) override
    {
        scheduler.Schedule(1s, [this, guid](TaskContext /*context*/)
        {
            Position goal = me->GetPosition();
            if (Player* player = ObjectAccessor::GetPlayer(*me, guid))
                goal = player->GetPosition();

            me->SetSpeed(MOVE_RUN, 2.75f);
            me->GetMotionMaster()->MovePoint(1, goal);
            float const speed = me->GetSpeed(MOVE_RUN);
            scheduler.Schedule(Milliseconds(uint32(me->GetExactDist2d(&goal) / speed * 1000.0f) + 500),
                [this](TaskContext /*context*/)
            {
                Arm();
            });
        });
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void sGossipHello(Player* player) override
    {
        CloseGossipMenuFor(player);
        Stamp(player);
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
        if (!_isArmed)
            return;

        _armedTime += diff;
        if (_armedTime >= 15 * IN_MILLISECONDS)
        {
            Explode();
            return;
        }

        uint32 const patience = HasHuman(me->GetMap(), me->GetPosition(), JuggernautRadius) ? 10 : 6;
        if (_armedTime >= patience * IN_MILLISECONDS)
            if (Player* bot = FindBot())
                Stamp(bot);
    }

private:
    void Arm()
    {
        me->StopMoving();
        me->SetFaction(FACTION_FRIENDLY);
        me->ReplaceAllUnitFlags(UNIT_FLAG_NON_ATTACKABLE);
        me->SetNpcFlag(UNIT_NPC_FLAG_GOSSIP);
        ShowLook(me, SPELL_DETONATION_SEQUENCE);
        _isArmed = true;
    }

    // Tanks first: the blow is a physical one. Nobody who is close to death, and not the one the Juggernaut strikes at.
    Player* FindBot() const
    {
        Creature const* juggernaut = FindCreature(me->GetInstanceScript(), DATA_IRON_JUGGERNAUT);
        Unit const* victim = juggernaut ? juggernaut->GetVictim() : nullptr;
        Player* best = nullptr;
        for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), 80.0f))
        {
            if (!IsBot(player) || player == victim || player->GetHealthPct() < 60.0f)
                continue;

            if (!best || (IsTank(player) && !IsTank(best))
                || (IsTank(player) == IsTank(best) && player->GetHealth() > best->GetHealth()))
                best = player;
        }

        return best;
    }

    void Stamp(Player* player)
    {
        if (!_isArmed)
            return;

        _isArmed = false;
        me->RemoveNpcFlag(UNIT_NPC_FLAG_GOSSIP);
        Creature* juggernaut = FindCreature(me->GetInstanceScript(), DATA_IRON_JUGGERNAUT);
        if (juggernaut && juggernaut->IsAlive())
            StrikeSparing(juggernaut, player, SPELL_ENGULFED_EXPLOSION, 50);
        me->DespawnOrUnsummon(500ms);
    }

    void Explode()
    {
        _isArmed = false;
        me->RemoveNpcFlag(UNIT_NPC_FLAG_GOSSIP);
        Creature* juggernaut = FindCreature(me->GetInstanceScript(), DATA_IRON_JUGGERNAUT);
        if (juggernaut && juggernaut->IsAlive())
            for (Player* player : GetFighters(me->GetMap(), JuggernautCenter, JuggernautRadius))
                StrikeWith(juggernaut, player, SPELL_CRAWLER_MINE_BLAST);
        me->DespawnOrUnsummon(500ms);
    }

    bool _isArmed = false;
    uint32 _armedTime = 0;
};

// Vol'jin before the gates. He leads all scenes there: the lines of Baine, Nazgrim (on the wall) and Tyrande as well.
struct npc_soo_voljin : public ScriptedAI
{
    npc_soo_voljin(Creature* creature) : ScriptedAI(creature), instance(creature->GetInstanceScript()) { }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_START_INTRO:
                if (!_hasSpoken && instance->GetBossState(DATA_IRON_JUGGERNAUT) == NOT_STARTED)
                    StartIntro();
                break;
            case ACTION_VOLJIN_FIGHT:
                if (_hasFought)
                    break;

                _hasFought = true;
                _hasSpoken = true;
                scheduler.CancelAll();
                Say(0ms, DATA_VOLJIN, SAY_VOLJIN_HEROES);
                Say(4500ms, DATA_BAINE, SAY_BAINE_BLESSINGS);
                MoveHeroes(HeroPlaces);
                break;
            case ACTION_VOLJIN_VICTORY:
                StartVictory();
                break;
            default:
                break;
        }
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
        if (_isChecked)
            return;

        // The server was away after the fight: the scene is made up for, or it is over and nobody stands on the wall.
        _isChecked = true;
        if (instance->GetBossState(DATA_IRON_JUGGERNAUT) != DONE)
            return;

        if (instance->GetData(DATA_IRON_JUGGERNAUT_PAST_EVENT) != DONE)
            scheduler.Schedule(10s, [this](TaskContext /*context*/)
            {
                StartVictory();
            });
        else if (Creature* nazgrim = FindCreature(instance, DATA_NAZGRIM_GATE))
            nazgrim->DespawnOrUnsummon(1ms);
    }

private:
    void Say(Milliseconds time, uint32 speaker, uint8 group)
    {
        scheduler.Schedule(std::max<Milliseconds>(time, 1ms), [this, speaker, group](TaskContext /*context*/)
        {
            DCPandaria::SayIfText(FindCreature(instance, speaker), group);
        });
    }

    void MoveHeroes(Position const (&places)[2])
    {
        me->GetMotionMaster()->MovePoint(0, places[0]);
        if (Creature* baine = FindCreature(instance, DATA_BAINE))
            baine->GetMotionMaster()->MovePoint(0, places[1]);
    }

    void ForAll(uint32 entry, float range, std::function<void(Creature*)> const& function)
    {
        std::list<Creature*> creatures;
        me->GetCreatureListWithEntryInGrid(creatures, entry, range);
        for (Creature* creature : creatures)
            if (creature->IsAlive())
                function(creature);
    }

    // The last Darkspear warriors run into the machine.
    void StartIntro()
    {
        _hasSpoken = true;
        bool isFirst = true;
        ForAll(NPC_DARKSPEAR_WARRIOR, 40.0f, [&isFirst](Creature* warrior)
        {
            if (isFirst)
                DCPandaria::SayIfText(warrior, SAY_WARRIOR_CHARGE);
            isFirst = false;
        });

        scheduler.Schedule(5s, [this](TaskContext /*context*/)
        {
            ForAll(NPC_DARKSPEAR_WARRIOR, 40.0f, [](Creature* warrior)
            {
                Position goal = WarriorsEnd;
                goal.m_positionX += frand(-4.5f, 4.5f);
                goal.m_positionY += frand(-4.5f, 4.5f);
                warrior->GetMotionMaster()->MovePoint(0, goal);
            });
        });
        scheduler.Schedule(9s, [this](TaskContext /*context*/)
        {
            ForAll(NPC_DARKSPEAR_WARRIOR, 70.0f, [](Creature* warrior)
            {
                if (warrior->GetExactDist2d(&WarriorsEnd) < 45.0f)
                    warrior->KillSelf();
            });
        });
        Say(9s, DATA_BAINE, SAY_BAINE_CASUALTIES);
        Say(14500ms, DATA_NAZGRIM_GATE, SAY_NAZGRIM_FOOLISH);
        Say(23500ms, DATA_VOLJIN, SAY_VOLJIN_NO_OTHER_WAY);
        Say(34s, DATA_BAINE, SAY_BAINE_REINFORCEMENTS);
        Say(41s, DATA_BAINE, SAY_BAINE_HOPE);
    }

    void StartVictory()
    {
        if (_hasWon)
            return;

        _hasWon = true;
        _hasSpoken = true;
        scheduler.CancelAll();
        MoveHeroes(HeroPlacesVictory);
        Say(0ms, DATA_VOLJIN, SAY_VOLJIN_BEAST_SLAIN);
        Say(2500ms, DATA_NAZGRIM_GATE, SAY_NAZGRIM_GATE_STANDS);

        // The night elves come down from the ridge.
        scheduler.Schedule(10500ms, [this](TaskContext /*context*/)
        {
            if (Creature* tyrande = FindCreature(instance, DATA_TYRANDE))
            {
                DCPandaria::SayIfText(tyrande, SAY_TYRANDE_ARRIVAL);
                JumpDown(tyrande);
            }
            ForAll(NPC_NIGHT_ELF_SENTINEL, 200.0f, [this](Creature* sentinel) { JumpDown(sentinel); });
        });
        Say(16500ms, DATA_NAZGRIM_GATE, SAY_NAZGRIM_TO_THE_GATES);
        scheduler.Schedule(20s, [this](TaskContext /*context*/)
        {
            DCPandaria::SayIfText(FindCreature(instance, DATA_TYRANDE), SAY_TYRANDE_GATES);
            instance->SetData(DATA_IRON_JUGGERNAUT_PAST_EVENT, DONE);
            if (Creature* nazgrim = FindCreature(instance, DATA_NAZGRIM_GATE))
                nazgrim->DespawnOrUnsummon(2s);
        });
        scheduler.Schedule(22s, [this](TaskContext /*context*/)
        {
            ForAll(NPC_KORKRON_GRUNT, 250.0f, [](Creature* grunt)
            {
                Position goal = PointFrom(grunt->GetPosition(), 50.0f, grunt->GetOrientation());
                goal.m_positionZ = GroundBeforeGates;
                grunt->GetMotionMaster()->MovePoint(1, goal);
            });
        });
        Say(25400ms, DATA_VOLJIN, SAY_VOLJIN_TYRANDE);
        Say(29400ms, DATA_TYRANDE, SAY_TYRANDE_END);
        // One grunt after the other falls.
        scheduler.Schedule(40s, [this](TaskContext context)
        {
            Creature* grunt = me->FindNearestCreature(NPC_KORKRON_GRUNT, 250.0f);
            if (!grunt)
                return;

            grunt->KillSelf();
            context.Repeat(1s, 2s);
        });
    }

    static void JumpDown(Creature* creature)
    {
        Position goal = PointFrom(creature->GetPosition(), 41.0f, creature->GetOrientation());
        goal.m_positionZ = GroundBeforeGates;
        creature->GetMotionMaster()->MoveJump(goal, 20.0f, 15.0f);
        creature->SetHomePosition(goal);
        creature->SetImmuneToNPC(false);
    }

    InstanceScript* instance;
    bool _hasSpoken = false;
    bool _hasFought = false;
    bool _hasWon = false;
    bool _isChecked = false;
};

// Kor'kron Grunt behind the gates: he is there for the night elves only.
struct npc_soo_gate_grunt : public ScriptedAI
{
    npc_soo_gate_grunt(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void JustRespawned() override
    {
        me->SetReactState(REACT_PASSIVE);
        _isChecked = false;
        _isLooking = false;
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE || id != 1)
            return;

        me->SetHomePosition(me->GetPosition());
        _isLooking = true;
    }

    bool CanAIAttack(Unit const* who) const override
    {
        return who->GetEntry() == NPC_NIGHT_ELF_SENTINEL;
    }

    void UpdateAI(uint32 /*diff*/) override
    {
        if (!_isChecked)
        {
            _isChecked = true;
            if (me->GetInstanceScript()->GetData(DATA_IRON_JUGGERNAUT_PAST_EVENT) == DONE)
            {
                me->DespawnOrUnsummon(1ms);
                return;
            }
        }

        if (_isLooking)
        {
            _isLooking = false;
            me->SetReactState(REACT_AGGRESSIVE);
            if (Creature* elf = me->FindNearestCreature(NPC_NIGHT_ELF_SENTINEL, 70.0f))
                AttackStart(elf);
        }

        if (UpdateVictim())
            DoMeleeAttackIfReady();
    }

private:
    bool _isChecked = false;
    bool _isLooking = false;
};

// 144485 - Shock Pulse. Bots would not find their way back quickly.
class spell_soo_shock_pulse : public SpellScript
{
    PrepareSpellScript(spell_soo_shock_pulse);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject* target) { return !target->IsPlayer(); });
    }

    void HandleKnockBack(SpellEffIndex effIndex)
    {
        if (GetHitUnit() && IsBot(GetHitUnit()))
            PreventHitDefaultEffect(effIndex);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_soo_shock_pulse::FilterTargets, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENEMY);
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_soo_shock_pulse::FilterTargets, EFFECT_1,
            TARGET_UNIT_SRC_AREA_ENEMY);
        OnEffectHitTarget += SpellEffectFn(spell_soo_shock_pulse::HandleKnockBack, EFFECT_0, SPELL_EFFECT_KNOCK_BACK);
    }
};

void AddSC_boss_soo_iron_juggernaut_dc()
{
    RegisterSoOCreatureAI(boss_soo_iron_juggernaut);
    RegisterSoOCreatureAI(npc_soo_crawler_mine);
    RegisterSoOCreatureAI(npc_soo_voljin);
    RegisterSoOCreatureAI(npc_soo_gate_grunt);
    RegisterSpellScript(spell_soo_shock_pulse);
}
