#pragma once

#include "Operations/Binding.h"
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

        bool Valid() const { return Length != 0; }
    };

    template<EmbeddedIOServices::IDigitalService *const &DigitalService,
             EmbeddedIOServices::ITimerService *const &TimerService>
    class Operation_DigitalPinInterruptRecord
        : public OperationArchitecture::ConfiguredOperation<Operation_DigitalPinInterruptRecordConfig>
    {
    protected:
        RecordBuffer<bool> _record;

    public:
        explicit Operation_DigitalPinInterruptRecord(const Config *config) : ConfiguredOperation(config) { }

        bool Initialize()
        {
            _record.TicksPerSecond = TimerService->GetTicksPerSecond();
            _record.Initialize(Configuration().Length);
            if (!_record.Frames) return false;
            DigitalService->AttachInterrupt(Configuration().Pin, [this]() { this->Sample(); });
            return true;
        }

        ~Operation_DigitalPinInterruptRecord()
        {
            if (_record.Frames && _record.Length)
                DigitalService->DetachInterrupt(Configuration().Pin);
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
            const auto &config = Configuration();
            const uint16_t last = (_record.Last + 1) % _record.Length;
            _record.Frames[last].Tick = TimerService->GetTick();
            _record.Frames[last].State = DigitalService->Read(config.Pin) != (config.Inverted != 0);
            //only record toggles
            if(_record.Frames[last].State == _record.Frames[_record.Last].State && _record.Frames[_record.Last].Valid)
                return;
            _record.Frames[last].Valid = true;
            _record.Last = last;
        }
    };
}
