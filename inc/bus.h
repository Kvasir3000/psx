#pragma once 

#include <stdint.h>
#include <memory>
#include "../tests/testbuilder.h"

namespace psx 
{
	class BUS
	{
	public:
		BUS();
		~BUS() {};
		void     loadTest(std::shared_ptr<testing::Test>& test, uint32_t testSize, uint32_t startAddr);
		uint8_t  readByte(uint32_t addr);
		uint16_t readHalfword(uint32_t addr);
		uint32_t readWord(uint32_t addr);

		void storeByte(uint32_t addr, uint8_t data);
		void storeHalfword(uint32_t addr, uint16_t data);
		void storeWord(uint32_t addr, uint32_t data);

		bool     isProgramEnd(uint32_t pc);

		void     reset();

		uint32_t getMemorySize();
		
		enum class StoreSize
{
			BYTE,
			HALFWORD,
			WORD = 3
		};
		struct BusWriteInfo
		{
			uint32_t  addr;
			StoreSize storeSize;
			bool      dirty;
			void setBusWriteInfo(bool dirty, StoreSize size= StoreSize::BYTE, uint32_t addr = 0)
			{
				this->dirty = dirty;
				storeSize = size; 
				this->addr = addr;
			}
		};
		BusWriteInfo m_guiData;

	private:
		
		std::vector<uint8_t>	  m_ram;
		std::vector<uint8_t>	  m_biosROM;

		std::vector<uint8_t>::iterator getMemPtr(uint32_t addr, bool& invalid);
	};
}
