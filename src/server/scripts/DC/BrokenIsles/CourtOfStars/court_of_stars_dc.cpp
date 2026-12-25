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
 * Court of Stars (map 1571): the way over the canal, Ly'leth's mask, the guests, the spy and the things that help.
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/CourtofStars/boss_patrol_captain_gerdo.cpp for the canal and
 * boss_advisor_melandrus.cpp for the guests). LegionCore is GPL-2.0-or-later.
 *
 *   npc_cos_signal_lantern             creature 105729
 *   npc_cos_nightborne_boat            creature 107141
 *   npc_cos_lyleth                     creature 106468
 *   npc_cos_suspicious_noble           creature 107435
 *   npc_cos_gerenth_the_vile           creature 108151
 *   npc_cos_diversion                  creatures 105117, 105157, 105160, 105215, 105249, 106024, 106110, 106112, 106113
 *
 * DC deltas vs LegionCore:
 *   * The boat comes, but nobody has to sit in it: a few seconds after the lantern everybody on this shore is on the
 *     other side, as far on as the group has come. Bots alone need no lantern.
 *   * The spy walks away as in Legion while a human is there; bots alone find them out and fight where they stand.
 *     The guest stays as an unseen spawn and Gerenth the Vile is a creature of his own, so that a restart
 *     between the two starts the search again and the terrace never stays shut.
 *   * A wrong word costs the mask: the player is outside after four seconds and Ly'leth has a new one.
 *   * The things that need a class or a profession in Legion work for everybody who is not fighting; their blessings
 *     hold only inside (spell_area).
 */

#include "InstanceScript.h"
#include "ObjectAccessor.h"
#include "PassiveAI.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "../../Pandaria/pandaria_script_helpers.h"
#include "court_of_stars_dc.h"
#include <list>

namespace CourtOfStars::Party
{
enum Texts
{
    // Suspicious Noble
    SAY_NOBLE_INDIGNANT             = 0,
    SAY_SPY_FOLLOW_ME               = 1,
    SAY_SPY_FIGHT                   = 2,

    // Wounded Nightborne Civilian and the statue
    SAY_LURE                        = 3
};

enum Spells
{
    SPELL_RIGHTEOUS_INDIGNATION     = 213304,

    // Gerenth the Vile
    SPELL_CARRION_SWARM             = 214688,
    SPELL_CRIPPLE                   = 214690,
    SPELL_SHADOW_BOLT_VOLLEY        = 214692,

    // blessings for the whole group
    SPELL_FEL_ORB                   = 211081,
    SPELL_FLOWING_WATERS            = 211084,
    SPELL_ARCANE_INFUSION           = 211093,
    SPELL_SUCCULENT_CUISINE         = 211102
};

// The canal: whoever stands north of this line has not crossed yet.
float const ShoreLine = 3740.0f;

Position const Landing         = { 966.00f, 3467.00f, 2.00f, 4.70f };
Position const LandingPlaza    = { 1056.41f, 3454.71f, 22.40f, 0.96f };     // Gerdo is dead
Position const LandingQuarter  = { 1111.09f, 3480.81f, 19.84f, 4.48f };     // Talixae is dead

std::vector<Position> const BoatArrival =
{
    { 972.88f, 3807.10f, 0.0f }, { 984.36f, 3792.25f, 0.0f }, { 991.35f, 3779.85f, 0.0f }, { 1007.58f, 3778.13f, 0.0f }
};

std::vector<Position> const BoatDeparture =
{
    { 1022.07f, 3762.41f, 0.0f }, { 1018.21f, 3741.99f, 0.0f }, { 1010.02f, 3725.37f, 0.0f },
    { 1005.50f, 3696.37f, 0.0f }
};

Position const BoatStart = { 967.55f, 3814.90f, 0.0f, 5.30f };

// 105729 - Signal Lantern
struct npc_cos_signal_lantern : public NullCreatureAI
{
    npc_cos_signal_lantern(Creature* creature) : NullCreatureAI(creature), _instance(creature->GetInstanceScript()) { }

    void sGossipSelect(Player* player, uint32 /*menuId*/, uint32 /*option*/) override
    {
        CloseGossipMenuFor(player);
        CallBoat();
    }

    void UpdateAI(uint32 diff) override
    {
        _time += diff;
        if (_time < 1 * IN_MILLISECONDS)
            return;

        _time = 0;
        if (_boatTime)
        {
            if (!--_boatTime)
                CrossOver();
            return;
        }

        // Bots do not signal: they get the boat when no human is left on this shore.
        bool hasBot = false;
        for (Player const* player : GetShore())
        {
            if (!IsBot(player))
            {
                _wait = 0;
                return;
            }

            hasBot = true;
        }

        _wait = hasBot ? _wait + 1 : 0;
        if (_wait >= 10)
            CallBoat();
    }

private:
    std::vector<Player*> GetShore() const
    {
        std::vector<Player*> players = GetFighters(me->GetMap());
        std::erase_if(players, [](Player const* player) { return player->GetPositionY() < ShoreLine; });
        return players;
    }

    void CallBoat()
    {
        if (_boatTime)
            return;

        _wait = 0;
        _boatTime = 8;
        if (Creature* boat = me->SummonCreature(NPC_NIGHTBORNE_BOAT, BoatStart, TEMPSUMMON_TIMED_DESPAWN,
            25 * IN_MILLISECONDS))
        {
            _boat = boat->GetGUID();
            FollowPoints(boat, BoatArrival, FORCED_MOVEMENT_RUN);
        }
    }

    void CrossOver()
    {
        bool const isPastTalixae = _instance && _instance->IsBossDone(DATA_TALIXAE);
        bool const isPastGerdo = _instance && _instance->IsBossDone(DATA_GERDO);
        MovePlayers(GetShore(), isPastTalixae ? LandingQuarter : isPastGerdo ? LandingPlaza : Landing);

        if (Creature* boat = ObjectAccessor::GetCreature(*me, _boat))
            FollowPoints(boat, BoatDeparture, FORCED_MOVEMENT_RUN);
    }

    InstanceScript* _instance;
    ObjectGuid _boat;
    uint32 _time = 0;
    uint32 _wait = 0;
    uint32 _boatTime = 0;
};

// 107141 - Nightborne Boat: something to look at.
struct npc_cos_nightborne_boat : public NullCreatureAI
{
    npc_cos_nightborne_boat(Creature* creature) : NullCreatureAI(creature) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
        me->RemoveNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
    }

    void UpdateAI(uint32 /*diff*/) override { }
};

// 106468 - Ly'leth Lunastre: has a mask for everybody. The instance shows them when Talixae is dead.
struct npc_cos_lyleth : public NullCreatureAI
{
    npc_cos_lyleth(Creature* creature) : NullCreatureAI(creature), _instance(creature->GetInstanceScript()) { }

    void sGossipSelect(Player* player, uint32 /*menuId*/, uint32 /*option*/) override
    {
        CloseGossipMenuFor(player);
        player->CastSpell(player, SPELL_MASQUERADE, true);
    }

    void UpdateAI(uint32 diff) override
    {
        _time += diff;
        if (_time < 1 * IN_MILLISECONDS)
            return;

        _time = 0;
        if (!_instance || !_instance->IsBossDone(DATA_TALIXAE) || _instance->IsBossDone(DATA_SPY))
            return;

        for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), 20.0f, 6.0f))
            if (IsBot(player) && !player->IsInCombat() && !player->HasAura(SPELL_MASQUERADE))
                player->CastSpell(player, SPELL_MASQUERADE, true);
    }

private:
    InstanceScript* _instance;
    uint32 _time = 0;
};

// Four ways out of the hall, by where the spy stood.
std::vector<Position> const WayLowerSouth =
{
    { 980.76f, 3180.70f, 22.58f }, { 991.48f, 3188.57f, 22.57f }, { 999.55f, 3187.57f, 22.57f },
    { 999.88f, 3176.91f, 26.54f }, { 997.89f, 3171.77f, 28.69f }, { 991.59f, 3163.53f, 28.99f },
    { 980.35f, 3157.38f, 32.15f }, { 967.32f, 3153.04f, 40.72f }, { 958.13f, 3152.97f, 47.12f },
    { 951.60f, 3153.82f, 49.62f }, { 948.12f, 3145.46f, 52.25f }, { 947.80f, 3140.84f, 52.25f },
    { 958.78f, 3136.41f, 52.25f }, { 980.85f, 3139.40f, 52.25f }, { 1002.73f, 3149.54f, 52.25f },
    { 1011.94f, 3145.65f, 52.37f }, { 1018.21f, 3139.09f, 53.14f }, { 1023.50f, 3133.56f, 54.77f },
    { 1053.32f, 3103.17f, 54.89f }
};

std::vector<Position> const WayLowerNorth =
{
    { 962.93f, 3211.19f, 22.57f }, { 967.76f, 3217.97f, 22.57f }, { 960.85f, 3223.60f, 22.67f },
    { 947.48f, 3221.24f, 28.85f }, { 935.62f, 3211.66f, 28.97f }, { 930.41f, 3199.29f, 35.66f },
    { 929.73f, 3185.97f, 44.64f }, { 929.84f, 3177.99f, 49.64f }, { 927.54f, 3172.84f, 49.61f },
    { 922.10f, 3169.19f, 52.25f }, { 914.37f, 3173.08f, 52.25f }, { 912.62f, 3186.71f, 52.25f },
    { 914.03f, 3197.71f, 52.25f }, { 918.66f, 3210.28f, 52.25f }, { 923.18f, 3222.55f, 52.25f },
    { 923.17f, 3233.46f, 52.33f }, { 908.45f, 3247.14f, 54.77f }, { 879.15f, 3277.16f, 54.89f }
};

std::vector<Position> const WayUpperNorth =
{
    { 921.60f, 3170.39f, 52.25f }, { 914.60f, 3174.80f, 52.25f }, { 913.82f, 3190.41f, 52.25f },
    { 916.71f, 3203.92f, 52.25f }, { 924.31f, 3222.45f, 52.25f }, { 926.57f, 3230.62f, 52.25f },
    { 917.44f, 3238.69f, 52.27f }, { 906.96f, 3248.83f, 54.77f }, { 878.78f, 3277.38f, 54.89f }
};

std::vector<Position> const WayUpperSouth =
{
    { 946.09f, 3142.37f, 52.25f }, { 962.81f, 3137.76f, 52.25f }, { 978.08f, 3138.97f, 52.25f },
    { 992.54f, 3144.71f, 52.25f }, { 1003.19f, 3150.77f, 52.25f }, { 1009.82f, 3146.00f, 52.33f },
    { 1014.92f, 3141.57f, 52.27f }, { 1023.65f, 3132.91f, 54.77f }, { 1054.00f, 3102.59f, 54.89f }
};

// 107435 - Suspicious Noble: sixteen guests, one of them is the spy.
struct npc_cos_suspicious_noble : public NullCreatureAI
{
    npc_cos_suspicious_noble(Creature* creature) : NullCreatureAI(creature),
        _instance(creature->GetInstanceScript()) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        if (!_instance)
            return;

        uint32 const place = FindPlace(SpyPlaces, me);
        if (place < SpyPlaceCount)
            me->AddAura(_instance->GetData(DATA_COSTUME_FIRST + place), me);
    }

    void sGossipHello(Player* player) override
    {
        if (!CanAccuse(player))
            CloseGossipMenuFor(player);
    }

    void sGossipSelect(Player* player, uint32 /*menuId*/, uint32 /*option*/) override
    {
        CloseGossipMenuFor(player);
        if (!CanAccuse(player) || !_instance)
            return;

        if (FindPlace(SpyPlaces, me) == _instance->GetData(DATA_SPY_PLACE))
        {
            Reveal(player);
            return;
        }

        DCPandaria::SayIfText(me, SAY_NOBLE_INDIGNANT, player);
        player->CastSpell(player, SPELL_RIGHTEOUS_INDIGNATION, true);
        _accusers.push_back({ player->GetGUID(), 4 * IN_MILLISECONDS });
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_REVEAL)
            Reveal(nullptr);
    }

    void UpdateAI(uint32 diff) override
    {
        SendAccusersOut(diff);

        if (_step == SPY_HIDDEN)
            return;

        _time += diff;
        switch (_step)
        {
            case SPY_WALKING:
                // The way is over, or something holds the spy up.
                if ((_time > 2 * IN_MILLISECONDS && !IsFollowingPoints(me)) || _time > 2 * MINUTE * IN_MILLISECONDS)
                    TurnIntoGerenth();
                break;
            case SPY_GONE:
                if (_time < 5 * IN_MILLISECONDS)
                    break;
                _time = 0;
                LookAfterGerenth();
                break;
            default:
                break;
        }
    }

private:
    enum Step : uint8
    {
        SPY_HIDDEN,
        SPY_WALKING,
        SPY_GONE
    };

    struct Accuser
    {
        ObjectGuid Guid;
        uint32 Time;
    };

    bool CanAccuse(Player const* player) const
    {
        return _step == SPY_HIDDEN && _instance && !_instance->IsBossDone(DATA_SPY)
            && player->HasAura(SPELL_MASQUERADE) && !player->HasAura(SPELL_RIGHTEOUS_INDIGNATION);
    }

    void SendAccusersOut(uint32 diff)
    {
        std::vector<Player*> out;
        std::erase_if(_accusers, [&](Accuser& accuser)
        {
            if (accuser.Time > diff)
            {
                accuser.Time -= diff;
                return false;
            }

            Player* player = ObjectAccessor::GetPlayer(*me, accuser.Guid);
            if (player && CanFight(player) && !_instance->IsBossDone(DATA_SPY))
                out.push_back(player);

            return true;
        });

        for (Player* player : out)
            player->RemoveAurasDueToSpell(SPELL_MASQUERADE);

        MovePlayers(out, EstateGate);
    }

    void Reveal(Player* finder)
    {
        if (_step != SPY_HIDDEN || !_instance || _instance->IsBossDone(DATA_SPY))
            return;

        _time = 0;
        me->RemoveNpcFlag(UNIT_NPC_FLAG_GOSSIP);

        // Bots alone would lose sight of them.
        if (!HasHuman(me->GetMap()))
        {
            TurnIntoGerenth();
            return;
        }

        DCPandaria::SayIfText(me, SAY_SPY_FOLLOW_ME, finder);
        _step = SPY_WALKING;
        me->SetWalk(false);

        bool const isUpstairs = me->GetPositionZ() > 48.0f;
        if (isUpstairs)
            FollowPoints(me, me->GetPositionY() > 3160.8f ? WayUpperNorth : WayUpperSouth, FORCED_MOVEMENT_NONE);
        else
            FollowPoints(me, me->GetPositionY() > 3189.2f ? WayLowerNorth : WayLowerSouth, FORCED_MOVEMENT_NONE);
    }

    void TurnIntoGerenth()
    {
        DCPandaria::SayIfText(me, SAY_SPY_FIGHT);
        _step = SPY_GONE;
        _time = 0;

        if (Creature* gerenth = me->SummonCreature(NPC_GERENTH_THE_VILE, me->GetPosition(),
            TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10 * MINUTE * IN_MILLISECONDS))
        {
            _gerenth = gerenth->GetGUID();
            SendGerenth(gerenth);
        }

        // The guest is only unseen: after a restart the search starts again.
        me->SetVisible(false);
    }

    // Bots alone wait in the hall, but its other end is 41 yd away and half of the guests stand a floor above it.
    // Gerenth goes to them then, and does so again when they are back after a lost fight.
    void SendGerenth(Creature* gerenth)
    {
        std::vector<Player*> players = GetFighters(me->GetMap(), gerenth->GetPosition(), 40.0f, 8.0f);
        if (players.empty() && !HasHuman(me->GetMap()))
        {
            players = GetFighters(me->GetMap(), HallCenter, 75.0f);
            if (!players.empty())
            {
                Position const place = players.front()->GetPosition();
                gerenth->SetHomePosition(place);
                gerenth->NearTeleportTo(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(),
                    place.GetOrientation());
            }
        }

        if (!players.empty() && gerenth->IsAIEnabled)
            gerenth->AI()->AttackStart(players.front());
    }

    // Should Gerenth be gone without having been beaten, the guest is back.
    void LookAfterGerenth()
    {
        if (!_instance || _instance->IsBossDone(DATA_SPY))
            return;

        Creature* gerenth = ObjectAccessor::GetCreature(*me, _gerenth);
        if (gerenth && gerenth->IsAlive())
        {
            if (!gerenth->IsInCombat() && !gerenth->IsInEvadeMode() && !HasHuman(me->GetMap()))
                SendGerenth(gerenth);
            return;
        }

        _step = SPY_HIDDEN;
        me->StopMoving();
        me->NearTeleportTo(me->GetHomePosition().GetPositionX(), me->GetHomePosition().GetPositionY(),
            me->GetHomePosition().GetPositionZ(), me->GetHomePosition().GetOrientation());
        me->SetNpcFlag(UNIT_NPC_FLAG_GOSSIP);
        me->SetVisible(true);
    }

    InstanceScript* _instance;
    std::vector<Accuser> _accusers;
    ObjectGuid _gerenth;
    Step _step = SPY_HIDDEN;
    uint32 _time = 0;
};

// 108151 - Gerenth the Vile: his death opens the Skyward Terrace.
struct npc_cos_gerenth_the_vile : public BossAI
{
    enum GerenthEvents
    {
        EVENT_CARRION_SWARM         = 1,
        EVENT_CRIPPLE,
        EVENT_SHADOW_BOLT_VOLLEY
    };

    npc_cos_gerenth_the_vile(Creature* creature) : BossAI(creature, DATA_SPY)
    {
        MakeSteadfast(me);
    }

    void Reset() override
    {
        _Reset();
        _aimed.Stop(me);
    }

    void JustEngagedWith(Unit* who) override
    {
        _JustEngagedWith(who);
        events.ScheduleEvent(EVENT_CARRION_SWARM, 5s);
        events.ScheduleEvent(EVENT_CRIPPLE, 9s);
        events.ScheduleEvent(EVENT_SHADOW_BOLT_VOLLEY, 12s);
    }

    void DamageDealt(Unit* victim, uint32& damage, DamageEffectType type, SpellSchoolMask /*mask*/) override
    {
        SpareBot(victim, damage, type);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (_aimed.IsRunning(me) || me->HasUnitState(UNIT_STATE_CASTING))
            return;

        switch (events.ExecuteEvent())
        {
            case EVENT_CARRION_SWARM:
                if (Unit* victim = me->GetVictim())
                    _aimed.Start(me, victim, SPELL_CARRION_SWARM);
                events.ScheduleEvent(EVENT_CARRION_SWARM, 14s);
                return;
            case EVENT_CRIPPLE:
                DoCastVictim(SPELL_CRIPPLE);
                events.ScheduleEvent(EVENT_CRIPPLE, 20s);
                return;
            case EVENT_SHADOW_BOLT_VOLLEY:
                DoCastSelf(SPELL_SHADOW_BOLT_VOLLEY);
                events.ScheduleEvent(EVENT_SHADOW_BOLT_VOLLEY, 18s);
                return;
            default:
                break;
        }

        DoMeleeAttackIfReady();
    }

private:
    AimedCast _aimed;
};

// Things in the streets that help whoever finds them; each works once.
struct npc_cos_diversion : public NullCreatureAI
{
    npc_cos_diversion(Creature* creature) : NullCreatureAI(creature), _instance(creature->GetInstanceScript()) { }

    void sGossipHello(Player* player) override
    {
        CloseGossipMenuFor(player);
        if (!player->IsInCombat())
            Use();
    }

    void UpdateAI(uint32 diff) override
    {
        if (_used)
            return;

        _time += diff;
        if (_time < 2 * IN_MILLISECONDS)
            return;

        _time = 0;
        if (HasHuman(me->GetMap()))
            return;

        for (Player const* player : GetFighters(me->GetMap(), me->GetPosition(), 12.0f, 6.0f))
            if (!player->IsInCombat())
            {
                Use();
                return;
            }
    }

private:
    void Use()
    {
        if (_used || !_instance)
            return;

        _used = true;
        me->RemoveNpcFlag(UNIT_NPC_FLAG_GOSSIP);

        switch (me->GetEntry())
        {
            case NPC_FLASK:
                _instance->StorePersistentData(PERSISTENT_FLASK_POISONED, 1);
                break;
            case NPC_POWER_CONDUIT:
                KillNear(NPC_GUARDIAN_CONSTRUCT, 40.0f, 10);
                break;
            case NPC_DISCARDED_JUNK:
                KillNear(NPC_FELBOUND_ENFORCER, 45.0f, 1);
                break;
            case NPC_FEL_ORB:
                Bless(SPELL_FEL_ORB);
                break;
            case NPC_REFRESHMENTS:
                Bless(SPELL_SUCCULENT_CUISINE);
                break;
            case NPC_MAGICAL_LANTERN:
                Bless(SPELL_ARCANE_INFUSION);
                break;
            case NPC_WATERLOGGED_SCROLL:
                Bless(SPELL_FLOWING_WATERS);
                break;
            case NPC_WOUNDED_CIVILIAN:
                Lure(PostOfCivilian);
                break;
            case NPC_STATUE:
                Lure(PostOfStatue);
                break;
            default:
                break;
        }
    }

    void Bless(uint32 spellId)
    {
        for (Player* player : GetFighters(me->GetMap()))
            player->AddAura(spellId, player);
    }

    void KillNear(uint32 entry, float range, uint32 count)
    {
        std::list<Creature*> creatures;
        me->GetCreatureListWithEntryInGrid(creatures, entry, range);
        creatures.sort(Acore::ObjectDistanceOrderPred(me));
        for (Creature* creature : creatures)
            if (creature->IsAlive() && !creature->IsInCombat() && count)
            {
                --count;
                creature->KillSelf();
            }
    }

    // One of Talixae's guards comes to have a look.
    void Lure(uint32 post)
    {
        DCPandaria::SayIfText(me, SAY_LURE);
        SendAction(_instance->GetCreature(DATA_TALIXAE), ACTION_GO_TO_POST + int32(post));
    }

    InstanceScript* _instance;
    uint32 _time = 0;
    bool _used = false;
};
}

void AddSC_court_of_stars_dc()
{
    using namespace CourtOfStars;
    using namespace CourtOfStars::Party;

    RegisterCOSCreatureAI(npc_cos_signal_lantern);
    RegisterCOSCreatureAI(npc_cos_nightborne_boat);
    RegisterCOSCreatureAI(npc_cos_lyleth);
    RegisterCOSCreatureAI(npc_cos_suspicious_noble);
    RegisterCOSCreatureAI(npc_cos_gerenth_the_vile);
    RegisterCOSCreatureAI(npc_cos_diversion);
}
