#include "symbols.h"

typedef struct {
    short a;
    short b;
} In160e50;

typedef struct {
    char pad0[0x18];
    int f18;
    int f1c;
    int f20;
    int f24;
    int f28;
    int f2c;
    char b30;
    char b31;
    char pad32[2];
    int f34;
    int f38;
    char pad3c[4];
    int f40;
    int f44;
    char pad48[0x10];
    short h58;
    short h5a;
    int f5c;
    int f60;
} Out160e50;

/* actor_vecLoadSwing 0x160E50, 144 bytes */
/* desc: Movement-vector loader for oscillating motion (flag 0x10) with speed and amplitude on one axis. */
int actor_vecLoadSwing(In160e50 *in, Out160e50 *out, unsigned char which)
{
    int a = in->a;
    int b = in->b;
    switch (which) {
    case 1:
        out->f28 = 0;
        out->f18 = a << 8;
        out->f20 = 0;
        out->f40 = 0;
        out->f34 = 0;
        out->b30 = 16;
        out->h58 = b >> 8;
        out->f5c = 0;
        break;
    case 2:
        out->f2c = 0;
        out->f1c = a << 8;
        out->f24 = 0;
        out->f44 = 0;
        out->f38 = 0;
        out->b31 = 16;
        out->h5a = b >> 8;
        out->f60 = 0;
        break;
    }
    return 4;
}
