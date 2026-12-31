#pragma once

#include "Operations/Binding.h"
#include <cmath>
#include "Record.h"
#include <atomic>
#include <memory>

namespace EmbeddedIOOperations
{
    template<const OperationArchitecture::Interpreter *Owner>
    struct Operation_RecordConfig
    {
        float Period;
        uint16_t Length;
        uint16_t Reserved;

        OperationArchitecture::Operation<Owner> SampleOperation() const
        {
            return {OperationArchitecture::Data<OperationArchitecture::Instruction>(this)};
        }

        bool Validate(size_t size) const
        {
            if (!Length || !std::isfinite(Period) || Period < 0) return false;
            const auto child = SampleOperation();
            return child.Validate({1, 0}) && sizeof(*this) + child.Address->Size() == size;
        }
    };

    template<typename state_t, EmbeddedIOServices::ITimerService *const &TimerService,
             OperationArchitecture::Interpreter *const &Owner>
    class Operation_Record
    {
    public:
        const Operation_RecordConfig<Owner> &_config;

    protected:
        Record<state_t> _record;

        // The timer owns each one-shot callback. An outstanding callback can
        // outlive the recorder, so detach its target on teardown.
        struct Sampling
        {
            Operation_Record *volatile target;
            EmbeddedIOServices::tick_t deadline;
        };
        std::shared_ptr<Sampling> _sampling;

        EmbeddedIOServices::tick_t PeriodTicks() const
        {
            return static_cast<EmbeddedIOServices::tick_t>(_config.Period * _record.TicksPerSecond);
        }

        void StartSampling(EmbeddedIOServices::tick_t period)
        {
            if (!_sampling)
            {
                _sampling = std::make_shared<Sampling>();
                _sampling->target = this;
            }
            _sampling->deadline = TimerService->GetTick() + period;
            ScheduleSample();
        }

        void ScheduleSample()
        {
            TimerService->ScheduleCallBack([sampling = _sampling]() {
                if (auto *target = sampling->target)
                    target->SampleOnInterval();
            }, _sampling->deadline);
        }

        void SampleOnInterval()
        {
            const auto period = PeriodTicks();
            if (!period) return;

            Sample();
            // Stay on the original grid, skipping missed periods across tick wrap.
            const auto now = TimerService->GetTick();
            const auto elapsed = now - _sampling->deadline;
            _sampling->deadline = now + (period - elapsed % period);
            ScheduleSample();
        }

    public:
        bool Validate() const
        {
            return _record.Frames && _config.Period * TimerService->GetTicksPerSecond() < 4294967296.0f;
        }

        static void *Create(OperationArchitecture::StateArena &arena, const void *data)
        {
            const auto &config = *static_cast<const Operation_RecordConfig<Owner> *>(data);
            auto *frames = arena.Array<Frame<state_t>>(config.Length);
            return arena.Create<Operation_Record>(config, frames);
        }

        Operation_Record(const Operation_RecordConfig<Owner> &config, Frame<state_t> *frames) : _config(config)
        {
            _record.Frames = frames;
        }

        bool Initialize()
        {
            if (!_config.SampleOperation().Initialize()) return false;
            _record.TicksPerSecond = TimerService->GetTicksPerSecond();
            _record.Length = _config.Length;
            const auto period = PeriodTicks();
            if (period) StartSampling(period);
            return true;
        }

        ~Operation_Record()
        {
            if (_sampling)
                _sampling->target = nullptr;
        }

        Record<state_t> Execute()
        {
            if (!_record.Length) return {};

            const auto index = _record.Last;
            std::atomic_signal_fence(std::memory_order_acquire);
            const auto last = _record.Frames[index];
            if (last.Valid && EmbeddedIOServices::ITimerService::TickLessThanTick(TimerService->GetTick(), last.Tick))
            {
                for (frameindex_t i = 0; i < _record.Length; ++i)
                    _record.Frames[i].Valid = false;
            }

            const auto period = PeriodTicks();
            if (!period)
                Sample();
            else if (_sampling.use_count() <= 1)
            {
                // A full timer queue drops the callback and its reference.
                StartSampling(period);
            }

            return _record;
        }

        void Sample()
        {
            const frameindex_t last = (_record.Last + 1) % _record.Length;
            _record.Frames[last].State = _config.SampleOperation().template Execute<state_t>();
            _record.Frames[last].Tick = TimerService->GetTick();
            _record.Frames[last].Valid = true;
            std::atomic_signal_fence(std::memory_order_release);
            _record.Last = last;
        }
    };

    template<EmbeddedIOServices::ITimerService *const &TimerService,
             OperationArchitecture::Interpreter *const &Owner>
    using Operation_RecordFloat = Operation_Record<float, TimerService, Owner>;
}
