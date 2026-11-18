/* NON-MATCHING best attempt: best 13.3%: skeleton of first third only (absolute-addr macros); not written: two 6-entry jump tables at 0x403640/0x403660 (sides x2 x/y init), per-side init loops 0x30de48.., task_create loops, actor init loops; fn takes 1 arg (a0 saved to 252(sp)); symbols.h declares it void(void) and fun_0033a6f0 calls it with none */

/* FUN_0030da70 0x30DA70, 3664 bytes: battle scene init (attempt: first ~third faithful, rest skeletal) */
#define U8(a)  (*(unsigned char *)(a))
#define S8(a)  (*(signed char *)(a))
#define U16(a) (*(unsigned short *)(a))
#define S16(a) (*(short *)(a))
#define S32(a) (*(int *)(a))

extern void task_initPool(void);
extern void slots_releaseAll(void);
extern void FUN_00150cc0(void);
extern void cam_resetScroll(void);
extern void FUN_001738a0(void);
extern void FUN_00152290(void);
extern void FUN_0017e850(void);
extern void FUN_0017dba0(void);
extern void FUN_0015c2f0(void);
extern void FUN_0012e930(void);
extern void FUN_00322b60(void);
extern void fillFloatRamp(float, float, int, int);
extern void FUN_003231a0(float, float, int, int);
extern void FUN_0012f7f0(void);
extern void FUN_0033a790(void);
extern void practice_applyGaugeMode(void);
extern void FUN_0033a950(void);
extern void FUN_0014b030(void);
extern void scene_change(void *, int);
extern int  FUN_00342ee0(int);
extern void FUN_0016a8b0(int, int);

void FUN_0030da70(int arg)
{
    int i, j, k;
    int mode;
    short a, b;

    S32(0x1dc0398) = 0;
    task_initPool();
    slots_releaseAll();
    U8(0x9bda00) = 0;
    FUN_00150cc0();
    cam_resetScroll();
    U8(0x9bda50) = 3;
    S16(0x9bda60) = 99;
    S16(0x9bda66) = 0;
    S16(0x9bda68) = 0;
    if (U8(0x9f9780) == 8)
        S32(0x1dde8d0) = 0;

    a = 90;
    S16(0x9bda64) = a;
    S16(0x9bda62) = a;

    mode = U8(0x9f9780);
    if (U8(0x93f35c) == 0 && mode != 7 && U8(0x9bdb55) != U8(0x9bdd9d)) {
        S16(0x9bda64) = -1;
        S16(0x9bda62) = -1;
    }
    if (U16(0x9bdab0) == 0x102) {
        S16(0x9bda64) = 90;
        S16(0x9bda62) = 90;
    }
    FUN_001738a0();
    FUN_00152290();
    FUN_0017e850();
    FUN_0017dba0();
    FUN_0015c2f0();
    S32(0x9ba1f8) = 0;
    FUN_0012e930();

    FUN_00322b60();
    fillFloatRamp(3.0f, 0.01f, 1, 5);
    FUN_003231a0(15.0f, 0.01f, 6, 100);
    fillFloatRamp(2.6f, 0.0001f, 256, 300);

    S16(0x9bd9b8) = 0;
    U8(0x9bcec0) = 0;
    FUN_0012f7f0();
    FUN_0016a8b0(1, arg);
    if (U8(0x9f9780) == 8) {
        FUN_0033a790();
        practice_applyGaugeMode();
        FUN_0033a950();
        U8(0x9bdad8) = 0;
    }
    if ((unsigned char)(U8(0x9f9780) - 4) < 2)
        FUN_0014b030();
    scene_change((void *)0x30f970, arg);
}
