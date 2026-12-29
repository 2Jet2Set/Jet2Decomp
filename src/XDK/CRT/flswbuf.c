// CompileFlags: /O1giy /Ob2 /GF /Gy /D_MT
/* _flswbuf: flush a stdio buffer and store one wide character. stdio/_flswbuf.c, wide build. */
#include <io.h>
#include "internal.h"
#include "file2.h"
#include "msdos.h"

#define _TEOF WEOF

// Address: 0x00182464
// Status: matching
int __cdecl _flswbuf(int ch, FILE *str) {
    FILE *stream;
    int charcount;
    int written;
    int fh;

    stream = str;
    fh = _fileno(stream);
    if (!(stream->_flag & (_IOWRT | _IORW)) || (stream->_flag & _IOSTRG)) {
        stream->_flag |= _IOERR;
        return _TEOF;
    }
    if (stream->_flag & _IOREAD) {
        stream->_cnt = 0;
        if (stream->_flag & _IOEOF) {
            stream->_ptr = stream->_base;
            stream->_flag &= ~_IOREAD;
        } else {
            stream->_flag |= _IOERR;
            return _TEOF;
        }
    }
    stream->_flag |= _IOWRT;
    stream->_flag &= ~_IOEOF;
    written = charcount = stream->_cnt = 0;
    if (!anybuf(stream)) {
        if (!(((stream == stdout) || (stream == stderr)) && (_isatty(fh))))
            _getbuf(stream);
    }
    if (bigbuf(stream)) {
        charcount = (int)(stream->_ptr - stream->_base);
        stream->_ptr = stream->_base + sizeof(wchar_t);
        stream->_cnt = stream->_bufsiz - (int)sizeof(wchar_t);
        if (charcount > 0)
            written = _write(fh, stream->_base, charcount);
        else if (_osfile_safe(fh) & FAPPEND)
            _lseek(fh, 0L, SEEK_END);
        *(wchar_t *)(stream->_base) = (wchar_t)(ch & 0xffff);
    } else {
        charcount = sizeof(wchar_t);
        {
            char mbc[4];
            *(wchar_t *)mbc = (wchar_t)(ch & 0xffff);
            written = _write(fh, mbc, charcount);
        }
    }
    if (written != charcount) {
        stream->_flag |= _IOERR;
        return _TEOF;
    }
    return ch & 0xffff;
}
