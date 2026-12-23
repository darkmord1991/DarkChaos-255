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
 * Throne of Thunder (map 1098): the enemies between the bosses, from the entrance to Ji-Kun.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/ThroneOfThunder/throne_of_thunder.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   npc_tot_trash                      creatures 69390, 69455, 70230, 70341, 70308, 69909, 69910, 69899, 69906, 69905,
 *                                      69916, 70060, 70557, 69927, 69351, 70587, 70153, 70594, 68222, 70294
 *   npc_tot_spear_shaper               creature 69388
 *   npc_tot_storm_caller               creatures 70236, 70491
 *   npc_tot_focused_lightning          creature 70174
 *   npc_tot_ancient_python             creature 70448
 *   npc_tot_spirit_flayer              creature 70246
 *   npc_tot_drazkil                    creature 70445
 *   npc_tot_zandalari_warlord          creature 69911
 *   npc_tot_garajal_on_the_way         creature 70056
 *   npc_tot_cavern_burrower            creature 70589
 *   npc_tot_cave_mushroom              creature 70545
 *   npc_tot_eternal_guardian           creature 70586
 *   npc_tot_corpse_spider              creature 68248
 *   npc_tot_corpse_spider_web          creature 68249
 *   npc_tot_gastropod                  creature 68220
 *   npc_tot_choking_gas                creature 70306
 *   spell_tot_flame_chanter            spells 138607, 138652
 *   spell_tot_judgment_of_the_loa      spell 139223
 *   spell_tot_not_the_victim           spells 140629, 140682
 *   spell_tot_siphon_life              spell 140630
 *   spell_tot_luciferase               spell 134470
 *   spell_tot_cocoon                   spell 112844
 *   spell_tot_devoured                 spell 134415
 *   spell_tot_spare_bots               spells 136989, 139211, 140598
 *   spell_tot_keep_bots_standing       spells 134856, 137079 and 137122 (Kazra'jin's landing)
 *
 * Most of them only cast this and that from time to time; what and when lies in a table. Some of them open the way: the
 * storm caller behind the entrance (door to Jin'rokh), Draz'kil (Horridon), the groups before the council with
 * Gara'jal's shadows and their warlord (both doors to the council) and the three eternal guardians (Megaera).
 *
 * DC deltas vs LoA:
 *   * The first storm caller keeps his entry when he goes mad; LoA changed it for his name only. His Storm Energy does
 *     nothing: what it casts on players (139322) is not in the data.
 *   * The dark winds on the ghosts' bridge were a movement force, which this client does not have. The instance script
 *     brings back who falls.
 *   * Spirit flayers hurt who walks through their light, but throw nobody off the bridge.
 *   * The lightning on the way to Jin'rokh gives up after 30 seconds.
 *   * Nothing knocks bots around, and what they do not step out of takes a small part of their health. A gastropod
 *     kills a player it devours; a bot loses a part of its health.
 *   * The bells ring by themselves when their guardian has fallen.
 */

#include "Containers.h"
#include "Creature.h"
#include "EventMap.h"
#include "GameObject.h"
#include "InstanceScript.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "TemporarySummon.h"
#include "../pandaria_script_helpers.h"
#include "throne_of_thunder_dc.h"
#include <list>
#include <vector>

using namespace ThroneOfThunder;
using namespace DCPandariaToT;

namespace
{
enum TrashSpells
{
    // Entrance
    SPELL_BERSERKING                = 137096,
    SPELL_THROW_SPEAR               = 136986,
    SPELL_SPEAR_PULSE               = 137058,
    SPELL_SPEAR_DISARM              = 137066,
    SPELL_RETRIEVE_SPEAR            = 137072,
    SPELL_SPEAR_SPIN                = 137077,
    SPELL_STORM_WEAPON              = 139319,
    SPELL_STORM_WEAPON_2            = 139218,
    SPELL_FROSTBOLT                 = 136952,
    SPELL_SUMMON_LIGHTNING          = 139206,
    SPELL_LIGHTNING_DAMAGE          = 139210,
    SPELL_LIGHTNING_DETONATION      = 139211,
    SPELL_WOUNDING_STRIKE           = 140049,

    // The ghosts' bridge
    SPELL_STEALTH                   = 132243,
    SPELL_ANCIENT_VENOM             = 139888,
    SPELL_TORMENT                   = 139550,
    SPELL_CRUSH_ARMOR               = 33661,
    SPELL_SPIRITFIRE_BEAM           = 139895,
    SPELL_SPIRIT_LANTERN            = 139364,
    SPELL_SPIRIT_LIGHT              = 139461,       // its effect 1
    SPELL_STORMCLOUD                = 139900,
    SPELL_CHAIN_LIGHTNING           = 139903,

    // Before the council
    SPELL_CALL_FLAMES               = 138607,
    SPELL_ERUPTION                  = 138652,
    SPELL_ERUPTION_DAMAGE           = 138658,
    SPELL_FIERY_CORE                = 138610,
    SPELL_MOLTEN_BARRAGE            = 138651,
    SPELL_FROST_BULWARK             = 138668,
    SPELL_GLACIAL_FREEZE_TOTEM      = 138690,
    SPELL_CONJURE_ELEMENTAL_RIGHT   = 140634,
    SPELL_CONJURE_ELEMENTAL_LEFT    = 140635,
    SPELL_SAND_BOLT                 = 138739,
    SPELL_CHOKING_SANDS             = 138742,
    SPELL_LIGHT_OF_THE_LOA          = 139228,
    SPELL_BLOODLETTING              = 138693,
    SPELL_BERSERKER_FRENZY          = 138427,
    SPELL_ZANDALARI_WARCRY          = 134856,
    SPELL_CLEAVE                    = 140414,
    SPELL_STRENGTH_OF_THE_LOA       = 140422,
    SPELL_SHADOW_BOLT               = 138966,
    SPELL_SHADOWY_MINION            = 138719,
    SPELL_VISIONS_OF_DEMISE         = 140115,
    SPELL_VISIONS_OF_GRANDEUR       = 139205,
    SPELL_MARK_OF_THE_PROPHET       = 140400,
    SPELL_SEAL_OF_THE_LOA           = 139212,
    SPELL_MARK_OF_THE_LOA           = 139213,
    SPELL_JUDGMENT_OF_THE_LOA       = 139223,

    // Caves
    SPELL_SLASHING_TALONS           = 136753,
    SPELL_SONIC_SCREECH             = 136751,
    SPELL_SHALE_SHARDS              = 140616,
    SPELL_FUNGI_SPORES              = 140620,
    SPELL_GROW                      = 140626,
    SPELL_CHOKING_MISTS             = 140682,
    SPELL_CORROSIVE_BREATH          = 140684,
    SPELL_SONIC_CALL                = 140600,
    SPELL_CRYSTAL_BARBS             = 140619,
    SPELL_CRUSH_ARMOR_BURROWER      = 140618,
    SPELL_FUNGAL_EXPLOSION          = 140598,
    SPELL_ETERNAL_PRISON            = 140629,
    SPELL_SIPHON_LIFE               = 140630,
    SPELL_LIGHTNING_NOVA            = 140628,

    // Before Ji-Kun
    SPELL_WEB_SPRAY                 = 139498,
    SPELL_COCOON                    = 112844,
    SPELL_LUCIFERASE                = 134470,
    SPELL_LUCIFERASE_DAMAGE         = 134472,
    SPELL_DEVOURED                  = 134415,
    SPELL_CHOKING_GAS               = 139470
};

enum TrashTexts
{
    // Gara'jal says 0 to 3 at the four groups on the way.
    SAY_GARAJAL_WARLORD             = 4
};

enum TrashActions
{
    ACTION_DROP                     = 50            // to a corpse spider: somebody is in its web
};

enum class At : uint8
{
    Victim,
    Self,
    Anybody,
    NoTank,
    Caster,
    WoundedFriend,
    Ahead                                           // a cone: it turns to its victim once
};

struct TrashSpell
{
    uint32 Entry;
    uint32 Spell;
    At Target;
    uint32 FirstMin;                                // all times in ms
    uint32 FirstMax;
    uint32 Min;                                     // 0 = only once
    uint32 Max;
};

TrashSpell const TrashSpellTable[] =
{
    { NPC_SPEAR_SHAPER,           SPELL_BERSERKING,              At::Self,          6000,  11000,  8000, 13000 },
    { NPC_STORM_CALLER,           SPELL_FROSTBOLT,               At::NoTank,        3500,   8000, 10500, 10500 },
    { NPC_STORM_CALLER,           SPELL_SUMMON_LIGHTNING,        At::Self,         15000,  15000, 12000, 18000 },
    { NPC_WATER_BINDER,           SPELL_FROSTBOLT,               At::NoTank,        1000,   1500,  3000,  4500 },
    { NPC_BLADE_INITIATE,         SPELL_WOUNDING_STRIKE,         At::Victim,        3500,   8000, 12000, 16000 },

    { NPC_ANCIENT_PYTHON,         SPELL_ANCIENT_VENOM,           At::Victim,        3500,   8000, 15000, 28000 },
    { NPC_TORMENTED_SPIRIT,       SPELL_TORMENT,                 At::Self,          2500,   2500,  8000,  8000 },
    { NPC_SOUL_FED_CONSTRUCT,     SPELL_CRUSH_ARMOR,             At::Victim,        2000,   4000, 12000, 18000 },
    { NPC_SOUL_FED_CONSTRUCT,     SPELL_SPIRITFIRE_BEAM,         At::Caster,        5000,   5000, 12000, 12000 },
    { NPC_DRAZKIL,                SPELL_CHAIN_LIGHTNING,         At::NoTank,        2000,   4000, 10500, 10500 },
    { NPC_DRAZKIL,                SPELL_STORMCLOUD,              At::Self,          6000,   6000, 15000, 25000 },

    { NPC_FLAME_CHANTER,          SPELL_CALL_FLAMES,             At::Anybody,       1500,   1500,  2500,  4000 },
    { NPC_FLAME_CHANTER,          SPELL_ERUPTION,                At::Self,          8500,   8500, 10500, 15000 },
    { NPC_FROST_WARDEN,           SPELL_FROST_BULWARK,           At::WoundedFriend, 7500,   7500, 15000, 15000 },
    { NPC_FROST_WARDEN,           SPELL_GLACIAL_FREEZE_TOTEM,    At::Self,          5000,   5000, 12000, 22000 },
    { NPC_SAND_CONJURER,          SPELL_CONJURE_ELEMENTAL_LEFT,  At::Self,           100,    100,     0,     0 },
    { NPC_SAND_CONJURER,          SPELL_CONJURE_ELEMENTAL_RIGHT, At::Self,           200,    200,     0,     0 },
    { NPC_SAND_CONJURER,          SPELL_SAND_BOLT,               At::Anybody,       1500,   1500,  2500,  4000 },
    { NPC_SAND_CONJURER,          SPELL_CHOKING_SANDS,           At::Self,          8500,   8500, 10500, 15000 },
    { NPC_HIGH_PRIEST,            SPELL_LIGHT_OF_THE_LOA,        At::WoundedFriend, 7500,   7500, 10000, 10000 },
    { NPC_GURUBASHI_BERSERKER,    SPELL_BLOODLETTING,            At::Victim,        4500,   8000,  8500, 13000 },
    { NPC_GURUBASHI_BERSERKER_2,  SPELL_BLOODLETTING,            At::Victim,        4500,   8000,  8500, 13000 },
    { NPC_ZANDALARI_WARLORD,      SPELL_CLEAVE,                  At::Victim,        4500,   8000,  4500,  8000 },
    { NPC_ZANDALARI_WARLORD,      SPELL_STRENGTH_OF_THE_LOA,     At::Ahead,        12000,  15000, 18000, 22000 },
    { NPC_SHADOWED_VOODOO_SPIRIT, SPELL_SHADOW_BOLT,             At::Anybody,       1000,   2000,  2500,  4000 },
    { NPC_ZANDALARI_PROPHET,      SPELL_VISIONS_OF_DEMISE,       At::Self,          4500,   8000, 15000, 15000 },
    { NPC_ZANDALARI_PROPHET,      SPELL_MARK_OF_THE_PROPHET,     At::Caster,       10000,  10000, 10000, 10000 },
    { NPC_ZANDALARI_PRELATE,      SPELL_SEAL_OF_THE_LOA,         At::Self,           100,    100,     0,     0 },
    { NPC_ZANDALARI_PRELATE,      SPELL_JUDGMENT_OF_THE_LOA,     At::Victim,       12000,  14000, 12000, 14000 },
    { NPC_ZANDALARI_PRELATE,      SPELL_LIGHT_OF_THE_LOA,        At::WoundedFriend, 15000, 15000, 15000, 15000 },

    { NPC_GREATER_CAVE_BAT,       SPELL_SLASHING_TALONS,         At::Victim,        2500,   2500, 10500, 12000 },
    { NPC_GREATER_CAVE_BAT,       SPELL_SONIC_SCREECH,           At::Self,          9500,   9500, 13500, 19000 },
    { NPC_SHALE_STALKER,          SPELL_SHALE_SHARDS,            At::Self,          1500,   3500,  3000,  5000 },
    { NPC_FUNGAL_GROWTH,          SPELL_FUNGI_SPORES,            At::Self,          4500,   6000,  9000, 12000 },
    { NPC_FUNGAL_GROWTH,          SPELL_GROW,                    At::Self,          8000,   8000,  8000,  8000 },
    { NPC_MIST_LURKER,            SPELL_CHOKING_MISTS,           At::Self,          5500,   5500, 11000, 17000 },
    { NPC_MIST_LURKER,            SPELL_CORROSIVE_BREATH,        At::Ahead,         9500,   9500, 12500, 12500 },
    { NPC_CAVERN_BURROWER,        SPELL_CRUSH_ARMOR_BURROWER,    At::Victim,        2500,   2500,  8000, 15500 },
    { NPC_CAVERN_BURROWER,        SPELL_CRYSTAL_BARBS,           At::Self,          5500,   5500,  5500,  7500 },
    { NPC_ETERNAL_GUARDIAN,       SPELL_ETERNAL_PRISON,          At::Self,          2500,   2500, 11000, 17000 },
    { NPC_ETERNAL_GUARDIAN,       SPELL_LIGHTNING_NOVA,          At::Self,          5000,   5000,  5500,  5500 },
    { NPC_ETERNAL_GUARDIAN,       SPELL_SIPHON_LIFE,             At::Self,         11000,  13500, 12000, 20000 },

    { NPC_CORPSE_SPIDER,          SPELL_WEB_SPRAY,               At::Ahead,         4500,  10000,  9000, 21500 },
    { NPC_BOW_FLY_SWARM,          SPELL_LUCIFERASE,              At::Self,          3000,  12000,  6000, 12000 },
    { NPC_BOW_FLY_SWARM_2,        SPELL_LUCIFERASE,              At::Self,          3000,  12000,  6000, 12000 }
};

// Cast once when 60 % of their health is left
struct LowHealthSpell
{
    uint32 Entry;
    uint32 Spell;
};

LowHealthSpell const LowHealthSpells[] =
{
    { NPC_STORM_CALLER,          SPELL_STORM_WEAPON_2      },
    { NPC_GURUBASHI_BERSERKER,   SPELL_BERSERKER_FRENZY    },
    { NPC_GURUBASHI_BERSERKER_2, SPELL_BERSERKER_FRENZY    },
    { NPC_ZANDALARI_PROPHET,     SPELL_VISIONS_OF_GRANDEUR }
};

// They stand back and cast.
bool IsCaster(uint32 entry)
{
    switch (entry)
    {
        case NPC_WATER_BINDER:
        case NPC_FLAME_CHANTER:
        case NPC_SAND_CONJURER:
        case NPC_SHADOWED_VOODOO_SPIRIT:
            return true;
        default:
            return false;
    }
}

// Too heavy to be thrown around
bool IsHeavy(uint32 entry)
{
    switch (entry)
    {
        case NPC_SPEAR_SHAPER:
        case NPC_STORM_CALLER_DOOR:
        case NPC_STORM_CALLER_CRAZED:
        case NPC_STORM_CALLER:
        case NPC_SOUL_FED_CONSTRUCT:
        case NPC_DRAZKIL:
        case NPC_ZANDALARI_PRELATE:
        case NPC_ZANDALARI_WARLORD:
        case NPC_GREATER_CAVE_BAT:
        case NPC_CAVERN_BURROWER:
        case NPC_ETERNAL_GUARDIAN:
        case NPC_GASTROPOD:
            return true;
        default:
            return false;
    }
}
}

// Casts what the table has for its entry. The others below add to it.
struct npc_tot_trash : public ScriptedAI
{
    npc_tot_trash(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()), _summons(me)
    {
        if (IsHeavy(me->GetEntry()))
        {
            me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_KNOCK_BACK, true);
            me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_KNOCK_BACK_DEST, true);
        }
    }

    void Reset() override
    {
        _events.Reset();
        _summons.DespawnAll();
        _isLow = false;
    }

    void AttackStart(Unit* victim) override
    {
        if (victim && IsCaster(me->GetEntry()))
            AttackStartCaster(victim, 28.0f);
        else
            ScriptedAI::AttackStart(victim);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        static_assert(std::size(TrashSpellTable) < EVENT_OWN, "the events of the table reach those of the scripts");
        for (std::size_t i = 0; i < std::size(TrashSpellTable); ++i)
            if (TrashSpellTable[i].Entry == me->GetEntry())
                _events.ScheduleEvent(uint32(i) + 1, Milliseconds(TrashSpellTable[i].FirstMin),
                    Milliseconds(TrashSpellTable[i].FirstMax));
    }

    void JustSummoned(Creature* summon) override
    {
        _summons.Summon(summon);
        if (summon->GetEntry() == NPC_GLACIAL_FREEZE_TOTEM || summon->GetEntry() == NPC_SPEAR)
            return;

        if (Unit* victim = me->GetVictim())
            if (summon->IsAIEnabled)
                summon->AI()->AttackStart(victim);
    }

    void SummonedCreatureDespawn(Creature* summon) override
    {
        _summons.Despawn(summon);
        // Taken away in the middle of its hunt
        if (summon->GetEntry() == NPC_FOCUSED_LIGHTNING_WAY)
            RemoveAuraFromPlayers(me, SPELL_LIGHTNING_FIXATE);
    }

    void UpdateAI(uint32 diff) override
    {
        if (_aimed.IsRunning(me))
            return;

        if (!UpdateVictim())
            return;

        _events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (!_isLow && me->HealthBelowPct(60))
        {
            _isLow = true;
            for (LowHealthSpell const& spell : LowHealthSpells)
                if (spell.Entry == me->GetEntry())
                {
                    DoCastSelf(spell.Spell);
                    return;
                }
        }

        while (uint32 eventId = _events.ExecuteEvent())
        {
            if (eventId <= std::size(TrashSpellTable))
                CastFromTable(TrashSpellTable[eventId - 1]);
            else
                HandleEvent(eventId);

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

protected:
    // The scripts below number their events from here on; the numbers before belong to the table.
    static uint32 constexpr EVENT_OWN = 100;

    virtual void HandleEvent(uint32 /*eventId*/) { }

    Unit* PickEnemy(bool noTank = false, bool caster = false)
    {
        Creature* self = me;
        return SelectTarget(SelectTargetMethod::Random, 0, [self, noTank, caster](Unit* target)
        {
            return target->IsPlayer() && (!noTank || !IsTank(target))
                && (!caster || target->getPowerType() == POWER_MANA)
                && self->IsWithinDistInMap(target, 45.0f) && self->IsWithinLOSInMap(target);
        });
    }

    InstanceScript* _instance;
    EventMap _events;
    AimedCast _aimed;

private:
    void CastFromTable(TrashSpell const& spell)
    {
        if (spell.Min)
            _events.Repeat(Milliseconds(spell.Min), Milliseconds(spell.Max));

        Unit* target = nullptr;
        switch (spell.Target)
        {
            case At::Victim:
                target = me->GetVictim();
                break;
            case At::Self:
                target = me;
                break;
            case At::Anybody:
                target = PickEnemy();
                break;
            case At::NoTank:
                target = PickEnemy(true);
                break;
            case At::Caster:
                target = PickEnemy(true, true);
                if (!target)
                    target = PickEnemy(true);
                break;
            case At::WoundedFriend:
            {
                SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(spell.Spell);
                target = spellInfo ? DoSelectLowestHpFriendly(spellInfo->GetMaxRange(true)) : nullptr;
                if (!target)
                    return;
                break;
            }
            case At::Ahead:
                if (Unit* victim = me->GetVictim())
                    _aimed.Start(me, victim, spell.Spell);
                return;
        }

        if (!target)
            target = me->GetVictim();

        if (target)
            DoCast(target, spell.Spell);
    }

    SummonList _summons;
    bool _isLow = false;
};

// 69388 - Zandalari Spear-Shaper: throws his spear, jumps after it and spins
struct npc_tot_spear_shaper : public npc_tot_trash
{
    npc_tot_spear_shaper(Creature* creature) : npc_tot_trash(creature) { }

    enum Events
    {
        EVENT_THROW_SPEAR = EVENT_OWN,
        EVENT_RETRIEVE_SPEAR
    };

    enum Points
    {
        POINT_SPEAR = 1
    };

    void Reset() override
    {
        npc_tot_trash::Reset();
        _spearGuid.Clear();
        me->RemoveAurasDueToSpell(SPELL_SPEAR_DISARM);
    }

    void JustEngagedWith(Unit* who) override
    {
        npc_tot_trash::JustEngagedWith(who);
        _events.ScheduleEvent(EVENT_THROW_SPEAR, 10s, 17s);
    }

    void JustSummoned(Creature* summon) override
    {
        npc_tot_trash::JustSummoned(summon);
        if (summon->GetEntry() != NPC_SPEAR)
            return;

        MakeProp(summon);
        summon->CastSpell(summon, SPELL_SPEAR_PULSE, true);
        _spearGuid = summon->GetGUID();
        DoCastSelf(SPELL_SPEAR_DISARM, true);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != EFFECT_MOTION_TYPE || id != POINT_SPEAR)
            return;

        if (Creature* spear = ObjectAccessor::GetCreature(*me, _spearGuid))
            spear->DespawnOrUnsummon();

        _spearGuid.Clear();
        me->RemoveAurasDueToSpell(SPELL_SPEAR_DISARM);
        if (!me->IsInCombat())
            return;

        DoCastSelf(SPELL_RETRIEVE_SPEAR, true);
        DoCastSelf(SPELL_SPEAR_SPIN);
    }

protected:
    void HandleEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_THROW_SPEAR:
                _events.Repeat(25s, 33s);
                if (Unit* target = PickEnemy(true))
                {
                    DoCast(target, SPELL_THROW_SPEAR);
                    _events.ScheduleEvent(EVENT_RETRIEVE_SPEAR, 5s);
                }
                break;
            case EVENT_RETRIEVE_SPEAR:
                if (Creature* spear = ObjectAccessor::GetCreature(*me, _spearGuid))
                    me->GetMotionMaster()->MoveJump(spear->GetPosition(), 15.0f, 15.0f, POINT_SPEAR);
                break;
            default:
                break;
        }
    }

private:
    ObjectGuid _spearGuid;
};

// 70236, 70491 - the storm caller behind the entrance: he goes mad after ten seconds, if nobody interrupts him
struct npc_tot_storm_caller : public npc_tot_trash
{
    npc_tot_storm_caller(Creature* creature) : npc_tot_trash(creature) { }

    enum Events
    {
        EVENT_STORM_WEAPON = EVENT_OWN
    };

    void JustEngagedWith(Unit* who) override
    {
        npc_tot_trash::JustEngagedWith(who);
        _events.ScheduleEvent(EVENT_STORM_WEAPON, 100ms);
    }

    void JustDied(Unit* /*killer*/) override
    {
        // Jin'rokh summons one for his scene.
        if (!_instance || me->IsSummon())
            return;

        _instance->SetData(DATA_JINROKH_EVENT, DONE);
        SendAction(_instance->GetCreature(DATA_JINROKH), ACTION_START_INTRO);
    }

protected:
    void HandleEvent(uint32 eventId) override
    {
        if (eventId != EVENT_STORM_WEAPON || me->HasAura(SPELL_STORM_WEAPON))
            return;

        // Again if somebody has interrupted him
        _events.Repeat(20s);
        DoCastSelf(SPELL_STORM_WEAPON);
    }
};

// 70174 - Focused Lightning on the way to Jin'rokh: rolls after one player and bursts at him
struct npc_tot_focused_lightning : public ScriptedAI
{
    npc_tot_focused_lightning(Creature* creature) : ScriptedAI(creature) { }

    enum Events
    {
        EVENT_PICK = 1,
        EVENT_PULSE,
        EVENT_END
    };

    void Reset() override
    {
        MakeProp(me);
        me->SetFaction(FACTION_MONSTER);
        // Whoever runs gets away from it.
        me->SetSpeed(MOVE_RUN, 0.75f);
        me->AddAura(SPELL_LIGHTNING_VISUAL, me);
        _events.Reset();
        _events.ScheduleEvent(EVENT_PICK, 1500ms);
        _events.ScheduleEvent(EVENT_END, 30s);
    }

    void AttackStart(Unit* /*victim*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);
        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_PICK:
                    if (Player* target = PickFighter(me->GetMap(), me->GetPosition(), 60.0f))
                    {
                        _targetGuid = target->GetGUID();
                        me->AddAura(SPELL_LIGHTNING_FIXATE, target);
                        me->GetMotionMaster()->MoveFollow(target, 0.0f, 0.0f);
                        _events.ScheduleEvent(EVENT_PULSE, 500ms);
                    }
                    else
                        End();
                    break;
                case EVENT_PULSE:
                    if (Pulse())
                        _events.Repeat(500ms);
                    else
                        End();
                    break;
                case EVENT_END:
                    End();
                    break;
                default:
                    break;
            }
        }
    }

private:
    bool Pulse()
    {
        Player* target = ObjectAccessor::GetPlayer(*me, _targetGuid);
        if (!target || !target->IsAlive())
            return false;

        if (me->IsWithinDist3d(target, 3.0f))
        {
            me->CastSpell(target, SPELL_LIGHTNING_DETONATION, true);
            return false;
        }

        for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), 5.0f))
            StrikeSparing(me, player, SPELL_LIGHTNING_DAMAGE, 3);

        return true;
    }

    void End()
    {
        _events.Reset();
        if (Player* target = ObjectAccessor::GetPlayer(*me, _targetGuid))
            target->RemoveAurasDueToSpell(SPELL_LIGHTNING_FIXATE, me->GetGUID());

        me->DespawnOrUnsummon(500ms);
    }

    EventMap _events;
    ObjectGuid _targetGuid;
};

// 70448 - Ancient Python: lies in wait
struct npc_tot_ancient_python : public npc_tot_trash
{
    npc_tot_ancient_python(Creature* creature) : npc_tot_trash(creature) { }

    void Reset() override
    {
        npc_tot_trash::Reset();
        me->AddAura(SPELL_STEALTH, me);
    }

    void JustEngagedWith(Unit* who) override
    {
        me->RemoveAurasDueToSpell(SPELL_STEALTH);
        npc_tot_trash::JustEngagedWith(who);
    }
};

// 70246 - Spirit Flayer: floats over the bridge; its light burns who walks through it
struct npc_tot_spirit_flayer : public ScriptedAI
{
    npc_tot_spirit_flayer(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        MakeProp(me);
        DoCastSelf(SPELL_SPIRIT_LANTERN, true);
    }

    void AttackStart(Unit* /*victim*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        if (_pulse > diff)
        {
            _pulse -= diff;
            return;
        }

        _pulse = 2000;
        for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), 4.0f))
            if (std::abs(player->GetPositionZ() - me->GetPositionZ()) < 14.0f)
                StrikeFor(me, player, SPELL_SPIRIT_LIGHT,
                    SpareBot(player, ValueOf(me, SPELL_SPIRIT_LIGHT, EFFECT_1), 5));
    }

private:
    uint32 _pulse = 2000;
};

// 70445 - Stormbringer Draz'kil: opens Horridon's door with his death
struct npc_tot_drazkil : public npc_tot_trash
{
    npc_tot_drazkil(Creature* creature) : npc_tot_trash(creature) { }

    void Reset() override
    {
        npc_tot_trash::Reset();
        // Ten minutes long
        RemoveAuraFromPlayers(me, SPELL_STORMCLOUD);
    }

    void JustDied(Unit* /*killer*/) override
    {
        RemoveAuraFromPlayers(me, SPELL_STORMCLOUD);
        if (_instance)
            _instance->SetData(DATA_HORRIDON_EVENT, DONE);
    }
};

// 69911 - Zandalari Warlord: opens the second door to the council with his death
struct npc_tot_zandalari_warlord : public npc_tot_trash
{
    npc_tot_zandalari_warlord(Creature* creature) : npc_tot_trash(creature) { }

    void Reset() override
    {
        npc_tot_trash::Reset();
        _nextWarcry = 66;
    }

    void JustEngagedWith(Unit* who) override
    {
        npc_tot_trash::JustEngagedWith(who);
        if (Creature* garajal = me->FindNearestCreature(NPC_GARAJAL_ON_THE_WAY, 30.0f))
        {
            DCPandaria::SayIfText(garajal, SAY_GARAJAL_WARLORD);
            garajal->DespawnOrUnsummon(5s, 168h);
        }
    }

    void JustDied(Unit* /*killer*/) override
    {
        if (_instance)
            _instance->SetData(DATA_COUNCIL_EVENT_2, DONE);
    }

    void UpdateAI(uint32 diff) override
    {
        if (_nextWarcry && me->IsInCombat() && me->HealthBelowPct(_nextWarcry))
        {
            _nextWarcry -= 33;
            DoCastSelf(SPELL_ZANDALARI_WARCRY, true);
        }

        npc_tot_trash::UpdateAI(diff);
    }

private:
    int32 _nextWarcry = 66;                         // then 33, then never again
};

// 70056 - Gara'jal before the council: appears over each group that has fallen and raises its shadows
struct npc_tot_garajal_on_the_way : public ScriptedAI
{
    npc_tot_garajal_on_the_way(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()) { }

    enum Events
    {
        EVENT_FIND_GROUP = 1,
        EVENT_WATCH_GROUP,
        EVENT_RAISE_SHADOWS
    };

    void Reset() override
    {
        MakeProp(me);
        me->SetVisible(false);
        _group.clear();
        _events.Reset();
        // The others have to be there first.
        _events.ScheduleEvent(EVENT_FIND_GROUP, 2s);
    }

    void AttackStart(Unit* /*victim*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void JustSummoned(Creature* summon) override
    {
        summon->CastSpell(summon, SPELL_SHADOWY_MINION, true);
        if (summon->IsAIEnabled)
            summon->AI()->DoZoneInCombat(nullptr, 60.0f);
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);
        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_FIND_GROUP:
                    FindGroup();
                    break;
                case EVENT_WATCH_GROUP:
                    if (IsGroupAlive())
                        _events.Repeat(1s);
                    else
                        Appear();
                    break;
                case EVENT_RAISE_SHADOWS:
                    RaiseShadows();
                    break;
                default:
                    break;
            }
        }
    }

private:
    void FindGroup()
    {
        // The one with the warlord only waits for the fight with him.
        if (me->FindNearestCreature(NPC_ZANDALARI_WARLORD, 30.0f))
        {
            me->SetVisible(true);
            return;
        }

        if (!_instance || _instance->GetData(DATA_COUNCIL_EVENT_1) == DONE)
            return;

        std::list<Creature*> found;
        me->GetCreatureListWithEntryInGrid(found, std::vector<uint32>{ NPC_FLAME_CHANTER, NPC_HIGH_PRIEST,
            NPC_FROST_WARDEN, NPC_SAND_CONJURER, NPC_GURUBASHI_BERSERKER, NPC_GURUBASHI_BERSERKER_2 }, 35.0f);
        for (Creature* member : found)
            // Those behind him belong to the next group.
            if (member->IsAlive() && member->GetPositionX() <= me->GetPositionX())
                _group.push_back(member->GetGUID());

        // An empty group has fallen before the instance was loaded again.
        _events.ScheduleEvent(EVENT_WATCH_GROUP, 1s);
    }

    bool IsGroupAlive() const
    {
        for (ObjectGuid const& guid : _group)
            if (Creature* member = ObjectAccessor::GetCreature(*me, guid))
                if (member->IsAlive())
                    return true;

        return false;
    }

    // 0 to 3, by the place on the way
    uint8 GetNumber() const
    {
        float const x = me->GetPositionX();
        return x < 5705.0f ? 0 : x < 5750.0f ? 1 : x < 5815.0f ? 2 : 3;
    }

    void Appear()
    {
        uint8 const number = GetNumber();
        if (number == 3)
            _instance->SetData(DATA_COUNCIL_EVENT_1, DONE);

        if (_group.empty())
            return;

        me->SetVisible(true);
        DCPandaria::SayIfText(me, number);
        me->HandleEmoteCommand(EMOTE_ONESHOT_SPELL_CAST_OMNI);
        _events.ScheduleEvent(EVENT_RAISE_SHADOWS, 2s);
    }

    void RaiseShadows()
    {
        for (ObjectGuid const& guid : _group)
            if (Creature* member = ObjectAccessor::GetCreature(*me, guid))
                me->SummonCreature(NPC_SHADOWED_VOODOO_SPIRIT, member->GetPosition(),
                    TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 60000);

        _group.clear();
        me->DespawnOrUnsummon(4s, 168h);
    }

    InstanceScript* _instance;
    EventMap _events;
    std::vector<ObjectGuid> _group;
};

// 70589 - Cavern Burrower: calls the shale stalkers around
struct npc_tot_cavern_burrower : public npc_tot_trash
{
    npc_tot_cavern_burrower(Creature* creature) : npc_tot_trash(creature) { }

    void JustEngagedWith(Unit* who) override
    {
        npc_tot_trash::JustEngagedWith(who);
        DoCastSelf(SPELL_SONIC_CALL);
        std::list<Creature*> stalkers;
        me->GetCreatureListWithEntryInGrid(stalkers, NPC_SHALE_STALKER, 15.0f);
        for (Creature* stalker : stalkers)
            if (stalker->IsAlive() && !stalker->IsInCombat() && stalker->IsAIEnabled)
                stalker->AI()->AttackStart(who);
    }
};

// 70545 - Mysterious Mushroom: bursts under who steps on it. There are almost two hundred of them.
struct npc_tot_cave_mushroom : public ScriptedAI
{
    npc_tot_cave_mushroom(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        MakeProp(me);
        _hasBurst = false;
    }

    void AttackStart(Unit* /*victim*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        if (_hasBurst)
            return;

        if (_pulse > diff)
        {
            _pulse -= diff;
            return;
        }

        _pulse = 1000;
        for (auto const& ref : me->GetMap()->GetPlayers())
        {
            Player* player = ref.GetSource();
            if (!player || !player->IsAlive() || player->IsGameMaster() || !player->IsWithinDist3d(me, 3.0f))
                continue;

            _hasBurst = true;
            DoCastSelf(SPELL_FUNGAL_EXPLOSION, true);
            me->DespawnOrUnsummon(1s);
            return;
        }
    }

private:
    uint32 _pulse = urand(1, 1000);
    bool _hasBurst = false;
};

// 70586 - Eternal Guardian: the third that falls wakes Megaera
struct npc_tot_eternal_guardian : public npc_tot_trash
{
    npc_tot_eternal_guardian(Creature* creature) : npc_tot_trash(creature) { }

    void JustDied(Unit* /*killer*/) override
    {
        if (!_instance)
            return;

        uint32 const fallen = _instance->GetData(DATA_MEGAERA_EVENT) + 1;
        if (fallen > 3)
            return;

        _instance->SetData(DATA_MEGAERA_EVENT, fallen);
        if (GameObject* bell = me->FindNearestGameObject(GO_MOGU_BELL, 40.0f))
            bell->UseDoorOrButton();

        DCPandaria::SayIfText(me->FindNearestCreature(NPC_BELL_ANNOUNCER, 50.0f), uint8(fallen - 1));
        if (fallen == 3)
            SendAction(_instance->GetCreature(DATA_MEGAERA), ACTION_START_INTRO);
    }
};

// 68248 - Corpse Spider: hangs over its web until somebody is caught in it
struct npc_tot_corpse_spider : public npc_tot_trash
{
    npc_tot_corpse_spider(Creature* creature) : npc_tot_trash(creature) { }

    enum Points
    {
        POINT_GROUND = 1
    };

    void JustRespawned() override
    {
        _isDown = false;
        _isFalling = false;
        npc_tot_trash::JustRespawned();
    }

    void Reset() override
    {
        npc_tot_trash::Reset();
        if (_isDown)
            return;

        me->SetDisableGravity(true);
        me->SetReactState(REACT_PASSIVE);
        me->SetImmuneToPC(true);
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_DROP || _isFalling || _isDown)
            return;

        Creature* web = me->FindNearestCreature(NPC_CORPSE_SPIDER_WEB, 40.0f);
        if (!web)
            return;

        _isFalling = true;
        me->SetDisableGravity(false);
        me->GetMotionMaster()->MoveJump(web->GetPosition(), 12.0f, 1.0f, POINT_GROUND);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != EFFECT_MOTION_TYPE || id != POINT_GROUND)
            return;

        _isFalling = false;
        _isDown = true;
        me->SetHomePosition(me->GetPosition());
        me->SetImmuneToPC(false);
        me->SetReactState(REACT_AGGRESSIVE);
        if (Player* player = PickFighter(me->GetMap(), me->GetPosition(), 30.0f))
            AttackStart(player);
    }

    void JustDied(Unit* /*killer*/) override
    {
        RemoveAuraFromPlayers(me, SPELL_COCOON);
    }

private:
    bool _isFalling = false;
    bool _isDown = false;
};

// 68249 - its web
struct npc_tot_corpse_spider_web : public ScriptedAI
{
    npc_tot_corpse_spider_web(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        MakeProp(me);
    }

    void AttackStart(Unit* /*victim*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        if (_pulse > diff)
        {
            _pulse -= diff;
            return;
        }

        _pulse = 1000;
        for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), 6.0f))
            if (std::abs(player->GetPositionZ() - me->GetPositionZ()) < 6.0f)
            {
                SendAction(me->FindNearestCreature(NPC_CORPSE_SPIDER, 40.0f), ACTION_DROP);
                return;
            }
    }

private:
    uint32 _pulse = 1000;
};

// 68220 - Gastropod: slow, but it devours whoever is right before it
struct npc_tot_gastropod : public npc_tot_trash
{
    npc_tot_gastropod(Creature* creature) : npc_tot_trash(creature) { }

    enum Events
    {
        EVENT_NEW_TARGET = EVENT_OWN,
        EVENT_DEVOUR
    };

    void Reset() override
    {
        npc_tot_trash::Reset();
        me->SetSpeed(MOVE_RUN, 0.4f);
        me->GetThreatMgr().ClearFixate();
    }

    void JustEngagedWith(Unit* who) override
    {
        npc_tot_trash::JustEngagedWith(who);
        _events.ScheduleEvent(EVENT_NEW_TARGET, 100ms);
        _events.ScheduleEvent(EVENT_DEVOUR, 3s);
    }

protected:
    void HandleEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_NEW_TARGET:
                _events.Repeat(15s);
                if (Unit* target = PickEnemy())
                    me->GetThreatMgr().FixateTarget(target);
                break;
            case EVENT_DEVOUR:
            {
                Unit* victim = me->GetVictim();
                if (!victim || !me->IsWithinMeleeRange(victim) || !me->HasInArc(float(M_PI) / 3.0f, victim))
                {
                    _events.Repeat(1s);
                    break;
                }

                _events.Repeat(8s);
                DoCast(victim, SPELL_DEVOURED, true);
                // Then it takes somebody else.
                _events.RescheduleEvent(EVENT_NEW_TARGET, 2500ms);
                break;
            }
            default:
                break;
        }
    }
};

// 70306 - Choking Gas
struct npc_tot_choking_gas : public ScriptedAI
{
    npc_tot_choking_gas(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        MakeProp(me);
    }

    void AttackStart(Unit* /*victim*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        if (_pulse > diff)
        {
            _pulse -= diff;
            return;
        }

        _pulse = 1000;
        for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), 5.0f))
        {
            // It floats a little over the ground.
            if (std::abs(player->GetPositionZ() - me->GetPositionZ()) > 9.0f)
                continue;

            if (IsBot(player))
                StrikeSparing(me, player, SPELL_CHOKING_GAS, 3);
            else
                HoldAura(me, player, SPELL_CHOKING_GAS, 1500ms);
        }
    }

private:
    uint32 _pulse = 1000;
};

// 138607, 138652 - Call Flames, Eruption: every cast heats the fiery core, the fifth makes it burst
class spell_tot_flame_chanter : public SpellScript
{
    PrepareSpellScript(spell_tot_flame_chanter);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_FIERY_CORE, SPELL_MOLTEN_BARRAGE, SPELL_ERUPTION_DAMAGE });
    }

    void HeatCore()
    {
        Unit* caster = GetCaster();
        if (GetSpellInfo()->Id == SPELL_ERUPTION)
            Erupt(caster);

        caster->CastSpell(caster, SPELL_FIERY_CORE, true);
        if (caster->GetAuraCount(SPELL_FIERY_CORE) < 5)
            return;

        caster->RemoveAurasDueToSpell(SPELL_FIERY_CORE);
        caster->CastSpell(caster, SPELL_MOLTEN_BARRAGE, true);
    }

    // Two seconds later the ground breaks open where somebody has stood.
    static void Erupt(Unit* caster)
    {
        Player* target = PickFighter(caster->GetMap(), caster->GetPosition(), 45.0f, [](Player* player)
        {
            return !IsTank(player);
        });
        if (!target)
            return;

        Position const place = target->GetPosition();
        caster->m_Events.AddEventAtOffset([caster, place]
        {
            if (caster->IsAlive())
                for (Player* player : GetFighters(caster->GetMap(), place, 4.0f))
                    StrikeSparing(caster, player, SPELL_ERUPTION_DAMAGE, 15);
        }, 2s);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_tot_flame_chanter::HeatCore);
    }
};

// 139223 - Judgment of the Loa: more for every mark on its victim
class spell_tot_judgment_of_the_loa : public SpellScript
{
    PrepareSpellScript(spell_tot_judgment_of_the_loa);

    void CountMarks(SpellEffIndex /*effIndex*/)
    {
        if (Unit* target = GetHitUnit())
            SetHitDamage(GetHitDamage() * int32(1 + target->GetAuraCount(SPELL_MARK_OF_THE_LOA)));
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_tot_judgment_of_the_loa::CountMarks, EFFECT_0,
            SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

// 140629, 140682 - Eternal Prison, Choking Mists: not the one who holds the creature, if there is anybody else
class spell_tot_not_the_victim : public SpellScript
{
    PrepareSpellScript(spell_tot_not_the_victim);

    void DropVictim(std::list<WorldObject*>& targets)
    {
        if (targets.size() > 1)
            targets.remove(GetCaster()->GetVictim());
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_tot_not_the_victim::DropVictim, EFFECT_ALL,
            TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

// 140630 - Siphon Life: only from those who stand further away
class spell_tot_siphon_life : public SpellScript
{
    PrepareSpellScript(spell_tot_siphon_life);

    void DropClose(std::list<WorldObject*>& targets)
    {
        Unit* caster = GetCaster();
        targets.remove_if([caster](WorldObject* target)
        {
            return caster->IsWithinDist2d(target, 15.0f);
        });
    }

    // Only the ray back to the caster in MoP. Without a condition it takes whatever stands next to the player.
    void PreventRay(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_tot_siphon_life::DropClose, EFFECT_ALL,
            TARGET_UNIT_SRC_AREA_ENEMY);
        OnEffectHitTarget += SpellEffectFn(spell_tot_siphon_life::PreventRay, EFFECT_1, SPELL_EFFECT_FORCE_CAST);
    }
};

// 134470 - Luciferase: one player (25: three)
class spell_tot_luciferase : public SpellScript
{
    PrepareSpellScript(spell_tot_luciferase);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_LUCIFERASE_DAMAGE });
    }

    void PickTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject* target) { return !target->IsPlayer(); });
        Acore::Containers::RandomResize(targets, GetCaster()->GetMap()->Is25ManRaid() ? 3 : 1);
    }

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        if (Unit* target = GetHitUnit())
            GetCaster()->CastSpell(target, SPELL_LUCIFERASE_DAMAGE, true);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_tot_luciferase::PickTargets, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENEMY);
        OnEffectHitTarget += SpellEffectFn(spell_tot_luciferase::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 112844 - Cocoon: at most three players (25: seven), and never more than half of them
class spell_tot_cocoon : public SpellScript
{
    PrepareSpellScript(spell_tot_cocoon);

    void PickTargets(std::list<WorldObject*>& targets)
    {
        if (!_isPicked)
        {
            _isPicked = true;
            _targets = targets;
            _targets.remove_if([](WorldObject* target) { return !target->IsPlayer(); });
            std::size_t const count = GetCaster()->GetMap()->Is25ManRaid() ? 7 : 3;
            Acore::Containers::RandomResize(_targets, std::min(count, _targets.size() / 2));
        }

        targets = _targets;
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_tot_cocoon::PickTargets, EFFECT_ALL,
            TARGET_UNIT_CONE_ENEMY_104);
    }

    bool _isPicked = false;
    std::list<WorldObject*> _targets;               // for the other effects of this one cast
};

// 134415 - Devoured
class spell_tot_devoured : public AuraScript
{
    PrepareAuraScript(spell_tot_devoured);

    void Swallow(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_EXPIRE)
            return;

        Unit* target = GetTarget();
        Unit* caster = GetCaster();
        if (!caster || !caster->IsAlive() || !target->IsAlive())
            return;

        if (IsBot(target))
            StrikeFor(caster, target, GetId(), int32(target->CountPctFromMaxHealth(35)));
        else
            Unit::Kill(caster, target);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_tot_devoured::Swallow, EFFECT_0, SPELL_AURA_MOD_STUN,
            AURA_EFFECT_HANDLE_REAL);
    }
};

// 136989, 139211, 140598 - Throw Spear, Focused Lightning Detonation, Fungal Explosion: bots do not step out of them
class spell_tot_spare_bots : public SpellScript
{
    PrepareSpellScript(spell_tot_spare_bots);

    void Spare(SpellEffIndex /*effIndex*/)
    {
        if (Unit* target = GetHitUnit())
            SetHitDamage(SpareBot(target, GetHitDamage(), 10));
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_tot_spare_bots::Spare, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

// 134856, 137079, 137122 - Zandalari Warcry, Spear Spin, the landing of Kazra'jin's Reckless Charge
class spell_tot_keep_bots_standing : public SpellScript
{
    PrepareSpellScript(spell_tot_keep_bots_standing);

    void PreventKnock(SpellEffIndex effIndex)
    {
        if (Unit* target = GetHitUnit())
            if (IsBot(target))
                PreventHitDefaultEffect(effIndex);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_tot_keep_bots_standing::PreventKnock, EFFECT_ALL,
            SPELL_EFFECT_KNOCK_BACK);
    }
};

void AddSC_throne_of_thunder_dc()
{
    RegisterToTCreatureAI(npc_tot_trash);
    RegisterToTCreatureAI(npc_tot_spear_shaper);
    RegisterToTCreatureAI(npc_tot_storm_caller);
    RegisterToTCreatureAI(npc_tot_focused_lightning);
    RegisterToTCreatureAI(npc_tot_ancient_python);
    RegisterToTCreatureAI(npc_tot_spirit_flayer);
    RegisterToTCreatureAI(npc_tot_drazkil);
    RegisterToTCreatureAI(npc_tot_zandalari_warlord);
    RegisterToTCreatureAI(npc_tot_garajal_on_the_way);
    RegisterToTCreatureAI(npc_tot_cavern_burrower);
    RegisterToTCreatureAI(npc_tot_cave_mushroom);
    RegisterToTCreatureAI(npc_tot_eternal_guardian);
    RegisterToTCreatureAI(npc_tot_corpse_spider);
    RegisterToTCreatureAI(npc_tot_corpse_spider_web);
    RegisterToTCreatureAI(npc_tot_gastropod);
    RegisterToTCreatureAI(npc_tot_choking_gas);
    RegisterSpellScript(spell_tot_flame_chanter);
    RegisterSpellScript(spell_tot_judgment_of_the_loa);
    RegisterSpellScript(spell_tot_not_the_victim);
    RegisterSpellScript(spell_tot_siphon_life);
    RegisterSpellScript(spell_tot_luciferase);
    RegisterSpellScript(spell_tot_cocoon);
    RegisterSpellScript(spell_tot_devoured);
    RegisterSpellScript(spell_tot_spare_bots);
    RegisterSpellScript(spell_tot_keep_bots_standing);
}
