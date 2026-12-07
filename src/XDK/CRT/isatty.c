// CompileFlags: /O1giy /Ob2 /GF /Gy /D_MT
/* _isatty: is the descriptor a character device? lowio/isatty.c. */
#include <io.h>
#include "msdos.h"
#include "internal.h"

// Address: 0x001814f1
// Status: matching
int __cdecl _isatty(int fh) {
    if ((unsigned)fh >= _nhandle)
        return 0;
    return (int)(_osfile(fh) & FDEV);
}
