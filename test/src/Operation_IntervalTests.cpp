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
        unsigned frequencyReads = 0;
        tick_t GetTick() override { ++reads; return now; }
        tick_t GetTicksPerSecond() override { ++frequencyReads; return 1000; }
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

    class Operation_IntervalTests : public testing::Test
    {
    protected:
        struct Image
        {
            Instruction parent{0, 16};
            Operation_IntervalConfig<&interpreter> config;
            Instruction nested{1, 4};
        };
        Image images[2];
        Root roots[2]{{{0, 2}}, {{0, 2}}};

        void Load(tick_t now, float first = 0.010f, float second = 0.020f)
        {
            using Services = EmbeddedIOOperationServices<&interpreter, timerService>;
            static constexpr auto entries = CombineOperations(IO::Operations<Services>(),
                std::array<OperationEntry, 1>{Bind<Sink>(50001)});
            static constexpr uint32_t ids[] = {20014, 50001};
            timer.now = now;
            images[0].config.Period = first;
            images[1].config.Period = second;
            ASSERT_TRUE(interpreter.Load(images, sizeof(images), {ids, 2}, entries.data(), entries.size(), roots, 2));
        }

        bool Ran(unsigned index, tick_t tick)
        {
            timer.reads = timer.frequencyReads = 0;
            Sink::last = 0;
            Operation<&interpreter>{roots[index].Address}.Execute(tick, uint8_t{42});
            EXPECT_EQ(0u, timer.reads);
            EXPECT_EQ(0u, timer.frequencyReads);
            return Sink::last == 42;
        }

        void TearDown() override { interpreter.Clear(); }
    };

    TEST_F(Operation_IntervalTests, StaggersTenAndTwentyMillisecondsFromTickZero)
    {
        ASSERT_NO_FATAL_FAILURE(Load(0));
        for (tick_t tick = 0; tick <= 60; ++tick)
        {
            SCOPED_TRACE(tick);
            EXPECT_EQ(tick % 10 == 5, Ran(0, tick));
            EXPECT_EQ(tick % 20 == 10, Ran(1, tick));
        }
    }

    TEST_F(Operation_IntervalTests, LateLoadAndMissedPeriodsPreservePhaseWithoutCatchUpBursts)
    {
        ASSERT_NO_FATAL_FAILURE(Load(100007));
        EXPECT_FALSE(Ran(0, 100007));
        EXPECT_FALSE(Ran(1, 100007));
        EXPECT_TRUE(Ran(1, 100010));
        EXPECT_TRUE(Ran(0, 100015));
        EXPECT_TRUE(Ran(0, 100035)); // exactly two periods
        EXPECT_FALSE(Ran(0, 100035));
        EXPECT_TRUE(Ran(0, 100072)); // late for 65, still due at 75
        EXPECT_FALSE(Ran(0, 100074));
        EXPECT_TRUE(Ran(0, 100075));
    }

    TEST_F(Operation_IntervalTests, ImmediateFirstRunKeepsPhaseAndDoesNotRepeatAtTheSameTick)
    {
        images[0].config.RunImmediately = images[1].config.RunImmediately = 1;
        ASSERT_NO_FATAL_FAILURE(Load(15));
        EXPECT_TRUE(Ran(0, 15));
        EXPECT_FALSE(Ran(0, 15));
        EXPECT_TRUE(Ran(1, 15));
        EXPECT_FALSE(Ran(1, 15));
        EXPECT_TRUE(Ran(0, 25));
        EXPECT_FALSE(Ran(1, 29));
        EXPECT_TRUE(Ran(1, 30));
    }

    TEST_F(Operation_IntervalTests, MaintainsSpacingAcrossTimerWrap)
    {
        ASSERT_NO_FATAL_FAILURE(Load(UINT32_MAX - 6));
        EXPECT_TRUE(Ran(1, UINT32_MAX - 5));
        EXPECT_TRUE(Ran(0, UINT32_MAX));
        EXPECT_FALSE(Ran(0, 8));
        EXPECT_TRUE(Ran(0, 9));
        EXPECT_FALSE(Ran(1, 13));
        EXPECT_TRUE(Ran(1, 14));
    }

    TEST_F(Operation_IntervalTests, ZeroRunsEveryCallAndOddPeriodsRoundPhaseDown)
    {
        ASSERT_NO_FATAL_FAILURE(Load(0, 0, 0.005f));
        EXPECT_TRUE(Ran(0, 0));
        EXPECT_TRUE(Ran(0, 0));
        EXPECT_FALSE(Ran(1, 1));
        EXPECT_TRUE(Ran(1, 2));
        EXPECT_FALSE(Ran(1, 6));
        EXPECT_TRUE(Ran(1, 7));
        images[1].config.Period = 0.002f;
        EXPECT_FALSE(Ran(1, 8));
        EXPECT_FALSE(Ran(1, 9));
        EXPECT_TRUE(Ran(1, 12));
        ASSERT_NO_FATAL_FAILURE(Load(12, 0, 0.002f));
        EXPECT_TRUE(Ran(1, 13));
    }
}
