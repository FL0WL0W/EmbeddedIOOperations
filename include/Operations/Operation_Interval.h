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
        uint32_t RunImmediately = 0;

        OperationArchitecture::Operation<Owner> Operation() const
        {
            return {OperationArchitecture::Data<OperationArchitecture::Instruction>(this)};
        }

        bool Validate(size_t size) const
        {
            if (!std::isfinite(Period) || Period < 0 || RunImmediately > 1) return false;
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
        EmbeddedIOServices::tick_t _interval = 0;

    public:
        bool Validate() const
        {
            const auto frequency = TimerService->GetTicksPerSecond();
            // Immediate startup can leave almost two periods elapsed.
            return frequency && _config.Period * frequency <
                (_config.RunImmediately ? 2147483648.0f : 4294967296.0f);
        }

        OperationArchitecture::OperationSignature OperationSignature() const
        {
            const auto child = _config.Operation().OperationSignature();
            if (!child.Valid()) return child;
            return {child.NumberOfReturnVariables, child.NumberOfParameters + 1u, child.FirstReturn + 1u};
        }

        explicit Operation_Interval(const Operation_IntervalConfig<Owner> &config) :
            _config(config)
        { }

        bool Initialize()
        {
            if (!_config.Operation().Initialize()) return false;
            _interval = static_cast<EmbeddedIOServices::tick_t>(_config.Period * TimerService->GetTicksPerSecond());
            if (_interval) _deadline.Initialize(TimerService->GetTick(), _interval, _config.RunImmediately);
            return true;
        }

        void Execute(OperationArchitecture::Variable **variables)
        {
            const EmbeddedIOServices::tick_t now = *variables[0];
            if (_deadline.Due(now, _interval))
                _config.Operation().Execute(variables + 1);
        }
    };
}
