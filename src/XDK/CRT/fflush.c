// CompileFlags: /O1giy /Ob2 /GF /Gy /D_MT
/* Stream flushing: _flush, _fflush_lk, _flushall (stdio/fflush.c, multithread build). */
#include <io.h>
#include "internal.h"
#include "file2.h"
#include "mtdll.h"

/* what flsall flushes: every stream, or those open for writing, as fflush(NULL) does */
#define FLUSHALL 1
#define FFLUSHNULL 0

static int __cdecl flsall(int);

// Address: 0x001822fb
// Symbol: __flush
// Status: matching
int __cdecl _flush(FILE *str) {
    FILE *stream;
    int rc = 0;
    int nchar;

    stream = str;
    if ((stream->_flag & (_IOREAD | _IOWRT)) == _IOWRT && bigbuf(stream)
        && (nchar = (int)(stream->_ptr - stream->_base)) > 0) {
        if (_write(_fileno(stream), stream->_base, nchar) == nchar) {
            if (_IORW & stream->_flag)
                stream->_flag &= ~_IOWRT;
        } else {
            stream->_flag |= _IOERR;
            rc = EOF;
        }
    }
    stream->_ptr = stream->_base;
    stream->_cnt = 0;
    return rc;
}

// Address: 0x00182358
// Status: matching
int __cdecl _fflush_lk(FILE *str) {
    if (_flush(str) != 0) {
        return EOF;
    }
    if (str->_flag & _IOCOMMIT) {
        return (_commit(_fileno(str)) ? EOF : 0);
    }
    return 0;
}

// Address: 0x00182386
// Status: matching
static int __cdecl flsall(int flushflag) {
    int i;
    int count = 0;
    int errcode = 0;

    _lock(_IOB_SCAN_LOCK);
    __try {
        for (i = 0; i < _nstream; i++) {
            if ((__piob[i] != NULL) && (inuse((FILE *)__piob[i]))) {
                _lock_file2(i, __piob[i]);
                __try {
                    if (inuse((FILE *)__piob[i])) {
                        if (flushflag == FLUSHALL) {
                            if (_fflush_lk(__piob[i]) != EOF)
                                count++;
                        } else if ((flushflag == FFLUSHNULL) && (((FILE *)__piob[i])->_flag & _IOWRT)) {
                            if (_fflush_lk(__piob[i]) == EOF)
                                errcode = EOF;
                        }
                    }
                } __finally {
                    _unlock_file2(i, __piob[i]);
                }
            }
        }
    } __finally {
        _unlock(_IOB_SCAN_LOCK);
    }
    if (flushflag == FLUSHALL)
        return count;
    else
        return errcode;
}

// Not in the image: unused, dropped by /OPT:REF (in libcmt's fflush.obj).
int __cdecl fflush(FILE *stream) {
    int rc;

    /* if stream is NULL, flush all streams */
    if (stream == NULL)
        return (flsall(FFLUSHNULL));

    _lock_file(stream);
    __try {
        rc = _fflush_lk(stream);
    } __finally {
        _unlock_file(stream);
    }
    return (rc);
}

// Address: 0x0018245b
// Status: matching
int __cdecl _flushall(void) {
    return flsall(FLUSHALL);
}
