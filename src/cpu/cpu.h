#ifndef CPU_H
#define CPU_H

#include "registers.h"
#include "bus.h"

typedef struct {
    Registers registers;

    uint8_t ime;
    uint8_t ime_scheduled;
    uint8_t halt;
    uint8_t stop;

    Bus *bus;
    uint64_t cycles;
} CPU;


void cpu_init(CPU *cpu, Bus *bus);
void cpu_exec(CPU *cpu, uint8_t opcode);
void cpu_step(CPU *cpu);
void cpu_execs(CPU *cpu, size_t steps);
void cpu_dump(const CPU *cpu);

uint8_t cpu_read(CPU *cpu, uint16_t address);
void cpu_write(CPU *cpu, uint16_t address, uint8_t value);
void cpu_idle(CPU *cpu);


#endif