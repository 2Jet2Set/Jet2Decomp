/* JSRF Decompilation: MUSASHI/AsyncFile.hpp
Declarations for AsyncFile.cpp.
*/

#ifndef ASYNCFILE_HPP
#define ASYNCFILE_HPP

#include "CMFile2.hpp"
#include "CEventGroup.hpp"

extern char g_failedFileName[];        // the file that Open could not open

#include "CAsyncFile.hpp"

void __stdcall ReadCompleted(DWORD error, DWORD bytes, OVERLAPPED * overlapped);

#endif
