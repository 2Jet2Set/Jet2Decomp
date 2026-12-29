// CompileFlags: /O1giy /Ob2 /GF /Gy /D_MT
/* _flsbuf: flush a stdio buffer and store one character. stdio/_flsbuf.c, narrow build. */
#include <io.h>
#include "internal.h"
#include "file2.h"
#include "msdos.h"

#define _TEOF EOF

// Address: 0x0017f2ed
// Status: matching
int __cdecl _flsbuf(int ch, FILE *str) {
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
        stream->_ptr = stream->_base + sizeof(char);
        stream->_cnt = stream->_bufsiz - (int)sizeof(char);
        if (charcount > 0)
            written = _write(fh, stream->_base, charcount);
        else if (_osfile_safe(fh) & FAPPEND)
            _lseek(fh, 0L, SEEK_END);
        *stream->_base = (char)ch;
    } else {
        charcount = sizeof(char);
        written = _write(fh, &ch, charcount);
    }
    if (written != charcount) {
        stream->_flag |= _IOERR;
        return _TEOF;
    }
    return ch & 0xff;
}

