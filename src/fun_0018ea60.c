#include "symbols.h"

extern int g_9bbdc8;
extern int FUN_0018e7a0(void);
extern void FUN_0032d010(void *a, int n);
extern int FUN_0032c8b0(int, int);
extern int FUN_0032d2a0(int id);
extern int FUN_001a4e80(int key);
extern void FUN_0032d300(int a);
extern int FUN_001a3db0(void *a, int b);
extern void FUN_0018ec60(int a, int b);

#define F78(s) (*(int *)((char *)&g_9bbdc8 + (unsigned char)(s) * 0x98))

/* FUN_0018ea60 0x18EA60, 512 bytes */
int FUN_0018ea60(int a)
{
    char buf[64];
    unsigned short id;
    int s;
    unsigned char *slot;
    int r;

    s = FUN_0018e7a0() & 0xff;
    id = a;
    slot = &g_charSlot[id];
    if (*slot != 0xFF) {
        return 1;
    }
    g_9bbc40[id] = s;
    FUN_0032d010(buf, id);
    if (id == 48) {
        F78(s) = FUN_0032c8b0(5, 12);
    } else if (id == 49) {
        F78(s) = FUN_0032c8b0(5, 13);
    } else if (id == 40) {
        F78(s) = FUN_0032c8b0(5, 11);
    } else {
        r = FUN_0032d2a0(id);
        if (r != 0) {
            F78(s) = FUN_001a4e80(r);
            FUN_0032d300(id);
        } else {
            F78(s) = heap_allocFirstFit64(0x183800);
            FUN_001a3db0(buf, F78(s));
        }
    }
    FUN_0018ec60(a, s);
    *slot = s;
    g_charResCount++;
    return 1;
}
