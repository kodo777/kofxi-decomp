#include "symbols.h"

/* actor_initGaugeParams 0x189AA0, 384 bytes */
/* desc: Initialises an actor's gauge-like block, filling its limits from the character's damage table. */
void actor_initGaugeParams(int a0, unsigned short a1, char *a2)
{
  char *p;
  *(short *)(a2 + 0x4A6) = 300;
  p = a2 + 0x4A6;
  *(short *)(a2 + 0x4A8) = 0;
  *(short *)(a2 + 0x4B0) = 0;
  *(short *)(a2 + 0x4BC) = 0;
  *(short *)(a2 + 0x4C4) = 0;
  *(short *)(a2 + 0x4DA) = 0;
  *(short *)(a2 + 0x4DC) = 0;
  *(short *)(a2 + 0x4DE) = 0;
  *(short *)(a2 + 0x4E0) = 0;
  *(short *)(a2 + 0x4E2) = 0;
  *(short *)(a2 + 0x4E4) = 0;
  *(short *)(a2 + 0x4B8) = 5;
  *(short *)(p + 0x6) = actor_getDamageTableValue(a0, a1, 10);
  *(short *)(p + 0x8) = actor_getDamageTableValue(a0, a1, 11);
  *(short *)(p + 0x1A) = actor_getDamageTableValue(a0, a1, 6);
  *(short *)(p + 0x1C) = actor_getDamageTableValue(a0, a1, 7);
  *(short *)(p + 0x22) = actor_getDamageTableValue(a0, a1, 3);
  *(short *)(p + 0x24) = actor_getDamageTableValue(a0, a1, 4);
  *(short *)(p + 0x2A) = actor_getDamageTableValue(a0, a1, 8);
  *(short *)(p + 0x2C) = actor_getDamageTableValue(a0, a1, 9);
  *(char *)(p + 0x40) = actor_getDamageTableValue(a0, a1, 0);
  *(char *)(p + 0x41) = actor_getDamageTableValue(a0, a1, 1);
  *(char *)(p + 0x42) = actor_getDamageTableValue(a0, a1, 5);
  *(char *)(p + 0x43) = actor_getDamageTableValue(a0, a1, 2);
  *(short *)(p + 0x2E) = 0;
  *(short *)(p + 0x32) = 60;
  *(char *)(p + 0x45) = 0;
  *(short *)(p + 0xE) = 1;
  *(short *)(p + 0x10) = -1;
}
