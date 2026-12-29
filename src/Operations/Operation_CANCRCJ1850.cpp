#include "Operations/Operation_CANCRCJ1850.h"
#include "ICANService.h"
#include <array>

using namespace OperationArchitecture;
using namespace EmbeddedIOServices;

namespace EmbeddedIOOperations
{
	static constexpr std::array<uint8_t, 256> makeCRCJ1850Table() {
		std::array<uint8_t, 256> table{};
		for (int i = 0; i < 256; ++i) {
			uint8_t crc = static_cast<uint8_t>(i);
			for (int bit = 0; bit < 8; ++bit) {
				crc = (crc & 0x80)  ? static_cast<uint8_t>((crc << 1) ^ 0x1D)
									: static_cast<uint8_t>(crc << 1);
			}
			table[i] = crc;
		}
		return table;
	}

	static constexpr auto crcJ1850Table = makeCRCJ1850Table();

	void Operation_CANCRCJ1850::ExecuteFrame(Variable **variables)
	{
		const auto &config = Configuration();
		CANData_t data = *variables[0];

		// Start is a bit offset. An unaligned byte spans two frame bytes.
		uint8_t crc = 0xFF;
		for(uint8_t i = config.Start; i < config.Start + config.Length; i+=8)
		{
			const uint8_t byteIndex = i / 8;
			const uint8_t bitIndex = i % 8;
			const uint8_t byteValue = bitIndex == 0 ? data.Data[byteIndex] : (data.Data[byteIndex] >> bitIndex) | (data.Data[byteIndex + 1] << (8 - bitIndex));
			crc = crcJ1850Table[crc ^ byteValue];
		}

		// Preserve the bits on either side of the checksum.
		const uint8_t crcByteIndex = config.Offset / 8;
		const uint8_t crcBitIndex = config.Offset % 8;
		if(crcBitIndex == 0)
		{
			data.Data[crcByteIndex] = crc;
		}
		else
		{
			data.Data[crcByteIndex] &= ~(0xFF << crcBitIndex);
			data.Data[crcByteIndex] |= (crc << crcBitIndex);
			data.Data[crcByteIndex + 1] &= ~(0xFF >> (8 - crcBitIndex));
			data.Data[crcByteIndex + 1] |= (crc >> (8 - crcBitIndex));
		}

		*variables[0] = data;
	}
}
