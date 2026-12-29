#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include "MockCANService.h"
#include "Operations/Operation_CANReadData.h"
#include "Operations/EmbeddedIOOperationRegistry.h"

using namespace testing;
using namespace EmbeddedIOServices;
using namespace OperationArchitecture;
using namespace EmbeddedIOOperations;

namespace
{
    MockCANService can;
    constexpr ICANService *canService = &can;

    class Operation_CANReadDataTests : public ::testing::Test
    {
    protected:
        struct Sink
        {
            inline static CANData_t last;
            void Execute(CANData_t value) { last = value; }
        };
        using Services = EmbeddedIOOperationServices<NoService<ITimerService>, NoService<IDigitalService>,
            NoService<IAnalogService>, canService>;
        static constexpr auto entries = CombineOperations(IO::Operations<Services>(),
            std::array<OperationEntry, 1>{Bind<Sink>(50001)});
        VariableMap map;
        Interpreter interpreter;
        struct
        {
            Instruction parent;
            CANIdentifier_t config;
            Instruction nested;
        } image{{20015, 20}, {1,0}, {50001, 8}};
        OperationReference operation{&interpreter, &image.parent};
        void SetUp() override
        {
            Root root{1};
            ASSERT_TRUE(interpreter.Load(&image, sizeof(image), entries.data(), entries.size(), map, &root, 1));
        }
    };

    TEST_F(Operation_CANReadDataTests, CallingIdentifierNotSubscribedDoesNotCallOperation)
    {
        Sink::last = { 1 };
        can.Receive({2, 0}, { 2 }, 1);
        operation.Invoke();

        ASSERT_EQ(1, Sink::last.Data[0]) << "Operation called";
    }

    TEST_F(Operation_CANReadDataTests, CallingIdentifierSubscribedCallsOperationOnce)
    {
        Sink::last = { 1 };
        can.Receive({1, 0}, { 2 }, 1);
        operation.Invoke();

        ASSERT_EQ(2, Sink::last.Data[0]) << "Operation not called";

        Sink::last = { 1 };
        operation.Invoke();
        ASSERT_EQ(1, Sink::last.Data[0]) << "Operation called twice";
    }
}
