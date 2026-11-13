/* NON-MATCHING best attempt: best 98.9%: only the load order of a0=*(p+0x51c) vs a2=*(p+0x36d) before FUN_0017fed0 differs (ours lbu a2 in delay slot, target lw a0); tried temps q/k, braces, arg order */
#include "symbols.h"

extern void FUN_001899a0(void *p);
extern void FUN_0017ea30(void *p);
extern short FUN_0017fed0(void *a, int b, int c, unsigned short *out);
extern short FUN_0017fe30(void *a, int b, int c, unsigned short *out);
extern void FUN_00180120(void *p);
extern void FUN_00180e00(void *p, int f);
extern void FUN_00180c40(void *p, int a, int b);
extern void FUN_00180170(void *p);
extern void FUN_0017f860(void *p, int a);
extern void FUN_001a0e50(void *p, int a);
extern void FUN_0012fe90(unsigned a, int b);
extern void FUN_00185fc0(void);
extern void FUN_00180070(void *p);
extern void FUN_001800d0(void *p);
extern void FUN_00168240(void *p, int v);

/* FUN_00180e60 0x180E60, 640 bytes */
short FUN_00180e60(char *p)
{
    unsigned short sp = 0;
    if (*(unsigned char *)(p + 0x36c) == 2) {
        short r;
        char *o = *(char **)(p + 0x374);
        int c;
        *(unsigned int *)(p + 0x498) &= ~0xc00;
        FUN_001899a0(p);
        c = *(unsigned char *)(p + 0xf7);
        FUN_0017ea30(p);
        *(unsigned short *)(p + 0xf2) = 0xffff;
        *(unsigned int *)(p + 0x270) &= 0xffedb7ff;
        *(char **)(p + 0x518) = o;
        *(char **)(p + 0x51c) = o;
        if (*(unsigned short *)(p + 0x3a4) & 0x200) {
            *(unsigned short *)(p + 0x3a4) |= 0x100;
        }
        r = FUN_0017fed0(*(void **)(p + 0x51c), 1, *(unsigned char *)(p + 0x36d), &sp);
        if (!(sp & 0x200)) {
            if (*(unsigned char *)(p + 0x36e) & 0x40)
                *(unsigned char *)(p + 0x8c) &= 0xfd;
            else
                *(unsigned char *)(p + 0x8c) |= 2;
        }
        *(unsigned int *)(p + 0x530) &= 0xffefffff;
        if (*(unsigned char *)(p + 0x36d) == 1)
            *(unsigned int *)(p + 0x530) |= 0x100000;
        *(short *)(p + 0x50c) = r;
        if (r != -1) {
            FUN_00180120(p);
            FUN_00180e00(p, c);
        }
        *(unsigned int *)(p + 0x530) |= 1;
        *(unsigned char *)(p + 0x57e) = 0;
        *(unsigned char *)(p + 0x57d) = 0;
        FUN_00180c40(p, *(unsigned char *)(p + 0x57d), 0);
        FUN_00180170(p);
        *(unsigned short *)(p + 0x534) = sp & ~0x40;
        FUN_0017f860(p, *(unsigned short *)(p + 0x534));
        FUN_001a0e50(o, 1);
        FUN_0012fe90(*(unsigned int *)(p + 0xdc), 1);
        *(unsigned char *)(p + 0x28a) = 0;
        return r;
    }
    if (*(unsigned char *)(p + 0x35c) == 2) {
        char *o = *(char **)(p + 0x364);
        short r;
        if (!(*(unsigned int *)(o + 0xdc) & 0x300)) {
            FUN_00180170(p);
            return -1;
        }
        FUN_00185fc0();
        FUN_00180070(p);
        *(char **)(p + 0x518) = o;
        *(char **)(p + 0x51c) = o;
        FUN_0012fe90(*(unsigned int *)(p + 0xdc), 0);
        *(unsigned char *)(p + 0x28a) = 0;
        r = FUN_0017fe30(p, 1, *(unsigned char *)(p + 0x368), &sp);
        if (r != -1) {
            FUN_001800d0(p);
            FUN_00168240(p, (unsigned short)r);
        }
        *(unsigned char *)(p + 0x57e) = 0;
        *(unsigned char *)(p + 0x57d) = 0;
        FUN_00180c40(p, *(unsigned char *)(p + 0x57d), 0);
        FUN_00180170(p);
        return r;
    }
    return -1;
}
