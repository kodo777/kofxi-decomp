/* NON-MATCHING best attempt: best 93.6%: case 1 body now exact via g_sides[i].field folded form (local SideX redeclaration of g_sides with int at 0xC; separate g_9bdbXX symbols let CW hoist the lw above the sw). Remaining: case 0 order (addiu after lui), extra b/nop block after case 0 (break->return 0), final >=2 test emits bnezl+move instead of bnez to shared return 0; tried break vs return 0 in case 0, inverted final test */
#define g_sides g_sides_scene_h  /* redeclared below with the 0x00C int field */
#include "symbols.h"
#include "challenge.h"
#undef g_sides

/* Side (include/scene.h) with the int at 0x00C that scene.h still has as padding */
typedef struct SideX {
    unsigned char pad00[0xc];
    int           i0c;         /* 0x00C flags, bit 0x100 tested */
    unsigned char pad10[0x24 - 0x10];
    unsigned short h24;        /* 0x024 */
    unsigned short h26;        /* 0x026 */
    unsigned char pad28[0x38 - 0x28];
    int           i38;         /* 0x038 */
    int           i3c;         /* 0x03C */
    unsigned char pad40[0x248 - 0x40];
} SideX;

extern SideX g_sides[4];       /* 0x9BDB50 */

/* FUN_003555c0 0x3555C0, 384 bytes */
int FUN_003555c0(void)
{
    unsigned char st = g_challenge.step;
    int n;

    switch (st) {
    case 0:
        g_challenge.b09 = 5;
        g_challenge.step = st + 1;
        g_challenge.w24 = 0;
        break;
    default:
        return 0;
    case 1:
        g_sides[g_9e9720].i3c = 0xE0;
        g_sides[g_9e9720].i38 = 0x230;
        if (g_sides[g_9e9720].i0c & 0x100) {
            g_challenge.w0c |= 0x20;
            n = g_challenge.w24 + 1;
            g_challenge.w24 = n;
            if (n >= 5) {
                g_challenge.step = st + 1;
                return 1;
            }
        }
        if ((g_1d4d918 & 0x80) || (g_1d4d918 & 0x40000)) {
            g_challenge.step = g_challenge.step + 1;
            return 2;
        }
        if (g_sides[g_9e9720].h24 + g_sides[g_9e9720].h26 < 2)
            break;
        g_challenge.step = g_challenge.step + 1;
        return 2;
    }
    return 0;
}
