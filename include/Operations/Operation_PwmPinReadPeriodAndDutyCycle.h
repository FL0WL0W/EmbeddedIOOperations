#pragma once

#include "Operations/PwmPinRead.h"
#include <tuple>

namespace EmbeddedIOOperations
{
    template<EmbeddedIOServices::IPwmService *const &PwmService>
    struct Operation_PwmPinReadPeriodAndDutyCycle : PwmPinRead<PwmService>
    {
        std::tuple<float, float> Execute()
        {
            float period;
            float dutyCycle;
            PwmService->ReadPeriodAndDutyCycle(this->Configuration().Pin, period, dutyCycle);
            return {period, dutyCycle};
        }
    };
}
