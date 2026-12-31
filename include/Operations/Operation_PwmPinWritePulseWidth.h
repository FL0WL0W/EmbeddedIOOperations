#pragma once

#include "Operations/Binding.h"
#include "IPwmService.h"
#include <cmath>

namespace EmbeddedIOOperations
{
    struct Operation_PwmPinWritePulseWidthConfig
    {
        uint16_t Pin;
        float Frequency;
    };

    template<EmbeddedIOServices::IPwmService *const &PwmService>
    class Operation_PwmPinWritePulseWidth
    {
    public:
        const Operation_PwmPinWritePulseWidthConfig &_config;

        explicit Operation_PwmPinWritePulseWidth(const Operation_PwmPinWritePulseWidthConfig &config) : _config(config) { }

    private:
        bool _initialized = false;

    public:
        void Execute(float pulseWidth)
        {
            if (!std::isfinite(_config.Frequency) || _config.Frequency <= 0.0f ||
                !std::isfinite(1.0f / _config.Frequency) ||
                !std::isfinite(pulseWidth) || pulseWidth < 0.0f || pulseWidth > 1.0f / _config.Frequency)
                return;
            if (!_initialized)
            {
                PwmService->InitOutput(_config.Pin, 1.0f / _config.Frequency, pulseWidth);
                _initialized = true;
            }
            else
                PwmService->WritePulseWidth(_config.Pin, pulseWidth);
        }
    };
}
