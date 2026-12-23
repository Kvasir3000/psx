#include "../inc/context.h"

psx::Context::Context(std::shared_ptr<psx::BUS> bus, std::shared_ptr<psx::Tracer> debugger) :
	m_bus(bus),
	m_tracer(debugger),
	m_traceEnabled(false),
	m_showGUI(true),
	m_cpuCtx{ 0, {0}, 0, 0, -1},
	m_guiDbgCtx{ "", false, true , '\0', false, {} }
{

}

std::shared_ptr<psx::BUS> psx::Context::getBus()
{
	return m_bus;
}

bool psx::Context::isTraceEnabled()
{
	return m_traceEnabled;
}

bool psx::Context::showGUI()
{
	return m_showGUI;
}

std::shared_ptr<psx::Tracer> psx::Context::getTracer()
{
	return m_tracer;
}