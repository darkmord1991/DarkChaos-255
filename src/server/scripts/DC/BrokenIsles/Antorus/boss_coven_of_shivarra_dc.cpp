/*
 * Antorus, the Burning Throne - The Coven of Shivarra: Asara, Noura, Diima
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/AntorusTheBurningThrone/boss_coven_shivarres.cpp at
 * 9fa16d1ff). LegionCore is GPL-2.0-or-later.
 *
 *   boss_antorus_coven                 creature 128311 (nobody sees it; it runs the fight)
 *   npc_antorus_shivarra               creature 122467, 122468, 122469 (Asara has the loot and the credit)
 *   npc_antorus_titan_torment          creature 123503, 124164, 124166, 125837
 *   spell_antorus_chilled_blood        spell 245586
 *   spell_antorus_blow                 spell 244899
 *   spell_antorus_look                 spell 253588
 *   spell_antorus_spare_8              spell 253538
 *
 * Two of them fight, the third torments the soul of a titan at the edge of the room for 90 seconds, twice in a row;
 * then she comes back and the next one goes. What the titan suffers comes over the raid at the end of each of these
 * times. The three have one pool of health; two who stand near each other hardly take damage.
 *
 * DC deltas vs LegionCore:
 *   * The council does what the sisters do, so their timers stop with them and no spell needs a second creature.
 *   * Bots do not pull two sisters apart. In a raid that is mostly bots the pact takes only a fifth of the damage.
 *   * Of the torments a player is hit once per tick, however many lines, visages or storms reach them. The visages of
 *     Norgannon hit within 4 yards, so killing one opens a way.
 *   * Bots standing close to each other do not draw Golganneth's Fury on a player.
 *   * In a raid that is mostly bots the torments go by themselves after 50 seconds.
 *   * The Mythic form (Thu'raya, the fourth sister, with the Cosmic Glare) is not ported.
 */

#include "SpellAuraEffects.h"
#include "antorus_dc.h"

using namespace Antorus;
using namespace DCAntorus;

namespace
{
enum CovenSpells
{
    SPELL_SENSE_OF_DREAD        = 258018,
    SPELL_TORMENT_OF_GOLGANNETH = 249793,       // look
    SPELL_TORMENT_OF_KHAZGOROTH = 250333,       // look
    SPELL_TORMENT_OF_NORGANNON  = 250334,       // look
    SPELL_TORMENT_OF_AMANTHUL   = 250335,       // look

    // Asara
    SPELL_TOUCH_OF_DARKNESS     = 245303,
    SPELL_SHADOW_BLADES         = 246329,
    SPELL_SHADOW_BLADE_LOOK     = 258932,       // look
    SPELL_SHADOW_BLADE          = 246374,
    SPELL_STORM_OF_DARKNESS_CAST = 252861,      // look
    SPELL_STORM_OF_DARKNESS_LOOK = 254574,      // look
    SPELL_STORM_OF_DARKNESS_SAFE = 255232,      // look
    SPELL_STORM_OF_DARKNESS     = 253020,

    // Noura
    SPELL_FIERY_STRIKE          = 244899,
    SPELL_WHIRLING_SABER        = 245627,
    SPELL_WHIRLING_SABER_LOOK   = 245630,       // look
    SPELL_WHIRLING_SABER_DAMAGE = 245634,
    SPELL_FULMINATING_PULSE     = 253520,
    SPELL_FULMINATING_BURST     = 253588,

    // Diima
    SPELL_FLASHFREEZE           = 245518,
    SPELL_CHILLED_BLOOD         = 245586,
    SPELL_CHILLED_BLOOD_FROZEN  = 256356,
    SPELL_ORB_OF_FROST          = 253650,       // look
    SPELL_ORB_OF_FROST_DAMAGE   = 253690,
    SPELL_ORB_OF_FROST_SLOW     = 253697,

    // The souls of the titans
    SPELL_MACHINATIONS          = 250095,       // look
    SPELL_MACHINATIONS_DAMAGE   = 250097,
    SPELL_FURY_CHANNEL          = 246739,       // look
    SPELL_FURY_OF_GOLGANNETH    = 246770,
    SPELL_FLAMES_CHANNEL        = 245671,       // look
    SPELL_FLAMES_OF_KHAZGOROTH  = 245674,
    SPELL_SPECTRAL_ARMY_LOOK    = 245910,       // look
    SPELL_SPECTRAL_ARMY         = 245921
};

enum CovenTexts
{
    SAY_ASARA_STORM             = 0,
    SAY_NOURA_AGGRO             = 0,
    SAY_NOURA_SABER             = 1,
    SAY_DIIMA_ORB               = 0
};

// Events of a sister have her place in Sisters + 1 as their group.
enum CovenEvents
{
    EVENT_SECOND                = 1,
    EVENT_SENSE_OF_DREAD,
    EVENT_LEAP,
    EVENT_TORMENT_BEGINS,
    EVENT_TORMENT_ENDS,
    EVENT_RETURN,
    EVENT_FURY,
    EVENT_FLAMES,
    EVENT_ARMY,

    EVENT_SHADOW_BLADES,
    EVENT_STORM_OF_DARKNESS,
    EVENT_FIERY_STRIKE,
    EVENT_WHIRLING_SABER,
    EVENT_FULMINATING_PULSE,
    EVENT_FLASHFREEZE,
    EVENT_CHILLED_BLOOD,
    EVENT_ORB_OF_FROST
};

enum CovenActions
{
    ACTION_LEAVE                = ACTION_1,
    ACTION_RETURN               = ACTION_2
};

enum SisterIndex : uint8
{
    ASARA,
    NOURA,
    DIIMA
};

enum TitanIndex : uint8
{
    KHAZGOROTH,
    NORGANNON,
    GOLGANNETH,
    AMANTHUL,
    MaxTitans
};

float const RoomRadius          = 50.0f;
float const PactRadius          = 20.0f;

Position const RoomCenter       = { -12634.50f, -2819.86f, 2475.45f, 0.0f };

struct SisterInfo
{
    uint32 data;
    uint32 entry;
    Position place;
};

SisterInfo const Sisters[3] =
{
    { DATA_ASARA, NPC_ASARA, { -12626.50f, -2811.43f, 2475.55f, 3.88f } },
    { DATA_NOURA, NPC_NOURA, { -12644.20f, -2819.47f, 2475.56f, 6.19f } },
    { DATA_DIIMA, NPC_DIIMA, { -12626.40f, -2827.51f, 2475.55f, 2.35f } }
};

struct TitanInfo
{
    uint32 torment;
    uint32 entry;
    Position place;                             // of the sister who torments him
    char const* warning;
    std::vector<Position> places;               // of what comes out of it
};

TitanInfo const Titans[MaxTitans] =
{
    { SPELL_TORMENT_OF_KHAZGOROTH, NPC_TORMENT_OF_KHAZGOROTH, { -12663.24f, -2791.05f, 2480.80f, 2.36f },
        "Flames of Khaz'goroth! Stay out of the lines of fire and destroy the torments.",
        {
            { -12676.90f, -2820.13f, 2476.93f, 0.00f }, { -12656.80f, -2842.03f, 2475.54f, 0.80f },
            { -12634.30f, -2859.33f, 2476.88f, 1.57f }, { -12612.00f, -2842.17f, 2475.54f, 2.31f },
            { -12586.80f, -2819.73f, 2476.91f, 3.13f }, { -12612.10f, -2797.80f, 2475.54f, 3.95f },
            { -12634.90f, -2781.53f, 2476.91f, 4.72f }, { -12656.60f, -2797.45f, 2475.54f, 5.48f }
        } },
    { SPELL_TORMENT_OF_NORGANNON, NPC_TORMENT_OF_NORGANNON, { -12605.61f, -2791.02f, 2480.80f, 0.73f },
        "The Spectral Army of Norgannon marches! Strike down a visage to make a way through.",
        {
            { -12623.60f, -2780.66f, 2476.10f, 4.70f }, { -12673.60f, -2829.97f, 2476.13f, 6.22f },
            { -12644.80f, -2780.80f, 2476.10f, 4.70f }, { -12672.80f, -2819.89f, 2476.12f, 6.22f },
            { -12593.70f, -2809.54f, 2476.12f, 3.12f }, { -12634.30f, -2781.25f, 2476.10f, 4.70f },
            { -12594.20f, -2819.78f, 2476.11f, 3.12f }, { -12592.70f, -2800.43f, 2476.11f, 3.12f },
            { -12634.70f, -2858.38f, 2476.08f, 1.56f }, { -12614.10f, -2859.72f, 2476.07f, 1.56f },
            { -12592.70f, -2840.41f, 2476.11f, 3.12f }, { -12673.50f, -2839.49f, 2476.13f, 6.22f },
            { -12654.70f, -2860.16f, 2476.11f, 1.56f }, { -12654.90f, -2779.80f, 2476.10f, 4.70f },
            { -12593.70f, -2830.61f, 2476.12f, 3.12f }, { -12673.50f, -2799.74f, 2476.12f, 6.22f },
            { -12645.10f, -2859.03f, 2476.10f, 1.56f }, { -12614.00f, -2779.59f, 2476.10f, 4.70f },
            { -12672.90f, -2809.39f, 2476.12f, 6.22f }, { -12624.00f, -2858.77f, 2476.07f, 1.56f }
        } },
    { SPELL_TORMENT_OF_GOLGANNETH, NPC_TORMENT_OF_GOLGANNETH, { -12605.71f, -2848.49f, 2480.80f, 5.46f },
        "Fury of Golganneth! Keep apart from each other and destroy the torments.",
        {
            { -12634.49f, -2780.56f, 2475.22f, 4.71f }, { -12676.59f, -2820.14f, 2475.34f, 0.01f },
            { -12634.44f, -2860.37f, 2475.22f, 1.57f }, { -12590.45f, -2820.04f, 2475.17f, 3.14f }
        } },
    { SPELL_TORMENT_OF_AMANTHUL, NPC_TORMENT_OF_AMANTHUL, { -12662.43f, -2847.72f, 2480.80f, 3.88f },
        "Machinations of Aman'Thul! Destroy the torments before they end their cast.",
        {
            { -12667.20f, -2834.27f, 2475.08f, 0.42f }, { -12649.50f, -2787.94f, 2475.15f, 5.16f },
            { -12602.60f, -2804.43f, 2475.37f, 3.58f }, { -12618.80f, -2851.78f, 2475.34f, 2.01f }
        } }
};
}

// 128311
struct boss_antorus_coven : public AntorusCouncilAI
{
    boss_antorus_coven(Creature* creature) :
        AntorusCouncilAI(creature, DATA_COVEN, RoomCenter, RoomRadius,
        {
            { NPC_ASARA, Sisters[ASARA].place }, { NPC_NOURA, Sisters[NOURA].place },
            { NPC_DIIMA, Sisters[DIIMA].place }
        }) { }

    void Reset() override
    {
        AntorusCouncilAI::Reset();
        _away = DIIMA;
        _isSecond = false;
        _dread = 0;
        _titan = MaxTitans;
        _titansLeft.clear();
        _orbs.clear();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_SECOND:
                EverySecond();
                events.Repeat(1s);
                break;
            case EVENT_SENSE_OF_DREAD:
                // Harder every ten seconds until the next torment is over.
                for (Player* player : Fighters())
                    StrikeWith(me, player, SPELL_SENSE_OF_DREAD, 1.0f + std::min<uint32>(_dread++ / 3, 9));
                events.Repeat(3s);
                break;
            case EVENT_LEAP:
                Leap();
                break;
            case EVENT_TORMENT_BEGINS:
                if (Creature* sister = Sister(_away))
                    sister->CastSpell(sister, Titans[_titan].torment, false);
                break;
            case EVENT_TORMENT_ENDS:
                EndTorment();
                break;
            case EVENT_RETURN:
                Return();
                break;
            case EVENT_FURY:
                Fury();
                events.Repeat(1500ms);
                break;
            case EVENT_FLAMES:
                Flames();
                events.Repeat(1s);
                break;
            case EVENT_ARMY:
                March();
                events.Repeat(500ms);
                break;
            default:
                ExecuteSister(eventId);
                break;
        }
    }

protected:
    void HasBegun() override
    {
        if (Creature* noura = Sister(NOURA))
            DCPandaria::SayIfText(noura, SAY_NOURA_AGGRO);
        events.ScheduleEvent(EVENT_SECOND, 1s);
        events.ScheduleEvent(EVENT_SENSE_OF_DREAD, 10s);
        ScheduleSister(ASARA);
        ScheduleSister(NOURA);
        _away = DIIMA;
        Leave();
    }

    void CleanUp() override
    {
        for (uint32 aura : { SPELL_FIERY_STRIKE, SPELL_FULMINATING_PULSE, SPELL_FLASHFREEZE, SPELL_CHILLED_BLOOD,
            SPELL_CHILLED_BLOOD_FROZEN, SPELL_ORB_OF_FROST_SLOW, SPELL_MACHINATIONS_DAMAGE })
            RemoveAuraFromPlayers(me, aura);
    }

private:
    Creature* Sister(uint8 index) const { return FindCreature(instance, Sisters[index].data); }

    void ScheduleSister(uint8 index)
    {
        uint32 const group = index + 1;
        switch (index)
        {
            case ASARA:
                events.ScheduleEvent(EVENT_SHADOW_BLADES, 12s, group);
                if (IsHeroic())
                    events.ScheduleEvent(EVENT_STORM_OF_DARKNESS, 29s, group);
                break;
            case NOURA:
                events.ScheduleEvent(EVENT_WHIRLING_SABER, 8500ms, group);
                events.ScheduleEvent(EVENT_FIERY_STRIKE, 11s, group);
                if (IsHeroic())
                    events.ScheduleEvent(EVENT_FULMINATING_PULSE, 20500ms, group);
                break;
            default:
                events.ScheduleEvent(EVENT_CHILLED_BLOOD, 7s, group);
                events.ScheduleEvent(EVENT_FLASHFREEZE, 11s, group);
                if (IsHeroic())
                    events.ScheduleEvent(EVENT_ORB_OF_FROST, 30s, group);
                break;
        }
    }

    // What a sister does; it waits for the end of her last cast.
    void ExecuteSister(uint32 eventId)
    {
        uint8 const index = eventId <= EVENT_STORM_OF_DARKNESS ? ASARA
            : eventId <= EVENT_FULMINATING_PULSE ? NOURA : DIIMA;
        Creature* sister = Sister(index);
        if (!sister || !sister->IsAlive())
            return;

        if (sister->HasUnitState(UNIT_STATE_CASTING) && !sister->GetCurrentSpell(CURRENT_AUTOREPEAT_SPELL)
            && index != ASARA)
        {
            events.Repeat(1s);
            return;
        }

        switch (eventId)
        {
            case EVENT_SHADOW_BLADES:
                sister->InterruptNonMeleeSpells(false);
                ShadowBlades(sister);
                events.Repeat(28s);
                break;
            case EVENT_STORM_OF_DARKNESS:
                sister->InterruptNonMeleeSpells(false);
                DCPandaria::SayIfText(sister, SAY_ASARA_STORM);
                sister->CastSpell(sister, SPELL_STORM_OF_DARKNESS_CAST, false);
                scheduler.Schedule(3s, [this](TaskContext /*context*/) { StormOfDarkness(); });
                events.Repeat(59s);
                break;
            case EVENT_FIERY_STRIKE:
                if (sister->GetVictim() && sister->IsWithinMeleeRange(sister->GetVictim()))
                {
                    FaceNow(sister, sister->GetVictim());
                    sister->CastSpell(sister->GetVictim(), SPELL_FIERY_STRIKE, false);
                    events.Repeat(11s);
                }
                else
                    events.Repeat(1s);
                break;
            case EVENT_WHIRLING_SABER:
                DCPandaria::SayIfText(sister, SAY_NOURA_SABER);
                WhirlingSaber(sister);
                events.Repeat(35s, 37s);
                break;
            case EVENT_FULMINATING_PULSE:
                for (Player* player : PickVictims(me, RoomRadius, OnePer(me->GetMap(), 8, 1, 3)))
                    MarkThen(player, SPELL_FULMINATING_PULSE, 10200ms, [this](Player* target)
                    {
                        target->CastSpell(target, SpellFor(me, SPELL_FULMINATING_BURST), true);
                        for (Player* victim : GetFighters(me->GetMap(), target->GetPosition(), 6.0f))
                            StrikeSparing(me, victim, SPELL_FULMINATING_BURST, 15);
                    });
                events.Repeat(40s);
                break;
            case EVENT_FLASHFREEZE:
                if (sister->GetVictim() && sister->IsWithinDist(sister->GetVictim(), 45.0f))
                    sister->CastSpell(sister->GetVictim(), SPELL_FLASHFREEZE, false);
                events.Repeat(11s);
                break;
            case EVENT_CHILLED_BLOOD:
                for (Player* player : PickVictims(me, RoomRadius, OnePer(me->GetMap(), 5, 1, 3)))
                    sister->CastSpell(player, SPELL_CHILLED_BLOOD, true);
                events.Repeat(26s);
                break;
            case EVENT_ORB_OF_FROST:
                DCPandaria::SayIfText(sister, SAY_DIIMA_ORB);
                OrbOfFrost();
                events.Repeat(30s);
                break;
            default:
                break;
        }
    }

    void EverySecond()
    {
        if (Creature* noura = Sister(NOURA))
            if (_away != NOURA)
                RelieveTank(noura, SPELL_FIERY_STRIKE, 3, RoomRadius);
        if (Creature* diima = Sister(DIIMA))
            if (_away != DIIMA)
                RelieveTank(diima, SPELL_FLASHFREEZE, 4, RoomRadius);
        // Nobody left on their lists, but the raid is alive.
        for (uint8 i = ASARA; i <= DIIMA; ++i)
            if (Creature* sister = Sister(i))
                if (i != _away && sister->IsAlive() && !sister->IsInCombat())
                    DoZoneInCombat(sister, 2.0f * RoomRadius);

        for (OrbInfo const& orb : _orbs)
            if (Creature* mark = me->GetMap()->GetCreature(orb.mark))
                for (Player* player : GetFighters(me->GetMap(), mark->GetPosition(), 30.0f))
                    if (Aura* aura = HoldAura(me, player, SPELL_ORB_OF_FROST_SLOW, 1500ms))
                        if (AuraEffect* effect = aura->GetEffect(EFFECT_0))
                            effect->ChangeAmount(-int32(85.0f * (1.0f - player->GetExactDist2d(mark) / 40.0f)));
        std::erase_if(_orbs, [this](OrbInfo const& orb) { return orb.end <= _fightTime; });
    }

    // One of them leaves the fight for two torments.
    void Leave()
    {
        _isSecond = false;
        events.CancelEventGroup(_away + 1);
        if (Creature* sister = Sister(_away))
            SendAction(sister, ACTION_LEAVE);
        events.ScheduleEvent(EVENT_LEAP, 3s);
    }

    void Leap()
    {
        if (_titansLeft.empty())
            _titansLeft = { KHAZGOROTH, NORGANNON, GOLGANNETH, AMANTHUL };
        uint8 next = _titan;
        while (next == _titan)
        {
            next = Acore::Containers::SelectRandomContainerElement(_titansLeft);
            if (_titansLeft.size() == 1)
                break;
        }
        _titan = next;
        std::erase(_titansLeft, next);

        if (Creature* sister = Sister(_away))
            sister->GetMotionMaster()->MoveJump(Titans[_titan].place, 25.0f, 15.0f);
        events.ScheduleEvent(EVENT_TORMENT_BEGINS, 3s);
        events.ScheduleEvent(EVENT_TORMENT_ENDS, 93s);
    }

    void EndTorment()
    {
        _dread = 0;
        if (Creature* sister = Sister(_away))
            sister->InterruptNonMeleeSpells(false);

        TitanInfo const& titan = Titans[_titan];
        me->TextEmote(titan.warning, nullptr, true);
        Milliseconds const time = IsMostlyBots(me->GetMap()) ? 50s : 90s;
        for (Position const& place : titan.places)
            me->SummonCreature(titan.entry, place, TEMPSUMMON_TIMED_DESPAWN, uint32(time.count()));

        switch (_titan)
        {
            case KHAZGOROTH:
                events.RescheduleEvent(EVENT_FLAMES, 3600ms);
                break;
            case NORGANNON:
                events.RescheduleEvent(EVENT_ARMY, 3s);
                break;
            case GOLGANNETH:
                events.RescheduleEvent(EVENT_FURY, 4s);
                break;
            default:
                break;
        }

        if (_isSecond)
            events.ScheduleEvent(EVENT_RETURN, 2s);
        else
        {
            _isSecond = true;
            events.ScheduleEvent(EVENT_LEAP, 3s);
        }
    }

    // Back into the fight; the next one goes.
    void Return()
    {
        if (Creature* sister = Sister(_away))
            SendAction(sister, ACTION_RETURN);
        ScheduleSister(_away);
        _away = (_away + 2) % 3;                // Diima, Noura, Asara
        Leave();
    }

    // Three blades fly straight over the room; whoever they meet is hit once by each.
    void ShadowBlades(Creature* asara)
    {
        std::vector<Player*> const targets = PickVictims(me, RoomRadius, 1);
        if (targets.empty())
            return;

        float const angle = asara->GetAngle(targets.front());
        FaceNow(asara, angle);
        asara->CastSpell(asara, SPELL_SHADOW_BLADES, true);
        for (int8 i = -1; i <= 1; ++i)
        {
            Position const start = PointFrom(asara->GetPosition(), 2.0f, angle + 0.15f * i);
            SendWave(start, { 80.0f, 8.0f, 3s, 2.5f, 0.0f, SPELL_SHADOW_BLADE_LOOK },
                [this](Player* player, Position const& place)
            {
                StrikeSparing(me, player, SPELL_SHADOW_BLADE, 12);
                if (player->IsAlive())
                    PushFrom(place, player, 10.0f, 9.6f);
            });
        }
    }

    // Heroic: darkness everywhere for 15 seconds but in six places.
    void StormOfDarkness()
    {
        std::vector<Position> places;
        for (uint8 tries = 0; tries < 60 && places.size() < 6; ++tries)
        {
            Position const place = PointFrom(RoomCenter, frand(10.0f, 36.0f), RandomAngle());
            if (std::none_of(places.begin(), places.end(),
                [&place](Position const& other) { return other.GetExactDist2d(&place) < 12.0f; }))
                places.push_back(place);
        }

        PlaceMark(me, RoomCenter, 15s, SPELL_STORM_OF_DARKNESS_LOOK);
        for (Position const& place : places)
            PlaceMark(me, place, 15s, SPELL_STORM_OF_DARKNESS_SAFE);

        for (uint8 i = 2; i < 15; ++i)
            scheduler.Schedule(Seconds(i), [this, places](TaskContext /*context*/)
            {
                for (Player* player : Fighters())
                    if (std::none_of(places.begin(), places.end(),
                        [player](Position const& place) { return player->IsWithinDist2d(&place, 8.5f); }))
                        StrikeFor(me, player, SPELL_STORM_OF_DARKNESS,
                            SpareBot(player, ValueOf(me, SPELL_STORM_OF_DARKNESS, EFFECT_1), 3));
            });
    }

    // A saber thrown to somebody's place, from where it turns its slow way back to Noura.
    void WhirlingSaber(Creature* noura)
    {
        std::vector<Player*> const targets = PickVictims(me, RoomRadius, 1);
        if (targets.empty())
            return;

        Position const place = targets.front()->GetPosition();
        noura->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), SPELL_WHIRLING_SABER, false);
        scheduler.Schedule(3s, [this, place](TaskContext /*context*/)
        {
            Creature* saber = AddZone(place, 5.0f, 30s, SPELL_WHIRLING_SABER_LOOK, SPELL_WHIRLING_SABER_DAMAGE, 6);
            if (!saber)
                return;

            saber->SetSpeed(MOVE_RUN, 1.5f / baseMoveSpeed[MOVE_RUN], true);
            Pulse(saber, 800ms, [guid = instance->GetGuidData(DATA_NOURA)](Unit* unit)
            {
                Creature* owner = unit->GetMap()->GetCreature(guid);
                if (!owner || unit->GetExactDist2d(owner) < 6.0f)
                {
                    unit->ToCreature()->DespawnOrUnsummon();
                    return false;
                }

                unit->GetMotionMaster()->MovePoint(1, owner->GetPosition());
                return true;
            });
        });
    }

    void OrbOfFrost()
    {
        std::vector<Player*> const targets = PickVictims(me, RoomRadius, 1);
        if (targets.empty())
            return;

        for (Player* player : Fighters())
            StrikeWith(me, player, SPELL_ORB_OF_FROST_DAMAGE);
        if (Creature* orb = PlaceMark(me, targets.front()->GetPosition(), 20s, SPELL_ORB_OF_FROST))
            _orbs.push_back({ orb->GetGUID(), _fightTime + 20 * IN_MILLISECONDS });
    }

    std::vector<Creature*> Torments(uint32 entry)
    {
        std::vector<Creature*> torments;
        ForEachSummon(entry, [&torments](Creature* creature)
        {
            if (creature->IsAlive())
                torments.push_back(creature);
        });
        return torments;
    }

    // Lightning between those who stand within two yards of each other, one bolt for each torment that is left.
    void Fury()
    {
        std::size_t const count = Torments(NPC_TORMENT_OF_GOLGANNETH).size();
        if (!count)
        {
            events.CancelEvent(EVENT_FURY);
            return;
        }

        std::vector<Player*> const fighters = Fighters();
        for (Player* player : fighters)
        {
            if (std::none_of(fighters.begin(), fighters.end(), [player](Player* other)
                {
                    return other != player && other->IsAlive() && (IsBot(player) || !IsBot(other))
                        && player->GetExactDist2d(other) < 2.0f;
                }))
                continue;

            StrikeSparing(me, player, SPELL_FURY_OF_GOLGANNETH, 3, float(count));
        }
    }

    void Flames()
    {
        std::vector<Position> lines;
        for (Creature* torment : Torments(NPC_TORMENT_OF_KHAZGOROTH))
            lines.push_back(torment->GetHomePosition());

        for (Player* player : Fighters())
            if (std::any_of(lines.begin(), lines.end(), [player](Position const& line)
                {
                    return player->GetExactDist2d(&line) < 42.5f
                        && DistanceToRay(line, line.GetOrientation(), player->GetPosition()) < 4.0f;
                }))
                // The data has lost its damage.
                StrikeFor(me, player, SPELL_FLAMES_OF_KHAZGOROTH, SpareBot(player,
                    FromLegion(IsHeroic() ? 3005000.0f : 2145000.0f), 4));
    }

    void March()
    {
        GuidVector visages;
        for (Creature* torment : Torments(NPC_TORMENT_OF_NORGANNON))
            visages.push_back(torment->GetGUID());

        for (Player* player : Fighters())
            if (IsNearAny(player, visages, 4.0f - player->GetCombatReach()))
                StrikeSparing(me, player, SPELL_SPECTRAL_ARMY, 2);
    }

    struct OrbInfo
    {
        ObjectGuid mark;
        uint32 end;
    };

    std::vector<OrbInfo> _orbs;
    std::vector<uint8> _titansLeft;
    uint32 _dread = 0;
    uint8 _away = DIIMA;
    uint8 _titan = MaxTitans;
    bool _isSecond = false;
};

// 122467 - Asara, 122468 - Noura, 122469 - Diima
struct npc_antorus_shivarra : public AntorusMemberAI
{
    npc_antorus_shivarra(Creature* creature) : AntorusMemberAI(creature) { }

    void AttackStart(Unit* who) override
    {
        // Asara throws darkness from where she stands.
        if (me->GetEntry() == NPC_ASARA)
            AttackStartCaster(who, 25.0f);
        else
            AntorusMemberAI::AttackStart(who);
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_LEAVE)
        {
            me->InterruptNonMeleeSpells(false);
            me->SetReactState(REACT_PASSIVE);
            me->AttackStop();
            me->RemoveAurasByType(SPELL_AURA_PERIODIC_DAMAGE);
            me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
            me->SetImmuneToAll(true, true);
            me->GetMotionMaster()->Clear();
            _isAway = true;
        }
        else if (action == ACTION_RETURN)
        {
            me->InterruptNonMeleeSpells(false);
            me->GetMotionMaster()->MoveJump(RoomCenter, 25.0f, 15.0f);
            scheduler.Schedule(3s, [this](TaskContext /*context*/)
            {
                _isAway = false;
                me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                me->SetImmuneToAll(false);
                me->SetReactState(REACT_AGGRESSIVE);
                DoZoneInCombat(me, 2.0f * RoomRadius);
            });
        }
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/) override
    {
        // The pact: two of them beside each other protect one another.
        for (SisterInfo const& info : Sisters)
            if (Creature* sister = FindCreature(instance, info.data))
                if (sister != me && sister->IsAlive() && !sister->IsImmuneToPC()
                    && me->IsWithinDist2d(sister, PactRadius))
                {
                    damage = IsMostlyBots(me->GetMap()) ? damage * 4 / 5 : damage / 100;
                    break;
                }

        ShareWith(damage, { DATA_ASARA, DATA_NOURA, DATA_DIIMA });
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
        if (_isAway || !UpdateVictim() || me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (me->GetEntry() != NPC_ASARA)
            DoMeleeAttackIfReady();
        else if (me->isAttackReady())
        {
            me->resetAttackTimer();
            DoCastVictim(SPELL_TOUCH_OF_DARKNESS);
        }
    }

private:
    bool _isAway = false;
};

// 123503 - Torment of Norgannon, 124164 - Torment of Golganneth, 124166 - Torment of Khaz'goroth,
// 125837 - Torment of Aman'Thul. What they do to the raid is done by the council.
struct npc_antorus_titan_torment : public AntorusAddAI
{
    npc_antorus_titan_torment(Creature* creature) : AntorusAddAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatMovement(false);
        MakeSteadfast(me);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoZoneInCombat(me, 2.0f * RoomRadius);
        switch (me->GetEntry())
        {
            case NPC_TORMENT_OF_GOLGANNETH:
                scheduler.Schedule(100ms, [this](TaskContext /*context*/) { DoCastSelf(SPELL_FURY_CHANNEL); });
                break;
            case NPC_TORMENT_OF_KHAZGOROTH:
                scheduler.Schedule(100ms, [this](TaskContext /*context*/) { DoCastSelf(SPELL_FLAMES_CHANNEL); });
                break;
            case NPC_TORMENT_OF_AMANTHUL:
                scheduler.Schedule(100ms, [this](TaskContext context)
                {
                    DoCastSelf(SPELL_MACHINATIONS);
                    context.Repeat(25500ms);
                });
                scheduler.Schedule(25300ms, [this](TaskContext context)
                {
                    // Not killed in time: it is whole again, and time burns everybody.
                    me->SetFullHealth();
                    for (Player* player : GetFighters(me->GetMap(), RoomCenter, RoomRadius))
                        me->AddAura(SpellFor(me, SPELL_MACHINATIONS_DAMAGE), player);
                    context.Repeat(25500ms);
                });
                break;
            default:
                // A visage: three seconds out of reach, then it walks over the room.
                me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
                ShowLook(me, SPELL_SPECTRAL_ARMY_LOOK);
                me->SetSpeed(MOVE_RUN, 0.25f, true);
                scheduler.Schedule(3s, [this](TaskContext /*context*/)
                {
                    me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
                    me->GetMotionMaster()->MovePoint(1, PointFrom(me->GetPosition(), 80.0f, me->GetOrientation()));
                });
                break;
        }
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == 1)
            me->DespawnOrUnsummon(100ms);
    }

    void UpdateAI(uint32 diff) override { scheduler.Update(diff); }
};

// 245586 - Chilled Blood: whoever is not healed enough in ten seconds freezes, the longer the more is left.
class spell_antorus_chilled_blood : public AuraScript
{
    PrepareAuraScript(spell_antorus_chilled_blood);

    // The tools scale damage, not what an aura takes from healing: the row still holds Legion's number.
    void CalculateAmount(AuraEffect const* /*effect*/, int32& amount, bool& canBeRecalculated)
    {
        amount = FromLegion(float(amount));
        canBeRecalculated = false;
        _whole = amount;
    }

    void AfterRemove(AuraEffect const* effect, AuraEffectHandleModes /*mode*/)
    {
        Unit* caster = GetCaster();
        if (!caster || !caster->IsAlive() || _whole <= 0 || effect->GetAmount() <= 0
            || GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_EXPIRE)
            return;

        if (Aura* aura = caster->AddAura(SPELL_CHILLED_BLOOD_FROZEN, GetTarget()))
        {
            int32 const left = int32(12.0f * IN_MILLISECONDS * effect->GetAmount() / _whole);
            int32 const time = std::clamp<int32>(left, 1000, IsBot(GetTarget()) ? 4000 : 12000);
            aura->SetMaxDuration(time);
            aura->SetDuration(time);
        }
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_antorus_chilled_blood::CalculateAmount, EFFECT_0,
            SPELL_AURA_SCHOOL_HEAL_ABSORB);
        AfterEffectRemove += AuraEffectRemoveFn(spell_antorus_chilled_blood::AfterRemove, EFFECT_0,
            SPELL_AURA_SCHOOL_HEAL_ABSORB, AURA_EFFECT_HANDLE_REAL);
    }

    int32 _whole = 0;
};

void AddSC_boss_coven_of_shivarra_dc()
{
    RegisterAntorusCreatureAI(boss_antorus_coven);
    RegisterAntorusCreatureAI(npc_antorus_shivarra);
    RegisterAntorusCreatureAI(npc_antorus_titan_torment);
    RegisterSpellScript(spell_antorus_chilled_blood);
}
