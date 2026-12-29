#include "gtest/gtest.h"
#include "Operations/Operation_FIRFilter.h"
#include <cstdlib>
#include <memory>

using namespace EmbeddedIOOperations;
using namespace OperationArchitecture;

namespace
{
	class Operation_FIRFilterTests : public testing::Test
	{
	protected:
		alignas(Operation_FIRFilterConfig) uint8_t config[sizeof(Operation_FIRFilterConfig) + 2 * sizeof(float)]{};
		std::unique_ptr<AbstractOperation> filter;
		Record<float> record{3, 1000};

		void SetUp() override
		{
			void *cursor = config;
			size_t written = 0, read = 0;
			Config::AssignAndOffset<float>(cursor, written, 0.010f);
			Config::AssignAndOffset<uint16_t>(cursor, written, 2);
			Config::AssignAndOffset<uint16_t>(cursor, written, 0); // Reserved
			Config::AssignAndOffset<float>(cursor, written, 0.75f);
			Config::AssignAndOffset<float>(cursor, written, -0.25f);

			filter.reset(Operation_FIRFilter<float>::Create(config, read));
			ASSERT_EQ(written, read);
		}

		~Operation_FIRFilterTests() override { std::free(record.Frames); }

		void SetSample(frameindex_t index, EmbeddedIOServices::tick_t tick, float state)
		{
			auto &frame = record.Frames[index];
			frame.Tick = tick;
			frame.State = state;
			frame.Valid = true;
			record.Last = index;
		}
	};

	TEST_F(Operation_FIRFilterTests, ImpulseReturnsEachCoefficientAcrossRecordWrap)
	{
		SetSample(2, 10, 1);
		EXPECT_FLOAT_EQ(0.75f, filter->Execute<float>(record));
		SetSample(0, 20, 0);
		EXPECT_FLOAT_EQ(-0.25f, filter->Execute<float>(record));
		SetSample(1, 30, 0);
		EXPECT_FLOAT_EQ(0, filter->Execute<float>(record));
	}

	TEST_F(Operation_FIRFilterTests, InvalidFrameBreaksTheSampleHistory)
	{
		SetSample(0, 10, 8);
		SetSample(1, 20, 2);
		record.Frames[1].Valid = false;
		EXPECT_FLOAT_EQ(0, filter->Execute<float>(record));

		SetSample(2, 30, -4);
		EXPECT_FLOAT_EQ(-3, filter->Execute<float>(record));
	}
}
