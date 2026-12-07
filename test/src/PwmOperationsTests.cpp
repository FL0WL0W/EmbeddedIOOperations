#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include "MockPwmService.h"
#include "Config.h"
#include "Operations/Operation_Package.h"
#include "Operations/EmbeddedIOOperationFactoryRegister.h"
#include <limits>
#include <memory>

using namespace testing;
using namespace EmbeddedIOServices;
using namespace OperationArchitecture;
using namespace EmbeddedIOOperations;

namespace
{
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
        Operation_PwmPinWritePeriodAndPulseWidth operation(&pwm, 7);
        InSequence sequence;
        EXPECT_CALL(pwm, InitOutput(7, FloatEq(0.001f), 0.00025f));
        EXPECT_CALL(pwm, WritePeriodAndPulseWidth(7, FloatEq(0.002f), 0.001f));
        operation.Execute(0.001f, 0.00025f);
        operation.Execute(0.002f, 0.001f);
    }

    TEST(PwmOperationsTests, WritePeriodAndPulseWidthReadsOnlyItsOwnConfiguration)
    {
        StrictMock<PwmMock> pwm;
        ServiceRegistry registry;
        registry.Register<IPwmService>(&pwm);
        alignas(float) unsigned char config[16] = {};
        void* cursor = config;
        size_t written = 0;
        Config::AssignAndOffset<uint16_t>(cursor, written, 7);
        // The next operation's ID must remain unread by Create.
        const size_t expected = written;
        Config::AssignAndOffset<uint32_t>(cursor, written, 0x12345678);
        size_t consumed = 0;
        std::unique_ptr<AbstractOperation> operation(Operation_PwmPinWritePeriodAndPulseWidth::Create(config, consumed, &registry));
        EXPECT_EQ(consumed, expected);
        EXPECT_CALL(pwm, InitOutput(7, FloatEq(0.001f), 0.00025f));
        operation->Execute(0.001f, 0.00025f);
    }

    TEST(PwmOperationsTests, WriteFrequencyAndPulseWidthInitializesThenUsesItsServiceMethod)
    {
        StrictMock<PwmMock> pwm;
        Operation_PwmPinWriteFrequencyAndPulseWidth operation(&pwm, 7);
        InSequence sequence;
        EXPECT_CALL(pwm, InitOutput(7, FloatEq(0.001f), 0.00025f));
        EXPECT_CALL(pwm, WriteFrequencyAndPulseWidth(7, 2000.0f, 0.000125f));
        operation.Execute(1000.0f, 0.00025f);
        operation.Execute(2000.0f, 0.000125f);
    }

    TEST(PwmOperationsTests, WriteFrequencyAndPulseWidthReadsOnlyItsOwnConfiguration)
    {
        StrictMock<PwmMock> pwm;
        ServiceRegistry registry;
        registry.Register<IPwmService>(&pwm);
        alignas(float) unsigned char config[16] = {};
        void* cursor = config;
        size_t written = 0;
        Config::AssignAndOffset<uint16_t>(cursor, written, 7);
        // The next operation's ID must remain unread by Create.
        const size_t expected = written;
        Config::AssignAndOffset<uint32_t>(cursor, written, 0x12345678);
        size_t consumed = 0;
        std::unique_ptr<AbstractOperation> operation(Operation_PwmPinWriteFrequencyAndPulseWidth::Create(config, consumed, &registry));
        EXPECT_EQ(consumed, expected);
        EXPECT_CALL(pwm, InitOutput(7, FloatEq(0.001f), 0.00025f));
        operation->Execute(1000.0f, 0.00025f);
    }

    TEST(PwmOperationsTests, WriteFrequencyAndDutyCycleInitializesThenUsesItsServiceMethod)
    {
        StrictMock<PwmMock> pwm;
        Operation_PwmPinWriteFrequencyAndDutyCycle operation(&pwm, 7);
        InSequence sequence;
        EXPECT_CALL(pwm, InitOutput(7, FloatEq(0.001f), 0.00025f));
        EXPECT_CALL(pwm, WriteFrequencyAndDuty(7, 2000.0f, 0.75f));
        operation.Execute(1000.0f, 0.25f);
        operation.Execute(2000.0f, 0.75f);
    }

    TEST(PwmOperationsTests, WriteFrequencyAndDutyCycleReadsOnlyItsOwnConfiguration)
    {
        StrictMock<PwmMock> pwm;
        ServiceRegistry registry;
        registry.Register<IPwmService>(&pwm);
        alignas(float) unsigned char config[16] = {};
        void* cursor = config;
        size_t written = 0;
        Config::AssignAndOffset<uint16_t>(cursor, written, 7);
        // The next operation's ID must remain unread by Create.
        const size_t expected = written;
        Config::AssignAndOffset<uint32_t>(cursor, written, 0x12345678);
        size_t consumed = 0;
        std::unique_ptr<AbstractOperation> operation(Operation_PwmPinWriteFrequencyAndDutyCycle::Create(config, consumed, &registry));
        EXPECT_EQ(consumed, expected);
        EXPECT_CALL(pwm, InitOutput(7, FloatEq(0.001f), 0.00025f));
        operation->Execute(1000.0f, 0.25f);
    }

    TEST(PwmOperationsTests, WriteFrequencyInitializesThenUsesItsServiceMethod)
    {
        StrictMock<PwmMock> pwm;
        Operation_PwmPinWriteFrequency operation(&pwm, 7, 0.25f);
        InSequence sequence;
        EXPECT_CALL(pwm, InitOutput(7, FloatEq(0.001f), 0.00025f));
        EXPECT_CALL(pwm, WriteFrequency(7, 2000.0f));
        operation.Execute(1000.0f);
        operation.Execute(2000.0f);
    }

    TEST(PwmOperationsTests, WriteFrequencyReadsOnlyItsOwnConfiguration)
    {
        StrictMock<PwmMock> pwm;
        ServiceRegistry registry;
        registry.Register<IPwmService>(&pwm);
        alignas(float) unsigned char config[16] = {};
        void* cursor = config;
        size_t written = 0;
        Config::AssignAndOffset<uint16_t>(cursor, written, 7);
        Config::AssignAndOffset<float>(cursor, written, 0.25f);
        // The next operation's ID must remain unread by Create.
        const size_t expected = written;
        Config::AssignAndOffset<uint32_t>(cursor, written, 0x12345678);
        size_t consumed = 0;
        std::unique_ptr<AbstractOperation> operation(Operation_PwmPinWriteFrequency::Create(config, consumed, &registry));
        EXPECT_EQ(consumed, expected);
        EXPECT_CALL(pwm, InitOutput(7, FloatEq(0.001f), 0.00025f));
        operation->Execute(1000.0f);
    }

    TEST(PwmOperationsTests, WritePulseWidthInitializesThenUsesItsServiceMethod)
    {
        StrictMock<PwmMock> pwm;
        Operation_PwmPinWritePulseWidth operation(&pwm, 7, 1000.0f);
        InSequence sequence;
        EXPECT_CALL(pwm, InitOutput(7, FloatEq(0.001f), 0.00025f));
        EXPECT_CALL(pwm, WritePulseWidth(7, 0.0005f));
        operation.Execute(0.00025f);
        operation.Execute(0.0005f);
    }

    TEST(PwmOperationsTests, WritePulseWidthReadsOnlyItsOwnConfiguration)
    {
        StrictMock<PwmMock> pwm;
        ServiceRegistry registry;
        registry.Register<IPwmService>(&pwm);
        alignas(float) unsigned char config[16] = {};
        void* cursor = config;
        size_t written = 0;
        Config::AssignAndOffset<uint16_t>(cursor, written, 7);
        Config::AssignAndOffset<float>(cursor, written, 1000.0f);
        // The next operation's ID must remain unread by Create.
        const size_t expected = written;
        Config::AssignAndOffset<uint32_t>(cursor, written, 0x12345678);
        size_t consumed = 0;
        std::unique_ptr<AbstractOperation> operation(Operation_PwmPinWritePulseWidth::Create(config, consumed, &registry));
        EXPECT_EQ(consumed, expected);
        EXPECT_CALL(pwm, InitOutput(7, FloatEq(0.001f), 0.00025f));
        operation->Execute(0.00025f);
    }

    TEST(PwmOperationsTests, WriteDutyCycleInitializesThenUsesItsServiceMethod)
    {
        StrictMock<PwmMock> pwm;
        Operation_PwmPinWriteDutyCycle operation(&pwm, 7, 1000.0f);
        InSequence sequence;
        EXPECT_CALL(pwm, InitOutput(7, FloatEq(0.001f), 0.00025f));
        EXPECT_CALL(pwm, WriteDuty(7, 0.75f));
        operation.Execute(0.25f);
        operation.Execute(0.75f);
    }

    TEST(PwmOperationsTests, WriteDutyCycleReadsOnlyItsOwnConfiguration)
    {
        StrictMock<PwmMock> pwm;
        ServiceRegistry registry;
        registry.Register<IPwmService>(&pwm);
        alignas(float) unsigned char config[16] = {};
        void* cursor = config;
        size_t written = 0;
        Config::AssignAndOffset<uint16_t>(cursor, written, 7);
        Config::AssignAndOffset<float>(cursor, written, 1000.0f);
        // The next operation's ID must remain unread by Create.
        const size_t expected = written;
        Config::AssignAndOffset<uint32_t>(cursor, written, 0x12345678);
        size_t consumed = 0;
        std::unique_ptr<AbstractOperation> operation(Operation_PwmPinWriteDutyCycle::Create(config, consumed, &registry));
        EXPECT_EQ(consumed, expected);
        EXPECT_CALL(pwm, InitOutput(7, FloatEq(0.001f), 0.00025f));
        operation->Execute(0.25f);
    }

    TEST(PwmOperationsTests, ReadFrequencyAndPulseWidthWritesBothPackageOutputsFromOneRead)
    {
        StrictMock<PwmMock> pwm;
        EXPECT_CALL(pwm, InitInput(7, 2.0f));
        Variable frequency(0.0f), second(0.0f);
        Operation_Package package(new Operation_PwmPinReadFrequencyAndPulseWidth(&pwm, 7, 2),
            new Variable*[2]{&frequency, &second}, 2);
        EXPECT_CALL(pwm, ReadFrequencyAndPulseWidth(7, _, _))
            .WillOnce(DoAll(SetArgReferee<1>(1000.0f), SetArgReferee<2>(0.00025f)));
        package.Execute();
        EXPECT_FLOAT_EQ(static_cast<float>(frequency), 1000.0f);
        EXPECT_FLOAT_EQ(static_cast<float>(second), 0.00025f);
    }

    TEST(PwmOperationsTests, ReadFrequencyAndPulseWidthFactoryReturnsTupleInFrequencyFirstOrder)
    {
        StrictMock<PwmMock> pwm;
        ServiceRegistry registry;
        registry.Register<IPwmService>(&pwm);
        uint16_t config[] = {7, 2};
        size_t consumed = 0;
        EXPECT_CALL(pwm, InitInput(7, 2.0f));
        std::unique_ptr<AbstractOperation> operation(Operation_PwmPinReadFrequencyAndPulseWidth::Create(config, consumed, &registry));
        EXPECT_EQ(consumed, sizeof(config));
        EXPECT_CALL(pwm, ReadFrequencyAndPulseWidth(7, _, _))
            .WillOnce(DoAll(SetArgReferee<1>(1000.0f), SetArgReferee<2>(0.00025f)));
        const auto values = static_cast<Operation_PwmPinReadFrequencyAndPulseWidth*>(operation.get())->Execute();
        EXPECT_FLOAT_EQ(std::get<0>(values), 1000.0f);
        EXPECT_FLOAT_EQ(std::get<1>(values), 0.00025f);
    }

    TEST(PwmOperationsTests, ReadFrequencyAndDutyCycleWritesBothPackageOutputsFromOneRead)
    {
        StrictMock<PwmMock> pwm;
        EXPECT_CALL(pwm, InitInput(7, 2.0f));
        Variable frequency(0.0f), second(0.0f);
        Operation_Package package(new Operation_PwmPinReadFrequencyAndDutyCycle(&pwm, 7, 2),
            new Variable*[2]{&frequency, &second}, 2);
        EXPECT_CALL(pwm, ReadFrequencyAndDuty(7, _, _))
            .WillOnce(DoAll(SetArgReferee<1>(1000.0f), SetArgReferee<2>(0.25f)));
        package.Execute();
        EXPECT_FLOAT_EQ(static_cast<float>(frequency), 1000.0f);
        EXPECT_FLOAT_EQ(static_cast<float>(second), 0.25f);
    }

    TEST(PwmOperationsTests, ReadFrequencyAndDutyCycleFactoryReturnsTupleInFrequencyFirstOrder)
    {
        StrictMock<PwmMock> pwm;
        ServiceRegistry registry;
        registry.Register<IPwmService>(&pwm);
        uint16_t config[] = {7, 2};
        size_t consumed = 0;
        EXPECT_CALL(pwm, InitInput(7, 2.0f));
        std::unique_ptr<AbstractOperation> operation(Operation_PwmPinReadFrequencyAndDutyCycle::Create(config, consumed, &registry));
        EXPECT_EQ(consumed, sizeof(config));
        EXPECT_CALL(pwm, ReadFrequencyAndDuty(7, _, _))
            .WillOnce(DoAll(SetArgReferee<1>(1000.0f), SetArgReferee<2>(0.25f)));
        const auto values = static_cast<Operation_PwmPinReadFrequencyAndDutyCycle*>(operation.get())->Execute();
        EXPECT_FLOAT_EQ(std::get<0>(values), 1000.0f);
        EXPECT_FLOAT_EQ(std::get<1>(values), 0.25f);
    }

    TEST(PwmOperationsTests, InvalidInitialWaveformDoesNotPreventLaterInitialization)
    {
        StrictMock<PwmMock> pwm;
        Operation_PwmPinWritePeriodAndPulseWidth operation(&pwm, 7);
        operation.Execute(0.0f, 0.0f);
        operation.Execute(0.001f, std::numeric_limits<float>::quiet_NaN());
        operation.Execute(0.001f, 0.002f);
        EXPECT_CALL(pwm, InitOutput(7, FloatEq(0.001f), 0.00025f));
        operation.Execute(0.001f, 0.00025f);
    }

    TEST(PwmOperationsTests, WritePeriodInitializesThenUsesItsPeriodServiceMethod)
    {
        StrictMock<PwmMock> pwm;
        Operation_PwmPinWritePeriod operation(&pwm, 7, 0.25f);
        InSequence sequence;
        EXPECT_CALL(pwm, InitOutput(7, 0.001f, 0.00025f));
        EXPECT_CALL(pwm, WritePeriod(7, 0.002f));
        operation.Execute(0.001f);
        operation.Execute(0.002f);
    }

    TEST(PwmOperationsTests, WritePeriodAndDutyCycleInitializesThenUsesItsPeriodServiceMethod)
    {
        StrictMock<PwmMock> pwm;
        Operation_PwmPinWritePeriodAndDutyCycle operation(&pwm, 7);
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
        Variable period(0.0f), second(0.0f);
        Operation_Package package(new Operation_PwmPinReadPeriodAndPulseWidth(&pwm, 7, 2),
            new Variable*[2]{&period, &second}, 2);
        EXPECT_CALL(pwm, ReadPeriodAndPulseWidth(7, _, _))
            .WillOnce(DoAll(SetArgReferee<1>(0.001f), SetArgReferee<2>(0.00025f)));
        package.Execute();
        EXPECT_FLOAT_EQ(static_cast<float>(period), 0.001f);
        EXPECT_FLOAT_EQ(static_cast<float>(second), 0.00025f);
    }

    TEST(PwmOperationsTests, ReadPeriodAndDutyCycleWritesBothPackageOutputsFromOneSnapshot)
    {
        StrictMock<PwmMock> pwm;
        EXPECT_CALL(pwm, InitInput(7, 2.0f));
        Variable period(0.0f), second(0.0f);
        Operation_Package package(new Operation_PwmPinReadPeriodAndDutyCycle(&pwm, 7, 2),
            new Variable*[2]{&period, &second}, 2);
        EXPECT_CALL(pwm, ReadPeriodAndDutyCycle(7, _, _))
            .WillOnce(DoAll(SetArgReferee<1>(0.001f), SetArgReferee<2>(0.25f)));
        package.Execute();
        EXPECT_FLOAT_EQ(static_cast<float>(period), 0.001f);
        EXPECT_FLOAT_EQ(static_cast<float>(second), 0.25f);
    }

    TEST(PwmOperationsTests, ReadPeriodUsesNativePeriodWithoutReciprocal)
    {
        StrictMock<PwmMock> pwm;
        EXPECT_CALL(pwm, InitInput(7, 2.0f));
        Operation_PwmPinReadPeriod operation(&pwm, 7, 2);
        const float period = std::numeric_limits<float>::denorm_min();
        EXPECT_CALL(pwm, ReadPeriodAndPulseWidth(7, _, _))
            .WillOnce(DoAll(SetArgReferee<1>(period), SetArgReferee<2>(0.0f)));
        EXPECT_FLOAT_EQ(operation.Execute(), period);
    }

    OperationFactory factory;
    ServiceRegistry factoryRegistry;
    constexpr auto entries = EmbeddedIOOperationFactoryEntries<20000, &factory, &factoryRegistry>;

    TEST(PwmOperationsTests, FactoryRegistersTheNewOperationsWithoutChangingExistingIds)
    {
        StrictMock<PwmMock> pwm;
        factoryRegistry.Register<IPwmService>(&pwm);
        factory.Register(entries.data(), entries.size());
        const uint32_t ids[] = {20008, 20020, 20021, 20022, 20023, 20024, 20025, 20026, 20027, 20028, 20029, 20030, 20031};
        for (uint32_t id : ids)
        {
            alignas(float) unsigned char config[16] = {};
            void* cursor = config;
            size_t written = 0;
            Config::AssignAndOffset<uint32_t>(cursor, written, id);
            Config::AssignAndOffset<uint16_t>(cursor, written, 7);
            if ((id >= 20020 && id <= 20022) || id == 20028)
                Config::AssignAndOffset<float>(cursor, written, (id == 20020 || id == 20028) ? 0.25f : 1000.0f);
            if (id == 20025 || id == 20026 || id == 20027 || id == 20029 || id == 20031)
            {
                Config::AssignAndOffset<uint16_t>(cursor, written, 2);
                EXPECT_CALL(pwm, InitInput(7, 2.0f));
            }
            size_t consumed = 0;
            std::unique_ptr<AbstractOperation> operation(factory.Create(config, consumed));
            ASSERT_NE(operation, nullptr) << id;
            EXPECT_EQ(consumed, written) << id;
        }
        factoryRegistry = ServiceRegistry{};
    }
}
