#ifndef INSTRUCTIONS_H
#define INSTRUCTIONS_H
#include "cpu.h"
#include "registers.h"

uint16_t get_af(const Registers *registers);
uint16_t get_bc(const Registers *registers);
uint16_t get_de(const Registers *registers);
uint16_t get_hl(const Registers *registers);
uint16_t get_sp(const Registers *registers);

/* Load instructions */
void LD_R_R(uint8_t *rd, uint8_t rs);
void LD_R_n(uint8_t *rd, uint8_t n);
void LD_R_HL(CPU *cpu, uint8_t *r);
void LD_HL_R(CPU *cpu, uint8_t r);
void LD_HL_n(CPU *cpu, uint8_t n);
void LD_A_BC(CPU *cpu);
void LD_A_DE(CPU *cpu);
void LD_BC_A(CPU *cpu);
void LD_DE_A(CPU *cpu);
void LD_A_nn(CPU *cpu, uint16_t nn);
void LD_nn_A(CPU *cpu, uint16_t nn);
void LDH_A_C(CPU *cpu);
void LDH_C_A(CPU *cpu);
void LDH_A_n(CPU *cpu, uint8_t n);
void LDH_n_A(CPU *cpu, uint8_t n);
void LD_A_HLn(CPU *cpu);
void LD_HLn_A(CPU *cpu);
void LD_A_HLp(CPU *cpu);
void LD_HLp_A(CPU *cpu);
void LD_rr_nn(uint8_t *rh, uint8_t *rl, uint16_t nn);
void LD_nn_SP(CPU *cpu, uint16_t nn);
void LD_SP_HL(CPU *cpu);
void PUSH_rr(CPU *cpu, uint16_t rr);
void POP_rr(CPU *cpu, uint8_t *rh, uint8_t *rl, uint8_t rl_mask);
void LD_HL_SPe(CPU *cpu, int8_t e);

/* 8-bit arithmetic and logic */
void ADD_R(CPU *cpu, uint8_t r);
void ADD_HL(CPU *cpu);
void ADD_n(CPU *cpu, uint8_t n);
void ADC_R(CPU *cpu, uint8_t r);
void ADC_HL(CPU *cpu);
void ADC_n(CPU *cpu, uint8_t n);
void SUB_R(CPU *cpu, uint8_t r);
void SUB_HL(CPU *cpu);
void SUB_n(CPU *cpu, uint8_t n);
void SBC_R(CPU *cpu, uint8_t r);
void SBC_HL(CPU *cpu);
void SBC_n(CPU *cpu, uint8_t r);
void CP_R(CPU *cpu, uint8_t r);
void CP_HL(CPU *cpu);
void CP_n(CPU *cpu, uint8_t n);
void INC_R(CPU *cpu, uint8_t *r);
void INC_HL(CPU *cpu);
void DEC_R(CPU *cpu, uint8_t *r);
void DEC_HL(CPU *cpu);
void AND_R(CPU *cpu, uint8_t r);
void AND_HL(CPU *cpu);
void AND_n(CPU *cpu, uint8_t n);
void OR_R(CPU *cpu, uint8_t r);
void OR_HL(CPU *cpu);
void OR_n(CPU *cpu, uint8_t n);
void XOR_R(CPU *cpu, uint8_t r);
void XOR_HL(CPU *cpu);
void XOR_n(CPU *cpu, uint8_t n);
void CCF(CPU *cpu);
void SCF(CPU *cpu);
void DAA(CPU *cpu);
void CPL(CPU *cpu);

/* 16-bit arithmetic */
void INC_rr(CPU *cpu, uint8_t *rh, uint8_t *rl);
void DEC_rr(CPU *cpu, uint8_t *rh, uint8_t *rl);
void ADD_HL_rr(CPU *cpu, uint16_t rr);
void ADD_SP_e(CPU *cpu, int8_t e);

/* Rotation and shifts */
void RLCA(CPU *cpu);
void RRCA(CPU *cpu);
void RLA(CPU *cpu);
void RRA(CPU *cpu);
void RLC_R(CPU *cpu, uint8_t *r);
void RLC_HL(CPU *cpu);
void RRC_R(CPU *cpu, uint8_t *r);
void RRC_HL(CPU *cpu);
void RL_R(CPU *cpu, uint8_t *r);
void RL_HL(CPU *cpu);
void RR_R(CPU *cpu, uint8_t *r);
void RR_HL(CPU *cpu);
void SLA_R(CPU *cpu, uint8_t *r);
void SLA_HL(CPU *cpu);
void SRA_R(CPU *cpu, uint8_t *r);
void SRA_HL(CPU *cpu);
void SWAP_R(CPU *cpu, uint8_t *r);
void SWAP_HL(CPU *cpu);
void SRL_R(CPU *cpu, uint8_t *r);
void SRL_HL(CPU *cpu);
void BIT_R(CPU *cpu, uint8_t b, uint8_t r);
void BIT_HL(CPU *cpu, uint8_t b);
void RES_R(uint8_t b, uint8_t *r);
void RES_HL(CPU *cpu, uint8_t b);
void SET_R(uint8_t b, uint8_t *r);
void SET_HL(CPU *cpu, uint8_t b);

/* Control flow */
void JP_nn(CPU *cpu, uint16_t nn);
void JP_cc_nn(CPU *cpu, uint8_t cc, uint16_t nn);
void JP_HL(CPU *cpu);
void JR_e(CPU *cpu, int8_t e);
void JR_cc_e(CPU *cpu, uint8_t cc, int8_t e);
void CALL_nn(CPU *cpu, uint16_t nn);
void CALL_cc_nn(CPU *cpu, uint8_t cc, uint16_t nn);
void RET(CPU *cpu);
void RET_cc(CPU *cpu, uint8_t cc);
void RETI(CPU *cpu);
void RST(CPU *cpu, uint16_t address);
void HALT(CPU *cpu);
void STOP(CPU *cpu);
void DI(CPU *cpu);
void EI(CPU *cpu);
void NOP();

#endif