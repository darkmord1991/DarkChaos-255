/*
 * Antorus, the Burning Throne - Varimathras
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/AntorusTheBurningThrone/boss_varimathras.cpp at 9fa16d1ff).
 * LegionCore is GPL-2.0-or-later.
 *
 *   boss_antorus_varimathras           creature 122366
 *   spell_antorus_spare_30             spell 243960
 *   spell_antorus_look                 spell 244006, 244068
 *
 * His cell torments everybody all the time: with flames (heroic: then with frost and with fel), at the end with
 * shadows. Whoever takes shadow damage cannot be healed for some seconds and takes much more physical damage. Nobody
 * may stand alone: he comes through the dark for whoever has no ally within 8 yards.
 *
 * DC deltas vs LegionCore:
 *   * The cell is no area of its own; the script gives everybody in the room its torment and looks once a second who
 *     stands alone.
 *   * Bots do not keep together as they should: his blow on a lone one takes at most a tenth of its health and comes
 *     half as often, and Misery lasts 3 seconds on a bot.
 *   * Necrotic Embrace spreads from a bot only once.
 *   * The time limit is ours: 6 minutes (Legion: 310 seconds). The shadows come after 295 seconds as in Legion.
 *   * The Mythic form (Echoes of Doom) is not ported.
 */

#include "antorus_dc.h"

using namespace Antorus;
using namespace DCAntorus;

namespace
{
enum VarimathrasSpells
{
    SPELL_BERSERK               = 26662,        // stock
    SPELL_TORMENT_OF_FLAMES     = 243968,
    SPELL_TORMENT_OF_FROST      = 243977,
    SPELL_TORMENT_OF_FEL        = 243980,
    SPELL_TORMENT_OF_SHADOWS    = 243973,
    SPELL_MISERY                = 243961,

    SPELL_SHADOW_STRIKE         = 243960,
    SPELL_ALONE_IN_THE_DARKNESS = 243963,
    SPELL_SHADOW_LOOK           = 244326,       // look
    SPELL_DARK_FISSURE_CAST     = 243999,
    SPELL_DARK_FISSURE_LOOK     = 244003,       // look
    SPELL_DARK_FISSURE          = 244005,
    SPELL_DARK_ERUPTION         = 244006,
    SPELL_MARKED_PREY           = 244042,
    SPELL_MARKED_PREY_CHARGE    = 244068,
    SPELL_MARKED_PREY_LOOK      = 244522,       // look
    SPELL_SHADOW_HUNTER         = 244070,
    SPELL_NECROTIC_EMBRACE_CAST = 244093,
    SPELL_NECROTIC_EMBRACE      = 244094,
    SPELL_NECROTIC_SPREAD       = 244097
};

enum VarimathrasTexts
{
    SAY_AGGRO                   = 0,
    SAY_NECROTIC_EMBRACE        = 1,
    SAY_DARK_FISSURE            = 2,
    SAY_MARKED_PREY             = 3,
    SAY_DEATH                   = 4
};

enum VarimathrasEvents
{
    EVENT_SECOND                = 1,
    EVENT_TORMENT,
    EVENT_DARK_FISSURE,
    EVENT_MARKED_PREY,
    EVENT_NECROTIC_EMBRACE
};

enum Torments : uint8
{
    TORMENT_FLAMES,
    TORMENT_FROST,
    TORMENT_FEL,
    TORMENT_SHADOWS,
    TORMENT_NONE                = 5
};

uint32 const TormentSpells[]    =
{
    SPELL_TORMENT_OF_FLAMES, SPELL_TORMENT_OF_FROST, SPELL_TORMENT_OF_FEL, SPELL_TORMENT_OF_SHADOWS
};

float const CellRadius          = 60.0f;
float const LoneRadius          = 8.0f;
float const FissureRadius       = 5.0f;
float const EmbraceRadius       = 10.0f;

Position const CellCenter       = { -12634.28f, -2819.34f, 2438.99f, 1.57f };
}

// 122366 - Varimathras
struct boss_antorus_varimathras : public AntorusBossAI
{
    boss_antorus_varimathras(Creature* creature) :
        AntorusBossAI(creature, DATA_VARIMATHRAS, CellCenter, CellRadius) { }

    void Reset() override
    {
        AntorusBossAI::Reset();
        _torment = TORMENT_NONE;
        _felTicks = 0;
        _energy = 0;
        _isBerserk = false;
        _loneUntil.clear();
        _embraced.clear();
        SetEnergy(me, 0);
    }

    void JustEngagedWith(Unit* who) override
    {
        AntorusBossAI::JustEngagedWith(who);
        DCPandaria::SayIfText(me, SAY_AGGRO);
        events.ScheduleEvent(EVENT_SECOND, 2s);
        events.ScheduleEvent(EVENT_TORMENT, 5s);
        events.ScheduleEvent(EVENT_DARK_FISSURE, 16s);
        if (IsHeroic())
            events.ScheduleEvent(EVENT_NECROTIC_EMBRACE, 35500ms);
    }

    void JustDied(Unit* killer) override
    {
        AntorusBossAI::JustDied(killer);
        DCPandaria::SayIfText(me, SAY_DEATH);
    }

    // Shadow damage of any kind leaves Misery.
    void DamageDealt(Unit* victim, uint32& damage, DamageEffectType type, SpellSchoolMask school) override
    {
        AntorusBossAI::DamageDealt(victim, damage, type, school);
        if (!(school & SPELL_SCHOOL_MASK_SHADOW) || !damage || !victim->IsPlayer() || !victim->IsAlive())
            return;

        if (Aura* aura = me->AddAura(SpellFor(me, SPELL_MISERY), victim))
            if (IsBot(victim))
            {
                aura->SetMaxDuration(3000);
                aura->SetDuration(3000);
            }
    }

    void UpdateAI(uint32 diff) override
    {
        if (!RunFight(diff))
            return;

        // A hundred of it in nine and a half seconds; then he strikes.
        _energy = std::min<uint32>(_energy + diff, 9500);
        SetEnergy(me, _energy / 95);
        if (_energy >= 9500 && !me->HasUnitState(UNIT_STATE_CASTING) && me->IsWithinMeleeRange(me->GetVictim()))
        {
            _energy = 0;
            FaceNow(me, me->GetVictim());
            DoCastSelf(SPELL_SHADOW_STRIKE);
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
                events.Repeat(1s);
                EverySecond();
                break;
            case EVENT_TORMENT:
                NextTorment();
                break;
            case EVENT_DARK_FISSURE:
                DarkFissures();
                events.Repeat(30s);
                events.ScheduleEvent(EVENT_MARKED_PREY, 6s, 8s);
                break;
            case EVENT_MARKED_PREY:
                MarkPrey();
                break;
            case EVENT_NECROTIC_EMBRACE:
                DCPandaria::SayIfText(me, SAY_NECROTIC_EMBRACE);
                DoCastSelf(SPELL_NECROTIC_EMBRACE_CAST);
                for (Player* player : PickVictims(me, CellRadius, 1))
                    Embrace(player, true);
                events.Repeat(30s);
                break;
            default:
                break;
        }
    }

protected:
    void CleanUp() override
    {
        for (uint32 spellId : TormentSpells)
            RemoveAuraFromPlayers(me, spellId);
        for (uint32 aura : { SPELL_MISERY, SPELL_MARKED_PREY, SPELL_NECROTIC_EMBRACE, SPELL_DARK_FISSURE })
            RemoveAuraFromPlayers(me, aura);
        SetBeam(me, ObjectGuid::Empty, 0);
        instance->SetData(DATA_TORMENT, TORMENT_NONE);
    }

private:
    void EverySecond()
    {
        RelieveTank(me, SPELL_MISERY, 1, 40.0f);
        ApplyTorment();
        FindTheLone();
        if (!_isBerserk && IsTimeUp(6 * MINUTE * IN_MILLISECONDS))
        {
            _isBerserk = true;
            DoCastSelf(SPELL_BERSERK, true);
        }
    }

    // Flames for the whole fight; on heroic flames, frost and fel one after the other. Shadows at the end.
    void NextTorment()
    {
        if (_torment != TORMENT_NONE)
            RemoveAuraFromPlayers(me, TormentSpells[_torment]);

        if (_torment == TORMENT_NONE)
        {
            _torment = TORMENT_FLAMES;
            events.ScheduleEvent(EVENT_TORMENT, IsHeroic() ? 100s : 290s);
        }
        else if (_torment == TORMENT_FLAMES && IsHeroic())
        {
            _torment = TORMENT_FROST;
            events.ScheduleEvent(EVENT_TORMENT, 99s);
        }
        else if (_torment == TORMENT_FROST)
        {
            _torment = TORMENT_FEL;
            _felTicks = 0;
            events.ScheduleEvent(EVENT_TORMENT, 90s);
        }
        else
            _torment = TORMENT_SHADOWS;

        static char const* const names[] = { "flames", "frost", "fel fire", "shadows" };
        me->TextEmote(std::string("The cell fills with ") + names[_torment] + "!", nullptr, true);
        instance->SetData(DATA_TORMENT, _torment);
    }

    void ApplyTorment()
    {
        if (_torment == TORMENT_NONE)
            return;

        // The fel burns every fifth second, each time stronger.
        float factor = 0.0f;
        if (_torment == TORMENT_FEL)
        {
            if (++_felTicks % 5 != 0)
                return;

            factor = std::max(1.0f, 0.75f * _felTicks / 5);
        }

        for (Player* player : Fighters())
            if (_torment == TORMENT_FEL)
                StrikeWith(me, player, SPELL_TORMENT_OF_FEL, factor);
            else if (!HasAuraFor(player, TormentSpells[_torment]))
                me->AddAura(SpellFor(me, TormentSpells[_torment]), player);
    }

    void FindTheLone()
    {
        std::vector<Player*> const fighters = Fighters();
        if (fighters.size() < 2)
            return;

        for (Player* player : fighters)
        {
            if (!player->IsAlive() || std::any_of(fighters.begin(), fighters.end(), [player](Player* other)
                { return other != player && other->IsAlive() && other->IsWithinDist2d(player, LoneRadius); }))
                continue;

            uint32& until = _loneUntil[player->GetGUID()];
            if (until > _fightTime)
                continue;

            until = _fightTime + (IsBot(player) ? 20 : 10) * IN_MILLISECONDS;
            ShowShadow(player->GetPosition(), SPELL_SHADOW_LOOK);
            StrikeSparing(me, player, SPELL_ALONE_IN_THE_DARKNESS, 10);
        }
    }

    // His shape beside somebody, for a moment.
    void ShowShadow(Position const& place, uint32 look)
    {
        if (Creature* shadow = me->SummonCreature(NPC_SHADOW_OF_VARIMATHRAS, place, TEMPSUMMON_TIMED_DESPAWN, 1500))
        {
            MakeProp(shadow);
            ShowLook(shadow, look);
        }
    }

    void DarkFissures()
    {
        DoCastVictim(SPELL_DARK_FISSURE_CAST);
        DCPandaria::SayIfText(me, SAY_DARK_FISSURE);
        scheduler.Schedule(2s, [this](TaskContext /*context*/)
        {
            for (Player* player : PickVictims(me, CellRadius, OnePer(me->GetMap(), 5, 1, 5)))
            {
                Position const place = player->GetPosition();
                AddZone(place, FissureRadius, 5s, SPELL_DARK_FISSURE_LOOK, SPELL_DARK_FISSURE, 6);
                scheduler.Schedule(5s, [this, place](TaskContext /*context*/)
                {
                    me->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(),
                        SpellFor(me, SPELL_DARK_ERUPTION), true);
                    for (Player* victim : GetFighters(me->GetMap(), place, FissureRadius))
                        StrikeSparing(me, victim, SPELL_DARK_ERUPTION, 20);
                });
            }
        });
    }

    // Somebody is marked; after 5 seconds his shadow runs there. The first who stands in its way has the blow.
    void MarkPrey()
    {
        DCPandaria::SayIfText(me, SAY_MARKED_PREY);
        for (Player* player : PickVictims(me, CellRadius, 1))
        {
            // The line between the two: whoever steps into it takes the blow for the prey.
            SetBeam(me, player->GetGUID(), VISUAL_BEAM);
            scheduler.Schedule(5s, [this](TaskContext /*context*/) { SetBeam(me, ObjectGuid::Empty, 0); });
            MarkThen(player, SPELL_MARKED_PREY, 5s, [this](Player* target)
            {
                Position const from = me->GetPosition();
                float const angle = me->GetAngle(target);
                float const reach = me->GetExactDist2d(target);
                Player* prey = target;
                for (Player* player : Fighters())
                    if (!me->IsWithinMeleeRange(player) && me->GetExactDist2d(player) < reach
                        && DistanceToRay(from, angle, player->GetPosition()) < 2.0f
                        && me->GetExactDist2d(player) < me->GetExactDist2d(prey))
                        prey = player;

                me->CastSpell(me, SPELL_MARKED_PREY_CHARGE, true);
                ShowShadow(prey->GetPosition(), SPELL_MARKED_PREY_LOOK);
                StrikeSparing(me, prey, SPELL_SHADOW_HUNTER, 25);
                if (prey->IsAlive())
                    PushFrom(from, prey, 15.0f, 12.0f);
            });
        }
    }

    // Six seconds, one blow, and then it goes over to everybody who stands near.
    void Embrace(Player* player, bool isFirst)
    {
        _embraced[player->GetGUID()] = _fightTime + 20 * IN_MILLISECONDS;
        me->Whisper("You are in a Necrotic Embrace. Away from the others!", LANG_UNIVERSAL, player, true);
        MarkThen(player, SPELL_NECROTIC_EMBRACE, 6200ms, [this, isFirst](Player* target)
        {
            // A bot does not run away with it.
            if (IsBot(target) && !isFirst)
                return;

            target->CastSpell(target, SPELL_NECROTIC_SPREAD, true);
            uint8 spreads = 0;
            for (Player* other : GetFighters(me->GetMap(), target->GetPosition(), EmbraceRadius))
            {
                if (other == target || (IsBot(other) && (_embraced[other->GetGUID()] > _fightTime || spreads >= 2)))
                    continue;

                ++spreads;
                Embrace(other, false);
            }
        });
    }

    std::map<ObjectGuid, uint32> _loneUntil;
    std::map<ObjectGuid, uint32> _embraced;
    uint32 _energy = 0;                         // milliseconds of filling
    uint32 _felTicks = 0;
    uint8 _torment = TORMENT_NONE;
    bool _isBerserk = false;
};

void AddSC_boss_varimathras_dc()
{
    RegisterAntorusCreatureAI(boss_antorus_varimathras);
}
