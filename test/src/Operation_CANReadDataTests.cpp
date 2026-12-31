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
    Interpreter interpreter;
    constexpr Interpreter *owner = &interpreter;
    using Reader = Operation_CANReadData<canService, owner>;
    static_assert(Binding::Configured<Reader>);

    class Operation_CANReadDataTests : public ::testing::Test
    {
    protected:
        struct Sink
        {
            inline static CANData_t last;
            void Execute(CANData_t value) { last = value; }
        };
        using Services = EmbeddedIOOperationServices<&interpreter, NoService<ITimerService>, NoService<IDigitalService>,
            NoService<IAnalogService>, canService>;
        static constexpr auto entries = CombineOperations(IO::Operations<Services>(),
            std::array<OperationEntry, 1>{Bind<Sink>(50001)});
        static constexpr uint32_t ids[] = {20015, 50001};
        struct
        {
            Instruction parent;
            Operation_CANReadDataConfig<&interpreter> config;
            Instruction nested;
        } image{{0, 12}, {{1,0}}, {1, 4}};
        Operation<&interpreter> operation{&image.parent};
        void TearDown() override { interpreter.Clear(); }
        void SetUp() override
        {
            Root root{};
            ASSERT_TRUE(interpreter.Load(&image, sizeof(image), {ids, 2}, entries.data(), entries.size(), &root, 1));
        }
    };

    TEST_F(Operation_CANReadDataTests, CallingIdentifierNotSubscribedDoesNotCallOperation)
    {
        Sink::last = { 1 };
        can.Receive({2, 0}, { 2 }, 1);
        operation.Execute();

        ASSERT_EQ(1, Sink::last.Data[0]) << "Operation called";
    }

    TEST_F(Operation_CANReadDataTests, CallingIdentifierSubscribedCallsOperationOnce)
    {
        Sink::last = { 1 };
        can.Receive({1, 0}, { 2 }, 1);
        operation.Execute();

        ASSERT_EQ(2, Sink::last.Data[0]) << "Operation not called";

        Sink::last = { 1 };
        operation.Execute();
        ASSERT_EQ(1, Sink::last.Data[0]) << "Operation called twice";
    }
}
