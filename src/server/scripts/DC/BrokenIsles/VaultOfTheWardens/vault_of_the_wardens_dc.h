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
 * Vault of the Wardens (map 1493): ids, places, the instance AI factory and what several of its scripts share.
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/VaultoftheWardens/). LegionCore is GPL-2.0-or-later.
 */

#ifndef DEF_VAULT_OF_THE_WARDENS_DC_H
#define DEF_VAULT_OF_THE_WARDENS_DC_H

#include "CreatureAIImpl.h"
#include "GameObject.h"
#include "GossipDef.h"
#include "MotionMaster.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "../DarkheartThicket/legion_fight_helpers.h"
#include "../Common/legion_area_helpers.h"
#include <algorithm>
#include <cmath>
#include <vector>

namespace VaultOfTheWardens
{
#define VOTWScriptName "instance_vault_of_the_wardens"
constexpr char const* DataHeader = "VOTW";

uint32 const EncounterCount = 6;
uint32 const MapVaultOfTheWardens = 1493;

enum VOTWDataTypes
{
    // Encounters. Also the ObjectData types of the five bosses.
    DATA_TIRATHON               = 0,
    DATA_TORMENTORUM            = 1,
    DATA_ASHGOLM                = 2,
    DATA_GLAZER                 = 3,
    DATA_CORDANA_SPIRIT         = 4,            // the Spirit of Vengeance before Cordana's door
    DATA_CORDANA                = 5,

    // SetData
    DATA_POOL_IMAGES            = 10,           // 0: the pictures over Tirathon's pool go out

    // Objects
    DATA_DRELANIM               = 20,
    DATA_ASHGOLM_ICICLES        = 21,
    DATA_CAGE_FIRST             = 30            // twelve cells: three each for orcs, mogu, void and corruption
};

enum VOTWCreatures
{
    // Glayvianna, Tirathon
    NPC_GLAYVIANNA              = 98177,
    NPC_TIRATHON                = 95885,
    NPC_TIRATHON_HATRED         = 96241,
    NPC_DRELANIM                = 99013,
    NPC_IMAGE_DRELANIM          = 99018,        // six pictures over the pool: three wardens, three prisoners
    NPC_IMAGE_TIRATHON          = 99198,
    NPC_IMAGE_MALACE            = 99870,
    NPC_IMAGE_MINDSLAYER        = 99837,
    NPC_IMAGE_MARIN             = 99872,
    NPC_IMAGE_OZRUK             = 99806,

    // Inquisitor Tormentorum
    NPC_TORMENTORUM             = 96015,
    NPC_SHADOWMOON_WARLOCK      = 99704,
    NPC_FELGUARD_ANNIHILATOR    = 99644,
    NPC_SHADOWMOON_TECHNICIAN   = 99645,
    NPC_ENORMOUS_STONE_QUILEN   = 99675,
    NPC_MOGUSHAN_SECRET_KEEPER  = 99676,
    NPC_VOID_TOUCHED_JUGGERNAUT = 99655,
    NPC_DERANGED_MINDFLAYER     = 99657,
    NPC_FACELESS_VOIDCASTER     = 99651,
    NPC_LINGERING_CORRUPTION    = 99678,

    // Ash'golm
    NPC_ASHGOLM                 = 95886,
    NPC_EMBER                   = 99233,
    NPC_COUNTERMEASURES         = 99240,

    // Glazer
    NPC_GLAZER                  = 95887,
    NPC_LENS                    = 98082,
    NPC_GLAZER_BEAM             = 102310,

    // Cordana Felsong
    NPC_CORDANA                 = 95888,
    NPC_GLOWING_SENTRY          = 100525,
    NPC_GLOWING_SENTRY_ROOM     = 120300,
    NPC_ELUNES_LIGHT            = 103342,
    NPC_AVATAR_OF_VENGEANCE     = 100351,
    NPC_AVATAR_OF_SHADOW        = 104293,
    NPC_CREEPING_DOOM           = 100336,
    NPC_DRELANIM_OUTRO          = 103860,

    // On the way
    NPC_BARBED_SPIDERLING       = 97677,
    NPC_ARANASI_BROODMOTHER     = 97678,
    NPC_SPIRIT_OF_VENGEANCE     = 100364,
    NPC_SHADOW_HUNTER           = 98926,
    NPC_FEL_INFUSED_FURY        = 99956,
    NPC_IMMOLIANT_FURY          = 96584,
    NPC_FOUL_MOTHER             = 98533,
    NPC_BLAZING_IMP             = 98963,

    // DC's own invisible helpers: each wears the look of one area of the newer client
    NPC_AREA_GLAIVE             = 5900001,
    NPC_AREA_FEL_SEED           = 5900002,
    NPC_AREA_NIGHTMARE          = 5900003,
    NPC_AREA_RAZORS             = 5900004,
    NPC_AREA_LAVA               = 5900005,
    NPC_AREA_PULSE              = 5900006,
    NPC_AREA_SHADOWS            = 5900007,
    NPC_AREA_MOONGLAIVE         = 5900008,
    NPC_AREA_FEL_GLAIVE         = 5900009
};

enum VOTWGameObjects
{
    GO_TIRATHON_ENTRANCE        = 246055,
    GO_TIRATHON_EXIT_1          = 246053,
    GO_TIRATHON_EXIT_2          = 246054,
    GO_TIRATHON_FIREWALL_1      = 247081,
    GO_TIRATHON_FIREWALL_2      = 247082,
    GO_TORMENTORUM_NORTH_DOOR   = 246112,
    GO_CAGE_FIRST               = 246506,       // twelve cells in a row
    GO_ASHGOLM_ICICLES          = 246418,
    GO_ASHGOLM_BRIDGE           = 246057,
    GO_VOLCANO                  = 247010,
    GO_GLAZER_BRIDGE            = 246727,
    GO_CORDANA_DOOR             = 246049
};

enum VOTWActions
{
    ACTION_DRELANIM_ESCAPES     = 1,
    ACTION_DRELANIM_FREE        = 2,
    ACTION_CLICKED              = 3,
    ACTION_LIGHT_ON             = 4,            // a statue gets Elune's Light
    ACTION_LIGHT_OFF            = 5
};

enum VOTWSharedSpells
{
    SPELL_DUAL_WIELD            = 42459,

    // Elune's Light: what it shines on is no longer veiled
    SPELL_ELUNES_LIGHT          = 192656,       // on the player who carries it
    SPELL_ELUNES_LIGHT_TAKEN    = 197890,       // the moment they get it
    SPELL_ELUNES_LIGHT_SENTRY   = 197897,       // on a statue that has it
    SPELL_ELUNES_LIGHT_SENTRY_2 = 204294,
    SPELL_VEILED_IN_SHADOW      = 192750,
    SPELL_REVEALED              = 192752
};

float const LightRadius = 15.0f;

Position const TirathonCenter    = { 4300.0f,  -451.3f,   259.6f,  0.0f };
Position const TormentorumCenter = { 4451.12f, -451.92f,  118.86f, 0.0f };
Position const AshgolmCenter     = { 4239.14f, -451.33f,  105.95f, 0.0f };
Position const GlazerCenter      = { 4451.0f,  -673.3f,   117.15f, 0.0f };
Position const CordanaCenter     = { 4049.91f, -297.43f, -281.42f, 0.0f };

template <class AI, class T>
inline AI* GetVOTWAI(T* obj)
{
    return GetInstanceAI<AI>(obj, VOTWScriptName);
}

#define RegisterVOTWCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetVOTWAI)

// Lines that belong to one boss and are heard in another fight
enum VOTWSharedTexts
{
    // Tirathon
    SAY_TIRATHON_MY_PEOPLE      = 6,
    SAY_TIRATHON_MENTOR         = 7,
    SAY_TIRATHON_POOL           = 8,
    SAY_TIRATHON_SACRIFICE      = 9,

    // Drelanim
    SAY_DRELANIM_NO_CRIME       = 2
};

// Somebody who can click: a living player who is no bot.
inline bool HasPerson(Map* map)
{
    for (Player* player : DCLegionFight::LivingPlayers(map))
        if (!DCLegionFight::IsBot(player))
            return true;

    return false;
}

inline bool CarriesLight(Unit const* unit)
{
    return unit->HasAura(SPELL_ELUNES_LIGHT);
}

inline bool IsLightNear(WorldObject const* object, float radius = LightRadius)
{
    for (Player* player : DCLegionFight::LivingPlayersNear(object, radius))
        if (CarriesLight(player))
            return true;

    return false;
}

inline void GiveLight(Player* player)
{
    player->CastSpell(player, SPELL_ELUNES_LIGHT_TAKEN, true);
    player->AddAura(SPELL_ELUNES_LIGHT, player);
}

// Whoever carries the light, if anybody does.
inline Player* LightCarrier(Map* map)
{
    for (Player* player : DCLegionFight::LivingPlayers(map))
        if (CarriesLight(player))
            return player;

    return nullptr;
}

// The bot who takes what no person takes: never the one who tanks, a damage dealer before a healer.
inline Player* PickBot(Creature const* boss)
{
    Player* pick = nullptr;
    for (Player* player : DCLegionFight::LivingPlayersNear(boss, 80.0f))
    {
        if (!DCLegionFight::IsBot(player) || boss->GetVictim() == player)
            continue;

        pick = player;
        if (!player->HasHealSpec())
            break;
    }

    return pick;
}

// The living creatures of one entry that a boss has called.
inline std::vector<Creature*> SummonsOf(WorldObject const* owner, SummonList const& summons, uint32 entry)
{
    std::vector<Creature*> creatures;
    for (ObjectGuid const& guid : summons)
        if (Creature* creature = ObjectAccessor::GetCreature(*owner, guid))
            if (creature->GetEntry() == entry && creature->IsAlive())
                creatures.push_back(creature);

    return creatures;
}

// An area that flies. The core moves a creature in steps of up to 400 ms; at twelve yards a second a small area would
// jump over people. This one reckons where it is and looks at the whole way since the last look.
struct FlyingAreaAI : public DCLegionFight::AreaHelperAI
{
    FlyingAreaAI(Creature* creature, float radius, float speed)
        : AreaHelperAI(creature, radius, 1ms), _speed(speed), _before(creature->GetPosition()), _at(_before),
        _from(_before), _to(_before) { }

    // It has come to the end of a leg.
    virtual void OnArrived() { }

    bool IsInside(Player const* player) const override
    {
        float const x = _at.GetPositionX() - _before.GetPositionX();
        float const y = _at.GetPositionY() - _before.GetPositionY();
        float const length = x * x + y * y;
        float part = 0.0f;
        if (length > 0.0f)
            part = std::clamp(((player->GetPositionX() - _before.GetPositionX()) * x +
                (player->GetPositionY() - _before.GetPositionY()) * y) / length, 0.0f, 1.0f);
        float const nearestX = _before.GetPositionX() + part * x;
        float const nearestY = _before.GetPositionY() + part * y;
        return player->GetExactDist2d(nearestX, nearestY) <= GetRadius()
            && std::fabs(player->GetPositionZ() - _at.GetPositionZ()) < 8.0f;
    }

    void UpdateAI(uint32 diff) override
    {
        bool arrived = false;
        _before = _at;
        if (_length > 0.0f)
        {
            _flown += _speed * diff / IN_MILLISECONDS;
            float const part = std::min(_flown / _length, 1.0f);
            _at.Relocate(_from.GetPositionX() + part * (_to.GetPositionX() - _from.GetPositionX()),
                _from.GetPositionY() + part * (_to.GetPositionY() - _from.GetPositionY()),
                _from.GetPositionZ() + part * (_to.GetPositionZ() - _from.GetPositionZ()));
            if (part >= 1.0f)
            {
                _length = 0.0f;
                arrived = true;
            }
        }

        AreaHelperAI::UpdateAI(diff);
        if (arrived && me->IsInWorld())
            OnArrived();
    }

protected:
    void Fly(Position const& to)
    {
        _from = _at;
        _to = to;
        _flown = 0.0f;
        _length = std::max(_from.GetExactDist(&to), 0.1f);
        FlyTo(to, _speed);
    }

    // The end of a straight way ahead of it.
    [[nodiscard]] Position Ahead(float distance, float angle) const
    {
        return { _at.GetPositionX() + distance * std::cos(angle), _at.GetPositionY() + distance * std::sin(angle),
            _at.GetPositionZ(), angle };
    }

    [[nodiscard]] Position const& Place() const { return _at; }

private:
    float const _speed;
    Position _before;                           // at the last look
    Position _at;
    Position _from;
    Position _to;
    float _flown = 0.0f;
    float _length = 0.0f;                       // of this leg; 0 when it stands
};

// A creature that players click. No window opens; its AI hears who it was.
template <class AI>
class npc_votw_clickable : public CreatureScript
{
public:
    npc_votw_clickable(char const* name) : CreatureScript(name) { }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        CloseGossipMenuFor(player);
        if (creature->IsAIEnabled)
            creature->AI()->SetGUID(player->GetGUID(), ACTION_CLICKED);

        return true;
    }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetVOTWAI<AI>(creature);
    }
};
}

#endif // DEF_VAULT_OF_THE_WARDENS_DC_H
