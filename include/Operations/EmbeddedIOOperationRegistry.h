#pragma once

#include "EmbeddedIOOperationServices.h"
#include "Operations/Binding.h"
#include "Operations/Operation_AnalogPinRead.h"
#include "Operations/Operation_CANCRCJ1850.h"
#include "Operations/Operation_CANPackData.h"
#include "Operations/Operation_CANParseData.h"
#include "Operations/Operation_CANReadData.h"
#include "Operations/Operation_CANWriteData.h"
#include "Operations/Operation_CreateISOTPService.h"
#include "Operations/Operation_DeltaTime.h"
#include "Operations/Operation_DigitalPinInterruptRecord.h"
#include "Operations/Operation_DigitalPinRead.h"
#include "Operations/Operation_DigitalPinWrite.h"
#include "Operations/Operation_DutyCyclePinRead.h"
#include "Operations/Operation_FIRFilter.h"
#include "Operations/Operation_FrequencyPinRead.h"
#include "Operations/Operation_GetTick.h"
#include "Operations/Operation_HBridgeWrite.h"
#include "Operations/Operation_Interval.h"
#include "Operations/Operation_PulseWidthPinRead.h"
#include "Operations/Operation_PwmPinReadFrequencyAndDutyCycle.h"
#include "Operations/Operation_PwmPinReadFrequencyAndPulseWidth.h"
#include "Operations/Operation_PwmPinReadPeriod.h"
#include "Operations/Operation_PwmPinReadPeriodAndDutyCycle.h"
#include "Operations/Operation_PwmPinReadPeriodAndPulseWidth.h"
#include "Operations/Operation_PwmPinWriteDutyCycle.h"
#include "Operations/Operation_PwmPinWriteFrequency.h"
#include "Operations/Operation_PwmPinWriteFrequencyAndDutyCycle.h"
#include "Operations/Operation_PwmPinWriteFrequencyAndPulseWidth.h"
#include "Operations/Operation_PwmPinWritePeriod.h"
#include "Operations/Operation_PwmPinWritePeriodAndDutyCycle.h"
#include "Operations/Operation_PwmPinWritePeriodAndPulseWidth.h"
#include "Operations/Operation_PwmPinWritePulseWidth.h"
#include "Operations/Operation_SENTRead.h"
#include "Operations/Operation_Record.h"
#include "Operations/Operation_SecondsToTicks.h"
#include "Operations/Operation_TickDifference.h"
#include "Operations/Operation_TicksToSeconds.h"

namespace EmbeddedIOOperations::IO
{
    template<class Services>
    constexpr auto Operations()
    {
        using namespace OperationArchitecture;
        return MakeOperations(
            Bind<Operation_AnalogPinRead, Services::AnalogService>(20001),
            Bind<Operation_DigitalPinRead, Services::DigitalService>(20002),
            Bind<Operation_DigitalPinInterruptRecord, Services::DigitalService, Services::TimerService>(20003),
            Bind<Operation_DutyCyclePinRead, Services::PwmService>(20004),
            Bind<Operation_FrequencyPinRead, Services::PwmService>(20005),
            Bind<Operation_PulseWidthPinRead, Services::PwmService>(20006),
            Bind<Operation_DigitalPinWrite, Services::DigitalService>(
                Operation_DigitalPinWrite<Services::DigitalService>::Id),
            Bind<Operation_PwmPinWritePeriodAndPulseWidth, Services::PwmService>(20008),
            Bind<Operation_GetTick, Services::TimerService>(20009),
            Bind<Operation_SecondsToTicks, Services::TimerService>(20010),
            Bind<Operation_TicksToSeconds, Services::TimerService>(20011),
            Bind<Operation_RecordFloat, Services::TimerService, Services::Interpreter>(20012),
            Bind<Operation_FIRFilter<float>>(20013),
            Bind<Operation_Interval, Services::TimerService, Services::Interpreter>(20014),
            Bind<Operation_CANReadData, Services::CANService, Services::Interpreter>(20015),
            Bind<Operation_CANWriteData, Services::CANService>(20016),
            Bind<Operation_CANParseData>(20017),
            Bind<Operation_CANPackData>(20018),
            Bind<Operation_CANCRCJ1850>(20019),
            Bind<Operation_PwmPinWriteFrequency, Services::PwmService>(20020),
            Bind<Operation_PwmPinWritePulseWidth, Services::PwmService>(20021),
            Bind<Operation_PwmPinWriteDutyCycle, Services::PwmService>(20022),
            Bind<Operation_PwmPinWriteFrequencyAndPulseWidth, Services::PwmService>(20023),
            Bind<Operation_PwmPinWriteFrequencyAndDutyCycle, Services::PwmService>(20024),
            Bind<Operation_PwmPinReadFrequencyAndPulseWidth, Services::PwmService>(20025),
            Bind<Operation_PwmPinReadFrequencyAndDutyCycle, Services::PwmService>(20026),
            Bind<Operation_PwmPinReadPeriod, Services::PwmService>(20027),
            Bind<Operation_PwmPinWritePeriod, Services::PwmService>(20028),
            Bind<Operation_PwmPinReadPeriodAndDutyCycle, Services::PwmService>(20029),
            Bind<Operation_PwmPinWritePeriodAndDutyCycle, Services::PwmService>(20030),
            Bind<Operation_PwmPinReadPeriodAndPulseWidth, Services::PwmService>(20031),
            Bind<Operation_HBridgeWrite, Services::DigitalService, Services::PwmService>(20032),
            Bind<Operation_CreateISOTPService, Services::CANService, Services::TimerService, Services::Registry>(20033),
            Bind<Operation_DeltaTime, Services::TimerService>(20035),
            Bind<Operation_TickDifference>(20036),
            Bind<Operation_SENTRead, Services::SENTService>(20037)
        );
    }
}
