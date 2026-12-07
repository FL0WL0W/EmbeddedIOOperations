#include "Operations/Operation_PwmPinReadPeriodAndPulseWidth.h"
#include "Config.h"

using namespace OperationArchitecture;
using namespace EmbeddedIOServices;

namespace EmbeddedIOOperations
{
    Operation_PwmPinReadPeriodAndPulseWidth::Operation_PwmPinReadPeriodAndPulseWidth(IPwmService* pwmService, uint16_t pin, uint16_t minFrequency)
        : _pwmService(pwmService), _pin(pin)
    {
        _pwmService->InitInput(_pin, minFrequency);
    }

    std::tuple<float, float> Operation_PwmPinReadPeriodAndPulseWidth::Execute()
    {
        float period, value;
        _pwmService->ReadPeriodAndPulseWidth(_pin, period, value);
        return {period, value};
    }

    AbstractOperation* Operation_PwmPinReadPeriodAndPulseWidth::Create(
        const void* config, size_t& sizeOut, const ServiceRegistry* serviceRegistry)
    {
        const uint16_t pin = Config::CastAndOffset<uint16_t>(config, sizeOut);
        const uint16_t minFrequency = Config::CastAndOffset<uint16_t>(config, sizeOut);
        return new Operation_PwmPinReadPeriodAndPulseWidth(serviceRegistry->TryGet<IPwmService>(), pin, minFrequency);
    }
}
