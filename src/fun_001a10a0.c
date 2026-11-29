#include "symbols.h"
extern void FUN_001009e8(void *, int, int, int, int, int);
extern void FUN_00100cd8(void *);
extern void FUN_00101150(int, int);

typedef union {
    __int128 q;
    struct { unsigned short a : 15; unsigned short hi : 1; } h;
    struct { unsigned char pad0; unsigned char p : 7; unsigned char b : 1; } b;
} B16a;
typedef struct { unsigned char p : 4; unsigned char b : 4; } B8n;
typedef struct { unsigned char a : 4; unsigned char b : 4; } B8l;
typedef struct { unsigned short a : 9; unsigned short b : 7; } B16c;
typedef struct { unsigned char a : 1; unsigned char b : 7; } B8a;

extern B16a g_9be4b0;
extern B8n g_9be4b7;
extern B8l g_9be4b8;
extern B16c g_9be4c0;
extern B16c g_9be4d0;
extern B8a g_9be530;

/* gfx_putDrawEnvNoZTest 0x1A10A0, 336 bytes */
/* desc: Builds and sends the per-frame draw environment with the Z test argument 0. */
void gfx_putDrawEnvNoZTest(int a)
{
    FUN_001009e8(&g_9be4c0, 0, 0x280, 0x1C0, 0, 0x30);
    g_9be530.a = 0;
    g_9be4b0.q = 0;
    g_9be4b0.h.a = 8;
    g_9be4b0.b.b = 1;
    g_9be4b7.b = 1;
    g_9be4b8.a = 14;
    if (a == 0) {
        g_9be4c0.a = 0x8C;
    }
    g_9be4d0.a = 0x118;
    FUN_0010cee0(0);
    FUN_00100cd8(&g_9be4b0);
    FUN_00101150(0, 0);
}
