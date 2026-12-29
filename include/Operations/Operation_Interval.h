#pragma once

#include "Operations/Binding.h"
#include "ITimerService.h"

namespace EmbeddedIOOperations
{
    struct Operation_IntervalConfig
    {
        float Period;
    };

    template<EmbeddedIOServices::ITimerService *const &TimerService>
    class Operation_Interval
        : public OperationArchitecture::ConfiguredOperation<Operation_IntervalConfig>
    {
    protected:
        OperationArchitecture::OperationReference _operation;
        EmbeddedIOServices::tick_t _startTick = 0;

    public:
        static constexpr size_t Slots = 0;

        static constexpr int ChildSlots = OperationArchitecture::OperationEntry::Forward;

        static int Check(const void *data, size_t)
        {
            const float ticks = static_cast<const Config *>(data)->Period * TimerService->GetTicksPerSecond();
            return ticks >= 0 && ticks < 4294967296.0f ? 0 : -1;
        }

        static void *Create(const void *data, OperationArchitecture::OperationReference child)
        {
            return new (std::nothrow) Operation_Interval(child, static_cast<const Config *>(data));
        }

        Operation_Interval(OperationArchitecture::OperationReference operation, const Config *config) :
            ConfiguredOperation(config),
            _operation(operation)
        { }

        void ExecuteFrame(OperationArchitecture::Variable **variables)
        {
            const auto intervalTicks = static_cast<EmbeddedIOServices::tick_t>(
                Configuration().Period * TimerService->GetTicksPerSecond());
            const EmbeddedIOServices::tick_t tick = TimerService->GetTick();
            if(tick - _startTick > intervalTicks * 2)
            {
                _startTick = tick;
            }
            else if (tick - _startTick < intervalTicks)
            {
                return;
            }
            else
            {
                _startTick += intervalTicks;
            }

            _operation.Invoke(variables);
        }
    };
}
