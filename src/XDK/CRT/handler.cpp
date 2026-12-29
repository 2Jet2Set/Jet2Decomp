// CompileFlags: /O1giy /Ob2 /GF /GX /Gy /D_MT
/* _callnewh: only the old-style new handler path is present in this XBE
   (there is no ANSI handler; _set_new_handler and _query_new_handler are unused and
   dropped by /OPT:REF). */
#include <new.h>
#include "internal.h"
#include "mtdll.h"

extern _PNH _pnhHeap;

// Not in the image: unused, dropped by /OPT:REF (in libcmt's handler.obj).
_PNH __cdecl _set_new_handler(_PNH pnh) {
    _PNH pnhOld;

    _mlock(_HEAP_LOCK);
    pnhOld = _pnhHeap;
    _pnhHeap = pnh;
    _munlock(_HEAP_LOCK);
    return pnhOld;
}

// Not in the image: unused, dropped by /OPT:REF (in libcmt's handler.obj).
_PNH __cdecl _query_new_handler(void) {
    return _pnhHeap;
}

// Address: 0x0017f1bc
// Status: matching
extern "C" int __cdecl _callnewh(size_t size) {
    {
        _PNH pnh = _pnhHeap;
        if ((pnh == NULL) || ((*pnh)(size) == 0))
            return 0;
    }
    return 1;
}

// Address: 0x00265200
_PNH _pnhHeap;
