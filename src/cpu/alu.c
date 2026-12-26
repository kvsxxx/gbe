/**
 * https://gekkio.fi/files/gb-docs/gbctr.pdf
 */

#include "alu.h"

#define iszero(n) !(n & 0xFF)


/**
 * Flag setzen
 * @param registers Pointer auf die Registerstruktur
 * @param result Ergebnis der Operation (Für Z-Flag)
 * @param negative Negativ-Flag
 * @param half_carry Halb-Carry-Flag
 * @param carry Carry-Flag
 */
static inline void alu_set_flags(Registers *registers, uint8_t result, uint8_t negative, uint8_t half_carry, uint8_t carry) {
    set_flag(registers, FLAG_Z, iszero(result));
    set_flag(registers, FLAG_N, negative);
    set_flag(registers, FLAG_H, half_carry);
    set_flag(registers, FLAG_C, carry);
}


#pragma region "6.4 8-bit arithmetic and logical instructions"


#pragma region "ADD"
/**
 * Helper function to add two 8-bit numbers mit carry-in, berechnet carry-out and half-carry-out.
 * 
 * Muss bei SUB negiert werden.
 */
static inline uint8_t _add(uint8_t a, uint8_t b, uint8_t cin, uint8_t *carry_out, uint8_t *half_carry_out) {
    uint8_t result = 0;
    uint8_t carry = cin;
    for (uint8_t i = 0; i < 8; ++i) {
        uint8_t bit_a = (a >> i) & 1;
        uint8_t bit_b = (b >> i) & 1;

        uint8_t sum = (bit_a ^ bit_b ^ carry);
        result |= sum << i;
        carry = (bit_a & bit_b) | (carry & (bit_a ^ bit_b));

        if (i == 3 && half_carry_out != 0) *half_carry_out = carry;
    }
    if (carry_out != 0)
        *carry_out = carry;
    return result;
}

static inline uint16_t _add16(uint16_t aa, uint16_t bb, uint8_t cin, uint8_t *carry_out, uint8_t *half_carry_out) {
    uint8_t carry_from_low = 0;

    uint8_t rl = _add((uint8_t)aa & 0xFF, (uint8_t)bb & 0xFF, cin, &carry_from_low, half_carry_out);
    uint8_t rh = _add((uint8_t)aa >> 8, (uint8_t)bb >> 8, carry_from_low, carry_out, half_carry_out);

    return ((uint16_t)rh << 8) | rl;
}

uint16_t alu_add_sp_offset(Registers *registers, uint16_t sp, int8_t e)
{
    uint8_t e8 = (uint8_t)e;

    set_flag(registers, FLAG_Z, 0);
    set_flag(registers, FLAG_N, 0);
    set_flag(registers, FLAG_H, ((sp & 0x0F) + (e8 & 0x0F)) > 0x0F);
    set_flag(registers, FLAG_C, ((sp & 0xFF) + e8) > 0xFF);

    return (uint16_t)(sp + (int16_t)e);
}

/**
 * Adds to the 8-bit a register, the 8-bit register r, and returns the result
 */
uint8_t alu_add(Registers *registers, uint8_t a, uint8_t b) {
    uint8_t carry_out = 0;
    uint8_t half_carry_out = 0;
    const uint8_t result = _add(a, b, 0, &carry_out, &half_carry_out);

    alu_set_flags(registers, result, 0, half_carry_out, carry_out);
    return result;
}

uint16_t alu_add16(Registers *registers, uint16_t aa, uint16_t bb) {
    uint8_t carry = 0;
    uint8_t halfcarry = 0;

    uint16_t result = _add16(aa, bb, 0, &carry, &halfcarry);

    set_flag(registers, FLAG_N, 0);
    set_flag(registers, FLAG_H, halfcarry);
    set_flag(registers, FLAG_C, carry);
    return result;
}

/**
 * Adds to the 8-bit A register, the carry flag and the 8-bit register r, and stores the result back into the A register.
 */
uint8_t alu_adc(Registers *registers, uint8_t a, uint8_t b) {
    uint8_t carry_out = 0;
    uint8_t half_carry_out = 0;
    const uint8_t result = _add(a, b, get_flag(registers, FLAG_C), &carry_out, &half_carry_out);

    alu_set_flags(registers, result, 0, half_carry_out, carry_out);
    return result;
}

#pragma endregion


#pragma region "SUB"
/**
 * Subtracts from the 8-bit A register, the 8-bit register r, and stores the result back into the A register.
 */
uint8_t alu_sub(Registers *registers, uint8_t a, uint8_t b) {
    const uint8_t komplement = (0xFF ^ b);
    uint8_t half_carry_out = 0;
    uint8_t carry_out = 0;

    const uint8_t result = _add(a, komplement, 1, &carry_out, &half_carry_out);

    alu_set_flags(registers, result, 1, !half_carry_out, !carry_out);
    return result;
}

/**
 * Subtracts from the 8-bit A register, the carry flag and the 8-bit register r, and stores the result back into the A register.
 */
uint8_t alu_sbc(Registers *registers, uint8_t a, uint8_t b) {
    uint8_t half_carry_out = 0;
    uint8_t carry_out = 0;
    
    const uint8_t komplement = (0xFF ^ b);
    const uint8_t cin = !get_flag(registers, FLAG_C);

    const uint8_t result = _add(a, komplement, cin, &carry_out, &half_carry_out);

    alu_set_flags(registers, result, 1, !half_carry_out, !carry_out);
    return result;
}


#pragma endregion

/**
 * Subtracts from the 8-bit A register, the 8-bit register r, and updates flags based on the result.
 * This instruction is basically identical to SUB r, but does not update the A register.
 */
void alu_cp(Registers *registers, uint8_t a, uint8_t b) {
    (void)alu_sub(registers, a, b);
}

/**
 * 
 */
uint8_t alu_inc(Registers *registers, uint8_t a) {
    uint8_t co = 0;
    uint8_t hco = 0;
    const uint8_t result = _add(a, 1, 0, &co, &hco);

    set_flag(registers, FLAG_Z, iszero(result));
    set_flag(registers, FLAG_N, 0);
    set_flag(registers, FLAG_H, hco);

    return result;
}

uint16_t alu_inc16(uint16_t aa) {
    return _add16(aa, 1, 0, 0, 0);
}


uint8_t alu_dec(Registers *registers, uint8_t a) {
    uint8_t co = 0;
    uint8_t hco = 0;
    const uint8_t result = _add(a, 0xFE, 1, &co, &hco);

    set_flag(registers, FLAG_Z, iszero(result));
    set_flag(registers, FLAG_N, 1);
    set_flag(registers, FLAG_H, !hco);

    return result;
}

uint16_t alu_dec16(uint16_t aa) {
    return _add16(aa, 0xFFFE, 1, 0, 0);
}

uint8_t alu_and(Registers *registers, uint8_t a, uint8_t b) {
    const uint8_t result = a & b;

    alu_set_flags(registers, result, 0, 1, 0);
    return result;
}

uint8_t alu_or(Registers *registers, uint8_t a, uint8_t b) {
    const uint8_t result = a | b;

    alu_set_flags(registers, result, 0, 0, 0);
    return result;
}

uint8_t alu_xor(Registers *registers, uint8_t a, uint8_t b) {
    const uint8_t result = a ^ b;

    alu_set_flags(registers, result, 0, 0, 0);
    return result;
}

/**
 * Flips the carry flag, and clears the N and H flags
 */
void alu_ccf(Registers *registers) {
    const uint8_t carry = get_flag(registers, FLAG_C);
    set_flag(registers, FLAG_N, 0);
    set_flag(registers, FLAG_H, 0);
    set_flag(registers, FLAG_C, !carry);
}

void alu_scf(Registers *registers) {
    set_flag(registers, FLAG_N, 0);
    set_flag(registers, FLAG_H, 0);
    set_flag(registers, FLAG_C, 1);
}

/**
 * Decimal Adjust Accumulator korrigiert A nach BCD Rechnung
 */
uint8_t alu_daa(Registers *registers, uint8_t a) {
    const uint8_t negative = get_flag(registers, FLAG_N);
    const uint8_t half_carry = get_flag(registers, FLAG_H);
    uint8_t carry = get_flag(registers, FLAG_C);
    uint8_t correction = 0;

    if (!negative) {
        if (half_carry || (a & 0x0F) > 9)
            correction |= 0x06;
        if (carry || a > 0x99) {
            correction |= 0x60;
            carry = 1;
        }
        a += correction;
    } else {
        if (half_carry)
            correction |= 0x06;
        if (carry)
            correction |= 0x60;
        a -= correction;
    }

    set_flag(registers, FLAG_Z, iszero(a));
    set_flag(registers, FLAG_H, 0);
    set_flag(registers, FLAG_C, carry);

    return a;
}

/**
 * Flips all the bits in the 8-bit a register, and sets the N and H flags.
 */
uint8_t alu_cpl(Registers *registers, uint8_t a) {
    const uint8_t result = ~a;

    set_flag(registers, FLAG_N, 1);
    set_flag(registers, FLAG_H, 1);

    return result;
}

static uint8_t _alu_rlc(Registers *registers, uint8_t a, uint8_t rlca_set_zero) {
    const uint8_t carry = a >> 7;
    const uint8_t result = (a << 1 | carry);

    set_flag(registers, FLAG_Z, rlca_set_zero ? 0 : iszero(result));
    set_flag(registers, FLAG_N, 0);
    set_flag(registers, FLAG_H, 0);
    set_flag(registers, FLAG_C, carry);

    return result;
}

/**
 * Rotates the 8-bit register r value left in a circular manner (carry flag is updated but not used).
 * 
 * Every bit is shifted to the left (e.g. bit 1 value is copied from bit 0). Bit 7 is copied both to bit 0
 * and the carry flag.
 */
uint8_t alu_rlc(Registers *registers, uint8_t a) {
    return _alu_rlc(registers, a, 0);
}

/**
 * Rotates the 8-bit A register value left in a circular manner (carry flag is updated but not used).
 * 
 * Every bit is shifted to the left (e.g. bit 1 value is copied from bit 0). Bit 7 is copied both to bit 
 * 0 and the carry flag. Note that unlike the related RLC r instruction, RLCA always sets the zero
 * flag to 0 without looking at the resulting value of the calculation.
 */
void alu_rlca(Registers *registers) {
    registers->a = _alu_rlc(registers, registers->a, 1);
}

static uint8_t _alu_rl(Registers *registers, uint8_t a, uint8_t rla_set_zero) {
    const uint8_t new_carry = a >> 7;
    const uint8_t old_carry = get_flag(registers, FLAG_C);

    const uint8_t result = (a << 1 | old_carry);
    
    set_flag(registers, FLAG_Z, rla_set_zero ? 0 : iszero(result));
    set_flag(registers, FLAG_N, 0);
    set_flag(registers, FLAG_H, 0);
    set_flag(registers, FLAG_C, new_carry);
    return result;
}
uint8_t alu_rl(Registers *registers, uint8_t a) {
    return _alu_rl(registers, a, 0);
}
/**
 * Rotates the 8-bit A register value left through the carry flag.
 * 
 * Every bit is shifted to the left (e.g. bit 1 value is copied from bit 0). The carry flag is copied to bit
 * 0, and bit 7 is copied to the carry flag. Note that unlike the related RL r instruction, RLA always
 * sets the zero flag to 0 without looking at the resulting value of the calculation.
 */
void alu_rla(Registers *registers) {
    registers->a = _alu_rl(registers, registers->a, 1);
}


static uint8_t _alu_rrc(Registers *registers, uint8_t a, uint8_t rrca_set_zero) {
    const uint8_t carry = a & 1;
    const uint8_t result = (a >> 1 | carry << 7);

    set_flag(registers, FLAG_Z, rrca_set_zero ? 0 : iszero(result));
    set_flag(registers, FLAG_N, 0);
    set_flag(registers, FLAG_H, 0);
    set_flag(registers, FLAG_C, carry);
    return result;
}
/**
 * Rotates the 8-bit register r value right in a circular manner (carry flag is updated but not used).
 * 
 * Every bit is shifted to the right (e.g. bit 1 value is copied to bit 0). Bit 0 is copied both to bit 7
 * and the carry flag
 */
uint8_t alu_rrc(Registers *registers, uint8_t a) {
    return _alu_rrc(registers, a, 0);
}
/**
 * Rotates the 8-bit A register value right in a circular manner (carry flag is updated but not used).
 * 
 * Every bit is shifted to the right (e.g. bit 1 value is copied to bit 0). Bit 0 is copied both to bit 7
 * and the carry flag. Note that unlike the related RRC r instruction, RRCA always sets the zero
 * flag to 0 without looking at the resulting value of the calculation.
 */
void alu_rrca(Registers *registers) {
    registers->a = _alu_rrc(registers, registers->a, 1);
}


static uint8_t _alu_rr(Registers *registers, uint8_t a, uint8_t rra_set_zero) {
    const uint8_t new_carry = a & 1;
    const uint8_t old_carry = get_flag(registers, FLAG_C);

    const uint8_t result = (a >> 1 | old_carry << 7);
    
    set_flag(registers, FLAG_Z, rra_set_zero ? 0 : iszero(result));
    set_flag(registers, FLAG_N, 0);
    set_flag(registers, FLAG_H, 0);
    set_flag(registers, FLAG_C, new_carry);
    return result;
}

/**
 * Rotates the 8-bit register r value right through the carry flag.
 * 
 * Every bit is shifted to the right (e.g. bit 1 value is copied to bit 0). The carry flag is copied to bit
 * 7, and bit 0 is copied to the carry flag.
 */
uint8_t alu_rr(Registers *registers, uint8_t a) {
    return _alu_rr(registers, a, 0);
}
/**
 * Rotates the 8-bit A register value right through the carry flag.
 * 
 * Every bit is shifted to the right (e.g. bit 1 value is copied to bit 0). The carry flag is copied to bit
 * 7, and bit 0 is copied to the carry flag. Note that unlike the related RR r instruction, RRA always
 * sets the zero flag to 0 without looking at the resulting value of the calculation.
 */
void alu_rra(Registers *registers) {
    registers->a = _alu_rr(registers, registers->a, 1);
}

/**
 * Shifts the 8-bit register r value left by one bit using an arithmetic shift.
 * Bit 7 is shifted to the carry flag, and bit 0 is set to a fixed value of 0.
 */
uint8_t alu_sla(Registers *registers, uint8_t a) {
    const uint8_t carry = a >> 7;
    const uint8_t result = a << 1;

    alu_set_flags(registers, result, 0, 0, carry);
    return result;
}


/**
 * Shifts the 8-bit register r value right by one bit using an arithmetic shift.
 * Bit 7 retains its value, and bit 0 is shifted to the carry flag.
 */
uint8_t alu_sra(Registers *registers, uint8_t a) {
    const uint8_t carry = a & 1;
    const uint8_t sign = (a >> 7) << 7;
    const uint8_t result = a >> 1 | sign;
    
    alu_set_flags(registers, result, 0, 0, carry);
    return result;
}
/** 
 * Shifts the 8-bit register r value right by one bit using a logical shift.
 * Bit 7 is set to a fixed value of 0, and bit 0 is shifted to the carry flag.
**/
uint8_t alu_srl(Registers *registers, uint8_t a) {
    const uint8_t carry = a & 1;
    const uint8_t result = a >> 1;
    
    alu_set_flags(registers, result, 0, 0, carry);
    return result;
}

/**
 * Swaps the high and low 4-bit nibbles of the 8-bit register r.
 */
uint8_t alu_swap(Registers *registers, uint8_t a) {
    const uint8_t high = a >> 4 & 0xF;
    const uint8_t low = a & 0xF;
    const uint8_t result = (low << 4) | high;

    alu_set_flags(registers, result, 0, 0, 0);
    return result;
}


/**
 * Tests the bit b of the 8-bit register r.
 * The zero flag is set to 1 if the chosen bit is 0, and 0 otherwise.
 */
void alu_bit(Registers *registers, uint8_t b, uint8_t a) {
    set_flag(registers, FLAG_Z, iszero(a >> b & 1));
    set_flag(registers, FLAG_N, 0);
    set_flag(registers, FLAG_H, 1);
}

/**
 * Resets the bit b of the 8-bit register r to 0
 */
uint8_t alu_res(uint8_t b, uint8_t a) {
    return a & (0xFF ^ (1 << b));
}

/**
 * Sets the bit b of the 8-bit register r to 1.
 */
uint8_t alu_set(uint8_t b, uint8_t a) {
    return a | (1 << b);
}