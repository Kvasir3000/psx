#include <iomanip>

#include "../inc/debugger/debugger.h"

namespace psx
{
	Tracer::Tracer(std::filesystem::path outPath)
	{
#if !defined CONSOLE_OUTPUT
		m_traceFile.open(outPath);

		if (!m_traceFile.is_open())
		{
			std::cout << "ERROR: Debugger: Failed to create trace file\n";
		}
#endif
	}

	psx::Tracer::~Tracer()
	{
#if !defined CONSOLE_OUTPUT
		m_traceFile.close();
#endif
	}

	void Tracer::setMode(Mode mode)
	{
		m_mode = mode;
	}

	void Tracer::log(std::string message)
	{
		OUTPUT_STREAM << message << "\n";
	}

	void Tracer::logWarning(std::string message)
	{
		if (m_mode == Mode::DIS)
		{
			return;
		}
		OUTPUT_STREAM << "WARNING: " << message << "\n";
	}

	void Tracer::logPC(uint32_t pc)
	{
		if (m_mode == Mode::DIS)
		{
			OUTPUT_STREAM << "\n";
			return;
		}
		OUTPUT_STREAM << "PC=0x" << SET_ADDRES_STYLE << pc << "-> " << std::dec;
	}

	void Tracer::logDelayedBranch(uint32_t pc)
	{
		if (m_mode == Mode::DIS)
		{
			OUTPUT_STREAM << "\n";
			return;
		}

		OUTPUT_STREAM << "Executing delayed branch -> 0x" << SET_ADDRES_STYLE << pc << "\n";
	}
}