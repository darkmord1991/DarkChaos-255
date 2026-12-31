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
 * Throne of Thunder (map 1098): Iron Qon and his three quilen.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8 (src/server/scripts/Pandaria/ThroneOfThunder/boss_iron_qon.cpp at
 * 02665d9f). LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   boss_iron_qon                      creature 68078
 *   npc_iron_qon_quilen                creatures 68079, 68080, 68081
 *   npc_iron_qon_rushing_wind          creature 68852
 *   npc_iron_qon_lightning_cloud       creature 70660
 *   spell_iron_qon_flame_missile       spell 134611
 *   spell_iron_qon_unleashed_flame     spell 134628
 *   spell_iron_qon_scorched            spell 134647
 *   spell_iron_qon_molten_inferno      spell 134664
 *   spell_iron_qon_impale              spell 134691
 *   spell_iron_qon_throw_spear         spell 134926
 *   spell_iron_qon_shatter             spell 135146
 *   spell_iron_qon_fist_smash          spell 136147
 *   spell_iron_qon_frost_spike         spell 139180 (heroic)
 *
 * The fight: it begins with the first blow at Ro'shak. Qon rides Ro'shak (fire), then Quet'zal (storm), then Dam'ren
 * (frost), and after that he fights on foot. He throws his spear at somebody; the quilen he rides fills it with its
 * element, and five winding arms of fire, storm or ice run out from it. On foot he smashes the ground, gets angrier
 * all the time, and cyclones wander through the hall; some of them burn or freeze.
 * Heroic: a quilen leaves with 25 percent health. In each part another one helps from the air, and in the last part
 * all three come back.
 *
 * DC deltas vs LoA:
 *   * Qon leads the fight: he sends the quilen, counts the storms and knows where the ground burns. Ro'shak cannot be
 *     attacked as long as Manchu or Weisheng lives.
 *   * The arms of the spear are places the script works out, 60 yards long and only on the floor of the hall. The spear
 *     lays MoP's patches there. It is nobody's enemy: their area aura and their bursts reach no player, the script
 *     strikes.
 *   * Whoever is caught by a cyclone rides it for three seconds; somebody it freezes is free again after eight seconds
 *     (LoA: when the others break the ice).
 *   * Unleashed Flame hits once and is shared by all in its circle. LoA's data starts it once per player.
 *   * The clouds of the Lightning Storm: a click frees the prisoner, as in LoA. With bots in the raid he comes free by
 *     himself after eight seconds, and only a few players at a time carry the arcs.
 *   * Bots: they lose little in what they should walk out of, are neither pulled into the Wind Storm nor carried by
 *     cyclones, and never collect enough of the storm patches to be stunned. Through a closed side of Dam'ren they do
 *     half damage. With bots in the raid Ro'shak gains his heat more slowly and throws the flame at the biggest group,
 *     whatever its size, before he overheats.
 */

#include "Creature.h"
#include "EventMap.h"
#include "GameTime.h"
#include "InstanceScript.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "PlayerMovementMgr.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "TemporarySummon.h"
#include "Vehicle.h"
#include "../pandaria_script_helpers.h"
#include "throne_of_thunder_dc.h"
#include <map>

using namespace ThroneOfThunder;
using namespace DCPandariaToT;

namespace
{
enum QonSpells
{
    // Qon
    SPELL_IMPALE                    = 134691,
    SPELL_THROW_SPEAR               = 134925,
    SPELL_RISING_ANGER              = 136324,
    SPELL_FIST_SMASH                = 136146,

    // What the spear leaves behind
    SPELL_FIRE_PATCH                = 134758,
    SPELL_STORM_PATCH               = 136421,
    SPELL_FROST_PATCH               = 136451,
    SPELL_FIRE_BURST                = 134759,
    SPELL_STORM_BURST               = 136498,
    SPELL_FROST_BURST               = 136520,
    SPELL_BURNING_CINDERS           = 137668,
    SPELL_STORM_CLOUD               = 137669,
    SPELL_FROZEN_BLOOD              = 137664,
    SPELL_ELECTRIFIED               = 136615,

    // Ro'shak
    SPELL_MOLTEN_INFERNO            = 134664,
    SPELL_MOLTEN_OVERLOAD           = 137221,
    SPELL_UNLEASHED_FLAME_MISSILE   = 134611,
    SPELL_UNLEASHED_FLAME           = 134628,
    SPELL_SCORCHED                  = 134647,

    // Quet'zal
    SPELL_LIGHTNING_STORM           = 136192,
    SPELL_ARCING_LIGHTNING          = 136193,
    SPELL_WIND_STORM_PULL           = 136591,
    SPELL_WIND_STORM                = 136577,
    SPELL_WHIRLING_WINDS            = 139167,

    // Dam'ren
    SPELL_FREEZE                    = 135145,
    SPELL_SHATTER                   = 135146,
    SPELL_SHATTER_NEAR              = 137709,
    SPELL_DEAD_ZONE                 = 135147,
    SPELL_DEAD_ZONE_FRONT_RIGHT     = 137226,
    SPELL_DEAD_ZONE_LEFT_RIGHT      = 137227,
    SPELL_DEAD_ZONE_FRONT_LEFT      = 137228,
    SPELL_DEAD_ZONE_FRONT_BACK      = 137229,
    SPELL_DEAD_ZONE_LEFT_BACK       = 137230,
    SPELL_DEAD_ZONE_BACK_RIGHT      = 137231,
    SPELL_SHIELD_FRONT              = 135361,       // the six above put two of these on him
    SPELL_SHIELD_LEFT               = 135199,
    SPELL_SHIELD_RIGHT              = 135223,
    SPELL_SHIELD_BACK               = 135225,
    SPELL_FROZEN_RESILIENCE         = 135142,
    SPELL_FROST_SPIKE               = 139177,

    // Cyclones
    SPELL_CYCLONE_WINDS             = 135570,       // in creature_template_addon
    SPELL_CYCLONE_FIRE              = 136159,
    SPELL_CYCLONE_FROST             = 136153,
    SPELL_CYCLONE_SEARCH            = 136161,
    SPELL_CYCLONE_CARRY             = 137654,
    SPELL_FREEZING_WINDS            = 136260,
    SPELL_BURNING_WINDS             = 136261,
    SPELL_FROZEN_SOLID              = 136892
};

enum QonTexts
{
    // 0 to 3 belong to his men in the hall
    TALK_AGGRO                      = 4,
    TALK_QUILEN_GONE                = 5,
    TALK_QUETZAL                    = 6,
    TALK_DAMREN                     = 7,
    TALK_ON_FOOT                    = 8,
    TALK_DEATH                      = 9
};

enum QonActions
{
    // To a quilen
    ACTION_QUILEN_FLY_IN            = 100,
    ACTION_QUILEN_FIGHT,
    ACTION_QUILEN_SUPPORT,
    ACTION_QUILEN_LAST_STAND,

    // To a cyclone
    ACTION_CYCLONE_RING,
    ACTION_CYCLONE_WANDER,
    ACTION_CYCLONE_LINE,
    ACTION_CYCLONE_IGNITE,
    ACTION_CYCLONE_FREEZE
};

enum QonMisc
{
    QUILEN_COUNT                    = 3,
    SPEAR_ARMS                      = 5,
    SPEAR_STEPS                     = 15,
    STORM_CYCLONES                  = 8,
    WANDERING_CYCLONES              = 5,
    MAX_HEAT                        = 100,
    FLAME_HEAT                      = 30,

    DISPLAY_SPEAR                   = 26757
};

// In the order in which he rides them
uint32 const Quilen[QUILEN_COUNT] = { NPC_ROSHAK, NPC_QUETZAL, NPC_DAMREN };
uint32 const QuilenData[QUILEN_COUNT] = { DATA_ROSHAK, DATA_QUETZAL, DATA_DAMREN };

Position const LandingPlaces[QUILEN_COUNT] =
{
    { 6046.7f, 4656.0f, 142.92f, 1.42f },
    { 6032.0f, 4651.0f, 142.92f, 1.42f },
    { 6062.0f, 4650.0f, 142.92f, 1.42f }
};

Position const Center               = { 6045.47f, 4693.22f, 142.92f, 0.0f };        // the middle of the winds
Position const HallCenter           = { 6045.5f, 4680.0f, 142.92f, 0.0f };          // of the whole hall with its steps
Position const StormPlace           = { 6045.69f, 4707.01f, 167.71f, 0.0f };
Position const BehindGate           = { 6045.8f, 4777.0f, 142.92f, 4.71f };
float const HallRadius              = 110.0f;
float const AirHeight               = 185.0f;
float const StormRadius             = 30.0f;
float const PatchDistance           = 4.0f;
float const PatchRadius             = 2.3f;
Milliseconds const FlightTime       = 4s;
Milliseconds const PatchLife        = 45s;

// The even floor. Places outside of it carry no fire, and nobody is chased beyond it.
bool IsOnFloor(Position const& place)
{
    return place.GetPositionX() > 5979.0f && place.GetPositionX() < 6113.0f && place.GetPositionY() > 4635.0f
        && place.GetPositionY() < 4733.0f;
}

void SetFlying(Creature* creature, bool fly)
{
    creature->SetCanFly(fly);
    creature->SetDisableGravity(fly);
}

// No more than count stacks on a bot
void LimitStacks(Unit* target, uint32 spellId, uint8 count)
{
    if (!IsBot(target))
        return;

    if (Aura* aura = GetAuraFor(target, spellId))
        if (aura->GetStackAmount() > count)
            aura->SetStackAmount(count);
}

// Quilen that died in a fight a restart of the server has cut off would come back only after days.
void RespawnFallenQuilen(Map* map)
{
    std::vector<ObjectGuid::LowType> fallen;
    time_t const now = GameTime::GetGameTime().count();
    for (auto const& [spawnId, time] : map->GetCreatureRespawnTimes())
        if (time > now)
            if (CreatureData const* data = sObjectMgr->GetCreatureData(spawnId))
                if (data->id == NPC_ROSHAK || data->id == NPC_QUETZAL || data->id == NPC_DAMREN)
                    fallen.push_back(spawnId);

    for (ObjectGuid::LowType spawnId : fallen)
        map->ForceCreatureRespawn(spawnId);
}
}

struct boss_iron_qon : public BossAI
{
    boss_iron_qon(Creature* creature) : BossAI(creature, DATA_IRON_QON) { }

    enum Events
    {
        EVENT_IMPALE = 1,
        EVENT_THROW_SPEAR,
        EVENT_FIST_SMASH,
        EVENT_CYCLONES,
        EVENT_CHANGE_CYCLONE,

        // They go on during a cast and between two quilen
        EVENT_CHECK_HALL,
        EVENT_NEXT_QUILEN,
        EVENT_QUILEN_LANDS,
        EVENT_PATCHES,
        EVENT_STORMS,
        EVENT_BERSERK
    };

    void Reset() override
    {
        _Reset();
        Forget();
        ClearPlayers();
        me->SetReactState(REACT_PASSIVE);
        SetRiding(true);
        ResetQuilen();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    }

    // Whoever sits on somebody is not sent home and would never be out of the evade mode again.
    void EnterEvadeMode(EvadeReason why) override
    {
        me->ExitVehicle();
        BossAI::EnterEvadeMode(why);
    }

    // Ro'shak has been struck.
    void DoAction(int32 action) override
    {
        if (action != ACTION_ENCOUNTER_START || me->IsEngaged() || me->IsInEvadeMode()
            || instance->GetBossState(DATA_IRON_QON) == DONE || !instance->CheckRequiredBosses(DATA_IRON_QON)
            || !FindQuilen())
            return;

        // Nobody can attack him, so he does not get into combat by himself.
        for (Player* player : GetPlayers())
            me->EngageWithTarget(player);
    }

    void JustEngagedWith(Unit* who) override
    {
        _JustEngagedWith(who);
        if (!me->IsEngaged())
            return;

        DCPandaria::SayIfText(me, TALK_AGGRO);
        _isChanging = true;
        LookForBots();
        SendAction(GetQuilen(0), ACTION_QUILEN_FLY_IN);

        events.ScheduleEvent(EVENT_IMPALE, 20s);
        events.ScheduleEvent(EVENT_THROW_SPEAR, 30s);
        _hallEvents.ScheduleEvent(EVENT_QUILEN_LANDS, FlightTime);
        _hallEvents.ScheduleEvent(EVENT_CHECK_HALL, 2s);
        _hallEvents.ScheduleEvent(EVENT_PATCHES, 300ms);
        _hallEvents.ScheduleEvent(EVENT_STORMS, 500ms);
        _hallEvents.ScheduleEvent(EVENT_BERSERK, 12min);
    }

    void JustDied(Unit* /*killer*/) override
    {
        DCPandaria::SayIfText(me, TALK_DEATH);
        _JustDied();
        ClearPlayers();
        for (uint32 i = 0; i < QUILEN_COUNT; ++i)
            if (Creature* quilen = GetQuilen(i))
            {
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, quilen);
                if (quilen->IsAlive())
                    quilen->DespawnOrUnsummon();
            }

        Forget();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/) override
    {
        if (!_isOnFoot)
            damage = 0;
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
        if (summon->GetEntry() != NPC_IRON_SPEAR)
            return;

        // Its patches go with it, so it stays as long as they burn: 3.6 seconds until it bursts, then PatchLife.
        MakeProp(summon);
        summon->SetDisplayId(DISPLAY_SPEAR);
        summon->DespawnOrUnsummon(49s);

        SpearField field;
        field.Spear = summon->GetGUID();
        field.Origin = summon->GetPosition();
        field.Angle = frand(0.0f, 2.0f * float(M_PI));
        _fields.push_back(field);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!me->IsEngaged())
        {
            _mountTimer += diff;
            if (_mountTimer >= 1000)
            {
                _mountTimer = 0;
                MountRoshak();
            }

            return;
        }

        if (!UpdateVictim())
            return;

        _hallEvents.Update(diff);
        while (uint32 eventId = _hallEvents.ExecuteEvent())
        {
            ExecuteHallEvent(eventId);
            if (!me->IsEngaged())
                return;
        }

        events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            ExecuteEvent(eventId);
            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        if (_isOnFoot)
            DoMeleeAttackIfReady();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_IMPALE:
            {
                // From the back of a quilen he strikes the one who fights it.
                Creature* quilen = _isChanging || _isOnFoot ? nullptr : GetQuilen(_current);
                Unit* victim = _isOnFoot ? me->GetVictim() : quilen ? quilen->GetVictim() : nullptr;
                if (!victim || !me->IsWithinDist(victim, 20.0f))
                {
                    events.Repeat(2s);
                    break;
                }

                me->CastSpell(victim, SPELL_IMPALE, true);
                events.Repeat(20s);
                break;
            }
            case EVENT_THROW_SPEAR:
            {
                Creature* quilen = _isChanging ? nullptr : GetQuilen(_current);
                Player* target = quilen ? PickFarFighterOnFloor(quilen) : nullptr;
                if (!target)
                {
                    events.Repeat(3s);
                    break;
                }

                me->CastSpell(target, SPELL_THROW_SPEAR, true);
                events.Repeat(30s, 42s);
                break;
            }
            case EVENT_FIST_SMASH:
                DoCastSelf(SPELL_FIST_SMASH);
                events.Repeat(20s);
                break;
            case EVENT_CYCLONES:
                for (uint32 i = 0; i < WANDERING_CYCLONES; ++i)
                    if (Creature* cyclone = me->SummonCreature(NPC_RUSHING_WINDS_2, PointFrom(Center, 30.0f,
                        float(i) * 2.0f * float(M_PI) / float(WANDERING_CYCLONES)), TEMPSUMMON_MANUAL_DESPAWN))
                    {
                        SendAction(cyclone, ACTION_CYCLONE_WANDER);
                        _cyclones.push_back(cyclone->GetGUID());
                    }
                break;
            case EVENT_CHANGE_CYCLONE:
                if (_cyclones.empty())
                    break;

                // Each one changes only once.
                SendAction(ObjectAccessor::GetCreature(*me, _cyclones.back()),
                    roll_chance_i(50) ? ACTION_CYCLONE_IGNITE : ACTION_CYCLONE_FREEZE);
                _cyclones.pop_back();
                events.Repeat(50s);
                break;
            default:
                break;
        }
    }

    // For the quilen, the cyclones and the clouds

    // A quilen has died or left.
    void LoseQuilen(Creature* quilen)
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, quilen);
        if (_isChanging || _isOnFoot || quilen->GetEntry() != Quilen[_current])
            return;

        _isChanging = true;
        _hallEvents.ScheduleEvent(EVENT_NEXT_QUILEN, 500ms);
    }

    // Lightning Storm on somebody who is not already in one
    void StartStorm(Creature* quilen)
    {
        Player* victim = PickFighter(me->GetMap(), HallCenter, HallRadius, [quilen](Player* player)
        {
            return player != quilen->GetVictim() && !IsTank(player) && !player->GetVehicle()
                && !HasAuraFor(player, SPELL_LIGHTNING_STORM);
        });

        if (victim)
            Imprison(victim, 30000);
    }

    // Somebody has clicked a cloud.
    void FreeFromStorm(ObjectGuid cloud, Unit const* clicker)
    {
        for (Storm const& storm : _storms)
            if (storm.Cloud == cloud && storm.Victim != clicker->GetGUID())
                if (Player* victim = ObjectAccessor::GetPlayer(*me, storm.Victim))
                    RemoveAuraFor(victim, SPELL_LIGHTNING_STORM);
    }

    std::vector<Player*> GetPlayers() const
    {
        return GetFighters(me->GetMap(), HallCenter, HallRadius);
    }

    bool HasBots() const
    {
        return _hasBots;
    }

private:
    struct QuilenSpawn
    {
        ObjectGuid::LowType SpawnId = 0;
        ObjectGuid Guid;
    };

    // Where the spear stands and what has grown out of it
    struct SpearField
    {
        ObjectGuid Spear;
        Position Origin;
        float Angle = 0.0f;
        uint32 Quilen = 0;                      // whose element, once the spear has burst
        uint32 Step = 0;
        int32 Wait = 3600;
        int32 Left = 0;
        std::vector<Position> Patches;
    };

    struct Storm
    {
        ObjectGuid Victim;
        ObjectGuid Cloud;
        int32 Left = 0;
        uint32 Age = 0;
    };

    void ExecuteHallEvent(uint32 eventId)
    {
        switch (eventId)
        {
            case EVENT_CHECK_HALL:
                if (IsWipe(me->GetMap(), HallCenter, HallRadius))
                {
                    EnterEvadeMode(EVADE_REASON_NO_HOSTILES);
                    return;
                }

                FetchBots();
                LookForBots();
                for (Player* player : GetPlayers())
                {
                    if (!me->IsInCombatWith(player))
                        me->EngageWithTarget(player);

                    for (uint32 i = 0; i < QUILEN_COUNT; ++i)
                        if (Creature* quilen = GetQuilen(i))
                            if (quilen->IsAlive() && quilen->IsInCombat() && !quilen->IsInCombatWith(player))
                                quilen->EngageWithTarget(player);
                }

                _hallEvents.Repeat(2s);
                break;
            case EVENT_NEXT_QUILEN:
                CallNextQuilen();
                break;
            case EVENT_QUILEN_LANDS:
            {
                Creature* quilen = GetQuilen(_current);
                if (!quilen || !quilen->IsAlive())
                {
                    CallNextQuilen();
                    break;
                }

                SendAction(quilen, ACTION_QUILEN_FIGHT);
                if (!me->GetVehicle())
                    Mount(quilen);

                if (_current == 1)
                    DCPandaria::SayIfText(me, TALK_QUETZAL);
                else if (_current == 2)
                    DCPandaria::SayIfText(me, TALK_DAMREN);

                if (IsHeroic())
                    SendAction(GetQuilen((_current + 1) % QUILEN_COUNT), ACTION_QUILEN_SUPPORT);

                _isChanging = false;
                break;
            }
            case EVENT_PATCHES:
                _hallEvents.Repeat(300ms);
                StepFields(300);
                break;
            case EVENT_STORMS:
                _hallEvents.Repeat(500ms);
                StepStorms(500);
                break;
            case EVENT_BERSERK:
                me->CastSpell(me, SPELL_BERSERK, true);
                for (uint32 i = 0; i < QUILEN_COUNT; ++i)
                    if (Creature* quilen = GetQuilen(i))
                        if (quilen->IsAlive())
                            quilen->CastSpell(quilen, SPELL_BERSERK, true);
                break;
            default:
                break;
        }
    }

    // What the script itself remembers of a fight
    void Forget()
    {
        _hallEvents.Reset();
        _fields.clear();
        _storms.clear();
        _cyclones.clear();
        _nextHit.clear();
        _clock = 0;
        _current = 0;
        _isChanging = false;
        _isOnFoot = false;
    }

    void ClearPlayers()
    {
        for (uint32 spellId : { SPELL_IMPALE, SPELL_BURNING_CINDERS, SPELL_STORM_CLOUD, SPELL_FROZEN_BLOOD,
            SPELL_ELECTRIFIED, SPELL_SCORCHED, SPELL_LIGHTNING_STORM, SPELL_ARCING_LIGHTNING, SPELL_WIND_STORM_PULL,
            SPELL_WIND_STORM, SPELL_FREEZE, SPELL_DEAD_ZONE, SPELL_FREEZING_WINDS, SPELL_BURNING_WINDS,
            SPELL_FROZEN_SOLID })
            RemoveAuraFromPlayers(me, spellId);
    }

    void SetRiding(bool riding)
    {
        me->RemoveUnitFlag(UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
        if (riding)
            me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
        else
            me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
    }

    void LookForBots()
    {
        _hasBots = false;
        for (Player* player : GetPlayers())
            _hasBots = _hasBots || IsBot(player);
    }

    // Bots that were behind one of the two gates when they closed
    void FetchBots()
    {
        for (Player* player : GetFighters(me->GetMap(), BehindGate, 90.0f))
            if (IsBot(player) && std::abs(player->GetPositionZ() - 146.0f) < 15.0f
                && !player->GetMovementMgr().IsBeingTeleported()
                && (player->GetPositionY() > 4787.0f
                || (player->GetPositionX() < 6001.0f && player->GetPositionY() > 4745.0f)))
                player->NearTeleportTo(BehindGate.GetPositionX(), BehindGate.GetPositionY(),
                    BehindGate.GetPositionZ() + 0.5f, BehindGate.GetOrientation());
    }

    bool FindQuilen()
    {
        for (uint32 i = 0; i < QUILEN_COUNT; ++i)
        {
            Creature* quilen = instance->GetCreature(QuilenData[i]);
            if (!quilen || !quilen->IsAlive() || !quilen->IsAIEnabled)
                return false;

            _quilen[i].SpawnId = quilen->GetSpawnId();
            _quilen[i].Guid = quilen->GetGUID();
        }

        return true;
    }

    Creature* GetQuilen(uint32 index) const
    {
        return ObjectAccessor::GetCreature(*me, _quilen[index].Guid);
    }

    // They come back as new creatures.
    void ResetQuilen()
    {
        for (QuilenSpawn& spawn : _quilen)
        {
            if (!spawn.SpawnId)
                continue;

            if (Creature* quilen = ObjectAccessor::GetCreature(*me, spawn.Guid))
            {
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, quilen);
                quilen->Respawn(true);
            }
            else
                me->GetMap()->ForceCreatureRespawn(spawn.SpawnId);

            spawn = QuilenSpawn();
        }
    }

    void Mount(Creature* quilen)
    {
        me->EnterVehicle(quilen, 0);
        SetRiding(true);
        quilen->RemoveNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
    }

    // Before the fight he sits on Ro'shak.
    void MountRoshak()
    {
        if (!me->IsAlive() || instance->GetBossState(DATA_IRON_QON) == DONE)
            return;

        for (uint32 data : QuilenData)
        {
            // After a restart of the server a fallen one is there, as a dead creature.
            Creature* quilen = instance->GetCreature(data);
            if (!quilen || !quilen->IsAlive())
            {
                RespawnFallenQuilen(me->GetMap());
                break;
            }
        }

        if (me->GetVehicle() || me->HasUnitState(UNIT_STATE_EVADE))
            return;

        Creature* roshak = instance->GetCreature(DATA_ROSHAK);
        if (roshak && roshak->IsInWorld() && roshak->IsAlive() && !roshak->IsInCombat())
            Mount(roshak);
    }

    void CallNextQuilen()
    {
        DCPandaria::SayIfText(me, TALK_QUILEN_GONE);
        me->ExitVehicle();
        SetRiding(true);
        ++_current;
        if (_current >= QUILEN_COUNT)
        {
            FightOnFoot();
            return;
        }

        Position const& place = LandingPlaces[_current];
        me->GetMotionMaster()->MoveJump(PointFrom(place, 4.0f, place.GetOrientation() + float(M_PI)), 30.0f, 15.0f);
        SendAction(GetQuilen(_current), ACTION_QUILEN_FLY_IN);
        _hallEvents.ScheduleEvent(EVENT_QUILEN_LANDS, FlightTime);
    }

    void FightOnFoot()
    {
        _current = QUILEN_COUNT - 1;
        _isChanging = false;
        _isOnFoot = true;
        DCPandaria::SayIfText(me, TALK_ON_FOOT);
        SetRiding(false);
        me->SetReactState(REACT_AGGRESSIVE);
        DoZoneInCombat();
        for (Player* player : GetPlayers())
            me->EngageWithTarget(player);

        DoCastSelf(SPELL_RISING_ANGER, true);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        events.Reset();
        events.ScheduleEvent(EVENT_CYCLONES, 5s);
        events.ScheduleEvent(EVENT_IMPALE, 20s);
        events.ScheduleEvent(EVENT_FIST_SMASH, IsHeroic() ? 60s : 20s);
        events.ScheduleEvent(EVENT_CHANGE_CYCLONE, 45s);

        if (IsHeroic())
            for (uint32 i = 0; i < QUILEN_COUNT; ++i)
                SendAction(GetQuilen(i), ACTION_QUILEN_LAST_STAND);
    }

    Player* PickFarFighterOnFloor(Creature const* quilen) const
    {
        Player* target = PickFighter(me->GetMap(), HallCenter, HallRadius, [quilen](Player* player)
        {
            return player != quilen->GetVictim() && !IsTank(player) && !player->GetVehicle() && IsOnFloor(*player);
        });

        return target ? target : PickFighter(me->GetMap(), HallCenter, HallRadius, [](Player* player)
        {
            return IsOnFloor(*player);
        });
    }

    // The spears: burst, let the arms grow, strike whoever stands in them

    void StepFields(uint32 time)
    {
        _clock += time;
        for (std::size_t i = 0; i < _fields.size();)
        {
            SpearField& field = _fields[i];
            if (field.Wait > 0)
            {
                field.Wait -= int32(time);
                if (field.Wait <= 0)
                    BurstSpear(field);
            }
            else
            {
                field.Left -= int32(time);
                if (field.Left <= 0)
                {
                    _fields.erase(_fields.begin() + i);
                    continue;
                }

                if (field.Step < SPEAR_STEPS)
                    GrowArms(field);
            }

            ++i;
        }

        if (_fields.empty())
            return;

        for (Player* player : GetPlayers())
        {
            uint32& nextHit = _nextHit[player->GetGUID()];
            if (nextHit > _clock || player->GetVehicle() || player->HasAura(SPELL_ELECTRIFIED))
                continue;

            for (SpearField const& field : _fields)
                if (IsInPatch(field, player))
                {
                    nextHit = _clock + 2500;
                    StrikeByPatch(player, field.Quilen);
                    break;
                }
        }
    }

    static bool IsInPatch(SpearField const& field, Player const* player)
    {
        for (Position const& patch : field.Patches)
            if (player->GetExactDist2dSq(&patch) <= PatchRadius * PatchRadius)
                return true;

        return false;
    }

    void BurstSpear(SpearField& field)
    {
        field.Quilen = Quilen[_current];
        field.Left = int32(PatchLife.count());
        uint32 const burst = field.Quilen == NPC_ROSHAK ? SPELL_FIRE_BURST
            : field.Quilen == NPC_QUETZAL ? SPELL_STORM_BURST : SPELL_FROST_BURST;
        me->CastSpell(field.Origin.GetPositionX(), field.Origin.GetPositionY(), field.Origin.GetPositionZ(), burst,
            true);
        AddPatch(field, field.Origin);
    }

    void GrowArms(SpearField& field)
    {
        ++field.Step;
        field.Angle += 0.06f;
        for (uint32 arm = 0; arm < SPEAR_ARMS; ++arm)
        {
            Position const place = PointFrom(field.Origin, float(field.Step) * PatchDistance,
                field.Angle + float(arm) * 2.0f * float(M_PI) / float(SPEAR_ARMS));
            if (IsOnFloor(place))
                AddPatch(field, place);
        }
    }

    // Only a patch that can be seen burns: a place out of the spear's sight stays free.
    void AddPatch(SpearField& field, Position const& place)
    {
        Creature* spear = ObjectAccessor::GetCreature(*me, field.Spear);
        if (!spear)
            return;

        uint32 const patch = field.Quilen == NPC_ROSHAK ? SPELL_FIRE_PATCH
            : field.Quilen == NPC_QUETZAL ? SPELL_STORM_PATCH : SPELL_FROST_PATCH;
        if (spear->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), patch, true)
            == SPELL_CAST_OK)
            field.Patches.push_back(place);
    }

    void StrikeByPatch(Player* player, uint32 quilen)
    {
        uint32 const spellId = quilen == NPC_ROSHAK ? SPELL_BURNING_CINDERS
            : quilen == NPC_QUETZAL ? SPELL_STORM_CLOUD : SPELL_FROZEN_BLOOD;
        me->AddAura(SpellFor(me, spellId), player);
        LimitStacks(player, spellId, 2);
        StrikeFor(me, player, spellId, SpareBot(player, ValueOf(me, spellId, EFFECT_1), 5));
        if (spellId != SPELL_STORM_CLOUD || !player->IsAlive())
            return;

        Aura const* aura = GetAuraFor(player, SPELL_STORM_CLOUD);
        if (!aura || aura->GetStackAmount() < 3)
            return;

        RemoveAuraFor(player, SPELL_STORM_CLOUD);
        me->AddAura(SPELL_ELECTRIFIED, player);
    }

    // The Lightning Storms

    void Imprison(Player* victim, int32 time)
    {
        Aura* aura = me->AddAura(SpellFor(me, SPELL_LIGHTNING_STORM), victim);
        if (!aura)
            return;

        aura->SetDuration(time);
        Storm storm;
        storm.Victim = victim->GetGUID();
        storm.Left = time;
        if (Creature* cloud = me->SummonCreature(NPC_LIGHTNING_CLOUD, victim->GetPosition(), TEMPSUMMON_TIMED_DESPAWN,
            uint32(time)))
            storm.Cloud = cloud->GetGUID();

        _storms.push_back(storm);
    }

    void StepStorms(uint32 time)
    {
        std::vector<Storm> const storms = std::move(_storms);
        _storms.clear();
        for (Storm storm : storms)
        {
            storm.Left -= int32(time);
            storm.Age += time;
            Player* victim = ObjectAccessor::GetPlayer(*me, storm.Victim);
            if (victim && victim->IsAlive() && _hasBots && storm.Age >= 8000)
                RemoveAuraFor(victim, SPELL_LIGHTNING_STORM);

            if (victim && victim->IsAlive() && storm.Left > 0 && HasAuraFor(victim, SPELL_LIGHTNING_STORM))
            {
                _storms.push_back(storm);
                if (storm.Age % 2000 == 0)
                    LeapToNext();
                continue;
            }

            if (Creature* cloud = ObjectAccessor::GetCreature(*me, storm.Cloud))
                cloud->DespawnOrUnsummon();

            // It takes the next one if its prisoner dies.
            if (victim && !victim->IsAlive() && storm.Left > 2000)
                if (Player* next = FindNearest(victim, 40.0f, SPELL_LIGHTNING_STORM))
                    Imprison(next, storm.Left);
        }
    }

    Player* FindNearest(Player const* from, float radius, uint32 withoutSpell) const
    {
        Player* nearest = nullptr;
        for (Player* player : GetPlayers())
            if (player != from && !HasAuraFor(player, withoutSpell) && player->GetExactDist2d(from) <= radius
                && (!nearest || player->GetExactDist2dSq(from) < nearest->GetExactDist2dSq(from)))
                nearest = player;

        return nearest;
    }

    // An arc jumps from somebody who has one to somebody close who has none.
    void LeapToNext()
    {
        std::vector<Player*> carriers;
        for (Player* player : GetPlayers())
            if (HasAuraFor(player, SPELL_LIGHTNING_STORM) || HasAuraFor(player, SPELL_ARCING_LIGHTNING))
                carriers.push_back(player);

        if (carriers.empty() || (_hasBots && carriers.size() > (Is25ManRaid() ? 6u : 3u)))
            return;

        Player const* carrier = carriers[urand(0, uint32(carriers.size()) - 1)];
        Player* next = FindNearest(carrier, 10.0f, SPELL_ARCING_LIGHTNING);
        if (!next || HasAuraFor(next, SPELL_LIGHTNING_STORM))
            return;

        if (Aura* aura = me->AddAura(SpellFor(me, SPELL_ARCING_LIGHTNING), next))
            if (IsBot(next))
                aura->SetDuration(8000);
    }

    EventMap _hallEvents;
    QuilenSpawn _quilen[QUILEN_COUNT];
    std::vector<SpearField> _fields;
    std::vector<Storm> _storms;
    std::vector<ObjectGuid> _cyclones;          // that wander and neither burn nor freeze yet
    std::map<ObjectGuid, uint32> _nextHit;      // when a patch may strike the player again
    uint32 _clock = 0;
    uint32 _mountTimer = 0;
    uint32 _current = 0;                        // the quilen he rides
    bool _isChanging = false;                   // between two quilen
    bool _isOnFoot = false;
    bool _hasBots = false;
};

namespace
{
// His script, as long as the fight lasts
boss_iron_qon* GetQon(WorldObject const* object)
{
    InstanceScript* instance = object->GetInstanceScript();
    Creature* qon = instance ? instance->GetCreature(DATA_IRON_QON) : nullptr;
    return qon && qon->IsEngaged() ? CAST_AI(boss_iron_qon, qon->AI()) : nullptr;
}

// Everybody within 9 yards counts for a group.
uint32 CountGroup(std::vector<Player*> const& players, Player const* middle)
{
    return uint32(std::count_if(players.begin(), players.end(), [middle](Player const* player)
    {
        return player->GetExactDist2d(middle) <= 9.0f;
    }));
}
}

// 68079, 68080, 68081 - Ro'shak, Quet'zal and Dam'ren
struct npc_iron_qon_quilen : public ScriptedAI
{
    npc_iron_qon_quilen(Creature* creature) : ScriptedAI(creature)
    {
        if (me->GetEntry() != NPC_ROSHAK)
            return;

        me->setPowerType(POWER_ENERGY);
        me->SetMaxPower(POWER_ENERGY, MAX_HEAT);
        me->SetRegeneratingPower(false);
    }

    enum Mode
    {
        MODE_WAITING,                   // before the fight, or until it is his turn
        MODE_FLYING,                    // on the way to the ground
        MODE_GROUND,
        MODE_STORM,                     // Quet'zal above his Wind Storm
        MODE_AIR                        // heroic: away, with or without helping from there
    };

    enum Events
    {
        EVENT_HEAT = 1,
        EVENT_LIGHTNING_STORM,
        EVENT_WIND_STORM,
        EVENT_FREEZE,
        EVENT_DEAD_ZONE,

        // From the air
        EVENT_AIR_FLAME,
        EVENT_AIR_WINDS,
        EVENT_AIR_SPIKES,

        // They go on during a cast
        EVENT_OVERLOAD_STEP,
        EVENT_LAND,
        EVENT_STORM_PULL,
        EVENT_STORM_RINGS,
        EVENT_STORM_STEP,
        EVENT_STORM_END,
        EVENT_STORM_LANDED,
        EVENT_SHATTER,
        EVENT_ZONE_STEP,
        EVENT_RESILIENCE
    };

    void Reset() override
    {
        _events.Reset();
        _steps.Reset();
        _mode = MODE_WAITING;
        _heat = 0;
        _hasLeft = false;
        _isLeaving = false;
        me->SetPower(POWER_ENERGY, 0);
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        if (_mode == MODE_WAITING && me->GetEntry() == NPC_ROSHAK)
            if (InstanceScript* instance = me->GetInstanceScript())
                SendAction(instance->GetCreature(DATA_IRON_QON), ACTION_ENCOUNTER_START);
    }

    // During the fight only Qon decides when it is over.
    void EnterEvadeMode(EvadeReason why) override
    {
        if (_mode == MODE_WAITING && !GetQon(me))
            ScriptedAI::EnterEvadeMode(why);
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_QUILEN_FLY_IN:
                FlyIn();
                break;
            case ACTION_QUILEN_FIGHT:
                Fight();
                break;
            case ACTION_QUILEN_SUPPORT:
                RiseUp();
                switch (me->GetEntry())
                {
                    case NPC_ROSHAK:
                        _events.ScheduleEvent(EVENT_AIR_FLAME, 25s);
                        break;
                    case NPC_QUETZAL:
                        _events.ScheduleEvent(EVENT_AIR_WINDS, 15s);
                        _events.ScheduleEvent(EVENT_LIGHTNING_STORM, 35s);
                        break;
                    default:
                        _events.ScheduleEvent(EVENT_AIR_SPIKES, 20s);
                        break;
                }
                break;
            case ACTION_QUILEN_LAST_STAND:
                if (_mode == MODE_GROUND)
                    break;

                FlyIn();
                _steps.ScheduleEvent(EVENT_LAND, FlightTime);
                break;
            default:
                break;
        }
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/) override
    {
        if (me->GetEntry() == NPC_DAMREN && attacker && damage)
            if (Player* player = attacker->GetCharmerOrOwnerPlayerOrPlayerItself())
            {
                if (IsBot(player) && IsInDeadZone(player))
                    damage /= 2;

                _thrownBack[player->GetGUID()] += damage / 10;
            }

        if (!me->GetMap()->IsHeroic() || _hasLeft || !me->HealthBelowPctDamaged(25, damage))
            return;

        _hasLeft = true;
        damage = std::min<uint32>(damage, me->GetHealth() - 1);
        if (boss_iron_qon* qon = GetQon(me))
            qon->LoseQuilen(me);

        // Dam'ren stays for the last part, the others fly away.
        _isLeaving = me->GetEntry() != NPC_DAMREN;
    }

    void JustDied(Unit* /*killer*/) override
    {
        RemoveAuraFromPlayers(me, SPELL_FREEZE);
        if (boss_iron_qon* qon = GetQon(me))
            qon->LoseQuilen(me);
    }

    void UpdateAI(uint32 diff) override
    {
        if (_mode == MODE_WAITING)
        {
            _checkTimer += diff;
            if (_checkTimer >= 2000)
            {
                _checkTimer = 0;
                CheckBeforeFight();
            }

            return;
        }

        if (!GetQon(me))
            return;

        if (_isLeaving)
        {
            _isLeaving = false;
            RiseUp();
        }

        _steps.Update(diff);
        while (uint32 eventId = _steps.ExecuteEvent())
            ExecuteStep(eventId);

        if (_mode == MODE_FLYING || _mode == MODE_STORM)
            return;

        // His victim must not turn him while his sides are closed.
        bool const isAiming = _zoneAim.IsRunning(me);
        if (_mode == MODE_GROUND && !isAiming && !UpdateVictim())
            return;

        _events.Update(diff);
        if (isAiming || me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = _events.ExecuteEvent())
        {
            ExecuteEvent(eventId);
            if (me->HasUnitState(UNIT_STATE_CASTING) || _mode == MODE_STORM)
                return;
        }

        if (_mode == MODE_GROUND)
            DoMeleeAttackIfReady();
    }

private:
    void ExecuteEvent(uint32 eventId)
    {
        boss_iron_qon* qon = GetQon(me);
        if (!qon)
            return;

        switch (eventId)
        {
            case EVENT_HEAT:
                _events.Repeat(900ms);
                GainHeat(qon);
                break;
            case EVENT_LIGHTNING_STORM:
                qon->StartStorm(me);
                _events.Repeat(_mode == MODE_AIR ? 40s : 20s);
                break;
            case EVENT_WIND_STORM:
                _events.Repeat(90s);
                StartWindStorm();
                break;
            case EVENT_FREEZE:
                _events.Repeat(16500ms);
                if (Player* target = PickFarFighter(me, HallCenter, HallRadius))
                {
                    me->AddAura(SpellFor(me, SPELL_FREEZE), target);
                    _frozenGuid = target->GetGUID();
                    _steps.RescheduleEvent(EVENT_SHATTER, 1s, 5s);
                }
                break;
            case EVENT_DEAD_ZONE:
                _events.Repeat(15s);
                StartDeadZone();
                break;
            case EVENT_AIR_FLAME:
                if (Player* target = FindGroup(qon->GetPlayers(), 1))
                    me->CastSpell(target, SPELL_UNLEASHED_FLAME_MISSILE, true);
                _events.Repeat(32s);
                break;
            case EVENT_AIR_WINDS:
                if (Player* target = PickFighter(me->GetMap(), HallCenter, HallRadius, [](Player* player)
                    { return IsOnFloor(*player); }))
                    SendWinds(target);
                _events.Repeat(25s);
                break;
            case EVENT_AIR_SPIKES:
                for (uint32 i = 0; i < (me->GetMap()->Is25ManRaid() ? 5u : 2u); ++i)
                    if (Player* target = PickFighter(me->GetMap(), HallCenter, HallRadius, [](Player* player)
                        { return !IsTank(player); }))
                        me->CastSpell(target, SPELL_FROST_SPIKE, true);
                _events.Repeat(20s);
                break;
            default:
                break;
        }
    }

    void ExecuteStep(uint32 eventId)
    {
        switch (eventId)
        {
            case EVENT_OVERLOAD_STEP:
                SetHeat(_heat > 10 ? _heat - 10 : 0);
                if (_heat && me->HasUnitState(UNIT_STATE_CASTING))
                    _steps.Repeat(1s);
                else
                    SetHeat(0);
                break;
            case EVENT_LAND:
                Fight();
                break;
            case EVENT_STORM_PULL:
                PullPlayers();
                break;
            case EVENT_STORM_RINGS:
                SummonRings();
                break;
            case EVENT_STORM_STEP:
                _steps.Repeat(500ms);
                StepWindStorm();
                break;
            case EVENT_STORM_END:
                _steps.CancelEvent(EVENT_STORM_STEP);
                me->GetMotionMaster()->MovePoint(0, Center, FORCED_MOVEMENT_NONE, 12.0f, false);
                _steps.ScheduleEvent(EVENT_STORM_LANDED, 2500ms);
                break;
            case EVENT_STORM_LANDED:
                SetFlying(me, false);
                _mode = MODE_GROUND;
                me->SetReactState(REACT_AGGRESSIVE);
                break;
            case EVENT_SHATTER:
                Shatter();
                break;
            case EVENT_ZONE_STEP:
                StepDeadZone();
                break;
            case EVENT_RESILIENCE:
                _steps.Repeat(1s);
                ThrowBack();
                break;
            default:
                break;
        }
    }

    // Until his turn comes
    void CheckBeforeFight()
    {
        InstanceScript* instance = me->GetInstanceScript();
        if (!instance || GetQon(me))
            return;

        if (instance->GetBossState(DATA_IRON_QON) == DONE)
        {
            me->DespawnOrUnsummon();
            return;
        }

        // Qon has not taken up the fight.
        if (me->IsInCombat())
        {
            ScriptedAI::EnterEvadeMode(EVADE_REASON_OTHER);
            return;
        }

        if (me->GetEntry() != NPC_ROSHAK)
            return;

        if (me->FindNearestCreature(NPC_MANCHU, 150.0f) || me->FindNearestCreature(NPC_WEISHEN, 150.0f))
        {
            me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
            _botSeconds = 0;
            return;
        }

        me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_IMMUNE_TO_PC
            | UNIT_FLAG_IMMUNE_TO_NPC);
        // A raid of bots that stands here and does not strike him: Qon begins without the blow.
        _botSeconds = IsRaidOfBotsWaiting(me->GetMap(), HallCenter, HallRadius) ? _botSeconds + 2 : 0;
        if (_botSeconds >= 90)
        {
            _botSeconds = 0;
            SendAction(instance->GetCreature(DATA_IRON_QON), ACTION_ENCOUNTER_START);
        }
    }

    Position const& GetLandingPlace() const
    {
        return LandingPlaces[me->GetEntry() == NPC_ROSHAK ? 0 : me->GetEntry() == NPC_QUETZAL ? 1 : 2];
    }

    // In the air nobody can reach him, but he still has to be able to hit the players.
    void LeaveGround()
    {
        _events.Reset();
        _steps.Reset();
        me->InterruptNonMeleeSpells(true);
        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        me->RemoveUnitFlag(UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
        me->SetStandState(UNIT_STAND_STATE_STAND);
        SetFlying(me, true);
        me->GetMotionMaster()->Clear();
    }

    void FlyIn()
    {
        LeaveGround();
        _mode = MODE_FLYING;
        float const speed = std::max(me->GetExactDist(GetLandingPlace()), 10.0f) / 3.5f;
        me->GetMotionMaster()->MovePoint(0, GetLandingPlace(), FORCED_MOVEMENT_NONE, speed, false);
    }

    void RiseUp()
    {
        LeaveGround();
        _mode = MODE_AIR;
        SetHeat(0);
        me->GetMotionMaster()->MoveCirclePath(HallCenter.GetPositionX(), HallCenter.GetPositionY(), AirHeight, 35.0f,
            true, 12, FORCED_MOVEMENT_FLY, 14.0f);
    }

    void Fight()
    {
        boss_iron_qon* qon = GetQon(me);
        if (!qon)
            return;

        _mode = MODE_GROUND;
        _events.Reset();
        me->GetMotionMaster()->Clear();
        if (me->GetExactDist(GetLandingPlace()) > 3.0f)
            me->NearTeleportTo(GetLandingPlace().GetPositionX(), GetLandingPlace().GetPositionY(),
                GetLandingPlace().GetPositionZ(), GetLandingPlace().GetOrientation());

        SetFlying(me, false);
        me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
        me->SetReactState(REACT_AGGRESSIVE);
        for (Player* player : qon->GetPlayers())
            me->EngageWithTarget(player);

        if (InstanceScript* instance = me->GetInstanceScript())
            instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);

        switch (me->GetEntry())
        {
            case NPC_ROSHAK:
                _events.ScheduleEvent(EVENT_HEAT, 900ms);
                _infernoWait = 8000;
                break;
            case NPC_QUETZAL:
                _events.ScheduleEvent(EVENT_LIGHTNING_STORM, 13s);
                if (!_hasLeft)
                    _events.ScheduleEvent(EVENT_WIND_STORM, 45s);
                break;
            default:
                _events.ScheduleEvent(EVENT_FREEZE, 2s);
                _events.ScheduleEvent(EVENT_DEAD_ZONE, 5s);
                _steps.ScheduleEvent(EVENT_RESILIENCE, 1s);
                break;
        }
    }

    // Ro'shak

    void SetHeat(uint32 heat)
    {
        _heat = heat;
        if (me->GetEntry() == NPC_ROSHAK)
            me->SetPower(POWER_ENERGY, heat);
    }

    // Called every 900 ms. The flame lets the heat out; with more than 95 he burns everybody for ten seconds.
    void GainHeat(boss_iron_qon* qon)
    {
        SetHeat(std::min<uint32>(_heat + (qon->HasBots() ? 3 : 5), MAX_HEAT));
        if (_heat > 95)
        {
            DoCastSelf(SPELL_MOLTEN_OVERLOAD);
            _steps.RescheduleEvent(EVENT_OVERLOAD_STEP, 1s);
            return;
        }

        _infernoWait -= std::min<uint32>(_infernoWait, 900);
        if (!_infernoWait && _heat > 10)
        {
            _infernoWait = 8000;
            DoCastSelf(SPELL_MOLTEN_INFERNO);
            return;
        }

        if (_heat < FLAME_HEAT)
            return;

        uint32 const size = qon->HasBots() && _heat >= 2 * FLAME_HEAT ? 1 : me->GetMap()->Is25ManRaid() ? 5 : 3;
        if (Player* target = FindGroup(qon->GetPlayers(), size))
        {
            SetHeat(_heat - FLAME_HEAT);
            me->CastSpell(target, SPELL_UNLEASHED_FLAME_MISSILE, true);
        }
    }

    // Somebody with at least that many players around, himself included; the biggest group if any size will do
    static Player* FindGroup(std::vector<Player*> const& players, uint32 size)
    {
        std::vector<Player*> found;
        uint32 biggest = 0;
        for (Player* player : players)
        {
            uint32 const count = CountGroup(players, player);
            if (count < size || (size == 1 && count < biggest))
                continue;

            if (size == 1 && count > biggest)
                found.clear();

            biggest = std::max(biggest, count);
            found.push_back(player);
        }

        return found.empty() ? nullptr : found[urand(0, uint32(found.size()) - 1)];
    }

    // Quet'zal

    void StartWindStorm()
    {
        _mode = MODE_STORM;
        me->InterruptNonMeleeSpells(true);
        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        SetFlying(me, true);
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MovePoint(0, StormPlace, FORCED_MOVEMENT_NONE, 14.0f, false);
        _stormStep = 0;
        _steps.ScheduleEvent(EVENT_STORM_PULL, 2s);
        _steps.ScheduleEvent(EVENT_STORM_RINGS, 3500ms);
        _steps.ScheduleEvent(EVENT_STORM_STEP, 4s);
        _steps.ScheduleEvent(EVENT_STORM_END, 23s);
    }

    void PullPlayers()
    {
        boss_iron_qon* qon = GetQon(me);
        if (!qon)
            return;

        for (Player* player : qon->GetPlayers())
        {
            if (IsBot(player) || player->GetVehicle() || player->GetMovementMgr().IsBeingTeleported()
                || player->HasUnitState(UNIT_STATE_STUNNED | UNIT_STATE_ROOT))
                continue;

            me->AddAura(SPELL_WIND_STORM_PULL, player);
            Position const place = PointFrom(Center, frand(0.0f, 4.0f), frand(0.0f, 2.0f * float(M_PI)));
            player->GetMotionMaster()->MoveJump(place, std::max(player->GetExactDist2d(&place), 10.0f), 12.0f);
        }
    }

    void SummonRings()
    {
        for (uint32 i = 0; i < STORM_CYCLONES; ++i)
            if (Creature* cyclone = me->SummonCreature(NPC_RUSHING_WINDS_2, PointFrom(Center, 7.0f + 3.0f * float(i),
                frand(0.0f, 2.0f * float(M_PI))), TEMPSUMMON_TIMED_DESPAWN, 22000))
                SendAction(cyclone, ACTION_CYCLONE_RING);
    }

    void StepWindStorm()
    {
        ++_stormStep;
        for (Player* player : GetFighters(me->GetMap(), Center, StormRadius))
            if (!IsBot(player))
                HoldAura(me, player, SPELL_WIND_STORM, 1500ms);
            else if (_stormStep % 4 == 0)
                StrikeSparing(me, player, SPELL_WIND_STORM, 3);
    }

    // A wind that runs from one end of the hall to the other, over the target
    void SendWinds(Player const* target)
    {
        float const angle = frand(0.0f, 2.0f * float(M_PI));
        Position start = PointFrom(target->GetPosition(), 40.0f, angle + float(M_PI));
        start.m_positionZ = Center.GetPositionZ();
        start.SetOrientation(angle);
        if (Creature* winds = me->SummonCreature(NPC_RUSHING_WINDS_2, start, TEMPSUMMON_TIMED_DESPAWN, 7000))
            SendAction(winds, ACTION_CYCLONE_LINE);
    }

    // Dam'ren

    void Shatter()
    {
        boss_iron_qon* qon = GetQon(me);
        Player* target = ObjectAccessor::GetPlayer(*me, _frozenGuid);
        _frozenGuid.Clear();
        if (!qon || !target)
            return;

        RemoveAuraFor(target, SPELL_FREEZE);
        if (!target->IsAlive())
            return;

        for (Player* player : qon->GetPlayers())
            if (player != target && player->GetExactDist2d(target) <= 8.0f)
                StrikeSparing(me, player, SPELL_SHATTER_NEAR, 5);

        me->CastSpell(target, SPELL_SHATTER, true);
    }

    void StartDeadZone()
    {
        struct Zone
        {
            uint32 SpellId;
            float First;
            float Second;
        };

        float const right = -0.5f * float(M_PI);
        float const left = 0.5f * float(M_PI);
        float const back = float(M_PI);
        Zone const zones[] =
        {
            { SPELL_DEAD_ZONE_FRONT_RIGHT, 0.0f, right },
            { SPELL_DEAD_ZONE_LEFT_RIGHT,  left, right },
            { SPELL_DEAD_ZONE_FRONT_LEFT,  0.0f, left  },
            { SPELL_DEAD_ZONE_FRONT_BACK,  0.0f, back  },
            { SPELL_DEAD_ZONE_LEFT_BACK,   left, back  },
            { SPELL_DEAD_ZONE_BACK_RIGHT,  back, right }
        };

        Zone const& zone = zones[urand(0, uint32(std::size(zones)) - 1)];
        if (!_zoneAim.Start(me, me->GetOrientation(), zone.SpellId))
            return;

        _closedSides[0] = zone.First;
        _closedSides[1] = zone.Second;
        _isZoneOpen = true;
        _zoneSteps = 0;
        _steps.RescheduleEvent(EVENT_ZONE_STEP, 500ms);
    }

    void StepDeadZone()
    {
        // The channel lasts seven seconds.
        if (++_zoneSteps >= 14 || !me->HasUnitState(UNIT_STATE_CASTING))
        {
            _isZoneOpen = false;
            for (uint32 shield : { SPELL_SHIELD_FRONT, SPELL_SHIELD_LEFT, SPELL_SHIELD_RIGHT, SPELL_SHIELD_BACK })
                me->RemoveAurasDueToSpell(shield);

            return;
        }

        _steps.Repeat(500ms);
        for (Player* player : GetFighters(me->GetMap(), HallCenter, HallRadius))
            if (!IsBot(player) && IsInDeadZone(player))
                HoldAura(me, player, SPELL_DEAD_ZONE, 1s);
    }

    bool IsInDeadZone(Player const* player) const
    {
        if (!_isZoneOpen)
            return false;

        for (float side : _closedSides)
        {
            float const angle = Position::NormalizeOrientation(me->GetAngle(player) - me->GetOrientation() - side
                + float(M_PI)) - float(M_PI);
            if (std::abs(angle) <= 0.25f * float(M_PI))
                return true;
        }

        return false;
    }

    // Frozen Resilience: a tenth of what he takes comes back.
    void ThrowBack()
    {
        std::map<ObjectGuid, uint32> const thrownBack = std::move(_thrownBack);
        _thrownBack.clear();
        for (auto const& [guid, damage] : thrownBack)
            if (Player* player = ObjectAccessor::GetPlayer(*me, guid))
                if (player->IsAlive())
                    StrikeFor(me, player, SPELL_FROZEN_RESILIENCE, std::min<int32>(int32(damage),
                        int32(player->CountPctFromMaxHealth(IsBot(player) ? 3 : 10))));
    }

    void JustSummoned(Creature* summon) override
    {
        // Qon keeps all of them, so they go when the fight ends.
        if (boss_iron_qon* qon = GetQon(me))
            qon->JustSummoned(summon);
    }

    EventMap _events;
    EventMap _steps;
    AimedCast _zoneAim;
    std::map<ObjectGuid, uint32> _thrownBack;
    ObjectGuid _frozenGuid;
    Mode _mode = MODE_WAITING;
    float _closedSides[2] = { };
    uint32 _heat = 0;
    uint32 _infernoWait = 0;
    uint32 _stormStep = 0;
    uint32 _zoneSteps = 0;
    uint32 _checkTimer = 0;
    uint32 _botSeconds = 0;
    bool _isZoneOpen = false;
    bool _hasLeft = false;              // heroic: has been below 25 percent
    bool _isLeaving = false;
};

// 68852 - a cyclone: in a ring around the Wind Storm, wandering through the hall, or running straight on
struct npc_iron_qon_rushing_wind : public ScriptedAI
{
    npc_iron_qon_rushing_wind(Creature* creature) : ScriptedAI(creature)
    {
        MakeProp(me);
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_CYCLONE_RING:
            {
                float const radius = me->GetExactDist2d(&Center);
                me->GetMotionMaster()->MoveCirclePath(Center.GetPositionX(), Center.GetPositionY(),
                    Center.GetPositionZ(), radius, roll_chance_i(50), 12, FORCED_MOVEMENT_NONE,
                    radius < 20.0f ? 7.0f : 10.0f);
                break;
            }
            case ACTION_CYCLONE_WANDER:
                _isWandering = true;
                _needsPlace = true;
                break;
            case ACTION_CYCLONE_LINE:
                _isLine = true;
                me->GetMotionMaster()->MovePoint(0, PointFrom(me->GetPosition(), 100.0f, me->GetOrientation()),
                    FORCED_MOVEMENT_NONE, 15.0f, false);
                break;
            case ACTION_CYCLONE_IGNITE:
                TurnInto(SPELL_BURNING_WINDS, SPELL_CYCLONE_FIRE);
                break;
            case ACTION_CYCLONE_FREEZE:
                TurnInto(SPELL_FREEZING_WINDS, SPELL_CYCLONE_FROST);
                break;
            default:
                break;
        }
    }

    void MovementInform(uint32 type, uint32 /*id*/) override
    {
        if (type == POINT_MOTION_TYPE)
            _needsPlace = _isWandering;
    }

    void UpdateAI(uint32 diff) override
    {
        if (_needsPlace)
        {
            _needsPlace = false;
            Position const place(Center.GetPositionX() + frand(-55.0f, 55.0f),
                Center.GetPositionY() + frand(-52.0f, 33.0f), Center.GetPositionZ());
            me->GetMotionMaster()->MovePoint(1, place, FORCED_MOVEMENT_NONE, 6.0f, false);
        }

        _timer += diff;
        if (_timer < 300)
            return;

        _clock += _timer;
        _timer = 0;

        // Its own search of 3.3.5 would only put an empty aura on the players.
        if (me->HasAura(SPELL_CYCLONE_SEARCH))
            me->RemoveAurasDueToSpell(SPELL_CYCLONE_SEARCH);

        for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), _winds ? 3.5f : 2.5f))
            Touch(player);
    }

private:
    void TurnInto(uint32 winds, uint32 look)
    {
        _winds = winds;
        me->RemoveAurasDueToSpell(SPELL_CYCLONE_WINDS);
        me->AddAura(look, me);
    }

    void Touch(Player* player)
    {
        if (std::abs(player->GetPositionZ() - me->GetPositionZ()) > 6.0f)
            return;

        // Bots do not walk out of it. They get a small part every two seconds.
        if (_winds && IsBot(player))
        {
            if (IsDue(player, 2000))
                StrikeSparing(me, player, _winds, 5);
            return;
        }

        if (_winds)
            HoldAura(me, player, _winds, 1300ms);

        if (player->GetVehicle() || !IsDue(player, 6000))
            return;

        if (_isLine)
        {
            StrikeSparing(me, player, SPELL_WHIRLING_WINDS, 10);
            if (!IsBot(player) && player->IsAlive())
                player->KnockbackFrom(me->GetPositionX(), me->GetPositionY(), 7.5f, 7.5f);
            return;
        }

        if (_winds == SPELL_FREEZING_WINDS)
        {
            HoldAura(me, player, SPELL_FROZEN_SOLID, 8s);
            return;
        }

        StrikeFor(me, player, SPELL_CYCLONE_CARRY, SpareBot(player, ValueOf(me, SPELL_CYCLONE_CARRY, EFFECT_2), 8));
        if (!IsBot(player) && player->IsAlive() && me->GetVehicleKit())
            player->AddAura(SpellFor(player, SPELL_CYCLONE_CARRY), me);
    }

    // True once per interval and player
    bool IsDue(Player const* player, uint32 interval)
    {
        uint32& next = _next[player->GetGUID()];
        if (next > _clock)
            return false;

        next = _clock + interval;
        return true;
    }

    std::map<ObjectGuid, uint32> _next;
    uint32 _clock = 1;
    uint32 _timer = 0;
    uint32 _winds = 0;                  // Burning or Freezing Winds
    bool _isWandering = false;
    bool _needsPlace = false;
    bool _isLine = false;
};

// 70660 - the cloud around a prisoner of the Lightning Storm
struct npc_iron_qon_lightning_cloud : public ScriptedAI
{
    npc_iron_qon_lightning_cloud(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatMovement(false);
        me->SetNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
    }

    void OnSpellClick(Unit* clicker, bool& /*result*/) override
    {
        if (boss_iron_qon* qon = GetQon(me))
            qon->FreeFromStorm(me->GetGUID(), clicker);
    }

    void UpdateAI(uint32 /*diff*/) override { }
};

// 134611 - Unleashed Flame: the missile. Its data would start the blow once for every player in the circle.
class spell_iron_qon_flame_missile : public SpellScript
{
    PrepareSpellScript(spell_iron_qon_flame_missile);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_UNLEASHED_FLAME, SPELL_SCORCHED });
    }

    void HandlePlace(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
        WorldLocation const* place = GetHitDest();
        if (effIndex != EFFECT_0 || !place)
            return;

        for (uint32 spellId : { SPELL_UNLEASHED_FLAME, SPELL_SCORCHED })
            GetCaster()->CastSpell(place->GetPositionX(), place->GetPositionY(), place->GetPositionZ(), spellId, true);
    }

    void HandleTarget(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
    }

    void Register() override
    {
        OnEffectHit += SpellEffectFn(spell_iron_qon_flame_missile::HandlePlace, EFFECT_ALL,
            SPELL_EFFECT_TRIGGER_MISSILE);
        OnEffectHitTarget += SpellEffectFn(spell_iron_qon_flame_missile::HandleTarget, EFFECT_ALL,
            SPELL_EFFECT_TRIGGER_MISSILE);
    }
};

// 134628 - Unleashed Flame: all in the circle share it.
class spell_iron_qon_unleashed_flame : public SpellScript
{
    PrepareSpellScript(spell_iron_qon_unleashed_flame);

    void CountTargets(std::list<WorldObject*>& targets)
    {
        _count = std::max<uint32>(uint32(targets.size()), 1);
    }

    void HandleDamage()
    {
        SetHitDamage(SpareBot(GetHitUnit(), GetHitDamage() / int32(_count), 10));
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_iron_qon_unleashed_flame::CountTargets,
            EFFECT_0, TARGET_UNIT_DEST_AREA_ENEMY);
        OnHit += SpellHitFn(spell_iron_qon_unleashed_flame::HandleDamage);
    }

    uint32 _count = 1;
};

// 134647 - Scorched
class spell_iron_qon_scorched : public SpellScript
{
    PrepareSpellScript(spell_iron_qon_scorched);

    void HandleStacks()
    {
        if (Unit* target = GetHitUnit())
            LimitStacks(target, SPELL_SCORCHED, 1);
    }

    void Register() override
    {
        AfterHit += SpellHitFn(spell_iron_qon_scorched::HandleStacks);
    }
};

// 134664 - Molten Inferno
class spell_iron_qon_molten_inferno : public SpellScript
{
    PrepareSpellScript(spell_iron_qon_molten_inferno);

    void HandleDamage()
    {
        SetHitDamage(SpareBot(GetHitUnit(), GetHitDamage(), 10));
    }

    void Register() override
    {
        OnHit += SpellHitFn(spell_iron_qon_molten_inferno::HandleDamage);
    }
};

// 134691 - Impale: bots do not take turns in holding him.
class spell_iron_qon_impale : public SpellScript
{
    PrepareSpellScript(spell_iron_qon_impale);

    void HandleStacks()
    {
        if (Unit* target = GetHitUnit())
            LimitStacks(target, SPELL_IMPALE, 1);
    }

    void Register() override
    {
        AfterHit += SpellHitFn(spell_iron_qon_impale::HandleStacks);
    }
};

// 134926 - Throw Spear: the blow where it comes down
class spell_iron_qon_throw_spear : public SpellScript
{
    PrepareSpellScript(spell_iron_qon_throw_spear);

    void HandleDamage()
    {
        SetHitDamage(SpareBot(GetHitUnit(), GetHitDamage(), 10));
    }

    void Register() override
    {
        OnHit += SpellHitFn(spell_iron_qon_throw_spear::HandleDamage);
    }
};

// 135146 - Shatter
class spell_iron_qon_shatter : public SpellScript
{
    PrepareSpellScript(spell_iron_qon_shatter);

    void HandleDamage()
    {
        SetHitDamage(SpareBot(GetHitUnit(), GetHitDamage(), 15));
    }

    void Register() override
    {
        OnHit += SpellHitFn(spell_iron_qon_shatter::HandleDamage);
    }
};

// 136147 - Fist Smash, ten times in seven seconds
class spell_iron_qon_fist_smash : public SpellScript
{
    PrepareSpellScript(spell_iron_qon_fist_smash);

    void HandleDamage()
    {
        SetHitDamage(SpareBot(GetHitUnit(), GetHitDamage(), 3));
    }

    void Register() override
    {
        OnHit += SpellHitFn(spell_iron_qon_fist_smash::HandleDamage);
    }
};

// 139180 - Frost Spike
class spell_iron_qon_frost_spike : public SpellScript
{
    PrepareSpellScript(spell_iron_qon_frost_spike);

    void HandleDamage()
    {
        SetHitDamage(SpareBot(GetHitUnit(), GetHitDamage(), 10));
    }

    void Register() override
    {
        OnHit += SpellHitFn(spell_iron_qon_frost_spike::HandleDamage);
    }
};

void AddSC_boss_iron_qon_dc()
{
    RegisterToTCreatureAI(boss_iron_qon);
    RegisterToTCreatureAI(npc_iron_qon_quilen);
    RegisterToTCreatureAI(npc_iron_qon_rushing_wind);
    RegisterToTCreatureAI(npc_iron_qon_lightning_cloud);
    RegisterSpellScript(spell_iron_qon_flame_missile);
    RegisterSpellScript(spell_iron_qon_unleashed_flame);
    RegisterSpellScript(spell_iron_qon_scorched);
    RegisterSpellScript(spell_iron_qon_molten_inferno);
    RegisterSpellScript(spell_iron_qon_impale);
    RegisterSpellScript(spell_iron_qon_throw_spear);
    RegisterSpellScript(spell_iron_qon_shatter);
    RegisterSpellScript(spell_iron_qon_fist_smash);
    RegisterSpellScript(spell_iron_qon_frost_spike);
}
