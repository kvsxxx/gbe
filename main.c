#include "src/gameboy.h"
#include <stdio.h>

int main() {
    Gameboy gameboy;
    CPU *cpu = &(gameboy.cpu);
    gameboy_init(&gameboy);
    gameboy_load_game(&gameboy, "tests/test.gb");

    
    // LD B, 15
    // LD A, 12
    cpu_execs(cpu, 1);
    cpu_dump(cpu);
}