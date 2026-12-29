// CompileFlags: /O1giy /Ob2 /GF /Gy /D_MT
/* libcmt's winxfltr.obj (_MT, Win32). The image keeps
   the exception-action table, with _First_FPE_Indx, _Num_FPE, _XcptActTabSize and
   _XcptActTabCount behind it; _XcptFilter and xcptlookup are unused, dropped by /OPT:REF. */
#include "fold_winxfltr.h"
#include "oscalls.h"
#include <float.h>
#include <signal.h>
#include "internal.h"
#include "mtdll.h"

#define SIG_DIE (_PHNDLR)5      /* the signal ends the program */

#define FPECODE ptd->_tfpecode
#define PXCPTINFOPTRS ptd->_tpxcptinfoptrs

// Address: 0x0022F198
XCPT_ACTION _XcptActTab[] = {
        { (unsigned long)STATUS_ACCESS_VIOLATION,         SIGSEGV, SIG_DFL },
        { (unsigned long)STATUS_ILLEGAL_INSTRUCTION,      SIGILL,  SIG_DFL },
        { (unsigned long)STATUS_PRIVILEGED_INSTRUCTION,   SIGILL,  SIG_DFL },
        { (unsigned long)STATUS_FLOAT_DENORMAL_OPERAND,   SIGFPE,  SIG_DFL },
        { (unsigned long)STATUS_FLOAT_DIVIDE_BY_ZERO,     SIGFPE,  SIG_DFL },
        { (unsigned long)STATUS_FLOAT_INEXACT_RESULT,     SIGFPE,  SIG_DFL },
        { (unsigned long)STATUS_FLOAT_INVALID_OPERATION,  SIGFPE,  SIG_DFL },
        { (unsigned long)STATUS_FLOAT_OVERFLOW,           SIGFPE,  SIG_DFL },
        { (unsigned long)STATUS_FLOAT_STACK_CHECK,        SIGFPE,  SIG_DFL },
        { (unsigned long)STATUS_FLOAT_UNDERFLOW,          SIGFPE,  SIG_DFL },
};

// Address: 0x0022F210
int _First_FPE_Indx = 3;

// Address: 0x0022F214
int _Num_FPE = 7;

// Address: 0x0022F218
int _XcptActTabSize = sizeof _XcptActTab;

// Address: 0x0022F21C
int _XcptActTabCount = (sizeof _XcptActTab)/sizeof(_XcptActTab[0]);

// Not in the image: unused, dropped by /OPT:REF (in libcmt's winxfltr.obj).
static XCPT_ACTION * __cdecl xcptlookup(unsigned long xcptnum, XCPT_ACTION * pxcptacttab)
{
    XCPT_ACTION *pxcptact = pxcptacttab;

    while ( (pxcptact->XcptNum != xcptnum) &&
            (++pxcptact < pxcptacttab + _XcptActTabCount) ) ;

    if ( (pxcptact >= pxcptacttab + _XcptActTabCount) ||
         (pxcptact->XcptNum != xcptnum) )
        return(NULL);

    return(pxcptact);
}

// Not in the image: unused, dropped by /OPT:REF (in libcmt's winxfltr.obj).
int __cdecl _XcptFilter(unsigned long xcptnum, PEXCEPTION_POINTERS pxcptinfoptrs)
{
    XCPT_ACTION * pxcptact;
    _PHNDLR phandler;
    void *oldpxcptinfoptrs;
    int oldfpecode;
    int indx;
    _ptiddata ptd = _getptd();

    if ( ((pxcptact = xcptlookup(xcptnum, ptd->_pxcptacttab)) == NULL)
        || (pxcptact->XcptAction == SIG_DFL) )
        return( UnhandledExceptionFilter(pxcptinfoptrs) );

    if ( pxcptact->XcptAction == SIG_DIE ) {
        pxcptact->XcptAction = SIG_DFL;
        return(EXCEPTION_EXECUTE_HANDLER);
    }

    if ( pxcptact->XcptAction == SIG_IGN )
        return(EXCEPTION_CONTINUE_EXECUTION);

    phandler = pxcptact->XcptAction;

    oldpxcptinfoptrs = PXCPTINFOPTRS;
    PXCPTINFOPTRS = pxcptinfoptrs;

    if ( pxcptact->SigNum == SIGFPE ) {
        for ( indx = _First_FPE_Indx ;
              indx < _First_FPE_Indx + _Num_FPE ;
              indx++ )
        {
            ( (XCPT_ACTION *)(ptd->_pxcptacttab) +
              indx )->XcptAction = SIG_DFL;
        }

        oldfpecode = FPECODE;

        if ( pxcptact->XcptNum == STATUS_FLOAT_DIVIDE_BY_ZERO )
            FPECODE = _FPE_ZERODIVIDE;
        else if ( pxcptact->XcptNum == STATUS_FLOAT_INVALID_OPERATION )
            FPECODE = _FPE_INVALID;
        else if ( pxcptact->XcptNum == STATUS_FLOAT_OVERFLOW )
            FPECODE = _FPE_OVERFLOW;
        else if ( pxcptact->XcptNum == STATUS_FLOAT_UNDERFLOW )
            FPECODE = _FPE_UNDERFLOW;
        else if ( pxcptact->XcptNum == STATUS_FLOAT_DENORMAL_OPERAND )
            FPECODE = _FPE_DENORMAL;
        else if ( pxcptact->XcptNum == STATUS_FLOAT_INEXACT_RESULT )
            FPECODE = _FPE_INEXACT;
        else if ( pxcptact->XcptNum == STATUS_FLOAT_STACK_CHECK )
            FPECODE = _FPE_STACKOVERFLOW;

        (*(void (__cdecl *)(int, int))phandler)(SIGFPE, FPECODE);

        FPECODE = oldfpecode;
    }
    else {
        pxcptact->XcptAction = SIG_DFL;
        (*phandler)(pxcptact->SigNum);
    }

    PXCPTINFOPTRS = oldpxcptinfoptrs;

    return(EXCEPTION_CONTINUE_EXECUTION);
}
