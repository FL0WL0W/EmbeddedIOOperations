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
    constexpr uint32_t ids[]{20034};

    class DeltaTimeTests : public testing::Test
    {
    protected:
        struct Image
        {
            Instruction instruction{0, 8};
            Operation_DeltaTimeConfig config{};
        } image;
        Root root{{2, 0}};

        bool Load(float period)
        {
            image.config.MinimumPeriod = period;
            return interpreter.Load(&image, sizeof(image), {ids, 1}, entries.data(), entries.size(), &root, 1);
        }

        void Sample(tick_t now, float seconds)
        {
            timer.now = now;
            timer.reads = 0;
            const auto [tick, dt] = Operation<&interpreter>{root.Address}.Execute<tick_t, float>();
            EXPECT_EQ(1u, timer.reads);
            EXPECT_EQ(now, tick);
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
