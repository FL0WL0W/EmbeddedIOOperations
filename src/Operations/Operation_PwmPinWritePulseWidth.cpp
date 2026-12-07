#include "Operations/Operation_PwmPinWritePulseWidth.h"
#include "Config.h"
#include <cmath>

using namespace OperationArchitecture;
using namespace EmbeddedIOServices;

namespace EmbeddedIOOperations
{
    Operation_PwmPinWritePulseWidth::Operation_PwmPinWritePulseWidth(IPwmService* pwmService, uint16_t pin, float frequency)
        : _pwmService(pwmService), _pin(pin), _frequency(frequency)
    {
        // The first execution supplies the initial waveform before output is enabled.
    }

    void Operation_PwmPinWritePulseWidth::Execute(float pulseWidth)
    {
        if (!std::isfinite(_frequency) || _frequency <= 0.0f || !std::isfinite(1.0f / _frequency) || !std::isfinite(1.0f / _frequency) || !std::isfinite(pulseWidth) || pulseWidth < 0.0f || pulseWidth > 1.0f / _frequency)
            return;
        if (!_initialized)
        {
            _pwmService->InitOutput(_pin, 1.0f / _frequency, pulseWidth);
            _initialized = true;
        }
        else
            _pwmService->WritePulseWidth(_pin, pulseWidth);
    }

    AbstractOperation* Operation_PwmPinWritePulseWidth::Create(
        const void* config, size_t& sizeOut, const ServiceRegistry* serviceRegistry)
    {
        const uint16_t pin = Config::CastAndOffset<uint16_t>(config, sizeOut);
        const float frequency = Config::CastAndOffset<float>(config, sizeOut);
        return new Operation_PwmPinWritePulseWidth(serviceRegistry->TryGet<IPwmService>(), pin, frequency);
    }
}
