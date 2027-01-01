#include "gtest/gtest.h"
#include "Operations/EmbeddedIOOperationRegistry.h"

using namespace OperationArchitecture;
using namespace EmbeddedIOServices;
using namespace EmbeddedIOOperations;

namespace
{
    struct Clock final : ITimerService
    {
        tick_t now = 0;
        tick_t frequency = 1000;
        unsigned reads = 0;
        tick_t GetTick() override { ++reads; return now; }
        tick_t GetTicksPerSecond() override { return frequency; }
        void ScheduleCallBack(tick_t) override { ADD_FAILURE(); }
    };

    Clock timer;
    constexpr ITimerService *timerService = &timer;
    Interpreter interpreter;
    using Services = EmbeddedIOOperationServices<&interpreter, timerService>;
    constexpr auto entries = IO::Operations<Services>();
    constexpr uint32_t ids[]{20035};

    class DeltaTimeTests : public testing::Test
    {
    protected:
        struct Image
        {
            Instruction instruction{0, 8};
            Operation_DeltaTimeConfig config{};
        } image;
        Root root{{1, 1}};

        bool Load(float period)
        {
            image.config.Period = period;
            return interpreter.Load(&image, sizeof(image), {ids, 1}, entries.data(), entries.size(), &root, 1);
        }

        void Sample(tick_t now, float seconds)
        {
            timer.reads = 0;
            const auto dt = Operation<&interpreter>{root.Address}.Execute<float>(now);
            EXPECT_EQ(0u, timer.reads);
            EXPECT_FLOAT_EQ(seconds, dt);
        }

        void TearDown() override
        {
            interpreter.Clear();
            timer.frequency = 1000;
        }
    };

    TEST_F(DeltaTimeTests, ZeroIsAValidTickAndReloadStartsANewTimeline)
    {
        ASSERT_TRUE(Load(0));
        Sample(0, 0);
        Sample(1, 0.001f);
        Sample(1, 0);
        Sample(51, 0.05f);
        ASSERT_TRUE(Load(0));
        Sample(220, 0);
    }

    TEST_F(DeltaTimeTests, AccumulatesShortIntervalsThroughWraparound)
    {
        ASSERT_TRUE(Load(0.005f));
        Sample(UINT32_MAX - 2, 0);
        Sample(UINT32_MAX, 0);
        Sample(0, 0);
        Sample(2, 0.005f);
        Sample(4, 0);
        Sample(13, 0.011f);
        Sample(15, 0);
        Sample(16, 0.003f);
    }

    TEST_F(DeltaTimeTests, InitializationOnADeadlineReturnsZeroAndConsumesIt)
    {
        ASSERT_TRUE(Load(0.010f));
        Sample(105, 0);
        Sample(105, 0);
        Sample(110, 0);
        Sample(114, 0);
        Sample(115, 0.010f);
        ASSERT_TRUE(Load(0.010f));
        Sample(125, 0);
    }

    TEST_F(DeltaTimeTests, LateSamplesMeasureActualTimeWithoutMovingThePhase)
    {
        ASSERT_TRUE(Load(0.010f));
        Sample(0, 0);
        Sample(4, 0);
        Sample(6, 0.006f);
        Sample(15, 0.009f);
        Sample(44, 0.029f);
        Sample(45, 0);
        Sample(54, 0);
        Sample(55, 0.011f);
        Sample(65, 0.010f);
    }

    TEST_F(DeltaTimeTests, TwoPeriodsUseOneTimerReadAndIndependentBaselines)
    {
        constexpr uint32_t operations[]{20009, 20035};
        struct
        {
            Instruction tick{0, 4};
            Image fast{{1, 8}, {0.010f}};
            Image slow{{1, 8}, {0.020f}};
        } program;
        Root roots[]{{{1, 0}}, {{1, 1}}, {{1, 1}}};
        ASSERT_TRUE(interpreter.Load(&program, sizeof(program), {operations, 2},
                                     entries.data(), entries.size(), roots, 3));
        Operation<&interpreter> read{roots[0].Address};
        Operation<&interpreter> fast{roots[1].Address};
        Operation<&interpreter> slow{roots[2].Address};
        auto sample = [&](tick_t now, float fastSeconds, float slowSeconds) {
            timer.now = now;
            timer.reads = 0;
            const auto tick = read.Execute<tick_t>();
            EXPECT_FLOAT_EQ(fastSeconds, fast.Execute<float>(tick));
            EXPECT_FLOAT_EQ(slowSeconds, slow.Execute<float>(tick));
            EXPECT_EQ(1u, timer.reads);
        };
        for (tick_t tick = 0; tick <= 100; ++tick)
        {
            SCOPED_TRACE(tick);
            const float fastSeconds = tick == 5 ? 0.005f : tick % 10 == 5 ? 0.010f : 0;
            const float slowSeconds = tick == 10 ? 0.010f : tick % 20 == 10 ? 0.020f : 0;
            sample(tick, fastSeconds, slowSeconds);
        }
        interpreter.Clear();
    }

    TEST_F(DeltaTimeTests, RejectsThePreviousTwoOutputInstruction)
    {
        constexpr uint32_t previous[]{20034};
        Root oldRoot{{2, 0}};
        EXPECT_FALSE(interpreter.Load(&image, sizeof(image), {previous, 1},
                                      entries.data(), entries.size(), &oldRoot, 1));
    }

    TEST_F(DeltaTimeTests, RejectsAnInvalidClockOrUnreachablePeriod)
    {
        EXPECT_FALSE(Load(-1));
        EXPECT_FALSE(Load(NAN));
        EXPECT_FALSE(Load(5000000));
        timer.frequency = 0;
        EXPECT_FALSE(Load(0));
    }
}
