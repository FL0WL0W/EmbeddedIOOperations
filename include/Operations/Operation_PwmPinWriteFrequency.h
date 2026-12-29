#pragma once

#include "Operations/Binding.h"
#include "IPwmService.h"
#include <cmath>

namespace EmbeddedIOOperations
{
    struct Operation_PwmPinWriteFrequencyConfig
    {
        uint16_t Pin;
        float DutyCycle;
    };

    template<EmbeddedIOServices::IPwmService *const &PwmService>
    class Operation_PwmPinWriteFrequency
        : public OperationArchitecture::ConfiguredOperation<Operation_PwmPinWriteFrequencyConfig>
    {
        bool _initialized = false;

    public:
        void Execute(float frequency)
        {
            const auto &config = Configuration();
            if (!std::isfinite(frequency) || frequency <= 0.0f || !std::isfinite(1.0f / frequency) ||
                !std::isfinite(config.DutyCycle) || config.DutyCycle < 0.0f || config.DutyCycle > 1.0f)
                return;
            if (!_initialized)
            {
                PwmService->InitOutput(config.Pin, 1.0f / frequency, config.DutyCycle / frequency);
                _initialized = true;
            }
            else
                PwmService->WriteFrequency(config.Pin, frequency);
        }
    };
}
