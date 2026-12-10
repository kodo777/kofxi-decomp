/* fnstat port layer: C versions of the PS2 library (SDK/newlib) functions the game C calls, working on the library's own state at
   its PS2 address so a run continues from the PCSX2 image. Each names the original address; fnstat.py build links this file and
   treats what it defines as provided (not a stub). Add one only with its disassembly checked. */
typedef unsigned long long u64;

/* newlib rand() 0x128EF8: _REENT (pointer at 0x35BDE8) -> _r48 state at +0xA8, 64-bit LCG with the multiplier at 0x3DBA98
   (6364136223846793005), result (next >> 32) & 0x7FFFFFFF */
int FUN_00128ef8(void)
{
    char *reent = *(char **)0x35BDE8;
    u64 *next = (u64 *)(reent + 0xA8);
    *next = *next * *(const u64 *)0x3DBA98 + 1;
    return (int)((*next >> 32) & 0x7FFFFFFF);
}
