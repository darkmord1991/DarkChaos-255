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
 * The Arcway (map 1516): Nal'tira and her brood.
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/TheArcway/boss_naltira.cpp). LegionCore is GPL-2.0-or-later.
 *
 *   boss_naltira_dc                    creature 98207
 *   npc_arcway_naltira_brood           creature 98759, let down from the ceiling
 *   npc_arcway_vicious_manafang        creature 110966, heroic and harder
 *
 * DC deltas vs LegionCore:
 *   * The brood on the floor are spawns of the database. How far the group has come with it is saved, so that a restart
 *     never brings her back to the ceiling once she has come down.
 *   * What is left of the brood comes to the group by itself after twenty quiet seconds: bots do not hunt twenty
 *     spiders through a dark hall.
 *   * Tangled Web ends when the two players are twenty yards apart, for bots after a few seconds. An invisible helper
 *     holds the web between the two: a player who channels it could not move.
 *   * Blink Strikes: she stands three yards from her prey and strikes ahead, not around her.
 */

#include "ObjectAccessor.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "../../Pandaria/pandaria_script_helpers.h"
#include "the_arcway_dc.h"
#include <array>
#include <list>

namespace TheArcway::Naltira
{
enum Texts
{
    EMOTE_TANGLED_WEB               = 0
};

enum Spells
{
    // Nal'tira
    SPELL_WEB_BEAM_BOSS             = 209833,
    SPELL_WEB_BEAM_BROOD            = 209834,
    SPELL_BLINK_STRIKES             = 199864,
    SPELL_BLINK_STRIKES_CHANNEL     = 199811,
    SPELL_NETHER_VENOM              = 199956,
    SPELL_NETHER_VENOM_MISSILE      = 200024,
    SPELL_TANGLED_WEB               = 200227,
    SPELL_TANGLED_WEB_JUMP          = 200230,
    SPELL_TANGLED_WEB_DAMAGE        = 200284,
    SPELL_TANGLED_WEB_BEAM          = 200237,

    // Vicious Manafang
    SPELL_DEVOUR                    = 211543
};

Position const GroundPlace = { 3143.95f, 4659.23f, 574.35f, 1.07f };
float const HangHeight = 27.0f;

float const RoomRadius = 44.0f;
float const TornWebRange = 20.0f;

// Three times some of the brood come down from the ceiling: how many, how far around her, and after how many deaths.
struct BroodWave
{
    uint32 Count;
    float Radius;
    uint32 BroodLeft;
};

std::array<BroodWave, 3> const BroodWaves =
{{
    { 3, 5.0f,  14 },
    { 4, 18.0f, 0  },
    { 5, 18.0f, 0  }
}};

// 98207 - Nal'tira
struct boss_naltira_dc : public ArcwayBossAI
{
    enum NaltiraEvents
    {
        EVENT_BLINK_STRIKES         = 1,
        EVENT_BLINK_STRIKES_AGAIN,
        EVENT_NETHER_VENOM,
        EVENT_TANGLED_WEB,
        EVENT_VICIOUS_MANAFANG
    };

    enum NaltiraPoints
    {
        POINT_GROUND                = 1
    };

    boss_naltira_dc(Creature* creature) : ArcwayBossAI(creature, DATA_NALTIRA, RoomRadius)
    {
        SetNormalBotCap(8);
    }

    void Reset() override
    {
        _Reset();
        _aimed.Stop(me);
        _bound.clear();
        _web = Web();
        if (_state != STATE_READY)
            return;

        me->SetImmuneToAll(false);
        me->SetReactState(REACT_AGGRESSIVE);
    }

    void JustEngagedWith(Unit* who) override
    {
        _JustEngagedWith(who);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);

        events.ScheduleEvent(EVENT_BLINK_STRIKES, 15s);
        events.ScheduleEvent(EVENT_NETHER_VENOM, 26s);
        events.ScheduleEvent(EVENT_TANGLED_WEB, 32s);
        if (IsHeroic())
            events.ScheduleEvent(EVENT_VICIOUS_MANAFANG, 25s);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        EndFight();
        ArcwayBossAI::EnterEvadeMode(why);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        EndFight();
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == POINT_GROUND && _state == STATE_COMING_DOWN)
            _downTime = 0;
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spell) override
    {
        if (!target->IsPlayer())
            return;

        if (spell->Id == SPELL_NETHER_VENOM)
            me->CastSpell(target, SPELL_NETHER_VENOM_MISSILE, true);
        else if (spell->Id == SPELL_TANGLED_WEB)
        {
            _bound.push_back(target->GetGUID());
            if (_bound.size() == 2)
                Bind(_bound[0], _bound[1]);
        }
    }

    void UpdateAI(uint32 diff) override
    {
        if (_state != STATE_READY)
        {
            WaitForBrood(diff);
            return;
        }

        if (!UpdateVictim())
            return;

        if (!UpdateFight(diff) || _aimed.IsRunning(me) || me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 const eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_BLINK_STRIKES:
                    DoCastSelf(SPELL_BLINK_STRIKES, true);
                    BlinkToPlayer();
                    events.ScheduleEvent(EVENT_BLINK_STRIKES_AGAIN, 3s);
                    events.ScheduleEvent(EVENT_BLINK_STRIKES, 33s);
                    break;
                case EVENT_BLINK_STRIKES_AGAIN:
                    BlinkToPlayer();
                    break;
                case EVENT_NETHER_VENOM:
                    DoCastSelf(SPELL_NETHER_VENOM);
                    events.ScheduleEvent(EVENT_NETHER_VENOM, 30s);
                    break;
                case EVENT_TANGLED_WEB:
                    // It takes two.
                    if (GetFighters(me->GetMap(), me->GetPosition(), RoomRadius).size() >= 2)
                    {
                        _bound.clear();
                        DCPandaria::SayIfText(me, EMOTE_TANGLED_WEB);
                        DoCastSelf(SPELL_TANGLED_WEB);
                    }
                    events.ScheduleEvent(EVENT_TANGLED_WEB, 22s);
                    break;
                case EVENT_VICIOUS_MANAFANG:
                {
                    Position place = GroundPlace;
                    me->MovePositionToFirstCollision(place, frand(12.0f, 28.0f), frand(0.0f, 2.0f * float(M_PI)));
                    me->SummonCreature(NPC_VICIOUS_MANAFANG, place, TEMPSUMMON_CORPSE_TIMED_DESPAWN,
                        30 * IN_MILLISECONDS);
                    events.ScheduleEvent(EVENT_VICIOUS_MANAFANG, 22s);
                    break;
                }
                default:
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

private:
    enum State : uint8
    {
        STATE_NEW,
        STATE_HANGING,
        STATE_COMING_DOWN,
        STATE_READY
    };

    struct Web
    {
        ObjectGuid First;
        ObjectGuid Second;
        ObjectGuid Helper;
        uint32 Time = 0;
        uint32 Limit = 0;           // 0: there is none
    };

    // ---- until her brood is dead -----------------------------------------------------------------------------------

    void WaitForBrood(uint32 diff)
    {
        switch (_state)
        {
            case STATE_NEW:
                if (instance->GetPersistentData(PERSISTENT_BROOD) == BROOD_IS_DEAD)
                {
                    me->NearTeleportTo(GroundPlace.GetPositionX(), GroundPlace.GetPositionY(),
                        GroundPlace.GetPositionZ(), GroundPlace.GetOrientation());
                    StandUp();
                }
                else
                    Hang();
                break;
            case STATE_COMING_DOWN:
                _downTime = _downTime > diff ? _downTime - diff : 0;
                if (!_downTime)
                    StandUp();
                break;
            default:
                _broodTime += diff;
                if (_broodTime >= IN_MILLISECONDS)
                {
                    _broodTime = 0;
                    CheckBrood();
                }
                break;
        }
    }

    void Hang()
    {
        _state = STATE_HANGING;
        Position place = GroundPlace;
        place.m_positionZ += HangHeight;
        me->SetImmuneToAll(true);
        me->SetReactState(REACT_PASSIVE);
        me->SetDisableGravity(true);
        me->SetHomePosition(place);
        me->NearTeleportTo(place);

        place.m_positionZ += 30.0f;
        if (Creature* helper = me->SummonCreature(NPC_PIPE_STALKER, place, TEMPSUMMON_MANUAL_DESPAWN))
        {
            _beam = helper->GetGUID();
            helper->SetDisableGravity(true);
            helper->CastSpell(me, SPELL_WEB_BEAM_BOSS, true);
        }
    }

    std::vector<Creature*> GetBrood() const
    {
        std::vector<Creature*> brood;
        for (uint32 const entry : { NPC_ENCHANTED_BROODLING, NPC_BROOD_MANAFANG })
        {
            std::list<Creature*> creatures;
            me->GetCreatureListWithEntryInGrid(creatures, entry, 90.0f);
            for (Creature* creature : creatures)
                if (creature->IsAlive())
                    brood.push_back(creature);
        }

        return brood;
    }

    void CheckBrood()
    {
        std::vector<Player*> const players = GetFighters(me->GetMap(), GroundPlace, 60.0f, 25.0f);
        if (players.empty())
            return;

        std::vector<Creature*> const brood = GetBrood();
        uint32 const wave = instance->GetPersistentData(PERSISTENT_BROOD);
        if (wave >= BroodWaves.size())
        {
            if (brood.empty())
            {
                ComeDown();
                return;
            }
        }
        else if (brood.size() <= BroodWaves[wave].BroodLeft)
        {
            instance->StorePersistentData(PERSISTENT_BROOD, wave + 1);
            LetDown(BroodWaves[wave]);
            _quietTime = 0;
            return;
        }

        if (std::any_of(brood.begin(), brood.end(), [](Creature const* creature) { return creature->IsInCombat(); }))
        {
            _quietTime = 0;
            return;
        }

        if (++_quietTime < 20)
            return;

        _quietTime = 0;
        SendBrood(brood, players.front());
    }

    void LetDown(BroodWave const& wave)
    {
        float angle = frand(0.0f, 2.0f * float(M_PI));
        for (uint32 i = 0; i < wave.Count; ++i)
        {
            Position place = GroundPlace;
            me->MovePositionToFirstCollision(place, wave.Radius, angle);
            place.m_positionZ += 35.0f;
            me->SummonCreature(NPC_BROOD_MANAFANG, place, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 30 * IN_MILLISECONDS);
            angle += 2.0f * float(M_PI) / float(wave.Count);
        }
    }

    // The nearest five have had enough of waiting.
    static void SendBrood(std::vector<Creature*> brood, Player* player)
    {
        std::sort(brood.begin(), brood.end(), [player](Creature const* left, Creature const* right)
        {
            return player->GetExactDistSq(left) < player->GetExactDistSq(right);
        });

        uint32 count = 0;
        for (Creature* creature : brood)
        {
            if (!creature->IsAIEnabled || creature->IsImmuneToPC())
                continue;

            creature->AI()->AttackStart(player);
            if (++count == 5)
                return;
        }
    }

    void ComeDown()
    {
        _state = STATE_COMING_DOWN;
        _downTime = 6 * IN_MILLISECONDS;            // should nothing tell that she has arrived
        if (Creature* helper = ObjectAccessor::GetCreature(*me, _beam))
            helper->DespawnOrUnsummon();
        me->RemoveAurasDueToSpell(SPELL_WEB_BEAM_BOSS);
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MovePoint(POINT_GROUND, GroundPlace, FORCED_MOVEMENT_RUN, 9.0f, false);
    }

    void StandUp()
    {
        _state = STATE_READY;
        instance->StorePersistentData(PERSISTENT_BROOD, BROOD_IS_DEAD);
        me->SetDisableGravity(false);
        me->SetHomePosition(GroundPlace);
        me->SetImmuneToAll(false);
        me->SetReactState(REACT_AGGRESSIVE);
    }

    // ---- the fight -------------------------------------------------------------------------------------------------

    void BlinkToPlayer()
    {
        Player* prey = PickFighter(me->GetMap(), GroundPlace, RoomRadius - 4.0f);
        if (!prey)
            return;

        Position place = prey->GetPosition();
        prey->MovePositionToFirstCollision(place, 3.0f, frand(0.0f, 2.0f * float(M_PI)));
        me->NearTeleportTo(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), place.GetAngle(prey));
        _aimed.Start(me, prey, SPELL_BLINK_STRIKES_CHANNEL);
    }

    void Bind(ObjectGuid const& firstGuid, ObjectGuid const& secondGuid)
    {
        Player* first = ObjectAccessor::GetPlayer(*me, firstGuid);
        Player* second = ObjectAccessor::GetPlayer(*me, secondGuid);
        if (!first || !second)
            return;

        for (Player* player : { first, second })
        {
            player->CastSpell(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ(), SPELL_TANGLED_WEB_JUMP, true);
            me->CastSpell(player, SPELL_TANGLED_WEB_DAMAGE, true);
        }

        _web = Web();
        _web.First = firstGuid;
        _web.Second = secondGuid;
        _web.Limit = (IsBot(first) || IsBot(second) ? 7 : 30) * IN_MILLISECONDS;

        if (Creature* helper = me->SummonCreature(NPC_PIPE_STALKER, first->GetPosition(), TEMPSUMMON_TIMED_DESPAWN,
            _web.Limit))
        {
            _web.Helper = helper->GetGUID();
            helper->SetWalk(false);
            helper->GetMotionMaster()->MoveFollow(first, 0.0f, 0.0f);
            helper->CastSpell(second, SPELL_TANGLED_WEB_BEAM, true);
        }
    }

    void UpdateField(uint32 diff) override
    {
        if (!_web.Limit)
            return;

        _web.Time += diff;
        if (_web.Time < 2 * IN_MILLISECONDS)
            return;

        Player* first = ObjectAccessor::GetPlayer(*me, _web.First);
        Player* second = ObjectAccessor::GetPlayer(*me, _web.Second);
        if (_web.Time >= _web.Limit || !first || !second || !first->IsAlive() || !second->IsAlive()
            || !first->IsWithinDist2d(second, TornWebRange))
            TearWeb();
    }

    void TearWeb()
    {
        for (ObjectGuid const& guid : { _web.First, _web.Second })
            if (Player* player = ObjectAccessor::GetPlayer(*me, guid))
                player->RemoveAurasDueToSpell(SPELL_TANGLED_WEB_DAMAGE);

        if (Creature* helper = ObjectAccessor::GetCreature(*me, _web.Helper))
            helper->DespawnOrUnsummon();
        _web = Web();
    }

    void EndFight()
    {
        _aimed.Stop(me);
        _bound.clear();
        _web = Web();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_TANGLED_WEB_DAMAGE);
        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_DEVOUR);
    }

    State _state = STATE_NEW;
    AimedCast _aimed;
    Web _web;
    std::vector<ObjectGuid> _bound;
    ObjectGuid _beam;
    uint32 _broodTime = 0;
    uint32 _quietTime = 0;          // seconds
    uint32 _downTime = 0;
};

// 98759 - Vicious Manafang: comes down on a thread.
struct npc_arcway_naltira_brood : public ScriptedAI
{
    npc_arcway_naltira_brood(Creature* creature) : ScriptedAI(creature) { }

    enum BroodPoints
    {
        POINT_GROUND                = 1
    };

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        _downTime = 7 * IN_MILLISECONDS;
        me->SetImmuneToAll(true);
        me->SetReactState(REACT_PASSIVE);
        me->SetDisableGravity(true);

        Position place = me->GetPosition();
        if (Creature* helper = me->SummonCreature(NPC_PIPE_STALKER, place.GetPositionX(), place.GetPositionY(),
            place.GetPositionZ() + 5.0f, 0.0f, TEMPSUMMON_TIMED_DESPAWN, 6 * IN_MILLISECONDS))
        {
            helper->SetDisableGravity(true);
            helper->CastSpell(me, SPELL_WEB_BEAM_BROOD, true);
        }

        place.m_positionZ = GroundPlace.GetPositionZ() + 1.0f;
        me->UpdateGroundPositionZ(place.m_positionX, place.m_positionY, place.m_positionZ);
        me->SetHomePosition(place);
        me->GetMotionMaster()->MovePoint(POINT_GROUND, place, FORCED_MOVEMENT_RUN, 9.0f, false);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == POINT_GROUND && _downTime)
            _downTime = 1;
    }

    void UpdateAI(uint32 diff) override
    {
        if (_downTime)
        {
            _downTime = _downTime > diff ? _downTime - diff : 0;
            if (!_downTime)
            {
                me->RemoveAurasDueToSpell(SPELL_WEB_BEAM_BROOD);
                me->SetDisableGravity(false);
                me->SetImmuneToAll(false);
                me->SetReactState(REACT_AGGRESSIVE);
                DoZoneInCombat(me, 60.0f);
            }
            return;
        }

        if (UpdateVictim())
            DoMeleeAttackIfReady();
    }

private:
    uint32 _downTime = 0;
};

// 110966 - Vicious Manafang: devours one player until it has lost a third of its health.
struct npc_arcway_vicious_manafang : public ScriptedAI
{
    npc_arcway_vicious_manafang(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        _devourTime = urand(10, 15) * IN_MILLISECONDS;
    }

    void JustDied(Unit* /*killer*/) override
    {
        LetGo();
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        LetGo();
        ScriptedAI::EnterEvadeMode(why);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType type, SpellSchoolMask mask) override
    {
        ScriptedAI::DamageTaken(attacker, damage, type, mask);
        if (_prey.IsEmpty())
            return;

        _devourHealth = _devourHealth > damage ? _devourHealth - damage : 0;
        if (!_devourHealth)
            LetGo();
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spell) override
    {
        if (spell->Id != SPELL_DEVOUR || !target->IsPlayer())
            return;

        _prey = target->GetGUID();
        _devourHealth = me->CountPctFromMaxHealth(30);
        me->GetMotionMaster()->MoveJump(target->GetNearPosition(1.5f, 0.0f), 25.0f, 8.0f);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _devourTime = _devourTime > diff ? _devourTime - diff : 0;
        if (!_devourTime && !me->HasUnitState(UNIT_STATE_CASTING))
        {
            _devourTime = 35 * IN_MILLISECONDS;
            DoCastSelf(SPELL_DEVOUR);
            return;
        }

        DoMeleeAttackIfReady();
    }

private:
    void LetGo()
    {
        if (Player* player = ObjectAccessor::GetPlayer(*me, _prey))
            player->RemoveAurasDueToSpell(SPELL_DEVOUR, me->GetGUID());

        _prey.Clear();
        _devourHealth = 0;
    }

    ObjectGuid _prey;
    uint32 _devourTime = 0;
    uint32 _devourHealth = 0;
};
}

void AddSC_boss_naltira_dc()
{
    using namespace TheArcway;
    using namespace TheArcway::Naltira;

    RegisterArcwayCreatureAI(boss_naltira_dc);
    RegisterArcwayCreatureAI(npc_arcway_naltira_brood);
    RegisterArcwayCreatureAI(npc_arcway_vicious_manafang);
}
