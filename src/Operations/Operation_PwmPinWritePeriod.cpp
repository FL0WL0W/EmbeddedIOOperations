#include "Operations/Operation_PwmPinWritePeriod.h"
#include "Config.h"
#include <cmath>

using namespace OperationArchitecture;
using namespace EmbeddedIOServices;

namespace EmbeddedIOOperations
{
    Operation_PwmPinWritePeriod::Operation_PwmPinWritePeriod(IPwmService* pwmService, uint16_t pin, float dutyCycle)
        : _pwmService(pwmService), _pin(pin), _dutyCycle(dutyCycle)
    {
    }

    void Operation_PwmPinWritePeriod::Execute(float period)
    {
        if (!std::isfinite(period) || period <= 0.0f || !std::isfinite(_dutyCycle) || _dutyCycle < 0.0f || _dutyCycle > 1.0f) return;
        if (!_initialized)
        {
            _pwmService->InitOutput(_pin, period, period * _dutyCycle);
            _initialized = true;
        }
        else
            _pwmService->WritePeriod(_pin, period);
    }

    AbstractOperation* Operation_PwmPinWritePeriod::Create(
        const void* config, size_t& sizeOut, const ServiceRegistry* serviceRegistry)
    {
        const uint16_t pin = Config::CastAndOffset<uint16_t>(config, sizeOut);
        const float dutyCycle = Config::CastAndOffset<float>(config, sizeOut);
        return new Operation_PwmPinWritePeriod(serviceRegistry->TryGet<IPwmService>(), pin, dutyCycle);
    }
}
