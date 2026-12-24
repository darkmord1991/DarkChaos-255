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
 * Halls of Valor (map 1477): Odyn, the last trial.
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/HallsofValor/boss_odyn.cpp).
 * LegionCore is GPL-2.0-or-later.
 *
 *   boss_odyn_dc                       creature 95676
 *   npc_hov_spear_of_light             creature 100575
 *   npc_hov_stormforged_obliterator    creature 102019
 *
 * What a player has to do: leave the place at which a spear lands and keep away from the spears that stand; run thirty
 * yards from Odyn while he gathers the Radiant Tempest; dodge the fragments of the shattered spears; run to the rune
 * of the colour of the own brand (it heals and makes strong); in heroic kill the Obliterator quickly. Bots: they are
 * sent away from spears and tempest and to their rune.
 *
 * DC deltas vs LegionCore:
 *   * He gives up at four fifths of his health (Legion's rule), also when one hit would take more, and never dies.
 *   * After a restart of the server with Skovald dead he begins by himself; LegionCore needed Skovald's death for it.
 *   * Spears, fragments and runes are areas of Legion's client; here the script looks who stands where.
 */

#include "Containers.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "Spell.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "halls_of_valor_dc.h"

namespace HallsOfValor::Odyn
{
enum Texts
{
    SAY_WELCOME                     = 0,
    SAY_MOST_IMPRESSIVE             = 2,
    SAY_FINAL_TRIAL                 = 3,
    SAY_AGGRO                       = 4,
    SAY_TEMPEST                     = 5,
    SAY_SPEARS                      = 6,
    SAY_RUNIC_BRAND                 = 7,
    EMOTE_RUNIC_BRAND               = 8,
    SAY_YIELD                       = 9
};

enum Spells
{
    SPELL_SPEAR_OF_LIGHT            = 198072,
    SPELL_SPEAR_LANDS               = 198058,
    SPELL_RADIANT_TEMPEST           = 198263,
    SPELL_SHATTER_SPEARS            = 198077,
    SPELL_RUNIC_BRAND               = 197961,
    SPELL_BRANDED                   = 197996,

    // The spear
    SPELL_SPEAR_LOOK                = 198059,
    SPELL_SPEAR_BURN                = 200988,

    // The obliterator
    SPELL_SURGE                     = 198750,
    SPELL_CONDUIT                   = 199787
};

enum Events
{
    EVENT_CHECK_ROOM                = 1,
    EVENT_SPEAR_OF_LIGHT,
    EVENT_SPEAR_LANDS,
    EVENT_RADIANT_TEMPEST,
    EVENT_SHATTER_SPEARS,
    EVENT_RUNIC_BRAND,
    EVENT_OBLITERATOR,

    // Before the fight
    EVENT_CHALLENGE,
    EVENT_COME_DOWN,
    EVENT_READY,

    // The obliterator
    EVENT_WAKE_UP,
    EVENT_SURGE
};

enum Points
{
    POINT_HALL                      = 1
};

uint8 const RuneCount = 5;

// White, red, yellow, blue, green: the order of DATA_RUNE_WHITE to DATA_RUNE_GREEN.
uint32 const Brands[RuneCount] = { 197963, 197964, 197965, 197966, 197967 };

Position const HallCenter = { 2441.64f, 528.51f, 748.99f, 0.0f };
Position const OdynPlace = { 2399.30f, 528.85f, 749.0f, 0.0f };
Position const ObliteratorPlace = { 2429.13f, 528.55f, 748.99f, 0.0f };
float const HallRange = 61.0f;
int32 const YieldHealth = 80;
float const WelcomeRange = 150.0f;
float const SpearRange = 5.0f;
float const TempestRange = 30.0f;
float const RuneRange = 4.5f;

// 95676
struct boss_odyn_dc : public BossAI
{
    boss_odyn_dc(Creature* creature) : BossAI(creature, DATA_ODYN) { }

    void InitializeAI() override
    {
        me->SetFaction(FACTION_FRIENDLY);

        // He gave up before the server was started again.
        if (instance->IsBossDone(DATA_ODYN))
        {
            _yielded = true;
            YieldFight(me);
            me->SetVisible(false);
            me->DespawnOrUnsummon(1s);
            return;
        }

        BossAI::InitializeAI();
        me->SetReactState(REACT_PASSIVE);
        if (instance->IsBossDone(DATA_SKOVALD))
            _intro.ScheduleEvent(EVENT_CHALLENGE, 3s);
    }

    void Reset() override
    {
        if (_yielded)
            return;

        _Reset();
        _spears.clear();
        ClearPlayers();
        if (_isReady)
            me->SetReactState(REACT_AGGRESSIVE);
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_SKOVALD_DONE && !_isReady && !_yielded)
            _intro.RescheduleEvent(EVENT_CHALLENGE, 3s);
    }

    void JustEngagedWith(Unit* who) override
    {
        _JustEngagedWith(who);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        instance->SetData(DATA_END_BLESSING, 1);
        PullBotsInside(me->GetMap(), HallCenter, HallRange, OdynsHallPos);
        events.ScheduleEvent(EVENT_CHECK_ROOM, 2s);
        events.ScheduleEvent(EVENT_SPEAR_OF_LIGHT, 8s);
        events.ScheduleEvent(EVENT_RADIANT_TEMPEST, 24s);
        events.ScheduleEvent(EVENT_SHATTER_SPEARS, 40s);
        events.ScheduleEvent(EVENT_RUNIC_BRAND, 44s);
        if (IsHeroic())
            events.ScheduleEvent(EVENT_OBLITERATOR, 18s);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        if (_yielded || !_isReady)
            return;

        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        BossAI::EnterEvadeMode(why);
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
    }

    // The trial is over on the hit that takes him below four fifths, however strong it is.
    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType damagetype,
        SpellSchoolMask damageSchoolMask) override
    {
        if (_yielded || !_isReady)
        {
            damage = 0;
            return;
        }

        BossAI::DamageTaken(attacker, damage, damagetype, damageSchoolMask);

        if (me->HealthBelowPctDamaged(YieldHealth, damage))
        {
            damage = 0;
            if (me->IsInCombat())
                GiveUp();
        }
    }

    void OnSpellCast(SpellInfo const* spellInfo) override
    {
        BossAI::OnSpellCast(spellInfo);

        switch (spellInfo->Id)
        {
            case SPELL_SPEAR_OF_LIGHT:
                ThrowSpear();
                break;
            case SPELL_SHATTER_SPEARS:
                ShatterSpears();
                break;
            case SPELL_RUNIC_BRAND:
                BrandPlayers();
                break;
            default:
                break;
        }
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == EFFECT_MOTION_TYPE && id == POINT_HALL)
            me->SetFacingTo(OdynPlace.GetOrientation());
    }

    void UpdateAI(uint32 diff) override
    {
        if (_yielded)
            return;

        if (!_isReady)
        {
            UpdateIntro(diff);
            return;
        }

        if (me->IsInCombat())
        {
            _helpTimer += diff;
            if (_helpTimer >= 500)
            {
                _helpTimer = 0;
                CheckRunes();
                LeaveTheTempest();
            }
        }

        BossAI::UpdateAI(diff);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_CHECK_ROOM:
                if (me->GetExactDist2d(&HallCenter) > HallRange)
                {
                    EnterEvadeMode(EVADE_REASON_BOUNDARY);
                    return;
                }
                events.Repeat(2s);
                break;
            case EVENT_SPEAR_OF_LIGHT:
                DoCastSelf(SPELL_SPEAR_OF_LIGHT);
                events.Repeat(10s);
                break;
            case EVENT_SPEAR_LANDS:
                SpearLands();
                break;
            case EVENT_RADIANT_TEMPEST:
                SayIfText(me, SAY_TEMPEST);
                DoCastSelf(SPELL_RADIANT_TEMPEST);
                events.Repeat(48s);
                break;
            case EVENT_SHATTER_SPEARS:
                SayIfText(me, SAY_SPEARS);
                DoCastSelf(SPELL_SHATTER_SPEARS);
                events.Repeat(56s);
                break;
            case EVENT_RUNIC_BRAND:
                SayIfText(me, SAY_RUNIC_BRAND);
                DoCastSelf(SPELL_RUNIC_BRAND);
                events.Repeat(56s);
                break;
            case EVENT_OBLITERATOR:
                me->SummonCreature(NPC_STORMFORGED_OBLITERATOR, ObliteratorPlace, TEMPSUMMON_CORPSE_TIMED_DESPAWN,
                    10 * IN_MILLISECONDS);
                events.Repeat(52s);
                break;
            default:
                break;
        }
    }

private:
    // Before the fight ------------------------------------------------------------------------------------------------
    void UpdateIntro(uint32 diff)
    {
        _intro.Update(diff);
        switch (_intro.ExecuteEvent())
        {
            case EVENT_CHALLENGE:
                SayIfText(me, SAY_MOST_IMPRESSIVE);
                _intro.ScheduleEvent(EVENT_COME_DOWN, 5s);
                break;
            case EVENT_COME_DOWN:
                SayIfText(me, SAY_FINAL_TRIAL);
                me->GetMotionMaster()->MoveJump(OdynPlace, 25.0f, 15.0f, POINT_HALL);
                _intro.ScheduleEvent(EVENT_READY, 10s);
                break;
            case EVENT_READY:
                SayIfText(me, SAY_AGGRO);
                _isReady = true;
                me->SetHomePosition(OdynPlace);
                if (me->GetExactDist(&OdynPlace) > 2.0f)
                    me->NearTeleportTo(OdynPlace.GetPositionX(), OdynPlace.GetPositionY(), OdynPlace.GetPositionZ(),
                        OdynPlace.GetOrientation());
                me->SetImmuneToAll(false);
                me->SetFaction(FACTION_MONSTER);
                me->SetReactState(REACT_AGGRESSIVE);
                return;
            default:
                break;
        }

        Welcome(diff);
    }

    void Welcome(uint32 diff)
    {
        _helpTimer += diff;
        if (_hasWelcomed || _helpTimer < IN_MILLISECONDS)
            return;

        _helpTimer = 0;
        for (Player* player : LivingPlayers(me->GetMap()))
            if (player->IsWithinDist2d(me, WelcomeRange))
            {
                _hasWelcomed = true;
                if (!instance->GetData(DATA_ALL_KINGS_DONE))
                    SayIfText(me, SAY_WELCOME);
                return;
            }
    }

    // The spears ------------------------------------------------------------------------------------------------------
    void ThrowSpear()
    {
        Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 100.0f, true);
        if (!target)
            return;

        Position const place = target->GetPosition();
        _spears.push_back(place);
        events.ScheduleEvent(EVENT_SPEAR_LANDS, 1500ms);
        for (Player* player : LivingPlayers(me->GetMap()))
            SendBotOut(player, place, 10.0f);
    }

    void SpearLands()
    {
        if (_spears.empty())
            return;

        Position const place = _spears.front();
        _spears.erase(_spears.begin());
        me->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), SPELL_SPEAR_LANDS, true);
        me->SummonCreature(NPC_SPEAR_OF_LIGHT, place, TEMPSUMMON_MANUAL_DESPAWN);
    }

    void ShatterSpears()
    {
        uint8 const fragments = IsHeroic() ? 5 : 3;
        std::vector<Creature*> spears;
        for (ObjectGuid const& guid : summons)
            if (Creature* summon = ObjectAccessor::GetCreature(*me, guid))
                if (summon->GetEntry() == NPC_SPEAR_OF_LIGHT)
                    spears.push_back(summon);

        for (Creature* spear : spears)
        {
            float const first = frand(0.0f, float(M_PI) * 2.0f);
            for (uint8 i = 0; i < fragments; ++i)
                me->SummonCreature(NPC_GLOWING_FRAGMENT, spear->GetPositionX(), spear->GetPositionY(),
                    spear->GetPositionZ() + 1.0f, first + i * float(M_PI) * 2.0f / fragments, TEMPSUMMON_TIMED_DESPAWN,
                    12 * IN_MILLISECONDS);
            spear->DespawnOrUnsummon(1ms);
        }
    }

    void LeaveTheTempest()
    {
        Spell const* spell = me->GetCurrentSpell(CURRENT_GENERIC_SPELL);
        if (!spell || spell->GetSpellInfo()->Id != SPELL_RADIANT_TEMPEST)
            return;

        for (Player* player : LivingPlayers(me->GetMap()))
            SendBotOut(player, me->GetPosition(), TempestRange + 3.0f);
    }

    // The runes -------------------------------------------------------------------------------------------------------
    void BrandPlayers()
    {
        SayIfText(me, EMOTE_RUNIC_BRAND);

        std::vector<Player*> players;
        for (Player* player : LivingPlayers(me->GetMap()))
            if (player->IsWithinDist2d(&HallCenter, HallRange))
                players.push_back(player);

        Acore::Containers::RandomShuffle(players);
        for (uint8 i = 0; i < RuneCount && i < players.size(); ++i)
        {
            me->CastSpell(players[i], Brands[i], true);
            instance->HandleGameObject(DATA_RUNE_WHITE + i, true);
        }
    }

    // Whoever stands on the rune of his colour is healed and strong for a while; bots go there.
    void CheckRunes()
    {
        for (uint8 i = 0; i < RuneCount; ++i)
        {
            GameObject* rune = instance->GetGameObject(DATA_RUNE_WHITE + i);
            if (!rune)
                continue;

            bool isWanted = false;
            for (Player* player : LivingPlayers(me->GetMap()))
            {
                if (!player->HasAura(Brands[i]))
                    continue;

                if (player->IsWithinDist2d(rune, RuneRange))
                {
                    player->RemoveAurasDueToSpell(Brands[i]);
                    player->CastSpell(player, SPELL_BRANDED, true);
                    player->SetFullHealth();
                    continue;
                }

                isWanted = true;
                if (IsBot(player) && !player->HasUnitState(UNIT_STATE_NOT_MOVE | UNIT_STATE_LOST_CONTROL))
                    player->GetMotionMaster()->MovePoint(0, rune->GetPosition());
            }

            if (!isWanted && rune->GetGoState() == GO_STATE_ACTIVE)
                instance->HandleGameObject(DATA_RUNE_WHITE + i, false);
        }
    }

    // The end ---------------------------------------------------------------------------------------------------------
    void ClearPlayers()
    {
        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_SPEAR_BURN);
        for (uint32 brand : Brands)
            instance->DoRemoveAurasDueToSpellOnPlayers(brand);
    }

    void GiveUp()
    {
        _yielded = true;
        SayIfText(me, SAY_YIELD);
        _JustDied();
        ClearPlayers();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        CreditYield(me);
        for (auto const& ref : me->GetMap()->GetPlayers())
            if (Player* player = ref.GetSource())
            {
                player->KilledMonsterCredit(NPC_ODYN);
                player->KilledMonsterCredit(NPC_ODYN_QUEST_CREDIT);
            }

        YieldFight(me);
        me->SetFaction(FACTION_FRIENDLY);
        me->DespawnOrUnsummon(20s);
    }

    EventMap _intro;
    std::vector<Position> _spears;              // where the spears in the air will land
    uint32 _helpTimer = 0;
    bool _hasWelcomed = false;
    bool _isReady = false;
    bool _yielded = false;
};

// 100575 - a Spear of Light in the floor: burns everybody who stands beside it, until Odyn shatters it.
struct npc_hov_spear_of_light : public ScriptedAI
{
    npc_hov_spear_of_light(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void InitializeAI() override
    {
        me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
        me->SetImmuneToAll(true);
    }

    void IsSummonedBy(WorldObject* summoner) override
    {
        if (summoner)
            _owner = summoner->GetGUID();
        DoCastSelf(SPELL_SPEAR_LOOK, true);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        _timer += diff;
        if (_timer < 500)
            return;

        _timer = 0;
        Creature* odyn = ObjectAccessor::GetCreature(*me, _owner);
        if (!odyn || !odyn->IsInCombat())
            return;

        for (Player* player : LivingPlayers(me->GetMap()))
        {
            if (!player->IsWithinDist2d(me, SpearRange))
                continue;

            HoldAura(odyn, player, SPELL_SPEAR_BURN, 1s);
            SendBotOut(player, me->GetPosition(), SpearRange + 2.0f);
        }
    }

private:
    ObjectGuid _owner;
    uint32 _timer = 0;
};

// 102019 - Stormforged Obliterator (heroic): each Surge makes the next one faster.
struct npc_hov_stormforged_obliterator : public ScriptedAI
{
    npc_hov_stormforged_obliterator(Creature* creature) : ScriptedAI(creature) { }

    void InitializeAI() override
    {
        me->SetReactState(REACT_PASSIVE);
        _events.ScheduleEvent(EVENT_WAKE_UP, 2s);
    }

    void Reset() override { }

    void OnSpellCast(SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id == SPELL_SURGE)
            DoCastSelf(SPELL_CONDUIT, true);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override
    {
        me->DespawnOrUnsummon(1ms);
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);
        if (_isAwake && !UpdateVictim())
            return;

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        switch (_events.ExecuteEvent())
        {
            case EVENT_WAKE_UP:
                _isAwake = true;
                me->SetFaction(FACTION_MONSTER);
                me->SetReactState(REACT_AGGRESSIVE);
                if (Player* player = me->SelectNearestPlayer(100.0f))
                    AttackStart(player);
                DoZoneInCombat(me, 100.0f);
                _events.ScheduleEvent(EVENT_SURGE, 1s);
                break;
            case EVENT_SURGE:
                DoCastSelf(SPELL_SURGE);
                _events.Repeat(4s);
                break;
            default:
                break;
        }

        if (_isAwake && !me->HasUnitState(UNIT_STATE_CASTING))
            DoMeleeAttackIfReady();
    }

private:
    EventMap _events;
    bool _isAwake = false;
};
}

void AddSC_boss_odyn_dc()
{
    using namespace HallsOfValor;
    using namespace HallsOfValor::Odyn;

    RegisterHOVCreatureAI(boss_odyn_dc);
    RegisterHOVCreatureAI(npc_hov_spear_of_light);
    RegisterHOVCreatureAI(npc_hov_stormforged_obliterator);
}
