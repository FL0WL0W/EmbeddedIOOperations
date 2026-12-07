#include "Operations/Operation_HBridgeWrite.h"
#include "Config.h"
#include <cmath>

using namespace OperationArchitecture;
using namespace EmbeddedIOServices;

namespace EmbeddedIOOperations
{
    Operation_HBridgeWrite::Operation_HBridgeWrite(IDigitalService* digitalService,
        IPwmService* pwmService, uint16_t pwmPin, uint16_t direction1Pin,
        uint16_t direction2Pin, float frequencyHz, uint8_t stateFlags)
        : _digitalService(digitalService), _pwmService(pwmService), _pwmPin(pwmPin),
          _direction1Pin(direction1Pin), _direction2Pin(direction2Pin),
          _zeroState(stateFlags & 0x07U), _disabledState((stateFlags >> 4U) & 0x07U)
    {
        const float period = 1.0f / frequencyHz;

        // Direction pins remain untouched until the first command is known.
        _pwmService->InitOutput(_pwmPin, period, 0.0f);
    }

    void Operation_HBridgeWrite::Apply(uint8_t directions, float duty)
    {
        if (!_pinsInitialized)
        {
            _digitalService->InitPin(_direction1Pin, Out);
            _digitalService->Write(_direction1Pin, (directions & 0x01U) != 0);
            _digitalService->InitPin(_direction2Pin, Out);
            _digitalService->Write(_direction2Pin, (directions & 0x02U) != 0);
            _directionState = directions;
            _pinsInitialized = true;
        }
        if (directions != _directionState)
        {
            // Command zero PWM while changing direction. Clear outgoing
            // direction inputs before asserting incoming ones.
            if (_duty != 0.0f)
            {
                _pwmService->WriteDuty(_pwmPin, 0.0f);
                _duty = 0.0f;
            }
            const uint8_t clear = _directionState & ~directions;
            const uint8_t set = directions & ~_directionState;
            if (clear & 0x01U) _digitalService->Write(_direction1Pin, false);
            if (clear & 0x02U) _digitalService->Write(_direction2Pin, false);
            if (set & 0x01U) _digitalService->Write(_direction1Pin, true);
            if (set & 0x02U) _digitalService->Write(_direction2Pin, true);
            _directionState = directions;
        }
        if (duty != _duty)
        {
            _pwmService->WriteDuty(_pwmPin, duty);
            _duty = duty;
        }
    }

    void Operation_HBridgeWrite::ApplyState(uint8_t state)
    {
        Apply(state & 0x03U, (state & 0x04U) != 0 ? 1.0f : 0.0f);
    }

    void Operation_HBridgeWrite::Execute(float signedDuty, bool enable)
    {
        if (!enable || !std::isfinite(signedDuty) || signedDuty < -1.0f || signedDuty > 1.0f)
            ApplyState(_disabledState);
        else if (signedDuty == 0.0f)
            ApplyState(_zeroState);
        else
            Apply(signedDuty > 0.0f ? 0x01U : 0x02U, std::fabs(signedDuty));
    }

    AbstractOperation* Operation_HBridgeWrite::Create(
        const void* config, size_t& sizeOut, const ServiceRegistry* serviceRegistry)
    {
        const uint16_t pwmPin = Config::CastAndOffset<uint16_t>(config, sizeOut);
        const uint16_t direction1Pin = Config::CastAndOffset<uint16_t>(config, sizeOut);
        const uint16_t direction2Pin = Config::CastAndOffset<uint16_t>(config, sizeOut);
        const float frequencyHz = Config::CastAndOffset<float>(config, sizeOut);
        const uint8_t stateFlags = Config::CastAndOffset<uint8_t>(config, sizeOut);
        auto* digitalService = serviceRegistry->TryGet<IDigitalService>();
        auto* pwmService = serviceRegistry->TryGet<IPwmService>();
        return new Operation_HBridgeWrite(digitalService, pwmService,
            pwmPin, direction1Pin, direction2Pin, frequencyHz, stateFlags);
    }
}
