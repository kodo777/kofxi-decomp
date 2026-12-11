/* NON-MATCHING best attempt: best 99.1%: int s = (unsigned char)file_findFreeCharResSlot(); off = (unsigned char)s * 0x98 fixes the a0/a1 swap and the case-2 move a1,s2 (98.5 -> 99.1%). Only an s-reg rotation left: target s1=off s2=s/id s3=r, ours s1=r s2=off s3=s/id (residue probe says part of this may be stack-residue layout). Tried with no effect: local declaration order (3 orders), u16 index local for (u16)a; off before the g_9bbc40 store breaks scheduling (94.4%). Next: permuter on the 99.1% source */
/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define file_findCachedCharaData FUN_0032d2a0_shared_h
#include "symbols.h"
#undef file_findCachedCharaData
#include "charres.h"

extern int g_9bd430[];
extern void file_buildCharaUniPath(void *a, int n);
extern int file_getPackEntry(int, int);
extern int file_findCachedCharaData(int id);
extern void file_createLoadFileToBufferTask(void *buf, int *tbl, int *out);
extern void file_parseCharResSections(int a, int b);

#define ST(r) (*(unsigned char *)&(r)->f94)

/* FUN_0018e810 0x18E810, 592 bytes */
int FUN_0018e810(int a)
{
    char buf[64];
    int off;
    int s;
    CharRes *r;
    unsigned char *slot;
    int *p;
    unsigned short id;
    unsigned short i;
    int v;

    s = (unsigned char)file_findFreeCharResSlot();
    i = a;
    slot = &g_charSlot[i];
    if (*slot == 0xFF) {
        g_9bbc40[i] = s;
        off = (unsigned char)s * 0x98;
        r = (CharRes *)((char *)g_charRes + off);
        switch (ST(r)) {
        case 0:
            if (file_getLoadStatus(0, 0) != -1) {
                return 0;
            }
            id = a;
            p = (int *)((char *)&g_charRes[0].f78 + off);
            *p = 0;
            file_buildCharaUniPath(buf, id);
            if (id == 48) {
                *p = file_getPackEntry(5, 12);
                ST(r) = 2;
            } else if (id == 49) {
                *p = file_getPackEntry(5, 13);
                ST(r) = 2;
            } else if (id == 40) {
                *p = file_getPackEntry(5, 11);
                ST(r) = 2;
            } else {
                v = file_findCachedCharaData(id);
                if (v != 0) {
                    *p = heap_relocateBlock(v);
                    file_freeCachedCharaData(id);
                    ST(r) = 2;
                } else {
                    p = (int *)((int)&g_charRes[0].f78 + off);
                    *p = heap_allocFirstFit64(0x183800);
                    file_createLoadFileToBufferTask(buf, g_9bd430, p);
                    ST(r) = ST(r) + 1;
                }
            }
            break;
        case 1:
            if (file_getLoadStatus(0, 0) != -2) {
                file_resetLoadStatus();
                ST(r) = ST(r) + 1;
            }
            break;
        case 2:
            file_parseCharResSections(a, s);
            *slot = s;
            g_charResCount++;
            file_resetLoadStatus();
            return 1;
        }
        return 0;
    }
    return 1;
}
