/* shared declarations renamed out of the way: this unit keeps its own (docs/TOOLS.md, check-nonmatching) */
#define heap_allocFirstFit64 heap_allocFirstFit64_shared_h
#include "symbols.h"
#undef heap_allocFirstFit64

typedef struct {
    int size;
    unsigned char data[4];
} Packed1983b0;
void *heap_allocFirstFit64(unsigned int size);
extern const unsigned char g_lzLenTbl[16];

/* FUN_001983b0 0x1983B0, 544 bytes */
/* desc: LZ decompression of a packed resource into a new heap block (size rounded up to 32): a flags byte per 8 codes, a literal
 * byte or a back-reference of up to 16 bytes (length from g_lzLenTbl), copied by a fall-through switch. Returns the block (0 on failure). */
void *FUN_001983b0(Packed1983b0 *p)
{
    void *buf = 0;
    char *src;
    unsigned char *dst;
    char *from;
    Packed1983b0 *head;
    unsigned char i;
    unsigned char n;
    unsigned char flags;
    unsigned char code;
    unsigned int size;
    if (p) {
        head = (Packed1983b0 *)&p->size;
        size = (head->size + 32) & ~31;
        buf = heap_allocFirstFit64(size);
        if (buf) {
            src = (char *)head->data;
            dst = buf;
            do {
                flags = *src++;
                for (i = 0; i < 8; i++) {
                    if (flags & 128) {
                        code = *src++;
                        from = (char *)(dst - (16 - ((code >> 4) & 15)));
                        n = g_lzLenTbl[code & 15];
                        head->size -= n;
                        switch (n) {
                        case 16:
                            *dst++ = *from++;
                        case 15:
                            *dst++ = *from++;
                        case 14:
                            *dst++ = *from++;
                        case 13:
                            *dst++ = *from++;
                        case 12:
                            *dst++ = *from++;
                        case 11:
                            *dst++ = *from++;
                        case 10:
                            *dst++ = *from++;
                        case 9:
                            *dst++ = *from++;
                        case 8:
                            *dst++ = *from++;
                        case 7:
                            *dst++ = *from++;
                        case 6:
                            *dst++ = *from++;
                        case 5:
                            *dst++ = *from++;
                        case 4:
                            *dst++ = *from++;
                        case 3:
                            *dst++ = *from++;
                        case 2:
                            *dst++ = *from++;
                        case 1:
                            *dst++ = *from;
                        }
                    } else {
                        *dst++ = *src++;
                        head->size--;
                    }
                    flags = flags << 1;
                }
            } while (head->size > 0);
        }
    }
    return buf;
}
