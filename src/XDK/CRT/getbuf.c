// CompileFlags: /O1giy /Ob2 /GF /GX /Gy /D_MT
/* _getbuf: allocate a stream's buffer, falling back to the one-character
   buffer. stdio/_getbuf.c (malloc
   is the operator new wrapper in this CRT build). */
#include <malloc.h>
#include "internal.h"
#include "file2.h"

// Address: 0x001814ad
// Status: matching
void __cdecl _getbuf(FILE *str) {
    FILE *stream;
    _cflush++;
    stream = str;
    if (stream->_base = (char *)_malloc_crt(_INTERNAL_BUFSIZ)) {
        stream->_flag |= _IOMYBUF;
        stream->_bufsiz = _INTERNAL_BUFSIZ;
    } else {
        stream->_flag |= _IONBF;
        stream->_base = (char *)&(stream->_charbuf);
        stream->_bufsiz = 2;
    }
    stream->_ptr = stream->_base;
    stream->_cnt = 0;
}
