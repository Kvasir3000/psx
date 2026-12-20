#include "../inc/context.h"

psx::Context::Context(std::shared_ptr<psx::BUS> bus, std::shared_ptr<psx::Debugger> debugger) :
	m_bus(bus),
	m_debugger(debugger),
	m_isDebugMode(true),
	m_showGUI(true),
	m_cpuCtx{ 0, {0}, 0, 0, -1, false},
	m_guiDbgCtx{ "", false, true }
{

}

std::shared_ptr<psx::BUS> psx::Context::getBus()
{
	return m_bus;
}

bool psx::Context::isDebug()
{
	return m_isDebugMode;
}

bool psx::Context::showGUI()
{
	return m_showGUI;
}

std::shared_ptr<psx::Debugger> psx::Context::getDebugger()
{
	return m_debugger;
}