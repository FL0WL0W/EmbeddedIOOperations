#include "Operations/Operation_PwmPinWriteDutyCycle.h"
#include "Config.h"
#include <cmath>

using namespace OperationArchitecture;
using namespace EmbeddedIOServices;

namespace EmbeddedIOOperations
{
    Operation_PwmPinWriteDutyCycle::Operation_PwmPinWriteDutyCycle(IPwmService* pwmService, uint16_t pin, float frequency)
        : _pwmService(pwmService), _pin(pin), _frequency(frequency)
    {
        // The first execution supplies the initial waveform before output is enabled.
    }

    void Operation_PwmPinWriteDutyCycle::Execute(float dutyCycle)
    {
        if (!std::isfinite(_frequency) || _frequency <= 0.0f || !std::isfinite(1.0f / _frequency) || !std::isfinite(1.0f / _frequency) || !std::isfinite(dutyCycle) || dutyCycle < 0.0f || dutyCycle > 1.0f)
            return;
        if (!_initialized)
        {
            _pwmService->InitOutput(_pin, 1.0f / _frequency, dutyCycle / _frequency);
            _initialized = true;
        }
        else
            _pwmService->WriteDuty(_pin, dutyCycle);
    }

    AbstractOperation* Operation_PwmPinWriteDutyCycle::Create(
        const void* config, size_t& sizeOut, const ServiceRegistry* serviceRegistry)
    {
        const uint16_t pin = Config::CastAndOffset<uint16_t>(config, sizeOut);
        const float frequency = Config::CastAndOffset<float>(config, sizeOut);
        return new Operation_PwmPinWriteDutyCycle(serviceRegistry->TryGet<IPwmService>(), pin, frequency);
    }
}
