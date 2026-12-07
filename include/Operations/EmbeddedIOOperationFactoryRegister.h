#include "Operations/OperationFactory.h"
#include "ServiceRegistry.h"
#include "Operations/Operation_AnalogPinRead.h"
#include "Operations/Operation_DigitalPinRead.h"
#include "Operations/Operation_DigitalPinInterruptRecord.h"
#include "Operations/Operation_DutyCyclePinRead.h"
#include "Operations/Operation_FrequencyPinRead.h"
#include "Operations/Operation_PulseWidthPinRead.h"
#include "Operations/Operation_DigitalPinWrite.h"
#include "Operations/Operation_HBridgeWrite.h"
#include "Operations/Operation_PwmPinWritePeriodAndPulseWidth.h"
#include "Operations/Operation_PwmPinWriteFrequency.h"
#include "Operations/Operation_PwmPinWritePulseWidth.h"
#include "Operations/Operation_PwmPinWriteDutyCycle.h"
#include "Operations/Operation_PwmPinWriteFrequencyAndPulseWidth.h"
#include "Operations/Operation_PwmPinWriteFrequencyAndDutyCycle.h"
#include "Operations/Operation_PwmPinReadFrequencyAndPulseWidth.h"
#include "Operations/Operation_PwmPinReadFrequencyAndDutyCycle.h"
#include "Operations/Operation_PwmPinReadPeriod.h"
#include "Operations/Operation_PwmPinWritePeriod.h"
#include "Operations/Operation_PwmPinReadPeriodAndDutyCycle.h"
#include "Operations/Operation_PwmPinWritePeriodAndDutyCycle.h"
#include "Operations/Operation_PwmPinReadPeriodAndPulseWidth.h"
#include "Operations/Operation_GetTick.h"
#include "Operations/Operation_SecondsToTicks.h"
#include "Operations/Operation_TicksToSeconds.h"
#include "Operations/Operation_Record.h"
#include "Operations/Operation_FIRFilter.h"
#include "Operations/Operation_Interval.h"
#include "Operations/Operation_CANReadData.h"
#include "Operations/Operation_CANWriteData.h"
#include "Operations/Operation_CANParseData.h"
#include "Operations/Operation_CANPackData.h"
#include "Operations/Operation_CANCRCJ1850.h"

#ifndef EMBEDDEDIOOPERATIONFACTORYREGISTER_H
#define EMBEDDEDIOOPERATIONFACTORYREGISTER_H
namespace EmbeddedIOOperations
{
	template<uint32_t idOffset, OperationArchitecture::OperationFactory *factory, ServiceRegistry *serviceRegistry>
	constexpr std::array<OperationArchitecture::OperationFactoryEntry, 32> EmbeddedIOOperationFactoryEntries ={{
		{ idOffset + 1, [](const void *config, size_t &sizeOut) { return Operation_AnalogPinRead::Create(config, sizeOut, serviceRegistry); } },
		{ idOffset + 2, [](const void *config, size_t &sizeOut) { return Operation_DigitalPinRead::Create(config, sizeOut, serviceRegistry); } },
		{ idOffset + 3, [](const void *config, size_t &sizeOut) { return Operation_DigitalPinInterruptRecord::Create(config, sizeOut, serviceRegistry); } },
		{ idOffset + 4, [](const void *config, size_t &sizeOut) { return Operation_DutyCyclePinRead::Create(config, sizeOut, serviceRegistry); } },
		{ idOffset + 5, [](const void *config, size_t &sizeOut) { return Operation_FrequencyPinRead::Create(config, sizeOut, serviceRegistry); } },
		{ idOffset + 6, [](const void *config, size_t &sizeOut) { return Operation_PulseWidthPinRead::Create(config, sizeOut, serviceRegistry); } },
		{ idOffset + 7, [](const void *config, size_t &sizeOut) { return Operation_DigitalPinWrite::Create(config, sizeOut, serviceRegistry); } },
		{ idOffset + 8, [](const void *config, size_t &sizeOut) { return Operation_PwmPinWritePeriodAndPulseWidth::Create(config, sizeOut, serviceRegistry); } },
		{ idOffset + 9, [](const void *config, size_t &sizeOut) { return Operation_GetTick::Create(serviceRegistry); } },
		{ idOffset + 10, [](const void *config, size_t &sizeOut) { return Operation_SecondsToTicks::Create(serviceRegistry); } },
		{ idOffset + 11, [](const void *config, size_t &sizeOut) { return Operation_TicksToSeconds::Create(serviceRegistry); } },
		{ idOffset + 12, [](const void *config, size_t &sizeOut) { return Operation_Record<float>::Create(config, sizeOut, serviceRegistry, factory); } },
		{ idOffset + 13, Operation_FIRFilter<float>::Create },
		{ idOffset + 14, [](const void *config, size_t &sizeOut) { return Operation_Interval::Create(config, sizeOut, serviceRegistry, factory); } },
		{ idOffset + 15, [](const void *config, size_t &sizeOut) { return Operation_CANReadData::Create(config, sizeOut, serviceRegistry, factory); } },
		{ idOffset + 16, [](const void *config, size_t &sizeOut) { return Operation_CANWriteData::Create(config, sizeOut, serviceRegistry); } },
		{ idOffset + 17, Operation_CANParseData::Create },
		{ idOffset + 18, Operation_CANPackData::Create },
		{ idOffset + 19, Operation_CANCRCJ1850::Create },
        { idOffset + 20, [](const void *config, size_t &sizeOut) { return Operation_PwmPinWriteFrequency::Create(config, sizeOut, serviceRegistry); } },
        { idOffset + 21, [](const void *config, size_t &sizeOut) { return Operation_PwmPinWritePulseWidth::Create(config, sizeOut, serviceRegistry); } },
        { idOffset + 22, [](const void *config, size_t &sizeOut) { return Operation_PwmPinWriteDutyCycle::Create(config, sizeOut, serviceRegistry); } },
        { idOffset + 23, [](const void *config, size_t &sizeOut) { return Operation_PwmPinWriteFrequencyAndPulseWidth::Create(config, sizeOut, serviceRegistry); } },
        { idOffset + 24, [](const void *config, size_t &sizeOut) { return Operation_PwmPinWriteFrequencyAndDutyCycle::Create(config, sizeOut, serviceRegistry); } },
        { idOffset + 25, [](const void *config, size_t &sizeOut) { return Operation_PwmPinReadFrequencyAndPulseWidth::Create(config, sizeOut, serviceRegistry); } },
        { idOffset + 26, [](const void *config, size_t &sizeOut) { return Operation_PwmPinReadFrequencyAndDutyCycle::Create(config, sizeOut, serviceRegistry); } },
        { idOffset + 27, [](const void *config, size_t &sizeOut) { return Operation_PwmPinReadPeriod::Create(config, sizeOut, serviceRegistry); } },
        { idOffset + 28, [](const void *config, size_t &sizeOut) { return Operation_PwmPinWritePeriod::Create(config, sizeOut, serviceRegistry); } },
        { idOffset + 29, [](const void *config, size_t &sizeOut) { return Operation_PwmPinReadPeriodAndDutyCycle::Create(config, sizeOut, serviceRegistry); } },
        { idOffset + 30, [](const void *config, size_t &sizeOut) { return Operation_PwmPinWritePeriodAndDutyCycle::Create(config, sizeOut, serviceRegistry); } },
        { idOffset + 31, [](const void *config, size_t &sizeOut) { return Operation_PwmPinReadPeriodAndPulseWidth::Create(config, sizeOut, serviceRegistry); } },
        { idOffset + 32, [](const void *config, size_t &sizeOut) { return Operation_HBridgeWrite::Create(config, sizeOut, serviceRegistry); } }
	}};
}
#endif