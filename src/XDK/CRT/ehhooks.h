/* JSRF Decompilation: XDK/CRT/ehhooks.h
The hooks of C++ exception handling: the handlers and the state each thread keeps in its _tiddata (mtdll.h), and the
routines through which the frame handler gives up on a frame it can't trust.
*/

#ifndef _INC_EHHOOKS
#define _INC_EHHOOKS

#include <eh.h>
#include "ehdata.h"
#include "mtdll.h"
#include "trnsctrl.h"

typedef void (__cdecl *_inconsistency_function)();

extern _inconsistency_function __pInconsistency;    // hooks.cpp

// The handlers of the current thread
#define __pTerminate    (*((terminate_function *)&(_getptd()->_terminate)))
#define __pUnexpected   (*((unexpected_function *)&(_getptd()->_unexpected)))
#define __pSETranslator (*((_se_translator_function *)&(_getptd()->_translator)))

// Its current exception, and the catch frames it is in
#define _pCurrentException  (*((EHExceptionRecord **)&(_getptd()->_curexception)))
#define _pCurrentExContext  (*((_CONTEXT **)&(_getptd()->_curcontext)))
#define __ProcessingThrow   _getptd()->_ProcessingThrow
#define pFrameInfoChain     (*((FRAMEINFO **)&(_getptd()->_pFrameInfoChain)))

void __cdecl _inconsistency();                      // hooks.cpp

// validate.cpp
int __cdecl _ValidateRead(const void *data, unsigned int size = 1);
int __cdecl _ValidateWrite(void *data, unsigned int size = 1);
int __cdecl _ValidateExecute(FARPROC pfn);

// The filter that turns an unhandled C++ exception into terminate() (unhandld.cpp)
long WINAPI __CxxUnhandledExceptionFilter(struct _EXCEPTION_POINTERS *pPtrs);

#endif
