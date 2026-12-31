#include "gtest/gtest.h"
#include "Operations/Operation_CANPackData.h"

using namespace EmbeddedIOServices;
using namespace OperationArchitecture;
using namespace EmbeddedIOOperations;

namespace UnitTests
{
	class Operation_CANPackDataTests : public ::testing::Test
	{
	protected:
		struct Image
		{
			Operation_CANPackDataConfig config;
			Operation_CANPackData::Field fields[15];
		};
		static_assert(sizeof(Image) == 192);

		const Image _image{
			{{{0, 0, 0x80, 0, 0, 0, 0, 0x0F}}, 15, {}},
			{
				{1, 0, 0, 3, false, 0}, // Engine Torque Reduction Failure Status
				{1, 0, 3, 1, true, 0}, // Engine Torque Actual Extended Range Invalid
				{0.5, -848, 4, 12, false, 0}, // Engine Torque Actual Extended Range
				{1, 0, 17, 1, true, 0}, // Powertrain Regulated Generator Control Active
				{1, 0, 18, 1, true, 0}, // Accelerator Effective Position Invalid
				{1, 0, 19, 1, true, 0}, // Engine Torque Driver Requested Extended Range Invalid
				{0.5, -848, 20, 12, false, 0}, // Engine Torque Driver Requested Extended Range
				{100.0f / 255, 0, 32, 8, false, 0}, // Fuel Filter Remaining Life
				{1, 0, 40, 1, true, 0}, // Generator Current Invalid
				{1, 0, 41, 7, false, 0}, // Generator Current
				{100.0f / 255, 0, 48, 8, false, 0}, // Accelerator Effective Position
				{1, 0, 56, 1, true, 0}, // Engine Driver Preference Mode Switch 1 Enabled
				{1, 0, 57, 1, true, 0}, // Engine Driver Preference Mode Switch 1 Active
				{1, 0, 58, 1, true, 0}, // Economy Mode Active Indication On
				{1, 0, 59, 1, true, 0}, // Economy Mode Request Denied Indication On
			}
		};
		Instance<Operation_CANPackData> _operation{&_image.config};
	};

	TEST_F(Operation_CANPackDataTests, ConfigsAreCorrect)
	{
		ASSERT_EQ(&_image.fields[0], _image.config.Fields());
		ASSERT_TRUE(_image.config.Validate(sizeof(_image)));
		ASSERT_EQ((OperationSignature{1, 15}), _operation.OperationSignature());
		ASSERT_FALSE(_image.config.Validate(sizeof(_image) - sizeof(_image.fields[0])));
	}

	TEST_F(Operation_CANPackDataTests, ExecutingOperationPacksCANDataCorrectly)
	{
		Variable values[] = {Variable{}, 1, true, -702.5f, true, false, true, -566.0f, 33.4f, false, 17, 26.7f, false, false, false, true};
		Variable *args[16];
		for (size_t i = 0; i < 16; ++i) args[i] = &values[i];
		_operation.Execute(args);
		CANData_t data = values[0];
		ASSERT_EQ(data.Data[0], 0x31);
		ASSERT_EQ(data.Data[1], 0x23);
		ASSERT_EQ(data.Data[2], 0xD2);
		ASSERT_EQ(data.Data[3], 0x34);
		ASSERT_EQ(data.Data[4], 0x55);
		ASSERT_EQ(data.Data[5], 0x11);
		ASSERT_EQ(data.Data[6], 0x44);
		ASSERT_EQ(data.Data[7], 0x1F);
	}
}
