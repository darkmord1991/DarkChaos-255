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
 * Halls of Valor (map 1477): the four tomb kings and God-King Skovald, who wants the Aegis of Aggramar.
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/HallsofValor/boss_god_king_skovald.cpp).
 * LegionCore is GPL-2.0-or-later.
 *
 *   npc_hov_king                       creature 95843, 97081, 97083, 97084
 *   npc_hov_honored_ancestor           creature 101326
 *   boss_god_king_skovald_dc           creature 95675
 *   npc_hov_aegis                      creature 98364
 *   spell_hov_ragnarok_wave            spell 193827
 *
 * What a player has to do: challenge the kings (or wait: they come by themselves), pick up the Aegis with a click and
 * stand together with its bearer while Ragnarok burns; go behind Skovald while he holds the Aegis; leave the fire.
 * Bots: the kings come after 15 seconds; the bot next to the Aegis takes it if nobody carries it; the waves of
 * Ragnarok hurt a bot a quarter as much, because it does not go to the bearer; it is sent out of the fire.
 *
 * DC deltas vs LegionCore:
 *   * Which kings are dead is saved. They fight one after the other and the last two together, as in Legion; a king
 *     who is not challenged steps forward by himself, so nobody has to use a gossip window.
 *   * The bearer of the Aegis has no extra button (Legion's override aura has another meaning in 3.3.5): the shield
 *     goes up by itself with the first wave and holds until the last one.
 *   * Skovald holds the Aegis like in Legion: nine seconds nothing hurts him except from behind.
 *   * The Flames of Woe (heroic, 104822) are left out: burning helpers that hunt the player whom a fixate aura marks.
 */

#include "GossipDef.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "halls_of_valor_dc.h"

namespace HallsOfValor::Skovald
{
enum Texts
{
    // Skovald
    SAY_AGGRO                       = 0,
    SAY_RAGNAROK                    = 1,
    EMOTE_RAGNAROK                  = 2,
    SAY_AEGIS                       = 3,
    SAY_DEATH                       = 4,

    // The kings
    SAY_KING_AGGRO                  = 0,
    SAY_KING_DEATH                  = 1,

    // The Aegis
    EMOTE_AEGIS_READY               = 0,

    // Odyn
    SAY_ODYN_REWARD                 = 1
};

enum Spells
{
    // The kings
    SPELL_SEVER                     = 199652,
    SPELL_WICKED_DAGGER             = 199674,
    SPELL_UNRULY_YELL               = 199726,
    SPELL_CALL_ANCESTOR             = 200969,
    SPELL_MIGHT_OF_TOR              = 199590,
    SPELL_MIGHT_OF_HALDOR           = 199591,
    SPELL_MIGHT_OF_BJORN            = 199592,
    SPELL_MIGHT_OF_RANULF           = 199593,

    // The ancestor
    SPELL_GHOST_FORM                = 199745,
    SPELL_ANCESTORS_MIGHT           = 199747,

    // Skovald
    SPELL_FELBLAZE_RUSH             = 193659,
    SPELL_FELBLAZE_RUSH_BLAST       = 193660,
    SPELL_RAGNAROK                  = 193826,
    SPELL_RAGNAROK_WAVE             = 193827,
    SPELL_SAVAGE_BLADE              = 193668,
    SPELL_RAGGED_SLASH              = 193686,
    SPELL_CLAIM_THE_AEGIS           = 194112,
    SPELL_INFERNAL_FLAMES           = 193704,   // the ground of 193702

    // The Aegis
    SPELL_AEGIS_LOOK                = 193769,
    SPELL_AEGIS_WIELDED             = 193783,
    SPELL_AEGIS_RAISED              = 193765
};

enum Events
{
    EVENT_CHECK_ROOM                = 1,

    // The kings
    EVENT_SEVER,
    EVENT_WICKED_DAGGER,
    EVENT_UNRULY_YELL,
    EVENT_CALL_ANCESTOR,

    // Skovald
    EVENT_COME,
    EVENT_READY,
    EVENT_FELBLAZE_RUSH,
    EVENT_RUSH_BLAST,
    EVENT_SAVAGE_BLADE,
    EVENT_RAGNAROK,
    EVENT_RAGNAROK_WAVE,
    EVENT_GO_FOR_THE_AEGIS,
    EVENT_RAISE_THE_AEGIS,
    EVENT_INFERNAL_FLAMES,
    EVENT_IGNITE,
    EVENT_DROP_THE_AEGIS
};

enum Points
{
    POINT_HALL                      = 1,
    POINT_AEGIS                     = 2
};

Position const HallCenter = { 2441.64f, 528.51f, 748.99f, 0.0f };
Position const SkovaldPlace = { 2411.03f, 528.72f, 748.99f, 0.0f };
Position const AegisPlace = { 2405.39f, 528.12f, 749.21f, 0.0f };
float const HallRange = 61.0f;
float const AegisRange = 9.0f;                  // the bearer protects everybody so near
float const FlameRange = 3.0f;
uint8 const RagnarokWaves = 6;
uint8 const NoWave = 0xFF;

// The kings in the order in which they step forward if nobody challenges them.
uint32 const Kings[] = { DATA_KING_HALDOR, DATA_KING_RANULF, DATA_KING_BJORN, DATA_KING_TOR };

Seconds const FirstKingWait = 15s;
Seconds const NextKingWait = 5s;
float const KingSight = 45.0f;

bool IsWaitingKing(Creature const* king)
{
    return king && king->IsAlive() && king->GetFaction() == FACTION_FRIENDLY;
}

// 95843 Haldor, 97081 Bjorn, 97083 Ranulf, 97084 Tor - each has an ability, and gets those of the dead ones as well.
struct npc_hov_king : public ScriptedAI
{
    npc_hov_king(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()),
        _summons(creature)
    { }

    void InitializeAI() override
    {
        if (_instance && _instance->GetData(me->GetEntry()))
        {
            me->SetVisible(false);
            me->SetFaction(FACTION_FRIENDLY);
            me->SetReactState(REACT_PASSIVE);
            me->DespawnOrUnsummon(1s, Seconds(7 * DAY));
            return;
        }

        ScriptedAI::InitializeAI();
    }

    bool CanRespawn() override
    {
        return !_instance || !_instance->GetData(me->GetEntry());
    }

    void Reset() override
    {
        _events.Reset();
        _summons.DespawnAll();
        me->SetFaction(FACTION_FRIENDLY);
        me->SetReactState(REACT_PASSIVE);
        me->SetNpcFlag(UNIT_NPC_FLAG_GOSSIP);
    }

    void sGossipSelect(Player* player, uint32 /*sender*/, uint32 /*action*/) override
    {
        CloseGossipMenuFor(player);
        if (_instance && !IsAnotherFighting())
            DoAction(ACTION_KING_START);
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_KING_START || !IsWaitingKing(me))
            return;

        StepForward();

        // The last two come together.
        Creature* last = nullptr;
        uint8 waiting = 0;
        for (uint32 type : Kings)
            if (Creature* king = _instance->GetCreature(type))
                if (king != me && IsWaitingKing(king))
                {
                    last = king;
                    ++waiting;
                }

        if (waiting == 1)
            if (npc_hov_king* ai = dynamic_cast<npc_hov_king*>(last->AI()))
                ai->StepForward();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        SayIfText(me, SAY_KING_AGGRO);
        _instance->SetData(DATA_END_BLESSING, 1);
        _events.ScheduleEvent(EVENT_CHECK_ROOM, 2s);
        if (HasMightOf(NPC_KING_RANULF, SPELL_MIGHT_OF_RANULF))
            _events.ScheduleEvent(EVENT_UNRULY_YELL, 3s, 5s);
        if (HasMightOf(NPC_KING_HALDOR, SPELL_MIGHT_OF_HALDOR))
            _events.ScheduleEvent(EVENT_SEVER, 11s, 15s);
        if (HasMightOf(NPC_KING_BJORN, SPELL_MIGHT_OF_BJORN))
            _events.ScheduleEvent(EVENT_WICKED_DAGGER, 16s, 18s);
        if (HasMightOf(NPC_KING_TOR, SPELL_MIGHT_OF_TOR))
            _events.ScheduleEvent(EVENT_CALL_ANCESTOR, 24s, 27s);
    }

    void JustSummoned(Creature* summon) override
    {
        _summons.Summon(summon);
    }

    void SummonedCreatureDespawn(Creature* summon) override
    {
        _summons.Despawn(summon);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _summons.DespawnAll();
        SayIfText(me, SAY_KING_DEATH);
        if (_instance)
            _instance->SetData(DATA_KING_DONE, me->GetEntry());
    }

    void OnSpellCast(SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id == SPELL_CALL_ANCESTOR)
            me->SummonCreature(NPC_SPIRIT_OF_TOR, me->GetFirstCollisionPosition(25.0f, frand(0.0f, 6.28f)),
                TEMPSUMMON_TIMED_OR_DEAD_DESPAWN, 60 * IN_MILLISECONDS);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 const eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_CHECK_ROOM:
                    if (me->GetExactDist2d(&HallCenter) > HallRange + 10.0f)
                    {
                        EnterEvadeMode(EVADE_REASON_BOUNDARY);
                        return;
                    }
                    _events.Repeat(2s);
                    break;
                case EVENT_SEVER:
                    DoCastVictim(SPELL_SEVER);
                    _events.Repeat(11s, 15s);
                    break;
                case EVENT_WICKED_DAGGER:
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 40.0f, true))
                        DoCast(target, SPELL_WICKED_DAGGER);
                    _events.Repeat(16s, 18s);
                    break;
                case EVENT_UNRULY_YELL:
                    DoCastSelf(SPELL_UNRULY_YELL);
                    _events.Repeat(20s, 24s);           // LegionCore yells once a fight
                    break;
                case EVENT_CALL_ANCESTOR:
                    DoCastSelf(SPELL_CALL_ANCESTOR);
                    _events.Repeat(22s, 26s);
                    break;
                default:
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

    void StepForward()
    {
        me->RemoveNpcFlag(UNIT_NPC_FLAG_GOSSIP);
        me->SetFaction(FACTION_MONSTER);
        me->SetReactState(REACT_AGGRESSIVE);

        Player* nearest = nullptr;
        for (Player* player : LivingPlayers(me->GetMap()))
            if (player->IsWithinDistInMap(me, 100.0f) && me->IsValidAttackTarget(player)
                && (!nearest || me->GetExactDistSq(player) < me->GetExactDistSq(nearest)))
                nearest = player;

        if (nearest)
        {
            AttackStart(nearest);
            DoZoneInCombat(me, 100.0f);
        }
        else
            Reset();
    }

private:
    bool IsAnotherFighting() const
    {
        for (uint32 type : Kings)
            if (Creature* king = _instance->GetCreature(type))
                if (king != me && king->IsAlive() && king->IsInCombat())
                    return true;

        return false;
    }

    // His own ability, or one a dead king has left him. The aura only shows it.
    bool HasMightOf(uint32 kingEntry, uint32 spellId)
    {
        if (me->GetEntry() != kingEntry && !_instance->GetData(kingEntry))
            return false;

        if (me->GetEntry() != kingEntry)
            DoCastSelf(spellId, true);
        return true;
    }

    InstanceScript* _instance;
    EventMap _events;
    SummonList _summons;
};

// 101326 - an honored ancestor: walks to the king who called it and heals him with its might.
struct npc_hov_honored_ancestor : public ScriptedAI
{
    npc_hov_honored_ancestor(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void IsSummonedBy(WorldObject* summoner) override
    {
        if (!summoner)
            return;

        _king = summoner->GetGUID();
        DoCastSelf(SPELL_GHOST_FORM, true);
        if (Creature* king = summoner->ToCreature())
            me->SetFaction(king->GetFaction());
        me->SetWalk(true);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        _timer += diff;
        if (_timer < IN_MILLISECONDS)
            return;

        _timer = 0;
        Creature* king = ObjectAccessor::GetCreature(*me, _king);
        if (!king || !king->IsAlive() || !king->IsInCombat())
        {
            me->DespawnOrUnsummon(1ms);
            return;
        }

        if (me->IsWithinDistInMap(king, 3.0f))
        {
            king->CastSpell(king, SPELL_ANCESTORS_MIGHT, true);
            me->DespawnOrUnsummon(1ms);
        }
        else if (!me->HasUnitState(UNIT_STATE_NOT_MOVE))
            me->GetMotionMaster()->MovePoint(0, king->GetPosition(), FORCED_MOVEMENT_WALK);
    }

private:
    ObjectGuid _king;
    uint32 _timer = 0;
};

// 98364 - the Aegis of Aggramar on the ground: whoever clicks it carries it.
struct npc_hov_aegis : public ScriptedAI
{
    npc_hov_aegis(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void InitializeAI() override
    {
        me->SetImmuneToAll(true);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        me->SetNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_AEGIS_LOOK, true);
        SayIfText(me, EMOTE_AEGIS_READY);
    }

    // Always false: no spell, taking it up is done here.
    bool BeforeSpellClick(Unit* clicker) override
    {
        if (_isTaken || !clicker->IsPlayer())
            return false;

        InstanceScript* instance = me->GetInstanceScript();
        Creature* skovald = instance ? instance->GetCreature(DATA_SKOVALD) : nullptr;
        if (!skovald || !skovald->IsAIEnabled || instance->GetBossState(DATA_SKOVALD) != IN_PROGRESS)
            return false;

        _isTaken = true;
        skovald->AI()->SetGUID(clicker->GetGUID(), DATA_SKOVALD);
        me->DespawnOrUnsummon(1ms);
        return false;
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }
    void UpdateAI(uint32 /*diff*/) override { }

private:
    bool _isTaken = false;
};

// 95675
struct boss_god_king_skovald_dc : public BossAI
{
    boss_god_king_skovald_dc(Creature* creature) : BossAI(creature, DATA_SKOVALD) { }

    void InitializeAI() override
    {
        _isHidden = true;
        me->SetVisible(false);
        me->SetImmuneToAll(true);
        BossAI::InitializeAI();
        me->SetReactState(REACT_PASSIVE);
        if (instance->GetData(DATA_ALL_KINGS_DONE) && !instance->IsBossDone(DATA_SKOVALD))
            _intro.ScheduleEvent(EVENT_COME, 3s);
    }

    void Reset() override
    {
        _Reset();
        EndRagnarok();
        TakeFromBearer();
        _shieldUp = false;
        me->RemoveAurasDueToSpell(SPELL_AEGIS_LOOK);
        ClearPlayers();
        if (!_isHidden)
        {
            me->SetReactState(REACT_AGGRESSIVE);
            PlaceAegis(AegisPlace);
        }
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_KING_FALLEN && _isHidden && instance->GetData(DATA_ALL_KINGS_DONE))
        {
            _intro.ScheduleEvent(EVENT_COME, 3s);
            if (Creature* odyn = instance->GetCreature(DATA_ODYN))
                SayIfText(odyn, SAY_ODYN_REWARD);
        }
    }

    // The Aegis tells who has taken it up.
    void SetGUID(ObjectGuid const& guid, int32 id) override
    {
        if (id != DATA_SKOVALD || !me->IsInCombat())
            return;

        _bearer = guid;
        if (Player* bearer = ObjectAccessor::GetPlayer(*me, guid))
            me->AddAura(SPELL_AEGIS_WIELDED, bearer);
    }

    void JustEngagedWith(Unit* who) override
    {
        _JustEngagedWith(who);
        SayIfText(me, SAY_AGGRO);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        instance->SetData(DATA_END_BLESSING, 1);
        PullBotsInside(me->GetMap(), HallCenter, HallRange, OdynsHallPos);
        events.ScheduleEvent(EVENT_CHECK_ROOM, 2s);
        events.ScheduleEvent(EVENT_FELBLAZE_RUSH, 7s);
        events.ScheduleEvent(EVENT_RAGNAROK, 12s);
        events.ScheduleEvent(EVENT_SAVAGE_BLADE, 24s);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        if (_isHidden)
            return;

        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        BossAI::EnterEvadeMode(why);
    }

    void JustDied(Unit* /*killer*/) override
    {
        SayIfText(me, SAY_DEATH);
        TakeFromBearer();
        ClearPlayers();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        _JustDied();
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType damagetype,
        SpellSchoolMask damageSchoolMask) override
    {
        if (_shieldUp && attacker && !me->isInBack(attacker, float(M_PI) * 0.8f))
            damage = 0;

        BossAI::DamageTaken(attacker, damage, damagetype, damageSchoolMask);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE)
            return;

        if (id == POINT_HALL && _isHidden)
        {
            me->SetHomePosition(SkovaldPlace);
            me->SetFacingTo(SkovaldPlace.GetOrientation());
        }
        else if (id == EVENT_CHARGE && _isRushing)
            RushBlast();
        else if (id == POINT_AEGIS)
            events.RescheduleEvent(EVENT_RAISE_THE_AEGIS, 100ms);
    }

    void UpdateAI(uint32 diff) override
    {
        if (_isHidden)
        {
            UpdateIntro(diff);
            return;
        }

        if (!UpdateVictim())
            return;

        events.Update(diff);

        // The waves come while he channels, and so does what follows them.
        if (me->HasUnitState(UNIT_STATE_CASTING) && !_isRagnarok)
            return;

        while (uint32 const eventId = events.ExecuteEvent())
        {
            ExecuteEvent(eventId);
            if (!me->IsInCombat() || (me->HasUnitState(UNIT_STATE_CASTING) && !_isRagnarok))
                return;
        }

        if (!_isRagnarok && !_shieldUp)
            DoMeleeAttackIfReady();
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
                CheckBearer();
                events.Repeat(2s);
                break;
            case EVENT_FELBLAZE_RUSH:
                if (IsBusy())
                {
                    events.Repeat(3s);
                    break;
                }
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 60.0f, true))
                {
                    _isRushing = true;
                    FaceNow(me, target);
                    DoCast(target, SPELL_FELBLAZE_RUSH);
                    events.RescheduleEvent(EVENT_RUSH_BLAST, 3s);
                }
                events.Repeat(10s, 26s);
                break;
            case EVENT_RUSH_BLAST:                      // the charge never told of its end
                if (_isRushing)
                    RushBlast();
                break;
            case EVENT_SAVAGE_BLADE:
                if (IsBusy())
                {
                    events.Repeat(3s);
                    break;
                }
                DoCastVictim(SPELL_SAVAGE_BLADE);
                events.Repeat(24s);
                break;
            case EVENT_RAGNAROK:
                if (_shieldUp)
                {
                    events.Repeat(3s);
                    break;
                }
                SayIfText(me, SAY_RAGNAROK);
                SayIfText(me, EMOTE_RAGNAROK);
                GiveAegisToBot();
                _isRagnarok = true;
                _wave = NoWave;
                me->SetReactState(REACT_PASSIVE);
                me->AttackStop();
                me->StopMoving();
                DoCastSelf(SPELL_RAGNAROK);
                events.ScheduleEvent(EVENT_RAGNAROK_WAVE, 3500ms);
                events.Repeat(64s);
                break;
            case EVENT_RAGNAROK_WAVE:
                Wave();
                break;
            case EVENT_GO_FOR_THE_AEGIS:
                GoForTheAegis();
                break;
            case EVENT_RAISE_THE_AEGIS:
                RaiseTheAegis();
                break;
            case EVENT_INFERNAL_FLAMES:
                AimFlames();
                events.Repeat(1500ms);
                break;
            case EVENT_IGNITE:
                Ignite();
                break;
            case EVENT_DROP_THE_AEGIS:
                _shieldUp = false;
                events.CancelEvent(EVENT_INFERNAL_FLAMES);
                me->RemoveAurasDueToSpell(SPELL_AEGIS_LOOK);
                PlaceAegis(me->GetPosition());
                BackToTheFight();
                break;
            default:
                break;
        }
    }

    // How much of a wave the player takes. Called by the script of the wave.
    float GetWaveFactor(Unit const* target) const
    {
        float factor = 1.0f + 0.25f * (_wave == NoWave ? 0 : _wave);
        if (Player* bearer = ObjectAccessor::GetPlayer(*me, _bearer))
            if (bearer->IsAlive() && target->IsWithinDistInMap(bearer, AegisRange))
                return 0.0f;

        return IsBot(target) ? factor * 0.25f : factor;
    }

private:
    bool IsBusy() const { return _isRagnarok || _shieldUp; }

    void ClearPlayers()
    {
        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_RAGGED_SLASH);
        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_AEGIS_WIELDED);
        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_AEGIS_RAISED);
    }

    // Before the fight ------------------------------------------------------------------------------------------------
    void UpdateIntro(uint32 diff)
    {
        _intro.Update(diff);
        switch (_intro.ExecuteEvent())
        {
            case EVENT_COME:
                me->SetVisible(true);
                me->SetWalk(true);
                me->GetMotionMaster()->MovePoint(POINT_HALL, SkovaldPlace, FORCED_MOVEMENT_WALK, 5.0f);
                PlaceAegis(AegisPlace);
                _intro.ScheduleEvent(EVENT_READY, 40s);
                break;
            case EVENT_READY:
                if (me->GetExactDist2d(&SkovaldPlace) > 3.0f)
                    me->NearTeleportTo(SkovaldPlace.GetPositionX(), SkovaldPlace.GetPositionY(),
                        SkovaldPlace.GetPositionZ(), SkovaldPlace.GetOrientation());
                _isHidden = false;
                me->SetHomePosition(SkovaldPlace);
                me->SetWalk(false);
                me->SetImmuneToAll(false);
                me->SetReactState(REACT_AGGRESSIVE);
                break;
            default:
                break;
        }

        if (!instance->GetData(DATA_ALL_KINGS_DONE))
            CallKings(diff);
    }

    // A king nobody has challenged steps forward by himself once the group has been there for a while.
    void CallKings(uint32 diff)
    {
        _kingTimer += diff;
        if (_kingTimer < IN_MILLISECONDS)
            return;

        _kingTimer = 0;
        Creature* next = nullptr;
        bool isSomebodyDead = false;
        for (uint32 type : Kings)
        {
            Creature* king = instance->GetCreature(type);
            if (!king || !king->IsAlive())
                isSomebodyDead = true;
            else if (king->IsInCombat())
            {
                _kingWait = 0;
                return;
            }
            else if (!next && IsWaitingKing(king) && !king->HasUnitState(UNIT_STATE_EVADE))
                next = king;
        }

        bool isSomebodyThere = false;
        for (Player* player : LivingPlayers(me->GetMap()))
            isSomebodyThere |= player->IsWithinDist2d(&HallCenter, KingSight) && !IsOnTheHunt(player);

        if (!next || !isSomebodyThere)
        {
            _kingWait = 0;
            return;
        }

        if (++_kingWait >= uint32((isSomebodyDead ? NextKingWait : FirstKingWait).count()))
        {
            _kingWait = 0;
            next->AI()->DoAction(ACTION_KING_START);
        }
    }

    // The Aegis -------------------------------------------------------------------------------------------------------
    void PlaceAegis(Position const& place)
    {
        summons.DespawnEntry(NPC_AEGIS);
        me->SummonCreature(NPC_AEGIS, place, TEMPSUMMON_MANUAL_DESPAWN);
    }

    void TakeFromBearer()
    {
        if (Player* bearer = ObjectAccessor::GetPlayer(*me, _bearer))
        {
            bearer->RemoveAurasDueToSpell(SPELL_AEGIS_WIELDED);
            bearer->RemoveAurasDueToSpell(SPELL_AEGIS_RAISED);
        }
        _bearer.Clear();
    }

    // The bearer is dead or gone: the Aegis lies where he fell, or in its place.
    void CheckBearer()
    {
        if (_bearer.IsEmpty())
            return;

        Player* bearer = ObjectAccessor::GetPlayer(*me, _bearer);
        if (bearer && bearer->IsAlive())
            return;

        bool const isHere = bearer && bearer->IsWithinDist2d(&HallCenter, HallRange);
        Position const place = isHere ? bearer->GetPosition() : AegisPlace;
        TakeFromBearer();
        PlaceAegis(place);
    }

    void GiveAegisToBot()
    {
        if (!_bearer.IsEmpty())
            return;

        Creature* aegis = me->FindNearestCreature(NPC_AEGIS, 100.0f);
        if (!aegis || !aegis->IsAIEnabled)
            return;

        Player* nearest = nullptr;
        for (Player* player : LivingPlayers(me->GetMap()))
            if (IsBot(player) && player != me->GetVictim() && player->IsWithinDist2d(&HallCenter, HallRange)
                && (!nearest || aegis->GetExactDistSq(player) < aegis->GetExactDistSq(nearest)))
                nearest = player;

        if (nearest)
            aegis->AI()->BeforeSpellClick(nearest);
    }

    // Ragnarok --------------------------------------------------------------------------------------------------------
    void Wave()
    {
        if (!_isRagnarok)
            return;

        _wave = _wave == NoWave ? 0 : _wave + 1;
        if (!_wave)
            if (Player* bearer = ObjectAccessor::GetPlayer(*me, _bearer))
                if (Aura* raised = me->AddAura(SPELL_AEGIS_RAISED, bearer))
                {
                    raised->SetMaxDuration(9 * IN_MILLISECONDS);
                    raised->SetDuration(9 * IN_MILLISECONDS);
                }

        DoCastSelf(SPELL_RAGNAROK_WAVE, true);
        if (_wave + 1 < RagnarokWaves)
            events.ScheduleEvent(EVENT_RAGNAROK_WAVE, 1500ms);
        else
            events.ScheduleEvent(EVENT_GO_FOR_THE_AEGIS, 1s);
    }

    void EndRagnarok()
    {
        _isRagnarok = false;
        _wave = NoWave;
        _isRushing = false;
    }

    void GoForTheAegis()
    {
        me->InterruptNonMeleeSpells(true);
        EndRagnarok();

        Position place = AegisPlace;
        if (Player* bearer = ObjectAccessor::GetPlayer(*me, _bearer))
        {
            if (bearer->IsWithinDist2d(&HallCenter, HallRange))
                place = bearer->GetPosition();
            TakeFromBearer();
            PlaceAegis(place);
        }
        else if (Creature* aegis = me->FindNearestCreature(NPC_AEGIS, 100.0f))
            place = aegis->GetPosition();

        me->SetReactState(REACT_PASSIVE);
        me->GetMotionMaster()->MovePoint(POINT_AEGIS, place);
        events.ScheduleEvent(EVENT_RAISE_THE_AEGIS, 8s);        // if the way never ends
    }

    void RaiseTheAegis()
    {
        if (_shieldUp)
            return;

        events.CancelEvent(EVENT_RAISE_THE_AEGIS);
        summons.DespawnEntry(NPC_AEGIS);
        SayIfText(me, SAY_AEGIS);
        me->StopMoving();
        if (Unit* victim = me->GetVictim() ? me->GetVictim() : SelectTarget(SelectTargetMethod::MaxThreat))
            FaceNow(me, victim);
        DoCastSelf(SPELL_CLAIM_THE_AEGIS, true);
        DoCastSelf(SPELL_AEGIS_LOOK, true);
        _shieldUp = true;
        events.ScheduleEvent(EVENT_INFERNAL_FLAMES, 1500ms);
        events.ScheduleEvent(EVENT_DROP_THE_AEGIS, 9s);
    }

    void BackToTheFight()
    {
        me->SetReactState(REACT_AGGRESSIVE);
        if (Unit* target = SelectTarget(SelectTargetMethod::MaxThreat))
            AttackStart(target);
    }

    // The flames burn where somebody in front of him stood a second ago.
    void AimFlames()
    {
        std::vector<Player*> targets;
        for (Player* player : LivingPlayers(me->GetMap()))
            if (player->IsWithinDistInMap(me, 60.0f) && !me->isInBack(player, float(M_PI) * 0.8f))
                targets.push_back(player);

        if (targets.empty())
            return;

        _flames = targets[urand(0, uint32(targets.size()) - 1)]->GetPosition();
        events.ScheduleEvent(EVENT_IGNITE, 1s);
    }

    void Ignite()
    {
        me->CastSpell(_flames.GetPositionX(), _flames.GetPositionY(), _flames.GetPositionZ(), SPELL_INFERNAL_FLAMES,
            true);
        for (Player* player : LivingPlayers(me->GetMap()))
            if (player->IsWithinDist2d(&_flames, FlameRange))
                SendBotOut(player, _flames, FlameRange + 3.0f);
    }

    void RushBlast()
    {
        _isRushing = false;
        DoCastSelf(SPELL_FELBLAZE_RUSH_BLAST, true);
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id == SPELL_SAVAGE_BLADE && target != me)
            me->CastSpell(target, SPELL_RAGGED_SLASH, true);
    }

    EventMap _intro;
    ObjectGuid _bearer;
    Position _flames;
    uint32 _kingTimer = 0;
    uint32 _kingWait = 0;
    uint8 _wave = NoWave;
    bool _isHidden = true;
    bool _isRagnarok = false;
    bool _isRushing = false;
    bool _shieldUp = false;
};

// 193827 - a wave of Ragnarok: a quarter stronger each time, nothing for those who stand with the bearer.
class spell_hov_ragnarok_wave : public SpellScript
{
    PrepareSpellScript(spell_hov_ragnarok_wave);

    void HandleHit()
    {
        Creature* skovald = GetCaster()->ToCreature();
        Unit* target = GetHitUnit();
        if (!skovald || !target)
            return;

        if (boss_god_king_skovald_dc* ai = dynamic_cast<boss_god_king_skovald_dc*>(skovald->AI()))
            SetHitDamage(int32(GetHitDamage() * ai->GetWaveFactor(target)));
    }

    void Register() override
    {
        OnHit += SpellHitFn(spell_hov_ragnarok_wave::HandleHit);
    }
};
}

void AddSC_boss_god_king_skovald_dc()
{
    using namespace HallsOfValor;
    using namespace HallsOfValor::Skovald;

    RegisterHOVCreatureAI(npc_hov_king);
    RegisterHOVCreatureAI(npc_hov_honored_ancestor);
    RegisterHOVCreatureAI(npc_hov_aegis);
    RegisterHOVCreatureAI(boss_god_king_skovald_dc);
    RegisterSpellScript(spell_hov_ragnarok_wave);
}
