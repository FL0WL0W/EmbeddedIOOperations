#pragma once

#include "Operations/Binding.h"
#include "IPwmService.h"
#include <cmath>

namespace EmbeddedIOOperations
{
    struct Operation_PwmPinWritePeriodConfig
    {
        uint16_t Pin;
        float DutyCycle;
    };

    template<EmbeddedIOServices::IPwmService *const &PwmService>
    class Operation_PwmPinWritePeriod
        : public OperationArchitecture::ConfiguredOperation<Operation_PwmPinWritePeriodConfig>
    {
        bool _initialized = false;

    public:
        void Execute(float period)
        {
            const auto &config = Configuration();
            if (!std::isfinite(period) || period <= 0.0f ||
                !std::isfinite(config.DutyCycle) || config.DutyCycle < 0.0f || config.DutyCycle > 1.0f)
                return;
            if (!_initialized)
            {
                PwmService->InitOutput(config.Pin, period, period * config.DutyCycle);
                _initialized = true;
            }
            else
                PwmService->WritePeriod(config.Pin, period);
        }
    };
}
