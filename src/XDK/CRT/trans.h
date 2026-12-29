/* JSRF Decompilation: XDK/CRT/trans.h
What the math functions of the runtime's floating-point library (fpw32/tran) share: the x87's control and status words,
the exceptions a function reports, the parts of a double, and the library's own routines.
*/

#ifndef _INC_TRANS
#define _INC_TRANS

#include <stddef.h>
#include <float.h>
#include <fpieee.h>

#ifdef __cplusplus
extern "C" {
#endif

/* the x87's status word */
#define ISW_INVALID     0x0001
#define ISW_DENORMAL    0x0002
#define ISW_ZERODIVIDE  0x0004
#define ISW_OVERFLOW    0x0008
#define ISW_UNDERFLOW   0x0010
#define ISW_INEXACT     0x0020

/* the x87's control word: the exceptions masked, the rounding, the precision and the kind of infinity */
#define IMCW            0xffff
#define IEM_INVALID     0x0001
#define IEM_DENORMAL    0x0002
#define IEM_ZERODIVIDE  0x0004
#define IEM_OVERFLOW    0x0008
#define IEM_UNDERFLOW   0x0010
#define IEM_INEXACT     0x0020
#define IMCW_RC         0x0c00
#define IRC_NEAR        0x0000
#define IRC_DOWN        0x0400
#define IRC_UP          0x0800
#define IRC_CHOP        0x0c00
#define IMCW_PC         0x0300
#define IPC_24          0x0000
#define IPC_53          0x0200
#define IPC_64          0x0300
#define IMCW_IC         0x1000
#define IIC_AFFINE      0x1000

/* the control word the math functions run under */
#define ICW             0x133f

/* the exceptions of a math function */
#define FP_O            0x01
#define FP_U            0x02
#define FP_Z            0x04
#define FP_I            0x08
#define FP_P            0x10
#define FP_TLOSS        0x20

/* the functions, as fpieee.h numbers them */
#define OP_SQRT         _FpCodeSquareRoot
#define OP_FLOOR        _FpCodeFloor
#define OP_CEIL         _FpCodeCeil
#define OP_ACOS         _FpCodeAcos
#define OP_ASIN         _FpCodeAsin
#define OP_ATAN         _FpCodeAtan
#define OP_ATAN2        _FpCodeAtan2
#define OP_CABS         _FpCodeCabs
#define OP_COS          _FpCodeCos
#define OP_COSH         _FpCodeCosh
#define OP_EXP          _FpCodeExp
#define OP_ABS          _FpCodeFabs
#define OP_FMOD         _FpCodeFmod
#define OP_FREXP        _FpCodeFrexp
#define OP_HYPOT        _FpCodeHypot
#define OP_LDEXP        _FpCodeLdexp
#define OP_LOG          _FpCodeLog
#define OP_LOG10        _FpCodeLog10
#define OP_MODF         _FpCodeModf
#define OP_POW          _FpCodePow
#define OP_SIN          _FpCodeSin
#define OP_SINH         _FpCodeSinh
#define OP_TAN          _FpCodeTan
#define OP_TANH         _FpCodeTanh
#define OP_Y0           _FpCodeY0
#define OP_Y1           _FpCodeY1
#define OP_YN           _FpCodeYn
#define OP_LOGB         _FpCodeLogb
#define OP_NEXTAFTER    _FpCodeNextafter

/* the parts of a double */
#define D_EXP(x)        ((unsigned short *)&(x)+3)
#define D_HI(x)         ((unsigned long *)&(x)+1)
#define D_LO(x)         ((unsigned long *)&(x))

#define D_BIASM1        0x3fe           /* the exponent's bias, less one */
#define IEEE_ADJUST     1536            /* what an underflowed result's exponent is raised by */
#define MINEXP          DBL_MIN_EXP

#define INTEXP(x)       ((signed short)((*D_EXP(x) & 0x7ff0) >> 4) - D_BIASM1)

#define COPY_DOUBLE(pdest, psrc)                       \
    (*(unsigned int *)pdest = *(unsigned int *)psrc,   \
     *((unsigned int *)pdest + 1) = *((unsigned int *)psrc + 1))

/* the special values of a double, and _sptype's numbers for them */
#define IS_D_SPECIAL(x) ((*D_EXP(x) & 0x7ff0) == 0x7ff0)
#define IS_D_INF(x)     (*D_HI(x) == 0x7ff00000 && *D_LO(x) == 0)
#define IS_D_MINF(x)    (*D_HI(x) == 0xfff00000 && *D_LO(x) == 0)
#define IS_D_QNAN(x)    ((*D_EXP(x) & 0x7ff8) == 0x7ff8)
#define IS_D_SNAN(x)    ((*D_EXP(x) & 0x7ff8) == 0x7ff0 && \
                        (*D_HI(x) << 13 || *D_LO(x)))
#define IS_D_DENORM(x)  ((*D_EXP(x) & 0x7ff0) == 0 && \
                        (*D_HI(x) << 12 || *D_LO(x)))

#define T_PINF          1
#define T_NINF          2
#define T_QNAN          3
#define T_SNAN          4

#define _s2qnan(x)      ((x) + 1.0)     /* a signalling NaN made quiet */

typedef union {
    long lng[2];
    double dbl;
} _dbl;

extern _dbl _d_inf;
extern _dbl _d_max;

#define D_INF           (_d_inf.dbl)
#define D_MAX           (_d_max.dbl)

/* the control and status words (i386/fpctrl.c) */
unsigned int _statfp(void);
unsigned int _clrfp(void);
unsigned int _ctrlfp(unsigned int newctrl, unsigned int mask);
void _set_statfp(unsigned int sw);

#define _rstorfp(cw)    _ctrlfp(cw, IMCW)

void __cdecl _setdefaultprecision(void);   /* setprec.c */

/* util.c and i386/frnd.c */
double _set_exp(double x, int exp);
int _get_exp(double x);
double _add_exp(double x, int exp);
double _set_bexp(double x, int bexp);
int _sptype(double x);
double _decomp(double x, int *pexp);
double _frnd(double x);

/* the exceptions (fpexcept.c) */
void _raise_exc(_FPIEEE_RECORD *prec, uintptr_t *pcw, int flags, int opcode, double *parg1, double *presult);
int _handle_exc(unsigned int flags, double *presult, uintptr_t cw);
void _set_errno(int matherrtype);
int _errcode(unsigned int flags);
double _umatherr(int type, unsigned int opcode, double arg1, double arg2, double retval, uintptr_t cw);
double _handle_qnan1(unsigned int opcode, double x, uintptr_t savedcw);
double _handle_qnan2(unsigned int opcode, double x, double y, uintptr_t savedcw);
double _except1(int flags, int opcode, double arg, double result, uintptr_t cw);
double _except2(int flags, int opcode, double arg1, double arg2, double result, uintptr_t cw);

extern int _matherr_flag;

/* a math function's return under the caller's control word */
#define RETURN(fpcw, result) return _rstorfp(fpcw), (result)

#define RETURN_INEXACT1(op, arg1, res, cw)            \
    if (cw & IEM_INEXACT) {                           \
        _rstorfp(cw);                                 \
        return res;                                   \
    } else {                                          \
        return _except1(FP_P, op, arg1, res, cw);     \
    }

#ifdef __cplusplus
}
#endif

#endif
