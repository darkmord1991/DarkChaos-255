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
 * Seat of the Triumvirate (map 1753): L'ura, last boss, and the two Rift Wardens before her.
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/TheSeatOfTheTriumvirate/boss_lura.cpp at d107da614).
 *
 *   boss_lura                          124729
 *   npc_sott_lura_rift_warden          125860
 *   npc_sott_greater_rift_warden       124745
 *   npc_sott_remnant_of_anguish        123054
 *
 * What a bot has to do: kill the two Rift Wardens before her, then fight L'ura; while the shroud protects her she
 * cannot be chosen, and the Greater Rift Warden beside the open portal is the target.
 *
 * DC deltas vs LegionCore:
 *   * L'ura herself runs the order of the fight. Alleria's Void Sever and Dark Torrent are pictures, so the fight goes
 *     on whatever happens to her.
 *   * Everything belongs to L'ura's list of summons: portals, wardens, voids and remnants go with a wipe.
 *   * Darkened Shroud also makes her not selectable, because playerbots go on hitting what is only immune.
 *   * Backlash is a plain aura: in 3.3.5 a channel ends when it stuns its own caster.
 *   * Fragment of Despair falls where a random player stood, marked for four seconds. Erupting Despair, when nobody
 *     stands there, only comes while a human is in the dungeon.
 *   * At most five Waning Voids live at a time, one instead of two come every ten seconds while only playerbots are
 *     there, and a Remnant of Anguish stays 25 seconds (Legion: five minutes). It hurts a playerbot every third second.
 */

#include "Random.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellInfo.h"
#include "TemporarySummon.h"
#include "seat_of_the_triumvirate_dc.h"
#include <vector>

namespace SeatOfTheTriumvirate::Lura
{
enum Texts
{
    SAY_WALKER_SIPHON               = 0,
    SAY_ALLERIA_LOOK_OUT            = 0
};

enum Spells
{
    // L'ura
    SPELL_CALL_TO_THE_VOID          = 247795,
    SPELL_DARKENED_SHROUD           = 254020,
    SPELL_NAARUS_LAMENT             = 245393,
    SPELL_GROWING_DARKNESS          = 247915,
    SPELL_BACKLASH                  = 247816,
    SPELL_VOID_BLAST                = 245289,
    SPELL_UMBRAL_CADENCE            = 247930,
    SPELL_GRAND_SHIFT               = 249009,   // Mythic

    // Portals and wardens
    SPELL_PORTAL_VISUAL             = 247840,
    SPELL_VOID_BOUND                = 247835,
    SPELL_FRAGMENT_OF_DESPAIR       = 245164,
    SPELL_FRAGMENT_OF_DESPAIR_HIT   = 245177,
    SPELL_ERUPTING_DESPAIR          = 245178,
    SPELL_DESPAIR_MARKER            = 245187,
    SPELL_SORROW_SHOCK              = 247948,

    // Rift Wardens before the fight
    SPELL_VOID_CHANNELING           = 241896,
    SPELL_STYGIAN_BLAST             = 248133,
    SPELL_DARKENED_REMNANT          = 248128,

    // Remnant of Anguish
    SPELL_REMNANT_OF_ANGUISH        = 245241,
    SPELL_REMNANT_OF_ANGUISH_DAMAGE = 245242,
    SPELL_REMNANT_OF_ANGUISH_JUMP   = 249057,

    // Alleria
    SPELL_VOID_SEVER                = 247878,
    SPELL_DARK_TORRENT              = 250318,
    SPELL_VOID_ALLERIA_FORM         = 250027
};

enum Events
{
    EVENT_CALL_TO_THE_VOID          = 1,
    EVENT_PORTALS,
    EVENT_SHROUD,
    EVENT_WANING_VOIDS,
    EVENT_DARK_TORRENT,
    EVENT_BACKLASH,
    EVENT_BACKLASH_ENDS,
    EVENT_LAMENT,
    EVENT_VOID_BLAST,
    EVENT_UMBRAL_CADENCE,
    EVENT_GRAND_SHIFT,
    EVENT_ROOM_CHECK,

    // Wardens
    EVENT_STYGIAN_BLAST             = 1,
    EVENT_DARKENED_REMNANT,
    EVENT_VOIDLINGS,
    EVENT_SORROW_SHOCK,
    EVENT_FRAGMENT_OF_DESPAIR
};

// The two gates before the fight and their wardens.
Position const GatePositions[] =
{
    { 5993.89f, 10259.29f, 15.95f, 4.75f },
    { 6017.91f, 10236.09f, 15.51f, 4.75f }
};

Position const WardenPositions[] =
{
    { 5992.85f, 10250.09f, 14.64f, 1.55f },
    { 6007.29f, 10234.70f, 14.01f, 0.49f }
};

Position const PortalPositions[] =
{
    { 6018.16f, 10221.20f, 13.22f, 2.48f },
    { 5978.56f, 10258.90f, 14.13f, 5.58f }
};

Position const AlleriaPosition = { 6008.14f, 10249.90f, 14.87f, 3.74f };
Position const LocusWalkerPosition = { 6007.62f, 10252.79f, 15.07f, 3.74f };
Position const InsideTheDoor = { 6003.00f, 10244.00f, 14.60f, 3.90f };

float const RoomRadius = 70.0f;
float const RemnantRadius = 6.0f;
float const FragmentRadius = 4.0f;
std::size_t const MaxVoids = 5;
Milliseconds const BacklashTime = 12s;

// 124729 - L'ura
struct boss_lura : public BossAI
{
    boss_lura(Creature* creature) : BossAI(creature, DATA_LURA) { }

    void Reset() override
    {
        _Reset();
        _stage = 0;
        _wardens = 0;
        _portals.clear();
        _alleria.Clear();
        _walker.Clear();
        SetShroud(false);
        me->InterruptNonMeleeSpells(true);
        me->RemoveAurasDueToSpell(SPELL_NAARUS_LAMENT);
        me->RemoveAurasDueToSpell(SPELL_BACKLASH);
        me->RemoveAurasDueToSpell(SPELL_GROWING_DARKNESS);
        me->SetControlled(true, UNIT_STATE_ROOT);
        MakePicture(me);

        uint32 const dead = instance->GetData(DATA_LURA_WARDENS);
        if (dead == AllLuraWardens)
        {
            Prepare(3s);
            return;
        }

        for (std::size_t i = 0; i < std::size(WardenPositions); ++i)
            if (!(dead & (1 << i)))
            {
                if (Creature* gate = me->SummonCreature(NPC_GATE_OF_THE_ABYSS, GatePositions[i]))
                {
                    MakePicture(gate);
                    _gates[i] = gate->GetGUID();
                }
                me->SummonCreature(NPC_LURA_RIFT_WARDEN, WardenPositions[i]);
            }
    }

    void AttackStart(Unit* who) override
    {
        AttackStartNoMove(who);
    }

    void JustEngagedWith(Unit* who) override
    {
        _JustEngagedWith(who);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        DCLegionFight::GatherBots(me->GetMap(), me->GetPosition(), 50.0f, 25.0f, InsideTheDoor);

        events.ScheduleEvent(EVENT_CALL_TO_THE_VOID, 1500ms);
        events.ScheduleEvent(EVENT_VOID_BLAST, 10s, 18s);
        events.ScheduleEvent(EVENT_ROOM_CHECK, 5s);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        BossAI::EnterEvadeMode(why);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);

        // Alleria has taken the darkness into herself.
        if (Creature* alleria = me->GetMap()->SummonCreature(NPC_ALLERIA_OUTRO, AlleriaPosition, nullptr, 45000))
        {
            MakePicture(alleria);
            alleria->CastSpell(alleria, SPELL_VOID_ALLERIA_FORM, true);
        }

        Creature* walker = me->GetMap()->SummonCreature(NPC_LOCUS_WALKER_OUTRO, LocusWalkerPosition, nullptr, 45000);
        if (walker)
            MakePicture(walker);
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        switch (summon->GetEntry())
        {
            case NPC_LURA_RIFT_WARDEN:
                CloseGate(summon);
                break;
            case NPC_GREATER_RIFT_WARDEN:
                if (_wardens && !--_wardens)
                    ClosePortals();
                break;
            case NPC_WANING_VOID:
                if (me->IsInCombat())
                    me->SummonCreature(NPC_REMNANT_OF_ANGUISH, summon->GetPosition(), TEMPSUMMON_TIMED_DESPAWN,
                        25 * IN_MILLISECONDS);
                break;
            default:
                break;
        }
    }

    // Most of her spells come while she sings, so a channel of her own does not hold them up.
    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
        {
            if (!me->IsInEvadeMode())
                scheduler.Update(diff);
            return;
        }

        events.Update(diff);
        while (uint32 const eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_CALL_TO_THE_VOID:
                    DoCastSelf(SPELL_CALL_TO_THE_VOID);
                    events.ScheduleEvent(EVENT_PORTALS, 2500ms);
                    events.ScheduleEvent(EVENT_SHROUD, 3s);
                    break;
                case EVENT_PORTALS:
                    OpenPortals();
                    events.RescheduleEvent(EVENT_WANING_VOIDS, 10s);
                    break;
                case EVENT_SHROUD:
                    SetShroud(true);
                    DoCastSelf(SPELL_NAARUS_LAMENT, true);
                    break;
                case EVENT_WANING_VOIDS:
                    SummonVoids();
                    events.Repeat(10s);
                    break;
                case EVENT_DARK_TORRENT:
                    if (Creature* alleria = ObjectAccessor::GetCreature(*me, _alleria))
                    {
                        alleria->InterruptNonMeleeSpells(true);
                        alleria->CastSpell(me, SPELL_DARK_TORRENT, false);
                    }
                    events.ScheduleEvent(EVENT_BACKLASH, 5s);
                    break;
                case EVENT_BACKLASH:
                    Backlash();
                    break;
                case EVENT_BACKLASH_ENDS:
                    me->RemoveAurasDueToSpell(SPELL_BACKLASH);
                    NextStage();
                    break;
                case EVENT_LAMENT:
                    DoCastSelf(SPELL_NAARUS_LAMENT, true);
                    break;
                case EVENT_VOID_BLAST:
                    if (!me->HasAura(SPELL_BACKLASH))
                        DoCastAOE(SPELL_VOID_BLAST, true);
                    events.Repeat(10s, 18s);
                    break;
                case EVENT_UMBRAL_CADENCE:
                    DoCastAOE(SPELL_UMBRAL_CADENCE, true);
                    events.Repeat(13s, 15s);
                    break;
                case EVENT_GRAND_SHIFT:
                    DoCastAOE(SPELL_GRAND_SHIFT, true);
                    for (ObjectGuid const& guid : summons)
                        if (Creature* summon = ObjectAccessor::GetCreature(*me, guid))
                            if (summon->GetEntry() == NPC_REMNANT_OF_ANGUISH)
                                DCLegionFight::SendAction(summon, ACTION_GRAND_SHIFT);
                    events.Repeat(15s);
                    break;
                case EVENT_ROOM_CHECK:
                    // She cannot run after anybody, so the fight is over when nobody is left near her.
                    if (DCLegionFight::LivingPlayersNear(me, RoomRadius).empty())
                    {
                        EnterEvadeMode(EVADE_REASON_NO_HOSTILES);
                        return;
                    }
                    events.Repeat(2500ms);
                    break;
                default:
                    break;
            }
        }

        if (!me->HasUnitState(UNIT_STATE_CASTING))
            DoMeleeAttackIfReady();
    }

private:
    // The way to her is free: her enemies step out of the shadows, and then she can be attacked.
    void Prepare(Milliseconds delay)
    {
        scheduler.Schedule(delay, [this](TaskContext const& /*context*/)
        {
            _alleria = SummonFriend(NPC_ALLERIA_LURA, AlleriaPosition);
            _walker = SummonFriend(NPC_LOCUS_WALKER_LURA, LocusWalkerPosition);
        });

        scheduler.Schedule(delay + 5s, [this](TaskContext const& /*context*/)
        {
            UnmakePicture(me, REACT_AGGRESSIVE);
        });
    }

    ObjectGuid SummonFriend(uint32 entry, Position const& place)
    {
        Creature* creature = me->SummonCreature(entry, place, TEMPSUMMON_MANUAL_DESPAWN);
        if (!creature)
            return ObjectGuid::Empty;

        MakePicture(creature);
        return creature->GetGUID();
    }

    void CloseGate(Creature const* warden)
    {
        std::size_t const number = warden->GetHomePosition().GetExactDist2d(&WardenPositions[0]) < 5.0f ? 0 : 1;
        instance->SetData(DATA_LURA_WARDENS, 1 << number);
        if (Creature* gate = ObjectAccessor::GetCreature(*me, _gates[number]))
            gate->DespawnOrUnsummon(1s);

        // Time to rest and drink for a group with humans.
        if (instance->GetData(DATA_LURA_WARDENS) == AllLuraWardens)
            Prepare(HasHuman(me->GetMap()) ? 15s : 3s);
    }

    void SetShroud(bool apply)
    {
        if (apply)
        {
            DoCastSelf(SPELL_DARKENED_SHROUD, true);
            me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
        }
        else
        {
            me->RemoveAurasDueToSpell(SPELL_DARKENED_SHROUD);
            me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
        }
    }

    // One portal the first time, two the second time, a Greater Rift Warden at each of them.
    void OpenPortals()
    {
        ++_stage;
        _wardens = 0;
        for (std::size_t i = 0; i < _stage && i < std::size(PortalPositions); ++i)
        {
            Creature* portal = me->SummonCreature(NPC_VOID_PORTAL, PortalPositions[i], TEMPSUMMON_MANUAL_DESPAWN);
            if (!portal)
                continue;

            MakePicture(portal);
            portal->CastSpell(portal, SPELL_PORTAL_VISUAL, true);
            _portals.push_back(portal->GetGUID());

            if (Creature* warden = me->SummonCreature(NPC_GREATER_RIFT_WARDEN, PlaceAround(me, PortalPositions[i], 4.0f,
                PortalPositions[i].GetOrientation()), TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10 * IN_MILLISECONDS))
            {
                ++_wardens;
                portal->CastSpell(warden, SPELL_VOID_BOUND, true);
            }
        }

        // Without a warden nothing would ever end the shroud.
        if (!_wardens)
            ClosePortals();
    }

    void SummonVoids()
    {
        std::size_t living = 0;
        for (ObjectGuid const& guid : summons)
            if (Creature const* summon = ObjectAccessor::GetCreature(*me, guid))
                living += summon->GetEntry() == NPC_WANING_VOID && summon->IsAlive();

        for (ObjectGuid const& guid : _portals)
            if (Creature* portal = ObjectAccessor::GetCreature(*me, guid))
                for (uint8 i = HasHuman(me->GetMap()) ? 2 : 1; i > 0 && living < MaxVoids; --i, ++living)
                    me->SummonCreature(NPC_WANING_VOID, PlaceAround(portal, portal->GetPosition(), 3.0f,
                        frand(0.0f, 2.0f * float(M_PI))), TEMPSUMMON_CORPSE_TIMED_DESPAWN, 3 * IN_MILLISECONDS);
    }

    void ClosePortals()
    {
        events.CancelEvent(EVENT_WANING_VOIDS);
        DCLegionFight::SayIfText(ObjectAccessor::GetCreature(*me, _walker), SAY_WALKER_SIPHON);

        Creature* alleria = ObjectAccessor::GetCreature(*me, _alleria);
        for (ObjectGuid const& guid : _portals)
            if (Creature* portal = ObjectAccessor::GetCreature(*me, guid))
            {
                if (alleria && !alleria->HasUnitState(UNIT_STATE_CASTING))
                    alleria->CastSpell(portal, SPELL_VOID_SEVER, false);
                portal->DespawnOrUnsummon(4s);
            }

        _portals.clear();
        events.ScheduleEvent(EVENT_DARK_TORRENT, 4s);
    }

    void Backlash()
    {
        SetShroud(false);
        me->InterruptNonMeleeSpells(true);
        me->RemoveAurasDueToSpell(SPELL_NAARUS_LAMENT);
        me->RemoveAurasDueToSpell(SPELL_GROWING_DARKNESS);
        AddTimedAura(me, me, SPELL_BACKLASH, int32(BacklashTime.count()));
        DCLegionFight::SayIfText(ObjectAccessor::GetCreature(*me, _alleria), SAY_ALLERIA_LOOK_OUT, nullptr, 10s);
        events.ScheduleEvent(EVENT_BACKLASH_ENDS, BacklashTime);
    }

    void NextStage()
    {
        if (_stage < 2)
        {
            events.ScheduleEvent(EVENT_CALL_TO_THE_VOID, 1500ms);
            return;
        }

        events.ScheduleEvent(EVENT_LAMENT, 2s);
        events.ScheduleEvent(EVENT_UMBRAL_CADENCE, 13s);
        if (GetDifficulty() == DUNGEON_DIFFICULTY_EPIC)
            events.ScheduleEvent(EVENT_GRAND_SHIFT, 19s);
    }

    std::size_t _stage = 0;
    uint8 _wardens = 0;
    std::vector<ObjectGuid> _portals;
    ObjectGuid _gates[std::size(GatePositions)];
    ObjectGuid _alleria;
    ObjectGuid _walker;
};

// 125860 - Rift Warden before the fight
struct npc_sott_lura_rift_warden : public ScriptedAI
{
    npc_sott_lura_rift_warden(Creature* creature) : ScriptedAI(creature), _summons(creature) { }

    void Reset() override
    {
        _events.Reset();
        _summons.DespawnAll();
        DoCastSelf(SPELL_VOID_CHANNELING, true);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        me->InterruptNonMeleeSpells(true);
        _events.ScheduleEvent(EVENT_STYGIAN_BLAST, 5s, 8s);
        _events.ScheduleEvent(EVENT_DARKENED_REMNANT, 8s, 10s);
        _events.ScheduleEvent(EVENT_VOIDLINGS, 10s, 12s);
    }

    void JustSummoned(Creature* summon) override
    {
        _summons.Summon(summon);
        DoZoneInCombat(summon);
    }

    void SummonedCreatureDespawn(Creature* summon) override
    {
        _summons.Despawn(summon);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _summons.DespawnAll();
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (uint32 const eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_STYGIAN_BLAST:
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 40.0f, true, false))
                        DoCast(target, SPELL_STYGIAN_BLAST);
                    _events.Repeat(12s, 16s);
                    break;
                case EVENT_DARKENED_REMNANT:
                    DoCastAOE(SPELL_DARKENED_REMNANT);
                    _events.Repeat(15s, 17s);
                    break;
                case EVENT_VOIDLINGS:
                    if (_summons.size() < 4)
                        for (uint8 i = 0; i < 2; ++i)
                            me->SummonCreature(NPC_LASHING_VOIDLING, PlaceAround(me, me->GetHomePosition(), 5.0f,
                                frand(0.0f, 2.0f * float(M_PI))), TEMPSUMMON_CORPSE_TIMED_DESPAWN,
                                3 * IN_MILLISECONDS);
                    _events.Repeat(12s);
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
    EventMap _events;
    SummonList _summons;
};

// 124745 - Greater Rift Warden: his death lets Alleria close the portal.
struct npc_sott_greater_rift_warden : public ScriptedAI
{
    npc_sott_greater_rift_warden(Creature* creature) : ScriptedAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _events.ScheduleEvent(EVENT_SORROW_SHOCK, 5s, 8s);
        _events.ScheduleEvent(EVENT_FRAGMENT_OF_DESPAIR, 8s, 10s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        scheduler.Update(diff);
        _events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (uint32 const eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_SORROW_SHOCK:
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 40.0f, true))
                        DoCast(target, SPELL_SORROW_SHOCK);
                    _events.Repeat(10s, 12s);
                    break;
                case EVENT_FRAGMENT_OF_DESPAIR:
                    ThrowFragment();
                    _events.Repeat(18s, 22s);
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
    void ThrowFragment()
    {
        Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 40.0f, true);
        if (!target)
            return;

        DoCastAOE(SPELL_FRAGMENT_OF_DESPAIR);
        Position const place = target->GetPosition();
        if (Creature* marker = me->SummonCreature(NPC_DESPAIR_MARKER, place, TEMPSUMMON_TIMED_DESPAWN, 5000))
        {
            MakePicture(marker);
            marker->CastSpell(marker, SPELL_DESPAIR_MARKER, true);
        }

        scheduler.Schedule(4500ms, [this, place](TaskContext const& /*context*/)
        {
            bool caught = false;
            for (Player* player : DCLegionFight::LivingPlayers(me->GetMap()))
                caught |= player->GetExactDist(&place) <= FragmentRadius;

            if (caught || HasHuman(me->GetMap()))
                me->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(),
                    caught ? SPELL_FRAGMENT_OF_DESPAIR_HIT : SPELL_ERUPTING_DESPAIR, true);
        });
    }

    EventMap _events;
};

// 123054 - Remnant of Anguish: what a Waning Void leaves behind.
struct npc_sott_remnant_of_anguish : public ScriptedAI
{
    npc_sott_remnant_of_anguish(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        DCLegionFight::SetUntouchable(me);
    }

    void AttackStart(Unit* /*who*/) override { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_REMNANT_OF_ANGUISH, true);
        scheduler.Schedule(1500ms, [this](TaskContext context)
        {
            if (!_jumping)
                Hurt(context.GetRepeatCounter() % 3 == 0);
            context.Repeat(1s);
        });
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_GRAND_SHIFT || _jumping)
            return;

        std::vector<Player*> const players = DCLegionFight::LivingPlayersNear(me, RoomRadius);
        if (players.empty())
            return;

        _jumping = true;
        me->RemoveAurasDueToSpell(SPELL_REMNANT_OF_ANGUISH);
        Position const place = players[urand(0, uint32(players.size() - 1))]->GetPosition();
        me->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), SPELL_REMNANT_OF_ANGUISH_JUMP,
            true);

        scheduler.Schedule(2s, [this, place](TaskContext const& /*context*/)
        {
            _jumping = false;
            me->NearTeleportTo(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), me->GetOrientation());
            DoCastSelf(SPELL_REMNANT_OF_ANGUISH, true);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }

private:
    void Hurt(bool alsoBots)
    {
        for (Player* player : DCLegionFight::LivingPlayersNear(me, RemnantRadius))
            if (alsoBots || !DCLegionFight::IsBot(player))
                AddTimedAura(me, player, SPELL_REMNANT_OF_ANGUISH_DAMAGE, 1100);
    }

    bool _jumping = false;
};
}

using namespace SeatOfTheTriumvirate;
using namespace SeatOfTheTriumvirate::Lura;

void AddSC_boss_lura_dc()
{
    RegisterSOTTCreatureAI(boss_lura);
    RegisterSOTTCreatureAI(npc_sott_lura_rift_warden);
    RegisterSOTTCreatureAI(npc_sott_greater_rift_warden);
    RegisterSOTTCreatureAI(npc_sott_remnant_of_anguish);
}
