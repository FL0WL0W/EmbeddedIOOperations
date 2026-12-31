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
    {
    public:
        const Operation_PwmPinWriteFrequencyAndDutyCycleConfig &_config;

        explicit Operation_PwmPinWriteFrequencyAndDutyCycle(const Operation_PwmPinWriteFrequencyAndDutyCycleConfig &config) : _config(config) { }

    private:
        bool _initialized = false;

    public:
        void Execute(float frequency, float dutyCycle)
        {
            if (!std::isfinite(frequency) || frequency <= 0.0f || !std::isfinite(1.0f / frequency) ||
                !std::isfinite(dutyCycle) || dutyCycle < 0.0f || dutyCycle > 1.0f)
                return;
            if (!_initialized)
            {
                PwmService->InitOutput(_config.Pin, 1.0f / frequency, dutyCycle / frequency);
                _initialized = true;
            }
            else
                PwmService->WriteFrequencyAndDuty(_config.Pin, frequency, dutyCycle);
        }
    };
}
