/* NON-MATCHING best attempt: best 94.8%: FUN_003509e0 8-arg FUN_002ebe08 call scheduling. Declaring g_3d4530 as struct {char name[0x100]; int n @0x100; pad; char e[][32] @0x110} and passing g_3d4530.n as arg3 fixed the a0 (lw g_3d40a0) placement (90.0 -> 94.8%), but e[] via the struct gives base+0x110 addu instead of separate lui/addiu g_3d4640. Next: struct {char name[0x100]; int n;} for g_3d4530 (arg3 = g_3d4530.n) while keeping g_3d4640 a separate char[] array; all-inline args vs n temp made no difference */
#include "symbols.h"

extern void FUN_00347260(void *cb);
extern void FUN_00347010(int);
extern void FUN_002099d0(void (*fn)(void));
extern int FUN_00221a58(int a);
extern int FUN_002245e8(int a);
extern int FUN_002eda40(int a, int b);
extern void FUN_0010f948(char *s, int v);
extern void FUN_002f1618(int a);
extern int FUN_0012a0f8(char *s);
extern void FUN_002ebe08(int a, int b, int c, int d, char *e, int f, int g, int h);
extern void FUN_003509a0(void);
extern void FUN_003509e0(void);
extern void FUN_00350af0(void);
extern void FUN_00350950(void);

extern int g_1ddead0;
extern int g_3d40a0;
extern int g_3d4310;
extern int g_1ddff04;
extern int g_1de1158;
extern int g_1de000c;
struct S4530 { char name[0x100]; int n; char pad[0xc]; char e[1][32]; };
extern struct S4530 g_3d4530;
extern int g_1de3248;
extern int g_3d4630;
extern char s_1ddfe60[];
extern char s_1ddfe58[];
extern char g_3d4640[];
extern char s_405360[], s_405370[];
extern int g_1c0a020;
extern short g_1dfbe96;

/* FUN_00350940 0x350940, 8 bytes */
void FUN_00350940(void)
{
    FUN_00347260((void *)FUN_00350950);
}

/* FUN_00350950 0x350950 */
void FUN_00350950(void)
{
    g_1ddeab8 = (int)&g_1ddff04;
    g_1ddead0 = (int)&g_3d4310;
    g_3d40a0 = (int)&g_1de1158;
    FUN_00156350((int)FUN_00347010, (SceneFn)FUN_003509a0);
}

/* FUN_003509a0 0x3509A0 */
void FUN_003509a0(void)
{
    g_1ddeab8 = (int)&g_1de000c;
    g_1ddead0 = (int)&g_3d4530;
    g_3d40a0 = (int)&g_1de3248;
    FUN_002099d0(FUN_003509e0);
}

/* FUN_003509e0 0x3509E0 */
void FUN_003509e0(void)
{
    int i;
    int n;
    char *p;
    if (FUN_00221a58(g_3d40a8) == 4) {
        FUN_0010f948(s_405360, FUN_002eda40((int)s_1ddfe60, (int)s_1ddfe58));
        FUN_0010f948(s_405370, FUN_002245e8(g_3d40a0));
        g_9e9478 = 0x1000000;
        FUN_002f1618((int)&g_1c0a020);
        i = g_9e9490;
        n = FUN_0012a0f8(g_3d4530.e[i]);
        FUN_002ebe08(g_3d40a0, (int)&g_3d4530, g_3d4530.n, (signed char)i,
                     g_3d4530.e[(unsigned char)i], n, 0, 9999);
        g_1dfbe96 = 1200;
        FUN_002099d0(FUN_00350af0);
    }
}
