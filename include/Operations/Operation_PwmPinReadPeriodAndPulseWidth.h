#pragma once

#include "Operations/PwmPinRead.h"
#include <tuple>

namespace EmbeddedIOOperations
{
    template<EmbeddedIOServices::IPwmService *const &PwmService>
    struct Operation_PwmPinReadPeriodAndPulseWidth : PwmPinRead<PwmService>
    {
        std::tuple<float, float> Execute()
        {
            float period;
            float pulseWidth;
            PwmService->ReadPeriodAndPulseWidth(this->Configuration().Pin, period, pulseWidth);
            return {period, pulseWidth};
        }
    };
}
