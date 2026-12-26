#include "bus.h"
#define IN_RANGE(number, start, stop) ((start) <= (number)) && ((number) <= (stop))

static uint8_t *bus_lookup_region(Bus *bus, uint16_t address) {
    for (size_t i = 0; i < bus->region_count; i++) {
        MemRegion region = bus->regions[i];
        if (region.data != NULL && IN_RANGE(address, region.start, region.end)) {
            return &region.data[address - region.start];
        }
    }
    return NULL;
}

uint8_t io_read(Bus *bus, uint16_t address) {
    return 0xFF;
}
void io_write(Bus *bus, uint16_t address, uint8_t data) {
    return;
}




void bus_init_regions(Bus *bus) {
    bus->region_count = 0;
    
    const size_t romLastIndex = bus->rom_size - 1;
    // Bank 0
    bus->regions[bus->region_count++] = (MemRegion){0x0000, (romLastIndex < 0x3FFF ? (uint16_t)romLastIndex : 0x3FFF), bus->rom};
    // Switchable Region [Bank 1]
    bus->regions[bus->region_count++] = (MemRegion){0x4000, 0x7FFF, bus->rom_size >= 0x8000 ? bus->rom + 0x4000 : NULL};
    bus->regions[bus->region_count++] = (MemRegion){0x8000, 0x9FFF, bus->vram};
    bus->regions[bus->region_count++] = (MemRegion){0xA000, 0xBFFF, bus->eram};
    bus->regions[bus->region_count++] = (MemRegion){0xC000, 0xDFFF, bus->wram};
    bus->regions[bus->region_count++] = (MemRegion){0xE000, 0xFDFF, bus->wram };
    bus->regions[bus->region_count++] = (MemRegion){0xFE00, 0xFE9F, bus->oam};
    bus->regions[bus->region_count++] = (MemRegion){0xFF80, 0xFFFE, bus->hram};
}

void bus_switch_bank(Bus *bus, uint8_t bank_index) {
    const size_t offset = (size_t)(0x4000 * bank_index);
    if (bus->rom == NULL || offset >= bus->rom_size) 
        bus->regions[1].data = NULL;
    else
        bus->regions[1].data = bus->rom + offset;
}

uint8_t bus_read(Bus *bus, uint16_t address) {
    // Für interrupt enable
    if (address == 0xFFFF)
        return bus->ie;
    // IO Register
    if (IN_RANGE(address, 0xFF00, 0xFF7F))
        return io_read(bus, address);
    
    const uint8_t *memptr = bus_lookup_region(bus, address);
    if (memptr == NULL) return 0xFF;
    return *memptr;
}

void bus_write(Bus *bus, uint16_t address, uint8_t value) {
    // mem write auf ROM verbieten
    if (address <= 0x7FFF) return;

    // Interrupt enable
    if (address == 0xFFFF) {
        bus->ie = value;
        return;
    }

    if (IN_RANGE(address, 0xFF00, 0xFF7F)) {
        io_write(bus, address, value);
        return;
    }
    

    uint8_t *memptr = bus_lookup_region(bus, address);
    if (memptr == NULL) return;

    *memptr = value;
}