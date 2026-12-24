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
 * Tomb of Sargeras: The Desolate Host (Engine of Souls, Soul Queen Dejahna, The Desolate Host).
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/TombOfSargeras/boss_TheDesolateHost.cpp), GPL-2.0-or-later
 * like TrinityCore, on which it is built.
 *
 *   boss_engine_of_souls_dc            creature 118460
 *   boss_soul_queen_dejahna_dc         creature 118462
 *   npc_tos_desolate_host_dc           creature 119072
 *   npc_tos_spiritual_font_dc          creature 118701
 *   npc_tos_reanimated_templar_dc      creature 118715
 *   npc_tos_ghastly_bonewarden_dc      creature 118728
 *   npc_tos_fallen_priestess_dc        creature 118729
 *   npc_tos_soul_residue_dc            creature 118730
 *
 * The fight: the raid is split between two realms. In the realm of the living stands the Engine of Souls with its dead
 * soldiers, in the realm of the spirits the Soul Queen with her priestesses; both have one health. Everybody sees the
 * whole raid, but only the enemies of the own realm. The Spiritual Fonts at the wall lead from one realm into the
 * other. At 30 % the Desolate Host itself rises, in both realms at once. Its two dooms hit those of one realm who stand
 * near it and share the blow, and those of the other realm the harder the nearer they are.
 *
 * DC deltas vs LegionCore:
 *   * The realms are phase bits: everybody keeps the raid's own phase and has one bit more, so the raid sees and heals
 *     itself, while the enemies are in one of the two bits only. LegionCore's area trigger over the whole hall (threat
 *     lists by hand) is not needed.
 *   * Whoever steps into a font and stays a moment changes the realm (Legion: a click). Bots never do: the script deals
 *     them out when the fight begins and evens them out later.
 *   * A realm that nobody is in calls somebody over, after one Quietus (Legion: a Quietus every two seconds).
 *   * No Bound Essence (Mythic).
 */

#include "tomb_of_sargeras_dc.h"

using namespace TombOfSargeras;
using namespace DCLegionToS;

namespace
{
enum HostSpells
{
    // The realms
    SPELL_SPIRIT_REALM              = 235732,       // on players, with an icon
    SPELL_CORPOREAL_LOOK            = 235113,       // on creatures
    SPELL_SPIRIT_LOOK               = 235620,
    SPELL_SOUL_TRANSFER             = 240851,
    SPELL_FONT_LOOK                 = 241576,
    SPELL_SWIRLING_SOULS            = 241645,
    SPELL_QUIETUS                   = 236507,
    SPELL_QUIETUS_ANGER             = 236678,
    SPELL_DISSONANCE_CORPOREAL      = 239006,       // hits the spirits, heroic
    SPELL_DISSONANCE_SPIRIT         = 239007,

    // Engine of Souls
    SPELL_BONE_SHARDS               = 236142,
    SPELL_COLLAPSING_MISSILE        = 235889,       // the warning
    SPELL_COLLAPSING_FISSURE        = 235890,       // the area, with the auras of 235907 (data)
    SPELL_TORMENTED_CRIES           = 238570,
    SPELL_TORMENTED_CRIES_MARK      = 238018,
    LOOK_TORMENTED_CRIES            = 235989,
    SPELL_TORMENTED_CRIES_GROUND    = 236011,
    SPELL_SPEAR_OF_ANGUISH          = 235924,       // the mark, heroic
    SPELL_SPEAR_OF_ANGUISH_HIT      = 235933,
    SPELL_SPEAR_OF_ANGUISH_ABSORB   = 238442,

    // Soul Queen Dejahna
    SPELL_CRUSH_MIND                = 241566,
    SPELL_SOULBIND                  = 236449,
    SPELL_SOULBIND_AURA             = 236459,
    SPELL_SOULBIND_HIT              = 236464,
    SPELL_SOULBIND_BEAM             = 245611,
    SPELL_WAILING_SOULS             = 236072,
    SPELL_WITHER                    = 236131,       // heroic

    // The Desolate Host
    SPELL_SUNDERING_DOOM            = 236542,
    SPELL_SUNDERING_DOOM_SHARED     = 236563,
    SPELL_SUNDERING_DOOM_FAR        = 236564,
    SPELL_DOOMED_SUNDERING          = 236544,
    SPELL_DOOMED_SUNDERING_SHARED   = 236567,
    SPELL_DOOMED_SUNDERING_FAR      = 236568,
    SPELL_TORMENT_OF_THE_HOST       = 236548,

    // Their servants
    LOOK_RUPTURING_SLAM             = 235927,       // also what the templar casts
    SPELL_RUPTURING_SLAM_HIT        = 235956,
    SPELL_BONECAGE_ARMOR            = 236513,       // heroic
    SPELL_SHADOW_CHANNELLING        = 173746,
    SPELL_GRASPING_DARKNESS         = 235968,
    SPELL_SOUL_REND                 = 229231,
    SPELL_SHATTERING_SCREAM         = 235969,
    SPELL_SHATTERING_SCREAM_HIT     = 236515,
    SPELL_SHATTERING_EXPLOSION      = 236772,
    SPELL_SPIRIT_CHAINS             = 236361,
    SPELL_FIXATE                    = 238459,
    SPELL_SOUL_ROT                  = 236241,
    SPELL_SOUL_ERUPTION             = 236158,

    BERSERK                         = 26662         // stock
};

enum HostTexts
{
    TEXT_AGGRO                      = 0,

    // Engine of Souls
    TEXT_WARN_SPEAR                 = 1,

    // Soul Queen Dejahna
    TEXT_SOULBIND                   = 1,
    TEXT_WARN_SOULBIND              = 2,
    TEXT_WARN_WAILING_SOULS         = 3,
    TEXT_WAILING_SOULS              = 4,
    TEXT_QUEEN_DEATH                = 5,

    // The Desolate Host
    TEXT_HOST_DEATH                 = 1,

    // Swirling Souls
    TEXT_WARN_LAST_PHASE            = 0
};

enum HostEvents
{
    EVENT_COLLAPSING_FISSURE        = 1,
    EVENT_TORMENTED_CRIES,
    EVENT_SPEAR_OF_ANGUISH,
    EVENT_SERVANTS,
    EVENT_SOULBIND,
    EVENT_WAILING_SOULS,
    EVENT_WITHER,
    EVENT_SECOND_WITHER,
    EVENT_SUNDERING_DOOM,
    EVENT_DOOMED_SUNDERING,
    EVENT_TORMENT,
    EVENT_RUPTURING_SLAM,
    EVENT_RUPTURES,
    EVENT_GRASPING_DARKNESS,
    EVENT_SHATTERING_SCREAM,
    EVENT_SPIRIT_CHAINS,
    EVENT_FIXATE,
    EVENT_SOUL_ROT
};

enum SoulRealm : uint8
{
    REALM_CORPOREAL,
    REALM_SPIRIT,
    REALM_COUNT
};

// One bit more than the raid's own phase for each player, the bit alone for an enemy.
uint32 const RealmPhase[REALM_COUNT] = { 0x2, 0x4 };

Position const ArenaCenter          = { 6438.45f, -1089.73f, 2881.60f, 2.6f };
float const ArenaRadius             = 45.0f;
Position const HostPlace            = { 6447.46f, -1099.68f, 2881.60f, 2.49f };
uint32 const EnrageTime             = 12 * MINUTE * IN_MILLISECONDS;
float const CriesHalfAngle          = float(M_PI) / 30.0f;
float const NearTheHost             = 15.0f;
float const BondRadius              = 5.0f;

struct Servant
{
    uint32 Entry;
    Position Place;
};

// Who stands before the two when the raid comes in.
Servant const Congregation[] =
{
    { NPC_REANIMATED_TEMPLAR, { 6444.92f, -1101.77f, 2881.61f, 5.80f } },
    { NPC_GHASTLY_BONEWARDEN, { 6438.02f, -1103.45f, 2881.61f, 6.07f } },
    { NPC_GHASTLY_BONEWARDEN, { 6441.27f, -1096.42f, 2881.61f, 5.69f } },
    { NPC_FALLEN_PRIESTESS,   { 6456.28f, -1089.77f, 2881.61f, 0.32f } },
    { NPC_FALLEN_PRIESTESS,   { 6460.06f, -1082.43f, 2881.61f, 5.07f } },
    { NPC_SOUL_RESIDUE,       { 6460.65f, -1076.44f, 2881.61f, 5.13f } },
    { NPC_SOUL_RESIDUE,       { 6449.45f, -1096.43f, 2881.61f, 0.14f } },
    { NPC_SOUL_RESIDUE,       { 6447.95f, -1088.68f, 2881.61f, 3.22f } }
};

SoulRealm OtherRealm(SoulRealm realm)
{
    return realm == REALM_CORPOREAL ? REALM_SPIRIT : REALM_CORPOREAL;
}

bool IsIn(Unit const* unit, SoulRealm realm)
{
    return (unit->GetPhaseMask() & RealmPhase[realm]) != 0;
}

void ShowRealm(Player* player, SoulRealm realm)
{
    if (realm == REALM_SPIRIT)
        player->AddAura(SpellFor(player, SPELL_SPIRIT_REALM), player);
    else
        RemoveAuraFor(player, SPELL_SPIRIT_REALM);
}

void EnterRealm(Player* player, SoulRealm realm)
{
    EnterOwnPhase(player, PHASEMASK_NORMAL | RealmPhase[realm]);
    ShowRealm(player, realm);
}

std::vector<Player*> GetFightersIn(Map* map, SoulRealm realm)
{
    std::vector<Player*> fighters = GetFighters(map, ArenaCenter, ArenaRadius);
    std::erase_if(fighters, [realm](Player* player)
    {
        return !IsIn(player, realm);
    });

    return fighters;
}

// Somebody of the realm who is no tank and not bound already, players and bots alike; nobody if all are.
Player* PickSoul(Map* map, SoulRealm realm)
{
    return PickFighter(map, ArenaCenter, ArenaRadius, [realm](Player* player)
    {
        return IsIn(player, realm) && !player->HasTankSpec() && !HasAuraFor(player, SPELL_SOULBIND_AURA)
            && !HasAuraFor(player, SPELL_SPEAR_OF_ANGUISH);
    });
}

// The three bodies have one health. None of them dies before the Host has risen: it carries the spoils.
void ShareSoul(Creature* creature, Unit* attacker, uint32& damage)
{
    if (!damage || attacker == creature)
        return;

    InstanceScript* instance = creature->GetInstanceScript();
    if (damage >= creature->GetHealth() && !FindCreature(instance, DATA_HOST_BODY))
        damage = creature->GetHealth() - 1;

    for (uint32 type : { DATA_ENGINE_OF_SOULS, DATA_SOUL_QUEEN_DEJAHNA, DATA_HOST_BODY })
        if (Creature* body = FindCreature(instance, type))
        {
            if (body == creature || !body->IsAlive())
                continue;

            if (damage >= creature->GetHealth())
                KillForPlayers(body, &ArenaCenter, ArenaRadius);
            else
                ShareDamage(body, damage);
        }
}

// What the Engine and the Queen have in common: they stand still, each keeps one realm.
struct SoulKeeperAI : public ToSBossAI
{
    SoulKeeperAI(Creature* creature, SoulRealm realm, uint32 partnerType) :
        ToSBossAI(creature, DATA_DESOLATE_HOST, ArenaCenter, ArenaRadius), _realm(realm), _partnerType(partnerType)
    {
        me->SetCombatMovement(false);
        MakeSteadfast(me);
        _botHitPct = 15;
    }

    void Reset() override
    {
        BossAI::Reset();
        _isForsaken = false;
        _isLastPhase = false;
        me->SetPhaseMask(PHASEMASK_NORMAL, true);
        me->AddAura(SpellFor(me, _realm == REALM_SPIRIT ? SPELL_SPIRIT_LOOK : SPELL_CORPOREAL_LOOK), me);
    }

    void JustEngagedWith(Unit* who) override
    {
        if (!BeginFight(who))
            return;

        JoinFight(GetPartner(), who);
        Say(me, TEXT_AGGRO);
        StartEvents();
    }

    // A realm without a living soul calls somebody over. The fight is lost when nobody is left in either.
    void EnterEvadeMode(EvadeReason why) override
    {
        if (why != EVADE_REASON_OTHER && instance->GetBossState(DATA_DESOLATE_HOST) == IN_PROGRESS
            && !IsWipe(me->GetMap(), ArenaCenter, ArenaRadius))
        {
            _isForsaken = true;
            return;
        }

        ToSBossAI::EnterEvadeMode(why);
        LeaveFight(GetPartner());
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*mask*/) override
    {
        ShareSoul(me, attacker, damage);
    }

    void UpdateAI(uint32 diff) override
    {
        if (_isForsaken && !CallSomebodyOver())
        {
            EnterEvadeMode(EVADE_REASON_OTHER);
            return;
        }

        if (!UpdateFight(diff))
            return;

        events.Update(diff);
        EnrageAfter(EnrageTime, BERSERK);
        if (!_isLastPhase && me->HealthBelowPct(31))
        {
            _isLastPhase = true;
            events.CancelEvent(EVENT_SERVANTS);
            BeginLastPhase();
        }

        _secondTimer += diff;
        if (_secondTimer >= 1000)
        {
            _secondTimer -= 1000;
            EverySecond();
        }

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        RunEvents();
        if (!me->HasUnitState(UNIT_STATE_CASTING))
            DoSpellAttackIfReady(_attackSpell);
    }

protected:
    virtual void StartEvents() = 0;
    virtual void EverySecond() = 0;
    virtual void BeginLastPhase() { }

    Creature* GetPartner() const
    {
        return FindCreature(instance, _partnerType);
    }

    void EndFight() override
    {
        me->SetPhaseMask(PHASEMASK_NORMAL, true);
        _isForsaken = false;
    }

    // New servants rise somewhere around the middle, in the realm of whoever calls them.
    void CallServants(uint32 entry, uint32 count)
    {
        for (uint32 i = 0; i < count; ++i)
            me->SummonCreature(entry, PointFrom(ArenaCenter, frand(12.0f, 25.0f), frand(0.0f, 2.0f * float(M_PI))),
                TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5 * IN_MILLISECONDS);
    }

    SoulRealm const _realm;
    uint32 _attackSpell = 0;

private:
    bool CallSomebodyOver()
    {
        _isForsaken = false;
        if (!GetFightersIn(me->GetMap(), _realm).empty() || me->GetPhaseMask() == PHASEMASK_NORMAL)
            return !IsWipe(me->GetMap(), ArenaCenter, ArenaRadius);

        std::vector<Player*> fighters = Fighters();
        if (fighters.empty())
            return false;

        me->AddAura(SpellFor(me, SPELL_QUIETUS_ANGER), me);
        ShowBlast(me, ArenaCenter, SPELL_QUIETUS);
        for (Player* player : fighters)
            StrikeSparing(me, player, SPELL_QUIETUS, 10);

        fighters = Fighters();
        if (fighters.empty())
            return false;

        // The last one alive has both of them against him.
        if (fighters.size() == 1)
        {
            EnterOwnPhase(fighters.front(), PHASEMASK_NORMAL | RealmPhase[REALM_CORPOREAL] | RealmPhase[REALM_SPIRIT]);
            BringIn(fighters.front());
            return true;
        }

        // A bot rather than a player, and a tank rather than anybody else.
        Acore::Containers::RandomShuffle(fighters);
        auto const rank = [](Player* player)
        {
            return (IsBot(player) ? 0 : 2) + (player->HasTankSpec() ? 0 : 1);
        };
        Player* chosen = *std::min_element(fighters.begin(), fighters.end(), [&rank](Player* left, Player* right)
        {
            return rank(left) < rank(right);
        });
        EnterRealm(chosen, _realm);
        BringIn(chosen);
        return true;
    }

    void BringIn(Player* player)
    {
        me->SetInCombatWithZone();
        me->GetThreatMgr().AddThreat(player, 1.0f, nullptr, true, true);
        AttackStart(player);
    }

    uint32 const _partnerType;
    uint32 _secondTimer = 0;
    bool _isForsaken = false;
    bool _isLastPhase = false;
};

// The servants of the two. While the fight lasts they never go home: somebody will come back into their realm.
struct ServantAI : public ToSHelperAI
{
    ServantAI(Creature* creature) : ToSHelperAI(creature, 12), instance(creature->GetInstanceScript()) { }

    void Reset() override
    {
        events.Reset();
    }

    void JustEngagedWith(Unit* who) override
    {
        me->SetStandState(UNIT_STAND_STATE_STAND);
        me->InterruptNonMeleeSpells(false);
        for (uint32 spellId : { SPELL_SHADOW_CHANNELLING, SPELL_SOUL_REND })
            RemoveAuraFor(me, spellId);
        if (!IsFightOn())
            JoinFight(FindCreature(instance, DATA_ENGINE_OF_SOULS), who);
        StartEvents();
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        if (!IsFightOn())
            ToSHelperAI::EnterEvadeMode(why);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
        {
            _searchTimer += diff;
            if (_searchTimer >= 2000 && IsFightOn())
            {
                _searchTimer = 0;
                DoZoneInCombat();
            }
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

        DoMeleeAttackIfReady();
    }

protected:
    virtual void StartEvents() = 0;
    virtual void ExecuteEvent(uint32 eventId) = 0;

    bool IsFightOn() const
    {
        return instance->GetBossState(DATA_DESOLATE_HOST) == IN_PROGRESS;
    }

    // Heroic: at half their health bones close around them. Only a Shattering Scream breaks those; bots never carry one
    // there, so the cage opens by itself after a while.
    void CloseCage(uint32 damage)
    {
        if (_isCaged || !IsHeroicMap(me) || !me->HealthBelowPctDamaged(51, damage))
            return;

        _isCaged = true;
        if (Aura* cage = me->AddAura(SpellFor(me, SPELL_BONECAGE_ARMOR), me))
            if (IsMostlyBots(me->GetMap()))
                cage->SetDuration(8 * IN_MILLISECONDS);
    }

    InstanceScript* const instance;

private:
    uint32 _searchTimer = 0;
    bool _isCaged = false;
};
}

// 118460 - Engine of Souls: the realm of the living. It also keeps the raid's part of the fight.
struct boss_engine_of_souls_dc : public SoulKeeperAI
{
    boss_engine_of_souls_dc(Creature* creature) : SoulKeeperAI(creature, REALM_CORPOREAL, DATA_SOUL_QUEEN_DEJAHNA)
    {
        _attackSpell = SPELL_BONE_SHARDS;
    }

    void Reset() override
    {
        SoulKeeperAI::Reset();
        _isSplit = false;
        _riseSeconds = 0;
        _speared.Clear();
        if (instance->GetBossState(DATA_DESOLATE_HOST) != DONE)
            for (Servant const& servant : Congregation)
                me->SummonCreature(servant.Entry, servant.Place, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5 * IN_MILLISECONDS);
    }

    // The Host stays on the floor when it is dead, unlike the servants.
    void JustSummoned(Creature* summon) override
    {
        if (summon->GetEntry() != NPC_DESOLATE_HOST)
        {
            ToSBossAI::JustSummoned(summon);
            if (!me->IsInCombat())
                PlaceInCongregation(summon);
        }
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_COLLAPSING_FISSURE:
                for (Player* player : PickVictims(me, ArenaRadius, 1))
                    OpenFissure(player->GetPosition());
                events.Repeat(32s);
                break;
            case EVENT_TORMENTED_CRIES:
                DoCastSelf(SPELL_TORMENTED_CRIES);
                for (uint32 i = 0; i < 9; ++i)
                    scheduler.Schedule(3s + Seconds(i * 6), [this](TaskContext const& /*context*/)
                    {
                        if (me->IsInCombat())
                            MarkForCries();
                    });
                events.Repeat(2min);
                break;
            case EVENT_SPEAR_OF_ANGUISH:
                if (Player* target = PickSoul(me->GetMap(), REALM_CORPOREAL))
                {
                    _speared = target->GetGUID();
                    HoldAura(me, target, SPELL_SPEAR_OF_ANGUISH, 6s);
                    Say(me, TEXT_WARN_SPEAR, target);
                    scheduler.Schedule(6s, [this](TaskContext const& /*context*/)
                    {
                        ThrowSpear();
                    });
                }
                events.Repeat(20s);
                break;
            case EVENT_SERVANTS:
                CallServants(NPC_REANIMATED_TEMPLAR, 1);
                CallServants(NPC_GHASTLY_BONEWARDEN, ByRaidSize(me, 1, 2));
                events.Repeat(1min);
                break;
            default:
                break;
        }
    }

protected:
    void StartEvents() override
    {
        events.ScheduleEvent(EVENT_COLLAPSING_FISSURE, 7s);
        events.ScheduleEvent(EVENT_SERVANTS, 1min);
        events.ScheduleEvent(EVENT_TORMENTED_CRIES, 2min);
        if (IsHeroic())
            events.ScheduleEvent(EVENT_SPEAR_OF_ANGUISH, 20s);

        // Not at once: the whole raid has to be in the fight with both first.
        scheduler.Schedule(500ms, [this](TaskContext const& /*context*/)
        {
            if (me->IsInCombat())
                SplitRaid();
        });
    }

    void EverySecond() override
    {
        if (_riseSeconds && !--_riseSeconds)
            RaiseHost();

        if (!_isSplit || ++_seconds % 2)
            return;

        for (Player* player : Fighters())
            if (!IsIn(player, REALM_CORPOREAL) && !IsIn(player, REALM_SPIRIT))
                EnterRealm(player, ChooseRealm(player));

        if (!(_seconds % 10))
            EvenOutBots();

        if (IsHeroic() && !(_seconds % 4))
            SpreadDissonance();
    }

    void BeginLastPhase() override
    {
        Creature* souls = FindCreature(instance, DATA_DESOLATE_HOST);
        Say(souls, TEXT_WARN_LAST_PHASE);
        if (Creature* shower = PlaceMark(me, ArenaCenter, 6s, 0))
        {
            shower->SetPhaseMask(PHASEMASK_NORMAL, true);
            shower->CastSpell(shower, SPELL_SWIRLING_SOULS, true);
        }

        _riseSeconds = 4;
    }

    void EndFight() override
    {
        SoulKeeperAI::EndFight();
        _isSplit = false;
        for (auto const& ref : me->GetMap()->GetPlayers())
            if (Player* player = ref.GetSource())
                LeaveOwnPhase(player);
        for (uint32 spellId : { SPELL_SPIRIT_REALM, SPELL_SOUL_TRANSFER, SPELL_TORMENTED_CRIES_MARK,
            SPELL_TORMENTED_CRIES_GROUND, SPELL_SPEAR_OF_ANGUISH, SPELL_SPEAR_OF_ANGUISH_ABSORB, SPELL_SOULBIND_AURA,
            SPELL_WITHER, SPELL_SHATTERING_SCREAM_HIT, SPELL_SPIRIT_CHAINS, SPELL_FIXATE, SPELL_SOUL_ROT })
            RemoveAuraFromPlayers(me, spellId);
        if (Creature* host = FindCreature(instance, DATA_HOST_BODY))
            if (host->IsAlive() && me->IsAlive())
                host->DespawnOrUnsummon();
    }

private:
    void RaiseHost()
    {
        Creature* host = FindCreature(instance, DATA_HOST_BODY);
        if (host || !(host = me->SummonCreature(NPC_DESOLATE_HOST, HostPlace)))
            return;

        host->SetPhaseMask(PHASEMASK_NORMAL, true);
        host->SetMaxHealth(me->GetMaxHealth());
        host->SetHealth(me->GetHealth());
        host->SetInCombatWithZone();
        HoldByTank(host, ArenaCenter, ArenaRadius);
    }

    static void PlaceInCongregation(Creature* summon)
    {
        switch (summon->GetEntry())
        {
            case NPC_REANIMATED_TEMPLAR:
                summon->SetStandState(UNIT_STAND_STATE_KNEEL);
                break;
            case NPC_GHASTLY_BONEWARDEN:
                summon->AddAura(SpellFor(summon, SPELL_SHADOW_CHANNELLING), summon);
                break;
            case NPC_FALLEN_PRIESTESS:
                summon->AddAura(SpellFor(summon, SPELL_SOUL_REND), summon);
                break;
            default:
                break;
        }
    }

    // Players who have used a font before the fight begin it as spirits, the others among the living. The bots fill
    // both realms up, with a tank for each if there are two.
    void SplitRaid()
    {
        _isSplit = true;
        _seconds = 0;
        std::vector<Player*> const fighters = Fighters();
        for (Player* player : fighters)
            if (!IsBot(player))
                EnterRealm(player, HasAuraFor(player, SPELL_SPIRIT_REALM) ? REALM_SPIRIT : REALM_CORPOREAL);
        for (uint8 role = 0; role < 3; ++role)
            for (Player* player : fighters)
                if (IsBot(player) && GetRole(player) == role)
                    EnterRealm(player, ChooseRealm(player));

        me->SetPhaseMask(RealmPhase[REALM_CORPOREAL], true);
        if (Creature* queen = GetPartner())
            queen->SetPhaseMask(RealmPhase[REALM_SPIRIT], true);
        for (ObjectGuid const& guid : summons)
            if (Creature* summon = me->GetMap()->GetCreature(guid))
            {
                bool const isSpirit = guid.GetEntry() == NPC_FALLEN_PRIESTESS || guid.GetEntry() == NPC_SOUL_RESIDUE;
                summon->SetPhaseMask(RealmPhase[isSpirit ? REALM_SPIRIT : REALM_CORPOREAL], true);
            }
    }

    static uint8 GetRole(Player* player)
    {
        return player->HasTankSpec() ? 0 : player->HasHealSpec() ? 1 : 2;
    }

    // The realm with fewer of the same role; if both have as many, the one with fewer players.
    SoulRealm ChooseRealm(Player* newcomer) const
    {
        uint32 same[REALM_COUNT] = { };
        uint32 all[REALM_COUNT] = { };
        for (Player* player : Fighters())
            if (player != newcomer)
                for (SoulRealm realm : { REALM_CORPOREAL, REALM_SPIRIT })
                    if (IsIn(player, realm))
                    {
                        ++all[realm];
                        if (GetRole(player) == GetRole(newcomer))
                            ++same[realm];
                    }

        if (same[REALM_CORPOREAL] != same[REALM_SPIRIT])
            return same[REALM_CORPOREAL] < same[REALM_SPIRIT] ? REALM_CORPOREAL : REALM_SPIRIT;

        return all[REALM_CORPOREAL] <= all[REALM_SPIRIT] ? REALM_CORPOREAL : REALM_SPIRIT;
    }

    // Deaths and the spears leave one realm weaker: one bot at a time goes over, of a role the other has two more of.
    void EvenOutBots()
    {
        for (Player* bot : Fighters())
        {
            if (!IsBot(bot) || IsIn(bot, REALM_CORPOREAL) == IsIn(bot, REALM_SPIRIT)
                || HasAuraFor(bot, SPELL_SOULBIND_AURA) || HasAuraFor(bot, SPELL_SPEAR_OF_ANGUISH)
                || HasAuraFor(bot, SPELL_SPEAR_OF_ANGUISH_ABSORB))
                continue;

            SoulRealm const own = IsIn(bot, REALM_SPIRIT) ? REALM_SPIRIT : REALM_CORPOREAL;
            uint32 same[REALM_COUNT] = { };
            for (Player* player : Fighters())
                if (GetRole(player) == GetRole(bot))
                    for (SoulRealm realm : { REALM_CORPOREAL, REALM_SPIRIT })
                        if (IsIn(player, realm))
                            ++same[realm];

            if (same[own] >= same[OtherRealm(own)] + 2)
            {
                EnterRealm(bot, OtherRealm(own));
                return;
            }
        }
    }

    // Heroic: who stands beside somebody of the other realm hurts him. Bots stand where their work is and are spared.
    void SpreadDissonance()
    {
        std::vector<Player*> const fighters = Fighters();
        for (Player* player : fighters)
        {
            if (IsBot(player) || IsIn(player, REALM_CORPOREAL) == IsIn(player, REALM_SPIRIT))
                continue;

            SoulRealm const own = IsIn(player, REALM_SPIRIT) ? REALM_SPIRIT : REALM_CORPOREAL;
            for (Player* other : fighters)
                if (!IsBot(other) && !IsIn(other, own) && other->IsWithinDist2d(player, 8.0f))
                {
                    StrikeWith(me, player,
                        own == REALM_SPIRIT ? SPELL_DISSONANCE_CORPOREAL : SPELL_DISSONANCE_SPIRIT, 0.5f);
                    break;
                }
        }
    }

    void OpenFissure(Position place)
    {
        place.m_positionZ = ArenaCenter.GetPositionZ();
        MarkTarget(me, place, 3s, SPELL_COLLAPSING_MISSILE);
        scheduler.Schedule(3s, [this, place](TaskContext const& /*context*/)
        {
            if (me->IsInCombat())
                CastAt(me, place, SPELL_COLLAPSING_FISSURE);
        });
    }

    // One player is marked; after four seconds a cone of cries goes through him to the wall and stays for a while.
    void MarkForCries()
    {
        for (Player* player : PickVictims(me, ArenaRadius, 1, SPELL_SPEAR_OF_ANGUISH))
        {
            HoldAura(me, player, SPELL_TORMENTED_CRIES_MARK, 4s);
            scheduler.Schedule(4s, [this, guid = player->GetGUID()](TaskContext const& /*context*/)
            {
                Player* target = GetFighter(me, guid);
                if (target && me->IsInCombat())
                    Cry(me->GetAngle(target));
            });
        }
    }

    static bool IsInCone(Position const& origin, float angle, Player* player)
    {
        float const away = Position::NormalizeOrientation(origin.GetAngle(player) - angle + float(M_PI)) - float(M_PI);
        return std::abs(away) <= CriesHalfAngle;
    }

    void Cry(float angle)
    {
        Position origin = me->GetPosition();
        origin.SetOrientation(angle);
        // Bots do not walk out of a cone of a script's own: it is gone sooner for a raid of them.
        Milliseconds const time = IsMostlyBots(me->GetMap()) ? 8s : 30s;
        Creature* cries = PlaceMark(me, origin, time, LOOK_TORMENTED_CRIES);
        if (!cries)
            return;

        for (Player* player : GetFightersIn(me->GetMap(), REALM_CORPOREAL))
            if (IsInCone(origin, angle, player))
            {
                int32 const times = HasAuraFor(player, SPELL_TORMENTED_CRIES_GROUND) ? 4 : 1;
                StrikeFor(me, player, LOOK_TORMENTED_CRIES,
                    SpareBot(player, ValueOf(me, LOOK_TORMENTED_CRIES, EFFECT_1) * times, 15));
            }

        Pulse(cries, 1s, [origin, angle](Unit* unit)
        {
            for (Player* player : GetFightersIn(unit->GetMap(), REALM_CORPOREAL))
                if (IsInCone(origin, angle, player))
                    HoldDamage(unit, player, SPELL_TORMENTED_CRIES_GROUND, 1500ms, 3);

            return true;
        });
    }

    // Heroic: the spear throws whoever it finds out of his body.
    void ThrowSpear()
    {
        Player* target = GetFighter(me, _speared);
        _speared.Clear();
        if (!target || !me->IsInCombat())
            return;

        Position const place = target->GetPosition();
        std::vector<Player*> const struck = GetFighters(me->GetMap(), place, 5.0f);
        BlastAt(me, place, 5.0f, SPELL_SPEAR_OF_ANGUISH_HIT, 15);
        for (Player* player : struck)
        {
            if (!player->IsAlive() || player->HasTankSpec() || !IsIn(player, REALM_CORPOREAL)
                || IsIn(player, REALM_SPIRIT))
                continue;

            EnterRealm(player, REALM_SPIRIT);
            HoldAura(me, player, SPELL_SPEAR_OF_ANGUISH_ABSORB, IsBot(player) ? 10s : 60s);
            SetAmount(player, SPELL_SPEAR_OF_ANGUISH_ABSORB, me->GetGUID(),
                Scaled(IsBot(player) ? 400000.0f : 1800000.0f));
            if (!IsBot(player))
                player->KnockbackFrom(place.GetPositionX(), place.GetPositionY(), 5.0f, 10.0f);
        }
    }

    ObjectGuid _speared;
    uint32 _seconds = 0;
    uint32 _riseSeconds = 0;
    bool _isSplit = false;
};

// 118462 - Soul Queen Dejahna: the realm of the spirits
struct boss_soul_queen_dejahna_dc : public SoulKeeperAI
{
    boss_soul_queen_dejahna_dc(Creature* creature) : SoulKeeperAI(creature, REALM_SPIRIT, DATA_ENGINE_OF_SOULS)
    {
        _attackSpell = SPELL_CRUSH_MIND;
    }

    void Reset() override
    {
        SoulKeeperAI::Reset();
        _bound.clear();
        _botHitPct = 15;
    }

    void JustDied(Unit* killer) override
    {
        Say(me, TEXT_QUEEN_DEATH);
        SoulKeeperAI::JustDied(killer);
    }

    void OnSpellCast(SpellInfo const* spellInfo) override
    {
        BossAI::OnSpellCast(spellInfo);
        if (spellInfo->Id == SpellFor(me, SPELL_SOULBIND))
            BindSouls();
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spellInfo) override
    {
        // Twenty times a tenth of its health: too much for a bot, whose healers wait until it is hurt.
        if (spellInfo->Id == SpellFor(me, SPELL_WITHER) && IsBot(target))
            if (Aura* wither = GetAuraFor(target, SPELL_WITHER, me->GetGUID()))
                wither->SetDuration(12 * IN_MILLISECONDS);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_SOULBIND:
                if (PickSoul(me->GetMap(), REALM_CORPOREAL) && PickSoul(me->GetMap(), REALM_SPIRIT))
                {
                    Say(me, TEXT_SOULBIND);
                    Say(me, TEXT_WARN_SOULBIND);
                    DoCastSelf(SPELL_SOULBIND);
                }
                events.Repeat(24s);
                break;
            case EVENT_WAILING_SOULS:
                Say(me, TEXT_WARN_WAILING_SOULS);
                Say(me, TEXT_WAILING_SOULS);
                DoCastSelf(SPELL_WAILING_SOULS);
                events.Repeat(2min);
                break;
            case EVENT_WITHER:
                events.ScheduleEvent(EVENT_SECOND_WITHER, 10s);
                [[fallthrough]];
            case EVENT_SECOND_WITHER:
                if (Player* target = PickSoul(me->GetMap(), REALM_SPIRIT))
                    DoCast(target, SPELL_WITHER);
                if (eventId == EVENT_WITHER)
                    events.ScheduleEvent(EVENT_WITHER, 38s);
                break;
            case EVENT_SERVANTS:
                CallServants(NPC_FALLEN_PRIESTESS, ByRaidSize(me, 1, 2));
                CallServants(NPC_SOUL_RESIDUE, ByRaidSize(me, 2, 4));
                events.Repeat(1min);
                break;
            default:
                break;
        }
    }

protected:
    void StartEvents() override
    {
        events.ScheduleEvent(EVENT_SOULBIND, 12s);
        events.ScheduleEvent(EVENT_WAILING_SOULS, 1min);
        events.ScheduleEvent(EVENT_SERVANTS, 2min);
        if (IsHeroic())
            events.ScheduleEvent(EVENT_WITHER, 20s);
    }

    void EverySecond() override
    {
        // The souls wail 30 times. Players leave the realm meanwhile, bots stay.
        _botHitPct = me->HasAura(SpellFor(me, SPELL_WAILING_SOULS)) ? 2 : 15;
        PullAtBonds();
    }

private:
    struct Bond
    {
        ObjectGuid Souls[REALM_COUNT];
        uint32 Seconds = 0;
    };

    void BindSouls()
    {
        Player* living = PickSoul(me->GetMap(), REALM_CORPOREAL);
        Player* spirit = PickSoul(me->GetMap(), REALM_SPIRIT);
        if (!living || !spirit || living == spirit)
            return;

        Bond bond;
        bond.Souls[REALM_CORPOREAL] = living->GetGUID();
        bond.Souls[REALM_SPIRIT] = spirit->GetGUID();
        for (Player* player : { living, spirit })
            HoldAura(me, player, SPELL_SOULBIND_AURA, 60s);
        _bound.push_back(bond);
    }

    // Until the two are side by side, both hurt whoever is near them. Bots do not go to each other: with two of them
    // the bond breaks after a few seconds, with one of them the player has time to walk.
    void PullAtBonds()
    {
        for (auto itr = _bound.begin(); itr != _bound.end();)
        {
            Player* living = GetFighter(me, itr->Souls[REALM_CORPOREAL]);
            Player* spirit = GetFighter(me, itr->Souls[REALM_SPIRIT]);
            uint32 const limit = living && spirit && (!IsBot(living) || !IsBot(spirit)) ? 60 : 8;
            if (!living || !spirit || ++itr->Seconds >= limit || living->IsWithinDist2d(spirit, BondRadius))
            {
                for (Player* player : { living, spirit })
                    if (player)
                        RemoveAuraFor(player, SPELL_SOULBIND_AURA);
                itr = _bound.erase(itr);
                continue;
            }

            if (!(itr->Seconds % 2))
                for (Player* player : { living, spirit })
                {
                    Player* other = player == living ? spirit : living;
                    player->CastSpell(other, SPELL_SOULBIND_BEAM, true);
                    ShowBlast(player == living && GetPartner() ? GetPartner() : me, player->GetPosition(),
                        SPELL_SOULBIND_HIT);
                    for (Player* victim : GetFighters(me->GetMap(), player->GetPosition(), 10.0f))
                        StrikeSparing(me, victim, SPELL_SOULBIND_HIT, 4);
                }
            ++itr;
        }
    }

    std::vector<Bond> _bound;
};

// 119072 - The Desolate Host: rises at 30 %, in both realms
struct npc_tos_desolate_host_dc : public ToSHelperAI
{
    npc_tos_desolate_host_dc(Creature* creature) : ToSHelperAI(creature), instance(creature->GetInstanceScript())
    {
        MakeSteadfast(me);
    }

    void Reset() override
    {
        events.Reset();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        Say(me, TEXT_AGGRO);
        me->HandleEmoteCommand(EMOTE_ONESHOT_BATTLE_ROAR);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        events.ScheduleEvent(EVENT_SUNDERING_DOOM, 14s);
        events.ScheduleEvent(EVENT_DOOMED_SUNDERING, 24s);
        events.ScheduleEvent(EVENT_TORMENT, 30s);
    }

    // The Engine takes it away when the fight is lost.
    void EnterEvadeMode(EvadeReason why) override
    {
        if (instance->GetBossState(DATA_DESOLATE_HOST) != IN_PROGRESS)
            ToSHelperAI::EnterEvadeMode(why);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*mask*/) override
    {
        ShareSoul(me, attacker, damage);
    }

    void JustDied(Unit* /*killer*/) override
    {
        Say(me, TEXT_HOST_DEATH);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    }

    void OnSpellCast(SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id == SpellFor(me, SPELL_SUNDERING_DOOM))
            BringDoom(REALM_CORPOREAL, SPELL_SUNDERING_DOOM_SHARED, SPELL_SUNDERING_DOOM_FAR);
        else if (spellInfo->Id == SpellFor(me, SPELL_DOOMED_SUNDERING))
            BringDoom(REALM_SPIRIT, SPELL_DOOMED_SUNDERING_SHARED, SPELL_DOOMED_SUNDERING_FAR);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_SUNDERING_DOOM:
                    DoCastSelf(SPELL_SUNDERING_DOOM);
                    events.Repeat(26s);
                    break;
                case EVENT_DOOMED_SUNDERING:
                    DoCastSelf(SPELL_DOOMED_SUNDERING);
                    events.Repeat(26s);
                    break;
                case EVENT_TORMENT:
                    AddTorment(1);
                    events.Repeat(20s);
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
    void AddTorment(uint8 stacks)
    {
        if (Aura* torment = me->AddAura(SpellFor(me, SPELL_TORMENT_OF_THE_HOST), me))
            if (stacks > 1)
                torment->ModStackAmount(stacks - 1);
    }

    // One realm shares a blow near the Host, the other gets a fifth less of its own blow for every five yards.
    void BringDoom(SoulRealm sharingRealm, uint32 sharedSpell, uint32 farSpell)
    {
        std::vector<Player*> sharers;
        std::vector<Player*> others;
        for (Player* player : GetFighters(me->GetMap(), ArenaCenter, ArenaRadius))
            if (!IsIn(player, sharingRealm))
                others.push_back(player);
            else if (player->IsWithinDist2d(me, NearTheHost))
                sharers.push_back(player);

        ShowBlast(me, me->GetPosition(), sharedSpell);
        if (sharers.empty())
            AddTorment(5);

        int32 const share = sharers.empty() ? 0 : ValueOf(me, sharedSpell) / int32(sharers.size());
        for (Player* player : sharers)
            StrikeFor(me, player, sharedSpell, SpareBot(player, share, 15));
        for (Player* player : others)
        {
            float const factor = 1.0f - std::min(0.9f, player->GetExactDist2d(me) * 0.04f);
            StrikeSparing(me, player, farSpell, 12, factor);
        }
    }

    InstanceScript* const instance;
};

// 118701 - Spiritual Font: whoever stands in it for a moment goes over into the other realm.
struct npc_tos_spiritual_font_dc : public ScriptedAI
{
    npc_tos_spiritual_font_dc(Creature* creature) : ScriptedAI(creature)
    {
        MakeProp(me);
        ShowLook(me, SPELL_FONT_LOOK);
        scheduler.Schedule(1s, [this](TaskContext context)
        {
            WatchPlayers();
            context.Repeat(1s);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }

private:
    void WatchPlayers()
    {
        InstanceScript* instance = me->GetInstanceScript();
        if (instance->GetBossState(DATA_DESOLATE_HOST) == DONE)
        {
            me->DespawnOrUnsummon();
            return;
        }

        GuidSet waiting;
        for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), 2.5f))
        {
            if (IsBot(player) || HasAuraFor(player, SPELL_SOUL_TRANSFER) || HasAuraFor(player, SPELL_SOULBIND_AURA)
                || HasAuraFor(player, SPELL_SPIRIT_CHAINS) || HasAuraFor(player, SPELL_SPEAR_OF_ANGUISH_ABSORB))
                continue;

            if (!_waiting.count(player->GetGUID()))
            {
                waiting.insert(player->GetGUID());
                continue;
            }

            HoldAura(me, player, SPELL_SOUL_TRANSFER, 8s);
            SoulRealm const goal = HasAuraFor(player, SPELL_SPIRIT_REALM) ? REALM_CORPOREAL : REALM_SPIRIT;
            if (instance->GetBossState(DATA_DESOLATE_HOST) == IN_PROGRESS)
                EnterRealm(player, goal);
            else
                ShowRealm(player, goal);
        }
        _waiting = std::move(waiting);
    }

    GuidSet _waiting;
};

// 118715 - Reanimated Templar
struct npc_tos_reanimated_templar_dc : public ServantAI
{
    npc_tos_reanimated_templar_dc(Creature* creature) : ServantAI(creature) { }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*mask*/) override
    {
        CloseCage(damage);
    }

    void OnSpellCast(SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id == SpellFor(me, LOOK_RUPTURING_SLAM))
            events.ScheduleEvent(EVENT_RUPTURES, 100ms);
    }

protected:
    void StartEvents() override
    {
        events.ScheduleEvent(EVENT_RUPTURING_SLAM, 12s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        if (eventId == EVENT_RUPTURING_SLAM)
        {
            DoCastSelf(LOOK_RUPTURING_SLAM);
            events.Repeat(22s);
            return;
        }

        // The look of the ruptures goes with them, not with him.
        HideLook(me, LOOK_RUPTURING_SLAM);
        Position const from = me->GetPosition();
        for (uint8 i = 0; i < 4; ++i)
        {
            float const angle = from.GetOrientation() + float(i) * float(M_PI_2);
            Position start = from;
            start.SetOrientation(angle);
            SendWave(me, start, PointFrom(from, 40.0f, angle), 10.0f, 3.0f, LOOK_RUPTURING_SLAM,
                [from](Creature* templar, Player* player)
            {
                StrikeSparing(templar, player, SPELL_RUPTURING_SLAM_HIT, 8);
                if (!IsBot(player) && player->IsAlive())
                    player->KnockbackFrom(from.GetPositionX(), from.GetPositionY(), 6.0f, 8.0f);
            });
        }
    }
};

// 118728 - Ghastly Bonewarden
struct npc_tos_ghastly_bonewarden_dc : public ServantAI
{
    npc_tos_ghastly_bonewarden_dc(Creature* creature) : ServantAI(creature) { }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*mask*/) override
    {
        CloseCage(damage);
    }

protected:
    void StartEvents() override
    {
        events.ScheduleEvent(EVENT_GRASPING_DARKNESS, 4s);
    }

    void ExecuteEvent(uint32 /*eventId*/) override
    {
        for (Player* player : PickVictims(me, ArenaRadius, 1))
            DoCast(player, SPELL_GRASPING_DARKNESS);
        events.ScheduleEvent(EVENT_GRASPING_DARKNESS, 4s, 6s);
    }
};

// 118729 - Fallen Priestess
struct npc_tos_fallen_priestess_dc : public ServantAI
{
    npc_tos_fallen_priestess_dc(Creature* creature) : ServantAI(creature) { }

    // The scream goes on at five of its wounds: then it bursts and tears bones apart, in the other realm as well.
    void SpellHitTarget(Unit* target, SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id != SpellFor(me, SPELL_SHATTERING_SCREAM_HIT) || !target->IsPlayer())
            return;

        Aura* wounds = GetAuraFor(target, SPELL_SHATTERING_SCREAM_HIT);
        if (!wounds || wounds->GetStackAmount() < 5)
            return;

        wounds->Remove();
        Position const place = target->GetPosition();
        ShowBlast(me, place, SPELL_SHATTERING_EXPLOSION);
        for (Player* player : GetFighters(me->GetMap(), place, 5.0f))
            StrikeFor(me, player, SPELL_SHATTERING_EXPLOSION,
                SpareBot(player, ValueOf(me, SPELL_SHATTERING_EXPLOSION, EFFECT_2), 8));
        for (uint32 entry : { NPC_REANIMATED_TEMPLAR, NPC_GHASTLY_BONEWARDEN })
        {
            std::list<Creature*> servants;
            me->GetCreatureListWithEntryInGrid(servants, entry, 2.0f * ArenaRadius);
            for (Creature* servant : servants)
                if (servant->IsWithinDist2d(&place, 8.0f))
                    RemoveAuraFor(servant, SPELL_BONECAGE_ARMOR);
        }
    }

protected:
    void StartEvents() override
    {
        events.ScheduleEvent(EVENT_SHATTERING_SCREAM, 4s);
        events.ScheduleEvent(EVENT_SPIRIT_CHAINS, 14s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        for (Player* player : PickVictims(me, ArenaRadius, 1))
        {
            me->SetFacingToObject(player);
            DoCast(player, eventId == EVENT_SHATTERING_SCREAM ? SPELL_SHATTERING_SCREAM : SPELL_SPIRIT_CHAINS);
        }

        if (eventId == EVENT_SHATTERING_SCREAM)
            events.ScheduleEvent(EVENT_SHATTERING_SCREAM, 12s, 17s);
        else
            events.ScheduleEvent(EVENT_SPIRIT_CHAINS, 14s);
    }
};

// 118730 - Soul Residue: creeps after one player, leaves rot on its way and bursts when it dies.
struct npc_tos_soul_residue_dc : public ServantAI
{
    npc_tos_soul_residue_dc(Creature* creature) : ServantAI(creature)
    {
        me->SetSpeed(MOVE_RUN, 0.5f, true);
    }

    void JustDied(Unit* /*killer*/) override
    {
        if (Player* target = GetFighter(me, _target))
            RemoveAuraFor(target, SPELL_FIXATE, me->GetGUID());
        ShowBlast(me, me->GetPosition(), SPELL_SOUL_ERUPTION);
        for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), 5.0f))
            if (player->InSamePhase(me))
                StrikeSparing(me, player, SPELL_SOUL_ERUPTION, 6);
    }

protected:
    void StartEvents() override
    {
        events.ScheduleEvent(EVENT_FIXATE, 1s);
        events.ScheduleEvent(EVENT_SOUL_ROT, 4s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        if (eventId == EVENT_FIXATE)
        {
            Player* target = GetFighter(me, _target);
            if (!target || !target->InSamePhase(me))
            {
                if (target)
                    RemoveAuraFor(target, SPELL_FIXATE, me->GetGUID());
                std::vector<Player*> const targets = PickCarriers(me, ArenaRadius, 1);
                target = targets.empty() ? nullptr : targets.front();
                _target = target ? target->GetGUID() : ObjectGuid::Empty;
                if (target)
                    me->GetThreatMgr().AddThreat(target, 100000.0f, nullptr, true, true);
            }

            if (target)
            {
                HoldAura(me, target, SPELL_FIXATE, 5s);
                me->GetThreatMgr().MatchUnitThreatToHighestThreat(target);
            }
            events.ScheduleEvent(EVENT_FIXATE, 2s);
            return;
        }

        if (me->isMoving())
            if (Creature* rot = PlacePool(me, me->GetPosition(), 2.5f, 12s, VISUAL_DARK_ZONE, SPELL_SOUL_ROT, 3))
                rot->SetObjectScale(0.5f);
        events.ScheduleEvent(EVENT_SOUL_ROT, 4s);
    }

private:
    ObjectGuid _target;
};

void AddSC_boss_desolate_host_dc()
{
    RegisterToSCreatureAI(boss_engine_of_souls_dc);
    RegisterToSCreatureAI(boss_soul_queen_dejahna_dc);
    RegisterToSCreatureAI(npc_tos_desolate_host_dc);
    RegisterToSCreatureAI(npc_tos_spiritual_font_dc);
    RegisterToSCreatureAI(npc_tos_reanimated_templar_dc);
    RegisterToSCreatureAI(npc_tos_ghastly_bonewarden_dc);
    RegisterToSCreatureAI(npc_tos_fallen_priestess_dc);
    RegisterToSCreatureAI(npc_tos_soul_residue_dc);
}
