#include <iostream>
#include <assert.h>

#include "../../inc/cpu/cpu.h"
#include "../../inc/cpu/decoder.h"
#include "../tests/registermap.h"
#include <chrono>

mips::CPU::CPU(std::shared_ptr<psx::Context> context) :
	m_context(context),
	m_pc(0)
{
	m_bus = m_context->getBus();
	m_tracer = m_context->getTracer();

	m_registerFile.fill(0);

	m_delaySlot = { cpu_constants::DelaySlotState::None, 0 };
}

mips::CPU::CPU()
{
	 
}

mips::CPU::~CPU()
{
}

bool mips::CPU::emuCycle()
{
	if (m_bus->isProgramEnd(m_pc) && m_delaySlot.status != cpu_constants::DelaySlotState::Execute)
	{
		return false;
	}

	if (m_delaySlot.status != cpu_constants::DelaySlotState::Execute)
	{
		if (m_context->m_guiDbgCtx.breakMode && !m_context->m_guiDbgCtx.runCycle)
		{
			return true;
		}

		fetchInstruction();
		m_instructionCallback = m_decoder.getCallback(m_instruction);
		executeInstruction();
		m_pc += cpu_constants::WORD_SIZE_BYTES;
		updateContext();
	}
	else
	{
		executeDelayedBranch();
		updateContextPC();
		toggleRunCycle();
	}
	
	if (!m_delayLoads.empty() && m_delayLoads.front().status == cpu_constants::DelaySlotState::Execute)
	{
		executeDelayedLoad();
		updateContext();
	}


	return true; 
}


void mips::CPU::scanTTL()
{
	using namespace testing;
	if ((m_pc == 0xA0 && m_registerFile[t1] == 0x3C) || (m_pc == 0xB0 && m_registerFile[t1] == 0x3D))
	{
		m_context->m_guiDbgCtx.ttyChar = m_registerFile[a0];
		m_context->m_guiDbgCtx.ttyDirty = true; 
	}
}

void mips::CPU::fetchInstruction()
{
	uint32_t instructionWord = m_bus->readWord(m_pc);
	m_instruction = Instruction(instructionWord);
}

void mips::CPU::executeInstruction()
{
	scanTTL();
	if (m_delaySlot.status == cpu_constants::DelaySlotState::Pending)
	{
		m_delaySlot.status = cpu_constants::DelaySlotState::Execute;
	}

	if (!m_delayLoads.empty() && m_delayLoads.front().status == cpu_constants::DelaySlotState::Pending)
	{		
		m_delayLoads.front().status = cpu_constants::DelaySlotState::Execute;
	}
	
	if (m_instructionCallback)
	{
		if (m_context->isTraceEnabled())
		{
			m_tracer->logPC(m_pc);
		}
		(this->*m_instructionCallback)();
		m_instructionCallback = 0;
	}
}

void mips::CPU::executeDelayedBranch()
{
	//assert(m_delaySlot.status == cpu_constants::DelaySlotState::Execute && m_delaySlot.targetAddress != 0);

	m_pc = m_delaySlot.targetAddr;

	if (m_context->isTraceEnabled())
	{
		m_tracer->logDelayedBranch(m_pc);
	}


	m_delaySlot.status = cpu_constants::DelaySlotState::None;
	m_delaySlot.targetAddr = 0;
}

void mips::CPU::executeDelayedLoad()
{
	DelayLoad load = m_delayLoads.front();

	assert(load.status == cpu_constants::DelaySlotState::Execute && load.registerIdx != 0);

	m_registerFile[load.registerIdx] = load.data;

	if (m_context->isTraceEnabled())
	{
		Register<uint32_t> rt = Register<uint32_t>(load.registerIdx, m_registerFile[load.registerIdx]);
		m_tracer->logDelayedLoadOp(rt, load.sign, load.size);
	}

	m_delayLoads.pop();
}


void mips::CPU::toggleRunCycle()
{
	if (m_context->m_guiDbgCtx.breakMode)
	{
		m_context->m_guiDbgCtx.runCycle = false;
	}
}

void mips::CPU::updateContextPC()
{
	m_context->m_cpuCtx.pc = m_pc;
	if (m_context->m_guiDbgCtx.breakPointLines.find(m_pc) != m_context->m_guiDbgCtx.breakPointLines.end() && 
		m_delaySlot.status != cpu_constants::DelaySlotState::Execute)
	{
		m_context->m_guiDbgCtx.runCycle = false;
		m_context->m_guiDbgCtx.breakMode = true;
	}
}

void mips::CPU::updateContextRegisters()
{
	m_context->m_cpuCtx.dirtyRegister = -1;
	m_context->m_cpuCtx.dirtyRegister = m_context->m_cpuCtx.hi != m_hi ? 32 : m_context->m_cpuCtx.dirtyRegister;
	m_context->m_cpuCtx.dirtyRegister = m_context->m_cpuCtx.lo != m_lo ? 33 : m_context->m_cpuCtx.dirtyRegister;
	m_context->m_cpuCtx.hi = m_hi;
	m_context->m_cpuCtx.lo = m_lo;
	for (uint32_t i = 0; i < cpu_constants::NUMBER_OF_REGISTERS; i++)
	{
		m_context->m_cpuCtx.dirtyRegister = m_context->m_cpuCtx.registerFile[i] != m_registerFile[i] ? i : m_context->m_cpuCtx.dirtyRegister;
		m_context->m_cpuCtx.registerFile[i] = m_registerFile[i];
	}
}

void mips::CPU::updateContext()
{
	updateContextPC();
	toggleRunCycle();
	updateContextRegisters();
}

void mips::CPU::raiseException(std::string exception)
{
	//std::string exception = exceptionType + " exception raised, COP0 is not implemented yet";
	m_tracer->logWarning(exception);
}

bool mips::CPU::checkOverflow(int32_t num1, int32_t num2, int32_t result)
{
	if (((num1 > 0) && (num2 > 0) && result <= 0) || ((num1 < 0) && (num2 < 0) && result >= 0))
	{
		return true;
	}
	return false;
}

bool mips::CPU::isAligned(uint32_t addr, cpu_constants::LoadSize loadSize)
{
	if (loadSize == cpu_constants::LoadSize::Halfword && (addr & cpu_constants::HALFWORD_ALIGNED_MASK))
	{
		return true;
	}
	else if (loadSize == cpu_constants::LoadSize::Word && (addr & cpu_constants::WORD_ALIGNED_MASK))
	{
		return true;
	}
	return false;
}


void mips::CPU::reset()
{
	m_registerFile.fill(0);
	m_hi = 0;
	m_lo = 0;
	m_pc = 0;
}

void mips::CPU::setPC(uint32_t addr)
{
	m_pc = addr; 
}