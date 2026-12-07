// CompileFlags: /O1giy /Ob2 /GF /GX /Gy
/* calloc. heap/calloc.c, WINHEAP build
   with the small-block heap code absent. */
#include <malloc.h>
#include "winheap.h"
#include "internal.h"

// Address: 0x00180d39
// Status: matching
void *__cdecl calloc(size_t num, size_t size) {
    size_t size_orig;
    void *pvReturn;

    size_orig = size = size * num;
    if (size == 0)
        size = 1;
    for (;;) {
        pvReturn = NULL;
        if (size <= _HEAP_MAXREQ) {
            if (__active_heap == __V6_HEAP) {
                if (size <= _HEAP_MAXREQ)
                    size = (size + BYTES_PER_PARA - 1) & ~(BYTES_PER_PARA - 1);
            }
            if (pvReturn == NULL)
                pvReturn = HeapAlloc(_crtheap, HEAP_ZERO_MEMORY, size);
        }
        if (pvReturn || _newmode == 0)
            return pvReturn;
        if (!_callnewh(size))
            return NULL;
    }
}
