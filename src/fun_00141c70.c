#include "symbols.h"

/* desc: Takes the pending script pointer, flags that a step advance was requested and clears the step counter. */
void bullet_requestStepAdvance(Actor *p) {
    p->cmdScriptPtr = p->cmdScriptNextPtr;
    p->b438 &= 0xfb;
    p->b438 |= 2;
    p->stepFrameCount = 0;
}
