/*
 * Antorus, the Burning Throne - Argus the Unmaker
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/AntorusTheBurningThrone/boss_argus.cpp at 9fa16d1ff).
 * LegionCore is GPL-2.0-or-later.
 *
 *   boss_antorus_argus                 creature 124828
 *   npc_antorus_constellar_designate   creature 127192
 *   npc_antorus_reorigination_module   creature 127809
 *   spell_antorus_aggramars_boon       spell 255200
 *   spell_antorus_look                 spell 252707, 256396, 257619, 251572, 251571
 *   spell_antorus_blow                 spell 248499, 258039
 *   spell_antorus_spare_20             spell 257296
 *   spell_antorus_spare_12             spell 253061
 *
 * 100-70 percent: pools and cones of Death Fog fill the platform; Golganneth gives gifts to those who gather.
 * 70-40 percent: Golganneth's storm sweeps the fog away. Souls that burst, scythes that fly through the room.
 * 40 percent: he kneels in the middle, out of reach, until seven Constellar Designates are dead. Then he kills
 * everybody. Eonar plants a tree in the middle of the platform that gives a soul its body back; from now on it also
 * raises who dies, as long as it has life of its own.
 *
 * DC deltas vs LegionCore:
 *   * Reap Soul does not leave corpses. Everybody goes on as a soul (alive for the server, at one percent of the
 *     health, without attacks and spells) and gets the body back at the tree. Bots are brought there a few seconds
 *     after it has grown, everybody else at the latest after half a minute.
 *   * Who dies in the last part of the fight does not have to walk: the tree raises them after 8 seconds. It has life
 *     for half as many of them as the raid has players, at least for 5, and withers after the last one.
 *   * The Motes of Titanic Power can be picked up by the living. In a raid that is mostly bots they fly to Khaz'goroth
 *     by themselves after a few seconds.
 *   * End of All Things has to be interrupted. In a raid that is mostly bots it breaks off after 10 of its 15 seconds.
 *   * Aggramar's Boon takes the damage off all within 8 yards of the tank with his Avatar; a fifth of it goes to the
 *     tank, not all.
 *   * The fog of a cone stays until the storm for players, 15 seconds in a raid that is mostly bots.
 *   * The players stay on the platform when he is dead. The chest appears there and not on the Vindicaar.
 *   * The Mythic form (Sargeras' Gaze, Sentence of Sargeras, Apocalypsis Modules) is not ported.
 */

#include "antorus_dc.h"
#include "SpellAuraEffects.h"

using namespace Antorus;
using namespace DCAntorus;

namespace
{
enum ArgusSpells
{
    SPELL_BERSERK               = 26662,        // stock

    SPELL_CONE_OF_DEATH         = 256457,       // look
    SPELL_DEATH_FOG_POOL        = 248290,       // look
    SPELL_DEATH_FOG             = 248167,
    SPELL_SOULBLIGHT_ORB        = 248376,       // look
    SPELL_SOULBLIGHT            = 248396,
    SPELL_TORTURED_RAGE         = 257296,
    SPELL_SWEEPING_SCYTHE       = 248499,
    SPELL_DEADLY_SCYTHE         = 258039,
    SPELL_SKY_AND_SEA           = 255594,
    SPELL_GIFT_OF_THE_SKY_MARK  = 258646,       // look
    SPELL_GIFT_OF_THE_SEA_MARK  = 258647,       // look
    SPELL_GIFT_OF_THE_SKY       = 257313,       // look
    SPELL_GIFT_OF_THE_SEA       = 257306,       // look
    SPELL_STRENGTH_OF_THE_SEA   = 253901,
    SPELL_STRENGTH_OF_THE_SKY   = 253903,

    SPELL_GOLGANNETHS_WRATH_LOOK = 255648,      // look
    SPELL_GOLGANNETHS_WRATH     = 255646,
    SPELL_VOLATILE_SOUL         = 252280,
    SPELL_BURSTING_SOUL         = 258043,
    SPELL_SOULBURST             = 250669,
    SPELL_SOULBURST_DETONATION  = 251572,
    SPELL_SOULBOMB              = 251570,
    SPELL_SOULBOMB_DETONATION   = 251571,
    SPELL_EDGE_LOOK             = 251779,       // look
    SPELL_EDGE_WARNING          = 252136,       // look
    SPELL_EDGE_OF_OBLITERATION  = 251815,
    SPELL_AVATAR_OF_AGGRAMAR    = 255199,
    SPELL_AGGRAMARS_BOON        = 255200,

    SPELL_TEMPORAL_BLAST        = 257645,
    SPELL_DISCS_OF_NORGANNON    = 252516,
    SPELL_STARBLAST             = 253061,
    SPELL_COSMIC_RAY_MARK       = 252729,       // look
    SPELL_COSMIC_RAY_LINE       = 256894,       // look: the ray before it burns; the id has none of its own
    SPELL_COSMIC_RAY            = 252707,
    SPELL_COSMIC_BEACON         = 252616,
    SPELL_COSMIC_SMASH          = 252634,
    SPELL_BLADES_OF_THE_ETERNAL = 255478,
    SPELL_SWORD_OF_THE_COSMOS   = 255496,
    SPELL_COSMIC_POWER          = 255935,
    SPELL_INEVITABILITY         = 253021,

    SPELL_REAP_SOUL             = 256542,
    SPELL_GHOST                 = 258826,
    SPELL_GHOST_LOOK            = 22650,        // stock: Ghost Visual
    SPELL_SOUL_DETONATION       = 256899,
    SPELL_EONARS_GIFT           = 257619,
    SPELL_TREE_LOOK             = 256338,       // look
    SPELL_END_OF_ALL_THINGS     = 256544,
    SPELL_EMBER_OF_RAGE_MISSILE = 257298,
    SPELL_EMBER_OF_RAGE         = 257299,
    SPELL_MODULE_LOOK           = 256389,       // look
    SPELL_REORIGINATION_PULSE   = 256396,
    SPELL_MOTE_LOOK             = 253569,       // look
    SPELL_TITANFORGING          = 257214,       // look
    SPELL_TITANFORGED           = 257215
};

enum ArgusTexts
{
    SAY_AGGRO                   = 0,
    SAY_PHASE_3                 = 3,
    SAY_REAP_SOUL               = 4,

    SAY_AMANTHUL_SKY_AND_SEA    = 1,
    SAY_AMANTHUL_PHASE_2        = 2,
    SAY_AMANTHUL_AVATAR         = 3,
    SAY_AMANTHUL_TEMPORAL_BLAST = 4,
    SAY_AMANTHUL_REAP_SOUL      = 5,

    SAY_EONAR_GIFT              = 1
};

enum ArgusEvents
{
    EVENT_SECOND                = 1,
    EVENT_SOULBLIGHT_ORB,
    EVENT_TORTURED_RAGE,
    EVENT_SWEEPING_SCYTHE,
    EVENT_SKY_AND_SEA,
    EVENT_EDGE_OF_OBLITERATION,
    EVENT_AVATAR_OF_AGGRAMAR,
    EVENT_STAR_ARSENAL,
    EVENT_EMBER_OF_RAGE,
    EVENT_REORIGINATION_MODULES,

    // Constellar Designates
    EVENT_STARBLAST,
    EVENT_COSMIC_RAY,
    EVENT_COSMIC_BEACON,
    EVENT_COSMIC_POWER
};

enum ArgusActions
{
    ACTION_COSMIC_BEACON        = ACTION_1,
    ACTION_BLADES               = ACTION_2,
    ACTION_SWORD                = ACTION_3
};

enum ArgusPhases : uint8
{
    PHASE_FOG                   = 1,
    PHASE_STORM,
    PHASE_CONSTELLARS,
    PHASE_SOULS,                                // from Reap Soul to the end of End of All Things
    PHASE_END
};

uint32 const DATA_DESIGNATE     = 1;
uint32 const NPC_HUNGERING_SOUL = 129635;

float const RoomRadius          = 55.0f;
float const FogLookRadius       = 5.2f;         // how wide the picture of the fog is
float const PlatformRadius      = 46.0f;
float const StormRadius         = 18.0f;
float const TreeRadius          = 6.0f;
Milliseconds const SoulTime     = 15s;          // of Soulburst and Soulbomb

Position const RoomCenter       = { 2867.12f, -4567.54f, 292.94f, 3.14f };
Position const LastStand        = { 2843.37f, -4567.70f, 291.94f, 0.00f };
Position const TreePos          = { 2893.73f, -4545.36f, 292.02f, 3.77f };

struct TitanPlace
{
    uint32 entry;
    Position place;
};

TitanPlace const Titans[] =
{
    { NPC_ARGUS_AMANTHUL,   { 2947.36f, -4567.67f, 303.86f, 3.10f } },
    { NPC_ARGUS_KHAZGOROTH, { 2888.71f, -4496.38f, 296.51f, 4.79f } },
    { NPC_ARGUS_AGGRAMAR,   { 2923.33f, -4612.22f, 297.24f, 2.59f } },
    { NPC_ARGUS_NORGANNON,  { 2846.21f, -4638.35f, 296.49f, 1.38f } },
    { NPC_ARGUS_EONAR,      { 2927.70f, -4523.25f, 300.60f, 3.95f } },
    { NPC_ARGUS_GOLGANNETH, { 2845.79f, -4495.85f, 296.42f, 5.09f } }
};

Position const DesignatePos[7] =
{
    { 2828.07f, -4553.25f, 292.03f, 5.92f },
    { 2856.43f, -4533.67f, 292.03f, 5.00f },
    { 2828.72f, -4584.80f, 292.03f, 0.42f },
    { 2890.83f, -4538.69f, 292.03f, 4.02f },
    { 2852.88f, -4606.91f, 292.03f, 1.22f },
    { 2905.77f, -4570.62f, 292.03f, 3.06f },
    { 2888.44f, -4600.90f, 292.03f, 2.14f }
};

// Frost, nature, arcane, holy, shadow, physical, fire.
uint32 const Vulnerabilities[7] = { 255425, 255422, 255433, 255419, 255430, 255418, 255429 };
}

// 124828 - Argus the Unmaker
struct boss_antorus_argus : public AntorusBossAI
{
    boss_antorus_argus(Creature* creature) : AntorusBossAI(creature, DATA_ARGUS, RoomCenter, RoomRadius) { }

    void Reset() override
    {
        AntorusBossAI::Reset();
        _phase = PHASE_FOG;
        _energy = 0;
        _didBurst = false;
        _isBerserk = false;
        _titanic = 0;
        _isTitanforging = false;
        _roots = 0;
        _modules = 3;
        _scythes = 0;
        _saidSkyAndSea = false;
        _dead.clear();
        _motes.clear();
        me->SetReactState(REACT_AGGRESSIVE);
        me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
        me->SetControlled(false, UNIT_STATE_ROOT);
        me->SetStandState(UNIT_STAND_STATE_STAND);
        SetInterruptible(me, false);
        SetEnergy(me, 0);
        scheduler.Schedule(1s, [this](TaskContext /*context*/)
        {
            for (TitanPlace const& titan : Titans)
                if (Creature* creature = me->SummonCreature(titan.entry, titan.place))
                {
                    MakeProp(creature);
                    creature->SetDisableGravity(true);
                }
        });
    }

    void JustEngagedWith(Unit* who) override
    {
        AntorusBossAI::JustEngagedWith(who);
        DCPandaria::SayIfText(me, SAY_AGGRO);
        events.ScheduleEvent(EVENT_SECOND, 1s);
        events.ScheduleEvent(EVENT_SWEEPING_SCYTHE, 6s);
        events.ScheduleEvent(EVENT_SKY_AND_SEA, 11s);
        events.ScheduleEvent(EVENT_TORTURED_RAGE, 12s);
        events.ScheduleEvent(EVENT_SOULBLIGHT_ORB, 35s);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType type, SpellSchoolMask school) override
    {
        AntorusBossAI::DamageTaken(attacker, damage, type, school);
        if (_phase == PHASE_CONSTELLARS || _phase == PHASE_SOULS)
        {
            damage = 0;
            return;
        }

        if (_phase == PHASE_FOG && me->HealthBelowPctDamaged(70, damage))
            StartStorm();
        else if (_phase == PHASE_STORM && me->HealthBelowPctDamaged(40, damage))
            StartConstellars();
    }

    void SummonedCreatureDies(Creature* summon, Unit* killer) override
    {
        AntorusBossAI::SummonedCreatureDies(summon, killer);
        if (summon->GetEntry() == NPC_CONSTELLAR_DESIGNATE && _phase == PHASE_CONSTELLARS
            && !CountAlive(NPC_CONSTELLAR_DESIGNATE))
            StartSouls();
    }

    // End of All Things has been stopped, by whatever means.
    void OnSpellFailed(SpellInfo const* spell) override
    {
        AntorusBossAI::OnSpellFailed(spell);
        if (_phase == PHASE_SOULS && spell->Id == SpellFor(me, SPELL_END_OF_ALL_THINGS) && me->IsAlive())
            scheduler.Schedule(500ms, [this](TaskContext /*context*/) { StartEnd(); });
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        AntorusBossAI::OnSpellCast(spell);
        if (_phase == PHASE_SOULS && spell->Id == SpellFor(me, SPELL_END_OF_ALL_THINGS))
            scheduler.Schedule(500ms, [this](TaskContext /*context*/) { StartEnd(); });
    }

    void UpdateAI(uint32 diff) override
    {
        if (!RunFight(diff))
            return;

        if (_phase == PHASE_CONSTELLARS || _phase == PHASE_SOULS)
        {
            while (uint32 eventId = events.ExecuteEvent())
                ExecuteEvent(eventId);
            return;
        }

        RunEvents();
        if (!me->HasUnitState(UNIT_STATE_CASTING))
            DoMeleeAttackIfReady();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_SECOND:
                Second();
                events.Repeat(1s);
                break;
            case EVENT_SOULBLIGHT_ORB:
                SoulblightOrb();
                events.Repeat(25s);
                break;
            case EVENT_TORTURED_RAGE:
                DoCastSelf(SPELL_TORTURED_RAGE);
                events.Repeat(13400ms);
                break;
            case EVENT_SWEEPING_SCYTHE:
                DoCastVictim(IsHeroic() && _phase != PHASE_FOG ? SPELL_DEADLY_SCYTHE : SPELL_SWEEPING_SCYTHE);
                events.Repeat(6200ms, 8200ms);
                break;
            case EVENT_SKY_AND_SEA:
                SkyAndSea();
                events.Repeat(25s);
                break;
            case EVENT_EDGE_OF_OBLITERATION:
                // Each of them stays until the end of this part of the fight.
                if (_scythes < 3)
                {
                    ++_scythes;
                    Edge(RoomCenter);
                }
                events.Repeat(34s);
                break;
            case EVENT_AVATAR_OF_AGGRAMAR:
                Avatar();
                break;
            case EVENT_STAR_ARSENAL:
                StarArsenal();
                events.Repeat(40500ms);
                break;
            case EVENT_EMBER_OF_RAGE:
                EmberOfRage();
                events.Repeat(IsHeroic() ? 1s : 1500ms);
                break;
            case EVENT_REORIGINATION_MODULES:
                Modules();
                events.Repeat(50s);
                break;
            default:
                break;
        }
    }

protected:
    void CleanUp() override
    {
        for (uint32 aura : { SPELL_SOULBLIGHT, SPELL_DEATH_FOG, SPELL_SWEEPING_SCYTHE, SPELL_DEADLY_SCYTHE,
            SPELL_GIFT_OF_THE_SKY_MARK, SPELL_GIFT_OF_THE_SEA_MARK, SPELL_STRENGTH_OF_THE_SEA,
            SPELL_STRENGTH_OF_THE_SKY, SPELL_SOULBURST, SPELL_SOULBOMB, SPELL_EDGE_OF_OBLITERATION,
            SPELL_AVATAR_OF_AGGRAMAR, SPELL_AGGRAMARS_BOON, SPELL_COSMIC_RAY_MARK, SPELL_COSMIC_BEACON,
            SPELL_COSMIC_SMASH, SPELL_GHOST, SPELL_GHOST_LOOK, SPELL_SOUL_DETONATION, SPELL_EMBER_OF_RAGE,
            SPELL_TITANFORGED })
            RemoveAuraFromPlayers(me, aura);
    }

private:
    Creature* Titan(uint32 entry)
    {
        Creature* titan = nullptr;
        ForEachSummon(entry, [&titan](Creature* creature) { titan = creature; });
        return titan;
    }

    void TitanSays(uint32 entry, uint8 text)
    {
        if (Creature* titan = Titan(entry))
            DCPandaria::SayIfText(titan, text);
    }

    void TitanCasts(uint32 entry, uint32 spellId)
    {
        if (Creature* titan = Titan(entry))
            titan->CastSpell(titan, spellId, false);
    }

    void Second()
    {
        if (!_isBerserk && _phase != PHASE_CONSTELLARS && _phase != PHASE_SOULS
            && IsTimeUp(12 * MINUTE * IN_MILLISECONDS))
        {
            _isBerserk = true;
            DoCastSelf(SPELL_BERSERK, true);
        }

        switch (_phase)
        {
            case PHASE_FOG:
                RelieveTank(me, SPELL_SWEEPING_SCYTHE, 2, RoomRadius);
                // Full after 24 seconds, on heroic after 20.
                _energy += IsHeroic() ? 50 : 42;
                if (_energy >= 1000)
                {
                    _energy = 0;
                    ConeOfDeath();
                }
                SetEnergy(me, _energy / 10);
                break;
            case PHASE_STORM:
            case PHASE_END:
                RelieveTank(me, IsHeroic() ? SPELL_DEADLY_SCYTHE : SPELL_SWEEPING_SCYTHE, 2, RoomRadius);
                _energy += IsHeroic() && _phase == PHASE_STORM ? 30 : 20;
                if (!_didBurst && _energy >= 500 && _energy < 1000)
                {
                    _didBurst = true;
                    VolatileSouls(false);
                }
                else if (_energy >= 1000)
                {
                    _didBurst = false;
                    _energy = 0;
                    VolatileSouls(true);
                }
                SetEnergy(me, _energy / 10);
                break;
            default:
                break;
        }

        HoldBoon();
        if (_phase == PHASE_END)
        {
            CollectMotes();
            Titanforge();
            RaiseTheDead();
        }
    }

    // ---- 100-70 percent ----

    void AddFog(Position const& place, float radius)
    {
        if (Creature* fog = AddZone(place, radius, IsMostlyBots(me->GetMap()) ? 15s : 10min, SPELL_DEATH_FOG_POOL,
            SPELL_DEATH_FOG, 4))
            fog->SetObjectScale(radius / FogLookRadius);
    }

    // Three pools behind each other, each wider than the last. Bots do not lead him away from it: there it goes past
    // the one who holds him.
    void ConeOfDeath()
    {
        float angle = me->GetOrientation();
        if (IsMostlyBots(me->GetMap()))
            if (Player* player = PickFarFighter(me, RoomCenter, RoomRadius))
                angle = me->GetAngle(player);

        me->CastSpell(me, SPELL_CONE_OF_DEATH, true);
        for (uint8 i = 0; i < 3; ++i)
        {
            Position const place = PointFrom(me->GetPosition(), me->GetCombatReach() + 2.0f + 13.0f * i, angle);
            if (place.GetExactDist2d(&RoomCenter) < PlatformRadius)
                AddFog(place, 6.0f + 2.0f * i);
        }
    }

    // An orb that lays its blight on one player every two seconds. Fog stays where the blight ends.
    void SoulblightOrb()
    {
        Position const place = PointFrom(me->GetPosition(), 15.0f, RandomAngle());
        if (!PlaceMark(me, place, 9s, SPELL_SOULBLIGHT_ORB))
            return;

        for (uint8 i = 1; i <= 4; ++i)
            scheduler.Schedule(2s * i, [this](TaskContext /*context*/)
            {
                if (_phase != PHASE_FOG)
                    return;

                for (Player* player : PickVictims(me, RoomRadius, 1, SpellFor(me, SPELL_SOULBLIGHT)))
                    MarkThen(player, SPELL_SOULBLIGHT, 8s, [this](Player* target)
                    {
                        if (_phase == PHASE_FOG)
                            AddFog(target->GetPosition(), 5.0f);
                    });
            });
    }

    // Two players carry the gifts for five seconds; everybody near one of them then gets its strength.
    void SkyAndSea()
    {
        if (!_saidSkyAndSea)
        {
            _saidSkyAndSea = true;
            TitanSays(NPC_ARGUS_AMANTHUL, SAY_AMANTHUL_SKY_AND_SEA);
        }

        TitanCasts(NPC_ARGUS_GOLGANNETH, SPELL_SKY_AND_SEA);
        std::vector<Player*> targets = PickVictims(me, RoomRadius, 40);
        std::stable_partition(targets.begin(), targets.end(), [](Player* player) { return !IsTank(player); });
        for (std::size_t i = 0; i < std::min<std::size_t>(targets.size(), 2); ++i)
        {
            bool const isSky = i == 0;
            targets[i]->Whisper(isSky ? "You bring the Gift of the Sky. Gather, but not with the Sea!"
                : "You bring the Gift of the Sea. Gather, but not with the Sky!", LANG_UNIVERSAL, targets[i], true);
            targets[i]->AddAura(isSky ? SPELL_GIFT_OF_THE_SKY_MARK : SPELL_GIFT_OF_THE_SEA_MARK, targets[i]);
            scheduler.Schedule(5s, [this, isSky, guid = targets[i]->GetGUID()](TaskContext /*context*/)
            {
                if (Player* player = ObjectAccessor::GetPlayer(*me, guid))
                    if (player->IsAlive() && player->IsWithinDist2d(&RoomCenter, RoomRadius))
                        Gift(player->GetPosition(), isSky);
            });
        }
    }

    // It lies there for ten seconds and gives its strength once to each who comes. Bots who are near count as there.
    void Gift(Position const& place, bool isSky)
    {
        Creature* mark = PlaceMark(me, place, 10s, isSky ? SPELL_GIFT_OF_THE_SKY : SPELL_GIFT_OF_THE_SEA);
        if (!mark)
            return;

        Pulse(mark, 500ms, [isSky, had = std::vector<ObjectGuid>()](Unit* unit) mutable
        {
            for (Player* player : GetFighters(unit->GetMap(), unit->GetPosition(), 10.0f))
            {
                if ((!IsBot(player) && player->GetExactDist2d(unit) > 3.0f)
                    || std::find(had.begin(), had.end(), player->GetGUID()) != had.end())
                    continue;

                had.push_back(player->GetGUID());
                player->RemoveAurasDueToSpell(isSky ? SPELL_STRENGTH_OF_THE_SEA : SPELL_STRENGTH_OF_THE_SKY);
                player->AddAura(isSky ? SPELL_STRENGTH_OF_THE_SKY : SPELL_STRENGTH_OF_THE_SEA, player);
            }
            return true;
        });
    }

    // ---- 70-40 percent ----

    void StartStorm()
    {
        _phase = PHASE_STORM;
        _energy = 400;
        _didBurst = false;
        events.CancelEvent(EVENT_SOULBLIGHT_ORB);
        events.CancelEvent(EVENT_SKY_AND_SEA);
        events.RescheduleEvent(EVENT_SWEEPING_SCYTHE, 16500ms);
        events.ScheduleEvent(EVENT_EDGE_OF_OBLITERATION, 21s);
        events.ScheduleEvent(EVENT_AVATAR_OF_AGGRAMAR, 21s);

        TitanSays(NPC_ARGUS_AMANTHUL, SAY_AMANTHUL_PHASE_2);
        me->TextEmote("Golganneth's storm sweeps over the platform. Stay in the middle!", nullptr, true);
        if (Creature* storm = PlaceMark(me, RoomCenter, 15s, SPELL_GOLGANNETHS_WRATH_LOOK))
            KeepLook(storm, SPELL_GOLGANNETHS_WRATH_LOOK, 15s);
        // Later than the blow that has brought this about: it may come from a zone that is being looked at now.
        scheduler.Schedule(5s, [this](TaskContext context)
        {
            RemoveZones(SPELL_DEATH_FOG);
            for (Player* player : Fighters())
                if (player->GetExactDist2d(&RoomCenter) > StormRadius)
                    StrikeSparing(me, player, SPELL_GOLGANNETHS_WRATH, 4);
            if (context.GetRepeatCounter() < 9)
                context.Repeat(1s);
        });
    }

    // Two souls that burst after 15 seconds, and one that is a bomb. What they do falls off with the distance.
    void VolatileSouls(bool withBomb)
    {
        DoCastSelf(withBomb ? SPELL_VOLATILE_SOUL : SPELL_BURSTING_SOUL, true);
        std::vector<Player*> targets = PickVictims(me, RoomRadius, 40);
        std::stable_partition(targets.begin(), targets.end(), [](Player* player) { return !IsTank(player); });
        std::size_t const count = std::min<std::size_t>(targets.size(), withBomb ? 3 : 2);
        for (std::size_t i = 0; i < count; ++i)
        {
            bool const isBomb = i == 2;
            me->Whisper(isBomb ? "Your soul is a bomb. Far away from everybody!"
                : "Your soul is about to burst. Away from the others!", LANG_UNIVERSAL, targets[i], true);
            MarkThen(targets[i], isBomb ? SPELL_SOULBOMB : SPELL_SOULBURST, SoulTime, [this, isBomb](Player* player)
            {
                if (_phase == PHASE_STORM || _phase == PHASE_END)
                    Detonate(player, isBomb);
            });
        }
    }

    void Detonate(Player* source, bool isBomb)
    {
        uint32 const spellId = isBomb ? SPELL_SOULBOMB_DETONATION : SPELL_SOULBURST_DETONATION;
        float const reach = IsHeroic() ? 45.0f : 35.0f;
        int32 const amount = ValueOf(me, spellId);
        Position const place = source->GetPosition();
        source->CastSpell(source, SpellFor(me, spellId), true);
        for (Player* player : GetFighters(me->GetMap(), place, reach))
        {
            float const part = 1.0f - player->GetExactDist2d(&place) / reach;
            // The bomb alone does not kill its bearer.
            int32 damage = int32(amount * part);
            if (player == source)
                damage = std::min<int32>(damage, int32(player->CountPctFromMaxHealth(80)));
            StrikeFor(me, player, spellId, SpareBot(player, damage, isBomb ? 25 : 15));
        }
    }

    // A scythe that flies at somebody through the room, waits there and flies again.
    void Edge(Position const& from)
    {
        if (_phase != PHASE_STORM)
            return;

        std::vector<Player*> const targets = PickVictims(me, RoomRadius, 1);
        float const angle = targets.empty() ? RandomAngle() : from.GetAngle(targets.front());
        Position start = from;
        start.SetOrientation(angle);
        // As far as the platform goes, at most 70 yards.
        float length = 10.0f;
        while (length < 70.0f && PointFrom(start, length + 5.0f, angle).GetExactDist2d(&RoomCenter) < PlatformRadius)
            length += 5.0f;

        SendWave(start, { length, 35.0f, 6s, 3.0f, 0.0f, SPELL_EDGE_LOOK },
            [this](Player* player, Position const& place)
        {
            int32 const damage = FromLegion(IsHeroic() ? 1875000.0f : 1339500.0f);
            if (IsBot(player))
                StrikeFor(me, player, SPELL_EDGE_OF_OBLITERATION, SpareBot(player, damage, 20));
            else if (Aura* cut = HoldAura(me, player, SPELL_EDGE_OF_OBLITERATION, 12s))
                if (AuraEffect* effect = cut->GetEffect(EFFECT_1))
                    effect->ChangeAmount(damage);
            if (player->IsAlive())
                PushFrom(place, player, 15.0f, 8.0f);
        });
        PlaceMark(me, start, 6s, SPELL_EDGE_WARNING);
        scheduler.Schedule(10s, [this, next = PointFrom(start, length, angle)](TaskContext /*context*/)
        {
            Edge(next);
        });
    }

    void Avatar()
    {
        Unit* victim = me->GetVictim();
        if (!victim || !victim->IsPlayer())
            return;

        TitanSays(NPC_ARGUS_AMANTHUL, SAY_AMANTHUL_AVATAR);
        victim->AddAura(SpellFor(me, SPELL_AVATAR_OF_AGGRAMAR), victim);
    }

    // Those who stand near the bearer of the Avatar.
    void HoldBoon()
    {
        for (Player* bearer : Fighters())
        {
            if (!HasAuraFor(bearer, SPELL_AVATAR_OF_AGGRAMAR))
                continue;

            for (Player* player : GetFighters(me->GetMap(), bearer->GetPosition(), 8.0f))
                if (player != bearer)
                    HoldAura(bearer, player, SPELL_AGGRAMARS_BOON, 1500ms);
        }
    }

    // ---- 40 percent: the Constellar Designates ----

    void KneelDown()
    {
        me->InterruptNonMeleeSpells(false);
        me->AttackStop();
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MovePoint(1, RoomCenter);
        SetEnergy(me, 0);
    }

    void StartConstellars()
    {
        _phase = PHASE_CONSTELLARS;
        events.Reset();
        events.ScheduleEvent(EVENT_SECOND, 1s);
        scheduler.Schedule(1ms, [this](TaskContext /*context*/)
        {
            scheduler.CancelAll();
            RemoveZones();
            for (uint32 aura : { SPELL_SOULBURST, SPELL_SOULBOMB, SPELL_EDGE_OF_OBLITERATION })
                RemoveAuraFromPlayers(me, aura);
            KneelDown();
            DCPandaria::SayIfText(me, SAY_PHASE_3);
            scheduler.Schedule(6s, [this](TaskContext /*context*/)
            {
                me->NearTeleportTo(RoomCenter.GetPositionX(), RoomCenter.GetPositionY(), RoomCenter.GetPositionZ(),
                    RoomCenter.GetOrientation());
                me->SetStandState(UNIT_STAND_STATE_KNEEL);
            });
            scheduler.Schedule(8s, [this](TaskContext /*context*/)
            {
                TitanSays(NPC_ARGUS_AMANTHUL, SAY_AMANTHUL_TEMPORAL_BLAST);
                TitanCasts(NPC_ARGUS_AMANTHUL, SPELL_TEMPORAL_BLAST);
            });
            scheduler.Schedule(12s, [this](TaskContext /*context*/) { SummonDesignates(); });
        });
    }

    void SummonDesignates()
    {
        me->TextEmote("The Discs of Norgannon show the weaknesses of the Constellar Designates.", nullptr, true);
        TitanCasts(NPC_ARGUS_NORGANNON, SPELL_DISCS_OF_NORGANNON);
        for (uint32 i = 0; i < 7; ++i)
            if (Creature* designate = me->SummonCreature(NPC_CONSTELLAR_DESIGNATE, DesignatePos[i],
                TEMPSUMMON_CORPSE_TIMED_DESPAWN, 3000))
                designate->AI()->SetData(DATA_DESIGNATE, i);

        // One could not be placed, or all are gone at once: the fight goes on.
        if (!CountAlive(NPC_CONSTELLAR_DESIGNATE))
        {
            StartSouls();
            return;
        }

        events.ScheduleEvent(EVENT_STAR_ARSENAL, 19s);
        scheduler.Schedule(34s, [this](TaskContext context)
        {
            // Two of them call down a star, on heroic three.
            std::vector<Creature*> designates;
            ForEachSummon(NPC_CONSTELLAR_DESIGNATE, [&designates](Creature* creature)
            {
                if (creature->IsAlive())
                    designates.push_back(creature);
            });
            Acore::Containers::RandomResize(designates, IsHeroic() ? 3 : 2);
            for (Creature* designate : designates)
                SendAction(designate, ACTION_COSMIC_BEACON);
            context.Repeat(IsHeroic() ? 20s : 30s);
        });
    }

    // One of them takes two blades, another one a sword.
    void StarArsenal()
    {
        std::vector<Creature*> designates;
        ForEachSummon(NPC_CONSTELLAR_DESIGNATE, [&designates](Creature* creature)
        {
            if (creature->IsAlive())
                designates.push_back(creature);
        });
        Acore::Containers::RandomResize(designates, 2);
        for (std::size_t i = 0; i < designates.size(); ++i)
            SendAction(designates[i], i ? ACTION_SWORD : ACTION_BLADES);
    }

    // ---- Reap Soul: everybody is a soul for a while ----

    void StartSouls()
    {
        _phase = PHASE_SOULS;
        events.Reset();
        events.ScheduleEvent(EVENT_SECOND, 1s);
        scheduler.Schedule(1ms, [this](TaskContext /*context*/)
        {
            scheduler.CancelAll();
            me->SetStandState(UNIT_STAND_STATE_STAND);
            DCPandaria::SayIfText(me, SAY_REAP_SOUL);
            me->TextEmote("Argus reaps all souls!", nullptr, true);
            DoCastSelf(SPELL_REAP_SOUL);
            scheduler.Schedule(12s, [this](TaskContext /*context*/) { ReapSouls(); });
        });
    }

    std::vector<Player*> PlayersHere(bool alive) const
    {
        std::vector<Player*> players;
        for (auto const& ref : me->GetMap()->GetPlayers())
            if (Player* player = ref.GetSource())
                if (player->IsInWorld() && !player->IsGameMaster() && player->IsAlive() == alive)
                    players.push_back(player);

        return players;
    }

    static bool IsSoul(Player const* player) { return player->HasAura(SPELL_GHOST); }

    void ReapSouls()
    {
        TitanSays(NPC_ARGUS_AMANTHUL, SAY_AMANTHUL_REAP_SOUL);
        for (Player* player : PlayersHere(false))
            Raise(player, RoomCenter);

        CleanUp();
        for (Player* player : Fighters())
        {
            BringTo(player, RoomCenter, 10.0f);
            player->SetHealth(std::max<uint32>(player->CountPctFromMaxHealth(1), 1));
            player->AddAura(SPELL_GHOST, player);
            player->AddAura(SPELL_GHOST_LOOK, player);
            for (Unit* minion : UnitList(player->m_Controlled.begin(), player->m_Controlled.end()))
                if (minion->IsPet() || minion->IsGuardian())
                    minion->CombatStop(true);
        }

        for (uint8 i = 0; i < 12; ++i)
            HungeringSoul();

        scheduler.Schedule(2s, [this](TaskContext /*context*/)
        {
            me->GetMotionMaster()->MoveJump(LastStand, 25.0f, 15.0f);
        });
        scheduler.Schedule(6s, [this](TaskContext /*context*/)
        {
            TitanSays(NPC_ARGUS_EONAR, SAY_EONAR_GIFT);
            TitanCasts(NPC_ARGUS_EONAR, SPELL_EONARS_GIFT);
        });
        scheduler.Schedule(14s, [this](TaskContext /*context*/) { PlantTree(); });
    }

    // Lost souls that drift over the platform and throw back whoever touches them.
    void HungeringSoul()
    {
        Creature* soul = me->SummonCreature(NPC_HUNGERING_SOUL, PointFrom(RoomCenter, frand(12.0f, 38.0f),
            RandomAngle()), TEMPSUMMON_TIMED_DESPAWN, 60 * IN_MILLISECONDS);
        if (!soul)
            return;

        MakeProp(soul);
        soul->SetWalk(true);
        scheduler.Schedule(500ms, [this, guid = soul->GetGUID()](TaskContext context)
        {
            Creature* soul = me->GetMap()->GetCreature(guid);
            if (!soul)
                return;

            if (_phase != PHASE_SOULS)
            {
                soul->DespawnOrUnsummon();
                return;
            }

            if (context.GetRepeatCounter() % 12 == 0)
                soul->GetMotionMaster()->MovePoint(1, PointFrom(RoomCenter, frand(8.0f, 38.0f), RandomAngle()),
                    FORCED_MOVEMENT_NONE, 0.0f, 0.0f, false);
            for (Player* player : GetFighters(me->GetMap(), soul->GetPosition(), 3.0f))
                if (IsSoul(player) && !IsBot(player) && !HasAuraFor(player, SPELL_SOUL_DETONATION))
                {
                    me->AddAura(SpellFor(me, SPELL_SOUL_DETONATION), player);
                    PushFrom(soul->GetPosition(), player, 12.0f, 6.0f);
                }
            context.Repeat(500ms);
        });
    }

    void PlantTree()
    {
        uint32 const size = RaidSize(me->GetMap());
        _maxRoots = std::max<uint32>(size / 2, 5);
        _roots = _maxRoots;
        if (Creature* tree = me->SummonCreature(NPC_GIFT_OF_THE_LIFEBINDER, TreePos))
        {
            MakeProp(tree);
            ShowLook(tree, SPELL_TREE_LOOK);
            SetEnergy(tree, 100);
        }

        me->TextEmote("Go to the Gift of the Lifebinder to get your body back!", nullptr, true);
        scheduler.Schedule(500ms, [this, age = 0](TaskContext context) mutable
        {
            ++age;
            std::vector<Player*> const fighters = Fighters();
            bool isBotBack = false;
            for (Player* player : fighters)
            {
                if (!IsSoul(player))
                    continue;

                if (IsBot(player) && age > 6 && !isBotBack)
                {
                    // One bot after the other.
                    isBotBack = true;
                    BringTo(player, TreePos, 4.0f);
                }
                else if (player->GetExactDist2d(&TreePos) > TreeRadius && age < 60)
                    continue;

                GiveBody(player);
            }

            if (age < 60)
                context.Repeat(500ms);
        });
        scheduler.Schedule(8s, [this](TaskContext /*context*/) { EndOfAllThings(); });
    }

    static void GiveBody(Player* player)
    {
        player->RemoveAurasDueToSpell(SPELL_GHOST);
        player->RemoveAurasDueToSpell(SPELL_GHOST_LOOK);
        player->SetFullHealth();
        if (player->getPowerType() == POWER_MANA)
            player->SetPower(POWER_MANA, player->GetMaxPower(POWER_MANA));
    }

    void EndOfAllThings()
    {
        me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
        SetInterruptible(me, true);
        me->TextEmote("Argus begins the End of All Things. Interrupt him!", nullptr, true);
        if (DoCastSelf(SPELL_END_OF_ALL_THINGS) != SPELL_CAST_OK)
        {
            StartEnd();
            return;
        }

        if (IsMostlyBots(me->GetMap()))
            scheduler.Schedule(10s, [this](TaskContext /*context*/)
            {
                if (_phase == PHASE_SOULS)
                    me->InterruptNonMeleeSpells(false);
            });
        // Whatever becomes of the cast, he does not stand there for good.
        scheduler.Schedule(18s, [this](TaskContext /*context*/) { StartEnd(); });
    }

    // ---- The last part ----

    void StartEnd()
    {
        if (_phase != PHASE_SOULS || !me->IsAlive())
            return;

        _phase = PHASE_END;
        _energy = 0;
        _didBurst = false;
        SetInterruptible(me, false);
        me->SetReactState(REACT_AGGRESSIVE);
        events.Reset();
        events.ScheduleEvent(EVENT_SECOND, 1s);
        events.ScheduleEvent(EVENT_EMBER_OF_RAGE, 3s);
        events.ScheduleEvent(EVENT_SWEEPING_SCYTHE, 5200ms);
        events.ScheduleEvent(EVENT_TORTURED_RAGE, 10s);
        events.ScheduleEvent(EVENT_REORIGINATION_MODULES, 13s);
        if (Unit* victim = SelectTarget(SelectTargetMethod::MaxThreat, 0, 2.0f * RoomRadius, true))
            AttackStart(victim);
        else
            DoZoneInCombat(me, 2.0f * RoomRadius);
    }

    void EmberOfRage()
    {
        Position place = PointFrom(RoomCenter, PlatformRadius * std::sqrt(frand(0.0f, 1.0f)), RandomAngle());
        me->UpdateAllowedPositionZ(place.GetPositionX(), place.GetPositionY(), place.m_positionZ);
        me->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), SPELL_EMBER_OF_RAGE_MISSILE,
            true);
        scheduler.Schedule(4s, [this, place](TaskContext /*context*/)
        {
            for (Player* player : GetFighters(me->GetMap(), place, 4.0f))
            {
                StrikeSparing(me, player, SPELL_EMBER_OF_RAGE, 8);
                if (player->IsAlive() && !IsBot(player))
                    me->AddAura(SpellFor(me, SPELL_EMBER_OF_RAGE), player);
            }
        });
    }

    void Modules()
    {
        me->TextEmote("Argus deploys Reorigination Modules!", nullptr, true);
        float const first = RandomAngle();
        for (uint8 i = 0; i < _modules; ++i)
        {
            Position place = PointFrom(RoomCenter, 38.0f, first + 2.0f * float(M_PI) / _modules * i);
            me->UpdateAllowedPositionZ(place.GetPositionX(), place.GetPositionY(), place.m_positionZ);
            scheduler.Schedule(Milliseconds(700 * i + 1), [this, place](TaskContext /*context*/)
            {
                me->SummonCreature(NPC_REORIGINATION_MODULE, place, TEMPSUMMON_TIMED_DESPAWN, 40000);
            });
        }
        if (_modules < 6)
            ++_modules;
    }

    // Five of them lie where a module has burst. Each gives Khaz'goroth a part of his strength.
    void CollectMotes()
    {
        bool const isBotRaid = IsMostlyBots(me->GetMap());
        ForEachSummon(NPC_MOTE_OF_TITANIC_POWER, [this, isBotRaid](Creature* mote)
        {
            if (!mote->HasUnitFlag(UNIT_FLAG_NOT_SELECTABLE))
            {
                MakeProp(mote);
                ShowLook(mote, SPELL_MOTE_LOOK);
            }

            uint32& age = _motes[mote->GetGUID()];
            ++age;
            if (GetFighters(me->GetMap(), mote->GetPosition(), 2.5f).empty() && (!isBotRaid || age < 8))
                return;

            _motes.erase(mote->GetGUID());
            _titanic = std::min<uint32>(_titanic + (IsHeroic() ? 3 : 4), 100);
            mote->DespawnOrUnsummon();
        });
    }

    // From 20 on he gives the raid his strength until he has none left: more damage and healing the more he has.
    void Titanforge()
    {
        Creature* titan = Titan(NPC_ARGUS_KHAZGOROTH);
        if (!titan)
            return;

        SetEnergy(titan, _titanic);
        if (!_isTitanforging)
        {
            if (_titanic < 20)
                return;

            _isTitanforging = true;
            ShowLook(titan, SPELL_TITANFORGING);
            me->TextEmote("Khaz'goroth reforges you in his image!", nullptr, true);
        }

        uint32 const level = std::min<uint32>((_titanic + 19) / 20, 4);
        _titanic -= std::min<uint32>(_titanic, 2);
        for (Player* player : Fighters())
            if (Aura* aura = HoldAura(player, player, SPELL_TITANFORGED, 2500ms))
                for (uint8 i = EFFECT_0; i < MAX_SPELL_EFFECTS; ++i)
                    if (AuraEffect* effect = aura->GetEffect(i))
                        if (effect->GetAmount() != int32(15 * level))
                            effect->ChangeAmount(15 * level);

        if (!_titanic)
        {
            _isTitanforging = false;
            HideLook(titan, SPELL_TITANFORGING);
        }
    }

    void Raise(Player* player, Position const& place)
    {
        // Somebody who has let go of the body has left a corpse behind.
        bool const wasGhost = player->HasPlayerFlag(PLAYER_FLAGS_GHOST);
        player->ResurrectPlayer(0.6f);
        if (wasGhost)
            player->SpawnCorpseBones();
        BringTo(player, place, 4.0f);
    }

    // The tree raises who has been dead for 8 seconds, one after the other.
    void RaiseTheDead()
    {
        if (!_roots)
            return;

        for (Player* player : PlayersHere(true))
            _dead.erase(player->GetGUID());
        for (Player* player : PlayersHere(false))
        {
            if (!player->IsWithinDist2d(&RoomCenter, 3.0f * RoomRadius) || ++_dead[player->GetGUID()] < 8)
                continue;

            _dead.erase(player->GetGUID());
            Raise(player, TreePos);
            if (!player->IsAlive())
                continue;

            --_roots;
            ForEachSummon(NPC_GIFT_OF_THE_LIFEBINDER, [this](Creature* tree)
            {
                SetEnergy(tree, int32(100 * _roots / _maxRoots));
                if (!_roots)
                    tree->DespawnOrUnsummon(2s);
            });
            if (!_roots)
                me->TextEmote("The Gift of the Lifebinder withers. Whoever dies now stays dead!", nullptr, true);
            return;
        }
    }

    ArgusPhases _phase = PHASE_FOG;
    uint32 _energy = 0;                         // tenths
    uint32 _titanic = 0;                        // Khaz'goroth's, 0-100
    uint32 _roots = 0;                          // how many more the tree can raise
    uint32 _maxRoots = 1;
    uint32 _modules = 3;
    uint32 _scythes = 0;
    bool _didBurst = false;                     // the smaller Volatile Souls of this round of energy
    bool _isTitanforging = false;
    bool _isBerserk = false;
    bool _saidSkyAndSea = false;
    std::map<ObjectGuid, uint32> _dead;         // seconds
    std::map<ObjectGuid, uint32> _motes;        // seconds
};

// 127192 - Constellar Designate: stands in its place and casts, unless it has one of the weapons.
struct npc_antorus_constellar_designate : public AntorusAddAI
{
    npc_antorus_constellar_designate(Creature* creature) : AntorusAddAI(creature)
    {
        MakeSteadfast(me);
        MakeProp(me);
        me->SetControlled(true, UNIT_STATE_ROOT);
    }

    void SetData(uint32 type, uint32 value) override
    {
        if (type != DATA_DESIGNATE || value >= std::size(Vulnerabilities))
            return;

        SetInterruptible(me, true);
        DoCastSelf(Vulnerabilities[value], true);
        scheduler.Schedule(5s, [this, value](TaskContext /*context*/)
        {
            me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
            me->SetReactState(REACT_AGGRESSIVE);
            events.ScheduleEvent(EVENT_STARBLAST, 1s + 500ms * value);
            events.ScheduleEvent(EVENT_COSMIC_RAY, 9s + 2500ms * value);
            DoZoneInCombat(me, 2.0f * RoomRadius);
        });
    }

    void AttackStart(Unit* who) override
    {
        if (me->HasUnitState(UNIT_STATE_ROOT))
            AttackStartNoMove(who);
        else
            AntorusAddAI::AttackStart(who);
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_COSMIC_BEACON:
                events.ScheduleEvent(EVENT_COSMIC_BEACON, 1ms);
                break;
            case ACTION_BLADES:
                TakeWeapon(SPELL_BLADES_OF_THE_ETERNAL);
                break;
            case ACTION_SWORD:
                TakeWeapon(SPELL_SWORD_OF_THE_COSMOS);
                events.ScheduleEvent(EVENT_COSMIC_POWER, 10500ms);
                break;
            default:
                break;
        }
    }

    // The star falls on everybody if nobody has stopped the cast.
    void OnSpellCast(SpellInfo const* spell) override
    {
        if (spell->Id != SpellFor(me, SPELL_COSMIC_BEACON))
            return;

        me->TextEmote("A star falls!", nullptr, true);
        scheduler.Schedule(4s, [this](TaskContext /*context*/)
        {
            for (Player* player : GetFighters(me->GetMap(), RoomCenter, RoomRadius))
            {
                StrikeSparing(me, player, SPELL_COSMIC_SMASH, 15);
                if (player->IsAlive() && !IsBot(player))
                    me->AddAura(SpellFor(me, SPELL_COSMIC_SMASH), player);
            }
        });
    }

    void OnSpellFailed(SpellInfo const* /*spell*/) override
    {
        if (me->IsAlive() && me->GetMap()->IsHeroic())
            DoCastSelf(SPELL_INEVITABILITY, true);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_STARBLAST:
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 2.0f * RoomRadius, true))
                    DoCast(target, SPELL_STARBLAST);
                events.Repeat(4s, 5s);
                break;
            case EVENT_COSMIC_RAY:
                CosmicRay();
                events.Repeat(18s);
                break;
            case EVENT_COSMIC_BEACON:
                DoCastSelf(SPELL_COSMIC_BEACON);
                break;
            case EVENT_COSMIC_POWER:
                DoCastSelf(SPELL_COSMIC_POWER);
                events.Repeat(24s);
                break;
            default:
                break;
        }
    }

private:
    // For 40 seconds it walks and strikes.
    void TakeWeapon(uint32 spellId)
    {
        DoCastSelf(spellId, true);
        me->SetControlled(false, UNIT_STATE_ROOT);
        me->SetCombatMovement(true);
        if (Unit* victim = me->GetVictim())
        {
            me->AttackStop();
            AttackStart(victim);
        }
        scheduler.Schedule(40s, [this, spellId](TaskContext /*context*/)
        {
            RemoveAuraFor(me, spellId);
            events.CancelEvent(EVENT_COSMIC_POWER);
            me->GetMotionMaster()->Clear();
            me->SetCombatMovement(false);
            me->SetControlled(true, UNIT_STATE_ROOT);
        });
    }

    // A beam along the line to a player, four seconds after the mark; whoever has left the line is not hit.
    void CosmicRay()
    {
        std::vector<Player*> const targets = PickVictims(me, RoomRadius, 1);
        if (targets.empty())
            return;

        targets.front()->AddAura(SPELL_COSMIC_RAY_MARK, targets.front());
        Position from = me->GetPosition();
        from.SetOrientation(me->GetAngle(targets.front()));
        PlaceMark(me, from, 4500ms, SPELL_COSMIC_RAY_LINE);
        scheduler.Schedule(4s, [this, from, guid = targets.front()->GetGUID()](TaskContext /*context*/)
        {
            if (Player* target = ObjectAccessor::GetPlayer(*me, guid))
                me->CastSpell(target, SpellFor(me, SPELL_COSMIC_RAY), true);
            int32 const amount = ValueOf(me, SPELL_COSMIC_RAY, EFFECT_1);
            for (Player* player : GetFighters(me->GetMap(), RoomCenter, RoomRadius))
                if (DistanceToRay(from, from.GetOrientation(), player->GetPosition()) < 2.5f)
                    StrikeFor(me, player, SPELL_COSMIC_RAY, SpareBot(player, amount, 12));
        });
    }
};

// 127809 - Reorigination Module: runs down by itself in 15 seconds. The sooner somebody destroys it the smaller its
// pulse is.
struct npc_antorus_reorigination_module : public AntorusAddAI
{
    npc_antorus_reorigination_module(Creature* creature) : AntorusAddAI(creature)
    {
        MakeSteadfast(me);
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatMovement(false);
        me->SetControlled(true, UNIT_STATE_ROOT);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        ShowLook(me, SPELL_MODULE_LOOK);
        DoZoneInCombat(me, 2.0f * RoomRadius);
        scheduler.Schedule(1s, [this](TaskContext context)
        {
            ++_age;
            uint32 const part = me->GetMaxHealth() / 15;
            if (_age >= 15 || me->GetHealth() <= part)
            {
                Burst();
                me->DespawnOrUnsummon(1s);
                return;
            }

            me->SetHealth(me->GetHealth() - part);
            context.Repeat(1s);
        });
    }

    void JustDied(Unit* /*killer*/) override { Burst(); }

private:
    void Burst()
    {
        if (_hasBurst)
            return;

        _hasBurst = true;
        me->CastSpell(me, SpellFor(me, SPELL_REORIGINATION_PULSE), true);
        Creature* argus = FindCreature(instance, DATA_ARGUS);
        if (!argus || !argus->IsAlive() || !argus->IsInCombat())
            return;

        for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), 12.0f + 5.0f * _age))
            StrikeSparing(argus, player, SPELL_REORIGINATION_PULSE, 8);
        for (uint8 i = 0; i < 5; ++i)
        {
            // Towards the middle: the edge is near.
            Position place = PointFrom(me->GetPosition(), frand(4.0f, 12.0f), me->GetAngle(&RoomCenter)
                + frand(-1.2f, 1.2f));
            me->UpdateAllowedPositionZ(place.GetPositionX(), place.GetPositionY(), place.m_positionZ);
            argus->SummonCreature(NPC_MOTE_OF_TITANIC_POWER, place, TEMPSUMMON_TIMED_DESPAWN, 45000);
        }
    }

    uint32 _age = 0;                            // seconds
    bool _hasBurst = false;
};

// 255200 - Aggramar's Boon: a fifth of what it takes off somebody goes to the one who has the Avatar.
class spell_antorus_aggramars_boon : public AuraScript
{
    PrepareAuraScript(spell_antorus_aggramars_boon);

    void Absorb(AuraEffect* /*effect*/, DamageInfo& damage, uint32& absorbAmount)
    {
        Unit* bearer = GetCaster();
        if (!bearer || !bearer->IsAlive() || bearer == GetTarget())
            return;

        // All of it, whatever its own number is; if it runs dry it is back with the next second.
        absorbAmount = damage.GetDamage();
        int32 const share = SpareBot(bearer, int32(absorbAmount / 5), 5);
        if (uint32(share) < bearer->GetHealth())
            bearer->ModifyHealth(-share);
    }

    void Register() override
    {
        OnEffectAbsorb += AuraEffectAbsorbFn(spell_antorus_aggramars_boon::Absorb, EFFECT_0);
    }
};

void AddSC_boss_argus_the_unmaker_dc()
{
    RegisterAntorusCreatureAI(boss_antorus_argus);
    RegisterAntorusCreatureAI(npc_antorus_constellar_designate);
    RegisterAntorusCreatureAI(npc_antorus_reorigination_module);
    RegisterSpellScript(spell_antorus_aggramars_boon);
}
