// CompileFlags: /O1giy /Ob2 /GF /GX /Gy
/* free. heap/free.c, WINHEAP build
   with the small-block heap code absent: the V6 heap path locks the heap and
   would look up the block, but here the lookup is gone and only the lock
   scaffolding and the pHeader test remain. */
#include <malloc.h>
#include "winheap.h"
#include "mtdll.h"

// Address: 0x0017c965
// Status: matching
void __cdecl free(void *pblock) {
    void *pHeader;

    if (pblock == NULL)
        return;
    if (__active_heap == __V6_HEAP) {
        _mlock(_HEAP_LOCK);
        __try {
            pHeader = NULL;
        } __finally {
            _munlock(_HEAP_LOCK);
        }
        if (pHeader != NULL)
            return;
    }
    HeapFree(_crtheap, 0, pblock);
}
