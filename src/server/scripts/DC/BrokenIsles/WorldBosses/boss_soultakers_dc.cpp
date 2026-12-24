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
 * The Soultakers, three kvaldir in a tomb under Stormheim: Captain Hring (106981), Reaver Jdorn (106982) and
 * Soultrapper Mevra (106984). Journal encounter 1756, quest 42269.
 *
 * Ported from the LegionCore 7.3.5 scripts (zone_stormheim.cpp and world_boss_soultakers.cpp, TrinityCore based).
 *
 * The three share their health and die together. Hring is the boss: he stands in the world, carries the loot, and
 * brings the other two when nobody fights. What strikes them strikes him. Every ninety seconds each of the three does
 * more, one after the other (in Legion at 100 energy): Hring calls his crew and shatters it, Jdorn charges three
 * times, Mevra opens rifts under everybody.
 *
 *   boss_captain_hring_dc           106981
 *   npc_reaver_jdorn_dc             106982
 *   npc_soultrapper_mevra_dc        106984
 *   npc_cursed_crewman_dc           107569
 */

#include "CreatureScript.h"
#include "legion_world_bosses_dc.h"

using namespace DCLegionWB;

namespace
{
enum SoultakersSpells
{
    // Hring
    SPELL_TENTACLE_BASH         = 213420,
    SPELL_CURSED_CREW           = 213522,
    SPELL_SHATTER_CREWMEN       = 213532,
    SPELL_SHATTER_CREWMEN_BURST = 213533,

    // Jdorn
    SPELL_MARAUDING_MISTS       = 213665,
    SPELL_SCUTTLE               = 213588,
    SPELL_SCUTTLE_MARK          = 213584,
    SPELL_SCUTTLE_HIT           = 213590,

    // Mevra
    SPELL_TELEPORT              = 215681,
    SPELL_EXPEL_SOUL            = 213625,
    SPELL_SOUL_REND             = 213606,
    SPELL_SOUL_REND_RIFT        = 213609,
    SPELL_SOUL_REND_HIT         = 213611
};

enum SoultakersEvents
{
    EVENT_TENTACLE_BASH         = 1,
    EVENT_CURSED_CREW,
    EVENT_SHATTER_CREWMEN,
    EVENT_JOIN,

    EVENT_MARAUDING_MISTS,
    EVENT_SCUTTLE,
    EVENT_SCUTTLE_NEXT,

    EVENT_TELEPORT,
    EVENT_SOUL_REND
};

enum SoultakersActions
{
    ACTION_SHATTER              = 1
};

constexpr float FightRange = 100.0f;
constexpr Milliseconds SpecialPause = 90s;

constexpr std::size_t CrewAtLeast = 3;
constexpr std::size_t CrewAtMost = 6;
constexpr std::size_t PlayersPerCrewman = 5;
constexpr float CrewDistance = 7.0f;

constexpr Milliseconds BotConfusedTime = 2s;        // a bot does not walk out of the mist
constexpr uint32 Charges = 3;
constexpr float ChargeHalfWidth = 4.0f;
constexpr float ChargeSpeed = 42.0f;                // yards in a second

constexpr uint32 RiftWaves = 3;
constexpr Milliseconds RiftPause = 3s;
constexpr Milliseconds RiftTime = 2s;
constexpr float RiftRadius = 4.0f;

Position const JdornPosition = { 4890.91f, 506.20f, -48.90f, 0.441f };
Position const MevraPosition = { 4878.42f, 520.09f, -48.90f, 1.413f };

std::array<Position, 6> const TeleportPositions =
{{
    { 4930.69f, 489.92f, -53.34f, 2.71f },
    { 4904.75f, 471.04f, -53.34f, 2.21f },
    { 4863.42f, 449.40f, -53.34f, 1.36f },
    { 4840.75f, 476.77f, -53.34f, 0.60f },
    { 4820.06f, 510.35f, -53.34f, 0.11f },
    { 4878.81f, 524.31f, -48.90f, 4.52f }
}};
}

struct boss_captain_hring_dc : public LegionBossAI
{
    boss_captain_hring_dc(Creature* creature) : LegionBossAI(creature) { }

    void StartBoss() override
    {
        events.ScheduleEvent(EVENT_JOIN, 1s);
        events.ScheduleEvent(EVENT_TENTACLE_BASH, 13s, 16s);
        events.ScheduleEvent(EVENT_CURSED_CREW, 40s);
    }

    void ResetBoss() override
    {
        _isAlone = true;
    }

    void UpdateIdle(uint32 /*diff*/) override
    {
        if (!_isAlone || !me->IsAlive() || me->IsInEvadeMode())
            return;

        _isAlone = false;
        me->SummonCreature(NPC_REAVER_JDORN, JdornPosition, TEMPSUMMON_CORPSE_TIMED_DESPAWN, MINUTE * IN_MILLISECONDS);
        me->SummonCreature(NPC_SOULTRAPPER_MEVRA, MevraPosition, TEMPSUMMON_CORPSE_TIMED_DESPAWN,
            MINUTE * IN_MILLISECONDS);
    }

    void EndFight(bool won) override
    {
        if (!won)
            return;

        for (Creature* brother : Others())
        {
            summons.Despawn(brother);               // so that the body stays for a while
            brother->KillSelf();
        }
    }

    void RunEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_JOIN:
                // whoever fights one of the three fights them all
                for (Creature* other : Others())
                    for (ThreatReference const* threat : other->GetThreatMgr().GetUnsortedThreatList())
                        if (!me->IsInCombatWith(threat->GetVictim()))
                            me->GetThreatMgr().AddThreat(threat->GetVictim(), 0.0f);

                events.ScheduleEvent(EVENT_JOIN, 1s);
                break;
            case EVENT_TENTACLE_BASH:
                if (Unit* victim = me->GetVictim())
                    aimed.Start(me, victim, SPELL_TENTACLE_BASH);

                events.ScheduleEvent(EVENT_TENTACLE_BASH, 15s, 17s);
                break;
            case EVENT_CURSED_CREW:
                DoCastSelf(SPELL_CURSED_CREW);
                events.ScheduleEvent(EVENT_SHATTER_CREWMEN, 6s);
                events.ScheduleEvent(EVENT_CURSED_CREW, SpecialPause);
                break;
            case EVENT_SHATTER_CREWMEN:
                DoCastSelf(SPELL_SHATTER_CREWMEN);
                break;
            default:
                break;
        }
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        if (spell->Id == SPELL_CURSED_CREW)
            CallCrew();
        else if (spell->Id == SPELL_SHATTER_CREWMEN)
            summons.DoAction(ACTION_SHATTER, EntryCheckPredicate(NPC_CURSED_CREWMAN));
    }

    // A blow at one of the others, as if it had struck him; without the threat, for they have tanks of their own.
    void TakeShare(Unit* attacker, uint32 damage)
    {
        if (!me->IsAlive())
            return;

        DamageTaken(attacker, damage, DIRECT_DAMAGE, SPELL_SCHOOL_MASK_NORMAL);
        if (damage >= me->GetHealth())
        {
            Unit::Kill(attacker, me);
            return;
        }

        me->LowerPlayerDamageReq(damage);
        me->ModifyHealth(-int32(damage));
    }

private:
    std::vector<Creature*> Others()
    {
        std::vector<Creature*> others;
        for (ObjectGuid const& guid : summons)
            if (Creature* summon = ObjectAccessor::GetCreature(*me, guid))
                if (summon->GetEntry() == NPC_REAVER_JDORN || summon->GetEntry() == NPC_SOULTRAPPER_MEVRA)
                    others.push_back(summon);

        return others;
    }

    void CallCrew()
    {
        std::size_t const fighters = FightersNear(me, me, FightRange).size();
        std::size_t const crew = std::clamp(fighters / PlayersPerCrewman, CrewAtLeast, CrewAtMost);
        float const first = RandomAngle();
        for (std::size_t i = 0; i < crew; ++i)
            me->SummonCreature(NPC_CURSED_CREWMAN,
                GroundPoint(me, CrewDistance, first + 2.0f * float(M_PI) * float(i) / float(crew)),
                TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5 * IN_MILLISECONDS);
    }

    bool _isAlone = true;
};

// Jdorn and Mevra. They wait at their places, fight as long as Hring fights, and have his health.
class SoultakerAI : public ScriptedAI
{
public:
    explicit SoultakerAI(Creature* creature) : ScriptedAI(creature) { }

    virtual void StartFight() { }
    virtual void RunEvent(uint32 eventId, Creature* hring) = 0;

    void MoveInLineOfSight(Unit* /*who*/) override { }

    bool CanAIAttack(Unit const* target) const override
    {
        Creature const* hring = BossOf(me);
        if (!hring || hring == me || hring->GetExactDist2d(target) > FightRange)
            return false;

        return !hring->IsInCombat() || Fights(target, hring);
    }

    void JustEngagedWith(Unit* who) override
    {
        me->SetFaction(FACTION_MONSTER);
        if (Creature* hring = BossOf(me); hring && hring != me && !hring->IsInCombat())
            hring->AI()->AttackStart(who);

        if (!_hasStarted)
            StartFight();

        _hasStarted = true;                         // again after a victim has died: the timers go on
    }

    // Hring takes them away and brings them anew when his fight is over.
    void EnterEvadeMode(EvadeReason /*why*/) override
    {
        FindVictim();
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*mask*/) override
    {
        if (Creature* hring = BossOf(me); hring && hring != me)
            CAST_AI(boss_captain_hring_dc, hring->AI())->TakeShare(attacker, damage);

        // he may have died of it, and this one with him; otherwise nobody dies before him
        damage = me->IsAlive() ? std::min(damage, me->GetHealth() - 1) : 0;
    }

    void UpdateAI(uint32 diff) override
    {
        Creature* hring = BossOf(me);
        if (!hring || hring == me || !hring->IsAlive())
        {
            me->DespawnOrUnsummon();
            return;
        }

        if (!hring->IsInCombat() || !me->IsAlive())
            return;

        _shareIn -= int32(diff);
        if (_shareIn <= 0)
        {
            _shareIn = ShareInterval;
            me->SetHealth(std::max<uint32>(1, uint32(me->GetMaxHealth() * double(hring->GetHealthPct()) / 100.0)));
        }

        events.Update(diff);
        if (!me->IsInCombat() && !FindVictim())
            return;

        if (!UpdateVictim() || me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            RunEvent(eventId, hring);
            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

protected:
    EventMap events;

private:
    static constexpr int32 ShareInterval = 500;

    bool FindVictim()
    {
        Creature* hring = BossOf(me);
        Player* player = hring && hring != me && hring->IsAlive() ? PickFighter(hring, FightRange) : nullptr;
        if (!player || !me->IsAlive())
            return false;

        AttackStart(player);
        return true;
    }

    int32 _shareIn = 0;
    bool _hasStarted = false;
};

struct npc_reaver_jdorn_dc : public SoultakerAI
{
    npc_reaver_jdorn_dc(Creature* creature) : SoultakerAI(creature) { }

    void StartFight() override
    {
        events.ScheduleEvent(EVENT_MARAUDING_MISTS, 13s, 16s);
        events.ScheduleEvent(EVENT_SCUTTLE, 70s);
    }

    void RunEvent(uint32 eventId, Creature* hring) override
    {
        switch (eventId)
        {
            case EVENT_MARAUDING_MISTS:
                DoCastSelf(SPELL_MARAUDING_MISTS);
                events.ScheduleEvent(EVENT_MARAUDING_MISTS, 15s, 17s);
                break;
            case EVENT_SCUTTLE:
                _charges = Charges;
                events.ScheduleEvent(EVENT_SCUTTLE, SpecialPause);
                [[fallthrough]];
            case EVENT_SCUTTLE_NEXT:
                if (Player* player = PickFighter(hring, FightRange))
                {
                    DoCast(player, SPELL_SCUTTLE_MARK, true);
                    DoCast(player, SPELL_SCUTTLE);
                }
                if (--_charges > 0)
                    events.ScheduleEvent(EVENT_SCUTTLE_NEXT, 5s);
                break;
            default:
                break;
        }
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spell) override
    {
        if (spell->Id == SPELL_SCUTTLE)
            Charge(target);
        else if (spell->Id == SPELL_MARAUDING_MISTS && IsBot(target))
            if (Aura* mists = target->GetAura(SPELL_MARAUDING_MISTS))
                mists->SetDuration(int32(BotConfusedTime.count()));
    }

private:
    // He runs through to the player and knocks down everybody on the way.
    void Charge(Unit* target)
    {
        Creature* hring = BossOf(me);
        if (!hring)
            return;

        Position const from = me->GetPosition();
        float const angle = me->GetAngle(target);
        float const length = me->GetExactDist2d(target) + ChargeHalfWidth;
        for (Player* player : FightersNear(me, hring, length))
            if (IsInLane(from, angle, player->GetPosition(), length, ChargeHalfWidth))
                DoCast(player, SPELL_SCUTTLE_HIT, true);

        me->GetMotionMaster()->MoveCharge(target->GetPositionX(), target->GetPositionY(), target->GetPositionZ(),
            ChargeSpeed);
    }

    uint32 _charges = 0;
};

// She never comes close: she jumps from place to place in the hall and burns the soul out of one player after another.
struct npc_soultrapper_mevra_dc : public SoultakerAI
{
    npc_soultrapper_mevra_dc(Creature* creature) : SoultakerAI(creature)
    {
        me->SetCombatMovement(false);
    }

    void StartFight() override
    {
        events.ScheduleEvent(EVENT_TELEPORT, 1s);
        events.ScheduleEvent(EVENT_SOUL_REND, 100s);
    }

    void RunEvent(uint32 eventId, Creature* hring) override
    {
        switch (eventId)
        {
            case EVENT_TELEPORT:
            {
                Position where = Acore::Containers::SelectRandomContainerElement(TeleportPositions);
                me->NearTeleportTo(where);
                DoCastSelf(SPELL_TELEPORT, true);
                if (Player* player = PickFighter(hring, FightRange))
                    DoCast(player, SPELL_EXPEL_SOUL);

                events.ScheduleEvent(EVENT_TELEPORT, 8500ms);
                break;
            }
            case EVENT_SOUL_REND:
                DoCastSelf(SPELL_SOUL_REND);
                events.ScheduleEvent(EVENT_SOUL_REND, SpecialPause);
                break;
            default:
                break;
        }
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        if (spell->Id != SPELL_SOUL_REND)
            return;

        for (uint32 i = 0; i < RiftWaves; ++i)
            LaterInFight(me, 1ms + i * RiftPause, [](Creature* mevra)
            {
                Creature* hring = BossOf(mevra);
                if (!hring || !mevra->FindCurrentSpellBySpellId(SPELL_SOUL_REND))
                    return;

                for (Player* player : FightersNear(hring, hring, FightRange))
                    StrikeAt(hring, player->GetPosition(), RiftRadius, RiftTime, SPELL_SOUL_REND_RIFT,
                        SPELL_SOUL_REND_HIT);
            });
    }
};

struct npc_cursed_crewman_dc : public BossAddAI
{
    npc_cursed_crewman_dc(Creature* creature) : BossAddAI(creature) { }

    void DoAction(int32 action) override
    {
        if (action != ACTION_SHATTER || !me->IsAlive())
            return;

        DoCastSelf(SPELL_SHATTER_CREWMEN_BURST, true);
        me->SetReactState(REACT_PASSIVE);
        me->DespawnOrUnsummon(500ms);
    }
};

void AddSC_boss_soultakers_dc()
{
    RegisterCreatureAI(boss_captain_hring_dc);
    RegisterCreatureAI(npc_reaver_jdorn_dc);
    RegisterCreatureAI(npc_soultrapper_mevra_dc);
    RegisterCreatureAI(npc_cursed_crewman_dc);
}
