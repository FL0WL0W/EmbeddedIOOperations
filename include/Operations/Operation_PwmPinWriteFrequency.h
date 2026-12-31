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
    {
    public:
        const Operation_PwmPinWriteFrequencyConfig &_config;

        explicit Operation_PwmPinWriteFrequency(const Operation_PwmPinWriteFrequencyConfig &config) : _config(config) { }

    private:
        bool _initialized = false;

    public:
        void Execute(float frequency)
        {
            if (!std::isfinite(frequency) || frequency <= 0.0f || !std::isfinite(1.0f / frequency) ||
                !std::isfinite(_config.DutyCycle) || _config.DutyCycle < 0.0f || _config.DutyCycle > 1.0f)
                return;
            if (!_initialized)
            {
                PwmService->InitOutput(_config.Pin, 1.0f / frequency, _config.DutyCycle / frequency);
                _initialized = true;
            }
            else
                PwmService->WriteFrequency(_config.Pin, frequency);
        }
    };
}
