#pragma once
#include <memory>
#include <string>

#include "../inc/bus.h"
#include "../inc/debugger/debugger.h"
#include "../inc/constants/cpu_constants.h"


namespace psx
{
	class Context
	{
	private:
		std::shared_ptr<BUS>      m_bus;
		bool                      m_traceEnabled;
		std::shared_ptr<Tracer> m_tracer;
		bool					  m_showGUI;

	public:
		Context(std::shared_ptr<BUS> bus, std::shared_ptr<psx::Tracer> debugger);
		std::shared_ptr<BUS> getBus();
		bool isTraceEnabled();
		bool showGUI();
		std::shared_ptr<Tracer> getTracer();

		struct CPUContext
		{
			uint32_t												 pc;
			std::array<uint32_t, cpu_constants::NUMBER_OF_REGISTERS> registerFile;
			uint32_t											     hi; 
			uint32_t											     lo;	
			int32_t                                                  dirtyRegister;
		};

		struct GUIDebugContext
		{
			std::string				  disFilePath;
			bool                      runCycle;
			bool                      breakMode;
			char                      ttyChar; 
			bool                      ttyDirty;
			std::unordered_map<uint32_t, bool> breakPointLines;
		};
		CPUContext		m_cpuCtx;
		GUIDebugContext m_guiDbgCtx;

	};
}