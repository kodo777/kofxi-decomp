#include "symbols.h"

typedef struct {
    char pad0[0x86];
    unsigned short s86;
    unsigned short s88;
    char pad1[0x12C - 0x8A];
    unsigned short s12c;
    char pad2[0x234 - 0x12E];
    unsigned short *p234;
    unsigned short *p238;
    unsigned short s23c;
    char pad3[0x24C - 0x23E];
    int i24c;
    char pad4[0x274 - 0x250];
    unsigned char b274;
    char pad5[0x2C0 - 0x275];
    unsigned int w2c0;
} Obj32a880;

extern void obj_scriptResetState(Obj32a880 *o);
extern unsigned short *obj_scriptGetData(int idx);
extern void task_destroy(void *t);
extern void FUN_001a0560(void);

/* obj_scriptTask 0x32A880, 432 bytes */
/* desc: Task function of a scripted object that applies script switches and interprets its opcodes each frame. */
void obj_scriptTask(void *arg0)
{
    Obj32a880 *o = *(Obj32a880 **)((char *)arg0 + 0x10);
    unsigned short *p;
    unsigned short op;
    int r;

    o->w2c0 &= ~1;
    if (o->s88 != 0xffff) {
        o->s86 = o->s88;
        o->s88 = 0xffff;
        o->w2c0 |= 1;
        obj_scriptResetState(o);
    }
    o->s88 = 0xffff;
    if (o->b274 & 1) {
        o->p234 = obj_scriptGetData(stage_getObjectScriptDataId(o->s86) & 0xffff);
        o->p238 = o->p234;
        o->b274 &= 0xfe;
    }
    o->i24c = 0;
    p = o->p234;
    if (g_92f348 & 0x20) {
        o->s12c |= 0x600;
    } else {
        o->s12c &= 0xf9ff;
    }
    if (!(g_92f348 & 2)) {
        o->s23c++;
        for (;;) {
            op = *p;
            p++;
            if (op == 0xffff) {
                break;
            }
            if ((op & 0xf000) == 0xa000) {
                op &= 0xfff;
            } else {
                FUN_001a0560();
            }
            r = g_scriptOpTable[op](p, o, arg0);
            p += r & 0xf;
            if ((r & 0xf0) == 0x20) {
                task_destroy(arg0);
                return;
            }
            if ((r & 0xf0) == 0x10) {
                break;
            }
        }
        o->b274 |= 0x20;
    }
}
