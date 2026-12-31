#include "gtest/gtest.h"
#include "Operations/Operation_HBridgeWrite.h"
#include "Operations/EmbeddedIOOperationRegistry.h"
#include "DigitalServiceRouter.h"
#include "PwmServiceRouter.h"
#include <limits>
#include <memory>
#include <vector>

using namespace EmbeddedIOServices;
using namespace EmbeddedIOOperations;
using namespace OperationArchitecture;

namespace
{
    enum class Action { InitPwm, InitDigital, WriteDigital, WriteDuty, WriteWaveform };
    struct Event
    {
        Action action;
        uint16_t pin;
        float value;
    };
    struct Trace
    {
        std::vector<Event> events;
        uint8_t directions = 0;
        float duty = 0.0f;
        float period = 0.0f;
        unsigned reads = 0;
    };

    class Digital final : public IDigitalService
    {
        Trace& _trace;
    public:
        explicit Digital(Trace& trace) : _trace(trace) {}
        void InitPin(digitalpin_t pin, PinDirection direction) override
        {
            EXPECT_EQ(direction, Out);
            _trace.events.push_back({Action::InitDigital, pin, 0.0f});
        }
        bool Read(digitalpin_t) override { ++_trace.reads; return false; }
        void Write(digitalpin_t pin, bool value) override
        {
            EXPECT_TRUE(pin == 8 || pin == 9);
            const uint8_t mask = pin == 8 ? 1 : 2;
            if (value) _trace.directions |= mask;
            else _trace.directions &= ~mask;
            _trace.events.push_back({Action::WriteDigital, pin, value ? 1.0f : 0.0f});
        }
        void AttachInterrupt(digitalpin_t, ITimerService &, digital_interrupt_callback_t) override { ADD_FAILURE(); }
        void DetachInterrupt(digitalpin_t) override { ADD_FAILURE(); }
    };

    class Pwm final : public IPwmService
    {
        Trace& _trace;
    public:
        explicit Pwm(Trace& trace) : _trace(trace) {}
        void InitInput(pwmpin_t, float) override { ADD_FAILURE(); }
        void InitOutput(pwmpin_t pin, float period, float pulseWidth) override
        {
            EXPECT_EQ(pin, 7);
            _trace.period = period;
            _trace.duty = pulseWidth / period;
            _trace.events.push_back({Action::InitPwm, pin, _trace.duty});
        }
        void ReadPeriodAndPulseWidth(pwmpin_t, float& period, float& pulse) override
        {
            ++_trace.reads;
            period = _trace.period;
            pulse = period * _trace.duty;
        }
        void WritePeriodAndPulseWidth(pwmpin_t pin, float period, float pulse) override
        {
            _trace.period = period;
            _trace.duty = pulse / period;
            _trace.events.push_back({Action::WriteWaveform, pin, _trace.duty});
        }
        void WriteDuty(pwmpin_t pin, float duty) override
        {
            EXPECT_EQ(pin, 7);
            _trace.duty = duty;
            _trace.events.push_back({Action::WriteDuty, pin, duty});
        }
    };

    IDigitalService *digitalService;
    IPwmService *pwmService;
    using Bridge = Operation_HBridgeWrite<digitalService, pwmService>;

    void ExpectState(const Trace& trace, uint8_t state)
    {
        EXPECT_EQ(trace.directions, state & 0x03U);
        EXPECT_FLOAT_EQ(trace.duty, (state & 0x04U) ? 1.0f : 0.0f);
        EXPECT_EQ(trace.reads, 0U);
    }

    void ExpectEvent(const Trace& trace, size_t index, Action action, uint16_t pin, float value)
    {
        ASSERT_LT(index, trace.events.size());
        EXPECT_EQ(trace.events[index].action, action);
        EXPECT_EQ(trace.events[index].pin, pin);
        EXPECT_FLOAT_EQ(trace.events[index].value, value);
    }

    TEST(HBridgeWriteTests, EveryZeroAndDisabledStateCanBeConfiguredIndependently)
    {
        for (uint8_t zero = 0; zero < 8; ++zero)
            for (uint8_t disabled = 0; disabled < 8; ++disabled)
            {
                SCOPED_TRACE(static_cast<unsigned>(zero | (disabled << 4)));
                Trace trace;
                Digital digital(trace);
                Pwm pwm(trace);
                // Reserved bits do not alter either three-bit state.
                const uint8_t flags = zero | (disabled << 4) | 0x88U;
                digitalService = &digital;
                pwmService = &pwm;
                const Operation_HBridgeWriteConfig config{7, 8, 9, 1000.0f, flags};
                Bridge operation(config);
                operation.Initialize();
                ASSERT_EQ(trace.events.size(), 1U);
                ExpectEvent(trace, 0, Action::InitPwm, 7, 0.0f);
                operation.Execute(0.8f, false);
                ExpectState(trace, disabled);
                operation.Execute(0.0f, true);
                ExpectState(trace, zero);
                operation.Execute(0.5f, true);
                EXPECT_EQ(trace.directions, 1U);
                EXPECT_FLOAT_EQ(trace.duty, 0.5f);
                operation.Execute(0.8f, false);
                ExpectState(trace, disabled);
                operation.Execute(-0.25f, true);
                EXPECT_EQ(trace.directions, 2U);
                EXPECT_FLOAT_EQ(trace.duty, 0.25f);
                operation.Execute(-0.0f, true);
                ExpectState(trace, zero);
            }
    }

    TEST(HBridgeWriteTests, InitializeSetsUpPwmAndFirstCommandSetsUpDirectionPins)
    {
        Trace trace;
        Digital digital(trace);
        Pwm pwm(trace);
        digitalService = &digital;
        pwmService = &pwm;
        const Operation_HBridgeWriteConfig config{7, 8, 9, 1000.0f,
            Bridge::DisabledDirection2High | Bridge::DisabledPwmHigh};
        Bridge operation(config);
        ASSERT_TRUE(Bind<Bridge>(1).ValidateConfig({0, sizeof(Instruction) + sizeof(config)}));
        EXPECT_TRUE(trace.events.empty());
        operation.Initialize();
        ASSERT_EQ(trace.events.size(), 1U);
        ExpectEvent(trace, 0, Action::InitPwm, 7, 0.0f);
        EXPECT_FLOAT_EQ(trace.period, 0.001f);

        // The first active command initializes its own state, without first
        // applying the configured disabled state.
        trace.events.clear();
        operation.Execute(0.5f, true);
        ASSERT_EQ(trace.events.size(), 5U);
        ExpectEvent(trace, 0, Action::InitDigital, 8, 0.0f);
        ExpectEvent(trace, 1, Action::WriteDigital, 8, 1.0f);
        ExpectEvent(trace, 2, Action::InitDigital, 9, 0.0f);
        ExpectEvent(trace, 3, Action::WriteDigital, 9, 0.0f);
        ExpectEvent(trace, 4, Action::WriteDuty, 7, 0.5f);
        operation.Execute(0.5f, true);
        EXPECT_EQ(trace.events.size(), 5U);
    }

    TEST(HBridgeWriteTests, FirstZeroDisabledOrInvalidCommandInitializesTheSelectedMask)
    {
        for (unsigned command = 0; command < 3; ++command)
        {
            Trace trace;
            Digital digital(trace);
            Pwm pwm(trace);
            digitalService = &digital;
            pwmService = &pwm;
            const Operation_HBridgeWriteConfig config{7, 8, 9, 1000.0f,
                Bridge::ZeroDirection1High | Bridge::ZeroPwmHigh
                | Bridge::DisabledDirection2High};
            Bridge operation(config);
            operation.Initialize();
            ASSERT_EQ(trace.events.size(), 1U);
            const float duty = command == 2 ? std::numeric_limits<float>::quiet_NaN() : 0.0f;
            operation.Execute(duty, command != 1);
            ExpectState(trace, command == 0 ? 5 : 2);
            ExpectEvent(trace, 1, Action::InitDigital, 8, 0.0f);
            ExpectEvent(trace, 2, Action::WriteDigital, 8, command == 0 ? 1.0f : 0.0f);
            ExpectEvent(trace, 3, Action::InitDigital, 9, 0.0f);
            ExpectEvent(trace, 4, Action::WriteDigital, 9, command == 0 ? 0.0f : 1.0f);
        }
    }

    TEST(HBridgeWriteTests, ReversalsClearOutgoingDirectionBeforeAssertingIncomingDirection)
    {
        Trace trace;
        Digital digital(trace);
        Pwm pwm(trace);
        digitalService = &digital;
        pwmService = &pwm;
        const Operation_HBridgeWriteConfig config{7, 8, 9, 1000.0f, 0};
        Bridge operation(config);
        operation.Initialize();
        operation.Execute(0.5f, true);
        trace.events.clear();
        operation.Execute(-0.75f, true);
        ASSERT_EQ(trace.events.size(), 4U);
        ExpectEvent(trace, 0, Action::WriteDuty, 7, 0.0f);
        ExpectEvent(trace, 1, Action::WriteDigital, 8, 0.0f);
        ExpectEvent(trace, 2, Action::WriteDigital, 9, 1.0f);
        ExpectEvent(trace, 3, Action::WriteDuty, 7, 0.75f);
        trace.events.clear();
        operation.Execute(1.0f, true);
        ASSERT_EQ(trace.events.size(), 4U);
        ExpectEvent(trace, 0, Action::WriteDuty, 7, 0.0f);
        ExpectEvent(trace, 1, Action::WriteDigital, 9, 0.0f);
        ExpectEvent(trace, 2, Action::WriteDigital, 8, 1.0f);
        ExpectEvent(trace, 3, Action::WriteDuty, 7, 1.0f);
        EXPECT_EQ(trace.reads, 0U);
    }

    TEST(HBridgeWriteTests, SameDirectionUsesOptimizedDutyWriteAndUnchangedCommandsDoNothing)
    {
        Trace trace;
        Digital digital(trace);
        Pwm pwm(trace);
        digitalService = &digital;
        pwmService = &pwm;
        const Operation_HBridgeWriteConfig config{7, 8, 9, 1000.0f, 0};
        Bridge operation(config);
        operation.Initialize();
        operation.Execute(0.25f, true);
        trace.events.clear();
        operation.Execute(0.5f, true);
        ASSERT_EQ(trace.events.size(), 1U);
        ExpectEvent(trace, 0, Action::WriteDuty, 7, 0.5f);
        operation.Execute(0.5f, true);
        EXPECT_EQ(trace.events.size(), 1U);
        operation.Execute(-1.0f, true);
        EXPECT_FLOAT_EQ(trace.duty, 1.0f);
        EXPECT_EQ(trace.directions, 2U);
        EXPECT_FLOAT_EQ(trace.period, 0.001f);
        EXPECT_EQ(trace.reads, 0U);
    }

    TEST(HBridgeWriteTests, DisabledInputAndInvalidDutyUseDisabledMaskRatherThanZeroMask)
    {
        Trace trace;
        Digital digital(trace);
        Pwm pwm(trace);
        digitalService = &digital;
        pwmService = &pwm;
        const Operation_HBridgeWriteConfig config{7, 8, 9, 1000.0f,
            Bridge::ZeroDirection1High | Bridge::ZeroDirection2High
            | Bridge::ZeroPwmHigh | Bridge::DisabledDirection2High};
        Bridge operation(config);
        operation.Initialize();
        for (float invalid : {1.1f, -1.1f, std::numeric_limits<float>::infinity(),
                              -std::numeric_limits<float>::infinity(), std::numeric_limits<float>::quiet_NaN()})
        {
            operation.Execute(0.5f, true);
            operation.Execute(invalid, true);
            ExpectState(trace, 2);
        }
        operation.Execute(0.0f, true);
        ExpectState(trace, 7);
        operation.Execute(0.0f, false);
        ExpectState(trace, 2);
    }

    TEST(HBridgeWriteTests, PinsCanBeRoutedToUnderlyingDigitalAndPwmServices)
    {
        Trace trace;
        Digital digital(trace);
        Pwm pwm(trace);
        DigitalServiceRouter digitalRouter([&](uint16_t pin, PinAccess access) -> PinRoute<IDigitalService> {
            EXPECT_EQ(access, PinAccess::Output);
            if (pin == 215) return {&digital, 8};
            if (pin == 216) return {&digital, 9};
            return {};
        });
        PwmServiceRouter pwmRouter([&](uint16_t pin, PinAccess access) -> PinRoute<IPwmService> {
            EXPECT_EQ(access, PinAccess::Output);
            return pin == 999 ? PinRoute<IPwmService>{&pwm, 7} : PinRoute<IPwmService>{};
        });
        digitalService = &digitalRouter;
        pwmService = &pwmRouter;
        const Operation_HBridgeWriteConfig config{999, 215, 216, 1000.0f, 0};
        Bridge operation(config);
        operation.Initialize();
        operation.Execute(-0.5f, true);
        EXPECT_EQ(trace.directions, 2U);
        EXPECT_FLOAT_EQ(trace.duty, 0.5f);
        EXPECT_EQ(trace.reads, 0U);
    }


    Trace registryTrace;
    Digital registryDigital(registryTrace);
    Pwm registryPwm(registryTrace);
    constexpr IDigitalService *digitalOutput = &registryDigital;
    constexpr IPwmService *pwmOutput = &registryPwm;

    TEST(HBridgeWriteTests, RegistryConsumesAlignedConfigurationAndExecuteUsesDutyThenEnable)
    {
        auto &trace = registryTrace;
        trace = {};
        static Interpreter interpreter;
        using Services = EmbeddedIOOperationServices<&interpreter, NoService<ITimerService>, digitalOutput,
            NoService<IAnalogService>, NoService<ICANService>, pwmOutput>;
        constexpr auto hbridgeEntries = IO::Operations<Services>();
        struct Image
        {
            Instruction instruction;
            Operation_HBridgeWriteConfig config;
        };
        static_assert(sizeof(Image) == 20);
        static constexpr uint32_t id = 20032;
        Image image{{0, sizeof(Image)}, {7, 8, 9, 500.0f, 0}};
        Root root{{0, 2}};
        ASSERT_TRUE(interpreter.Load(&image, sizeof(image), {&id, 1}, hbridgeEntries.data(), hbridgeEntries.size(), &root, 1));
        Operation<&interpreter> bridge{root.Address};
        EXPECT_FLOAT_EQ(trace.period, 0.002f);
        bridge.Execute(-0.25f, true);
        EXPECT_EQ(trace.directions, 2U);
        EXPECT_FLOAT_EQ(trace.duty, 0.25f);
        image.config.StateFlags = Bridge::ZeroPwmHigh | Bridge::DisabledDirection1High;
        bridge.Execute(0.0f, true);
        ExpectState(trace, 4);
        bridge.Execute(0.5f, false);
        ExpectState(trace, 1);
        interpreter.Clear();
    }

}
