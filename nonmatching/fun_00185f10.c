/* NON-MATCHING best attempt: best 68.5%: target uses 3 separate luis (0x9bdb77/78/7a) and reloads p[0..2] after each store; single-symbol version folds to one lui, multi-symbol version CSEs/reorders loads. volatile p tried, no luck */
#include "symbols.h"

extern unsigned char D_009BDB77[];

void FUN_00185f10(int i) {
    unsigned char *p = D_009BDB77 + 1 + i * 0x248;
    unsigned char *q = D_009BDB77 + 0x135 + i * 0x248;
    unsigned char *r = D_009BDB77 + i * 0x248;
    unsigned char *s = D_009BDB77 + 3 + i * 0x248;
    r[1] = p[1];
    r[2] = p[2];
    s[0] = p[0];
    q[p[0] << 5] = 0;
    q[p[1] << 5] = 1;
    q[p[2] << 5] = 2;
}
