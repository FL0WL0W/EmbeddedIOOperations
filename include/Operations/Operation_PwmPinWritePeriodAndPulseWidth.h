#pragma once

#include "Operations/Binding.h"
#include "IPwmService.h"
#include <cmath>

namespace EmbeddedIOOperations
{
    struct Operation_PwmPinWritePeriodAndPulseWidthConfig
    {
        uint16_t Pin;
    };

    template<EmbeddedIOServices::IPwmService *const &PwmService>
    class Operation_PwmPinWritePeriodAndPulseWidth
    {
    public:
        const Operation_PwmPinWritePeriodAndPulseWidthConfig &_config;

        explicit Operation_PwmPinWritePeriodAndPulseWidth(const Operation_PwmPinWritePeriodAndPulseWidthConfig &config) : _config(config) { }

    private:
        bool _initialized = false;

    public:
        void Execute(float period, float pulseWidth)
        {
            if (!std::isfinite(period) || period <= 0.0f ||
                !std::isfinite(pulseWidth) || pulseWidth < 0.0f || pulseWidth > period)
                return;
            if (!_initialized)
            {
                PwmService->InitOutput(_config.Pin, period, pulseWidth);
                _initialized = true;
            }
            else
                PwmService->WritePeriodAndPulseWidth(_config.Pin, period, pulseWidth);
        }
    };
}
