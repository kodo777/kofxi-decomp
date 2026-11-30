#include "symbols.h"

extern unsigned short *director_getCtrlSlot(int a, int b);
extern void task_destroy(void *t);
extern void FUN_001a0560(void);
extern int (*tbl_3d0d40[])(unsigned short *, char *, void *);

/* director_ctrlTask 0x327CF0, 544 bytes */
/* desc: Task function of "Director Ctrl" that interprets the control script opcodes each frame. */
void director_ctrlTask(void *arg)
{
    char *s4 = *(char **)((char *)arg + 0x10);
    unsigned short *s0 = director_getCtrlSlot(*(unsigned short *)(s4 + 0x12), *(short *)(s4 + 0x14));
    unsigned short *s3;
    unsigned short *s2;
    unsigned int s1;
    s0[8] = 0xffff;
    if (*(unsigned short *)(s4 + 0xc) & 0x40) {
        task_destroy(arg);
        return;
    }
    if (*(unsigned short *)(s4 + 0xc) & 0x20) {
        *((char *)s0 + 4) = -2;
        *(int *)s0 = 0;
        task_destroy(arg);
        return;
    }
    if (*(unsigned short *)(s4 + 0x18) == 2 && (g_92f348 & 0x20)) {
        return;
    }
    s0[9]++;
    s3 = *(unsigned short **)(s4 + 8);
    while (1) {
        int r, k;
        s1 = *s3;
        s2 = s3;
        s3++;
        if (s1 == 0xffff) break;
        if ((s1 & 0xf000) == 0xa000 || (s1 & 0xf000) == 0xc000) {
            s1 &= 0xfff;
        } else {
            FUN_001a0560();
        }
        r = tbl_3d0d40[(unsigned short)s1](s3, s4, arg);
        k = r & 0xff00;
        if (k == 0x100) { s3 = s2; break; }
        if (k == 0x400) { s3 += (r & 0xff); break; }
        if (k == 0x1000) { s3 = s2; *((char *)s0 + 4) = 1; break; }
        if (k == 0x800) { s3 = *(unsigned short **)(s4 + 4); (*((char *)s0 + 4))++; break; }
        s3 += (r & 0xff);
        if (k == 0x200) {
            *(unsigned short *)(s4 + 0xc) |= 0x20;
            break;
        }
    }
    {
        unsigned short v = *s3;
        if ((v & 0xf000) == 0xa000 || (v & 0xf000) == 0xc000) {
            if ((v & 0xff) == 0x13) {
                s3 = *(unsigned short **)(s4 + 4);
                (*((char *)s0 + 4))++;
            }
        } else {
            FUN_001a0560();
        }
    }
    *(unsigned short **)(s4 + 8) = s3;
}
