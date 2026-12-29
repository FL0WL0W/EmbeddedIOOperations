#pragma once

#include "Operations/Binding.h"
#include "IPwmService.h"
#include <cmath>

namespace EmbeddedIOOperations
{
    struct Operation_PwmPinWriteDutyCycleConfig
    {
        uint16_t Pin;
        float Frequency;
    };

    template<EmbeddedIOServices::IPwmService *const &PwmService>
    class Operation_PwmPinWriteDutyCycle
        : public OperationArchitecture::ConfiguredOperation<Operation_PwmPinWriteDutyCycleConfig>
    {
        bool _initialized = false;

    public:
        void Execute(float dutyCycle)
        {
            const auto &config = Configuration();
            if (!std::isfinite(config.Frequency) || config.Frequency <= 0.0f ||
                !std::isfinite(1.0f / config.Frequency) ||
                !std::isfinite(dutyCycle) || dutyCycle < 0.0f || dutyCycle > 1.0f)
                return;
            if (!_initialized)
            {
                PwmService->InitOutput(config.Pin, 1.0f / config.Frequency, dutyCycle / config.Frequency);
                _initialized = true;
            }
            else
                PwmService->WriteDuty(config.Pin, dutyCycle);
        }
    };
}
