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
 * Scholomance of Pandaria (map 1007): Instructor Chillheart.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/EasternKingdoms/Scholomance/boss_instructor_chillheart.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   boss_instructor_chillheart_mop_dc       creature 58633
 *   npc_chillheart_phylactery_mop_dc        creature 58664
 *   npc_chillheart_ice_wall_mop_dc          creature 68291
 *   npc_chillheart_tome_mop_dc              creatures 59707, 66240, 59227
 *   npc_chillheart_arcane_bomb_mop_dc       creature 59711
 *   spell_chillheart_wrack_soul_mop_dc      111631
 *
 * The fight: she kills her own pupils, and a wall of ice creeps through the hall from the south. Beaten, she only lies
 * there: her soul is in the phylactery, and books rain bombs, fire and shadow until that is destroyed.
 *
 * DC deltas vs LoA:
 *   * The wall is one creature that moves at the source's pace (4 yards in 7 seconds), and a script looks who touches
 *     it; LoA set up to 15 creatures with area triggers every 7 seconds. It stops where 19 yards of the hall are left.
 *   * Its touch kills on Heroic only. On Normal it costs a third of the health and throws the player on. A bot does not
 *     know the wall: it is always only thrown on, and on Normal pays half of that.
 *   * The phylactery's end kills her as the players' kill, with loot and credit once; LoA dealt the rest of her health
 *     as her own damage, for which this core gives nothing.
 *   * Nine books, three of each kind; LoA had one for each of the eleven spots. The books cast at who is near them.
 *   * Wrack Soul jumps to somebody else (LoA put it back on the same player).
 *   * Bots who are elsewhere at the pull are taken in before the upper door closes.
 */

#include "Containers.h"
#include "PlayerMovementMgr.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "../pandaria_script_helpers.h"
#include "scholomance_mop_dc.h"
#include <algorithm>
#include <list>
#include <unordered_map>
#include <vector>

namespace ScholomanceMoP::Chillheart
{
enum Texts
{
    SAY_INTRO                       = 0,
    SAY_AGGRO                       = 1,
    SAY_WRACK_SOUL                  = 2,
    SAY_FAKE_DEATH                  = 3,
    SAY_DEATH                       = 4,
    EMOTE_ICE_WALL                  = 5,
    EMOTE_ESCAPE                    = 6
};

enum Spells
{
    // Chillheart
    SPELL_SHADOW_CHANNEL            = 122499,
    SPELL_ICE_WRATH                 = 111610,
    SPELL_TOUCH_OF_THE_GRAVE        = 111606,
    SPELL_FRIGID_GRASP              = 111239,
    SPELL_WRACK_SOUL                = 111631,
    SPELL_FILL_PHYLACTERY           = 111441,
    SPELL_PHYLACTERY_FILLED         = 111256,

    // Ice wall
    SPELL_ICE_WALL_KILL             = 111231,
    SPELL_ICE_WALL_VISUAL_1         = 122443,
    SPELL_ICE_WALL_VISUAL_2         = 122449,

    // Books
    SPELL_ARCANE_BOMB_SPHERE        = 109122,
    SPELL_ARCANE_BOMB_MARK          = 113848,
    SPELL_ARCANE_BOMB               = 113859,
    SPELL_FIRE_TOME                 = 111574,
    SPELL_BURN                      = 120027,
    SPELL_SHADOW_BOLT               = 113809
};

Position const HallPos = { 205.0f, 30.0f, 119.3f, 4.71f };
float const HallRadius = 75.0f;
float const FloorZ = 119.1f;
float const GalleryZ = 126.0f;                  // the way in lies above
float const IntroRange = 60.0f;
float const PupilRange = 16.0f;                 // those who channel at the phylactery

// The wall: from y -5 on to the north
float const WallStopY = 26.0f;
float const WallSpeed = 4.0f / 7.0f;            // yards per second
float const WallHalfWidth = 48.0f;
float const WallHalfDepth = 2.0f;
float const WallThrow = 8.0f;
uint32 const WallPause = 2500;                  // milliseconds before the same player is touched again
int32 const WallDamage = 30;                    // percent of the health
int32 const WallDamageBot = 15;

uint32 const Tomes[] = { NPC_TOME_ARCANE, NPC_TOME_FIRE, NPC_TOME_SHADOW };
std::size_t const TomeCount = 9;
float const TomeHeight = 7.0f;
float const TomeWander = 14.0f;
float const ShadowBoltRange = 19.0f;

uint32 const FlagsOut = UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE;

// The living players between the two doors. Who stands behind a closed one cannot go on with the fight.
std::vector<Player*> GetFightersInHall(Map* map)
{
    std::vector<Player*> fighters = DCPandariaSMC::GetFighters(map, HallPos, HallRadius);
    std::erase_if(fighters, [](Player const* player)
    {
        return player->GetPositionY() > 56.5f || player->GetPositionY() < -26.0f;
    });
    return fighters;
}

// 58633 - Instructor Chillheart
struct boss_instructor_chillheart_mop_dc : public BossAI
{
    enum Events
    {
        EVENT_ICE_WRATH             = 1,
        EVENT_FRIGID_GRASP,
        EVENT_TOUCH_OF_THE_GRAVE,
        EVENT_WRACK_SOUL,
        EVENT_WIPE_CHECK,
        EVENT_END,

        EVENT_CHANNEL
    };

    boss_instructor_chillheart_mop_dc(Creature* creature) : BossAI(creature, DATA_CHILLHEART)
    {
        DCPandariaSMC::MakeSteadfast(me);
    }

    void Reset() override
    {
        _Reset();
        _soulOut = false;
        me->SetReactState(REACT_AGGRESSIVE);
        me->SetStandState(UNIT_STAND_STATE_STAND);
        me->RemoveUnitFlag(UnitFlags(FlagsOut));
        _idle.Reset();
        _idle.ScheduleEvent(EVENT_CHANNEL, 3s);

        if (!instance)
            return;

        DCPandariaSMC::SendAction(instance->GetCreature(DATA_ICE_WALL), ACTION_STOP);
        if (Creature* phylactery = instance->GetCreature(DATA_PHYLACTERY))
        {
            if (phylactery->IsAlive())
                DCPandariaSMC::SendAction(phylactery, ACTION_STOP);
            else
                phylactery->Respawn(true);
        }
    }

    void MoveInLineOfSight(Unit* who) override
    {
        if (!_introDone && who->IsPlayer() && me->IsWithinDistInMap(who, IntroRange))
        {
            _introDone = true;
            DCPandaria::SayIfText(me, SAY_INTRO);
        }

        // Nobody is noticed on the gallery
        if (who->GetPositionZ() < GalleryZ)
            BossAI::MoveInLineOfSight(who);
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        _idle.Reset();
        me->InterruptNonMeleeSpells(true);
        DCPandaria::SayIfText(me, SAY_AGGRO);
        DCPandaria::SayIfText(me, EMOTE_ICE_WALL);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);

        for (Creature* pupil : GetPupils(HallRadius))
            Unit::Kill(me, pupil);

        DCPandariaSMC::GatherBots(me->GetMap(), HallPos, 60.0f, -26.0f, 56.5f);
        DCPandariaSMC::SendAction(instance->GetCreature(DATA_ICE_WALL), ACTION_START);

        events.ScheduleEvent(EVENT_TOUCH_OF_THE_GRAVE, 1s);
        events.ScheduleEvent(EVENT_ICE_WRATH, 6500ms, 8s);
        events.ScheduleEvent(EVENT_FRIGID_GRASP, 10s, 15s);
        events.ScheduleEvent(EVENT_WIPE_CHECK, 5s);
        if (IsHeroic())
            events.ScheduleEvent(EVENT_WRACK_SOUL, 2500ms);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        BossAI::EnterEvadeMode(why);
    }

    // Marks and books: they do what their scripts say, nobody pulls them into the fight
    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
        if (summon->GetEntry() == NPC_FRIGID_GRASP)
            summon->CastSpell(summon, SPELL_FRIGID_GRASP, true);
    }

    void DoAction(int32 action) override
    {
        // The phylactery is still dying: her own end follows with the next update
        if (action == ACTION_PHYLACTERY_DEAD && _soulOut)
            events.ScheduleEvent(EVENT_END, 500ms);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/) override
    {
        if (_soulOut)
        {
            damage = 0;
            return;
        }

        if (damage < me->GetHealth())
            return;

        Creature* phylactery = instance ? instance->GetCreature(DATA_PHYLACTERY) : nullptr;
        if (!phylactery || !phylactery->IsAlive())
            return;

        me->LowerPlayerDamageReq(me->GetHealth());
        damage = 0;
        SendSoulOut(phylactery);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        DCPandaria::SayIfText(me, SAY_DEATH);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        DCPandariaSMC::SendAction(instance->GetCreature(DATA_ICE_WALL), ACTION_STOP);
        DCPandariaSMC::SendAction(instance->GetCreature(DATA_PHYLACTERY), ACTION_STOP);
    }

    void UpdateAI(uint32 diff) override
    {
        _idle.Update(diff);
        if (_idle.ExecuteEvent() == EVENT_CHANNEL)
        {
            ChannelAtPhylactery();
            _idle.Repeat(10s);
        }

        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 const eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_TOUCH_OF_THE_GRAVE:
                    DoCastSelf(SPELL_TOUCH_OF_THE_GRAVE);
                    events.Repeat(18s, 19s);
                    break;
                case EVENT_ICE_WRATH:
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 70.0f, true))
                        me->AddAura(SPELL_ICE_WRATH, target);
                    events.Repeat(11s, 16s);
                    break;
                case EVENT_FRIGID_GRASP:
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 70.0f, true))
                        me->SummonCreature(NPC_FRIGID_GRASP, target->GetPosition(), TEMPSUMMON_TIMED_DESPAWN, 7000);
                    events.Repeat(10s, 15s);
                    break;
                case EVENT_WRACK_SOUL:
                    // Once: it goes from one to the next by itself
                    if (Unit* target = SelectTarget(SelectTargetMethod::MaxDistance, 0, 100.0f, true))
                    {
                        DCPandaria::SayIfText(me, SAY_WRACK_SOUL);
                        DoCast(target, SPELL_WRACK_SOUL);
                    }
                    break;
                case EVENT_WIPE_CHECK:
                    if (GetFightersInHall(me->GetMap()).empty())
                    {
                        EnterEvadeMode(EVADE_REASON_NO_HOSTILES);
                        return;
                    }
                    // The phylactery gives up when all it knows are dead; whoever else stands in the hall can go on
                    if (_soulOut)
                        if (Creature* phylactery = instance->GetCreature(DATA_PHYLACTERY))
                            if (phylactery->IsAlive() && !phylactery->IsInCombat())
                                DCPandariaSMC::SendAction(phylactery, ACTION_START);
                    events.Repeat(3s);
                    break;
                case EVENT_END:
                    me->SetStandState(UNIT_STAND_STATE_STAND);
                    DCPandariaSMC::KillForPlayers(me, HallRadius);
                    return;
                default:
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        if (!_soulOut)
            DoMeleeAttackIfReady();
    }

private:
    std::vector<Creature*> GetPupils(float radius)
    {
        std::list<Creature*> found;
        me->GetCreatureListWithEntryInGrid(found, NPC_ACOLYTE, radius);
        me->GetCreatureListWithEntryInGrid(found, NPC_NEOPHYTE, radius);
        std::vector<Creature*> pupils;
        for (Creature* pupil : found)
            if (pupil->IsAlive() && pupil->GetPositionZ() < GalleryZ)
                pupils.push_back(pupil);

        return pupils;
    }

    void ChannelAtPhylactery()
    {
        Creature* phylactery = instance ? instance->GetCreature(DATA_PHYLACTERY) : nullptr;
        if (!phylactery || me->IsInCombat() || me->IsInEvadeMode())
            return;

        if (!me->HasUnitState(UNIT_STATE_CASTING))
            DoCast(phylactery, SPELL_SHADOW_CHANNEL);

        for (Creature* pupil : GetPupils(PupilRange * 2.0f))
            if (pupil->IsWithinDistInMap(phylactery, PupilRange) && !pupil->IsInCombat()
                && !pupil->HasUnitState(UNIT_STATE_CASTING))
                pupil->CastSpell(phylactery, SPELL_SHADOW_CHANNEL, false);
    }

    void SendSoulOut(Creature* phylactery)
    {
        _soulOut = true;
        events.Reset();
        events.ScheduleEvent(EVENT_WIPE_CHECK, 3s);

        DCPandaria::SayIfText(me, SAY_FAKE_DEATH);
        DCPandaria::SayIfText(me, EMOTE_ESCAPE);

        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        me->InterruptNonMeleeSpells(true);
        me->RemoveAllAuras();
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MoveIdle();
        me->StopMoving();
        me->SetHealth(1);
        me->SetUnitFlag(UnitFlags(FlagsOut));
        me->RemoveAllAttackers();
        me->SetStandState(UNIT_STAND_STATE_DEAD);

        DCPandariaSMC::SendAction(instance->GetCreature(DATA_ICE_WALL), ACTION_STOP);
        DoCast(phylactery, SPELL_FILL_PHYLACTERY, true);
        DCPandariaSMC::SendAction(phylactery, ACTION_START);
        SummonTomes(phylactery);
    }

    void SummonTomes(Creature* phylactery)
    {
        std::list<Creature*> found;
        phylactery->GetCreatureListWithEntryInGrid(found, NPC_BOOK_SPOT, 100.0f);
        std::vector<Creature*> spots(found.begin(), found.end());
        Acore::Containers::RandomShuffle(spots);
        if (spots.size() > TomeCount)
            spots.resize(TomeCount);

        for (std::size_t i = 0; i < spots.size(); ++i)
            me->SummonCreature(Tomes[i % std::size(Tomes)], spots[i]->GetPositionX(), spots[i]->GetPositionY(),
                phylactery->GetPositionZ() + TomeHeight, spots[i]->GetAngle(phylactery), TEMPSUMMON_MANUAL_DESPAWN);
    }

    EventMap _idle;
    bool _introDone = false;
    bool _soulOut = false;
};

// 58664 - Instructor Chillheart's Phylactery
struct npc_chillheart_phylactery_mop_dc : public ScriptedAI
{
    npc_chillheart_phylactery_mop_dc(Creature* creature) : ScriptedAI(creature)
    {
        me->SetCombatMovement(false);
        DCPandariaSMC::MakeSteadfast(me);
    }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UnitFlags(FlagsOut));
        me->RemoveAurasDueToSpell(SPELL_PHYLACTERY_FILLED);
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_START:
                me->RemoveUnitFlag(UnitFlags(FlagsOut));
                DoCastSelf(SPELL_PHYLACTERY_FILLED, true);
                // It does not hit back, but bots look for what fights them
                DoZoneInCombat();
                break;
            case ACTION_STOP:
                if (me->IsEngaged())
                    EnterEvadeMode(EVADE_REASON_OTHER);
                else
                    Reset();
                me->SetFullHealth();
                break;
            default:
                break;
        }
    }

    void JustDied(Unit* /*killer*/) override
    {
        if (InstanceScript* instance = me->GetInstanceScript())
            DCPandariaSMC::SendAction(instance->GetCreature(DATA_CHILLHEART), ACTION_PHYLACTERY_DEAD);
    }

    void UpdateAI(uint32 /*diff*/) override
    {
        UpdateVictim();
    }
};

// 68291 - the ice wall
struct npc_chillheart_ice_wall_mop_dc : public ScriptedAI
{
    enum Events
    {
        EVENT_VISUAL                = 1,
        EVENT_TOUCH
    };

    npc_chillheart_ice_wall_mop_dc(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_START:
                _touched.clear();
                _events.Reset();
                _events.ScheduleEvent(EVENT_VISUAL, 1ms);
                _events.ScheduleEvent(EVENT_TOUCH, 2s);
                me->GetMotionMaster()->MovePoint(0, me->GetPositionX(), WallStopY, me->GetPositionZ(),
                    FORCED_MOVEMENT_NONE, WallSpeed, me->GetOrientation(), false);
                break;
            case ACTION_STOP:
            {
                if (_events.Empty())
                    break;
                _events.Reset();
                me->RemoveAurasDueToSpell(SPELL_ICE_WALL_VISUAL_1);
                me->RemoveAurasDueToSpell(SPELL_ICE_WALL_VISUAL_2);
                me->GetMotionMaster()->Clear();
                me->GetMotionMaster()->MoveIdle();
                me->StopMoving();
                Position home = me->GetHomePosition();
                me->NearTeleportTo(home);
                break;
            }
            default:
                break;
        }
    }

    void UpdateAI(uint32 diff) override
    {
        if (_events.Empty())
            return;

        _events.Update(diff);

        for (auto& [guid, pause] : _touched)
            pause = pause > diff ? pause - diff : 0;

        while (uint32 const eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_VISUAL:
                    // Seven seconds each
                    DoCastSelf(SPELL_ICE_WALL_VISUAL_1, true);
                    DoCastSelf(SPELL_ICE_WALL_VISUAL_2, true);
                    _events.Repeat(6500ms);
                    break;
                case EVENT_TOUCH:
                    CheckTouch();
                    _events.Repeat(500ms);
                    break;
                default:
                    break;
            }
        }
    }

private:
    void CheckTouch()
    {
        for (Player* player : GetFightersInHall(me->GetMap()))
        {
            if (player->GetPositionZ() > GalleryZ || player->GetMovementMgr().IsBeingTeleported()
                || std::fabs(player->GetPositionX() - me->GetPositionX()) > WallHalfWidth
                || std::fabs(player->GetPositionY() - me->GetPositionY()) > WallHalfDepth)
                continue;

            if (IsHeroic() && !DCPandariaSMC::IsBot(player))
            {
                player->CastSpell(player, SPELL_ICE_WALL_KILL, true);
                continue;
            }

            uint32& pause = _touched[player->GetGUID()];
            if (pause)
                continue;

            pause = WallPause;
            Throw(player);
        }
    }

    // Always to the north, where the fight goes on
    void Throw(Player* player)
    {
        bool const bot = DCPandariaSMC::IsBot(player);
        Unit::DealDamage(me, player, player->CountPctFromMaxHealth(bot && !IsHeroic() ? WallDamageBot : WallDamage),
            nullptr, DIRECT_DAMAGE, SPELL_SCHOOL_MASK_FROST, nullptr, false, false, nullptr, true);

        if (!player->IsAlive())
            return;

        if (bot)
            player->NearTeleportTo(std::clamp(player->GetPositionX(), 175.0f, 228.0f), me->GetPositionY() + WallThrow,
                player->GetPositionZ() + 0.3f, player->GetOrientation());
        else
            player->KnockbackFrom(player->GetPositionX(), me->GetPositionY() - 5.0f, 15.0f, 5.0f);
    }

    EventMap _events;
    std::unordered_map<ObjectGuid, uint32> _touched;
};

// 59707, 66240, 59227 - the books above the phylactery
struct npc_chillheart_tome_mop_dc : public ScriptedAI
{
    enum Events
    {
        EVENT_BOMB                  = 1,
        EVENT_BURN,
        EVENT_SHADOW_BOLT
    };

    npc_chillheart_tome_mop_dc(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UnitFlags(FlagsOut));
        me->SetCanFly(true);
        me->SetDisableGravity(true);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        switch (me->GetEntry())
        {
            case NPC_TOME_ARCANE:
                _events.ScheduleEvent(EVENT_BOMB, 2s, 5s);
                break;
            case NPC_TOME_FIRE:
                DoCastSelf(SPELL_FIRE_TOME, true);
                _events.ScheduleEvent(EVENT_BURN, 2s, 3s);
                break;
            case NPC_TOME_SHADOW:
                _events.ScheduleEvent(EVENT_SHADOW_BOLT, 2s, 5s);
                break;
            default:
                break;
        }

        InstanceScript* instance = me->GetInstanceScript();
        Creature* phylactery = instance ? instance->GetCreature(DATA_PHYLACTERY) : nullptr;
        if (phylactery)
            me->GetMotionMaster()->MovePoint(1, phylactery->GetPositionX() + frand(-6.0f, 6.0f),
                phylactery->GetPositionY() + frand(-4.5f, 4.5f), me->GetPositionZ(), FORCED_MOVEMENT_NONE, 0.0f, 0.0f,
                false);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE || id != 1)
            return;

        me->SetHomePosition(me->GetPosition());
        me->GetMotionMaster()->MoveRandom(TomeWander);
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        switch (_events.ExecuteEvent())
        {
            case EVENT_BOMB:
                me->SummonCreature(NPC_ARCANE_BOMB_FALLING, me->GetPosition(), TEMPSUMMON_TIMED_DESPAWN, 10000);
                _events.Repeat(4s, 6s);
                break;
            case EVENT_BURN:
                me->CastSpell(me->GetPositionX(), me->GetPositionY(), FloorZ, SPELL_BURN, true);
                _events.Repeat(1500ms);
                break;
            case EVENT_SHADOW_BOLT:
                if (Player* target = DCPandariaSMC::RandomFighter(me->GetMap(), me->GetPosition(), ShadowBoltRange))
                    DoCast(target, SPELL_SHADOW_BOLT);
                _events.Repeat(3s, 5s);
                break;
            default:
                break;
        }
    }

private:
    EventMap _events;
};

// 59711 - a bomb of The Anarchist Arcanist: sinks to the ground and bursts there
struct npc_chillheart_arcane_bomb_mop_dc : public ScriptedAI
{
    npc_chillheart_arcane_bomb_mop_dc(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCanFly(true);
        me->SetDisableGravity(true);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_ARCANE_BOMB_SPHERE, true);
        if (Creature* mark = me->SummonCreature(NPC_ARCANE_BOMB_MARK, me->GetPositionX(), me->GetPositionY(), FloorZ,
            0.0f, TEMPSUMMON_TIMED_DESPAWN, 3500))
            mark->CastSpell(mark, SPELL_ARCANE_BOMB_MARK, true);

        me->GetMotionMaster()->MovePoint(1, me->GetPositionX(), me->GetPositionY(), FloorZ + 0.3f,
            FORCED_MOVEMENT_NONE, 2.2f, 0.0f, false);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE || id != 1 || _burst)
            return;

        _burst = true;
        me->RemoveAurasDueToSpell(SPELL_ARCANE_BOMB_SPHERE);
        DoCastSelf(SPELL_ARCANE_BOMB, true);
        me->DespawnOrUnsummon(500ms);
    }

    void UpdateAI(uint32 /*diff*/) override { }

private:
    bool _burst = false;
};

// 111631 - Wrack Soul: goes on to somebody else when it runs out
class spell_chillheart_wrack_soul_mop_dc : public AuraScript
{
    PrepareAuraScript(spell_chillheart_wrack_soul_mop_dc);

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        AuraRemoveMode const mode = GetTargetApplication()->GetRemoveMode();
        if (mode != AURA_REMOVE_BY_EXPIRE && mode != AURA_REMOVE_BY_DEATH)
            return;

        Unit* caster = GetCaster();
        if (!caster || !caster->IsAlive() || !caster->IsInCombat())
            return;

        Unit* before = GetTarget();
        std::vector<Player*> targets = GetFightersInHall(caster->GetMap());
        if (targets.size() > 1)
            std::erase(targets, before);
        if (!targets.empty())
            caster->CastSpell(targets[urand(0, uint32(targets.size()) - 1)], GetId(), true);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_chillheart_wrack_soul_mop_dc::HandleRemove, EFFECT_0,
            SPELL_AURA_PERIODIC_DAMAGE, AURA_EFFECT_HANDLE_REAL);
    }
};
}

void AddSC_boss_instructor_chillheart_mop_dc()
{
    using namespace ScholomanceMoP;
    using namespace ScholomanceMoP::Chillheart;

    RegisterSMCCreatureAI(boss_instructor_chillheart_mop_dc);
    RegisterSMCCreatureAI(npc_chillheart_phylactery_mop_dc);
    RegisterSMCCreatureAI(npc_chillheart_ice_wall_mop_dc);
    RegisterSMCCreatureAI(npc_chillheart_tome_mop_dc);
    RegisterSMCCreatureAI(npc_chillheart_arcane_bomb_mop_dc);
    RegisterSpellScript(spell_chillheart_wrack_soul_mop_dc);
}
