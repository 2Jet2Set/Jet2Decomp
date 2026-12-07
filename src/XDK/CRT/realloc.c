// CompileFlags: /O1giy /Ob2 /GF /GX /Gy
/* realloc. heap/realloc.c, WINHEAP
   build with the small-block heap lookup absent (see free.c). */
#include <malloc.h>
#include "winheap.h"
#include "internal.h"
#include "mtdll.h"

// Address: 0x0017e64c
// Status: matching
void *__cdecl realloc(void *pBlock, size_t newsize) {
    void *pvReturn;
    void *pHeader;

    if (pBlock == NULL)
        return malloc(newsize);
    if (newsize == 0) {
        free(pBlock);
        return NULL;
    }
    if (__active_heap == __V6_HEAP) {
        for (;;) {
            pvReturn = NULL;
            if (newsize <= _HEAP_MAXREQ) {
                _mlock(_HEAP_LOCK);
                __try {
                    pHeader = NULL;
                } __finally {
                    _munlock(_HEAP_LOCK);
                }
                if (pHeader == NULL) {
                    if (newsize == 0)
                        newsize = 1;
                    newsize = (newsize + BYTES_PER_PARA - 1) & ~(BYTES_PER_PARA - 1);
                    pvReturn = HeapReAlloc(_crtheap, 0, pBlock, newsize);
                }
            }
            if (pvReturn || _newmode == 0)
                return pvReturn;
            if (!_callnewh(newsize))
                return NULL;
        }
    }
    for (;;) {
        pvReturn = NULL;
        if (newsize <= _HEAP_MAXREQ) {
            if (newsize == 0)
                newsize = 1;
            pvReturn = HeapReAlloc(_crtheap, 0, pBlock, newsize);
        }
        if (pvReturn || _newmode == 0)
            return pvReturn;
        if (!_callnewh(newsize))
            return NULL;
    }
}
