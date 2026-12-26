#include "gameboy.h"
#include <stdio.h>
#include <string.h>

void gameboy_init(Gameboy *gameboy) {
    memset(gameboy, 0, sizeof(*gameboy));
    cpu_init(&gameboy->cpu, &gameboy->bus);
}

void gameboy_load_game(Gameboy *gameboy, char* romPath) {
    FILE *rHandle = fopen(romPath, "rb");
    if (rHandle == NULL) {
        return;
    }

    if (fseek(rHandle, 0, SEEK_END) != 0) {
        printf("Fehler beim seeken");
        fclose(rHandle);
        return;
    }

    long fileSize = ftell(rHandle);
    if (fileSize == -1L) {
        fclose(rHandle);
        return;
    }

    const size_t romSize = (size_t)fileSize;
    if (romSize == 0) {
        printf("Rom ist leer!");
        fclose(rHandle);
        return;
    }
    
    if (fseek(rHandle, 0, SEEK_SET) != 0) {
        fclose(rHandle);
        return;
    }
    
    uint8_t *romData = malloc(romSize);
    printf("Romsize: %#zx\n", fileSize);

    const size_t r_fread = fread(romData, 1, romSize, rHandle);
    if (r_fread < romSize) {
        printf("Fehler beim readen %li", r_fread);
        fclose(rHandle);
        return;
    }
    
    fclose(rHandle);

    gameboy->bus.rom = romData;
    gameboy->bus.rom_size = romSize;
    bus_init_regions(&gameboy->bus);
}

void gameboy_start_game(Gameboy *gameboy) {
    cpu_step(&(gameboy->cpu));
}