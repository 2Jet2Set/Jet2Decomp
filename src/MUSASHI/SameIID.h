// Compares two interface ids: the addresses, then the 16 bytes. The conditional expression keeps the result of the
// comparison in the register it zeroes (`xor edx, edx ... sete dl; test dl, dl`); an `if` or `||` gives `sete cl` or folds
// the test into the jump. The copy the linker keeps is the first input object's, InputManagerFactory.cpp (0x0015FA30).

#ifndef SAMEIID_H
#define SAMEIID_H

#include <string.h>

inline bool IsSameIID(REFIID a, REFIID b) {
	return &a == &b ? true : !memcmp(&a, &b, sizeof(IID));
}

#endif
