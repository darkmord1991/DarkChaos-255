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
 * Mogu'shan Vaults (map 1008): The Stone Guard.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/MogushanVault/boss_stone_guard.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   boss_stone_guard_controller        creature 60089
 *   boss_generic_guardian              creatures 59915 Jasper, 60043 Jade, 60047 Amethyst, 60051 Cobalt Guardian
 *   npc_cobalt_mine                    creature 65803
 *   npc_living_crystal                 creatures 60304 Cobalt, 60306 Jade, 60307 Jasper, 60308 Amethyst (heroic)
 *   spell_petrification                spells 115852, 116006, 116036, 116057
 *   spell_jasper_chains                spell 130395
 *   spell_jasper_chains_damage         spell 130404
 *
 * The fight: three (10 players) or four guardians share their health. One of them petrifies the raid, five stacks every
 * four seconds; at a hundred a player is stone. A guardian within 12 yards of another wakes up and gathers energy, at a
 * hundred it overloads, and an overload ends its petrification. So two guardians have to stand together, but not all.
 *
 * DC deltas vs LoA:
 *   * The petrification bar was an alternate power bar. Here the stacks of the petrification debuff are the bar
 *     (116038 and its like, 0 to 100), which every player sees with the number on the icon.
 *   * A guardian's energy is driven by the script (2 a second near another guardian); creatures here have one energy
 *     regeneration of their own.
 *   * With nobody but playerbots in the fight only the petrifying guardian gathers energy, and always: bots do not pull
 *     guardians apart, and three overloads at the same second would end every fight.
 *   * Jasper Chains break when the partners stand 15 stacks long apart, as in LoA. Its damage took a tenth while Jasper
 *     petrified by "uint32 reduceAffix = 0.1", which is 0, and it asked the player for the guardian's aura. The core
 *     does this part now: 116044 takes 90 % off the fire damage the players suffer, like 115864, 116009 and 116063.
 *   * The chains come back also after a cast that found no two partners (LoA stopped them for the rest of the fight).
 *   * Amethyst Pool was an area trigger. It is a trigger creature that keeps 130774 on whoever stands within 6 yards.
 *   * Energized Tiles (heroic): LoA spawned about 380 creatures. The controller keeps the tiles in a bit field and
 *     asks only for players with a Living aura. A lit tile has no picture. The floor goes out at 75 % and at 40 %;
 *     LoA left its loop after the first guardian and could miss the second one.
 *   * The crystals are talked to (gossip flag) instead of a spell click, which needs a vehicle here. Without a human in
 *     the fight the tiles light up by themselves.
 *   * One corpse has the loot, the one of the guardian that died; the encounter's credit goes to creature 60089.
 *   * Whoever is stone does not count as alive for the wipe check. LoA ended the fight with the first petrified player.
 *   * No achievements (Must Love Dogs).
 */

#include "Containers.h"
#include "Creature.h"
#include "EventMap.h"
#include "InstanceScript.h"
#include "Map.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "TemporarySummon.h"
#include "../pandaria_script_helpers.h"
#include "mogushan_vaults_dc.h"
#include <algorithm>
#include <array>
#include <bitset>
#include <vector>

using namespace MogushanVaults;

namespace
{
enum StoneGuardSpells
{
    SPELL_SOLID_STONE               = 115745,
    SPELL_ANIM_SIT                  = 128886,
    SPELL_REND_FLESH                = 125206,
    SPELL_FULLY_PETRIFIED           = 115877,

    SPELL_JASPER_OVERLOAD           = 115843,
    SPELL_JASPER_PETRIFICATION      = 116036,
    SPELL_JASPER_PETRIFYING         = 116038,
    SPELL_JASPER_TRUE_FORM          = 115828,
    SPELL_JASPER_CHAINS             = 130395,
    SPELL_JASPER_CHAINS_VISUAL      = 130403,
    SPELL_JASPER_CHAINS_DAMAGE      = 130404,

    SPELL_JADE_OVERLOAD             = 115842,
    SPELL_JADE_PETRIFICATION        = 116006,
    SPELL_JADE_PETRIFYING           = 116008,
    SPELL_JADE_TRUE_FORM            = 115827,
    SPELL_JADE_SHARDS               = 116223,

    SPELL_AMETHYST_OVERLOAD         = 115844,
    SPELL_AMETHYST_PETRIFICATION    = 116057,
    SPELL_AMETHYST_PETRIFYING       = 116060,
    SPELL_AMETHYST_TRUE_FORM        = 115829,
    SPELL_AMETHYST_POOL_DAMAGE      = 130774,
    SPELL_POOL_VISUAL               = 89284,        // Twilight Essence: the goo of 116235, which has no effect here

    SPELL_COBALT_OVERLOAD           = 115840,
    SPELL_COBALT_PETRIFICATION      = 115852,
    SPELL_COBALT_PETRIFYING         = 115861,
    SPELL_COBALT_TRUE_FORM          = 115771,
    SPELL_COBALT_MINE               = 129460,
    SPELL_COBALT_MINE_VISUAL        = 129455,
    SPELL_COBALT_MINE_EXPLOSION     = 116281,

    SPELL_ENERGIZED_TILES           = 116541,
    SPELL_LIVING_AMETHYST           = 116322,
    SPELL_LIVING_COBALT             = 116199,
    SPELL_LIVING_JADE               = 116301,
    SPELL_LIVING_JASPER             = 116304
};

enum StoneGuardEvents
{
    // Controller
    EVENT_PETRIFICATION             = 1,
    EVENT_CHECK_WIPE,
    EVENT_CRYSTALS,
    EVENT_TILES,
    EVENT_TILES_WITHOUT_HUMANS,

    // Guardians
    EVENT_NEAR_GUARDIANS,
    EVENT_ENERGY,
    EVENT_REND_FLESH,
    EVENT_MAIN_ATTACK,
    EVENT_ENRAGE
};

enum StoneGuardTexts
{
    TALK_PETRIFY                    = 0
};

struct GuardianKind
{
    uint32 Entry;
    uint32 DataType;
    uint32 Overload;
    uint32 Petrification;
    uint32 Petrifying;
    uint32 TrueForm;
    uint32 Crystal;
};

std::array<GuardianKind, 4> const GuardianKinds =
{{
    { NPC_JASPER_GUARDIAN, DATA_JASPER_GUARDIAN, SPELL_JASPER_OVERLOAD, SPELL_JASPER_PETRIFICATION,
        SPELL_JASPER_PETRIFYING, SPELL_JASPER_TRUE_FORM, NPC_LIVING_JASPER_CRYSTAL },
    { NPC_JADE_GUARDIAN, DATA_JADE_GUARDIAN, SPELL_JADE_OVERLOAD, SPELL_JADE_PETRIFICATION,
        SPELL_JADE_PETRIFYING, SPELL_JADE_TRUE_FORM, NPC_LIVING_JADE_CRYSTAL },
    { NPC_AMETHYST_GUARDIAN, DATA_AMETHYST_GUARDIAN, SPELL_AMETHYST_OVERLOAD, SPELL_AMETHYST_PETRIFICATION,
        SPELL_AMETHYST_PETRIFYING, SPELL_AMETHYST_TRUE_FORM, NPC_LIVING_AMETHYST_CRYSTAL },
    { NPC_COBALT_GUARDIAN, DATA_COBALT_GUARDIAN, SPELL_COBALT_OVERLOAD, SPELL_COBALT_PETRIFICATION,
        SPELL_COBALT_PETRIFYING, SPELL_COBALT_TRUE_FORM, NPC_LIVING_COBALT_CRYSTAL }
}};

// Where the living crystals rise, one per kind of GuardianKinds.
std::array<Position, 4> const CrystalPositions =
{{
    { 3919.89f, 1258.59f, 466.363f, 4.66991f },
    { 3878.93f, 1258.49f, 466.363f, 4.69497f },
    { 3928.00f, 1246.34f, 466.363f, 4.71147f },
    { 3870.75f, 1246.28f, 466.363f, 4.54348f }
}};

std::array<uint32, 4> const LivingAuras =
{
    SPELL_LIVING_AMETHYST, SPELL_LIVING_COBALT, SPELL_LIVING_JADE, SPELL_LIVING_JASPER
};

Position const RoomCenter = { 3899.2f, 1234.4f, 466.3f, 0.0f };
float const RoomRadius = 110.0f;
float const TrueFormRange = 12.0f;
float const PoolRadius = 6.0f;
uint8 const StacksPerPetrification = 5;
uint8 const LivingAuraCharges = 10;

// The floor: twelve columns of 33 tiles, 4.1 yards from one to the next.
std::array<float, 12> const TileColumns =
{
    3885.07f, 3881.01f, 3876.86f, 3872.87f, 3868.81f, 3864.75f,
    3913.77f, 3917.99f, 3921.94f, 3926.14f, 3930.19f, 3934.25f
};
float const TileStartY = 1267.91f;
float const TileSize = 4.1f;
uint32 const TileRows = 33;
uint32 const TileCount = 12 * TileRows;

GuardianKind const* GetGuardianKind(uint32 entry)
{
    for (GuardianKind const& kind : GuardianKinds)
        if (kind.Entry == entry)
            return &kind;

    return nullptr;
}

// Index of the tile under the position, TileCount if there is none.
uint32 GetTile(Position const& position)
{
    float const row = (TileStartY - position.GetPositionY()) / TileSize + 0.5f;
    if (row < 0.0f || row >= float(TileRows))
        return TileCount;

    for (uint32 column = 0; column < TileColumns.size(); ++column)
        if (std::fabs(position.GetPositionX() - TileColumns[column]) <= TileSize / 2.0f)
            return column * TileRows + uint32(row);

    return TileCount;
}
}

// 60089 - Stone Guard Controller
struct boss_stone_guard_controller : public ScriptedAI
{
    boss_stone_guard_controller(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()),
        _summons(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        CleanUp();
        _running = false;
        // The first state of a boss counts as loading: without this the doors stay open at the first pull.
        if (_instance && _instance->GetBossState(DATA_STONE_GUARD) == TO_BE_DECIDED)
            _instance->SetBossState(DATA_STONE_GUARD, NOT_STARTED);
    }

    void JustSummoned(Creature* summon) override
    {
        _summons.Summon(summon);
    }

    void SummonedCreatureDespawn(Creature* summon) override
    {
        _summons.Despawn(summon);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/) override
    {
        damage = 0;
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_ENCOUNTER_START:
                Start();
                break;
            case ACTION_ENCOUNTER_RESET:
                Fail();
                break;
            case ACTION_ENCOUNTER_WON:
                Win();
                break;
            case ACTION_OVERLOAD_DONE:
                _events.RescheduleEvent(EVENT_PETRIFICATION, 6500ms, 7s);
                break;
            case ACTION_POWER_DOWN:
                PowerDown();
                break;
            default:
                break;
        }
    }

    // The guardian that petrifies at the moment, 0 if none does.
    uint32 GetData(uint32 /*type*/) const override
    {
        return _petrifier;
    }

    void UpdateAI(uint32 diff) override
    {
        if (!_running)
            return;

        _events.Update(diff);
        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_PETRIFICATION:
                    StartPetrification();
                    break;
                case EVENT_CHECK_WIPE:
                    if (EverybodyIsLost())
                    {
                        Fail();
                        return;
                    }

                    _events.Repeat(2s);
                    break;
                case EVENT_CRYSTALS:
                    for (std::size_t i = 0; i < GuardianKinds.size(); ++i)
                        if (GetGuardian(GuardianKinds[i]))
                            me->SummonCreature(GuardianKinds[i].Crystal, CrystalPositions[i],
                                TEMPSUMMON_MANUAL_DESPAWN);
                    break;
                case EVENT_TILES:
                    LightTiles();
                    _events.Repeat(500ms);
                    break;
                case EVENT_TILES_WITHOUT_HUMANS:
                    if (!DCPandariaMSV::HasHuman(me->GetMap(), RoomCenter, RoomRadius))
                        LightTile(urand(0, TileCount - 1));

                    _events.Repeat(3s);
                    break;
                default:
                    break;
            }
        }
    }

private:
    Creature* GetGuardian(GuardianKind const& kind) const
    {
        Creature* guardian = _instance ? _instance->GetCreature(kind.DataType) : nullptr;
        return guardian && guardian->IsAlive() ? guardian : nullptr;
    }

    void Start()
    {
        if (_running || !_instance || _instance->IsBossDone(DATA_STONE_GUARD))
            return;

        _running = true;
        _petrifier = 0;
        _tiles.reset();
        _instance->SetBossState(DATA_STONE_GUARD, IN_PROGRESS);
        me->setActive(true);

        for (GuardianKind const& kind : GuardianKinds)
            if (Creature* guardian = GetGuardian(kind))
            {
                _instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, guardian);
                guardian->SetInCombatWithZone();
            }

        _events.Reset();
        _events.ScheduleEvent(EVENT_PETRIFICATION, 8s);
        _events.ScheduleEvent(EVENT_CHECK_WIPE, 4s);
        if (me->GetMap()->IsHeroic())
        {
            _events.ScheduleEvent(EVENT_CRYSTALS, 7s);
            _events.ScheduleEvent(EVENT_TILES, 8s);
            _events.ScheduleEvent(EVENT_TILES_WITHOUT_HUMANS, 10s);
        }
    }

    void Fail()
    {
        if (!_running)
            return;

        // First, because every guardian that evades reports back here.
        _running = false;
        CleanUp();
        for (GuardianKind const& kind : GuardianKinds)
            if (Creature* guardian = GetGuardian(kind))
            {
                _instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, guardian);
                guardian->AI()->EnterEvadeMode();
            }

        _instance->SetBossState(DATA_STONE_GUARD, NOT_STARTED);
        me->setActive(false);
    }

    void Win()
    {
        if (!_running)
            return;

        _running = false;
        CleanUp();
        // The one that died by the players' hands keeps the loot; the others fall with it, empty.
        for (GuardianKind const& kind : GuardianKinds)
            if (Creature* guardian = _instance->GetCreature(kind.DataType))
            {
                _instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, guardian);
                if (guardian->IsAlive())
                {
                    guardian->SetLootMode(0);
                    DCPandariaMSV::KillForPlayers(guardian);
                }
            }

        _instance->SetBossState(DATA_STONE_GUARD, DONE);
        me->GetMap()->UpdateEncounterState(ENCOUNTER_CREDIT_KILL_CREATURE, NPC_STONE_GUARD_CONTROLLER, me);
        DCPandariaMSV::ReportKill(me, RoomCenter, RoomRadius);
        me->setActive(false);
    }

    void CleanUp()
    {
        _events.Reset();
        _summons.DespawnAll();
        _petrifier = 0;
        _tiles.reset();
        for (uint32 spellId : { SPELL_FULLY_PETRIFIED, SPELL_JASPER_PETRIFYING, SPELL_JADE_PETRIFYING,
            SPELL_AMETHYST_PETRIFYING, SPELL_COBALT_PETRIFYING, SPELL_JASPER_CHAINS, SPELL_AMETHYST_POOL_DAMAGE,
            SPELL_ENERGIZED_TILES, SPELL_LIVING_AMETHYST, SPELL_LIVING_COBALT, SPELL_LIVING_JADE,
            SPELL_LIVING_JASPER })
            DCPandariaMSV::RemoveAuraFromPlayers(me, spellId);
    }

    // Dead, gone or stone.
    bool EverybodyIsLost() const
    {
        std::vector<Player*> const fighters = DCPandariaMSV::GetFighters(me->GetMap(), RoomCenter, RoomRadius);
        return std::all_of(fighters.begin(), fighters.end(), [](Player const* player)
        {
            return player->HasAura(SPELL_FULLY_PETRIFIED);
        });
    }

    void StartPetrification()
    {
        std::vector<Creature*> guardians;
        for (GuardianKind const& kind : GuardianKinds)
            if (Creature* guardian = GetGuardian(kind))
                if (kind.Entry != _lastPetrifier)
                    guardians.push_back(guardian);

        if (guardians.empty())
        {
            _petrifier = 0;
            return;
        }

        Creature* guardian = Acore::Containers::SelectRandomContainerElement(guardians);
        _petrifier = _lastPetrifier = guardian->GetEntry();
        guardian->AI()->DoAction(ACTION_START_PETRIFICATION);
    }

    void LightTiles()
    {
        for (Player* player : DCPandariaMSV::GetFighters(me->GetMap(), RoomCenter, RoomRadius))
            for (uint32 spellId : LivingAuras)
                if (Aura* living = DCPandariaMSV::GetAuraFor(player, spellId))
                {
                    if (LightTile(GetTile(*player)))
                        living->ModStackAmount(-1);

                    break;
                }
    }

    bool LightTile(uint32 tile)
    {
        if (tile >= TileCount || _tiles.test(tile))
            return false;

        _tiles.set(tile);
        for (Player* player : DCPandariaMSV::GetFighters(me->GetMap(), RoomCenter, RoomRadius))
            player->AddAura(SPELL_ENERGIZED_TILES, player);

        return true;
    }

    // At 75 % and again at 40 % the guardians drain the floor.
    void PowerDown()
    {
        _tiles.reset();
        for (uint32 spellId : { SPELL_ENERGIZED_TILES, SPELL_LIVING_AMETHYST, SPELL_LIVING_COBALT, SPELL_LIVING_JADE,
            SPELL_LIVING_JASPER })
            DCPandariaMSV::RemoveAuraFromPlayers(me, spellId);
    }

    InstanceScript* _instance;
    SummonList _summons;
    EventMap _events;
    std::bitset<TileCount> _tiles;
    uint32 _petrifier = 0;
    uint32 _lastPetrifier = 0;
    bool _running = false;
};

// 59915 - Jasper Guardian, 60043 - Jade Guardian, 60047 - Amethyst Guardian, 60051 - Cobalt Guardian
struct boss_generic_guardian : public ScriptedAI
{
    boss_generic_guardian(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()),
        _summons(creature), _kind(GetGuardianKind(creature->GetEntry()))
    {
    }

    void InitializeAI() override
    {
        ScriptedAI::InitializeAI();
        if (_instance && _instance->GetData(DATA_ABSENT_GUARDIAN) == me->GetEntry())
            me->DespawnOrUnsummon(1ms, 7 * 24h);
    }

    bool CanRespawn() override
    {
        return !_instance || !_instance->IsBossDone(DATA_STONE_GUARD);
    }

    void Reset() override
    {
        _events.Reset();
        _summons.DespawnAll();
        _trueForm = false;
        _powerDowns = 0;
        me->ResetLootMode();
        me->SetRegeneratingPower(false);
        me->setPowerType(POWER_ENERGY);
        me->SetMaxPower(POWER_ENERGY, 100);
        me->SetPower(POWER_ENERGY, 0);
        if (_kind)
        {
            me->RemoveAurasDueToSpell(_kind->Petrification);
            DCPandariaMSV::RemoveAuraFor(me, _kind->TrueForm);
        }

        DoCastSelf(SPELL_SOLID_STONE, true);
        DoCastSelf(SPELL_ANIM_SIT, true);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        me->RemoveAurasDueToSpell(SPELL_ANIM_SIT);
        _events.ScheduleEvent(EVENT_NEAR_GUARDIANS, 2s);
        _events.ScheduleEvent(EVENT_ENERGY, 1s);
        _events.ScheduleEvent(EVENT_REND_FLESH, 5s);
        _events.ScheduleEvent(EVENT_MAIN_ATTACK, 10s);
        _events.ScheduleEvent(EVENT_ENRAGE, 8min);
        DCPandariaMSV::SendAction(GetController(), ACTION_ENCOUNTER_START);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        ScriptedAI::EnterEvadeMode(why);
        DCPandariaMSV::SendAction(GetController(), ACTION_ENCOUNTER_RESET);
    }

    void JustSummoned(Creature* summon) override
    {
        _summons.Summon(summon);
    }

    void SummonedCreatureDespawn(Creature* summon) override
    {
        _summons.Despawn(summon);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/) override
    {
        if (!_instance || !damage || _instance->GetBossState(DATA_STONE_GUARD) != IN_PROGRESS)
            return;

        // The death of one ends the fight in JustDied.
        if (damage >= me->GetHealth())
            return;

        for (GuardianKind const& kind : GuardianKinds)
            if (kind.Entry != me->GetEntry())
                if (Creature* guardian = _instance->GetCreature(kind.DataType))
                    if (guardian->IsAlive())
                        DCPandariaMSV::ShareDamage(guardian, damage);

        if (me->GetMap()->IsHeroic() && ((!_powerDowns && me->HealthBelowPctDamaged(75, damage))
            || (_powerDowns == 1 && me->HealthBelowPctDamaged(40, damage))))
        {
            // Every guardian has the same health, so all of them count the step the first one reaches.
            for (GuardianKind const& kind : GuardianKinds)
                if (Creature* guardian = _instance->GetCreature(kind.DataType))
                    DCPandariaMSV::SendAction(guardian, ACTION_POWER_DOWN);

            DCPandariaMSV::SendAction(GetController(), ACTION_POWER_DOWN);
        }
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_POWER_DOWN)
            ++_powerDowns;
        else if (action == ACTION_START_PETRIFICATION && _kind)
        {
            DCPandaria::SayIfText(me, TALK_PETRIFY);
            DoCastSelf(_kind->Petrification, true);
        }
    }

    void JustDied(Unit* /*killer*/) override
    {
        _events.Reset();
        _summons.DespawnAll();
        DCPandariaMSV::SendAction(GetController(), ACTION_ENCOUNTER_WON);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_NEAR_GUARDIANS:
                    UpdateForm();
                    _events.Repeat(2s);
                    break;
                case EVENT_ENERGY:
                    _events.Repeat(1s);
                    GatherEnergy();
                    break;
                case EVENT_REND_FLESH:
                    DoCastVictim(SPELL_REND_FLESH, true);
                    _events.Repeat(20s, 25s);
                    break;
                case EVENT_MAIN_ATTACK:
                    _events.Repeat(UseMainAttack());
                    break;
                case EVENT_ENRAGE:
                    DoCastSelf(SPELL_BERSERK, true);
                    break;
                default:
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

private:
    Creature* GetController() const
    {
        return _instance ? _instance->GetCreature(DATA_STONE_GUARD_CONTROLLER) : nullptr;
    }

    bool IsPetrifier() const
    {
        return _kind && me->HasAura(_kind->Petrification);
    }

    bool HasGuardianNear() const
    {
        for (GuardianKind const& kind : GuardianKinds)
            if (kind.Entry != me->GetEntry())
                if (Creature* guardian = _instance ? _instance->GetCreature(kind.DataType) : nullptr)
                    if (guardian->IsAlive() && me->IsWithinDist(guardian, TrueFormRange))
                        return true;

        return false;
    }

    void UpdateForm()
    {
        if (!_kind)
            return;

        bool const awake = HasGuardianNear() || (IsPetrifier() && !HasHumanTank());
        if (awake == _trueForm)
            return;

        _trueForm = awake;
        if (awake)
        {
            me->RemoveAurasDueToSpell(SPELL_SOLID_STONE);
            DoCastSelf(_kind->TrueForm, true);
        }
        else
        {
            DCPandariaMSV::RemoveAuraFor(me, _kind->TrueForm);
            DoCastSelf(SPELL_SOLID_STONE, true);
        }
    }

    // Bot tanks keep all guardians in one place, where they would overload together. Only a player pulls them apart.
    // In a raid without bots nobody is asked for his talents.
    bool HasHumanTank() const
    {
        std::vector<Player*> const fighters = DCPandariaMSV::GetFighters(me->GetMap(), RoomCenter, RoomRadius);
        if (std::ranges::none_of(fighters, DCPandariaMSV::IsBot))
            return !fighters.empty();

        return std::ranges::any_of(fighters,
            [](Player* player) { return !DCPandariaMSV::IsBot(player) && player->HasTankSpec(); });
    }

    void GatherEnergy()
    {
        if (!_kind || !_trueForm || (!IsPetrifier() && !HasHumanTank()))
            return;

        uint32 const energy = std::min<uint32>(100, me->GetPower(POWER_ENERGY) + 2);
        me->SetPower(POWER_ENERGY, energy);
        if (energy < 100)
            return;

        me->SetPower(POWER_ENERGY, 0);
        bool const petrifier = IsPetrifier();
        me->RemoveAurasDueToSpell(_kind->Petrification);
        DoCastAOE(_kind->Overload, true);
        if (petrifier)
            DCPandariaMSV::SendAction(GetController(), ACTION_OVERLOAD_DONE);
    }

    Milliseconds UseMainAttack()
    {
        switch (me->GetEntry())
        {
            case NPC_JADE_GUARDIAN:
                DoCastAOE(SPELL_JADE_SHARDS);
                return 8s;
            case NPC_COBALT_GUARDIAN:
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 100.0f, true, false))
                    DoCast(target, SPELL_COBALT_MINE);
                return 10s;
            case NPC_AMETHYST_GUARDIAN:
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 100.0f, true, false))
                    PlacePool(target->GetPosition());
                return 10s;
            case NPC_JASPER_GUARDIAN:
                return ChainPlayers() ? 20s : 5s;
            default:
                return 1min;
        }
    }

    // The pool holds its debuff on everybody within its edge.
    void PlacePool(Position const& position)
    {
        Creature* pool = me->SummonTrigger(position.GetPositionX(), position.GetPositionY(), position.GetPositionZ(),
            0.0f, 80 * IN_MILLISECONDS, true);
        if (!pool)
            return;

        // The goo reaches 7.1 yards on a body of size one.
        pool->SetObjectScale(PoolRadius / 6.6f);
        DCPandariaMSV::ShowOnly(pool, SPELL_POOL_VISUAL);
        DCPandariaMSV::Pulse(pool, 500ms, [](Unit* self)
        {
            for (Player* player : DCPandariaMSV::GetFighters(self->GetMap(), *self, PoolRadius))
                DCPandariaMSV::HoldAura(self, player, SPELL_AMETHYST_POOL_DAMAGE, 1500ms);

            return true;
        });
    }

    bool ChainPlayers()
    {
        uint32 const chains = DCPandariaMSV::SpellFor(me, SPELL_JASPER_CHAINS);
        std::vector<Player*> players;
        for (Player* player : DCPandariaMSV::GetFighters(me->GetMap(), RoomCenter, RoomRadius))
            if (player != me->GetVictim() && !player->HasTankSpec() && !player->HasAura(chains)
                && !player->HasAura(SPELL_FULLY_PETRIFIED))
                players.push_back(player);

        if (players.size() < 2)
            return false;

        Acore::Containers::RandomResize(players, 2);
        LinkPlayers(chains, players[0], players[1]);
        LinkPlayers(chains, players[1], players[0]);
        return true;
    }

    void LinkPlayers(uint32 chains, Player* player, Player* partner);

    InstanceScript* _instance;
    SummonList _summons;
    EventMap _events;
    GuardianKind const* _kind;
    uint8 _powerDowns = 0;
    bool _trueForm = false;
};

// 65803 - Cobalt Mine
struct npc_cobalt_mine : public ScriptedAI
{
    npc_cobalt_mine(Creature* creature) : ScriptedAI(creature)
    {
        // Its own faction is friendly to everybody: the explosion would find nobody.
        me->SetFaction(FACTION_MONSTER);
        me->SetReactState(REACT_PASSIVE);
    }

    void Reset() override
    {
        DoCastSelf(SPELL_COBALT_MINE_VISUAL, true);
        _armed = false;
        _timer = 3 * IN_MILLISECONDS;
    }

    void UpdateAI(uint32 diff) override
    {
        if (_timer > diff)
        {
            _timer -= diff;
            return;
        }

        if (_armed)
        {
            // It has gone off and lies there until the picture is over.
            _timer = MINUTE * IN_MILLISECONDS;
            return;
        }

        _timer = 500;
        InstanceScript* instance = me->GetInstanceScript();
        if (!instance || instance->GetBossState(DATA_STONE_GUARD) != IN_PROGRESS)
        {
            me->DespawnOrUnsummon();
            return;
        }

        if (DCPandariaMSV::GetFighters(me->GetMap(), *me, 3.0f).empty())
            return;

        _armed = true;
        DoCastAOE(SPELL_COBALT_MINE_EXPLOSION, true);
        me->DespawnOrUnsummon(700ms);
    }

private:
    uint32 _timer = 3 * IN_MILLISECONDS;
    bool _armed = false;
};

// 60304, 60306, 60307, 60308 - Living Cobalt, Jade, Jasper, Amethyst Crystal
struct npc_living_crystal : public ScriptedAI
{
    npc_living_crystal(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetNpcFlag(UNIT_NPC_FLAG_GOSSIP);
    }

    void sGossipHello(Player* player) override
    {
        CloseGossipMenuFor(player);
        for (uint32 spellId : LivingAuras)
            DCPandariaMSV::RemoveAuraFor(player, spellId);

        uint32 spellId = SPELL_LIVING_COBALT;
        if (me->GetEntry() == NPC_LIVING_JADE_CRYSTAL)
            spellId = SPELL_LIVING_JADE;
        else if (me->GetEntry() == NPC_LIVING_JASPER_CRYSTAL)
            spellId = SPELL_LIVING_JASPER;
        else if (me->GetEntry() == NPC_LIVING_AMETHYST_CRYSTAL)
            spellId = SPELL_LIVING_AMETHYST;

        if (Aura* living = player->AddAura(DCPandariaMSV::SpellFor(me, spellId), player))
            living->SetStackAmount(LivingAuraCharges);
    }
};

// 115852, 116006, 116036, 116057 - Petrification: five more stacks for everybody in the room
class spell_petrification : public AuraScript
{
    PrepareAuraScript(spell_petrification);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_FULLY_PETRIFIED });
    }

    void HandlePeriodic(AuraEffect const* aurEff)
    {
        PreventDefaultAction();

        Unit* target = GetTarget();
        uint32 const stacksId = GetSpellInfo()->Effects[aurEff->GetEffIndex()].TriggerSpell;
        for (Player* player : DCPandariaMSV::GetFighters(target->GetMap(), RoomCenter, RoomRadius))
        {
            if (player->HasAura(SPELL_FULLY_PETRIFIED))
                continue;

            Aura* stacks = player->GetAura(stacksId);
            if (stacks)
                stacks->ModStackAmount(StacksPerPetrification);
            else if ((stacks = target->AddAura(stacksId, player)))
                stacks->SetStackAmount(StacksPerPetrification);

            if (stacks && stacks->GetStackAmount() >= 100)
                target->AddAura(SPELL_FULLY_PETRIFIED, player);
        }
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_petrification::HandlePeriodic, EFFECT_0,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};

// 130395 - Jasper Chains: hurt while the partners are more than 10 yards apart, broken at 15 stacks
class spell_jasper_chains : public AuraScript
{
    PrepareAuraScript(spell_jasper_chains);

public:
    void SetPartner(ObjectGuid guid)
    {
        _partner = guid;
    }

private:
    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        Unit* target = GetTarget();
        Unit* caster = GetCaster();
        Player* partner = ObjectAccessor::GetPlayer(*target, _partner);
        if (!caster || !partner || !partner->IsAlive() || !partner->HasAura(GetId()))
        {
            Remove();
            return;
        }

        if (target->GetDistance(partner) <= 10.0f)
        {
            target->CastSpell(partner, SPELL_JASPER_CHAINS_VISUAL, true);
            return;
        }

        if (GetStackAmount() >= 15)
        {
            Remove();
            return;
        }

        target->CastSpell(partner, SPELL_JASPER_CHAINS_DAMAGE, true, nullptr, nullptr, caster->GetGUID());
        ModStackAmount(1);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_jasper_chains::HandlePeriodic, EFFECT_0,
            SPELL_AURA_PERIODIC_DUMMY);
    }

    ObjectGuid _partner;
};

// 130404 - Jasper Chains: each stack adds 15 % (heroic 25 %)
class spell_jasper_chains_damage : public SpellScript
{
    PrepareSpellScript(spell_jasper_chains_damage);

    void HandleHit()
    {
        Unit* target = GetHitUnit();
        Aura* chains = target ? DCPandariaMSV::GetAuraFor(target, SPELL_JASPER_CHAINS) : nullptr;
        if (!chains)
            return;

        int32 const perStack = target->GetMap()->IsHeroic() ? 25 : 15;
        SetHitDamage(CalculatePct(GetHitDamage(), 100 + perStack * chains->GetStackAmount()));
    }

    void Register() override
    {
        OnHit += SpellHitFn(spell_jasper_chains_damage::HandleHit);
    }
};

void boss_generic_guardian::LinkPlayers(uint32 chains, Player* player, Player* partner)
{
    if (Aura* aura = me->AddAura(chains, player))
        if (spell_jasper_chains* script = aura->GetScript<spell_jasper_chains>("spell_jasper_chains"))
            script->SetPartner(partner->GetGUID());
}

void AddSC_boss_stone_guard_dc()
{
    RegisterMSVCreatureAI(boss_stone_guard_controller);
    RegisterMSVCreatureAI(boss_generic_guardian);
    RegisterMSVCreatureAI(npc_cobalt_mine);
    RegisterMSVCreatureAI(npc_living_crystal);
    RegisterSpellScript(spell_petrification);
    RegisterSpellScript(spell_jasper_chains);
    RegisterSpellScript(spell_jasper_chains_damage);
}
