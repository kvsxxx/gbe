#include "instructions.h"
#include "alu.h"
#include "cpu.h"

#include <stdint.h>

#pragma region "getter"
uint16_t get_af(const Registers *registers) {
    return ((uint16_t)registers->a << 8) | registers->f;
}

uint16_t get_bc(const Registers *registers) {
    return ((uint16_t)registers->b << 8) | registers->c;
}

uint16_t get_de(const Registers *registers) {
    return ((uint16_t)registers->d << 8) | registers->e;
}

uint16_t get_hl(const Registers *registers) {
    return ((uint16_t)registers->h << 8) | registers->l;
}

uint16_t get_sp(const Registers *registers) {
    return ((uint16_t)registers->s << 8) | registers->p;
}

#pragma endregion


#pragma region "setter"
static inline void set_af(Registers *registers, uint16_t val) {
    registers->a = (uint8_t)(val >> 8) & 0xFF;
    registers->f = (uint8_t)val & 0xF0; // Letzten 4 Bits sollen nicht geschrieben werden
}

static inline void set_bc(Registers *registers, uint16_t val) {
    registers->b = (uint8_t)(val >> 8) & 0xFF;
    registers->c = (uint8_t)val & 0xFF;
}

static inline void set_de(Registers *registers, uint16_t val) {
    registers->d = (uint8_t)(val >> 8) & 0xFF;
    registers->e = (uint8_t)val & 0xFF;
}

static inline void set_hl(Registers *registers, uint16_t val) {
    registers->h = (uint8_t)(val >> 8) & 0xFF;
    registers->l = (uint8_t)val & 0xFF;
}

static inline void set_sp(Registers *registers, uint16_t val) {
    registers->s = (uint8_t)(val >> 8) & 0xFF;
    registers->p = (uint8_t)val & 0xFF;
}

static inline void set_pc(CPU *cpu, uint16_t val) {
    cpu->registers.pc = val;
}
#pragma endregion



static inline uint8_t data_from_hl(CPU *cpu) {
    return cpu_read(cpu, get_hl(&cpu->registers));
}



/**
 * Load to the 8-bit register r, data from the 8-bit register r'
 */
void LD_R_R(uint8_t *rd, uint8_t rs) {
    *rd = rs;
}

/**
 * Load to the 8-bit register r, the immediate data n
 */
void LD_R_n(uint8_t *rd, uint8_t n) {
    *rd = n;
}

/**
 * LD r, (HL)
 * Load to the 8-bit register r, data from the absolute address specified by the 16-bit register HL.
 */
void LD_R_HL(CPU *cpu, uint8_t *r) {
    *r = data_from_hl(cpu);
}


/**
 * LD (HL), r
 *   Load from immediate data
 * Load to the absolute address specified by the 16-bit register HL, the immediate data n.
 */
void LD_HL_R(CPU *cpu, uint8_t r) {
    cpu_write(cpu, get_hl(&cpu->registers), r);
}

/**
 * LD (HL), n: Load from immediate data (indirect HL)
 * Load to the absolute address specified by the 16-bit register HL, the immediate data n.
 */
void LD_HL_n(CPU *cpu, uint8_t n) {
    cpu_write(cpu, get_hl(&cpu->registers), n);
}

/**
 * LD A, (BC)
 *  Load accumulator
 * Load to the 8-bit A register, data from the absolute address specified by the 16-bit register BC.
 */
void LD_A_BC(CPU *cpu) {
    uint16_t address = get_bc(&cpu->registers);
    cpu->registers.a = cpu_read(cpu, address);
}

/**
 * LD A, (DE)
 *  Load accumulator
 * Load to the 8-bit A register, data from the absolute address specified by the 16-bit register DE.
 */
void LD_A_DE(CPU *cpu) {
    uint16_t address = get_de(&cpu->registers);
    cpu->registers.a = cpu_read(cpu, address);
}

/**
 * LD (BC), A
 *  Load from accumulator
 * Load to the absolute address specified by the 16-bit register BC, data from the 8-bit A register.
 */
void LD_BC_A(CPU *cpu) {
    uint16_t address = get_bc(&cpu->registers);
    cpu_write(cpu, address, cpu->registers.a);
}


/**
 * LD (DE), A
 * Load to the absolute address specified by the 16-bit register DE, data from the 8-bit A register.
 *  Load from accumulator
 */
void LD_DE_A(CPU *cpu) {
    uint16_t address = get_de(&cpu->registers);
    cpu_write(cpu, address, cpu->registers.a);
}

/**
 * LD A, (nn): Load accumulator (direct)
 *  Load to the 8-bit A register, data from the absolute address specified by the 16-bit operand nn.
 */
void LD_A_nn(CPU *cpu, uint16_t nn) {
    uint8_t data = cpu_read(cpu, nn);
    cpu->registers.a = data;
}

/**
 * LD (nn), A: Load from accumulator (direct)
 * Load to the absolute address specified by the 16-bit operand nn, data from the 8-bit A register.
 */
void LD_nn_A(CPU *cpu, uint16_t nn) {
    cpu_write(cpu, nn, cpu->registers.a);
}

/**
 * LDH A, (C): Load accumulator (indirect 0xFF00+C)
 * 
 * Load to the 8-bit A register, data from the address specified by the 8-bit C register. The full
 * 16-bit absolute address is obtained by setting the most significant byte to 0xFF and the least
 * significant byte to the value of C, so the possible range is 0xFF00-0xFFFF.
 */
void LDH_A_C(CPU *cpu) {
    uint16_t address = 0xFF00 | cpu->registers.c;
    cpu->registers.a = cpu_read(cpu, address);
}

/**
 * LDH (C), A: Load from accumulator (indirect 0xFF00+C)
 * 
 * Load to the address specified by the 8-bit C register, data from the 8-bit A register. The full
 * 16-bit absolute address is obtained by setting the most significant byte to 0xFF and the least
 * significant byte to the value of C, so the possible range is 0xFF00-0xFFFF
 */
void LDH_C_A(CPU *cpu) {
    uint16_t address = 0xFF00 | cpu->registers.c;
    cpu_write(cpu, address, cpu->registers.a);
}

/**
 * LDH A, (n): Load accumulator (direct 0xFF00+n)
 * 
 * Load to the 8-bit A register, data from the address specified by the 8-bit immediate data n. The
 * full 16-bit absolute address is obtained by setting the most significant byte to 0xFF and the
 * least significant byte to the value of n, so the possible range is 0xFF00-0xFFFF.
 */
void LDH_A_n(CPU *cpu, uint8_t n) {
    uint16_t address = 0xFF00 | n;
    cpu->registers.a = cpu_read(cpu, address);
}

/**
 * LDH (n), A: Load from accumulator (direct 0xFF00+n)
 * 
 * Load to the address specified by the 8-bit immediate data n, data from the 8-bit A register. The
 * full 16-bit absolute address is obtained by setting the most significant byte to 0xFF and the
 * least significant byte to the value of n, so the possible range is 0xFF00-0xFFFF.
 */
void LDH_n_A(CPU *cpu, uint8_t n) {
    uint16_t address = 0xFF00 | n;
    cpu_write(cpu, address, cpu->registers.a);
}

/**
 * LD A, (HL-): Load accumulator (indirect HL, decrement)
 * 
 * Load to the 8-bit A register, data from the absolute address specified by the 16-bit register HL.
 * The value of HL is decremented after the memory read.
 */
void LD_A_HLn(CPU *cpu) {
    uint16_t address = get_hl(&cpu->registers);
    cpu->registers.a = cpu_read(cpu, address);
    set_hl(&cpu->registers, address-1);
}

/**
 * LD (HL-), A: Load from accumulator (indirect HL, decrement)
 * 
 * Load to the absolute address specified by the 16-bit register HL, data from the 8-bit A register.
 * The value of HL is decremented after the memory write.
 */
void LD_HLn_A(CPU *cpu) {
    uint16_t address = get_hl(&cpu->registers);
    cpu_write(cpu, address, cpu->registers.a);
    set_hl(&cpu->registers, address-1);
}


/**
 * LD A, (HL+): Load accumulator (indirect HL, increment)
 * 
 * Load to the 8-bit A register, data from the absolute address specified by the 16-bit register HL.
 * The value of HL is incremented after the memory read.
 */
void LD_A_HLp(CPU *cpu) {
    uint16_t address = get_hl(&cpu->registers);
    cpu->registers.a = cpu_read(cpu, address);
    set_hl(&cpu->registers, (address)+1);
}

/**
 * LD (HL+), A: Load from accumulator (indirect HL, increment)
 * 
 * Load to the absolute address specified by the 16-bit register HL, data from the 8-bit A register.
 * The value of HL is incremented after the memory write
 */
void LD_HLp_A(CPU *cpu) {
    uint16_t address = get_hl(&cpu->registers);
    cpu_write(cpu, address, cpu->registers.a);
    set_hl(&cpu->registers, (address)+1); 
}


// 16-bit load instructions

/**
 * LD rr, nn: Load 16-bit register / register pair
 * Load to the 16-bit register rr, the immediate 16-bit data nn.
 */
void LD_rr_nn(uint8_t *rh, uint8_t *rl, uint16_t nn) {
    *rh = (uint8_t)(nn >> 8);
    *rl = ((uint8_t)nn & 0xFF);
}

/**
 * LD (nn), SP: Load from stack pointer (direct)
 * Load to the absolute address specified by the 16-bit operand nn, data from the 16-bit SP register.
 */
void LD_nn_SP(CPU *cpu, uint16_t nn) {
    uint16_t data = get_sp(&cpu->registers);

    // LSB
    cpu_write(cpu, nn, (uint8_t)(data & 0xFF));
    // MSB
    cpu_write(cpu, nn + 1, (uint8_t)(data >> 8) & 0xFF);
}


/**
 * LD SP, HL: Load stack pointer from HL
    Load to the 16-bit SP register, data from the 16-bit HL register.
 */
void LD_SP_HL(CPU *cpu) {
    set_sp(&cpu->registers, get_hl(&cpu->registers));
    cpu_idle(cpu);
}

/**
 * PUSH rr: Push to stack
 * Push to the stack memory, data from the 16-bit register rr.
 */
void PUSH_rr(CPU *cpu, uint16_t rr) {    
    // SP -= 1
    uint16_t stackpointer = (get_sp(&cpu->registers))-1;
    set_sp(&cpu->registers, stackpointer);
    
    cpu_idle(cpu);

    // Write msb
    cpu_write(cpu, stackpointer, (uint8_t)(rr >> 8) & 0xFF);

    // SP -= 1
    stackpointer = (get_sp(&cpu->registers))-1;
    set_sp(&cpu->registers, stackpointer);

    // Write lsb
    cpu_write(cpu, stackpointer, (uint8_t)(rr) & 0xFF);

}

/**
 * POP rr: Pop from stack
 * 
 * Pops to the 16-bit register rr, data from the stack memory.
 * This instruction does not do calculations that affect flags, but POP AF completely replaces the
 * F register value, so all flags are changed based on the 8-bit data that is read from memory.
 * 
 * @param rl_mask Maske für Sonderfall bei AF, dass unteres nibble nicht verändert wird
*/
void POP_rr(CPU *cpu, uint8_t *rh, uint8_t *rl, uint8_t rl_mask) {
    uint16_t stackpointer = get_sp(&cpu->registers);
    *rh = cpu_read(cpu, stackpointer);
    
    // SP += 1
    stackpointer = (stackpointer)+1;
    set_sp(&cpu->registers, stackpointer);

    *rl = cpu_read(cpu, stackpointer) & rl_mask;
    // SP += 1
    stackpointer = (stackpointer)+1;
    set_sp(&cpu->registers, stackpointer);
}

/**
 * LD HL, SP+e: Load HL from adjusted stack pointer
 * Load to the HL register, 16-bit data calculated by adding the *signed* 8-bit operand e to the 16-bit value of the SP register.
 * 
 * TODO
 */
void LD_HL_SPe(CPU *cpu, int8_t e) {
    const uint16_t result = alu_add_sp_offset(&cpu->registers, get_sp(&cpu->registers), e);
    set_hl(&cpu->registers, result);
    cpu_idle(cpu);
}

/**
 * Adds to the 8-bit A register, the 8-bit register r, and stores the result back into the A register.
 */
void ADD_R(CPU *cpu, uint8_t r) {
    cpu->registers.a = alu_add(&cpu->registers, cpu->registers.a, r);
}

/**
 * Adds to the 8-bit A register, data from the absolute address specified by the 16-bit register HL, and stores the result back into the A register.
 */
void ADD_HL(CPU *cpu) {
    cpu->registers.a = alu_add(&cpu->registers, cpu->registers.a, data_from_hl(cpu));
}

/**
 * Adds to the 8-bit A register, the immediate data n, and stores the result back into the A register.
 */
void ADD_n(CPU *cpu, uint8_t n) {
    cpu->registers.a = alu_add(&cpu->registers, cpu->registers.a, n);
}


/**
 * Adds to the 8-bit A register, the carry flag and the 8-bit register r, and stores the result back into the A register.
 */
void ADC_R(CPU *cpu, uint8_t r) {
    cpu->registers.a = alu_adc(&cpu->registers, cpu->registers.a, r);
}

/**
 * Adds to the 8-bit A register, the carry flag and data from the absolute address specified by the
 * 16-bit register HL, and stores the result back into the A register.
 */
void ADC_HL(CPU *cpu) {
    cpu->registers.a = alu_adc(&cpu->registers, cpu->registers.a, data_from_hl(cpu));
}

/**
 * Adds to the 8-bit A register, the carry flag and the immediate data n, and stores the result back into the A register.
 */
void ADC_n(CPU *cpu, uint8_t n) {
    cpu->registers.a = alu_adc(&cpu->registers, cpu->registers.a, n);
}




/**
 * Subtracts from the 8-bit A register, the 8-bit register r, and stores the result back into the A register.
 */
void SUB_R(CPU *cpu, uint8_t r) {
    cpu->registers.a = alu_sub(&cpu->registers, cpu->registers.a, r);
}

/**
 * Subtracts from the 8-bit A register, data from the absolute address specified by the 16-bit register HL, and stores the result back into the A register.
 */
void SUB_HL(CPU *cpu) {
    cpu->registers.a = alu_sub(&cpu->registers, cpu->registers.a, data_from_hl(cpu));
}

/**
 * Subtracts from the 8-bit A register, the immediate data n, and stores the result back into the A register.
 */
void SUB_n(CPU *cpu, uint8_t n) {
    cpu->registers.a = alu_sub(&cpu->registers, cpu->registers.a, n);
}


/**
 * Subtracts from the 8-bit A register, the carry flag and the 8-bit register r, and stores the result back into the A register.
 */
void SBC_R(CPU *cpu, uint8_t r) {
    cpu->registers.a = alu_sbc(&cpu->registers, cpu->registers.a, r);
}

/**
 * Subtracts from the 8-bit A register, the carry flag and data from the absolute address specified
 * by the 16-bit register HL, and stores the result back into the A register.
 */
void SBC_HL(CPU *cpu) {
    cpu->registers.a = alu_sbc(&cpu->registers, cpu->registers.a, data_from_hl(cpu));
}

/**
 * Subtracts from the 8-bit A register, the carry flag and the immediate data n, and stores the result back into the A register
 */
void SBC_n(CPU *cpu, uint8_t r) {
    cpu->registers.a = alu_sbc(&cpu->registers, cpu->registers.a, r);
}




/**
 * Subtracts from the 8-bit A register, the 8-bit register r, and updates flags based on the result.
 * This instruction is basically identical to SUB r, but does not update the A register.
 */
void CP_R(CPU *cpu, uint8_t r) {
    alu_cp(&cpu->registers, cpu->registers.a, r);
}

/**
 * Subtracts from the 8-bit A register, data from the absolute address specified by the 16-bit register HL, and updates flags based on the result. 
 * This instruction is basically identical to SUB(HL), but does not update the A register.
 */
void CP_HL(CPU *cpu) {
    alu_cp(&cpu->registers, cpu->registers.a, data_from_hl(cpu));
}

/**
 * Subtracts from the 8-bit A register, the immediate data n, and updates flags based on the result.
 * This instruction is basically identical to SUB n, but does not update the A register
 */
void CP_n(CPU *cpu, uint8_t n) {
    alu_cp(&cpu->registers, cpu->registers.a, n);
}


/**
 * Increments data in the 8-bit register r.
 */
void INC_R(CPU *cpu, uint8_t *r) {
    *r = alu_inc(&cpu->registers, *r);
}

/**
 * Increments data at the absolute address specified by the 16-bit register HL.
 */
void INC_HL(CPU *cpu) {
    uint16_t address = get_hl(&cpu->registers);
    uint8_t data = cpu_read(cpu, address);
    cpu_write(cpu, address, alu_inc(&cpu->registers, data));
}

/**
 * Decrements data in the 8-bit register r.
 */
void DEC_R(CPU *cpu, uint8_t *r) {
    *r = alu_dec(&cpu->registers, *r);
}

/**
 * Decrements data at the absolute address specified by the 16-bit register HL.
 */
void DEC_HL(CPU *cpu) {
    uint16_t address = get_hl(&cpu->registers);
    uint8_t data = cpu_read(cpu, address);
    cpu_write(cpu, address, alu_dec(&cpu->registers, data));
}




/**
 * Performs a bitwise AND operation between the 8-bit A register and the 8-bit register r, and
    stores the result back into the A register
 */
void AND_R(CPU *cpu, uint8_t r) {
    cpu->registers.a = alu_and(&cpu->registers, cpu->registers.a, r);
}

/**
 * Performs a bitwise AND operation between the 8-bit A register and data from the absolute
 * address specified by the 16-bit register HL, and stores the result back into the A register.
 */
void AND_HL(CPU *cpu) {
    AND_R(cpu, data_from_hl(cpu));
}

/**
 * Performs a bitwise AND operation between the 8-bit A register and immediate data n, and stores the result back into the A register.
 */
void AND_n(CPU *cpu, uint8_t n) {
    AND_R(cpu, n);
}



/**
 * Performs a bitwise OR operation between the 8-bit A register and the 8-bit register r, and
    stores the result back into the A register
 */
void OR_R(CPU *cpu, uint8_t r) {
    cpu->registers.a = alu_or(&cpu->registers, cpu->registers.a, r);
}

/**
 * Performs a bitwise OR operation between the 8-bit A register and data from the absolute
 * address specified by the 16-bit register HL, and stores the result back into the A register.
 */
void OR_HL(CPU *cpu) {
    OR_R(cpu, data_from_hl(cpu));
}

/**
 * Performs a bitwise OR operation between the 8-bit A register and immediate data n, and stores the result back into the A register.
 */
void OR_n(CPU *cpu, uint8_t n) {
    OR_R(cpu, n);
}



/**
 * Performs a bitwise XOR operation between the 8-bit A register and the 8-bit register r, and
    stores the result back into the A register
 */
void XOR_R(CPU *cpu, uint8_t r) {
    cpu->registers.a = alu_xor(&cpu->registers, cpu->registers.a, r);
}

/**
 * Performs a bitwise XOR operation between the 8-bit A register and data from the absolute
 * address specified by the 16-bit register HL, and stores the result back into the A register.
 */
void XOR_HL(CPU *cpu) {
    XOR_R(cpu, data_from_hl(cpu));
}

/**
 * Performs a bitwise XOR operation between the 8-bit A register and immediate data n, and stores the result back into the A register.
 */
void XOR_n(CPU *cpu, uint8_t n) {
    XOR_R(cpu, n);
}


/**
 * Flips the carry flag, and clears the N and H flags.
 */
void CCF(CPU *cpu) {
    alu_ccf(&cpu->registers);
}

/**
 * Sets the carry flag, and clears the N and H flags.
 */
void SCF(CPU *cpu) {
    alu_scf(&cpu->registers);
}

/**
 * TODO: Implement DAA instruction
 */
void DAA(CPU *cpu) {
    cpu->registers.a = alu_daa(&cpu->registers, cpu->registers.a);
}

/**
 * Flips all the bits in the 8-bit A register, and sets the N and H flags.
 */
void CPL(CPU *cpu) {
    cpu->registers.a = alu_cpl(&cpu->registers, cpu->registers.a);
}


// 16-bit arithmetic instructions

/**
 * Increments data in the 16-bit register rr.
 */
void INC_rr(CPU *cpu, uint8_t *rh, uint8_t *rl) {
    const uint16_t result = alu_inc16((uint16_t)((*rh << 8)) | (uint16_t)*rl);
    *rh = (uint8_t)(result >> 8) & 0xFF;
    *rl = (uint8_t)(result) & 0xFF;
    cpu_idle(cpu);
}

/**
 * Decrements data in the 16-bit register rr.
 */
void DEC_rr(CPU *cpu, uint8_t *rh, uint8_t *rl) {
    const uint16_t result = alu_dec16((uint16_t)((*rh << 8)) | (uint16_t)*rl);
    *rh = (uint8_t)((result >> 8) & 0xFF);
    *rl = (uint8_t)(result & 0xFF);
    cpu_idle(cpu);
}

/**
 * Adds to the 16-bit HL register pair, the 16-bit register rr, and stores the result back into the HL register pair.
 */
void ADD_HL_rr(CPU *cpu, uint16_t rr) {
    set_hl(&cpu->registers, alu_add16(&cpu->registers, get_hl(&cpu->registers), rr));
    cpu_idle(cpu);
}

/**
 * Loads to the 16-bit SP register, 16-bit data calculated by adding the signed 8-bit operand e to the 16-bit value of the SP register.
 */
void ADD_SP_e(CPU *cpu, int8_t e) {
    const uint16_t result = alu_add_sp_offset(&cpu->registers, get_sp(&cpu->registers), e);
    set_sp(&cpu->registers, result);
    cpu_idle(cpu);
    cpu_idle(cpu);
}



/**
 * Rotates the 8-bit A register value left in a circular manner (carry flag is updated but not used).
 * 
    Every bit is shifted to the left (e.g. bit 1 value is copied from bit 0). Bit 7 is copied both to bit
    0 and the carry flag. Note that unlike the related RLC r instruction, RLCA always sets the zero
    flag to 0 without looking at the resulting value of the calculation.
 */
void RLCA(CPU *cpu) {
    alu_rlca(&cpu->registers);
}

/**
 * Rotates the 8-bit A register value right in a circular manner (carry flag is updated but not used).
 * 
    Every bit is shifted to the right (e.g. bit 1 value is copied to bit 0). Bit 0 is copied both to bit 7
    and the carry flag. Note that unlike the related RRC r instruction, RRCA always sets the zero
    flag to 0 without looking at the resulting value of the calculation.
 */
void RRCA(CPU *cpu) {
    alu_rrca(&cpu->registers);
}

/**
 * Rotates the 8-bit A register value left through the carry flag.
 * 
    Every bit is shifted to the left (e.g. bit 1 value is copied from bit 0). The carry flag is copied to bit
    0, and bit 7 is copied to the carry flag. Note that unlike the related RL r instruction, RLA always
    sets the zero flag to 0 without looking at the resulting value of the calculation.
 */
void RLA(CPU *cpu) {
    alu_rla(&cpu->registers);
}


/**
 * Rotates the 8-bit A register value right through the carry flag.
 * 
    Every bit is shifted to the right (e.g. bit 1 value is copied to bit 0). The carry flag is copied to bit
    7, and bit 0 is copied to the carry flag. Note that unlike the related RR r instruction, RRA always
    sets the zero flag to 0 without looking at the resulting value of the calculation.
 */
void RRA(CPU *cpu) {
    alu_rra(&cpu->registers);
}

/**
 * Rotates the 8-bit register r value left in a circular manner (carry flag is updated but not used).
 * 
    Every bit is shifted to the left (e.g. bit 1 value is copied from bit 0). Bit 7 is copied both to bit 0
    and the carry flag.
 */
void RLC_R(CPU *cpu, uint8_t *r) {
    *r = alu_rlc(&cpu->registers, *r);
}

/**
 * Rotates, the 8-bit data at the absolute address specified by the 16-bit register HL, left in a circular manner (carry flag is updated but not used).
 * 
    Every bit is shifted to the left (e.g. bit 1 value is copied from bit 0). Bit 7 is copied both to bit 0
    and the carry flag
 */
void RLC_HL(CPU *cpu) {
    uint16_t address = get_hl(&cpu->registers);
    uint8_t data = cpu_read(cpu, address);
    cpu_write(cpu, address, alu_rlc(&cpu->registers, data));
}

/**
 * Rotates the 8-bit register r value right in a circular manner (carry flag is updated but not used).
 * 
    Every bit is shifted to the right (e.g. bit 1 value is copied to bit 0). Bit 0 is copied both to bit 7
    and the carry flag.
 */
void RRC_R(CPU *cpu, uint8_t *r) {
    *r = alu_rrc(&cpu->registers, *r);
}

/**
 * Rotates, the 8-bit data at the absolute address specified by the 16-bit register HL, right in a circular manner (carry flag is updated but not used).
 +
 * Every bit is shifted to the right (e.g. bit 1 value is copied to bit 0). Bit 0 is copied both to bit 7
 * and the carry flag.
 */
void RRC_HL(CPU *cpu) {
    uint16_t address = get_hl(&cpu->registers);
    uint8_t data = cpu_read(cpu, address);
    cpu_write(cpu, address, alu_rrc(&cpu->registers, data));
}

/**
 * Rotates the 8-bit register r value left through the carry flag.
 * 
 * Every bit is shifted to the left (e.g. bit 1 value is copied from bit 0). The carry flag is copied to bit 0, and bit 7 is copied to the carry flag
 */
void RL_R(CPU *cpu, uint8_t *r) {
    *r = alu_rl(&cpu->registers, *r);
}

/**
 * Rotates, the 8-bit data at the absolute address specified by the 16-bit register HL, left through the carry flag.

     Every bit is shifted to the left (e.g. bit 1 value is copied from bit 0). The carry flag is copied to bit 0, and bit 7 is copied to the carry flag.
 */
void RL_HL(CPU *cpu) {
    uint16_t address = get_hl(&cpu->registers);
    uint8_t data = cpu_read(cpu, address);
    cpu_write(cpu, address, alu_rl(&cpu->registers, data));
}

/**
 * Rotates the 8-bit register r value right through the carry flag.
 * 
    Every bit is shifted to the right (e.g. bit 1 value is copied to bit 0). The carry flag is copied to bit
    7, and bit 0 is copied to the carry flag.
 */
void RR_R(CPU *cpu, uint8_t *r) {
    *r = alu_rr(&cpu->registers, *r);
}

/**
 * RR (HL): Rotate right (indirect HL)
 * 
 * Rotates, the 8-bit data at the absolute address specified by the 16-bit register HL, right through the carry flag.
 * Every bit is shifted to the right (e.g. bit 1 value is copied to bit 0). The carry flag is copied to bit 7, and bit 0 is copied to the carry flag
 */
void RR_HL(CPU *cpu) {
    uint16_t address = get_hl(&cpu->registers);
    uint8_t data = cpu_read(cpu, address);
    cpu_write(cpu, address, alu_rr(&cpu->registers, data));
}

/**
 * Shifts the 8-bit register r value left by one bit using an arithmetic shift. Bit 7 is shifted to the carry flag, and bit 0 is set to a fixed value of 0.
 */
void SLA_R(CPU *cpu, uint8_t *r) {
    *r = alu_sla(&cpu->registers, *r);
}

/**
 * Shifts, the 8-bit value at the address specified by the HL register, left by one bit using an arithmetic shift.
 * Bit 7 is shifted to the carry flag, and bit 0 is set to a fixed value of 0
 */
void SLA_HL(CPU *cpu) {
    uint16_t address = get_hl(&cpu->registers);
    uint8_t data = cpu_read(cpu, address);
    cpu_write(cpu, address, alu_sla(&cpu->registers, data));
}

/**
 * Shifts the 8-bit register r value right by one bit using an arithmetic shift.
 * Bit 7 retains its value, and bit 0 is shifted to the carry flag
*/
void SRA_R(CPU *cpu, uint8_t *r) {
    *r = alu_sra(&cpu->registers, *r);
}

/**
 * Shifts, the 8-bit value at the address specified by the HL register, right by one bit using an arithmetic shift.
 * Bit 7 retains its value, and bit 0 is shifted to the carry flag.
 */
void SRA_HL(CPU *cpu) {
    uint16_t address = get_hl(&cpu->registers);
    uint8_t data = cpu_read(cpu, address);
    cpu_write(cpu, address, alu_sra(&cpu->registers, data));
}

/**
 * Swaps the high and low 4-bit nibbles of the 8-bit register r.
 */
void SWAP_R(CPU *cpu, uint8_t *r) {
    *r = alu_swap(&cpu->registers, *r);
}

/**
 * Swaps the high and low 4-bit nibbles of the 8-bit data at the absolute address specified by the 16-bit register HL.
 */
void SWAP_HL(CPU *cpu) {
    uint16_t address = get_hl(&cpu->registers);
    uint8_t data = cpu_read(cpu, address);
    cpu_write(cpu, address, alu_swap(&cpu->registers, data));
}


/**
 * Shifts the 8-bit register r value right by one bit using a logical shift.
 * Bit 7 is set to a fixed value of 0, and bit 0 is shifted to the carry flag.
 */
void SRL_R(CPU *cpu, uint8_t *r) {
    *r = alu_srl(&cpu->registers, *r);
}

/**
 * Shifts, the 8-bit value at the address specified by the HL register, right by one bit using a logical shift.
 * 
 * Bit 7 is set to a fixed value of 0, and bit 0 is shifted to the carry flag.
 */
void SRL_HL(CPU *cpu) {
    uint16_t address = get_hl(&cpu->registers);
    uint8_t data = cpu_read(cpu, address);
    cpu_write(cpu, address, alu_srl(&cpu->registers, data));
}


/**
 * Tests the bit b of the 8-bit register r.
 * The zero flag is set to 1 if the chosen bit is 0, and 0 otherwise.
 */
void BIT_R(CPU *cpu, uint8_t b, uint8_t r) {
    alu_bit(&cpu->registers, b, r);
}

/**
 * Tests the bit b of the 8-bit data at the absolute address specified by the 16-bit register HL.
 * The zero flag is set to 1 if the chosen bit is 0, and 0 otherwise
 */
void BIT_HL(CPU *cpu, uint8_t b) {
    alu_bit(&cpu->registers, b, data_from_hl(cpu)); 
}

/**
 * Resets the bit b of the 8-bit register r to 0.
 */
void RES_R(uint8_t b, uint8_t *r) {
    *r = alu_res(b, *r);
}

/**
 * Resets the bit b of the 8-bit data at the absolute address specified by the 16-bit register HL, to 0.
 */
void RES_HL(CPU *cpu, uint8_t b) {
    uint16_t address = get_hl(&cpu->registers);
    uint8_t data = cpu_read(cpu, address);
    cpu_write(cpu, address, alu_res(b, data));
}

/** 
 * Sets the bit b of the 8-bit register r to 1
*/
void SET_R(uint8_t b, uint8_t *r) {
    *r = alu_set(b, *r);
}

/**
 * Sets the bit b of the 8-bit data at the absolute address specified by the 16-bit register HL, to 1.
 */
void SET_HL(CPU *cpu, uint8_t b) {
    uint16_t address = get_hl(&cpu->registers);
    uint8_t data = cpu_read(cpu, address);
    cpu_write(cpu, address, alu_set(b, data));
}


// TODO: Register setzen ist auch ein cycle.
/**
 * JP nn: Jump
 * Unconditional jump to the absolute address specified by the 16-bit immediate operand nn.
 * 
 * JP cc, nn wird als opcode behandelt
 */
void JP_nn(CPU *cpu, uint16_t nn) {
    JP_cc_nn(cpu, 2, nn);
}

/**
 * JP cc, nn: Jump (conditional)
 * Conditional jump to the absolute address specified by the 16-bit operand nn, depending on the condition cc.
 * Note that the operand (absolute address) is read even when the condition is false!
 */
void JP_cc_nn(CPU *cpu, uint8_t cc, uint16_t nn) {
    if (!cc) return;

    set_pc(cpu, nn);
    cpu_idle(cpu);
}

/**
 * JP HL: Jump to HL
 * Unconditional jump to the absolute address specified by the 16-bit register HL.
 */
void JP_HL(CPU *cpu) {
    set_pc(cpu, get_hl(&cpu->registers));
}


/**
 * JR e: Relative jump
 * Unconditional jump to the relative address specified by the *signed* 8-bit operand e.
 */
void JR_e(CPU *cpu, int8_t e) {
    JR_cc_e(cpu, 2, e);
}

/**
 * JR cc, e: Relative jump (conditional)
 * 
 * Conditional jump to the relative address specified by the signed 8-bit operand e, depending on the condition cc.
 * Note that the operand (relative address offset) is read even when the condition is false!
 */
void JR_cc_e(CPU *cpu, uint8_t cc, int8_t e) {
    if (!cc) return;
    
    cpu->registers.pc += (uint16_t)e;
    cpu_idle(cpu);
}



/**
 * 
 */
void CALL_nn(CPU *cpu, uint16_t nn) {
    CALL_cc_nn(cpu, 2, nn);
}

/**
 * CALL cc, nn: Call function (conditional)
 * 
 * Conditional function call to the absolute address specified by the 16-bit operand nn, depending on the condition cc.
 * Note that the operand (absolute address) is read even when the condition is false!
 */
void CALL_cc_nn(CPU *cpu, uint8_t cc, uint16_t nn) {
    if (cc) {
        PUSH_rr(cpu, cpu->registers.pc);
        set_pc(cpu, nn);
    }
}

/**
 * RET cc: Return from function (conditional)
 * Conditional return from a function, depending on the condition cc.
 */
void RET_cc(CPU *cpu, uint8_t cc) {
    // Falls nicht inconditional jump war
    if (cc != 2) cpu_idle(cpu);

    if (!cc)
        return;

    uint16_t sp = get_sp(&cpu->registers);
    const uint8_t lsb = cpu_read(cpu, sp);
    set_sp(&cpu->registers, ++sp);
    
    const uint8_t msb = cpu_read(cpu, sp);
    set_sp(&cpu->registers, ++sp);
    set_pc(cpu, ((uint16_t)msb << 8) | lsb);
    cpu_idle(cpu);
}

/**
 * RET: Return from function
 * Unconditional return from a function.
 */
void RET(CPU *cpu) {
    RET_cc(cpu, 2);
}

/**
 * RETI: Return from interrupt handler
 * Unconditional return from a function. Also enables interrupts by setting IME=1
 */
void RETI(CPU *cpu) {
    RET(cpu);
    cpu->ime = 1;
}

/**
 * RST n: Restart / Call function (implied)
 * Unconditional function call to the absolute fixed address defined by the opcode.
 * 
 * Addresse muss einf zu unit16_t gewandelt werden und mit 00er gepaddet werden
 */
void RST(CPU *cpu, uint16_t address) {
    PUSH_rr(cpu, cpu->registers.pc);
    set_pc(cpu, address);
}

void HALT(CPU *cpu) {
    cpu->halt = 1;
}

void STOP(CPU *cpu) {
    cpu->stop = 1;
    ++cpu->registers.pc;
}

void DI(CPU *cpu) {
    cpu->ime = 0;
    cpu->ime_scheduled = 0;
}

void EI(CPU *cpu) {
    cpu->ime_scheduled = 1;
}

void NOP() {
}