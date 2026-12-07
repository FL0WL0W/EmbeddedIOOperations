#include "Operations/Operation_PwmPinWriteFrequency.h"
#include "Config.h"
#include <cmath>

using namespace OperationArchitecture;
using namespace EmbeddedIOServices;

namespace EmbeddedIOOperations
{
    Operation_PwmPinWriteFrequency::Operation_PwmPinWriteFrequency(IPwmService* pwmService, uint16_t pin, float dutyCycle)
        : _pwmService(pwmService), _pin(pin), _dutyCycle(dutyCycle)
    {
        // The first execution supplies the initial waveform before output is enabled.
    }

    void Operation_PwmPinWriteFrequency::Execute(float frequency)
    {
        if (!std::isfinite(frequency) || frequency <= 0.0f || !std::isfinite(1.0f / frequency) || !std::isfinite(_dutyCycle) || _dutyCycle < 0.0f || _dutyCycle > 1.0f)
            return;
        if (!_initialized)
        {
            _pwmService->InitOutput(_pin, 1.0f / frequency, _dutyCycle / frequency);
            _initialized = true;
        }
        else
            _pwmService->WriteFrequency(_pin, frequency);
    }

    AbstractOperation* Operation_PwmPinWriteFrequency::Create(
        const void* config, size_t& sizeOut, const ServiceRegistry* serviceRegistry)
    {
        const uint16_t pin = Config::CastAndOffset<uint16_t>(config, sizeOut);
        const float dutyCycle = Config::CastAndOffset<float>(config, sizeOut);
        return new Operation_PwmPinWriteFrequency(serviceRegistry->TryGet<IPwmService>(), pin, dutyCycle);
    }
}
