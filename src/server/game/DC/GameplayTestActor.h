/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU AGPL v3 license
 * Copyright (C) 2025+ DarkChaos-255 Custom Scripts
 *
 * The mark of the players the gameplay test harness logged in headless. What it is for stands in
 * scripts/DC/GameplayTest/GameplayTestSession.h. It lives here because the core asks for it too: a rule that is off for
 * one half of the bots (HalfTest.h) stays on for a test character, whatever the draw of the hour says.
 */

#ifndef DC_GAMEPLAY_TEST_ACTOR_H
#define DC_GAMEPLAY_TEST_ACTOR_H

#include "DataMap.h"
#include "Player.h"

namespace DC::GameplayTest
{
    constexpr char const* TEST_ACTOR_KEY = "dc_gameplay_test_actor";

    struct TestActorMark : public DataMap::Base
    {
        bool hasPetsOfABot = false;     // the pets of this character are treated like those of a random bot
    };

    inline void MarkGameplayTestActor(Player* player)
    {
        player->CustomData.Set(TEST_ACTOR_KEY, new TestActorMark());
    }

    inline bool IsGameplayTestActor(Player const* player)
    {
        return player && player->CustomData.Get<TestActorMark>(TEST_ACTOR_KEY);
    }

    inline void SetPetsOfABot(Player* player, bool enable)
    {
        if (TestActorMark* mark = player->CustomData.Get<TestActorMark>(TEST_ACTOR_KEY))
            mark->hasPetsOfABot = enable;
    }
}

#endif // DC_GAMEPLAY_TEST_ACTOR_H
