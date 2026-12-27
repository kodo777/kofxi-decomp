/* funcs.h declares com_startNopOp void (as the original is): renamed out of the way here, the port's definition returns int */
#define com_startNopOp com_startNopOp_funcs_h
#include "symbols.h"
#include "port.h"
#undef com_startNopOp

/* com_startNopOp 0x140F40, 16 bytes */
/* desc: Empty function placed among the script op setup handlers. */
/* void in the original and empty: v0 is what the caller had. com_findNextActionOp calls it through g_comOpCond with
   `jalr v0` and tests v0, so it gets the function's own address, 0x140F40: always true. The port returns that value
   (its callers through g_comOpStart ignore it) */
PORT_TYPE(int) com_startNopOp(void)
{
    PORT_RETURN(0x140F40)
}
