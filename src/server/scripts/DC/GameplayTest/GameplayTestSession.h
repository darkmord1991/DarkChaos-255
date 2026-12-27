/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU AGPL v3 license
 * Copyright (C) 2025+ DarkChaos-255 Custom Scripts
 *
 * Marks the players the gameplay test harness logged in headless. A headless session counts as a bot
 * (WorldSession::IsBot is _isBot || _headless), so a system that skips bots skips test actors too. A system
 * that should stay testable asks IsGameplayTestActor() and treats a marked player as a real one; nothing
 * changes for any other system or for real bots.
 *
 * The mark lives on the Player (CustomData), not on the session, so it ends with the test login. Set on
 * the world thread while maps are not updating (GameplayTestRunner::NormalizeActor); read anywhere.
 */

#ifndef DC_GAMEPLAY_TEST_SESSION_H
#define DC_GAMEPLAY_TEST_SESSION_H

#include "GameplayTestActor.h" // in the game library, the core asks for the mark too

#endif // DC_GAMEPLAY_TEST_SESSION_H
