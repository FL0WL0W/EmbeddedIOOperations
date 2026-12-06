#include "Operations/Operation_PwmPinReadFrequencyAndPulseWidth.h"
#include "Config.h"

using namespace OperationArchitecture;
using namespace EmbeddedIOServices;

namespace EmbeddedIOOperations
{
    Operation_PwmPinReadFrequencyAndPulseWidth::Operation_PwmPinReadFrequencyAndPulseWidth(IPwmService* pwmService, uint16_t pin, uint16_t minFrequency)
        : _pwmService(pwmService), _pin(pin)
    {
        _pwmService->InitInput(_pin, minFrequency);
    }

    std::tuple<float, float> Operation_PwmPinReadFrequencyAndPulseWidth::Execute()
    {
        float frequency, pulseWidth;
        _pwmService->ReadFrequencyAndPulseWidth(_pin, frequency, pulseWidth);
        return {frequency, pulseWidth};
    }

    AbstractOperation* Operation_PwmPinReadFrequencyAndPulseWidth::Create(
        const void* config, size_t& sizeOut, const ServiceRegistry* serviceRegistry)
    {
        const uint16_t pin = Config::CastAndOffset<uint16_t>(config, sizeOut);
        const uint16_t minFrequency = Config::CastAndOffset<uint16_t>(config, sizeOut);
        return new Operation_PwmPinReadFrequencyAndPulseWidth(serviceRegistry->TryGet<IPwmService>(), pin, minFrequency);
    }
}
