// CompileFlags: /O1giy /Ob2 /GF /Gy /D_MT
/* _fcloseall: close every open stream except stdin/stdout/stderr. stdio/closeall.c. */
#include "fold_closeall.h"
#include <malloc.h>
#include "internal.h"
#include "file2.h"
#include "mtdll.h"

// Address: 0x00182277
// Status: matching
int __cdecl _fcloseall(void) {
    int count = 0;
    int i;
    _lock(_IOB_SCAN_LOCK);
    __try {
        for (i = 3; i < _nstream; i++) {
            if (__piob[i] != NULL) {
                if (inuse((FILE *)__piob[i]) && (fclose(__piob[i]) != EOF))
                    count++;
                if (i >= _IOB_ENTRIES) {
                    free(__piob[i]);
                    __piob[i] = NULL;
                }
            }
        }
    } __finally {
        _unlock(_IOB_SCAN_LOCK);
    }
    return count;
}
