#include "symbols.h"

extern void FUN_001681e0(char *p);
extern int FUN_0012e8c0(unsigned int a);
extern int FUN_0012e8f0(short *p, int c);
extern void FUN_00173ac0(char *p, int n);
extern void FUN_0015ed70(char *p);
extern void FUN_00160fd0(char *p);
extern void FUN_0017e9c0(char *p);
extern void FUN_0015c5c0(char *p);
extern void FUN_00141a70(char *p);
extern void FUN_00184700(char *p);
extern void FUN_0013b890(char *p);
extern void FUN_00189990(char *p);
extern void FUN_00193ea0(char *p);
extern void FUN_00189c20(char *p);
extern void FUN_001619b0(char *p);

/* FUN_00189cd0 0x189CD0, 240 bytes */
void FUN_00189cd0(int a, short b, char *p)
{
    *(int *)(p + 0xdc) = a;
    *(short *)(p + 0xea) = b;
    *(short *)(p + 0xec) = 0;
    *(unsigned short *)(p + 0xf0) = 0xffff;
    *(unsigned short *)(p + 0xf2) = 0xffff;
    *(unsigned short *)(p + 0xf4) = 0xffff;
    *(unsigned char *)(p + 0xf6) = 0xff;
    *(p + 0xf7) = 0;
    *(short *)(p + 0x5e2) = 0;
    *(int *)(p + 0x48c) = 0;
    *(int *)(p + 0x490) = 0;
    *(int *)(p + 0x494) = 0;
    *(int *)(p + 0x498) = 0;
    *(int *)(p + 0x49c) = 0;
    *(int *)(p + 0x4a0) = 0;
    *(p + 0x4f0) = 0;
    FUN_001681e0(p);
    FUN_0012e8f0((short *)(p + 0x28c), FUN_0012e8c0(*(int *)(p + 0xdc)));
    FUN_00173ac0(p + 0x29c, 3);
    FUN_0015ed70(p + 0x268);
    FUN_00160fd0(p);
    FUN_0017e9c0(p);
    FUN_0015c5c0(p);
    FUN_00141a70(p);
    FUN_00184700(p);
    FUN_0013b890(p);
    FUN_00189990(p);
    FUN_00193ea0(p);
    FUN_00189c20(p);
    FUN_001619b0(p + 0x5f8);
}
