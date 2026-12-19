#pragma once
#include <vector>
#include "test.h"
#include "registermap.h"

namespace testing
{
	class TestStore : public Test
	{
	public:
		TestStore() : Test("TEST_STORE")
		{
			initRegister(at, 0x1EEA);
			sb(1, 2, 300);
			lb(5, 2, 300);
			nop();
			addi(5, 5, -10);
			sh(1, 6, 300);
			lh(5, 2, 300);
			nop();
			addi(5, 5, -10);
			sll(5, 5, 2);
			initRegister(10, 5);
			sllv(5, 5, 10);
			initRegister(t5, -8);
			sra(t6, t5, 1);
			addi(t5, zero, 32);
			sra(t6, t5, 1);
			addi(a0, zero, 0b100000);
			srav(t6, t5, a0);
			sra(a0, a0, 5);
			srav(t6, t5, a0);
			addi(t0, zero, -10);
			sra(t2, t0, 8);
			srl(t2, t0, 8);
			addi(t1, zero, 8);
			srav(t2, t0, t1);
			srlv(t2, t0, t1);
			endProgram();


			m_memory[0x300] = 'T';
			m_memory[0x301] = 'E';
			m_memory[0x302] = 'S';
			m_memory[0x303] = 'T';
			m_memory[0x304] = '_';
			m_memory[0x305] = 'S';
			m_memory[0x306] = 'T';
			m_memory[0x307] = 'O';
			m_memory[0x308] = 'R';
			m_memory[0x309] = 'E';
		}
	};

	class TestMove : public Test
	{
	public:
		TestMove() : Test("TEST_MOVE")
		{
			initRegister(at, 40);
			initRegister(v0, 6);
			div(at, v0);
			mfhi(a0);
			mflo(a1);
			mtc0(a3, a1);
			mtc2(a0, a0);
			mfc0(a2, 5);
			mfc2(t0, 4);
			add(t0, t0, a2);
			mthi(t0);
			mtlo(a1);
			ctc2(t0, 2);
			cfc2(a1, 2);
			endProgram();
		}
	};

	class TestSetOn : public Test
	{
	public:
		TestSetOn() : Test("TEST_SET_ON")
		{
			initRegister(t0, 2);
			initRegister(t1, 3);
			slt(t2, t0, t1);
			slt(t2, t0, a1);
			slti(t2, t1, 2);
			slti(t2, t1, 4);
			sltiu(t2, t1, -23);
			addi(t1, zero, -45);
			sltiu(t2, t1, -23);
			addi(t0, zero, -34);
			sltu(t2, t1, t0);
			sltu(t2, t0, t1);
			endProgram();
		}
	};


	class TestArithmeticOps : public Test
	{
	public: 
		TestArithmeticOps() : Test("TEST_ARITHMETIC_OPS")
		{
			lw(v0, zero, 200);
			initRegister(v1, v1);
			mult(v0, v1);
			multu(v0, v1);
			initRegister(a1, 1);
			initRegister(a2, 0);
			nor(a3, a1, a2);
			initRegister(t0, 2);
			initRegister(t1, 1);
			or_(t1, t1, t0);
			ori(t1, t1, 0b1000);
			lw(t0, zero, 200);
			nop(); 
			addiu(t0, t0, -4);
			addu(t0, t1, t0);
			and_(t0, t1, t0);
			andi(t0, t0, 0b11001);
			addi(t0, zero, 40);
			addi(t1, zero, -5);
			div(t0, t1);
			divu(t0, t1);
			sub(t2, t1, t0);
			subu(t2, t0, t1);
			lhu(t3, zero, 200);
			lw(t0, zero, 200);
			nop();
			xor_(t2, t0, t3);
			xori(t2, t0, 0xFF);
			endProgram();


			// 2147483647
			m_memory[200] = 0xFF;
			m_memory[201] = 0xFF;
			m_memory[202] = 0xFF;
			m_memory[203] = 0xFF;

			m_memory[0x300] = 'T';
			m_memory[0x301] = 'E';
			m_memory[0x302] = 'S';
			m_memory[0x303] = 'T';
			m_memory[0x304] = '_';
			m_memory[0x305] = 'A';
			m_memory[0x306] = 'R';
			m_memory[0x307] = 'I';
			m_memory[0x308] = 'T';
			m_memory[0x309] = 'H';
			m_memory[0x30A] = 'M';
			m_memory[0x30B] = 'E';
			m_memory[0x30C] = 'T';
			m_memory[0x30D] = 'I';
			m_memory[0x30E] = 'C';
			m_memory[0x30F] = '_';
			m_memory[0x310] = 'O';
			m_memory[0x311] = 'P';
			m_memory[0x312] = 'S';
		}
	};
	

	class TestLoadWLR : public Test
	{
	public:
		TestLoadWLR() : Test("TEST_LOAD_WLR")
		{
			initRegister(t1, 200);

			lwl(t0, t1, 0); 
			nop();
			lwl(t0, t1, 1);
			nop();
			lwl(t0, t1, 2);
			nop();
			lwl(t0, t1, 3);
			nop();

			add(t0, zero, zero);

			lwr(t0, t1, 3);
			nop();
			lwr(t0, t1, 2);
			nop();
			lwr(t0, t1, 1);
			nop();
			lwr(t0, t1, 0);
			nop();

			add(t0, zero, zero);

			lwl(t0, t1, 0);
			lwr(t0, t1, 3);
			nop();
			add(t0, zero, zero);
			lwl(t0, t1, 2);
			lwr(t0, t1, 2);
			nop();
			add(t0, zero, zero);
			lwl(t0, t2, 203);
			lwr(t0, t2, 205);
			nop();
			endProgram();
			// word1:|AA|BB|CC|DD|
			//       |--|--|--|--|			
			// word2:|AD|AB|EE|FF|
			//       |--|--|--|--|
			m_memory[200] = 0xDD;
			m_memory[201] = 0xCC;
			m_memory[202] = 0xBB;
			m_memory[203] = 0xAA;
			m_memory[204] = 0xFF;
			m_memory[205] = 0xEE;
			m_memory[206] = 0xAB;
			m_memory[207] = 0xAD;
		}
	};

	class TestLoad : public Test
	{
	public: 
		TestLoad() : Test("TEST_LOAD")
		{
			lw(t0, zero, 0x100);
			nop();
			lui(t0, zero, 0xAABB);
			endProgram();
			m_memory[0x100] = 0xEF;
			m_memory[0x101] = 0xBE;			
			m_memory[0x102] = 0xDA;
			m_memory[0x103] = 0xDE;
		};
	};

	class TestLoadByteOperations : public Test
	{
	public:
		TestLoadByteOperations() : Test("TEST_LOAD_BYTE")
		{
			initRegister(t0, 0xF0);
			lb(t1, t0, 3);
			nop();
			lb(t2, t1, 0xF4 - 0x7F);
			nop();
			lbu(t3, t2, 0x80 + 0xF3);
			nop();
			lbu(t4, t3, 0xF4 - 0x7F);
			nop();
			endProgram();	
			m_memory[0xF3] = 0x7F; 
			// 0x80 -> uin8_t = 257 / int8_t = -128 
			m_memory[0xF4] = 0x80;
			m_memory[0xF5] = 0x80;
		}
	};

	class TestLoadHalfwordOperations : public Test
	{
	public:
		TestLoadHalfwordOperations() : Test("TEST_LOAD_HALFWORD")
		{
			initRegister(t0, 0x105);
			lh(t1, t0, -5);
			nop();
			lh(t2, t1, 0);
			nop();
			addi(t2, t2, 0x4000);
			lhu(t3, t2, 0x4100);
			nop();
			lhu(t4, t3, 0);
			nop();

			// 0x101
			m_memory[0x100] = 0x02;
			m_memory[0x101] = 0x01;
			// 0x8000 -> uin16_t = 32768 / int16_t = -=32768
			m_memory[0x102] = 0x00;
			m_memory[0x103] = 0x80;
			endProgram();
		}
	};


	class TestLoadCOP2 : public Test
	{
	public:
		// Load 314 into COP2 data register 12 (SXY0)
		TestLoadCOP2() : Test("TEST_LOAD_COP2")
		{
			initRegister(a0, 20);
			initRegister(a1, 0x200);
			lwc2(12, a0, 100);
			mfc2(t0, 12);
			addi(t0, t0, -10);
			swc2(12, a1, -3);
			lw(t0, a1, -3);
			nop();
			addi(t0, t0, -10);
			endProgram();

			//// 314
			//m_memory[120] = 58;
			//m_memory[121] = 1;

			//// -23
			m_memory[120] = 0xE9;
			m_memory[121] = 0xFF;
			m_memory[122] = 0xFF;
			m_memory[123] = 0xFF;
		}
	};

	class TestBranch : public Test
	{
	public: 
		TestBranch() : Test("TEST_BRANCH")
		{
			label("beq");
			{
				initRegister(t0, 0); // i
				initRegister(t1, 4); // i < 4
				initRegister(t2, 1); // var = 1
				initRegister(t3, 2); // const == 2
				label("loop");
				{
					beq(t0, t1, "return_beq");
					nop();
					mult(t2, t3);   // var *= 2
					mflo(t2);
					addi(t0, t0, 1); // i++
					j("loop");
					nop();
				}
				label("return_beq");
				{
					jr(ra);
					nop();
				}
			}

			label("bne");
			{
				initRegister(t0, 1);
				initRegister(t1, 1);
				label("loop2");
				{
					bne(t0, t1, "return_bne");
					nop();
					addi(t0, t0, -1);
					j("loop2");
					nop();
				}
				label("return_bne");
				{
					jr(ra);
					nop();
				}
			}
			
			label("bgez");
			{
				initRegister(t0, -3);
				label("loop3");
				{
					bgez(t0, 4);
					nop();
					addi(t0, t0, 1);
					j("loop3");
					nop();
				}
				label("increment_t0");
				{
					addi(t0, t0, 1);
				}
				label("loop4");
				{
					bgez(t0, "return_bgez");
					nop();
					addi(t0, t0, 1);
					j("loop4");
					nop();
				}
				label("return_bgez");
				{
					jr(ra);
					nop();
				}
			}


			label("bgezal");
			{
				add(a0, zero, ra); // Save memory addr to main return
				initRegister(t0, 12);
				bgezal(t0, "branch_addr");
				addi(t1, zero, 0);
				bgezal(t0, "branch_addr");
				addi(t1, zero, -12);
				bgezal(t0, "branch_addr"); // this branch should be ingored
				add(ra, zero, a0);
				jr(ra);
				nop();

			};

			label("bgtz");
			{
				initRegister(t0, -4);

				label("loop5");
				{
					bgtz(t0, "program_end");
					addi(t0, t0, 1);
					j("loop5");
					nop();
				};
			};
			
			label("blez");
			{
				initRegister(t0, -5);
				label("loop6");
				{
					blez(t0, "loop6");
					addi(t0, t0, 1);
					j("program_end");
					nop();
				}
			}

			label("bltz");
			{
				initRegister(t0, -5);
				label("loop7");
				{
					bltz(t0, "loop7");
					addi(t0, t0, 1);
					j("program_end");
					nop();
				}
			}

			label("bltzal");
			{
				add(a0, zero, ra); // Save memory addr to main return
				initRegister(t0, -12);
				bltzal(t0, "branch_addr");
				addi(t1, zero, 5);
				bltzal(t0, "branch_addr"); // Should be ingored
				add(ra, zero, a0);
				jr(ra);
				nop();
			}

			label("branch_addr");
			{
				j("set_t0_to_t1");
				nop();
			}

			label("set_t0_to_t1");
			{
				add(t0, zero, t1);
				jr(ra);
				nop();
			}

			label("main");
			{
				jal("bgez");
				nop();		
				label("program_end");
				{
					endProgram();
				}
			}
		}
	};

	class TestJump : public Test
	{
	public:
		TestJump() : Test("TEST_JUMP")
		{
			label("set_1_if_not_equals");
			{
				initRegister(t0, 12);
				initRegister(t1, 15);
				bne(t0, t1, 2);
				nop();
				or_(t0, t1, t0);
				jr(ra); 
				nop();
			}
		
			label("main");
			{
				jal("set_1_if_not_equals");
				nop();
				initRegister(t0, 23);
				initRegister(t2, 256);
				jal("add_t0_t2");
				nop();
				endProgram();
			}

			label("add_t0_t2");
			{
				add(t3, t0, t2);
				mult(t3, t3);
				jr(ra);
				nop();
			}
		};
	};

	class TestStoreWLR : public Test
	{
	public:
		TestStoreWLR() : Test("TEST_STORE_WLR")
		{

			label("swl");
			{
				initRegister(t4, 0);
				initRegister(t5, 4);
				label("swl_loop");
				{
					beq(t4, t5, "return_to_main");
					nop();
					add(t6, t4, t1);
					swl(t0, t6, 0);
					lw(t3, t1, 0);
					j("swl_loop");
					addi(t4, t4, 1);
				}

				label("return_to_main");
				{
					jr(ra);
					nop();
				}
			}

			label("swr");
			{
				addi(t4, zero, 3);
				label("swr_loop");
				{
					bltz(t4, "return_to_main");
					add(t5, t4, t1);
					swr(t0, t5, 0);
					lw(t3, t1, 0);
					j("swr_loop");
					addi(t4, t4, -1);
				}

				label("return_to_main");
				{
					jr(ra);
					nop();
				}
			}


			label("main");
			{
				initRegister(t0, 0xAABB);
				sll(t0, t0, 16);
				ori(t0, t0, 0xCCDD);
				initRegister(t1, 200);
				jal("swl");
				nop();
				addi(t1, t1, 4);
				jal("swr");
				nop();
				syscall();
			}

			endProgram();

			m_memory[200] = 0xEE;
			m_memory[201] = 0xEE;
			m_memory[202] = 0xEE;
			m_memory[203] = 0xEE;
			m_memory[204] = 0xFF;
			m_memory[205] = 0xFF;
			m_memory[206] = 0xFF;
			m_memory[207] = 0xFF;
		}
	};

	class Bios : public Test
	{
	public:
		Bios() : Test("BIOS") {
			loadBinary("bios/bios.bin");
		};
	};
}
