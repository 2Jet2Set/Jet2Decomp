// Layout: stand-in (every user of std::_Construct comes out one pass later in CMGameInput8.cpp than with <new>'s placement
// new, as if that body were listed behind the instances of the templates; as a template it is. Under stdafx_input.h it is
// so without this, but then the functions of the string are out of order. The code is the same.)
#include <stddef.h>
#define __PLACEMENT_NEW_INLINE
template<class T> inline void * __cdecl operator new(size_t, T * where) { return where; }
template<class T> inline void __cdecl operator delete(void *, T *) {}
