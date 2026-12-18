/* Platform layer, M0 (headless): the EE hardware registers the game touches (include/ee_hw.h) and the disc image handle.
   Later milestones add SDL3 window, input, audio and pacing here (docs/PORT-DESIGN.md sections 2 and 3). */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "ps2rt.h"

static FILE *iso;
static struct timespec t0;

void port_platform_init(const char *path)
{
    if (!(iso = fopen(path, "rb"))) { fprintf(stderr, "port: cannot open the disc image %s\n", path); exit(2); }
    clock_gettime(CLOCK_MONOTONIC, &t0);
}

/* Timer 0 counts BUSCLK/256 (576 kHz) in 16 bits (sys_main sets T0_MODE = 0x83). M0: the wall clock; a statcheck build will
   make it a function of the frame number (docs/PORT-DESIGN.md section 3). */
static unsigned int timer0(void)
{
    struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t);
    unsigned long long ns = (unsigned long long)(t.tv_sec - t0.tv_sec) * 1000000000ull + (unsigned long long)(t.tv_nsec - t0.tv_nsec);
    return (unsigned int)(ns * 576 / 1000000) & 0xFFFF;
}

unsigned int ee_hw_read32(unsigned int addr)
{
    switch (addr) {
    case 0x10000000: return timer0();            /* T0_COUNT */
    case 0x10000010: return 0x83;                /* T0_MODE as sys_main sets it */
    case 0x1000A000: return 0;                   /* D2_CHCR: STR clear, the GIF DMA has finished (the DMA walker runs it at once) */
    }
    port_log("TRAP: read of unemulated EE register 0x%08X", addr);
    exit(3);
}

void ee_hw_write32(unsigned int addr, unsigned int v)
{
    switch (addr) {
    case 0x10000000: case 0x10000010: return;    /* Timer 0 setup: the counter is derived */
    case 0x1000A000: return;                     /* D2_CHCR: a start goes through the SDK's DMA send */
    }
    port_log("TRAP: write of 0x%X to unemulated EE register 0x%08X", v, addr);
    exit(3);
}
