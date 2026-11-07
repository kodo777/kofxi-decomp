#include "symbols.h"

typedef struct { unsigned char b; char pad[79]; } E80;
typedef struct { int w; char pad[0x244]; } E248;
extern E248 g_9bdb94[];
extern E80 D_9BB6F4[];
extern unsigned short g_9bb6b0[];
extern unsigned short g_9bb6b8[];
extern unsigned short g_9bb6c0[];
extern int FUN_0017c330(int);

/* FUN_0019eda0 0x19EDA0, 208 bytes */
void FUN_0019eda0(unsigned char a)
{
    int i = a;
    int r = FUN_0017c330(g_9bdb94[i].w);
    if (r < 10) {
        unsigned char *p = &g_9bda58[i];
        unsigned char t;
        g_9bb828[i] = r;
        t = *p;
        D_9BB6F4[i].b = 0;
        g_9bb6b0[i] = 0;
        *p = t | 1;
        g_9bb6b8[i] = 0;
        g_9bb6c0[i] = 0;
    }
}
