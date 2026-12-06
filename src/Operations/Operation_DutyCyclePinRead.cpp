#include "Operations/Operation_DutyCyclePinRead.h"
#include "Config.h"

using namespace OperationArchitecture;
using namespace EmbeddedIOServices;

#ifdef OPERATION_DUTYCYCLEPINREAD_H
namespace EmbeddedIOOperations
{
	Operation_DutyCyclePinRead::Operation_DutyCyclePinRead(IPwmService * const pwmService, const uint16_t pin, const uint16_t minFrequency) :
		_pwmService(pwmService),
		_pin(pin)
	{
		_pwmService->InitInput(_pin, minFrequency);
	}

	float Operation_DutyCyclePinRead::Execute()
	{
		return _pwmService->ReadDuty(_pin);
	}

	AbstractOperation *Operation_DutyCyclePinRead::Create(const void *config, size_t  &sizeOut, const ServiceRegistry *serviceRegistry)
	{
		const uint16_t pin = Config::CastAndOffset<uint16_t>(config, sizeOut);
		const uint16_t minFrequency = Config::CastAndOffset<uint16_t>(config, sizeOut);
		return new Operation_DutyCyclePinRead(serviceRegistry->TryGet<EmbeddedIOServices::IPwmService>(), pin, minFrequency);
	}
}
#endif