/* JSRF Decompilation: XDK/CRT/winheap.h
The part of the CRT's internal winheap.h that the _XBOX build uses: the heaps the runtime can run on, and the process
heap of the title, which stands for the runtime's own heap handle.
*/

#ifndef _INC_WINHEAP
#define _INC_WINHEAP

#include "oscalls.h"

#ifdef __cplusplus
extern "C" {
#endif

#define BYTES_PER_PARA      16

/* the heaps __active_heap selects */
#define __SYSTEM_HEAP       1
#define __V5_HEAP           2
#define __V6_HEAP           3

extern int __active_heap;

#define _crtheap GetProcessHeap()

#ifdef __cplusplus
}
#endif

#endif
