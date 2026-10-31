/* NON-MATCHING best attempt: best 99.3%: only bnel operand order (v0,a2 vs a2,v0) on the c compare differs; tried ==/!= forms, swapped operands, braces, int n local */
#include "symbols.h"

typedef struct { int a, b, c; } Ent12f700;
extern unsigned short g_415500;
extern Ent12f700 g_415200[64];

/* FUN_0012f700 0x12F700, 240 bytes */
int FUN_0012f700(int a, int b, int c)
{
    int i;
    int n = g_415500;
    if (n == 64) return -1;
    for (i = 0; i < n; i++) {
        if (g_415200[i].a == a && g_415200[i].b == b) {
            if (g_415200[i].c == c) return -1;
            g_415200[i].c = c;
            return -1;
        }
    }
    g_415200[n].a = a;
    g_415200[n].b = b;
    g_415200[n].c = c;
    g_415500++;
    return 0;
}
