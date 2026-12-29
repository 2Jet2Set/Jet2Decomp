// Compares two interface ids: the addresses first, then the ids. As an `if` or with `||` the callers come out
// different.

#ifndef SAMEIID_H
#define SAMEIID_H

#include <string.h>

inline bool IsSameIID(REFIID a, REFIID b) {
	return &a == &b ? true : !memcmp(&a, &b, sizeof(IID));
}

#endif
