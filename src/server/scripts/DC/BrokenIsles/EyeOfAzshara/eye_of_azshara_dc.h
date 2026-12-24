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
 * Eye of Azshara (map 1456): ids, places, the instance AI factory and what several of its scripts share.
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/EyeofAzshara/) and ArgusCore 7.3.5
 * (src/server/scripts/BrokenIsles/EyeOfAzshara/, its timers). Both are GPL-2.0-or-later.
 */

#ifndef DEF_EYE_OF_AZSHARA_DC_H
#define DEF_EYE_OF_AZSHARA_DC_H

#include "CreatureAIImpl.h"
#include "GameObject.h"
#include "MotionMaster.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "../DarkheartThicket/legion_fight_helpers.h"
#include "../Common/legion_area_helpers.h"
#include <algorithm>
#include <cmath>
#include <vector>

namespace EyeOfAzshara
{
#define EOAScriptName "instance_eye_of_azshara"
constexpr char const* DataHeader = "EOA";

uint32 const EncounterCount = 5;
uint32 const MapEyeOfAzshara = 1456;
uint32 const ZoneEyeOfAzshara = 8040;

enum EOADataTypes
{
    // Encounters. Also the ObjectData types of the five bosses.
    DATA_PARJESH                = 0,
    DATA_HATECOIL               = 1,
    DATA_DEEPBEARD              = 2,
    DATA_SERPENTRIX             = 3,
    DATA_WRATH_OF_AZSHARA       = 4,

    // GetData
    DATA_STORM_AWAKE            = 10,           // 1 when the four others are dead
    DATA_ARCANISTS_DEAD         = 11,
    DATA_NAGAS_DEAD             = 12
};

enum EOAPersistentData
{
    PERSISTENT_ARCANISTS        = 0,            // how many of Hatecoil's Arcanists are dead
    PERSISTENT_NAGAS            = 1,            // one bit for each naga of the ritual

    PERSISTENT_COUNT
};

enum EOACreatures
{
    // Warlord Parjesh
    NPC_PARJESH                 = 91784,
    NPC_HATECOIL_SHELLBREAKER   = 97264,
    NPC_HATECOIL_CRESTRIDER     = 97269,

    // Lady Hatecoil
    NPC_LADY_HATECOIL           = 91789,
    NPC_HATECOIL_ARCANIST       = 97171,
    NPC_SALTSEA_GLOBULE         = 98293,
    NPC_MONSOON                 = 99852,

    // King Deepbeard
    NPC_DEEPBEARD               = 91797,
    NPC_QUAKE                   = 97916,
    NPC_CALL_THE_SEAS           = 97844,

    // Serpentrix
    NPC_SERPENTRIX              = 91808,
    NPC_BLAZING_HYDRA_SPAWN     = 97259,
    NPC_ARCANE_HYDRA_SPAWN      = 97260,

    // Wrath of Azshara
    NPC_WRATH_OF_AZSHARA        = 96028,
    NPC_MYSTIC_SSAVEH           = 98173,
    NPC_RITUALIST_LESHA         = 100248,
    NPC_CHANNELER_VARISZ        = 100249,
    NPC_BINDER_ASHIOI           = 100250,
    NPC_MYSTIC_TORNADO          = 97673,
    NPC_ARCANE_BOMB             = 97691,
    NPC_TIDAL_WAVE              = 97739,
    NPC_TIDESTONE               = 106780,

    // On the way
    NPC_HATECOIL_WRANGLER       = 100216,
    NPC_CREDIT_ENTERED          = 106847
};

enum EOAGameObjects
{
    GO_SAND_DUNE                = 244690,
    GO_BUBBLE                   = 240788,
    GO_DEEPBEARD_WATER_1        = 246982,
    GO_DEEPBEARD_WATER_2        = 246983
};

enum EOAQuests
{
    QUEST_WRATH_OF_AZSHARA      = 38286
};

enum EOAActions
{
    ACTION_ARCANIST_DIED        = 1,
    ACTION_NAGA_DIED            = 2,
    ACTION_STORM_AWAKES         = 3
};

Position const ParjeshCenter    = { -3682.64f, 4417.02f, 32.44f, 0.0f };
Position const HatecoilCenter   = { -3443.38f, 4590.50f,  0.0f,  0.0f };
Position const DeepbeardCenter  = { -3454.89f, 4158.99f, 29.18f, 0.0f };
Position const SerpentrixCenter = { -3250.7f,  4429.4f,  -2.8f,  0.0f };
Position const WrathCenter      = { -3487.3f,  4385.6f,  -3.6f,  0.0f };

template <class AI, class T>
inline AI* GetEOAAI(T* obj)
{
    return GetInstanceAI<AI>(obj, EOAScriptName);
}

#define RegisterEOACreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetEOAAI)

// The ground under a place, or the given height when the map has none there.
inline Position OnGround(WorldObject const* object, float x, float y, float z, float angle = 0.0f)
{
    float const ground = object->GetMapHeight(x, y, z + 5.0f);
    return { x, y, ground > INVALID_HEIGHT && std::fabs(ground - z) < 12.0f ? ground : z, angle };
}

inline Position OnGround(WorldObject const* object, Position const& center, float distance, float angle)
{
    return OnGround(object, center.GetPositionX() + distance * std::cos(angle),
        center.GetPositionY() + distance * std::sin(angle), center.GetPositionZ(), angle);
}

// What all five bosses have in common: a second clock that runs on while the boss casts, and the look whether the
// boss is still in the arena.
struct EOABossAI : public BossAI
{
    EOABossAI(Creature* creature, uint32 bossId) : BossAI(creature, bossId) { }

    void Reset() override
    {
        _Reset();
        beside.CancelAll();
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        beside.CancelAll();
    }

    void UpdateAI(uint32 diff) override
    {
        if (me->IsEngaged())
        {
            if (!CheckInRoom())
                return;

            beside.Update(diff);
        }

        BossAI::UpdateAI(diff);
    }

protected:
    // A player at random; the one who tanks only when there is nobody else.
    Unit* AnybodyButTheTank(float distance = 100.0f)
    {
        if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, distance, true, false))
            return target;

        return SelectTarget(SelectTargetMethod::Random, 0, distance, true);
    }

    // The living creatures of one entry that this boss has called.
    std::vector<Creature*> Called(uint32 entry) const
    {
        std::vector<Creature*> creatures;
        for (ObjectGuid const& guid : summons)
            if (Creature* creature = ObjectAccessor::GetCreature(*me, guid))
                if (creature->GetEntry() == entry && creature->IsAlive())
                    creatures.push_back(creature);

        return creatures;
    }

    TaskScheduler beside;
};
}

#endif // DEF_EYE_OF_AZSHARA_DC_H
