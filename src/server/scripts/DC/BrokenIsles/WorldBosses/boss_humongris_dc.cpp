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
 * Humongris (108879), a giant of Val'sharah who has caught the wizard Padawsen and uses him as a weapon. Journal
 * encounter 1770, quest 42819.
 *
 * Ported from the LegionCore 7.3.5 scripts (zone_valsharah.cpp and world_boss_humongris.cpp, TrinityCore based).
 *
 * Fire Boom strikes one player and all near, Ice Fist the tank and all near, Earthshake Stomp everybody around. You Go
 * Bang! makes a bomb of a player: twelve seconds later it hits everybody within 25 yards of the player and leaves
 * them open to further blows. Make the Snow fills the field with blizzards.
 *
 *   boss_humongris_dc               108879
 *   npc_humongris_padawsen_dc       108880, he rides in the giant's fist (vehicle_template_accessory)
 *   spell_humongris_you_go_bang_dc  216822
 */

#include "CreatureScript.h"
#include "Vehicle.h"
#include "legion_world_bosses_dc.h"

using namespace DCLegionWB;

namespace
{
enum HumongrisSpells
{
    SPELL_FIRE_BOOM             = 216428,
    SPELL_EARTHSHAKE_STOMP      = 216430,
    SPELL_ICE_FIST              = 216432,
    SPELL_YOU_GO_BANG           = 216817,
    SPELL_CHARRED               = 227177,
    SPELL_MAKE_THE_SNOW         = 216467,
    SPELL_BLIZZARD              = 216471
};

enum HumongrisEvents
{
    EVENT_FIRE_BOOM             = 1,
    EVENT_EARTHSHAKE_STOMP,
    EVENT_ICE_FIST,
    EVENT_YOU_GO_BANG,
    EVENT_MAKE_THE_SNOW
};

// the same numbers for the giant and for Padawsen, who answers
enum HumongrisTexts : uint8
{
    SAY_FIRE                    = 0,
    SAY_SNOW                    = 1,
    SAY_ICE                     = 2
};

constexpr Milliseconds BlizzardPause = 400ms;
constexpr float BlizzardRange = 45.0f;
}

struct boss_humongris_dc : public LegionBossAI
{
    boss_humongris_dc(Creature* creature) : LegionBossAI(creature) { }

    void StartBoss() override
    {
        events.ScheduleEvent(EVENT_FIRE_BOOM, 15s, 16s);
        events.ScheduleEvent(EVENT_EARTHSHAKE_STOMP, 25s, 26s);
        events.ScheduleEvent(EVENT_ICE_FIST, 28s, 30s);
        events.ScheduleEvent(EVENT_YOU_GO_BANG, 33s, 35s);
        events.ScheduleEvent(EVENT_MAKE_THE_SNOW, 37s, 38s);
    }

    void RunEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_FIRE_BOOM:
                if (Player* player = PickFighter(me, 60.0f))
                {
                    Shout(SAY_FIRE);
                    DoCast(player, SPELL_FIRE_BOOM);
                }
                events.ScheduleEvent(EVENT_FIRE_BOOM, 15s);
                break;
            case EVENT_EARTHSHAKE_STOMP:
                DoCastSelf(SPELL_EARTHSHAKE_STOMP);
                events.ScheduleEvent(EVENT_EARTHSHAKE_STOMP, 25s);
                break;
            case EVENT_ICE_FIST:
                Shout(SAY_ICE);
                DoCastVictim(SPELL_ICE_FIST);
                events.ScheduleEvent(EVENT_ICE_FIST, 28s, 30s);
                break;
            case EVENT_YOU_GO_BANG:
                if (Player* player = PickFighter(me, 40.0f))
                    DoCast(player, SPELL_YOU_GO_BANG, true);

                events.ScheduleEvent(EVENT_YOU_GO_BANG, 24s, 26s);
                break;
            case EVENT_MAKE_THE_SNOW:
                Shout(SAY_SNOW);
                DoCastSelf(SPELL_MAKE_THE_SNOW);
                events.ScheduleEvent(EVENT_MAKE_THE_SNOW, 34s, 36s);
                break;
            default:
                break;
        }
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        if (spell->Id != SPELL_MAKE_THE_SNOW)
            return;

        Pulse(me, BlizzardPause, [](Unit* humongris)
        {
            if (!humongris->IsAlive() || !humongris->IsInCombat() ||
                !humongris->FindCurrentSpellBySpellId(SPELL_MAKE_THE_SNOW))
                return false;

            CastAt(humongris, GroundPoint(humongris, frand(8.0f, BlizzardRange), RandomAngle()), SPELL_BLIZZARD);
            return true;
        });
    }

private:
    void Shout(uint8 group)
    {
        Talk(group);
        Vehicle const* fist = me->GetVehicleKit();
        if (Unit* passenger = fist ? fist->GetPassenger(0) : nullptr)
            if (passenger->IsCreature() && passenger->GetEntry() == NPC_PADAWSEN)
                passenger->ToCreature()->AI()->Talk(group);
    }
};

struct npc_humongris_padawsen_dc : public PropAI
{
    npc_humongris_padawsen_dc(Creature* creature) : PropAI(creature) { }
};

// 216822 - leaves everybody it strikes open to further blows. On a bot, which stays where it is, it does not add up.
class spell_humongris_you_go_bang_dc : public SpellScript
{
    PrepareSpellScript(spell_humongris_you_go_bang_dc);

    bool Validate(SpellInfo const* /*spell*/) override
    {
        return ValidateSpellInfo({ SPELL_CHARRED });
    }

    void Char()
    {
        Unit* target = GetHitUnit();
        if (target && target->IsAlive() && !(IsBot(target) && target->HasAura(SPELL_CHARRED)))
            GetCaster()->CastSpell(target, SPELL_CHARRED, true);
    }

    void Register() override
    {
        AfterHit += SpellHitFn(spell_humongris_you_go_bang_dc::Char);
    }
};

void AddSC_boss_humongris_dc()
{
    RegisterCreatureAI(boss_humongris_dc);
    RegisterCreatureAI(npc_humongris_padawsen_dc);
    RegisterSpellScript(spell_humongris_you_go_bang_dc);
}
