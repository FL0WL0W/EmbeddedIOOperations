#pragma once

#include "ITimerService.h"

namespace EmbeddedIOOperations
{
    template<EmbeddedIOServices::ITimerService *const &TimerService>
    struct Operation_TicksToSeconds
    {
        float Execute(EmbeddedIOServices::tick_t ticks)
        {
            return static_cast<float>(ticks) / TimerService->GetTicksPerSecond();
        }
    };
}
