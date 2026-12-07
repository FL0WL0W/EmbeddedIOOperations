#include "Operations/Operation_PwmPinWritePeriodAndDutyCycle.h"
#include "Config.h"
#include <cmath>

using namespace OperationArchitecture;
using namespace EmbeddedIOServices;

namespace EmbeddedIOOperations
{
    Operation_PwmPinWritePeriodAndDutyCycle::Operation_PwmPinWritePeriodAndDutyCycle(IPwmService* pwmService, uint16_t pin)
        : _pwmService(pwmService), _pin(pin)
    {
    }

    void Operation_PwmPinWritePeriodAndDutyCycle::Execute(float period, float dutyCycle)
    {
        if (!std::isfinite(period) || period <= 0.0f || !std::isfinite(dutyCycle) || dutyCycle < 0.0f || dutyCycle > 1.0f) return;
        if (!_initialized)
        {
            _pwmService->InitOutput(_pin, period, period * dutyCycle);
            _initialized = true;
        }
        else
            _pwmService->WritePeriodAndDutyCycle(_pin, period, dutyCycle);
    }

    AbstractOperation* Operation_PwmPinWritePeriodAndDutyCycle::Create(
        const void* config, size_t& sizeOut, const ServiceRegistry* serviceRegistry)
    {
        const uint16_t pin = Config::CastAndOffset<uint16_t>(config, sizeOut);
        return new Operation_PwmPinWritePeriodAndDutyCycle(serviceRegistry->TryGet<IPwmService>(), pin);
    }
}
