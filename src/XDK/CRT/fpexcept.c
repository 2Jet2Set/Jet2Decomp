// CompileFlags: /O1giy /Ob2 /GF /GX /Gy /D_MT
/* Floating point exception handling. fpw32/tran/fpexcept.c (_XBOX build), checked against the 4134 XBE.
   _handle_qnan2 and _except2 are not linked here (unused functions of libcmt's
   fpexcept.obj, dropped by /OPT:REF). _get_fname is inlined into
   _umatherr; _set_errno is folded with an identical function,
   __set_errno_from_matherr. */
#include "oscalls.h"
#include <errno.h>
#include <math.h>
#include "trans.h"

// Address: 0x0017e860
// Status: matching
// Raise an IEEE exception. The original passes the address of the prec parameter
// (not prec) to RaiseException; reproduced here as.
void _raise_exc(_FPIEEE_RECORD *prec, uintptr_t *pcw, int flags, int opcode, double *parg1, double *presult) {
    DWORD exc_code;
    uintptr_t sw;

    *(int *)&(prec->Cause) = 0;
    *(int *)&(prec->Enable) = 0;
    *(int *)&(prec->Status) = 0;

    if (flags & FP_P) {
        exc_code = (DWORD)STATUS_FLOAT_INEXACT_RESULT;
        prec->Cause.Inexact = 1;
    }
    if (flags & FP_U) {
        exc_code = (DWORD)STATUS_FLOAT_UNDERFLOW;
        prec->Cause.Underflow = 1;
    }
    if (flags & FP_O) {
        exc_code = (DWORD)STATUS_FLOAT_OVERFLOW;
        prec->Cause.Overflow = 1;
    }
    if (flags & FP_Z) {
        exc_code = (DWORD)STATUS_FLOAT_DIVIDE_BY_ZERO;
        prec->Cause.ZeroDivide = 1;
    }
    if (flags & FP_I) {
        exc_code = (DWORD)STATUS_FLOAT_INVALID_OPERATION;
        prec->Cause.InvalidOperation = 1;
    }

    prec->Enable.InvalidOperation = (*pcw & IEM_INVALID) ? 0 : 1;
    prec->Enable.ZeroDivide = (*pcw & IEM_ZERODIVIDE) ? 0 : 1;
    prec->Enable.Overflow = (*pcw & IEM_OVERFLOW) ? 0 : 1;
    prec->Enable.Underflow = (*pcw & IEM_UNDERFLOW) ? 0 : 1;
    prec->Enable.Inexact = (*pcw & IEM_INEXACT) ? 0 : 1;

    sw = _statfp();
    if (sw & ISW_INVALID) {
        prec->Status.InvalidOperation = 1;
    }
    if (sw & ISW_ZERODIVIDE) {
        prec->Status.ZeroDivide = 1;
    }
    if (sw & ISW_OVERFLOW) {
        prec->Status.Overflow = 1;
    }
    if (sw & ISW_UNDERFLOW) {
        prec->Status.Underflow = 1;
    }
    if (sw & ISW_INEXACT) {
        prec->Status.Inexact = 1;
    }

    switch (*pcw & IMCW_RC) {
    case IRC_CHOP:
        prec->RoundingMode = _FpRoundChopped;
        break;
    case IRC_UP:
        prec->RoundingMode = _FpRoundPlusInfinity;
        break;
    case IRC_DOWN:
        prec->RoundingMode = _FpRoundMinusInfinity;
        break;
    case IRC_NEAR:
        prec->RoundingMode = _FpRoundNearest;
        break;
    }

    switch (*pcw & IMCW_PC) {
    case IPC_64:
        prec->Precision = _FpPrecisionFull;
        break;
    case IPC_53:
        prec->Precision = _FpPrecision53;
        break;
    case IPC_24:
        prec->Precision = _FpPrecision24;
        break;
    }

    prec->Operation = opcode;
    prec->Operand1.OperandValid = 1;
    prec->Operand1.Format = _FpFormatFp64;
    prec->Operand1.Value.Fp64Value = *parg1;
    prec->Result.OperandValid = 1;
    prec->Result.Format = _FpFormatFp64;
    prec->Result.Value.Fp64Value = *presult;

    _clrfp();
    RaiseException(exc_code, 0, 1, (unsigned long *)&prec);

    if (prec->Enable.InvalidOperation)
        (*pcw) &= ~IEM_INVALID;
    if (prec->Enable.ZeroDivide)
        (*pcw) &= ~IEM_ZERODIVIDE;
    if (prec->Enable.Overflow)
        (*pcw) &= ~IEM_OVERFLOW;
    if (prec->Enable.Underflow)
        (*pcw) &= ~IEM_UNDERFLOW;
    if (prec->Enable.Inexact)
        (*pcw) &= ~IEM_INEXACT;

    switch (prec->RoundingMode) {
    case _FpRoundChopped:
        *pcw = *pcw & ~IMCW_RC | IRC_CHOP;
        break;
    case _FpRoundPlusInfinity:
        *pcw = *pcw & ~IMCW_RC | IRC_UP;
        break;
    case _FpRoundMinusInfinity:
        *pcw = *pcw & ~IMCW_RC | IRC_DOWN;
        break;
    case _FpRoundNearest:
        *pcw = *pcw & ~IMCW_RC | IRC_NEAR;
        break;
    }

    /* The mask is ~IMCW_RC, not ~IMCW_PC. */
    switch (prec->Precision) {
    case _FpPrecisionFull:
        *pcw = *pcw & ~IMCW_RC | IPC_64;
        break;
    case _FpPrecision53:
        *pcw = *pcw & ~IMCW_RC | IPC_53;
        break;
    case _FpPrecision24:
        *pcw = *pcw & ~IMCW_RC | IPC_24;
        break;
    }

    *presult = prec->Result.Value.Fp64Value;
}

// Address: 0x0017eb04
// Status: matching
// Produce the masked response for an IEEE exception; returns 1 when every
// flag was handled.
int _handle_exc(unsigned int flags, double *presult, uintptr_t cw) {
    int flags_p = flags & (FP_I | FP_Z | FP_O | FP_U | FP_P);

    if (flags & FP_I && cw & IEM_INVALID) {
        _set_statfp(ISW_INVALID);
        flags_p &= ~FP_I;
    } else if (flags & FP_Z && cw & IEM_ZERODIVIDE) {
        _set_statfp(ISW_ZERODIVIDE);
        flags_p &= ~FP_Z;
    } else if (flags & FP_O && cw & IEM_OVERFLOW) {
        _set_statfp(ISW_OVERFLOW);
        switch (cw & IMCW_RC) {
        case IRC_NEAR:
            *presult = *presult > 0.0 ? D_INF : -D_INF;
            break;
        case IRC_UP:
            *presult = *presult > 0.0 ? D_INF : -D_MAX;
            break;
        case IRC_DOWN:
            *presult = *presult > 0.0 ? D_MAX : -D_INF;
            break;
        case IRC_CHOP:
            *presult = *presult > 0.0 ? D_MAX : -D_MAX;
            break;
        }
        flags_p &= ~FP_O;
    } else if (flags & FP_U && cw & IEM_UNDERFLOW) {
        int aloss = 0;

        if (flags & FP_P) {
            aloss = 1;
        }
        if (*presult != 0.0) {
            double result;
            int expn, newexp;

            result = _decomp(*presult, &expn);
            newexp = expn - IEEE_ADJUST;
            if (newexp < MINEXP - 53) {
                result *= 0.0;
                aloss = 1;
            } else {
                int neg = result < 0;

                (*D_EXP(result)) &= 0x000f;
                (*D_EXP(result)) |= 0x0010;
                for (; newexp < MINEXP; newexp++) {
                    if (*D_LO(result) & 0x1 && !aloss) {
                        aloss = 1;
                    }
                    (*D_LO(result)) >>= 1;
                    if (*D_HI(result) & 0x1) {
                        (*D_LO(result)) |= 0x80000000;
                    }
                    (*D_HI(result)) >>= 1;
                }
                if (neg) {
                    result = -result;
                }
            }
            *presult = result;
        } else {
            aloss = 1;
        }
        if (aloss) {
            _set_statfp(ISW_UNDERFLOW);
        }
        flags_p &= ~FP_U;
    }

    if (flags & FP_P && cw & IEM_INEXACT) {
        _set_statfp(ISW_INEXACT);
        flags_p &= ~FP_P;
    }
    return flags_p ? 0 : 1;
}

// Address: 0x0017ecef
// Status: matching
void _set_errno(int matherrtype) {
    switch (matherrtype) {
    case _DOMAIN:
        errno = EDOM;
        break;
    case _OVERFLOW:
    case _SING:
        errno = ERANGE;
        break;
    }
}

static char *_get_fname(unsigned int opcode) {
    static struct {
        unsigned int opcode;
        char *name;
    } _names[29] = {
        {OP_EXP, "exp"},     {OP_POW, "pow"},       {OP_LOG, "log"},     {OP_LOG10, "log10"},
        {OP_SINH, "sinh"},   {OP_COSH, "cosh"},     {OP_TANH, "tanh"},   {OP_ASIN, "asin"},
        {OP_ACOS, "acos"},   {OP_ATAN, "atan"},     {OP_ATAN2, "atan2"}, {OP_SQRT, "sqrt"},
        {OP_SIN, "sin"},     {OP_COS, "cos"},       {OP_TAN, "tan"},     {OP_CEIL, "ceil"},
        {OP_FLOOR, "floor"}, {OP_ABS, "fabs"},      {OP_MODF, "modf"},   {OP_LDEXP, "ldexp"},
        {OP_CABS, "_cabs"},  {OP_HYPOT, "_hypot"},  {OP_FMOD, "fmod"},   {OP_FREXP, "frexp"},
        {OP_Y0, "_y0"},      {OP_Y1, "_y1"},        {OP_YN, "_yn"},      {OP_LOGB, "_logb"},
        {OP_NEXTAFTER, "_nextafter"}};
    int i;

    for (i = 0; i < 29; i++) {
        if (_names[i].opcode == opcode)
            return _names[i].name;
    }
    return (char *)0;
}

// Address: 0x0017ed17
// Status: matching
int _errcode(unsigned int flags) {
    unsigned int errcode;

    if (flags & FP_TLOSS) {
        errcode = _TLOSS;
    } else if (flags & FP_I) {
        errcode = _DOMAIN;
    } else if (flags & FP_Z) {
        errcode = _SING;
    } else if (flags & FP_O) {
        errcode = _OVERFLOW;
    } else if (flags & FP_U) {
        errcode = _UNDERFLOW;
    } else {
        errcode = 0;
    }
    return errcode;
}

// Address: 0x0017ed44
// Status: matching
double _umatherr(int type, unsigned int opcode, double arg1, double arg2, double retval, uintptr_t cw) {
    struct _exception exc;

    if (exc.name = _get_fname(opcode)) {
        exc.type = type;
        COPY_DOUBLE(&exc.arg1, &arg1);
        COPY_DOUBLE(&exc.arg2, &arg2);
        COPY_DOUBLE(&exc.retval, &retval);
        _rstorfp(cw);
        if (_matherr(&exc) == 0) {
            _set_errno(type);
        }
        return exc.retval;
    } else {
        _rstorfp(cw);
        _set_errno(type);
        return retval;
    }
}

// Address: 0x0017ede2
// Status: matching
double _handle_qnan1(unsigned int opcode, double x, uintptr_t savedcw) {
    if (!_matherr_flag) {
        return _umatherr(_DOMAIN, opcode, x, 0.0, x, savedcw);
    } else {
        errno = EDOM;
        _rstorfp(savedcw);
        return x;
    }
}

// Not in the image: unused, dropped by /OPT:REF (in libcmt's fpexcept.obj).
double _handle_qnan2(unsigned int opcode, double x, double y, uintptr_t savedcw) {
    double result;

    result = x + y;
    if (!_matherr_flag) {
        return _umatherr(_DOMAIN, opcode, x, y, result, savedcw);
    } else {
        errno = EDOM;
        _rstorfp(savedcw);
        return result;
    }
}

// Address: 0x0017ee35
// Status: matching
double _except1(int flags, int opcode, double arg, double result, uintptr_t cw) {
    int type;

    if (_handle_exc(flags, &result, cw) == 0) {
        _FPIEEE_RECORD rec;

        rec.Operand2.OperandValid = 0;
        _raise_exc(&rec, &cw, flags, opcode, &arg, &result);
    }

    type = _errcode(flags);
    if (!_matherr_flag && type) {
        return _umatherr(type, opcode, arg, 0.0, result, cw);
    } else {
        _set_errno(type);
    }
    _rstorfp(cw);
    return result;
}

// Not in the image: unused, dropped by /OPT:REF (in libcmt's fpexcept.obj).
double _except2(int flags, int opcode, double arg1, double arg2, double result, uintptr_t cw) {
    int type;

    if (_handle_exc(flags, &result, cw) == 0) {
        _FPIEEE_RECORD rec;

        rec.Operand2.OperandValid = 1;
        rec.Operand2.Format = _FpFormatFp64;
        rec.Operand2.Value.Fp64Value = arg2;
        _raise_exc(&rec, &cw, flags, opcode, &arg1, &result);
    }

    type = _errcode(flags);
    if (!_matherr_flag && type) {
        return _umatherr(type, opcode, arg1, arg2, result, cw);
    } else {
        _set_errno(type);
    }
    _rstorfp(cw);
    return result;
}
