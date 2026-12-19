/* IOP / SIF / kernel pieces on the host (docs/PORT-DESIGN.md section 1: no-ops reporting success; network and HDD absent,
   section 12 answers 6 and 7). Names are inferred from call sites, strings and the SDK's API shapes; config/port_libnames.tsv
   records each with its evidence. */
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include "ps2rt.h"

/* scePrintf (kernel printf; its own formatter: digits table '0123456789abcdef'): debug output to the log */
void FUN_0010f948(const char *fmt, ...)
{
    char b[1024]; va_list v; va_start(v, fmt); vsnprintf(b, sizeof b, fmt, v); va_end(v);
    size_t l = strlen(b); while (l && b[l - 1] == '\n') b[--l] = 0;
    port_log("game (kprintf): %s", b);
}

void FUN_001103a8(int mode) { (void)mode; }                 /* sceSifInitRpc */
int FUN_00116518(const char *img) { port_log("IOP reboot with %s", img); return 1; }   /* sceSifRebootIop ("rom0:UDNL ") */
int FUN_001164c8(void) { return 1; }                        /* sceSifSyncIop: the reboot has finished */
void FUN_00115778(void) {}                                  /* sceSifInitIopHeap */
void FUN_00111f08(void) {}                                  /* sceFsReset */
void FUN_00115098(void) {}                                  /* sceSifLoadFileReset (binds the loadfile RPC) */

/* sceSifLoadModule(path, arglen, args) -> module id > 0, or < 0. The adapter-side modules fail as on a PS2 with no network
   adapter: DEV9 (so no power-off thread), ATAD (no HDD: g_9e97b0 stays 0), the SMAP/PPP drivers. */
int FUN_00115fe8(const char *path, int arglen, const char *args)
{
    static int next_id = 30;
    static const char *absent[] = {"DEV9.IRX", "ATAD.IRX", "ENT_SMAP.IRX", "ENT_PPP.IRX", 0};
    for (int i = 0; absent[i]; i++)
        if (strstr(path, absent[i])) { port_log("IOP module %s: absent (no network adapter / HDD)", path); return -200; }
    port_log("IOP module %s%s%.*s: loaded", path, arglen ? " " : "", arglen, args ? args : "");
    return next_id++;
}

/* (0x1A7F60, called by sys_initIop until it returns >= 0): binds the SIF RPC client at 0x1BF3240 to IOP server 0x80001101 once
   (0x1A7EB8: sceSifBindRpc, retried until the server answers; flag 0x36E14C), then clears the 784-byte buffer at 0x1BF3280.
   The client block gets the bound values of the PCSX2 main-menu snapshot (build/mipsdiff/base.bin): buff 0xB7960 and server
   0xB8960 are IOP addresses (masked in the boot-state comparison), sema -1. */
int FUN_001a7f60(void)
{
    volatile unsigned int *cd = (volatile unsigned int *)0x1BF3240;
    volatile unsigned char *buf = (volatile unsigned char *)0x1BF3280;
    int i;
    if (!*(volatile int *)0x36E14C) {
        cd[2] = 0xFFFFFFFFu; cd[5] = 0xB7960; cd[9] = 0xB8960;
        *(volatile int *)0x36E14C = 1;
    }
    for (i = 0; i < 784; i++) buf[i] = 0;
    return 0;
}
