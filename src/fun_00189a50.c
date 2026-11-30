#include "symbols.h"

typedef struct S189a50 {
    char pad0[0x200];
    unsigned char *cur;
    unsigned char val;
    char pad1[0x270 - 0x205];
    unsigned int flags270;
    char pad2[0x281 - 0x274];
    unsigned char flags281;
    char pad3[0x498 - 0x282];
    unsigned int flags498;
} S189a50;

/* desc: Advances the animation sub-script pointer set by actor_setAnimSubScript and loads the next byte. */
void actor_stepAnimSubScript(S189a50 *p) {
    unsigned char *c;
    if ((p->flags281 & 8) && (p->flags270 & 0x20)) {
        c = p->cur;
        if (c != 0) {
            p->cur = c + 1;
            p->val = c[1];
        } else {
            p->val = 0;
        }
        p->flags498 |= 0x80;
    }
}
