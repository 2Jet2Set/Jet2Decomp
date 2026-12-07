// CompileFlags: /O1giy /Ob2 /GF /GX /Gy
/* wcsncpy. string/wcsncpy.c. */
#include <string.h>

// Address: 0x0017d335
// Status: matching
wchar_t *__cdecl wcsncpy(wchar_t *dest, const wchar_t *source, size_t count) {
    wchar_t *start = dest;

    while (count && (*dest++ = *source++))
        count--;
    if (count)
        while (--count)
            *dest++ = L'\0';
    return start;
}
