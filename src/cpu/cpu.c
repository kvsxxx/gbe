#include "cpu.h"
#include "instructions.h"

#include <stdio.h>
#include <stdarg.h>
#include <string.h>

#define ARRAY_SIZE(arr) (sizeof(arr) / sizeof(arr[0]))

void cpu_init(CPU *cpu, Bus *bus) {
    memset(cpu, 0, sizeof(CPU));
    cpu->bus = bus;
}

void cpu_cycle(CPU *cpu) {
    ++(cpu->cycles);
}

void cpu_raise(CPU *cpu, const char *format, ...) {
    va_list args;
    va_start(args, format);
    vprintf(format, args);
    va_end(args);

    cpu->halt = 1;
}

uint8_t cpu_read(CPU *cpu, uint16_t address) {
    cpu_cycle(cpu);
    return bus_read(cpu->bus, address);
}

void cpu_write(CPU *cpu, uint16_t address, uint8_t data) {
    cpu_cycle(cpu);
    bus_write(cpu->bus, address, data);
}

void cpu_idle(CPU *cpu) {
    cpu_cycle(cpu);
}



uint8_t cpu_fetch_byte(CPU *cpu) {
    return cpu_read(cpu, cpu->registers.pc++);
}

uint16_t cpu_fetch_word(CPU *cpu) {
    uint8_t low = cpu_fetch_byte(cpu);
    uint8_t high = cpu_fetch_byte(cpu);

    return ((uint16_t)high << 8) | low;
}


uint8_t* get_register_by_index(CPU *cpu, uint8_t index) {
    uint8_t *regs[] = {&cpu->registers.b, &cpu->registers.c, &cpu->registers.d, &cpu->registers.e, &cpu->registers.h, &cpu->registers.l, NULL, &cpu->registers.a};
    return regs[index];
}


typedef struct {
    uint8_t *rh;
    uint8_t *rl;
    uint8_t rl_mask;
} RegisterPair;

/**
 * Holt ein register pair per index.
 * @param sp_af Ob bei case 3 SP oder AF zurückgegeben werden soll. `0 = sp`; `1` = af
 */
RegisterPair get_registers_by_index(CPU *cpu, uint8_t index, uint8_t sp_af) {
    switch (index) {
        case 0:
            return (RegisterPair){&cpu->registers.b, &cpu->registers.c, 0xFF};
        case 1:
            return (RegisterPair){&cpu->registers.d, &cpu->registers.e, 0xFF};
        case 2:
            return (RegisterPair){&cpu->registers.h, &cpu->registers.l, 0xFF};
        // SP
        case 3: {
            if (sp_af == 0) 
                return (RegisterPair){&cpu->registers.s, &cpu->registers.p, 0xFF};
            else 
                return (RegisterPair){&cpu->registers.a, &cpu->registers.f, 0xF0};
        }
        default: return (RegisterPair){NULL, NULL, 0x00};
    }
}


void cpu_exec_cb(CPU *cpu, uint8_t opcode) {
    uint8_t group = opcode >> 6;
    uint8_t op = (opcode >> 3) & 7;
    uint8_t target = opcode & 7;

    uint8_t *r = get_register_by_index(cpu, target);
    switch (group) {
        case 0: {
            switch (op) {
                case 0:
                    if (r == NULL) RLC_HL(cpu);
                    else RLC_R(cpu, r);
                break;
                case 1: 
                    if (r == NULL) RRC_HL(cpu);
                    else RRC_R(cpu, r);
                break;
                case 2:
                    if (r == NULL) RL_HL(cpu);
                    else RL_R(cpu, r);
                break;
                case 3:
                    if (r == NULL) RR_HL(cpu);
                    else RR_R(cpu, r);
                break;
                case 4:
                    if (r == NULL) SLA_HL(cpu);
                    else SLA_R(cpu, r);
                break;
                case 5:
                    if (r == NULL) SRA_HL(cpu);
                    else SRA_R(cpu, r);
                break;
                case 6:
                    if (r == NULL) SWAP_HL(cpu);
                    else SWAP_R(cpu, r);
                break;
                case 7:
                    if (r == NULL) SRL_HL(cpu);
                    else SRL_R(cpu, r);
                break;
            }
            break;
        }
        // BIT op, target
        case 1: 
            if (r == NULL) BIT_HL(cpu, op);
            else BIT_R(cpu, op, *r);
            break;
        // RES op, target
        case 2:
            if (r == NULL) RES_HL(cpu, op);
            else RES_R(op, r);
            break;
        // SET op, target
        case 3:
            if (r == NULL) SET_HL(cpu, op);
            else SET_R(op, r);
            break;
    }
}

void cpu_exec(CPU *cpu, uint8_t opcode) {
    uint8_t x = (opcode >> 6) & 0x3;
    uint8_t y = (opcode >> 3) & 0x7;
    uint8_t z = opcode & 0x7;

    // OPcode handling
    switch (x) {
        case 0: {
            switch(z) {
                case 0: {
                    switch (y) {
                        case 0: NOP(); break;
                        case 1: LD_nn_SP(cpu, cpu_fetch_word(cpu)); break;
                        case 2: STOP(cpu); break;
                        case 3: JR_e(cpu, (int8_t)cpu_fetch_byte(cpu)); break;
                        // JR NZ, e
                        case 4: JR_cc_e(cpu, !get_flag(&(cpu->registers), FLAG_Z), (int8_t)cpu_fetch_byte(cpu)); break;
                        // JR Z, e
                        case 5: JR_cc_e(cpu, get_flag(&(cpu->registers), FLAG_Z), (int8_t)cpu_fetch_byte(cpu)); break;
                        // JR NC, e
                        case 6: JR_cc_e(cpu, !get_flag(&(cpu->registers), FLAG_C), (int8_t)cpu_fetch_byte(cpu)); break;
                        // JR C, e
                        case 7: JR_cc_e(cpu, get_flag(&(cpu->registers), FLAG_C), (int8_t)cpu_fetch_byte(cpu)); break;
                    }
                    break;
                }
                // LD RR, nn | ADD HL, rr
                case 1: {
                    // LD RR, nn
                    if (y % 2 == 0) {
                        RegisterPair rp = get_registers_by_index(cpu, (uint8_t)(y / 2), 0);
                        LD_rr_nn(rp.rh, rp.rl, cpu_fetch_word(cpu));
                    }
                    // ADD HL, rr
                    else {
                        RegisterPair rp = get_registers_by_index(cpu, (uint8_t)((y - 1) / 2), 0);
                        ADD_HL_rr(cpu, (uint16_t)(*(rp.rh) << 8) | *(rp.rl));
                    }
                    break;
                }
                // LD (RR), A | LD A, (RR)
                case 2: {
                    switch (y) {
                        case 0: LD_BC_A(cpu); break;
                        case 1: LD_A_BC(cpu); break;
                        case 2: LD_DE_A(cpu); break;
                        case 3: LD_A_DE(cpu); break;
                        case 4: LD_HLp_A(cpu); break;
                        case 5: LD_A_HLp(cpu); break;
                        case 6: LD_HLn_A(cpu); break;
                        case 7: LD_A_HLn(cpu); break;
                    }
                    break;
                }
                // INC16 | DEC16
                case 3: {
                    // INC
                    if (y % 2 == 0) {
                        RegisterPair rp = get_registers_by_index(cpu, (uint8_t)(y / 2), 0);
                        if (rp.rh == NULL) {
                            cpu_raise(cpu, "INC auf NULL rr");
                            return;
                        }

                        INC_rr(cpu, rp.rh, rp.rl);
                    }
                    // DEC
                    else {
                        RegisterPair rp = get_registers_by_index(cpu, (uint8_t)((y - 1) / 2), 0);
                        if (rp.rh == NULL) {
                            cpu_raise(cpu, "DEC auf NULL rr");
                            return;
                        }

                        DEC_rr(cpu, rp.rh, rp.rl);
                    }
                    
                    break;
                }
                // Inc commands
                case 4: {
                    uint8_t *reg = get_register_by_index(cpu, y);
                    if (reg == NULL)
                        INC_HL(cpu);
                    else
                        INC_R(cpu, reg);
                    break;
                }
                // Dec commands
                case 5: {
                    uint8_t *reg = get_register_by_index(cpu, y);
                    if (reg == NULL)
                        DEC_HL(cpu);
                    else
                        DEC_R(cpu, reg);
                    break;
                }
                // 8-bit LD R, n
                case 6: {
                    uint8_t n = cpu_fetch_byte(cpu);
                    uint8_t *reg = get_register_by_index(cpu, y);

                    if (reg == NULL)
                        cpu_write(cpu, get_hl(&cpu->registers), n);
                    else
                        LD_R_n(reg, n);
                    break;
                }
                // RLCA | RLA | DAA | SCF | RRCA | RRA | CPL | SCF | CCF
                case 7: {
                    switch (y) {
                        case 0: RLCA(cpu); break;
                        case 1: RRCA(cpu); break;
                        case 2: RLA(cpu); break;
                        case 3: RRA(cpu); break;
                        case 4: DAA(cpu); break;
                        case 5: CPL(cpu); break;
                        case 6: SCF(cpu); break;
                        case 7: CCF(cpu); break;
                    }
                    break;
                }
                default: {
                    cpu_raise(cpu, "Noch nicht implementiert (x=%#x, y=%#x, z=%#x)\n", x, y, z);
                    break;
                }
            }
            break;
        }
        // LD R, R Befehle
        case 1: {
            uint8_t *reg_y = get_register_by_index(cpu, y);
            uint8_t *reg_z = get_register_by_index(cpu, z);

            // Besonderer Fall
            if (reg_y == NULL && reg_z == NULL)
                HALT(cpu);
            else if (reg_y == NULL)
                LD_HL_R(cpu, *reg_z);
            else if (reg_z == NULL)
                LD_R_HL(cpu, reg_y);
            else
                LD_R_R(reg_y, *reg_z);
            break;
        }
        
        // ARITHMETIK
        case 2: {
            uint8_t *r = get_register_by_index(cpu, z);
            switch (y) {
                // ADD
                case 0: {
                    if (r == NULL) ADD_HL(cpu);
                    else ADD_R(cpu, *r);
                    break;
                }
                // ADC
                case 1: {
                    if (r == NULL) ADC_HL(cpu);
                    else ADC_R(cpu, *r);
                    break;
                }
                // SUB
                case 2: {
                    if (r == NULL) SUB_HL(cpu);
                    else SUB_R(cpu, *r);
                    break;
                }
                // SBC
                case 3: {
                    if (r == NULL) SBC_HL(cpu);
                    else SBC_R(cpu, *r);
                    break;
                }
                // AND
                case 4: {
                    if (r == NULL) AND_HL(cpu);
                    else AND_R(cpu, *r);
                    break;
                }
                // XOR
                case 5: {
                    if (r == NULL) XOR_HL(cpu);
                    else XOR_R(cpu, *r);
                    break;
                }
                // OR
                case 6: {
                    if (r == NULL) OR_HL(cpu);
                    else OR_R(cpu, *r);
                    break;
                }
                // CP
                case 7: {
                    if (r == NULL) CP_HL(cpu);
                    else CP_R(cpu, *r);
                    break;
                }
            }
            break;
        }
        
        case 3: {
            switch (z) {
                // RET_NZ | RET_Z | RET_NC | RET_C | ADD SP, LD HL, SP + e
                case 0: {
                    switch (y) {
                        // RET NZ
                        case 0: RET_cc(cpu, !get_flag(&(cpu->registers), FLAG_Z)); break;
                        // RET Z
                        case 1: RET_cc(cpu, get_flag(&(cpu->registers), FLAG_Z)); break;
                        // RET NC
                        case 2: RET_cc(cpu, !get_flag(&(cpu->registers), FLAG_C)); break;
                        // RET C
                        case 3: RET_cc(cpu, get_flag(&(cpu->registers), FLAG_C)); break;
                        case 4: LDH_n_A(cpu, cpu_fetch_byte(cpu)); break;
                        case 5: ADD_SP_e(cpu, (int8_t)cpu_fetch_byte(cpu)); break;
                        case 6: LDH_A_n(cpu, cpu_fetch_byte(cpu)); break;
                        case 7: LD_HL_SPe(cpu, (int8_t)cpu_fetch_byte(cpu)); break;
                    }
                    break;
                }
                // POP rr | RET | RETI | JP HL | LD SP, HL
                case 1: {
                    // POP rr
                    if (y % 2 == 0) {
                        RegisterPair rp = get_registers_by_index(cpu, (uint8_t)(y / 2), 1);
                        POP_rr(cpu, rp.rh, rp.rl, rp.rl_mask);
                    }
                    // RET | RETI | JP HL | LD SP, HL
                    else {
                        switch ((uint8_t)((y - 1) / 2)) {
                            case 0: RET(cpu); break;
                            case 1: RETI(cpu); break;
                            case 2: JP_HL(cpu); break;
                            case 3: LD_SP_HL(cpu); break;
                        }
                    }
                    break;
                }
                // JP NZ, nn | JP NC, nn | LDH (C), A | LDH A, (C) | JP Z, nn | JP C, nn | LD (nn), A | LD A, (nn)
                case 2: {
                    switch (y) {
                        // JP NZ, nn
                        case 0: JP_cc_nn(cpu, !get_flag(&(cpu->registers), FLAG_Z), cpu_fetch_word(cpu)); break;
                        case 1: JP_cc_nn(cpu, get_flag(&(cpu->registers), FLAG_Z), cpu_fetch_word(cpu)); break;
                        case 2: JP_cc_nn(cpu, !get_flag(&(cpu->registers), FLAG_C), cpu_fetch_word(cpu)); break;
                        case 3: JP_cc_nn(cpu, get_flag(&(cpu->registers), FLAG_C), cpu_fetch_word(cpu)); break;
                        case 4: LDH_C_A(cpu); break;
                        case 5: LD_nn_A(cpu, cpu_fetch_word(cpu)); break;
                        case 6: LDH_A_C(cpu); break;
                        case 7: LD_A_nn(cpu, cpu_fetch_word(cpu)); break;
                    }
                    break;
                }
                // JP nn | CB op | DI | EI
                case 3: {
                    switch (y) {
                        case 0: JP_nn(cpu, cpu_fetch_word(cpu)); break;
                        case 1: cpu_exec_cb(cpu, cpu_fetch_byte(cpu)); break;
                        case 6: DI(cpu); break;
                        case 7: EI(cpu); break;
                    }
                    break;
                }
                // CALL NZ, nn | CALL NC, nn | CALL Z, nn | CALL C, nn
                case 4: {
                    switch (y) {
                        // CALL NZ, nn
                        case 0: CALL_cc_nn(cpu, !get_flag(&(cpu->registers), FLAG_Z), cpu_fetch_word(cpu)); break;
                        // CALL Z, nn
                        case 1: CALL_cc_nn(cpu, get_flag(&(cpu->registers), FLAG_Z), cpu_fetch_word(cpu)); break;
                        // CALL NC, nn
                        case 2: CALL_cc_nn(cpu, !get_flag(&(cpu->registers), FLAG_C), cpu_fetch_word(cpu)); break;
                        // CALL C, nn
                        case 3: CALL_cc_nn(cpu, get_flag(&(cpu->registers), FLAG_C), cpu_fetch_word(cpu)); break;
                    }
                    break;
                }
                // PUSH rr | CALL nn
                case 5: {
                    if (y % 2 == 0) {
                        RegisterPair rp = get_registers_by_index(cpu, (uint8_t)(y / 2), 1);
                        PUSH_rr(cpu, (uint16_t)(*(rp.rh) << 8 | *(rp.rl)));
                    } else if (y == 1)
                        CALL_nn(cpu, cpu_fetch_word(cpu));
                    break;
                }
                // [ce, de, ee, fe] gelbe Gruppe
                case 6: {
                    uint8_t n = cpu_fetch_byte(cpu);
                    switch (y) {
                        case 0: ADD_n(cpu, n); break;
                        case 1: ADC_n(cpu, n); break;
                        case 2: SUB_n(cpu, n); break;
                        case 3: SBC_n(cpu, n); break;
                        case 4: AND_n(cpu, n); break;
                        case 5: XOR_n(cpu, n); break;
                        case 6: OR_n(cpu, n); break;
                        case 7: CP_n(cpu, n); break;
                    }
                    break;
                }
                // RST orange Gruppe
                case 7: {
                    RST(cpu, y * 8);
                    break;
                }
            }
            break;
        }

        default:
            cpu_raise(cpu, "Unbekannter Opcode 0x%02X bei PC=0x%04X\n", (unsigned)opcode, (uint16_t)(cpu->registers.pc - 1));
            break;
    }
}


void cpu_execs(CPU *cpu, size_t steps) {
    for (size_t i = 0; i < steps; i++)
        cpu_step(cpu);
}

void cpu_step(CPU *cpu) {
    if (cpu->stop) return;
    if (cpu->halt) return;

    const uint8_t schedule_ime = cpu->ime_scheduled;
    uint8_t opcode = cpu_fetch_byte(cpu);
    cpu_exec(cpu, opcode);

    if (schedule_ime && cpu->ime_scheduled) {
        cpu->ime = 1;
        cpu->ime_scheduled = 0;
    }

}

void cpu_dump(const CPU *cpu) {
    printf("====================================================\n");
    printf("Registers:\n");
    printf("AF: 0x%04X [A: 0x%02X | F: 0x%02X]\n", get_af(&cpu->registers), cpu->registers.a, cpu->registers.f);
    printf("BC: 0x%04X [B: 0x%02X | C: 0x%02X]\n", get_bc(&cpu->registers), cpu->registers.b, cpu->registers.c);
    printf("DE: 0x%04X [D: 0x%02X | E: 0x%02X]\n", get_de(&cpu->registers), cpu->registers.d, cpu->registers.e);
    printf("HL: 0x%04X [H: 0x%02X | L: 0x%02X]\n", get_hl(&cpu->registers), cpu->registers.h, cpu->registers.l);
    printf("\n");

    printf("SP: 0x%04X | PC: 0x%04X\n", get_sp(&cpu->registers), cpu->registers.pc);
    printf("Flags: Z=%d, N=%d, H=%d, C=%d\n",
        !!(cpu->registers.f & FLAG_Z),
        !!(cpu->registers.f & FLAG_N),
        !!(cpu->registers.f & FLAG_H),
        !!(cpu->registers.f & FLAG_C)
    );
    printf("Halt: %d\n", cpu->halt);
    printf("========================================================\n");
}
