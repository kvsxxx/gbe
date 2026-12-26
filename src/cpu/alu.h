#ifndef ALU_H
#define ALU_H
#include "registers.h"


#pragma region "8-bit arithmetic and logical instructions"
uint8_t alu_add(Registers *registers, uint8_t a, uint8_t b);
uint16_t alu_add16(Registers *registesr, uint16_t aa, uint16_t bb);
uint16_t alu_add_sp_offset(Registers *registers, uint16_t sp, int8_t e);
uint8_t alu_adc(Registers *registers, uint8_t a, uint8_t b);
uint8_t alu_sub(Registers *registers, uint8_t a, uint8_t b);
uint8_t alu_sbc(Registers *registers, uint8_t a, uint8_t b);
void alu_cp(Registers *registers, uint8_t a, uint8_t b);
uint8_t alu_inc(Registers *registers, uint8_t a);
uint16_t alu_inc16(uint16_t aa);
uint8_t alu_dec(Registers *registers, uint8_t a);
uint16_t alu_dec16(uint16_t aa);
uint8_t alu_and(Registers *registers, uint8_t a, uint8_t b);
uint8_t alu_or(Registers *registers, uint8_t a, uint8_t b);
uint8_t alu_xor(Registers *registers, uint8_t a, uint8_t b);
void alu_ccf(Registers *registers);
void alu_scf(Registers *registers);
uint8_t alu_daa(Registers *registers, uint8_t a);
uint8_t alu_cpl(Registers *registers, uint8_t a);
#pragma endregion

#pragma region "Rotate, shift and bit operations instructions"
void alu_rlca(Registers *registers);
void alu_rrca(Registers *registers);
void alu_rla(Registers *registers);
void alu_rra(Registers *registers);
uint8_t alu_rlc(Registers *registers, uint8_t a);
uint8_t alu_rrc(Registers *registers, uint8_t a);
uint8_t alu_rl(Registers *registers, uint8_t a);
uint8_t alu_rr(Registers *registers, uint8_t a);

uint8_t alu_sla(Registers *registers, uint8_t a);
uint8_t alu_sra(Registers *registers, uint8_t a);
uint8_t alu_swap(Registers *registers, uint8_t a);
uint8_t alu_srl(Registers *registers, uint8_t a);

void alu_bit(Registers *registers, uint8_t b, uint8_t a);
uint8_t alu_res(uint8_t b, uint8_t a);
uint8_t alu_set(uint8_t b, uint8_t a);
#pragma endregion

#endif // ALU_H