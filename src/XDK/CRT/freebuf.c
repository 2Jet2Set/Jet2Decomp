// CompileFlags: /O1giy /Ob2 /GF /Gy /D_MT
/* _freebuf: release a stream's allocated buffer. stdio/_freebuf.c. */
#include "fold_freebuf.h"
#include <malloc.h>
#include "internal.h"
#include "file2.h"

// Address: 0x00182a97
// Status: matching
void __cdecl _freebuf(FILE *stream) {
    if (inuse(stream) && mbuf(stream)) {
        free(stream->_base);
        stream->_flag &= ~(_IOMYBUF | _IOSETVBUF);
        stream->_base = stream->_ptr = NULL;
        stream->_cnt = 0;
    }
}
