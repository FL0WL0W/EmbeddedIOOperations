#pragma once

#include "Operations/Binding.h"
#include <cmath>
#include "ITimerService.h"

namespace EmbeddedIOOperations
{
    template<const OperationArchitecture::Interpreter *Owner>
    struct Operation_IntervalConfig
    {
        float Period;

        OperationArchitecture::Operation<Owner> Operation() const
        {
            return {OperationArchitecture::Data<OperationArchitecture::Instruction>(this)};
        }

        bool Validate(size_t size) const
        {
            if (!std::isfinite(Period) || Period < 0) return false;
            const auto child = Operation();
            return child.Validate() && sizeof(*this) + child.Address->Size() == size;
        }
    };

    template<EmbeddedIOServices::ITimerService *const &TimerService,
             OperationArchitecture::Interpreter *const &Owner>
    class Operation_Interval
    {
    public:
        const Operation_IntervalConfig<Owner> &_config;

    protected:
        EmbeddedIOServices::tick_t _lastDeadline = 0;

        EmbeddedIOServices::tick_t IntervalTicks() const
        {
            return static_cast<EmbeddedIOServices::tick_t>(
                _config.Period * TimerService->GetTicksPerSecond());
        }

    public:
        bool Validate() const
        {
            return _config.Period * TimerService->GetTicksPerSecond() < 4294967296.0f;
        }

        OperationArchitecture::OperationSignature OperationSignature() const
        {
            return _config.Operation().OperationSignature();
        }

        explicit Operation_Interval(const Operation_IntervalConfig<Owner> &config) :
            _config(config)
        { }

        bool Initialize()
        {
            if (!_config.Operation().Initialize()) return false;
            const auto interval = IntervalTicks();
            if (!interval) return true;

            // Anchor deadlines to tick zero, even when the tune loads mid-period.
            // A deadline exactly at load time is due on the first execution.
            const auto tick = TimerService->GetTick();
            const auto position = tick % interval;
            const auto phase = interval / 2;
            _lastDeadline = tick - position + phase;
            if (position <= phase) _lastDeadline -= interval;
            return true;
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

            _config.Operation().Execute(variables);
        }
    };
}
