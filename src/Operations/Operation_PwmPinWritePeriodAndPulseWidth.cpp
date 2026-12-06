#include "Operations/Operation_PwmPinWritePeriodAndPulseWidth.h"
#include "Config.h"
#include <cmath>

using namespace OperationArchitecture;
using namespace EmbeddedIOServices;

namespace EmbeddedIOOperations
{
    Operation_PwmPinWritePeriodAndPulseWidth::Operation_PwmPinWritePeriodAndPulseWidth(IPwmService* pwmService, uint16_t pin)
        : _pwmService(pwmService), _pin(pin)
    {
        // The first execution supplies the initial waveform before output is enabled.
    }

    void Operation_PwmPinWritePeriodAndPulseWidth::Execute(float period, float pulseWidth)
    {
        if (!std::isfinite(period) || period <= 0.0f || !std::isfinite(1.0f / period) || !std::isfinite(pulseWidth) || pulseWidth < 0.0f || pulseWidth > period)
            return;
        if (!_initialized)
        {
            _pwmService->InitOutput(_pin, 1.0f / period, pulseWidth);
            _initialized = true;
        }
        else
            _pwmService->WriteFrequencyAndPulseWidth(_pin, 1.0f / period, pulseWidth);
    }

    AbstractOperation* Operation_PwmPinWritePeriodAndPulseWidth::Create(
        const void* config, size_t& sizeOut, const ServiceRegistry* serviceRegistry)
    {
        const uint16_t pin = Config::CastAndOffset<uint16_t>(config, sizeOut);
        return new Operation_PwmPinWritePeriodAndPulseWidth(serviceRegistry->TryGet<IPwmService>(), pin);
    }
}
