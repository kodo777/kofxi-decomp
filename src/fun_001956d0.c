#include "symbols.h"

extern unsigned int g_9bd170;
extern char *g_9bd188;

/* FUN_001956d0 0x1956D0, 160 bytes */
int FUN_001956d0(int a0, unsigned char a1)
{
    unsigned char r = 0;
    unsigned char t;
    if (g_9bd170 & 0xC00) {
        return -1;
    }
    if ((unsigned char)(a1 - 15) <= 13) {
        goto fail;
    }
    {
        char *p = g_9bd188;
        if (*(unsigned int *)(p + 0x490) & 0x2000) {
            goto fail;
        }
        t = actor_getAnimAttrType(*(unsigned short *)(p + 0xEA), *(unsigned char *)(p + 0xF7), *(unsigned short *)(p + 0xEC));
        switch (t & 0xF0) {
        case 0x20:
            r = 1;
            break;
        }
        if (r) {
            return 0;
        }
    }
fail:
    return -1;
}

