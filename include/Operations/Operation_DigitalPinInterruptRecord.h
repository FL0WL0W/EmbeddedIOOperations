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

        bool Validate() const { return Length != 0; }
    };

    template<EmbeddedIOServices::IDigitalService *const &DigitalService,
             EmbeddedIOServices::ITimerService *const &TimerService>
    class Operation_DigitalPinInterruptRecord
    {
    public:
        const Operation_DigitalPinInterruptRecordConfig &_config;

    protected:
        Record<bool> _record;

    public:
        static void *Create(OperationArchitecture::StateArena &arena, const void *data)
        {
            const auto &config = *static_cast<const Operation_DigitalPinInterruptRecordConfig *>(data);
            auto *frames = arena.Array<Frame<bool>>(config.Length);
            return arena.Create<Operation_DigitalPinInterruptRecord>(config, frames);
        }

        Operation_DigitalPinInterruptRecord(const Operation_DigitalPinInterruptRecordConfig &config, Frame<bool> *frames) : _config(config)
        {
            _record.Frames = frames;
        }

        bool Validate() const { return _record.Frames != nullptr; }

        bool Initialize()
        {
            _record.TicksPerSecond = TimerService->GetTicksPerSecond();
            _record.Length = _config.Length;
            DigitalService->AttachInterrupt(_config.Pin, *TimerService,
                [this](EmbeddedIOServices::tick_t tick) { this->Sample(tick); });
            return true;
        }

        ~Operation_DigitalPinInterruptRecord()
        {
            if (_record.Frames && _record.Length)
                DigitalService->DetachInterrupt(_config.Pin);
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
            const uint16_t last = (_record.Last + 1) % _record.Length;
            _record.Frames[last].Tick = tick;
            _record.Frames[last].State = DigitalService->Read(_config.Pin) != (_config.Inverted != 0);
            //only record toggles
            if(_record.Frames[last].State == _record.Frames[_record.Last].State && _record.Frames[_record.Last].Valid)
                return;
            _record.Frames[last].Valid = true;
            _record.Last = last;
        }
    };
}
