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
        : public OperationArchitecture::ConfiguredOperation<Operation_PwmPinWriteFrequencyAndPulseWidthConfig>
    {
        bool _initialized = false;

    public:
        void Execute(float frequency, float pulseWidth)
        {
            const auto &config = Configuration();
            if (!std::isfinite(frequency) || frequency <= 0.0f || !std::isfinite(1.0f / frequency) ||
                !std::isfinite(pulseWidth) || pulseWidth < 0.0f || pulseWidth > 1.0f / frequency)
                return;
            if (!_initialized)
            {
                PwmService->InitOutput(config.Pin, 1.0f / frequency, pulseWidth);
                _initialized = true;
            }
            else
                PwmService->WriteFrequencyAndPulseWidth(config.Pin, frequency, pulseWidth);
        }
    };
}
