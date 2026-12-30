#include "gtest/gtest.h"
#include "Operations/EmbeddedIOOperationRegistry.h"

using namespace EmbeddedIOServices;
using namespace OperationArchitecture;
using namespace EmbeddedIOOperations;

namespace
{
    struct Clock final : ITimerService
    {
        tick_t now = 0;
        unsigned reads = 0;
        tick_t GetTick() override { ++reads; return now; }
        tick_t GetTicksPerSecond() override { return 10; }
        void ScheduleCallBack(tick_t) override { ADD_FAILURE(); }
    };
    Clock timer;
    Interpreter interpreter;
    constexpr ITimerService *timerService = &timer;

    struct Sink
    {
        inline static uint8_t last;
        void Execute(uint8_t value) { last = value; }
    };

    TEST(Operation_IntervalTests, WhenExecutingOperation_WrappedOperationIsOnlyExecutedOnInterval)
    {
        using Services = EmbeddedIOOperationServices<&interpreter, timerService>;
        static constexpr auto entries = CombineOperations(IO::Operations<Services>(),
            std::array<OperationEntry, 1>{Bind<Sink>(50001)});
        static constexpr uint32_t ids[] = {20014, 50001};
        struct
        {
            Instruction parent;
            Operation_IntervalConfig config;
            Instruction nested;
        } image{{0, 12}, {0.5f}, {1, 4}};
        Root root{{0, 1}};
        ASSERT_TRUE(interpreter.Load(&image, sizeof(image), {ids, 2}, entries.data(), entries.size(), &root, 1));
        Operation<&interpreter> operation{root.Address};
        auto check = [&](tick_t tick, uint8_t value, uint8_t expected) {
            timer.now = tick;
            timer.reads = 0;
            operation.Execute(value);
            EXPECT_EQ(1u, timer.reads);
            EXPECT_EQ(expected, Sink::last);
        };
        check(100000, 1, 1);
        check(0, 2, 2);
        check(2, 3, 2);
        check(3, 4, 2);
        check(5, 5, 5);
        check(8, 6, 5);
        check(10, 7, 7);
        image.config.Period = 0.2f;
        check(11, 8, 7);
        check(12, 9, 9);
        interpreter.Clear();
    }
}
