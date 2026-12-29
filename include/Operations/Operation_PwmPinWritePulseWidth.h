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
        : public OperationArchitecture::ConfiguredOperation<Operation_PwmPinWritePulseWidthConfig>
    {
        bool _initialized = false;

    public:
        void Execute(float pulseWidth)
        {
            const auto &config = Configuration();
            if (!std::isfinite(config.Frequency) || config.Frequency <= 0.0f ||
                !std::isfinite(1.0f / config.Frequency) ||
                !std::isfinite(pulseWidth) || pulseWidth < 0.0f || pulseWidth > 1.0f / config.Frequency)
                return;
            if (!_initialized)
            {
                PwmService->InitOutput(config.Pin, 1.0f / config.Frequency, pulseWidth);
                _initialized = true;
            }
            else
                PwmService->WritePulseWidth(config.Pin, pulseWidth);
        }
    };
}
