#ifndef GAMEBOY_H
#define GAMEBOY_H
#include "cpu/cpu.h"
#include "memory/bus.h"

typedef struct {
    CPU cpu;
    Bus bus;
} Gameboy;


void gameboy_init(Gameboy *gameboy);
void gameboy_load_game(Gameboy *gameboy, char *romPath);
void gameboy_start_game(Gameboy *gameboy);

#endif