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
 * Tomb of Sargeras: Sisters of the Moon (Huntress Kasparian, Captain Yathae Moonstrike, Priestess Lunaspyre).
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/TombOfSargeras/boss_SistersoftheMoon.cpp), GPL-2.0-or-later
 * like TrinityCore, on which it is built.
 *
 *   boss_kasparian_dc                  creature 118523
 *   boss_lunaspyre_dc                  creature 118518
 *   boss_yathae_dc                     creature 118374
 *   npc_tos_moontalon_dc               creature 119205
 *
 * The fight: three sisters with one health. One of them stands in the font and fights (Kasparian, from 70 % Yathae,
 * from 40 % Lunaspyre), the other two are ghosts at its edge that nobody can hit. A line goes over the floor: before it
 * one side of the moon, behind it the other. The longer somebody stays on one side, the more its magic hurts; crossing
 * the line hurts once and takes that away, and Moon Burn and Discorporate with it. Whenever the line has gone all the
 * way, one of the ghosts does her worst: Incorporeal Shot, Embrace of the Eclipse, Glaive Storm.
 *
 * DC deltas vs LegionCore:
 *   * Kasparian leads: she keeps the moon (Legion: an invisible stalker with two area triggers). Lights along the line
 *     show it.
 *   * The sisters are spawned, not summoned.
 *   * No Astral Vulnerability (Mythic) and no Twilight Soul in the fight (achievement).
 *   * Bots do not cross the line, the line crosses them. What only a crossing takes away ends sooner on them. All of
 *     them count as standing in the line of the Incorporeal Shot.
 */

#include "tomb_of_sargeras_dc.h"

using namespace TombOfSargeras;
using namespace DCLegionToS;

namespace
{
enum SistersSpells
{
    SPELL_LUNAR_GHOST               = 235268,
    SPELL_CORPOREAL_GHOST           = 234999,
    SPELL_INCORPOREAL_TELEPORT      = 236115,       // only its look, the script sets her down
    SPELL_ELUNES_EMPOWERMENT        = 243262,

    // The moon
    LOOK_FONT_OF_ELUNE              = 236357,
    SPELL_LIGHT_SIDE                = 234664,
    SPELL_DARK_SIDE                 = 234668,
    SPELL_LUNAR_SUFFUSION           = 234995,
    SPELL_UMBRA_SUFFUSION           = 234996,
    SPELL_ASTRAL_PURGE              = 234998,

    // Huntress Kasparian
    SPELL_MOON_GLAIVE               = 236547,
    SPELL_DISCORPORATE              = 236550,
    SPELL_TWILIGHT_GLAIVE_TARGET    = 237561,
    LOOK_TWILIGHT_GLAIVE            = 236529,
    SPELL_TWILIGHT_GLAIVE           = 236541,
    SPELL_SPECTRAL_GLAIVE           = 237633,
    LOOK_GLAIVE_STORM_BIG           = 239379,
    LOOK_GLAIVE_STORM_MEDIUM        = 239383,
    LOOK_GLAIVE_STORM_SMALL         = 239386,
    SPELL_GLAIVE_STORM              = 236480,

    // Priestess Lunaspyre
    SPELL_MOON_BURN_CAST            = 236518,
    SPELL_MOON_BURN                 = 236519,
    SPELL_LUNAR_STRIKE              = 237632,
    SPELL_LUNAR_BEACON              = 236712,
    SPELL_LUNAR_BARRAGE             = 236726,       // an area on the ground
    SPELL_LUNAR_FIRE                = 239264,
    SPELL_EMBRACE_ENEMY             = 233263,
    SPELL_EMBRACE_FRIEND            = 233264,
    SPELL_LUNAR_DETONATION          = 237782,
    SPELL_UMBRA_DETONATION          = 233284,

    // Captain Yathae Moonstrike
    SPELL_INCORPOREAL_SHOT_MARK     = 236305,
    SPELL_INCORPOREAL_SHOT          = 236306,
    SPELL_INCORPOREAL_SHOT_ALL      = 248911,
    SPELL_INCORPOREAL_SHOT_LOOK     = 237570,
    SPELL_TWILIGHT_VOLLEY           = 236442,       // an area on the ground
    SPELL_SHADOW_SHOT               = 237630,
    SPELL_CALL_MOONTALON            = 236694,
    SPELL_RAPID_SHOT_MARK           = 236596,
    SPELL_RAPID_SHOT_CHANNEL        = 236598,
    SPELL_RAPID_SHOT_TICK           = 236600,
    SPELL_RAPID_SHOT                = 236603,

    // Moontalon
    SPELL_DEATHLY_SCREECH           = 236697
};

enum SistersTexts
{
    TEXT_YATHAE_VOLLEY              = 0,
    TEXT_YATHAE_SHOT_WARNING        = 1,
    TEXT_YATHAE_RAPID_SHOT          = 2,
    TEXT_LUNASPYRE_EMBRACE_WARNING  = 0,
    TEXT_LUNASPYRE_EMBRACE          = 1,
    TEXT_LUNASPYRE_MOON_BURN        = 2,
    TEXT_LUNASPYRE_DEATH            = 3
};

enum SistersEvents
{
    EVENT_MOVE_ABOUT                = 1,

    EVENT_MOON_GLAIVE,
    EVENT_TWILIGHT_GLAIVE,
    EVENT_SPECTRAL_GLAIVE,
    EVENT_GLAIVE_STORM,

    EVENT_MOON_BURN,
    EVENT_LUNAR_STRIKE,
    EVENT_LUNAR_BEACON,
    EVENT_LUNAR_FIRE,
    EVENT_EMBRACE,

    EVENT_INCORPOREAL_SHOT,
    EVENT_TWILIGHT_VOLLEY,
    EVENT_SHADOW_SHOT,
    EVENT_CALL_MOONTALON,
    EVENT_RAPID_SHOT
};

int32 const ActionMoonIsFull        = 100;

Position const ArenaCenter          = { 6190.06f, -1020.03f, 2899.55f, 0.0f };
float const ArenaRadius             = 45.0f;
float const FontRadius              = 25.0f;
uint32 const EnrageTime             = 12 * MINUTE * IN_MILLISECONDS;

// The line starts beyond the first of these places and goes to the second.
Position const MoonStart            = { 6169.41f, -1037.37f, 2899.55f, 0.0f };
Position const MoonEnd              = { 6210.92f, -1002.75f, 2899.55f, 0.0f };
uint32 const MoonTime               = 54;           // seconds
uint32 const FirstMoonTime          = 48;
uint8 const MoonLights              = 5;

// What all three have in common.
struct SisterAI : public ToSBossAI
{
    SisterAI(Creature* creature, uint8 activePhase) :
        ToSBossAI(creature, DATA_SISTERS_OF_THE_MOON, ArenaCenter, ArenaRadius), _activePhase(activePhase) { }

    void Reset() override
    {
        BossAI::Reset();
        _phase = 0;
        SetGhost(_activePhase != 1);
    }

    void JustEngagedWith(Unit* who) override
    {
        if (!BeginFight(who))
            return;

        for (Creature* sister : GetSisters())
            JoinFight(sister, who);
        BeginPhase(1);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        ToSBossAI::EnterEvadeMode(why);
        for (Creature* sister : GetSisters())
            LeaveFight(sister);
    }

    // One health for all three.
    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*mask*/) override
    {
        if (!damage || attacker == me)
            return;

        for (Creature* sister : GetSisters())
        {
            if (!sister->IsAlive())
                continue;

            if (damage >= me->GetHealth())
                KillForPlayers(sister, &ArenaCenter, ArenaRadius);
            else
                ShareDamage(sister, damage);
        }
    }

    void JustDied(Unit* killer) override
    {
        me->Dismount();
        me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
        ToSBossAI::JustDied(killer);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateFight(diff))
            return;

        events.Update(diff);
        EnrageAfter(EnrageTime, SPELL_ELUNES_EMPOWERMENT);
        uint8 const phase = me->HealthBelowPct(41) ? 3 : me->HealthBelowPct(71) ? 2 : 1;
        if (phase > _phase)
            BeginPhase(phase);

        Tick(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        RunEvents();
        if (IsActive())
            DoMeleeAttackIfReady();
    }

protected:
    virtual void ScheduleEvents() = 0;
    virtual void Tick(uint32 /*diff*/) { }

    bool IsActive() const
    {
        return _phase == _activePhase;
    }

    std::vector<Creature*> GetSisters() const
    {
        std::vector<Creature*> sisters;
        for (uint32 type : { DATA_KASPARIAN, DATA_LUNASPYRE, DATA_YATHAE })
            if (Creature* sister = FindCreature(instance, type))
                if (sister != me)
                    sisters.push_back(sister);

        return sisters;
    }

    // The one who stands in the font now.
    Creature* GetActiveSister() const
    {
        uint32 const types[] = { DATA_KASPARIAN, DATA_YATHAE, DATA_LUNASPYRE };
        return _phase ? FindCreature(instance, types[_phase - 1]) : nullptr;
    }

    // A ghost at the edge goes on around it; Kasparian leaps, the other two are simply somewhere else.
    void MoveAbout(float edge)
    {
        float const angle = ArenaCenter.GetAngle(me) + frand(1.5f, 3.14f);
        Position place = PointFrom(ArenaCenter, edge, angle);
        place.SetOrientation(Position::NormalizeOrientation(angle + float(M_PI)));
        if (_activePhase == 1)
            me->GetMotionMaster()->MoveJump(place, 25.0f, 12.0f);
        else
        {
            DoCastSelf(SPELL_INCORPOREAL_TELEPORT, true);
            SetAt(me, place);
        }
    }

    Player* PickTarget() const
    {
        return PickFarFighter(me, ArenaCenter, ArenaRadius);
    }

    uint8 _phase = 0;

private:
    void BeginPhase(uint8 phase)
    {
        bool const wasActive = IsActive();
        _phase = phase;
        events.Reset();
        me->InterruptNonMeleeSpells(false);
        if (IsActive() && phase > 1)
        {
            SetGhost(false);
            DoCastSelf(SPELL_INCORPOREAL_TELEPORT, true);
            SetAt(me, ArenaCenter);
            HoldByTank(me, ArenaCenter, ArenaRadius);
        }
        else if (wasActive)
        {
            SetGhost(true);
            scheduler.Schedule(2s, [this](TaskContext const& /*context*/)
            {
                if (me->IsInCombat())
                    MoveAbout(18.0f);
            });
        }

        ScheduleEvents();
    }

    // As a ghost she only casts: nobody can pick or hit her, and she goes after nobody.
    void SetGhost(bool ghost)
    {
        me->ApplyModFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE, ghost);
        me->SetReactState(ghost ? REACT_PASSIVE : REACT_AGGRESSIVE);
        me->SetCombatMovement(!ghost);
        if (ghost)
        {
            me->AttackStop();
            me->GetMotionMaster()->Clear();
            me->GetMotionMaster()->MoveIdle();
            me->RemoveAurasByType(SPELL_AURA_PERIODIC_DAMAGE);
        }
        me->RemoveAurasDueToSpell(ghost ? SPELL_CORPOREAL_GHOST : SPELL_LUNAR_GHOST);
        me->AddAura(ghost ? SPELL_LUNAR_GHOST : SPELL_CORPOREAL_GHOST, me);
    }

    uint8 const _activePhase;
};
}

// 118523 - Huntress Kasparian
struct boss_kasparian_dc : public SisterAI
{
    boss_kasparian_dc(Creature* creature) : SisterAI(creature, 1) { }

    void Reset() override
    {
        SisterAI::Reset();
        _moonSecond = 0;
        _moonLength = FirstMoonTime;
        _isMoonDarkening = true;
        _secondTimer = 0;
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spellInfo) override
    {
        // Only the line takes Discorporate away. A bot that is healed for a quarter only would die of it.
        if (spellInfo->Id == SpellFor(me, SPELL_MOON_GLAIVE) && IsBot(target))
            scheduler.Schedule(8s, [this, guid = target->GetGUID()](TaskContext const& /*context*/)
            {
                if (Player* player = GetFighter(me, guid))
                    RemoveAuraFor(player, SPELL_DISCORPORATE);
            });
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_MOVE_ABOUT:
                MoveAbout(18.0f);
                events.Repeat(20s, 35s);
                break;
            case EVENT_MOON_GLAIVE:
                DoCastVictim(SPELL_MOON_GLAIVE);
                events.Repeat(18s);
                break;
            case EVENT_TWILIGHT_GLAIVE:
                ThrowTwilightGlaive();
                events.Repeat(18s);
                break;
            case EVENT_SPECTRAL_GLAIVE:
                if (Player* target = PickTarget())
                {
                    me->SetFacingToObject(target);
                    DoCast(target, SPELL_SPECTRAL_GLAIVE);
                }
                events.Repeat(5s);
                break;
            case EVENT_GLAIVE_STORM:
                ThrowStorm(0, me->GetPosition());
                break;
            default:
                break;
        }
    }

protected:
    void ScheduleEvents() override
    {
        if (IsActive())
        {
            events.ScheduleEvent(EVENT_MOON_GLAIVE, 14s);
            events.ScheduleEvent(EVENT_TWILIGHT_GLAIVE, 20s);
            return;
        }

        events.ScheduleEvent(EVENT_SPECTRAL_GLAIVE, 5s);
        events.ScheduleEvent(EVENT_TWILIGHT_GLAIVE, 8s);
        events.ScheduleEvent(EVENT_MOVE_ABOUT, 20s);
    }

    void Tick(uint32 diff) override
    {
        _secondTimer += diff;
        if (_secondTimer < 1000)
            return;

        _secondTimer -= 1000;
        if (!_moonSecond)
            SendMoonLights();

        ShineOnPlayers(float(_moonSecond) / float(_moonLength));
        if (++_moonSecond < _moonLength)
            return;

        _moonSecond = 0;
        _moonLength = MoonTime;
        _isMoonDarkening = !_isMoonDarkening;
        DoAction(ActionMoonIsFull);
        for (Creature* sister : GetSisters())
            SendAction(sister, ActionMoonIsFull);
    }

    void EndFight() override
    {
        for (uint32 spellId : { SPELL_LIGHT_SIDE, SPELL_DARK_SIDE, SPELL_LUNAR_SUFFUSION, SPELL_UMBRA_SUFFUSION,
            SPELL_DISCORPORATE, SPELL_TWILIGHT_GLAIVE_TARGET })
            RemoveAuraFromPlayers(me, spellId);
    }

    void DoAction(int32 action) override
    {
        if (action == ActionMoonIsFull && (_phase == 3 || (_phase == 2 && IsHeroic())))
            events.ScheduleEvent(EVENT_GLAIVE_STORM, 500ms);
    }

private:
    // Lights on the line go along with it.
    void SendMoonLights()
    {
        float const way = MoonStart.GetAngle(&MoonEnd);
        for (uint8 i = 0; i < MoonLights; ++i)
        {
            float const side = (float(i) - float(MoonLights - 1) / 2.0f) * 9.0f;
            Position const from = PointFrom(MoonStart, side, way + float(M_PI) / 2.0f);
            Position const to = PointFrom(MoonEnd, side, way + float(M_PI) / 2.0f);
            if (Creature* light = PlaceMark(me, from, Milliseconds(_moonLength * 1000), LOOK_FONT_OF_ELUNE))
                light->GetMotionMaster()->MovePoint(0, to, FORCED_MOVEMENT_NONE,
                    from.GetExactDist2d(&to) / float(_moonLength), false);
        }
    }

    // On which side of the line does everybody stand, and since when.
    void ShineOnPlayers(float progress)
    {
        float const way = MoonStart.GetAngle(&MoonEnd);
        float const line = MoonStart.GetExactDist2d(&MoonEnd) * progress;
        for (Player* player : Fighters())
        {
            float const x = player->GetPositionX() - MoonStart.GetPositionX();
            float const y = player->GetPositionY() - MoonStart.GetPositionY();
            bool const isBehind = x * std::cos(way) + y * std::sin(way) < line;
            bool const isDark = isBehind == _isMoonDarkening;
            uint32 const side = isDark ? SPELL_DARK_SIDE : SPELL_LIGHT_SIDE;
            uint32 const other = isDark ? SPELL_LIGHT_SIDE : SPELL_DARK_SIDE;
            if (HasAuraFor(player, other))
            {
                for (uint32 spellId : { other, uint32(SPELL_LUNAR_SUFFUSION), uint32(SPELL_UMBRA_SUFFUSION),
                    uint32(SPELL_DISCORPORATE), uint32(SPELL_MOON_BURN) })
                    RemoveAuraFor(player, spellId);
                player->CastSpell(player, SpellFor(me, SPELL_ASTRAL_PURGE), true);
                if (!player->IsAlive())
                    continue;
            }

            if (!HasAuraFor(player, side))
                me->AddAura(SpellFor(me, side), player);
            else if (_moonSecond % 3 == 0)
                me->AddAura(SpellFor(me, isDark ? SPELL_UMBRA_SUFFUSION : SPELL_LUNAR_SUFFUSION), player);
        }
    }

    // The mark for three seconds, then the glaive flies to him and comes back.
    void ThrowTwilightGlaive()
    {
        std::vector<Player*> const targets = PickVictims(me, ArenaRadius, 1);
        if (targets.empty())
            return;

        me->AddAura(SpellFor(me, SPELL_TWILIGHT_GLAIVE_TARGET), targets.front());
        me->SetFacingToObject(targets.front());
        scheduler.Schedule(3s, [this, guid = targets.front()->GetGUID()](TaskContext const& /*context*/)
        {
            Player* target = GetFighter(me, guid);
            if (!target || !me->IsInCombat())
                return;

            Position const goal = target->GetPosition();
            auto const cut = [](Creature* huntress, Player* player)
            {
                StrikeSparing(huntress, player, SPELL_TWILIGHT_GLAIVE, 12);
            };
            SendWave(me, me->GetPosition(), goal, 25.0f, 2.5f, LOOK_TWILIGHT_GLAIVE, cut,
            [goal, cut](Creature* huntress)
            {
                SendWave(huntress, goal, huntress->GetPosition(), 25.0f, 2.5f, LOOK_TWILIGHT_GLAIVE, cut);
            });
        });
    }

    // One glaive across the font breaks into three, each of them into two.
    void ThrowStorm(uint8 size, Position const& from)
    {
        static uint32 const looks[] = { LOOK_GLAIVE_STORM_BIG, LOOK_GLAIVE_STORM_MEDIUM, LOOK_GLAIVE_STORM_SMALL };
        static uint8 const counts[] = { 1, 3, 2 };
        for (uint8 i = 0; i < counts[size]; ++i)
        {
            // To the other side of the font, never along its edge.
            Position const to = PointFrom(ArenaCenter, FontRadius, ArenaCenter.GetAngle(&from) + frand(2.1f, 4.2f));
            SendWave(me, from, to, 15.0f - 2.0f * size, 4.0f - float(size), looks[size],
                    [](Creature* huntress, Player* player)
            {
                StrikeSparing(huntress, player, SPELL_GLAIVE_STORM, 12);
            }, [this, size, to](Creature* /*huntress*/)
            {
                if (size < 2)
                    ThrowStorm(size + 1, to);
            });
        }
    }

    uint32 _moonSecond = 0;
    uint32 _moonLength = FirstMoonTime;
    uint32 _secondTimer = 0;
    bool _isMoonDarkening = true;
};

// 118518 - Priestess Lunaspyre
struct boss_lunaspyre_dc : public SisterAI
{
    boss_lunaspyre_dc(Creature* creature) : SisterAI(creature, 3) { }

    void Reset() override
    {
        SisterAI::Reset();
        me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_READY2H);
    }

    void JustDied(Unit* killer) override
    {
        Say(me, TEXT_LUNASPYRE_DEATH);
        SisterAI::JustDied(killer);
    }

    void DoAction(int32 action) override
    {
        if (action == ActionMoonIsFull && (_phase == 2 || (_phase == 1 && IsHeroic())))
            events.ScheduleEvent(EVENT_EMBRACE, 500ms);
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spellInfo) override
    {
        Player* player = target->ToPlayer();
        if (!player)
            return;

        if (spellInfo->Id == SpellFor(me, SPELL_MOON_BURN_CAST))
        {
            // Only the line takes it away: on a bot it ends by itself.
            if (Aura* burn = me->AddAura(SpellFor(me, SPELL_MOON_BURN), player))
                if (IsBot(player))
                    burn->SetDuration(10 * IN_MILLISECONDS);
        }
        else if (spellInfo->Id == SpellFor(me, SPELL_LUNAR_BEACON))
        {
            WeakenOnBot(player, SPELL_LUNAR_BEACON);
            scheduler.Schedule(6s, [this, guid = player->GetGUID()](TaskContext const& /*context*/)
            {
                CallBarrage(guid);
            }).Schedule(8s, [this, guid = player->GetGUID()](TaskContext const& /*context*/)
            {
                CallBarrage(guid);
            });
        }
        else if (spellInfo->Id == SpellFor(me, SPELL_LUNAR_FIRE))
            WeakenOnBot(player, SPELL_LUNAR_FIRE);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_MOVE_ABOUT:
                MoveAbout(23.0f);
                events.Repeat(20s, 40s);
                break;
            case EVENT_MOON_BURN:
                Say(me, TEXT_LUNASPYRE_MOON_BURN);
                DoCastSelf(SPELL_MOON_BURN_CAST);
                events.Repeat(24s);
                break;
            case EVENT_LUNAR_STRIKE:
                if (Player* target = PickTarget())
                {
                    me->SetFacingToObject(target);
                    DoCast(target, SPELL_LUNAR_STRIKE);
                }
                events.Repeat(5500ms);
                break;
            case EVENT_LUNAR_BEACON:
                if (Player* target = PickTarget())
                    DoCast(target, SPELL_LUNAR_BEACON);
                events.Repeat(22s);
                break;
            case EVENT_LUNAR_FIRE:
                DoCastVictim(SPELL_LUNAR_FIRE);
                RelieveTank(me, SPELL_LUNAR_FIRE, 2, ArenaRadius);
                events.Repeat(11s);
                break;
            case EVENT_EMBRACE:
                Say(me, TEXT_LUNASPYRE_EMBRACE_WARNING);
                Say(me, TEXT_LUNASPYRE_EMBRACE);
                Embrace();
                break;
            default:
                break;
        }
    }

protected:
    void ScheduleEvents() override
    {
        if (IsActive())
        {
            events.ScheduleEvent(EVENT_LUNAR_FIRE, 7s);
            events.ScheduleEvent(EVENT_MOON_BURN, 10s);
            events.ScheduleEvent(EVENT_LUNAR_BEACON, 18s);
            return;
        }

        events.ScheduleEvent(EVENT_LUNAR_STRIKE, 500ms);
        events.ScheduleEvent(EVENT_MOON_BURN, 10s);
        events.ScheduleEvent(EVENT_MOVE_ABOUT, 16s);
    }

    void EndFight() override
    {
        for (uint32 spellId : { SPELL_MOON_BURN, SPELL_LUNAR_BEACON, SPELL_LUNAR_FIRE, SPELL_EMBRACE_ENEMY })
            RemoveAuraFromPlayers(me, spellId);
        me->RemoveDynObject(SpellFor(me, SPELL_LUNAR_BARRAGE));
    }

private:
    // Half of the damage over time for a bot: healers of theirs wait until somebody has lost a part of his health.
    void WeakenOnBot(Player* player, uint32 spellId)
    {
        if (!IsBot(player))
            return;

        if (Aura* aura = GetAuraFor(player, spellId, me->GetGUID()))
            if (AuraEffect* effect = aura->GetEffect(EFFECT_0))
                effect->ChangeAmount(ValueOf(me, spellId) * aura->GetStackAmount() / 2);
    }

    // Where the marked one stands moonfire stays on the ground.
    void CallBarrage(ObjectGuid const& guid)
    {
        if (Player* player = GetFighter(me, guid))
            if (me->IsInCombat())
                CastAt(me, player->GetPosition(), SPELL_LUNAR_BARRAGE);
    }

    // A shield on the sister in the font, and some players who can not be healed until enough healing is lost in them.
    // What is left of both after twelve seconds bursts.
    void Embrace()
    {
        uint32 const shield = me->CountPctFromMaxHealth(2);
        Creature* sister = GetActiveSister();
        if (sister)
            if (Aura* aura = me->AddAura(SpellFor(me, SPELL_EMBRACE_FRIEND), sister))
                if (AuraEffect* effect = aura->GetEffect(EFFECT_0))
                    effect->ChangeAmount(int32(shield));

        int32 const ward = Scaled(ByMode(me, 2000000.0f, 2250000.0f));
        GuidVector warded;
        for (Player* player : PickVictims(me, ArenaRadius, ByRaidSize(me, 2, 5)))
            if (Aura* aura = me->AddAura(SpellFor(me, SPELL_EMBRACE_ENEMY), player))
                if (AuraEffect* effect = aura->GetEffect(EFFECT_0))
                {
                    effect->ChangeAmount(ward);
                    warded.push_back(player->GetGUID());
                }

        scheduler.Schedule(11500ms, [this, shield, warded, guid = sister ? sister->GetGUID() : ObjectGuid::Empty]
            (TaskContext const& /*context*/)
        {
            if (!me->IsInCombat())
                return;

            if (Creature* shielded = ObjectAccessor::GetCreature(*me, guid))
                if (int32 const left = TakeAway(shielded, SPELL_EMBRACE_FRIEND))
                {
                    // The whole shield would take six tenths of everybody's health.
                    float const part = float(left) / float(shield);
                    DoCastSelf(SPELL_LUNAR_DETONATION, true);
                    for (Player* player : Fighters())
                        StrikeFor(me, player, SPELL_LUNAR_DETONATION,
                            SpareBot(player, int32(player->CountPctFromMaxHealth(60) * part), _botHitPct));
                }

            for (ObjectGuid const& wardedGuid : warded)
                if (Player* player = GetFighter(me, wardedGuid))
                    if (int32 const left = TakeAway(player, SPELL_EMBRACE_ENEMY))
                    {
                        // Its own spell looks for friends as well: the picture of the other burst.
                        ShowBlast(me, player->GetPosition(), SPELL_LUNAR_DETONATION);
                        for (Player* hit : GetFighters(me->GetMap(), player->GetPosition(), 8.0f))
                            StrikeFor(me, hit, SPELL_UMBRA_DETONATION, SpareBot(hit, left, 15));
                    }
        });
    }

    // What is left of a shield; 0 if it is gone.
    int32 TakeAway(Unit* unit, uint32 spellId) const
    {
        Aura* aura = GetAuraFor(unit, spellId, me->GetGUID());
        AuraEffect const* effect = aura ? aura->GetEffect(EFFECT_0) : nullptr;
        int32 const left = effect ? std::max(effect->GetAmount(), 0) : 0;
        if (aura)
            aura->Remove();

        return left;
    }

};

// 118374 - Captain Yathae Moonstrike
struct boss_yathae_dc : public SisterAI
{
    boss_yathae_dc(Creature* creature) : SisterAI(creature, 2) { }

    void Reset() override
    {
        SisterAI::Reset();
        _rapidTarget.Clear();
        SetWeapon(true);
    }

    void DoAction(int32 action) override
    {
        if (action == ActionMoonIsFull && (_phase == 1 || (_phase == 3 && IsHeroic())))
            events.ScheduleEvent(EVENT_INCORPOREAL_SHOT, 500ms);
    }

    void OnSpellCast(SpellInfo const* spellInfo) override
    {
        BossAI::OnSpellCast(spellInfo);
        if (spellInfo->Id == SpellFor(me, SPELL_CALL_MOONTALON))
            me->SummonCreature(NPC_MOONTALON, PointFrom(me->GetPosition(), 6.0f, me->GetOrientation()),
                TEMPSUMMON_CORPSE_TIMED_DESPAWN, 20 * IN_MILLISECONDS);
    }

    void SpellHitTarget(Unit* /*target*/, SpellInfo const* spellInfo) override
    {
        // Every half second of the channel one arrow at the one she has marked.
        if (spellInfo->Id == SpellFor(me, SPELL_RAPID_SHOT_TICK))
            if (Player* player = GetFighter(me, _rapidTarget))
                me->CastSpell(player, SPELL_RAPID_SHOT, true);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        _botHitPct = 30;
        switch (eventId)
        {
            case EVENT_MOVE_ABOUT:
                MoveAbout(_phase == 1 ? 18.0f : 23.0f);
                events.Repeat(18s);
                break;
            case EVENT_INCORPOREAL_SHOT:
                AimIncorporealShot();
                break;
            case EVENT_TWILIGHT_VOLLEY:
                Say(me, TEXT_YATHAE_VOLLEY);
                if (Player* target = PickTarget())
                {
                    me->SetFacingToObject(target);
                    DoCast(target, SPELL_TWILIGHT_VOLLEY);
                }
                events.Repeat(IsActive() ? 15s : 20s);
                break;
            case EVENT_SHADOW_SHOT:
                if (Player* target = PickTarget())
                {
                    me->SetFacingToObject(target);
                    DoCast(target, SPELL_SHADOW_SHOT, true);
                }
                events.Repeat(5500ms);
                break;
            case EVENT_CALL_MOONTALON:
                DoCastSelf(SPELL_CALL_MOONTALON);
                break;
            case EVENT_RAPID_SHOT:
                if (Player* target = PickTarget())
                {
                    Say(me, TEXT_YATHAE_RAPID_SHOT);
                    _rapidTarget = target->GetGUID();
                    _botHitPct = 5;         // ten arrows on the same one
                    me->AddAura(SpellFor(me, SPELL_RAPID_SHOT_MARK), target);
                    me->SetFacingToObject(target);
                    DoCastSelf(SPELL_RAPID_SHOT_CHANNEL);
                }
                events.Repeat(18s);
                break;
            default:
                break;
        }
    }

protected:
    void ScheduleEvents() override
    {
        SetWeapon(!IsActive());
        switch (_phase)
        {
            case 1:
                events.ScheduleEvent(EVENT_SHADOW_SHOT, 5s);
                events.ScheduleEvent(EVENT_MOVE_ABOUT, 5s);
                events.ScheduleEvent(EVENT_TWILIGHT_VOLLEY, 16s);
                break;
            case 2:
                events.ScheduleEvent(EVENT_CALL_MOONTALON, 6s);
                events.ScheduleEvent(EVENT_TWILIGHT_VOLLEY, 12s);
                events.ScheduleEvent(EVENT_RAPID_SHOT, 18s);
                break;
            default:
                events.ScheduleEvent(EVENT_SHADOW_SHOT, 5s);
                events.ScheduleEvent(EVENT_TWILIGHT_VOLLEY, 28s);
                break;
        }
    }

    void EndFight() override
    {
        for (uint32 spellId : { SPELL_INCORPOREAL_SHOT_MARK, SPELL_RAPID_SHOT_MARK })
            RemoveAuraFromPlayers(me, spellId);
        me->RemoveDynObject(SpellFor(me, SPELL_TWILIGHT_VOLLEY));
        SetBeam(me, ObjectGuid::Empty, 0);
    }

private:
    void SetWeapon(bool isBow)
    {
        me->SetSheath(isBow ? SHEATH_STATE_RANGED : SHEATH_STATE_MELEE);
        me->SetUInt32Value(UNIT_NPC_EMOTESTATE, isBow ? EMOTE_STATE_READY_BOW : EMOTE_ONESHOT_NONE);
    }

    // Six seconds of aiming at one player, then everybody in the line shares the shot.
    void AimIncorporealShot()
    {
        std::vector<Player*> const targets = PickVictims(me, ArenaRadius, 1);
        if (targets.empty())
            return;

        Player* target = targets.front();
        Say(me, TEXT_YATHAE_SHOT_WARNING, target);
        me->AddAura(SpellFor(me, SPELL_INCORPOREAL_SHOT_MARK), target);
        SetBeam(me, target->GetGUID(), SPELL_INCORPOREAL_SHOT_MARK);
        scheduler.Schedule(6s, [this, guid = target->GetGUID()](TaskContext const& /*context*/)
        {
            SetBeam(me, ObjectGuid::Empty, 0);
            Player* aim = GetFighter(me, guid);
            if (!aim || !me->IsInCombat())
                return;

            RemoveAuraFor(aim, SPELL_INCORPOREAL_SHOT_MARK);
            me->CastSpell(aim, SPELL_INCORPOREAL_SHOT_LOOK, true);
            float const angle = me->GetAngle(aim);
            float const reach = me->GetExactDist2d(aim);
            std::vector<Player*> hit;
            for (Player* player : Fighters())
                if (player == aim || IsBot(player) || (me->GetExactDist2d(player) <= reach
                    && DistanceToRay(me->GetPosition(), angle, player->GetPosition()) <= 2.5f))
                    hit.push_back(player);

            // The data has lost its only effect.
            int32 const share = Scaled(ByMode(me, 12500000.0f, 13750000.0f)) / int32(hit.size());
            bool const isTooFew = hit.size() < 6;
            for (Player* player : hit)
                StrikeFor(me, player, SPELL_INCORPOREAL_SHOT, SpareBot(player, share, _botHitPct));

            if (isTooFew)
                for (Player* player : Fighters())
                    StrikeFor(me, player, SPELL_INCORPOREAL_SHOT_ALL,
                        SpareBot(player, Scaled(ByMode(me, 1790000.0f, 2510000.0f)), _botHitPct));
        });
    }

    ObjectGuid _rapidTarget;
};

// 119205 - Moontalon
struct npc_tos_moontalon_dc : public ScriptedAI
{
    npc_tos_moontalon_dc(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _screechTimer = 3000;
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        if (me->HealthBelowPct(26))
        {
            if (_screechTimer <= diff)
            {
                _screechTimer = 6000;
                DoCastSelf(SPELL_DEATHLY_SCREECH, true);
            }
            else
                _screechTimer -= diff;
        }

        DoMeleeAttackIfReady();
    }

private:
    uint32 _screechTimer = 3000;
};

void AddSC_boss_sisters_of_the_moon_dc()
{
    RegisterToSCreatureAI(boss_kasparian_dc);
    RegisterToSCreatureAI(boss_lunaspyre_dc);
    RegisterToSCreatureAI(boss_yathae_dc);
    RegisterToSCreatureAI(npc_tos_moontalon_dc);
}
