#pragma once
#include <string>
#include "stdint.h"
#include <sstream>
#include <iomanip>

namespace mips
{
	constexpr std::array<const char*, cpu_constants::NUMBER_OF_REGISTERS> REGISTER_NAMING_MAP =
	{
		"$zero", "$at", "$v0", "$v1", "$a0", "$a1", "$a2", "$a3", "$t0", "$t1", "$t2",
		"$t3",   "$t4", "$t5", "$t6", "$t7", "$s0", "$s1", "$s2", "$s3", "$s4", "$s5",
		"$s6",   "$s7", "$t8", "$t9", "$k0", "$k1", "$gp", "$sp", "$fp", "$ra"
	};

	template<typename Type>
	struct Register
	{
		Register(uint32_t idx, Type v, bool traceEnabled=false)
		{
			value = v;
			if (traceEnabled)
			{
				name = REGISTER_NAMING_MAP[idx];
			};
		};
		Type value;
		std::string name;

		void set_value(Type v) { value = v; }
	};

	template<typename Type>
	struct Immediate
	{
		Immediate(Type v, bool traceEnabled=false)
		{
			value = v;
			if (traceEnabled)
			{
				std::stringstream stream;
				stream << std::hex << std::setw(4) << std::setfill('0') << v;
				//name = "$" + std::to_string(v);
				name = "0x" + stream.str();
			}
		};
		Type value;
		std::string name;
	};

	struct COPRegister
	{
		COPRegister(uint32_t copIdx, uint32_t regIdx, uint32_t v, bool traceEnabled=false)
		{
			value = v;
			if (traceEnabled)
			{
				std::string cop_name = (copIdx == 0) ? "$COP0" : "$GTE";
				name = cop_name + "_r" + std::to_string(regIdx);
			}
		};
		uint32_t value;
		std::string name;
	};

}