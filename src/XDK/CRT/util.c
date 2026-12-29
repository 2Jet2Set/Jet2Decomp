// CompileFlags: /O1giy /Gy /D_MT
/* Copyright (c) 1991-2001 Microsoft Corporation. All rights reserved.
   Floating-point utilities
   sdktools/crt/fpw32/tran/util.c and fpw32/include/trans.h.
   Little-endian x86 macros and size optimization reproduce the XBE. */
#include "trans.h"

// The original does not validate the requested exponent.
// Address: 0x0017EEE8
// Status: matching
double _set_exp(double x, int exp)
{
    double retval;
    int biased_exp;
    retval = x;
    biased_exp = exp + D_BIASM1;
    *D_EXP(retval) = (unsigned short)(*D_EXP(x) & 0x800f | (biased_exp << 4));
    return retval;
}

// Not in the image: unused, dropped by /OPT:REF (in libcmt's util.obj).
int _get_exp(double x)
{
    signed short exp;
    exp = (signed short)((*D_EXP(x) & 0x7ff0) >> 4);
    exp -= D_BIASM1;
    return (int)exp;
}

// Not in the image: unused, dropped by /OPT:REF (in libcmt's util.obj).
double _add_exp(double x, int exp)
{
    return _set_exp(x, INTEXP(x)+exp);
}

// Not in the image: unused, dropped by /OPT:REF (in libcmt's util.obj).
// The original does not validate the requested biased exponent.
double _set_bexp(double x, int bexp)
{
    double retval;
    retval = x;
    *D_EXP(retval) = (unsigned short)(*D_EXP(x) & 0x800f | (bexp << 4));
    return retval;
}

// Address: 0x0017EF12
// Status: matching
int _sptype(double x)
{
    if (IS_D_INF(x))
        return T_PINF;
    if (IS_D_MINF(x))
        return T_NINF;
    if (IS_D_QNAN(x))
        return T_QNAN;
    if (IS_D_SNAN(x))
        return T_SNAN;
    return 0;
}

// Address: 0x0017EF6D
// Status: matching
double _decomp(double x, int *pexp)
{
    int exp;
    double man;
    if (x == 0) {
        man = 0;
        exp = 0;
    } else if (IS_D_DENORM(x)) {
        int neg;
        exp = 1-D_BIASM1;
        neg = x < 0.0;
        while ((*D_EXP(x) & 0x0010) == 0) {
            (*D_HI(x)) <<= 1;
            if (*D_LO(x) & 0x80000000)
                (*D_HI(x)) |= 0x1;
            (*D_LO(x)) <<= 1;
            exp--;
        }
        (*D_EXP(x)) &= 0xffef;
        if (neg)
            (*D_EXP(x)) |= 0x8000;
        man = _set_exp(x, 0);
    } else {
        man = _set_exp(x, 0);
        exp = INTEXP(x);
    }
    *pexp = exp;
    return man;
}

#define SET_DBL(msw, lsw) lsw, msw
#define D_IND_HI 0xfff80000
#define D_IND_LO 0x0

// Address: 0x0022EE68
_dbl _d_inf = {SET_DBL (0x7ff00000, 0x0) };       //positive infinity
// Address: 0x0022EE70
_dbl _d_ind = {SET_DBL (D_IND_HI, D_IND_LO)};     //real indefinite
// Address: 0x0022EE78
_dbl _d_max = {SET_DBL (0x7fefffff, 0xffffffff)}; //max double
// Address: 0x0022EE80
_dbl _d_min = {SET_DBL (0x00100000, 0x00000000)}; //min normalized double
// Address: 0x0022EE88
_dbl _d_mzero = {SET_DBL (0x80000000, 0x00000000)}; //negative zero
