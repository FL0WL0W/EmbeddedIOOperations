#include "gtest/gtest.h"
#include "Operations/Operation_Record.h"
#include "Operations/Binding.h"

using namespace EmbeddedIOServices;
using namespace OperationArchitecture;
using namespace EmbeddedIOOperations;

namespace
{
	class Timer final : public ITimerService
	{
	public:
		unsigned frequencyQueries = 0;
		tick_t now = 0;
		tick_t next = 0;
		tick_t GetTick() override { return now; }
		tick_t GetTicksPerSecond() override { ++frequencyQueries; return 1000; }
		void ScheduleCallBack(tick_t tick) override { next = tick; }
		void Interrupt(tick_t tick) { now = tick; ReturnCallBack(); }
		size_t Pending() const { return PendingTaskCount(); }
	};

	class Source
	{
	public:
		float Execute() { return ++samples; }
		inline static unsigned samples = 0;
	};

	class Operation_RecordTests : public testing::Test
	{
	protected:
		Timer timer;
        inline static ITimerService *timerService;
        inline static Interpreter interpreter;
        static constexpr Interpreter *owner = &interpreter;
        using Recorder = Operation_Record<float, timerService, owner>;
        Frame<float> frames[8];
        static constexpr auto entry = Bind<Source>(5);
        struct
        {
            Operation_RecordConfig<&interpreter> config;
            Instruction source{0, 4};
        } image;

        void TearDown() override { interpreter.Clear(); }

        void SetUp() override
        {
            timerService = &timer;
            Source::samples = 0;
            Root root{{1, 0}};
            ASSERT_TRUE(interpreter.Load(&image.source, sizeof(image.source), {&entry.Id, 1}, &entry, 1, &root, 1));
        }
	};

	TEST_F(Operation_RecordTests, ConfigAndSampleOnExecute)
	{
		image.config = {0, 8, 0};
		Recorder recorder(image.config, frames);
		ASSERT_TRUE(recorder.Validate());
		ASSERT_TRUE(recorder.Initialize());
		timer.Interrupt(10);
		auto record = recorder.Execute();
		EXPECT_EQ(1, record.Last);
		EXPECT_FLOAT_EQ(1, record.Frames[1].State);
		EXPECT_EQ(10, record.Frames[1].Tick);
		timer.Interrupt(20);
		record = recorder.Execute();
		EXPECT_EQ(2, record.Last);
		EXPECT_FLOAT_EQ(2, record.Frames[2].State);
		EXPECT_EQ(20, record.Frames[2].Tick);
		EXPECT_EQ(0u, timer.Pending());
	}

	TEST_F(Operation_RecordTests, TimerSamplesWithoutExecuteAndWrapsHistory)
	{
		{
			image.config = {0.010F, 3, 0};
			Recorder recorder(image.config, frames);
			ASSERT_TRUE(recorder.Validate());
			ASSERT_TRUE(recorder.Initialize());
			timer.Interrupt(0);
			EXPECT_EQ(10u, timer.next);
			timer.Interrupt(10);
			timer.Interrupt(20);
			timer.Interrupt(30);
			timer.Interrupt(40);
			EXPECT_EQ(50u, timer.next);
			const auto record = recorder.Execute();
			EXPECT_EQ(1, record.Last);
			EXPECT_TRUE(record.Frames[1].Valid);
			EXPECT_EQ(40u, record.Frames[1].Tick);
			EXPECT_FLOAT_EQ(4, record.Frames[1].State);
			EXPECT_EQ(30u, record.Frames[0].Tick);
			EXPECT_EQ(20u, record.Frames[2].Tick);
			EXPECT_EQ(1, recorder.Execute().Last);
			EXPECT_EQ(4u, Source::samples);
			EXPECT_EQ(1u, timer.Pending());
		}
		timer.Interrupt(50);
		EXPECT_EQ(0u, timer.Pending());
	}

	TEST_F(Operation_RecordTests, ReadsThePeriodFromTheBoundConfig)
	{
		image.config = {0.010F, 4, 0};
		Recorder recorder(image.config, frames);
		ASSERT_TRUE(recorder.Validate());
		ASSERT_TRUE(recorder.Initialize());
		timer.Interrupt(0);
		EXPECT_EQ(10u, timer.next);

		image.config.Period = 0.020F;
		timer.Interrupt(10);
		EXPECT_EQ(30u, timer.next);
		EXPECT_EQ(1u, Source::samples);

		// A pending callback must retire when the period rounds down to zero.
		image.config.Period = 0.0001F;
		timer.Interrupt(30);
		EXPECT_EQ(0u, timer.Pending());
		EXPECT_EQ(1u, Source::samples);
		EXPECT_EQ(2, recorder.Execute().Last);
		EXPECT_EQ(2u, Source::samples);
	}

	TEST_F(Operation_RecordTests, SkipsMissedPeriodsAndKeepsPhase)
	{
		{
			image.config = {0.010F, 8, 0};
			Recorder recorder(image.config, frames);
			ASSERT_TRUE(recorder.Validate());
			ASSERT_TRUE(recorder.Initialize());
			timer.Interrupt(21);
			EXPECT_EQ(30u, timer.next);
			timer.Interrupt(45);
			EXPECT_EQ(50u, timer.next);
			timer.Interrupt(60);
			EXPECT_EQ(70u, timer.next);
			const auto record = recorder.Execute();
			EXPECT_EQ(3, record.Last);
			EXPECT_EQ(21u, record.Frames[1].Tick);
			EXPECT_EQ(45u, record.Frames[2].Tick);
			EXPECT_EQ(60u, record.Frames[3].Tick);
			timer.now = 10;
			EXPECT_FALSE(recorder.Execute().Frames[3].Valid);
		}
		timer.Interrupt(70);
	}

	TEST_F(Operation_RecordTests, RecoversWhenTheTimerDropsAnInitialOrRepeatRequest)
	{
		Task other([] {});
		auto fillQueue = [&] {
			for (unsigned i = 0; i < 8; ++i)
				timer.ScheduleTask(&other, 100);
		};
		fillQueue();
		{
			image.config = {0.010F, 4, 0};
			Recorder recorder(image.config, frames);
			ASSERT_TRUE(recorder.Validate());
			ASSERT_TRUE(recorder.Initialize());
			timer.Interrupt(0);
			EXPECT_EQ(0u, recorder.Execute().Last);
			timer.Interrupt(0);
			fillQueue();
			timer.Interrupt(10);
			EXPECT_EQ(1u, recorder.Execute().Last);
			timer.Interrupt(20);
			EXPECT_EQ(2u, Source::samples);
			EXPECT_EQ(30u, timer.next);
		}
		timer.Interrupt(100);
		EXPECT_EQ(0u, timer.Pending());
	}

	TEST_F(Operation_RecordTests, WrapsTimerAndRetiresBeforeFirstInterrupt)
	{
		timer.now = 0xfffffff0u;
		{
			image.config = {0.010F, 8, 0};
			Recorder recorder(image.config, frames);
			ASSERT_TRUE(recorder.Validate());
			ASSERT_TRUE(recorder.Initialize());
			timer.Interrupt(0xfffffffau);
			EXPECT_EQ(4u, timer.next);
			timer.Interrupt(4);
			const auto record = recorder.Execute();
			EXPECT_EQ(2, record.Last);
			EXPECT_TRUE(record.Frames[1].Valid);
			EXPECT_EQ(4u, record.Frames[2].Tick);
		}
		{
			image.config = {0.010F, 8, 0};
			Recorder unused(image.config, frames);
			ASSERT_TRUE(unused.Validate());
			ASSERT_TRUE(unused.Initialize());
		}
		timer.Interrupt(14);
		EXPECT_EQ(0u, timer.Pending());
	}

	TEST_F(Operation_RecordTests, ConfigErrorsSkipTimerChecksAndRuntimeFailureSkipsSetup)
    {
        static constexpr auto entries = MakeOperations(Bind<Recorder>(1), entry);
        static constexpr uint32_t ids[] = {1, 5};
        struct
        {
            Instruction header{0, 16};
            Operation_RecordConfig<&interpreter> config;
            Instruction source{1, 4};
        } tune;
        Root root{{1, 0}};
        auto load = [&] {
            return interpreter.Load(&tune, sizeof(tune), {ids, 2}, entries.data(), entries.size(), &root, 1);
        };
        tune.config = {0.01f, 0, 0};
        EXPECT_FALSE(load());
        tune.config = {-1.0f, 4, 0};
        EXPECT_FALSE(load());
        tune.config = {0.01f, 4, 0};
        tune.source = {1, 8};
        EXPECT_FALSE(load());
        EXPECT_EQ(0u, timer.frequencyQueries);

        tune.source = {1, 4};
        tune.config.Period = 5000000.0f;
        EXPECT_FALSE(load());
        EXPECT_EQ(1u, timer.frequencyQueries);
        EXPECT_EQ(0u, interpreter.InstanceCount());
        EXPECT_EQ(0u, timer.Pending());
        EXPECT_EQ(nullptr, root.Address);

        tune.config.Period = 0.01f;
        ASSERT_TRUE(load());
        timer.Interrupt(0);
        EXPECT_EQ(10u, timer.next);
        EXPECT_EQ(0u, Source::samples);
        interpreter.Clear();
        timer.Interrupt(10);
        EXPECT_EQ(0u, timer.Pending());
        EXPECT_EQ(0u, Source::samples);
    }
}
