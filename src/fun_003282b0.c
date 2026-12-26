#include "symbols.h"

/* the control script's work area, as far as this opcode reads it */
typedef struct {
    char pad0[0x12];
    unsigned short line;
    short slot;
    short dx;
    unsigned short posMode;
    unsigned short obj;
} Ctrl3282b0;

/* FUN_003282b0 0x3282B0, 80 bytes */
/* desc: Control opcode that creates a sprite task at the script's next two words (x, y; x offset by the work's dx). */
int FUN_003282b0(unsigned short *pc, Ctrl3282b0 *w, Task *t)
{
    int unused;
    unsigned short x;
    unsigned short y;

    x = *pc++;
    y = *pc++;
    x += w->dx;
    director_createSpriteTask(w->line, y, x, w->posMode, w->obj, w->slot);
    return 2;
}
