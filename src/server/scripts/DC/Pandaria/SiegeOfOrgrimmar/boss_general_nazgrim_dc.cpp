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
 * Siege of Orgrimmar - General Nazgrim
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/SiegeOfOrgrimmar/boss_general_nazgrim.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   boss_soo_general_nazgrim           creature 71515
 *   npc_soo_orgrimmar_faithful         creature 71715
 *   npc_soo_nazgrim_ironblade          creature 71770
 *   npc_soo_nazgrim_arcweaver          creature 71771
 *   npc_soo_nazgrim_assassin           creature 71772
 *   npc_soo_nazgrim_warshaman          creature 71773
 *   npc_soo_nazgrim_sniper             creature 71656
 *   npc_soo_nazgrim_banner             creature 71626
 *   npc_soo_nazgrim_healing_tide       creature 71610
 *   spell_soo_bonecracker              spell 143638
 *   spell_soo_heroic_shockwave_call    spell 143713
 *   spell_soo_korkron_heal             spells 143473, 143478
 *
 * Nazgrim changes his stance every minute: battle, berserker, defensive. His rage buys Heroic Shockwave (30), the
 * Kor'kron Banner (50), War Song (70) or the Ravager (100). Every 45 seconds a squad of Kor'kron comes to his side, and
 * a last, bigger one at ten percent of his health. The four kinds of Kor'kron guard the way to him as well.
 *
 * DC deltas vs LoA:
 *   * The rage is a number of the script, shown as energy. An ability costs what it needs (LoA: nothing).
 *   * Rage comes from the battle stance (1 per second), Sundering Blow (5 per stack), the banner (1 per second and
 *     Kor'kron, at most 3), and from players hit by an Aftershock (3), in the Ravager (5 per second) or attacking him
 *     in the defensive stance without Sundering Blow (2). Bots give none by their mistakes.
 *   * The cracks of the shockwave and the Ravager look themselves who stands in them. At most two Ravagers.
 *   * Ironstorm: ten seconds on, ten seconds off (LoA: without a pause until the half of his health).
 *   * In a raid of bots the Kor'kron do not heal Nazgrim. Chain Heal alone would give him 10 percent every 4 seconds.
 *   * Backstab at most every four seconds. An assassin leaves the shadows when he is at his victim.
 *   * A squad waits while eight Kor'kron are alive.
 *   * Bots lose only a share of their health to what a player avoids.
 *   * No achievement.
 */

#include "Containers.h"
#include "CreatureScript.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "siege_of_orgrimmar_dc.h"
#include "../pandaria_script_helpers.h"

using namespace SiegeOfOrgrimmar;
using namespace DCPandariaSoO;

namespace
{
enum NazgrimSpells : uint32
{
    SPELL_BATTLE_STANCE             = 143589,
    SPELL_BERSERKER_STANCE          = 143594,
    SPELL_DEFENSIVE_STANCE          = 143593,
    SPELL_SUNDERING_BLOW            = 143494,
    SPELL_BONECRACKER               = 143638,
    SPELL_EXECUTE                   = 143502,
    SPELL_HEROIC_SHOCKWAVE_JUMP     = 143500,
    SPELL_HEROIC_SHOCKWAVE          = 143716,
    SPELL_AFTERSHOCK                = 143712,
    SPELL_KORKRON_BANNER            = 143591,       // creature 71626
    SPELL_WAR_SONG                  = 143503,
    SPELL_RAVAGER                   = 143872,       // creature 71762
    SPELL_RAVAGER_DAMAGE            = 143873,
    SPELL_RAVAGER_AXE               = 143874,       // look
    SPELL_BERSERK                   = 47008,        // stock

    SPELL_IRONSTORM                 = 143420,       // look
    SPELL_IRONSTORM_DAMAGE          = 143421,
    SPELL_LAST_STAND                = 143427,
    SPELL_MAGISTRIKE                = 143431,
    SPELL_ARCANE_SHOCK              = 143432,
    SPELL_UNSTABLE_BLINK            = 143433,
    SPELL_EMPOWERED_CHAIN_HEAL      = 143473,
    SPELL_HEALING_TIDE_TOTEM        = 143474,       // creature 71610
    SPELL_EARTH_SHIELD              = 143475,
    SPELL_HEALING_TIDE              = 143477,       // 143478 every 3 seconds
    SPELL_ASSASSINS_MARK            = 143480,
    SPELL_BACKSTAB                  = 143481,
    SPELL_STEALTH                   = 118969,
    SPELL_HUNTERS_MARK              = 143882,
    SPELL_SHOOT                     = 143884,
    SPELL_MULTI_SHOT                = 143887,

    // A stock picture: MoP's cracks are drawn by the client from the cast itself, with models it does not have here.
    VISUAL_CRACK                    = 55653         // dust, again and again
};

enum NazgrimCreatures : uint32
{
    NPC_NAZGRIM_HEALING_TIDE        = 71610
};

enum NazgrimTexts
{
    SAY_INTRO_ALLIANCE              = 0,
    SAY_AGGRO_ALLIANCE              = 1,
    SAY_BATTLE_STANCE               = 2,
    SAY_LAST_SQUAD                  = 3,
    SAY_BERSERKER_STANCE            = 4,
    SAY_DEATH_ALLIANCE              = 5,
    SAY_INTRO_HORDE                 = 6,
    SAY_AGGRO_HORDE                 = 7,
    SAY_DEATH_HORDE                 = 8,
    SAY_SQUAD                       = 9,
    SAY_DEFENSIVE_STANCE            = 10,
    SAY_DEATH_HORDE_2               = 11
};

enum NazgrimEvents
{
    EVENT_SUNDERING_BLOW            = 1,
    EVENT_BONECRACKER,
    EVENT_EXECUTE,
    EVENT_RAGE_ABILITY,

    EVENT_CHANGE_STANCE,
    EVENT_SQUAD,
    EVENT_RAGE_TICK,
    EVENT_BERSERK,

    EVENT_IRONSTORM,
    EVENT_LAST_STAND,
    EVENT_ARCANE_SHOCK,
    EVENT_MAGISTRIKE,
    EVENT_BLINK,
    EVENT_CHAIN_HEAL,
    EVENT_EARTH_SHIELD,
    EVENT_HEALING_TIDE,
    EVENT_SHOOT,
    EVENT_MULTI_SHOT
};

// The same numbers as in soo_orgrimmar_city_dc.cpp.
enum GamonActions
{
    ACTION_GAMON_RETREAT            = ACTION_PART_2,
    ACTION_GAMON_OUTRO              = ACTION_PART_2 + 1
};

enum NazgrimData
{
    DATA_NAZGRIM_RAGE               = 1
};

enum class Stance : uint8
{
    None,
    Battle,
    Berserker,
    Defensive
};

struct StanceRow
{
    uint32 Spell;
    uint8 Text;
};

StanceRow const Stances[] =
{
    { 0,                      0                    },
    { SPELL_BATTLE_STANCE,    SAY_BATTLE_STANCE    },
    { SPELL_BERSERKER_STANCE, SAY_BERSERKER_STANCE },
    { SPELL_DEFENSIVE_STANCE, SAY_DEFENSIVE_STANCE }
};

uint32 const Korkron[] =
{
    NPC_KORKRON_IRONBLADE, NPC_KORKRON_ARCWEAVER, NPC_KORKRON_ASSASSIN, NPC_KORKRON_WARSHAMAN, NPC_KORKRON_SNIPER
};

using Squad = std::array<uint32, 5>;

Squad const Squads[] =
{
    { NPC_KORKRON_IRONBLADE, NPC_KORKRON_ARCWEAVER },
    { NPC_KORKRON_ASSASSIN,  NPC_KORKRON_WARSHAMAN },
    { NPC_KORKRON_ASSASSIN,  NPC_KORKRON_IRONBLADE },
    { NPC_KORKRON_WARSHAMAN, NPC_KORKRON_ARCWEAVER },
    { NPC_KORKRON_WARSHAMAN, NPC_KORKRON_IRONBLADE },
    { NPC_KORKRON_ASSASSIN,  NPC_KORKRON_ARCWEAVER },
    { NPC_KORKRON_ASSASSIN,  NPC_KORKRON_WARSHAMAN, NPC_KORKRON_IRONBLADE },
    { NPC_KORKRON_WARSHAMAN, NPC_KORKRON_ARCWEAVER, NPC_KORKRON_IRONBLADE },
    { NPC_KORKRON_ASSASSIN,  NPC_KORKRON_ARCWEAVER, NPC_KORKRON_WARSHAMAN },
    { NPC_KORKRON_ASSASSIN,  NPC_KORKRON_ARCWEAVER, NPC_KORKRON_IRONBLADE }
};

Squad const SquadsHeroic[] =
{
    { NPC_KORKRON_IRONBLADE, NPC_KORKRON_ARCWEAVER, NPC_KORKRON_ASSASSIN  },
    { NPC_KORKRON_ASSASSIN,  NPC_KORKRON_WARSHAMAN, NPC_KORKRON_SNIPER    },
    { NPC_KORKRON_WARSHAMAN, NPC_KORKRON_ARCWEAVER, NPC_KORKRON_IRONBLADE },
    { NPC_KORKRON_ASSASSIN,  NPC_KORKRON_ARCWEAVER, NPC_KORKRON_SNIPER    },
    { NPC_KORKRON_WARSHAMAN, NPC_KORKRON_IRONBLADE, NPC_KORKRON_ASSASSIN  },
    { NPC_KORKRON_SNIPER,    NPC_KORKRON_ARCWEAVER, NPC_KORKRON_WARSHAMAN },
    { NPC_KORKRON_SNIPER,    NPC_KORKRON_ASSASSIN,  NPC_KORKRON_IRONBLADE },
    { NPC_KORKRON_ASSASSIN,  NPC_KORKRON_ARCWEAVER, NPC_KORKRON_WARSHAMAN },
    { NPC_KORKRON_IRONBLADE, NPC_KORKRON_SNIPER,    NPC_KORKRON_WARSHAMAN },
    { NPC_KORKRON_SNIPER,    NPC_KORKRON_ARCWEAVER, NPC_KORKRON_IRONBLADE }
};
static_assert(std::size(Squads) == std::size(SquadsHeroic));

Squad const LastSquad       = { NPC_KORKRON_ASSASSIN, NPC_KORKRON_ARCWEAVER, NPC_KORKRON_IRONBLADE,
    NPC_KORKRON_WARSHAMAN };
Squad const LastSquadHeroic = { NPC_KORKRON_ASSASSIN, NPC_KORKRON_ARCWEAVER, NPC_KORKRON_IRONBLADE,
    NPC_KORKRON_WARSHAMAN, NPC_KORKRON_SNIPER };

std::vector<Position> const SquadPlaces =
{
    { 1592.02f, -4584.47f, -66.81f, 5.26f },
    { 1584.05f, -4591.73f, -66.81f, 5.71f },
    { 1558.71f, -4621.78f, -66.92f, 5.82f },
    { 1558.88f, -4633.83f, -67.06f, 0.54f },
    { 1567.88f, -4646.63f, -66.86f, 0.57f }
};

Position const NazgrimCenter    = { 1602.81f, -4629.72f, -66.69f, 0.73f };
float const NazgrimRadius       = 95.0f;
int32 const RageShockwave       = 30;
int32 const RageBanner          = 50;
int32 const RageWarSong         = 70;
int32 const RageRavager         = 100;
float const CrackLength         = 60.0f;
float const CrackHalfWidth      = 2.5f;

bool IsKorkron(uint32 entry)
{
    return std::find(std::begin(Korkron), std::end(Korkron), entry) != std::end(Korkron);
}

// Those who stand off first, then the others, tanks last.
std::vector<Player*> PickRanged(Creature* source, std::size_t count)
{
    std::vector<Player*> players = PickVictims(source, 80.0f, 40);
    std::stable_partition(players.begin(), players.end(), [source](Player* player)
    {
        return !IsTank(player) && source->GetDistance2d(player) > 8.0f;
    });
    if (players.size() > count)
        players.resize(count);

    return players;
}
}

struct boss_soo_general_nazgrim : public SoOBossAI
{
    boss_soo_general_nazgrim(Creature* creature) :
        SoOBossAI(creature, DATA_GENERAL_NAZGRIM, NazgrimCenter, NazgrimRadius)
    {
        scheduler.ClearValidator();
        MakeSteadfast(me);
    }

    void Reset() override
    {
        BossAI::Reset();
        _always.Reset();
        _stance = Stance::None;
        _squad = 0;
        _rage = 0;
        _hasCalledAll = false;
        _isJumping = false;
        SetEnergy(me, 0);
    }

    // Area trigger 9440, before his hall.
    void DoAction(int32 action) override
    {
        if (action != ACTION_START_INTRO || _hasSpoken || !me->IsAlive() || me->IsEngaged())
            return;

        _hasSpoken = true;
        DCPandaria::SayIfText(me, GetTeam(instance) == TEAM_HORDE ? SAY_INTRO_HORDE : SAY_INTRO_ALLIANCE);
    }

    void SetData(uint32 type, uint32 data) override
    {
        if (type == DATA_NAZGRIM_RAGE && me->IsEngaged())
            AddRage(int32(data));
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        _hasSpoken = true;
        DCPandaria::SayIfText(me, GetTeam(instance) == TEAM_HORDE ? SAY_AGGRO_HORDE : SAY_AGGRO_ALLIANCE);

        events.ScheduleEvent(EVENT_SUNDERING_BLOW, 8500ms);
        events.ScheduleEvent(EVENT_BONECRACKER, 18300ms);
        events.ScheduleEvent(EVENT_RAGE_ABILITY, 22s);
        if (IsHeroic())
            events.ScheduleEvent(EVENT_EXECUTE, 18s);

        _always.ScheduleEvent(EVENT_CHANGE_STANCE, 1s);
        _always.ScheduleEvent(EVENT_RAGE_TICK, 2s);
        _always.ScheduleEvent(EVENT_SQUAD, 45s);
        _always.ScheduleEvent(EVENT_BERSERK, Milliseconds(GetTimeLimit(me->GetMap(), 10 * MINUTE * IN_MILLISECONDS)));
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        CleanPlayers();
        SendAction(FindCreature(instance, DATA_GAMON), ACTION_GAMON_RETREAT);

        // The people around him run away after the first fight.
        std::list<Creature*> faithful;
        me->GetCreatureListWithEntryInGrid(faithful, NPC_ORGRIMMAR_FAITHFUL, 200.0f);
        for (Creature* creature : faithful)
            creature->DespawnOrUnsummon();

        BossAI::EnterEvadeMode(why);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        CleanPlayers();
        if (GetTeam(instance) == TEAM_HORDE)
            DCPandaria::SayIfText(me, urand(0, 1) ? SAY_DEATH_HORDE : SAY_DEATH_HORDE_2);
        else
            DCPandaria::SayIfText(me, SAY_DEATH_ALLIANCE);
        SendAction(FindCreature(instance, DATA_GAMON), ACTION_GAMON_OUTRO);
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
        switch (summon->GetEntry())
        {
            case NPC_RAVAGER:
                StartRavager(summon);
                break;
            case NPC_HEROIC_SHOCKWAVE:
                MakeProp(summon);
                break;
            default:
                // His own loot is enough.
                summon->SetLootMode(0);
                summon->SetInCombatWithZone();
                break;
        }
    }

    void DamageTaken(Unit* attacker, uint32& /*damage*/, DamageEffectType type, SpellSchoolMask /*mask*/) override
    {
        if (_stance != Stance::Defensive || type == DOT || !attacker || _blowTimer < 250)
            return;

        Player* player = attacker->GetCharmerOrOwnerPlayerOrPlayerItself();
        if (!player || IsBot(player) || HasAuraFor(player, SPELL_SUNDERING_BLOW))
            return;

        _blowTimer = 0;
        AddRage(2);
    }

    void DamageDealt(Unit* victim, uint32& damage, DamageEffectType type, SpellSchoolMask /*schoolMask*/) override
    {
        if (type == SPELL_DIRECT_DAMAGE)
            damage = uint32(SpareBot(victim, int32(damage), victim == me->GetVictim() ? 60 : 50));
        // Bonecracker runs for 30 s
        else if (type == DOT)
            damage = uint32(SpareBot(victim, int32(damage), 3));
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
        if (!UpdateVictim())
            return;

        if (IsAbandoned(diff))
        {
            EnterEvadeMode(EVADE_REASON_NO_HOSTILES);
            return;
        }

        if (!_hasCalledAll && HealthBelowPct(10))
        {
            _hasCalledAll = true;
            DCPandaria::SayIfText(me, SAY_LAST_SQUAD);
            CallSquad(IsHeroic() ? LastSquadHeroic : LastSquad);
        }

        _blowTimer += diff;
        _always.Update(diff);
        while (uint32 const eventId = _always.ExecuteEvent())
            ExecuteEvent(eventId);

        events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING) || _isJumping)
            return;

        while (uint32 const eventId = events.ExecuteEvent())
        {
            ExecuteEvent(eventId);
            if (me->HasUnitState(UNIT_STATE_CASTING) || _isJumping)
                return;
        }

        DoMeleeAttackIfReady();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_SUNDERING_BLOW:
                if (Unit* victim = me->GetVictim())
                {
                    DoCast(victim, SPELL_SUNDERING_BLOW);
                    if (Aura const* aura = GetAuraFor(victim, SPELL_SUNDERING_BLOW))
                        AddRage(5 * aura->GetStackAmount());
                    RelieveTank(me, SPELL_SUNDERING_BLOW, 3, 60.0f);
                }
                events.ScheduleEvent(EVENT_SUNDERING_BLOW, 7600ms, 8s);
                break;
            case EVENT_BONECRACKER:
                DoCastSelf(SPELL_BONECRACKER);
                events.ScheduleEvent(EVENT_BONECRACKER, 30s);
                break;
            case EVENT_EXECUTE:
                DoCastVictim(SPELL_EXECUTE);
                events.ScheduleEvent(EVENT_EXECUTE, 18s);
                break;
            case EVENT_RAGE_ABILITY:
                events.ScheduleEvent(EVENT_RAGE_ABILITY, SpendRage() ? 15s : 500ms);
                break;
            case EVENT_CHANGE_STANCE:
                if (me->HasUnitState(UNIT_STATE_CASTING))
                {
                    _always.ScheduleEvent(EVENT_CHANGE_STANCE, 500ms);
                    break;
                }
                ChangeStance();
                _always.ScheduleEvent(EVENT_CHANGE_STANCE, 1min);
                break;
            case EVENT_SQUAD:
            {
                if (_squad >= std::size(Squads))
                    break;

                if (CountKorkron() >= 8)
                {
                    _always.ScheduleEvent(EVENT_SQUAD, 10s);
                    break;
                }
                DCPandaria::SayIfText(me, SAY_SQUAD);
                CallSquad(IsHeroic() ? SquadsHeroic[_squad] : Squads[_squad]);
                ++_squad;
                _always.ScheduleEvent(EVENT_SQUAD, 45s);
                break;
            }
            case EVENT_RAGE_TICK:
                if (_stance == Stance::Battle)
                    AddRage(1);
                if (CountAlive(NPC_KORKRON_BANNER))
                    AddRage(std::min<int32>(3, CountKorkron()));
                _always.ScheduleEvent(EVENT_RAGE_TICK, 1s);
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
        for (uint32 spellId : { SPELL_BONECRACKER, SPELL_MAGISTRIKE, SPELL_ASSASSINS_MARK, SPELL_SUNDERING_BLOW,
            SPELL_HUNTERS_MARK })
            RemoveAuraFromPlayers(me, spellId);
    }

    int32 CountKorkron() const
    {
        int32 count = 0;
        for (uint32 entry : Korkron)
            count += int32(CountAlive(entry));

        return count;
    }

    // In the berserker stance everything gives twice as much.
    void AddRage(int32 amount)
    {
        _rage = std::clamp(_rage + (_stance == Stance::Berserker ? 2 * amount : amount), 0, 100);
        SetEnergy(me, _rage);
    }

    void ChangeStance()
    {
        if (_stance != Stance::None)
            RemoveAuraFor(me, Stances[uint8(_stance)].Spell);

        _stance = _stance == Stance::Defensive ? Stance::Battle : Stance(uint8(_stance) + 1);
        DCPandaria::SayIfText(me, Stances[uint8(_stance)].Text);
        DoCastSelf(Stances[uint8(_stance)].Spell, true);
    }

    void CallSquad(Squad const& squad)
    {
        std::vector<Position> places = SquadPlaces;
        Acore::Containers::RandomShuffle(places);
        for (std::size_t i = 0; i < squad.size(); ++i)
            if (squad[i])
                me->SummonCreature(squad[i], places[i]);
    }

    bool SpendRage()
    {
        int32 cost = 0;
        if (_rage >= RageRavager && CountAlive(NPC_RAVAGER) < 2)
        {
            cost = RageRavager;
            std::vector<Player*> const players = PickRanged(me, 1);
            if (!players.empty())
            {
                _ravagerTarget = players.front()->GetGUID();
                DoCast(players.front(), SPELL_RAVAGER);
            }
        }
        else if (_rage >= RageWarSong)
        {
            cost = RageWarSong;
            DoCastSelf(SPELL_WAR_SONG);
        }
        else if (_rage >= RageBanner)
        {
            cost = RageBanner;
            DoCastSelf(SPELL_KORKRON_BANNER);
        }
        else if (_rage >= RageShockwave)
        {
            cost = RageShockwave;
            JumpAtPlayer();
        }
        else
            return false;

        _rage -= cost;
        SetEnergy(me, _rage);
        return true;
    }

    // Heroic Shockwave: he lands at a player, and cracks run from others through this place.
    void JumpAtPlayer()
    {
        std::vector<Player*> const players = PickRanged(me, 1);
        if (players.empty())
            return;

        _isJumping = true;
        ObjectGuid const target = players.front()->GetGUID();
        me->CastSpell(players.front(), SPELL_HEROIC_SHOCKWAVE_JUMP, true);
        scheduler.Schedule(500ms, [this, target](TaskContext context)
        {
            if (me->GetMotionMaster()->GetCurrentMovementGeneratorType() == EFFECT_MOTION_TYPE
                && context.GetRepeatCounter() < 14)
            {
                context.Repeat(250ms);
                return;
            }

            _isJumping = false;
            if (me->IsEngaged())
                Land(target);
        });
    }

    void Land(ObjectGuid const& target)
    {
        me->CastSpell(me, SPELL_HEROIC_SHOCKWAVE, true);

        std::vector<Player*> players = PickVictims(me, 60.0f, 40);
        std::stable_partition(players.begin(), players.end(), [&target](Player* player)
        {
            return player->GetGUID() != target;
        });
        std::size_t const count = Is25ManRaid() ? 5 : 2;
        if (players.size() > count)
            players.resize(count);
        for (Player* player : players)
            OpenCrack(player->GetPosition(), player->GetExactDist2d(me) > 1.0f ? player->GetAngle(me)
                : frand(0.0f, 2.0f * float(M_PI)));
    }

    void OpenCrack(Position const& origin, float angle)
    {
        Position start = origin;
        start.SetOrientation(angle);
        Creature* crack = me->SummonCreature(NPC_HEROIC_SHOCKWAVE, start, TEMPSUMMON_TIMED_DESPAWN,
            5 * IN_MILLISECONDS);
        if (!crack)
            return;

        for (float distance = 0.0f; distance < CrackLength; distance += 12.0f)
        {
            Position place = PointFrom(origin, distance, angle);
            me->UpdateGroundPositionZ(place.GetPositionX(), place.GetPositionY(), place.m_positionZ);
            PlaceMark(me, place, 3500ms, VISUAL_CRACK);
        }

        scheduler.Schedule(3500ms, [this, origin, angle, guid = crack->GetGUID()](TaskContext /*context*/)
        {
            if (!me->IsEngaged())
                return;

            if (Creature* source = me->GetMap()->GetCreature(guid))
            {
                // Only for its picture: the source hits itself, for nothing.
                int32 const nothing = 0;
                source->CastCustomSpell(source, SPELL_AFTERSHOCK, &nothing, nullptr, nullptr, true);
            }
            for (Player* player : GetFighters(me->GetMap(), origin, CrackLength))
                if (DistanceToRay(origin, angle, player->GetPosition()) < CrackHalfWidth)
                {
                    StrikeSparing(me, player, SPELL_AFTERSHOCK, 30);
                    if (!IsBot(player))
                        AddRage(3);
                }
        });
    }

    // The axe spins to the player he has thrown it at, then through the hall until the end of the fight.
    void StartRavager(Creature* ravager)
    {
        MakeProp(ravager);
        ShowLook(ravager, SPELL_RAVAGER_AXE);
        Position goal = NazgrimCenter;
        if (Player* target = ObjectAccessor::GetPlayer(*me, _ravagerTarget))
            goal = target->GetPosition();
        ravager->GetMotionMaster()->MovePoint(0, goal);

        Pulse(ravager, 1s, [nazgrim = me->GetGUID()](Unit* source)
        {
            Creature* owner = source->GetMap()->GetCreature(nazgrim);
            if (!owner || !owner->IsEngaged())
                return false;

            if (!source->isMoving())
            {
                Position next = PointFrom(NazgrimCenter, frand(0.0f, 40.0f), frand(0.0f, 2.0f * float(M_PI)));
                source->UpdateGroundPositionZ(next.GetPositionX(), next.GetPositionY(), next.m_positionZ);
                source->GetMotionMaster()->MovePoint(0, next);
            }

            for (Player* player : GetFighters(source->GetMap(), source->GetPosition(), 6.0f))
            {
                StrikeSparing(owner, player, SPELL_RAVAGER_DAMAGE, 8);
                if (!IsBot(player) && player->GetExactDist2d(source) < 4.0f)
                    owner->AI()->SetData(DATA_NAZGRIM_RAGE, 5);
            }
            return true;
        });
    }

    EventMap _always;                               // what goes on while he casts
    Stance _stance = Stance::None;
    int32 _rage = 0;
    uint8 _squad = 0;
    uint32 _blowTimer = 0;
    bool _hasCalledAll = false;
    bool _hasSpoken = false;
    bool _isJumping = false;
    ObjectGuid _ravagerTarget;
};

struct npc_soo_orgrimmar_faithful : public ScriptedAI
{
    npc_soo_orgrimmar_faithful(Creature* creature) : ScriptedAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        me->CallForHelp(15.0f);
    }

    void UpdateAI(uint32 /*diff*/) override
    {
        if (UpdateVictim())
            DoMeleeAttackIfReady();
    }
};

// The Kor'kron stand on the way to Nazgrim, and they come to him in the fight. The latter do not leave it.
struct SoONazgrimKorkronAI : public ScriptedAI
{
    SoONazgrimKorkronAI(Creature* creature) : ScriptedAI(creature), _isOfSquad(!creature->GetSpawnId()) { }

    void Reset() override
    {
        events.Reset();
        scheduler.CancelAll();
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        if (!_isOfSquad)
            ScriptedAI::EnterEvadeMode(why);
    }

    void DamageDealt(Unit* victim, uint32& damage, DamageEffectType type, SpellSchoolMask /*schoolMask*/) override
    {
        if (type == SPELL_DIRECT_DAMAGE)
            damage = uint32(SpareBot(victim, int32(damage), victim == me->GetVictim() ? 35 : 20));
        // The Arcweaver's Magistrike runs for 20 s
        else if (type == DOT)
            damage = uint32(SpareBot(victim, int32(damage), 3));
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
        if (_isOfSquad)
        {
            _combatTimer += diff;
            if (_combatTimer >= 2 * IN_MILLISECONDS)
            {
                _combatTimer = 0;
                if (IsBossFighting())
                    me->SetInCombatWithZone();
            }
        }

        // UpdateVictim takes the victim off a passive creature, and the hunters are passive to stay on theirs.
        if (!(me->HasReactState(REACT_PASSIVE) ? UpdateVictimWithGaze() : UpdateVictim()))
            return;

        events.Update(diff);
        UpdateFight(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 const eventId = events.ExecuteEvent())
        {
            ExecuteEvent(eventId);
            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        UpdateMelee();
    }

protected:
    virtual void ExecuteEvent(uint32 /*eventId*/) { }
    virtual void UpdateFight(uint32 /*diff*/) { }
    virtual void UpdateMelee()
    {
        DoMeleeAttackIfReady();
    }

    bool IsBossFighting() const
    {
        InstanceScript* instance = me->GetInstanceScript();
        return instance && instance->GetBossState(DATA_GENERAL_NAZGRIM) == IN_PROGRESS;
    }

    // Any player, those who are no tanks first.
    void CastAtAnyone(uint32 spellId)
    {
        for (Player* player : PickVictims(me, 45.0f, 1))
            DoCast(player, spellId);
    }

    bool const _isOfSquad;

private:
    uint32 _combatTimer = 0;
};

struct npc_soo_nazgrim_ironblade : public SoONazgrimKorkronAI
{
    npc_soo_nazgrim_ironblade(Creature* creature) : SoONazgrimKorkronAI(creature) { }

    void Reset() override
    {
        SoONazgrimKorkronAI::Reset();
        _hasStood = false;
        StopStorm();
        if (_isOfSquad)
            return;

        // They talk and laugh around their fire.
        scheduler.Schedule(1s, 5s, [this](TaskContext context)
        {
            if (!me->IsEngaged())
                me->HandleEmoteCommand(Acore::Containers::SelectRandomContainerElement(std::vector<uint32>{
                    EMOTE_ONESHOT_LAUGH, EMOTE_ONESHOT_TALK, EMOTE_ONESHOT_ROAR, EMOTE_ONESHOT_CHEER }));
            context.Repeat(4s, 8s);
        });
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        if (_isOfSquad)
            events.ScheduleEvent(EVENT_IRONSTORM, 5s, 10s);
        else
            events.ScheduleEvent(EVENT_IRONSTORM, 1s, 4s);
    }

protected:
    void ExecuteEvent(uint32 eventId) override
    {
        if (eventId == EVENT_IRONSTORM)
        {
            _stormTime = 10 * IN_MILLISECONDS;
            _pulseTimer = 0;
            ShowLook(me, SPELL_IRONSTORM);
            events.ScheduleEvent(EVENT_IRONSTORM, 20s);
        }
        else if (eventId == EVENT_LAST_STAND)
            DoCastSelf(SPELL_LAST_STAND);
    }

    void UpdateFight(uint32 diff) override
    {
        if (!_hasStood && HealthBelowPct(51))
        {
            _hasStood = true;
            StopStorm();
            events.ScheduleEvent(EVENT_LAST_STAND, 500ms);
        }

        if (!_stormTime)
            return;

        _pulseTimer += diff;
        if (_pulseTimer >= IN_MILLISECONDS)
        {
            _pulseTimer = 0;
            for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), 6.0f))
                StrikeSparing(me, player, SPELL_IRONSTORM_DAMAGE, 6);
        }

        if (_stormTime <= diff)
            StopStorm();
        else
            _stormTime -= diff;
    }

    void UpdateMelee() override
    {
        if (!_stormTime)
            DoMeleeAttackIfReady();
    }

private:
    void StopStorm()
    {
        _stormTime = 0;
        HideLook(me, SPELL_IRONSTORM);
    }

    bool _hasStood = false;
    uint32 _stormTime = 0;
    uint32 _pulseTimer = 0;
};

struct npc_soo_nazgrim_arcweaver : public SoONazgrimKorkronAI
{
    npc_soo_nazgrim_arcweaver(Creature* creature) : SoONazgrimKorkronAI(creature) { }

    void AttackStart(Unit* target) override
    {
        AttackStartCaster(target, 35.0f);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_ARCANE_SHOCK, 2s);
        events.ScheduleEvent(EVENT_MAGISTRIKE, 8500ms);
    }

    // Interrupted: he needs some seconds, and he often gets away.
    void OnSpellFailed(SpellInfo const* /*spellInfo*/) override
    {
        if (!me->IsEngaged())
            return;

        events.RescheduleEvent(EVENT_ARCANE_SHOCK, 6s);
        events.RescheduleEvent(EVENT_MAGISTRIKE, 7s);
        if (urand(0, 1))
            events.RescheduleEvent(EVENT_BLINK, 1500ms);
    }

protected:
    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_ARCANE_SHOCK:
                CastAtAnyone(SPELL_ARCANE_SHOCK);
                events.ScheduleEvent(EVENT_ARCANE_SHOCK, 2s, 2100ms);
                break;
            case EVENT_MAGISTRIKE:
                CastAtAnyone(SPELL_MAGISTRIKE);
                events.ScheduleEvent(EVENT_MAGISTRIKE, 9s, 10s);
                break;
            case EVENT_BLINK:
                DoCastSelf(SPELL_UNSTABLE_BLINK, true);
                break;
            default:
                break;
        }
    }
};

// Hunts one player until he is dead, whatever the others do.
struct SoONazgrimHunterAI : public SoONazgrimKorkronAI
{
    SoONazgrimHunterAI(Creature* creature, uint32 mark) : SoONazgrimKorkronAI(creature), _mark(mark) { }

    void Reset() override
    {
        SoONazgrimKorkronAI::Reset();
        ReleaseVictim();
        me->SetReactState(REACT_AGGRESSIVE);
        _markTimer = IN_MILLISECONDS;
    }

    void JustDied(Unit* /*killer*/) override
    {
        ReleaseVictim();
    }

protected:
    virtual Player* PickVictim() = 0;

    void UpdateFight(uint32 diff) override
    {
        _markTimer += diff;
        if (_markTimer < IN_MILLISECONDS)
            return;

        _markTimer = 0;
        Player* victim = ObjectAccessor::GetPlayer(*me, _victim);
        if (!victim || !victim->IsAlive() || !me->IsValidAttackTarget(victim))
        {
            ReleaseVictim();
            victim = PickVictim();
            if (!victim)
            {
                me->SetReactState(REACT_AGGRESSIVE);
                return;
            }

            _victim = victim->GetGUID();
        }

        HoldAura(me, victim, _mark, 3s);
        me->SetReactState(REACT_PASSIVE);
        if (me->GetVictim() != victim)
            AttackStart(victim);
    }

private:
    void ReleaseVictim()
    {
        if (Player* victim = ObjectAccessor::GetPlayer(*me, _victim))
            RemoveAuraFor(victim, _mark);
        _victim.Clear();
    }

    uint32 const _mark;
    ObjectGuid _victim;
    uint32 _markTimer = 0;
};

struct npc_soo_nazgrim_assassin : public SoONazgrimHunterAI
{
    npc_soo_nazgrim_assassin(Creature* creature) : SoONazgrimHunterAI(creature, SPELL_ASSASSINS_MARK) { }

    void Reset() override
    {
        SoONazgrimHunterAI::Reset();
        _backstabTimer = 0;
        DoCastSelf(SPELL_STEALTH, true);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        if (!_isOfSquad)
            RemoveAuraFor(me, SPELL_STEALTH);
    }

protected:
    Player* PickVictim() override
    {
        std::vector<Player*> players = PickVictims(me, 100.0f, 1, SPELL_ASSASSINS_MARK);
        if (players.empty())
            players = PickVictims(me, 100.0f, 1);

        return players.empty() ? nullptr : players.front();
    }

    void UpdateFight(uint32 diff) override
    {
        SoONazgrimHunterAI::UpdateFight(diff);
        _backstabTimer += diff;

        Unit* victim = me->GetVictim();
        if (!victim || !me->IsWithinMeleeRange(victim))
            return;

        if (HasAuraFor(me, SPELL_STEALTH))
            RemoveAuraFor(me, SPELL_STEALTH);
        if (_backstabTimer >= 4 * IN_MILLISECONDS && victim->isInBack(me))
        {
            _backstabTimer = 0;
            DoCast(victim, SPELL_BACKSTAB, true);
        }
    }

private:
    uint32 _backstabTimer = 0;
};

struct npc_soo_nazgrim_sniper : public SoONazgrimHunterAI
{
    npc_soo_nazgrim_sniper(Creature* creature) : SoONazgrimHunterAI(creature, SPELL_HUNTERS_MARK) { }

    void AttackStart(Unit* target) override
    {
        AttackStartCaster(target, 20.0f);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_SHOOT, 1500ms);
        events.ScheduleEvent(EVENT_MULTI_SHOT, 11s);
    }

protected:
    // Healers first.
    Player* PickVictim() override
    {
        if (Player* healer = PickFighter(me->GetMap(), me->GetPosition(), 100.0f, [](Player* player)
            { return IsHealer(player) && !HasAuraFor(player, SPELL_HUNTERS_MARK); }))
            return healer;

        std::vector<Player*> const players = PickVictims(me, 100.0f, 1);
        return players.empty() ? nullptr : players.front();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        if (eventId == EVENT_SHOOT)
        {
            DoCastVictim(SPELL_SHOOT);
            events.ScheduleEvent(EVENT_SHOOT, 2100ms);
        }
        else if (eventId == EVENT_MULTI_SHOT)
        {
            DoCastVictim(SPELL_MULTI_SHOT);
            events.ScheduleEvent(EVENT_MULTI_SHOT, 11s);
        }
    }
};

struct npc_soo_nazgrim_warshaman : public SoONazgrimKorkronAI
{
    npc_soo_nazgrim_warshaman(Creature* creature) : SoONazgrimKorkronAI(creature) { }

    void AttackStart(Unit* target) override
    {
        AttackStartCaster(target, 25.0f);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_CHAIN_HEAL, 5500ms);
        events.ScheduleEvent(EVENT_EARTH_SHIELD, 8500ms);
        events.ScheduleEvent(EVENT_HEALING_TIDE, 14500ms);
    }

    void OnSpellFailed(SpellInfo const* /*spellInfo*/) override
    {
        if (me->IsEngaged())
            events.RescheduleEvent(EVENT_CHAIN_HEAL, 6s);
    }

    // The totem goes with Nazgrim at the end of his fight.
    void JustSummoned(Creature* summon) override
    {
        Creature* nazgrim = FindCreature(me->GetInstanceScript(), DATA_GENERAL_NAZGRIM);
        if (_isOfSquad && nazgrim && nazgrim->IsEngaged())
            nazgrim->AI()->JustSummoned(summon);
        else
        {
            // Nobody has to strike it down to get out of combat.
            summon->SetInCombatWithZone();
            summon->DespawnOrUnsummon(20s);
        }
    }

protected:
    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_CHAIN_HEAL:
                if (Creature* friendly = PickWeakest())
                    if (friendly->HealthBelowPct(95))
                        DoCast(friendly, SPELL_EMPOWERED_CHAIN_HEAL);
                events.ScheduleEvent(EVENT_CHAIN_HEAL, 2s);
                break;
            case EVENT_EARTH_SHIELD:
                if (Creature* friendly = PickWeakest())
                    DoCast(friendly, SPELL_EARTH_SHIELD);
                events.ScheduleEvent(EVENT_EARTH_SHIELD, 12500ms);
                break;
            case EVENT_HEALING_TIDE:
                DoCastSelf(SPELL_HEALING_TIDE_TOTEM);
                events.ScheduleEvent(EVENT_HEALING_TIDE, 18500ms);
                break;
            default:
                break;
        }
    }

private:
    Creature* PickWeakest() const
    {
        std::list<Creature*> friends;
        for (uint32 entry : Korkron)
            me->GetCreatureListWithEntryInGrid(friends, entry, 40.0f);
        if (!IsRaidOfBots(me->GetMap()))
            me->GetCreatureListWithEntryInGrid(friends, NPC_GENERAL_NAZGRIM, 40.0f);

        Creature* weakest = nullptr;
        for (Creature* creature : friends)
            if (creature->IsAlive() && creature->IsEngaged()
                && (!weakest || creature->GetHealthPct() < weakest->GetHealthPct()))
                weakest = creature;

        return weakest;
    }
};

// Banner and totem stand where they are, until somebody strikes them down.
struct SoONazgrimTotemAI : public ScriptedAI
{
    SoONazgrimTotemAI(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatMovement(false);
        MakeSteadfast(me);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void JustDied(Unit* /*killer*/) override
    {
        me->DespawnOrUnsummon(1s);
    }

    void UpdateAI(uint32 /*diff*/) override { }
};

struct npc_soo_nazgrim_banner : public SoONazgrimTotemAI
{
    npc_soo_nazgrim_banner(Creature* creature) : SoONazgrimTotemAI(creature) { }
};

struct npc_soo_nazgrim_healing_tide : public SoONazgrimTotemAI
{
    npc_soo_nazgrim_healing_tide(Creature* creature) : SoONazgrimTotemAI(creature) { }

    void Reset() override
    {
        DoCastSelf(SPELL_HEALING_TIDE, true);
    }
};

// 143638 - Bonecracker
class spell_soo_bonecracker : public SpellScript
{
    PrepareSpellScript(spell_soo_bonecracker);

    // Two or five players without it, tanks only if there are not enough others.
    void PickTargets(std::list<WorldObject*>& targets)
    {
        std::vector<WorldObject*> players;
        for (WorldObject* target : targets)
            if (Player* player = target->ToPlayer())
                if (!HasAuraFor(player, SPELL_BONECRACKER))
                    players.push_back(player);

        Acore::Containers::RandomShuffle(players);
        std::stable_partition(players.begin(), players.end(), [](WorldObject* target)
        {
            return !IsTank(target->ToPlayer());
        });
        std::size_t const count = GetCaster()->GetMap()->Is25ManRaid() ? 5 : 2;
        if (players.size() > count)
            players.resize(count);

        targets.assign(players.begin(), players.end());
        _targets = targets;
    }

    void CopyTargets(std::list<WorldObject*>& targets)
    {
        targets = _targets;
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_soo_bonecracker::PickTargets, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENEMY);
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_soo_bonecracker::CopyTargets, EFFECT_1,
            TARGET_UNIT_SRC_AREA_ENEMY);
    }

    std::list<WorldObject*> _targets;
};

// 143713 - Heroic Shockwave: it makes players summon the cracks. The boss opens them himself.
class spell_soo_heroic_shockwave_call : public SpellScript
{
    PrepareSpellScript(spell_soo_heroic_shockwave_call);

    void ClearTargets(std::list<WorldObject*>& targets)
    {
        targets.clear();
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_soo_heroic_shockwave_call::ClearTargets,
            EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

// 143473 - Empowered Chain Heal, 143478 - Healing Tide
class spell_soo_korkron_heal : public SpellScript
{
    PrepareSpellScript(spell_soo_korkron_heal);

    void CheckTarget()
    {
        Unit* target = GetHitUnit();
        if (!target)
            return;

        bool const isNazgrim = target->GetEntry() == NPC_GENERAL_NAZGRIM;
        if ((!isNazgrim && !IsKorkron(target->GetEntry())) || (isNazgrim && IsRaidOfBots(target->GetMap())))
            PreventHitHeal();
        // Bots do not strike down every shaman in time: the general must not get back more than they can take from him.
        else if (isNazgrim && IsMostlyBots(target->GetMap()))
            SetHitHeal(std::min<int32>(GetHitHeal(), int32(target->CountPctFromMaxHealth(1))));
    }

    void Register() override
    {
        OnHit += SpellHitFn(spell_soo_korkron_heal::CheckTarget);
    }
};

void AddSC_boss_soo_general_nazgrim_dc()
{
    RegisterSoOCreatureAI(boss_soo_general_nazgrim);
    RegisterSoOCreatureAI(npc_soo_orgrimmar_faithful);
    RegisterSoOCreatureAI(npc_soo_nazgrim_ironblade);
    RegisterSoOCreatureAI(npc_soo_nazgrim_arcweaver);
    RegisterSoOCreatureAI(npc_soo_nazgrim_assassin);
    RegisterSoOCreatureAI(npc_soo_nazgrim_warshaman);
    RegisterSoOCreatureAI(npc_soo_nazgrim_sniper);
    RegisterSoOCreatureAI(npc_soo_nazgrim_banner);
    RegisterSoOCreatureAI(npc_soo_nazgrim_healing_tide);
    RegisterSpellScript(spell_soo_bonecracker);
    RegisterSpellScript(spell_soo_heroic_shockwave_call);
    RegisterSpellScript(spell_soo_korkron_heal);
}
