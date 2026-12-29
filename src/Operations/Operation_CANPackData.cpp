#include "Operations/Operation_CANPackData.h"

using namespace OperationArchitecture;
using namespace EmbeddedIOServices;

namespace EmbeddedIOOperations
{
	void Operation_CANPackData::ExecuteFrame(Variable **variables)
	{
		const auto &config = Configuration();
		const auto *fields = config.Fields();
		uint64_t dataAsInt = 0;
		for (auto byte : config.Base.Data) dataAsInt = (dataAsInt << 8) | byte;
		for(uint8_t i = 0; i < config.Count; i++)
		{
			if(variables[i+1] == nullptr || variables[i+1]->Type == VOID)
				continue;
			uint64_t rawValue;
			if(fields[i].CastToBool)
			{
				rawValue = static_cast<bool>(*variables[i+1]);
			}
			else
			{
				rawValue = (*variables[i+1] - Variable(fields[i].Adder)) / Variable(fields[i].Multiplier);
			}
			dataAsInt &= ~(0xFFFFFFFFFFFFFFFF >> (64 - fields[i].BitLength) << (64 - (fields[i].BitLocation + fields[i].BitLength)));
			dataAsInt |= (rawValue & (0xFFFFFFFFFFFFFFFF >> (64 - fields[i].BitLength))) << (64 - (fields[i].BitLocation + fields[i].BitLength));
		}
		CANData_t data{};
		for(int i = 7; i >= 0; i--)
		{
			data.Data[i] |= dataAsInt & 0xFF;
			dataAsInt >>= 8;
		}
		*variables[0] = data;
	}
}
