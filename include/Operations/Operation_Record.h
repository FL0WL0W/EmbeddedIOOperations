#pragma once

#include "Operations/Interpreter.h"
#include "Record.h"
#include <atomic>
#include <memory>

namespace EmbeddedIOOperations
{
    struct Operation_RecordConfig
    {
        float Period;
        uint16_t Length;
        uint16_t Reserved;
    };

    template<typename state_t, EmbeddedIOServices::ITimerService *const &TimerService>
    class Operation_Record
    {
    protected:
        OperationArchitecture::OperationReference _sampleOperation;
        RecordBuffer<state_t> _record;
        const EmbeddedIOServices::tick_t _sampleRateTicks;

        // The timer owns each one-shot callback. An outstanding callback can
        // outlive the recorder, so detach its target on teardown.
        struct Sampling
        {
            Operation_Record *volatile target;
            EmbeddedIOServices::tick_t deadline;
        };
        std::shared_ptr<Sampling> _sampling;

        void ScheduleSample()
        {
            TimerService->ScheduleCallBack([sampling = _sampling]() {
                if (auto *target = sampling->target)
                    target->SampleOnInterval();
            }, _sampling->deadline);
        }

        void SampleOnInterval()
        {
            Sample();
            // Stay on the original grid, skipping missed periods across tick wrap.
            const auto now = TimerService->GetTick();
            const auto elapsed = now - _sampling->deadline;
            _sampling->deadline = now + (_sampleRateTicks - elapsed % _sampleRateTicks);
            ScheduleSample();
        }

    public:
        using Config = Operation_RecordConfig;
        static constexpr int ChildSlots = 1;

        static int Check(const void *data, size_t)
        {
            const auto &config = *static_cast<const Config *>(data);
            const float ticks = config.Period * TimerService->GetTicksPerSecond();
            return config.Length && config.Period >= 0 && ticks < 4294967296.0f ? 1 : -1;
        }

        static void *Create(const void *data, OperationArchitecture::OperationReference child)
        {
            const auto &config = *static_cast<const Config *>(data);
            return CreateRecorder<Operation_Record>(child, config.Period, config.Length);
        }

        // The serialized sampleRate is a period in seconds. Zero samples on Execute.
        Operation_Record(OperationArchitecture::OperationReference sampleOperation, float sampleRate, uint16_t length) :
            _sampleOperation(sampleOperation),
            _record(length, TimerService->GetTicksPerSecond()),
            _sampleRateTicks(sampleRate > 0 ? sampleRate * _record.TicksPerSecond : 0)
        {
            if (_sampleRateTicks && _record.Length && _record.Frames)
            {
                _sampling = std::make_shared<Sampling>();
                _sampling->target = this;
                _sampling->deadline = TimerService->GetTick() + _sampleRateTicks;
                ScheduleSample();
            }
        }

        ~Operation_Record()
        {
            if (_sampling)
                _sampling->target = nullptr;
        }

        bool Valid() const { return _record.Frames != nullptr; }

        Record<state_t> Execute()
        {
            if (!_record.Length || !_record.Frames)
                return _record;

            const auto index = _record.Last;
            std::atomic_signal_fence(std::memory_order_acquire);
            const auto last = _record.Frames[index];
            if (last.Valid && EmbeddedIOServices::ITimerService::TickLessThanTick(TimerService->GetTick(), last.Tick))
            {
                for (frameindex_t i = 0; i < _record.Length; ++i)
                    _record.Frames[i].Valid = false;
            }

            if (!_sampleRateTicks)
                Sample();
            else if (_sampling.use_count() == 1)
            {
                // A full timer queue drops the callback and its reference.
                _sampling->deadline = TimerService->GetTick() + _sampleRateTicks;
                ScheduleSample();
            }

            return _record;
        }

        void Sample()
        {
            const frameindex_t last = (_record.Last + 1) % _record.Length;
            _record.Frames[last].State = _sampleOperation.Read<state_t>();
            _record.Frames[last].Tick = TimerService->GetTick();
            _record.Frames[last].Valid = true;
            std::atomic_signal_fence(std::memory_order_release);
            _record.Last = last;
        }
    };

    template<EmbeddedIOServices::ITimerService *const &TimerService>
    using Operation_RecordFloat = Operation_Record<float, TimerService>;
}
