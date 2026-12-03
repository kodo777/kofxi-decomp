#include "symbols.h"
extern void FUN_00100230(int, int, int, int);
extern void FUN_00100dc0(void *, int, int, int, int, int, int);
extern void FUN_00102000(void *f);
extern int FUN_001024e0(int);
extern void FUN_0011ca10(int *);
extern void *FUN_001265f8(int n);
extern void FUN_00128ee0(int);
extern void FUN_001a21d0(void);
extern void FUN_001a77f0(void);
extern void FUN_001a7b70(void);
extern void FUN_001a7d60(int);
extern void FUN_001b1d28(void);
extern void FUN_001b3670(int a);
extern void FUN_001b48c8(int a, int b);
extern void FUN_001b8198(void *p);
extern void FUN_001b8298(void *p);
extern void FUN_002fd060(void);
extern void FUN_00311a40(void);
extern void FUN_0031e820(void);
extern void FUN_00343980(void);
typedef struct {
    void *vt;
    int a;
    int b[3];
} ObjA;
typedef struct {
    void *vt;
    int cnt;
    void *buf;
    int size;
} ObjB;
typedef struct { unsigned short x : 9; unsigned short y : 7; } Bf9;
extern Bf9 g_9be6c8, g_9be6f0, g_9be700, g_9be7f0;
extern char g_9be690[];
extern long long g_9be790, g_9be880;
extern int g_9be470, g_9be490, g_9be498, g_frameB, g_9bda28, g_9bda70, g_9be688;
extern char s_3df380[], s_3df3b8[], s_3df3c8[], s_3df3d8[], s_3df3e0[], s_3df3e8[], s_3df3f0[];
extern void FUN_001284a8();
extern int FUN_00129e28();
extern void FUN_001a5908(int);
extern void pool_resetSlots9eb900(void);
extern void snd_init(void);
extern int FUN_001010b8(int);
extern void FUN_0010cee0(int);
extern void FUN_00101150(int, int);
extern int FUN_00101058(void *, int);
extern void gfx_putDrawEnvZTest(short);
extern void gfx_putDrawEnvNoZTest(short);

/* file_initFileSystem 0x1A1550, 176 bytes */
/* desc: Boot-time setup called by sys_main that passes the "data" directory and "zdx\0flistht.dir" file list to library routines,
 * then installs the vsync callback. */
void file_initFileSystem(void)
{
    ObjA a;
    ObjB b;

    FUN_001272d8(&a, 0, 20);
    a.a = 0;
    a.vt = "data";
    FUN_001b8198(&a);
    FUN_001272d8(&b, 0, 16);
    b.cnt = 32;
    b.vt = "zdx\\0flistht.dir";
    b.size = (b.cnt + 1) * 2 + 16;
    b.buf = FUN_001265f8(b.size);
    FUN_001b8298(&b);
    FUN_001b3670(0);
    FUN_00102000(sys_vsyncExitCallback);
    FUN_001b48c8(2, 14);
    FUN_001b1d28();
}
/* sys_main 0x1A1600, 1200 bytes */
/* desc: program entry: parses the arguments, initialises hardware and subsystems and runs the main frame loop */
void sys_main(int argc, char **argv)
{
    int sp[2];
    int i;

    FUN_001284a8(s_3df3b8);
    sys_initBootDrawEnv();
    FUN_0011ca10(sp);
    FUN_00128ee0(sp[0] / 256);
    FUN_001a5908(2);
    *(volatile int *)0x10000010 = 0x83;
    *(volatile int *)0x10000000 = 0;
    FUN_001284a8(s_3df3c8);
    for (i = 0; i < argc; i++)
        FUN_001284a8(s_3df3d8, i, *(int *)(argv + i));
    g_9be470 = 0;
    if (argc > 1) {
        if (FUN_00129e28(argv[1], s_3df3e0) == 0)
            g_9be470 = 1;
        if (FUN_00129e28(argv[1], s_3df3e8) == 0)
            g_9be470 = 2;
    }
    sys_initLibs();
    sys_initIop();
    g_9be688 = FUN_001024e0(2);
    FUN_00100230(0, 1, 2, 0);
    FUN_00100dc0(g_9be690, 0, 640, 448, 1, 48, 1);
    g_9be6c8.x = 0x8C;
    g_9be6f0.x = 0x8C;
    g_9be700.x = 0x118;
    g_9be7f0.x = 0x118;
    g_9be790 = 0x3f80000080000000LL;
    g_9be880 = 0x3f80000080000000LL;
    pool_resetSlots9eb900();
    FUN_001a77f0();
    pad_initAll();
    g_frameB = 0;
    file_initFileSystem();
    snd_init();
    while (FUN_001010b8(0) == 0)
        ;
    if (g_9be470 != 0) {
        if (FUN_00129e28(argv[2], s_3df3f0) == 0)
            gfx_setProgressiveMode();
    } else if (sys_pollProgressiveCombo() != 0) {
        do {
            FUN_001010b8(0);
            FUN_0010cee0(0);
            FUN_00101150(0, 0);
        } while (sys_pollProgressiveCombo() != 0);
    }
    FUN_001a7b70();
    sys_initGame();
    g_9bda28 = sys_getTimeMicros();
    g_frameB = 0;
    net_initState();
    FUN_00203c50();
    FUN_002fd060();
    FUN_00311a40();
    file_resetPackSlots();
    while (FUN_001010b8(0) == 0)
        ;
    for (;;) {
        do {
            FUN_001a21d0();
            FUN_00343980();
        } while (sys_checkSoftReset() != 0);
        g_9bda70 += 1;
        g_9bda28 = sys_getTimeMicros();
        sys_updateFrame();
        if (g_9be498 != 0) {
            do {
                FUN_001010b8(0);
                FUN_001a21d0();
            } while (--g_9be498 != 0);
        }
        FUN_001010b8(0);
        gfx_updateScreenOffset();
        FUN_0010cee0(0);
        FUN_0010cee0(0);
        FUN_00101150(0, 0);
        if (FUN_00101058(g_9be690, g_frameB) != 0)
            FUN_001284a8(s_3df380);
        FUN_00101150(0, 0);
        FUN_0031e820();
        gfx_putDrawEnvZTest(g_frameB & 1);
        stage_drawFrame();
        gfx_putDrawEnvNoZTest(g_frameB & 1);
        gfx_flushDrawQueue();
        gfx_flushPrintQueue();
        FUN_0020ebb0();
        gfx_flushUiQuads();
        menu_drawQueuedMessageImages();
        pause_flushCommandListRender();
        FUN_001a7d60(g_frameB & 1);
        g_frameB += 1;
        g_9be490 ^= 1;
        *(volatile int *)0x10000000;
    }
}
