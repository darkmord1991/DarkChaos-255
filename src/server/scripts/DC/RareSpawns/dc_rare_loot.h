/*
 * Dark Chaos - the loot of a rare, once per character and respawn time over all layers of a map. See dc_rare_loot.cpp.
 */

#ifndef DC_RARE_LOOT_H
#define DC_RARE_LOOT_H

class Creature;
class Player;

namespace DarkChaos::RareLoot
{
    // Before a dead rare gives the player anything besides kill credit, experience and quest items. False if the
    // player already had something from the same rare of another layer and its respawn time is not over; otherwise the
    // respawn time of this one counts from now on. Always true for everything that is no rare, for bots and on maps
    // without layers. For the thread of the creature's map.
    bool Claim(Player* player, Creature const* rare);

    // Claim would say no, and the corpse stays closed.
    bool IsLocked(Player const* player, Creature const* rare);
}

#endif
