#include <iostream>
#include <fstream>

#include "../inc/psx.h"
#include "../disassembly/disassembly.h"
#include "../inc/debugger/gui_debugger.h"
#include <chrono>
#include <thread>

psx::PlayStation::PlayStation() :
	m_bus(std::make_shared<BUS>()),
	m_debugger(std::make_shared<Tracer>("trace.txt")),
	m_context(std::make_shared<Context>(m_bus, m_debugger)),
	m_cpu(mips::CPU(m_context)),
	m_isRunning(true)
{
	testing::TestBuilder testBuilder;
	m_cpu_tests = testBuilder./*addTestMove().
							  addTestSetOn().*/
							  //addTestArithmeticOps().
							 /* addTestLoadWLR().*/
							  /*addTestStore(). */
							 /* addTestLoadByteOperations().
							  addTestLoadHalfwordOperations().
							  addTestLoad().
							  addTestLoadCOP2().
							  addTestBranch().
							  addTestJump().
							  addTestArithmeticOps(). */
							  //addTestStoreWLR().
							  addBios().
		                      build();

	readProgramFile();
	m_context->m_guiDbgCtx.disFilePath = "disFiles/bios.dis";
	initGUIDebugger(m_context);
}

psx::PlayStation::~PlayStation()
{

}

void psx::PlayStation::readProgramFile()
{
	/*for (uint32_t i = 0; i < m_cpu_tests.size(); i++)
	{
		disassemble(m_cpu_tests[i]->getName());
	}*/
}

void psx::PlayStation::disassemble(const std::string& name)
{
	std::filesystem::path binPath = "binFiles/" + name + ".bin";
	std::filesystem::create_directory("disFiles");
	std::filesystem::path outPath = "disFiles/" + name + ".dis";
	mips::Disassembly dis(binPath, outPath);
	dis.run();
}

void psx::PlayStation::runGUIDebug()
{
	while (m_isRunning)
	{
		m_cpu.emuCycle();
	}
}

void psx::PlayStation::run()
{
	std::thread debugThread(&psx::PlayStation::runGUIDebug, this);

	//disassemble("bios");
	for (uint32_t i = 0; i < m_cpu_tests.size(); i++)
	{
		std::string testHeader = "==== TEST [ " + std::to_string(i + 1) + " / " + 
			                     std::to_string(m_cpu_tests.size()) + "]: " + 
								 m_cpu_tests[i]->getName() + " ====\n";
		m_context->getTracer()->log(testHeader);
		
		m_bus->loadTest(m_cpu_tests[i], m_cpu_tests[i]->getSize(), m_cpu_tests[i]->getStartAddr());
		m_cpu.setPC(m_cpu_tests[i].get()->getStartAddr());
		m_context->m_cpuCtx.pc = m_cpu_tests[i].get()->getStartAddr();

		while (m_isRunning)
		{
			if (m_context->showGUI())
			{
				m_isRunning = showGUIDebugger(m_context);
			}
 		}

		if (debugThread.joinable())
		{
			debugThread.join();
		}
		m_context->getTracer()->log("\n");
		m_cpu.reset();
		m_bus.get()->reset();
		m_isRunning = true;
	}
}