/* EE hardware registers (docs/PORT-DESIGN.md 'Memory model', decision 2026-12-14: accessor macros, no fault handler).
   Under CodeWarrior (__MWERKS__) each macro is the plain volatile access the original makes, so the matched bytes do not
   change (make verify after converting a file). In a native build the reads and writes go to the platform layer
   (port/platform), which emulates the few registers the game touches: the GIF DMA channel's CHCR (the game polls STR,
   bit 8, after starting a transfer) and Timer 0 (BUSCLK/256, programmed in sys_main).
     EE_HW_R32(addr)     read a 32-bit register (an expression; also a discarded read: `EE_HW_R32(T0_COUNT);`)
     EE_HW_W32(addr, v)  write one (an expression with no useful value)
   Code that matches only through the symbol spelling (an extern at the register's address in config/symbol_addrs.txt,
   e.g. g_1000a000) keeps that spelling until a conversion is verified. */
#ifndef EE_HW_H
#define EE_HW_H

#define T0_COUNT 0x10000000   /* Timer 0 count */
#define T0_MODE  0x10000010   /* Timer 0 mode */
#define D2_CHCR  0x1000A000   /* DMA channel 2 (GIF) control: bit 8 STR = transfer running */

#ifdef __MWERKS__
#define EE_HW_R32(addr) (*(volatile unsigned int *)(addr))
#define EE_HW_W32(addr, v) (*(volatile unsigned int *)(addr) = (v))
#else
unsigned int ee_hw_read32(unsigned int addr);
void ee_hw_write32(unsigned int addr, unsigned int v);
#define EE_HW_R32(addr) ee_hw_read32(addr)
#define EE_HW_W32(addr, v) ee_hw_write32((addr), (v))
#endif

#endif
