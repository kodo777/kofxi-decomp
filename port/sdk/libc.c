/* The game's libc (SCE's newlib build, docs/INVENTORY.md) on the host. Each function keeps its MIPS symbol (FUN_<address>) so the
   game C links to it unchanged; config/port_libnames.tsv gives the real names. State the game can see stays at its PS2 address
   (rand's seed in the newlib reent struct), so statcheck compares the same bytes. */
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ps2rt.h"

void *FUN_00127120(void *d, const void *s, int n) { return memcpy(d, s, (size_t)n); }       /* memcpy (hand asm on the EE) */
void *FUN_001272d8(void *d, int c, int n) { return memset(d, c, (size_t)n); }               /* memset */
int FUN_00129e28(const char *a, const char *b) { return strcmp(a, b); }                      /* strcmp */
char *FUN_00129f70(char *d, const char *s) { return strcpy(d, s); }                          /* strcpy */
int FUN_0012a0f8(const char *s) { return (int)strlen(s); }                                   /* strlen */

/* printf: the game's debug output goes to the log */
int FUN_001284a8(const char *fmt, ...)
{
    char b[1024]; va_list v; va_start(v, fmt); int n = vsnprintf(b, sizeof b, fmt, v); va_end(v);
    size_t l = strlen(b); while (l && b[l - 1] == '\n') b[--l] = 0;
    port_log("game: %s", b);
    return n;
}

/* sprintf (newlib); host vsprintf: the game's formats are %d/%s/%x style (no EE-specific conversions found) */
int FUN_001297c8(char *buf, const char *fmt, ...)
{
    va_list v; va_start(v, fmt); int n = vsprintf(buf, fmt, v); va_end(v);
    return n;
}

/* vsprintf with the EE's varargs pointer (8-byte slots: include/port.h PORT_VA_PTR): a small formatter that takes each
   conversion's argument from the next slot. Integer conversions and %s/%c only; anything else traps. */
int FUN_0012e610(char *buf, const char *fmt, char *ap)
{
    char *o = buf;
    for (const char *f = fmt; *f; f++) {
        if (*f != '%') { *o++ = *f; continue; }
        char spec[32]; int k = 0; spec[k++] = *f++;
        while (*f && strchr("-+ #0123456789.lh", *f) && k < 30) spec[k++] = *f++;
        if (!*f) break;
        char c = *f; spec[k++] = c; spec[k] = 0;
        if (c == '%') { *o++ = '%'; continue; }
        if (strchr("diouxXc", c)) { int x = *(int *)ap; ap += 8; o += sprintf(o, spec, x); }
        else if (c == 's') { char *s = (char *)*(unsigned int *)ap; ap += 8; o += sprintf(o, spec, s); }
        else { port_log("TRAP: vsprintf conversion %s not supported (format \"%s\")", spec, fmt); port_stub(0x12e610, "FUN_0012e610", __builtin_return_address(0)); }
    }
    *o = 0;
    return (int)(o - buf);
}

/* srand / rand: newlib's 64-bit LCG, state in _impure_ptr->_rand_next (the reent struct at *(0x35BDE8), offset 168) */
#define RAND_NEXT ((unsigned long long *)(*(unsigned int *)0x35BDE8 + 168))
void FUN_00128ee0(unsigned int seed) { *RAND_NEXT = seed; }
int FUN_00128ef8(void)
{
    *RAND_NEXT = *RAND_NEXT * 6364136223846793005ull + 1;
    return (int)((*RAND_NEXT >> 32) & 0x7FFFFFFF);
}

/* malloc (0x1265F8, newlib: _malloc_r on the reent at 0x35BDE8). One game call (the CRI file-list buffer at boot), so a bump
   allocator writing newlib's size words. The boot capture (build/mipsdiff/boot-vsync1.bin, first sceGsSyncV) holds two chunks
   from _end: the stdout buffer (0x1DFBF88, size 0x410: the PS2's printf of the boot path) and CRI's partition record
   (0x1DFC398, size 0x60); the top chunk starts at 0x1DFC3F8. The port prints on the host and replaces CRI's partition
   reads, so it starts at that top. CONFIRM the game's call lands there (a capture after it: nothing else allocates first). */
void *FUN_001265f8(unsigned int n)
{
    static unsigned int brk = 0x01DFC3F8;
    unsigned int p = brk + 8;
    unsigned int sz = (n + 4 + 7) & ~7u;            /* newlib: request + the size word, 8-aligned, at least 16 */
    if (sz < 16) sz = 16;
    *(unsigned int *)(p - 4) = sz | 1;               /* PREV_INUSE */
    brk = p - 8 + sz;
    if (brk > 0x01FF0000) { port_log("malloc(%u): the EE heap is full", n); exit(3); }   /* above: recompiled code's EE frames (recomp_rt.h) */
    return (void *)p;
}
