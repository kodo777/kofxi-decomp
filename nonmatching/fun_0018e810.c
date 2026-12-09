/* NON-MATCHING best attempt: best 98.5%: same size now; else-branch p = (int *)((int)&g_charRes[0].f78 + off) (int add, not char* add) defeats CW's CSE and gives the target's lui/addiu g_charRes+0x78 + addu s0,v1,s1 recompute (94.6 -> 98.5%). Only s-regs left: target s1=off s2=s/id s3=r, ours s1=r s2=off s3=s/id (plus a0/a1 swap for (u16)a and (u8)s at the top). Next: local declaration order (off/s/r), s as int, r computed before off, permuter */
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
    unsigned char *slot;
    int off;
    unsigned char s;
    CharRes *r;
    int *p;
    unsigned short id;
    int v;

    s = file_findFreeCharResSlot();
    slot = &g_charSlot[(unsigned short)a];
    if (*slot == 0xFF) {
        g_9bbc40[(unsigned short)a] = s;
        off = s * 0x98;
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
