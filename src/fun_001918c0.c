#include "symbols.h"

extern void FUN_00191b10(int a);
extern void FUN_00191b60(int a);
extern void FUN_00191bb0(int a);
extern void FUN_00191c00(int a);
extern void FUN_00191c70(void *t);
extern void FUN_00191c40(void *t);
extern void FUN_00191ca0(void *t);
extern void FUN_00191cb0(void *t);
extern void FUN_00191cf0(void *t);

/* FUN_001918c0 0x1918C0, 592 bytes */
void FUN_001918c0(void *t)
{
    unsigned char *p = *(unsigned char **)((char *)t + 0x10);

    if (g_sides[*p].flags0c & 0x20) FUN_00191b10(*p);
    if (g_sides[*p].flags0c & 0x80) FUN_00191b60(*p);
    if (g_sides[*p].flags0c & 0x100) FUN_00191bb0(*p);
    if (g_sides[*p].flags0c & 0x4) FUN_00191c00(*p);
    if (g_sides[*p].flags0c & 0x10) FUN_00191c70(t);
    if (g_sides[*p].flags0c & 0x8) FUN_00191c40(t);
    if (g_sides[*p].flags0c & 0x1) FUN_00191ca0(t);
    if (g_sides[*p].flags0c & 0x2) FUN_00191cb0(t);
    if (g_sides[*p].flags0c & 0x40) FUN_00191cf0(t);
}
