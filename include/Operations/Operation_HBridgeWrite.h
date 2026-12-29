#pragma once

#include "Operations/Interpreter.h"
#include <new>
#include <cmath>
#include "IDigitalService.h"
#include "IPwmService.h"

namespace EmbeddedIOOperations
{
    struct Operation_HBridgeWriteConfig
    {
        uint16_t PwmPin;
        uint16_t Direction1Pin;
        uint16_t Direction2Pin;
        float FrequencyHz;
        uint8_t StateFlags;
    };

    // A logic-level H-bridge driver with one PWM and two direction inputs.
    // Execute inputs: signed duty [-1, 1], enable. Positive selects DIR1;
    // negative selects DIR2. Invalid duty commands use the disabled state.
    // Construction initializes PWM at 0% duty. Direction pins are initialized
    // to the requested state on the first Execute. The driver is responsible
    // for transistor switching/dead time.
    //
    // Serialized config: UINT16 pwmPin, UINT16 direction1Pin,
    // UINT16 direction2Pin, FLOAT frequencyHz (Hz), UINT8 stateFlags.
    // Low/high nibbles specify raw zero-duty/disabled output levels. A PWM
    // high bit means steady 100% duty; clear means 0%. Bits 3 and 7 are reserved.
    // Brake/coast interpretations depend on the external driver's truth table.
    template<EmbeddedIOServices::IDigitalService *const &DigitalService,
             EmbeddedIOServices::IPwmService *const &PwmService>
    class Operation_HBridgeWrite
    {
    public:
        using Config = Operation_HBridgeWriteConfig;

        enum StateFlags : uint8_t
        {
            ZeroDirection1High = 0x01,
            ZeroDirection2High = 0x02,
            ZeroPwmHigh = 0x04,
            DisabledDirection1High = 0x10,
            DisabledDirection2High = 0x20,
            DisabledPwmHigh = 0x40
        };

        static void *Create(const void *data, OperationArchitecture::OperationReference)
        {
            const auto &config = *static_cast<const Config *>(data);
            return new (std::nothrow) Operation_HBridgeWrite(config.PwmPin, config.Direction1Pin,
                config.Direction2Pin, config.FrequencyHz, config.StateFlags);
        }

        Operation_HBridgeWrite(uint16_t pwmPin, uint16_t direction1Pin,
            uint16_t direction2Pin, float frequencyHz, uint8_t stateFlags)
            : _pwmPin(pwmPin),
              _direction1Pin(direction1Pin), _direction2Pin(direction2Pin),
              _zeroState(stateFlags & 0x07U), _disabledState((stateFlags >> 4U) & 0x07U)
        {
            const float period = 1.0f / frequencyHz;

            // Direction pins remain untouched until the first command is known.
            PwmService->InitOutput(_pwmPin, period, 0.0f);
        }

        void Execute(float signedDuty, bool enable)
        {
            if (!enable || !std::isfinite(signedDuty) || signedDuty < -1.0f || signedDuty > 1.0f)
                ApplyState(_disabledState);
            else if (signedDuty == 0.0f)
                ApplyState(_zeroState);
            else
                Apply(signedDuty > 0.0f ? 0x01U : 0x02U, std::fabs(signedDuty));
        }

    private:
        const uint16_t _pwmPin;
        const uint16_t _direction1Pin;
        const uint16_t _direction2Pin;
        const uint8_t _zeroState;
        const uint8_t _disabledState;
        bool _pinsInitialized = false;
        uint8_t _directionState = 0;
        float _duty = 0.0f;

        void Apply(uint8_t directions, float duty)
        {
            if (!_pinsInitialized)
            {
                DigitalService->InitPin(_direction1Pin, EmbeddedIOServices::Out);
                DigitalService->Write(_direction1Pin, (directions & 0x01U) != 0);
                DigitalService->InitPin(_direction2Pin, EmbeddedIOServices::Out);
                DigitalService->Write(_direction2Pin, (directions & 0x02U) != 0);
                _directionState = directions;
                _pinsInitialized = true;
            }
            if (directions != _directionState)
            {
                // Command zero PWM while changing direction. Clear outgoing
                // direction inputs before asserting incoming ones.
                if (_duty != 0.0f)
                {
                    PwmService->WriteDuty(_pwmPin, 0.0f);
                    _duty = 0.0f;
                }
                const uint8_t clear = _directionState & ~directions;
                const uint8_t set = directions & ~_directionState;
                if (clear & 0x01U) DigitalService->Write(_direction1Pin, false);
                if (clear & 0x02U) DigitalService->Write(_direction2Pin, false);
                if (set & 0x01U) DigitalService->Write(_direction1Pin, true);
                if (set & 0x02U) DigitalService->Write(_direction2Pin, true);
                _directionState = directions;
            }
            if (duty != _duty)
            {
                PwmService->WriteDuty(_pwmPin, duty);
                _duty = duty;
            }
        }

        void ApplyState(uint8_t state)
        {
            Apply(state & 0x03U, (state & 0x04U) != 0 ? 1.0f : 0.0f);
        }
    };
}
