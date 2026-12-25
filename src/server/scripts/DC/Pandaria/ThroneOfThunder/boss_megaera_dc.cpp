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
 * Throne of Thunder (map 1098): Megaera.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8 (src/server/scripts/Pandaria/ThroneOfThunder/boss_megaera.cpp at
 * 02665d9f). LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   boss_megaera                       creature 68065 (her body, leads the fight)
 *   npc_megaera_head                   creatures 70212, 70235, 70247, 70252
 *   npc_megaera_pool                   creatures 70432, 70446
 *   npc_megaera_acid_rain              creature 70435
 *   npc_megaera_torrent_of_ice         creature 70439
 *   npc_megaera_nether_wyrm            creature 70507 (heroic)
 *   spell_megaera_breath               spells 137730, 137731, 139839, 139840, 139842, 139843, 139992, 139993
 *   spell_megaera_arctic_freeze        spell 139843
 *   spell_megaera_cinders              spell 139822
 *   spell_megaera_acid_rain            spell 139850
 *   spell_megaera_picture_only         spells 139835, 139866, 139875, 139890
 *
 * The fight: two heads fight at the shore, the others spit from the fog where nobody can reach them. When a head falls
 * two of its kind grow back in the fog, stronger than before, the other one at the shore dives and comes back healed,
 * and the head that has waited longest takes the free place. Then all of them rage together for twenty seconds, harder
 * with every head that has fallen. With the seventh head Megaera dies.
 *
 * DC deltas vs LoA:
 *   * A head does not die, it falls and hides; the body dies with the seventh. So nothing has to be brought back to
 *     life after a wipe, and the reward does not depend on who has hit which head.
 *   * The body decides which head may cast from the fog, so that heads of one kind do not cast together.
 *   * Pools of cinders and ice, the torrent and the acid rain strike by script. Bots lose a small part of their health
 *     to them at most, and the breaths at the shore hit no bot but the one the head fights.
 *   * At most 24 patches of ice and 24 pools of cinders. With bots alone ice melts after 40 seconds.
 *   * Diffusion lowers the healing its victims receive; the part that jumped to others is left out.
 *   * Who falls into the lake is brought back to the island by the instance script.
 */

#include "Creature.h"
#include "EventMap.h"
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
#include <array>
#include <deque>
#include <list>
#include <vector>

using namespace ThroneOfThunder;
using namespace DCPandariaToT;

namespace
{
enum MegaeraSpells
{
    // At the shore
    SPELL_IGNITE_FLESH              = 137729,
    SPELL_ARCTIC_FREEZE             = 139841,
    SPELL_ARCTIC_FREEZE_STACK       = 139843,
    SPELL_ARCTIC_FREEZE_STUN        = 139844,
    SPELL_ROT_ARMOR                 = 139838,
    SPELL_ROT_ARMOR_DEBUFF          = 139840,
    SPELL_IGNITE_FLESH_BURN         = 137731,
    SPELL_DIFFUSION                 = 139991,
    SPELL_DIFFUSION_DEBUFF          = 139993,
    SPELL_RAGE_FIRE                 = 139758,
    SPELL_RAGE_FROST                = 139816,
    SPELL_RAGE_POISON               = 139818,
    SPELL_RAGE_ARCANE               = 139820,

    // From the fog
    SPELL_CONCEALING_FOG            = 137973,
    SPELL_CINDERS                   = 139822,
    SPELL_CINDERS_POOL              = 139835,
    SPELL_CINDERS_DAMAGE            = 139836,       // effect 1
    SPELL_TORRENT_OF_ICE            = 139866,
    SPELL_TORRENT_OF_ICE_TARGET     = 139857,
    SPELL_TORRENT_OF_ICE_NPC        = 139890,
    SPELL_TORRENT_OF_ICE_DAMAGE     = 139889,       // effect 2
    SPELL_ICY_GROUND_VISUAL         = 139875,
    SPELL_ICY_GROUND                = 139909,
    SPELL_ACID_RAIN_VISUAL          = 139847,
    SPELL_ACID_RAIN_DAMAGE          = 139850,
    SPELL_NETHER_TEAR               = 140258,
    SPELL_NETHER_SPIKE              = 140178,
    SPELL_SUPPRESSION               = 140179,

    // Rampage
    SPELL_HYDRA_FRENZY              = 139942,
    SPELL_RAMPAGE                   = 139458,       // effect 0 = % more for every fallen head of the kind
    SPELL_RAMPAGE_FIRE              = 139548,
    SPELL_RAMPAGE_FROST             = 139549,
    SPELL_RAMPAGE_POISON            = 139551,
    SPELL_RAMPAGE_ARCANE            = 139552,
    SPELL_BALLS_FIRE                = 139433,
    SPELL_BALLS_FROST               = 139440,
    SPELL_BALLS_POISON              = 139504,
    SPELL_BALLS_ARCANE              = 139513,

    SPELL_BLOOD_FIRE                = 139586,
    SPELL_BLOOD_FROST               = 139587,
    SPELL_BLOOD_POISON              = 139588,
    SPELL_BLOOD_ARCANE              = 139589
};

// Lines of the announcer on the island (63420)
enum MegaeraTexts
{
    TALK_CINDERS                    = 3,
    TALK_TORRENT_OF_ICE             = 4,
    TALK_RAMPAGE                    = 5,
    TALK_RAMPAGE_ENDS               = 6
};

enum HeadKinds : uint8
{
    KIND_FIRE,
    KIND_FROST,
    KIND_POISON,
    KIND_ARCANE                                     // heroic
};
uint8 constexpr KIND_COUNT          = 4;

enum MegaeraActions
{
    ACTION_COME_FORWARD             = 50,           // to a head in the fog: take the free place at the shore
    ACTION_DIVE,                                    // to the head at the shore: dive and come back healed
    ACTION_RAMPAGE_STARTS,
    ACTION_RAMPAGE_ENDS,
    ACTION_RUN_AMOK,

    // To the body: a head of the kind has fallen
    ACTION_HEAD_FALLS               = 60,
    // To the body, from the arcane head: open a tear
    ACTION_NETHER_TEAR              = 70
};

enum MegaeraData
{
    DATA_MAY_SPIT                   = 10,           // GetData of the body, + kind: may a head cast from the fog now?
    DATA_PLACE_AT_SHORE             = 20,           // GetData of a head: 1 = it fights at the shore or comes there
    DATA_BLOOD                      = 30            // SetData of a head: how many of its kind have fallen
};

enum MegaeraMisc
{
    HEADS_TO_KILL                   = 7,
    GUARDIANS_TO_KILL               = 3,
    HEALTH_PER_HEAD                 = 15,           // per cent the body loses
    MAX_POOLS                       = 24,
    MAX_WYRMS                       = 12
};

Position const IslandCenter         = { 6400.00f, 4535.00f, -209.18f, 5.60f };
float const IslandRadius            = 75.0f;

struct HeadKind
{
    uint32 Entry;
    uint32 Breath;
    uint32 Rage;
    uint32 Balls;
    uint32 Rampage;
    uint32 Blood;
    Position Shore;
};

std::array<HeadKind, KIND_COUNT> const Kinds =
{{
    { NPC_FLAMING_HEAD,  SPELL_IGNITE_FLESH,  SPELL_RAGE_FIRE,   SPELL_BALLS_FIRE,   SPELL_RAMPAGE_FIRE,
        SPELL_BLOOD_FIRE,   { 6437.47f, 4535.20f, -210.62f, 2.62f } },
    { NPC_FROZEN_HEAD,   SPELL_ARCTIC_FREEZE, SPELL_RAGE_FROST,  SPELL_BALLS_FROST,  SPELL_RAMPAGE_FROST,
        SPELL_BLOOD_FROST,  { 6417.99f, 4507.41f, -210.58f, 2.18f } },
    { NPC_VENOMOUS_HEAD, SPELL_ROT_ARMOR,     SPELL_RAGE_POISON, SPELL_BALLS_POISON, SPELL_RAMPAGE_POISON,
        SPELL_BLOOD_POISON, { 6394.10f, 4497.44f, -210.24f, 1.56f } },
    { NPC_ARCANE_HEAD,   SPELL_DIFFUSION,     SPELL_RAGE_ARCANE, SPELL_BALLS_ARCANE, SPELL_RAMPAGE_ARCANE,
        SPELL_BLOOD_ARCANE, { 6437.30f, 4565.74f, -210.57f, 3.34f } }
}};

// Where heads grow back in the fog (the back head spawners, 68136)
std::array<Position, 11> const FogPlaces =
{{
    { 6429.45f, 4471.29f, -210.28f, 1.86f },
    { 6490.47f, 4501.76f, -210.28f, 2.80f },
    { 6482.91f, 4559.22f, -210.28f, 3.33f },
    { 6396.12f, 4452.64f, -210.28f, 1.58f },
    { 6498.20f, 4548.60f, -210.28f, 3.19f },
    { 6384.13f, 4464.73f, -210.28f, 1.40f },
    { 6405.75f, 4470.43f, -210.28f, 1.59f },
    { 6443.60f, 4464.93f, -210.28f, 1.89f },
    { 6496.00f, 4524.36f, -210.28f, 2.99f },
    { 6477.99f, 4537.90f, -210.28f, 3.13f },
    { 6475.92f, 4514.80f, -210.28f, 3.03f }
}};

Creature* GetMegaera(WorldObject const* object)
{
    InstanceScript* instance = object->GetInstanceScript();
    return instance ? instance->GetCreature(DATA_MEGAERA) : nullptr;
}

bool IsFightOn(WorldObject const* object)
{
    InstanceScript* instance = object->GetInstanceScript();
    return instance && instance->GetBossState(DATA_MEGAERA) == IN_PROGRESS;
}

Player* PickOnIsland(Creature* creature, std::function<bool(Player*)> const& condition = nullptr)
{
    return PickFighter(creature->GetMap(), IslandCenter, IslandRadius, condition);
}

void Announce(WorldObject const* object, uint8 text, WorldObject const* target = nullptr)
{
    // Three more of them stand at the guardians' bells, far away.
    DCPandaria::SayIfText(object->FindNearestCreature(NPC_BELL_ANNOUNCER, 130.0f), text, target);
}

// Somebody who is no tank, if there is anybody else.
Player* PickNoTank(Creature* creature, uint32 withoutAura = 0)
{
    if (Player* player = PickOnIsland(creature, [withoutAura](Player* fighter)
        { return !IsTank(fighter) && (!withoutAura || !HasAuraFor(fighter, withoutAura)); }))
        return player;

    return PickOnIsland(creature);
}
}

// Her body. It fights nobody itself; it counts the heads, rages and keeps what they leave behind.
struct boss_megaera : public BossAI
{
    boss_megaera(Creature* creature) : BossAI(creature, DATA_MEGAERA) { }

    void Reset() override
    {
        _events.Reset();
        _running = false;
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatMovement(false);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
        me->SetRegeneratingHealth(false);
        me->SetFullHealth();
        if (!instance->IsBossDone(DATA_MEGAERA))
            _Reset();
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    // The Rampage, the only spell of hers that hurts: twenty times on everybody, and nobody can avoid it.
    void DamageDealt(Unit* victim, uint32& damage, DamageEffectType type, SpellSchoolMask /*school*/) override
    {
        if (type == SPELL_DIRECT_DAMAGE)
            damage = uint32(SpareBot(victim, int32(damage), 3));
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);

        // The oldest pool gives way.
        uint32 const entry = summon->GetEntry();
        if (entry != NPC_CINDERS && entry != NPC_ICY_GROUND)
            return;

        uint32 pools = 0;
        Creature* oldest = nullptr;
        for (ObjectGuid const& guid : summons)
            if (Creature* pool = ObjectAccessor::GetCreature(*me, guid))
                if (pool->GetEntry() == entry)
                {
                    ++pools;
                    if (!oldest)
                        oldest = pool;
                }

        if (pools > MAX_POOLS && oldest != summon)
            oldest->DespawnOrUnsummon();
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();

        // MoP has the flag for the instance bind on a head, and heads do not die here.
        if (InstanceMap* map = me->GetMap()->ToInstanceMap())
            map->PermBindAllPlayers();
    }

    uint32 GetData(uint32 type) const override
    {
        if (type >= DATA_MAY_SPIT && type < DATA_MAY_SPIT + KIND_COUNT)
            return !_quiet && _events.GetTimeUntilEvent(EVENT_SPIT_AGAIN + type - DATA_MAY_SPIT) == Milliseconds::max();

        return 0;
    }

    // A head has cast from the fog: the others of its kind wait.
    void SetData(uint32 type, uint32 pause) override
    {
        if (type >= DATA_MAY_SPIT && type < DATA_MAY_SPIT + KIND_COUNT)
            _events.RescheduleEvent(EVENT_SPIT_AGAIN + type - DATA_MAY_SPIT, Milliseconds(pause));
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_START_INTRO:
                // The third guardian has fallen.
                SendToHeads(ACTION_START_INTRO);
                break;
            case ACTION_ENCOUNTER_START:
                Start();
                break;
            case ACTION_ENCOUNTER_RESET:
                if (_running && IsWipe(me->GetMap(), IslandCenter, IslandRadius))
                    Fail();
                break;
            case ACTION_NETHER_TEAR:
                OpenTear();
                break;
            default:
                if (_running && action >= ACTION_HEAD_FALLS && action < ACTION_HEAD_FALLS + KIND_COUNT)
                    HeadFalls(uint8(action - ACTION_HEAD_FALLS));
                break;
        }
    }

    void UpdateAI(uint32 diff) override
    {
        if (!_running)
            return;

        _events.Update(diff);
        while (uint32 eventId = _events.ExecuteEvent())
        {
            ExecuteBodyEvent(eventId);
            if (!_running)
                return;
        }
    }

private:
    enum Events
    {
        EVENT_CHECK_ISLAND = 1,
        EVENT_BERSERK,
        EVENT_RAMPAGE_STARTS,
        EVENT_RAMPAGE,
        EVENT_RAMPAGE_ENDS,
        EVENT_NETHER_WYRM,

        // + kind
        EVENT_SPIT_AGAIN = 20
    };

    void ExecuteBodyEvent(uint32 eventId)
    {
        switch (eventId)
        {
            case EVENT_CHECK_ISLAND:
                if (IsWipe(me->GetMap(), IslandCenter, IslandRadius))
                {
                    Fail();
                    return;
                }

                _events.Repeat(2s);
                break;
            case EVENT_BERSERK:
                _berserk = true;
                SendToHeads(ACTION_RUN_AMOK);
                break;
            case EVENT_RAMPAGE_STARTS:
                Announce(me, TALK_RAMPAGE);
                SendToHeads(ACTION_RAMPAGE_STARTS);
                _events.RescheduleEvent(EVENT_RAMPAGE, 1s);
                break;
            case EVENT_RAMPAGE:
                Rampage();
                _events.Repeat(1s);
                break;
            case EVENT_RAMPAGE_ENDS:
                _quiet = false;
                _events.CancelEvent(EVENT_RAMPAGE);
                Announce(me, TALK_RAMPAGE_ENDS);
                SendToHeads(ACTION_RAMPAGE_ENDS);
                break;
            case EVENT_NETHER_WYRM:
                SendWyrm();
                break;
            default:
                // EVENT_SPIT_AGAIN: its end is all that counts.
                break;
        }
    }

    void Start()
    {
        if (_running || !me->IsAlive() || instance->IsBossDone(DATA_MEGAERA))
            return;

        _running = true;
        if (!instance->CheckRequiredBosses(DATA_MEGAERA))
        {
            Fail();
            return;
        }

        _berserk = false;
        _quiet = false;
        _fallen = 0;
        _killed.fill(0);
        _places.fill(ObjectGuid::Empty);
        _lastRampage = KIND_COUNT;
        _tears.clear();
        _waiting.clear();
        _waiting.push_back(KIND_FIRE);
        if (IsHeroic())
            _waiting.push_back(KIND_ARCANE);

        _events.Reset();
        _events.ScheduleEvent(EVENT_CHECK_ISLAND, 2s);
        _events.ScheduleEvent(EVENT_BERSERK, IsHeroic() ? 10min : 13min);
        me->setActive(true);
        me->SetFullHealth();
        instance->SetBossState(DATA_MEGAERA, IN_PROGRESS);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        SendToHeads(ACTION_ENCOUNTER_START);
    }

    void Fail()
    {
        // First, because every head that goes home reports back here.
        _running = false;
        _events.Reset();
        summons.DespawnAll();
        instance->SetBossState(DATA_MEGAERA, NOT_STARTED);
        ClearPlayers();
        CloseTears();
        me->CombatStop(true);
        me->SetFullHealth();
        me->setActive(false);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        SendToHeads(ACTION_ENCOUNTER_RESET);
    }

    void Win()
    {
        _running = false;
        _events.Reset();
        summons.DespawnAll();
        ClearPlayers();
        CloseTears();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        SendToHeads(ACTION_ENCOUNTER_WON);
        me->setActive(false);
        // Her chest on the island is shown by the instance script.
        KillForPlayers(me, &IslandCenter, IslandRadius);
    }

    void HeadFalls(uint8 kind)
    {
        ++_fallen;
        ++_killed[kind];
        if (_fallen >= HEADS_TO_KILL)
        {
            Win();
            return;
        }

        me->SetHealth(std::max<uint32>(1, uint32(me->CountPctFromMaxHealth(100 - HEALTH_PER_HEAD * _fallen))));
        _quiet = true;
        SendToHeads(ACTION_DIVE);

        // The kind that has waited longest takes the free place.
        _waiting.push_back(kind);
        uint8 const next = _waiting.front();
        _waiting.pop_front();
        if (Creature* head = FindInFog(next))
        {
            for (ObjectGuid& place : _places)
                if (place == head->GetGUID())
                    place.Clear();

            SendAction(head, ACTION_COME_FORWARD);
        }

        GrowHeads(kind);
        for (Creature* head : GetHeads())
            if (head->GetEntry() == Kinds[kind].Entry)
                head->AI()->SetData(DATA_BLOOD, _killed[kind]);

        _events.CancelEvent(EVENT_RAMPAGE);
        _events.RescheduleEvent(EVENT_RAMPAGE_STARTS, 4500ms);
        _events.RescheduleEvent(EVENT_RAMPAGE_ENDS, 24500ms);
    }

    // Two for the one that has fallen.
    void GrowHeads(uint8 kind)
    {
        for (uint8 i = 0; i < 2; ++i)
        {
            std::vector<uint8> free;
            for (uint8 place = 0; place < FogPlaces.size(); ++place)
                if (!_places[place])
                    free.push_back(place);

            if (free.empty())
                return;

            uint8 const place = free[urand(0, uint32(free.size()) - 1)];
            if (Creature* head = me->SummonCreature(Kinds[kind].Entry, FogPlaces[place], TEMPSUMMON_MANUAL_DESPAWN))
            {
                _places[place] = head->GetGUID();
                if (_berserk)
                    SendAction(head, ACTION_RUN_AMOK);
            }
        }
    }

    // Every head that has not fallen: the three (four) that are always there and those that have grown back.
    std::vector<Creature*> GetHeads() const
    {
        std::vector<uint32> entries;
        for (HeadKind const& kind : Kinds)
            entries.push_back(kind.Entry);

        std::list<Creature*> found;
        me->GetCreatureListWithEntryInGrid(found, entries, 200.0f);
        std::vector<Creature*> heads;
        for (Creature* head : found)
            if (head->IsAlive() && head->IsAIEnabled)
                heads.push_back(head);

        return heads;
    }

    void SendToHeads(int32 action)
    {
        for (Creature* head : GetHeads())
            SendAction(head, action);
    }

    Creature* FindInFog(uint8 kind) const
    {
        for (Creature* head : GetHeads())
            if (head->GetEntry() == Kinds[kind].Entry && head->HasAura(SPELL_CONCEALING_FOG)
                && !head->AI()->GetData(DATA_PLACE_AT_SHORE))
                return head;

        return nullptr;
    }

    // One element a second, never the same twice in a row.
    void Rampage()
    {
        uint8 const kinds = IsHeroic() ? uint8(KIND_COUNT) : uint8(KIND_ARCANE);
        uint8 kind = uint8(urand(0, kinds - 1));
        if (kind == _lastRampage)
            kind = (kind + 1) % kinds;

        _lastRampage = kind;
        float const factor = 1.0f + _killed[kind] * ValueOf(me, SPELL_RAMPAGE) / 100.0f;
        uint32 const spellId = Kinds[kind].Rampage;
        me->CastCustomSpell(spellId, SPELLVALUE_BASE_POINT0, int32(ValueOf(me, spellId) * factor), me, true);
    }

    // Heroic: the tears on the island

    void OpenTear()
    {
        std::list<Creature*> tears;
        me->GetCreatureListWithEntryInGrid(tears, NPC_NETHER_TEAR, 200.0f);
        std::vector<Creature*> closed;
        for (Creature* tear : tears)
            if (!tear->HasAura(SPELL_NETHER_TEAR))
                closed.push_back(tear);

        if (closed.empty())
            return;

        Creature* tear = closed[urand(0, uint32(closed.size()) - 1)];
        tear->CastSpell(tear, SPELL_NETHER_TEAR, true);
        for (uint8 i = 0; i < (Is25ManRaid() ? 6 : 2); ++i)
            _tears.push_back(tear->GetPosition());

        if (_events.GetTimeUntilEvent(EVENT_NETHER_WYRM) == Milliseconds::max())
            _events.ScheduleEvent(EVENT_NETHER_WYRM, Is25ManRaid() ? 1s : 3s);
    }

    void CloseTears()
    {
        if (!IsHeroic())
            return;

        std::list<Creature*> tears;
        me->GetCreatureListWithEntryInGrid(tears, NPC_NETHER_TEAR, 200.0f);
        for (Creature* tear : tears)
            tear->RemoveAurasDueToSpell(SPELL_NETHER_TEAR);
    }

    void SendWyrm()
    {
        if (_tears.empty())
            return;

        uint32 wyrms = 0;
        for (ObjectGuid const& guid : summons)
            if (Creature* summon = ObjectAccessor::GetCreature(*me, guid))
                if (summon->GetEntry() == NPC_NETHER_WYRM && summon->IsAlive())
                    ++wyrms;

        if (wyrms < MAX_WYRMS)
            if (Creature* wyrm = me->SummonCreature(NPC_NETHER_WYRM, _tears.front(), TEMPSUMMON_CORPSE_TIMED_DESPAWN,
                5000))
                DoZoneInCombat(wyrm);

        _tears.pop_front();
        if (!_tears.empty())
            _events.Repeat(Is25ManRaid() ? 1s : 3s);
    }

    void ClearPlayers()
    {
        for (uint32 spellId : { SPELL_CINDERS, SPELL_TORRENT_OF_ICE_TARGET, SPELL_ARCTIC_FREEZE_STACK,
            SPELL_ARCTIC_FREEZE_STUN, SPELL_ROT_ARMOR_DEBUFF, SPELL_IGNITE_FLESH_BURN, SPELL_DIFFUSION_DEBUFF,
            SPELL_ICY_GROUND, SPELL_SUPPRESSION })
            RemoveAuraFromPlayers(me, spellId);
    }

    EventMap _events;
    bool _running = false;
    bool _berserk = false;
    bool _quiet = false;                            // from the fall of a head to the end of the rampage
    uint8 _fallen = 0;
    uint8 _lastRampage = KIND_COUNT;
    std::array<uint32, KIND_COUNT> _killed { };
    std::array<ObjectGuid, FogPlaces.size()> _places { };
    std::deque<uint8> _waiting;                     // kinds in the fog, longest first
    std::deque<Position> _tears;                    // one for each wyrm that is still to come
};

// 70212, 70235, 70247, 70252 - a head
struct npc_megaera_head : public ScriptedAI
{
    npc_megaera_head(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript())
    {
        for (uint8 kind = 0; kind < KIND_COUNT; ++kind)
            if (Kinds[kind].Entry == me->GetEntry())
                _kind = kind;
    }

    enum Events
    {
        EVENT_BREATH = 1,
        EVENT_RAGE,
        EVENT_SPIT,
        EVENT_BALLS,
        EVENT_UNDER_WATER,
        EVENT_COME_UP
    };

    enum States
    {
        STATE_WAITS,                                // before the fight
        STATE_FOG,
        STATE_SHORE,
        STATE_UNDER_WATER,
        STATE_FALLS,                                // its last blow; the rest in UpdateAI
        STATE_FALLEN
    };

    void Reset() override
    {
        me->SetCombatMovement(false);
        me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_KNOCK_BACK, true);
        me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_KNOCK_BACK_DEST, true);
        if (!me->IsSummon())
            Wait();
    }

    // Grown back in the fog, right before a rampage
    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        me->HandleEmoteCommand(EMOTE_ONESHOT_EMERGE);
        _rampage = true;
        GoIntoFog(32s, 43s);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        if (_state == STATE_WAITS)
            SendAction(GetMegaera(me), ACTION_ENCOUNTER_START);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        // The body ends the fight for all of them.
        if (IsFightOn(me))
        {
            if (_state != STATE_SHORE)
                return;

            if (PickOnIsland(me))
                DoZoneInCombat();
            else
                SendAction(GetMegaera(me), ACTION_ENCOUNTER_RESET);
            return;
        }

        ScriptedAI::EnterEvadeMode(why);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/) override
    {
        if (_state != STATE_SHORE && _state != STATE_WAITS)
        {
            damage = 0;
            return;
        }

        if (damage < me->GetHealth())
            return;

        damage = me->GetHealth() - 1;
        // No head falls while they rampage, and none before the fight has begun.
        if (_state == STATE_SHORE && !_rampage)
            _state = STATE_FALLS;
    }

    uint32 GetData(uint32 type) const override
    {
        return type == DATA_PLACE_AT_SHORE && (_state == STATE_SHORE || _state == STATE_UNDER_WATER
            || _state == STATE_FALLS) ? 1 : 0;
    }

    void SetData(uint32 type, uint32 data) override
    {
        if (type != DATA_BLOOD || _state == STATE_FALLEN)
            return;

        if (Aura* blood = me->AddAura(SpellFor(me, Kinds[_kind].Blood), me))
            blood->SetStackAmount(uint8(data));
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_START_INTRO:
                if (_state == STATE_WAITS && !me->IsSummon())
                {
                    Wait();
                    me->HandleEmoteCommand(EMOTE_ONESHOT_EMERGE);
                }
                break;
            case ACTION_ENCOUNTER_START:
                if (IsFirstAtShore())
                    FightAtShore(false);
                else
                    GoIntoFog(10s, 17s);
                break;
            case ACTION_ENCOUNTER_RESET:
                if (!me->IsSummon())
                    GoHome();
                break;
            case ACTION_ENCOUNTER_WON:
                if (_state != STATE_FALLEN)
                    Leave();
                break;
            case ACTION_DIVE:
                _rampage = true;
                if (_state == STATE_SHORE)
                    Dive();
                break;
            case ACTION_COME_FORWARD:
                _comesForward = true;
                Dive();
                break;
            case ACTION_RAMPAGE_STARTS:
                _events.RescheduleEvent(EVENT_BALLS, 500ms, 1500ms);
                break;
            case ACTION_RAMPAGE_ENDS:
                _rampage = false;
                _events.CancelEvent(EVENT_BALLS);
                break;
            case ACTION_RUN_AMOK:
                DoCastSelf(SPELL_BERSERK, true);
                break;
            default:
                break;
        }
    }

    void UpdateAI(uint32 diff) override
    {
        if (_state == STATE_FALLS)
        {
            Fall();
            return;
        }

        if (_state == STATE_FALLEN)
        {
            // What it has left on somebody still strikes in its name and would hold the raid in combat for good.
            if (me->IsInCombat())
                me->CombatStop(true);

            return;
        }

        if (_state == STATE_WAITS)
        {
            // Somebody has woken it, but the fight could not begin.
            if (me->IsEngaged())
                UpdateVictim();

            return;
        }

        if (_aimed.IsRunning(me))
            return;

        _events.Update(diff);
        if (_state == STATE_SHORE && !UpdateVictim())
            return;

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = _events.ExecuteEvent())
        {
            ExecuteHeadEvent(eventId);
            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        if (_state == STATE_SHORE && !_rampage)
            DoMeleeAttackIfReady();
    }

private:
    void ExecuteHeadEvent(uint32 eventId)
    {
        switch (eventId)
        {
            case EVENT_BREATH:
                if (!_rampage)
                    if (Unit* victim = me->GetVictim())
                        _aimed.Start(me, victim, Kinds[_kind].Breath);

                _events.Repeat(16s, 18s);
                break;
            case EVENT_RAGE:
                // Nobody is within its reach.
                if (Unit* victim = me->GetVictim())
                    if (!_rampage && !me->IsWithinMeleeRange(victim))
                        if (Player* target = PickNoTank(me))
                            DoCast(target, Kinds[_kind].Rage);

                _events.Repeat(4s);
                break;
            case EVENT_SPIT:
                Spit();
                break;
            case EVENT_BALLS:
                if (Player* target = PickNoTank(me))
                    DoCast(target, Kinds[_kind].Balls, true);

                _events.Repeat(2s, 3s);
                break;
            case EVENT_UNDER_WATER:
                me->SetVisible(false);
                if (_comesForward)
                {
                    Position const& shore = Kinds[_kind].Shore;
                    me->NearTeleportTo(shore.GetPositionX(), shore.GetPositionY(), shore.GetPositionZ(),
                        shore.GetOrientation());
                }
                break;
            case EVENT_COME_UP:
                me->SetVisible(true);
                me->HandleEmoteCommand(EMOTE_ONESHOT_EMERGE);
                me->SetFullHealth();
                FightAtShore(true);
                break;
            default:
                break;
        }
    }

    bool IsFirstAtShore() const
    {
        return _kind == KIND_FROST || _kind == KIND_POISON;
    }

    void SetTouchable(bool touchable)
    {
        // The players stay in combat with a head that is only under water. One in the fog spits at them, which a
        // creature immune to players could not do.
        me->SetImmuneToPC(!touchable && _state != STATE_FOG, true);
        me->SetReactState(touchable ? REACT_AGGRESSIVE : REACT_PASSIVE);
        if (touchable)
            me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
        else
            me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
    }

    // At its place in the lake: under water until the three guardians have fallen, and after her death.
    void Wait()
    {
        _state = STATE_WAITS;
        _events.Reset();
        _rampage = false;
        _comesForward = false;
        bool const isAwake = _instance && _instance->GetData(DATA_MEGAERA_EVENT) >= GUARDIANS_TO_KILL
            && !_instance->IsBossDone(DATA_MEGAERA);
        me->SetVisible(isAwake);
        SetTouchable(isAwake && IsFirstAtShore());
    }

    void GoHome()
    {
        me->InterruptNonMeleeSpells(true);
        me->RemoveAllAuras();
        me->CombatStop(true);
        me->GetThreatMgr().ClearAllThreat();
        me->SetFullHealth();
        Position const& home = me->GetHomePosition();
        me->NearTeleportTo(home.GetPositionX(), home.GetPositionY(), home.GetPositionZ(), home.GetOrientation());
        Wait();
        if (_instance)
            _instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    }

    void FightAtShore(bool afterRampage)
    {
        _state = STATE_SHORE;
        _comesForward = false;
        me->RemoveAurasDueToSpell(SPELL_CONCEALING_FOG);
        SetTouchable(true);
        _events.Reset();
        if (_rampage && afterRampage)
            _events.ScheduleEvent(EVENT_BREATH, 28s, 33s);
        else
            _events.ScheduleEvent(EVENT_BREATH, 8s, 14s);

        _events.ScheduleEvent(EVENT_RAGE, 18s);
        DoZoneInCombat();
        if (_instance)
            _instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
    }

    void GoIntoFog(Milliseconds first, Milliseconds last)
    {
        _state = STATE_FOG;
        SetTouchable(false);
        me->SetVisible(true);
        me->AddAura(SPELL_CONCEALING_FOG, me);
        me->SetFacingTo(me->GetAngle(&IslandCenter));
        _events.Reset();
        _events.ScheduleEvent(EVENT_SPIT, first, last);
    }

    // Under water, then up again at the shore, healed.
    void Dive()
    {
        if (_state != STATE_SHORE && _state != STATE_FOG)
            return;

        _state = STATE_UNDER_WATER;
        me->InterruptNonMeleeSpells(true);
        SetTouchable(false);
        me->HandleEmoteCommand(EMOTE_ONESHOT_SUBMERGE);
        DoCastSelf(SPELL_HYDRA_FRENZY, true);
        _events.Reset();
        _events.ScheduleEvent(EVENT_UNDER_WATER, 1200ms);
        _events.ScheduleEvent(EVENT_COME_UP, 2700ms);
    }

    void Fall()
    {
        Leave();
        SendAction(GetMegaera(me), ACTION_HEAD_FALLS + _kind);
    }

    // Under water for the rest of the fight
    void Leave()
    {
        _state = STATE_FALLEN;
        _events.Reset();
        me->InterruptNonMeleeSpells(true);
        me->RemoveAllAuras();
        SetTouchable(false);
        me->CombatStop(true);
        me->HandleEmoteCommand(EMOTE_ONESHOT_SUBMERGE);
        me->m_Events.AddEventAtOffset([this]
        {
            if (_state == STATE_FALLEN)
                me->SetVisible(false);
        }, 1200ms);

        if (_instance)
            _instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);

        // Those of the data stay for the next attempt.
        if (me->IsSummon())
            me->DespawnOrUnsummon(2s);
    }

    // What a head does from the fog

    void Spit()
    {
        Creature* megaera = GetMegaera(me);
        if (!megaera || _state != STATE_FOG)
            return;

        if (!megaera->AI()->GetData(DATA_MAY_SPIT + _kind))
        {
            _events.Repeat(3s, 8s);
            return;
        }

        Milliseconds next = randtime(23s, 29s);
        uint32 pause = 5 * IN_MILLISECONDS;
        switch (_kind)
        {
            case KIND_FIRE:
                DoCastSelf(SPELL_CINDERS);
                if (IsHeroic())
                    next = randtime(54s, 60s);
                break;
            case KIND_FROST:
                SendTorrent(megaera);
                next = randtime(26s, 45s);
                pause = 11 * IN_MILLISECONDS;
                break;
            case KIND_POISON:
                // One falls on a player, the others (heroic) anywhere on the island.
                if (Player* target = PickNoTank(me))
                {
                    DoCast(target, SPELL_BALLS_POISON, true);
                    megaera->SummonCreature(NPC_ACID_RAIN, target->GetPosition(), TEMPSUMMON_TIMED_DESPAWN, 6000);
                    for (uint8 i = 0; i < (IsHeroic() ? 2 : 0); ++i)
                        megaera->SummonCreature(NPC_ACID_RAIN,
                            PointFrom(IslandCenter, frand(5.0f, 28.0f), frand(0.0f, 2.0f * float(M_PI))),
                            TEMPSUMMON_TIMED_DESPAWN, 6000);
                }

                if (IsHeroic())
                    next = randtime(54s, 60s);
                break;
            case KIND_ARCANE:
                megaera->AI()->DoAction(ACTION_NETHER_TEAR);
                next = randtime(22s, 27s);
                break;
            default:
                break;
        }

        megaera->AI()->SetData(DATA_MAY_SPIT + _kind, pause);
        _events.Repeat(next);
    }

    void SendTorrent(Creature* megaera)
    {
        Player* target = PickNoTank(me, SPELL_TORRENT_OF_ICE_TARGET);
        if (!target)
            return;

        if (Creature* torrent = megaera->SummonCreature(NPC_TORRENT_OF_ICE, target->GetPosition(),
            TEMPSUMMON_TIMED_DESPAWN, 11500))
        {
            torrent->AI()->SetGUID(target->GetGUID());
            DoCast(torrent, SPELL_TORRENT_OF_ICE, true);
        }
    }

    InstanceScript* _instance;
    EventMap _events;
    AimedCast _aimed;
    States _state = STATE_WAITS;
    uint8 _kind = KIND_FIRE;
    bool _rampage = false;
    bool _comesForward = false;
};

// 70432, 70446 - what cinders and torrents leave on the island
struct npc_megaera_pool : public ScriptedAI
{
    npc_megaera_pool(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        MakeProp(me);
        DoCastSelf(IsIce() ? SPELL_ICY_GROUND_VISUAL : SPELL_CINDERS_POOL, true);
        if (!IsIce())
            MeltIce();

        _pulse = PULSE;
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

        _pulse = PULSE;
        for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), IsIce() ? 8.2f : 5.0f))
        {
            if (!IsIce())
                StrikeFor(me, player, SPELL_CINDERS_DAMAGE,
                    SpareBot(player, ValueOf(me, SPELL_CINDERS_DAMAGE, EFFECT_1), 4));
            else if (IsBot(player))
                StrikeFor(me, player, SPELL_ICY_GROUND, SpareBot(player, ValueOf(me, SPELL_ICY_GROUND), 3));
            else
                HoldAura(me, player, SPELL_ICY_GROUND, 1500ms);
        }
    }

private:
    static uint32 constexpr PULSE = 1000;

    bool IsIce() const { return me->GetEntry() == NPC_ICY_GROUND; }

    // Cinders melt the ice they fall on.
    void MeltIce()
    {
        std::list<Creature*> patches;
        me->GetCreatureListWithEntryInGrid(patches, NPC_ICY_GROUND, 9.0f);
        for (Creature* ice : patches)
            ice->DespawnOrUnsummon();
    }

    uint32 _pulse = PULSE;
};

// 70435 - a glob of acid that falls on the island; the further away one is the less it hurts
struct npc_megaera_acid_rain : public ScriptedAI
{
    npc_megaera_acid_rain(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        MakeProp(me);
        me->SetFaction(FACTION_MONSTER);
        DoCastSelf(SPELL_ACID_RAIN_VISUAL, true);
        _fall = 3000;
    }

    void AttackStart(Unit* /*victim*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        if (!_fall)
            return;

        if (_fall > diff)
        {
            _fall -= diff;
            return;
        }

        _fall = 0;
        me->RemoveAurasDueToSpell(SPELL_ACID_RAIN_VISUAL);
        DoCastSelf(SPELL_ACID_RAIN_DAMAGE, true);
    }

private:
    uint32 _fall = 3000;
};

// 70439 - the beam of ice that follows a player and leaves frozen ground behind
struct npc_megaera_torrent_of_ice : public ScriptedAI
{
    npc_megaera_torrent_of_ice(Creature* creature) : ScriptedAI(creature) { }

    enum Events
    {
        EVENT_BEGIN = 1,
        EVENT_FOLLOW,
        EVENT_STRIKE,
        EVENT_FREEZE_GROUND
    };

    void Reset() override
    {
        MakeProp(me);
    }

    void AttackStart(Unit* /*victim*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void SetGUID(ObjectGuid const& guid, int32 /*id*/) override
    {
        _targetGuid = guid;
        if (Player* target = ObjectAccessor::GetPlayer(*me, guid))
        {
            me->AddAura(SPELL_TORRENT_OF_ICE_TARGET, target);
            Announce(me, TALK_TORRENT_OF_ICE, target);
        }

        // Time to get away from it.
        _events.ScheduleEvent(EVENT_BEGIN, 3s);
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);
        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_BEGIN:
                    DoCastSelf(SPELL_TORRENT_OF_ICE_NPC, true);
                    _events.ScheduleEvent(EVENT_FOLLOW, 1ms);
                    _events.ScheduleEvent(EVENT_STRIKE, 500ms);
                    _events.ScheduleEvent(EVENT_FREEZE_GROUND, 1s);
                    break;
                case EVENT_FOLLOW:
                    Follow();
                    _events.Repeat(500ms);
                    break;
                case EVENT_STRIKE:
                    for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), 5.0f))
                        StrikeFor(me, player, SPELL_TORRENT_OF_ICE_DAMAGE,
                            SpareBot(player, ValueOf(me, SPELL_TORRENT_OF_ICE_DAMAGE, EFFECT_2), 3));

                    _events.Repeat(500ms);
                    break;
                case EVENT_FREEZE_GROUND:
                    if (Creature* megaera = GetMegaera(me))
                        megaera->SummonCreature(NPC_ICY_GROUND, me->GetPosition(), TEMPSUMMON_TIMED_DESPAWN,
                            HasHuman(me->GetMap(), IslandCenter, IslandRadius) ? 180000 : 40000);

                    _events.Repeat(1500ms);
                    break;
                default:
                    break;
            }
        }
    }

private:
    void Follow()
    {
        Player* target = ObjectAccessor::GetPlayer(*me, _targetGuid);
        if (!target || !target->IsAlive() || !target->IsWithinDist2d(&IslandCenter, IslandRadius))
        {
            // It goes on with somebody else.
            target = PickOnIsland(me);
            _targetGuid = target ? target->GetGUID() : ObjectGuid::Empty;
        }

        // Slower than a player who runs, and the island is flat: no path has to be searched.
        if (target && !me->IsWithinDist2d(target, 1.0f))
            me->GetMotionMaster()->MovePoint(0, target->GetPosition(), FORCED_MOVEMENT_RUN, 4.5f, false);
    }

    EventMap _events;
    ObjectGuid _targetGuid;
};

// 70507 - comes out of the tears (heroic)
struct npc_megaera_nether_wyrm : public ScriptedAI
{
    npc_megaera_nether_wyrm(Creature* creature) : ScriptedAI(creature) { }

    enum Events
    {
        EVENT_NETHER_SPIKE = 1,
        EVENT_SUPPRESSION
    };

    void Reset() override
    {
        _events.Reset();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _events.ScheduleEvent(EVENT_NETHER_SPIKE, 2s, 6s);
        _events.ScheduleEvent(EVENT_SUPPRESSION, 12s, 20s);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        if (IsFightOn(me) && PickOnIsland(me))
        {
            DoZoneInCombat();
            return;
        }

        ScriptedAI::EnterEvadeMode(why);
        me->DespawnOrUnsummon(1s);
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
                case EVENT_NETHER_SPIKE:
                    if (Player* target = PickOnIsland(me))
                        DoCast(target, SPELL_NETHER_SPIKE);

                    _events.Repeat(7s, 11s);
                    break;
                case EVENT_SUPPRESSION:
                    DoCastSelf(SPELL_SUPPRESSION);
                    _events.Repeat(18s, 23s);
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
    EventMap _events;
};

// 137730, 137731, 139839, 139840, 139842, 139843, 139992, 139993 - the breaths: bots stand where they stand, so only
// the one the head fights is hit among them
class spell_megaera_breath : public SpellScript
{
    PrepareSpellScript(spell_megaera_breath);

    void SpareBots(std::list<WorldObject*>& targets)
    {
        Unit* victim = GetCaster()->GetVictim();
        targets.remove_if([victim](WorldObject* target)
        {
            Unit* unit = target->ToUnit();
            return !unit || (unit != victim && IsBot(unit));
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_megaera_breath::SpareBots, EFFECT_ALL,
            TARGET_UNIT_CONE_ENEMY_104);
    }
};

// 139843 - Arctic Freeze: with the last stack the victim freezes
class spell_megaera_arctic_freeze : public AuraScript
{
    PrepareAuraScript(spell_megaera_arctic_freeze);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_ARCTIC_FREEZE_STUN });
    }

    void Freeze(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Unit* target = GetTarget();
        if (GetStackAmount() < GetSpellInfo()->StackAmount || target->HasAura(SPELL_ARCTIC_FREEZE_STUN))
            return;

        Unit* caster = GetCaster();
        Aura* stun = (caster ? caster : target)->AddAura(SPELL_ARCTIC_FREEZE_STUN, target);
        // Bots do not take turns at the head.
        if (stun && IsBot(target))
            stun->SetDuration(5 * IN_MILLISECONDS);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_megaera_arctic_freeze::Freeze, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY,
            AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
    }
};

// 139822 - Cinders on one player, nobody who tanks and nobody the torrent follows
class spell_megaera_cinders : public SpellScript
{
    PrepareSpellScript(spell_megaera_cinders);

    void PickTarget(std::list<WorldObject*>& targets)
    {
        targets.clear();
        if (!_isPicked)
        {
            _isPicked = true;
            if (Creature* caster = GetCaster()->ToCreature())
                if (Player* target = PickNoTank(caster, SPELL_TORRENT_OF_ICE_TARGET))
                    _targetGuid = target->GetGUID();
        }

        if (Player* target = ObjectAccessor::GetPlayer(*GetCaster(), _targetGuid))
            targets.push_back(target);
    }

    void Tell(SpellEffIndex /*effIndex*/)
    {
        if (Unit* target = GetHitUnit())
            Announce(target, TALK_CINDERS, target);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_megaera_cinders::PickTarget, EFFECT_ALL,
            TARGET_UNIT_SRC_AREA_ENEMY);
        OnEffectHitTarget += SpellEffectFn(spell_megaera_cinders::Tell, EFFECT_1, SPELL_EFFECT_APPLY_AURA);
    }

    bool _isPicked = false;
    ObjectGuid _targetGuid;
};

class spell_megaera_cinders_aura : public AuraScript
{
    PrepareAuraScript(spell_megaera_cinders_aura);

    void SpareBots(AuraEffect const* /*aurEff*/, int32& amount, bool& /*canBeRecalculated*/)
    {
        if (Unit* owner = GetUnitOwner())
            amount = SpareBot(owner, amount, 4);
    }

    // Heroic: the burning player leaves fire on his way.
    void LeaveFire(AuraEffect const* aurEff)
    {
        if (GetTarget()->GetMap()->IsHeroic() && aurEff->GetTickNumber() % 3 == 0)
            DropPool(GetTarget());
    }

    void DropLast(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        DropPool(GetTarget());
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_megaera_cinders_aura::SpareBots, EFFECT_1,
            SPELL_AURA_PERIODIC_DAMAGE);
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_megaera_cinders_aura::LeaveFire, EFFECT_1,
            SPELL_AURA_PERIODIC_DAMAGE);
        AfterEffectRemove += AuraEffectRemoveFn(spell_megaera_cinders_aura::DropLast, EFFECT_1,
            SPELL_AURA_PERIODIC_DAMAGE, AURA_EFFECT_HANDLE_REAL);
    }

private:
    static void DropPool(Unit* target)
    {
        Creature* megaera = GetMegaera(target);
        if (megaera && IsFightOn(target) && target->IsWithinDist2d(&IslandCenter, IslandRadius))
            megaera->SummonCreature(NPC_CINDERS, target->GetPosition(), TEMPSUMMON_TIMED_DESPAWN, 60000);
    }
};

// 139850 - Acid Rain: 2.5 % less for every yard, down to a quarter
class spell_megaera_acid_rain : public SpellScript
{
    PrepareSpellScript(spell_megaera_acid_rain);

    void HandleDamage(SpellEffIndex /*effIndex*/)
    {
        Unit* target = GetHitUnit();
        if (!target)
            return;

        float const distance = std::min(30.0f, GetCaster()->GetDistance2d(target));
        SetHitDamage(SpareBot(target, int32(GetHitDamage() * (1.0f - 0.025f * distance)), 25));
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_megaera_acid_rain::HandleDamage, EFFECT_0,
            SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

// 139835, 139866, 139875, 139890 - the script strikes and summons at their place; they are only the picture
class spell_megaera_picture_only : public AuraScript
{
    PrepareAuraScript(spell_megaera_picture_only);

    void PreventTrigger(AuraEffect const* /*aurEff*/)
    {
        PreventDefaultAction();
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_megaera_picture_only::PreventTrigger, EFFECT_0,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};

void AddSC_boss_megaera_dc()
{
    RegisterToTCreatureAI(boss_megaera);
    RegisterToTCreatureAI(npc_megaera_head);
    RegisterToTCreatureAI(npc_megaera_pool);
    RegisterToTCreatureAI(npc_megaera_acid_rain);
    RegisterToTCreatureAI(npc_megaera_torrent_of_ice);
    RegisterToTCreatureAI(npc_megaera_nether_wyrm);
    RegisterSpellScript(spell_megaera_breath);
    RegisterSpellScript(spell_megaera_arctic_freeze);
    RegisterSpellAndAuraScriptPair(spell_megaera_cinders, spell_megaera_cinders_aura);
    RegisterSpellScript(spell_megaera_acid_rain);
    RegisterSpellScript(spell_megaera_picture_only);
}
