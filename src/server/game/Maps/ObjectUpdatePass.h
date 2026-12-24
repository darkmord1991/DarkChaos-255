/*
 * Dark Chaos - order and time of a map's object updates (DC.Perf.SpreadObjectUpdates)
 *
 * A continent updates its creatures and objects on every third world tick (the
 * full tick), so that tick takes about twice as long as the two light ticks
 * after it. A pass splits the same work: it starts on a full tick and updates a
 * third of the list on each of three ticks. Every object still gets one update
 * per pass, with the time since its last one.
 */

#ifndef DC_OBJECT_UPDATE_PASS_H
#define DC_OBJECT_UPDATE_PASS_H

#include "Define.h"
#include <algorithm>
#include <cstddef>

namespace DarkChaos
{
    // Walks the update list from its end to its start. The list removes an object by moving its last one there, so a
    // removal can only bring an updated object forward again (IsUpdatedInPass tells), never hide a waiting one.
    // New objects join at the end and are due first in the next pass.
    class ObjectUpdatePass
    {
    public:
        // One full tick and the two light ticks that always follow it (MapMgr::Update)
        static constexpr uint32 PASS_TICKS = 3;

        // Called on every tick of the map. A pass starts only on a full tick, so objects are not updated more often
        // when the ticks are short.
        void BeginTick(uint32 diff, bool fullTick, std::size_t listSize)
        {
            _now += diff;
            if (fullTick && !_cursor)
            {
                _cursor = listSize;
                _ticksLeft = PASS_TICKS;
                _passStart = _now;
            }

            _cursor = std::min(_cursor, listSize);
            _due = 0;
            if (_cursor)
            {
                _due = (_cursor + _ticksLeft - 1) / _ticksLeft;
                --_ticksLeft;
            }
        }

        // The next list index of this tick's part; false when the part is done. An update can remove objects, so the
        // size is read again for every index.
        bool Next(std::size_t listSize, std::size_t& index)
        {
            _cursor = std::min(_cursor, listSize);
            if (!_due || !_cursor)
                return false;

            --_due;
            index = --_cursor;
            return true;
        }

        // Times are ms on this map's own clock. It wraps after 49 days, so times are only ever compared by distance.
        uint32 Now() const { return _now; }
        uint32 GetElapsed(uint32 lastUpdate) const { return _now - lastUpdate; }
        bool IsUpdatedInPass(uint32 lastUpdate) const { return static_cast<int32>(lastUpdate - _passStart) >= 0; }
        bool IsAhead(uint32 time) const { return static_cast<int32>(time - _now) > 0; }

    private:
        uint32 _now = 0;
        uint32 _passStart = 0;
        std::size_t _cursor = 0; // objects of the pass that are still to come
        std::size_t _due = 0;    // of these, on this tick
        uint32 _ticksLeft = 0;
    };
}

#endif // DC_OBJECT_UPDATE_PASS_H
