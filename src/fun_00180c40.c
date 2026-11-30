#include "symbols.h"

typedef struct { unsigned char pad0[0xf6]; unsigned char f6; unsigned char pad1[0x270 - 0xf7]; unsigned int f270; unsigned char pad2[0x494 - 0x274]; unsigned int f494; unsigned char pad3[0x57e - 0x498]; signed char f57e; unsigned char f57f; } Obj180c;

extern unsigned char actor_resolveReturnState(Obj180c *obj);

/* actor_applyContactStateOverride 0x180C40, 448 bytes */
/* desc: Enters or leaves a temporary state-0 override according to the contact mode and flag bits, saving the state to restore. */
void actor_applyContactStateOverride(Obj180c *obj, int a, unsigned char b)
{
    switch (a & 0xff) {
    case 0:
        if (obj->f494 & 0x8000000) {
            obj->f6 = obj->f57f;
        }
        obj->f270 &= ~0x600;
        obj->f494 &= ~0x8000000;
        return;
    }
    if (b) {
        obj->f270 &= ~0x600;
        if (b & 0x40) {
            obj->f57e = 0;
            obj->f270 |= 0x400;
        } else if (b & 0xc) {
            obj->f57e = 1;
        } else if (b & 3) {
            obj->f57e = 1;
        } else if (b & 0x30) {
            obj->f57e = 1;
        } else {
            obj->f57e = 1;
            obj->f270 |= 0x400;
        }
        obj->f494 |= 0x8000000;
        obj->f57f = actor_resolveReturnState(obj);
        if (obj->f57f == 0) {
            obj->f57f = 2;
        }
        obj->f6 = 0;
        if (obj->f57e == 0) {
            obj->f270 |= 0x200;
            obj->f57e = -1;
        }
    } else {
        obj->f270 &= ~0x600;
        obj->f494 |= 0x8000000;
        obj->f270 |= 0x400;
        obj->f57f = actor_resolveReturnState(obj);
        if (obj->f57f == 0) {
            obj->f57f = 2;
        }
        obj->f6 = 0;
        if (obj->f57e == 0) {
            obj->f270 |= 0x200;
            obj->f57e = -1;
        }
    }
}
