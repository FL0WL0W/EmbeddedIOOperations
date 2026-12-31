#pragma once

#include "Operations/Binding.h"
#include "IPwmService.h"
#include <cmath>

namespace EmbeddedIOOperations
{
    struct Operation_PwmPinWriteFrequencyAndPulseWidthConfig
    {
        uint16_t Pin;
    };

    template<EmbeddedIOServices::IPwmService *const &PwmService>
    class Operation_PwmPinWriteFrequencyAndPulseWidth
    {
    public:
        const Operation_PwmPinWriteFrequencyAndPulseWidthConfig &_config;

        explicit Operation_PwmPinWriteFrequencyAndPulseWidth(const Operation_PwmPinWriteFrequencyAndPulseWidthConfig &config) : _config(config) { }

    private:
        bool _initialized = false;

    public:
        void Execute(float frequency, float pulseWidth)
        {
            if (!std::isfinite(frequency) || frequency <= 0.0f || !std::isfinite(1.0f / frequency) ||
                !std::isfinite(pulseWidth) || pulseWidth < 0.0f || pulseWidth > 1.0f / frequency)
                return;
            if (!_initialized)
            {
                PwmService->InitOutput(_config.Pin, 1.0f / frequency, pulseWidth);
                _initialized = true;
            }
            else
                PwmService->WriteFrequencyAndPulseWidth(_config.Pin, frequency, pulseWidth);
        }
    };
}
