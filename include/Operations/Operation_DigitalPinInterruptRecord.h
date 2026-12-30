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
        Record<bool> _record;

    public:
        static void *Create(OperationArchitecture::StateArena &arena, const void *data)
        {
            const auto *config = static_cast<const Config *>(data);
            auto *frames = arena.Array<Frame<bool>>(config->Length);
            return arena.Create<Operation_DigitalPinInterruptRecord>(config, frames);
        }

        Operation_DigitalPinInterruptRecord(const Config *config, Frame<bool> *frames) : ConfiguredOperation(config)
        {
            _record.Frames = frames;
        }

        bool Initialize()
        {
            _record.TicksPerSecond = TimerService->GetTicksPerSecond();
            if (!_record.Frames) return false;
            _record.Length = Configuration().Length;
            DigitalService->AttachInterrupt(Configuration().Pin, *TimerService,
                [this](EmbeddedIOServices::tick_t tick) { this->Sample(tick); });
            return true;
        }

        ~Operation_DigitalPinInterruptRecord()
        {
            if (_record.Frames && _record.Length)
                DigitalService->DetachInterrupt(Configuration().Pin);
        }

        Record<bool> Execute()
        {
            if (!_record.Length) return {};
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

        void Sample(EmbeddedIOServices::tick_t tick)
        {
            const auto &config = Configuration();
            const uint16_t last = (_record.Last + 1) % _record.Length;
            _record.Frames[last].Tick = tick;
            _record.Frames[last].State = DigitalService->Read(config.Pin) != (config.Inverted != 0);
            //only record toggles
            if(_record.Frames[last].State == _record.Frames[_record.Last].State && _record.Frames[_record.Last].Valid)
                return;
            _record.Frames[last].Valid = true;
            _record.Last = last;
        }
    };
}
