#include "symbols.h"
#include "challenge.h"

extern unsigned char (*g_3d9870[])(void);
extern unsigned char (*g_1dfbf20)(void);

#pragma opt_unroll_loops off
/* challenge_resetForRetry 0x3536A0, 496 bytes */
/* desc: resets challenge and side state for a retry from the retry prompt and decrements one of the b45/b46 counters */
void challenge_resetForRetry(void)
{
    Side *s;
    int i;
    signed char c1, c2;

    g_challenge.b01 = 0;
    g_challenge.step = 0;
    g_challenge.b08 = 0;
    g_challenge.b09 = 0;
    g_challenge.w04 = 0;
    g_challenge.b0a = 0;
    g_challenge.w0c = 0;
    g_challenge.w10 = 0;
    g_challenge.flags = 0;
    g_challenge.w18 = 0;
    g_challenge.w1c = 0;
    g_challenge.w20 = 0;
    g_challenge.w24 = 0;
    g_challenge.w28 = 0;
    g_challenge.h32 = 0;
    g_challenge.b0b = 0;
    g_challenge.b44 = 0;
    g_sides[0].b28 = g_challenge.b34;
    g_sides[1].b28 = g_challenge.b37;
    g_sides[0].b29 = g_challenge.b35;
    g_sides[1].b29 = g_challenge.b38;
    g_sides[0].b2a = g_challenge.b36;
    g_sides[1].b2a = g_challenge.b39;
    i = 0;
    s = &g_sides[0];
    do {
        s->h14 = 0;
        s->b06 = 0xFF;
        s->b07 = 0;
        s->b08 = 0;
        s->b09 = 0;
        s->h1c = 0;
        s->h1e = 0;
        s->h20 = 0;
        s->h22 = 0;
        s->h24 = 0;
        s->h26 = 0;
        i++;
        s++;
    } while (i < 2);
    c1 = (*(signed char *)&g_challenge.b45);
    c2 = (*(signed char *)&g_challenge.b46);
    g_1dfbf20 = g_3d9870[g_challenge.b00];
    g_1dfbf20();
    if (c2 >= c1) {
        if (c2 > 0)
            c2--;
    } else if (c1 > 0)
        c1--;
    (*(signed char *)&g_challenge.b45) = c1;
    (*(signed char *)&g_challenge.b46) = c2;
    challenge_resetUiState();
}
