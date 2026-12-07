// CompileFlags: /O1giy /Ob2 /GF /GX /Gy
/* ldiv. misc/ldiv.c. The result structure is
   returned in edx:eax. */
#include <stdlib.h>

// Address: 0x0017cb21
// Status: matching
ldiv_t __cdecl ldiv(long numer, long denom) {
    ldiv_t result;

    result.quot = numer / denom;
    result.rem = numer % denom;
    if (numer < 0 && result.rem > 0) {
        ++result.quot;
        result.rem -= denom;
    }
    return result;
}
