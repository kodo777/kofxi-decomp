#include "symbols.h"

extern char s_3df390[];
extern char s_3df3a0[];
extern void FUN_001b8198(void *p);
extern void FUN_001b8298(void *p);
extern void *FUN_001265f8(int n);
extern void FUN_001b3670(int a);
extern void FUN_00102000(void *f);
extern void FUN_001b48c8(int a, int b);
extern void FUN_001b1d28(void);
extern void FUN_001a1520(void);

typedef struct {
    void *vt;
    int a;
    int b[3];
} ObjA;

typedef struct {
    void *vt;
    int cnt;
    void *buf;
    int size;
} ObjB;

/* FUN_001a1550 0x1A1550, 176 bytes */
void FUN_001a1550(void)
{
    ObjA a;
    ObjB b;

    FUN_001272d8(&a, 0, 20);
    a.a = 0;
    a.vt = s_3df390;
    FUN_001b8198(&a);
    FUN_001272d8(&b, 0, 16);
    b.cnt = 32;
    b.vt = s_3df3a0;
    b.size = (b.cnt + 1) * 2 + 16;
    b.buf = FUN_001265f8(b.size);
    FUN_001b8298(&b);
    FUN_001b3670(0);
    FUN_00102000(FUN_001a1520);
    FUN_001b48c8(2, 14);
    FUN_001b1d28();
}
