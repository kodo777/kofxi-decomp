#include "symbols.h"

extern int FUN_0018a010(int p);
extern unsigned char s_3dc770[];

/* FUN_0013cd80 0x13CD80, 160 bytes */
void FUN_0013cd80(char *a0, char *a1)
{
    if (a1 == 0) {
        a1 = (char *)FUN_0018a010(*(int *)(a0 + 220));
        if (a1 == 0) return;
    }
    g_415cb0 = (int)a1;
    {
        int t = s_3dc770[(unsigned char)a1[516]];
        switch (t) {
        case 1:
        case 2:
        case 3:
            g_415cb8 = 1;
            break;
        case 4:
            g_415cb8 = 2;
            break;
        default:
            g_415cb8 = 1;
            break;
        }
    }
}
