/* Game button bits (pad input words, command records, pad_feedSlotCommand's buttons argument).
 * KOF XI is a 5-button Atomiswave game: A-D plus E, the blowback button that replaces the Neo Geo C+D (also in the inputs of some
 * specials and Leader supers); F is Provocation (the taunt). Confirmed in PCSX2 (2026-12-09).
 * pad_mapKeyConfigButtons maps each physical pad button to a key function (key config row g_9cb250; defaults at 0x366400 = {1,2,3,4,6,5,7,12}
 * for Square, Cross, Triangle, Circle, R1, L1, R2, L2), and g_keyFuncButtons[function] gives these bits:
 * Square A (LP), Cross B (LK), Triangle C (SP), Circle D (SK), R1 E (blowback), L1 F (provocation), R2 A+B, L2 key function 12
 * (Command, no bits). */
#ifndef BUTTONS_H
#define BUTTONS_H
#define BTN_A   0x0100   /* light punch */
#define BTN_B   0x0200   /* light kick */
#define BTN_C   0x0400   /* strong punch */
#define BTN_D   0x0800   /* strong kick */
#define BTN_E   0x1000   /* blowback ("Blown off"); also part of some specials and Leader supers */
#define BTN_F   0x2000   /* provocation (taunt) */
#define BTN_AB  (BTN_A | BTN_B)   /* roll with a direction (R2 by default) */
#define BTN_AC  (BTN_A | BTN_C)
#define BTN_BD  (BTN_B | BTN_D)
#endif
