#include "Operations/Operation_PwmPinWriteFrequencyAndPulseWidth.h"
#include "Config.h"
#include <cmath>

using namespace OperationArchitecture;
using namespace EmbeddedIOServices;

namespace EmbeddedIOOperations
{
    Operation_PwmPinWriteFrequencyAndPulseWidth::Operation_PwmPinWriteFrequencyAndPulseWidth(IPwmService* pwmService, uint16_t pin)
        : _pwmService(pwmService), _pin(pin)
    {
        // The first execution supplies the initial waveform before output is enabled.
    }

    void Operation_PwmPinWriteFrequencyAndPulseWidth::Execute(float frequency, float pulseWidth)
    {
        if (!std::isfinite(frequency) || frequency <= 0.0f || !std::isfinite(1.0f / frequency) || !std::isfinite(pulseWidth) || pulseWidth < 0.0f || pulseWidth > 1.0f / frequency)
            return;
        if (!_initialized)
        {
            _pwmService->InitOutput(_pin, 1.0f / frequency, pulseWidth);
            _initialized = true;
        }
        else
            _pwmService->WriteFrequencyAndPulseWidth(_pin, frequency, pulseWidth);
    }

    AbstractOperation* Operation_PwmPinWriteFrequencyAndPulseWidth::Create(
        const void* config, size_t& sizeOut, const ServiceRegistry* serviceRegistry)
    {
        const uint16_t pin = Config::CastAndOffset<uint16_t>(config, sizeOut);
        return new Operation_PwmPinWriteFrequencyAndPulseWidth(serviceRegistry->TryGet<IPwmService>(), pin);
    }
}
