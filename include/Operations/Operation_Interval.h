#pragma once

#include "Operations/Interpreter.h"
#include <new>
#include "ITimerService.h"

namespace EmbeddedIOOperations
{
    template<EmbeddedIOServices::ITimerService *const &TimerService>
    class Operation_Interval
    {
    protected:
        OperationArchitecture::OperationReference _operation;
        const EmbeddedIOServices::tick_t _intervalTick;
        EmbeddedIOServices::tick_t _startTick = 0;

    public:
        static constexpr size_t Slots = 0;

        using Config = float;
        static constexpr int ChildSlots = OperationArchitecture::OperationEntry::Forward;

        static int Check(const void *data, size_t)
        {
            const float ticks = *static_cast<const Config *>(data) * TimerService->GetTicksPerSecond();
            return ticks >= 0 && ticks < 4294967296.0f ? 0 : -1;
        }

        static void *Create(const void *data, OperationArchitecture::OperationReference child)
        {
            return new (std::nothrow) Operation_Interval(child, *static_cast<const Config *>(data));
        }

        Operation_Interval(OperationArchitecture::OperationReference operation, const float intervalTime) :
            _operation(operation),
            _intervalTick(intervalTime * TimerService->GetTicksPerSecond())
        { }

        void ExecuteFrame(OperationArchitecture::Variable **variables)
        {
            const EmbeddedIOServices::tick_t tick = TimerService->GetTick();
            if(tick - _startTick > _intervalTick * 2)
            {
                _startTick = tick;
            }
            else if (tick - _startTick < _intervalTick)
            {
                return;
            }
            else
            {
                _startTick += _intervalTick;
            }

            _operation.Invoke(variables);
        }
    };
}
