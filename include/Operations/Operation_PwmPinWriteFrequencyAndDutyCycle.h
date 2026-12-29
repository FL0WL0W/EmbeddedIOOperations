#pragma once

#include "Operations/Binding.h"
#include "IPwmService.h"
#include <cmath>

namespace EmbeddedIOOperations
{
    struct Operation_PwmPinWriteFrequencyAndDutyCycleConfig
    {
        uint16_t Pin;
    };

    template<EmbeddedIOServices::IPwmService *const &PwmService>
    class Operation_PwmPinWriteFrequencyAndDutyCycle
        : public OperationArchitecture::ConfiguredOperation<Operation_PwmPinWriteFrequencyAndDutyCycleConfig>
    {
        bool _initialized = false;

    public:
        void Execute(float frequency, float dutyCycle)
        {
            const auto &config = Configuration();
            if (!std::isfinite(frequency) || frequency <= 0.0f || !std::isfinite(1.0f / frequency) ||
                !std::isfinite(dutyCycle) || dutyCycle < 0.0f || dutyCycle > 1.0f)
                return;
            if (!_initialized)
            {
                PwmService->InitOutput(config.Pin, 1.0f / frequency, dutyCycle / frequency);
                _initialized = true;
            }
            else
                PwmService->WriteFrequencyAndDuty(config.Pin, frequency, dutyCycle);
        }
    };
}
