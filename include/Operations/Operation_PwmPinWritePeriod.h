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
    {
    public:
        const Operation_PwmPinWritePeriodConfig &_config;

        explicit Operation_PwmPinWritePeriod(const Operation_PwmPinWritePeriodConfig &config) : _config(config) { }

    private:
        bool _initialized = false;

    public:
        void Execute(float period)
        {
            if (!std::isfinite(period) || period <= 0.0f ||
                !std::isfinite(_config.DutyCycle) || _config.DutyCycle < 0.0f || _config.DutyCycle > 1.0f)
                return;
            if (!_initialized)
            {
                PwmService->InitOutput(_config.Pin, period, period * _config.DutyCycle);
                _initialized = true;
            }
            else
                PwmService->WritePeriod(_config.Pin, period);
        }
    };
}
