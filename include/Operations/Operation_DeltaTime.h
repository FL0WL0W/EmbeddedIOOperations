#pragma once

#include "ITimerService.h"
#include <cmath>
#include <tuple>

namespace EmbeddedIOOperations
{
    struct Operation_DeltaTimeConfig
    {
        float MinimumPeriod;

        bool Validate() const
        {
            return std::isfinite(MinimumPeriod) && MinimumPeriod >= 0;
        }
    };

    template<EmbeddedIOServices::ITimerService *const &TimerService>
    struct Operation_DeltaTime
    {
        using Tick = EmbeddedIOServices::tick_t;

        const Operation_DeltaTimeConfig &_config;
        Tick _previous = 0;
        bool _initialized = false;

        bool Validate() const
        {
            const auto frequency = TimerService->GetTicksPerSecond();
            return frequency && _config.MinimumPeriod * frequency < 4294967296.0f;
        }

        std::tuple<Tick, float> Execute()
        {
            const Tick now = TimerService->GetTick();
            if (!_initialized)
            {
                _previous = now;
                _initialized = true;
                return {now, 0.0f};
            }

            // Subtract in unsigned ticks before converting the difference to seconds.
            const Tick elapsed = now - _previous;
            const float dt = static_cast<float>(elapsed) / TimerService->GetTicksPerSecond();
            if (dt < _config.MinimumPeriod) return {now, 0.0f};
            _previous = now;
            return {now, dt};
        }
    };
}
