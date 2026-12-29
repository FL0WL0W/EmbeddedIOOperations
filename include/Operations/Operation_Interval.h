#pragma once

#include "Operations/Binding.h"
#include "ITimerService.h"

namespace EmbeddedIOOperations
{
    struct Operation_IntervalConfig
    {
        float Period;

        bool Valid() const { return Period >= 0; }

        template<const OperationArchitecture::Interpreter *Owner>
        OperationArchitecture::Operation<Owner> Operation() const
        {
            return {reinterpret_cast<const OperationArchitecture::Instruction *>(this + 1)};
        }
    };

    template<EmbeddedIOServices::ITimerService *const &TimerService,
             OperationArchitecture::Interpreter *const &Interpreter>
    class Operation_Interval
        : public OperationArchitecture::ConfiguredOperation<Operation_IntervalConfig>
    {
    protected:
        EmbeddedIOServices::tick_t _startTick = 0;

    public:
        static constexpr int ChildVariableCount = OperationArchitecture::OperationEntry::Forward;

        bool Valid() const
        {
            return Configuration().Valid() &&
                   Configuration().Period * TimerService->GetTicksPerSecond() < 4294967296.0f;
        }

        explicit Operation_Interval(const Config *config) :
            ConfiguredOperation(config)
        { }

        void Execute(OperationArchitecture::Variable **variables)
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

            Configuration().template Operation<Interpreter>().Execute(variables);
        }
    };
}
