// CompileFlags: /O1giy /Ob2 /GF /GX /Gy
/* _msize. heap/msize.c, WINHEAP build
   with the small-block heap lookup absent (see free.c). */
#include <malloc.h>
#include "winheap.h"
#include "mtdll.h"

// Address: 0x0017e807
// retval is uninitialized when the V6 path finds a header (original defect: the lookup is
// absent here, so the path is dead; compiled as in the original).
// Status: matching
size_t __cdecl _msize(void *pblock) {
    size_t retval;
    void *pHeader;

    if (__active_heap == __V6_HEAP) {
        _mlock(_HEAP_LOCK);
        __try {
            pHeader = NULL;
        } __finally {
            _munlock(_HEAP_LOCK);
        }
        if (pHeader != NULL)
            goto done;
    }
    retval = (size_t)HeapSize(_crtheap, 0, pblock);
done:
    return retval;
}
