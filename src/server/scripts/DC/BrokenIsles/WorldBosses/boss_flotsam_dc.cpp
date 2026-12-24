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
 * Flotsam (99929), a sea giant on the coast of Highmountain. Journal encounter 1795, quest 43985.
 *
 * Ported from the LegionCore 7.3.5 scripts (zone_highmountain.cpp and world_boss_flotsam.cpp, TrinityCore based).
 *
 * He throws wreckage at players. The pieces stay where they land, and every fifty seconds he slams the ground so that
 * all of them burst: the more there are, the less room is left. Breaksam smashes a lane in front of him. Yaksam sprays
 * a narrow cone, and six seconds later three half-digested murlocs that drip with bile are on their feet.
 *
 *   boss_flotsam_dc                 99929
 *   npc_flotsam_jetsam_dc           110772
 *   npc_flotsam_marshstomper_dc     112128
 */

#include "CreatureScript.h"
#include "legion_world_bosses_dc.h"

using namespace DCLegionWB;

namespace
{
enum FlotsamSpells
{
    SPELL_JETSAM                = 220295,
    SPELL_JETSAM_HIT            = 220354,
    SPELL_JETSAM_MARK           = 223357,
    SPELL_GETSAM                = 220340,
    SPELL_GETSAM_HIT            = 220367,
    SPELL_BREAKSAM              = 223317,
    SPELL_YAKSAM                = 223373,
    SPELL_YAKSAM_MURLOC         = 223391,
    SPELL_OOZING_BILE           = 223355,
    SPELL_OOZING_BILE_HIT       = 223364
};

enum FlotsamEvents
{
    EVENT_JETSAM                = 1,
    EVENT_BREAKSAM,
    EVENT_YAKSAM,
    EVENT_MURLOCS,
    EVENT_GETSAM,
    EVENT_BILE
};

enum FlotsamTexts : uint8
{
    SAY_YAKSAM                  = 0,
    SAY_DEATH                   = 1
};

enum FlotsamActions
{
    ACTION_WARN                 = 1,
    ACTION_BREAK
};

constexpr float JetsamRadius = 4.0f;
constexpr float GetsamRadius = 5.0f;
constexpr Milliseconds JetsamTime = 90s;
constexpr Milliseconds GetsamCastTime = 2s;
constexpr uint32 MurlocsAtOnce = 3;
}

struct boss_flotsam_dc : public LegionBossAI
{
    boss_flotsam_dc(Creature* creature) : LegionBossAI(creature) { }

    void StartBoss() override
    {
        events.ScheduleEvent(EVENT_JETSAM, 8s, 9s);
        events.ScheduleEvent(EVENT_BREAKSAM, 16s, 19s);
        events.ScheduleEvent(EVENT_YAKSAM, 40s);
        events.ScheduleEvent(EVENT_GETSAM, 50s);
    }

    void EndFight(bool won) override
    {
        if (won)
            Talk(SAY_DEATH);
    }

    void RunEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_JETSAM:
                if (Player* player = PickFighter(me, 28.0f))
                {
                    Position const where = player->GetPosition();
                    if (Creature* piece = SummonHelper(me, NPC_FLOTSAM_JETSAM, where, JetsamTime))
                    {
                        MarkAt(me, where, JetsamRadius, 2500ms, SPELL_JETSAM_MARK);
                        DoCast(piece, SPELL_JETSAM);
                    }
                }
                events.ScheduleEvent(EVENT_JETSAM, 8s, 9s);
                break;
            case EVENT_BREAKSAM:
                if (Unit* victim = me->GetVictim())
                    aimed.Start(me, victim, SPELL_BREAKSAM);

                events.ScheduleEvent(EVENT_BREAKSAM, 16s, 19s);
                break;
            case EVENT_YAKSAM:
                Talk(SAY_YAKSAM);
                if (Player* player = PickFighter(me, 20.0f))
                    aimed.Start(me, player, SPELL_YAKSAM);

                events.ScheduleEvent(EVENT_YAKSAM, 40s);
                events.ScheduleEvent(EVENT_MURLOCS, 6s);
                break;
            case EVENT_MURLOCS:
                for (uint32 i = 0; i < MurlocsAtOnce; ++i)
                    SpitMurloc(GroundPoint(me, 10.0f + 2.0f * float(i), RandomAngle()));
                break;
            case EVENT_GETSAM:
                summons.DoAction(ACTION_WARN, EntryCheckPredicate(NPC_FLOTSAM_JETSAM));
                DoCastSelf(SPELL_GETSAM);
                events.ScheduleEvent(EVENT_GETSAM, 50s);
                break;
            default:
                break;
        }
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        if (spell->Id == SPELL_GETSAM)
            summons.DoAction(ACTION_BREAK, EntryCheckPredicate(NPC_FLOTSAM_JETSAM));
    }

private:
    void SpitMurloc(Position const& where)
    {
        CastAt(me, where, SPELL_YAKSAM_MURLOC);
        LaterInFight(me, 1s, [where](Creature* flotsam)
        {
            flotsam->SummonCreature(NPC_FLOTSAM_MURLOC, where, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10 * IN_MILLISECONDS);
        });
    }
};

// A piece of wreckage. The aura that Flotsam's throw leaves on it is its look.
struct npc_flotsam_jetsam_dc : public PropAI
{
    npc_flotsam_jetsam_dc(Creature* creature) : PropAI(creature) { }

    void SpellHit(Unit* /*caster*/, SpellInfo const* spell) override
    {
        if (spell->Id == SPELL_JETSAM)
            DoCastSelf(SPELL_JETSAM_HIT, true);
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_WARN)
            MarkAt(me, me->GetPosition(), GetsamRadius, GetsamCastTime, SPELL_JETSAM_MARK);
        else if (action == ACTION_BREAK)
        {
            DoCastSelf(SPELL_GETSAM_HIT, true);
            me->DespawnOrUnsummon(300ms);
        }
    }

    void UpdateAI(uint32 /*diff*/) override
    {
        Creature const* boss = BossOf(me);
        if (!boss || !boss->IsAlive() || !boss->IsInCombat())
            me->DespawnOrUnsummon();
    }
};

struct npc_flotsam_marshstomper_dc : public BossAddAI
{
    npc_flotsam_marshstomper_dc(Creature* creature) : BossAddAI(creature) { }

    void StartAdd(Creature* /*boss*/) override
    {
        DoCastSelf(SPELL_OOZING_BILE, true);
        events.ScheduleEvent(EVENT_BILE, 2s);
    }

    void RunEvent(uint32 eventId, Creature* /*boss*/) override
    {
        if (eventId != EVENT_BILE)
            return;

        CastAt(me, PointFrom(me->GetPosition(), frand(1.0f, 7.0f), RandomAngle()), SPELL_OOZING_BILE_HIT);
        events.ScheduleEvent(EVENT_BILE, 2s);
    }
};

void AddSC_boss_flotsam_dc()
{
    RegisterCreatureAI(boss_flotsam_dc);
    RegisterCreatureAI(npc_flotsam_jetsam_dc);
    RegisterCreatureAI(npc_flotsam_marshstomper_dc);
}
