#pragma once

#include "Operations/Binding.h"
#include "Record.h"

namespace EmbeddedIOOperations
{
    struct Operation_FIRFilterConfig
    {
        float SampleRate;
        uint16_t Order;
        uint16_t Reserved;

        const float *Coefficients() const { return reinterpret_cast<const float *>(this + 1); }
        bool Valid(size_t bytes) const
        {
            return SampleRate > 0 && Order && bytes - sizeof(*this) == Order * sizeof(float);
        }
    };

    template<class state_t>
    struct Operation_FIRFilter : OperationArchitecture::ConfiguredOperation<Operation_FIRFilterConfig>
    {
        state_t Execute(Record<state_t> record)
        {
            const auto &config = Configuration();
            const uint16_t length = record.Length;
            if (!length || !record.Frames || !config.Order) return {};
            const uint16_t last = record.Last;
            const Frame<state_t> *lastFrame = &record.Frames[last];
            const uint16_t lastPlusOne = Record<state_t>::Add(last, 1, length);
            const float period = config.SampleRate * record.TicksPerSecond;
            if (!(period >= 1 && period < 4294967296.0f)) return {};
            const auto sampleRateTicks = static_cast<EmbeddedIOServices::tick_t>(period);
            const float *coefficients = config.Coefficients();
            state_t filteredValue = 0;
            if(lastFrame->Valid)
            {
                filteredValue = lastFrame->State * coefficients[0];
                const Frame<state_t> *previousFrame = lastFrame;
                uint16_t i = 1;
                for (auto frameIndex = Record<state_t>::Subtract(last, 1, length);
                     i < config.Order && frameIndex != lastPlusOne;
                     frameIndex = Record<state_t>::Subtract(frameIndex, 1, length))
                {
                    const Frame<state_t> *frame = &record.Frames[frameIndex];
                    if(!frame->Valid)
                        break;

                    //interpolation
                    EmbeddedIOServices::tick_t nextCoefficientTick = lastFrame->Tick + i * sampleRateTicks;
                    EmbeddedIOServices::tick_t previousFrameTick = previousFrame->Tick;
                    const EmbeddedIOServices::tick_t deltaTick = frame->Tick - previousFrame->Tick;
                    if (!deltaTick) break;
                    const state_t deltaState = ((frame->State - previousFrame->State) * deltaTick) / sampleRateTicks;
                    if(EmbeddedIOServices::ITimerService::TickLessThanTick(frame->Tick, nextCoefficientTick))
                    {
                        filteredValue += (deltaState * coefficients[i] * (nextCoefficientTick - previousFrameTick)) / deltaTick;
                        while(++i < config.Order)
                        {
                            previousFrameTick = nextCoefficientTick;
                            nextCoefficientTick += sampleRateTicks;
                            if(EmbeddedIOServices::ITimerService::TickLessThanTick(frame->Tick, nextCoefficientTick))
                            {
                                filteredValue += (deltaState * coefficients[i] * (nextCoefficientTick - previousFrameTick)) / deltaTick;
                            }
                            else
                            {
                                filteredValue += (deltaState * coefficients[i] * (frame->Tick - nextCoefficientTick)) / deltaTick;
                                break;
                            }
                        }
                    }
                    else
                    {
                        filteredValue += deltaState * coefficients[i];
                    }

                    previousFrame = frame;
                }
            }

            return filteredValue;
        }
    };
}
