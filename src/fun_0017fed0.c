#include "symbols.h"
extern unsigned char FUN_0033aaa0(void *a, unsigned char b);
#include "actor.h"
#include "scene.h"

extern char *FUN_0018a010(unsigned int id);
extern char *FUN_0018d800(unsigned short a, unsigned char b);
extern unsigned short FUN_0018ae50(int a);
extern void FUN_0018aea0(int a, unsigned short v);
extern unsigned short FUN_0018ade0(int a);
extern void side_setH12(int a, unsigned short v);

/* FUN_0017fed0 0x17FED0, 416 bytes */
short FUN_0017fed0(Actor *a, unsigned char b, unsigned char c, unsigned short *out)
{
    char *p = FUN_0018a010(a->id);
    int k = (unsigned char)p[0x378];
    short *e = (short *)(FUN_0018d800(a->hea, b) + c * 6);
    unsigned short f;
    unsigned char t;
    f = *out = e[0];
    FUN_0018aea0(a->id, FUN_0018ae50(a->id) | 0x10);
    side_setH12(a->id, FUN_0018ade0(a->id) & 0xfffb);
    FUN_0018aea0(a->id, FUN_0018ae50(a->id) & 0xffe7);
    if (f & 0x100) {
        return -1;
    }
    if (b == 0) {
        t = FUN_0033aaa0(a, k);
        if (t == 3 || t == 4 || t == 6) {
            *(unsigned int *)(p + 0x530) |= 0x10000;
            g_sides[(a->id & 0xC) >> 2].flags0c |= 4;
            a->flags494 |= 0x400000;
        }
    }
    return e[2];
}
