// CompileFlags: /O1giy /Ob2 /GF /GX /Gy
/* _heap_alloc, _nh_malloc and malloc. heap/malloc.c (WINHEAP build, small-block heap code absent in this XBE).
   malloc is _nh_malloc with the _newmode flag. */
#include <malloc.h>
#include "winheap.h"
#include "internal.h"

// Address: 0x0017c900
// Status: matching
void *__cdecl _heap_alloc(size_t size) {
    if (size == 0)
        size = 1;
    if (__active_heap != __SYSTEM_HEAP)
        size = (size + BYTES_PER_PARA - 1) & ~(BYTES_PER_PARA - 1);
    return HeapAlloc(_crtheap, 0, size);
}

// Address: 0x0017c927
// Status: matching
void *__cdecl _nh_malloc(size_t size, int nhFlag) {
    void *pvReturn;

    if (size > _HEAP_MAXREQ)
        return NULL;
    for (;;) {
        if (size <= _HEAP_MAXREQ)
            pvReturn = _heap_alloc(size);
        else
            pvReturn = NULL;
        if (pvReturn || nhFlag == 0)
            return pvReturn;
        if (!_callnewh(size))
            return NULL;
    }
}

// Address: 0x0017c953
// Status: matching
void *__cdecl malloc(size_t size) {
    return _nh_malloc(size, _newmode);
}



