/*
 * This file is part of the AzerothCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#ifndef _LOG_OBSERVER_H__
#define _LOG_OBSERVER_H__

#include "Define.h"
#include "LogCommon.h"
#include <string>
#include <string_view>

// DarkChaos: one observer may watch every message that passed Log::ShouldLog (LOG_* macros; GM command audit
// lines are not included). It is called on the thread that logs, which can be any thread, before the message is
// queued for the appenders. So an observer must be thread-safe, must not block and must never log itself.
//
// Kept out of Log.h on purpose: that header is included almost everywhere, this one only where it is used.
// The gameplay test harness is the user (src/server/scripts/DC/GameplayTest): it attaches the server's own
// log lines to a test run.
namespace Acore::Logging
{
    using ObserverFn = void(*)(LogLevel level, std::string const& type, std::string_view text);

    // nullptr removes the observer. A thread that is already inside the old observer still finishes its call,
    // so the observer has to stay callable for the life of the process.
    AC_COMMON_API void SetObserver(ObserverFn observer);
    [[nodiscard]] AC_COMMON_API ObserverFn GetObserver();
}

#endif // _LOG_OBSERVER_H__
