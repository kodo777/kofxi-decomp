#include "symbols.h"
extern float rand_unitFloat(void);
extern int actor_requestScriptJump(char *p, unsigned short v);

/* desc: Script command that picks a random frame count in a range on the first frame and jumps once the frame counter reaches it. */
int bullet_cmdJumpAfterRandomFrames(unsigned short *a, unsigned char *b) {
    unsigned short s0 = a[0];
    unsigned short s1 = a[1];
    unsigned short s3 = a[2];
    if (b[0x438] & 2) {
        int s2 = s1;
        *(unsigned short *)(b + 0x402) = s2 + (int)((float)(s3 - s2) * rand_unitFloat());
    }
    if (*(unsigned short *)(b + 0x400) >= *(unsigned short *)(b + 0x402)) {
        actor_requestScriptJump((char *)b, s0);
    }
    return 3;
}
