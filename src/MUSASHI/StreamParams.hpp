/* JSRF Decompilation: MUSASHI/StreamParams.hpp
The parameters the streams of the sound library take and hand out. Each kind of stream knows the ones of the kind
below it too: the windowed stream (CWindowedStream) has a window, the looping and the memory stream (CLoopingStream,
CMemStream) also loops, and a file's stream (CFileStream) also how it reads ahead. `size` says which is meant.
*/

#ifndef STREAMPARAMS_HPP
#define STREAMPARAMS_HPP

struct WindowParams {
	DWORD size;          // 0x00 of the whole record
	DWORD flags;         // 0x04 the members that count: 1 windowStart, 2 windowEnd, 4 loopCount, 8 loopStart, 0x10 loopEnd,
	                     //      0x20 silence, 0x40 loopIndex, 0x80 blockAlign, 0x100 chunkSize, 0x200 period
	DWORD windowStart;   // 0x08 the part of the data that is read
	DWORD windowEnd;     // 0x0C 0 means the end of the data
};

struct StreamParams : WindowParams {
	DWORD loopCount;     // 0x10 -1 loops for ever
	DWORD loopStart;     // 0x14
	DWORD loopEnd;       // 0x18 0 means the end of the window
	DWORD loopIndex;     // 0x1C the loops done
	BYTE  silence;       // 0x20 the byte that fills
	DWORD blockAlign;    // 0x24
};

struct ExtStreamParams : StreamParams {
	DWORD chunkSize;     // 0x28 the bytes read at a time
	DWORD period;        // 0x2C the time between two reads
};

#endif
