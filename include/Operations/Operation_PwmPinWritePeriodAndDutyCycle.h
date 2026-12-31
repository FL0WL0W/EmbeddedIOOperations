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
    {
    public:
        const Operation_PwmPinWritePeriodAndDutyCycleConfig &_config;

        explicit Operation_PwmPinWritePeriodAndDutyCycle(const Operation_PwmPinWritePeriodAndDutyCycleConfig &config) : _config(config) { }

    private:
        bool _initialized = false;

    public:
        void Execute(float period, float dutyCycle)
        {
            if (!std::isfinite(period) || period <= 0.0f ||
                !std::isfinite(dutyCycle) || dutyCycle < 0.0f || dutyCycle > 1.0f)
                return;
            if (!_initialized)
            {
                PwmService->InitOutput(_config.Pin, period, period * dutyCycle);
                _initialized = true;
            }
            else
                PwmService->WritePeriodAndDutyCycle(_config.Pin, period, dutyCycle);
        }
    };
}
