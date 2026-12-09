/* Three 0x24-byte records at 0x9B408C (second struct pass). fx_resetScreenDimState_2/fx_resetScreenDimState clear the members one by one
 * (offsets +0x00..+0x0C int, +0x10 u8, +0x14 int, +0x18 u8 at 0x9B408C/0x9B40B0/0x9B40D4), interleaved with the
 * byte g_9b4070[1 + i]; fx_opSetOwnerFlags10ClearOppSlot clears [side_getOpponentIndex(side)].i00 (indexed form: stride 0x24 confirmed).
 * Layout confirmed (lw/sw/sb offsets); meaning unknown, name guess. +0x1C..+0x23 never accessed in matched code. */
#ifndef SIDEWORK_H
#define SIDEWORK_H
typedef struct SideWork {
    int i00, i04, i08, i0c;
    unsigned char b10;
    char pad11[3];
    int i14;
    unsigned char b18;
    char pad19[0x24 - 0x19];
} SideWork;

typedef char SideWork_size_check[sizeof(SideWork) == 0x24 ? 1 : -1];

extern SideWork g_sideWork[3];  /* 0x9B408C (guess) */
#endif
