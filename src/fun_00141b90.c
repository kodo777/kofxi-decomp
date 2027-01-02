#include "symbols.h"

/* actor_resetScriptState 0x141B90, 224 bytes */
/* desc: Resets the actor's command script pointers, control flags, range bases and branch targets when a state is entered. */
void actor_resetScriptState(Actor *p)
{
    int i;
    unsigned short c = 0xFFFF;
    char *b;
    short *s;

    i = 0;
    p->jumpAnimId = c;
    *(char *)&p->scriptCtrlFlags = 3;
    p->cmdScriptPtr = 0;
    p->cmdScriptNextPtr = 0;
    *(short *)&p->outcodeIgnoreMask = 0;
    p->rangeOffsetX = 0;
    p->rangeOffsetY = 0;
    p->rangeBaseX = 0;
    p->rangeBaseY = 0;
    p = (Actor *)((char *)p + 0x3F0);
    s = (short *)p;
    for (; i < 13; i++) {
        s[i + 18] = 0;
    }
    b = (char *)s;
    *(int *)(b + 0x20) = 0;
    *(short *)(b + 0x7C) = 0;
    *(short *)(b + 0x4C) = 0;
    *(short *)(b + 0x4E) = 0;
    *(short *)(b + 0x50) = 0;
    *(short *)(b + 0x52) = 0;
    *(short *)(b + 0x54) = 0;
    *(short *)(b + 0x56) = 0;
    *(short *)(b + 0x58) = 0;
    *(short *)(b + 0x5A) = 0;
    *(short *)(b + 0x5C) = 0;
    *(short *)(b + 0x5E) = 0;
    *(short *)(b + 0x60) = 0;
    *(short *)(b + 0x62) = 0;
    *(short *)(b + 0x64) = 0;
    *(short *)(b + 0x66) = 0;
    *(short *)(b + 0x68) = 0;
    *(short *)(b + 0x6A) = 0;
    *(short *)(b + 0x6C) = 0;
    *(short *)(b + 0x6E) = 0;
    *(short *)(b + 0x70) = 0;
    *(short *)(b + 0x72) = 0;
    *(short *)(b + 0x74) = 0;
    *(short *)(b + 0x76) = 0;
    *(short *)(b + 0x78) = 0;
    *(short *)(b + 0x7A) = 0;
}
