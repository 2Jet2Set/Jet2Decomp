/* JSRF Decompilation: MUSASHI/Memory.hpp
Memory from the system, whole pages of it.
*/

#ifndef MEMORY_HPP
#define MEMORY_HPP

#include <string.h>
#include <xtl.h>

// NULL when there is no memory
inline void * AllocZeroedMemory(UINT size) {
	void * memory = VirtualAlloc(NULL, size, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
	if (memory != NULL) {
		memset(memory, 0, size);
	}
	return memory;
}

inline void FreeMemory(void * memory) {
	VirtualFree(memory, 0, MEM_RELEASE);
}

#endif
