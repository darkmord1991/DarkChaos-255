/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU AGPL v3 license
 * Copyright (C) 2025+ DarkChaos-255 Custom Scripts
 *
 * Twisted Visage (30625), the images of the group in Herald Volazj's Insanity (Ahn'kahet).
 *
 * Every player fights alone against images of the others, and the Herald stays out of reach until the last image is
 * dead. When a player dies, the images of that player have nobody left. They go home and wait, and an image that
 * nobody of the others comes close to keeps the Herald locked for good. So an image without a victim looks for a
 * living player it can see. All images share the normal phase, which is where a player comes back to after the own
 * images are dead: nobody is attacked before that.
 */

#include "dc_dungeon_qol.h"
#include "Creature.h"
#include "CreatureScript.h"
#include "Map.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"

namespace
{
    constexpr uint32 LOOK_INTERVAL_MS = 1000;
    constexpr float LOOK_RADIUS = 100.0f;

    struct npc_dc_volazj_image : public ScriptedAI
    {
        npc_dc_volazj_image(Creature* creature) : ScriptedAI(creature) { }

        void UpdateAI(uint32 diff) override
        {
            if (UpdateVictim())
            {
                DoMeleeAttackIfReady();
                return;
            }

            if (_lookTimer > diff)
            {
                _lookTimer -= diff;
                return;
            }

            _lookTimer = LOOK_INTERVAL_MS;
            if (me->IsInEvadeMode())
                return;

            Player* nearest = nullptr;
            for (auto const& ref : me->GetMap()->GetPlayers())
            {
                Player* player = ref.GetSource();
                if (!player || !player->IsAlive() || player->IsGameMaster() || !me->InSamePhase(player)
                    || !me->IsWithinDist(player, LOOK_RADIUS))
                    continue;

                if (!nearest || me->GetExactDistSq(player) < me->GetExactDistSq(nearest))
                    nearest = player;
            }

            if (nearest)
                AttackStart(nearest);
        }

    private:
        uint32 _lookTimer = LOOK_INTERVAL_MS;
    };
}

void DC::DungeonQoL::RegisterVolazjImageScript()
{
    RegisterCreatureAI(npc_dc_volazj_image);
}
