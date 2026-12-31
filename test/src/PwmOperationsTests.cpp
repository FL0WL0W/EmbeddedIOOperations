#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include "MockPwmService.h"
#include "Operations/EmbeddedIOOperationRegistry.h"
#include "Operations/Operation_Package.h"
#include <cstddef>
#include <limits>
#include <type_traits>
#include <memory>

using namespace testing;
using namespace EmbeddedIOServices;
using namespace OperationArchitecture;
using namespace EmbeddedIOOperations;

namespace
{
    IPwmService *pwmService;

    template<class Op>
    void ReadPackage(Variable &first, Variable &second)
    {
        static VariableMap map;
        static Interpreter interpreter;
        static constexpr auto entries = MakeOperations(
            Bind<Operation_Package<&map, &interpreter>>(10000), Bind<Op>(50001));
        static constexpr uint32_t ids[] = {10000, 50001};
        struct
        {
            Instruction package;
            Operation_PackageConfig<&interpreter> packageConfig;
            uint32_t ids[2];
            Instruction capture;
            Binding::Config<Op> config;
        } image{{0, 24}, {2}, {0, 0}, {1, 8}, {7, 2}};
        Root root{{2, 0}};
        ASSERT_TRUE(interpreter.Load(&image, sizeof(image), {ids, 2}, entries.data(), entries.size(), &root, 1));
        const Operation<&interpreter> capture{root.Address};
        std::tie(first, second) = capture.template Execute<float, float>();
        EXPECT_EQ(0u, interpreter.InstanceCount());
        interpreter.Clear();
    }

    template<class Write>
    void CheckWritePayload(const Binding::Config<Write> &config)
    {
        struct Payload
        {
            Binding::Config<Write> config;
            uint32_t nextId;
        };
        const Payload payload{config, 0x12345678};
        const auto entry = Bind<Write>(1);
        ASSERT_TRUE(entry.ValidateConfig({0, sizeof(Instruction) + offsetof(Payload, nextId)}));
        EXPECT_EQ(entry.OperationSignature({0, sizeof(Instruction) + offsetof(Payload, nextId)}), Binding::Method<Write>::Signature);
        EXPECT_FALSE(entry.ValidateConfig({0, sizeof(Instruction) + sizeof(payload)}));
    }

    class PwmMock : public MockPwmService
    {
    public:
        MOCK_METHOD3(ReadFrequencyAndPulseWidth, void(pwmpin_t, float&, float&));
        MOCK_METHOD3(WriteFrequencyAndPulseWidth, void(pwmpin_t, float, float));
        MOCK_METHOD2(WritePeriod, void(pwmpin_t, float));
        MOCK_METHOD3(ReadPeriodAndDutyCycle, void(pwmpin_t, float&, float&));
        MOCK_METHOD3(WritePeriodAndDutyCycle, void(pwmpin_t, float, float));
        MOCK_METHOD2(WriteFrequency, void(pwmpin_t, float));
        MOCK_METHOD2(WritePulseWidth, void(pwmpin_t, float));
        MOCK_METHOD2(WriteDuty, void(pwmpin_t, float));
        MOCK_METHOD3(WriteFrequencyAndDuty, void(pwmpin_t, float, float));
        MOCK_METHOD3(ReadFrequencyAndDuty, void(pwmpin_t, float&, float&));
    };

    TEST(PwmOperationsTests, WritePeriodAndPulseWidthInitializesThenUsesItsServiceMethod)
    {
        StrictMock<PwmMock> pwm;
        pwmService = &pwm;
        using Write = Operation_PwmPinWritePeriodAndPulseWidth<pwmService>;
        const Binding::Config<Write> config{7};
        Instance<Write> operation(&config);
        InSequence sequence;
        EXPECT_CALL(pwm, InitOutput(7, FloatEq(0.001f), 0.00025f));
        EXPECT_CALL(pwm, WritePeriodAndPulseWidth(7, FloatEq(0.002f), 0.001f));
        operation.Execute(0.001f, 0.00025f);
        operation.Execute(0.002f, 0.001f);
    }

    TEST(PwmOperationsTests, WritePeriodAndPulseWidthReadsOnlyItsOwnConfiguration)
    {
        StrictMock<PwmMock> pwm;
        pwmService = &pwm;
        using Write = Operation_PwmPinWritePeriodAndPulseWidth<pwmService>;
        static_assert(sizeof(Binding::Config<Write>) == 2);
        const Binding::Config<Write> config{7};
        CheckWritePayload<Write>(config);
        Instance<Write> operation(&config);
        EXPECT_CALL(pwm, InitOutput(7, FloatEq(0.001f), 0.00025f));
        operation.Execute(0.001f, 0.00025f);
    }

    TEST(PwmOperationsTests, WriteFrequencyAndPulseWidthInitializesThenUsesItsServiceMethod)
    {
        StrictMock<PwmMock> pwm;
        pwmService = &pwm;
        using Write = Operation_PwmPinWriteFrequencyAndPulseWidth<pwmService>;
        const Binding::Config<Write> config{7};
        Instance<Write> operation(&config);
        InSequence sequence;
        EXPECT_CALL(pwm, InitOutput(7, FloatEq(0.001f), 0.00025f));
        EXPECT_CALL(pwm, WriteFrequencyAndPulseWidth(7, 2000.0f, 0.000125f));
        operation.Execute(1000.0f, 0.00025f);
        operation.Execute(2000.0f, 0.000125f);
    }

    TEST(PwmOperationsTests, WriteFrequencyAndPulseWidthReadsOnlyItsOwnConfiguration)
    {
        StrictMock<PwmMock> pwm;
        pwmService = &pwm;
        using Write = Operation_PwmPinWriteFrequencyAndPulseWidth<pwmService>;
        static_assert(sizeof(Binding::Config<Write>) == 2);
        const Binding::Config<Write> config{7};
        CheckWritePayload<Write>(config);
        Instance<Write> operation(&config);
        EXPECT_CALL(pwm, InitOutput(7, FloatEq(0.001f), 0.00025f));
        operation.Execute(1000.0f, 0.00025f);
    }

    TEST(PwmOperationsTests, WriteFrequencyAndDutyCycleInitializesThenUsesItsServiceMethod)
    {
        StrictMock<PwmMock> pwm;
        pwmService = &pwm;
        using Write = Operation_PwmPinWriteFrequencyAndDutyCycle<pwmService>;
        const Binding::Config<Write> config{7};
        Instance<Write> operation(&config);
        InSequence sequence;
        EXPECT_CALL(pwm, InitOutput(7, FloatEq(0.001f), 0.00025f));
        EXPECT_CALL(pwm, WriteFrequencyAndDuty(7, 2000.0f, 0.75f));
        operation.Execute(1000.0f, 0.25f);
        operation.Execute(2000.0f, 0.75f);
    }

    TEST(PwmOperationsTests, WriteFrequencyAndDutyCycleReadsOnlyItsOwnConfiguration)
    {
        StrictMock<PwmMock> pwm;
        pwmService = &pwm;
        using Write = Operation_PwmPinWriteFrequencyAndDutyCycle<pwmService>;
        static_assert(sizeof(Binding::Config<Write>) == 2);
        const Binding::Config<Write> config{7};
        CheckWritePayload<Write>(config);
        Instance<Write> operation(&config);
        EXPECT_CALL(pwm, InitOutput(7, FloatEq(0.001f), 0.00025f));
        operation.Execute(1000.0f, 0.25f);
    }

    TEST(PwmOperationsTests, WriteFrequencyInitializesThenUsesItsServiceMethod)
    {
        StrictMock<PwmMock> pwm;
        pwmService = &pwm;
        using Write = Operation_PwmPinWriteFrequency<pwmService>;
        const Binding::Config<Write> config{7, 0.25f};
        Instance<Write> operation(&config);
        InSequence sequence;
        EXPECT_CALL(pwm, InitOutput(7, FloatEq(0.001f), 0.00025f));
        EXPECT_CALL(pwm, WriteFrequency(7, 2000.0f));
        operation.Execute(1000.0f);
        operation.Execute(2000.0f);
    }

    TEST(PwmOperationsTests, WriteFrequencyReadsOnlyItsOwnConfiguration)
    {
        StrictMock<PwmMock> pwm;
        pwmService = &pwm;
        using Write = Operation_PwmPinWriteFrequency<pwmService>;
        static_assert(sizeof(Binding::Config<Write>) == 8);
        const Binding::Config<Write> config{7, 0.25f};
        CheckWritePayload<Write>(config);
        Instance<Write> operation(&config);
        EXPECT_CALL(pwm, InitOutput(7, FloatEq(0.001f), 0.00025f));
        operation.Execute(1000.0f);
    }

    TEST(PwmOperationsTests, WritePulseWidthInitializesThenUsesItsServiceMethod)
    {
        StrictMock<PwmMock> pwm;
        pwmService = &pwm;
        using Write = Operation_PwmPinWritePulseWidth<pwmService>;
        const Binding::Config<Write> config{7, 1000.0f};
        Instance<Write> operation(&config);
        InSequence sequence;
        EXPECT_CALL(pwm, InitOutput(7, FloatEq(0.001f), 0.00025f));
        EXPECT_CALL(pwm, WritePulseWidth(7, 0.0005f));
        operation.Execute(0.00025f);
        operation.Execute(0.0005f);
    }

    TEST(PwmOperationsTests, WritePulseWidthReadsOnlyItsOwnConfiguration)
    {
        StrictMock<PwmMock> pwm;
        pwmService = &pwm;
        using Write = Operation_PwmPinWritePulseWidth<pwmService>;
        static_assert(sizeof(Binding::Config<Write>) == 8);
        const Binding::Config<Write> config{7, 1000.0f};
        CheckWritePayload<Write>(config);
        Instance<Write> operation(&config);
        EXPECT_CALL(pwm, InitOutput(7, FloatEq(0.001f), 0.00025f));
        operation.Execute(0.00025f);
    }

    TEST(PwmOperationsTests, WriteDutyCycleInitializesThenUsesItsServiceMethod)
    {
        StrictMock<PwmMock> pwm;
        pwmService = &pwm;
        using Write = Operation_PwmPinWriteDutyCycle<pwmService>;
        const Binding::Config<Write> config{7, 1000.0f};
        Instance<Write> operation(&config);
        InSequence sequence;
        EXPECT_CALL(pwm, InitOutput(7, FloatEq(0.001f), 0.00025f));
        EXPECT_CALL(pwm, WriteDuty(7, 0.75f));
        operation.Execute(0.25f);
        operation.Execute(0.75f);
    }

    TEST(PwmOperationsTests, WriteDutyCycleReadsOnlyItsOwnConfiguration)
    {
        StrictMock<PwmMock> pwm;
        pwmService = &pwm;
        using Write = Operation_PwmPinWriteDutyCycle<pwmService>;
        static_assert(sizeof(Binding::Config<Write>) == 8);
        const Binding::Config<Write> config{7, 1000.0f};
        CheckWritePayload<Write>(config);
        Instance<Write> operation(&config);
        EXPECT_CALL(pwm, InitOutput(7, FloatEq(0.001f), 0.00025f));
        operation.Execute(0.25f);
    }

    TEST(PwmOperationsTests, ReadFrequencyAndPulseWidthWritesBothPackageOutputsFromOneRead)
    {
        StrictMock<PwmMock> pwm;
        EXPECT_CALL(pwm, InitInput(7, 2.0f));
        Variable frequency(0.0f);
        Variable second(0.0f);
        pwmService = &pwm;
        EXPECT_CALL(pwm, ReadFrequencyAndPulseWidth(7, _, _))
            .WillOnce(DoAll(SetArgReferee<1>(1000.0f), SetArgReferee<2>(0.00025f)));
        ReadPackage<Operation_PwmPinReadFrequencyAndPulseWidth<pwmService>>(frequency, second);
        EXPECT_FLOAT_EQ(static_cast<float>(frequency), 1000.0f);
        EXPECT_FLOAT_EQ(static_cast<float>(second), 0.00025f);
    }

    TEST(PwmOperationsTests, ReadFrequencyAndPulseWidthReturnsTupleInFrequencyFirstOrder)
    {
        StrictMock<PwmMock> pwm;
        pwmService = &pwm;
        using Capture = Operation_PwmPinReadFrequencyAndPulseWidth<pwmService>;
        const Binding::Config<Capture> config{7, 2};
        EXPECT_CALL(pwm, InitInput(7, 2.0f));
        Instance<Capture> operation(&config);
        operation.Initialize();
        EXPECT_CALL(pwm, ReadFrequencyAndPulseWidth(7, _, _))
            .WillOnce(DoAll(SetArgReferee<1>(1000.0f), SetArgReferee<2>(0.00025f)));
        const auto values = operation.Execute();
        EXPECT_FLOAT_EQ(std::get<0>(values), 1000.0f);
        EXPECT_FLOAT_EQ(std::get<1>(values), 0.00025f);
    }

    TEST(PwmOperationsTests, ReadFrequencyAndDutyCycleWritesBothPackageOutputsFromOneRead)
    {
        StrictMock<PwmMock> pwm;
        EXPECT_CALL(pwm, InitInput(7, 2.0f));
        Variable frequency(0.0f);
        Variable second(0.0f);
        pwmService = &pwm;
        EXPECT_CALL(pwm, ReadFrequencyAndDuty(7, _, _))
            .WillOnce(DoAll(SetArgReferee<1>(1000.0f), SetArgReferee<2>(0.25f)));
        ReadPackage<Operation_PwmPinReadFrequencyAndDutyCycle<pwmService>>(frequency, second);
        EXPECT_FLOAT_EQ(static_cast<float>(frequency), 1000.0f);
        EXPECT_FLOAT_EQ(static_cast<float>(second), 0.25f);
    }

    TEST(PwmOperationsTests, ReadFrequencyAndDutyCycleReturnsTupleInFrequencyFirstOrder)
    {
        StrictMock<PwmMock> pwm;
        pwmService = &pwm;
        using Capture = Operation_PwmPinReadFrequencyAndDutyCycle<pwmService>;
        const Binding::Config<Capture> config{7, 2};
        EXPECT_CALL(pwm, InitInput(7, 2.0f));
        Instance<Capture> operation(&config);
        operation.Initialize();
        EXPECT_CALL(pwm, ReadFrequencyAndDuty(7, _, _))
            .WillOnce(DoAll(SetArgReferee<1>(1000.0f), SetArgReferee<2>(0.25f)));
        const auto values = operation.Execute();
        EXPECT_FLOAT_EQ(std::get<0>(values), 1000.0f);
        EXPECT_FLOAT_EQ(std::get<1>(values), 0.25f);
    }

    TEST(PwmOperationsTests, InvalidInitialWaveformDoesNotPreventLaterInitialization)
    {
        StrictMock<PwmMock> pwm;
        pwmService = &pwm;
        using Write = Operation_PwmPinWritePeriodAndPulseWidth<pwmService>;
        const Binding::Config<Write> config{7};
        Instance<Write> operation(&config);
        operation.Execute(0.0f, 0.0f);
        operation.Execute(0.001f, std::numeric_limits<float>::quiet_NaN());
        operation.Execute(0.001f, 0.002f);
        EXPECT_CALL(pwm, InitOutput(7, FloatEq(0.001f), 0.00025f));
        operation.Execute(0.001f, 0.00025f);
    }

    TEST(PwmOperationsTests, WritePeriodInitializesThenUsesItsPeriodServiceMethod)
    {
        StrictMock<PwmMock> pwm;
        pwmService = &pwm;
        using Write = Operation_PwmPinWritePeriod<pwmService>;
        const Binding::Config<Write> config{7, 0.25f};
        Instance<Write> operation(&config);
        InSequence sequence;
        EXPECT_CALL(pwm, InitOutput(7, 0.001f, 0.00025f));
        EXPECT_CALL(pwm, WritePeriod(7, 0.002f));
        operation.Execute(0.001f);
        operation.Execute(0.002f);
    }

    TEST(PwmOperationsTests, WritePeriodAndDutyCycleInitializesThenUsesItsPeriodServiceMethod)
    {
        StrictMock<PwmMock> pwm;
        pwmService = &pwm;
        using Write = Operation_PwmPinWritePeriodAndDutyCycle<pwmService>;
        const Binding::Config<Write> config{7};
        Instance<Write> operation(&config);
        InSequence sequence;
        EXPECT_CALL(pwm, InitOutput(7, 0.001f, 0.00025f));
        EXPECT_CALL(pwm, WritePeriodAndDutyCycle(7, 0.002f, 0.75f));
        operation.Execute(0.001f, 0.25f);
        operation.Execute(0.002f, 0.75f);
    }

    TEST(PwmOperationsTests, ReadPeriodAndPulseWidthWritesBothPackageOutputsFromOneSnapshot)
    {
        StrictMock<PwmMock> pwm;
        EXPECT_CALL(pwm, InitInput(7, 2.0f));
        Variable period(0.0f);
        Variable second(0.0f);
        pwmService = &pwm;
        EXPECT_CALL(pwm, ReadPeriodAndPulseWidth(7, _, _))
            .WillOnce(DoAll(SetArgReferee<1>(0.001f), SetArgReferee<2>(0.00025f)));
        ReadPackage<Operation_PwmPinReadPeriodAndPulseWidth<pwmService>>(period, second);
        EXPECT_FLOAT_EQ(static_cast<float>(period), 0.001f);
        EXPECT_FLOAT_EQ(static_cast<float>(second), 0.00025f);
    }

    TEST(PwmOperationsTests, ReadPeriodAndDutyCycleWritesBothPackageOutputsFromOneSnapshot)
    {
        StrictMock<PwmMock> pwm;
        EXPECT_CALL(pwm, InitInput(7, 2.0f));
        Variable period(0.0f);
        Variable second(0.0f);
        pwmService = &pwm;
        EXPECT_CALL(pwm, ReadPeriodAndDutyCycle(7, _, _))
            .WillOnce(DoAll(SetArgReferee<1>(0.001f), SetArgReferee<2>(0.25f)));
        ReadPackage<Operation_PwmPinReadPeriodAndDutyCycle<pwmService>>(period, second);
        EXPECT_FLOAT_EQ(static_cast<float>(period), 0.001f);
        EXPECT_FLOAT_EQ(static_cast<float>(second), 0.25f);
    }

    TEST(PwmOperationsTests, ReadPeriodUsesNativePeriodWithoutReciprocal)
    {
        StrictMock<PwmMock> pwm;
        EXPECT_CALL(pwm, InitInput(7, 2.0f));
        pwmService = &pwm;
        using Capture = Operation_PwmPinReadPeriod<pwmService>;
        const Binding::Config<Capture> config{7, 2};
        Instance<Capture> operation(&config);
        operation.Initialize();
        const float period = std::numeric_limits<float>::denorm_min();
        EXPECT_CALL(pwm, ReadPeriodAndPulseWidth(7, _, _))
            .WillOnce(DoAll(SetArgReferee<1>(period), SetArgReferee<2>(0.0f)));
        EXPECT_FLOAT_EQ(operation.Execute(), period);
    }


    struct RegistryPwm final : IPwmService
    {
        unsigned inputs = 0;
        void InitInput(pwmpin_t pin, float frequency) override
        {
            EXPECT_EQ(7, pin);
            EXPECT_FLOAT_EQ(2.0f, frequency);
            ++inputs;
        }
        void InitOutput(pwmpin_t, float, float) override { ADD_FAILURE(); }
        void ReadPeriodAndPulseWidth(pwmpin_t, float &, float &) override { ADD_FAILURE(); }
        void WritePeriodAndPulseWidth(pwmpin_t, float, float) override { ADD_FAILURE(); }
    };
    RegistryPwm registryPwm;
    constexpr IPwmService *pwmOutput = &registryPwm;

    TEST(PwmOperationsTests, RegistryPreservesOperationIds)
    {
        static Interpreter interpreter;
        using Services = EmbeddedIOOperationServices<&interpreter, NoService<ITimerService>, NoService<IDigitalService>,
            NoService<IAnalogService>, NoService<ICANService>, pwmOutput>;
        constexpr auto entries = IO::Operations<Services>();
        auto check = [&](uint32_t id, auto config) {
            struct Image
            {
                Instruction instruction;
                decltype(config) payload;
            };
            const Image image{{0, sizeof(Image)}, config};
            constexpr bool capture = std::is_same_v<decltype(config), PwmPinReadConfig>;
            registryPwm.inputs = 0;
            const bool pair = id == 20008 || id == 20023 || id == 20024 || id == 20025 ||
                              id == 20026 || id == 20029 || id == 20030 || id == 20031;
            const unsigned count = pair ? 2 : 1;
            Root root{capture ? OperationSignature{count, 0} : OperationSignature{0, count}};
            ASSERT_TRUE(interpreter.Load(&image, sizeof(image), {&id, 1}, entries.data(), entries.size(), &root, 1)) << id;
            EXPECT_EQ(capture ? 1u : 0u, registryPwm.inputs) << id;
            EXPECT_EQ(capture ? 0u : 1u, interpreter.InstanceCount()) << id;
            interpreter.Clear();
        };

        const PwmPinReadConfig input{7, 2};
        check(20004, input);
        check(20005, input);
        check(20006, input);
        check(20008, Operation_PwmPinWritePeriodAndPulseWidthConfig{7});
        check(20020, Operation_PwmPinWriteFrequencyConfig{7, 0.25f});
        check(20021, Operation_PwmPinWritePulseWidthConfig{7, 1000.0f});
        check(20022, Operation_PwmPinWriteDutyCycleConfig{7, 1000.0f});
        check(20023, Operation_PwmPinWriteFrequencyAndPulseWidthConfig{7});
        check(20024, Operation_PwmPinWriteFrequencyAndDutyCycleConfig{7});
        check(20025, input);
        check(20026, input);
        check(20027, input);
        check(20028, Operation_PwmPinWritePeriodConfig{7, 0.25f});
        check(20029, input);
        check(20030, Operation_PwmPinWritePeriodAndDutyCycleConfig{7});
        check(20031, input);
    }
}
