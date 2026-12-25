#include "symbols.h"

struct S3486 { char pad[0x58]; int u58; int u5c; int u60; };
extern struct S3486 g_1dedddc0;
extern int g_1ddeab0;
extern unsigned char g_9e94f0;
extern void FUN_002099d0();
void FUN_0034d730(void);

/* FUN_0034d6c0 0x34D6C0, 104 bytes: stores three values from the reply, clamping one to 1..99 (as net_playerInfoReply) */
void FUN_0034d6c0(void) {
    int *p = (int *)&g_1dedddc0 + 0x58 / 4 - 0x58 / 4;
    int x, w, v;
    v = p[0x60 / 4];
    w = p[0x5c / 4];
    x = p[0x58 / 4];
    g_1ddeab0 = w;
    g_9e94f8 = v;
    g_9e94f0 = x;
    if ((unsigned char)v <= 0) { v = 1; g_9e94f8 = 1; }
    if ((unsigned char)v >= 100) { v = 99; g_9e94f8 = 99; }
    FUN_002099d0(FUN_0034d730, v, x, w);
}
