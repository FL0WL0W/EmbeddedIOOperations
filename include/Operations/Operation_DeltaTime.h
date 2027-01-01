#pragma once

#include "PeriodicDeadline.h"
#include <cmath>

namespace EmbeddedIOOperations
{
    struct Operation_DeltaTimeConfig
    {
        float Period;

        bool Validate() const
        {
            return std::isfinite(Period) && Period >= 0;
        }
    };

    template<EmbeddedIOServices::ITimerService *const &TimerService>
    struct Operation_DeltaTime
    {
        using Tick = EmbeddedIOServices::tick_t;

        const Operation_DeltaTimeConfig &_config;
        PeriodicDeadline _deadline{};
        Tick _previous = 0;
        bool _initialized = false;

        bool Validate() const
        {
            const auto frequency = TimerService->GetTicksPerSecond();
            return frequency && _config.Period * frequency < 4294967296.0f;
        }

        float Execute(Tick now)
        {
            const Tick frequency = TimerService->GetTicksPerSecond();
            const Tick period = static_cast<Tick>(_config.Period * frequency);
            if (!_initialized)
            {
                _deadline.Initialize(now, period);
                _previous = now;
                _initialized = true;
            }

            // Consume even a deadline coincident with the first sample, which returns zero.
            if (!_deadline.Due(now, period)) return 0.0f;
            const Tick elapsed = now - _previous;
            // Skip short follow-ups after a late sample, retaining the actual elapsed time.
            if (!elapsed || elapsed < period / 2) return 0.0f;
            _previous = now;
            return static_cast<float>(elapsed) / frequency;
        }
    };
}
