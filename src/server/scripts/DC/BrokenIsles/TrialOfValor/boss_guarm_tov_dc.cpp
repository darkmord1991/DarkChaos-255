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
 * Trial of Valor (map 1648): Guarm.
 *
 * Ported from ArgusCore 7.3.5 (src/server/scripts/BrokenIsles/TrialOfValor/boss_guarm.cpp at aba56ec9), compared with
 * LegionCore 7.3.5 (src/server/scripts/Legion/TrialOfValor/boss_tov_garm.cpp at 9fa16d1ff). Both are GPL-2.0-or-later.
 *
 *   boss_guarm_tov creature 114323
 *
 * The fight. A hound with three heads. His blows strike the next one beside the tank as well; his fangs tear whoever
 * stands in front of him. About every 20 seconds his heads breathe fire, frost and shadow side by side; each breath
 * is shared by those who stand in it, leaves its colour on them, and two colours on one player are deadly. He grows
 * angrier with every player no breath has hit. After 45 seconds, then every 75, he is off the leash for 30 seconds:
 * he leaps at the largest group and charges up and down his gorge. After six minutes (heroic five) he goes berserk.
 *
 * DC deltas vs ArgusCore:
 *   * Volatile Foam is not ported: in Legion only Mythic has it, and this raid has the values of Normal and Heroic.
 *   * The breath: three sectors of the script instead of area triggers. In 3.3.5 those had no look of their own, so
 *     coloured smoke shows five seconds before which head breathes where. How much a head does is not in the data (0):
 *     a third of a player's health for each player of its third of the raid, shared by those it hits.
 *   * ArgusCore counts the anger of the missed players in an unsigned number that wraps when more are hit than are on
 *     the threat list, and picks one of six breaths with a number from 0 to 6. Both are put right.
 *   * The second head strikes with a real blow, on another tank first.
 *
 * What a bot has to do: stand anywhere. A bot keeps the first colour it gets and counts as standing in it, whatever
 * breath hits it, so two colours never meet on it; all bots the breath misses anger him like one player.
 */

#include "Creature.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "trial_of_valor_dc.h"
#include <array>
#include <map>

using namespace TrialOfValor;
using namespace DCTrialOfValor;
using DCPandaria::SayIfText;

namespace
{
enum GuarmSpells
{
    SPELL_FLASHING_FANGS            = 227514,
    SPELL_OFF_THE_LEASH             = 228201,
    SPELL_FROTHING_RAGE             = 228174,

    // The casts of the breath, named by the heads from left to right: fire, salt, dark
    SPELL_BREATH_FSD                = 227673,
    SPELL_BREATH_FDS                = 227667,
    SPELL_BREATH_SFD                = 227669,
    SPELL_BREATH_SDF                = 227660,
    SPELL_BREATH_DFS                = 227666,
    SPELL_BREATH_DSF                = 227658,
    SPELL_FIERY_PHLEGM              = 232777,
    SPELL_FIERY_PHLEGM_COLOUR       = 228758,
    SPELL_SALTY_SPITTLE             = 232798,
    SPELL_SALTY_SPITTLE_COLOUR      = 228768,
    SPELL_DARK_DISCHARGE            = 232800,
    SPELL_DARK_DISCHARGE_COLOUR     = 228769,
    SPELL_MIXED_ELEMENTS            = 227720,

    SPELL_FLAME_LICK                = 228227,       // missiles; the script does what they do when they land
    SPELL_FLAME_LICK_HIT            = 228228,
    SPELL_FROST_LICK                = 228247,
    SPELL_FROST_LICK_HIT            = 228248,
    SPELL_SHADOW_LICK               = 228251,
    SPELL_SHADOW_LICK_HIT           = 228253,

    SPELL_ROARING_LEAP_ROAR         = 227883,
    SPELL_ROARING_LEAP              = 227902,
    SPELL_HEADLONG_CHARGE           = 228344,
    SPELL_TRAMPLE                   = 227843,
    SPELL_BERSERK_TRAMPLE           = 232197
};

// Stock spells
uint32 const StockBerserk           = 26662;
uint32 const StockRedSmoke          = 30263;
uint32 const StockGreenSmoke        = 30264;
uint32 const StockPurpleSmoke       = 32812;

enum GuarmTexts : uint8
{
    EMOTE_BREATH                    = 5,
    EMOTE_BERSERK                   = 6
};

enum GuarmEvents
{
    EVENT_FLASHING_FANGS            = 1,
    EVENT_LICK,
    EVENT_ENERGY,
    EVENT_OFF_THE_LEASH,
    EVENT_ROARING_LEAP,
    EVENT_HEADLONG_CHARGE,
    EVENT_BERSERK
};

enum GuarmHeads : uint8
{
    HEAD_FIRE                       = 0,
    HEAD_SALT                       = 1,
    HEAD_DARK                       = 2
};

struct Head
{
    uint32 damage;
    uint32 colour;
    uint32 smoke;
};

std::array<Head, 3> const Heads =
{{
    { SPELL_FIERY_PHLEGM,   SPELL_FIERY_PHLEGM_COLOUR,   StockRedSmoke    },
    { SPELL_SALTY_SPITTLE,  SPELL_SALTY_SPITTLE_COLOUR,  StockGreenSmoke  },
    { SPELL_DARK_DISCHARGE, SPELL_DARK_DISCHARGE_COLOUR, StockPurpleSmoke }
}};

// Which head breathes to the left, ahead and to the right.
struct Breath
{
    uint32 cast;
    std::array<uint8, 3> heads;
};

std::array<Breath, 6> const Breaths =
{{
    { SPELL_BREATH_FSD, { HEAD_FIRE, HEAD_SALT, HEAD_DARK } },
    { SPELL_BREATH_FDS, { HEAD_FIRE, HEAD_DARK, HEAD_SALT } },
    { SPELL_BREATH_SFD, { HEAD_SALT, HEAD_FIRE, HEAD_DARK } },
    { SPELL_BREATH_SDF, { HEAD_SALT, HEAD_DARK, HEAD_FIRE } },
    { SPELL_BREATH_DFS, { HEAD_DARK, HEAD_FIRE, HEAD_SALT } },
    { SPELL_BREATH_DSF, { HEAD_DARK, HEAD_SALT, HEAD_FIRE } }
}};

float const BreathRange             = 40.0f;
float const BreathInnerAngle        = 0.244f;       // 14 degrees to each side are the head in the middle's
float const BreathOuterAngle        = 0.654f;       // 37.5 degrees
float const JumpSpeed               = 42.0f;
float const JumpHeight              = 21.5f;
float const ChargeSpeed             = 30.0f;        // seven seconds for the way there and back

Position const GuarmRoomCenter      = { 466.0f, 498.0f, 5.5f, 0.0f };
float const GuarmRoomRadius         = 80.0f;

// Where a charge starts, and its way down the gorge and back.
std::array<std::vector<Position>, 4> const ChargePaths =
{{
    { { 478.535f, 446.623f, 4.88632f }, { 476.873f, 483.596f, 5.3453f }, { 476.623f, 513.596f, 5.3453f },
      { 476.123f, 543.096f, 3.5953f }, { 465.623f, 554.346f, 2.8453f }, { 453.123f, 546.346f, 3.3453f },
      { 455.373f, 514.596f, 5.3453f }, { 458.123f, 483.346f, 5.3453f }, { 460.212f, 446.069f, 4.80429f } },
    { { 460.708f, 445.918f, 4.91909f }, { 457.481f, 482.716f, 5.48134f }, { 455.481f, 512.966f, 5.23134f },
      { 453.231f, 544.466f, 3.48134f }, { 465.981f, 556.716f, 2.23134f }, { 475.731f, 543.966f, 3.48134f },
      { 476.731f, 513.216f, 5.48134f }, { 476.981f, 482.216f, 5.48134f }, { 479.753f, 446.014f, 5.04358f } },
    { { 454.967f, 543.651f, 2.99177f }, { 455.232f, 513.309f, 5.41199f }, { 454.732f, 481.809f, 5.41199f },
      { 456.232f, 456.559f, 4.91199f }, { 466.982f, 445.559f, 5.16199f }, { 481.232f, 454.309f, 5.16199f },
      { 475.982f, 481.559f, 5.41199f }, { 475.732f, 513.309f, 5.41199f }, { 475.497f, 546.967f, 2.83222f } },
    { { 475.189f, 543.391f, 3.25487f }, { 475.143f, 510.333f, 5.45811f }, { 477.393f, 477.083f, 5.45811f },
      { 479.643f, 453.833f, 5.20811f }, { 468.143f, 445.083f, 5.20811f }, { 455.893f, 454.333f, 4.95811f },
      { 455.393f, 478.583f, 5.20811f }, { 455.143f, 509.333f, 5.45811f }, { 455.097f, 543.774f, 3.16135f } }
}};

// The last charge, when his time is up: once through the gorge.
std::vector<Position> const BerserkPath =
{
    { 464.035f, 549.979f, 2.95187f }, { 466.0f, 515.0f, 5.4f }, { 468.0f, 480.0f, 5.4f },
    { 469.844f, 445.488f, 5.00465f }
};
}

struct boss_guarm_tov : public TOVBossAI
{
    boss_guarm_tov(Creature* creature) : TOVBossAI(creature, DATA_GUARM, GuarmRoomCenter, GuarmRoomRadius) { }

    void Reset() override
    {
        TOVBossAI::Reset();
        _licks = 0;
        _energy = 0;
        _breath = nullptr;
        _charging = false;
        _leashed = true;
        _secondBlow = false;
        _trampled.clear();
        me->SetReactState(REACT_AGGRESSIVE);
        me->ClearUnitState(UNIT_STATE_ROTATING);
        RemoveAuraFor(me, SPELL_FROTHING_RAGE);
        SetEnergy(me, 0);
    }

    void JustEngagedWith(Unit* who) override
    {
        TOVBossAI::JustEngagedWith(who);
        _energy = 30;
        SetEnergy(me, _energy);
        events.ScheduleEvent(EVENT_FLASHING_FANGS, 6s);
        events.ScheduleEvent(EVENT_LICK, 12s);
        events.ScheduleEvent(EVENT_ENERGY, 1s);
        events.ScheduleEvent(EVENT_OFF_THE_LEASH, 45s);
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        if (spell->Id == SpellFor(me, SPELL_FLASHING_FANGS))
            Bite();
        else if (_breath && spell->Id == SpellFor(me, _breath->cast))
            Breathe();
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spell) override
    {
        for (uint32 lick : { SPELL_FLAME_LICK, SPELL_FROST_LICK, SPELL_SHADOW_LICK })
            if (spell->Id == SpellFor(me, lick))
                Lick(target, lick);
    }

    void UpdateAI(uint32 diff) override
    {
        bool const aims = _aim.IsRunning(me);
        if (!RunFight(diff))
            return;

        if (_charging)
        {
            Trample(diff);
            return;
        }

        if (IsTimeUp((IsHeroic() ? 5 : 6) * MINUTE * IN_MILLISECONDS) && !me->HasAura(StockBerserk))
        {
            GoBerserk();
            return;
        }

        if (aims || me->HasReactState(REACT_PASSIVE))
            return;

        RunEvents();
        if (!me->HasReactState(REACT_PASSIVE))
            Strike();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_FLASHING_FANGS:
                if (Unit* victim = me->GetVictim())
                    _aim.Start(me, victim, SPELL_FLASHING_FANGS);
                events.ScheduleEvent(EVENT_FLASHING_FANGS, 21500ms);
                break;
            case EVENT_LICK:
            {
                uint32 const lick = RAND(SPELL_FLAME_LICK, SPELL_SHADOW_LICK, SPELL_FROST_LICK);
                for (Player* player : PickVictims(me, 100.0f, 1))
                    DoCast(player, lick, true);
                events.ScheduleEvent(EVENT_LICK, (++_licks % 2) ? 4s : 10s);
                break;
            }
            case EVENT_ENERGY:
                events.ScheduleEvent(EVENT_ENERGY, 1s);
                PunishMixture();
                if (!_leashed)
                    break;
                _energy = std::min<uint32>(_energy + 5, 100);
                SetEnergy(me, _energy);
                if (_energy >= 100)
                    StartBreath();
                break;
            case EVENT_OFF_THE_LEASH:
                DoCastSelf(SPELL_OFF_THE_LEASH, true);
                _leashed = false;
                After(30s, [this]() { _leashed = true; });
                events.CancelEvent(EVENT_FLASHING_FANGS);
                events.CancelEvent(EVENT_LICK);
                events.ScheduleEvent(EVENT_ROARING_LEAP, 3s);
                events.ScheduleEvent(EVENT_HEADLONG_CHARGE, 13s);
                events.ScheduleEvent(EVENT_OFF_THE_LEASH, 75s);
                break;
            case EVENT_ROARING_LEAP:
                Leap();
                break;
            case EVENT_HEADLONG_CHARGE:
                StartCharge(ChargePaths[urand(0, uint32(ChargePaths.size()) - 1)], false);
                break;
            default:
                break;
        }
    }

protected:
    void CleanUp() override
    {
        for (Head const& head : Heads)
            RemoveAuraFromPlayers(me, head.colour);
        for (uint32 spellId : { SPELL_FLAME_LICK_HIT, SPELL_FROST_LICK_HIT, SPELL_SHADOW_LICK_HIT })
            RemoveAuraFromPlayers(me, spellId);
    }

private:
    static Milliseconds TimeFor(float distance, float speed)
    {
        return Milliseconds(uint32(distance / speed * IN_MILLISECONDS));
    }

    // Two heads at once: every blow also strikes another tank within 8 yards, or the player who stands nearest. If
    // there is nobody, the tank gets both; a bot that holds him alone gets the second one only every other time.
    void Strike()
    {
        Unit* victim = me->GetVictim();
        bool const strikes = victim && me->isAttackReady() && me->IsWithinMeleeRange(victim);
        DoMeleeAttackIfReady();
        if (!strikes || !victim->IsAlive())
            return;

        Player* second = nullptr;
        for (Player* player : GetFighters(me->GetMap(), victim->GetPosition(), 8.0f))
        {
            if (player == victim || (IsBot(player) && !IsTank(player)))
                continue;

            if (!second || (IsTank(player) && !IsTank(second))
                || (IsTank(player) == IsTank(second)
                    && victim->GetExactDist2d(player) < victim->GetExactDist2d(second)))
                second = player;
        }

        _secondBlow = !_secondBlow;
        if (second)
            me->AttackerStateUpdate(second, BASE_ATTACK, true);
        else if (!IsBot(victim) || _secondBlow)
            me->AttackerStateUpdate(victim, BASE_ATTACK, true);
    }

    static float AngleTo(Creature const* source, Player const* player)
    {
        return std::remainder(source->GetAngle(player) - source->GetOrientation(), 2.0f * float(M_PI));
    }

    void Bite()
    {
        for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), 25.0f))
            if (std::abs(AngleTo(me, player)) < 0.436f)
                StrikeSparing(me, player, SPELL_FLASHING_FANGS, IsTank(player) ? 60 : 25);
    }

    void StartBreath()
    {
        Unit* victim = me->GetVictim();
        if (!victim || me->HasUnitState(UNIT_STATE_CASTING))
            return;

        _breath = &Breaths[urand(0, uint32(Breaths.size()) - 1)];
        if (!_aim.Start(me, victim, _breath->cast))
            return;

        SayIfText(me, EMOTE_BREATH);
        _energy = 0;
        SetEnergy(me, 0);
        // Smoke in the colour of the head over the part of the floor it will breathe on.
        for (uint32 part = 0; part < 3; ++part)
        {
            float const angle = me->GetOrientation()
                + (1.0f - float(part)) * (BreathInnerAngle + BreathOuterAngle) / 2.0f;
            for (float distance : { 12.0f, 26.0f })
            {
                Position place = PointFrom(me->GetPosition(), distance, angle);
                me->UpdateGroundPositionZ(place.GetPositionX(), place.GetPositionY(), place.m_positionZ);
                PlaceMark(me, place, 5s, Heads[_breath->heads[part]].smoke);
            }
        }
    }

    // The part of the breath a player stands in: 0 left, 1 ahead, 2 right, 3 none.
    uint32 PartOf(Player const* player) const
    {
        if (!me->IsWithinDist2d(player, BreathRange))
            return 3;

        float const angle = AngleTo(me, player);
        if (std::abs(angle) <= BreathInnerAngle)
            return 1;

        return std::abs(angle) > BreathOuterAngle ? 3 : angle > 0.0f ? 0 : 2;
    }

    void Breathe()
    {
        std::array<std::vector<Player*>, 3> hit;
        uint32 missed = 0;
        bool botMissed = false;
        std::vector<Player*> const fighters = Fighters();
        for (Player* player : fighters)
        {
            uint32 const part = PartOf(player);
            if (part < 3)
                hit[part].push_back(player);
            else if (IsBot(player))
                botMissed = true;
            else
                ++missed;
        }

        for (uint32 part = 0; part < 3; ++part)
        {
            Head const& head = Heads[_breath->heads[part]];
            // The data has a third of a player's health for each player of a third of the raid.
            float const share = std::min(2.0f, std::max(1.0f, fighters.size() / 3.0f)
                / std::max<std::size_t>(1, hit[part].size()));
            for (Player* player : hit[part])
            {
                me->CastSpell(player, head.damage, true);           // only its picture (1648.py, SHOWN)
                StrikeSparing(me, player, head.damage, 40, share);
                if (player->IsAlive() && !(IsBot(player) && HasColour(player)))
                    me->AddAura(SpellFor(me, head.colour), player);
            }
        }

        missed += uint32(botMissed);
        for (uint32 i = 0; i < missed; ++i)
            me->AddAura(SpellFor(me, SPELL_FROTHING_RAGE), me);
        _breath = nullptr;
    }

    static bool HasColour(Player const* player)
    {
        return std::ranges::any_of(Heads, [player](Head const& head) { return HasAuraFor(player, head.colour); });
    }

    // Two colours on one player tear him apart within two seconds.
    void PunishMixture()
    {
        for (Player* player : Fighters())
        {
            auto const has = [player](Head const& head) { return HasAuraFor(player, head.colour); };
            if (std::ranges::count_if(Heads, has) > 1)
                StrikeWith(me, player, SPELL_MIXED_ELEMENTS);
        }
    }

    // It splashes 5 yards around its target, but not on the bots there: they do not spread out.
    void Lick(Unit* target, uint32 lick)
    {
        uint32 const hit = lick == SPELL_FLAME_LICK ? SPELL_FLAME_LICK_HIT
            : lick == SPELL_FROST_LICK ? SPELL_FROST_LICK_HIT : SPELL_SHADOW_LICK_HIT;
        for (Player* player : GetFighters(me->GetMap(), target->GetPosition(), 5.0f))
        {
            if (player != target && IsBot(player))
                continue;

            if (lick == SPELL_FLAME_LICK)
                StrikeWith(me, player, hit);
            if (player->IsAlive())
                me->AddAura(SpellFor(me, hit), player);
        }
    }

    // At the place where most of the raid stands together.
    void Leap()
    {
        std::vector<Player*> const fighters = Fighters();
        Player* middle = nullptr;
        std::ptrdiff_t most = 0;
        for (Player* player : fighters)
        {
            std::ptrdiff_t const around = std::ranges::count_if(fighters, [player](Player* other)
            {
                return player->IsWithinDist2d(other, 8.0f);
            });
            if (around > most)
            {
                most = around;
                middle = player;
            }
        }

        if (!middle)
            return;

        Position const goal = middle->GetPosition();
        DoCastSelf(SPELL_ROARING_LEAP_ROAR, true);
        for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), 25.0f))
            PushFrom(me->GetPosition(), player, 10.0f, 10.0f);

        Halt();
        me->GetMotionMaster()->MoveJump(goal, JumpSpeed, JumpHeight);
        After(TimeFor(me->GetExactDist2d(&goal), JumpSpeed) + 200ms, [this]()
        {
            DoCastSelf(SPELL_ROARING_LEAP, true);
            for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), 12.0f))
            {
                StrikeSparing(me, player, SPELL_ROARING_LEAP, 20);
                PushFrom(me->GetPosition(), player, 3.0f, 22.0f);
            }
            GoOn();
        });
    }

    // Leaves his victim and stands ready for a leap or a charge.
    void Halt()
    {
        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MoveIdle();
        me->StopMoving();
    }

    void GoOn()
    {
        me->SetReactState(REACT_AGGRESSIVE);
        if (Unit* victim = me->SelectVictim())
            AttackStart(victim);
    }

    void StartCharge(std::vector<Position> const& path, bool berserk)
    {
        Halt();
        me->GetMotionMaster()->MoveJump(path.front(), JumpSpeed, JumpHeight);
        After(TimeFor(me->GetExactDist2d(&path.front()), JumpSpeed) + 300ms, [this, &path, berserk]()
        {
            Movement::PointsArray points;
            points.emplace_back(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ());
            float length = 0.0f;
            for (std::size_t i = 1; i < path.size(); ++i)
            {
                length += path[i].GetExactDist2d(&path[i - 1]);
                points.emplace_back(path[i].GetPositionX(), path[i].GetPositionY(), path[i].GetPositionZ());
            }

            Position const& goal = path.back();
            me->GetMotionMaster()->MoveCharge(goal.GetPositionX(), goal.GetPositionY(), goal.GetPositionZ(),
                ChargeSpeed, EVENT_CHARGE, &points);
            _charging = true;
            _berserk = berserk;
            _trampleTimer = 0;
            _thunderTimer = berserk ? 0 : IN_MILLISECONDS;       // the first thunder with the first step
            _trampled.clear();
            After(TimeFor(length, ChargeSpeed) + 200ms, [this]() { EndCharge(); });
        });
    }

    void EndCharge()
    {
        _charging = false;
        GoOn();
        events.RescheduleEvent(EVENT_FLASHING_FANGS, 16s);
        events.RescheduleEvent(EVENT_LICK, 18s);
        if (!_berserk)
            events.RescheduleEvent(EVENT_ROARING_LEAP, 5s);
    }

    // The floor shakes under him: a little for everybody each second, a lot for who is in his way.
    void Trample(uint32 diff)
    {
        _trampleTimer += diff;
        _thunderTimer += diff;
        if (!_berserk && _thunderTimer >= IN_MILLISECONDS)
        {
            _thunderTimer -= IN_MILLISECONDS;
            DoCastSelf(SPELL_HEADLONG_CHARGE, true);
        }

        if (_trampleTimer < 200)
            return;

        _trampleTimer = 0;
        for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), _berserk ? 9.0f : 7.0f))
        {
            // Once on the way there and once on the way back; a bot, which does not get out of the way, only once.
            uint32& last = _trampled[player->GetGUID()];
            if (last && (IsBot(player) || _fightTime - last < 2500))
                continue;

            last = std::max<uint32>(_fightTime, 1);
            StrikeSparing(me, player, _berserk ? SPELL_BERSERK_TRAMPLE : SPELL_TRAMPLE, _berserk ? 60 : 25);
            PushFrom(me->GetPosition(), player, 12.0f, 10.0f);
        }
    }

    void GoBerserk()
    {
        SayIfText(me, EMOTE_BERSERK);
        me->CastSpell(me, StockBerserk, true);
        events.CancelEvent(EVENT_ROARING_LEAP);
        events.CancelEvent(EVENT_HEADLONG_CHARGE);
        events.CancelEvent(EVENT_OFF_THE_LEASH);
        _leashed = true;
        me->InterruptNonMeleeSpells(false);
        StartCharge(BerserkPath, true);
    }

    AimedCast _aim;
    Breath const* _breath = nullptr;
    uint32 _licks = 0;
    uint32 _energy = 0;
    uint32 _trampleTimer = 0;
    uint32 _thunderTimer = 0;
    bool _leashed = true;           // off the leash his breath does not gather
    bool _charging = false;
    bool _berserk = false;
    bool _secondBlow = false;
    std::map<ObjectGuid, uint32> _trampled;
};

void AddSC_boss_guarm_tov_dc()
{
    RegisterTOVCreatureAI(boss_guarm_tov);
}
