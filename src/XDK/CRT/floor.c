// CompileFlags: /O1giy /Ob2 /GF /GX /Gy /D_MT
/* floor. fpw32/tran/floor.c (_XBOX
   build). The transcendental control word newcw is rounding-down on top of the
   internal control word ICW. */
#include <math.h>
#include "trans.h"

static uintptr_t newcw = (ICW & ~IMCW_RC) | (IRC_DOWN & IMCW_RC);

// Address: 0x0017c61d
// Status: matching
double __cdecl floor(double x) {
    uintptr_t savedcw;
    double result;

    /* save user fp control word */
    savedcw = _ctrlfp(newcw, IMCW); /* round up */

    /* check for infinity or NAN */
    if (IS_D_SPECIAL(x)) {
        switch (_sptype(x)) {
        case T_PINF:
        case T_NINF:
            RETURN(savedcw, x);
        case T_QNAN:
            return _handle_qnan1(OP_FLOOR, x, savedcw);
        default: // T_SNAN
            return _except1(FP_I, OP_FLOOR, x, _s2qnan(x), savedcw);
        }
    }

    result = _frnd(x); /* round according to the current rounding mode */
    if (result == x) {
        RETURN(savedcw, result);
    } else {
        RETURN_INEXACT1(OP_FLOOR, x, result, savedcw);
    }
}
