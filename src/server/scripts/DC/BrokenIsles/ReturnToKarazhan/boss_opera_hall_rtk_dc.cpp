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
 * Return to Karazhan: the Opera Hall with its three plays (map 1651).
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/ReturnToKarazhan/boss_opera_hall.cpp).
 *
 *   npc_barnes_rtk                           creature 114339
 *   npc_opera_monkey_king_rtk                creature 115022
 *   npc_opera_wash_away_rtk                  creature 114471
 *   boss_galindre_rtk                        creature 114251
 *   boss_elfyra_rtk                          creature 114284
 *   boss_toe_knee_rtk                        creature 114261
 *   boss_mrrgria_rtk                         creature 114260
 *   npc_opera_westfall_extra_rtk             creature 114265, 114266
 *   boss_coggleston_rtk                      creature 114328
 *   boss_luminore_rtk                        creature 114329
 *   boss_babblet_rtk                         creature 114330
 *   boss_mrs_cauldrons_rtk                   creature 114522
 *
 * DC deltas vs the source:
 *   * Barnes leads the play: he owns every actor and every extra, starts and clears the stage and closes the encounter.
 *     In the source each actor was a boss of the same encounter, so the first death could end it.
 *   * A person starts the play by talking to Barnes. A group of bots starts it by coming near him.
 *   * After a wipe the play goes on without the announcements.
 *   * Galindre and Elfyra share their damage, not an aura (229009 splits it in the newer client).
 *   * Magic Magnificent comes after 30 instead of 48 seconds. It cannot be jumped over with the vortex of Defy Gravity,
 *     which is an area trigger; Defy Gravity hits and throws up two players at once instead.
 *   * Mrrgria can be killed at once instead of giving up until Toe Knee is dead. The play ends when both are dead.
 *   * Thunder Ritual hits each player once. In Legion a group that stands together takes it five times.
 *   * Wash Away: three waves cross the stage, each hits a player once.
 *   * Eminence heals the remaining servants by 25 %, not fully.
 *   * Flame Gale and Burning Blaze patches go when the next ones come: they would lie under five bots for a minute.
 *
 * What a bot has to do: fight on; leave the flames; interrupt Heat Wave; dispel Burning Leg Sweep and Dinner Bell.
 */

#include "GossipDef.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "return_to_karazhan_dc.h"

using namespace ReturnToKarazhan;

namespace
{
enum OperaTexts
{
    // Barnes
    SAY_START                       = 0,
    SAY_WIKKET                      = 1,
    SAY_WESTFALL_FIRST              = 2,
    SAY_BEAST_FIRST                 = 6,

    SAY_GALINDRE_AGGRO              = 0,
    SAY_MAGNIFICENT                 = 1,
    EMOTE_MAGNIFICENT               = 2,
    SAY_GALINDRE_DEATH              = 3,

    SAY_ELFYRA_AGGRO                = 0,
    SAY_ELFYRA_GRAVITY              = 1,
    SAY_ELFYRA_ASSISTANTS           = 2,
    SAY_ELFYRA_DEATH                = 3,

    SAY_TOE_KNEE_AGGRO              = 0,
    SAY_TOE_KNEE_TIME_OUT           = 1,
    SAY_TOE_KNEE_RETURN             = 2,
    SAY_TOE_KNEE_GALE               = 3,
    SAY_TOE_KNEE_DEATH              = 4,

    SAY_MRRGRIA_AGGRO               = 0,
    SAY_MRRGRIA_DEATH               = 2,

    SAY_COGGLESTON_AGGRO            = 0,
    SAY_COGGLESTON_FORKS            = 1,
    SAY_COGGLESTON_DEATH            = 2,
    SAY_LUMINORE_HEAT_WAVE          = 0,
    SAY_LUMINORE_DEATH              = 1,
    SAY_BABBLET_FIXATE              = 0,
    SAY_BABBLET_DEATH               = 1,
    SAY_CAULDRONS_LEFTOVERS         = 0,
    SAY_CAULDRONS_DEATH             = 1
};

enum OperaSpells
{
    // Wikket
    SPELL_FLASHY_BOLT               = 227341,
    SPELL_WONDROUS_RADIANCE         = 227410,
    SPELL_MAGIC_MAGNIFICENT         = 227776,
    SPELL_MAGIC_MAGNIFICENT_IMMUNE  = 227346,
    SPELL_DREARY_BOLT               = 227543,
    SPELL_DEFY_GRAVITY              = 227447,
    SPELL_DEFY_GRAVITY_HIT          = 227405,

    // Westfall Story
    SPELL_BURNING_LEG_SWEEP         = 227568,
    SPELL_DASHING_FLAME_GALE        = 227449,
    SPELL_FLAME_GALE                = 227471,
    SPELL_THUNDER_RITUAL            = 227777,
    SPELL_THUNDER_RITUAL_DAMAGE     = 227780,
    SPELL_WASH_AWAY                 = 227783,
    SPELL_WASH_AWAY_DAMAGE          = 227799,
    SPELL_POISONOUS_SHANK           = 227325,
    SPELL_BUBBLE_BLAST              = 227420,
    SPELL_BUBBLE_BLAST_DAMAGE       = 227434,

    // Beautiful Beast
    SPELL_SPECTRAL_SERVICE          = 232156,
    SPELL_EMINENCE                  = 228729,
    SPELL_DENT_ARMOR                = 227985,
    SPELL_DINNER_BELL               = 227987,
    SPELL_CANDLE_HAT                = 227497,
    SPELL_BURNING_BLAZE             = 228193,
    SPELL_BURNING_BLAZE_GROUND      = 228197,
    SPELL_HEAT_WAVE                 = 228025,
    SPELL_MAID_ATTIRE               = 227505,
    SPELL_SEVERE_DUSTING_FIXATE     = 228221,
    SPELL_SEVERE_DUSTING            = 228215,
    SPELL_CAULDRON_DRESSING         = 227898,
    SPELL_SOUP_SPRAY                = 228011,
    SPELL_DRENCHED                  = 228013,
    SPELL_LEFTOVERS                 = 228019
};

enum OperaMisc
{
    ACTION_TOE_KNEE_RETURNS         = 10,
    ACTION_MRRGRIA_ENTERS           = 11,
    ACTION_SERVANT_DEAD             = 12,

    EMINENCE_HEAL_PCT               = 25,
    DEFY_GRAVITY_THROW              = 100,          // tenths of a yard a second
    WASH_AWAY_HIT                   = 15000,
    FACTION_ACTOR                   = 14,
    UNIT_FLAGS_OFF_STAGE            = UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC,

    GOSSIP_ACTION_START             = GOSSIP_ACTION_INFO_DEF + 1
};

float constexpr HallRadius = 90.0f;                 // from the stage to the last row

Position const BarnesAside      = { -10863.1f, -1782.65f, 90.46f, 1.48f };
Position const MonkeyKingPos    = { -10894.74f, -1778.19f, 90.47f, 4.62f };

Position const GalindrePos      = { -10888.5f, -1761.89f, 90.47f, 4.56f };
Position const ElfyraPos        = { -10898.4f, -1758.5f, 90.48f, 4.58f };

Position const MrrgriaPos       = { -10879.0f, -1756.53f, 90.55f, 2.92f };
Position const ToeKneePos       = { -10905.0f, -1755.24f, 90.55f, 0.0f };
Position const RuffianPos[]     =
{
    { -10908.7f, -1760.70f, 90.56f, 0.35f }, { -10909.4f, -1756.20f, 90.56f, 6.18f },
    { -10907.4f, -1752.71f, 90.55f, 5.88f }
};
Position const TidespeakerPos[] =
{
    { -10874.1f, -1756.75f, 90.56f, 2.71f }, { -10872.5f, -1759.25f, 90.56f, 2.68f },
    { -10874.5f, -1753.44f, 90.56f, 3.55f }
};

// Left and right end of each lane a wave may take.
Position const WavePos[][2] =
{
    { { -10913.78f, -1746.0f, 90.55f, 6.1f }, { -10871.0f, -1751.13f, 90.56f, 3.0f } },
    { { -10913.13f, -1756.79f, 90.56f, 6.1f }, { -10870.98f, -1758.55f, 90.56f, 3.0f } },
    { { -10916.40f, -1763.52f, 90.56f, 6.1f }, { -10870.82f, -1766.00f, 90.56f, 3.0f } },
    { { -10916.08f, -1771.52f, 90.56f, 6.1f }, { -10870.89f, -1773.27f, 90.56f, 3.0f } }
};

Position const CogglestonPos    = { -10883.4f, -1752.55f, 90.55f, 3.74f };
Position const LuminorePos      = { -10888.2f, -1751.59f, 90.55f, 3.62f };
Position const BabbletPos       = { -10892.2f, -1751.0f, 90.55f, 3.74f };
Position const CauldronsPos     = { -10884.7f, -1757.01f, 90.56f, 3.74f };
Position const BellaPos         = { -10903.3f, -1752.55f, 90.55f, 3.60f };
Position const BrutePos         = { -10906.3f, -1754.22f, 90.55f, 0.55f };

Position const CagePos[] =
{
    { -10874.0f, -1757.86f, 90.56f, 3.23f }, { -10872.5f, -1751.04f, 90.56f, 3.90f },
    { -10896.3f, -1745.27f, 90.55f, 4.55f }, { -10905.9f, -1743.38f, 90.55f, 5.06f },
    { -10880.5f, -1747.40f, 90.55f, 3.90f }
};
}

struct npc_barnes_rtk : public ScriptedAI
{
    enum class Play : uint8
    {
        Waiting,                                    // for a talk, or for a group of bots
        Announced,                                  // he and the Monkey King speak
        Running,
        Over
    };

    npc_barnes_rtk(Creature* creature) : ScriptedAI(creature),
        _instance(creature->GetInstanceScript()), _summons(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void InitializeAI() override
    {
        if (_instance && _instance->GetBossState(DATA_OPERA_HALL) == DONE)
        {
            _play = Play::Over;
            StepAside();
            return;
        }

        ScheduleTimedEvent(2s, [this]
        {
            Watch();
        }, 2s);
    }

    void sGossipHello(Player* player) override
    {
        ClearGossipMenuFor(player);
        if (_play == Play::Waiting)
            AddGossipItemFor(player, GOSSIP_ICON_CHAT, "We are ready. Let the show begin!", GOSSIP_SENDER_MAIN,
                GOSSIP_ACTION_START);
        SendGossipMenuFor(player, player->GetGossipTextId(me), me->GetGUID());
    }

    void sGossipSelect(Player* player, uint32 /*sender*/, uint32 /*action*/) override
    {
        CloseGossipMenuFor(player);
        if (_play == Play::Waiting)
            Announce();
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_OPERA_RESET && _play == Play::Running)
            scheduler.Schedule(100ms, [this](TaskContext /*context*/)
            {
                ClearStage();
            });
    }

    void JustSummoned(Creature* summon) override
    {
        _summons.Summon(summon);
    }

    void SummonedCreatureDespawn(Creature* summon) override
    {
        _summons.Despawn(summon);
    }

    void SummonedCreatureDies(Creature* summon, Unit* killer) override
    {
        if (_play != Play::Running)
            return;

        switch (summon->GetEntry())
        {
            case NPC_GALINDRE:
            case NPC_ELFYRA:
                // They die together.
                if (Creature* other = GetActor(summon->GetEntry() == NPC_GALINDRE ? NPC_ELFYRA : NPC_GALINDRE))
                    Unit::Kill(killer ? killer : me, other);
                Finish(summon);
                break;
            case NPC_TOE_KNEE:
                if (!GetActor(NPC_MRRGRIA))
                    Finish(summon);
                break;
            case NPC_MRRGRIA:
                if (!GetActor(NPC_TOE_KNEE))
                    Finish(summon);
                else
                    SendAction(GetActor(NPC_TOE_KNEE), ACTION_TOE_KNEE_RETURNS);
                break;
            case NPC_LUMINORE:
            case NPC_BABBLET:
            case NPC_CAULDRONS:
                for (uint32 entry : { NPC_COGGLESTON, NPC_LUMINORE, NPC_BABBLET, NPC_CAULDRONS })
                    if (Creature* servant = GetActor(entry))
                        servant->CastCustomSpell(SPELL_EMINENCE, SPELLVALUE_BASE_POINT0, EMINENCE_HEAL_PCT, servant,
                            true);
                SendAction(GetActor(NPC_COGGLESTON), ACTION_SERVANT_DEAD);
                break;
            case NPC_COGGLESTON:
                if (Creature* brute = GetActor(NPC_BRUTE))
                    brute->UpdateEntry(NPC_ADEM);
                Finish(summon);
                break;
            default:
                break;
        }
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }

private:
    uint32 Scene() const
    {
        return _instance ? _instance->GetData(DATA_OPERA_SCENE) : uint32(OPERA_WIKKET);
    }

    Creature* GetActor(uint32 entry)
    {
        for (ObjectGuid const& guid : _summons)
            if (Creature* summon = ObjectAccessor::GetCreature(*me, guid))
                if (summon->GetEntry() == entry && summon->IsAlive())
                    return summon;
        return nullptr;
    }

    // Every two seconds: bots start the play themselves, and an empty hall ends it.
    void Watch()
    {
        if (_play == Play::Waiting && !HasHuman(me->GetMap()) && !IsWipe(me->GetMap(), me->GetPosition(), 20.0f))
            Announce();
        else if (_play == Play::Running && IsWipe(me->GetMap(), StageCenter, HallRadius))
            ClearStage();
    }

    void Announce()
    {
        _play = Play::Announced;
        me->RemoveNpcFlag(UNIT_NPC_FLAG_GOSSIP);
        Talk(SAY_START);
        if (_announced)
        {
            Schedule(5s);
            return;
        }

        _announced = true;
        switch (Scene())
        {
            case OPERA_WIKKET:
                scheduler.Schedule(5s, [this](TaskContext /*context*/)
                {
                    Talk(SAY_WIKKET);
                    me->SummonCreature(NPC_MONKEY_KING, MonkeyKingPos, TEMPSUMMON_TIMED_DESPAWN, 36 * IN_MILLISECONDS);
                });
                Schedule(38s);
                break;
            case OPERA_WESTFALL_STORY:
                Lines(SAY_WESTFALL_FIRST, 7s);
                Schedule(33s);
                break;
            default:
                Lines(SAY_BEAST_FIRST, 9s);
                Schedule(41s);
                break;
        }
    }

    void Lines(uint8 first, Seconds pace)
    {
        for (uint8 i = 0; i < 4; ++i)
            scheduler.Schedule(5s + i * pace, [this, line = uint8(first + i)](TaskContext /*context*/)
            {
                Talk(line);
            });
    }

    void Schedule(Seconds time)
    {
        scheduler.Schedule(time, [this](TaskContext context)
        {
            // Nobody left to play for: wait until somebody is back in the hall.
            if (IsWipe(me->GetMap(), StageCenter, HallRadius))
            {
                context.Repeat(3s);
                return;
            }
            Raise();
        });
    }

    void Raise()
    {
        _play = Play::Running;
        StepAside();
        if (_instance)
            _instance->SetBossState(DATA_OPERA_HALL, IN_PROGRESS);

        switch (Scene())
        {
            case OPERA_WIKKET:
                for (Position const& cage : CagePos)
                {
                    me->SummonCreature(NPC_CAGED_ASSISTANT, cage);
                    me->SummonCreature(NPC_HOZEN_CAGE, cage);
                }
                me->SummonCreature(NPC_GALINDRE, GalindrePos);
                me->SummonCreature(NPC_ELFYRA, ElfyraPos);
                Begin({ NPC_GALINDRE, NPC_ELFYRA });
                break;
            case OPERA_WESTFALL_STORY:
                me->SummonCreature(NPC_MRRGRIA, MrrgriaPos);
                me->SummonCreature(NPC_TOE_KNEE, ToeKneePos);
                for (Position const& position : RuffianPos)
                    me->SummonCreature(NPC_GANG_RUFFIAN, position, TEMPSUMMON_CORPSE_TIMED_DESPAWN,
                        5 * IN_MILLISECONDS);
                for (Position const& position : TidespeakerPos)
                    me->SummonCreature(NPC_SHORELINE_TIDESPEAKER, position, TEMPSUMMON_CORPSE_TIMED_DESPAWN,
                        5 * IN_MILLISECONDS);
                Begin({ NPC_TOE_KNEE, NPC_GANG_RUFFIAN });
                break;
            default:
                me->SummonCreature(NPC_BELLA, BellaPos);
                me->SummonCreature(NPC_BRUTE, BrutePos);
                me->SummonCreature(NPC_COGGLESTON, CogglestonPos);
                me->SummonCreature(NPC_LUMINORE, LuminorePos);
                me->SummonCreature(NPC_BABBLET, BabbletPos);
                me->SummonCreature(NPC_CAULDRONS, CauldronsPos);
                Begin({ NPC_COGGLESTON, NPC_LUMINORE, NPC_BABBLET, NPC_CAULDRONS });
                break;
        }
    }

    // The curtain needs a moment, then the fight starts.
    void Begin(std::vector<uint32> const& entries)
    {
        scheduler.Schedule(4s, [this, entries](TaskContext /*context*/)
        {
            if (_play == Play::Running)
                for (uint32 entry : entries)
                    _summons.DoAction(ACTION_OPERA_BEGIN, [this, entry](ObjectGuid const& guid)
                    {
                        Creature* summon = ObjectAccessor::GetCreature(*me, guid);
                        return summon && summon->GetEntry() == entry;
                    });
        });
    }

    void ClearStage()
    {
        if (_play != Play::Running)
            return;

        _summons.DespawnAll();
        _play = Play::Waiting;
        if (_instance)
        {
            _instance->SetBossState(DATA_OPERA_HALL, NOT_STARTED);
            for (uint32 spellId : { SPELL_BURNING_LEG_SWEEP, SPELL_THUNDER_RITUAL, SPELL_DENT_ARMOR })
                _instance->DoRemoveAurasDueToSpellOnPlayers(spellId);
        }
        Position const& home = me->GetHomePosition();
        me->NearTeleportTo(home.GetPositionX(), home.GetPositionY(), home.GetPositionZ(), home.GetOrientation());
        me->SetNpcFlag(UNIT_NPC_FLAG_GOSSIP);
    }

    void Finish(Creature* last)
    {
        if (_play != Play::Running)
            return;

        _play = Play::Over;
        scheduler.CancelAll();

        // The dead stay for their loot, everybody else leaves the stage.
        for (ObjectGuid const& guid : std::vector<ObjectGuid>(_summons.begin(), _summons.end()))
            if (Creature* summon = ObjectAccessor::GetCreature(*me, guid))
                if (summon->IsAlive() && summon->GetEntry() != NPC_BELLA && summon->GetEntry() != NPC_ADEM)
                    summon->DespawnOrUnsummon(1s);

        if (_instance)
        {
            _instance->SetBossState(DATA_OPERA_HALL, DONE);
            _instance->SetData(DATA_OPERA_WIN, last->GetEntry());
        }
    }

    void StepAside()
    {
        me->RemoveNpcFlag(UNIT_NPC_FLAG_GOSSIP);
        me->NearTeleportTo(BarnesAside.GetPositionX(), BarnesAside.GetPositionY(), BarnesAside.GetPositionZ(),
            BarnesAside.GetOrientation());
    }

    InstanceScript* const _instance;
    SummonList _summons;
    Play _play = Play::Waiting;
    bool _announced = false;
};

struct npc_opera_monkey_king_rtk : public ScriptedAI
{
    npc_opera_monkey_king_rtk(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        for (uint8 i = 0; i < 5; ++i)
            scheduler.Schedule(2s + i * 6s, [this, i](TaskContext /*context*/)
            {
                Talk(i);
            });
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }
};

// An actor waits on the stage until Barnes lets the fight begin. He never evades on his own: Barnes clears the stage.
struct OperaActorAI : public ScriptedAI
{
    OperaActorAI(Creature* creature) : ScriptedAI(creature)
    {
        scheduler.SetValidator([this]
        {
            return !me->IsActionPreventedByCasting();
        });
        Rest();
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_OPERA_BEGIN && !_fighting)
            Fight();
    }

    void EnterEvadeMode(EvadeReason /*why*/) override
    {
        if (!_fighting)
            return;

        if (IsWipe(me->GetMap(), StageCenter, HallRadius))
            SendAction(GetBarnes(), ACTION_OPERA_RESET);
        else
            FindOpponent();
    }

    void UpdateAI(uint32 diff) override
    {
        if (!_fighting || !UpdateVictim())
            return;

        scheduler.Update(diff);
        if (IsAutoAttackAllowed() && !me->IsActionPreventedByCasting())
            DoMeleeAttackIfReady();
    }

protected:
    virtual void Act() = 0;

    void Fight()
    {
        _fighting = true;
        me->SetFaction(FACTION_ACTOR);
        me->RemoveUnitFlag(UnitFlags(UNIT_FLAGS_OFF_STAGE));
        me->SetStandState(UNIT_STAND_STATE_STAND);
        me->SetReactState(REACT_AGGRESSIVE);
        FindOpponent();
        Act();
    }

    void Rest()
    {
        _fighting = false;
        scheduler.CancelAll();
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UnitFlags(UNIT_FLAGS_OFF_STAGE));
        me->AttackStop();
    }

    void FindOpponent()
    {
        DoZoneInCombat(me, HallRadius);
        if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, HallRadius, true))
            AttackStart(target);
    }

    Creature* GetBarnes()
    {
        TempSummon* summon = me->ToTempSummon();
        return summon ? ObjectAccessor::GetCreature(*me, summon->GetSummonerGUID()) : nullptr;
    }

    Creature* GetPartner(uint32 entry)
    {
        return me->FindNearestCreature(entry, HallRadius);
    }

    // Extras belong to Barnes, so that they leave the stage with everybody else.
    Creature* SummonExtra(uint32 entry, Position const& position, Milliseconds lifetime)
    {
        Creature* barnes = GetBarnes();
        return barnes ? barnes->SummonCreature(entry, position, TEMPSUMMON_TIMED_OR_DEAD_DESPAWN,
            uint32(lifetime.count())) : nullptr;
    }

    bool _fighting = false;
};

// ---- Wikket ---------------------------------------------------------------------------------------------------------

// The two witches lose their health together. Barnes lets the second one die with the first.
struct OperaWitchAI : public OperaActorAI
{
    OperaWitchAI(Creature* creature, uint32 partner) : OperaActorAI(creature), _partner(partner) { }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType type, SpellSchoolMask school) override
    {
        OperaActorAI::DamageTaken(attacker, damage, type, school);
        if (damage >= me->GetHealth())
            return;

        if (Creature* partner = GetPartner(_partner))
            partner->SetHealth(std::max<uint32>(1, std::min(partner->GetHealth(), me->GetHealth() - damage)));
    }

private:
    uint32 const _partner;
};

struct boss_galindre_rtk : public OperaWitchAI
{
    boss_galindre_rtk(Creature* creature) : OperaWitchAI(creature, NPC_ELFYRA) { }

    void Act() override
    {
        scheduler.Schedule(3s, [this](TaskContext /*context*/)
        {
            Talk(SAY_GALINDRE_AGGRO);
        });
        ScheduleTimedEvent(1s, [this]
        {
            DoCastAOE(SPELL_FLASHY_BOLT);
        }, 4s);
        ScheduleTimedEvent(8s, [this]
        {
            DoCastVictim(SPELL_WONDROUS_RADIANCE);
        }, 10s);
        ScheduleTimedEvent(30s, [this]
        {
            me->NearTeleportTo(-10892.7f, -1762.93f, 90.47f, me->GetOrientation());
            Talk(SAY_MAGNIFICENT);
            Talk(EMOTE_MAGNIFICENT);
            DoCastSelf(SPELL_MAGIC_MAGNIFICENT_IMMUNE, true);
            DoCastAOE(SPELL_MAGIC_MAGNIFICENT);

            // The protection ends with the cast, however the cast ends.
            me->m_Events.AddEventAtOffset([this]
            {
                me->RemoveAurasDueToSpell(SPELL_MAGIC_MAGNIFICENT_IMMUNE);
            }, 5500ms);
        }, 48s);
    }

    void JustDied(Unit* /*killer*/) override
    {
        Talk(SAY_GALINDRE_DEATH);
    }
};

struct boss_elfyra_rtk : public OperaWitchAI
{
    boss_elfyra_rtk(Creature* creature) : OperaWitchAI(creature, NPC_GALINDRE) { }

    void Act() override
    {
        Talk(SAY_ELFYRA_AGGRO);
        ScheduleTimedEvent(4s, [this]
        {
            DoCastVictim(SPELL_DREARY_BOLT);
        }, 4s);
        ScheduleTimedEvent(11s, [this]
        {
            Talk(SAY_ELFYRA_GRAVITY);
            DoCastAOE(SPELL_DEFY_GRAVITY);
        }, 19s);
        ScheduleTimedEvent(20s, [this]
        {
            Talk(SAY_ELFYRA_ASSISTANTS);
            for (uint8 i = 0; i < 3; ++i)
                if (Creature* assistant = SummonExtra(NPC_WINGED_ASSISTANT, me->GetNearPosition(frand(4.0f, 7.0f),
                    frand(0.0f, 2 * float(M_PI))), 60s))
                {
                    assistant->SetFaction(FACTION_ACTOR);
                    assistant->AI()->DoZoneInCombat(assistant, HallRadius);
                }
        }, 32s);
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spell) override
    {
        if (spell->Id == SPELL_DEFY_GRAVITY)
            me->CastCustomSpell(SPELL_DEFY_GRAVITY_HIT, SPELLVALUE_BASE_POINT0, DEFY_GRAVITY_THROW, target, true);
    }

    void JustDied(Unit* /*killer*/) override
    {
        Talk(SAY_ELFYRA_DEATH);
    }
};

// ---- Westfall Story -----------------------------------------------------------------------------------------------

struct boss_toe_knee_rtk : public OperaActorAI
{
    boss_toe_knee_rtk(Creature* creature) : OperaActorAI(creature) { }

    void Act() override
    {
        if (!_timeOut)
            Talk(SAY_TOE_KNEE_AGGRO);
        ScheduleTimedEvent(10s, [this]
        {
            DoCastAOE(SPELL_BURNING_LEG_SWEEP);
        }, 20s);
        ScheduleTimedEvent(18s, [this]
        {
            Talk(SAY_TOE_KNEE_GALE);
            me->RemoveDynObject(SPELL_FLAME_GALE);
            DoCastSelf(SPELL_DASHING_FLAME_GALE);
            for (uint8 i = 0; i < 3; ++i)
                scheduler.Schedule(1700ms + i * 1200ms, [this](TaskContext /*context*/)
                {
                    Dash();
                });
        }, 30s);
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_TOE_KNEE_RETURNS && _timeOut && !_fighting)
        {
            Talk(SAY_TOE_KNEE_RETURN);
            Fight();
            return;
        }

        OperaActorAI::DoAction(action);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType type, SpellSchoolMask school) override
    {
        OperaActorAI::DamageTaken(attacker, damage, type, school);
        if (_timeOut || !_fighting || !me->HealthBelowPctDamaged(50, damage))
            return;

        damage = std::min(damage, me->GetHealth() - 1);
        _timeOut = true;
        Rest();
        Talk(SAY_TOE_KNEE_TIME_OUT);
        me->RemoveDynObject(SPELL_FLAME_GALE);
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MovePoint(1, ToeKneePos);
        if (Creature* barnes = GetBarnes())
        {
            std::list<Creature*> ruffians;
            barnes->GetCreatureListWithEntryInGrid(ruffians, NPC_GANG_RUFFIAN, HallRadius);
            for (Creature* ruffian : ruffians)
                ruffian->DespawnOrUnsummon(2s);
        }
        SendAction(GetPartner(NPC_MRRGRIA), ACTION_MRRGRIA_ENTERS);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == 1 && !_fighting)
            me->SetStandState(UNIT_STAND_STATE_KNEEL);
    }

    void JustDied(Unit* /*killer*/) override
    {
        Talk(SAY_TOE_KNEE_DEATH);
        me->RemoveDynObject(SPELL_FLAME_GALE);
    }

private:
    void Dash()
    {
        Unit* target = SelectTarget(SelectTargetMethod::Random, 0, HallRadius, true);
        if (!target || !_fighting)
            return;

        Position const spot = target->GetPosition();
        me->GetMotionMaster()->MoveCharge(spot.GetPositionX(), spot.GetPositionY(), spot.GetPositionZ(), 40.0f);
        me->CastSpell(spot.GetPositionX(), spot.GetPositionY(), spot.GetPositionZ(), SPELL_FLAME_GALE, true);
    }

    bool _timeOut = false;
};

struct boss_mrrgria_rtk : public OperaActorAI
{
    boss_mrrgria_rtk(Creature* creature) : OperaActorAI(creature) { }

    void DoAction(int32 action) override
    {
        if (action != ACTION_MRRGRIA_ENTERS || _fighting)
        {
            OperaActorAI::DoAction(action);
            return;
        }

        Fight();
        std::list<Creature*> speakers;
        me->GetCreatureListWithEntryInGrid(speakers, NPC_SHORELINE_TIDESPEAKER, HallRadius);
        for (Creature* speaker : speakers)
            SendAction(speaker, ACTION_OPERA_BEGIN);
    }

    void Act() override
    {
        Talk(SAY_MRRGRIA_AGGRO);
        ScheduleTimedEvent(8s, [this]
        {
            DoCastAOE(SPELL_THUNDER_RITUAL);
            scheduler.Schedule(7500ms, [this](TaskContext /*context*/)
            {
                ForEachPlayer(me->GetMap(), [this](Player* player)
                {
                    if (player->IsWithinDist3d(&StageCenter, HallRadius))
                        HitWithSpell(me, player, SPELL_THUNDER_RITUAL_DAMAGE);
                });
            });
        }, 18s);
        ScheduleTimedEvent(13s, [this]
        {
            DoCastSelf(SPELL_WASH_AWAY);
        }, 23s);
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        if (spell->Id != SPELL_WASH_AWAY)
            return;

        uint32 const free = urand(0, 3);            // one of the four lanes stays dry
        for (uint32 lane = 0; lane < 4; ++lane)
        {
            if (lane == free)
                continue;

            uint32 const side = urand(0, 1);
            if (Creature* wave = SummonExtra(NPC_WASH_AWAY, WavePos[lane][side], 15s))
                wave->GetMotionMaster()->MovePoint(1, WavePos[lane][1 - side], FORCED_MOVEMENT_WALK, 6.0f, false);
        }
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType type, SpellSchoolMask school) override
    {
        OperaActorAI::DamageTaken(attacker, damage, type, school);
        if (_calledToeKnee || !me->HealthBelowPctDamaged(50, damage))
            return;

        _calledToeKnee = true;
        SendAction(GetPartner(NPC_TOE_KNEE), ACTION_TOE_KNEE_RETURNS);
    }

    void JustDied(Unit* /*killer*/) override
    {
        Talk(SAY_MRRGRIA_DEATH);
    }

private:
    bool _calledToeKnee = false;
};

struct npc_opera_wash_away_rtk : public ScriptedAI
{
    npc_opera_wash_away_rtk(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UnitFlags(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE));
        me->SetFaction(FACTION_ACTOR);
        ScheduleTimedEvent(500ms, [this]
        {
            ForEachPlayer(me->GetMap(), [this](Player* player)
            {
                if (me->GetExactDist2d(player) > 2.5f || !_wet.insert(player->GetGUID()).second)
                    return;

                HitWithSpell(me, player, SPELL_WASH_AWAY_DAMAGE, WASH_AWAY_HIT);
            });
        }, 250ms);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == 1)
            me->DespawnOrUnsummon(500ms);
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }

private:
    GuidSet _wet;
};

struct npc_opera_westfall_extra_rtk : public OperaActorAI
{
    npc_opera_westfall_extra_rtk(Creature* creature) : OperaActorAI(creature)
    {
        if (me->GetEntry() == NPC_SHORELINE_TIDESPEAKER)
            me->SetCombatMovement(false);
    }

    void Act() override
    {
        if (me->GetEntry() == NPC_GANG_RUFFIAN)
            ScheduleTimedEvent(5s, 8s, [this]
            {
                Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 50.0f, true);
                if (!target)
                    return;

                Position const behind = target->GetNearPosition(2.0f, float(M_PI));
                me->NearTeleportTo(behind.GetPositionX(), behind.GetPositionY(), behind.GetPositionZ(),
                    me->GetAngle(target));
                DoCast(target, SPELL_POISONOUS_SHANK, true);
            }, 10s, 12s);
        else
            ScheduleTimedEvent(2s, 5s, [this]
            {
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 60.0f, true))
                {
                    _bubble = target->GetGUID();
                    FaceNow(me, target);
                    DoCast(target, SPELL_BUBBLE_BLAST);
                }
            }, 9s, 11s);
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        if (spell->Id == SPELL_BUBBLE_BLAST)
            if (Unit* target = ObjectAccessor::GetUnit(*me, _bubble))
                me->CastSpell(target->GetPositionX(), target->GetPositionY(), target->GetPositionZ(),
                    SPELL_BUBBLE_BLAST_DAMAGE, true);
    }

private:
    ObjectGuid _bubble;
};

// ---- Beautiful Beast ----------------------------------------------------------------------------------------------

struct boss_coggleston_rtk : public OperaActorAI
{
    boss_coggleston_rtk(Creature* creature) : OperaActorAI(creature) { }

    void DoAction(int32 action) override
    {
        if (action == ACTION_OPERA_BEGIN)
        {
            // His servants fight first; he stands behind them and cannot be hurt.
            Talk(SAY_COGGLESTON_AGGRO);
            DoCastSelf(SPELL_SPECTRAL_SERVICE, true);
            return;
        }

        if (action != ACTION_SERVANT_DEAD || ++_deadServants < 3 || _fighting)
            return;

        me->RemoveAurasDueToSpell(SPELL_SPECTRAL_SERVICE);
        Fight();
    }

    void Act() override
    {
        ScheduleTimedEvent(9s, [this]
        {
            DoCastVictim(SPELL_DENT_ARMOR);
        }, 9s);
        ScheduleTimedEvent(2s, [this]
        {
            Talk(SAY_COGGLESTON_FORKS);
            for (uint8 i = 0; i < 2; ++i)
                if (Creature* fork = SummonExtra(NPC_SILVER_FORK,
                    me->GetNearPosition(4.0f, frand(0.0f, 2 * float(M_PI))), 20s))
                {
                    fork->SetFaction(FACTION_ACTOR);
                    fork->AI()->DoZoneInCombat(fork, HallRadius);
                }
        }, 22s);
        ScheduleTimedEvent(12s, [this]
        {
            DoCastSelf(SPELL_DINNER_BELL);
        }, 20s);
    }

    void JustDied(Unit* /*killer*/) override
    {
        Talk(SAY_COGGLESTON_DEATH);
    }

private:
    uint8 _deadServants = 0;
};

struct boss_luminore_rtk : public OperaActorAI
{
    boss_luminore_rtk(Creature* creature) : OperaActorAI(creature) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_CANDLE_HAT, true);
    }

    void Act() override
    {
        ScheduleTimedEvent(2s, [this]
        {
            me->RemoveDynObject(SPELL_BURNING_BLAZE_GROUND);
            for (uint8 i = 0; i < 3; ++i)
                scheduler.Schedule(i * 3s, [this](TaskContext /*context*/)
                {
                    DoCastRandomTarget(SPELL_BURNING_BLAZE, 0, 60.0f);
                });
        }, 18s);
        ScheduleTimedEvent(14s, [this]
        {
            if (roll_chance_i(50))
                Talk(SAY_LUMINORE_HEAT_WAVE);
            DoCastSelf(SPELL_HEAT_WAVE);
        }, 30s);
    }

    void JustDied(Unit* /*killer*/) override
    {
        Talk(SAY_LUMINORE_DEATH);
        me->RemoveDynObject(SPELL_BURNING_BLAZE_GROUND);
    }
};

// She sweeps towards one player after the other and does not care about threat.
struct boss_babblet_rtk : public OperaActorAI
{
    boss_babblet_rtk(Creature* creature) : OperaActorAI(creature)
    {
        SetAutoAttackAllowed(false);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_MAID_ATTIRE, true);
    }

    void Act() override
    {
        ScheduleTimedEvent(1s, [this]
        {
            Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 60.0f, true);
            if (!target)
                return;

            _fixated = target->GetGUID();
            DoResetThreatList();
            me->GetThreatMgr().AddThreat(target, 1000000.0f);
            AttackStart(target);
            DoCast(target, SPELL_SEVERE_DUSTING_FIXATE, true);
            if (roll_chance_i(50))
                Talk(SAY_BABBLET_FIXATE);
        }, 11s);
        ScheduleTimedEvent(2s, [this]
        {
            Unit* target = ObjectAccessor::GetUnit(*me, _fixated);
            if (!target || !target->IsAlive() || !me->IsWithinMeleeRange(target))
                return;

            // Once for each time she looks at somebody.
            _fixated.Clear();
            me->InterruptNonMeleeSpells(false);
            DoCast(target, SPELL_SEVERE_DUSTING, true);
        }, 500ms);
    }

    void JustDied(Unit* /*killer*/) override
    {
        Talk(SAY_BABBLET_DEATH);
    }

private:
    ObjectGuid _fixated;
};

struct boss_mrs_cauldrons_rtk : public OperaActorAI
{
    boss_mrs_cauldrons_rtk(Creature* creature) : OperaActorAI(creature) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_CAULDRON_DRESSING, true);
    }

    void Act() override
    {
        ScheduleTimedEvent(1s, [this]
        {
            DoCastRandomTarget(SPELL_SOUP_SPRAY, 0, 60.0f);
        }, 6s);
        ScheduleTimedEvent(8s, [this]
        {
            if (roll_chance_i(50))
                Talk(SAY_CAULDRONS_LEFTOVERS);
            DoCastAOE(SPELL_LEFTOVERS);
        }, 18s);
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spell) override
    {
        if (spell->Id == SPELL_SOUP_SPRAY)
            DoCast(target, SPELL_DRENCHED, true);
    }

    void JustDied(Unit* /*killer*/) override
    {
        Talk(SAY_CAULDRONS_DEATH);
    }
};

void AddSC_boss_opera_hall_rtk_dc()
{
    RegisterRTKCreatureAI(npc_barnes_rtk);
    RegisterRTKCreatureAI(npc_opera_monkey_king_rtk);
    RegisterRTKCreatureAI(npc_opera_wash_away_rtk);
    RegisterRTKCreatureAI(boss_galindre_rtk);
    RegisterRTKCreatureAI(boss_elfyra_rtk);
    RegisterRTKCreatureAI(boss_toe_knee_rtk);
    RegisterRTKCreatureAI(boss_mrrgria_rtk);
    RegisterRTKCreatureAI(npc_opera_westfall_extra_rtk);
    RegisterRTKCreatureAI(boss_coggleston_rtk);
    RegisterRTKCreatureAI(boss_luminore_rtk);
    RegisterRTKCreatureAI(boss_babblet_rtk);
    RegisterRTKCreatureAI(boss_mrs_cauldrons_rtk);
}
