/* NON-MATCHING best attempt: best 96.4%: case1 beqz/nop vs ours beqzl with move-zero in delay slot; case 11 tail 'li v0,1' in b delay slot vs ours hoisted (lbu uses v1). Tried: return 0/1 vs result var (worse 94.3%), if/break forms, *s=*s+1, comma return */
#include "symbols.h"

extern void FUN_0019f380();
extern int FUN_00321490(int);
extern void FUN_0014b010(void);
extern int FUN_0014bd50(int);
extern int FUN_0014ba80(int);
extern int FUN_0018e810(int);
extern void FUN_001a50c0(int *a, int *b);
extern int FUN_003212a0(int, int);
extern void charRes_get(int);
extern void FUN_0019f350(void *dst, void *src, int a, int w, int h);
extern void FUN_0019f360(void *a, void *b, int c, int d);
extern void FUN_0019f760(void *);
extern int FUN_003036a0(void);
extern signed char g_93f340;
extern unsigned char g_9cdc9d;
extern char g_9c9dd0[];
extern char g_9b6dd0[];
extern struct { int a; int n; } s_3636e8;
extern int g_1dc03c0[6];
extern unsigned char g_1dc03a0[24];

/* FUN_00320ef0 0x320EF0, 768 bytes */
int FUN_00320ef0(unsigned char *s)
{
    int a, b;
    int i;
    switch (*s) {
    case 0:
        FUN_0019f380(1);
        if (FUN_00321490(0x30)) {
            FUN_0014b010();
            (*s)++;
        }
        FUN_0019f380(1);
        return 0;
    case 1:
        if (!FUN_0014bd50(2))
            break;
        *s = 3;
        break;
    case 2:
        if (FUN_0014ba80(g_93f340))
            *s = 3;
        break;
    case 3:
        if (FUN_0018e810(0x31)) {
            FUN_001a50c0(&a, &b);
            g_1dc0390 = a;
            g_1dc03d8 = 0;
            (*s)++;
        }
        break;
    case 4:
        if (FUN_003212a0(g_1dc03c0[0], g_1dc03a0[0])) {
            g_1dc03d8 = 0;
            (*s)++;
        }
        break;
    case 5:
        if (FUN_003212a0(g_1dc03c0[1], g_1dc03a0[4])) {
            g_1dc03d8 = 0;
            (*s)++;
        }
        break;
    case 6:
        if (FUN_003212a0(g_1dc03c0[2], g_1dc03a0[8])) {
            g_1dc03d8 = 0;
            (*s)++;
        }
        break;
    case 7:
        if (FUN_003212a0(g_1dc03c0[3], g_1dc03a0[12])) {
            g_1dc03d8 = 0;
            (*s)++;
        }
        break;
    case 8:
        if (FUN_003212a0(g_1dc03c0[4], g_1dc03a0[16])) {
            g_1dc03d8 = 0;
            (*s)++;
        }
        break;
    case 9:
        if (FUN_003212a0(g_1dc03c0[5], g_1dc03a0[20])) {
            g_1dc03d8 = 0;
            (*s)++;
        }
        break;
    case 10:
        FUN_001a50c0(&a, &b);
        charRes_get(g_9cdc9d);
        FUN_0019f350(g_9c9dd0, 0, 0x500, 8, 0x80);
        for (i = 0; i < 1024; i++)
            FUN_0019f360(g_9b6dd0 + i * 12, g_9c9dd0, i + 256, 0x8800000);
        s_3636e8.n = 1024;
        FUN_0019f760(&s_3636e8);
        *s = 11;
        break;
    case 11:
        if (!FUN_003036a0())
            break;
        return (*s)++, 1;
    }
    return 0;
}
