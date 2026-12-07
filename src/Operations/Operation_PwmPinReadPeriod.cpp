#include "Operations/Operation_PwmPinReadPeriod.h"
#include "Config.h"

using namespace OperationArchitecture;
using namespace EmbeddedIOServices;

namespace EmbeddedIOOperations
{
    Operation_PwmPinReadPeriod::Operation_PwmPinReadPeriod(IPwmService* pwmService, uint16_t pin, uint16_t minFrequency)
        : _pwmService(pwmService), _pin(pin)
    {
        _pwmService->InitInput(_pin, minFrequency);
    }

    float Operation_PwmPinReadPeriod::Execute()
    {
        return _pwmService->ReadPeriod(_pin);
    }

    AbstractOperation* Operation_PwmPinReadPeriod::Create(
        const void* config, size_t& sizeOut, const ServiceRegistry* serviceRegistry)
    {
        const uint16_t pin = Config::CastAndOffset<uint16_t>(config, sizeOut);
        const uint16_t minFrequency = Config::CastAndOffset<uint16_t>(config, sizeOut);
        return new Operation_PwmPinReadPeriod(serviceRegistry->TryGet<IPwmService>(), pin, minFrequency);
    }
}
