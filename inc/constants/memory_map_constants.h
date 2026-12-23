#pragma once
namespace psx
{
	constexpr uint32_t MAIN_RAM_SIZE   = 0x0001FFFFF;
	constexpr uint32_t DEV0_SIZE	   = 0x1FFFFFFFF;
	constexpr uint32_t DCAHCE_SIZE	   = 0x0000003FF;
	constexpr uint32_t IO_PORTS_SIZE   = 0x0000003FF;
	constexpr uint32_t DEV8_SIZE       = 0x000001FFF;
	constexpr uint32_t DEV1_SIZE       = 0x0001FFFFF;
	//constexpr uint32_t BIOS_ROM_SIZE   = 0x00007FFFF;
	constexpr uint32_t CACHE_CTRL_SIZE = 0x0000001FF;

	constexpr uint32_t KUSEG_RAM      = 0x00000000;
	constexpr uint32_t KUSEG_DEV0     = 0x1F000000;
	constexpr uint32_t KUSEG_DCACHE   = 0x1F800000;
	constexpr uint32_t KUSEG_IO_PORTS = 0x1F801000;
	constexpr uint32_t KUSEG_DEV8     = 0x1F802000;
	constexpr uint32_t KUSEG_DEV1     = 0x1FA00000;
	constexpr uint32_t KUSEG_BIOS_ROM = 0x1FC00000;

	constexpr uint32_t KSEG0_RAM      = 0x80000000;
	constexpr uint32_t KSEG0_DEV0     = 0x9F000000;
	constexpr uint32_t KSEG0_DCACHE   = 0x9F800000;
	constexpr uint32_t KSEG0_IO_PORTS = 0x9F801000;
	constexpr uint32_t KSEG0_DEV8     = 0x9F802000;
	constexpr uint32_t KSEG0_DEV1     = 0x9FA00000;
	constexpr uint32_t KSEG0_BIOS_ROM = 0x9FC00000;


	constexpr uint32_t KSEG1_RAM      = 0xA0000000;
	constexpr uint32_t KSEG1_DEV0     = 0xBF000000;
	constexpr uint32_t KSEG1_IO_PORTS = 0xBF801000;
	constexpr uint32_t KSEG1_DEV8     = 0xBF802000;
	constexpr uint32_t KSEG1_DEV1     = 0xBFA00000;
	constexpr uint32_t KSEG1_BIOS_ROM = 0xBFC00000;


	static constexpr uint32_t RAM_SIZE = 2097152; // 2MB
	static constexpr uint32_t BIOS_ROM_SIZE = 524288; // 512KB
}