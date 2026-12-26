#ifndef REGISTERS_H
#define REGISTERS_H

#include <stdint.h>

#define FLAG_Z (1 << 7)
#define FLAG_N (1 << 6)
#define FLAG_H (1 << 5)
#define FLAG_C (1 << 4)

typedef struct {
    uint8_t a;
    uint8_t b;
    uint8_t c;
    uint8_t d;
    uint8_t e;
    uint8_t f;
    uint8_t h;
    uint8_t l;
    
    uint8_t s;
    uint8_t p;

    uint16_t pc;
} Registers;


static inline uint8_t get_flag(Registers *registers, uint8_t flag) {
    return !!(registers->f & flag);
}

static inline void set_flag(Registers *registers, uint8_t flag, uint8_t value) {
    if (value) registers->f |= flag;
    else registers->f &= ~flag;
}


#endif