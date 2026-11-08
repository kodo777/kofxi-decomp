#include "symbols.h"

typedef struct S14e250 { char pad[0x20]; char f20; } S14e250;
typedef struct O14e250 { char pad[0x10]; char *p; } O14e250;
typedef struct E14e250 { int a; char b; } E14e250;

extern int g_92ea30[];
extern E14e250 g_92eac0[];
extern char g_92eac4[];
extern char s_3dcfc0[];
extern O14e250 *task_create(void *fn, char *name, int a, int b, int c);
extern void FUN_0019f6b0(int, int, int);
extern void FUN_00155ca0(int);
extern void FUN_0014e180(void);

/* FUN_0014e250 0x14E250, 240 bytes */
void FUN_0014e250(unsigned char a, unsigned char b)
{
    int o;
    switch (a) {
    case 0:
        o = b;
        if (o < 32) {
            FUN_0019f6b0(g_92ea30[o], 0, 500);
            o = o * 8;
            if (*(int *)((char *)g_92eac0 + o)) {
                FUN_00155ca0(*(int *)((char *)g_92eac0 + o));
                *(int *)((char *)g_92eac0 + o) = 0;
                g_92eac4[o] = 0;
            }
        }
        break;
    case 1:
        if (b < 6) {
            char *p = task_create(FUN_0014e180, s_3dcfc0, 0x39, 0x24, 0)->p;
            p[0x20] = 0;
            p[8] = b;
        }
        break;
    }
}
