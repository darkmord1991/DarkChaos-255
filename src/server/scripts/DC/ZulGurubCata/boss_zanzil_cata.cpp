/*
 * This file is part of the AzerothCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

// Zanzil: he wakes the dead with elixirs or fills the graveyard with gas, and three cauldrons hold the answer: fire for
// the zombies, frost for the berserker, venom against the gas. The course comes from CataTC (GPL version 2 or later),
// written anew here. Differences on purpose: the dead lie there without animation kits, the fire on the ground is
// worked by the script, and bots, who do not click cauldrons, get the right potion a few seconds after each technique.

#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "TemporarySummon.h"
#include "ThreatManager.h"
#include "zulgurub_cata.h"
#include <algorithm>
#include <array>
#include <list>

namespace ZulGurubCata
{
namespace
{
enum Texts : uint8
{
    SAY_AGGRO               = 0,
    SAY_ZOMBIES_ANNOUNCE    = 1,
    SAY_ZOMBIES             = 2,
    SAY_GAS_ANNOUNCE        = 3,
    SAY_GAS                 = 4,
    SAY_BERSERKER_ANNOUNCE  = 5,
    SAY_BERSERKER           = 6,
    SAY_SLAY                = 7,
    SAY_DEATH               = 8
};

enum Events : uint32
{
    EVENT_VOODOO_BOLT       = 1,
    EVENT_TERRIBLE_TONIC,
    EVENT_ZANZILI_FIRE,
    EVENT_TECHNIQUE
};

enum Techniques : uint32
{
    TECHNIQUE_BERSERKER     = 0,
    TECHNIQUE_ZOMBIES       = 1,
    TECHNIQUE_GAS           = 2,
    TECHNIQUE_COUNT         = 3
};

// ----- numbers to calibrate -----
constexpr Milliseconds TECHNIQUE_NEXT   = 30s;
constexpr Milliseconds POTION_DELAY     = 4s;       // after a technique, before the bots have the right potion
constexpr Milliseconds REFILL_DELAY     = 13s;      // after a technique, before new dead lie in the empty places
constexpr uint32 ZOMBIES_PEOPLE = 14;
constexpr uint32 ZOMBIES_BOTS = 7;

constexpr uint32 FIRE_SPOTS = 15;
constexpr float FIRE_STEP = 2.0f;
constexpr float FIRE_HALF_WIDTH = 2.0f;
constexpr uint32 FIRE_SECONDS = 5;

constexpr Milliseconds GAS_FIRST_DAMAGE = 9500ms;
constexpr uint32 GAS_SECONDS = 12;
constexpr Milliseconds GAS_LOOK_TIME    = 22s;

// The potions. Per cent of the greatest health of whom they hit.
constexpr float BURNING_BLOOD_RADIUS = 10.0f;
constexpr int32 BURNING_BLOOD_ZOMBIE = 12;          // every second, to every zombie around the drinker
constexpr int32 FROSTBURN_DAMAGE = 65;

constexpr uint32 ZOMBIE_GROUPS = 4;
constexpr uint32 ZOMBIES_PER_GROUP = 14;
constexpr uint32 BERSERKERS = 3;

// ----- places -----
Position const berserkerPos[BERSERKERS] =
{
    { -11541.43f, -1298.149f, 85.2326f, 2.338741f },
    { -11544.98f, -1240.557f, 81.50435f, 3.926991f },
    { -11603.58f, -1233.599f, 81.3652f, 5.201081f }
};

Position const zombiePos[ZOMBIE_GROUPS][ZOMBIES_PER_GROUP] =
{
    {
        { -11538.6f, -1254.12f, 79.2066f }, { -11535.5f, -1257.36f, 79.5052f }, { -11540.8f, -1253.51f, 78.9323f },
        { -11536.4f, -1261.72f, 79.4727f }, { -11540.7f, -1260.35f, 79.0832f }, { -11544.3f, -1258.24f, 78.474f },
        { -11534.9f, -1261.8f, 79.632f }, { -11542.8f, -1256.29f, 79.0399f }, { -11534.2f, -1258.53f, 79.507f },
        { -11538.7f, -1258.52f, 79.091f }, { -11537.8f, -1264.41f, 79.3455f }, { -11541.0f, -1264.2f, 78.9616f },
        { -11546.4f, -1260.98f, 78.2899f }, { -11544.3f, -1262.48f, 78.412f }
    },
    {
        { -11584.4f, -1258.12f, 77.8612f }, { -11588.2f, -1254.84f, 77.6245f }, { -11590.2f, -1256.68f, 77.6088f },
        { -11585.0f, -1253.69f, 77.9192f }, { -11587.3f, -1260.73f, 77.5984f }, { -11585.9f, -1258.05f, 77.7285f },
        { -11583.7f, -1254.85f, 78.0329f }, { -11593.8f, -1258.81f, 77.8374f }, { -11593.8f, -1254.56f, 77.9005f },
        { -11592.3f, -1252.61f, 77.6953f }, { -11590.5f, -1260.52f, 77.595f }, { -11590.3f, -1249.84f, 77.8057f },
        { -11596.0f, -1257.31f, 78.4782f }, { -11588.1f, -1250.44f, 77.8582f }
    },
    {
        { -11586.5f, -1327.73f, 78.651f }, { -11588.7f, -1327.12f, 78.3854f }, { -11592.2f, -1331.85f, 78.3594f },
        { -11586.6f, -1332.13f, 79.1948f }, { -11590.7f, -1329.9f, 78.3559f }, { -11583.4f, -1330.97f, 79.5243f },
        { -11582.1f, -1332.14f, 79.9445f }, { -11588.6f, -1333.96f, 80.1995f }, { -11594.4f, -1334.59f, 78.2969f },
        { -11588.9f, -1337.81f, 79.7257f }, { -11582.8f, -1335.41f, 80.3524f }, { -11584.3f, -1335.33f, 80.191f },
        { -11585.7f, -1338.02f, 80.3073f }, { -11592.2f, -1336.09f, 78.7726f }
    },
    {
        { -11618.1f, -1311.61f, 78.6514f }, { -11614.7f, -1312.7f, 79.0384f }, { -11616.9f, -1313.22f, 78.6516f },
        { -11620.2f, -1314.36f, 78.2763f }, { -11611.5f, -1314.75f, 78.4497f }, { -11614.1f, -1314.81f, 78.545f },
        { -11615.5f, -1315.01f, 78.537f }, { -11618.6f, -1315.94f, 78.3023f }, { -11622.0f, -1316.31f, 77.951f },
        { -11617.5f, -1317.2f, 78.6535f }, { -11614.4f, -1317.85f, 78.3475f }, { -11620.8f, -1318.51f, 78.0817f },
        { -11621.9f, -1320.01f, 78.0138f }, { -11617.4f, -1320.57f, 79.0296f }
    }
};

Position const gasPos[] =
{
    { -11623.7f, -1355.4f, 82.2363f, 0.9425f },
    { -11607.4f, -1220.11f, 87.6618f, 5.1836f },
    { -11626.5f, -1357.79f, 86.3576f, 0.9076f },
    { -11536.6f, -1225.1f, 81.7799f, 4.1888f },
    { -11537.2f, -1223.78f, 85.8028f, 4.2237f },
    { -11625.2f, -1278.44f, 87.4016f, 6.0912f },
    { -11609.9f, -1222.7f, 87.919f, 5.2011f },
    { -11532.1f, -1294.95f, 87.5052f, 2.3213f },
    { -11607.4f, -1223.03f, 84.6856f, 5.2011f },
    { -11627.2f, -1354.4f, 86.699f, 0.8727f },
    { -11529.5f, -1256.81f, 83.3696f, 3.7699f },
    { -11623.1f, -1276.96f, 83.8367f, 6.0563f },
    { -11529.4f, -1292.84f, 87.3956f, 2.3911f },
    { -11534.7f, -1225.67f, 85.6265f, 3.7874f },
    { -11529.3f, -1254.09f, 87.5675f, 3.9444f },
    { -11624.9f, -1275.04f, 87.3894f, 6.0388f },
    { -11573.0f, -1272.29f, 77.6361f, 0.0f },
    { -11531.4f, -1292.22f, 83.7441f, 2.3213f },
    { -11526.5f, -1256.37f, 87.4362f, 3.8746f },
    { -11564.2f, -1258.8f, 78.7486f, 0.0f },
    { -11570.5f, -1313.09f, 79.3255f, 0.0f },
    { -11612.7f, -1283.43f, 78.4788f, 0.0f }
};
}

// 52053 - Zanzil
struct boss_zanzil_zg859 : public ZgBossAI
{
    boss_zanzil_zg859(Creature* creature) : ZgBossAI(creature, DATA_ZANZIL, SAY_SLAY, SAY_DEATH) { }

    void Reset() override
    {
        ZgBossAI::Reset();
        if (me->IsEngaged() || !me->IsAlive())
            return;

        _lastTechnique = TECHNIQUE_COUNT;
        for (std::array<ObjectGuid, ZOMBIES_PER_GROUP>& group : _zombies)
            group.fill(ObjectGuid::Empty);
        _berserkers.fill(ObjectGuid::Empty);
        FreePlayers();
        me->m_Events.AddEventAtOffset([this]
        {
            FillPlaces();
        }, 1s);
    }

    void JustEngagedWith(Unit* who) override
    {
        if (!StartEncounter(who))
            return;

        Talk(SAY_AGGRO);
        events.ScheduleEvent(EVENT_VOODOO_BOLT, 1ms);
        events.ScheduleEvent(EVENT_TERRIBLE_TONIC, 10s, 11s);
        events.ScheduleEvent(EVENT_ZANZILI_FIRE, 13s, 14s);
        events.ScheduleEvent(EVENT_TECHNIQUE, 15s, 16s);
    }

    void JustDied(Unit* killer) override
    {
        FreePlayers();
        ZgBossAI::JustDied(killer);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_VOODOO_BOLT:
                CastAt(SelectTarget(SelectTargetMethod::Random, 0, 40.0f, true), SPELL_VOODOO_BOLT);
                events.Repeat(4s, 5s);
                break;
            case EVENT_TERRIBLE_TONIC:
                CastAt(SelectTarget(SelectTargetMethod::Random, 0, 80.0f, true), SPELL_TERRIBLE_TONIC);
                events.Repeat(10s, 11s);
                break;
            case EVENT_ZANZILI_FIRE:
                ThrowFire();
                events.Repeat(13s, 14s);
                break;
            case EVENT_TECHNIQUE:
                me->StopMoving();
                UseTechnique();
                events.Repeat(TECHNIQUE_NEXT);
                events.RescheduleEvent(EVENT_ZANZILI_FIRE, 10s);
                events.RescheduleEvent(EVENT_TERRIBLE_TONIC, 12s);
                events.RescheduleEvent(EVENT_VOODOO_BOLT, 6s);
                break;
            default:
                break;
        }
    }

private:
    void FreePlayers()
    {
        for (uint32 spell : { SPELL_GRAVEYARD_GAS_DAMAGE, SPELL_BURNING_BLOOD, SPELL_FROSTBURN_FORMULA,
            SPELL_POTION_SICKNESS })
            RemoveAuraFromPlayers(me, spell);
    }

    // ----- the dead -----
    // The sleeping stay, the woken who still live stay, everybody else is replaced
    void FillPlaces()
    {
        if (!me->IsAlive())
            return;

        for (uint32 group = 0; group < ZOMBIE_GROUPS; ++group)
            for (uint32 i = 0; i < ZOMBIES_PER_GROUP; ++i)
                FillPlace(_zombies[group][i], NPC_ZANZILI_ZOMBIE, zombiePos[group][i]);

        for (uint32 i = 0; i < BERSERKERS; ++i)
            FillPlace(_berserkers[i], NPC_ZANZILI_BERSERKER, berserkerPos[i]);
    }

    void FillPlace(ObjectGuid& guid, uint32 entry, Position const& pos)
    {
        if (Creature* old = ObjectAccessor::GetCreature(*me, guid))
        {
            if (old->IsAlive())
                return;

            old->DespawnOrUnsummon();
        }

        Creature const* fresh = me->SummonCreature(entry, pos);
        guid = fresh ? fresh->GetGUID() : ObjectGuid::Empty;
    }

    // Those who can still be woken are passive
    bool Sleeps(ObjectGuid const& guid) const
    {
        Creature const* creature = ObjectAccessor::GetCreature(*me, guid);
        return creature && creature->IsAlive() && creature->HasReactState(REACT_PASSIVE);
    }

    void Wake(ObjectGuid const& guid, uint32 missile)
    {
        Creature* creature = ObjectAccessor::GetCreature(*me, guid);
        if (!creature || !Sleeps(guid))
            return;

        me->CastSpell(creature, missile, true);
        creature->AI()->DoAction(ACTION_WAKE);
    }

    // ----- fire on the ground -----
    void ThrowFire()
    {
        // Not farther than the spell reaches, or the fire comes without a cast that warns of it
        Unit* target = SelectNonTank(30.0f);
        if (!target)
            return;

        float const angle = me->GetAngle(target);
        DoCast(target, SPELL_ZANZILI_FIRE);
        scheduler.Schedule(1500ms, [this, angle, start = me->GetPosition()](TaskContext context)
        {
            if (context.GetRepeatCounter() == 0)
                for (uint32 i = 1; i <= FIRE_SPOTS; ++i)
                {
                    Position const pos = GetGroundPoint(me, start, angle, FIRE_STEP * float(i));
                    me->CastSpell(pos.GetPositionX(), pos.GetPositionY(), pos.GetPositionZ(), SPELL_ZANZILI_FIRE_LOOK,
                        true);
                }

            HitPlayers(me, SPELL_ZANZILI_FIRE_DAMAGE, [&start, angle](Player const* player)
            {
                return IsInLane(*player, start, angle, FIRE_STEP * float(FIRE_SPOTS + 1), FIRE_HALF_WIDTH);
            });

            if (context.GetRepeatCounter() + 1 < FIRE_SECONDS)
                context.Repeat(1s);
        });
    }

    // ----- the secret techniques -----
    void UseTechnique()
    {
        uint32 technique = urand(0, TECHNIQUE_COUNT - 1);
        if (technique == _lastTechnique)
            technique = (technique + urand(1, TECHNIQUE_COUNT - 1)) % TECHNIQUE_COUNT;
        _lastTechnique = technique;

        uint32 potion = SPELL_TOXIC_TORMENT;
        switch (technique)
        {
            case TECHNIQUE_BERSERKER:
                potion = SPELL_FROSTBURN_FORMULA;
                CallBerserker();
                break;
            case TECHNIQUE_ZOMBIES:
                potion = SPELL_BURNING_BLOOD;
                CallZombies();
                break;
            default:
                ReleaseGas();
                break;
        }

        scheduler.Schedule(POTION_DELAY, [this, potion](TaskContext /*context*/)
        {
            for (Player* bot : GetPlayers(me, 120.0f, [](Player const* player) { return IsBotPlayer(player); }))
                GiveAura(bot, bot, potion, 26s);
        });
        scheduler.Schedule(REFILL_DELAY, [this](TaskContext /*context*/)
        {
            FillPlaces();
        });
    }

    void CallBerserker()
    {
        Talk(SAY_BERSERKER_ANNOUNCE);
        Talk(SAY_BERSERKER);
        uint32 nearest = BERSERKERS;
        for (uint32 i = 0; i < BERSERKERS; ++i)
            if (Sleeps(_berserkers[i]) && (nearest == BERSERKERS ||
                me->GetExactDist(berserkerPos[i]) < me->GetExactDist(berserkerPos[nearest])))
                nearest = i;

        if (nearest == BERSERKERS)
            return;

        Position const& pos = berserkerPos[nearest];
        me->CastSpell(pos.GetPositionX(), pos.GetPositionY(), pos.GetPositionZ(), SPELL_RESURRECTION_ELIXIR_BLUE,
            false);
        scheduler.Schedule(2500ms, [this, guid = _berserkers[nearest]](TaskContext /*context*/)
        {
            Wake(guid, SPELL_ELIXIR_MISSILE_BLUE);
        });
    }

    void CallZombies()
    {
        Talk(SAY_ZOMBIES_ANNOUNCE);
        Talk(SAY_ZOMBIES);
        uint32 nearest = 0;
        for (uint32 group = 1; group < ZOMBIE_GROUPS; ++group)
            if (me->GetExactDist(zombiePos[group][0]) < me->GetExactDist(zombiePos[nearest][0]))
                nearest = group;

        Position const& pos = zombiePos[nearest][0];
        me->CastSpell(pos.GetPositionX(), pos.GetPositionY(), pos.GetPositionZ(), SPELL_RESURRECTION_ELIXIR_RED, false);
        scheduler.Schedule(2s, [this, nearest](TaskContext context)
        {
            // Two at a time
            uint32 const first = context.GetRepeatCounter() * 2;
            uint32 const last = IsGroupOfBots(me->GetMap()) ? ZOMBIES_BOTS : ZOMBIES_PEOPLE;
            for (uint32 i = first; i < std::min(first + 2, last); ++i)
                Wake(_zombies[nearest][i], SPELL_ELIXIR_MISSILE_RED);

            if (first + 2 < last)
                context.Repeat(400ms);
        });
    }

    void ReleaseGas()
    {
        Talk(SAY_GAS_ANNOUNCE);
        Talk(SAY_GAS);
        DoCastSelf(SPELL_GRAVEYARD_GAS);
        for (Position const& pos : gasPos)
            if (Creature* stalker = me->SummonCreature(NPC_ZANZIL_GAS_STALKER, pos, TEMPSUMMON_TIMED_DESPAWN,
                uint32(GAS_LOOK_TIME.count())))
            {
                stalker->CastSpell(stalker, SPELL_GRAVEYARD_GAS_LOOK, true);
                stalker->CastSpell(stalker, SPELL_GRAVEYARD_GAS_SOUND, true);
            }

        // The aura has no end of its own. Whoever comes back to life in it gets it, too.
        scheduler.Schedule(GAS_FIRST_DAMAGE, [this](TaskContext context)
        {
            if (context.GetRepeatCounter() >= GAS_SECONDS)
            {
                RemoveAuraFromPlayers(me, SPELL_GRAVEYARD_GAS_DAMAGE);
                return;
            }

            for (Player* player : GetPlayers(me, 120.0f))
                GiveAura(me, player, SPELL_GRAVEYARD_GAS_DAMAGE, 2500ms);
            context.Repeat(1s);
        });
    }

    std::array<std::array<ObjectGuid, ZOMBIES_PER_GROUP>, ZOMBIE_GROUPS> _zombies;
    std::array<ObjectGuid, BERSERKERS> _berserkers;
    uint32 _lastTechnique = TECHNIQUE_COUNT;
};

// 52055 - Zanzili Zombie: lies dead until the elixir reaches him
struct npc_zanzil_zombie_zg859 : public ZgFighterAI
{
    explicit npc_zanzil_zombie_zg859(Creature* creature) : ZgFighterAI(creature) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetImmuneToAll(true);
        me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        me->SetStandState(UNIT_STAND_STATE_DEAD);
    }

    // His master calls him back when the fight ends
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void DoAction(int32 action) override
    {
        if (action != ACTION_WAKE)
            return;

        me->SetStandState(UNIT_STAND_STATE_STAND);
        me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        me->SetImmuneToAll(false);
        me->SetReactState(REACT_AGGRESSIVE);
        DoZoneInCombat();
    }

protected:
    void HandleEvent(uint32 /*eventId*/) override { }
};

// 52054 - Zanzili Berserker: hangs frozen above the graveyard until the elixir reaches him
struct npc_zanzil_berserker_zg859 : public ZgBerserkerAI
{
    explicit npc_zanzil_berserker_zg859(Creature* creature) :
        ZgBerserkerAI(creature, SPELL_ZANZIL_THUNDERCLAP, SPELL_ZANZIL_KNOCK_AWAY) { }

    void IsSummonedBy(WorldObject* summoner) override
    {
        _zanzil = summoner->GetGUID();
        me->SetReactState(REACT_PASSIVE);
        me->SetImmuneToAll(true);
        me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        me->SetDisableGravity(true);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void DoAction(int32 action) override
    {
        if (action != ACTION_WAKE)
            return;

        me->SetDisableGravity(false);
        me->GetMotionMaster()->MoveFall();
        me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        me->SetImmuneToAll(false);
        me->m_Events.AddEventAtOffset([this]
        {
            if (!me->IsAlive())
                return;

            me->SetReactState(REACT_AGGRESSIVE);
            DoZoneInCombat();
            StartFight();
        }, 1500ms);
    }

protected:
    // Who fights Zanzil has to take him, too
    Unit* SelectTank() override
    {
        Creature* zanzil = ObjectAccessor::GetCreature(*me, _zanzil);
        return zanzil && zanzil->GetVictim() ? zanzil->GetVictim() : me->GetVictim();
    }

private:
    ObjectGuid _zanzil;
};

// 96326 - Burning Blood: burns the zombies around the one who has drunk it
class spell_zanzil_burning_blood_zg859 : public AuraScript
{
    PrepareAuraScript(spell_zanzil_burning_blood_zg859);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_BURNING_BLOOD_DAMAGE });
    }

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        PreventDefaultAction();
        Unit* target = GetTarget();
        if (!target->IsAlive())
            return;

        std::list<Creature*> zombies;
        GetCreatureListWithEntryInGrid(zombies, target, NPC_ZANZILI_ZOMBIE, BURNING_BLOOD_RADIUS);
        for (Creature* zombie : zombies)
            if (zombie->IsAlive() && !zombie->HasReactState(REACT_PASSIVE))
                target->CastCustomSpell(SPELL_BURNING_BLOOD_DAMAGE, SPELLVALUE_BASE_POINT0,
                    int32(zombie->CountPctFromMaxHealth(BURNING_BLOOD_ZOMBIE)), zombie, true);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_zanzil_burning_blood_zg859::HandlePeriodic, EFFECT_0,
            SPELL_AURA_ANY);
    }
};

// 96325 - Frostburn Formula: the next blow at somebody who is no boss freezes him and takes most of his health
class spell_zanzil_frostburn_zg859 : public AuraScript
{
    PrepareAuraScript(spell_zanzil_frostburn_zg859);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_FROSTBURN_FREEZE });
    }

    static bool IsWorthIt(Unit const* victim)
    {
        Creature const* creature = victim ? victim->ToCreature() : nullptr;
        return creature && creature->IsAlive() && !creature->IsImmuneToPC() &&
            creature->GetEntry() == NPC_ZANZILI_BERSERKER;
    }

    bool CheckProc(ProcEventInfo& eventInfo)
    {
        return IsWorthIt(eventInfo.GetActionTarget());
    }

    void HandleProc(ProcEventInfo& eventInfo)
    {
        PreventDefaultAction();
        Unit* target = GetTarget();
        Unit* victim = eventInfo.GetActionTarget();
        if (IsWorthIt(victim))
            target->CastCustomSpell(SPELL_FROSTBURN_FREEZE, SPELLVALUE_BASE_POINT1,
                int32(victim->CountPctFromMaxHealth(FROSTBURN_DAMAGE)), victim, true);
        Remove();
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(spell_zanzil_frostburn_zg859::CheckProc);
        OnProc += AuraProcFn(spell_zanzil_frostburn_zg859::HandleProc);
    }
};
}

void AddSC_boss_zanzil_zg859()
{
    using namespace ZulGurubCata;
    RegisterZulGurubCataCreatureAI(boss_zanzil_zg859);
    RegisterZulGurubCataCreatureAI(npc_zanzil_zombie_zg859);
    RegisterZulGurubCataCreatureAI(npc_zanzil_berserker_zg859);
    RegisterSpellScript(spell_zanzil_burning_blood_zg859);
    RegisterSpellScript(spell_zanzil_frostburn_zg859);
}
