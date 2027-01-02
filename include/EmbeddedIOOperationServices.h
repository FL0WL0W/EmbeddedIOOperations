#pragma once

#include "Operations/Interpreter.h"
#include "ServiceRegistry.h"
#include "IAnalogService.h"
#include "ICANService.h"
#include "IDigitalService.h"
#include "IPwmService.h"
#include "ISENTService.h"
#include "ITimerService.h"

namespace EmbeddedIOOperations
{
    // A named pointer lets C++17 bind a base interface even when its
    // implementation is a member of the board object.
    template<class Interface>
    inline constexpr Interface *NoService = nullptr;

    template<OperationArchitecture::Interpreter *interpreter>
    inline ServiceRegistry DefaultServiceRegistry;

    template<
        OperationArchitecture::Interpreter *interpreter,
        EmbeddedIOServices::ITimerService *const &timerService = NoService<EmbeddedIOServices::ITimerService>,
        EmbeddedIOServices::IDigitalService *const &digitalService = NoService<EmbeddedIOServices::IDigitalService>,
        EmbeddedIOServices::IAnalogService *const &analogService = NoService<EmbeddedIOServices::IAnalogService>,
        EmbeddedIOServices::ICANService *const &canService = NoService<EmbeddedIOServices::ICANService>,
        EmbeddedIOServices::IPwmService *const &pwmService = NoService<EmbeddedIOServices::IPwmService>,
        ServiceRegistry *registry = &DefaultServiceRegistry<interpreter>,
        EmbeddedIOServices::ISENTService *const &sentService = NoService<EmbeddedIOServices::ISENTService>>
    struct EmbeddedIOOperationServices
    {
        static constexpr ServiceRegistry *Registry = registry;
        static constexpr OperationArchitecture::Interpreter *Interpreter = interpreter;
        static constexpr EmbeddedIOServices::ITimerService *const &TimerService = timerService;
        static constexpr EmbeddedIOServices::IDigitalService *const &DigitalService = digitalService;
        static constexpr EmbeddedIOServices::IAnalogService *const &AnalogService = analogService;
        static constexpr EmbeddedIOServices::ICANService *const &CANService = canService;
        static constexpr EmbeddedIOServices::IPwmService *const &PwmService = pwmService;
        static constexpr EmbeddedIOServices::ISENTService *const &SENTService = sentService;
    };
}
