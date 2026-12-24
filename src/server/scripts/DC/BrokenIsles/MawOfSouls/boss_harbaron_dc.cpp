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
 * Maw of Souls (map 1492): Harbaron, the reaper on the stern of the Naglfar.
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/MawofSouls/boss_harbaron.cpp).
 * LegionCore is GPL-2.0-or-later.
 *
 *   boss_harbaron_dc                   creature 96754
 *   npc_mos_cosmic_scythe              creature 98989
 *   npc_mos_shackled_servitor          creature 98693
 *   npc_mos_soul_fragment              creature 98761
 *
 * What a player has to do: step off the line of scythes, kill the Servitor before its snaps add up, kill the two
 * fragments of a torn soul first of all. Bots kill what fights them, and the line hits everybody once at most.
 *
 * DC deltas vs LegionCore:
 *   * The line of scythes is worked out by the boss; the scythes themselves only show it.
 *   * The fragments hurt their player by script: 3.3.5 has no aura that makes one spell stronger with each hit.
 *   * The Val'kyr in chains is freed whenever he dies; Legion's four minutes for it belong to an achievement.
 */

#include "Containers.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "maw_of_souls_dc.h"
#include <unordered_set>

namespace MawOfSouls::Harbaron
{
enum Texts
{
    SAY_INTRO                       = 0,
    SAY_AGGRO                       = 1,
    SAY_SUMMON                      = 2,
    SAY_FRAGMENT                    = 3,
    EMOTE_FRAGMENT                  = 4,
    SAY_DEATH                       = 5
};

enum Spells
{
    SPELL_COSMIC_SCYTHE             = 194216,
    SPELL_COSMIC_SCYTHE_DAMAGE      = 194218,
    SPELL_SCYTHE_COMES              = 198580,
    SPELL_SCYTHE_STRIKES            = 194667,
    SPELL_SUMMON_SERVITOR           = 194231,
    SPELL_FRAGMENT                  = 194325,
    SPELL_FRAGMENT_TORN             = 194327,
    SPELL_FRAGMENT_STUN             = 198551,
    SPELL_FRAGMENT_CLONE            = 194345,
    SPELL_FRAGMENT_SCALE            = 194381,
    SPELL_FRAGMENT_DAMAGE           = 194375,
    SPELL_NETHER_RIP                = 194232,

    // Shackled Servitor
    SPELL_SERVITOR_CHAINS           = 194259,
    SPELL_VOID_SNAP                 = 194266
};

enum Events
{
    EVENT_CHECK_PLACE               = 1,
    EVENT_COSMIC_SCYTHE,
    EVENT_SUMMON_SERVITOR,
    EVENT_FRAGMENT,
    EVENT_NETHER_RIP
};

Position const DeckCenter       = { 2933.70f, 700.00f, 554.00f };
Position const SoulsRoam        = { 2933.75f, 683.98f, 553.48f };
float const DeckRange           = 37.0f;
float const Leash               = 45.0f;
float const DeckFloor           = 545.0f;
float const Sight               = 45.0f;
uint8 const ScytheCount         = 6;
float const ScytheStep          = 5.0f;
float const ScytheRadius        = 5.0f;
uint8 const FragmentCount       = 2;

// 96754 - Harbaron.
struct boss_harbaron_dc : public BossAI
{
    boss_harbaron_dc(Creature* creature) : BossAI(creature, DATA_HARBARON) { }

    void Reset() override
    {
        _Reset();
        FreeTheTorn();
    }

    void MoveInLineOfSight(Unit* who) override
    {
        if (!_hasSpoken && who->IsPlayer() && !who->ToPlayer()->IsGameMaster() && me->IsWithinDistInMap(who, Sight))
        {
            _hasSpoken = true;
            SayIfText(me, SAY_INTRO);
        }

        BossAI::MoveInLineOfSight(who);
    }

    void JustEngagedWith(Unit* who) override
    {
        _hasSpoken = true;
        _JustEngagedWith(who);
        SayIfText(me, SAY_AGGRO);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        PullBotsInside(me->GetMap(), DeckCenter, DeckRange, TopPos);
        events.ScheduleEvent(EVENT_CHECK_PLACE, 2s);
        events.ScheduleEvent(EVENT_COSMIC_SCYTHE, 4s);
        events.ScheduleEvent(EVENT_SUMMON_SERVITOR, 7s);
        events.ScheduleEvent(EVENT_FRAGMENT, 18s);
        if (IsHeroic())
            events.ScheduleEvent(EVENT_NETHER_RIP, 13s);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        BossAI::EnterEvadeMode(why);
    }

    void JustDied(Unit* /*killer*/) override
    {
        SayIfText(me, SAY_DEATH);
        FreeTheTorn();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        _JustDied();
    }

    // The scythes fight nobody.
    void JustSummoned(Creature* summon) override
    {
        if (summon->GetEntry() == NPC_COSMIC_SCYTHE)
            summons.Summon(summon);
        else
            BossAI::JustSummoned(summon);
    }

    void OnSpellCast(SpellInfo const* spellInfo) override
    {
        BossAI::OnSpellCast(spellInfo);
        if (spellInfo->Id == SPELL_COSMIC_SCYTHE)
            CutTheLine();
        else if (spellInfo->Id == SPELL_SUMMON_SERVITOR)
        {
            Position const place = me->GetFirstCollisionPosition(15.0f, frand(0.0f, float(2 * M_PI)));
            me->SummonCreature(NPC_SHACKLED_SERVITOR, place, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5 * IN_MILLISECONDS);
        }
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id == SPELL_FRAGMENT && target->IsPlayer())
            TearSoul(target);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_CHECK_PLACE:
                if (me->GetPositionZ() < DeckFloor || me->GetExactDist2d(&DeckCenter) > Leash
                    || !IsAnybodyNear(me->GetMap(), DeckCenter, Leash, DeckFloor))
                {
                    EnterEvadeMode(EVADE_REASON_BOUNDARY);
                    return;
                }
                events.Repeat(2s);
                break;
            case EVENT_COSMIC_SCYTHE:
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 60.0f, true))
                {
                    FaceNow(me, target);
                    _lineAngle = me->GetOrientation();
                    DoCastSelf(SPELL_COSMIC_SCYTHE);
                }
                events.Repeat(8s);
                break;
            case EVENT_SUMMON_SERVITOR:
                SayIfText(me, SAY_SUMMON);
                DoCastSelf(SPELL_SUMMON_SERVITOR);
                events.Repeat(23s);
                break;
            case EVENT_FRAGMENT:
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 60.0f, true))
                {
                    SayIfText(me, SAY_FRAGMENT);
                    SayIfText(me, EMOTE_FRAGMENT, target);
                    DoCast(target, SPELL_FRAGMENT);
                }
                events.Repeat(30s);
                break;
            case EVENT_NETHER_RIP:
                for (uint8 i = 0; i < 2; ++i)
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 60.0f, true))
                    {
                        Position const place = target->GetFirstCollisionPosition(frand(0.0f, 5.0f),
                            frand(0.0f, float(2 * M_PI)));
                        me->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(),
                            SPELL_NETHER_RIP, true);
                    }
                events.Repeat(13s);
                break;
            default:
                break;
        }
    }

private:
    // Six scythes, one behind the other; two seconds after it has come each of them strikes.
    void CutTheLine()
    {
        _struck.clear();
        for (uint8 i = 0; i < ScytheCount; ++i)
        {
            float const way = ScytheStep * (i + 1);
            Position place = me->GetPosition();
            place.m_positionX += way * std::cos(_lineAngle);
            place.m_positionY += way * std::sin(_lineAngle);
            place.SetOrientation(_lineAngle);
            float const floor = me->GetMap()->GetHeight(me->GetPhaseMask(), place.GetPositionX(), place.GetPositionY(),
                me->GetPositionZ() + 3.0f);
            if (std::fabs(floor - me->GetPositionZ()) > 5.0f)
                break;                      // over the rail

            place.m_positionZ = floor;
            Milliseconds const delay = Milliseconds(100 * i);
            scheduler.Schedule(delay, [this, place](TaskContext /*context*/)
            {
                me->SummonCreature(NPC_COSMIC_SCYTHE, place, TEMPSUMMON_TIMED_DESPAWN, 2500);
            });
            scheduler.Schedule(delay + 2s, [this, place](TaskContext /*context*/)
            {
                Strike(place);
            });
        }
    }

    void Strike(Position const& place)
    {
        for (Player* player : LivingPlayers(me->GetMap()))
            if (player->IsWithinDist3d(&place, ScytheRadius) && !_struck.count(player->GetGUID()))
            {
                _struck.insert(player->GetGUID());
                me->CastSpell(player, SPELL_COSMIC_SCYTHE_DAMAGE, true);
            }
    }

    void TearSoul(Unit* target)
    {
        me->AddAura(SPELL_FRAGMENT_TORN, target);
        me->AddAura(SPELL_FRAGMENT_STUN, target);
        float angle = frand(0.0f, float(2 * M_PI));
        for (uint8 i = 0; i < FragmentCount; ++i)
        {
            Position const place = target->GetFirstCollisionPosition(1.5f, angle);
            angle += float(2 * M_PI) / FragmentCount;
            if (Creature* fragment = me->SummonCreature(NPC_SOUL_FRAGMENT, place, TEMPSUMMON_CORPSE_TIMED_DESPAWN,
                5 * IN_MILLISECONDS))
                fragment->AI()->SetGUID(target->GetGUID(), GUID_TORN_PLAYER);
        }
    }

    void FreeTheTorn()
    {
        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_FRAGMENT_TORN);
        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_FRAGMENT_STUN);
    }

    std::unordered_set<ObjectGuid> _struck;
    float _lineAngle = 0.0f;
    bool _hasSpoken = false;
};

// 98989 - a scythe of the line: comes, waits, strikes, goes.
struct npc_mos_cosmic_scythe : public ScriptedAI
{
    npc_mos_cosmic_scythe(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_SCYTHE_COMES, true);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        _timer += diff;
        if (_timer < 2 * IN_MILLISECONDS || _hasStruck)
            return;

        _hasStruck = true;
        me->RemoveAurasDueToSpell(SPELL_SCYTHE_COMES);
        DoCastSelf(SPELL_SCYTHE_STRIKES, true);
    }

private:
    uint32 _timer = 0;
    bool _hasStruck = false;
};

// 98693 - Shackled Servitor: stands where it was called and snaps, each time a little harder.
struct npc_mos_shackled_servitor : public ScriptedAI
{
    npc_mos_shackled_servitor(Creature* creature) : ScriptedAI(creature)
    {
        me->SetCombatMovement(false);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_SERVITOR_CHAINS, true);
        DoZoneInCombat(me, 100.0f);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _timer += diff;
        if (_timer < _wait || me->HasUnitState(UNIT_STATE_CASTING))
            return;

        _timer = 0;
        _wait = 6 * IN_MILLISECONDS;
        DoCastSelf(SPELL_VOID_SNAP);
    }

private:
    uint32 _timer = 0;
    uint32 _wait = 2 * IN_MILLISECONDS;
};

// 98761 - Soul Fragment: looks like the player it was torn from and hurts that player until it is dead.
struct npc_mos_soul_fragment : public ScriptedAI
{
    npc_mos_soul_fragment(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void SetGUID(ObjectGuid const& guid, int32 id) override
    {
        if (id != GUID_TORN_PLAYER)
            return;

        _player = guid;
        if (Player* player = ObjectAccessor::GetPlayer(*me, _player))
            player->CastSpell(me, SPELL_FRAGMENT_CLONE, true);

        DoCastSelf(SPELL_FRAGMENT_SCALE, true);
        me->SetHomePosition(SoulsRoam);
        me->GetMotionMaster()->MoveRandom(10.0f);
    }

    ObjectGuid GetGUID(int32 id) const override
    {
        return id == GUID_TORN_PLAYER ? _player : ObjectGuid::Empty;
    }

    void JustDied(Unit* /*killer*/) override
    {
        std::list<Creature*> fragments;
        me->GetCreatureListWithEntryInGrid(fragments, me->GetEntry(), 100.0f);
        for (Creature* fragment : fragments)
            if (fragment != me && fragment->IsAlive() && fragment->AI()->GetGUID(GUID_TORN_PLAYER) == _player)
                return;

        if (Player* player = ObjectAccessor::GetPlayer(*me, _player))
            player->RemoveAurasDueToSpell(SPELL_FRAGMENT_TORN);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        _timer += diff;
        if (_timer < IN_MILLISECONDS || !_player)
            return;

        _timer = 0;
        Player* player = ObjectAccessor::GetPlayer(*me, _player);
        if (!player || !player->IsAlive() || !player->HasAura(SPELL_FRAGMENT_TORN))
        {
            me->DespawnOrUnsummon(1ms);
            return;
        }

        // Each hit is a tenth of the first one stronger than the hit before.
        int32 const first = sSpellMgr->AssertSpellInfo(SPELL_FRAGMENT_DAMAGE)->Effects[EFFECT_0].CalcValue();
        int32 const damage = first + first * int32(_hits) / 10;
        ++_hits;
        me->CastCustomSpell(SPELL_FRAGMENT_DAMAGE, SPELLVALUE_BASE_POINT0, damage, player, true);
    }

private:
    ObjectGuid _player;
    uint32 _timer = 0;
    uint32 _hits = 0;
};
}

void AddSC_boss_harbaron_dc()
{
    using namespace MawOfSouls;
    using namespace MawOfSouls::Harbaron;

    RegisterMOSCreatureAI(boss_harbaron_dc);
    RegisterMOSCreatureAI(npc_mos_cosmic_scythe);
    RegisterMOSCreatureAI(npc_mos_shackled_servitor);
    RegisterMOSCreatureAI(npc_mos_soul_fragment);
}
