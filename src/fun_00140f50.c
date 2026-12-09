#include "symbols.h"
extern int com_isScriptOpInGroup(int a, int i);
extern void com_startScriptOp(int a, char *o);
extern int com_checkScriptOpDone(int a, char *o);

/* com_replayPreviousOp 0x140F50, 384 bytes */
/* desc: Searches back for the last earlier action op and runs its setup and completion check with separately saved op state. */
void com_replayPreviousOp(int unused, char *o, int flag)
{
    int c;
    int i;
    int ok;
    int save214;
    short save20c;
    short save22a;
    save214 = *(int *)(o + 0x214);
    i = ok = 1;
    *(int *)(o + 0x214) = *(int *)(o + 0x218);
    save20c = *(short *)(o + 0x20c);
    *(short *)(o + 0x20c) = *(short *)(o + 0x20e);
    save22a = *(short *)(o + 0x22a);
    do {
        c = *(unsigned char *)(*(char **)(o + 0x208) - i);
        i++;
        if (i >= 11) {
            return;
        }
    } while (com_isScriptOpInGroup(c, 7));
    {
        if (!flag) {
            switch (com_getScriptOpGroup(c)) {
            case 5:
            case 7:
                break;
            case 3:
            case 4:
            case 6:
            case 8:
            case 9:
            case 10:
            case 11:
            case 12:
            case 13:
            case 14:
            case 15:
            case 16:
            case 17:
            case 18:
                ok = 0;
                break;
            }
        }
        if (com_isScriptOpInGroup(c, 19) || com_isScriptOpInGroup(c, 6) || com_isScriptOpInGroup(c, 7)) {
            ok = 0;
        }
        if (ok) {
            com_startScriptOp(c, o);
            if (com_checkScriptOpDone(c, o)) {
                *(int *)(o + 0x214) = 1;
            }
        }
        *(int *)(o + 0x218) = *(int *)(o + 0x214);
        *(int *)(o + 0x214) = save214;
        *(short *)(o + 0x20e) = *(short *)(o + 0x20c);
        *(short *)(o + 0x20c) = save20c;
        *(short *)(o + 0x22a) = save22a;
    }
}
