/*
 * Dark Chaos - what a player has placed or summoned and takes along to another layer (MapLayerMgr.h): campfires, traps,
 * tables and portals, totems, companions, guardians and the creatures of a quest.
 *
 * Nothing of a layer can enter another one, so each thing leaves its layer and is made anew on the other one, at the
 * same place and with the time that was left. A script begins anew. The permanent pet has its own way
 * (MapLayerMgr::UpdatePetReturns), and what lies on the ground for seconds only, such as a Consecration, ends.
 *
 * World thread only, while no map is updated.
 */

#ifndef DC_MAP_LAYER_BELONGINGS_H
#define DC_MAP_LAYER_BELONGINGS_H

#include "Define.h"
#include "GameObjectData.h"
#include "Optional.h"
#include "Position.h"
#include "TemporarySummon.h"
#include <G3D/Quat.h>
#include <vector>

class GameObject;
class Player;

namespace DarkChaos::MapLayer
{
    // A portal nearby that the player may use: the own one or that of somebody in the group
    [[nodiscard]] bool HasPortalNearby(Player const* player);

    // A scripted creature nearby that the player has summoned, mostly for a quest. It would begin anew.
    [[nodiscard]] bool HasSceneNearby(Player const* player);

    class Belongings
    {
    public:
        // Before the player leaves the layer: remembers everything in sight that can come along and removes it.
        void Take(Player* player);

        // After the arrival
        void Place(Player* player) const;

    private:
        struct Thing
        {
            uint32 entry = 0;
            Position offset;                    // from the player, whose ship may be a bit further on the other layer
            G3D::Quat rotation;
            uint32 phaseMask = 0;
            GOState state = GO_STATE_READY;
            uint32 artKit = 0;
            uint32 animProgress = 0;
            uint32 spellId = 0;
            uint32 uses = 0;
            int32 timeLeft = 0;                 // seconds, 0 = without end
            bool isListed = false;              // goes when its owner goes (Unit::AddGameObject)
            Optional<uint8> slot;               // Unit::m_ObjectSlot
        };

        struct Summon
        {
            uint32 entry = 0;
            Position offset;
            SummonPropertiesEntry const* properties = nullptr;
            TempSummonType type = TEMPSUMMON_MANUAL_DESPAWN;
            uint32 spellId = 0;
            uint32 phaseMask = 0;
            uint32 timeLeft = 0;                // ms, 0 = without end
            uint8 level = 0;
            uint32 health = 0;
            uint32 maxHealth = 0;
            uint32 power = 0;
            float followAngle = 0.0f;
            bool isPersonal = false;            // nobody else sees it
            bool isAlly = false;                // has the player as owner without being a minion
        };

        static Position GetOffset(Player const* player, WorldObject const* object);
        void TakeThing(Player* player, GameObject* object);
        void TakeSummon(Player* player, TempSummon* summon);
        static void PlaceThing(Player* player, Thing const& thing);
        static void PlaceSummon(Player* player, Summon const& summon);

        std::vector<Thing> _things;
        std::vector<Summon> _summons;
    };
}

#endif
