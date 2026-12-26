#ifndef BUS_H
#define BUS_H
#include <stdlib.h>
#include <stdint.h>

typedef struct {
    uint16_t start;
    uint16_t end;
    uint8_t *data;
} MemRegion;

typedef struct {
    uint16_t div_counter;
    uint8_t tima;
    uint8_t tma;
    uint8_t tac;
} Timer;

typedef struct {
    /** 
     * Pointer zum uint8_t  Rom Inhalt 
    */
    uint8_t *rom;
    /**
     * Wie groß der ROM ist
     */
    size_t rom_size;

    /**
     * Eigener Videospeicher für Tiles und Tilemaps.
     */
    uint8_t vram[0x2000];
    /**
     * Externes RAM im Modul (0xA000–0xBFFF, oft 8 KB): Liegt ebenfalls auf dem Modul (und kann bei vielen Spielen per Bank geschaltet werden).
     */
    uint8_t eram[0x2000];
    /**
     * Interner Arbeitsspeicher der Konsole
     */
    uint8_t wram[0x2000];
    /**
     * Sprite-Attributtabelle für die PPU.
     */
    uint8_t oam[0xA0];
    /**
     * I/O-Register (0xFF00–0xFF7F): Hardware-Register für Joypad, Serial, Timer, PPU, Audio usw. – hier hängen echte Schaltungen dahinter, kein bloßes Array-Element.
     */
    uint8_t io[0x80];
    /**
     * HRAM (0xFF80–0xFFFE, 127 Bytes): Schneller interner High-RAM.
     */
    uint8_t hram[0x7F];

    /**
     * Interrupt enable
     */
    uint8_t ie;

    uint8_t if_flag;
    Timer timer;

    MemRegion regions[8];
    size_t region_count;
} Bus;

void bus_init_regions(Bus *bus);
uint8_t bus_read(Bus *bus, uint16_t address);
void bus_write(Bus *bus, uint16_t address, uint8_t data);

#endif