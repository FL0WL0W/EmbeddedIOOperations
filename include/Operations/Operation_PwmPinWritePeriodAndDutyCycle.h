#pragma once

#include "Operations/Binding.h"
#include "IPwmService.h"
#include <cmath>

namespace EmbeddedIOOperations
{
    struct Operation_PwmPinWritePeriodAndDutyCycleConfig
    {
        uint16_t Pin;
    };

    template<EmbeddedIOServices::IPwmService *const &PwmService>
    class Operation_PwmPinWritePeriodAndDutyCycle
        : public OperationArchitecture::ConfiguredOperation<Operation_PwmPinWritePeriodAndDutyCycleConfig>
    {
        bool _initialized = false;

    public:
        void Execute(float period, float dutyCycle)
        {
            const auto &config = Configuration();
            if (!std::isfinite(period) || period <= 0.0f ||
                !std::isfinite(dutyCycle) || dutyCycle < 0.0f || dutyCycle > 1.0f)
                return;
            if (!_initialized)
            {
                PwmService->InitOutput(config.Pin, period, period * dutyCycle);
                _initialized = true;
            }
            else
                PwmService->WritePeriodAndDutyCycle(config.Pin, period, dutyCycle);
        }
    };
}
