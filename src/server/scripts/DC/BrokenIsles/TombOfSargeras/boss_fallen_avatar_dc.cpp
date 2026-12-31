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
 * Tomb of Sargeras: Fallen Avatar.
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/TombOfSargeras/boss_FallenAvatar.cpp), GPL-2.0-or-later like
 * TrinityCore, on which it is built.
 *
 *   boss_fallen_avatar_dc              creature 116939
 *   npc_tos_avatar_maiden_dc           creature 117264
 *
 * The fight: the Avatar stands bound in the upper hall and draws power out of pylons. The corrupted Maiden of Valor at
 * his side can be led into their beams: she takes the power instead, and when she is full she begins to cleanse the
 * hall. Whoever breaks her shield in time makes her lose a quarter of her health. When she is dead, when he is full or
 * when he is nearly beaten, he takes what life is left in her, breaks the floor and falls with the raid into the depth.
 * There he burns everybody, marks players and tears the ground open under himself.
 *
 * DC deltas vs LegionCore:
 *   * Both floors are part of the map and stay whole; in Legion they are objects that break, on which bots have no way
 *     to walk. The script sets the raid down on the lower one. Where Rupture Realities broke pieces out of it, it
 *     leaves a pool of fel fire that lies until the end of the fight. On heroic he grows stronger in it like in the
 *     lava.
 *   * Without a player as her tank the Maiden walks into the beam by herself and stands there. The two tanks of the
 *     raid are kept apart, one for each of them.
 *   * Unbound Chaos follows up to twelve players, humans first, and a bot is only hurt by what falls behind itself.
 *   * In a raid of bots the fissures of the Touch of Sargeras open under somebody, so that they are taken.
 *   * No tainted pylons, no Rain of the Destroyer (both Mythic), no scenes after the victory.
 */

#include "GameTime.h"
#include "PlayerMovementMgr.h"
#include "tomb_of_sargeras_dc.h"

using namespace TombOfSargeras;
using namespace DCLegionToS;

namespace
{
enum AvatarSpells
{
    // The upper hall
    SPELL_AWAKEN                    = 240897,
    SPELL_SWORD_AURA                = 235582,
    SPELL_RIPPLE_OF_DARKNESS        = 236528,
    SPELL_DESOLATE                  = 236494,
    SPELL_UNBOUND_CHAOS             = 234057,       // the cast
    SPELL_UNBOUND_CHAOS_MARK        = 234059,
    SPELL_UNBOUND_CHAOS_FALL        = 239482,
    SPELL_UNBOUND_CHAOS_HIT         = 234062,
    SPELL_SHADOWY_BLADES            = 236573,       // the cast
    SPELL_SHADOWY_BLADES_LOOK       = 236577,
    SPELL_SHADOWY_BLADES_AIM        = 236571,
    SPELL_SHADOWY_BLADES_MARK       = 237666,
    SPELL_SHADOWY_BLADES_HIT        = 240970,
    SPELL_LINGERING_DARKNESS_POOL   = 236604,       // heroic
    SPELL_LINGERING_DARKNESS        = 239212,
    SPELL_RUPTURE_REALITIES         = 239132,       // its blow is dealt by the script (SPELL_FIX)
    SPELL_TOUCH_OF_SARGERAS         = 239207,       // heroic; the cast
    LOOK_TOUCH_OF_SARGERAS          = 240827,
    SPELL_TOUCH_OF_SARGERAS_LOOK    = 240834,
    SPELL_TOUCH_OF_SARGERAS_TAKEN   = 239058,
    SPELL_TOUCH_OF_SARGERAS_MISSED  = 239287,

    // Pylons and the Maiden of Valor
    SPELL_CORRUPTED_MATRIX          = 233556,
    SPELL_PYLON_BEAM                = 238244,
    SPELL_PYLON_BEAM_MAIDEN         = 238335,
    SPELL_MATRIX_EMPOWERMENT        = 233961,
    SPELL_CLEANSING_PROTOCOL        = 233856,
    SPELL_CLEANSING_PROTOCOL_SHIELD = 241008,
    SPELL_MALFUNCTION               = 233739,

    // The fall and the lower hall
    SPELL_CONSUME                   = 240594,
    SPELL_ANNIHILATION              = 235597,
    SPELL_SEAR                      = 234179,       // the icon on him
    SPELL_SEAR_HIT                  = 234180,
    SPELL_DARK_MARK                 = 239739,
    SPELL_DARK_MARK_HIT             = 239742,
    SPELL_RUPTURE_REALITIES_LOWER   = 235572,       // its blow is dealt by the script (SPELL_FIX)
    SPELL_FEL_FIRE_POOL             = 239267,
    SPELL_FEL_FIRE                  = 240262,
    SPELL_FEL_INFUSION              = 236684,       // heroic
    LOOK_BLACK_WINDS                = 239418,       // heroic
    SPELL_BLACK_WINDS               = 242017,

    BERSERK                         = 64238         // stock
};

enum AvatarTexts
{
    TEXT_AGGRO                      = 0,
    TEXT_CHAOS                      = 1,
    TEXT_BLADES                     = 2,
    TEXT_WARN_RUPTURE               = 3,
    TEXT_RUPTURE                    = 4,
    TEXT_ANNIHILATION               = 5,
    TEXT_DEATH                      = 6,

    // Maiden of Valor
    TEXT_WARN_PROTOCOL              = 0,
    TEXT_PROTOCOL                   = 1
};

enum AvatarEvents
{
    EVENT_ENERGY                    = 1,
    EVENT_PYLON,
    EVENT_DESOLATE,
    EVENT_CHAOS,
    EVENT_BLADES,
    EVENT_RUPTURE,
    EVENT_TOUCH,
    EVENT_CONSUME,
    EVENT_FALL,
    EVENT_SEAR,
    EVENT_DARK_MARK,
    EVENT_WINDS,

    // Maiden of Valor
    EVENT_LOOK_AROUND
};

Position const ArenaCenter          = { 6595.0f, -795.0f, 1663.6f, 3.14f };
float const ArenaRadius             = 95.0f;
Position const MaidenPlace          = { 6583.50f, -771.65f, 1663.67f, 3.04f };
Position const LowerCenter          = { 6600.0f, -795.0f, 1510.0f, 3.14f };
float const LowerReach              = 38.0f;        // so far from the centre somebody lands
float const LowerSpotRing           = 26.0f;
Position const WayIn                = { 6502.62f, -795.02f, 1663.58f, 0.0f };
Position const KiljaedenWatch       = { 6722.0f, -795.0f, 1517.3f, 3.14f };
float const BetweenFloors           = 1600.0f;

Position const BladePlaces[] =
{
    { 6594.51f, -806.92f, 1663.58f, 0.0f },
    { 6589.36f, -794.80f, 1663.58f, 0.0f },
    { 6597.37f, -779.48f, 1663.58f, 0.0f },
    { 6551.39f, -737.23f, 1663.58f, 0.0f },
    { 6529.41f, -771.28f, 1663.58f, 0.0f }
};

Position const FissurePlaces[] =
{
    { 6551.96f, -805.34f, 1663.58f, 0.0f },
    { 6573.08f, -756.50f, 1663.58f, 0.0f },
    { 6578.23f, -779.93f, 1663.58f, 0.0f },
    { 6578.44f, -832.90f, 1663.58f, 0.0f },
    { 6583.62f, -812.65f, 1663.58f, 0.0f },
    { 6562.11f, -794.26f, 1663.58f, 0.0f },
    { 6554.01f, -767.29f, 1663.58f, 0.0f },
    { 6589.62f, -756.13f, 1663.58f, 0.0f }
};

uint32 const EnrageTime             = 10 * MINUTE * IN_MILLISECONDS;
uint32 const MatrixCastTime         = 10000;
uint32 const MatrixTime             = 39500;
float const FissureRadius           = 6.0f;
float const LavaRadius              = 10.0f;
float const WindRadius              = 6.0f;
}

// 116939 - Fallen Avatar
struct boss_fallen_avatar_dc : public ToSBossAI
{
    boss_fallen_avatar_dc(Creature* creature) :
        ToSBossAI(creature, DATA_FALLEN_AVATAR, ArenaCenter, ArenaRadius) { }

    void Reset() override
    {
        BossAI::Reset();
        me->SetReactState(REACT_AGGRESSIVE);
        me->SetCombatMovement(false);
        me->SetDisableGravity(true);
        SetEnergy(me, 0);
        _energy = 0;
        _infusions = 0;
        _isUnchained = false;
        _isFalling = false;
        _matrixTimer = 0;
        _beamTimer = 0;
        _pylon.Clear();
        _beamTarget.Clear();
        _maiden.Clear();
        _chaos.clear();
        _lava.clear();
        if (_isAwake)
            me->AddAura(SPELL_SWORD_AURA, me);
        if (me->IsAlive())
            me->SummonCreature(NPC_AVATAR_MAIDEN, MaidenPlace, TEMPSUMMON_MANUAL_DESPAWN);
    }

    // Kil'jaeden wakes him when the raid comes in.
    void MoveInLineOfSight(Unit* who) override
    {
        if (!_isAwake && who->IsPlayer() && me->IsAlive() && me->IsWithinDist(who, 100.0f))
            WakeUp();

        BossAI::MoveInLineOfSight(who);
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
        if (summon->GetEntry() == NPC_AVATAR_MAIDEN)
            _maiden = summon->GetGUID();
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        if (summon->GetEntry() == NPC_AVATAR_MAIDEN && me->IsInCombat())
            BeginToConsume();
    }

    void JustEngagedWith(Unit* who) override
    {
        if (!BeginFight(who))
            return;

        Say(me, TEXT_AGGRO);
        JoinFight(GetMaiden(), who);
        events.ScheduleEvent(EVENT_PYLON, 1s);
        events.ScheduleEvent(EVENT_ENERGY, 4s, 5s);
        events.ScheduleEvent(EVENT_CHAOS, 7s);
        events.ScheduleEvent(EVENT_DESOLATE, 13s);
        events.ScheduleEvent(EVENT_BLADES, 30s);
        events.ScheduleEvent(EVENT_RUPTURE, 38s);
        if (IsHeroicMap(me))
            events.ScheduleEvent(EVENT_TOUCH, 15s);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        if (me->GetPositionZ() < BetweenFloors)
        {
            SetAt(me, me->GetHomePosition());
            for (Player* player : Fighters())
                if (player->GetPositionZ() < BetweenFloors)
                    SetDown(player, WayIn);
        }

        ToSBossAI::EnterEvadeMode(why);
    }

    void JustDied(Unit* killer) override
    {
        Say(me, TEXT_DEATH);
        ToSBossAI::JustDied(killer);
    }

    // He cannot be beaten before he has fallen into the lower hall.
    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*mask*/) override
    {
        if (!me->IsInCombat() || (_isUnchained && !_isFalling))
            return;

        damage = std::min<uint32>(damage, me->GetHealth() - 1);
        if (me->HealthBelowPctDamaged(20, damage))
            BeginToConsume();
    }

    void OnSpellCast(SpellInfo const* spellInfo) override
    {
        BossAI::OnSpellCast(spellInfo);
        if (spellInfo->Id == SpellFor(me, SPELL_RUPTURE_REALITIES))
            RuptureRealities(SPELL_RUPTURE_REALITIES);
        else if (spellInfo->Id == SpellFor(me, SPELL_RUPTURE_REALITIES_LOWER))
        {
            RuptureRealities(SPELL_RUPTURE_REALITIES_LOWER);
            BreakGround();
        }
        else if (spellInfo->Id == SpellFor(me, SPELL_TOUCH_OF_SARGERAS))
            OpenFissures();
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateFight(diff))
            return;

        events.Update(diff);
        EnrageAfter(EnrageTime, BERSERK);
        FeedMatrix(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        RunEvents();
        if (!_isFalling)
            DoMeleeAttackIfReady();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_ENERGY:
                if (_isUnchained)
                {
                    GainEnergy(3);
                    if (_energy >= 100)
                    {
                        GainEnergy(-100);
                        Say(me, TEXT_WARN_RUPTURE);
                        Say(me, TEXT_RUPTURE);
                        DoCastSelf(SPELL_RUPTURE_REALITIES_LOWER);
                    }
                    events.Repeat(1s);
                    break;
                }

                if (me->GetVictim() && !me->IsWithinMeleeRange(me->GetVictim())
                    && !TurnToSomebodyInReach(me, ArenaCenter, ArenaRadius))
                    DoCastSelf(SPELL_RIPPLE_OF_DARKNESS);
                events.Repeat(4s, 5s);
                // Last, because it may be the point that ends this phase and clears the events.
                GainEnergy(1);
                break;
            case EVENT_PYLON:
                LightPylon();
                events.Repeat(50s);
                break;
            case EVENT_DESOLATE:
                DoCastVictim(SPELL_DESOLATE);
                scheduler.Schedule(1500ms, [this](TaskContext const& /*context*/)
                {
                    if (me->IsInCombat())
                        RelieveTank(me, SPELL_DESOLATE, 2, ArenaRadius);
                });
                events.Repeat(13s);
                break;
            case EVENT_CHAOS:
                Say(me, TEXT_CHAOS);
                DoCastSelf(SPELL_UNBOUND_CHAOS);
                UnbindChaos();
                events.Repeat(35s, 47s);
                break;
            case EVENT_BLADES:
                Say(me, TEXT_BLADES);
                DoCastSelf(SPELL_SHADOWY_BLADES);
                CallBlades();
                events.Repeat(34s, 49s);
                break;
            case EVENT_RUPTURE:
                Say(me, TEXT_WARN_RUPTURE);
                Say(me, TEXT_RUPTURE);
                DoCastSelf(SPELL_RUPTURE_REALITIES);
                events.Repeat(60s);
                break;
            case EVENT_TOUCH:
                DoCastSelf(SPELL_TOUCH_OF_SARGERAS);
                events.Repeat(45s);
                break;
            case EVENT_CONSUME:
                Consume();
                break;
            case EVENT_FALL:
                Fall();
                break;
            case EVENT_SEAR:
                Sear();
                events.Repeat(2s);
                break;
            case EVENT_DARK_MARK:
                MarkPlayers();
                events.Repeat(34s);
                break;
            case EVENT_WINDS:
                CallWind();
                events.Repeat(3s);
                break;
            default:
                break;
        }
    }

protected:
    void EndFight() override
    {
        EndBeam();
        for (uint32 spellId : { SPELL_DESOLATE, SPELL_UNBOUND_CHAOS_MARK, SPELL_SHADOWY_BLADES_MARK, SPELL_DARK_MARK,
            SPELL_BLACK_WINDS, SPELL_LINGERING_DARKNESS, SPELL_FEL_FIRE })
            RemoveAuraFromPlayers(me, spellId);
        _chaos.clear();
    }

private:
    static void SetDown(Player* player, Position const& goal)
    {
        player->NearTeleportTo(goal.GetPositionX(), goal.GetPositionY(), goal.GetPositionZ() + 0.5f,
            goal.GetOrientation());
        player->GetMovementMgr().SetFallInformation(uint32(GameTime::GetGameTime().count()),
            goal.GetPositionZ() + 0.5f);
    }

    Creature* GetMaiden() const
    {
        Creature* maiden = me->GetMap()->GetCreature(_maiden);
        return maiden && maiden->IsAlive() ? maiden : nullptr;
    }

    void WakeUp()
    {
        _isAwake = true;
        Creature* kiljaeden = me->FindNearestCreature(NPC_KILJAEDEN_AVATAR, 150.0f);
        if (kiljaeden)
            kiljaeden->CastSpell(me, SPELL_AWAKEN, false);

        scheduler.Schedule(5s, [this](TaskContext const& /*context*/)
        {
            if (me->IsAlive() && me->GetPositionZ() > BetweenFloors)
                me->AddAura(SPELL_SWORD_AURA, me);
        });
        // He watches the rest from the way that leads on.
        scheduler.Schedule(9s, [this](TaskContext const& /*context*/)
        {
            if (Creature* watcher = me->FindNearestCreature(NPC_KILJAEDEN_AVATAR, 150.0f))
                SetAt(watcher, KiljaedenWatch);
        });
    }

    void GainEnergy(int32 amount)
    {
        _energy = std::clamp(_energy + amount, 0, 100);
        SetEnergy(me, _energy);
        if (_energy >= 100 && !_isUnchained)
            BeginToConsume();
    }

    // One pylon after the other, never the same twice.
    void LightPylon()
    {
        std::list<Creature*> pylons;
        me->GetCreatureListWithEntryInGrid(pylons, NPC_CONTAINMENT_PYLON, 120.0f);
        pylons.remove_if([this](Creature* pylon)
        {
            return pylon->GetGUID() == _pylon;
        });
        EndBeam();
        if (pylons.empty())
            return;

        Creature* pylon = Acore::Containers::SelectRandomContainerElement(pylons);
        _pylon = pylon->GetGUID();
        _matrixTimer = MatrixCastTime + MatrixTime;
        _beamTimer = 0;
        pylon->CastSpell(pylon, SPELL_CORRUPTED_MATRIX, false);
        if (Creature* maiden = GetMaiden())
            maiden->AI()->SetGUID(_pylon);
    }

    // The beam feeds whoever stands in it: him, or the Maiden in front of him.
    void FeedMatrix(uint32 diff)
    {
        if (!_matrixTimer || _isUnchained)
            return;

        Creature* pylon = me->GetMap()->GetCreature(_pylon);
        if (!pylon || _matrixTimer <= diff)
        {
            EndBeam();
            return;
        }

        _matrixTimer -= diff;
        _beamTimer += diff;
        if (_matrixTimer > MatrixTime || _beamTimer < 1000)
            return;

        _beamTimer = 0;
        Creature* maiden = GetMaiden();
        Position const origin = pylon->GetPosition();
        bool const isShielded = maiden && maiden->GetExactDist2d(&origin) < me->GetExactDist2d(&origin)
            && DistanceToRay(origin, pylon->GetAngle(me), maiden->GetPosition()) <= 3.0f;
        ObjectGuid const target = isShielded ? _maiden : me->GetGUID();
        if (target != _beamTarget)
        {
            _beamTarget = target;
            SetBeam(pylon, target, isShielded ? SPELL_PYLON_BEAM_MAIDEN : SPELL_PYLON_BEAM);
        }

        if (isShielded)
            maiden->AI()->DoAction(ACTION_CAST_ONE);
        else
            GainEnergy(2);
    }

    void EndBeam()
    {
        _matrixTimer = 0;
        _beamTarget.Clear();
        if (Creature* pylon = me->GetMap()->GetCreature(_pylon))
        {
            pylon->InterruptNonMeleeSpells(false);
            pylon->RemoveAurasDueToSpell(SpellFor(me, SPELL_CORRUPTED_MATRIX));
            SetBeam(pylon, ObjectGuid::Empty, 0);
        }
    }

    // Who is marked leaves a trail; every part of it bursts a moment later.
    void UnbindChaos()
    {
        _chaos.clear();
        for (Player* player : PickCarriers(me, ArenaRadius, ByRaidSize(me, 8, 12)))
        {
            me->AddAura(SpellFor(me, SPELL_UNBOUND_CHAOS_MARK), player);
            _chaos.push_back(player->GetGUID());
        }

        scheduler.Schedule(1s, [this](TaskContext context)
        {
            if (!me->IsInCombat() || _isUnchained)
                return;

            for (ObjectGuid const& guid : _chaos)
                if (Player* player = GetFighter(me, guid))
                    DropChaos(player);
            if (context.GetRepeatCounter() < 3)
                context.Repeat(1s);
        });
    }

    void DropChaos(Player* player)
    {
        Position const place = player->GetPosition();
        ObjectGuid const guid = player->GetGUID();
        MarkTarget(me, place, 1500ms, SPELL_UNBOUND_CHAOS_FALL);
        scheduler.Schedule(1500ms, [this, place, guid](TaskContext const& /*context*/)
        {
            if (!me->IsInCombat())
                return;

            ShowBlast(me, place, SPELL_UNBOUND_CHAOS_HIT);
            for (Player* victim : GetFighters(me->GetMap(), place, 5.0f))
                if (std::abs(victim->GetPositionZ() - place.GetPositionZ()) < 15.0f
                    && (!IsBot(victim) || victim->GetGUID() == guid))
                    StrikeSparing(me, victim, SPELL_UNBOUND_CHAOS_HIT, 6);
        });
    }

    void CallBlades()
    {
        uint32 index = 0;
        for (Player* player : PickVictims(me, ArenaRadius, ByRaidSize(me, 3, 5)))
        {
            Creature* blade = me->SummonCreature(NPC_CORRUPTED_BLADE, BladePlaces[index++],
                TEMPSUMMON_TIMED_DESPAWN, 9 * IN_MILLISECONDS);
            if (!blade)
                continue;

            MakeProp(blade);
            ShowLook(blade, SPELL_SHADOWY_BLADES_LOOK);
            FaceNow(blade, player);
            me->AddAura(SPELL_SHADOWY_BLADES_MARK, player);
            blade->CastSpell(player, SPELL_SHADOWY_BLADES_AIM, false);
            scheduler.Schedule(5s, [this, bladeGuid = blade->GetGUID(), guid = player->GetGUID()](
                TaskContext const& /*context*/)
            {
                Creature* aimed = me->GetMap()->GetCreature(bladeGuid);
                Player* target = GetFighter(me, guid);
                if (aimed && target && me->IsInCombat() && !_isUnchained)
                    ThrowBlade(aimed, target);
            });
        }
    }

    // It flies through its target to the other end of the hall. Whoever stands in its way bursts with everybody around.
    void ThrowBlade(Creature* blade, Player* target)
    {
        Position const origin = blade->GetPosition();
        float const angle = blade->GetAngle(target);
        blade->GetMotionMaster()->MovePoint(0, PointFrom(origin, 80.0f, angle), FORCED_MOVEMENT_NONE, 60.0f, false);

        std::vector<Position> places;
        for (Player* player : Fighters())
            if (DistanceToRay(origin, angle, player->GetPosition()) <= 2.5f)
            {
                places.push_back(player->GetPosition());
                ShowBlast(me, player->GetPosition(), SPELL_SHADOWY_BLADES_HIT);
                if (IsHeroicMap(me) && places.size() <= 3)
                    PlacePool(me, player->GetPosition(), 7.0f, 30s, SPELL_LINGERING_DARKNESS_POOL,
                        SPELL_LINGERING_DARKNESS, 3);
            }

        float const radius = ByMode(me, 10.0f, 7.0f);
        int32 const damage = ValueOf(me, SPELL_SHADOWY_BLADES_HIT, EFFECT_1);
        for (Player* player : Fighters())
            if (std::ranges::any_of(places, [player, radius](Position const& place)
                { return player->IsWithinDist2d(&place, radius); }))
                StrikeFor(me, player, SPELL_SHADOWY_BLADES_HIT, SpareBot(player, damage, 15));
    }

    // The farther away, the better.
    void RuptureRealities(uint32 spellId)
    {
        float const damage = ByMode(me, 6475000.0f, 9250000.0f);
        for (Player* player : Fighters())
        {
            float const reach = std::max(40.0f - me->GetExactDist2d(player), 0.0f) / 40.0f;
            StrikeFor(me, player, spellId, SpareBot(player, Scaled(damage * (0.1f + 0.9f * reach)), 40));
        }
    }

    // Three fissures. Whoever stands in one takes its blow with the others in it; one nobody is in hits the whole raid.
    void OpenFissures()
    {
        std::vector<Position> places;
        if (IsMostlyBots(me->GetMap()))
            for (Player* player : PickVictims(me, ArenaRadius, 3))
                places.push_back(player->GetPosition());
        else
        {
            places.assign(std::begin(FissurePlaces), std::end(FissurePlaces));
            Acore::Containers::RandomResize(places, 3);
        }

        for (Position const& place : places)
        {
            if (Creature* fissure = PlaceMark(me, place, 11s, LOOK_TOUCH_OF_SARGERAS))
                ShowLook(fissure, SPELL_TOUCH_OF_SARGERAS_LOOK);
            scheduler.Schedule(11s, [this, place](TaskContext const& /*context*/)
            {
                if (me->IsInCombat() && !_isUnchained)
                    CloseFissure(place);
            });
        }
    }

    void CloseFissure(Position const& place)
    {
        std::vector<Player*> const inside = GetFighters(me->GetMap(), place, FissureRadius);
        if (inside.empty())
        {
            ShowBlast(me, place, SPELL_TOUCH_OF_SARGERAS_MISSED);
            for (Player* player : Fighters())
                StrikeSparing(me, player, SPELL_TOUCH_OF_SARGERAS_MISSED, 25);
            return;
        }

        ShowBlast(me, place, SPELL_TOUCH_OF_SARGERAS_TAKEN);
        int32 const share = ValueOf(me, SPELL_TOUCH_OF_SARGERAS_TAKEN) / int32(inside.size());
        for (Player* player : inside)
            StrikeFor(me, player, SPELL_TOUCH_OF_SARGERAS_TAKEN, SpareBot(player, share, 30));
    }

    void BeginToConsume()
    {
        if (_isUnchained)
            return;

        _isUnchained = true;
        _isFalling = true;
        events.Reset();
        events.ScheduleEvent(EVENT_CONSUME, 100ms);
        // The first cast that is running ends here, or the event would wait for it.
        me->InterruptNonMeleeSpells(false);
    }

    void Consume()
    {
        EndBeam();
        GainEnergy(-100);
        if (Creature* maiden = GetMaiden())
        {
            DoCast(maiden, SPELL_CONSUME, true);
            me->ModifyHealth(int32(maiden->GetHealth()));
            maiden->KillSelf();
        }

        DoCastSelf(SPELL_ANNIHILATION);
        events.ScheduleEvent(EVENT_FALL, 1500ms);
    }

    // Everybody in the hall falls with him, the dead as well: they could not be reached any more.
    void Fall()
    {
        Say(me, TEXT_ANNIHILATION);
        for (auto const& ref : me->GetMap()->GetPlayers())
            if (Player* player = ref.GetSource())
                if (!player->IsGameMaster() && player->IsWithinDist2d(&ArenaCenter, ArenaRadius)
                    && player->GetPositionZ() > BetweenFloors)
                    SetDown(player, PointFrom(LowerCenter,
                        std::min(player->GetExactDist2d(&LowerCenter), LowerReach), LowerCenter.GetAngle(player)));

        me->SetDisableGravity(false);
        SetAt(me, LowerCenter);
        me->SetCombatMovement(true);
        _isFalling = false;
        if (Unit* victim = me->GetVictim())
            AttackStart(victim);

        me->AddAura(SpellFor(me, SPELL_SEAR), me);
        events.ScheduleEvent(EVENT_SEAR, 4s);
        events.ScheduleEvent(EVENT_ENERGY, 6s);
        events.ScheduleEvent(EVENT_DESOLATE, 19s);
        events.ScheduleEvent(EVENT_DARK_MARK, 21s);
        if (IsHeroicMap(me))
            events.ScheduleEvent(EVENT_WINDS, 5s);
    }

    // The heat he gives off. On heroic it grows for as long as he stands in the fire he has torn open.
    void Sear()
    {
        if (IsHeroicMap(me) && IsNearAny(me, _lava, LavaRadius))
        {
            ++_infusions;
            me->AddAura(SPELL_FEL_INFUSION, me);
        }

        for (Player* player : Fighters())
            StrikeWith(me, player, SPELL_SEAR_HIT, 1.0f + 0.15f * float(_infusions));
    }

    // Two players burst after a while, one after the other; the blow is shared by all who stand with them.
    void MarkPlayers()
    {
        Milliseconds time = 6s;
        for (Player* player : PickVictims(me, ArenaRadius, 2))
        {
            HoldAura(me, player, SPELL_DARK_MARK, time);
            scheduler.Schedule(time, [this, guid = player->GetGUID()](TaskContext const& /*context*/)
            {
                Player* marked = GetFighter(me, guid);
                if (!marked || !me->IsInCombat())
                    return;

                ShowBlast(me, marked->GetPosition(), SPELL_DARK_MARK_HIT);
                std::vector<Player*> const around = GetFighters(me->GetMap(), marked->GetPosition(), 8.0f);
                int32 const share = ValueOf(me, SPELL_DARK_MARK_HIT) / std::max<int32>(int32(around.size()), 1);
                for (Player* victim : around)
                    StrikeFor(me, victim, SPELL_DARK_MARK_HIT, SpareBot(victim, share, 30));
            });
            time += 2s;
        }
    }

    // What he has torn open burns until the end. Without a player who leads him he walks out of it by himself.
    void BreakGround()
    {
        if (Creature* pool = PlacePool(me, me->GetPosition(), LavaRadius, 10min, SPELL_FEL_FIRE_POOL,
            SPELL_FEL_FIRE, 4))
            _lava.push_back(pool->GetGUID());

        Unit* victim = me->GetVictim();
        if (!victim || !IsBot(victim))
            return;

        // The nearest of eight places round the centre that does not burn yet.
        Position goal = LowerCenter;
        float nearest = 1000.0f;
        for (uint32 i = 0; i < 8; ++i)
        {
            Position const spot = PointFrom(LowerCenter, LowerSpotRing, float(i) * float(M_PI) / 4.0f);
            float const distance = me->GetExactDist2d(&spot);
            if (distance < nearest && std::ranges::none_of(_lava, [this, &spot](ObjectGuid const& guid)
                {
                    Creature const* pool = me->GetMap()->GetCreature(guid);
                    return pool && pool->GetExactDist2d(&spot) < LavaRadius + 4.0f;
                }))
            {
                nearest = distance;
                goal = spot;
            }
        }

        me->SetCombatMovement(false);
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MovePoint(1, goal);
        scheduler.Schedule(6s, [this](TaskContext const& /*context*/)
        {
            if (!me->IsInCombat())
                return;

            me->SetCombatMovement(true);
            if (Unit* tank = me->GetVictim())
                me->GetMotionMaster()->MoveChase(tank);
        });
    }

    // A storm goes from one side of the hall to the other.
    void CallWind()
    {
        float const angle = float(urand(0, 3)) * float(M_PI) / 2.0f;
        float const offset = float(irand(-2, 2)) * 19.0f;
        Position const middle = PointFrom(LowerCenter, offset, angle + float(M_PI) / 2.0f);
        SendWave(me, PointFrom(middle, 55.0f, angle + float(M_PI)), PointFrom(middle, 55.0f, angle), 12.0f, WindRadius,
            LOOK_BLACK_WINDS, [](Creature* boss, Player* player)
        {
            StrikeSparing(boss, player, SPELL_BLACK_WINDS, 8);
            if (!IsBot(player))
                boss->AddAura(SpellFor(boss, SPELL_BLACK_WINDS), player);
        });
    }

    bool _isAwake = false;
    bool _isUnchained = false;
    bool _isFalling = false;
    int32 _energy = 0;
    uint32 _infusions = 0;
    uint32 _matrixTimer = 0;
    uint32 _beamTimer = 0;
    ObjectGuid _maiden;
    ObjectGuid _pylon;
    ObjectGuid _beamTarget;
    GuidVector _chaos;
    GuidVector _lava;
};

// 117264 - Maiden of Valor
struct npc_tos_avatar_maiden_dc : public ToSHelperAI
{
    npc_tos_avatar_maiden_dc(Creature* creature) :
        ToSHelperAI(creature, 45), _instance(creature->GetInstanceScript()) { }

    void Reset() override
    {
        events.Reset();
        _energy = 0;
        _isProtecting = false;
        SetEnergy(me, 0);
        // Her shield is what stops her, nothing else.
        me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_INTERRUPT_CAST, true);
        me->ApplySpellImmune(0, IMMUNITY_MECHANIC, MECHANIC_STUN, true);
        me->ApplySpellImmune(0, IMMUNITY_MECHANIC, MECHANIC_SILENCE, true);
        me->ApplySpellImmune(0, IMMUNITY_MECHANIC, MECHANIC_INTERRUPT, true);
    }

    void JustEngagedWith(Unit* who) override
    {
        events.ScheduleEvent(EVENT_LOOK_AROUND, 2s);
        JoinFight(GetAvatar(), who);
    }

    // The Avatar ends the fight, not she.
    void EnterEvadeMode(EvadeReason why) override
    {
        Creature* avatar = GetAvatar();
        if (!avatar || !avatar->IsInCombat())
            ScriptedAI::EnterEvadeMode(why);
    }

    // A pylon begins to glow: with a bot as her tank she steps into the way of its beam and stays there.
    void SetGUID(ObjectGuid const& guid, int32 /*type*/) override
    {
        Creature* pylon = me->GetMap()->GetCreature(guid);
        Creature* avatar = GetAvatar();
        Unit* victim = me->GetVictim();
        if (!pylon || !avatar || !victim)
            return;

        if (!IsBot(victim))
        {
            me->SetCombatMovement(true);
            me->GetMotionMaster()->MoveChase(victim);
            return;
        }

        // He stands in a hole of the floor, 17 yards wide.
        Position place = PointFrom(avatar->GetPosition(), 23.0f, avatar->GetAngle(pylon));
        place.m_positionZ = MaidenPlace.GetPositionZ();
        me->SetCombatMovement(false);
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MovePoint(1, place);
    }

    // The beam has gone through her for another second.
    void DoAction(int32 action) override
    {
        if (action != ACTION_CAST_ONE || _isProtecting)
            return;

        _energy = std::min(_energy + 2, 100);
        SetEnergy(me, _energy);
        if (roll_chance_i(25))
            me->AddAura(SPELL_MATRIX_EMPOWERMENT, me);
    }

    void OnSpellCast(SpellInfo const* spellInfo) override
    {
        ScriptedAI::OnSpellCast(spellInfo);
        if (spellInfo->Id != SpellFor(me, SPELL_CLEANSING_PROTOCOL))
            return;

        RemoveAuraFor(me, SPELL_CLEANSING_PROTOCOL_SHIELD);
        // Bots do not all turn to her in time.
        if (IsRaidOfBots(me->GetMap()))
            Malfunction();
        else
            Calm();
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        if (_isProtecting && !HasAuraFor(me, SPELL_CLEANSING_PROTOCOL_SHIELD))
            Malfunction();

        events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (_energy >= 100 && !_isProtecting)
        {
            Protect();
            return;
        }

        if (events.ExecuteEvent() == EVENT_LOOK_AROUND)
        {
            LookAround();
            events.Repeat(2s);
        }

        DoMeleeAttackIfReady();
    }

private:
    Creature* GetAvatar() const
    {
        return _instance ? FindCreature(_instance, DATA_FALLEN_AVATAR) : nullptr;
    }

    void Protect()
    {
        _isProtecting = true;
        Say(me, TEXT_WARN_PROTOCOL);
        Say(me, TEXT_PROTOCOL);
        me->AddAura(SpellFor(me, SPELL_CLEANSING_PROTOCOL_SHIELD), me);
        SetAmount(me, SPELL_CLEANSING_PROTOCOL_SHIELD, me->GetGUID(), int32(me->CountPctFromMaxHealth(5)));
        DoCastSelf(SPELL_CLEANSING_PROTOCOL);
    }

    void Calm()
    {
        _isProtecting = false;
        _energy = 0;
        SetEnergy(me, 0);
    }

    void Malfunction()
    {
        Calm();
        me->InterruptNonMeleeSpells(false);
        DoCastSelf(SPELL_MALFUNCTION, true);
        uint32 const damage = me->CountPctFromMaxHealth(25);
        me->LowerPlayerDamageReq(damage);
        if (me->GetHealth() > damage)
            me->ModifyHealth(-int32(damage));
        else
            me->KillSelf();
    }

    // One tank for the Avatar, another for her. Bots would both go for the same.
    void LookAround()
    {
        Creature* avatar = GetAvatar();
        Unit* victim = me->GetVictim();
        if (avatar && victim && IsBot(victim) && avatar->GetVictim() == victim)
            if (Player* tank = PickFighter(me->GetMap(), ArenaCenter, ArenaRadius, [victim](Player* fighter)
                { return fighter != victim && IsTank(fighter); }))
            {
                me->GetThreatMgr().AddThreat(tank, 1.0f, nullptr, true, true);
                me->GetThreatMgr().MatchUnitThreatToHighestThreat(tank);
                me->GetThreatMgr().ModifyThreatByPercent(victim, -50);
                AttackStart(tank);
                return;
            }

        if (victim && !me->IsWithinMeleeRange(victim) && IsBot(victim) && !me->isMoving())
            TurnToSomebodyInReach(me, ArenaCenter, ArenaRadius);
    }

    InstanceScript* const _instance;
    int32 _energy = 0;
    bool _isProtecting = false;
};

void AddSC_boss_fallen_avatar_dc()
{
    RegisterToSCreatureAI(boss_fallen_avatar_dc);
    RegisterToSCreatureAI(npc_tos_avatar_maiden_dc);
}
