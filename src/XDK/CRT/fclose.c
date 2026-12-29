// CompileFlags: /O1giy /Ob2 /GF /Gy /D_MT
/* fclose and _fclose_lk. stdio/fclose.c
   (multithread build). */
#include <io.h>
#include <malloc.h>
#include "internal.h"
#include "file2.h"
#include "mtdll.h"

// Address: 0x00182824
// Status: matching
int __cdecl _fclose_lk(FILE *str) {
    FILE *stream;
    int result = EOF;

    stream = str;
    if (inuse(stream)) {
        result = _flush(stream);
        _freebuf(stream);
        if (_close(_fileno(stream)) < 0)
            result = EOF;
        else if (stream->_tmpfname != NULL) {
            free(stream->_tmpfname);
            stream->_tmpfname = NULL;
        }
    }
    stream->_flag = 0;
    return result;
}

// Address: 0x00182870
// Status: matching
int __cdecl fclose(FILE *stream) {
    int result = EOF;

    if (stream->_flag & _IOSTRG)
        stream->_flag = 0;
    else {
        _lock_file(stream);
        __try {
            result = _fclose_lk(stream);
        } __finally {
            _unlock_file(stream);
        }
    }
    return result;
}
