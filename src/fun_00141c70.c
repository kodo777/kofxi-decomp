#include "symbols.h"

/* desc: Takes the pending script pointer, flags that a step advance was requested and clears the step counter. */
void bullet_requestStepAdvance(Actor *p) {
    p->cmdScriptPtr = p->cmdScriptNextPtr;
    p->scriptCtrlFlags &= 0xfb;
    p->scriptCtrlFlags |= 2;
    p->stepFrameCount = 0;
}
