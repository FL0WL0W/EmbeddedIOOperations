#include "Operations/Operation_PwmPinWriteFrequencyAndDutyCycle.h"
#include "Config.h"
#include <cmath>

using namespace OperationArchitecture;
using namespace EmbeddedIOServices;

namespace EmbeddedIOOperations
{
    Operation_PwmPinWriteFrequencyAndDutyCycle::Operation_PwmPinWriteFrequencyAndDutyCycle(IPwmService* pwmService, uint16_t pin)
        : _pwmService(pwmService), _pin(pin)
    {
        // The first execution supplies the initial waveform before output is enabled.
    }

    void Operation_PwmPinWriteFrequencyAndDutyCycle::Execute(float frequency, float dutyCycle)
    {
        if (!std::isfinite(frequency) || frequency <= 0.0f || !std::isfinite(1.0f / frequency) || !std::isfinite(dutyCycle) || dutyCycle < 0.0f || dutyCycle > 1.0f)
            return;
        if (!_initialized)
        {
            _pwmService->InitOutput(_pin, 1.0f / frequency, dutyCycle / frequency);
            _initialized = true;
        }
        else
            _pwmService->WriteFrequencyAndDuty(_pin, frequency, dutyCycle);
    }

    AbstractOperation* Operation_PwmPinWriteFrequencyAndDutyCycle::Create(
        const void* config, size_t& sizeOut, const ServiceRegistry* serviceRegistry)
    {
        const uint16_t pin = Config::CastAndOffset<uint16_t>(config, sizeOut);
        return new Operation_PwmPinWriteFrequencyAndDutyCycle(serviceRegistry->TryGet<IPwmService>(), pin);
    }
}
