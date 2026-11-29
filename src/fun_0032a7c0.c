#include "symbols.h"

typedef struct {
    char pad0[0x88];
    unsigned short s88;
    char pad1[0x234 - 0x8A];
    int i234;
    int i238;
    char pad2[0x24C - 0x23C];
    int i24c;
    unsigned short s250, s252, s254, s256;
    char pad3[0x26A - 0x258];
    unsigned short s26a, s26c, s26e, s270, s272;
    unsigned char b274;
    char pad4[0x2BC - 0x275];
    unsigned char b2bc;
} Obj32a7c0;

/* desc: Resets the script fields of an object when it switches to another script. */
void obj_scriptResetState(Obj32a7c0 *o) {
    o->b274 = 3;
    o->s88 = 0xffff;
    o->i234 = 0;
    o->i238 = 0;
    o->i24c = 0;
    o->s250 = 0;
    o->s252 = 0;
    o->s254 = 0;
    o->s256 = 0;
    o->s26a = 0;
    o->s26c = 0;
    o->s26e = 0;
    o->s270 = 0;
    o->s272 = 0;
    o->b2bc = 0;
}
