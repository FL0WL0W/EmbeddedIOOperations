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
    {
    public:
        const Operation_PwmPinWriteDutyCycleConfig &_config;

        explicit Operation_PwmPinWriteDutyCycle(const Operation_PwmPinWriteDutyCycleConfig &config) : _config(config) { }

    private:
        bool _initialized = false;

    public:
        void Execute(float dutyCycle)
        {
            if (!std::isfinite(_config.Frequency) || _config.Frequency <= 0.0f ||
                !std::isfinite(1.0f / _config.Frequency) ||
                !std::isfinite(dutyCycle) || dutyCycle < 0.0f || dutyCycle > 1.0f)
                return;
            if (!_initialized)
            {
                PwmService->InitOutput(_config.Pin, 1.0f / _config.Frequency, dutyCycle / _config.Frequency);
                _initialized = true;
            }
            else
                PwmService->WriteDuty(_config.Pin, dutyCycle);
        }
    };
}
