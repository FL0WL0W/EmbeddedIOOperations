#pragma once

#include "ITimerService.h"

namespace EmbeddedIOOperations
{
    class PeriodicDeadline
    {
        using Tick = EmbeddedIOServices::tick_t;
        Tick _last = 0;

    public:
        void Initialize(Tick now, Tick period, bool runImmediately = false)
        {
            if (!period) return;

            // Anchor to tick zero. A deadline exactly at initialization is due now.
            const Tick position = now % period;
            const Tick phase = period / 2;
            _last = now - position + phase;
            if (position <= phase) _last -= period;
            // Leave the most recent deadline pending so the first call can
            // seed outputs without moving the next phase-aligned deadline.
            if (runImmediately && position != phase) _last -= period;
        }

        bool Due(Tick now, Tick period)
        {
            const Tick elapsed = now - _last;
            if (elapsed < period) return false;

            // Advance to the latest deadline without shifting phase or replaying work.
            if (!period) _last = now;
            else if (elapsed - period >= period) _last = now - elapsed % period;
            else _last += period;
            return true;
        }
    };
}
