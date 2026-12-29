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
        : public OperationArchitecture::ConfiguredOperation<Operation_PwmPinWritePeriodAndPulseWidthConfig>
    {
        bool _initialized = false;

    public:
        void Execute(float period, float pulseWidth)
        {
            const auto &config = Configuration();
            if (!std::isfinite(period) || period <= 0.0f ||
                !std::isfinite(pulseWidth) || pulseWidth < 0.0f || pulseWidth > period)
                return;
            if (!_initialized)
            {
                PwmService->InitOutput(config.Pin, period, pulseWidth);
                _initialized = true;
            }
            else
                PwmService->WritePeriodAndPulseWidth(config.Pin, period, pulseWidth);
        }
    };
}
