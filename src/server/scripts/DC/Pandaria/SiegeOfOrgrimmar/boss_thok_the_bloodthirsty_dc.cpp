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
 * Siege of Orgrimmar - Thok the Bloodthirsty
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/SiegeOfOrgrimmar/boss_thok_the_bloodthirsty.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   boss_soo_thok                      creature 71529
 *   npc_soo_thok_jailer                creature 71658
 *   npc_soo_thok_prisoner              creatures 71742, 71749, 71763
 *   npc_soo_thok_captive               creatures 71744, 71753, 71764
 *   npc_soo_thok_cave_bat              creature 73522
 *   npc_soo_thok_yeti                  creature 73526
 *   go_soo_thok_prison                 objects 222010, 222011, 222046, 222047, 223005, 223006
 *   spell_soo_thok_blow                spells 143426, 143767, 143773, 143780, 144067, 147906
 *   spell_soo_thok_screech             spell 143343
 *   spell_soo_thok_shock_blast         spell 143707
 *   spell_soo_thok_skeleton_key        spell 146589
 *   spell_soo_thok_flame_coating       spell 144115
 *
 * Thok screeches whenever his energy is full, and every screech comes sooner than the one before. If enough players
 * stand close together with less than half of their health he smells the blood: he runs after one after the other,
 * faster and faster, and eats whom he catches. A jailer comes in with a key. Whoever takes it off him opens one of the
 * three prisons; the prisoner draws Thok to himself and is eaten, and Thok fights on with a new breath.
 *
 * DC deltas vs LoA:
 *   * The boss script does the work of the controller spells (Power Regen, Clump Check, Shock Blast's force cast, the
 *     blood spells): their MoP effects do not exist in 3.3.5. The Shock Collar on his neck (71645) only carried them
 *     and is not summoned.
 *   * The skeleton key is the aura 146589, not an item. The key and the prison answer to a click. In a raid of bots, or
 *     if no player takes the key within 20 seconds, the next prison opens by itself.
 *   * Bots do not run away: a bot he catches loses a third of its health, at most one every three seconds, and he turns
 *     to the next one. All bots count as standing close together for the scent of blood, and the screech leaves them a
 *     rest of health.
 *   * Tail Lash hits everybody behind him; the script chooses them.
 *   * Burning ground, the wrecking ball of the yeti and Thok's maw were area triggers; the scripts watch them.
 *   * Ice tombs belong to the boss script. A bot's tomb breaks after ten seconds.
 *   * Two tanks that are bots relieve each other.
 *   * In a raid of bots he starts by himself once they have stood before him for 20 seconds.
 *   * The Thrice-Locked Cage with the snail stays closed: it only served an achievement.
 */

#include "GameObjectAI.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "siege_of_orgrimmar_dc.h"
#include "../pandaria_script_helpers.h"

using namespace SiegeOfOrgrimmar;
using namespace DCPandariaSoO;

namespace
{
enum ThokSpells
{
    // The screech
    SPELL_DEAFENING_SCREECH     = 143343,
    SPELL_ACCELERATION          = 143411,
    SPELL_SHOCK_BLAST           = 143707,
    SPELL_BLOODIED              = 143452,
    SPELL_FEARSOME_ROAR         = 143426,
    SPELL_PANIC                 = 143766,
    SPELL_TAIL_LASH             = 143428,

    // The scent of blood
    SPELL_BLOOD_FRENZY          = 143440,
    SPELL_BLOOD_FRENZY_SPEED    = 143442,
    SPELL_BLOOD_FRENZY_ROAR     = 144067,
    SPELL_FIXATE                = 143445,
    SPELL_DEVOUR                = 146538,
    SPELL_MEAT_EXPLOSION        = 130621,

    // What he has eaten: Akolik - acid, Gorai - frost, Montak - fire
    SPELL_ACID_BREATH           = 143780,
    SPELL_CORROSIVE_BLOOD       = 143791,
    SPELL_ACID_PUSTULES         = 143971,
    SPELL_FREEZING_BREATH       = 143773,
    SPELL_ICY_BLOOD             = 143800,
    SPELL_FROST_PUSTULES        = 143968,
    SPELL_FROZEN_SOLID          = 143777,
    SPELL_SCORCHING_BREATH      = 143767,
    SPELL_BURNING_BLOOD         = 143783,
    SPELL_BURNING_GROUND        = 143784,
    SPELL_FIRE_PUSTULES         = 143970,
    SPELL_MENDING               = 149569,       // heroic

    // Before the fight
    SPELL_CHAINED               = 149356,
    SPELL_LIGHTNING_CHAIN       = 147987,
    SPELL_KILL_JAILERS          = 147994,
    SPELL_BERSERK               = 26662,

    // Jailer, prisoners
    SPELL_JAILER_ENRAGE         = 145974,
    SPELL_FEIGN_DEATH           = 70628,
    SPELL_SKELETON_KEY          = 146589,
    SPELL_UNLOCKING             = 143917,
    SPELL_AKOLIKS_INCANTATION   = 144016,
    SPELL_WATER_OF_PURITY       = 144013,
    SPELL_FIRE_OF_THE_SPIRITS   = 144014,
    SPELL_RESTORATIVE_WATERS    = 144118,
    SPELL_FLAME_COATING         = 144115,
    SPELL_FLAME_COATING_HIT     = 144116,
    SPELL_CAPTIVE_DIES          = 143998,

    // Heroic: the cave bats and the yeti
    SPELL_VAMPIRIC_FRENZY       = 147980,
    SPELL_VAMPIRIC_LEECH        = 147978,
    SPELL_WRECKING_BALL         = 147952,
    SPELL_WRECKING_BALL_HIT     = 148143,
    SPELL_WRECKING_BALL_BREAK   = 147906,
    SPELL_WRECKING_BALL_LINE    = 147946        // the marks on his way
};

enum ThokTexts
{
    TEXT_LEERS                  = 0,
    TEXT_BLOOD_FRENZY           = 1,

    TEXT_JAILER                 = 0,
    TEXT_PRISONER_FREE          = 0,
    TEXT_AKOLIK_LIGHT           = 1,
    TEXT_AKOLIK_DEATH           = 2
};

enum ThokEvents
{
    EVENT_BERSERK               = 1,
    EVENT_SHOCK_BLAST,
    EVENT_SCREECH,
    EVENT_ROAR,
    EVENT_TAIL_LASH,
    EVENT_BLOOD,
    EVENT_BATS,
    EVENT_YETI
};

enum ThokActions
{
    ACTION_NEW_JAILER           = ACTION_PART_3 + 20,       // to Thok: a key is lost
    ACTION_OPEN_NEXT_PRISON,                                // to Thok: nobody is there to use the key
    ACTION_SET_FREE,                                        // to a prisoner, a captive, a bat, the yeti
    ACTION_SEND_HOME,                                       // to the same after a wipe
    ACTION_EAT_PRISONER                                     // to Thok, + the place in Prisoners
};

struct PrisonerRow
{
    uint32 entry;
    uint32 captives;
    uint32 prisons[2];
    uint32 call;                // draws Thok to him
    uint32 breath;              // what Thok gets from him
    uint32 pustules;
};

uint8 const PrisonerCount = 3;

PrisonerRow const Prisoners[PrisonerCount] =
{
    { NPC_AKOLIK, NPC_SKUMBLADE_CAPTIVE, { GO_SAUROK_PRISON, GO_SAUROK_PRISON_2 },
        SPELL_AKOLIKS_INCANTATION, SPELL_ACID_BREATH, SPELL_ACID_PUSTULES },
    { NPC_WATERSPEAKER_GORAI, NPC_INKGILL_CAPTIVE, { GO_JINYU_PRISON, GO_JINYU_PRISON_2 },
        SPELL_WATER_OF_PURITY, SPELL_FREEZING_BREATH, SPELL_FROST_PUSTULES },
    { NPC_MONTAK, NPC_GAI_CHO_REFUGEE, { GO_YAUNGOL_PRISON, GO_YAUNGOL_PRISON_2 },
        SPELL_FIRE_OF_THE_SPIRITS, SPELL_SCORCHING_BREATH, SPELL_FIRE_PUSTULES }
};

Position const ArenaCenter      = { 1205.48f, -5110.47f, -289.94f, 0.58f };
Position const WaitingPlace     = { 1147.80f, -5152.43f, -290.46f, 0.63f };
Position const JailerEntrance   = { 1290.97f, -5053.41f, -291.00f, 3.80f };

// The jailers of the menagerie run to their posts before the prisons when Thok comes out.
Position const JailerPosts[] =
{
    { 1156.92f, -5143.96f, -289.94f, 3.76f },
    { 1178.54f, -5152.20f, -289.94f, 3.71f },
    { 1157.58f, -5122.87f, -289.94f, 3.71f },
    { 1168.65f, -5122.97f, -289.94f, 3.71f },
    { 1182.60f, -5142.66f, -289.94f, 3.71f }
};

float const ArenaRadius         = 145.0f;
float const ClumpRadius         = 10.0f;
float const FrenzyRunRate       = 0.45f;        // of a player's run; a fifth (heroic: three tenths) more every 5 s

uint8 const LastBlastStage      = 7;            // from this screech on he only screeches

// Energy per half second by the number of screeches so far.
uint8 const EnergyByScreech[]   = { 4, 5, 8, 13, 18, 25, 25, 25, 50 };

// Everything of this fight that would stay on a player.
uint32 const FightAuras[] =
{
    SPELL_BLOODIED, SPELL_PANIC, SPELL_FIXATE, SPELL_ACID_BREATH, SPELL_CORROSIVE_BLOOD, SPELL_FREEZING_BREATH,
    SPELL_ICY_BLOOD, SPELL_FROZEN_SOLID, SPELL_SCORCHING_BREATH, SPELL_BURNING_GROUND, SPELL_SKELETON_KEY,
    SPELL_FLAME_COATING
};

bool IsFighting(WorldObject const* object)
{
    InstanceScript* instance = object->GetInstanceScript();
    return instance && instance->GetBossState(DATA_THOK) == IN_PROGRESS;
}

PrisonerRow const* FindPrisoner(uint32 entry)
{
    for (PrisonerRow const& row : Prisoners)
        if (row.entry == entry || row.captives == entry || row.prisons[0] == entry || row.prisons[1] == entry)
            return &row;

    return nullptr;
}

void ActAll(Creature* source, uint32 entry, int32 action)
{
    std::list<Creature*> creatures;
    source->GetCreatureListWithEntryInGrid(creatures, entry, 400.0f);
    for (Creature* creature : creatures)
        if (creature->IsAIEnabled)
            creature->AI()->DoAction(action);
}

void SetCage(Creature* source, uint32 entry, bool isOpen)
{
    if (GameObject* cage = source->FindNearestGameObject(entry, 400.0f))
        cage->SetGoState(isOpen ? GO_STATE_ACTIVE : GO_STATE_READY);
}

// Runs straight ahead; the ramps out of the cages have no way the server knows.
void RunStraight(Creature* creature, Position const& place)
{
    creature->SetWalk(false);
    creature->GetMotionMaster()->MovePoint(0, place, FORCED_MOVEMENT_RUN, 0.0f, false);
}
}

// 71529 - Thok the Bloodthirsty
struct boss_soo_thok : public SoOBossAI
{
    boss_soo_thok(Creature* creature) : SoOBossAI(creature, DATA_THOK, ArenaCenter, ArenaRadius)
    {
        scheduler.ClearValidator();
        me->setActive(true);
    }

    void Reset() override
    {
        BossAI::Reset();
        _stage = STAGE_SCREECH;
        _screeches = 0;
        _energy = 0;
        _breath = SPELL_FEARSOME_ROAR;
        _food = nullptr;
        _fixated.Clear();
        _halfTime = 0;
        _waitTime = 0;
        _frenzyTime = 0;
        _tombs.clear();
        SetEnergy(me, 0);
        me->SetSpeed(MOVE_RUN, me->GetCreatureTemplate()->speed_run, true);
        me->SetReactState(REACT_DEFENSIVE);

        // Behind his door nobody can touch him. Once he is out he waits at his place, also after a restart.
        if (instance->GetData(DATA_THOK_PRE_EVENT) != DONE)
            me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_IMMUNE_TO_PC);
        else if (!_isOut)
            scheduler.Schedule(1500ms, [this](TaskContext /*context*/)
            {
                me->NearTeleportTo(WaitingPlace.GetPositionX(), WaitingPlace.GetPositionY(),
                    WaitingPlace.GetPositionZ(), WaitingPlace.GetOrientation());
                Arrive();
            });
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_START_INTRO:
                ComeOut();
                break;
            case ACTION_NEW_JAILER:
                if (_stage == STAGE_FRENZY && IsFighting(me))
                    SummonJailer();
                break;
            case ACTION_OPEN_NEXT_PRISON:
                OpenNextPrison();
                break;
            default:
                if (action >= ACTION_EAT_PRISONER && action < ACTION_EAT_PRISONER + PrisonerCount)
                    GoForFood(Prisoners[action - ACTION_EAT_PRISONER]);
                break;
        }
    }

    uint32 GetData(uint32 /*type*/) const override { return _stage == STAGE_FRENZY; }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == POINT_WAITING)
            Arrive();
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        if (instance->GetBossState(DATA_THOK) != IN_PROGRESS)
            return;

        me->SetReactState(REACT_AGGRESSIVE);
        RemoveAuraFor(me, SPELL_CHAINED);
        DoCastSelf(SPELL_KILL_JAILERS, true);
        // After a crash the prisons may be empty.
        SendPrisonersHome();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        events.ScheduleEvent(EVENT_BERSERK, Milliseconds(GetTimeLimit(me->GetMap(), 10 * MINUTE * IN_MILLISECONDS)));
        events.ScheduleEvent(EVENT_SHOCK_BLAST, 2s);
        events.ScheduleEvent(EVENT_TAIL_LASH, 10s);
        events.ScheduleEvent(EVENT_ROAR, 12s);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        EndFight();
        me->RemoveAllAuras();
        me->SetReactState(REACT_DEFENSIVE);
        SendPrisonersHome();
        BossAI::EnterEvadeMode(why);
    }

    void JustReachedHome() override
    {
        BossAI::JustReachedHome();
        Arrive();
    }

    void JustDied(Unit* killer) override
    {
        BossAI::JustDied(killer);
        EndFight();
        for (uint32 entry : { NPC_CAPTIVE_CAVE_BAT, NPC_STARVED_YETI })
        {
            std::list<Creature*> creatures;
            me->GetCreatureListWithEntryInGrid(creatures, entry, 400.0f);
            for (Creature* creature : creatures)
                creature->DespawnOrUnsummon();
        }
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
        if (summon->GetEntry() == NPC_KORKRON_JAILER)
            DoZoneInCombat(summon);
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        if (summon->GetEntry() == NPC_ICE_TOMB)
            BreakTomb(summon->GetGUID());
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
        if (!me->IsInCombat())
        {
            // The last of them has fallen: nothing else sends him home.
            if (me->IsEngaged())
                EnterEvadeMode(EVADE_REASON_NO_HOSTILES);
            else
                WaitForBots(diff);
            return;
        }

        if (IsAbandoned(diff))
        {
            EnterEvadeMode(EVADE_REASON_NO_HOSTILES);
            return;
        }

        // In the frenzy he does not care who threatens him.
        if (_stage == STAGE_SCREECH && !UpdateVictim())
            return;

        _halfTime += diff;
        while (_halfTime >= 500)
        {
            _halfTime -= 500;
            UpdateHalfSecond();
            if (!me->IsInCombat())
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

        if (_stage == STAGE_SCREECH)
            DoMeleeAttackIfReady();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_BERSERK:
                DoCastSelf(SPELL_BERSERK, true);
                break;
            case EVENT_SHOCK_BLAST:
                if (CanBlast())
                    DoCastSelf(SPELL_SHOCK_BLAST, true);
                events.Repeat(2500ms);
                break;
            case EVENT_SCREECH:
                if (DoCastSelf(SPELL_DEAFENING_SCREECH) != SPELL_CAST_OK)
                {
                    events.Repeat(500ms);
                    break;
                }
                events.RescheduleEvent(EVENT_SHOCK_BLAST, 2500ms);
                if (CanBlast() && events.GetTimeUntilEvent(EVENT_ROAR) < 1500ms)
                    events.RescheduleEvent(EVENT_ROAR, 1500ms);
                break;
            case EVENT_ROAR:
                DoCastVictim(_breath);
                events.Repeat(11s);
                break;
            case EVENT_TAIL_LASH:
                LashTail();
                events.Repeat(10s);
                break;
            case EVENT_BLOOD:
                if (CanBlast())
                    SpillBlood();
                events.Repeat(9500ms);
                break;
            case EVENT_BATS:
                for (uint32 cage : { GO_BAT_CAGE_1, GO_BAT_CAGE_2, GO_BAT_CAGE_3, GO_BAT_CAGE_4 })
                    SetCage(me, cage, true);
                ActAll(me, NPC_CAPTIVE_CAVE_BAT, ACTION_SET_FREE);
                break;
            case EVENT_YETI:
                SetCage(me, GO_YETI_CAGE, true);
                ActAll(me, NPC_STARVED_YETI, ACTION_SET_FREE);
                break;
            default:
                break;
        }
    }

private:
    enum Stages : uint8
    {
        STAGE_SCREECH,          // he fills his energy and screeches
        STAGE_ROAR,             // he has smelled blood
        STAGE_FRENZY,           // he hunts
        STAGE_FEED              // he runs for a prisoner and eats him
    };

    enum Points : uint32 { POINT_WAITING = 1 };

    struct Tomb
    {
        ObjectGuid tomb;
        ObjectGuid player;
        uint32 age = 0;         // half seconds
    };

    // ------------------------------------------------- before the fight

    void ComeOut()
    {
        if (instance->GetData(DATA_THOK_PRE_EVENT) == DONE)
            return;

        // The door follows the event; both groups of beasts wake up with him.
        instance->SetData(DATA_THOK_PRE_EVENT, DONE);
        _isOut = true;
        SendAction(me->FindNearestCreature(NPC_STARVED_YETI_TRASH, 400.0f), ACTION_START_INTRO);
        SendAction(me->FindNearestCreature(NPC_ENRAGED_MUSHAN_BEAST, 400.0f), ACTION_START_INTRO);
        me->SetWalk(false);
        me->GetMotionMaster()->MovePoint(POINT_WAITING, WaitingPlace, FORCED_MOVEMENT_RUN, 0.0f, false);

        std::list<Creature*> jailers;
        me->GetCreatureListWithEntryInGrid(jailers, NPC_KORKRON_JAILER_TRASH, 300.0f);
        std::size_t post = 0;
        for (Creature* jailer : jailers)
            if (post < std::size(JailerPosts) && jailer->IsAlive() && jailer->GetExactDist2d(WaitingPlace) > 80.0f)
            {
                jailer->SetWalk(false);
                jailer->GetMotionMaster()->MovePoint(0, JailerPosts[post++]);
            }
    }

    // He stands in the chains of the two Tesla coils until somebody attacks him.
    void Arrive()
    {
        if (IsFighting(me) || !me->IsAlive())
            return;

        _isOut = true;
        me->SetHomePosition(WaitingPlace);
        me->SetFacingTo(WaitingPlace.GetOrientation());
        me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_IMMUNE_TO_PC);
        DoCastSelf(SPELL_CHAINED, true);
        std::list<Creature*> coils;
        me->GetCreatureListWithEntryInGrid(coils, NPC_TESLA_COIL, 200.0f);
        for (Creature* coil : coils)
            coil->CastSpell(me, SPELL_LIGHTNING_CHAIN, false);
    }

    void WaitForBots(uint32 diff)
    {
        _waitTime += diff;
        if (_waitTime < IN_MILLISECONDS)
            return;

        _waitTime = 0;
        if (!_isOut || me->HasUnitFlag(UNIT_FLAG_NON_ATTACKABLE) || !IsRaidOfBots(me->GetMap()))
        {
            _botSeconds = 0;
            return;
        }

        std::vector<Player*> const fighters = GetFighters(me->GetMap(), me->GetPosition(), 70.0f);
        _botSeconds = fighters.empty() ? 0 : _botSeconds + 1;
        if (_botSeconds >= 20)
        {
            _botSeconds = 0;
            AttackStart(fighters.front());
        }
    }

    // ------------------------------------------------- the screech

    bool CanBlast() const { return _stage == STAGE_SCREECH && _screeches <= LastBlastStage; }

    void UpdateHalfSecond()
    {
        UpdateTombs();
        if (_stage == STAGE_SCREECH)
        {
            if (SmellsBlood())
            {
                StartFrenzy();
                return;
            }

            if (_energy < 100)
            {
                _energy += EnergyByScreech[std::min<std::size_t>(_screeches, std::size(EnergyByScreech) - 1)];
                SetEnergy(me, _energy);
                if (_energy >= 100)
                    events.ScheduleEvent(EVENT_SCREECH, 500ms);
            }
            RelieveTank(me, _breath == SPELL_FEARSOME_ROAR ? uint32(SPELL_PANIC) : _breath, 2, ArenaRadius);
        }
        else if (_stage == STAGE_FRENZY)
            Hunt();
        else if (_stage == STAGE_FEED)
            Feed();
    }

public:
    // The screech is out: the next one comes sooner.
    void OnSpellCast(SpellInfo const* spell) override
    {
        BossAI::OnSpellCast(spell);
        if (spell->Id != SpellFor(me, SPELL_DEAFENING_SCREECH))
            return;

        ++_screeches;
        _energy = 0;
        SetEnergy(me, 0);
    }

private:
    // Enough of them bleed, and they stand close together.
    bool SmellsBlood()
    {
        std::vector<Player*> const fighters = GetFighters(me->GetMap(), ArenaCenter, ArenaRadius);
        std::vector<Player*> bloodied;
        for (Player* player : fighters)
        {
            if (player->HealthAbovePct(50))
                continue;

            HoldAura(player, player, SPELL_BLOODIED, 1500ms);
            bloodied.push_back(player);
        }

        std::size_t const needed = Is25ManRaid() ? 15 : 5;
        if (bloodied.size() < needed)
            return false;

        return std::any_of(bloodied.begin(), bloodied.end(), [&bloodied, needed](Player* middle)
        {
            return std::size_t(std::count_if(bloodied.begin(), bloodied.end(), [middle](Player* player)
            {
                return IsBot(player) || player->IsWithinDist2d(middle, ClumpRadius);
            })) >= needed;
        });
    }

    // Everybody behind him.
    void LashTail()
    {
        for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), 35.0f))
        {
            if (me->HasInArc(1.4f * float(M_PI), player))
                continue;

            StrikeSparing(me, player, SPELL_TAIL_LASH, 20);
            if (player->IsAlive())
                me->AddAura(SpellFor(me, SPELL_TAIL_LASH), player);
        }
    }

    // His blood after the first meal, by what he has eaten.
    void SpillBlood()
    {
        bool const isBig = Is25ManRaid();
        if (_breath == SPELL_ACID_BREATH)
        {
            for (Player* player : PickVictims(me, ArenaRadius, isBig ? 7 : 2))
            {
                StrikeSparing(me, player, SPELL_CORROSIVE_BLOOD, 25);
                Aura* acid = player->IsAlive() ? me->AddAura(SpellFor(me, SPELL_CORROSIVE_BLOOD), player) : nullptr;
                // It is there to be dispelled.
                if (acid && IsBot(player))
                    acid->SetDuration(6 * IN_MILLISECONDS);
            }
        }
        else if (_breath == SPELL_FREEZING_BREATH)
        {
            for (Player* player : PickVictims(me, ArenaRadius, isBig ? 8 : 4))
            {
                StrikeSparing(me, player, SPELL_ICY_BLOOD, 20);
                if (player->IsAlive())
                    me->AddAura(SpellFor(me, SPELL_ICY_BLOOD), player);
            }
        }
        else if (_breath == SPELL_SCORCHING_BREATH)
            for (Player* player : PickVictims(me, ArenaRadius, isBig ? 5 : 2))
                BurnGround(player->GetPosition());
    }

    // The ground burns for a long time. The area of Burning Blood shows the fire and does nothing itself. A bot is only
    // burnt while the fire is new.
    void BurnGround(Position const& place)
    {
        for (Player* player : GetFighters(me->GetMap(), place, 4.0f))
            StrikeSparing(me, player, SPELL_BURNING_BLOOD, 20);

        Creature* fire = PlaceMark(me, place, Is25ManRaid() ? 90s : 240s, SPELL_BURNING_BLOOD);
        if (!fire)
            return;

        uint32 seconds = 0;
        Pulse(fire, 1s, [seconds](Unit* mark) mutable
        {
            if (++seconds < 2)
                return true;

            for (Player* player : GetFighters(mark->GetMap(), mark->GetPosition(), 4.0f))
            {
                if (!IsBot(player))
                    HoldAura(mark, player, SPELL_BURNING_GROUND, 2500ms);
                else if (seconds <= 4)
                    StrikeSparing(mark, player, SPELL_BURNING_GROUND, 5);
            }
            return true;
        });
    }

    // ------------------------------------------------- ice tombs

    // Five layers of frost, of his breath or of his blood, make a tomb of ice.
    void UpdateTombs()
    {
        if (_breath == SPELL_FREEZING_BREATH)
            for (Player* player : GetFighters(me->GetMap(), ArenaCenter, ArenaRadius))
                for (uint32 frost : { SPELL_FREEZING_BREATH, SPELL_ICY_BLOOD })
                    if (Aura const* aura = GetAuraFor(player, frost))
                        if (aura->GetStackAmount() >= 5)
                        {
                            RemoveAuraFor(player, frost);
                            RaiseTomb(player);
                            break;
                        }

        // Copies: breaking a tomb changes the list.
        std::vector<ObjectGuid> broken;
        for (Tomb& tomb : _tombs)
        {
            Player* player = ObjectAccessor::GetPlayer(*me, tomb.player);
            if (!player || !player->IsAlive() || (++tomb.age >= 20 && IsBot(player)))
                broken.push_back(tomb.tomb);
        }
        for (ObjectGuid const& guid : broken)
            BreakTomb(guid);
    }

    void RaiseTomb(Player* player)
    {
        if (HasAuraFor(player, SPELL_FROZEN_SOLID))
            return;

        Creature* tomb = me->SummonCreature(NPC_ICE_TOMB, player->GetPosition(), TEMPSUMMON_CORPSE_TIMED_DESPAWN, 500);
        if (!tomb)
            return;

        tomb->SetReactState(REACT_PASSIVE);
        tomb->SetCombatMovement(false);
        tomb->RemoveUnitFlag(UNIT_FLAG_PACIFIED);
        // The ice itself is an object; the creature is what can be hit.
        tomb->SummonGameObject(GO_THOK_ICE_TOMB, player->GetPositionX(), player->GetPositionY(), player->GetPositionZ(),
            0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0);
        me->AddAura(SpellFor(me, SPELL_FROZEN_SOLID), player);
        _tombs.push_back({ tomb->GetGUID(), player->GetGUID() });
        for (Player* other : GetFighters(me->GetMap(), ArenaCenter, ArenaRadius))
            if (other != player)
                tomb->EngageWithTarget(other);
    }

    void BreakTomb(ObjectGuid const& guid)
    {
        auto const tomb = std::find_if(_tombs.begin(), _tombs.end(), [&guid](Tomb const& candidate)
        {
            return candidate.tomb == guid;
        });
        if (tomb == _tombs.end())
            return;

        if (Player* player = ObjectAccessor::GetPlayer(*me, tomb->player))
            RemoveAuraFor(player, SPELL_FROZEN_SOLID);
        _tombs.erase(tomb);
        if (Creature* ice = me->GetMap()->GetCreature(guid))
        {
            ice->RemoveAllGameObjects();
            ice->DespawnOrUnsummon(500ms);
        }
    }

    // ------------------------------------------------- the hunt

    void StartFrenzy()
    {
        _stage = STAGE_ROAR;
        _screeches = 0;
        _energy = 0;
        SetEnergy(me, 0);
        DCPandaria::SayIfText(me, TEXT_BLOOD_FRENZY);
        me->InterruptNonMeleeSpells(false);
        RemoveAuraFor(me, SPELL_ACCELERATION);
        RemoveAuraFromPlayers(me, SPELL_BLOODIED);
        for (uint32 eventId : { EVENT_SHOCK_BLAST, EVENT_SCREECH, EVENT_ROAR, EVENT_TAIL_LASH, EVENT_BLOOD })
            events.CancelEvent(eventId);

        Unit* victim = me->GetVictim();
        me->SetReactState(REACT_PASSIVE);
        if (victim)
            FaceNow(me, victim);
        me->AttackStop();
        me->GetMotionMaster()->Clear();
        me->StopMoving();
        DoCastSelf(SPELL_BLOOD_FRENZY_ROAR, true);
        SummonJailer();

        scheduler.Schedule(3s, [this](TaskContext /*context*/)
        {
            if (_stage != STAGE_ROAR || !me->IsInCombat())
                return;

            _stage = STAGE_FRENZY;
            _frenzyTime = 0;
            _lastBite = 0;
            DoCastSelf(SPELL_BLOOD_FRENZY, true);
            Fixate();
        });
    }

    void SummonJailer()
    {
        me->SummonCreature(NPC_KORKRON_JAILER, JailerEntrance, TEMPSUMMON_MANUAL_DESPAWN);
    }

    // Somebody else than the last one, and no tank if there is anybody else.
    void Fixate()
    {
        ObjectGuid const last = _fixated;
        if (Player* player = ObjectAccessor::GetPlayer(*me, last))
            RemoveAuraFor(player, SPELL_FIXATE);

        Player* next = nullptr;
        for (Player* player : PickVictims(me, ArenaRadius, 40, SPELL_FROZEN_SOLID))
            if (player->GetGUID() != last)
            {
                next = player;
                break;
            }
        if (!next)
            next = ObjectAccessor::GetPlayer(*me, last);
        if (!next || !next->IsAlive())
        {
            _fixated.Clear();
            return;
        }

        _fixated = next->GetGUID();
        me->AddAura(SpellFor(me, SPELL_FIXATE), next);
        me->Attack(next, false);
        me->GetMotionMaster()->MoveChase(next);
        UpdateFrenzySpeed();
    }

    void UpdateFrenzySpeed()
    {
        float const step = IsHeroic() ? 0.3f : 0.2f;
        me->SetSpeed(MOVE_RUN, FrenzyRunRate * (1.0f + step * (_frenzyTime / 10)));
    }

    // Twice a second: who is in his maw is eaten.
    void Hunt()
    {
        ++_frenzyTime;
        // His own aura counts the steps up; the speed is set after it, because the core works it out anew each time.
        UpdateFrenzySpeed();

        // The key would stay on a body: the next jailer brings another one.
        for (auto const& ref : me->GetMap()->GetPlayers())
            if (Player* player = ref.GetSource())
                if (!player->IsAlive() && player->HasAura(SPELL_SKELETON_KEY))
                    player->RemoveAurasDueToSpell(SPELL_SKELETON_KEY);

        Player* target = ObjectAccessor::GetPlayer(*me, _fixated);
        if (!target || !target->IsAlive() || !HasAuraFor(target, SPELL_FIXATE))
        {
            Fixate();
            return;
        }

        // His head is as far in front of him as his combat reach goes; there he also stops when he runs after somebody.
        bool hasEaten = false;
        for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), me->GetCombatReach() + 10.0f))
        {
            if (!me->IsWithinMeleeRange(player) || !me->HasInArc(float(M_PI) / 4.0f, player))
                continue;

            if (!IsBot(player))
            {
                StrikeFor(me, player, SPELL_DEVOUR, int32(player->GetMaxHealth() * 3));
                player->CastSpell(player, SPELL_MEAT_EXPLOSION, true);
                hasEaten |= player == target;
            }
            // A bot does not run: he bites it and goes on.
            else if (player == target && _frenzyTime >= _lastBite + 6)
            {
                _lastBite = _frenzyTime;
                StrikeFor(me, player, SPELL_DEVOUR,
                    int32(std::min(player->CountPctFromMaxHealth(33), player->CountPctFromCurHealth(70))));
                hasEaten = true;
            }
        }

        if (hasEaten)
            Fixate();
    }

    void OpenNextPrison()
    {
        if (_stage != STAGE_FRENZY)
            return;

        for (PrisonerRow const& row : Prisoners)
            if (Creature* prisoner = FindPrisonerCreature(row))
                if (prisoner->IsAlive() && prisoner->HasUnitFlag(UNIT_FLAG_PACIFIED))
                {
                    for (uint32 prison : row.prisons)
                        SetCage(me, prison, true);
                    SendAction(prisoner, ACTION_SET_FREE);
                    return;
                }
    }

    Creature* FindPrisonerCreature(PrisonerRow const& row) const
    {
        return FindCreature(instance, row.entry == NPC_AKOLIK ? DATA_AKOLIK : row.entry == NPC_MONTAK ? DATA_MONTAK
            : DATA_GORAI);
    }

    // A prisoner calls him: he leaves everybody alone and runs there.
    void GoForFood(PrisonerRow const& row)
    {
        Creature* prisoner = FindPrisonerCreature(row);
        if ((_stage != STAGE_FRENZY && _stage != STAGE_ROAR) || !prisoner || !prisoner->IsAlive())
            return;

        _stage = STAGE_FEED;
        _food = &row;
        _feedTime = 0;
        DCPandaria::SayIfText(me, TEXT_LEERS, prisoner);
        if (Player* player = ObjectAccessor::GetPlayer(*me, _fixated))
            RemoveAuraFor(player, SPELL_FIXATE);
        _fixated.Clear();
        RemoveAuraFor(me, SPELL_BLOOD_FRENZY);
        RemoveAuraFor(me, SPELL_BLOOD_FRENZY_SPEED);
        me->AttackStop();
        me->SetSpeed(MOVE_RUN, 1.8f, true);
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MovePoint(0, prisoner->GetPosition());
    }

    void Feed()
    {
        Creature* prisoner = _food ? FindPrisonerCreature(*_food) : nullptr;
        // Half a minute is more than he needs across the whole hall.
        if (prisoner && prisoner->IsAlive() && !me->IsWithinDist2d(prisoner, 1.0f) && ++_feedTime < 60)
            return;

        if (prisoner && prisoner->IsAlive())
        {
            if (prisoner->GetEntry() == NPC_AKOLIK)
                DCPandaria::SayIfText(prisoner, TEXT_AKOLIK_DEATH);
            prisoner->CastSpell(prisoner, SPELL_MEAT_EXPLOSION, true);
            Unit::Kill(me, prisoner);
        }

        _stage = STAGE_SCREECH;
        if (_food)
        {
            for (uint32 pustules : { SPELL_ACID_PUSTULES, SPELL_FROST_PUSTULES, SPELL_FIRE_PUSTULES })
                RemoveAuraFor(me, pustules);
            DoCastSelf(_food->pustules, true);
            _breath = _food->breath;
        }
        if (IsHeroic())
            DoCastSelf(SPELL_MENDING, true);

        me->SetSpeed(MOVE_RUN, me->GetCreatureTemplate()->speed_run, true);
        me->SetReactState(REACT_AGGRESSIVE);
        me->GetMotionMaster()->Clear();
        DoZoneInCombat(me);
        events.ScheduleEvent(EVENT_SHOCK_BLAST, 3s);
        events.ScheduleEvent(EVENT_ROAR, 14s);
        events.ScheduleEvent(EVENT_TAIL_LASH, 10s);
        events.ScheduleEvent(EVENT_BLOOD, 9500ms);
        if (IsHeroic() && _food && _food->entry == NPC_AKOLIK)
            events.ScheduleEvent(EVENT_BATS, 16s);
        else if (IsHeroic() && _food && _food->entry == NPC_WATERSPEAKER_GORAI)
            events.ScheduleEvent(EVENT_YETI, 16s);
        _food = nullptr;
    }

    // ------------------------------------------------- the end

    void SendPrisonersHome()
    {
        for (PrisonerRow const& row : Prisoners)
        {
            for (uint32 entry : { row.entry, row.captives })
                ActAll(me, entry, ACTION_SEND_HOME);
            for (uint32 prison : row.prisons)
                SetCage(me, prison, false);
        }

        for (uint32 entry : { NPC_CAPTIVE_CAVE_BAT, NPC_STARVED_YETI })
            ActAll(me, entry, ACTION_SEND_HOME);
        for (uint32 cage : { GO_BAT_CAGE_1, GO_BAT_CAGE_2, GO_BAT_CAGE_3, GO_BAT_CAGE_4, GO_YETI_CAGE })
            SetCage(me, cage, false);
    }

    void EndFight()
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        _stage = STAGE_SCREECH;
        _tombs.clear();
        summons.DespawnAll();
        for (uint32 aura : FightAuras)
            RemoveAuraFromPlayers(me, aura);
    }

    Stages _stage = STAGE_SCREECH;
    PrisonerRow const* _food = nullptr;
    uint32 _breath = SPELL_FEARSOME_ROAR;
    uint32 _screeches = 0;
    int32 _energy = 0;
    uint32 _halfTime = 0;
    uint32 _waitTime = 0;
    uint32 _botSeconds = 0;
    uint32 _frenzyTime = 0;         // half seconds
    uint32 _lastBite = 0;           // the same clock
    uint32 _feedTime = 0;           // half seconds
    bool _isOut = false;
    ObjectGuid _fixated;
    std::vector<Tomb> _tombs;
};

// 71658 - Kor'kron Jailer: brings the key
struct npc_soo_thok_jailer : public ScriptedAI
{
    npc_soo_thok_jailer(Creature* creature) : ScriptedAI(creature)
    {
        scheduler.ClearValidator();
        me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_KNOCK_BACK, true);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        DCPandaria::SayIfText(me, TEXT_JAILER);
        events.ScheduleEvent(1, 7500ms);
        if (InstanceScript* instance = me->GetInstanceScript())
            instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    // He lies down and keeps the key until somebody takes it.
    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*mask*/) override
    {
        if (_isDown)
        {
            damage = 0;
            return;
        }

        if (damage < me->GetHealth())
            return;

        damage = 0;
        _isDown = true;
        events.Reset();
        YieldFight(me);
        me->SetHealth(1);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        me->SetFaction(FACTION_FRIENDLY);
        me->SetNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
        DoCastSelf(SPELL_FEIGN_DEATH, true);
        if (InstanceScript* instance = me->GetInstanceScript())
            instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        scheduler.Schedule(HasHuman(me->GetMap(), ArenaCenter, ArenaRadius) ? 20s : 3s, [this](TaskContext /*context*/)
        {
            if (!TakeKey())
                return;

            if (InstanceScript* instance = me->GetInstanceScript())
                SendAction(FindCreature(instance, DATA_THOK), ACTION_OPEN_NEXT_PRISON);
        });
    }

    void OnSpellClick(Unit* clicker, bool& /*result*/) override
    {
        Player* player = clicker->ToPlayer();
        if (player && player->IsAlive() && _isDown && TakeKey())
            player->AddAura(SPELL_SKELETON_KEY, player);
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
        if (_isDown || !UpdateVictim())
            return;

        events.Update(diff);
        if (events.ExecuteEvent())
        {
            DoCastSelf(SPELL_JAILER_ENRAGE);
            events.ScheduleEvent(1, 13s);
        }

        DoMeleeAttackIfReady();
    }

private:
    bool TakeKey()
    {
        if (_isTaken)
            return false;

        _isTaken = true;
        me->RemoveNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
        me->DespawnOrUnsummon(5s);
        return true;
    }

    bool _isDown = false;
    bool _isTaken = false;
};

// Whoever sits in a cage until Thok's fight opens it: the prisoners and, heroic, the beasts.
struct ThokInmateAI : public ScriptedAI
{
    ThokInmateAI(Creature* creature) : ScriptedAI(creature)
    {
        scheduler.ClearValidator();
        // A wipe has to find the body, or the beast is missing in the next try.
        me->SetCorpseDelay(HOUR);
    }

    void Reset() override
    {
        scheduler.CancelAll();
        _isFree = false;
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UNIT_FLAG_PACIFIED | UNIT_FLAG_NON_ATTACKABLE);
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_SET_FREE && !_isFree && me->IsAlive())
        {
            _isFree = true;
            SetFree();
        }
        else if (action == ACTION_SEND_HOME)
        {
            if (!me->IsAlive())
                me->Respawn(true);

            me->RemoveAllAuras();
            me->CombatStop(true);
            me->GetThreatMgr().ClearAllThreat();
            if (IsEngaged())
                EngagementOver();
            me->GetMotionMaster()->Clear();
            me->SetFullHealth();
            Position const& home = me->GetHomePosition();
            if (me->GetExactDist(home) > 1.0f)
                me->NearTeleportTo(home.GetPositionX(), home.GetPositionY(), home.GetPositionZ(),
                    home.GetOrientation());
            me->LoadCreaturesAddon(true);
            Reset();
        }
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        if (!IsFighting(me))
            ScriptedAI::EnterEvadeMode(why);
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
        if (UpdateVictim())
            DoMeleeAttackIfReady();
    }

protected:
    virtual void SetFree() = 0;

    void Fight()
    {
        me->RemoveUnitFlag(UNIT_FLAG_PACIFIED | UNIT_FLAG_NON_ATTACKABLE);
        me->SetReactState(REACT_AGGRESSIVE);
        DoZoneInCombat(me);
        if (Player* target = PickFighter(me->GetMap(), ArenaCenter, ArenaRadius))
            AttackStart(target);
    }

    bool _isFree = false;
};

// 71742 - Akolik, 71749 - Waterspeaker Gorai, 71763 - Montak
struct npc_soo_thok_prisoner : public ThokInmateAI
{
    npc_soo_thok_prisoner(Creature* creature) : ThokInmateAI(creature)
    {
        me->SetCombatMovement(false);
    }

protected:
    // He runs out into the hall with his people, helps the raid and calls Thok.
    void SetFree() override
    {
        PrisonerRow const* row = FindPrisoner(me->GetEntry());
        if (!row)
            return;

        // The flag also tells the others who is still behind bars.
        me->RemoveUnitFlag(UNIT_FLAG_PACIFIED);
        DCPandaria::SayIfText(me, TEXT_PRISONER_FREE);
        ActAll(me, row->captives, ACTION_SET_FREE);
        float const distance = std::min(70.0f, me->GetExactDist2d(ArenaCenter) - 5.0f);
        Position goal = PointFrom(me->GetPosition(), distance, me->GetAngle(&ArenaCenter));
        goal.m_positionZ = ArenaCenter.GetPositionZ();
        RunStraight(me, goal);
        HelpTheRaid();

        uint32 const call = row->call;
        int32 const action = ACTION_EAT_PRISONER + int32(row - Prisoners);
        Milliseconds const way(1000 + uint32(distance * 1000.0f / 8.0f));
        scheduler.Schedule(way, [this, call, action](TaskContext context)
        {
            if (me->GetEntry() == NPC_AKOLIK)
                DCPandaria::SayIfText(me, TEXT_AKOLIK_LIGHT);
            DoCastSelf(call);
            context.Schedule(5200ms, [this, action](TaskContext /*context*/)
            {
                if (InstanceScript* instance = me->GetInstanceScript())
                    SendAction(FindCreature(instance, DATA_THOK), action);
            });
        });
    }

private:
    void HelpTheRaid()
    {
        if (me->GetEntry() == NPC_WATERSPEAKER_GORAI)
            scheduler.Schedule(1s, [this](TaskContext context)
            {
                for (Player* player : GetFighters(me->GetMap(), ArenaCenter, ArenaRadius))
                    player->CastSpell(player, SPELL_RESTORATIVE_WATERS, true);
                if (context.GetRepeatCounter() < 9)
                    context.Repeat(1s);
            });
        else if (me->GetEntry() == NPC_MONTAK)
            for (Player* player : GetFighters(me->GetMap(), ArenaCenter, ArenaRadius))
                me->AddAura(SpellFor(me, SPELL_FLAME_COATING), player);
    }
};

// 71744 - Skumblade Captive, 71753 - Inkgill Captive, 71764 - Gai-Cho Refugee: they do not live long outside
struct npc_soo_thok_captive : public ThokInmateAI
{
    npc_soo_thok_captive(Creature* creature) : ThokInmateAI(creature)
    {
        me->SetCombatMovement(false);
    }

protected:
    void SetFree() override
    {
        Position goal = PointFrom(me->GetPosition(), 60.0f, me->GetAngle(&ArenaCenter));
        goal.m_positionZ = ArenaCenter.GetPositionZ();
        RunStraight(me, goal);
        scheduler.Schedule(9s, [this](TaskContext /*context*/)
        {
            DoCastSelf(SPELL_CAPTIVE_DIES, true);
        });
    }
};

// 73522 - Captive Cave Bat (heroic)
struct npc_soo_thok_cave_bat : public ThokInmateAI
{
    npc_soo_thok_cave_bat(Creature* creature) : ThokInmateAI(creature) { }

protected:
    void SetFree() override
    {
        Position goal = PointFrom(me->GetPosition(), 45.0f, me->GetOrientation());
        goal.m_positionZ = ArenaCenter.GetPositionZ() + 5.0f;
        RunStraight(me, goal);
        uint32 const frenzyPct = urand(5, 30);
        scheduler.Schedule(6s, [this](TaskContext /*context*/) { Fight(); });
        // Wounded it drinks from everybody.
        scheduler.Schedule(7s, [this, frenzyPct](TaskContext context)
        {
            if (me->IsAlive() && me->HealthBelowPct(int32(frenzyPct)))
            {
                if (!HasAuraFor(me, SPELL_VAMPIRIC_FRENZY))
                    ShowLook(me, SPELL_VAMPIRIC_FRENZY);
                if (Player* victim = PickFighter(me->GetMap(), ArenaCenter, ArenaRadius))
                {
                    StrikeSparing(me, victim, SPELL_VAMPIRIC_LEECH, 10);
                    me->ModifyHealth(int32(me->CountPctFromMaxHealth(1)));
                }
            }
            context.Repeat(1s);
        });
    }
};

// 73526 - Starved Yeti (heroic): rolls through the hall and lies stunned for a while afterwards
struct npc_soo_thok_yeti : public ThokInmateAI
{
    npc_soo_thok_yeti(Creature* creature) : ThokInmateAI(creature)
    {
        me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_KNOCK_BACK, true);
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
        // Between two rolls he fights like any beast.
        if (!_isRolling && UpdateVictim())
            DoMeleeAttackIfReady();
    }

protected:
    void SetFree() override
    {
        _isRolling = false;
        me->GetMotionMaster()->MoveJump(ArenaCenter, 40.0f, 25.0f);
        scheduler.Schedule(4s, [this](TaskContext context)
        {
            Fight();
            PrepareToRoll();
            context.Repeat(24s);
        });
    }

private:
    // The line he is going to take is shown for three seconds.
    void PrepareToRoll()
    {
        Player* target = PickFarFighter(me, ArenaCenter, ArenaRadius);
        if (!target || !me->IsAlive())
            return;

        _isRolling = true;
        me->GetMotionMaster()->Clear();
        me->StopMoving();
        FaceNow(me, target);
        DoCastSelf(SPELL_WRECKING_BALL);
        Position const from = me->GetPosition();
        float const angle = me->GetOrientation();
        float const length = std::min(70.0f, RollLength(from, angle));
        for (float step = 8.0f; step <= length; step += 8.0f)
            PlaceMark(me, PointFrom(from, step, angle), 5s, SPELL_WRECKING_BALL_LINE);

        scheduler.Schedule(3200ms, [this, from, angle, length](TaskContext /*context*/)
        {
            Position const goal = PointFrom(from, length, angle);
            me->GetMotionMaster()->MoveCharge(goal.GetPositionX(), goal.GetPositionY(), goal.GetPositionZ(), 30.0f);
            _hit.clear();
            Roll(uint32(length / 30.0f * 5.0f) + 1);
        });
    }

    // He stays inside the hall.
    static float RollLength(Position const& from, float angle)
    {
        float length = 8.0f;
        while (length < 70.0f && PointFrom(from, length + 8.0f, angle).GetExactDist2d(ArenaCenter) < 85.0f)
            length += 8.0f;

        return length;
    }

    void Roll(uint32 steps)
    {
        for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), 6.0f))
            if (_hit.insert(player->GetGUID()).second)
            {
                StrikeSparing(me, player, SPELL_WRECKING_BALL_HIT, 25);
                if (player->IsAlive() && !IsBot(player))
                    player->KnockbackFrom(me->GetPositionX(), me->GetPositionY(), 15.0f, 9.0f);
            }

        scheduler.Schedule(200ms, [this, steps](TaskContext /*context*/)
        {
            if (steps)
            {
                Roll(steps - 1);
                return;
            }

            DoCastSelf(SPELL_WRECKING_BALL_BREAK, true);
            _isRolling = false;
            if (Unit* victim = me->GetVictim())
                me->GetMotionMaster()->MoveChase(victim);
        });
    }

    bool _isRolling = false;
    GuidUnorderedSet _hit;
};

// 222010, 222011 - Jinyu Prison, 222046, 222047 - Saurok Prison, 223005, 223006 - Yaungol Prison
struct go_soo_thok_prison : public GameObjectAI
{
    go_soo_thok_prison(GameObject* go) : GameObjectAI(go) { }

    bool GossipHello(Player* player, bool reportUse) override
    {
        if (reportUse)
            return false;

        InstanceScript* instance = me->GetInstanceScript();
        PrisonerRow const* row = FindPrisoner(me->GetEntry());
        if (!instance || !row || !IsFighting(me) || !player->HasAura(SPELL_SKELETON_KEY))
            return true;

        // The key only helps while Thok hunts.
        Creature* thok = FindCreature(instance, DATA_THOK);
        Creature* prisoner = me->FindNearestCreature(row->entry, 100.0f);
        if (!thok || !thok->AI()->GetData(0) || !prisoner || !prisoner->HasUnitFlag(UNIT_FLAG_PACIFIED))
            return true;

        player->RemoveAurasDueToSpell(SPELL_SKELETON_KEY, ObjectGuid::Empty, 0, AURA_REMOVE_BY_CANCEL);
        for (uint32 prison : row->prisons)
            SetCage(prisoner, prison, true);
        SendAction(prisoner, ACTION_SET_FREE);
        return true;
    }
};

// 143426 - Fearsome Roar, the three breaths, 144067 - Blood Frenzy, 147906 - Wrecking Ball: only players; bots, which
// do not leave the front, lose a part of their health
class spell_soo_thok_blow : public SpellScript
{
    PrepareSpellScript(spell_soo_thok_blow);

    void Spare()
    {
        if (Unit* target = GetHitUnit())
            SetHitDamage(target->IsPlayer() ? SpareBot(target, GetHitDamage(), IsTank(target) ? 60 : 25) : 0);
    }

    void Register() override
    {
        OnHit += SpellHitFn(spell_soo_thok_blow::Spare);
    }
};

// 143343 - Deafening Screech: only players. Heroic it loses a tenth, as in 5.4.8.
class spell_soo_thok_screech : public SpellScript
{
    PrepareSpellScript(spell_soo_thok_screech);

    void KeepPlayers(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject* target)
        {
            return !target->IsPlayer() || target->GetExactDist2d(ArenaCenter) > ArenaRadius;
        });
    }

    void Weaken()
    {
        Unit* target = GetHitUnit();
        if (!target)
            return;

        int32 const damage = GetCaster()->GetMap()->IsHeroic() ? CalculatePct(GetHitDamage(), 90) : GetHitDamage();
        SetHitDamage(SpareBot(target, damage, 60));
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_soo_thok_screech::KeepPlayers, EFFECT_ALL,
            TARGET_UNIT_SRC_AREA_ENEMY);
        OnHit += SpellHitFn(spell_soo_thok_screech::Weaken);
    }
};

// 143707 - Shock Blast: four or ten of them, tanks last
class spell_soo_thok_shock_blast : public SpellScript
{
    PrepareSpellScript(spell_soo_thok_shock_blast);

    void Choose(std::list<WorldObject*>& targets)
    {
        Creature* caster = GetCaster()->ToCreature();
        if (!caster)
            return;

        std::vector<Player*> const victims = PickVictims(caster, ArenaRadius, caster->GetMap()->Is25ManRaid() ? 10 : 4);
        targets.assign(victims.begin(), victims.end());
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_soo_thok_shock_blast::Choose, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

// 146589 - Skeleton Key: if it is lost unused the next jailer brings another one
class spell_soo_thok_skeleton_key : public AuraScript
{
    PrepareAuraScript(spell_soo_thok_skeleton_key);

    void Lose(AuraEffect const* /*effect*/, AuraEffectHandleModes /*mode*/)
    {
        AuraRemoveMode const mode = GetTargetApplication()->GetRemoveMode();
        InstanceScript* instance = GetTarget()->GetInstanceScript();
        // The prison takes it with BY_CANCEL; every other way (time, death, logout) is a loss.
        if (instance && mode != AURA_REMOVE_BY_CANCEL)
            SendAction(FindCreature(instance, DATA_THOK), ACTION_NEW_JAILER);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_soo_thok_skeleton_key::Lose, EFFECT_0, SPELL_AURA_DUMMY,
            AURA_EFFECT_HANDLE_REAL);
    }
};

// 144115 - Flame Coating: Montak's thanks, every attack burns
class spell_soo_thok_flame_coating : public AuraScript
{
    PrepareAuraScript(spell_soo_thok_flame_coating);

    void Burn(AuraEffect const* /*effect*/, ProcEventInfo& eventInfo)
    {
        PreventDefaultAction();
        Unit* target = eventInfo.GetProcTarget();
        if (target && target != GetTarget())
            GetTarget()->CastSpell(target, SPELL_FLAME_COATING_HIT, true);
    }

    void Register() override
    {
        OnEffectProc += AuraEffectProcFn(spell_soo_thok_flame_coating::Burn, EFFECT_0, SPELL_AURA_PROC_TRIGGER_SPELL);
    }
};

void AddSC_boss_soo_thok_the_bloodthirsty_dc()
{
    RegisterSoOCreatureAI(boss_soo_thok);
    RegisterSoOCreatureAI(npc_soo_thok_jailer);
    RegisterSoOCreatureAI(npc_soo_thok_prisoner);
    RegisterSoOCreatureAI(npc_soo_thok_captive);
    RegisterSoOCreatureAI(npc_soo_thok_cave_bat);
    RegisterSoOCreatureAI(npc_soo_thok_yeti);
    RegisterSoOGameObjectAI(go_soo_thok_prison);
    RegisterSpellScript(spell_soo_thok_blow);
    RegisterSpellScript(spell_soo_thok_screech);
    RegisterSpellScript(spell_soo_thok_shock_blast);
    RegisterSpellScript(spell_soo_thok_skeleton_key);
    RegisterSpellScript(spell_soo_thok_flame_coating);
}
