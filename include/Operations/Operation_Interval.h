#pragma once

#include "Operations/Binding.h"
#include "PeriodicDeadline.h"
#include <cmath>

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
        PeriodicDeadline _deadline;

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
            if (interval) _deadline.Initialize(TimerService->GetTick(), interval);
            return true;
        }

        void Execute(OperationArchitecture::Variable **variables)
        {
            const auto interval = IntervalTicks();
            if (_deadline.Due(TimerService->GetTick(), interval))
                _config.Operation().Execute(variables);
        }
    };
}
