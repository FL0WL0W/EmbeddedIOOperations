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
        EmbeddedIOServices::tick_t _lastDeadline = 0;

        EmbeddedIOServices::tick_t IntervalTicks() const
        {
            return static_cast<EmbeddedIOServices::tick_t>(
                Configuration().Period * TimerService->GetTicksPerSecond());
        }

    public:
        static constexpr OperationArchitecture::OperationEntry::Forward ChildSignature{};

        bool Valid() const
        {
            return Configuration().Valid() &&
                   Configuration().Period * TimerService->GetTicksPerSecond() < 4294967296.0f;
        }

        explicit Operation_Interval(const Config *config) :
            ConfiguredOperation(config)
        { }

        void Initialize()
        {
            const auto interval = IntervalTicks();
            if (!interval) return;

            // Anchor deadlines to tick zero, even when the tune loads mid-period.
            // A deadline exactly at load time is due on the first execution.
            const auto tick = TimerService->GetTick();
            const auto position = tick % interval;
            const auto phase = interval / 2;
            _lastDeadline = tick - position + phase;
            if (position <= phase) _lastDeadline -= interval;
        }

        void Execute(OperationArchitecture::Variable **variables)
        {
            const auto interval = IntervalTicks();
            const auto tick = TimerService->GetTick();
            const auto elapsed = tick - _lastDeadline;
            if (elapsed < interval) return;

            // Skip missed deadlines without shifting the phase or replaying work.
            if (!interval) _lastDeadline = tick;
            else if (elapsed - interval >= interval) _lastDeadline = tick - elapsed % interval;
            else _lastDeadline += interval;

            Configuration().template Operation<Interpreter>().Execute(variables);
        }
    };
}
