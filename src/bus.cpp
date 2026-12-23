#include <iostream>
#include <assert.h>
 
#include "../inc/bus.h"
#include "../inc/constants/cpu_constants.h"
#include "../inc/cpu/opcodes.h"
#include "../inc/constants/memory_map_constants.h"


psx::BUS::BUS() : m_guiData{ 0, StoreSize::BYTE, false }
{ 
	m_ram.resize(RAM_SIZE);
	m_biosROM.resize(BIOS_ROM_SIZE);
}

void psx::BUS::loadTest(std::shared_ptr<testing::Test>& test, uint32_t testSize, uint32_t startAddr)
{
	bool invalid = false;
	auto memoryPtr = getMemPtr(startAddr, invalid);
	if (invalid)
	{
		return;
	}
	const uint8_t* testBin = test->getTestBin();
	memcpy(&(*memoryPtr), testBin, testSize);
}

uint8_t psx::BUS::readByte(uint32_t addr) 
{ 
	uint32_t word = 0;
	bool invalid = false;
	auto memoryPtr = getMemPtr(addr, invalid);
	if (invalid)
	{
		return word;
	}

	return memoryPtr[0];
};

uint16_t psx::BUS::readHalfword(uint32_t addr)
{	
	uint32_t word = 0;
	bool invalid = false;
	auto memoryPtr = getMemPtr(addr, invalid);
	if (invalid)
	{
		return word;
	}

	return (memoryPtr[1] << 8) | memoryPtr[0];
}

uint32_t psx::BUS::readWord(uint32_t addr)
{

	uint32_t word = 0;
	bool invalid = false;
	auto memoryPtr = getMemPtr(addr, invalid);
	if (invalid)
	{
		return word;
	}

	memcpy(&word, &memoryPtr[0], cpu_constants::WORD_SIZE_BYTES);

	return word;
}

void psx::BUS::storeByte(uint32_t addr, uint8_t data)
{
	m_guiData.setBusWriteInfo(true, StoreSize::BYTE, addr);
	bool invalid = false;
	auto memoryPtr = getMemPtr(addr, invalid);
	if (invalid)
	{
		return;
	}
	memoryPtr[0] = data;
}


void psx::BUS::storeHalfword(uint32_t addr, uint16_t data)
{
	m_guiData.setBusWriteInfo(true, StoreSize::HALFWORD, addr);
	bool invalid = false;
	auto memoryPtr = getMemPtr(addr, invalid);
	if (invalid)
	{
		return;
	}
	memoryPtr[0] = data & cpu_constants::BYTE_MASK;
	memoryPtr[1] = (data >> cpu_constants::BYTE_SIZE_BITS);
}

void psx::BUS::storeWord(uint32_t addr, uint32_t data)
{
	m_guiData.setBusWriteInfo(true, StoreSize::WORD, addr);
	bool invalid = false;
	auto memoryPtr = getMemPtr(addr, invalid);
	if (invalid)
	{
		return;
	}
	memoryPtr[0] = data & cpu_constants::BYTE_MASK;
	memoryPtr[1] = (data >> cpu_constants::BYTE_SIZE_BITS) & cpu_constants::BYTE_MASK;
	memoryPtr[2] = (data >> (cpu_constants::BYTE_SIZE_BITS * 2)) & cpu_constants::BYTE_MASK;
	memoryPtr[3] = (data >> (cpu_constants::BYTE_SIZE_BITS * 3));
}

bool psx::BUS::isProgramEnd(uint32_t pc)
{
	return readWord(pc) == cpu_constants::END;
}

void psx::BUS::reset()
{
	memset(&(*m_ram.begin()), 0, RAM_SIZE);
}

uint32_t psx::BUS::getMemorySize()
{
	return BIOS_ROM_SIZE;
}


std::vector<uint8_t>::iterator psx::BUS::getMemPtr(uint32_t addr, bool& invalid)
{
	invalid = false;
	if ((addr & 0x0FF00000) == 0xFC00000)
	{
		if ((addr & 0x000FFFFF) >= BIOS_ROM_SIZE)
		{
			invalid = true;
			return m_ram.end();
		}
		return m_biosROM.begin() + (addr & 0x000FFFFF);
	}
	else if ((addr & 0x0F000000) == 0x0)
	{
		assert(!(addr & 0x0F000000)); // Beyond RAM, IO ports not suported yet
		if ((addr & 0x00FFFFFF) >= RAM_SIZE)
		{
			invalid = true;
			return m_ram.end();
		}
		return m_ram.begin() + (addr & 0x0FFFFFFF);
	}
	invalid = true;
	return m_ram.end();
}

