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
 * Mogu'shan Vaults (map 1008): trash, Lorewalker Cho and the history of the kings.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/MogushanVault/mogu_shan_vault.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   npc_msv_lorewalker_cho             creature 61348
 *   npc_spirit_kings_story             creatures 61421 Zian, 61423 Qiang, 61427 Subetai, 61429 Meng
 *   npc_spirit_kings_guardian          creatures 61250, 61341, 61345, 61347
 *   npc_stone_quilen                   creature 2360576 (MoP: 60576)
 *   npc_enormous_stone_quilen          creature 64183
 *   npc_cursed_mogu_sculture           creatures 61989, 61334 (LoA's spelling)
 *   npc_mogu_ghost_essence             creature 62004
 *   npc_zandalari_skullcharger         creature 60375
 *   npc_zandalari_pterror_wing         creature 60384
 *   npc_zandalari_terror_rider         creature 60386
 *   npc_zandalari_fire_dancer          creature 60402
 *   npc_zandalari_infiltrator          creature 60381
 *   npc_msv_explosives                 creature 60644
 *   npc_troll_explosives               creatures 60388 to 60395
 *   npc_mogushan_arcanist              creature 64063
 *   npc_mogu_warden                    creatures 64061, 64947
 *   npc_mogu_engine_keeper             creature 64068
 *   npc_mogu_secret_keeper             creature 61131
 *   npc_shan_xi_watershaper            creature 61139
 *   spell_mvault_detonate              spell 117241
 *
 * DC deltas vs LoA:
 *   * Cho is one creature that walks from place to place. LoA had each boss summon another one. If he does not get to
 *     the next place in a minute he is set down there.
 *   * If only bots stand around him he tells the history of the kings without being asked.
 *   * The sculptures of a row wake together when a player comes within 15 yards of one; the ghost essence only shows
 *     the way. LoA had the ghost wake them with a spell that looked for its targets in a 25 yard circle.
 *   * The Petrification of the great quilens is given by the quilen itself, to players within 60 yards. The spells
 *     125090 and 125092 ask for all enemies on the map every two seconds.
 *   * Troll Rush: the charger runs after its target with the running charge (116607). The channel 116606 would hold it.
 *   * The pterror wings have no vehicle: the rider shows himself when his wing falls. A wing that is attacked comes
 *     down to the ground, so that melee fighters and bots can reach it. LoA's hovered twenty yards up.
 *   * Which quilens go into a frenzy is worked out by the quilen: the one (25 players: two) whose place is nearest to
 *     each of the three marks 60833.
 *   * Impale keeps the weapon damage of the spell; LoA put fixed numbers of level 90 in its place.
 *   * No feather fall at the Engine of Nalak'sha (area trigger 8750) and no Leng Windstaff with a gossip that takes a
 *     nerf off the raid.
 */

#include "Containers.h"
#include "Creature.h"
#include "EventMap.h"
#include "InstanceScript.h"
#include "Map.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "SpellAuras.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "TemporarySummon.h"
#include "ThreatManager.h"
#include "../pandaria_script_helpers.h"
#include "mogushan_vaults_dc.h"
#include <algorithm>
#include <array>
#include <list>
#include <vector>

using namespace MogushanVaults;

namespace
{
enum VaultTrashSpells
{
    // Quilens
    SPELL_PETRIFYING                = 125092,
    SPELL_PETRIFIED_TO_THE_BONE     = 115877,       // Fully Petrified
    SPELL_MONSTROUS_BITE            = 125096,
    SPELL_SUNDERING_BITE            = 116970,
    SPELL_PROTECTIVE_FRENZY         = 116982,
    SPELL_FORTIFY_STONE             = 116980,
    SPELL_SHATTERING_STONE          = 116977,
    SPELL_QUILEN_ASSAULT            = 116990,

    // Cursed Mogu Sculptures
    SPELL_STONE_VISUAL              = 118205,       // Inactive Visual, a full immunity
    SPELL_SPIRIT_BOLT               = 121224,
    SPELL_GROUND_SLAM               = 121087,
    SPELL_IMPALE                    = 121247,
    SPELL_CURSE_OF_VITALITY         = 121245,

    // Zandalari
    SPELL_TROLL_RUSH                = 116607,
    SPELL_DEVASTATE                 = 78660,
    SPELL_SUNDER_ARMOR              = 76622,
    SPELL_SHIELD_SLAM               = 49863,
    SPELL_PYROBLAST                 = 120670,
    SPELL_BLAZING_SPEED             = 116592,
    SPELL_FIREBOLT                  = 15228,
    SPELL_DETONATE                  = 117241,
    SPELL_SMOKE_BOMB                = 116595,
    SPELL_EXPLOSION_DAMAGE          = 116510,

    // The history of the kings
    SPELL_SHADOW_BLAST              = 119365,
    SPELL_KINGSGUARD_ENRAGE         = 119629,
    SPELL_ARCHER_SHOOT              = 119524,
    SPELL_CRUSHING_ATTACK           = 119513,

    // Engine of Nalak'sha, Terracotta Gallery
    SPELL_RAW_ENERGY                = 126973,
    SPELL_FORCEFUL_SWING            = 126955,
    SPELL_TOUCH_OF_NALAKSHA         = 126958,
    SPELL_WARDENS_FURY              = 126970,
    SPELL_ENHANCED_RECONSTRUCTION   = 126980,
    SPELL_FLESH_TO_STONE            = 118552,
    SPELL_STONE_BLOCK               = 118529,
    SPELL_FROST_CHANNELING          = 45846,
    SPELL_LIFESTREAM                = 118564,

    // Stock pictures
    SPELL_LANDING_MARK              = 64469,        // Void Zone Visual (46265 leaves a Dark Fiend behind)
    SPELL_FLAME_PATCH               = 42344
};

enum VaultTrashEvents
{
    EVENT_SPELL_1                   = 1,
    EVENT_SPELL_2,
    EVENT_SPELL_3,
    EVENT_SPELL_4,
    EVENT_CLEAR_FIXATE,
    EVENT_PETRIFY,
    EVENT_FRENZY
};

enum VaultTrashMisc
{
    ACTION_DETONATE                 = 100,

    POINT_PATROL                    = 1,
    POINT_LANDED                    = 2,
    POINT_GHOST                     = 3,
    POINT_FLAME_END                 = 4,
    POINT_CHO                       = 5,

    NPC_FLAME_FIRST                 = 60388,        // Troll Explosives, one for each of the eight directions
    NPC_FLAME_COUNT                 = 8,

    TALK_FENG_RIPE                  = 6             // "Ripe for the picking."
};

float const RoomOfFengRadius = 60.0f;

// Trash that fights with a list of timed spells.
struct VaultTrashAI : public ScriptedAI
{
    VaultTrashAI(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _events.Reset();
        me->GetThreatMgr().ClearFixate();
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
            ExecuteEvent(eventId);
            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        if (_strikes)
            DoMeleeAttackIfReady();
    }

protected:
    virtual void ExecuteEvent(uint32 eventId) = 0;

    Unit* RandomPlayer(float range)
    {
        return SelectTarget(SelectTargetMethod::Random, 0, range, true, false);
    }

    // Goes for one player for some time.
    void FixateRandom(Milliseconds time, uint32 markSpellId = 0)
    {
        Unit* target = RandomPlayer(40.0f);
        if (!target)
            return;

        if (markSpellId)
            DCPandariaMSV::HoldAura(me, target, markSpellId, time);

        me->GetThreatMgr().FixateTarget(target);
        _events.RescheduleEvent(EVENT_CLEAR_FIXATE, time);
    }

    // Whoever is stone through and through goes to pieces at the next bite.
    void BreakPetrified()
    {
        if (Unit* victim = me->GetVictim())
            if (victim->HasAura(SPELL_PETRIFIED_TO_THE_BONE) && me->IsWithinMeleeRange(victim))
                Unit::Kill(me, victim);
    }

    EventMap _events;
    bool _strikes = true;
};

// Where Cho goes, what he says there, and what he waits for before he goes on.
enum ChoGate
{
    CHO_GOES_ON,
    CHO_WAITS_PLAYER,                               // somebody comes near
    CHO_WAITS_STONE_GUARD,
    CHO_WAITS_FIRST_ROW,                            // of the sculptures in front of Feng
    CHO_WAITS_SECOND_ROW,
    CHO_WAITS_FENG,
    CHO_WAITS_GARAJAL,
    CHO_WAITS_QUESTION,                             // the gossip, or bots only
    CHO_WAITS_KING,                                 // the guards of the king he has just talked about
    CHO_STAYS
};

struct ChoStop
{
    Position Place;
    int32 Talk;                                     // -1: nothing
    Seconds Pause;
    ChoGate Gate;
};

int32 const NoTalk = -1;

std::array<ChoStop, 27> const ChoWay =
{ {
    { { 3899.50f, 1045.20f, 485.80f, 1.55f }, NoTalk, 0s,  CHO_WAITS_PLAYER      },
    { { 3899.50f, 1045.20f, 485.80f, 1.55f }, 0,      11s, CHO_GOES_ON           },
    { { 3899.61f, 1065.92f, 485.61f, 1.57f }, 1,      0s,  CHO_GOES_ON           },
    { { 3899.62f, 1075.77f, 481.13f, 1.57f }, NoTalk, 0s,  CHO_GOES_ON           },
    { { 3899.46f, 1093.46f, 481.13f, 1.57f }, 2,      0s,  CHO_WAITS_STONE_GUARD },
    { { 3899.40f, 1141.01f, 481.13f, 1.57f }, NoTalk, 0s,  CHO_GOES_ON           },
    { { 3899.31f, 1166.93f, 466.17f, 1.57f }, NoTalk, 0s,  CHO_GOES_ON           },
    { { 3899.08f, 1258.88f, 466.17f, 1.57f }, 3,      4s,  CHO_GOES_ON           },
    { { 3899.30f, 1290.44f, 470.83f, 1.57f }, 4,      3s,  CHO_WAITS_FIRST_ROW   },
    { { 3899.37f, 1320.83f, 466.42f, 1.57f }, NoTalk, 0s,  CHO_GOES_ON           },
    { { 3899.45f, 1341.52f, 466.56f, 0.02f }, 5,      3s,  CHO_WAITS_SECOND_ROW  },
    { { 3919.74f, 1341.47f, 466.42f, 0.02f }, 6,      0s,  CHO_GOES_ON           },
    { { 3947.74f, 1341.54f, 461.94f, 0.02f }, 7,      8s,  CHO_GOES_ON           },
    { { 3947.74f, 1341.54f, 461.94f, 0.02f }, 8,      0s,  CHO_WAITS_FENG        },
    { { 4122.83f, 1341.56f, 461.91f, 0.02f }, 9,      0s,  CHO_GOES_ON           },
    { { 4136.24f, 1341.61f, 461.91f, 0.02f }, 10,     12s, CHO_GOES_ON           },
    { { 4175.31f, 1341.69f, 461.91f, 0.02f }, 11,     8s,  CHO_GOES_ON           },
    { { 4175.31f, 1341.69f, 461.91f, 0.02f }, 12,     0s,  CHO_WAITS_GARAJAL     },
    { { 4285.19f, 1531.82f, 438.78f, 3.64f }, NoTalk, 0s,  CHO_WAITS_QUESTION    },
    { { 4259.42f, 1531.59f, 423.93f, 3.15f }, NoTalk, 0s,  CHO_GOES_ON           },
    { { 4226.63f, 1488.79f, 423.93f, 4.70f }, 13,     8s,  CHO_GOES_ON           },
    { { 4192.69f, 1489.01f, 423.93f, 4.70f }, 14,     3s,  CHO_WAITS_KING        },
    { { 4226.63f, 1488.79f, 423.93f, 4.70f }, 15,     3s,  CHO_WAITS_KING        },
    { { 4226.00f, 1500.00f, 423.93f, 0.90f }, 16,     3s,  CHO_WAITS_KING        },
    { { 4176.84f, 1520.00f, 423.93f, 3.17f }, 17,     3s,  CHO_WAITS_KING        },
    { { 4177.08f, 1566.69f, 438.79f, 1.60f }, NoTalk, 0s,  CHO_GOES_ON           },
    { { 4182.71f, 1574.30f, 438.79f, 0.01f }, NoTalk, 0s,  CHO_STAYS             }
} };

std::size_t const ChoDoorStop = 8;                  // the Stone Guard is dead
std::size_t const ChoFengStop = 14;                 // Feng is dead
std::size_t const ChoGalleryStop = 18;              // Gara'jal is dead
std::size_t const ChoStoryStop = 20;                // the kings' images appear
std::size_t const ChoFirstKingStop = 21;
std::size_t const ChoLastStop = 26;

std::array<uint32, 4> const StoryKings =
{
    NPC_STORY_ZIAN, NPC_STORY_QIANG, NPC_STORY_SUBETAI, NPC_STORY_MENG
};

uint32 GuardsOf(uint32 storyKing)
{
    switch (storyKing)
    {
        case NPC_STORY_ZIAN:
            return NPC_SORCERER_MOGU;
        case NPC_STORY_QIANG:
            return NPC_MOUNTED_MOGU;
        case NPC_STORY_SUBETAI:
            return NPC_MOGU_ARCHER;
        default:
            return NPC_KINGSGUARD;
    }
}

float const GalleryRadius = 110.0f;

std::list<Creature*> CreaturesNear(Creature const* center, uint32 entry, float radius)
{
    std::list<Creature*> creatures;
    center->GetCreatureListWithEntryInGrid(creatures, entry, radius);
    return creatures;
}

bool AnyAliveNear(Creature const* center, uint32 entry, float radius)
{
    std::list<Creature*> const creatures = CreaturesNear(center, entry, radius);
    return std::any_of(creatures.begin(), creatures.end(), [](Creature const* creature)
    {
        return creature->IsAlive();
    });
}
}

// 61348 - Lorewalker Cho
struct npc_msv_lorewalker_cho : public ScriptedAI
{
    npc_msv_lorewalker_cho(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript())
    {
        me->SetUnitFlag(UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
        me->RemoveNpcFlag(UNIT_NPC_FLAG_GOSSIP);
        me->SetReactState(REACT_PASSIVE);
        // He has to notice a victory far away from him; the kings wait for the end of his story.
        me->setActive(true);
    }

    void AttackStart(Unit* /*target*/) override { }

    void MoveInLineOfSight(Unit* /*who*/) override { }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void MovementInform(uint32 type, uint32 pointId) override
    {
        if (type == POINT_MOTION_TYPE && pointId == POINT_CHO && _walks)
            _arrived = true;
    }

    void sGossipSelect(Player* player, uint32 /*sender*/, uint32 /*action*/) override
    {
        CloseGossipMenuFor(player);
        if (ChoWay[_stop].Gate == CHO_WAITS_QUESTION && IsDone(DATA_GARAJAL))
            _asked = true;
    }

    void DoAction(int32 action) override
    {
        // The guards of a king are beaten.
        if (action == ACTION_KING_VANQUISHED)
            _kingDone = true;
    }

    void UpdateAI(uint32 diff) override
    {
        if (_walks)
        {
            _walkTimer += diff;
            if (_walkTimer > MINUTE * IN_MILLISECONDS)
                SetDown(_stop);
            else if (!_arrived)
                return;

            Arrive();
            return;
        }

        if (_timer > diff)
        {
            _timer -= diff;
            return;
        }

        _timer = 1 * IN_MILLISECONDS;
        if (!_instance || CatchUp())
            return;

        if (_stop < ChoLastStop && IsGateOpen())
            GoOn();
    }

private:
    bool IsDone(uint32 boss) const
    {
        return _instance && _instance->IsBossDone(boss);
    }

    // After a restart, or if the raid was faster than he: he is where the next thing happens.
    bool CatchUp()
    {
        std::size_t wanted = 0;
        if (IsDone(DATA_SPIRIT_KINGS) || _instance->GetData(DATA_KINGS_STORY) == DONE)
            wanted = ChoLastStop;
        else if (IsDone(DATA_GARAJAL))
            wanted = ChoGalleryStop;
        else if (IsDone(DATA_FENG))
            wanted = ChoFengStop;
        else if (IsDone(DATA_STONE_GUARD) && !_seenStoneGuard && ChoWay[_stop].Gate != CHO_WAITS_STONE_GUARD)
            wanted = ChoDoorStop;

        // He walks on by himself from the place where he waited for the boss.
        if (_stop >= wanted || (_stop + 1 == wanted && wanted != ChoGalleryStop && _spoke))
            return false;

        SetDown(wanted);
        Arrive();
        return true;
    }

    void SetDown(std::size_t stop)
    {
        _stop = stop;
        Position const& place = ChoWay[stop].Place;
        me->GetMotionMaster()->Clear();
        me->NearTeleportTo(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), place.GetOrientation());
    }

    void Arrive()
    {
        ChoStop const& stop = ChoWay[_stop];
        _walks = false;
        _arrived = false;
        _spoke = true;
        _kingDone = false;
        _botSeconds = 0;
        _timer = std::max<uint32>(500, uint32(stop.Pause.count()) * IN_MILLISECONDS);
        me->SetFacingTo(stop.Place.GetOrientation());
        if (stop.Talk != NoTalk)
            DCPandaria::SayIfText(me, uint8(stop.Talk));

        if (stop.Gate == CHO_WAITS_QUESTION)
            me->SetNpcFlag(UNIT_NPC_FLAG_GOSSIP);

        if (_stop == ChoStoryStop)
            TellKings(ACTION_STORY_START);
        else if (stop.Gate == CHO_WAITS_KING)
            TellKing(StoryKings[_stop - ChoFirstKingStop], ACTION_KING_ACTIVATE);
        else if (stop.Gate == CHO_STAYS && _instance->GetData(DATA_KINGS_STORY) != DONE)
            _instance->SetData(DATA_KINGS_STORY, DONE);
    }

    void GoOn()
    {
        if (ChoWay[_stop].Gate == CHO_WAITS_STONE_GUARD)
            _seenStoneGuard = true;

        me->RemoveNpcFlag(UNIT_NPC_FLAG_GOSSIP);
        ++_stop;
        _spoke = false;
        _asked = false;
        _arrived = false;
        _walkTimer = 0;
        Position const& place = ChoWay[_stop].Place;
        if (me->GetExactDist(&place) < 1.0f)
        {
            Arrive();
            return;
        }

        _walks = true;
        me->SetWalk(_stop > 1 && _stop <= 4);
        me->GetMotionMaster()->MovePoint(POINT_CHO, place);
    }

    bool IsGateOpen()
    {
        switch (ChoWay[_stop].Gate)
        {
            case CHO_GOES_ON:
                return true;
            case CHO_WAITS_PLAYER:
                return !DCPandariaMSV::GetFighters(me->GetMap(), *me, 30.0f).empty();
            case CHO_WAITS_STONE_GUARD:
                return IsDone(DATA_STONE_GUARD);
            case CHO_WAITS_FIRST_ROW:
                return IsDone(DATA_FENG) || !AnyAliveNear(me, NPC_CURSED_MOGU_SCULPTURE_2, 90.0f);
            case CHO_WAITS_SECOND_ROW:
                return IsDone(DATA_FENG) || !AnyAliveNear(me, NPC_CURSED_MOGU_SCULPTURE_1, 120.0f);
            case CHO_WAITS_FENG:
                return IsDone(DATA_FENG);
            case CHO_WAITS_GARAJAL:
                return IsDone(DATA_GARAJAL);
            case CHO_WAITS_QUESTION:
                return _asked || OnlyBotsWait();
            case CHO_WAITS_KING:
                return _kingDone;
            default:
                return false;
        }
    }

    // Asked every second.
    bool OnlyBotsWait()
    {
        bool const onlyBots = !DCPandariaMSV::GetFighters(me->GetMap(), *me, 60.0f).empty()
            && !DCPandariaMSV::HasHuman(me->GetMap(), *me, 150.0f);
        _botSeconds = onlyBots ? _botSeconds + 1 : 0;
        return _botSeconds >= 10;
    }

    void TellKing(uint32 entry, int32 action)
    {
        std::list<Creature*> const kings = CreaturesNear(me, entry, GalleryRadius);
        for (Creature* king : kings)
            DCPandariaMSV::SendAction(king, action);

        // Nobody there to fight: the story goes on.
        if (kings.empty() && action == ACTION_KING_ACTIVATE)
            _kingDone = true;
    }

    void TellKings(int32 action)
    {
        for (uint32 entry : StoryKings)
            TellKing(entry, action);
    }

    InstanceScript* _instance;
    std::size_t _stop = 0;
    uint32 _timer = 2 * IN_MILLISECONDS;
    uint32 _walkTimer = 0;
    uint32 _botSeconds = 0;
    bool _walks = false;
    bool _arrived = false;
    bool _spoke = false;
    bool _asked = false;
    bool _kingDone = false;
    bool _seenStoneGuard = false;
};

// 61421 - Zian, 61423 - Qiang, 61427 - Subetai, 61429 - Meng: images in the gallery, their guards do the fighting
struct npc_spirit_kings_story : public ScriptedAI
{
    npc_spirit_kings_story(Creature* creature) : ScriptedAI(creature)
    {
        DCPandariaMSV::MakeProp(me);
        me->SetVisible(false);
    }

    void AttackStart(Unit* /*target*/) override { }

    void MoveInLineOfSight(Unit* /*who*/) override { }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void DoAction(int32 action) override
    {
        if (action == ACTION_STORY_START)
        {
            me->SetVisible(true);
            DoCastSelf(SPELL_STONE_VISUAL, true);
        }
        else if (action == ACTION_KING_ACTIVATE)
        {
            _active = true;
            me->RemoveAurasDueToSpell(SPELL_STONE_VISUAL);
        }
        else
            return;

        for (Creature* guard : CreaturesNear(me, GuardsOf(me->GetEntry()), GalleryRadius))
        {
            // A second telling in the same week, after a restart of the server.
            if (!guard->IsAlive() && action == ACTION_STORY_START)
                guard->Respawn(true);

            DCPandariaMSV::SendAction(guard, action);
        }
    }

    void UpdateAI(uint32 diff) override
    {
        if (!_active)
            return;

        if (_timer > diff)
        {
            _timer -= diff;
            return;
        }

        _timer = 1 * IN_MILLISECONDS;
        if (AnyAliveNear(me, GuardsOf(me->GetEntry()), GalleryRadius))
            return;

        _active = false;
        me->SetVisible(false);
        if (InstanceScript* instance = me->GetInstanceScript())
            DCPandariaMSV::SendAction(instance->GetCreature(DATA_LOREWALKER_CHO), ACTION_KING_VANQUISHED);
    }

private:
    uint32 _timer = 7 * IN_MILLISECONDS;
    bool _active = false;
};

// 61250 - Sorcerer Mogu, 61341 - Mounted Mogu, 61345 - Mogu Archer, 61347 - Kingsguard
struct npc_spirit_kings_guardian : public VaultTrashAI
{
    npc_spirit_kings_guardian(Creature* creature) : VaultTrashAI(creature)
    {
        DCPandariaMSV::MakeProp(me);
        me->SetVisible(false);
        if (IsShooter())
            me->SetCombatMovement(false);
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_STORY_START)
        {
            // Again, because a respawn gives it the flags of its template back.
            DCPandariaMSV::MakeProp(me);
            me->SetVisible(true);
            DoCastSelf(SPELL_STONE_VISUAL, true);
        }
        else if (action == ACTION_KING_ACTIVATE)
            _wakeTimer = urand(3500, 6000);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _events.ScheduleEvent(EVENT_SPELL_1, me->GetEntry() == NPC_KINGSGUARD ? 7s : 3s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (_wakeTimer)
        {
            if (_wakeTimer > diff)
                _wakeTimer -= diff;
            else
            {
                _wakeTimer = 0;
                Wake();
            }

            return;
        }

        VaultTrashAI::UpdateAI(diff);
    }

private:
    bool IsShooter() const
    {
        return me->GetEntry() == NPC_SORCERER_MOGU || me->GetEntry() == NPC_MOGU_ARCHER;
    }

    void Wake()
    {
        me->RemoveAurasDueToSpell(SPELL_STONE_VISUAL);
        me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
        me->SetReactState(REACT_AGGRESSIVE);
        if (Player* player = me->SelectNearestPlayer(80.0f))
            AttackStart(player);
    }

    void ExecuteEvent(uint32 /*eventId*/) override
    {
        switch (me->GetEntry())
        {
            case NPC_SORCERER_MOGU:
                if (Unit* target = RandomPlayer(100.0f))
                    DoCast(target, SPELL_SHADOW_BLAST);
                _events.Repeat(5s);
                break;
            case NPC_MOGU_ARCHER:
                if (Unit* target = RandomPlayer(60.0f))
                    DoCast(target, SPELL_ARCHER_SHOOT);
                _events.Repeat(3s);
                break;
            case NPC_MOUNTED_MOGU:
                if (Unit* victim = me->GetVictim())
                    DCPandariaMSV::FaceNow(me, victim);
                DoCastVictim(SPELL_CRUSHING_ATTACK);
                _events.Repeat(5s);
                break;
            default:
                DoCastSelf(SPELL_KINGSGUARD_ENRAGE);
                _events.Repeat(7s, 14s);
                break;
        }
    }

    uint32 _wakeTimer = 0;
};

// 2360576 - Stone Quilen
struct npc_stone_quilen : public VaultTrashAI
{
    npc_stone_quilen(Creature* creature) : VaultTrashAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        me->CallForHelp(9.6f);
        _events.ScheduleEvent(EVENT_SPELL_1, 5s, 6s);
        _events.ScheduleEvent(EVENT_SPELL_2, 500ms, 5s);
        if (GetsFrenzied())
            _events.ScheduleEvent(EVENT_FRENZY, 10s);
    }

    void UpdateAI(uint32 diff) override
    {
        VaultTrashAI::UpdateAI(diff);
        BreakPetrified();
    }

private:
    // The place nearest to a mark, with 25 players the two nearest. The dead count too, so it is always the same one.
    bool GetsFrenzied() const
    {
        Creature* mark = me->FindNearestCreature(NPC_FRENZIED_STONE_QUILEN, 30.0f);
        if (!mark)
            return false;

        float const own = me->GetHomePosition().GetExactDist2d(mark);
        std::ptrdiff_t nearer = 0;
        for (Creature* quilen : CreaturesNear(mark, NPC_STONE_QUILEN, 40.0f))
            if (quilen != me && quilen->GetHomePosition().GetExactDist2d(mark) < own)
                ++nearer;

        return nearer < (me->GetMap()->Is25ManRaid() ? 2 : 1);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_SPELL_1:
                DoCastVictim(SPELL_SUNDERING_BITE);
                _events.Repeat(5s, 6s);
                break;
            case EVENT_SPELL_2:
                FixateRandom(3s, SPELL_QUILEN_ASSAULT);
                _events.Repeat(4s, 15s);
                break;
            case EVENT_CLEAR_FIXATE:
                me->GetThreatMgr().ClearFixate();
                break;
            case EVENT_FRENZY:
                DoCastSelf(SPELL_PROTECTIVE_FRENZY, true);
                DoCastSelf(SPELL_FORTIFY_STONE, true);
                _events.ScheduleEvent(EVENT_SPELL_3, 4s);
                break;
            case EVENT_SPELL_3:
                DoCastSelf(SPELL_SHATTERING_STONE);
                _events.Repeat(10s, 12s);
                break;
            default:
                break;
        }
    }
};

// 64183 - Enormous Stone Quilen
struct npc_enormous_stone_quilen : public VaultTrashAI
{
    npc_enormous_stone_quilen(Creature* creature) : VaultTrashAI(creature) { }

    void Reset() override
    {
        VaultTrashAI::Reset();
        _patrolTimer = 3 * IN_MILLISECONDS;
    }

    void JustReachedHome() override
    {
        _patrolTimer = 1 * IN_MILLISECONDS;
    }

    void MovementInform(uint32 type, uint32 pointId) override
    {
        if (type == POINT_MOTION_TYPE && pointId == POINT_PATROL && !me->IsInCombat())
            _patrolTimer = 500;
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _patrolTimer = 0;
        me->SetWalk(false);
        _events.ScheduleEvent(EVENT_SPELL_1, 3s, 5s);
        _events.ScheduleEvent(EVENT_PETRIFY, 2s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (_patrolTimer && !me->IsInCombat() && !me->IsInEvadeMode())
        {
            if (_patrolTimer > diff)
                _patrolTimer -= diff;
            else
            {
                _patrolTimer = 0;
                Patrol();
            }
        }

        VaultTrashAI::UpdateAI(diff);
        BreakPetrified();
    }

private:
    // Up and down the aisle between the two flights of stairs.
    void Patrol()
    {
        Position goal = me->GetHomePosition();
        goal.m_positionY = me->GetPositionY() > 1205.0f ? 1172.0f : 1238.0f;
        me->SetWalk(true);
        me->GetMotionMaster()->MovePoint(POINT_PATROL, goal);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        if (eventId == EVENT_PETRIFY)
        {
            for (Player* player : DCPandariaMSV::GetFighters(me->GetMap(), *me, 60.0f))
                Petrify(player);

            _events.Repeat(2s);
            return;
        }

        DoCastVictim(SPELL_MONSTROUS_BITE);
        _events.Repeat(6s, 8s);
    }

    // Five in a hundred every two seconds; it wears off twelve seconds after the last quilen.
    void Petrify(Player* player)
    {
        if (player->HasAura(SPELL_PETRIFIED_TO_THE_BONE))
            return;

        Aura* petrifying = player->GetAura(SPELL_PETRIFYING);
        if (petrifying)
            petrifying->ModStackAmount(5);
        else
        {
            petrifying = me->AddAura(SPELL_PETRIFYING, player);
            if (petrifying)
                petrifying->SetStackAmount(5);
        }

        if (petrifying && petrifying->GetStackAmount() >= 100)
            me->AddAura(SPELL_PETRIFIED_TO_THE_BONE, player);
    }

    uint32 _patrolTimer = 3 * IN_MILLISECONDS;
};

// 61989, 61334 - Cursed Mogu Sculpture
struct npc_cursed_mogu_sculture : public VaultTrashAI
{
    npc_cursed_mogu_sculture(Creature* creature) : VaultTrashAI(creature) { }

    void Reset() override
    {
        VaultTrashAI::Reset();
        _awake = false;
        DCPandariaMSV::MakeProp(me);
        me->AddAura(SPELL_STONE_VISUAL, me);
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_KING_ACTIVATE || _awake)
            return;

        _awake = true;
        me->RemoveAurasDueToSpell(SPELL_STONE_VISUAL);
        me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
        me->SetReactState(REACT_AGGRESSIVE);
        if (Player* player = me->SelectNearestPlayer(50.0f))
            AttackStart(player);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _events.ScheduleEvent(EVENT_SPELL_1, 2s, 12s);
        _events.ScheduleEvent(EVENT_SPELL_2, 2s, 3s);
        if (IsBronze())
            _events.ScheduleEvent(EVENT_SPELL_3, 9s);
        else
            _events.ScheduleEvent(EVENT_SPELL_4, 13s);
    }

    void JustDied(Unit* /*killer*/) override
    {
        if (IsBronze() || AnyAliveNear(me, me->GetEntry(), RoomOfFengRadius))
            return;

        if (InstanceScript* instance = me->GetInstanceScript())
            if (!instance->IsBossDone(DATA_FENG))
                DCPandaria::SayIfText(instance->GetCreature(DATA_FENG), TALK_FENG_RIPE);
    }

    void UpdateAI(uint32 diff) override
    {
        if (_awake)
        {
            VaultTrashAI::UpdateAI(diff);
            return;
        }

        if (_lookTimer > diff)
        {
            _lookTimer -= diff;
            return;
        }

        _lookTimer = 1 * IN_MILLISECONDS;
        if (me->IsInEvadeMode() || DCPandariaMSV::GetFighters(me->GetMap(), *me, 15.0f).empty())
            return;

        // The whole row comes alive.
        for (Creature* sculpture : CreaturesNear(me, me->GetEntry(), 30.0f))
            DCPandariaMSV::SendAction(sculpture, ACTION_KING_ACTIVATE);
    }

private:
    bool IsBronze() const
    {
        return me->GetEntry() == NPC_CURSED_MOGU_SCULPTURE_2;
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_SPELL_1:
                DoCastSelf(SPELL_SPIRIT_BOLT);
                _events.Repeat(8s, 23s);
                break;
            case EVENT_SPELL_2:
                DoCastVictim(SPELL_IMPALE);
                _events.Repeat(6s, 7s);
                break;
            case EVENT_SPELL_3:
                if (Unit* victim = me->GetVictim())
                    DCPandariaMSV::FaceNow(me, victim);
                DoCastVictim(SPELL_GROUND_SLAM);
                _events.Repeat(9s);
                break;
            case EVENT_SPELL_4:
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, [](Unit const* unit)
                    {
                        return unit->IsPlayer() && !unit->HasAura(SPELL_CURSE_OF_VITALITY);
                    }))
                    DoCast(target, SPELL_CURSE_OF_VITALITY);
                _events.Repeat(9s);
                break;
            default:
                break;
        }
    }

    uint32 _lookTimer = 2 * IN_MILLISECONDS;
    bool _awake = false;
};

// 62004 - Ghost Essence: floats ahead of the raid, to Feng
struct npc_mogu_ghost_essence : public ScriptedAI
{
    npc_mogu_ghost_essence(Creature* creature) : ScriptedAI(creature)
    {
        DCPandariaMSV::MakeProp(me);
        me->SetDisableGravity(true);
    }

    void AttackStart(Unit* /*target*/) override { }

    void MoveInLineOfSight(Unit* /*who*/) override { }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void MovementInform(uint32 type, uint32 pointId) override
    {
        if (type == POINT_MOTION_TYPE && pointId == POINT_GHOST && _step == 2)
            me->SetVisible(false);
    }

    void UpdateAI(uint32 diff) override
    {
        if (_step >= 2)
            return;

        if (_timer > diff)
        {
            _timer -= diff;
            return;
        }

        _timer = 2 * IN_MILLISECONDS;
        InstanceScript* instance = me->GetInstanceScript();
        if (instance && instance->IsBossDone(DATA_FENG))
        {
            _step = 2;
            me->SetVisible(false);
            return;
        }

        if (AnyAliveNear(me, _step ? NPC_CURSED_MOGU_SCULPTURE_1 : NPC_CURSED_MOGU_SCULPTURE_2, 150.0f))
            return;

        static Position const FirstRow = { 3989.27f, 1341.67f, 470.82f, 3.15f };
        static Position const Feng = { 4042.24f, 1342.09f, 470.52f, 3.19f };
        me->GetMotionMaster()->MovePoint(POINT_GHOST, _step ? Feng : FirstRow, FORCED_MOVEMENT_NONE, 0.0f, false);
        ++_step;
    }

private:
    uint32 _timer = 2 * IN_MILLISECONDS;
    uint32 _step = 0;
};

// 60375 - Zandalari Skullcharger
struct npc_zandalari_skullcharger : public VaultTrashAI
{
    npc_zandalari_skullcharger(Creature* creature) : VaultTrashAI(creature) { }

    void Reset() override
    {
        VaultTrashAI::Reset();
        _strikes = true;
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _events.ScheduleEvent(EVENT_SPELL_1, 5s, 6s);
    }

private:
    void ExecuteEvent(uint32 eventId) override
    {
        if (eventId == EVENT_CLEAR_FIXATE)
        {
            _strikes = true;
            me->GetThreatMgr().ClearFixate();
            return;
        }

        // It runs somebody down for ten seconds and tramples whoever is in its way.
        FixateRandom(11s);
        _strikes = false;
        DoCastSelf(SPELL_TROLL_RUSH);
        _events.Repeat(15s, 18s);
    }
};

// 60384 - Zandalari Pterror Wing: drops explosives until somebody attacks it, then comes down
struct npc_zandalari_pterror_wing : public ScriptedAI
{
    npc_zandalari_pterror_wing(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void Reset() override
    {
        _landed = false;
        _bombTimer = urand(1500, 4500);
        me->SetCanFly(true);
        me->SetDisableGravity(true);
        me->SetReactState(REACT_PASSIVE);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        Position ground = me->GetPosition();
        ground.m_positionZ = me->GetMapHeight(ground.GetPositionX(), ground.GetPositionY(), ground.GetPositionZ());
        if (ground.GetPositionZ() > INVALID_HEIGHT)
            me->GetMotionMaster()->MoveLand(POINT_LANDED, ground, 12.0f);
    }

    void MovementInform(uint32 type, uint32 pointId) override
    {
        if ((type != EFFECT_MOTION_TYPE && type != POINT_MOTION_TYPE) || pointId != POINT_LANDED)
            return;

        _landed = true;
        me->SetCanFly(false);
        me->SetDisableGravity(false);
        me->SetReactState(REACT_AGGRESSIVE);
        if (Player* player = me->SelectNearestPlayer(45.0f))
            AttackStart(player);
    }

    void JustDied(Unit* /*killer*/) override
    {
        Position place = me->GetPosition();
        place.m_positionZ = me->GetMapHeight(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ());
        if (place.GetPositionZ() <= INVALID_HEIGHT)
            place = me->GetPosition();

        if (Creature* rider = me->SummonCreature(NPC_ZANDALARI_TERROR_RIDER, place, TEMPSUMMON_CORPSE_TIMED_DESPAWN,
            2 * MINUTE * IN_MILLISECONDS))
            if (Player* player = rider->SelectNearestPlayer(45.0f))
                rider->AI()->AttackStart(player);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!_landed)
        {
            if (_bombTimer > diff)
                _bombTimer -= diff;
            else
            {
                _bombTimer = urand(5000, 9500);
                DropBomb();
            }
        }

        if (UpdateVictim() && _landed)
            DoMeleeAttackIfReady();
    }

private:
    void DropBomb()
    {
        std::vector<Player*> players = DCPandariaMSV::GetFighters(me->GetMap(), *me, 40.0f);
        if (players.empty() || CreaturesNear(me, NPC_TROLL_EXPLOSIVES, 40.0f).size() > 12)
            return;

        Player* target = Acore::Containers::SelectRandomContainerElement(players);
        if (Creature* bomb = me->SummonCreature(NPC_TROLL_EXPLOSIVES, *target, TEMPSUMMON_TIMED_DESPAWN,
            10 * IN_MILLISECONDS))
            DCPandariaMSV::SendAction(bomb, ACTION_DETONATE);
    }

    uint32 _bombTimer = 3 * IN_MILLISECONDS;
    bool _landed = false;
};

// 60386 - Zandalari Terror Rider
struct npc_zandalari_terror_rider : public VaultTrashAI
{
    npc_zandalari_terror_rider(Creature* creature) : VaultTrashAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _events.ScheduleEvent(EVENT_SPELL_1, 7s);
        _events.ScheduleEvent(EVENT_SPELL_2, 8s);
        _events.ScheduleEvent(EVENT_SPELL_3, 4s, 11s);
    }

private:
    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_SPELL_1:
                DoCastVictim(SPELL_DEVASTATE);
                _events.Repeat(7s);
                break;
            case EVENT_SPELL_2:
                DoCastVictim(SPELL_SUNDER_ARMOR);
                _events.Repeat(8s, 16s);
                break;
            case EVENT_SPELL_3:
                DoCastVictim(SPELL_SHIELD_SLAM);
                _events.Repeat(6s);
                break;
            default:
                break;
        }
    }
};

// 60402 - Zandalari Fire-Dancer
struct npc_zandalari_fire_dancer : public VaultTrashAI
{
    npc_zandalari_fire_dancer(Creature* creature) : VaultTrashAI(creature)
    {
        _strikes = false;
    }

    void AttackStart(Unit* target) override
    {
        AttackStartCaster(target, 25.0f);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _events.ScheduleEvent(EVENT_SPELL_1, 5s, 9s);
        _events.ScheduleEvent(EVENT_SPELL_2, 12s, 17s);
        _events.ScheduleEvent(EVENT_SPELL_3, 12s, 18s);
        _events.ScheduleEvent(EVENT_SPELL_4, 1s);
    }

private:
    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_SPELL_1:
                if (Unit* target = RandomPlayer(35.0f))
                    DoCast(target, SPELL_PYROBLAST);
                _events.Repeat(8s, 14s);
                break;
            case EVENT_SPELL_2:
                DoCastSelf(SPELL_BLAZING_SPEED);
                _events.Repeat(41s, 47s);
                break;
            case EVENT_SPELL_3:
                DoCastSelf(SPELL_DETONATE);
                _events.Repeat(12s, 18s);
                break;
            case EVENT_SPELL_4:
                DoCastVictim(SPELL_FIREBOLT);
                _events.Repeat(3s);
                break;
            default:
                break;
        }
    }
};

// 60381 - Zandalari Infiltrator
struct npc_zandalari_infiltrator : public VaultTrashAI
{
    npc_zandalari_infiltrator(Creature* creature) : VaultTrashAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _events.ScheduleEvent(EVENT_SPELL_1, 4s, 8s);
    }

private:
    void ExecuteEvent(uint32 /*eventId*/) override
    {
        DoCastSelf(SPELL_SMOKE_BOMB);
        _events.Repeat(24s, 28s);
    }
};

// 60644 - Troll Explosives: goes off five seconds after it is lit, in eight directions
struct npc_msv_explosives : public ScriptedAI
{
    npc_msv_explosives(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetControlled(true, UNIT_STATE_ROOT);
    }

    void AttackStart(Unit* /*target*/) override { }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void DoAction(int32 action) override
    {
        if (action != ACTION_DETONATE || _fuse)
            return;

        _fuse = 5 * IN_MILLISECONDS;
        DoCastSelf(SPELL_LANDING_MARK, true);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!_fuse)
            return;

        if (_fuse > diff)
        {
            _fuse -= diff;
            return;
        }

        _fuse = 0;
        for (uint32 direction = 0; direction < NPC_FLAME_COUNT; ++direction)
            me->SummonCreature(NPC_FLAME_FIRST + direction, *me, TEMPSUMMON_TIMED_DESPAWN, 8 * IN_MILLISECONDS);

        me->DespawnOrUnsummon(1ms);
    }

private:
    uint32 _fuse = 0;
};

// 60388 to 60395 - Troll Explosives: the flames that run from the blast
struct npc_troll_explosives : public ScriptedAI
{
    npc_troll_explosives(Creature* creature) : ScriptedAI(creature)
    {
        DCPandariaMSV::MakeProp(me);
    }

    void AttackStart(Unit* /*target*/) override { }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        float const angle = float(me->GetEntry() - NPC_FLAME_FIRST) * float(M_PI) / 4.0f;
        DoCastSelf(SPELL_FLAME_PATCH, true);
        me->GetMotionMaster()->MovePoint(POINT_FLAME_END, me->GetFirstCollisionPosition(40.0f, angle -
            me->GetOrientation()));
    }

    void MovementInform(uint32 type, uint32 pointId) override
    {
        if (type == POINT_MOTION_TYPE && pointId == POINT_FLAME_END)
            me->DespawnOrUnsummon(1ms);
    }

    void UpdateAI(uint32 diff) override
    {
        if (_timer > diff)
        {
            _timer -= diff;
            return;
        }

        _timer = 500;
        for (Player* player : DCPandariaMSV::GetFighters(me->GetMap(), *me, 3.0f))
        {
            // Each flame burns a player once.
            if (std::find(_burnt.begin(), _burnt.end(), player->GetGUID()) != _burnt.end())
                continue;

            _burnt.push_back(player->GetGUID());
            DCPandariaMSV::StrikeWith(me, player, SPELL_EXPLOSION_DAMAGE,
                DCPandariaMSV::IsBot(player) ? 0.3f : 1.0f, EFFECT_1);
        }
    }

private:
    std::vector<ObjectGuid> _burnt;
    uint32 _timer = 250;
};

// 64063 - Mogu'shan Arcanist
struct npc_mogushan_arcanist : public VaultTrashAI
{
    npc_mogushan_arcanist(Creature* creature) : VaultTrashAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _events.ScheduleEvent(EVENT_SPELL_1, 5s, 12s);
    }

private:
    void ExecuteEvent(uint32 /*eventId*/) override
    {
        DoCastSelf(SPELL_RAW_ENERGY);
        _events.Repeat(5s, 12s);
    }
};

// 64061, 64947 - Mogu'shan Warden
struct npc_mogu_warden : public VaultTrashAI
{
    npc_mogu_warden(Creature* creature) : VaultTrashAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _events.ScheduleEvent(EVENT_SPELL_1, 5s, 12s);
        _events.ScheduleEvent(EVENT_SPELL_2, 15s, 20s);
        _events.ScheduleEvent(EVENT_SPELL_3, 22s, 28s);
    }

private:
    void ExecuteEvent(uint32 eventId) override
    {
        if (eventId == EVENT_SPELL_1)
        {
            if (Unit* victim = me->GetVictim())
                DCPandariaMSV::FaceNow(me, victim);

            DoCastSelf(SPELL_FORCEFUL_SWING);
        }
        else
            DoCastSelf(eventId == EVENT_SPELL_2 ? SPELL_TOUCH_OF_NALAKSHA : SPELL_WARDENS_FURY);

        _events.Repeat(30s);
    }
};

// 64068 - Mogu'shan Engine Keeper
struct npc_mogu_engine_keeper : public VaultTrashAI
{
    npc_mogu_engine_keeper(Creature* creature) : VaultTrashAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _events.ScheduleEvent(EVENT_SPELL_1, 5s, 12s);
    }

private:
    void ExecuteEvent(uint32 /*eventId*/) override
    {
        if (Creature* worst = FindMostHurt())
            DoCast(worst, SPELL_ENHANCED_RECONSTRUCTION);

        _events.Repeat(30s);
    }

    Creature* FindMostHurt() const
    {
        std::list<Creature*> friends;
        me->GetCreatureListWithEntryInGrid(friends, { NPC_MOGUSHAN_ARCANIST, NPC_MOGUSHAN_WARDEN,
            NPC_MOGUSHAN_WARDEN_2 }, 60.0f);
        Creature* worst = nullptr;
        for (Creature* creature : friends)
            if (creature->IsAlive() && creature->GetHealthPct() < (worst ? worst->GetHealthPct() : 95.0f))
                worst = creature;

        return worst;
    }
};

// 61131 - Mogu'shan Secret-Keeper
struct npc_mogu_secret_keeper : public VaultTrashAI
{
    npc_mogu_secret_keeper(Creature* creature) : VaultTrashAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _events.ScheduleEvent(EVENT_SPELL_1, 5s, 12s);
        _events.ScheduleEvent(EVENT_SPELL_2, 15s, 20s);
    }

private:
    void ExecuteEvent(uint32 eventId) override
    {
        if (eventId == EVENT_SPELL_1)
        {
            DoCastSelf(SPELL_FLESH_TO_STONE);
            _events.Repeat(8s);
        }
        else
        {
            DoCastVictim(SPELL_STONE_BLOCK);
            _events.Repeat(15s, 20s);
        }
    }
};

// 61139 - Shan-xi Watershaper
struct npc_shan_xi_watershaper : public VaultTrashAI
{
    npc_shan_xi_watershaper(Creature* creature) : VaultTrashAI(creature) { }

    void Reset() override
    {
        VaultTrashAI::Reset();
        _channelTimer = 1 * IN_MILLISECONDS;
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _channelTimer = 0;
        me->InterruptNonMeleeSpells(false);
        me->RemoveAurasDueToSpell(SPELL_FROST_CHANNELING);
        _events.ScheduleEvent(EVENT_SPELL_1, 7s, 15s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (_channelTimer && !me->IsInCombat() && !me->IsInEvadeMode())
        {
            if (_channelTimer > diff)
                _channelTimer -= diff;
            else
            {
                _channelTimer = 0;
                DoCastSelf(SPELL_FROST_CHANNELING);
            }
        }

        VaultTrashAI::UpdateAI(diff);
    }

private:
    void ExecuteEvent(uint32 /*eventId*/) override
    {
        // It pays for the healing of the others with its own life, so it stops before the end.
        if (me->HealthAbovePct(40))
            DoCastSelf(SPELL_LIFESTREAM);

        _events.Repeat(7s, 15s);
    }

    uint32 _channelTimer = 1 * IN_MILLISECONDS;
};

// 117241 - Detonate: lights the nearest Troll Explosives
class spell_mvault_detonate : public SpellScript
{
    PrepareSpellScript(spell_mvault_detonate);

    void KeepNearest(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject const* target) { return target->GetEntry() != NPC_TROLL_EXPLOSIVES; });
        if (targets.size() < 2)
            return;

        Unit* caster = GetCaster();
        WorldObject* nearest = *std::min_element(targets.begin(), targets.end(),
            [caster](WorldObject const* left, WorldObject const* right)
            {
                return caster->GetExactDist2d(left) < caster->GetExactDist2d(right);
            });
        targets.clear();
        targets.push_back(nearest);
    }

    void Light()
    {
        DCPandariaMSV::SendAction(GetHitCreature(), ACTION_DETONATE);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_mvault_detonate::KeepNearest, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENTRY);
        OnHit += SpellHitFn(spell_mvault_detonate::Light);
    }
};

void AddSC_mogushan_vaults_dc()
{
    RegisterMSVCreatureAI(npc_msv_lorewalker_cho);
    RegisterMSVCreatureAI(npc_spirit_kings_story);
    RegisterMSVCreatureAI(npc_spirit_kings_guardian);
    RegisterMSVCreatureAI(npc_stone_quilen);
    RegisterMSVCreatureAI(npc_enormous_stone_quilen);
    RegisterMSVCreatureAI(npc_cursed_mogu_sculture);
    RegisterMSVCreatureAI(npc_mogu_ghost_essence);
    RegisterMSVCreatureAI(npc_zandalari_skullcharger);
    RegisterMSVCreatureAI(npc_zandalari_pterror_wing);
    RegisterMSVCreatureAI(npc_zandalari_terror_rider);
    RegisterMSVCreatureAI(npc_zandalari_fire_dancer);
    RegisterMSVCreatureAI(npc_zandalari_infiltrator);
    RegisterMSVCreatureAI(npc_msv_explosives);
    RegisterMSVCreatureAI(npc_troll_explosives);
    RegisterMSVCreatureAI(npc_mogushan_arcanist);
    RegisterMSVCreatureAI(npc_mogu_warden);
    RegisterMSVCreatureAI(npc_mogu_engine_keeper);
    RegisterMSVCreatureAI(npc_mogu_secret_keeper);
    RegisterMSVCreatureAI(npc_shan_xi_watershaper);
    RegisterSpellScript(spell_mvault_detonate);
}
