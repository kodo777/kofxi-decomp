#include "symbols.h"

extern int g_1d11db8;
extern char g_9be690[];
extern char s_4035c8[];
extern void pool_freeBlockCoalesce(int p);
void FUN_00307350(int a);
void FUN_00307800(int a);
void FUN_003076d0(void);
void FUN_001010b8(int a);
void FUN_001a1d50(void);
int FUN_00101058(char *p, int a);
int FUN_00101150(int a, int b);
void FUN_00102ab0(int a, int b, int c);
void FUN_001284a8(char *, ...);

/* FUN_00307870 0x307870, 320 bytes */
void FUN_00307870(void)
{
    int i, j;

    g_1d11d48 = 0x80;
    g_1d11db8 = heap_allocFirstFit64(0x140000);
    for (i = 0; i < 5; i++) {
        FUN_00307350(i);
        for (j = 0; j < 194; j++) {
            FUN_001010b8(0);
            FUN_001a1d50();
            FUN_0010cee0(0);
            FUN_0010cee0(0);
            FUN_00101150(0, 0);
            if (FUN_00101058(g_9be690, j) != 0) {
                FUN_001284a8(s_4035c8);
            }
            FUN_00101150(0, 0);
            FUN_00307800(j);
            FUN_003076d0();
            FUN_00102ab0(g_9be688, 0, 0);
            if (FUN_00101150(0, 0) != 0) {
                for (;;) {
                }
            }
        }
    }
    pool_freeBlockCoalesce(g_1d11db8);
}
