#pragma once

#include "ITimerService.h"

namespace EmbeddedIOOperations
{
    template<EmbeddedIOServices::ITimerService *const &TimerService>
    struct Operation_SecondsToTicks
    {
        EmbeddedIOServices::tick_t Execute(float seconds)
        {
            return static_cast<EmbeddedIOServices::tick_t>(TimerService->GetTicksPerSecond() * seconds);
        }
    };
}
