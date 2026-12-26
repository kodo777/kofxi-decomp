#include "symbols.h"

typedef struct {
    unsigned char stat;
    char unk1[3];
    int adxt;
    char work[0x4138];
    void *obj;
    unsigned int id;
    short action;
    unsigned char prio;
    char unk414B;
    int vol;
    int pan;
    unsigned char loop;
    unsigned char age;
    unsigned char stage;
    char unk4157;
    unsigned int flags;
    void *owner;
    char unk4160[0x20];
} Slot14cf30;
extern Slot14cf30 g_slots[];
unsigned char FUN_0014cf30(unsigned char lo, unsigned char hi, unsigned char prio);

/* FUN_0014cf30 0x14CF30, 336 bytes */
/* desc: Picks a slot in [from, to): the first free one (stat 0); otherwise the slot of lowest prio, the oldest one (highest age)
 * when that prio equals limit; 255 when from > to or the lowest prio is above limit. */
unsigned char FUN_0014cf30(unsigned char from, unsigned char to, unsigned char limit)
{
    unsigned char i;
    unsigned short r[2] = {255, 0xFFFF};
    unsigned char c[2] = {0, 0};

    if (from > to) {
        return 255;
    }
    c[0] = from;
    c[1] = g_slots[from].age;
    for (i = from; i < to; i++) {
        if (g_slots[i].stat == 0) {
            return i;
        }
        if (g_slots[i].prio < r[1]) {
            r[0] = i;
            r[1] = g_slots[i].prio;
        }
        if (c[1] < g_slots[i].age) {
            c[1] = g_slots[i].age;
            c[0] = i;
        }
    }
    if (limit < r[1]) {
        return 255;
    }
    if (limit == r[1]) {
        return c[0];
    }
    return r[0];
}
