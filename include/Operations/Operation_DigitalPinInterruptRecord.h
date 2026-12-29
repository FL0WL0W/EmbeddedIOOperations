#pragma once

#include "Operations/Interpreter.h"
#include "Record.h"
#include "IDigitalService.h"

namespace EmbeddedIOOperations
{
    struct Operation_DigitalPinInterruptRecordConfig
    {
        uint16_t Pin;
        uint8_t Inverted;
        uint8_t Reserved;
        uint16_t Length;
        uint16_t Padding;
    };

    template<EmbeddedIOServices::IDigitalService *const &DigitalService,
             EmbeddedIOServices::ITimerService *const &TimerService>
    class Operation_DigitalPinInterruptRecord
    {
    protected:
        const uint16_t _pin;
        const bool _inverted;
        RecordBuffer<bool> _record;

    public:
        using Config = Operation_DigitalPinInterruptRecordConfig;

        static int Check(const void *data, size_t)
        {
            return static_cast<const Config *>(data)->Length ? 1 : -1;
        }

        static void *Create(const void *data, OperationArchitecture::OperationReference)
        {
            const auto &config = *static_cast<const Config *>(data);
            return CreateRecorder<Operation_DigitalPinInterruptRecord>(config.Pin, config.Inverted != 0, config.Length);
        }

        Operation_DigitalPinInterruptRecord(uint16_t pin, bool inverted, uint16_t length) :
            _pin(pin),
            _inverted(inverted),
            _record(length, TimerService->GetTicksPerSecond())
        {
            if (_record.Frames && _record.Length)
                DigitalService->AttachInterrupt(_pin, [this]() { this->Sample(); });
        }

        ~Operation_DigitalPinInterruptRecord()
        {
            if (_record.Frames && _record.Length)
                DigitalService->DetachInterrupt(_pin);
        }

        Record<bool> Execute()
        {
            const uint16_t last = _record.Last;
            if(!_record.Frames[last].Valid)
                return _record;

            const uint16_t length = _record.Length;
            const EmbeddedIOServices::tick_t tick = TimerService->GetTick();
            if(EmbeddedIOServices::ITimerService::TickLessThanTick(tick, _record.Frames[last].Tick))
            {
                for(frameindex_t i = 0; i < length; i++)
                {
                     _record.Frames[i].Valid = false;
                }
            }

            return _record;
        }

        void Sample()
        {
            const uint16_t last = (_record.Last + 1) % _record.Length;
            _record.Frames[last].Tick = TimerService->GetTick();
            _record.Frames[last].State = DigitalService->Read(_pin) ^ _inverted;
            //only record toggles
            if(_record.Frames[last].State == _record.Frames[_record.Last].State && _record.Frames[_record.Last].Valid)
                return;
            _record.Frames[last].Valid = true;
            _record.Last = last;
        }

        bool Valid() const { return _record.Frames != nullptr; }
    };
}
