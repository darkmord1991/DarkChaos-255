/*
 * Antorus, the Burning Throne - Antoran High Command: Admiral Svirax, Chief Engineer Ishkar, General Erodus
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/AntorusTheBurningThrone/boss_antoran.cpp at 9fa16d1ff).
 * LegionCore is GPL-2.0-or-later.
 *
 *   boss_antorus_high_command          creature 122637 (nobody sees it; it runs the fight)
 *   npc_antorus_commander              creature 122367, 122369, 122333 (Svirax has the loot and the credit)
 *   npc_antorus_command_pod            creature 122554, 123020, 123013
 *   npc_antorus_entropic_mine          creature 122992
 *   npc_antorus_reinforcement          creature 122890, 122718
 *   spell_antorus_psychic_assault      spell 244172
 *   spell_antorus_look                 spell 245121
 *
 * One commander fights, the other two sit in their pods and help from there; every 90 seconds the next one comes down.
 * They have one pool of health. The Admiral's pod sends the Fusillade, the Engineer's lays mines, the General's calls
 * reinforcements, and both throw chaos. The pod of the one who fights is empty: a player can take it over.
 *
 * DC deltas vs LegionCore:
 *   * No vehicle. Whoever clicks the open pod works it for as long as they stay beside it. It uses its power by itself
 *     every eight seconds: Withering Fire on the demons (Admiral), a beacon that clears mines and stops casts
 *     (Engineer), a felshield against the Fusillade (General). The Psychic Assault on the pilot is Legion's.
 *   * Bots take no pod. In a raid of bots the pod works alone, at half the pace.
 *   * Bots do not step on mines. In a raid of bots every second mine goes off by itself after 25 seconds.
 *   * What a commander does from the pod is done by the script, so there are no hidden doubles in the pods.
 *   * The Mythic form (shock grenades, bats at the pods, scarring for good) is not ported.
 */

#include "ScriptedGossip.h"
#include "SpellAuraEffects.h"
#include "antorus_dc.h"

using namespace Antorus;
using namespace DCAntorus;

namespace
{
enum HighCommandSpells
{
    SPELL_ASSUME_COMMAND        = 245227,
    SPELL_FEL_DISSOLVE_IN       = 232302,
    SPELL_POD_RETREAT           = 245793,       // looks
    SPELL_POD_SPAWN             = 245777,
    SPELL_EXPLOIT_WEAKNESS      = 244892,

    // From the pods
    SPELL_CHAOS_PULSE           = 257973,       // missile, 257974 where it lands
    SPELL_ENTROPIC_MINE_MISSILE = 245159,       // look
    SPELL_ENTROPIC_MINE_LANDS   = 257262,
    SPELL_ENTROPIC_MINE_VISUAL  = 246601,
    SPELL_ENTROPIC_BLAST        = 245121,
    SPELL_ENTROPIC_BLAST_BURN   = 253290,       // the whole raid
    SPELL_FUSILLADE             = 244627,
    SPELL_FUSILLADE_LOOK        = 245085,
    SPELL_ZEROING_IN            = 244696,

    // The reinforcements
    SPELL_ADD_SPAWN             = 254363,
    SPELL_PYROBLAST             = 246505,
    SPELL_DEMONIC_CHARGE        = 253040,
    SPELL_BLADESTORM            = 253038,

    // A player in the pod
    SPELL_PSYCHIC_ASSAULT       = 244172,
    SPELL_PSYCHIC_SCARRING      = 244388,
    SPELL_WITHERING_FIRE        = 245103,
    SPELL_DISRUPTION_FIELD      = 254771,
    SPELL_FELSHIELD             = 244909        // look
};

enum HighCommandTexts
{
    SAY_SVIRAX_AGGRO            = 0,
    SAY_ERODUS_SUMMON           = 1,
    SAY_ISHKAR_MINES            = 4,

    SAY_POD_LEAVES              = 0,
    SAY_POD_PILOT               = 1,
    SAY_CRUISER_FUSILLADE       = 0
};

enum HighCommandEvents
{
    EVENT_CHAOS_PULSE           = 1,
    EVENT_ENTROPIC_MINES,
    EVENT_REINFORCEMENTS,
    EVENT_FUSILLADE,
    EVENT_ASSUME_COMMAND,
    EVENT_NEXT_COMMANDER,
    EVENT_CHECK,

    EVENT_EXPLOIT_WEAKNESS      = 1,

    EVENT_PYROBLAST             = 1,
    EVENT_DEMONIC_CHARGE
};

enum HighCommandActions
{
    // To a commander
    ACTION_COMMAND              = ACTION_1,
    ACTION_RETREAT              = ACTION_2,
    // To a pod
    ACTION_OPEN_POD             = ACTION_1,
    ACTION_CLOSE_POD            = ACTION_2,
    // To a mine
    ACTION_CLEAR_MINE           = ACTION_1
};

uint32 const NPC_LEGION_CRUISER = 122739;
uint32 const MineLimit          = 16;
float const RoomRadius          = 65.0f;
float const PodReach            = 9.0f;
float const FelshieldRadius     = 12.0f;

Position const RoomCenter       = { -2828.15f, 10857.00f, 139.62f, 0.0f };
Position const CruiserPos       = { -2826.16f, 10859.20f, 247.39f, 0.4f };

struct CommanderInfo
{
    uint32 data;
    uint32 entry;
    uint32 pod;
    Position place;
    Position podPlace;
};

CommanderInfo const Commanders[3] =
{
    { DATA_ADMIRAL_SVIRAX,  NPC_ADMIRAL_SVIRAX,  NPC_ADMIRAL_POD,  { -2810.50f, 10880.80f, 139.57f, 4.09f },
        { -2797.72f, 10898.50f, 139.47f, 4.08f } },
    { DATA_ENGINEER_ISHKAR, NPC_ENGINEER_ISHKAR, NPC_ENGINEER_POD, { -2809.74f, 10829.30f, 139.75f, 2.05f },
        { -2798.11f, 10812.00f, 139.38f, 2.16f } },
    { DATA_GENERAL_ERODUS,  NPC_GENERAL_ERODUS,  NPC_GENERAL_POD,  { -2859.64f, 10864.80f, 139.74f, 5.93f },
        { -2880.24f, 10870.20f, 139.75f, 6.02f } }
};

enum CommanderIndex : uint8
{
    SVIRAX,
    ISHKAR,
    ERODUS
};
}

// 122637
struct boss_antorus_high_command : public AntorusCouncilAI
{
    boss_antorus_high_command(Creature* creature) :
        AntorusCouncilAI(creature, DATA_HIGH_COMMAND, RoomCenter, RoomRadius,
        {
            { NPC_ADMIRAL_SVIRAX,  Commanders[SVIRAX].place },
            { NPC_ENGINEER_ISHKAR, Commanders[ISHKAR].place },
            { NPC_GENERAL_ERODUS,  Commanders[ERODUS].place }
        }) { }

    void Reset() override
    {
        AntorusCouncilAI::Reset();
        _active = SVIRAX;
        _zeroingIn = 0;
        if (instance->GetBossState(DATA_HIGH_COMMAND) != DONE)
            for (CommanderInfo const& commander : Commanders)
                me->SummonCreature(commander.pod, commander.podPlace);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_CHAOS_PULSE:
                for (uint8 i = SVIRAX; i <= ERODUS; ++i)
                    if (i != _active)
                        ChaosPulse(Commanders[i].pod);
                events.Repeat(7s, 9s);
                break;
            case EVENT_ENTROPIC_MINES:
                if (Creature* engineer = FindCreature(instance, DATA_ENGINEER_ISHKAR))
                    DCPandaria::SayIfText(engineer, SAY_ISHKAR_MINES);
                LayMines();
                events.Repeat(12s);
                break;
            case EVENT_REINFORCEMENTS:
                if (Creature* general = FindCreature(instance, DATA_GENERAL_ERODUS))
                    DCPandaria::SayIfText(general, SAY_ERODUS_SUMMON);
                CallReinforcements();
                events.Repeat(34s);
                break;
            case EVENT_FUSILLADE:
                Fusillade();
                events.Repeat(30s);
                break;
            case EVENT_ASSUME_COMMAND:
                // Three seconds, then the next one comes down.
                if (Creature* commander = Active())
                    commander->CastSpell(commander, SPELL_ASSUME_COMMAND, false);
                events.ScheduleEvent(EVENT_NEXT_COMMANDER, 3500ms);
                break;
            case EVENT_NEXT_COMMANDER:
                NextCommander();
                break;
            case EVENT_CHECK:
                Check();
                events.Repeat(2s);
                break;
            default:
                break;
        }
    }

protected:
    void MemberPlaced(Creature* member) override
    {
        if (member->GetEntry() != Commanders[_active].entry)
            SendAction(member, ACTION_RETREAT);
    }

    void HasBegun() override
    {
        if (Creature* admiral = Active())
            DCPandaria::SayIfText(admiral, SAY_SVIRAX_AGGRO);
        events.ScheduleEvent(EVENT_CHECK, 2s);
        events.ScheduleEvent(EVENT_CHAOS_PULSE, 7s);
        TakePost();
    }

    void CleanUp() override
    {
        for (uint32 aura : { SPELL_EXPLOIT_WEAKNESS, SPELL_ENTROPIC_BLAST_BURN, SPELL_PSYCHIC_ASSAULT,
            SPELL_PSYCHIC_SCARRING })
            RemoveAuraFromPlayers(me, aura);
    }

private:
    Creature* Active() const { return FindCreature(instance, Commanders[_active].data); }

    void ToPod(uint8 commander, int32 action)
    {
        ForEachSummon(Commanders[commander].pod, [action](Creature* pod) { SendAction(pod, action); });
    }

    // What the two in the pods do while this one fights.
    void TakePost()
    {
        ToPod(_active, ACTION_OPEN_POD);
        events.ScheduleEvent(EVENT_ASSUME_COMMAND, 90s);

        events.CancelEvent(EVENT_ENTROPIC_MINES);
        events.CancelEvent(EVENT_REINFORCEMENTS);
        events.CancelEvent(EVENT_FUSILLADE);
        if (_active != SVIRAX)
            events.ScheduleEvent(EVENT_FUSILLADE, 16s);
        if (_active != ISHKAR)
            events.ScheduleEvent(EVENT_ENTROPIC_MINES, 15s);
        if (_active != ERODUS)
            events.ScheduleEvent(EVENT_REINFORCEMENTS, 10s);
    }

    void NextCommander()
    {
        ObjectGuid tank;
        if (Creature* old = Active())
        {
            if (Unit* victim = old->GetVictim())
                tank = victim->GetGUID();
            ForEachSummon(Commanders[_active].pod, [old](Creature* pod) { old->CastSpell(pod, SPELL_POD_RETREAT,
                true); });
            SendAction(old, ACTION_RETREAT);
        }
        ToPod(_active, ACTION_CLOSE_POD);

        _active = (_active + 1) % 3;
        if (Creature* next = Active())
        {
            ForEachSummon(Commanders[_active].pod, [next](Creature* pod)
            {
                DCPandaria::SayIfText(pod, SAY_POD_LEAVES);
                pod->CastSpell(next, SPELL_POD_SPAWN, true);
            });
            SendAction(next, ACTION_COMMAND);
            DoZoneInCombat(next, 2.0f * RoomRadius);
            if (Unit* victim = ObjectAccessor::GetUnit(*me, tank))
                if (victim->IsAlive())
                    next->GetThreatMgr().AddThreat(victim, 10000.0f, nullptr, true, true);
        }
        TakePost();
    }

    void Check()
    {
        Creature* commander = Active();
        if (!commander || !commander->IsAlive())
            return;

        RelieveTank(commander, SPELL_EXPLOIT_WEAKNESS, 2, RoomRadius);
        // Nobody left on its list, but the raid is alive.
        if (!commander->IsInCombat())
            DoZoneInCombat(commander, 2.0f * RoomRadius);
        // Whoever works the pod is not hunted.
        for (Player* player : Fighters())
            if (HasAuraFor(player, SPELL_PSYCHIC_ASSAULT))
                commander->GetThreatMgr().ModifyThreatByPercent(player, -100);
    }

    // Nine small shots at one player; every hit makes the next damage one percent higher.
    void ChaosPulse(uint32 podEntry)
    {
        Player* target = PickFighter(me->GetMap(), RoomCenter, RoomRadius, [](Player* player)
        {
            return !IsTank(player) && !HasAuraFor(player, SPELL_PSYCHIC_ASSAULT);
        });
        if (!target)
            return;

        ObjectGuid const guid = target->GetGUID();
        for (uint8 i = 0; i < 9; ++i)
            scheduler.Schedule(Milliseconds(300 * i), [this, guid, podEntry](TaskContext /*context*/)
            {
                Player* player = ObjectAccessor::GetPlayer(*me, guid);
                if (!player || !player->IsAlive())
                    return;

                ForEachSummon(podEntry, [player](Creature* pod) { pod->CastSpell(player, SPELL_CHAOS_PULSE, true); });
            });
    }

    void LayMines()
    {
        Player* target = PickFighter(me->GetMap(), RoomCenter, RoomRadius);
        if (!target)
            return;

        uint32 const count = IsHeroic() ? 5 : 4;
        Position const around = target->GetPosition();
        for (uint32 i = 0; i < count && CountAlive(NPC_ENTROPIC_MINE) < MineLimit; ++i)
        {
            Position place = PointFrom(around, frand(4.0f, 18.0f), RandomAngle());
            if (place.GetExactDist2d(&RoomCenter) > 45.0f)
                place = PointFrom(RoomCenter, frand(5.0f, 40.0f), RandomAngle());
            me->UpdateAllowedPositionZ(place.GetPositionX(), place.GetPositionY(), place.m_positionZ);
            me->SummonCreature(NPC_ENTROPIC_MINE, place);
        }
    }

    void CallReinforcements()
    {
        Creature* commander = Active();
        if (!commander)
            return;

        for (uint32 entry : { NPC_FANATICAL_PYROMANCER, NPC_FELBLADE_SHOCKTROOPER, NPC_FELBLADE_SHOCKTROOPER })
            me->SummonCreature(entry, commander->GetRandomNearPosition(10.0f), TEMPSUMMON_CORPSE_TIMED_DESPAWN, 3000);
    }

    // A cruiser overhead, five seconds later the whole room burns. Under a felshield it is a quarter.
    void Fusillade()
    {
        if (Creature* cruiser = me->SummonCreature(NPC_LEGION_CRUISER, CruiserPos, TEMPSUMMON_TIMED_DESPAWN, 12000))
        {
            MakeProp(cruiser);
            cruiser->SetDisableGravity(true);
            DCPandaria::SayIfText(cruiser, SAY_CRUISER_FUSILLADE);
        }

        // The general's pod is the one with the shield: it is open when the general fights.
        if (_active == ERODUS)
            ToPod(ERODUS, ACTION_START);

        for (uint8 i = 0; i < 12; ++i)
            scheduler.Schedule(Milliseconds(4000 + 80 * i), [this, i](TaskContext /*context*/)
            {
                Position const place = PointFrom(RoomCenter, i < 4 ? 12.0f : 32.0f, float(M_PI) * (i < 4 ? i / 2.0f
                    : i / 4.0f));
                ForEachSummon(NPC_LEGION_CRUISER, [&place](Creature* cruiser)
                {
                    cruiser->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(),
                        SPELL_FUSILLADE_LOOK, true);
                });
            });

        scheduler.Schedule(5s, [this](TaskContext /*context*/)
        {
            float const factor = 1.0f + 0.25f * _zeroingIn++;
            GuidVector shields;
            for (ObjectGuid const& guid : summons)
                if (guid.GetEntry() == NPC_FELSHIELD_EMITTER)
                    shields.push_back(guid);

            for (Player* player : Fighters())
            {
                bool const isCovered = IsNearAny(player, shields, IsBot(player) ? 25.0f : FelshieldRadius);
                StrikeSparing(me, player, SPELL_FUSILLADE, isCovered ? 12 : 40, isCovered ? 0.25f * factor : factor);
            }
        });
    }

    uint8 _active = SVIRAX;
    uint32 _zeroingIn = 0;
};

// 122367, 122369, 122333 - the commanders
struct npc_antorus_commander : public AntorusMemberAI
{
    npc_antorus_commander(Creature* creature) : AntorusMemberAI(creature) { }

    void DoAction(int32 action) override
    {
        if (action == ACTION_COMMAND)
        {
            SetShown(me, true);
            me->SetImmuneToAll(false);
            me->SetReactState(REACT_AGGRESSIVE);
            DoCastSelf(SPELL_FEL_DISSOLVE_IN, true);
            events.ScheduleEvent(EVENT_EXPLOIT_WEAKNESS, 8s);
        }
        else if (action == ACTION_RETREAT)
        {
            me->InterruptNonMeleeSpells(false);
            me->RemoveAllAuras();
            me->SetReactState(REACT_PASSIVE);
            me->AttackStop();
            me->GetThreatMgr().ClearAllThreat();
            me->CombatStop(true);
            me->SetImmuneToAll(true);
            SetShown(me, false);
            events.Reset();
            me->GetMotionMaster()->Clear();
            Position home = me->GetHomePosition();
            me->NearTeleportTo(home);
        }
    }

    void JustEngagedWith(Unit* who) override
    {
        AntorusMemberAI::JustEngagedWith(who);
        events.ScheduleEvent(EVENT_EXPLOIT_WEAKNESS, 8s);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/) override
    {
        ShareWith(damage, { DATA_ADMIRAL_SVIRAX, DATA_ENGINEER_ISHKAR, DATA_GENERAL_ERODUS });
    }

    void ExecuteEvent(uint32 eventId) override
    {
        if (eventId != EVENT_EXPLOIT_WEAKNESS)
            return;

        if (me->GetVictim() && me->IsWithinMeleeRange(me->GetVictim()))
        {
            DoCastVictim(SPELL_EXPLOIT_WEAKNESS);
            events.Repeat(8s);
        }
        else
            events.Repeat(1s);
    }
};

// 122554, 123020, 123013 - the pods
struct npc_antorus_command_pod : public NullCreatureAI
{
    npc_antorus_command_pod(Creature* creature) : NullCreatureAI(creature) { }

    void InitializeAI() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        me->SetControlled(true, UNIT_STATE_ROOT);
        me->RemoveNpcFlag(UNIT_NPC_FLAG_GOSSIP);
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_OPEN_POD:
                _isOpen = true;
                _pilot.Clear();
                _power = 0;
                me->SetNpcFlag(UNIT_NPC_FLAG_GOSSIP);
                break;
            case ACTION_CLOSE_POD:
                LetPilotGo();
                _isOpen = false;
                me->RemoveNpcFlag(UNIT_NPC_FLAG_GOSSIP);
                break;
            case ACTION_START:
                // The Fusillade comes: the shield goes up now, if there is somebody to work it.
                if (_isOpen && (Pilot() || IsMostlyBots(me->GetMap())))
                    PlaceShield();
                break;
            default:
                break;
        }
    }

    void sGossipHello(Player* player) override
    {
        CloseGossipMenuFor(player);
        if (player->GetGUID() == _pilot)
        {
            LetPilotGo();
            return;
        }

        if (!_isOpen || Pilot() || !player->IsAlive() || HasAuraFor(player, SPELL_PSYCHIC_SCARRING))
            return;

        _pilot = player->GetGUID();
        _power = 0;
        me->CastSpell(player, SPELL_PSYCHIC_ASSAULT, true);
        DCPandaria::SayIfText(me, SAY_POD_PILOT, player);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!_isOpen)
            return;

        _tick += diff;
        if (_tick < IN_MILLISECONDS)
            return;

        _tick -= IN_MILLISECONDS;
        Player* pilot = Pilot();
        if (_pilot && (!pilot || !me->IsWithinDist2d(pilot, PodReach)))
        {
            LetPilotGo();
            pilot = nullptr;
        }

        if (!pilot && !IsMostlyBots(me->GetMap()))
            return;

        if (++_power < (pilot ? 8u : 16u))
            return;

        _power = 0;
        switch (me->GetEntry())
        {
            case NPC_ADMIRAL_POD:
                WitheringFire(pilot);
                break;
            case NPC_ENGINEER_POD:
                Disrupt();
                break;
            default:
                // The shield waits for the Fusillade.
                break;
        }
    }

private:
    Player* Pilot() const
    {
        Player* player = ObjectAccessor::GetPlayer(*me, _pilot);
        return player && player->IsAlive() ? player : nullptr;
    }

    void LetPilotGo()
    {
        if (Player* player = ObjectAccessor::GetPlayer(*me, _pilot))
        {
            RemoveAuraFor(player, SPELL_PSYCHIC_ASSAULT);
            if (me->GetMap()->IsHeroic())
                me->AddAura(SpellFor(me, SPELL_PSYCHIC_SCARRING), player);
        }
        _pilot.Clear();
    }

    std::vector<Creature*> Find(std::initializer_list<uint32> entries) const
    {
        std::vector<Creature*> found;
        for (uint32 entry : entries)
        {
            std::list<Creature*> creatures;
            me->GetCreatureListWithEntryInGrid(creatures, entry, 2.0f * RoomRadius);
            std::copy_if(creatures.begin(), creatures.end(), std::back_inserter(found),
                [](Creature* creature) { return creature->IsAlive(); });
        }

        return found;
    }

    // A sixth of the demons' health, and a quarter more damage for ten seconds.
    void WitheringFire(Player* pilot)
    {
        for (Creature* demon : Find({ NPC_FANATICAL_PYROMANCER, NPC_FELBLADE_SHOCKTROOPER }))
        {
            me->CastSpell(demon->GetPositionX(), demon->GetPositionY(), demon->GetPositionZ(), SPELL_FUSILLADE_LOOK,
                true);
            me->AddAura(SpellFor(me, SPELL_WITHERING_FIRE), demon);
            Unit::DealDamage(pilot ? static_cast<Unit*>(pilot) : me, demon, demon->CountPctFromMaxHealth(16));
        }
    }

    // Clears the mines around one of them and stops what the demons there cast.
    void Disrupt()
    {
        std::vector<Creature*> const mines = Find({ NPC_ENTROPIC_MINE });
        std::vector<Creature*> const demons = Find({ NPC_FANATICAL_PYROMANCER, NPC_FELBLADE_SHOCKTROOPER });
        if (mines.empty() && demons.empty())
            return;

        Creature* center = Acore::Containers::SelectRandomContainerElement(mines.empty() ? demons : mines);
        center->CastSpell(center, SPELL_DISRUPTION_FIELD, true);
        Position const place = center->GetPosition();
        for (Creature* demon : demons)
            if (demon->IsWithinDist2d(&place, 12.0f))
                demon->InterruptNonMeleeSpells(false);
        for (Creature* mine : mines)
            if (mine->IsWithinDist2d(&place, 12.0f))
                SendAction(mine, ACTION_CLEAR_MINE);
    }

    void PlaceShield()
    {
        Player* target = PickFighter(me->GetMap(), RoomCenter, 45.0f, [](Player* player) { return !IsBot(player); });
        if (!target)
            target = PickFighter(me->GetMap(), RoomCenter, 45.0f);
        TempSummon* self = me->ToTempSummon();
        Creature* council = self ? self->GetSummonerCreatureBase() : nullptr;
        if (!target || !council)
            return;

        if (Creature* shield = council->SummonCreature(NPC_FELSHIELD_EMITTER, target->GetPosition(),
            TEMPSUMMON_TIMED_DESPAWN, 10000))
        {
            MakeProp(shield);
            ShowLook(shield, SPELL_FELSHIELD);
        }
    }

    bool _isOpen = false;
    ObjectGuid _pilot;
    uint32 _tick = 0;
    uint32 _power = 0;
};

// 122992 - Entropic Mine
struct npc_antorus_entropic_mine : public NullCreatureAI
{
    npc_antorus_entropic_mine(Creature* creature) : NullCreatureAI(creature) { }

    void InitializeAI() override
    {
        MakeProp(me);
        DoCastSelf(SPELL_ENTROPIC_MINE_LANDS, true);
        DoCastSelf(SPELL_ENTROPIC_MINE_VISUAL, true);
        _isDud = roll_chance_i(50);
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_CLEAR_MINE && !_hasGoneOff)
        {
            _hasGoneOff = true;
            me->DespawnOrUnsummon();
        }
    }

    void UpdateAI(uint32 diff) override
    {
        _age += diff;
        _tick += diff;
        if (_hasGoneOff || _age < 3000 || _tick < 250)
            return;

        _tick = 0;
        for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), 1.5f))
            if (!IsBot(player))
            {
                GoOff();
                return;
            }

        if (_age >= 25000 && IsMostlyBots(me->GetMap()))
        {
            if (_isDud)
                me->DespawnOrUnsummon();
            else
                GoOff();
        }
        else if (_age >= 120000)
            me->DespawnOrUnsummon();
    }

private:
    // Hurts whoever is near, and burns everybody in the room for four seconds.
    void GoOff()
    {
        _hasGoneOff = true;
        me->CastSpell(me, SPELL_ENTROPIC_BLAST, true);
        for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), 6.0f))
            StrikeSparing(me, player, SPELL_ENTROPIC_BLAST, 20);
        for (Player* player : GetFighters(me->GetMap(), RoomCenter, RoomRadius))
            me->AddAura(SpellFor(me, SPELL_ENTROPIC_BLAST_BURN), player);
        // The burning ends with its caster.
        me->SetVisible(false);
        me->DespawnOrUnsummon(4500ms);
    }

    bool _isDud = false;
    bool _hasGoneOff = false;
    uint32 _age = 0;
    uint32 _tick = 0;
};

// 122890 - Fanatical Pyromancer, 122718 - Felblade Shocktrooper
struct npc_antorus_reinforcement : public AntorusAddAI
{
    npc_antorus_reinforcement(Creature* creature) : AntorusAddAI(creature) { }

    void InitializeAI() override
    {
        AntorusAddAI::InitializeAI();
        DoCastSelf(SPELL_ADD_SPAWN, true);
        DoZoneInCombat(me, 2.0f * RoomRadius);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        if (me->GetEntry() == NPC_FANATICAL_PYROMANCER)
            events.ScheduleEvent(EVENT_PYROBLAST, 5s);
        else
            events.ScheduleEvent(EVENT_DEMONIC_CHARGE, 6s);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == EVENT_CHARGE)
            DoCastSelf(SPELL_BLADESTORM);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        Player* target = PickFarFighter(me, RoomCenter, RoomRadius);
        if (eventId == EVENT_PYROBLAST)
        {
            // Nine seconds: time enough to interrupt it.
            if (target)
                DoCast(target, SPELL_PYROBLAST);
            events.Repeat(12s);
        }
        else if (eventId == EVENT_DEMONIC_CHARGE)
        {
            if (target && me->IsWithinDist(target, 45.0f))
                DoCast(target, SPELL_DEMONIC_CHARGE);
            events.Repeat(18s);
        }
    }
};

// 244172 - Psychic Assault: on heroic every blow is a fifth harder than the first
class spell_antorus_psychic_assault : public AuraScript
{
    PrepareAuraScript(spell_antorus_psychic_assault);

    void Harden(AuraEffect* effect)
    {
        if (GetTarget()->GetMap()->IsHeroic())
            effect->ChangeAmount(int32(effect->GetBaseAmount() * (1.0f + 0.2f * effect->GetTickNumber())));
    }

    void Register() override
    {
        OnEffectUpdatePeriodic += AuraEffectUpdatePeriodicFn(spell_antorus_psychic_assault::Harden, EFFECT_0,
            SPELL_AURA_PERIODIC_DAMAGE);
    }
};

void AddSC_boss_antoran_high_command_dc()
{
    RegisterAntorusCreatureAI(boss_antorus_high_command);
    RegisterAntorusCreatureAI(npc_antorus_commander);
    RegisterAntorusCreatureAI(npc_antorus_command_pod);
    RegisterAntorusCreatureAI(npc_antorus_entropic_mine);
    RegisterAntorusCreatureAI(npc_antorus_reinforcement);
    RegisterSpellScript(spell_antorus_psychic_assault);
}
