/*
 * The Brawler's Guild in Brawl'gar Arena (map 1043): what the fighters have in common.
 *
 *   BrawlerAI     opponents and their helpers
 *   HazardAI      fires, twisters, mines and orbs
 *   npc_dc_brawl_helper       creatures that only strike: 67595 Blat, 68383 Earthliving Sprout, 68268 Izu's Raven,
 *                             69079 Spirit Wolf, 67664 Unstable Ghost
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8 (GPL-2.0-or-later, see brawlers_guild.h).
 */

#include "brawlers_guild.h"
#include "../pandaria_script_helpers.h"
#include "MotionMaster.h"
#include "Player.h"
#include "Random.h"
#include "ScriptMgr.h"
#include "SharedDefines.h"
#include "Spell.h"
#include "SpellDefines.h"
#include "SpellInfo.h"
#include "TemporarySummon.h"
#include <algorithm>
#include <cmath>
#include <list>

namespace DCPandaria::BrawlersGuild
{
namespace
{
// The floor of the ring; it ends half a yard to two yards further out
constexpr float FloorMinX = 2012.5f;
constexpr float FloorMaxX = 2050.5f;
constexpr float FloorMinY = -4773.0f;
constexpr float FloorMaxY = -4733.0f;

// Around it runs a ditch, two to five yards deep
constexpr float DitchDepth = 1.5f;

constexpr uint8 TextStart = 0;
constexpr uint8 TextDeath = 1;
}

bool IsOnFloor(Position const& position, float margin)
{
    return position.GetPositionX() > FloorMinX - margin && position.GetPositionX() < FloorMaxX + margin
        && position.GetPositionY() > FloorMinY - margin && position.GetPositionY() < FloorMaxY + margin;
}

bool IsInDitch(Position const& position)
{
    return position.GetPositionZ() < ArenaCenter.GetPositionZ() - DitchDepth;
}

Position ClampToFloor(float x, float y)
{
    return { std::clamp(x, FloorMinX, FloorMaxX), std::clamp(y, FloorMinY, FloorMaxY), ArenaCenter.GetPositionZ() };
}

Position GetRandomPoint()
{
    return { frand(FloorMinX + 1.0f, FloorMaxX - 1.0f), frand(FloorMinY + 1.0f, FloorMaxY - 1.0f),
        ArenaCenter.GetPositionZ() };
}

Position GetPointAround(Position const& center, float angle, float distance)
{
    return ClampToFloor(center.GetPositionX() + distance * std::cos(angle),
        center.GetPositionY() + distance * std::sin(angle));
}

Position GetRandomPointNear(Position const& center, float minDistance, float maxDistance)
{
    return GetPointAround(center, frand(0.0f, 2.0f * float(M_PI)), frand(minDistance, maxDistance));
}

Position GetWallPoint(Position const& from, float angle)
{
    float const dirX = std::cos(angle);
    float const dirY = std::sin(angle);
    float distance = 100.0f;
    if (std::fabs(dirX) > 0.001f)
        distance = std::min(distance, ((dirX > 0.0f ? FloorMaxX : FloorMinX) - from.GetPositionX()) / dirX);

    if (std::fabs(dirY) > 0.001f)
        distance = std::min(distance, ((dirY > 0.0f ? FloorMaxY : FloorMinY) - from.GetPositionY()) / dirY);

    return GetPointAround(from, angle, std::max(distance, 0.0f));
}

Creature* GetSummonerOf(Creature const* creature)
{
    TempSummon const* summon = creature->ToTempSummon();
    return summon ? creature->GetMap()->GetCreature(summon->GetSummonerGUID()) : nullptr;
}

BrawlerAI::BrawlerAI(Creature* creature, bool isHelper) : ScriptedAI(creature), _isHelper(isHelper)
{
    me->SetReactState(REACT_PASSIVE);
    me->SetImmuneToAll(true);
    me->SetRegeneratingHealth(false);

    // Nobody sends an opponent away or takes them over. Stuns, roots, silences, snares and interrupts work.
    for (Mechanics mechanic : { MECHANIC_CHARM, MECHANIC_DISORIENTED, MECHANIC_FEAR, MECHANIC_SLEEP, MECHANIC_KNOCKOUT,
        MECHANIC_POLYMORPH, MECHANIC_BANISH, MECHANIC_SHACKLE, MECHANIC_TURN, MECHANIC_HORROR })
        me->ApplySpellImmune(0, IMMUNITY_MECHANIC, mechanic, true);

    // Nor does anybody push them into the ditch
    me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_KNOCK_BACK, true);
    me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_KNOCK_BACK_DEST, true);

    scheduler.SetValidator([this] { return _hold == 0ms && !me->HasUnitState(UNIT_STATE_CASTING); });
}

Player* BrawlerAI::GetFighter() const
{
    return BrawlArena::Instance().GetFighter(me);
}

Creature* BrawlerAI::Summon(uint32 entry, Position const& position, Milliseconds duration)
{
    return BrawlArena::Instance().Summon(me, entry, position, duration);
}

void BrawlerAI::DoAction(int32 action)
{
    if (action == ACTION_START_FIGHT)
    {
        Player* fighter = GetFighter();
        if (_isFighting || !fighter || !me->IsAlive())
            return;

        _isFighting = true;
        me->SetImmuneToAll(false);
        me->SetReactState(REACT_AGGRESSIVE);
        AttackStart(fighter);
        if (!_isHelper)
            SayIfText(me, TextStart, fighter);

        FightStarted();
    }
    else if (action == ACTION_STOP_FIGHT)
    {
        _isFighting = false;
        scheduler.CancelAll();
        background.CancelAll();
        me->SetReactState(REACT_PASSIVE);
        me->CombatStop(true);
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MoveIdle();
        me->StopMoving();
        me->SetImmuneToAll(true);
    }
}

void BrawlerAI::AttackStart(Unit* target)
{
    if (_isFighting)
        ScriptedAI::AttackStart(target);
}

bool BrawlerAI::CanAIAttack(Unit const* target) const
{
    Player const* fighter = GetFighter();
    return fighter && target->GetCharmerOrOwnerPlayerOrPlayerItself() == fighter;
}

void BrawlerAI::DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/)
{
    if (attacker && attacker != me && !CanAIAttack(attacker))
        damage = 0;
}

void BrawlerAI::JustDied(Unit* /*killer*/)
{
    scheduler.CancelAll();
    background.CancelAll();
    if (_isHelper)
        me->DespawnOrUnsummon(3s);
    else
        SayIfText(me, TextDeath);

    BrawlArena::Instance().CreatureDied(me);
}

bool BrawlerAI::IsChanneling(uint32 spellId) const
{
    Spell const* spell = me->GetCurrentSpell(CURRENT_CHANNELED_SPELL);
    return spell && spell->GetSpellInfo()->Id == spellId && spell->getState() == SPELL_STATE_CASTING;
}

uint32 BrawlerAI::CountAlive(uint32 entry) const
{
    std::list<Creature*> creatures;
    me->GetCreatureListWithEntryInGrid(creatures, entry, 100.0f);
    return uint32(std::count_if(creatures.begin(), creatures.end(),
        [](Creature const* creature) { return creature->IsAlive(); }));
}

void BrawlerAI::ScheduleSpell(uint32 spellId, SpellTarget target, Milliseconds firstMin, Milliseconds firstMax,
    Milliseconds nextMin, Milliseconds nextMax, int32 basePoints)
{
    scheduler.Schedule(firstMin, firstMax, [this, spellId, target, nextMin, nextMax, basePoints](TaskContext context)
    {
        Unit* unit = target == SpellTarget::Self ? static_cast<Unit*>(me) : GetFighter();
        CustomSpellValues values;
        if (basePoints)
            values.AddSpellMod(SPELLVALUE_BASE_POINT0, basePoints);

        if (unit && me->CastCustomSpell(spellId, values, unit, TRIGGERED_NONE) == SPELL_CAST_OK)
            context.Repeat(nextMin, nextMax);
        else
            context.Repeat(1s);
    });
}

void BrawlerAI::HoldStill(Milliseconds duration)
{
    HoldStillUntilReleased();
    _hold = duration;
}

void BrawlerAI::HoldStillUntilReleased()
{
    _hold = Milliseconds::max();
    me->SetReactState(REACT_PASSIVE);
    me->AttackStop();
    me->GetMotionMaster()->Clear();
    me->GetMotionMaster()->MoveIdle();
    me->StopMoving();
    if (Player* fighter = GetFighter())
        me->SetFacingToObject(fighter);
}

void BrawlerAI::Release()
{
    _hold = 0ms;
    if (!_isFighting)
        return;

    me->SetReactState(REACT_AGGRESSIVE);
    if (Player* fighter = GetFighter())
        AttackStart(fighter);
}

void BrawlerAI::SetStationary()
{
    me->SetCombatMovement(false);
    me->ApplySpellImmune(0, IMMUNITY_MECHANIC, MECHANIC_GRIP, true);
}

void BrawlerAI::UpdateAI(uint32 diff)
{
    Milliseconds const elapsed = Milliseconds(diff);
    Player* fighter = GetFighter();
    if (!fighter || !fighter->IsAlive())
        return;

    if (!_isFighting)
    {
        if (!_isHelper)
            return;

        _startsIn -= elapsed;
        if (_startsIn > 0ms)
            return;

        DoAction(ACTION_START_FIGHT);
    }

    background.Update(diff);

    if (_hold > 0ms && _hold != Milliseconds::max())
    {
        _hold -= elapsed;
        if (_hold <= 0ms)
            Release();
    }

    // Somebody who hides is attacked again as soon as they are seen. While the fighter stands still nobody is attacked.
    if (!UpdateVictim() && _hold == 0ms)
    {
        if (me->IsValidAttackTarget(fighter))
            AttackStart(fighter);

        if (!me->GetVictim())
            return;
    }

    scheduler.Update(diff, [this]
    {
        if (_hasMelee)
            DoMeleeAttackIfReady();
    });
}

HazardAI::HazardAI(Creature* creature, float reach) : ScriptedAI(creature), _reach(reach)
{
    me->SetReactState(REACT_PASSIVE);
    me->SetUnitFlag(UnitFlags(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE));
}

Player* HazardAI::GetFighter() const
{
    return BrawlArena::Instance().GetFighter(me);
}

void HazardAI::UpdateAI(uint32 diff)
{
    Player* fighter = GetFighter();
    if (!fighter || !fighter->IsAlive())
        return;

    scheduler.Update(diff);
    _rest -= Milliseconds(diff);
    if (_rest > 0ms)
        return;

    _rest = 0ms;
    if (me->GetExactDist2d(fighter) <= _reach)
        Touched(fighter);
}

struct npc_dc_brawl_helper : public BrawlerAI
{
    npc_dc_brawl_helper(Creature* creature) : BrawlerAI(creature, true) { }
};
}

void AddSC_dc_brawlers_guild_ai()
{
    using namespace DCPandaria::BrawlersGuild;

    RegisterCreatureAI(npc_dc_brawl_helper);
}
